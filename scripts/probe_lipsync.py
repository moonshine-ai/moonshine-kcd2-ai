#!/usr/bin/env python3
"""Reusable Tier 1 lip-sync verification probe.

Runs the real emitted `moonshine_names.lua` inside LuaJIT (`mod/harness/engine.lua`),
records every layer-13 `StartAnimation` / `StopAnimation` call on the speaker entity
over the full duration of each baked `.ogg` line, and scores the resulting per-100ms
mouth-opening track (from `data/kcd2/voices/facials.txt`, modeling CryEngine's
non-looping same-clip no-op rule) against the actual 100ms PCM RMS of the `.ogg`!

Usage:
    python3 scripts/probe_lipsync.py --mod-dir /tmp/moonshine_names_out
    python3 scripts/probe_lipsync.py --mod-dir /tmp/moonshine_names_out --keys f26563c14f8a_holder_refuse
"""

from __future__ import annotations

import argparse
import json
import math
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path

DEFAULT_TEST_CASES = [
    ("female", "kkut_woman_11", "moonshine_names_q_f26563c14f8a_holder_refuse"),
    ("female", "kkut_woman_11", "moonshine_names_q_f26563c14f8a_holder_confront_yes"),
    ("male", "kkut_man_15", "moonshine_names_q_f26563c14f8a_gv_offer"),
    ("male", "kkut_additive_man_214", "moonshine_names_q_8128f3728506_holder_confront_yes"),
    ("henry", "", "moonshine_names_q_f26563c14f8a_holder_confront"),
]


def find_ffmpeg() -> str:
    found = shutil.which("ffmpeg")
    if found:
        return found
    for cand in ("/opt/homebrew/opt/ffmpeg@7/bin/ffmpeg", "/opt/homebrew/bin/ffmpeg", "/usr/local/bin/ffmpeg"):
        if Path(cand).is_file():
            return cand
    return "ffmpeg"


def load_facials(path: Path) -> dict[str, tuple[float, list[int]]]:
    """Return clip_stem -> (seconds, [mouth_digit_per_100ms])."""
    out: dict[str, tuple[float, list[int]]] = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        if not line or line.startswith("#"):
            continue
        parts = line.split()
        if len(parts) >= 4:
            out[parts[1]] = (float(parts[2]), [int(c) for c in parts[3]])
    return out


def audio_rms_100ms(ogg_bytes: bytes) -> list[float]:
    """Decode Ogg bytes to 8 kHz mono PCM and return RMS per 100ms bucket."""
    with tempfile.NamedTemporaryFile(suffix=".ogg", delete=False) as tf:
        tf.write(ogg_bytes)
        tmp = Path(tf.name)
    try:
        raw = subprocess.check_output(
            [find_ffmpeg(), "-v", "error", "-i", str(tmp), "-ac", "1", "-ar", "8000", "-f", "s16le", "-"],
            stderr=subprocess.DEVNULL,
        )
    finally:
        tmp.unlink(missing_ok=True)
    n = len(raw) // 2
    samples = struct.unpack(f"<{n}h", raw[: n * 2])
    win = 800  # 100ms @ 8 kHz
    return [
        math.sqrt(sum(s * s for s in samples[i : i + win]) / max(1, len(samples[i : i + win])))
        for i in range(0, len(samples), win)
    ]


