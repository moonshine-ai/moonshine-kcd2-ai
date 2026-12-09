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

Can also pre-generate missing lines via Google Cloud Gemini TTS (`gemini-2.5-flash-tts`
or `gemini-2.5-pro-tts`) using the same deterministic 12-voice casting pools as
`app/src/voice.cpp` (`Sadachbia` for Henry with subtle West Country / resigned delivery,
plus 5 male and 6 female working-class English NPC voices), and export clean ~10 s
reference `.wav` clips (`--export-phonon-refs`) for cloning those exact 12 voices into
Phonon (`models/phonon/voices/<slot>.safetensors`).

Usage:
    scripts/bake_voice_pak.py --mod-dir /tmp/moonshine_names_out --db data/kcd2/npcs.sqlite --report
    scripts/bake_voice_pak.py --mod-dir /tmp/moonshine_names_out --db data/kcd2/npcs.sqlite \\
        --audio-dir /path/to/audio_files
    scripts/bake_voice_pak.py --mod-dir /tmp/moonshine_names_out --db data/kcd2/npcs.sqlite \\
        --audio-dir build/gemini_voice_cache --generate-gemini --limit 10 --no-pack
    scripts/bake_voice_pak.py --export-phonon-refs build/phonon_voice_refs
"""

from __future__ import annotations

import argparse
import base64
import concurrent.futures
import html
import json
import math
import os
import re
import shutil
import sqlite3
import struct
import subprocess
import sys
import tempfile
import threading
import time
import urllib.error
import urllib.parse
import urllib.request
import wave
import zipfile
from pathlib import Path

HENRY_ABBR = "tmck"
HENRY_SLOT = "spencer"
CLOUD_TTS_URL = "https://texttospeech.googleapis.com/v1/text:synthesize"

RE_ACTOR_VOICE = re.compile(r'\{\s*(\d+)\s*,\s*"([^"]+)"\s*\}')
RE_STORM_ROLE = re.compile(
    r'<hasName\s+name="([^"]+)"\s*/>\s*</selectors>\s*<operations>\s*<addRole\s+name="([^"]+)"',
    re.DOTALL,
)
RE_RESPONSE = re.compile(
    r'<Response\s+Role="([^"]+)"(?![^>]*/>)[^>]*>(.*?)</Response>',
    re.DOTALL,
)
RE_TEXT = re.compile(r'<Text\s+[^>]*StringName="([^"]+)"[^>]*Text="([^"]+)"')

# Exact same 12-slot FNV-1a voice pools as app/src/voice.cpp so pre-generated Tier 1
# audio and live Tier 2 Phonon voices stay 1:1 per NPC soul.
MEN_POOLS: dict[str, tuple[str, ...]] = {
    "young": ("alfie", "toby"),
    "adult": ("toby", "edwin", "hugh", "teddy"),
    "middle-aged": ("hugh", "edwin", "teddy"),
    "elderly": ("teddy", "hugh"),
    "": ("toby", "alfie", "edwin", "hugh", "teddy"),
}

WOMEN_POOLS: dict[str, tuple[str, ...]] = {
    "young": ("freya", "elodie-rose", "lottie"),
    "adult": ("maeve", "pippa", "imogen", "lottie"),
    "middle-aged": ("maeve", "imogen", "pippa"),
    "elderly": ("imogen", "maeve"),
    "": ("maeve", "freya", "pippa", "elodie-rose", "imogen", "lottie"),
}

HENRY_PROMPT = (
    "Everyday unscripted face-to-face conversation outdoors between two ordinary men. "
    "You are a young man in your early-to-mid twenties with a plain, ordinary English accent — "
    "only the faintest, barely noticeable rural West Country warmth, mostly neutral working-class "
    "southern English. Your delivery is low-key, flat, dry, and slightly resigned — like someone "
    "who has had a long day and is just getting through another errand without raising your voice "
    "or putting on a performance. Understated, matter-of-fact, slightly deadpan, natural uneven rhythm."
)

NPC_BASE_PROMPT = (
    "Everyday unscripted face-to-face conversation outdoors with someone standing right in front of you. "
    "Plain working-class English accent. Natural, slightly clipped, unpolished everyday cadence — "
    "like someone interrupted mid-chore, with uneven rhythm and zero theatrical or audiobook delivery."
)

# Maps each Phonon slot name -> (Gemini prebuilt voice name, style prompt).
GEMINI_VOICE_CAST: dict[str, tuple[str, str]] = {
    HENRY_SLOT: ("Sadachbia", HENRY_PROMPT),
    # Men
    "alfie": ("Puck", NPC_BASE_PROMPT + " Young man in his early twenties, quick and informal."),
    "toby": ("Achird", NPC_BASE_PROMPT + " Ordinary adult working man in his thirties, plain and direct."),
    "edwin": ("Orus", NPC_BASE_PROMPT + " Steady, blunt middle-aged man, firm and matter-of-fact."),
    "hugh": ("Umbriel", NPC_BASE_PROMPT + " Tired, weathered older working man, low-key and slightly impatient."),
    "teddy": ("Fenrir", NPC_BASE_PROMPT + " Rough, gravelly older man, curt and unsentimental."),
    # Women
    "freya": ("Zephyr", NPC_BASE_PROMPT + " Young working-class English woman in her twenties, casual and direct."),
    "elodie-rose": ("Aoede", NPC_BASE_PROMPT + " Sharp, practical young working-class English woman."),
    "lottie": ("Leda", NPC_BASE_PROMPT + " Grounded adult working-class English woman, warm but unsentimental."),
    "maeve": ("Kore", NPC_BASE_PROMPT + " Plain, steady adult English woman, matter-of-fact and conversational."),
    "pippa": ("Callirrhoe", NPC_BASE_PROMPT + " Everyday conversational adult English woman, relaxed and candid."),
    "imogen": ("Despina", NPC_BASE_PROMPT + " Weathered, steady older English woman, dry and unsentimental."),
}

# ~10-second neutral everyday monologue used when exporting Phonon voice-cloning refs.
PHONON_REF_TEXT = (
    "Look, I've been up since before dawn hauling timber from the yard, and my boots are still soaked through. "
    "If the bailiff asks where the cart went, tell him I left it by the millpond and I'll be back before supper."
)


def soul_hash(soul: str) -> int:
    """FNV-1a 32-bit hash matching app/src/voice.cpp::soul_hash."""
    h = 2166136261
    for b in soul.encode("utf-8"):
        h ^= b
        h = (h * 16777619) & 0xFFFFFFFF
    return h


def voice_slot_for(gender: str, age_label: str, soul: str) -> str:
    """Deterministic Phonon/Gemini voice slot matching app/src/voice.cpp::voice_for."""
    woman = (gender or "").lower() == "female"
    pools = WOMEN_POOLS if woman else MEN_POOLS
    pool = pools.get((age_label or "").lower()) or pools[""]
    if not soul:
        return "maeve" if woman else "toby"
    return pool[soul_hash(soul) % len(pool)]


def load_voice_abbrs(repo_root: Path) -> dict[int, str]:
    inc = repo_root / "app" / "src" / "actor_voices.inc"
    if not inc.is_file():
        return {}
    out: dict[int, str] = {}
    for m in RE_ACTOR_VOICE.finditer(inc.read_text(encoding="utf-8")):
        out[int(m.group(1))] = m.group(2)
    return out


def load_soul_meta(
    db_path: Path, voice_abbrs: dict[int, str]
) -> dict[str, tuple[str, str, str]]:
    """Return soul_name -> (abbr, gender, age_label) from npcs.sqlite."""
    conn = sqlite3.connect(str(db_path))
    try:
        cur = conn.cursor()
        rows = cur.execute(
            """
            SELECT n.soul_name, sc.voice_id,
                   COALESCE(n.gender, sc.gender, ''),
                   COALESCE(sc.age_label, '')
            FROM npc n
            LEFT JOIN skald_character sc ON sc.skald_character_name = n.skald_character_name
            """
        ).fetchall()
    finally:
        conn.close()
    out: dict[str, tuple[str, str, str]] = {}
    for soul_name, vid, gender, age_label in rows:
        abbr = voice_abbrs.get(int(vid), "") if vid is not None else ""
        out[soul_name] = (abbr, str(gender or ""), str(age_label or ""))
    return out


def flatten_text(text: str) -> str:
    return " ".join(html.unescape(text).split())


RE_LEVEL = re.compile(r'<Level\s+[^>]*Name="([^"]+)"')
RE_QUEST = re.compile(r'<Quest\s+[^>]*Name="([^"]+)"')
RE_DEFINITION = re.compile(r'<Definition\s+[^>]*File="([^"]+)"')


def build_voice_namespaces(zf: zipfile.ZipFile) -> dict[str, str]:
    """Map each Quests/... dialogue XML path to its KCD2 voice folder.

    KCD2 resolves `<Response><Text StringName="..."/></Response>` audio at
    `Localization/<Language>.pak :: dialog/<ancestors>/<abbr>_<StringName>.ogg`,
    where `<ancestors>` are the enclosing `<Level Name="...">` and `<Quest Name="...">`
    Skald nodes (matching vanilla `IPL_english.pak` / `english-part*.pak`).
    """
    ns: dict[str, str] = {}
    names = set(zf.namelist())
    for lvl_path in sorted(names):
        if not (lvl_path.startswith("Quests/") and lvl_path.endswith(".xml")):
            continue
        xml = zf.read(lvl_path).decode("utf-8", errors="replace")
        lm = RE_LEVEL.search(xml)
        if not lm:
            continue
        level_name = html.unescape(lm.group(1))
        lvl_dir = str(Path(lvl_path).parent).replace("\\", "/")
        for dm in RE_DEFINITION.finditer(xml):
            rel = html.unescape(dm.group(1)).replace("\\", "/")
            child = f"{lvl_dir}/{rel}"
            if child not in names:
                continue
            cxml = zf.read(child).decode("utf-8", errors="replace")
            qm = RE_QUEST.search(cxml)
            if qm:
                q_name = html.unescape(qm.group(1))
                q_dir = str(Path(child).parent).replace("\\", "/")
                for qdm in RE_DEFINITION.finditer(cxml):
                    qrel = html.unescape(qdm.group(1)).replace("\\", "/")
                    qchild = f"{q_dir}/{qrel}"
                    if qchild in names:
                        ns[qchild] = f"dialog/{level_name}/{q_name}"
            else:
                ns[child] = f"dialog/{level_name}"
    return ns


def load_quest_givers(db_path: Path) -> dict[str, str]:
    """Return quest_id -> giver soul_name from npcs.sqlite."""
    conn = sqlite3.connect(str(db_path))
    try:
        rows = conn.execute("SELECT quest_id, giver_soul FROM npc_quest WHERE giver_soul IS NOT NULL").fetchall()
    except Exception:
        rows = []
    finally:
        conn.close()
    return {str(qid): str(soul) for qid, soul in rows}


def extract_lines(
    pak_path: Path,
    soul_meta: dict[str, tuple[str, str, str]],
    quest_givers: dict[str, str] | None = None,
) -> tuple[list[tuple[str, str, str, str, str]], dict[tuple[str, str], str]]:
    """Return (lines, voice_dirs) from Skald XMLs in the pak.

    lines: sorted list of (string_name, abbr, role, text, soul)
    voice_dirs: maps (string_name, abbr) -> KCD2 pak folder (e.g. 'dialog/kutnohorsko/q_...')
    """
    role_to_soul: dict[str, str] = {}
    lines: dict[tuple[str, str], tuple[str, str, str, str, str]] = {}
    voice_dirs: dict[tuple[str, str], str] = {}

    with zipfile.ZipFile(pak_path, "r") as zf:
        xml_ns = build_voice_namespaces(zf)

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
            vdir = xml_ns.get(name, "dialog")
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
                    soul = ""
                    abbr = HENRY_ABBR
                else:
                    soul = role_to_soul.get(role, "")
                    if not soul and quest_givers:
                        m_hail = re.search(r"_q_([0-9a-f]{12})_hail$", str_name)
                        if m_hail:
                            soul = quest_givers.get(m_hail.group(1), "")
                    abbr = soul_meta.get(soul, ("", "", ""))[0]
                key = (str_name, abbr)
                if key not in lines:
                    lines[key] = (str_name, abbr, role, text, soul)
                    voice_dirs[key] = vdir

    return sorted(lines.values()), voice_dirs


def find_ffmpeg() -> str:
    found = shutil.which("ffmpeg")
    if found:
        return found
    for cand in ("/opt/homebrew/opt/ffmpeg@7/bin/ffmpeg", "/opt/homebrew/bin/ffmpeg", "/usr/local/bin/ffmpeg"):
        if os.path.isfile(cand):
            return cand
    return "ffmpeg"


def encode_to_ogg(src: Path, dst: Path) -> None:
    dst.parent.mkdir(parents=True, exist_ok=True)
    if src.suffix.lower() == ".ogg":
        shutil.copy2(src, dst)
        return
    subprocess.run(
        [
            find_ffmpeg(),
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


def ogg_duration_seconds(ogg_bytes: bytes, sample_rate: int = 48000) -> float:
    """Return duration in seconds from the last OggS page's granule position."""
    idx = ogg_bytes.rfind(b"OggS")
    while idx >= 0:
        if idx + 14 <= len(ogg_bytes):
            granule = struct.unpack_from("<q", ogg_bytes, idx + 6)[0]
            if granule > 0:
                return granule / float(sample_rate)
        idx = ogg_bytes.rfind(b"OggS", 0, idx)
    return 0.0


