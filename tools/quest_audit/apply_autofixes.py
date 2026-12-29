#!/usr/bin/env python3
"""Chunk A: Apply all 578 `QUEST_TEXT` and `UPDATE_BIO` autofixes to `npcs.sqlite` + `npc_refined`."""

from __future__ import annotations

import json
import re
import sqlite3
from pathlib import Path

from apply_helpers import (
    DEFAULT_DB,
    HEX12_RE,
    REPO_ROOT,
    clear_resolved_person_issues,
    set_person_field,
    set_quest_field,
)

PREFIXES = (
    "Write ", "Add ", "Replace ", "Rewrite ", "Expand ", "Tighten ",
    "Trim ", "Remove ", "Refer to ", "Use ", "Update ", "Strip ",
    "Front-load", "Move ", "Gate ", "Set ",
)

# Exact 1403-voiced replacements for the 13 instruction-style `QUEST_TEXT` items
BESPOKE_QUEST_TEXT: dict[tuple[str, str], str] = {
    ("8128f3728506", "npc_quest_lines.greet_offer"): "Sakra, my cellar is still locked tight and the thuds under those stones haven't let up.",
    ("9654b87dc6b4", "npc_quest_lines.greet_offer"): "God's nails, a woman can't even keep her own ovens without some lazy kinsman claiming the roof!",
    ("0d0389c3a063", "npc_quest_lines.accept"): "I'll find Thomas at the tavern and ask what he knows about those voices.",
    ("3fd6ec9c8213", "npc_quest_lines.greet_offer"): "Keep your voice down, lad. My gut still burns like hot coals, and we have business to finish.",
    ("621de4c29420", "npc_quest_lines.greet_offer"): "By God's wounds, nine years since the wedding and that old woman still keeps what's mine!",
    ("621de4c29420", "npc_quest_lines.opener"): "You sound angry enough to chew iron. Who kept what's yours?",
    ("d95f87482c53", "npc_quest_lines.expose"): "I know where you sleep, Father. Give the prayer back and say a mass for Matthew free of charge, or the archdeacon hears.",
    ("979c4fccd41b", "npc_quest_lines.open"): "Benesh the bell-ringer sent me. He says you took the parish chalice at Easter and can prove it. Put it back quietly.",
    ("621de4c29420", "npc_quest_lines.log_completed_persuaded"): "I managed to talk Cecily into giving up the dowry kettle and carried it back to Pschitoky. John was satisfied and gave me a hot meal.",
    ("c25f8b641a23", "npc_quest_text.description"): "Marika Bell, a townswoman in Kuttenberg, believes her long-lost husband Alan is farming in Pschitoky. She gave me a letter to put in his hands. Let's see if this farmer is really her ghost.",
    ("c25f8b641a23", "npc_quest_text.log_started"): "Marika Bell gave me a letter for a farmer named Alan in Pschitoky, hoping he's her lost husband. I just have to hand it to him.",
    ("c25f8b641a23", "npc_quest_lines.greet_owed"): "Have you made it out to Pschitoky yet? I won't sleep a wink until I know that letter is safe in Alan's hands.",
    ("c25f8b641a23", "npc_quest_lines.letter"): "My dearest Alan. If this finds you, know that your Marika did not perish in the church fire. I hid in the woods and dragged myself to Kuttenberg with Benesh and the others. My leg is badly healed and we live poorly under a ruined roof, but I have never stopped asking for you. They say a farmer with your face lives in Pschitoky. If it is you, I beg you to come to the silver town. Your devoted wife, Marika.",
}


def resolve_soul(conn: sqlite3.Connection, raw_soul: str, topic_hint: str = "") -> str:
    if conn.execute("SELECT 1 FROM npc WHERE soul_name=?", (raw_soul,)).fetchone():
        return raw_soul
    if topic_hint:
        rk = conn.execute(
            "SELECT k.soul_name FROM npc_knowledge k JOIN npc n USING (soul_name) JOIN generated_name g USING (soul_id) "
            "WHERE g.full_name=? AND k.topic_key=?",
            (raw_soul, topic_hint),
        ).fetchone()
        if rk:
            return rk[0]
    r = conn.execute(
        "SELECT n.soul_name FROM npc n JOIN generated_name g USING (soul_id) "
        "LEFT JOIN npc_person p ON p.soul_name = n.soul_name "
        "WHERE g.full_name=? ORDER BY (p.soul_name IS NOT NULL) DESC, n.soul_name",
        (raw_soul,),
    ).fetchone()
    return r[0] if r else raw_soul


def normalize_after_quest(conn: sqlite3.Connection, val: str, default_qid: str) -> str:
    v = val.strip()
    if HEX12_RE.match(v) and conn.execute("SELECT 1 FROM npc_slate WHERE quest_id=?", (v,)).fetchone():
        return v
    # Try matching story_id or quest name, otherwise fall back to the audited quest_id
    r = conn.execute("SELECT quest_id FROM npc_quest_text WHERE lower(name)=lower(?)", (v.replace("_", " "),)).fetchone()
    if r:
        return r[0]
    return default_qid


