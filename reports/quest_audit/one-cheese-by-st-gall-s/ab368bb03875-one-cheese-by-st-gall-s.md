# One Cheese by St. Gall's (`ab368bb03875`) — Score: **68.7 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *One Cheese by St. Gall's* (`one-cheese-by-st-gall-s`) | **Kind**: `retrieve` | **Level**: `trosecko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `7` (`14/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully adapts a medieval consistory record of a 'one cheese' penalty into a grounded, petty neighbour squabble that perfectly fits KCD2's tone. The core dilemma between bruised ego and a bailiff's legal ruling yields excellent player agency with multiple resolution paths. However, the scene requires intervention for a major mechanical reward disconnect (promising physical goods but delivering empty inventory) and broken conversational stitching on the peace-brokering return path.

**Player Experience:** The player encounters a highly relatable village dispute over a broken fence, a wandering calf, and a bruised ego. Negotiating between the two stubborn farmers feels authentic to the period, and the option to bribe, threaten, or broker peace respects player freedom. However, immersion breaks if the player chooses to mediate, as returning to Hugh causes jarringly repeated opening dialogue. At hand-in, being promised bacon and grain but receiving nothing in inventory deflates the conclusion.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **15.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **68.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong foundational story of a petty village grievance, hindered only by location instructions that misdirect the player away from the NPC's actual schedule, and an empty reward promise. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | No unearned knowledge is assumed, but the `holder_broker` path fails conversational stitching severely by forcing Henry and Hugh to repeat their initial `open` and `refuse` lines before accepting the apology. |
| **Voice & Journal Fluency** | **4 / 5** | Voice is appropriately stubborn and profane ('Sakra!'), though the scene suffers from a missing walk-up bark, a generic player opener, and slightly truncated completion logs. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Captures the mundane nature of 1403 disputes beautifully, but totally misses deploying the 'St. Gall's' phrasing from its own title to flavor the deadline. |
| **Fun, Stakes & Agency** | **4 / 5** | Hearing both sides of a small neighborhood feud is a KCD2 staple. Bribing, threatening, or brokering an apology gives the player satisfying levers to pull. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *One Cheese by St. Gall's*) | **`SYMPATHETIC`** | Translates the historical dispute into a highly fitting peasant quarrel over a fence and a calf. The friction over crossing the lane perfectly captures the petty domestic stakes prized by the KCD2 bible. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately reflects the historical consistory record (#4142) of imposing a single cheese as a formal penalty to settle minor disputes. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `deliver` of the existing cheese item, with the recipient's refusal handled in the holder menu on either man. The lie branches are journal and dialogue only. Small enough to be a village's first quest.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Consistory acts 1401–1404 (#4142)** (*Direct Bohemian Archival Record*, 1404 · Probluz): Nicolaus, dean of Hradec and priest in Probluz, is ordered by an arbitrator to give a cheese to the notary Peter by the feast of the showing of relics, under pain of excommunication.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. část IV (1401-1404) (1898), p. 320 [Record #4142]. — [Primary Edition](https://www.rbmonline.cz/portal/book/448?lpage=320) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/448/334.jpg)
  - *Primary Excerpt (trans.):* "Nicolaus called Dubanek, dean of Hradec [and] pleban in Probluz, promised to stand and obey the arbitration of dominus Hassek, who ordered the same to give one cheese to Peter the notary between now and the feast of the showing of relics under penalty of ex..."
