#!/usr/bin/env bash
# Incremental multi-language updater for Moonshine AI (KCD2).
#
# Updates only new or changed lines using SHA-256 checkpoints:
#   1. Translations (15 non-English languages): tools/translate_dialog.py (--scope quests + tier2)
#      using claude-sonnet-5-6 + official KCD2 glossaries -> build/translations/<Language>.tsv.
#   2. Mod rebuild + Layer 1 QA (15 *_xml.pak files): scripts/build_mod.sh + tools/eval_i18n.py layer1.
#   3. Non-English voice paks (German, Czech, French, Spanish, Japanese): scripts/bake_voice_pak.py
#      using _audio_cache_meta.json fingerprints so only new/edited clips call Gemini TTS.
#
# Usage:
#   scripts/update_i18n.sh                           # full incremental update (translations + build + 5 voice paks)
#   scripts/update_i18n.sh --translations-only       # step 1 only (before build_mod.sh in release.sh)
#   scripts/update_i18n.sh --voices-only --mod-dir D # step 2 QA + step 3 voice paks against existing mod dir D
#   scripts/update_i18n.sh --no-voices               # translations + build + Layer 1 QA only
#   scripts/update_i18n.sh --db PATH                 # override npcs.sqlite path

set -euo pipefail

here="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$here"

db=""
mod_dir="/tmp/moonshine_names_out"
do_translations=1
do_build=1
do_qa=1
do_voices=1
model="${MOONSHINE_TRANSLATE_MODEL:-claude-sonnet-5-6}"
translate_workers="${MOONSHINE_TRANSLATE_WORKERS:-3}"
lang_parallel="${MOONSHINE_LANG_PARALLEL:-5}"
gemini_workers="${MOONSHINE_GEMINI_WORKERS:-6}"
gemini_rpm="${MOONSHINE_GEMINI_RPM:-35}"

while (( $# )); do
    case "$1" in
        --db) db="$2"; shift 2 ;;
        --mod-dir) mod_dir="$2"; shift 2 ;;
        --translations-only) do_translations=1; do_build=0; do_qa=0; do_voices=0; shift ;;
        --voices-only) do_translations=0; do_build=0; do_qa=1; do_voices=1; shift ;;
        --no-voices) do_voices=0; shift ;;
        --no-build) do_build=0; shift ;;
        --model) model="$2"; shift 2 ;;
        -h|--help) sed -n '2,20p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "Unknown option: $1" >&2; exit 2 ;;
    esac
done

# Resolve DB the same way scripts/build_mod.sh does (prefer fresher sibling DB unless MOONSHINE_DB is set)
if [[ -z "$db" ]]; then
    if [[ -n "${MOONSHINE_DB:-}" ]]; then
        db="$MOONSHINE_DB"
    elif [[ -f "$here/../moonshine-voice-characters/data/kcd2/npcs.sqlite" ]] && \
         [[ ! -f "$here/data/kcd2/npcs.sqlite" || "$here/../moonshine-voice-characters/data/kcd2/npcs.sqlite" -nt "$here/data/kcd2/npcs.sqlite" ]]; then
        db="$here/../moonshine-voice-characters/data/kcd2/npcs.sqlite"
    else
        db="$here/data/kcd2/npcs.sqlite"
    fi
fi

[[ -f "$db" ]] || { echo "ERROR: npcs.sqlite not found at $db" >&2; exit 1; }

# 15 non-English KCD2 localization languages: "code:Kcd2LanguageName"
ALL_LANGS=(
    "de:German"
    "cs:Czech"
    "fr:French"
    "es:Spanish"
    "ja:Japanese"
    "it:Italian"
    "pl:Polish"
    "pt-BR:Portuguese"
    "ko:Korean"
    "zh-Hans:Chineses"
    "zh-Hant:Chineset"
    "ru:Russian"
    "uk:Ukrainian"
    "tr:Turkish"
    "vi:Vietnamese"
)

# 5 non-English KCD2 voice dub languages: "code:Kcd2LanguageName"
VOICE_LANGS=(
    "de:German"
    "cs:Czech"
    "fr:French"
    "es:Spanish"
    "ja:Japanese"
)

