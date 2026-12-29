# The Golden Legend (`2ce1b27ac5b9`) — Score: **53.4 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Water From a Stone* (`where-does-the-water-come-from`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`12/22` scripted sequences covered)
- **Follows**: `5fca71286f7c` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** A historically rich retrieve quest featuring a brilliant theological debate, but marred by major conversational stitching errors at the hand-off and a narrative plot hole regarding the pipe's location.

**Player Experience:** Players will highly enjoy adjudicating the dispute over the Golden Legend, which grounds the world beautifully in 1403 Bohemian realities. However, they will be jarred when Hannes Fuchs greets them as a stranger and repeats his realization about Bylany, completely ignoring that Henry just solved that mystery for him in the previous quest. The 'pay' path also leaves Henry unrewarded for a 20-groschen bribe out of his own pocket.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **53.4** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | Plot continuity suffers from Hannes acting like he's meeting Henry for the first time despite continuing the chain, and his claim of seeing the splintered wood yesterday contradicts his total ignorance of the pipes' location prior to Henry's investigation. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Major stitching issue where the giver repeats the exact same offer from the predecessor quest's hand-in. Kunz Neumann also leaks the Bylany water source via ungated knowledge before the chain starts. |
| **Voice & Journal Fluency** | **4 / 5** | Strong dialogue capturing Henry's dry pragmatism and the procurator's educated arrogance. The logs are appropriately concise and wry. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless integration of 1403 Bohemian water conduit history (roury) and a highly accurate theological dispute over St. Anne's trinubium in the Golden Legend vs. Charles IV's Pasionál. |
| **Fun, Stakes & Agency** | **4 / 5** | Adjudicating a theological debate to get town infrastructure plans is a creative and engaging premise that fits the world perfectly. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Water From a Stone*) | **`SYMPATHETIC`** | Successfully adapts the Golden Legend debate from the source story. Streamlines the acquisition of the map by skipping the two-day wait time for a copy, which is a sensible engine adaptation for a minor side quest. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Excellent integration of the Legenda Aurea, Charles IV's Pasionál, and the 14th-century Kutná Hora wooden water conduits (roury). The debate between the procurator and the clerk accurately reflects contemporary Bohemian theological and canonical disputes. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Kunz Neumann's freeform card falsely claims he is missing the pipe plans (which he actually holds), and his knowledge topic about the Bylany plans is ungated, leaking the water source before the prequel quest reveals it.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Hannes Fuchs (`kkut_additive_man_84`) | townsman | burgher (~882g): clothes: Embroidered coat; headwear: Embroidered hood | **`PASS`** | Hannes Fuchs's bio and schedule fit his role perfectly. His gated knowledge is correct. |
| **target** | Kunz Neumann (`kkut_additive_man_103`) | townsman | noble (~1187g): clothes: Fitted coat; headwear: Coif, Hemmed hood; weapons: Military sword (sword) | **`UPDATE_BIO`** | Card misstates that he is missing the plans (he holds them), and his bylany_plans knowledge needs an after_quest gate to prevent early spoilers. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L05** (reward_world) at `npc_quest_lines.pay` (P5.12-P5.21): Henry pays 20 groschen out of pocket to borrow the plan, but Hannes provides reward_groschen=0 (only promising a meal). Henry takes a 20-groschen loss on a job he took for work, violating his mercenary nature. Additionally, the journal misaligns by stating Henry bought a 'copy'.
  - **Option 1:** Add reward_groschen=20 (or more) to the quest to reimburse Henry.
  - **Option 2:** Remove the 'pay' branch entirely so Henry isn't out of pocket.
  - **Option 3:** Change Kunz's pay_yes to sell Henry an old copy for a trivial amount (e.g., 2 groschen) so the loss is negligible.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.greet_offer` (P1.01): Hannes greets Henry as a stranger asking if he's from the bailiff, ignoring that Henry literally just finished the predecessor quest to discover the Bylany secret for him.
  - *Proposed Rewrite:* "Have you gone to see the procurator yet? The bailiff will be here any minute!"
