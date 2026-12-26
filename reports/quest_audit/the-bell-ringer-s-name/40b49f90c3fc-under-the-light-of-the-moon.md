# Under the Light of the Moon (`40b49f90c3fc`) — Score: **65.1 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *In the Stocks* (`the-bell-ringer-s-name`) | **Kind**: `duel` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `3` (`8/17` scripted sequences covered)
- **Follows**: `506fd2dfa88c` (on `threatened`)

## 1. Executive Summary & Scorecard

**Summary:** A moody, incredibly well-written, and dramatically satisfying climax to the 'In the Stocks' quest chain. The ambush twist and the subsequent spare/kill moral choice are beautifully executed with top-tier KCD2 dialogue. However, the scene suffers from a critical mechanical inversion where Henry accidentally pays the sacristan textually extorts him, a technical schedule mismatch, and placeholders in the abandon path.

**Player Experience:** Players will be highly engaged by the sudden escalation from parish blackmail to a moonlight ambush. Henry's lines during the spare and kill resolutions are punchy, grounded, and perfectly in character. The immersion is broken mechanically if they spare Paul (losing 20 groschen instead of gaining his purse) or if they try to abandon the duel (which bizarrely triggers generic fetch-quest refusal dialogue).

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **23.9** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.7** | 20.0 |
| **Overall Quality Score** | **65.1** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The core plot is fantastic and the stakeout/ambush logic is sound, but the extortion economics are mathematically inverted in the engine, and the abandon logic relies on completely inappropriate generic helper templates. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Perfect. Henry uses knowledge logically acquired in the predecessor scene to pressure Paul, and the note found on the body works flawlessly with the corpse-looting mechanics. |
| **Voice & Journal Fluency** | **4 / 5** | The dialogue during the confrontation and resolution is exceptionally strong, matching KCD2's dry, unsentimental tone perfectly (especially Henry's kill dialogue). Dragged down only by the generic abandon placeholders and a slight redundancy in the accept stitching. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent period texture and believable stakes, but violates the strict offscreen technical limits by promising the player can meet Paul at the tavern in the evening, directly contradicting his coded 08:00-20:00 schedule at the gravedigger's parcel. |
| **Fun, Stakes & Agency** | **5 / 5** | The ambush twist structurally fulfills the promise of a showdown with the sinister sacristan. The spare/kill choice feels appropriately weighty, and looting a mysterious note of initials ties the local dispute into a compelling larger narrative. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *In the Stocks*) | **`SYMPATHETIC`** | Expanding the historical visitation report of a corrupt sacristan into a multi-part parish noir that culminates in a back-alley ambush and a spare/kill choice is an excellent, highly sympathetic adaptation of the source premise. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately reflects 1403 Bohemia's parish politics, the threat of the bailiff, and minor clergy skimming parish funds, maintaining the earthy, mundane tone of the historical 1379 Visitation record. |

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

### A. Requires Human Input (`2` issues)

- **[BLOCKER] L01** (reward_world) at `npc_quest_lines.pay_groschen` (Mechanics): The quest slate has `pay_groschen=20` and `reward_groschen=0`. This means Henry will pay Paul 20 groschen when sparing him, directly contradicting the narrative where Henry extorts Paul for 'his purse, every groschen in it, for his life'.
  - **Option 1:** Change `pay_groschen` to 0 and set `reward_groschen` to a substantial payout (e.g., 150-300 groschen) to reflect Henry taking Paul's savings.
  - **Option 2:** Remove `pay_groschen` entirely and add a physical coin purse item to `reward_class`.
