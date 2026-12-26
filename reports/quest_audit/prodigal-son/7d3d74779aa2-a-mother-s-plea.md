# A Mother's Plea (`7d3d74779aa2`) — Score: **61.3 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bad Company* (`prodigal-son`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`15/25` scripted sequences covered)
- **Follows**: `61b064e872ee` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** This scene effectively adapts the emotional core of the 'Bad Company' source story, transitioning from the town investigation to the confrontation at the wayside shrine. The offscreen hospitality reward ('the good end of the joint') is a brilliant, period-authentic touch that strictly respects engine limits. However, there is a blocker-level continuity error in the optional 'more' branch: Henry asks why Andreas is hiding as if he doesn't know, even though Henry just told Isabel about the botched robbery in the immediate predecessor scene. Alongside a few generic UI prompts and a minor epistemic coincidence in the 'lied' branch, these are easily fixable. Once mended, this is a gold-standard micro-quest sequence.

**Player Experience:** The player feels the genuine anxiety of a mother trapped by an abusive husband, trying to save her wayward son. Confronting the broken, guilt-ridden Andreas at the shrine offers a strong dramatic beat, and the multiple mechanical approaches (persuade, threaten, pay, or lie) provide excellent roleplaying latitude without breaking the solemn tone.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **21.7** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **61.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | Plot causality and the chain-hook hand-in are excellent, but the 'more' branch contains a severe continuity error that ignores the revelations of the predecessor scene. Correcting this restores it to a 5. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Generally rigorous, but the 'lie' branch has Henry magically guessing the beggar's exact 'I'm just an orphan' cover story before he has even spoken to him. |
| **Voice & Journal Fluency** | **4 / 5** | NPC dialogue is earthy and authentic, but the scene relies on generic 'opener' and 'accept' prompts, and is missing a walk-up 'greet_offer' hook. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Immaculate adherence to the Bible. Stakes are domestic, superstition/faith is treated seriously but mundanely, and the rewards strictly obey off-screen scheduling limits. |
| **Fun, Stakes & Agency** | **5 / 5** | High emotional stakes (a mother protecting her prodigal son from a violent husband) combined with multiple valid gameplay approaches make for a highly compelling short scene. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Bad Company*) | **`SYMPATHETIC`** | Brilliantly splits the source story across scenes. Swapping the immediate 'skill book' reward for a housekeeper's offscreen hospitality ('hot supper at the back door') and chaining into a letter-delivery hook is exactly how KCD2 sequences micro-quests. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Begging at wayside shrines as an act of penitence, taking the cowl for atonement after bloodshed, and sealing a rustic letter with a 'thumb of soot' are all superbly grounded period details. |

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

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`7` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.more` (npc_quest_lines.more): Henry asks why Andreas is hiding, but he already knows exactly why—he told Isabel about the botched robbery and the hanged accomplice in the immediate predecessor scene.
  - *Proposed Rewrite:* "Does your husband know he ran off to Bylany?"
- **[BLOCKER] L02** (narrative_sense) at `npc_quest_lines.more_reply` (npc_quest_lines.more_reply): Isabel explains that Andreas fell in with a bad crowd, ignoring that Henry just told her about the robbery. This needs to match the updated 'more' prompt to maintain continuity.
  - *Proposed Rewrite:* "God forbid! John despises the boy. If he finds out Andreas is hiding so close, he'd drag him back and beat him half to death. I must know his mind before John notices he's gone."
- **[MINOR] L06** (epistemic) at `npc_quest_lines.lie` (npc_quest_lines.lie): Henry lies that the beggar is 'just some orphan', which magically matches the target's actual cover story before Henry has even met him. Henry should lie that it's an obviously different person.
  - *Proposed Rewrite:* "I talked to the beggar. He's not your son, just some old man. Menhard must have lied to you."
- **[MINOR] L07** (epistemic) at `npc_quest_lines.lie_reply` (npc_quest_lines.lie_reply): Needs to match the updated 'lie' where Henry claims the beggar is an old man.
  - *Proposed Rewrite:* "Just an old man? Then Menhard lied again! Thank you for trying, lad. Come to the back door and you'll have a hot supper and the good end of the joint."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up greet_offer sequence is empty, missing a hook to draw the player into the dialogue.
  - *Proposed Rewrite:* "You're back! The saints be praised. Come closer, before John hears us."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback opener instead of reacting to the giver's demeanour or the predecessor scene's momentum.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you need something else."
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (npc_quest_lines.accept): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Generic 'ask' accept line lacks Henry's specific intent.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll go to Bylany and talk to him."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Blocked by the 'more' dialogue contradicting the predecessor scene's established facts. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Flows cleanly because it skips the contradictory 'more' branch. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Carries the same 'more' contradiction as the full canonical path. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Carries the same 'more' contradiction as the full canonical path. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 3 groschen | **MINOR_ISSUES** | Carries the same 'more' contradiction as the full canonical path. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Henry's lie accidentally perfectly guesses the beggar's specific cover story. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **MINOR_ISSUES** | Carries the same 'more' contradiction as the full canonical path. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | The death reaction is dramatic but earned, scaling well to the emotional stakes. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Carries the same 'more' contradiction as the full canonical path. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Isabel | `kkut_woman_263` | Kuttenberg | — | — |
| **target** | Droopy Andreas | `kbyl_man_18` | Bylany | `(1623.6, 1098.9, 109.0)` | `#player:SetWorldPos({x=1623.6, y=1098.9, z=109.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Isabel:** *"Menhard says Andreas is hiding in Bylany. I must know if he'll come home, but I can't leave the hearth. Ask him. I promise you a hot supper whenever you come to the back door, and the good end of the joint."*
3. **Pick Choice:** `"Why is he hiding from his own family?"` → **Henry:** *"Why is he hiding from his own family?"*
4. **Isabel:** *"My husband John despises him. Andreas fell in with a bad crowd in the town, and I fear what those boys might have dragged him into."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Isabel:** *"God bless you. Take the road to Bylany. You should find him by the shrine in the meadow, a bit past the village well."*
7. **HUD Objective:** `Ask Droopy Andreas about coming home.`
8. **Journal Entry:** *"Isabel needs to know if her son Andreas will come home from the Bylany shrine. She cannot leave her husband's sight, so I will ask the boy myself."*
9. **Pick Choice:** `"Your mother Isabel sent me. She wants to know if you're coming home to Kuttenberg."` → **Henry:** *"Your mother Isabel sent me. She wants to know if you're coming home to Kuttenberg."*
10. **Droopy Andreas:** *"I have no mother. My family died of a fever in Prague. I'm just a beggar, waiting for the Lord's mercy."*
11. **Pick Choice:** `"She knows about the robbery. She doesn't hate you, but she's terrified. Just tell me what to say to her."` → **Henry:** *"She knows about the robbery. She doesn't hate you, but she's terrified. Just tell me what to say to her."*
12. **Droopy Andreas:** *"William hanged because of me! The merchant is dead! Tell her I must take the cowl. It's the only way to clean my soul."*
13. **Journal Entry:** *"Droopy Andreas confessed his identity and said he intends to take monastic vows."*
14. **Opening Greeting (Isabel):** *"Ay, any news from Bylany? A mother's heart breaks just wondering if her boy will ever come back to the hearth."*
15. **Pick Choice:** `"He says he caused two deaths and must become a monk to clean his soul."` → **Henry:** *"He says he caused two deaths and must become a monk to clean his soul."*
16. **Isabel:** *"He wants to be a monk? Jesus Christ... I must think. Thank you, lad. Come to the back door for a hot supper and the good end of the joint."*
17. **Isabel:** *"He wants to take the cowl? I must stop him. Take this letter, sealed with a thumb of soot, to the Bylany shrine. John watches me too closely to go myself. Deliver it, and I will share a secret about Menhard the hired hand."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Isabel:** *"Praise the saints! Hurry back to him at the shrine before he does something foolish."*
20. **Journal Entry:** *"I told Isabel the truth about her son. She promised me a hot supper from her kitchen whenever I stop by the back door."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Your mother Isabel sent me. She wants to know if…"` → `"She knows about the robbery. She doesn't hate yo…"` → `"He says he caused two deaths and must become a m…"` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why is he hiding from his own family?"` → `"I'll help you."` → `"Your mother Isabel sent me. She wants to know if…"` → `"She knows about the robbery. She doesn't hate yo…"` → `"Stop lying. I know who you are, and the bailiff …"` → `"He says he caused two deaths and must become a m…"` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why is he hiding from his own family?"` → `"I'll help you."` → `"Your mother Isabel sent me. She wants to know if…"` → `"Stop lying. I know who you are, and the bailiff …"` → `"He says he caused two deaths and must become a m…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 3 groschen)*: `"Is there anything I can help you with?"` → `"Why is he hiding from his own family?"` → `"I'll help you."` → `"Your mother Isabel sent me. She wants to know if…"` → `"Here, a few groschen for your prayers. Now tell …"` → `"He says he caused two deaths and must become a m…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why is he hiding from his own family?"` → `"I'll help you."` → `"I talked to the beggar. He's not your son, just …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why is he hiding from his own family?"` → `"I'll help you."` → `"Your mother Isabel sent me. She wants to know if…"` → `"She knows about the robbery. She doesn't hate yo…"` → `"I found him, but I'm keeping what he said to mys…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm sorry, but the young beggar in Bylany is dea…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why is he hiding from his own family?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 7d3d74779aa2
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7d3d74779aa2 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7d3d74779aa2 --all-paths
```

