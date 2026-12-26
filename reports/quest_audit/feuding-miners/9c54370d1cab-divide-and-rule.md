# Divide and Rule (`9c54370d1cab`) — Score: **84.2 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Look Before You Leap* (`feuding-miners`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `9` (`14/22` scripted sequences covered)
- **Follows**: `9915deba67a8` (on `truth|lied`)

## 1. Executive Summary & Scorecard

**Summary:** The quest functions perfectly as the narrative capstone to the 'feuding-miners' storyline. It clearly lays out the real historical and linguistic fissures in 1403 Kutná Hora and lands on a satisfying conclusion where the master's divide-and-conquer strategy is exposed. The dialogue flows well, the voice captures the grittiness of the miners, and the offscreen resolution relies smartly on character dynamics. A few minor epistemic leaks in the coercion branches and missing custom hook strings require quick auto-fixes to meet the gold standard.

**Player Experience:** Players who enjoyed the suspense of checking the tavern for an ambush in the first part will find this a satisfying payoff. They get to confront the arrogant German master and either squeeze the truth out of him or collude in the lies to keep the miners fighting. The gallows humour shines when Tuma dies mid-quest, and the dialogue gives the player a real sense of the working-class tensions of the era.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.8** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **84.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Logical plot causality. Tuma’s motivation for dividing his workforce makes economic sense, and all endings align well with the overall arc of the story. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Mostly clean, but contains a minor leak in the `persuade` check (assumes knowledge of 'short wages' hidden behind an optional `more` question) and a wild bluff in the `threaten` check that pulls an unearned mint-theft accusation out of thin air. |
| **Voice & Journal Fluency** | **5 / 5** | Paul's and Tuma's voices are excellently differentiated by class and ethnicity. The death logs and reactions have the perfect dry, sardonic tone required of KCD2. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | A flawless fit for 1403. Uses authentic landmarks for directions, accurately reflects the German/Czech tension without dragging in global politics, and respects all constraints regarding what happens on- and off-screen. |
| **Fun, Stakes & Agency** | **5 / 5** | Offers good agency to the player, allowing them to pursue the truth, take a bribe, threaten the master, or even lie to the giver to maliciously fuel the feud. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Look Before You Leap*) | **`SYMPATHETIC`** | The quest fulfills its brief beautifully, pivoting the tension away from physical violence and onto the socio-economic manipulation by the German master, keeping the underlying human stakes grounded. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately represents the class and ethnic divide inside Bohemian mining corporations of the period (German Těžaři shareholders vs. Czech Havíři labour), consistent with the 'Ius regale montanorum' framework. |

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

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L01** (epistemic) at `npc_quest_lines.persuade` (P2.09): Epistemic leak. Henry mentions that Paul is looking for someone to blame for his 'short wages'. If Henry skipped the optional 'more' question, he never learned about the short back pay, making this line unearned.
  - *Proposed Rewrite:* "Paul is looking for blood. If you don't tell me the truth, he's going to come down here and beat it out of you himself."
- **[MAJOR] L02** (epistemic) at `npc_quest_lines.threaten` (P3.13): Henry attempts to bluff Tuma by accusing him of 'keeping the mint's silver for yourself'. This leaps straight to treason/high-level crime without any grounding, which breaks the low-stakes domestic rule. Threatening to expose him to the rival crew is much more grounded.
  - *Proposed Rewrite:* "You can either tell me the truth quietly, or I can go tell Walter's crew that you've been playing them for fools too."
- **[MINOR] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up sequence is missing a voiced string. Given Henry is in the middle of a continuous errand for Paul, an impatient bark works well here.
  - *Proposed Rewrite:* "Are you going to find that German or just stand there?"
