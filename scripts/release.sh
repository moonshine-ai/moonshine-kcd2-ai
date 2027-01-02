#!/usr/bin/env bash
# A tester release, start to finish, from this checkout:
#
#   scripts/release.sh                       the next number (VERSION's last part + 1)
#   scripts/release.sh --version 1.0.0       that number
#   scripts/release.sh --stage-only          everything but the upload (to run the
#                                            verifiers against release\out first); then
#   scripts/release.sh --publish-only --version 0.9.98
#   scripts/release.sh --quick --version 0.9.99.7
#                                            --stage-only for a development deploy
#                                            (scripts/deploy_wl1.sh --fast): the build, and
#                                            the package assembled under release\stage, with
#                                            no installer, no preflight and no download list
#                                            (installer\Stage.ps1 -Quick), and the tests run
#                                            only when moonshine_tests.exe has changed
#                                            (MOONSHINE_TESTS=changed; --skip-tests for none)
#
# What it does, in order, stopping at the first thing that fails:
#
#   1. Bumps VERSION, and the installer link in README.md, in the working tree. The
#      tree has to be clean apart from that (--dirty to release uncommitted work anyway),
#      so the tag at the end names what was shipped.
#   2. Copies the tracked files of this repository (not the submodules, which the build
#      machine has checked out already and which change rarely) over ssh to the Windows
#      build machine, with tar, so it builds what is committed here and nothing else.
#   3. On the build machine: scripts\build_windows.bat release (the CPU-only build and
#      the tests), then installer\Stage.ps1, which assembles the package, writes the
#      manifest and builds the installer with Inno Setup -- signed when that machine has
#      installer\signing.json and an `az login`, unsigned with a note otherwise (--no-sign
#      to leave the signing out on purpose).
#   4. Exports the Steam Workshop upload folder (unpacked moonshine_names/, NexusMods zip,
#      and any local release/workshop_kit/ media & copy) to the build machine's Desktop
#      (<Desktop>\TalkToAnyone-Workshop\) for easy Windows Steam upload.
#   5. On the build machine again: installer\publish.py, which uploads what the bucket
#      lacks (the files are named by their hashes, so an unchanged database or mod costs
#      nothing), then the installer and manifest, then latest/manifest.json, which is
#      what every installed copy's Update looks at. The R2 credentials are read from this
#      machine's environment (CLOUDFLARE_ACCOUNT_ID, CLOUDFLARE_ACCESS_KEY_ID,
#      CLOUDFLARE_SECRET_ACCESS_KEY, or S3_ENDPOINT / AWS_ACCESS_KEY_ID /
#      AWS_SECRET_ACCESS_KEY) and handed to the script on its standard input, over the
#      ssh connection; they are never on a command line or on the build machine's disk.
#   6. Commits VERSION and README.md as "Release <version>" and tags it v<version>.
#      Nothing is pushed; that is yours to do when you have seen it work.
#
# If anything fails before the upload, VERSION and README.md are put back so the next
# attempt gets the same number; after the upload has started the number is spent and the
# files are left bumped for you to finish with --publish-only.
#
# The build machine is RELEASE_HOST (wl1) and the checkout on it RELEASE_CHECKOUT
# (kcd2ai, under the ssh user's home); its python is RELEASE_PYTHON (py -3). The files are
# published under MOONSHINE_DOWNLOAD_BASE (https://download.moonshine.ai/kcd2). The
# release build's prerequisites on that machine -- the drop, the models, release\mod --
# are its own (README.md, The installer) and are checked by Stage.ps1, not here. The mod
# in release\mod is not rebuilt by this script: Stage.ps1 refuses one whose inputs.sha256
# does not match the generator sources being released, so after a change under mod/ run
# scripts/deploy_wl1.sh (or build_mod.sh release/mod/moonshine_names and copy it over) first.
set -euo pipefail

