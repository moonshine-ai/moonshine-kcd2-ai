# Silver Linings (`f714312ba1c8`) — Score: **45.3 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Silver Linings* (`thieving-from-thieves`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`12/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest accurately adapts the historical reality of Bohemian fencing rings and successfully breaks the source story into manageable sequential retrieves. However, it suffers from a blocker economic mismatch where Henry pays 10 groschen out of pocket on the `pay` branch for zero reward. Additionally, the log for the `threaten` branch claims the target handed the cup over peacefully, which explicitly contradicts the `threaten_no` combat trigger. Voice fluency is generally okay but occasionally stiff, and the daily schedules place the giver and target in the exact same location, undermining the premise of a secret fencing sting.

**Player Experience:** Players will appreciate the grounded underworld premise of a thief being robbed by his own crew. They will enjoy having the standard options to persuade, threaten, or pay. However, players who choose the `pay` route will feel cheated when they receive no reimbursement or reward to offset the cost, and those who fight Richard will notice the journal ignoring the brawl. The immersion is also harmed by Eberhard and Richard standing right next to each other at the smithy while Henry 'pretends' to be a buyer.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **18.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **45.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | Fails economic plausibility on the `pay` branch (paying silver for no reward) and suffers from immersion-breaking location logic since the giver and target are loitering in the same spot. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | The `log_completed_threatened` entry explicitly claims the target handed the cup over peacefully, contradicting the events of the `threaten_no` branch where a fight breaks out. |
| **Voice & Journal Fluency** | **3 / 5** | Serviceable but occasionally stiff or modern-sounding (e.g., 'Pretend you\'re a buyer', 'Only my own company knew'). |
| **1403 Bohemia & Bible Fit** | **4 / 5** | A strong grounded concept that fits perfectly into the KCD2 underworld, matching the historical reality of 1403 Bohemian fencing rings. |
| **Fun, Stakes & Agency** | **3 / 5** | A standard retrieve quest with a decent hook, though dragged down by mechanical gaps and the lack of a proper walk-up greeting. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Silver Linings*) | **`SYMPATHETIC`** | Splitting the gang confrontation into three separate sequential retrieves is a smart and sympathetic adaptation to engine constraints while keeping the core premise of a thief investigating his own crew intact. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately reflects the dynamics of period thief gangs, split loot, and receivers as documented in the Rožmberk execution book. |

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

- **[BLOCKER] L01** (reward_world) at `npc_quest_lines.reward_groschen` (P5.11): Henry pays 10 groschen to Richard on the `pay` branch, but Eberhard's reward is only 'gratitude' with 0 groschen. Henry is paying out of pocket to recover a thief's loot at a net loss.
  - **Option 1:** Add a `reward_groschen` of 15-25 so Henry makes a profit for his trouble.
  - **Option 2:** Remove the `pay` branch entirely so Henry must use coercion or thievery.
  - **Option 3:** Provide a valuable physical item as `reward_class` to offset the 10 groschen cost.
- **[MINOR] L03** (narrative_sense) at `npc_quest_lines.routines` (P1.06): Eberhard and Richard are both scheduled to loiter at `@staff` (the smithy) all day. It breaks plausibility for Henry to 'pretend to be a buyer' to trick Richard when Eberhard is standing just a few paces away watching them.
  - **Option 1:** Change Eberhard's or Richard's daily routine so they aren't loitering at the exact same location.
  - **Option 2:** Rewrite Eberhard's dialogue to tell Henry to wait until Richard goes to the tavern, or to approach him when Eberhard isn't looking.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L02** (epistemic) at `npc_quest_lines.log_completed_threatened` (P3.22): The log claims Richard 'handed it over without much of a fight', which directly contradicts the `threaten_no` branch where Richard rejects the threat and triggers a fight.
  - *Proposed Rewrite:* "I had to threaten Richard to get the silver cup. He tried to act tough, but in the end I was the one who walked away with it."
- **[MINOR] L04** (voice_fluency) at `npc_quest_text.offer` (P1.02): Eberhard's offer is stiff and uses modern-sounding phrasing ('Pretend you\'re a buyer').
  - *Proposed Rewrite:* "Someone stole my locked chest. I'd bet my right arm it was Richard Ramhead, but if I ask him, he'll run. Go to him, act like a wandering buyer, and get my silver cup back. It's got a dent on the rim. Do that, and you'll have my thanks, and whatever you ask me later, I'll answer."
- **[POLISH] L07** (voice_fluency) at `npc_quest_lines.refuse` (P1.10): Richard's justification sounds a bit like a generic Robin Hood cliché rather than a Kuttenberg ruffian.
  - *Proposed Rewrite:* "What of it? A man's got to eat. We sleep in a piss-damp cellar while others sit on a fortune. I'm just taking what I'm owed, simple as that."
