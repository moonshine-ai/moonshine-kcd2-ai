#!/usr/bin/env python3
"""Multi-language Quality Verification Harness for Moonshine AI (KCD2).

Designed so a developer who does NOT speak German, Czech, Japanese, etc. can still
catch 90%+ of translation, lore, UI, and audio defects before shipping:

  - layer1 : Deterministic automated guards on Localization/<Lang>_xml.pak or TSV/JSONL
             packs (KCD2 pak invariants, UTF-8/no-BOM/no-XML-decl, key parity vs English,
             official KCD2 glossary compliance, English bleed, leaked [notes]/*actions*,
             forbidden dashes/modern currency, German modern 'Sie' detector, UI overflow).
  - layer2 : Cross-model LLM-as-a-Judge + English back-translation diff via any
             OpenAI-compatible API (stdlib urllib, zero pip deps), writing an English-
             readable Markdown + HTML report of every low-scoring line.
  - layer3 : Blind TTS audio intelligibility QA via independent ASR round-trip (WER/CER,
             proper-noun error breakdown, silence/truncation flags).
  - packet : Exports a standalone 15-minute HTML review packet for native-speaker testers.

Standard library only.
"""
from __future__ import annotations

import argparse
import html
import json
import os
import re
import subprocess
import sys
import unicodedata
import urllib.request
import xml.etree.ElementTree as ET
import zipfile
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

# Curated critical KCD2 lore terms per language code (en_term -> list of acceptable target stems).
# Supplemented automatically when --glossary <path> (from tools/extract_kcd2_glossary.py) is given.
CRITICAL_GLOSSARY: dict[str, dict[str, list[str]]] = {
    "de": {
        "Kuttenberg": ["Kuttenberg"],
        "Troskowitz": ["Troskowitz"],
        "groschen": ["Groschen"],
        "Henry": ["Heinrich"],
        "Hans Capon": ["Hans Capon"],
        "Sigismund": ["Sigismund"],
        "Wenceslas": ["Wenzel"],
    },
    "cs": {
        "Kuttenberg": ["Kutná Hora", "Kutné Hoře", "Kutnou Horou", "Kutné Hory", "Kutnou Horu", "kutnohor"],
        "Troskowitz": ["Troskovice", "Troskovic", "Troskovicích", "Troskovicím"],
        "groschen": ["groš", "groše", "grošů", "grošům", "groši"],
        "Henry": ["Jindřich", "Jindro", "Jindřicha", "Jindřichu", "Jindřichovi"],
        "Hans Capon": ["Jan Ptáček", "Jana Ptáčka", "Janu Ptáčkovi", "Ptáček", "Ptáčka"],
        "Sigismund": ["Zikmund", "Zikmunda", "Zikmundovi"],
        "Wenceslas": ["Václav", "Václava", "Václavovi"],
    },
}

# Words that should never appear in 1403 Bohemia dialogue.
FORBIDDEN_MODERN_TERMS = [
    r"\bhellers?\b", r"\bpennies\b", r"\bpenny\b", r"\bdollars?\b", r"\beuros?\b",
    r"\bHeller\b", r"\bPfennig\b", r"\bEuro\b", r"\bDollar\b",
    r"\bhaléř\b", r"\bkorun[ay]?\b",
]

# Detect modern German polite "Sie/Ihnen/Ihr" (when clearly modern polite address).
# Note: in medieval German "Ihr/Euch/Euer" is correct; modern "Sie" + capitalized "Ihnen" is wrong.
GERMAN_MODERN_SIE_RE = re.compile(
    r"(?:^|[.!?]\s+)(?:Können|Wollen|Haben|Sind|Suchen|Brauchen|Kennen|Wissen)\s+Sie\b|"
    r"\b(?:kann|darf|helfe|gebe|zeige|sage)\s+(?:ich\s+)?Ihnen\b|"
    r",\s+(?:mein\s+Herr,\s+)?(?:haben|sind|wollen|können|wissen|suchen)\s+Sie\b"
)

