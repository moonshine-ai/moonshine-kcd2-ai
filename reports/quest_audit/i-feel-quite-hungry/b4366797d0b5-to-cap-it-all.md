# To Cap It All (`b4366797d0b5`) — Score: **89.6 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fit for a Lord* (`i-feel-quite-hungry`) | **Kind**: `find` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `3` (`7/10` scripted sequences covered)
- **Follows**: `b17956d4b2d6` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest 'To Cap It All' serves as a solid capstone to the multi-part feast-provisioning chain. Matilda's high-strung, demanding cook persona shines through nicely in the main dialogue branches, creating a lively interaction. The mechanical hook (bringing fresh wild mushrooms) is grounded and straightforward. However, the 'abandon' branch falls back on overly generic responses that lose Matilda's distinct voice, and her hand-in dialogue promises the pie 'never spoils', which contradicts the base game's food spoilage mechanics.

**Player Experience:** Players will enjoy the frantic, domestic stakes of helping a stressed cook finalize a lordly feast. The dialogue is snappy and flavorful. They might chuckle at her sheer hostility toward the market's 'graveyard dust' mushrooms. The custom pie reward feels earned and distinctive, though eagle-eyed players will notice if it eventually rots despite her claims.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **89.6** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Clear causal link, excellent stakes (a ruined high table feast), and a perfectly scaled mundane problem. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Information is cleanly gated. Henry's minimal exposition path requires no skipped beats, and all logs reflect exactly what was discussed. |
| **Voice & Journal Fluency** | **4 / 5** | Matilda's voice is distinct, angry, and period-appropriate. However, the abandon lines and log revert to flat, generic phrasing rather than Henry's wry shrug or the cook's fiery temper. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Highly grounded in period domesticity, but her hand-in dialogue falsely promises the pie 'never spoils', contradicting KCD's food spoilage system. |
| **Fun, Stakes & Agency** | **4 / 5** | A simple fetch quest elevated by the vivid characterization of the quest giver and the satisfying accumulation of the feast over the quest chain. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fit for a Lord*) | **`SYMPATHETIC`** | Captures the demanding, freshness-obsessed cook from the source story perfectly, breaking her large demand into a sequential chain where this scene handles the final wild mushroom requirement. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurate depiction of lordly feast preparations, high table distinctions, and the preference for fresh foraging over preserved market goods in medieval cooking. |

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

### NPC Bio, Role & Action Consistency (`CONSISTENT`)

Matilda's KCD2 body, daily routines, and freeform bio completely align with her role as the keep's fiery head cook.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Matilda Cross (`kmis_woman_21`) | cook | villager_or_trade (~100g): clothes: Work dress; headwear: Embroidered bonnet | **`PASS`** | Bio and dialogue match her quest role perfectly. While her ungated knowledge lists the feast ingredients beforehand, this accurately reflects her established shopping list and doesn't spoil any hidden narrative twists. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MINOR] L01** (reward_world) `[fix:QUEST_TEXT]` at `npc_quest_text.thanks` (P1.13): Matilda promises the custom pie reward 'never spoils', which contradicts KCD2's food mechanics where all perishables eventually decay.
  - *Proposed Rewrite:* "Aye, these caps will save the high table! Saint Lawrence be praised. Here are three thick slices of my hearty pie, lad; each one keeps a man full for two whole days."
- **[POLISH] L02** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.give_up_reply` (P3.12): Matilda's reaction to Henry abandoning the quest ('So be it. I'll manage on my own.') is completely flat and ignores her established fiery, high-strung persona.
  - *Proposed Rewrite:* "By Saint Lawrence, then I'll have to use those dusty husks after all! Go on, get out of my kitchen!"
- **[POLISH] L03** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_text.log_abandoned` (P3.13): The abandoned journal log lacks Henry's characteristic wry, first-person shrug.
  - *Proposed Rewrite:* "I changed my mind about foraging for those mushrooms. Matilda will just have to make do with the dried ones."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean interaction with great flavor. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Works perfectly without the optional question. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Reply and log are far too generic and lose the character voices. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Matilda Cross | `kmis_woman_21` | Miskowitz | `(1517.0, 1990.0, 0.0)` | `#player:SetWorldPos({x=1517.0, y=1990.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Matilda Cross):** *"Don't just stand there staring at the pots, speak up!"*
2. **Pick Choice:** `"You look like you're missing something for the pot."` → **Henry:** *"You look like you're missing something for the pot."*
3. **Matilda Cross:** *"The boar's turning, but the gravies need wild boletus. The market only sells dried husks, and I can't step away from this hearth. Forage me a handful from the deep woods, and I'll pay you in thick slices of my pie."*
4. **Pick Choice:** `"What's so bad about the dried mushrooms from the market?"` → **Henry:** *"What's so bad about the dried mushrooms from the market?"*
5. **Matilda Cross:** *"They taste like graveyard dust and snap my custom blade! I wouldn't serve that rubbish to the dogs, let alone the master's high table."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Matilda Cross:** *"Saint Lawrence preserve us, finally some sense! Head past Prokop's yard, straight into the deep woods for a short walk, and check under the oldest oaks."*
8. **HUD Objective:** `Bring Matilda 3 boletus.`
9. **Journal Entry:** *"Matilda has the boar on the spit and needs 3 wild boletus for her gravies. I should look in the deep woods, since she refuses the dried husks from the market."*
10. **World Action:** Gather 3x boletus
11. **Opening Greeting (Matilda Cross):** *"Christ almighty, where are those boletus? The boar is turning and I can't wait all day!"*
12. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
13. **Matilda Cross:** *"Aye, these caps will save the high table! Saint Lawrence be praised. Here are three thick slices of my hearty pie, lad; each one keeps a man full for two whole days and never spoils."*
14. **Journal Entry:** *"I brought Matilda the mushrooms for her feast, and she rewarded me with three thick slices of her hearty pie."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're missing something for the p…"` → `"I'll help you."` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're missing something for the p…"` → `"What's so bad about the dried mushrooms from the…"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest b4366797d0b5
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest b4366797d0b5 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest b4366797d0b5 --all-paths
```

