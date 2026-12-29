#!/usr/bin/env python3
"""Merge mechanical & LLM findings, compute calibrated 0-100 quality scores, and assign ROI triage queues."""

from __future__ import annotations

import dataclasses
from typing import Any

from .graph_walker import QuestAuditContext
from .mechanical_checks import AuditIssue

SEVERITY_RANK = {"blocker": 0, "major": 1, "minor": 2, "polish": 3}
SEVERITY_DEDUCTION = {"blocker": 15.0, "major": 6.0, "minor": 2.5, "polish": 0.75}


@dataclasses.dataclass
class QuestScorecard:
    quest_id: str
    overall_score: float             # 0.0 .. 100.0 (after severity caps)
    raw_score: float                 # 0.0 .. 100.0 (before severity caps)
    mechanical_subscore: float       # 0.0 .. 25.0
    sense_epistemic_subscore: float  # 0.0 .. 30.0
    voice_period_subscore: float     # 0.0 .. 25.0
    engagement_subscore: float       # 0.0 .. 20.0
    cap_applied: str                 # "" | reason string
    status_badge: str                # "SHIP_READY" | "AUTO_MEND_READY" | "NEEDS_HUMAN_DECISION" | "BLOCKED"
    priority_queue: str              # "P0_ENABLED_CANARY" | "P1_QUICK_PROMOTE" | "P2_HIGH_POTENTIAL_HUMAN_CALL" | "P3_DEEP_REWORK" | "P4_SHIP_READY"
    axis_scores: dict[str, int]      # 5 LLM axes (1..5), or 0 if mechanical-only mode
    axis_rationales: dict[str, str]
    executive_summary: str
    player_experience: str
    path_verdicts: list[dict[str, str]]
    auto_fixable_issues: list[AuditIssue]
    human_decision_issues: list[AuditIssue]
    source_sympathy_verdict: str = "SYMPATHETIC"
    source_sympathy_note: str = ""
    historical_grounding_verdict: str = "GROUNDED"
    historical_grounding_note: str = ""
    bio_consistency_verdict: str = "CONSISTENT"
    bio_consistency_summary: str = ""
    cast_bio_verdicts: list[dict[str, str]] = dataclasses.field(default_factory=list)


def _infer_fix_mechanism(iss: AuditIssue) -> str:
    if iss.fix_mechanism:
        return iss.fix_mechanism
    if iss.disposition == "HUMAN_DECISION":
        return "DESIGN_CHOICE"
    if iss.field.startswith("npc_cast["):
        return "RECAST_NPC"
    if iss.field.startswith(("npc_person[", "npc_opinion[", "npc_knowledge[", "npc_seed_answer[", "npc_life_sheet[", "npc_trade[")):
        return "UPDATE_BIO"
    return "QUEST_TEXT"


