# Under the Straw Hat (`praceNaVinici`) — Base Game `Activity`

- **Level**: `kutnohorsko` | **Normalized Score**: **91.5 / 100** | **Strict Moonshine Score**: **85.5 / 100**
- **Dialogs**: `4` interactive `<FaderDialog>`, `2` world `<Dialog>` barks | **Silent Camera Cuts**: `3` | **Parentheticals**: `0`

## Executive Summary
The quest is a solid, atmospheric base-game activity that perfectly captures the mundane but immersive labor of 1403 Bohemia. Administrator Jerome is a standout character with a distinct, flowery voice that Henry reacts to with characteristic dry wit. The primary issues are mechanical text misallocations (a failure log placed in the `log_giver_dead` field), an untranslated Czech NPC name, and a quest description that drifts slightly from Henry's established journal voice.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **5/5** — Clear, logical progression of a labor activity with appropriate narrative consequences for slacking off.
- **`epistemic_hygiene`**: **5/5** — No information leaks; Henry asks natural, practical questions to learn about the vineyard and his tasks.
- **`voice_fluency`**: **4/5** — Jerome and Henry sound fantastic. The score is slightly docked for the quest description's poetic drift ('drink of kings') and the misplaced failure log.
- **`period_bible_fit`**: **5/5** — Excellent references to monastery cellars, biblical stories, and the harsh realities of vineyard labor.
- **`fun_and_engagement`**: **4/5** — A standard labor activity elevated by highly entertaining NPC characterization and Henry's dry reactions.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[polish/voice_fluency]** `npc_quest_text.description`: The description drifts from Henry's standard journal voice. It lacks the giver/location template and uses overly poetic phrasing ('explore the places where the drink of kings is born').
- **[polish/voice_fluency]** `npc_quest_lines.dialog.nabo_naborar_v_to_si_rekn_wtl2`: The phrase 'I'll tell you tomorrow' is an awkward translation that contradicts the immediate instruction to go speak to Jerome.
- **[polish/voice_fluency]** `npc_quest_lines.dialog.spra_spravce_v_ze_se_nase_EjtU`: Jerome uses a double comparative ('more nobler'), which slightly undermines his eloquent persona.
