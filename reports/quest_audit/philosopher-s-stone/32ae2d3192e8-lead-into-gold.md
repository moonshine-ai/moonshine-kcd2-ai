# Lead into Gold (`32ae2d3192e8`) — Score: **53.5 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fools and their Money* (`philosopher-s-stone`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`15/26` scripted sequences covered)
- **Follows**: `59d7bf630d5b` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully adapts the middle beat of the 'Fools and their Money' storyline, capturing period-authentic alchemical fraud and the desperation of the disgraced monk. However, it suffers from a severe epistemic leak where Brother Basil's freeform bio opinions prematurely reveal the merchant's identity before the quest even starts, ruining the mystery. Additionally, the 'lie' branch allows Henry to magically guess the unvisited target's specific alibi, and there is an awkward conversational stitching loop when persuasion fails.

**Player Experience:** Players will enjoy confronting the fraudulent apothecary, who defends his actions with authentic period rhetoric about the 'Great Work' and 'reagents.' The branching paths offer standard agency with bribe, threaten, and persuasion options. However, players who engage in freeform chat with Basil before starting the quest will have the central mystery spoiled, and those who fail the persuasion check will notice a robotic repetition of the opening dialogue lines before being allowed to threaten or pay.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **53.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The core plot is functional, but the internal logic is broken by the bio spoiler leaking the twist and the lie branch allowing Henry to guess the target's alibi without meeting him. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Severe issues: the bio spoiler leaks the resolution before the quest begins, and the 'giver_lied' branch relies on unearned knowledge of the target's specific excuse. |
| **Voice & Journal Fluency** | **4 / 5** | Strong KCD2 voices overall, with appropriate gallows humor in death logs and period-accurate vocabulary. However, the exact repetition of opener and refusal lines upon persuasion failure creates an awkward robotic loop. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent integration of alchemical fraud and religious desperation. Minor slip with Basil giving cardinal walking directions from Sedletz to a bathhouse in the Certovka (Prague) area hub. |
| **Fun, Stakes & Agency** | **3 / 5** | A standard coercion loop that works mechanically but drops the source story's more engaging counter-scam proposition. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fools and their Money*) | **`PARTIAL_DRIFT`** | The original story had the alchemist present as a sympathetic figure whose bad conscience leads him to propose a clever counter-scam to trick the merchant and recover the chalice. This scene simplifies him into a hostile witness who is merely coerced into giving up a name, bypassing the source story's unique hook. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The quest effectively leverages the 14th-century reality of destitute alchemists using gilded lead and fake transmutation devices to defraud clerics, directly echoing Pope John XXII's decrees and Chaucerian satire. |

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

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Brother Basil's ungated opinions prematurely reveal that Tobias the merchant bought the chalice, completely breaking the epistemic gating of the quest where Henry is supposed to discover this information from Joseph.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Brother Basil (`ksed_man_2`) | monk | clergy (~315g): headwear: Cleric's hood | **`UPDATE_BIO`** | Ungated opinion about Tobias explicitly spoils the quest's core revelation. |
| **target** | Joseph Thatcher (`kcer_man_4`) | apothecary | burgher (~533g): clothes: Gallant coat; headwear: Embroidered hood | **`PASS`** | Bio, routine, and appearance align with his role as a destitute apothecary sweeping floors at a bathhouse. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L05** (voice_fluency) at `npc_quest_lines.Skald Flow` (P3.14): When persuasion fails, the dialogue loops back to repeating Henry's exact opener and Joseph's exact refusal before presenting the threaten/pay options, creating an awkward robotic exchange.
  - **Option 1:** Relink the failed persuasion node in Skald to jump directly to the root of the other coercion options (threaten/pay)
  - **Option 2:** Add a specific fallback transition line so Joseph prompts the next options naturally without repeating the opener

### B. Auto-Fixable by Model Pass (`5` issues)