here="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$here"
host="${RELEASE_HOST:-wl1}"
checkout="${RELEASE_CHECKOUT:-kcd2ai}"
python="${RELEASE_PYTHON:-py -3}"
base="${MOONSHINE_DOWNLOAD_BASE:-https://download.moonshine.ai/kcd2}"
base="${base%/}"
version=""
stage_only=0
publish_only=0
quick=0
skip_tests=0
skip_mod=0
skip_i18n=0
audio_dir="${MOONSHINE_AUDIO_DIR:-build/tier1_baked_audio}"
dirty=0
nosign=""
while (( $# )); do
    case "$1" in
        --version) version="$2"; shift 2 ;;
        --version=*) version="${1#--version=}"; shift ;;
        --audio-dir) audio_dir="$2"; shift 2 ;;
        --audio-dir=*) audio_dir="${1#--audio-dir=}"; shift ;;
        --skip-mod) skip_mod=1; skip_i18n=1; shift ;;
        --skip-i18n) skip_i18n=1; shift ;;
        --stage-only) stage_only=1; shift ;;
        --publish-only) publish_only=1; shift ;;
        --quick) quick=1; stage_only=1; skip_mod=1; skip_i18n=1; shift ;;
        --skip-tests) skip_tests=1; shift ;;
        --dirty) dirty=1; shift ;;
        --no-sign) nosign="-NoSign"; shift ;;
        -h|--help) sed -n '2,/^set -euo/p' "$0" | sed '$d' | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "unknown option $1 (--help)" >&2; exit 2 ;;
    esac
done
# MOONSHINE_TESTS (build_windows.bat): always, changed or skip. A release runs them all.
if (( skip_tests )); then tests=skip; elif (( quick )); then tests="${MOONSHINE_TESTS:-changed}"; else tests="${MOONSHINE_TESTS:-always}"; fi
if (( stage_only && publish_only )); then echo "--stage-only and --publish-only are each other's other half" >&2; exit 2; fi
if (( publish_only )) && [[ -z "$version" ]]; then echo "--publish-only wants --version, the number that was staged" >&2; exit 2; fi

# SECONDS is bash's own stopwatch: each step says how long the run has been going, so the
# slow one is plain from the log.
step() { printf '\n=== [%ds] %s\n' "$SECONDS" "$*"; }
# A command on the build machine, in the checkout. Windows OpenSSH runs cmd.exe, so the
# paths are backslashed and the chaining is cmd's.
remote() { ssh "$host" "cd $checkout && $*"; }

# --- credentials, before anything is bumped ----------------------------------------------------
endpoint="${S3_ENDPOINT:-}"
if [[ -z "$endpoint" && -n "${CLOUDFLARE_ACCOUNT_ID:-}" ]]; then endpoint="https://$CLOUDFLARE_ACCOUNT_ID.r2.cloudflarestorage.com"; fi
access_key="${AWS_ACCESS_KEY_ID:-${CLOUDFLARE_ACCESS_KEY_ID:-}}"
secret_key="${AWS_SECRET_ACCESS_KEY:-${CLOUDFLARE_SECRET_ACCESS_KEY:-}}"
if (( ! stage_only )) && [[ -z "$endpoint" || -z "$access_key" || -z "$secret_key" ]]; then
    echo "no R2 credentials in the environment: CLOUDFLARE_ACCOUNT_ID, CLOUDFLARE_ACCESS_KEY_ID and CLOUDFLARE_SECRET_ACCESS_KEY (or S3_ENDPOINT, AWS_ACCESS_KEY_ID, AWS_SECRET_ACCESS_KEY); or --stage-only" >&2
    exit 1
fi

publish() {
    step "publishing $version to $base"
    printf '%s\n%s\n%s\n' "$endpoint" "$access_key" "$secret_key" |
        remote "$python installer\\publish.py --version $version --download-base $base --creds-stdin"
}