def run_lua_trace(lua_path: Path, manifest_txt: str, who: str, soul: str, key: str, dur_sec: float) -> list[dict]:
    """Run emitted moonshine_names.lua in LuaJIT and capture layer-13 anim events."""
    runner = f"""
local E = dofile("mod/harness/engine.lua")
local M = E.boot({json.dumps(str(lua_path))})
E.arrive()
E.appUp = false
M.RefreshAppAlive(true)
M.lipsync = false
M.mode = "caption"
E.dialog.open = true
E.files["Localization/moonshine_baked_voice.txt"] = {json.dumps(manifest_txt)}
M.bakedVoiceLoaded = false
M.bakedVoice = {{}}
M.bakedVoiceDur = {{}}
M.bakedVoiceEnv = {{}}

local who = {json.dumps(who)}
local soul = {json.dumps(soul)}
local key = {json.dumps(key)}
local ent = (who == "henry") and player or E.soul(soul)

local events = {{}}
local origStart = ent.StartAnimation
ent.StartAnimation = function(self, slot, clip, layer, blend, speed, loop)
    if layer == M.lipLayer then
        events[#events + 1] = string.format("START\\t%.3f\\t%s\\t%s", M.Now(), tostring(clip), tostring(loop))
    end
    return origStart(self, slot, clip, layer, blend, speed, loop)
end
local origStop = ent.StopAnimation
ent.StopAnimation = function(self, slot, layer)
    if layer == M.lipLayer then
        events[#events + 1] = string.format("STOP\\t%.3f", M.Now())
    end
    return origStop(self, slot, layer)
end

M.Voice(who, string.rep("word ", 40), soul ~= "" and soul or nil, nil, key)
local totalMs = math.ceil(({dur_sec:.3f} + 1.0) * 1000)
local step = 50
for t = 0, totalMs, step do
    E.advance(step)
end
for _, ev in ipairs(events) do print(ev) end
"""
    out = subprocess.check_output(["luajit", "-e", runner], stderr=subprocess.STDOUT).decode("utf-8")
    events: list[dict] = []
    for line in out.splitlines():
        parts = line.split("\t")
        if parts[0] == "START" and len(parts) >= 4:
            events.append({"kind": "START", "t": float(parts[1]), "clip": parts[2], "loop": parts[3] == "true"})
        elif parts[0] == "STOP" and len(parts) >= 2:
            events.append({"kind": "STOP", "t": float(parts[1])})
    return events


def pearson_r(xs: list[float], ys: list[float]) -> float:
    n = min(len(xs), len(ys))
    if n < 5:
        return 0.0
    xs, ys = xs[:n], ys[:n]
    mx = sum(xs) / n
    my = sum(ys) / n
    vx = sum((x - mx) ** 2 for x in xs)
    vy = sum((y - my) ** 2 for y in ys)
    if vx <= 1e-9 or vy <= 1e-9:
        return 0.0
    return sum((x - mx) * (y - my) for x, y in zip(xs, ys)) / math.sqrt(vx * vy)


