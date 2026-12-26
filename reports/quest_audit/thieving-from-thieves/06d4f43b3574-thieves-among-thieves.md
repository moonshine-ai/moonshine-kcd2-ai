# Thieves Among Thieves (`06d4f43b3574`) — Score: **69.7 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Silver Linings* (`thieving-from-thieves`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `7` (`12/20` scripted sequences covered)
- **Follows**: `4a1d0558ccd6` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest provides a gritty and satisfying conclusion to the 'Silver Linings' arc, featuring strong period dialogue and a grounded 'honor among thieves' premise that mirrors real historical criminal betrayals. However, it suffers from two significant mechanical mismatches: a promised physical reward (a key) is not delivered to the player's inventory due to an empty reward class, and the 'beat' fallback path lacks a post-combat surrender dialogue and dedicated journal, causing the narrative to ignore a fistfight. A few minor text polishes (filling an empty greet_offer, fixing a generic opener, and reframing the 10-groschen bribe) will bring this to ship quality.

**Player Experience:** Players will enjoy the escalating paranoia of Eberhard and the tense final confrontation with Denis in Kuttenberg. The option to bluff Denis using mutually assured destruction feels smart and rewarding. However, if players fail the threaten check and get into a brawl, the abrupt transition to Henry reporting 'he's leaving' without Denis ever yielding on-screen will feel jarring, and receiving no actual key at the end of the quest chain will be highly frustrating.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **15.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **21.7** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **69.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The core plot is highly logical, but the missing post-combat surrender dialogue and the empty reward class disrupt causality and mechanical coherence. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Exposition branching is very clean (Henry only leverages what he hears). However, the failure to distinguish between a verbal threat and a physical beating in the journals causes minor bleed. |
| **Voice & Journal Fluency** | **4 / 5** | Eberhard and Denis have strong, distinct ruffian voices with wry, hard-bitten dialogue. A generic opener and empty greet_offer slightly lower the score. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent integration of Kuttenberg landmarks (Italian Court) and realistic criminal behavior that aligns with the mundane, non-moralizing tone of 1403 Bohemia. |
| **Fun, Stakes & Agency** | **4 / 5** | The climax of the chain feels appropriately tense with real stakes, though the missing surrender dialogue robs the fistfight of its narrative payoff. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Silver Linings*) | **`SYMPATHETIC`** | The adaptation perfectly follows the writer's implementation brief, intelligently splitting the original 3-target source story into a sequential chain and utilizing the final confrontation with the ringleader as a grounded brawl/threaten scenario. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The depiction of a thieving crew turning on each other over fenced silver closely parallels the 1389 and 1401 Rožmberk execution book records. Denis swearing by St. Barbara (patron of miners) in Kuttenberg is an excellent local touch. |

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

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.surrender` (npc_quest_lines.threaten_no): The quest is `kind=beat`, but there is no post-combat surrender dialogue authored for when Henry wins the fistfight. Without it, Denis never actually agrees to leave, and Henry's report magically assumes the beating was enough. The journal also ignores the fight entirely.
  - **Option 1:** Add a `surrender` dialogue branch where the beaten Denis yields and promises to leave town, plus a dedicated `log_completed_beaten` journal.
  - **Option 2:** Change the quest `kind` to something else if a fistfight wasn't intended to be the mechanical fallback for this specific scene.
- **[MAJOR] M03** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here is the ` — slate: "the key to the gang's shared loot chest, and everything in it"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Eberhard explicitly promises and hands over a physical key in dialogue ('Here is the key to the chest'), but `reward_class` is empty, meaning no item is actually transferred to the player's inventory.)
  - *Current text:* "God be praised. He's gone? Good. Here is the key to the chest we kept in the cellar. Take whatever is left."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Assign a valid miscellaneous key item GUID to `reward_class` so the player actually receives it.
  - **Option 5:** Rewrite `thanks` to remove the physical hand-over (e.g., 'The chest is in the cellar, I left it unlocked. Take what's left.').

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MINOR] L03** (narrative_sense) at `npc_quest_lines.pay` (npc_quest_lines.pay): Henry pays Denis 10 groschen to leave town, but Denis supposedly just stole an entire chest of silver. It makes more sense to frame this as Henry offering 'travel money' so Denis can save face without a fight.
  - *Proposed Rewrite:* "Take this for the road. You've won the silver, so take it and find another town before Eberhard talks to the watch."
