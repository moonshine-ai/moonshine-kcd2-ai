# Change for the Worse (`98521309fed1`) — Score: **52.9 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bitter Bread* (`four-copper-groschen`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `8` (`15/25` scripted sequences covered)
- **Follows**: `a5107bcaa496` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest presents a compelling continuation of the Bitter Bread story, but suffers from major epistemic leaks (Henry knowing clues, alibis, and secrets without hearing them) and a missing logical branch for taking the bribe and lying to the giver. Furthermore, Jan the Hare's freeform persona contradicts the outcome of the predecessor quest by claiming he still holds the disputed purse.

**Player Experience:** Players will enjoy confronting the boastful Kvyetoslav, but those who skip optional dialogue will notice Henry citing clues he never heard. Players who take the bribe will be frustrated that they cannot cleanly lie to Jan to earn their silver, being forced to either double-cross Kvyetoslav or stay awkwardly quiet without a proper explanation. Engaging Jan in freeform chat reveals jarring contradictions about the purse he already handed over.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **52.9** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The missing 'took bribe and lied' branch creates a logic gap where Henry takes a bribe for silence but lacks a dedicated way to lie to Jan. The physical coppers are also missing from the narrative flow. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Major epistemic leaks on multiple paths: Henry uses info from 'more' in 'persuade' without hearing it, magically knows the merchant alibi in 'lie', and knows about the mint in 'log_completed_lied' without ever visiting the target. |
| **Voice & Journal Fluency** | **4 / 5** | The dialogue is well-written and fits the characters, capturing the boastful target and the aggrieved giver well, though the epistemic jumps break immersion. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Good use of historical context (Italian Court, washing blanks), but the missing report-to-authority branch and Jan's weird blacksmith schedule are minor issues. |
| **Fun, Stakes & Agency** | **4 / 5** | The core dilemma is interesting and stakes are grounded, but the lack of a proper bribe-and-lie resolution limits satisfying player agency. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Bitter Bread*) | **`PARTIAL_DRIFT`** | The quest adapts the core dilemma of the coiner's bribe, but drifts by losing track of the physical four coppers (which were given to Heinz in the predecessor quest) and completely omitting the 'report to mint-master' branch mentioned in the original story and design notes. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The references to the Italian Court, washing copper blanks, and the hanging offense for coiners are accurate to the period and the cited sources. |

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

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Jan's card and knowledge topics contradict the world state established by the predecessor quest (claiming he still holds the purse). Kvyetoslav asks for coins Henry doesn't have. Jan's physical routine is tied to a blacksmith shop instead of the mines.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Jan the Hare (`kkut_additive_man_317`) | miner | labourer (~107g): clothes: Miner's tunic; headwear: Wanderer's hat | **`UPDATE_BIO`** | Card and heinz_purse knowledge claim he still holds the purse, which he gave away in the predecessor quest. Also needs a recast due to a messy blacksmith daily routine. |
| **target** | Kvyetoslav the Great (`kkut_extras_man_132`) | varlet *(routine: miner)* | labourer (~218g): headwear: Felt hat; weapons: Work axe (axe) | **`UPDATE_BIO`** | His endres_mint knowledge asks for coins Henry doesn't possess. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L04** (reward_world) at `npc_quest_lines.npc_quest_lines` (npc_quest_lines): Henry can take Kvyetoslav's 20-groschen bribe for his silence (gift_take), but at hand-in, there is no option to actually lie to Jan about it. Henry can only report the truth (double-crossing Kvyetoslav) or stay quiet (which angers Jan).
  - **Option 1:** Add a `bribe_lie` hand-in node where Henry repeats the 'peddler' alibi to Jan, and a new `log_completed_bribed` journal.
  - **Option 2:** Update the `quiet` node so Henry explicitly says 'I have my reasons to keep quiet' and the journal mentions taking the coiner's silver.

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.persuade` (npc_quest_lines.persuade): Henry cites 'poor men don't pay interest' which he only learns if the player clicks the optional 'more' node.
  - *Proposed Rewrite:* "You're just a hewer, yet you always have fresh silver to pass around. Tell me the truth before I start asking the foreman where it's coming from."
- **[MAJOR] L02** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.lie` (npc_quest_lines.lie): On the giver_lied path (where Henry never visits Kvyetoslav), Henry magically knows Kvyetoslav's specific 'passing merchant' alibi.
  - *Proposed Rewrite:* "He swore he had no idea they were bad. Said he just got them in change like anyone else."
