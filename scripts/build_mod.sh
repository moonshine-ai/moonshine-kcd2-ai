#!/usr/bin/env bash
# Build the mod into a folder: the generator, the generated files, the checks that say
# they would work, and -- where the game is -- the level's scheduler override. Nothing is
# sent anywhere; the folder is what goes under the game's mods/ (README.md, Installing).
#
#   scripts/build_mod.sh OUT_DIR                        the mod folder, written into OUT_DIR
#   scripts/build_mod.sh OUT_DIR --game /path/to/KingdomComeDeliverance2
#                                                       ...with the scheduler override, read
#                                                       out of that install's own level.pak
#   MOD_VERSION=0.9.1 MOD_DESCRIPTION='...' scripts/build_mod.sh OUT_DIR
#                                                       what the manifest says of itself
#
# Reads data/kcd2/npcs.sqlite (scripts/fetch_drop.sh assembles it; MOONSHINE_DB names
# another) and two sets of assets: the hand-authored ones in mod/assets/pak and the
# generated ones the drop carries (drop/<name>/assets/pak: the facial clips, the costume's
# tables, the Lua the generator does not write). The generator takes one assets folder, so
# the two are laid together first.
#
# The scheduler override is an edit of the level's own 63 MB table, and the table is the
# game's: a patch changes it, so the pak must be built against the install it ships to.
# --game (or MOONSHINE_GAME) says where that is; without it the step is skipped, with a
# warning, and the mod works but a quest that changes its giver's day does not move her.
set -euo pipefail

here="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
out=""
game="${MOONSHINE_GAME:-}"
audio_dir="${MOONSHINE_AUDIO_DIR:-}"
pinned_drop=0
while (( $# )); do
    case "$1" in
        --game) game="$2"; shift 2 ;;
        --game=*) game="${1#--game=}"; shift ;;
        --audio-dir) audio_dir="$2"; shift 2 ;;
        --audio-dir=*) audio_dir="${1#--audio-dir=}"; shift ;;
        --pinned-drop) pinned_drop=1; shift ;;
        -*) echo "unknown option $1" >&2; exit 2 ;;
        *) out="$1"; shift ;;
    esac
