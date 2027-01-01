#!/usr/bin/env python3
"""Parallel Google Cloud (GCE) Spot/On-Demand runner for KCD2 automated quest tests.

Spins up N ephemeral Windows GPU clones from the `kcd2-base` golden image across available
US GPU zones (`g2-standard-8` + `nvidia-l4-vws`, with optional `n1-standard-8` +
`nvidia-tesla-t4-vws` stockout fallback), syncs only changed mod `.pak` files, dispatches
quests from a Longest-Processing-Time-first (LPT) work queue, runs `judge.py` locally on
the Mac as each quest finishes, and guarantees VM + disk deletion on exit.

Examples:
    python3 tools/quest_test/run_fleet.py --dry-run --workers 6 --suite default
    python3 tools/quest_test/run_fleet.py --workers 4 --spot --suite default
    python3 tools/quest_test/run_fleet.py --workers 8 --spot --suite all-canonical
    python3 tools/quest_test/run_fleet.py --workers 4 --spot --quests "Forget Me Not,Plump as a Friar"
    python3 tools/quest_test/run_fleet.py --cleanup-orphans
"""

from __future__ import annotations

import argparse
import concurrent.futures
import dataclasses
import datetime as dt
import hashlib
import json
import os
import queue
import re
import shutil
import signal
import subprocess
import sys
import threading
import time
import urllib.request
from pathlib import Path
from typing import Any

HERE = Path(__file__).resolve().parents[2]
MVC = HERE.parent / "moonshine-voice-characters"
sys.path.insert(0, str(HERE / "tools" / "quest_test"))
import plan_compiler as pc  # noqa: E402

DEFAULT_L4_ZONES = [
    "us-central1-b",
    "us-central1-c",
    "us-central1-a",
    "us-east4-a",
    "us-east4-c",
    "us-west1-a",
    "us-west1-b",
    "us-west1-c",
    "us-east1-b",
    "us-east1-c",
    "us-east1-d",
    "us-west4-a",
    "us-west4-c",
]

DEFAULT_T4_ZONES = [
    "us-central1-a",
    "us-central1-b",
    "us-central1-c",
    "us-central1-f",
    "us-east4-a",
    "us-east4-b",
    "us-east4-c",
    "us-west1-a",
    "us-west1-b",
    "us-east1-b",
    "us-east1-c",
    "us-east1-d",
    "us-west4-a",
    "us-west4-b",
]


@dataclasses.dataclass
class QuestJob:
    quest_id: str
    quest_name: str
    path_name: str
    story: bool
    step_count: int
    est_seconds: float
    attempts: int = 0
    preempt_count: int = 0


@dataclasses.dataclass
class JobResult:
    job: QuestJob
    worker_name: str
    zone: str
    gpu: str
    passed: bool
    status: str  # PASS | FAIL | PREEMPTED | ERROR
    duration_sec: float
    report_md: Path | None
    summary_line: str = ""


@dataclasses.dataclass
class WorkerVM:
    name: str
    zone: str
    machine_type: str
    gpu: str
    ip: str
    spot: bool
    env_file: Path
    is_cloud: bool = True


class GcpEnv:
    def __init__(self, image_family: str = "kcd2-base") -> None:
        self.gcloud = shutil.which("gcloud") or os.path.expanduser(
            "~/Downloads/google-cloud-sdk/bin/gcloud"
        )
        if not os.path.isfile(self.gcloud):
            raise RuntimeError(f"gcloud CLI not found at {self.gcloud}")
        self.sa_key = os.environ.get(
            "MN_GCP_KEY", os.path.expanduser("~/.config/moonshine/gcp-cloud-ops.json")
        )
        self.env = os.environ.copy()
        self.project = os.environ.get("PROJECT", "").strip()
        if os.path.isfile(self.sa_key):
            self.env["CLOUDSDK_AUTH_CREDENTIAL_FILE_OVERRIDE"] = self.sa_key
            if not self.project:
                data = json.loads(Path(self.sa_key).read_text(encoding="utf-8"))
                self.project = data.get("project_id", "")
        if not self.project:
            out = subprocess.check_output(
                [self.gcloud, "config", "get-value", "project"],
                env=self.env,
                text=True,
                stderr=subprocess.DEVNULL,
            ).strip()
            self.project = out
        if not self.project or self.project.isdigit():
            raise RuntimeError(
                f"Invalid GCP project ID '{self.project}'; set PROJECT=<project-id> or check {self.sa_key}"
            )
        self.image_family = image_family
        self.key_file = Path(os.path.expanduser("~/.ssh/moonshine-cloud"))
        self.startup_ps1 = MVC / "scripts" / "cloud" / "startup_sshd.ps1"

    def run(self, args: list[str], check: bool = True, timeout: int = 300) -> subprocess.CompletedProcess[str]:
        cmd = [self.gcloud, "--project", self.project, "--quiet", *args]
        return subprocess.run(
            cmd,
            env=self.env,
            text=True,
            capture_output=True,
            check=check,
            timeout=timeout,
        )


def log(msg: str) -> None:
    ts = dt.datetime.now().strftime("%H:%M:%S")
    print(f"[{ts}] {msg}", flush=True)


def ensure_ssh_fleet_include(fleet_conf: Path) -> None:
    ssh_dir = Path(os.path.expanduser("~/.ssh"))
    ssh_dir.mkdir(mode=0o700, exist_ok=True)
    fleet_conf.touch(mode=0o600, exist_ok=True)
    cfg = ssh_dir / "config"
    inc_line = f"Include {fleet_conf}"
    existing = cfg.read_text(encoding="utf-8") if cfg.is_file() else ""
    if inc_line not in existing.splitlines():
        cfg.write_text(f"{inc_line}\n\n{existing}", encoding="utf-8")
        cfg.chmod(0o600)


