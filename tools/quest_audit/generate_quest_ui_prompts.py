#!/usr/bin/env python3
"""Generate succinct, base-game-style KCD2 <UiPrompt> copy for all 86 Moonshine quests.

Reads emitted quest <FaderDialog>/<ForcedDialog> XMLs grouped by <Decision> menu so sibling
choices stay distinct, generates 12-34 char Warhorse-style prompts via Gemini (`thinking=low`),
and writes `ui:<rel_key>` rows into `npc_quest_lines` + `npc_refined` without touching any
spoken `<Response>` text or `.ogg` voice files.
"""

from __future__ import annotations

import argparse
import concurrent.futures
import json
import os
import re
import sqlite3
import sys
import time
import xml.etree.ElementTree as ET
import zipfile
from collections import defaultdict
from pathlib import Path
from typing import Any

HERE = Path(__file__).resolve().parent
REPO_ROOT = HERE.parents[1]
VOICE_CHARS_ROOT = REPO_ROOT.parent / "moonshine-voice-characters"
VENV_PYTHON = VOICE_CHARS_ROOT / ".venv" / "bin" / "python"

if Path(sys.executable).resolve() != VENV_PYTHON.resolve() and VENV_PYTHON.is_file():
    os.execv(str(VENV_PYTHON), [str(VENV_PYTHON), *sys.argv])

sys.path.insert(0, str(REPO_ROOT))
sys.path.insert(0, str(REPO_ROOT / "tools" / "quest_test"))
from tools.quest_audit.apply_helpers import DEFAULT_DB, clean_prose, set_quest_field  # noqa: E402
from tools.quest_audit.llm_judge import create_vertex_client  # noqa: E402

MOD_ID = "moonshine_names"
QUEST_KEY_RE = re.compile(rf"^{MOD_ID}_q_([0-9a-f]{{12}})_(.+)$")

RESPONSE_SCHEMA: dict[str, Any] = {
    "type": "OBJECT",
    "properties": {
        "prompts": {
            "type": "ARRAY",
            "items": {
                "type": "OBJECT",
                "properties": {
                    "rel_key": {"type": "STRING"},
                    "ui_prompt": {"type": "STRING"},
                },
                "required": ["rel_key", "ui_prompt"],
            },
        }
    },
    "required": ["prompts"],
}

SYSTEM_PROMPT = """You write succinct player dialogue menu choices (`<UiPrompt>`) for Kingdom Come: Deliverance II (1403 Bohemia), matching Warhorse Studios' exact base-game convention.

In shipped KCD2, `<UiPrompt>` averages **24 characters (2 to 6 words)** while Henry's spoken `<Response>` carries the full 1-3 sentence line:
- Spoken: "Why would I tell him? You didn't do anything wrong here." -> UiPrompt: "I won't say a word." (19 chars)
- Spoken: "Call yourself a man? Can't you just own up to it?!" -> UiPrompt: "Own up like a man!" (18 chars)
- Spoken: "But why would Zdenyek lie about Blazhena stealing?" -> UiPrompt: "Why would he make it up?" (24 chars)
- Spoken: "I'm back, and I've got the mysterious monastery incense." -> UiPrompt: "I've got the incense." (21 chars)
- Spoken: "Paul's threats are all he has left. The priest knows the truth now..." -> UiPrompt: "Stand up to Paul's threats." (27 chars)

STRICT RULES:
1. Length: **12 to 34 characters** (hard max 38 chars). Never echo a long multi-clause spoken line.
2. Voice: Write in Henry's natural 1st-person KCD2 voice (direct statement, question, or exclamation), or a crisp Warhorse action phrase on dictation/scribe choices ("Write it word for word.", "Soften the harsh words.").
3. Sibling Distinctness: Choices listed together in the same `<Decision>` menu MUST clearly distinguish what each option does (e.g., different `more` questions ask about their specific topic; `persuade` vs `threaten` vs `pay` vs `broker` vs `lie` vs `quiet` must each clearly signal their distinct stance/action; 3 theological debate choices `sound` vs `plausible` vs `common` must summarize each specific argument).
4. Lies & Tags: If the current prompt begins with `(Lie)`, KEEP `(Lie) ` at the start (e.g. `(Lie) Say he wants silver.`). Do NOT add skill-check tags like `[Speech]` (the KCD2 HUD icon already shows skill checks).
5. Punctuation & Period Style: End with `.`, `?`, or `!`. NEVER use em-dashes, en-dashes, `--`, or spaced hyphens (` - `); use commas or periods instead. No modern slang (`okay`, `deal with it`, `minutes`, `watch` for town guards—use `bailiff` or `guards`).
6. Already-short stock lines (`I'll help you.`, `I'll think about it.`, `I'll be on my way.`, `I need to think about this.`): keep them as-is or trim lightly (`Remind me what you needed.` -> `Remind me what you needed.` or `Remind me.`, `I can't help you with this after all.` -> `I can't help after all.`).
"""


