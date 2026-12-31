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
import hashlib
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

NPC_GERMAN_BASE_PROMPT = (
    "Everyday unscripted face-to-face conversation outdoors with someone standing right in front of you. "
    "You are a native German speaker speaking English — grounded, realistic German accent, not a cartoon. "
    "Slightly clipped continental cadence, subtle uvular 'r', slightly hardened final consonants, and German vowel coloring. "
    "Natural uneven rhythm, zero theatrical or audiobook delivery."
)

NPC_DRUNK_BASE_PROMPT = (
    "You are a thoroughly drunk, tipsy medieval working-class English beggar who has just downed strong ale and moonshine. "
    "Speak noticeably slower than normal, with heavy, unmistakable drunken slurring of words and sibilants, "
    "loose rambling cadence, wavering pitch, drawled vowels, brief tipsy pauses, and an occasional soft hiccup or warm drunken chuckle. "
    "Clearly intoxicated and swaying, yet every word remains intelligible."
)

NPC_GERMAN_DRUNK_BASE_PROMPT = (
    "You are a thoroughly drunk, tipsy native German-speaking medieval beggar speaking English after downing strong ale and moonshine. "
    "Keep a realistic German accent while speaking noticeably slower than normal, with heavy, unmistakable drunken slurring, "
    "loose rambling cadence, wavering pitch, drawled vowels, brief tipsy pauses, and an occasional soft hiccup or warm drunken chuckle. "
    "Clearly intoxicated and swaying, yet every word remains intelligible."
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


KCD2_LANG_TO_BCP47: dict[str, str] = {
    "English": "en-GB",
    "German": "de-DE",
    "Czech": "cs-CZ",
    "French": "fr-FR",
    "Spanish": "es-ES",
    "Japanese": "ja-JP",
    "Italian": "it-IT",
    "Polish": "pl-PL",
    "Portuguese": "pt-BR",
    "Korean": "ko-KR",
    "Chineses": "cmn-CN",
    "Chineset": "cmn-TW",
    "Russian": "ru-RU",
    "Ukrainian": "uk-UA",
    "Turkish": "tr-TR",
    "Vietnamese": "vi-VN",
}


def load_localized_xml_texts(loc_pak: Path) -> dict[str, str]:
    """Read StringName -> localized text from Localization/<Language>_xml.pak."""
    import xml.etree.ElementTree as ET

    out: dict[str, str] = {}
    with zipfile.ZipFile(loc_pak, "r") as zf:
        for name in zf.namelist():
            if not name.lower().endswith(".xml"):
                continue
            root = ET.fromstring(zf.read(name).decode("utf-8"))
            for row in root.findall("Row"):
                cells = [c.text or "" for c in row.findall("Cell")]
                if len(cells) >= 3 and cells[0]:
                    out[cells[0]] = cells[2]
    return out


def _slot_personality_suffix(slot: str) -> str:
    """Language-neutral age/personality suffix from GEMINI_VOICE_CAST[slot]."""
    _, raw_prompt = GEMINI_VOICE_CAST[slot]
    suffix = raw_prompt.replace(NPC_BASE_PROMPT, "").strip()
    suffix = suffix.replace("working-class English ", "working-class ")
    suffix = suffix.replace("English woman", "woman").replace("English man", "man")
    return suffix


def gemini_voice_spec(
    slot: str,
    accent: str = "",
    drunk: bool = False,
    target_language: str = "English",
) -> tuple[str, str, str]:
    """Return (gemini_voice_name, style_prompt, language_code) for a voice slot, accent, and target language.

    Preserves KCD2's Bohemian cultural contrast across all languages:
      - In English, Czech, French, Spanish, Japanese, etc.: local Bohemian Czechs (`accent=""`)
        speak with a grounded, everyday regional working-class accent; German burghers/miners
        (`accent="german"`) speak the target language with a subtle, realistic German accent.
      - In German (`target_language="German"`): local Bohemian townsfolk (`accent=""`) speak
        warm, colloquial regional German (matching KCD2's German dub), while German burghers
        (`accent="german"`) speak crisper, slightly formal urban High German.
    """
    gemini_voice, prompt = GEMINI_VOICE_CAST[slot]
    if target_language != "English":
        lang = KCD2_LANG_TO_BCP47.get(target_language, "en-GB")
        suffix = _slot_personality_suffix(slot)
        if slot == HENRY_SLOT:
            style = (
                f"Everyday unscripted face-to-face conversation outdoors in {target_language}. "
                f"You are a young man in your early-to-mid twenties with a plain, grounded regional "
                f"working-class {target_language} accent. Low-key, understated, matter-of-fact, "
                "slightly resigned everyday delivery with natural uneven rhythm and zero theatricality."
            )
            return gemini_voice, style, lang

        is_german_npc = accent == "german"
        if target_language == "German":
            if is_german_npc:
                accent_desc = (
                    "Crisp, slightly clipped urban High German (Hochdeutsch with subtle Franconian/burgher "
                    "cadence) of a German guildsman or burgher in Kuttenberg."
                )
            else:
                accent_desc = (
                    "Warm, grounded colloquial regional German (earthy everyday southern/Bohemian working-class "
                    "cadence, unpolished and natural, not stiff broadcast Hochdeutsch)."
                )
        else:
            if is_german_npc:
                accent_desc = (
                    f"You are a native German speaker speaking {target_language} — grounded, realistic "
                    "German accent (subtle continental cadence and consonant coloring), never a cartoon."
                )
            else:
                accent_desc = (
                    f"Plain, grounded regional working-class {target_language} accent — colloquial, "
                    "everyday cadence, not formal TV-announcer speech."
                )

        if drunk:
            style = (
                f"You are a thoroughly drunk, tipsy 1403 medieval tavern patron speaking {target_language}. "
                f"{accent_desc} Speak noticeably slower than normal, with heavy unmistakable drunken slurring, "
                "loose rambling cadence, wavering pitch, brief tipsy pauses, and an occasional soft chuckle, "
                "yet every word remains intelligible."
            )
        else:
            style = (
                f"Everyday unscripted face-to-face conversation outdoors in {target_language} with someone "
                f"standing right in front of you. {accent_desc} Natural uneven rhythm, zero theatrical or "
                f"audiobook delivery. {suffix}"
            ).strip()
        return gemini_voice, style, lang

    lang = "en-GB"
    if drunk and slot != HENRY_SLOT:
        if accent == "german":
            return gemini_voice, NPC_GERMAN_DRUNK_BASE_PROMPT, "de-DE"
        return gemini_voice, NPC_DRUNK_BASE_PROMPT, "en-GB"
    if accent == "german" and slot != HENRY_SLOT:
        suffix = prompt.replace(NPC_BASE_PROMPT, "").strip()
        suffix = suffix.replace("English woman", "German woman").replace("English man", "German man")
        prompt = f"{NPC_GERMAN_BASE_PROMPT} {suffix}".strip()
        lang = "de-DE"
    return gemini_voice, prompt, lang


def audio_fingerprint(
    *,
    text: str,
    slot: str,
    voice: str,
    accent: str,
    lang: str,
    prompt: str,
    model: str,
    backend: str,
) -> str:
    """Deterministic 16-char fingerprint of all inputs that affect a baked .ogg clip."""
    payload = json.dumps(
        {
            "text": text,
            "slot": slot,
            "voice": voice,
            "accent": accent,
            "lang": lang,
            "prompt": hashlib.sha256(prompt.encode("utf-8")).hexdigest()[:12],
            "model": model,
            "backend": backend,
        },
        sort_keys=True,
        ensure_ascii=False,
    )
    return hashlib.sha256(payload.encode("utf-8")).hexdigest()[:16]


class AudioCacheMeta:
    """Thread-safe sidecar manifest (`_audio_cache_meta.json`) tracking per-.ogg fingerprints."""

    def __init__(self, audio_dir: Path) -> None:
        self.path = audio_dir / "_audio_cache_meta.json"
        self._lock = threading.Lock()
        self._dirty = False
        self.entries: dict[str, dict[str, str]] = {}
        if self.path.is_file():
            try:
                raw = json.loads(self.path.read_text(encoding="utf-8"))
                if isinstance(raw, dict):
                    self.entries = raw
            except Exception:
                self.entries = {}

    def is_fresh(self, fname: str, fp: str) -> tuple[bool, str]:
        """Return (skip_generation, status) where status is 'hit'|'legacy'|'stale'."""
        rec = self.entries.get(fname)
        if rec is None:
            return True, "legacy"
        if rec.get("fp") == fp:
            return True, "hit"
        return False, "stale"

    def record(self, fname: str, fp: str, *, text: str, slot: str, accent: str, backend: str, model: str) -> None:
        with self._lock:
            self.entries[fname] = {
                "fp": fp,
                "text_sha": hashlib.sha256(text.encode("utf-8")).hexdigest()[:12],
                "slot": slot,
                "accent": accent,
                "backend": backend,
                "model": model,
            }
            self._dirty = True

    def save(self) -> None:
        with self._lock:
            if not self._dirty:
                return
            tmp = self.path.with_suffix(".json.tmp")
            tmp.write_text(json.dumps(self.entries, separators=(",", ":")), encoding="utf-8")
            tmp.replace(self.path)
            self._dirty = False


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
) -> dict[str, tuple[str, str, str, str]]:
    """Return soul_name -> (abbr, gender, age_label, accent) from npcs.sqlite."""
    conn = sqlite3.connect(str(db_path))
    try:
        cur = conn.cursor()
        has_gen_name = cur.execute(
            "SELECT 1 FROM sqlite_master WHERE type='table' AND name='generated_name'"
        ).fetchone() is not None
        if has_gen_name:
            rows = cur.execute(
                """
                SELECT n.soul_name, sc.voice_id,
                       COALESCE(n.gender, sc.gender, ''),
                       COALESCE(sc.age_label, ''),
                       COALESCE(sc.voice_categories, ''),
                       COALESCE(gn.pool, '')
                FROM npc n
                LEFT JOIN skald_character sc ON sc.skald_character_name = n.skald_character_name
                LEFT JOIN generated_name gn ON gn.soul_id = n.soul_id
                """
            ).fetchall()
        else:
            rows = cur.execute(
                """
                SELECT n.soul_name, sc.voice_id,
                       COALESCE(n.gender, sc.gender, ''),
                       COALESCE(sc.age_label, ''),
                       COALESCE(sc.voice_categories, ''),
                       ''
                FROM npc n
                LEFT JOIN skald_character sc ON sc.skald_character_name = n.skald_character_name
                """
            ).fetchall()
    finally:
        conn.close()
    out: dict[str, tuple[str, str, str, str]] = {}
    for soul_name, vid, gender, age_label, voice_cats, name_pool in rows:
        abbr = voice_abbrs.get(int(vid), "") if vid is not None else ""
        accent = "german" if str(name_pool or "").lower() == "german" else ""
        out[soul_name] = (abbr, str(gender or ""), str(age_label or ""), accent)
    return out


