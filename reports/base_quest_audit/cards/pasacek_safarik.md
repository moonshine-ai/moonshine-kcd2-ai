# Carrot on a Stick (`pasacek_safarik`) — Base Game `Micro`

- **Level**: `trosecko` | **Normalized Score**: **61.7 / 100** | **Strict Moonshine Score**: **52.6 / 100**
- **Dialogs**: `2` interactive `<FaderDialog>`, `2` world `<Dialog>` barks | **Silent Camera Cuts**: `3` | **Parentheticals**: `16`

## Executive Summary
The quest presents a grounded, period-appropriate premise—finding a lost ram using a carrot as bait—but suffers from severe technical and script implementation errors. A human male townsperson is cast as the ram ('Beran Ignac'), leading to absurd gameplay. Furthermore, the hand-in dialogue contains a speaker assignment error (the giver psychically knows the ram is dead before Henry speaks) and a logical contradiction where the 'success' journal log fires after the 'ram is dead' dialogue branch.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **2/5** — The core story is fine, but the script linkage between the dialog and journal completely breaks causal logic (logging a successful rescue after reporting the ram's death).
- **`epistemic_hygiene`**: **2/5** — The giver miraculously knows the ram is dead in P1.23 before Henry has a chance to report it, violating epistemic strictness.
- **`voice_fluency`**: **4/5** — Dialogue is mostly solid and fits the class, though Henry's 'Now what does that remind me of?' feels slightly anachronistic or like a fourth-wall wink.
- **`period_bible_fit`**: **5/5** — Wolves, lost sheep, carrots, and groschen rewards are perfect for the setting's texture.
- **`fun_and_engagement`**: **3/5** — Luring an animal with a carrot is a fun, lightweight mechanic, but it is heavily undermined by the technical bugs and broken hand-in flow.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[major/epistemic]** `npc_quest_lines.dialog.odev_lov_vlku__ale_berane_37Oz`: Lov Vlku Pastevec C says 'But the ram is dead' before Henry has reported it. This line should belong to Henry as he delivers the bad news.
- **[polish/voice_fluency]** `npc_quest_lines.dialog.zada_henry_to_mi_neco_pri_eshc`: Henry's remark 'Now what does that remind me of?' feels like a fourth-wall wink to the 'carrot on a stick' trope. A more grounded, practical response fits his character better.
- **[major/narrative_sense]** `npc_quest_text.log_completed`: The dialogue played is the 'ram is dead/wolves' branch, but the emitted journal log is `quest.log_completed` claiming 'I led the ram back to the pen'. The failure branch should emit a different journal log reflecting the death.