- **[MAJOR] L03** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_text.log_completed_lied` (npc_quest_text.log_completed_lied): The journal for lying without visiting Kvyetoslav mentions 'getting involved in the mint's business', which Henry hasn't discovered.
  - *Proposed Rewrite:* "I told Jan the Hare that Kvyetoslav really did just get the bad coins from a passing merchant. I didn't want to get dragged into a fight over false coin, and Jan believed me."
- **[MAJOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_317].card` (npc_person[kkut_additive_man_317].card): Jan's card says 'you hold it [the purse], and you refuse to give it to him', but Henry already took the purse from Jan in the predecessor quest a5107bcaa496.
  - *Proposed Bio Update:* "You speak slowly and repeat your grievances, constantly rubbing the back of your stiff neck. You recently gave up your wage-purse to settle a debt with Heinz Seiler, but you are still furious that he called you a coiner. You are terrified of the false copper coins that were in it, and you want to prove Kvyetoslav passed them to you. You complain about Kvyetoslav cheating you and Simon keeping your pick. You do not trust strangers easily."
- **[MAJOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_317:heinz_purse].text` (npc_knowledge[kkut_additive_man_317:heinz_purse]): This topic unlocks AFTER the predecessor quest, but it says 'I refuse to return the purse until he apologises'. Jan already gave the purse to Henry in the predecessor quest.
  - *Proposed Bio Update:* "I owed Heinz Seiler for a month of bread. He threw my purse back at me in the street and called me a coiner over four bad coppers. I finally let him have the purse to clear the debt, but I won't forgive the insult."
- **[MINOR] L07** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_extras_man_132:endres_mint].text` (npc_knowledge[kkut_extras_man_132:endres_mint]): Kvyetoslav offers 20 groschen 'to hand them [the four bad coins] over', but Henry doesn't have the coins (Heinz has them from the predecessor quest).
  - *Proposed Bio Update:* "Alright, alright, keep your voice down. Endres from the mint gets me the copper blanks, and I wash them. Look, I'll pay you twenty good silver groschen to keep your mouth shut forever. Just don't tell Jan!"