def collect_quest_menus(mod_dir: Path) -> dict[str, dict[str, Any]]:
    """Return `quest_id -> {'menus': [...], 'items': {rel_key: current_text}}` from emitted XMLs."""
    pak = mod_dir / "Data" / f"{MOD_ID}.pak"
    quests: dict[str, dict[str, Any]] = defaultdict(lambda: {"menus": [], "items": {}})
    with zipfile.ZipFile(pak, "r") as zf:
        q_files = sorted(
            n for n in zf.namelist()
            if n.startswith(f"Quests/{MOD_ID}/") and "/q_" in n and n.endswith(".xml")
        )
        for path in q_files:
            raw = zf.read(path)
            if b"<UiPrompt" not in raw:
                continue
            root = ET.fromstring(raw.decode("utf-8-sig"))
            fname = path.rsplit("/", 1)[-1]
            # Index __b voiced bodies by sequence prefix so we can show Henry's full spoken line & NPC reply
            body_by_name: dict[str, list[tuple[str, str]]] = {}
            for seq in root.iter("Sequence"):
                snm = seq.attrib.get("Name", "")
                if snm.endswith("__b"):
                    turns = []
                    el = seq.find("Elements")
                    if el is not None:
                        for r in el.findall("Response"):
                            t = r.find("Text")
                            if t is not None and t.attrib.get("Text"):
                                turns.append((r.attrib.get("Role", ""), t.attrib.get("Text", "")))
                    body_by_name[snm[:-3]] = turns

            for dec in root.iter("Decision"):
                dname = dec.attrib.get("Name", "")
                if dname.endswith("__v") or dname == "__voiced_dec" or dec.attrib.get("Autoselect") == "true":
                    continue
                seqs_el = dec.find("Sequences")
                if seqs_el is None:
                    continue
                menu_rows = []
                for seq in seqs_el.findall("Sequence"):
                    if seq.attrib.get("EntryCondition") == "FALSE":
                        continue
                    p = seq.find("UiPrompt")
                    if p is None:
                        continue
                    sn = p.attrib.get("StringName", "")
                    tx = p.attrib.get("Text", "")
                    m = QUEST_KEY_RE.match(sn)
                    if not m:
                        continue
                    owner_qid, rel_key = m.group(1), m.group(2)
                    if rel_key.endswith("_hold") or tx == "...":
                        continue
                    seq_name = seq.attrib.get("Name", "")
                    turns = body_by_name.get(seq_name, [])
                    skill = seq.attrib.get("SkillCheckType", "")
                    quests[owner_qid]["items"][rel_key] = tx
                    menu_rows.append(
                        {
                            "rel_key": rel_key,
                            "seq_name": seq_name,
                            "skill": skill,
                            "current_prompt": tx,
                            "turns": turns[:2],
                        }
                    )
                if menu_rows:
                    # Attribute menu display to the primary owner_qid of its rows
                    first_m = QUEST_KEY_RE.match(
                        seqs_el.find("Sequence/UiPrompt").attrib.get("StringName", "")  # type: ignore[union-attr]
                    )
                    if first_m:
                        quests[first_m.group(1)]["menus"].append(
                            {"file": fname, "decision": dname, "rows": menu_rows}
                        )
    return quests


def sanitize_prompt(raw_prompt: str, orig_prompt: str) -> str:
    s = clean_prose(raw_prompt, allow_newlines=False)
    s = s.strip("\"' ")
    if orig_prompt.startswith("(Lie)") and not s.startswith("(Lie)"):
        s = "(Lie) " + s
    if s and s[-1] not in ".?!)\"":
        s += "."
    return s


