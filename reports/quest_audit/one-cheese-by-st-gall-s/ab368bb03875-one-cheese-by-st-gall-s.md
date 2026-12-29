# One Cheese by St. Gall's (`ab368bb03875`) — Score: **66.8 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *One Cheese by St. Gall's* (`one-cheese-by-st-gall-s`) | **Kind**: `retrieve` | **Level**: `trosecko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `7` (`14/23` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest is a mechanically competent but narratively flattened adaptation of the source story. By translating the source's 'deliver' premise into a 'retrieve' quest, the comedic core—where the loser hires Henry to avoid the walk of shame and the winner refuses the proxy—is lost entirely, resulting in a standard fetch-from-a-stubborn-neighbor quest. The dialogue and epistemic gating are otherwise excellent, though the 'pay' branch resolves a dispute of honor too cheaply. The NPCs' bios suffer from identical hallucinated missing-coin subplots and truncated sentences.

**Player Experience:** Players will experience a believable, petty village dispute. The dialogue is well-written and fits the 1403 setting, with satisfyingly grumpy farmers. However, the resolution via paying 10 groschen feels unearned given the character's stated pride. The quest plays smoothly, but lacks the promised comedic punch of the original historical anecdote due to the role reversal.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **23.9** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **66.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The plot functions, but the retrieve inversion hurts the core logic. Additionally, the 'pay' branch undercuts Hugh's central motivation of honor for a meager 10 groschen. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Excellent. The minimal exposition path holds up flawlessly, the broker path properly respects what Henry knows, and cross-branch journals are distinctly logged with zero bleed. |
| **Voice & Journal Fluency** | **4 / 5** | Generally very strong and authentic KCD2 voices. The use of 'Sakra' and class-appropriate stubbornness is great, though the repeated 'greet_owed' stitching slightly breaks conversational flow. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Perfectly grounded in 1403 Bohemian village life. Bailiff rulings, St. Gall's day deadlines, and mundane neighborly spite hit the required tone flawlessly. |
| **Fun, Stakes & Agency** | **3 / 5** | The stakes are appropriately human and low, but because the source's unique comedy was lost to the retrieve mechanical inversion, the stakes feel a bit flat ('go fetch my cheese'). |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *One Cheese by St. Gall's*) | **`UNSYMPATHETIC`** | The quest completely inverts the source story's premise. The source's comedy comes from the loser hiring Henry to avoid the walk, and the winner refusing to accept the cheese from a proxy to force the loser's humiliation. By using kind=retrieve, the winner (Thomas) simply hires Henry to fetch it, flattening the story into a generic dispute and betraying the specific stubbornness of the original anecdote. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The switch from an ecclesiastical arbitrator to a village bailiff ruling, and the deadline of St. Gall's day, perfectly fit the mechanics of a secular 1403 Bohemian village boundary dispute. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Both Thomas and Hugh have cards that prematurely front-load the active quest state before the quest begins. Additionally, both possess an identical, hallucinated 'missing coin in lockbox' mystery, and both have broken, missing text in their long_bios. Their physical appearances and daily routines fit their roles as prosperous vs struggling farmers.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Thomas (`tsem_man_22`) | farmer | villager_or_trade (~352g, pool clothes_villager_male): e.g. Vagrant's boots; Simple hose; Short tunic; Simple hood; Coif; Ordinary coat | **`UPDATE_BIO`** | Card needs to remove the active quest demand and the disconnected missing coin subplot. Long_bio has a truncated sentence ('When ... the air'). |
| **target** | Hugh (`tsem_man_20`) | farmer | villager_or_trade (~352g, pool clothes_villager_male): e.g. Vagrant's boots; Simple hose; Short tunic; Simple hood; Coif; Ordinary coat | **`UPDATE_BIO`** | Card needs to remove the active refusal state and the hallucinated missing coin subplot. Long_bio has a truncated sentence ('feels the world is ... but is terrified'). |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L01** (source_fidelity) at `npc_quest_lines.kind` (kind): The generated quest translated the source story into a `retrieve` quest, which forced an inversion of the roles. The source's comedy relies on `deliver`: the loser is too proud to walk across the lane and hires Henry, but the winner is petty and refuses a proxy delivery. The current `retrieve` setup loses this entirely.
  - **Option 1:** Change quest kind to `deliver`, making Hugh the giver who wants Henry to drop off the cheese, and Thomas the target who refuses to accept it.
  - **Option 2:** Keep `kind=retrieve` but rewrite Thomas's motive so he is specifically trying to forcefully execute the judgment as a power play, rather than just wanting a cheese.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[tsem_man_22].card` (npc_person[tsem_man_22].card): Thomas's card front-loads the active quest demand before the quest starts, and introduces a hallucinated 'missing coin' mystery that has no payoff.
  - *Proposed Bio Update:* "You are rigid, proud, and count every penny. You speak quickly, point your finger sharply when making a point, and curse 'Sakra' when talking about money. You are deeply vain about the order and prosperity of your farm, convinced that your strict management makes you superior to your neighbours."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[tsem_man_20].card` (npc_person[tsem_man_20].card): Hugh's card front-loads his active refusal of the cheese before the quest starts, and introduces the same hallucinated 'missing coin' mystery as Thomas.
  - *Proposed Bio Update:* "You cross your arms over your chest constantly and speak slowly, stubbornly refusing to look in the direction of parcel 06. You are a proud man, terrified of losing what little you have left, and too stubborn to admit your farm is failing."
- **[MINOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.pay_yes` (npc_quest_lines.pay_yes): Hugh's entire refusal is predicated on his honor being insulted ('You don't call a man a thief... My honour comes first'), yet he abandons this for a mere 10 groschen with 'Silver is silver,' which undercuts the moral stakes.
  - *Proposed Rewrite:* "Blood money for my good name? Christ... times are hard enough. Fine. If you're willing to part with silver to save his pride, I'll take it. Here's the cheese."
