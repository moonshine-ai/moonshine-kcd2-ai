#!/usr/bin/env python3
"""Shared SQLite + `npc_refined` mutation helpers for applying quest audit updates."""

from __future__ import annotations

import json
import re
import sqlite3
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
VOICE_CHARS = REPO_ROOT.parent / "moonshine-voice-characters"
DEFAULT_DB = VOICE_CHARS / "data" / "kcd2" / "npcs.sqlite"

sys.path.insert(0, str(VOICE_CHARS / "scripts"))
import refined  # noqa: E402

HEX12_RE = re.compile(r"^[0-9a-f]{12}$")
STAGE_TAG_RE = re.compile(r"<(?:hic|haha|sigh|laugh|cough)>|\*[^*]+\*|\[[^\]]+\]", re.I)
DASH_RE = re.compile("\u2014|\u2013|-{2,}|(?<= )-(?= )")


def clean_prose(text: str, allow_newlines: bool = True) -> str:
    """Enforce house-style punctuation (no em/en/spaced dashes, no inline TTS stage tags)."""
    s = STAGE_TAG_RE.sub("", text or "")
    s = DASH_RE.sub(", ", s)
    s = re.sub(r"[ \t]+,", ",", s)
    s = re.sub(r",[ \t]*,", ",", s)
    if allow_newlines:
        s = "\n".join(re.sub(r"[ \t]{2,}", " ", ln).strip() for ln in s.splitlines()).strip()
    else:
        s = re.sub(r"\s+", " ", s).strip()
    return s


def set_quest_field(
    conn: sqlite3.Connection,
    qid: str,
    field: str,
    value: str,
    note: str = "quest_audit",
    source: str = "prompted",
) -> None:
    """Write a quest prose or mechanical field to `npc_quest_text` / `npc_quest_lines` / `npc_quest_draft`
    and record non-mechanical prose fields in `npc_refined` so `quest_lint` sees zero drift."""
    is_mech = field in refined.MECHANICS_LINES
    val = value.strip() if is_mech else clean_prose(value, allow_newlines=(field in ("letter", "charm", "note", "directions", "chest_paper", "thanks_keepsake", "counsel_ask_yes")))

    # Update draft JSON if present
    drow = conn.execute("SELECT text FROM npc_quest_draft WHERE quest_id=?", (qid,)).fetchone()
    if drow and drow[0]:
        try:
            d = json.loads(drow[0])
            d[field] = val
            conn.execute("UPDATE npc_quest_draft SET text=? WHERE quest_id=?", (json.dumps(d, ensure_ascii=False), qid))
        except Exception:
            pass

    key = refined.scene_key(conn, qid)
    basis = refined.quest_basis(conn, qid)

    if field in refined.QUEST_TEXT_COLUMNS:
        old_r = conn.execute(f'SELECT "{field}" FROM npc_quest_text WHERE quest_id=?', (qid,)).fetchone()
        was = old_r[0] if old_r else None
        conn.execute(f'UPDATE npc_quest_text SET "{field}"=? WHERE quest_id=?', (val, qid))
        if field == "name":
            conn.execute("UPDATE npc_quest SET name=? WHERE quest_id=?", (val, qid))
        refined.record(conn, "quest", key, "", field, val, source, note, was=was, basis=basis)
    else:
        old_r = conn.execute("SELECT text FROM npc_quest_lines WHERE quest_id=? AND field=?", (qid, field)).fetchone()
        was = old_r[0] if old_r else None
        if val == "" and is_mech:
            conn.execute("DELETE FROM npc_quest_lines WHERE quest_id=? AND field=?", (qid, field))
        else:
            conn.execute("INSERT OR REPLACE INTO npc_quest_lines (quest_id, field, text) VALUES (?, ?, ?)", (qid, field, val))
        if not is_mech and val != "":
            refined.record(conn, "quest", key, "", field, val, source, note, was=was, basis=basis)
        elif is_mech:
            conn.execute("DELETE FROM npc_refined WHERE tbl='quest' AND key=? AND field=?", (key, field))


def set_quest_reward(
    conn: sqlite3.Connection,
    qid: str,
    *,
    reward_kind: str | None = None,
    reward_groschen: int | None = None,
    reward_class: str | None = None,
    reward_count: int | None = None,
) -> None:
    if reward_kind is not None:
        conn.execute("UPDATE npc_slate SET reward_kind=? WHERE quest_id=?", (reward_kind, qid))
    if reward_groschen is not None:
        conn.execute("UPDATE npc_slate SET reward_groschen=? WHERE quest_id=?", (int(reward_groschen), qid))
        conn.execute("UPDATE npc_quest SET reward_groschen=? WHERE quest_id=?", (int(reward_groschen), qid))
    if reward_class is not None:
        set_quest_field(conn, qid, "reward_class", reward_class)
    if reward_count is not None:
        set_quest_field(conn, qid, "reward_count", str(reward_count) if reward_count > 1 else "")


def set_person_field(
    conn: sqlite3.Connection,
    soul: str,
    field: str,
    value: str,
    sub: str = "",
    note: str = "quest_audit_bio",
    source: str = "prompted",
) -> None:
    """Update `npc_person`, `npc_card`, `npc_seed_answer`, `npc_opinion`, or `npc_knowledge` + `npc_refined`."""
    key = f"soul:{soul}"
    basis = refined.soul_basis(conn, soul)
    val = value.strip() if (sub.startswith("knowledge:") and field in ("after_quest", "after_how", "trust", "clue_quest", "clue_blank")) else clean_prose(value, allow_newlines=False)

    probe = refined.Row("person", key, sub, field, "", "", "", None, {}, "")
    was = refined.live_value(conn, probe)
    row = refined.Row("person", key, sub, field, val, source, note, was, basis, refined.now())
    if refined.apply_row(conn, row):
        refined.record(conn, "person", key, sub, field, val, source, note, was=was, basis=basis)


def clear_resolved_person_issues(conn: sqlite3.Connection, soul: str) -> None:
    """Mark non-soft `npc_person.issues` resolved after updating a cast member's refined bio/card."""
    row = conn.execute("SELECT issues FROM npc_person WHERE soul_name=?", (soul,)).fetchone()
    if not row or not row[0]:
        return
    parts = [p.strip() for p in row[0].split(";") if p.strip()]
    softened = [p if p.endswith("(soft)") else f"{p} (soft; mended by quest_audit)" for p in parts]
    conn.execute("UPDATE npc_person SET issues=? WHERE soul_name=?", ("; ".join(softened), soul))
