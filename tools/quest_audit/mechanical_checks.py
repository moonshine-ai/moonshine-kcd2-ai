#!/usr/bin/env python3
"""Deterministic mechanical, lexical, epistemic, routine, audio, and reward parity checks.

Runs in <3 seconds across all 86 quests with zero LLM calls, classifying every finding into:
  - `AUTO_FIXABLE`: Can be resolved by a model rewrite of specific text fields in `npcs.sqlite`
  - `HUMAN_DECISION`: Requires a designer choice (quest kind, item GUID, routine override, or branch structure)
"""

from __future__ import annotations

import dataclasses
import json
import re
import subprocess
import sys
from pathlib import Path
from typing import Any

from .graph_walker import LEGACY_TEXT_COLS, MOD_ID, QuestAuditContext

HERE = Path(__file__).resolve().parent
REPO_ROOT = HERE.parents[1]
VOICE_CHARS_ROOT = REPO_ROOT.parent / "moonshine-voice-characters"
QUEST_LINT_PY = VOICE_CHARS_ROOT / "scripts" / "quest_lint.py"
LINT_ALLOW_TXT = VOICE_CHARS_ROOT / "data" / "kcd2" / "quest-design" / "lint-allow.txt"
AUDIO_META_JSON = REPO_ROOT / "build" / "tier1_baked_audio" / "_audio_cache_meta.json"

# 1. Zero-tolerance Narrative Bible prohibitions (bible.md §5.3, §8, §9.1)
BIBLE_BANNED_TERMS_RE = re.compile(r"\b(varlet|varlets|wench|wenches|gypsy|gypsies|romani)\b", re.I)
BIBLE_JEW_RE = re.compile(r"\b(jew|jews|jewish)\b(?!\s+(?:quarter|street))", re.I)
META_GAMING_RE = re.compile(r"\b(side\s*quest|quest\s*giver|experience\s*points|\bxp\b|loot\s*drop|npc|cutscene)\b", re.I)
ANIMAL_CRUELTY_RE = re.compile(
    r"\b(cockfight\w*|bear[- ]bait\w*|dog[- ]fight\w*|drown(?:ed|ing)?\s+(?:the\s+|a\s+)?(?:dog|cat|pups?|kittens?))\b",
    re.I,
)

# 2. 1403 Bohemia anachronisms & modern idioms (bible.md §5.3 & SKILL.md §10.B)
ANACHRONISM_PATTERNS: list[tuple[re.Pattern[str], str, str]] = [
    (
        re.compile(r"\b\d{1,2}\s*(?:a\.?m\.?|p\.?m\.?|o'clock)\b", re.I),
        "Modern clock hour (`AM`/`PM`/`o'clock`); 1403 Bohemia tells time by day-parts or church bells (`at dusk`, `before midnight`, `after matins`).",
        "Replace with period day-parts (`in the late evening`, `after vespers`, `before dawn`).",
    ),
    (
        re.compile(r"\b(?:wait\s+a\s+minute|in\s+a\s+minute|few\s+minutes(?:'\s*walk)?|minutes?\b)", re.I),
        "Modern time unit (`minute`/`minutes`) prohibited by `bible.md` §5.3 & §8.",
        "Use landmarks for distance (`just past the gate`, `down the lane`) or `a moment` / `a short while` for duration.",
    ),
    (
        re.compile(r"\b(?:an?\s+|one\s+|two\s+|half\s+an?\s+)?hours?(?:'s)?\s+walk\b", re.I),
        "Time-based walking distance (`an hour's walk`); `bible.md` §3.2 & §8 require directions by landmark and road.",
        "Replace with landmark directions (`past the cemetery`, `along the road toward Bylany`).",
    ),
    (
        re.compile(r"\b(?:town\s+watch|city\s+watch|police|detective|constable)\b", re.I),
        "Wrong civic institution; 1403 Kuttenberg/Trosky law is enforced by the `bailiff`, `catchpoles`, or `guards` (`SKILL.md` §10.B).",
        "Replace with `the bailiff` or `the guards`.",
    ),
    (
        re.compile(
            r"\b(standing\s+discount|criminal\s+conspiracy|cross-examin\w+|blackmail\w*|"
            r"okay|\bok\b|deal\s+with\s+it|keep\s+your\s+shirt\s+on|bought\s+the\s+lie|"
            r"call\s+it\s+square|stop\s+sweating|poor\s+maintenance|literally|basically|"
            r"potato\w*|tomato\w*|tobacco|maize|coffee|chocolate)\b",
            re.I,
        ),
        "Modern idiom, legalism, or post-1403 anachronism.",
        "Rewrite into plain, grounded 1403 English matching the speaker's class.",
    ),
]

