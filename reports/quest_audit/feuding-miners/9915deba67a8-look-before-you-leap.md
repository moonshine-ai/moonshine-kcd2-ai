# Look Before You Leap (`9915deba67a8`) — Score: **37.2 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Look Before You Leap* (`feuding-miners`) | **Kind**: `travel` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `5` (`10/15` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** Look Before You Leap fails mechanically at its conclusion by attempting to seamlessly launch a new, untracked objective within the same quest's completion nodes. It also suffers from a missing physical reward and a structural mismatch with its source story, as the 'travel' quest type prevents Henry from actually speaking to the target to uncover the plot.

**Player Experience:** The player is asked to spy on a miner from afar. They do so, report back, and the quest abruptly marks itself as completed despite the NPC verbally handing out a new task to track down a foreman in town. The missing inventory reward and the confusing leap of logic regarding the foreman's plot result in an unsatisfying and broken wrap-up.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **14.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.3** | 30.0 |
| Character Voice & 1403 Period Craft | **18.4** | 25.0 |
| Fun, Human Stakes & Player Agency | **6.3** | 20.0 |
| **Overall Quality Score** | **37.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The quest ends abruptly while giving the player verbal instructions to go confront someone else on the other side of town, offering a quest loop that the mechanics immediately drop, creating a broken player flow. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | The `giver_lied` branch contradicts itself between dialogue and journal, claiming Henry told him he was rallying his men vs. glaring at the door. |
| **Voice & Journal Fluency** | **4 / 5** | Paul's dialogue is functional, but the transition from 'Walter is just sitting there' to 'Tuma must be behind this! Go find Tuma!' is whiplash-inducing. |
| **1403 Bohemia & Bible Fit** | **3 / 5** | Contains a 'boarding house' anachronism, the 'Tuma' name slip for a German master, and fails to use landmark directions cleanly without breaking the flow. |
| **Fun, Stakes & Agency** | **2 / 5** | The spy-from-afar mechanic completely skips the 'digging into their complaints' that made the source story interesting, and the hand-in leaves the player confused and empty-handed. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Look Before You Leap*) | **`PARTIAL_DRIFT`** | The source story hinges on Henry speaking with the miners, 'digging into their complaints,' and discovering the master's manipulation. By adapting this as a `kind=travel` quest where Henry only silently observes Walter from afar, the quest skips the debate entirely, forcing Paul to randomly guess the master's plot via an unearned leap of logic at hand-in. |
| **Primary Historical Grounding** (`2` linked sources) | **`MINOR_SLIP`** | The Kutná Hora mining context effectively incorporates the Ius regale montanorum linguistic fault lines between German foremen/shareholders and Czech hewers. However, naming the antagonizing German master 'Tuma' (a distinctly Czech form of Thomas) undermines the ethnic tension premise. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Kutná Hora Mining Corporations: German Těžaři/Kverci vs. Czech Havíři (Ius regale montanorum)** (*Primary Period Work / Event*, 14th–early 15th c. · Kutná Hora): Documents the historical linguistic and class fault line in 1400 Kutná Hora between German-speaking patrician mine-shareholders/foremen and Czech-speaking shift miners hired pit-by-pit.
  - *Citation:* Sociální studia, 'Město a společnost: Kutná Hora v dlouhém 14. století' (Masaryk University); Wenceslas II, Ius regale montanorum (c. 1300). — [Primary Edition](https://journals.muni.cz/socialni_studia/article/download/5542/4640)
- **Consistory acts 1401–1404 (#3718)** (*14th-c. Bohemian Archival Parallel*, 1401 · Zderaz (Sderass)): 1401 Prague consistory injunction ordering rival groups of townsmen/scholars to pass each other in the streets without brawling. (Archival summary: An agreement dictates that the scholars of St. Adalbert and Zderaz must walk the streets peacefully without harassing one another.)
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. část IV (1401-1404) (1898), p. 35 [Record #3718]. — [Primary Edition](https://www.rbmonline.cz/portal/book/448?lpage=35) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/448/49.jpg)
  - *Primary Excerpt (trans.):* "It is also there expressed, that the clerics of the schools of St. Adalbert and Sderaz shall pass by in peaceful agreement, not mutually hindering each other"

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
            <h3>Kutná Hora Mining Corporations: German Těžaři/Kverci vs. Czech Havíři (Ius regale montanorum)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">14th–early 15th c. · Kutná Hora</p>
          <p>Documents the historical linguistic and class fault line in 1400 Kutná Hora between German-speaking patrician mine-shareholders/foremen and Czech-speaking shift miners hired pit-by-pit.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Sociální studia, &#x27;Město a společnost: Kutná Hora v dlouhém 14. století&#x27; (Masaryk University); Wenceslas II, Ius regale montanorum (c. 1300).</span>
            <span class="source-links"><a href="https://journals.muni.cz/socialni_studia/article/download/5542/4640" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1401–1404 (#3718)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1401 · Zderaz (Sderass)</p>
          <p>1401 Prague consistory injunction ordering rival groups of townsmen/scholars to pass each other in the streets without brawling. (Archival summary: An agreement dictates that the scholars of St. Adalbert and Zderaz must walk the streets peacefully without harassing one another.)</p>
          <blockquote class="source-quote">&ldquo;It is also there expressed, that the clerics of the schools of St. Adalbert and Sderaz shall pass by in peaceful agreement, not mutually hindering each other&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. část IV (1401-1404) (1898), p. 35 [Record #3718].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/448?lpage=35" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/448/49.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`4` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_text.offer` (npc_quest_text.offer (P1.14)): Orphaned Continuation Objective. At the end of the quest, Paul offers a second task ('Find him in the town and ask. Bring me the truth'), and Henry agrees. However, because this is just the end of a single-step `travel` quest, the journal immediately logs `log_completed` and drops the player with zero tracker, marker, or active quest to find Tuma.
  - **Option 1:** Move the Tuma confrontation into a separate, chained quest triggered after this one completes.
  - **Option 2:** Change this quest to `multi_step` so the confrontation with Tuma is an actual tracked objective.
  - **Option 3:** Remove the offer to find Tuma entirely and just have Paul vow to handle it himself.
- **[MAJOR] L03** (source_fidelity) at `npc_quest_lines.kind` (kind=travel): Missing Core Story Interaction. As a `travel` quest, Henry can only silently observe Walter rather than 'digging into their complaints' as the source story requires. This forces an unnatural leap of logic where Paul just guesses Tuma is setting them up. It also discards the bio backstory about the stolen messenger coin.
  - **Option 1:** Change `kind` to `ask` or `debate` so Henry can actually confront Walter to uncover the truth.
  - **Option 2:** Rewrite Paul to use the Bio's Messenger dispute (Oswald taking the coin) as the hook for the tavern paranoia.
- **[MAJOR] M04** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here's your ` — slate: 'a lump of ore with silver showing in it, the kind the men keep back for luck'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Missing Physical Reward (M04). Paul explicitly hands over 'your silver ore', but `reward_class` is blank and `reward_groschen` is 0, meaning nothing enters Henry's inventory.)
  - *Current text:* "Just sitting there? Kurva, if Walter isn't planning a fight, it has to be Tuma Mason feeding us lies. I'll have it out with him. Here's your silver ore."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Assign a visible ore or lucky stone GUID to `reward_class` and set `reward_kind` to `item`.
  - **Option 5:** Rewrite Paul's dialogue to offer something off-screen (e.g., 'I owe you a pint' or simply 'You have my thanks').
- **[MINOR] L06** (bible_period) at `npc_quest_text.thanks` (npc_quest_text.thanks): Paul refers to the German master as 'Tuma Mason.' Tuma is a Czech translation of Thomas, undermining the core narrative premise of German/Czech ethnic tensions.
  - **Option 1:** Replace 'Tuma Mason' with 'Master Hans' or 'Master Eichner' across the offer, thanks, and journal logs.
  - **Option 2:** Refer to him simply as 'the German master' without giving a full name.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MINOR] L04** (epistemic) at `npc_quest_lines.log_completed_lied` (npc_quest_lines.log_completed_lied): The `giver_lied` branch journal specifies that 'I told Paul that Walter was indeed rallying his men,' which directly contradicts Henry's spoken lie that 'He hasn't gathered his men, but...'
  - *Proposed Rewrite:* "I told Paul that Walter was glaring at the door and looked ready to start a brawl. He was glad for the warning and gave me the silver ore, but I doubt Walter actually knows anything about it."
- **[MINOR] L05** (bible_period) at `npc_quest_lines.agreed` (npc_quest_lines.agreed): 'Boarding house' is a 19th-century term. In 1403 Bohemia, it would be an inn, lodging house, or bathhouse.
  - *Proposed Rewrite:* "Good lad. The tavern is just a few steps from here, right past the lodging house on the corner. You'll find him sitting outside on a bench. Just keep your distance."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Empty walk-up `greet_offer` node leaves Paul staring mutely before the player interaction prompt (M01).
  - *Proposed Rewrite:* "They think they can push us around. Ty vole, I'll show them."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — The walk-up `opener` is a generic system fallback (M02), squandering the chance to react to Paul's twitchy bio traits.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're expecting trouble. What's wrong?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (npc_quest_lines.accept): `travel` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Standard default `accept` string used instead of a custom Henry line for a travel quest (M03).
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll take a walk down there and see what your old friend is up to."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Paul"]) --> Offer["Offer (travel)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Walter"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Ends the quest while handing out an orphaned verbal objective to go confront Tuma, leaving the player with no tracker. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Same orphaned continuation issue as canonical_full. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Contradiction between spoken lie and journal log. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **MINOR_ISSUES** | Awkwardly withholding info from the person Henry just agreed to scout for, purely to service the edge-case quiet path. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Cleanly abandons. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Paul | `kkut_additive_man_124` | Kuttenberg | `(3074.1, 872.2, 61.8)` | `#player:SetWorldPos({x=3074.1, y=872.2, z=61.8})` |
| **target** | Walter | `kkut_additive_man_123` | Kuttenberg | `(3073.5, 872.5, 61.8)` | `#player:SetWorldPos({x=3073.5, y=872.5, z=61.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Paul:** *"That sly old dog Walter is plotting an ambush at the tavern. If I show my face there, the brawl starts early. Take a quiet look for me and bring back word, and I'll give you a lump of lucky silver ore."*
3. **Pick Choice:** `"Why do you think he's planning an ambush?"` → **Henry:** *"Why do you think he's planning an ambush?"*
4. **Paul:** *"The German master gives his crew the best seams and tells them we're lazy. Walter hates my guts and wants to finish this before payday."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Paul:** *"Good lad. The tavern is just a few steps from here, right past the boarding house on the corner. You'll find him sitting outside on a bench. Just keep your distance."*
7. **HUD Objective:** `Check on Walter at the tavern`
8. **Journal Entry:** *"Paul thinks a rival miner named Walter is planning an ambush at the tavern. I'm to go take a look at what he's doing and report back."*
9. **World Action:** Walk within sight of Walter (pensive).
10. **Journal Entry:** *"I found Walter sitting alone at the tavern, rubbing his joints. He looked pensive and was not gathering any men for an ambush."*
11. **Opening Greeting (Paul):** *"Sakra, what's taking so long? Have you taken a quiet look at Walter down at the tavern yet?"*
12. **Pick Choice:** `"Walter is just sitting alone at the tavern, rubbing his joints and staring into his ale."` → **Henry:** *"Walter is just sitting alone at the tavern, rubbing his joints and staring into his ale."*
13. **Paul:** *"Just sitting there? Kurva, if Walter isn't planning a fight, it has to be Tuma Mason feeding us lies. I'll have it out with him. Here's your silver ore."*
14. **Paul:** *"I wanted to confront Tuma myself, but he'll sack me. He must be paying Walter's men extra to work my seams. Find him in the town and ask. Bring me the truth, and I'll answer anything you want to know."*
15. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
16. **Paul:** *"Good lad. You'll find the German down by Leflirska Street. Just head east from the tavern door, it's barely a stone's throw to where he stands."*
17. **Journal Entry:** *"I told Paul that Walter was just drinking his ale. He gave me the ore he promised, but now he thinks Tuma the master is behind the trouble."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Walter is just sitting alone at the tavern, rubb…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why do you think he's planning an ambush?"` → `"I'll help you."` → `"He hasn't gathered his men, but he is glaring at…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why do you think he's planning an ambush?"` → `"I'll help you."` → `"I went and looked, but what I saw is my own busi…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why do you think he's planning an ambush?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 9915deba67a8
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9915deba67a8 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9915deba67a8 --all-paths
```

