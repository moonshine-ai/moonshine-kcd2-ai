# The Tally Slate (`d2269763a8cc`) — Score: **82.2 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Tally Slate* (`the-ore-tally`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `9` (`15/26` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The Tally Slate is a deeply grounded, well-written slice of 1403 Kuttenberg life that accurately channels the documented historical friction between Czech hewers and German foremen. The quest cleverly subverts expectations at hand-in: when Henry delivers the messy truth that only 9 baskets were ore, William completely ignores that detail in favor of feeling vindicated by the Thursday count, setting up a seamless hand-off to a chained follow-up quest. The dialogue shines with KCD2's signature wry tone and period flavor. However, the quest requires a recast for the giver (whose daily schedule currently involves drinking all day instead of mining), a fix for an ungated bio spoiler, and a correction to a copy-pasted direction in the chained quest.

**Player Experience:** Players will enjoy untangling a messy, low-stakes workplace dispute where neither side is entirely right. The multiple approaches to unlocking the washer's silence (threats, coin, or persuasion) offer good agency. The hand-in interaction—where the giver selectively hears only the part of the truth that justifies his outrage—feels incredibly human and provides a highly satisfying narrative bridge to the next quest in the chain.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **82.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Plot causality and economic stakes are excellent, but the chained follow-up quest contains a clear copy-paste error where William gives the exact same geographical directions for the North houses as he did for Grund. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Quest logic and canonical paths are perfectly clean, but Ralph's freeform knowledge leaks the twist prematurely to any player who asks about William before accepting the quest. |
| **Voice & Journal Fluency** | **5 / 5** | Outstanding KCD2 voice capture. William's quick-tempered Czech pride, swearing by St. Barbara, and Ralph's timid deflection ('I only count the water') feel incredibly authentic. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Hits all the right notes for a small-stakes domestic quest: believable mundane truth, groschen, St. Barbara, local geography, and a strong execution of the sequential chain structure. |
| **Fun, Stakes & Agency** | **5 / 5** | William's stubborn, selective hearing at the hand-in—using Ralph's muddled truth as proof he was robbed because it validates his prejudice—is a brilliant, highly engaging character moment. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *The Tally Slate*) | **`SYMPATHETIC`** | Perfectly adapts the washer's branch of the generated story. Breaking the foreman confrontation into a sequential chained follow-up is an excellent, sympathetic design choice that respects the engine's nested-quest limitations while preserving the core dispute. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Excellently integrates Wenceslaus IV-era mining lore, including the Feast of St. Barbara drink money customs, tally slate systems, and the documented social divisions between common Czech labor and German management. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

William's assigned KCD2 body and routines severely contradict his role as a hardworking hewer, and Ralph possesses an ungated knowledge topic that spoils the quest's core secret before it begins.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | William (`kkut_additive_man_120`) | miner | labourer (~107g): clothes: Miner's tunic; headwear: Wanderer's hat | **`RECAST_NPC`** | William's current body (kkut_additive_man_120) runs drinking and cooking routines from 08:30 to 20:00, contradicting his bio and dialogue claiming he spends 10 hours a day down in the deep shafts. He must be recast to an actual miner. |
| **target** | Ralph (`kgru_man_76`) | miner | labourer (~116g): clothes: Short tunic; headwear: Miner's hood | **`UPDATE_BIO`** | Ralph's ungated freeform knowledge topic about William explicitly mentions 'the truth about Thursday's count', spoiling the quest twist. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] B01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_120].card` (Bio: William): William (`giver`, `kkut_additive_man_120`) has non-soft `npc_person.issues` (`card leaves Ralph to its second half (soft (soft; mended by quest_audit); mended by quest_audit) (soft; mended by quest_audit)`), causing `PersonaDb::written_is_sound` in `moonshine_app` to withhold their freeform persona `card` at runtime. — Pre-detected issue B01: William's persona card is malformed and withheld by the engine. It needs a rewrite to properly front-load his trouble.
  - *Current:* "You speak very quickly, the words rushing out of you, and you spit often. You swear by St. Barbara when making a point and strike your fist into your open palm. You are furious that Lambert shorted your tally by three baskets, and you want someone to get the truth out of Ralph the washer to prove it. You will gladly pay to see Lambert given a beating."
  - *Proposed Bio Update:* "You are furious that Lambert the foreman shorted your ore tally by three baskets. You desperately want someone to get the truth out of Ralph the washer down at the Grunta stream to prove you were cheated. You speak very quickly, spit often, and swear by St. Barbara when making a point, striking your fist into your palm."