def write_ssh_fleet_conf(fleet_conf: Path, workers: list[WorkerVM], key_file: Path) -> None:
    blocks: list[str] = ["# Managed by tools/quest_test/run_fleet.py — auto-cleaned on exit"]
    for w in workers:
        if not w.is_cloud:
            continue
        blocks.append(
            f"Host {w.name}\n"
            f"    HostName {w.ip}\n"
            f"    User auto\n"
            f"    IdentityFile {key_file}\n"
            f"    StrictHostKeyChecking no\n"
            f"    UserKnownHostsFile /dev/null\n"
            f"    LogLevel ERROR\n"
        )
    fleet_conf.write_text("\n".join(blocks) + "\n", encoding="utf-8")


def ensure_firewall(gcp: GcpEnv) -> None:
    with urllib.request.urlopen("https://checkip.amazonaws.com", timeout=10) as resp:
        my_ip = resp.read().decode("utf-8").strip() + "/32"
    r = gcp.run(["compute", "firewall-rules", "describe", "moonshine-ssh"], check=False)
    if r.returncode == 0:
        gcp.run(["compute", "firewall-rules", "update", "moonshine-ssh", "--source-ranges", my_ip])
    else:
        gcp.run(
            [
                "compute",
                "firewall-rules",
                "create",
                "moonshine-ssh",
                "--network",
                "default",
                "--direction",
                "INGRESS",
                "--allow",
                "tcp:22,tcp:3389",
                "--source-ranges",
                my_ip,
                "--target-tags",
                "moonshine",
            ]
        )
    log(f"Firewall moonshine-ssh updated for {my_ip}")


def build_jobs(
    repo: pc.QuestRepository,
    suite: str,
    quests_arg: str,
    path_name: str,
    all_paths: bool,
    story: bool,
) -> list[QuestJob]:
    target_qids: list[str] = []
    if quests_arg:
        for raw in quests_arg.split(","):
            raw = raw.strip()
            if raw:
                target_qids.append(repo.find_quest_by_name_or_id(raw))
    elif suite == "default":
        for title in pc.DEFAULT_STORIES:
            target_qids.append(repo.find_quest_by_name_or_id(title))
    elif suite in ("all-canonical", "all-paths"):
        # For story chains, start at story roots (scene 1 or unchained) when `story=True`
        chained_targets: set[str] = set()
        if story:
            for qid in repo.quests:
                chain = repo.story_chain_from(qid)
                for downstream in chain[1:]:
                    chained_targets.add(downstream)
        for qid in sorted(repo.quests):
            if story and qid in chained_targets:
                continue
            target_qids.append(qid)
    else:
        raise ValueError(f"Unknown suite: {suite}")

    use_all_paths = all_paths or (suite == "all-paths")
    jobs: list[QuestJob] = []
    skipped = 0
    for qid in target_qids:
        qname = repo.quests[qid]["name"]
        paths = repo.list_paths(qid) if use_all_paths else [path_name]
        for p in paths:
            try:
                plan = repo.compile_quest_plan(qid, p, include_chained_story=story)
            except Exception as exc:
                log(f"WARN: skipping {qid} ({qname}) path={p}: {exc}")
                skipped += 1
                continue
            steps = plan.get("steps", [])
            # Estimate duration: 110s boot/load + ~35s per high-level step + spoken ref_len
            spoken_sec = 0.0
            for st in steps:
                for turn in st.get("turns", []):
                    for r in turn.get("responses", []):
                        spoken_sec += float(r.get("ref_len") or 3.5)
            est = 115.0 + 28.0 * len(steps) + spoken_sec
            jobs.append(
                QuestJob(
                    quest_id=qid,
                    quest_name=qname,
                    path_name=p,
                    story=story,
                    step_count=len(steps),
                    est_seconds=round(est, 1),
                )
            )
    # Longest-Processing-Time-First (LPT) minimizes parallel makespan
    jobs.sort(key=lambda j: (j.est_seconds, j.step_count), reverse=True)
    if skipped:
        log(f"Compiled {len(jobs)} quest test job(s) ({skipped} skipped)")
    return jobs


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def arm_deadman_and_wait_ready(host: str, lease_minutes: int = 55, boot_timeout_sec: int = 300) -> None:
    """Wait for SSH + console desktop (`explorer.exe`) on worker and arm guest dead-man shutdown."""
    deadline = time.time() + boot_timeout_sec
    last_err = ""
    while time.time() < deadline:
        r = subprocess.run(
            ["ssh", "-o", "ConnectTimeout=8", "-o", "BatchMode=yes", host, "echo READY"],
            text=True,
            capture_output=True,
        )
        if r.returncode == 0 and "READY" in r.stdout:
            break
        last_err = (r.stderr or r.stdout).strip()
        time.sleep(6)
    else:
        raise RuntimeError(f"{host}: SSH did not become ready within {boot_timeout_sec}s ({last_err})")

    # Arm dead-man's switch + wait for interactive console Autologon (`explorer.exe`)
    ps_script = f"""
$ErrorActionPreference = 'Stop'
$autoDir = 'C:\\Users\\auto\\autopilot'
New-Item -ItemType Directory -Force -Path $autoDir | Out-Null

# Suppress Windows Server "Networks: Do you want to allow your PC to be discoverable?" flyout on cloned NICs
if (-not (Test-Path 'HKLM:\\SYSTEM\\CurrentControlSet\\Control\\Network\\NewNetworkWindowOff')) {{
    New-Item -Path 'HKLM:\\SYSTEM\\CurrentControlSet\\Control\\Network\\NewNetworkWindowOff' -Force | Out-Null
}}
Get-NetConnectionProfile -ErrorAction SilentlyContinue | Set-NetConnectionProfile -NetworkCategory Private -ErrorAction SilentlyContinue

$expUtc = (Get-Date).ToUniversalTime().AddMinutes({lease_minutes}).ToString('o')
Set-Content -Path "$autoDir\\lease.txt" -Value $expUtc -Encoding ASCII

$watchdog = @'
$leaseFile = 'C:\\Users\\auto\\autopilot\\lease.txt'
if (-not (Test-Path $leaseFile)) {{ exit 0 }}
try {{
    $raw = (Get-Content $leaseFile -Raw).Trim()
    $until = [DateTime]::Parse($raw).ToUniversalTime()
    if ([DateTime]::UtcNow -gt $until) {{
        Add-Content -Path 'C:\\Users\\auto\\autopilot\\deadman.log' -Value ("Expired at " + [DateTime]::UtcNow.ToString('o') + " (lease=" + $raw + "); shutting down")
        & shutdown.exe /s /t 0 /f /c "Moonshine fleet lease expired"
    }}
}} catch {{}}
'@
Set-Content -Path "$autoDir\\deadman_watchdog.ps1" -Value $watchdog -Encoding UTF8
$act = New-ScheduledTaskAction -Execute 'powershell.exe' -Argument "-NoProfile -ExecutionPolicy Bypass -File `"$autoDir\\deadman_watchdog.ps1`""
$trig = New-ScheduledTaskTrigger -Once -At (Get-Date).AddMinutes(2) -RepetitionInterval (New-TimeSpan -Minutes 5) -RepetitionDuration (New-TimeSpan -Days 7)
$prin = New-ScheduledTaskPrincipal -UserId 'SYSTEM' -LogonType ServiceAccount -RunLevel Highest
Register-ScheduledTask -TaskName 'MoonshineDeadManSwitch' -Action $act -Trigger $trig -Principal $prin -Force | Out-Null

$t0 = Get-Date
while (-not (Get-Process explorer -ErrorAction SilentlyContinue) -and ((Get-Date) - $t0).TotalSeconds -lt 90) {{
    Start-Sleep -Seconds 3
}}
if (-not (Get-Process explorer -ErrorAction SilentlyContinue)) {{
    throw "Interactive console session (explorer.exe) not up after 90s"
}}

# Dismiss any already-shown Windows Server "Networks" flyout in console Session 1 and verify 1920x1080
$dismissPs = @'
Add-Type -AssemblyName System.Windows.Forms
[System.Windows.Forms.SendKeys]::SendWait('{{ESC}}')
Start-Sleep -Milliseconds 250
[System.Windows.Forms.SendKeys]::SendWait('{{ESC}}')
if (Test-Path 'C:\\Users\\auto\\autopilot\\set_1080p.ps1') {{
    & powershell.exe -NoProfile -ExecutionPolicy Bypass -File 'C:\\Users\\auto\\autopilot\\set_1080p.ps1'
}}
'@
Set-Content -Path "$autoDir\\dismiss_flyouts.ps1" -Value $dismissPs -Encoding UTF8
$actDis = New-ScheduledTaskAction -Execute 'powershell.exe' -Argument "-NoProfile -WindowStyle Hidden -ExecutionPolicy Bypass -File `"$autoDir\\dismiss_flyouts.ps1`""
$prinAuto = New-ScheduledTaskPrincipal -UserId 'auto' -LogonType Interactive -RunLevel Highest
Register-ScheduledTask -TaskName 'MoonshineDismissFlyout' -Action $actDis -Principal $prinAuto -Force | Out-Null
Start-ScheduledTask -TaskName 'MoonshineDismissFlyout'
Start-Sleep -Seconds 2
Write-Output "READY_DESKTOP lease=$expUtc"
"""
    proc = subprocess.run(
        [str(HERE / "scripts" / "ps_stdin.sh"), host],
        input=ps_script,
        text=True,
        capture_output=True,
        timeout=150,
    )
    if proc.returncode != 0 or "READY_DESKTOP" not in proc.stdout:
        raise RuntimeError(f"{host}: failed to arm dead-man switch / desktop check: {proc.stdout} {proc.stderr}")


