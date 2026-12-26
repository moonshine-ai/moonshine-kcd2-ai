# In the Stocks (`979c4fccd41b`) — Score: **82.0 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *In the Stocks* (`the-bell-ringer-s-name`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `6` (`20/53` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A structurally superb and highly engaging first part of a 'parish noir' chain. The quest smartly adapts historical visitation records into a compelling law-vs-conscience narrative. Character voices are excellent and the integration of multiple infiltration vectors (bribing/intimidating the house-girl, stealth) is flawlessly executed. A few minor polish issues and one notable epistemic leak in a journal entry require fixing, but the quest is essentially ready to ship.

**Player Experience:** Players will enjoy a classic KCD 'street-level investigation' feel. The dynamic between the wronged, desperate bellringer and the smooth, haughty sacristan provides clear motivation. The ability to use coin, threats, or stealth to access the sacristan's heavily guarded chest gives the player meaningful agency, and the smooth transition into the next quest provides excellent narrative momentum.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **15.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **24.7** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **20.0** | 20.0 |
| **Overall Quality Score** | **82.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Flawless setup and causality. The stakes are clear and grounded, the motivations make sense, and the chaining into the next quest is handled seamlessly. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | One major leak: the 'log_named' journal entry claims Benesh's proof is 'his own eyes' watching Paul through a shutter, which is never spoken in dialogue. Otherwise excellent. |
| **Voice & Journal Fluency** | **5 / 5** | Voices are distinct and highly authentic. Benesh's desperate commoner phrasing and Paul Schmidt's haughty, sanctimonious tone are top-tier. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Except for two minor uses of modern time units ('minutes'/'minute'), the text perfectly adheres to the bible's restrictions and off-screen boundaries. |
| **Fun, Stakes & Agency** | **5 / 5** | Provides a deeply satisfying low-stakes mystery with a solid antagonist and multiple distinct, supported gameplay vectors for retrieval. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *In the Stocks*) | **`SYMPATHETIC`** | Adapts the historical 1379 Visitation record of a wrongfully accused bellringer and a corrupt sacristan perfectly into the game's mechanics, repurposing existing NPCs brilliantly. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The tone, church hierarchy, and socio-economic dynamics (hauling stone, pawning gear, church gate watches) are deeply authentic to 1403 Bohemia. |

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

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`8` issues)

- **[MAJOR] M04** (voice_fluency) at `npc_quest_lines.log_named` (P1.27): Journal entry is long (111 words; `bible.md` §3.2 micro-quest target is 13–33 words). — The journal asserts Henry knows Benesh's 'proof' was his own eyes watching Paul through the shutter, but Benesh never says this in the dialogue.
  - *Current:* "Benesh's evidence, it turns out, is his own eyes: he watched Paul Schmidt through the shutter one night, late, with the cup in his hands, and saw it go into the great chest at the foot of his bed. What he was doing under Paul's window he wouldn't say. Paul lodges at the gravedigger's on Ceska street, the house against the churchyard wall, and spends his days at Havel's tavern down the hill from the church. The gravedigger's house-girl, Elsbeth, sits out on the step of an afternoon and might be paid to let me in while the house is empty. Or there's the quiet way, through a very good lock."
  - *Proposed Rewrite:* "Paul Schmidt wouldn't listen. Benesh told me the chalice is locked in Paul's chest at the gravedigger's house on Ceska street. With Paul at the tavern all day, I might be able to pay the house-girl Elsbeth to let me in, or just pick the lock."
- **[MINOR] L02** (narrative_sense) at `npc_quest_lines.log_completed_stolen` (P1.41): The completion log only mentions taking the chalice from the chest, missing the hand-in to Benesh and his instructions to return it to Father Adam.
  - *Proposed Rewrite:* "I retrieved the chalice from Paul's chest and brought it to Benesh. He asked me to secretly return it to Father Adam so his name could be cleared."
- **[MINOR] M02** (bible_period) at `npc_quest_lines.helper_door` (P3.30): Matched `few minutes`: Modern time unit (`minute`/`minutes`) prohibited by `bible.md` §5.3 & §8. — Modern time unit 'minutes' is used, violating the standard against anachronistic units of time.
  - *Current:* "I need a few minutes in his room while he's at the tavern. There's twenty groschen in it for you, and nobody need know."
  - *Proposed Rewrite:* "I need a short while in his room while he's at the tavern. There's twenty groschen in it for you, and nobody need know."
