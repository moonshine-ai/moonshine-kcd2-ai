# The Last Straw (`c5dbd14588c4`) — Score: **71.0 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *By the Horns* (`bal-des-ardents`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `6` (`11/19` scripted sequences covered)
- **Follows**: `80b39a5accb7` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** A structurally sound and highly anticipated final fetch errand that directly sets up the 'Bal des Ardents' wildman set-piece. The class tension between the resentful farmer and the oblivious nobleman is excellent. However, the scene suffers from a major blocker where the promised costume is not physically delivered via `reward_class`, and an epistemic/mechanical clash where Thomas claims he 'already paid' for the straw despite the system handing Henry ten groschen to purchase it.

**Player Experience:** Players will feel the momentum building toward the rehearsal in the woods. The interaction with Godfrey provides a grounding moment of peasant reality (roof thatch and winter) contrasting with Thomas's frivolous masquerade. The paths are straightforward, but the unawarded costume at the end will cause player confusion if not fixed.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **15.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **71.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Motive and economic plausibility are solid, but the `pay_groschen` mechanic contradicts the giver's claim of having already paid. The missing physical reward drops the score. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Skipping the optional `more` question leaves a gap where Henry magically knows to ask for 'straw' (as Thomas only mentions 'winter flax' in the offer). Thomas claiming 'I paid for a bundle' while handing Henry the money creates a logic flaw. |
| **Voice & Journal Fluency** | **4 / 5** | NPC voices are strong, particularly Godfrey's resentment and Thomas's oblivious entitlement. The empty walk-up greet and generic opener pull the score down slightly. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent domestic stakes (thatch for a roof vs. a nobleman's jest) and a flawless gallows-humour death log. Completely compliant with world constraints. |
| **Fun, Stakes & Agency** | **4 / 5** | A strong capstone to the gathering chain. The friction with the stubborn farmer offers good agency and multiple resolution paths before the explosive payoff. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *By the Horns*) | **`SYMPATHETIC`** | A brilliant and completely faithful buildup to the wildman masquerade fire, seamlessly mapping the elements of the 1393 Bal des Ardents (pitch, tow/flax, costumes) onto Kuttenberg nobles. |
| **Primary Historical Grounding** (`1` linked source) | **`GROUNDED`** | Perfectly grounded. Charles VI's 'hommes sauvages' disaster is one of the most famous court tragedies of the era, and moving it to drunken Bohemian nobles in the woods is a superb 1403 adaptation. Godfrey's reference to standing in the shield wall against the Cumans fits the local military backdrop perfectly. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Jean Froissart, Chronicles Book IV & Michel Pintoin, Chronique du Religieux de Saint-Denis — The Bal des Ardents (28 January 1393)** (*Primary Period Work / Event*, 28 January 1393 · Hôtel Saint-Pol, Paris): Direct historical source: King Charles VI of France and five noblemen danced disguised as 'wild men' (hommes sauvages) in linen suits coated with pitch and frayed flax/tow; despite orders banning torches, Duke Louis of Orléans brought a lighted torch too close, burning four nobles to death while one survived by leaping into a wine vat.
  - *Citation:* Jean Froissart, Chroniques, Livre IV (c. 1400), ch. on the Hôtel Saint-Pol charivari; Michel Pintoin, Chronique du Religieux de Saint-Denis, Tome II (1392–1401), Book XIII, ch. 27. — [Primary Edition](https://en.wikipedia.org/wiki/Bal_des_Ardents)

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
            <h3>Jean Froissart, Chronicles Book IV &amp; Michel Pintoin, Chronique du Religieux de Saint-Denis — The Bal des Ardents (28 January 1393)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">28 January 1393 · Hôtel Saint-Pol, Paris</p>
          <p>Direct historical source: King Charles VI of France and five noblemen danced disguised as &#x27;wild men&#x27; (hommes sauvages) in linen suits coated with pitch and frayed flax/tow; despite orders banning torches, Duke Louis of Orléans brought a lighted torch too close, burning four nobles to death while one survived by leaping into a wine vat.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Jean Froissart, Chroniques, Livre IV (c. 1400), ch. on the Hôtel Saint-Pol charivari; Michel Pintoin, Chronique du Religieux de Saint-Denis, Tome II (1392–1401), Book XIII, ch. 27.</span>
            <span class="source-links"><a href="https://en.wikipedia.org/wiki/Bal_des_Ardents" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] M03** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here is your ` — slate: "a wildman's costume of his own, pitch and tow, to wear at the rehearsal"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Thomas says 'Here is your wildman suit', but `reward_class` is empty and `reward_groschen=0`, meaning the player receives absolutely nothing in their inventory upon completion.)
  - *Current text:* "By Saint Wenceslas, we have everything! Here is your wildman suit, lad. Keep it away from open flames, mind you. Meet us in the woods for the rehearsal."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Assign the Wildman Costume and Pitch/Tow item GUIDs to `reward_class` so the player physically receives them here.
  - **Option 5:** If the costume is only meant to be automatically equipped by the engine during the subsequent rehearsal scene, rewrite `thanks` to say: 'By Saint Wenceslas, we have everything! We will have your wildman suit ready at the rehearsal. Keep it away from open flames, mind you. Meet us in the woods...'

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L02** (epistemic) at `npc_quest_text.offer` (npc_quest_text.offer): Thomas claims 'I paid for a bundle', which contradicts the mechanic where the system gives Henry 10 groschen to buy it. It also omits 'straw', causing an epistemic jump if the player skips the optional `more` question.
  - *Proposed Rewrite:* "You have the feathers! Now I need winter flax and straw from Godfrey at Lorec to weave our masks. I have ten groschen here for his best bundle. Fetch it before he uses it, and you'll get your own costume and a place at our rehearsal."
- **[MINOR] L03** (epistemic) at `npc_quest_lines.open` (npc_quest_lines.open): Henry says Thomas sent him for 'his bundle', which implies Thomas already owns it rather than Henry coming to negotiate/buy it.
  - *Proposed Rewrite:* "Thomas of Bohunowitz sent me to get a bundle of flax and straw from you."
- **[POLISH] L04** (voice_fluency) at `npc_quest_lines.persuade` (npc_quest_lines.persuade): Henry's persuasion ('tear up your vineyard') is a threat of property violence. Speech checks in KCD2 typically appeal to social pressure, while Dread checks (Intimidate) handle direct threats.
  - *Proposed Rewrite:* "Thomas is a nobleman, and he's not used to being told no. Do you really want to make an enemy of him and his friends over some straw?"
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up `greet_offer` sequence is completely empty, resulting in a silent transition to the dialogue menu.
  - *Proposed Rewrite:* "Henry! Over here. We are almost ready."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — The opener uses the generic fallback instead of a context-aware hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "Do you have everything you need for the masquerade now?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Thomas of Bohunowitz"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Godfrey"]
    Target -- "persuade" --> TurnIn["Return to Thomas of Bohunowitz"]
    Target -- "threaten" --> TurnIn["Return to Thomas of Bohunowitz"]
    Target -- "pay" --> TurnIn["Return to Thomas of Bohunowitz"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Thomas claims he 'paid for a bundle', yet Henry must negotiate for it. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Epistemic slip: Thomas only mentions 'winter flax' in the offer, but the log and objective assume Henry knows he also needs 'straw'. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Inherits the same offer/mechanic contradiction. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threat escalations read well and fit the characters. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Henry pays 10 groschen for something Thomas explicitly claimed he already paid for. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Thomas of Bohunowitz | `kkut_extras_man_150` | Kuttenberg | `(3035.1, 761.7, 56.5)` | `#player:SetWorldPos({x=3035.1, y=761.7, z=56.5})` |