- **[BLOCKER] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[ksed_man_2->Tobias].text` (npc_opinion): Brother Basil's ungated opinion about Tobias explicitly states that the merchant bought the chalice from the apothecary, completely spoiling the mystery Henry is supposed to uncover during the quest.
  - *Proposed Bio Update:* "I know nothing of the merchants in Kuttenberg. I am forbidden from entering the town."
- **[MAJOR] L02** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.lie` (P6.11): Henry magically guesses Joseph's specific excuse (that he melted the chalice down for his alchemical gold) without ever visiting him. Henry should invent a generic lie instead of mind-reading the unvisited target's alibi.
  - *Proposed Rewrite:* "Joseph told me the truth. He already sold it to a passing merchant who left for Prague."
- **[MAJOR] L03** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.lie_reply` (P6.12): Updating Basil's reaction to match the fixed generic lie, so it no longer references the magically guessed melting excuse.
  - *Proposed Rewrite:* "Sold it? Dear God, then it's truly gone. I traded my eternal soul for nothing. Here is your wine, lad. Leave me to my prayers."
- **[MAJOR] L04** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_lied` (P6.13): Journal needs to reflect the fixed generic lie rather than the unearned excuse.
  - *Proposed Rewrite:* "I lied to Brother Basil and told him Joseph had already sold the chalice to a passing merchant. He took it for the truth and paid me with the promised abbey wine."
- **[MINOR] L06** (bible_period) `[fix:QUEST_TEXT]` at `npc_quest_lines.agreed` (P1.07): Basil tells Henry to 'follow the road west' from Sedletz to reach the Certovka bathhouse. Certovka is a Prague location in KCD2, making a cardinal direction walking instruction from Kuttenberg district nonsensical.
  - *Proposed Rewrite:* "God bless you. You'll find him working at the Certovka bathhouse, right by the tavern."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth exposition and resolution. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Functions correctly without the optional context. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Conversational loop: Henry and Joseph repeat their exact opener and refusal lines immediately after the failed persuasion. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Intimidation branch works cleanly. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **PASS** | Bribe logic is sound. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Henry guesses the unvisited target's specific excuse (melting the chalice for gold) out of thin air. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Appropriate withholding of information. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Dry, period-appropriate reaction to the target's death. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard shrug off. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Brother Basil | `ksed_man_2` | Sedletz | `(3883.1, 746.8, 28.5)` | `#player:SetWorldPos({x=3883.1, y=746.8, z=28.5})` |