def refresh_lease(host: str, lease_minutes: int = 55) -> None:
    ps = (
        f"$expUtc = (Get-Date).ToUniversalTime().AddMinutes({lease_minutes}).ToString('o'); "
        "Set-Content -Path 'C:\\Users\\auto\\autopilot\\lease.txt' -Value $expUtc -Encoding ASCII"
    )
    subprocess.run(
        [str(HERE / "scripts" / "ps_stdin.sh"), host],
        input=ps + "\n",
        text=True,
        capture_output=True,
        timeout=30,
        check=False,
    )


def stage_mod_files_to_gcs(
    gcp: GcpEnv,
    local_mod_dir: Path,
    sync_voice_paks: bool = False,
) -> dict[str, tuple[str, str]]:
    """Compute local SHA-256s and stage compressed `.gz` objects once in GCS (`O(1)` home upload).

    Returns `{rel_path: (sha256, gcs_gz_uri)}` so all N GCE workers can pull changed files at
    10 Gbps inside Google's network instead of saturating Mac home upload N times.
    """
    import gzip

    candidates = [
        "mod.manifest",
        "Data/moonshine_names.pak",
        "Localization/English_xml.pak",
        "Data/Levels/kutnohorsko/moonshine_names.pak",
        "Data/Levels/kutnohorsko/moonshine_navmesh.pak",
        "Data/moonshine_mouth.pak",
    ]
    if sync_voice_paks:
        for vp in sorted((local_mod_dir / "Localization").glob("English*.pak")):
            rel = f"Localization/{vp.name}"
            if rel not in candidates:
                candidates.append(rel)
    else:
        # Always include small (<50 MB) supplemental delta voice paks such as English-part2.pak
        for vp in sorted((local_mod_dir / "Localization").glob("English-part*.pak")):
            if vp.name not in ("English-part0.pak", "English-part1.pak") and vp.stat().st_size < 50_000_000:
                rel = f"Localization/{vp.name}"
                if rel not in candidates:
                    candidates.append(rel)

    bucket = f"gs://moonshine-kcd2-{gcp.project}/qtest-sync"
    names_pak = local_mod_dir / "Data" / "moonshine_names.pak"
    if names_pak.is_file():
        import zipfile
        with zipfile.ZipFile(names_pak, "r") as zf:
            if "Scripts/mods/moonshine_baked_voice.lua" not in zf.namelist():
                raise RuntimeError(
                    f"{names_pak} is missing Scripts/mods/moonshine_baked_voice.lua; "
                    "pass --no-mod-sync or run scripts/bake_voice_pak.py --manifest-only first."
                )
    staged: dict[str, tuple[str, str]] = {}
    cache_dir = Path("/tmp/moonshine_gcs_stage_cache")
    cache_dir.mkdir(parents=True, exist_ok=True)

    for rel in candidates:
        src = local_mod_dir / rel
        if not src.is_file():
            continue
        sha = sha256_file(src)
        safe_name = rel.replace("/", "__")
        gcs_uri = f"{bucket}/{sha[:16]}_{safe_name}.gz"
        staged[rel] = (sha, gcs_uri)

        # Check if already present in GCS from an earlier sweep
        chk = gcp.run(["storage", "ls", gcs_uri], check=False, timeout=30)
        if chk.returncode == 0 and gcs_uri in (chk.stdout or ""):
            continue

        gz_local = cache_dir / f"{sha[:16]}_{safe_name}.gz"
        if not gz_local.is_file():
            with src.open("rb") as fin, gzip.open(gz_local, "wb", compresslevel=1) as fout:
                shutil.copyfileobj(fin, fout, length=4 * 1024 * 1024)
        mb_raw = src.stat().st_size / (1024 * 1024)
        mb_gz = gz_local.stat().st_size / (1024 * 1024)
        log(f"Staging {rel} once to GCS ({mb_raw:.1f} MB -> {mb_gz:.1f} MB gz)...")
        gcp.run(["storage", "cp", str(gz_local), gcs_uri], check=True, timeout=900)

    return staged