- **[MINOR] L08** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[giver:kkut_additive_man_317]` (npc_cast[giver:kkut_additive_man_317]): Jan claims to be a hewer at the North houses, but his engine body kkut_additive_man_317 sleeps, eats, and cooks at a blacksmith shop (Shop4), with overlapping mining routines.
  - *Recast / Bio Action:* "Recast Jan the Hare from `kkut_additive_man_317` to `havirskyTurnaj_animchar_22` (Johannes the Bull) or `havirskyTurnaj_animchar_23`, who are clean Kuttenberg miners with appropriate routines."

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
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Works as intended when full exposition is gathered. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Epistemic leak in the persuade node. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Epistemic leak in the persuade node. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Clean resolution. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Severe epistemic leaks: Henry magically knows Kvyetoslav's specific alibi and the journal mentions the mint, which Henry never discovered. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Clean resolution. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Clean resolution. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean resolution. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Jan the Hare | `kkut_additive_man_317` | Kuttenberg | `(2777.8, 766.5, 70.4)` | `#player:SetWorldPos({x=2777.8, y=766.5, z=70.4})` |
| **target** | Kvyetoslav the Great | `kkut_extras_man_132` | Kuttenberg | `(3100.0, 436.0, 0.0)` | `#player:SetWorldPos({x=3100.0, y=436.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Jan the Hare):** *"Over here, lad! I've got a score to settle."*
2. **Pick Choice:** `"You look like you're ready to hit someone. What's wrong?"` → **Henry:** *"You look like you're ready to hit someone. What's wrong?"*
3. **Jan the Hare:** *"Ay, friend. You sorted things with the baker, but Kvyetoslav still mocks me over the bad coin. Look for him about the town. Get the truth out of him, and I'll offer you what help I can. Whatever you want to know, you ask me."*
4. **Pick Choice:** `"Why are you so sure he's lying?"` → **Henry:** *"Why are you so sure he's lying?"*
5. **Jan the Hare:** *"He claims he gets interest on tools he lent at Candlemas. But poor men don't pay interest, and he always has fresh silver in his pouch."*
6. **Pick Choice:** `"I'll find him and get the truth out of him."` → **Henry:** *"I'll find him and get the truth out of him."*
7. **Jan the Hare:** *"Praise be. You'll find him on the edge of town, right by the bathhouse, just a short walk to the east from here. He'll be boasting to someone."*
8. **HUD Objective:** `Find out the truth from Kvyetoslav.`
9. **Journal Entry:** *"Jan the Hare wants to know where Kvyetoslav got those false coins. I agreed to press the boaster for the truth over by the bathhouse."*
10. **Pick Choice:** `"Jan the Hare sent me. He wants to know where you really got that bad coin you gave him at the tavern."` → **Henry:** *"Jan the Hare sent me. He wants to know where you really got that bad coin you gave him at the tavern."*
11. **Kvyetoslav the Great:** *"Tell Jan he's a drunk who can't remember his own purse! I got them in change from a passing merchant, just like I told everyone."*
12. **Pick Choice:** `"You claim you get interest from poor men, but poor men don't pay interest. Tell me the truth before I start asking them."` → **Henry:** *"You claim you get interest from poor men, but poor men don't pay interest. Tell me the truth before I start asking them."*
13. **Kvyetoslav the Great:** *"Keep your voice down! Endres inside the Italian Court sneaks me copper blanks and I wash them in silver. Look, take twenty good groschen and tell Jan I got them from a passing peddler!"*
14. **Pick Choice:** `"Give me the twenty groschen, and your secret stays between us."` → **Henry:** *"Give me the twenty groschen, and your secret stays between us."*
15. **Kvyetoslav the Great:** *"Smart man! Twenty clean groschen, stamped at the Italian Court. Tell Jan the Hare it was a travelling peddler."*
16. **Journal Entry:** *"Kvyetoslav confessed to washing copper blanks smuggled out of the Italian Court by a man named Endres, and tried to buy my silence with twenty groschen."*
17. **Opening Greeting (Jan the Hare):** *"Reckon you've spoken to Kvyetoslav yet? I need to know the truth before he runs his loud mouth to anyone else."*
18. **Pick Choice:** `"He gets copper blanks from a man inside the mint and washes them in silver himself."` → **Henry:** *"He gets copper blanks from a man inside the mint and washes them in silver himself."*
19. **Jan the Hare:** *"Sakra, so he washes mint blanks and plays the rich man? I knew he was a liar. Thank you, friend. Whatever you want to know from me now, just ask."*
20. **Journal Entry:** *"I told Jan the Hare that Kvyetoslav washes copper blanks from the mint. He was glad to hear it and said he'd help me however he can: whatever I ask him, he'll answer."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're ready to hit someone. What'…"` → `"I'll find him and get the truth out of him."` → `"Jan the Hare sent me. He wants to know where you…"` → `"You claim you get interest from poor men, but po…"` → `"Give me the twenty groschen, and your secret sta…"` → `"He gets copper blanks from a man inside the mint…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're ready to hit someone. What'…"` → `"Why are you so sure he's lying?"` → `"I'll find him and get the truth out of him."` → `"Jan the Hare sent me. He wants to know where you…"` → `"You claim you get interest from poor men, but po…"` → `"Jan the Hare sent me. He wants to know where you…"` → `"Tell me where you got them, or I'll drag you to …"` → `"He gets copper blanks from a man inside the mint…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're ready to hit someone. What'…"` → `"Why are you so sure he's lying?"` → `"I'll find him and get the truth out of him."` → `"Jan the Hare sent me. He wants to know where you…"` → `"Tell me where you got them, or I'll drag you to …"` → `"Give me the twenty groschen, and your secret sta…"` → `"He gets copper blanks from a man inside the mint…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like you're ready to hit someone. What'…"` → `"Why are you so sure he's lying?"` → `"I'll find him and get the truth out of him."` → `"He swore he just got them in change from a passi…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like you're ready to hit someone. What'…"` → `"Why are you so sure he's lying?"` → `"I'll find him and get the truth out of him."` → `"Jan the Hare sent me. He wants to know where you…"` → `"You claim you get interest from poor men, but po…"` → `"Give me the twenty groschen, and your secret sta…"` → `"I know where he got them, but I'm keeping it to …"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're ready to hit someone. What'…"` → `"I'll find him and get the truth out of him."` → `"Kvyetoslav is dead. You won't be getting any ans…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're ready to hit someone. What'…"` → `"Why are you so sure he's lying?"` → `"I'll find him and get the truth out of him."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 98521309fed1
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 98521309fed1 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 98521309fed1 --all-paths
```

