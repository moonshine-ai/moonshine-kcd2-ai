# Dead Stone (`f880a070a7cb`) — Score: **53.8 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Tally Slate* (`the-ore-tally`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `8` (`13/21` scripted sequences covered)
- **Follows**: `d2269763a8cc` (on `truth|lied`)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully continues the 'Tally Slate' storyline, splitting the source material into a logical chain where Henry now confronts the foreman to collect the owed drink money. The dialogue voices are strong and period-appropriate. However, the scene suffers from a blocker-level mechanical absurdity in the 'pay' branch (where Henry pays silver just to be handed back the exact same silver), a narrative disconnect in the 'fought' branch dialogue (which forgets to have Henry actually take the coin), and several significant NPC bio/routine inconsistencies, including the giver lacking a mining routine and both characters' freeform cards containing outdated or cross-quest leakage.

**Player Experience:** Players will enjoy the grounded, street-level labor dispute and the continuation of William's grievance. Persuading or threatening Lambert feels natural and satisfying. However, players who choose to pay Lambert out of pocket will be baffled by the exact 1-to-1 silver exchange, and players who brawl with him will notice that Henry never actually retrieves the coin in the dialogue despite the journal claiming he did. Chatting with William or Lambert outside the strict quest nodes may also result in confusing, outdated remarks about the tally or unrelated stolen hammers.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **21.7** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **53.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The core plot flows well, but the 'pay' branch is economically absurd, and the 'fought' branch dialogue forgets to actually resolve the retrieval of the coin, contradicting the journal. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Quest gating and dialogue limits are well observed, though William's freeform bio knowledge leaks his pre-quest ignorance into the present timeline. |
| **Voice & Journal Fluency** | **4 / 5** | Strong, grounded voices for both the hot-headed Czech hewer and the strict German foreman. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Perfectly captures the mundane, street-level labor disputes encouraged by the bible, strictly adhering to the 1403 Kuttenberg mining context. |
| **Fun, Stakes & Agency** | **4 / 5** | A highly relatable, grounded stake (holiday drink money lost to a bureaucratic mistake) with satisfying, multi-path resolutions. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *The Tally Slate*) | **`SYMPATHETIC`** | Splitting the original multi-stage investigation from the source story into two sequential quests (discovering the truth from the washer, then confronting the foreman) is a smart, sympathetic engine adaptation that prevents quest fatigue and keeps stakes clear. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Excellent use of period mining mechanics (tally slates, deads/useless rock vs. silver ore), feast day wage customs (St. Barbara's holiday coin), and authentic ethnic labor friction (Czech hewers vs. German foremen). |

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

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

William's routine completely lacks the 10-hour mining shifts his bio describes, replacing them with all-day drinking. Furthermore, William's runtime card is withheld due to a syntax error, and his ungated knowledge nodes are stuck in the prequel quest's state. Lambert's card front-loads an entirely different quest about a stolen hammer.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | William (`kkut_additive_man_120`) | miner | labourer (~107g): clothes: Miner's tunic; headwear: Wanderer's hat | **`RECAST_NPC`** | Routine consists of drinking and cooking all day with no mining behavior. Bio card is broken, and freeform knowledge about Ralph and the tally contradicts his current quest state. |
| **target** | Lambert (`kkut_additive_man_314`) | miner | labourer (~107g): clothes: Miner's tunic; headwear: Wanderer's hat | **`UPDATE_BIO`** | His 2nd-person card front-loads complaints about a stolen hammer from a different quest, breaking his persona hook for this scene. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (reward_world) at `npc_quest_lines.pay` (npc_quest_lines.pay): The `pay` branch requires Henry to pay Lambert 10 groschen out of his own pocket, just so Lambert hands back 10 groschen for Henry to deliver to William. This is economically absurd and violates the rule against paying silver just to collect silver.
  - **Option 1:** Change the `pay` branch so Henry pays Lambert a smaller bribe (e.g., 5 groschen) to amend the ledger, and Lambert gives Henry the 10 groschen backpay.
  - **Option 2:** Change the `pay` branch so Henry simply gives his own 10 groschen directly to William, lying that he got it from Lambert.
  - **Option 3:** Remove the `pay` branch entirely, as bribing a foreman to pay a debt doesn't make sense.

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] B01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_120].card` (npc_person[kkut_additive_man_120].card): William (`giver`, `kkut_additive_man_120`) has non-soft `npc_person.issues` (`card leaves Ralph to its second half (soft (soft; mended by quest_audit); mended by quest_audit) (soft; mended by quest_audit)`), causing `PersonaDb::written_is_sound` in `moonshine_app` to withhold their freeform persona `card` at runtime. — William's card has a syntax error and is withheld at runtime. It also needs to reflect the current quest state where he knows Lambert forgot the tally.
  - *Current:* "You speak very quickly, the words rushing out of you, and you spit often. You swear by St. Barbara when making a point and strike your fist into your open palm. You are furious that Lambert shorted your tally by three baskets, and you want someone to get the truth out of Ralph the washer to prove it. You will gladly pay to see Lambert given a beating."
  - *Proposed Bio Update:* "You speak very quickly, the words rushing out of you, and you spit often. You swear by St. Barbara when making a point and strike your fist into your open palm. You are furious that Lambert forgot your tally and docked you three baskets, and you want someone to make him pay your holiday drink money."
- **[MAJOR] L02** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[giver:kkut_additive_man_120]` (npc_cast[giver:kkut_additive_man_120]): William is a hewer who works 10 hours a day in the deep shafts, but his KCD2 body (`kkut_additive_man_120`) has a daily routine of drinking and cooking all day with no mining routine.
  - *Recast / Bio Action:* "Recast to `havirskyTurnaj_animchar_22` (Johannes the Bull) or another available miner candidate with a valid `mining` routine."
