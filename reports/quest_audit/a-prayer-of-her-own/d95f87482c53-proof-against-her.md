# Proof Against Her (`d95f87482c53`) — Score: **68.7 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Words Must Not Fail* (`a-prayer-of-her-own`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `4` (`17/41` scripted sequences covered)
- **Follows**: `b2cc2651365c` (on `cursed`)

## 1. Executive Summary & Scorecard

**Summary:** A superb, highly authentic Part II quest that perfectly captures the tone and historical grounding of KCD2. The bedside confrontation and the choice between blackmail and denunciation are compelling. However, there are a few mechanical and bio issues: Father Ernest's daily routine places him at a grave robber's house instead of the church, the blackmail branch promises 120 groschen but rewards none, and a duplicate line causes Henry to repeat his bedside greeting twice.

**Player Experience:** Players will enjoy the stealth tailing sequence and the tense bedside confrontation. The dialogue is sharp and the stakes feel deeply personal. The resolution options (blackmail for coin and a free mass, or denouncing the priest) offer satisfying moral latitude. The lack of actual groschen payout on the blackmail branch and the repeated greeting line will cause minor immersion breaks if not fixed.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **17.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.7** | 20.0 |
| **Overall Quality Score** | **68.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong plot causality and excellent use of offscreen consequences, but the missing groschen reward on the blackmail branch undermines the economic plausibility. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Generally good, but the exact same line is used for Henry's stealth aside and his bedside greeting, causing a jarring repetition. |
| **Voice & Journal Fluency** | **5 / 5** | Exceptional voice work. Christine's quiet fury and Father Ernest's weary arrogance are perfectly captured. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Deeply grounded in period reality, though Christine's use of 'at nine' is a minor anachronism for time-telling. |
| **Fun, Stakes & Agency** | **5 / 5** | High stakes, great tension, and a deeply satisfying conclusion with meaningful player agency. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Words Must Not Fail*) | **`SYMPATHETIC`** | The quest brilliantly adapts the historical records of Kaczka's prayer and the bell-ringer's testimony about a priest's concubine into a cohesive, dramatic narrative. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Flawless integration of 14th-century Bohemian parish dynamics, the trauma of Nicopolis, and archidiaconal visitations. |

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

Minor mismatches in bios: Father Ernest's long_bio names the wrong house owner, Matilda's long_bio is missing a word, and Christine's card has a structural issue. Father Ernest's daily routine also contradicts his quest role.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Christine (`kkut_woman_223`) | housekeeper | villager_or_trade (~98g): clothes: Festive dress; headwear: Work headscarf | **`UPDATE_BIO`** | Card structure needs fixing to pass runtime checks, and it should reflect that Henry already wrote the prayer. |
| **target** | Father Ernest (`kkut_additive_man_138`) | priest | clergy (~433g): headwear: Cleric's hood; weapons: Dagger (dagger) | **`UPDATE_BIO`** | long_bio names Klaus Eichner instead of Nicholas von Marsh. Daily routine needs a human fix to place him at the church. |
| **witness** | Matilda (`kkut_woman_218`) | housekeeper | villager_or_trade (~150g): clothes: Festive dress; headwear: Embroidered bonnet | **`UPDATE_BIO`** | Missing word in long_bio. |

## 2. Actionable Issues

### A. Requires Human Input (`5` issues)

- **[MAJOR] L01** (reward_world) at `npc_quest_lines.reward_groschen` (reward_groschen): Henry successfully blackmails Father Ernest for 120 groschen in dialogue, but `reward_groschen` is 0, so the player receives no money.
  - **Option 1:** Set `reward_groschen=120`.
  - **Option 2:** Add a `Moonshine.PayMoney` event to the blackmail branch if custom engine handling is preferred.
- **[MAJOR] L02** (epistemic) at `npc_quest_lines.wake` (npc_quest_lines.wake): The quest uses the exact same `npc_quest_lines.wake` line for Henry's stealth aside (mumbling to himself) and his immediate bedside greeting, causing him to say the exact same sentence twice in a row.
  - **Option 1:** Remove the stealth aside trigger entirely.
  - **Option 2:** Create a separate `npc_quest_lines.wake_aside` with different text like 'That's him... and he's not alone.'
