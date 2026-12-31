#!/usr/bin/env python3
"""Unit tests for tools/eval_i18n.py (Layers 1, 2, 3, and 5)."""
from __future__ import annotations

import tempfile
import unittest
import zipfile
from pathlib import Path

import eval_i18n as qa


class TestEvalI18n(unittest.TestCase):
    def test_layer1_catches_pak_and_xml_invariants(self) -> None:
        with tempfile.TemporaryDirectory() as td:
            bad_pak = Path(td) / "German_xml.pak"
            # Violates ZIP_STORED + BOM + <?xml declaration
            xml_bytes = b"\xef\xbb\xbf<?xml version='1.0'?><Table><Row><Cell>k1</Cell><Cell>Hi</Cell><Cell>Hallo</Cell></Row></Table>"
            with zipfile.ZipFile(bad_pak, "w", compression=zipfile.ZIP_DEFLATED) as zf:
                zf.writestr("text__moonshine_names.xml", xml_bytes)
            rep = qa.Layer1Report("de")
            rows = qa.load_pak_strings(bad_pak, rep)
            self.assertEqual(rows, {"k1": "Hallo"})
            codes = {i.code for i in rep.errors}
            self.assertIn("pak_invariant", codes)
            self.assertIn("xml_bom", codes)
            self.assertIn("xml_decl", codes)

    def test_layer1_catches_translation_defects(self) -> None:
        pairs = [
            # Empty translation
            {"id": "t1", "en": "Hello there.", "target": ""},
            # Placeholder mismatch
            {"id": "t2", "en": "Pay {0} groschen.", "target": "Zahle Groschen."},
            # Leaked internal bracket note
            {"id": "t3", "en": "Where is the smith?", "target": "[What you know about this: He is at the forge.]"},
            # German modern polite 'Sie'
            {"id": "t4", "en": "Can you help me?", "target": "Können Sie mir helfen?"},
            # English bleed
            {"id": "t5", "en": "Good morning, traveler, welcome to Kuttenberg.", "target": "Good morning, traveler, welcome to Kuttenberg."},
            # Missing Czech canonical glossary term (Kutná Hora)
            {"id": "t6", "en": "He rode to Kuttenberg.", "target": "Jel do nějakého města."},
            # UI overflow
            {"id": "ui_chat", "en": "Chat", "target": "Ein sehr langes Gespräch mit jemandem beginnen", "kind": "ui"},
            # Clean valid German line
            {"id": "ok_de", "en": "Welcome to Kuttenberg, Henry. That will be a few groschen.",
             "target": "Willkommen in Kuttenberg, Heinrich. Das macht ein paar Groschen."},
        ]
        rep_de = qa.run_layer1("de", pairs)
        codes_de = {i.code for i in rep_de.issues}
        self.assertIn("empty_translation", codes_de)
        self.assertIn("placeholder_mismatch", codes_de)
        self.assertIn("leaked_bracket_note", codes_de)
        self.assertIn("de_modern_sie", codes_de)
        self.assertIn("english_bleed", codes_de)
        self.assertIn("ui_overflow", codes_de)
        # Clean line must have zero issues
        self.assertEqual([i for i in rep_de.issues if i.key == "ok_de"], [])

        rep_cs = qa.run_layer1("cs", [pairs[5]])
        self.assertIn("glossary_miss", {i.code for i in rep_cs.warnings})

    def test_layer1_wrong_script_for_japanese(self) -> None:
        rep = qa.run_layer1("ja", [{"id": "j1", "en": "Welcome to Kuttenberg.", "target": "Yokoso Kuttenberg e."}])
        self.assertIn("wrong_script", {i.code for i in rep.errors})

    def test_layer2_report_generation(self) -> None:
        with tempfile.TemporaryDirectory() as td:
            results = [
                {
                    "id": "q1",
                    "en": "I lost my mother's bone comb.",
                    "target": "Die alte Knochenkammer ist weg.",
                    "judge": {
                        "fidelity": 2,
                        "medieval_register": 4,
                        "grammar_formality": 4,
                        "naturalness": 3,
                        "back_translation": "The old bone chamber is gone.",
                        "issues": "Mistranslated 'bone comb' as 'bone chamber' (Knochenkammer).",
                    },
                },
                {
                    "id": "q2",
                    "en": "Good day, sir.",
                    "target": "Guten Tag, mein Herr.",
                    "judge": {
                        "fidelity": 5,
                        "medieval_register": 5,
                        "grammar_formality": 5,
                        "naturalness": 5,
                        "back_translation": "Good day, my lord.",
                        "issues": "",
                    },
                },
            ]
            md, html_p = qa.write_layer2_report(results, Path(td) / "report_de", "de")
            md_txt = md.read_text(encoding="utf-8")
            self.assertIn("Flagged (any score < 4):** 1", md_txt)
            self.assertIn("bone chamber", md_txt)
            self.assertNotIn("Guten Tag", md_txt)
            self.assertTrue(html_p.is_file())

    def test_layer3_wer_cer(self) -> None:
        wer, cer = qa.compute_wer_cer("Kde roste rulík zlomocný?", "Kde roste rulík zlomocný")
        self.assertEqual(wer, 0.0)
        self.assertEqual(cer, 0.0)
        wer2, cer2 = qa.compute_wer_cer("Welcome to Kuttenberg", "Welcome to Kittenberg")
        self.assertAlmostEqual(wer2, 1 / 3, places=3)
        self.assertGreater(cer2, 0.0)
        self.assertLess(cer2, 0.15)

    def test_layer5_review_packet(self) -> None:
        with tempfile.TemporaryDirectory() as td:
            out = qa.build_review_packet(
                "cs",
                [{"id": "ui_1", "kind": "ui", "en": "Chat", "target": "Promluvit"}],
                Path(td) / "packet_cs.html",
            )
            txt = out.read_text(encoding="utf-8")
            self.assertIn("Promluvit", txt)
            self.assertIn("Download Feedback JSON", txt)


if __name__ == "__main__":
    unittest.main()
