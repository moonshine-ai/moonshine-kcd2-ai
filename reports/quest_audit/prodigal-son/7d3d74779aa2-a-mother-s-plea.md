# A Mother's Plea (`7d3d74779aa2`) — Score: **46.2 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bad Company* (`prodigal-son`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`15/25` scripted sequences covered)
- **Follows**: `61b064e872ee` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest suffers from a massive copy-paste error in its `offer` dialogue, which promises a letter delivery and a secret about Menhard (stolen directly from the predecessor and successor quests) instead of the actual `ask` premise and 'hot supper' reward. Additionally, Droopy Andreas's bio features severe ungated epistemic leaks, freely revealing his Kuttenberg origins and monastic plans before the player even questions him.

**Player Experience:** Players will be confused when Isabel asks them to deliver a letter in the dialogue, but the quest objective only tells them to 'ask' Andreas, and no letter appears in their inventory. If they talk to Andreas freely before the quest, he will proactively deny having a mother named Isabel and announce his plan to become a monk, completely ruining the persuasion/interrogation sequence.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **46.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The `offer` field is entirely disjointed from the quest mechanics, referencing a non-existent letter and a reward (a secret about Menhard) that is never delivered at hand-in. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Andreas's bio leaks the entire resolution of the interrogation before the quest starts. The copy-pasted `offer` also shatters continuity. |
| **Voice & Journal Fluency** | **4 / 5** | Henry's dialogue is suitably dry and pragmatic. Andreas's religious deflections and Isabel's frantic tone are well-written. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Good use of the physical space (shrine), realistic local stakes, and proper religious/legal context for taking the cowl after a manslaughter. |
| **Fun, Stakes & Agency** | **3 / 5** | The stakes are deeply human, but the mechanical confusion of the missing letter and the spoiled mystery drag down the actual experience. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Bad Company*) | **`SYMPATHETIC`** | Breaking the original single story into a multi-step chain across Menhard, the shrine, and the follow-up letter is a smart structural adaptation that fits the KCD2 engine perfectly. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The quest excellently grounds the narrative in 1403 Bohemia, correctly depicting the monastic route as a legal/spiritual sanctuary for bloodshed and mirroring the Old Czech 'Podkoní a žák' tavern brawls. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Old Czech Verse Satire Podkoní a žák ('The Groom and the Student', c. 1400) & Luke 15:11–32** (*Primary Period Work / Event*, c. 1380–1400 · Kingdom of Bohemia): Contemporary Bohemian tavern satire about a wayward student squandering his youth in inns and bathhouses, paired with the medieval custom of penitential pilgrimage to wayside shrines after bloodshed.
  - *Citation:* Staročeské satiry Hradeckého rukopisu a Smilovy školy, ed. Josef Hrabák (Prague, 1962), pp. 113–129; Oxford Medieval Czech Literature overview. — [Primary Edition](https://czech.mml.ox.ac.uk/podkoni-zak)
- **Old Czech satires (Hradec ms.) (#7175)** (*14th-c. Bohemian Archival Parallel*, c. 1340–1400 · Bohemia / Moravia): Old Czech *Podkoní a žák* (Hradec Manuscript, c. 1380–1400, p. 122) portraying destitute or dissolute Prague/Bohemian students drinking in taverns. (Archival summary: In the tavern quarrel, the student boasts that when peasant women see him coming, they fall to their knees to kiss his holy pictures and gladly run to their baskets to fetch him eggs.)
  - *Citation:* Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 122 [Record #7175]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=122) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1409/126.jpg)
  - *Primary Excerpt (trans.):* "As soon as the peasant women catch sight of me, / they immediately jump towards me; / they are not lazy about it, / they fall on their knees, / they kiss my pictures / and promise to gift me, / beating their breasts exceedingly, / asking what I might deign..."
- **Old Czech satires (Hradec ms.) (#7189)** (*14th-c. Bohemian Archival Parallel*, c. 1340–1400 · Bohemia / Moravia): Old Czech *Podkoní a žák* (p. 128) on student tavern life erupting into violence. (Archival summary: The verbal argument erupts into a violent tavern brawl, with the groom and student grabbing each other by the hair, twisting heads, and exchanging loud slaps around the ears.)
  - *Citation:* Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 128 [Record #7189]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=128) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1409/132.jpg)
  - *Primary Excerpt (trans.):* "Saying this, he raised his hand at him and the student grabbed him to himself by the hair (top), and hit him in the head. Thus one tore into the other by the hair so mercilessly, one twisting the other's head. On top of that dry slaps clap around the ears."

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
            <h3>Old Czech Verse Satire Podkoní a žák (&#x27;The Groom and the Student&#x27;, c. 1400) &amp; Luke 15:11–32</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">c. 1380–1400 · Kingdom of Bohemia</p>
          <p>Contemporary Bohemian tavern satire about a wayward student squandering his youth in inns and bathhouses, paired with the medieval custom of penitential pilgrimage to wayside shrines after bloodshed.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Staročeské satiry Hradeckého rukopisu a Smilovy školy, ed. Josef Hrabák (Prague, 1962), pp. 113–129; Oxford Medieval Czech Literature overview.</span>
            <span class="source-links"><a href="https://czech.mml.ox.ac.uk/podkoni-zak" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech satires (Hradec ms.) (#7175)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1340–1400 · Bohemia / Moravia</p>
          <p>Old Czech *Podkoní a žák* (Hradec Manuscript, c. 1380–1400, p. 122) portraying destitute or dissolute Prague/Bohemian students drinking in taverns. (Archival summary: In the tavern quarrel, the student boasts that when peasant women see him coming, they fall to their knees to kiss his holy pictures and gladly run to their baskets to fetch him eggs.)</p>
          <blockquote class="source-quote">&ldquo;As soon as the peasant women catch sight of me, / they immediately jump towards me; / they are not lazy about it, / they fall on their knees, / they kiss my pictures / and promise to gift me, / beating their breasts exceedingly, / asking what I might deign to want of them. / I...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 122 [Record #7175].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=122" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1409/126.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech satires (Hradec ms.) (#7189)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1340–1400 · Bohemia / Moravia</p>
          <p>Old Czech *Podkoní a žák* (p. 128) on student tavern life erupting into violence. (Archival summary: The verbal argument erupts into a violent tavern brawl, with the groom and student grabbing each other by the hair, twisting heads, and exchanging loud slaps around the ears.)</p>
          <blockquote class="source-quote">&ldquo;Saying this, he raised his hand at him and the student grabbed him to himself by the hair (top), and hit him in the head. Thus one tore into the other by the hair so mercilessly, one twisting the other&#x27;s head. On top of that dry slaps clap around the ears.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 128 [Record #7189].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=128" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1409/132.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Droopy Andreas has several ungated `knowledge` and `opinion` nodes that openly spoil his Kuttenberg connection and monastic intent. Isabel's knowledge nodes also leak the premise of the *previous* quest as if it hasn't happened yet.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Isabel (`kkut_woman_263`) | housekeeper | villager_or_trade (~127g): clothes: Festive dress; headwear: Simple bonnet | **`UPDATE_BIO`** | Her ungated `menhard_inquiry` and `missing_boy` topics act as if Henry hasn't discovered Andreas is in Bylany yet, contradicting the starting state of this quest. |
| **target** | Droopy Andreas (`kbyl_man_18`) | beggar | beggar (~702g): clothes: Beggar's coat, Beggar tunic; headwear: Beggar's hood | **`UPDATE_BIO`** | Ungated topics `isabel_mother` and `monastic_vows` leak his secret identity and intentions before Henry earns the truth through the quest dialogue. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`6` issues)

- **[BLOCKER] L01** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` (P1.03): The text tells Henry to 'Take this letter... Deliver it, and I will share a secret about Menhard'. This is a mechanical contradiction (the quest is an `ask` type with no letter item) and a reward contradiction (she gives a hot supper at hand-in, not a secret). It appears copy-pasted from the successor quest.
  - *Proposed Rewrite:* "My boy is alive, God be praised! But why hasn't he come home? Please, go to the Bylany shrine and ask him. John watches me too closely to go myself. Find out if he's coming back, and there'll be a hot supper waiting for you."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[Droopy Andreas:isabel_mother].after_quest` (Andreas Bio): The topic where Andreas defensively denies having a mother named Isabel is UNGATED, meaning players can trigger it before the quest even starts, spoiling his Kuttenberg origins.
  - *Proposed Bio Update:* "7d3d74779aa2"
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[Droopy Andreas:monastic_vows].after_quest` (Andreas Bio): His intention to take the cowl is UNGATED, freely revealing the secret resolution of the quest to anyone who asks him before Henry forces the confession.
  - *Proposed Bio Update:* "7d3d74779aa2"
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[Droopy Andreas->Isabel].text` (Andreas Bio): His opinion of Isabel ('I have no mother named Isabel...') reveals he knows who Isabel is, spoiling the mystery if a player asks for his opinion on her before the quest.
  - *Proposed Bio Update:* "I know no one by that name. I am an orphan, and my only family is the Church."
- **[MINOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[Isabel:menhard_inquiry].text` (Isabel Bio): This UNGATED topic has Isabel begging someone to question Menhard, which was the premise of the *previous* quest. During this quest, it makes her sound like she has amnesia.
  - *Proposed Bio Update:* "Menhard finally told you he went to Bylany. I knew that scoundrel was hiding something from me, and I'm glad you squeezed the truth out of him."
- **[MINOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[Isabel:missing_boy].text` (Isabel Bio): This UNGATED topic has Isabel terrified her son is dead in a ditch. Since she already knows he's in Bylany for this quest, the text needs to reflect that the fear is in the past.
  - *Proposed Bio Update:* "Andreas hasn't collected his allowance in weeks. Until you found out he was in Bylany, I was terrified he was dead in a ditch."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Isabel"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Droopy Andreas"]
    Target -- "persuade" --> TurnIn["Return to Isabel"]
    Target -- "threaten" --> TurnIn["Return to Isabel"]
    Target -- "pay" --> TurnIn["Return to Isabel"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Isabel asks Henry to 'Take this letter... and I will share a secret', but the quest is an `ask` (no item), and she rewards him with a 'hot supper' instead. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Same mismatch in the `offer`. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Same mismatch in the `offer`. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **BROKEN** | Same mismatch in the `offer`. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 3 groschen | **BROKEN** | Same mismatch in the `offer`. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Same mismatch in the `offer`. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **BROKEN** | Same mismatch in the `offer`. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **BROKEN** | Same mismatch in the `offer`. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **BROKEN** | Same mismatch in the `offer`. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Isabel | `kkut_woman_263` | Kuttenberg | — | — |
| **target** | Droopy Andreas | `kbyl_man_18` | Bylany | `(1628.0, 1097.0, 0.0)` | `#player:SetWorldPos({x=1628.0, y=1097.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Isabel):** *"Have you been to Bylany yet, lad? Please, say you'll go and look for him."*
2. **Pick Choice:** `"About your son Andreas..."` → **Henry:** *"About your son Andreas..."*
3. **Isabel:** *"I can't let him throw his life away. Take this letter, sealed with a thumb of soot, to the Bylany shrine. John watches me too closely to go myself. Deliver it, and I will share a secret about Menhard the hired hand."*
4. **Pick Choice:** `"Why is he hiding from his own family?"` → **Henry:** *"Why is he hiding from his own family?"*
5. **Isabel:** *"My husband John despises him. Andreas fell in with a bad crowd in the town, and I fear what those boys might have dragged him into."*
6. **Pick Choice:** `"I'll go to Bylany and ask him."` → **Henry:** *"I'll go to Bylany and ask him."*
7. **Isabel:** *"God bless you. Take the road to Bylany. You should find him by the shrine in the meadow, a bit past the village well."*
8. **HUD Objective:** `Ask Droopy Andreas about coming home.`
9. **Journal Entry:** *"Isabel needs to know if her son Andreas will come home from the Bylany shrine. She cannot leave her husband's sight, so I will ask the boy myself."*
10. **Pick Choice:** `"Your mother Isabel sent me. She wants to know if you're coming home to Kuttenberg."` → **Henry:** *"Your mother Isabel sent me. She wants to know if you're coming home to Kuttenberg."*
11. **Droopy Andreas:** *"I have no mother. My family died of a fever in Prague. I'm just a beggar, waiting for the Lord's mercy."*
12. **Pick Choice:** `"She knows about the robbery. She doesn't hate you, but she's terrified. Just tell me what to say to her."` → **Henry:** *"She knows about the robbery. She doesn't hate you, but she's terrified. Just tell me what to say to her."*
13. **Droopy Andreas:** *"William hanged because of me! The merchant is dead! Tell her I must take the cowl. It's the only way to clean my soul."*
14. **Journal Entry:** *"Droopy Andreas confessed his identity and said he intends to take monastic vows."*
15. **Opening Greeting (Isabel):** *"Ay, any news from Bylany? A mother's heart breaks just wondering if her boy will ever come back to the hearth."*
16. **Pick Choice:** `"He says he caused two deaths and must become a monk to clean his soul."` → **Henry:** *"He says he caused two deaths and must become a monk to clean his soul."*
17. **Isabel:** *"He wants to be a monk? Jesus Christ... I must think. Thank you, lad. Come to the back door for a hot supper and the good end of the joint."*
18. **Isabel:** *"He wants to take the cowl? I must stop him! Carry this letter, sealed with a thumb of soot, to the Bylany shrine while John watches the shop, and you can have Andreas's bound scholar's book."*
19. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
20. **Isabel:** *"Praise the saints! Hurry back to him at the shrine before he does something foolish."*
21. **Journal Entry:** *"I told Isabel the truth about her son. She promised me a hot supper from her kitchen whenever I stop by the back door."*
22. **HUD Objective:** `[Chained Follow-Up Quest `6a8f707440d8` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"About your son Andreas..."` → `"I'll go to Bylany and ask him."` → `"Your mother Isabel sent me. She wants to know if…"` → `"She knows about the robbery. She doesn't hate yo…"` → `"He says he caused two deaths and must become a m…"` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"About your son Andreas..."` → `"Why is he hiding from his own family?"` → `"I'll go to Bylany and ask him."` → `"Your mother Isabel sent me. She wants to know if…"` → `"She knows about the robbery. She doesn't hate yo…"` → `"Your mother Isabel sent me. She wants to know if…"` → `"Stop lying. I know who you are, and the bailiff …"` → `"He says he caused two deaths and must become a m…"` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"About your son Andreas..."` → `"Why is he hiding from his own family?"` → `"I'll go to Bylany and ask him."` → `"Your mother Isabel sent me. She wants to know if…"` → `"Stop lying. I know who you are, and the bailiff …"` → `"He says he caused two deaths and must become a m…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 3 groschen)*: `"About your son Andreas..."` → `"Why is he hiding from his own family?"` → `"I'll go to Bylany and ask him."` → `"Your mother Isabel sent me. She wants to know if…"` → `"I know you owe the priest for this begging spot.…"` → `"He says he caused two deaths and must become a m…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"About your son Andreas..."` → `"Why is he hiding from his own family?"` → `"I'll go to Bylany and ask him."` → `"I went to the shrine. There's just some old tram…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"About your son Andreas..."` → `"Why is he hiding from his own family?"` → `"I'll go to Bylany and ask him."` → `"Your mother Isabel sent me. She wants to know if…"` → `"She knows about the robbery. She doesn't hate yo…"` → `"I found him, but I'm keeping what he said to mys…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"About your son Andreas..."` → `"I'll go to Bylany and ask him."` → `"I'm sorry, but the young beggar in Bylany is dea…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"About your son Andreas..."` → `"Why is he hiding from his own family?"` → `"I'll go to Bylany and ask him."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 7d3d74779aa2
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7d3d74779aa2 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7d3d74779aa2 --all-paths
```