def sync_mod_delta(
    host: str,
    local_mod_dir: Path,
    staged_gcs: dict[str, tuple[str, str]] | None = None,
) -> None:
    """Sync only changed mod files to `C:/KCD2/Mods/moonshine_names` on `host` via GCS (or SSH fallback)."""
    if not staged_gcs:
        return

    present_rels = list(staged_gcs.keys())
    ps_lines = ["$base = 'C:\\KCD2\\Mods\\moonshine_names'"]
    for rel in present_rels:
        win_rel = rel.replace("/", "\\")
        ps_lines.append(
            f"$p = Join-Path $base '{win_rel}'; "
            f"if (Test-Path $p) {{ Write-Output ('{rel}=' + (Get-FileHash $p -Algorithm SHA256).Hash.ToLower()) }} "
            f"else {{ Write-Output '{rel}=MISSING' }}"
        )
    r = subprocess.run(
        [str(HERE / "scripts" / "ps_stdin.sh"), host],
        input="\n".join(ps_lines) + "\n",
        text=True,
        capture_output=True,
        timeout=120,
        check=True,
    )
    remote_hashes: dict[str, str] = {}
    for ln in r.stdout.splitlines():
        if "=" in ln:
            k, v = ln.strip().split("=", 1)
            remote_hashes[k] = v

    to_pull = [rel for rel in present_rels if remote_hashes.get(rel) != staged_gcs[rel][0]]
    if not to_pull:
        log(f"[{host}] Mod paks already match golden image (0 bytes to sync)")
        return

    log(f"[{host}] Pulling {len(to_pull)} changed mod file(s) from GCS inside Google network: {', '.join(to_pull)}")
    pull_ps = [
        "$ErrorActionPreference = 'Stop'",
        "$gcloud = (Get-Command gcloud -ErrorAction SilentlyContinue).Source",
        "if (-not $gcloud) { $gcloud = 'C:\\Program Files (x86)\\Google\\Cloud SDK\\google-cloud-sdk\\bin\\gcloud.cmd' }",
        "$dlDir = 'C:\\Users\\auto\\autopilot\\gcs_delta'",
        "New-Item -ItemType Directory -Force -Path $dlDir | Out-Null",
    ]
    for rel in to_pull:
        _sha, gcs_uri = staged_gcs[rel]
        leaf_gz = gcs_uri.rsplit("/", 1)[-1]
        dst_win = "C:\\KCD2\\Mods\\moonshine_names\\" + rel.replace("/", "\\")
        pull_ps.append(
            f"& $gcloud storage cp '{gcs_uri}' \"$dlDir\\{leaf_gz}\" | Out-Null\n"
            f"New-Item -ItemType Directory -Force -Path (Split-Path '{dst_win}') | Out-Null\n"
            f"$inFs = [System.IO.File]::OpenRead(\"$dlDir\\{leaf_gz}\")\n"
            f"$gz = New-Object System.IO.Compression.GZipStream($inFs, [System.IO.Compression.CompressionMode]::Decompress)\n"
            f"$outFs = [System.IO.File]::Create('{dst_win}')\n"
            f"$gz.CopyTo($outFs); $outFs.Close(); $gz.Close(); $inFs.Close()\n"
            f"Remove-Item \"$dlDir\\{leaf_gz}\" -Force -ErrorAction SilentlyContinue"
        )
    pull_ps.append("Write-Output 'GCS_DELTA_OK'")
    pr = subprocess.run(
        [str(HERE / "scripts" / "ps_stdin.sh"), host],
        input="\n".join(pull_ps) + "\n",
        text=True,
        capture_output=True,
        timeout=300,
    )
    if pr.returncode != 0 or "GCS_DELTA_OK" not in pr.stdout:
        raise RuntimeError(f"[{host}] GCS delta sync failed: {pr.stdout} {pr.stderr}")


