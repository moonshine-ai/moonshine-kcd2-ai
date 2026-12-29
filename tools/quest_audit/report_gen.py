#!/usr/bin/env python3
"""Generate per-quest Markdown/JSON audit packets, walkthrough guides, and master INDEX.md."""

from __future__ import annotations

import dataclasses
import json
import re
from datetime import datetime, timezone
from pathlib import Path
from typing import Any

from .decision_reviewer import compute_decision_key, load_decisions_ledger, match_saved_decision
from .graph_walker import QuestAuditContext, WalkthroughPath
from .mechanical_checks import AuditIssue
from .scoring import QuestScorecard
from .source_checker import render_landing_page_citations_html


def slugify(text: str) -> str:
    s = re.sub(r"[^a-z0-9]+", "-", (text or "").lower()).strip("-")
    return s or "quest"


def mermaid_safe(label: str, max_len: int = 44) -> str:
    clean = re.sub(r'["\[\]{}()<>|`#]+', "", (label or "").replace("\n", " ")).strip()
    if len(clean) > max_len:
        clean = clean[: max_len - 1].rstrip() + "…"
    return clean or "step"


def build_mermaid_tree(ctx: QuestAuditContext, card: QuestScorecard) -> str:
    """Render a clean Mermaid flowchart of the quest's conversation & resolution topology."""
    lines = ["```mermaid", "flowchart LR"]
    gname = mermaid_safe(ctx.giver_name or "Giver", 22)
    tname = mermaid_safe(ctx.target_name or ctx.kind.upper(), 22)

    lines.append(f'    Start(["Walk up to {gname}"]) --> Offer["Offer ({ctx.kind})"]')

    giver_dlg = ctx.dialogs.get("giver")
    has_more = bool(
        giver_dlg
        and "offer_dec" in giver_dlg.decisions
        and any(s.name.startswith("more") for s in giver_dlg.decisions["offer_dec"].sequences)
    )
    if has_more:
        lines.append('    Offer -. "optional more Q&A" .-> Offer')

    lines.append('    Offer -- "decline" --> Declined(["Not Accepted"])')
    lines.append('    Offer -- "accept" --> Active["Quest Active"]')

    # Middle mechanics
    all_g = {
        s.name for d in (giver_dlg.decisions.values() if giver_dlg else []) for s in d.sequences
    }
    holder_dlg = ctx.dialogs.get("holder")
    all_h = {
        s.name for d in (holder_dlg.decisions.values() if holder_dlg else []) for s in d.sequences
    }

    if "counsel" in ctx.dialogs:
        cname = mermaid_safe(ctx.db_lines.get("counsel_name", "Counsel"), 20)
        lines.append(f'    Active --> Counsel["Counsel: {cname}"] --> Target["{tname}"]')
    elif ctx.db_lines.get("inspect_pos"):
        lines.append(f'    Active --> Clues["Inspect World Clues"] --> Target["{tname}"]')
    elif ctx.db_lines.get("stakeout_chair"):
        lines.append(f'    Active --> Stakeout["Midnight Cellar Stakeout"] --> Target["{tname}"]')
    elif ctx.db_lines.get("unyielding") == "1":
        lines.append(f'    Active --> Rebuff["{tname} Refuses"]')
        if "helper" in ctx.dialogs:
            hname = mermaid_safe(ctx.db_lines.get("helper_name", "Helper"), 20)
            lines.append(f'    Rebuff --> GiverReb["Report to {gname}"] --> Helper["Helper: {hname}"] --> Chest["Loot Chest"]')
        elif ctx.db_lines.get("seen_with"):
            lines.append('    Rebuff --> NightFollow["Night Follow & Bedside"] --> TurnIn["Return to Giver"]')
        if ctx.db_lines.get("chest_pos"):
            lines.append('    Active -. "stealth lockpick" .-> Chest["Loot Chest"] --> TurnIn["Return to Giver"]')
    elif ctx.kind in ("find", "seek", "pray", "leave", "return"):
        lines.append(f'    Active --> WorldObj["Complete {ctx.kind} Objective"] --> TurnIn["Return to {gname}"]')
    elif ctx.kind == "duel":
        lines.append(f'    Active --> Yard["Night Yard Ambush"] --> Beg{{"Spare or Kill {tname}?"}}')
        lines.append('    Beg -- "spare" --> EndTruth(["Completed: Spared"])')
        lines.append('    Beg -- "kill" --> EndDead(["Completed: Killed"])')
    else:
        lines.append(f'    Active --> Target["{tname}"]')

    # Holder ways
    if holder_dlg and ctx.db_lines.get("unyielding") != "1" and not ctx.db_lines.get("inspect_pos") and not ctx.db_lines.get("stakeout_chair"):
        ways = [w for w in ("persuade", "threaten", "pay", "broker", "debate", "hand", "check") if w in all_h]
        if not ways:
            ways = ["talk"]
        for w in ways[:5]:
            if w == "broker":
                lines.append(f'    Target -- "broker" --> Apology["{gname}: Apology"] --> Target')
            else:
                lines.append(f'    Target -- "{w}" --> TurnIn["Return to {gname}"]')

    if ctx.db_lines.get("inspect_pos") or ctx.db_lines.get("stakeout_chair"):
        lines.append(f'    Target --> TurnIn["Return to {gname}"]')

    # Endings at Giver
    if ctx.kind != "duel":
        lines.append('    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])')
        if "lie" in all_g:
            lines.append('    Active -- "lie early" --> EndLied(["Completed (Lied)"])')
        if "quiet" in all_g or "turnin_angry" in all_g:
            lines.append('    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])')
        if "keep" in all_g:
            lines.append('    Active -- "keep item" --> EndKept(["Completed (Kept)"])')
        if "abandon" in all_g:
            lines.append('    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])')

    lines.append("```")
    return "\n".join(lines)


