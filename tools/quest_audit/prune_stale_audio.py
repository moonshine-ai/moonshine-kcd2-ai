#!/usr/bin/env python3
"""Prune stale baked .ogg clips whose spoken Skald text changed."""

from __future__ import annotations

import argparse
import hashlib
import json
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO_ROOT / "scripts"))
import bake_voice_pak as bvp  # noqa: E402


def line_map(mod_dir: Path, db_path: Path) -> dict[str, tuple[str, str]]:
    """Return `{f'{abbr}_{str_name}': (role, text)}` for spoken Skald lines."""
    data_pak = mod_dir / "Data" / "moonshine_names.pak"
    voice_abbrs = bvp.load_voice_abbrs(REPO_ROOT)
    soul_meta = bvp.load_soul_meta(db_path, voice_abbrs)
    quest_givers = bvp.load_quest_givers(db_path)
    lines, _ = bvp.extract_lines(data_pak, soul_meta, quest_givers)
    out: dict[str, tuple[str, str]] = {}
    for str_name, abbr, role, text, _soul in lines:
        if abbr and not str_name.endswith("_silent"):
            out[f"{abbr}_{str_name}"] = (role, text)
    return out


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--mod-dir", type=Path, required=True)
    ap.add_argument("--db", type=Path, required=True)
    ap.add_argument("--audio-dir", type=Path, required=True)
    ap.add_argument("--old-mod-dir", type=Path, default=None)
    ap.add_argument("--old-db", type=Path, default=None)
    args = ap.parse_args()

    cur_lines = line_map(args.mod_dir, args.db)
    old_lines: dict[str, tuple[str, str]] = {}
    if args.old_mod_dir and args.old_db and args.old_db.is_file():
        old_lines = line_map(args.old_mod_dir, args.old_db)

    meta_path = args.audio_dir / "_audio_cache_meta.json"
    meta: dict = json.loads(meta_path.read_text(encoding="utf-8")) if meta_path.is_file() else {}
    meta_dirty = False
    removed_files = 0
    orphan_quest_files = 0

    # 1. Remove stale .ogg clips whose text changed vs meta or vs pre-audit mod.
    for stem, (_role, cur_text) in cur_lines.items():
        cur_sha = hashlib.sha256(cur_text.encode("utf-8")).hexdigest()[:12]
        stale = False
        if stem in old_lines and old_lines[stem][1] != cur_text:
            stale = True
        for mk in (f"{stem}.ogg", stem):
            rec = meta.get(mk)
            if isinstance(rec, dict):
                if ("text_sha" in rec and rec["text_sha"] != cur_sha) or (
                    "text" in rec and rec["text"] != cur_text
                ):
                    stale = True
        if stale:
            for ext in (".ogg", ".wav", ".opus"):
                for name in (f"{stem}{ext}", f"{stem.split('_', 1)[1]}{ext}"):
                    p = args.audio_dir / name
                    if p.is_file():
                        p.unlink()
                        removed_files += 1
            for mk in (f"{stem}.ogg", stem):
                if mk in meta:
                    del meta[mk]
                    meta_dirty = True

    # 2. Also remove orphaned quest .ogg clips (_q_<id>_) no longer in Skald XMLs.
    for p in list(args.audio_dir.iterdir()):
        if p.suffix.lower() not in (".ogg", ".wav", ".opus"):
            continue
        if "_q_" in p.stem and p.stem not in cur_lines:
            p.unlink()
            orphan_quest_files += 1
            for mk in (p.name, p.stem):
                if mk in meta:
                    del meta[mk]
                    meta_dirty = True

    if meta_dirty and meta_path.is_file():
        tmp = meta_path.with_suffix(".json.tmp")
        tmp.write_text(json.dumps(meta, separators=(",", ":")), encoding="utf-8")
        tmp.replace(meta_path)

    existing_stems = {
        p.stem for p in args.audio_dir.iterdir()
        if p.suffix.lower() in (".ogg", ".wav", ".opus")
    }
    miss_henry = 0
    miss_npc = 0
    for stem, (role, _txt) in cur_lines.items():
        bare = stem.split("_", 1)[1] if "_" in stem else stem
        if stem not in existing_stems and bare not in existing_stems:
            if role == "HENRY" or stem.startswith("tmck_"):
                miss_henry += 1
            else:
                miss_npc += 1

    print(
        f"Pruned {removed_files} stale clip(s) and {orphan_quest_files} orphan quest clip(s). "
        f"Missing now: {miss_henry} Henry (tmck_), {miss_npc} NPC (total {miss_henry + miss_npc})."
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