export_workshop_desktop() {
    local dest_name="TalkToAnyone-Workshop"
    step "exporting Steam Workshop bundle to $host Desktop\\$dest_name"
    local desktop_dir
    desktop_dir="$(ssh "$host" 'powershell -NoProfile -Command "[Environment]::GetFolderPath(\"Desktop\")"' | tr -d '\r\n')"
    if [[ -z "$desktop_dir" ]]; then
        echo "  WARNING: could not resolve Desktop path on $host; skipping Desktop export" >&2
        return 0
    fi
    local dest="${desktop_dir}\\${dest_name}"
    remote "powershell -NoProfile -Command \"\$d = '$dest'; if (Test-Path -LiteralPath \$d) { Remove-Item -LiteralPath \$d -Recurse -Force }; New-Item -ItemType Directory -Path \$d -Force | Out-Null; Copy-Item -LiteralPath 'release\\out\\$version\\workshop\\moonshine_names' -Destination (Join-Path \$d 'moonshine_names') -Recurse -Force; Get-ChildItem -LiteralPath 'release\\out\\$version\\workshop' -Directory -Filter 'moonshine_names_voice_*' -ErrorAction SilentlyContinue | ForEach-Object { Copy-Item -LiteralPath \$_.FullName -Destination (Join-Path \$d \$_.Name) -Recurse -Force }; \$z = 'release\\out\\$version\\moonshine_names-$version.zip'; if (Test-Path -LiteralPath \$z) { Copy-Item -LiteralPath \$z -Destination \$d -Force }; Get-ChildItem -LiteralPath 'release\\out\\$version' -File -Filter 'moonshine_names_voice_*.zip' -ErrorAction SilentlyContinue | ForEach-Object { Copy-Item -LiteralPath \$_.FullName -Destination \$d -Force }\""
    if [[ -d "$here/release/workshop_kit" ]]; then
        COPYFILE_DISABLE=1 tar -C "$here/release/workshop_kit" -cf - . |
            ssh "$host" "tar -xf - -C \"$dest\""
    fi
    echo "  ready on $host: $dest"
}

if (( publish_only )); then
    publish
    echo
    echo "published: $base/$version/Moonshine-$version-setup.exe"
echo "tier 1 (on $host): $checkout\\release\\out\\$version\\moonshine_names-$version.zip (NexusMods) and workshop\\moonshine_names\\ (Steam Workshop)"
echo "workshop desktop (on $host): Desktop\\TalkToAnyone-Workshop\\"
    if git diff --quiet -- VERSION README.md; then
        echo "VERSION and README.md are committed already"
    else
        git commit -q -m "Release $version" -- VERSION README.md && git tag -a "v$version" -m "Moonshine $version" && echo "committed and tagged v$version (not pushed)"
    fi
    exit 0
fi

# --- the number ----------------------------------------------------------------------------------
step 'version'
# Uncommitted changes to tracked files, or a moved submodule; what is loose inside a
# submodule's own tree does not count, since the build machine has its own checkouts.
if ! git diff --quiet --ignore-submodules=dirty || ! git diff --cached --quiet --ignore-submodules=dirty; then
    if (( dirty )); then
        echo "  the working tree has uncommitted changes (--dirty: releasing them anyway)"
    else
        git status --short --untracked-files=no --ignore-submodules=dirty
        echo "  the working tree has uncommitted changes: commit them, or --dirty to release them anyway" >&2
        exit 1
    fi
fi
current="$(tr -d '[:space:]' < VERSION)"
if [[ -z "$version" ]]; then
    [[ "$current" =~ ^([0-9]+(\.[0-9]+)*\.)([0-9]+)$ ]] || { echo "VERSION holds '$current', not a dotted number" >&2; exit 1; }
    version="${BASH_REMATCH[1]}$(( BASH_REMATCH[3] + 1 ))"
fi
[[ "$version" =~ ^[0-9]+(\.[0-9]+)+$ ]] || { echo "'$version' is not a version (digits and dots)" >&2; exit 1; }
if git rev-parse -q --verify "refs/tags/v$version" >/dev/null; then echo "v$version is tagged already" >&2; exit 1; fi
echo "  $current -> $version"
# What VERSION and README.md were, to put back: not `git checkout`, which would take with it
# any edit to README.md that is not committed yet (--dirty releases such a tree).
saved="$(mktemp -d)"
cp VERSION README.md "$saved/"
printf '%s\n' "$version" > VERSION
# README.md's one link to the installer (Step 1 of the player's guide), whatever version it named.
sed -E "s#kcd2/[0-9.]+/Moonshine-[0-9.]+-setup\.exe#kcd2/$version/Moonshine-$version-setup.exe#g" README.md > README.md.tmp && mv README.md.tmp README.md
spent=0
restore() {
    if (( ! spent )); then
        cp "$saved/VERSION" "$saved/README.md" .
        echo "VERSION and README.md put back to $current" >&2
    else
        echo "the upload of $version had begun; VERSION and README.md are left at $version -- finish with: scripts/release.sh --publish-only --version $version" >&2
    fi
}
trap 'restore' ERR

# --- mod + incremental i18n + baked voice paks, over to the build machine ----------------------
if (( ! skip_mod )); then
    [[ -d "$audio_dir" ]] || { echo "no baked voice audio directory at '$audio_dir' (set MOONSHINE_AUDIO_DIR or --audio-dir; pass --skip-mod if release/mod on $host is already baked)" >&2; exit 1; }
    if (( ! skip_i18n )); then
        step "incremental i18n translations (scripts/update_i18n.sh --translations-only)"
        scripts/update_i18n.sh --translations-only
    fi
    step "building mod + baking English.pak (scripts/build_mod.sh --audio-dir $audio_dir)"
    MOD_VERSION="$version" scripts/build_mod.sh release/mod/moonshine_names --audio-dir "$audio_dir"
    if (( ! skip_i18n )); then
        step "incremental i18n QA + non-English voice paks (scripts/update_i18n.sh --voices-only)"
        scripts/update_i18n.sh --voices-only --mod-dir release/mod/moonshine_names
    fi
    step "mod to $host:$checkout\\release\\mod"
    remote 'if exist release\mod\moonshine_names rmdir /s /q release\mod\moonshine_names'
    remote 'if not exist release\mod mkdir release\mod'
    COPYFILE_DISABLE=1 tar -C release/mod -cf - moonshine_names | ssh "$host" "tar -xf - -C $checkout\\release\\mod"
    remote 'findstr /c:"<version>" release\mod\moonshine_names\mod.manifest' | sed 's/^[[:space:]]*/  /'
fi

# --- the source, over to the build machine ----------------------------------------------------
step "source to $host:$checkout"
# The tracked files as a tar stream, less the submodules (git lists each as its path, and
# tar would pack the whole checkout under it); mtimes travel with the files, so one that
# has not changed does not make MSVC rebuild its object. COPYFILE_DISABLE keeps macOS's
# tar from adding a ._name sidecar (the file's extended attributes) beside every file,
# which on the other side are junk that a glob picks up (the patches' did, once).
excludes=()
while IFS= read -r sub; do excludes+=(--exclude "$sub"); done < <(git config --file .gitmodules --get-regexp '^submodule\..*\.path$' | awk '{print $2}')
count=$(git ls-files -s | awk '$1 != "160000"' | wc -l | tr -d ' ')
git ls-files -z | COPYFILE_DISABLE=1 tar -czf - --null -T - ${excludes[@]+"${excludes[@]}"} |
    ssh "$host" "tar -xzf - -C $checkout"
echo "  $count files"

# --- build, stage, installer --------------------------------------------------------------------
step "building on $host (scripts\\build_windows.bat release)"
log="$(mktemp -t moonshine-release-build)"
if remote "set MOONSHINE_TESTS=$tests&& scripts\\build_windows.bat release" > "$log" 2>&1; then
    grep -E '^(\[doctest\] (test cases|Status)|tests not run)' "$log" | sed 's/^/  /' || true
    rm -f "$log"
else
    tail -n 40 "$log" >&2
    echo "the build failed (the whole log is $log)" >&2
    false
fi

step "staging $version on $host (installer\\Stage.ps1)"
quick_arg=""
if (( quick )); then quick_arg="-Quick"; fi
remote "powershell -NoProfile -ExecutionPolicy Bypass -File installer\\Stage.ps1 -Version $version -DownloadBase $base $nosign $quick_arg"

if (( quick )); then
    trap - ERR
    echo
    echo "staged (quick: no installer built): $host:$checkout\\release\\stage\\Moonshine. VERSION and README.md are left at $version."
    exit 0
fi

export_workshop_desktop

if (( stage_only )); then
    trap - ERR
    echo
    echo "staged, not published. On $host: $checkout\\release\\out\\$version\\Moonshine-$version-setup.exe,"
    echo "  plus Tier 1 packages: moonshine_names-$version.zip (NexusMods) and workshop\\moonshine_names\\ (Steam Workshop),"
    echo "  and Desktop\\TalkToAnyone-Workshop\\ (ready for Steam Workshop upload),"
    echo "with $checkout\\release\\stage\\Moonshine as /MIRROR for the verifiers. VERSION and README.md are"
    echo "left at $version, uncommitted; when it is good:  scripts/release.sh --publish-only --version $version"
    exit 0
fi

# --- up, then the commit --------------------------------------------------------------------------
spent=1
publish
trap - ERR
step 'commit'
git commit -q -m "Release $version" -- VERSION README.md
git tag -a "v$version" -m "Moonshine $version"
echo "  Release $version, tagged v$version (not pushed)"
echo
echo "published: $base/$version/Moonshine-$version-setup.exe"
echo "tier 1 (on $host): $checkout\\release\\out\\$version\\moonshine_names-$version.zip (NexusMods) and workshop\\moonshine_names\\ (Steam Workshop)"
echo "workshop desktop (on $host): Desktop\\TalkToAnyone-Workshop\\"
