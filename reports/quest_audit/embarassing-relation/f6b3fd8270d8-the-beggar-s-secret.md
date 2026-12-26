# The Beggar's Secret (`f6b3fd8270d8`) — Score: **62.0 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Beggar's Secret* (`embarassing-relation`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`15/25` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest has a strong, emotionally resonant premise perfectly mirroring the source story, with great voice work for both characters. However, it suffers from a major structural blocker: the model hallucinated a second 'deliver a letter' task at the end of the successful hand-in by duplicating the initial `offer`/`accept`/`agreed` text fields. This overwrites the start of the quest in the engine and promises mechanically unsupported rewards. Minor polish is also needed for a modern idiom ('stop sweating') and missing introductory hooks.

**Player Experience:** The player meets a nervously status-obsessed burgher who wants to know what his beggar cousin intends. The twist—that the beggar just wants his childhood friend back—is touching and well-written. The various dialog approaches (threaten, persuade, pay, lie) all feel grounded and responsive. Unfortunately, the hand-in abruptly breaks logic by trying to start a non-existent delivery quest the moment the current one ends, which shatters immersion.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **18.2** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **19.6** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **62.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | Plot and motive are excellent, but the hand-in sequence is structurally broken by attempting to append a second quest using duplicated string fields, ruining reward coherence. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Zero unearned knowledge. Henry's lies, reports, and persuasions perfectly match what he has learned across every branch without bleeding details. |
| **Voice & Journal Fluency** | **4 / 5** | Dialogue is generally punchy and characterful, but uses the modern idiom 'stop sweating'/'let him sweat' for 'stop worrying'. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Strong fit for 1403 Bohemia's social fabric. Minor anachronism in the broken ending ('at my own cost' as a modern retail concept) and slightly imprecise location directions. |
| **Fun, Stakes & Agency** | **4 / 5** | The stakes feel surprisingly human and the twist is rewarding. It would be a 5 if the hand-in didn't break mechanically. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *The Beggar's Secret*) | **`SYMPATHETIC`** | Captures the heart of the source story beautifully, keeping the focus on the burgher's paranoia and the cousin's simple desire for fellowship without blowing the stakes out of proportion. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Perfectly aligns with the cited primary sources (Pseudo-Bernard and the Jihlava Oberhof rulings) regarding a rising burgher's acute anxiety over public disgrace and familial shame. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Pseudo-Bernard on running a household (#8404)** (*14th-c. Bohemian Archival Parallel*, 13th c. (Czech ms. of 1447) · Bohemia / Moravia): Old Czech *Řeč Bernarda doktora o řádném hospodářství* on burgher household status anxiety, prudence, and fear of public shame. (Archival summary: It is wise to frequently check the state of one's affairs, because it brings less shame to cut back on expenses voluntarily before a fall than to be forced to do so after ruin strikes.)
  - *Citation:* oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), Řeč Bernarda doktora k velebnému a statečnému rytieři Rejmundovi o řádném hospodářství (2021), p. 174r [Record #8404]. — [Primary Edition](https://vokabular.ujc.cas.cz/moduly/edicni/edice/106bea81-ac2c-4aee-b699-c9e5700b4a8b/plny-text/s-aparatem/folio/174r)
  - *Primary Excerpt (trans.):* "To frequently look after one's things, which they are and how they are, is great prudence, for it is less shame to restrain oneself in time before a fall, than when one would already have fallen."
- **Jihlava Oberhof rulings (#6045)** (*14th-c. Bohemian Archival Parallel*, late 14th–early 15th c. · Bohemia / Moravia): Jihlava Oberhof ruling illustrating the acute sensitivity of rising burghers and councillors to public disgrace in the street. (Archival summary: The man threatened a sworn man that once he steps down and becomes a commoner, he will demand his money so aggressively that the man will be shamed for the rest of his life.)
  - *Citation:* Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 167 [Record #6045]. — [Primary Edition](https://www.rbmonline.cz/portal/book/984?lpage=167) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/984/175.jpg)
  - *Primary Excerpt (trans.):* "know that you have promised me and have not kept it for me; if I live to see the day that you become a commoner as I am now, I will demand payment from you in such a way that you must be ashamed of it as long as you ever live a day"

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
            <h3>Pseudo-Bernard on running a household (#8404)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">13th c. (Czech ms. of 1447) · Bohemia / Moravia</p>
          <p>Old Czech *Řeč Bernarda doktora o řádném hospodářství* on burgher household status anxiety, prudence, and fear of public shame. (Archival summary: It is wise to frequently check the state of one&#x27;s affairs, because it brings less shame to cut back on expenses voluntarily before a fall than to be forced to do so after ruin strikes.)</p>
          <blockquote class="source-quote">&ldquo;To frequently look after one&#x27;s things, which they are and how they are, is great prudence, for it is less shame to restrain oneself in time before a fall, than when one would already have fallen.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), Řeč Bernarda doktora k velebnému a statečnému rytieři Rejmundovi o řádném hospodářství (2021), p. 174r [Record #8404].</span>
            <span class="source-links"><a href="https://vokabular.ujc.cas.cz/moduly/edicni/edice/106bea81-ac2c-4aee-b699-c9e5700b4a8b/plny-text/s-aparatem/folio/174r" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Jihlava Oberhof rulings (#6045)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Bohemia / Moravia</p>
          <p>Jihlava Oberhof ruling illustrating the acute sensitivity of rising burghers and councillors to public disgrace in the street. (Archival summary: The man threatened a sworn man that once he steps down and becomes a commoner, he will demand his money so aggressively that the man will be shamed for the rest of his life.)</p>
          <blockquote class="source-quote">&ldquo;know that you have promised me and have not kept it for me; if I live to see the day that you become a commoner as I am now, I will demand payment from you in such a way that you must be ashamed of it as long as you ever live a day&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 167 [Record #6045].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/984?lpage=167" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/984/175.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (reward_world) at `npc_quest_text.offer` (P1.17 - P1.19): The quest attempts to append a second 'deliver a letter' task to the end of the `truth` hand-in by reusing the `offer`, `accept`, and `agreed` fields. A single `ask` quest only has one set of these fields, so the text will overwrite the start of the quest. Furthermore, the promise of 'buy whatever comes to my stall at my own cost' is mechanically unsupported by the 12 groschen reward.
  - **Option 1:** Delete the post-thanks dialogue entirely and let the quest end cleanly on the 12 groschen reward.
  - **Option 2:** Convert this into a two-part sequential chain where the second quest is `kind=deliver` with the letter as the item.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MINOR] L06** (voice_fluency) at `npc_quest_lines.persuade_no` (P3.12): 'Let him sweat' incorrectly uses the same modern idiom for 'worry' rather than physical exertion.
  - *Proposed Rewrite:* "Let him lose sleep. A man who crosses the street to avoid his own blood deserves it."
- **[MINOR] L07** (narrative_sense) at `npc_quest_lines.agreed` (P1.06): Markvart says 'Just head out my door', but his daily routine has him loitering in the street or at a stash area by day, not standing inside his house.
  - *Proposed Rewrite:* "Thank God. You'll find him sitting on the church steps near the marketplace. Just head towards Town Hall Street."
- **[MINOR] M04** (bible_period) at `npc_quest_lines.persuade` (P1.11): Matched `stop sweating`: Modern idiom, legalism, or post-1403 anachronism. — M04: 'stop sweating' is a modern idiom for 'stop worrying'.
  - *Current:* "He's terrified you're going to bleed him dry. If you tell me the truth, he might actually stop sweating."
  - *Proposed Rewrite:* "He's terrified you're going to bleed him dry. Tell me the truth, and he might finally get a wink of sleep."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (P1.01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — M01: Walk-up `greet_offer` is empty, leaving the giver silent before the interaction begins.
  - *Proposed Rewrite:* "Over here, quickly! Don't make a scene..."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (P1.01): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — M02: Uses generic fallback `opener` instead of reacting to the giver's nervous demeanour.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You keep looking over your shoulder. Are you in trouble?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (P1.05): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — M03: `ask` quest has no custom Henry `accept` line.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll find out what he's after."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Markvart Schmidt"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Gaunt Thomas"]
    Target -- "persuade" --> TurnIn["Return to Markvart Schmidt"]
    Target -- "threaten" --> TurnIn["Return to Markvart Schmidt"]
    Target -- "pay" --> TurnIn["Return to Markvart Schmidt"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Appends a hallucinated second quest using duplicated start fields at the end of the hand-in, promising unsupported mechanics. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Broken by the same duplicated end-fields as canonical_full. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Broken by the same duplicated end-fields upon a successful truth hand-in. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **BROKEN** | Broken by the same duplicated end-fields upon a successful truth hand-in. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 3 groschen | **BROKEN** | Broken by the same duplicated end-fields upon a successful truth hand-in. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Avoids the broken hand-in sequence because the giver reacts with anger/fear and terminates the conversation cleanly. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Cleanly handles the refusal to speak. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Cleanly handles the target dying. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Cleanly handles Henry backing out. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Markvart Schmidt | `kkut_extras_man_104` | Kuttenberg | `(3172.9, 650.8, 51.8)` | `#player:SetWorldPos({x=3172.9, y=650.8, z=51.8})` |
| **target** | Gaunt Thomas | `kkut_begginMonk_1` | Kuttenberg | `(3225.0, 630.6, 49.0)` | `#player:SetWorldPos({x=3225.0, y=630.6, z=49.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Markvart Schmidt:** *"My cousin Gaunt Thomas begs on the church steps. I'm terrified he'll demand silver to keep our blood tie quiet. I dare not be seen with a vagrant, but if you find out what he's planning, I'll pay you."*
3. **Pick Choice:** `"How did he end up begging on the church steps?"` → **Henry:** *"How did he end up begging on the church steps?"*
4. **Markvart Schmidt:** *"The muster took him to the mud of the Hungarian march. He came back with a ruined leg and chose the company of vagrants over honest work."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Markvart Schmidt:** *"Thank God. You'll find him sitting on the church steps near the marketplace. Just head out my door and go right by Town Hall Street."*
7. **HUD Objective:** `Find out from Gaunt Thomas what he intends.`
8. **Journal Entry:** *"Markvart Schmidt is afraid his beggar cousin on the church steps is waiting to bleed him dry. I need to find Gaunt Thomas and ask him."*
9. **Pick Choice:** `"Markvart Schmidt sent me. He wants to know what you want from him."` → **Henry:** *"Markvart Schmidt sent me. He wants to know what you want from him."*
10. **Gaunt Thomas:** *"Tell Markvart I'm simply waiting for God's judgment on the proud. The Almighty sees how men treat their own flesh."*
11. **Pick Choice:** `"He's terrified you're going to bleed him dry. If you tell me the truth, he might actually stop sweating."` → **Henry:** *"He's terrified you're going to bleed him dry. If you tell me the truth, he might actually stop sweating."*
12. **Gaunt Thomas:** *"I don't want his silver. I just want to sit with him, share a cup of cheap wine, and talk about the loft we shared as boys."*
13. **Journal Entry:** *"Gaunt Thomas admitted he only wants a cup of wine and to remember the loft they shared as boys. He swore he wants no coin."*
14. **Opening Greeting (Markvart Schmidt):** *"Mein Gott, don't just stand there! Did you speak to Thomas? What does the vagrant want from me?"*
15. **Pick Choice:** `"He doesn't want your money. He only wants to share a cup of wine and talk about the loft you two shared."` → **Henry:** *"He doesn't want your money. He only wants to share a cup of wine and talk about the loft you two shared."*
16. **Markvart Schmidt:** *"He only wants a cup of wine? Merciful God, I have been a fool. Here is the silver I promised you."*
17. **Markvart Schmidt:** *"Lad, wait. I've written a letter asking Thomas to come to my door after dark for wine. I dare not hand it to a beggar myself. Deliver it, and you can buy whatever comes to my stall at my own cost, whenever you call."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Markvart Schmidt:** *"Thank the saints. You know where to find him by the marketplace. Keep it hidden, lad."*
20. **Journal Entry:** *"I told Markvart that his cousin just wants to share a drink and remember their youth. He paid me for the news and looked deeply ashamed."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Markvart Schmidt sent me. He wants to know what …"` → `"He's terrified you're going to bleed him dry. If…"` → `"He doesn't want your money. He only wants to sha…"` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"How did he end up begging on the church steps?"` → `"I'll help you."` → `"Markvart Schmidt sent me. He wants to know what …"` → `"He's terrified you're going to bleed him dry. If…"` → `"Stop talking in riddles before I beat the answer…"` → `"He doesn't want your money. He only wants to sha…"` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"How did he end up begging on the church steps?"` → `"I'll help you."` → `"Markvart Schmidt sent me. He wants to know what …"` → `"Stop talking in riddles before I beat the answer…"` → `"He doesn't want your money. He only wants to sha…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 3 groschen)*: `"Is there anything I can help you with?"` → `"How did he end up begging on the church steps?"` → `"I'll help you."` → `"Markvart Schmidt sent me. He wants to know what …"` → `"Look, I'll give you a few groschen from my own p…"` → `"He doesn't want your money. He only wants to sha…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"How did he end up begging on the church steps?"` → `"I'll help you."` → `"He's waiting for the right moment to ruin you. H…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"How did he end up begging on the church steps?"` → `"I'll help you."` → `"Markvart Schmidt sent me. He wants to know what …"` → `"He's terrified you're going to bleed him dry. If…"` → `"I spoke to him, but what he said is his own busi…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Gaunt Thomas died before I could speak to him. T…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"How did he end up begging on the church steps?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest f6b3fd8270d8
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest f6b3fd8270d8 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest f6b3fd8270d8 --all-paths
```

