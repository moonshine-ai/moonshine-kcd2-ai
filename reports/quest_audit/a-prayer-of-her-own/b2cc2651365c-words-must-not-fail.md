# Words Must Not Fail (`b2cc2651365c`) — Score: **48.7 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Words Must Not Fail* (`a-prayer-of-her-own`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `6` (`15/45` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The dialogue is exquisitely written and perfectly captures the dry, grounded KCD tone, but the Skald branch wiring is profoundly broken. The dictation minigame choices and Father Ernest's reading responses are completely mismatched, and the hand-in dialogue forces Henry to report success to Christine even when the priest burns or confiscates the letter, leading to massive epistemic contradictions.

**Player Experience:** The player is drawn in by a fantastic hook and an engaging, high-stakes dictation minigame. However, they will be hopelessly confused when their violent embellishments cause the priest to read a peaceful prayer out loud, or when Henry inexplicably tells Christine the priest 'loved the prayer' immediately after the player watched him burn it in disgust.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **16.2** | 20.0 |
| **Overall Quality Score** | **48.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The branching logic is fundamentally scrambled. Henry's exact dictation choices trigger the priest reading an embellished version, while his violently embellished choices trigger the priest reading a softened version. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Massive epistemic bleeding at hand-in. Henry's dialogue reports a successful delivery ('He said he'll say it at the altar') across all branches, even when the priest burned the letter or kept it as proof of blasphemy. The journals then falsely claim Henry told Christine the truth. |
| **Voice & Journal Fluency** | **5 / 5** | Exceptional period voice. Christine's icy, restrained hatred is vivid, Father Ernest's exasperation is palpable, and Henry's dictation cadence is spot-on. The giver-dead log is perfect gallows humor. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Adheres strictly to the bible. Excellent use of a mundane item (ink and seal) for a real human stake. No modernisms, no moralizing, and the stakes remain grounded and personal. |
| **Fun, Stakes & Agency** | **4 / 5** | The premise is highly compelling and the dictation minigame is a great mechanic, but the broken logic heavily detracts from the agency the player thinks they are exercising. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Words Must Not Fail*) | **`SYMPATHETIC`** | The interactive dictation perfectly adapts the consistory act of a woman inventing a prayer into an engaging gameplay mechanic. It captures the emotional core of the historical record while adapting the scope seamlessly for the engine. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Flawless historical integration. The references to Nicopolis (7 years prior), archidiaconal visitations, the mechanics of quill and wax, and period-accurate anti-Ottoman sentiment are all executed perfectly. |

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

## 2. Actionable Issues

### A. Requires Human Input (`4` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.Skald Branch Logic` (npc_quest_lines.embellish_1): The dictation minigame choices and Father Ernest's reading responses are fundamentally miswired. In Path 3, Henry proposes wildly violent embellishments ('worms take Captain Michael'), but Ernest reads a softened, pious version and burns it. In Path 4, Henry writes the exact dictation, but Ernest reads the hyper-violent embellished version.
  - **Option 1:** Correct the Skald graph so Henry's `embellish` choices route to Ernest's `read_over` lines, and Henry's exact `write` choices route to Ernest's exact reading.
  - **Option 2:** Write new `soften` dialogue choices for Henry to replace `embellish`, which would logically route to Ernest's `read_soft` lines.
- **[BLOCKER] L02** (epistemic) at `npc_quest_lines.Skald Branch Logic` (npc_quest_lines.told): The hand-in dialogue is statically reused across all delivery paths, causing massive epistemic bleeding. In Paths 3 and 4, Ernest either burns the prayer or confiscates it as blasphemy, but Henry inexplicably reports 'He said he'll say it at the altar, and that he's surprised at you.' The journals then contradict this dialogue, claiming Henry told Christine the truth.
  - **Option 1:** Create distinct hand-in branches (`told_mocked`, `told_cursed`) so Henry accurately reports Ernest burning or confiscating the letter, with matching reactions from Christine.
  - **Option 2:** Rewrite the mocked/cursed journal logs to reflect that Henry lied to Christine to spare her feelings or get his reward, deliberately reusing the canonical `told` node as a lie.