- **Consistory acts 1373–1379 (#2672)** (*Direct Bohemian Archival Record*, 1373 · Bohemia / Moravia): An arbiter resolving a legal dispute between a cleric and a knight formally commands them to be good friends and to stop badmouthing one another.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 67 [Record #2672]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1102?lpage=67) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1102/83.jpg)
  - *Primary Excerpt (trans.):* "Also he pronounced that they should be good friends and one should not disparage the other."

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
            <h3>Consistory acts 1401–1404 (#4142)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1404 · Probluz</p>
          <p>Nicolaus, dean of Hradec and priest in Probluz, is ordered by an arbitrator to give a cheese to the notary Peter by the feast of the showing of relics, under pain of excommunication.</p>
          <blockquote class="source-quote">&ldquo;Nicolaus called Dubanek, dean of Hradec [and] pleban in Probluz, promised to stand and obey the arbitration of dominus Hassek, who ordered the same to give one cheese to Peter the notary between now and the feast of the showing of relics under penalty of excommunication.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. část IV (1401-1404) (1898), p. 320 [Record #4142].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/448?lpage=320" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/448/334.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1373–1379 (#2672)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1373 · Bohemia / Moravia</p>
          <p>An arbiter resolving a legal dispute between a cleric and a knight formally commands them to be good friends and to stop badmouthing one another.</p>
          <blockquote class="source-quote">&ldquo;Also he pronounced that they should be good friends and one should not disparage the other.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 67 [Record #2672].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1102?lpage=67" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1102/83.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`3` issues)

- **[MAJOR] L02** (epistemic) at `npc_quest_lines.dialogue_graph` (P6.16-P6.17): When Henry returns to Hugh to deliver Thomas's apology, he repeats his exact `open` line ('Thomas sent me...') and Hugh repeats his `refuse` line verbatim before advancing to the new `brokered` line.
  - **Option 1:** Add an entry condition on the `open` node so it only triggers if Henry hasn't spoken to Hugh yet.
  - **Option 2:** Route the return path directly to a return hub where Henry says 'I'm back about the cheese.'
- **[MAJOR] M03** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here's your ` — slate: 'a sack of good grain and a side of bacon at the killing'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Quest explicitly promises physical goods ('a sack of good grain and a side of bacon'), and hand-in text confirms it, but `reward_class` is empty and `reward_groschen=0`. The player gets nothing.)
  - *Current text:* "Finally. About time he learned some respect. Here's your grain and bacon."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Populate `reward_class` with a grain sack and bacon GUID to match the text.
  - **Option 5:** Change `reward_groschen` to 15, and rewrite `offer` and `thanks` to promise and deliver 'a few groschen'.
- **[POLISH] L07** (bible_period) at `npc_quest_text.offer` (P1.02): The quest is titled 'One Cheese by St. Gall's', referring to the historical deadline format from the primary source, but St. Gall's is never mentioned in the text.
  - **Option 1:** Add 'by St. Gall's day' to the `offer` deadline explanation while fixing the reward mention in M03.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MINOR] L03** (narrative_sense) at `npc_quest_lines.agreed` (P1.06): Thomas tells Henry to find Hugh 'working the meadow... down towards the lower mill', but Hugh's daily schedule has him loitering at his own farm parcel (`peasants parcel04`). This will misdirect the player.
  - *Proposed Rewrite:* "Good. Don't let him talk you in circles. You'll find him sulking around his yard, just across the lane from my door."
- **[POLISH] L06** (voice_fluency) at `npc_quest_lines.log_completed_persuaded` (P1.17): The completion logs omit the hand-in and the giver's reaction, missing the standard KCD2 journal format (e.g. 'I brought the item to X. He was glad.').
  - *Proposed Rewrite:* "I convinced Hugh to hand over the cheese and brought it back to Thomas. He was finally satisfied."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (P1.01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up `greet_offer` sequence is empty, making the giver stare silently until the player opens dialogue.
  - *Proposed Rewrite:* "Sakra! The nerve of that man..."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (P1.01): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the generic fallback opener instead of reacting to Thomas's evident anger and gesticulation.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're ready to hit someone. What's wrong?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Thomas"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Hugh"]
    Target -- "persuade" --> TurnIn["Return to Thomas"]
    Target -- "threaten" --> TurnIn["Return to Thomas"]
    Target -- "pay" --> TurnIn["Return to Thomas"]
    Target -- "broker" --> Apology["Thomas: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean persuasion path, though the reward disconnect at hand-in disrupts the ending. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Safely assumes Hugh volunteers the 'insult' context when refusing. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Clean branch transition from failed persuasion to successful threat. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Hugh's defiance collapsing under intimidation plays out naturally. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Bribing a stubborn neighbor to drop his pride is highly appropriate. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Major stitching flaw: P6.16 & P6.17 repeat the exact introduction lines despite Henry returning contextually to deliver an apology. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean and functional. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Thomas | `tsem_man_22` | Semin | `(1500.3, 1578.9, 71.8)` | `#player:SetWorldPos({x=1500.3, y=1578.9, z=71.8})` |
| **target** | Hugh | `tsem_man_20` | Semin | `(1456.9, 1563.2, 65.8)` | `#player:SetWorldPos({x=1456.9, y=1563.2, z=65.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Thomas:** *"Sakra! Hugh holds the cheese the bailiff ordered him to pay, tied in muslin. The fool refuses to step on my land. Fetch it, and you'll get a sack of good grain and a side of bacon at the killing."*
3. **Pick Choice:** `"Why won't he just bring it over himself?"` → **Henry:** *"Why won't he just bring it over himself?"*
4. **Thomas:** *"Because I called him a thief at the Easter feast. My calf wandered through his rotting fence, and he expects an apology. Sakra, he just wants my grazing land!"*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Thomas:** *"Good. Don't let him talk you in circles. You'll find him working the meadow just a short walk from my door, down towards the lower mill."*
7. **HUD Objective:** `Get the cheese from Hugh.`
8. **Journal Entry:** *"Thomas from Semine wants the cheese his neighbour Hugh owes him. Hugh hasn't brought it over, so I have to go to his farm and fetch it myself."*
9. **Pick Choice:** `"Thomas sent me for the cheese the bailiff ordered you to pay."` → **Henry:** *"Thomas sent me for the cheese the bailiff ordered you to pay."*
10. **Hugh:** *"I have it right here. But by Christ, I won't surrender it until that upstart takes back his insult and admits I am no thief."*
11. **Pick Choice:** `"The bailiff ruled on it. If you don't pay, he'll just send his men."` → **Henry:** *"The bailiff ruled on it. If you don't pay, he'll just send his men."*
12. **Hugh:** *"Christ! Fine, take it. I don't want the bailiff's men trampling my yard."*
13. **Journal Entry:** *"I have the cheese from Hugh. I should take it back to Thomas."*
14. **Opening Greeting (Thomas):** *"Bloody hell, don't tell me Hugh is still clinging to my cheese?"*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Thomas:** *"Finally. About time he learned some respect. Here's your grain and bacon."*
17. **Journal Entry:** *"I spoke with Hugh and convinced him to hand the cheese over to me."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Thomas sent me for the cheese the bailiff ordere…"` → `"The bailiff ruled on it. If you don't pay, he'll…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why won't he just bring it over himself?"` → `"I'll help you."` → `"Thomas sent me for the cheese the bailiff ordere…"` → `"The bailiff ruled on it. If you don't pay, he'll…"` → `"Give me the cheese before I lose my temper and t…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why won't he just bring it over himself?"` → `"I'll help you."` → `"Thomas sent me for the cheese the bailiff ordere…"` → `"Give me the cheese before I lose my temper and t…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why won't he just bring it over himself?"` → `"I'll help you."` → `"Thomas sent me for the cheese the bailiff ordere…"` → `"What if I pay you for your trouble? Would you le…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"Why won't he just bring it over himself?"` → `"I'll help you."` → `"Thomas sent me for the cheese the bailiff ordere…"` → `"What if Thomas takes back his insult?"` → `"Hugh won't hand it over unless you take back you…"` → `"Thomas sent me for the cheese the bailiff ordere…"` → `"Thomas takes it back. He says you're no thief."` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why won't he just bring it over himself?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest ab368bb03875
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest ab368bb03875 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest ab368bb03875 --all-paths
```