- **[MAJOR] L03** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.fought` (npc_quest_lines.fought): In the `fought` branch, the journal states Henry brawled with Lambert until he yielded the coin, but the dialogue only has Henry say 'I laid him out flat' and William says 'I just wanted my coin, but I suppose...'. Henry never actually hands over the coin in the dialogue.
  - *Proposed Rewrite:* "I beat the holiday coin out of him. He'll think twice before docking you again."
- **[MAJOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.fought_reply` (npc_quest_lines.fought_reply): Following the `fought` branch fix, William's reply needs to acknowledge receiving the coin rather than implying he didn't get it.
  - *Proposed Rewrite:* "You flattened a foreman? Christ almighty! I only asked you to make him pay, but I suppose that arrogant bastard deserved a bruised jaw. Here, take your share."
- **[MAJOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_314].card` (npc_person[kkut_additive_man_314].card): Lambert's card front-loads a completely different quest (Tobias stealing his hammer) and instructs him to complain about Tobias when asked what is wrong, which will break his freeform persona during this quest.
  - *Proposed Bio Update:* "You speak slowly and deliberately, and you often fold your arms across your chest. You are dealing with a hot-headed Czech named William, who is whining that you docked his ore tally by three baskets before the feast. You insist you tallied the slate correctly and refuse to pay for dead stone."
- **[MINOR] L07** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_120:washer_ralph].text` (npc_knowledge[kkut_additive_man_120:washer_ralph].text): William's knowledge about Ralph is stuck in the pre-quest state, claiming Ralph is too much of a coward to speak up, even though Henry already told him Ralph's testimony in the previous quest.
  - *Proposed Bio Update:* "Ralph finally admitted that Lambert called twelve baskets on Thursday. The coward should have spoken up sooner, but at least I know the truth now."