- **[MAJOR] L02** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.opener` (P1.02): Henry asks for work generically, despite already being on the chained task.
  - *Proposed Rewrite:* "Remind me about the abbey's plans."
- **[MAJOR] L03** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` (P1.03): Hannes repeats his realization that the water comes from Bylany as if he's having it for the first time, pointlessly duplicating the previous quest's hand-in.
  - *Proposed Rewrite:* "Kunz Neumann holds the abbey's parchment for the Bylany conduits. I can't find the leak without it, and the bailiff will take me for the levy. Bring the plan to me, and my Lene will fix you a hot meal and a place by the fire."
- **[MAJOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.thanks` (P1.17): Hannes claims he saw the broken pipe 'exactly there yesterday', which contradicts the fact that he didn't even know the town's water came from Bylany until Henry told him today.
  - *Proposed Rewrite:* "You have the plan! Let me see... yes, here. The main conduit runs straight through the woods past Bylany. I walked that exact path yesterday and saw splintered wood, but I had no idea the town's pipes were buried beneath it! Come sit by the hearth, lad, Lene has a hot meal ready for you."
- **[MAJOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_103].card` (Bio): Kunz's freeform card falsely states that he is missing the water pipe plans, when in fact he holds them securely in his chest and is refusing to hand them over.
  - *Proposed Bio Update:* "You hold the parchment plans for the town's wooden pipes, and you refuse to hand them over to the new Prague master until he shows proper respect. You are educated, proud, and easily irritated by the unlettered men of this town. You speak slowly, using long words, and you rub your temples with your index fingers when you are annoyed by a fool. When asked what is troubling you, you complain about your clerk's scandalous reading of the Golden Legend, and state that the weeping Pipe Master will get nothing from you."
- **[MAJOR] L07** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_103:bylany_plans].after_quest` (Bio): Kunz's knowledge about the Bylany plans is ungated, meaning players can ask him about it before the chain starts, prematurely leaking the secret that the town's water comes from Bylany.
  - *Proposed Bio Update:* "5fca71286f7c"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Great dialogue, but marred by the broken conversational stitching in the opener and the plot hole in the thanks line. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same stitching and narrative issues as canonical_full. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Works functionally, though Henry repeats 'I've come for the plan' in the loop. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Fun interaction and great journal entry ('It wasn't very Christian of me'). |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **BROKEN** | Henry pays 20 groschen to borrow the plan but receives no monetary reimbursement from Hannes, violating economic plausibility. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard shrug abandon log. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Hannes Fuchs | `kkut_additive_man_84` | Kuttenberg | `(3016.0, 774.8, 57.3)` | `#player:SetWorldPos({x=3016.0, y=774.8, z=57.3})` |
