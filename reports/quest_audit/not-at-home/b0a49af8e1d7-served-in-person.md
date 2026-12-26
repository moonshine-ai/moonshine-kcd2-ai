# Served in Person (`b0a49af8e1d7`) — Score: **22.9 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Served in Person* (`not-at-home`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `5` (`9/12` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest completely flattens its excellent historical source story into a rote A-to-B delivery errand. The nobleman accepts the summons instantly, stripping out his refusal, his fear of a road ambush, the bribe offer, and the player's choice to lie to the scribe or force the delivery. Additionally, it contains a strict animal cruelty violation in the exposition. Needs significant structural additions to meet shipping standards.

**Player Experience:** The player is told about a nobleman who audaciously avoided previous messengers. When Henry arrives, the nobleman simply sighs and takes the letter immediately. No tension, no choices, no pushback, and no twists. It feels like a placeholder for a much more engaging quest.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **8.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **17.4** | 30.0 |
| Character Voice & 1403 Period Craft | **18.4** | 25.0 |
| Fun, Human Stakes & Player Agency | **2.7** | 20.0 |
| **Overall Quality Score** | **22.9** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | Functional as a delivery quest, but abandons the premise set up in both the source material and its own cast bios, resulting in an anticlimactic and confusingly easy resolution. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Knowledge gating is adequate; Henry only learns the details of the debt if he asks or breaks the seal. |
| **Voice & Journal Fluency** | **4 / 5** | The dialogue is largely period-appropriate and characterful, though undermined by the missing branches restricting the expressions of those voices. |
| **1403 Bohemia & Bible Fit** | **3 / 5** | The 'dog fight' reference is a strict violation of the animal cruelty ban. The offscreen hospitality reward is well-handled within acceptable constraints. |
| **Fun, Stakes & Agency** | **1 / 5** | Completely linear and flat delivery with zero player agency, pushback, twist, or choices at the destination. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Served in Person*) | **`UNSYMPATHETIC`** | Flattens the source story entirely. The core dilemma—the nobleman offering a bribe to falsely report his absence because he genuinely fears an ambush on the road—is entirely missing, despite being outlined in the generated story and the character's own cast bio. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The premise of serving a formal summons from the lord's court and the threat of fines for absence fit period legal custom well, cleanly integrating the Desky dvorské historical record. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `deliver` of a custom letter, with the tell / lie return of a `travel`. The nobleman's holder menu takes the letter or refuses it; refusal is the pay branch run the other way. The ambush is spoken about, never staged.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Royal court summonses 1383–1407 (#6588)** (*Direct Bohemian Archival Record*, 1405 · domicillo suo): Two court executors report that when they went to serve a warning to Gallus in his own home, in front of his household, Gallus himself told them he was not at home.
  - *Citation:* Friedrich, Gustav, Desky dvorské Království českého. Díl VII, První kniha půhonná z let 1383-1407 (1929), p. 93 [Record #6588]. — [Primary Edition](https://www.rbmonline.cz/portal/book/306?lpage=93) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/306/127.jpg)
  - *Primary Excerpt (trans.):* "And Wenceslaus called Rus of Radkow and Johannes of Lyssina alias of Marssowicz, executors of the warning, reported that they warned this Gallus in his dwelling before his household, but Gallus himself denied that he was in the house;"
- **Royal court summonses 1383–1407 (#6650)** (*Direct Bohemian Archival Record*, 1404 · Bohemia / Moravia): Stephanus of Hlazowicz testifies that Zacharias was not properly summoned and is afraid to appear in court because he fears ambushes and the king's anger.
  - *Citation:* Friedrich, Gustav, Desky dvorské Království českého. Díl VII, První kniha půhonná z let 1383-1407 (1929), p. 129 [Record #6650]. — [Primary Edition](https://www.rbmonline.cz/portal/book/306?lpage=129) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/306/163.jpg)
  - *Primary Excerpt (trans.):* "Stephanus of Hlazowicz says that the aforesaid Zacharias is not correctly cited, and that on account of ambushes and royal indignation he does not dare to come to the terms."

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
            <h3>Royal court summonses 1383–1407 (#6588)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1405 · domicillo suo</p>
          <p>Two court executors report that when they went to serve a warning to Gallus in his own home, in front of his household, Gallus himself told them he was not at home.</p>
          <blockquote class="source-quote">&ldquo;And Wenceslaus called Rus of Radkow and Johannes of Lyssina alias of Marssowicz, executors of the warning, reported that they warned this Gallus in his dwelling before his household, but Gallus himself denied that he was in the house;&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Friedrich, Gustav, Desky dvorské Království českého. Díl VII, První kniha půhonná z let 1383-1407 (1929), p. 93 [Record #6588].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/306?lpage=93" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/306/127.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Royal court summonses 1383–1407 (#6650)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1404 · Bohemia / Moravia</p>
          <p>Stephanus of Hlazowicz testifies that Zacharias was not properly summoned and is afraid to appear in court because he fears ambushes and the king&#x27;s anger.</p>
          <blockquote class="source-quote">&ldquo;Stephanus of Hlazowicz says that the aforesaid Zacharias is not correctly cited, and that on account of ambushes and royal indignation he does not dare to come to the terms.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Friedrich, Gustav, Desky dvorské Království českého. Díl VII, První kniha půhonná z let 1383-1407 (1929), p. 129 [Record #6650].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/306?lpage=129" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/306/163.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.hand_reply` (npc_quest_lines.hand_reply): Completely drops the source story's dilemma and the target's own cast bio. John of Petschkau accepts the letter instantly rather than offering a bribe to take it back and lie about his whereabouts due to his fear of Stephen.
  - **Option 1:** Add a 'refuse/bribe' branch to John of Petschkau's dialogue where he explains his fear of ambush and offers Henry 10 groschen to take the letter back.
  - **Option 2:** Add 'lie' and 'truth_with_excuse' reporting branches for Henry when returning to the scribe.
  - **Option 3:** Allow Henry to accept the bribe, or intimidate/persuade John into taking the letter anyway.
- **[BLOCKER] M03** (bible_period) at `npc_quest_lines.more_reply`: Implied deliberate animal cruelty (`dog fight`) prohibited by `bible.md` §5.3.
  - *Current text:* "Because he thinks avoiding the law makes it disappear. He bickers over a dog fight wager like a petulant child instead of acting his station."
  - **Option 1:** Reframe the incident as accidental loss, straying, wolves, or natural illness.
  - **Option 2:** Replace the subplot if it hinges on harming an animal.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[BLOCKER] L02** (bible_period) at `npc_quest_lines.more_reply` (npc_quest_lines.more_reply): Mentions a 'dog fight wager', which violates the KCD2 Narrative Bible's strict zero-tolerance ban on implied animal cruelty or wagers involving animal suffering.
  - *Proposed Rewrite:* "Because he thinks avoiding the law makes it disappear. He bickers over an unpaid wager on an archery match like a petulant child instead of acting his station."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Empty walk-up greeting hook. The scribe should be visibly frustrated to match his cast bio.
  - *Proposed Rewrite:* "God's wounds, does no one in this town respect the law? I swear I'm surrounded by children."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Generic fallback opener 'Is there anything I can help you with?'.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like a man with a heavy burden."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Richard Smith"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["John of Petschkau"]
    Target -- "hand" --> TurnIn["Return to Richard Smith"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Misses the target's resistance, bribe offer, and fear of ambush, turning it into a flat delivery errand lacking the core narrative dilemma. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Same as above. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **BROKEN** | Same as above. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Mechanically and tonally sound for a refusal sequence. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Mechanically and tonally sound. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Richard Smith | `ksuc_man_17` | Suchdol | `(750.6, 3344.6, 142.1)` | `#player:SetWorldPos({x=750.6, y=3344.6, z=142.1})` |
| **target** | John of Petschkau | `kkut_additive_man_115` | Kuttenberg | `(3138.6, 832.3, 55.6)` | `#player:SetWorldPos({x=3138.6, y=832.3, z=55.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Richard Smith:** *"I have a formal writ for John of Petschkau in Kuttenberg. The stubborn fool looked my last messenger in the eye and claimed he wasn't home. Put this parchment in his hands, and I'll guarantee you a seat at my table when we dine."*
3. **Pick Choice:** `"Why would a nobleman lie to a messenger boy?"` → **Henry:** *"Why would a nobleman lie to a messenger boy?"*
4. **Richard Smith:** *"Because he thinks avoiding the law makes it disappear. He bickers over a dog fight wager like a petulant child instead of acting his station."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Richard Smith:** *"Thank the Lord for a capable man. You will find him near Merchants' Street in Kuttenberg, the first large house past the swordsmith. Don't let him brush you off."*
7. **HUD Objective:** `Deliver the letter to John of Petschkau.`
8. **Journal Entry:** *"Richard Smith gave me a sealed parchment for John of Petschkau. I have to find the nobleman at his townhouse in Kuttenberg and put the writ right in his hand."*
9. **Pick Choice:** `"I have a parchment here for you. It's from Richard Smith."` → **Henry:** *"I have a parchment here for you. It's from Richard Smith."*
10. **John of Petschkau:** *"What's this? A writ from Suchdol? Saint Wenceslas, I told that ink-stained fool to leave me be. I suppose I have to take it now."*
11. **Journal Entry:** *"I handed the letter to John of Petschkau. Richard Smith will want to hear it."*
12. **Opening Greeting (Richard Smith):** *"Have you put my writ into the hands of John of Petschkau yet? I won't suffer his games forever."*
13. **Pick Choice:** `"As I promised. I put the parchment directly into John of Petschkau's hands."` → **Henry:** *"As I promised. I put the parchment directly into John of Petschkau's hands."*
14. **Richard Smith:** *"Well you sorted that out nicely! As promised, there's a seat at my table when we dine. You've earned it."*
15. **Journal Entry:** *"I handed the parchment to John of Petschkau. The scribe was satisfied with the work and invited me to dine with his household."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I have a parchment here for you. It's from Richa…"` → `"As I promised. I put the parchment directly into…"`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"Is there anything I can help you with?"` → `"Why would a nobleman lie to a messenger boy?"` → `"I'll help you."` → `"I have a parchment here for you. It's from Richa…"` → `"As I promised. I put the parchment directly into…"`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"Is there anything I can help you with?"` → `"Why would a nobleman lie to a messenger boy?"` → `"I'll help you."` → `"I am not going to deliver your parchment."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why would a nobleman lie to a messenger boy?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest b0a49af8e1d7
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest b0a49af8e1d7 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest b0a49af8e1d7 --all-paths
```

