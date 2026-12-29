# By the Horns (`cc9015310bd4`) — Score: **45.5 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *By the Horns* (`bal-des-ardents`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`12/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully adapts the historical 1393 Bal des Ardents into a multi-part fetch chain suitable for KCD2. However, the current build is completely unplayable due to a copy-paste error in the `offer` dialogue, where Thomas asks for pitch instead of ram's horns, breaking the narrative flow. Additionally, Henry's `pay` path features epistemic bleed, Thomas's bio card assumes the quest is already complete, and the target NPC (Kunz) has a conflicting mining routine.

**Player Experience:** Players will be immediately confused when Thomas asks them to fetch sticky pitch from Oswald Petzold, only for Henry to ask 'How do you know he has the horns?' and receive an objective to visit a herdsman. If they proceed to pay for the horns, Henry magically knows the exact reward Thomas plans to give. The target NPC, Kunz, may also be found mining rather than herding, breaking immersion.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **18.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **45.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | A copy-paste error in the offer dialogue makes the premise nonsensical; Thomas asks for pitch from a different NPC, breaking the conversational chain. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Henry's 'pay' line demonstrates severe epistemic bleed by explicitly naming the dyed brocade reward before Thomas ever promises it. |
| **Voice & Journal Fluency** | **3 / 5** | Henry's dialogue on the 'pay' path is overly verbose and formal. Kunz and Thomas sound reasonably authentic to their classes otherwise. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Good localization of the French historical event into Bohemian society, but the target's mining routine breaks the grounded world simulation. |
| **Fun, Stakes & Agency** | **3 / 5** | A standard retrieve quest with multiple approaches, elevated by the entertaining historical backstory, but severely hampered by dialogue bugs. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *By the Horns*) | **`SYMPATHETIC`** | Adapts the Bal des Ardents into a localized Bohemian setting via a cousin in Paris, smartly breaking the costume assembly into an engine-friendly fetch chain. |
| **Primary Historical Grounding** (`1` linked source) | **`GROUNDED`** | Accurately references the 'wildman' costumes, the 1393 Parisian masquerade, and the highly flammable combination of pitch and flax/tow. |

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

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Thomas's freeform card assumes he already possesses the items the player is supposed to gather, and fixes the season to winter. Kunz's daily routine includes mining, which contradicts his profession as a herdsman.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Thomas of Bohunowitz (`kkut_extras_man_150`) | nobleman | noble (~654g): clothes: Embroidered coat; headwear: Hemmed hood; weapons: Burgher's hunting sword (hunting_sword) | **`UPDATE_BIO`** | Card spoils the quest by stating he already has the horns, and includes a season-lock ('winter flax'). |
| **target** | Kunz (`kkut_extras_man_15`) | herdsman | labourer (~94g): clothes: Worn tunic; headwear: Old straw hat | **`RECAST_NPC`** | Has a mining routine spanning the entire day, incompatible with his herdsman role. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`4` issues)

- **[BLOCKER] L01** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` (npc_quest_text.offer): Thomas's offer line asks for sticky pitch from Oswald Petzold, rather than the ram's horns from Kunz. This was clearly copy-pasted from the subsequent quest in the chain, making the current quest's start nonsensical.
  - *Proposed Rewrite:* "My friends and I are planning a little surprise for the upcoming ball, and we need a pair of ram's horns for our masks. I can't use my own servants lest they gossip. Fetch them for me, and I'll make it worth your while."
- **[MAJOR] B01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_extras_man_150].card` (npc_person[kkut_extras_man_150].card): Thomas of Bohunowitz's freeform `card` fixes weather/season (`winter`), which fights the live game clock (`person-prompt.md`). — Thomas's card incorrectly states that he already possesses the horns (which the player is fetching in this quest) and specifies 'winter flax', fixing the season and conflicting with the live game clock.
  - *Current:* "You are buzzing with anticipation for the wildman masquerade. You have the horns, pitch, and feathers, and now you only need a bundle of long winter flax from Godfrey in Lorec to weave the suits. You are terrified someone will discover the secret before the ball. If a stranger asks what you need, you whisper that you require an errand run to Lorec for some straw, promising them a costume of their own in return."
  - *Proposed Bio Update:* "You are buzzing with anticipation for the wildman masquerade. You need a pair of ram's horns to complete your mask, but you are terrified someone will discover the secret before the ball. If a stranger asks what you need, you whisper that you require an errand run to a herdsman, promising a fine reward in return."