- **[POLISH] L05** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.greet_owed` (npc_quest_lines.greet_owed): During the `broker` path, Henry returns to Thomas twice. The highly specific greeting 'Bloody hell, don't tell me Hugh is still clinging to my cheese?' plays both times, creating an awkward conversational repetition.
  - *Proposed Rewrite:* "Ay! Any luck sorting out my cheese?"
- **[POLISH] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[tsem_man_22].long_bio` (npc_person[tsem_man_22].long_bio): Thomas's long_bio contains a broken, truncated sentence ('When ... the air to emphasise his points.') likely caused by a generation glitch.
  - *Proposed Bio Update:* "Thomas wakes at first light in the bedchamber of the farmhouse at parcel 06 in Semin. He throws off the blankets, steps out into the yard, pointing a stiff finger at his servant Agatha and barking orders for the morning chores, before telling his wife Vendula to mind the kitchen. His dog Sturdy trails at his heels as he walks the boundary of his land. Midday finds him inspecting the rows of cabbages and the temporary wattle repairs along the line that divides his farm from Hugh's land at parcel 04. At dusk, he returns to the house, eats a plain meal, secures the shutters, and spends a long time counting his groschen before finally blowing out the rushlight. The deepest trouble on Thomas's mind is the bitter feud with his neighbour Hugh over the boundary fence. The posts gave way earlier in the year, and Thomas's new calf wandered through the gap, trampling Hugh's cabbages. He chops the air to emphasise his points. He swears by saying Sakra whenever money or Hugh is mentioned. He is deeply vain about the order and prosperity of his farm, convinced that his strict management makes him superior to his neighbours."
- **[POLISH] L07** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[tsem_man_20].long_bio` (npc_person[tsem_man_20].long_bio): Hugh's long_bio contains a broken, truncated sentence ('feels the world is ... but is terrified') likely caused by a generation glitch.
  - *Proposed Bio Update:* "Hugh wakes before the sun touches the hills around Semin. He rises from his bed in the main room of parcel 04, splashes his face with cold water from the bucket, and immediately goes out to check the beasts. His dog Butcher shadows his every step, sniffing at the yard. By the time the church bell rings for morning, Hugh has already fed the stock and is looking over the fields. He works the land with his hired hand, William, though his bones ache more than they used to and the soil feels heavier every year. At midday, his daughter Cecily brings them whatever she has cooked, usually something plain like boiled oats or cabbage. He spends the afternoon repairing tools, mending harness, or pulling stones from the difficult dirt. At dusk, he sits by his hearth, crossing his arms and brooding over the day's slights. He sleeps in the same bed he once shared with his wife Margaret. Margaret died of a winter fever five years ago. Hugh speaks of her often, especially when he feels the world is treating him unfairly. He crosses his arms, mutters oaths by Christ, and watches everyone closely. He sometimes speaks with Isabel and Joan, two young housekeepers from the village, but only to grumble about Thomas. He is a proud man, terrified of losing what little he has left, and too stubborn to admit his farm is failing."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows naturally and establishes the core conflict. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Correctly relies on Hugh to deliver the missing exposition on the insult. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Smooth transition from failed persuasion to successful threat. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Good characterization of Hugh giving in to aggression. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Hugh accepting 10 groschen makes him abandon his honor too cheaply; requires a slight dialogue rewrite to frame it as blood money. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Requires Henry to hear the highly specific 'greet_owed' string twice in a row, creating an awkward stitching repetition. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit handling. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Thomas | `tsem_man_22` | Semin | `(1500.3, 1578.9, 71.8)` | `#player:SetWorldPos({x=1500.3, y=1578.9, z=71.8})` |