- **[MINOR] L08** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_120:st_barbaras_tally].text` (npc_knowledge[kkut_additive_man_120:st_barbaras_tally].text): William's knowledge about the tally claims Lambert docked him maliciously ('the bastard knows it'), contradicting his quest offer where he acknowledges Lambert's memory failed him.
  - *Proposed Bio Update:* "I sent twelve full baskets up that rope before the feast day. Lambert forgot the count and only wrote down nine on the slate. Even if it was his memory and not his malice, he still owes me my holiday drink money!"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows logically; persuasion makes good use of the knowledge gained in the predecessor quest. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Clean skip of the optional exposition. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Standard engine looping causes Henry and Lambert to awkwardly repeat their opening lines back-to-back after the persuasion failure. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Effective and in-character. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Henry pays 10 groschen to Lambert, only for Lambert to instantly hand 10 groschen back to Henry to give to William. Economically absurd. |
| `beat_fought` | Beat Target in Fistfight (`fought`) | `fought` | — | **MINOR_ISSUES** | Dialogue has Henry say 'I laid him out flat' without mentioning taking the coin, making William's reply and the journal narrative disconnected. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Appropriately unsentimental reaction to death. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | William | `kkut_additive_man_120` | Kuttenberg | `(3098.0, 865.0, 0.0)` | `#player:SetWorldPos({x=3098.0, y=865.0, z=0.0})` |
| **target** | Lambert | `kkut_additive_man_314` | Kuttenberg | `(2745.2, 793.3, 77.8)` | `#player:SetWorldPos({x=2745.2, y=793.3, z=77.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (William):** *"Ay, lad! Don't run off, we aren't finished yet."*
2. **Pick Choice:** `"What do you want to do about Lambert?"` → **Henry:** *"What do you want to do about Lambert?"*
3. **William:** *"Even if his memory failed him, that stubborn bastard still owes me my holiday coin! Go to the North houses and make Lambert pay my drink money. I can't strike a foreman without hanging, but you can make him cough it up."*
4. **Pick Choice:** `"Why won't you just talk to him yourself?"` → **Henry:** *"Why won't you just talk to him yourself?"*
5. **William:** *"If I speak to him, I'll end up braining him with a pickaxe. The man crossed out a week's bread just because his memory failed him."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **William:** *"Good. You'll find him up at the North houses. Just head south-west from here, a short walk past the smithy."*
8. **HUD Objective:** `Make Lambert pay William's drink money.`
9. **Journal Entry:** *"William the hewer asked me to find Lambert the foreman up at the North houses. I need to make the German pay the holiday drink money he owes William for the docked ore."*
10. **Pick Choice:** `"William sent me about his St. Barbara's tally. He wants the drink money for the ore you docked."` → **Henry:** *"William sent me about his St. Barbara's tally. He wants the drink money for the ore you docked."*
11. **Lambert:** *"That hot-headed fool sent you? He only sent up nine baskets of ore. I tallied the slate on Saturday myself."*
12. **Pick Choice:** `"Ralph heard you acknowledge all twelve baskets on Thursday. You just forgot the count by Saturday."` → **Henry:** *"Ralph heard you acknowledge all twelve baskets on Thursday. You just forgot the count by Saturday."*
13. **Lambert:** *"Mein Gott, Thursday... perhaps I did. Fine, take his holiday coin to him and tell him we're finished."*
14. **Opening Greeting (William):** *"Ay, lad, don't tell me you haven't rattled Lambert yet? I want my drink money out of him!"*
15. **Pick Choice:** `"Here is the holiday coin he owed you."` → **Henry:** *"Here is the holiday coin he owed you."*
16. **William:** *"Ay, let me see! By St. Barbara, you actually got it! Here's a few groschen for your trouble."*
17. **Journal Entry:** *"I argued with Lambert until he handed over the holiday coin for the missing haul. I brought the money back to William and was rewarded."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"What do you want to do about Lambert?"` → `"I'll help you."` → `"William sent me about his St. Barbara's tally. H…"` → `"Ralph heard you acknowledge all twelve baskets o…"` → `"Here is the holiday coin he owed you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"What do you want to do about Lambert?"` → `"Why won't you just talk to him yourself?"` → `"I'll help you."` → `"William sent me about his St. Barbara's tally. H…"` → `"Ralph heard you acknowledge all twelve baskets o…"` → `"William sent me about his St. Barbara's tally. H…"` → `"You're going to pay him right now, or I'll break…"` → `"Here is the holiday coin he owed you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"What do you want to do about Lambert?"` → `"Why won't you just talk to him yourself?"` → `"I'll help you."` → `"William sent me about his St. Barbara's tally. H…"` → `"You're going to pay him right now, or I'll break…"` → `"Here is the holiday coin he owed you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"What do you want to do about Lambert?"` → `"Why won't you just talk to him yourself?"` → `"I'll help you."` → `"William sent me about his St. Barbara's tally. H…"` → `"Here's the silver for the missing three baskets.…"` → `"Here is the holiday coin he owed you."`
- **`beat_fought`** (Beat Target in Fistfight (`fought`)): `"What do you want to do about Lambert?"` → `"Why won't you just talk to him yourself?"` → `"I'll help you."` → `"I laid him out flat in the dirt. He'll think twi…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"What do you want to do about Lambert?"` → `"I'll help you."` → `"Lambert is dead. There won't be any drink money."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"What do you want to do about Lambert?"` → `"Why won't you just talk to him yourself?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest f880a070a7cb
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest f880a070a7cb --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest f880a070a7cb --all-paths
```