def flatten_text(text: str) -> str:
    return " ".join(html.unescape(text).split())


RE_LEVEL = re.compile(r'<Level\s+[^>]*Name="([^"]+)"')
RE_QUEST = re.compile(r'<Quest\s+[^>]*Name="([^"]+)"')
RE_VOICENS_MODULE = re.compile(r'<Module\s+[^>]*Name="([^"]+)"[^>]*VoiceNamespace="true"')
RE_DEFINITION = re.compile(r'<Definition\s+[^>]*File="([^"]+)"')


def _scan_quest_pak_namespaces(zf: zipfile.ZipFile) -> tuple[dict[str, str], set[str]]:
    """Return (voice_dir_by_xml, vanilla_voicens_xmls) for a mod Data pak."""
    ns: dict[str, str] = {}
    vanilla_ns: set[str] = set()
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
            vm = RE_VOICENS_MODULE.search(cxml)
            if vm:
                m_name = html.unescape(vm.group(1))
                vanilla_ns.add(child)
                m_dir = str(Path(child).parent).replace("\\", "/")
                for mdm in RE_DEFINITION.finditer(cxml):
                    mrel = html.unescape(mdm.group(1)).replace("\\", "/")
                    mchild = f"{m_dir}/{mrel}"
                    if mchild in names:
                        vanilla_ns.add(mchild)
                        ns[mchild] = f"dialog/{level_name}/{m_name}"
                continue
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
    return ns, vanilla_ns


def build_voice_namespaces(zf: zipfile.ZipFile) -> dict[str, str]:
    """Map each Quests/... dialogue XML path to its KCD2 voice folder.

    KCD2 resolves `<Response><Text StringName="..."/></Response>` audio at
    `Localization/<Language>.pak :: dialog/<ancestors>/<abbr>_<StringName>.ogg`,
    where `<ancestors>` are the enclosing `<Level Name="...">` and `<Quest Name="...">`
    Skald nodes (matching vanilla `IPL_english.pak` / `english-part*.pak`).
    """
    ns, _ = _scan_quest_pak_namespaces(zf)
    return ns


def collect_skald_lines(mod_dir: Path) -> list[tuple[str, str, str]]:
    """Return [(string_name, role, voice_dir), ...] for Moonshine-voiced Skald lines in mod_dir."""
    data_dir = Path(mod_dir) / "Data"
    pak_path = data_dir / "moonshine_names.pak"
    if not pak_path.is_file():
        paks = sorted(p for p in data_dir.glob("*.pak") if not p.name.endswith("_mouth.pak"))
        if not paks:
            return []
        pak_path = paks[0]
    out: list[tuple[str, str, str]] = []
    with zipfile.ZipFile(pak_path, "r") as zf:
        xml_ns, vanilla_ns = _scan_quest_pak_namespaces(zf)
        for name in sorted(zf.namelist()):
            if not (name.startswith("Quests/") and name.endswith(".xml")):
                continue
            in_vanilla = name in vanilla_ns
            xml = zf.read(name).decode("utf-8", errors="replace")
            if "<FaderDialog" not in xml and "<ForcedDialog" not in xml and "<Dialog " not in xml:
                continue
            vdir = xml_ns.get(name, "dialog")
            for rm in RE_RESPONSE.finditer(xml):
                role = html.unescape(rm.group(1))
                if role.startswith("MOONSHINE_DANCE_") or role.startswith("MOONSHINE_MINSTREL"):
                    continue
                tm = RE_TEXT.search(rm.group(2))
                if not tm:
                    continue
                str_name = html.unescape(tm.group(1))
                if in_vanilla and not str_name.startswith("moonshine_names_"):
                    continue
                text = flatten_text(tm.group(2))
                if text:
                    out.append((str_name, role, vdir))
    return out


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
    soul_meta: dict[str, tuple[str, str, str, str]],
    quest_givers: dict[str, str] | None = None,
) -> tuple[list[tuple[str, str, str, str, str]], dict[tuple[str, str], set[str]]]:
    """Return (lines, voice_dirs) from Skald XMLs in the pak.

    lines: sorted list of (string_name, abbr, role, text, soul)
    voice_dirs: maps (string_name, abbr) -> set of KCD2 pak folders (e.g. {'dialog/kutnohorsko'})
    """
    role_to_soul: dict[str, str] = {}
    lines: dict[tuple[str, str], tuple[str, str, str, str, str]] = {}
    voice_dirs: dict[tuple[str, str], set[str]] = {}

    with zipfile.ZipFile(pak_path, "r") as zf:
        xml_ns, vanilla_ns = _scan_quest_pak_namespaces(zf)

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
            in_vanilla = name in vanilla_ns
            xml = zf.read(name).decode("utf-8", errors="replace")
            if "<FaderDialog" not in xml and "<ForcedDialog" not in xml and "<Dialog " not in xml:
                continue
            vdir = xml_ns.get(name, "dialog")
            for rm in RE_RESPONSE.finditer(xml):
                role = html.unescape(rm.group(1))
                if role.startswith("MOONSHINE_DANCE_") or role.startswith("MOONSHINE_MINSTREL"):
                    continue
                body = rm.group(2)
                tm = RE_TEXT.search(body)
                if not tm:
                    continue
                str_name = html.unescape(tm.group(1))
                if in_vanilla and not str_name.startswith("moonshine_names_"):
                    continue
                text = flatten_text(tm.group(2))
                if not text:
                    continue
                if role == "HENRY":
                    soul = ""
                    abbr = HENRY_ABBR
                else:
                    m_qa = re.search(
                        r"_qa_(.+)_(?:g0|g1|about|help|f_flat|f_cha|f_byp|f_pitch|f_acc_r|f_rem|f_cmp_r|f_diag_y|f_diag_n|wl[1-3]_npc|tip_a|tip_dr|a[1-4])(?:_drk)?$",
                        str_name,
                    )
                    if m_qa:
                        soul = m_qa.group(1)
                    else:
                        soul = role_to_soul.get(role, "")
                    if not soul and quest_givers:
                        m_hail = re.search(r"_q_([0-9a-f]{12})_hail$", str_name)
                        if m_hail:
                            soul = quest_givers.get(m_hail.group(1), "")
                    if not soul:
                        m_stall = re.search(r"_stall_(.+)_[0-3]$", str_name)
                        if m_stall:
                            soul = m_stall.group(1)
                    abbr = soul_meta.get(soul, ("", "", "", ""))[0]
                key = (str_name, abbr)
                if key not in lines:
                    lines[key] = (str_name, abbr, role, text, soul)
                    voice_dirs[key] = {vdir}
                else:
                    voice_dirs[key].add(vdir)

    # Expand shared generic NPC QA replies across every active actor abbr so KCD2's
    # <abbr>_<StringName>.ogg lookup finds a matching voice for any speaking NPC.
    shared_npc_suffixes = (
        "_qa_rep_refusal",
        "_qa_beggar_thanks_r",
        "_qa_beggar_thanks_r_drk",
        "_qa_t_deliv_r",
        "_qa_t_msg_r",
        "_qa_t_tab_r",
        "_qa_t_col_r",
        "_qa_t_chk_r",
    )
    rep_soul_by_abbr: dict[str, str] = {}
    for sn_k, (ab_k, _g, _a, _ac) in sorted(soul_meta.items()):
        if ab_k and ab_k != HENRY_ABBR and ab_k not in rep_soul_by_abbr:
            rep_soul_by_abbr[ab_k] = sn_k
    shared_templates: dict[str, tuple[str, str, set[str]]] = {}
    for (sn_s, ab_s), (_sn, _ab, role_s, text_s, _soul_s) in list(lines.items()):
        if role_s != "HENRY" and any(sn_s.endswith(sfx) for sfx in shared_npc_suffixes):
            if sn_s not in shared_templates:
                shared_templates[sn_s] = (role_s, text_s, set(voice_dirs[(sn_s, ab_s)]))
            else:
                shared_templates[sn_s][2].update(voice_dirs[(sn_s, ab_s)])
    for sn_s, (role_s, text_s, vdirs_s) in shared_templates.items():
        for ab_k, rep_soul in rep_soul_by_abbr.items():
            key = (sn_s, ab_k)
            if key not in lines:
                lines[key] = (sn_s, ab_k, role_s, text_s, rep_soul)
                voice_dirs[key] = set(vdirs_s)
            else:
                voice_dirs[key].update(vdirs_s)

    return sorted(lines.values()), voice_dirs