- **[MAJOR] L02** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.pay` (npc_quest_lines.pay): Henry magically knows that Thomas will reward him with 'dyed brocade', even though Thomas hasn't mentioned cloth yet. The phrasing is also extremely verbose for Henry.
  - *Proposed Rewrite:* "Here's ten groschen. Just give me the horns and save us both the trouble."
- **[MAJOR] L04** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_extras_man_15]` (npc_cast[target:kkut_extras_man_15]): Kunz is a herdsman, but his daily schedule includes mining from 08:00 to 20:00, which physically contradicts his profession and quest role.
  - *Recast / Bio Action:* "Recast to `kkut_man_349` (Adam, herdsman) who has an appropriate herding routine."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Offer text asks for pitch instead of horns, making Henry's follow-up question a complete non-sequitur. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Player accepts a quest for pitch but receives an objective to retrieve horns. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Broken offer dialogue. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **BROKEN** | Broken offer dialogue. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Broken offer dialogue, plus Henry magically knows the exact reward in the pay branch. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **BROKEN** | Broken offer dialogue. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Thomas of Bohunowitz | `kkut_extras_man_150` | Kuttenberg | `(3035.1, 761.7, 56.5)` | `#player:SetWorldPos({x=3035.1, y=761.7, z=56.5})` |
| **target** | Kunz | `kkut_extras_man_15` | Kuttenberg | `(3174.0, 362.0, 0.0)` | `#player:SetWorldPos({x=3174.0, y=362.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Thomas of Bohunowitz):** *"Ah, just the fellow I need! Come here, lad, and keep your voice down."*
2. **Pick Choice:** `"You look like you're plotting something. What do you need?"` → **Henry:** *"You look like you're plotting something. What do you need?"*
3. **Thomas of Bohunowitz:** *"Now I need sticky pitch to bind the hair to our linen. I sent to Oswald Petzold for a pot of it, but the cur kept it. Fetch it, and I'll put a word in the right ear for you."*
4. **Pick Choice:** `"How do you know he has the horns?"` → **Henry:** *"How do you know he has the horns?"*
5. **Thomas of Bohunowitz:** *"He flaunted them at the market to boast of his slaughter, demanding a king's ransom. A herdsman like him should be grateful I even want his rubbish."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Thomas of Bohunowitz:** *"Excellent, lad! You'll find that stubborn herdsman just on the edge of town, right by Hop Street."*
8. **HUD Objective:** `Get the pair of ram's horns from Kunz.`
9. **Journal Entry:** *"Thomas needs a pair of ram's horns for his wildman masquerade. He told me Kunz the herdsman has a fine set down in the pastures outside town."*
10. **Pick Choice:** `"Lord Thomas sent me for those fine ram's horns you have."` → **Henry:** *"Lord Thomas sent me for those fine ram's horns you have."*
11. **Kunz:** *"I kept them because they are too fine for glue. I won't see them wasted on some lord's jest without seeing fair silver first."*
12. **Pick Choice:** `"You have no use for them besides glue anyway. Hand them over and save yourself the trouble of dealing with angry lords."` → **Henry:** *"You have no use for them besides glue anyway. Hand them over and save yourself the trouble of dealing with angry lords."*
13. **Kunz:** *"Sakra, fine. Take them. The town lords are more trouble than wolves anyway."*
14. **Journal Entry:** *"I have the pair of ram's horns from Kunz. I should take it back to Thomas of Bohunowitz."*
15. **Opening Greeting (Thomas of Bohunowitz):** *"Do you have the ram's horns from Kunz? The ball draws near and my mask needs them."*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Thomas of Bohunowitz:** *"Saint Wenceslas, you actually got them! A perfect set. Here is the length of dyed cloth I promised, and tell the tailor at the lower square I sent you."*
18. **Thomas of Bohunowitz:** *"The horns are perfect! Now I need sticky pitch to bind the hair to our linen. I sent to Oswald Petzold for a pot of it, but the cur kept it. Fetch it, and I'll put a word in the right ear for you."*
19. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
20. **Thomas of Bohunowitz:** *"Excellent! You'll find the stubborn fool working his wood by the merchant's house. It's just a short walk up the street from here."*
21. **Journal Entry:** *"I managed to talk Kunz into giving up the horns. Thomas was delighted with them and gave me the cloth he promised."*
22. **HUD Objective:** `[Chained Follow-Up Quest `9284cd53f7fe` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're plotting something. What do…"` → `"I'll help you."` → `"Lord Thomas sent me for those fine ram's horns y…"` → `"You have no use for them besides glue anyway. Ha…"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're plotting something. What do…"` → `"How do you know he has the horns?"` → `"I'll help you."` → `"Lord Thomas sent me for those fine ram's horns y…"` → `"You have no use for them besides glue anyway. Ha…"` → `"Lord Thomas sent me for those fine ram's horns y…"` → `"Hand over the horns, old man, before I lose my t…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're plotting something. What do…"` → `"How do you know he has the horns?"` → `"I'll help you."` → `"Lord Thomas sent me for those fine ram's horns y…"` → `"Hand over the horns, old man, before I lose my t…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look like you're plotting something. What do…"` → `"How do you know he has the horns?"` → `"I'll help you."` → `"Lord Thomas sent me for those fine ram's horns y…"` → `"Here's ten groschen out of my own pouch, Master …"` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're plotting something. What do…"` → `"How do you know he has the horns?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest cc9015310bd4
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest cc9015310bd4 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest cc9015310bd4 --all-paths
```