STAGE_DIRECTION_RE = re.compile(r"<hic>|\*[^*]+\*|\[[^\]]+\]")
DASH_RE = re.compile("\u2014|\u2013|-{2,}|(?<= )-(?= )")
RAW_AT_KEY_RE = re.compile(r"(?:^|\s)@[A-Za-z_]{2,}")

# English/untranslated name anomalies
ODD_NAME_PATTERNS: list[tuple[re.Pattern[str], str]] = [
    (re.compile(r"\bMaster\s+Smith\b|\b(?:scribe|called)\s+Smith\b|\bSmith\b(?=\s+(?:in|at|by|who|has|had))"), "English surname `Smith` feels out of place in 1403 Bohemia (prefer anglicised Czech/German surname or trade `the scribe`)."),
    (re.compile(r"\bZelinarkin\s+dum\b", re.I), "Untranslated internal Czech house name `Zelinarkin dum` spoken in English dialogue."),
    (re.compile(r"\bPritoky\b"), "Inconsistent Czech spelling `Pritoky`; KCD2 English exonym in `bible.md` §8 is `Pschitoky`."),
]

# Immediate physical hand-over phrasing in `thanks` or `log_completed`
PHYSICAL_HANDOVER_RE = re.compile(
    r"\b(here(?:'s|\s+is|\s+are)\s+(?:the|your|a|some)\s+(?!what\s+i\s+know|what\s+they\s+say|the\s+word|the\s+secret|my\s+word)|"
    r"take\s+(?:this|these)\s+(?!word|advice|warning)|"
    r"(?:gave|handed|rewarded)\s+me\s+(?:with\s+)?(?:a|an|his|her|the|some)\s+"
    r"(?:bone|relic|hat|gloves|coat|cloak|hood|key|jug|loaf|bread|bacon|grain|cheese|sausage|wine|beer|ale|boots|shoes|ring|badge|knife|axe|potion))\b",
    re.I,
)

# Stock generic giver lines emitted when quest-specific overrides are absent
STOCK_OPENER = "Is there anything I can help you with?"
STOCK_ACCEPTS = {
    "I'll help you.",
    "Consider it done.",
    "Alright, I'm on my way.",
}

MECHANICAL_LINE_KEYS = {
    "spot_pos", "chest_pos", "chest_lock", "path", "brawl_with", "dress_giver", "dress_target",
    "dress_wed", "strip_weapons_giver", "strip_weapons_target", "cost_kept",
    "routine", "routine_day", "routine_day_target", "routine_day_target_until",
    "routine_day_helper", "routine_day_alt", "routine_bed_target", "routine_bed_by", "routine_home_at",
    "routine_cowed_target", "routine_gone_target", "routine_wed_target", "routine_wed_soul",
    "fast_travel_to", "fast_travel_holder_to",
    "fast_travel_hours", "fast_travel_at", "hail_hours", "hour_from", "hour_to",
    "cue_sound", "spot_lift", "loot_classes", "carry_class", "gift_classes",
    "keepsake_class", "reward_class", "reward_count", "min_health", "welcome", "item_kind",
    "item_of", "seen_with", "helper_soul", "counsel_soul", "onward_soul",
    "warn_soul", "wed_soul", "alt_soul", "alt_name", "alt_groschen", "bribe_groschen",
    "blackmail_groschen", "purse_groschen", "duel_quest", "after_quest_id", "after_how",
    "auto_next", "pay_groschen", "count", "unyielding", "truth_settles",
    "helper_door_price", "helper_key_price", "helper_skill", "open_on", "void_if_done",
}


