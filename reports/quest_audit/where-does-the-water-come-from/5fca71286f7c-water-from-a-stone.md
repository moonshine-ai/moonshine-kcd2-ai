# Water From a Stone (`5fca71286f7c`) — Score: **75.3 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Water From a Stone* (`where-does-the-water-come-from`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `9` (`15/25` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully sets up a chained narrative true to the 'Water From a Stone' source story. The dialogue is grounded, using accurate locations (Bylany, Sedletz monastery) and period anxieties (bailiff's levy). However, there is a major mechanical contradiction in the `giver_lied` branch regarding the reward (groschen vs. market credit info), an ungated `help_replies` spoiler from Hannes that ruins the quest premise, and the target Alan runs `farming` and `milling` routines despite being a miner.

**Player Experience:** The player encounters a stressed Pipe Master, navigates a stubborn miner, and is smoothly chained into the next quest regarding the monastery. The interaction is punchy, the stakes are clear, and the characters feel rooted in their Kuttenberg trades.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **21.7** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **75.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | Overall logical flow, but the lie branch suffers a major contradiction between the dialogue paying groschen and the journal claiming an information reward. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | No missing exposition in the strict paths, but Hannes's ungated help replies bleed post-quest state into the pre-quest world. |
| **Voice & Journal Fluency** | **5 / 5** | Excellent commoner and craftsman voice. Appropriate use of 'Kurva' and 'Sakra', and Henry's lines are practical and direct. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Perfectly grounded in the town's geography, water politics, and the social friction between locals and council-hired outsiders. |
| **Fun, Stakes & Agency** | **4 / 5** | Good human stakes for Hannes, clear animosity from Alan. The chaining directly into the follow-up quest is handled seamlessly. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Water From a Stone*) | **`SYMPATHETIC`** | Effectively adapts the first stage of the source story, translating the tavern brawl into standard engine branch solutions (threaten, pay, persuade) while capturing the core tension of the Prague outsider vs. local miner. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Correctly references the Kutná Hora timber pipe systems (roury) running from Bylany springs across monastery lands, aligning perfectly with period realities and geographical limits. |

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

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Alan's daily schedule has him farming and milling instead of mining. Hannes's freeform help replies contain an ungated post-quest spoiler.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Hannes Fuchs (`kkut_additive_man_84`) | townsman | burgher (~882g): clothes: Embroidered coat; headwear: Embroidered hood | **`PASS`** | Bio, appearance, and schedule checked. |
| **target** | Alan (`kkut_additive_man_280`) | miner | labourer (~160g): clothes: Miner's tunic; headwear: Work scarf | **`RECAST_NPC`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L02** (reward_world) at `npc_quest_lines.lie_reply` (P6.12 / P6.13): In P6.12 Hannes says 'Take your twenty groschen' (and mechanics pay 20 groschen), but the `log_completed_lied` says he paid Henry by telling him who in the market gives credit.
  - **Option 1:** Change the reward to 20 groschen in the journal to match the dialogue.
  - **Option 2:** Change the reward_kind to `slate` and rewrite `lie_reply` to have Hannes give the market credit information instead of groschen.
- **[MINOR] L04** (voice_fluency) at `npc_quest_lines.open` (P3.14): When failing the persuade check, the dialogue loops back to the `open` line, causing Henry to repeat 'Hannes Fuchs wants to know where the town's water comes from' verbatim, which sounds disjointed right after Alan's rejection.
  - **Option 1:** Make `open` a one-time entry node and route fallback directly to the choice hub.
  - **Option 2:** Add a `hub_reentry` line for Henry like 'We still need to talk about the water.'

### B. Auto-Fixable by Model Pass (`2` issues)

