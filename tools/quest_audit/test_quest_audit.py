#!/usr/bin/env python3
"""Unit tests for the KCD2 Quest Dialogue Quality Audit pipeline."""

from __future__ import annotations

import sys
import unittest
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO_ROOT))

from tools.quest_audit.bio_checker import is_card_withheld_by_issues, run_bio_consistency_checks
from tools.quest_audit.decision_reviewer import (
    DecisionReviewWorkspace,
    compute_decision_key,
    create_review_server,
    match_saved_decision,
)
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
        import copy as _copy

        # Canary 1: Synthetic physical reward promise with empty reward_class -> HUMAN_DECISION
        ctx_bh = _copy.deepcopy(self.corpus.build_context("21afed4cdb2c"))
        ctx_bh.reward_groschen = 0
        ctx_bh.reward_class = ""
        ctx_bh.reward_kind = "relic"
        ctx_bh.db_text["thanks"] = "Here is the saint's bone, take this relic with my blessing."
        iss_bh = run_mechanical_checks(ctx_bh, [], {})
        reward_issues = [i for i in iss_bh if i.field == "npc_quest_lines.reward_class"]
        self.assertEqual(len(reward_issues), 1)
        self.assertEqual(reward_issues[0].disposition, "HUMAN_DECISION")

        # Canary 2: Synthetic modern `minutes` in helper lines -> AUTO_FIXABLE
        ctx_its = _copy.deepcopy(self.corpus.build_context("979c4fccd41b"))
        ctx_its.db_lines["helper_door"] = "Give me five minutes to unlock the door."
        ctx_its.db_lines["helper_key_yes"] = "Wait two minutes until he steps out."
        iss_its = run_mechanical_checks(ctx_its, [], {})
        min_fields = {i.field for i in iss_its if "minute" in i.problem.lower()}
        self.assertIn("npc_quest_lines.helper_door", min_fields)
        self.assertIn("npc_quest_lines.helper_key_yes", min_fields)
        # Verify unwrapped greet_owed is NOT falsely flagged as empty on In the Stocks
        empty_owed = [i for i in iss_its if i.field == "npc_quest_lines.greet_owed"]
        self.assertEqual(len(empty_owed), 0)

        # Canary 3: Synthetic quest_lint finding deduplicated cleanly -> HUMAN_DECISION
        ctx_boa = self.corpus.build_context("895f926a2b54")
        syn_lint = [
            {"check": "emitted", "text": "synthetic lint finding", "allowed": False},
            {"check": "emitted", "text": "synthetic lint finding", "allowed": False},
        ]
        iss_boa = run_mechanical_checks(ctx_boa, syn_lint, {})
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

        # 2. Synthetic premature surname leak: if Henry speaks an unintroduced surname (`Silberstein`) in `accept`, flag AUTO_FIXABLE!
        ctx_gw = self.corpus.build_context("264c9b0cae91")
        ctx_gw.target_name = "Erhard Silberstein"
        henry_ln = next(ln for ln in ctx_gw.paths[0].lines if ln.speaker == "Henry")
        henry_ln.text = "I'll get your sealed letter back from Erhard Silberstein."
        henry_ln.provenance = "npc_quest_lines.accept"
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

    def test_npc_bio_consistency_update_bio_and_recast_detection(self) -> None:
        import copy as _copy

        # 1. Verify PersonaDb::written_is_sound mirror (`(soft)` allowed, hard issue blocks card)
        self.assertFalse(is_card_withheld_by_issues(""))
        self.assertFalse(is_card_withheld_by_issues("bio purple: 'relentless' (soft); repeated word (soft)"))
        self.assertTrue(is_card_withheld_by_issues("card leaves the letter to its second half"))

        # 2. Synthetic withheld runtime card -> AUTO_FIXABLE UPDATE_BIO
        ctx_w = _copy.deepcopy(self.corpus.build_context("b2cc2651365c"))
        ctx_w.cast_bios["giver"].person_issues = "card leaves the letter to its second half"
        ctx_w.cast_bios["giver"].card_withheld_at_runtime = True
        bio_iss_w = run_bio_consistency_checks("b2cc2651365c", ctx_w.kind, ctx_w.db_lines, ctx_w.cast_bios, None)
        withheld = [i for i in bio_iss_w if i.field == "npc_person[kkut_woman_223].card"]
        self.assertEqual(len(withheld), 1)
        self.assertEqual(withheld[0].disposition, "AUTO_FIXABLE")
        self.assertEqual(withheld[0].fix_mechanism, "UPDATE_BIO")

        # 3. Synthetic `routine: mining` vs stonemason bio (without routine override) -> AUTO_FIXABLE RECAST_NPC
        ctx_its = _copy.deepcopy(self.corpus.build_context("979c4fccd41b"))
        ctx_its.db_lines.pop("routine_day", None)
        ctx_its.cast_bios["giver"].routine_trade = "miner"
        ctx_its.cast_bios["giver"].routine_trade_why = "routine: mining"
        ctx_its.cast_bios["giver"].self_account = "I carve stone for the cathedral."
        ctx_its.cast_bios["giver"].long_bio = "A stonemason in Kuttenberg."
        ctx_its.cast_bios["giver"].card = "You are a stonemason."
        bio_iss_its = run_bio_consistency_checks("979c4fccd41b", ctx_its.kind, ctx_its.db_lines, ctx_its.cast_bios, None)
        recast_its = [i for i in bio_iss_its if i.fix_mechanism == "RECAST_NPC" and "kkut_additive_man_52" in i.field]
        self.assertEqual(len(recast_its), 1)
        self.assertEqual(recast_its[0].disposition, "AUTO_FIXABLE")

        # 4. Synthetic parish clerk wearing Miner's hat & Military sword (without dress_giver) -> AUTO_FIXABLE RECAST_NPC
        ctx_hj = _copy.deepcopy(self.corpus.build_context("1b754e7e1163"))
        ctx_hj.db_lines.pop("dress_giver", None)
        ctx_hj.db_lines.pop("strip_weapons_giver", None)
        ctx_hj.cast_bios["giver"].self_account = "I'm the parish clerk at St. James."
        ctx_hj.cast_bios["giver"].runtime_weapons = "Military sword"
        ctx_hj.cast_bios["giver"].appearance_summary = "Miner's hat, Military sword"
        bio_iss_hj = run_bio_consistency_checks("1b754e7e1163", ctx_hj.kind, ctx_hj.db_lines, ctx_hj.cast_bios, None)
        recast_hj = [i for i in bio_iss_hj if i.fix_mechanism == "RECAST_NPC" and "kkut_additive_man_17" in i.field]
        self.assertEqual(len(recast_hj), 1)
        self.assertEqual(recast_hj[0].disposition, "AUTO_FIXABLE")

        # 5. Synthetic banned `wench` in spoken `self_account` -> AUTO_FIXABLE UPDATE_BIO
        ctx_cc = _copy.deepcopy(self.corpus.build_context("0ef0965edb4e"))
        ctx_cc.cast_bios["giver"].self_account = "I'm no tavern wench to be pushed around."
        bio_iss_cc = run_bio_consistency_checks("0ef0965edb4e", ctx_cc.kind, ctx_cc.db_lines, ctx_cc.cast_bios, None)
        wench_iss = [i for i in bio_iss_cc if i.fix_mechanism == "UPDATE_BIO" and "wench" in i.problem.lower()]
        self.assertGreaterEqual(len(wench_iss), 1)

    def test_hitl_decision_review_workspace_and_http_api(self) -> None:
        import json as _json
        import shutil
        import tempfile
        import threading
        import urllib.request

        audit_src = REPO_ROOT / "reports" / "quest_audit"
        with tempfile.TemporaryDirectory() as tmpdir:
            tmp_audit = Path(tmpdir) / "quest_audit"
            tmp_audit.mkdir()
            # Copy two real quest JSON packets into an isolated sandbox so we never touch live decisions.json
            for rel in (
                "what-does-the-mouse-eat/21afed4cdb2c-a-beggar-s-heart.json",
                "the-bell-ringer-s-name/895f926a2b54-back-on-the-altar.json",
            ):
                dst = tmp_audit / rel
                dst.parent.mkdir(parents=True, exist_ok=True)
                shutil.copy2(audit_src / rel, dst)

            ws = DecisionReviewWorkspace(audit_dir=tmp_audit, db_path=self.db_path)
            try:
                self.assertGreaterEqual(len(ws.items), 2)
                # Verify item catalog search finds custom & shipped KCD2 items
                hits = ws.search_items("silver chalice", limit=5)
                self.assertTrue(any("6dc80a04-dad0-4259-a854-e085caa74cc1" == h["guid"] for h in hits))

                # Spin up real HTTP server on ephemeral port 0 and test GET/POST round-trip
                srv = create_review_server(ws, host="127.0.0.1", port=0)
                port = srv.server_address[1]
                th = threading.Thread(target=srv.serve_forever, daemon=True)
                th.start()
                try:
                    base = f"http://127.0.0.1:{port}"
                    html_page = urllib.request.urlopen(f"{base}/").read().decode("utf-8")
                    self.assertIn("Human Decision Workbench", html_page)

                    items_resp = _json.loads(urllib.request.urlopen(f"{base}/api/items").read().decode("utf-8"))
                    first_key = items_resp["items"][0]["decision_key"]
                    first_qid = items_resp["items"][0]["quest_id"]

                    q_resp = _json.loads(urllib.request.urlopen(f"{base}/api/quest/{first_qid}").read().decode("utf-8"))
                    self.assertEqual(q_resp["quest_id"], first_qid)
                    self.assertGreaterEqual(len(q_resp["paths"]), 1)
                    self.assertGreaterEqual(len(q_resp["cast_details"]), 1)

                    req = urllib.request.Request(
                        f"{base}/api/decide",
                        data=_json.dumps(
                            {
                                "decision_key": first_key,
                                "status": "decided",
                                "chosen_option_index": 1,
                                "note": "Use 15 groschen and rewrite thanks.",
                            }
                        ).encode("utf-8"),
                        headers={"Content-Type": "application/json"},
                        method="POST",
                    )
                    dec_resp = _json.loads(urllib.request.urlopen(req).read().decode("utf-8"))
                    self.assertTrue(dec_resp["ok"])
                    self.assertEqual(dec_resp["stats"]["counts"]["decided"], 1)

                    md_export = urllib.request.urlopen(f"{base}/decisions.md").read().decode("utf-8")
                    self.assertIn("Use 15 groschen and rewrite thanks.", md_export)
                    self.assertTrue((tmp_audit / "decisions.json").is_file())
                    self.assertTrue((tmp_audit / "DECISIONS.md").is_file())

                    # Verify fallback matching survives a simulated LLM re-phrasing of `problem` on re-audit
                    re_key = compute_decision_key(first_qid, items_resp["items"][0]["field"], items_resp["items"][0]["category"], "Slightly reworded problem statement on next run")
                    matched = match_saved_decision(ws.ledger, re_key, first_qid, items_resp["items"][0]["field"], items_resp["items"][0]["category"])
                    if items_resp["items"][0]["field"] not in ("(scene_level)", "npc_quest_lines.Skald Structure"):
                        self.assertIsNotNone(matched)
                finally:
                    srv.shutdown()
                    srv.server_close()
            finally:
                ws.close()


if __name__ == "__main__":
    unittest.main()
