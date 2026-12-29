# Plucking the Goose (`80b39a5accb7`) — Score: **85.8 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *By the Horns* (`bal-des-ardents`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `6` (`12/22` scripted sequences covered)
- **Follows**: `9284cd53f7fe` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** A highly authentic and well-stitched continuation of the 'Bal des Ardents' quest chain. The dialogue sparkles with aristocratic vanity and peasant grumbling, the 'lore' reward is flawlessly executed in the dialogue turn-in, and the quest mechanics align perfectly with the narrative. Only minor epistemic leaks in the freeform NPC bios require fixing.

**Player Experience:** Players will enjoy the escalating absurdity of Thomas's masquerade demands and the grounded, practical reactions of the tradesmen he inconveniences. Earning a lore reward about the Ruthard family's debts feels like a valuable, uniquely Kuttenberg piece of gossip, and the dialogue options for dealing with Adam the huntsman (persuade, pay, threaten) all play out naturally.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.8** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **85.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Clear stakes (nobleman's secrecy vs. tradesman's unpaid labor) and a flawless mechanical delivery of a 'lore' reward embedded in dialogue. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | The Skald XML paths are completely airtight, but the freeform NPC bios leak stage-specific information to the player prematurely. |
| **Voice & Journal Fluency** | **5 / 5** | Thomas's pompous yet broke aristocratic affectation contrasts brilliantly with Adam's blunt, weary peasant voice. Henry's lines and journals are perfectly calibrated. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Rich in period terminology (Ruthards, Freyung, bailiff, groschen) and strictly adheres to the mundane limits of the engine and the world. |
| **Fun, Stakes & Agency** | **4 / 5** | While technically a standard fetch, the character interactions, the looming threat of the masquerade, and the satisfying lore reward make it highly engaging. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *By the Horns*) | **`SYMPATHETIC`** | Faithfully adapts the third fetch stage of the source story, pitting the nobles' bizarre Parisian fashion needs against the mundane labor required to fulfill them. |
| **Primary Historical Grounding** (`1` linked source) | **`GROUNDED`** | Perfectly references the historical Bal des Ardents (1393) as a 'Parisian fashion' and correctly cites the Ruthard patrician family of Kuttenberg and the Freyung district. |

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

Both Thomas and Adam have minor temporal leaks in their freeform bios/cards, assuming completion of this or previous chain stages before the player has reached them. Thomas's card also hardcodes the winter season.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Thomas of Bohunowitz (`kkut_extras_man_150`) | nobleman | noble (~654g): clothes: Embroidered coat; headwear: Hemmed hood; weapons: Burgher's hunting sword (hunting_sword) | **`UPDATE_BIO`** | Card assumes he already has horns, pitch, and feathers, spoiling this quest. help_replies assumes the entire chain is complete. |
| **target** | Adam (`kbyl_man_17`) | huntsman crime authority | burgher (~511g): clothes: Tunic, Merchant's coat; headwear: Pointy cap, Cleric's hood; weapons: Military sword (sword), Field crossbow (crossbow_medium) | **`UPDATE_BIO`** | Card explicitly mentions holding Thomas's feathers, and his knowledge topic about it is ungated, which could leak the masquerade plot before Henry even starts the chain. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L04** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[kbyl_man_17:wildman_feathers].after_quest` (B01): Adam's knowledge about Thomas's feather order is UNGATED, meaning players can ask him about it before the chain reaches this stage.
  - *Proposed Bio Update:* "9284cd53f7fe"
- **[MINOR] B01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_extras_man_150].card` (B01): Thomas of Bohunowitz's freeform `card` fixes weather/season (`winter`), which fights the live game clock (`person-prompt.md`). — Thomas's freeform card hardcodes the 'winter' season and prematurely lists horns, pitch, and feathers as already acquired.
  - *Current:* "You are buzzing with anticipation for the wildman masquerade. You have the horns, pitch, and feathers, and now you only need a bundle of long winter flax from Godfrey in Lorec to weave the suits. You are terrified someone will discover the secret before the ball. If a stranger asks what you need, you whisper that you require an errand run to Lorec for some straw, promising them a costume of their own in return."
  - *Proposed Bio Update:* "You are buzzing with anticipation for the upcoming wildman masquerade. You are secretly gathering supplies like horns, pitch, feathers, and flax from various tradesmen to weave the suits, terrified someone will discover the secret before the ball. If a stranger asks what you need, you whisper that you require an errand run, promising them a costume of their own in return."
- **[MINOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kbyl_man_17].card` (B01): Adam's card explicitly names Thomas and the feathers, which is an epistemic leak if Henry speaks to him before Thomas.
  - *Proposed Bio Update:* "You speak briefly and keep your hands tucked tightly into your belt, constantly checking your surroundings over your shoulder. You are irritated by the endless filthy labour of plucking fowl for the town lords' grand orders. You secretly hoard your coin to escape your brother William's nagging. You avoid swearing by the saints, preferring a muttered 'sakra', and you are very proud of your ability to move silently."
