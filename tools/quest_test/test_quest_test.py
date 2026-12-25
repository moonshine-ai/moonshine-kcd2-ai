#!/usr/bin/env python3
"""Unit tests for static quest test plan compilation and OCR/ASR fuzzy judging."""

from __future__ import annotations

import json
import sys
import tempfile
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO_ROOT = HERE.parent.parent
if str(HERE) not in sys.path:
    sys.path.insert(0, str(HERE))

import judge
import plan_compiler


class TestPlanCompiler(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        db = REPO_ROOT.parent / "moonshine-voice-characters" / "data" / "kcd2" / "npcs.sqlite"
        if not db.is_file():
            db = REPO_ROOT / "data" / "kcd2" / "npcs.sqlite"
        mod_dir = REPO_ROOT / "release" / "mod" / "moonshine_names"
        cls.repo = plan_compiler.QuestRepository(db, mod_dir)

    def test_all_quests_compile_canonical(self) -> None:
        self.assertGreaterEqual(len(self.repo.quests), 80)
        for qid in sorted(self.repo.quests):
            plan = self.repo.compile_quest_plan(qid, "canonical", include_chained_story=False)
            self.assertGreaterEqual(len(plan["steps"]), 2, f"Quest {qid} produced <2 steps")
            self.assertEqual(plan["steps"][0]["op"], "setup")
            self.assertEqual(plan["steps"][-1]["op"], "assert_state")

    def test_default_stories_and_alternate_paths(self) -> None:
        for title in plan_compiler.DEFAULT_STORIES:
            qid = self.repo.find_quest_by_name_or_id(title)
            paths = self.repo.list_paths(qid)
            self.assertIn("canonical", paths)
            self.assertGreaterEqual(len(paths), 2, f"Expected alternate paths for {title}")
            story_plan = self.repo.compile_quest_plan(qid, "canonical", include_chained_story=True)
            self.assertGreaterEqual(len(story_plan["quest_ids"]), 1)
            for alt in paths:
                alt_plan = self.repo.compile_quest_plan(qid, alt, include_chained_story=False)
                self.assertEqual(alt_plan["path"], alt)
                self.assertGreaterEqual(len(alt_plan["steps"]), 3)


class TestJudge(unittest.TestCase):
    def test_fuzzy_matcher_tolerates_minor_ocr_asr_noise(self) -> None:
        exp = "Master Klein, someone has been scraping tally marks by your cellar door."
        obs_good = "Master Klein someone has been scraping tally marks by your cellar door"
        obs_noisy = "Master Cline, someone's been scraping tally marks by your seller door."
        obs_wrong = "Good day to you, bailiff, have you seen my stray hound?"

        self.assertGreaterEqual(judge.compute_fuzzy_match(exp, obs_good)["combined"], 0.95)
        self.assertGreaterEqual(judge.compute_fuzzy_match(exp, obs_noisy)["combined"], 0.72)
        self.assertLess(judge.compute_fuzzy_match(exp, obs_wrong)["combined"], 0.35)

    def test_raw_at_localization_key_fails_verdict(self) -> None:
        with tempfile.TemporaryDirectory() as td:
            run_dir = Path(td)
            plan_path = run_dir / "plan.json"
            report_path = run_dir / "runner_report.txt"
            plan_path.write_text(
                json.dumps(
                    {
                        "title": "Synthetic Check",
                        "primary_quest_id": "test0001",
                        "quest_ids": ["test0001"],
                        "path": "canonical",
                        "keyterms": [],
                        "steps": [{"op": "setup"}],
                    }
                ),
                encoding="utf-8",
            )
            report_path.write_text("[moonshine_names] BRIDGE probe qtest COMPLETE all 1 steps finished\n", encoding="utf-8")
            (run_dir / "events.jsonl").write_text(
                json.dumps(
                    {
                        "t_sec": 1.0,
                        "event": "ocr_hud",
                        "step_index": 0,
                        "ocr_lines": ["@ui_mn_broken_key"],
                    }
                )
                + "\n",
                encoding="utf-8",
            )
            v = judge.judge_run(REPO_ROOT, plan_path, report_path, run_dir)
            self.assertEqual(v["verdict"], "FAIL")
            self.assertTrue(any("Raw '@'" in f for f in v["failures"]))


if __name__ == "__main__":
    unittest.main()
