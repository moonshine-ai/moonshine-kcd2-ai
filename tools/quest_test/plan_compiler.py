#!/usr/bin/env python3
"""Compile static KCD2 quest definitions + Skald <FaderDialog> XMLs into executable test plans.

Reads:
  - npcs.sqlite (npc_quest, npc_quest_text, npc_quest_lines, npc, generated_name)
  - Data/moonshine_names.pak (Quests/moonshine_names/<level>/q_<id>_*.xml)
  - Localization/English_xml.pak (text__moonshine_names.xml for @ui_mn_* prompts)

Emits a deterministic JSON test specification containing:
  - Ordered high-level steps (setup, travel_to, inspect_clue, talk_skald, use_world_trigger,
    cheat, checkpoint, assert_state)
  - Exact unwrapped Skald dialogue turns with expected UI prompt text and ordered spoken
    <Response> lines (speaker, string_name, text, ref_len) for OCR + Moonshine ASR fuzzy checks
  - Extracted quest-specific ASR keyterms (proper names, places, archaic terms)
  - Canonical path (`--path canonical`) and enumerated alternate paths (`--list-paths` / `--all-paths`)
"""

from __future__ import annotations

import argparse
import dataclasses
import json
import os
import re
import sqlite3
import sys
import xml.etree.ElementTree as ET
import zipfile
from pathlib import Path
from typing import Any


DEFAULT_STORIES = [
    "Forget Me Not",
    "Plump as a Friar",
    "In the Stocks",
    "Holy Jest",
    "Words Must Not Fail",
    "A Beggar's Heart",
    "A Bump in the Night",
]


@dataclasses.dataclass
class SkaldResponse:
    role: str
    speaker_kind: str  # "henry" | "npc"
    string_name: str
    text: str
    ref_len: float = 0.0


@dataclasses.dataclass
class SkaldSequence:
    name: str
    prompt_key: str
    prompt_text: str
    entry_condition: str
    responses: list[SkaldResponse]
    exit_script: str
    end_type: str  # "Decision" | "GoTo" | "EndDialogue"
    next_decision: str  # target Decision name when end_type in ("Decision", "GoTo")
    ports: list[str]


@dataclasses.dataclass
class SkaldDecision:
    name: str
    autoselect: bool
    sequences: list[SkaldSequence]


class SkaldDialog:
    """Unwraps `voiced_dialogue()`'s `seq -> seq__v -> seq__b` wrapper into a clean FSM."""

    def __init__(self, xml_bytes: bytes, ui_strings: dict[str, str] | None = None):
        self.ui_strings = ui_strings or {}
        root = ET.fromstring(xml_bytes.decode("utf-8-sig"))
        if root.find(".//FaderDialog") is not None:
            dlg_node = root.find(".//FaderDialog")
        elif root.find(".//ForcedDialog") is not None:
            dlg_node = root.find(".//ForcedDialog")
        else:
            dlg_node = root.find(".//SubbrainDialog")
        if dlg_node is None:
            raise ValueError("No Dialog node in XML")
        self.name = dlg_node.attrib.get("Name", "")
        inner_dlg = dlg_node.find("Dialogue")
        if inner_dlg is None:
            raise ValueError(f"No <Dialogue> inside {self.name}")

        # Index all <Decision> elements anywhere in the dialogue
        raw_decisions: dict[str, ET.Element] = {}
        for dec in inner_dlg.iter("Decision"):
            dname = dec.attrib.get("Name", "")
            if dname:
                raw_decisions[dname] = dec

        root_dec_el = inner_dlg.find("Decision")
        self.root_decision = root_dec_el.attrib.get("Name", "") if root_dec_el is not None else ""
        self.decisions: dict[str, SkaldDecision] = {}

        for dname, dec_el in raw_decisions.items():
            if dname.endswith("__v") or dname == "__voiced_dec":
                continue
            autoselect = dec_el.attrib.get("Autoselect", "").lower() == "true"
            seqs: list[SkaldSequence] = []
            seqs_parent = dec_el.find("Sequences")
            if seqs_parent is not None:
                for seq_el in seqs_parent.findall("Sequence"):
                    sname = seq_el.attrib.get("Name", "")
                    econd = seq_el.attrib.get("EntryCondition", "")
                    # Skip synthetic unreachable carrier containers (`EntryCondition="FALSE"`)
                    if econd.strip().upper() == "FALSE":
                        continue
                    seqs.append(self._unwrap_sequence(seq_el, raw_decisions))
            # Skill-check outcome decisions have sequences ending in `_yes` / `_no` (e.g.
            # `persuade_yes` / `persuade_no`, `key_yes` / `key_no`, `debate_1_yes` / `debate_1_no`)
            # and are resolved automatically by KCD2's SkillCheck / gvar condition without player input.
            if seqs and (
                all(not s.prompt_text for s in seqs)
                or all(s.name.endswith(("_yes", "_no")) for s in seqs)
            ):
                autoselect = True
            self.decisions[dname] = SkaldDecision(name=dname, autoselect=autoselect, sequences=seqs)

    def _parse_responses(self, seq_el: ET.Element) -> list[SkaldResponse]:
        out: list[SkaldResponse] = []
        elems = seq_el.find("Elements")
        if elems is None:
            return out
        for resp in elems.findall("Response"):
            role = resp.attrib.get("Role", "")
            rlen = float(resp.attrib.get("ReferenceLength", "0") or 0.0)
            txt_el = resp.find("Text")
            if txt_el is not None:
                sn = txt_el.attrib.get("StringName", "")
                tx = txt_el.attrib.get("Text", "")
                if sn and self.ui_strings:
                    loc_tx = self.ui_strings.get(sn.lstrip("@"))
                    if loc_tx:
                        tx = loc_tx
                if tx:
                    out.append(
                        SkaldResponse(
                            role=role,
                            speaker_kind="henry" if role == "HENRY" else "npc",
                            string_name=sn,
                            text=tx,
                            ref_len=rlen,
                        )
                    )
        return out

    def _unwrap_sequence(
        self, seq_el: ET.Element, raw_decisions: dict[str, ET.Element]
    ) -> SkaldSequence:
        sname = seq_el.attrib.get("Name", "")
        econd = seq_el.attrib.get("EntryCondition", "")
        prompt_el = seq_el.find("UiPrompt")
        pkey = prompt_el.attrib.get("StringName", "") if prompt_el is not None else ""
        ptxt = prompt_el.attrib.get("Text", "") if prompt_el is not None else ""
        if pkey and self.ui_strings:
            loc_ptxt = self.ui_strings.get(pkey.lstrip("@"))
            if loc_ptxt:
                ptxt = loc_ptxt
        end_type = seq_el.attrib.get("EndType", "EndDialogue")
        goto_dec = seq_el.attrib.get("GoToDecision", "")
        exit_script = seq_el.attrib.get("ExitScript", "")
        ports = [
            p.attrib.get("Name", "")
            for p in seq_el.findall("./Triggers/Port")
            if p.attrib.get("Name")
        ]
        responses = self._parse_responses(seq_el)
        next_dec = ""

        # Unwrap voiced_dialogue wrapper: EndType="GoTo" GoToDecision="<name>__v"
        if end_type == "GoTo" and goto_dec.endswith("__v") and goto_dec in raw_decisions:
            v_dec = raw_decisions[goto_dec]
            b_seq = v_dec.find("./Sequences/Sequence")
            if b_seq is not None:
                b_resps = self._parse_responses(b_seq)
                if b_resps:
                    responses = b_resps
                b_exit = b_seq.attrib.get("ExitScript", "")
                if b_exit:
                    exit_script = b_exit
                b_ports = [
                    p.attrib.get("Name", "")
                    for p in b_seq.findall("./Triggers/Port")
                    if p.attrib.get("Name")
                ]
                if b_ports:
                    ports = b_ports
                end_type = b_seq.attrib.get("EndType", "EndDialogue")
                if end_type == "GoTo":
                    next_dec = b_seq.attrib.get("GoToDecision", "")
                elif end_type == "Decision":
                    child_dec = b_seq.find("Decision")
                    next_dec = child_dec.attrib.get("Name", "") if child_dec is not None else ""
        else:
            if end_type == "GoTo":
                next_dec = goto_dec
            elif end_type == "Decision":
                child_dec = seq_el.find("Decision")
                next_dec = child_dec.attrib.get("Name", "") if child_dec is not None else ""

        return SkaldSequence(
            name=sname,
            prompt_key=pkey,
            prompt_text=ptxt,
            entry_condition=econd,
            responses=responses,
            exit_script=exit_script,
            end_type=end_type,
            next_decision=next_dec,
            ports=ports,
        )

    def trace_plan(
        self,
        choice_names: list[str],
        auto_pick_sequence: str | None = None,
        expect_check_pass: bool = True,
        auto_pick_map: dict[str, str] | None = None,
    ) -> dict[str, Any]:
        """Simulate walking `choice_names` from `root_decision`, collecting expected turns."""
        cur_dec_name = self.root_decision
        pre_responses: list[dict[str, Any]] = []
        turns: list[dict[str, Any]] = []
        choice_idx = 0
        guard = 0

        auto_visit_counts: dict[str, int] = {}
        while cur_dec_name and guard < 40:
            guard += 1
            dec = self.decisions.get(cur_dec_name)
            if dec is None:
                raise KeyError(f"Decision {cur_dec_name!r} not found in {self.name}")

            if dec.autoselect:
                visit_n = auto_visit_counts.get(cur_dec_name, 0)
                auto_visit_counts[cur_dec_name] = visit_n + 1
                chosen: SkaldSequence | None = None
                if auto_pick_map and cur_dec_name in auto_pick_map:
                    want_auto = auto_pick_map[cur_dec_name]
                    chosen = next((s for s in dec.sequences if s.name == want_auto), None)
                if chosen is None and not turns and auto_pick_sequence:
                    for s in dec.sequences:
                        if s.name == auto_pick_sequence:
                            chosen = s
                            break
                if chosen is None:
                    want_suf = "_yes" if expect_check_pass else "_no"
                    chosen = next((s for s in dec.sequences if s.name.endswith(want_suf)), None)
                if chosen is None and dec.sequences:
                    chosen = dec.sequences[min(visit_n, len(dec.sequences) - 1)]
                if chosen is None:
                    break
                if not turns:
                    for r in chosen.responses:
                        pre_responses.append(dataclasses.asdict(r))
                else:
                    for r in chosen.responses:
                        turns[-1]["responses"].append(dataclasses.asdict(r))
                    if chosen.exit_script:
                        prev_ex = turns[-1]["exit_script"]
                        turns[-1]["exit_script"] = f"{prev_ex}; {chosen.exit_script}".strip("; ")
                    turns[-1]["ports"].extend(chosen.ports)
                    turns[-1]["ends_dialog"] = chosen.end_type == "EndDialogue"
                if chosen.end_type == "EndDialogue":
                    cur_dec_name = ""
                    break
                cur_dec_name = chosen.next_decision
                continue

            if choice_idx >= len(choice_names):
                avail = [s.name for s in dec.sequences]
                raise ValueError(
                    f"Plan ran out of choices at Decision {cur_dec_name!r} in {self.name}; "
                    f"available sequences: {avail}"
                )

            want = choice_names[choice_idx]
            choice_idx += 1
            chosen = next((s for s in dec.sequences if s.name == want), None)
            if chosen is None:
                avail = [(s.name, s.prompt_text) for s in dec.sequences]
                raise ValueError(
                    f"Sequence {want!r} not in Decision {cur_dec_name!r} of {self.name}; "
                    f"available: {avail}"
                )

            resp_dicts = [dataclasses.asdict(r) for r in chosen.responses]
            # Attach outfit/appearance variant responses (`open_soldier` / `open_fop` / `open`) when sibling
            # sequences in the same Decision share the exact same `<UiPrompt>` (`prompt_key`).
            if chosen.prompt_key:
                siblings = [s for s in dec.sequences if s.name != chosen.name and s.prompt_key == chosen.prompt_key]
                for ri, rd in enumerate(resp_dicts):
                    alts = []
                    for sib in siblings:
                        if ri < len(sib.responses) and sib.responses[ri].text != rd["text"]:
                            alts.append(sib.responses[ri].text)
                    if alts:
                        rd["alt_texts"] = alts

            turns.append(
                {
                    "decision": cur_dec_name,
                    "sequence": chosen.name,
                    "prompt_key": chosen.prompt_key,
                    "prompt_text": chosen.prompt_text,
                    "responses": resp_dicts,
                    "exit_script": chosen.exit_script,
                    "ports": chosen.ports,
                    "ends_dialog": chosen.end_type == "EndDialogue",
                }
            )
            if chosen.end_type == "EndDialogue":
                cur_dec_name = ""
                break
            cur_dec_name = chosen.next_decision

        return {
            "dialog_name": self.name,
            "opening_responses": pre_responses,
            "turns": turns,
        }


