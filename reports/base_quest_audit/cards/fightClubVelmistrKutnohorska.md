# Nail in the Coffin (`fightClubVelmistrKutnohorska`) — Base Game `Activity`

- **Level**: `kutnohorsko` | **Normalized Score**: **91.0 / 100** | **Strict Moonshine Score**: **85.0 / 100**
- **Dialogs**: `2` interactive `<FaderDialog>`, `1` world `<Dialog>` barks | **Silent Camera Cuts**: `3` | **Parentheticals**: `68`

## Executive Summary
A well-executed base-game fight club activity. The dialogue is grounded and perfectly captures the KCD2 tone, turning a rumor about a cemetery 'ghost' into a tough, pragmatic gravedigger who beats up trespassers. The only notable flaw in the metadata is a field mapping issue where the 'fight lost' journal text was placed into the `log_giver_dead` field.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **4/5** — The narrative logic is flawless, but the score is slightly docked due to the 'lost fight' text being incorrectly mapped to the giver-dead journal log field.
- **`epistemic_hygiene`**: **5/5** — Dialogue stitching is excellent. Henry introduces himself naturally when asked, and the conversation branches cleanly without assuming skipped information.
- **`voice_fluency`**: **5/5** — Henry and Frantishek have excellent, wry voices. Lines like 'And you can at least say you escaped the gravedigger!' perfectly encapsulate the game's tone.
- **`period_bible_fit`**: **5/5** — Brilliant subversion of the 'haunted cemetery' trope into a grounded reality of a gravedigger dealing with grave robbers and unruly youths. Fits the 1403 Bohemia setting perfectly.
- **`fun_and_engagement`**: **4/5** — A straightforward but highly flavorful fight club activity. The characterization makes a simple fistfight feel integrated into the living world.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[polish/voice_fluency]** `npc_quest_text.description`: The quest description is missing a terminal period.
