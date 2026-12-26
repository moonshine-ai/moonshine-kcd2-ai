# A Gentleman's Word (`264c9b0cae91`) — Score: **76.9 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Gentleman's Word* (`a-knave-by-birth`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `7` (`14/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest 'A Gentleman's Word' is a strong, historically grounded adaptation of its source material, successfully capturing the tension between noble pride and tradesman pragmatism. The characters have distinct voices, and the dilemma of a noble refusing to pay for labor while needing his lineage proof works beautifully within the KCD2 framework. However, a major issue exists with a promised physical reward (hat and gloves) failing to transfer due to an empty `reward_class`, and there are minor conversational stitching bugs on the mediation (broker) path.

**Player Experience:** Players will enjoy dealing with Geoffrey's haughty but impoverished demands and Erhard's stubborn insistence on being paid. The dialogue is snappy and well-characterized. The multiple resolution paths (pay, persuade, threaten, or mediate an apology) offer excellent player agency. The experience is slightly marred if they notice that Geoffrey's promised hat and gloves don't actually appear in their inventory, and the conversational loop when returning to Erhard during the mediation path feels a bit robotic.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **15.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **76.9** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot causality is sound and the dispute is well-constructed. However, the empty `reward_class` completely undermines the narrative climax where Geoffrey explicitly hands over a hat and gloves. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Generally excellent. Even on the minimal exposition path, the scribe cleanly provides the missing context (the unpaid wages) before Henry acts. However, the broker path forces Henry and Erhard to repeat their initial greeting and refusal verbatim, breaking conversational continuity. |
| **Voice & Journal Fluency** | **5 / 5** | Superb character voices. Erhard's clipped, practical dialogue ('Coin is coin', 'A seal is a man's blood') contrasts perfectly with Geoffrey's aristocratic entitlement ('suffer these indignities', 'insolent scribe'). The gallows humor in the giver-dead log is flawless. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | The tone, moral latitude, and local flavor (Italian Court) are excellent. A minor deduction for using a pure compass bearing ('north-east of my door') in the directions, which violates the landmark-only navigation rule. |
| **Fun, Stakes & Agency** | **4 / 5** | The 'hear both sides' structure is highly engaging, as neither character is entirely in the right. The player has genuine agency in how to resolve the dispute, though the mechanical reward failure dampens the final payoff. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *A Gentleman's Word*) | **`SYMPATHETIC`** | The quest perfectly preserves the core character dynamics and historical honor stakes (the insult of being called a knave). While the engine adaptation drops the option to deliver the letter to the insulter, this is an acceptable, documented scope compression that maintains the emotional heart of the dispute. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The dispute over a sealed letter of lineage to counter defamation (as seen in the 1405 Kuneš/Vaník record) is historically accurate. References to Michaelmas, the Italian Court, and the value of a physical wax seal ('a man's blood poured in wax') firmly anchor the quest in 1403 Kuttenberg. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `retrieve` of a custom letter from the scribe with all four paths, then a `deliver` whose destination Henry chooses. The letter can carry a few lines of real text and a forged look if the scribe is right; that fact is fixed at generation and only the completed logs know it. No duel.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Royal registers 1361–1480 (#7056)** (*Direct Bohemian Archival Record*, 1405 · Bohemia / Moravia): Kuneš of Olbramovice publicly defames Vaník, calling him a knave and claiming he is not of noble birth.
  - *Citation:* Sedláček, August, Zbytky register králů římských a českých z let 1361-1480 (1914), p. 73 [Record #7056]. — [Primary Edition](https://www.rbmonline.cz/portal/book/215?lpage=73) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/215/73.jpg)
  - *Primary Excerpt (trans.):* "because Kuneš z Olbramovic publicly accused him of knavery and that he supposedly does not come from a squirely family"
- **Jičín town court 1362–1407 (#5851)** (*Direct Bohemian Archival Record*, 1396 · Hradec Králové (Grecz Regine)): Adamecz, a citizen of Hradec Králové, formally declares a final, uncoerced settlement of his disputes with the mayor and other townsmen, dropping all lawsuits he had initiated in the district's land tables.
  - *Citation:* Menčík, Ferdinand, Soudní kniha města Jičína : od roku 1362 do roku 1407 / Liber iudicii civitatis Jičínensis : ab anno 1362 usque ad annum 1407 (1898), p. 267 [Record #5851]. — [Primary Edition](https://www.rbmonline.cz/portal/book/868?lpage=267) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/868/275.jpg)
  - *Primary Excerpt (trans.):* "I, Adamecz, citizen in Grecz Regine, protest in the present book, that I have made a complete and final concord reasonably, benevolently, not coerced, through Johannes Dubrawecz, then burgrave in Škala, general arbiter between me and my friends or relations..."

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
            <h3>Royal registers 1361–1480 (#7056)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1405 · Bohemia / Moravia</p>
          <p>Kuneš of Olbramovice publicly defames Vaník, calling him a knave and claiming he is not of noble birth.</p>
          <blockquote class="source-quote">&ldquo;because Kuneš z Olbramovic publicly accused him of knavery and that he supposedly does not come from a squirely family&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Sedláček, August, Zbytky register králů římských a českých z let 1361-1480 (1914), p. 73 [Record #7056].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/215?lpage=73" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/215/73.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Jičín town court 1362–1407 (#5851)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1396 · Hradec Králové (Grecz Regine)</p>
          <p>Adamecz, a citizen of Hradec Králové, formally declares a final, uncoerced settlement of his disputes with the mayor and other townsmen, dropping all lawsuits he had initiated in the district&#x27;s land tables.</p>
          <blockquote class="source-quote">&ldquo;I, Adamecz, citizen in Grecz Regine, protest in the present book, that I have made a complete and final concord reasonably, benevolently, not coerced, through Johannes Dubrawecz, then burgrave in Škala, general arbiter between me and my friends or relations, whatever blood-rel...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Menčík, Ferdinand, Soudní kniha města Jičína : od roku 1362 do roku 1407 / Liber iudicii civitatis Jičínensis : ab anno 1362 usque ad annum 1407 (1898), p. 267 [Record #5851].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/868?lpage=267" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/868/275.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] M03** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here is the ` — slate: 'a fine hat and a pair of gloves he no longer wears, the sort a man is noticed in'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Geoffrey explicitly promises and says he is handing over 'a fine hat and gloves', but `reward_class` is empty and `reward_groschen=0`, meaning the player receives absolutely nothing in their inventory.)
  - *Current text:* "Ah, my family's seal! You have done a gentleman a great service today. Here is the hat and the gloves I promised you."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Assign an appropriate clothing item GUID (e.g., a noble's hat/chausses) to `reward_class`.
  - **Option 5:** Change `reward_groschen` to 40 and rewrite the `offer` and `thanks` dialogue to offer silver instead of old clothes.
- **[MINOR] L02** (epistemic) at `npc_quest_lines.brokered` (npc_quest_lines.brokered): Conversational stitching loop: In the `broker` path, when Henry returns to Erhard with Geoffrey's apology, the graph forces them to repeat `open` ('I've come for Geoffrey's sealed letter') and `refuse` ('He brought empty hands...') exactly as if they had never spoken.
  - **Option 1:** Create a dedicated `return_brokered` entry point in Erhard's root dialogue that bypasses `open` -> `refuse` if Henry has secured the apology.
  - **Option 2:** Add a condition to `open`/`refuse` that triggers alternate 'Welcome back' dialogue when the quest is in the brokering state.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MINOR] L05** (bible_period) at `npc_quest_lines.agreed` (npc_quest_lines.agreed): Directions use a compass bearing ('just a short walk north-east of my door here'), which violates the 'never compass bearings alone' guideline.
  - *Proposed Rewrite:* "Excellent. You'll find that insolent scribe near Town Hall Street, by the Italian Court. Bring my seal back swiftly, lad."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up `greet_offer` sequence has an empty string, meaning the giver stares silently before the choice menu appears.
  - *Proposed Rewrite:* "<sigh> To be treated like a commoner by these grubbing burghers..."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses the generic fallback opener ('Is there anything I can help you with?') instead of responding to the giver's noble status or visible annoyance.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like a man with a grievance, My Lord. Is there something I can do?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Geoffrey of Danemark"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Erhard Dietrich"]
    Target -- "persuade" --> TurnIn["Return to Geoffrey of Danemark"]
    Target -- "threaten" --> TurnIn["Return to Geoffrey of Danemark"]
    Target -- "pay" --> TurnIn["Return to Geoffrey of Danemark"]
    Target -- "broker" --> Apology["Geoffrey of Danemark: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth flow, solid persuasion logic. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Epistemic hygiene holds up because Erhard volunteers the missing context. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Natural fallback to threats. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threats fit Henry's available repertoire. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **PASS** | Clean resolution. Dialogue avoids specifying the exact groschen amount, masking the 30 vs 20 lore/mechanic discrepancy. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Conversational stitching error: Henry and Erhard repeat the `open` and `refuse` lines exactly when Henry returns from Geoffrey with the apology. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandon flow. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Geoffrey of Danemark | `kkut_additive_man_218` | Kuttenberg | `(2957.5, 758.4, 58.0)` | `#player:SetWorldPos({x=2957.5, y=758.4, z=58.0})` |
| **target** | Erhard Dietrich | `kkut_additive_man_7` | Kuttenberg | `(3120.7, 734.0, 54.8)` | `#player:SetWorldPos({x=3120.7, y=734.0, z=54.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Geoffrey of Danemark:** *"Erhard the scribe locked my family's sealed letter of lineage in his chest. Without it, I can't prove my birth against insults at the Court. Retrieve it, and I'll give you a fine hat and gloves I no longer wear."*
3. **Pick Choice:** `"Why did the scribe lock your letter away?"` → **Henry:** *"Why did the scribe lock your letter away?"*
4. **Geoffrey of Danemark:** *"I engaged him to draft a copy last autumn. Instead of accepting a gentleman's promise of later payment, the stubborn fool seized my property out of spite."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Geoffrey of Danemark:** *"Excellent. You'll find that insolent scribe near Town Hall Street, just a short walk north-east of my door here. Bring my seal back swiftly, lad."*
7. **HUD Objective:** `Get the sealed letter from Erhard.`
8. **Journal Entry:** *"Geoffrey of Danemark needs his family's sealed letter back to prove his noble birth. It's currently held by Erhard, a scribe at the Italian Court."*
9. **Pick Choice:** `"I've come for Geoffrey's sealed letter."` → **Henry:** *"I've come for Geoffrey's sealed letter."*
10. **Erhard Dietrich:** *"He brought empty hands for the copy last Michaelmas. The letter stays locked up until he admits he tried to cheat a working man out of his wages."*
11. **Pick Choice:** `"You've kept it long enough. A seal is a nobleman's proof, and it does you no good locked away in a box."` → **Henry:** *"You've kept it long enough. A seal is a nobleman's proof, and it does you no good locked away in a box."*
12. **Erhard Dietrich:** *"Fine, take it. The parchment isn't worth the ache in my head from arguing about it."*
13. **Journal Entry:** *"I have the sealed letter from Erhard Dietrich. I should take it back to Geoffrey of Danemark."*
14. **Opening Greeting (Geoffrey of Danemark):** *"Well? Have you retrieved my letter from that insolent scribe yet, or must I continue to suffer these indignities at Court?"*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Geoffrey of Danemark:** *"Ah, my family's seal! You have done a gentleman a great service today. Here is the hat and the gloves I promised you."*
17. **Journal Entry:** *"I managed to talk the stubborn scribe into handing over the sealed letter. I brought it back to Geoffrey, who gave me a fine hat and gloves."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I've come for Geoffrey's sealed letter."` → `"You've kept it long enough. A seal is a nobleman…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why did the scribe lock your letter away?"` → `"I'll help you."` → `"I've come for Geoffrey's sealed letter."` → `"You've kept it long enough. A seal is a nobleman…"` → `"Open the chest and give me the letter, or I'll s…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why did the scribe lock your letter away?"` → `"I'll help you."` → `"I've come for Geoffrey's sealed letter."` → `"Open the chest and give me the letter, or I'll s…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"Is there anything I can help you with?"` → `"Why did the scribe lock your letter away?"` → `"I'll help you."` → `"I've come for Geoffrey's sealed letter."` → `"I have some silver here. Will this cover his deb…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"Why did the scribe lock your letter away?"` → `"I'll help you."` → `"I've come for Geoffrey's sealed letter."` → `"What if Geoffrey admits he was wrong to withhold…"` → `"Erhard says you must admit you tried to cheat a …"` → `"I've come for Geoffrey's sealed letter."` → `"Geoffrey admits he tried to cheat you out of you…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why did the scribe lock your letter away?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 264c9b0cae91
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 264c9b0cae91 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 264c9b0cae91 --all-paths
```

