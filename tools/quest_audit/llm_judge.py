#!/usr/bin/env python3
"""Calibrated LLM narrative, epistemic, voice, 1403-period, and engagement judge.

Uses the exact Vertex AI setup from `moonshine-voice-characters/scripts/generate_kcd2_bios.py`
(`gemini-3.1-pro-preview` on `charming-opus-506200-t3`), caching structured JSON verdicts by
content SHA in `build/quest_audit_cache/verdicts.sqlite` (strictly read-only wrt `npcs.sqlite`).
"""

from __future__ import annotations

import hashlib
import json
import os
import sqlite3
import threading
import time
from datetime import datetime, timezone
from pathlib import Path
from typing import Any

from .graph_walker import QuestAuditContext
from .mechanical_checks import AuditIssue

HERE = Path(__file__).resolve().parent
REPO_ROOT = HERE.parents[1]
VOICE_CHARS_ROOT = REPO_ROOT.parent / "moonshine-voice-characters"
BIBLE_PATH = VOICE_CHARS_ROOT / "data" / "kcd2" / "quest-design" / "bible.md"
DEFAULT_SA_KEY = VOICE_CHARS_ROOT / ".secrets" / "vertex-restyle.json"
DEFAULT_PROJECT = "charming-opus-506200-t3"
DEFAULT_LOCATION = "global"
DEFAULT_MODEL = "gemini-3.1-pro-preview"
CLOUD_SCOPE = "https://www.googleapis.com/auth/cloud-platform"
DEFAULT_CACHE_DB = REPO_ROOT / "build" / "quest_audit_cache" / "verdicts.sqlite"

PROMPT_VERSION = "quest-audit-v1.4"

AUDIT_SCHEMA: dict[str, Any] = {
    "type": "OBJECT",
    "properties": {
        "executive_summary": {"type": "STRING"},
        "player_experience": {"type": "STRING"},
        "source_cross_check": {
            "type": "OBJECT",
            "properties": {
                "source_sympathy_verdict": {
                    "type": "STRING",
                    "enum": ["SYMPATHETIC", "PARTIAL_DRIFT", "UNSYMPATHETIC"],
                },
                "source_sympathy_note": {"type": "STRING"},
                "historical_grounding_verdict": {
                    "type": "STRING",
                    "enum": ["GROUNDED", "MINOR_SLIP", "CONTRADICTS_SOURCE"],
                },
                "historical_grounding_note": {"type": "STRING"},
            },
            "required": [
                "source_sympathy_verdict",
                "source_sympathy_note",
                "historical_grounding_verdict",
                "historical_grounding_note",
            ],
        },
        "bio_consistency": {
            "type": "OBJECT",
            "properties": {
                "verdict": {
                    "type": "STRING",
                    "enum": ["CONSISTENT", "MINOR_MISMATCH", "CONTRADICTORY"],
                },
                "summary": {"type": "STRING"},
                "cast_verdicts": {
                    "type": "ARRAY",
                    "items": {
                        "type": "OBJECT",
                        "properties": {
                            "role": {"type": "STRING"},
                            "soul_name": {"type": "STRING"},
                            "status": {
                                "type": "STRING",
                                "enum": ["PASS", "UPDATE_BIO", "RECAST_NPC"],
                            },
                            "note": {"type": "STRING"},
                        },
                        "required": ["role", "soul_name", "status", "note"],
                    },
                },
            },
            "required": ["verdict", "summary", "cast_verdicts"],
        },
        "scores": {
            "type": "OBJECT",
            "properties": {
                ax: {
                    "type": "OBJECT",
                    "properties": {
                        "score": {"type": "INTEGER"},
                        "rationale": {"type": "STRING"},
                    },
                    "required": ["score", "rationale"],
                }
                for ax in (
                    "narrative_sense",
                    "epistemic_hygiene",
                    "voice_fluency",
                    "period_bible_fit",
                    "fun_and_engagement",
                )
            },
            "required": [
                "narrative_sense",
                "epistemic_hygiene",
                "voice_fluency",
                "period_bible_fit",
                "fun_and_engagement",
            ],
        },
        "path_verdicts": {
            "type": "ARRAY",
            "items": {
                "type": "OBJECT",
                "properties": {
                    "path_id": {"type": "STRING"},
                    "status": {"type": "STRING", "enum": ["PASS", "MINOR_ISSUES", "BROKEN"]},
                    "note": {"type": "STRING"},
                },
                "required": ["path_id", "status", "note"],
            },
        },
        "issues": {
            "type": "ARRAY",
            "items": {
                "type": "OBJECT",
                "properties": {
                    "line_ref": {"type": "STRING"},
                    "field": {"type": "STRING"},
                    "severity": {"type": "STRING", "enum": ["blocker", "major", "minor", "polish"]},
                    "category": {
                        "type": "STRING",
                        "enum": [
                            "narrative_sense",
                            "epistemic",
                            "voice_fluency",
                            "bible_period",
                            "reward_world",
                            "engagement",
                            "source_fidelity",
                            "npc_bio",
                        ],
                    },
                    "disposition": {"type": "STRING", "enum": ["AUTO_FIXABLE", "HUMAN_DECISION"]},
                    "fix_mechanism": {
                        "type": "STRING",
                        "enum": ["QUEST_TEXT", "UPDATE_BIO", "RECAST_NPC", "DESIGN_CHOICE"],
                    },
                    "problem": {"type": "STRING"},
                    "proposed_rewrite": {"type": "STRING"},
                    "human_options": {"type": "ARRAY", "items": {"type": "STRING"}},
                },
                "required": [
                    "line_ref",
                    "field",
                    "severity",
                    "category",
                    "disposition",
                    "fix_mechanism",
                    "problem",
                    "proposed_rewrite",
                    "human_options",
                ],
            },
        },
    },
    "required": [
        "executive_summary",
        "player_experience",
        "source_cross_check",
        "bio_consistency",
        "scores",
        "path_verdicts",
        "issues",
    ],
}