def find_ffmpeg() -> str:
    found = shutil.which("ffmpeg")
    if found:
        return found
    for cand in ("/opt/homebrew/opt/ffmpeg@7/bin/ffmpeg", "/opt/homebrew/bin/ffmpeg", "/usr/local/bin/ffmpeg"):
        if os.path.isfile(cand):
            return cand
    return "ffmpeg"


def measure_mean_volume_db(src: Path) -> float | None:
    """Measure mean_volume (dB) via ffmpeg volumedetect; returns None if unavailable/silent."""
    r = subprocess.run(
        [find_ffmpeg(), "-hide_banner", "-i", str(src), "-af", "volumedetect", "-f", "null", "-"],
        capture_output=True,
        text=True,
    )
    m = re.search(r"mean_volume:\s*(-?\d+(?:\.\d+)?)\s*dB", r.stderr)
    if not m:
        return None
    val = float(m.group(1))
    return None if val <= -90.0 else val


def encode_to_ogg(src: Path, dst: Path, target_mean_db: float | None = None) -> None:
    dst.parent.mkdir(parents=True, exist_ok=True)
    if src.suffix.lower() == ".ogg" and target_mean_db is None:
        shutil.copy2(src, dst)
        return
    cmd = [find_ffmpeg(), "-y", "-loglevel", "error", "-i", str(src)]
    if target_mean_db is not None:
        mean_db = measure_mean_volume_db(src)
        if mean_db is not None:
            gain = max(-6.0, min(14.0, target_mean_db - mean_db))
            cmd += ["-af", f"volume={gain:+.2f}dB,alimiter=limit=0.95:attack=5:release=50"]
    cmd += [
        "-ac",
        "1",
        "-ar",
        "48000",
        "-c:a",
        "libvorbis",
        "-q:a",
        "4",
        str(dst),
    ]
    subprocess.run(cmd, check=True)


def ogg_duration_seconds(ogg_bytes: bytes, sample_rate: int = 48000) -> float:
    """Return duration in seconds from the Vorbis header sample rate + last OggS granule."""
    vidx = ogg_bytes.find(b"\x01vorbis")
    if vidx >= 0 and vidx + 16 <= len(ogg_bytes):
        sr = struct.unpack_from("<I", ogg_bytes, vidx + 12)[0]
        if sr > 0:
            sample_rate = sr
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
    language_code: str = "en-GB",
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
            "voice": {"languageCode": language_code, "name": voice_name, "modelName": model},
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


def pcm24k_to_ogg(pcm_bytes: bytes, dst_ogg: Path) -> None:
    """Encode 24 kHz 16-bit mono PCM (from Gemini TTS API) to 48 kHz mono Vorbis .ogg."""
    tmp = dst_ogg.with_suffix(".ogg.tmp")
    cmd = [
        find_ffmpeg(),
        "-y",
        "-loglevel",
        "error",
        "-f",
        "s16le",
        "-ar",
        "24000",
        "-ac",
        "1",
        "-i",
        "pipe:0",
        "-c:a",
        "libvorbis",
        "-ar",
        "48000",
        "-ac",
        "1",
        "-q:a",
        "1.5",
        "-f",
        "ogg",
        str(tmp),
    ]
    subprocess.run(cmd, input=pcm_bytes, check=True)
    os.replace(tmp, dst_ogg)


def batch_generate_missing_gemini(
    resolved: list[tuple[str, str, str, str, str]],
    soul_meta: dict[str, tuple[str, str, str, str]],
    audio_dir: Path,
    *,
    model: str = "gemini-2.5-flash-preview-tts",
    chunk_size: int = 500,
    limit: int | None = None,
    role_filter: str | None = None,
    accent_filter: str | None = None,
) -> int:
    """50%-off Gemini Developer API Batch TTS (generativelanguage.googleapis.com, needs GEMINI_API_KEY)."""
    api_key = os.environ.get("GEMINI_API_KEY") or os.environ.get("GOOGLE_API_KEY")
    if not api_key:
        key_file = Path.home() / ".config" / "moonshine" / "gemini_api_key"
        if key_file.is_file():
            api_key = key_file.read_text(encoding="utf-8").strip()
    if not api_key:
        raise SystemExit(
            "ERROR: --batch-gemini requires GEMINI_API_KEY (or ~/.config/moonshine/gemini_api_key) "
            "(Vertex AI batchPredictionJobs does not yet support gemini-2.5-flash-tts)."
        )
    audio_dir.mkdir(parents=True, exist_ok=True)
    todo: list[tuple[str, str, str, str, str, str, str]] = []
    for str_name, abbr, role, text, soul in resolved:
        if role_filter == "!HENRY":
            if role == "HENRY":
                continue
        elif role_filter and role != role_filter:
            continue
        _a, gender, age_label, accent = soul_meta.get(soul, ("", "", "", ""))
        eff_accent = "" if role == "HENRY" else accent
        if accent_filter is not None and eff_accent != accent_filter:
            continue
        if find_existing_audio(audio_dir, abbr, str_name) is not None:
            continue
        slot = HENRY_SLOT if role == "HENRY" else voice_slot_for(gender, age_label, soul)
        todo.append((str_name, abbr, role, text, soul, slot, eff_accent))
    if limit is not None:
        todo = todo[:limit]
    if not todo:
        print("Gemini Batch TTS: all matching lines already exist in audio-dir.")
        return 0

    base = "https://generativelanguage.googleapis.com/v1beta"
    if not model.startswith("models/"):
        model = f"models/{model}"
    print(f"Gemini Batch TTS ({model}): submitting {len(todo)} missing line(s) in chunks of {chunk_size} (50% off)...")
    total_ok = 0
    total_fail = 0
    for start in range(0, len(todo), chunk_size):
        chunk = todo[start : start + chunk_size]
        reqs = []
        for idx, (str_name, abbr, _role, text, _soul, slot, accent) in enumerate(chunk):
            gemini_voice, prompt, _lang = gemini_voice_spec(slot, accent, drunk=str_name.endswith("_drk"))
            reqs.append({
                "request": {
                    "contents": [{"role": "user", "parts": [{"text": f"{prompt}\n\n{text}"}]}],
                    "generationConfig": {
                        "responseModalities": ["AUDIO"],
                        "speechConfig": {
                            "voiceConfig": {"prebuiltVoiceConfig": {"voiceName": gemini_voice}}
                        },
                    },
                },
                "metadata": {"key": f"{abbr}_{str_name}"},
            })
        payload = json.dumps({
            "batch": {
                "display_name": f"moonshine-kcd2-tts-{start}",
                "input_config": {"requests": {"requests": reqs}},
            }
        }).encode("utf-8")
        req = urllib.request.Request(
            f"{base}/{model}:batchGenerateContent?key={urllib.parse.quote(api_key)}",
            data=payload,
            headers={"Content-Type": "application/json"},
            method="POST",
        )
        with urllib.request.urlopen(req, timeout=180) as resp:
            op = json.loads(resp.read().decode("utf-8"))
        batch_name = op.get("name", "")
        print(f"  submitted chunk {start // chunk_size + 1} ({len(chunk)} lines): {batch_name}", flush=True)

        # Poll until done
        while True:
            time.sleep(15)
            poll = urllib.request.Request(
                f"{base}/{batch_name}?key={urllib.parse.quote(api_key)}",
                method="GET",
            )
            with urllib.request.urlopen(poll, timeout=60) as resp:
                state_obj = json.loads(resp.read().decode("utf-8"))
            state = state_obj.get("metadata", {}).get("state") or state_obj.get("state") or ""
            done_flag = state_obj.get("done", False)
            if done_flag or state in ("BATCH_STATE_SUCCEEDED", "BATCH_STATE_FAILED", "BATCH_STATE_CANCELLED"):
                break
            print(f"    polling {batch_name}: {state}...", flush=True)

        responses = (
            state_obj.get("response", {}).get("inlinedResponses", {}).get("inlinedResponses")
            or state_obj.get("dest", {}).get("inlinedResponses")
            or []
        )
        for item, r_obj in zip(chunk, responses):
            str_name, abbr, _role, _text, _soul, _slot, _accent = item
            try:
                cand = r_obj["response"]["candidates"][0]["content"]["parts"][0]
                b64 = cand["inlineData"]["data"]
                pcm = base64.b64decode(b64)
                pcm24k_to_ogg(pcm, audio_dir / f"{abbr}_{str_name}.ogg")
                total_ok += 1
            except Exception as exc:
                total_fail += 1
                print(f"    FAILED {abbr}_{str_name}: {exc}", file=sys.stderr)
        print(f"  chunk done: total_ok={total_ok}, total_fail={total_fail}", flush=True)

    print(f"Gemini Batch TTS complete: {total_ok} generated, {total_fail} failed.")
    return 0 if total_fail == 0 else 1