| **target** | Kunz Neumann | `kkut_additive_man_103` | Kuttenberg | `(3232.7, 808.7, 50.9)` | `#player:SetWorldPos({x=3232.7, y=808.7, z=50.9})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Hannes Fuchs):** *"God's wounds, this is a disaster... Oh! Are you here from the bailiff?"*
2. **Pick Choice:** `"No, I'm just looking for work. What's the matter?"` → **Henry:** *"No, I'm just looking for work. What's the matter?"*
3. **Hannes Fuchs:** *"The water comes from Bylany! But without the abbey's plan to trace the conduits, I'll never find the leak, and the bailiff will take me for the levy. Kunz Neumann holds the parchment. Bring it to me, and my Lene will fix you a hot meal and a place by the fire."*
4. **Pick Choice:** `"Why don't you just ask him yourself?"` → **Henry:** *"Why don't you just ask him yourself?"*
5. **Hannes Fuchs:** *"He's an arrogant scholar who despises tradesmen. If I go, he'll just make me beg for it, and the bailiff is already watching me!"*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Hannes Fuchs:** *"Thank the saints! He lodges right by Jewish Street. Just head north-east from here, past the baker's and the old well. Please, don't let him turn you away!"*
8. **HUD Objective:** `Get the plan of the pipes from Kunz.`
9. **Journal Entry:** *"Hannes needs the abbey's plan of the water conduits to find the leak. I have to get it from Kunz Neumann at his lodging."*
10. **Pick Choice:** `"I've come for the plan of the water pipes."` → **Henry:** *"I've come for the plan of the water pipes."*
11. **Kunz Neumann:** *"I have no time for council business. I am trying to explain to my clerk that Saint Anne's three marriages are pious truth, set down in the Emperor's own book, but the boy insists on calling it a scandal! Tell him he's a fool, and perhaps I'll feel generous enough to lend you the abbey's parchment."*
12. **Pick Choice:** `"Any fool can see the Emperor's book is pious truth. The boy is talking nonsense."` → **Henry:** *"Any fool can see the Emperor's book is pious truth. The boy is talking nonsense."*
13. **Kunz Neumann:** *"Finally, a man of sense! My clerk is a fool. Take the plan, but mind you don't ruin the edges."*
14. **Journal Entry:** *"I have the plan of the pipes from Kunz Neumann. I should take it back to Hannes Fuchs."*
15. **Opening Greeting (Hannes Fuchs):** *"Have you been to see Kunz Neumann? The bailiff is breathing down my neck, and I can't fix a thing without the abbey's plan."*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Hannes Fuchs:** *"You have the plan! Let me see... yes, here. The main conduit runs straight through the woods past Bylany. Christ almighty, that's exactly where I saw the splintered wood yesterday! Come sit by the hearth, lad, Lene has a hot meal ready for you."*
18. **Hannes Fuchs:** *"Sections of the wooden pipe in the woods are missing. It must be those rough Bylany farmers, but I dare not go near them. Ask Robert in the village what he knows, and I'll pay you a fair purse."*
19. **Pick Choice:** `"Alright, I'll go to Bylany and see what he has to say."` → **Henry:** *"Alright, I'll go to Bylany and see what he has to say."*
20. **Hannes Fuchs:** *"Thank Christ! You'll find him by the well in Bylany. Just follow the path south-west from here and you can't miss it."*
21. **Journal Entry:** *"I talked Kunz Neumann into handing over the plan of the pipes by agreeing with his theology. He was delighted to be proven right."*
22. **HUD Objective:** `[Chained Follow-Up Quest `d1af27512095` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"No, I'm just looking for work. What's the matter…"` → `"I'll help you."` → `"I've come for the plan of the water pipes."` → `"Any fool can see the Emperor's book is pious tru…"` → `"I have what you asked for."` → `"Alright, I'll go to Bylany and see what he has t…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"No, I'm just looking for work. What's the matter…"` → `"Why don't you just ask him yourself?"` → `"I'll help you."` → `"I've come for the plan of the water pipes."` → `"Any fool can see the Emperor's book is pious tru…"` → `"I've come for the plan of the water pipes."` → `"Hand over the parchment, or I'll knock some sens…"` → `"I have what you asked for."` → `"Alright, I'll go to Bylany and see what he has t…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"No, I'm just looking for work. What's the matter…"` → `"Why don't you just ask him yourself?"` → `"I'll help you."` → `"I've come for the plan of the water pipes."` → `"Hand over the parchment, or I'll knock some sens…"` → `"I have what you asked for."` → `"Alright, I'll go to Bylany and see what he has t…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"No, I'm just looking for work. What's the matter…"` → `"Why don't you just ask him yourself?"` → `"I'll help you."` → `"I've come for the plan of the water pipes."` → `"There's silver in it for you if you'll let me bo…"` → `"I have what you asked for."` → `"Alright, I'll go to Bylany and see what he has t…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"No, I'm just looking for work. What's the matter…"` → `"Why don't you just ask him yourself?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 2ce1b27ac5b9
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 2ce1b27ac5b9 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 2ce1b27ac5b9 --all-paths
```

