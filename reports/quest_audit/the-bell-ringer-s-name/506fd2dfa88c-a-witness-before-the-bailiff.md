# A Witness Before the Bailiff (`506fd2dfa88c`) — Score: **90.0 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *In the Stocks* (`the-bell-ringer-s-name`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `6` (`12/21` scripted sequences covered)
- **Follows**: `895f926a2b54` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** A superb, highly authentic continuation of the 'In the Stocks' chain. The dialogue is tense, grounded, and flawlessly captures the paranoia of a wrongly convicted man and the shame of a priest who made an unjust accusation. The scene perfectly sets up the climax of the chain. Minor polish is needed for journal lengths and a generic opener, plus a missing `pay` branch.

**Player Experience:** The player feels the weight of the parish politics and Benesh's genuine fear of retaliation. The option to lie and pocket the coin, or stay out of it entirely, gives great moral latitude. The promise of a morning rendezvous at the church builds excellent anticipation for the next part of the chain.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **90.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Causality from the predecessor quest is flawless. Benesh's demand for Henry to stand as his bodyguard makes perfect sense given his fear of the watch. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Zero epistemic leaks. Henry correctly carries over knowledge of Paul's drinking with the watch from the predecessor scene. |
| **Voice & Journal Fluency** | **5 / 5** | Stellar dialogue all around. Benesh's grudging 'One time. I'll say it once...' and Father Adam's guilt are perfectly voiced. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Deeply embedded in the period reality of parish life, offertory coins, and the real social power of a sacristan versus a stonemason. |
| **Fun, Stakes & Agency** | **5 / 5** | High emotional stakes, multiple satisfying failure/rogue states (like lying to the priest), and an intense setup for the chain's finale. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *In the Stocks*) | **`SYMPATHETIC`** | Brilliantly adapts the 1379 Visitation record into a living parish drama, expanding the bare fact of the bell-ringer's imprisonment into a tense standoff involving the bailiff and the watch. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Perfectly accurate to the civic and ecclesiastical justice system of 1403, where a sacristan's social standing with the watch outweighs a disgraced bell-ringer without the priest's backing. |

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

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L04** (narrative_sense) at `npc_quest_lines.pay` (mechanics vs dialogue): Mechanics define `pay_groschen=10`, and Benesh's metadata notes he is in deep debt from pawning his friend's gear, but no `pay` dialogue branch is available for Henry to bribe him to testify.
  - **Option 1:** Add a `pay` branch where Henry offers 10 groschen to help with Benesh's debts in exchange for his testimony.
  - **Option 2:** Remove `pay_groschen=10` from the quest mechanics if persuasion is intended to be the only path.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MINOR] L03** (narrative_sense) at `npc_quest_text.log_completed` (npc_quest_text.log_completed): The completed log implies Henry's involvement is entirely over, which contradicts both Benesh's explicit demand ('with the priest on one side of me and you on the other') and Father Adam's instruction ('First light... the three of us'). The journal needs to reflect the planned rendezvous.
  - *Proposed Rewrite:* "Benesh agreed to stand witness, as long as I stand with him. I told Father Adam and got my coin. Now I just need to meet them at first light."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Generic fallback opener ('Is there anything I can help you with?') ignores the specific hook about the bailiff and the chest.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You need a witness?"
- **[POLISH] M02** (voice_fluency) at `npc_quest_text.log_started` (npc_quest_text.log_started): Journal entry is long (64 words; `bible.md` §3.2 micro-quest target is 13–33 words). — Journal entry is 64 words, well over the 13-33 word micro-quest target, and contains slightly redundant phrasing.
  - *Current:* "Father Adam asked me to come with him to the bailiff at first light tomorrow and to bring Benesh: a priest's word against his own sacristan is one man's grudge, but the bailiff will listen to the man Paul had put in the stocks for it. Benesh is afraid of Paul and his friends, and he has no reason to love the priest either."
  - *Proposed Rewrite:* "Father Adam wants me to bring Benesh to the bailiff tomorrow to testify against Paul Schmidt. Benesh is terrified of Paul's friends, and has no reason to love the priest either."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Excellent flow and characterization. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Works perfectly; relies on knowledge validly gained in the previous quest. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | A perfectly wry and plausible rogue resolution. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | A great 'not my problem' exit. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Father Adam's response to Benesh's death is brilliant. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Functionally sound. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Adam | `kkut_additive_man_135` | Kuttenberg | `(3099.7, 962.5, 63.4)` | `#player:SetWorldPos({x=3099.7, y=962.5, z=63.4})` |
| **target** | Benesh | `kkut_additive_man_52` | Kuttenberg | `(3062.0, 698.6, 52.6)` | `#player:SetWorldPos({x=3062.0, y=698.6, z=52.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Father Adam):** *"A cup in a chest is one man's word against another's, and mine has been worth little in this town since Easter. The bailiff will not take a priest's say-so against his own sacristan."*
2. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
3. **Father Adam:** *"Come with me to the bailiff tomorrow, at first light, and bring Benesh. A priest's word against his own sacristan is one man's grudge; the bailiff will want to hear it from the man Paul had put in the stocks for it, and Benesh will not come for my asking. Go to him. Get him to stand before the bailiff beside us and say what was done to him. There is coin from the offertory in it for you, and my prayers."*
4. **Pick Choice:** `"Why won't the bailiff take your word?"` → **Henry:** *"Why won't the bailiff take your word?"*
5. **Father Adam:** *"Because Paul Schmidt is sacristan and drinks with half the watch, and because I am the priest who put the wrong man in the stocks. My word is worth less in this town than it was at Easter. Benesh saw where the cup came from; the bailiff will hear him."*
6. **Pick Choice:** `"All right. I'll go to Benesh and bring him round, if he can be brought."` → **Henry:** *"All right. I'll go to Benesh and bring him round, if he can be brought."*
7. **Father Adam:** *"Thank you. He'll not want to hear my name, so say it gently. First light, here at the church, the three of us."*
8. **HUD Objective:** `Persuade Benesh to stand witness against Paul Schmidt.`
9. **Journal Entry:** *"Father Adam asked me to come with him to the bailiff at first light tomorrow and to bring Benesh: a priest's word against his own sacristan is one man's grudge, but the bailiff will listen to the man Paul had put in the stocks for it. Benesh is afraid of Paul and his friends, and he has no reason to love the priest either."*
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

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"All right. I'll go to Benesh and bring him round…"` → `"Father Adam wants you to stand before the bailif…"` → `"Paul's threats are all he has left. The priest k…"` → `"It's done."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why won't the bailiff take your word?"` → `"All right. I'll go to Benesh and bring him round…"` → `"He'll do it."`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why won't the bailiff take your word?"` → `"All right. I'll go to Benesh and bring him round…"` → `"Father Adam wants you to stand before the bailif…"` → `"Paul's threats are all he has left. The priest k…"` → `"I spoke to him. What he decides is his business,…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"All right. I'll go to Benesh and bring him round…"` → `"Benesh is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why won't the bailiff take your word?"` → `"All right. I'll go to Benesh and bring him round…"` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 506fd2dfa88c
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 506fd2dfa88c --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 506fd2dfa88c --all-paths
```