- **[MINOR] M03** (bible_period) at `npc_quest_lines.helper_key_yes` (P1.31): Matched `minute`: Modern time unit (`minute`/`minutes`) prohibited by `bible.md` §5.3 & §8. — Modern time unit 'minute' is used.
  - *Current:* "A hundred and fifty. Mother of God. He hangs it on the bedpost when he washes of a morning, and he's at the tavern now. Stand by the wall and look at the hens, not at me, and I'll not be a minute. There, into your coat, quick, before the street sees. He'll think the cord broke. If he asks, I never saw you, and if you're caught, sir, you found it in the street."
  - *Proposed Rewrite:* "A hundred and fifty. Mother of God. He hangs it on the bedpost when he washes of a morning, and he's at the tavern now. Stand by the wall and look at the hens, not at me, and I'll be right back. There, into your coat, quick, before the street sees. He'll think the cord broke. If he asks, I never saw you, and if you're caught, sir, you found it in the street."
- **[POLISH] L06** (voice_fluency) at `npc_quest_lines.log_scared` (P4.32): Journal log is 52 words, slightly over the target length.
  - *Proposed Rewrite:* "I frightened Elsbeth into leaving the gravedigger's side door on the latch. Paul's room is the first one inside, with his chest at the foot of the bed."
- **[POLISH] L07** (voice_fluency) at `npc_quest_lines.log_letin` (P3.32): Journal log is 46 words, slightly over the target length.
  - *Proposed Rewrite:* "I paid Elsbeth twenty groschen to leave the gravedigger's side door on the latch. Paul's room is the first one inside, with his chest at the foot of the bed."
- **[POLISH] M01** (voice_fluency) at `npc_quest_text.log_started` (P1.14): Journal entry is long (74 words; `bible.md` §3.2 micro-quest target is 13–33 words). — Journal log is 74 words, well over the 13-33 word target.
  - *Current:* "Benesh wants his name cleared. He swears Paul Schmidt, the sacristan, took the parish chalice at Easter, and says he has evidence of it, though he wouldn't tell me what; he's too afraid of the man to face him himself. I'm to go to Paul, who drinks at Havel's tavern down the hill from the church, and tell him to put the cup back on the altar, quietly, before Benesh's proof reaches the priest."
  - *Proposed Rewrite:* "Benesh the bellringer claims Paul Schmidt the sacristan stole the parish chalice. I need to find Paul at Havel's tavern down the hill from the church and convince him to return it."