CELLAR_FOOTSTEPS_KEYS = {
    "moonshine_names_q_8128f3728506_self_cellar_noises",
    "moonshine_names_q_8128f3728506_self_drunk",
}


def synthesize_cellar_footsteps_wav(dst_wav: Path, duration_sec: float = 12.5, sample_rate: int = 48000) -> None:
    """Exact port of app/src/voice.cpp::synthesize_sfx_pcm('cellar_footsteps', 12.5, 48000)."""
    total = int(duration_sec * sample_rate)
    buf = [0.0] * total
    rng = 0x1403A5C7

    def next_noise() -> float:
        nonlocal rng
        rng = (rng ^ ((rng << 13) & 0xFFFFFFFF)) & 0xFFFFFFFF
        rng = (rng ^ (rng >> 17)) & 0xFFFFFFFF
        rng = (rng ^ ((rng << 5) & 0xFFFFFFFF)) & 0xFFFFFFFF
        return ((rng & 0xFFFF) / 32767.5) - 1.0

    t = 0.25
    step_idx = 0
    two_pi = 6.2831853
    while t < duration_sec - 0.35:
        progress = max(0.0, min(1.0, t / duration_sec))
        dist_gain = 0.26 + 0.70 * (progress ** 1.35)
        base_freq = 82.0 if (step_idx % 2 == 0) else 92.0
        start = int(t * sample_rate)

        heel_len = int(0.095 * sample_rate)
        lp_grit = 0.0
        grit_alpha = 0.10 + 0.16 * progress
        end_i = min(heel_len, total - start)
        for i in range(end_i):
            dt = i / float(sample_rate)
            env_thump = math.exp(-dt * 34.0) * min(1.0, dt / 0.004)
            freq = base_freq * (1.0 + 0.75 * math.exp(-dt * 45.0))
            thump = math.sin(two_pi * freq * dt) * env_thump * 0.85
            raw_n = next_noise()
            lp_grit += grit_alpha * (raw_n - lp_grit)
            env_grit = math.exp(-dt * 48.0) * min(1.0, dt / 0.003)
            grit = lp_grit * env_grit * 0.55
            buf[start + i] += (thump + grit) * dist_gain

        toe_start = start + int(0.082 * sample_rate)
        toe_len = int(0.070 * sample_rate)
        lp_scuff = 0.0
        end_t = min(toe_len, total - toe_start)
        for i in range(end_t):
            dt = i / float(sample_rate)
            env = math.exp(-dt * 46.0) * min(1.0, dt / 0.005)
            thump = math.sin(two_pi * (base_freq * 1.35) * dt) * env * 0.36
            lp_scuff += (grit_alpha * 1.15) * (next_noise() - lp_scuff)
            scuff = lp_scuff * env * 0.28
            buf[toe_start + i] += (thump + scuff) * dist_gain

        jitter = ((rng & 0xFF) / 255.0 - 0.5) * 0.045
        t += 0.67 + jitter + (0.06 if progress > 0.85 else 0.0)
        step_idx += 1

    wet = list(buf)
    for ms, gain in ((39.0, 0.30), (83.0, 0.20), (131.0, 0.12), (193.0, 0.07)):
        delay = int(ms * 0.001 * sample_rate)
        for i in range(delay, total):
            wet[i] += buf[i - delay] * gain

    pcm = bytearray(total * 2)
    y = 0.0
    for i in range(total):
        progress = i / float(total)
        cutoff_hz = 520.0 + 1150.0 * progress
        alpha = max(0.02, min(0.75, two_pi * cutoff_hz / (two_pi * cutoff_hz + sample_rate)))
        y += alpha * (wet[i] - y)
        shaped = math.tanh(y * 1.15) * 24000.0
        val = int(max(-32000.0, min(32000.0, shaped)))
        struct.pack_into("<h", pcm, i * 2, val)

    with wave.open(str(dst_wav), "wb") as wf:
        wf.setnchannels(1)
        wf.setsampwidth(2)
        wf.setframerate(sample_rate)
        wf.writeframes(bytes(pcm))


