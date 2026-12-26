# Thick as Pitch (`9284cd53f7fe`) — Score: **62.0 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *By the Horns* (`bal-des-ardents`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`12/22` scripted sequences covered)
- **Follows**: `cc9015310bd4` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest is a solid, historically grounded continuation of the 'Bal des Ardents' masquerade chain, accurately sourcing pitch for the wildman costumes. However, it suffers from a critical logic blocker where failing to intimidate the woodworker magically rewards Henry with the pitch anyway. There are also minor issues with repetitive dialogue (copying a line from the previous quest) and awkward conversational stitching when chaining into the next quest.

**Player Experience:** Players will enjoy the escalating absurdity of the noblemen's demands and the grounded, stubborn reactions of the tradesmen they are exploiting. The historical texture is excellent. However, players who fail the intimidation check will be confused when the woodworker threatens them with a mallet, only for the game to instantly hand them the pitch and update the journal as if they had successfully frightened him.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **17.4** | 30.0 |
| Character Voice & 1403 Period Craft | **20.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **62.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The narrative logic breaks completely on the `threaten_no` path, where Oswald refuses to be intimidated but Henry receives the pitch anyway without a fight. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Information flow is generally clean, but the journal falsely claims Henry frightened the woodworker on the path where the intimidation check actually failed. |
| **Voice & Journal Fluency** | **3 / 5** | Oswald's refusal line is a near-exact copy of Kunz's refusal line from the previous quest, and Thomas's transition into the next quest's offer is redundant. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent use of 1403 Kuttenberg locations, class dynamics (nobles exploiting tradesmen), and historically accurate materials for the masquerade. |
| **Fun, Stakes & Agency** | **4 / 5** | A straightforward but engaging fetch step with a clear, relatable reason for the target to refuse the noble's demand. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *By the Horns*) | **`SYMPATHETIC`** | Perfectly captures the gathering of materials for the historical wildman costumes, breaking the source story's shopping list into sequential, character-driven fetch tasks. |
| **Primary Historical Grounding** (`1` linked source) | **`GROUNDED`** | Accurately references the pitch and linen used in the tragic 1393 Bal des Ardents charivari. |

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

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.Skald Graph` (P3.14): The `threaten_no` dialogue branch (where Oswald refuses to be intimidated) incorrectly flows directly into Henry receiving the pitch (`log_handed`) without triggering a fistfight or failure state. The journal then falsely claims 'I frightened the woodworker into giving me the pitch'.
  - **Option 1:** Wire `threaten_no` to trigger an unarmed combat (beat) sequence, only granting the pitch if Henry wins.
  - **Option 2:** Wire `threaten_no` to a failure state where Henry does not get the pitch, forcing him to use `pay` or `steal`.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MINOR] L02** (voice_fluency) at `npc_quest_lines.refuse` (P1.10): Oswald's `refuse` line ('wasted on a young lord's jest without seeing some silver first') is a near-exact copy of Kunz's `refuse` line from the predecessor quest.
  - *Proposed Rewrite:* "I spent half the day in the woods boiling that sap. If that young fop thinks he can just take a tradesman's hard work for his little games without paying, he's got another think coming."
- **[MINOR] L03** (voice_fluency) at `npc_quest_text.offer` (P1.17): When chaining immediately into the next quest, Thomas's `offer` line starts with 'You handled that pitch well!', which is redundant because he just thanked Henry for the pitch in the preceding `thanks` line.
  - *Proposed Rewrite:* "Now I need a vast sack of goose feathers from Adam the huntsman in Bylany for our shag. Fetch them, and I'll teach you about the local families... whose debts are calling, and which brother holds the purse."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty response.
  - *Proposed Rewrite:* "Ah, the very man! Come here, lad, we're not done yet!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses generic fallback `opener` instead of reacting to the hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "What's next for this costume of yours?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Thomas of Bohunowitz"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Oswald Petzold"]
    Target -- "persuade" --> TurnIn["Return to Thomas of Bohunowitz"]
    Target -- "threaten" --> TurnIn["Return to Thomas of Bohunowitz"]
    Target -- "pay" --> TurnIn["Return to Thomas of Bohunowitz"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean exposition and successful persuasion. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Works well; Henry already knows Thomas is a noble from the previous quest. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Threaten fails, Oswald refuses, but Henry magically receives the pitch and the journal claims he successfully frightened Oswald. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Successful intimidation works as intended. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Paying out of pocket for a noble's favor is mechanically sound and fits the setting. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Thomas of Bohunowitz | `kkut_extras_man_150` | Kuttenberg | `(3035.1, 761.7, 56.5)` | `#player:SetWorldPos({x=3035.1, y=761.7, z=56.5})` |