def create_ephemeral_worker(
    gcp: GcpEnv,
    fleet_id: str,
    idx: int,
    candidate_pools: list[tuple[str, str, str]],
    pool_cursor_lock: threading.Lock,
    pool_cursor: list[int],
    spot: bool,
    disk_gb: int = 250,
) -> WorkerVM:
    name = f"cloud-qtest-{fleet_id}-{idx:02d}"
    pubkey = gcp.key_file.with_suffix(".pub").read_text(encoding="utf-8").strip()
    attempts = len(candidate_pools)
    last_err = ""

    for _ in range(attempts):
        with pool_cursor_lock:
            zone, mtype, gpu = candidate_pools[pool_cursor[0] % len(candidate_pools)]
            pool_cursor[0] += 1

        sched_args = (
            [
                "--provisioning-model=SPOT",
                "--instance-termination-action=DELETE",
                "--maintenance-policy=TERMINATE",
            ]
            if spot
            else ["--maintenance-policy=TERMINATE"]
        )
        cmd = [
            "compute",
            "instances",
            "create",
            name,
            "--zone",
            zone,
            "--machine-type",
            mtype,
            "--accelerator",
            f"type={gpu},count=1",
            *sched_args,
            "--image-family",
            gcp.image_family,
            "--boot-disk-size",
            f"{disk_gb}GB",
            "--boot-disk-type",
            "pd-balanced",
            "--boot-disk-auto-delete",
            "--tags",
            "moonshine",
            "--labels",
            f"moonshine=cloud,moonshine_fleet={fleet_id}",
            "--metadata",
            f"enable-windows-ssh=TRUE,ssh-keys=auto:{pubkey}",
            "--metadata-from-file",
            f"windows-startup-script-ps1={gcp.startup_ps1}",
            "--format=json",
        ]
        log(f"Creating {'Spot' if spot else 'On-Demand'} worker {name} in {zone} ({mtype} + {gpu})...")
        try:
            r = gcp.run(cmd, check=False, timeout=420)
        except subprocess.TimeoutExpired:
            # Check if GCP finished creating the VM right around the CLI timeout
            chk = gcp.run(
                ["compute", "instances", "describe", name, "--zone", zone, "--format=json"],
                check=False,
                timeout=30,
            )
            if chk.returncode == 0:
                r = chk
            else:
                gcp.run(["compute", "instances", "delete", name, "--zone", zone, "--delete-disks=all"], check=False)
                last_err = f"Timeout creating {name} in {zone}"
                continue
        if r.returncode == 0:
            info = json.loads(r.stdout)
            inst = info[0] if isinstance(info, list) else info
            ip = inst["networkInterfaces"][0]["accessConfigs"][0]["natIP"]
            env_file = MVC / "scripts" / "hosts" / f"{name}.env"
            shutil.copyfile(MVC / "scripts" / "hosts" / "cloud-1.env", env_file)
            log(f"Worker {name} RUNNING in {zone} at {ip}")
            return WorkerVM(
                name=name,
                zone=zone,
                machine_type=mtype,
                gpu=gpu,
                ip=ip,
                spot=spot,
                env_file=env_file,
            )

        err = (r.stderr or r.stdout).strip()
        last_err = err
        if "QUOTA_EXCEEDED" in err:
            if "GPUS_ALL_REGIONS" in err:
                log(f"Project-wide GPUS_ALL_REGIONS quota reached while creating {name}")
                break
            log(f"Regional/GPU quota reached in {zone} ({gpu}): {err.splitlines()[-1]}")
        elif "ZONE_RESOURCE_POOL_EXHAUSTED" in err or "STOCKOUT" in err or "unavailable" in err:
            log(f"Zone {zone} out of {gpu}; trying next zone...")
        else:
            log(f"Create {name} in {zone} failed: {err.splitlines()[-1]}")

    raise RuntimeError(f"Could not provision worker {name} across {attempts} candidate zones. Last error: {last_err}")


def delete_worker(gcp: GcpEnv | None, w: WorkerVM) -> None:
    if not w.is_cloud or gcp is None:
        return
    try:
        w.env_file.unlink(missing_ok=True)
    except Exception:
        pass
    r = gcp.run(
        ["compute", "instances", "delete", w.name, "--zone", w.zone, "--delete-disks=all"],
        check=False,
        timeout=180,
    )
    if r.returncode == 0 or "was not found" in (r.stderr or ""):
        log(f"Deleted worker {w.name} ({w.zone})")
    else:
        log(f"WARN: delete {w.name} ({w.zone}) returned: {(r.stderr or r.stdout).strip()}")


def cleanup_orphan_fleet_vms(gcp: GcpEnv, fleet_id: str | None = None) -> int:
    flt = "labels.moonshine_fleet:*" if not fleet_id else f"labels.moonshine_fleet={fleet_id}"
    r = gcp.run(
        [
            "compute",
            "instances",
            "list",
            "--filter",
            flt,
            "--format=json(name,zone,status,labels)",
        ],
        check=False,
    )
    if r.returncode != 0:
        return 0
    items = json.loads(r.stdout or "[]")
    if not items:
        log("Verified 0 ephemeral moonshine_fleet VMs remaining in GCP.")
        return 0
    for it in items:
        nm = it["name"]
        zn = it["zone"].rsplit("/", 1)[-1]
        log(f"Reaping ephemeral VM {nm} ({zn}, status={it.get('status')})...")
        gcp.run(["compute", "instances", "delete", nm, "--zone", zn, "--delete-disks=all"], check=False)
        (MVC / "scripts" / "hosts" / f"{nm}.env").unlink(missing_ok=True)
    return len(items)


def check_worker_alive_in_gcp(gcp: GcpEnv, w: WorkerVM) -> bool:
    r = gcp.run(
        ["compute", "instances", "describe", w.name, "--zone", w.zone, "--format=value(status)"],
        check=False,
        timeout=30,
    )
    return r.returncode == 0 and r.stdout.strip() == "RUNNING"


