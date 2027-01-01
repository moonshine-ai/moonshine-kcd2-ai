#!/usr/bin/env bash
# End-to-end automated in-game quest test runner.
#
# Examples:
#   scripts/run_quest_test.sh --host wl2 --quest f26563c14f8a --record-video
#   scripts/run_quest_test.sh --host wl2 --quest "A Bump in the Night" --record-video
#   scripts/run_quest_test.sh --host wl2 --quest f26563c14f8a --single-scene --path lied
#   scripts/run_quest_test.sh --host wl2 --quest f26563c14f8a --all-paths

set -euo pipefail
export LC_ALL=C

here="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
mvc="$(cd "$here/../moonshine-voice-characters" && pwd)"

host="wl2"
quest=""
story_flag="--story"
path_name="canonical"
all_paths=0
record_video=0
timeout_sec=1800
language="English"
out_root="/tmp/moonshine_quest_test"

while [[ $# -gt 0 ]]; do
    case "$1" in
        --host) host="$2"; shift 2 ;;
        --quest) quest="$2"; shift 2 ;;
        --story) story_flag="--story"; shift ;;
        --single-scene|--no-story) story_flag=""; shift ;;
        --path) path_name="$2"; shift 2 ;;
        --all-paths) all_paths=1; shift ;;
        --record-video) record_video=1; shift ;;
        --timeout) timeout_sec="$2"; shift 2 ;;
        --language) language="$2"; shift 2 ;;
        --out-dir) out_root="$2"; shift 2 ;;
        -h|--help)
            sed -n '2,10p' "$0" | sed 's/^# \{0,1\}//'
            exit 0
            ;;
        *) echo "Unknown option: $1" >&2; exit 2 ;;
    esac
done

[[ -n "$quest" ]] || { echo "Usage: $0 --quest <id-or-name> [--host wl2] [--story] [--path <name>|--all-paths] [--record-video]" >&2; exit 2; }

if [[ "$all_paths" -eq 1 ]]; then
    paths=()
    while IFS= read -r line; do
        [[ -n "$line" ]] && paths+=("$line")
    done < <(python3 "$here/tools/quest_test/plan_compiler.py" --quest "$quest" --list-paths)
else
    paths=("$path_name")
fi

# Verify $host never uses Tailscale (100.64.0.0/10 or *.ts.net); for private LAN IPs also reject VPN utun*
resolved_host="$(ssh -G "$host" 2>/dev/null | awk '$1 == "hostname" { print $2; exit }')"
if [[ "$resolved_host" =~ ^100\.(6[4-9]|[7-9][0-9]|1[01][0-9]|12[0-7])\. ]] || [[ "$resolved_host" == *.ts.net ]]; then
    echo "ERROR: $host resolves to Tailscale address ($resolved_host); expected direct LAN or cloud IP." >&2
    exit 2
fi
if command -v route >/dev/null 2>&1 && [[ "$resolved_host" =~ ^(10\.|192\.168\.|172\.(1[6-9]|2[0-9]|3[0-1])\.) ]]; then
    route_if="$(route -n get "$resolved_host" 2>/dev/null | awk '/interface:/ { print $2; exit }')"
    if [[ "$route_if" == utun* ]]; then
        echo "ERROR: Route to $host ($resolved_host) goes over VPN/Tailscale ($route_if); expected local LAN/Wi-Fi." >&2
        exit 2
    fi
    echo "Verified local LAN route to $host ($resolved_host via ${route_if:-lan})"
else
    echo "Verified direct route to $host ($resolved_host)"
fi

# Source host_env.sh in a subshell to read MN_AUTOPILOT & MN_GAME for $host
eval "$(MN_HOST="$host" bash -c "source '$mvc/scripts/host_env.sh' && printf 'remote_auto=%q\nremote_game=%q\n' \"\$MN_AUTOPILOT\" \"\$MN_GAME\"")"

stamp="$(date +%Y%m%d-%H%M%S)"
suite_dir="$out_root/$stamp"
mkdir -p "$suite_dir"

