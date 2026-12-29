# Under the Light of the Moon (`40b49f90c3fc`) — Score: **50.0 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *In the Stocks* (`the-bell-ringer-s-name`) | **Kind**: `duel` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `3` (`8/17` scripted sequences covered)
- **Follows**: `506fd2dfa88c` (on `threatened`)

## 1. Executive Summary & Scorecard

**Summary:** The scene delivers a dramatic and narratively satisfying conclusion to the 'In the Stocks' chain, featuring a tense confrontation and a moonlight ambush that forces the corrupt sacristan into a corner. However, it suffers from a critical mechanical disconnect: the dialogue and journals describe a 3v1 ambush by 'two hired men,' but standard `kind=duel` only triggers a 1v1 fight against the target without custom spawn mechanics. Compounding this, Paul has `combat_level=none`, meaning he will instantly cower when the duel starts, rendering the climax fundamentally broken. Additionally, the text hallucinates that Paul digs graves and visits a tavern, contradicting his sacristan persona and static engine schedule.

**Player Experience:** Players expecting a thrilling 3v1 ambush will be completely bewildered when the duel starts and no hired men appear, while Paul instantly drops to his knees begging because he has no combat AI to fight back. If the player declines the duel, Henry bizarrely uses a generic 'I can't help you with this errand' line, breaking immersion.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **13.7** | 30.0 |
| Character Voice & 1403 Period Craft | **15.5** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.8** | 20.0 |
| **Overall Quality Score** | **50.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **1 / 5** | Blocker. The entire premise of the ambush is mechanically impossible because it hallucinates two unspawned thugs, and the only actual opponent has combat_level=none. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Strong epistemic gating across the board. Minor conversational stitching awkwardness where Henry immediately fast travels right after being told to wait for evening. |
| **Voice & Journal Fluency** | **3 / 5** | Paul's 'I've one dug' breaks his sacristan voice; Henry's 'I can't help you with this after all' breaks the context of refusing a duel. Otherwise, the dialogue is quite sharp. |
| **1403 Bohemia & Bible Fit** | **3 / 5** | The tavern location heavily contradicts the engine's daily schedule limits. Good mundane grounding and period texture otherwise. |
| **Fun, Stakes & Agency** | **4 / 5** | The concept of the moonlight ambush and the final confrontation with the corrupt sacristan is very compelling, even if mechanically flawed in execution. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *In the Stocks*) | **`SYMPATHETIC`** | The expansion of a simple retrieval sketch into a four-part noir chain ending in a moonlight ambush is an explicitly documented and highly dramatic adaptation that captures the spirit of the source. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Perfectly grounded in the period reality of corrupt church officials, parish politics, and the archival visitations regarding stolen ornaments. |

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

Paul's dialogue clashes with his sacristan persona by claiming he digs graves, and his physical KCD2 body runs an agricultural 'farming' routine which mismatches his vain, loitering character.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Paul Schmidt (`kkut_man_51`) | gravedigger | noble (~1393g): clothes: Courtier's coat; headwear: Brocade hood | **`RECAST_NPC`** | His assigned engine body runs a 12-hour farming routine and has vanilla_occ=gravedigger, leading the writer to give him out-of-character dialogue about digging graves despite his bio defining him as a vain sacristan. |
| **target** | Paul Schmidt (`kkut_man_51`) | gravedigger | noble (~1393g): clothes: Courtier's coat; headwear: Brocade hood | **`RECAST_NPC`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.kind` (kind): The quest text and journals ('Two armed men came at me from behind', 'Paul's two hired men are down') depict an ambush by hired thugs. However, `kind=duel` only supports a 1v1 fight against the target, and no custom spawn mechanics are present. Furthermore, Paul has `combat_level=none`, meaning he will instantly cower, ending the 'ambush' immediately without a fight.
  - **Option 1:** Add a custom engine mechanic to spawn two hostile thugs during the duel while Paul cowers.
  - **Option 2:** Rewrite the quest text entirely to be a 1v1 duel against Paul, and give Paul a basic combat_level so he can fight.
- **[MAJOR] L02** (bible_period) at `npc_quest_text.offer` (P1.03): Paul claims Henry can find him 'in the tavern' any evening, but Paul's daily engine routine never visits a tavern; he stays at `ceska parcel02` (the gravedigger's yard) 24/7. This violates the strict technical limit against contradicting an NPC's schedule.
  - **Option 1:** Rewrite offer, log_started, and objective to say Henry can find him 'at my lodgings' or 'in the yard' any evening, matching his actual engine location.
  - **Option 2:** Assign Paul a custom schedule profile that actually includes a tavern visit in the evening.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MAJOR] L03** (npc_bio) `[fix:QUEST_TEXT]` at `npc_quest_lines.greet_offer` (P1.01): Paul is the sacristan who only rents a room at the gravedigger's house, but the writer had him speak like an actual gravedigger ('come to buy a grave? I've one dug and nobody in it yet') because they misread his under-the-hood engine occupation.
  - *Proposed Rewrite:* "You again. Benesh's errand-boy. Come to put something in the offertory, or just to waste my time?"
- **[MINOR] L04** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[giver:kkut_man_51]` (Giver Body): Paul is described as a vain sacristan who sweeps flagstones, loiters, and avoids hard work, but his assigned KCD2 body runs a 12-hour `farming` routine, which physically clashes with his persona.
  - *Recast / Bio Action:* "Recast Paul Schmidt to a townsman soul (e.g., budovaniLazni_drunkard1) who has a generic loitering or urban routine, rather than a gravedigger running agricultural animations."
- **[MINOR] L05** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.abandon` (P3.11): Henry's dialogue to refuse the duel uses the generic errand-abandonment string ('I can't help you with this after all'), which makes no sense in the context of backing down from an ambush/duel.
  - *Proposed Rewrite:* "I won't be meeting you in any dark yard, Schmidt."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Relies on non-existent spawned thugs and an opponent who cannot fight. |
| `duel_kill` | Refuse Surrender & Kill Opponent (`kill`) | `dead` | — | **BROKEN** | Relies on non-existent spawned thugs and an opponent who cannot fight. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Dialogue mismatch where Henry uses a generic errand refusal ('I can't help you with this after all') to back down from a duel. |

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

