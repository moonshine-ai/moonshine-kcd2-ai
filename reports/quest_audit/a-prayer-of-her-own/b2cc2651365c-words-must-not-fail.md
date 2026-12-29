# Words Must Not Fail (`b2cc2651365c`) — Score: **81.3 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Words Must Not Fail* (`a-prayer-of-her-own`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `6` (`21/45` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A wonderfully written quest that leverages the player's agency to shape the narrative through an interactive dictation scene. The voices of Christine and Father Ernest are distinct and period-accurate, and the branching logic handles the consequences of Henry's edits perfectly. However, the journal log for the canonical 'cursed' path contradicts Christine's frantic dialogue and fails to bridge to Part II, and Christine's freeform persona card prematurely leaks her Part II state. Father Ernest's daytime routine also points to the wrong location.

**Player Experience:** Players will be highly engaged by the ability to interject and alter the tone of Christine's prayer, with each choice yielding a unique and satisfying reaction from the priest. The dialogue crackles with authentic bitterness and weary clerical pragmatism. Once the journal and schedule inconsistencies are polished, this will be a standout, highly memorable micro-quest.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **19.1** | 20.0 |
| **Overall Quality Score** | **81.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The branching dictation mechanic is superb, but the 'cursed' journal log completely misreads Christine's panic at the hand-in, undermining the transition to Part II. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Dialogue branching and minimal-expo paths handle knowledge cleanly, but Christine's freeform persona card leaks the twist of the priest confiscating the letter before the player even starts. |
| **Voice & Journal Fluency** | **5 / 5** | Top-tier dialogue. Christine's bitter venom ('Fell. As if he tripped over a stone') and Ernest's weary, measured clerical voice are exceptionally authentic. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Captures the theological nuance of period belief, the trauma of the Nicopolis rout, and the power dynamics of archdeacon visitations perfectly. |
| **Fun, Stakes & Agency** | **5 / 5** | The interactive dictation mechanic gives the player immense, immediate agency, and the payoff reactions from the priest are deeply satisfying. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Words Must Not Fail*) | **`SYMPATHETIC`** | The quest brilliantly adapts the archival record of a laywoman promising a written copy of a homemade prayer, splitting the source story into a two-part arc that builds naturally to the visitation and concubine mechanics. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Flawless integration of the 1396 Battle of Nicopolis trauma, 15th-century archival visitation mechanics, and sharp theological distinctions between prayers for souls and blasphemous curses. |

**Documented Scope / Pacing Adaptations:**
- Expanded into a two-part arc ('Words Must Not Fail' -> 'Proof Against Her'): Part I lets Henry shape three passages of Christine's prayer for her brother lost at Nicopolis; when written faithfully, Father Ernest confiscates it as 'blasphemy', unlocking Part II's dusk tailing to catch Ernest in housekeeper Matilda's bed.
- Engine scope & world-limit design note (`Feasibility`): a `deliver` of a custom document created on accept in one of two versions, the choice made in dialogue before it exists; the priest's reception is in his card. Henry's literacy does the work, which the bible says is unusual and true of him. No shrine or church interaction is needed.