def main() -> None:
    af_path = Path("/Users/petewarden/.gemini/antigravity/brain/d89dd74e-383b-4b09-ac74-3e51e86045ef/scratch/autofixes_dump.json")
    items = json.loads(af_path.read_text(encoding="utf-8"))

    conn = sqlite3.connect(DEFAULT_DB)
    q_applied = 0
    b_applied = 0
    touched_souls: set[str] = set()

    conn.execute("BEGIN")
    for it in items:
        mech = it.get("fix_mechanism") or ""
        if mech == "RECAST_NPC":
            continue
        qid = it["quest_id"]
        fld = it["field"].strip()
        pf = (it.get("proposed_fix") or "").strip()

        # Normalize Skald StringName UI prompt keys back to npc_quest_lines.<field>
        m_sn = re.match(r"^moonshine_names_q_([0-9a-f]{12})_(?:gv|holder|helper|counsel)_(.+)$", fld)
        if m_sn:
            qid = m_sn.group(1)
            fld = f"npc_quest_lines.{m_sn.group(2)}"

        if (qid, fld) in BESPOKE_QUEST_TEXT:
            pf = BESPOKE_QUEST_TEXT[(qid, fld)]
        elif not pf or pf.startswith(PREFIXES):
            continue

        # Bio / Persona fields
        if mech == "UPDATE_BIO" or fld.startswith(("npc_person[", "npc_opinion[", "npc_knowledge[", "npc_seed_answer[")):
            m_p = re.match(r"^npc_person\[([^\]]+)\]\.(\w+)$", fld)
            m_o = re.match(r"^npc_opinion\[([^\]-]+)->([^\]]+)\]\.text$", fld)
            m_k = re.match(r"^npc_knowledge\[([^\]]+)\]\.(\w+)$", fld)
            m_s = re.match(r"^npc_seed_answer\[([^:\]]+):([^\]]+)\]\.text$", fld)
            if m_p:
                sn = resolve_soul(conn, m_p.group(1))
                col = "bio" if m_p.group(2) == "long_bio" else m_p.group(2)
                if col in ("card", "self_account", "bio"):
                    set_person_field(conn, sn, col, pf)
                    touched_souls.add(sn)
                    b_applied += 1
            elif m_o:
                sn = resolve_soul(conn, m_o.group(1).strip())
                about = m_o.group(2).strip()
                set_person_field(conn, sn, "text", pf, sub=f"opinion:{about}")
                touched_souls.add(sn)
                b_applied += 1
            elif m_k:
                inner, kfld = m_k.group(1), m_k.group(2)
                if ":" in inner:
                    raw_sn, topic = inner.split(":", 1)
                    topic = topic.strip()
                    sn = resolve_soul(conn, raw_sn.strip(), topic_hint=topic)
                else:
                    topic = inner.strip()
                    r_k = conn.execute("SELECT soul_name FROM npc_knowledge WHERE topic_key=?", (topic,)).fetchone()
                    if not r_k:
                        continue
                    sn = r_k[0]
                if kfld == "after_quest":
                    pf = normalize_after_quest(conn, pf, qid)
                if kfld in ("text", "label", "trust", "after_quest", "after_how"):
                    set_person_field(conn, sn, kfld, pf, sub=f"knowledge:{topic}")
                    touched_souls.add(sn)
                    b_applied += 1
            elif m_s:
                sn = resolve_soul(conn, m_s.group(1).strip())
                tag = m_s.group(2).strip()
                if tag == "about_again":
                    set_person_field(conn, sn, "about_again", pf)
                    touched_souls.add(sn)
                    b_applied += 1
                elif tag.startswith("help_"):
                    idx = tag.split("_", 1)[1]
                    set_person_field(conn, sn, "text", pf, sub=f"help:{idx}")
                    touched_souls.add(sn)
                    b_applied += 1
            continue

        # Quest text / lines fields (ignore cross-quest `<other>:...` if any)
        if ":" in fld and not fld.startswith("npc_quest_lines.aside:"):
            maybe_qid, rest = fld.split(":", 1)
            if HEX12_RE.match(maybe_qid):
                qid, fld = maybe_qid, rest

        if fld.startswith("npc_quest_text."):
            col = fld.split(".", 1)[1]
            set_quest_field(conn, qid, col, pf)
            q_applied += 1
        elif fld.startswith("npc_quest_lines."):
            lkey = fld.split(".", 1)[1]
            set_quest_field(conn, qid, lkey, pf)
            q_applied += 1

    # Also ensure Christine (kkut_woman_223) and William (kkut_additive_man_120) runtime cards are unblocked
    touched_souls.update({"kkut_woman_223", "kkut_additive_man_120"})
    for sn in sorted(touched_souls):
        clear_resolved_person_issues(conn, sn)

    # Sweep any remaining `Pritoky` -> `Pschitoky` and `Zelinarkin dum` -> `the greengrocer's house` in quest prose
    for qid, col in conn.execute("SELECT quest_id, 'description' FROM npc_quest_text WHERE description LIKE '%Pritoky%' OR description LIKE '%Zelinarkin%'").fetchall():
        cur = conn.execute("SELECT description FROM npc_quest_text WHERE quest_id=?", (qid,)).fetchone()[0]
        set_quest_field(conn, qid, "description", cur.replace("Pritoky", "Pschitoky").replace("Zelinarkin dum", "the greengrocer's house"))
    for qid, fld, txt in conn.execute("SELECT quest_id, field, text FROM npc_quest_lines WHERE text LIKE '%Pritoky%' OR text LIKE '%Zelinarkin%'").fetchall():
        set_quest_field(conn, qid, fld, txt.replace("Pritoky", "Pschitoky").replace("Zelinarkin dum", "the greengrocer's house"))

    conn.commit()
    conn.close()
    print(f"Chunk A complete: applied {q_applied} QUEST_TEXT updates and {b_applied} UPDATE_BIO updates across {len(touched_souls)} souls.")


if __name__ == "__main__":
    main()
