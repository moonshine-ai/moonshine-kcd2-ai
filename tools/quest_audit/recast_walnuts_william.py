#!/usr/bin/env python3
"""Recast William in Hard Nut to Crack (57541a40d029, walnuts-on-the-road) from
`kkut_closedCastle_vlasskyDvur_10` (`brain_name="npc_closedCastle"`, which blocks Skald
`Talk` / `RequestDialog` in KCD2) onto `kkut_man_309` (`brain_name="npc_basic"`, open-world
Kuttenberg garrison archer carrying the exact same Elm longbow + Burgher's hunting sword,
whose NPC hub resolves cleanly in `build_scheduler.py` 96 m from the Italian Court post),
performing a clean 1-for-1 persona/name swap so quest ID `57541a40d029`, all refined lines,
and both circles (`story:walnuts-on-the-road` and `institution:kuttenberg:28f236eb`) stay intact.
"""

from __future__ import annotations

import json
import sqlite3
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
VOICE_CHARS = REPO_ROOT.parent / "moonshine-voice-characters"
DEFAULT_DB = VOICE_CHARS / "data" / "kcd2" / "npcs.sqlite"

OLD_SOUL = "kkut_closedCastle_vlasskyDvur_10"
NEW_SOUL = "kkut_man_309"
TEMP_SOUL = "__swap_walnuts_william_tmp__"
QUEST_ID = "57541a40d029"


def swap_col(conn: sqlite3.Connection, table: str, col: str, a: str, b: str, tmp: str) -> None:
    conn.execute(f'UPDATE "{table}" SET "{col}" = ? WHERE "{col}" = ?', (tmp, a))
    conn.execute(f'UPDATE "{table}" SET "{col}" = ? WHERE "{col}" = ?', (a, b))
    conn.execute(f'UPDATE "{table}" SET "{col}" = ? WHERE "{col}" = ?', (b, tmp))


def swap_str(s: str, a: str, b: str) -> str:
    if a not in s and b not in s:
        return s
    return s.replace(a, TEMP_SOUL).replace(b, a).replace(TEMP_SOUL, b)