def parse_vec3(s: str) -> list[float] | None:
    if not s:
        return None
    parts = [p.strip() for p in s.split(",")]
    if len(parts) < 2:
        return None
    try:
        x, y = float(parts[0]), float(parts[1])
        z = float(parts[2]) if len(parts) >= 3 else 0.0
        return [x, y, z]
    except ValueError:
        return None


class QuestRepository:
    def __init__(self, db_path: Path, mod_dir: Path, language: str = "English"):
        self.db_path = db_path
        self.mod_dir = mod_dir
        self.language = language or "English"
        self.data_pak = mod_dir / "Data" / "moonshine_names.pak"
        self.xml_pak = mod_dir / "Localization" / f"{self.language}_xml.pak"

        self.conn = sqlite3.connect(f"file:{db_path}?mode=ro", uri=True)
        self.conn.row_factory = sqlite3.Row
        self.quests: dict[str, dict[str, Any]] = {}
        self.personas: dict[str, str] = {}
        self.npc_regions: dict[str, str] = {}
        self.npc_settlements: dict[str, str] = {}
        self.npc_default_pos: dict[str, list[float]] = {}
        self._load_db()
        self._load_places()

        self.pak_zf = zipfile.ZipFile(self.data_pak, "r")
        self.pak_names = set(self.pak_zf.namelist())
        self.ui_strings: dict[str, str] = {}
        self._load_localization()

    def _load_db(self) -> None:
        cur = self.conn.cursor()
        for r in cur.execute(
            """
            SELECT n.soul_name, n.region, n.settlement,
                   COALESCE(g.full_name, n.display_name, n.soul_name) AS full_name
            FROM npc n
            LEFT JOIN generated_name g USING (soul_id)
            """
        ):
            self.npc_regions[r["soul_name"]] = r["region"] or ""
            self.npc_settlements[r["soul_name"]] = r["settlement"] or ""
            self.personas[r["soul_name"]] = r["full_name"] or r["soul_name"]

        rows = cur.execute(
            """
            SELECT q.*, t.name, t.description, t.objective, t.log_started,
                   t.log_completed, t.log_giver_dead, t.offer, t.thanks
            FROM npc_quest q
            JOIN npc_quest_text t USING (quest_id)
            ORDER BY q.quest_id
            """
        ).fetchall()
        for r in rows:
            qid = r["quest_id"]
            d = dict(r)
            d["lines"] = {}
            d["clues"] = []
            self.quests[qid] = d

        for r in cur.execute("SELECT quest_id, field, text FROM npc_quest_lines"):
            qid = r["quest_id"]
            if qid in self.quests:
                self.quests[qid]["lines"][r["field"]] = r["text"]

        # Load seek clues if npc_knowledge has clue_quest
        cols = {c[1] for c in cur.execute("PRAGMA table_info(npc_knowledge)").fetchall()}
        if "clue_quest" in cols:
            blank_expr = "COALESCE(clue_blank, 0)" if "clue_blank" in cols else "0"
            for r in cur.execute(
                f"""
                SELECT clue_quest, soul_name, label, text, {blank_expr} AS blank
                FROM npc_knowledge
                WHERE clue_quest IS NOT NULL AND clue_quest != ''
                ORDER BY soul_name
                """
            ):
                qid = r["clue_quest"]
                if qid in self.quests:
                    self.quests[qid]["clues"].append(
                        {
                            "soul": r["soul_name"],
                            "name": self.personas.get(r["soul_name"], r["soul_name"]),
                            "label": r["label"],
                            "text": r["text"],
                            "blank": bool(r["blank"]),
                        }
                    )

        # Load chain/link metadata from npc_slate if present
        tables = {
            r[0]
            for r in cur.execute("SELECT name FROM sqlite_master WHERE type='table'").fetchall()
        }
        if "npc_slate" in tables:
            scols = {c[1] for c in cur.execute("PRAGMA table_info(npc_slate)").fetchall()}
            if "quest_id" in scols:
                for r in cur.execute("SELECT * FROM npc_slate"):
                    rd = dict(r)
                    qid = rd.get("quest_id")
                    if qid and qid in self.quests:
                        for k in ("chain_id", "chain_order", "requires_quest_id", "after_quest_id", "after_how", "dispute"):
                            if k in rd and rd[k] is not None:
                                self.quests[qid][k] = rd[k]

        # Also check npc_quest_lines overrides for after_quest_id / after_how / auto_next
        for qid, q in self.quests.items():
            ln = q["lines"]
            if "after_quest_id" in ln:
                q["after_quest_id"] = ln["after_quest_id"]
            if "after_how" in ln:
                q["after_how"] = ln["after_how"]
            if "auto_next" in ln:
                q["auto_next"] = ln["auto_next"]

    def _load_places(self) -> None:
        places_path = self.db_path.parent / "places.json"
        if places_path.is_file():
            try:
                pdata = json.loads(places_path.read_text(encoding="utf-8"))
                for entry in pdata.get("npcs", []):
                    sn = entry.get("soul")
                    pos = entry.get("pos")
                    if sn and isinstance(pos, list) and len(pos) >= 3:
                        self.npc_default_pos[sn] = [float(pos[0]), float(pos[1]), float(pos[2])]
            except Exception:
                pass
        # Override with daytime routine coordinates (`routine_day` / `routine_day_target` = `behavior@Class@x,y`)
        for q in self.quests.values():
            ln = q["lines"]
            for rfield, sfield in (("routine_day", "giver_soul"), ("routine_day_target", "target_soul")):
                spec = ln.get(rfield, "")
                soul = q.get(sfield, "")
                if "@" in spec and soul:
                    xy = spec.rsplit("@", 1)[-1]
                    v = parse_vec3(xy)
                    if v:
                        # A 2D `@x,y` routine_day coordinate has no Z; store 0.0 so Lua resolves live terrain elevation
                        # at (x, y) instead of reusing an indoor/downhill Z that could sit below uphill terrain!
                        has_explicit_z = len([p for p in xy.split(",") if p.strip()]) >= 3
                        new_z = v[2] if has_explicit_z else 0.0
                        self.npc_default_pos[soul] = [v[0], v[1], new_z]

    def soul_fallback_pos(self, soul: str) -> list[float] | None:
        return self.npc_default_pos.get(soul)

    def _load_localization(self) -> None:
        if not self.xml_pak.is_file():
            return
        with zipfile.ZipFile(self.xml_pak, "r") as zf:
            raw = zf.read("text__moonshine_names.xml").decode("utf-8")
        root = ET.fromstring(raw)
        for row in root.findall("Row"):
            cells = [c.text or "" for c in row.findall("Cell")]
            if len(cells) >= 3:
                self.ui_strings[cells[0]] = cells[2]

    def level_for_quest(self, qid: str) -> str:
        q = self.quests[qid]
        reg = self.npc_regions.get(q["giver_soul"], "")
        if "Trosky" in reg:
            return "trosecko"
        if "Monastery" in reg:
            return "klaster"
        return "kutnohorsko"

    def load_dialog(self, qid: str, suffix: str) -> SkaldDialog | None:
        lvl = self.level_for_quest(qid)
        rel = f"Quests/moonshine_names/{lvl}/q_{qid}_{suffix}.xml"
        if rel not in self.pak_names:
            return None
        return SkaldDialog(
            self.pak_zf.read(rel),
            ui_strings=self.ui_strings if self.language != "English" else None,
        )

    def find_quest_by_name_or_id(self, query: str) -> str:
        qlow = query.strip().lower()
        if qlow in self.quests:
            return qlow
        for qid, q in self.quests.items():
            if q["name"].lower() == qlow:
                return qid
        for qid, q in self.quests.items():
            if qlow in q["name"].lower():
                return qid
        raise KeyError(f"No quest matching {query!r}")

    def story_chain_from(self, start_qid: str) -> list[str]:
        """Return ordered quest_ids along the canonical forward story from `start_qid`."""
        chain = [start_qid]
        seen = {start_qid}
        cur = start_qid
        while True:
            q = self.quests[cur]
            nxt = q.get("auto_next") or ""
            if not nxt:
                # Find quest whose after_quest_id == cur along canonical outcomes (excluding non-canonical 'threatened'/'lied'/'kept')
                cands = [
                    cand_id
                    for cand_id, cq in self.quests.items()
                    if cq.get("after_quest_id") == cur
                    and cand_id not in seen
                    and (cq.get("after_how") or "") not in ("threatened", "lied", "kept", "quiet", "stolen", "fought", "dead")
                ]
                if cands:
                    cands.sort(
                        key=lambda cid: (
                            0
                            if (self.quests[cid].get("after_how") or "") in ("", "truth", "plain", "delivered", "told", "cursed", "persuaded", "exposed")
                            else 1,
                            cid,
                        )
                    )
                    nxt = cands[0]
            if not nxt or nxt in seen or nxt not in self.quests:
                break
            chain.append(nxt)
            seen.add(nxt)
            cur = nxt
        return chain

    def extract_keyterms(self, qids: list[str]) -> list[str]:
        """Extract proper names, settlements, and domain vocabulary for Moonshine ASR boosting."""
        terms: list[str] = ["Henry", "groschen", "bailiff", "Kuttenberg", "sakra"]
        seen = {t.lower() for t in terms}

        def add(t: str) -> None:
            t = t.strip()
            if not t or len(t) < 3:
                return
            if t.lower() not in seen:
                seen.add(t.lower())
                terms.append(t)

        cap_re = re.compile(r"\b[A-Z][a-z]{2,}(?:\s+[A-Z][a-z]{2,})?\b")
        stop_caps = {
            "The", "And", "But", "What", "Why", "When", "Where", "How", "Who",
            "Thank", "God", "Christ", "Lord", "Yes", "Fine", "Good", "Keep",
            "Here", "Look", "Mind", "Please", "Have", "Some", "Tell", "Take",
            "Not", "Perhaps", "Nothing", "Someone", "Nobody", "Never",
        }

        for qid in qids:
            q = self.quests[qid]
            for f in ("giver_name", "target_name", "item_name"):
                if q.get(f):
                    add(q[f])
            for soul_f in ("giver_soul", "target_soul"):
                sn = q.get(soul_f) or ""
                if sn in self.personas:
                    add(self.personas[sn])
                if sn in self.npc_settlements:
                    add(self.npc_settlements[sn])
            ln = q["lines"]
            for name_f in ("helper_name", "counsel_name", "onward_name", "warn_name"):
                if ln.get(name_f):
                    add(ln[name_f])
            all_txt = " ".join([q.get("offer", ""), q.get("thanks", "")] + list(ln.values()))
            for m in cap_re.findall(all_txt):
                if m not in stop_caps:
                    add(m)
        return terms[:60]

    def list_paths(self, qid: str) -> list[str]:
        """Return ['canonical', ...alternate path ids...] supported for `qid`."""
        q = self.quests[qid]
        ln = q["lines"]
        giver_dlg = self.load_dialog(qid, "giver")
        holder_dlg = self.load_dialog(qid, "holder")
        paths = ["canonical"]

        # Inspect giver alternate endings
        if giver_dlg and "menu_dec" in giver_dlg.decisions:
            g_seqs = {s.name for s in giver_dlg.decisions["menu_dec"].sequences}
        elif giver_dlg and giver_dlg.root_decision in giver_dlg.decisions:
            g_seqs = {s.name for s in giver_dlg.decisions[giver_dlg.root_decision].sequences}
        else:
            g_seqs = set()

        if "turnin_angry" in g_seqs or "tell_secret" in ln:
            paths.append("tell_secret")
        if holder_dlg:
            all_h_seqs = {
                s.name for d in holder_dlg.decisions.values() for s in d.sequences
            }
            if "confront_bribe" in all_h_seqs:
                paths.append("alice_bribe")
            if "confront_pity" in all_h_seqs:
                paths.append("alice_pity")
            for way in ("persuade", "threaten", "pay", "broker"):
                if way in all_h_seqs and way != self._default_holder_way(q, holder_dlg):
                    paths.append(f"holder_{way}")
            if "bribe" in all_h_seqs and q["lines"].get("stakeout_chair"):
                paths.append("stakeout_bribe")
        if ln.get("helper_soul") and ln.get("chest_pos"):
            paths.append("stolen_lockpick")
        if q["kind"] == "beat" and "fought" in ln:
            paths.append("fought")
        if "lie" in g_seqs:
            paths.append("lied")
        if "quiet" in g_seqs:
            paths.append("quiet")
        if "keep" in g_seqs:
            paths.append("kept")
        if "abandon" in g_seqs:
            paths.append("abandon")
        return paths

    def _default_holder_way(self, q: dict[str, Any], holder_dlg: SkaldDialog | None) -> str:
        if holder_dlg is None:
            return ""
        all_seqs = {s.name for d in holder_dlg.decisions.values() for s in d.sequences}
        if q["lines"].get("inspect_pos") and "confront" in all_seqs:
            return "confront"
        if q["lines"].get("counsel_soul") and ("learned" in all_seqs or "debate_open" in all_seqs):
            return "counsel"
        for w in ("persuade", "pay", "threaten", "hand", "check"):
            if w in all_seqs:
                return w
        return ""

    def compile_quest_plan(
        self,
        qid: str,
        path_name: str = "canonical",
        include_chained_story: bool = False,
    ) -> dict[str, Any]:
        qids = (
            self.story_chain_from(qid)
            if (include_chained_story and path_name == "canonical")
            else [qid]
        )
        steps: list[dict[str, Any]] = []
        first_q = self.quests[qids[0]]

        # Determine valid start hour
        start_hour = 11.0
        hail_h = first_q["lines"].get("hail_hours", "")
        if "-" in hail_h:
            try:
                h0, h1 = [float(x) for x in hail_h.split("-", 1)]
                start_hour = (h0 + h1) / 2.0
            except ValueError:
                pass

        giver_spot = None
        rday = first_q["lines"].get("routine_day", "")
        if "@" in rday:
            sp_v = parse_vec3(rday.rsplit("@", 1)[-1])
            if sp_v:
                giver_spot = [sp_v[0], sp_v[1]]

        setup_step: dict[str, Any] = {
            "op": "setup",
            "quest_ids": qids,
            "level": self.level_for_quest(qids[0]),
            "hour": start_hour,
            "start_near_soul": first_q["giver_soul"],
            "anchor_pos": self.soul_fallback_pos(first_q["giver_soul"]),
            "start_offset_m": 24.0,
            "player_speech": 28,
            "player_rch": 1.0,
            "player_groschen": 250,
        }
        if giver_spot and "praying" in rday:
            setup_step["giver_spot"] = giver_spot
        if first_q.get("after_quest_id"):
            setup_step["seed_upstream"] = {
                "quest_id": first_q["after_quest_id"],
                "how": first_q.get("after_how") or "persuaded",
            }
        steps.append(setup_step)

        already_accepted: set[str] = set()
        for idx, cur_qid in enumerate(qids):
            next_qid = qids[idx + 1] if idx + 1 < len(qids) else None
            self._append_single_quest_steps(
                steps=steps,
                qid=cur_qid,
                path_name=path_name if idx == 0 else "canonical",
                already_accepted=(cur_qid in already_accepted),
                next_qid=next_qid,
                already_accepted_out=already_accepted,
            )

        # Populate fallback_pos on every travel_to step targeting a soul so unstreamed NPCs resolve cleanly
        for st in steps:
            if st.get("op") == "travel_to" and st.get("target_soul") and not st.get("fallback_pos"):
                fb = self.soul_fallback_pos(st["target_soul"])
                if fb:
                    st["fallback_pos"] = fb

        return {
            "quest_ids": qids,
            "primary_quest_id": qid,
            "title": " -> ".join(self.quests[x]["name"] for x in qids),
            "path": path_name,
            "language": self.language,
            "level": self.level_for_quest(qids[0]),
            "keyterms": self.extract_keyterms(qids),
            "steps": steps,
        }

    def _append_single_quest_steps(
        self,
        steps: list[dict[str, Any]],
        qid: str,
        path_name: str,
        already_accepted: bool,
        next_qid: str | None,
        already_accepted_out: set[str],
    ) -> None:
        q = self.quests[qid]
        ln = q["lines"]
        kind = q["kind"]
        giver = q["giver_soul"]
        target = q.get("target_soul") or ""
        giver_dlg = self.load_dialog(qid, "giver")
        holder_dlg = self.load_dialog(qid, "holder")

        # 1. Accept from Quest Giver (unless already accepted via auto_next / next_accept chain)
        if not already_accepted and giver_dlg is not None:
            steps.append(
                {
                    "op": "travel_to",
                    "quest_id": qid,
                    "target_soul": giver,
                    "label": f"Walk to {q['giver_name']} ({q['name']})",
                    "stop_dist": 2.1,
                    "expected_hail": ln.get("hail", ""),
                }
            )
            offer_choices = ["offer"]
            # Exercise exposition (`more`) on canonical path if present!
            offer_dec = giver_dlg.decisions.get("offer_dec")
            if path_name == "canonical" and offer_dec:
                for s in offer_dec.sequences:
                    if s.name in ("more", "more_2", "more_3"):
                        offer_choices.append(s.name)
            offer_choices.append("accept")
            # Follow any post-accept inline continuation decisions (e.g. letter dictation `dictate_1_dec` -> `dictate_2_dec` -> `dictate_3_dec`)
            if offer_dec:
                acc_seq = next((s for s in offer_dec.sequences if s.name == "accept"), None)
                cur_next = acc_seq.next_decision if (acc_seq and acc_seq.end_type != "EndDialogue") else ""
                seen_post: set[str] = set()
                while cur_next and cur_next not in seen_post:
                    seen_post.add(cur_next)
                    pdec = giver_dlg.decisions.get(cur_next)
                    if not pdec or not pdec.sequences:
                        break
                    chosen = pdec.sequences[0]
                    if cur_next == "accept_ft_dec":
                        want_ft = "accept_ft_go" if kind == "duel" else "accept_ft_later"
                        chosen = next((s for s in pdec.sequences if s.name == want_ft), chosen)
                    else:
                        for cand in pdec.sequences:
                            if path_name != "canonical" and path_name in cand.name:
                                chosen = cand
                                break
                    offer_choices.append(chosen.name)
                    cur_next = chosen.next_decision if chosen.end_type != "EndDialogue" else ""
            traced_offer = giver_dlg.trace_plan(offer_choices, auto_pick_sequence="greet_offer")
            steps.append(
                {
                    "op": "talk_skald",
                    "quest_id": qid,
                    "soul": giver,
                    "label": f"Accept '{q['name']}' from {q['giver_name']}",
                    "dialog": traced_offer,
                }
            )
            steps.append(
                {
                    "op": "assert_state",
                    "quest_id": qid,
                    "accepted": True,
                    "done": False,
                }
            )

        # Immediate abandon alternate path
        if path_name == "abandon" and giver_dlg is not None:
            traced_ab = giver_dlg.trace_plan(["abandon"], auto_pick_sequence="greet_owed")
            steps.append(
                {
                    "op": "talk_skald",
                    "quest_id": qid,
                    "soul": giver,
                    "label": f"Abandon '{q['name']}' at {q['giver_name']}",
                    "dialog": traced_ab,
                }
            )
            steps.append({"op": "assert_state", "quest_id": qid, "done": True})
            return

        # Immediate lie / keep alternate paths (without visiting target)
        if path_name in ("lied", "kept") and giver_dlg is not None:
            if kind == "deliver" and path_name == "lied":
                steps.append(
                    {
                        "op": "cheat",
                        "quest_id": qid,
                        "cheat_kind": "advance_clock",
                        "hours": 2.5,
                        "reason": "Deliver lie row unlocks 2 game hours after accept",
                    }
                )
            seq_name = "lie" if path_name == "lied" else "keep"
            traced_end = giver_dlg.trace_plan([seq_name], auto_pick_sequence="greet_owed")
            steps.append(
                {
                    "op": "talk_skald",
                    "quest_id": qid,
                    "soul": giver,
                    "label": f"Turn in '{q['name']}' via {seq_name}",
                    "dialog": traced_end,
                }
            )
            steps.append(
                {
                    "op": "assert_state",
                    "quest_id": qid,
                    "done": True,
                    "how": path_name,
                }
            )
            return

        # 2. Middle Quest Mechanics by Kind & Special Features
        turnin_seq = "turnin"
        expected_how = ""
        holder_auto_map: dict[str, str] | None = None
        if (ln.get("curse_parts") or ln.get("log_completed_cursed")) and giver_dlg and any(
            d.startswith("dictate_") for d in giver_dlg.decisions
        ):
            holder_auto_map = {"verdict": "verdict_cursed"}
            if "menu_dec" in giver_dlg.decisions and any(
                s.name == "turnin_cursed" for s in giver_dlg.decisions["menu_dec"].sequences
            ):
                turnin_seq = "turnin_cursed"
                expected_how = "cursed"

        # 2a. Exterior Inspection Clues (e.g. A Bump in the Night)
        if ln.get("inspect_pos") and path_name not in ("holder_persuade", "holder_threaten", "holder_pay"):
            p1 = parse_vec3(ln["inspect_pos"])
            p2 = parse_vec3(ln.get("inspect_pos_2", ""))
            aside_variants = [
                v for k, v in ln.items()
                if (k.startswith("inspect_aside") or k.startswith("aside:")) and isinstance(v, str) and v.strip()
            ]
            if p1:
                steps.append(
                    {
                        "op": "inspect_clue",
                        "quest_id": qid,
                        "pos": p1,
                        "clue_index": 1,
                        "label": "Inspect Clue 1 (Torn Red Cloth on Ladder)",
                        "test_look_at": True,
                        "expected_aside_text": ln.get("aside:ribbon_unmet", "") or ln.get("inspect_aside_1", ""),
                        "alt_aside_texts": aside_variants,
                    }
                )
            if p2:
                # Note: `inspect_pos_2` can be an elevated upstairs wall decal (z=61.63); stand on the outdoor
                # yard terrain below it and aim up at `p2` (or resolve `mn_inspect_scrape_trig_<qid>` live in Lua)!
                steps.append(
                    {
                        "op": "inspect_clue",
                        "quest_id": qid,
                        "pos": [p2[0] - 0.9, p2[1] - 0.9, p1[2] if p1 else p2[2]],
                        "aim_pos": p2,
                        "trig_name": f"mn_inspect_scrape_trig_{qid}",
                        "clue_index": 2,
                        "label": "Inspect Clue 2 (Ladder Scrapes Under Window)",
                        "test_look_at": True,
                        "expected_aside_text": ln.get("aside:scrape_unmet", "") or ln.get("inspect_aside", "") or ln.get("inspect_aside_2", ""),
                        "alt_aside_texts": aside_variants,
                    }
                )

            if holder_dlg is not None and target:
                steps.append(
                    {
                        "op": "travel_to",
                        "quest_id": qid,
                        "target_soul": target,
                        "label": f"Walk to {q['target_name']}",
                        "stop_dist": 2.1,
                    }
                )
                # First meeting opens on `open` -> `menu` -> `confront` -> `confront_menu`
                if path_name == "tell_secret":
                    h_choices = ["open", "confront", "confront_tell", "confront_stand"]
                    turnin_seq = "turnin_angry" if "turnin_angry" in {
                        s.name for d in (giver_dlg.decisions.values() if giver_dlg else []) for s in d.sequences
                    } else "turnin"
                elif path_name == "alice_bribe":
                    h_choices = ["open", "confront", "confront_tell", "confront_bribe"]
                elif path_name == "alice_pity":
                    h_choices = ["open", "confront", "confront_tell", "confront_pity"]
                else:
                    # Canonical: ask about demons (`confront_press`) then keep her secret (`confront_done_2` / `confront_done`)
                    h_choices = ["open", "confront"]
                    c_dec = holder_dlg.decisions.get("confront_menu")
                    if c_dec and any(s.name == "confront_press" for s in c_dec.sequences):
                        h_choices.append("confront_press")
                        after_p = holder_dlg.decisions.get("confront_after_press")
                        if after_p and any(s.name == "confront_done_2" for s in after_p.sequences):
                            h_choices.append("confront_done_2")
                        else:
                            h_choices.append("confront_done")
                    else:
                        h_choices.append("confront_done")

                traced_h = holder_dlg.trace_plan(h_choices)
                steps.append(
                    {
                        "op": "talk_skald",
                        "quest_id": qid,
                        "soul": target,
                        "label": f"Confront {q['target_name']} with clues",
                        "dialog": traced_h,
                    }
                )
                steps.append({"op": "assert_state", "quest_id": qid, "handed": True})

        # 2b. Cellar Night Stakeout (e.g. Digging in the Dark `8128f3728506`)
        elif ln.get("stakeout_chair") and ln.get("stakeout_dest"):
            # `CellarPatchChair` patches the cellar chair at (3059.26, 759.08, 51.97)
            chair_pos = parse_vec3(ln.get("stakeout_pos", "")) or [3059.26, 759.08, 51.97]
            chalk_pos = parse_vec3(ln.get("stakeout_chalk_pos", ""))
            if chalk_pos:
                steps.append(
                    {
                        "op": "inspect_clue",
                        "quest_id": qid,
                        "pos": [3063.10, 758.15, 52.35],
                        "aim_pos": chalk_pos,
                        "clue_index": 1,
                        "label": "Examine Cellar Chalk Marks",
                        "test_look_at": False,
                        "allow_indoors": True,
                        "allow_private": True,
                        "expected_aside_text": ln.get("stakeout_chalk_aside", ""),
                    }
                )
            if chair_pos:
                steps.append(
                    {
                        "op": "use_world_trigger",
                        "quest_id": qid,
                        "trigger_kind": "chair_stakeout",
                        "pos": chair_pos,
                        "allow_indoors": True,
                        "allow_private": True,
                        "label": "Use Cellar Chair ('Wait for the Noises') & Await Intruder",
                        "expected_prompt": "Wait",
                    }
                )
            if holder_dlg is not None:
                # Forced dialogue opens automatically via RequestDialog on mn_double_<qid>
                all_h = {s.name: d.name for d in holder_dlg.decisions.values() for s in d.sequences}
                h_choices = []
                end_pick = ""
                if "key_call" in all_h and "sleep_call" in all_h:
                    if path_name == "stakeout_bribe":
                        end_pick = "p_bribe"
                    elif path_name == "stakeout_report":
                        end_pick = "p_report"
                    else:
                        end_pick = "p_watch"
                    h_choices = ["confront", "key_call", "sleep_call", "sp_persuade", end_pick]
                elif path_name == "stakeout_bribe" and "bribe" in all_h:
                    end_pick = "bribe"
                    h_choices = ["bribe"]
                elif "report" in all_h:
                    end_pick = "report"
                    h_choices = ["report"]
                elif "confront" in all_h:
                    end_pick = "confront"
                    h_choices = ["confront"]
                if h_choices:
                    traced_stk = holder_dlg.trace_plan(h_choices)
                    steps.append(
                        {
                            "op": "talk_skald",
                            "quest_id": qid,
                            "soul": f"mn_double_{qid}",
                            "fallback_soul": target,
                            "already_open_forced": True,
                            "label": f"Interrogate {q['target_name']} in Cellar",
                            "dialog": traced_stk,
                        }
                    )
                    if end_pick == "p_watch":
                        steps.append(
                            {
                                "op": "cheat",
                                "quest_id": qid,
                                "cheat_kind": "combat_ko",
                                "soul": f"mn_double_{qid}",
                                "loot_cellar_key": True,
                                "expected_aside_text": ln.get("aside:andrew_killed", ""),
                                "reason": "Stop fleeing smuggler in tunnel via sanctioned combat knockout",
                            }
                        )
                        turnin_seq = "turnin"
                    elif end_pick in ("p_bribe", "p_report", "bribe", "report") and giver_dlg:
                        m_d = giver_dlg.decisions.get("menu_dec")
                        if m_d and any(s.name == "turnin_angry" for s in m_d.sequences):
                            turnin_seq = "turnin_angry"
                            expected_how = "quiet"

            # Walk back upstairs out of the cellar and advance clock to morning so the quest giver is awake
            steps.append(
                {
                    "op": "travel_to",
                    "quest_id": qid,
                    "target_pos": [3082.0, 766.0, 56.8],
                    "allow_indoors": True,
                    "allow_private": True,
                    "stop_dist": 2.4,
                    "label": "Climb Cellar Stairs Back Out to Street",
                }
            )
            steps.append(
                {
                    "op": "cheat",
                    "quest_id": qid,
                    "cheat_kind": "set_hour",
                    "hour": 10.0,
                    "reason": "Wait until morning after midnight stakeout so quest giver is awake",
                }
            )

        # 2b2. Bedside Night Exposure (e.g. Proof Against Her `d95f87482c53`)
        elif ln.get("seen_with") and ln.get("routine_bed_target"):
            bed_raw = ln["routine_bed_target"].rsplit("@", 1)[-1]
            bed_xy = parse_vec3(bed_raw) or [3086.2, 791.4, 62.0]
            h_from = float(ln.get("hour_from") or 22.0)
            catch_hour = (h_from + 1.0) % 24.0
            steps.append(
                {
                    "op": "cheat",
                    "quest_id": qid,
                    "cheat_kind": "prepare_expose_bedside",
                    "hour": catch_hour,
                    "bed_pos": bed_xy,
                    "target_soul": target,
                    "seen_with_soul": ln["seen_with"],
                    "reason": f"Advance clock off-bubble to {catch_hour:.1f}h so {q['target_name']} and witness are asleep in bed",
                }
            )
            steps.append(
                {
                    "op": "use_world_trigger",
                    "quest_id": qid,
                    "trigger_kind": "bedside_catch",
                    "pos": bed_xy,
                    "target_soul": target,
                    "seen_with_soul": ln["seen_with"],
                    "allow_indoors": True,
                    "allow_private": True,
                    "label": f"Catch {q['target_name']} at bedside",
                }
            )
            bedside_dlg = self.load_dialog(qid, "bedside")
            if bedside_dlg:
                steps.append(
                    {
                        "op": "talk_skald",
                        "quest_id": qid,
                        "soul": target,
                        "already_open_forced": True,
                        "label": f"Confront {q['target_name']} at bedside",
                        "dialog": bedside_dlg.trace_plan(["expose"]),
                    }
                )
            steps.append(
                {
                    "op": "cheat",
                    "quest_id": qid,
                    "cheat_kind": "set_hour",
                    "hour": 10.0,
                    "reason": "Wait until morning after bedside exposure so quest giver is awake",
                }
            )
            if giver_dlg and "menu_dec" in giver_dlg.decisions and any(
                s.name == "turnin_exposed" for s in giver_dlg.decisions["menu_dec"].sequences
            ):
                turnin_seq = "turnin_exposed"
                expected_how = "exposed"

        # 2b3. Duel Yard Ambush & Begging (e.g. Under the Light of the Moon `40b49f90c3fc`)
        elif kind == "duel":
            taunt_dlg = self.load_dialog(qid, "taunt")
            beg_dlg = self.load_dialog(qid, "beg")
            yard_pos = parse_vec3(ln.get("fast_travel_to", "")) or [3180.96, 944.22, 57.70]
            steps.append(
                {
                    "op": "use_world_trigger",
                    "quest_id": qid,
                    "trigger_kind": "duel_ambush_and_brawl",
                    "pos": yard_pos,
                    "target_soul": target,
                    "expected_taunt_text": (
                        taunt_dlg.decisions[taunt_dlg.root_decision].sequences[0].responses[0].text
                        if (taunt_dlg and taunt_dlg.decisions.get(taunt_dlg.root_decision))
                        else ""
                    ),
                    "label": f"Survive {q['target_name']}'s yard ambush & knock out brawlers",
                }
            )
            if beg_dlg:
                steps.append(
                    {
                        "op": "talk_skald",
                        "quest_id": qid,
                        "soul": target,
                        "already_open_forced": True,
                        "label": f"Spare cowed {q['target_name']}",
                        "dialog": beg_dlg.trace_plan(["spare"]),
                    }
                )
            steps.append({"op": "assert_state", "quest_id": qid, "done": True})
            return

        # 2c. Unyielding Holder + Helper / Locked Chest (e.g. In the Stocks `979c4fccd41b`)
        elif ln.get("unyielding") == "1" and ln.get("chest_pos"):
            chest_pos = parse_vec3(ln["chest_pos"])
            if path_name == "stolen_lockpick" and chest_pos:
                steps.append(
                    {
                        "op": "travel_to",
                        "quest_id": qid,
                        "target_pos": chest_pos,
                        "allow_indoors": True,
                        "allow_private": True,
                        "stop_dist": 1.8,
                        "label": f"Walk to {q['target_name']}'s Locked Chest",
                    }
                )
                steps.append(
                    {
                        "op": "cheat",
                        "quest_id": qid,
                        "cheat_kind": "lockpick_stash",
                        "pos": chest_pos,
                        "item_class": q["item_class"],
                        "reason": "Bypass lockpicking minigame via Lua stash:Unlock()",
                    }
                )
            else:
                # Canonical: visit unyielding holder -> rebuffed -> back to giver -> helper -> key -> chest!
                if holder_dlg and target:
                    steps.append(
                        {
                            "op": "travel_to",
                            "quest_id": qid,
                            "target_soul": target,
                            "stop_dist": 2.1,
                            "label": f"Confront {q['target_name']}",
                        }
                    )
                    reb_choices = ["open", "persuade"]
                    menu_d = holder_dlg.decisions.get("menu")
                    if menu_d:
                        p_seq = next((s for s in menu_d.sequences if s.name == "persuade"), None)
                        if p_seq and p_seq.end_type != "EndDialogue" and any(s.name == "leave" for s in menu_d.sequences):
                            reb_choices.append("leave")
                    traced_reb = holder_dlg.trace_plan(reb_choices)
                    steps.append(
                        {
                            "op": "talk_skald",
                            "quest_id": qid,
                            "soul": target,
                            "label": f"Get rebuffed by {q['target_name']}",
                            "dialog": traced_reb,
                        }
                    )
                if giver_dlg and ln.get("helper_soul"):
                    steps.append(
                        {
                            "op": "travel_to",
                            "quest_id": qid,
                            "target_soul": giver,
                            "stop_dist": 2.1,
                            "label": f"Return to {q['giver_name']} after refusal",
                        }
                    )
                    traced_nam = giver_dlg.trace_plan(
                        ["report_rebuffed", "take_chest"], auto_pick_sequence="greet_rebuffed_ask"
                    )
                    steps.append(
                        {
                            "op": "talk_skald",
                            "quest_id": qid,
                            "soul": giver,
                            "label": f"Learn about {ln.get('helper_name', 'helper')} and chest",
                            "dialog": traced_nam,
                        }
                    )
                    helper_dlg = self.load_dialog(qid, "helper")
                    if helper_dlg:
                        steps.append(
                            {
                                "op": "travel_to",
                                "quest_id": qid,
                                "target_soul": ln["helper_soul"],
                                "stop_dist": 2.1,
                                "label": f"Walk to {ln.get('helper_name', ln['helper_soul'])}",
                            }
                        )
                        h_way = "key" if any(
                            s.name == "key" for d in helper_dlg.decisions.values() for s in d.sequences
                        ) else "door"
                        traced_hlp = helper_dlg.trace_plan(["open", h_way])
                        steps.append(
                            {
                                "op": "talk_skald",
                                "quest_id": qid,
                                "soul": ln["helper_soul"],
                                "label": f"Obtain chest access from {ln.get('helper_name', 'helper')}",
                                "dialog": traced_hlp,
                            }
                        )
                if chest_pos:
                    steps.append(
                        {
                            "op": "travel_to",
                            "quest_id": qid,
                            "target_pos": chest_pos,
                            "allow_indoors": True,
                            "allow_private": True,
                            "stop_dist": 1.8,
                            "label": "Walk to Chest & Loot Quest Item",
                        }
                    )
                    steps.append(
                        {
                            "op": "use_world_trigger",
                            "quest_id": qid,
                            "trigger_kind": "stash_loot",
                            "pos": chest_pos,
                            "item_class": q["item_class"],
                            "allow_indoors": True,
                            "allow_private": True,
                            "label": f"Open Chest & Take {q.get('item_name', 'item')}",
                        }
                    )

        # 2d. Find Quest (collect N items of `item_class`)
        elif kind == "find":
            count = int(ln.get("count", "1") or 1)
            spot = parse_vec3(ln.get("spot_pos", ""))
            if spot:
                steps.append(
                    {
                        "op": "travel_to",
                        "quest_id": qid,
                        "target_pos": spot,
                        "stop_dist": 3.5,
                        "label": f"Travel to gathering spot for {q['item_name']}",
                    }
                )
            steps.append(
                {
                    "op": "cheat",
                    "quest_id": qid,
                    "cheat_kind": "give_items",
                    "item_class": q["item_class"],
                    "count": count,
                    "reason": f"Seed {count} fresh {q['item_name']} in inventory",
                }
            )

        # 2e. Travel Quest (walk within sight of `target_soul`)
        elif kind == "travel" and target:
            steps.append(
                {
                    "op": "travel_to",
                    "quest_id": qid,
                    "target_soul": target,
                    "stop_dist": 6.0,
                    "label": f"Walk to observe {q['target_name']}",
                }
            )
            if ln.get("brawl_with"):
                steps.append(
                    {
                        "op": "cheat",
                        "quest_id": qid,
                        "cheat_kind": "resolve_brawl",
                        "reason": "Resolve staged brawl cleanly via Lua",
                    }
                )

        # 2f. Seek Quest (clue-holders + animal trail, e.g. Plump as a Friar)
        elif kind == "seek":
            for idx_c, clue in enumerate(q["clues"], start=1):
                if clue["blank"]:
                    continue
                clue_dlg = self.load_dialog(qid, f"clue_{idx_c}")
                if clue_dlg:
                    steps.append(
                        {
                            "op": "travel_to",
                            "quest_id": qid,
                            "target_soul": clue["soul"],
                            "stop_dist": 2.1,
                            "label": f"Walk to neighbour {clue['name']} for clue",
                        }
                    )
                    root_d = clue_dlg.decisions[clue_dlg.root_decision]
                    c_seq = root_d.sequences[0].name
                    steps.append(
                        {
                            "op": "talk_skald",
                            "quest_id": qid,
                            "soul": clue["soul"],
                            "label": f"Ask {clue['name']} about missing {q['item_name']}",
                            "dialog": clue_dlg.trace_plan([c_seq]),
                        }
                    )
                    break
            raw_pts = [
                parse_vec3(p)
                for p in (ln.get("path", "") + ";" + ln.get("spot_pos", "")).split(";")
                if parse_vec3(p)
            ]
            for w_idx, pt in enumerate(raw_pts, start=1):
                is_final = w_idx == len(raw_pts)
                steps.append(
                    {
                        "op": "travel_to",
                        "quest_id": qid,
                        "target_pos": pt,
                        "stop_dist": 1.8 if is_final else 2.6,
                        "seek_leg": w_idx,
                        "seek_final": is_final,
                        "label": f"Follow animal trail waypoint {w_idx}/{len(raw_pts)}",
                    }
                )

        # 2g. Pray / Leave / Return Spot Quests
        elif kind in ("pray", "leave", "return") and ln.get("spot_pos"):
            spot = parse_vec3(ln["spot_pos"])
            if spot:
                if ln.get("hour_from") and ln.get("hour_to"):
                    h_from = float(ln["hour_from"])
                    steps.append(
                        {
                            "op": "cheat",
                            "quest_id": qid,
                            "cheat_kind": "set_hour",
                            "hour": (h_from + 0.5) % 24.0,
                            "reason": f"Set clock inside {ln['hour_from']}-{ln['hour_to']} window",
                        }
                    )
                steps.append(
                    {
                        "op": "travel_to",
                        "quest_id": qid,
                        "target_pos": spot,
                        "stop_dist": 2.0,
                        "label": f"Travel to {ln.get('spot_text', 'spot')}",
                    }
                )
                steps.append(
                    {
                        "op": "use_world_trigger",
                        "quest_id": qid,
                        "trigger_kind": "pray_spot" if kind == "pray" else "drop_spot",
                        "pos": spot,
                        "item_class": q.get("item_class", ""),
                        "label": f"Complete {kind} interaction at spot",
                    }
                )

        # 2h. Mind Quest (3 timed check-in visits)
        elif kind == "mind" and holder_dlg and target:
            visits = int(ln.get("count", "3") or 3)
            for v in range(1, visits + 1):
                if v > 1:
                    steps.append(
                        {
                            "op": "cheat",
                            "quest_id": qid,
                            "cheat_kind": "advance_clock",
                            "hours": 6.5,
                            "reason": f"Wait 6h before check-in visit {v}/{visits}",
                        }
                    )
                steps.append(
                    {
                        "op": "travel_to",
                        "quest_id": qid,
                        "target_soul": target,
                        "stop_dist": 2.1,
                        "label": f"Walk to {q['target_name']} (visit {v}/{visits})",
                    }
                )
                all_m_seqs = {
                    s.name for d in holder_dlg.decisions.values() for s in d.sequences
                }
                if f"check{v}" in all_m_seqs:
                    check_seq = f"check{v}"
                elif f"check_{v}" in all_m_seqs:
                    check_seq = f"check_{v}"
                else:
                    check_seq = "check"
                steps.append(
                    {
                        "op": "talk_skald",
                        "quest_id": qid,
                        "soul": target,
                        "label": f"Check in on {q['target_name']} ({v}/{visits})",
                        "dialog": holder_dlg.trace_plan([check_seq]),
                    }
                )

        # 2i. Beat Fought Alternate Path
        elif kind == "beat" and path_name == "fought" and target:
            steps.append(
                {
                    "op": "travel_to",
                    "quest_id": qid,
                    "target_soul": target,
                    "stop_dist": 2.5,
                    "label": f"Walk to {q['target_name']} for brawl",
                }
            )
            steps.append(
                {
                    "op": "cheat",
                    "quest_id": qid,
                    "cheat_kind": "combat_ko",
                    "soul": target,
                    "reason": "Knock out beat target via Lua Unconscious buff (avoid combat minigame)",
                }
            )
            expected_how = "fought"

        # 2j. Standard Holder / Receiver Skald Dialogue (retrieve, ask, beat, deliver, buy)
        elif holder_dlg is not None and target:
            # Optional Counsel before Holder (e.g. Blind Pride Brother Thomas)
            counsel_dlg = self.load_dialog(qid, "counsel")
            if counsel_dlg and ln.get("counsel_soul") and path_name == "canonical":
                steps.append(
                    {
                        "op": "travel_to",
                        "quest_id": qid,
                        "target_soul": ln["counsel_soul"],
                        "stop_dist": 2.1,
                        "label": f"Travel to {ln.get('counsel_name', ln['counsel_soul'])} for counsel",
                    }
                )
                c_choices = ["open", "ask"]
                all_c_seqs = {
                    s.name: s for d in counsel_dlg.decisions.values() for s in d.sequences
                }
                for k in range(1, 8):
                    for cand in (f"more_{k}", f"ask_more_{k}"):
                        if cand in all_c_seqs:
                            c_choices.append(cand)
                steps.append(
                    {
                        "op": "talk_skald",
                        "quest_id": qid,
                        "soul": ln["counsel_soul"],
                        "label": f"Seek counsel from {ln.get('counsel_name', 'counsel')}",
                        "dialog": counsel_dlg.trace_plan(c_choices),
                    }
                )

            steps.append(
                {
                    "op": "travel_to",
                    "quest_id": qid,
                    "target_soul": target,
                    "stop_dist": 2.1,
                    "label": f"Travel to {q['target_name']}",
                }
            )
            h_choices = self._plan_standard_holder_choices(q, holder_dlg, path_name, next_qid=next_qid)
            traced_h = holder_dlg.trace_plan(h_choices, auto_pick_map=holder_auto_map)
            steps.append(
                {
                    "op": "talk_skald",
                    "quest_id": qid,
                    "soul": target,
                    "label": f"Resolve objective with {q['target_name']}",
                    "dialog": traced_h,
                }
            )

            # Dispute broker round-trip (holder -> giver -> holder)
            if "broker" in h_choices and giver_dlg is not None:
                steps.append(
                    {
                        "op": "travel_to",
                        "quest_id": qid,
                        "target_soul": giver,
                        "stop_dist": 2.1,
                        "label": f"Carry grievance back to {q['giver_name']}",
                    }
                )
                steps.append(
                    {
                        "op": "talk_skald",
                        "quest_id": qid,
                        "soul": giver,
                        "label": f"Ask {q['giver_name']} to apologise",
                        "dialog": giver_dlg.trace_plan(["apologise"], auto_pick_sequence="greet_owed"),
                    }
                )
                steps.append(
                    {
                        "op": "travel_to",
                        "quest_id": qid,
                        "target_soul": target,
                        "stop_dist": 2.1,
                        "label": f"Return to {q['target_name']} with word",
                    }
                )
                steps.append(
                    {
                        "op": "talk_skald",
                        "quest_id": qid,
                        "soul": target,
                        "label": f"Claim item via brokered agreement",
                        "dialog": holder_dlg.trace_plan(["open", "brokered"]),
                    }
                )

            # Check if deliver settles on spot (word deliver or truth_settles)
            if (kind == "deliver" and not q.get("item_class")) or (
                ln.get("truth_settles") == "1" and ("tell_truth" in h_choices or "truth" in h_choices)
            ):
                steps.append({"op": "assert_state", "quest_id": qid, "done": True})
                if next_qid and any(t["sequence"] == "next_accept" for t in traced_h["turns"]):
                    already_accepted_out.add(next_qid)
                return

        # 3. Return to Quest Giver & Turn In
        if giver_dlg is not None:
            steps.append(
                {
                    "op": "travel_to",
                    "quest_id": qid,
                    "target_soul": giver,
                    "stop_dist": 2.1,
                    "label": f"Return to {q['giver_name']} to turn in '{q['name']}'",
                }
            )
            turnin_choices = [turnin_seq]
            # Handle opinion_dec or chained next_offer_dec if turnin doesn't EndDialogue immediately
            m_dec = giver_dlg.decisions.get("menu_dec") or giver_dlg.decisions.get(giver_dlg.root_decision)
            t_seq_obj = next((s for s in (m_dec.sequences if m_dec else []) if s.name == turnin_seq), None)
            if t_seq_obj and t_seq_obj.end_type != "EndDialogue":
                if t_seq_obj.next_decision == "opinion_dec":
                    turnin_choices.append("opinion_1")
                elif t_seq_obj.next_decision == "next_offer_dec":
                    nxt_dec = giver_dlg.decisions.get("next_offer_dec")
                    if next_qid:
                        if path_name == "canonical" and nxt_dec:
                            for ns in nxt_dec.sequences:
                                if ns.name in ("next_more", "next_more_2", "next_more_3"):
                                    turnin_choices.append(ns.name)
                        turnin_choices.append("next_accept")
                        nacc_obj = next((ns for ns in (nxt_dec.sequences if nxt_dec else []) if ns.name == "next_accept"), None)
                        if nacc_obj and nacc_obj.end_type != "EndDialogue" and nacc_obj.next_decision == "next_accept_ft_dec":
                            turnin_choices.append("next_accept_ft_later")
                        already_accepted_out.add(next_qid)
                    else:
                        turnin_choices.append("next_decline")

            root_g_dec = giver_dlg.decisions.get(giver_dlg.root_decision)
            greet_seq = (
                "greet_handed"
                if (root_g_dec and any(s.name == "greet_handed" for s in root_g_dec.sequences))
                else "greet_owed"
            )
            traced_turnin = giver_dlg.trace_plan(turnin_choices, auto_pick_sequence=greet_seq)
            steps.append(
                {
                    "op": "talk_skald",
                    "quest_id": qid,
                    "soul": giver,
                    "label": f"Turn in '{q['name']}' at {q['giver_name']}",
                    "dialog": traced_turnin,
                }
            )
            if q.get("auto_next") and next_qid == q.get("auto_next"):
                already_accepted_out.add(next_qid)

        # Handle onward third-party delivery (e.g. Barking Stew)
        onward_dlg = self.load_dialog(qid, "onward")
        if onward_dlg and ln.get("onward_soul") and path_name == "canonical":
            steps.append(
                {
                    "op": "travel_to",
                    "quest_id": qid,
                    "target_soul": ln["onward_soul"],
                    "stop_dist": 2.1,
                    "label": f"Carry word onward to {ln.get('onward_name', ln['onward_soul'])}",
                }
            )
            root_onw = onward_dlg.decisions[onward_dlg.root_decision]
            steps.append(
                {
                    "op": "talk_skald",
                    "quest_id": qid,
                    "soul": ln["onward_soul"],
                    "label": f"Deliver word to {ln.get('onward_name', ln['onward_soul'])}",
                    "dialog": onward_dlg.trace_plan([root_onw.sequences[0].name]),
                }
            )

        assert_step: dict[str, Any] = {
            "op": "assert_state",
            "quest_id": qid,
            "done": True,
        }
        if expected_how:
            assert_step["how"] = expected_how
        steps.append(assert_step)

    def _plan_standard_holder_choices(
        self, q: dict[str, Any], holder_dlg: SkaldDialog, path_name: str, next_qid: str | None = None
    ) -> list[str]:
        root_d = holder_dlg.decisions[holder_dlg.root_decision]
        root_seqs = {s.name: s for s in root_d.sequences}
        choices: list[str] = []

        if q["kind"] == "deliver":
            if "hand" in root_seqs:
                choices.append("hand")
                if root_seqs["hand"].end_type != "EndDialogue":
                    sub_d = holder_dlg.decisions.get(root_seqs["hand"].next_decision)
                    if sub_d:
                        sub_map = {s.name: s for s in sub_d.sequences}
                        t_key = "tell_truth" if "tell_truth" in sub_map else ("truth" if "truth" in sub_map else sub_d.sequences[0].name)
                        choices.append(t_key)
                        t_seq = sub_map[t_key]
                        if t_seq.end_type != "EndDialogue" and t_seq.next_decision == "next_offer_dec":
                            nxt_dec = holder_dlg.decisions.get("next_offer_dec")
                            if next_qid:
                                if path_name == "canonical" and nxt_dec:
                                    for ns in nxt_dec.sequences:
                                        if ns.name in ("next_more", "next_more_2", "next_more_3"):
                                            choices.append(ns.name)
                                choices.append("next_accept")
                                nacc_obj = next((ns for ns in (nxt_dec.sequences if nxt_dec else []) if ns.name == "next_accept"), None)
                                if nacc_obj and nacc_obj.end_type != "EndDialogue" and nacc_obj.next_decision == "next_accept_ft_dec":
                                    choices.append("next_accept_ft_later")
                            else:
                                choices.append("next_decline")
                return choices

        if "open" in root_seqs:
            choices.append("open")
            menu_d = holder_dlg.decisions.get(root_seqs["open"].next_decision)
            if menu_d:
                m_names = {s.name: s for s in menu_d.sequences}
                want_way = ""
                if path_name.startswith("holder_"):
                    want_way = path_name.removeprefix("holder_")
                if want_way and want_way in m_names:
                    choices.append(want_way)
                elif "debate" in m_names:
                    choices.extend(["debate", "debate_1_sound", "debate_2_sound", "debate_3_sound"])
                elif "debate_open" in m_names:
                    choices.extend(["debate_open", "debate_1_sound", "debate_2_sound", "debate_3_sound"])
                elif "learned" in m_names:
                    choices.append("learned")
                elif "persuade" in m_names:
                    choices.append("persuade")
                elif "pay" in m_names:
                    choices.append("pay")
                elif "threaten" in m_names:
                    choices.append("threaten")
                else:
                    choices.append(menu_d.sequences[0].name)

                # Follow any post-win gift decision (e.g. `gift_persuade` -> `gift_persuade_take`)
                cur_seq = m_names.get(choices[-1])
                if cur_seq and cur_seq.end_type != "EndDialogue":
                    nxt_d = holder_dlg.decisions.get(cur_seq.next_decision)
                    if nxt_d and nxt_d.autoselect:
                        yes_s = next((s for s in nxt_d.sequences if s.name.endswith("_yes")), nxt_d.sequences[0])
                        nxt_d = holder_dlg.decisions.get(yes_s.next_decision) if yes_s.end_type != "EndDialogue" else None
                    if nxt_d and not nxt_d.autoselect:
                        take_s = next((s for s in nxt_d.sequences if s.name.endswith("_take")), None)
                        if take_s:
                            choices.append(take_s.name)
            return choices

        return [root_d.sequences[0].name]


