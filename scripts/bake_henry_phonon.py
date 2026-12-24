#!/usr/bin/env python3
"""Bake missing HENRY (tmck_) voice lines locally using Phonon `spencer` voice."""
from __future__ import annotations

import argparse
import concurrent.futures
import os
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from bake_voice_pak import (  # noqa: E402
    AudioCacheMeta,
    audio_fingerprint,
    encode_to_ogg,
    extract_lines,
    find_existing_audio,
    load_quest_givers,
    load_soul_meta,
    load_voice_abbrs,
    measure_mean_volume_db,
)

HENRY_TARGET_MEAN_DB = -15.5


def normalize_existing_henry(audio_dir: Path, workers: int, target_mean_db: float = HENRY_TARGET_MEAN_DB,
                             threshold_db: float = -17.0) -> int:
    files = sorted(audio_dir.glob("tmck_*.ogg"))
    print(f"Checking loudness of {len(files)} existing tmck_*.ogg clips (target={target_mean_db:.1f} dB, threshold={threshold_db:.1f} dB)...", flush=True)
    if not files:
        return 0
    t0 = time.time()
    checked = 0
    updated = 0
    skipped = 0
    failed = 0

    def _one(p: Path) -> tuple[str, str]:
        if "dance_music" in p.name:
            return "skip", p.name
        try:
            mean_db = measure_mean_volume_db(p)
            if mean_db is None or mean_db >= threshold_db:
                return "skip", p.name
            with tempfile.NamedTemporaryFile(dir=p.parent, prefix=".norm_", suffix=".ogg", delete=False) as tf:
                tmp = Path(tf.name)
            try:
                encode_to_ogg(p, tmp, target_mean_db=target_mean_db)
                os.replace(tmp, p)
                return "updated", p.name
            except Exception:
                if tmp.exists():
                    tmp.unlink()
                raise
        except Exception as e:
            return "fail", f"{p.name}: {e}"

    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as ex:
        futs = [ex.submit(_one, p) for p in files]
        for fut in concurrent.futures.as_completed(futs):
            status, msg = fut.result()
            checked += 1
            if status == "updated":
                updated += 1
            elif status == "skip":
                skipped += 1
            else:
                failed += 1
                print(f"  FAILED {msg}", file=sys.stderr, flush=True)
            if checked % 1000 == 0 or checked == len(files):
                el = time.time() - t0
                print(f"  [{checked}/{len(files)}] updated={updated} skipped={skipped} failed={failed} ({el:.1f}s)", flush=True)

    print(f"Henry loudness normalize done: {updated} updated, {skipped} already loud enough, {failed} failed ({time.time() - t0:.1f}s).", flush=True)
    return 0 if failed == 0 else 1


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--mod-dir", type=Path, required=True)
    ap.add_argument("--db", type=Path, required=True)
    ap.add_argument("--audio-dir", type=Path, required=True)
    ap.add_argument("--workers", type=int, default=8)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--string-filter", default=None,
                    help="Only generate HENRY lines whose StringName contains this substring")
    ap.add_argument("--normalize-existing", action="store_true",
                    help="Normalize existing tmck_*.ogg clips in --audio-dir to match NPC loudness")
    args = ap.parse_args()

    if args.normalize_existing:
        rc = normalize_existing_henry(args.audio_dir, args.workers)
        if rc != 0:
            return rc

    repo_root = Path(__file__).resolve().parent.parent
    app_bin = repo_root / "app" / "build" / "moonshine_app"
    data_pak = args.mod_dir / "Data" / "moonshine_names.pak"
    voice_abbrs = load_voice_abbrs(repo_root)
    soul_meta = load_soul_meta(args.db, voice_abbrs)
    quest_givers = load_quest_givers(args.db)
    lines, _ = extract_lines(data_pak, soul_meta, quest_givers)

    todo = []
    for str_name, abbr, role, text, _soul in lines:
        if role != "HENRY" or not abbr or str_name.endswith("_silent"):
            continue
        if args.string_filter and args.string_filter not in str_name:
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
    cache_meta = AudioCacheMeta(args.audio_dir)
    t0 = time.time()
    done = 0
    failed = 0

    def _one(item: tuple[str, str, str]) -> tuple[str, str | None, str]:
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
                    return dst.name, (r.stderr or r.stdout or f"rc={r.returncode}")[:180], text
                encode_to_ogg(wav, dst, target_mean_db=HENRY_TARGET_MEAN_DB)
                return dst.name, None, text
            except Exception as e:
                return dst.name, str(e), text

    with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:
        futs = [ex.submit(_one, it) for it in todo]
        for fut in concurrent.futures.as_completed(futs):
            fname, err, text = fut.result()
            if err:
                failed += 1
                print(f"  FAILED {fname}: {err}", file=sys.stderr, flush=True)
            else:
                fp = audio_fingerprint(
                    text=text, slot="spencer", voice="spencer", accent="",
                    lang="en-GB", prompt="", model="phonon-31m-en", backend="phonon_spencer",
                )
                cache_meta.record(
                    fname, fp, text=text, slot="spencer",
                    accent="", model="phonon-31m-en", backend="phonon_spencer",
                )
                done += 1
                if done <= 5 or done % 100 == 0 or done + failed == len(todo):
                    el = time.time() - t0
                    rate = done / max(1.0, el) * 60.0
                    print(f"  [{done + failed}/{len(todo)}] {fname} ({el:.0f}s, {rate:.0f} lines/min)", flush=True)

    cache_meta.save()
    print(f"Phonon spencer complete: {done} generated, {failed} failed ({time.time() - t0:.1f}s).", flush=True)
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
