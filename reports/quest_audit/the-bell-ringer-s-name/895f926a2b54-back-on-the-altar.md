# Back on the Altar (`895f926a2b54`) — Score: **83.0 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *In the Stocks* (`the-bell-ringer-s-name`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `6` (`16/37` scripted sequences covered)
- **Follows**: `979c4fccd41b` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** A stellar, highly engaging continuation of the 'In the Stocks' chain. The scene leverages a classic law-vs-conscience dilemma, forcing the player to either lie to a priest to protect a wronged friend or tell the truth and ignite a dangerous confrontation. The dialogue is remarkably authentic to KCD2's tone, and the writer's brilliant workaround for a mismatched NPC body (using a gravedigger's noble coat to depict a corrupt sacristan's embezzlement) is exceptional. The only significant flaws are a base routine clash for the priest and a mechanical loophole in the abandon branch.

**Player Experience:** Players will feel a strong sense of moral agency. The branching paths for returning the chalice—whether telling the truth, inventing a clever cover story about a bandit, or bluntly evading the priest's questions—all feel deeply rewarding and in-character for Henry. The stakes escalate naturally based on the player's choices.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **83.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong branching and logical consequences, but the 'abandon' path mechanically allows Henry to walk away with the silver chalice without Benesh reacting to the theft. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Flawless knowledge gating. The 'cover' and 'evade' dialogues smoothly navigate the priest's questions without leaking facts, and Benesh's knowledge state perfectly aligns with the predecessor quest. |
| **Voice & Journal Fluency** | **5 / 5** | Exceptional dialogue. Henry's deflections ('does it matter how?', 'I took it off a bandit') sound exactly like his practical, wry self. The priest and Benesh are highly distinct and period-appropriate. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Brilliant adaptation of historical church dynamics and use of existing NPC assets, but held back slightly by the engine limitation of the priest's base daily routine being at a graverobber's mill. |
| **Fun, Stakes & Agency** | **5 / 5** | A gripping 'law vs conscience' dilemma. Do you lie to a priest to protect an innocent man, or tell the truth and trigger a dangerous confrontation? Excellent, grounded stakes. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *In the Stocks*) | **`SYMPATHETIC`** | A superb, expanded adaptation of the historical visitation record (#233). It takes the core fact—a bell-ringer blamed for a sacristan's theft—and transforms it into a tense, multi-part parish noir where the player must navigate the social fallout. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The quest perfectly integrates 1403 Bohemian church life, authentically referencing the stocks, the offertory box, the sacristan's keys, and the role of the bailiff in resolving secular/clerical disputes. |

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

Paul Schmidt's cast body (a gravedigger wearing a noble courtier's coat) is brilliantly justified by his bio as a corrupt, lazy sacristan who embezzles alms to buy fine clothes and lingers at his lodgings instead of the church. However, Father Adam's base engine routine drastically clashes with his role, and Benesh has one ungated help reply that contradicts the quest premise.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Benesh (`kkut_additive_man_52`) | varlet *(routine: miner)* | labourer (~185g): headwear: Coif | **`UPDATE_BIO`** | His third help reply claims he is still happily ringing the bells, contradicting the entire quest premise that he was disgraced and fired. |
| **target** | Father Adam (`kkut_additive_man_135`) | priest | clergy (~433g): headwear: Cleric's hood | **`RECAST_NPC`** | His daily routine is milling at a graverobber's home, completely contradicting his role as a parish priest who reviews ledgers and walks the nave. |
| **warn** | Paul Schmidt (`kkut_man_51`) | gravedigger | noble (~1393g): clothes: Courtier's coat; headwear: Brocade hood | **`PASS`** | The noble clothing and gravedigger routine are perfectly weaponized by the bio to depict him as a corrupt, lazy embezzler. |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L01** (npc_bio) at `npc_cast[kkut_additive_man_135]` (Father Adam's Cast Body / Routine): Father Adam is the parish priest, but his KCD2 body runs a `milling` routine at a graverobber's home (`maliruvLek_vykradaciHrobuHome`) 12 hours a day. This completely contradicts his bio (reviewing ledgers, walking the nave) and his quest role.
  - **Option 1:** Find a valid priest NPC with a church-based or idle routine to recast Father Adam.
  - **Option 2:** If no such NPC exists, rewrite his bio and dialogue to explain why the priest is hiding out or working at the graverobber's mill (e.g., a secret debt or penance).