def generate_missing_vertex(
    resolved: list[tuple[str, str, str, str, str]],
    soul_meta: dict[str, tuple[str, str, str, str]],
    audio_dir: Path,
    auth: GCloudAuth | None,
    *,
    model: str = "gemini-2.5-flash-tts",
    workers: int = 12,
    rpm: float = 95.0,
    limit: int | None = None,
    role_filter: str | None = None,
    accent_filter: str | None = None,
) -> int:
    """High-concurrency Vertex AI gemini-2.5-flash-tts generator (Express API key or ADC)."""
    audio_dir.mkdir(parents=True, exist_ok=True)
    api_key = os.environ.get("GEMINI_API_KEY", "").strip()
    backend_tag = "vertex_express" if api_key else "vertex_adc"
    cache_meta = AudioCacheMeta(audio_dir)
    todo: list[tuple[str, str, str, str, str, str, str, str]] = []
    stale_count = 0
    for str_name, abbr, role, text, soul in resolved:
        if role_filter == "!HENRY":
            if role == "HENRY":
                continue
        elif role_filter and role != role_filter:
            continue
        _a, gender, age_label, accent = soul_meta.get(soul, ("", "", "", ""))
        eff_accent = "" if role == "HENRY" else accent
        if accent_filter is not None and eff_accent != accent_filter:
            continue
        slot = HENRY_SLOT if role == "HENRY" else voice_slot_for(gender, age_label, soul)
        g_voice, g_prompt, g_lang = gemini_voice_spec(
            slot, eff_accent, drunk=str_name.endswith("_drk"), target_language=target_language
        )
        fp = audio_fingerprint(
            text=text, slot=slot, voice=g_voice, accent=eff_accent,
            lang=g_lang, prompt=g_prompt, model=model, backend=backend_tag,
        )
        fname = f"{abbr}_{str_name}.ogg"
        existing = find_existing_audio(audio_dir, abbr, str_name)
        if existing is not None:
            ok_fresh, st = cache_meta.is_fresh(fname, fp)
            if ok_fresh:
                continue
            stale_count += 1
        todo.append((str_name, abbr, role, text, soul, slot, eff_accent, fp))
    if limit is not None:
        todo = todo[:limit]
    if not todo:
        print("Vertex Gemini TTS: all matching lines already exist in audio-dir.")
        return 0

    if api_key:
        url = f"https://aiplatform.googleapis.com/v1/publishers/google/models/{model}:generateContent?key={api_key}"
        eff_rpm = rpm
        mode_lbl = "Vertex Express"
    else:
        assert auth is not None
        project = auth.project
        url = (
            f"https://us-central1-aiplatform.googleapis.com/v1/projects/{project}"
            f"/locations/us-central1/publishers/google/models/{model}:generateContent"
        )
        eff_rpm = min(rpm, 105.0)
        mode_lbl = "Vertex ADC"
    limiter = RateLimiter(eff_rpm)
    stale_note = f" ({stale_count} stale invalidated)" if stale_count else ""
    print(f"{mode_lbl} TTS ({model}): generating {len(todo)} line(s){stale_note} with {workers} worker(s) @ {eff_rpm:.0f} RPM...")
    done = 0
    failed = 0
    t_start = time.time()

    def _one(item: tuple[str, str, str, str, str, str, str, str]) -> tuple[str, str | None]:
        str_name, abbr, _role, text, _soul, slot, accent, fp = item
        gemini_voice, prompt, _lang = gemini_voice_spec(slot, accent)
        body = json.dumps({
            "contents": [{"role": "user", "parts": [{"text": f"{prompt}\n\n{text}"}]}],
            "generationConfig": {
                "responseModalities": ["AUDIO"],
                "speechConfig": {
                    "voiceConfig": {"prebuiltVoiceConfig": {"voiceName": gemini_voice}}
                },
            },
        }).encode("utf-8")
        last_err = ""
        for attempt in range(10):
            limiter.wait()
            try:
                headers = {"Content-Type": "application/json"}
                if not api_key:
                    assert auth is not None
                    headers["Authorization"] = f"Bearer {auth.get_token()}"
                req = urllib.request.Request(
                    url,
                    data=body,
                    headers=headers,
                    method="POST",
                )
                with urllib.request.urlopen(req, timeout=120) as resp:
                    data = json.loads(resp.read().decode("utf-8"))
                b64 = data["candidates"][0]["content"]["parts"][0]["inlineData"]["data"]
                fname = f"{abbr}_{str_name}.ogg"
                pcm24k_to_ogg(base64.b64decode(b64), audio_dir / fname)
                cache_meta.record(fname, fp, text=text, slot=slot, accent=accent, backend=backend_tag, model=model)
                return fname, None
            except urllib.error.HTTPError as e:
                last_err = f"HTTP {e.code}: {e.read().decode('utf-8', errors='replace')[:180]}"
                if e.code in (429, 500, 502, 503, 504):
                    time.sleep(min(45.0, 2.5 * (1.5 ** attempt)))
                    continue
                return f"{abbr}_{str_name}.ogg", last_err
            except Exception as e:
                last_err = str(e)
                time.sleep(min(20.0, 2.0 * (attempt + 1)))
        return f"{abbr}_{str_name}.ogg", last_err

    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as ex:
        futs = [ex.submit(_one, item) for item in todo]
        for fut in concurrent.futures.as_completed(futs):
            fname, err = fut.result()
            if err:
                failed += 1
                print(f"  FAILED {fname}: {err}", file=sys.stderr)
            else:
                done += 1
                if done <= 10 or done % 50 == 0 or done + failed == len(todo):
                    elapsed = time.time() - t_start
                    rate = done / max(1.0, elapsed) * 60.0
                    print(f"  [{done + failed}/{len(todo)}] {fname} ({elapsed:.0f}s, {rate:.0f} lines/min)", flush=True)
    cache_meta.save()
    print(f"Vertex Gemini TTS complete: {done} generated, {failed} failed ({time.time() - t_start:.1f}s).")
    return 0 if failed == 0 else 1


