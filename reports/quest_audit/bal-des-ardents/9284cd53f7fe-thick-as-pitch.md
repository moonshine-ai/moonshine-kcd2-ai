# Thick as Pitch (`9284cd53f7fe`) — Score: **87.9 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *By the Horns* (`bal-des-ardents`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `6` (`12/22` scripted sequences covered)
- **Follows**: `cc9015310bd4` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest is a solid, highly authentic second link in the 'By the Horns' masquerade chain. The dialogue, journals, and historical grounding (referencing the 1393 Bal des Ardents) are excellent. The main issues lie in the NPC bios, where Thomas's freeform prompts and help replies are hardcoded to the end of the quest chain, prematurely spoiling his need for flax and implying he already has the pitch. There is also a minor mechanical discrepancy where Henry pays 10 groschen out of pocket on the 'pay' branch without reimbursement or narrative acknowledgment.

**Player Experience:** The player experiences a smooth, character-driven fetch quest. Thomas's aristocratic flippancy contrasts nicely with Oswald's working-class stubbornness. The player has multiple viable approaches (persuade, threaten, pay), and the turn-in stitches seamlessly into the next link of the chain.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **87.9** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | The motivations are clear and logical: the nobleman wants his props for free, the tradesman demands payment for his labor. The transition to the next quest is seamless. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Quest dialogue paths are perfectly hygienic. (The epistemic leaks in the freeform bios are caught under bio_consistency). |
| **Voice & Journal Fluency** | **5 / 5** | Henry's journals are concise and in perfect 1st-person past-tense. Thomas sounds suitably entitled, and Oswald sounds like a tired, practical tradesman. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Directions are landmark-based, profanity is used correctly ('Sakra', 'cur'), and the wildman masquerade premise is historically grounded without feeling out of place in Kuttenberg. |
| **Fun, Stakes & Agency** | **4 / 5** | It's a straightforward retrieve quest, but elevated by the strong character voices and the anticipation of the final masquerade event. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *By the Horns*) | **`SYMPATHETIC`** | The quest chain brilliantly adapts the infamous 1393 Bal des Ardents by having a provincial Bohemian nobleman try to copy the 'Parisian fashion' based on a letter from his cousin. Breaking the costume preparation into sequential fetch quests fits the game's mechanics perfectly while building anticipation. |
| **Primary Historical Grounding** (`1` linked source) | **`GROUNDED`** | The references to the Paris event, the use of pitch and linen for wildman costumes, and the local trades (boiling sap for pitch) are completely accurate to the period and the source material. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Thomas's `card` and `help_replies` are hardcoded to the end of the 4-part quest chain, spoiling this quest and the next by stating he already has the pitch and feathers. Both Thomas and Oswald also have truncated sentences in their `long_bio` fields.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Thomas of Bohunowitz (`kkut_extras_man_150`) | nobleman | noble (~654g): clothes: Embroidered coat; headwear: Hemmed hood; weapons: Burgher's hunting sword (hunting_sword) | **`UPDATE_BIO`** | Card and help_replies spoil later stages of the chain and enforce a 'winter' season. Long_bio has a truncated sentence. |
| **target** | Oswald Petzold (`kkut_extras_man_63`) | woodworker | labourer (~303g): clothes: Ordinary coat; headwear: Cleric's hood | **`UPDATE_BIO`** | Long_bio has a truncated sentence. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L03** (reward_world) at `npc_quest_lines.reward_groschen` (Path holder_pay): Henry pays 10 groschen out of pocket on the 'pay' branch, but Thomas does not reimburse him or offer a coin reward, and Henry's dialogue does not mention the expense. This makes the pay branch a pure loss for the player without narrative acknowledgment.
  - **Option 1:** Add a small groschen reward (e.g., 15 groschen) to the quest turn-in to reimburse Henry.
  - **Option 2:** Add a line in the turn-in dialogue where Henry mentions the cost and Thomas dismisses it or promises to cover it at the end of the chain.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] B01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_extras_man_150].card` (npc_person[kkut_extras_man_150].card): Thomas of Bohunowitz's freeform `card` fixes weather/season (`winter`), which fights the live game clock (`person-prompt.md`). — Thomas's card is hardcoded to a later stage of the quest chain (flax/straw) and explicitly states he already has the pitch and feathers, spoiling this quest and the next one. It also dictates a winter season ('winter flax').
  - *Current:* "You are buzzing with anticipation for the wildman masquerade. You have the horns, pitch, and feathers, and now you only need a bundle of long winter flax from Godfrey in Lorec to weave the suits. You are terrified someone will discover the secret before the ball. If a stranger asks what you need, you whisper that you require an errand run to Lorec for some straw, promising them a costume of their own in return."
  - *Proposed Bio Update:* "You are buzzing with anticipation for the wildman masquerade. You are secretly gathering supplies like horns, pitch, feathers, and flax to weave the suits, but you are terrified someone will discover the secret before the ball. If a stranger asks what you need, you whisper that you require an errand run for supplies, promising them a reward or a costume of their own in return."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_seed_answer[kkut_extras_man_150:help_0].text` (npc_seed_answer[kkut_extras_man_150:help_0].text): Thomas's help_replies are hardcoded to the end of the quest chain ('I have everything I need for the masquerade now'), which contradicts his state during the earlier links of the chain.
  - *Proposed Bio Update:* ""I have a few errands that need running for a private matter, if you are discreet." | "I need supplies for a certain festivity, but I cannot use my own servants." | "Unless you know where to find good pitch and feathers without asking too many questions, I'm perfectly fine.""
