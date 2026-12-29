#!/usr/bin/env python3
"""Symbolic Skald <FaderDialog> + quest-graph walker and basis-path extractor.

Reads compiled KCD2 mod paks (`moonshine_names.pak`, `English_xml.pak`) alongside
`npcs.sqlite` to extract:
  1. Complete Skald dialogue inventories (`giver`, `holder`, `helper`, `counsel`,
     `onward`, `clue_*`, `beg`, `taunt`, `bedside`, `followed`, `street`, `hail`, `self_*`)
     with exact `StringName` -> `(db_table, db_field)` provenance.
  2. Static graph health (unreachable decisions/sequences, dangling `GoToDecision`,
     early-exit `leave` lockout checks, empty `<Response>` turns).
  3. Representative player walkthrough paths (`Basis Paths`, <= 12 per quest) covering
     canonical full-exposition, canonical minimal-exposition (skipping optional `more`
     questions), every holder resolution way, and every giver/moral ending (`lied`,
     `fibbed`, `quiet`, `kept`, `opened`, `confess`, `abandon`, `giver_dead`).
"""

from __future__ import annotations

import copy
import dataclasses
import json
import re
import sqlite3
import sys
import xml.etree.ElementTree as ET
import zipfile
from pathlib import Path
from typing import Any

HERE = Path(__file__).resolve().parent
REPO_ROOT = HERE.parents[1]
sys.path.insert(0, str(REPO_ROOT / "tools" / "quest_test"))
from plan_compiler import DEFAULT_STORIES, QuestRepository, SkaldDecision, SkaldDialog, SkaldResponse, SkaldSequence, parse_vec3  # noqa: E402
from .source_checker import SourceCorpusResolver, StorySourceDossier

MOD_ID = "moonshine_names"
LEGACY_TEXT_COLS = {
    "name", "description", "objective", "log_started", "log_completed",
    "log_giver_dead", "offer", "thanks",
}
STRING_NAME_RE = re.compile(rf"^{MOD_ID}_q_([0-9a-f]{{12}})_([a-z0-9]+?)(?:_(.+))?$")


@dataclasses.dataclass
class Provenance:
    quest_id: str
    string_name: str
    table: str      # "npc_quest_text" | "npc_quest_lines" | "npc_knowledge" | "generated_default"
    field: str      # exact column or npc_quest_lines.field
    dialog_role: str  # "giver" | "holder" | "helper" | "counsel" | "onward" | "clue" | "self" | "journal" | "objective"


@dataclasses.dataclass
class PathLine:
    line_id: str          # e.g. "[P1.04]"
    beat_kind: str        # "hail" | "npc_greet" | "player_choice" | "spoken" | "world_action" | "aside" | "objective" | "journal" | "reward"
    speaker: str          # "Henry" | NPC display name | "Journal" | "Objective" | "World"
    text: str
    ui_prompt: str = ""
    string_name: str = ""
    provenance: str = ""  # e.g. "npc_quest_lines.opener" or "npc_quest_text.offer"
    dialog_file: str = ""
    sequence_name: str = ""


@dataclasses.dataclass
class WalkthroughPath:
    path_id: str
    title: str
    category: str         # "canonical" | "minimal_expo" | "alt_way" | "rogue_ending" | "failure"
    is_canonical: bool
    preconditions: list[str]
    lines: list[PathLine]
    visited_sequences: set[tuple[str, str]] = dataclasses.field(default_factory=set)  # (suffix, seq_name)
    ending_how: str = "truth"


@dataclasses.dataclass
class GraphIssue:
    kind: str             # "unreachable_decision" | "unreachable_sequence" | "dangling_goto" | "leave_lockout" | "empty_response"
    severity: str         # "blocker" | "major" | "minor" | "polish"
    dialog_suffix: str
    node_name: str
    detail: str
    field_hint: str = ""


@dataclasses.dataclass
class QuestAuditContext:
    quest_id: str
    name: str
    kind: str
    story_id: str
    story_title: str
    story_note: str
    story_brief: str
    is_enabled: bool
    level: str
    giver_soul: str
    giver_name: str
    target_soul: str
    target_name: str
    after_quest_id: str
    after_how: str
    requires_quest_id: str
    dispute: bool
    reward_groschen: int
    reward_kind: str
    reward_text: str
    reward_class: str
    pay_groschen: int
    item_class: str
    item_name: str
    db_text: dict[str, str]          # npc_quest_text cols
    db_lines: dict[str, str]         # npc_quest_lines fields
    cast_profiles: dict[str, dict[str, Any]]
    circle_absentees: list[dict[str, str]]
    dialogs: dict[str, SkaldDialog]  # suffix -> SkaldDialog
    raw_dialog_xmls: dict[str, str]  # suffix -> raw XML string
    quest_xml: str                   # q_<head>.xml
    journal_logs: dict[str, tuple[str, str]]     # enum_state_lower -> (string_name, text)
    objectives: dict[str, tuple[str, str]]       # obj_key -> (string_name, text)
    asides: dict[str, tuple[str, str]]           # key -> (string_name, text)
    hail_lines: list[tuple[str, str]]            # [(string_name, text)]
    predecessor_summary: list[str]               # compact lines from `after_quest_id`
    graph_issues: list[GraphIssue]
    paths: list[WalkthroughPath]
    total_scripted_sequences: int
    covered_scripted_sequences: int
    source_dossier: StorySourceDossier | None = None
    cast_bios: dict[str, Any] = dataclasses.field(default_factory=dict)


def resolve_provenance(
    string_name: str,
    qid: str,
    db_text: dict[str, str],
    db_lines: dict[str, str],
    text_val: str = "",
) -> Provenance:
    """Map an emitted Skald StringName back to the exact SQLite table & field."""
    if not string_name:
        return Provenance(qid, "", "generated_default", "", "other")
    m = STRING_NAME_RE.match(string_name)
    if not m:
        return Provenance(qid, string_name, "generated_default", string_name, "other")

    owner_qid, prefix, rest = m.group(1), m.group(2), m.group(3) or ""
    if prefix == "gv":
        # Giver fields map either to npc_quest_text (offer, thanks) or npc_quest_lines
        field_map = {
            "turnin": "report",
            "auto_next_offer": "offer",
        }
        cand = field_map.get(rest, rest)
        if cand in ("offer", "thanks") and db_text.get(cand):
            return Provenance(owner_qid, string_name, "npc_quest_text", cand, "giver")
        if cand in db_lines:
            return Provenance(owner_qid, string_name, "npc_quest_lines", cand, "giver")
        if rest in db_lines:
            return Provenance(owner_qid, string_name, "npc_quest_lines", rest, "giver")
        # Stock default fallback (e.g. missing opener / accept / turnin / give_up_reply)
        return Provenance(owner_qid, string_name, "npc_quest_lines", cand, "giver")

    if prefix == "holder":
        if rest in db_lines:
            return Provenance(owner_qid, string_name, "npc_quest_lines", rest, "holder")
        return Provenance(owner_qid, string_name, "npc_quest_lines", rest, "holder")

    if prefix in ("helper", "counsel", "onward", "alt"):
        full_f = f"{prefix}_{rest}" if rest else prefix
        if full_f in db_lines:
            return Provenance(owner_qid, string_name, "npc_quest_lines", full_f, prefix)
        if rest in db_lines:
            return Provenance(owner_qid, string_name, "npc_quest_lines", rest, prefix)
        return Provenance(owner_qid, string_name, "npc_quest_lines", full_f, prefix)

    if prefix == "clue":
        return Provenance(owner_qid, string_name, "npc_knowledge", f"clue_{rest}", "clue")

    if prefix == "self":
        for cand in (f"aside:{rest}", f"inspect_aside_{rest}", f"stakeout_{rest}_aside", rest, "inspect_aside"):
            if cand in db_lines:
                return Provenance(owner_qid, string_name, "npc_quest_lines", cand, "self")
        return Provenance(owner_qid, string_name, "npc_quest_lines", f"aside:{rest}", "self")

    if prefix == "log":
        col = f"log_{rest}"
        if col in ("log_started", "log_completed", "log_giver_dead"):
            return Provenance(owner_qid, string_name, "npc_quest_text", col, "journal")
        return Provenance(owner_qid, string_name, "npc_quest_lines", col, "journal")

    if prefix == "objective":
        if not rest:
            return Provenance(owner_qid, string_name, "npc_quest_text", "objective", "objective")
        return Provenance(owner_qid, string_name, "npc_quest_lines", f"objective_{rest}", "objective")

    if prefix in ("spare", "kill", "taunt"):
        cand = prefix if prefix in db_lines else f"{prefix}_{rest}"
        return Provenance(owner_qid, string_name, "npc_quest_lines", cand, "holder")

    return Provenance(owner_qid, string_name, "npc_quest_lines", f"{prefix}_{rest}".strip("_"), "other")


def is_freeform_node(name: str) -> bool:
    return name in ("loop", "pick", "freeform") or name.startswith(("hold_", "face_", "stay_", "go_"))