def mix_cellar_footsteps(voice_src: Path, footsteps_wav: Path, dst_ogg: Path) -> None:
    """Mix 12.5s approaching heavy boots underneath Henry's delayed cellar aside."""
    dst_ogg.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(
        [
            find_ffmpeg(),
            "-y",
            "-loglevel",
            "error",
            "-i",
            str(footsteps_wav),
            "-i",
            str(voice_src),
            "-filter_complex",
            "[1:a]adelay=2000|2000[v];[0:a][v]amix=inputs=2:duration=longest:normalize=0,alimiter=limit=0.95",
            "-ac",
            "1",
            "-ar",
            "48000",
            "-c:a",
            "libvorbis",
            "-q:a",
            "4",
            str(dst_ogg),
        ],
        check=True,
    )


def find_existing_audio(audio_dir: Path, abbr: str, str_name: str) -> Path | None:
    for stem in (f"{abbr}_{str_name}", str_name):
        for ext in (".ogg", ".wav", ".opus", ".mp3", ".flac"):
            cand = audio_dir / f"{stem}{ext}"
            if cand.is_file():
                return cand
    return None


DEFAULT_SA_KEY_PATH = Path.home() / ".config" / "moonshine" / "tts-service-account.json"


def _b64url(data: bytes) -> str:
    return base64.urlsafe_b64encode(data).rstrip(b"=").decode("ascii")


