# Silver Linings (`f714312ba1c8`) — Score: **72.5 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Silver Linings* (`thieving-from-thieves`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `6` (`12/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** Silver Linings is a solid start to a chained 'thieving-from-thieves' questline. The dialogue is grounded and fits the Kuttenberg underworld well. However, there are significant issues with the `after_quest` freeform knowledge nodes for both NPCs, which contradict the post-quest reality (Richard tries to sell the cup he no longer has, and Eberhard claims he lacks proof after Henry just gave it to him). Additionally, the fallback dialogue loop repeats lines awkwardly, and the transition into the next chained quest features a jarring double-monologue from Eberhard.

**Player Experience:** Players will enjoy the gritty, low-stakes underworld vibe of acting as a fence. The options to persuade, threaten, or pay Richard provide good agency. The experience is slightly marred by a dialogue loop if persuasion fails, and the abrupt back-to-back monologues when Eberhard hands out the follow-up quest.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **72.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot works well, but the `persuade` text implies a purchase ('cheap') when no money actually changes hands in that branch. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | The fallback loop repeats lines, and the `after_quest` knowledge nodes for both NPCs severely contradict the post-quest reality. |
| **Voice & Journal Fluency** | **4 / 5** | Strong, grounded voices, but the chained quest transition creates a jarring double-monologue from Eberhard. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent use of Kuttenberg locations, period slang (Sakra, groschen), and grounded thief dynamics. |
| **Fun, Stakes & Agency** | **4 / 5** | An engaging setup with multiple valid approaches to retrieve the cup from Richard. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Silver Linings*) | **`SYMPATHETIC`** | The quest splits the source story's single 'find out which of the three has the goods' premise into a sequential chain of three quests, starting with Richard. This is a sympathetic adaptation that preserves the core thieving-from-thieves dynamic while fitting the engine's quest structure. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The depiction of a gang of thieves fencing stolen goods and turning on each other aligns well with the Rožmberk execution book records of organized highwaymen and receivers. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Rožmberk execution book (#78)** (*14th-c. Bohemian Archival Parallel*, 1389 · Netolice (Jezvin, Netolic)): 1389 Rožmberk execution confession showing Bohemian thieves stashing stolen bolts and goods with receivers who sometimes double-crossed the gang. (Archival summary: Under torture, Diviš says that Viduna stored cloth with Hlávka from Jezviny, which he had stolen near Netolice.)
  - *Citation:* Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 23 [Record #78]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1378?lpage=23) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1378/23.jpg)
  - *Primary Excerpt (trans.):* "That Diviš said that Viduna had cloth at Hlávka's from Jezviny, which he had taken at Netolice."
- **Rožmberk execution book (#185)** (*14th-c. Bohemian Archival Parallel*, 1401 · Soběslav, Písek, Krč (v Soběslavě, z Moravy do Čech, ku Piesku, mezi Krčí a Pieskem)): 1401 Rožmberk execution record of an organized gang splitting silver and fenced plunder. (Archival summary: Under torture before being hanged, Motyčka confesses that his gang rode from Moravia to Bohemia specifically to rob, ambushing merchants near Písek, stealing a fortune in silver and rosaries, and taking the merchants captive back to Moravia.)
  - *Citation:* Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 42 [Record #185]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1378?lpage=42) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1378/42.jpg)
  - *Primary Excerpt (trans.):* "Motyčka - being tortured in Soběslav and hanged there - said that he and Francús and a certain Petr the scribe, called Hladihlávek, who says he is from Záluží, Košík the shooter of Motyčka and Jan Palček with true intent rode from Moravia to Bohemia to rob..."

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
            <h3>Rožmberk execution book (#78)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1389 · Netolice (Jezvin, Netolic)</p>
          <p>1389 Rožmberk execution confession showing Bohemian thieves stashing stolen bolts and goods with receivers who sometimes double-crossed the gang. (Archival summary: Under torture, Diviš says that Viduna stored cloth with Hlávka from Jezviny, which he had stolen near Netolice.)</p>
          <blockquote class="source-quote">&ldquo;That Diviš said that Viduna had cloth at Hlávka&#x27;s from Jezviny, which he had taken at Netolice.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 23 [Record #78].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1378?lpage=23" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1378/23.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Rožmberk execution book (#185)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1401 · Soběslav, Písek, Krč (v Soběslavě, z Moravy do Čech, ku Piesku, mezi Krčí a Pieskem)</p>
          <p>1401 Rožmberk execution record of an organized gang splitting silver and fenced plunder. (Archival summary: Under torture before being hanged, Motyčka confesses that his gang rode from Moravia to Bohemia specifically to rob, ambushing merchants near Písek, stealing a fortune in silver and rosaries, and taking the merchants captive back to Moravia.)</p>
          <blockquote class="source-quote">&ldquo;Motyčka - being tortured in Soběslav and hanged there - said that he and Francús and a certain Petr the scribe, called Hladihlávek, who says he is from Záluží, Košík the shooter of Motyčka and Jan Palček with true intent rode from Moravia to Bohemia to rob on the highways and...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 42 [Record #185].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1378?lpage=42" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1378/42.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Both Eberhard and Richard have `after_quest` knowledge nodes that contradict the reality of the post-quest state. Richard tries to sell the cup he no longer has, and Eberhard says he lacks proof after Henry just handed him the proof.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Eberhard the Hook (`kkut_additive_man_59`) | ruffian | armed (~1274g): armour: Short gambeson; clothes: Ordinary coat; headwear: Steel skullcap, Simple hood | **`PASS`** | Bio, appearance, and schedule checked. |
| **target** | Richard Ramhead (`kkut_additive_man_68`) | ruffian | armed (~937g): armour: Couters, Long gambeson, Quilted hose; headwear: Hemmed hood | **`PASS`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L01** (epistemic) at `npc_quest_lines.Skald Graph` (P3.13 to P3.16): When persuasion fails, the dialogue loops back to the `open` node, causing Henry and Richard to repeat their initial greeting and refusal verbatim before Henry can choose `threaten`.
  - **Option 1:** Route the failure of `persuade` directly to a hub where Henry can choose `threaten` or `pay` without repeating `open`.
  - **Option 2:** Add a specific `fallback_hub` node that skips the `open` and `refuse` lines.
- **[MINOR] L04** (voice_fluency) at `npc_quest_lines.Skald Graph` (P1.17 to P1.18): Eberhard speaks two full paragraphs back-to-back without Henry responding. The `thanks` node immediately flows into the `offer` node for the next quest, creating a jarring double-monologue.
  - **Option 1:** Add an `opener` node for the chained quest where Henry asks 'Is there anything else missing?'
  - **Option 2:** Merge the `thanks` and `offer` into a single cohesive node if the engine allows, or insert a Henry prompt in between.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[Richard Ramhead:the_silver_cup].text` (npc_knowledge): The topic is gated `after_quest`, but the text has Richard offering to sell the silver cup for ten groschen. After the quest, Henry has already taken the cup from him.
  - *Proposed Bio Update:* "I had a heavy silver cup, my share of a split, but I parted with it. A man needs drinking silver more than a shiny cup that just draws the watch's eyes."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[Eberhard the Hook:the_robbery].text` (npc_knowledge): The topic is gated `after_quest`, but the text says 'I suspect someone from my own company took it, but I can't confront them without proof.' After the quest, he already has the proof (the cup).
  - *Proposed Bio Update:* "My locked wooden chest was stolen from my room. I suspected my own company, and thanks to a passing stranger, I proved Richard Ramhead had my silver cup."
- **[MINOR] L05** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.persuade` (P1.12): Henry offers to buy the cup 'cheap', but the `persuade` branch does not deduct any groschen, and Richard just gives it away for free.
  - *Proposed Rewrite:* "I'm a buyer, but I'm not a fool. The watch is already looking for stolen silver. Hand it over now before I point them your way."
- **[POLISH] L06** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_threatened` (P3.25): The log doesn't mention returning the cup to Eberhard, unlike the other completed logs.
  - *Proposed Rewrite:* "I had to threaten Richard to get the silver cup, but he handed it over. I brought it back to Eberhard, who paid me for my trouble."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Eberhard the Hook"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Richard Ramhead"]
    Target -- "persuade" --> TurnIn["Return to Eberhard the Hook"]
    Target -- "threaten" --> TurnIn["Return to Eberhard the Hook"]
    Target -- "pay" --> TurnIn["Return to Eberhard the Hook"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows well, though the transition to the chained quest is slightly abrupt. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Henry is told to pose as a buyer in the offer, bridging the epistemic gap smoothly. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Dialogue loops back to the `open` node, causing Henry and Richard to repeat their initial greeting and refusal verbatim. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Works well mechanically. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Works well mechanically. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Eberhard the Hook | `kkut_additive_man_59` | Kuttenberg | `(3164.0, 478.2, 39.2)` | `#player:SetWorldPos({x=3164.0, y=478.2, z=39.2})` |
| **target** | Richard Ramhead | `kkut_additive_man_68` | Kuttenberg | `(3162.7, 487.1, 40.4)` | `#player:SetWorldPos({x=3162.7, y=487.1, z=40.4})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Eberhard the Hook):** *"You looking to buy, or just staring?"*
2. **Pick Choice:** `"You seem to be keeping a close eye on the square. Do you need a hand with something?"` → **Henry:** *"You seem to be keeping a close eye on the square. Do you need a hand with something?"*
3. **Eberhard the Hook:** *"My locked chest was stolen, and Richard Ramhead has my dented silver cup. Pose as a buyer and fetch it back, and I'll pay you twenty groschen."*
4. **Pick Choice:** `"Why do you think it was him who took it?"` → **Henry:** *"Why do you think it was him who took it?"*
5. **Eberhard the Hook:** *"Only my own company knew when I'd be out of my room. They've been suspiciously quiet lately, and suddenly they have the coin for fresh meat."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Eberhard the Hook:** *"I am grateful. You won't even have to walk far to find him. He usually stands just a few paces from here, right around this very smithy, looking for work."*
8. **HUD Objective:** `Get the silver cup from Richard Ramhead.`
9. **Journal Entry:** *"Eberhard the Hook wants me to approach Richard Ramhead near the Italian Court and pretend to be a buyer to get his stolen silver cup back."*
10. **Pick Choice:** `"I hear you're looking to sell a certain silver cup."` → **Henry:** *"I hear you're looking to sell a certain silver cup."*
11. **Richard Ramhead:** *"What of it? It's mine by right. We sleep in a damp cellar while some hoard their coin. A man takes what he's owed, simple as that."*
12. **Pick Choice:** `"I'm a buyer, but I'm not a fool. Hand it over cheap before the watch catches you with stolen goods."` → **Henry:** *"I'm a buyer, but I'm not a fool. Hand it over cheap before the watch catches you with stolen goods."*
13. **Richard Ramhead:** *"Sakra, fine. Take the cursed thing. It's too much trouble anyway."*
14. **Journal Entry:** *"I have the silver cup from Richard Ramhead. I should take it back to Eberhard the Hook."*
15. **Opening Greeting (Eberhard the Hook):** *"Did Richard Ramhead fall for it? I want that silver cup back before he decides to melt it down."*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Eberhard the Hook:** *"You actually got my silver cup back! Here are your twenty groschen, lad, and ask me whatever you need in Kuttenberg."*
18. **Eberhard the Hook:** *"Richard had the cup, so the rest of his company must be guilty. John Goathead has my pearl necklace with the dented clasp. Without those pieces I'm ruined. Go act like a buyer again and get it back. I'll pay you."*
19. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
20. **Eberhard the Hook:** *"Good. You'll find him just a few paces from here, loitering around the smithy. Look for a young lad who can't stand still and spits on the cobbles."*
21. **Journal Entry:** *"I talked Richard into handing over the silver cup and brought it back to Eberhard. He was grateful and promised to help me if I ever need it."*
22. **HUD Objective:** `[Chained Follow-Up Quest `7f9b10570ff1` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You seem to be keeping a close eye on the square…"` → `"I'll help you."` → `"I hear you're looking to sell a certain silver c…"` → `"I'm a buyer, but I'm not a fool. Hand it over ch…"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You seem to be keeping a close eye on the square…"` → `"Why do you think it was him who took it?"` → `"I'll help you."` → `"I hear you're looking to sell a certain silver c…"` → `"I'm a buyer, but I'm not a fool. Hand it over ch…"` → `"I hear you're looking to sell a certain silver c…"` → `"Hand over the cup right now, or I'll knock your …"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You seem to be keeping a close eye on the square…"` → `"Why do you think it was him who took it?"` → `"I'll help you."` → `"I hear you're looking to sell a certain silver c…"` → `"Hand over the cup right now, or I'll knock your …"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You seem to be keeping a close eye on the square…"` → `"Why do you think it was him who took it?"` → `"I'll help you."` → `"I hear you're looking to sell a certain silver c…"` → `"I'll pay you a fair bit of silver for the cup ri…"` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You seem to be keeping a close eye on the square…"` → `"Why do you think it was him who took it?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest f714312ba1c8
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest f714312ba1c8 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest f714312ba1c8 --all-paths
```