| **target** | Godfrey | `klor_man_23` | Lorec | `(3385.6, 957.3, 40.1)` | `#player:SetWorldPos({x=3385.6, y=957.3, z=40.1})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Thomas of Bohunowitz:** *"You have the feathers! I need my winter flax from Godfrey at Lorec. I paid for a bundle to weave our masks! Fetch it before he uses it, and you'll get your own costume, pitch and tow, and a place at our rehearsal."*
3. **Pick Choice:** `"Why do you need his straw in particular?"` → **Henry:** *"Why do you need his straw in particular?"*
4. **Thomas of Bohunowitz:** *"Because it's the longest and driest flax in Lorec. Any other would snap when we weave it, and a balding wildman won't frighten the maidens."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Thomas of Bohunowitz:** *"Splendid! Head north to the Monastery Vineyard. You'll find him in the meadow just south of the well, probably complaining about something."*
7. **HUD Objective:** `Get the flax and straw from Godfrey.`
8. **Journal Entry:** *"Thomas wants to weave flax and straw into his wildman masks to finish them. I need to go down to the Lorec vineyards and get a bundle off a farmer named Godfrey."*
9. **Pick Choice:** `"Thomas of Bohunowitz sent me for his bundle of flax and straw."` → **Henry:** *"Thomas of Bohunowitz sent me for his bundle of flax and straw."*
10. **Godfrey:** *"Every strand of that flax was meant for my own roof. I'll not freeze this winter for some young lord's drunken jest."*
11. **Pick Choice:** `"You don't want Thomas sending his friends down here to tear up your vineyard."` → **Henry:** *"You don't want Thomas sending his friends down here to tear up your vineyard."*
12. **Godfrey:** *"Sakra. Fine. Take it. I don't need any more trouble from you lot."*
13. **Journal Entry:** *"I have the bundle of flax and straw from Godfrey. I should take it back to Thomas of Bohunowitz."*
14. **Opening Greeting (Thomas of Bohunowitz):** *"Do you have the flax from Godfrey? The rehearsal draws near and I can't wait much longer!"*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Thomas of Bohunowitz:** *"By Saint Wenceslas, we have everything! Here is your wildman suit, lad. Keep it away from open flames, mind you. Meet us in the woods for the rehearsal."*
17. **Journal Entry:** *"I managed to talk Godfrey into handing over the bundle of flax and straw, even though he wasn't happy about it."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Thomas of Bohunowitz sent me for his bundle of f…"` → `"You don't want Thomas sending his friends down h…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why do you need his straw in particular?"` → `"I'll help you."` → `"Thomas of Bohunowitz sent me for his bundle of f…"` → `"You don't want Thomas sending his friends down h…"` → `"Hand over the straw, or I'll break that pitchfor…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why do you need his straw in particular?"` → `"I'll help you."` → `"Thomas of Bohunowitz sent me for his bundle of f…"` → `"Hand over the straw, or I'll break that pitchfor…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why do you need his straw in particular?"` → `"I'll help you."` → `"Thomas of Bohunowitz sent me for his bundle of f…"` → `"I'll pay for your trouble. Will this silver cove…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why do you need his straw in particular?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest c5dbd14588c4
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest c5dbd14588c4 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest c5dbd14588c4 --all-paths
```

