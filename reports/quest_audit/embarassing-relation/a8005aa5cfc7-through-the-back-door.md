# Through the Back Door (`a8005aa5cfc7`) — Score: **82.1 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Beggar's Secret* (`embarassing-relation`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `5` (`9/12` scripted sequences covered)
- **Follows**: `f6b3fd8270d8` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** This quest serves as a narratively satisfying coda to its predecessor, allowing the player to act on the truth uncovered in the first part. The story effectively channels authentic 1403 burgher status anxieties regarding public association with vagrants. The primary issues are mechanical (promising a merchant discount from an NPC whose daily schedule lacks a market stall) and a minor period slip (having a former levied footman-turned-beggar casually mention reading a letter himself).

**Player Experience:** A warm, low-stakes capstone to a family dispute. Players will appreciate seeing Markvart's shame turn into a concrete olive branch, and the mechanics of letter delivery (with the option to open it) work well. The only friction will be players fruitlessly searching for Markvart's promised merchant stall to use their discount.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.6** | 20.0 |
| **Overall Quality Score** | **82.1** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Plot causality and logic are sound, but the reward structure promises access to a vendor stall that the NPC's world metadata does not support. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Excellent. The transition from the previous quest is handled cleanly, and minimal exposition paths do not skip logical beats. |
| **Voice & Journal Fluency** | **4 / 5** | Strong character voices for Markvart and Thomas, though the journal's complaint about losing 'groschen' clashes with the promised discount, and Thomas implying he can read feels unnatural for his class. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Captures the class dynamics and street-level politics perfectly. The only miss is the literacy of a beggar and former levied footman. |
| **Fun, Stakes & Agency** | **4 / 5** | Provides excellent emotional payoff to the prior quest, though mechanically it is just a simple A-to-B delivery without a final twist. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *The Beggar's Secret*) | **`SYMPATHETIC`** | Perfectly completes the narrative arc of 'The Beggar's Secret' by demonstrating Markvart's remorse while remaining true to his persistent cowardice. Having him arrange a meeting 'through the back door' respects both his character flaws and his cousin's simple wish. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately reflects the intense sensitivity of rising burghers to public disgrace in the street, aligning beautifully with both the Pseudo-Bernard text and the Jihlava Oberhof rulings on civic shame. |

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

- **[MAJOR] L01** (reward_world) at `reward_kind / npc_quest_text.thanks` (World Metadata / P1.14): Markvart promises Henry the 'first pick of what comes in... at my stall' and grants a mechanical 'discount', but his daily routine is purely 'loitering'. A non-merchant NPC cannot grant a functional vendor discount, leaving the player searching for a non-existent shop.
  - **Option 1:** Change the mechanical reward to groschen and rewrite Markvart's offer/thanks dialogue to reflect a cash payment.
  - **Option 2:** Change Markvart's class/routine to actually run a market stall so the discount mechanic works as intended.
  - **Option 3:** Give Henry a physical trade good (like a piece of fine cloth) as a one-off reward instead of a standing discount.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MINOR] L02** (bible_period) at `npc_quest_lines.hand_reply` (P1.10): Thomas (a beggar and former levied foot soldier) implies he will read the letter himself ('I'll read it'), which is highly improbable for his social class in 1403.
  - *Proposed Rewrite:* "From Markvart? Let me see that... Well I never. I'll ask one of the brothers to read it to me when the priests aren't watching."
- **[MINOR] L03** (narrative_sense) at `npc_quest_text.log_completed_kept` (P4.12): Henry's journal notes he was chased off 'without a single groschen', but Markvart only ever promised him a standing price/discount at his stall, not a cash payment.
  - *Proposed Rewrite:* "I told Markvart I lost his letter. He cursed me for a careless fool and chased me off empty-handed."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty string. Since this immediately follows the prior quest, Markvart should urgently stop Henry before he walks away.
  - *Proposed Rewrite:* "Lad, wait! Don't go yet!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback opener instead of reacting naturally to Markvart calling him back or acting agitated.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You wanted something else?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Markvart Schmidt"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Gaunt Thomas"]
    Target -- "hand" --> TurnIn["Return to Markvart Schmidt"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Thomas shouldn't be able to read the letter himself; Markvart's discount reward is mechanically dubious. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same minor issues as full path. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **MINOR_ISSUES** | Same minor issues as full path. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **MINOR_ISSUES** | Journal log incorrectly references losing out on groschen rather than the promised vendor discount. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Cleanly handled. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Markvart Schmidt | `kkut_extras_man_104` | Kuttenberg | `(3172.9, 650.8, 51.8)` | `#player:SetWorldPos({x=3172.9, y=650.8, z=51.8})` |
| **target** | Gaunt Thomas | `kkut_begginMonk_1` | Kuttenberg | `(3225.0, 630.6, 49.0)` | `#player:SetWorldPos({x=3225.0, y=630.6, z=49.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Markvart Schmidt:** *"Lad, wait. I've written a letter asking Thomas to come to my door after dark for wine. I dare not hand it to a beggar myself. Deliver it, and you can buy whatever comes to my stall at my own cost, whenever you call."*
3. **Pick Choice:** `"Why can't you just talk to him?"` → **Henry:** *"Why can't you just talk to him?"*
4. **Markvart Schmidt:** *"If the merchant council sees me speaking with a vagrant, my standing is ruined. I want to mend things, but I won't lose my trade over it."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Markvart Schmidt:** *"Thank the saints. You know where to find him by the marketplace. Keep it hidden, lad."*
7. **HUD Objective:** `Deliver Markvart's letter to Gaunt Thomas.`
8. **Journal Entry:** *"Markvart Schmidt gave me a letter for his cousin Gaunt Thomas, who sits on the church steps. It's an invitation for a drink, though Markvart insists it has to be kept quiet."*
9. **Pick Choice:** `"I've got a letter for you, from Markvart Schmidt."` → **Henry:** *"I've got a letter for you, from Markvart Schmidt."*
10. **Gaunt Thomas:** *"From Markvart? Let me see that... Well I never. I'll read it when the priests aren't watching."*
11. **Journal Entry:** *"I handed the letter to Gaunt Thomas. Markvart Schmidt will want to hear it."*
12. **Opening Greeting (Markvart Schmidt):** *"Well, lad? Is the letter safely in my cousin's hands, or are you trying to ruin me?"*
13. **Pick Choice:** `"I gave your cousin the letter."` → **Henry:** *"I gave your cousin the letter."*
14. **Markvart Schmidt:** *"You have my thanks. As I promised, come to my stall whenever you like and take first pick at cost."*
15. **Journal Entry:** *"I put the letter in Gaunt Thomas's hand. Markvart held up his end of the bargain and said I can buy anything at his stall for what he paid."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I've got a letter for you, from Markvart Schmidt…"` → `"I gave your cousin the letter."`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"Is there anything I can help you with?"` → `"Why can't you just talk to him?"` → `"I'll help you."` → `"I've got a letter for you, from Markvart Schmidt…"` → `"I gave your cousin the letter."`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"Is there anything I can help you with?"` → `"Why can't you just talk to him?"` → `"I'll help you."` → `"I'm sorry, I lost your letter."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why can't you just talk to him?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest a8005aa5cfc7
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest a8005aa5cfc7 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest a8005aa5cfc7 --all-paths
```