**Primary Historical Sources & Citations** *(Live on `kcd2.moonshine.ai/quests/words-must-not-fail.html`)*:
- **Consistory acts 1373–1379 (#3060)** (*Direct Bohemian Archival Record*, 1378 · Bohemia / Moravia): When asked if she composed her own prayers, Kaczka confesses she made one up and promises to give a written copy of it to the vicars.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 311 [Record #3060]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1102?lpage=311) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1102/327.jpg)
  - *Primary Excerpt (trans.):* "Interrogated whether she had made any prayers from her own head, she answered that she made one prayer, a copy of which she promised to transmit to the lord vicars."
- **Consistory acts 1392–1393 and 1396–1398 (#1684)** (*Direct Bohemian Archival Record*, 1393 · Kutná Hora (Montibus Chuttnis)): A preacher from Kutná Hora is made to swear under threat of imprisonment that he will stop telling fables and apocryphal stories to the people, and that he will neither laugh nor cry during his sermons.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 109 [Record #1684]. — [Primary Edition](https://www.rbmonline.cz/portal/book/461?lpage=109) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/461/127.jpg)
  - *Primary Excerpt (trans.):* "promised that he henceforth will not preach fables (?) or other apocryphal writings to the people, but only the gospel and holy scripture approved by holy fathers, as catholic preachers are accustomed to preach, and promised in sermons neither to laugh nor..."
- **Battle of Nicopolis (25 September 1396) — Froissart & Johann Schiltberger** (*Primary Period Work / Event*, 25 September 1396 · Nicopolis on the Danube): King Sigismund's crusading army — including Bohemian and Hungarian contingents — was routed by Sultan Bayezid I at Nicopolis seven years before KCD2's 1403 setting, leaving Bohemian families mourning brothers and sons whose fate was never recorded.
  - *Citation:* Jean Froissart, Chronicles, Book IV (c. 1400); Johann Schiltberger, Reisebuch / Bondage and Travels (eyewitness crusader captured at Nicopolis in 1396 under King Sigismund), Hakluyt Society (1879). — [Primary Edition](https://en.wikipedia.org/wiki/Battle_of_Nicopolis)
- **Visitation 1379–82 (#817)** (*14th-c. Bohemian Archival Parallel*, late 14th–early 15th c. · Střížkov (Strziezkow)): Archdeacon Pavel of Janovice's visitation protocol (1379–82): a parish bell-ringer testifies that his priest never lets his concubine sleep in the parsonage bed, slipping out instead to visit her in town — the exact real-world pattern behind Part II (*Proof Against Her*). (Archival summary: Wenceslaus the bell-ringer says his priest's concubine, Kunka, was at the parish house yesterday where she bathed and drank before leaving. She often comes to mass on feast days and stays with the priest for lunch, though she has never stayed the night in Wenceslaus's presence, and the priest visits her in Střížkov.)
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 252 [Record #817]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=252) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/254.jpg)
  - *Primary Excerpt (trans.):* "Also he says, that his priest had a concubine Kunka by name, of whom he says, as the vicar, the previous witness above, and says, that yesterday she was in the parish house and was bathing there in the parish house and drinking she left, and he says, that s..."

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
            <h3>Consistory acts 1373–1379 (#3060)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1378 · Bohemia / Moravia</p>
          <p>When asked if she composed her own prayers, Kaczka confesses she made one up and promises to give a written copy of it to the vicars.</p>
          <blockquote class="source-quote">&ldquo;Interrogated whether she had made any prayers from her own head, she answered that she made one prayer, a copy of which she promised to transmit to the lord vicars.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 311 [Record #3060].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1102?lpage=311" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1102/327.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1392–1393 and 1396–1398 (#1684)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1393 · Kutná Hora (Montibus Chuttnis)</p>
          <p>A preacher from Kutná Hora is made to swear under threat of imprisonment that he will stop telling fables and apocryphal stories to the people, and that he will neither laugh nor cry during his sermons.</p>
          <blockquote class="source-quote">&ldquo;promised that he henceforth will not preach fables (?) or other apocryphal writings to the people, but only the gospel and holy scripture approved by holy fathers, as catholic preachers are accustomed to preach, and promised in sermons neither to laugh nor to cry under penalty...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 109 [Record #1684].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/461?lpage=109" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/461/127.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Battle of Nicopolis (25 September 1396) — Froissart &amp; Johann Schiltberger</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">25 September 1396 · Nicopolis on the Danube</p>
          <p>King Sigismund&#x27;s crusading army — including Bohemian and Hungarian contingents — was routed by Sultan Bayezid I at Nicopolis seven years before KCD2&#x27;s 1403 setting, leaving Bohemian families mourning brothers and sons whose fate was never recorded.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Jean Froissart, Chronicles, Book IV (c. 1400); Johann Schiltberger, Reisebuch / Bondage and Travels (eyewitness crusader captured at Nicopolis in 1396 under King Sigismund), Hakluyt Society (1879).</span>
            <span class="source-links"><a href="https://en.wikipedia.org/wiki/Battle_of_Nicopolis" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#817)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Střížkov (Strziezkow)</p>
          <p>Archdeacon Pavel of Janovice&#x27;s visitation protocol (1379–82): a parish bell-ringer testifies that his priest never lets his concubine sleep in the parsonage bed, slipping out instead to visit her in town — the exact real-world pattern behind Part II (*Proof Against Her*). (Archival summary: Wenceslaus the bell-ringer says his priest&#x27;s concubine, Kunka, was at the parish house yesterday where she bathed and drank before leaving. She often comes to mass on feast days and stays with the priest for lunch, though she has never stayed the night in Wenceslaus&#x27;s presence, and the priest visits her in Střížkov.)</p>
          <blockquote class="source-quote">&ldquo;Also he says, that his priest had a concubine Kunka by name, of whom he says, as the vicar, the previous witness above, and says, that yesterday she was in the parish house and was bathing there in the parish house and drinking she left, and he says, that she often comes to ma...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 252 [Record #817].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=252" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/254.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The cast aligns perfectly in voice and persona, but Christine's runtime card contains a spoiler for the follow-up quest, and Father Ernest's daytime world schedule contradicts his directed location.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Christine (`kkut_woman_223`) | housekeeper | villager_or_trade (~98g): clothes: Festive dress; headwear: Work headscarf | **`UPDATE_BIO`** | Her `card` assumes the prayer has already been confiscated, leaking her state for the chained Part II quest. |
| **target** | Father Ernest (`kkut_additive_man_138`) | priest | clergy (~433g): headwear: Cleric's hood; weapons: Dagger (dagger) | **`PASS`** | His bio and dialogue are flawless, though his world schedule requires a human design fix. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L03** (reward_world) at `npc_quest_lines.npc_routine` (npc_routine): Father Ernest's daily schedule has him 'loitering@maliruvLek_vykradaciHrobuHome' during the day instead of the Kuttenberg parish church as Christine's dialogue claims ('You'll find Ernest by the parish church during the day'). Players will be unable to find him at the directed location.
  - **Option 1:** Update Father Ernest's `npc_routine` daytime `loitering` location to a smart object at the Kuttenberg parish church.
  - **Option 2:** If `maliruvLek_vykradaciHrobuHome` is the intended location, rewrite Christine's dialogue to direct Henry there instead of the church.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MAJOR] B01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_woman_223].card` (npc_person[kkut_woman_223].card): Christine (`giver`, `kkut_woman_223`) has non-soft `npc_person.issues` (`card leaves the letter to its second half (soft (soft; mended by quest_audit); mended by quest_audit) (soft; mended by quest_audit)`), causing `PersonaDb::written_is_sound` in `moonshine_app` to withhold their freeform persona `card` at runtime. — Christine's card states she needs Henry to 'retrieve a vengeful prayer you wrote against Captain Michael from Father Ernest', which is a spoiler for Part II. In this quest (Part I), she needs him to write and deliver the prayer, not retrieve it.
  - *Current:* "You are Christine, housekeeper at Platnerska. You desperately need a literate man to retrieve a vengeful prayer you wrote against Captain Michael from Father Ernest. You have nothing to pay with but thanks, and after it is done you answer whatever Henry asks straight. You speak slowly and deliberately, never raising your voice."
  - *Proposed Bio Update:* "You are Christine, housekeeper at Platnerska. You desperately need a literate man to write down a vengeful prayer against Captain Michael and deliver it to Father Ernest. You have nothing to pay with but thanks, and after it is done you answer whatever Henry asks straight. You speak slowly and deliberately, never raising your voice."
- **[MAJOR] L01** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_cursed` (P1.35): The journal claims Christine 'counted it a victory anyway' and gave thanks, but her actual dialogue (P1.31-P1.32) shows her terrified of being whipped by the archdeacon and immediately begging Henry to steal the paper back. The log fails to bridge to the chained quest.
  - *Proposed Rewrite:* "Father Ernest kept the prayer as proof of Christine's blasphemy. When I told her, she was terrified he would have her whipped at the next visitation, and she begged me to get the paper back."
- **[MINOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.log_started` (P1.21): The started journal says 'Christine gave me a written prayer', but the core mechanic of the scene is that she cannot write and Henry explicitly dictates and writes it down for her.
  - *Proposed Rewrite:* "I wrote down a prayer for Christine's dead brother exactly as she asked, and now I have to deliver the parchment to Father Ernest by the parish church."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Christine"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Father Ernest"]
    Target -- "hand" --> TurnIn["Return to Christine"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `cursed` | — | **MINOR_ISSUES** | The completion journal contradicts Christine's dialogue, claiming she viewed the confiscation as a 'victory' when she is actually terrified. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `cursed` | — | **MINOR_ISSUES** | Same journal contradiction as canonical_full. |
| `dictate_soften` | Dictation Softened (Accepted as Pious Prayer) | `truth` | — | **PASS** | A beautifully written path where Henry saves Christine from herself. |
| `dictate_embellish` | Dictation Embellished (Burned as Scribe's Sport) | `mocked` | — | **PASS** | Hilarious and dark, with the priest astutely recognizing a scribe's stylistic overreach. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Strong, logical consequence for refusing delivery after dictation. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Functions correctly as a clean bailout option. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Christine | `kkut_woman_223` | Kuttenberg | `(3218.0, 805.0, 0.0)` | `#player:SetWorldPos({x=3218.0, y=805.0, z=0.0})` |
| **target** | Father Ernest | `kkut_additive_man_138` | Kuttenberg | `(3102.4, 961.1, 63.3)` | `#player:SetWorldPos({x=3102.4, y=961.1, z=63.3})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Walk-Up Hail (Christine):** *"You. You there, with the sword. Do you know your letters?"*
2. **Opening Greeting (Christine):** *"Stop there. I asked if you know your letters, and I will have an answer. There is a thing I need written, and nobody under this roof can do it, nor anybody in this street I would trust with it."*
3. **Pick Choice:** `"I can read and write. What is it you need written?"` → **Henry:** *"I can read and write. What is it you need written?"*
4. **Christine:** *"My master won't have me seen at the church, and I can't leave this house. Take my written prayer to Father Ernest by the parish church. Put it in his hand, and you'll have my thanks and a straight answer to whatever you ask."*
5. **Pick Choice:** `"Why does the priest want it in writing?"` → **Henry:** *"Why does the priest want it in writing?"*
6. **Christine:** *"He thinks I'll give up rather than find someone to write it. He wants to shame me into silence about my brother, but I won't be silenced."*
7. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
8. **Christine:** *"The ink's in the horn and the quill's cut. Write what I say and nothing else, and don't you dare pretty it."*
9. **Christine:** *"Write this. Father Ernest, you demanded my words in ink, and here they are. I pray every night for the soul of my brother Matthew, who was abandoned at Nicopolis by the men who should have stood with him."*
10. **Pick Choice:** `"I'll write it as you say it."` → **Henry:** *"I'll write it as you say it."*
11. **Christine:** *"Good. Every word."*
12. **Christine:** *"And I pray that God strikes down the Turks with a black sickness, every one of them, for what they did to the men they took."*
13. **Pick Choice:** `"Go on. I'm putting it down as you give it."` → **Henry:** *"Go on. I'm putting it down as you give it."*
14. **Christine:** *"Good. Let him read that and tell me it isn't Christian."*
15. **Christine:** *"Furthermore, I pray that Captain Michael, who fled the field and left his men to the slaughter, is visited by a slow and agonizing rot upon his limbs, that he suffers exactly as Matthew suffered, and that he dies screaming in Prague."*
16. **Pick Choice:** `"Every word, as you say it."` → **Henry:** *"Every word, as you say it."*
17. **Christine:** *"Every word. Let the priest choke on it."*
18. **Christine:** *"There. These are my words, and I will not take them back. Sign it Christine of Platnerska, fold it, and put the wax to it. My thumb goes in the seal. Now take it to him, and don't let him send you off with it unread."*
19. **Christine:** *"You'll find Ernest by the parish church during the day. Out this door and towards the market, it's only a short stroll."*
20. **HUD Objective:** `Deliver Christine's letter to Father Ernest.`
21. **Journal Entry:** *"Christine gave me a written prayer for her dead brother and wants it delivered to Father Ernest. He is usually found by the parish church during the day."*
22. **Pick Choice:** `"I have a letter for you. From Christine, the housekeeper at Platnerska."` → **Henry:** *"I have a letter for you. From Christine, the housekeeper at Platnerska."*
23. **Father Ernest:** *"From that woman? Hand it here. Let us see if she has finally put her blasphemies where the archdeacon can read them."*
24. **Father Ernest:** *"For the soul of her brother Matthew, abandoned at Nicopolis. Abandoned. She cannot pray for the dead without accusing the living. But a prayer for a soul is a prayer, and I will say it."*
25. **Father Ernest:** *"A black sickness on the Turks. The heathen she may leave to God's anger. Better Christians than her have asked worse of Him against the Turk, and I will not quarrel over that."*
26. **Father Ernest:** *"And here it is. She asks God to rot a man's limbs and kill him screaming. A Christian man, by name."*
27. **Father Ernest:** *"That is a curse, not a prayer, and a curse put in God's mouth is blasphemy. I will not carry it to the altar. This I keep. The archdeacon comes at the next visitation, and he has heard me on Christine from the pulpit three times and done nothing. He cannot do nothing with this in his hand. Tell her so."*
28. **Journal Entry:** *"I handed the letter to Father Ernest. Christine will want to hear it."*
29. **Opening Greeting (Christine):** *"Well? Have you seen Father Ernest yet? My prayer is heavy to bear."*
30. **Pick Choice:** `"He called it blasphemy, not a prayer. He won't have it at the altar, and he kept the paper."` → **Henry:** *"He called it blasphemy, not a prayer. He won't have it at the altar, and he kept the paper."*
31. **Christine:** *"Blasphemy. He has a word for everything except what was done to my brother. He read it, and he cannot say he didn't. Kept it, you say? What does a priest want with a kept paper."*
32. **Christine:** *"He means to use it. He will lay it before the archdeacon at the visitation and have me whipped through the parish for a blasphemer, in my own words, in your hand. I need it back. Will you get it back for me?"*
33. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
34. **Christine:** *"He's by the church in the day, the same as before. Where he goes after dark, nobody will say. The sexton's wife swears the parsonage bed is never slept in. Follow him when the street is dark, if you've the stomach for it."*
35. **Journal Entry:** *"Father Ernest kept Christine's prayer as proof of blasphemy. I told Christine, who counted it a victory anyway, and she gave me her thanks as promised."*
36. **HUD Objective:** `[Chained Follow-Up Quest `d95f87482c53` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"I can read and write. What is it you need writte…"` → `"I'll help you."` → `"I'll write it as you say it."` → `"Go on. I'm putting it down as you give it."` → `"Every word, as you say it."` → `"I have a letter for you. From Christine, the hou…"` → `"He called it blasphemy, not a prayer. He won't h…"` → `"I'll help you."`
- **`dictate_soften`** (Dictation Softened (Accepted as Pious Prayer)): `"I can read and write. What is it you need writte…"` → `"Why does the priest want it in writing?"` → `"I'll help you."` → `"I'll put it that you pray for Matthew, who fell …"` → `"I could put it that you pray God turns the Turks…"` → `"I could leave Captain Michael to God's judgment.…"` → `"I have a letter for you. From Christine, the hou…"` → `"He read it. He said he'll say it at the altar, a…"`
- **`dictate_embellish`** (Dictation Embellished (Burned as Scribe's Sport)): `"I can read and write. What is it you need writte…"` → `"Why does the priest want it in writing?"` → `"I'll help you."` → `"Let me give it weight. Matthew, the bravest man …"` → `"I could make it stronger. That God open the eart…"` → `"If you want him to feel it: the worms take Capta…"` → `"I have a letter for you. From Christine, the hou…"` → `"He said it wasn't your tongue, that somebody mad…"`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"I can read and write. What is it you need writte…"` → `"Why does the priest want it in writing?"` → `"I'll help you."` → `"I'll write it as you say it."` → `"Go on. I'm putting it down as you give it."` → `"Every word, as you say it."` → `"I'm not carrying that to the priest. I'm done wi…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"I can read and write. What is it you need writte…"` → `"Why does the priest want it in writing?"` → `"I'll help you."` → `"I'll write it as you say it."` → `"Go on. I'm putting it down as you give it."` → `"Every word, as you say it."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest b2cc2651365c
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest b2cc2651365c --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest b2cc2651365c --all-paths
```