def evaluate_line(
    events: list[dict],
    rms_100ms: list[float],
    facials: dict[str, tuple[float, list[int]]],
    speech_rms: float = 400.0,
) -> dict:
    """Simulate CryEngine layer-13 playback at 100ms resolution and score against audio RMS."""
    n_frames = len(rms_100ms)
    # Normalize event timestamps relative to first START (t=0 of Voice call)
    t0 = events[0]["t"] if events else 0.0
    ev_idx = 0
    active_clip: str | None = None
    active_start: float = 0.0
    active_loop: bool = False
    repeated_clip_stalls = 0
    unknown_clips: set[str] = set()

    mouth = [0] * n_frames
    for f in range(n_frames):
        t = f * 0.1
        while ev_idx < len(events) and (events[ev_idx]["t"] - t0) <= t + 1e-6:
            ev = events[ev_idx]
            ev_idx += 1
            if ev["kind"] == "STOP":
                active_clip = None
            elif ev["kind"] == "START":
                clip = ev["clip"]
                if clip == active_clip and not ev["loop"]:
                    # CryEngine non-looping same-clip no-op: does NOT restart!
                    repeated_clip_stalls += 1
                else:
                    active_clip = clip
                    active_start = ev["t"] - t0
                    active_loop = ev["loop"]
        if active_clip is not None:
            info = facials.get(active_clip)
            if info is None:
                unknown_clips.add(active_clip)
            else:
                dur, track = info
                age = max(0.0, t - active_start)
                if active_loop and dur > 0:
                    age = age % dur
                fi = int(age * 10.0)
                if fi < len(track):
                    mouth[f] = track[fi]
                else:
                    # Non-looping clip finished: holds last frame (usually 0 / frozen)
                    mouth[f] = 0

    speech_frames = [r >= speech_rms for r in rms_100ms]
    total_speech = sum(1 for s in speech_frames if s)
    # Calibrated against live 30 Hz FA_POSE bone measurements on wl1: facials.txt digit <= 2
    # corresponds to ~0.20 (visually closed), while >= 3 corresponds to clearly open talking lips.
    covered = sum(1 for s, m in zip(speech_frames, mouth) if s and m >= 3)
    coverage_pct = (100.0 * covered / total_speech) if total_speech else 100.0

    # Longest consecutive stretch where audio is speaking but mouth <= 2 (visually closed)
    max_gap = 0
    cur_gap = 0
    gap_at_sec = 0.0
    for f, (s, m) in enumerate(zip(speech_frames, mouth)):
        if s and m <= 2:
            cur_gap += 1
            if cur_gap > max_gap:
                max_gap = cur_gap
                gap_at_sec = (f - cur_gap + 1) * 0.1
        else:
            cur_gap = 0

    # Tail unmoving: from last frame with mouth >= 3 to last speech frame
    last_speech = max((f for f, s in enumerate(speech_frames) if s), default=-1)
    last_mouth = max((f for f, m in enumerate(mouth) if m >= 3), default=-1)
    tail_unmoving_ms = max(0, (last_speech - last_mouth) * 100) if last_speech >= 0 else 0

    aud_log = [math.log1p(r) for r in rms_100ms]
    mth_f = [float(m) for m in mouth]
    r0 = pearson_r(aud_log, mth_f)
    sp_m = [m for s, m in zip(speech_frames, mth_f) if s]
    si_m = [m for s, m in zip(speech_frames, mth_f) if not s]
    mean_sp = (sum(sp_m) / len(sp_m)) if sp_m else 0.0
    mean_si = (sum(si_m) / len(si_m)) if si_m else 0.0

    ok = (
        repeated_clip_stalls == 0
        and not unknown_clips
        and max_gap * 100 <= 600
        and tail_unmoving_ms <= 500
        and coverage_pct >= 80.0
    )
    return {
        "ok": ok,
        "duration_s": round(n_frames * 0.1, 2),
        "speech_coverage_pct": round(coverage_pct, 1),
        "max_closed_gap_ms": max_gap * 100,
        "max_gap_at_s": round(gap_at_sec, 1),
        "tail_unmoving_ms": tail_unmoving_ms,
        "repeated_clip_stalls": repeated_clip_stalls,
        "unknown_clips": sorted(unknown_clips),
        "r0": round(r0, 3),
        "mean_speech": round(mean_sp, 2),
        "mean_silence": round(mean_si, 2),
    }


RE_PROBE = re.compile(
    r"BRIDGE lipprobe key=(\S+) who=(\S+) ent=(\S+) twin=(\S+) dur=([\d.]+) samples=(\S+)"
)
RE_PROBE_CLIP = re.compile(
    r"BRIDGE lipprobe_clip key=(\S+) t=([\d.]+) ent=(\S+) twin=(\S+) clip=(\S+) took=(\S+)"
)


def audio_rms_step(ogg_bytes: bytes, step_sec: float = 0.1) -> list[float]:
    """Decode Ogg bytes to 8 kHz mono PCM and return RMS per step_sec bucket."""
    with tempfile.NamedTemporaryFile(suffix=".ogg", delete=False) as tf:
        tf.write(ogg_bytes)
        tmp = Path(tf.name)
    try:
        raw = subprocess.check_output(
            [find_ffmpeg(), "-v", "error", "-i", str(tmp), "-ac", "1", "-ar", "8000", "-f", "s16le", "-"],
            stderr=subprocess.DEVNULL,
        )
    finally:
        tmp.unlink(missing_ok=True)
    n = len(raw) // 2
    samples = struct.unpack(f"<{n}h", raw[: n * 2])
    win = max(1, int(8000 * step_sec))
    return [
        math.sqrt(sum(s * s for s in samples[i : i + win]) / max(1, len(samples[i : i + win])))
        for i in range(0, len(samples), win)
    ]


