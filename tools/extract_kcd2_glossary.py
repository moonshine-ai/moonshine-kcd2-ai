#!/usr/bin/env python3
"""Extract official bilingual KCD2 glossaries from Warhorse's Localization/*_xml.pak archives.

Pairs every matching string ID between English_xml.pak and <Language>_xml.pak across
KCD2's core UI/world XML tables (souls/NPCs, places/menus, items, quests) so that:
  1. Offline translation prompts inject Warhorse's exact canonical names (Kuttenberg vs
     Kutná Hora, Henry vs Heinrich vs Jindřich, groschen vs Groschen vs groše, etc.).
  2. Layer 1 automated QA can verify 100% glossary compliance across all translated rows.

Standard library only. Usage:
    python3 tools/extract_kcd2_glossary.py \
        --loc-dir "/path/to/KingdomComeDeliverance2/Localization" \
        --language German \
        --out build/glossaries/de
"""
from __future__ import annotations

import argparse
import json
import sys
import xml.etree.ElementTree as ET
import zipfile
from pathlib import Path

# KCD2 Localization XML tables prioritized for entity & terminology extraction.
# (text_ui_dialog.xml is huge and conversational; we focus on canonical names/labels/items/quests.)
GLOSSARY_TABLES = [
    ("souls", "text_ui_soul.xml"),
    ("items", "text_ui_items.xml"),
    ("quests", "text_ui_quest.xml"),
    ("menus", "text_ui_menus.xml"),
    ("misc", "text_ui_misc.xml"),
]

KCD2_LANGUAGES = [
    "Chineses", "Chineset", "Czech", "English", "French", "German",
    "Italian", "Japanese", "Korean", "Polish", "Portuguese", "Russian",
    "Spanish", "Turkish", "Ukrainian", "Vietnamese",
]


def parse_xml_table(data: bytes) -> dict[str, str]:
    """Parse a KCD2 Localization XML table (<Table><Row><Cell>id</Cell><Cell>orig</Cell><Cell>loc</Cell></Row>...)"""
    entries: dict[str, str] = {}
    root = ET.fromstring(data)
    for row in root.findall("Row"):
        cells = [c.text or "" for c in row.findall("Cell")]
        if len(cells) >= 3 and cells[0]:
            text = cells[2].strip() or cells[1].strip()
            if text:
                entries[cells[0]] = text
        elif len(cells) == 2 and cells[0] and cells[1].strip():
            entries[cells[0]] = cells[1].strip()
    return entries


def load_pak_tables(pak_path: Path) -> dict[str, dict[str, str]]:
    out: dict[str, dict[str, str]] = {}
    with zipfile.ZipFile(pak_path, "r") as zf:
        names = {n.lower(): n for n in zf.namelist()}
        for category, filename in GLOSSARY_TABLES:
            real = names.get(filename.lower())
            if not real:
                continue
            out[category] = parse_xml_table(zf.read(real))
    return out


def extract_glossary(en_pak: Path, target_pak: Path, max_term_len: int = 80) -> dict:
    en_tables = load_pak_tables(en_pak)
    tg_tables = load_pak_tables(target_pak)

    by_category: dict[str, list[dict[str, str]]] = {}
    # Deduplicated EN -> Target map for concise prompt injection (prefers shorter canonical labels).
    canonical_terms: dict[str, str] = {}

    for category, _ in GLOSSARY_TABLES:
        en_map = en_tables.get(category, {})
        tg_map = tg_tables.get(category, {})
        pairs: list[dict[str, str]] = []
        for sid in sorted(en_map.keys()):
            if sid not in tg_map:
                continue
            en_val = en_map[sid]
            tg_val = tg_map[sid]
            pairs.append({"id": sid, "en": en_val, "target": tg_val})
            if (
                1 < len(en_val) <= max_term_len
                and "\n" not in en_val
                and "{" not in en_val
                and "<" not in en_val
                and en_val not in canonical_terms
            ):
                canonical_terms[en_val] = tg_val
        by_category[category] = pairs

    return {
        "source_pak": en_pak.name,
        "target_pak": target_pak.name,
        "counts": {k: len(v) for k, v in by_category.items()},
        "canonical_count": len(canonical_terms),
        "canonical_terms": canonical_terms,
        "categories": by_category,
    }


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description="Extract official bilingual glossary from KCD2 Localization/*_xml.pak.")
    ap.add_argument("--loc-dir", type=Path, required=True, help="Path to KCD2 Localization/ directory")
    ap.add_argument("--language", required=True, help=f"KCD2 language name ({', '.join(KCD2_LANGUAGES)})")
    ap.add_argument("--out", type=Path, required=True, help="Output prefix (writes <out>.json and <out>.tsv)")
    args = ap.parse_args(argv)

    en_pak = args.loc_dir / "English_xml.pak"
    tg_pak = args.loc_dir / f"{args.language}_xml.pak"
    if not en_pak.is_file():
        print(f"ERROR: missing {en_pak}", file=sys.stderr)
        return 1
    if not tg_pak.is_file():
        print(f"ERROR: missing {tg_pak}", file=sys.stderr)
        return 1

    glossary = extract_glossary(en_pak, tg_pak)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    json_path = args.out.with_suffix(".json")
    tsv_path = args.out.with_suffix(".tsv")

    json_path.write_text(json.dumps(glossary, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    with tsv_path.open("w", encoding="utf-8", newline="\n") as f:
        f.write("en\ttarget\n")
        for en_val, tg_val in sorted(glossary["canonical_terms"].items()):
            f.write(f"{en_val}\t{tg_val}\n")

    print(
        f"Extracted {glossary['canonical_count']} canonical terms from {tg_pak.name} "
        f"(categories: {glossary['counts']}) -> {json_path}, {tsv_path}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
