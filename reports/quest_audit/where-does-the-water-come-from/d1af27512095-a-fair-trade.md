# A Fair Trade (`d1af27512095`) — Score: **66.4 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Water From a Stone* (`where-does-the-water-come-from`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `9` (`14/23` scripted sequences covered)
- **Follows**: `2ce1b27ac5b9` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** A strong, highly grounded conclusion to the 'Water From a Stone' story arc. The conflict—farmers digging up the town's wooden pipes for firewood because Kuttenberg drains their brook dry—is a classic KCD2 'law vs. conscience' dispute with authentic historical stakes. The core dialogue flows beautifully and handles the class dynamics well. However, the quest sequence requires fixing an epistemic breach on the 'giver_lied' path (where Henry magically cites the farmer's specific cover story without ever meeting him) and updating the Giver's persona sheet, which is currently stuck prompting him for the first part of this quest chain.

**Player Experience:** Players will enjoy this final uncovering. Confronting Robert yields a genuinely sympathetic motive, allowing the player to solve the puzzle through diplomacy, bribery, or intimidation, all while advocating for the villagers' water rights. The resolution is peaceful but politically messy for the Pipe Master off-screen, hitting the exact tone of a shipped micro-objective.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.3** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **66.4** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong plot casualty that successfully resolves the 3-part chain. The `pay` path functions effectively as a bribe for truth, even if Henry pays 10 groschen just to listen to Robert complain. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Major breach in `giver_lied` where Henry quotes Robert's 'rotting in the damp earth' excuse before ever speaking to Robert. Minor bio leaks with Hannes' un-gated `help_replies`. |
| **Voice & Journal Fluency** | **4 / 5** | Henry is wry and practical, Robert is appropriately defensive and resentful of the town's resource hoarding, and Hannes is believably anxious. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent translation of historical infrastructure (wooden water conduits vs. rural watersheds) and municipal anxieties (the bailiff's levy) into everyday stakes. |
| **Fun, Stakes & Agency** | **4 / 5** | Provides a satisfying 'aha' moment when the vandalism is revealed to be justified retaliation over seasonal water rights. Good moral texture. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Water From a Stone*) | **`SYMPATHETIC`** | Translates the final stage of the original brief perfectly. The substitution of a verbal promise over summer water instead of a physical fix aligns exactly with engine constraints and KCD2 off-screen consequences. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | A highly authentic integration of Kutná Hora's 14th/15th century wooden water conduits (roury) clashing with the Bylany/Sedlec monastery watershed, echoing actual contemporary resource disputes. |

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

Robert's characterization and gating are flawless, but Hannes Fuchs has severe bio leaks: his `card` is still prompting him for the previous quest regarding Alan the miner, and one of his `help_replies` prematurely spoils that the water is flowing again.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Hannes Fuchs (`kkut_additive_man_84`) | townsman | burgher (~882g): clothes: Embroidered coat; headwear: Embroidered hood | **`UPDATE_BIO`** | His `card` is stuck on part 1 (Alan the miner); un-gated `help_replies` spoils the arc's resolution. |
| **target** | Robert (`kbyl_man_11`) | farmer | villager_or_trade (~226g): clothes: Ordinary coat; bareheaded; weapons: Work axe (axe) | **`PASS`** | Excellent persona. Off-screen landlord complaints are perfectly valid filler. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.lie` (P6.11): Henry's lie magically cites the exact cover story Robert uses ('rotting in the damp earth') despite the mechanic allowing Henry to lie without ever visiting Bylany.
  - *Proposed Rewrite:* "I couldn't find any thieves in the village. Honestly, the timber probably just got old and fell apart in the damp."
- **[MAJOR] L02** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.lie_reply` (P6.12): Hannes's reply relies on Henry's highly specific statement rather than a generic observation.
  - *Proposed Rewrite:* "Fell apart? Oh, thank the Lord no one is smashing them. I suppose wet earth will do that to cheap wood. I'll just have to order new logs from the carpenter. Here, take your coin."
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_84].card` (Hannes Fuchs.card): Hannes's card is stuck on Part 1 of the quest chain, prompting him to pay 20 groschen for an answer from Alan the miner instead of the current problem with Robert.
  - *Proposed Bio Update:* "You are terrified the council will find out the town's wooden water conduits have been broken in the woods. You want Henry to find out what Robert the farmer in Bylany knows about it, but you are too afraid to go yourself. You nervously wipe your brow and worry about the bailiff's levy."
- **[MAJOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_seed_answer[kkut_additive_man_84:help_0].text` (Hannes Fuchs.help_replies): Pre-quest leak in `help_replies`: Hannes claims 'the water is flowing again', spoiling the resolution of the entire 3-part quest arc before it is actually solved off-screen.
  - *Proposed Bio Update:* "I have nothing else for you to do. Just leave me be before the bailiff sees us talking."
