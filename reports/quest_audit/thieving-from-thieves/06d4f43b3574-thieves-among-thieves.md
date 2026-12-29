# Thieves Among Thieves (`06d4f43b3574`) — Score: **60.7 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Silver Linings* (`thieving-from-thieves`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `8` (`13/21` scripted sequences covered)
- **Follows**: `4a1d0558ccd6` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The final quest in the *Silver Linings* chain provides a tense confrontation with the gang leader, Divish the Pole. The dialogue is generally well-written and fits the KCD2 tone. However, there is a major epistemic leak where Henry tells Divish 'Eberhard sent me again,' despite having posed as an anonymous buyer in the previous quest. Additionally, the static NPC `card` prompts for both Eberhard and Divish hardcode the state of the *first* quest in the chain, which will cause them to hallucinate outdated goals in freeform chat. Mechanically, the 10-groschen `pay` branch is economically implausible for bribing a gang leader to abandon a stolen silver hoard, and Divish's KCD2 body runs a `music@staff` routine that clashes with his ruffian persona.

**Player Experience:** Players will enjoy the culmination of the fencing storyline, confronting the ringleader directly. The options to persuade, threaten, pay, or brawl offer good agency. However, players who pay attention will be confused when Henry says 'Eberhard sent me again' since his cover was never blown. If players engage in freeform chat, they will find Eberhard asking them to recover items they already handed in, breaking immersion. The 10-groschen bribe to make the villain flee town will feel anticlimactic and economically absurd given the stakes.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **60.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The 10-groschen bribe to abandon a silver hoard is economically implausible, and the `fought` hand-in slightly glosses over whether Divish actually leaves town as instructed. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Major leak in `open` where Henry reveals he was sent by Eberhard 'again', blowing a cover that was never actually revealed in the previous quest. |
| **Voice & Journal Fluency** | **4 / 5** | Henry and the NPCs sound authentic to KCD2, with good use of class-appropriate vocabulary and dry humor. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Good use of Kuttenberg locations and grounded stakes, though Divish's music-playing routine is a slight world mismatch for a gang enforcer. |
| **Fun, Stakes & Agency** | **4 / 5** | A satisfying conclusion to the chain with multiple resolution paths, though the cheap `pay` branch undercuts the tension built up by Eberhard's terror. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Silver Linings*) | **`SYMPATHETIC`** | The quest adapts the source story's climax well. Compressing the gang confrontation into a one-on-one showdown with the ringleader (rather than a 3v1 cellar fight to the death) is a sensible engine adaptation that preserves the narrative tension and allows for multiple resolution paths. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The depiction of a thieves' ring fencing stolen goods and turning on each other aligns perfectly with the Rožmberk execution records of organized gangs splitting plunder and double-crossing receivers. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The static `card` prompts for both Eberhard and Divish hardcode the initial state of the quest chain (e.g., Divish holding the brooch, Eberhard needing all three items tested). This will cause severe continuity errors in freeform chat during this final quest. Additionally, Divish's daily routine includes playing music, which contradicts his tough ruffian persona.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Eberhard the Hook (`kkut_additive_man_59`) | ruffian | armed (~1274g): armour: Short gambeson; clothes: Ordinary coat; headwear: Steel skullcap, Simple hood | **`UPDATE_BIO`** | Card hardcodes the first quest's objectives (testing Richard, John, and Divish), which will cause him to ask for already-recovered items in freeform chat. |
| **target** | Divish the Pole (`kkut_additive_man_58`) | ruffian | armed (~387g): armour: Couters with rondel, Gambeson worn; clothes: Ordinary coat; headwear: Beggar's hood | **`RECAST_NPC`** | Routine includes `music@staff` which clashes with his ruffian persona; his card also hardcodes holding the brooch he already sold. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L03** (narrative_sense) at `npc_quest_lines.pay` (npc_quest_lines.pay): Henry pays 10 groschen to bribe Divish to leave town. Divish is a gang leader sitting on a stolen chest of silver; abandoning his turf and hoard for the price of a few beers breaks economic plausibility.
  - **Option 1:** Remove the `pay` branch entirely, forcing the player to use `threaten`, `persuade`, or `beat`.
  - **Option 2:** Increase the `pay_groschen` to a much higher amount (e.g., 100 groschen) to reflect the cost of fleeing town and abandoning the silver hoard.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.open` (npc_quest_lines.open): Henry says 'Eberhard sent me again,' but in the previous quest (4a1d0558ccd6), Henry posed as a random buyer ('I'm a buyer from out of town'). Divish does not know Henry works for Eberhard, making this a severe epistemic leak.
  - *Proposed Rewrite:* "Eberhard knows you took the chest, Divish. He wants you out of Kuttenberg today."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_59].card` (npc_person[kkut_additive_man_59].card): Eberhard's static card hardcodes the first quest's objectives (testing Richard, John, and Divish). During this final quest, chatting with him will cause him to hallucinate tasks the player has already finished.
  - *Proposed Bio Update:* "You keep your hands in your pockets, speak softly, and rarely curse. Your locked chest was stolen by your own company, and you are trying to recover the pieces quietly without getting your throat cut. You rub your chin constantly when anxious. When asked what is wrong, you say you are dealing with treacherous companions."
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_58].card` (npc_person[kkut_additive_man_58].card): Divish's static card hardcodes holding the silver brooch, which he already sold to Henry in the previous quest. He will offer to sell it again in freeform chat.
  - *Proposed Bio Update:* "You speak slowly, rub your chin when thinking, and swear by Saint Barbara. You took Eberhard the Hook's stolen chest but play dumb about it. You also pawned Eberhard's breastplate to clear a debt and refuse to apologise for it. You string along a young miner named Philip who wants you to carry a letter. When asked what is wrong, you complain about Eberhard being a tight-fisted coward."
- **[MINOR] L05** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_additive_man_58]` (npc_cast[target:kkut_additive_man_58]): Divish's KCD2 routines include `music@staff` (07:00-23:00), meaning he spends the day playing an instrument. This clashes jarringly with his persona as a tough, aging ruffian and gang leader.
  - *Recast / Bio Action:* "Recast Divish the Pole to an NPC whose daily routine does not include `music@staff` (e.g., `budovaniLazni_drunkard1` or another loitering ruffian/townsman) so he doesn't spend the day playing the lute."
