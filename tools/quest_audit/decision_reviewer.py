#!/usr/bin/env python3
"""Human-in-the-loop (HITL) decision review engine, ledger, exporter, and local web server.

Provides a fast, repeatable workflow for reviewing `HUMAN_DECISION` items surfaced by
`scripts/audit_quests.py` with full on-demand context (walkthrough paths, live DB fields,
authored source stories, primary historical citations, cast bios/routines/clothing, KCD2 item
GUID search, and sibling auto-fixes).

Persistence design:
  - Primary ledger: `reports/quest_audit/decisions.json` (git-friendly, content-stable keys
    that survive `audit_quests.py` re-runs even when issue numbering shifts).
  - Agent handoff spec: `reports/quest_audit/DECISIONS.md` (auto-regenerated on every save so
    resolved human decisions can be handed straight to an agent or mend pass).
  - Read-only wrt `npcs.sqlite` by default; optional `--sync-db-notes` mirrors `decided`
    resolutions into `npc_quest_comment` / `npc_comment` without overwriting manual notes.
"""

from __future__ import annotations

import dataclasses
import hashlib
import json
import os
import re
import sqlite3
import tempfile
from datetime import datetime, timezone
from http import HTTPStatus
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from typing import Any
from urllib.parse import parse_qs, unquote, urlparse

HERE = Path(__file__).resolve().parent
REPO_ROOT = HERE.parents[1]
VOICE_CHARS_ROOT = REPO_ROOT.parent / "moonshine-voice-characters"
DEFAULT_AUDIT_DIR = REPO_ROOT / "reports" / "quest_audit"
HTML_TEMPLATE_PATH = HERE / "decision_review.html"

QUEUE_PRIORITY_ORDER = {
    "P0_ENABLED_CANARY": 0,
    "P2_HIGH_POTENTIAL_HUMAN_CALL": 1,
    "P1_QUICK_PROMOTE": 2,
    "P3_DEEP_REWORK": 3,
    "P4_SHIP_READY": 4,
}
SEVERITY_ORDER = {"blocker": 0, "major": 1, "minor": 2, "polish": 3}

# Custom Moonshine item GUIDs from `mod/src/emit.cpp` (`kCustomItems`) + key shipped quest items
CUSTOM_AND_QUEST_ITEMS: list[dict[str, Any]] = [
    {"guid": "fef6cd95-2256-534e-8ef1-747924e2581b", "name": "Cross-cut saw (moonshine_saw)", "category": "custom_quest", "price": 42},
    {"guid": "4bd373af-31e7-5def-a343-04017ace78b4", "name": "Purse (moonshine_purse)", "category": "custom_quest", "price": 20},
    {"guid": "f1c7428b-7de4-5067-8d07-e42320397005", "name": "Copper groschen (moonshine_copper_groschen)", "category": "custom_quest", "price": 1},
    {"guid": "f8485116-2fb8-5498-b5c3-1f0d97c0fbd8", "name": "Ledger (moonshine_ledger)", "category": "custom_quest", "price": 15},
    {"guid": "e03d6419-5130-515b-bf9d-977ae3a27e00", "name": "Book of fables (moonshine_fables_book)", "category": "custom_quest", "price": 25},
    {"guid": "ac5e3fab-7909-5f0f-b4d1-33c60b325d48", "name": "Sealed letter (moonshine_sealed_letter)", "category": "custom_quest", "price": 5},
    {"guid": "eb1037c6-c59b-51f5-b814-ad88d199e4a8", "name": "Good hood (moonshine_hood)", "category": "custom_quest", "price": 12},
    {"guid": "480c8833-5e17-5cb3-a33e-721eeb12e402", "name": "Copper kettle (moonshine_kettle)", "category": "custom_quest", "price": 30},
    {"guid": "7202ff02-6d46-5aea-87c1-ad23e9e98148", "name": "Jug of milk (moonshine_jug_of_milk)", "category": "custom_quest", "price": 2},
    {"guid": "090599a7-2d8c-53ca-a469-379744fb98d4", "name": "Grave goods (moonshine_grave_goods)", "category": "custom_quest", "price": 60},
    {"guid": "07ba89c1-c328-52b5-8f55-e87680fc3401", "name": "Book of rules / Quaestiunculae (moonshine_rules_book)", "category": "custom_quest", "price": 25},
    {"guid": "28a82f49-af59-5e76-82c2-6cae124194ca", "name": "Townsman's hood (moonshine_townsman_hood)", "category": "custom_quest", "price": 15},
    {"guid": "65184b80-b2a8-58b9-b726-447de5a8ac1d", "name": "Pair of ram's horns (moonshine_ram_horns)", "category": "custom_quest", "price": 10},
    {"guid": "44d0efd4-007c-5ff8-9fca-71684cc8f31d", "name": "Bundle of flax and straw (moonshine_flax_and_straw)", "category": "custom_quest", "price": 4},
    {"guid": "9c8eb033-9391-5770-a0ed-d217d60530cb", "name": "Plan of the pipes (moonshine_pipe_plan)", "category": "custom_quest", "price": 20},
    {"guid": "874897b3-25c3-5a55-8857-aa400e4399b6", "name": "Carved wooden songbird (moonshine_wooden_heart)", "category": "custom_quest", "price": 2},
    {"guid": "b2f8f5e3-8e5e-4600-a4bb-be17e2d4a058", "name": "Cheese (shipped)", "category": "food", "price": 4},
    {"guid": "6dc80a04-dad0-4259-a854-e085caa74cc1", "name": "Silver chalice (loot_silverChalice)", "category": "religious", "price": 500},
    {"guid": "bf7b7c2a-017b-4c7b-b9aa-0c4e29ce5913", "name": "Marigolds (herb)", "category": "herb", "price": 1},
    {"guid": "2f566495-fbee-4b58-9abb-6a5287b2e681", "name": "Digestive potion (potion_antidote_medium)", "category": "alchemy", "price": 25},
    {"guid": "5d44aaf8-9a56-4e9c-b5e3-ae9c6feecb03", "name": "Silver cup (shipped)", "category": "loot", "price": 45},
    {"guid": "64780844-4257-4d10-8d28-f3898221e11c", "name": "Pearl necklace (shipped)", "category": "loot", "price": 120},
    {"guid": "10ee3680-48cb-4f21-8349-590e531062e1", "name": "Silver brooch (shipped)", "category": "loot", "price": 65},
]


