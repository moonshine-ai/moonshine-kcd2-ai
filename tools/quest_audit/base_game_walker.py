#!/usr/bin/env python3
"""Load and walk shipped KCD2 base-game Skald quests into `QuestAuditContext` packets.

Reads `build/base_game_Scripts.pak` (`Quests/Final/Barbora/...`),
`../moonshine-voice-characters/data/kcd2/English_xml.pak` (`text_ui_quest.xml`,
`text_ui_dialog.xml`), and `npcs.sqlite` (`skald_character`, `npc`) so base-game
quests (`Micro`, `Activity`, `Side`, `Main`) can be evaluated by the exact same
`run_mechanical_checks`, 5-axis LLM judge, and `score_quest` pipeline as Moonshine quests.
"""

from __future__ import annotations

import dataclasses
import re
import sqlite3
import xml.etree.ElementTree as ET
import zipfile
from pathlib import Path
from typing import Any

from .graph_walker import GraphIssue, PathLine, QuestAuditContext, WalkthroughPath
from .mechanical_checks import AuditIssue
from plan_compiler import SkaldDecision, SkaldDialog, SkaldResponse, SkaldSequence

DLC_PATH_MARKERS = ("/klaster/", "brushes_with_death", "legacy_of_the_forge", "dlc")
HENRY_ROLES = {"HENRY", "JINDRA", "JINDRICH", "PLAYER"}


@dataclasses.dataclass
class BaseQuestStats:
    """Structural metrics extracted directly from a base-game quest's Skald XMLs."""
    quest_id: str
    quest_type: str              # "Micro" | "Activity" | "Side" | "Main"
    level: str                   # "kutnohorsko" | "trosecko"
    title: str
    fader_dialog_count: int
    bark_dialog_count: int
    total_decisions: int
    total_sequences: int
    spoken_turn_count: int
    silent_camera_turn_count: int
    parenthetical_count: int
    unique_speaker_count: int
    objective_count: int
    journal_log_count: int
    avg_journal_words: float
    max_journal_words: int
    avg_prompt_chars: float
    max_prompt_chars: int


def _humanize_role(role: str, role_map: dict[str, str]) -> str:
    if not role:
        return "NPC"
    if role.upper() in HENRY_ROLES:
        return "Henry"
    if role in role_map:
        return role_map[role]
    cleaned = re.sub(r"^(?:CHAR|GENERIC|KUN|KUT|TRO)_+", "", role)
    return " ".join(w.capitalize() for w in cleaned.split("_") if w)[:36] or role