| **target** | Hugh | `tsem_man_20` | Semin | `(1456.9, 1563.2, 65.8)` | `#player:SetWorldPos({x=1456.9, y=1563.2, z=65.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Thomas):** *"Ay, stranger! Come here a moment, I have need of someone's legs."*
2. **Pick Choice:** `"You look like a man with a grievance."` → **Henry:** *"You look like a man with a grievance."*
3. **Thomas:** *"Sakra! Hugh holds the cheese the bailiff ordered him to pay, tied in muslin, and won't cross the lane. Fetch it, and you'll have a sack of good grain and a side of smoked bacon right now."*
4. **Pick Choice:** `"Why won't he just bring it over himself?"` → **Henry:** *"Why won't he just bring it over himself?"*
5. **Thomas:** *"Because I called him a thief at the Easter feast. My calf wandered through his rotting fence, and he expects an apology. Sakra, he just wants my grazing land!"*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Thomas:** *"Good. Don't let him talk you in circles. You'll find him working the meadow just a short walk from my door, down towards the lower mill."*
8. **HUD Objective:** `Get the cheese from Hugh.`
9. **Journal Entry:** *"Thomas from Semine wants the cheese his neighbour Hugh owes him. Hugh hasn't brought it over, so I have to go to his farm and fetch it myself."*
10. **Pick Choice:** `"Thomas sent me for the cheese the bailiff ordered you to pay."` → **Henry:** *"Thomas sent me for the cheese the bailiff ordered you to pay."*
11. **Hugh:** *"I have it right here. But by Christ, I won't surrender it until that upstart takes back his insult and admits I am no thief."*
12. **Pick Choice:** `"The bailiff ruled on it. If you don't pay, he'll just send his men."` → **Henry:** *"The bailiff ruled on it. If you don't pay, he'll just send his men."*
13. **Hugh:** *"Christ! Fine, take it. I don't want the bailiff's men trampling my yard."*
14. **Journal Entry:** *"I have the cheese from Hugh. I should take it back to Thomas."*
15. **Opening Greeting (Thomas):** *"Bloody hell, don't tell me Hugh is still clinging to my cheese?"*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Thomas:** *"Finally. About time he learned some respect. Here's your grain and bacon."*
18. **Journal Entry:** *"I spoke with Hugh and convinced him to hand the cheese over to me."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like a man with a grievance."` → `"I'll help you."` → `"Thomas sent me for the cheese the bailiff ordere…"` → `"The bailiff ruled on it. If you don't pay, he'll…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like a man with a grievance."` → `"Why won't he just bring it over himself?"` → `"I'll help you."` → `"Thomas sent me for the cheese the bailiff ordere…"` → `"The bailiff ruled on it. If you don't pay, he'll…"` → `"Thomas sent me for the cheese the bailiff ordere…"` → `"Give me the cheese before I lose my temper and t…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like a man with a grievance."` → `"Why won't he just bring it over himself?"` → `"I'll help you."` → `"Thomas sent me for the cheese the bailiff ordere…"` → `"Give me the cheese before I lose my temper and t…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look like a man with a grievance."` → `"Why won't he just bring it over himself?"` → `"I'll help you."` → `"Thomas sent me for the cheese the bailiff ordere…"` → `"What if I pay you for your trouble? Would you le…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"You look like a man with a grievance."` → `"Why won't he just bring it over himself?"` → `"I'll help you."` → `"Thomas sent me for the cheese the bailiff ordere…"` → `"What if Thomas takes back his insult?"` → `"Hugh won't hand it over unless you take back you…"` → `"Thomas takes it back. He says you're no thief."` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like a man with a grievance."` → `"Why won't he just bring it over himself?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest ab368bb03875
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest ab368bb03875 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest ab368bb03875 --all-paths
```

