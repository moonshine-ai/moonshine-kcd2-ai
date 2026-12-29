# Divine Messenger (`bohutovaVlozka`) — Base Game `Main`

- **Level**: `trosecko` | **Normalized Score**: **95.6 / 100** | **Strict Moonshine Score**: **74.3 / 100**
- **Dialogs**: `22` interactive `<FaderDialog>`, `43` world `<Dialog>` barks | **Silent Camera Cuts**: `25` | **Parentheticals**: `462`

## Executive Summary
This is a shipped base-game main quest sequence (`bohutovaVlozka`) featuring Father Godwin ('Bohuta Player') tracking down Henry and Lord Capon, ultimately meeting Jan Žižka and Erik. The dialogue, branching, and historical texture are masterful and perfectly executed. However, as it involves the core named cast and the main storyline, it technically violates the modding constraints for standalone side quests.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **5/5** — The sequence logically bridges the investigation of the massacre to the encounter with the mercenary leaders, with perfect causal links and character motivations.
- **`epistemic_hygiene`**: **5/5** — Information is strictly gated by player inquiry. Godwin can bluff his way through encounters, and NPCs react realistically to what they are told without any premature knowledge leaks.
- **`voice_fluency`**: **5/5** — Godwin's voice is impeccable—blending ecclesiastical Latin with worldly cynicism and profanity. Erik and Žižka sound exactly as rugged and pragmatic as expected.
- **`period_bible_fit`**: **5/5** — Normalized for base-game main-cast allowance (strict mod rule §9.1.1 applies only to third-party mods).
- **`fun_and_engagement`**: **5/5** — High-stakes dialogue, excellent wit, and the thrill of playing as Godwin interacting with legendary historical/canonical figures make this extremely engaging.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[minor/epistemic]** `npc_quest_lines.hail`: The line 'If I help him, he'll release Henry.' is assigned as an NPC hail to 'Bohuta Nemuze Z Mapy', but it reads like an internal player thought or objective. Having an NPC shout this aloud is contextually awkward.
