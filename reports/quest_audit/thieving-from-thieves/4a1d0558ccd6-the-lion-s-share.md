# The Lion's Share (`4a1d0558ccd6`) — Score: **52.9 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Silver Linings* (`thieving-from-thieves`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`12/22` scripted sequences covered)
- **Follows**: `7f9b10570ff1` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully completes the 3-part 'thieving-from-thieves' retrieve arc with strong street-level characterization and grounded dialogue. However, it contains a critical mechanical defect where the 'pay' branch drains the player's wallet without reimbursement, and a severe epistemic gap on the fallback branch where the journal falsely claims the target handed over the item after an intimidation failure.

**Player Experience:** The player experiences a tense confrontation with the final thief, Denis the Pole. The dialogue is well-characterised and snappy. However, they may be frustrated if they use the 'pay' option and find themselves 10 groschen poorer with only offscreen roleplay hospitality as a reward. If they fail the persuade/threaten checks and are forced to steal the brooch, they will be confused when the journal congratulates them on successfully threatening him into compliance.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.3** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **52.9** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The narrative works well as a climax to the retrieves, though Henry suddenly dropping his 'fence' disguise with Denis without explanation slightly jars with the established arc premise. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | A severe epistemic break occurs on the fallback path: if Henry fails the threaten check, Denis refuses to hand over the brooch, requiring Henry to steal it or fight. Yet the journal logs it as 'I threatened Denis... and he handed over the silver brooch'. |
| **Voice & Journal Fluency** | **4 / 5** | NPC voices are strong, utilizing period oaths ('By Saint Barbara') and natural ruffian dialect. The lack of a bespoke greet_offer and opener slightly weakens the presentation. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent use of KCD2's grounded approach. The reward of 'a loaf or sausage from my table' perfectly captures the endorsed offscreen social warmth mechanism. |
| **Fun, Stakes & Agency** | **3 / 5** | The confrontation is engaging, but the 'pay' branch actively punishes the player by draining their groschen for an errand that yields no monetary reimbursement. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Silver Linings*) | **`SYMPATHETIC`** | The scene adapts the third and final retrieve of the 'Silver Linings' arc. Having Henry confront Denis directly, rather than posing as a fence as in the prior two steps, serves as a fitting catalyst for Denis to realise 'it is all three against him', setting up the climax. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The depiction of Kuttenberg ruffians splitting fenced silver and turning on each other directly mirrors the 1403 Rožmberk execution book accounts of gang betrayals. |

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

- **[BLOCKER] L01** (reward_world) at `npc_quest_lines.reward_world` (Path holder_pay [P5.11 - P5.16]): Henry pays 10 groschen of his own money to Denis in the 'pay' branch, but Eberhard's quest reward is offscreen hospitality (0 groschen). The player takes a net loss of 10 groschen to do the giver's errand.
  - **Option 1:** Change Eberhard's reward to reimburse Henry (e.g., pay out 15 groschen).
  - **Option 2:** Remove the `pay` branch from this retrieve, forcing Henry to persuade, threaten, or steal.
