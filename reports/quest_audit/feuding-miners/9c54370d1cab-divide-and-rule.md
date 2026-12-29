# Divide and Rule (`9c54370d1cab`) — Score: **91.0 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Look Before You Leap* (`feuding-miners`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `8` (`13/21` scripted sequences covered)
- **Follows**: `9915deba67a8` (on `truth|lied`)

## 1. Executive Summary & Scorecard

**Summary:** A flawless, highly engaging sequential quest that brilliantly executes the second half of the 'Look Before You Leap' storyline. It captures authentic Kuttenberg ethnic/class friction between Czech hewers and their German master, using pitch-perfect dialogue and robust branching. The only required fixes are minor updates to Paul's freeform bio to reflect knowledge gained in the predecessor scene.

**Player Experience:** Players experience a satisfying payoff to the previous investigation. Confronting the arrogant German master feels earned, and the dialogue branches (persuade, threaten) yield great character moments. The seamless transition from suspecting a rival miner to uncovering the boss's 'divide and rule' tactic is quintessential KCD2 street-level politics.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **91.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | The plot causality is pristine. The transition from the predecessor's false alarm to confronting the true instigator makes logical and economic sense. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Flawless epistemic gating. The minimal-exposition path relies organically on facts Henry learned in the predecessor scene, and lying to Paul ('Tuma is paying them extra because they work harder') brilliantly leans into Paul's existing fears. |
| **Voice & Journal Fluency** | **5 / 5** | Exceptional Henry and NPC voices. Tuma's bilingual cursing ('Gott verdamm mich', 'Scheisse') and Paul's earthy miner slang ('Kurva', 'Sakra') are highly authentic to the shipped game. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Hits the exact ceiling of KCD2 politics (street-level guild friction). Directions are given purely by landmark ('east from the tavern door, it's barely a stone's throw'). |
| **Fun, Stakes & Agency** | **5 / 5** | Highly engaging. Uncovering the boss's manipulative labor practices feels like uncovering a real conspiracy, and putting the arrogant master in his place is deeply satisfying. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Look Before You Leap*) | **`SYMPATHETIC`** | Excellently translates the prompt into a sequential investigation. This second half flawlessly addresses the ethnic and class tension as Henry extracts Tuma's confession about stoking the division. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Perfectly reflects the linguistic and class divisions in Kutná Hora silver mining as codified in the Ius regale montanorum, with the German patrician/foreman managing Czech shift labourers. |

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

The cast's physical bodies and routines perfectly match their roles. However, Paul's ungated freeform opinions and knowledge topics still claim Walter is planning an ambush. Since this scene takes place strictly after the predecessor scene proved Walter is innocent, these bio rows break continuity and must be updated.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Paul (`kkut_additive_man_124`) | miner | labourer (~116g): clothes: Short tunic; headwear: Miner's hood | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |
| **target** | Tuma Mason (`kkut_additive_man_27`) | townsman | burgher (~646g): clothes: Fitted coat; headwear: Courtier's hat, Hemmed hood; weapons: Military sword (sword) | **`PASS`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`2` issues)

