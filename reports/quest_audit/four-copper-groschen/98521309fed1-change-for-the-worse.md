# Change for the Worse (`98521309fed1`) — Score: **40.8 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bitter Bread* (`four-copper-groschen`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`14/22` scripted sequences covered)
- **Follows**: `a5107bcaa496` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** A structurally sound continuation of the 'Bitter Bread' chain that faithfully portrays Kuttenberg's mint tensions, but it suffers from a fatal mechanical inversion. The source story hinges on a moral dilemma where the counterfeiter bribes Henry for his silence; here, the standard `ask` template forces Henry to pay the counterfeiter 10 groschen for a confession, which makes no narrative or economic sense. Additionally, the quest contains a major epistemic breach where Henry correctly guesses the target's exact alibi when lying to the giver.

**Player Experience:** Players returning to Jan the Hare after the baker's dispute will enjoy the unfolding street-level drama regarding the false coin. Confronting Kvyetoslav feels authentic until the player explores the 'pay' resolution and finds themselves paying a criminal for his own confession. If the player opts to lie to Jan immediately, Henry magically knows Kvyetoslav's alibi without ever hearing it.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **18.2** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **18.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **40.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The central premise collapses on the `pay` branch. A counterfeiter facing the rope would offer a bribe to keep Henry quiet, but the current graph forces Henry to pay the criminal for his own confession. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Major epistemic violation on the `giver_lied` path: Henry quotes Kvyetoslav's 'passing merchant' excuse verbatim to Jan without ever actually speaking to Kvyetoslav. |
| **Voice & Journal Fluency** | **3 / 5** | Solid class voices and mining terminology, but it relies on an empty `greet_offer` and generic `opener`/`accept` lines, missing opportunities for texture. 'Minutes' walk' is anachronistic. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | The crime and its stakes (the rope for false coin) fit 1403 flawlessly. Just requires a minor polish to remove modern time units. |
| **Fun, Stakes & Agency** | **3 / 5** | Good street-level stakes, but stripping out the opportunity for Henry to accept a juicy bribe removes the most engaging moral choice from the source material. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Bitter Bread*) | **`PARTIAL_DRIFT`** | The social dynamics and mint-worker backdrop are perfectly captured, and abstracting the mint authority offscreen is a smart scope adjustment. However, converting Kvyetoslav's 20-groschen bribe to Henry into a mechanic where Henry pays Kvyetoslav 10 groschen completely undermines the moral dilemma of the original story. |
| **Primary Historical Grounding** (`3` linked sources) | **`MINOR_SLIP`** | The mechanics of 'washing' copper blanks to pass as Prague groschen aligns brilliantly with the 1408 confession of Blasius of Brod. However, the dialogue includes a modern time measurement ('minutes' walk'). |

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

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (reward_world) at `npc_quest_lines.pay_groschen` (Quest Structure / pay_groschen): The quest uses a standard `ask` 'pay for info' template (`pay_groschen=10`), meaning Henry pays the counterfeiter to confess. The source story correctly features the counterfeiter bribing Henry (20 groschen) for silence.
  - **Option 1:** Change the node to a true bribe (Henry accepts money from Kvyetoslav) using `Moonshine.PayMoney` in ExitScript.
  - **Option 2:** Remove the `pay` branch entirely and rely only on `persuade` and `threaten`, leaving the bribe mechanic for a more complex nested quest structure.

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] L02** (epistemic) at `npc_quest_lines.lie` (P6.10): Henry magically quotes Kvyetoslav's exact 'passing merchant' alibi to Jan on the path where Henry never actually visits Kvyetoslav.
  - *Proposed Rewrite:* "He swore he won them playing dice and didn't know they were bad."
- **[MAJOR] L03** (epistemic) at `npc_quest_lines.lie_reply` (P6.11): Jan's reply needs updating to match the corrected epistemic lie about dice.
  - *Proposed Rewrite:* "Playing dice? Christ, and I suppose I'm the one who ends up paying for his luck. Well, thank you for asking him, friend. Whatever you'd know from me now, you've only to ask."
- **[MINOR] M04** (bible_period) at `npc_quest_lines.agreed` (P1.06): Matched `few minutes' walk`: Modern time unit (`minute`/`minutes`) prohibited by `bible.md` §5.3 & §8. — Pre-detected M04: Uses modern time unit 'minutes' walk'.
  - *Current:* "Praise be. You'll find him on the edge of town, right by the bathhouse, just a few minutes' walk to the east from here. He'll be boasting to someone."
  - *Proposed Rewrite:* "Praise be. You'll find him on the edge of town, right by the bathhouse, just a short walk to the east from here. He'll be boasting to someone."
