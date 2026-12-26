# Plucking the Goose (`80b39a5accb7`) — Score: **78.0 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *By the Horns* (`bal-des-ardents`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `6` (`12/22` scripted sequences covered)
- **Follows**: `9284cd53f7fe` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The third fetch quest in the 'By the Horns' chain functions cleanly but suffers from a repetitive structure and a highly underwhelming 'lore' reward. The dialogue is mostly solid, but the promised gossip about local families is delivered as a vague, unnamed throwaway line. Rewriting the reward to reference the Marsh family from the metadata significantly improves the payoff.

**Player Experience:** Players will find this a straightforward continuation of the costume-building chain. The interactions with Adam are standard but effective. However, the original lore reward feels like a placeholder, which might frustrate players expecting actual useful gossip. The updated text provides a much more satisfying and grounded piece of world-building.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **78.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The logic of gathering materials in secret holds up, though the repetitive nature of the chain (fetch item, holder wants money, persuade/pay) is slightly tedious. The original lore reward was too vague to make sense as a real reward. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | No epistemic leaks. Henry only knows about the need for secrecy if he asks the optional 'more' question, and the journal logs accurately reflect the chosen resolution path. |
| **Voice & Journal Fluency** | **4 / 5** | Voice is generally good, though some of Henry's lines ('I have what you asked for', 'I'm here for the sack') are a bit stiff and generic. Adam's dialogue fits his character well. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent use of landmarks ('south-west out of town past the mill'), appropriate class dynamics between the huntsman and the nobleman, and accurate period swearing ('Sakra'). |
| **Fun, Stakes & Agency** | **3 / 5** | As the third identical fetch quest in a row, the mechanical engagement is low. The primary motivation is seeing the final masquerade, but the immediate reward (gossip) needs to be strong to compensate for the repetitive task. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *By the Horns*) | **`SYMPATHETIC`** | The quest faithfully executes the writer brief's instruction to split the costume gathering into four distinct trips, maintaining the secrecy and the specific materials (pitch, feathers, flax) required for the wildman suits. |
| **Primary Historical Grounding** (`1` linked source) | **`GROUNDED`** | The materials for the wildman costume (pitch and goose feathers) directly mirror the historical accounts of the Bal des Ardents (linen coated with pitch and frayed flax/feathers). |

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

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`9` issues)

- **[MAJOR] L01** (reward_world) at `npc_quest_text.thanks` (npc_quest_text.thanks): The promised 'lore' reward is a vague, unnamed throwaway line ('the elder brother holds the purse, but the younger has the gambling debts') that feels like a placeholder and provides no actual world texture.
  - *Proposed Rewrite:* "Excellent work, lad! The ladies will swoon. Now, as promised: if you ever need a favour from the Marsh family, ignore old Nicholas. It's his son William who has the gambling debts—slip him a few groschen and he'll stamp any writ you like."
- **[MINOR] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty response, causing the giver to stay silent before the choice menu.
  - *Proposed Rewrite:* "Ah, my discreet friend! I have another task for you."
- **[MINOR] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses generic fallback `opener` instead of reacting to the ongoing costume-building context.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "What else do you need for this masquerade?"
- **[POLISH] L04** (voice_fluency) at `npc_quest_lines.log_handed` (npc_quest_lines.log_handed): Grammar mismatch: 'I have the goose feathers... I should take it back' (plural noun, singular pronoun).
  - *Proposed Rewrite:* "I have the goose feathers from Adam. I should take them back to Thomas of Bohunowitz."
- **[POLISH] L05** (voice_fluency) at `npc_quest_lines.open` (npc_quest_lines.open): Henry's opening line to Adam is a bit stiff and robotic.
  - *Proposed Rewrite:* "Lord Thomas sent me for that sack of goose feathers."
- **[POLISH] L06** (voice_fluency) at `npc_quest_lines.report` (npc_quest_lines.report): Generic hand-in line.
  - *Proposed Rewrite:* "I've brought the feathers."
- **[POLISH] L07** (reward_world) at `npc_quest_lines.log_completed_persuaded` (npc_quest_lines.log_completed_persuaded): The completed logs do not mention that Henry received the promised gossip reward.
  - *Proposed Rewrite:* "I managed to talk Adam into handing over the sack of goose feathers without a fuss, so Thomas can finish his wildman costume. He paid me with some useful gossip about the local lords."
- **[POLISH] L08** (reward_world) at `npc_quest_lines.log_completed_threatened` (npc_quest_lines.log_completed_threatened): The completed logs do not mention that Henry received the promised gossip reward.
  - *Proposed Rewrite:* "I threatened to beat Adam black and blue, and he handed over the feathers. He wasn't happy about it, but I got what Thomas wanted, and Thomas paid me with some useful gossip."