- **[MAJOR] L01** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[giver:kkut_additive_man_120]` (Bio: William): William's daily schedule consists of drinking and cooking all day (08:30-20:00), which directly contradicts his role as a hewer who works 10 hours a day in the deep shafts.
  - *Recast / Bio Action:* "havirskyTurnaj_animchar_22"
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kgru_man_76:hewer_william].text` (Bio: Ralph): Ralph's ungated freeform knowledge topic about William explicitly mentions 'the truth about Thursday's count', spoiling the quest's core twist before the player even accepts the errand.
  - *Proposed Bio Update:* "I think William is too angry for his own good. I'm afraid he'll start a brawl at the tavern if he keeps harping on about his tally. He just needs to let it go."
- **[MINOR] L03** (narrative_sense) `[fix:QUEST_TEXT]` at `f880a070a7cb:npc_quest_lines.agreed` (P1.20): William gives the exact same 'south-west past the smithy' landmark directions for finding Lambert at the North houses as he did for finding Ralph in Grund. This is geographically nonsensical and a copy-paste error from the main quest.
  - *Proposed Rewrite:* "Good. You'll find him up at the North houses. Just head up the hill past the upper market, you can't miss him."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Excellent flow and organic characterization. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Epistemically sound; Henry still knows enough to question Ralph effectively. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Standard Skald loop repetition of Henry's open and Ralph's refuse lines, but perfectly playable. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Intimidation appropriately breaks Ralph's timid facade. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Financial incentive realistically overcomes Ralph's fear of the foreman. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Henry's lie perfectly feeds into William's existing bias. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Natural consequences for withholding the truth. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Good gallows humor in the journal and a believable failure state. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | William | `kkut_additive_man_120` | Kuttenberg | `(3098.0, 865.0, 0.0)` | `#player:SetWorldPos({x=3098.0, y=865.0, z=0.0})` |