AUDIT_PROMPT_TEMPLATE = """You are the Lead Narrative & Quest Quality Auditor for a Kingdom Come: Deliverance II (1403 Bohemia) mod.
You are auditing ONE compiled quest scene by inspecting the exact player walkthrough paths extracted from its emitted Skald `<FaderDialog>` XMLs and journal logs, alongside its world/NPC metadata.

### 1. NARRATIVE BIBLE & 1403 BOHEMIA STANDARDS
{bible}

Additional Proven KCD2 Quest Standards (`SKILL.md` §10.B & Gold-Standard Calibration):
- **Gold-Standard Benchmark (5/5):** Quests like *Forget Me Not* (widow wanting marigolds from the meadow where she courted her late husband, with an optional carved wooden songbird keepsake), *In the Stocks* (church clerk vs. sacristan over a pawned chalice, locked chest, sympathetic house-girl, found watch-shift paper), *Words Must Not Fail* (3-part interactive letter dictation with moral agency), and *A Bump in the Night* (baker terrified of "demons" under his cellar that turn out to be a maid sneaking out to dance and silver smugglers in an old mine tunnel). They open with a vivid walk-up `greet_offer` hook, a contextual Henry `opener`, real human stakes beyond "fetch the object", disagreement on facts or law-vs-conscience tension, strict epistemic gating, and wry first-person past-tense journals.
- **Strict Epistemic Hygiene:** Judge every path ONLY by what the player has actually heard or seen ON THAT SPECIFIC PATH (plus any quoted Predecessor Scene). Nothing in the Writer/World Metadata counts as known to Henry or the player unless spoken in dialogue or read in a letter/clue! Pay special attention to:
  1. `canonical_minimal_expo` (where the player skips optional `more` questions) — does `accept`, `open`, or `log_started` assume facts only spoken inside `more_reply`?
  2. `giver_lied` (where Henry lies to the giver WITHOUT ever visiting the target) — does Henry's lie or `log_completed_lied` magically cite the target's secret alibi or excuse?
  3. Cross-branch journal/hand-in bleed — does `thanks` or `log_completed_*` claim Henry did/learned something that did NOT happen on a specific holder branch (`threaten` vs `persuade` vs `pay` vs `broker` vs `stolen`)?
- **Conversational Stitching:** Consecutive turns (`greet_offer -> opener -> offer -> accept -> agreed`, and `greet_owed -> turnin -> thanks`) must flow like two real people talking—never a character asking "What do you want?" and then launching into their life story before Henry speaks, and never repeating the exact same directions or shock twice in a row.
- **Mechanic vs. Story Plausibility & Custom Engine Overrides:**
  - If a plain quest has `kind=travel` (silently observing from afar without speaking) yet the giver asks Henry to get a verbal ruling or answer, or if a `pay` branch has Henry paying his own silver just to collect a smaller sum of silver, flag it as a `blocker` `HUMAN_DECISION`!
  - **DO NOT misflag bespoke engine overrides as mechanical mismatches:**
    - When `stakeout_chair` is present on an `ask` quest (e.g. *Digging in the Dark*), the map marker points to the cellar chair (NOT the target NPC) and spawns an intruder double at midnight; `bribe` payouts in `ExitScript` are paid via `Moonshine.PayMoney` independently of `pay_groschen`.
    - When `counsel` + `debate` are present on a `beat` quest (e.g. *Blind Pride*), the 3-stage disputation IS the intended non-violent resolution of `beat` (no fistfight required).
    - When `helper_key_price` / `helper_door_price` are set on an `unyielding` quest, those helper prices are independent of `pay_groschen`.
    - Offscreen hospitality phrases like *"you're welcome to bread from my table whenever you pass"* are explicitly endorsed by `bible.md` §9.2 as offscreen social warmth (NOT a broken recurring shop mechanic) unless the speaker says *"Here, take this <item> right now"* with `reward_class` empty!
- **Severity Discipline:** Reserve `severity="blocker"` strictly for quests where the core playthrough or premise is unplayable, nonsensical, or violates a zero-tolerance Bible ban. Use `"major"` for clear branch/epistemic contradictions or missing promised inventory rewards, `"minor"` for awkward stitching or minor period slips, and `"polish"` for stylistic improvements.
- **Routine & World Limits:** NPCs keep their daily schedules permanently. Flag promises that visibly clash with an NPC's listed routine (e.g., claiming someone left town on pilgrimage when they walk the village daily, or swearing off the tavern when scheduled at the tavern).

### 2. SCORING RUBRIC (1 to 5 on five axes)
- `narrative_sense`: Plot causality, motive & economic plausibility, `kind`-vs-story fit, reward coherence, and ending/journal alignment across ALL paths.
- `epistemic_hygiene`: Zero unearned player or NPC knowledge on any path (`minimal_expo`, `lied`, alternate ways), and smooth turn-to-turn conversational stitching without repetition or skipped beats.
- `voice_fluency`: Authentic KCD2 Henry voice (practical, wry, commoner with manners; concise 1st-person past-tense journals; dry gallows humour on death logs) and class-accurate NPC voice (`commoner`, `craftsman/burgher`, `clergy`, `noble`) with zero stiff/modern LLM phrasing.
- `period_bible_fit`: Authentic 1403 Bohemia world texture, mundane truth behind superstition, moral latitude without lecturing, landmark directions, `bailiff`/`groschen`, and compliance with technical offscreen limits.
- `fun_and_engagement`: Real human stakes (what does the giver lose if Henry walks away?), compelling hook, twist/reversal or genuine two-sided dispute ("hear both sides" / "law vs. conscience"), and satisfying player agency.

Score Anchor: `5` = indistinguishable from shipped KCD2 side/micro quest, ships as-is; `4` = strong quest needing minor line polish; `3` = playable but noticeable awkwardness, flat stakes, or minor continuity slip; `2` = confusing plot/epistemic jump or under-written mechanical mismatch; `1` = fundamentally broken or contradictory.

### 2B. SOURCE-STORY SYMPATHY & PRIMARY HISTORICAL GROUNDING (`source_cross_check`)
Cross-check this quest scene against both its **Authored Source Story** (`stories.md` / `generated-stories.md`) and its **Linked Primary Historical Sources**:
1. **`source_sympathy_verdict` (`SYMPATHETIC` | `PARTIAL_DRIFT` | `UNSYMPATHETIC`)**:
   - Evaluate **sympathetic adaptation**, NOT strict 1:1 literal reproduction!
   - **Intentional scope compression, pacing cuts, multi-scene splitting, or engine adaptations are `SYMPATHETIC`**: For example, skipping an intermediate stage from `stories.md` (such as sacristy mice eating the communion wafer in the *Holy Jest* / *A Beggar's Heart* questline because the 4-part chain was already long, or substituting a carved wooden songbird for a wooden heart in *Forget Me Not*, or handling unplaceable props/schedules offscreen per `Feasibility`) is **good editorial judgment** and MUST be rated `SYMPATHETIC` when the emotional heart, character dynamics, moral tension, and spirit of the story remain intact!
   - Rate `PARTIAL_DRIFT` when THIS specific scene intends to carry a key punchline, dilemma, or twist from the source story (e.g. passing on Brother Thomas's Aquinas ruling in *Holy Jest*'s hand-in, or letting both sides of a `generated-stories.md` quarrel make their real case) yet drops or muddles part of it in execution.
   - Reserve `UNSYMPATHETIC` only when the quest betrays, flattens, or contradicts the spirit, stakes, or human core of the source story.
2. **`historical_grounding_verdict` (`GROUNDED` | `MINOR_SLIP` | `CONTRADICTS_SOURCE`)**:
   - Check how the quest handles the real historical record, canon-law rule, scholastic/patristic citation (e.g. Aquinas *ST* II-II q. 168 on *eutrapelia*/boorishness, Augustine *De bono coniugali*, Peter Lombard *Sententiae*, Gratian's Gelasian decree vs. Charles IV's *Pasionál* on St. Anne's *trinubium*), Bohemian legal/civic custom (*Ius regale montanorum*, oath wording, escheat, guild wages, Sedlec burial dues, archidiaconal visitations), or period event (*Nicopolis 1396*, *Bal des Ardents 1393*, *1400 Roman Jubilee*) listed in the Primary Historical Sources section.
   - Rate `GROUNDED` if the dialogue is faithful to 1403 Bohemia and the cited primary source's substance, `MINOR_SLIP` for slight historical/terminological imprecision, and `CONTRADICTS_SOURCE` if a character misstates the theology, law, or historical event in a way the quest treats as authoritative truth.

### 2C. NPC BIO vs. QUEST DIALOGUE, ROLE & ACTION CONSISTENCY (`bio_consistency` & `npc_bio` issues)
Players can open freeform `Chat` (powered by `card`, `self_account`, `about_again`, `opinions`, `knowledge`, and `help_replies`) with every cast NPC before, during, and after this quest, while watching their actual KCD2 body (`appearance_summary`, `vanilla_occupation`, `routine_trade`, and daily `routines`). Check every cast member for consistency across four axes:
1. **Bio Facts vs. Quest Dialogue:** Do `card`, `self_account`, `long_bio`, `opinions`, or `knowledge` contradict the quest dialogue on trade, family/marital status, sums of groschen, saint's days/timeline, where an item is hidden, or how characters know each other?
2. **Pre-Quest Freeform Epistemic / Spoiler Leaks:** `npc_opinion` rows are NEVER gated by quest completion, and `npc_knowledge` rows are only gated when `after_quest` is set! Flag any ungated `opinion`, ungated `knowledge` (`after_quest=""`), `card`, or `self_account` that prematurely reveals a secret twist or culprit the speaker does NOT yet know (or hides) when the quest begins (e.g., a householder whose quest premise is terror of unknown cellar noises having an ungated `opinion` naming the midnight intruder!).
3. **Persona & Demeanour vs. Quest Role:** Does the giver's `card` front-load their active trouble accurately? Does an `unyielding` antagonist's or terrified witness's `card`/`opinions`/`self_account` match how they behave in the quest?
4. **Physical Body, Clothing & Daily Actions vs. Bio & Quest Role:** Does the NPC's KCD2 body (`appearance_summary`, `dress_tier`, weapons, headwear, `vanilla_occupation`, `routine_trade`, `settlement`, `routines`) clash with their bio or quest actions (e.g., a pious parish clerk wearing a miner's hat and sword, a stonemason whose KCD2 body runs mining routines, a poor beggar dressed as a wealthy burgher, or an NPC claiming to spend all day somewhere their schedule never visits)?

### 3. ISSUE SEPARATION RULES (`AUTO_FIXABLE` vs. `HUMAN_DECISION` & `fix_mechanism`)
Report the most important issues (up to 12 total across quest dialogue and NPC bios, highest severity first):
- **`AUTO_FIXABLE`**:
  1. **`fix_mechanism="QUEST_TEXT"`**: Solvable by rewriting or filling one specific quest field (`npc_quest_text.<col>` or `npc_quest_lines.<field>`). Provide the exact `field` and a complete character-voiced `proposed_rewrite` (`human_options` = `[]`).
  2. **`fix_mechanism="UPDATE_BIO"`** (`category="npc_bio"`): Bio/persona inconsistency or ungated spoiler solvable by updating the NPC's bio/persona tables! Set `disposition="AUTO_FIXABLE"`, set `field` to the exact target (`npc_person[<soul>].card`, `npc_person[<soul>].self_account`, `npc_person[<soul>].long_bio`, `npc_opinion[<soul>-><about>].text`, `npc_knowledge[<soul>:<topic>].text` or `npc_knowledge[<soul>:<topic>].after_quest`, `npc_seed_answer[<soul>:help_0].text`), and provide a complete drop-in `proposed_rewrite` (`human_options` = `[]`).
  3. **`fix_mechanism="RECAST_NPC"`** (`category="npc_bio"`): Physical KCD2 body, clothing/weapons, `vanilla_occupation`, `routine_trade`, or daily schedule clashes with the NPC's quest role/actions! Set `disposition="AUTO_FIXABLE"`, set `field` to `npc_cast[<role>:<soul>]`, and state the concrete recast specification (referencing candidate uncast souls listed in the packet when available) in `proposed_rewrite` (`human_options` = `[]`).
- **`HUMAN_DECISION`** (`fix_mechanism="DESIGN_CHOICE"`): Fixing the issue requires a human quest-design call—changing quest `kind`, adding/removing Skald branches, assigning a missing `reward_class` item GUID, or reworking a broken quest premise. Set `proposed_rewrite` = `""` and provide 2–3 concrete options in `human_options`.

---

### 4. QUEST UNDER AUDIT

{packet}
"""


