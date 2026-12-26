# Fool's Gold (`621cf494218c`) — Score: **76.8 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bitter Bread* (`four-copper-groschen`) | **Kind**: `travel` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `5` (`9/12` scripted sequences covered)
- **Follows**: `98521309fed1` (on `truth|lied`)

## 1. Executive Summary & Scorecard

**Summary:** The quest serves as a logical, low-stakes epilogue to the 'Bitter Bread' storyline, allowing Henry to leverage knowledge gained in the predecessor scene to earn a rumour from the town watch. The narrative correctly tracks Henry's prior discoveries (washing blanks). However, it suffers from a major routine clash (the giver is written as being stationed at the Kourim gate, but his schedule is entirely tavern-based) and minor polish issues including an anachronism ('minutes') and missing character quirks.

**Player Experience:** Players who completed the previous quest will enjoy the continuity of reporting Kvyetoslav's smugness to the authorities. The option to lie or withhold the information provides good agency. The reward (a rumour about Endres) feels earned, though players might be confused if they try to find Claus at the gatehouse instead of the tavern where he actually spends his days.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.2** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **76.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot logically follows the predecessor scene, and Henry's dialogue smartly incorporates his prior knowledge. However, the premise assumes Claus is on duty at the gatehouse, which contradicts his actual daily routine. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Henry correctly uses knowledge from the previous quest. Claus revealing Endres's name as a reward works, though it slightly stretches belief that Claus knows the mint contact but still needs Henry to check if Kvyetoslav looks 'smug'. |
| **Voice & Journal Fluency** | **4 / 5** | Dialogue is generally well-written in the KCD2 style, but relies on generic openers/accepts and misses Claus's specific biographical quirk (spitting). |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Contains a modern time unit anachronism ('minutes'). Otherwise, the world texture, locations, and economic stakes are highly authentic. |
| **Fun, Stakes & Agency** | **4 / 5** | A satisfying, quick follow-up that rewards players for their actions in the previous quest, offering multiple ways to handle the hand-in. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Bitter Bread*) | **`SYMPATHETIC`** | Adapts the source story's 'report to the mint-master's men' branch into a feasible engine implementation by having Henry trade his observations to a suspicious guard for a rumour, preserving the theme of authority closing in on the counterfeiter. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The mechanics of counterfeiting Prague groschen (washing copper blanks with silver) and the involvement of mint workers accurately reflect historical debasement issues under Wenceslaus IV and the specific confession of Blasius of Brod. |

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

- **[MAJOR] L01** (reward_world) at `npc_quest_lines.agreed` (P1.06, P1.14): Routine clash: Claus's dialogue ('Walk east from the gatehouse here') and the journal ('I went back to the Kourim gate') explicitly place him on duty at the gate. However, his daily schedule consists entirely of dicing and drinking at taverns/home. He is never at the gate.
  - **Option 1:** Update Claus's daily routine in the world metadata to include a guarding shift at the Kourim gate.
  - **Option 2:** Rewrite Claus's dialogue and journal logs to reflect that Henry meets him drinking or dicing at the tavern rather than on duty.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MINOR] L03** (narrative_sense) at `npc_quest_lines.log_completed_lied` (P3.12): The lied journal log says Claus 'traded me what the watch knew' but fails to actually record the rumour about Endres, unlike the canonical log.
  - *Proposed Rewrite:* "I lied and told Claus the miner looked nervous. In return, he told me a weakness of the mint worker involved."
- **[MINOR] M04** (bible_period) at `npc_quest_lines.agreed` (P1.06): Matched `few minutes`: Modern time unit (`minute`/`minutes`) prohibited by `bible.md` §5.3 & §8. — Uses the modern time unit 'minutes', which is prohibited by the narrative bible.
  - *Current:* "Good. Walk east from the gatehouse here, past the market. It's only a few minutes to the bathhouse on the edge of town. He'll be digging or loitering somewhere around there."
  - *Proposed Rewrite:* "Good. Walk east from here, past the market. It's only a short walk to the bathhouse on the edge of town. He'll be digging or loitering somewhere around there."
