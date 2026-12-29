# Mark of the Brotherhood (`symbolSermirny`) — Base Game `Micro`

- **Level**: `kutnohorsko` | **Normalized Score**: **96.0 / 100** | **Strict Moonshine Score**: **93.5 / 100**
- **Dialogs**: `7` interactive `<FaderDialog>`, `9` world `<Dialog>` barks | **Silent Camera Cuts**: `4` | **Parentheticals**: `65`

## Executive Summary
This is a shipped base-game micro quest that perfectly exemplifies the KCD2 narrative bible. The stakes are delightfully petty (a spitefully broken guild sword), the solution leans on Henry's specific background as a blacksmith, and the dialogue features excellent voice fluency, including Menhard's German code-switching and Jimram's gruff Kuttenberger deflections.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **5/5** — The plot flows logically with a great twist (the rubbish heap lie) and a highly satisfying, lore-friendly resolution (welding the broken sword).
- **`epistemic_hygiene`**: **5/5** — Henry's dialogue branches perfectly account for whether he already has the sword, whether he fought Jimram, or whether he was tricked.
- **`voice_fluency`**: **5/5** — Menhard's German code-switching is authentic, Jimram is appropriately coarse, and Henry's dry responses ('I would') and blacksmithing expertise are spot-on.
- **`period_bible_fit`**: **5/5** — Flawless integration of Kuttenberg's Czech/German cultural friction, local landmarks (Ruthard's), and grounded, mundane stakes.
- **`fun_and_engagement`**: **5/5** — The petty spite of breaking the sword in half so they wouldn't argue over it is a fantastic, humorous character beat that makes the quest highly memorable.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[polish/voice_fluency]** `npc_quest_lines.dialog.uvod_menhart_z_dekuju_ti__uswQ`: The word 'immerwere' appears to be a typo in the English translation for the German 'immerdar' (always/forever) or 'immerfort'.
- **[minor/narrative_sense]** `npc_quest_lines.dialog.unknown`: An aside 'Fuck, I killed him!' appears at the end of the canonical hand-in path in the extraction. If this triggers during the peaceful hand-in, it is a bug. It may be an orphaned node for a murder branch, or a mistranslation of 'I destroyed it' (referring to the sword, as 'meč' is masculine in Czech).
