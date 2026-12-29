# The Voivode's Curse (`vajdovaKletba`) — Base Game `Micro`

- **Level**: `trosecko` | **Normalized Score**: **54.5 / 100** | **Strict Moonshine Score**: **54.5 / 100**
- **Dialogs**: `3` interactive `<FaderDialog>`, `0` world `<Dialog>` barks | **Silent Camera Cuts**: `4` | **Parentheticals**: `105`

## Executive Summary
An atmospherically rich but fundamentally flawed micro-quest. While the depiction of Nomad camp superstitions and Aranka's voice are gold-standard, the quest is a hard blocker due to its central premise: it forces Henry to deliberately murder a dog (or lie about it) for a blood ritual. This violates the Mod Bible's zero-tolerance ban on animal cruelty and breaks Henry's established characterization. Furthermore, a confusingly translated joke at hand-in makes it sound like the Voivode died offscreen, and the 'lie' path is missing its corresponding journal state.

## Rubric Breakdown (`1–5`)
- **`narrative_sense`**: **3/5** — The plot logic is sound, but the hand-in joke translation is very confusing, and the quest title is overly literal.
- **`epistemic_hygiene`**: **4/5** — Generally solid conversational flow, though Henry fails to react to Aranka's line that implies the Voivode might be dead, and Aranka blindly accepts the bloodless sabre if Henry lies.
- **`voice_fluency`**: **3/5** — Aranka's voice is fantastic, but Henry casually suggesting to kill a dog ('Well, so how about dog's blood?') is wildly out of character.
- **`period_bible_fit`**: **1/5** — Hard fail on the zero-tolerance animal cruelty rule. The quest requires the deliberate killing of a dog as a central objective.
- **`fun_and_engagement`**: **4/5** — The fake blessing and the superstition are highly engaging and fun, provided the player isn't alienated by the dog-killing premise.

## Issues Flagged by Moonshine Auditor on Base-Game Script
- **[major/narrative_sense]** `npc_quest_text.log_completed_lied`: The quest mechanically allows Henry to lie about killing the dog (P4), but lacks the mandatory custom journal log (`log_completed_lied`) where Henry wryly justifies his deception without remorse.
- **[minor/voice_fluency]** `dialog.odev_jolanda_chudak_vajda_TyLh`: Aranka's remark 'Too bad it can't protect the Voivode anymore' is meant to be a wry joke about the dead guard dog, but the ambiguous phrasing makes it sound like the Voivode himself died offscreen, making Henry's lack of reaction jarring.
- **[polish/narrative_sense]** `npc_quest_text.title`: The title 'The Voivode's Curse' is a literal description of the task. The Bible requires titles to be an idiom, proverb, or sideways comment.
- **[blocker/bible_period]** `npc_quest_text.dialogue`: Henry casually suggests killing a dog, and Aranka tasks him with it. This violates the Bible's zero-tolerance ban on animal cruelty ('nobody hurts one on purpose') and contradicts Henry's established 'soft on animals' character trait.