@dataclasses.dataclass
class AuditIssue:
    issue_id: str
    source: str           # "mechanical" | "quest_lint" | "llm_judge"
    severity: str         # "blocker" | "major" | "minor" | "polish"
    category: str         # "reachability" | "epistemic" | "bible_period" | "voice_fluency" | "narrative_sense" | "reward_world" | "audio_loc" | "engagement"
    disposition: str      # "AUTO_FIXABLE" | "HUMAN_DECISION"
    quest_id: str
    field: str            # e.g. "npc_quest_lines.agreed" or "npc_quest_text.thanks" or "(quest_design)"
    line_ref: str = ""    # e.g. "[P1.03]"
    current_text: str = ""
    problem: str = ""
    proposed_fix: str = ""          # Exact in-voice rewrite when AUTO_FIXABLE
    human_options: list[str] = dataclasses.field(default_factory=list)  # Concrete options when HUMAN_DECISION
    fix_mechanism: str = ""         # "" | "QUEST_TEXT" | "UPDATE_BIO" | "RECAST_NPC" | "DESIGN_CHOICE"


def run_external_quest_lint(mod_dir: Path, db_path: Path) -> dict[str, list[dict[str, Any]]]:
    """Run `moonshine-voice-characters/scripts/quest_lint.py --json --show-allowed` once for all quests."""
    if not QUEST_LINT_PY.is_file():
        return {}
    cmd = [sys.executable, str(QUEST_LINT_PY), "--db", str(db_path), "--mod", str(mod_dir), "--json", "--show-allowed"]
    if LINT_ALLOW_TXT.is_file():
        cmd.extend(["--allow", str(LINT_ALLOW_TXT)])
    res = subprocess.run(cmd, capture_output=True, text=True)
    by_quest: dict[str, list[dict[str, Any]]] = {}
    for ln in res.stdout.splitlines():
        if ln.startswith("{"):
            try:
                obj = json.loads(ln)
                by_quest.setdefault(obj.get("quest", "-"), []).append(obj)
            except json.JSONDecodeError:
                pass
    return by_quest


def load_audio_cache_meta() -> dict[str, dict[str, Any]]:
    if not AUDIO_META_JSON.is_file():
        return {}
    try:
        return json.loads(AUDIO_META_JSON.read_text(encoding="utf-8"))
    except Exception:
        return {}