- **[POLISH] L05** (voice_fluency) at `npc_quest_lines.dead_reply` (P8.11): Target dead reply is a bit solemn. Needs the signature KCD2 gallows humor touch.
  - *Proposed Rewrite:* "Dead? Lord Almighty. Well, at least he won't be spending any more of his bad silver. God rest his soul, even if he was a liar."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (Pre-detected M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Missing contextual walk-up hook. Giver is currently silent before Henry initiates.
  - *Proposed Rewrite:* "<sighs> Cursed loudmouth..."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (P1.01): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Pre-detected M02: Generic opener instead of reacting to the giver's immediate, previously established trouble.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "Are you still troubled over that coin?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (P1.05): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Pre-detected M03: Generic accept line.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll talk to him."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Jan the Hare"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Kvyetoslav the Great"]
    Target -- "persuade" --> TurnIn["Return to Jan the Hare"]
    Target -- "threaten" --> TurnIn["Return to Jan the Hare"]
    Target -- "pay" --> TurnIn["Return to Jan the Hare"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Plays well, just needs polish on the anachronistic directions and generic openers. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Works fine; Henry's bluff about Claus the guard in persuasion holds up independently of the skipped 'more' node. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Good escalation from failed persuasion to physical threat. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Solid branch. Intimidation is perfectly justified here. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Narrative and economic contradiction. Henry should not be paying a counterfeiter out of pocket for a confession. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Epistemic breach. Henry miraculously knows Kvyetoslav's specific 'passing merchant' alibi without ever meeting him. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Nice, wry outcome letting Henry keep the secret for no mechanical reason. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Could use punchier, drier gallows humor per the narrative bible. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard functional exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Jan the Hare | `kkut_additive_man_317` | Kuttenberg | `(2777.8, 766.5, 70.4)` | `#player:SetWorldPos({x=2777.8, y=766.5, z=70.4})` |
| **target** | Kvyetoslav the Great | `kkut_extras_man_132` | Kuttenberg | `(3133.3, 431.6, 33.6)` | `#player:SetWorldPos({x=3133.3, y=431.6, z=33.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Jan the Hare:** *"Ay, friend. You sorted things with the baker, but Kvyetoslav still mocks me over the bad coin. Look for him about the town. Get the truth out of him, and I'll offer you what help I can. Whatever you want to know, you ask me."*
3. **Pick Choice:** `"Why are you so sure he's lying?"` → **Henry:** *"Why are you so sure he's lying?"*
4. **Jan the Hare:** *"He claims he gets interest on tools he lent at Candlemas. But poor men don't pay interest, and he always has fresh silver in his pouch."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Jan the Hare:** *"Praise be. You'll find him on the edge of town, right by the bathhouse, just a few minutes' walk to the east from here. He'll be boasting to someone."*
7. **HUD Objective:** `Find out the truth from Kvyetoslav.`
8. **Journal Entry:** *"Jan the Hare wants to know where Kvyetoslav got those false coins. I agreed to press the boaster for the truth over by the bathhouse."*
9. **Pick Choice:** `"Jan the Hare sent me. He wants to know where you really got that bad coin you gave him at the tavern."` → **Henry:** *"Jan the Hare sent me. He wants to know where you really got that bad coin you gave him at the tavern."*
10. **Kvyetoslav the Great:** *"Tell Jan he's a drunk who can't remember his own purse! I got them in change from a passing merchant, just like I told everyone."*
11. **Pick Choice:** `"Claus the guard is asking questions. If you don't give up a name, he'll just blame the man spending the most silver."` → **Henry:** *"Claus the guard is asking questions. If you don't give up a name, he'll just blame the man spending the most silver."*
12. **Kvyetoslav the Great:** *"Keep your voice down! Endres at the mint gives me copper blanks and I wash them in silver. Just keep this between us."*
13. **Journal Entry:** *"I managed to get the truth out of Kvyetoslav. He gets copper blanks from a man named Endres at the mint and washes them in silver himself."*
14. **Opening Greeting (Jan the Hare):** *"Reckon you've spoken to Kvyetoslav yet? I need to know the truth before he runs his loud mouth to anyone else."*
15. **Pick Choice:** `"He gets copper blanks from a man inside the mint and washes them in silver himself."` → **Henry:** *"He gets copper blanks from a man inside the mint and washes them in silver himself."*
16. **Jan the Hare:** *"Sakra, so he washes mint blanks and plays the rich man? I knew he was a liar. Thank you, friend. Whatever you want to know from me now, just ask."*
17. **Journal Entry:** *"I told Jan the Hare that Kvyetoslav washes copper blanks from the mint. He was glad to hear it and said he'd help me however he can: whatever I ask him, he'll answer."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Jan the Hare sent me. He wants to know where you…"` → `"Claus the guard is asking questions. If you don'…"` → `"He gets copper blanks from a man inside the mint…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why are you so sure he's lying?"` → `"I'll help you."` → `"Jan the Hare sent me. He wants to know where you…"` → `"Claus the guard is asking questions. If you don'…"` → `"Tell me where you got them, or I'll drag you to …"` → `"He gets copper blanks from a man inside the mint…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why are you so sure he's lying?"` → `"I'll help you."` → `"Jan the Hare sent me. He wants to know where you…"` → `"Tell me where you got them, or I'll drag you to …"` → `"He gets copper blanks from a man inside the mint…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why are you so sure he's lying?"` → `"I'll help you."` → `"Jan the Hare sent me. He wants to know where you…"` → `"Here is some silver for your trouble. Just tell …"` → `"He gets copper blanks from a man inside the mint…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why are you so sure he's lying?"` → `"I'll help you."` → `"He swore he just got them in change from a passi…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why are you so sure he's lying?"` → `"I'll help you."` → `"Jan the Hare sent me. He wants to know where you…"` → `"Claus the guard is asking questions. If you don'…"` → `"I know where he got them, but I'm keeping it to …"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Kvyetoslav is dead. You won't be getting any ans…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why are you so sure he's lying?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 98521309fed1
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 98521309fed1 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 98521309fed1 --all-paths
```