- **[MAJOR] L03** (npc_bio) at `npc_quest_lines.npc_routine` (npc_routine): Father Ernest's daily schedule has him loitering at the grave robber's house (`maliruvLek_vykradaciHrobuHome`) all day instead of the parish church, contradicting Christine's dialogue.
  - **Option 1:** Change Ernest's routine to loiter at the Kuttenberg parish church.
  - **Option 2:** Recast Ernest to a priest who already has a parish church routine.
- **[MINOR] L05** (reward_world) at `npc_quest_lines.npc_routine` (npc_quest_lines.routine_day): Quest giver Christine spends the day in trespass zones (private), which will hide her quest marker and make her inaccessible without trespassing.
  - **Option 1:** Adjust Christine's routine to include public areas during the day.
  - **Option 2:** Move her quest start location to a public space.
- **[MINOR] M01** (reward_world) **`[DECIDED]`** at `npc_quest_lines.routine_day`: Quest giver spends daytime inside a private/trespass zone (`giver kkut_woman_223 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker.
  - **Option 1:** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.
  - **Option 2:** Add an outdoor `hail` bark + `welcome=1` household trespass exemption.
  - *Reviewer Decision Note:* "This is an erroneous finding. The mod already forces her to be outdoors at a sweeping spot."

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] B01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_woman_223].card` (npc_person[kkut_woman_223].card): Christine (`giver`, `kkut_woman_223`) has non-soft `npc_person.issues` (`card leaves the letter to its second half (soft (soft; mended by quest_audit); mended by quest_audit) (soft; mended by quest_audit)`), causing `PersonaDb::written_is_sound` in `moonshine_app` to withhold their freeform persona `card` at runtime. — Christine's card has a structural issue preventing it from loading at runtime, and it incorrectly states she needs a literate man to write the prayer (which Henry already did in Part I).
  - *Current:* "You are Christine, housekeeper at Platnerska. You desperately need a literate man to retrieve a vengeful prayer you wrote against Captain Michael from Father Ernest. You have nothing to pay with but thanks, and after it is done you answer whatever Henry asks straight. You speak slowly and deliberately, never raising your voice."
  - *Proposed Bio Update:* "You are Christine, the housekeeper at Platnerska. You speak slowly and deliberately, never raising your voice. You desperately need Henry to retrieve the vengeful prayer he wrote down for you against Captain Michael from Father Ernest. You have nothing to pay with but thanks, and after it is done you answer whatever Henry asks straight."
- **[MINOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_138].long_bio` (npc_person[kkut_additive_man_138].long_bio): Ernest's bio claims he sneaks to 'merchant Klaus Eichner's house', but Matilda's bio establishes it is 'Lord Nicholas von Marsh's house'.
  - *Proposed Bio Update:* "Father Ernest rises well before the sun to mumble through the morning office, though his mind is usually on the state of his larder rather than his prayers. By the time the bells ring for prime, he is dressed and walking the short distance to the parish church in Kuttenberg. His mornings are spent in the cold nave, hearing the petty sins of the townsfolk, a duty he treats with the weary patience of a merchant tallying small coin. At midday, he takes a heavy meal at his own table, washed down with a respectable wine paid for by the parish tithes. The afternoon is reserved for parish administration: reviewing accounts, bullying the sexton over wasted altar candles, and occasionally visiting the sick if they are prominent enough to warrant his personal attention. At dusk, he retreats to his comfortable quarters, says compline with more haste than reverence, and reads by candlelight from a fine calf-bound breviary before letting himself out by the back way to Lord Nicholas von Marsh's house, where Matilda awaits. He speaks in a bored, measured tone, drawing out his vowels as if every word costs him effort. His favourite gesture is to steep his hands and tap his index fingers against his lips while listening to complaints. He is vain about his practical nature, seeing himself as the only sensible priest in Kuttenberg, but he is secretly frightened of being exposed to the bishop for his irregular handling of the parish finances."
- **[MINOR] L07** (bible_period) `[fix:QUEST_TEXT]` at `npc_quest_lines.fast_travel_reply` (npc_quest_lines.fast_travel_reply): Christine says 'He leaves at nine', using an hour instead of a day-part or bell.
  - *Proposed Rewrite:* "I will see you to the church. He leaves just after compline, regular as the bell. Keep well back. He knows this town in the dark better than you do."
- **[POLISH] L08** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_woman_218].long_bio` (npc_person[kkut_woman_218].long_bio): Matilda's long_bio is missing a word: 'has a steady ... than her twenty years'.
  - *Proposed Bio Update:* "Matilda wakes at first light in the small chamber above the kitchens at Radnicni cp. 8. She dresses carefully, smoothing her apron to copy the severe posture of the high-born ladies she used to see in the upper town. She ties the heavy iron keys to her belt, letting them clink against her thigh as she walks down the stone stairs. She inspects the hearth that Grete has lit, running a finger over the mantle. At midday, she takes her slate to the market to argue with bakers over the price of flour, returning to check the larder. At dusk, she locks the heavy oak doors, counts the stores, and sleeps alone in her room, listening to the draughts in the empty halls. The grand stone house belongs to a Prague merchant who fled when the troubles began. It is kept in trust by the young nobleman Nicholas von Marsh. He needed someone to keep the hearth swept and the linens washed for his visits to Kuttenberg. He gave the position to Matilda because she speaks politely and has a steadier head than her twenty years. She mimics the measured cadence of wealthy wives, though she often falters when flustered. She taps her iron keys against her thigh when nervous. She is vain about her ability to read the slate, treating it as proof of her station. Her greatest fear is being turned out onto the street by Lord Nicholas, losing the iron keys and the only standing she has ever known."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Christine"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Rebuff["Father Ernest Refuses"]
    Rebuff --> NightFollow["Night Follow & Bedside"] --> TurnIn["Return to Giver"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Missing groschen reward and duplicate aside/greet line. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Missing groschen reward and duplicate aside/greet line. |
| `bedside_denounce` | Denounce Holder Instead of Blackmailing (`denounce`) | `denounced` | — | **PASS** | Works perfectly. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Christine | `kkut_woman_223` | Kuttenberg | `(3218.0, 805.0, 0.0)` | `#player:SetWorldPos({x=3218.0, y=805.0, z=0.0})` |
| **target** | Father Ernest | `kkut_additive_man_138` | Kuttenberg | `(3102.4, 961.1, 63.3)` | `#player:SetWorldPos({x=3102.4, y=961.1, z=63.3})` |
| **witness** | Matilda | `kkut_woman_218` | Kuttenberg | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Christine):** *"Over here, Henry. I need a word with you about that paper."*
2. **Pick Choice:** `"Has Father Ernest done anything with that paper?"` → **Henry:** *"Has Father Ernest done anything with that paper?"*
3. **Christine:** *"He means to use it. He will lay it before the archdeacon at the visitation and have me whipped through the parish for a blasphemer, in my own words, in your hand. I need it back. Will you get it back for me?"*
4. **Pick Choice:** `"Why would he give it up to me?"` → **Henry:** *"Why would he give it up to me?"*
5. **Christine:** *"He wouldn't. Not for asking, not for threats, not for money. But a man who hides where he sleeps has something of his own to lose. Find out what, and you'll have him."*
6. **Pick Choice:** `"What if I can't get it back?"` → **Henry:** *"What if I can't get it back?"*
7. **Christine:** *"Then I'll stand before the archdeacon and say what I said before, out loud. But I would sooner not. Please."*
8. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
9. **Christine:** *"He's by the church in the day, the same as before. Where he goes after dark, nobody will say. The sexton's wife swears the parsonage bed is never slept in. Follow him when the street is dark, if you've the stomach for it."*
10. **Pick Choice:** `"Show me the way back to the church, then. I'll wait for him there till dark."` → **Henry:** *"Show me the way back to the church, then. I'll wait for him there till dark."*
11. **Christine:** *"I will see you to the church. He leaves at nine, regular as the bell. Keep well back. He knows this town in the dark better than you do."*
12. **HUD Objective:** `Get Christine's written prayer back from Father Ernest`
13. **Journal Entry:** *"Father Ernest kept Christine's prayer to lay before the archdeacon. He will not hand it over for the asking, so I should find out where he spends his nights."*
14. **Pick Choice:** `"I've come about Christine's prayer. The one I wrote for her. She wants it back."` → **Henry:** *"I've come about Christine's prayer. The one I wrote for her. She wants it back."*
15. **Father Ernest:** *"Does she. It is evidence of blasphemy, in her own words, and it goes before the archdeacon at the visitation. It is not hers to want."*
16. **Pick Choice:** `"She's a grieving woman, not a heretic. Give it back and let it end there."` → **Henry:** *"She's a grieving woman, not a heretic. Give it back and let it end there."*
17. **Father Ernest:** *"Grieving women do not pray for a captain's limbs to rot. You wrote it down for her, which the archdeacon may also like to hear. Good day."*
18. **Pick Choice:** `"Never mind. I'll leave it."` → **Henry:** *"Never mind. I'll leave it."*
19. **Father Ernest:** *"Do. And tell her to look to her soul."*
20. **Journal Entry:** *"Father Ernest would not hear of giving the prayer back. He called it evidence of blasphemy and showed me the door. If he will not be asked, he will have to be made."*
21. **Henry Self-Talk (`SayAside`):** *"There he goes, off home. I had better keep my distance and stay out of his sight."*
22. **Henry Self-Talk (`SayAside`):** *"That is no parsonage he just went into. Give him a while to settle, then I'll go in and see what he is up to."*
23. **Henry Self-Talk (`SayAside`):** *"Father Ernest. Wake up, Father. It is Henry, who brought you Christine's letter. I can see the pair of you from here."*
24. **Opening Greeting (Henry):** *"Father Ernest. Wake up, Father. It is Henry, who brought you Christine's letter. I can see the pair of you from here."*
25. **Opening Greeting (Father Ernest):** *"Who... Christ have mercy. Keep your voice down, you will wake the house. Say nothing. Say nothing yet. What is it you want of me? Name it, and go."*
26. **Pick Choice:** `"The prayer, a proper mass for Matthew for nothing, and a hundred and twenty groschen besides. Or the archdeacon hears."` → **Henry:** *"The prayer, a proper mass for Matthew for nothing, and a hundred and twenty groschen besides. Or the archdeacon hears."*
27. **Father Ernest:** *"You would bleed a priest in his shirt. Very well. The paper is in my coat, there, and the purse under it. Take both and get out. The mass she shall have, on Sunday, and God judge between us."*
28. **Opening Greeting (Christine):** *"Have you got it? Is it back? Tell me he hasn't sent it on already."*
29. **Pick Choice:** `"He'll say a proper mass for Matthew on Sunday, and not a groschen for it. And here. Your prayer, back from him."` → **Henry:** *"He'll say a proper mass for Matthew on Sunday, and not a groschen for it. And here. Your prayer, back from him."*
30. **Christine:** *"Give it here. God forgive me, I'll burn it tonight. And a mass for Matthew, from him, and not a groschen for it? I never thought to hear that. I'll be there Sunday in my good shawl. You've done more for me than anyone in this town. There's bread and a bowl in this kitchen for you whenever you come to the back door."*
31. **Journal Entry:** *"I found Father Ernest in a woman's bed and made him pay for my silence: Christine's prayer, a mass for her brother Matthew at no charge, and a heavy purse. I took the paper to her. Nothing goes before the archdeacon."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Has Father Ernest done anything with that paper?"` → `"I'll help you."` → `"Show me the way back to the church, then. I'll w…"` → `"I've come about Christine's prayer. The one I wr…"` → `"She's a grieving woman, not a heretic. Give it b…"` → `"Never mind. I'll leave it."` → `"The prayer, a proper mass for Matthew for nothin…"` → `"He'll say a proper mass for Matthew on Sunday, a…"`
- **`bedside_denounce`** (Denounce Holder Instead of Blackmailing (`denounce`)): `"Has Father Ernest done anything with that paper?"` → `"Why would he give it up to me?"` → `"What if I can't get it back?"` → `"I'll help you."` → `"Show me the way back to the church, then. I'll w…"` → `"I've come about Christine's prayer. The one I wr…"` → `"She's a grieving woman, not a heretic. Give it b…"` → `"Never mind. I'll leave it."` → `"Keep the paper, Father. I am not here to bargain…"` → `"He still has it. I found him in a woman's bed an…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Has Father Ernest done anything with that paper?"` → `"Why would he give it up to me?"` → `"What if I can't get it back?"` → `"I'll help you."` → `"Show me the way back to the church, then. I'll w…"` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest d95f87482c53
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest d95f87482c53 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest d95f87482c53 --all-paths
```

