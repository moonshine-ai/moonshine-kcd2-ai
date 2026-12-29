# Bitter Bread (`a5107bcaa496`) — Score: **39.1 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bitter Bread* (`four-copper-groschen`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`13/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest functions mechanically as a basic retrieve errand, but it severely compromises both epistemic hygiene and the authored source story. By entirely excising the Coiner's Man and the chain of counterfeit money, the narrative flattens a compelling investigation into a trivial dispute over a dropped purse. Under the hood, multiple ungated bio lines spoil the mystery before the quest even starts, Henry hallucinates the word 'coiner' in his journal without being told, and the target's KCD2 body is attempting to mine rock inside a blacksmith's shop.

**Player Experience:** The player stumbles upon a baker terrified of the gallows over false coin, which sets a great historical hook. However, the stakes vanish instantly when the target simply hands over the purse after a single weak persuasion line, dropping his demand for an apology. If the player fails persuasion, the dialogue tree loops awkwardly, forcing the characters to repeat their exact introductory greetings and accusations verbatim before trying again. The world texture is solid, but the quest feels overly truncated.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **6.3** | 20.0 |
| **Overall Quality Score** | **39.1** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The plot functions internally, but the primary persuasion resolution is bafflingly weak ('You can't buy bread if you keep it') and completely ignores the character's core grievance of being publicly insulted. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Henry's journal hallucinates the word 'coiner' before meeting Jan, the dialogue loops clumsily on failed persuasion, and four different bio lines spoil the conflict before the quest starts. |
| **Voice & Journal Fluency** | **4 / 5** | The dialogue sounds authentic to the characters' classes ('Sakra! Fine.', 'wage-purse'), and the journals are mostly written in proper KCD2 dry, past-tense style. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent use of historical grounding regarding the gallows for striking false coin in a mint town, and good geographic references (North houses, Kourim gate). |
| **Fun, Stakes & Agency** | **2 / 5** | By cutting the Coiner's Man and the moral choice of taking a bribe to hide the bad coins, the quest becomes a flat fetch errand with an anti-climactic resolution. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Bitter Bread*) | **`UNSYMPATHETIC`** | The implemented quest completely flattens the multi-step counterfeit coin investigation described in the source and design notes (Baker -> Miner -> Coiner's Man) into a generic single-step fetch errand for a purse, excising the historical counterfeiter and the moral dilemma entirely. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The dialogue accurately reflects the extreme peril of striking false coin in Kuttenberg ('means the gallows here'), aligning with the historical reality of the royal mint town, though the quest omits the actual historical counterfeiter found in the primary source. |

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

Both cast members suffer from ungated epistemic leaks in their opinions and knowledge, spoiling the quest's conflict before it begins. Additionally, the target NPC's physical schedule is broken, as he attempts to run a mining animation inside a blacksmith's shop.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Heinz Seiler (`kkut_man_17`) | baker | villager_or_trade (~325g): clothes: Innkeeper's shirt; headwear: Coif, Round cap | **`UPDATE_BIO`** | Ungated epistemic leaks in his opinion of Jan and the 'false_coin' knowledge topic reveal the copper groschen before the quest begins. |
| **target** | Jan the Hare (`kkut_additive_man_317`) | miner | labourer (~107g): clothes: Miner's tunic; headwear: Wanderer's hat | **`RECAST_NPC`** | His daily routine attempts to execute 'mining' inside a blacksmith shop (Shop4), clashing with his bio as a deep-seam hewer. He also has ungated epistemic leaks. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L08** (epistemic) at `npc_quest_lines.Skald Tree Structure` (Path P3 (persuade_fail_fallback)): After a failed persuasion attempt, the dialogue tree loops back to the root, forcing Henry and Jan to repeat their exact initial greeting ('Heinz Seiler sent me...') and refusal ('He threw four coins...') verbatim before Henry can try to threaten.
  - **Option 1:** Make 'threaten' and 'broker' siblings to the 'persuade_no' response so the player can immediately select them after a failure without looping to root.
  - **Option 2:** Add a fallback entry node (e.g., 'About that purse...') so subsequent interactions skip the initial accusation and flow naturally.

