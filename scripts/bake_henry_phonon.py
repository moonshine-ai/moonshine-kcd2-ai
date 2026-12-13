#!/usr/bin/env python3
"""Bake missing HENRY (tmck_) voice lines locally using Phonon `spencer` voice."""
from __future__ import annotations

import argparse
import concurrent.futures
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from bake_voice_pak import (  # noqa: E402
    encode_to_ogg,
    extract_lines,
    find_existing_audio,
    load_quest_givers,
    load_soul_meta,
    load_voice_abbrs,
)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--mod-dir", type=Path, required=True)
    ap.add_argument("--db", type=Path, required=True)
    ap.add_argument("--audio-dir", type=Path, required=True)
    ap.add_argument("--workers", type=int, default=8)
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args()

    repo_root = Path(__file__).resolve().parent.parent
    app_bin = repo_root / "app" / "build" / "moonshine_app"
    data_pak = args.mod_dir / "Data" / "moonshine_names.pak"
    voice_abbrs = load_voice_abbrs(repo_root)
    soul_meta = load_soul_meta(args.db, voice_abbrs)
    quest_givers = load_quest_givers(args.db)
    lines, _ = extract_lines(data_pak, soul_meta, quest_givers)

    todo = []
    for str_name, abbr, role, text, _soul in lines:
        if role != "HENRY" or not abbr:
            continue
        if find_existing_audio(args.audio_dir, abbr, str_name) is not None:
            continue
        todo.append((str_name, abbr, text))
    if args.limit > 0:
        todo = todo[: args.limit]
    print(f"Phonon spencer (HENRY): {len(todo)} missing lines with {args.workers} workers...", flush=True)
    if not todo:
        return 0

    args.audio_dir.mkdir(parents=True, exist_ok=True)
    t0 = time.time()
    done = 0
    failed = 0

    def _one(item: tuple[str, str, str]) -> tuple[str, str | None]:
        str_name, abbr, text = item
        dst = args.audio_dir / f"{abbr}_{str_name}.ogg"
        with tempfile.TemporaryDirectory() as td:
            wav = Path(td) / "out.wav"
            try:
                r = subprocess.run(
                    [
                        str(app_bin),
                        "--tts-root", str(repo_root / "models"),
                        "--voice", "bm_george",
                        "--actor", "spencer",
                        "--speak", text,
                        "--out", str(wav),
                    ],
                    capture_output=True,
                    text=True,
                    timeout=60,
                )
                if r.returncode != 0 or not wav.is_file():
                    return dst.name, (r.stderr or r.stdout or f"rc={r.returncode}")[:180]
                encode_to_ogg(wav, dst)
                return dst.name, None
            except Exception as e:
                return dst.name, str(e)

    with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:
        futs = [ex.submit(_one, it) for it in todo]
        for fut in concurrent.futures.as_completed(futs):
            fname, err = fut.result()
            if err:
                failed += 1
                print(f"  FAILED {fname}: {err}", file=sys.stderr, flush=True)
            else:
                done += 1
                if done <= 5 or done % 100 == 0 or done + failed == len(todo):
                    el = time.time() - t0
                    rate = done / max(1.0, el) * 60.0
                    print(f"  [{done + failed}/{len(todo)}] {fname} ({el:.0f}s, {rate:.0f} lines/min)", flush=True)

    print(f"Phonon spencer complete: {done} generated, {failed} failed ({time.time() - t0:.1f}s).", flush=True)
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