def parse_base_skald_dialog(
    xml_bytes: bytes,
    loc: dict[str, str],
) -> tuple[SkaldDialog | None, dict[str, int]]:
    """Parse a base-game `<FaderDialog>`, `<ForcedDialog>`, or `<SubbrainDialog>` with localized English strings."""
    stats = {"silent_turns": 0, "parentheticals": 0, "spoken_turns": 0}
    root = ET.fromstring(xml_bytes.decode("utf-8-sig"))
    dlg_node = None
    for tag in ("FaderDialog", "ForcedDialog", "SubbrainDialog"):
        dlg_node = root.find(f".//{tag}")
        if dlg_node is not None:
            break
    if dlg_node is None:
        return None, stats
    inner = dlg_node.find("Dialogue")
    if inner is None or inner.attrib.get("TechnicalStatus") == "Disabled":
        return None, stats

    raw_decisions: dict[str, ET.Element] = {}
    for dec in inner.iter("Decision"):
        dn = dec.attrib.get("Name", "")
        if dn:
            raw_decisions[dn] = dec
    root_dec_el = inner.find("Decision")
    root_dec = root_dec_el.attrib.get("Name", "") if root_dec_el is not None else ""
    if not root_dec:
        return None, stats

    decisions: dict[str, SkaldDecision] = {}
    for dn, dec_el in raw_decisions.items():
        autoselect = dec_el.attrib.get("Autoselect", "").lower() == "true"
        seqs: list[SkaldSequence] = []
        seqs_parent = dec_el.find("Sequences")
        if seqs_parent is not None:
            for seq_el in seqs_parent.findall("Sequence"):
                econd = seq_el.attrib.get("EntryCondition", "")
                if econd.strip().upper() == "FALSE":
                    continue
                sname = seq_el.attrib.get("Name", "")
                p_el = seq_el.find("UiPrompt")
                pkey = p_el.attrib.get("StringName", "") if p_el is not None else ""
                ptxt = (loc.get(pkey) or (p_el.attrib.get("Text", "") if p_el is not None else "")).strip()
                end_type = seq_el.attrib.get("EndType", "EndDialogue")
                goto_dec = seq_el.attrib.get("GoToDecision", "")
                child_dec = seq_el.find("Decision")
                next_dec = ""
                if end_type == "Decision" and child_dec is not None:
                    next_dec = child_dec.attrib.get("Name", "")
                elif end_type == "GoTo" and goto_dec:
                    next_dec = goto_dec
                elif child_dec is not None and end_type not in ("EndDialogue", "GoTo"):
                    end_type = "Decision"
                    next_dec = child_dec.attrib.get("Name", "")

                ports = [
                    p.attrib.get("Name", "")
                    for p in seq_el.findall("./Triggers/Port")
                    if p.attrib.get("Name")
                ]
                resps: list[SkaldResponse] = []
                elems = seq_el.find("Elements")
                if elems is not None:
                    for r_el in elems.findall("Response"):
                        role = r_el.attrib.get("Role", "")
                        if r_el.find("Parenthetical") is not None:
                            stats["parentheticals"] += 1
                        t_el = r_el.find("Text")
                        if t_el is None:
                            stats["silent_turns"] += 1
                            continue
                        sn = t_el.attrib.get("StringName", "")
                        tx = (loc.get(sn) or t_el.attrib.get("Text", "")).strip()
                        if not tx:
                            stats["silent_turns"] += 1
                            continue
                        stats["spoken_turns"] += 1
                        rlen = float(r_el.attrib.get("ReferenceLength", "0") or 0.0)
                        resps.append(
                            SkaldResponse(
                                role=role,
                                speaker_kind="henry" if role.upper() in HENRY_ROLES else "npc",
                                string_name=sn,
                                text=tx,
                                ref_len=rlen,
                            )
                        )
                seqs.append(
                    SkaldSequence(
                        name=sname,
                        prompt_key=pkey,
                        prompt_text=ptxt,
                        entry_condition=econd,
                        responses=resps,
                        exit_script=seq_el.attrib.get("ExitScript", ""),
                        end_type=end_type,
                        next_decision=next_dec,
                        ports=ports,
                    )
                )
        if seqs and all(not s.prompt_text for s in seqs):
            autoselect = True
        decisions[dn] = SkaldDecision(name=dn, autoselect=autoselect, sequences=seqs)

    dlg = object.__new__(SkaldDialog)
    dlg.name = dlg_node.attrib.get("Name", "")
    dlg.root_decision = root_dec
    dlg.decisions = decisions
    return dlg, stats


def _dialog_sort_key(suffix: str) -> tuple[int, str]:
    low = suffix.lower()
    if any(k in low for k in ("zadani", "start", "intro", "uvod", "assign", "offer")):
        return (0, suffix)
    if any(k in low for k in ("odevzdani", "konec", "outro", "finish", "end", "odmena", "reward")):
        return (2, suffix)
    return (1, suffix)


def _check_dialog_graph(suffix: str, dlg: SkaldDialog) -> list[GraphIssue]:
    issues: list[GraphIssue] = []
    if not dlg.root_decision or dlg.root_decision not in dlg.decisions:
        return issues
    reachable: set[str] = set()
    stack = [dlg.root_decision]
    while stack:
        dn = stack.pop()
        if dn in reachable or dn not in dlg.decisions:
            continue
        reachable.add(dn)
        for seq in dlg.decisions[dn].sequences:
            if seq.end_type in ("Decision", "GoTo") and seq.next_decision:
                if seq.next_decision not in dlg.decisions:
                    issues.append(
                        GraphIssue(
                            kind="dangling_goto",
                            severity="blocker",
                            dialog_suffix=suffix,
                            node_name=f"{dn}.{seq.name}",
                            detail=f"Sequence `{seq.name}` jumps to missing Decision `{seq.next_decision}`.",
                        )
                    )
                elif seq.next_decision not in reachable:
                    stack.append(seq.next_decision)
    for dn in dlg.decisions:
        if dn not in reachable:
            issues.append(
                GraphIssue(
                    kind="unreachable_decision",
                    severity="minor",
                    dialog_suffix=suffix,
                    node_name=dn,
                    detail=f"Decision `{dn}` in `{suffix}` is unreachable from root `{dlg.root_decision}`.",
                )
            )
    return issues


