# Bitter Bread (`a5107bcaa496`) — Score: **40.5 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bitter Bread* (`four-copper-groschen`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `7` (`14/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest 'Bitter Bread' suffers from a severe flattening of its source story. The original narrative presented a compelling economic and moral dilemma about counterfeit coin, bribes, and reporting to the mint. The implemented quest reduces this to a generic `retrieve` of a snatched purse over a street insult, completely ignoring the author's `Feasibility` design notes. Furthermore, the stakes surrounding the purse are confusing, and the `pay` branch makes little economic sense.

**Player Experience:** The player encounters a panicked baker, but Henry's generic opener undercuts the urgency. The confrontation with Jan the Hare feels like a petty playground dispute rather than a matter of life and death (the gallows for counterfeiting). The `broker` path is functional but suffers from repetitive dialogue looping, and the `pay` option feels economically disjointed. Ultimately, the quest feels like a missed opportunity to explore Kuttenberg's minting politics.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.3** | 30.0 |
| Character Voice & 1403 Period Craft | **18.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **6.3** | 20.0 |
| **Overall Quality Score** | **40.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The stakes are confusing: why would the guild take Heinz's ovens over an empty green leather purse? If the purse contains his savings, why does Jan give it up for a mere 10 groschen on the `pay` branch? The core conflict is muddy. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Jan drops the name 'Kvyetoslav' without introducing him, and the journal slightly jumps the gun by claiming Heinz called Jan a 'coiner' before Henry actually hears that specific insult from Jan. |
| **Voice & Journal Fluency** | **3 / 5** | The dialogue is functional but marred by a missing walk-up greeting, a generic opener, and awkward mechanical repetition on the `broker` return path. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Good referencing of the Kuttenberg minting context, the gallows for false coin, and the guild masters, though it misses the deeper historical tension present in the source story. |
| **Fun, Stakes & Agency** | **2 / 5** | The quest strips out the moral dilemma and the counterfeit coin mechanics, turning a compelling story about Kuttenberg's illicit economy into a basic fetch quest. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Bitter Bread*) | **`UNSYMPATHETIC`** | The quest completely abandons the source story's core dilemma about who eats the loss of the counterfeit coin, the coiner's bribe, and reporting to the mint. It flattens the narrative into a generic retrieve quest over a snatched purse and a petty insult, ignoring the author's intended adaptation in the Feasibility notes. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The dialogue accurately reflects the severe penalties (the rope/gallows) for striking false coin in Kuttenberg, and the tension between miners and tradesmen is plausible. |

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

### A. Requires Human Input (`2` issues)

- **[BLOCKER] L01** (source_fidelity) at `npc_quest_lines.kind` (Core Quest Design): The quest abandons the source story's counterfeit dilemma (who eats the loss, the coiner's bribe, reporting to the mint). Instead, it is a generic retrieve of a snatched purse over an insult. The stakes are also confusing: why would the guild take Heinz's ovens over a purse?
  - **Option 1:** Rework the quest to match the Feasibility note: Henry delivers the 4 bad groschen to Jan, and either retrieves 4 good ones, takes a bribe from the coiner's man, or reports it.
  - **Option 2:** If keeping the purse dispute, clarify the stakes: Jan snatched the purse containing Heinz's entire week's earnings, not just an empty purse, and Jan is holding it hostage until Heinz apologizes.
- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.pay_groschen` (npc_quest_lines.pay): On the `pay` branch, Henry pays Jan 10 groschen to get the purse back. If the purse contains Heinz's money (which is why the guild would take his ovens), Jan giving up a purse full of silver for 10 groschen makes no sense. If the purse is empty, Henry paying 10 groschen for it is absurd.
  - **Option 1:** Change the `pay` branch to Henry paying Jan the 40 groschen Jan feels he is owed (since Heinz rejected his payment).
  - **Option 2:** Remove the `pay` branch entirely, relying solely on `persuade`, `threaten`, and `broker`.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MINOR] L05** (epistemic) at `npc_quest_lines.persuade_no` (npc_quest_lines.persuade_no): In `persuade_no`, Jan says 'coins Kvyetoslav gave me', but Kvyetoslav has never been mentioned to Henry.
  - *Proposed Rewrite:* "No. He insulted me in the street over coins the foreman gave me in plain sight. I have my pride."
- **[MINOR] L07** (voice_fluency) at `npc_quest_lines.brokered` (npc_quest_lines.brokered): When Henry returns to Jan after getting Heinz's apology, the dialogue engine forces Henry to repeat `open` and Jan to repeat `refuse` verbatim. `brokered` needs to acknowledge this flow.
  - *Proposed Rewrite:* "Hold your horses. I spoke to Heinz, and he admits you didn't strike the coin yourself."
- **[POLISH] L06** (epistemic) at `npc_quest_text.log_started` (npc_quest_text.log_started): The journal claims Heinz called Jan a coiner, but Heinz only says he threw the coin back. Henry doesn't definitively learn about the 'coiner' insult until he speaks to Jan.
  - *Proposed Rewrite:* "Heinz Seiler threw false copper coin back at Jan the Hare, and Jan snatched the baker's purse and ran. Jan sleeps at the North houses, so I'll look for him there."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up `greet_offer` is empty, leaving Heinz standing silently before the prompt.
  - *Proposed Rewrite:* "Christ almighty, I'm ruined! You there, lad, you look like you can handle yourself!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses a generic opener instead of reacting to Heinz's panic.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you've seen a ghost. What's happened?"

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
    Target -- "pay" --> TurnIn["Return to Heinz Seiler"]
    Target -- "broker" --> Apology["Heinz Seiler: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Generic opener and empty greet_offer detract from the hook. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Minor epistemic jump in the log_started journal. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Epistemic leak of the unintroduced character 'Kvyetoslav'. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Functions correctly. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Economic mismatch: paying 10 groschen for a purse that supposedly holds Heinz's livelihood makes no sense. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Awkward conversational loop where open and refuse repeat verbatim. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Functions correctly. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Heinz Seiler | `kkut_man_17` | Kuttenberg | `(3080.0, 767.9, 56.6)` | `#player:SetWorldPos({x=3080.0, y=767.9, z=56.6})` |
| **target** | Jan the Hare | `kkut_additive_man_317` | Kuttenberg | `(2777.8, 766.5, 70.4)` | `#player:SetWorldPos({x=2777.8, y=766.5, z=70.4})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Heinz Seiler:** *"Jan paid in false copper! I threw it back, so he snatched my green leather purse. The guild will take my ovens without it! Fetch it, and I'll tell you which of the masters takes on a stranger without asking where he came from."*
3. **Pick Choice:** `"How could you tell it was false coin?"` → **Henry:** *"How could you tell it was false coin?"*
4. **Heinz Seiler:** *"I bit into them and tasted soft copper! Striking false coin means the gallows here, and I won't hang for some miner's trick."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Heinz Seiler:** *"Praise be! He's over at the meadow by the North houses. Just take a short walk west from here, right past the smithy."*
7. **HUD Objective:** `Get the purse back from Jan.`
8. **Journal Entry:** *"Heinz Seiler called Jan the Hare a coiner for paying in false copper, and Jan snatched his purse and ran. Jan sleeps at the North houses, so I'll look for him there."*
9. **Pick Choice:** `"I've come for the baker's purse."` → **Henry:** *"I've come for the baker's purse."*
10. **Jan the Hare:** *"He threw my wages in my face and called me a coiner! I'll hand his purse over when he admits I didn't strike the cursed things myself."*
11. **Pick Choice:** `"You can't buy bread if you keep it."` → **Henry:** *"You can't buy bread if you keep it."*
12. **Jan the Hare:** *"Aye, you're right. I'm too tired to fight over this anymore. Take it."*
13. **Journal Entry:** *"I have the purse from Jan the Hare. I should take it back to Heinz Seiler."*
14. **Opening Greeting (Heinz Seiler):** *"Ay, have you got my purse from Jan the Hare yet? The guild masters will be breathing down my neck if I don't settle that debt soon."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Heinz Seiler:** *"God bless you. As I promised... Master Kreyzl takes on strangers without asking where they came from. Just keep your voice down."*
17. **Journal Entry:** *"I managed to talk Jan out of the purse and took it back to Heinz. He told me what he knew about the masters."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I've come for the baker's purse."` → `"You can't buy bread if you keep it."` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"How could you tell it was false coin?"` → `"I'll help you."` → `"I've come for the baker's purse."` → `"You can't buy bread if you keep it."` → `"Hand it over before I thrash you."` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"How could you tell it was false coin?"` → `"I'll help you."` → `"I've come for the baker's purse."` → `"Hand it over before I thrash you."` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"How could you tell it was false coin?"` → `"I'll help you."` → `"I've come for the baker's purse."` → `"I'll pay you some silver for the trouble."` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"How could you tell it was false coin?"` → `"I'll help you."` → `"I've come for the baker's purse."` → `"I'll go tell Heinz to take his words back."` → `"Jan says he won't give it back until you admit h…"` → `"I've come for the baker's purse."` → `"Heinz admits you didn't strike the coin yourself…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"How could you tell it was false coin?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest a5107bcaa496
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest a5107bcaa496 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest a5107bcaa496 --all-paths
```