def run_single_job_on_worker(
    gcp: GcpEnv | None,
    w: WorkerVM,
    job: QuestJob,
    suite_dir: Path,
    timeout_sec: int,
    record_video: bool,
) -> JobResult:
    t0 = time.time()
    job.attempts += 1
    worker_out = suite_dir / "runs" / f"{job.quest_id}_{job.path_name}_try{job.attempts}"
    worker_out.mkdir(parents=True, exist_ok=True)

    if w.is_cloud:
        refresh_lease(w.name, lease_minutes=max(55, int(timeout_sec / 60) + 25))
    cmd = [
        str(HERE / "scripts" / "run_quest_test.sh"),
        "--host",
        w.name,
        "--quest",
        job.quest_id,
        "--path",
        job.path_name,
        "--timeout",
        str(timeout_sec),
        "--out-dir",
        str(worker_out),
    ]
    if not job.story:
        cmd.append("--single-scene")
    if record_video:
        cmd.append("--record-video")

    log(f"[{w.name}] START {job.quest_name} ({job.quest_id}, path={job.path_name}, steps={job.step_count})")
    proc = subprocess.run(cmd, text=True, capture_output=True)
    dur = round(time.time() - t0, 1)
    combined_log = (proc.stdout or "") + "\n" + (proc.stderr or "")
    (worker_out / "fleet_runner.log").write_text(combined_log, encoding="utf-8")

    reports = sorted(worker_out.glob("*/*/report.md"))
    rep_md = reports[-1] if reports else None

    if proc.returncode == 0:
        log(f"[{w.name}] PASS  {job.quest_name} ({job.path_name}) in {dur:.0f}s")
        return JobResult(
            job=job,
            worker_name=w.name,
            zone=w.zone,
            gpu=w.gpu,
            passed=True,
            status="PASS",
            duration_sec=dur,
            report_md=rep_md,
        )

    # Check if failure was due to GCP Spot preemption / VM shutdown (sshd closes 10-25s before GCP flips status from RUNNING)
    ssh_dropped = any(
        tok in combined_log
        for tok in (
            "Connection closed",
            "Connection reset",
            "Operation timed out",
            "Connection timed out",
            "Broken pipe",
            "kex_exchange_identification",
        )
    )
    if w.is_cloud and w.spot and gcp is not None:
        if ssh_dropped:
            time.sleep(8)
        ping = subprocess.run(
            ["ssh", "-o", "ConnectTimeout=6", "-o", "BatchMode=yes", w.name, "echo ALIVE"],
            text=True,
            capture_output=True,
        )
        if ssh_dropped or ping.returncode != 0 or not check_worker_alive_in_gcp(gcp, w):
            log(f"[{w.name}] PREEMPTED / unreachable during {job.quest_name} after {dur:.0f}s — will requeue on fresh worker")
            return JobResult(
                job=job,
                worker_name=w.name,
                zone=w.zone,
                gpu=w.gpu,
                passed=False,
                status="PREEMPTED",
                duration_sec=dur,
                report_md=rep_md,
                summary_line="Spot VM preempted or SSH lost mid-run",
            )

    reason = ""
    for ln in combined_log.splitlines():
        if any(k in ln for k in ("OVERALL:", "FAIL", "ABORT", "ERROR:")):
            reason = ln.strip()
    log(f"[{w.name}] FAIL  {job.quest_name} ({job.path_name}) in {dur:.0f}s — {reason}")
    return JobResult(
        job=job,
        worker_name=w.name,
        zone=w.zone,
        gpu=w.gpu,
        passed=False,
        status="FAIL",
        duration_sec=dur,
        report_md=rep_md,
        summary_line=reason[:200],
    )


def write_fleet_summary(
    suite_dir: Path,
    fleet_id: str,
    workers_used: list[WorkerVM],
    results: list[JobResult],
    wall_sec: float,
) -> Path:
    out_md = suite_dir / "fleet_summary.md"
    passed = sum(1 for r in results if r.passed)
    lines = [
        f"# GCP Parallel Quest Test Summary (`{fleet_id}`)",
        "",
        f"- **Result:** **{passed} / {len(results)} PASSED**",
        f"- **Wall-Clock Time:** `{wall_sec / 60.0:.1f} min` (`{wall_sec:.0f}s`)",
        f"- **Aggregate VM Play Time:** `{sum(r.duration_sec for r in results) / 60.0:.1f} min`",
        f"- **Workers Provisioned:** `{len(workers_used)}` ({', '.join(f'{w.name}@{w.zone}[{w.gpu}]' for w in workers_used)})",
        "",
        "| Quest | ID | Path | Status | Worker | Zone | Duration | Report |",
        "|---|---|---|---|---|---|---|---|",
    ]
    for r in results:
        rep_str = str(r.report_md) if r.report_md else "-"
        lines.append(
            f"| {r.job.quest_name} | `{r.job.quest_id}` | `{r.job.path_name}` | **{r.status}** | "
            f"`{r.worker_name}` | `{r.zone}` | `{r.duration_sec:.0f}s` | `{rep_str}` |"
        )
    out_md.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return out_md