| **target** | Joseph Thatcher | `kcer_man_4` | certovka | `(2961.7, 2883.9, 104.7)` | `#player:SetWorldPos({x=2961.7, y=2883.9, z=104.7})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Brother Basil):** *"Please, good Christian... could you spare a moment for a ruined man?"*
2. **Pick Choice:** `"You look like you're in a bad way. What's wrong?"` → **Henry:** *"You look like you're in a bad way. What's wrong?"*
3. **Brother Basil:** *"Joseph took our silver chalice for his box. He's at the Certovka bathhouse, but I'm forbidden from town. Find out if he still has it, and I'll give you a bottle of the abbey's wine."*
4. **Pick Choice:** `"How did an apothecary get a church chalice?"` → **Henry:** *"How did an apothecary get a church chalice?"*
5. **Brother Basil:** *"I traded it to him for a wooden box he claimed made gold. I was mad with the pain in my hand and desperate for coin to heal it."*
6. **Pick Choice:** `"I'll go to the bathhouse and ask him."` → **Henry:** *"I'll go to the bathhouse and ask him."*
7. **Brother Basil:** *"God bless you. You'll find him working at the Certovka bathhouse, right by the tavern. Just follow the road west."*
8. **HUD Objective:** `Find out where Joseph put the chalice.`
9. **Journal Entry:** *"Brother Basil is stuck at the Sedletz beggars' camp and wants to know what Joseph the apothecary did with a stolen chalice. I should look for him at the Certovka bathhouse."*
10. **Pick Choice:** `"Brother Basil sent me. He wants to know exactly what you did with that silver chalice."` → **Henry:** *"Brother Basil sent me. He wants to know exactly what you did with that silver chalice."*
11. **Joseph Thatcher:** *"Tell Basil I melted it down days ago! It's gone, turned to slag for the Great Work, as I told him it would be."*
12. **Pick Choice:** `"You barely have enough coin to feed yourself, let alone buy enough charcoal to melt down a heavy silver cup. Don't lie to me."` → **Henry:** *"You barely have enough coin to feed yourself, let alone buy enough charcoal to melt down a heavy silver cup. Don't lie to me."*
13. **Joseph Thatcher:** *"Alright, keep your voice down! I didn't melt it. I sold it whole to Tobias the merchant at the baker's house so I could buy reagents."*
14. **Journal Entry:** *"I got the truth out of Joseph. He didn't melt the chalice down for his alchemical experiments at all, but sold it whole to Tobias the merchant for reagents."*
15. **Opening Greeting (Brother Basil):** *"Walk steadfast, my son. Were you able to find Joseph the apothecary and ask about the chalice?"*
16. **Pick Choice:** `"Joseph didn't melt it down. He sold it to a merchant named Tobias."` → **Henry:** *"Joseph didn't melt it down. He sold it to a merchant named Tobias."*
17. **Brother Basil:** *"Lord preserve us, Tobias the merchant has it? Then it isn't ruined yet. Here, take the wine, as I promised."*
18. **Brother Basil:** *"The apothecary sold it to Tobias? Merciful God! I need that heavy silver chalice with the dented rim to earn Bynyek's forgiveness, or I'll be left to rot in this beggars' camp forever. I only have an old pilgrim's badge to offer you."*
19. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
20. **Brother Basil:** *"God bless you. You'll find Tobias by day right near Jewish Street in Kuttenberg, by the baker's house. It's just a short walk to the south-west."*
21. **Journal Entry:** *"I told Brother Basil that his stolen chalice was sold to a merchant named Tobias. He gave me a bottle of abbey wine and seemed terrified of what he had to do next."*
22. **HUD Objective:** `[Chained Follow-Up Quest `c40a9b4e8264` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're in a bad way. What's wrong?"` → `"I'll go to the bathhouse and ask him."` → `"Brother Basil sent me. He wants to know exactly …"` → `"You barely have enough coin to feed yourself, le…"` → `"Joseph didn't melt it down. He sold it to a merc…"` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're in a bad way. What's wrong?"` → `"How did an apothecary get a church chalice?"` → `"I'll go to the bathhouse and ask him."` → `"Brother Basil sent me. He wants to know exactly …"` → `"You barely have enough coin to feed yourself, le…"` → `"Brother Basil sent me. He wants to know exactly …"` → `"You can tell me the truth, or I can start breaki…"` → `"Joseph didn't melt it down. He sold it to a merc…"` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're in a bad way. What's wrong?"` → `"How did an apothecary get a church chalice?"` → `"I'll go to the bathhouse and ask him."` → `"Brother Basil sent me. He wants to know exactly …"` → `"You can tell me the truth, or I can start breaki…"` → `"Joseph didn't melt it down. He sold it to a merc…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"You look like you're in a bad way. What's wrong?"` → `"How did an apothecary get a church chalice?"` → `"I'll go to the bathhouse and ask him."` → `"Brother Basil sent me. He wants to know exactly …"` → `"I've got a purse of silver here. Tell me where t…"` → `"Joseph didn't melt it down. He sold it to a merc…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like you're in a bad way. What's wrong?"` → `"How did an apothecary get a church chalice?"` → `"I'll go to the bathhouse and ask him."` → `"Joseph told me the truth. He melted the chalice …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like you're in a bad way. What's wrong?"` → `"How did an apothecary get a church chalice?"` → `"I'll go to the bathhouse and ask him."` → `"Brother Basil sent me. He wants to know exactly …"` → `"You barely have enough coin to feed yourself, le…"` → `"I know what happened to it, but I'm not going to…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're in a bad way. What's wrong?"` → `"I'll go to the bathhouse and ask him."` → `"Joseph is dead. You'll never know what happened …"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're in a bad way. What's wrong?"` → `"How did an apothecary get a church chalice?"` → `"I'll go to the bathhouse and ask him."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 32ae2d3192e8
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 32ae2d3192e8 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 32ae2d3192e8 --all-paths
```