def generate_missing_gemini(
    resolved: list[tuple[str, str, str, str, str]],
    soul_meta: dict[str, tuple[str, str, str, str]],
    audio_dir: Path,
    auth: GCloudAuth,
    *,
    model: str,
    workers: int,
    rpm: float,
    limit: int | None,
    role_filter: str | None,
    accent_filter: str | None = None,
    target_language: str = "English",
) -> int:
    audio_dir.mkdir(parents=True, exist_ok=True)
    cache_meta = AudioCacheMeta(audio_dir)
    todo: list[tuple[str, str, str, str, str, str, str, str]] = []
    stale_count = 0
    for str_name, abbr, role, text, soul in resolved:
        if role_filter == "!HENRY":
            if role == "HENRY":
                continue
        elif role_filter and role != role_filter:
            continue
        _a, gender, age_label, accent = soul_meta.get(soul, ("", "", "", ""))
        eff_accent = "" if role == "HENRY" else accent
        if accent_filter is not None and eff_accent != accent_filter:
            continue
        slot = HENRY_SLOT if role == "HENRY" else voice_slot_for(gender, age_label, soul)
        g_voice, g_prompt, g_lang = gemini_voice_spec(
            slot, eff_accent, drunk=str_name.endswith("_drk"), target_language=target_language
        )
        fp = audio_fingerprint(
            text=text, slot=slot, voice=g_voice, accent=eff_accent,
            lang=g_lang, prompt=g_prompt, model=model, backend="cloud_tts",
        )
        fname = f"{abbr}_{str_name}.ogg"
        if find_existing_audio(audio_dir, abbr, str_name) is not None:
            ok_fresh, _st = cache_meta.is_fresh(fname, fp)
            if ok_fresh:
                continue
            stale_count += 1
        todo.append((str_name, abbr, role, text, soul, slot, eff_accent, fp))

    if limit is not None:
        todo = todo[:limit]
    if not todo:
        print("Gemini TTS: all matching lines already exist in audio-dir.")
        return 0

    limiter = RateLimiter(rpm)
    stale_note = f" ({stale_count} stale invalidated)" if stale_count else ""
    print(f"Gemini TTS ({model}): generating {len(todo)} line(s){stale_note} with {workers} worker(s) @ {rpm:.0f} RPM...")
    done = 0
    failed = 0
    t_start = time.time()

    def _one(item: tuple[str, str, str, str, str, str, str, str]) -> tuple[str, str | None]:
        str_name, abbr, _role, text, _soul, slot, accent, fp = item
        gemini_voice, prompt, language_code = gemini_voice_spec(
            slot, accent, drunk=str_name.endswith("_drk"), target_language=target_language
        )
        mp3 = synthesize_gemini_tts(
            auth,
            model=model,
            voice_name=gemini_voice,
            prompt=prompt,
            text=text,
            language_code=language_code,
            encoding="MP3",
            limiter=limiter,
        )
        fname = f"{abbr}_{str_name}.ogg"
        dst_ogg = audio_dir / fname
        with tempfile.NamedTemporaryFile(suffix=".mp3", delete=False) as tf:
            tf.write(mp3)
            tmp_mp3 = Path(tf.name)
        try:
            encode_to_ogg(tmp_mp3, dst_ogg)
        finally:
            tmp_mp3.unlink(missing_ok=True)
        cache_meta.record(fname, fp, text=text, slot=slot, accent=accent, backend="cloud_tts", model=model)
        accent_tag = f", {language_code}" if accent else ""
        return f"{fname} ({slot}/{gemini_voice}{accent_tag})", None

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

    cache_meta.save()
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


IPA_TWO = ("aɪ", "aʊ", "oʊ", "eɪ", "ɔɪ", "əʊ", "ɪə", "eə", "ʊə", "dʒ", "tʃ")
IPA_SOUNDS: dict[str, tuple[str, float]] = {
    "p": ("PBM", 0.6), "b": ("PBM", 0.6), "m": ("PBM", 0.8),
    "f": ("FV", 0.8), "v": ("FV", 0.7),
    "θ": ("TH", 0.7), "ð": ("TH", 0.5),
    "t": ("TD", 0.5), "d": ("TD", 0.5), "n": ("TD", 0.7), "s": ("TD", 0.9), "z": ("TD", 0.8),
    "l": ("TD", 0.7), "ɫ": ("TD", 0.7),
    "ʃ": ("SH", 0.9), "ʒ": ("SH", 0.8), "tʃ": ("SH", 0.9), "dʒ": ("SH", 0.9),
    "k": ("KG", 0.6), "ɡ": ("KG", 0.6), "g": ("KG", 0.6), "ŋ": ("KG", 0.7), "h": ("KG", 0.6),
    "ɹ": ("R", 0.7), "r": ("R", 0.7), "w": ("W", 0.7), "j": ("IY", 0.6),
    "i": ("IY", 1.0), "iː": ("IY", 1.3), "ɪ": ("IY", 0.9), "ɪə": ("IY", 1.3),
    "e": ("EH", 1.0), "ɛ": ("EH", 1.0), "eɪ": ("EH", 1.3), "eə": ("EH", 1.3),
    "æ": ("AA", 1.2), "ʌ": ("AA", 1.0), "ɑ": ("AA", 1.2), "ɑː": ("AA", 1.4),
    "a": ("AA", 1.1), "aɪ": ("AA", 1.4), "aʊ": ("AA", 1.4),
    "ɒ": ("OH", 1.1), "ɔ": ("OH", 1.1), "ɔː": ("OH", 1.4), "ɔɪ": ("OH", 1.4),
    "oʊ": ("OH", 1.3), "əʊ": ("OH", 1.3), "o": ("OH", 1.1),
    "ʊ": ("UW", 0.9), "u": ("UW", 1.1), "uː": ("UW", 1.3), "ʊə": ("UW", 1.3),
    "ə": ("AX", 0.7), "ɚ": ("AX", 1.0), "ɜ": ("AX", 1.0), "ɜː": ("AX", 1.3), "ɝ": ("AX", 1.1),
    "ʔ": ("KG", 0.4), "ɐ": ("AX", 0.7), "ʉ": ("UW", 1.1), "ʉː": ("UW", 1.3), "ɨ": ("IY", 0.9),
}
LETTER_FALLBACK: dict[str, tuple[str, float]] = {
    "p": ("PBM", 0.6), "b": ("PBM", 0.6), "m": ("PBM", 0.8),
    "f": ("FV", 0.8), "v": ("FV", 0.7),
    "t": ("TD", 0.5), "d": ("TD", 0.5), "n": ("TD", 0.7), "s": ("TD", 0.8), "z": ("TD", 0.8), "l": ("TD", 0.7),
    "k": ("KG", 0.6), "c": ("KG", 0.6), "g": ("KG", 0.6), "h": ("KG", 0.6), "q": ("KG", 0.6), "x": ("KG", 0.7),
    "r": ("R", 0.7), "w": ("W", 0.7), "j": ("SH", 0.8), "y": ("IY", 0.7),
    "i": ("IY", 1.0), "e": ("EH", 1.0), "a": ("AA", 1.2), "o": ("OH", 1.2), "u": ("UW", 1.1),
}


def load_lexicon(repo_root: Path) -> dict[str, str]:
    """Load word -> IPA from data/kcd2/voices/lexicon.tsv."""
    lpath = repo_root / "data" / "kcd2" / "voices" / "lexicon.tsv"
    lex: dict[str, str] = {}
    if not lpath.is_file():
        return lex
    for line in lpath.read_text(encoding="utf-8", errors="ignore").splitlines():
        if "\t" not in line or line.startswith("#"):
            continue
        w, ipa = line.split("\t", 1)
        w = w.strip().lower()
        if w and w not in lex:
            lex[w] = ipa.strip()
    return lex


def word_to_visemes(word: str, lexicon: dict[str, str]) -> list[tuple[str, float]]:
    w = re.sub(r"[^a-zA-Z']", "", word).lower()
    if not w:
        return []
    ipa = lexicon.get(w) or lexicon.get(w.strip("'"))
    out: list[tuple[str, float]] = []
    if ipa:
        i = 0
        n = len(ipa)
        while i < n:
            ch = ipa[i]
            if ch in ("ˈ", "ˌ", " ", "ː") or (0x0300 <= ord(ch) <= 0x036F):
                i += 1
                continue
            tok = ch
            i += 1
            if i < n and (tok + ipa[i]) in IPA_TWO:
                tok += ipa[i]
                i += 1
            if i < n and ipa[i] == "ː":
                tok += "ː"
                i += 1
            hit = IPA_SOUNDS.get(tok) or IPA_SOUNDS.get(tok.rstrip("ː")) or IPA_SOUNDS.get(tok[0])
            if hit:
                out.append(hit)
    else:
        for ch in w:
            hit = LETTER_FALLBACK.get(ch)
            if hit:
                out.append(hit)
    return out