def normalize_decision_field(field: str) -> str:
    s = (field or "(scene_level)").strip()
    s = re.sub(r"\s+", "_", s)
    return s or "(scene_level)"


def compute_decision_key(quest_id: str, field: str, category: str, problem: str) -> str:
    """Compute a deterministic key stable across re-audits even if `L01`/`M02` numbering shifts.
    Uses `(quest_id, normalized_field, category)` when unique, plus an 8-hex stem hash for
    disambiguating multiple issues on `(scene_level)`."""
    nf = normalize_decision_field(field)
    stem_words = re.findall(r"[a-z0-9]+", (problem or "").lower())[:10]
    h = hashlib.sha256(f"{quest_id}|{nf}|{category}|{' '.join(stem_words)}".encode("utf-8")).hexdigest()[:8]
    return f"{quest_id}::{nf}::{h}"


def load_decisions_ledger(audit_dir: Path = DEFAULT_AUDIT_DIR) -> dict[str, dict[str, Any]]:
    """Load saved human decisions keyed by `decision_key`."""
    p = audit_dir / "decisions.json"
    if not p.is_file():
        return {}
    try:
        raw = json.loads(p.read_text(encoding="utf-8"))
        if isinstance(raw, dict) and "decisions" in raw and isinstance(raw["decisions"], dict):
            return raw["decisions"]
        if isinstance(raw, dict):
            return raw
    except Exception:
        pass
    return {}


def match_saved_decision(
    ledger: dict[str, dict[str, Any]],
    decision_key: str,
    quest_id: str,
    field: str,
    category: str,
) -> dict[str, Any] | None:
    """Match an issue to a saved decision by exact `decision_key`, falling back to
    `(quest_id, normalized_field, category)` if an LLM re-audit slightly rephrased `problem`."""
    if decision_key in ledger:
        return ledger[decision_key]
    nf = normalize_decision_field(field)
    if nf in ("(scene_level)", "npc_quest_lines.Skald_Structure", "npc_quest_lines.Skald_Branching"):
        return None
    candidates = [
        v
        for v in ledger.values()
        if v.get("quest_id") == quest_id
        and normalize_decision_field(v.get("field", "")) == nf
        and v.get("category") == category
    ]
    return candidates[0] if len(candidates) == 1 else None