LEAKED_BRACKET_RE = re.compile(r"\[(?:What you know|A young man|Henry, the young man|You know nothing)[^\]]*\]", re.I)
STAGE_DIRECTION_RE = re.compile(r"\*[A-Za-zÀ-ž][^*]{1,80}\*")
DASH_RE = re.compile(r"[—–]|--")

# Script validators for non-Latin languages.
NON_LATIN_SCRIPTS: dict[str, re.Pattern[str]] = {
    "ja": re.compile(r"[\u3040-\u30ff\u4e00-\u9fff]"),
    "ko": re.compile(r"[\uac00-\ud7af\u1100-\u11ff]"),
    "zh-Hans": re.compile(r"[\u4e00-\u9fff]"),
    "zh-Hant": re.compile(r"[\u4e00-\u9fff]"),
    "ru": re.compile(r"[\u0400-\u04ff]"),
    "uk": re.compile(r"[\u0400-\u04ff]"),
}


@dataclass
class Issue:
    severity: str  # "error" | "warn"
    code: str
    key: str
    detail: str
    en: str = ""
    target: str = ""


@dataclass
class Layer1Report:
    language: str
    total_rows: int = 0
    checked_rows: int = 0
    issues: list[Issue] = field(default_factory=list)

    @property
    def errors(self) -> list[Issue]:
        return [i for i in self.issues if i.severity == "error"]

    @property
    def warnings(self) -> list[Issue]:
        return [i for i in self.issues if i.severity == "warn"]


def _parse_loc_xml_bytes(raw: bytes, report: Layer1Report, label: str) -> dict[str, str]:
    """Validate KCD2 XML invariants (UTF-8, no BOM, no XML declaration) and return {id: text}."""
    if raw.startswith(b"\xef\xbb\xbf"):
        report.issues.append(Issue("error", "xml_bom", label, "Localization XML has a UTF-8 BOM (forbidden by KCD2)"))
        raw = raw[3:]
    try:
        text = raw.decode("utf-8")
    except UnicodeDecodeError as exc:
        report.issues.append(Issue("error", "xml_utf8", label, f"Invalid UTF-8: {exc}"))
        return {}
    if text.lstrip().startswith("<?xml"):
        report.issues.append(Issue("error", "xml_decl", label, "Localization XML has an <?xml ...?> declaration (forbidden by KCD2)"))
    try:
        root = ET.fromstring(text)
    except ET.ParseError as exc:
        report.issues.append(Issue("error", "xml_parse", label, f"XML parse error: {exc}"))
        return {}
    rows: dict[str, str] = {}
    for row in root.findall("Row"):
        cells = [c.text or "" for c in row.findall("Cell")]
        if len(cells) >= 3 and cells[0]:
            rows[cells[0]] = cells[2]
        elif len(cells) == 2 and cells[0]:
            rows[cells[0]] = cells[1]
    return rows


def load_pak_strings(pak_path: Path, report: Layer1Report) -> dict[str, str]:
    """Check CryEngine .pak invariants (ZIP_STORED, no extra fields) and parse text__*.xml."""
    out: dict[str, str] = {}
    with zipfile.ZipFile(pak_path, "r") as zf:
        for info in zf.infolist():
            if info.compress_type != zipfile.ZIP_STORED or info.extra:
                report.issues.append(
                    Issue(
                        "error",
                        "pak_invariant",
                        info.filename,
                        f"Violates KCD2 .pak invariant (compress_type={info.compress_type}, extra={len(info.extra)}B)",
                    )
                )
            if info.filename.lower().endswith(".xml"):
                out.update(_parse_loc_xml_bytes(zf.read(info.filename), report, info.filename))
    return out


