# By the Horns (`cc9015310bd4`) — Score: **74.7 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *By the Horns* (`bal-des-ardents`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `6` (`12/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest 'By the Horns' is a highly faithful and entertaining adaptation of the Bal des Ardents historical event, cleverly structured as the first link in a multi-part chain. The dialogue establishes a fun class tension between the snooty, grandstanding young nobleman and the stubborn, pragmatic herdsman. The primary flaws are mechanical and economic: the promised cloth reward is missing an item GUID, the player is never reimbursed for the 10 groschen spent on the 'pay' branch, and there are a few minor missing hooks and conversational stitching repeats.

**Player Experience:** The player encounters an amusingly panicked young nobleman planning a secret masquerade and is sent on a grounded, mundane errand with real social stakes (class friction). The ability to intimidate, persuade, or pay the stubborn herdsman provides satisfying agency. However, if the player chooses the 'pay' branch, they will notice they are left out of pocket since Thomas only rewards them with (bugged) cloth and no coin. The transition into the next quest in the chain is seamless, though slightly repetitive in its wording.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **15.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **74.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot and character motivations are rock solid, but the reward economy fails on the 'pay' branch since Henry is never reimbursed for the 10 groschen he spends. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Very clean branching. Kunz naturally learns about the 'lord' because Henry mentions Thomas in the opener. A minor location discrepancy exists between the dialogue and the started log. |
| **Voice & Journal Fluency** | **4 / 5** | Kunz's pragmatic stubbornness and Thomas's noble entitlement are both perfectly voiced. The score is docked slightly for an empty walk-up hook, a generic opener, and a repetitive transition string. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent use of 1403 texture, from the historical wildman masquerade fad originating in Paris down to the profanity ('Sakra', 'Saint Wenceslas'). |
| **Fun, Stakes & Agency** | **4 / 5** | The straightforward task is elevated by strong character writing and multiple viable approaches, successfully hooking the player into the longer costume-building chain. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *By the Horns*) | **`SYMPATHETIC`** | Adapting the large shopping list (flax, feathers, horns, pitch, straw) into a sequential chain of smaller, distinct errands is a brilliant translation of the source story into the engine's limits, giving each item its own narrative spotlight. |
| **Primary Historical Grounding** (`1` linked source) | **`GROUNDED`** | The quest perfectly captures the historical method of constructing the 'hommes sauvages' costumes from the 1393 Bal des Ardents (using linen coated with sticky pitch and hair/flax), as recorded by Jean Froissart. |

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

### A. Requires Human Input (`2` issues)

- **[MAJOR] L02** (reward_world) at `npc_quest_lines.reward_groschen` (mechanics.reward_groschen): Henry can pay Kunz 10 groschen on the 'pay' branch, but Thomas never reimburses him (reward_groschen=0). The writer's brief stated Thomas was willing to pay 10 groschen.
  - **Option 1:** Set reward_groschen=15 so Henry is compensated for his expenses and trouble.
  - **Option 2:** Change Thomas's offer dialogue to provide the coin upfront: 'Here is ten groschen to pay him...'
- **[MAJOR] M03** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here is the ` — slate: 'a length of dyed cloth and the name of a tailor who will cut it for nothing on his word'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The dialogue and slate text explicitly promise 'a length of dyed cloth', but the reward_class is empty, meaning the engine will not deposit any physical item into Henry's inventory.)
  - *Current text:* "Saint Wenceslas, you actually got them! A perfect set. Here is the length of dyed cloth I promised, and tell the tailor at the lower square I sent you."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Assign a valid cloth item GUID (e.g. fine linen or dyed fabric) to reward_class.
  - **Option 5:** Rewrite the dialogue to only offer the tailor's referral without a physical piece of cloth.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[POLISH] L05** (voice_fluency) at `npc_quest_text.thanks` (P1.16): Thomas's thanks ends with 'A perfect set.' and his immediate chained offer begins with 'The horns are perfect!', causing awkward conversational repetition.
  - *Proposed Rewrite:* "Saint Wenceslas, you actually got them! These will do nicely. Here is the length of dyed cloth I promised, and tell the tailor at the lower square I sent you."
- **[POLISH] L06** (epistemic) at `npc_quest_text.log_started` (P1.08): The journal claims Thomas said Kunz is 'down in the pastures outside town', but Thomas's actual dialogue directed Henry to 'the edge of town, right by Hop Street'.
  - *Proposed Rewrite:* "Thomas needs a pair of ram's horns for his wildman masquerade. He told me Kunz the herdsman has a fine set and can be found on the edge of town."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up hook is empty, leaving Thomas awkwardly silent before the UI prompt appears.
  - *Proposed Rewrite:* "You there! Do you want to earn a bit of silver and help with a grand surprise?"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses a generic fallback opener instead of reacting to Thomas's loud, hand-waving demeanour as specified in his bio.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You seem to be planning something. What kind of surprise?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Thomas of Bohunowitz"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Kunz"]
    Target -- "persuade" --> TurnIn["Return to Thomas of Bohunowitz"]
    Target -- "threaten" --> TurnIn["Return to Thomas of Bohunowitz"]
    Target -- "pay" --> TurnIn["Return to Thomas of Bohunowitz"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean exposition and persuasion flow. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Information gates perfectly; Henry still gets the correct directions. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Standard and satisfying fallback to threats upon a failed persuasion check. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Intimidation works cleanly and fits the characters. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | The dialogue works, but Henry pays 10 groschen out of pocket and the quest reward does not reimburse him, violating the writer's brief that Thomas was willing to pay. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard polite refusal and journal log. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Thomas of Bohunowitz | `kkut_extras_man_150` | Kuttenberg | `(3035.1, 761.7, 56.5)` | `#player:SetWorldPos({x=3035.1, y=761.7, z=56.5})` |