def _sample_dialog_walks(
    suffix: str,
    dlg: SkaldDialog,
    role_map: dict[str, str],
    max_walks: int = 4,
) -> list[tuple[str, list[PathLine], set[tuple[str, str]]]]:
    """Extract up to `max_walks` distinct root-to-end conversation traces through one `<FaderDialog>`."""
    if not dlg.root_decision or dlg.root_decision not in dlg.decisions:
        return []
    walks: list[tuple[str, list[PathLine], set[tuple[str, str]]]] = []

    def dfs(
        dn: str,
        depth: int,
        acc: list[PathLine],
        vis_edges: set[tuple[str, str]],
        vis_seqs: set[tuple[str, str]],
        label_parts: list[str],
    ) -> None:
        if len(walks) >= max_walks or depth > 12 or dn not in dlg.decisions:
            if acc and len(walks) < max_walks:
                walks.append((" -> ".join(label_parts[:3]) or suffix, list(acc), set(vis_seqs)))
            return
        dec = dlg.decisions[dn]
        cands = [s for s in dec.sequences if (dn, s.name) not in vis_edges]
        if not cands:
            if acc:
                walks.append((" -> ".join(label_parts[:3]) or suffix, list(acc), set(vis_seqs)))
            return
        # Explore up to 3 distinct choices at branching menus, 1 on linear/autoselect nodes
        branch_cands = cands[:1] if dec.autoselect or len(cands) == 1 else cands[:3]
        for seq in branch_cands:
            if len(walks) >= max_walks:
                break
            next_acc = list(acc)
            next_vis = set(vis_seqs) | {(suffix, seq.name)}
            next_lbl = list(label_parts)
            if seq.prompt_text and not dec.autoselect:
                next_lbl.append(seq.prompt_text[:28])
            first_henry = True
            for r in seq.responses:
                spk = _humanize_role(r.role, role_map)
                bkind = "spoken"
                uip = ""
                if spk == "Henry" and first_henry and seq.prompt_text and not dec.autoselect:
                    bkind = "player_choice"
                    uip = seq.prompt_text
                    first_henry = False
                next_acc.append(
                    PathLine(
                        line_id="",
                        beat_kind=bkind,
                        speaker=spk,
                        text=r.text,
                        ui_prompt=uip,
                        string_name=r.string_name,
                        provenance=f"dialog.{r.string_name}" if r.string_name else f"{suffix}:{seq.name}",
                        dialog_file=f"{suffix}.xml",
                        sequence_name=seq.name,
                    )
                )
            if seq.end_type in ("Decision", "GoTo") and seq.next_decision and seq.next_decision in dlg.decisions:
                dfs(seq.next_decision, depth + 1, next_acc, vis_edges | {(dn, seq.name)}, next_vis, next_lbl)
            else:
                if next_acc:
                    walks.append((" -> ".join(next_lbl[:3]) or suffix, next_acc, next_vis))

    dfs(dlg.root_decision, 0, [], set(), set(), [])
    # Prefer substantive assignment/progression walks over 1-turn "Not now" declines for `wlist[0]` (P1_canonical)
    walks.sort(
        key=lambda w: (
            any(k in w[0].lower() for k in ("not now", "leave", "later", "no,", "forget it", "refuse")),
            -len(w[1]),
        )
    )
    return walks