- **[MAJOR] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_additive_man_124->kkut_additive_man_123].text` (Paul's Bio Opinion): Paul's opinion claims Walter is gathering a shift for an ambush, but this quest occurs explicitly AFTER Henry already proved Walter is just drinking quietly in the predecessor scene.
  - *Proposed Bio Update:* "That sly old dog steals good ore when the lamps go out. He swallowed my payment and my word, but at least he wasn't plotting an ambush at the tavern."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_124:walter_miner].text` (Paul's Bio Knowledge): Paul's knowledge topic about Walter still claims he is planning an ambush at the tavern, contradicting the predecessor quest's conclusion that kicks off this scene.
  - *Proposed Bio Update:* "He's a sly old dog. When the lamps go out, he pockets the best ore, I know it. Worse, he took my payment for a simple message to the country and did nothing. I thought he was planning an ambush, but it turns out he was just drinking."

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
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth, logical flow with excellent conversational stitching. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Clean. Henry's knowledge of 'seams' comes naturally from the predecessor scene's resolution. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Standard KCD2 hub-looping on skill check failure. The transition to 'threaten' works well. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | The threat leverages the mint's silver, which is a perfect in-world pressure point for a mining foreman. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Henry invents a lie that perfectly aligns with Paul's worst suspicions, yielding a great character reaction. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Paul's furious reaction to Henry withholding the truth is entirely in character. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Excellent, dry execution of the dead target log and dialogue ('Whatever he was doing, he's taken it to the grave'). |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard, functional abandonment path. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Paul | `kkut_additive_man_124` | Kuttenberg | `(3074.1, 872.2, 61.8)` | `#player:SetWorldPos({x=3074.1, y=872.2, z=61.8})` |
| **target** | Tuma Mason | `kkut_additive_man_27` | Kuttenberg | `(3190.0, 636.5, 50.0)` | `#player:SetWorldPos({x=3190.0, y=636.5, z=50.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Paul):** *"Over here, lad. I need a word."*
2. **Pick Choice:** `"You look like you're ready to hit someone."` → **Henry:** *"You look like you're ready to hit someone."*
3. **Paul:** *"I wanted to confront Tuma myself, but he'll sack me. He must be paying Walter's men extra to work my seams. Find him in the town and ask. Bring me the truth, and I'll answer anything you want to know."*
4. **Pick Choice:** `"What makes you think the master is behind this?"` → **Henry:** *"What makes you think the master is behind this?"*
5. **Paul:** *"He still owes me back pay from Easter. He always gives Walter's shift the better seams, and just spits German curses at me when I ask why."*
6. **Pick Choice:** `"I'll find Tuma and ask him."` → **Henry:** *"I'll find Tuma and ask him."*
7. **Paul:** *"Good lad. You'll find the German down by Leflirska Street. Just head east from the tavern door, it's barely a stone's throw to where he stands."*
8. **HUD Objective:** `Ask Tuma Mason about the crews.`
9. **Journal Entry:** *"Paul thinks the German master, Tuma Mason, is lying to the crews to cause trouble. I need to find Tuma around the town and ask him what he's playing at."*
10. **Pick Choice:** `"Paul sent me. He wants to know what you've been telling Walter's crew about his shift."` → **Henry:** *"Paul sent me. He wants to know what you've been telling Walter's crew about his shift."*
11. **Tuma Mason:** *"I tell them the truth! That Paul is a clumsy brute who ruins his tools and slows the whole pit down. Now leave me to my business."*
12. **Pick Choice:** `"Paul thinks you're cheating him out of his seams. If you don't give me the truth, he's going to come down here and ask you himself."` → **Henry:** *"Paul thinks you're cheating him out of his seams. If you don't give me the truth, he's going to come down here and ask you himself."*
13. **Tuma Mason:** *"Mein Gott, fine! I lie to them both. If they don't hate each other, they'll turn on me and demand a fair wage."*
14. **Journal Entry:** *"Tuma Mason eventually admitted to spinning lies to both crews so they stay divided and never demand a fair wage."*
15. **Opening Greeting (Paul):** *"Have you spoken to Master Tuma yet, mate? I need to know what that German bastard is telling the men."*
16. **Pick Choice:** `"Tuma admits he lies to both crews to keep you fighting, so you won't unite and ask for a fair wage."` → **Henry:** *"Tuma admits he lies to both crews to keep you fighting, so you won't unite and ask for a fair wage."*
17. **Paul:** *"Sakra, I knew it! The German bastard is playing us all for fools. Thanks for the truth, mate. Anything you want to know from me now, you've only to ask."*
18. **Journal Entry:** *"I told Paul the truth about the master's lies, and he promised to help me however he can. Now he knows exactly who to blame for his empty purse."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're ready to hit someone."` → `"I'll find Tuma and ask him."` → `"Paul sent me. He wants to know what you've been …"` → `"Paul thinks you're cheating him out of his seams…"` → `"Tuma admits he lies to both crews to keep you fi…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're ready to hit someone."` → `"What makes you think the master is behind this?"` → `"I'll find Tuma and ask him."` → `"Paul sent me. He wants to know what you've been …"` → `"Paul thinks you're cheating him out of his seams…"` → `"Paul sent me. He wants to know what you've been …"` → `"You can either tell me the truth quietly, or I c…"` → `"Tuma admits he lies to both crews to keep you fi…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're ready to hit someone."` → `"What makes you think the master is behind this?"` → `"I'll find Tuma and ask him."` → `"Paul sent me. He wants to know what you've been …"` → `"You can either tell me the truth quietly, or I c…"` → `"Tuma admits he lies to both crews to keep you fi…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like you're ready to hit someone."` → `"What makes you think the master is behind this?"` → `"I'll find Tuma and ask him."` → `"Tuma is just paying Walter's crew extra because …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like you're ready to hit someone."` → `"What makes you think the master is behind this?"` → `"I'll find Tuma and ask him."` → `"Paul sent me. He wants to know what you've been …"` → `"Paul thinks you're cheating him out of his seams…"` → `"I spoke to the master, but I'm not going to tell…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're ready to hit someone."` → `"I'll find Tuma and ask him."` → `"Tuma Mason is dead. Whatever he was doing, he's …"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're ready to hit someone."` → `"What makes you think the master is behind this?"` → `"I'll find Tuma and ask him."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 9c54370d1cab
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9c54370d1cab --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9c54370d1cab --all-paths
```