| **target** | Kunz | `kkut_extras_man_15` | Kuttenberg | `(3172.3, 459.6, 37.5)` | `#player:SetWorldPos({x=3172.3, y=459.6, z=37.5})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Thomas of Bohunowitz:** *"I need sturdy ram's horns for my wildman mask, lad. Kunz the herdsman has a fine set. Fetch them quietly, and I will give you dyed cloth and a tailor's name who will cut it for nothing."*
3. **Pick Choice:** `"How do you know he has the horns?"` → **Henry:** *"How do you know he has the horns?"*
4. **Thomas of Bohunowitz:** *"He flaunted them at the market to boast of his slaughter, demanding a king's ransom. A herdsman like him should be grateful I even want his rubbish."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Thomas of Bohunowitz:** *"Excellent, lad! You'll find that stubborn herdsman just on the edge of town, right by Hop Street."*
7. **HUD Objective:** `Get the pair of ram's horns from Kunz.`
8. **Journal Entry:** *"Thomas needs a pair of ram's horns for his wildman masquerade. He told me Kunz the herdsman has a fine set down in the pastures outside town."*
9. **Pick Choice:** `"Lord Thomas sent me for those fine ram's horns you have."` → **Henry:** *"Lord Thomas sent me for those fine ram's horns you have."*
10. **Kunz:** *"I kept them because they are too fine for glue. I won't see them wasted on some lord's jest without seeing fair silver first."*
11. **Pick Choice:** `"You have no use for them besides glue anyway. Hand them over and save yourself the trouble of dealing with angry lords."` → **Henry:** *"You have no use for them besides glue anyway. Hand them over and save yourself the trouble of dealing with angry lords."*
12. **Kunz:** *"Sakra, fine. Take them. The town lords are more trouble than wolves anyway."*
13. **Journal Entry:** *"I have the pair of ram's horns from Kunz. I should take it back to Thomas of Bohunowitz."*
14. **Opening Greeting (Thomas of Bohunowitz):** *"Do you have the ram's horns from Kunz? The ball draws near and my mask needs them."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Thomas of Bohunowitz:** *"Saint Wenceslas, you actually got them! A perfect set. Here is the length of dyed cloth I promised, and tell the tailor at the lower square I sent you."*
17. **Thomas of Bohunowitz:** *"The horns are perfect! Now I need sticky pitch to bind the hair to our linen. I sent to Oswald Petzold for a pot of it, but the cur kept it. Fetch it, and I'll put a word in the right ear for you."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Thomas of Bohunowitz:** *"Excellent! You'll find the stubborn fool working his wood by the merchant's house. It's just a short walk up the street from here."*
20. **Journal Entry:** *"I managed to talk Kunz into giving up the horns. Thomas was delighted with them and gave me the cloth he promised."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Lord Thomas sent me for those fine ram's horns y…"` → `"You have no use for them besides glue anyway. Ha…"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"How do you know he has the horns?"` → `"I'll help you."` → `"Lord Thomas sent me for those fine ram's horns y…"` → `"You have no use for them besides glue anyway. Ha…"` → `"Hand over the horns, old man, before I lose my t…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"How do you know he has the horns?"` → `"I'll help you."` → `"Lord Thomas sent me for those fine ram's horns y…"` → `"Hand over the horns, old man, before I lose my t…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"How do you know he has the horns?"` → `"I'll help you."` → `"Lord Thomas sent me for those fine ram's horns y…"` → `"Here's some silver for your trouble."` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"How do you know he has the horns?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest cc9015310bd4
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest cc9015310bd4 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest cc9015310bd4 --all-paths
```