def plan_viseme_lipsync(ogg_path: Path, text: str, lexicon: dict[str, str]) -> str:
    """Align text visemes (SIL/PBM/FV/TH/TD/SH/KG/R/W/IY/EH/AA/OH/UW/AX) to actual Ogg speech stretches."""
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
    n_samp = len(raw) // 2
    samples = struct.unpack(f"<{n_samp}h", raw[: n_samp * 2])
    step = 0.05  # 50ms audio framing
    win = int(8000 * step)
    rms = [
        math.sqrt(sum(s * s for s in samples[i : i + win]) / max(1, len(samples[i : i + win])))
        for i in range(0, len(samples), win)
    ]
    if not rms:
        return ""
    peak = max(rms)
    if peak < 200.0:
        return "V:0.00:SIL"
    sil_thresh = max(260.0, min(400.0, peak * 0.075))
    is_speech = [r >= sil_thresh for r in rms]

    # Segment into speech stretches and pauses (>= 0.25s = 5 frames of 50ms)
    n = len(rms)
    segs: list[tuple[bool, float, float]] = []
    i = 0
    while i < n:
        if not is_speech[i]:
            j = i
            while j < n and not is_speech[j]:
                j += 1
            if (j - i) >= 5 or i == 0 or j == n:
                segs.append((False, i * step, j * step))
            else:
                if segs and segs[-1][0]:
                    segs[-1] = (True, segs[-1][1], j * step)
                else:
                    segs.append((True, i * step, j * step))
            i = j
        else:
            j = i
            while j < n and is_speech[j]:
                j += 1
            if segs and segs[-1][0]:
                segs[-1] = (True, segs[-1][1], j * step)
            else:
                segs.append((True, i * step, j * step))
            i = j

    # Convert text to weighted visemes
    vis_list: list[tuple[str, float]] = []
    for tok in text.split():
        vis_list.extend(word_to_visemes(tok, lexicon))
    if not vis_list:
        return ""

    speech_segs = [(a, b) for sp, a, b in segs if sp and (b - a) >= 0.05]
    total_speech_sec = sum(b - a for a, b in speech_segs)
    if total_speech_sec <= 0.05:
        return "V:0.00:SIL"
    total_w = sum(w for _, w in vis_list)

    # Visual salience: when two phonemes fall within the 0.11s blend window, keep the
    # visually prominent shape (open vowels > labials/rounded > neutral/alveolar) instead
    # of letting a leading consonant swallow the stressed vowel right after it.
    vis_prio = {
        "AA": 3, "OH": 3, "EH": 3, "UW": 3, "IY": 3,
        "PBM": 2, "FV": 2, "W": 2, "SH": 2, "R": 2,
        "AX": 1, "TD": 1, "TH": 1, "KG": 1,
        "SIL": 0,
    }

    # Map cumulative phoneme weight onto cumulative speech time, inserting SIL on real audio pauses
    events: list[tuple[float, str]] = []
    vi = 0
    acc_w = 0.0
    acc_sp = 0.0
    for sp, a, b in segs:
        if not sp:
            if not events or events[-1][1] != "SIL":
                events.append((a, "SIL"))
            continue
        seg_end_sp = acc_sp + (b - a)
        while vi < len(vis_list):
            v_start_sp = (acc_w / total_w) * total_speech_sec
            if v_start_sp >= seg_end_sp - 1e-6:
                break
            t = a + max(0.0, v_start_sp - acc_sp)
            vis, w = vis_list[vi]
            if not events or events[-1][1] == "SIL":
                events.append((t, vis))
            elif (t - events[-1][0]) >= 0.11:
                if events[-1][1] != vis:
                    events.append((t, vis))
            elif vis_prio.get(vis, 1) > vis_prio.get(events[-1][1], 1):
                events[-1] = (events[-1][0], vis)
            acc_w += w
            vi += 1
        acc_sp = seg_end_sp

    end_t = n * step
    if not events or events[-1][1] != "SIL":
        events.append((max(0.0, end_t - 0.10), "SIL"))

    return "V:" + ",".join(f"{t:.2f}:{v}" for t, v in events)


def load_facial_pools(repo_root: Path) -> dict[str, list[tuple[str, float, list[int], list[float]]]]:
    """Load tmck (male/Henry) and aals (female) 100ms mouth tracks from data/kcd2/voices/facials.txt."""
    fpath = repo_root / "data" / "kcd2" / "voices" / "facials.txt"
    pools: dict[str, list[tuple[str, float, list[int], list[float]]]] = {"male": [], "female": []}
    if not fpath.is_file():
        return pools
    for line in fpath.read_text(encoding="utf-8").splitlines():
        if not line or line.startswith("#"):
            continue
        parts = line.split()
        if len(parts) < 4:
            continue
        actor, stem, sec_s, track_s = parts[0], parts[1], parts[2], parts[3]
        if actor not in ("tmck", "aals"):
            continue
        sec = float(sec_s)
        if sec < 1.0:
            continue
        digs = [int(c) for c in track_s]
        if max(digs) < 3:
            continue
        norm = [d / 9.0 for d in digs]
        pools["female" if actor == "aals" else "male"].append((stem, sec, digs, norm))
    return pools


def plan_syllable_lipsync(
    ogg_path: Path,
    is_female: bool,
    pools: dict[str, list[tuple[str, float, list[int], list[float]]]],
) -> str:
    """Match an Ogg's 100ms speech-energy contour to the best-correlating shipped KCD2 facial clips + rests."""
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
    n_samp = len(raw) // 2
    samples = struct.unpack(f"<{n_samp}h", raw[: n_samp * 2])
    win = 800  # 100ms @ 8 kHz
    rms = [
        math.sqrt(sum(s * s for s in samples[i : i + win]) / max(1, len(samples[i : i + win])))
        for i in range(0, len(samples), win)
    ]
    if not rms:
        return ""

    # Normalize log-RMS speech energy to [0, 1]
    peak = max(rms)
    if peak < 200.0:
        return f"R:{len(rms) * 0.1:.2f}"
    log_peak = math.log1p(peak)
    aud = [math.log1p(r) / log_peak for r in rms]
    # Speech vs pause: silence if RMS < 320 (or < 6% of peak)
    sil_thresh = max(280.0, min(420.0, peak * 0.08))
    is_speech = [r >= sil_thresh for r in rms]

    # Segment into speech stretches and pauses (>= 3 frames = 0.30s of silence becomes a shut rest)
    n = len(rms)
    segs: list[tuple[bool, int, int]] = []
    i = 0
    while i < n:
        if not is_speech[i]:
            j = i
            while j < n and not is_speech[j]:
                j += 1
            if (j - i) >= 3 or i == 0 or j == n:
                segs.append((False, i, j))
            else:
                # Short <0.30s dip stays part of speech so brief stops don't chop clips
                if segs and segs[-1][0]:
                    segs[-1] = (True, segs[-1][1], j)
                else:
                    segs.append((True, i, j))
            i = j
        else:
            j = i
            while j < n and is_speech[j]:
                j += 1
            if segs and segs[-1][0]:
                segs[-1] = (True, segs[-1][1], j)
            else:
                segs.append((True, i, j))
            i = j

    pool = pools.get("female" if is_female else "male") or pools.get("male") or []
    if not pool:
        return ""

    plan_parts: list[str] = []
    last_clip = ""
    for speaking, a, b in segs:
        length = b - a
        if length <= 0:
            continue
        if not speaking:
            plan_parts.append(f"R:{length * 0.1:.2f}")
            last_clip = "R"
            continue
        # Subdivide speech stretch into ~1.0s-1.6s windows and pick best-correlating clip for each
        pos = a
        while pos < b:
            rem = b - pos
            if rem > 18:
                n_chunks = max(2, int(round(rem / 13.0)))
                w = max(8, min(16, int(round(rem / n_chunks))))
            else:
                w = rem
            target = aud[pos : pos + w]
            t_mean = sum(target) / w
            t_var = sum((x - t_mean) ** 2 for x in target)
            t_std = math.sqrt(t_var) if t_var > 1e-6 else 1.0

            best_score = -1e9
            best_stem = ""
            for stem, _sec, digs, norm in pool:
                if stem == last_clip or len(norm) < w:
                    continue
                sub_n = norm[:w]
                sub_d = digs[:w]
                c_mean = sum(sub_n) / w
                c_var = sum((x - c_mean) ** 2 for x in sub_n)
                c_std = math.sqrt(c_var) if c_var > 1e-6 else 1.0
                # Pearson correlation of syllable contour
                r = sum((x - t_mean) * (y - c_mean) for x, y in zip(target, sub_n)) / (w * t_std * c_std)
                # Penalize closed mouth (d <= 2) during loud speech frames (target >= 0.55)
                dead_pen = sum(1 for x, d in zip(target, sub_d) if x >= 0.55 and d <= 2) / float(w)
                # Reward matching overall openness amplitude
                amp_err = sum(abs(x - y) for x, y in zip(target, sub_n)) / float(w)
                score = 1.2 * r - 1.5 * dead_pen - 0.5 * amp_err
                if score > best_score:
                    best_score = score
                    best_stem = stem
            if not best_stem:
                # Fallback if window > longest clip in pool
                best_stem = next((st for st, *_ in pool if st != last_clip), pool[0][0])
            plan_parts.append(f"{best_stem}:{w * 0.1:.2f}")
            last_clip = best_stem
            pos += w

    return ",".join(plan_parts)


