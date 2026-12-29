# Till Death Do Us Part (`c25f8b641a23`) — Score: **52.3 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Till Death Do Us Part* (`two-margarethas`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`10/13` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The emotional core of this bigamy/refugee story translates well to the engine, offering a strong 'lesser evil' dilemma. However, the scene suffers from severe epistemic leaks (Henry referencing a fire and a second household he was never told about) and a major casting clash, where the destitute refugee giver is dressed as a noblewoman and spends her day dicing. Furthermore, the source story's financial bribe to lie was dropped, which flattens the moral choice, and the dialogue's reward promises a silver clasp while the engine grants a phantom shop discount.

**Player Experience:** Players will initially be drawn in by Marika's tragic situation, but immersion shatters immediately when they see her wearing an 800g noble gown while claiming to be starving. During the quest, if the player chooses the lie path without opening the letter, Henry magically knows to mention a fire. At hand-in, the promised 'silver clasp' reward vanishes into a meaningless shop discount UI prompt.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **18.4** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.7** | 20.0 |
| **Overall Quality Score** | **52.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The plot logic holds, but the reward mechanic completely misaligns with the narrative promise, and the removal of the bribe weakens the motive for the rogue branch. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Major leaks on two paths: Henry knows about a 'fire' on the unread lie branch, and knows about 'another household' at hand-in despite Alan never mentioning Adleta. |
| **Voice & Journal Fluency** | **4 / 5** | Voices are grounded, dry, and accurate to class. Alan's gruff panic and Marika's pious desperation are well-written. The Giver-Dead log is perfectly calibrated. |
| **1403 Bohemia & Bible Fit** | **3 / 5** | Generally strong, but directing the player past an 'apothecary' in a tiny farming hamlet like Pschitoky (Přítoky) breaks the settlement scale of 1403 Bohemia. |
| **Fun, Stakes & Agency** | **3 / 5** | The stakes are genuinely heartbreaking and the player has a meaningful choice to make at the end, though the lack of the second wife (mentioned in feasibility notes) makes the confrontation slightly less dynamic. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Till Death Do Us Part*) | **`PARTIAL_DRIFT`** | The quest successfully adapts the human tragedy of the bigamous brewer/farmer, but drops the crucial mechanical element from 'generated-stories.md': the husband is supposed to pay Henry to lie ('He'll pay for it'). By making the lie a free demand, the quest loses the classic 'conscience vs. coin' tension. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The bigamy premise draws heavily from authentic 1379-1382 visitation records (Swacho the brewer and Pesko the herdsman) and grounds the separation perfectly in the 1397 Cuman/Hungarian raids in the region. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `deliver` of a custom letter to the brewer, then a return with tell / lie; the second wife is a third talkable soul who needs a few lines. Paying for the lie is the existing money transfer. Nobody's routine changes; the marriage that breaks or doesn't lives in the cards.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Visitation 1379–82 (#773)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Brandýs nad Labem (Brandiss / Mikow sub Melniko)): Jaxo reports that his parishioner Swacho the brewer has been bigamously married to a woman in Brandýs for twelve years while his legitimate wife lives near Mělník. Both wives are named Margaretha, and Swacho never takes communion.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 243 [Record #773]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=243) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/245.jpg)
  - *Primary Excerpt (trans.):* "Swacho the brewer, his parishioner, having a legitimate wife named Margareta in the village of Mikow below Melnik, married another to himself there in Brandiss, also named Margaretha twelve years ago, concerning which it was also spoken many times in past v..."
- **Visitation 1379–82 (#951)** (*Direct Bohemian Archival Record*, 1379 · Kořice; Kostelec (Korziczan; Kostelecz)): Pesko the herdsman says that fourteen years ago, before he met Wanka, he married a woman named Nedka in Kořice by words of the present, lived with her for half a year, left her, went to Kostelec, and there married Wanka (recorded as Velka) by words of the present.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 279 [Record #951]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=279) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/281.jpg)
  - *Primary Excerpt (trans.):* "Also Pesko, the aforesaid herdsman, says that he before 14 years or so, before he contracted with the said Wanka, had contracted marriage by words of the present with a certain Nedka in Korziczan, with whom he remained half a year, and leaving her went into..."

<details>
<summary>Ready-to-Use Landing Page Citation HTML (<code>kcd2.moonshine.ai</code>)</summary>

```html
  <section class="quest-section" id="historical-sources">
    <div class="wrap">
      <h2>Historical sources &amp; period inspiration</h2>
      <p class="lede">Every story in Talk to Anyone is rooted in surviving fourteenth- and early fifteenth-century Bohemian court books, visitation protocols, theological disputes, or period literature.</p>
      <div class="source-list">
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#773)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Brandýs nad Labem (Brandiss / Mikow sub Melniko)</p>
          <p>Jaxo reports that his parishioner Swacho the brewer has been bigamously married to a woman in Brandýs for twelve years while his legitimate wife lives near Mělník. Both wives are named Margaretha, and Swacho never takes communion.</p>
          <blockquote class="source-quote">&ldquo;Swacho the brewer, his parishioner, having a legitimate wife named Margareta in the village of Mikow below Melnik, married another to himself there in Brandiss, also named Margaretha twelve years ago, concerning which it was also spoken many times in past visitations. And the...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 243 [Record #773].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=243" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/245.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#951)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1379 · Kořice; Kostelec (Korziczan; Kostelecz)</p>
          <p>Pesko the herdsman says that fourteen years ago, before he met Wanka, he married a woman named Nedka in Kořice by words of the present, lived with her for half a year, left her, went to Kostelec, and there married Wanka (recorded as Velka) by words of the present.</p>
          <blockquote class="source-quote">&ldquo;Also Pesko, the aforesaid herdsman, says that he before 14 years or so, before he contracted with the said Wanka, had contracted marriage by words of the present with a certain Nedka in Korziczan, with whom he remained half a year, and leaving her went into Kostelecz and servi...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 279 [Record #951].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=279" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/281.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Marika's physical KCD2 body and daily schedule violently contradict her persona as a destitute refugee sharing a single leaky room. Furthermore, Alan's freeform knowledge leaks his reaction to the letter before Henry even starts the quest.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Marika Bell (`kkut_extras_woman_150`) | townsman | noble (~823g): clothes: Noblewoman's cotehardie; headwear: Simple veil | **`RECAST_NPC`** | Wears a Noblewoman's cotehardie (~823g) and her schedule consists entirely of dicing, drinking, and loitering, which destroys her bio premise of being a poor refugee who mends clothes indoors. |
| **target** | Alan (`kpri_man_21`) | farmer | villager_or_trade (~134g): headwear: Coif, Round cap | **`UPDATE_BIO`** | His knowledge topic 'the_old_debt' (complaining about the letter arriving from Kuttenberg) is completely ungated. |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L05** (reward_world) **`[DECIDED]`** at `npc_quest_lines.reward_class` (reward_class): Marika promises 'my mother's silver clasp', but the engine reward is a standing discount at her shop (which she doesn't have, being a poor lodger).
  - **Option 1:** Change reward_kind to 'item' and assign a silver clasp GUID to reward_class. **(✓ Chosen)**
  - **Option 2:** Rewrite dialogue to offer mending services instead of a clasp, and fix the slate text to remove 'shop'.
- **[MINOR] L06** (narrative_sense) at `npc_quest_lines.hand_read` (npc_quest_lines.hand_read): The source story relies on the husband paying Henry to lie ('He'll pay for it'), creating a moral/money dilemma. Here, Alan just demands the lie for free, stripping the incentive for the rogue path.
  - **Option 1:** Add a bribe line to hand_read ('Take this coin and tell her I died') and set up a Moonshine.PayMoney mechanic for the lie path.
  - **Option 2:** Leave it as a free lie, but rewrite Alan's line so he begs pitifully rather than commanding Henry.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (npc_bio) `[fix:RECAST_NPC]` at `npc_quest_lines.npc_cast` (npc_cast[giver:kkut_extras_woman_150]): Marika is dressed in an 823g Noblewoman's cotehardie and her schedule is set to dice and drink all day, completely ruining her persona as a starving, hardworking refugee.
  - *Recast / Bio Action:* "Recast to kkut_woman_16 (Alice Miller) or kkut_woman_231 (Gerta Vetter) to ensure 'poor' or 'villager' dress_tier and an indoor working routine."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[Alan:the_old_debt].after_quest` (npc_knowledge[Alan:the_old_debt]): Alan's knowledge topic about the letter ruining his life is ungated, meaning players can hear him complain about the letter before Henry even accepts the quest.
  - *Proposed Bio Update:* "c25f8b641a23"
- **[MAJOR] L03** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.lie_soft` (npc_quest_lines.lie_soft): Henry confirms the husband 'perished in the fire' on the lie path, but unless he opened the letter, Henry has never heard of the fire from Marika or Alan during the quest.
  - *Proposed Rewrite:* "I gave him your letter, Marika, though it's another Alan altogether. He had no idea who you were."
- **[MAJOR] L04** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.told` (npc_quest_lines.told): Henry tells Marika that Alan is alive 'with another household'. Alan never mentions his new wife or household to Henry; he only says he isn't going back.
  - *Proposed Rewrite:* "It is your husband, Marika. He is alive in Pschitoky, but he begged me to say he was dead. He refuses to return."
- **[MINOR] L07** (bible_period) `[fix:QUEST_TEXT]` at `npc_quest_lines.agreed` (npc_quest_lines.agreed): Marika directs Henry past an 'apothecary' in Pschitoky. Pschitoky is a tiny farming hamlet that would not host an apothecary.
  - *Proposed Rewrite:* "God bless you. He's in Pschitoky, a short walk to the west from here. Look for the greengrocer's house, past the village well."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Marika Bell"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Alan"]
    Target -- "hand" --> TurnIn["Return to Marika Bell"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Henry magically knows Alan has 'another household' despite Alan only saying he refuses to return. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same epistemic leak regarding the second household. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **MINOR_ISSUES** | Same epistemic leak regarding the second household. |
| `giver_lie_soft` | Lie at Hand-In After Delivering (`lie_soft`) | `lied` | — | **BROKEN** | Severe epistemic leak: Henry tells Marika her husband 'perished in the fire', but Henry has not read the letter and neither character has mentioned a fire aloud. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | The dialogue functions, but the overall quest reward mismatch still technically applies to the scene context. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Marika Bell | `kkut_extras_woman_150` | Kuttenberg | — | — |
| **target** | Alan | `kpri_man_21` | Pritoky | `(2322.4, 1836.7, 131.4)` | `#player:SetWorldPos({x=2322.4, y=1836.7, z=131.4})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Marika Bell):** *"You there, lad... Are you heading west anytime soon? I need a kind soul for an errand."*
2. **Pick Choice:** `"You look like you're in a bad way. Is there something you need?"` → **Henry:** *"You look like you're in a bad way. Is there something you need?"*
3. **Marika Bell:** *"God willing, you can help. I heard my lost husband Alan farms in Pschitoky, though my bad leg won't bear the walk. Put this letter in his hand, and I'll give you my mother's silver clasp, the last good thing I own."*
4. **Pick Choice:** `"What if he isn't your husband?"` → **Henry:** *"What if he isn't your husband?"*
5. **Marika Bell:** *"Then he'll tell you he knows no Marika. But God willing, it's my Alan, and he has been searching for me all this time."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Marika Bell:** *"God bless you. He's in Pschitoky, a short walk to the west from here. Look for the greengrocer's house, just a little ways past the apothecary."*
8. **HUD Objective:** `Deliver Marika's letter to Alan in Pschitoky.`
9. **Journal Entry:** *"Marika Bell gave me a letter for a farmer named Alan in Pschitoky, hoping he's her lost husband. I just have to hand it to him."*
10. **Pick Choice:** `"I have a letter for you, from Marika Bell."` → **Henry:** *"I have a letter for you, from Marika Bell."*
11. **Alan:** *"Marika? What is this nonsense? Give it here."*
12. **Alan:** *"God's nails... no. Listen to me, lad. Tell her I'm dead, tell her anything you want. I'm not going back to Kuttenberg."*
13. **Journal Entry:** *"I handed the letter to Alan. Marika Bell will want to hear it."*
14. **Opening Greeting (Marika Bell):** *"Have you made it out to Pschitoky yet? I won't sleep a wink until I know that letter is safe in Alan's hands."*
15. **Pick Choice:** `"It is your husband, Marika, alive in Pschitoky with another household, though he begged me to say he died."` → **Henry:** *"It is your husband, Marika, alive in Pschitoky with another household, though he begged me to say he died."*
16. **Marika Bell:** *"Alive... and begged you to call him dead? Six years of prayers, and I'm only a ghost he wishes stayed in the ashes. Thank you for not lying to me, lad. Take my silver clasp; I have no more need of keepsakes."*
17. **Journal Entry:** *"I told Marika the hard truth that Alan was alive in Pschitoky and refused to return. Heartbroken, she thanked me for my honesty and gave me her silver clasp."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're in a bad way. Is there some…"` → `"I'll help you."` → `"I have a letter for you, from Marika Bell."` → `"It is your husband, Marika, alive in Pschitoky w…"`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"You look like you're in a bad way. Is there some…"` → `"What if he isn't your husband?"` → `"I'll help you."` → `"I have a letter for you, from Marika Bell."` → `"It is your husband, Marika, alive in Pschitoky w…"`
- **`giver_lie_soft`** (Lie at Hand-In After Delivering (`lie_soft`)): `"You look like you're in a bad way. Is there some…"` → `"What if he isn't your husband?"` → `"I'll help you."` → `"I have a letter for you, from Marika Bell."` → `"(Lie) I gave him your letter, Marika, though it'…"`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"You look like you're in a bad way. Is there some…"` → `"What if he isn't your husband?"` → `"I'll help you."` → `"I'm sorry, but I lost your letter."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're in a bad way. Is there some…"` → `"What if he isn't your husband?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest c25f8b641a23
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest c25f8b641a23 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest c25f8b641a23 --all-paths
```

