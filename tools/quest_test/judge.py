#!/usr/bin/env python3
"""Judge an in-game automated quest test run: state trail, OCR, Moonshine ASR, and video muxing."""

from __future__ import annotations

import argparse
import difflib
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path
from typing import Any


STOP_WORDS = {"a", "an", "the", "to", "of", "in", "on", "at", "and", "or", "for", "is", "it"}
RAW_AT_KEY_RE = re.compile(r"(?:^|\s)@[A-Za-z_]{2,}")


def norm_text(s: str) -> str:
    s = s.lower().replace("’", "'").replace("‘", "'")
    s = re.sub(r"[^\w\s]", " ", s)
    return re.sub(r"\s+", " ", s).strip()


def compute_fuzzy_match(expected: str, observed: str) -> dict[str, float]:
    exp_n = norm_text(expected)
    obs_n = norm_text(observed)
    if not exp_n or not obs_n:
        return {"combined": 0.0, "window_ratio": 0.0, "token_recall": 0.0}

    exp_toks = exp_n.split()
    obs_toks = obs_n.split()
    content_exp = [w for w in exp_toks if w not in STOP_WORDS] or exp_toks
    obs_set = set(obs_toks)

    matched = 0
    for et in content_exp:
        if et in obs_set or any(difflib.SequenceMatcher(None, et, ot).ratio() >= 0.80 for ot in obs_toks):
            matched += 1
    token_recall = matched / len(content_exp)

    best_win = difflib.SequenceMatcher(None, exp_n, obs_n).ratio()
    wlen = len(exp_toks)
    if obs_toks:
        min_w = max(1, wlen - 3)
        max_w = min(len(obs_toks), wlen + 4)
        if len(obs_toks) < min_w:
            min_w = max_w = len(obs_toks)
        for size in range(min_w, max_w + 1):
            for i in range(0, len(obs_toks) - size + 1):
                cand = " ".join(obs_toks[i : i + size])
                r = difflib.SequenceMatcher(None, exp_n, cand).ratio()
                if r > best_win:
                    best_win = r

    combined = 0.60 * best_win + 0.40 * token_recall
    return {
        "combined": round(combined, 3),
        "window_ratio": round(best_win, 3),
        "token_recall": round(token_recall, 3),
    }


def ensure_wav_transcriber(repo_root: Path) -> Path | None:
    bin_dir = repo_root / "tools" / "quest_test" / ".bin"
    bin_dir.mkdir(parents=True, exist_ok=True)
    exe = bin_dir / "wav_transcribe"
    src = repo_root / "tools" / "quest_test" / "wav_transcribe.cpp"
    lib = repo_root / "third_party" / "moonshine-voice" / "lib" / "libmoonshine.a"
    inc = repo_root / "third_party" / "moonshine-voice" / "include"
    if not lib.is_file():
        return None
    if not exe.is_file() or src.stat().st_mtime > exe.stat().st_mtime:
        subprocess.run(
            [
                "c++", "-std=c++20", "-O2",
                "-I", str(inc),
                str(src), str(lib),
                "-framework", "Accelerate",
                "-framework", "CoreML",
                "-framework", "Foundation",
                "-Wl,-w",
                "-o", str(exe),
            ],
            check=True,
        )
    return exe


def transcribe_wav(exe: Path | None, model_dir: Path, wav_path: Path, keyterms: str) -> str:
    if exe is None or not model_dir.is_dir() or not wav_path.is_file() or wav_path.stat().st_size <= 100:
        return ""
    try:
        raw = subprocess.check_output(
            [str(exe), str(wav_path), str(model_dir), keyterms],
            text=True,
            stderr=subprocess.DEVNULL,
        )
        segs = json.loads(raw.strip() or "[]")
        return " ".join(s.get("text", "").strip() for s in segs if s.get("text", "").strip())
    except Exception:
        return ""


def find_ffmpeg() -> str | None:
    for cand in (shutil.which("ffmpeg"), "/opt/homebrew/opt/ffmpeg@7/bin/ffmpeg", "/opt/homebrew/bin/ffmpeg"):
        if cand and os.path.isfile(cand):
            return cand
    return None