- **[POLISH] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_extras_man_150].long_bio` (npc_person[kkut_extras_man_150].long_bio): Thomas's long_bio has a truncated sentence with an ellipsis ('Thomas cannot use his own ... when he needs their wares').
  - *Proposed Bio Update:* "Thomas of Bohunowitz sleeps late in a rented bed at a tavern in the upper town of Kuttenberg. He wakes when the sun is high and shouts for wine before he has even put on his boots. His mornings are spent dicing with whatever idle gentlemen are at hand or wandering the market square to inspect goods he cannot afford. By midday he is at a table with Ralph of Mesoles and Nicholas von Marsh. They drink heavy wine, mock the local merchants, and talk loudly of Paris. At dusk, the real drinking begins. Thomas holds court in the taproom, buying rounds on a slate that grows longer every week. He rarely leaves the tavern until the night watch calls the small hours. He is currently entirely consumed by a plan to dress as a wildman of the woods at the upcoming Kuttenberg ball. He means to cover linen suits in pitch and feathers and frighten the ladies, a fashion he read about in a letter from his cousin Hugh. The costumes require supplies, and Thomas cannot use his own servants when he needs their wares. He speaks loudly and waves his hands in broad, sweeping arcs when he tells a story. He claps men on the shoulder as if they are old friends, right up until they mention money. He swears by Saint Wenceslas when he is amused, and refuses to swear at all when someone demands a debt be paid, suddenly adopting the cold stare of a high-born lord."
- **[POLISH] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_extras_man_63].long_bio` (npc_person[kkut_extras_man_63].long_bio): Oswald's long_bio has a truncated sentence with an ellipsis ('The absence of the pendant gnaws at him daily, ... oaths').
  - *Proposed Bio Update:* "Oswald Petzold rises before the bells of Kuttenberg ring for prime. He lives and works in the artisans quarter, spending his mornings shaving timber and assembling joints. By midday, he is boiling pitch in the yard, stirring the thick black mess with a long paddle. The smell of pine resin clings to his clothes, his hair, and his skin. At dusk, he sweeps the shavings from his workshop floor, eats a piece of bread with a bit of cheese, and sleeps on a pallet near his workbench. He rarely goes to the tavern, preferring the quiet of his own yard. Three winters ago, his wife Pavlena died of a fever. She was the centre of his household, and when she passed, Oswald retreated entirely into his trade. A week ago, he lost a small wooden pendant she carved for him. It was worth mere pennies, but to him it was a relic. He searches his workshop floor for it every evening, running his hands through the sawdust, but it remains lost. The absence of the pendant gnaws at him daily, and he rarely swears oaths, preferring a heavy sigh or a quiet grunt. He rubs his thumb against his chest constantly, feeling for the smooth wood of the pendant that is no longer there. He is vain about his joinery, believing no carpenter in Kuttenberg cuts a tighter mortise, but he is terrified of forgetting Pavlena's face. He will not admit that his grief has turned him into a ghost in his own town."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth exposition and successful persuasion. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Cleanly skips the optional questions without assuming facts. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Failing persuasion and falling back to a threat works logically. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threat branch is concise and effective. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Mechanically sound, but Henry pays 10 groschen without reimbursement or narrative acknowledgment from Thomas. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandonment flow works well. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Thomas of Bohunowitz | `kkut_extras_man_150` | Kuttenberg | `(3035.1, 761.7, 56.5)` | `#player:SetWorldPos({x=3035.1, y=761.7, z=56.5})` |