_BIBLE_CACHE: str | None = None


def load_bible_excerpt() -> str:
    global _BIBLE_CACHE
    if _BIBLE_CACHE is not None:
        return _BIBLE_CACHE
    if not BIBLE_PATH.is_file():
        _BIBLE_CACHE = ""
        return _BIBLE_CACHE
    raw = BIBLE_PATH.read_text(encoding="utf-8")
    cut = raw.find("\n## Appendix A")
    _BIBLE_CACHE = (raw[:cut] if cut > 0 else raw).strip()
    return _BIBLE_CACHE


def format_quest_packet_for_llm(
    ctx: QuestAuditContext,
    mech_issues: list[AuditIssue],
    bio_issues: list[AuditIssue] | None = None,
) -> str:
    out: list[str] = []
    out.append(f"# Quest `{ctx.quest_id}` — *{ctx.name}* (`kind={ctx.kind}`, `enabled_in_mod={ctx.is_enabled}`)")
    out.append(f"- **Story**: *{ctx.story_title}* (`{ctx.story_id}`)")
    if ctx.story_note:
        out.append(f"- **Story Arc Premise (Writer Brief — Player Never Sees)**: {ctx.story_note}")
    if ctx.story_brief:
        out.append(f"- **Scene Role Brief (Writer Brief — Player Never Sees)**: {ctx.story_brief}")
    if ctx.source_dossier:
        sd = ctx.source_dossier
        out.append(f"\n## Authored Source Story & Primary Historical Grounding (`{sd.source_file or 'story'}` — `{sd.story_title}`)")
        if sd.source_story_text:
            out.append(f"- **Original Source Story (`{sd.source_file}`)**:\n  {sd.source_story_text}")
        if sd.companion_story_text:
            out.append(f"- **Paired Story Arc Context**:\n  {sd.companion_story_text}")
        if sd.drawn_from:
            out.append(f"- **Author's `Drawn from` Note**: {sd.drawn_from}")
        if sd.intentional_adaptations:
            out.append("- **Documented Intentional Scope / Pacing Adaptations (Treat as Sympathetic Design, NOT Bugs)**:")
            for ad in sd.intentional_adaptations:
                out.append(f"  - {ad}")
        if sd.citations:
            out.append("- **Linked Primary Historical Sources & Period Citations**:")
            for cit in sd.citations:
                tr_snip = f" | Verbatim translation: \"{cit.english_translation[:300]}\"" if cit.english_translation else ""
                out.append(
                    f"  - [{cit.relation}] **{cit.short_title}** ({cit.date_and_place}): {cit.summary}{tr_snip} — *{cit.bibliographic_citation}*"
                )
        out.append("")
    mech_extras: list[str] = []
    for ek in (
        "stakeout_chair", "inspect_pos", "unyielding", "helper_soul", "helper_door_price",
        "helper_key_price", "counsel_soul", "dictate_begin", "seen_with", "keepsake_name",
        "routine_day", "routine_day_target", "routine_day_helper", "dress_giver", "dress_target",
        "strip_weapons_giver", "strip_weapons_target", "reward_count", "cost_kept",
        "alt_soul", "alt_groschen", "bribe_groschen", "purse_groschen", "auto_next", "chest_paper_name",
    ):
        if ctx.db_lines.get(ek):
            mech_extras.append(f"{ek}={ctx.db_lines[ek]!r}")
    duel_note = (
        f" *(NOTE on `kind=duel`: `DuelSpared` transfers `purse_groschen={ctx.db_lines.get('purse_groschen', ctx.pay_groschen)}` groschen FROM the opponent TO Henry on `spare`, with `pay_groschen={ctx.pay_groschen}` as the minimum floor — Henry NEVER pays the opponent!)*"
        if ctx.kind == "duel"
        else ""
    )
    out.append(
        f"- **Mechanics**: kind=`{ctx.kind}`, dispute=`{ctx.dispute}`, item=`{ctx.item_name or '(none)'}` (`{ctx.item_class or 'none'}`), "
        f"pay_groschen={ctx.pay_groschen}, reward_groschen={ctx.reward_groschen}, "
        f"reward_kind=`{ctx.reward_kind or 'none'}`, reward_class=`{ctx.reward_class or '(empty)'}`, "
        f"slate_reward_text={ctx.reward_text!r}"
        + (f", custom_mechanics=[{', '.join(mech_extras)}]" if mech_extras else "")
        + duel_note
    )
    if ctx.db_lines.get("chest_paper"):
        out.append(
            f"- **Found Chest Clue Document (`{ctx.db_lines.get('chest_paper_name', 'paper')}`)**: "
            f"\"{ctx.db_lines['chest_paper']}\" *(Read by Henry when opening the chest on `stolen` paths)*"
        )
    if ctx.after_quest_id:
        out.append(f"- **Chain Link**: Follows `{ctx.after_quest_id}` on `after_how={ctx.after_how or 'any'}`")
    if ctx.requires_quest_id:
        out.append(f"- **Nested Requirement**: Requires `{ctx.requires_quest_id}`")

    out.append("\n## Cast Bios, Freeform Personas, Physical Appearance & Daily Routines")
    cast_names = {prof["full_name"] for prof in ctx.cast_profiles.values()} | {
        prof["full_name"].split()[0] for prof in ctx.cast_profiles.values() if prof.get("full_name")
    } | {ab["name"] for ab in ctx.circle_absentees}
    for role, prof in ctx.cast_profiles.items():
        r_wins = prof.get("routines", [])
        seen_r = set()
        uniq_r = []
        for w in r_wins:
            key = (w['start_min'], w['end_min'], w['activity_family'], w.get('place_name') or '')
            if key not in seen_r:
                seen_r.add(key)
                uniq_r.append(w)
        r_str = ", ".join(
            f"{w['start_min']//60:02d}:{w['start_min']%60:02d}-{w['end_min']//60:02d}:{w['end_min']%60:02d} {w['activity_family']}"
            + (f"@{w['place_name']}" if w.get("place_name") else "")
            for w in uniq_r[:12]
        ) or "(no default routine rows)"
        bd = ctx.cast_bios.get(role)
        if bd is None:
            out.append(
                f"- **{role.upper()}**: `{prof['full_name']}` (`{prof['soul_name']}`), {prof['gender']} {prof['occupation']} "
                f"[class=`{prof['social_class']}`, settlement=`{prof['settlement']}`, public_by_day=`{prof['public_by_day']}`]\n"
                f"  - Bio summary: {prof.get('card') or prof.get('self_account', '')[:240]}\n"
                f"  - Daily schedule: {r_str}"
            )
            continue

        rtrade_str = f", routine_trade=`{bd.routine_trade}` ({bd.routine_trade_why})" if bd.routine_trade else ""
        withheld_str = f" **[RUNTIME CARD WITHHELD: `{bd.person_issues}`]**" if bd.card_withheld_at_runtime else ""
        out.append(
            f"### {role.upper()}: `{bd.full_name}` (`{bd.soul_name}`){withheld_str}\n"
            f"- **Engine Body**: gender=`{bd.gender}`, vanilla_occ=`{bd.vanilla_occupation}`, class=`{bd.social_class}`, "
            f"settlement=`{bd.settlement}`, public_by_day=`{bd.public_by_day}`, combat_level=`{bd.combat_level or 'none'}`{rtrade_str}\n"
            f"- **In-Game Appearance (`npc_clothing`)**: `{bd.appearance_summary or bd.dress_tier or 'default'}`\n"
            f"- **Daily Schedule (`npc_routine`)**: {r_str}"
        )
        if bd.relationships:
            out.append(f"- **World Kin/Links (`npc_relationship`)**: {'; '.join(bd.relationships[:6])}")
        if bd.recast_candidates:
            out.append(f"- **Available Uncast Same-Settlement Candidates (if recasting)**: {', '.join(bd.recast_candidates)}")
        out.append(f"- **`npc_person.card` (2nd-person freeform prompt)**: {bd.card or '(empty)'}")
        out.append(f"- **`npc_person.self_account` (1st-person spoken)**: {bd.self_account or '(empty)'}")
        if bd.about_again:
            out.append(f"- **`about_again` (2nd-ask spoken)**: {bd.about_again}")
        if bd.long_bio:
            lb_words = bd.long_bio.split()
            lb_digest = bd.long_bio if len(lb_words) <= 260 else (" ".join(lb_words[:180]) + " ... " + " ".join(lb_words[-70:]))
            out.append(f"- **`npc_person.long_bio` (3rd-person writer sheet)**: {lb_digest}")
        if bd.help_replies:
            hr_fmt = " | ".join(f"\"{t}\"" + (f" [ref={rq}]" if rq else "") for t, rq in bd.help_replies[:3])
            out.append(f"- **`help_replies` (spoken)**: {hr_fmt}")
        if bd.opinions:
            # Prioritize opinions about fellow cast members & absentees, plus first few others
            rel_ops = [op for op in bd.opinions if any(cn and cn.lower() in op["about"].lower() for cn in cast_names)]
            other_ops = [op for op in bd.opinions if op not in rel_ops]
            shown_ops = (rel_ops + other_ops)[:6]
            out.append("- **`npc_opinion` (UNGATED spoken freeform opinions — active even BEFORE quest!)**:")
            for op in shown_ops:
                out.append(f"  - about `{op['about']}`: \"{op['text']}\"")
        if bd.knowledge:
            out.append("- **`npc_knowledge` (spoken topics, with `after_quest` gates shown)**:")
            for kn in bd.knowledge[:8]:
                gate = f"after_quest={kn['after_quest']!r} ({kn['after_how'] or 'any'})" if kn["after_quest"] else "UNGATED (available before quest!)"
                clue_tag = f", clue_quest={kn['clue_quest']!r}" if kn["clue_quest"] else ""
                out.append(f"  - `{kn['topic_key']}` (\"{kn['label']}\", trust=`{kn['trust']}`, {gate}{clue_tag}): \"{kn['text']}\"")
    if ctx.circle_absentees:
        out.append("- **Unmeetable Offscreen Absentees (spoken about only, never met in world)**:")
        for ab in ctx.circle_absentees:
            out.append(f"  - `{ab['name']}` ({ab['station']}): {ab['to_the_circle']} [why unmeetable: {ab['why_unmeetable']}]")

    out.append("\n## Quest Description & Giver-Dead Journal")
    out.append(f"- `[DESC]` **Quest Description** (`npc_quest_text.description`): {ctx.db_text.get('description', '')}")
    out.append(f"- `[DEAD.01]` **Giver-Dead Log** (`npc_quest_text.log_giver_dead`): {ctx.db_text.get('log_giver_dead', '')}")

    if ctx.predecessor_summary:
        out.append("\n## Before This Scene (Already Experienced by the Player — Not Under Audit)")
        out.extend(ctx.predecessor_summary)

    out.append(f"\n## Extracted Walkthrough Paths ({len(ctx.paths)} Basis Paths, {ctx.covered_scripted_sequences}/{ctx.total_scripted_sequences} Scripted Sequences Covered)")
    for p in ctx.paths:
        pre_s = f" [Preconditions: {', '.join(p.preconditions)}]" if p.preconditions else ""
        out.append(f"\n### Path `{p.path_id}` — {p.title} (`ending={p.ending_how}`){pre_s}")
        for pl in p.lines:
            prov_tag = f" `{pl.provenance}`" if pl.provenance else ""
            prompt_note = f" *(UI prompt: \"{pl.ui_prompt}\")*" if pl.ui_prompt and pl.ui_prompt != pl.text else ""
            out.append(f"- {pl.line_id} **{pl.speaker}** [{pl.beat_kind}]{prompt_note}: {pl.text}{prov_tag}")

    combined_det = list(mech_issues) + list(bio_issues or [])
    if combined_det:
        out.append("\n## Pre-Detected Deterministic Quest & Bio Findings (Include bespoke rewrites for AUTO_FIXABLE items where helpful; do not duplicate HUMAN_DECISION items unless adding narrative context)")
        for mi in combined_det:
            mech_tag = f"/{mi.fix_mechanism}" if mi.fix_mechanism else ""
            out.append(f"- `{mi.issue_id}` [{mi.severity}/{mi.disposition}{mech_tag}] `{mi.field}`: {mi.problem} (current: {mi.current_text[:120]!r})")

    return "\n".join(out)


