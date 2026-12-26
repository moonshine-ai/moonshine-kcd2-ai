# The Golden Legend (`2ce1b27ac5b9`) — Score: **71.5 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Water From a Stone* (`where-does-the-water-come-from`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `6` (`12/22` scripted sequences covered)
- **Follows**: `5fca71286f7c` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully adapts the historical Golden Legend dispute into a solid retrieve mission with good 1403 Kuttenberg flavor. The main issues are mechanical (a 'goods' reward with an empty reward class) and conversational (a robotic proposition from Kunz and a disjointed fail state for persuasion, plus a temporal gap between receiving the plans and immediately knowing what they show).

**Player Experience:** Players will enjoy the theological squabble as a fun obstacle to a mundane plumbing problem. However, Kunz outright stating 'Agree with me and I'll give you the item' breaks immersion, and Henry receiving an 'instant' copy of a manuscript on the pay branch is jarring. The reward promised (a hot meal) won't materialize mechanically unless fixed.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **71.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The progression is logical, though Hannes deduces the missing pipe sections slightly too fast at hand-in, and Kunz's demand for agreement is unnaturally blunt. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Kunz's 'persuade_no' completely ignores Henry's conversational input, and the 'pay' branch implies instant copying of a manuscript. Hannes also knows about the missing pipes in the woods a moment before he theoretically looks at the map. |
| **Voice & Journal Fluency** | **4 / 5** | Henry's journal and the giver's dialogue are excellent, but Henry's 'opener' is a generic fallback, and the 'refuse' prompt is extremely gamey. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Nailed the Kuttenberg setting, theological disputes, and the mechanics of the town's water supply. |
| **Fun, Stakes & Agency** | **4 / 5** | The stakes are clear (the bailiff will take the Master if he fails), and the theological detour is a fun KCD2-style hurdle. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Water From a Stone*) | **`SYMPATHETIC`** | Captures the theological dispute from the source story well, adapting the Charles IV/Pasionál context into a direct obstacle for Henry. Skipping the second monk to streamline the encounter is a reasonable engine adaptation. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Excellent use of the real 1403 Bohemian dispute regarding St. Anne's trinubium, Gratian, and Charles IV's Pasionál. The details about Kuttenberg's wooden water conduits (roury) and Bylany springs are perfectly period-accurate. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Jacobus de Voragine, Legenda Aurea (c. 1260), Old Czech Pasionál (c. 1357), & Gratian, Decretum D. 15 c. 3 (Gelasian Decree)** (*Primary Period Work / Event*, c. 1260–1400 · Charles IV's Prague court & Sedlec Abbey): Captures a real, live debate among educated Bohemian clergy around 1400: a canon-law purist armed with Gratian's Gelasian list and Aquinas could reject St. Anne's three marriages as apocryphal, while his colleague could point out that Charles IV's own Czech Pasionál and half the side-altars in the diocese honoured it.
  - *Citation:* Jacobus de Voragine, Legenda Aurea, cap. 131 ('De nativitate beatae Mariae virginis' — St. Anne's trinubium); Old Czech Pasionál commissioned under Charles IV (c. 1357); Gratian, Decretum, Prima Pars, Dist. 15, c. 3 ('Sancta Romana'). — [Primary Edition](https://en.wikipedia.org/wiki/Golden_Legend)
- **Kutná Hora Wooden Water Conduits (Roury) & the Stone Fountain System, 14th–15th c.** (*Primary Period Work / Event*, 14th–15th c. · Bylany & Kutná Hora): Because intense silver mining drained Kutná Hora's local water table, the town depended on miles of bored wooden pipes (roury) laid across monastery and village lands west of the walls — vulnerable to leaks, disputes, and pilfering.
  - *Citation:* J. Bílek, Kutnohorské dolování 9 (Czech Museum of Silver); historical accounts of Kutná Hora's bored timber water-pipes carrying spring water from the Bylany/Střekov hills into town cisterns (later monumentalized in Rejsek's 1495 Kamenná kašna). — [Primary Edition](https://www.cms-kh.cz/sites/default/files/books/bilek-kutnohorske_dolovani_9Hst.pdf)
- **Rožmberk execution book (#103)** (*14th-c. Bohemian Archival Parallel*, 1398 · Strkov, Sezimovo Ústí (u Strkova, v Ústí)): 1398 Rožmberk execution confession: Trs and two accomplices confess to digging up wooden water pipes from a pond conduit — direct 1398 Bohemian evidence for 'Water From a Stone'. (Archival summary: Under torture, Trs confesses to digging out the pipes of the pond at Strkov with two accomplices, and stealing a wagon of hay with another man which they sold in Ústí.)
  - *Citation:* Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 37 [Record #103]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1378?lpage=37) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1378/37.jpg)
  - *Primary Excerpt (trans.):* "Trs under torture said, that Kubec from Jektanovice and Strašík from Planá dug under the piping under the pond with him at Strkov, and that with him Buzko from Planá stole one wagon of hay and the two sold that hay in Ústí."
- **Consistory acts 1392–1393 and 1396–1398 (#1625)** (*14th-c. Bohemian Archival Parallel*, 1392 · Kutná Hora (Montibus Chuttnis)): 1392 Kutná Hora consistory act: preacher Johannes Kosselhuch is examined for preaching apocryphal Nativity of Mary stories from the Protevangelium/Golden Legend tradition in Kutná Hora. (Archival summary: Johannes Kosselhuch admits to preaching an apocryphal story about two midwives at the birth of the Virgin Mary, doing so in front of a large crowd three years ago.)
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 67 [Record #1625]. — [Primary Edition](https://www.rbmonline.cz/portal/book/461?lpage=67) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/461/85.jpg)
  - *Primary Excerpt (trans.):* "Interrogated on the first article concerning a certain apocryphal preaching about the life and birth of the blessed Virgin concerning two midwives, he answered that he preached it. Interrogated when he preached, he answered that on the very day of the nativ..."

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
            <h3>Jacobus de Voragine, Legenda Aurea (c. 1260), Old Czech Pasionál (c. 1357), &amp; Gratian, Decretum D. 15 c. 3 (Gelasian Decree)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">c. 1260–1400 · Charles IV&#x27;s Prague court &amp; Sedlec Abbey</p>
          <p>Captures a real, live debate among educated Bohemian clergy around 1400: a canon-law purist armed with Gratian&#x27;s Gelasian list and Aquinas could reject St. Anne&#x27;s three marriages as apocryphal, while his colleague could point out that Charles IV&#x27;s own Czech Pasionál and half the side-altars in the diocese honoured it.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Jacobus de Voragine, Legenda Aurea, cap. 131 (&#x27;De nativitate beatae Mariae virginis&#x27; — St. Anne&#x27;s trinubium); Old Czech Pasionál commissioned under Charles IV (c. 1357); Gratian, Decretum, Prima Pars, Dist. 15, c. 3 (&#x27;Sancta Romana&#x27;).</span>
            <span class="source-links"><a href="https://en.wikipedia.org/wiki/Golden_Legend" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Kutná Hora Wooden Water Conduits (Roury) &amp; the Stone Fountain System, 14th–15th c.</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">14th–15th c. · Bylany &amp; Kutná Hora</p>
          <p>Because intense silver mining drained Kutná Hora&#x27;s local water table, the town depended on miles of bored wooden pipes (roury) laid across monastery and village lands west of the walls — vulnerable to leaks, disputes, and pilfering.</p>
          <div class="source-cite-foot">
            <span class="source-bib">J. Bílek, Kutnohorské dolování 9 (Czech Museum of Silver); historical accounts of Kutná Hora&#x27;s bored timber water-pipes carrying spring water from the Bylany/Střekov hills into town cisterns (later monumentalized in Rejsek&#x27;s 1495 Kamenná kašna).</span>
            <span class="source-links"><a href="https://www.cms-kh.cz/sites/default/files/books/bilek-kutnohorske_dolovani_9Hst.pdf" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Rožmberk execution book (#103)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1398 · Strkov, Sezimovo Ústí (u Strkova, v Ústí)</p>
          <p>1398 Rožmberk execution confession: Trs and two accomplices confess to digging up wooden water pipes from a pond conduit — direct 1398 Bohemian evidence for &#x27;Water From a Stone&#x27;. (Archival summary: Under torture, Trs confesses to digging out the pipes of the pond at Strkov with two accomplices, and stealing a wagon of hay with another man which they sold in Ústí.)</p>
          <blockquote class="source-quote">&ldquo;Trs under torture said, that Kubec from Jektanovice and Strašík from Planá dug under the piping under the pond with him at Strkov, and that with him Buzko from Planá stole one wagon of hay and the two sold that hay in Ústí.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 37 [Record #103].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1378?lpage=37" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1378/37.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1392–1393 and 1396–1398 (#1625)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1392 · Kutná Hora (Montibus Chuttnis)</p>
          <p>1392 Kutná Hora consistory act: preacher Johannes Kosselhuch is examined for preaching apocryphal Nativity of Mary stories from the Protevangelium/Golden Legend tradition in Kutná Hora. (Archival summary: Johannes Kosselhuch admits to preaching an apocryphal story about two midwives at the birth of the Virgin Mary, doing so in front of a large crowd three years ago.)</p>
          <blockquote class="source-quote">&ldquo;Interrogated on the first article concerning a certain apocryphal preaching about the life and birth of the blessed Virgin concerning two midwives, he answered that he preached it. Interrogated when he preached, he answered that on the very day of the nativity of Christ three...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 67 [Record #1625].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/461?lpage=67" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/461/85.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L01** (reward_world) at `npc_quest_lines.reward_class` (reward_class): The quest is configured with `reward_kind=goods` but `reward_class=(empty)`. Since the narrative reward is purely offscreen hospitality ('a hot meal'), this mismatch will either fail to give an item or throw an error.
  - **Option 1:** Change `reward_kind` to `none` (or `flavor`) to rely entirely on the narrative offscreen hospitality.
  - **Option 2:** Keep `goods` and assign a food item GUID (e.g., bread or stew) to `reward_class`.
- **[MINOR] L05** (narrative_sense) at `npc_quest_text.thanks` (P1.16): Hannes says 'Now I can finally trace the conduits', but in the very next line (P1.17, the offer for the next quest) he already asserts as fact that 'Sections of the wooden pipe in the woods are missing.' He should deduce the location by looking at the plan right then.
  - **Option 1:** Rewrite `thanks` to include the deduction: 'Let me look... The route goes straight through the woods! Come sit by the hearth...'
  - **Option 2:** Rewrite the subsequent quest's `offer` so Hannes suspects a leak rather than stating broken pipes as an established fact.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L02** (epistemic) at `npc_quest_lines.persuade_no` (P3.12): Kunz completely ignores Henry agreeing with him about St. Anne's marriages, responding with an abrupt non sequitur about miners digging up cellars.
  - *Proposed Rewrite:* "You say that, but you have the unlettered look of a miner about you. I won't hand the abbey's deeds over to just anyone who nods at my words."
- **[MINOR] L03** (voice_fluency) at `npc_quest_lines.refuse` (P1.10): Kunz sounds like a quest prompt rather than a person ('Agree that the Emperor's book is pious truth, and I'll lend you the plan.').
  - *Proposed Rewrite:* "Wait. You look like a man of the world. My clerk claims Saint Anne's three marriages are a scandalous fiction, ignoring the Emperor's own book! Tell me, is an aged widow remarrying not perfectly pious?"
- **[MINOR] L04** (epistemic) at `npc_quest_lines.pay_yes` (P5.12): Kunz says he will have his clerk draft a copy right then, which would take hours or days, yet Henry receives it instantly in gameplay.
  - *Proposed Rewrite:* "Silver speaks louder than my clerk's prattle. I have an older copy he drafted last year. Take it, and don't smudge the ink."
- **[POLISH] L06** (voice_fluency) at `npc_quest_lines.persuade` (P1.11): Henry's agreement sounds slightly stiff and robotic.
  - *Proposed Rewrite:* "If the Emperor's book says they were pious, who am I to argue?"
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Missing a contextual walk-up greeting for the quest offer.
  - *Proposed Rewrite:* "Please, lad! Will you go to Kunz Neumann for the plan?"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the generic fallback opener instead of referencing the ongoing chain.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "About the abbey's plan of the water pipes."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Hannes Fuchs"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Kunz Neumann"]
    Target -- "persuade" --> TurnIn["Return to Hannes Fuchs"]
    Target -- "threaten" --> TurnIn["Return to Hannes Fuchs"]
    Target -- "pay" --> TurnIn["Return to Hannes Fuchs"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Robotic 'refuse' condition and epistemic gap between thanks and the next quest's offer. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same conversational issues as full path. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Kunz's 'persuade_no' completely ignores Henry's attempt to agree about theology and abruptly talks about miners. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | A bit blunt but functionally complete. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **MINOR_ISSUES** | Kunz offers an instant copy of a heavy parchment plan, breaking realism. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean abandon. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Hannes Fuchs | `kkut_additive_man_84` | Kuttenberg | `(3016.0, 774.8, 57.3)` | `#player:SetWorldPos({x=3016.0, y=774.8, z=57.3})` |
| **target** | Kunz Neumann | `kkut_additive_man_103` | Kuttenberg | `(3232.7, 808.7, 50.9)` | `#player:SetWorldPos({x=3232.7, y=808.7, z=50.9})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Hannes Fuchs:** *"The water's Bylany's, but without the abbey's plan to find the leak, the bailiff will take me. Kunz Neumann holds it. It's a heavy parchment with the Sedletz seal. Bring it, and Lene will give you a hot meal and a place by the fire."*
3. **Pick Choice:** `"Why don't you just ask him yourself?"` → **Henry:** *"Why don't you just ask him yourself?"*
4. **Hannes Fuchs:** *"He's an arrogant scholar who despises tradesmen. If I go, he'll just make me beg for it, and the bailiff is already watching me!"*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Hannes Fuchs:** *"Thank the saints! He lodges right by Jewish Street. Just head north-east from here, past the baker's and the old well. Please, don't let him turn you away!"*
7. **HUD Objective:** `Get the plan of the pipes from Kunz.`
8. **Journal Entry:** *"Hannes needs the abbey's plan of the water conduits to find the leak. I have to get it from Kunz Neumann at his lodging."*
9. **Pick Choice:** `"I've come for the plan of the water pipes."` → **Henry:** *"I've come for the plan of the water pipes."*
10. **Kunz Neumann:** *"I am busy defending Saint Anne's marriages against my clerk's scandalous claims. Agree that the Emperor's book is pious truth, and I'll lend you the plan."*
11. **Pick Choice:** `"Saint Anne's marriages were pious, just as you say."` → **Henry:** *"Saint Anne's marriages were pious, just as you say."*
12. **Kunz Neumann:** *"Finally, a man of sense! My clerk is a fool. Take the plan, but mind you don't ruin the edges."*
13. **Journal Entry:** *"I have the plan of the pipes from Kunz Neumann. I should take it back to Hannes Fuchs."*
14. **Opening Greeting (Hannes Fuchs):** *"Have you been to see Kunz Neumann? The bailiff is breathing down my neck, and I can't fix a thing without the abbey's plan."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Hannes Fuchs:** *"You have the plan! Now I can finally trace the conduits. Come sit by the hearth, lad, Lene has a hot meal ready for you."*
17. **Hannes Fuchs:** *"Sections of the wooden pipe in the woods are missing. It must be those rough Bylany farmers, but I dare not go near them. Ask Robert in the village what he knows, and I'll pay you a fair purse."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Hannes Fuchs:** *"Thank Christ! You'll find him at Zelinarkin dum by the well in Bylany. Just follow the path south-west from here and you can't miss it."*
20. **Journal Entry:** *"I talked Kunz Neumann into handing over the plan of the pipes by agreeing with his theology. He was delighted to be proven right."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I've come for the plan of the water pipes."` → `"Saint Anne's marriages were pious, just as you s…"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why don't you just ask him yourself?"` → `"I'll help you."` → `"I've come for the plan of the water pipes."` → `"Saint Anne's marriages were pious, just as you s…"` → `"Hand over the parchment, or I'll knock some sens…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why don't you just ask him yourself?"` → `"I'll help you."` → `"I've come for the plan of the water pipes."` → `"Hand over the parchment, or I'll knock some sens…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"Is there anything I can help you with?"` → `"Why don't you just ask him yourself?"` → `"I'll help you."` → `"I've come for the plan of the water pipes."` → `"There's silver in it for you if you'll let me bo…"` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why don't you just ask him yourself?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 2ce1b27ac5b9
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 2ce1b27ac5b9 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 2ce1b27ac5b9 --all-paths
```