### B. Auto-Fixable by Model Pass (`7` issues)

- **[BLOCKER] L02** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_additive_man_317]` (npc_cast[target:kkut_additive_man_317]): Jan the Hare's KCD2 schedule assigns him to perform a 'mining' routine inside a blacksmith's shop (Shop4), which is physically broken and clashes with his bio as a deep-seam hewer. He must be recast to a valid miner soul.
  - *Recast / Bio Action:* "havirskyTurnaj_animchar_22"
- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_text.log_started` (npc_quest_text.log_started): The journal states that Heinz called Jan a 'coiner', but Heinz never mentions this insult during the offer. Henry magically knows it before talking to Jan.
  - *Proposed Rewrite:* "Jan the Hare tried to pay his forty-groschen bread tally with four false coppers. Heinz Seiler threw them back, and Jan stormed off with his green wage-purse. I'm to collect it at the North houses."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_man_17:false_coin].after_quest` (npc_knowledge[kkut_man_17:false_coin].after_quest): Heinz's freeform knowledge about the false coin is UNGATED, leaking the core quest premise to the player before the quest even begins.
  - *Proposed Bio Update:* "a5107bcaa496"
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_man_17->kkut_additive_man_317].text` (npc_opinion[kkut_man_17->kkut_additive_man_317].text): Heinz's freeform opinion of Jan explicitly leaks that Jan 'tried to pay me with copper' before the quest starts.
  - *Proposed Bio Update:* "He buys his bread on tally like the rest of the miners, but with times being what they are, I watch every transaction closely."
- **[MAJOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_317:kvyetoslav_tavern].after_quest` (npc_knowledge[kkut_additive_man_317:kvyetoslav_tavern].after_quest): Jan's freeform knowledge about Kvyetoslav leaks that he got the copper groschen from him before the quest begins.
  - *Proposed Bio Update:* "a5107bcaa496"
- **[MAJOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_additive_man_317->kkut_man_17].text` (npc_opinion[kkut_additive_man_317->kkut_man_17].text): Jan's freeform opinion of Heinz leaks the public insult ('He called me a coiner') before the quest starts.
  - *Proposed Bio Update:* "He's a proud, stubborn baker. He thinks just because his mother baked a decent loaf, he can look down on the men who dig the silver."
- **[MINOR] L07** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.persuade_yes` (npc_quest_lines.persuade_yes): The persuasion logic is extremely weak. Jan is furious about being publicly called a counterfeiter, but instantly surrenders his purse because Henry says 'You can't buy bread if you keep it,' abandoning his demand for an apology.
  - *Proposed Rewrite:* "Aye, you're right. If I can't buy bread, I'll starve in the dark. Take the blasted thing, but tell him I'm innocent!"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Heinz Seiler"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Jan the Hare"]
    Target -- "persuade" --> TurnIn["Return to Heinz Seiler"]
    Target -- "threaten" --> TurnIn["Return to Heinz Seiler"]
    Target -- "broker" --> Apology["Heinz Seiler: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Henry magically knows Heinz called Jan a 'coiner' in the log_started, and the persuasion logic is extremely weak. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Suffers from the same log hallucination and weak persuasion logic as the full canonical path. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Returning to the root node after a failed persuasion forces the characters to repeat their exact initial greeting and accusation verbatim before allowing a 'threaten' attempt. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | The threaten logic works cleanly and resolves the conflict appropriately. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **PASS** | Brokering the apology is the most satisfying resolution and fits the KCD 'hear both sides' pattern perfectly. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | The abandon log is slightly robotic but functions mechanically. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Heinz Seiler | `kkut_man_17` | Kuttenberg | `(3080.0, 767.9, 56.6)` | `#player:SetWorldPos({x=3080.0, y=767.9, z=56.6})` |
