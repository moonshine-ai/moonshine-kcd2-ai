#!/usr/bin/env python3
"""Unit tests for the KCD2 base-game quest audit adapter (`base_game_walker.py`)."""

from __future__ import annotations

import sys
import unittest
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
VOICE_CHARS_ROOT = REPO_ROOT.parent / "moonshine-voice-characters"
sys.path.insert(0, str(REPO_ROOT))
sys.path.insert(0, str(REPO_ROOT / "tools" / "quest_test"))

from tools.quest_audit.base_game_walker import BaseGameQuestCorpus, parse_base_skald_dialog  # noqa: E402
from tools.quest_audit.mechanical_checks import run_mechanical_checks  # noqa: E402
from tools.quest_audit.scoring import score_quest  # noqa: E402


class TestBaseGameQuestAudit(unittest.TestCase):
    def test_nested_decision_and_silent_camera_turn_parsing(self) -> None:
        sample_xml = b"""<?xml version="1.0" encoding="utf-8"?>
<Database Name="brambora">
  <Skald>
    <FaderDialog Name="zadani_questu">
      <Dialogue TechnicalStatus="Enabled">
        <Decision Name="dec1">
          <Sequences>
            <Sequence Name="seq1" EndType="Decision">
              <UiPrompt StringName="ui_p1" Text="Czech prompt" />
              <Elements>
                <Response Role="HENRY"><Text StringName="line_h1" Text="Czech Henry" /></Response>
                <Response Role="JAN_PARLER">
                  <Parenthetical><Text StringName="par1" Text="tise" /></Parenthetical>
                  <Text StringName="line_n1" Text="Czech Parler" />
                </Response>
                <Response Role="HENRY"><Commands><CameraCommand /></Commands></Response>
              </Elements>
              <Decision Name="dec2">
                <Sequences>
                  <Sequence Name="seq2" EndType="EndDialogue">
                    <UiPrompt StringName="ui_p2" Text="Accept" />
                    <Elements>
                      <Response Role="HENRY"><Text StringName="line_h2" Text="Czech accept" /></Response>
                    </Elements>
                  </Sequence>
                </Sequences>
              </Decision>
            </Sequence>
          </Sequences>
        </Decision>
      </Dialogue>
    </FaderDialog>
  </Skald>
</Database>"""
        loc = {
            "ui_p1": "Need help with the tower?",
            "line_h1": "Master Parler, do you need a hand?",
            "line_n1": "Keep your voice down, lad.",
            "ui_p2": "I'll forge it.",
            "line_h2": "I'll forge the axe for you.",
        }
        dlg, stats = parse_base_skald_dialog(sample_xml, loc)
        self.assertIsNotNone(dlg)
        assert dlg is not None
        self.assertEqual(set(dlg.decisions.keys()), {"dec1", "dec2"})
        self.assertEqual(dlg.decisions["dec1"].sequences[0].next_decision, "dec2")
        self.assertEqual(dlg.decisions["dec1"].sequences[0].prompt_text, "Need help with the tower?")
        self.assertEqual(stats["spoken_turns"], 3)
        self.assertEqual(stats["silent_turns"], 1)
        self.assertEqual(stats["parentheticals"], 1)

    @unittest.skipUnless(
        (REPO_ROOT / "build" / "base_game_Scripts.pak").is_file(),
        "build/base_game_Scripts.pak not staged locally",
    )
    def test_real_base_game_quest_context_and_scoring(self) -> None:
        corpus = BaseGameQuestCorpus(
            REPO_ROOT / "build" / "base_game_Scripts.pak",
            VOICE_CHARS_ROOT / "data" / "kcd2" / "English_xml.pak",
            VOICE_CHARS_ROOT / "data" / "kcd2" / "npcs.sqlite",
        )
        self.assertGreaterEqual(len(corpus.quest_entries), 120)
        self.assertIn("asiDoVezi", corpus.quest_entries)
        ctx, stats = corpus.build_context("asiDoVezi")
        self.assertEqual(ctx.name, "Warding Off Evil")
        self.assertGreater(stats.fader_dialog_count, 0)
        self.assertGreater(len(ctx.paths), 0)
        mech = run_mechanical_checks(ctx, [], {})
        card = score_quest(ctx, mech, None, bio_issues=[])
        self.assertGreater(card.raw_score, 0.0)


if __name__ == "__main__":
    unittest.main()