def append_manifest_to_data_pak(
    data_pak: Path,
    baked_durations: dict[str, float],
    baked_plans: dict[str, str] | None = None,
) -> None:
    manifest_name = "Localization/moonshine_baked_voice.txt"
    lua_name = "Scripts/mods/moonshine_baked_voice.lua"
    plans = baked_plans or {}
    rows = []
    lua_rows = ["MoonshineBakedVoice = {}"]
    keys = sorted(baked_durations)
    for k in keys:
        pl = plans.get(k, "")
        dur = baked_durations[k]
        rows.append(f"{k}\t{dur:.2f}" + (f"\t{pl}" if pl else ""))
    # Emit in 500-entry chunks so LuaJIT never hits its 65,536-constant-per-chunk limit.
    for start in range(0, len(keys), 500):
        lua_rows.append("(function(t)")
        for k in keys[start : start + 500]:
            pl = plans.get(k, "")
            dur = baked_durations[k]
            k_esc = k.replace("\\", "\\\\").replace('"', '\\"')
            pl_esc = pl.replace("\\", "\\\\").replace('"', '\\"')
            lua_rows.append(f't["{k_esc}"]={{{dur:.2f},"{pl_esc}"}}')
        lua_rows.append("end)(MoonshineBakedVoice);")
    lua_rows.append("")
    manifest_bytes = ("\n".join(rows) + ("\n" if rows else "")).encode("utf-8")
    lua_bytes = "\n".join(lua_rows).encode("utf-8")
    entries: list[tuple[str, bytes]] = []
    with zipfile.ZipFile(data_pak, "r") as zf:
        for info in zf.infolist():
            if info.filename in (manifest_name, lua_name):
                continue
            entries.append((info.filename, zf.read(info.filename)))
    entries.append((manifest_name, manifest_bytes))
    entries.append((lua_name, lua_bytes))
    write_stored_pak(data_pak, entries)


