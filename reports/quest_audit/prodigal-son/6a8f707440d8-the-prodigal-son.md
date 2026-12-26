# The Prodigal Son (`6a8f707440d8`) — Score: **86.6 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bad Company* (`prodigal-son`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `5` (`9/12` scripted sequences covered)
- **Follows**: `7d3d74779aa2` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** This quest serves as a strong, emotionally grounded conclusion to the 'Bad Company' chain. The adaptation gracefully handles the mother's desperation and the son's guilt. The primary issue is a notable period/theological slip in the letter's text, where the mother explicitly tells her son not to confess to a priest, which contradicts the deeply ingrained Catholic worldview of 1403 Bohemia. Minor polish is also needed to smooth the conversational stitching from the preceding quest.

**Player Experience:** The player transitions directly from bringing Isabel the shocking news of her son's intention to take the cowl, to being asked to deliver an urgent letter to stop him. If the player peeks at the letter, they get a touching glimpse of a mother's practical forgiveness. The reward pays off a thread seeded earlier in the chain, providing a satisfying sense of closure to the localized Kuttenberg/Bylany drama.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.6** | 20.0 |
| **Overall Quality Score** | **86.6** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | The causality is flawless. It picks up exactly where the previous quest left off, and the reward (a secret about Menhard) makes perfect sense for a mother who has been observing the hired hand. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Information is strictly contained. Minimal paths work correctly, and reading the letter provides appropriate journal updates without breaking logic. |
| **Voice & Journal Fluency** | **4 / 5** | The dialogue is natural and emotive. A point is deducted only for the missing `greet_offer` and generic `opener`, which creates a slight robotic pause between this quest and the previous one. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Strong overall, but telling a son he 'need not confess... to any priest' after a robbery-homicide is a major theological anachronism for a 1403 Catholic. A loving mother would want him to confess to save his soul, even if she urges him to flee the secular law. |
| **Fun, Stakes & Agency** | **4 / 5** | A straightforward delivery quest elevated by genuine human stakes. The temptation to read the sealed letter adds a nice layer of player agency. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Bad Company*) | **`SYMPATHETIC`** | Excellent adaptation. The writer smartly split the long source story into a multi-part chain. This specific scene perfectly captures the mother's protective instinct, the violent husband, and the son's penitential crisis at the shrine. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The quest grounds the Old Czech verse satire of wayward students nicely in the physical reality of the Kuttenberg/Bylany area, though the letter's stance on the sacrament of confession needs a slight adjustment. |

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

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MAJOR] L01** (bible_period) at `npc_quest_lines.letter` (P3.09): The letter says 'you need not confess it to me or to any priest.' In 1403 Bohemia, failing to confess a mortal sin means eternal damnation. A devout mother would never tell her son to avoid the sacrament of confession, even if she wanted him to avoid the secular bailiff.
  - *Proposed Rewrite:* "To my dearest son Andreas.
Whatever you have done, God's mercy is great. Do not throw your life away in a cloister. Your home remains open to you. Your father shouts loud, but he is easily managed when his belly is full, and I have kept the silver safe under the boards. Come back before the winter frost sets in.
Your loving mother, Isabel."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (P1.01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — M01: The walk-up `greet_offer` is empty. Since this quest triggers immediately after Henry reports the son's grim intentions, Isabel should have a voiced reaction before the menu opens.
  - *Proposed Rewrite:* "I can't just let him do it, lad. I won't lose my boy to a cloister."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (P1.01): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — M02: Henry uses the generic 'Is there anything I can help you with?' which feels disjointed right after they just finished discussing her son's fate in the previous hand-in.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "Have you thought about what to do about Andreas?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Isabel"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Droopy Andreas"]
    Target -- "hand" --> TurnIn["Return to Isabel"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Plays well, though stitching from the previous quest needs polish. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Works perfectly. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **MINOR_ISSUES** | The letter contains a theological period slip. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Appropriate angry reaction and journal closure. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Cleanly handled. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Isabel | `kkut_woman_263` | Kuttenberg | — | — |
| **target** | Droopy Andreas | `kbyl_man_18` | Bylany | `(1623.6, 1098.9, 109.0)` | `#player:SetWorldPos({x=1623.6, y=1098.9, z=109.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Isabel:** *"He wants to take the cowl? I must stop him. Take this letter, sealed with a thumb of soot, to the Bylany shrine. John watches me too closely to go myself. Deliver it, and I will share a secret about Menhard the hired hand."*
3. **Pick Choice:** `"Why does he want to become a monk?"` → **Henry:** *"Why does he want to become a monk?"*
4. **Isabel:** *"He fell in with Menhard and a rough tavern crowd, and he thinks his life is over. My boy has a gentle heart, and the shame is breaking it."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Isabel:** *"Praise the saints! Hurry back to him at the shrine before he does something foolish."*
7. **HUD Objective:** `Deliver the letter to Andreas.`
8. **Journal Entry:** *"Isabel wrote a letter for her son Andreas in Bylany. I need to take it to him at the village shrine."*
9. **Pick Choice:** `"I brought a letter for you from Isabel in Kuttenberg."` → **Henry:** *"I brought a letter for you from Isabel in Kuttenberg."*
10. **Droopy Andreas:** *"From my mother? God forgive me, I shouldn't take it, but... let me see it."*
11. **Journal Entry:** *"I handed the letter to Droopy Andreas. Isabel will want to hear it."*
12. **Opening Greeting (Isabel):** *"Did you take my letter to Andreas at the shrine yet, lad? John is bound to start asking questions soon."*
13. **Pick Choice:** `"It's done. I gave Andreas your letter."` → **Henry:** *"It's done. I gave Andreas your letter."*
14. **Isabel:** *"Thank you. As for Menhard, the men say he's a thief, and they're right. I saw him pawn my John's war gear to the ale-wife."*
15. **Journal Entry:** *"I handed the letter over to Andreas. Isabel told me her secret about Menhard the hired hand."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I brought a letter for you from Isabel in Kutten…"` → `"It's done. I gave Andreas your letter."`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"Is there anything I can help you with?"` → `"Why does he want to become a monk?"` → `"I'll help you."` → `"I brought a letter for you from Isabel in Kutten…"` → `"It's done. I gave Andreas your letter."`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"Is there anything I can help you with?"` → `"Why does he want to become a monk?"` → `"I'll help you."` → `"I changed my mind. I'm not taking your letter."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why does he want to become a monk?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 6a8f707440d8
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 6a8f707440d8 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 6a8f707440d8 --all-paths
```