| **target** | Jan the Hare | `kkut_additive_man_317` | Kuttenberg | `(2777.8, 766.5, 70.4)` | `#player:SetWorldPos({x=2777.8, y=766.5, z=70.4})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Heinz Seiler):** *"Ay! Don't just stand there, lad. Are you looking for bread or aren't you?"*
2. **Pick Choice:** `"You look like you're expecting the guards to arrest you. What's happened?"` → **Henry:** *"You look like you're expecting the guards to arrest you. What's happened?"*
3. **Heinz Seiler:** *"Jan the Hare tried paying his forty-groschen bread tally with four false coppers! When I threw them back, he stormed off keeping his whole green wage-purse! Collect what I'm owed, and I'll tell you which master hires strangers without questions."*
4. **Pick Choice:** `"How could you tell it was false coin?"` → **Henry:** *"How could you tell it was false coin?"*
5. **Heinz Seiler:** *"I bit into them and tasted soft copper! Striking false coin means the gallows here, and I won't hang for some miner's trick."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Heinz Seiler:** *"Praise be! He's over at the meadow by the North houses. Just take a short walk west from here, right past the smithy."*
8. **HUD Objective:** `Collect the owed bread purse from Jan the Hare.`
9. **Journal Entry:** *"Heinz Seiler called Jan the Hare a coiner over four bad coppers, so Jan stormed off with his green wage-purse leaving forty groschen of bread unpaid. I'm to collect the purse at the North houses."*
10. **Pick Choice:** `"Heinz Seiler sent me for the forty-groschen bread tally you walked out on."` → **Henry:** *"Heinz Seiler sent me for the forty-groschen bread tally you walked out on."*
11. **Jan the Hare:** *"He threw four coins in my face and called me a coiner in the street! He won't see a penny of my wage-purse until he admits I never struck those bad coins myself."*
12. **Pick Choice:** `"You can't buy bread if you keep it."` → **Henry:** *"You can't buy bread if you keep it."*
13. **Jan the Hare:** *"Aye, you're right. I'm too tired to fight over this anymore. Take it."*
14. **Journal Entry:** *"I have the purse from Jan the Hare. I should take it back to Heinz Seiler."*
15. **Opening Greeting (Heinz Seiler):** *"Have you pried that forty-groschen bread purse out of Jan the Hare yet? The miller wants paying before vespers!"*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Heinz Seiler:** *"God bless you. As I promised... Master Kreyzl takes on strangers without asking where they came from. Just keep your voice down."*
18. **Journal Entry:** *"I managed to talk Jan out of the purse and took it back to Heinz. He told me what he knew about the masters."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're expecting the guards to arr…"` → `"I'll help you."` → `"Heinz Seiler sent me for the forty-groschen brea…"` → `"You can't buy bread if you keep it."` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're expecting the guards to arr…"` → `"How could you tell it was false coin?"` → `"I'll help you."` → `"Heinz Seiler sent me for the forty-groschen brea…"` → `"You can't buy bread if you keep it."` → `"Heinz Seiler sent me for the forty-groschen brea…"` → `"Hand it over before I thrash you."` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're expecting the guards to arr…"` → `"How could you tell it was false coin?"` → `"I'll help you."` → `"Heinz Seiler sent me for the forty-groschen brea…"` → `"Hand it over before I thrash you."` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"You look like you're expecting the guards to arr…"` → `"How could you tell it was false coin?"` → `"I'll help you."` → `"Heinz Seiler sent me for the forty-groschen brea…"` → `"I'll go tell Heinz to take his words back."` → `"Jan says he won't give it back until you admit h…"` → `"Heinz admits you didn't strike the coin yourself…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're expecting the guards to arr…"` → `"How could you tell it was false coin?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest a5107bcaa496
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest a5107bcaa496 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest a5107bcaa496 --all-paths
```