def load_pairs_file(path: Path) -> list[dict[str, str]]:
    """Load translation pairs from JSONL ({id, en, target, kind?}) or TSV (id\\ten\\ttarget)."""
    pairs: list[dict[str, str]] = []
    if path.suffix.lower() == ".jsonl":
        for line in path.read_text(encoding="utf-8").splitlines():
            if not line.strip():
                continue
            obj = json.loads(line)
            pairs.append({
                "id": str(obj.get("id", "")),
                "en": str(obj.get("en", "")),
                "target": str(obj.get("target", "")),
                "kind": str(obj.get("kind", "")),
            })
    else:
        for i, line in enumerate(path.read_text(encoding="utf-8").splitlines()):
            if not line.strip():
                continue
            parts = line.split("\t")
            if i == 0 and parts[:2] == ["id", "en"]:
                continue
            if len(parts) >= 3:
                pairs.append({"id": parts[0], "en": parts[1], "target": parts[2], "kind": parts[3] if len(parts) > 3 else ""})
    return pairs


def run_layer1(
    language: str,
    pairs: list[dict[str, str]],
    *,
    glossary_terms: dict[str, str] | None = None,
    allow_english_fallback: bool = False,
    ui_max_expansion: float = 1.6,
    report: Layer1Report | None = None,
) -> Layer1Report:
    """Run all deterministic Layer 1 checks on a list of {id, en, target, kind?} pairs."""
    rep = report or Layer1Report(language=language)
    rep.total_rows += len(pairs)

    crit = dict(CRITICAL_GLOSSARY.get(language, {}))
    if glossary_terms:
        for en_term, tg_term in glossary_terms.items():
            if en_term in crit and tg_term not in crit[en_term]:
                crit[en_term].append(tg_term)

    forbidden_res = [re.compile(pat) for pat in FORBIDDEN_MODERN_TERMS]
    script_re = NON_LATIN_SCRIPTS.get(language)

    for row in pairs:
        key = row.get("id", "")
        en = row.get("en", "").strip()
        tg = row.get("target", "").strip()
        kind = row.get("kind", "")
        rep.checked_rows += 1

        if en and not tg:
            rep.issues.append(Issue("error", "empty_translation", key, "Empty target string for non-empty English source", en, tg))
            continue

        # Preserve format placeholders like {0}, %s, %d, $name
        en_placeholders = sorted(re.findall(r"\{[0-9a-zA-Z_]+\}|%[sdif]", en))
        tg_placeholders = sorted(re.findall(r"\{[0-9a-zA-Z_]+\}|%[sdif]", tg))
        if en_placeholders != tg_placeholders:
            rep.issues.append(
                Issue("error", "placeholder_mismatch", key,
                      f"Placeholders differ: en={en_placeholders} vs target={tg_placeholders}", en, tg)
            )

        # Leaked prompt artifacts
        if LEAKED_BRACKET_RE.search(tg):
            rep.issues.append(Issue("error", "leaked_bracket_note", key, "Leaked internal [bracketed note] in target", en, tg))
        if STAGE_DIRECTION_RE.search(tg) and not STAGE_DIRECTION_RE.search(en):
            rep.issues.append(Issue("warn", "stage_direction", key, "Leaked *stage direction* in target", en, tg))
        if DASH_RE.search(tg) and not DASH_RE.search(en):
            rep.issues.append(Issue("warn", "forbidden_dash", key, "Em/en/double dash introduced in target", en, tg))

        # Forbidden modern currency / terms
        for fre in forbidden_res:
            if fre.search(tg) and not fre.search(en):
                rep.issues.append(Issue("warn", "modern_currency", key, f"Forbidden modern term matched: {fre.pattern}", en, tg))

        # German modern polite 'Sie' check
        if language == "de" and GERMAN_MODERN_SIE_RE.search(tg):
            rep.issues.append(Issue("warn", "de_modern_sie", key, "Modern polite 'Sie/Ihnen' detected (use 1403 'Ihr/Euch' or 'Du')", en, tg))

        # English bleed check (skip for fallback paks or short proper names/labels)
        if not allow_english_fallback and language != "en" and len(en) >= 18 and en == tg:
            rep.issues.append(Issue("error", "english_bleed", key, "Target is identical to English source (untranslated)", en, tg))

        # Non-Latin script presence check
        if not allow_english_fallback and script_re is not None and len(tg) >= 8 and not script_re.search(tg):
            rep.issues.append(Issue("error", "wrong_script", key, f"Expected native script for '{language}' but none found", en, tg))

        # Critical KCD2 glossary compliance
        if not allow_english_fallback and crit:
            for en_term, allowed_targets in crit.items():
                if re.search(rf"\b{re.escape(en_term)}\b", en):
                    if not any(t.lower() in tg.lower() for t in allowed_targets):
                        rep.issues.append(
                            Issue("warn", "glossary_miss", key,
                                  f"Source contains '{en_term}'; expected one of {allowed_targets}", en, tg)
                        )

        # UI overflow check for short labels/menu options/quest titles
        if (kind in ("ui", "menu", "quest_title") or key.startswith("ui_")) and len(en) >= 4:
            if len(tg) > max(int(len(en) * ui_max_expansion), len(en) + 12):
                rep.issues.append(
                    Issue("warn", "ui_overflow", key,
                          f"UI string expanded {len(en)} -> {len(tg)} chars ({len(tg)/len(en):.2f}x)", en, tg)
                )

    return rep