def compute_audit_sha(packet_text: str, bible_text: str, model: str) -> str:
    h = hashlib.sha256()
    h.update(PROMPT_VERSION.encode("utf-8"))
    h.update(model.encode("utf-8"))
    h.update(bible_text.encode("utf-8"))
    h.update(packet_text.encode("utf-8"))
    return h.hexdigest()[:24]


class VerdictCache:
    def __init__(self, cache_db: Path = DEFAULT_CACHE_DB):
        self.cache_db = cache_db
        self.cache_db.parent.mkdir(parents=True, exist_ok=True)
        self._lock = threading.Lock()
        with sqlite3.connect(self.cache_db) as conn:
            conn.execute(
                """
                CREATE TABLE IF NOT EXISTS quest_audit_cache (
                    quest_id TEXT PRIMARY KEY,
                    audit_sha TEXT NOT NULL,
                    model TEXT NOT NULL,
                    evaluated_at TEXT NOT NULL,
                    verdict_json TEXT NOT NULL,
                    usage_json TEXT NOT NULL
                )
                """
            )
            conn.commit()

    def get(self, quest_id: str, want_sha: str) -> tuple[dict[str, Any], dict[str, Any]] | None:
        with self._lock, sqlite3.connect(self.cache_db) as conn:
            row = conn.execute(
                "SELECT audit_sha, verdict_json, usage_json FROM quest_audit_cache WHERE quest_id = ?",
                (quest_id,),
            ).fetchone()
        if not row or row[0] != want_sha:
            return None
        return json.loads(row[1]), json.loads(row[2])

    def put(self, quest_id: str, audit_sha: str, model: str, verdict: dict[str, Any], usage: dict[str, Any]) -> None:
        stamp = datetime.now(timezone.utc).isoformat(timespec="seconds")
        with self._lock, sqlite3.connect(self.cache_db) as conn:
            conn.execute(
                "INSERT OR REPLACE INTO quest_audit_cache VALUES (?, ?, ?, ?, ?, ?)",
                (
                    quest_id,
                    audit_sha,
                    model,
                    stamp,
                    json.dumps(verdict, ensure_ascii=False),
                    json.dumps(usage, ensure_ascii=False),
                ),
            )
            conn.commit()


