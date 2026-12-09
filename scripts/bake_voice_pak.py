#!/usr/bin/env python3
"""Bake native KCD2 voice audio (Localization/English.pak) for Tier 1 file-only mods.

Reads all Skald dialogue XMLs from `<mod-dir>/Data/moonshine_names.pak`, resolves each
`<Response Role="..."><Text StringName="..." Text="..." /></Response>` to its KCD2
voice abbreviation (`tmck` for HENRY, or `skald_character.voice_id` via
`app/src/actor_voices.inc`), and packs pre-generated audio as uncompressed (`ZIP_STORED`,
no ZIP extra fields) mono 48 kHz Ogg Vorbis files at:

    Localization/English.pak :: dialog/<abbr>_<StringName>.ogg

Also writes `Localization/moonshine_baked_voice.txt` (one `StringName` per line) into
`<mod-dir>/Data/moonshine_names.pak` so `Moonshine.IsBakedVoice(key)` suppresses
duplicate companion-app `BRIDGE voice` playback in Tier 2.

Usage:
    scripts/bake_voice_pak.py --mod-dir /tmp/moonshine_names_out --db data/kcd2/npcs.sqlite --report
    scripts/bake_voice_pak.py --mod-dir /tmp/moonshine_names_out --db data/kcd2/npcs.sqlite \\
        --audio-dir /path/to/audio_files
"""

from __future__ import annotations

import argparse
import hashlib
import html
import re
import shutil
import sqlite3
import subprocess
import tempfile
import zipfile
from pathlib import Path

HENRY_ABBR = "tmck"

RE_ACTOR_VOICE = re.compile(r'\{\s*(\d+)\s*,\s*"([^"]+)"\s*\}')
RE_STORM_ROLE = re.compile(
    r'<hasName\s+name="([^"]+)"\s*/>\s*</selectors>\s*<operations>\s*<addRole\s+name="([^"]+)"',
    re.DOTALL,
)
RE_RESPONSE = re.compile(
    r'<Response\s+Role="([^"]+)"[^>]*>(.*?)</Response>',
    re.DOTALL,
)
RE_TEXT = re.compile(r'<Text\s+[^>]*StringName="([^"]+)"[^>]*Text="([^"]+)"')


def load_voice_abbrs(repo_root: Path) -> dict[int, str]:
    inc = repo_root / "app" / "src" / "actor_voices.inc"
    if not inc.is_file():
        return {}
    out: dict[int, str] = {}
    for m in RE_ACTOR_VOICE.finditer(inc.read_text(encoding="utf-8")):
        out[int(m.group(1))] = m.group(2)
    return out


def load_soul_abbrs(db_path: Path, voice_abbrs: dict[int, str]) -> dict[str, str]:
    conn = sqlite3.connect(str(db_path))
    try:
        cur = conn.cursor()
        rows = cur.execute(
            """
            SELECT n.soul_name, sc.voice_id
            FROM npc n
            JOIN skald_character sc ON sc.skald_character_name = n.skald_character_name
            WHERE sc.voice_id IS NOT NULL
            """
        ).fetchall()
    finally:
        conn.close()
    out: dict[str, str] = {}
    for soul_name, vid in rows:
        abbr = voice_abbrs.get(int(vid))
        if abbr:
            out[soul_name] = abbr
    return out


def flatten_text(text: str) -> str:
    return " ".join(html.unescape(text).split())


def extract_lines(pak_path: Path, soul_abbrs: dict[str, str]) -> list[tuple[str, str, str, str]]:
    """Return list of (string_name, abbr, role, text) from Skald XMLs in the pak."""
    role_to_soul: dict[str, str] = {}
    lines: dict[tuple[str, str], tuple[str, str, str, str]] = {}

    with zipfile.ZipFile(pak_path, "r") as zf:
        # 1. Read STORM role assignments to map role -> soul_name.
        for name in zf.namelist():
            if name.startswith("Libs/Storm/roles/") and name.endswith(".xml"):
                xml = zf.read(name).decode("utf-8", errors="replace")
                for m in RE_STORM_ROLE.finditer(xml):
                    soul, role = html.unescape(m.group(1)), html.unescape(m.group(2))
                    role_to_soul[role] = soul

        # 2. Scan all Skald dialogue XMLs.
        for name in sorted(zf.namelist()):
            if not (name.startswith("Quests/") and name.endswith(".xml")):
                continue
            xml = zf.read(name).decode("utf-8", errors="replace")
            if "<FaderDialog" not in xml and "<Dialog " not in xml:
                continue
            for rm in RE_RESPONSE.finditer(xml):
                role = html.unescape(rm.group(1))
                body = rm.group(2)
                tm = RE_TEXT.search(body)
                if not tm:
                    continue
                str_name = html.unescape(tm.group(1))
                text = flatten_text(tm.group(2))
                if not text:
                    continue
                if role == "HENRY":
                    abbr = HENRY_ABBR
                else:
                    soul = role_to_soul.get(role, "")
                    abbr = soul_abbrs.get(soul, "")
                key = (str_name, abbr)
                if key not in lines:
                    lines[key] = (str_name, abbr, role, text)

    return sorted(lines.values())


