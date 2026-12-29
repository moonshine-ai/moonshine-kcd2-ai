# Fool's Gold (`621cf494218c`) — Score: **56.8 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bitter Bread* (`four-copper-groschen`) | **Kind**: `travel` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `5` (`9/12` scripted sequences covered)
- **Follows**: `98521309fed1` (on `truth|lied`)

## 1. Executive Summary & Scorecard

**Summary:** The third and final scene of the 'Bitter Bread' chain suffers from severe physical world-sync issues and a mechanically weak premise. As an engine adaptation, turning the source story's act of handing over physical evidence to authorities into a passive `travel` quest (where Henry just walks over to look at the culprit) feels anticlimactic. Compounding this, both cast members have entirely broken routines (the gate guard never leaves the pub, and the town miner works at a distant farm). The dialogue and epistemic branching itself is mostly solid, though some bio clean-up is required.

**Player Experience:** The player is asked by a gate guard to go gauge the demeanour of Kvyetoslav, whom Henry already extracted a counterfeiting confession from in the previous quest. The player literally walks to a bench, looks at Kvyetoslav, and walks back to report his smugness (or lie) in exchange for a rumour. Because the NPCs are likely spawning in completely incorrect locations due to broken daily schedules, finding them may be frustrating or immersion-breaking.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **21.7** | 30.0 |
| Character Voice & 1403 Period Craft | **18.4** | 25.0 |
| Fun, Human Stakes & Player Agency | **6.3** | 20.0 |
| **Overall Quality Score** | **56.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The plot causality holds, but the mechanics (a travel quest just to confirm a demeanour) make it feel hollow, given Henry already holds the confession from the previous quest. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | The dialogue paths maintain epistemic hygiene well, but Kvyetoslav's 'endres_mint' topic acts as a spoiler/repeater that breaks continuity if asked after the confrontation. |
| **Voice & Journal Fluency** | **4 / 5** | The dialogue is well-written and authentic to Henry's practical voice, though some raw bio sheets are awkwardly truncated with ellipses. |
| **1403 Bohemia & Bible Fit** | **3 / 5** | Authentic setting and mint references, but the severely broken NPC schedules (a guard who never guards, a miner at a distant farm) damage world immersion. |
| **Fun, Stakes & Agency** | **2 / 5** | The core gameplay loop of this scene is just walking to a bench, looking at a stationary NPC, and walking back. It lacks agency or stakes compared to the source story. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Bitter Bread*) | **`PARTIAL_DRIFT`** | The original story had Henry physically carrying the false coppers to the mint-master's men to ruin the coiner. Converting this into a passive visual-check `travel` quest for a gate guard loses the moral weight of turning over evidence and ends the chain on a whimper. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The context of counterfeit copper groschen in Kuttenberg and references to the Italian Court mint align perfectly with the historical counterfeiting panics and the Consistory acts. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `deliver` of a custom "copper groschen" item followed by a `retrieve` of money; the coiner's bribe is the holder menu's money transfer run the other way. The report-to-authority branch is offscreen: a faction reputation change and a journal line. Kuttenberg only.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Consistory acts 1373–1379 (#2964)** (*Direct Bohemian Archival Record*, 1379 · Bohemia / Moravia): A debtor pays off his debt, but four of the groschen he hands over turn out to be copper.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 252 [Record #2964]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1102?lpage=252) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1102/268.jpg)
  - *Primary Excerpt (trans.):* "(In the year 79, on the last day of the month of June he paid the whole, but four groschen were of copper.)"