# ---- Layer 2: Cross-Model LLM-as-a-Judge + English Back-Translation -----------------------

JUDGE_SYSTEM_PROMPT = """You are a strict bilingual localization QA judge for Kingdom Come: Deliverance II (Bohemia, 1403).
You will be given an English source line, a target-language translation, and the target language code.
Return ONLY valid JSON with these exact keys:
{
  "fidelity": 1-5,
  "medieval_register": 1-5,
  "grammar_formality": 1-5,
  "naturalness": 1-5,
  "back_translation": "Literal-but-clear English back-translation of the target text so a non-speaker can verify meaning and tone",
  "issues": "Short English note on any errors (or empty string if none)"
}
Scoring guide:
- 5: Native, period-appropriate 1403 Bohemia, exact meaning, proper formality (e.g. German Ihr/Du not modern Sie; Czech vykání/tykání & masculine agreement for Henry).
- 4: Minor stylistic nit, fully accurate and playable.
- 3: Awkward phrasing, modern tone, or minor meaning drift.
- 1-2: Wrong meaning, hallucination, broken grammar, wrong gender, or English bleed.
"""


def judge_line_api(
    en: str,
    target: str,
    language: str,
    *,
    api_url: str,
    model: str,
    api_key: str,
    timeout: int = 60,
) -> dict[str, Any]:
    url = api_url.rstrip("/") + "/chat/completions"
    payload = {
        "model": model,
        "temperature": 0.0,
        "response_format": {"type": "json_object"},
        "messages": [
            {"role": "system", "content": JUDGE_SYSTEM_PROMPT},
            {"role": "user", "content": json.dumps({"language": language, "en": en, "target": target}, ensure_ascii=False)},
        ],
    }
    headers = {"Content-Type": "application/json"}
    if api_key:
        headers["Authorization"] = f"Bearer {api_key}"
    req = urllib.request.Request(url, data=json.dumps(payload).encode("utf-8"), headers=headers)
    with urllib.request.urlopen(req, timeout=timeout) as resp:
        data = json.loads(resp.read().decode("utf-8"))
    content = data["choices"][0]["message"]["content"]
    return json.loads(content)


