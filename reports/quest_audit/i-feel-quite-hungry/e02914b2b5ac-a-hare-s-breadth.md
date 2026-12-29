# A Hare's Breadth (`e02914b2b5ac`) — Score: **90.8 / 100** (`SHIP_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fit for a Lord* (`i-feel-quite-hungry`) | **Kind**: `find` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P4_SHIP_READY` | **Paths Walked**: `3` (`8/13` scripted sequences covered)
- **Follows**: `8a3cbc4e2af6` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** Quest scene e02914b2b5ac ('A Hare's Breadth') is an excellent execution of a domestic, character-driven fetch chain. By splitting a massive 'feast preparation' source story into sequentially chained quests, the scene successfully builds an escalating rhythm that captures the frantic stress of a medieval keep's cook. The dialogue is snappy, authentic, and historically grounded regarding poaching and feast preparations. Only minor polish is required to smooth out some repetitive phrasing at the seam where this quest hands over to the next.

**Player Experience:** The player experiences a seamless, escalating series of escalating demands from a high-strung cook. Rather than dropping a massive shopping list on the player at once, the sequential structure makes Matilda feel dynamic and frantic. The use of custom landmark directions ('scrub near the edge of the woods past the palisade') rather than raw map markers respects the player's intelligence and fits the KCD2 world perfectly.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **90.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | The chaining causality works perfectly. She needs separate meats for the high table vs. lesser guests, providing a sound economic/status motive for the request. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | No unearned knowledge anywhere. Minimal-exposition paths stitch smoothly into the logic, and hand-ins do not presume things Henry hasn't heard. |
| **Voice & Journal Fluency** | **4 / 5** | Henry's journals are beautifully concise 1st-person past-tense, and Matilda's voice ('By Saint Lawrence', 'iron spoon') is vivid. Slightly docked only because of a repetitive excuse used in consecutive quest chain stitches. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Authentic use of groschen, religious oaths, practical landmarks for navigation, and period-accurate culinary class delineations at feasts. Zero modern slang. |
| **Fun, Stakes & Agency** | **4 / 5** | While mechanically still a simple fetch quest ('gather 2x hare meat'), it is elevated by the strong characterization of the stressed cook and the escalating chain structure. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fit for a Lord*) | **`SYMPATHETIC`** | A highly sympathetic and intelligent engine adaptation. The original source story demanded a huge list of meats, herbs, and mushrooms with a '90% freshness' condition. By separating the giant list into sequential chained requests (venison/herbs -> hares -> wild boar), the quest retains the essence of a demanding cook preparing for a massive feast while staying well within Skald engine feasibility limits. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Perfectly conforms to realities of the lord's forest prerogative. Hunting deer and boar (and by extension hare) without right was poaching in 1403 Bohemia, which the text acknowledged in the previous link. Supplying specific varied meats for minor lords and lesser guests at a feast also reflects exact medieval hierarchical dining practices. |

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

Matilda's KCD2 physical body, dress tier, freeform opinions, and knowledge lines are completely synchronized with her quest role. Her long-bio secret regarding stolen quartermaster silver is safely hidden from her ungated opinions, preventing any pre-quest spoiler leaks.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Matilda Cross (`kmis_woman_21`) | cook | villager_or_trade (~100g): clothes: Work dress; headwear: Embroidered bonnet | **`PASS`** | A superb alignment of vanilla occupation, worker clothing, and well-written dialogue. The 10-groschen reward in her 'hare_meat' knowledge exactly matches the quest's payout. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`1` issue)

- **[POLISH] L01** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` (P1.03 / P1.14): Because this quest chains immediately into the wild boar quest, Matilda uses almost the exact same excuse ('Alice will burn the bread!' vs 'the housemaids will burn the bread!') in consecutive dialogue turns. This makes the chained dialogue feel repetitive and stitched together.
  - *Proposed Rewrite:* "Venison serves the high table, but lesser guests need hares. If I take my eyes off those useless girls for one moment, the feast will be ruined! By Saint Lawrence, find a few fresh ones. I will pay from my own purse."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Plays well, but Matilda repeats the exact same 'burn the bread' excuse in the offer for this quest and the immediate follow-up quest offer. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Skipping the 'more' question about the maids flows perfectly into the acceptance. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | The abandon dialogue and journal log are perfectly in character for Henry. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Matilda Cross | `kmis_woman_21` | Miskowitz | `(1517.0, 1990.0, 0.0)` | `#player:SetWorldPos({x=1517.0, y=1990.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Matilda Cross):** *"Don't just stand there! Have you got a snare?"*
2. **Pick Choice:** `"Need any more meat for the feast?"` → **Henry:** *"Need any more meat for the feast?"*
3. **Matilda Cross:** *"Venison serves the high table, but lesser guests need hares. If I leave this hearth, Alice will burn the bread! By Saint Lawrence, find a few fresh ones. I will pay from my own purse."*
4. **Pick Choice:** `"Why not send one of the maids to find some?"` → **Henry:** *"Why not send one of the maids to find some?"*
5. **Matilda Cross:** *"Send Anna? That girl is only interested in soldiers. If I let her out of my sight, she'll be off giggling behind the stables while the feast goes to ruin."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Matilda Cross:** *"Good. If you know how to lay a snare, head past the keep's palisade and check the scrub near the edge of the woods. It's just a short walk down the hill from here."*
8. **HUD Objective:** `Bring Matilda 2 hare meat.`
9. **Journal Entry:** *"Matilda now wants 2 hare meat to feed the lesser guests at the feast. I should check the scrub near the edge of the woods past the palisade."*
10. **World Action:** Gather 2x hare meat
11. **Opening Greeting (Matilda Cross):** *"Well? By Saint Lawrence, tell me you've found those hares! The pots are ready for them."*
12. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
13. **Matilda Cross:** *"Finally. Pass them here before the pots boil over entirely. They'll do well enough. Here's your coin."*
14. **Matilda Cross:** *"The hares will do, but the master needs a wild boar. I won't serve the butcher's old sows, and if I leave, the housemaids will burn the bread! Hunt one, and you'll get a hot meal and the good end of the joint."*
15. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
16. **Matilda Cross:** *"Good. Head past the old mill and into the deep woods to the north-west. It's a fair walk, but you'll find a boar rooting around in the thickets there."*
17. **Journal Entry:** *"I brought the hare meat to Matilda. She took it for the pots and gave me a few groschen for my trouble."*
18. **HUD Objective:** `[Chained Follow-Up Quest `b17956d4b2d6` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Need any more meat for the feast?"` → `"I'll help you."` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Need any more meat for the feast?"` → `"Why not send one of the maids to find some?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest e02914b2b5ac
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest e02914b2b5ac --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest e02914b2b5ac --all-paths
```