pass_count=0
total_count=${#paths[@]}

for cur_path in "${paths[@]}"; do
    slug="$(echo "${quest}_${cur_path}" | tr -cs 'A-Za-z0-9_-' '_')"
    run_id="${stamp}_${slug}"
    run_dir="$suite_dir/$slug"
    mkdir -p "$run_dir"

    echo "=== [1/4] Compiling static quest plan ($quest, path=$cur_path, language=$language) ==="
    plan_json="$run_dir/plan.json"
    python3 "$here/tools/quest_test/plan_compiler.py" \
        --quest "$quest" --path "$cur_path" --language "$language" ${story_flag:+$story_flag} \
        --out "$plan_json"

    # Emit combined autopilot Lua script: Moonshine.qtestRunId + Moonshine.qtestTimeoutSec + Moonshine.qtestPlan + Moonshine.qtestRecordVideo + quest_agent.lua
    steps_lua="$run_dir/steps.lua"
    python3 - "$plan_json" "$here/tools/quest_test/quest_agent.lua" "$record_video" "$run_id" "$timeout_sec" "$steps_lua" <<'PY'
import json, sys
from pathlib import Path

plan = json.loads(Path(sys.argv[1]).read_text(encoding="utf-8"))
agent_src = Path(sys.argv[2]).read_text(encoding="utf-8")
rec_vid = sys.argv[3] == "1"
run_id = sys.argv[4]
timeout_sec = int(sys.argv[5])
out_lua = Path(sys.argv[6])

def to_lua(v):
    if v is None:
        return "nil"
    if isinstance(v, bool):
        return "true" if v else "false"
    if isinstance(v, (int, float)):
        return repr(v)
    if isinstance(v, str):
        escaped = (
            v.replace("\\", "\\\\")
             .replace('"', '\\"')
             .replace("\n", "\\n")
             .replace("\r", "")
        )
        return f'"{escaped}"'
    if isinstance(v, list):
        return "{ " + ", ".join(to_lua(x) for x in v) + " }"
    if isinstance(v, dict):
        items = []
        for k, val in v.items():
            if isinstance(k, str) and k.isidentifier():
                items.append(f"{k} = {to_lua(val)}")
            else:
                items.append(f"[{to_lua(str(k))}] = {to_lua(val)}")
        return "{ " + ", ".join(items) + " }"
    raise TypeError(f"Unsupported type: {type(v)}")

header = (
    f"Moonshine.qtestRunId = {to_lua(run_id)}\n"
    f"Moonshine.qtestTimeoutSec = {timeout_sec}\n"
    f"Moonshine.qtestRecordVideo = {'true' if rec_vid else 'false'}\n"
    f"Moonshine.qtestPlan = {to_lua(plan)}\n\n"
)
out_lua.write_text(header + agent_src, encoding="utf-8")
PY

    if command -v luac >/dev/null 2>&1; then
        luac -p "$steps_lua"
    fi

    echo "=== [2/4] Staging MoonshineTestDriver on $host ($remote_auto) ==="
    scp -q "$here/tools/quest_test/win_driver.ps1" "$host:$remote_auto/win_driver.ps1"
    scp -q "$plan_json" "$host:$remote_auto/qtest_plan.json"

    "$here/scripts/ps_stdin.sh" "$host" <<PS
Stop-ScheduledTask -TaskName 'MoonshineTestDriver' -ErrorAction SilentlyContinue
Get-Process KingdomCome -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Get-Process Discord -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
New-Item -Path 'HKCU:\Software\Microsoft\Multimedia\Audio' -Force -ErrorAction SilentlyContinue | Out-Null
Set-ItemProperty -Path 'HKCU:\Software\Microsoft\Multimedia\Audio' -Name 'UserDuckingPreference' -Value 3 -Type DWord -ErrorAction SilentlyContinue
\$outDir = "$remote_auto/qtest_out" -replace '/', '\'
\$ackDir = "\$env:USERPROFILE\Saved Games\kingdomcome2\moonshine\qtest"
\$logPath = ("$remote_game/kcd.log" -replace '/', '\')
\$planPath = ("$remote_auto/qtest_plan.json" -replace '/', '\')
\$drvScript = ("$remote_auto/win_driver.ps1" -replace '/', '\')
\$gameRootWin = ("$remote_game" -replace '/', '\')
foreach (\$inbox in @(
    "\$env:USERPROFILE\Saved Games\kingdomcome2\moonshine",
    "\$gameRootWin\Mods\moonshine_names\moonshine",
    "\$gameRootWin\Mods\moonshine_names\Data\moonshine"
)) {
    if (Test-Path \$inbox) {
        Remove-Item "\$inbox\hook_*.txt", "\$inbox\turn_*.txt", "\$inbox\alive_*.txt" -Force -ErrorAction SilentlyContinue
    }
}
New-Item -ItemType Directory -Force -Path \$outDir | Out-Null
Remove-Item "\$outDir\*" -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force -Path \$ackDir | Out-Null
Remove-Item "\$ackDir\*" -Force -ErrorAction SilentlyContinue
if (Test-Path \$logPath) {
    try {
        \$fs = [System.IO.File]::Open(\$logPath, [System.IO.FileMode]::Truncate, [System.IO.FileAccess]::Write, [System.IO.FileShare]::ReadWrite)
        \$fs.Close()
    } catch {}
}

\$taskMins = [Math]::Max(45, [int]([Math]::Ceiling($timeout_sec / 60.0) + 15))
\$action = New-ScheduledTaskAction -Execute 'powershell.exe' -Argument "-NoProfile -WindowStyle Hidden -ExecutionPolicy Bypass -File \`"\$drvScript\`" -LogPath \`"\$logPath\`" -PlanPath \`"\$planPath\`" -OutDir \`"\$outDir\`" -AckDir \`"\$ackDir\`" -RunId \`"$run_id\`""
\$principal = New-ScheduledTaskPrincipal -UserId \$env:USERNAME -LogonType Interactive -RunLevel Limited
\$settings = New-ScheduledTaskSettingsSet -Priority 4 -ExecutionTimeLimit (New-TimeSpan -Minutes \$taskMins) -MultipleInstances IgnoreNew
Register-ScheduledTask -TaskName 'MoonshineTestDriver' -Action \$action -Principal \$principal -Settings \$settings -Force | Out-Null
Start-ScheduledTask -TaskName 'MoonshineTestDriver'
Start-Sleep -Seconds 2
Get-ScheduledTask -TaskName 'MoonshineTestDriver' | Select-Object TaskName, State | Format-Table -AutoSize
PS

    echo "=== [3/4] Running quest test in KCD2 on $host (timeout=${timeout_sec}s) ==="
    baseline_win="$remote_auto/saves_backup/baseline_quest.whs"
    report_txt="$run_dir/runner_report.txt"
    # Stage a quest-test wrapper of wl1_autopilot.ps1 that disables the 20s MoonshineFocus scheduled-task
    # spawn once $settled is true (spawning powershell.exe/conhost.exe every 20s steals focus & ducks FMOD audio;
    # persistent MoonshineTestDriver already keeps KingdomCome.exe foregrounded in-process!).
    ap_ps1_patched="$run_dir/wl1_autopilot_qtest.ps1"
    ap_sh_patched="$run_dir/wl1_autopilot_qtest.sh"
    python3 - "$mvc/scripts/wl1_autopilot.ps1" "$ap_ps1_patched" "$mvc/scripts/wl1_autopilot.sh" "$ap_sh_patched" "$mvc" <<'PY'
import sys
from pathlib import Path

ps_src = Path(sys.argv[1]).read_text(encoding="utf-8")
old_focus = "if (($now - $lastFocus).TotalSeconds -gt 20) {"
new_focus = "if (-not $settled -and ($now - $lastFocus).TotalSeconds -gt 20) {"
assert old_focus in ps_src, "Expected 20s MoonshineFocus check in wl1_autopilot.ps1"
old_wake = "if ($started -and $proc -and $levelSeen -and -not $reloadAskedAt"
new_wake = "if ($started -and $proc -and $autoLoaded -and -not $reloadAskedAt"
assert old_wake in ps_src, "Expected quiet-75s wake check in wl1_autopilot.ps1"
old_idle = "if ($started -and $proc -and (($now - $lastNews).TotalSeconds -gt $IdleSec)) {"
new_idle = "if ($started -and $proc -and (($now - $lastNews).TotalSeconds -gt $(if ($autoLoaded) { 75 } else { 240 }))) {"
assert old_idle in ps_src, "Expected IdleSec check in wl1_autopilot.ps1"
ps_patched = (
    ps_src.replace(old_focus, new_focus, 1)
    .replace(old_wake, new_wake, 1)
    .replace(old_idle, new_idle, 1)
)
Path(sys.argv[2]).write_text(ps_patched, encoding="utf-8")

sh_src = Path(sys.argv[3]).read_text(encoding="utf-8")
mvc_dir = sys.argv[5]
sh_src = sh_src.replace(
    'here="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"',
    f'here="{mvc_dir}"',
    1,
).replace(
    'scp -q "$here/scripts/wl1_autopilot.ps1" "$host:$remote_dir/wl1_autopilot.ps1"',
    f'scp -q "{Path(sys.argv[2]).resolve()}" "$host:$remote_dir/wl1_autopilot.ps1"',
    1,
)
out_sh = Path(sys.argv[4])
out_sh.write_text(sh_src, encoding="utf-8")
out_sh.chmod(0o755)
PY

    MN_HOST="$host" MN_AUTOPILOT_SHOT="$run_dir/autopilot_shot.png" MN_SHOTS_DIR="$run_dir/autopilot_shots" \
        GAME_ARGS='-devmode' BASELINE="$baseline_win" CFG="s_NoFocusVolume = 1" \
        "$ap_sh_patched" "$steps_lua" "$timeout_sec" | tee "$report_txt" \
        | rg --line-buffered 'BRIDGE (probe qtest|auto loaded|auto quitting)|game exited|LOAD FAILED|TIMEOUT|IDLE' || true

    echo "=== [4/4] Collecting artifacts & running OCR/ASR judge ==="
    "$here/scripts/ps_stdin.sh" "$host" <<PS
\$outDir = "$remote_auto/qtest_out" -replace '/', '\'
if (Test-Path \$outDir) {
    Set-Content -Path "\$outDir\stop" -Value 'stop' -NoNewline -ErrorAction SilentlyContinue
    Start-Sleep -Milliseconds 1600
}
Stop-ScheduledTask -TaskName 'MoonshineTestDriver' -ErrorAction SilentlyContinue
Start-Sleep -Milliseconds 500
\$zipPath = "$remote_auto/qtest_out.zip" -replace '/', '\'
if (Test-Path \$zipPath) { Remove-Item \$zipPath -Force -ErrorAction SilentlyContinue }
if (Test-Path \$outDir) {
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    [System.IO.Compression.ZipFile]::CreateFromDirectory(\$outDir, \$zipPath)
}
PS
    if scp -q "$host:$remote_auto/qtest_out.zip" "$run_dir/qtest_out.zip" 2>/dev/null; then
        unzip -q -o "$run_dir/qtest_out.zip" -d "$run_dir" || true
        rm -f "$run_dir/qtest_out.zip"
    fi
    scp -q "$host:$remote_game/kcd.log" "$run_dir/kcd.log" 2>/dev/null || true

    if python3 "$here/tools/quest_test/judge.py" \
        --plan "$plan_json" \
        --report "$report_txt" \
        --run-dir "$run_dir"; then
        pass_count=$((pass_count + 1))
    fi
done

echo ""
echo "=== Suite Summary: $pass_count/$total_count passed (artifacts in $suite_dir) ==="
[[ "$pass_count" -eq "$total_count" ]]