| **target** | Oswald Petzold | `kkut_extras_man_63` | Kuttenberg | `(2981.9, 891.0, 64.8)` | `#player:SetWorldPos({x=2981.9, y=891.0, z=64.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Thomas of Bohunowitz:** *"The horns are perfect! Now I need sticky pitch to bind the hair to our linen. I sent to Oswald Petzold for a pot of it, but the cur kept it. Fetch it, and I'll put a word in the right ear for you."*
3. **Pick Choice:** `"Why did he refuse to hand it over?"` → **Henry:** *"Why did he refuse to hand it over?"*
4. **Thomas of Bohunowitz:** *"He whines about how long it took to boil the sap down in the woods. The man has no respect for his betters."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Thomas of Bohunowitz:** *"Excellent! You'll find the stubborn fool working his wood by the merchant's house. It's just a short walk up the street from here."*
7. **HUD Objective:** `Get the pot of pitch from Oswald Petzold.`
8. **Journal Entry:** *"Thomas needs sticky pitch to bind his mummer's costumes. I have to fetch it from a woodworker named Oswald down in the artisans' quarter."*
9. **Pick Choice:** `"I'm here for the pitch Thomas asked for."` → **Henry:** *"I'm here for the pitch Thomas asked for."*
10. **Oswald Petzold:** *"I spent half the day in the woods boiling that sap, and I won't see it wasted on a young lord's jest without seeing some silver first."*
11. **Pick Choice:** `"Thomas is a nobleman. It wouldn't do to anger him."` → **Henry:** *"Thomas is a nobleman. It wouldn't do to anger him."*
12. **Oswald Petzold:** *"Fine. Take the damned bucket. I've got enough grief without a lord's men breaking my door down."*
13. **Journal Entry:** *"I have the pitch from Oswald Petzold. I should take it back to Thomas of Bohunowitz."*
14. **Opening Greeting (Thomas of Bohunowitz):** *"Have you wrested my pitch from that scoundrel Petzold yet? We can't finish our masks until you do."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Thomas of Bohunowitz:** *"Excellent! Just smell that resin. The ladies will faint at the sight of us! I haven't forgotten my promise, lad. If you ever need a door opened, use my name."*
17. **Thomas of Bohunowitz:** *"You handled that pitch well! Now I need a vast sack of goose feathers from Adam the huntsman in Bylany for our shag. Fetch them, and I'll teach you about the local families... whose debts are calling, and which brother holds the purse."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Thomas of Bohunowitz:** *"Splendid! You'll find the lad at the big estate in Bylany. Just head south-west out of town past the mill and look for the largest yard."*
20. **Journal Entry:** *"I managed to talk Oswald into handing over the pitch so Thomas could have it."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm here for the pitch Thomas asked for."` → `"Thomas is a nobleman. It wouldn't do to anger hi…"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why did he refuse to hand it over?"` → `"I'll help you."` → `"I'm here for the pitch Thomas asked for."` → `"Thomas is a nobleman. It wouldn't do to anger hi…"` → `"Hand over the bucket now, or I'll beat it out of…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why did he refuse to hand it over?"` → `"I'll help you."` → `"I'm here for the pitch Thomas asked for."` → `"Hand over the bucket now, or I'll beat it out of…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why did he refuse to hand it over?"` → `"I'll help you."` → `"I'm here for the pitch Thomas asked for."` → `"I'll pay you for your trouble, just give me the …"` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why did he refuse to hand it over?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 9284cd53f7fe
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9284cd53f7fe --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9284cd53f7fe --all-paths
```