done
[[ -n "$out" ]] || { echo "usage: scripts/build_mod.sh OUT_DIR [--game KCD2_DIR] [--audio-dir DIR] [--pinned-drop]" >&2; exit 2; }
# An absolute path, since the generator is run from the repo root.
case "$out" in /*) ;; *) out="$PWD/$out" ;; esac
db="${MOONSHINE_DB:-$here/data/kcd2/npcs.sqlite}"
if [[ -z "${MOONSHINE_DB:-}" && "$pinned_drop" -eq 0 ]]; then
    sibling_db="$here/../moonshine-voice-characters/data/kcd2/npcs.sqlite"
    if [[ -f "$sibling_db" && ( ! -f "$db" || "$sibling_db" -nt "$db" ) ]]; then
        db="$sibling_db"
        echo "  note: using fresher sibling DB $sibling_db (pass --pinned-drop or MOONSHINE_DB=... to override)"
    fi
fi
[[ -f "$db" ]] || { echo "no database at $db; scripts/fetch_drop.sh assembles one" >&2; exit 1; }

cd "$here"

# The drop's name, for its assets.
drop=$(sed -n 's/^drop=//p' data/DROP)
drop_assets="drop/$drop/assets/pak"
[[ -d "$drop_assets" ]] || { echo "no $drop_assets; scripts/fetch_drop.sh brings the drop" >&2; exit 1; }

echo "=== building the generator ==="
cmake -S mod -B mod/build -DCMAKE_BUILD_TYPE=Release >/dev/null
cmake --build mod/build -j8 >/dev/null

# The two asset trees, together. A file in both is the hand-authored one.
assets=$(mktemp -d)
trap 'rm -rf "$assets"' EXIT
cp -R "$drop_assets/." "$assets/"
cp -R mod/assets/pak/. "$assets/"

# --dialogue is what the shipped mod is built with, and what makes these souls talkable
# at all: without it they keep their names and have nothing to say. The manifest's version
# is the release's (scripts/release_version.sh) unless the caller says otherwise.
echo "=== generating ==="
mkdir -p "$out"
version="${MOD_VERSION:-$(scripts/release_version.sh)}"
manifest_args=(--version "$version")
[[ -n "${MOD_NAME:-}" ]] && manifest_args+=(--name "$MOD_NAME")
[[ -n "${MOD_AUTHOR:-}" ]] && manifest_args+=(--author "$MOD_AUTHOR")
[[ -n "${MOD_DESCRIPTION:-}" ]] && manifest_args+=(--description "$MOD_DESCRIPTION")
# Preserve an existing baked-voice manifest if kcd2modgen is rebuilding Data/moonshine_names.pak
# without --audio-dir (e.g. fast --no-drop dev deploys). Dropping moonshine_baked_voice.lua while
# Localization/English*.pak remains installed causes KCD2 and moonshine_app to both speak.
saved_voice_manifest=""
if [[ -z "${audio_dir:-}" && -f "$out/Data/moonshine_names.pak" ]]; then
    if python3 -c 'import sys, zipfile; sys.exit(0 if "Scripts/mods/moonshine_baked_voice.lua" in zipfile.ZipFile(sys.argv[1]).namelist() else 1)' "$out/Data/moonshine_names.pak" 2>/dev/null; then
        saved_voice_manifest=$(mktemp -d)
        unzip -q -o "$out/Data/moonshine_names.pak" \
            Scripts/mods/moonshine_baked_voice.lua \
            Localization/moonshine_baked_voice.txt \
            -d "$saved_voice_manifest" 2>/dev/null || true
    fi
fi

./mod/build/kcd2modgen --db "$db" --out "$out" --dialogue \
    --assets "$assets" --assets-text mod/assets/text.tsv \
    "${manifest_args[@]}" \
    | sed 's/^/  /'

# What this folder was built from: a hash of every tracked file the build reads, so that
# installer\Stage.ps1 can tell a release\mod built from an older generator than the
# checkout it is staging, and refuse it. 0.9.101 (4 Nov 2026) shipped the mod of the day
# before -- release.sh copies the source and packages release\mod as it finds it, and
# nothing compared the two -- and the fix it was cut for never reached the tester. Tracked
# files only (git ls-files), since the build machine's checkout is the tracked tree and
# nothing else; the database and the drop's assets are named by data/DROP. The file stays
# out of the package (Stage.ps1 leaves it behind), and is harmless beside a mod.manifest
# wherever else the folder goes.
inputs="$out/inputs.sha256"
roots=(mod/src mod/vendor mod/CMakeLists.txt mod/assets
       scripts/build_mod.sh scripts/build_scheduler.py scripts/build_mouthpak.py data/DROP)
if git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
    {
        echo "# scripts/build_mod.sh: the tracked files this mod was built from (sha256  path)."
        echo "# roots: ${roots[*]}"
        git ls-files -z -- "${roots[@]}" | xargs -0 shasum -a 256 | sed 's/^\([0-9a-f]*\) [ *]/\1  /'
    } > "$inputs"
    echo "  $(grep -vc '^#' "$inputs") input files fingerprinted in inputs.sha256"
else
    rm -f "$inputs"
    echo "  (not a git checkout; no inputs.sha256, and Stage.ps1 will refuse this folder)" >&2
fi

# The emitted Lua is one 7,000-line file built by string concatenation, and a syntax
# error in it reaches the game as a mod that loaded and then did nothing. luac is the
# cheapest place to find that out.
if command -v luac >/dev/null; then
    lua_dir=$(mktemp -d)
    ( cd "$lua_dir" && unzip -o -q "$out/Data/moonshine_names.pak" )
    luac -p "$lua_dir/Scripts/mods/moonshine_names.lua"
    echo "  emitted Lua parses"
    # And runs: the harness under mod/harness/ plays the emitted Lua against a stub of
    # the engine (directives, the quest commands, the store's save and load, the menu, a
    # whole errand). A case that fails here is a mod that would misbehave in the game.
    if command -v luajit >/dev/null; then
        luajit mod/harness/run.lua "$lua_dir/Scripts/mods/moonshine_names.lua" \
            | sed -n '/^FAIL/,/^      [^|]/p;$p' | sed 's/^/  /'
        test "${PIPESTATUS[0]}" -eq 0
    else
        echo "  (luajit not installed, harness skipped: brew install luajit)"
    fi
    rm -rf "$lua_dir"
else
    echo "  (luac not installed, Lua checks skipped: brew install lua luajit)"
fi

if [[ -z "${audio_dir:-}" && -d "$here/build/tier1_baked_audio" ]]; then
    python3 scripts/bake_voice_pak.py --mod-dir "$out" --db "$db" \
        --audio-dir "$here/build/tier1_baked_audio" --manifest-only \
        | sed 's/^/  /'
    [[ -n "$saved_voice_manifest" ]] && rm -rf "$saved_voice_manifest"
elif [[ -n "$saved_voice_manifest" && -f "$saved_voice_manifest/Scripts/mods/moonshine_baked_voice.lua" ]]; then
    python3 - "$out/Data/moonshine_names.pak" "$saved_voice_manifest" <<'PY'
import sys, zipfile
from pathlib import Path
sys.path.insert(0, "scripts")
import bake_voice_pak as bvp

pak = Path(sys.argv[1])
saved = Path(sys.argv[2])
manifest_name = "Localization/moonshine_baked_voice.txt"
lua_name = "Scripts/mods/moonshine_baked_voice.lua"
entries = []
with zipfile.ZipFile(pak, "r") as zf:
    for info in zf.infolist():
        if info.filename in (manifest_name, lua_name):
            continue
        entries.append((info.filename, zf.read(info.filename)))
if (saved / manifest_name).is_file():
    entries.append((manifest_name, (saved / manifest_name).read_bytes()))
entries.append((lua_name, (saved / lua_name).read_bytes()))
bvp.write_stored_pak(pak, entries)
PY
    rm -rf "$saved_voice_manifest"
    echo "  preserved baked voice manifest in Data/moonshine_names.pak"
fi

# Cross-check: if Data/moonshine_names.pak carries a baked voice manifest, verify that
# Localization/English_xml.pak was built from a compatible DB AND that no active baked .ogg
# in build/tier1_baked_audio/ (tips, favors, drunk lines, hails) is missing from the manifest.
if python3 -c 'import sys, zipfile; sys.exit(0 if "Scripts/mods/moonshine_baked_voice.lua" in zipfile.ZipFile(sys.argv[1]).namelist() else 1)' "$out/Data/moonshine_names.pak" 2>/dev/null; then
    python3 - "$out/Data/moonshine_names.pak" "$out/Localization/English_xml.pak" "$here/build/tier1_baked_audio" <<'PY'
import json, re, sys, zipfile, xml.etree.ElementTree as ET
from pathlib import Path

data_pak = Path(sys.argv[1])
xml_pak = Path(sys.argv[2])
audio_dir = Path(sys.argv[3])
meta_path = audio_dir / "_audio_cache_meta.json"

with zipfile.ZipFile(data_pak, "r") as zf:
    lua_src = zf.read("Scripts/mods/moonshine_baked_voice.lua").decode("utf-8")
baked_keys = set(re.findall(r'^t\["([^"]+)"\]=', lua_src, flags=re.M))

with zipfile.ZipFile(xml_pak, "r") as zf:
    root = ET.fromstring(zf.read("text__moonshine_names.xml").decode("utf-8"))
xml_lines = {}
for row in root.findall("Row"):
    cells = [c.text or "" for c in row.findall("Cell")]
    if len(cells) >= 3:
        xml_lines[cells[0]] = cells[2]

qa_baked = [k for k in baked_keys if "_qa_" in k and not k.endswith("_help")]
qa_missing = [k for k in qa_baked if k not in xml_lines]
if qa_baked:
    miss_ratio = len(qa_missing) / len(qa_baked)
    if miss_ratio > 0.10:
        print(
            f"ERROR: {len(qa_missing)}/{len(qa_baked)} ({miss_ratio:.0%}) baked QA voice keys "
            f"are missing from Localization/English_xml.pak (e.g. {qa_missing[:3]}).\n"
            f"  This usually means build_mod.sh ran against a stale npcs.sqlite that does not match "
            f"the baked voice pack.",
            file=sys.stderr,
        )
        sys.exit(1)
    print(f"  verified baked voice manifest against English_xml.pak ({len(qa_baked) - len(qa_missing)}/{len(qa_baked)} QA keys present)")

if audio_dir.is_dir():
    sys.path.insert(0, "scripts")
    import bake_voice_pak as bvp
    skald_keys = {k for k, _role, _vdir in bvp.collect_skald_lines(data_pak.parent.parent)}
    missing_from_manifest = []
    for p in audio_dir.glob("*.ogg"):
        stem = p.stem
        key = stem.split("_", 1)[1] if "_" in stem else stem
        if key in skald_keys and key not in baked_keys:
            missing_from_manifest.append(key)
    if missing_from_manifest:
        print(
            f"ERROR: {len(missing_from_manifest)} active Skald .ogg clip(s) in {audio_dir} are missing "
            f"from Scripts/mods/moonshine_baked_voice.lua (e.g. {missing_from_manifest[:5]}).\n"
            f"  Missing manifest entries cause double audio (KCD2 baked .ogg + companion app Phonon).",
            file=sys.stderr,
        )
        sys.exit(1)

if meta_path.is_file():
    meta = json.loads(meta_path.read_text(encoding="utf-8"))
    mismatches = []
    for mk, entry in meta.items():
        if not isinstance(entry, dict) or "text" not in entry:
            continue
        key = mk.split("_", 1)[1] if "_" in mk else mk
        if key in xml_lines and entry["text"] != xml_lines[key]:
            mismatches.append((key, xml_lines[key][:60], entry["text"][:60]))
    if len(mismatches) > 20:
        print(
            f"ERROR: {len(mismatches)} active XML lines disagree with {meta_path.name} "
            f"(first: {mismatches[0][0]}). Rebuild audio or check MOONSHINE_DB.",
            file=sys.stderr,
        )
        sys.exit(1)
    elif mismatches:
        print(f"  warning: {len(mismatches)} XML line(s) differ from {meta_path.name} (first: {mismatches[0][0]})", file=sys.stderr)
PY
fi

# The level's scheduler override, for a quest that changes its giver's day. Written only
# when some quest wants it, and only against a game install.
echo "=== scheduler override ==="
override=Data/Levels/kutnohorsko/moonshine_names.pak
rm -f "$out/$override"
if [[ -n "$game" ]]; then
    python3 scripts/build_scheduler.py --db "$db" --game "$game" --out "$out/$override"
else
    echo "  skipped: no --game; the giver of a quest with a routine keeps her usual day" >&2
fi

# The game's word of the mod's own mouth-shape clips (scripts/build_mouthpak.py): the
# install's own Animations/Animations.img with a header per clip appended, since the game
# knows a clip only through that image. Only with MOONSHINE_MOUTH_SHAPES=1, the app's
# MOONSHINE_MOUTH_SHAPES=1 being what sends the shapes: the game's own clips are the mouth
# by default, and an image override shipped for nothing is a game patch waiting to be
# masked.
echo "=== animation overrides (couple dance + optional mouth shapes) ==="
mouth=Data/moonshine_mouth.pak
rm -f "$out/$mouth"
if [[ -n "$game" ]]; then
    mouth_args=(--couple-dance --game "$game" --out "$out/$mouth")
    if [[ "${MOONSHINE_MOUTH_SHAPES:-0}" == "1" ]]; then
        mouth_args+=(--clips "$assets/Animations/humans/facials/moonshine")
    fi
    python3 scripts/build_mouthpak.py "${mouth_args[@]}"
elif [[ "${MOONSHINE_MOUTH_SHAPES:-0}" == "1" ]]; then
    echo "MOONSHINE_MOUTH_SHAPES=1 needs --game" >&2
    exit 1
else
    echo "  skipped: no --game; male couple-dance retargeting runs against the target install"
fi
if [[ -n "$audio_dir" ]]; then
    echo "=== baking native voice pak ==="
    python3 scripts/bake_voice_pak.py --mod-dir "$out" --db "$db" --audio-dir "$audio_dir" | sed 's/^/  /'
fi
echo "mod: $out (version $version)"