- **[MAJOR] L02** (bible_period) at `npc_quest_text.offer` (P1.03): Paul tells Henry to meet him at the tavern in the evening to trigger the fast travel, but Paul's daily schedule strictly keeps him at the gravedigger's house (`ceska parcel02`) all day. The player will never find him at the tavern.
  - **Option 1:** Rewrite Paul's `offer` and `agreed` dialogue to tell Henry to find him at his lodgings/yard in the evening instead of the tavern.
  - **Option 2:** Override Paul's schedule metadata to ensure he actually visits Havel's tavern in the evening.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MAJOR] L03** (voice_fluency) at `npc_quest_lines.abandon` (P3.11): Henry uses generic fetch-quest refusal dialogue ('I can't help you with this after all') to back down from a deadly ambush/duel.
  - *Proposed Rewrite:* "I've changed my mind. I'm not going to any yard."
- **[MAJOR] L04** (voice_fluency) at `npc_quest_lines.give_up_reply` (P3.12): Paul responds to Henry backing out of a duel with generic fetch-quest acceptance dialogue ('So be it. I'll manage on my own.').
  - *Proposed Rewrite:* "Found your sense, did you? Good. Now stay out of my way."
- **[MINOR] L05** (voice_fluency) at `npc_quest_lines.accept` (P1.04): Henry asks Paul to 'Name your yard, then' immediately after Paul explicitly stated 'an empty yard behind the gravedigger's' in the preceding line, causing an awkward conversational repetition.
  - *Proposed Rewrite:* "You're on. I'll be there."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Paul Schmidt"]) --> Offer["Offer (duel)"]
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Yard["Night Yard Ambush"] --> Beg{"Spare or Kill Paul Schmidt?"}
    Beg -- "spare" --> EndTruth(["Completed: Spared"])
    Beg -- "kill" --> EndDead(["Completed: Killed"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Textually brilliant, but mechanically broken: sparing Paul to rob him will deduct 20 groschen from Henry's inventory due to the inverted pay_groschen variable. |
| `duel_kill` | Refuse Surrender & Kill Opponent (`kill`) | `dead` | — | **PASS** | The kill sequence and the subsequent discovery of the note on his corpse work flawlessly. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **BROKEN** | Backing down from a lethal duel using generic 'I can't help you with this errand' dialogue completely shatters the narrative context. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Paul Schmidt | `kkut_man_51` | Kuttenberg | `(3094.0, 872.0, 0.0)` | `#player:SetWorldPos({x=3094.0, y=872.0, z=0.0})` |
| **target** | Paul Schmidt | `kkut_man_51` | Kuttenberg | `(3094.0, 872.0, 0.0)` | `#player:SetWorldPos({x=3094.0, y=872.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Paul Schmidt):** *"You again. Benesh's errand-boy. Lost, brother, or come to buy a grave? I've one dug and nobody in it yet."*
2. **Pick Choice:** `"I know whose chest the chalice came out of, Schmidt. Leave Benesh be, or the bailiff hears it from me."` → **Henry:** *"I know whose chest the chalice came out of, Schmidt. Leave Benesh be, or the bailiff hears it from me."*
3. **Paul Schmidt:** *"Do you now. A vagrant and a thief's friend, come to frighten the sacristan in his own town. Listen to me, brother. You want this settled? Then we settle it like men, not like gossips running to the bailiff. There's an empty yard behind the gravedigger's. Meet me there under the light of the moon, you and I, and whichever of us walks out of it has the right of it. Any evening you've the stomach for it, you'll find me in the tavern. I'll walk you there myself."*
4. **Pick Choice:** `"Name your yard, then. I'll be there."` → **Henry:** *"Name your yard, then. I'll be there."*
5. **Paul Schmidt:** *"The yard behind the gravedigger's, south-east of the church, where nothing grows. Come to the tavern of an evening, when it's dark enough that the watch won't trouble us, and we'll go together. Don't keep me waiting too many nights."*
6. **Pick Choice:** `"It's dark enough. Let's go to your yard now."` → **Henry:** *"It's dark enough. Let's go to your yard now."*
7. **Paul Schmidt:** *"Now? Good. After you, brother. I know the way."*
8. **HUD Objective:** `Find Paul Schmidt in the evening and go with him to the yard.`
9. **Journal Entry:** *"Paul Schmidt laughed at my threat and offered me a duel instead: the empty yard behind the gravedigger's, south-east of the church, under the light of the moon. Any evening I'm ready I'm to find him in the tavern, and he'll walk me there himself."*
10. **Journal Entry:** *"The moment we reached the yard Paul called me a trusting idiot and laughed. Two armed men came at me from behind on his word, and he drew on me too. So much for a duel between men."*
11. **Journal Entry:** *"Paul's two hired men are down and Paul is on his knees, begging for his life and offering me every groschen he has if I let him run."*
12. **Opening Greeting (Paul Schmidt):** *"Enough! Enough, for the love of God! I yield! Don't ... listen to me. I've money, more than you'd think, and it's yours, all of it. I'll leave Kuttenberg tonight and you'll never see my face again, I swear it on the altar. Only let me live!"*
13. **Pick Choice:** `"Your purse. All of it. Then run, and if I ever see you in this town again I'll finish what your friends started."` → **Henry:** *"Your purse. All of it. Then run, and if I ever see you in this town again I'll finish what your friends started."*
14. **Paul Schmidt:** *"Here, take it, every groschen, it's all there. You'll not see me again. God keep you, brother. God keep you."*
15. **Journal Entry:** *"I let Paul Schmidt live. He gave me his purse, every groschen, and ran for the gate, swearing I'd never see him in Kuttenberg again. I believe him."*

### Alternate Branch Playtest Matrix

- **`duel_kill`** (Refuse Surrender & Kill Opponent (`kill`)): `"I know whose chest the chalice came out of, Schm…"` → `"Name your yard, then. I'll be there."` → `"It's dark enough. Let's go to your yard now."` → `"You'd have had me cut down from behind in the da…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"I know whose chest the chalice came out of, Schm…"` → `"Name your yard, then. I'll be there."` → `"It's dark enough. Let's go to your yard now."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 40b49f90c3fc
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 40b49f90c3fc --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 40b49f90c3fc --all-paths
```

