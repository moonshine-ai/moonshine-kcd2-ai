#!/usr/bin/env python3
"""Unit tests for tools/quest_test/run_fleet.py LPT scheduling and SSH config generation."""

from __future__ import annotations

import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(HERE / "tools" / "quest_test"))
import run_fleet as rf  # noqa: E402


class RunFleetTests(unittest.TestCase):
    def test_write_ssh_fleet_conf(self) -> None:
        with tempfile.TemporaryDirectory() as td:
            conf = Path(td) / "fleet.conf"
            key = Path("/tmp/fake_key")
            workers = [
                rf.WorkerVM(
                    name="wl2",
                    zone="local-lan",
                    machine_type="local",
                    gpu="local",
                    ip="wl2",
                    spot=False,
                    env_file=Path(td) / "wl2.env",
                    is_cloud=False,
                ),
                rf.WorkerVM(
                    name="cloud-qtest-01",
                    zone="us-central1-b",
                    machine_type="g2-standard-8",
                    gpu="nvidia-l4-vws",
                    ip="34.1.2.3",
                    spot=True,
                    env_file=Path(td) / "cloud-qtest-01.env",
                ),
                rf.WorkerVM(
                    name="cloud-qtest-02",
                    zone="us-east4-a",
                    machine_type="n1-standard-8",
                    gpu="nvidia-tesla-t4-vws",
                    ip="35.4.5.6",
                    spot=True,
                    env_file=Path(td) / "cloud-qtest-02.env",
                ),
            ]
            rf.write_ssh_fleet_conf(conf, workers, key)
            txt = conf.read_text(encoding="utf-8")
            self.assertNotIn("Host wl2", txt)
            self.assertIn("Host cloud-qtest-01\n    HostName 34.1.2.3\n", txt)
            self.assertIn("Host cloud-qtest-02\n    HostName 35.4.5.6\n", txt)
            self.assertIn("StrictHostKeyChecking no", txt)

    def test_dry_run_default_suite_lpt_sorted(self) -> None:
        mod_pak = HERE / "release" / "mod" / "moonshine_names" / "Data" / "moonshine_names.pak"
        if not mod_pak.is_file():
            self.skipTest("release/mod/moonshine_names not built locally")
        proc = subprocess.run(
            [
                sys.executable,
                str(HERE / "tools" / "quest_test" / "run_fleet.py"),
                "--dry-run",
                "--workers",
                "6",
                "--suite",
                "default",
            ],
            text=True,
            capture_output=True,
            check=True,
        )
        self.assertIn("Prepared 7 quest job(s)", proc.stdout)
        # Longest chain (Holy Jest, 4 scenes) should be scheduled first, Forget Me Not (1 scene) last
        idx_holy = proc.stdout.index("Holy Jest")
        idx_fmn = proc.stdout.index("Forget Me Not")
        self.assertLess(idx_holy, idx_fmn)


if __name__ == "__main__":
    unittest.main()