- **Corrector of the clergy 1407–10 (#3517)** (*Direct Bohemian Archival Record*, 1408 · Německý Brod / Uherský Brod (Broda Theotincali / Ungaricali)): Blasius de Broda Theotunicali confessed to counterfeiting groschen coins, stating he began six years ago but only worked at it for about a year and a half or less.
  - *Citation:* Adámek, Jan, Archiv český XLIII. Acta correctoris cleri civitatis et diocesis Pragensis annis 1407-1410 comparata (2018), p. 180 [Record #3517]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1323?lpage=180) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1323/220.jpg)
  - *Primary Excerpt (trans.):* "whom he interrogated the same, from how many years he began to work the money of groschen. He responded, that from six years, but only for a middle other year or less he worked the same."
- **Kutná Hora Mining, Minting & Parish Institutions in the Long 14th Century** (*Primary Period Work / Event*, 14th–early 15th c. · Kutná Hora & Sedlec Abbey): Documents the historical tensions around Wenceslaus IV's weakening Prague groschen, Italian Court coiners, Czech hewers vs. German foremen, and Sedlec Abbey's parish/burial monopoly.
  - *Citation:* Sociální studia, 'Město a společnost: Kutná Hora v dlouhém 14. století' (Masaryk University); Wenceslas II, Ius regale montanorum (c. 1300). — [Primary Edition](https://journals.muni.cz/socialni_studia/article/download/5542/4640)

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
            <h3>Consistory acts 1373–1379 (#2964)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1379 · Bohemia / Moravia</p>
          <p>A debtor pays off his debt, but four of the groschen he hands over turn out to be copper.</p>
          <blockquote class="source-quote">&ldquo;(In the year 79, on the last day of the month of June he paid the whole, but four groschen were of copper.)&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 252 [Record #2964].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1102?lpage=252" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1102/268.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Corrector of the clergy 1407–10 (#3517)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1408 · Německý Brod / Uherský Brod (Broda Theotincali / Ungaricali)</p>
          <p>Blasius de Broda Theotunicali confessed to counterfeiting groschen coins, stating he began six years ago but only worked at it for about a year and a half or less.</p>
          <blockquote class="source-quote">&ldquo;whom he interrogated the same, from how many years he began to work the money of groschen. He responded, that from six years, but only for a middle other year or less he worked the same.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Adámek, Jan, Archiv český XLIII. Acta correctoris cleri civitatis et diocesis Pragensis annis 1407-1410 comparata (2018), p. 180 [Record #3517].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1323?lpage=180" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1323/220.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Kutná Hora Mining, Minting &amp; Parish Institutions in the Long 14th Century</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">14th–early 15th c. · Kutná Hora &amp; Sedlec Abbey</p>
          <p>Documents the historical tensions around Wenceslaus IV&#x27;s weakening Prague groschen, Italian Court coiners, Czech hewers vs. German foremen, and Sedlec Abbey&#x27;s parish/burial monopoly.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Sociální studia, &#x27;Město a společnost: Kutná Hora v dlouhém 14. století&#x27; (Masaryk University); Wenceslas II, Ius regale montanorum (c. 1300).</span>
            <span class="source-links"><a href="https://journals.muni.cz/socialni_studia/article/download/5542/4640" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Both NPCs suffer from severe routine clashes with their stated bios and quest roles, essentially placing them in the wrong locations entirely. Several long_bio fields also contain raw text truncations.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Claus (`kkut_man_275`) | guard | armed (~409g): armour: Noble quilted trousers; clothes: Coat of arms surcoat; bareheaded; weapons: Duelling longsword (longsword) | **`RECAST_NPC`** | Bio claims he stands watch at the Kourim gate, but his KCD2 routine is 24/7 dicing and drinking indoors at Hub houses. Also has a truncated long_bio. |
| **target** | Kvyetoslav the Great (`kkut_extras_man_132`) | varlet *(routine: miner)* | labourer (~218g): headwear: Felt hat; weapons: Work axe (axe) | **`RECAST_NPC`** | Bio claims he works as a miner at the North houses in Kuttenberg, but his routine sets him loitering and farming at 'chmelna parcel01' far away. Also has a truncated long_bio. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L03** (engagement) at `npc_quest_lines.kind` (kind=travel): The quest is an extremely passive `travel` quest where Henry just walks to a bench, looks at a guy, and walks back. Given that Henry already has a confession, a simple visual check feels like a weak capstone to a 3-part chain.
  - **Option 1:** Change the quest to an `ask` where Henry must actively provoke Kvyetoslav to test his nerve on behalf of the watch.
  - **Option 2:** Add an option in the opener for Henry to immediately report the confession without having to do the visual check walk first.
  - **Option 3:** Keep as `travel` but have Kvyetoslav physically meeting an unknown contact (a mint worker) at the location, giving Henry something actual to spy on.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[BLOCKER] L01** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[giver:kkut_man_275]` (giver:kkut_man_275): Claus's routine is 24/7 dicing and drinking indoors at Hub houses. He is supposed to be a watchman standing guard at the Kourim gate.
  - *Recast / Bio Action:* "Recast Claus to a proper guard soul like extraGuards_kutnaHora_soldiers_guards_1 (Thomas) or extraGuards_kutnaHora_soldiers_guards_2 (John) who actually stand watch."
- **[BLOCKER] L02** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_extras_man_132]` (target:kkut_extras_man_132): Kvyetoslav's routine sets him loitering and farming at 'chmelna parcel01', far away from Kuttenberg's North houses where he is supposed to work as a miner.
  - *Recast / Bio Action:* "Recast Kvyetoslav to a Kuttenberg miner/varlet soul like kkut_man_27 (John) or kkut_man_42 (Benjamin) who operate within the town."
- **[MAJOR] L04** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[target:endres_mint].text` (npc_knowledge[target:endres_mint]): The knowledge topic unlocks AFTER the predecessor quest, yet Kvyetoslav repeats his initial bribe offer ('I'll pay you twenty good silver groschen') even though the confrontation already happened.
  - *Proposed Bio Update:* "Keep your voice down! Endres from the mint gets me the blanks, and I already told you everything. Just leave me be before the guards notice us."
- **[POLISH] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[giver].long_bio` (npc_person[giver].long_bio): The text is cut off with raw ellipses: 'He has hidden ... the ground before he answers'
  - *Proposed Bio Update:* "Claus stands the watch at the Kourim gate of Kuttenberg from the hour the morning bell rings until the dusk horn sounds. He takes his post on the cobblestones, checking the carts that come in from the countryside and collecting the tolls owed to the town. At midday, he takes his meal at the guardhouse table, eating whatever the young guards like Andrew and Christopher have fetched from the market. When his shift ends, he returns to his cot in the guardhouse barracks, surrounded by the snoring of Erhard, Fritz, and the others. He rarely goes to the taverns unless ordered to break up a brawl, preferring the quiet of the watchroom. Ten years ago, in the year of our Lord thirteen hundred and ninety-three, a riot broke out in the square over the price of grain. Claus was in the thick of it when a mercenary brought the haft of a mace down on his hand. The bones shattered and knit back together crooked. Today, his grip is weak, and his fingers are stiff and aching. He spits on the ground before he answers a question, taking his time to size up the man asking it. He is a tired man, worn down by the long hours and the drunken miners he has to corral. He is fiercely vain about his uniform and the authority it brings, and he is frightened of nothing more than the day he can no longer hold a weapon tight enough to defend it."
- **[POLISH] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[target].long_bio` (npc_person[target].long_bio): The text is cut off with raw ellipses: 'His wealth is a lie built on copper ... him nervous.'
  - *Proposed Bio Update:* "Kvyetoslav the Great wakes at first light in the crowded sleeping quarters of the North houses, already talking. He boasts about the dreams he had and the ale he drank before pulling on his heavy boots. By the time the sun clears the horizon, he is deep in the dark seams, working as a hewer alongside Jan the Hare. Kvyetoslav is a strong man and he strikes the rock hard, but he spends half his shift complaining that the German masters are cheating him out of his true worth. At midday, he eats whatever meat he bought the night before, waving it around so the other miners can see he does not live on hard bread alone. When the shift ends at dusk, he does not go to the barracks to rest. He heads straight for the Hole in the Wall, his purse heavy with coin, ready to buy a round and hold court. He sleeps wherever he falls, usually back at the North houses, snoring loudly enough to wake the dead. His wealth is a lie built on copper, which makes him nervous. He jangles the coins in his pouch constantly when he speaks, a nervous habit he disguises as boasting. He calls everyone friend, laughs too loud, and speaks in a booming voice. He is vain about his strength and his supposed wealth, but he is desperately frightened of the rope. He will never admit that he is just a common thief playing a dangerous game with the King's money."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Claus"]) --> Offer["Offer (travel)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Kvyetoslav the Great"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Functionally sound. Henry volunteering the confession makes sense narratively. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Minimal exposition works cleanly. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Claus sharing the Endres rumour here is backed by his ungated opinion that Kvyetoslav boasts about a mint contact, so it is epistemically safe. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | A good option for players wishing to protect Kvyetoslav. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Claus | `kkut_man_275` | Kuttenberg | `(2982.0, 829.0, 0.0)` | `#player:SetWorldPos({x=2982.0, y=829.0, z=0.0})` |
| **target** | Kvyetoslav the Great | `kkut_extras_man_132` | Kuttenberg | `(3100.0, 436.0, 0.0)` | `#player:SetWorldPos({x=3100.0, y=436.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Claus):** *"Ay! You there. Hold a moment, I need a word."*
2. **Pick Choice:** `"You wanted a word with me?"` → **Henry:** *"You wanted a word with me?"*
3. **Claus:** *"False coppers turned up at the gate, and I hear you've been asking after Kvyetoslav the Great. My uniform scatters them, so go see how he carries himself now. Bring me word, and I'll trade you what the watch knows."*
4. **Pick Choice:** `"Why do you suspect this Kvyetoslav?"` → **Henry:** *"Why do you suspect this Kvyetoslav?"*
5. **Claus:** *"He's a common hewer, yet he spends at the tavern like a bishop. A man working the deep seams doesn't come by that much silver honestly."*
6. **Pick Choice:** `"I can go take a look at him."` → **Henry:** *"I can go take a look at him."*
7. **Claus:** *"Good. Walk east from the gatehouse here, past the market. It's just a short walk to the bathhouse on the edge of town. He'll be digging or loitering somewhere around there."*
8. **HUD Objective:** `See how Kvyetoslav carries himself.`
9. **Journal Entry:** *"Claus asked me to go to the North houses and watch Kvyetoslav the Great. He reckons the miner spends too freely, and he'll trade what the watch knows for the news."*
10. **World Action:** Walk within sight of Kvyetoslav the Great (arrogant).
11. **Journal Entry:** *"I found Kvyetoslav at the North houses. He looked as smug as a king, entirely unbothered by his work or the trouble around him."*
12. **Opening Greeting (Claus):** *"Have you taken a look at Kvyetoslav the Great yet? The watch needs to know how he's carrying himself down at the North houses."*
13. **Pick Choice:** `"He's washing copper blanks from the mint, but he's unbothered. I saw him working and looking as smug as a lord."` → **Henry:** *"He's washing copper blanks from the mint, but he's unbothered. I saw him working and looking as smug as a lord."*
14. **Claus:** *"Washing blanks? Just as I thought. Here is what I promised: the worker he meets at the mint, Endres, is a coward who folds at the first threat."*
15. **Journal Entry:** *"I went back to the Kourim gate and told Claus that Kvyetoslav was washing blanks and acting as arrogant as ever. In return, he told me a weakness of the mint worker involved."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You wanted a word with me?"` → `"I can go take a look at him."` → `"He's washing copper blanks from the mint, but he…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You wanted a word with me?"` → `"Why do you suspect this Kvyetoslav?"` → `"I can go take a look at him."` → `"He looked terrified. Jumping at every noise and …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You wanted a word with me?"` → `"Why do you suspect this Kvyetoslav?"` → `"I can go take a look at him."` → `"I saw him, but what he was doing is my own busin…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You wanted a word with me?"` → `"Why do you suspect this Kvyetoslav?"` → `"I can go take a look at him."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 621cf494218c
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 621cf494218c --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 621cf494218c --all-paths
```