class BaseGameQuestCorpus:
    """Loads localized shipped KCD2 quests from `Scripts.pak` + `English_xml.pak` + `npcs.sqlite`."""

    def __init__(self, scripts_pak: Path, english_xml_pak: Path, db_path: Path, include_dlc: bool = False):
        self.scripts_pak = scripts_pak
        self.english_xml_pak = english_xml_pak
        self.db_path = db_path
        self.include_dlc = include_dlc
        self.loc: dict[str, str] = {}
        self.role_map: dict[str, str] = {}
        self.role_profiles: dict[str, dict[str, Any]] = {}
        self.quest_entries: dict[str, dict[str, Any]] = {}
        self._load_localization()
        self._load_roles()
        self._index_quests()

    def _load_localization(self) -> None:
        with zipfile.ZipFile(self.english_xml_pak, "r") as zloc:
            for fn in ("text_ui_quest.xml", "text_ui_dialog.xml"):
                if fn not in zloc.namelist():
                    continue
                root = ET.fromstring(zloc.read(fn).decode("utf-8"))
                for row in root.findall("Row"):
                    cells = [c.text or "" for c in row.findall("Cell")]
                    if len(cells) >= 3 and cells[0]:
                        self.loc[cells[0]] = (cells[2] or cells[1] or "").strip()

    def _load_roles(self) -> None:
        conn = sqlite3.connect(f"file:{self.db_path}?mode=ro", uri=True)
        conn.row_factory = sqlite3.Row
        try:
            rows = conn.execute(
                """
                SELECT sc.skald_character_name, sc.master_role_name, sc.ui_name, sc.full_name,
                       sc.gender, sc.profession,
                       n.soul_name, n.display_name, n.social_class, n.settlement, n.occupation
                FROM skald_character sc
                LEFT JOIN npc n ON n.skald_character_name = sc.skald_character_name
                """
            ).fetchall()
            for r in rows:
                sc_name = r["skald_character_name"] or ""
                mr_name = r["master_role_name"] or ""
                disp = (r["ui_name"] or r["display_name"] or r["full_name"] or "").strip()
                keys = [k for k in (mr_name, sc_name[5:] if sc_name.startswith("char_") else "", sc_name) if k]
                for k in keys:
                    if disp and k not in self.role_map:
                        self.role_map[k] = disp
                    if k not in self.role_profiles and disp:
                        self.role_profiles[k] = {
                            "soul_name": r["soul_name"] or sc_name,
                            "full_name": disp,
                            "gender": r["gender"] or "male",
                            "occupation": r["occupation"] or r["profession"] or "townsperson",
                            "social_class": r["social_class"] or "commoner",
                            "settlement": r["settlement"] or "",
                            "public_by_day": True,
                            "card": f"Shipped KCD2 base-game character ({r['profession'] or r['social_class'] or 'NPC'}).",
                            "routines": [],
                        }
        finally:
            conn.close()

    def _index_quests(self) -> None:
        with zipfile.ZipFile(self.scripts_pak, "r") as z:
            all_names = sorted(z.namelist())
            for n in all_names:
                if not n.startswith("Quests/Final/Barbora/") or not n.endswith(".xml"):
                    continue
                if not self.include_dlc and any(m in n.lower() for m in DLC_PATH_MARKERS):
                    continue
                b = z.read(n)
                if b"<Quest " not in b:
                    continue
                root = ET.fromstring(b.decode("utf-8-sig"))
                qel = root.find("./Skald/Quest")
                if qel is None:
                    continue
                qtype = qel.attrib.get("Type", "") or "Main"
                if qtype not in ("Micro", "Activity", "Side", "Main"):
                    continue
                qname = qel.attrib.get("Name", "")
                qn_el = qel.find("./QuestName")
                sn = qn_el.attrib.get("StringName", "") if qn_el is not None else ""
                en_title = self.loc.get(sn, "")
                if not en_title:
                    continue
                sub_prefix = n[:-4] + "/"
                sub_xmls = [x for x in all_names if x.startswith(sub_prefix) and x.endswith(".xml")]
                lvl = n.split("/")[3]
                qid = f"{lvl}_{qname}" if qname in self.quest_entries else qname
                self.quest_entries[qid] = {
                    "quest_id": qid,
                    "raw_name": qname,
                    "quest_type": qtype,
                    "level": lvl,
                    "title": en_title,
                    "quest_xml_path": n,
                    "sub_xml_paths": sub_xmls,
                }

    def build_context(self, qid: str) -> tuple[QuestAuditContext, BaseQuestStats]:
        meta = self.quest_entries[qid]
        dialogs: dict[str, SkaldDialog] = {}
        raw_dialog_xmls: dict[str, str] = {}
        hail_lines: list[tuple[str, str]] = []
        asides: dict[str, tuple[str, str]] = {}
        objectives: dict[str, tuple[str, str]] = {}
        journal_logs: dict[str, tuple[str, str]] = {}
        db_text: dict[str, str] = {"name": meta["title"]}
        db_lines: dict[str, str] = {}

        silent_turns = 0
        parentheticals = 0
        spoken_turns = 0
        bark_dialogs = 0
        speaker_roles: list[str] = []
        has_reward_node = False

        with zipfile.ZipFile(self.scripts_pak, "r") as z:
            q_raw = z.read(meta["quest_xml_path"]).decode("utf-8-sig")
            q_root = ET.fromstring(q_raw)
            qel = q_root.find("./Skald/Quest")
            assert qel is not None

            qd_el = qel.find("./QuestDescription")
            if qd_el is not None:
                dsn = qd_el.attrib.get("StringName", "")
                db_text["description"] = self.loc.get(dsn, "")

            # Parse objectives and journal EnumLogs
            for obj_el in qel.findall("./Objectives/Objective"):
                oname = obj_el.attrib.get("Name", "obj")
                ln_el = obj_el.find("./LocalizedName")
                if ln_el is not None:
                    osn = ln_el.attrib.get("StringName", "")
                    otxt = self.loc.get(osn, "")
                    if otxt:
                        objectives[oname] = (osn, otxt)
                        if "objective" not in db_text:
                            db_text["objective"] = otxt
                for elog in obj_el.findall("./Logs/EnumLog"):
                    etype = elog.attrib.get("Type", "")
                    ename = elog.attrib.get("Name", "")
                    log_el = elog.find("./Log")
                    if log_el is None:
                        continue
                    lsn = log_el.attrib.get("StringName", "")
                    ltxt = self.loc.get(lsn, "")
                    if not ltxt:
                        continue
                    jkey = f"{oname}_{etype.lower()}_{ename.lower()}"
                    journal_logs[jkey] = (lsn, ltxt)
                    if etype == "Started" and "log_started" not in db_text:
                        db_text["log_started"] = ltxt
                    elif etype == "Completed":
                        # Keep updating so `db_text["log_completed"]` holds the FINAL objective's completion log,
                        # while earlier sub-objective completion logs remain in `db_lines`!
                        if "log_completed" in db_text:
                            db_lines[f"sublog_{jkey}"] = db_text["log_completed"]
                        db_text["log_completed"] = ltxt
                    elif etype in ("Canceled", "Failed") and "log_giver_dead" not in db_text:
                        db_text["log_giver_dead"] = ltxt
                    else:
                        db_lines[f"log_{jkey}"] = ltxt

            if re.search(r"GiveMoney|GiveItem|AddSoulDefaultItem|Reward|ItemDelivery", q_raw, re.I):
                has_reward_node = True

            prefix_len = len(meta["quest_xml_path"][:-4]) + 1
            for sp in meta["sub_xml_paths"]:
                sp_low = sp.lower()
                if "haste" in sp_low or "debug" in sp_low or "cheat" in sp_low:
                    continue
                sb = z.read(sp)
                if not has_reward_node and re.search(
                    rb"GiveMoney|GiveItem|AddSoulDefaultItem|Reward|ItemDelivery", sb, re.I
                ):
                    has_reward_node = True
                if b"<FaderDialog" in sb or b"<ForcedDialog" in sb or b"<SubbrainDialog" in sb:
                    rel_suf = sp[prefix_len:-4].replace("/", "__")
                    dlg, st = parse_base_skald_dialog(sb, self.loc)
                    if dlg is not None and dlg.decisions:
                        dialogs[rel_suf] = dlg
                        raw_dialog_xmls[rel_suf] = sb.decode("utf-8-sig")
                        silent_turns += st["silent_turns"]
                        parentheticals += st["parentheticals"]
                        spoken_turns += st["spoken_turns"]
                        for dec in dlg.decisions.values():
                            for seq in dec.sequences:
                                for r in seq.responses:
                                    if r.role and r.role not in speaker_roles:
                                        speaker_roles.append(r.role)
                                    if r.string_name and r.string_name not in db_lines:
                                        db_lines[r.string_name] = r.text
                elif b"<Dialog " in sb:
                    bark_dialogs += 1
                    b_root = ET.fromstring(sb.decode("utf-8-sig"))
                    for r_el in b_root.iter("Response"):
                        role = r_el.attrib.get("Role", "")
                        t_el = r_el.find("Text")
                        if t_el is None:
                            continue
                        sn = t_el.attrib.get("StringName", "")
                        tx = self.loc.get(sn, "").strip()
                        if not tx:
                            continue
                        if role.upper() in HENRY_ROLES:
                            if len(asides) < 24:
                                asides[sn or f"aside_{len(asides)}"] = (sn, tx)
                        else:
                            if role and role not in speaker_roles:
                                speaker_roles.append(role)
                            if len(hail_lines) < 24:
                                hail_lines.append((sn, tx))

        # Populate opener/accept sentinels when real player choices exist so Moonshine's
        # stock-fallback detector only fires if a quest truly has no authored player prompt.
        for dlg in dialogs.values():
            for dec in dlg.decisions.values():
                for seq in dec.sequences:
                    if seq.prompt_text and not db_lines.get("opener"):
                        db_lines["opener"] = seq.prompt_text
                        db_lines["accept"] = seq.prompt_text
                        break

        npc_roles = [r for r in speaker_roles if r.upper() not in HENRY_ROLES]
        giver_role = npc_roles[0] if npc_roles else ""
        target_role = npc_roles[1] if len(npc_roles) > 1 else ""
        giver_name = _humanize_role(giver_role, self.role_map) if giver_role else "Quest Giver"
        target_name = _humanize_role(target_role, self.role_map) if target_role else ""

        cast_profiles: dict[str, dict[str, Any]] = {}
        for idx, r_id in enumerate(npc_roles[:5]):
            slot = "giver" if idx == 0 else ("target" if idx == 1 else f"npc_{idx+1}")
            prof = self.role_profiles.get(r_id) or {
                "soul_name": r_id.lower(),
                "full_name": _humanize_role(r_id, self.role_map),
                "gender": "male",
                "occupation": "townsperson",
                "social_class": "commoner",
                "settlement": meta["level"],
                "public_by_day": True,
                "card": "Shipped KCD2 base-game NPC.",
                "routines": [],
            }
            cast_profiles[slot] = prof

        graph_issues: list[GraphIssue] = []
        ordered_sufs = sorted(dialogs.keys(), key=_dialog_sort_key)
        for suf in ordered_sufs:
            graph_issues.extend(_check_dialog_graph(suf, dialogs[suf]))

        # Build <= 12 representative WalkthroughPaths across ordered dialogs
        per_dlg_walks: list[tuple[str, list[tuple[str, list[PathLine], set[tuple[str, str]]]]]] = []
        for suf in ordered_sufs:
            w = _sample_dialog_walks(suf, dialogs[suf], self.role_map, max_walks=3)
            if w:
                per_dlg_walks.append((suf, w))

        paths: list[WalkthroughPath] = []
        covered_seqs: set[tuple[str, str]] = set()
        total_seqs = sum(
            len(dec.sequences)
            for dlg in dialogs.values()
            for dec in dlg.decisions.values()
        )

        # Path P1: Canonical end-to-end walkthrough stitching primary walk of key dialogs + Started/Completed logs
        canon_lines: list[PathLine] = []
        canon_vis: set[tuple[str, str]] = set()
        if hail_lines:
            canon_lines.append(
                PathLine("", "hail", giver_name, hail_lines[0][1], string_name=hail_lines[0][0])
            )
        if db_text.get("objective"):
            canon_lines.append(PathLine("", "objective", "Objective", db_text["objective"]))
        for suf, wlist in per_dlg_walks[:8]:
            prev_len = len(canon_lines)
            canon_lines.extend([dataclasses.replace(x) for x in wlist[0][1][:40]])
            canon_vis |= wlist[0][2]
            if prev_len <= 2 and db_text.get("log_started"):
                canon_lines.append(PathLine("", "journal", "Journal", db_text["log_started"], provenance="quest.log_started"))
        if asides:
            first_aside = next(iter(asides.values()))
            canon_lines.append(PathLine("", "aside", "Henry", first_aside[1], string_name=first_aside[0]))
        if db_text.get("log_completed"):
            canon_lines.append(PathLine("", "journal", "Journal", db_text["log_completed"], provenance="quest.log_completed"))

        if canon_lines:
            for i, pl in enumerate(canon_lines[:90], 1):
                pl.line_id = f"[P1.{i:02d}]"
            paths.append(
                WalkthroughPath(
                    path_id="P1_canonical",
                    title="Canonical Walkthrough (Start -> Investigation -> Completion)",
                    category="canonical",
                    is_canonical=True,
                    preconditions=[f"Base-game {meta['quest_type']} quest in `{meta['level']}`"],
                    lines=canon_lines[:90],
                    visited_sequences=canon_vis,
                    ending_how="completed",
                )
            )
            covered_seqs |= canon_vis

        # Alternate paths P2..P10 covering alternate branches across dialogs + Canceled/Failed journal logs
        p_idx = 2
        for suf, wlist in per_dlg_walks:
            for w_title, w_lines, w_vis in wlist[1:]:
                if p_idx > 10:
                    break
                plines = [dataclasses.replace(x) for x in w_lines[:24]]
                for i, pl in enumerate(plines, 1):
                    pl.line_id = f"[P{p_idx}.{i:02d}]"
                paths.append(
                    WalkthroughPath(
                        path_id=f"P{p_idx}_branch",
                        title=f"Branch in `{suf}` ({w_title})",
                        category="alt_way",
                        is_canonical=False,
                        preconditions=[f"Dialog `{suf}.xml`"],
                        lines=plines,
                        visited_sequences=w_vis,
                        ending_how="branch",
                    )
                )
                covered_seqs |= w_vis
                p_idx += 1

        # Also cover remaining unvisited dialogs (when > 6 dialogs exist in a larger quest)
        for suf, wlist in per_dlg_walks[6:]:
            if p_idx > 12:
                break
            w_title, w_lines, w_vis = wlist[0]
            plines = [dataclasses.replace(x) for x in w_lines[:24]]
            for i, pl in enumerate(plines, 1):
                pl.line_id = f"[P{p_idx}.{i:02d}]"
            paths.append(
                WalkthroughPath(
                    path_id=f"P{p_idx}_scene",
                    title=f"Additional Scene `{suf}` ({w_title})",
                    category="alt_way",
                    is_canonical=False,
                    preconditions=[f"Dialog `{suf}.xml`"],
                    lines=plines,
                    visited_sequences=w_vis,
                    ending_how="scene",
                )
            )
            covered_seqs |= w_vis
            p_idx += 1

        j_words = [len(tx.split()) for _sn, tx in journal_logs.values() if tx]
        p_chars = [
            len(s.prompt_text)
            for d in dialogs.values()
            for dec in d.decisions.values()
            for s in dec.sequences
            if s.prompt_text
        ]
        stats = BaseQuestStats(
            quest_id=qid,
            quest_type=meta["quest_type"],
            level=meta["level"],
            title=meta["title"],
            fader_dialog_count=len(dialogs),
            bark_dialog_count=bark_dialogs,
            total_decisions=sum(len(d.decisions) for d in dialogs.values()),
            total_sequences=total_seqs,
            spoken_turn_count=spoken_turns,
            silent_camera_turn_count=silent_turns,
            parenthetical_count=parentheticals,
            unique_speaker_count=len(speaker_roles),
            objective_count=len(objectives),
            journal_log_count=len(journal_logs),
            avg_journal_words=round(sum(j_words) / len(j_words), 1) if j_words else 0.0,
            max_journal_words=max(j_words) if j_words else 0,
            avg_prompt_chars=round(sum(p_chars) / len(p_chars), 1) if p_chars else 0.0,
            max_prompt_chars=max(p_chars) if p_chars else 0,
        )

        ctx = QuestAuditContext(
            quest_id=qid,
            name=meta["title"],
            kind=f"base_{meta['quest_type'].lower()}",
            story_id=f"warhorse_{meta['level']}",
            story_title=f"KCD2 Base Game ({meta['quest_type']})",
            story_note=f"Shipped Warhorse Studios KCD2 {meta['quest_type']} quest in {meta['level']} (`{meta['quest_xml_path']}`).",
            story_brief="",
            is_enabled=True,
            level=meta["level"],
            giver_soul=cast_profiles.get("giver", {}).get("soul_name", ""),
            giver_name=giver_name,
            target_soul=cast_profiles.get("target", {}).get("soul_name", ""),
            target_name=target_name,
            after_quest_id="",
            after_how="",
            requires_quest_id="",
            dispute=len(npc_roles) >= 2,
            reward_groschen=25 if has_reward_node else 0,
            reward_kind="scripted" if has_reward_node else "",
            reward_text="Base-game Skald reward node" if has_reward_node else "",
            reward_class="base_game_reward" if has_reward_node else "",
            pay_groschen=0,
            item_class="",
            item_name="",
            db_text=db_text,
            db_lines=db_lines,
            cast_profiles=cast_profiles,
            circle_absentees=[],
            dialogs=dialogs,
            raw_dialog_xmls=raw_dialog_xmls,
            quest_xml=q_raw,
            journal_logs=journal_logs,
            objectives=objectives,
            asides=asides,
            hail_lines=hail_lines,
            predecessor_summary=[],
            graph_issues=graph_issues,
            paths=paths,
            total_scripted_sequences=total_seqs,
            covered_scripted_sequences=len(covered_seqs),
            source_dossier=None,
            cast_bios={},
        )
        return ctx, stats
