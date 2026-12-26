#!/usr/bin/env python3
"""Unit tests for the KCD2 Quest Dialogue Quality Audit pipeline."""

from __future__ import annotations

import sys
import unittest
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO_ROOT))

from tools.quest_audit.graph_walker import ModQuestCorpus, resolve_provenance
from tools.quest_audit.mechanical_checks import load_audio_cache_meta, run_external_quest_lint, run_mechanical_checks
from tools.quest_audit.report_gen import build_mermaid_tree, render_quest_markdown
from tools.quest_audit.scoring import score_quest
from tools.quest_audit.source_checker import SourceCorpusResolver, render_landing_page_citations_html


class TestQuestAuditPipeline(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.db_path = REPO_ROOT.parent / "moonshine-voice-characters" / "data" / "kcd2" / "npcs.sqlite"
        if not cls.db_path.is_file():
            cls.db_path = REPO_ROOT / "data" / "kcd2" / "npcs.sqlite"
        cls.mod_dir = REPO_ROOT / "release" / "mod" / "moonshine_names"
        if not (cls.mod_dir / "Data" / "moonshine_names.pak").is_file():
            cls.mod_dir = Path("/tmp/moonshine_names_out")
        cls.corpus = ModQuestCorpus(cls.db_path, cls.mod_dir)
        cls.lint_map = run_external_quest_lint(cls.mod_dir, cls.db_path)
        cls.audio_meta = load_audio_cache_meta()

    def test_enabled_quests_count_and_walkthroughs(self) -> None:
        self.assertEqual(len(self.corpus.enabled_qids), 14)
        for qid in sorted(self.corpus.enabled_qids):
            ctx = self.corpus.build_context(qid)
            self.assertGreaterEqual(len(ctx.paths), 1, f"No paths extracted for {qid}")
            canon = next((p for p in ctx.paths if p.is_canonical), None)
            self.assertIsNotNone(canon, f"Missing canonical path for {qid}")
            self.assertGreaterEqual(len(canon.lines), 2, f"Canonical path too short for {qid}")

    def test_provenance_resolution(self) -> None:
        p1 = resolve_provenance(
            "moonshine_names_q_f26563c14f8a_gv_offer",
            "f26563c14f8a",
            {"offer": "My house is cursed"},
            {},
        )
        self.assertEqual((p1.table, p1.field), ("npc_quest_text", "offer"))
        p2 = resolve_provenance(
            "moonshine_names_q_979c4fccd41b_helper_key",
            "979c4fccd41b",
            {},
            {"helper_key": "How much for the key?"},
        )
        self.assertEqual((p2.table, p2.field), ("npc_quest_lines", "helper_key"))

    def test_canaries_detected_cleanly(self) -> None:
        # Canary 1: A Beggar's Heart (`21afed4cdb2c`) promises saint's bone with empty reward_class -> HUMAN_DECISION
        ctx_bh = self.corpus.build_context("21afed4cdb2c")
        iss_bh = run_mechanical_checks(ctx_bh, self.lint_map.get("21afed4cdb2c", []), self.audio_meta)
        reward_issues = [i for i in iss_bh if i.field == "npc_quest_lines.reward_class"]
        self.assertEqual(len(reward_issues), 1)
        self.assertEqual(reward_issues[0].disposition, "HUMAN_DECISION")

        # Canary 2: In the Stocks (`979c4fccd41b`) has `minutes` in helper lines -> AUTO_FIXABLE
        ctx_its = self.corpus.build_context("979c4fccd41b")
        iss_its = run_mechanical_checks(ctx_its, self.lint_map.get("979c4fccd41b", []), self.audio_meta)
        min_fields = {i.field for i in iss_its if "minute" in i.problem.lower()}
        self.assertIn("npc_quest_lines.helper_door", min_fields)
        self.assertIn("npc_quest_lines.helper_key_yes", min_fields)
        # Verify unwrapped greet_owed is NOT falsely flagged as empty on In the Stocks
        empty_owed = [i for i in iss_its if i.field == "npc_quest_lines.greet_owed"]
        self.assertEqual(len(empty_owed), 0)

        # Canary 3: Back on the Altar (`895f926a2b54`) surfaces quest_lint finding (deduplicated to 1)
        ctx_boa = self.corpus.build_context("895f926a2b54")
        iss_boa = run_mechanical_checks(ctx_boa, self.lint_map.get("895f926a2b54", []), self.audio_meta)
        lint_iss = [i for i in iss_boa if i.source == "quest_lint"]
        self.assertEqual(len(lint_iss), 1)
        self.assertEqual(lint_iss[0].disposition, "HUMAN_DECISION")

    def test_multi_hop_ancestor_and_epistemic_surname_detection(self) -> None:
        # 1. Multi-hop ancestor chain: Blind Pride (`b2e598e6c245`) follows `21afed4cdb2c` -> `1b754e7e1163` (Benesh Bell),
        # so Henry knowing "Benesh Bell" in Scene 3 is epistemically earned from Scene 1!
        ctx_bp = self.corpus.build_context("b2e598e6c245")
        self.assertTrue(any("1b754e7e1163" in ln for ln in ctx_bp.predecessor_summary))
        iss_bp = run_mechanical_checks(ctx_bp, [], {})
        self.assertEqual([i for i in iss_bp if i.category == "epistemic"], [])

        # 2. Synthetic premature surname leak: if Henry speaks `Dietrich` in `accept` when Geoffrey only said `Erhard`, flag AUTO_FIXABLE!
        ctx_gw = self.corpus.build_context("264c9b0cae91")
        ctx_gw.paths[0].lines[4].text = "I'll get your sealed letter back from Erhard Dietrich."
        ctx_gw.paths[0].lines[4].provenance = "npc_quest_lines.accept"
        iss_gw = run_mechanical_checks(ctx_gw, [], {})
        ep_iss = [i for i in iss_gw if i.category == "epistemic"]
        self.assertEqual(len(ep_iss), 1)
        self.assertEqual(ep_iss[0].disposition, "AUTO_FIXABLE")
        self.assertEqual(ep_iss[0].field, "npc_quest_lines.accept")

    def test_markdown_and_mermaid_generation(self) -> None:
        ctx = self.corpus.build_context("69e323aa6e55")  # Forget Me Not
        iss = run_mechanical_checks(ctx, self.lint_map.get("69e323aa6e55", []), self.audio_meta)
        card = score_quest(ctx, iss, None)
        mm = build_mermaid_tree(ctx, card)
        self.assertIn("flowchart LR", mm)
        md = render_quest_markdown(ctx, card)
        self.assertIn("Canonical Successful Walkthrough", md)
        self.assertIn("scripts/run_quest_test.sh", md)
        self.assertIn("Source-Story Sympathy & Primary Historical Grounding", md)

    def test_source_story_and_historical_citation_resolution(self) -> None:
        resolver = SourceCorpusResolver()
        try:
            # Every single story in the 86-quest corpus must resolve both its source story and >= 1 historical citation
            story_ids = sorted({self.corpus.stories_by_qid[qid]["story_id"] for qid in self.corpus.repo.quests})
            self.assertGreaterEqual(len(story_ids), 45)
            for sid in story_ids:
                dossier = resolver.get_story_dossier(sid)
                self.assertTrue(dossier.source_story_text, f"Empty source_story_text for {sid}")
                self.assertGreaterEqual(len(dossier.citations), 1, f"No historical citations resolved for {sid}")
                for cit in dossier.citations:
                    self.assertTrue(cit.url.startswith("http"), f"Invalid URL on {sid}/{cit.citation_id}: {cit.url}")

            # Verify direct archival record resolution (#233 on In the Stocks, #3060 on Words Must Not Fail)
            its_dossier = resolver.get_story_dossier("the-bell-ringer-s-name")
            self.assertIn("hap-233", {c.citation_id for c in its_dossier.citations})
            wmnf_dossier = resolver.get_story_dossier("a-prayer-of-her-own")
            self.assertIn("hap-3060", {c.citation_id for c in wmnf_dossier.citations})

            # Verify Holy Jest / A Beggar's Heart documents the intentional wafer-eating mice skip as sympathetic design
            bh_dossier = resolver.get_story_dossier("what-does-the-mouse-eat")
            self.assertTrue(
                any("mice" in note.lower() and "host" in note.lower() for note in bh_dossier.intentional_adaptations),
                "Expected documented intentional skip for wafer-eating mice stage on what-does-the-mouse-eat",
            )
            html_snip = render_landing_page_citations_html(bh_dossier)
            self.assertIn('id="historical-sources"', html_snip)
            self.assertIn("Summa Theologiae", html_snip)
        finally:
            resolver.close()


if __name__ == "__main__":
    unittest.main()