- **[POLISH] M05** (audio_loc) at `moonshine_names_q_979c4fccd41b_holder_open` (P1.15): Dialogue choice prompt is very long (222 chars; concise literal prompts read cleaner in Skald menus). — Dialogue prompt is 222 characters long, which will overflow the UI. Needs to be a concise literal statement.
  - *Current:* "I've come from Benesh, the bell ringer. He says you took the church's silver chalice at Easter and let him stand in the stocks for it, and he says he can prove it. Put it back on the altar, quietly, and it goes no further."
  - *Proposed Rewrite:* "Benesh says you stole the chalice."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Benesh"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Rebuff["Paul Schmidt Refuses"]
    Rebuff --> GiverReb["Report to Benesh"] --> Helper["Helper: Elsbeth"] --> Chest["Loot Chest"]
    Active -. "stealth lockpick" .-> Chest["Loot Chest"] --> TurnIn["Return to Giver"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Epistemic leak in log_named and modern 'minute' unit in Elsbeth's dialogue. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Epistemic leak in log_named. |
| `helper_door` | Bribe Helper to Unlock Door (`helper_door`) | `stolen` | 20 groschen | **MINOR_ISSUES** | Modern 'minutes' unit in Henry's coerce option. |
| `helper_threat` | Intimidate Helper for Access (`helper_threat`) | `stolen` | High Coerce | **PASS** | Functions correctly; minor log length polish recommended. |
| `stolen_lockpick` | Direct Stealth Lockpick (Skip Helper) | `stolen` | Lockpick in inventory | **PASS** | Functions perfectly for stealth players. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean, sad exit with appropriate consequences. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Benesh | `kkut_additive_man_52` | Kuttenberg | `(3062.0, 698.6, 52.6)` | `#player:SetWorldPos({x=3062.0, y=698.6, z=52.6})` |
| **target** | Paul Schmidt | `kkut_man_51` | Kuttenberg | `(3094.0, 872.0, 0.0)` | `#player:SetWorldPos({x=3094.0, y=872.0, z=0.0})` |
| **helper** | Elsbeth | `kkut_woman_45` | Kuttenberg | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Walk-Up Hail (Benesh):** *"You! Yes, you. A word, if you've a moment for a ruined man!"*
2. **Opening Greeting (Benesh):** *"You're him, aren't you? The one they say helps poor folk when nobody else will. I was a mason, and a good one: cut stone for that tower and rang its bells besides. Since they clapped me in the stocks over the parish chalice, I haul stone for a crust. And I never touched it."*
3. **Pick Choice:** `"Who took it, then?"` → **Henry:** *"Who took it, then?"*
4. **Benesh:** *"Paul Schmidt, the sacristan. Go to him and tell him Benesh has proof, and if the cup is back on the altar by Sunday, quietly, nobody need ever hear what it is. I've no silver to pay you, only a meal from a poor man's table whenever you pass."*
5. **Pick Choice:** `"Why can't you confront him yourself?"` → **Henry:** *"Why can't you confront him yourself?"*
6. **Benesh:** *"God forgive me, I daren't. Paul drinks with the gatemen every evening, and my name's mud in this parish already. One word from him and I'm back in the stocks, or floating in the river."*
7. **Pick Choice:** `"Why do you think Paul Schmidt took it?"` → **Henry:** *"Why do you think Paul Schmidt took it?"*
8. **Benesh:** *"He's gone strange about the collection box since Easter: counts it alone and snaps if anyone comes near. Then this winter he turned up in a fine new coat on a sacristan's wages. Ask yourself what paid for that."*
9. **Pick Choice:** `"What proof do you have?"` → **Henry:** *"What proof do you have?"*
10. **Benesh:** *"Mine to keep, till he's had his chance to put it right. Tell him I have it and watch his face; he'll know. If the cup goes back quietly, it need never come out."*
11. **Pick Choice:** `"I'll go to Paul Schmidt and tell him you have proof, and to put the cup back."` → **Henry:** *"I'll go to Paul Schmidt and tell him you have proof, and to put the cup back."*
12. **Benesh:** *"God bless you. You'll find Paul at Havel's tavern down the hill from the church most of the day, and he lodges at the gravedigger's on Ceska street by the churchyard wall. Mind him: he's all smiles and scripture till he's crossed."*
13. **HUD Objective:** `Make Paul Schmidt give the silver chalice back.`
14. **Journal Entry:** *"Benesh wants his name cleared. He swears Paul Schmidt, the sacristan, took the parish chalice at Easter, and says he has evidence of it, though he wouldn't tell me what; he's too afraid of the man to face him himself. I'm to go to Paul, who drinks at Havel's tavern down the hill from the church, and tell him to put the cup back on the altar, quietly, before Benesh's proof reaches the priest."*
15. **Pick Choice:** `"I've come from Benesh, the bell ringer. He says you took the church's silver chalice at Easter and let him stand in the stocks for it, and he says he can prove it. Put it back on the altar, quietly, and it goes no further."` → **Henry:** *"I've come from Benesh, the bell ringer. He says you took the church's silver chalice at Easter and let him stand in the stocks for it, and he says he can prove it. Put it back on the altar, quietly, and it goes no further."*
16. **Paul Schmidt:** *"Benesh? That drunken stone-hauler stole the parish silver at Easter to pay his debts, and the whole town knows it. Proof, he says? A thief's word and a stranger's face, that's his proof. And look at you. You stink of the road and you've the manners of a pig-boy, and you want me to take your word over mine? Get out of my sight before I call the watch and have you put in the stocks beside him."*
17. **Pick Choice:** `"He has proof, he says, and he's a desperate man. Give the cup back before he takes whatever he's got to Father Adam."` → **Henry:** *"He has proof, he says, and he's a desperate man. Give the cup back before he takes whatever he's got to Father Adam."*
18. **Paul Schmidt:** *"You dare? You walk up to the sacristan of this parish and accuse him of thieving, to his face, on the word of a man who stood in the stocks for it? I have kept these keys eleven years, brother. Get out of my sight, before I have the watch on you for slander."*
19. **Pick Choice:** `"I'll leave you to it."` → **Henry:** *"I'll leave you to it."*
20. **Paul Schmidt:** *"God bless you, son."*
21. **Journal Entry:** *"Paul Schmidt would not hear a word of it, not argument, not threats. He called me a thief's friend and showed me the door. If he has the chalice, I'll have to get at it some other way. Benesh should know."*
22. **Opening Greeting (Benesh):** *"Well? You've been to him? Don't stand there with a face like that, man, what did Paul say?"*
23. **Pick Choice:** `"He wouldn't hear a word of it. Called me a thief's friend and showed me the door."` → **Henry:** *"He wouldn't hear a word of it. Called me a thief's friend and showed me the door."*
24. **Benesh:** *"Threw you out, did he? Sakra. I hoped a stranger's face might shame him where mine couldn't. Then there's only one way left, God forgive me. The cup's locked in the great chest at the foot of his bed, at the gravedigger's house on Ceska street."*
25. **Pick Choice:** `"All right. I'll get the cup out of his chest."` → **Henry:** *"All right. I'll get the cup out of his chest."*
26. **Benesh:** *"Good man. Try the gravedigger's house-girl, Elsbeth, on the front step during the afternoon while Paul's at the tavern; go easy with her, she's had no part in this. And if there's anything else in that chest besides the cup, I'd not mind hearing of it."*
27. **Journal Entry:** *"Benesh's evidence, it turns out, is his own eyes: he watched Paul Schmidt through the shutter one night, late, with the cup in his hands, and saw it go into the great chest at the foot of his bed. What he was doing under Paul's window he wouldn't say. Paul lodges at the gravedigger's on Ceska street, the house against the churchyard wall, and spends his days at Havel's tavern down the hill from the church. The gravedigger's house-girl, Elsbeth, sits out on the step of an afternoon and might be paid to let me in while the house is empty. Or there's the quiet way, through a very good lock."*
28. **Pick Choice:** `"You keep house for the gravedigger? Paul Schmidt lodges here, the sacristan."` → **Henry:** *"You keep house for the gravedigger? Paul Schmidt lodges here, the sacristan."*
29. **Elsbeth:** *"I keep it, sir, and I feed the hens, and I carry his water to his door of a morning, more's the pity. He's at the tavern, where he is most days. What's it to you?"*
30. **Pick Choice:** `"He keeps a key to that chest. Get it for me and I'll make it worth your while. A hundred and fifty groschen."` → **Henry:** *"He keeps a key to that chest. Get it for me and I'll make it worth your while. A hundred and fifty groschen."*
31. **Elsbeth:** *"A hundred and fifty. Mother of God. He hangs it on the bedpost when he washes of a morning, and he's at the tavern now. Stand by the wall and look at the hens, not at me, and I'll not be a minute. There, into your coat, quick, before the street sees. He'll think the cord broke. If he asks, I never saw you, and if you're caught, sir, you found it in the street."*
32. **Journal Entry:** *"Elsbeth took the key to Paul Schmidt's chest off his bedpost for me. It cost me a hundred and fifty groschen, but it spares me the lock."*
33. **World Action:** Open locked chest at (3167.4,961.9,59.6,23) and take silver chalice.
34. **Henry Self-Talk (`SayAside`):** *"Strange. Why would Paul keep the watch shifts at the church gate? And what are the crosses for?"*
35. **Opening Greeting (Benesh):** *"Sakra, I can't take much more of this waiting! Have you got the parish cup off Paul Schmidt yet?"*
36. **Pick Choice:** `"Here. The parish chalice, out of Paul Schmidt's chest, just as you said."` → **Henry:** *"Here. The parish chalice, out of Paul Schmidt's chest, just as you said."*
37. **Benesh:** *"Christ almighty, that's it. The parish cup, the dent in the foot and all. Sakra, I never thought I'd see it again."*
38. **Benesh:** *"One thing more, lad, and then we're square. Carry the cup back to Father Adam behind the church, and say nothing of me or Paul. Make up whatever story you like, and I'll answer anything you want to know about this town."*
39. **Pick Choice:** `"All right. Give me the cup; I'll take it back to Father Adam."` → **Henry:** *"All right. Give me the cup; I'll take it back to Father Adam."*
40. **Benesh:** *"Good. Here, wrap it in that cloth and keep it out of sight. The church is north-west of here, past the square; Father Adam paces by his house behind it, wringing his hands. Not a word about me."*
41. **Journal Entry:** *"I searched Paul Schmidt's chest and took the silver chalice while he wasn't looking."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Who took it, then?"` → `"I'll go to Paul Schmidt and tell him you have pr…"` → `"I've come from Benesh, the bell ringer. He says …"` → `"He has proof, he says, and he's a desperate man.…"` → `"I'll leave you to it."` → `"He wouldn't hear a word of it. Called me a thief…"` → `"All right. I'll get the cup out of his chest."` → `"You keep house for the gravedigger? Paul Schmidt…"` → `"He keeps a key to that chest. Get it for me and …"` → `"Here. The parish chalice, out of Paul Schmidt's …"` → `"All right. Give me the cup; I'll take it back to…"`
- **`helper_door`** (Bribe Helper to Unlock Door (`helper_door`)) *(Requires: 20 groschen)*: `"Who took it, then?"` → `"Why can't you confront him yourself?"` → `"Why do you think Paul Schmidt took it?"` → `"What proof do you have?"` → `"I'll go to Paul Schmidt and tell him you have pr…"` → `"I've come from Benesh, the bell ringer. He says …"` → `"He has proof, he says, and he's a desperate man.…"` → `"I'll leave you to it."` → `"He wouldn't hear a word of it. Called me a thief…"` → `"All right. I'll get the cup out of his chest."` → `"You keep house for the gravedigger? Paul Schmidt…"` → `"I need a few minutes in his room while he's at t…"` → `"Here. The parish chalice, out of Paul Schmidt's …"` → `"All right. Give me the cup; I'll take it back to…"`
- **`helper_threat`** (Intimidate Helper for Access (`helper_threat`)) *(Requires: High Coerce)*: `"Who took it, then?"` → `"Why can't you confront him yourself?"` → `"Why do you think Paul Schmidt took it?"` → `"What proof do you have?"` → `"I'll go to Paul Schmidt and tell him you have pr…"` → `"I've come from Benesh, the bell ringer. He says …"` → `"He has proof, he says, and he's a desperate man.…"` → `"I'll leave you to it."` → `"He wouldn't hear a word of it. Called me a thief…"` → `"All right. I'll get the cup out of his chest."` → `"You keep house for the gravedigger? Paul Schmidt…"` → `"Here's how it is. I'm going into that house this…"` → `"Here. The parish chalice, out of Paul Schmidt's …"` → `"All right. Give me the cup; I'll take it back to…"`
- **`stolen_lockpick`** (Direct Stealth Lockpick (Skip Helper)) *(Requires: Lockpick in inventory)*: `"Who took it, then?"` → `"Why can't you confront him yourself?"` → `"Why do you think Paul Schmidt took it?"` → `"What proof do you have?"` → `"I'll go to Paul Schmidt and tell him you have pr…"` → `"I've come from Benesh, the bell ringer. He says …"` → `"He has proof, he says, and he's a desperate man.…"` → `"I'll leave you to it."` → `"Here. The parish chalice, out of Paul Schmidt's …"` → `"All right. Give me the cup; I'll take it back to…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Who took it, then?"` → `"Why can't you confront him yourself?"` → `"Why do you think Paul Schmidt took it?"` → `"What proof do you have?"` → `"I'll go to Paul Schmidt and tell him you have pr…"` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 979c4fccd41b
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 979c4fccd41b --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 979c4fccd41b --all-paths
```

