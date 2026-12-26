# A Fair Trade (`d1af27512095`) — Score: **80.0 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Water From a Stone* (`where-does-the-water-come-from`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `9` (`14/22` scripted sequences covered)
- **Follows**: `2ce1b27ac5b9` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** This is a strong, historically grounded quest scene that successfully resolves the 'Water From a Stone' chain. The central conflict—village water rights versus the town's resource extraction—is excellent and provides a compelling 'hear both sides' dilemma. The dialogue and branching logic are solid. Required fixes are minimal: replacing untranslated internal location names, polishing generic opener/accept strings, and removing one modern idiom ('poor maintenance').

**Player Experience:** The player confronts the Bylany farmer and discovers that the 'vandalism' is actually a desperate retaliation against the town taking their summer water. The player can use persuasion, intimidation, or bribery to secure a truce, or just lie to the Pipe Master. The resolution feels earned and fits perfectly into the street-level politics of 1403 Bohemia.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **13.2** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **80.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Logical causality, clear stakes (firewood vs. summer water), and consistent alignment across all resolution branches. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Minimal epistemic bleed. Henry's lie about the pipes 'rotting' in the damp earth coincidentally matches Robert's initial alibi, but it's the most natural excuse to invent for wooden pipes and doesn't require unearned knowledge. |
| **Voice & Journal Fluency** | **4 / 5** | NPCs sound grounded and pragmatic. Requires minor polish to replace generic Henry openers and add the traditional shrug to the abandoned log. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent use of mundane truth and authentic period grievances. Fits perfectly within the constraints of street-level disputes outlined in the narrative bible. |
| **Fun, Stakes & Agency** | **4 / 5** | A highly engaging diplomatic resolution that shows the reality of town versus village resources, requiring the player to navigate a realistic socio-economic conflict. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Water From a Stone*) | **`SYMPATHETIC`** | The quest slightly compresses the source story by skipping the player's solo investigation in the woods, having Hannes send Henry directly to Robert based on the plan. This is a smart pacing cut that keeps the emotional core—the dispute over summer water—fully intact. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Accurately represents the historical reality of Kutná Hora's bored wooden water conduits (roury) crossing village and monastery lands, and the resulting friction over water rights and timber pilfering. |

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

### A. Requires Human Input (`1` issue)

- **[MINOR] L08** (reward_world) at `npc_quest_lines.reward_groschen` (reward_groschen): The quest rewards Henry 10 groschen. However, the `pay` branch requires Henry to bribe Robert with 10 groschen, leaving Henry with zero net profit if he chooses to pay.
  - **Option 1:** Increase `reward_groschen` to 20 or 25 so Henry still makes a profit after bribing Robert.
  - **Option 2:** Keep the reward at 10 to financially punish the player for taking the lazy bribery route.

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MINOR] M04** (bible_period) at `npc_quest_text.log_started` (npc_quest_text.log_started): Untranslated internal Czech house name `Zelinarkin dum` spoken in English dialogue. — Contains the untranslated internal Czech string 'Zelinarkin dum'.
  - *Current:* "Hannes Fuchs found the wooden conduits broken in the woods, but he is too terrified to face the Bylany farmers himself. He sent me to Zelinarkin dum to ask Robert what happened."
  - *Proposed Rewrite:* "Hannes Fuchs found the wooden conduits broken in the woods, but he is too terrified to face the Bylany farmers himself. He sent me to Bylany to ask a farmer named Robert what happened."
- **[MINOR] M05** (bible_period) at `npc_quest_lines.agreed` (npc_quest_lines.agreed): Untranslated internal Czech house name `Zelinarkin dum` spoken in English dialogue. — Contains the untranslated internal Czech string 'Zelinarkin dum'.
  - *Current:* "Thank Christ! You'll find him at Zelinarkin dum by the well in Bylany. Just follow the path south-west from here and you can't miss it."
  - *Proposed Rewrite:* "Thank Christ! You'll find him at his house by the well in Bylany. Just follow the path south-west from here and you can't miss it."
- **[MINOR] M06** (bible_period) at `npc_quest_lines.refuse` (npc_quest_lines.refuse): Matched `poor maintenance`: Modern idiom, legalism, or post-1403 anachronism. — The phrase 'poor maintenance' is a modern, slightly bureaucratic idiom that clashes with 1403 commoner speech.
  - *Current:* "Tell Hannes Fuchs his timber is rotting in the ground from poor maintenance, and it's Kuttenberg's own fault for not mending them."
  - *Proposed Rewrite:* "Tell Hannes Fuchs his timber is rotting in the ground because it's old, and it's Kuttenberg's own fault for not replacing it."
