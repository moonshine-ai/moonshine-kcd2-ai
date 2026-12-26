# A Hare's Breadth (`e02914b2b5ac`) — Score: **45.0 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fit for a Lord* (`i-feel-quite-hungry`) | **Kind**: `find` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `3` (`8/13` scripted sequences covered)
- **Follows**: `8a3cbc4e2af6` (on `any`)
- **Score Cap Applied**: *Capped at 45 (Hard mechanical blocker or broken core premise)* (Raw uncapped score: `64.7`)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully translates a sprawling shopping-list source story into a multi-part sequential chain, maintaining high stakes for the high-strung cook. However, the scene suffers from repetitive dialogue hooks, a minor technical issue with trespassing, and a zero-tolerance banned word in an alternate offer line.

**Player Experience:** The player experiences a natural continuation of the previous poaching quest, with Matilda urgently needing hares. The flow works well, though returning to her inside a private zone during the day will frustrate players, and her repeating the same 'burn the bread' excuse breaks immersion.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **4.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **18.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **45.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong sequential chain logic, but minor repetitive phrasing slightly dulls the character's urgency. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | No unearned knowledge; directions given in `agreed` properly match the journal logs. |
| **Voice & Journal Fluency** | **3 / 5** | Matilda repeats 'Alice/housemaids will burn the bread' three times across the quest chain. Alternate offer line contains a banned word. Abandon log is wooden. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | A zero-tolerance word is flagged in an alternate line, and the NPC routine forces Henry to trespass, violating offscreen limits. Otherwise period-accurate. |
| **Fun, Stakes & Agency** | **4 / 5** | Standard fetch mechanics elevated by the high-strung cook's personality and the looming threat of a ruined feast. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fit for a Lord*) | **`SYMPATHETIC`** | The decision to split the source story's massive 90% freshness shopping list (deer, rabbits, boar, mushrooms, herbs) into a sequence of smaller, manageable quests is excellent editorial judgment and perfectly sympathetic to the engine's limits. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The distinction between venison for the high table and hares for lesser guests accurately reflects period feasting hierarchy, and the overall context of lordly banquets is well grounded. |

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

### A. Requires Human Input (`1` issue)

- **[MINOR] M01** (reward_world) at `npc_quest_lines.routine_day`: Quest giver spends daytime inside a private/trespass zone (`giver kmis_woman_21 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Quest giver Matilda spends daytime inside a private/trespass zone, hiding her quest marker and forcing Henry to trespass just to turn in the quest.)
  - **Option 1:** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.
  - **Option 2:** Add an outdoor `hail` bark + `welcome=1` household trespass exemption.
  - **Option 3:** Move Matilda's work and animation markers outside the private zone to a public kitchen/yard area.
  - **Option 4:** Set `public_by_day`=1 for her specific room/area so Henry can enter during daytime without trespassing.
  - **Option 5:** Give Henry a temporary trespass exemption buff while this quest chain is active.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[BLOCKER] M04** (bible_period) at `npc_quest_lines.offer_2` (M04): Zero-tolerance Narrative Bible prohibited word `wenches` (`bible.md` §5.3, §8). — Zero-tolerance Narrative Bible prohibited word 'wenches' is used.
  - *Current:* "I need them fresh, lad, not the grey rot they sell down in the town. Just a couple of good hares for the stewing pots, and hurry back before these wenches ruin my kitchen."
  - *Proposed Rewrite:* "I need them fresh, lad, not the grey rot they sell down in the town. Just a couple of good hares for the stewing pots."
- **[MINOR] L03** (voice_fluency) at `npc_quest_lines.greet_owed` (P1.10): Matilda uses the exact same 'Alice will burn the bread' excuse in `offer`, `greet_owed`, and the next quest's `offer`. It feels robotic.
  - *Proposed Rewrite:* "Well? By Saint Lawrence, tell me you've found those hares. I can't keep these pots waiting all day!"
- **[POLISH] L06** (voice_fluency) at `npc_quest_lines.log_abandoned` (P3.12): The abandon log 'I told Matilda Cross I would not be doing it after all' is wooden and lacks Henry's usual wry voice.
  - *Proposed Rewrite:* "I decided not to hunt any hares for Matilda. She'll have to find someone else to save her feast."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.greet_offer` (M02): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty response, making the giver stare silently before the choice menu opens.
  - *Proposed Rewrite:* "Don't just stand there! We have a feast to prepare."
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.opener` (M03): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the generic fallback 'Is there anything I can help you with?' even though he is in the middle of an active fetch chain for Matilda.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "What else do you need for the feast?"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Repetitive phrasing in greet_owed and a generic opener. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Repetitive phrasing in greet_owed. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Wooden abandon log. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Matilda Cross | `kmis_woman_21` | Miskowitz | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Matilda Cross:** *"Venison serves the high table, but lesser guests need hares. If I leave this hearth, Alice will burn the bread! By Saint Lawrence, find a few fresh ones. I will pay from my own purse."*
3. **Pick Choice:** `"Why not send one of the maids to find some?"` → **Henry:** *"Why not send one of the maids to find some?"*
4. **Matilda Cross:** *"Send Anna? That girl is only interested in soldiers. If I let her out of my sight, she'll be off giggling behind the stables while the feast goes to ruin."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Matilda Cross:** *"Good. If you know how to lay a snare, head past the keep's palisade and check the scrub near the edge of the woods. It's just a short walk down the hill from here."*
7. **HUD Objective:** `Bring Matilda 2 hare meat.`
8. **Journal Entry:** *"Matilda now wants 2 hare meat to feed the lesser guests at the feast. I should check the scrub near the edge of the woods past the palisade."*
9. **World Action:** Gather 2x hare meat
10. **Opening Greeting (Matilda Cross):** *"Well? By Saint Lawrence, tell me you've found those hares, or Alice is going to burn the bread while I wait!"*
11. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
12. **Matilda Cross:** *"Finally. Pass them here before the pots boil over entirely. They'll do well enough. Here's your coin, now stay out from under my feet."*
13. **Matilda Cross:** *"The hares will do, but the master needs a wild boar. I won't serve the butcher's old sows, and if I leave, the housemaids will burn the bread! Hunt one, and you'll get a hot meal and the good end of the joint."*
14. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
15. **Matilda Cross:** *"Good. Head past the old mill and into the deep woods to the north-west. It's a fair walk, but you'll find a boar rooting around in the thickets there."*
16. **Journal Entry:** *"I brought the hare meat to Matilda. She took it for the pots and gave me a few groschen for my trouble."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why not send one of the maids to find some?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest e02914b2b5ac
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest e02914b2b5ac --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest e02914b2b5ac --all-paths
```

