# Look Before You Leap (`9915deba67a8`) — Score: **75.5 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Look Before You Leap* (`feuding-miners`) | **Kind**: `travel` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `5` (`10/15` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A strong, mechanically sound `travel` observation quest that beautifully captures the historical tension between Czech shift miners and German foremen. The core path is authentic, using the 'fear of a brawl' to pivot into a larger realization about the mine master stoking the feud. The primary issues are a direct text contradiction in the `lied` branch between Henry's dialogue and the journal, and Paul's freeform bio/card spoiling the realization about Tuma Mason before the quest concludes.

**Player Experience:** The player meets a hot-headed miner expecting a brawl, but the passive observation reveals the rival is just a tired man dreading a fight. The sudden realization that the master is stoking the feud is a great hook for the next quest. However, if the player attempts to lie to Paul, Henry's dialogue claims Walter isn't gathering men while the journal insists Henry said the opposite. Additionally, speaking to Paul outside the quest leaks the Tuma twist too early, and Paul's dialogue assumes Henry is standing near the tavern rather than down in the mining pits.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **75.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot works well as a passive observation quest. The leap to Tuma Mason is a bit sudden if Henry skips the 'more' questions, but Paul's internal logic holds. Location assumptions and the dialogue/journal mismatch drag it down. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | The 'lied' branch features a glaring contradiction between Henry's spoken lie and the recorded journal. Paul's freeform bio also leaks the ending twist pre-quest. |
| **Voice & Journal Fluency** | **5 / 5** | The dialogue is extremely authentic and earthy. 'That sly old dog', 'Sakra', 'Kurva', and 'just sitting alone... staring into his ale' capture KCD2's tone beautifully. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Captures the Czech/German miner friction perfectly, uses period settings (boarding house, Leflirska Street), and fits the grounded historical parallel. |
| **Fun, Stakes & Agency** | **4 / 5** | A nice, tense setup where Henry expects a fight but finds a tired old man trying to avoid one. Excellent pivot to the real culprit. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Look Before You Leap*) | **`SYMPATHETIC`** | Adapts the source story's premise (miners feuding because the German boss is stoking it) perfectly, splitting the narrative into a sensible observation scene that naturally leads into confronting the master. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately maps the Ius regale montanorum social dynamics (German master 'Tuma' managing Czech shift laborers 'Paul/Walter') and channels medieval civic ordinances against brawling into a tense, grounded scenario. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Paul's bio card and ungated knowledge topics prematurely reveal that he suspects Tuma Mason of playing the crews against each other, which spoils the turning point at the end of this quest. His generic help replies also mention drinking ale, which clashes with his schedule consisting only of mining and sleeping.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Paul (`kkut_additive_man_124`) | miner | labourer (~116g): clothes: Short tunic; headwear: Miner's hood | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |
| **target** | Walter (`kkut_additive_man_123`) | miner | labourer (~275g): clothes: Miner's tunic; headwear: Coif, Felt cap | **`PASS`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.lie` (npc_quest_lines.lie): Dialogue says Walter hasn't gathered his men, but the journal claims Henry told Paul that Walter WAS rallying his men. Henry should lie and tell Paul what he wants to hear to match the journal and Paul's reaction.
  - *Proposed Rewrite:* "He's gathering his men and glaring at the door. It looks like an ambush."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_124].card` (npc_person[kkut_additive_man_124].card): Paul's bio card front-loads his realization about Tuma Mason playing the crews against each other, which spoils the twist at the end of this quest.
  - *Proposed Bio Update:* "You bark your words, stand too close to people, and constantly tap your calloused fingers on your belt. You are a hot-headed hewer who boasts of your physical strength. You are convinced that Walter, a rival miner, is planning an ambush at the tavern. You want a stranger to go and quietly spy on him to see if he's gathering his men for a brawl."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_124:tuma_mason].after_quest` (npc_knowledge[kkut_additive_man_124:tuma_mason].after_quest): Paul's ungated knowledge topic about Tuma Mason leaks that he suspects Tuma of stoking bad blood, ruining his surprise deduction in P1.14.
  - *Proposed Bio Update:* "9915deba67a8"
