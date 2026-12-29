# The Last Straw (`c5dbd14588c4`) — Score: **81.0 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *By the Horns* (`bal-des-ardents`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `6` (`11/19` scripted sequences covered)
- **Follows**: `80b39a5accb7` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** A satisfying final fetch quest in the 'By the Horns' chain that successfully concludes the preparation for the wildman masquerade. The dialogue integrates well with Godfrey's bio as a traumatized militiaman, though there are a few ungated knowledge topics and a minor economic mismatch regarding the price of straw.

**Player Experience:** Players will enjoy the escalating absurdity of gathering masquerade materials and the contrast between the frivolous Kuttenberg nobility and the grim, practical farmer Godfrey. The `threaten` path payoff referencing Godfrey's Cuman shield-wall backstory is a particularly strong character beat.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **81.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong character motivations, but the 10 groschen price for a bundle of straw is economically inflated for the period. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Quest paths maintain solid epistemic hygiene, but Godfrey's pre-quest bio leaks the premise. |
| **Voice & Journal Fluency** | **5 / 5** | Excellent use of class voices. Thomas sounds suitably pompous, and Godfrey's grim, war-weary tone shines through perfectly. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | The 1403 adaptation of the Parisian event is handled perfectly. Deducting a point for 'winter flax' weather fixing and the high price of straw. |
| **Fun, Stakes & Agency** | **5 / 5** | A highly engaging conclusion to the chain, rewarding the player with an invitation to the secret rehearsal and contrasting the two characters beautifully. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *By the Horns*) | **`SYMPATHETIC`** | The quest successfully adapts the Bal des Ardents historical context into a believable 1403 Bohemian setting by having a Parisian cousin write to the nobles about it, maintaining the spirit of the source story. |
| **Primary Historical Grounding** (`1` linked source) | **`GROUNDED`** | Referencing the 1393 Bal des Ardents via a letter from Paris is a clever and historically grounded way to introduce the 'wildman' costume concept to Kuttenberg. |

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