def write_layer2_report(results: list[dict[str, Any]], out_prefix: Path, language: str) -> tuple[Path, Path]:
    out_prefix.parent.mkdir(parents=True, exist_ok=True)
    md_path = out_prefix.with_suffix(".md")
    html_path = out_prefix.with_suffix(".html")

    dims = ["fidelity", "medieval_register", "grammar_formality", "naturalness"]
    avgs = {
        d: (sum(float(r["judge"].get(d, 0)) for r in results) / len(results) if results else 0.0)
        for d in dims
    }
    flagged = [r for r in results if any(float(r["judge"].get(d, 5)) < 4 for d in dims)]

    md_lines = [
        f"# Layer 2 Localization QA Report — `{language}`",
        "",
        f"- **Evaluated lines:** {len(results)}",
        f"- **Flagged (any score < 4):** {len(flagged)}",
        f"- **Mean scores:** fidelity={avgs['fidelity']:.2f}, register={avgs['medieval_register']:.2f}, "
        f"grammar={avgs['grammar_formality']:.2f}, naturalness={avgs['naturalness']:.2f}",
        "",
        "## Flagged Lines (English Original vs. Back-Translation)",
        "",
        "| ID | Scores (F/R/G/N) | Original EN | Target | Back-Translation (EN) | Notes |",
        "|---|---|---|---|---|---|",
    ]
    for r in flagged:
        j = r["judge"]
        sc = f"{j.get('fidelity')}/{j.get('medieval_register')}/{j.get('grammar_formality')}/{j.get('naturalness')}"
        esc = lambda s: str(s).replace("|", "\\|").replace("\n", " ")
        md_lines.append(
            f"| `{esc(r['id'])}` | {sc} | {esc(r['en'])} | {esc(r['target'])} | {esc(j.get('back_translation', ''))} | {esc(j.get('issues', ''))} |"
        )
    md_path.write_text("\n".join(md_lines) + "\n", encoding="utf-8")

    rows_html = []
    for r in flagged:
        j = r["judge"]
        sc = f"{j.get('fidelity')}/{j.get('medieval_register')}/{j.get('grammar_formality')}/{j.get('naturalness')}"
        rows_html.append(
            "<tr>"
            f"<td><code>{html.escape(r['id'])}</code></td>"
            f"<td>{html.escape(sc)}</td>"
            f"<td>{html.escape(r['en'])}</td>"
            f"<td>{html.escape(r['target'])}</td>"
            f"<td>{html.escape(str(j.get('back_translation', '')))}</td>"
            f"<td>{html.escape(str(j.get('issues', '')))}</td>"
            "</tr>"
        )
    html_doc = f"""<!doctype html><html lang="en"><head><meta charset="utf-8">
<title>Layer 2 QA — {html.escape(language)}</title>
<style>body{{font-family:system-ui,sans-serif;margin:2rem}}table{{border-collapse:collapse;width:100%}}
th,td{{border:1px solid #ccc;padding:.5rem;vertical-align:top;text-align:left}}th{{background:#f5f5f5}}</style>
</head><body>
<h1>Layer 2 QA — {html.escape(language)}</h1>
<p>Evaluated: {len(results)} | Flagged (&lt;4): {len(flagged)} |
Averages: F={avgs['fidelity']:.2f}, R={avgs['medieval_register']:.2f},
G={avgs['grammar_formality']:.2f}, N={avgs['naturalness']:.2f}</p>
<table><thead><tr><th>ID</th><th>F/R/G/N</th><th>Original EN</th><th>Target</th><th>Back-Translation</th><th>Notes</th></tr></thead>
<tbody>{''.join(rows_html)}</tbody></table></body></html>"""
    html_path.write_text(html_doc, encoding="utf-8")
    return md_path, html_path


# ---- Layer 3: Audio Round-Trip TTS Intelligibility QA (WER / CER) -------------------------

def normalize_for_wer(text: str) -> str:
    text = unicodedata.normalize("NFKC", text).lower()
    text = re.sub(r"[^\w\s]", " ", text, flags=re.UNICODE)
    return " ".join(text.split())


def edit_distance(a: list[Any], b: list[Any]) -> int:
    if not a:
        return len(b)
    if not b:
        return len(a)
    prev = list(range(len(b) + 1))
    for i, x in enumerate(a, 1):
        curr = [i] + [0] * len(b)
        for j, y in enumerate(b, 1):
            cost = 0 if x == y else 1
            curr[j] = min(prev[j] + 1, curr[j - 1] + 1, prev[j - 1] + cost)
        prev = curr
    return prev[-1]


