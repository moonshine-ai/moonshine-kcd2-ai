# Skeleton in the Closet (`relikviarProCimburky`) — Base Game `Micro`

- **Level**: `kutnohorsko` | **Normalized Score**: **70.4 / 100** | **Strict Moonshine Score**: **65.9 / 100**
- **Dialogs**: `10` interactive `<FaderDialog>`, `3` world `<Dialog>` barks | **Silent Camera Cuts**: `1` | **Parentheticals**: `91`

## Executive Summary
The quest provides a solid, historically grounded micro-story about two young nobles trying to bury their father's bones in Sedletz Abbey to prove their maturity. The narrative fits the 1403 setting beautifully and features a compelling domestic stake beneath a mundane fetch task. However, the dialogue hallucinates a non-existent shared backstory where Henry previously fought alongside them at 'Zimburg', violating the rule against inventing past adventures for Henry. Additionally, the giver-dead journal log incorrectly reads like an abandoned log, and Henry has a few uncharacteristically enthusiastic lines.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **4/5** — The plot makes sense and the twist is well-executed, but the hallucinated backstory creates a narrative gap.
- **`epistemic_hygiene`**: **3/5** — The characters refer to a battle at Zimburg that Henry never participated in, breaking epistemic boundaries and inventing past lore.
- **`voice_fluency`**: **3/5** — Henry has some overly enthusiastic LLM-isms ('Let's crack some thieving heads!'), and the giver-dead log is completely wrong (reads as an abandoned log instead of acknowledging death).
- **`period_bible_fit`**: **5/5** — Excellent integration of historical lore regarding Sedlec Abbey and the Cimburk family without feeling like a history lesson.
- **`fun_and_engagement`**: **4/5** — Fun tactical choice before attacking the camp, and a nice, slightly melancholic human stake at the end.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[major/epistemic]** `dialog.doho_miroslav__jindra_ma__tZ3A`: Hallucinates a shared backstory where Henry fought alongside them at Zimburg, violating the constraint against inventing past adventures.
- **[major/epistemic]** `dialog.doho_jan_balsa_rad_bych_j_OFD1`: Continuation of the hallucinated Zimburg backstory ('He raged at them like a storm…').
- **[major/epistemic]** `dialog.zada_jan_balsa_stanes_jes_tPRD`: Hallucinates that Henry has stood in battle with the Zimburg brothers before ('once more at the side of the Zimburg brothers').
- **[minor/voice_fluency]** `dialog.zada_henry_rad_vam_znovu__X3tl`: Henry's line 'I can't pass up an opportunity like this! Let's crack some thieving heads!' is extremely modern and out of character. His UI prompts should match literal, plain statements.
- **[minor/voice_fluency]** `npc_quest_text.log_started`: The started log is far too brief, failing to restate the task, the people involved, or a location hint as per the KCD2 standard.