def render_quest_markdown(
    ctx: QuestAuditContext,
    card: QuestScorecard,
    rel_index_link: str = "../INDEX.md",
    decisions_ledger: dict[str, dict[str, Any]] | None = None,
) -> str:
    out: list[str] = []
    enabled_str = "Enabled (`kQuestsOnByDefault`)" if ctx.is_enabled else "Experimental (Off by Default)"

    out.append(f"# {ctx.name} (`{ctx.quest_id}`) — Score: **{card.overall_score:.1f} / 100** (`{card.status_badge}`)")
    out.append("")
    out.append(f"[← Back to Master Audit Leaderboard]({rel_index_link})")
    out.append("")
    out.append(
        f"- **Story**: *{ctx.story_title}* (`{ctx.story_id}`) | **Kind**: `{ctx.kind}` | **Level**: `{ctx.level}` | **Mod Status**: {enabled_str}"
    )
    out.append(
        f"- **Priority Queue**: `{card.priority_queue}` | **Paths Walked**: `{len(ctx.paths)}` "
        f"(`{ctx.covered_scripted_sequences}/{ctx.total_scripted_sequences}` scripted sequences covered)"
    )
    if ctx.after_quest_id:
        out.append(f"- **Follows**: `{ctx.after_quest_id}` (on `{ctx.after_how or 'any'}`)")
    if card.cap_applied:
        out.append(f"- **Score Cap Applied**: *{card.cap_applied}* (Raw uncapped score: `{card.raw_score:.1f}`)")
    out.append("")

    out.append("## 1. Executive Summary & Scorecard")
    out.append("")
    out.append(f"**Summary:** {card.executive_summary}")
    if card.player_experience:
        out.append("")
        out.append(f"**Player Experience:** {card.player_experience}")
    out.append("")

    out.append("| Subscore Component | Score | Max |")
    out.append("|---|---:|---:|")
    out.append(f"| Mechanical, Graph & Parity Health | **{card.mechanical_subscore:.1f}** | 25.0 |")
    out.append(f"| Narrative Sense & Epistemic Hygiene | **{card.sense_epistemic_subscore:.1f}** | 30.0 |")
    out.append(f"| Character Voice & 1403 Period Craft | **{card.voice_period_subscore:.1f}** | 25.0 |")
    out.append(f"| Fun, Human Stakes & Player Agency | **{card.engagement_subscore:.1f}** | 20.0 |")
    out.append(f"| **Overall Quality Score** | **{card.overall_score:.1f}** | **100.0** |")
    out.append("")

    if card.axis_scores:
        out.append("### Subjective LLM Rubric Breakdown (`1–5`)")
        out.append("")
        out.append("| Dimension | Score | Rationale |")
        out.append("|---|---:|---|")
        labels = {
            "narrative_sense": "Narrative Sense & Causality",
            "epistemic_hygiene": "Epistemic Hygiene & Stitching",
            "voice_fluency": "Voice & Journal Fluency",
            "period_bible_fit": "1403 Bohemia & Bible Fit",
            "fun_and_engagement": "Fun, Stakes & Agency",
        }
        for k, lbl in labels.items():
            sc = card.axis_scores.get(k, 0)
            rat = card.axis_rationales.get(k, "").replace("|", "\\|")
            out.append(f"| **{lbl}** | **{sc} / 5** | {rat} |")
        out.append("")

    # Section 1B: Source Story Sympathy & Primary Historical Citations
    if ctx.source_dossier:
        sd = ctx.source_dossier
        out.append("### Source-Story Sympathy & Primary Historical Grounding")
        out.append("")
        out.append("| Cross-Check | Verdict | Assessment |")
        out.append("|---|---|---|")
        sym_txt = (card.source_sympathy_note or "Source story mapped; run with LLM judge for narrative adaptation commentary.").replace("|", "\\|")
        hist_txt = (card.historical_grounding_note or "Primary historical citations resolved below.").replace("|", "\\|")
        out.append(
            f"| **Source Story Adaptation** (`{sd.source_file or 'story'}`: *{sd.story_title}*) | **`{card.source_sympathy_verdict}`** | {sym_txt} |"
        )
        out.append(
            f"| **Primary Historical Grounding** (`{len(sd.citations)}` linked source{'s' if len(sd.citations) != 1 else ''}) | **`{card.historical_grounding_verdict}`** | {hist_txt} |"
        )
        out.append("")
        if sd.intentional_adaptations:
            out.append("**Documented Scope / Pacing Adaptations:**")
            for ad in sd.intentional_adaptations:
                out.append(f"- {ad}")
            out.append("")
        if sd.citations:
            lp_info = (
                f" *(Live on `kcd2.moonshine.ai/quests/{sd.landing_page_file}`)*"
                if sd.landing_page_file
                else " *(Ready for future quest landing page)*"
            )
            out.append(f"**Primary Historical Sources & Citations**{lp_info}:")
            for cit in sd.citations:
                rel_lbl = {
                    "direct_archival_record": "Direct Bohemian Archival Record",
                    "period_archival_parallel": "14th-c. Bohemian Archival Parallel",
                    "primary_historical_work": "Primary Period Work / Event",
                }.get(cit.relation, cit.relation)
                links_md: list[str] = []
                if cit.url:
                    links_md.append(f"[Primary Edition]({cit.url})")
                if cit.scan_url:
                    links_md.append(f"[Page Scan]({cit.scan_url})")
                link_tail = f" — {' · '.join(links_md)}" if links_md else ""
                out.append(f"- **{cit.short_title}** (*{rel_lbl}*, {cit.date_and_place}): {cit.summary}")
                out.append(f"  - *Citation:* {cit.bibliographic_citation}{link_tail}")
                if cit.english_translation:
                    tr_s = cit.english_translation if len(cit.english_translation) <= 260 else cit.english_translation[:257].rstrip() + "..."
                    out.append(f"  - *Primary Excerpt (trans.):* \"{tr_s}\"")
            out.append("")
            snippet_html = render_landing_page_citations_html(sd)
            if snippet_html:
                out.append("<details>")
                out.append("<summary>Ready-to-Use Landing Page Citation HTML (<code>kcd2.moonshine.ai</code>)</summary>")
                out.append("")
                out.append("```html")
                out.append(snippet_html)
                out.append("```")
                out.append("</details>")
                out.append("")

    # Section 1C: NPC Bio, Role & Action Consistency
    if ctx.cast_bios or card.cast_bio_verdicts:
        out.append(f"### NPC Bio, Role & Action Consistency (`{card.bio_consistency_verdict}`)")
        out.append("")
        if card.bio_consistency_summary:
            out.append(card.bio_consistency_summary)
            out.append("")
        bv_by_key: dict[str, dict[str, str]] = {}
        for bv in card.cast_bio_verdicts:
            bv_by_key[bv.get("role", "")] = bv
            bv_by_key[bv.get("soul_name", "")] = bv
        out.append("| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |")
        out.append("|---|---|---|---|---|---|")
        for role, bd in ctx.cast_bios.items():
            bv = bv_by_key.get(role) or bv_by_key.get(bd.soul_name) or {}
            st_b = bv.get("status")
            if not st_b:
                # Infer deterministic status when running `--no-llm`
                has_recast = any(i.fix_mechanism == "RECAST_NPC" and bd.soul_name in i.field for i in card.auto_fixable_issues)
                has_updbio = any(i.fix_mechanism == "UPDATE_BIO" and bd.soul_name in i.field for i in card.auto_fixable_issues)
                st_b = "RECAST_NPC" if has_recast else ("UPDATE_BIO" if has_updbio else "PASS")
            nt_b = (bv.get("note") or ("Card withheld at runtime (`npc_person.issues`)" if bd.card_withheld_at_runtime else "Bio, appearance, and schedule checked.")).replace("|", "\\|")
            occ_str = bd.vanilla_occupation or "—"
            if bd.routine_trade and bd.routine_trade != bd.vanilla_occupation:
                occ_str = f"{occ_str} *(routine: {bd.routine_trade})*"
            app_str = (bd.appearance_summary or bd.dress_tier or "—").replace("|", "\\|")
            out.append(f"| **{role}** | {bd.full_name} (`{bd.soul_name}`) | {occ_str} | {app_str} | **`{st_b}`** | {nt_b} |")
        out.append("")

    # Section 2: Issues separated into HUMAN_DECISION vs AUTO_FIXABLE
    out.append("## 2. Actionable Issues")
    out.append("")

    out.append(f"### A. Requires Human Input (`{len(card.human_decision_issues)}` issue{'s' if len(card.human_decision_issues) != 1 else ''})")
    out.append("")
    if not card.human_decision_issues:
        out.append("_None — no structural, mechanic, or design blockers require human sign-off._")
        out.append("")
    else:
        for iss in card.human_decision_issues:
            loc = f"`{iss.field}`" + (f" ({iss.line_ref})" if iss.line_ref else "")
            dkey = compute_decision_key(ctx.quest_id, iss.field, iss.category, iss.problem)
            saved = match_saved_decision(decisions_ledger or {}, dkey, ctx.quest_id, iss.field, iss.category)
            st_badge = ""
            if saved and saved.get("status") in ("decided", "dismissed", "deferred"):
                st_badge = f" **`[{saved['status'].upper()}]`**"
            out.append(f"- **[{iss.severity.upper()}] {iss.issue_id}** ({iss.category}){st_badge} at {loc}: {iss.problem}")
            if iss.current_text:
                out.append(f"  - *Current text:* \"{iss.current_text}\"")
            for idx_o, opt in enumerate(iss.human_options, start=1):
                picked_mark = " **(✓ Chosen)**" if saved and saved.get("status") == "decided" and saved.get("chosen_option_index") == idx_o else ""
                out.append(f"  - **Option {idx_o}:** {opt}{picked_mark}")
            if saved and saved.get("note"):
                out.append(f"  - *Reviewer Decision Note:* \"{saved['note']}\"")
        out.append("")

    out.append(f"### B. Auto-Fixable by Model Pass (`{len(card.auto_fixable_issues)}` issue{'s' if len(card.auto_fixable_issues) != 1 else ''})")
    out.append("")
    if not card.auto_fixable_issues:
        out.append("_None — all prose fields pass mechanical and narrative checks._")
        out.append("")
    else:
        for iss in card.auto_fixable_issues:
            loc = f"`{iss.field}`" + (f" ({iss.line_ref})" if iss.line_ref else "")
            mech_badge = f" `[fix:{iss.fix_mechanism}]`" if iss.fix_mechanism else ""
            out.append(f"- **[{iss.severity.upper()}] {iss.issue_id}** ({iss.category}){mech_badge} at {loc}: {iss.problem}")
            if iss.current_text:
                out.append(f"  - *Current:* \"{iss.current_text}\"")
            if iss.proposed_fix:
                lbl_fix = "Recast / Bio Action" if iss.fix_mechanism == "RECAST_NPC" else ("Proposed Bio Update" if iss.fix_mechanism == "UPDATE_BIO" else "Proposed Rewrite")
                out.append(f"  - *{lbl_fix}:* \"{iss.proposed_fix}\"")
        out.append("")

    # Section 3: Conversation Tree & Path Matrix
    out.append("## 3. Conversation Tree & Walked Paths")
    out.append("")
    out.append(build_mermaid_tree(ctx, card))
    out.append("")

    pv_map = {pv.get("path_id", ""): pv for pv in card.path_verdicts}
    out.append("| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |")
    out.append("|---|---|---|---|---|---|")
    for p in ctx.paths:
        pv = pv_map.get(p.path_id, {})
        st = pv.get("status", "WALKED")
        nt = (pv.get("note") or "").replace("|", "\\|")
        pre_s = ", ".join(p.preconditions) if p.preconditions else "—"
        out.append(f"| `{p.path_id}` | {p.title} | `{p.ending_how}` | {pre_s} | **{st}** | {nt} |")
    out.append("")

    # Section 4: In-Game Playtest & Walkthrough Kit
    out.append("## 4. In-Game Quest Testing & Walkthrough Guide")
    out.append("")
    out.append("### Cast, Coordinates & Dev-Mode Teleport Commands")
    out.append("")
    out.append("| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |")
    out.append("|---|---|---|---|---|---|")
    for role, prof in ctx.cast_profiles.items():
        pos = prof.get("pos")
        if pos and len(pos) >= 3:
            pos_str = f"`({pos[0]:.1f}, {pos[1]:.1f}, {pos[2]:.1f})`"
            tp_cmd = f"`#player:SetWorldPos({{x={pos[0]:.1f}, y={pos[1]:.1f}, z={pos[2]:.1f}}})`"
        else:
            pos_str = "—"
            tp_cmd = "—"
        out.append(
            f"| **{role}** | {prof['full_name']} | `{prof['soul_name']}` | {prof['settlement'] or '—'} | {pos_str} | {tp_cmd} |"
        )
    out.append("")

    canon = next((p for p in ctx.paths if p.is_canonical), ctx.paths[0] if ctx.paths else None)
    if canon:
        out.append(f"### Canonical Successful Walkthrough (`{canon.path_id}`)")
        out.append("")
        step_n = 0
        for pl in canon.lines:
            step_n += 1
            if pl.beat_kind == "hail":
                out.append(f"{step_n}. **Walk-Up Hail ({pl.speaker}):** *\"{pl.text}\"*")
            elif pl.beat_kind == "npc_greet":
                out.append(f"{step_n}. **Opening Greeting ({pl.speaker}):** *\"{pl.text}\"*")
            elif pl.beat_kind in ("spoken", "player_choice"):
                if pl.ui_prompt:
                    out.append(f"{step_n}. **Pick Choice:** `\"{pl.ui_prompt}\"` → **{pl.speaker}:** *\"{pl.text}\"*")
                else:
                    out.append(f"{step_n}. **{pl.speaker}:** *\"{pl.text}\"*")
            elif pl.beat_kind == "aside":
                out.append(f"{step_n}. **Henry Self-Talk (`SayAside`):** *\"{pl.text}\"*")
            elif pl.beat_kind == "world_action":
                out.append(f"{step_n}. **World Action:** {pl.text}")
            elif pl.beat_kind == "objective":
                out.append(f"{step_n}. **HUD Objective:** `{pl.text}`")
            elif pl.beat_kind == "journal":
                out.append(f"{step_n}. **Journal Entry:** *\"{pl.text}\"*")
        out.append("")

    alt_paths = [p for p in ctx.paths if p is not canon]
    if alt_paths:
        out.append("### Alternate Branch Playtest Matrix")
        out.append("")
        for ap in alt_paths:
            picks = [pl.ui_prompt for pl in ap.lines if pl.ui_prompt]
            picks_str = " → ".join(f"`\"{pk[:48]}{'…' if len(pk)>48 else ''}\"`" for pk in picks) or "(world action)"
            pre_s = f" *(Requires: {', '.join(ap.preconditions)})*" if ap.preconditions else ""
            out.append(f"- **`{ap.path_id}`** ({ap.title}){pre_s}: {picks_str}")
        out.append("")

    out.append("### Automated E2E Quest Runner Commands (`wl2`)")
    out.append("")
    out.append("```sh")
    out.append(f"# Compile & inspect deterministic JSON test plan locally:")
    out.append(f"python3 tools/quest_test/plan_compiler.py --quest {ctx.quest_id}")
    out.append(f"# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:")
    out.append(f"scripts/run_quest_test.sh --host wl2 --quest {ctx.quest_id} --single-scene --record-video")
    out.append(f"# Run all enumerated branches on wl2:")
    out.append(f"scripts/run_quest_test.sh --host wl2 --quest {ctx.quest_id} --all-paths")
    out.append("```")
    out.append("")

    return "\n".join(out)


