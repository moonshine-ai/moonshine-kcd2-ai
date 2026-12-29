# At the blacksmith's (`naKovarne`) — Base Game `Micro`

- **Level**: `kutnohorsko` | **Normalized Score**: **70.9 / 100** | **Strict Moonshine Score**: **67.4 / 100**
- **Dialogs**: `4` interactive `<FaderDialog>`, `6` world `<Dialog>` barks | **Silent Camera Cuts**: `4` | **Parentheticals**: `36`

## Executive Summary
The quest 'naKovarne' is a clever, highly engaging micro-quest with an excellent twist: it pivots from a mundane favor (pulling a tooth) into a confrontation with a cowardly mercenary who abandoned a village. The phonetic 'toothache' dialogue is brilliant and perfectly matches the KCD2 idiom. However, the current build suffers from a completely mismatched, broken quest description, an empty giver-dead log, and a continuity flaw where Benesh can use his swollen-mouth dialogue after the tooth has already been pulled.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **3/5** — The core plot is fantastic, but the quest description is completely broken (describing a totally different story about Henry being threatened to do blacksmithing), and there is a glaring flow issue where exiting the dialogue abruptly triggers the tooth-pulling completion.
- **`epistemic_hygiene`**: **4/5** — Mostly solid. Henry's accusation about Benesh returning to 'steal from the corpses' is slightly sudden without explicit setup, though it can be inferred contextually if they are standing in the ruins of Mezholezy.
- **`voice_fluency`**: **4/5** — The phonetic toothache dialogue is absolute gold ('Hen hull i' ouw ahredy!'). However, the lack of a Giver-Dead log and one stiff line from Henry ('I will not permit that!') pull the score down slightly.
- **`period_bible_fit`**: **5/5** — Perfect adherence to 1403 Bohemia. Combines mundane medieval dentistry with a grounded, street-level war consequence.
- **`fun_and_engagement`**: **5/5** — Starts as a funny, small domestic favor and escalates into a genuine moral confrontation with a combat payoff. Highly engaging.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[blocker/narrative_sense]** `npc_quest_text.description`: The quest description reads like a totally different quest ('A group of Mesoles bandits has threatened to kill me if I don't do some blacksmithing for them.'). It completely misrepresents the actual story, which is about Henry pulling a mercenary's tooth.
- **[minor/voice_fluency]** `dialog.jind_henry_nejdriv_klidne_B7k2`: Henry says 'I will not permit that!' which is overly formal and stiff for his character. The accusation of stealing from corpses is also slightly sudden without visual setup.
- **[major/narrative_sense]** `dialog.bene_henry_rekni_mi_neco__WrIG`: The hub question 'Tell me something about yourself' causes Benesh to reply in his swollen toothache voice ('Whaah? I cah ehen speah prohly!'). If the player asks this AFTER pulling the tooth, Benesh reverts to a swollen mouth despite speaking perfectly clear English during the hand-in.
- **[major/narrative_sense]** `npc_quest_lines.tasks__benes__zadani`: In Path 1, Henry selects 'I'll have to come back' and leaves to prepare, but the sequence immediately jumps to P1.15 where Benesh cheers that the tooth is out ('Mary Mother of God it's out!'). There is a missing action or flow bug connecting the exit node to the completion node.