def analyze_live_log(log_text: str, voice_pak: Path, key_filter: list[str] | None = None) -> int:
    """Compare 30 Hz in-game FA_POSE mouth-openness traces from kcd.log against real .ogg audio."""
    traces: dict[str, dict] = {}
    order: list[str] = []
    for line in log_text.splitlines():
        mc = RE_PROBE_CLIP.search(line)
        if mc:
            key, t_s, ent, twin, clip, took = mc.groups()
            rec = traces.setdefault(key, {"who": "", "ent": ent, "twin": twin, "dur": 0.0, "samples": [], "clips": []})
            if key not in order:
                order.append(key)
            rec["clips"].append((float(t_s), clip, took == "true", ent, twin))
            continue
        mp = RE_PROBE.search(line)
        if mp:
            key, who, ent, twin, dur_s, samples_s = mp.groups()
            rec = traces.setdefault(key, {"who": who, "ent": ent, "twin": twin, "dur": float(dur_s), "samples": [], "clips": []})
            if key not in order:
                order.append(key)
            rec["who"] = who
            rec["ent"] = ent
            rec["twin"] = twin
            rec["dur"] = float(dur_s)
            for pair in samples_s.split(","):
                if ":" in pair:
                    ts, vs = pair.split(":", 1)
                    if "/" in vs:
                        parts_v = vs.split("/")
                        jv = float(parts_v[0])
                        rv = float(parts_v[1]) if len(parts_v) > 1 else -1.0
                        wv = float(parts_v[2]) if len(parts_v) > 2 else -1.0
                        rec["samples"].append((float(ts), jv, rv, wv))
                    else:
                        rec["samples"].append((float(ts), float(vs), -1.0, -1.0))

    if not order:
        print("No BRIDGE lipprobe traces found in log.")
        return 1

    any_fail = False
    with zipfile.ZipFile(voice_pak) as vzf:
        pak_names = vzf.namelist()
        for key in order:
            if key_filter and not any(k in key for k in key_filter):
                continue
            rec = traces[key]
            samples = sorted(rec["samples"])
            refused = [c for c in rec["clips"] if not c[2]]
            valid_vals = [v for _, v, _, _ in samples if v >= 0.0]
            round_vals = [rv for _, _, rv, _ in samples if rv >= 0.0]
            wide_vals = [wv for _, _, _, wv in samples if wv >= 0.0]
            if not valid_vals:
                print(
                    f"WARN  {key:52s}  ent={rec['ent']} twin={rec['twin']}  "
                    f"NO BONE DATA (samples={len(samples)}, refused={len(refused)})"
                )
                for tc, cl, okc, en, tw in refused[:5]:
                    print(f"        REFUSED @{tc:.2f}s clip={cl} ent={en} twin={tw}")
                any_fail = True
                continue

            # Bin measured 30 Hz bone values into 100ms buckets (max per 100ms) AND compute 30 Hz correlation
            match = next((n for n in pak_names if n.endswith(f"_{key}.ogg")), None)
            ogg_bytes = vzf.read(match) if match else b""
            rms = audio_rms_step(ogg_bytes, 0.1) if ogg_bytes else []
            rms30 = audio_rms_step(ogg_bytes, 1.0 / 30.0) if ogg_bytes else []
            n_bins = max(len(rms), int(math.ceil(max(t for t, *_ in samples) * 10.0)) + 1)
            bin_open = [-1.0] * n_bins
            for t, v, _, _ in samples:
                bi = int(t * 10.0)
                if 0 <= bi < n_bins and v > bin_open[bi]:
                    bin_open[bi] = v

            # 30 Hz Pearson correlation & lag between jaw openness and audio log-RMS
            r0, best_r, best_lag_ms, mean_sp, mean_si = 0.0, 0.0, 0, 0.0, 0.0
            if rms30 and len(samples) >= 15:
                aud30 = [math.log1p(r) for r in rms30]
                mth30 = [0.0] * len(aud30)
                j = 0
                for i in range(len(aud30)):
                    t = i / 30.0
                    while j + 1 < len(samples) and samples[j + 1][0] <= t:
                        j += 1
                    mth30[i] = max(0.0, samples[j][1])
                r0 = pearson_r(aud30, mth30)
                best_r, best_lag = -2.0, 0
                for lag in range(-15, 16):
                    rr = pearson_r(aud30[: len(aud30) - lag], mth30[lag:]) if lag >= 0 else pearson_r(aud30[-lag:], mth30[: len(mth30) + lag])
                    if rr > best_r:
                        best_r, best_lag = rr, lag
                best_lag_ms = int(round(best_lag * 33.3))
                sp_v = [m for r, m in zip(rms30, mth30) if r >= 400.0]
                si_v = [m for r, m in zip(rms30, mth30) if r < 250.0]
                mean_sp = (sum(sp_v) / len(sp_v)) if sp_v else 0.0
                mean_si = (sum(si_v) / len(si_v)) if si_v else 0.0

            # Adaptive open threshold: baseline (10th percentile) + 20% of dynamic range (min 0.02)
            sv = sorted(valid_vals)
            p10 = sv[int(len(sv) * 0.10)]
            p90 = sv[int(len(sv) * 0.90)]
            thresh = p10 + max(0.02, (p90 - p10) * 0.20)
            speech = [r >= 400.0 for r in rms] if rms else [True] * n_bins
            n_cmp = min(len(speech), len(bin_open))
            tot_sp = sum(1 for i in range(n_cmp) if speech[i] and bin_open[i] >= 0)
            cov = sum(1 for i in range(n_cmp) if speech[i] and bin_open[i] >= thresh)
            cov_pct = (100.0 * cov / tot_sp) if tot_sp else 0.0

            max_gap = 0
            cur_gap = 0
            gap_at = 0.0
            for i in range(n_cmp):
                if speech[i] and 0 <= bin_open[i] < thresh:
                    cur_gap += 1
                    if cur_gap > max_gap:
                        max_gap = cur_gap
                        gap_at = (i - cur_gap + 1) * 0.1
                else:
                    cur_gap = 0

            hz = len(samples) / max(0.1, samples[-1][0] - samples[0][0]) if len(samples) > 1 else 0.0
            ok = len(refused) == 0 and (p90 - p10) >= 0.02 and max_gap * 100 <= 600 and cov_pct >= 75.0
            if not ok:
                any_fail = True
            status = "PASS" if ok else "FAIL"
            shape_str = ""
            if round_vals and wide_vals:
                sr, sw = sorted(round_vals), sorted(wide_vals)
                snaps = sum(
                    1
                    for i in range(1, len(samples))
                    if max(
                        abs(samples[i][1] - samples[i - 1][1]),
                        abs(samples[i][2] - samples[i - 1][2]),
                        abs(samples[i][3] - samples[i - 1][3]),
                    )
                    >= 0.15
                )
                shape_str = f"  round=[{sr[0]:.2f}..{sr[-1]:.2f}] wide=[{sw[0]:.2f}..{sw[-1]:.2f}] snaps={snaps}"
            print(
                f"{status}  {key:46s}  {hz:4.1f}Hz  jaw=[{p10:.2f}..{p90:.2f}]  "
                f"cov={cov_pct:5.1f}%  gap={max_gap*100:3d}ms  "
                f"r@0={r0:+.2f} (best={best_r:+.2f}@{best_lag_ms:+d}ms)  sp/si={mean_sp:.2f}/{mean_si:.2f}"
                f"{shape_str}  ref={len(refused)}"
            )
            if not ok:
                for tc, cl, okc, en, tw in refused[:5]:
                    print(f"        REFUSED @{tc:.2f}s clip={cl} ent={en} twin={tw}")
                # Compact 100ms timeline: '#' = audio speech, '.' = audio silence; 'O' = mouth open, '_' = closed
                aud_str = "".join("#" if speech[i] else "." for i in range(n_cmp))
                mth_str = "".join("O" if bin_open[i] >= thresh else ("_" if bin_open[i] >= 0 else "?") for i in range(n_cmp))
                print(f"        AUD: {aud_str[:120]}")
                print(f"        MTH: {mth_str[:120]}")
    return 1 if any_fail else 0