def run_mechanical_checks(
    ctx: QuestAuditContext,
    lint_findings: list[dict[str, Any]],
    audio_meta: dict[str, dict[str, Any]],
) -> list[AuditIssue]:
    issues: list[AuditIssue] = []
    seq_no = 0

    def add(
        *,
        source: str = "mechanical",
        severity: str,
        category: str,
        disposition: str,
        field: str,
        line_ref: str = "",
        current_text: str = "",
        problem: str,
        proposed_fix: str = "",
        human_options: list[str] | None = None,
    ) -> None:
        nonlocal seq_no
        seq_no += 1
        issues.append(
            AuditIssue(
                issue_id=f"M{seq_no:02d}",
                source=source,
                severity=severity,
                category=category,
                disposition=disposition,
                quest_id=ctx.quest_id,
                field=field,
                line_ref=line_ref,
                current_text=current_text,
                problem=problem,
                proposed_fix=proposed_fix,
                human_options=list(human_options or []),
            )
        )

    # 1. Surface `quest_lint.py` findings (both unallowed errors and allowed Stage-1 warnings), deduplicated
    seen_lint: set[tuple[str, str]] = set()
    for lf in lint_findings:
        chk = lf.get("check", "lint")
        txt = lf.get("text", "")
        if (chk, txt) in seen_lint:
            continue
        seen_lint.add((chk, txt))
        allowed = bool(lf.get("allowed"))
        if chk == "daylight":
            # Only flag if the quest hasn't already mitigated private daylight via `routine_day` or `hail`
            if not ctx.db_lines.get("routine_day") and not ctx.db_lines.get("hail"):
                add(
                    source="quest_lint",
                    severity="minor" if allowed else "major",
                    category="reward_world",
                    disposition="HUMAN_DECISION",
                    field="npc_quest_lines.routine_day",
                    problem=f"Quest giver spends daytime inside a private/trespass zone (`{txt}`), hiding their quest marker.",
                    human_options=[
                        "Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.",
                        "Add an outdoor `hail` bark + `welcome=1` household trespass exemption.",
                    ],
                )
        else:
            add(
                source="quest_lint",
                severity="minor" if allowed else "major",
                category="reachability",
                disposition="HUMAN_DECISION",
                field=f"quest_lint:{chk}",
                problem=f"`quest_lint.py` [{chk}]: {txt}",
                human_options=[
                    "If intentional cross-quest chaining (e.g. `find_holder_lead_next`), whitelist `next_quest` in `quest_lint.py`.",
                    "Otherwise fix the emitted Skald XML / Lua mismatch.",
                ],
            )

    # 2. Surface static Skald graph walker issues
    for gi in ctx.graph_issues:
        if gi.kind == "empty_response" and gi.node_name == "greet_offer":
            # Story continuation scenes chained via `next_offer_dec` may only hit `greet_offer` on cold walk-up,
            # but every cold-start quest benefits strongly from a hook greeting!
            add(
                severity="polish",
                category="voice_fluency",
                disposition="AUTO_FIXABLE",
                field="npc_quest_lines.greet_offer",
                problem=gi.detail,
                proposed_fix=f"Write a short 1-sentence walk-up hook in {ctx.giver_name}'s class voice hinting at their trouble.",
            )
        else:
            add(
                severity=gi.severity,
                category="reachability",
                disposition="AUTO_FIXABLE" if gi.field_hint else "HUMAN_DECISION",
                field=gi.field_hint or f"q_{ctx.quest_id}_{gi.dialog_suffix}.xml:{gi.node_name}",
                problem=gi.detail,
                human_options=(
                    ["Inspect Skald decision/sequence wiring in `mod/src/emit.cpp` and remove or wire the dead/locked branch."]
                    if not gi.field_hint
                    else []
                ),
            )

    # 3. Stock generic `opener` / `accept` polish detection
    if not ctx.db_lines.get("opener"):
        add(
            severity="polish",
            category="voice_fluency",
            disposition="AUTO_FIXABLE",
            field="npc_quest_lines.opener",
            current_text=STOCK_OPENER,
            problem="Uses generic fallback `opener` (\"Is there anything I can help you with?\") instead of reacting to the giver's demeanour or hook.",
            proposed_fix="Write a short, natural Henry opener tied to `greet_offer` (e.g. \"You look troubled. What's happened?\").",
        )
    if not ctx.db_lines.get("accept") and ctx.kind in ("ask", "travel", "mind"):
        add(
            severity="polish",
            category="voice_fluency",
            disposition="AUTO_FIXABLE",
            field="npc_quest_lines.accept",
            current_text="I'll help you.",
            problem=f"`{ctx.kind}` quest has no custom Henry `accept` line (`SKILL.md` §10.A).",
            proposed_fix="Add a concise, literal Henry `accept` line naming the specific favour.",
        )

    # 4. Field-level text checks (Bible hard bans, 1403 anachronisms, stage directions, dashes, journal length)
    all_text_fields: list[tuple[str, str, str]] = []
    for col, val in sorted(ctx.db_text.items()):
        if val and val.strip():
            all_text_fields.append(("npc_quest_text", col, val))
    for fk, val in sorted(ctx.db_lines.items()):
        if fk in MECHANICAL_LINE_KEYS or fk.startswith("since"):
            continue
        if val and val.strip():
            all_text_fields.append(("npc_quest_lines", fk, val))

    seen_anach_fields: set[str] = set()
    for tbl, fld, txt in all_text_fields:
        full_field = f"{tbl}.{fld}"

        m_ban = BIBLE_BANNED_TERMS_RE.search(txt) or BIBLE_JEW_RE.search(txt)
        if m_ban:
            add(
                severity="blocker",
                category="bible_period",
                disposition="AUTO_FIXABLE",
                field=full_field,
                current_text=txt,
                problem=f"Zero-tolerance Narrative Bible prohibited word `{m_ban.group(0)}` (`bible.md` §5.3, §8).",
                proposed_fix="Replace `varlet` with `hired hand`, `wench` with `housemaid`/`maidservant`, and remove any non-place ethnic references.",
            )

        m_cruel = ANIMAL_CRUELTY_RE.search(txt)
        if m_cruel:
            add(
                severity="blocker",
                category="bible_period",
                disposition="HUMAN_DECISION",
                field=full_field,
                current_text=txt,
                problem=f"Implied deliberate animal cruelty (`{m_cruel.group(0)}`) prohibited by `bible.md` §5.3.",
                human_options=[
                    "Reframe the incident as accidental loss, straying, wolves, or natural illness.",
                    "Replace the subplot if it hinges on harming an animal.",
                ],
            )

        m_meta = META_GAMING_RE.search(txt)
        if m_meta:
            add(
                severity="major",
                category="bible_period",
                disposition="AUTO_FIXABLE",
                field=full_field,
                current_text=txt,
                problem=f"Game-system / RPG meta-vocabulary `{m_meta.group(0)}` in prose (`bible.md` §5.3).",
                proposed_fix="Use `errand`, `favour`, `work`, or `trouble` instead.",
            )

        for pat, desc, hint in ANACHRONISM_PATTERNS:
            m_an = pat.search(txt)
            if m_an and full_field not in seen_anach_fields:
                seen_anach_fields.add(full_field)
                add(
                    severity="minor",
                    category="bible_period",
                    disposition="AUTO_FIXABLE",
                    field=full_field,
                    current_text=txt,
                    problem=f"Matched `{m_an.group(0)}`: {desc}",
                    proposed_fix=hint,
                )

        m_sd = STAGE_DIRECTION_RE.search(txt)
        if m_sd and fld != "letter":
            add(
                severity="major",
                category="audio_loc",
                disposition="AUTO_FIXABLE",
                field=full_field,
                current_text=txt,
                problem=f"Inline stage direction / tag `{m_sd.group(0)}` will be read literally by TTS or clutter subtitles.",
                proposed_fix="Remove stage-direction markup and convey tone through natural spoken words.",
            )

        if DASH_RE.search(txt):
            add(
                severity="polish",
                category="voice_fluency",
                disposition="AUTO_FIXABLE",
                field=full_field,
                current_text=txt,
                problem="Contains em/en/spaced dash (house style uses commas, colons, or full stops).",
                proposed_fix="Replace dash with a comma or full stop.",
            )

        if RAW_AT_KEY_RE.search(txt):
            add(
                severity="blocker",
                category="audio_loc",
                disposition="AUTO_FIXABLE",
                field=full_field,
                current_text=txt,
                problem="Raw `@` localization token inside prose string.",
                proposed_fix="Replace raw `@key` with plain English text.",
            )

        for n_pat, n_desc in ODD_NAME_PATTERNS:
            if n_pat.search(txt):
                disp = "HUMAN_DECISION" if "Smith" in n_desc else "AUTO_FIXABLE"
                add(
                    severity="minor",
                    category="bible_period",
                    disposition=disp,
                    field=full_field,
                    current_text=txt,
                    problem=n_desc,
                    proposed_fix="" if disp == "HUMAN_DECISION" else "Use standard KCD2 English settlement/landmark naming.",
                    human_options=(
                        [
                            "Rename the NPC's `generated_name` surname to a Bohemian/German name (e.g. `Schreiber` / `Kovar`) and re-run.",
                            "Refer to him by given name and trade (`Master Martin the scribe`) in dialogue.",
                        ]
                        if disp == "HUMAN_DECISION"
                        else []
                    ),
                )

        # Journal word-count & Completed-vs-Updated sanity
        if fld.startswith("log_"):
            wc = len(txt.split())
            if wc < 10:
                add(
                    severity="minor",
                    category="voice_fluency",
                    disposition="AUTO_FIXABLE",
                    field=full_field,
                    current_text=txt,
                    problem=f"Journal entry is overly terse ({wc} words; `bible.md` §3.2 target is 13–33 words).",
                    proposed_fix="Expand slightly in Henry's wry 1st-person past-tense register (include giver reaction or dry aside).",
                )
            elif wc > 52:
                add(
                    severity="polish",
                    category="voice_fluency",
                    disposition="AUTO_FIXABLE",
                    field=full_field,
                    current_text=txt,
                    problem=f"Journal entry is long ({wc} words; `bible.md` §3.2 micro-quest target is 13–33 words).",
                    proposed_fix="Tighten to 1–3 crisp sentences in Henry's diary voice.",
                )
            if fld.startswith("log_completed") and re.search(
                r"\b(?:now\s+i\s+(?:just\s+)?(?:need|have|must|should)\s+to\s+(?:bring|take|return|go\s+back|tell)|i\s+should\s+get\s+it\s+back\s+to)\b",
                txt,
                re.I,
            ):
                add(
                    severity="major",
                    category="narrative_sense",
                    disposition="AUTO_FIXABLE",
                    field=full_field,
                    current_text=txt,
                    problem=f"Terminal `{fld}` journal log reads like a mid-quest `Updated` log (tells the player they still need to return/hand in after the quest already closed!).",
                    proposed_fix=f"Rewrite `{fld}` in past tense recording the completed hand-in to {ctx.giver_name} and their reaction.",
                )

    # 5. UI Prompt length check across all emitted dialogs (deduplicated; Skald wraps multi-line prompts, flag > 180 chars)
    seen_prompts: set[str] = set()
    for suf, dlg in ctx.dialogs.items():
        for dn, dec in dlg.decisions.items():
            for seq in dec.sequences:
                pk = seq.prompt_key or f"{suf}.{seq.name}"
                if pk in seen_prompts:
                    continue
                if len(seq.prompt_text) > 180:
                    seen_prompts.add(pk)
                    add(
                        severity="polish",
                        category="audio_loc",
                        disposition="AUTO_FIXABLE",
                        field=pk,
                        current_text=seq.prompt_text,
                        problem=f"Dialogue choice prompt is very long ({len(seq.prompt_text)} chars; concise literal prompts read cleaner in Skald menus).",
                        proposed_fix="Trim menu `UiPrompt` while keeping the full spoken `<Response>` intact if needed.",
                    )

    # 6. Reward Promise vs. Actual In-Game Delivery Parity
    has_money = ctx.reward_groschen > 0 or ctx.kind == "duel"
    has_item = bool(ctx.reward_class.strip() or ctx.db_lines.get("gift_classes", "").strip())
    if not has_money and not has_item:
        thanks_and_log = f"{ctx.db_text.get('thanks', '')} {ctx.db_text.get('log_completed', '')}"
        m_phys = PHYSICAL_HANDOVER_RE.search(thanks_and_log)
        if ctx.reward_kind in ("relic", "clothing", "key", "wine") or m_phys:
            matched_phrase = m_phys.group(0) if m_phys else f"reward_kind={ctx.reward_kind!r} ({ctx.reward_text})"
            add(
                severity="major",
                category="reward_world",
                disposition="HUMAN_DECISION",
                field="npc_quest_lines.reward_class",
                current_text=ctx.db_text.get("thanks", ""),
                problem=(
                    f"Quest promises/logs an immediate physical reward (`{matched_phrase}` — slate: {ctx.reward_text!r}), "
                    f"but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory!"
                ),
                human_options=[
                    "Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.",
                    "Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.",
                    "If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.",
                ],
            )

    # 7. Path-by-Path Epistemic Premature Surname / Nickname Leak Check
    # Check if Henry speaks a target's surname or descriptive nickname before any NPC/clue/predecessor introduced it on that path!
    if ctx.target_name and " " in ctx.target_name:
        parts = ctx.target_name.split()
        # Extract non-trivial byname/surname tokens (skipping "of", "the", settlement names, trades)
        settlements_lower = {
            (p.get("settlement") or "").lower() for p in ctx.cast_profiles.values()
        } | {"kuttenberg", "bylany", "suchdol", "pschitoky", "horschan", "miskowitz", "grund", "sedletz", "troskowitz", "semine", "tachov", "zhelejov"}
        trades_lower = {"baker", "smith", "blacksmith", "miller", "tailor", "saddler", "butcher", "cooper", "mason", "scribe", "priest", "monk", "bailiff"}
        distinctive_tokens = [
            tok for tok in parts[1:]
            if len(tok) >= 4
            and tok[0].isupper()
            and tok.lower() not in ("from", "the", "young", "elder")
            and tok.lower() not in settlements_lower
            and tok.lower() not in trades_lower
        ]
        if distinctive_tokens:
            pred_blob = " ".join(ctx.predecessor_summary)
            leaked_fields: set[str] = set()
            for path in ctx.paths:
                known_text = pred_blob
                for pl in path.lines:
                    if pl.speaker == "Henry":
                        for dtok in distinctive_tokens:
                            if re.search(rf"\b{re.escape(dtok)}\b", pl.text) and not re.search(rf"\b{re.escape(dtok)}\b", known_text):
                                prov = pl.provenance or f"{pl.dialog_file}:{pl.sequence_name}"
                                if prov not in leaked_fields:
                                    leaked_fields.add(prov)
                                    add(
                                        severity="major",
                                        category="epistemic",
                                        disposition="AUTO_FIXABLE",
                                        field=prov,
                                        line_ref=pl.line_id,
                                        current_text=pl.text,
                                        problem=(
                                            f"On path `{path.path_id}`, Henry uses `{dtok}` (from `{ctx.target_name}`) "
                                            f"before any prior spoken line or predecessor scene on this path introduced that surname/byname."
                                        ),
                                        proposed_fix=f"Refer to `{parts[0]}` by given name or trade (or have {ctx.giver_name} state `{ctx.target_name}` in `offer`).",
                                    )
                    else:
                        known_text += " " + pl.text

    # 8. Baked Audio & Voice Consistency Check (when `_audio_cache_meta.json` is available)
    if audio_meta:
        bad_henry_voice: list[str] = []
        for suf, dlg in ctx.dialogs.items():
            for dec in dlg.decisions.values():
                for seq in dec.sequences:
                    if seq.name == "freeform":
                        continue
                    for r in seq.responses:
                        if r.speaker_kind == "henry" and r.string_name:
                            ogg_key = f"tmck_{r.string_name}.ogg"
                            meta = audio_meta.get(ogg_key)
                            if meta and meta.get("backend") != "phonon_spencer":
                                bad_henry_voice.append(ogg_key)
        if bad_henry_voice:
            add(
                severity="major",
                category="audio_loc",
                disposition="HUMAN_DECISION",
                field="build/tier1_baked_audio",
                problem=f"{len(bad_henry_voice)} Henry audio clip(s) were not synthesized with `phonon_spencer`: {bad_henry_voice[:3]} (`SKILL.md` §10.A).",
                human_options=["Run `scripts/bake_henry_phonon.py` to regenerate Henry lines with Phonon `spencer`."],
            )

    return issues
