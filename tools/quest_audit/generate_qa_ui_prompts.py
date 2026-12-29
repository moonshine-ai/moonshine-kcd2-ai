#!/usr/bin/env python3
"""Populate `npc_ui_prompt` with succinct KCD2 `<UiPrompt>` copy for all pre-generated QA choices.

Covers:
  - Static shared `_qa_`, minstrel, and guard-find prompts
  - `npc_qa_tip` (`tip_q` and `tip_dp`)
  - `npc_qa_favor` (`f_diag_p`, `t_msg`, and `>28c` `f_acc_p` / `f_dec_p` / `f_cmp_p`)
  - `npc_qa_letter` (`wl1..3_{lit,imp,dec_p}` — keeping literal vs formal vs specific mischievous prank distinct)
  - `npc_qa_pair` (`q1..4` `>28c` questions, keeping an NPC's sibling questions distinct)
"""

from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import json
import os
import re
import sqlite3
import sys
import time
from pathlib import Path
from typing import Any

HERE = Path(__file__).resolve().parent
REPO_ROOT = HERE.parents[1]
VOICE_CHARS_ROOT = REPO_ROOT.parent / "moonshine-voice-characters"
VENV_PYTHON = VOICE_CHARS_ROOT / ".venv" / "bin" / "python"

if Path(sys.executable).resolve() != VENV_PYTHON.resolve() and VENV_PYTHON.is_file():
    os.execv(str(VENV_PYTHON), [str(VENV_PYTHON), *sys.argv])

sys.path.insert(0, str(REPO_ROOT))
from tools.quest_audit.apply_helpers import DEFAULT_DB, clean_prose  # noqa: E402
from tools.quest_audit.llm_judge import create_vertex_client  # noqa: E402

MOD_ID = "moonshine_names"

STATIC_UI_PROMPTS: dict[str, str] = {
    f"{MOD_ID}_qa_ask_q": "Can I ask you something?",
    f"{MOD_ID}_qa_back": "About something else...",
    f"{MOD_ID}_qa_alms_p": "Spare you something.",
    f"{MOD_ID}_qa_tip_nodir": "I'll keep an eye out.",
    f"{MOD_ID}_qa_t_deliv_p": "I have a parcel for you.",
    f"{MOD_ID}_qa_t_msg_p": "I've word for you.",
    f"{MOD_ID}_qa_t_tab_p": "Settle a tavern tab.",
    f"{MOD_ID}_qa_t_col_p": "I'm here to collect.",
    f"{MOD_ID}_qa_t_chk_p": "Check how you're faring.",
    f"{MOD_ID}_minstrel_pay": "Play a tune. (2 groschen)",
    f"{MOD_ID}_minstrel_broke": "Play a tune? (2 groschen)",
    f"{MOD_ID}_guard_find_prompt": "Help me find someone?",
}

TIP_SHORT_POOL = (
    "Any tips for me?",
    "Any useful word?",
    "Any advice for me?",
    "Hear anything useful?",
    "Know anything useful?",
)

BATCH_SCHEMA: dict[str, Any] = {
    "type": "OBJECT",
    "properties": {
        "items": {
            "type": "ARRAY",
            "items": {
                "type": "OBJECT",
                "properties": {
                    "id": {"type": "INTEGER"},
                    "ui": {"type": "STRING"},
                },
                "required": ["id", "ui"],
            },
        }
    },
    "required": ["items"],
}

