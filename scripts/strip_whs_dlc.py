#!/usr/bin/env python3
"""Strip DLC requirements from Kingdom Come: Deliverance II (.whs) save files.

KCD2 records required DLCs in two places inside a .whs save:
  1. Plaintext XML header (<C_SaveGameDescription><DLCs>...</DLCs>), checked by
     the Load Game menu (greys out saves if any listed DLC is not owned).
  2. Binary TLV record inside zlib Chunk 0 (outer tag 0x01f5 -> sub-tag 0x0012),
     checked by the engine when actually loading the save.

This script strips both cleanly so a save created on an install with paid DLCs
can be loaded on a base-game-only KCD2 1.5.x install.

Usage:
  scripts/strip_whs_dlc.py input.whs output.whs
  scripts/strip_whs_dlc.py --in-place save1.whs save2.whs ...
  scripts/strip_whs_dlc.py --out-dir out/ save1.whs save2.whs ...
"""

from __future__ import annotations

import argparse
import os
import re
import struct
import sys
import zlib
from pathlib import Path


def strip_whs_dlc(data: bytes) -> tuple[bytes, list[str]]:
    """Return (patched_bytes, removed_dlc_names)."""
    if len(data) < 16:
        raise ValueError("File too small to be a KCD2 .whs save")

    magic, hdr_len = struct.unpack_from("<II", data, 0)
    if magic != 0xFFFFFFFF:
        raise ValueError(f"Unexpected .whs magic: 0x{magic:08x} (expected 0xffffffff)")
    if 8 + hdr_len + 8 > len(data):
        raise ValueError(f"Header length {hdr_len} exceeds file size {len(data)}")

    xml_raw = data[8 : 8 + hdr_len]
    if not xml_raw.endswith(b"\n\x00"):
        raise ValueError("Expected XML header to end with '\\n\\x00'")
    xml_str = xml_raw[:-2].decode("utf-8")

    # 1. Strip <DLCs>...</DLCs> from plaintext XML header.
    new_xml_str = re.sub(r"<DLCs>.*?</DLCs>", "<DLCs />", xml_str, flags=re.DOTALL)
    new_xml_raw = new_xml_str.encode("utf-8") + b"\n\x00"

    # 2. Decompress zlib Chunk 0 and parse TLV header (0x01f5 -> 0x0012).
    chunk0_off = 8 + hdr_len
    csize0, usize0 = struct.unpack_from("<II", data, chunk0_off)
    chunk0_compressed = data[chunk0_off + 8 : chunk0_off + 8 + csize0]
    rest_of_file = data[chunk0_off + 8 + csize0 :]

    chunk0 = bytearray(zlib.decompress(chunk0_compressed))
    if len(chunk0) != usize0:
        raise ValueError(f"Chunk 0 size mismatch: {len(chunk0)} != {usize0}")

    outer_tag, outer_len = struct.unpack_from("<HI", chunk0, 4)
    inner_tag, inner_len = struct.unpack_from("<HI", chunk0, 10)
    if outer_tag != 0x01F5 or inner_tag != 0x0012:
        raise ValueError(
            f"Unexpected Chunk 0 TLV tags: outer=0x{outer_tag:04x}, inner=0x{inner_tag:04x}"
        )

    sub_start = 16
    sub_end = sub_start + inner_len
    sub = bytes(chunk0[sub_start:sub_end])

    # Walk sub-block 0x0012:
    #   u8 save_type, u32 save_id, u64 save_time,
    #   cstr level_name, u32 player_id, cstr ui_description,
    #   10 bytes (u8, u32 game_ver, u32 new_game_ver, u8),
    #   u16 dlc_count, dlc_count * (u8 dlc_id + cstr ui_dlc_name)
    off = 13
    off = sub.index(0, off) + 1  # level_name\0
    off += 4  # player_id
    off = sub.index(0, off) + 1  # ui_description\0
    dlc_count_off = off + 10
    if dlc_count_off + 2 > len(sub):
        raise ValueError("Sub-block 0x0012 truncated before DLC count")

    dlc_count = struct.unpack_from("<H", sub, dlc_count_off)[0]
    p = dlc_count_off + 2
    removed_names: list[str] = []
    for _ in range(dlc_count):
        if p >= len(sub):
            raise ValueError("Truncated DLC list inside Chunk 0")
        _dlc_id = sub[p]
        nul = sub.index(0, p + 1)
        removed_names.append(sub[p + 1 : nul].decode("utf-8", errors="replace"))
        p = nul + 1

    if p != len(sub):
        raise ValueError(
            f"Unexpected trailing bytes in sub-block 0x0012: parsed {p}, expected {len(sub)}"
        )

    if dlc_count == 0 and new_xml_str == xml_str:
        return data, []

    dlc_entries_start = sub_start + dlc_count_off + 2
    removed_bytes = sub_end - dlc_entries_start

    new_chunk0 = bytearray()
    new_chunk0 += chunk0[: sub_start + dlc_count_off]
    new_chunk0 += struct.pack("<H", 0)
    new_chunk0 += chunk0[sub_end:]

    struct.pack_into("<I", new_chunk0, 6, outer_len - removed_bytes)
    struct.pack_into("<I", new_chunk0, 12, inner_len - removed_bytes)

    new_c0 = zlib.compress(bytes(new_chunk0), level=6)
    patched = (
        struct.pack("<II", magic, len(new_xml_raw))
        + new_xml_raw
        + struct.pack("<II", len(new_c0), len(new_chunk0))
        + new_c0
        + rest_of_file
    )
    return patched, removed_names


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Strip DLC requirements from KCD2 (.whs) save files."
    )
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument(
        "--in-place",
        action="store_true",
        help="Modify the given .whs file(s) in place.",
    )
    mode.add_argument(
        "--out-dir",
        type=Path,
        help="Write stripped .whs file(s) to this directory (same basenames).",
    )
    parser.add_argument(
        "paths",
        nargs="+",
        type=Path,
        help="Either <input.whs> <output.whs>, or one or more .whs files with --in-place/--out-dir.",
    )
    args = parser.parse_args()

    pairs: list[tuple[Path, Path]] = []
    if args.in_place:
        pairs = [(p, p) for p in args.paths]
    elif args.out_dir is not None:
        args.out_dir.mkdir(parents=True, exist_ok=True)
        pairs = [(p, args.out_dir / p.name) for p in args.paths]
    else:
        if len(args.paths) != 2:
            parser.error("Provide <input.whs> <output.whs>, or use --in-place / --out-dir.")
        pairs = [(args.paths[0], args.paths[1])]

    for src, dst in pairs:
        raw = src.read_bytes()
        patched, removed = strip_whs_dlc(raw)
        dst.parent.mkdir(parents=True, exist_ok=True)
        tmp = dst.with_suffix(dst.suffix + ".tmp")
        tmp.write_bytes(patched)
        os.replace(tmp, dst)
        if removed:
            print(f"{src.name} -> {dst}: stripped {len(removed)} DLC(s): {', '.join(removed)}")
        else:
            print(f"{src.name} -> {dst}: already had 0 DLCs")

    return 0


if __name__ == "__main__":
    sys.exit(main())