- **[MINOR] L06** (epistemic) at `npc_quest_text.log_target_dead` (npc_quest_text.log_target_dead): The dead log states 'died before I could speak to him', which is factually incorrect if Henry spoke to him and then killed him.
  - *Proposed Rewrite:* "Denis the Pole is dead. He won't be leaving town on his own two feet, but at least he won't be bothering Eberhard anymore. I have to go break the news."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty string, leaving the giver silent before the choice menu.
  - *Proposed Rewrite:* "Henry, come here. We have one last rat to deal with."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses the generic fallback `opener` ('Is there anything I can help you with?') instead of contextualizing Henry's return in the chain.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You still look like a man who hasn't slept, Eberhard. What now?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Eberhard the Hook"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Denis the Pole"]
    Target -- "persuade" --> TurnIn["Return to Eberhard the Hook"]
    Target -- "threaten" --> TurnIn["Return to Eberhard the Hook"]
    Target -- "pay" --> TurnIn["Return to Eberhard the Hook"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth exposition and logical resolution. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Henry correctly bluffs without needing the extra breastplate context. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | After Denis refuses the threat, the game transitions to a fistfight, but there is no post-combat surrender dialogue. The turn-in and journal act as if Henry just talked him down. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Clean resolution if the coercion check succeeds. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Paying 10 groschen to a man who holds a stolen chest of silver feels economically weak unless framed strictly as face-saving 'travel money'. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Eberhard's panicked reaction to Denis's death is excellent. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard shrug abandon. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Eberhard the Hook | `kkut_additive_man_59` | Kuttenberg | `(3164.0, 478.2, 39.2)` | `#player:SetWorldPos({x=3164.0, y=478.2, z=39.2})` |
| **target** | Denis the Pole | `kkut_additive_man_58` | Kuttenberg | `(3162.8, 477.8, 39.2)` | `#player:SetWorldPos({x=3162.8, y=477.8, z=39.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Eberhard the Hook:** *"Denis still has the rest of the silver from my chest. He'll cut my throat to keep me quiet. Go to the Italian Court and tell him to leave Kuttenberg. If he goes, I'll give you the key to our shared chest."*
3. **Pick Choice:** `"Why did he steal from you in the first place?"` → **Henry:** *"Why did he steal from you in the first place?"*
4. **Eberhard the Hook:** *"He pawned a breastplate I paid good silver for, then got bitter because I sleep in a warm room while he rots in a damp cellar."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Eberhard the Hook:** *"Thank God. He's still loitering right by the smithy. Make sure he knows I mean it."*
7. **HUD Objective:** `Make Denis the Pole leave Kuttenberg.`
8. **Journal Entry:** *"Eberhard wants me to find Denis the Pole near the Italian Court and convince him to leave Kuttenberg before things turn bloody."*
9. **Pick Choice:** `"Eberhard sent me again, Denis. He wants you out of Kuttenberg today."` → **Henry:** *"Eberhard sent me again, Denis. He wants you out of Kuttenberg today."*
10. **Denis the Pole:** *"Eberhard is a coward. I am not going anywhere on the word of a whining merchant."*
11. **Pick Choice:** `"He has proof, and he's frightened enough to call the guards. If you stay, you hang."` → **Henry:** *"He has proof, and he's frightened enough to call the guards. If you stay, you hang."*
12. **Denis the Pole:** *"Fine. The work here is dead anyway. Tell the coward he can keep his miserable room."*
13. **Opening Greeting (Eberhard the Hook):** *"Is Denis gone yet? I can't sleep soundly knowing he's still in Kuttenberg."*
14. **Pick Choice:** `"Denis knows the game is up. He's leaving Kuttenberg."` → **Henry:** *"Denis knows the game is up. He's leaving Kuttenberg."*
15. **Eberhard the Hook:** *"God be praised. He's gone? Good. Here is the key to the chest we kept in the cellar. Take whatever is left."*
16. **Journal Entry:** *"Denis agreed to pack his bags and leave Kuttenberg. I told Eberhard the news and he gave me a rusty key as a reward."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Eberhard sent me again, Denis. He wants you out …"` → `"He has proof, and he's frightened enough to call…"` → `"Denis knows the game is up. He's leaving Kuttenb…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why did he steal from you in the first place?"` → `"I'll help you."` → `"Eberhard sent me again, Denis. He wants you out …"` → `"He has proof, and he's frightened enough to call…"` → `"You can walk out of Kuttenberg today, or I'll be…"` → `"Denis knows the game is up. He's leaving Kuttenb…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why did he steal from you in the first place?"` → `"I'll help you."` → `"Eberhard sent me again, Denis. He wants you out …"` → `"You can walk out of Kuttenberg today, or I'll be…"` → `"Denis knows the game is up. He's leaving Kuttenb…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why did he steal from you in the first place?"` → `"I'll help you."` → `"Eberhard sent me again, Denis. He wants you out …"` → `"Take this silver and find another town. It's eas…"` → `"Denis knows the game is up. He's leaving Kuttenb…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Denis is dead. I killed him."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why did he steal from you in the first place?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 06d4f43b3574
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 06d4f43b3574 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 06d4f43b3574 --all-paths
```

