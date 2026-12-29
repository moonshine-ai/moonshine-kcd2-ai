# Last Will (`proMistraZavet`) — Base Game `Micro`

- **Level**: `kutnohorsko` | **Normalized Score**: **75.2 / 100** | **Strict Moonshine Score**: **52.2 / 100**
- **Dialogs**: `11` interactive `<FaderDialog>`, `19` world `<Dialog>` barks | **Silent Camera Cuts**: `16` | **Parentheticals**: `60`

## Executive Summary
The quest 'Last Will' is a solid, grounded Micro quest involving a dispute over a tavern bet, settled by an illicit duel. The premise has good 1403 flavor and offers a classic KCD2 'double-cross or throw the match' mechanic. However, there is a major narrative blocker: the single `log_completed` journal entry does not account for Henry actually winning the duel for the widow, and there is a location contradiction between the questgiver's directions (Town Hall) and the journal (cobbler's workshop).

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **3/5** — The branching structure (throw vs win) is great, but the journal uses a single `log_completed` that only makes sense if Henry threw the fight and talked to Radmil, completely breaking immersion if he fought for Gerda.
- **`epistemic_hygiene`**: **4/5** — A contradiction exists between Gerda sending Henry to the 'Town Hall' while the journal sends him to the 'cobbler's workshop'. Also, the Arbiter knows Henry's name without an introduction.
- **`voice_fluency`**: **4/5** — Mostly very strong, dry KCD2 voice. A few minor slips like 'ein Frau' in German code-switching, and an awkwardly phrased readiness check from the widow.
- **`period_bible_fit`**: **4/5** — The premise of a will mandating a duel for a tavern bet is legally absurd for 1403, but the quest treats it as a banned, secret affair, which fits the 'mundane truth/stubborn belief' vibe. Giver-dead log misses the gallows humor requirement.
- **`fun_and_engagement`**: **5/5** — Excellent setup with real stakes for both sides (widow's poverty vs Radmil's guild fees) and a fun betrayal mechanic.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[major/epistemic]** `dialog.popr_vdova_z_k_bez_se_s_t_PZ5R`: Gerda tells Henry to find Radmil 'in the Town Hall', but the journal (P1.12) correctly notes he is an apprentice and sends Henry to 'the cobbler's workshop'.
- **[minor/epistemic]** `dialog.popr_henry_ahoj_posila_me_g5xT`: Henry never introduces himself to Gerda (or Radmil), yet the Arbiter knows his name during the duel instructions (P1.55, P1.68).
- **[minor/voice_fluency]** `dialog.podr_vdova_z_k_mel_by_ses_cWjH`: When Henry says 'We can leave right away', Gerda's response ('You should get yourself together a bit!') sounds like she is rejecting his readiness or telling him to recover.
- **[polish/voice_fluency]** `dialog.zada_menhart_z_nedavno_tu_KqeO`: Menhard's German code-switching has grammatical errors ('ein Frau', 'ein bischen').
- **[polish/voice_fluency]** `dialog.zada_menhart_z_hleda_bojo_sj4x`: Spelling error in German ('für ein Duel').
- **[polish/bible_period]** `dialog.zave_vdova_z_k_kdybys_nek_Yd56`: 'Tarmark tavern' is likely a typo for Tandermark or an odd translation. It should just be a generic tavern reference to fit standard Kuttenberg lore if the specific name is ambiguous.
- **[major/narrative_sense]** `npc_quest_text.log_completed`: The quest uses a single completed log ('I talked to Radmil about how the duel turned out') which makes no sense if Henry fought for Gerda, won, and got his reward from her.
