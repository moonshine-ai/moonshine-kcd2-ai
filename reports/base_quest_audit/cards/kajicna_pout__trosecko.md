# Pilgrimage (`kajicna_pout__trosecko`) — Base Game `Activity`

- **Level**: `trosecko` | **Normalized Score**: **64.8 / 100** | **Strict Moonshine Score**: **64.0 / 100**
- **Dialogs**: `1` interactive `<FaderDialog>`, `1` world `<Dialog>` barks | **Silent Camera Cuts**: `1` | **Parentheticals**: `13`

## Executive Summary
The quest is a straightforward penitential pilgrimage activity from the base game. The dialogue, mechanics, and historical grounding (conciliation crosses as penance) are highly authentic and function smoothly. However, the `log_completed` entry is a severe copy-paste error from an entirely different pilgrimage quest, referencing a different location and backstory, which completely breaks narrative and epistemic continuity.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **2/5** — The narrative premise holds together in dialogue, but the completed journal log shatters it by documenting an entirely different quest.
- **`epistemic_hygiene`**: **2/5** — The completed log contains unearned player knowledge ('I know it wasn't suicide') that belongs to a different story, violating epistemic constraints.
- **`voice_fluency`**: **4/5** — The priest's formal clerical tone and Henry's recitation of the Pater Noster are well-written and period-appropriate.
- **`period_bible_fit`**: **5/5** — Flawless integration of 1403 Bohemian religious life, specifically the use of conciliation crosses for public penance.
- **`fun_and_engagement`**: **3/5** — A basic walk-and-interact activity that serves its mechanical purpose without needing complex stakes or twists.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[major/epistemic]** `npc_quest_text.log_completed`: The completed journal log abruptly refers to a completely different location ('above the rock near Troskowitz' instead of 'outside Slatego') and backstory ('a suicide' instead of 'a wrongfully convicted man'), creating a massive continuity and epistemic breach.
