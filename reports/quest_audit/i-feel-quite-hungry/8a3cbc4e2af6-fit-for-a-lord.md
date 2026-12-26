# Fit for a Lord (`8a3cbc4e2af6`) — Score: **19.4 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fit for a Lord* (`i-feel-quite-hungry`) | **Kind**: `find` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `3` (`8/13` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest faithfully captures the tone of a high-strung medieval cook demanding fresh ingredients, but suffers from a major narrative and historical contradiction by making her the cook for the master of the keep. A lord's cook would requisition game from the lord's huntsmen; hiring a stranger to poach the lord's own deer to serve back to him is absurd and a capital crime. Furthermore, the giver spends her day in a private zone, forcing the player to trespass to interact with her, and references 'Eastertide' despite the game taking place in summer.

**Player Experience:** The player arrives in Miskowitz, realizes they must illegally trespass into the keep's private areas to speak to Matilda, and is then bafflingly asked to poach the local lord's deer to feed the lord himself. The dialogue is otherwise snappy and well-characterized, but the foundational logic of the errand and its location are broken.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **4.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **17.4** | 30.0 |
| Character Voice & 1403 Period Craft | **12.3** | 25.0 |
| Fun, Human Stakes & Player Agency | **6.3** | 20.0 |
| **Overall Quality Score** | **19.4** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The premise collapses under its own context: the cook of a noble keep hiring a stranger to commit a capital crime (poaching) against her own lord to provide meat for that same lord's table. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Generally clean, though the starting journal claims she 'threw out her trader', a fact the player only knows if they read the out-of-character quest description. |
| **Voice & Journal Fluency** | **3 / 5** | Matilda's voice is excellent ('Saint Lawrence be praised'), but Henry suffers from a missing greet_offer hook, a generic opener, and a highly robotic abandon log. |
| **1403 Bohemia & Bible Fit** | **2 / 5** | Beyond the glaring forest prerogative contradiction, the quest centers around an 'Eastertide' feast, which contradicts the game's summer 1403 timeframe. |
| **Fun, Stakes & Agency** | **2 / 5** | Mechanically frustrating since the giver spends her entire daytime routine in a private trespass zone, forcing the player to commit a crime just to accept and turn in the quest. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fit for a Lord*) | **`SYMPATHETIC`** | The core premise of a demanding cook refusing stale market meat and requiring fresh, poached game is successfully adapted from the source story. |
| **Primary Historical Grounding** (`2` linked sources) | **`CONTRADICTS_SOURCE`** | The quest cites the Bohemian forest prerogative, establishing that high game belongs to the lord. By making Matilda the cook for the Miskowitz keep, it contradicts this reality: a lord's cook has legal access to game via the lord's huntsman and would never hire a wandering stranger to illegally poach her own master's deer. |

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

## 2. Actionable Issues

### A. Requires Human Input (`3` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.narrative_context` (npc_quest_text.offer): Matilda is the cook for the master of the keep, yet asks a stranger to illegally poach venison for the master's feast. The lord employs his own huntsmen; a stranger poaching the lord's deer to feed the lord makes no logical or historical sense.
  - **Option 1:** Change Matilda's employer to a wealthy burgher or the local tavern keeper, where hiring a poacher makes sense.
  - **Option 2:** Rewrite the premise so the lord's huntsman is injured, and she officially deputizes Henry to hunt, removing the 'poaching' angle entirely.
- **[MAJOR] L02** (engagement) at `npc_quest_lines.routine` (npc_quest_lines.routine_day): Quest giver kmis_woman_21 spends the day in a private trespass zone, making it a crime for the player to accept or hand in the quest.
  - **Option 1:** Move her daytime routine to the public bailey or an outdoor kitchen.
  - **Option 2:** Relocate her to a tavern or public house where she is fully accessible.