def main() -> int:
    conn = sqlite3.connect(DEFAULT_DB)
    conn.row_factory = sqlite3.Row

    cur_target = conn.execute("SELECT target_soul FROM npc_quest WHERE quest_id=?", (QUEST_ID,)).fetchone()
    if not cur_target:
        raise SystemExit(f"Quest {QUEST_ID} not found in {DEFAULT_DB}")
    if cur_target["target_soul"] == NEW_SOUL:
        print(f"{QUEST_ID} already targets {NEW_SOUL}; nothing to do.")
        conn.close()
        return 0
    if cur_target["target_soul"] != OLD_SOUL:
        raise SystemExit(f"Unexpected target_soul={cur_target['target_soul']!r} on {QUEST_ID}")

    old_id = conn.execute("SELECT soul_id FROM npc WHERE soul_name=?", (OLD_SOUL,)).fetchone()["soul_id"]
    new_id = conn.execute("SELECT soul_id FROM npc WHERE soul_name=?", (NEW_SOUL,)).fetchone()["soul_id"]

    conn.execute("BEGIN")
    try:
        # 1. Swap generated_name on soul_id (William <-> Simon)
        swap_col(conn, "generated_name", "soul_id", old_id, new_id, "__swap_soul_id_tmp__")

        # 2. Swap authored persona / QA / KB tables on soul_name
        for tbl in (
            "npc_person",
            "npc_card",
            "npc_bio",
            "npc_knowledge",
            "npc_opinion",
            "npc_remark",
            "npc_seed_answer",
            "npc_default_greeting",
            "npc_circle_member",
            "npc_qa_favor",
            "npc_qa_letter",
            "npc_qa_pair",
            "npc_qa_tip",
            "npc_life_sheet",
        ):
            swap_col(conn, tbl, "soul_name", OLD_SOUL, NEW_SOUL, TEMP_SOUL)

        swap_col(conn, "npc_kb_item", "owner", OLD_SOUL, NEW_SOUL, TEMP_SOUL)
        swap_col(conn, "npc_kb_question", "owner", OLD_SOUL, NEW_SOUL, TEMP_SOUL)
        # npc_kb_owner has both soul_name and owner
        conn.execute(
            "UPDATE npc_kb_owner SET soul_name = CASE WHEN soul_name = ? THEN ? WHEN soul_name = ? THEN ? ELSE soul_name END, "
            "owner = CASE WHEN owner = ? THEN ? WHEN owner = ? THEN ? ELSE owner END "
            "WHERE soul_name IN (?, ?) OR owner IN (?, ?)",
            (OLD_SOUL, TEMP_SOUL, NEW_SOUL, OLD_SOUL, OLD_SOUL, TEMP_SOUL, NEW_SOUL, OLD_SOUL, OLD_SOUL, NEW_SOUL, OLD_SOUL, NEW_SOUL),
        )
        conn.execute("UPDATE npc_kb_owner SET soul_name = ? WHERE soul_name = ?", (NEW_SOUL, TEMP_SOUL))
        conn.execute("UPDATE npc_kb_owner SET owner = ? WHERE owner = ?", (NEW_SOUL, TEMP_SOUL))

        # Swap soul_name mentions inside npc_life_sheet.sheet JSON/text
        for r in conn.execute("SELECT soul_name, sheet FROM npc_life_sheet WHERE soul_name IN (?, ?)", (OLD_SOUL, NEW_SOUL)).fetchall():
            conn.execute("UPDATE npc_life_sheet SET sheet=? WHERE soul_name=?", (swap_str(r["sheet"], OLD_SOUL, NEW_SOUL), r["soul_name"]))

        # 3. Swap npc_ui_prompt keys for pre-generated QA choices (moonshine_names_qa_<soul>_*)
        old_pref = f"moonshine_names_qa_{OLD_SOUL}_"
        new_pref = f"moonshine_names_qa_{NEW_SOUL}_"
        tmp_pref = f"moonshine_names_qa_{TEMP_SOUL}_"
        for src_p, dst_p in ((old_pref, tmp_pref), (new_pref, old_pref), (tmp_pref, new_pref)):
            rows = conn.execute("SELECT string_key FROM npc_ui_prompt WHERE string_key LIKE ?", (src_p + "%",)).fetchall()
            for (sk,) in rows:
                conn.execute("UPDATE npc_ui_prompt SET string_key=? WHERE string_key=?", (dst_p + sk[len(src_p):], sk))

        # 4. Update circle docs & npc_circle_deal JSON
        for cid in ("story:walnuts-on-the-road", "institution:kuttenberg:28f236eb"):
            r = conn.execute("SELECT doc FROM npc_circle WHERE circle_id=?", (cid,)).fetchone()
            if r and r["doc"]:
                conn.execute("UPDATE npc_circle SET doc=? WHERE circle_id=?", (swap_str(r["doc"], OLD_SOUL, NEW_SOUL), cid))
            dl = conn.execute("SELECT brief, story FROM npc_circle_deal WHERE circle_id=?", (cid,)).fetchone()
            if dl:
                b_new = swap_str(dl["brief"] or "", OLD_SOUL, NEW_SOUL) if dl["brief"] else dl["brief"]
                s_new = swap_str(dl["story"] or "", OLD_SOUL, NEW_SOUL) if dl["story"] else dl["story"]
                conn.execute("UPDATE npc_circle_deal SET brief=?, story=? WHERE circle_id=?", (b_new, s_new, cid))

        # 5. Point quest 57541a40d029 at NEW_SOUL in npc_quest, npc_slate, npc_quest_draft
        new_occ = conn.execute("SELECT occupation FROM npc WHERE soul_name=?", (NEW_SOUL,)).fetchone()["occupation"]
        conn.execute("UPDATE npc_quest SET target_soul=?, target_trade=? WHERE quest_id=?", (NEW_SOUL, new_occ, QUEST_ID))
        conn.execute("UPDATE npc_slate SET target_soul=? WHERE quest_id=?", (NEW_SOUL, QUEST_ID))
        qd = conn.execute("SELECT mechanics FROM npc_quest_draft WHERE quest_id=?", (QUEST_ID,)).fetchone()
        if qd and qd["mechanics"]:
            conn.execute("UPDATE npc_quest_draft SET mechanics=? WHERE quest_id=?", (swap_str(qd["mechanics"], OLD_SOUL, NEW_SOUL), QUEST_ID))

        # 6. Update npc_refined keys & basis JSON so zero rows go fuzzy
        for r in conn.execute("SELECT tbl, key, sub, field, basis FROM npc_refined WHERE key LIKE ? OR basis LIKE ?", (f"%{OLD_SOUL}%", f"%{OLD_SOUL}%")).fetchall():
            new_key = swap_str(r["key"], OLD_SOUL, NEW_SOUL)
            new_basis = swap_str(r["basis"] or "{}", OLD_SOUL, NEW_SOUL)
            conn.execute(
                "UPDATE npc_refined SET key=?, basis=? WHERE tbl=? AND key=? AND sub=? AND field=?",
                (new_key, new_basis, r["tbl"], r["key"], r["sub"], r["field"]),
            )

        conn.commit()
    except BaseException:
        conn.execute("ROLLBACK")
        raise
    finally:
        conn.close()

    print(f"Successfully swapped William ({OLD_SOUL} -> {NEW_SOUL}) for quest {QUEST_ID}.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