def fmt_vtt_time(sec: float) -> str:
    sec = max(0.0, sec)
    hrs = int(sec // 3600)
    mins = int((sec % 3600) // 60)
    rem = sec % 60
    return f"{hrs:02d}:{mins:02d}:{rem:06.3f}"


def mux_review_video(run_dir: Path, shadowplay_mp4: Path | None) -> Path | None:
    ffmpeg = find_ffmpeg()
    if not ffmpeg:
        return None
    out_mp4 = run_dir / "review.mp4"

    if shadowplay_mp4 and shadowplay_mp4.is_file() and shadowplay_mp4.stat().st_size > 100_000:
        subprocess.run(
            [
                ffmpeg, "-y", "-i", str(shadowplay_mp4),
                "-vf", "scale=1280:-2", "-r", "30",
                "-c:v", "libx264", "-preset", "fast", "-crf", "24",
                "-c:a", "aac", "-b:a", "128k",
                "-movflags", "+faststart",
                str(out_mp4),
            ],
            check=True,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
        )
        return out_mp4

    frames_dir = run_dir / "video_frames"
    ts_file = frames_dir / "timestamps.tsv"
    audio_wav = run_dir / "full_run_audio.wav"
    jpgs = sorted(frames_dir.glob("f_*.jpg")) if frames_dir.is_dir() else []
    if not jpgs:
        return None

    # Build ffconcat manifest from exact wall-clock capture timestamps so video & audio stay in sync!
    stamps_ms: list[float] = []
    if ts_file.is_file():
        for ln in ts_file.read_text(encoding="utf-8").splitlines():
            parts = ln.split("\t")
            if len(parts) >= 2:
                try:
                    stamps_ms.append(float(parts[1]))
                except ValueError:
                    pass

    concat_txt = frames_dir / "ffconcat.txt"
    lines = ["ffconcat version 1.0"]
    for i, jpg in enumerate(jpgs):
        lines.append(f"file '{jpg.name}'")
        if i + 1 < len(stamps_ms) and i < len(stamps_ms):
            dur = max(0.04, (stamps_ms[i + 1] - stamps_ms[i]) / 1000.0)
        else:
            dur = 0.20
        lines.append(f"duration {dur:.4f}")
    lines.append(f"file '{jpgs[-1].name}'")
    concat_txt.write_text("\n".join(lines) + "\n", encoding="utf-8")

    cmd = [ffmpeg, "-y", "-f", "concat", "-safe", "0", "-i", str(concat_txt)]
    if audio_wav.is_file() and audio_wav.stat().st_size > 1000:
        cmd.extend(["-i", str(audio_wav), "-c:a", "aac", "-b:a", "128k", "-shortest"])
    cmd.extend([
        "-vf", "scale=trunc(iw/2)*2:trunc(ih/2)*2,format=yuv420p",
        "-colorspace", "bt709",
        "-color_primaries", "bt709",
        "-color_trc", "bt709",
        "-color_range", "tv",
        "-c:v", "libx264", "-preset", "fast", "-crf", "20",
        "-movflags", "+faststart",
        str(out_mp4),
    ])
    subprocess.run(cmd, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return out_mp4


def judge_run(
    repo_root: Path,
    plan_path: Path,
    report_path: Path,
    run_dir: Path,
    shadowplay_mp4: Path | None = None,
) -> dict[str, Any]:
    plan = json.loads(plan_path.read_text(encoding="utf-8"))
    report_lines = report_path.read_text(encoding="utf-8", errors="replace").splitlines() if report_path.is_file() else []
    events: list[dict[str, Any]] = []
    ev_file = run_dir / "events.jsonl"
    if ev_file.is_file():
        for ln in ev_file.read_text(encoding="utf-8", errors="replace").splitlines():
            if ln.strip():
                events.append(json.loads(ln))

    keyterms = ", ".join(plan.get("keyterms", []))
    plan_lang = plan.get("language", "English")
    stt_exe = ensure_wav_transcriber(repo_root)
    if plan_lang == "English":
        stt_model = repo_root / "models" / "stt" / "medium-streaming-en"
    else:
        lang_code_map = {
            "German": "de", "Spanish": "es", "Japanese": "ja",
            "Chineses": "zh", "Chineset": "zh", "Vietnamese": "vi",
        }
        code = lang_code_map.get(plan_lang, "")
        cand = repo_root / "models" / "stt" / f"base-{code}" if code else Path("/nonexistent")
        stt_model = cand if cand.is_dir() else Path("/nonexistent")

    failures: list[str] = []
    warnings: list[str] = []
    cheats_used: list[str] = []
    assert_results: list[str] = []
    dialog_checks: list[dict[str, Any]] = []

    # 1. Inspect runner & Lua BRIDGE probe qtest / test lines (plus raw kcd.log if copied)
    kcd_log_path = run_dir / "kcd.log"
    kcd_lines = kcd_log_path.read_text(encoding="utf-8", errors="replace").splitlines() if kcd_log_path.is_file() else []
    saw_complete = False
    seen_test_msgs: set[str] = set()
    for ln in report_lines + kcd_lines:
        if "GAME OVER: Henry died" in ln or "BugSplat reporter" in ln or "LOAD FAILED" in ln:
            failures.append(f"Engine/runner fatal: {ln.strip()}")
        if "BRIDGE auto step" in ln and "raised " in ln:
            failures.append(f"Lua exception: {ln.strip()}")
        m_test = re.search(r"BRIDGE (?:probe qtest|test) (.*)$", ln)
        if m_test:
            msg = m_test.group(1).strip()
            if msg in seen_test_msgs:
                continue
            seen_test_msgs.add(msg)
            if msg.startswith("COMPLETE "):
                saw_complete = True
            elif msg.startswith("FAIL "):
                failures.append(f"Lua test failure: {msg}")
            elif msg.startswith("WARN "):
                warnings.append(msg)
            elif msg.startswith("cheat "):
                cheats_used.append(msg)
            elif msg.startswith("assert "):
                assert_results.append(msg)
                if msg.startswith("assert FAIL"):
                    failures.append(f"Quest state assertion failed: {msg}")

    if not saw_complete:
        failures.append("Test plan did not reach COMPLETE marker")

    # 2. Check all OCR strings for raw `@` localization bugs & surface driver-detected game hangs
    for ev in events:
        if ev.get("event") == "game_hang":
            failures.append(f"Game hang detected by watchdog: {ev.get('reason')} ({ev.get('screenshot', 'no-shot')})")
        texts_to_scan: list[str] = []
        for k in ("ocr_lines", "observed_subtitles", "menu_options"):
            if isinstance(ev.get(k), list):
                texts_to_scan.extend(str(x) for x in ev[k])
        for tx in texts_to_scan:
            if RAW_AT_KEY_RE.search(tx):
                failures.append(f"Raw '@' localization key rendered on screen: {tx!r}")

    # 3. Index events by step_index for dialogue & clue aside OCR/ASR fuzzy checks
    by_step: dict[int, list[dict[str, Any]]] = {}
    for ev in events:
        if "step_index" in ev:
            by_step.setdefault(int(ev["step_index"]), []).append(ev)

    for s_idx, step in enumerate(plan.get("steps", [])):
        op = step.get("op")
        step_evs = by_step.get(s_idx, [])

        if op in ("inspect_clue", "cheat") and step.get("expected_aside_text"):
            aside_ev = next((e for e in step_evs if e.get("event") == "aside_captured"), None)
            if aside_ev:
                candidates = [step["expected_aside_text"]] + [
                    x for x in step.get("alt_aside_texts", []) if x and x != step["expected_aside_text"]
                ]
                obs_sub = " ".join(aside_ev.get("observed_subtitles", []))
                wav_p = run_dir / aside_ev.get("wav_file", "")
                obs_asr = transcribe_wav(stt_exe, stt_model, wav_p, keyterms)
                exp_txt = candidates[0]
                ocr_sc = compute_fuzzy_match(exp_txt, obs_sub)["combined"]
                asr_sc = compute_fuzzy_match(exp_txt, obs_asr)["combined"]
                for cand in candidates[1:]:
                    c_ocr = compute_fuzzy_match(cand, obs_sub)["combined"]
                    c_asr = compute_fuzzy_match(cand, obs_asr)["combined"]
                    if max(c_ocr, c_asr) > max(ocr_sc, asr_sc):
                        exp_txt, ocr_sc, asr_sc = cand, c_ocr, c_asr
                status = "PASS"
                if ocr_sc < 0.65 and asr_sc < 0.55:
                    status = "WARN"
                    warnings.append(f"Step {s_idx} clue aside low match (OCR={ocr_sc:.2f}, ASR={asr_sc:.2f})")
                dialog_checks.append({
                    "step": s_idx,
                    "kind": "clue_aside",
                    "speaker": "henry",
                    "expected": exp_txt,
                    "observed_ocr": obs_sub,
                    "observed_asr": obs_asr,
                    "ocr_score": ocr_sc,
                    "asr_score": asr_sc,
                    "status": status,
                })

        elif op == "talk_skald":
            dlg = step["dialog"]
            turns = dlg.get("turns", [])
            pre_evs = {
                int(e["turn_index"]): e
                for e in step_evs
                if e.get("event") == "dialog_pre_turn" and "turn_index" in e
            }
            final_ev = next((e for e in step_evs if e.get("event") == "dialog_final_turn"), None)

            # Segment segments:
            #   t_idx == 0 pre_turn -> opening_responses
            #   t_idx > 0  pre_turn -> turns[t_idx - 1].responses
            #   final_turn          -> turns[-1].responses
            segments: list[tuple[str, list[dict[str, Any]], dict[str, Any] | None]] = []
            if dlg.get("opening_responses"):
                segments.append(("opening", dlg["opening_responses"], pre_evs.get(0)))
            for t_i, t_obj in enumerate(turns):
                pre_t = pre_evs.get(t_i)
                if pre_t and pre_t.get("status") == "menu_timeout":
                    failures.append(f"Step {s_idx} turn {t_i} ({t_obj['sequence']!r}) dialogue choice menu timed out")
                ev_for_resps = pre_evs.get(t_i + 1) if (t_i + 1 < len(turns)) else final_ev
                segments.append((t_obj["sequence"], t_obj.get("responses", []), ev_for_resps))

            for seg_name, exp_resps, seg_ev in segments:
                if not exp_resps:
                    continue
                if seg_ev is None:
                    warnings.append(f"Step {s_idx} missing capture event for segment {seg_name!r}")
                    continue
                obs_sub = " ".join(seg_ev.get("observed_subtitles", []))
                wav_name = seg_ev.get("wav_file", "")
                wav_meta = seg_ev.get("wav_meta", {})
                obs_asr = transcribe_wav(stt_exe, stt_model, run_dir / wav_name, keyterms)
                peak = float(wav_meta.get("peak", 0.0) or 0.0)

                for r in exp_resps:
                    exp_line = r["text"]
                    ocr_m = compute_fuzzy_match(exp_line, obs_sub)
                    asr_m = compute_fuzzy_match(exp_line, obs_asr)
                    ocr_sc = ocr_m["combined"]
                    asr_sc = asr_m["combined"]
                    for alt_line in r.get("alt_texts", []):
                        a_ocr = compute_fuzzy_match(alt_line, obs_sub)["combined"]
                        a_asr = compute_fuzzy_match(alt_line, obs_asr)["combined"]
                        if max(a_ocr, a_asr) > max(ocr_sc, asr_sc):
                            exp_line, ocr_sc, asr_sc = alt_line, a_ocr, a_asr
                    status = "PASS"
                    if peak < 0.004:
                        status = "FAIL"
                        failures.append(
                            f"Step {s_idx} ({seg_name}) SILENT AUDIO (peak={peak:.4f}) on {r['string_name']!r}"
                        )
                    elif ocr_sc < 0.65 and asr_sc < 0.55:
                        status = "FAIL"
                        failures.append(
                            f"Step {s_idx} ({seg_name}) OCR={ocr_sc:.2f} & ASR={asr_sc:.2f} both below threshold for: {exp_line[:70]!r}"
                        )
                    elif max(ocr_sc, asr_sc) < 0.80 or min(ocr_sc, asr_sc) < 0.58:
                        status = "WARN"
                        warnings.append(
                            f"Step {s_idx} ({seg_name}) fuzzy drift OCR={ocr_sc:.2f} ASR={asr_sc:.2f} on {r['string_name']!r}"
                        )

                    dialog_checks.append({
                        "step": s_idx,
                        "segment": seg_name,
                        "speaker": r["role"],
                        "string_name": r["string_name"],
                        "expected": exp_line,
                        "observed_ocr": obs_sub,
                        "observed_asr": obs_asr,
                        "audio_peak": peak,
                        "ocr_score": ocr_sc,
                        "asr_score": asr_sc,
                        "status": status,
                    })

    # 4. Mux review video + WebVTT chapter sidecar if frames/ShadowPlay exist
    review_mp4 = mux_review_video(run_dir, shadowplay_mp4)
    vtt_path = None
    if review_mp4 and review_mp4.is_file():
        vtt_path = run_dir / "review.vtt"
        vtt_lines = ["WEBVTT", ""]
        # Anchor video t=0 at first event timestamp
        t0 = events[0]["t_sec"] if events else 0.0
        for i, ev in enumerate(events):
            st = max(0.0, float(ev.get("t_sec", t0)) - t0)
            et = max(st + 2.5, float(events[i + 1].get("t_sec", st + 3.0)) - t0) if i + 1 < len(events) else st + 4.0
            ev_kind = ev.get("event", "")
            s_i = ev.get("step_index", -1)
            lbl = f"Step {s_i}: {ev_kind}"
            if ev_kind == "dialog_pre_turn":
                lbl = f"[Dialog s{s_i}/t{ev.get('turn_index')}] Pick: {ev.get('wanted_prompt', '')[:60]}"
            elif ev_kind == "aside_captured":
                lbl = f"[Clue Aside s{s_i}] {' '.join(ev.get('observed_subtitles', []))[:70]}"
            vtt_lines.append(f"{fmt_vtt_time(st)} --> {fmt_vtt_time(et)}")
            vtt_lines.append(lbl)
            vtt_lines.append("")
        vtt_path.write_text("\n".join(vtt_lines), encoding="utf-8")

    passed = len(failures) == 0
    verdict = {
        "verdict": "PASS" if passed else "FAIL",
        "title": plan.get("title"),
        "primary_quest_id": plan.get("primary_quest_id"),
        "path": plan.get("path"),
        "assertions": assert_results,
        "cheats_used": cheats_used,
        "dialog_lines_checked": len(dialog_checks),
        "warnings_count": len(warnings),
        "failures_count": len(failures),
        "failures": failures,
        "warnings": warnings,
        "review_video": str(review_mp4) if review_mp4 else None,
        "review_vtt": str(vtt_path) if vtt_path else None,
        "dialog_checks": dialog_checks,
    }
    (run_dir / "verdict.json").write_text(json.dumps(verdict, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")

    # Write human-readable Markdown summary report
    md = [
        f"# Quest Test Report: {plan.get('title')} (`{plan.get('path')}`)",
        "",
        f"- **Verdict**: **{verdict['verdict']}** ({len(dialog_checks)} spoken lines checked, "
        f"{len(failures)} failures, {len(warnings)} warnings)",
        f"- **Quest IDs**: `{', '.join(plan.get('quest_ids', []))}`",
    ]
    if review_mp4:
        md.append(f"- **Review Video**: `{review_mp4}` ({review_mp4.stat().st_size / (1024*1024):.1f} MB)")
    if cheats_used:
        md.append(f"- **Sanctioned Cheats Used ({len(cheats_used)})**:")
        for c in cheats_used:
            md.append(f"  - `{c}`")
    if failures:
        md.append("\n## Failures")
        for f in failures:
            md.append(f"- ❌ {f}")
    if warnings:
        md.append("\n## Warnings")
        for w in warnings:
            md.append(f"- ⚠️ {w}")

    md.append("\n## Dialogue & Self-Talk OCR / ASR Verification")
    md.append("| Step | Segment | Speaker | OCR Score | ASR Score | Status | Expected vs ASR Transcript |")
    md.append("|---:|---|---|---:|---:|---|---|")
    for dc in dialog_checks:
        exp_short = dc["expected"][:65] + ("..." if len(dc["expected"]) > 65 else "")
        asr_short = dc["observed_asr"][:65] + ("..." if len(dc["observed_asr"]) > 65 else "")
        md.append(
            f"| {dc.get('step')} | `{dc.get('segment', dc.get('kind', ''))}` | `{dc.get('speaker')}` | "
            f"{dc['ocr_score']:.2f} | {dc['asr_score']:.2f} | **{dc['status']}** | "
            f"**Exp:** {exp_short}<br>**ASR:** {asr_short} |"
        )

    (run_dir / "report.md").write_text("\n".join(md) + "\n", encoding="utf-8")
    return verdict


def main() -> None:
    here = Path(__file__).resolve().parents[2]
    ap = argparse.ArgumentParser(description="Judge an in-game quest test run.")
    ap.add_argument("--plan", type=Path, required=True)
    ap.add_argument("--report", type=Path, required=True)
    ap.add_argument("--run-dir", type=Path, required=True)
    ap.add_argument("--shadowplay-mp4", type=Path, default=None)
    args = ap.parse_args()

    v = judge_run(here, args.plan, args.report, args.run_dir, args.shadowplay_mp4)
    print(f"=== VERDICT: {v['verdict']} ({v['title']} [{v['path']}]) ===")
    print(f"  Spoken lines checked : {v['dialog_lines_checked']}")
    print(f"  Assertions           : {len(v['assertions'])}")
    print(f"  Sanctioned cheats    : {len(v['cheats_used'])}")
    if v["review_video"]:
        print(f"  Review video         : {v['review_video']}")
    print(f"  Report               : {args.run_dir / 'report.md'}")
    for f in v["failures"]:
        print(f"  FAIL: {f}")
    for w in v["warnings"][:10]:
        print(f"  WARN: {w}")
    sys.exit(0 if v["verdict"] == "PASS" else 1)


if __name__ == "__main__":
    main()