- **[MINOR] M01** (reward_world) at `npc_quest_lines.routine_day`: Quest giver spends daytime inside a private/trespass zone (`giver kmis_woman_21 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker.
  - **Option 1:** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.
  - **Option 2:** Add an outdoor `hail` bark + `welcome=1` household trespass exemption.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[BLOCKER] M04** (bible_period) at `npc_quest_lines.offer_2` (npc_quest_lines.offer_2): Zero-tolerance Narrative Bible prohibited word `wenches` (`bible.md` §5.3, §8). — Pre-detected finding flags the use of the prohibited word 'wenches'.
  - *Current:* "The lord wants a proper roast for Eastertide. Slip into the woods and get it fresh. I'd go myself, but if I turn my back for a single moment, the wenches will burn the bread."
  - *Proposed Rewrite:* "The lord wants a proper roast for the feast. Slip into the woods and get it fresh. I'd go myself, but if I turn my back the housemaids will ruin the bread!"
- **[MINOR] L03** (bible_period) at `npc_quest_text.offer` (npc_quest_text.offer): Mentions an 'Eastertide' feast. KCD2 takes place in summer/autumn 1403, long after Easter. Since Matilda swears by St. Lawrence, an August 10th St. Lawrence's Day feast fits the season perfectly.
  - *Proposed Rewrite:* "The larder is bare for the St. Lawrence's Day feast because Margery tried selling me rotting filth. I need fresh venison from the woods, but I can't leave this hearth. Bring some, and I'll tell a wandering lad like you which master hires strangers without asking questions."
- **[MINOR] L06** (epistemic) at `npc_quest_text.log_started` (npc_quest_text.log_started): Journal claims she 'threw out her trader', a fact Henry only knows if he reads the meta-description. Also fixes the 'Eastertide' anachronism.
  - *Proposed Rewrite:* "Matilda at the Miskowitz keep needs 2 cuts of venison for a St. Lawrence's Day feast. Her trader tried selling her rotting meat, so it looks like I'll be doing some poaching for her instead."
- **[MINOR] L07** (voice_fluency) at `npc_quest_lines.log_abandoned` (npc_quest_lines.log_abandoned): Robotic phrasing that doesn't sound like Henry's natural journal voice.
  - *Proposed Rewrite:* "I agreed to fetch some meat for Matilda, but I changed my mind. I'm not risking the bailiff's wrath just to stock her larder."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Missing greet_offer. Matilda just stares silently before the UI pops up.
  - *Proposed Rewrite:* "Wipe your boots if you're coming near my hearth! What do you want?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Generic fallback opener ignores the giver's stressed and panicked demeanor.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're in a bit of a panic. Do you need a hand?"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Epistemic bleed in the starting log regarding throwing the trader out; seasonal anachronism with 'Eastertide'. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Shares the same epistemic and seasonal issues as the full path. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Features a very robotic abandon log that does not sound like Henry's natural voice. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Matilda Cross | `kmis_woman_21` | Miskowitz | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Matilda Cross:** *"The Eastertide larder is bare because Margery tried selling me rotting filth. I need fresh venison from the woods, but I can't leave this hearth. Bring some, and I'll tell a wandering lad like you which master hires strangers without asking questions."*
3. **Pick Choice:** `"Why did you throw the trader out?"` → **Henry:** *"Why did you throw the trader out?"*
4. **Matilda Cross:** *"Margery tried to sell me grey pork that smelled of a graveyard. I refuse to serve poison to the master of this keep."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Matilda Cross:** *"Good. Head past the mill and into the deep woods behind the keep. A short walk that way and you'll find plenty of game, just mind the bailiff."*
7. **HUD Objective:** `Bring Matilda 2 cuts of venison.`
8. **Journal Entry:** *"Matilda at the Miskowitz keep needs 2 cuts of venison for the Eastertide feast. She threw out her trader and won't serve stale meat, so it looks like I'll be poaching."*
9. **World Action:** Gather 2x deer meat
10. **Opening Greeting (Matilda Cross):** *"Bloody hell, have you found me a decent cut of venison yet? I still have an empty larder and a feast to prepare for the master."*
11. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
12. **Matilda Cross:** *"Saint Lawrence be praised, it doesn't smell of the grave. Put it by the block. Go see the master builder in the bailey; he takes strangers without questions."*
13. **Matilda Cross:** *"Venison serves the high table, but lesser guests need hares. If I leave this hearth, Alice will burn the bread! By Saint Lawrence, find a few fresh ones. I will pay from my own purse."*
14. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
15. **Matilda Cross:** *"Good. If you know how to lay a snare, head past the keep's palisade and check the scrub near the edge of the woods. It's just a short walk down the hill from here."*
16. **Journal Entry:** *"I brought the deer meat to Matilda at the keep. She took it without asking any questions and told me about a master who hires strangers."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why did you throw the trader out?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 8a3cbc4e2af6
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 8a3cbc4e2af6 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 8a3cbc4e2af6 --all-paths
```