- **[POLISH] L07** (voice_fluency) at `npc_quest_text.log_abandoned` (npc_quest_text.log_abandoned): The abandoned log is dry and lacks Henry's typical journaling shrug.
  - *Proposed Rewrite:* "I wanted to help Hannes Fuchs with his broken pipes, but nothing came of it. What can you do."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up `greet_offer` sequence has an empty string, meaning the giver stays silent before the choice menu opens.
  - *Proposed Rewrite:* "Sakra, the plan shows where the pipes run, but my troubles aren't over!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Generic fallback opener ('Is there anything I can help you with?') ignores the context of a continuing quest chain.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "What's wrong with the pipes now?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (npc_quest_lines.accept): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Generic accept line (`SKILL.md` §10.A violation).
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll go and have a word with this Robert."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows logically; reveals the true motive effectively. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Exposition skip works perfectly. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Fallback to threaten maps well in conversation. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Calling the farmer's bluff with the bailiff is valid and satisfying. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Paying Robert costs 10 groschen, which is the same as the final quest reward, resulting in zero net profit for the player. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | The lie is plausible and accepted. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Keeping quiet logically angers the giver. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Handled cleanly. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Properly registered, though the journal text is slightly dry. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Hannes Fuchs | `kkut_additive_man_84` | Kuttenberg | `(3016.0, 774.8, 57.3)` | `#player:SetWorldPos({x=3016.0, y=774.8, z=57.3})` |
| **target** | Robert | `kbyl_man_11` | Bylany | `(1674.3, 1047.1, 102.6)` | `#player:SetWorldPos({x=1674.3, y=1047.1, z=102.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Hannes Fuchs:** *"Sections of the wooden pipe in the woods are missing. It must be those rough Bylany farmers, but I dare not go near them. Ask Robert in the village what he knows, and I'll pay you a fair purse."*
3. **Pick Choice:** `"What makes you so sure it's them?"` → **Henry:** *"What makes you so sure it's them?"*
4. **Hannes Fuchs:** *"The pipes follow the brook right past their fields. Who else would have the malice to drag heavy, wet timber out of the mud?"*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Hannes Fuchs:** *"Thank Christ! You'll find him at Zelinarkin dum by the well in Bylany. Just follow the path south-west from here and you can't miss it."*
7. **HUD Objective:** `Ask Robert about the missing wooden pipes.`
8. **Journal Entry:** *"Hannes Fuchs found the wooden conduits broken in the woods, but he is too terrified to face the Bylany farmers himself. He sent me to Zelinarkin dum to ask Robert what happened."*
9. **Pick Choice:** `"Hannes Fuchs sent me. He wants to know who is digging up the town's wooden pipes in the woods."` → **Henry:** *"Hannes Fuchs sent me. He wants to know who is digging up the town's wooden pipes in the woods."*
10. **Robert:** *"Tell Hannes Fuchs his timber is rotting in the ground from poor maintenance, and it's Kuttenberg's own fault for not mending them."*
11. **Pick Choice:** `"If the master doesn't know why they're breaking, he'll just send guards to watch the line. Better to come to an arrangement."` → **Henry:** *"If the master doesn't know why they're breaking, he'll just send guards to watch the line. Better to come to an arrangement."*
12. **Robert:** *"Sakra. We pull them for firewood because Kuttenberg takes our water in the dry months. Tell the master to promise us our summer share, and we'll leave the timber be."*
13. **Journal Entry:** *"Robert finally admitted the village takes the pipes for firewood because the town drains their brook dry. He promised they will stop if the new master leaves them their summer share."*
14. **Opening Greeting (Hannes Fuchs):** *"Please tell me you've spoken with Robert. If those Bylany farmers keep taking the timber, I'll be answering to the council by the end of the week!"*
15. **Pick Choice:** `"The village burns your timber because the town drinks their brook dry. Promise their summer share and they'll stop."` → **Henry:** *"The village burns your timber because the town drinks their brook dry. Promise their summer share and they'll stop."*
16. **Hannes Fuchs:** *"So they pull them for the hearth? Sakra, I'll have to speak with the council about this summer water. Here is what I promised you."*
17. **Journal Entry:** *"I told Hannes that the farmers burn his conduits because the town takes their summer water. He paid me the groschen, dreading what the council will say."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Hannes Fuchs sent me. He wants to know who is di…"` → `"If the master doesn't know why they're breaking,…"` → `"The village burns your timber because the town d…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"What makes you so sure it's them?"` → `"I'll help you."` → `"Hannes Fuchs sent me. He wants to know who is di…"` → `"If the master doesn't know why they're breaking,…"` → `"You can tell me, or I can tell the bailiff you'r…"` → `"The village burns your timber because the town d…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"What makes you so sure it's them?"` → `"I'll help you."` → `"Hannes Fuchs sent me. He wants to know who is di…"` → `"You can tell me, or I can tell the bailiff you'r…"` → `"The village burns your timber because the town d…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"What makes you so sure it's them?"` → `"I'll help you."` → `"Hannes Fuchs sent me. He wants to know who is di…"` → `"I'll give you a nice purse of groschen if you te…"` → `"The village burns your timber because the town d…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"What makes you so sure it's them?"` → `"I'll help you."` → `"Nobody is stealing the timber. The pipes are jus…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"What makes you so sure it's them?"` → `"I'll help you."` → `"Hannes Fuchs sent me. He wants to know who is di…"` → `"If the master doesn't know why they're breaking,…"` → `"I know what happened to the pipes, but I'm keepi…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Robert is dead. I couldn't get anything out of h…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"What makes you so sure it's them?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest d1af27512095
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest d1af27512095 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest d1af27512095 --all-paths
```

