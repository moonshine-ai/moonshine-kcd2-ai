# A Witness Before the Bailiff (`506fd2dfa88c`) — Score: **79.4 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *In the Stocks* (`the-bell-ringer-s-name`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `6` (`12/22` scripted sequences covered)
- **Follows**: `895f926a2b54` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** A masterfully written continuation of the 'In the Stocks' storyline with exceptional period voice, epistemic hygiene, and historical grounding extracted straight from 1379-82 Visitation records. The dialogue is tight and grounded. The only flaws are a minor mechanical mismatch where the journal misleads the player into waiting for dawn instead of reporting back to the priest immediately, and a few static bio inconsistencies for Father Adam (including a bizarre vanilla routine of milling grain at a grave robber's house) that require patching.

**Player Experience:** The player experiences a tense, grounded slice of parish noir. Henry must convince a terrified and wronged bell-ringer to testify against a corrupt, well-connected sacristan. The player feels the weight of Benesh's unjust punishment and Father Adam's guilt. The conversational flow is excellent, and the moral stakes are deeply felt, although players might be left standing at the church at dawn if they follow the journal literally instead of handing the quest in to the priest first.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **79.4** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | High logical consistency, but log_told implies the player's immediate objective is to wait until dawn to escort Benesh, when mechanically they must simply turn the quest in to Father Adam. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Flawless. Information flows perfectly across the predecessor quest and this one. Henry gracefully integrates prior knowledge to persuade Benesh without making blind leaps. |
| **Voice & Journal Fluency** | **5 / 5** | Top-tier KCD2 dialogue. Father Adam's guilt ('my word has been worth little...'), and Benesh's bitter reluctance ('I'll say it once... That's my price') are superbly written. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Highly authentic 1403 texture. Mentions groschen from the offertory, the stocks, church gates, and accurately positions the bailiff as the legal arbiter. |
| **Fun, Stakes & Agency** | **5 / 5** | Excellent tension and stakes. Benesh isn't just a quest marker; he is a terrified, alienated man demanding Henry's presence as a condition for his testimony. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *In the Stocks*) | **`SYMPATHETIC`** | Perfectly captures the essence of the historical bell-ringer from the Visitation records who was unjustly imprisoned while the corrupt sacristan thrived. It expands a simple retrieval into a tense, human build-up to a trial. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately reflects the Prague Archdeaconry Visitation 1379-82 records concerning the bell-ringer and sacristan Duchco. The dialogue effortlessly weaves in period legal constraints (a priest's word vs. a well-connected sacristan, the bailiff, the stocks). |

**Documented Scope / Pacing Adaptations:**
- Expanded from a single retrieval sketch into a four-part parish noir ('In the Stocks' -> 'Back on the Altar' -> 'A Witness Before the Bailiff' -> 'Under the Light of the Moon'), adding Elsbeth the gravedigger's housegirl, a gate-watch shift clue in Paul Schmidt's chest, Benesh's fear of retaliation, and a moonlight yard ambush with a spare-or-kill choice.
- Engine scope & world-limit design note (`Feasibility`): a `retrieve` of a chalice and pewter cross (existing classes) placed in the sacristan's inventory, where steal is the natural path and persuade / threaten the loud ones; the three endings are three completed logs and three reputation changes, one of them a faction one for the church. The stocks are spoken about. "Putting them back" is a hand-in to the priest, since nothing can be placed in the church itself.

**Primary Historical Sources & Citations** *(Live on `kcd2.moonshine.ai/quests/in-the-stocks.html`)*:
- **Visitation 1379–82 (#233)** (*Direct Bohemian Archival Record*, 1379 · Praha (ecclesia sancti Egidii)): Procopius Wasserman reports that after church ornaments were stolen, the bell-ringer was blamed and imprisoned, while the sacristan Duchco collected the bell-ringer's income for years without accounting for it.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 54 [Record #233]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=54) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/56.jpg)
  - *Primary Excerpt (trans.):* "Also he says, that jewels and very many certain ornaments, which he does not enumerate, were taken from the said church by theft, namely monstrances, corporals, chalices and others, for which the soul of the bell-ringer was blamed and he was imprisoned, for..."
- **Visitation 1379–82 (#346)** (*Direct Bohemian Archival Record*, 1380 · Praha (Ecclesia sancti Benedicti)): The parson Michael deposes that his predecessor, brother Nicolaus, alienated two amices from the church, one often pledged for 5 shock and one with pearls. Another deponent, Peregrinus, heard the same about one amice, and says Nicolaus also took or lost a monstrance.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 98 [Record #346]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=98) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/100.jpg)
  - *Primary Excerpt (trans.):* "there was an amice, which was often pledged for 5 shock, alienated from the church by his predecessor brother Nicolaus, now parson and commendator in German Brod, who also alienated another amice with pearls, as brother Lucas reported to him"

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
            <h3>Visitation 1379–82 (#233)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1379 · Praha (ecclesia sancti Egidii)</p>
          <p>Procopius Wasserman reports that after church ornaments were stolen, the bell-ringer was blamed and imprisoned, while the sacristan Duchco collected the bell-ringer&#x27;s income for years without accounting for it.</p>
          <blockquote class="source-quote">&ldquo;Also he says, that jewels and very many certain ornaments, which he does not enumerate, were taken from the said church by theft, namely monstrances, corporals, chalices and others, for which the soul of the bell-ringer was blamed and he was imprisoned, for which the lord Duch...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 54 [Record #233].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=54" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/56.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#346)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1380 · Praha (Ecclesia sancti Benedicti)</p>
          <p>The parson Michael deposes that his predecessor, brother Nicolaus, alienated two amices from the church, one often pledged for 5 shock and one with pearls. Another deponent, Peregrinus, heard the same about one amice, and says Nicolaus also took or lost a monstrance.</p>
          <blockquote class="source-quote">&ldquo;there was an amice, which was often pledged for 5 shock, alienated from the church by his predecessor brother Nicolaus, now parson and commendator in German Brod, who also alienated another amice with pearls, as brother Lucas reported to him&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 98 [Record #346].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=98" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/100.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Father Adam has several static bio fields (self_account, ungated knowledge, and opinions) that heavily praise Paul Schmidt, creating glaring contradictions after he discovers Paul is the thief. Additionally, his KCD2 physical body routine has him milling grain at a grave robber's house all day, which makes no sense for a parish priest.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Father Adam (`kkut_additive_man_135`) | priest | clergy (~433g): headwear: Cleric's hood | **`RECAST_NPC`** | Needs a recast due to a completely mismatched daily routine (milling grain at maliruvLek_vykradaciHrobuHome). Static bios praising Paul Schmidt also need updating. |
| **target** | Benesh (`kkut_additive_man_52`) | varlet *(routine: miner)* | labourer (~185g): headwear: Coif | **`PASS`** | Bio and routine (laborer/miner hauling stone in Kutna) perfectly match his tragic fall from respected church stonemason to day laborer. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] L01** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_told` ([P1.14]): The journal tells the player 'Tomorrow, once it's light, I'm to go with him', which strongly implies the current objective is to wait until dawn. However, mechanically, the quest requires the player to return to Father Adam immediately to report success.
  - *Proposed Rewrite:* "Benesh agreed to stand witness against Paul Schmidt before the bailiff, on condition that I walk there beside him. I should return to Father Adam and tell him the bell-ringer is willing."
- **[MAJOR] L02** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[giver:kkut_additive_man_135]` (npc_cast): Father Adam is the parish priest who supposedly paces by his house behind the church. However, his daily routine is milling@maliruvLek_vykradaciHrobuHome, meaning he spends 12 hours a day grinding grain at a grave robber's house. This severely breaks immersion.
  - *Recast / Bio Action:* "Recast Father Adam to a priest soul with a daily routine that stays at the Kuttenberg church or presbytery, rather than milling grain at a grave robber's house for 12 hours a day."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_135].self_account` (self_account): Father Adam's self account statically says 'I rely heavily on my sacristan, Paul, to keep the church orderly.' Since self_account is spoken even after the quest, he will continue to praise Paul after learning he is a thief.
  - *Proposed Bio Update:* "I'm the parish priest here, though I confess it is a heavy burden. I took up the flock last year after old Father Bartel passed away. The townsfolk are unruly, and with the war, everyone is fearful. I'm a scholar by nature, not a manager of men, so keeping the church orderly is a constant struggle. God provides, of course, but the ledgers are a constant worry."
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_135:the_parish].text` (npc_knowledge): The ungated 'the_parish' topic has Father Adam saying 'I rely on Paul Schmidt to keep the day-to-day work going.' He will continue saying this even after discovering Paul stole the chalice.
  - *Proposed Bio Update:* "I have been the parish priest since old Bartel died last year. It's a heavy burden, mostly because the townsfolk are unruly and the war makes everyone fearful. Running the church day-to-day is a constant struggle for me."
- **[MINOR] L05** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.thanks` ([P1.17]): Father Adam says 'Paul Schmidt will answer for it before the week is out', which contradicts his earlier instruction to meet 'at first light, here at the church'. This makes the hand-in feel slightly disjointed from the setup.
  - *Proposed Rewrite:* "He will? God be praised, and God forgive me for what I did to him. Here, the coin I promised. Rest tonight, and meet us here at first light. Paul Schmidt will answer for it tomorrow."
- **[MINOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_additive_man_135->kkut_additive_man_52].text` (npc_opinion): Father Adam statically calls Benesh a 'wayward hired hand' and says he had to ban him. Since this opinion is ungated, it fails to reflect his deep remorse after learning Benesh is innocent. It should be rephrased to work in both states.
  - *Proposed Bio Update:* "Benesh used to ring our bells, but I banned him from the grounds after the Easter theft. It is a heavy thing to judge a man, and I pray God guides me to the truth of it."
- **[MINOR] L07** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_additive_man_135->Paul Schmidt].text` (npc_opinion): Father Adam statically calls Paul the 'backbone of this parish'. It should be made neutral so it doesn't contradict his discovery of Paul's theft.
  - *Proposed Bio Update:* "Paul has kept the keys for eleven years. He is a capable sacristan, but I confess I don't always know what goes on in his mind."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Father Adam"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Benesh"]
    Target -- "persuade" --> TurnIn["Return to Father Adam"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Journal update promises an escort at dawn but the mechanics require immediate hand-in. Otherwise flawless. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Smoothly handles the skipped exposition; Henry uses Benesh's own dialogue and the prior quest's context to bridge the gap. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Adam sending to the bailiff 'tonight' beautifully sets up the catastrophic fallout of Henry's lie. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Correctly executes the 'walk away without taking credit' KCD2 archetype. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Dry and succinct. 'God has judged us both, and Paul walks free' is wonderfully in tone. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard, clean abandonment flow. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Adam | `kkut_additive_man_135` | Kuttenberg | `(3099.7, 962.5, 63.4)` | `#player:SetWorldPos({x=3099.7, y=962.5, z=63.4})` |
| **target** | Benesh | `kkut_additive_man_52` | Kuttenberg | `(3049.0, 698.0, 0.0)` | `#player:SetWorldPos({x=3049.0, y=698.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Father Adam):** *"A cup in a chest is one man's word against another's, and mine has been worth little in this town since Easter. The bailiff will not take a priest's say-so against his own sacristan."*
2. **Pick Choice:** `"What's wrong with your word?"` → **Henry:** *"What's wrong with your word?"*
3. **Father Adam:** *"The bailiff won't take a priest's word alone against his sacristan, and Benesh won't come for my asking. Persuade him to stand with us at first light, and you'll have thirty groschen from the offertory."*
4. **Pick Choice:** `"Why won't the bailiff take your word?"` → **Henry:** *"Why won't the bailiff take your word?"*
5. **Father Adam:** *"Because Paul Schmidt is sacristan and drinks with half the watch, and because I am the priest who put the wrong man in the stocks. My word is worth less in this town than it was at Easter. Benesh saw where the cup came from; the bailiff will hear him."*
6. **Pick Choice:** `"All right. I'll go to Benesh and bring him round, if he can be brought."` → **Henry:** *"All right. I'll go to Benesh and bring him round, if he can be brought."*
7. **Father Adam:** *"Thank you. He'll not want to hear my name, so say it gently. First light, here at the church, the three of us."*
8. **HUD Objective:** `Persuade Benesh to stand witness against Paul Schmidt.`
9. **Journal Entry:** *"Father Adam wants me to bring Benesh before the bailiff tomorrow at first light. The priest's word against his sacristan isn't enough, but the bailiff will listen to the man who stood in the stocks."*
10. **Pick Choice:** `"Father Adam wants you to stand before the bailiff and say where the cup was found."` → **Henry:** *"Father Adam wants you to stand before the bailiff and say where the cup was found."*
11. **Benesh:** *"Does he. He wanted me in the stocks last Easter and got that too. Paul Schmidt swore he'd see me hang, and he drinks with the watch. I'm not standing up in front of anybody."*
12. **Pick Choice:** `"Paul's threats are all he has left. The priest knows the truth now, and the bailiff will too, once you say it. Stand up once and you'll never have to look at the stocks again."` → **Henry:** *"Paul's threats are all he has left. The priest knows the truth now, and the bailiff will too, once you say it. Stand up once and you'll never have to look at the stocks again."*
13. **Benesh:** *"... One time. I'll say it once, before the bailiff, with the priest on one side of me and you on the other. You. Not just him. That's my price, and then I want my bells back."*
14. **Journal Entry:** *"Benesh agreed to stand witness against Paul Schmidt before the bailiff, on condition that I walk there beside him. Tomorrow, once it's light, I'm to go with him and Father Adam from the church."*
15. **Opening Greeting (Father Adam):** *"Have you spoken to Benesh? Will he stand before the bailiff?"*
16. **Pick Choice:** `"It's done."` → **Henry:** *"It's done."*
17. **Father Adam:** *"He will? God be praised, and God forgive me for what I did to him. Here, the coin I promised, and my blessing with it. Paul Schmidt will answer for it before the week is out."*
18. **Journal Entry:** *"Benesh agreed to stand witness, and I told Father Adam so. The priest will have his bells rung by an honest man again, and Paul Schmidt will answer before the bailiff."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"What's wrong with your word?"` → `"All right. I'll go to Benesh and bring him round…"` → `"Father Adam wants you to stand before the bailif…"` → `"Paul's threats are all he has left. The priest k…"` → `"It's done."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"What's wrong with your word?"` → `"Why won't the bailiff take your word?"` → `"All right. I'll go to Benesh and bring him round…"` → `"He'll do it."`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"What's wrong with your word?"` → `"Why won't the bailiff take your word?"` → `"All right. I'll go to Benesh and bring him round…"` → `"Father Adam wants you to stand before the bailif…"` → `"Paul's threats are all he has left. The priest k…"` → `"I spoke to him. What he decides is his business,…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"What's wrong with your word?"` → `"All right. I'll go to Benesh and bring him round…"` → `"Benesh is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"What's wrong with your word?"` → `"Why won't the bailiff take your word?"` → `"All right. I'll go to Benesh and bring him round…"` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 506fd2dfa88c
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 506fd2dfa88c --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 506fd2dfa88c --all-paths
```