def _mint_sa_access_token(sa: dict[str, str]) -> str:
    """Exchange a GCP service account JSON dict for an OAuth2 bearer token using openssl."""
    now = int(time.time())
    header = _b64url(json.dumps({"alg": "RS256", "typ": "JWT"}, separators=(",", ":")).encode("utf-8"))
    claims = _b64url(
        json.dumps(
            {
                "iss": sa["client_email"],
                "scope": "https://www.googleapis.com/auth/cloud-platform",
                "aud": sa.get("token_uri", "https://oauth2.googleapis.com/token"),
                "iat": now,
                "exp": now + 3600,
            },
            separators=(",", ":"),
        ).encode("utf-8")
    )
    signing_input = f"{header}.{claims}".encode("ascii")
    with tempfile.NamedTemporaryFile("w", suffix=".pem", delete=False) as kf:
        kf.write(sa["private_key"])
        key_file = Path(kf.name)
    try:
        os.chmod(key_file, 0o600)
        sig = subprocess.check_output(
            ["openssl", "dgst", "-sha256", "-sign", str(key_file)],
            input=signing_input,
            stderr=subprocess.DEVNULL,
        )
    finally:
        key_file.unlink(missing_ok=True)
    assertion = f"{header}.{claims}.{_b64url(sig)}"
    body = urllib.parse.urlencode(
        {
            "grant_type": "urn:ietf:params:oauth:grant-type:jwt-bearer",
            "assertion": assertion,
        }
    ).encode("utf-8")
    req = urllib.request.Request(
        sa.get("token_uri", "https://oauth2.googleapis.com/token"),
        data=body,
        headers={"Content-Type": "application/x-www-form-urlencoded"},
        method="POST",
    )
    with urllib.request.urlopen(req, timeout=30) as resp:
        payload = json.loads(resp.read().decode("utf-8"))
    tok = str(payload.get("access_token", "")).strip()
    if not tok:
        raise RuntimeError(f"OAuth token exchange returned no access_token: {payload}")
    return tok