def create_vertex_client(project: str = DEFAULT_PROJECT, location: str = DEFAULT_LOCATION):
    from google import genai
    from google.genai import types
    from google.oauth2 import service_account

    key_path = Path(os.environ.get("GOOGLE_APPLICATION_CREDENTIALS") or DEFAULT_SA_KEY)
    if not key_path.is_file():
        raise RuntimeError(f"No Vertex service-account key found at {key_path}")

    creds = service_account.Credentials.from_service_account_file(str(key_path), scopes=[CLOUD_SCOPE])
    return genai.Client(
        vertexai=True,
        project=project,
        location=location,
        credentials=creds,
        http_options=types.HttpOptions(timeout=600_000),
    )


def estimate_cost_usd(usage: dict[str, int]) -> float:
    return (usage.get("in", 0) * 2.0 + (usage.get("think", 0) + usage.get("out", 0)) * 12.0) / 1e6


def evaluate_quest_with_llm(
    client: Any,
    ctx: QuestAuditContext,
    mech_issues: list[AuditIssue],
    cache: VerdictCache,
    bio_issues: list[AuditIssue] | None = None,
    model: str = DEFAULT_MODEL,
    thinking: str = "high",
    force: bool = False,
    tries: int = 6,
) -> tuple[dict[str, Any], dict[str, int], bool]:
    """Return `(verdict_dict, usage_dict, from_cache)`."""
    bible = load_bible_excerpt()
    packet = format_quest_packet_for_llm(ctx, mech_issues, bio_issues)
    sha = compute_audit_sha(packet, bible, model)

    if not force:
        cached = cache.get(ctx.quest_id, sha)
        if cached is not None:
            return cached[0], cached[1], True

    from google.genai import types

    prompt = AUDIT_PROMPT_TEMPLATE.replace("{bible}", bible).replace("{packet}", packet)
    config = types.GenerateContentConfig(
        response_mime_type="application/json",
        response_schema=AUDIT_SCHEMA,
        thinking_config=types.ThinkingConfig(thinking_level=thinking) if thinking else None,
    )

    last_err: Exception | None = None
    for attempt in range(tries):
        try:
            resp = client.models.generate_content(model=model, contents=prompt, config=config)
            raw_txt = (resp.text or "").strip()
            if raw_txt.startswith("```"):
                raw_txt = raw_txt.split("\n", 1)[-1].rsplit("```", 1)[0]
            verdict = json.loads(raw_txt)
            um = resp.usage_metadata
            usage = {
                "in": int(getattr(um, "prompt_token_count", 0) or 0),
                "think": int(getattr(um, "thoughts_token_count", 0) or 0),
                "out": int(getattr(um, "candidates_token_count", 0) or 0),
                "cached": int(getattr(um, "cached_content_token_count", 0) or 0),
            }
            cache.put(ctx.quest_id, sha, model, verdict, usage)
            return verdict, usage, False
        except Exception as exc:  # noqa: BLE001
            last_err = exc
            msg = str(exc)
            is_quota = "RESOURCE_EXHAUSTED" in msg or "429" in msg
            wait_s = (8 if is_quota else 12) * (attempt + 1)
            if attempt < tries - 1:
                time.sleep(wait_s)
    raise RuntimeError(f"LLM evaluation failed for {ctx.quest_id} ({ctx.name}): {last_err}")