- **[POLISH] L06** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.fought` (npc_quest_lines.fought): Henry's hand-in report ('I left him bleeding in the dirt') doesn't explicitly confirm he fulfilled the objective ('Make Divish the Pole leave Kuttenberg'), making Eberhard's relief feel slightly unearned.
  - *Proposed Rewrite:* "I beat him bloody in the street and told him to start walking. He won't trouble you."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Eberhard the Hook"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Divish the Pole"]
    Target -- "persuade" --> TurnIn["Return to Eberhard the Hook"]
    Target -- "threaten" --> TurnIn["Return to Eberhard the Hook"]
    Target -- "pay" --> TurnIn["Return to Eberhard the Hook"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Epistemic leak in the `open` line. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Epistemic leak in the `open` line. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Epistemic leak in the `open` line. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Epistemic leak in the `open` line. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Epistemic leak in the `open` line; the 10-groschen bribe amount is narrative nonsense for a thief guarding a silver hoard. |
| `beat_fought` | Beat Target in Fistfight (`fought`) | `fought` | — | **MINOR_ISSUES** | Epistemic leak in the `open` line; Henry's hand-in report doesn't explicitly state he made Divish leave town. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | A logical, gallows-humor resolution to the target dying prematurely. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean abandonment log. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Eberhard the Hook | `kkut_additive_man_59` | Kuttenberg | `(3164.0, 478.2, 39.2)` | `#player:SetWorldPos({x=3164.0, y=478.2, z=39.2})` |
| **target** | Divish the Pole | `kkut_additive_man_58` | Kuttenberg | `(3162.8, 477.8, 39.2)` | `#player:SetWorldPos({x=3162.8, y=477.8, z=39.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Eberhard the Hook):** *"Are you going to talk to Divish, or do I have to sleep with one eye open for the rest of my life?"*
2. **Pick Choice:** `"About Divish and the rest of your silver."` → **Henry:** *"About Divish and the rest of your silver."*
3. **Eberhard the Hook:** *"Divish still has the rest of the silver from my chest. He'll cut my throat to keep me quiet. Go to the Italian Court and tell him to leave Kuttenberg. If he goes, I'll give you the key to our shared chest."*
4. **Pick Choice:** `"Why did he steal from you in the first place?"` → **Henry:** *"Why did he steal from you in the first place?"*
5. **Eberhard the Hook:** *"He pawned a breastplate I paid good silver for, then got bitter because I sleep in a warm room while he rots in a damp cellar."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Eberhard the Hook:** *"Thank God. He's still loitering right by the smithy. Make sure he knows I mean it."*
8. **HUD Objective:** `Make Divish the Pole leave Kuttenberg.`
9. **Journal Entry:** *"Eberhard wants me to find Divish the Pole near the Italian Court and convince him to leave Kuttenberg before things turn bloody."*
10. **Pick Choice:** `"Eberhard sent me again, Divish. He wants you out of Kuttenberg today."` → **Henry:** *"Eberhard sent me again, Divish. He wants you out of Kuttenberg today."*
11. **Divish the Pole:** *"Eberhard is a coward. I am not going anywhere on the word of a whining merchant."*
12. **Pick Choice:** `"He has proof, and he's frightened enough to call the guards. If you stay, you hang."` → **Henry:** *"He has proof, and he's frightened enough to call the guards. If you stay, you hang."*
13. **Divish the Pole:** *"Fine. There's no work to be had here anyway. Tell the coward he can keep his miserable room."*
14. **Opening Greeting (Eberhard the Hook):** *"Is Divish gone yet? I can't sleep soundly knowing he's still in Kuttenberg."*
15. **Pick Choice:** `"Divish knows the game is up. He's leaving Kuttenberg."` → **Henry:** *"Divish knows the game is up. He's leaving Kuttenberg."*
16. **Eberhard the Hook:** *"God be praised, Divish is gone! Here is the key to our cellar chest and thirty-five groschen from what I kept back."*
17. **Journal Entry:** *"Divish agreed to pack his bags and leave Kuttenberg. I told Eberhard the news and he gave me a rusty key as a reward."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"About Divish and the rest of your silver."` → `"I'll help you."` → `"Eberhard sent me again, Divish. He wants you out…"` → `"He has proof, and he's frightened enough to call…"` → `"Divish knows the game is up. He's leaving Kutten…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"About Divish and the rest of your silver."` → `"Why did he steal from you in the first place?"` → `"I'll help you."` → `"Eberhard sent me again, Divish. He wants you out…"` → `"He has proof, and he's frightened enough to call…"` → `"Eberhard sent me again, Divish. He wants you out…"` → `"You can walk out of Kuttenberg today, or I'll be…"` → `"Divish knows the game is up. He's leaving Kutten…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"About Divish and the rest of your silver."` → `"Why did he steal from you in the first place?"` → `"I'll help you."` → `"Eberhard sent me again, Divish. He wants you out…"` → `"You can walk out of Kuttenberg today, or I'll be…"` → `"Divish knows the game is up. He's leaving Kutten…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"About Divish and the rest of your silver."` → `"Why did he steal from you in the first place?"` → `"I'll help you."` → `"Eberhard sent me again, Divish. He wants you out…"` → `"Take this silver and find another town. It's eas…"` → `"Divish knows the game is up. He's leaving Kutten…"`
- **`beat_fought`** (Beat Target in Fistfight (`fought`)): `"About Divish and the rest of your silver."` → `"Why did he steal from you in the first place?"` → `"I'll help you."` → `"I left him bleeding in the dirt. He won't troubl…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"About Divish and the rest of your silver."` → `"I'll help you."` → `"Divish is dead. He won't be bothering you anymor…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"About Divish and the rest of your silver."` → `"Why did he steal from you in the first place?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 06d4f43b3574
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 06d4f43b3574 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 06d4f43b3574 --all-paths
```