- **[MAJOR] L03** (source_fidelity) at `npc_quest_lines.verdict_prayer` (npc_quest_lines.verdict_prayer): In Path 1, Ernest reads the exact faithful dictation ('dies screaming in Prague') and accepts it, saying 'she has kept the rest within what God will hear.' This contradicts his bio (he thinks it is blasphemy) and the source adaptation note (the faithful prayer should be confiscated as blasphemy to unlock Part II).
  - **Option 1:** Swap the outcomes so the canonical faithful dictation results in Ernest confiscating the letter (`verdict_cursed`), fulfilling his goal to trap her.
  - **Option 2:** Rewrite Ernest's exact reading lines and `verdict_prayer` so his acceptance makes narrative sense, and wire the confiscation trap to a different player choice.
- **[MAJOR] L04** (narrative_sense) at `npc_quest_lines.read_3_over` (npc_quest_lines.verdict_cursed): When Ernest reads the embellished prayer (`read_over`), he explicitly recognizes it as a scribe's forgery ('Somebody has been enjoying himself', 'This is a scribe making sport'). Yet in his very next line (`verdict_cursed`), he declares he will keep it as proof against Christine to show the archdeacon. If he knows it is forged, it is entirely useless as proof.
  - **Option 1:** Rewrite `read_1/2/3_over` so Ernest genuinely believes Christine dictated these horrors, justifying his use of the letter as proof.
  - **Option 2:** Rewrite `verdict_cursed` so Ernest acknowledges he is deliberately using a forged exaggeration to finally get rid of her, adding a corrupt dimension to his character.

### B. Auto-Fixable by Model Pass (`0` issues)

_None — all prose fields pass mechanical and narrative checks._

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Ernest accepting the exact, faithful prayer contradicts his bio and the quest premise that he intends to use her faithful words as proof of blasphemy. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Clean epistemically (Henry learns of the brother during dictation), but suffers the same narrative contradiction as canonical_full. |
| `dictate_embellish` | Dictation Embellished (Burned as Scribe's Sport) | `mocked` | — | **BROKEN** | Henry proposes hyper-violent additions, but Ernest reads a soft, peaceful prayer. Henry then tells Christine the priest accepted it, while the journal says he told her it was burned. |
| `dictate_curse` | Dictation Cursed (Refused as Blasphemy) | `cursed` | — | **BROKEN** | Henry chooses to write the exact words, but Ernest reads the hyper-violent version. The same broken hand-in logic applies. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Works perfectly. Henry's refusal and Christine's anger are well-stitched. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean abandon state. |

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
27. **Father Ernest:** *"She prays for her brother's soul, and she has kept the rest within what God will hear. That I can carry to the altar. Tell her it will be said. And tell her I am surprised. Three times I have preached against her tongue, and this gives me nothing to show for it."*
28. **Journal Entry:** *"I handed the letter to Father Ernest. Christine will want to hear it."*
29. **Opening Greeting (Christine):** *"Well? Have you seen Father Ernest yet? My prayer is heavy to bear."*
30. **Pick Choice:** `"He read it. He said he'll say it at the altar, and that he's surprised at you."` → **Henry:** *"He read it. He said he'll say it at the altar, and that he's surprised at you."*
31. **Christine:** *"Surprised, was he? My brother is prayed for in God's own house at last. I owe you my thanks, and a straight answer to whatever you want to ask."*
32. **Journal Entry:** *"I put Christine's prayer in Father Ernest's hand. He read it and will say it at the altar. Now I should return to Christine and tell her."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"I can read and write. What is it you need writte…"` → `"I'll help you."` → `"I'll write it as you say it."` → `"Go on. I'm putting it down as you give it."` → `"Every word, as you say it."` → `"I have a letter for you. From Christine, the hou…"` → `"He read it. He said he'll say it at the altar, a…"`
- **`dictate_embellish`** (Dictation Embellished (Burned as Scribe's Sport)): `"I can read and write. What is it you need writte…"` → `"Why does the priest want it in writing?"` → `"I'll help you."` → `"Let me give it weight. Matthew, the bravest man …"` → `"I could make it stronger. That God open the eart…"` → `"If you want him to feel it: the worms take Capta…"` → `"I have a letter for you. From Christine, the hou…"` → `"He read it. He said he'll say it at the altar, a…"`
- **`dictate_curse`** (Dictation Cursed (Refused as Blasphemy)): `"I can read and write. What is it you need writte…"` → `"Why does the priest want it in writing?"` → `"I'll help you."` → `"I'll write it as you say it."` → `"Go on. I'm putting it down as you give it."` → `"Every word, as you say it."` → `"I have a letter for you. From Christine, the hou…"` → `"He read it. He said he'll say it at the altar, a…"`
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