QA_SYS_PROMPT = """Distill Kingdom Come: Deliverance II spoken Henry dialogue lines into succinct `<UiPrompt>` menu choices matching Warhorse Studios' base-game convention (12 to 30 chars, hard max 35 chars, 2 to 6 words).

RULES:
1. Keep Henry's natural 1st-person KCD2 voice ("What's the matter?", "Any herbs nearby?", "Who wronged you?", "I'll pray for your mother.", "Leave me out of it.", "Here's your smoked cheese.").
2. Medical diagnoses (`[DIAG]`): summarize the remedy/diagnosis in 18-30 chars (e.g. "Suggest comfrey poultice.", "Try eyebright for the cough.", "Warm tile and stretching.").
3. Scribe letter stages (`[WL_LIT]`, `[WL_IMP]`, `[WL_DEC]`):
   - `[WL_LIT]`: crisp plain summary ("Write it word for word." or 18-28c plain gist).
   - `[WL_IMP]`: crisp elevated summary ("Put it more formally." or 18-28c formal gist).
   - `[WL_DEC]`: MUST start with `(Mischievous) ` and keep the specific joke in <= 35 chars (e.g. `(Mischievous) Gift her the jug.`, `(Mischievous) Call her a saint.`).
4. Sibling questions (`[Q1]`..`[Q4]` on the same NPC) must stay clearly distinct from one another.
5. Punctuation: end with `.`, `?`, or `!`. NEVER use em/en dashes or `--`.
"""


def qa_key(soul: str, field: str) -> str:
    return f"{MOD_ID}_qa_{soul}_{field}"


def sanitize_ui(txt: str, orig: str) -> str:
    s = clean_prose(txt, allow_newlines=False).strip("\"' ")
    if orig.startswith("(Mischievous)") and not s.startswith("(Mischievous)"):
        s = "(Mischievous) " + s
    if s and s[-1] not in ".?!)\"":
        s += "?" if orig.rstrip().endswith("?") else "."
    return s


