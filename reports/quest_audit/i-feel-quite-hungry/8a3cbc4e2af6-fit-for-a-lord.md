# Fit for a Lord (`8a3cbc4e2af6`) — Score: **25.0 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fit for a Lord* (`i-feel-quite-hungry`) | **Kind**: `find` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `3` (`8/13` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest suffers from severe textual and logical disconnects: the giver explicitly asks for 'wild mint or thyme', but the engine objective, world actions, and hand-in dialogue demand '2 cuts of venison'. Additionally, the completed journal log incorrectly claims Henry delivered herbs. There are also glaring epistemic leaks, including Henry asking about a trader who was never mentioned, and multiple ungated knowledge topics in the NPC's bio that spoil the quest premise before it begins.

**Player Experience:** Players will be immediately confused. They are asked to pick herbs, but the UI objective tells them to hunt deer. Upon turning in the deer, the journal records that they delivered herbs. Furthermore, Henry clairvoyantly asks why the cook threw out a trader out of nowhere, breaking conversational immersion entirely.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **3.6** | 30.0 |
| Character Voice & 1403 Period Craft | **18.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **6.3** | 20.0 |
| **Overall Quality Score** | **25.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **1 / 5** | There is a complete contradiction between the spoken request (herbs) and the actual objective/mechanics (venison) across all paths, culminating in a completed log that again claims herbs were delivered. |
| **Epistemic Hygiene & Stitching** | **1 / 5** | Henry asks about a thrown-out trader before she is mentioned in the opener/offer, the minimal exposition log references stale meat unearned, and the NPC's bio leaks the entire plot to anyone who chats with her beforehand. |
| **Voice & Journal Fluency** | **3 / 5** | The individual lines capture the voice of a stressed, sharp-tongued cook well ('Bloody hell', 'Saint Lawrence'), but the mechanical and logical flow is entirely broken. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Well-grounded in the period realities of lordly feasts and poaching, though the text's mechanical failures overshadow it. |
| **Fun, Stakes & Agency** | **2 / 5** | The premise of a chained provisioning quest for a feast is fine, but the broken text makes following the story confusing and frustrating. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fit for a Lord*) | **`SYMPATHETIC`** | Splitting the source story's massive shopping list (deer, hare, boar, mushrooms, herbs) into a sequence of chained quests (starting with venison, then branching to hares) is smart editorial judgment to avoid overwhelming the player. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The quest accurately reflects the realities of medieval Central European lordly feasts, the forest prerogative (making illicit hunting poaching), and the disdain for stale market meat. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Bohemian Forest/Hunting Prerogative (Ondřej z Dubé, Práva zemská česká, c. 1400) & Medieval Central European Feast Cookery** (*Primary Period Work / Event*, c. 1350–1400 · Bohemia & Central Europe): High game (red deer, wild boar) belonged to the lord's forest prerogative, making illicit procurement poaching, while noble banquets demanded fresh venison, hare, wild mushrooms, and spiced meat pies.
  - *Citation:* Ondřej z Dubé, Práva zemská česká (c. 1400), ed. F. Čáda (1930, rbmonline book 541); cf. Daz buoch von guoter spise (c. 1350) & 15th-century Old Czech culinary receipts (Kuchařství). — [Primary Edition](https://www.rbmonline.cz/portal/book/541)
- **Pseudo-Bernard on running a household (#8405)** (*14th-c. Bohemian Archival Parallel*, 13th c. (Czech ms. of 1447) · Bohemia / Moravia): Old Czech *Řeč Bernarda doktora* on lavish lordly feasts and household provisioning. (Archival summary: Spending money on knighthood or helping friends is wise and honorable, but costly feasts bring ruin without honor, and money given to squanderers is entirely wasted.)
  - *Citation:* oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), Řeč Bernarda doktora k velebnému a statečnému rytieři Rejmundovi o řádném hospodářství (2021), p. 174r [Record #8405]. — [Primary Edition](https://vokabular.ujc.cas.cz/moduly/edicni/edice/106bea81-ac2c-4aee-b699-c9e5700b4a8b/plny-text/s-aparatem/folio/174r)
  - *Primary Excerpt (trans.):* "Expensive weddings or feasts cause damage without honor. Expense on knighthood is reasonable and honorable. Expense to help friends is worthy and reasonable. But expense to help squanderers is lost and vain."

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
            <h3>Bohemian Forest/Hunting Prerogative (Ondřej z Dubé, Práva zemská česká, c. 1400) &amp; Medieval Central European Feast Cookery</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">c. 1350–1400 · Bohemia &amp; Central Europe</p>
          <p>High game (red deer, wild boar) belonged to the lord&#x27;s forest prerogative, making illicit procurement poaching, while noble banquets demanded fresh venison, hare, wild mushrooms, and spiced meat pies.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Ondřej z Dubé, Práva zemská česká (c. 1400), ed. F. Čáda (1930, rbmonline book 541); cf. Daz buoch von guoter spise (c. 1350) &amp; 15th-century Old Czech culinary receipts (Kuchařství).</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/541" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Pseudo-Bernard on running a household (#8405)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">13th c. (Czech ms. of 1447) · Bohemia / Moravia</p>
          <p>Old Czech *Řeč Bernarda doktora* on lavish lordly feasts and household provisioning. (Archival summary: Spending money on knighthood or helping friends is wise and honorable, but costly feasts bring ruin without honor, and money given to squanderers is entirely wasted.)</p>
          <blockquote class="source-quote">&ldquo;Expensive weddings or feasts cause damage without honor. Expense on knighthood is reasonable and honorable. Expense to help friends is worthy and reasonable. But expense to help squanderers is lost and vain.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), Řeč Bernarda doktora k velebnému a statečnému rytieři Rejmundovi o řádném hospodářství (2021), p. 174r [Record #8405].</span>
            <span class="source-links"><a href="https://vokabular.ujc.cas.cz/moduly/edicni/edice/106bea81-ac2c-4aee-b699-c9e5700b4a8b/plny-text/s-aparatem/folio/174r" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Matilda's bio and role as the keep's cook are consistent, but she has multiple quest-specific knowledge topics that lack `after_quest` gates, allowing her to spill quest details and motivations before the quest is even offered.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Matilda Cross (`kmis_woman_21`) | cook | villager_or_trade (~100g): clothes: Work dress; headwear: Embroidered bonnet | **`UPDATE_BIO`** | Apply `after_quest` gates to her quest-related knowledge topics (`deer_meat`, `stale_market`, `work_kitchen`, etc.) so she does not leak the quest premise prematurely. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[BLOCKER] L01** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` ([P1.03]): Matilda asks for 'wild mint or thyme', but the quest objective, engine mechanics, and hand-in dialogue require 2 cuts of venison. This offer also fails to mention the trader, which breaks the subsequent 'more' question.
  - *Proposed Rewrite:* "The bailiff feasts tonight and I have an empty larder because I had to throw the market trader out! I need two fresh cuts of venison for the roast, and I don't care if you have to poach it. Bring me some, lad, and I'll cut you a thick wedge of my hearty meat pie that keeps a man full for two whole days."
- **[BLOCKER] L02** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.more` ([P1.04]): Henry asks 'Why did you throw the trader out?' but Matilda never mentioned a trader or throwing anyone out in her currently-written opener or offer.
  - *Proposed Rewrite:* "Why did you throw the trader out?"
- **[BLOCKER] L03** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.log_completed` ([P1.17]): The completed log says Henry brought her 'fresh herbs', directly contradicting the venison objective and hand-in dialogue.
  - *Proposed Rewrite:* "I brought Matilda the fresh venison for her feast, and she rewarded me with a thick wedge of her famous hearty pie."
- **[MAJOR] L04** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_text.log_started` ([P2.07]): The minimal exposition log states 'She refused her trader's stale meat', a fact Henry only learns if he asks the optional 'more' question. (Note: If the offer is rewritten as proposed above, this epistemic leak is naturally resolved, but the current text is broken).
  - *Proposed Rewrite:* "Matilda at the Miskowitz keep needs 2 cuts of venison for the Eastertide feast. She refused her trader's stale meat, so it looks like I'll be poaching."
- **[MAJOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kmis_woman_21:deer_meat].after_quest` (Bio): The 'deer_meat' knowledge topic (along with 'stale_market' and others) is UNGATED, allowing the player to ask about poaching deer before the quest even starts, spoiling the premise.
  - *Proposed Bio Update:* "8a3cbc4e2af6"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Matilda Cross"]) --> Offer["Offer (find)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> WorldObj["Complete find Objective"] --> TurnIn["Return to Matilda Cross"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Matilda asks for mint/thyme but the objective requires venison; Henry asks about a trader unprompted; the completed log says herbs were delivered. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Shares the venison/herbs mismatch; the started log mentions the trader's stale meat which was skipped. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **BROKEN** | Shares the broken offer and unearned epistemic leaps before Henry Abandons the quest. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Matilda Cross | `kmis_woman_21` | Miskowitz | `(1517.0, 1990.0, 0.0)` | `#player:SetWorldPos({x=1517.0, y=1990.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Matilda Cross):** *"Bloody hell, look at this empty larder! By Saint Lawrence, everything falls on my shoulders!"*
2. **Pick Choice:** `"You look like you're ready to murder someone. Is something burning?"` → **Henry:** *"You look like you're ready to murder someone. Is something burning?"*
3. **Matilda Cross:** *"The bailiff feasts tonight and I haven't a scrap of wild mint or thyme for the roast! Gather them fresh for me, lad, and I'll cut you a thick wedge of my hearty meat pie that keeps a man full for two whole days."*
4. **Pick Choice:** `"Why did you throw the trader out?"` → **Henry:** *"Why did you throw the trader out?"*
5. **Matilda Cross:** *"Margery tried to sell me grey pork that smelled of a graveyard. I refuse to serve poison to the master of this keep."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Matilda Cross:** *"Good. Head past the mill and into the deep woods behind the keep. A short walk that way and you'll find plenty of game, just mind the bailiff."*
8. **HUD Objective:** `Bring Matilda 2 cuts of venison.`
9. **Journal Entry:** *"Matilda at the Miskowitz keep needs 2 cuts of venison for the Eastertide feast. She refused her trader's stale meat, so it looks like I'll be poaching."*
10. **World Action:** Gather 2x deer meat
11. **Opening Greeting (Matilda Cross):** *"Bloody hell, have you found me a decent cut of venison yet? I still have an empty larder and a feast to prepare for the master."*
12. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
13. **Matilda Cross:** *"Saint Lawrence be praised, fresh and fragrant! Here is a thick slice of my hearty meat pie, lad; eat it and you won't feel a pang of hunger for two days."*
14. **Matilda Cross:** *"Venison serves the high table, but lesser guests need hares. If I leave this hearth, Alice will burn the bread! By Saint Lawrence, find a few fresh ones. I will pay from my own purse."*
15. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
16. **Matilda Cross:** *"Good. If you know how to lay a snare, head past the keep's palisade and check the scrub near the edge of the woods. It's just a short walk down the hill from here."*
17. **Journal Entry:** *"I brought Matilda the fresh herbs for her feast, and she rewarded me with a thick wedge of her famous hearty pie."*
18. **HUD Objective:** `[Chained Follow-Up Quest `e02914b2b5ac` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're ready to murder someone. Is…"` → `"I'll help you."` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're ready to murder someone. Is…"` → `"Why did you throw the trader out?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 8a3cbc4e2af6
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 8a3cbc4e2af6 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 8a3cbc4e2af6 --all-paths
```