- **[POLISH] L04** (voice_fluency) at `npc_quest_lines.more_reply` (P1.04): Claus's bio states 'You spit before answering questions', but this quirk is missing from his dialogue.
  - *Proposed Rewrite:* "<spits> He's a common hewer, yet he spends at the tavern like a bishop. A man working the deep seams doesn't come by that much silver honestly."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (P1.01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up greet_offer sequence has an empty response, causing the giver to stay silent before the choice menu opens.
  - *Proposed Rewrite:* "You there. The one asking questions about our wealthy miner."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (P1.01): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses generic fallback opener instead of reacting to the giver's hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You wanted to speak with me?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (P1.05): `travel` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Generic accept line for a travel/observation quest.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll go take a look at him."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Routine clash regarding the gatehouse, anachronism in directions, and missing character quirks. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same issues as canonical_full. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | The journal log for lying fails to mention the rumour reward Henry receives. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Clean refusal to share information. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandon flow. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Claus | `kkut_man_275` | Kuttenberg | `(2956.8, 905.4, 66.8)` | `#player:SetWorldPos({x=2956.8, y=905.4, z=66.8})` |
| **target** | Kvyetoslav the Great | `kkut_extras_man_132` | Kuttenberg | `(3133.3, 431.6, 33.6)` | `#player:SetWorldPos({x=3133.3, y=431.6, z=33.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Claus:** *"False coppers turned up at the gate, and I hear you've been asking after Kvyetoslav the Great. My uniform scatters them, so go see how he carries himself now. Bring me word, and I'll trade you what the watch knows."*
3. **Pick Choice:** `"Why do you suspect this Kvyetoslav?"` → **Henry:** *"Why do you suspect this Kvyetoslav?"*
4. **Claus:** *"He's a common hewer, yet he spends at the tavern like a bishop. A man working the deep seams doesn't come by that much silver honestly."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Claus:** *"Good. Walk east from the gatehouse here, past the market. It's only a few minutes to the bathhouse on the edge of town. He'll be digging or loitering somewhere around there."*
7. **HUD Objective:** `See how Kvyetoslav carries himself.`
8. **Journal Entry:** *"Claus asked me to go to the North houses and watch Kvyetoslav the Great. He reckons the miner spends too freely, and he'll trade what the watch knows for the news."*
9. **World Action:** Walk within sight of Kvyetoslav the Great (arrogant).
10. **Journal Entry:** *"I found Kvyetoslav at the North houses. He looked as smug as a king, entirely unbothered by his work or the trouble around him."*
11. **Opening Greeting (Claus):** *"Have you taken a look at Kvyetoslav the Great yet? The watch needs to know how he's carrying himself down at the North houses."*
12. **Pick Choice:** `"He's washing copper blanks from the mint, but he's unbothered. I saw him working and looking as smug as a lord."` → **Henry:** *"He's washing copper blanks from the mint, but he's unbothered. I saw him working and looking as smug as a lord."*
13. **Claus:** *"Washing blanks? Just as I thought. Here is what I promised: the worker he meets at the mint, Endres, is a coward who folds at the first threat."*
14. **Journal Entry:** *"I went back to the Kourim gate and told Claus that Kvyetoslav was washing blanks and acting as arrogant as ever. In return, he told me a weakness of the mint worker involved."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"He's washing copper blanks from the mint, but he…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why do you suspect this Kvyetoslav?"` → `"I'll help you."` → `"He looked terrified. Jumping at every noise and …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why do you suspect this Kvyetoslav?"` → `"I'll help you."` → `"I saw him, but what he was doing is my own busin…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why do you suspect this Kvyetoslav?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 621cf494218c
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 621cf494218c --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 621cf494218c --all-paths
```