def distill_batch(client: Any, batch: list[tuple[str, str, str]], model: str) -> dict[str, str]:
    from google.genai import types

    lines = ["Distill each item into a 12-30 char KCD2 `ui` menu prompt:"]
    for idx, (_skey, tag, orig) in enumerate(batch):
        lines.append(f"{idx}: [{tag}] {orig}")
    cfg = types.GenerateContentConfig(
        system_instruction=QA_SYS_PROMPT,
        response_mime_type="application/json",
        response_schema=BATCH_SCHEMA,
        thinking_config=types.ThinkingConfig(thinking_level="low"),
    )
    for attempt in range(4):
        try:
            resp = client.models.generate_content(model=model, contents="\n".join(lines), config=cfg)
            obj = json.loads((resp.text or "{}").strip())
            out: dict[str, str] = {}
            for row in obj.get("items", []):
                i = int(row.get("id", -1))
                ui = (row.get("ui") or "").strip()
                if 0 <= i < len(batch) and ui:
                    skey, _tag, orig = batch[i]
                    out[skey] = sanitize_ui(ui, orig)
            return out
        except Exception:
            if attempt == 3:
                raise
            time.sleep(4 * (attempt + 1))
    return {}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--db", type=Path, default=DEFAULT_DB)
    ap.add_argument("--model", default="gemini-3.1-pro-preview")
    ap.add_argument("--workers", type=int, default=24)
    ap.add_argument("--batch-size", type=int, default=65)
    args = ap.parse_args()

    t0 = time.time()
    conn = sqlite3.connect(str(args.db))
    conn.row_factory = sqlite3.Row
    conn.execute(
        """
        CREATE TABLE IF NOT EXISTS npc_ui_prompt (
            string_key TEXT PRIMARY KEY,
            prompt_text TEXT NOT NULL
        )
        """
    )
    existing = dict(conn.execute("SELECT string_key, prompt_text FROM npc_ui_prompt").fetchall())

    det_map: dict[str, str] = dict(STATIC_UI_PROMPTS)

    # 1. Deterministic crisp prompts for `tip_q` & `tip_dp`
    for r in conn.execute("SELECT soul_name, question, ref_name, dir_prompt FROM npc_qa_tip"):
        soul = r["soul_name"]
        if r["question"]:
            h = int(hashlib.md5(soul.encode("utf-8")).hexdigest()[:8], 16)
            det_map[qa_key(soul, "tip_q")] = TIP_SHORT_POOL[h % len(TIP_SHORT_POOL)]
        if r["dir_prompt"]:
            rname = (r["ref_name"] or "").strip()
            short_dir = f"Where can I find {rname}?" if rname else "Where can I find them?"
            if len(short_dir) > 32 and " " in rname:
                short_dir = f"Where can I find {rname.split()[0]}?"
            det_map[qa_key(soul, "tip_dp")] = short_dir

    # 2. Collect LLM-distilled items (>28 chars, plus all diagnoses, letters, and messages)
    todo: list[tuple[str, str, str]] = []

    for r in conn.execute(
        "SELECT soul_name, accept_prompt, decline_prompt, complete_prompt, task_diag_prompt, task_message FROM npc_qa_favor WHERE flat_refusal=0"
    ):
        soul = r["soul_name"]
        for col, fld, tag in (
            ("accept_prompt", "f_acc_p", "ACCEPT"),
            ("decline_prompt", "f_dec_p", "DECLINE"),
            ("complete_prompt", "f_cmp_p", "DONE"),
        ):
            val = (r[col] or "").strip()
            sk = qa_key(soul, fld)
            if len(val) > 28 and sk not in existing:
                todo.append((sk, tag, val))
        if (r["task_diag_prompt"] or "").strip():
            sk = qa_key(soul, "f_diag_p")
            if sk not in existing:
                todo.append((sk, "DIAG", r["task_diag_prompt"].strip()))
        if (r["task_message"] or "").strip():
            sk = qa_key(soul, "t_msg")
            if sk not in existing:
                todo.append((sk, "MSG", r["task_message"].strip()))

    for r in conn.execute("SELECT soul_name, stage, lit_prompt, imp_prompt, dec_prompt FROM npc_qa_letter ORDER BY soul_name, stage"):
        soul, stg = r["soul_name"], r["stage"]
        for col, suf, tag in (
            ("lit_prompt", f"wl{stg}_lit", "WL_LIT"),
            ("imp_prompt", f"wl{stg}_imp", "WL_IMP"),
            ("dec_prompt", f"wl{stg}_dec_p", "WL_DEC"),
        ):
            val = (r[col] or "").strip()
            sk = qa_key(soul, suf)
            if val and sk not in existing:
                todo.append((sk, tag, val))

    for r in conn.execute("SELECT soul_name, slot, question FROM npc_qa_pair ORDER BY soul_name, slot"):
        val = (r["question"] or "").strip()
        sk = qa_key(r["soul_name"], f"q{r['slot']}")
        if len(val) > 28 and sk not in existing:
            todo.append((sk, f"Q{r['slot']}", val))

    # Save deterministic entries immediately
    conn.execute("BEGIN")
    for k, v in det_map.items():
        conn.execute("INSERT OR REPLACE INTO npc_ui_prompt VALUES (?, ?)", (k, v))
    conn.commit()

    batches = [todo[i : i + args.batch_size] for i in range(0, len(todo), args.batch_size)]
    print(
        f"Saved {len(det_map)} deterministic QA prompts; distilling {len(todo)} long QA prompts in {len(batches)} batches (workers={args.workers})...",
        flush=True,
    )
    if not batches:
        conn.close()
        return 0

    client = create_vertex_client()
    done_b = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as pool:
        futs = [pool.submit(distill_batch, client, b, args.model) for b in batches]
        for fut in concurrent.futures.as_completed(futs):
            done_b += 1
            res = fut.result()
            conn.execute("BEGIN")
            for k, v in res.items():
                conn.execute("INSERT OR REPLACE INTO npc_ui_prompt VALUES (?, ?)", (k, v))
            conn.commit()
            if done_b <= 3 or done_b % 15 == 0 or done_b == len(batches):
                print(f"  [{done_b:3d}/{len(batches)}] committed (+{len(res)} prompts, {time.time() - t0:.1f}s)", flush=True)

    total_rows = conn.execute("SELECT COUNT(*) FROM npc_ui_prompt").fetchone()[0]
    avg_len = conn.execute("SELECT AVG(LENGTH(prompt_text)) FROM npc_ui_prompt").fetchone()[0]
    conn.close()
    print(f"Done in {time.time() - t0:.1f}s: {total_rows} total rows in `npc_ui_prompt` (mean {avg_len:.1f} chars).")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