def generate_for_quest(
    client: Any,
    qid: str,
    qtitle: str,
    qdata: dict[str, Any],
    model: str,
) -> tuple[str, dict[str, str]]:
    from google.genai import types

    lines = [f"# Quest `{qid}` — *{qtitle}*\n", "Menus and spoken context:"]
    seen_keys: set[str] = set()
    for m in qdata["menus"]:
        lines.append(f"\n## `{m['file']}` :: Decision `{m['decision']}`")
        for r in m["rows"]:
            seen_keys.add(r["rel_key"])
            sk = f" [SkillCheck={r['skill']}]" if r["skill"] else ""
            t_str = " | ".join(f"{who}: {txt[:140]}" for who, txt in r["turns"])
            lines.append(
                f"- `rel_key`: `{r['rel_key']}`{sk}\n"
                f"  Current UiPrompt ({len(r['current_prompt'])}c): {r['current_prompt']!r}\n"
                f"  Spoken exchange: {t_str}"
            )
    for rk, cur in sorted(qdata["items"].items()):
        if rk not in seen_keys:
            lines.append(f"\n- `rel_key`: `{rk}` | Current ({len(cur)}c): {cur!r}")

    lines.append(
        f"\nReturn succinct Warhorse KCD2 `ui_prompt` strings (12-34 chars, no dashes) for all {len(qdata['items'])} unique `rel_key` items."
    )
    prompt_txt = "\n".join(lines)
    cfg = types.GenerateContentConfig(
        system_instruction=SYSTEM_PROMPT,
        response_mime_type="application/json",
        response_schema=RESPONSE_SCHEMA,
        thinking_config=types.ThinkingConfig(thinking_level="low"),
    )
    for attempt in range(4):
        try:
            resp = client.models.generate_content(model=model, contents=prompt_txt, config=cfg)
            obj = json.loads((resp.text or "{}").strip())
            out: dict[str, str] = {}
            for item in obj.get("prompts", []):
                rk = (item.get("rel_key") or "").strip()
                up = (item.get("ui_prompt") or "").strip()
                if rk in qdata["items"] and up:
                    out[rk] = sanitize_prompt(up, qdata["items"][rk])
            # Fill any missed key conservatively
            for rk, cur in qdata["items"].items():
                if rk not in out:
                    out[rk] = sanitize_prompt(cur, cur)
            return qid, out
        except Exception:
            if attempt == 3:
                raise
            time.sleep(4 * (attempt + 1))
    return qid, {}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--mod-dir", type=Path, default=Path("/tmp/moonshine_names_out"))
    ap.add_argument("--db", type=Path, default=DEFAULT_DB)
    ap.add_argument("--model", default="gemini-3.1-pro-preview")
    ap.add_argument("--workers", type=int, default=20)
    args = ap.parse_args()

    t0 = time.time()
    qmenus = collect_quest_menus(args.mod_dir)
    conn = sqlite3.connect(str(args.db))
    conn.row_factory = sqlite3.Row
    titles = dict(conn.execute("SELECT quest_id, name FROM npc_quest_text").fetchall())

    total_keys = sum(len(v["items"]) for v in qmenus.values())
    print(f"Collected {total_keys} unique quest <UiPrompt> keys across {len(qmenus)} quests.", flush=True)

    client = create_vertex_client()
    results: dict[str, dict[str, str]] = {}
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as pool:
        futs = [
            pool.submit(generate_for_quest, client, qid, titles.get(qid, qid), qmenus[qid], args.model)
            for qid in sorted(qmenus)
        ]
        done = 0
        for fut in concurrent.futures.as_completed(futs):
            done += 1
            qid, pmap = fut.result()
            results[qid] = pmap
            if done <= 5 or done % 15 == 0 or done == len(qmenus):
                avg_c = sum(len(x) for x in pmap.values()) / max(1, len(pmap))
                print(f"  [{done:2d}/{len(qmenus)}] {titles.get(qid, qid):28s} ({qid}) -> {len(pmap):2d} prompts (mean {avg_c:.1f}c)", flush=True)

    conn.execute("BEGIN")
    written = 0
    all_lens = []
    for qid, pmap in sorted(results.items()):
        for rk, ptxt in sorted(pmap.items()):
            set_quest_field(conn, qid, f"ui:{rk}", ptxt, "succinct base-game-style UiPrompt")
            written += 1
            all_lens.append(len(ptxt))
    conn.commit()
    conn.close()

    print(
        f"Saved {written} `ui:*` quest prompt rows in {time.time() - t0:.1f}s "
        f"(mean={sum(all_lens)/max(1,len(all_lens)):.1f}c, max={max(all_lens or [0])}c)."
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
