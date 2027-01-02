#!/usr/bin/env python3
"""Production scene-batched translator for KCD2 pregenerated dialogue (Moonshine AI).

Implements the empirically validated C2 (connected scene/NPC batch + speaker metadata +
dynamic KCD2 official glossary) pipeline with:
  - Strict metadata filtering (never touches coordinates, UUIDs, locks, or routine tags)
  - Dynamic per-batch KCD2 official glossary injection (from tools/extract_kcd2_glossary.py)
  - Resumable JSONL checkpointing keyed by (batch_id, source_sha256)
  - Built-in Layer 1 deterministic QA gate (eval_i18n.py) with automatic repair/escalation
  - Tiered model support: Gemini (gemini-3.5-flash, gemini-3.1-pro-preview) &
    Anthropic (claude-haiku-5-5, claude-sonnet-5-6) using stdlib urllib only.

Usage:
    # Dry-run: inspect batch count, word count, and estimated API cost
    python3 tools/translate_dialog.py --lang de --scope quests --dry-run

    # Translate 2 quests into German using Claude Sonnet 5.6 with automatic Layer 1 repair
    python3 tools/translate_dialog.py --lang de --scope quests --limit 2 \\
        --provider anthropic --model claude-sonnet-5-6 \\
        --glossary build/glossaries/de.json \\
        --out build/translations/de_quests.jsonl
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
import urllib.error
import urllib.request
from pathlib import Path
from typing import Any

TOOLS_DIR = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS_DIR))
import eval_i18n as qa

# Non-prose engine metadata fields in npc_quest_lines that must NEVER be translated.
NON_TEXT_FIELD_PREFIXES = (
    "chest_lock", "chest_pos", "dress_target", "duel_quest", "routine_",
    "spawn_", "pos_", "guid", "wuid", "marker_", "stage_", "flag_", "item_class",
    "alt_soul", "reward_class", "brawl_with", "open_on", "cue_sound", "path",
    "gift_classes", "onward_soul", "loot_classes",
)
NON_TEXT_FIELD_SUFFIXES = (
    "_soul", "_souls", "_wuid", "_guid", "_pos", "_class", "_classes",
    "_sound", "_prefab", "_tag",
)
UUID_RE = re.compile(r"^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{12}$")
COORD_OR_NUM_RE = re.compile(r"^-?[0-9]+(\.[0-9]+)?(,-?[0-9]+(\.[0-9]+)?)*$")
SNAKE_ID_RE = re.compile(r"^[a-z][a-z0-9]*(?:_[a-z0-9]+)+$")

LANG_DIRECTIVES: dict[str, str] = {
    "de": (
        "Translate into natural, idiomatic 1403 medieval Bohemian German. "
        "Use 'Ihr/Euch' or 'Du/Dich' according to social station and rapport; NEVER use modern polite 'Sie/Ihnen'. "
        "Use official KCD2 German names (Kuttenberg, Troskowitz, Burg Trosky, Groschen, Heinrich). "
        "Write no em-dashes or en-dashes (use commas or full stops)."
    ),
    "cs": (
        "Translate into natural, idiomatic 1403 medieval Bohemian Czech. "
        "Use accurate grammatical gender for both speaker and listener (feminine -la past tense for female speakers, "
        "masculine agreement when addressing Henry/Jindřich), natural vykání/tykání, and official Czech KCD2 names "
        "(Kutná Hora, Troskovice, Hrad Trosky, groš/groše/grošů, Jindřich). "
        "Write no em-dashes or en-dashes (use commas or full stops)."
    ),
    "fr": (
        "Translate into natural, idiomatic 1403 medieval French. Use appropriate 'vous'/'tu' register "
        "and official KCD2 French names. Write no em-dashes."
    ),
    "es": (
        "Translate into natural, idiomatic 1403 Spanish (Spain). Use period-appropriate register "
        "and official KCD2 Spanish names. Write no em-dashes."
    ),
    "ja": (
        "Translate into natural, period-appropriate Japanese suited to 1403 Bohemia, matching each speaker's "
        "social station and gender. Use official KCD2 Japanese names."
    ),
    "it": (
        "Translate into natural, idiomatic 1403 medieval Italian. Use period-appropriate 'voi'/'tu' register "
        "(never modern bureaucratic 'Lei') and official KCD2 Italian names. Write no em-dashes."
    ),
    "pl": (
        "Translate into natural, idiomatic 1403 medieval Polish. Use accurate grammatical gender for speaker "
        "and listener (masculine for Henry/Henryk), natural register, and official KCD2 Polish names "
        "(Kuttenberg, Troskowice, grosze). Write no em-dashes."
    ),
    "pt-BR": (
        "Translate into natural, idiomatic Brazilian Portuguese suited to 1403 Bohemia. Use period-appropriate "
        "register and official KCD2 Portuguese names. Write no em-dashes."
    ),
    "ko": (
        "Translate into natural, period-appropriate Korean suited to 1403 Bohemia, matching each speaker's "
        "social station, age, and speech level. Use official KCD2 Korean names."
    ),
    "zh-Hans": (
        "Translate into natural, idiomatic Simplified Chinese suited to 1403 medieval Bohemia. "
        "Use official KCD2 Simplified Chinese names (库滕贝格, 特罗斯科维茨, 亨利, 格罗申)."
    ),
    "zh-Hant": (
        "Translate into natural, idiomatic Traditional Chinese suited to 1403 medieval Bohemia. "
        "Use official KCD2 Traditional Chinese names."
    ),
    "ru": (
        "Translate into natural, idiomatic 1403 medieval Russian. Use accurate grammatical gender for speaker "
        "and listener (masculine for Henry/Индржих), natural вы/ты register, and official KCD2 Russian names. "
        "Write no em-dashes."
    ),
    "uk": (
        "Translate into natural, idiomatic 1403 medieval Ukrainian. Use accurate grammatical gender for speaker "
        "and listener (masculine for Henry/Індржих), natural ви/ти register, and official KCD2 Ukrainian names. "
        "Write no em-dashes."
    ),
    "tr": (
        "Translate into natural, idiomatic Turkish suited to 1403 medieval Bohemia. Use period-appropriate "
        "siz/sen register and official KCD2 Turkish names. Write no em-dashes."
    ),
    "vi": (
        "Translate into natural, idiomatic Vietnamese suited to 1403 medieval Bohemia, matching each speaker's "
        "age and social station with appropriate pronouns. Use official KCD2 Vietnamese names."
    ),
}

# Approximate $/1M tokens (in, out) for dry-run cost estimation.
MODEL_COSTS: dict[str, tuple[float, float]] = {
    "gemini-3.5-flash": (0.15, 0.60),
    "gemini-3.1-pro-preview": (1.25, 10.00),
    "claude-haiku-5-5": (0.80, 4.00),
    "claude-sonnet-5-6": (3.00, 15.00),
}


def is_translatable_quest_field(field: str, text: str) -> bool:
    t = (text or "").strip()
    if not t:
        return False
    fl = field.lower()
    if any(fl.startswith(p) for p in NON_TEXT_FIELD_PREFIXES):
        return False
    if any(fl.endswith(s) for s in NON_TEXT_FIELD_SUFFIXES):
        return False
    if UUID_RE.match(t) or COORD_OR_NUM_RE.match(t) or SNAKE_ID_RE.match(t):
        return False
    if t.startswith("use@") or t.startswith("Idle/"):
        return False
    return True


def infer_speaker_for_field(field: str, qmeta: dict[str, str]) -> tuple[str, str]:
    """Return (speaker_desc, listener_desc) for a quest line field."""
    fl = field.lower()
    giver = f"{qmeta['giver_name']} ({qmeta['giver_gender']}, {qmeta['giver_trade']})"
    target = f"{qmeta['target_name']} ({qmeta['target_gender']}, {qmeta['target_trade']})"
    henry = "Henry (male, young man / protagonist)"
    if fl.startswith("ui:") or fl in ("accept", "decline_row", "duel_no", "duel_yes", "give", "threaten",
                                      "rebuffed_row", "chest_paper_read", "helper_door", "helper_key"):
        return henry, target if ("duel" in fl or "threaten" in fl or "holder" in fl) else giver
    if fl.startswith("helper_") and fl.endswith(("_yes", "_no")):
        return "Housekeeper / Helper", henry
    if any(k in fl for k in ("refuse", "duel_offer", "duel_no_reply", "duel_yes_reply",
                             "threaten_no", "threaten_yes", "persuade_")):
        return target, henry
    if fl.startswith(("name", "description", "objective", "log_", "since", "chest_paper")):
        return "Narrator / Journal", "Player"
    return giver, henry


def load_quest_batches(db_path: Path) -> list[dict[str, Any]]:
    """Group all translatable quest journal + dialogue lines by quest_id (C2 scene batches)."""
    con = sqlite3.connect(db_path)
    con.row_factory = sqlite3.Row
    genders = {
        r["soul_name"]: (r["gender"] or "unknown").lower()
        for r in con.execute("SELECT soul_name, gender FROM npc")
    }
    quests = con.execute("""
        SELECT q.quest_id, q.giver_soul, q.giver_name, q.giver_trade,
               q.target_soul, q.target_name, q.target_trade,
               t.name, t.description, t.objective, t.log_started, t.log_completed,
               t.log_giver_dead, t.offer, t.thanks
        FROM npc_quest q
        JOIN npc_quest_text t ON t.quest_id = q.quest_id
        ORDER BY q.quest_id
    """).fetchall()

    batches: list[dict[str, Any]] = []
    for q in quests:
        qid = q["quest_id"]
        qmeta = {
            "quest_id": qid,
            "quest_name": q["name"],
            "giver_name": q["giver_name"],
            "giver_trade": q["giver_trade"],
            "giver_gender": genders.get(q["giver_soul"], "unknown"),
            "target_name": q["target_name"],
            "target_trade": q["target_trade"],
            "target_gender": genders.get(q["target_soul"], "unknown"),
        }
        items: list[dict[str, str]] = []
        for col in ("name", "description", "objective", "log_started", "log_completed", "log_giver_dead", "offer", "thanks"):
            val = (q[col] or "").strip()
            if not val:
                continue
            spk, lst = infer_speaker_for_field(col, qmeta)
            kind = "quest_title" if col == "name" else ("ui" if col == "objective" else "quest")
            items.append({"id": f"quest_text:{qid}:{col}", "speaker": spk, "to": lst, "kind": kind, "en": val})

        for row in con.execute(
            "SELECT field, text FROM npc_quest_lines WHERE quest_id = ? ORDER BY field", (qid,)
        ):
            fld, txt = row["field"], row["text"]
            if not is_translatable_quest_field(fld, txt):
                continue
            spk, lst = infer_speaker_for_field(fld, qmeta)
            kind = "ui" if fld.startswith("ui:") else "dialog"
            items.append({"id": f"quest_line:{qid}:{fld}", "speaker": spk, "to": lst, "kind": kind, "en": txt.strip()})

        # Chunk very large quests into ~40-line sub-batches with 3-line overlap context if needed.
        chunk_size = 40
        for idx in range(0, len(items), chunk_size):
            chunk = items[idx : idx + chunk_size]
            prev_tail = items[max(0, idx - 3) : idx]
            batches.append({
                "batch_id": f"quest:{qid}:{idx // chunk_size}",
                "context_header": (
                    f"Quest '{qmeta['quest_name']}' ({qid}). "
                    f"Giver: {qmeta['giver_name']} ({qmeta['giver_gender']}, {qmeta['giver_trade']}). "
                    f"Target: {qmeta['target_name']} ({qmeta['target_gender']}, {qmeta['target_trade']})."
                ),
                "preceding_context": [{"id": x["id"], "speaker": x["speaker"], "en": x["en"]} for x in prev_tail],
                "items": chunk,
            })
    con.close()
    return batches


def load_npc_scripted_batches(db_path: Path, tables: tuple[str, ...]) -> list[dict[str, Any]]:
    """Group greetings / seed answers / remarks by soul_name so each NPC keeps one consistent voice."""
    con = sqlite3.connect(db_path)
    con.row_factory = sqlite3.Row
    npc_meta = {
        r["soul_name"]: {
            "name": r["full_name"] or r["display_name"] or r["soul_name"],
            "gender": (r["gender"] or "unknown").lower(),
            "occupation": r["occupation"] or "townsfolk",
            "settlement": r["settlement"] or "Bohemia",
        }
        for r in con.execute("""
            SELECT n.soul_name, n.display_name, g.full_name, n.gender, n.occupation, n.settlement
            FROM npc n LEFT JOIN generated_name g ON g.soul_id = n.soul_id
        """)
    }

    by_soul: dict[str, list[dict[str, str]]] = {}
    if "greetings" in tables:
        for r in con.execute("SELECT soul_name, met, words FROM npc_default_greeting ORDER BY soul_name, met"):
            by_soul.setdefault(r["soul_name"], []).append({
                "id": f"greeting:{r['soul_name']}:{r['met']}",
                "kind": "greeting",
                "en": r["words"].strip(),
            })
    if "seeds" in tables:
        for r in con.execute("SELECT soul_name, intent, variant, text FROM npc_seed_answer ORDER BY soul_name, intent, variant"):
            by_soul.setdefault(r["soul_name"], []).append({
                "id": f"seed:{r['soul_name']}:{r['intent']}:{r['variant']}",
                "kind": "dialog",
                "en": r["text"].strip(),
            })
    if "remarks" in tables:
        for r in con.execute("SELECT soul_name, remark_key, text FROM npc_remark ORDER BY soul_name, remark_key"):
            by_soul.setdefault(r["soul_name"], []).append({
                "id": f"remark:{r['soul_name']}:{r['remark_key']}",
                "kind": "dialog",
                "en": r["text"].strip(),
            })
    con.close()

    batches: list[dict[str, Any]] = []
    cur_items: list[dict[str, str]] = []
    cur_souls: list[str] = []
    cur_words = 0
    max_items = 36
    max_words = 900

    def flush_cur() -> None:
        nonlocal cur_items, cur_souls, cur_words
        if not cur_items:
            return
        bid = f"npc:{cur_souls[0]}..{cur_souls[-1]}:{len(batches)}" if len(cur_souls) > 1 else f"npc:{cur_souls[0]}:{len(batches)}"
        batches.append({
            "batch_id": bid,
            "context_header": (
                f"NPC scripted dialogue for {len(cur_souls)} character(s) speaking to Henry (male, young man). "
                "Keep each NPC's voice, grammatical gender, and formality consistent across all their lines."
            ),
            "preceding_context": [],
            "items": cur_items,
        })
        cur_items = []
        cur_souls = []
        cur_words = 0

    for soul in sorted(by_soul):
        m = npc_meta.get(soul, {"name": soul, "gender": "unknown", "occupation": "townsfolk", "settlement": "Bohemia"})
        spk = f"{m['name']} ({m['gender']}, {m['occupation']} in {m['settlement']})"
        items = [{"speaker": spk, "to": "Henry (male, young man)", **it} for it in by_soul[soul] if it["en"]]
        if not items:
            continue
        w = sum(len(it["en"].split()) for it in items)
        if cur_items and (len(cur_items) + len(items) > max_items or cur_words + w > max_words):
            flush_cur()
        if len(items) > max_items:
            for idx in range(0, len(items), max_items):
                batches.append({
                    "batch_id": f"npc:{soul}:{idx // max_items}",
                    "context_header": f"NPC {spk} speaking to Henry (male, young man).",
                    "preceding_context": [],
                    "items": items[idx : idx + max_items],
                })
        else:
            cur_items.extend(items)
            cur_souls.append(soul)
            cur_words += w
    flush_cur()
    return batches


def match_glossary_for_batch(glossary: dict[str, str], items: list[dict[str, str]], max_terms: int = 35) -> dict[str, str]:
    if not glossary:
        return {}
    blob = " ".join(it["en"] for it in items)
    blob_l = blob.lower()
    found: dict[str, str] = {}
    for en_term, tg_term in glossary.items():
        if len(en_term) < 4 or en_term == tg_term:
            continue
        if en_term.lower() in blob_l and re.search(rf"\b{re.escape(en_term)}\b", blob, flags=re.I):
            found[en_term] = tg_term
            if len(found) >= max_terms:
                break
    return found


def batch_sha(batch: dict[str, Any]) -> str:
    payload = json.dumps([(it["id"], it["en"]) for it in batch["items"]], ensure_ascii=False).encode("utf-8")
    return hashlib.sha256(payload).hexdigest()[:16]


def http_post(url: str, body: dict, headers: dict, timeout: int = 120) -> dict:
    data = json.dumps(body).encode("utf-8")
    for attempt in range(4):
        req = urllib.request.Request(url, data=data, headers=headers)
        try:
            with urllib.request.urlopen(req, timeout=timeout) as r:
                return json.loads(r.read().decode("utf-8"))
        except urllib.error.HTTPError as e:
            err_txt = e.read().decode("utf-8", errors="replace")[:300]
            if e.code in (429, 500, 502, 503, 529) and attempt < 3:
                time.sleep(2 ** (attempt + 1))
                continue
            raise RuntimeError(f"HTTP {e.code}: {err_txt}") from e
    raise RuntimeError("unreachable")


def call_llm(provider: str, model: str, system: str, user: str, api_key: str) -> tuple[str, int, int]:
    if provider == "gemini":
        url = f"https://generativelanguage.googleapis.com/v1beta/models/{model}:generateContent?key={api_key}"
        body = {
            "systemInstruction": {"parts": [{"text": system}]},
            "contents": [{"role": "user", "parts": [{"text": user}]}],
            "generationConfig": {"temperature": 0.2, "responseMimeType": "application/json"},
        }
        data = http_post(url, body, {"Content-Type": "application/json"})
        txt = data["candidates"][0]["content"]["parts"][0]["text"]
        u = data.get("usageMetadata", {})
        return txt, int(u.get("promptTokenCount", 0)), int(u.get("candidatesTokenCount", 0))
    if provider == "anthropic":
        body = {
            "model": model,
            "max_tokens": 8192,
            "system": system,
            "messages": [{"role": "user", "content": user}],
        }
        data = http_post(
            "https://api.anthropic.com/v1/messages",
            body,
            {"Content-Type": "application/json", "x-api-key": api_key, "anthropic-version": "2023-06-01"},
        )
        txt = "".join(p.get("text", "") for p in data["content"] if p.get("type") == "text")
        u = data.get("usage", {})
        return txt, int(u.get("input_tokens", 0)), int(u.get("output_tokens", 0))
    raise ValueError(f"Unsupported provider: {provider}")


def parse_translation_map(raw: str) -> dict[str, str]:
    txt = raw.strip()
    if txt.startswith("```"):
        txt = txt.split("\n", 1)[1].rsplit("```", 1)[0].strip()
    # Use raw_decode starting from the first '{' or '[' so any leading/trailing prose
    # around the JSON object does not cause a JSONDecodeError.
    starts = [i for i in (txt.find("{"), txt.find("[")) if i >= 0]
    if starts:
        txt = txt[min(starts) :]
    parsed, _ = json.JSONDecoder().raw_decode(txt)
    if isinstance(parsed, dict):
        return {str(k): str(v) for k, v in parsed.items()}
    if isinstance(parsed, list):
        out: dict[str, str] = {}
        for row in parsed:
            if isinstance(row, dict) and "id" in row:
                val = row.get("target") or row.get("translation") or row.get("text") or ""
                out[str(row["id"])] = str(val)
        return out
    raise ValueError("Model did not return a JSON object or list of {id, target}")


def translate_batch(
    batch: dict[str, Any],
    *,
    lang: str,
    provider: str,
    model: str,
    api_key: str,
    glossary: dict[str, str],
    repair_feedback: str = "",
) -> tuple[dict[str, str], int, int]:
    matched = match_glossary_for_batch(glossary, batch["items"])
    gloss_str = ", ".join(f"{k}={v}" for k, v in matched.items()) if matched else "(none)"
    directive = LANG_DIRECTIVES.get(
        lang,
        f"Translate into natural, idiomatic 1403 medieval {lang}. Keep speaker gender and register consistent. No em-dashes.",
    )
    sys_prompt = (
        f"You are translating pregenerated dialogue for Kingdom Come: Deliverance II (Bohemia, 1403) into '{lang}'.\n"
        f"{directive}\n"
        f"Official KCD2 Glossary for this batch: {gloss_str}\n"
        "Rules:\n"
        "- Preserve exact verbal callbacks across connected turns (if a reply echoes a phrase from a preceding turn, echo the exact translated phrase).\n"
        "- Keep UI/menu strings ('kind': 'ui' or 'quest_title') concise so they fit Scaleform dialogue buttons.\n"
        "- Preserve any format placeholders ({0}, %s, etc.) verbatim.\n"
        "- Return ONLY a JSON object mapping each item's 'id' to its translated string."
    )
    if repair_feedback:
        sys_prompt += f"\n\nIMPORTANT — Fix these automated QA issues from the previous attempt:\n{repair_feedback}"

    user_payload = {
        "context": batch["context_header"],
        "preceding_context_for_continuity_only_do_not_translate": batch["preceding_context"],
        "items_to_translate": batch["items"],
    }
    raw, in_tok, out_tok = call_llm(provider, model, sys_prompt, json.dumps(user_payload, ensure_ascii=False, indent=2), api_key)
    return parse_translation_map(raw), in_tok, out_tok


def resolve_api_key(provider: str) -> str:
    if provider == "anthropic":
        key = os.environ.get("ANTHROPIC_API_KEY", "").strip()
        if not key:
            raise SystemExit("ERROR: ANTHROPIC_API_KEY is not set")
        return key
    if provider == "gemini":
        secret_file = TOOLS_DIR.parent.parent / "moonshine-voice-characters/.secrets/gemini-restyle.apikey"
        if secret_file.is_file():
            return secret_file.read_text().strip()
        key = os.environ.get("GEMINI_API_KEY", "").strip()
        if not key:
            raise SystemExit("ERROR: GEMINI_API_KEY is not set")
        return key
    raise SystemExit(f"ERROR: unknown provider {provider}")


LANG_TO_KCD2_NAME: dict[str, str] = {
    "en": "English", "de": "German", "cs": "Czech", "fr": "French", "es": "Spanish",
    "ja": "Japanese", "it": "Italian", "pl": "Polish", "pt-BR": "Portuguese", "ko": "Korean",
    "zh-Hans": "Chineses", "zh-Hant": "Chineset", "ru": "Russian", "uk": "Ukrainian",
    "tr": "Turkish", "vi": "Vietnamese",
}


def escape_tsv(text: str) -> str:
    return text.replace("\\", "\\\\").replace("\t", "\\t").replace("\r", "\\r").replace("\n", "\\n")


def export_kcd2_tsv(jsonl_paths: list[Path], out_tsv: Path) -> int:
    """Compile one or more translation JSONL files into a kcd2modgen <Language>.tsv overlay."""
    mapping: dict[str, str] = {}
    for p in jsonl_paths:
        if not p.is_file():
            continue
        for line in p.read_text(encoding="utf-8").splitlines():
            if not line.strip():
                continue
            obj = json.loads(line)
            for it in obj.get("items", []):
                en = (it.get("en") or "").strip()
                tg = (it.get("target") or "").strip()
                fld = str(it.get("id", "")).split(":", 2)[-1]
                if str(it.get("id", "")).startswith("quest_line:") and not is_translatable_quest_field(fld, en):
                    continue
                if en and tg:
                    mapping[en] = tg
    out_tsv.parent.mkdir(parents=True, exist_ok=True)
    with out_tsv.open("w", encoding="utf-8", newline="\n") as f:
        f.write("# kcd2modgen translation overlay (escaped EN<TAB>target)\n")
        for en, tg in sorted(mapping.items()):
            f.write(f"{escape_tsv(en)}\t{escape_tsv(tg)}\n")
    return len(mapping)


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description="Scene-batched translator for KCD2 pregenerated dialogue.")
    ap.add_argument("--db", type=Path, default=Path("data/kcd2/npcs.sqlite"))
    ap.add_argument("--lang", required=True, help="Target language code (de, cs, fr, es, ja, ...)")
    ap.add_argument("--scope", choices=["quests", "greetings", "seeds", "remarks", "tier2", "all"], default="quests")
    ap.add_argument("--provider", choices=["anthropic", "gemini"], default="anthropic")
    ap.add_argument("--model", default="claude-sonnet-5-6")
    ap.add_argument("--glossary", type=Path, help="Official KCD2 glossary JSON (from extract_kcd2_glossary.py)")
    ap.add_argument("--out", type=Path, help="Output JSONL file (resumable checkpoint)")
    ap.add_argument("--limit", type=int, default=0, help="Max batches to process (0 = all)")
    ap.add_argument("--workers", type=int, default=4)
    ap.add_argument("--dry-run", action="store_true", help="Print batch/word/cost estimate without calling any API")
    ap.add_argument("--export-tsv", type=Path, help="Export translated JSONL(s) in this dir to <Language>.tsv for kcd2modgen and exit")
    args = ap.parse_args(argv)

    if args.export_tsv:
        kcd2_name = LANG_TO_KCD2_NAME.get(args.lang, args.lang)
        jsonls = sorted(args.export_tsv.glob(f"{args.lang}_*.jsonl"))
        out_tsv = args.export_tsv / f"{kcd2_name}.tsv"
        n = export_kcd2_tsv(jsonls, out_tsv)
        print(f"Exported {n} translated strings from {len(jsonls)} JSONL file(s) -> {out_tsv}")
        return 0

    batches: list[dict[str, Any]] = []
    if args.scope in ("quests", "all"):
        batches.extend(load_quest_batches(args.db))
    npc_tables = tuple(t for t in ("greetings", "seeds", "remarks") if args.scope in (t, "tier2", "all"))
    if npc_tables:
        batches.extend(load_npc_scripted_batches(args.db, npc_tables))
    if args.limit > 0:
        batches = batches[: args.limit]

    total_items = sum(len(b["items"]) for b in batches)
    total_words = sum(len(it["en"].split()) for b in batches for it in b["items"])
    est_in_tok = int(total_words * 2.1 + len(batches) * 350)
    est_out_tok = int(total_words * 1.9)
    c_in, c_out = MODEL_COSTS.get(args.model, (1.0, 5.0))
    est_cost = (est_in_tok / 1e6) * c_in + (est_out_tok / 1e6) * c_out

    print(
        f"Scope={args.scope} | lang={args.lang} | model={args.model} | "
        f"{len(batches)} batches, {total_items} lines, ~{total_words:,} words | "
        f"est tokens: {est_in_tok:,} in / {est_out_tok:,} out (~${est_cost:.2f})"
    )
    if args.dry_run:
        return 0
    if not args.out:
        raise SystemExit("ERROR: --out is required when not using --dry-run")

    glossary: dict[str, str] = {}
    if args.glossary and args.glossary.is_file():
        gdata = json.loads(args.glossary.read_text(encoding="utf-8"))
        glossary = gdata.get("canonical_terms", gdata)

    # Load resumable checkpoint: skip any batch whose (batch_id, batch_sha) is already done
    # OR whose English prose lines are already 100% present with non-empty translations.
    done_keys: set[tuple[str, str]] = set()
    cached_en: set[str] = set()
    if args.out.is_file():
        for line in args.out.read_text(encoding="utf-8").splitlines():
            if not line.strip():
                continue
            obj = json.loads(line)
            done_keys.add((obj.get("batch_id", ""), obj.get("batch_sha", "")))
            for it in obj.get("items", []):
                if it.get("en") and it.get("target"):
                    cached_en.add(it["en"])

    todo = [
        b for b in batches
        if (b["batch_id"], batch_sha(b)) not in done_keys
        and not all(it["en"] in cached_en for it in b["items"])
    ]
    if not todo:
        print(f"All {len(batches)} batches already covered by {args.out}; nothing to do.")
        return 0

    api_key = resolve_api_key(args.provider)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    tot_in = tot_out = tot_err = tot_warn = 0

    def process_one(b: dict[str, Any]) -> dict[str, Any]:
        bsha = batch_sha(b)
        tr_map, in_t, out_t = translate_batch(
            b, lang=args.lang, provider=args.provider, model=args.model, api_key=api_key, glossary=glossary
        )
        pairs = [{"id": it["id"], "en": it["en"], "target": tr_map.get(it["id"], ""), "kind": it.get("kind", "")} for it in b["items"]]
        rep = qa.run_layer1(args.lang, pairs, glossary_terms=glossary)

        # Automatic Layer 1 repair pass if any error or modern-Sie warning occurred.
        if rep.errors or any(w.code == "de_modern_sie" for w in rep.warnings):
            fb = "\n".join(f"- {i.key}: {i.code} — {i.detail}" for i in (rep.errors + rep.warnings)[:15])
            tr_map2, in_t2, out_t2 = translate_batch(
                b, lang=args.lang, provider=args.provider, model=args.model, api_key=api_key, glossary=glossary, repair_feedback=fb
            )
            in_t += in_t2
            out_t += out_t2
            tr_map.update(tr_map2)
            pairs = [{"id": it["id"], "en": it["en"], "target": tr_map.get(it["id"], ""), "kind": it.get("kind", "")} for it in b["items"]]
            rep = qa.run_layer1(args.lang, pairs, glossary_terms=glossary)

        return {
            "batch_id": b["batch_id"],
            "batch_sha": bsha,
            "lang": args.lang,
            "model": args.model,
            "in_tok": in_t,
            "out_tok": out_t,
            "l1_errors": len(rep.errors),
            "l1_warnings": len(rep.warnings),
            "items": pairs,
        }

    failed_batches = 0
    done_batches = 0
    with args.out.open("a", encoding="utf-8") as fout:
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:
            futs = {ex.submit(process_one, b): b["batch_id"] for b in todo}
            for fut in concurrent.futures.as_completed(futs):
                bid = futs[fut]
                try:
                    res = fut.result()
                except Exception as exc:
                    failed_batches += 1
                    print(f"  FAILED {bid}: {exc}", file=sys.stderr, flush=True)
                    continue
                fout.write(json.dumps(res, ensure_ascii=False) + "\n")
                fout.flush()
                done_batches += 1
                tot_in += res["in_tok"]
                tot_out += res["out_tok"]
                tot_err += res["l1_errors"]
                tot_warn += res["l1_warnings"]
                if done_batches <= 10 or done_batches % 25 == 0 or done_batches == len(todo):
                    print(
                        f"  [{done_batches}/{len(todo)}] {res['batch_id']:36s} | {len(res['items']):2d} lines | "
                        f"L1 E/W={res['l1_errors']}/{res['l1_warnings']} | tok={res['in_tok']}/{res['out_tok']}",
                        flush=True,
                    )

    print(
        f"Finished {done_batches}/{len(todo)} batches ({failed_batches} failed) -> {args.out} "
        f"(total tok: {tot_in:,} in / {tot_out:,} out, L1 E/W={tot_err}/{tot_warn})"
    )
    return 1 if (tot_err or failed_batches) else 0


if __name__ == "__main__":
    raise SystemExit(main())