- **[MAJOR] L03** (narrative_sense) at `npc_quest_lines.abandon` (Path P6 - abandon branch): If Henry abandons the quest after accepting, he says 'I can't help you' and walks away while still holding the priceless silver chalice in his inventory. Benesh simply accepts this ('I'll manage on my own') instead of treating it as theft, creating a narrative and mechanical loophole.
  - **Option 1:** Remove the `abandon` branch entirely once the cup is in Henry's possession, forcing the player to either deliver the chalice or explicitly choose the `keep` branch.
  - **Option 2:** Add an ExitScript to the `abandon` branch that removes the silver chalice from Henry's inventory and returns it to Benesh, updating the dialogue to reflect Henry handing it back.

### B. Auto-Fixable by Model Pass (`1` issue)

- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_seed_answer[kkut_additive_man_52:help_2].text` (Benesh's help_replies): Benesh's third help reply has him claiming he is content and currently ringing the bells, which completely contradicts the quest premise that he was fired, disgraced, and hauls stone.
  - *Proposed Bio Update:* "I've enough trouble earning my bread without taking on yours, lad."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Benesh"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Father Adam"]
    Target -- "hand" --> TurnIn["Return to Benesh"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Excellent transition into the next quest; telling the truth naturally shifts the objective from delivery to persuasion. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Smooth flow that perfectly retains logic without the optional questions. |
| `deliver_cover` | Interrogation Branch (`cover`) | `covered` | — | **PASS** | Great bespoke lie about finding the chalice on a bandit, with believable reactions from the priest. |
| `deliver_evade` | Interrogation Branch (`evade`) | `evaded` | — | **PASS** | Henry's blunt refusal to answer is perfectly in character and yields a fantastic character moment with the priest. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Logical consequence for keeping the item; Benesh rightfully treats Henry as a thief. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Mechanically allows Henry to keep the chalice without Benesh treating it as a theft, unlike the 'keep' path. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Benesh | `kkut_additive_man_52` | Kuttenberg | `(3049.0, 698.0, 0.0)` | `#player:SetWorldPos({x=3049.0, y=698.0, z=0.0})` |
| **target** | Father Adam | `kkut_additive_man_135` | Kuttenberg | `(3099.7, 962.5, 63.4)` | `#player:SetWorldPos({x=3099.7, y=962.5, z=63.4})` |
| **warn** | Paul Schmidt | `kkut_man_51` | Kuttenberg | `(3094.0, 872.0, 0.0)` | `#player:SetWorldPos({x=3094.0, y=872.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Benesh):** *"Have you thought better of it, lad? That chalice can't stay under my coat, and I daren't keep it under my roof."*
2. **Pick Choice:** `"What did you want me to do with the chalice?"` → **Henry:** *"What did you want me to do with the chalice?"*
3. **Benesh:** *"One thing more, lad, and then we're square. Carry the cup back to Father Adam behind the church, and say nothing of me or Paul. Make up whatever story you like, and I'll answer anything you want to know about this town."*
4. **Pick Choice:** `"Why can't you return it yourself?"` → **Henry:** *"Why can't you return it yourself?"*
5. **Benesh:** *"Me, walk up to the presbytery with the stolen chalice under my arm? Father Adam would clap me back in the stocks before I got two words out, and Paul's friends would swear they caught me with it. It has to come from a stranger."*
6. **Pick Choice:** `"Why shouldn't I tell him it came from Paul's chest?"` → **Henry:** *"Why shouldn't I tell him it came from Paul's chest?"*
7. **Benesh:** *"Paul swore he'd see me hang if the priest heard about his chest, and his friends drink with the bailiff's men. Until someone stops him, naming Paul gets me killed."*
8. **Pick Choice:** `"You want me to lie to a priest?"` → **Henry:** *"You want me to lie to a priest?"*
9. **Benesh:** *"Not lie, just don't say. Tell him a bandit dropped it or you found it by the road. He'll be too glad to have the cup back to ask twice."*
10. **Pick Choice:** `"All right. Give me the cup; I'll take it back to Father Adam."` → **Henry:** *"All right. Give me the cup; I'll take it back to Father Adam."*
11. **Benesh:** *"Good. Here, wrap it in that cloth and keep it out of sight. The church is north-west of here, past the square; Father Adam paces by his house behind it, wringing his hands. Not a word about me."*
12. **HUD Objective:** `Return the silver chalice to Father Adam.`
13. **Journal Entry:** *"Benesh asked me to return the silver chalice to Father Adam and invent a story about where I found it. The priest is usually pacing by his house behind the church."*
14. **Pick Choice:** `"Father, I have something that belongs to your church. The silver chalice."` → **Henry:** *"Father, I have something that belongs to your church. The silver chalice."*
15. **Father Adam:** *"The chalice! Mother of God, it is, it's the parish cup. Where? How did you come by this?"*
16. **Pick Choice:** `"Benesh the bell-ringer sent me with it. It was in Paul Schmidt's chest all along. Your sacristan is the thief, not Benesh."` → **Henry:** *"Benesh the bell-ringer sent me with it. It was in Paul Schmidt's chest all along. Your sacristan is the thief, not Benesh."*
17. **Father Adam:** *"Paul? Paul Schmidt, who keeps the keys to the offertory? ... And I put Benesh in the stocks for it. God forgive me. The bailiff's men will hear of this today, and Paul will answer for it. No, wait. Don't go yet. There is something I must ask of you."*
18. **Father Adam:** *"The bailiff won't take a priest's word alone against his sacristan, and Benesh won't come for my asking. Persuade him to stand with us at first light, and you'll have thirty groschen from the offertory."*
19. **Pick Choice:** `"All right. I'll go to Benesh and bring him round, if he can be brought."` → **Henry:** *"All right. I'll go to Benesh and bring him round, if he can be brought."*
20. **Father Adam:** *"Thank you. He'll not want to hear my name, so say it gently. First light, here at the church, the three of us."*
21. **Journal Entry:** *"I handed the silver chalice to Father Adam. Benesh will want to hear it."*
22. **Journal Entry:** *"I put the chalice back in Father Adam's hands and told him the whole of it: Benesh's errand and Paul Schmidt's chest. The priest went white, asked God's forgiveness for the stocks, and kept me a moment longer: there was something he would ask of me."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"What did you want me to do with the chalice?"` → `"All right. Give me the cup; I'll take it back to…"` → `"Father, I have something that belongs to your ch…"` → `"Benesh the bell-ringer sent me with it. It was i…"` → `"All right. I'll go to Benesh and bring him round…"`
- **`deliver_cover`** (Interrogation Branch (`cover`)): `"What did you want me to do with the chalice?"` → `"Why can't you return it yourself?"` → `"Why shouldn't I tell him it came from Paul's che…"` → `"You want me to lie to a priest?"` → `"All right. Give me the cup; I'll take it back to…"` → `"Father, I have something that belongs to your ch…"` → `"I took it off a bandit on the road, with the res…"` → `"I showed it to a silversmith in town. He recogni…"` → `"The chalice is back with Father Adam."`
- **`deliver_evade`** (Interrogation Branch (`evade`)): `"What did you want me to do with the chalice?"` → `"Why can't you return it yourself?"` → `"Why shouldn't I tell him it came from Paul's che…"` → `"You want me to lie to a priest?"` → `"All right. Give me the cup; I'll take it back to…"` → `"Father, I have something that belongs to your ch…"` → `"Father, does it matter how? It's back. Be glad o…"` → `"The chalice is back with Father Adam."`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"What did you want me to do with the chalice?"` → `"Why can't you return it yourself?"` → `"Why shouldn't I tell him it came from Paul's che…"` → `"You want me to lie to a priest?"` → `"All right. Give me the cup; I'll take it back to…"` → `"I haven't taken it to him. I'm keeping it."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"What did you want me to do with the chalice?"` → `"Why can't you return it yourself?"` → `"Why shouldn't I tell him it came from Paul's che…"` → `"You want me to lie to a priest?"` → `"All right. Give me the cup; I'll take it back to…"` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 895f926a2b54
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 895f926a2b54 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 895f926a2b54 --all-paths
```