class ModQuestCorpus:
    """Loads all 86 quests, cast bios/routines, and compiled Skald XMLs for auditing."""

    def __init__(self, db_path: Path, mod_dir: Path):
        self.db_path = db_path
        self.mod_dir = mod_dir
        self.repo = QuestRepository(db_path, mod_dir)
        self.conn = self.repo.conn
        self.pak_zf = self.repo.pak_zf
        self.pak_names = self.repo.pak_names

        self.lua_source = ""
        lua_rel = f"Scripts/mods/{MOD_ID}.lua"
        if lua_rel in self.pak_names:
            self.lua_source = self.pak_zf.read(lua_rel).decode("utf-8", errors="replace")

        self.enabled_qids = self._compute_enabled_qids()
        self.stories_by_qid: dict[str, dict[str, Any]] = {}
        self.absentees_by_circle: dict[str, list[dict[str, str]]] = {}
        self._load_story_and_circle_meta()
        self.npc_profiles = self._load_npc_profiles()
        self.source_resolver = SourceCorpusResolver()
        from .bio_checker import BioCorpusLoader
        self.bio_loader = BioCorpusLoader(self.conn)

    def _compute_enabled_qids(self) -> set[str]:
        qids = sorted(self.repo.quests.keys())
        adj: dict[str, set[str]] = {q: set() for q in qids}
        for a in qids:
            qa = self.repo.quests[a]
            for b in qids:
                if a == b:
                    continue
                qb = self.repo.quests[b]
                if qa.get("after_quest_id") and qa["after_quest_id"] == b:
                    adj[a].add(b)
                    adj[b].add(a)
                if (
                    qa.get("chain_id")
                    and qa["chain_id"] == qb.get("chain_id")
                    and int(qa.get("chain_order") or 0) == int(qb.get("chain_order") or 0) + 1
                ):
                    adj[a].add(b)
                    adj[b].add(a)
        enabled: set[str] = set()
        for title in DEFAULT_STORIES:
            try:
                seed = self.repo.find_quest_by_name_or_id(title)
            except KeyError:
                continue
            stack = [seed]
            while stack:
                cur = stack.pop()
                if cur in enabled:
                    continue
                enabled.add(cur)
                stack.extend(adj[cur] - enabled)
        return enabled

    def _load_story_and_circle_meta(self) -> None:
        cur = self.conn.cursor()
        tables = {r[0] for r in cur.execute("SELECT name FROM sqlite_master WHERE type='table'")}
        circle_stories: dict[str, dict[str, Any]] = {}
        story_by_id: dict[str, dict[str, Any]] = {}
        if "npc_circle_deal" in tables:
            for r in cur.execute("SELECT circle_id, story FROM npc_circle_deal WHERE story IS NOT NULL"):
                try:
                    st = json.loads(r["story"])
                    st["circle_id"] = r["circle_id"]
                    circle_stories[r["circle_id"]] = st
                    if st.get("id"):
                        story_by_id[st["id"]] = st
                except Exception:
                    pass
        if "npc_absentee" in tables:
            for r in cur.execute("SELECT circle_id, name, station, why_unmeetable, to_the_circle FROM npc_absentee"):
                self.absentees_by_circle.setdefault(r["circle_id"], []).append(dict(r))

        if "npc_slate" in tables:
            for r in cur.execute("SELECT * FROM npc_slate"):
                rd = dict(r)
                qid = rd.get("quest_id")
                if not qid or qid not in self.repo.quests:
                    continue
                cid = rd.get("circle_id") or ""
                sid = rd.get("story_id") or ""
                st = story_by_id.get(sid) or circle_stories.get(cid) or {}
                self.stories_by_qid[qid] = {
                    "circle_id": cid or st.get("circle_id", ""),
                    "story_id": sid or st.get("id", qid),
                    "story_title": st.get("title") or self.repo.quests[qid]["name"],
                    "story_note": st.get("note", ""),
                    "story_role": rd.get("story_role", ""),
                    "reward_kind": rd.get("reward_kind", ""),
                    "reward_text": rd.get("reward_text", ""),
                    "dispute": bool(rd.get("dispute", 0)),
                }

    def _load_npc_profiles(self) -> dict[str, dict[str, Any]]:
        cur = self.conn.cursor()
        tables = {r[0] for r in cur.execute("SELECT name FROM sqlite_master WHERE type='table'")}
        profiles: dict[str, dict[str, Any]] = {}
        has_person = "npc_person" in tables
        has_day = "npc_day_place" in tables
        has_trade = "npc_trade" in tables

        trades: dict[str, str] = {}
        if has_trade:
            trades = {r[0]: r[1] for r in cur.execute("SELECT soul_name, trade FROM npc_trade")}

        day_places: dict[str, dict[str, Any]] = {}
        if has_day:
            for r in cur.execute("SELECT soul_name, cls_11, cls_12, cls_14, cls_12n, public_by_day FROM npc_day_place"):
                day_places[r["soul_name"]] = dict(r)

        persons: dict[str, dict[str, Any]] = {}
        if has_person:
            for r in cur.execute("SELECT soul_name, self_account, card FROM npc_person"):
                persons[r["soul_name"]] = dict(r)

        for r in cur.execute(
            """
            SELECT n.soul_name, n.gender, COALESCE(n.occupation, '') AS occupation,
                   COALESCE(n.social_class, '') AS social_class,
                   COALESCE(n.region, '') AS region, COALESCE(n.settlement, '') AS settlement,
                   COALESCE(n.is_named, 0) AS is_named, COALESCE(n.voice_group_name, '') AS voice_group,
                   COALESCE(g.full_name, n.display_name, n.soul_name) AS full_name,
                   COALESCE(g.pool, '') AS name_pool
            FROM npc n
            LEFT JOIN generated_name g USING (soul_id)
            """
        ):
            sn = r["soul_name"]
            profiles[sn] = {
                "soul_name": sn,
                "full_name": r["full_name"],
                "gender": r["gender"] or "",
                "occupation": trades.get(sn) or r["occupation"] or "",
                "raw_occupation": r["occupation"] or "",
                "social_class": r["social_class"] or "",
                "region": r["region"] or "",
                "settlement": r["settlement"] or "",
                "is_vanilla_named": bool(r["is_named"] and not r["name_pool"]),
                "name_pool": r["name_pool"] or "",
                "self_account": persons.get(sn, {}).get("self_account", ""),
                "card": persons.get(sn, {}).get("card", ""),
                "public_by_day": day_places.get(sn, {}).get("public_by_day"),
                "pos": self.repo.soul_fallback_pos(sn),
                "routines": [],
            }

        if "npc_routine" in tables:
            # Load routines only for quest-relevant NPCs to stay fast
            quest_souls: set[str] = set()
            for q in self.repo.quests.values():
                quest_souls.add(q.get("giver_soul") or "")
                quest_souls.add(q.get("target_soul") or "")
                for fk in ("helper_soul", "counsel_soul", "onward_soul", "warn_soul", "seen_with", "alt_soul"):
                    quest_souls.add(q["lines"].get(fk, ""))
            quest_souls.discard("")
            if quest_souls:
                ph = ",".join("?" * len(quest_souls))
                for r in cur.execute(
                    f"""
                    SELECT soul_name, start_min, end_min, activity_family, COALESCE(place_name, '') AS place_name
                    FROM npc_routine
                    WHERE is_default = 1 AND soul_name IN ({ph})
                    ORDER BY soul_name, slot
                    """,
                    tuple(quest_souls),
                ):
                    if r["soul_name"] in profiles:
                        profiles[r["soul_name"]]["routines"].append(dict(r))

        return profiles

    def _run_head_qid(self, qid: str) -> str:
        cur = qid
        seen = {qid}
        while True:
            q = self.repo.quests[cur]
            aft = q.get("after_quest_id") or ""
            if aft and aft in self.repo.quests and self.repo.quests[aft]["giver_soul"] == q["giver_soul"]:
                if aft in seen:
                    break
                seen.add(aft)
                cur = aft
            else:
                break
        return cur

    def build_context(self, qid: str, include_predecessor: bool = True) -> QuestAuditContext:
        q = self.repo.quests[qid]
        ln = dict(q["lines"])
        lvl = self.repo.level_for_quest(qid)
        st_meta = self.stories_by_qid.get(qid, {})
        cid = st_meta.get("circle_id", "")

        db_text = {k: (q.get(k) or "") for k in LEGACY_TEXT_COLS}

        # Discover all XML files belonging to this quest
        dialogs: dict[str, SkaldDialog] = {}
        raw_xmls: dict[str, str] = {}
        asides: dict[str, tuple[str, str]] = {}
        hail_lines: list[tuple[str, str]] = []

        prefix = f"Quests/{MOD_ID}/{lvl}/q_{qid}_"
        for pak_entry in sorted(self.pak_names):
            if not pak_entry.startswith(prefix) or not pak_entry.endswith(".xml"):
                continue
            suffix = pak_entry[len(prefix) : -4]
            raw_bytes = self.pak_zf.read(pak_entry)
            raw_str = raw_bytes.decode("utf-8-sig", errors="replace")
            raw_xmls[suffix] = raw_str
            if suffix.startswith("self_"):
                akey = suffix.removeprefix("self_")
                root = ET.fromstring(raw_str)
                t_el = root.find(".//Response/Text")
                if t_el is not None:
                    asides[akey] = (t_el.attrib.get("StringName", ""), t_el.attrib.get("Text", ""))
            elif suffix == "hail":
                root = ET.fromstring(raw_str)
                for t_el in root.findall(".//Response/Text"):
                    hail_lines.append((t_el.attrib.get("StringName", ""), t_el.attrib.get("Text", "")))
            else:
                try:
                    dialogs[suffix] = SkaldDialog(raw_bytes)
                except ValueError:
                    pass

        # Load quest graph XML (head of same-giver run)
        head_qid = self._run_head_qid(qid)
        qxml_rel = f"Quests/{MOD_ID}/{lvl}/q_{head_qid}.xml"
        quest_xml = self.pak_zf.read(qxml_rel).decode("utf-8-sig", errors="replace") if qxml_rel in self.pak_names else ""

        # Extract localized journal logs & objectives for `qid` from English_xml.pak (`ui_strings`)
        journal_logs: dict[str, tuple[str, str]] = {}
        objectives: dict[str, tuple[str, str]] = {}
        log_prefix = f"{MOD_ID}_q_{qid}_log_"
        obj_prefix = f"{MOD_ID}_q_{qid}_objective"
        for k_ui, v_ui in self.repo.ui_strings.items():
            if k_ui.startswith(log_prefix):
                lkey = k_ui[len(log_prefix) :]
                journal_logs[lkey] = (k_ui, v_ui)
            elif k_ui == obj_prefix:
                objectives["main"] = (k_ui, v_ui)
            elif k_ui.startswith(obj_prefix + "_"):
                okey = k_ui[len(obj_prefix) + 1 :]
                objectives[okey] = (k_ui, v_ui)

        # Fallback to DB columns if any standard log wasn't in ui_strings
        for base_k in ("started", "completed", "giver_dead"):
            if base_k not in journal_logs and db_text.get(f"log_{base_k}"):
                journal_logs[base_k] = (f"{log_prefix}{base_k}", db_text[f"log_{base_k}"])

        # Gather cast profiles
        cast_profiles: dict[str, dict[str, Any]] = {}
        for role_k, sn in (
            ("giver", q.get("giver_soul") or ""),
            ("target", q.get("target_soul") or ""),
            ("helper", ln.get("helper_soul", "")),
            ("counsel", ln.get("counsel_soul", "")),
            ("onward", ln.get("onward_soul", "")),
            ("warn", ln.get("warn_soul", "")),
            ("witness", ln.get("seen_with", "")),
            ("alt", ln.get("alt_soul", "")),
        ):
            if sn and sn in self.npc_profiles:
                cast_profiles[role_k] = self.npc_profiles[sn]
        for idx_c, clue in enumerate(q.get("clues", []), start=1):
            csn = clue["soul"]
            if csn in self.npc_profiles:
                cast_profiles[f"clue_{idx_c}"] = self.npc_profiles[csn]

        cast_bios: dict[str, Any] = {}
        for role_k, prof in cast_profiles.items():
            bd = self.bio_loader.load_dossier(prof["soul_name"], role_k)
            if bd is not None:
                cast_bios[role_k] = bd

        # Predecessor summary across the full ancestor chain (oldest scene first)
        pred_summary: list[str] = []
        aft_id = q.get("after_quest_id") or ""
        if include_predecessor and aft_id and aft_id in self.repo.quests:
            chain_ancestors: list[tuple[str, str]] = []
            cur_anc = aft_id
            cur_how = q.get("after_how") or "truth"
            seen_anc = {qid}
            while cur_anc and cur_anc in self.repo.quests and cur_anc not in seen_anc:
                seen_anc.add(cur_anc)
                chain_ancestors.append((cur_anc, cur_how))
                anc_q = self.repo.quests[cur_anc]
                cur_how = anc_q.get("after_how") or "truth"
                cur_anc = anc_q.get("after_quest_id") or ""
            for anc_id, anc_how in reversed(chain_ancestors):
                pred_ctx = self.build_context(anc_id, include_predecessor=False)
                want_hows = {h.strip() for h in (anc_how or "truth").split("|") if h.strip()}
                matched_path = next(
                    (p for p in pred_ctx.paths if p.ending_how in want_hows or ("truth" in want_hows and p.is_canonical)),
                    pred_ctx.paths[0] if pred_ctx.paths else None,
                )
                if matched_path:
                    pred_summary.append(
                        f"Predecessor Scene `{anc_id}` (*{pred_ctx.name}*, giver={pred_ctx.giver_name}, target={pred_ctx.target_name}, ended via `{anc_how or 'any'}`):"
                    )
                    for pl in matched_path.lines:
                        if pl.beat_kind in ("spoken", "npc_greet", "journal", "aside"):
                            pred_summary.append(f"  - **{pl.speaker}**: {pl.text}")

        # Static graph & lockout analysis
        graph_issues, all_scripted_seqs = self._analyze_dialogs_static(qid, dialogs, raw_xmls, db_text, ln)

        # Build representative basis paths covering canonical, minimal-expo, alt ways, and endings
        paths = self._extract_basis_paths(
            qid=qid,
            q=q,
            db_text=db_text,
            db_lines=ln,
            dialogs=dialogs,
            journal_logs=journal_logs,
            objectives=objectives,
            asides=asides,
            hail_lines=hail_lines,
        )
        covered: set[tuple[str, str]] = set()
        for p in paths:
            covered |= p.visited_sequences

        try:
            pay_gr = int((ln.get("pay_groschen") or "0").strip())
        except ValueError:
            pay_gr = 0

        sid_val = st_meta.get("story_id") or qid
        st_title_val = st_meta.get("story_title") or q["name"]
        dossier = self.source_resolver.get_story_dossier(sid_val, st_title_val)

        return QuestAuditContext(
            quest_id=qid,
            name=q["name"],
            kind=q["kind"],
            story_id=sid_val,
            story_title=st_title_val,
            story_note=st_meta.get("story_note", ""),
            story_brief=st_meta.get("story_role", ""),
            is_enabled=(qid in self.enabled_qids),
            level=lvl,
            giver_soul=q.get("giver_soul") or "",
            giver_name=q.get("giver_name") or "",
            target_soul=q.get("target_soul") or "",
            target_name=q.get("target_name") or "",
            after_quest_id=aft_id,
            after_how=q.get("after_how") or "",
            requires_quest_id=q.get("requires_quest_id") or "",
            dispute=bool(st_meta.get("dispute") or q.get("dispute")),
            reward_groschen=int(q.get("reward_groschen") or 0),
            reward_kind=st_meta.get("reward_kind", ""),
            reward_text=st_meta.get("reward_text", ""),
            reward_class=ln.get("reward_class", ""),
            pay_groschen=pay_gr,
            item_class=q.get("item_class") or "",
            item_name=q.get("item_name") or "",
            db_text=db_text,
            db_lines=ln,
            cast_profiles=cast_profiles,
            circle_absentees=self.absentees_by_circle.get(cid, []),
            dialogs=dialogs,
            raw_dialog_xmls=raw_xmls,
            quest_xml=quest_xml,
            journal_logs=journal_logs,
            objectives=objectives,
            asides=asides,
            hail_lines=hail_lines,
            predecessor_summary=pred_summary,
            graph_issues=graph_issues,
            paths=paths,
            total_scripted_sequences=len(all_scripted_seqs),
            covered_scripted_sequences=len(covered & all_scripted_seqs),
            source_dossier=dossier,
            cast_bios=cast_bios,
        )

    def _analyze_dialogs_static(
        self,
        qid: str,
        dialogs: dict[str, SkaldDialog],
        raw_xmls: dict[str, str],
        db_text: dict[str, str],
        db_lines: dict[str, str],
    ) -> tuple[list[GraphIssue], set[tuple[str, str]]]:
        issues: list[GraphIssue] = []
        scripted_seqs: set[tuple[str, str]] = set()

        for suf, dlg in sorted(dialogs.items()):
            # Check unwrapped `dec1` sequences for empty `<Response />` on greet_offer / greet_owed
            if suf == "giver" and dlg.root_decision in dlg.decisions:
                root_d = dlg.decisions[dlg.root_decision]
                for gseq in root_d.sequences:
                    if gseq.name == "greet_offer" and not gseq.responses:
                        issues.append(
                            GraphIssue(
                                kind="empty_response",
                                severity="polish",
                                dialog_suffix=suf,
                                node_name="greet_offer",
                                detail="Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu).",
                                field_hint="npc_quest_lines.greet_offer",
                            )
                        )
                    elif gseq.name == "greet_owed" and not gseq.responses:
                        issues.append(
                            GraphIssue(
                                kind="empty_response",
                                severity="minor",
                                dialog_suffix=suf,
                                node_name="greet_owed",
                                detail="Return-visit `greet_owed` sequence has an empty `<Response />`.",
                                field_hint="npc_quest_lines.greet_owed",
                            )
                        )

            # BFS from root_decision + any sibling GoTo targets referenced by sequences
            reachable_decs: set[str] = set()
            queue = [dlg.root_decision] if dlg.root_decision else []
            while queue:
                dn = queue.pop(0)
                if not dn or dn in reachable_decs:
                    continue
                if dn not in dlg.decisions:
                    issues.append(
                        GraphIssue(
                            kind="dangling_goto",
                            severity="blocker",
                            dialog_suffix=suf,
                            node_name=dn,
                            detail=f"Dialogue transitions to missing `<Decision Name={dn!r}>` (causes WHGame.dll crash on load/activation).",
                        )
                    )
                    continue
                reachable_decs.add(dn)
                dec = dlg.decisions[dn]
                for seq in dec.sequences:
                    if is_freeform_node(dn) or is_freeform_node(seq.name):
                        continue
                    if not seq.name.endswith("__c"):
                        scripted_seqs.add((suf, seq.name))
                    if seq.end_type in ("Decision", "GoTo") and seq.next_decision:
                        if seq.next_decision not in dlg.decisions:
                            issues.append(
                                GraphIssue(
                                    kind="dangling_goto",
                                    severity="blocker",
                                    dialog_suffix=suf,
                                    node_name=f"{dn}.{seq.name}",
                                    detail=f"Sequence `{seq.name}` targets missing Decision `{seq.next_decision}`.",
                                )
                            )
                        elif seq.next_decision not in reachable_decs and not is_freeform_node(seq.next_decision):
                            queue.append(seq.next_decision)

            # Check unreachable non-freeform decisions
            for dn, dec in dlg.decisions.items():
                if is_freeform_node(dn):
                    continue
                if dn not in reachable_decs:
                    issues.append(
                        GraphIssue(
                            kind="unreachable_decision",
                            severity="major",
                            dialog_suffix=suf,
                            node_name=dn,
                            detail=f"Decision `{dn}` in `{suf}` XML cannot be reached from root `{dlg.root_decision}`.",
                        )
                    )

            # Check early-exit `leave` lockout safety on holder/helper/counsel menus:
            # If a non-terminal sequence sets a permanent gvar or triggers `handover` on `leave`, flag it.
            for dn, dec in dlg.decisions.items():
                if is_freeform_node(dn):
                    continue
                for seq in dec.sequences:
                    if seq.name == "leave" and ("handover" in seq.ports or "QuestHolderGave" in seq.exit_script):
                        issues.append(
                            GraphIssue(
                                kind="leave_lockout",
                                severity="blocker",
                                dialog_suffix=suf,
                                node_name=f"{dn}.{seq.name}",
                                detail="Back-out `leave` choice fires `handover` / `QuestHolderGave`, locking out the menu.",
                            )
                        )
                    # Check if root `open` sets `!ThisSequenceUsed()` without any fallback root sequence when player leaves menu!
                    if dn == dlg.root_decision and seq.name == "open" and "!ThisSequenceUsed()" in seq.entry_condition:
                        other_roots = [s for s in dec.sequences if s.name != "open" and not is_freeform_node(s.name)]
                        if not other_roots:
                            issues.append(
                                GraphIssue(
                                    kind="leave_lockout",
                                    severity="blocker",
                                    dialog_suffix=suf,
                                    node_name=f"{dn}.open",
                                    detail="Root `open` has `!ThisSequenceUsed()` with no return-visit root sequence — backing out via `leave` permanently locks out talking to this NPC.",
                                )
                            )

        return issues, scripted_seqs

    def _extract_basis_paths(
        self,
        qid: str,
        q: dict[str, Any],
        db_text: dict[str, str],
        db_lines: dict[str, str],
        dialogs: dict[str, SkaldDialog],
        journal_logs: dict[str, tuple[str, str]],
        objectives: dict[str, tuple[str, str]],
        asides: dict[str, tuple[str, str]],
        hail_lines: list[tuple[str, str]],
    ) -> list[WalkthroughPath]:
        """Construct structured end-to-end player walkthrough paths directly from the Skald XMLs."""
        giver_dlg = dialogs.get("giver")
        holder_dlg = dialogs.get("holder")
        helper_dlg = dialogs.get("helper")
        counsel_dlg = dialogs.get("counsel")
        onward_dlg = dialogs.get("onward")
        alt_dlg = dialogs.get("alt")
        beg_dlg = dialogs.get("beg")

        giver_speaker = q.get("giver_name") or q.get("giver_soul") or "Giver"
        holder_speaker = q.get("target_name") or q.get("target_soul") or "Target"
        helper_speaker = db_lines.get("helper_name") or db_lines.get("helper_soul") or "Helper"
        counsel_speaker = db_lines.get("counsel_name") or db_lines.get("counsel_soul") or "Counsel"
        onward_speaker = db_lines.get("onward_name") or db_lines.get("onward_soul") or "Onward"
        alt_speaker = db_lines.get("alt_name") or db_lines.get("alt_soul") or "Alt"

        paths: list[WalkthroughPath] = []

        def fmt_prov(sn: str) -> str:
            p = resolve_provenance(sn, qid, db_text, db_lines)
            base = f"{p.table}.{p.field}" if p.field else p.table
            if p.quest_id and p.quest_id != qid:
                return f"{p.quest_id}:{base}"
            return base

        def trace_dialog_custom(
            dlg: SkaldDialog,
            choices: list[str],
            auto_pick: str | None = None,
            auto_map: dict[str, str] | None = None,
            expect_pass: bool = True,
        ) -> dict[str, Any]:
            cur_dec_name = dlg.root_decision
            pre_responses: list[dict[str, Any]] = []
            turns: list[dict[str, Any]] = []
            choice_idx = 0
            guard = 0
            auto_visit_counts: dict[str, int] = {}
            while cur_dec_name and guard < 40:
                guard += 1
                dec = dlg.decisions.get(cur_dec_name)
                if dec is None:
                    raise KeyError(f"Decision {cur_dec_name!r} not found in {dlg.name}")
                if dec.autoselect:
                    visit_n = auto_visit_counts.get(cur_dec_name, 0)
                    auto_visit_counts[cur_dec_name] = visit_n + 1
                    chosen: SkaldSequence | None = None
                    if auto_map and cur_dec_name in auto_map:
                        want_a = auto_map[cur_dec_name]
                        chosen = next((s for s in dec.sequences if s.name == want_a), None)
                    if chosen is None and not turns and auto_pick:
                        chosen = next((s for s in dec.sequences if s.name == auto_pick), None)
                    if chosen is None:
                        want_suf = "_yes" if expect_pass else "_no"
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
                        break
                    cur_dec_name = chosen.next_decision
                    continue
                if choice_idx >= len(choices):
                    break
                want = choices[choice_idx]
                choice_idx += 1
                chosen = next((s for s in dec.sequences if s.name == want), None)
                if chosen is None:
                    raise ValueError(f"Sequence {want!r} not in {cur_dec_name!r}")
                turns.append(
                    {
                        "decision": cur_dec_name,
                        "sequence": chosen.name,
                        "prompt_key": chosen.prompt_key,
                        "prompt_text": chosen.prompt_text,
                        "responses": [dataclasses.asdict(r) for r in chosen.responses],
                        "exit_script": chosen.exit_script,
                        "ports": list(chosen.ports),
                        "ends_dialog": chosen.end_type == "EndDialogue",
                    }
                )
                if chosen.end_type == "EndDialogue":
                    break
                cur_dec_name = chosen.next_decision
            return {"dialog_name": dlg.name, "opening_responses": pre_responses, "turns": turns}

        def append_traced_dialog(
            lines_out: list[PathLine],
            visited_out: set[tuple[str, str]],
            suf: str,
            dlg: SkaldDialog,
            npc_name: str,
            choices: list[str],
            auto_pick: str | None = None,
            auto_map: dict[str, str] | None = None,
            expect_pass: bool = True,
            path_idx: int = 1,
        ) -> bool:
            try:
                traced = trace_dialog_custom(dlg, choices, auto_pick=auto_pick, auto_map=auto_map, expect_pass=expect_pass)
            except Exception:
                return False
            if auto_pick:
                visited_out.add((suf, auto_pick))
            for r in traced.get("opening_responses", []):
                sn = r.get("string_name", "")
                lines_out.append(
                    PathLine(
                        line_id=f"[P{path_idx}.{len(lines_out)+1:02d}]",
                        beat_kind="npc_greet",
                        speaker="Henry" if r.get("speaker_kind") == "henry" else npc_name,
                        text=r.get("text", ""),
                        string_name=sn,
                        provenance=fmt_prov(sn),
                        dialog_file=f"q_{qid}_{suf}.xml",
                        sequence_name=auto_pick or dlg.root_decision,
                    )
                )
            for t in traced.get("turns", []):
                seq_nm = t["sequence"]
                visited_out.add((suf, seq_nm))
                ptxt = t.get("prompt_text", "")
                pkey = t.get("prompt_key", "")
                resps = t.get("responses", [])
                # Show UI prompt if it differs meaningfully from Henry's first spoken line or if there are no responses
                first_henry = next((r["text"] for r in resps if r.get("speaker_kind") == "henry"), "")
                for r_i, r in enumerate(resps):
                    sn = r.get("string_name", "")
                    spk = "Henry" if r.get("speaker_kind") == "henry" else npc_name
                    lines_out.append(
                        PathLine(
                            line_id=f"[P{path_idx}.{len(lines_out)+1:02d}]",
                            beat_kind="spoken",
                            speaker=spk,
                            text=r.get("text", ""),
                            ui_prompt=ptxt if (r_i == 0 and spk == "Henry") else "",
                            string_name=sn,
                            provenance=fmt_prov(sn),
                            dialog_file=f"q_{qid}_{suf}.xml",
                            sequence_name=seq_nm,
                        )
                    )
                if not resps and ptxt:
                    lines_out.append(
                        PathLine(
                            line_id=f"[P{path_idx}.{len(lines_out)+1:02d}]",
                            beat_kind="player_choice",
                            speaker="Henry",
                            text=ptxt,
                            ui_prompt=ptxt,
                            string_name=pkey,
                            provenance=fmt_prov(pkey),
                            dialog_file=f"q_{qid}_{suf}.xml",
                            sequence_name=seq_nm,
                        )
                    )
            return True

        def add_journal(lines_out: list[PathLine], log_key: str, path_idx: int) -> None:
            if log_key in journal_logs:
                sn, tx = journal_logs[log_key]
                lines_out.append(
                    PathLine(
                        line_id=f"[P{path_idx}.{len(lines_out)+1:02d}]",
                        beat_kind="journal",
                        speaker="Journal",
                        text=tx,
                        string_name=sn,
                        provenance=fmt_prov(sn),
                    )
                )

        def add_objective(lines_out: list[PathLine], obj_key: str, path_idx: int) -> None:
            if obj_key in objectives:
                sn, tx = objectives[obj_key]
                lines_out.append(
                    PathLine(
                        line_id=f"[P{path_idx}.{len(lines_out)+1:02d}]",
                        beat_kind="objective",
                        speaker="Objective",
                        text=tx,
                        string_name=sn,
                        provenance=fmt_prov(sn),
                    )
                )

        def add_offer_phase(
            lines_out: list[PathLine],
            visited_out: set[tuple[str, str]],
            include_more: bool,
            dictation_mode: str,
            path_idx: int,
        ) -> None:
            if hail_lines and include_more:
                sn, tx = hail_lines[0]
                lines_out.append(
                    PathLine(
                        line_id=f"[P{path_idx}.{len(lines_out)+1:02d}]",
                        beat_kind="hail",
                        speaker=giver_speaker,
                        text=tx,
                        string_name=sn,
                        provenance="npc_quest_lines.hail",
                        dialog_file=f"q_{qid}_hail.xml",
                    )
                )
            if not giver_dlg:
                return
            offer_choices = ["offer"]
            offer_dec = giver_dlg.decisions.get("offer_dec")
            if include_more and offer_dec:
                for s in offer_dec.sequences:
                    if s.name in ("more", "more_2", "more_3"):
                        offer_choices.append(s.name)
            offer_choices.append("accept")
            if offer_dec:
                acc_seq = next((s for s in offer_dec.sequences if s.name == "accept"), None)
                cur_next = acc_seq.next_decision if (acc_seq and acc_seq.end_type != "EndDialogue") else ""
                seen_d: set[str] = set()
                while cur_next and cur_next not in seen_d:
                    seen_d.add(cur_next)
                    pdec = giver_dlg.decisions.get(cur_next)
                    if not pdec or not pdec.sequences:
                        break
                    chosen = pdec.sequences[0]
                    if dictation_mode:
                        for cand in pdec.sequences:
                            if dictation_mode in cand.name:
                                chosen = cand
                                break
                    offer_choices.append(chosen.name)
                    cur_next = chosen.next_decision if chosen.end_type != "EndDialogue" else ""
            append_traced_dialog(
                lines_out, visited_out, "giver", giver_dlg, giver_speaker, offer_choices, auto_pick="greet_offer", path_idx=path_idx
            )
            add_objective(lines_out, "main", path_idx)
            add_journal(lines_out, "started", path_idx)

        def add_turnin_phase(
            lines_out: list[PathLine],
            visited_out: set[tuple[str, str]],
            turnin_seq: str,
            completed_log_key: str,
            path_idx: int,
            opinion_pick: str = "opinion_1",
        ) -> None:
            if not giver_dlg:
                return
            m_dec = giver_dlg.decisions.get("menu_dec") or giver_dlg.decisions.get(giver_dlg.root_decision)
            avail = {s.name: s for s in (m_dec.sequences if m_dec else [])}
            if turnin_seq not in avail:
                turnin_seq = "turnin" if "turnin" in avail else next(iter(avail), "")
            if not turnin_seq:
                return
            t_choices = [turnin_seq]
            t_obj = avail[turnin_seq]
            if t_obj.end_type != "EndDialogue":
                if t_obj.next_decision == "opinion_dec":
                    op_dec = giver_dlg.decisions.get("opinion_dec")
                    if op_dec and any(s.name == opinion_pick for s in op_dec.sequences):
                        t_choices.append(opinion_pick)
                    elif op_dec and op_dec.sequences:
                        t_choices.append(op_dec.sequences[0].name)
                elif t_obj.next_decision == "next_offer_dec":
                    n_dec = giver_dlg.decisions.get("next_offer_dec")
                    if n_dec:
                        pick_n = "next_accept" if any(s.name == "next_accept" for s in n_dec.sequences) else n_dec.sequences[0].name
                        t_choices.append(pick_n)
            append_traced_dialog(
                lines_out, visited_out, "giver", giver_dlg, giver_speaker, t_choices, auto_pick="greet_owed", path_idx=path_idx
            )
            if completed_log_key in journal_logs:
                add_journal(lines_out, completed_log_key, path_idx)
            else:
                add_journal(lines_out, "completed", path_idx)
            if "next_accept" in t_choices:
                chained_qids = {
                    resolve_provenance(r.string_name, qid, db_text, db_lines).quest_id
                    for s in (giver_dlg.decisions.get("next_offer_dec").sequences if giver_dlg and "next_offer_dec" in giver_dlg.decisions else [])
                    for r in s.responses
                    if r.string_name
                } - {qid, ""}
                if chained_qids:
                    cqid = sorted(chained_qids)[0]
                    lines_out.append(
                        PathLine(
                            line_id=f"[P{path_idx}.{len(lines_out)+1:02d}]",
                            beat_kind="objective",
                            speaker="Objective",
                            text=f"[Chained Follow-Up Quest `{cqid}` Automatically Activated]",
                        )
                    )

        # Helper to build middle + turnin for a given route
        kind = q["kind"]
        has_more = bool(
            giver_dlg
            and "offer_dec" in giver_dlg.decisions
            and any(s.name in ("more", "more_2", "more_3") for s in giver_dlg.decisions["offer_dec"].sequences)
        )

        # ------------------------------------------------------------------
        # Build middle-phase variants depending on quest mechanics
        # ------------------------------------------------------------------
        def build_standard_route(
            path_id: str,
            title: str,
            category: str,
            is_canonical: bool,
            include_more: bool = True,
            holder_way: str = "default",
            expect_pass: bool = True,
            dictation_mode: str = "",
            open_letter: bool = False,
            turnin_seq: str = "turnin",
            ending_how: str = "truth",
            log_key: str = "completed",
            preconditions: list[str] | None = None,
        ) -> WalkthroughPath | None:
            p_idx = len(paths) + 1
            lns: list[PathLine] = []
            vis: set[tuple[str, str]] = set()
            pre = list(preconditions or [])

            add_offer_phase(lns, vis, include_more=include_more, dictation_mode=dictation_mode, path_idx=p_idx)

            # Early giver-only endings (lied without visiting, kept, abandon)
            if path_id in ("giver_lied", "giver_kept", "giver_unresolved", "abandon"):
                seq_map = {"giver_lied": "lie", "giver_kept": "keep", "giver_unresolved": "report_unresolved", "abandon": "abandon"}
                log_map = {"giver_lied": "completed_lied", "giver_kept": "completed_kept", "giver_unresolved": "completed_unresolved", "abandon": "abandoned"}
                add_turnin_phase(lns, vis, seq_map[path_id], log_map[path_id], p_idx)
                return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

            # Third-party alternate resolution (e.g. Joerg in The Landlord of the Dead)
            if holder_way == "alt" and alt_dlg:
                append_traced_dialog(lns, vis, "alt", alt_dlg, alt_speaker, ["alt_open", "alt_pay"], path_idx=p_idx)
                add_journal(lns, "alt", p_idx)
                add_turnin_phase(lns, vis, "turnin_alt", "completed_alt", p_idx)
                return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, "alt")

            # Special Case A: Exterior Clues + Confrontation (e.g. A Bump in the Night)
            if db_lines.get("inspect_pos") and holder_dlg:
                for ak in ("ribbon_unmet", "inspected1", "inspected2", "inspected"):
                    if ak in asides:
                        sn, tx = asides[ak]
                        lns.append(
                            PathLine(
                                f"[P{p_idx}.{len(lns)+1:02d}]", "aside", "Henry (to himself)", tx,
                                string_name=sn, provenance=fmt_prov(sn),
                            )
                        )
                if holder_way == "tell_secret":
                    h_ch = ["open", "confront", "confront_tell", "confront_stand"]
                    t_seq = "turnin_angry"
                    log_k = "completed_secret" if "completed_secret" in journal_logs else "completed"
                elif holder_way == "alice_bribe":
                    h_ch = ["open", "confront", "confront_tell", "confront_bribe"]
                    t_seq = "turnin"
                    log_k = "completed"
                else:
                    h_ch = ["open", "confront"]
                    c_dec = holder_dlg.decisions.get("confront_menu")
                    if c_dec and any(s.name == "confront_press" for s in c_dec.sequences):
                        h_ch.extend(["confront_press", "confront_done_2"])
                    else:
                        h_ch.append("confront_done")
                    t_seq = turnin_seq
                    log_k = log_key
                append_traced_dialog(lns, vis, "holder", holder_dlg, holder_speaker, h_ch, path_idx=p_idx)
                add_journal(lns, "told", p_idx)
                add_turnin_phase(lns, vis, t_seq, log_k, p_idx)
                return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

            # Special Case B: Cellar Stakeout (e.g. Digging in the Dark)
            if db_lines.get("stakeout_chair") and holder_dlg:
                for ak in ("chalk", "cellar_noises"):
                    if ak in asides:
                        sn, tx = asides[ak]
                        lns.append(PathLine(f"[P{p_idx}.{len(lns)+1:02d}]", "aside", "Henry (to himself)", tx, string_name=sn, provenance=fmt_prov(sn)))
                all_h = {s.name for d in holder_dlg.decisions.values() for s in d.sequences}
                if "key_call" in all_h:
                    end_p = "p_bribe" if holder_way == "bribe" else ("p_report" if holder_way == "report" else "p_watch")
                    h_ch = ["confront", "key_call", "sleep_call", "sp_persuade", end_p]
                else:
                    h_ch = ["bribe"] if (holder_way == "bribe" and "bribe" in all_h) else ["confront"]
                append_traced_dialog(lns, vis, "holder", holder_dlg, holder_speaker, h_ch, path_idx=p_idx)
                t_seq = "turnin_angry" if holder_way in ("bribe", "report") else turnin_seq
                log_k = "completed_quiet" if holder_way in ("bribe", "report") else log_key
                add_turnin_phase(lns, vis, t_seq, log_k, p_idx)
                return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

            # Special Case C: Unyielding Holder + Helper / Chest / Bedside Exposure
            if db_lines.get("unyielding") == "1":
                if holder_dlg:
                    reb_ch = ["open", "persuade"]
                    menu_d = holder_dlg.decisions.get("menu")
                    if menu_d and any(s.name == "leave" for s in menu_d.sequences):
                        p_s = next((s for s in menu_d.sequences if s.name == "persuade"), None)
                        if p_s and p_s.end_type != "EndDialogue":
                            reb_ch.append("leave")
                    auto_open = "to_doors" if ("dec1" in holder_dlg.decisions and any(s.name == "to_doors" for s in holder_dlg.decisions["dec1"].sequences)) else None
                    append_traced_dialog(lns, vis, "holder", holder_dlg, holder_speaker, reb_ch, auto_pick=auto_open, path_idx=p_idx)
                    add_journal(lns, "rebuffed", p_idx)

                if db_lines.get("seen_with") and ("bedside" in dialogs or holder_dlg):
                    # Exposure / Bedside quest (e.g. Proof Against Her)
                    for ak in ("follow_warn", "enters", "wake"):
                        if ak in asides:
                            sn, tx = asides[ak]
                            lns.append(PathLine(f"[P{p_idx}.{len(lns)+1:02d}]", "aside", "Henry (to himself)", tx, string_name=sn, provenance=fmt_prov(sn)))
                    bed_dlg = dialogs.get("bedside")
                    if holder_way == "denounce":
                        if bed_dlg:
                            append_traced_dialog(lns, vis, "bedside", bed_dlg, holder_speaker, ["denounce"], auto_pick="bedside", path_idx=p_idx)
                        elif holder_dlg:
                            append_traced_dialog(lns, vis, "holder", holder_dlg, holder_speaker, ["open_caught", "denounce"], auto_pick="to_doors", path_idx=p_idx)
                        add_turnin_phase(lns, vis, "turnin_denounced", "completed_denounced", p_idx)
                    else:
                        if bed_dlg:
                            append_traced_dialog(lns, vis, "bedside", bed_dlg, holder_speaker, ["blackmail"], auto_pick="bedside", expect_pass=expect_pass, path_idx=p_idx)
                        elif holder_dlg:
                            append_traced_dialog(lns, vis, "holder", holder_dlg, holder_speaker, ["open_caught", "blackmail"], auto_pick="to_doors", expect_pass=expect_pass, path_idx=p_idx)
                        add_turnin_phase(lns, vis, "turnin_exposed_paid" if expect_pass else "turnin_exposed", "completed_exposed_paid" if expect_pass else "completed_exposed", p_idx)
                    return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

                if holder_way != "stolen_lockpick" and giver_dlg and helper_dlg:
                    reb_choices_g = ["report_rebuffed"]
                    reb_dec = giver_dlg.decisions.get("rebuffed_dec")
                    if include_more and reb_dec:
                        for rs in reb_dec.sequences:
                            if rs.name in ("named_more", "named_more_2", "named_more_3"):
                                reb_choices_g.append(rs.name)
                    reb_choices_g.append("take_chest")
                    append_traced_dialog(
                        lns, vis, "giver", giver_dlg, giver_speaker, reb_choices_g, auto_pick="greet_rebuffed_ask", path_idx=p_idx
                    )
                    add_journal(lns, "named", p_idx)
                    hlp_pick = "door" if holder_way == "helper_door" else ("threat" if holder_way == "helper_threat" else "key")
                    all_hlp = {s.name for d in helper_dlg.decisions.values() for s in d.sequences}
                    if hlp_pick not in all_hlp:
                        return None
                    append_traced_dialog(lns, vis, "helper", helper_dlg, helper_speaker, ["open", hlp_pick], expect_pass=expect_pass, path_idx=p_idx)
                    add_journal(lns, "keyed" if hlp_pick == "key" else ("scared" if hlp_pick == "threat" else "letin"), p_idx)

                lns.append(
                    PathLine(
                        f"[P{p_idx}.{len(lns)+1:02d}]", "world_action", "World",
                        f"Open locked chest at ({db_lines.get('chest_pos', '')}) and take {q.get('item_name', 'item')}.",
                    )
                )
                if "paper_read" in asides:
                    sn, tx = asides["paper_read"]
                    lns.append(PathLine(f"[P{p_idx}.{len(lns)+1:02d}]", "aside", "Henry (to himself)", tx, string_name=sn, provenance=fmt_prov(sn)))
                add_turnin_phase(lns, vis, turnin_seq, "completed_stolen" if "completed_stolen" in journal_logs else "completed", p_idx)
                return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

            # Special Case D: Duel (e.g. Under the Light of the Moon)
            if kind == "duel":
                add_journal(lns, "ambushed", p_idx)
                add_journal(lns, "cowed", p_idx)
                if beg_dlg:
                    pick_b = "kill" if holder_way == "kill" else "spare"
                    append_traced_dialog(lns, vis, "beg", beg_dlg, holder_speaker, [pick_b], path_idx=p_idx)
                add_journal(lns, "completed_dead" if holder_way == "kill" else "completed", p_idx)
                return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

            # Special Case E: Targetless world quests (find, seek, pray, leave, return)
            if kind == "find":
                if "arrived" in asides:
                    sn, tx = asides["arrived"]
                    lns.append(PathLine(f"[P{p_idx}.{len(lns)+1:02d}]", "aside", "Henry (to himself)", tx, string_name=sn, provenance=fmt_prov(sn)))
                lns.append(
                    PathLine(
                        f"[P{p_idx}.{len(lns)+1:02d}]", "world_action", "World",
                        f"Gather {db_lines.get('count', '1')}x {q.get('item_name', 'item')}"
                        + (f" (plus optional {db_lines['keepsake_name']})" if db_lines.get("keepsake_name") and include_more else ""),
                    )
                )
                add_journal(lns, "found", p_idx)
                add_turnin_phase(lns, vis, turnin_seq, log_key, p_idx)
                return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

            if kind == "seek":
                for idx_c, clue in enumerate(q.get("clues", []), start=1):
                    cdlg = dialogs.get(f"clue_{idx_c}")
                    if cdlg and cdlg.root_decision in cdlg.decisions:
                        cseq = cdlg.decisions[cdlg.root_decision].sequences[0].name
                        append_traced_dialog(lns, vis, f"clue_{idx_c}", cdlg, clue["name"], [cseq], path_idx=p_idx)
                for ak in ("spotted", "discovered"):
                    if ak in asides:
                        sn, tx = asides[ak]
                        lns.append(PathLine(f"[P{p_idx}.{len(lns)+1:02d}]", "aside", "Henry (to himself)", tx, string_name=sn, provenance=fmt_prov(sn)))
                add_journal(lns, "seen", p_idx)
                add_turnin_phase(lns, vis, turnin_seq, log_key, p_idx)
                return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

            if kind in ("pray", "leave", "return", "travel"):
                act_desc = {
                    "pray": f"Kneel and pray at {db_lines.get('spot_text', 'the shrine')}.",
                    "leave": f"Place {q.get('item_name', 'item')} at {db_lines.get('spot_text', 'the spot')}.",
                    "return": f"Place {db_lines.get('count', '1')}x {q.get('item_name', 'item')} (handed over by {giver_speaker}) back into {db_lines.get('spot_text', 'the spot')}.",
                    "travel": f"Walk within sight of {holder_speaker} ({db_lines.get('seen_mood', 'observe from afar')}).",
                }[kind]
                lns.append(PathLine(f"[P{p_idx}.{len(lns)+1:02d}]", "world_action", "World", act_desc))
                for mid_k in ("prayed", "left", "found", "seen"):
                    if mid_k in journal_logs:
                        add_journal(lns, mid_k, p_idx)
                        break
                add_turnin_phase(lns, vis, turnin_seq, log_key, p_idx)
                return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

            if kind == "ambush" and holder_dlg:
                append_traced_dialog(lns, vis, "holder", holder_dlg, holder_speaker, ["direct"], path_idx=p_idx)
                add_journal(lns, "directed", p_idx)
                lns.append(
                    PathLine(
                        f"[P{p_idx}.{len(lns)+1:02d}]", "world_action", "World",
                        f"Go to {db_lines.get('spot_text', 'the meeting spot')} and defeat the ambushers ({db_lines.get('brawl_with', 'brawlers')}).",
                    )
                )
                add_journal(lns, "ambushed", p_idx)
                append_traced_dialog(lns, vis, "holder", holder_dlg, holder_speaker, ["truth"], path_idx=p_idx)
                add_journal(lns, "told", p_idx)
                add_turnin_phase(lns, vis, turnin_seq, log_key, p_idx)
                return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

            if kind == "mind" and holder_dlg:
                visits = int(db_lines.get("count", "3") or 3)
                all_m = {s.name for d in holder_dlg.decisions.values() for s in d.sequences}
                for v in range(1, visits + 1):
                    cseq = f"check{v}" if f"check{v}" in all_m else (f"check_{v}" if f"check_{v}" in all_m else "check")
                    append_traced_dialog(lns, vis, "holder", holder_dlg, holder_speaker, [cseq], path_idx=p_idx)
                    add_journal(lns, f"check_{v}", p_idx)
                add_turnin_phase(lns, vis, turnin_seq, log_key, p_idx)
                return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

            if kind == "beat" and holder_way == "fought":
                lns.append(
                    PathLine(
                        f"[P{p_idx}.{len(lns)+1:02d}]", "world_action", "World",
                        f"Defeat {holder_speaker} in an unarmed brawl.",
                    )
                )
                add_journal(lns, "beaten", p_idx)
                f_seq = "turnin_fought" if (giver_dlg and any(s.name == "turnin_fought" for d in giver_dlg.decisions.values() for s in d.sequences)) else "fought"
                add_turnin_phase(lns, vis, f_seq, "completed_fought", p_idx)
                return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, "fought")

            # Standard Holder Dialogue (retrieve, ask, beat, deliver, buy, ambush)
            if counsel_dlg and db_lines.get("counsel_soul") and holder_way in ("default", "learned", "debate"):
                c_ch = ["open", "ask"]
                all_c = {s.name for d in counsel_dlg.decisions.values() for s in d.sequences}
                for k_i in range(1, 8):
                    for cand in (f"more_{k_i}", f"ask_more_{k_i}"):
                        if cand in all_c:
                            c_ch.append(cand)
                append_traced_dialog(lns, vis, "counsel", counsel_dlg, counsel_speaker, c_ch, path_idx=p_idx)

            if open_letter and db_lines.get("letter"):
                lns.append(
                    PathLine(
                        f"[P{p_idx}.{len(lns)+1:02d}]", "world_action", "World (Letter Read)",
                        db_lines["letter"], provenance="npc_quest_lines.letter",
                    )
                )
                add_journal(lns, "opened", p_idx)

            if holder_dlg:
                root_d = holder_dlg.decisions.get(holder_dlg.root_decision)
                root_seqs = {s.name: s for s in (root_d.sequences if root_d else [])}
                h_choices: list[str] = []

                if kind == "deliver":
                    h_entry = (
                        "hand_read"
                        if (open_letter and "hand_read" in root_seqs)
                        else (
                            "hand_opened"
                            if (open_letter and "hand_opened" in root_seqs)
                            else ("hand" if "hand" in root_seqs else next(iter(root_seqs), ""))
                        )
                    )
                    if h_entry:
                        h_choices.append(h_entry)
                        cur_s = root_seqs[h_entry]
                        guard = 0
                        while cur_s and cur_s.end_type != "EndDialogue" and cur_s.next_decision and guard < 10:
                            guard += 1
                            nd = holder_dlg.decisions.get(cur_s.next_decision)
                            if not nd or not nd.sequences:
                                break
                            if nd.autoselect:
                                # Pick matching dictation branch if applicable
                                pick_s = nd.sequences[0]
                                if dictation_mode:
                                    for cs in nd.sequences:
                                        if dictation_mode in cs.name:
                                            pick_s = cs
                                            break
                                cur_s = pick_s
                                continue
                            s_map = {s.name: s for s in nd.sequences}
                            if holder_way != "default" and holder_way in s_map:
                                pick_nm = holder_way
                            elif "tell_truth" in s_map:
                                pick_nm = "tell_truth"
                            elif "truth" in s_map:
                                pick_nm = "truth"
                            elif "next_accept" in s_map:
                                pick_nm = "next_accept"
                            else:
                                pick_nm = nd.sequences[0].name
                            h_choices.append(pick_nm)
                            cur_s = s_map[pick_nm]
                elif "open" in root_seqs:
                    h_choices.append("open")
                    menu_d = holder_dlg.decisions.get(root_seqs["open"].next_decision)
                    if menu_d:
                        m_map = {s.name: s for s in menu_d.sequences if not is_freeform_node(s.name)}
                        if holder_way != "default" and holder_way in m_map:
                            h_choices.append(holder_way)
                        elif "debate" in m_map:
                            h_choices.extend(["debate", "debate_1_sound", "debate_2_sound", "debate_3_sound"])
                        elif "debate_open" in m_map:
                            h_choices.extend(["debate_open", "debate_1_sound", "debate_2_sound", "debate_3_sound"])
                        elif "learned" in m_map:
                            h_choices.append("learned")
                        elif "persuade" in m_map:
                            h_choices.append("persuade")
                        elif "pay" in m_map:
                            h_choices.append("pay")
                        elif "threaten" in m_map:
                            h_choices.append("threaten")
                        elif menu_d.sequences:
                            h_choices.append(menu_d.sequences[0].name)

                        # Follow post-win gift decision if present
                        last_s = m_map.get(h_choices[-1])
                        if last_s and last_s.end_type != "EndDialogue":
                            nxt_d = holder_dlg.decisions.get(last_s.next_decision)
                            if nxt_d and nxt_d.autoselect and nxt_d.sequences:
                                want_suf = "_yes" if expect_pass else "_no"
                                outcome_s = next((s for s in nxt_d.sequences if s.name.endswith(want_suf)), nxt_d.sequences[0])
                                if not expect_pass and outcome_s.next_decision == menu_d.name:
                                    # Skill check failed -> loops back to menu -> pick fallback (threaten or pay or leave)
                                    for fb in ("threaten", "pay", "leave"):
                                        if fb in m_map and fb not in h_choices:
                                            h_choices.append(fb)
                                            break
                                elif outcome_s.end_type != "EndDialogue":
                                    nxt_d2 = holder_dlg.decisions.get(outcome_s.next_decision)
                                    if nxt_d2 and not nxt_d2.autoselect:
                                        take_s = next((s for s in nxt_d2.sequences if s.name.endswith("_take")), None)
                                        if take_s:
                                            h_choices.append(take_s.name)
                elif root_d and root_d.sequences:
                    h_choices.append(root_d.sequences[0].name)

                if h_choices:
                    dict_auto_map: dict[str, str] | None = None
                    if db_lines.get("dictate_begin"):
                        if dictation_mode == "soften":
                            dict_auto_map = {"read1": "read1_2", "read2": "read2_2", "read3": "read3_2", "verdict": "verdict_prayer"}
                        elif dictation_mode == "embellish":
                            dict_auto_map = {"read1": "read1_3", "read2": "read2_3", "read3": "read3_3", "verdict": "verdict_mocked"}
                        else:
                            # Default verbatim dictation (`write`) triggers `read*_0` -> `verdict_cursed`
                            dict_auto_map = {"read1": "read1_0", "read2": "read2_0", "read3": "read3_0", "verdict": "verdict_cursed"}
                    if not expect_pass and len(h_choices) >= 3 and h_choices[-1] in ("pay", "threaten", "broker"):
                        # Trace failed first check (`_no`), then pass fallback choice (`_yes` / `pay`)
                        append_traced_dialog(
                            lns, vis, "holder", holder_dlg, holder_speaker, h_choices[:-1],
                            auto_map=dict_auto_map, expect_pass=False, path_idx=p_idx,
                        )
                        append_traced_dialog(
                            lns, vis, "holder", holder_dlg, holder_speaker, ["open", h_choices[-1]],
                            auto_map=dict_auto_map, expect_pass=True, path_idx=p_idx,
                        )
                    else:
                        append_traced_dialog(
                            lns, vis, "holder", holder_dlg, holder_speaker, h_choices,
                            auto_map=dict_auto_map, expect_pass=expect_pass, path_idx=p_idx,
                        )

                # Broker round-trip: holder -> giver (`apologise`) -> holder (`brokered` or `brokered_direct`)
                if "broker" in h_choices and giver_dlg:
                    append_traced_dialog(
                        lns, vis, "giver", giver_dlg, giver_speaker, ["apologise"], auto_pick="greet_owed", path_idx=p_idx
                    )
                    if "brokered_direct" in root_seqs:
                        append_traced_dialog(
                            lns, vis, "holder", holder_dlg, holder_speaker, ["brokered_direct"], path_idx=p_idx
                        )
                    else:
                        append_traced_dialog(
                            lns, vis, "holder", holder_dlg, holder_speaker, ["open", "brokered"], path_idx=p_idx
                        )

                for mid_k in ("handed", "told", "directed"):
                    if mid_k in journal_logs:
                        add_journal(lns, mid_k, p_idx)
                        break

                # Word deliver or `truth_settles` finishes directly at holder
                if (kind == "deliver" and not q.get("item_class")) or (
                    db_lines.get("truth_settles") == "1" and ("tell_truth" in h_choices or "truth" in h_choices)
                ):
                    add_journal(lns, log_key, p_idx)
                    return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

            # Return to Giver
            add_turnin_phase(lns, vis, turnin_seq, log_key, p_idx)

            # Optional Onward third party
            if onward_dlg and db_lines.get("onward_soul") and ending_how == "truth":
                oroot = onward_dlg.decisions.get(onward_dlg.root_decision)
                if oroot and oroot.sequences:
                    append_traced_dialog(lns, vis, "onward", onward_dlg, onward_speaker, [oroot.sequences[0].name], path_idx=p_idx)

            return WalkthroughPath(path_id, title, category, is_canonical, pre, lns, vis, ending_how)

        # 1. Canonical Full-Exposition Path
        is_dictation = bool(db_lines.get("dictate_begin"))
        canon_turnin = (
            ("turnin_cursed" if (giver_dlg and any(s.name == "turnin_cursed" for d in giver_dlg.decisions.values() for s in d.sequences)) else "told_cursed")
            if is_dictation
            else "turnin"
        )
        canon_log = (
            "completed_cursed"
            if is_dictation and "completed_cursed" in journal_logs
            else (
                "completed_persuaded"
                if (kind in ("retrieve", "beat") and "completed_persuaded" in journal_logs and not db_lines.get("unyielding"))
                else "completed"
            )
        )
        p_canon = build_standard_route(
            path_id="canonical_full",
            title="Canonical Path (Full Exposition & Primary Resolution)",
            category="canonical",
            is_canonical=True,
            include_more=True,
            dictation_mode="write" if is_dictation else "",
            turnin_seq=canon_turnin,
            ending_how="cursed" if is_dictation else "truth",
            log_key=canon_log,
        )
        if p_canon:
            paths.append(p_canon)

        # 2. Minimal-Exposition Path (skipping optional `more` questions to test epistemic independence!)
        if has_more:
            p_min = build_standard_route(
                path_id="canonical_minimal_expo",
                title="Minimal-Exposition Path (Skip Optional `more` Questions)",
                category="minimal_expo",
                is_canonical=False,
                include_more=False,
                dictation_mode="write" if is_dictation else "",
                turnin_seq=canon_turnin,
                ending_how="cursed" if is_dictation else "truth",
                log_key=canon_log,
            )
            if p_min:
                paths.append(p_min)

        # 3. Quest-Specific & Standard Alternate Holder Ways
        all_h_seqs = {
            s.name for d in (holder_dlg.decisions.values() if holder_dlg else []) for s in d.sequences if not is_freeform_node(s.name)
        }
        all_g_seqs = {
            s.name for d in (giver_dlg.decisions.values() if giver_dlg else []) for s in d.sequences if not is_freeform_node(s.name)
        }

        if db_lines.get("inspect_pos") and "confront_tell" in all_h_seqs:
            for hw, lbl, ehow in (
                ("tell_secret", "Betray Secret to Giver (`tell_secret` -> `turnin_angry`)", "quiet"),
                ("alice_bribe", "Extort Holder Over Clues (`confront_bribe`)", "truth"),
            ):
                p = build_standard_route(hw, lbl, "alt_way", False, holder_way=hw, ending_how=ehow)
                if p:
                    paths.append(p)
        elif db_lines.get("stakeout_chair") and ("p_bribe" in all_h_seqs or "bribe" in all_h_seqs):
            p = build_standard_route(
                "stakeout_bribe", "Take Intruder's Bribe in Cellar (`bribe` -> `turnin_angry`)",
                "rogue_ending", False, holder_way="bribe", ending_how="quiet",
            )
            if p:
                paths.append(p)
        elif db_lines.get("unyielding") == "1":
            if db_lines.get("seen_with") and "denounce" in all_h_seqs:
                p = build_standard_route(
                    "bedside_denounce", "Denounce Holder Instead of Blackmailing (`denounce`)",
                    "alt_way", False, holder_way="denounce", ending_how="denounced",
                )
                if p:
                    paths.append(p)
            elif db_lines.get("chest_pos"):
                for hw_id, hw_lbl, hw_pre in (
                    ("helper_door", "Bribe Helper to Unlock Door (`helper_door`)", ["20 groschen"]),
                    ("helper_threat", "Intimidate Helper for Access (`helper_threat`)", ["High Coerce"]),
                    ("stolen_lockpick", "Direct Stealth Lockpick (Skip Helper)", ["Lockpick in inventory"]),
                ):
                    p = build_standard_route(
                        hw_id, hw_lbl, "alt_way", False, holder_way=hw_id, ending_how="stolen",
                        preconditions=hw_pre,
                    )
                    if p:
                        paths.append(p)
        elif kind == "duel" and beg_dlg:
            p = build_standard_route("duel_kill", "Refuse Surrender & Kill Opponent (`kill`)", "rogue_ending", False, holder_way="kill", ending_how="dead")
            if p:
                paths.append(p)
        elif db_lines.get("dictate_begin"):
            for dmode, t_seq, l_key, ehow, lbl in (
                ("soften", "turnin" if "turnin" in all_g_seqs else "told", "completed", "truth", "Dictation Softened (Accepted as Pious Prayer)"),
                ("embellish", "turnin_mocked" if "turnin_mocked" in all_g_seqs else "told_mocked", "completed_mocked", "mocked", "Dictation Embellished (Burned as Scribe's Sport)"),
            ):
                p = build_standard_route(
                    f"dictate_{dmode}", lbl, "alt_way", False,
                    dictation_mode=dmode, turnin_seq=t_seq, log_key=l_key, ending_how=ehow,
                )
                if p:
                    paths.append(p)
        else:
            # Standard holder menu alternatives: persuade fail -> fallback, threaten, pay, broker, fought, opened letter, interrogation
            if "persuade" in all_h_seqs and ("threaten" in all_h_seqs or "pay" in all_h_seqs):
                p_fail = build_standard_route(
                    "persuade_fail_fallback", "Persuasion Check Fails -> Fallback Way",
                    "alt_way", False, holder_way="persuade", expect_pass=False,
                    log_key="completed_threatened" if "threaten" in all_h_seqs else "completed_paid",
                    preconditions=["Low Speech (check fails)"],
                )
                if p_fail:
                    paths.append(p_fail)

            for way, l_key, pre_req in (
                ("threaten", "completed_threatened", ["High Coerce / Dread"]),
                ("pay", "completed_paid", [f"Player has >= {db_lines.get('pay_groschen', '15')} groschen"]),
                ("broker", "completed_brokered", ["Dispute mediation"]),
            ):
                if way in all_h_seqs:
                    p = build_standard_route(
                        f"holder_{way}", f"Win Holder via `{way}`", "alt_way", False,
                        holder_way=way, log_key=l_key if l_key in journal_logs else "completed",
                        ending_how=way, preconditions=pre_req,
                    )
                    if p:
                        paths.append(p)

            if kind == "beat" and ("fought" in all_g_seqs or "turnin_fought" in all_g_seqs):
                p = build_standard_route("beat_fought", "Beat Target in Fistfight (`fought`)", "alt_way", False, holder_way="fought", ending_how="fought")
                if p:
                    paths.append(p)

            if alt_dlg and "turnin_alt" in all_g_seqs:
                p = build_standard_route("holder_alt", f"Resolve via {alt_speaker} (`alt`)", "alt_way", False, holder_way="alt", ending_how="alt")
                if p:
                    paths.append(p)

            if kind == "deliver" and db_lines.get("letter"):
                p = build_standard_route(
                    "deliver_opened", "Break Seal & Read Letter En Route (`opened`)",
                    "alt_way", False, open_letter=True, ending_how="truth",
                )
                if p:
                    paths.append(p)

            if kind == "deliver" and db_lines.get("item_kind") == "thing":
                for sub_way in ("cover", "fib", "evade"):
                    if sub_way in all_h_seqs:
                        ehow = {"cover": "covered", "fib": "fibbed", "evade": "evaded"}[sub_way]
                        p = build_standard_route(
                            f"deliver_{sub_way}", f"Interrogation Branch (`{sub_way}`)",
                            "alt_way", False, holder_way=sub_way, log_key=f"completed_{ehow}", ending_how=ehow,
                        )
                        if p:
                            paths.append(p)

        # 4. Giver Rogue / Failure Endings (`lie`, `lie_soft`, `turnin_keepsake`, `quiet`, `keep`, `confess`, `abandon`)
        if "turnin_keepsake" in all_g_seqs and len(paths) < 11:
            p = build_standard_route(
                "keepsake_handin", "Return Optional Keepsake With Items (`turnin_keepsake`)",
                "alt_way", False, turnin_seq="turnin_keepsake", ending_how="truth",
            )
            if p:
                paths.append(p)

        if "lie_soft" in all_g_seqs and len(paths) < 11:
            p = build_standard_route(
                "giver_lie_soft", "Lie at Hand-In After Delivering (`lie_soft`)",
                "rogue_ending", False, turnin_seq="lie_soft", log_key="completed_lied", ending_how="lied",
            )
            if p:
                paths.append(p)

        if "lie" in all_g_seqs and len(paths) < 11:
            pre_lie = ["Wait >= 2.5 game hours after accept"] if kind == "deliver" else []
            p = build_standard_route("giver_lied", "Lie to Giver Without Doing Errand (`lie`)", "rogue_ending", False, ending_how="lied", preconditions=pre_lie)
            if p:
                paths.append(p)

        if "quiet" in all_g_seqs and len(paths) < 11:
            p = build_standard_route(
                "giver_quiet", "Withhold Truth at Hand-In (`quiet`)", "rogue_ending", False,
                turnin_seq="quiet", log_key="completed_quiet", ending_how="quiet",
            )
            if p:
                paths.append(p)

        if "keep" in all_g_seqs and len(paths) < 11:
            p = build_standard_route("giver_kept", "Keep Item / Refuse Delivery (`keep`)", "rogue_ending", False, ending_how="kept")
            if p:
                paths.append(p)

        if "confess" in all_g_seqs and len(paths) < 12:
            if giver_dlg:
                p_idx = len(paths) + 1
                lns_c: list[PathLine] = []
                vis_c: set[tuple[str, str]] = set()
                add_offer_phase(lns_c, vis_c, include_more=False, dictation_mode="", path_idx=p_idx)
                lns_c.append(PathLine(f"[P{p_idx}.{len(lns_c)+1:02d}]", "world_action", "World", f"{holder_speaker} dies before errand completes."))
                add_journal(lns_c, "target_dead", p_idx)
                add_turnin_phase(lns_c, vis_c, "confess", "completed_dead", p_idx)
                paths.append(
                    WalkthroughPath("target_dead_confess", "Target Dies -> Confess to Giver (`confess`)", "failure", False, ["Target dies"], lns_c, vis_c, "dead")
                )

        if "abandon" in all_g_seqs and len(paths) < 12:
            p = build_standard_route("abandon", "Abandon Errand at Giver (`abandon`)", "failure", False, ending_how="abandoned")
            if p:
                paths.append(p)

        return paths[:12]
