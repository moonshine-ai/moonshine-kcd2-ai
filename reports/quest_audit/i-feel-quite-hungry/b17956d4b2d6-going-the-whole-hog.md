# Going the Whole Hog (`b17956d4b2d6`) — Score: **85.9 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fit for a Lord* (`i-feel-quite-hungry`) | **Kind**: `find` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `3` (`8/13` scripted sequences covered)
- **Follows**: `e02914b2b5ac` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest is a highly authentic, well-written continuation of a sequential fetch chain. Matilda's voice as a high-strung, overworked cook is exceptionally strong, and the narrative elegantly weaves historical details (the distinction between noble wild boar and a butcher's old sows) into natural dialogue. The offscreen hospitality reward is handled correctly according to Bible rules. The only flaw is an epistemic leak in the NPC's freeform knowledge topics, which prematurely reveal upcoming stages of the quest chain.

**Player Experience:** Players will enjoy dealing with Matilda, whose sharp tongue and constant stress over her housemaids make a simple hunting errand feel grounded and urgent. The conversational stitching between handing in the boar and immediately being asked for the next ingredient (boletus) flows seamlessly.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.8** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **85.9** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | A sequential fetch quest makes perfect narrative sense for a stressed cook preparing a large feast. The transition from hares to boar to mushrooms is logical and well-motivated. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | The quest dialogue itself is clean, even on the minimal exposition path. However, the ungated freeform knowledge topics create a minor epistemic leak in the broader world. |
| **Voice & Journal Fluency** | **5 / 5** | Matilda's voice is phenomenal. Her constant invoking of 'Saint Lawrence', her complaints about the housemaids, and her sharp, practical demands perfectly fit the KCD2 commoner/craftsman register. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent use of landmark directions ('past the old mill', 'under the oldest oaks'). The offscreen hospitality reward ('hot meals and the good end of the joint whenever you visit') perfectly complies with the Bible's ruling on offscreen social warmth without breaking inventory mechanics. |
| **Fun, Stakes & Agency** | **4 / 5** | While mechanically it is a simple hunting task, the strong characterization, humorous dialogue, and escalating demands make the errand highly engaging. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fit for a Lord*) | **`SYMPATHETIC`** | The mod adapts the source story exceptionally well by splitting the cook's massive list of demands into a nested/sequential chain of smaller quests. This preserves the high-strung character and her disdain for market produce while improving gameplay pacing. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The dialogue perfectly captures the reality of medieval central European provisioning: the butcher sells domestic 'old sows' while the noble feast requires fresh, poached high game (wild boar). The references to heavy meat pies and wild mushrooms align perfectly with period cookery. |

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

Matilda's physical appearance, routine, and personality perfectly match her quest role. However, her freeform `npc_knowledge` topics for `boar_meat` and `wild_boletus` are completely ungated, allowing the player to ask about these specific ingredients before she naturally requests them in the sequential quest chain.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Matilda Cross (`kmis_woman_21`) | cook | villager_or_trade (~100g): clothes: Work dress; headwear: Embroidered bonnet | **`PASS`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`2` issues)

- **[MAJOR] L01** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[Matilda Cross:boar_meat].after_quest` (npc_knowledge[Matilda Cross:boar_meat]): Matilda has an ungated knowledge topic about needing a wild boar, which the player can trigger at the very beginning of the overarching feast storyline, spoiling her sequential demands.
  - *Proposed Bio Update:* "e02914b2b5ac"
- **[MAJOR] L02** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[Matilda Cross:wild_boletus].after_quest` (npc_knowledge[Matilda Cross:wild_boletus]): Matilda has an ungated knowledge topic about needing wild boletus, which the player can trigger before she asks for them in the next chained quest, causing an epistemic leak.
  - *Proposed Bio Update:* "b17956d4b2d6"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth conversation and clean logic. The transition to the chained follow-up quest is seamless. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Henry still learns about the butcher's old sows directly in the offer, meaning the journal log remains epistemically sound even if the optional question is skipped. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Henry's journal log is delightfully dry and pragmatic. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Matilda Cross | `kmis_woman_21` | Miskowitz | `(1517.0, 1990.0, 0.0)` | `#player:SetWorldPos({x=1517.0, y=1990.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Matilda Cross):** *"Ay, come here! We're not finished with the master's table yet!"*
2. **Pick Choice:** `"What else do you need for the feast?"` → **Henry:** *"What else do you need for the feast?"*
3. **Matilda Cross:** *"The hares will do, but the master needs a wild boar. I won't serve the butcher's old sows, and if I leave, the housemaids will burn the bread! Hunt one, and you'll get a hot meal and the good end of the joint."*
4. **Pick Choice:** `"Doesn't the butcher sell wild boar?"` → **Henry:** *"Doesn't the butcher sell wild boar?"*
5. **Matilda Cross:** *"He sells old sows that taste of mud and boots! I won't have the master choking on his feast just because that cheat is a lazy bastard."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Matilda Cross:** *"Good. Head past the old mill and into the deep woods to the north-west. It's a fair walk, but you'll find a boar rooting around in the thickets there."*
8. **HUD Objective:** `Bring Matilda 1 boar meat.`
9. **Journal Entry:** *"Matilda wants 1 piece of wild boar meat for the master's table. She refuses to buy from the butcher, so I'll have to hunt one down myself."*
10. **World Action:** Gather 1x boar meat
11. **Opening Greeting (Matilda Cross):** *"Have you got that wild boar yet? I can't keep stalling the master's table forever!"*
12. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
13. **Matilda Cross:** *"Saint Lawrence be praised, fine meat! Give it here before the housemaids ruin it. You've earned your hot meals and the good end of the joint whenever you visit."*
14. **Matilda Cross:** *"The boar's turning, but the gravies need wild boletus. The market only sells dried husks, and I can't step away from this hearth. Forage me a handful from the deep woods, and I'll pay you in thick slices of my pie."*
15. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
16. **Matilda Cross:** *"Saint Lawrence preserve us, finally some sense! Head past Prokop's yard, straight into the deep woods for a short walk, and check under the oldest oaks."*
17. **Journal Entry:** *"I brought Matilda the boar meat for the master's table. She took it and promised me a hot meal from the kitchen whenever I pass by."*
18. **HUD Objective:** `[Chained Follow-Up Quest `b4366797d0b5` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"What else do you need for the feast?"` → `"I'll help you."` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"What else do you need for the feast?"` → `"Doesn't the butcher sell wild boar?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest b17956d4b2d6
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest b17956d4b2d6 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest b17956d4b2d6 --all-paths
```

