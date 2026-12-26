# Dead Stone (`f880a070a7cb`) — Score: **68.7 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Tally Slate* (`the-ore-tally`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `7` (`12/20` scripted sequences covered)
- **Follows**: `d2269763a8cc` (on `truth|lied`)

## 1. Executive Summary & Scorecard

**Summary:** This quest serves as a grounded, satisfying continuation of 'The Tally Slate' storyline, faithfully adhering to the street-level labor dispute themes of 1403 Kuttenberg. The dialogue is well-characterised, and the integration of period mining elements is excellent. However, the scene suffers from a major narrative logic flaw in the 'pay' branch, where Henry pays the debtor (Lambert) his own silver to settle the debt owed to the giver (William), which makes no economic sense. Additionally, the quest description is improperly written in the 3rd person, and the scene relies on a generic opener. Reframing the 'pay' option as a small bribe to correct the ledger resolves the logic discrepancy completely.

**Player Experience:** Players will appreciate the direct continuation of the dispute and the ability to confront the haughty foreman with the truth they uncovered earlier. The satisfaction of finally securing William's holiday coin is palpable. However, players who choose the 'pay' option will be deeply confused as to why they are handing their own silver to the man who owes the money, only to then pretend they retrieved the coin for William. Furthermore, failing the threaten check and getting into a fistfight will result in a slightly jarring journal entry that claims they only 'threatened' the foreman.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **21.7** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **68.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The core dispute is logical, but the 'pay' branch completely inverts economic sense by having Henry pay a debtor to settle a debt owed to the giver. The missing 'beaten' log also creates a minor narrative gap if a brawl occurs. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Perfect epistemic isolation regarding the Thursday tally knowledge (which players legitimately unearned in the predecessor quest). Scored slightly down due to the generic opener failing to stitch the conversation smoothly from the prior quest. |
| **Voice & Journal Fluency** | **4 / 5** | Character dialogue is highly authentic with excellent class markers ('Ay', 'Mein Gott', 'St. Barbara'). Dropped to a 4 solely because the quest description breaks the Bible rule by being written in the 3rd person rather than Henry's 1st-person voice. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless adherence to 1403 Bohemia world texture. Mentioning the offscreen 'Master Jacob' and using landmarks ('North houses', 'past the smithy') anchors the quest perfectly in Kuttenberg. |
| **Fun, Stakes & Agency** | **4 / 5** | The stakes are intensely human (a week's bread/holiday coin). Confronting Lambert is satisfying, though he yields a bit quickly to persuasion without much pushback. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *The Tally Slate*) | **`SYMPATHETIC`** | The scene sympathetically adapts the conclusion of the source story, condensing the sprawling tavern brawl into a focused 'beat' quest confrontation at the foreman's post, which fits cleanly within engine capabilities while preserving the class tension. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Strong integration of 14th-century Kuttenberg mining context, including St. Barbara as the patron saint, tally slates, drink money (holiday coin), and the historical friction between Czech hewers and German foremen. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `travel` to the washer and a tell / lie return to two givers, with the brawl staged through `brawl_with` (`behaviors.md` §7) as the fourth outcome, ended at the first knock-out. The pit and the baskets are never shown; the washers do work the stream in the shipped routines, so the marker sits on him. This is the street-level ceiling for politics the bible allows, and sits beside *Feuding Miners* as the same fault line in a smaller frame.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Consistory acts 1401–1404 (#3718)** (*Direct Bohemian Archival Record*, 1401 · Zderaz (Sderass)): An agreement dictates that the scholars of St. Adalbert and Zderaz must walk the streets peacefully without harassing one another.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. část IV (1401-1404) (1898), p. 35 [Record #3718]. — [Primary Edition](https://www.rbmonline.cz/portal/book/448?lpage=35) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/448/49.jpg)
  - *Primary Excerpt (trans.):* "It is also there expressed, that the clerics of the schools of St. Adalbert and Sderaz shall pass by in peaceful agreement, not mutually hindering each other"
- **Visitation 1379–82 (#492)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Hostomice (Hostomicz)): The vicar of Jince and two other priests played dice with a bathhouse keeper in Hostomice. They ended up cursing at each other with the worst words and nearly got into a physical fight.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 146 [Record #492]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=146) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/148.jpg)
  - *Primary Excerpt (trans.):* "on the morrow of All Saints lord Gilko, vicar in Jinecz, and two other priests in Hostomicz around Martin played dice with a certain bath-keeper and there, with the said witness present, they rebuked each other with the worst words, wanting to strike each o..."
- **Kutná Hora Mining, Minting & Parish Institutions in the Long 14th Century** (*Primary Period Work / Event*, 14th–early 15th c. · Kutná Hora & Sedlec Abbey): Documents the historical tensions around Wenceslaus IV's weakening Prague groschen, Italian Court coiners, Czech hewers vs. German foremen, and Sedlec Abbey's parish/burial monopoly.
  - *Citation:* Sociální studia, 'Město a společnost: Kutná Hora v dlouhém 14. století' (Masaryk University); Wenceslas II, Ius regale montanorum (c. 1300). — [Primary Edition](https://journals.muni.cz/socialni_studia/article/download/5542/4640)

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
            <h3>Consistory acts 1401–1404 (#3718)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1401 · Zderaz (Sderass)</p>
          <p>An agreement dictates that the scholars of St. Adalbert and Zderaz must walk the streets peacefully without harassing one another.</p>
          <blockquote class="source-quote">&ldquo;It is also there expressed, that the clerics of the schools of St. Adalbert and Sderaz shall pass by in peaceful agreement, not mutually hindering each other&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. část IV (1401-1404) (1898), p. 35 [Record #3718].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/448?lpage=35" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/448/49.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#492)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Hostomice (Hostomicz)</p>
          <p>The vicar of Jince and two other priests played dice with a bathhouse keeper in Hostomice. They ended up cursing at each other with the worst words and nearly got into a physical fight.</p>
          <blockquote class="source-quote">&ldquo;on the morrow of All Saints lord Gilko, vicar in Jinecz, and two other priests in Hostomicz around Martin played dice with a certain bath-keeper and there, with the said witness present, they rebuked each other with the worst words, wanting to strike each other.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 146 [Record #492].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=146" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/148.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Kutná Hora Mining, Minting &amp; Parish Institutions in the Long 14th Century</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">14th–early 15th c. · Kutná Hora &amp; Sedlec Abbey</p>
          <p>Documents the historical tensions around Wenceslaus IV&#x27;s weakening Prague groschen, Italian Court coiners, Czech hewers vs. German foremen, and Sedlec Abbey&#x27;s parish/burial monopoly.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Sociální studia, &#x27;Město a společnost: Kutná Hora v dlouhém 14. století&#x27; (Masaryk University); Wenceslas II, Ius regale montanorum (c. 1300).</span>
            <span class="source-links"><a href="https://journals.muni.cz/socialni_studia/article/download/5542/4640" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L05** (narrative_sense) at `npc_quest_text.log_completed_threatened` (P3.18): The quest lacks a dedicated 'log_completed_beaten' for when Henry fails the threaten check and must beat Lambert in a fistfight. Failing 'threaten' currently triggers this 'threatened' log, which inaccurately implies Henry succeeded with words alone.
  - **Option 1:** Add a 'log_completed_beaten' state to the Skald graph and hook it to the combat victory outcome.
  - **Option 2:** Revise this 'log_completed_threatened' text to be ambiguous enough to cover both a verbal threat and a physical beating (e.g., 'I made it clear to Lambert he had no choice but to hand over the coin.').

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L01** (narrative_sense) at `npc_quest_lines.pay` (P5.11): The 'pay' option currently has Henry paying Lambert his own silver to settle William's tally, which makes no economic sense since Lambert is the one who owes William. It should be reframed as a small bribe to get Lambert to correct the ledger and hand over the coin.
  - *Proposed Rewrite:* "Look, here's a few groschen for your own pocket. Just correct the ledger and hand over his drink money."
- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.pay_yes` (P5.12): Lambert's response to 'pay' currently assumes Henry is paying William's debt for him, rather than bribing him to pay what he owes.
  - *Proposed Rewrite:* "You're bribing me to correct my own tally? Hmph. Fine. Give him his holiday coin and tell him we are finished."
- **[MAJOR] L03** (narrative_sense) at `npc_quest_text.log_completed_paid` (P5.16): The journal log for the 'pay' branch states Henry paid the silver 'to resolve the tally dispute', which is economically confusing. It should reflect the bribe out of Henry's pocket.
  - *Proposed Rewrite:* "Lambert was stubborn, so I had to slip him a few groschen of my own to amend the ledger and hand over William's holiday coin."
- **[MINOR] L04** (voice_fluency) at `npc_quest_text.description` (DESC): The quest description is written in the 3rd person, violating the Bible rule that descriptions must be in Henry's 1st-person past-tense voice.
  - *Proposed Rewrite:* "William the hewer was docked part of his ore haul by Lambert the foreman, which cost him his holiday money. Even though the German simply forgot the count rather than cheating him, I promised to help William get his coin back."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up 'greet_offer' sequence has an empty string, causing a silent stare before the dialogue menu opens.
  - *Proposed Rewrite:* "[npc_greet] Ay, you're back! Don't just stand there, that stubborn German still owes me my coin!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses the generic fallback opener instead of contextually linking to the predecessor quest where Henry agreed to confront the foreman.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You're certain you want me to shake down the foreman for your coin?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to William"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Lambert"]
    Target -- "persuade" --> TurnIn["Return to William"]
    Target -- "threaten" --> TurnIn["Return to William"]
    Target -- "pay" --> TurnIn["Return to William"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean, logical resolution bridging the previous quest's findings into a satisfying confrontation. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Functions perfectly without the optional 'more' context. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Failing the threaten check leads to a brawl, but the journal inaccurately records the resolution as a successful verbal threat. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Standard coercion path; works cleanly. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Henry pays the debtor to settle the debt, which makes zero economic sense and contradicts Henry's later claim that he retrieved the coin. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Excellent, dry reaction to death from the giver, fitting the KCD2 gallows humor perfectly. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandonment flow. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | William | `kkut_additive_man_120` | Kuttenberg | `(3069.8, 873.5, 61.9)` | `#player:SetWorldPos({x=3069.8, y=873.5, z=61.9})` |
| **target** | Lambert | `kkut_additive_man_314` | Kuttenberg | `(2745.2, 793.3, 77.8)` | `#player:SetWorldPos({x=2745.2, y=793.3, z=77.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **William:** *"So he simply forgot my count! That stubborn bastard owes me my holiday coin. Go to the North houses and make Lambert pay my drink money. I can't strike a foreman without hanging, but you can make him cough it up."*
3. **Pick Choice:** `"Why won't you just talk to him yourself?"` → **Henry:** *"Why won't you just talk to him yourself?"*
4. **William:** *"If I speak to him, I'll end up braining him with a pickaxe. The man crossed out a week's bread just because his memory failed him."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **William:** *"Good. You'll find him up at the North houses. Just head south-west from here, a short walk past the smithy."*
7. **HUD Objective:** `Make Lambert pay William's drink money.`
8. **Journal Entry:** *"William the hewer asked me to find Lambert the foreman up at the North houses. I need to make the German pay the holiday drink money he owes William for the docked ore."*
9. **Pick Choice:** `"William sent me about his St. Barbara's tally. He wants the drink money for the ore you docked."` → **Henry:** *"William sent me about his St. Barbara's tally. He wants the drink money for the ore you docked."*
10. **Lambert:** *"That hot-headed fool sent you? He only sent up nine baskets of ore. I tallied the slate on Saturday myself."*
11. **Pick Choice:** `"Ralph heard you acknowledge all twelve baskets on Thursday. You just forgot the count by Saturday."` → **Henry:** *"Ralph heard you acknowledge all twelve baskets on Thursday. You just forgot the count by Saturday."*
12. **Lambert:** *"Mein Gott, Thursday... perhaps I did. Fine, take his holiday coin to him and tell him we're finished."*
13. **Opening Greeting (William):** *"Ay, lad, don't tell me you haven't rattled Lambert yet? I want my drink money out of him!"*
14. **Pick Choice:** `"Here is the holiday coin he owed you."` → **Henry:** *"Here is the holiday coin he owed you."*
15. **William:** *"Ay, let me see! By St. Barbara, you actually got it! Here's a few groschen for your trouble."*
16. **Journal Entry:** *"I argued with Lambert until he handed over the holiday coin for the missing haul. I brought the money back to William and was rewarded."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"William sent me about his St. Barbara's tally. H…"` → `"Ralph heard you acknowledge all twelve baskets o…"` → `"Here is the holiday coin he owed you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why won't you just talk to him yourself?"` → `"I'll help you."` → `"William sent me about his St. Barbara's tally. H…"` → `"Ralph heard you acknowledge all twelve baskets o…"` → `"You're going to pay him right now, or I'll break…"` → `"Here is the holiday coin he owed you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why won't you just talk to him yourself?"` → `"I'll help you."` → `"William sent me about his St. Barbara's tally. H…"` → `"You're going to pay him right now, or I'll break…"` → `"Here is the holiday coin he owed you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why won't you just talk to him yourself?"` → `"I'll help you."` → `"William sent me about his St. Barbara's tally. H…"` → `"Look, take this silver. Give it to him and tell …"` → `"Here is the holiday coin he owed you."`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Lambert is dead. There won't be any drink money."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why won't you just talk to him yourself?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest f880a070a7cb
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest f880a070a7cb --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest f880a070a7cb --all-paths
```