- **[MAJOR] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_seed_answer[Hannes Fuchs:help_0].text` (npc_seed_answer[Hannes Fuchs:help_0].text): Hannes's first freeform help reply claims the water is flowing again, which is a post-quest resolution spoiler active even before the quest begins.
  - *Proposed Bio Update:* "Please, leave me be. I must figure out how to keep the town's water flowing before the bailiff notices my dry fountain."
- **[MAJOR] L03** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_additive_man_280]` (Alan's Bio): Alan is a miner but runs `farming` and `milling` routines at `sesivaniToniciFighters` (a fight club location).
  - *Recast / Bio Action:* "Recast to `havirskyTurnaj_animchar_22` (Johannes the Bull) or another miner with appropriate mining or loitering/tavern routines."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Hannes Fuchs"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Alan"]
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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth exposition and resolution with a clean chain to the next quest. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **WALKED** |  |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | When the check fails, Henry repeats his opening line verbatim upon re-entering the dialogue hub. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **WALKED** |  |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **WALKED** |  |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Dialogue pays groschen, but the journal claims Henry was paid in market credit information. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **WALKED** |  |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **WALKED** |  |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **WALKED** |  |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Hannes Fuchs | `kkut_additive_man_84` | Kuttenberg | `(3016.0, 774.8, 57.3)` | `#player:SetWorldPos({x=3016.0, y=774.8, z=57.3})` |
| **target** | Alan | `kkut_additive_man_280` | Kuttenberg | `(2861.0, 667.0, 0.0)` | `#player:SetWorldPos({x=2861.0, y=667.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Hannes Fuchs):** *"<weeping> What am I going to do? The fountain is dry and I have no map!"*
2. **Pick Choice:** `"Why are you sitting by a dry fountain crying?"` → **Henry:** *"Why are you sitting by a dry fountain crying?"*
3. **Hannes Fuchs:** *"Please, the apprentice fled with every map and I don't know where the fountain water comes from! Alan the miner knows, but he hates Prague men. Get the answer from him, and I'll pay you twenty groschen."*
4. **Pick Choice:** `"Why did the apprentice take the plans?"` → **Henry:** *"Why did the apprentice take the plans?"*
5. **Hannes Fuchs:** *"He was owed back wages when the old master was murdered! He panicked, packed every scrap of parchment in the chest and fled into the night."*
6. **Pick Choice:** `"I'll go talk to Alan for you."` → **Henry:** *"I'll go talk to Alan for you."*
7. **Hannes Fuchs:** *"Thank the Lord! You'll find Alan sitting at the tavern during the day. Just head down the street and see what you can get out of him."*
8. **HUD Objective:** `Ask Alan about the water.`
9. **Journal Entry:** *"Hannes Fuchs needs to know where the town's water comes from. He sent me to the tavern to ask a miner named Alan, who hates him."*
10. **Pick Choice:** `"Hannes Fuchs wants to know where the town's water comes from."` → **Henry:** *"Hannes Fuchs wants to know where the town's water comes from."*
11. **Alan:** *"Tell the Prague man he's paid a council wage to know his trade, and he can go find it himself!"*
12. **Pick Choice:** `"If he fails, the bailiff will just force another local man to fix it. Do you want that?"` → **Henry:** *"If he fails, the bailiff will just force another local man to fix it. Do you want that?"*
13. **Alan:** *"Kurva, fine. It's piped in from the springs at Bylany along the brook, on monastery land. Every miner knows it."*
14. **Journal Entry:** *"Alan told me the town gets its water from the springs at Bylany."*
15. **Opening Greeting (Hannes Fuchs):** *"Mein Gott, the bailiff will be making his rounds soon! Did you manage to get anything out of Alan at the tavern?"*
16. **Pick Choice:** `"It's piped in from the springs at Bylany, on the monastery's land."` → **Henry:** *"It's piped in from the springs at Bylany, on the monastery's land."*
17. **Hannes Fuchs:** *"Bylany, on the monastery lands! That explains everything. Thank you, lad, here are your twenty groschen."*
18. **Hannes Fuchs:** *"The water comes from Bylany! But without the abbey's plan to trace the conduits, I'll never find the leak, and the bailiff will take me for the levy. Kunz Neumann holds the parchment. Bring it to me, and my Lene will fix you a hot meal and a place by the fire."*
19. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
20. **Hannes Fuchs:** *"Thank the saints! He lodges right by Jewish Street. Just head north-east from here, past the baker's and the old well. Please, don't let him turn you away!"*
21. **Journal Entry:** *"I told Hannes Fuchs the fountain water runs from springs at Bylany, and he paid me twenty groschen."*
22. **HUD Objective:** `[Chained Follow-Up Quest `2ce1b27ac5b9` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Why are you sitting by a dry fountain crying?"` → `"I'll go talk to Alan for you."` → `"Hannes Fuchs wants to know where the town's wate…"` → `"If he fails, the bailiff will just force another…"` → `"It's piped in from the springs at Bylany, on the…"` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Why are you sitting by a dry fountain crying?"` → `"Why did the apprentice take the plans?"` → `"I'll go talk to Alan for you."` → `"Hannes Fuchs wants to know where the town's wate…"` → `"If he fails, the bailiff will just force another…"` → `"Hannes Fuchs wants to know where the town's wate…"` → `"Tell me where it comes from, or I'll drag you ou…"` → `"It's piped in from the springs at Bylany, on the…"` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Why are you sitting by a dry fountain crying?"` → `"Why did the apprentice take the plans?"` → `"I'll go talk to Alan for you."` → `"Hannes Fuchs wants to know where the town's wate…"` → `"Tell me where it comes from, or I'll drag you ou…"` → `"It's piped in from the springs at Bylany, on the…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Why are you sitting by a dry fountain crying?"` → `"Why did the apprentice take the plans?"` → `"I'll go talk to Alan for you."` → `"Hannes Fuchs wants to know where the town's wate…"` → `"Here's a purse for your trouble. Just tell me wh…"` → `"It's piped in from the springs at Bylany, on the…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Why are you sitting by a dry fountain crying?"` → `"Why did the apprentice take the plans?"` → `"I'll go talk to Alan for you."` → `"Alan said the old springs have dried up complete…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Why are you sitting by a dry fountain crying?"` → `"Why did the apprentice take the plans?"` → `"I'll go talk to Alan for you."` → `"Hannes Fuchs wants to know where the town's wate…"` → `"If he fails, the bailiff will just force another…"` → `"I know the answer, but I'm keeping it to myself."`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Why are you sitting by a dry fountain crying?"` → `"I'll go talk to Alan for you."` → `"Alan is dead, so he won't be telling anyone."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Why are you sitting by a dry fountain crying?"` → `"Why did the apprentice take the plans?"` → `"I'll go talk to Alan for you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 5fca71286f7c
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5fca71286f7c --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5fca71286f7c --all-paths
```