| **target** | Ralph | `kgru_man_76` | Grunta | `(3029.8, 2270.6, 111.2)` | `#player:SetWorldPos({x=3029.8, y=2270.6, z=111.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (William):** *"Sakra, where is that coward Ralph? If he doesn't speak up, I'll wring his neck."*
2. **Pick Choice:** `"You look like you're ready to hit someone. What's wrong?"` → **Henry:** *"You look like you're ready to hit someone. What's wrong?"*
3. **William:** *"Lambert shorted my tally! I swear by St. Barbara he counted my full haul on Thursday. Ralph at the Grunta stream heard it, but he's too scared to tell me. Get the truth from him, and I'll give you a proper luck-stone."*
4. **Pick Choice:** `"Why is this foreman so hard on you?"` → **Henry:** *"Why is this foreman so hard on you?"*
5. **William:** *"Lambert takes his grief out on us Czechs since his wife died. He docks our wages to save the masters a few groschen, the miserable bastard."*
6. **Pick Choice:** `"I'll find this Ralph and see what he has to say."` → **Henry:** *"I'll find this Ralph and see what he has to say."*
7. **William:** *"Good. Head down to the meadow in Grund, just past the smithy. He'll be standing in the freezing stream, the coward."*
8. **HUD Objective:** `Ask Ralph about the tally.`
9. **Journal Entry:** *"William believes Lambert docked his tally on purpose. I need to find Ralph down at the Grunta stream and ask him what he heard."*
10. **Pick Choice:** `"William sent me. He wants to know what you heard the foreman say about his tally."` → **Henry:** *"William sent me. He wants to know what you heard the foreman say about his tally."*
11. **Ralph:** *"Tell William I wash the mud off the rock. I only count the water, I don't count the stone, and I hear nothing."*
12. **Pick Choice:** `"If you don't speak, William will confront the foreman anyway, and your name will come up. Better to tell me now."` → **Henry:** *"If you don't speak, William will confront the foreman anyway, and your name will come up. Better to tell me now."*
13. **Ralph:** *"Christ, fine. William sent nine baskets of ore, but Lambert called twelve on Thursday. Come Saturday the foreman forgot his count and docked him anyway."*
14. **Journal Entry:** *"Ralph admitted the foreman acknowledged the full haul on Thursday and simply forgot by Saturday. I should let William know what I learned."*
15. **Opening Greeting (William):** *"Well? Have you managed to corner Ralph down by the stream and find out if that swine Lambert cheated me?"*
16. **Pick Choice:** `"Ralph says there were nine baskets of ore, but Lambert called twelve on Thursday and just forgot his count by Saturday."` → **Henry:** *"Ralph says there were nine baskets of ore, but Lambert called twelve on Thursday and just forgot his count by Saturday."*
17. **William:** *"Nine baskets? Ralph's a blind fool! Lambert called twelve on Thursday, and that's what I'm owed. He just used it to rob a Czech! Here's your stone."*
18. **William:** *"Even if his memory failed him, that stubborn bastard still owes me my holiday coin! Go to the North houses and make Lambert pay my drink money. I can't strike a foreman without hanging, but you can make him cough it up."*
19. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
20. **William:** *"Good. You'll find him up at the North houses. Just head south-west from here, a short walk past the smithy."*
21. **Journal Entry:** *"I brought William the truth about his tally and he gave me a piece of luck-stone, furious that the foreman had simply forgotten."*
22. **HUD Objective:** `[Chained Follow-Up Quest `f880a070a7cb` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're ready to hit someone. What'…"` → `"I'll find this Ralph and see what he has to say."` → `"William sent me. He wants to know what you heard…"` → `"If you don't speak, William will confront the fo…"` → `"Ralph says there were nine baskets of ore, but L…"` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're ready to hit someone. What'…"` → `"Why is this foreman so hard on you?"` → `"I'll find this Ralph and see what he has to say."` → `"William sent me. He wants to know what you heard…"` → `"If you don't speak, William will confront the fo…"` → `"William sent me. He wants to know what you heard…"` → `"You can tell me what you heard, or I can beat it…"` → `"Ralph says there were nine baskets of ore, but L…"` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're ready to hit someone. What'…"` → `"Why is this foreman so hard on you?"` → `"I'll find this Ralph and see what he has to say."` → `"William sent me. He wants to know what you heard…"` → `"You can tell me what you heard, or I can beat it…"` → `"Ralph says there were nine baskets of ore, but L…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look like you're ready to hit someone. What'…"` → `"Why is this foreman so hard on you?"` → `"I'll find this Ralph and see what he has to say."` → `"William sent me. He wants to know what you heard…"` → `"Maybe a few groschen from my purse would jog you…"` → `"Ralph says there were nine baskets of ore, but L…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like you're ready to hit someone. What'…"` → `"Why is this foreman so hard on you?"` → `"I'll find this Ralph and see what he has to say."` → `"Ralph says Lambert told him to keep quiet and do…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like you're ready to hit someone. What'…"` → `"Why is this foreman so hard on you?"` → `"I'll find this Ralph and see what he has to say."` → `"William sent me. He wants to know what you heard…"` → `"If you don't speak, William will confront the fo…"` → `"I talked to him, but I'm not getting involved in…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're ready to hit someone. What'…"` → `"I'll find this Ralph and see what he has to say."` → `"I'm sorry, but Ralph is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're ready to hit someone. What'…"` → `"Why is this foreman so hard on you?"` → `"I'll find this Ralph and see what he has to say."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest d2269763a8cc
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest d2269763a8cc --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest d2269763a8cc --all-paths
```