class DecisionReviewWorkspace:
    """Loads all quest audit packets + live read-only `npcs.sqlite` context for interactive review."""

    def __init__(
        self,
        audit_dir: Path = DEFAULT_AUDIT_DIR,
        db_path: Path | None = None,
    ) -> None:
        self.audit_dir = audit_dir
        if db_path is None:
            cand = VOICE_CHARS_ROOT / "data" / "kcd2" / "npcs.sqlite"
            db_path = cand if cand.is_file() else (REPO_ROOT / "data" / "kcd2" / "npcs.sqlite")
        self.db_path = db_path
        self._conn: sqlite3.Connection | None = None
        if self.db_path.is_file():
            self._conn = sqlite3.connect(f"file:{self.db_path}?mode=ro", uri=True, check_same_thread=False)
            self._conn.row_factory = sqlite3.Row

        self._runtime_items = self._load_item_catalog()
        self.quest_packets: dict[str, dict[str, Any]] = {}
        self.downstream_links: dict[str, list[dict[str, str]]] = {}
        self.upstream_links: dict[str, dict[str, str]] = {}
        self.items: list[dict[str, Any]] = []
        self.ledger: dict[str, dict[str, Any]] = {}
        self.reload()

    def close(self) -> None:
        if self._conn is not None:
            self._conn.close()
            self._conn = None

    def _load_item_catalog(self) -> list[dict[str, Any]]:
        out = list(CUSTOM_AND_QUEST_ITEMS)
        seen = {x["guid"] for x in out}
        if self._conn is None:
            return out
        tables = {r[0] for r in self._conn.execute("SELECT name FROM sqlite_master WHERE type='table'")}
        if "npc_runtime_item" in tables:
            for r in self._conn.execute(
                """
                SELECT item_id, COALESCE(en_name, '') AS en_name, COALESCE(category, '') AS category,
                       ROUND(AVG(COALESCE(price, 0)), 1) AS price
                FROM npc_runtime_item
                WHERE COALESCE(en_name, '') <> ''
                GROUP BY item_id
                ORDER BY en_name
                """
            ):
                if r["item_id"] in seen:
                    continue
                seen.add(r["item_id"])
                out.append(
                    {
                        "guid": r["item_id"],
                        "name": r["en_name"],
                        "category": r["category"],
                        "price": r["price"],
                    }
                )
        return out

    def search_items(self, query: str, limit: int = 12) -> list[dict[str, Any]]:
        q = (query or "").strip().lower()
        if not q:
            return CUSTOM_AND_QUEST_ITEMS[:limit]
        tokens = [t for t in re.findall(r"[a-z0-9]{2,}", q) if t not in {"the", "and", "for", "with", "his", "her", "some", "from", "that", "which", "item", "reward"}]
        if not tokens:
            tokens = [q]
        scored: list[tuple[int, str, dict[str, Any]]] = []
        for it in self._runtime_items:
            hay = f"{it['name']} {it['category']} {it['guid']}".lower()
            hits = sum(2 if re.search(rf"\b{re.escape(t)}", hay) else (1 if t in hay else 0) for t in tokens)
            if hits > 0:
                is_custom = 1 if it["category"] == "custom_quest" else 0
                scored.append((-(hits * 10 + is_custom), it["name"], it))
        scored.sort(key=lambda x: (x[0], x[1]))
        return [x[2] for x in scored[:limit]]

    def _read_live_field_value(self, quest_id: str, field: str) -> str:
        if self._conn is None or not field:
            return ""
        if field.startswith("npc_quest_text."):
            col = field.split(".", 1)[1]
            valid_cols = {r[1] for r in self._conn.execute("PRAGMA table_info(npc_quest_text)")}
            if col in valid_cols:
                row = self._conn.execute(f"SELECT COALESCE({col}, '') FROM npc_quest_text WHERE quest_id = ?", (quest_id,)).fetchone()
                return row[0] if row else ""
        if field.startswith("npc_quest_lines."):
            fk = field.split(".", 1)[1]
            row = self._conn.execute("SELECT COALESCE(text, '') FROM npc_quest_lines WHERE quest_id = ? AND field = ?", (quest_id, fk)).fetchone()
            return row[0] if row else ""
        return ""

    def reload(self) -> None:
        self.ledger = load_decisions_ledger(self.audit_dir)
        self.quest_packets.clear()
        self.downstream_links.clear()
        self.upstream_links.clear()

        for jf in sorted(self.audit_dir.glob("*/*.json")):
            try:
                pkt = json.loads(jf.read_text(encoding="utf-8"))
                qid = pkt.get("quest_id")
                if qid:
                    self.quest_packets[qid] = pkt
            except Exception:
                continue

        # Build chain topology from live DB (`npc_slate`) if available
        if self._conn is not None:
            tables = {r[0] for r in self._conn.execute("SELECT name FROM sqlite_master WHERE type='table'")}
            if "npc_slate" in tables:
                q_titles = {qid: pkt.get("name", qid) for qid, pkt in self.quest_packets.items()}
                for r in self._conn.execute("SELECT quest_id, COALESCE(after_quest_id, '') AS aft, COALESCE(after_how, '') AS how FROM npc_slate"):
                    qid, aft, how = r["quest_id"], r["aft"], r["how"]
                    if aft:
                        self.upstream_links[qid] = {
                            "quest_id": aft,
                            "name": q_titles.get(aft, aft),
                            "after_how": how or "any",
                        }
                        self.downstream_links.setdefault(aft, []).append(
                            {
                                "quest_id": qid,
                                "name": q_titles.get(qid, qid),
                                "after_how": how or "any",
                            }
                        )

        raw_items: list[dict[str, Any]] = []
        for qid, pkt in self.quest_packets.items():
            sc = pkt.get("scorecard") or {}
            q_queue = sc.get("priority_queue", "P3_DEEP_REWORK")
            q_score = float(sc.get("overall_score") or 0.0)
            for idx, iss in enumerate(sc.get("human_decision_issues") or []):
                fld = iss.get("field", "(scene_level)")
                cat = iss.get("category", "narrative_sense")
                prob = iss.get("problem", "")
                dkey = compute_decision_key(qid, fld, cat, prob)
                saved = match_saved_decision(self.ledger, dkey, qid, fld, cat)
                live_val = self._read_live_field_value(qid, fld) or iss.get("current_text", "")
                stale = bool(
                    saved
                    and saved.get("status") == "decided"
                    and saved.get("field_snapshot") is not None
                    and live_val != saved.get("field_snapshot")
                )

                raw_items.append(
                    {
                        "decision_key": dkey,
                        "quest_id": qid,
                        "quest_name": pkt.get("name", qid),
                        "story_id": pkt.get("story_id", ""),
                        "story_title": pkt.get("story_title", ""),
                        "kind": pkt.get("kind", ""),
                        "is_enabled": bool(pkt.get("is_enabled")),
                        "overall_score": q_score,
                        "priority_queue": q_queue,
                        "report_md": pkt.get("report_md", ""),
                        "issue_id": iss.get("issue_id", f"H{idx+1:02d}"),
                        "source": iss.get("source", ""),
                        "severity": iss.get("severity", "major"),
                        "category": cat,
                        "field": fld,
                        "line_ref": iss.get("line_ref", ""),
                        "current_text": live_val,
                        "problem": prob,
                        "human_options": list(iss.get("human_options") or []),
                        "status": (saved or {}).get("status", "pending"),  # "pending" | "decided" | "deferred" | "dismissed"
                        "chosen_option_index": (saved or {}).get("chosen_option_index"),
                        "chosen_option_text": (saved or {}).get("chosen_option_text", ""),
                        "note": (saved or {}).get("note", ""),
                        "updated_at": (saved or {}).get("updated_at", ""),
                        "field_changed_since_decision": stale,
                    }
                )

        # Sort in optimal human triage order:
        # 1. Queue priority (`P0_ENABLED_CANARY`, `P2_HIGH_POTENTIAL_HUMAN_CALL`, `P1`, `P3`, `P4`)
        # 2. Within P0: worst score first; within P2/P1: highest score first (closest to ship!)
        # 3.Quest grouping together so all questions on one quest are answered back-to-back!
        def sort_key(it: dict[str, Any]) -> tuple:
            q_ord = QUEUE_PRIORITY_ORDER.get(it["priority_queue"], 9)
            score_dir = it["overall_score"] if it["priority_queue"] in ("P0_ENABLED_CANARY", "P3_DEEP_REWORK") else -it["overall_score"]
            sev_ord = SEVERITY_ORDER.get(it["severity"], 9)
            return (q_ord, score_dir, it["quest_name"], sev_ord, it["issue_id"])

        raw_items.sort(key=sort_key)
        self.items = raw_items

    def get_quest_full_context(self, quest_id: str) -> dict[str, Any] | None:
        pkt = self.quest_packets.get(quest_id)
        if not pkt:
            return None

        db_text: dict[str, str] = {}
        db_lines: dict[str, str] = {}
        slate_meta: dict[str, Any] = {}
        quest_comments: list[dict[str, str]] = []
        cast_details: list[dict[str, Any]] = []

        if self._conn is not None:
            tables = {r[0] for r in self._conn.execute("SELECT name FROM sqlite_master WHERE type='table'")}
            trow = self._conn.execute("SELECT * FROM npc_quest_text WHERE quest_id = ?", (quest_id,)).fetchone()
            if trow:
                db_text = {k: (trow[k] or "") for k in trow.keys() if k != "quest_id"}
            for lrow in self._conn.execute("SELECT field, text FROM npc_quest_lines WHERE quest_id = ? ORDER BY field", (quest_id,)):
                db_lines[lrow["field"]] = lrow["text"] or ""
            qrow = self._conn.execute("SELECT * FROM npc_quest WHERE quest_id = ?", (quest_id,)).fetchone()
            if qrow:
                slate_meta["npc_quest"] = {k: qrow[k] for k in qrow.keys()}
            if "npc_slate" in tables:
                srow = self._conn.execute("SELECT * FROM npc_slate WHERE quest_id = ?", (quest_id,)).fetchone()
                if srow:
                    slate_meta["npc_slate"] = {k: srow[k] for k in srow.keys()}
            if "npc_quest_comment" in tables:
                for crow in self._conn.execute(
                    "SELECT field, comment, written_at FROM npc_quest_comment WHERE quest_id = ? ORDER BY field",
                    (quest_id,),
                ):
                    quest_comments.append(dict(crow))

            # Load cast profiles & full bios for the Cast tab
            role_pairs = [
                ("giver", pkt.get("giver_soul") or ""),
                ("target", pkt.get("target_soul") or ""),
                ("helper", db_lines.get("helper_soul", "")),
                ("counsel", db_lines.get("counsel_soul", "")),
                ("onward", db_lines.get("onward_soul", "")),
                ("witness", db_lines.get("seen_with", "")),
            ]
            seen_s: set[str] = set()
            for role, sn in role_pairs:
                if not sn or sn in seen_s:
                    continue
                seen_s.add(sn)
                nrow = self._conn.execute(
                    """
                    SELECT n.soul_name, COALESCE(n.gender, '') AS gender, COALESCE(n.occupation, '') AS occupation,
                           COALESCE(n.social_class, '') AS social_class, COALESCE(n.settlement, '') AS settlement,
                           COALESCE(g.full_name, n.display_name, n.soul_name) AS full_name
                    FROM npc n LEFT JOIN generated_name g USING (soul_id) WHERE n.soul_name = ?
                    """,
                    (sn,),
                ).fetchone()
                if not nrow:
                    continue
                prow = (
                    self._conn.execute(
                        "SELECT COALESCE(card,'') AS card, COALESCE(self_account,'') AS self_account, COALESCE(long_bio,'') AS long_bio, COALESCE(issues,'') AS issues FROM npc_person WHERE soul_name = ?",
                        (sn,),
                    ).fetchone()
                    if "npc_person" in tables
                    else None
                )
                crow = (
                    self._conn.execute(
                        "SELECT COALESCE(dress_tier,'') AS dress_tier, COALESCE(appearance_summary,'') AS appearance_summary FROM npc_clothing WHERE soul_name = ?",
                        (sn,),
                    ).fetchone()
                    if "npc_clothing" in tables
                    else None
                )
                trow_tr = (
                    self._conn.execute("SELECT trade, why FROM npc_trade WHERE soul_name = ?", (sn,)).fetchone()
                    if "npc_trade" in tables
                    else None
                )
                dprow = (
                    self._conn.execute("SELECT public_by_day FROM npc_day_place WHERE soul_name = ?", (sn,)).fetchone()
                    if "npc_day_place" in tables
                    else None
                )
                routines = []
                pos_xyz = None
                if "npc_routine" in tables:
                    for rr in self._conn.execute(
                        "SELECT start_min, end_min, activity_family, COALESCE(place_name,'') AS place_name, pos_x, pos_y, pos_z FROM npc_routine WHERE is_default = 1 AND soul_name = ? ORDER BY slot",
                        (sn,),
                    ):
                        routines.append(
                            f"{(rr['start_min'] or 0)//60:02d}:{(rr['start_min'] or 0)%60:02d}-{(rr['end_min'] or 0)//60:02d}:{(rr['end_min'] or 0)%60:02d} {rr['activity_family']}"
                            + (f"@{rr['place_name']}" if rr["place_name"] else "")
                        )
                        if pos_xyz is None and rr["pos_x"] is not None:
                            pos_xyz = [round(float(rr["pos_x"]), 1), round(float(rr["pos_y"]), 1), round(float(rr["pos_z"] or 0.0), 1)]
                ops = (
                    [dict(r) for r in self._conn.execute("SELECT about, text FROM npc_opinion WHERE soul_name = ? ORDER BY about LIMIT 8", (sn,))]
                    if "npc_opinion" in tables
                    else []
                )
                kns = (
                    [
                        dict(r)
                        for r in self._conn.execute(
                            "SELECT topic_key, label, trust, COALESCE(after_quest,'') AS after_quest, COALESCE(after_how,'') AS after_how, text FROM npc_knowledge WHERE soul_name = ? ORDER BY rowid LIMIT 10",
                            (sn,),
                        )
                    ]
                    if "npc_knowledge" in tables
                    else []
                )
                cast_details.append(
                    {
                        "role": role,
                        "soul_name": sn,
                        "full_name": nrow["full_name"],
                        "gender": nrow["gender"],
                        "occupation": nrow["occupation"],
                        "routine_trade": f"{trow_tr['trade']} ({trow_tr['why']})" if trow_tr else "",
                        "social_class": nrow["social_class"],
                        "settlement": nrow["settlement"],
                        "public_by_day": dprow[0] if dprow else None,
                        "appearance_summary": crow["appearance_summary"] if crow else "",
                        "pos": pos_xyz,
                        "teleport_cmd": f"#player:SetWorldPos({{x={pos_xyz[0]}, y={pos_xyz[1]}, z={pos_xyz[2]}}})" if pos_xyz else "",
                        "routines": routines,
                        "card": prow["card"] if prow else "",
                        "self_account": prow["self_account"] if prow else "",
                        "long_bio": prow["long_bio"] if prow else "",
                        "person_issues": prow["issues"] if prow else "",
                        "opinions": ops,
                        "knowledge": kns,
                    }
                )

        # Suggested KCD2 item GUIDs for `reward_class` / item questions on this quest
        s_slate = slate_meta.get("npc_slate") or {}
        reward_hint_query = f"{s_slate.get('reward_text', '')} {db_text.get('thanks', '')} {db_text.get('offer', '')}"
        suggested_items = self.search_items(reward_hint_query, limit=8)

        return {
            "quest_id": quest_id,
            "name": pkt.get("name", quest_id),
            "kind": pkt.get("kind", ""),
            "story_id": pkt.get("story_id", ""),
            "story_title": pkt.get("story_title", ""),
            "is_enabled": bool(pkt.get("is_enabled")),
            "level": pkt.get("level", ""),
            "report_md": pkt.get("report_md", ""),
            "upstream": self.upstream_links.get(quest_id),
            "downstream": self.downstream_links.get(quest_id, []),
            "scorecard": pkt.get("scorecard") or {},
            "source_dossier": pkt.get("source_dossier"),
            "paths": pkt.get("paths") or [],
            "db_text": db_text,
            "db_lines": db_lines,
            "slate_meta": slate_meta,
            "quest_comments": quest_comments,
            "cast_details": cast_details,
            "suggested_items": suggested_items,
            "quest_decisions": [it for it in self.items if it["quest_id"] == quest_id],
        }

    def record_decision(
        self,
        decision_key: str,
        status: str,
        chosen_option_index: int | None = None,
        note: str = "",
    ) -> dict[str, Any]:
        """Persist a human decision to `decisions.json` and regenerate `DECISIONS.md`."""
        valid_statuses = {"pending", "decided", "deferred", "dismissed"}
        if status not in valid_statuses:
            raise ValueError(f"Invalid status {status!r}; expected one of {sorted(valid_statuses)}")

        # Support prefix matching from CLI (`--decide 21afed4cdb2c::npc_quest_lines.reward_class`)
        target = next((it for it in self.items if it["decision_key"] == decision_key), None)
        if target is None:
            matches = [it for it in self.items if it["decision_key"].startswith(decision_key)]
            if len(matches) == 1:
                target = matches[0]
            elif len(matches) > 1:
                raise KeyError(f"Ambiguous decision key prefix {decision_key!r}: {[m['decision_key'] for m in matches[:5]]}")
            else:
                raise KeyError(f"Unknown decision key {decision_key!r}")

        real_key = target["decision_key"]
        if status == "pending":
            self.ledger.pop(real_key, None)
            target["status"] = "pending"
            target["chosen_option_index"] = None
            target["chosen_option_text"] = ""
            target["note"] = ""
            target["updated_at"] = ""
        else:
            opts = target["human_options"]
            opt_txt = ""
            if chosen_option_index is not None and 1 <= chosen_option_index <= len(opts):
                opt_txt = opts[chosen_option_index - 1]
            stamp = datetime.now(timezone.utc).isoformat(timespec="seconds")
            entry = {
                "decision_key": real_key,
                "quest_id": target["quest_id"],
                "quest_name": target["quest_name"],
                "story_title": target["story_title"],
                "field": target["field"],
                "category": target["category"],
                "severity": target["severity"],
                "problem": target["problem"],
                "status": status,
                "chosen_option_index": chosen_option_index,
                "chosen_option_text": opt_txt,
                "note": (note or "").strip(),
                "field_snapshot": target["current_text"],
                "updated_at": stamp,
            }
            self.ledger[real_key] = entry
            target["status"] = status
            target["chosen_option_index"] = chosen_option_index
            target["chosen_option_text"] = opt_txt
            target["note"] = entry["note"]
            target["updated_at"] = stamp
            target["field_changed_since_decision"] = False

        self._save_ledger_atomic()
        self.write_decisions_markdown()
        return target

    def _save_ledger_atomic(self) -> None:
        self.audit_dir.mkdir(parents=True, exist_ok=True)
        dest = self.audit_dir / "decisions.json"
        payload = {
            "schema_version": 1,
            "updated_at": datetime.now(timezone.utc).isoformat(timespec="seconds"),
            "decisions": dict(sorted(self.ledger.items())),
        }
        fd, tmp_name = tempfile.mkstemp(prefix=".decisions_", suffix=".json", dir=str(self.audit_dir))
        try:
            with os.fdopen(fd, "w", encoding="utf-8") as fh:
                json.dump(payload, fh, indent=2, ensure_ascii=False)
                fh.write("\n")
            os.replace(tmp_name, dest)
        except Exception:
            if os.path.exists(tmp_name):
                os.unlink(tmp_name)
            raise

    def summary_stats(self) -> dict[str, Any]:
        counts = {"total": len(self.items), "pending": 0, "decided": 0, "deferred": 0, "dismissed": 0}
        by_queue: dict[str, dict[str, int]] = {}
        for it in self.items:
            st = it["status"]
            counts[st] = counts.get(st, 0) + 1
            q = it["priority_queue"]
            qb = by_queue.setdefault(q, {"total": 0, "pending": 0, "decided": 0, "deferred": 0, "dismissed": 0})
            qb["total"] += 1
            qb[st] = qb.get(st, 0) + 1
        return {"counts": counts, "by_queue": by_queue}

    def render_decisions_markdown(self) -> str:
        """Render a clean, agent-executable `DECISIONS.md` handoff specification."""
        stats = self.summary_stats()["counts"]
        stamp = datetime.now(timezone.utc).strftime("%Y-%m-%d %H:%M UTC")
        out: list[str] = []
        out.append("# Human-in-the-Loop Quest Audit Decisions (`DECISIONS.md`)")
        out.append("")
        out.append(
            f"**Updated:** {stamp} | **Decided:** `{stats['decided']}` | **Dismissed (As-Is):** `{stats['dismissed']}` | "
            f"**Deferred:** `{stats['deferred']}` | **Pending Review:** `{stats['pending']}` / `{stats['total']}`"
        )
        out.append("")
        out.append(
            "> **Agent Handoff Usage:** Every item under **1. Approved Decisions to Execute** has been signed off by a human reviewer. "
            "Apply the chosen option and implementation note to the target quest/NPC tables, rebuild/test the mod, and re-run `scripts/audit_quests.py`."
        )
        out.append("")

        decided_items = [it for it in self.items if it["status"] == "decided"]
        dismissed_items = [it for it in self.items if it["status"] == "dismissed"]
        deferred_items = [it for it in self.items if it["status"] == "deferred"]

        out.append(f"## 1. Approved Decisions to Execute (`{len(decided_items)}`)")
        out.append("")
        if not decided_items:
            out.append("_No approved decisions recorded yet. Launch `python3 scripts/review_quest_decisions.py` to review open items._")
            out.append("")
        else:
            by_q: dict[str, list[dict[str, Any]]] = {}
            for it in decided_items:
                by_q.setdefault(it["quest_id"], []).append(it)
            for qid, qitems in by_q.items():
                first = qitems[0]
                en_lbl = "Enabled" if first["is_enabled"] else "Experimental"
                out.append(f"### {first['quest_name']} (`{qid}`) — *{first['story_title']}* (`{first['kind']}`, {en_lbl})")
                out.append("")
                for it in qitems:
                    stale_tag = " *(⚠️ DB field changed since decision)*" if it.get("field_changed_since_decision") else ""
                    out.append(f"- **`{it['decision_key']}`** [{it['severity'].upper()} / `{it['category']}`] on `{it['field']}`{stale_tag}")
                    out.append(f"  - **Problem:** {it['problem']}")
                    if it["current_text"]:
                        out.append(f"  - **Current Value:** `{it['current_text']}`")
                    if it["chosen_option_text"]:
                        out.append(f"  - **Chosen Direction (Option {it['chosen_option_index']}):** {it['chosen_option_text']}")
                    else:
                        out.append("  - **Chosen Direction:** Custom instruction (see note below)")
                    if it["note"]:
                        out.append(f"  - **Reviewer Note / Exact Specification:** {it['note']}")
                out.append("")

        if dismissed_items:
            out.append(f"## 2. Dismissed / Intentional As-Is (`{len(dismissed_items)}`)")
            out.append("")
            for it in dismissed_items:
                note_tail = f" — *Reason:* {it['note']}" if it["note"] else ""
                out.append(f"- **{it['quest_name']}** (`{it['quest_id']}`, `{it['field']}`): {it['problem']}{note_tail}")
            out.append("")

        if deferred_items:
            out.append(f"## 3. Deferred for Later (`{len(deferred_items)}`)")
            out.append("")
            for it in deferred_items:
                note_tail = f" — *Note:* {it['note']}" if it["note"] else ""
                out.append(f"- **{it['quest_name']}** (`{it['quest_id']}`, `{it['field']}`): {it['problem']}{note_tail}")
            out.append("")

        return "\n".join(out) + "\n"

    def write_decisions_markdown(self, out_path: Path | None = None) -> Path:
        dest = out_path or (self.audit_dir / "DECISIONS.md")
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(self.render_decisions_markdown(), encoding="utf-8")
        return dest

    def sync_decisions_to_db_notes(self) -> int:
        """Explicit opt-in (`--sync-db-notes`): write `decided` items as `user:` guidance rows
        into `npc_quest_comment` in `npcs.sqlite` so `generate_kcd2_circles.py` and `quest_editor.py`
        see them directly."""
        if not self.db_path.is_file():
            raise FileNotFoundError(f"Database not found at {self.db_path}")
        conn = sqlite3.connect(self.db_path)
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS npc_quest_comment (
                quest_id TEXT NOT NULL,
                field TEXT NOT NULL,
                comment TEXT NOT NULL,
                text_then TEXT,
                written_at TEXT NOT NULL,
                PRIMARY KEY (quest_id, field)
            )
            """
        )
        synced = 0
        stamp = datetime.now(timezone.utc).isoformat(timespec="seconds")
        for it in self.items:
            if it["status"] != "decided":
                continue
            fld = it["field"]
            if fld.startswith(("npc_quest_text.", "npc_quest_lines.")):
                short_fld = fld.split(".", 1)[1]
            else:
                short_fld = f"_decision_{it['decision_key'].rsplit('::', 1)[-1]}"
            parts = []
            if it["chosen_option_text"]:
                parts.append(it["chosen_option_text"])
            if it["note"]:
                parts.append(it["note"])
            directive = " — ".join(parts) or it["problem"]
            comment_txt = f"user: [HITL decision] {directive}"
            conn.execute(
                "INSERT OR REPLACE INTO npc_quest_comment VALUES (?, ?, ?, ?, ?)",
                (it["quest_id"], short_fld, comment_txt, it["current_text"] or "", stamp),
            )
            synced += 1
        conn.commit()
        conn.close()
        return synced


def make_http_handler(workspace: DecisionReviewWorkspace):
    """Build a `BaseHTTPRequestHandler` subclass bound to `workspace`."""

    class ReviewHandler(BaseHTTPRequestHandler):
        def log_message(self, fmt: str, *args: Any) -> None:
            return  # Keep terminal quiet during interactive browsing

        def _send_json(self, payload: Any, status: int = HTTPStatus.OK) -> None:
            raw = json.dumps(payload, ensure_ascii=False).encode("utf-8")
            self.send_response(status)
            self.send_header("Content-Type", "application/json; charset=utf-8")
            self.send_header("Content-Length", str(len(raw)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(raw)

        def _send_text(self, body: str, content_type: str = "text/html; charset=utf-8", status: int = HTTPStatus.OK) -> None:
            raw = body.encode("utf-8")
            self.send_response(status)
            self.send_header("Content-Type", content_type)
            self.send_header("Content-Length", str(len(raw)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(raw)

        def do_GET(self) -> None:  # noqa: N802
            parsed = urlparse(self.path)
            path = parsed.path
            qs = parse_qs(parsed.query)

            if path in ("/", "/index.html"):
                if not HTML_TEMPLATE_PATH.is_file():
                    self._send_text("Missing decision_review.html", "text/plain; charset=utf-8", HTTPStatus.INTERNAL_SERVER_ERROR)
                    return
                self._send_text(HTML_TEMPLATE_PATH.read_text(encoding="utf-8"))
                return

            if path == "/decisions.md":
                self._send_text(workspace.render_decisions_markdown(), "text/markdown; charset=utf-8")
                return

            if path == "/api/items":
                self._send_json(
                    {
                        "stats": workspace.summary_stats(),
                        "items": workspace.items,
                    }
                )
                return

            if path.startswith("/api/quest/"):
                qid = unquote(path.removeprefix("/api/quest/")).strip("/")
                ctx = workspace.get_quest_full_context(qid)
                if ctx is None:
                    self._send_json({"error": f"Unknown quest_id {qid!r}"}, HTTPStatus.NOT_FOUND)
                    return
                self._send_json(ctx)
                return

            if path == "/api/item-search":
                q = (qs.get("q") or [""])[0]
                self._send_json({"items": workspace.search_items(q, limit=15)})
                return

            self._send_json({"error": f"Not found: {path}"}, HTTPStatus.NOT_FOUND)

        def do_POST(self) -> None:  # noqa: N802
            parsed = urlparse(self.path)
            length = int(self.headers.get("Content-Length") or 0)
            raw_body = self.rfile.read(length).decode("utf-8") if length > 0 else "{}"
            try:
                body = json.loads(raw_body)
            except json.JSONDecodeError:
                self._send_json({"error": "Invalid JSON body"}, HTTPStatus.BAD_REQUEST)
                return

            if parsed.path == "/api/decide":
                try:
                    dkey = str(body.get("decision_key") or "")
                    status = str(body.get("status") or "decided")
                    opt_idx = body.get("chosen_option_index")
                    if opt_idx is not None:
                        opt_idx = int(opt_idx)
                    note = str(body.get("note") or "")
                    updated = workspace.record_decision(
                        decision_key=dkey,
                        status=status,
                        chosen_option_index=opt_idx,
                        note=note,
                    )
                    self._send_json({"ok": True, "item": updated, "stats": workspace.summary_stats()})
                except (KeyError, ValueError) as exc:
                    self._send_json({"error": str(exc)}, HTTPStatus.BAD_REQUEST)
                return

            if parsed.path == "/api/reload":
                workspace.reload()
                self._send_json({"ok": True, "stats": workspace.summary_stats(), "items": workspace.items})
                return

            self._send_json({"error": f"Not found: {parsed.path}"}, HTTPStatus.NOT_FOUND)

    return ReviewHandler


def create_review_server(
    workspace: DecisionReviewWorkspace,
    host: str = "127.0.0.1",
    port: int = 8780,
) -> ThreadingHTTPServer:
    return ThreadingHTTPServer((host, port), make_http_handler(workspace))