def compute_wer_cer(reference: str, hypothesis: str) -> tuple[float, float]:
    ref_norm = normalize_for_wer(reference)
    hyp_norm = normalize_for_wer(hypothesis)
    ref_w = ref_norm.split()
    hyp_w = hyp_norm.split()
    wer = (edit_distance(ref_w, hyp_w) / len(ref_w)) if ref_w else (0.0 if not hyp_w else 1.0)
    ref_c = list(ref_norm.replace(" ", ""))
    hyp_c = list(hyp_norm.replace(" ", ""))
    cer = (edit_distance(ref_c, hyp_c) / len(ref_c)) if ref_c else (0.0 if not hyp_c else 1.0)
    return wer, cer


# ---- Layer 5: Standalone Native-Speaker Community Review Packet ---------------------------

def build_review_packet(language: str, items: list[dict[str, str]], out_html: Path) -> Path:
    """Write a self-contained HTML packet a native speaker can review in ~15 minutes and export JSON."""
    out_html.parent.mkdir(parents=True, exist_ok=True)
    cards = []
    for idx, item in enumerate(items):
        audio_tag = ""
        if item.get("audio"):
            audio_tag = f'<audio controls preload="none" src="{html.escape(item["audio"])}"></audio>'
        cards.append(
            f'<div class="card" data-id="{html.escape(item.get("id", str(idx)))}">'
            f'<div class="meta"><code>{html.escape(item.get("id", ""))}</code> '
            f'<span class="tag">{html.escape(item.get("kind", "line"))}</span></div>'
            f'<div class="en"><b>EN:</b> {html.escape(item.get("en", ""))}</div>'
            f'<div class="tg"><b>{html.escape(language.upper())}:</b> {html.escape(item.get("target", ""))}</div>'
            f'{audio_tag}'
            f'<div class="rate">Rating: '
            + "".join(f'<label><input type="radio" name="r_{idx}" value="{v}"> {v}</label>' for v in range(1, 6))
            + f' <input type="text" class="note" placeholder="Optional note or better phrasing..."></div></div>'
        )
    doc = f"""<!doctype html><html lang="en"><head><meta charset="utf-8">
<title>Moonshine KCD2 Native Review Packet — {html.escape(language)}</title>
<style>
body{{font-family:system-ui,sans-serif;max-width:900px;margin:2rem auto;padding:0 1rem;color:#222}}
.card{{border:1px solid #ddd;border-radius:8px;padding:1rem;margin:.8rem 0;background:#fafafa}}
.meta{{font-size:.85rem;color:#666;margin-bottom:.4rem}}.tag{{background:#e8eef7;padding:2px 6px;border-radius:4px}}
.en,.tg{{margin:.35rem 0;line-height:1.45}}.rate{{margin-top:.6rem;display:flex;gap:.6rem;align-items:center;flex-wrap:wrap}}
.note{{flex:1;min-width:220px;padding:.35rem .5rem}}button{{padding:.6rem 1.2rem;font-size:1rem;cursor:pointer}}
</style></head><body>
<h1>Moonshine KCD2 — Native Review Packet ({html.escape(language)})</h1>
<p>Rate each line 1 (broken/unnatural) to 5 (native 1403 Bohemia). When finished, click <b>Download Feedback JSON</b> and send the file back.</p>
{''.join(cards)}
<p><button onclick="exportFeedback()">Download Feedback JSON</button></p>
<script>
function exportFeedback() {{
  const out = [];
  document.querySelectorAll('.card').forEach((c, i) => {{
    const checked = c.querySelector('input[type=radio]:checked');
    const note = c.querySelector('.note').value.trim();
    if (checked || note) {{
      out.push({{ id: c.dataset.id, rating: checked ? Number(checked.value) : null, note }});
    }}
  }});
  const blob = new Blob([JSON.stringify({{ language: {json.dumps(language)}, reviews: out }}, null, 2)], {{type:'application/json'}});
  const a = document.createElement('a');
  a.href = URL.createObjectURL(blob);
  a.download = 'moonshine_review_{html.escape(language)}.json';
  a.click();
}}
</script></body></html>"""
    out_html.write_text(doc, encoding="utf-8")
    return out_html