| **target** | Oswald Petzold | `kkut_extras_man_63` | Kuttenberg | `(2981.9, 891.0, 64.8)` | `#player:SetWorldPos({x=2981.9, y=891.0, z=64.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Thomas of Bohunowitz):** *"Ah, there you are! Come here, I have the next task for you."*
2. **Pick Choice:** `"What else do you need for this masquerade?"` → **Henry:** *"What else do you need for this masquerade?"*
3. **Thomas of Bohunowitz:** *"The horns are perfect! Now I need sticky pitch to bind the hair to our linen. I sent to Oswald Petzold for a pot of it, but the cur kept it. Fetch it, and I'll put a word in the right ear for you."*
4. **Pick Choice:** `"Why did he refuse to hand it over?"` → **Henry:** *"Why did he refuse to hand it over?"*
5. **Thomas of Bohunowitz:** *"He whines about how long it took to boil the sap down in the woods. The man has no respect for his betters."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Thomas of Bohunowitz:** *"Excellent! You'll find the stubborn fool working his wood by the merchant's house. It's just a short walk up the street from here."*
8. **HUD Objective:** `Get the pot of pitch from Oswald Petzold.`
9. **Journal Entry:** *"Thomas needs sticky pitch to bind his mummer's costumes. I have to fetch it from a woodworker named Oswald down in the artisans' quarter."*
10. **Pick Choice:** `"I'm here for the pitch Thomas asked for."` → **Henry:** *"I'm here for the pitch Thomas asked for."*
11. **Oswald Petzold:** *"I spent half the day in the woods boiling that sap, and I won't see it wasted on a young lord's jest without seeing some silver first."*
12. **Pick Choice:** `"Thomas is a nobleman. It wouldn't do to anger him."` → **Henry:** *"Thomas is a nobleman. It wouldn't do to anger him."*
13. **Oswald Petzold:** *"Fine. Take the damned bucket. I've got enough grief without a lord's men breaking my door down."*
14. **Journal Entry:** *"I have the pitch from Oswald Petzold. I should take it back to Thomas of Bohunowitz."*
15. **Opening Greeting (Thomas of Bohunowitz):** *"Have you wrested my pitch from that scoundrel Petzold yet? We can't finish our masks until you do."*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Thomas of Bohunowitz:** *"Excellent! Just smell that resin. The ladies will faint at the sight of us! I haven't forgotten my promise, lad. If you ever need a door opened, use my name."*
18. **Thomas of Bohunowitz:** *"You handled that pitch well! Now I need a vast sack of goose feathers from Adam the huntsman in Bylany for our shag. Fetch them, and I'll teach you about the local families... whose debts are calling, and which brother holds the purse."*
19. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
20. **Thomas of Bohunowitz:** *"Splendid! You'll find the lad at the big estate in Bylany. Just head south-west out of town past the mill and look for the largest yard."*
21. **Journal Entry:** *"I managed to talk Oswald into handing over the pitch so Thomas could have it."*
22. **HUD Objective:** `[Chained Follow-Up Quest `80b39a5accb7` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"What else do you need for this masquerade?"` → `"I'll help you."` → `"I'm here for the pitch Thomas asked for."` → `"Thomas is a nobleman. It wouldn't do to anger hi…"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"What else do you need for this masquerade?"` → `"Why did he refuse to hand it over?"` → `"I'll help you."` → `"I'm here for the pitch Thomas asked for."` → `"Thomas is a nobleman. It wouldn't do to anger hi…"` → `"I'm here for the pitch Thomas asked for."` → `"Hand over the bucket now, or I'll beat it out of…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"What else do you need for this masquerade?"` → `"Why did he refuse to hand it over?"` → `"I'll help you."` → `"I'm here for the pitch Thomas asked for."` → `"Hand over the bucket now, or I'll beat it out of…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"What else do you need for this masquerade?"` → `"Why did he refuse to hand it over?"` → `"I'll help you."` → `"I'm here for the pitch Thomas asked for."` → `"I'll pay you for your trouble, just give me the …"` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"What else do you need for this masquerade?"` → `"Why did he refuse to hand it over?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 9284cd53f7fe
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9284cd53f7fe --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9284cd53f7fe --all-paths
```