- **[BLOCKER] L02** (epistemic) at `npc_quest_lines.log_completed_threatened` (Path persuade_fail_fallback [P3.14 - P3.22]): When the threaten check fails, Denis refuses to hand over the brooch. Henry must pickpocket or knock him out. However, the assigned journal log ('log_completed_threatened') falsely claims Denis handed it over. A distinct stolen/beat fallback log is missing.
  - **Option 1:** Create a `log_completed_stolen` log stating: 'Denis refused to hand over the brooch, so I had to take it by other means. I returned it to Eberhard.'
  - **Option 2:** Change the fallback state to use a generic completion log that does not specify how Henry got the item.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MINOR] L03** (narrative_sense) at `npc_quest_lines.open` (Path canonical_full [P1.09]): Henry suddenly blows his 'undercover buyer' disguise by stating he is there for Eberhard's brooch, creating a minor narrative jolt for a player coming from the first two stealthy retrieves.
  - *Proposed Rewrite:* "I'm looking to buy a silver hunting horn brooch. Word is you have one."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence is empty, leaving the giver silently staring before the UI opens.
  - *Proposed Rewrite:* "Over here, lad! There's one more rat in the cellar we need to deal with."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback opener instead of referencing the ongoing thieving-from-thieves chain.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "So who has the rest of your silver?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Eberhard the Hook"]) --> Offer["Offer (retrieve)"]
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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | A solid, fluent path with good character interaction. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Works seamlessly even without the optional exposition. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Journal falsely claims the threaten check succeeded ('he handed over the silver brooch') when in this path Denis refused ('Try it') and Henry had to obtain the item via gameplay. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | The successful threaten branch works as intended. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Henry pays 10 groschen of his own money to complete Eberhard's errand but is rewarded only with offscreen hospitality (0 groschen), violating the standard against negative-payout pay branches. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Cleanly handles quest abandonment. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Eberhard the Hook | `kkut_additive_man_59` | Kuttenberg | `(3164.0, 478.2, 39.2)` | `#player:SetWorldPos({x=3164.0, y=478.2, z=39.2})` |
| **target** | Denis the Pole | `kkut_additive_man_58` | Kuttenberg | `(3162.8, 477.8, 39.2)` | `#player:SetWorldPos({x=3162.8, y=477.8, z=39.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Eberhard the Hook:** *"Denis took my chest and kept the silver hunting horn brooch. I need it to buy my way into the guild. Get it back, and I'll give you a loaf or a sausage from my table whenever you pass."*
3. **Pick Choice:** `"Why would he steal from his own company?"` → **Henry:** *"Why would he steal from his own company?"*
4. **Eberhard the Hook:** *"Because he thinks he kept us fed through the hard times and is owed. But taking a man's locked chest is pure treachery."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Eberhard the Hook:** *"Thank God. You'll find him hanging around the Italian Court, or the tavern by the lower wall. Don't let him talk his way out of it."*
7. **HUD Objective:** `Get the silver brooch from Denis the Pole.`
8. **Journal Entry:** *"Eberhard wants his silver brooch back from Denis. I can usually find Denis hanging around the Italian Court or the tavern by the lower wall."*
9. **Pick Choice:** `"I'm here for Eberhard's silver brooch."` → **Henry:** *"I'm here for Eberhard's silver brooch."*
10. **Denis the Pole:** *"Eberhard's? By Saint Barbara, you have it wrong. I bought this brooch with my own silver. Eberhard wouldn't know what to do with a piece this fine."*
11. **Pick Choice:** `"Eberhard knows you took his chest. Hand it over before this gets ugly."` → **Henry:** *"Eberhard knows you took his chest. Hand it over before this gets ugly."*
12. **Denis the Pole:** *"Sakra. Fine, take the cursed thing. Eberhard was always too tight-fisted to share."*
13. **Journal Entry:** *"I have the silver brooch from Denis the Pole. I should take it back to Eberhard the Hook."*
14. **Opening Greeting (Eberhard the Hook):** *"Have you managed to get my silver brooch back from Denis yet? I need it if I'm ever going to get into the guild."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Eberhard the Hook:** *"You actually got it from him. Thank God. Here, you're welcome to a loaf or a sausage anytime you pass my door."*
17. **Eberhard the Hook:** *"Denis still has the rest of the silver from my chest. He'll cut my throat to keep me quiet. Go to the Italian Court and tell him to leave Kuttenberg. If he goes, I'll give you the key to our shared chest."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Eberhard the Hook:** *"Thank God. He's still loitering right by the smithy. Make sure he knows I mean it."*
20. **Journal Entry:** *"I managed to talk Denis into handing over the silver brooch without a fight, and returned it to Eberhard, who promised me food from his table."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm here for Eberhard's silver brooch."` → `"Eberhard knows you took his chest. Hand it over …"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why would he steal from his own company?"` → `"I'll help you."` → `"I'm here for Eberhard's silver brooch."` → `"Eberhard knows you took his chest. Hand it over …"` → `"Give me the brooch, or I'll give you a thrashing…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why would he steal from his own company?"` → `"I'll help you."` → `"I'm here for Eberhard's silver brooch."` → `"Give me the brooch, or I'll give you a thrashing…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why would he steal from his own company?"` → `"I'll help you."` → `"I'm here for Eberhard's silver brooch."` → `"How about I give you some silver for your troubl…"` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why would he steal from his own company?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 4a1d0558ccd6
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 4a1d0558ccd6 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 4a1d0558ccd6 --all-paths
```

