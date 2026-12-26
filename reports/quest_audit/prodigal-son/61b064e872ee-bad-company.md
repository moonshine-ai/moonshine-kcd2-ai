# Bad Company (`61b064e872ee`) — Score: **72.2 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bad Company* (`prodigal-son`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `9` (`15/25` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A grounded, well-written 'ask' quest that sympathetically adapts the first half of the 'Bad Company' source story. The stakes are clear and the dialogue captures the period flavor of wayward students and tavern life. The primary issue is a major location mismatch in the dialogue: the text repeatedly directs the player to find Menhard at the 'smithy', but Menhard's metadata and daily routine place him at the mill as a miller's man. A few generic stitching lines (greet_offer, opener, accept) also require polish.

**Player Experience:** The player encounters a nervous mother who needs a discreet favor, setting up a classic investigation. Confronting the shady friend offers satisfying skill checks (persuade, threaten, pay) that reveal a darker truth about a botched robbery. The transition from the friend's lie to the truth is handled well, and the mother's reaction feels earned.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **72.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot flows logically and the mother's fear of her husband provides a good reason for Henry's involvement. The score is slightly reduced due to the dialogue directing the player to the wrong location (smithy instead of mill). |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Mostly clean. The 'lie' branch has Henry magically guessing Menhard's exact 'Prague' alibi without having spoken to him, which is a minor epistemic coincidence, though 'Prague to study' is a logical lie to invent for a student. |
| **Voice & Journal Fluency** | **4 / 5** | Isabel's initial offer is a bit of an info-dump, but the voices are generally authentic. Menhard's defensive tavern slang and Isabel's desperate piety are well-characterized. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent use of period details: hanging in Lent, fetching silver, and the general atmosphere of 1403 Kuttenberg. No anachronisms or modernisms. |
| **Fun, Stakes & Agency** | **4 / 5** | A solid, engaging micro-investigation with good use of the coercion mechanics and a satisfying reveal. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Bad Company*) | **`SYMPATHETIC`** | Splitting the source story to handle the mother/friend investigation here, while leaving the Bylany shrine encounter for a follow-up quest, is a smart and sympathetic adaptation that keeps the scope manageable without losing the narrative core. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The references to students squandering their silver in taverns, and the specific detail of an accomplice hanging in Lent, perfectly match the tone of the cited 'Podkoní a žák' satire. |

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

### B. Auto-Fixable by Model Pass (`8` issues)

- **[MAJOR] L01** (narrative_sense) at `npc_quest_text.offer` (npc_quest_text.offer): Isabel tells Henry that Menhard is 'by the smithy', but Menhard's metadata (class=varlet, milling@staff) places his routine at the mill. This will give the player bad directions.
  - *Proposed Rewrite:* "It's my son, Andreas. He's supposed to be a student, but he hasn't come for his silver in weeks. He used to drink with Menhard and William... the one who hanged in Lent. I can't go asking Menhard down at the mill, my husband John would skin me. Please, find out where my boy went, and I'll tell you whatever I know."
- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.agreed` (npc_quest_lines.agreed): Continues the location mismatch, directing the player to the smithy instead of the mill.
  - *Proposed Rewrite:* "Oh, praise the saints. You'll usually find Menhard working down at the mill, or loitering somewhere nearby."
- **[MAJOR] L03** (narrative_sense) at `npc_quest_text.log_started` (npc_quest_text.log_started): Journal records the incorrect location (smithy instead of mill).
  - *Proposed Rewrite:* "Isabel wants me to find Menhard down at the mill and ask what happened to her son Andreas. She is too afraid of her husband to do it herself."
- **[MINOR] L07** (epistemic) at `npc_quest_lines.lie` (npc_quest_lines.lie): Henry magically guesses Menhard's exact 'Prague to study' alibi without having spoken to him. Rewriting it to sound more like Henry is actively inventing the lie fixes the tone.
  - *Proposed Rewrite:* "I spoke to Menhard. He claims Andreas went back to Prague to study."
- **[POLISH] L08** (voice_fluency) at `npc_quest_lines.open` (npc_quest_lines.open): Henry's opening line to Menhard is a bit blunt and robotic.
  - *Proposed Rewrite:* "Isabel sent me. She's worried about Andreas, and wants to know where he went."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — M01: Walk-up greet_offer sequence has an empty response.
  - *Proposed Rewrite:* "Psst! Over here, lad. I need a quiet word."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — M02: Uses generic fallback opener instead of reacting to the giver's nervous demeanor.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're hiding from someone. What's wrong?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (npc_quest_lines.accept): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — M03: ask quest has no custom Henry accept line.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll find Menhard and see what he knows."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Isabel"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Menhard"]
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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Isabel directs Henry to the smithy, but Menhard is a miller's man whose routine is at the mill. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Location mismatch in the agreed line. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Location mismatch. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Location mismatch. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Location mismatch. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Henry's lie perfectly matches Menhard's secret alibi, which is a slight epistemic leap. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **MINOR_ISSUES** | Location mismatch. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Clean fallback. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean fallback. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Isabel | `kkut_woman_263` | Kuttenberg | — | — |
| **target** | Menhard | `kkut_additive_man_61` | Kuttenberg | `(3163.8, 479.2, 39.2)` | `#player:SetWorldPos({x=3163.8, y=479.2, z=39.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Isabel:** *"My Andreas was a student, but hasn't fetched his silver. He drank with Menhard and William, who hanged in Lent. I can't ask Menhard by the smithy, John would skin me. Find where my boy went, and I'll tell you whatever I know."*
3. **Pick Choice:** `"Why do you think Menhard knows where he went?"` → **Henry:** *"Why do you think Menhard knows where he went?"*
4. **Isabel:** *"They were always thick as thieves in the taverns. If my boy ran anywhere, Menhard would know the road he took."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Isabel:** *"Oh, praise the saints. You'll usually find Menhard loitering by the smithy on the edge of town, just a short walk east of here."*
7. **HUD Objective:** `Find out from Menhard where Andreas went.`
8. **Journal Entry:** *"Isabel wants me to find Menhard by the smithy and ask what happened to her son Andreas. She is too afraid of her husband to do it herself."*
9. **Pick Choice:** `"Isabel sent me. She wants to know where Andreas went."` → **Henry:** *"Isabel sent me. She wants to know where Andreas went."*
10. **Menhard:** *"Tell Isabel her boy got spooked when William hanged. He packed a bag and went off to Prague to study at the university. That's all I know."*
11. **Pick Choice:** `"You drank with William before he hanged. If the bailiff finds out you're lying about Andreas, he might start looking closer at you."` → **Henry:** *"You drank with William before he hanged. If the bailiff finds out you're lying about Andreas, he might start looking closer at you."*
12. **Menhard:** *"Sakra! Alright. The robbery went bad and a merchant died. Andreas ran off to Bylany to hide. I had nothing to do with it!"*
13. **Journal Entry:** *"Menhard finally admitted that Andreas got mixed up in a botched robbery and fled to Bylany."*
14. **Opening Greeting (Isabel):** *"Ay, lad! Did you speak to Menhard about my boy yet?"*
15. **Pick Choice:** `"He got mixed up in a robbery and fled to Bylany."` → **Henry:** *"He got mixed up in a robbery and fled to Bylany."*
16. **Isabel:** *"Oh merciful saints, Bylany! At least he's alive. I won't forget this, friend. Whatever you want to know from me, you've only to ask."*
17. **Isabel:** *"Menhard says Andreas is hiding in Bylany. I must know if he'll come home, but I can't leave the hearth. Ask him. I promise you a hot supper whenever you come to the back door, and the good end of the joint."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Isabel:** *"God bless you. Take the road to Bylany. You should find him by the shrine in the meadow, a bit past the village well."*
20. **Journal Entry:** *"I brought Isabel the news that her son had fled to Bylany. She thanked me and promised to help me however she can: whatever I ask her, she'll answer."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Isabel sent me. She wants to know where Andreas …"` → `"You drank with William before he hanged. If the …"` → `"He got mixed up in a robbery and fled to Bylany."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why do you think Menhard knows where he went?"` → `"I'll help you."` → `"Isabel sent me. She wants to know where Andreas …"` → `"You drank with William before he hanged. If the …"` → `"Tell me the truth right now or I'll drag you to …"` → `"He got mixed up in a robbery and fled to Bylany."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why do you think Menhard knows where he went?"` → `"I'll help you."` → `"Isabel sent me. She wants to know where Andreas …"` → `"Tell me the truth right now or I'll drag you to …"` → `"He got mixed up in a robbery and fled to Bylany."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why do you think Menhard knows where he went?"` → `"I'll help you."` → `"Isabel sent me. She wants to know where Andreas …"` → `"Here's a few groschen for your trouble. Just tel…"` → `"He got mixed up in a robbery and fled to Bylany."` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why do you think Menhard knows where he went?"` → `"I'll help you."` → `"Menhard says he went to Prague to study."`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why do you think Menhard knows where he went?"` → `"I'll help you."` → `"Isabel sent me. She wants to know where Andreas …"` → `"You drank with William before he hanged. If the …"` → `"I found out, but I'm not telling you."`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Menhard is dead. I couldn't ask him."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why do you think Menhard knows where he went?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 61b064e872ee
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 61b064e872ee --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 61b064e872ee --all-paths
```