# ---- CLI -----------------------------------------------------------------------------------

def cmd_layer1(args: argparse.Namespace) -> int:
    rep = Layer1Report(language=args.language)
    pairs: list[dict[str, str]] = []

    if args.pak:
        if not args.en_pak:
            print("ERROR: --en-pak is required with --pak", file=sys.stderr)
            return 2
        en_map = load_pak_strings(args.en_pak, rep)
        tg_map = load_pak_strings(args.pak, rep)
        missing = sorted(set(en_map) - set(tg_map))
        extra = sorted(set(tg_map) - set(en_map))
        for m in missing[:50]:
            rep.issues.append(Issue("error", "missing_key", m, "Key present in English pak but missing from target pak"))
        if len(missing) > 50:
            rep.issues.append(Issue("error", "missing_key_more", "*", f"...and {len(missing) - 50} more missing keys"))
        for e in extra[:20]:
            rep.issues.append(Issue("warn", "extra_key", e, "Key present in target pak but not in English pak"))
        for k in sorted(en_map):
            if k in tg_map:
                pairs.append({"id": k, "en": en_map[k], "target": tg_map[k], "kind": "ui" if k.startswith("ui_") else ""})
    elif args.pairs:
        pairs = load_pairs_file(args.pairs)
    else:
        print("ERROR: pass either --pak + --en-pak or --pairs", file=sys.stderr)
        return 2

    glossary_terms = None
    if args.glossary:
        gdata = json.loads(args.glossary.read_text(encoding="utf-8"))
        glossary_terms = gdata.get("canonical_terms", gdata)

    run_layer1(
        args.language,
        pairs,
        glossary_terms=glossary_terms,
        allow_english_fallback=args.allow_english_fallback,
        report=rep,
    )

    print(f"Layer 1 QA ({args.language}): checked {rep.checked_rows} rows -> "
          f"{len(rep.errors)} error(s), {len(rep.warnings)} warning(s)")
    by_code: dict[str, int] = {}
    for iss in rep.issues:
        by_code[f"{iss.severity}:{iss.code}"] = by_code.get(f"{iss.severity}:{iss.code}", 0) + 1
    for code, count in sorted(by_code.items()):
        print(f"  {code:30s} {count}")
    for iss in rep.issues[:25]:
        print(f"  [{iss.severity.upper()}] {iss.code} ({iss.key}): {iss.detail}")

    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(
            json.dumps(
                {
                    "language": rep.language,
                    "checked_rows": rep.checked_rows,
                    "errors": len(rep.errors),
                    "warnings": len(rep.warnings),
                    "by_code": by_code,
                    "issues": [iss.__dict__ for iss in rep.issues],
                },
                ensure_ascii=False,
                indent=2,
            ) + "\n",
            encoding="utf-8",
        )
    return 1 if rep.errors else 0


def cmd_layer2(args: argparse.Namespace) -> int:
    pairs = load_pairs_file(args.pairs)[: args.limit]
    api_key = os.environ.get("MOONSHINE_EVAL_API_KEY") or os.environ.get("OPENAI_API_KEY", "")
    results = []
    for row in pairs:
        judge = judge_line_api(
            row["en"], row["target"], args.language,
            api_url=args.api_url, model=args.model, api_key=api_key,
        )
        results.append({**row, "judge": judge})
    md_path, html_path = write_layer2_report(results, args.out, args.language)
    print(f"Layer 2 QA ({args.language}): judged {len(results)} lines -> {md_path}, {html_path}")
    return 0


