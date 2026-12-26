# The Tally Slate (`d2269763a8cc`) — Score: **52.7 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Tally Slate* (`the-ore-tally`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`15/25` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A thematic adaptation of Kuttenberg's historical mining tensions, featuring strong class-based dialogue and period-authentic details (St. Barbara, tally slates). However, a critical mechanical mismatch occurs at hand-in: the giver issues a second set of instructions to confront a foreman, but the quest lacks the nodes to support this and simply completes, stranding the player. Additionally, a promised physical reward is missing its inventory payload.

**Player Experience:** The player is hooked by a grounded, everyday grievance with authentic ethnic tensions. Talking to Ralph the washer offers a great character moment. But returning to William results in confusion when he hands over a non-existent luck-stone and commands the player to march to the North houses to extort a foreman—only for the quest to abruptly finish and vanish from the journal.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **14.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **17.4** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **52.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | A strong setup that is ruined mechanically by the ending. The giver explicitly tasks Henry with a new objective to confront the foreman at the North houses, but because this is a simple 'ask' quest, the quest completes immediately, breaking causality. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Information flow is clean. Henry knows Lambert's name from the initial offer, making the lie branch logically sound even if he skips the optional questions. |
| **Voice & Journal Fluency** | **4 / 5** | Ralph's 'I only count the water' and William's furious oaths are fantastic character writing. Henry's lines are somewhat generic on the mechanical nodes (opener, accept), slightly bringing down an otherwise stellar script. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless integration of Kuttenberg's historical mining dynamics, referencing St. Barbara, tally slates, the Czech-German labor tension, and authentic local geography. |
| **Fun, Stakes & Agency** | **3 / 5** | The core dispute and characters are excellent, providing a compelling slice of life. However, the phantom objective given at hand-in completely derails the ending, leaving the player confused. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *The Tally Slate*) | **`PARTIAL_DRIFT`** | The quest captures the essence of the source story's labor dispute but tries to cram the second half of the narrative (confronting the foreman) into the post-hand-in dialogue of a simple 'ask' quest, resulting in a broken narrative promise. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Excellent use of period Kuttenberg mining dynamics, St. Barbara oaths, and Czech-German labor tensions. |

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

### A. Requires Human Input (`3` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_text.offer` (P1.17): The hand-in sequence (thanks) transitions into a second set of offer/accept/agreed dialogue where William tells Henry to confront Lambert. Because this is a simple 'ask' quest, there are no graph nodes for this new objective; the quest simply completes, leaving a broken narrative promise.
  - **Option 1:** Remove the second offer/accept/agreed sequence entirely and let William's anger be the conclusion.
  - **Option 2:** Change the quest 'kind' to something that supports a multi-stage dispute or brawl resolution.
  - **Option 3:** Have William explicitly state he's going to the tavern to settle it himself, resolving the narrative off-screen without giving Henry a fake objective.
- **[MAJOR] L02** (reward_world) at `npc_quest_text.thanks` (M04): William says 'Here's your stone' and the description promises a luck-stone, but reward_class is empty and reward_groschen is 0, so the player receives nothing in their inventory.
  - **Option 1:** Assign a specific miscellaneous item GUID (like a generic rock/ore) to reward_class.
  - **Option 2:** Rewrite the text to offer groschen instead and set reward_groschen to a non-zero value.
  - **Option 3:** Rewrite thanks to be a purely verbal expression of gratitude with no promised physical item.
