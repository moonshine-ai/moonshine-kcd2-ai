# Back on the Altar (`895f926a2b54`) — Score: **69.5 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *In the Stocks* (`the-bell-ringer-s-name`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `6` (`16/37` scripted sequences covered)
- **Follows**: `979c4fccd41b` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** A highly authentic, period-accurate bridging quest in the 'In the Stocks' chain that delivers excellent character voices and a compelling moral choice. However, the scene requires human attention to fix a glaring logic contradiction on the 'cover' branch and awkward conversational stitching if played immediately after its predecessor.

**Player Experience:** The player enjoys a tense, well-written continuation of the bell-ringer's story, facing a satisfying dilemma over whether to expose the sacristan to the priest. The dialogue is grounded and the period texture is rich. However, players who choose to invent a bandit story but still name Benesh to the priest will be baffled when Benesh celebrates that his name was kept completely secret. Players will also notice jarring dialogue repetition at the very start of the quest if chaining directly from the previous one.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **16.2** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.6** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **69.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | Suffers from a major branch bleed/contradiction on the `cover` path where the priest vows to ban Benesh from the tower, yet Benesh celebrates that the priest knows nothing of him. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Conversational stitching with the predecessor scene is stiff; the previous scene ended with the exact same offer instructions that this scene repeats as its `opener`/`offer`, treating the player as if they have amnesia. |
| **Voice & Journal Fluency** | **5 / 5** | Superb character voices. Father Adam's shock and guilt, and Benesh's desperate, pragmatic instructions sound completely natural and class-accurate. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless integration of 1403 Bohemian texture. Church politics, the stocks, offertory keys, and landmark directions are woven seamlessly into the dialogue. |
| **Fun, Stakes & Agency** | **4 / 5** | A strong, dialogue-driven bridging quest that organically sets up the climax at the bailiff's office while giving the player meaningful agency in how to handle the priest. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *In the Stocks*) | **`SYMPATHETIC`** | Expanding the visitation record into a multi-part chain where the stolen chalice must be returned discreetly preserves the emotional core and human stakes of the bell-ringer seeking to clear his name while fearing retaliation. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Perfectly reflects the 1379-1382 Visitation record (#233) regarding a bell-ringer wrongfully imprisoned for missing church ornaments while the sacristan evaded all scrutiny. |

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

### A. Requires Human Input (`4` issues)

- **[MAJOR] L01** (narrative_sense) at `npc_quest_text.thanks` (P3.18 / P3.23): On the `cover` branch, Henry explicitly tells Father Adam that Benesh recognised the cup (P3.18), prompting the priest to vow Benesh will never set foot in the tower again. Yet at hand-in (P3.23), Benesh celebrates: 'It's back on the altar and the priest knows nothing of me. Good.'
  - **Option 1:** Add a conditional `thanks_named` node for when Henry names Benesh, where Benesh is furious that Henry ruined his chance at returning to the church.
  - **Option 2:** Rewrite `tell_named` and `tell_named_reply` so Henry names a generic townsman instead of Benesh, preserving the current `thanks` node logic.
- **[MAJOR] M01** (reachability) at `quest_lint:emitted`: `quest_lint.py` [emitted]: holder ExitScript names quest 506fd2dfa88c
  - **Option 1:** If intentional cross-quest chaining (e.g. `find_holder_lead_next`), whitelist `next_quest` in `quest_lint.py`.
  - **Option 2:** Otherwise fix the emitted Skald XML / Lua mismatch.
- **[MINOR] L02** (epistemic) at `npc_quest_lines.opener` (P1.01-P1.03): Conversational stitching overlap. The predecessor quest ended with Benesh saying 'One thing more... Carry the cup back...'. This scene starts with Benesh repeating the exact same `offer` text if Henry asks the `opener`, breaking conversational flow.
  - **Option 1:** Remove the offer dialogue from the end of the predecessor scene and let this scene handle the transition entirely.
  - **Option 2:** Change this scene's `opener` and `offer` to acknowledge the immediate hand-off (e.g., Henry: 'I'm ready to take it to the priest now.').
- **[MINOR] L03** (reward_world) at `npc_quest_lines.ExitScript` (M01): Pre-detected lint: holder ExitScript names quest 506fd2dfa88c instead of the expected target hook.
  - **Option 1:** Update the ExitScript to point to the correct subsequent quest ID in the chain.

### B. Auto-Fixable by Model Pass (`1` issue)

- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.log_completed_fibbed` (M02): Journal entry is long (57 words; `bible.md` §3.2 micro-quest target is 13–33 words). — Journal entry is too long (57 words) and exceeds the micro-quest target size.
  - *Current:* "I told Father Adam a tale about how I came by the chalice. He didn't believe a word of it, reminded me that lying to a priest is a grave sin, and took the cup. It's back on the altar, but he'll remember my face. Benesh says he owes me and will answer whatever I ask him."
  - *Proposed Rewrite:* "I returned the chalice to Father Adam with a tale about how I found it. He didn't believe me, but he accepted it anyway."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Structurally clever hand-off to the next quest in the chain upon telling the priest the truth. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Functions correctly. |
| `deliver_cover` | Interrogation Branch (`cover`) | `covered` | — | **BROKEN** | Henry explicitly names Benesh to Father Adam, but Benesh's hand-in dialogue blindly assumes his name was kept out of it. |
| `deliver_evade` | Interrogation Branch (`evade`) | `evaded` | — | **PASS** | Evading the priest's questions resolves cleanly. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | The rogue branch is handled well. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Benesh | `kkut_additive_man_52` | Kuttenberg | `(3062.0, 698.6, 52.6)` | `#player:SetWorldPos({x=3062.0, y=698.6, z=52.6})` |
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
18. **Father Adam:** *"Come with me to the bailiff tomorrow, at first light, and bring Benesh. A priest's word against his own sacristan is one man's grudge; the bailiff will want to hear it from the man Paul had put in the stocks for it, and Benesh will not come for my asking. Go to him. Get him to stand before the bailiff beside us and say what was done to him. There is coin from the offertory in it for you, and my prayers."*
19. **Pick Choice:** `"All right. I'll go to Benesh and bring him round, if he can be brought."` → **Henry:** *"All right. I'll go to Benesh and bring him round, if he can be brought."*
20. **Father Adam:** *"Thank you. He'll not want to hear my name, so say it gently. First light, here at the church, the three of us."*
21. **Journal Entry:** *"I handed the silver chalice to Father Adam. Benesh will want to hear it."*
22. **Journal Entry:** *"I put the chalice back in Father Adam's hands and told him the whole of it: Benesh's errand and Paul Schmidt's chest. The priest went white, asked God's forgiveness for the stocks, and kept me a moment longer: there was something he would ask of me."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"What did you want me to do with the chalice?"` → `"All right. Give me the cup; I'll take it back to…"` → `"Father, I have something that belongs to your ch…"` → `"Benesh the bell-ringer sent me with it. It was i…"` → `"All right. I'll go to Benesh and bring him round…"`
- **`deliver_cover`** (Interrogation Branch (`cover`)): `"What did you want me to do with the chalice?"` → `"Why can't you return it yourself?"` → `"Why shouldn't I tell him it came from Paul's che…"` → `"You want me to lie to a priest?"` → `"All right. Give me the cup; I'll take it back to…"` → `"Father, I have something that belongs to your ch…"` → `"I took it off a bandit on the road, with the res…"` → `"Benesh the bell-ringer recognised it. He told me…"` → `"The chalice is back with Father Adam."`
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