Godfrey's freeform opinions and knowledge reveal Thomas's secret request before the quest begins, and Thomas's card fixes the season to winter. Thomas also promises the rehearsal invitation in ungated freeform chat.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Thomas of Bohunowitz (`kkut_extras_man_150`) | nobleman | noble (~654g): clothes: Embroidered coat; headwear: Hemmed hood; weapons: Burgher's hunting sword (hunting_sword) | **`UPDATE_BIO`** | Card hardcodes 'winter', and `wood_rehearsal` knowledge is ungated. |
| **target** | Godfrey (`klor_man_23`) | farmer | villager_or_trade (~176g): clothes: Short tunic; headwear: Coif, Narrow straw hat | **`UPDATE_BIO`** | Pre-quest opinion and `selling_straw` knowledge mention Thomas's request, acting as spoilers. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L05** (reward_world) at `npc_quest_lines.pay_groschen=10` (Path holder_pay): Ten groschen for a bundle of straw/flax is economically disproportionate for 1403 Bohemia, and Henry pays this sum out of pocket without Thomas providing upfront cash.
  - **Option 1:** Reduce `pay_groschen` to 2 or 3 groschen to better reflect the value of straw.
  - **Option 2:** Add a `reward_groschen=15` payout at hand-in so Henry is reimbursed for the steep out-of-pocket expense.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[klor_man_23:selling_straw].after_quest` (Godfrey's `selling_straw` Knowledge): Godfrey's `selling_straw` knowledge reveals Thomas's secret plan to the player before the quest even starts, breaking the quest's narrative discovery.
  - *Proposed Bio Update:* "c5dbd14588c4"
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[klor_man_23->kkut_extras_man_150].text` (Godfrey's Opinion of Thomas): Godfrey's ungated opinion explicitly mentions Thomas wanting his straw, which ruins the secrecy of the quest offer.
  - *Proposed Bio Update:* "A young Kuttenberg fool with too much time and not enough sense. I hear he and his friends spend their nights drinking and mocking honest working men."
- **[MINOR] B01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_extras_man_150].card` (B01): Thomas of Bohunowitz's freeform `card` fixes weather/season (`winter`), which fights the live game clock (`person-prompt.md`). — Thomas's card hardcodes 'winter flax', which conflicts with the live game clock's dynamic weather/seasons.
  - *Current:* "You are buzzing with anticipation for the wildman masquerade. You have the horns, pitch, and feathers, and now you only need a bundle of long winter flax from Godfrey in Lorec to weave the suits. You are terrified someone will discover the secret before the ball. If a stranger asks what you need, you whisper that you require an errand run to Lorec for some straw, promising them a costume of their own in return."
  - *Proposed Bio Update:* "You are buzzing with anticipation for the wildman masquerade. You have the horns, pitch, and feathers, and now you only need a bundle of long dried flax from Godfrey in Lorec to weave the suits. You are terrified someone will discover the secret before the ball. If a stranger asks what you need, you whisper that you require an errand run to Lorec for some straw, promising them a costume of their own in return."
- **[MINOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_extras_man_150:wood_rehearsal].after_quest` (Thomas's `wood_rehearsal` Knowledge): Thomas promises the rehearsal invitation in ungated freeform chat before the player earns it via the quest chain.
  - *Proposed Bio Update:* "c5dbd14588c4"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows naturally with good exposition. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | No epistemic leaks despite skipped exposition. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Great use of Godfrey's shield-wall backstory in his refusal. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threat works well and prompts a grounded, bitter response. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Paying 10 groschen for straw is an extreme overpayment given the 1403 economy, and Henry isn't explicitly reimbursed by Thomas. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandon path. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Thomas of Bohunowitz | `kkut_extras_man_150` | Kuttenberg | `(3035.1, 761.7, 56.5)` | `#player:SetWorldPos({x=3035.1, y=761.7, z=56.5})` |
| **target** | Godfrey | `klor_man_23` | Lorec | `(3385.6, 957.3, 40.1)` | `#player:SetWorldPos({x=3385.6, y=957.3, z=40.1})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Thomas of Bohunowitz):** *"Ssh! Keep your voice down, lad. We're almost ready."*
2. **Pick Choice:** `"I'm back. Is there anything else you need for this masquerade?"` → **Henry:** *"I'm back. Is there anything else you need for this masquerade?"*
3. **Thomas of Bohunowitz:** *"You have the feathers! Now I need my winter flax from Godfrey at Lorec. We need a bundle of it to weave our masks! Fetch it before he uses it for his thatch, and you'll get your own costume, pitch and tow, and a place at our rehearsal."*
4. **Pick Choice:** `"Why do you need his straw in particular?"` → **Henry:** *"Why do you need his straw in particular?"*
5. **Thomas of Bohunowitz:** *"Because it's the longest and driest flax in Lorec. Any other would snap when we weave it, and a balding wildman won't frighten the maidens."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Thomas of Bohunowitz:** *"Splendid! Head north to the Monastery Vineyard. You'll find him in the meadow just south of the well, probably complaining about something."*
8. **HUD Objective:** `Get the flax and straw from Godfrey.`
9. **Journal Entry:** *"Thomas wants to weave flax and straw into his wildman masks to finish them. I need to go down to the Lorec vineyards and get a bundle off a farmer named Godfrey."*
10. **Pick Choice:** `"Thomas of Bohunowitz sent me for his bundle of flax and straw."` → **Henry:** *"Thomas of Bohunowitz sent me for his bundle of flax and straw."*
11. **Godfrey:** *"Every strand of that flax was meant for my own roof. I'll not freeze this winter for some young lord's drunken jest."*
12. **Pick Choice:** `"You don't want Thomas sending his friends down here to tear up your vineyard."` → **Henry:** *"You don't want Thomas sending his friends down here to tear up your vineyard."*
13. **Godfrey:** *"Sakra. Fine. Take it. I don't need any more trouble from you lot."*
14. **Journal Entry:** *"I have the bundle of flax and straw from Godfrey. I should take it back to Thomas of Bohunowitz."*
15. **Opening Greeting (Thomas of Bohunowitz):** *"Do you have the flax from Godfrey? The rehearsal draws near and I can't wait much longer!"*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Thomas of Bohunowitz:** *"By Saint Wenceslas, we have everything! Here is your wildman suit, lad. Keep it away from open flames, mind you. Meet us in the woods for the rehearsal."*
18. **Journal Entry:** *"I managed to talk Godfrey into handing over the bundle of flax and straw, even though he wasn't happy about it."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"I'm back. Is there anything else you need for th…"` → `"I'll help you."` → `"Thomas of Bohunowitz sent me for his bundle of f…"` → `"You don't want Thomas sending his friends down h…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"I'm back. Is there anything else you need for th…"` → `"Why do you need his straw in particular?"` → `"I'll help you."` → `"Thomas of Bohunowitz sent me for his bundle of f…"` → `"You don't want Thomas sending his friends down h…"` → `"Thomas of Bohunowitz sent me for his bundle of f…"` → `"Hand over the straw, or I'll break that pitchfor…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"I'm back. Is there anything else you need for th…"` → `"Why do you need his straw in particular?"` → `"I'll help you."` → `"Thomas of Bohunowitz sent me for his bundle of f…"` → `"Hand over the straw, or I'll break that pitchfor…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"I'm back. Is there anything else you need for th…"` → `"Why do you need his straw in particular?"` → `"I'll help you."` → `"Thomas of Bohunowitz sent me for his bundle of f…"` → `"I'll pay for your trouble. Will this silver cove…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"I'm back. Is there anything else you need for th…"` → `"Why do you need his straw in particular?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest c5dbd14588c4
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest c5dbd14588c4 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest c5dbd14588c4 --all-paths
```