def main() -> int:
    ap = argparse.ArgumentParser(description="Bake KCD2 Localization/English.pak voice audio.")
    ap.add_argument("--mod-dir", type=Path, default=None, help="Built mod output folder")
    ap.add_argument("--db", type=Path, default=None, help="Path to npcs.sqlite")
    ap.add_argument("--audio-dir", type=Path, default=None,
                    help="Directory containing <abbr>_<StringName>.{ogg,wav,opus} or <StringName>.{ogg,wav}")
    ap.add_argument("--language", default="English", help="KCD2 localization language (default: English)")
    ap.add_argument(
        "--only-translated",
        action="store_true",
        help="For non-English --language, skip lines whose localized text is still identical to English",
    )
    ap.add_argument("--report", action="store_true", help="Report line counts and estimated pak size without baking")
    ap.add_argument("--check-cache", action="store_true", help="Audit _audio_cache_meta.json (fresh/stale/legacy/missing) without generating")
    ap.add_argument("--generate-gemini", action="store_true",
                    help="Synthesize missing lines into --audio-dir via Google Cloud Gemini TTS")
    ap.add_argument("--batch-gemini", action="store_true",
                    help="Synthesize missing lines via 50%%-off Gemini Developer API Batch (needs GEMINI_API_KEY)")
    ap.add_argument("--batch-chunk-size", type=int, default=500,
                    help="Max lines per Gemini Batch job (default: 500)")
    ap.add_argument("--generate-vertex", action="store_true",
                    help="Synthesize missing lines via Vertex AI gemini-2.5-flash-tts")
    ap.add_argument("--generate-dual", action="store_true",
                    help="Split missing lines 50/50 across Vertex Express (~95 RPM) + Cloud TTS (~105 RPM) concurrently")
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
    ap.add_argument("--string-filter", default=None,
                    help="Only generate lines whose StringName contains this substring (e.g. _stall_)")
    ap.add_argument("--accent-filter", default=None,
                    help="Only generate lines for NPCs with this accent (e.g. german)")
    ap.add_argument("--skip-henry", action="store_true",
                    help="Skip HENRY lines when generating via Gemini (Henry is voiced by local Phonon spencer)")
    ap.add_argument("--no-pack", action="store_true",
                    help="Skip writing Localization/<language>.pak after generating audio")
    ap.add_argument("--manifest-only", action="store_true",
                    help="Update Scripts/mods/moonshine_baked_voice.lua and Localization/moonshine_baked_voice.txt in Data/moonshine_names.pak from --audio-dir without repacking Localization/<language>.pak")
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

    if args.language != "English":
        loc_pak = args.mod_dir / "Localization" / f"{args.language}_xml.pak"
        if not loc_pak.is_file():
            raise SystemExit(f"missing {loc_pak} (build mod with --translations-dir first)")
        loc_texts = load_localized_xml_texts(loc_pak)
        overlaid = []
        translated_cnt = 0
        for sn, ab, role, en_txt, soul in lines:
            loc_txt = loc_texts.get(sn, en_txt)
            is_tr = loc_txt.strip() != en_txt.strip()
            if is_tr:
                translated_cnt += 1
            if args.only_translated and not is_tr:
                continue
            overlaid.append((sn, ab, role, loc_txt, soul))
        print(
            f"Localization overlay ({args.language}_xml.pak): {translated_cnt} translated line(s)"
            + (f" (--only-translated -> {len(overlaid)} queued)" if args.only_translated else "")
        )
        lines = overlaid

    resolved = [l for l in lines if l[1]]
    unresolved = [l for l in lines if not l[1]]
    if args.string_filter:
        resolved = [l for l in resolved if args.string_filter in l[0]]
        unresolved = [l for l in unresolved if args.string_filter in l[0]]
    total_chars = sum(len(l[3]) for l in resolved)
    est_sec = total_chars / 14.0
    est_mb = est_sec * 54000 / 8 / (1024 * 1024)

    german_lines = sum(
        1 for _sn, _ab, role, _txt, soul in resolved
        if role != "HENRY" and soul_meta.get(soul, ("", "", "", ""))[3] == "german"
    )
    print(f"Skald voiced lines: {len(lines)} total, {len(resolved)} resolved abbr, {len(unresolved)} unresolved ({german_lines} German-accented)")
    print(f"Estimated speech: ~{est_sec / 60.0:.1f} min (~{est_mb:.1f} MB Ogg @ 54 kb/s)")

    if args.check_cache and args.audio_dir is not None:
        cm = AudioCacheMeta(args.audio_dir)
        counts = {"hit": 0, "legacy": 0, "stale": 0, "missing": 0}
        for sn, ab, role, txt, soul in resolved:
            if role == "HENRY":
                continue
            _a, g, al, ac = soul_meta.get(soul, ("", "", "", ""))
            sl = voice_slot_for(g, al, soul)
            gv, gp, gl = gemini_voice_spec(sl, ac, drunk=sn.endswith("_drk"))
            backend_exp = "cloud_tts" if (ac == "german" or soul_hash(soul) % 2 == 1) else "vertex_express"
            fp = audio_fingerprint(
                text=txt, slot=sl, voice=gv, accent=ac, lang=gl,
                prompt=gp, model=args.gemini_model, backend=backend_exp,
            )
            fname = f"{ab}_{sn}.ogg"
            if find_existing_audio(args.audio_dir, ab, sn) is None:
                counts["missing"] += 1
            else:
                _, st = cm.is_fresh(fname, fp)
                counts[st] += 1
        print(f"Audio cache audit ({args.audio_dir}): {counts}")
        return 0

    if args.report or args.audio_dir is None:
        return 0

    audio_dir: Path = args.audio_dir
    # Henry (tmck_) uses local Phonon `spencer` ONLY in English; all non-English languages
    # use Gemini TTS for every role including Henry.
    use_phonon_henry = args.language == "English"
    if use_phonon_henry:
        eff_role = "!HENRY" if not args.role_filter else ("__NONE__" if args.role_filter == "HENRY" else args.role_filter)
    else:
        eff_role = args.role_filter
    any_gen = args.batch_gemini or args.generate_dual or args.generate_vertex or args.generate_gemini
    if use_phonon_henry and any_gen and not args.skip_henry and args.role_filter in (None, "HENRY") and not args.accent_filter:
        missing_henry = [
            it for it in resolved
            if it[2] == "HENRY" and it[1] and not it[0].endswith("_silent")
            and find_existing_audio(audio_dir, it[1], it[0]) is None
        ]
        if missing_henry:
            henry_cmd = [
                sys.executable, str(repo_root / "scripts" / "bake_henry_phonon.py"),
                "--mod-dir", str(args.mod_dir),
                "--db", str(args.db),
                "--audio-dir", str(audio_dir),
            ]
            if args.string_filter:
                henry_cmd += ["--string-filter", args.string_filter]
            if args.limit is not None:
                henry_cmd += ["--limit", str(args.limit)]
            rc_h = subprocess.call(henry_cmd)
            if rc_h != 0 and args.no_pack:
                return rc_h
    if eff_role == "__NONE__":
        if args.no_pack:
            return 0
    elif args.batch_gemini:
        rc = batch_generate_missing_gemini(
            resolved,
            soul_meta,
            audio_dir,
            model=args.gemini_model if "preview" in args.gemini_model else "gemini-2.5-flash-preview-tts",
            chunk_size=args.batch_chunk_size,
            limit=args.limit,
            role_filter=eff_role,
            accent_filter=args.accent_filter,
        )
        if rc != 0 and args.no_pack:
            return rc
    elif args.generate_dual:
        has_key = bool(os.environ.get("GEMINI_API_KEY", "").strip())
        auth_cloud = GCloudAuth(args.gcp_project)
        auth_vertex = None if has_key else auth_cloud
        # Partition by NPC soul (never mixing backends within the same NPC!).
        # All German-accented NPCs route consistently to Cloud TTS (matching existing Dec 9-10 lines).
        half_vertex = []
        half_cloud = []
        for item in resolved:
            _sn, _ab, _role, _txt, soul = item
            ac = soul_meta.get(soul, ("", "", "", ""))[3]
            if ac == "german" or (soul_hash(soul or _sn) % 2 == 1):
                half_cloud.append(item)
            else:
                half_vertex.append(item)
        lim_v = (args.limit + 1) // 2 if args.limit is not None else None
        lim_c = args.limit // 2 if args.limit is not None else None
        print(
            f"Dual-bucket TTS (per-NPC affinity): Vertex ({'Express' if has_key else 'ADC'} @ 95 RPM) "
            f"+ Cloud TTS (@ 105 RPM, all German NPCs)...",
            flush=True,
        )
        with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
            fv = pool.submit(
                generate_missing_vertex,
                half_vertex, soul_meta, audio_dir, auth_vertex,
                model=args.gemini_model, workers=12, rpm=95.0,
                limit=lim_v, role_filter=eff_role, accent_filter=args.accent_filter,
            )
            fc = pool.submit(
                generate_missing_gemini,
                half_cloud, soul_meta, audio_dir, auth_cloud,
                model=args.gemini_model, workers=14, rpm=105.0,
                limit=lim_c, role_filter=eff_role, accent_filter=args.accent_filter,
            )
            rc_v, rc_c = fv.result(), fc.result()
        rc = 0 if (rc_v == 0 and rc_c == 0) else 1
        if rc != 0 and args.no_pack:
            return rc
    elif args.generate_vertex:
        has_key = bool(os.environ.get("GEMINI_API_KEY", "").strip())
        auth = None if has_key else GCloudAuth(args.gcp_project)
        rc = generate_missing_vertex(
            resolved,
            soul_meta,
            audio_dir,
            auth,
            model=args.gemini_model,
            workers=max(args.gemini_workers, 12),
            rpm=args.gemini_rpm if args.gemini_rpm != 48.0 else 95.0,
            limit=args.limit,
            role_filter=eff_role,
            accent_filter=args.accent_filter,
        )
        if rc != 0 and args.no_pack:
            return rc
    elif args.generate_gemini:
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
            role_filter=eff_role,
            accent_filter=args.accent_filter,
            target_language=args.language,
        )
        if rc != 0 and args.no_pack:
            return rc

    if args.no_pack:
        return 0

    if not audio_dir.is_dir():
        raise SystemExit(f"missing --audio-dir {audio_dir}")

    lexicon = load_lexicon(repo_root)
    cache_path = audio_dir / "_lipsync_cache.json"
    ls_cache: dict[str, list] = {}
    if cache_path.is_file():
        try:
            ls_cache = json.loads(cache_path.read_text(encoding="utf-8"))
        except Exception:
            ls_cache = {}
    cache_dirty = False
    entries: list[tuple[str, bytes]] = []
    baked_durations: dict[str, float] = {}
    baked_plans: dict[str, str] = {}
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        footsteps_wav: Path | None = None
        plan_jobs: list[tuple[str, str, int, int, Path, str]] = []
        for str_name, abbr, _role, text, _soul in resolved:
            src = find_existing_audio(audio_dir, abbr, str_name)
            if src is None:
                continue
            if args.manifest_only:
                out_ogg = src
                ogg_bytes = out_ogg.read_bytes() if out_ogg.suffix.lower() == ".ogg" else b""
                baked_durations[str_name] = ogg_duration_seconds(ogg_bytes) if ogg_bytes else 0.0
            else:
                if str_name in CELLAR_FOOTSTEPS_KEYS:
                    out_ogg = tmp_dir / f"{abbr}_{str_name}.ogg"
                    if footsteps_wav is None:
                        footsteps_wav = tmp_dir / "cellar_footsteps.wav"
                        synthesize_cellar_footsteps_wav(footsteps_wav)
                    mix_cellar_footsteps(src, footsteps_wav, out_ogg)
                elif src.suffix.lower() == ".ogg":
                    out_ogg = src
                else:
                    out_ogg = tmp_dir / f"{abbr}_{str_name}.ogg"
                    encode_to_ogg(src, out_ogg)
                ogg_bytes = out_ogg.read_bytes()
                vdirs = sorted(voice_dirs.get((str_name, abbr), {"dialog"}))
                for vdir in vdirs:
                    entries.append((f"{vdir}/{abbr}_{str_name}.ogg", ogg_bytes))
                baked_durations[str_name] = ogg_duration_seconds(ogg_bytes)
            ckey = f"{abbr}_{str_name}"
            st = out_ogg.stat()
            cached = ls_cache.get(ckey)
            if isinstance(cached, list) and len(cached) == 3 and cached[0] == st.st_size and cached[1] == int(st.st_mtime):
                baked_plans[str_name] = cached[2]
            else:
                plan_jobs.append((str_name, ckey, st.st_size, int(st.st_mtime), out_ogg, text))

        if plan_jobs:
            with concurrent.futures.ThreadPoolExecutor(max_workers=8) as ex:
                futs = {ex.submit(plan_viseme_lipsync, p, txt, lexicon): (k, ck, sz, mt) for k, ck, sz, mt, p, txt in plan_jobs}
                for fut in concurrent.futures.as_completed(futs):
                    k, ck, sz, mt = futs[fut]
                    try:
                        res = fut.result()
                        baked_plans[k] = res
                        ls_cache[ck] = [sz, mt, res]
                        cache_dirty = True
                    except Exception:
                        pass
    if cache_dirty:
        try:
            cache_path.write_text(json.dumps(ls_cache), encoding="utf-8")
        except Exception:
            pass

    if args.manifest_only:
        if not baked_durations:
            print(f"No matching audio files found in {audio_dir}; manifest not updated.")
            return 0
        append_manifest_to_data_pak(data_pak, baked_durations, baked_plans)
        print(f"Updated baked voice manifest in {data_pak} ({len(baked_durations)} lines, --manifest-only).")
        return 0

    if not entries:
        print(f"No matching audio files found in {audio_dir}; Localization/{args.language}.pak not written.")
        return 0

    # CryEngine rejects any single .pak >= 2 GiB ("Too big PAK file"). Split into
    # <Language>-part0.pak, <Language>-part1.pak, ... (matching KCD2's shipped
    # english-part0..3.pak) whenever the payload exceeds 1.85 GB.
    loc_dir = args.mod_dir / "Localization"
    max_part_bytes = 1_850_000_000
    total_bytes = sum(len(data) + len(name.encode("utf-8")) + 128 for name, data in entries)
    single_pak = loc_dir / f"{args.language}.pak"
    for old_part in loc_dir.glob(f"{args.language}-part*.pak"):
        old_part.unlink()

    if total_bytes <= max_part_bytes:
        write_stored_pak(single_pak, entries)
        size_mb = single_pak.stat().st_size / (1024 * 1024)
        print(f"Wrote {single_pak} ({len(entries)} lines, {size_mb:.1f} MB) and updated baked voice manifest.")
    else:
        if single_pak.exists():
            single_pak.unlink()
        parts: list[list[tuple[str, bytes]]] = [[]]
        cur = 0
        for name, data in entries:
            est = len(data) + len(name.encode("utf-8")) + 128
            if parts[-1] and cur + est > max_part_bytes:
                parts.append([])
                cur = 0
            parts[-1].append((name, data))
            cur += est
        for idx, part_entries in enumerate(parts):
            part_pak = loc_dir / f"{args.language}-part{idx}.pak"
            write_stored_pak(part_pak, part_entries)
            size_mb = part_pak.stat().st_size / (1024 * 1024)
            print(f"Wrote {part_pak} ({len(part_entries)} lines, {size_mb:.1f} MB)")
        print(f"Updated baked voice manifest ({len(entries)} lines across {len(parts)} parts).")
    append_manifest_to_data_pak(data_pak, baked_durations, baked_plans)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