- **[MINOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.agreed` (npc_quest_lines.agreed): Paul claims 'The tavern is just a few steps from here', but since his KCD2 routine consists entirely of mining, Henry will likely speak to him deep in the pits.
  - *Proposed Rewrite:* "Good lad. You'll find him sitting outside the tavern, right by the boarding house on the corner. Just keep your distance."
- **[POLISH] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_seed_answer[kkut_additive_man_124:help_0].text` (npc_seed_answer[kkut_additive_man_124:help_0].text): Paul claims he wants to drink his ale in peace, but his KCD2 routine only has mining and sleeping, no tavern time.
  - *Proposed Bio Update:* "I've got no more use for favours. Let me swing my pick in peace."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Paul's dialogue assumes Henry is standing 'a few steps' from the tavern, which clashes with Paul's deep-mining routine. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same location assumption issue as canonical_full. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Henry's spoken lie claims Walter hasn't gathered his men, but the journal records that Henry told Paul Walter WAS rallying his men. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Flawless withheld-truth branch. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard clean abandonment. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Paul | `kkut_additive_man_124` | Kuttenberg | `(3074.1, 872.2, 61.8)` | `#player:SetWorldPos({x=3074.1, y=872.2, z=61.8})` |
| **target** | Walter | `kkut_additive_man_123` | Kuttenberg | `(3073.5, 872.5, 61.8)` | `#player:SetWorldPos({x=3073.5, y=872.5, z=61.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Paul):** *"You there! You look like you've got a steady pair of eyes. I need someone who won't start a brawl the second they walk into a tavern."*
2. **Pick Choice:** `"You look like you're expecting trouble. What's going on?"` → **Henry:** *"You look like you're expecting trouble. What's going on?"*
3. **Paul:** *"That sly old dog Walter is plotting an ambush at the tavern. If I show my face there, the brawl starts early. Take a quiet look for me and bring back word, and I'll give you a lump of lucky silver ore."*
4. **Pick Choice:** `"Why do you think he's planning an ambush?"` → **Henry:** *"Why do you think he's planning an ambush?"*
5. **Paul:** *"The German master gives his crew the best seams and tells them we're lazy. Walter hates my guts and wants to finish this before payday."*
6. **Pick Choice:** `"Alright, I'll go and take a quiet look at him."` → **Henry:** *"Alright, I'll go and take a quiet look at him."*
7. **Paul:** *"Good lad. The tavern is just a few steps from here, right past the boarding house on the corner. You'll find him sitting outside on a bench. Just keep your distance."*
8. **HUD Objective:** `Check on Walter at the tavern`
9. **Journal Entry:** *"Paul thinks a rival miner named Walter is planning an ambush at the tavern. I'm to go take a look at what he's doing and report back."*
10. **World Action:** Walk within sight of Walter (pensive).
11. **Journal Entry:** *"I found Walter sitting alone at the tavern, rubbing his joints. He looked pensive and was not gathering any men for an ambush."*
12. **Opening Greeting (Paul):** *"Sakra, what's taking so long? Have you taken a quiet look at Walter down at the tavern yet?"*
13. **Pick Choice:** `"Walter is just sitting alone at the tavern, rubbing his joints and staring into his ale."` → **Henry:** *"Walter is just sitting alone at the tavern, rubbing his joints and staring into his ale."*
14. **Paul:** *"Just sitting there? Kurva, if Walter isn't planning a fight, it has to be Tuma Mason feeding us lies. I'll have it out with him. Here's your silver ore."*
15. **Paul:** *"I wanted to confront Tuma myself, but he'll sack me. He must be paying Walter's men extra to work my seams. Find him in the town and ask. Bring me the truth, and I'll answer anything you want to know."*
16. **Pick Choice:** `"I'll find Tuma and ask him."` → **Henry:** *"I'll find Tuma and ask him."*
17. **Paul:** *"Good lad. You'll find the German down by Leflirska Street. Just head east from the tavern door, it's barely a stone's throw to where he stands."*
18. **Journal Entry:** *"I told Paul that Walter was just drinking his ale. He gave me the ore he promised, but now he thinks Tuma the master is behind the trouble."*
19. **HUD Objective:** `[Chained Follow-Up Quest `9c54370d1cab` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're expecting trouble. What's g…"` → `"Alright, I'll go and take a quiet look at him."` → `"Walter is just sitting alone at the tavern, rubb…"` → `"I'll find Tuma and ask him."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like you're expecting trouble. What's g…"` → `"Why do you think he's planning an ambush?"` → `"Alright, I'll go and take a quiet look at him."` → `"He hasn't gathered his men, but he is glaring at…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like you're expecting trouble. What's g…"` → `"Why do you think he's planning an ambush?"` → `"Alright, I'll go and take a quiet look at him."` → `"I went and looked, but what I saw is my own busi…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're expecting trouble. What's g…"` → `"Why do you think he's planning an ambush?"` → `"Alright, I'll go and take a quiet look at him."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 9915deba67a8
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9915deba67a8 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9915deba67a8 --all-paths
```