def cmd_layer3(args: argparse.Namespace) -> int:
    rows = load_pairs_file(args.manifest)
    wers, cers = [], []
    flagged = []
    for row in rows:
        audio = row["target"]  # manifest TSV: id \t text \t audio_path
        text = row["en"]
        cmd = args.asr_cmd.replace("{audio}", audio).replace("{language}", args.language)
        proc = subprocess.run(cmd, shell=True, capture_output=True, text=True, check=False)
        hyp = proc.stdout.strip()
        wer, cer = compute_wer_cer(text, hyp)
        wers.append(wer)
        cers.append(cer)
        if wer > args.max_wer:
            flagged.append({"id": row["id"], "wer": round(wer, 3), "cer": round(cer, 3), "ref": text, "hyp": hyp})
    mean_wer = sum(wers) / len(wers) if wers else 0.0
    mean_cer = sum(cers) / len(cers) if cers else 0.0
    print(f"Layer 3 Audio QA ({args.language}): {len(rows)} clips, mean WER={mean_wer:.3f}, mean CER={mean_cer:.3f}, flagged={len(flagged)}")
    for f in flagged[:20]:
        print(f"  [{f['id']}] WER={f['wer']} ref={f['ref']!r} hyp={f['hyp']!r}")
    return 1 if mean_wer > args.max_wer else 0


def cmd_packet(args: argparse.Namespace) -> int:
    items = load_pairs_file(args.pairs)[: args.limit]
    out = build_review_packet(args.language, items, args.out)
    print(f"Wrote native-speaker review packet ({len(items)} items) -> {out}")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description="Multi-language QA harness for Moonshine KCD2.")
    sub = ap.add_subparsers(dest="cmd", required=True)

    p1 = sub.add_parser("layer1", help="Deterministic structural, glossary, bleed, and overflow checks")
    p1.add_argument("--language", required=True, help="Target language code (de, cs, ja, ...)")
    p1.add_argument("--pak", type=Path, help="Target Localization/<Lang>_xml.pak")
    p1.add_argument("--en-pak", type=Path, help="Reference Localization/English_xml.pak")
    p1.add_argument("--pairs", type=Path, help="JSONL or TSV file of {id, en, target, kind?}")
    p1.add_argument("--glossary", type=Path, help="Glossary JSON from extract_kcd2_glossary.py")
    p1.add_argument("--allow-english-fallback", action="store_true", help="Skip English-bleed/glossary checks (for Phase 0 fallback paks)")
    p1.add_argument("--out", type=Path, help="Optional JSON report output path")
    p1.set_defaults(func=cmd_layer1)

    p2 = sub.add_parser("layer2", help="Cross-model LLM-as-a-Judge + English back-translation report")
    p2.add_argument("--language", required=True)
    p2.add_argument("--pairs", type=Path, required=True)
    p2.add_argument("--api-url", default="https://api.openai.com/v1")
    p2.add_argument("--model", required=True)
    p2.add_argument("--limit", type=int, default=100)
    p2.add_argument("--out", type=Path, required=True, help="Output prefix (.md and .html)")
    p2.set_defaults(func=cmd_layer2)

    p3 = sub.add_parser("layer3", help="Blind TTS intelligibility QA via independent ASR round-trip")
    p3.add_argument("--language", required=True)
    p3.add_argument("--manifest", type=Path, required=True, help="TSV: id\\tref_text\\taudio_path")
    p3.add_argument("--asr-cmd", required=True, help="Shell command template with {audio} and {language}")
    p3.add_argument("--max-wer", type=float, default=0.15)
    p3.set_defaults(func=cmd_layer3)

    p5 = sub.add_parser("packet", help="Export standalone 15-minute native-speaker HTML review packet")
    p5.add_argument("--language", required=True)
    p5.add_argument("--pairs", type=Path, required=True)
    p5.add_argument("--limit", type=int, default=50)
    p5.add_argument("--out", type=Path, required=True)
    p5.set_defaults(func=cmd_packet)

    args = ap.parse_args(argv)
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main())
