# To Cap It All (`b4366797d0b5`) — Score: **70.8 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fit for a Lord* (`i-feel-quite-hungry`) | **Kind**: `find` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `3` (`7/10` scripted sequences covered)
- **Follows**: `b17956d4b2d6` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The final scene in the 'Fit for a Lord' chain successfully concludes Matilda's feast preparations with a simple foraging task. The dialogue captures her stressed, sharp-tongued personality well. However, the scene suffers from two significant mechanical flaws: Matilda spends her day in a private trespass zone, making her inaccessible to the player without committing a crime, and the promised pie reward is missing from the reward class, resulting in Henry receiving nothing upon completion.

**Player Experience:** Players will enjoy Matilda's consistent characterization as a frantic, perfectionist cook, and the task makes sense as the capstone to the hunting chain. However, players will be frustrated if they incur a trespassing bounty just trying to speak with her, and immersion will break when the heavily emphasized 'thick slices of pie' fail to appear in their inventory at hand-in.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **15.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **18.4** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **70.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot causality and character motivations are sound, but the missing physical reward creates a narrative-mechanical disconnect at the end. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Excellent. Information flows naturally without any unearned knowledge or cross-branch bleed. The minimal exposition path works seamlessly. |
| **Voice & Journal Fluency** | **4 / 5** | Matilda's voice is highly authentic to her stressed, working-class role. Henry is solid, though his abandon log is noticeably robotic and the generic opener misses an opportunity. |
| **1403 Bohemia & Bible Fit** | **3 / 5** | The tone and text fit the period well, but the quest violates the technical constraint regarding daily routines by placing the giver in an inaccessible private zone. |
| **Fun, Stakes & Agency** | **3 / 5** | It is a straightforward, functional fetch quest. While it lacks a twist or moral dilemma, the domestic stakes (ruining a feast) carry it adequately as the finale of a chain. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fit for a Lord*) | **`SYMPATHETIC`** | Splitting the source story's massive shopping list into a sequential chain of smaller quests is a smart, sympathetic adaptation that prevents journal bloat and fits the game's micro-quest structure. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The culinary details—roasting boar, wild boletus for gravy, and the rejection of stale market goods—perfectly align with period feast preparations and the high standards of a noble's table. |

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

### A. Requires Human Input (`2` issues)

- **[MAJOR] M04** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here's your ` — slate: 'several slices of her pie, cut thick, which keep a man fed longer than bread'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Matilda promises and hands over pie at the hand-in ('Here's your pie'), but `reward_class` is empty, so Henry receives nothing in his inventory.)
  - *Current text:* "Aye, these will do nicely. Saint Lawrence be praised, the high table is saved. Here's your pie, lad, it'll keep you fed longer than any bread."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Assign a food item GUID (e.g., a meat pie or pastry) to `reward_class`.
  - **Option 5:** Change the reward to groschen and update the dialogue and journal to reflect a coin payment.
- **[MINOR] M01** (reward_world) at `npc_quest_lines.routine_day`: Quest giver spends daytime inside a private/trespass zone (`giver kmis_woman_21 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Matilda spends her day in a private/trespass zone (kmis_areaRathausHub_2), meaning Henry cannot approach her to start or hand in the quest without committing a crime.)
  - **Option 1:** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.
  - **Option 2:** Add an outdoor `hail` bark + `welcome=1` household trespass exemption.
  - **Option 3:** Move Matilda's daytime loitering/eating routine to a public area of the keep, like the outer bailey or a public kitchen.
  - **Option 4:** Change the zone permissions for the kitchen area during the day so Henry is allowed to enter.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MINOR] L06** (voice_fluency) at `npc_quest_text.log_abandoned` (P3.12): The abandoned log is stiff and robotic ('I told Matilda Cross I would not be doing it after all.'), lacking Henry's typical wry shrug.
  - *Proposed Rewrite:* "I agreed to forage for Matilda's mushrooms, but I changed my mind. She'll just have to make do with the dried ones from the market."
- **[POLISH] L05** (voice_fluency) at `npc_quest_lines.give_up_reply` (P3.11): Matilda's reaction to Henry abandoning the quest ('So be it. I'll manage on my own.') is too calm for a frantic cook whose boar is turning.
  - *Proposed Rewrite:* "Saint Lawrence give me strength! Fine, go! I'll just serve the master graveyard dust and tell him it's your fault!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.greet_offer` (M02): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up greeting is empty, leaving an awkward silence before the dialogue menu opens.
  - *Proposed Rewrite:* "Christ almighty, where is that girl with the salt? And who are you?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.opener` (M03): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses a generic fallback opener instead of reacting to the cook's busy and stressed demeanor.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're in a hurry. Need a hand?"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Blocked by the giver's presence in a private zone during the day, and suffers from a missing reward item. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Blocked by the giver's presence in a private zone during the day, and suffers from a missing reward item. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **BROKEN** | Blocked by the giver's presence in a private zone. Contains a robotic abandon log and a bland giver reaction. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Matilda Cross | `kmis_woman_21` | Miskowitz | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Matilda Cross:** *"The boar's turning, but the gravies need wild boletus. The market only sells dried husks, and I can't step away from this hearth. Forage me a handful from the deep woods, and I'll pay you in thick slices of my pie."*
3. **Pick Choice:** `"What's so bad about the dried mushrooms from the market?"` → **Henry:** *"What's so bad about the dried mushrooms from the market?"*
4. **Matilda Cross:** *"They taste like graveyard dust and snap my custom blade! I wouldn't serve that rubbish to the dogs, let alone the master's high table."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Matilda Cross:** *"Saint Lawrence preserve us, finally some sense! Head past Prokop's yard, straight into the deep woods for a short walk, and check under the oldest oaks."*
7. **HUD Objective:** `Bring Matilda 3 boletus.`
8. **Journal Entry:** *"Matilda has the boar on the spit and needs 3 wild boletus for her gravies. I should look in the deep woods, since she refuses the dried husks from the market."*
9. **World Action:** Gather 3x boletus
10. **Opening Greeting (Matilda Cross):** *"Christ almighty, where are those boletus? The boar is turning and I can't wait all day!"*
11. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
12. **Matilda Cross:** *"Aye, these will do nicely. Saint Lawrence be praised, the high table is saved. Here's your pie, lad, it'll keep you fed longer than any bread."*
13. **Journal Entry:** *"I brought the mushrooms to Matilda. She gave me a few thick slices of her pie, which she claims will keep a man fed longer than bread."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"What's so bad about the dried mushrooms from the…"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest b4366797d0b5
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest b4366797d0b5 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest b4366797d0b5 --all-paths
```

