# Wine, Women and Blood (`fightClubZelejov`) — Base Game `Activity`

- **Level**: `trosecko` | **Normalized Score**: **83.3 / 100** | **Strict Moonshine Score**: **45.0 / 100**
- **Dialogs**: `13` interactive `<FaderDialog>`, `13` world `<Dialog>` barks | **Silent Camera Cuts**: `7` | **Parentheticals**: `231`

## Executive Summary
An excellent fight club activity quest with strong character subplots. The core narrative successfully integrates domestic drama (Fiala and Dorothy) and morality (Bretislav and Anna) into a repeatable arena structure. The dialogue is full of natural personality, authentic code-switching for the German wandering musician Johan, and systemic awareness (such as bespoke reactions if the player pickpockets the bet money before the fight). The only significant issues are a naming inconsistency (Bretislav vs. Bohunek) and a potential epistemic leak regarding Anna's bruises.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **5/5** — Strong domestic and moral subplots wrapped cleanly around a mechanical combat activity.
- **`epistemic_hygiene`**: **4/5** — Excellent use of systemic fallback lines for stolen bet money. Henry's knowledge of Anna's bruises feels abrupt if not strictly gated.
- **`voice_fluency`**: **5/5** — Superb KCD tone. Fiala's 'pitchfork and the arse of one uppity customer' and Johan's German code-switching are gold-standard.
- **`period_bible_fit`**: **5/5** — Grounded stakes, believable village gossip, earthy dialogue, and believable motivations for why each man fights.
- **`fun_and_engagement`**: **5/5** — Turns generic brawling into a memorable interaction where Henry can enact vigilante justice for a local girl or bond with an old barber.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[minor/narrative_sense]** `npc_quest_lines.npc_quest_lines`: The Innkeeper refers to the fighter as 'Bohunek', but the NPC's actual UI name and English soul translation is 'Bretislav'.
- **[minor/narrative_sense]** `npc_quest_lines.npc_quest_text`: The giver-dead log refers to the fighter as 'Bohunek', mismatching the soul name 'Bretislav'.
- **[polish/voice_fluency]** `npc_quest_lines.npc_quest_lines`: Henry calls him 'your husband. Fiala' which is structurally awkward; combining the sentence flows much better as a single natural thought.
- **[major/epistemic]** `npc_quest_lines.npc_quest_lines`: Henry confronts Bretislav about giving Anna bruises ('Anna told me a different story'). If this branch is unconditionally available without Henry first meeting and speaking to Anna to learn this fact, it is an epistemic breach.