def main() -> None:
    here = Path(__file__).resolve().parents[2]
    default_db = here.parent / "moonshine-voice-characters" / "data" / "kcd2" / "npcs.sqlite"
    if not default_db.is_file():
        default_db = here / "data" / "kcd2" / "npcs.sqlite"
    rel_mod = here / "release" / "mod" / "moonshine_names"
    tmp_mod = Path("/tmp/moonshine_names_out")
    rel_pak = rel_mod / "Data" / "moonshine_names.pak"
    tmp_pak = tmp_mod / "Data" / "moonshine_names.pak"
    if tmp_pak.is_file() and (not rel_pak.is_file() or tmp_pak.stat().st_mtime >= rel_pak.stat().st_mtime):
        default_mod = tmp_mod
    else:
        default_mod = rel_mod

    ap = argparse.ArgumentParser(description="Compile static quest definitions into in-game test plans.")
    ap.add_argument("--db", type=Path, default=default_db)
    ap.add_argument("--mod-dir", type=Path, default=default_mod)
    ap.add_argument("--quest", type=str, help="Quest ID or title substring")
    ap.add_argument("--story", action="store_true", help="Follow chained story scenes after --quest")
    ap.add_argument("--path", type=str, default="canonical", help="Path name (default: canonical)")
    ap.add_argument("--language", type=str, default="English", help="KCD2 localization language (default: English)")
    ap.add_argument("--list-paths", action="store_true", help="List available paths for --quest")
    ap.add_argument("--validate-all", action="store_true", help="Validate canonical plan compilation across quests")
    ap.add_argument("--out", type=Path, help="Output JSON path (stdout if omitted)")
    args = ap.parse_args()

    repo = QuestRepository(args.db, args.mod_dir, language=args.language)

    if args.validate_all:
        ok_cnt, err_cnt = 0, 0
        for qid in sorted(repo.quests):
            try:
                plan = repo.compile_quest_plan(qid, "canonical", include_chained_story=False)
                assert len(plan["steps"]) >= 2
                ok_cnt += 1
            except Exception as exc:
                err_cnt += 1
                print(f"WARN {qid} ({repo.quests[qid]['name']}): {exc}", file=sys.stderr)
        print(f"Validated {ok_cnt}/{len(repo.quests)} quests ({err_cnt} special/hand-branched warnings)")
        print("\nDefault-on stories:")
        for title in DEFAULT_STORIES:
            qid = repo.find_quest_by_name_or_id(title)
            chain = repo.story_chain_from(qid)
            paths = repo.list_paths(qid)
            plan = repo.compile_quest_plan(qid, "canonical", include_chained_story=True)
            print(
                f"  {title:24s} -> chain={[repo.quests[c]['name'] for c in chain]} "
                f"steps={len(plan['steps'])} alt_paths={paths}"
            )
        return

    if not args.quest:
        ap.error("--quest or --validate-all is required")

    qid = repo.find_quest_by_name_or_id(args.quest)
    if args.list_paths:
        for p in repo.list_paths(qid):
            print(p)
        return

    plan = repo.compile_quest_plan(qid, args.path, include_chained_story=args.story)
    rendered = json.dumps(plan, indent=2, ensure_ascii=False)
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(rendered + "\n", encoding="utf-8")
    else:
        print(rendered)


if __name__ == "__main__":
    main()
