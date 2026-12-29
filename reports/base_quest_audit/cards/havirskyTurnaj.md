# Popinjay Shoot (`havirskyTurnaj`) — Base Game `Micro`

- **Level**: `kutnohorsko` | **Normalized Score**: **64.0 / 100** | **Strict Moonshine Score**: **63.3 / 100**
- **Dialogs**: `3` interactive `<FaderDialog>`, `1` world `<Dialog>` barks | **Silent Camera Cuts**: `0` | **Parentheticals**: `57`

## Executive Summary
The quest is a charming, highly authentic micro-quest that perfectly captures the local flavor of Kuttenberg's miners with excellent dialect and a fun minigame premise. However, there are significant gating and logic issues: Henry can speak to the archery master about participating before Vlach has even asked him, the post-match dialogue for losing can trigger inappropriately, and the journal log incorrectly states Henry won the competition even on the branch where he loses.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **3/5** — The core story is great, but the journal contradiction (claiming victory after a loss) and post-match dialogue triggering after refusal hurt the narrative logic.
- **`epistemic_hygiene`**: **2/5** — Major sequence breaks: Henry can tell Holec he is shooting for the Striped Tonies before Vlach has even asked him to step in.
- **`voice_fluency`**: **5/5** — Flawless Geordie miner dialect for Vlach ('kiddar', 'hubble-shoo', 'yackers', 'bisen') that perfectly matches KCD2's localization for Kuttenberg miners.
- **`period_bible_fit`**: **5/5** — Excellent use of period guild rivalries, popinjay shooting, and light crossbows.
- **`fun_and_engagement`**: **4/5** — A fun minigame setup with a humorous backstory and good stakes.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[major/epistemic]** `dialog.zada_henry_zdarec_qlxq`: Henry can tell Holec he is shooting for the Striped Tonies, and Holec replies that Vlach told him Anton is out, BEFORE Henry has spoken to Vlach or learned about Anton's injury. This dialogue must be gated behind Henry accepting Vlach's request.
- **[major/narrative_sense]** `dialog.vlac_henry_hele_vlachu_ne_eMgS`: The post-match dialogue for Henry losing the competition can trigger even if Henry explicitly refused to participate (P1.34). Henry defends his poor shooting ('If Anton hadn't fucked up...') despite never entering the match.
- **[major/narrative_sense]** `quest.log_completed`: The `quest.log_completed` journal entry ('I won the popinjay competition...') is triggered even on the branch where Henry loses the tournament (P1.40 - P1.48). This creates a direct contradiction in the log.