- **[POLISH] L09** (reward_world) at `npc_quest_lines.log_completed_paid` (npc_quest_lines.log_completed_paid): The completed logs do not mention that Henry received the promised gossip reward.
  - *Proposed Rewrite:* "I paid Adam some silver for his trouble and he handed over the sack of goose feathers. Thomas was pleased and paid me with some useful gossip."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Thomas of Bohunowitz"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Adam"]
    Target -- "persuade" --> TurnIn["Return to Thomas of Bohunowitz"]
    Target -- "threaten" --> TurnIn["Return to Thomas of Bohunowitz"]
    Target -- "pay" --> TurnIn["Return to Thomas of Bohunowitz"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean path. The lore reward in the thanks line needs fleshing out. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Clean. Henry doesn't magically know about the secrecy requirement. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Fallback to threaten works smoothly. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threaten path is functional and in character. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Pay path works well. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Abandon path is clean. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Thomas of Bohunowitz | `kkut_extras_man_150` | Kuttenberg | `(3035.1, 761.7, 56.5)` | `#player:SetWorldPos({x=3035.1, y=761.7, z=56.5})` |
| **target** | Adam | `kbyl_man_17` | Bylany | `(1770.9, 1109.4, 101.9)` | `#player:SetWorldPos({x=1770.9, y=1109.4, z=101.9})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Thomas of Bohunowitz:** *"You handled that pitch well! Now I need a vast sack of goose feathers from Adam the huntsman in Bylany for our shag. Fetch them, and I'll teach you about the local families... whose debts are calling, and which brother holds the purse."*
3. **Pick Choice:** `"Why not send one of your own men for them?"` → **Henry:** *"Why not send one of your own men for them?"*
4. **Thomas of Bohunowitz:** *"My household gossips like fishwives! If I send my own servant, the whole town will know about our grand jest before vespers. This requires absolute secrecy."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Thomas of Bohunowitz:** *"Splendid! You'll find the lad at the big estate in Bylany. Just head south-west out of town past the mill and look for the largest yard."*
7. **HUD Objective:** `Get the sack of goose feathers from Adam.`
8. **Journal Entry:** *"Thomas of Bohunowitz wants a vast sack of goose feathers to stick to his costume. I have to go out to the estate in Bylany and get them from a young huntsman named Adam."*
9. **Pick Choice:** `"I'm here for the sack of goose feathers for Thomas."` → **Henry:** *"I'm here for the sack of goose feathers for Thomas."*
10. **Adam:** *"Aye, I have them, but I'm not handing them over for nothing. Plucking that many birds took hours of filthy labour, and I need the silver."*
11. **Pick Choice:** `"Thomas is a nobleman. You don't want to make an enemy of him over some feathers."` → **Henry:** *"Thomas is a nobleman. You don't want to make an enemy of him over some feathers."*
12. **Adam:** *"Sakra. Fine. Take the bloody sack. I don't need the bailiff sniffing around my yard because some lord got his pride hurt."*
13. **Journal Entry:** *"I have the goose feathers from Adam. I should take it back to Thomas of Bohunowitz."*
14. **Opening Greeting (Thomas of Bohunowitz):** *"Speak up, man! Have you seen Adam the huntsman and secured my feathers?"*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Thomas of Bohunowitz:** *"Excellent work, lad! The ladies will swoon. Now, about those families, the elder brother holds the purse, but the younger has the gambling debts. Speak to him."*
17. **Thomas of Bohunowitz:** *"You have the feathers! I need my winter flax from Godfrey at Lorec. I paid for a bundle to weave our masks! Fetch it before he uses it, and you'll get your own costume, pitch and tow, and a place at our rehearsal."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Thomas of Bohunowitz:** *"Splendid! Head north to the Monastery Vineyard. You'll find him in the meadow just south of the well, probably complaining about something."*
20. **Journal Entry:** *"I managed to talk Adam into handing over the sack of goose feathers without a fuss, so Thomas can finish his wildman costume."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm here for the sack of goose feathers for Thom…"` → `"Thomas is a nobleman. You don't want to make an …"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why not send one of your own men for them?"` → `"I'll help you."` → `"I'm here for the sack of goose feathers for Thom…"` → `"Thomas is a nobleman. You don't want to make an …"` → `"Give me the sack right now, or I'll beat you bla…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why not send one of your own men for them?"` → `"I'll help you."` → `"I'm here for the sack of goose feathers for Thom…"` → `"Give me the sack right now, or I'll beat you bla…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why not send one of your own men for them?"` → `"I'll help you."` → `"I'm here for the sack of goose feathers for Thom…"` → `"I'll pay for your trouble. Here's some silver."` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why not send one of your own men for them?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 80b39a5accb7
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 80b39a5accb7 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 80b39a5accb7 --all-paths
```