- **[POLISH] L06** (voice_fluency) at `npc_quest_lines.log_abandoned` (P9.12): The default abandoned journal is a bit robotic and lacks Henry's personality.
  - *Proposed Rewrite:* "I told Paul I wasn't going to play messenger for him after all. He can sort out his own wages."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Generic fallback opener 'Is there anything I can help you with?' breaks continuity. Henry should be prompting Paul for the next step of the current problem.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "I'm ready to talk to Tuma."
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (M03): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Uses generic 'I'll help you' instead of a custom tailored acceptance.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll track down the master and see what he has to say."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Paul"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Tuma Mason"]
    Target -- "persuade" --> TurnIn["Return to Paul"]
    Target -- "threaten" --> TurnIn["Return to Paul"]
    Target -- "pay" --> TurnIn["Return to Paul"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | A clean, straightforward resolution. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | The `persuade` check improperly references 'short wages', a detail only revealed if Henry asks the optional `more` question. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | The `threaten` option bluffs about stealing from the mint, an accusation that is too specific, high-level, and completely ungrounded from the preceding dialogue. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Same unearned bluff regarding 'the mint's silver'. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **PASS** | Works as intended. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Excellent implementation of the rogue branch. It weaponizes Paul's existing paranoia. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | A totally appropriate way to anger the giver and lose the reward. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Gallows humour is on point. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Routine exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Paul | `kkut_additive_man_124` | Kuttenberg | `(3074.1, 872.2, 61.8)` | `#player:SetWorldPos({x=3074.1, y=872.2, z=61.8})` |
| **target** | Tuma Mason | `kkut_additive_man_27` | Kuttenberg | `(3190.0, 636.5, 50.0)` | `#player:SetWorldPos({x=3190.0, y=636.5, z=50.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Paul:** *"I wanted to confront Tuma myself, but he'll sack me. He must be paying Walter's men extra to work my seams. Find him in the town and ask. Bring me the truth, and I'll answer anything you want to know."*
3. **Pick Choice:** `"What makes you think the master is behind this?"` → **Henry:** *"What makes you think the master is behind this?"*
4. **Paul:** *"He still owes me back pay from Easter. He always gives Walter's shift the better seams, and just spits German curses at me when I ask why."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Paul:** *"Good lad. You'll find the German down by Leflirska Street. Just head east from the tavern door, it's barely a stone's throw to where he stands."*
7. **HUD Objective:** `Ask Tuma Mason about the crews.`
8. **Journal Entry:** *"Paul thinks the German master, Tuma Mason, is lying to the crews to cause trouble. I need to find Tuma around the town and ask him what he's playing at."*
9. **Pick Choice:** `"Paul sent me. He wants to know what you've been telling Walter's crew about his shift."` → **Henry:** *"Paul sent me. He wants to know what you've been telling Walter's crew about his shift."*
10. **Tuma Mason:** *"I tell them the truth! That Paul is a clumsy brute who ruins his tools and slows the whole pit down. Now leave me to my business."*
11. **Pick Choice:** `"Paul is looking for someone to blame for his short wages. If you don't give me the truth, he's going to come for you himself."` → **Henry:** *"Paul is looking for someone to blame for his short wages. If you don't give me the truth, he's going to come for you himself."*
12. **Tuma Mason:** *"Mein Gott, fine! I lie to them both. If they don't hate each other, they'll turn on me and demand a fair wage."*
13. **Journal Entry:** *"Tuma Mason eventually admitted to spinning lies to both crews so they stay divided and never demand a fair wage."*
14. **Opening Greeting (Paul):** *"Have you spoken to Master Tuma yet, mate? I need to know what that German bastard is telling the men."*
15. **Pick Choice:** `"Tuma admits he lies to both crews to keep you fighting, so you won't unite and ask for a fair wage."` → **Henry:** *"Tuma admits he lies to both crews to keep you fighting, so you won't unite and ask for a fair wage."*
16. **Paul:** *"Sakra, I knew it! The German bastard is playing us all for fools. Thanks for the truth, mate. Anything you want to know from me now, you've only to ask."*
17. **Journal Entry:** *"I told Paul the truth about the master's lies, and he promised to help me however he can. Now he knows exactly who to blame for his empty purse."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Paul sent me. He wants to know what you've been …"` → `"Paul is looking for someone to blame for his sho…"` → `"Tuma admits he lies to both crews to keep you fi…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"What makes you think the master is behind this?"` → `"I'll help you."` → `"Paul sent me. He wants to know what you've been …"` → `"Paul is looking for someone to blame for his sho…"` → `"You can either tell me the truth quietly, or I c…"` → `"Tuma admits he lies to both crews to keep you fi…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"What makes you think the master is behind this?"` → `"I'll help you."` → `"Paul sent me. He wants to know what you've been …"` → `"You can either tell me the truth quietly, or I c…"` → `"Tuma admits he lies to both crews to keep you fi…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"Is there anything I can help you with?"` → `"What makes you think the master is behind this?"` → `"I'll help you."` → `"Paul sent me. He wants to know what you've been …"` → `"Maybe some silver will loosen your tongue. Just …"` → `"Tuma admits he lies to both crews to keep you fi…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"What makes you think the master is behind this?"` → `"I'll help you."` → `"Tuma is just paying Walter's crew extra because …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"What makes you think the master is behind this?"` → `"I'll help you."` → `"Paul sent me. He wants to know what you've been …"` → `"Paul is looking for someone to blame for his sho…"` → `"I spoke to the master, but I'm not going to tell…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Tuma Mason is dead. Whatever he was doing, he's …"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"What makes you think the master is behind this?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 9c54370d1cab
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9c54370d1cab --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9c54370d1cab --all-paths
```