def merge_issues(
    mech_issues: list[AuditIssue],
    llm_verdict: dict[str, Any] | None,
    qid: str,
    bio_issues: list[AuditIssue] | None = None,
) -> list[AuditIssue]:
    """Combine deterministic quest, deterministic bio, and LLM issues, enriching deterministic AUTO_FIXABLE items with LLM rewrites."""
    merged: list[AuditIssue] = []
    for x in list(mech_issues) + list(bio_issues or []):
        cp = dataclasses.replace(x)
        cp.fix_mechanism = _infer_fix_mechanism(cp)
        merged.append(cp)

    if not llm_verdict:
        merged.sort(key=lambda i: (SEVERITY_RANK.get(i.severity, 9), i.issue_id))
        return merged

    def bare_field(f: str) -> str:
        if f.startswith(("npc_person[", "npc_opinion[", "npc_knowledge[", "npc_seed_answer[", "npc_cast[")):
            return f.strip()
        return f.rsplit(".", 1)[-1].strip() if f else ""

    by_field_auto: dict[str, AuditIssue] = {
        bare_field(i.field): i for i in merged if i.disposition == "AUTO_FIXABLE" and bare_field(i.field)
    }
    by_field_human: dict[str, AuditIssue] = {
        bare_field(i.field): i for i in merged if i.disposition == "HUMAN_DECISION" and bare_field(i.field)
    }

    llm_seq = 0
    for raw in llm_verdict.get("issues") or []:
        llm_seq += 1
        fld = (raw.get("field") or "").strip()
        bfld = bare_field(fld)
        disp = raw.get("disposition", "AUTO_FIXABLE")
        sev = raw.get("severity", "minor")
        cat = raw.get("category", "narrative_sense")
        prob = (raw.get("problem") or "").strip()
        rw = (raw.get("proposed_rewrite") or "").strip()
        opts = [str(o).strip() for o in (raw.get("human_options") or []) if str(o).strip()]
        lref = (raw.get("line_ref") or "").strip()
        fmech = (raw.get("fix_mechanism") or "").strip()

        # Bio consistency issues are generally AUTO_FIXABLE via UPDATE_BIO or RECAST_NPC unless a true quest-kind redesign is required
        if cat == "npc_bio" and disp == "HUMAN_DECISION" and fmech in ("UPDATE_BIO", "RECAST_NPC") and rw:
            disp = "AUTO_FIXABLE"
            opts = []

        # If a mechanical AUTO_FIXABLE issue already targets this exact field, upgrade its generic hint with the LLM's in-voice rewrite!
        if disp == "AUTO_FIXABLE" and bfld and bfld in by_field_auto and rw:
            existing = by_field_auto[bfld]
            existing.proposed_fix = rw
            if lref and not existing.line_ref:
                existing.line_ref = lref
            if SEVERITY_RANK.get(sev, 9) < SEVERITY_RANK.get(existing.severity, 9):
                existing.severity = sev
            if prob and prob not in existing.problem:
                existing.problem = f"{existing.problem} — {prob}"
            continue

        # Avoid duplicating an identical reward_class / routine_day HUMAN_DECISION already caught mechanically
        if disp == "HUMAN_DECISION" and bfld and bfld in by_field_human:
            existing_h = by_field_human[bfld]
            if prob and prob not in existing_h.problem:
                existing_h.problem = f"{existing_h.problem} ({prob})"
            for o in opts:
                if o not in existing_h.human_options:
                    existing_h.human_options.append(o)
            continue

        # Normalize bare field names to `npc_quest_text.<col>` / `npc_quest_lines.<field>` when unambiguous
        norm_fld = fld
        if fld and "." not in fld and ":" not in fld and "[" not in fld and not fld.startswith("("):
            if fld in ("name", "description", "objective", "log_started", "log_completed", "log_giver_dead", "offer", "thanks"):
                norm_fld = f"npc_quest_text.{fld}"
            else:
                norm_fld = f"npc_quest_lines.{fld}"

        new_iss = AuditIssue(
            issue_id=f"L{llm_seq:02d}",
            source="llm_judge",
            severity=sev if sev in SEVERITY_RANK else "minor",
            category=cat,
            disposition="HUMAN_DECISION" if disp == "HUMAN_DECISION" else "AUTO_FIXABLE",
            quest_id=qid,
            field=norm_fld or "(scene_level)",
            line_ref=lref,
            current_text="",
            problem=prob,
            proposed_fix=rw,
            human_options=opts,
            fix_mechanism=fmech,
        )
        new_iss.fix_mechanism = _infer_fix_mechanism(new_iss)
        merged.append(new_iss)

    merged.sort(key=lambda i: (SEVERITY_RANK.get(i.severity, 9), 0 if i.disposition == "HUMAN_DECISION" else 1, i.issue_id))
    return merged


