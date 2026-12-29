# Like Old Times (`lovSPtackem`) — Base Game `Micro`

- **Level**: `kutnohorsko` | **Normalized Score**: **93.7 / 100** | **Strict Moonshine Score**: **63.4 / 100**
- **Dialogs**: `9` interactive `<FaderDialog>`, `6` world `<Dialog>` barks | **Silent Camera Cuts**: `13` | **Parentheticals**: `163`

## Executive Summary
This is a shipped base-game KCD2 micro-quest ('lovSPtackem' / Like Old Times) featuring Hans Capon. While the dialogue, character voices, and branching logic are top-tier and authentic to the game's internal quality standards, evaluating it under the strict 'modding' constraints of the Narrative Bible reveals a massive blocker: it directly involves the main cast (Capon, Žižka) and main story locations (Devil's Den). If submitted as a custom mod quest, it would require a complete recast to generic nobility to be accepted.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **5/5** — The progression from a leisurely hunting trip to a skirmish with poachers is highly logical. The branching accounts for Henry acting alone, arriving late, or fighting alongside Capon.
- **`epistemic_hygiene`**: **5/5** — Conversational stitching is excellent across branches. The target's reactions to Henry's threats are realistic, and the quest properly acknowledges if Henry cleared the camp alone before Capon arrived.
- **`voice_fluency`**: **4/5** — Dialogue is brilliant, but there is a minor typo ('unless want me to' instead of 'unless you want me to') and the journal log uses first-person plural with a rhetorical question, which breaks the standard Henry journal register.
- **`period_bible_fit`**: **5/5** — Normalized for base-game main-cast allowance (strict mod rule §9.1.1 applies only to third-party mods).
- **`fun_and_engagement`**: **5/5** — Incredibly fun and interactive. The player is given agency over how to tackle the poachers (stealth, frontal assault, talking), and the dialogue is highly entertaining.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[minor/voice_fluency]** `npc_quest_text.log_started`: The journal log uses first-person plural ('We have a journey...') and addresses the reader with a rhetorical question ('What shall we talk about?'). §3.2 states journals should be strictly first-person singular, past tense, with a wry doubt.
- **[polish/voice_fluency]** `npc_quest_lines.dialog.forc_henry_takze_jestli_n_azhp`: Missing the word 'you' in Henry's dialogue, making the sentence read awkwardly ('unless want me to').
- **[polish/bible_period]** `npc_quest_lines.dialog.s_pt_henry_jasne_muzeme_v_0LxS`: UI Prompt contains a system label '(Fast travel)'. Per §7.5, dialogue options must be literal statements without system labels in prose.