def write_audit_outputs(
    out_dir: Path,
    results: list[tuple[QuestAuditContext, QuestScorecard]],
    model_used: str,
    total_cost_usd: float,
) -> Path:
    """Write all per-quest Markdown + JSON reports and the master `INDEX.md` + `summary.json`."""
    out_dir.mkdir(parents=True, exist_ok=True)
    stamp = datetime.now(timezone.utc).strftime("%Y-%m-%d %H:%M UTC")
    decisions_ledger = load_decisions_ledger(out_dir)

    report_links: dict[str, str] = {}
    json_records: list[dict[str, Any]] = []

    for ctx, card in results:
        story_slug = slugify(ctx.story_id or ctx.story_title)
        q_slug = slugify(ctx.name)
        s_dir = out_dir / story_slug
        s_dir.mkdir(parents=True, exist_ok=True)

        md_rel = f"{story_slug}/{ctx.quest_id}-{q_slug}.md"
        json_rel = f"{story_slug}/{ctx.quest_id}-{q_slug}.json"
        report_links[ctx.quest_id] = md_rel

        md_text = render_quest_markdown(ctx, card, rel_index_link="../INDEX.md", decisions_ledger=decisions_ledger)
        (out_dir / md_rel).write_text(md_text + "\n", encoding="utf-8")

        rec = {
            "quest_id": ctx.quest_id,
            "name": ctx.name,
            "kind": ctx.kind,
            "story_id": ctx.story_id,
            "story_title": ctx.story_title,
            "is_enabled": ctx.is_enabled,
            "level": ctx.level,
            "giver_soul": ctx.giver_soul,
            "giver_name": ctx.giver_name,
            "target_soul": ctx.target_soul,
            "target_name": ctx.target_name,
            "report_md": md_rel,
            "scorecard": dataclasses.asdict(card),
            "source_dossier": dataclasses.asdict(ctx.source_dossier) if ctx.source_dossier else None,
            "paths": [dataclasses.asdict(p) for p in ctx.paths],
        }
        # Convert sets inside `paths` (`visited_sequences`) for JSON serialization
        for p_dict in rec["paths"]:
            p_dict["visited_sequences"] = sorted([list(x) for x in p_dict.get("visited_sequences", [])])
        (out_dir / json_rel).write_text(json.dumps(rec, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
        json_records.append(rec)

    # Compute aggregate summary metrics
    enabled_cards = [(c, s) for c, s in results if c.is_enabled]
    exp_cards = [(c, s) for c, s in results if not c.is_enabled]

    def avg(pairs: list[tuple[QuestAuditContext, QuestScorecard]]) -> float:
        return sum(s.overall_score for _, s in pairs) / len(pairs) if pairs else 0.0

    tot_auto = sum(len(s.auto_fixable_issues) for _, s in results)
    tot_bio_update = sum(sum(1 for i in s.auto_fixable_issues if i.fix_mechanism == "UPDATE_BIO") for _, s in results)
    tot_recast = sum(sum(1 for i in s.auto_fixable_issues if i.fix_mechanism == "RECAST_NPC") for _, s in results)
    tot_human = sum(len(s.human_decision_issues) for _, s in results)
    tot_paths = sum(len(c.paths) for c, _ in results)

    summary_payload = {
        "generated_at": stamp,
        "model": model_used,
        "quests_audited": len(results),
        "enabled_count": len(enabled_cards),
        "experimental_count": len(exp_cards),
        "avg_score_all": round(avg(results), 1),
        "avg_score_enabled": round(avg(enabled_cards), 1),
        "avg_score_experimental": round(avg(exp_cards), 1),
        "total_paths_walked": tot_paths,
        "total_auto_fixable_issues": tot_auto,
        "total_update_bio_issues": tot_bio_update,
        "total_recast_npc_issues": tot_recast,
        "total_human_decision_issues": tot_human,
        "new_api_spend_usd": round(total_cost_usd, 3),
        "leaderboard": [
            {
                "quest_id": c.quest_id,
                "name": c.name,
                "story_title": c.story_title,
                "kind": c.kind,
                "is_enabled": c.is_enabled,
                "overall_score": s.overall_score,
                "status_badge": s.status_badge,
                "priority_queue": s.priority_queue,
                "source_sympathy_verdict": s.source_sympathy_verdict,
                "historical_grounding_verdict": s.historical_grounding_verdict,
                "bio_consistency_verdict": s.bio_consistency_verdict,
                "historical_citations_count": len(c.source_dossier.citations) if c.source_dossier else 0,
                "human_issues": len(s.human_decision_issues),
                "auto_issues": len(s.auto_fixable_issues),
                "update_bio_issues": sum(1 for i in s.auto_fixable_issues if i.fix_mechanism == "UPDATE_BIO"),
                "recast_npc_issues": sum(1 for i in s.auto_fixable_issues if i.fix_mechanism == "RECAST_NPC"),
                "report_md": report_links[c.quest_id],
            }
            for c, s in sorted(results, key=lambda x: (-x[1].overall_score, x[0].name))
        ],
    }
    (out_dir / "summary.json").write_text(json.dumps(summary_payload, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")

    # Build master INDEX.md
    idx: list[str] = []
    idx.append("# Moonshine KCD2 Quest Quality Audit Leaderboard")
    idx.append("")
    idx.append(
        f"**Generated:** {stamp} | **Judge Model:** `{model_used}` | **Quests Audited:** `{len(results)}` "
        f"(`{len(enabled_cards)}` enabled, `{len(exp_cards)}` experimental) | **Walkthrough Paths Checked:** `{tot_paths}`"
    )
    idx.append("")
    idx.append(
        "> **Human-in-the-Loop Decision Review:** Run `python3 scripts/review_quest_decisions.py` to open the local "
        "review workbench (`http://127.0.0.1:8780`) and export approved calls to [DECISIONS.md](DECISIONS.md)."
    )
    idx.append("")
    idx.append("## Portfolio Snapshot")
    idx.append("")
    idx.append("| Cohort | Quests | Mean Score | Min – Max | `AUTO_FIXABLE` (Quest / Bio / Recast) | `HUMAN_DECISION` |")
    idx.append("|---|---:|---:|---|---:|---:|")
    for lbl, grp in (("Enabled (`kQuestsOnByDefault`)", enabled_cards), ("Experimental (Disabled)", exp_cards), ("All Quests", results)):
        if not grp:
            continue
        sc_vals = [s.overall_score for _, s in grp]
        a_cnt = sum(len(s.auto_fixable_issues) for _, s in grp)
        q_cnt = sum(sum(1 for i in s.auto_fixable_issues if i.fix_mechanism not in ("UPDATE_BIO", "RECAST_NPC")) for _, s in grp)
        b_cnt = sum(sum(1 for i in s.auto_fixable_issues if i.fix_mechanism == "UPDATE_BIO") for _, s in grp)
        r_cnt = sum(sum(1 for i in s.auto_fixable_issues if i.fix_mechanism == "RECAST_NPC") for _, s in grp)
        h_cnt = sum(len(s.human_decision_issues) for _, s in grp)
        idx.append(
            f"| **{lbl}** | {len(grp)} | **{avg(grp):.1f}** | `{min(sc_vals):.1f} – {max(sc_vals):.1f}` | **{a_cnt}** (`{q_cnt}` / `{b_cnt}` / `{r_cnt}`) | {h_cnt} |"
        )
    idx.append("")

    # Queue sections in priority order
    queues = [
        (
            "P0_ENABLED_CANARY",
            "Queue P0 — Enabled Quests With Open Findings (Immediate Attention)",
            "Default-on quests currently live for players that surfaced a reward-parity, lint, or prose issue.",
            lambda pair: (pair[1].overall_score, pair[0].name),
        ),
        (
            "P1_QUICK_PROMOTE",
            "Queue P1 — Quick-Promote Candidates (High Story Quality, Only Auto-Fixable Issues)",
            "Experimental quests with strong premises and zero major `HUMAN_DECISION` blockers — highest ROI for promotion via an automated mend pass + E2E run.",
            lambda pair: (-pair[1].overall_score, pair[0].name),
        ),
        (
            "P2_HIGH_POTENTIAL_HUMAN_CALL",
            "Queue P2 — High-Potential Stories Needing 1–2 Human Decisions",
            "Engaging stories held back by a specific designer decision (e.g. assigning a `reward_class` item GUID or daytime routine override), ranked best-first.",
            lambda pair: (-pair[1].raw_score, pair[0].name),
        ),
        (
            "P3_DEEP_REWORK",
            "Queue P3 — Structural Rework / Low-Coherence Queue",
            "Experimental quests with mechanic-vs-story contradictions, broken causality, or flat stakes requiring deeper redesign (worst-first).",
            lambda pair: (pair[1].overall_score, pair[0].name),
        ),
        (
            "P4_SHIP_READY",
            "Queue P4 — Ship-Ready Clean Baseline",
            "Quests scoring >= 82 with zero blocker or major findings.",
            lambda pair: (-pair[1].overall_score, pair[0].name),
        ),
    ]

    for q_code, q_title, q_desc, sort_fn in queues:
        members = sorted([(c, s) for c, s in results if s.priority_queue == q_code], key=sort_fn)
        if not members:
            continue
        idx.append(f"## {q_title} (`{len(members)}`)")
        idx.append("")
        idx.append(q_desc)
        idx.append("")
        idx.append("| Score | Quest | Story | Kind | Sense / Epist / Voice / Period / Fun | Human | Auto | Key Takeaway |")
        idx.append("|---:|---|---|---|---|---:|---:|---|")
        for c, s in members:
            ax = s.axis_scores
            ax_str = (
                f"`{ax.get('narrative_sense','-')}/{ax.get('epistemic_hygiene','-')}/{ax.get('voice_fluency','-')}/{ax.get('period_bible_fit','-')}/{ax.get('fun_and_engagement','-')}`"
                if ax
                else "*(mech)*"
            )
            takeaway = s.executive_summary.split(". ")[0].replace("|", "\\|")
            if len(takeaway) > 105:
                takeaway = takeaway[:102] + "…"
            en_tag = " *(on)*" if c.is_enabled else ""
            idx.append(
                f"| **{s.overall_score:.1f}** | [{c.name}]({report_links[c.quest_id]}){en_tag} | {c.story_title} | `{c.kind}` | "
                f"{ax_str} | {len(s.human_decision_issues)} | {len(s.auto_fixable_issues)} | {takeaway} |"
            )
        idx.append("")

    # Story-level Rollup Table
    by_story: dict[str, list[tuple[QuestAuditContext, QuestScorecard]]] = {}
    for c, s in results:
        by_story.setdefault(c.story_title, []).append((c, s))

    idx.append("## Story-Arc Rollup & Historical Source Mapping")
    idx.append("")
    idx.append("| Mean Score | Min Scene | Story | Scenes | Enabled | Sympathy / Grounding | Primary Historical Sources | Human / Auto |")
    idx.append("|---:|---:|---|---:|---|---|---|---:|")
    for st_title, pairs in sorted(by_story.items(), key=lambda kv: (-avg(kv[1]), kv[0])):
        sc_min = min(s.overall_score for _, s in pairs)
        is_en = "Yes" if any(c.is_enabled for c, _ in pairs) else "No"
        h_tot = sum(len(s.human_decision_issues) for _, s in pairs)
        a_tot = sum(len(s.auto_fixable_issues) for _, s in pairs)
        scene_links = ", ".join(f"[{c.name}]({report_links[c.quest_id]}) (`{s.overall_score:.0f}`)" for c, s in pairs)
        sym_set = sorted({s.source_sympathy_verdict for _, s in pairs})
        hist_set = sorted({s.historical_grounding_verdict for _, s in pairs})
        sym_str = f"`{'/'.join(sym_set)}` · `{'/'.join(hist_set)}`"
        cits_list: list[str] = []
        seen_cids: set[str] = set()
        for c_item, _ in pairs:
            if c_item.source_dossier:
                for cit in c_item.source_dossier.citations:
                    if cit.citation_id in seen_cids:
                        continue
                    seen_cids.add(cit.citation_id)
                    short_lbl = cit.short_title.replace("|", "\\|")
                    cits_list.append(f"[{short_lbl}]({cit.url})" if cit.url else short_lbl)
        cits_cell = "<br>".join(cits_list[:3]) + (f"<br>*+{len(cits_list)-3} more*" if len(cits_list) > 3 else "")
        idx.append(
            f"| **{avg(pairs):.1f}** | `{sc_min:.1f}` | **{st_title}**<br>{scene_links} | {len(pairs)} | {is_en} | {sym_str} | {cits_cell or '—'} | `{h_tot}` / `{a_tot}` |"
        )
    idx.append("")

    index_path = out_dir / "INDEX.md"
    index_path.write_text("\n".join(idx) + "\n", encoding="utf-8")
    return index_path
