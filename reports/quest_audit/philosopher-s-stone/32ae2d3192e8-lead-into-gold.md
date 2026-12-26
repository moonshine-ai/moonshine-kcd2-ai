# Lead into Gold (`32ae2d3192e8`) — Score: **51.7 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fools and their Money* (`philosopher-s-stone`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`15/25` scripted sequences covered)
- **Follows**: `59d7bf630d5b` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully adapts the second act of 'Fools and their Money', casting a desperate bathhouse apothecary as the fraudulent alchemist. The dialogue is generally well-written and fits the period. However, there are significant epistemic breaches: Henry magically knows the apothecary's cover story on the lie path without ever speaking to him, and assumes the apothecary is broke on the persuade path even if the player skipped the exposition. Additionally, the quest promises a physical wine reward but fails to deliver it due to an empty reward class, and a follow-up offer line contradicts the giver's established location at the beggars' camp.

**Player Experience:** Players will enjoy confronting the apothecary and uncovering his desperate attempts to fund his 'Great Work.' The multiple resolution paths (threaten, pay, persuade) offer good agency. However, players who choose to lie immediately will be confused when Henry cites an excuse he never heard, and players who complete the quest will be frustrated when the promised bottle of abbey wine never appears in their inventory.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **12.2** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **51.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The core plot works well, but the missing physical reward and the contradiction regarding Basil's location ('confined to the house' vs. 'beggars' camp') drag down the narrative coherence. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Major breaches: Henry magically knows Joseph's 'melted it down for experiments' excuse on the lie path without meeting him, and assumes Joseph is broke on the persuade path even if the player skipped the exposition. |
| **Voice & Journal Fluency** | **4 / 5** | NPC voices are strong and distinct, but Henry relies on generic fallback lines for his opener and accept prompts, and the walk-up greet_offer is empty. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent use of alchemical terminology and period texture, but marred by anachronistic time-based distances ('half an hour's walk') and compass bearings. |
| **Fun, Stakes & Agency** | **4 / 5** | The confrontation with the apothecary is engaging, and the multiple ways to extract the truth (threaten, pay, persuade) provide satisfying player agency. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fools and their Money*) | **`SYMPATHETIC`** | The quest perfectly adapts the middle section of the source story, logically splitting the confrontation with the alchemist into its own scene and maintaining the alchemist's desperate, pathetic characterization. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The depiction of a desperate amateur alchemist melting down (or claiming to melt down) church silver for the 'Great Work' aligns perfectly with the 1317 papal decree and 1408 Prague corrector records regarding alchemical fraud. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Pope John XXII, Extravagantes 'Spondent quas non exhibent' (1317) & Chaucer, The Canon's Yeoman's Tale (c. 1390s)** (*Primary Period Work / Event*, 1317 & c. 1390s · Papal canon law & Anglo-Bohemian court era): Both canon law and late-14th-century satire describe destitute alchemists staging rigged transmutation demonstrations with pre-hidden gold/silver to gull clerics into parting with church or personal silver.
  - *Citation:* Pope John XXII, Decretal Spondent quas non exhibent (1317, against alchemical gold-makers defrauding clerics and laymen); Geoffrey Chaucer, The Canterbury Tales: The Canon's Yeoman's Tale (c. 1390s, tricking a priest with concealed metal in a hollow rod/crucible). — [Primary Edition](https://en.wikipedia.org/wiki/The_Canon%27s_Yeoman%27s_Tale)
- **Corrector of the clergy 1407–10 (#3517)** (*14th-c. Bohemian Archival Parallel*, 1408 · Německý Brod / Uherský Brod (Broda Theotincali / Ungaricali)): 1408 Prague corrector of the clergy record of Blasius of Brod confessing to alchemical/metallurgical coin fraud. (Archival summary: Blasius de Broda Theotunicali confessed to counterfeiting groschen coins, stating he began six years ago but only worked at it for about a year and a half or less.)
  - *Citation:* Adámek, Jan, Archiv český XLIII. Acta correctoris cleri civitatis et diocesis Pragensis annis 1407-1410 comparata (2018), p. 180 [Record #3517]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1323?lpage=180) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1323/220.jpg)
  - *Primary Excerpt (trans.):* "whom he interrogated the same, from how many years he began to work the money of groschen. He responded, that from six years, but only for a middle other year or less he worked the same."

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
            <h3>Pope John XXII, Extravagantes &#x27;Spondent quas non exhibent&#x27; (1317) &amp; Chaucer, The Canon&#x27;s Yeoman&#x27;s Tale (c. 1390s)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">1317 &amp; c. 1390s · Papal canon law &amp; Anglo-Bohemian court era</p>
          <p>Both canon law and late-14th-century satire describe destitute alchemists staging rigged transmutation demonstrations with pre-hidden gold/silver to gull clerics into parting with church or personal silver.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Pope John XXII, Decretal Spondent quas non exhibent (1317, against alchemical gold-makers defrauding clerics and laymen); Geoffrey Chaucer, The Canterbury Tales: The Canon&#x27;s Yeoman&#x27;s Tale (c. 1390s, tricking a priest with concealed metal in a hollow rod/crucible).</span>
            <span class="source-links"><a href="https://en.wikipedia.org/wiki/The_Canon%27s_Yeoman%27s_Tale" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Corrector of the clergy 1407–10 (#3517)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1408 · Německý Brod / Uherský Brod (Broda Theotincali / Ungaricali)</p>
          <p>1408 Prague corrector of the clergy record of Blasius of Brod confessing to alchemical/metallurgical coin fraud. (Archival summary: Blasius de Broda Theotunicali confessed to counterfeiting groschen coins, stating he began six years ago but only worked at it for about a year and a half or less.)</p>
          <blockquote class="source-quote">&ldquo;whom he interrogated the same, from how many years he began to work the money of groschen. He responded, that from six years, but only for a middle other year or less he worked the same.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Adámek, Jan, Archiv český XLIII. Acta correctoris cleri civitatis et diocesis Pragensis annis 1407-1410 comparata (2018), p. 180 [Record #3517].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1323?lpage=180" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1323/220.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] M05** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`reward_kind='wine' (a bottle of the abbey's own wine, better than anything an inn pours)` — slate: "a bottle of the abbey's own wine, better than anything an inn pours"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The quest promises and logs a physical reward ('a bottle of the abbey's own wine'), but reward_groschen is 0 and reward_class is empty, meaning Henry receives nothing in his inventory.)
  - *Current text:* "Lord preserve us, Tobias the merchant has it? Then it isn't ruined yet. Here, take the wine, as I promised."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Assign a specific wine item GUID (e.g., `wine_fine`) to `reward_class`.
  - **Option 5:** Change the promised reward in `offer` and `thanks` to a few groschen he collected from begging, and set `reward_groschen`.

### B. Auto-Fixable by Model Pass (`8` issues)

- **[MAJOR] L02** (epistemic) at `npc_quest_lines.lie` (P6.10): Henry magically knows Joseph's cover story ('He melted the chalice down for his experiments') even if the player never visited Joseph to hear it.
  - *Proposed Rewrite:* "He doesn't have it anymore. He melted it down to a lump of silver."
- **[MAJOR] L03** (epistemic) at `npc_quest_lines.persuade` (P1.11): Henry claims Joseph 'barely has enough coin to feed yourself', which Henry has no way of knowing if the player skipped the optional 'more' dialogue and just met Joseph.
  - *Proposed Rewrite:* "You're an apothecary at a bathhouse, not a master smith. You don't have a furnace hot enough to melt down a heavy silver cup. Don't lie to me."
- **[MAJOR] L04** (narrative_sense) at `npc_quest_text.offer` (P1.17): Basil says he is 'kept confined to the house forever', which contradicts his actual location (the beggars' camp) and the Predecessor Scene where he states he was 'cast out into the dirt'.
  - *Proposed Rewrite:* "The apothecary sold it to Tobias? Merciful God! I need that heavy silver chalice with the dented rim to earn Bynyek's forgiveness, or I'm stuck in this beggars' camp forever. I only have an old pilgrim's badge to offer you."
- **[MINOR] L05** (epistemic) at `npc_quest_lines.log_told` (P4.13): The journal states Joseph sold the chalice 'for reagents', even on the pay and threaten paths where Joseph explicitly says he sold it 'to buy more charcoal' or 'for a few groschen'.
  - *Proposed Rewrite:* "I got the truth out of Joseph. He didn't melt the chalice down at all, but sold it whole to Tobias the merchant."
- **[MINOR] M04** (bible_period) at `npc_quest_lines.agreed` (P1.06): Matched `half an hour's walk`: Time-based walking distance (`an hour's walk`); `bible.md` §3.2 & §8 require directions by landmark and road. — Uses anachronistic time-based distance ('half an hour's walk') instead of landmark directions. — Uses a compass bearing ('to the south-west') instead of landmark directions.
  - *Current:* "God bless you. You'll find him working at the Certovka bathhouse, right by the tavern. From here it's about half an hour's walk to the west."
  - *Proposed Rewrite:* "God bless you. You'll find Tobias by day right near Jewish Street in Kuttenberg, by the baker's house."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (P1.01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up greet_offer is empty, leaving the giver silent before the choice menu opens.
  - *Proposed Rewrite:* "You there! Please, a moment of your time. I need someone to go into the town."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (P1.01): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses the generic fallback opener ('Is there anything I can help you with?') instead of reacting to the giver's visible distress or cradled hand.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You're cradling that hand like it's broken. What happened?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (P1.05): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Uses the generic fallback accept ('I'll help you.') instead of a contextual statement of intent.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll go to the bathhouse and ask him."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Brother Basil"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Joseph Thatcher"]
    Target -- "persuade" --> TurnIn["Return to Brother Basil"]
    Target -- "threaten" --> TurnIn["Return to Brother Basil"]
    Target -- "pay" --> TurnIn["Return to Brother Basil"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Contains the persuade epistemic breach, anachronistic directions, and the location contradiction in the follow-up offer. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Contains the persuade epistemic breach. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Contains the persuade epistemic breach. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Works well, though the journal bleeds slightly by mentioning 'reagents' instead of 'a few groschen'. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **PASS** | Works well, though the journal bleeds slightly by mentioning 'reagents' instead of 'charcoal'. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Henry magically knows Joseph's specific cover story without ever visiting him. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **MINOR_ISSUES** | Contains the persuade epistemic breach. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Clean and logical resolution. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean and logical resolution. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Brother Basil | `ksed_man_2` | Sedletz | `(3883.1, 746.8, 28.5)` | `#player:SetWorldPos({x=3883.1, y=746.8, z=28.5})` |
| **target** | Joseph Thatcher | `kcer_man_4` | certovka | `(2961.7, 2883.9, 104.7)` | `#player:SetWorldPos({x=2961.7, y=2883.9, z=104.7})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Brother Basil:** *"Joseph took our silver chalice for his box. He's at the Certovka bathhouse, but I'm forbidden from town. Find out if he still has it, and I'll give you a bottle of the abbey's wine."*
3. **Pick Choice:** `"How did an apothecary get a church chalice?"` → **Henry:** *"How did an apothecary get a church chalice?"*
4. **Brother Basil:** *"I traded it to him for a wooden box he claimed made gold. I was mad with the pain in my hand and desperate for coin to heal it."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Brother Basil:** *"God bless you. You'll find him working at the Certovka bathhouse, right by the tavern. From here it's about half an hour's walk to the west."*
7. **HUD Objective:** `Find out where Joseph put the chalice.`
8. **Journal Entry:** *"Brother Basil is stuck at the Sedletz beggars' camp and wants to know what Joseph the apothecary did with a stolen chalice. I should look for him at the Certovka bathhouse."*
9. **Pick Choice:** `"Brother Basil sent me. He wants to know exactly what you did with that silver chalice."` → **Henry:** *"Brother Basil sent me. He wants to know exactly what you did with that silver chalice."*
10. **Joseph Thatcher:** *"Tell Basil I melted it down days ago! It's gone, turned to slag for the Great Work, as I told him it would be."*
11. **Pick Choice:** `"You barely have enough coin to feed yourself, let alone buy enough charcoal to melt down a heavy silver cup. Don't lie to me."` → **Henry:** *"You barely have enough coin to feed yourself, let alone buy enough charcoal to melt down a heavy silver cup. Don't lie to me."*
12. **Joseph Thatcher:** *"Alright, keep your voice down! I didn't melt it. I sold it whole to Tobias the merchant at the baker's house so I could buy reagents."*
13. **Journal Entry:** *"I got the truth out of Joseph. He didn't melt the chalice down for his alchemical experiments at all, but sold it whole to Tobias the merchant for reagents."*
14. **Opening Greeting (Brother Basil):** *"Walk steadfast, my son. Were you able to find Joseph the apothecary and ask about the chalice?"*
15. **Pick Choice:** `"Joseph didn't melt it down. He sold it to a merchant named Tobias."` → **Henry:** *"Joseph didn't melt it down. He sold it to a merchant named Tobias."*
16. **Brother Basil:** *"Lord preserve us, Tobias the merchant has it? Then it isn't ruined yet. Here, take the wine, as I promised."*
17. **Brother Basil:** *"The apothecary sold it to Tobias? Merciful God! I need that heavy silver chalice with the dented rim to earn Bynyek's forgiveness, or I'm kept confined to the house forever. I only have an old pilgrim's badge to offer you."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Brother Basil:** *"God bless you. You'll find Tobias by day right near Jewish Street in Kuttenberg, by the baker's house. It's just a short walk to the south-west."*
20. **Journal Entry:** *"I told Brother Basil that his stolen chalice was sold to a merchant named Tobias. He gave me a bottle of abbey wine and seemed terrified of what he had to do next."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Brother Basil sent me. He wants to know exactly …"` → `"You barely have enough coin to feed yourself, le…"` → `"Joseph didn't melt it down. He sold it to a merc…"` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"How did an apothecary get a church chalice?"` → `"I'll help you."` → `"Brother Basil sent me. He wants to know exactly …"` → `"You barely have enough coin to feed yourself, le…"` → `"You can tell me the truth, or I can start breaki…"` → `"Joseph didn't melt it down. He sold it to a merc…"` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"How did an apothecary get a church chalice?"` → `"I'll help you."` → `"Brother Basil sent me. He wants to know exactly …"` → `"You can tell me the truth, or I can start breaki…"` → `"Joseph didn't melt it down. He sold it to a merc…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"Is there anything I can help you with?"` → `"How did an apothecary get a church chalice?"` → `"I'll help you."` → `"Brother Basil sent me. He wants to know exactly …"` → `"I've got a purse of silver here. Tell me where t…"` → `"Joseph didn't melt it down. He sold it to a merc…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"How did an apothecary get a church chalice?"` → `"I'll help you."` → `"Joseph told the truth. He melted the chalice dow…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"How did an apothecary get a church chalice?"` → `"I'll help you."` → `"Brother Basil sent me. He wants to know exactly …"` → `"You barely have enough coin to feed yourself, le…"` → `"I know what happened to it, but I'm not going to…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Joseph is dead. You'll never know what happened …"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"How did an apothecary get a church chalice?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 32ae2d3192e8
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 32ae2d3192e8 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 32ae2d3192e8 --all-paths
```