class GCloudAuth:
    """Thread-safe bearer token provider backed by service account JSON, gcloud CLI, or GOOGLE_ACCESS_TOKEN."""

    def __init__(self, project: str | None = None) -> None:
        self._lock = threading.Lock()
        self._token = ""
        self._fetched_at = 0.0
        self._sa = self._load_service_account()
        self.project = project or self._detect_project(self._sa)

    @staticmethod
    def _load_service_account() -> dict[str, str] | None:
        cands: list[Path] = []
        env_cred = os.environ.get("GOOGLE_APPLICATION_CREDENTIALS", "").strip()
        if env_cred:
            cands.append(Path(env_cred))
        cands.append(DEFAULT_SA_KEY_PATH)
        for p in cands:
            if p.is_file():
                try:
                    data = json.loads(p.read_text(encoding="utf-8"))
                    if data.get("type") == "service_account" and data.get("private_key") and data.get("client_email"):
                        return data
                except Exception:
                    pass
        return None

    @staticmethod
    def _detect_project(sa: dict[str, str] | None = None) -> str:
        for var in ("GCP_PROJECT", "GOOGLE_CLOUD_PROJECT"):
            val = os.environ.get(var, "").strip()
            if val:
                return val
        if sa and sa.get("project_id"):
            return str(sa["project_id"]).strip()
        try:
            proj = subprocess.check_output(
                ["gcloud", "config", "get-value", "project"],
                stderr=subprocess.DEVNULL,
            ).decode("utf-8").strip()
            if proj and proj != "(unset)":
                return proj
        except Exception:
            pass
        raise SystemExit("Missing GCP project: pass --gcp-project or set GOOGLE_CLOUD_PROJECT")

    def get_token(self, force_refresh: bool = False) -> str:
        env_tok = os.environ.get("GOOGLE_ACCESS_TOKEN", "").strip()
        if env_tok:
            return env_tok
        with self._lock:
            if not force_refresh and self._token and (time.time() - self._fetched_at) < 2700:
                return self._token
            if self._sa is not None:
                tok = _mint_sa_access_token(self._sa)
                self._token = tok
                self._fetched_at = time.time()
                return tok
            for cmd in (
                ["gcloud", "auth", "print-access-token"],
                ["gcloud", "auth", "application-default", "print-access-token"],
            ):
                try:
                    tok = subprocess.check_output(cmd, stderr=subprocess.DEVNULL).decode("utf-8").strip()
                    if tok:
                        self._token = tok
                        self._fetched_at = time.time()
                        return tok
                except Exception:
                    continue
        raise SystemExit(
            "Unable to obtain Google Cloud access token. Run `gcloud auth login` or set GOOGLE_ACCESS_TOKEN."
        )


class RateLimiter:
    """Thread-safe minimum-interval pacer for RPM-capped APIs."""

    def __init__(self, rpm: float) -> None:
        self._interval = 60.0 / rpm if rpm > 0 else 0.0
        self._lock = threading.Lock()
        self._next_at = 0.0

    def wait(self) -> None:
        if self._interval <= 0:
            return
        with self._lock:
            now = time.monotonic()
            delay = self._next_at - now
            if delay > 0:
                self._next_at += self._interval
            else:
                delay = 0.0
                self._next_at = now + self._interval
        if delay > 0:
            time.sleep(delay)

    def push_back(self, seconds: float) -> None:
        with self._lock:
            target = time.monotonic() + seconds
            if target > self._next_at:
                self._next_at = target