def main() -> int:
    ap = argparse.ArgumentParser(description="Verify Tier 1 lip-sync against real audio & facials.txt or live kcd.log.")
    ap.add_argument("--mod-dir", type=Path, default=Path("/tmp/moonshine_names_out"))
    ap.add_argument("--facials", type=Path, default=Path("data/kcd2/voices/facials.txt"))
    ap.add_argument("--keys", nargs="*", default=None, help="Optional substring filter on StringName")
    ap.add_argument("--from-log", type=Path, default=None, help="Analyze 30 Hz BRIDGE lipprobe traces from a kcd.log file")
    ap.add_argument("--from-wl1", action="store_true", help="Fetch kcd.log from wl1 and analyze live 30 Hz lipprobe traces")
    args = ap.parse_args()

    data_pak = args.mod_dir / "Data" / "moonshine_names.pak"
    voice_pak = args.mod_dir / "Localization" / "English.pak"
    if not data_pak.is_file() or not voice_pak.is_file():
        raise SystemExit(f"Missing {data_pak} or {voice_pak}")

    if args.from_wl1:
        ps = '$log="C:\\Program Files (x86)\\Steam\\steamapps\\common\\KingdomComeDeliverance2\\kcd.log"; Select-String -Path $log -Pattern "BRIDGE lipprobe" | ForEach-Object { $_.Line }'
        log_text = subprocess.check_output(["scripts/ps_stdin.sh", "wl1"], input=ps.encode("utf-8")).decode("utf-8", errors="replace")
        return analyze_live_log(log_text, voice_pak, args.keys)
    if args.from_log is not None:
        return analyze_live_log(args.from_log.read_text(encoding="utf-8", errors="replace"), voice_pak, args.keys)

    facials = load_facials(args.facials)
    with zipfile.ZipFile(data_pak) as dzf:
        lua_src = dzf.read("Scripts/mods/moonshine_names.lua")
        manifest_txt = dzf.read("Localization/moonshine_baked_voice.txt").decode("utf-8")

    with tempfile.NamedTemporaryFile(suffix=".lua", delete=False) as tf:
        tf.write(lua_src)
        lua_path = Path(tf.name)

    any_fail = False
    try:
        with zipfile.ZipFile(voice_pak) as vzf:
            pak_names = vzf.namelist()
            for who, soul, key in DEFAULT_TEST_CASES:
                if args.keys and not any(k in key for k in args.keys):
                    continue
                match = next((n for n in pak_names if n.endswith(f"_{key}.ogg")), None)
                if match is None:
                    print(f"SKIP  {key} (not found in English.pak)")
                    continue
                ogg_bytes = vzf.read(match)
                rms = audio_rms_100ms(ogg_bytes)
                events = run_lua_trace(lua_path, manifest_txt, who, soul, key, len(rms) * 0.1)
                res = evaluate_line(events, rms, facials)
                status = "PASS" if res["ok"] else "FAIL"
                if not res["ok"]:
                    any_fail = True
                print(
                    f"{status}  {key:46s}  dur={res['duration_s']:5.1f}s  "
                    f"cov={res['speech_coverage_pct']:5.1f}%  "
                    f"gap={res['max_closed_gap_ms']:3d}ms  "
                    f"r@0={res['r0']:+.3f}  sp/si={res['mean_speech']:.1f}/{res['mean_silence']:.1f}  "
                    f"stalls={res['repeated_clip_stalls']}"
                )
    finally:
        lua_path.unlink(missing_ok=True)

    return 1 if any_fail else 0


if __name__ == "__main__":
    raise SystemExit(main())
