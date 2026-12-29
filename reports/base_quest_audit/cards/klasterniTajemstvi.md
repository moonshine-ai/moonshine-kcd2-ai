# In Vino Veritas (`klasterniTajemstvi`) — Base Game `Side`

- **Level**: `kutnohorsko` | **Normalized Score**: **80.9 / 100** | **Strict Moonshine Score**: **65.9 / 100**
- **Dialogs**: `11` interactive `<FaderDialog>`, `7` world `<Dialog>` barks | **Silent Camera Cuts**: `11` | **Parentheticals**: `174`

## Executive Summary
The quest is a shipped KCD2 base-game side quest ('In Vino Veritas') with a strong domestic premise (a rival vineyard owner trying to discover a monastery's winemaking secret). The dialogue is wry, class-appropriate, and features excellent branching—such as posing as a wine expert, dealing with a bodyguard, and bluffing as a tax collector. However, the Skald export reveals a miscast GIVER role in the metadata, a misplaced failure log erroneously pasted into the `log_giver_dead` field, and a few minor issues with modern phrasing and journal sequence.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **4/5** — Strong multi-step investigation with a satisfying mundane revelation (sulphur). However, the text for the giver's death log is incorrectly populated with text from the failure state.
- **`epistemic_hygiene`**: **4/5** — Overall solid. Henry knows Havel's name because Casper previously told him. However, the initial journal log skips the objective to get the wine book from Adleta.
- **`voice_fluency`**: **4/5** — Excellent character voices. The pompous innkeeper and the wry Henry are great. One minor modern slip ('The German states, basically.').
- **`period_bible_fit`**: **5/5** — Perfect fit. Wine rivalry, domestic stakes, sulfur barrel smoking as a mundane 'secret', and grounded dialogue.
- **`fun_and_engagement`**: **5/5** — High player agency with various skill checks (poetry, swordsmith bluff, tax collector bluff) and a humorous, memorable premise.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[minor/epistemic]** `npc_quest_text.log_started`: The starting log completely skips Casper's instruction to go get the wine book from Adleta, pointing Henry straight to Havel.