def synthesize_gemini_tts(
    auth: GCloudAuth,
    *,
    model: str,
    voice_name: str,
    prompt: str,
    text: str,
    encoding: str = "MP3",
    sample_rate_hz: int | None = None,
    max_retries: int = 8,
    limiter: RateLimiter | None = None,
) -> bytes:
    """Call Google Cloud Text-to-Speech with a Gemini TTS model and return raw audio bytes."""
    audio_cfg: dict[str, object] = {"audioEncoding": encoding}
    if sample_rate_hz is not None:
        audio_cfg["sampleRateHertz"] = sample_rate_hz
    payload = json.dumps(
        {
            "input": {"prompt": prompt, "text": text},
            "voice": {"languageCode": "en-GB", "name": voice_name, "modelName": model},
            "audioConfig": audio_cfg,
        }
    ).encode("utf-8")

    last_err: Exception | None = None
    for attempt in range(max_retries):
        if limiter is not None:
            limiter.wait()
        tok = auth.get_token(force_refresh=(attempt > 0))
        req = urllib.request.Request(
            CLOUD_TTS_URL,
            data=payload,
            headers={
                "Authorization": f"Bearer {tok}",
                "x-goog-user-project": auth.project,
                "Content-Type": "application/json; charset=utf-8",
            },
            method="POST",
        )
        try:
            with urllib.request.urlopen(req, timeout=60) as resp:
                data = json.loads(resp.read().decode("utf-8"))
                return base64.b64decode(data["audioContent"])
        except urllib.error.HTTPError as e:
            body = e.read().decode("utf-8", errors="replace")[:300]
            last_err = RuntimeError(f"HTTP {e.code}: {body}")
            if e.code == 429 and attempt + 1 < max_retries:
                wait_s = min(10.0 * (attempt + 1), 60.0)
                if limiter is not None:
                    limiter.push_back(wait_s / 2.0)
                time.sleep(wait_s)
                continue
            if e.code in (401, 500, 502, 503, 504) and attempt + 1 < max_retries:
                time.sleep(min(2.0 ** attempt, 16.0))
                continue
            raise last_err from e
        except Exception as e:
            last_err = e
            if attempt + 1 < max_retries:
                time.sleep(min(2.0 ** attempt, 16.0))
                continue
            raise
    raise RuntimeError(f"Gemini TTS failed: {last_err}")


def export_phonon_refs(out_dir: Path, auth: GCloudAuth, model: str) -> int:
    """Export one ~10s 24 kHz mono WAV reference per Phonon/Gemini cast slot."""
    out_dir.mkdir(parents=True, exist_ok=True)
    written = 0
    for slot, (gemini_voice, prompt) in GEMINI_VOICE_CAST.items():
        dst = out_dir / f"{slot}.wav"
        if dst.is_file():
            print(f"  skip   {dst.name} (already exists)")
            continue
        wav = synthesize_gemini_tts(
            auth,
            model=model,
            voice_name=gemini_voice,
            prompt=prompt,
            text=PHONON_REF_TEXT,
            encoding="LINEAR16",
            sample_rate_hz=24000,
        )
        dst.write_bytes(wav)
        written += 1
        print(f"  wrote  {dst.name} ({len(wav):,} bytes, Gemini {gemini_voice})")
    print(f"\nExported {written} new Phonon reference WAV(s) into {out_dir}.")
    print("To clone into Phonon (.safetensors), run with GRADIUM_API_KEY set:")
    print(
        f"  for wav in {out_dir}/*.wav; do "
        'slot=$(basename "$wav" .wav); '
        'uv run https://raw.githubusercontent.com/gradium-ai/xn-ptts/main/scripts/clone-voice.py '
        '"$wav" --lang en -o "models/phonon/voices/${slot}.safetensors"; done'
    )
    return 0


