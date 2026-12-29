# Something rotten... (`taborCertovka`) — Base Game `Micro`

- **Level**: `kutnohorsko` | **Normalized Score**: **86.5 / 100** | **Strict Moonshine Score**: **83.0 / 100**
- **Dialogs**: `4` interactive `<FaderDialog>`, `0` world `<Dialog>` barks | **Silent Camera Cuts**: `12` | **Parentheticals**: `106`

## Executive Summary
The quest 'Something rotten...' (taborCertovka) is an excellent, shipped KCD2 base-game micro-quest that perfectly captures the tone and branching mechanics of the game. It features earthy dialogue, a highly reactive narrative where Henry can lie about killing the bandit leader (which results in the quest giver getting brutally beaten up later), and an option to prank the superstitious innkeeper. The minor flaws identified are an empty giver-dead log, a slightly generic completed log, and one completion branch where the innkeeper inexplicably forgets he explicitly asked for physical proof.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **4/5** — Strong branching logic and off-screen consequences for lying, though Grunta forgets to ask for proof on one completion branch despite explicitly demanding it in the offer.
- **`epistemic_hygiene`**: **4/5** — Nearly flawless, except Henry's opener assumes knowledge of the bandit trouble without any on-screen context.
- **`voice_fluency`**: **5/5** — Outstanding. The dialogue is full of KCD's signature earthy insults ('beggar's ball sack') and Henry's wry tone.
- **`period_bible_fit`**: **5/5** — Perfectly captures 1403 Bohemia, with rural superstition played for laughs, grounded stakes, and a great meta-joke about KCD1's bandit ears.
- **`fun_and_engagement`**: **5/5** — Highly engaging. The ability to steal the hat to lie, only for the bandit to return and beat up the giver, is a brilliant consequence.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[minor/epistemic]** `dialog.zada_henry_jeste_k_tomu_t_y1UZ`: Henry opens the quest offer dialogue by asking 'Anything new with those bandits? Do they still come in and give you trouble?' There is no visible prior context for how Henry knows Grunta is having bandit trouble, making him sound slightly psychic.
- **[polish/voice_fluency]** `npc_quest_text.log_completed`: The completed journal log ('The innkeeper looked satisfied, which means my work is done.') is a bit brief and generic compared to the standard KCD2 style, which usually recaps the action slightly.
- **[major/narrative_sense]** `dialog.odev_henry_tak_jsem_byl_j_VEwn`: Grunta explicitly asks for proof that Eggman is dead ('bring me some proof'). However, on the completion branch where Henry doesn't bring the hat (P1.02-P1.07), Henry simply says 'It's taken care of' and Grunta immediately pays him without asking for or receiving the requested proof.