def score_quest(
    ctx: QuestAuditContext,
    mech_issues: list[AuditIssue],
    llm_verdict: dict[str, Any] | None,
    bio_issues: list[AuditIssue] | None = None,
) -> QuestScorecard:
    all_issues = merge_issues(mech_issues, llm_verdict, ctx.quest_id, bio_issues=bio_issues)
    auto_issues = [i for i in all_issues if i.disposition == "AUTO_FIXABLE"]
    human_issues = [i for i in all_issues if i.disposition == "HUMAN_DECISION"]

    # 1. Mechanical, Graph & Deterministic Bio Health Subscore (0..25)
    bio_deduct_table = {"blocker": 8.0, "major": 3.0, "minor": 1.25, "polish": 0.4}
    deduct = sum(SEVERITY_DEDUCTION.get(i.severity, 1.0) for i in mech_issues) + sum(
        bio_deduct_table.get(i.severity, 0.75) for i in (bio_issues or [])
    )
    cov_ratio = (
        ctx.covered_scripted_sequences / ctx.total_scripted_sequences
        if ctx.total_scripted_sequences > 0
        else 1.0
    )
    mech_sub = max(0.0, min(25.0, 25.0 - deduct - (0.0 if cov_ratio >= 0.70 else 2.0)))

    axis_scores: dict[str, int] = {}
    axis_rationales: dict[str, str] = {}

    if llm_verdict and "scores" in llm_verdict:
        sc_obj = llm_verdict["scores"]
        for ax in ("narrative_sense", "epistemic_hygiene", "voice_fluency", "period_bible_fit", "fun_and_engagement"):
            v = int((sc_obj.get(ax) or {}).get("score") or 3)
            axis_scores[ax] = max(1, min(5, v))
            axis_rationales[ax] = str((sc_obj.get(ax) or {}).get("rationale") or "").strip()

        # Map 1..5 -> 0..max_pts smoothly (`1 -> 15%`, `3 -> 60%`, `4 -> 82%`, `5 -> 100%`)
        def norm5(val: int, max_pts: float) -> float:
            table = {1: 0.12, 2: 0.35, 3: 0.62, 4: 0.84, 5: 1.00}
            return round(table.get(val, 0.62) * max_pts, 2)

        sense_ep_sub = norm5(axis_scores["narrative_sense"], 16.0) + norm5(axis_scores["epistemic_hygiene"], 14.0)
        voice_per_sub = norm5(axis_scores["voice_fluency"], 13.0) + norm5(axis_scores["period_bible_fit"], 12.0)
        engage_base = norm5(axis_scores["fun_and_engagement"], 18.0)
    else:
        # Mechanical-only fallback estimate when `--no-llm` is used
        sense_ep_sub = 21.0
        voice_per_sub = 18.0
        engage_base = 13.0

    # World-craft richness bonus (up to +2.0 pts, keeping engagement_subscore <= 20.0)
    craft_bonus = 0.0
    if ctx.hail_lines:
        craft_bonus += 0.6
    if ctx.asides:
        craft_bonus += 0.7
    if any(k in ctx.dialogs for k in ("helper", "counsel", "onward", "beg", "clue_1")):
        craft_bonus += 0.7
    elif ctx.db_lines.get("keepsake_class") or ctx.db_lines.get("inspect_pos") or ctx.db_lines.get("letter"):
        craft_bonus += 0.5
    engage_sub = min(20.0, round(engage_base + craft_bonus, 2))

    raw_total = round(mech_sub + sense_ep_sub + voice_per_sub + engage_sub, 1)

    # Graduated penalty for LLM-surfaced narrative/epistemic findings (mechanical issues are already
    # reflected in `mech_sub`), so scores differentiate smoothly across 0..100 instead of bunching at a single cap!
    scc = (llm_verdict or {}).get("source_cross_check") or {}
    sym_v = str(scc.get("source_sympathy_verdict") or "SYMPATHETIC")
    sym_n = str(scc.get("source_sympathy_note") or "").strip()
    hist_v = str(scc.get("historical_grounding_verdict") or "GROUNDED")
    hist_n = str(scc.get("historical_grounding_note") or "").strip()

    bcc = (llm_verdict or {}).get("bio_consistency") or {}
    bio_v = str(bcc.get("verdict") or ("MINOR_MISMATCH" if bio_issues else "CONSISTENT"))
    bio_sum = str(bcc.get("summary") or "").strip()
    cast_bv = list(bcc.get("cast_verdicts") or [])

    source_penalty = 0.0
    if sym_v == "UNSYMPATHETIC":
        source_penalty += 4.0
    if hist_v == "CONTRADICTS_SOURCE":
        source_penalty += 4.0

    def issue_pen(iss: AuditIssue) -> float:
        if iss.fix_mechanism in ("UPDATE_BIO", "RECAST_NPC") or iss.category == "npc_bio":
            return {"blocker": 4.0, "major": 2.5, "minor": 1.0, "polish": 0.25}.get(iss.severity, 1.0)
        return {"blocker": 10.0, "major": 3.5, "minor": 1.0, "polish": 0.25}.get(iss.severity, 1.0)

    llm_only = [i for i in all_issues if i.source == "llm_judge"]
    llm_penalty = min(
        26.0,
        sum(issue_pen(i) for i in llm_only) + source_penalty,
    )
    adjusted = max(5.0, round(raw_total - llm_penalty, 1))

    # Reserve hard caps strictly for true structural/graph blockers or catastrophic 1/5 narrative collapse
    capped = adjusted
    cap_reasons: list[str] = []

    has_hard_mech_blocker = any(i.severity == "blocker" and i.source != "llm_judge" for i in all_issues)
    catastrophic_sense = axis_scores.get("narrative_sense", 5) == 1 and axis_scores.get("epistemic_hygiene", 5) <= 2
    if has_hard_mech_blocker or catastrophic_sense:
        if capped > 45.0:
            capped = 45.0
            cap_reasons.append("Capped at 45 (Hard mechanical blocker or broken core premise)")
    elif axis_scores.get("narrative_sense", 5) == 1 and capped > 55.0:
        capped = 55.0
        cap_reasons.append("Capped at 55 (`narrative_sense` = 1/5)")

    has_unbacked_reward = any(i.field == "npc_quest_lines.reward_class" and i.severity == "major" for i in all_issues)
    if has_unbacked_reward and capped > 78.0:
        capped = 78.0
        cap_reasons.append("Capped at 78 (Promised physical item has empty `reward_class`)")

    overall = round(capped, 1)

    # Determine Status Badge & ROI Priority Queue
    # Auto-fixable bio/recast findings (`UPDATE_BIO` / `RECAST_NPC`) make a quest `AUTO_MEND_READY` (`P1_QUICK_PROMOTE`),
    # not structurally `BLOCKED` (`P3_DEEP_REWORK`).
    has_quest_blocker = (
        any(i.severity == "blocker" and i.fix_mechanism not in ("UPDATE_BIO", "RECAST_NPC") for i in all_issues)
        or axis_scores.get("narrative_sense", 5) == 1
    )
    sig_human = [i for i in human_issues if i.severity in ("blocker", "major")]
    sig_auto = [i for i in auto_issues if i.severity in ("blocker", "major", "minor")]

    if has_quest_blocker or overall < 50.0:
        badge = "BLOCKED"
    elif sig_human:
        badge = "NEEDS_HUMAN_DECISION"
    elif sig_auto or overall < 80.0:
        badge = "AUTO_MEND_READY"
    else:
        badge = "SHIP_READY"

    fun_val = axis_scores.get("fun_and_engagement", 3)
    sense_val = axis_scores.get("narrative_sense", 3)

    if ctx.is_enabled:
        if has_quest_blocker or sig_human or any(i.severity in ("blocker", "major") for i in auto_issues) or any(i.source in ("mechanical", "bio_check") and i.severity == "minor" for i in auto_issues):
            queue = "P0_ENABLED_CANARY"
        else:
            queue = "P4_SHIP_READY"
    elif badge == "SHIP_READY" and overall >= 80.0:
        queue = "P4_SHIP_READY"
    elif not sig_human and not has_quest_blocker and fun_val >= 4 and sense_val >= 3 and overall >= 68.0:
        queue = "P1_QUICK_PROMOTE"
    elif len(sig_human) <= 2 and not has_quest_blocker and (fun_val >= 4 or (fun_val >= 3 and sense_val >= 4)) and overall >= 62.0:
        queue = "P2_HIGH_POTENTIAL_HUMAN_CALL"
    elif not sig_human and not has_quest_blocker and overall >= 70.0:
        queue = "P1_QUICK_PROMOTE"
    else:
        queue = "P3_DEEP_REWORK"

    return QuestScorecard(
        quest_id=ctx.quest_id,
        overall_score=overall,
        raw_score=raw_total,
        mechanical_subscore=round(mech_sub, 1),
        sense_epistemic_subscore=round(sense_ep_sub, 1),
        voice_period_subscore=round(voice_per_sub, 1),
        engagement_subscore=round(engage_sub, 1),
        cap_applied="; ".join(cap_reasons),
        status_badge=badge,
        priority_queue=queue,
        axis_scores=axis_scores,
        axis_rationales=axis_rationales,
        executive_summary=(llm_verdict or {}).get("executive_summary", "Mechanical audit completed (LLM judge skipped)."),
        player_experience=(llm_verdict or {}).get("player_experience", ""),
        path_verdicts=(llm_verdict or {}).get("path_verdicts") or [],
        auto_fixable_issues=auto_issues,
        human_decision_issues=human_issues,
        source_sympathy_verdict=sym_v,
        source_sympathy_note=sym_n,
        historical_grounding_verdict=hist_v,
        historical_grounding_note=hist_n,
        bio_consistency_verdict=bio_v,
        bio_consistency_summary=bio_sum,
        cast_bio_verdicts=cast_bv,
    )
