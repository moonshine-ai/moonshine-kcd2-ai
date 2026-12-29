# The German's Treasure (`nemcuvPoklad`) — Base Game `Micro`

- **Level**: `kutnohorsko` | **Normalized Score**: **87.6 / 100** | **Strict Moonshine Score**: **78.6 / 100**
- **Dialogs**: `4` interactive `<FaderDialog>`, `3` world `<Dialog>` barks | **Silent Camera Cuts**: `8` | **Parentheticals**: `71`

## Executive Summary
A dark, grounded micro-quest where Henry is hired by the Guild to steal a German innkeeper's 'bandit treasure', only to discover the man's tragic secret: a bloody wedding dress. The German code-switching and moral ambiguity are excellent. However, the quest suffers from a missing giver-dead log and a major copy-paste error in the completed log that mentions a 'stolen statuette' instead of the dress.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **4/5** — The twist is fantastic, but the completed log completely breaks coherence by mentioning a 'stolen statuette' instead of the wedding dress.
- **`epistemic_hygiene`**: **5/5** — Information flows logically. Henry only learns about the dress by finding it, and the password system works well.
- **`voice_fluency`**: **4/5** — Beikovetz's German code-switching is superb. A few of Henry's lines and the quest description are slightly stiff or meta.
- **`period_bible_fit`**: **5/5** — Excellent use of street-level politics, moral latitude (Henry just sells the tragic dress for coin), and period-appropriate dialogue.
- **`fun_and_engagement`**: **5/5** — The environmental storytelling twist (expecting treasure, finding a bloody memento of a dead wife) is top-tier KCD quest design.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[major/narrative_sense]** `npc_quest_text.log_completed`: The completed log mentions getting a 'stolen statuette' back, which is a copy-paste error. Henry actually finds a bloody wedding dress and sells it.
- **[polish/voice_fluency]** `npc_quest_text.description`: The description is written from a meta/omniscient perspective rather than Henry's first-person, past-tense journal voice.
- **[polish/voice_fluency]** `npc_quest_lines.zada_henry_klidne_pokracu_LDXa`: 'By all means continue, I'll do it.' is a stiff and unnatural translation for Henry.