def generate_missing_gemini(
    resolved: list[tuple[str, str, str, str, str]],
    soul_meta: dict[str, tuple[str, str, str]],
    audio_dir: Path,
    auth: GCloudAuth,
    *,
    model: str,
    workers: int,
    rpm: float,
    limit: int | None,
    role_filter: str | None,
) -> int:
    audio_dir.mkdir(parents=True, exist_ok=True)
    todo: list[tuple[str, str, str, str, str, str]] = []
    for str_name, abbr, role, text, soul in resolved:
        if role_filter and role != role_filter:
            continue
        if find_existing_audio(audio_dir, abbr, str_name) is not None:
            continue
        if role == "HENRY":
            slot = HENRY_SLOT
        else:
            _a, gender, age_label = soul_meta.get(soul, ("", "", ""))
            slot = voice_slot_for(gender, age_label, soul)
        todo.append((str_name, abbr, role, text, soul, slot))

    if limit is not None:
        todo = todo[:limit]
    if not todo:
        print("Gemini TTS: all matching lines already exist in audio-dir.")
        return 0

    limiter = RateLimiter(rpm)
    print(f"Gemini TTS ({model}): generating {len(todo)} missing line(s) with {workers} worker(s) @ {rpm:.0f} RPM...")
    done = 0
    failed = 0
    t_start = time.time()

    def _one(item: tuple[str, str, str, str, str, str]) -> tuple[str, str | None]:
        str_name, abbr, _role, text, _soul, slot = item
        gemini_voice, prompt = GEMINI_VOICE_CAST[slot]
        mp3 = synthesize_gemini_tts(
            auth,
            model=model,
            voice_name=gemini_voice,
            prompt=prompt,
            text=text,
            encoding="MP3",
            limiter=limiter,
        )
        dst_ogg = audio_dir / f"{abbr}_{str_name}.ogg"
        with tempfile.NamedTemporaryFile(suffix=".mp3", delete=False) as tf:
            tf.write(mp3)
            tmp_mp3 = Path(tf.name)
        try:
            encode_to_ogg(tmp_mp3, dst_ogg)
        finally:
            tmp_mp3.unlink(missing_ok=True)
        return f"{abbr}_{str_name}.ogg ({slot}/{gemini_voice})", None

    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, workers)) as ex:
        futs = [ex.submit(_one, item) for item in todo]
        for fut in concurrent.futures.as_completed(futs):
            try:
                label, _ = fut.result()
                done += 1
                if done <= 10 or done % 25 == 0 or done == len(todo):
                    elapsed = time.time() - t_start
                    print(f"  [{done}/{len(todo)}] {label} ({elapsed:.1f}s)")
            except Exception as e:
                failed += 1
                print(f"  ERROR: {e}", file=sys.stderr)

    print(f"Gemini TTS complete: {done} generated, {failed} failed ({time.time() - t_start:.1f}s).")
    return 1 if failed else 0


def write_stored_pak(pak_path: Path, entries: list[tuple[str, bytes]]) -> None:
    """Write a KCD2-compliant uncompressed .pak with no ZIP extra fields."""
    pak_path.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(pak_path, "w", compression=zipfile.ZIP_STORED) as zf:
        for arcname, data in sorted(entries, key=lambda kv: kv[0]):
            zi = zipfile.ZipInfo(arcname, date_time=(2026, 1, 1, 0, 0, 0))
            zi.compress_type = zipfile.ZIP_STORED
            zi.extra = b""
            zf.writestr(zi, data)