if (( do_translations )); then
    mkdir -p build/translations
    echo "=== [i18n 1/3] Incremental translation update across ${#ALL_LANGS[@]} languages (db=$db, parallel=$lang_parallel) ==="
    update_one_lang() {
        local code="$1" kcd_name="$2"
        local gloss="build/glossaries/${code}.json"
        local gloss_arg=()
        [[ -f "$gloss" ]] && gloss_arg=(--glossary "$gloss")

        echo "  -> $kcd_name ($code): quests + tier2"
        python3 tools/translate_dialog.py \
            --db "$db" --lang "$code" --scope quests \
            --provider anthropic --model "$model" \
            --workers "$translate_workers" \
            "${gloss_arg[@]}" \
            --out "build/translations/${code}_quests.jsonl"

        python3 tools/translate_dialog.py \
            --db "$db" --lang "$code" --scope tier2 \
            --provider anthropic --model "$model" \
            --workers "$translate_workers" \
            "${gloss_arg[@]}" \
            --out "build/translations/${code}_tier2.jsonl"

        # Merge quests + tier2 JSONLs into build/translations/<Kcd2Name>.tsv
        # (later lines win so newly re-translated batches cleanly replace older ones).
        python3 - "$code" "$kcd_name" <<'PY'
import json, sys
from pathlib import Path

code, kcd_name = sys.argv[1], sys.argv[2]
tdir = Path("build/translations")
merged: dict[str, str] = {}
for suf in ("tier2", "quests"):
    p = tdir / f"{code}_{suf}.jsonl"
    if not p.is_file():
        continue
    for ln in p.read_text(encoding="utf-8").splitlines():
        if not ln.strip():
            continue
        obj = json.loads(ln)
        for it in obj.get("items", []):
            en = it.get("en", "")
            tg = it.get("target", "")
            if en and tg:
                merged[en] = tg

def esc(s: str) -> str:
    return s.replace("\\", "\\\\").replace("\t", "\\t").replace("\n", "\\n").replace("\r", "\\r")

out_tsv = tdir / f"{kcd_name}.tsv"
with out_tsv.open("w", encoding="utf-8", newline="\n") as f:
    for en, tg in merged.items():
        f.write(f"{esc(en)}\t{esc(tg)}\n")
print(f"     exported {len(merged)} strings -> {out_tsv}")
PY
    }

    pids=()
    for entry in "${ALL_LANGS[@]}"; do
        code="${entry%%:*}"
        kcd_name="${entry##*:}"
        update_one_lang "$code" "$kcd_name" &
        pids+=("$!")
        if (( ${#pids[@]} >= lang_parallel )); then
            for pid in "${pids[@]}"; do wait "$pid"; done
            pids=()
        fi
    done
    for pid in ${pids[@]+"${pids[@]}"}; do wait "$pid"; done
fi

if (( do_build )); then
    echo "=== [i18n 2/3] Rebuilding mod with updated translations ($mod_dir) ==="
    scripts/build_mod.sh "$mod_dir"
fi

if (( do_qa )); then
    echo "=== [i18n QA] Verifying Layer 1 invariants across 15 non-English *_xml.pak files ==="
    en_pak="$mod_dir/Localization/English_xml.pak"
    [[ -f "$en_pak" ]] || { echo "ERROR: missing $en_pak" >&2; exit 1; }
    for entry in "${ALL_LANGS[@]}"; do
        code="${entry%%:*}"
        kcd_name="${entry##*:}"
        pak="$mod_dir/Localization/${kcd_name}_xml.pak"
        gloss="build/glossaries/${code}.json"
        gloss_arg=()
        [[ -f "$gloss" ]] && gloss_arg=(--glossary "$gloss")
        python3 tools/eval_i18n.py layer1 \
            --language "$code" --pak "$pak" --en-pak "$en_pak" \
            --allow-english-fallback \
            "${gloss_arg[@]}"
    done
fi

if (( do_voices )); then
    echo "=== [i18n 3/3] Incremental Gemini TTS voice bake & pack (${#VOICE_LANGS[@]} languages) ==="
    # Step A: generate any missing/stale .ogg clips in parallel across languages (each @ 35 RPM)
    pids=()
    for entry in "${VOICE_LANGS[@]}"; do
        code="${entry%%:*}"
        kcd_name="${entry##*:}"
        echo "  -> checking/generating $kcd_name ($code) into build/tier1_baked_audio_${code}"
        python3 scripts/bake_voice_pak.py \
            --mod-dir "$mod_dir" --db "$db" \
            --language "$kcd_name" --only-translated \
            --audio-dir "build/tier1_baked_audio_${code}" \
            --generate-gemini --gemini-workers "$gemini_workers" --gemini-rpm "$gemini_rpm" \
            --no-pack &
        pids+=("$!")
    done
    for pid in "${pids[@]}"; do
        wait "$pid"
    done

    # Step B: pack each Localization/<Language>.pak sequentially (updates shared manifest cleanly)
    for entry in "${VOICE_LANGS[@]}"; do
        code="${entry%%:*}"
        kcd_name="${entry##*:}"
        echo "  -> packing $mod_dir/Localization/${kcd_name}.pak"
        python3 scripts/bake_voice_pak.py \
            --mod-dir "$mod_dir" --db "$db" \
            --language "$kcd_name" --only-translated \
            --audio-dir "build/tier1_baked_audio_${code}"
    done
fi

echo "=== i18n incremental update complete ==="