- **[POLISH] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_seed_answer[kkut_extras_man_150:help_0].text` (B01): Help reply assumes the entire masquerade chain is fully completed and successful.
  - *Proposed Bio Update:* "The masquerade requires many supplies, lad, but I have errands enough in motion already."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth transition from greeting to offer, and the follow-up chaining to the next quest is handled seamlessly via the 'But wait, we are not finished!' bridge. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Journal does not assume the secret of the servant gossip; works perfectly. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Adam's refusal holds strong on his pride in his own work. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Appropriate reaction from a huntsman yielding to raw force while tossing a final insult. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Clean economic resolution. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard shrug logic. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Thomas of Bohunowitz | `kkut_extras_man_150` | Kuttenberg | `(3035.1, 761.7, 56.5)` | `#player:SetWorldPos({x=3035.1, y=761.7, z=56.5})` |
| **target** | Adam | `kbyl_man_17` | Bylany | `(1770.9, 1109.4, 101.9)` | `#player:SetWorldPos({x=1770.9, y=1109.4, z=101.9})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Thomas of Bohunowitz):** *"Henry! Come here! The masquerade requires the next piece of our disguise!"*
2. **Pick Choice:** `"What do you need for this masquerade now?"` → **Henry:** *"What do you need for this masquerade now?"*
3. **Thomas of Bohunowitz:** *"You handled that pitch well! Now I need a vast sack of goose feathers from Adam the huntsman in Bylany for our shag. Fetch them, and I'll teach you about the local families... whose debts are calling, and which brother holds the purse."*
4. **Pick Choice:** `"Why not send one of your own men for them?"` → **Henry:** *"Why not send one of your own men for them?"*
5. **Thomas of Bohunowitz:** *"My household gossips like fishwives! If I send my own servant, the whole town will know about our grand jest before vespers. This requires absolute secrecy."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Thomas of Bohunowitz:** *"Splendid! You'll find the lad at the big estate in Bylany. Just head south-west out of town past the mill and look for the largest yard."*
8. **HUD Objective:** `Get the sack of goose feathers from Adam.`
9. **Journal Entry:** *"Thomas of Bohunowitz wants a vast sack of goose feathers to stick to his costume. I have to go out to the estate in Bylany and get them from a young huntsman named Adam."*
10. **Pick Choice:** `"I'm here for the sack of goose feathers for Thomas."` → **Henry:** *"I'm here for the sack of goose feathers for Thomas."*
11. **Adam:** *"Aye, I have them, but I'm not handing them over for nothing. Plucking that many birds took hours of filthy labour, and I need the silver."*
12. **Pick Choice:** `"Thomas is a nobleman. You don't want to make an enemy of him over some feathers."` → **Henry:** *"Thomas is a nobleman. You don't want to make an enemy of him over some feathers."*
13. **Adam:** *"Sakra. Fine. Take the bloody sack. I don't need the bailiff sniffing around my yard because some lord got his pride hurt."*
14. **Journal Entry:** *"I have the goose feathers from Adam. I should take it back to Thomas of Bohunowitz."*
15. **Opening Greeting (Thomas of Bohunowitz):** *"Speak up, man! Have you seen Adam the huntsman and secured my feathers?"*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Thomas of Bohunowitz:** *"Excellent work, lad! The ladies will swoon. Now, as promised: the Ruthard family. The elder brother Wenceslas holds the purse, but Jan has the gambling debts at the Freyung. Speak to him if you need leverage. But wait, we are not finished!"*
18. **Thomas of Bohunowitz:** *"You have the feathers! Now I need my winter flax from Godfrey at Lorec. We need a bundle of it to weave our masks! Fetch it before he uses it for his thatch, and you'll get your own costume, pitch and tow, and a place at our rehearsal."*
19. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
20. **Thomas of Bohunowitz:** *"Splendid! Head north to the Monastery Vineyard. You'll find him in the meadow just south of the well, probably complaining about something."*
21. **Journal Entry:** *"I managed to talk Adam into handing over the sack of goose feathers without a fuss, so Thomas can finish his wildman costume."*
22. **HUD Objective:** `[Chained Follow-Up Quest `c5dbd14588c4` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"What do you need for this masquerade now?"` → `"I'll help you."` → `"I'm here for the sack of goose feathers for Thom…"` → `"Thomas is a nobleman. You don't want to make an …"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"What do you need for this masquerade now?"` → `"Why not send one of your own men for them?"` → `"I'll help you."` → `"I'm here for the sack of goose feathers for Thom…"` → `"Thomas is a nobleman. You don't want to make an …"` → `"I'm here for the sack of goose feathers for Thom…"` → `"Give me the sack right now, or I'll beat you bla…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"What do you need for this masquerade now?"` → `"Why not send one of your own men for them?"` → `"I'll help you."` → `"I'm here for the sack of goose feathers for Thom…"` → `"Give me the sack right now, or I'll beat you bla…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"What do you need for this masquerade now?"` → `"Why not send one of your own men for them?"` → `"I'll help you."` → `"I'm here for the sack of goose feathers for Thom…"` → `"I'll pay for your trouble. Here's some silver."` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"What do you need for this masquerade now?"` → `"Why not send one of your own men for them?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 80b39a5accb7
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 80b39a5accb7 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 80b39a5accb7 --all-paths
```