def compute_speech_envelope(ogg_path: Path, step_sec: float = 0.25) -> str:
    """Return a compact '0'/'1' speech-activity string (one char per step_sec) from decoded PCM."""
    try:
        raw = subprocess.check_output(
            [
                find_ffmpeg(),
                "-v",
                "error",
                "-i",
                str(ogg_path),
                "-ac",
                "1",
                "-ar",
                "8000",
                "-f",
                "s16le",
                "-",
            ],
            stderr=subprocess.DEVNULL,
        )
    except Exception:
        return ""
    if not raw:
        return ""
    samples = struct.unpack(f"<{len(raw) // 2}h", raw[: (len(raw) // 2) * 2])
    win = max(1, int(8000 * step_sec))
    out: list[str] = []
    for i in range(0, len(samples), win):
        chunk = samples[i : i + win]
        if not chunk:
            break
        rms = math.sqrt(sum(s * s for s in chunk) / len(chunk))
        out.append("1" if rms >= 450.0 else "0")
    return "".join(out)


def append_manifest_to_data_pak(
    data_pak: Path,
    baked_durations: dict[str, float],
    baked_envelopes: dict[str, str] | None = None,
) -> None:
    manifest_name = "Localization/moonshine_baked_voice.txt"
    envs = baked_envelopes or {}
    rows = []
    for k in sorted(baked_durations):
        env = envs.get(k, "")
        rows.append(f"{k}\t{baked_durations[k]:.2f}" + (f"\t{env}" if env else ""))
    manifest_bytes = ("\n".join(rows) + ("\n" if rows else "")).encode("utf-8")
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
    ap.add_argument("--mod-dir", type=Path, default=None, help="Built mod output folder")
    ap.add_argument("--db", type=Path, default=None, help="Path to npcs.sqlite")
    ap.add_argument("--audio-dir", type=Path, default=None,
                    help="Directory containing <abbr>_<StringName>.{ogg,wav,opus} or <StringName>.{ogg,wav}")
    ap.add_argument("--language", default="English", help="KCD2 localization language (default: English)")
    ap.add_argument("--report", action="store_true", help="Report line counts and estimated pak size without baking")
    ap.add_argument("--generate-gemini", action="store_true",
                    help="Synthesize missing lines into --audio-dir via Google Cloud Gemini TTS")
    ap.add_argument("--gemini-model", default="gemini-2.5-flash-tts",
                    help="Gemini TTS modelName (default: gemini-2.5-flash-tts; also gemini-2.5-pro-tts)")
    ap.add_argument("--gcp-project", default=None,
                    help="Google Cloud project ID for x-goog-user-project (defaults to gcloud config)")
    ap.add_argument("--gemini-workers", type=int, default=4,
                    help="Concurrent Gemini TTS workers (default: 4)")
    ap.add_argument("--gemini-rpm", type=float, default=48.0,
                    help="Max Gemini TTS requests per minute (default: 48; 0 = unpaced)")
    ap.add_argument("--limit", type=int, default=None,
                    help="Optional cap on how many missing lines to generate in one run")
    ap.add_argument("--role-filter", default=None,
                    help="Only generate lines for this Skald role (e.g. HENRY)")
    ap.add_argument("--no-pack", action="store_true",
                    help="Skip writing Localization/<language>.pak after generating audio")
    ap.add_argument("--export-phonon-refs", type=Path, default=None,
                    help="Export 12 ~10s 24 kHz mono WAV reference clips for Phonon voice cloning and exit")
    args = ap.parse_args()

    if args.export_phonon_refs is not None:
        auth = GCloudAuth(args.gcp_project)
        return export_phonon_refs(args.export_phonon_refs, auth, args.gemini_model)

    if args.mod_dir is None or args.db is None:
        ap.error("--mod-dir and --db are required unless --export-phonon-refs is used")

    repo_root = Path(__file__).resolve().parent.parent
    data_pak = args.mod_dir / "Data" / "moonshine_names.pak"
    if not data_pak.is_file():
        raise SystemExit(f"missing {data_pak}")

    voice_abbrs = load_voice_abbrs(repo_root)
    soul_meta = load_soul_meta(args.db, voice_abbrs)
    quest_givers = load_quest_givers(args.db)
    lines, voice_dirs = extract_lines(data_pak, soul_meta, quest_givers)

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
    if args.generate_gemini:
        auth = GCloudAuth(args.gcp_project)
        rc = generate_missing_gemini(
            resolved,
            soul_meta,
            audio_dir,
            auth,
            model=args.gemini_model,
            workers=args.gemini_workers,
            rpm=args.gemini_rpm,
            limit=args.limit,
            role_filter=args.role_filter,
        )
        if rc != 0 and args.no_pack:
            return rc

    if args.no_pack:
        return 0

    if not audio_dir.is_dir():
        raise SystemExit(f"missing --audio-dir {audio_dir}")

    entries: list[tuple[str, bytes]] = []
    baked_durations: dict[str, float] = {}
    baked_envelopes: dict[str, str] = {}
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        footsteps_wav: Path | None = None
        env_jobs: list[tuple[str, Path]] = []
        for str_name, abbr, _role, _text, _soul in resolved:
            src = find_existing_audio(audio_dir, abbr, str_name)
            if src is None:
                continue
            out_ogg = tmp_dir / f"{abbr}_{str_name}.ogg"
            if str_name in CELLAR_FOOTSTEPS_KEYS:
                if footsteps_wav is None:
                    footsteps_wav = tmp_dir / "cellar_footsteps.wav"
                    synthesize_cellar_footsteps_wav(footsteps_wav)
                mix_cellar_footsteps(src, footsteps_wav, out_ogg)
            else:
                encode_to_ogg(src, out_ogg)
            ogg_bytes = out_ogg.read_bytes()
            vdir = voice_dirs.get((str_name, abbr), "dialog")
            entries.append((f"{vdir}/{abbr}_{str_name}.ogg", ogg_bytes))
            baked_durations[str_name] = ogg_duration_seconds(ogg_bytes)
            env_jobs.append((str_name, out_ogg))

        with concurrent.futures.ThreadPoolExecutor(max_workers=8) as ex:
            futs = {ex.submit(compute_speech_envelope, p): k for k, p in env_jobs}
            for fut in concurrent.futures.as_completed(futs):
                k = futs[fut]
                try:
                    baked_envelopes[k] = fut.result()
                except Exception:
                    pass

    if not entries:
        print(f"No matching audio files found in {audio_dir}; Localization/{args.language}.pak not written.")
        return 0

    voice_pak = args.mod_dir / "Localization" / f"{args.language}.pak"
    write_stored_pak(voice_pak, entries)
    append_manifest_to_data_pak(data_pak, baked_durations, baked_envelopes)
    size_mb = voice_pak.stat().st_size / (1024 * 1024)
    print(f"Wrote {voice_pak} ({len(entries)} lines, {size_mb:.1f} MB) and updated baked voice manifest.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