- **[POLISH] L08** (voice_fluency) at `npc_quest_lines.more_reply` (P1.04): The use of 'company' sounds a bit modern or mercenary for a street ruffian.
  - *Proposed Rewrite:* "Only my own crew knew when I'd be out of my room. They've been suspiciously quiet lately, and suddenly they have the coin for fresh meat."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (P1.01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty string.
  - *Proposed Rewrite:* "Ay, you. You look like a man who knows how to keep his mouth shut. I need a favour."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (P1.01): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses generic fallback `opener` instead of reacting to the hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're missing something. What kind of favour?"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Stiff phrasing in the offer and implausible location logic, but the flow works. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Exposition skip works cleanly. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | The completed journal log claims the target handed the cup over without a fight, which contradicts the combat triggered by the `threaten_no` branch. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Functions correctly, though the journal log is generic. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Henry pays 10 groschen out of pocket but receives 0 groschen in reward, resulting in a net loss that violates quest design rules. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Cleanly handles the abandon state. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Eberhard the Hook | `kkut_additive_man_59` | Kuttenberg | `(3164.0, 478.2, 39.2)` | `#player:SetWorldPos({x=3164.0, y=478.2, z=39.2})` |
| **target** | Richard Ramhead | `kkut_additive_man_68` | Kuttenberg | `(3162.7, 487.1, 40.4)` | `#player:SetWorldPos({x=3162.7, y=487.1, z=40.4})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Eberhard the Hook:** *"My locked chest was stolen. I know Richard Ramhead took it. Pretend you're a buyer and get my silver cup back. It has a dent on the rim. You'll have my thanks, and whatever you ask me later, I'll answer."*
3. **Pick Choice:** `"Why do you think it was him who took it?"` → **Henry:** *"Why do you think it was him who took it?"*
4. **Eberhard the Hook:** *"Only my own company knew when I'd be out of my room. They've been suspiciously quiet lately, and suddenly they have the coin for fresh meat."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Eberhard the Hook:** *"I am grateful. You won't even have to walk far to find him. He usually stands just a few paces from here, right around this very smithy, looking for work."*
7. **HUD Objective:** `Get the silver cup from Richard Ramhead.`
8. **Journal Entry:** *"Eberhard the Hook wants me to approach Richard Ramhead near the Italian Court and pretend to be a buyer to get his stolen silver cup back."*
9. **Pick Choice:** `"I hear you're looking to sell a certain silver cup."` → **Henry:** *"I hear you're looking to sell a certain silver cup."*
10. **Richard Ramhead:** *"What of it? It's mine by right. We sleep in a damp cellar while some hoard their coin. A man takes what he's owed, simple as that."*
11. **Pick Choice:** `"I'm a buyer, but I'm not a fool. Hand it over cheap before the watch catches you with stolen goods."` → **Henry:** *"I'm a buyer, but I'm not a fool. Hand it over cheap before the watch catches you with stolen goods."*
12. **Richard Ramhead:** *"Sakra, fine. Take the cursed thing. It's too much trouble anyway."*
13. **Journal Entry:** *"I have the silver cup from Richard Ramhead. I should take it back to Eberhard the Hook."*
14. **Opening Greeting (Eberhard the Hook):** *"Did Richard Ramhead fall for it? I want that silver cup back before he decides to melt it down."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Eberhard the Hook:** *"You actually got it. You have my thanks. If you ever need to know anything in Kuttenberg, you've only to ask."*
17. **Eberhard the Hook:** *"Richard had the cup, so the rest of his company must be guilty. John Goathead has my pearl necklace with the dented clasp. Without those pieces I'm ruined. Go act like a buyer again and get it back. I'll pay you."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Eberhard the Hook:** *"Good. You'll find him just a few paces from here, loitering around the smithy. Look for a young lad who can't stand still and spits on the cobbles."*
20. **Journal Entry:** *"I talked Richard into handing over the silver cup and brought it back to Eberhard. He was grateful and promised to help me if I ever need it."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I hear you're looking to sell a certain silver c…"` → `"I'm a buyer, but I'm not a fool. Hand it over ch…"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why do you think it was him who took it?"` → `"I'll help you."` → `"I hear you're looking to sell a certain silver c…"` → `"I'm a buyer, but I'm not a fool. Hand it over ch…"` → `"I'm buying, but I'm not paying. Hand over the cu…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why do you think it was him who took it?"` → `"I'll help you."` → `"I hear you're looking to sell a certain silver c…"` → `"I'm buying, but I'm not paying. Hand over the cu…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why do you think it was him who took it?"` → `"I'll help you."` → `"I hear you're looking to sell a certain silver c…"` → `"I'll pay you a fair bit of silver for the cup ri…"` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why do you think it was him who took it?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest f714312ba1c8
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest f714312ba1c8 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest f714312ba1c8 --all-paths
```