def main() -> int:
    ap = argparse.ArgumentParser(description="Run parallel KCD2 quest tests across local hosts and ephemeral GCP GPU workers.")
    ap.add_argument("--workers", type=int, default=4, help="Target ephemeral GCP worker VMs (0 for local-only)")
    ap.add_argument(
        "--local-hosts",
        type=str,
        default="",
        help="Comma-separated persistent local hosts to run alongside GCP workers (e.g. wl2)",
    )
    ap.add_argument("--spot", dest="spot", action="store_true", default=True, help="Use Spot VMs (default)")
    ap.add_argument("--on-demand", dest="spot", action="store_false", help="Use standard On-Demand VMs")
    ap.add_argument(
        "--suite",
        choices=["default", "all-canonical", "all-paths"],
        default="default",
        help="Predefined quest suite when --quests is not specified",
    )
    ap.add_argument("--quests", type=str, default="", help="Comma-separated quest IDs or titles")
    ap.add_argument("--path", type=str, default="canonical", help="Dialogue path when not --all-paths")
    ap.add_argument("--all-paths", action="store_true", help="Test all enumerated branches per quest")
    ap.add_argument("--single-scene", action="store_true", help="Do not follow multi-scene story chains")
    ap.add_argument("--record-video", action="store_true", help="Capture review.mp4 on workers")
    ap.add_argument("--timeout", type=int, default=1800, help="Per-quest timeout in seconds")
    ap.add_argument("--image-family", type=str, default="kcd2-base", help="Golden GCE image family")
    ap.add_argument("--l4-zones", type=str, default=",".join(DEFAULT_L4_ZONES))
    ap.add_argument("--no-t4-fallback", action="store_true", help="Disable T4 vWS fallback when L4 stocked out")
    ap.add_argument("--no-mod-sync", action="store_true", help="Use mod already installed on golden image / local hosts")
    ap.add_argument("--sync-voice-paks", action="store_true", help="Also hash/sync Localization/English*.pak")
    ap.add_argument("--out-dir", type=Path, default=Path("/tmp/moonshine_quest_fleet"))
    ap.add_argument("--dry-run", action="store_true", help="Compile plans & print LPT schedule/cost without GCP VMs")
    ap.add_argument("--cleanup-orphans", action="store_true", help="Delete any leftover moonshine_fleet VMs and exit")
    args = ap.parse_args()

    if args.cleanup_orphans:
        gcp = GcpEnv(image_family=args.image_family)
        cleanup_orphan_fleet_vms(gcp)
        return 0

    default_db = MVC / "data" / "kcd2" / "npcs.sqlite"
    if not default_db.is_file():
        default_db = HERE / "data" / "kcd2" / "npcs.sqlite"
    mod_dir = HERE / "release" / "mod" / "moonshine_names"
    if not (mod_dir / "Data" / "moonshine_names.pak").is_file():
        raise RuntimeError(f"Built mod not found at {mod_dir}; run scripts/build_mod.sh first.")

    repo = pc.QuestRepository(default_db, mod_dir)
    jobs = build_jobs(
        repo=repo,
        suite=args.suite,
        quests_arg=args.quests,
        path_name=args.path,
        all_paths=args.all_paths,
        story=not args.single_scene,
    )
    if not jobs:
        log("No quest jobs matched.")
        return 1

    local_host_names = [h.strip() for h in args.local_hosts.split(",") if h.strip()]
    max_needed_cloud = max(0, len(jobs) - len(local_host_names))
    n_cloud = max(0, min(args.workers, max_needed_cloud))
    total_workers = len(local_host_names) + n_cloud
    if total_workers == 0:
        log("ERROR: 0 total workers requested (--workers and --local-hosts both empty).")
        return 1

    total_est_hr = sum(j.est_seconds for j in jobs) / 3600.0
    boot_overhead_hr = (n_cloud * 210.0) / 3600.0
    rate = 0.85 if args.spot else 1.55
    est_cost = ((total_est_hr * (n_cloud / total_workers)) + boot_overhead_hr) * rate
    est_wall_min = (jobs[0].est_seconds + (0.0 if local_host_names else 210.0)) / 60.0
    if total_workers < len(jobs):
        est_wall_min = max(est_wall_min, (sum(j.est_seconds for j in jobs) / total_workers + 120.0) / 60.0)

    log(
        f"Prepared {len(jobs)} quest job(s) across {len(local_host_names)} local ({','.join(local_host_names) or 'none'}) + "
        f"{n_cloud} {'Spot' if args.spot else 'On-Demand'} GCP worker(s) "
        f"(est wall ~{est_wall_min:.0f} min, est cloud cost ~${est_cost:.2f})"
    )
    for i, j in enumerate(jobs[:12], 1):
        log(f"  [{i:2d}] {j.quest_name:30s} ({j.quest_id}, path={j.path_name}, steps={j.step_count}, est={j.est_seconds:.0f}s)")
    if len(jobs) > 12:
        log(f"  ... and {len(jobs) - 12} more job(s)")

    if args.dry_run:
        return 0

    # Ensure local CoreML wav_transcribe binary is compiled once upfront before workers finish
    import judge as judge_mod  # noqa: E402
    judge_mod.ensure_wav_transcriber(HERE)

    gcp: GcpEnv | None = GcpEnv(image_family=args.image_family) if n_cloud > 0 else None
    fleet_id = dt.datetime.now().strftime("%m%d-%H%M%S")
    suite_dir = args.out_dir / f"{dt.datetime.now().strftime('%Y%m%d-%H%M%S')}_{fleet_id}"
    suite_dir.mkdir(parents=True, exist_ok=True)
    fleet_ssh_conf = Path(os.path.expanduser("~/.ssh/moonshine-fleet.conf"))
    if n_cloud > 0:
        ensure_ssh_fleet_include(fleet_ssh_conf)

    candidate_pools: list[tuple[str, str, str]] = [
        (z.strip(), "g2-standard-8", "nvidia-l4-vws")
        for z in args.l4_zones.split(",")
        if z.strip()
    ]
    if not args.no_t4_fallback:
        candidate_pools.extend((z, "n1-standard-8", "nvidia-tesla-t4-vws") for z in DEFAULT_T4_ZONES)

    workers: list[WorkerVM] = []
    workers_lock = threading.Lock()
    pool_cursor_lock = threading.Lock()
    pool_cursor = [0]
    stop_event = threading.Event()

    def handle_sig(signum: int, _frame: Any) -> None:
        log(f"Received signal {signum}; stopping fleet and deleting all ephemeral VMs...")
        stop_event.set()

    signal.signal(signal.SIGINT, handle_sig)
    signal.signal(signal.SIGTERM, handle_sig)

    t_start = time.time()
    results: list[JobResult] = []
    results_lock = threading.Lock()

    job_q: queue.Queue[QuestJob] = queue.Queue()
    for j in jobs:
        job_q.put(j)

    try:
        staged_gcs: dict[str, tuple[str, str]] | None = None
        if n_cloud > 0 and gcp is not None:
            ensure_firewall(gcp)
            if not args.no_mod_sync:
                staged_gcs = stage_mod_files_to_gcs(gcp, mod_dir, sync_voice_paks=args.sync_voice_paks)

        def worker_loop(w: WorkerVM) -> None:
            cur_w = w
            while not stop_event.is_set():
                try:
                    job = job_q.get_nowait()
                except queue.Empty:
                    return
                try:
                    res = run_single_job_on_worker(
                        gcp=gcp,
                        w=cur_w,
                        job=job,
                        suite_dir=suite_dir,
                        timeout_sec=args.timeout,
                        record_video=args.record_video,
                    )
                    if (
                        cur_w.is_cloud
                        and gcp is not None
                        and res.status == "PREEMPTED"
                        and job.preempt_count < 2
                        and not stop_event.is_set()
                    ):
                        job.preempt_count += 1
                        job_q.put(job)
                        delete_worker(gcp, cur_w)
                        try:
                            new_w = create_ephemeral_worker(
                                gcp,
                                fleet_id,
                                90 + job.preempt_count,
                                candidate_pools,
                                pool_cursor_lock,
                                pool_cursor,
                                args.spot,
                            )
                            with workers_lock:
                                workers.append(new_w)
                                write_ssh_fleet_conf(fleet_ssh_conf, workers, gcp.key_file)
                            arm_deadman_and_wait_ready(new_w.name)
                            if staged_gcs is not None:
                                sync_mod_delta(new_w.name, mod_dir, staged_gcs=staged_gcs)
                            cur_w = new_w
                        except Exception as rep_exc:
                            log(f"Replacement Spot worker unavailable ({rep_exc}); remaining workers will drain queue.")
                            return
                    elif not res.passed and res.duration_sec < 35.0 and job.attempts < 2 and not stop_event.is_set():
                        log(
                            f"WARN: [{cur_w.name}] failed {job.quest_name} in {res.duration_sec:.1f}s (host/setup failure); "
                            "requeueing job and retiring worker so it cannot drain the queue."
                        )
                        job_q.put(job)
                        if cur_w.is_cloud and gcp is not None:
                            delete_worker(gcp, cur_w)
                        return
                    else:
                        with results_lock:
                            results.append(res)
                finally:
                    job_q.task_done()

        def launch_local_slot(hname: str) -> None:
            r = subprocess.run(
                ["ssh", "-o", "ConnectTimeout=8", "-o", "BatchMode=yes", hname, "echo READY"],
                text=True,
                capture_output=True,
            )
            if r.returncode != 0 or "READY" not in r.stdout:
                log(f"WARN: local host {hname} unreachable over SSH; skipping ({(r.stderr or r.stdout).strip()})")
                return
            w = WorkerVM(
                name=hname,
                zone="local-lan",
                machine_type="local",
                gpu="local",
                ip=hname,
                spot=False,
                env_file=MVC / "scripts" / "hosts" / f"{hname}.env",
                is_cloud=False,
            )
            with workers_lock:
                workers.append(w)
            log(f"Local worker {hname} READY — starting immediately on longest job!")
            worker_loop(w)

        def launch_cloud_slot(slot_idx: int) -> None:
            assert gcp is not None
            if job_q.empty() or stop_event.is_set():
                return
            try:
                w = create_ephemeral_worker(
                    gcp,
                    fleet_id,
                    slot_idx,
                    candidate_pools,
                    pool_cursor_lock,
                    pool_cursor,
                    args.spot,
                )
            except Exception as exc:
                log(f"WARN: cloud worker slot {slot_idx} failed to provision: {exc}")
                return
            with workers_lock:
                workers.append(w)
                write_ssh_fleet_conf(fleet_ssh_conf, workers, gcp.key_file)
            try:
                arm_deadman_and_wait_ready(w.name)
                if staged_gcs is not None:
                    sync_mod_delta(w.name, mod_dir, staged_gcs=staged_gcs)
            except Exception as exc:
                log(f"WARN: cloud worker {w.name} failed readiness/sync and will be retired: {exc}")
                delete_worker(gcp, w)
                return
            worker_loop(w)
            # Delete each cloud worker as soon as the queue is empty so fast finishers don't sit idle!
            delete_worker(gcp, w)

        with concurrent.futures.ThreadPoolExecutor(max_workers=total_workers) as pool:
            futs: list[concurrent.futures.Future[None]] = []
            for hname in local_host_names:
                futs.append(pool.submit(launch_local_slot, hname))
            for idx in range(1, n_cloud + 1):
                futs.append(pool.submit(launch_cloud_slot, idx))
            for f in concurrent.futures.as_completed(futs):
                f.result()

        if not results and not stop_event.is_set():
            raise RuntimeError("0 jobs executed because no local or cloud workers became ready.")

    finally:
        if n_cloud > 0 and gcp is not None:
            log("Ensuring all ephemeral GCP fleet VMs are deleted...")
            cloud_ws = [w for w in workers if w.is_cloud]
            if cloud_ws:
                with concurrent.futures.ThreadPoolExecutor(max_workers=len(cloud_ws)) as del_pool:
                    list(del_pool.map(lambda w: delete_worker(gcp, w), cloud_ws))
            cleanup_orphan_fleet_vms(gcp, fleet_id=fleet_id)
            fleet_ssh_conf.write_text("# Managed by tools/quest_test/run_fleet.py — idle\n", encoding="utf-8")

    wall_sec = time.time() - t_start
    summary_md = write_fleet_summary(suite_dir, fleet_id, workers, results, wall_sec)
    passed = sum(1 for r in results if r.passed)
    log(f"=== Fleet Complete: {passed}/{len(jobs)} PASSED in {wall_sec / 60.0:.1f} min -> {summary_md} ===")
    return 0 if passed == len(jobs) else 1


if __name__ == "__main__":
    sys.exit(main())