def encode_to_ogg(src: Path, dst: Path) -> None:
    dst.parent.mkdir(parents=True, exist_ok=True)
    if src.suffix.lower() == ".ogg":
        shutil.copy2(src, dst)
        return
    subprocess.run(
        [
            "ffmpeg",
            "-y",
            "-loglevel",
            "error",
            "-i",
            str(src),
            "-ac",
            "1",
            "-ar",
            "48000",
            "-c:a",
            "libvorbis",
            "-q:a",
            "4",
            str(dst),
        ],
        check=True,
    )


def write_stored_pak(pak_path: Path, entries: list[tuple[str, bytes]]) -> None:
    """Write a KCD2-compliant uncompressed .pak with no ZIP extra fields."""
    pak_path.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(pak_path, "w", compression=zipfile.ZIP_STORED) as zf:
        for arcname, data in sorted(entries, key=lambda kv: kv[0]):
            zi = zipfile.ZipInfo(arcname, date_time=(2026, 1, 1, 0, 0, 0))
            zi.compress_type = zipfile.ZIP_STORED
            zi.extra = b""
            zf.writestr(zi, data)


def append_manifest_to_data_pak(data_pak: Path, baked_keys: list[str]) -> None:
    manifest_name = "Localization/moonshine_baked_voice.txt"
    manifest_bytes = ("\n".join(sorted(set(baked_keys))) + ("\n" if baked_keys else "")).encode("utf-8")
    entries: list[tuple[str, bytes]] = []
    with zipfile.ZipFile(data_pak, "r") as zf:
        for info in zf.infolist():
            if info.filename == manifest_name:
                continue
            entries.append((info.filename, zf.read(info.filename)))
    entries.append((manifest_name, manifest_bytes))
    write_stored_pak(data_pak, entries)


def main() -> int:
    ap = argparse.ArgumentParser(description="Bake KCD2 Localization/English.pak voice audio.")
    ap.add_argument("--mod-dir", required=True, type=Path, help="Built mod output folder")
    ap.add_argument("--db", required=True, type=Path, help="Path to npcs.sqlite")
    ap.add_argument("--audio-dir", type=Path, default=None,
                    help="Directory containing <abbr>_<StringName>.{ogg,wav,opus} or <StringName>.{ogg,wav}")
    ap.add_argument("--language", default="English", help="KCD2 localization language (default: English)")
    ap.add_argument("--report", action="store_true", help="Report line counts and estimated pak size without baking")
    args = ap.parse_args()

    repo_root = Path(__file__).resolve().parent.parent
    data_pak = args.mod_dir / "Data" / "moonshine_names.pak"
    if not data_pak.is_file():
        raise SystemExit(f"missing {data_pak}")

    voice_abbrs = load_voice_abbrs(repo_root)
    soul_abbrs = load_soul_abbrs(args.db, voice_abbrs)
    lines = extract_lines(data_pak, soul_abbrs)

    resolved = [l for l in lines if l[1]]
    unresolved = [l for l in lines if not l[1]]
    total_chars = sum(len(l[3]) for l in resolved)
    est_sec = total_chars / 14.0
    est_mb = est_sec * 54000 / 8 / (1024 * 1024)

    print(f"Skald voiced lines: {len(lines)} total, {len(resolved)} resolved abbr, {len(unresolved)} unresolved")
    print(f"Estimated speech: ~{est_sec / 60.0:.1f} min (~{est_mb:.1f} MB Ogg @ 54 kb/s)")

    if args.report or args.audio_dir is None:
        return 0

    audio_dir: Path = args.audio_dir
    if not audio_dir.is_dir():
        raise SystemExit(f"missing --audio-dir {audio_dir}")

    entries: list[tuple[str, bytes]] = []
    baked_keys: list[str] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for str_name, abbr, _role, _text in resolved:
            src: Path | None = None
            for stem in (f"{abbr}_{str_name}", str_name):
                for ext in (".ogg", ".wav", ".opus", ".mp3", ".flac"):
                    cand = audio_dir / f"{stem}{ext}"
                    if cand.is_file():
                        src = cand
                        break
                if src is not None:
                    break
            if src is None:
                continue
            out_ogg = tmp_dir / f"{abbr}_{str_name}.ogg"
            encode_to_ogg(src, out_ogg)
            entries.append((f"dialog/{abbr}_{str_name}.ogg", out_ogg.read_bytes()))
            baked_keys.append(str_name)

    if not entries:
        print(f"No matching audio files found in {audio_dir}; Localization/{args.language}.pak not written.")
        return 0

    voice_pak = args.mod_dir / "Localization" / f"{args.language}.pak"
    write_stored_pak(voice_pak, entries)
    append_manifest_to_data_pak(data_pak, baked_keys)
    size_mb = voice_pak.stat().st_size / (1024 * 1024)
    print(f"Wrote {voice_pak} ({len(entries)} lines, {size_mb:.1f} MB) and updated baked voice manifest.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