- **[MAJOR] M04** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here's your ` — slate: 'a lump of ore with silver showing in it, the kind the men keep back for luck'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory!
  - *Current text:* "Nine baskets? Ralph's a blind fool! Lambert called twelve on Thursday, and that's what I'm owed. He just used it to rob a Czech! Here's your stone."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up greet_offer is empty, causing the NPC to stare silently before Henry initiates dialogue.
  - *Proposed Rewrite:* "Kurva, three baskets! I'll skin that German bastard!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the fallback generic opener instead of responding to the miner's obvious fury.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "Who are you going to skin?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (M03): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Henry's accept line is a generic 'I'll help you' instead of a contextual response.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I can go talk to the washer for you."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to William"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Ralph"]
    Target -- "persuade" --> TurnIn["Return to William"]
    Target -- "threaten" --> TurnIn["Return to William"]
    Target -- "pay" --> TurnIn["Return to William"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Hanging objective at the end (second offer/agreed loop with no supporting mechanics); missing physical reward. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Hanging objective at the end; missing physical reward. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Hanging objective at the end; missing physical reward. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **BROKEN** | Hanging objective at the end; missing physical reward. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Hanging objective at the end; missing physical reward. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Reward promised in text but missing mechanically. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Functions correctly as a refusal of involvement. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Functions correctly. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Functions correctly. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | William | `kkut_additive_man_120` | Kuttenberg | `(3069.8, 873.5, 61.9)` | `#player:SetWorldPos({x=3069.8, y=873.5, z=61.9})` |
| **target** | Ralph | `kgru_man_76` | Grunta | `(3029.8, 2270.6, 111.2)` | `#player:SetWorldPos({x=3029.8, y=2270.6, z=111.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **William:** *"Lambert shorted my tally! I swear by St. Barbara he counted my full haul on Thursday. Ralph at the Grunta stream heard it, but he's too scared to tell me. Get the truth from him, and I'll give you a proper luck-stone."*
3. **Pick Choice:** `"Why is this foreman so hard on you?"` → **Henry:** *"Why is this foreman so hard on you?"*
4. **William:** *"Lambert takes his grief out on us Czechs since his wife died. He docks our wages to save the masters a few groschen, the miserable bastard."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **William:** *"Good. Head down to the meadow in Grund, just past the smithy. He'll be standing in the freezing stream, the coward."*
7. **HUD Objective:** `Ask Ralph about the tally.`
8. **Journal Entry:** *"William believes Lambert docked his tally on purpose. I need to find Ralph down at the Grunta stream and ask him what he heard."*
9. **Pick Choice:** `"William sent me. He wants to know what you heard the foreman say about his tally."` → **Henry:** *"William sent me. He wants to know what you heard the foreman say about his tally."*
10. **Ralph:** *"Tell William I wash the mud off the rock. I only count the water, I don't count the stone, and I hear nothing."*
11. **Pick Choice:** `"If you don't speak, William will confront the foreman anyway, and your name will come up. Better to tell me now."` → **Henry:** *"If you don't speak, William will confront the foreman anyway, and your name will come up. Better to tell me now."*
12. **Ralph:** *"Christ, fine. William sent nine baskets of ore, but Lambert called twelve on Thursday. Come Saturday the foreman forgot his count and docked him anyway."*
13. **Journal Entry:** *"Ralph admitted the foreman acknowledged the full haul on Thursday and simply forgot by Saturday. I should let William know what I learned."*
14. **Opening Greeting (William):** *"Well? Have you managed to corner Ralph down by the stream and find out if that swine Lambert cheated me?"*
15. **Pick Choice:** `"Ralph says there were nine baskets of ore, but Lambert called twelve on Thursday and just forgot his count by Saturday."` → **Henry:** *"Ralph says there were nine baskets of ore, but Lambert called twelve on Thursday and just forgot his count by Saturday."*
16. **William:** *"Nine baskets? Ralph's a blind fool! Lambert called twelve on Thursday, and that's what I'm owed. He just used it to rob a Czech! Here's your stone."*
17. **William:** *"So he simply forgot my count! That stubborn bastard owes me my holiday coin. Go to the North houses and make Lambert pay my drink money. I can't strike a foreman without hanging, but you can make him cough it up."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **William:** *"Good. You'll find him up at the North houses. Just head south-west from here, a short walk past the smithy."*
20. **Journal Entry:** *"I brought William the truth about his tally and he gave me a piece of luck-stone, furious that the foreman had simply forgotten."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"William sent me. He wants to know what you heard…"` → `"If you don't speak, William will confront the fo…"` → `"Ralph says there were nine baskets of ore, but L…"` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why is this foreman so hard on you?"` → `"I'll help you."` → `"William sent me. He wants to know what you heard…"` → `"If you don't speak, William will confront the fo…"` → `"You can tell me what you heard, or I can beat it…"` → `"Ralph says there were nine baskets of ore, but L…"` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why is this foreman so hard on you?"` → `"I'll help you."` → `"William sent me. He wants to know what you heard…"` → `"You can tell me what you heard, or I can beat it…"` → `"Ralph says there were nine baskets of ore, but L…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why is this foreman so hard on you?"` → `"I'll help you."` → `"William sent me. He wants to know what you heard…"` → `"Maybe a few groschen from my purse would jog you…"` → `"Ralph says there were nine baskets of ore, but L…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why is this foreman so hard on you?"` → `"I'll help you."` → `"Ralph says Lambert told him to keep quiet and do…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why is this foreman so hard on you?"` → `"I'll help you."` → `"William sent me. He wants to know what you heard…"` → `"If you don't speak, William will confront the fo…"` → `"I talked to him, but I'm not getting involved in…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm sorry, but Ralph is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why is this foreman so hard on you?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest d2269763a8cc
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest d2269763a8cc --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest d2269763a8cc --all-paths
```