- **[MINOR] L03** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_lied` (P6.13): Journal incorrectly reflects the specific lie.
  - *Proposed Rewrite:* "I lied to Hannes and told him the timber was just old and rotting away. He believed me and handed over the coin without a fuss."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Hannes Fuchs"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Robert"]
    Target -- "persuade" --> TurnIn["Return to Hannes Fuchs"]
    Target -- "threaten" --> TurnIn["Return to Hannes Fuchs"]
    Target -- "pay" --> TurnIn["Return to Hannes Fuchs"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean, logical flow. Persuasion correctly unlocks the real motive. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Safely bridges Hannes's mention of 'missing pipes' to Henry probing for 'who is digging' them up. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Standard hub-looping fallback. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threat leads logically to Robert caving and admitting the firewood/water angle. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Groschen successfully loosens lips. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Henry assumes the exact cover story Robert uses ('rotting in the damp earth') without ever meeting him. An epistemic leap. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Hannes's angry refusal upon being stiffed is believable. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Valid edge case. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Correctly handled abandonment. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Hannes Fuchs | `kkut_additive_man_84` | Kuttenberg | `(3016.0, 774.8, 57.3)` | `#player:SetWorldPos({x=3016.0, y=774.8, z=57.3})` |
| **target** | Robert | `kbyl_man_11` | Bylany | `(1674.3, 1047.1, 102.6)` | `#player:SetWorldPos({x=1674.3, y=1047.1, z=102.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Hannes Fuchs):** *"Please, you must help me before the council finds out!"*
2. **Pick Choice:** `"You look like the bailiff's after you. What's wrong?"` → **Henry:** *"You look like the bailiff's after you. What's wrong?"*
3. **Hannes Fuchs:** *"Sections of the wooden pipe in the woods are missing. It must be those rough Bylany farmers, but I dare not go near them. Ask Robert in the village what he knows, and I'll pay you a fair purse."*
4. **Pick Choice:** `"What makes you so sure it's them?"` → **Henry:** *"What makes you so sure it's them?"*
5. **Hannes Fuchs:** *"The pipes follow the brook right past their fields. Who else would have the malice to drag heavy, wet timber out of the mud?"*
6. **Pick Choice:** `"Alright, I'll go to Bylany and see what he has to say."` → **Henry:** *"Alright, I'll go to Bylany and see what he has to say."*
7. **Hannes Fuchs:** *"Thank Christ! You'll find him by the well in Bylany. Just follow the path south-west from here and you can't miss it."*
8. **HUD Objective:** `Ask Robert about the missing wooden pipes.`
9. **Journal Entry:** *"Hannes Fuchs found the wooden conduits broken in the woods, but he is too terrified to face the Bylany farmers himself. He sent me to the village to ask Robert what happened."*
10. **Pick Choice:** `"Hannes Fuchs sent me. He wants to know who is digging up the town's wooden pipes in the woods."` → **Henry:** *"Hannes Fuchs sent me. He wants to know who is digging up the town's wooden pipes in the woods."*
11. **Robert:** *"Tell Hannes Fuchs his timber is rotting in the ground because it's old and waterlogged, and it's Kuttenberg's own fault for not tending to it."*
12. **Pick Choice:** `"If the master doesn't know why they're breaking, he'll just send guards to watch the line. Better to come to an arrangement."` → **Henry:** *"If the master doesn't know why they're breaking, he'll just send guards to watch the line. Better to come to an arrangement."*
13. **Robert:** *"Sakra. We pull them for firewood because Kuttenberg takes our water in the dry months. Tell the master to promise us our summer share, and we'll leave the timber be."*
14. **Journal Entry:** *"Robert finally admitted the village takes the pipes for firewood because the town drains their brook dry. He promised they will stop if the new master leaves them their summer share."*
15. **Opening Greeting (Hannes Fuchs):** *"Please tell me you've spoken with Robert. If those Bylany farmers keep taking the timber, I'll be answering to the council by the end of the week!"*
16. **Pick Choice:** `"The village burns your timber because the town drinks their brook dry. Promise their summer share and they'll stop."` → **Henry:** *"The village burns your timber because the town drinks their brook dry. Promise their summer share and they'll stop."*
17. **Hannes Fuchs:** *"So they pull them for the hearth? Sakra, I'll have to speak with the council about this summer water. Here is what I promised you."*
18. **Journal Entry:** *"I told Hannes that the farmers burn his conduits because the town takes their summer water. He paid me the groschen, dreading what the council will say."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like the bailiff's after you. What's wr…"` → `"Alright, I'll go to Bylany and see what he has t…"` → `"Hannes Fuchs sent me. He wants to know who is di…"` → `"If the master doesn't know why they're breaking,…"` → `"The village burns your timber because the town d…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like the bailiff's after you. What's wr…"` → `"What makes you so sure it's them?"` → `"Alright, I'll go to Bylany and see what he has t…"` → `"Hannes Fuchs sent me. He wants to know who is di…"` → `"If the master doesn't know why they're breaking,…"` → `"Hannes Fuchs sent me. He wants to know who is di…"` → `"You can tell me, or I can tell the bailiff you'r…"` → `"The village burns your timber because the town d…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like the bailiff's after you. What's wr…"` → `"What makes you so sure it's them?"` → `"Alright, I'll go to Bylany and see what he has t…"` → `"Hannes Fuchs sent me. He wants to know who is di…"` → `"You can tell me, or I can tell the bailiff you'r…"` → `"The village burns your timber because the town d…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look like the bailiff's after you. What's wr…"` → `"What makes you so sure it's them?"` → `"Alright, I'll go to Bylany and see what he has t…"` → `"Hannes Fuchs sent me. He wants to know who is di…"` → `"I'll give you a nice purse of groschen if you te…"` → `"The village burns your timber because the town d…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like the bailiff's after you. What's wr…"` → `"What makes you so sure it's them?"` → `"Alright, I'll go to Bylany and see what he has t…"` → `"Nobody is stealing the timber. The pipes are jus…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like the bailiff's after you. What's wr…"` → `"What makes you so sure it's them?"` → `"Alright, I'll go to Bylany and see what he has t…"` → `"Hannes Fuchs sent me. He wants to know who is di…"` → `"If the master doesn't know why they're breaking,…"` → `"I know what happened to the pipes, but I'm keepi…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like the bailiff's after you. What's wr…"` → `"Alright, I'll go to Bylany and see what he has t…"` → `"Robert is dead. I couldn't get anything out of h…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like the bailiff's after you. What's wr…"` → `"What makes you so sure it's them?"` → `"Alright, I'll go to Bylany and see what he has t…"` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest d1af27512095
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest d1af27512095 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest d1af27512095 --all-paths
```

