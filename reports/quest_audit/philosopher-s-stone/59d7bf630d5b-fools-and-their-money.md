# Fools and their Money (`59d7bf630d5b`) — Score: **45.9 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fools and their Money* (`philosopher-s-stone`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `7` (`15/25` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest features a strong, historically grounded premise involving alchemical fraud, but suffers from critical narrative and mechanical logic errors. The giver's offer contradicts the core conflict by claiming the nobleman already returned the device, turning the demand for payment into illogical extortion. Additionally, the `pay` branch creates an absurd economic exchange, and the `broker` branch has a glaring conversational loop.

**Player Experience:** Players will enjoy the grounded conflict between a desperate, disgraced monk and an arrogant nobleman. However, they will be confused by the monk demanding payment for a returned item, baffled by the option to pay 25 groschen to receive a smaller purse in return, and jarred by the nobleman repeating his initial refusal verbatim when returning with the monk's confession.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.3** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **45.9** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The core premise is broken in the offer: Basil claims Alan 'gave it straight back' but still demands the purse, which makes no sense. Furthermore, the `pay` branch has Henry paying 25 groschen to receive a smaller purse of groschen back, and Basil promises an altar mass despite being exiled. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | No unearned knowledge is assumed on minimal paths, but the `broker` branch suffers from severe conversational stitching issues, forcing Henry to repeat his initial `open` line and Alan to repeat his refusal verbatim before the confession can be delivered. |
| **Voice & Journal Fluency** | **4 / 5** | Alan's haughty nobleman voice and Basil's desperate monk persona are well-written. However, the generic opener and missing greet_offer weaken the hook, and Basil's promise of an altar mass contradicts his exiled status. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | The alchemical fraud perfectly grounds the superstition in mundane reality. However, 'Tarmark' is a hallucinated location, and 'half an hour's walk' borders on anachronistic timekeeping. |
| **Fun, Stakes & Agency** | **4 / 5** | The setup of a disgraced monk and an arrogant, skeptical nobleman provides a strong, grounded conflict. The multiple resolution paths (persuade, threaten, pay, broker) offer excellent player agency once the mechanical logic is fixed. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fools and their Money*) | **`SYMPATHETIC`** | The adaptation successfully compresses the source story's multi-stage alchemist hunt into a tight, character-driven confrontation between the monk and the nobleman, preserving the moral tension and the follow-up hook. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The use of a 'crude trick of gilded lead' perfectly aligns with the historical reality of 14th-century alchemical fraud cited in Pope John XXII's 1317 decretal and Chaucer's Canon's Yeoman's Tale. |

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

- **[MAJOR] L05** (epistemic) at `npc_quest_lines.open` (P6.16): When returning to Alan with the monk's confession, Henry is forced to use the `open` line again, making Alan repeat his initial refusal verbatim before Henry can say the monk confessed.
  - **Option 1:** Elevate the `brokered` prompt to the root of Alan's dialog graph once the confession is obtained, bypassing the `open` node.
  - **Option 2:** Make the `open` line conditional, so if Henry has the confession, the text changes and skips Alan's default refusal.

### B. Auto-Fixable by Model Pass (`8` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_text.offer` (P1.02): Basil says Alan 'gave it straight back'. If Alan already returned the goods, Basil has no logical claim to payment, turning the quest into extortion and contradicting the source.
  - *Proposed Rewrite:* "A nobleman, Alan of Old Kutna, took my alchemical device, called it a hoax, and refused to pay the purse we agreed on! I need that coin to recover what I lost. Fetch it, and I'll pray for your dead."
- **[BLOCKER] L02** (narrative_sense) at `npc_quest_text.thanks` (P1.16): Basil says he will say a mass 'tomorrow morning when I have the altar.' But he is disgraced, exiled, and explicitly forbidden from entering the monastery.
  - *Proposed Rewrite:* "Oh, praise be! It's less than we agreed on, but better than nothing. I will pray for your dead tonight. The Lord still hears me out here in the cold."
- **[MAJOR] L03** (narrative_sense) at `npc_quest_lines.pay` (P5.11): Henry pays Alan 25 groschen out of his pocket, but asks Alan to give him a smaller purse of groschen to take to the monk. This is economically absurd unless Henry is buying the fake device off Alan.
  - *Proposed Rewrite:* "I'll buy that fake device off you right now for twenty-five groschen. Just give me a token purse I can take back to the monk to settle his pride."
- **[MAJOR] L04** (narrative_sense) at `npc_quest_lines.pay_yes` (P5.12): Response needs to match the corrected `pay` line where Henry buys the device.
  - *Proposed Rewrite:* "Ha! You want to buy a box of lead? You're as mad as he is. Very well, take the junk, and here's a few groschen to shut him up."
- **[MINOR] L06** (bible_period) at `npc_quest_lines.agreed` (P1.06): 'Tarmark' is a hallucinated location name, and Kuttenberg has no such place.
  - *Proposed Rewrite:* "Praise the Lord. You can find him in Kuttenberg, usually lingering by the town square. It's just a short walk past the church from here."
- **[POLISH] L09** (narrative_sense) at `npc_quest_lines.log_completed_paid` (P5.20): Needs to match the rewritten `pay` economic logic where Henry buys the device.
  - *Proposed Rewrite:* "I bought the fake device from Alan of Old Kutna with my own silver, just so he'd hand over a purse to satisfy the monk."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Missing walk-up `greet_offer` string. Basil will stand silently looking at Henry before the dialog menu appears.
  - *Proposed Rewrite:* "Please, good Christian! Could you spare a moment for a ruined man?"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses a generic opener instead of responding naturally to Basil's distress and cradled, ruined hand.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "What happened to your hand? And what are you doing out here?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Brother Basil"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Alan of Old Kutna"]
    Target -- "persuade" --> TurnIn["Return to Brother Basil"]
    Target -- "threaten" --> TurnIn["Return to Brother Basil"]
    Target -- "pay" --> TurnIn["Return to Brother Basil"]
    Target -- "broker" --> Apology["Brother Basil: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Basil's offer claims Alan already returned the device, making the demand for the purse illogical. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Inherits the broken premise from the offer. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Inherits the broken premise from the offer. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **BROKEN** | Inherits the broken premise from the offer. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 25 groschen | **BROKEN** | Henry pays 25 groschen to Alan just to receive a smaller purse of groschen back, which is economically absurd. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **BROKEN** | Returning to Alan forces Henry to repeat the `open` line, causing Alan to repeat his initial refusal verbatim. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Abandons cleanly before the logic issues manifest. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Brother Basil | `ksed_man_2` | Sedletz | `(3883.1, 746.8, 28.5)` | `#player:SetWorldPos({x=3883.1, y=746.8, z=28.5})` |
| **target** | Alan of Old Kutna | `kkut_extras_man_149` | Kuttenberg | `(3037.5, 760.5, 56.5)` | `#player:SetWorldPos({x=3037.5, y=760.5, z=56.5})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Brother Basil:** *"A nobleman, Alan of Old Kutna, called my device a hoax. He gave it straight back but refused to pay the purse we agreed on. I need that coin to recover what I lost. Fetch it, and I'll say a mass for your dead."*
3. **Pick Choice:** `"Why are you forbidden from entering the town?"` → **Henry:** *"Why are you forbidden from entering the town?"*
4. **Brother Basil:** *"Superior Bynyek discovered I took the monastery's silver to pay for the device. He cast me out into the dirt and forbade me to return without it."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Brother Basil:** *"Praise the Lord. You can find him in Kuttenberg, lingering by the Tarmark. It's just a short walk past the church from here."*
7. **HUD Objective:** `Get the purse from Alan of Old Kutna.`
8. **Journal Entry:** *"Brother Basil wants me to collect the purse Alan of Old Kutna owes him for some alchemical device. I can usually find the nobleman mingling in the town square."*
9. **Pick Choice:** `"I'm here for the purse you owe Brother Basil."` → **Henry:** *"I'm here for the purse you owe Brother Basil."*
10. **Alan of Old Kutna:** *"That sweaty little monk sold me a crude trick of gilded lead. I won't hand over a single penny until he admits aloud that he's a charlatan and a cheat."*
11. **Pick Choice:** `"You agreed to a price, didn't you? A lord's word should mean something, even to a simple monk."` → **Henry:** *"You agreed to a price, didn't you? A lord's word should mean something, even to a simple monk."*
12. **Alan of Old Kutna:** *"A tedious point, but fair. Take these few groschen, and tell the idiot to stay out of my sight."*
13. **Journal Entry:** *"I have the purse from Alan of Old Kutna. I should take it back to Brother Basil."*
14. **Opening Greeting (Brother Basil):** *"God be with you. Have you retrieved my purse from Alan of Old Kutna yet?"*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Brother Basil:** *"Oh, praise be! It's less than we agreed on, but better than nothing. I'll say a mass for your dead tomorrow morning when I have the altar."*
17. **Brother Basil:** *"Joseph took our silver chalice for his box. He's at the Certovka bathhouse, but I'm forbidden from town. Find out if he still has it, and I'll give you a bottle of the abbey's wine."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Brother Basil:** *"God bless you. You'll find him working at the Certovka bathhouse, right by the tavern. From here it's about half an hour's walk to the west."*
20. **Journal Entry:** *"I managed to talk Alan of Old Kutna into handing over the purse."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm here for the purse you owe Brother Basil."` → `"You agreed to a price, didn't you? A lord's word…"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why are you forbidden from entering the town?"` → `"I'll help you."` → `"I'm here for the purse you owe Brother Basil."` → `"You agreed to a price, didn't you? A lord's word…"` → `"Hand over the purse, or I'll drag you out here a…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why are you forbidden from entering the town?"` → `"I'll help you."` → `"I'm here for the purse you owe Brother Basil."` → `"Hand over the purse, or I'll drag you out here a…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 25 groschen)*: `"Is there anything I can help you with?"` → `"Why are you forbidden from entering the town?"` → `"I'll help you."` → `"I'm here for the purse you owe Brother Basil."` → `"Here is some silver for your trouble. Just give …"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"Why are you forbidden from entering the town?"` → `"I'll help you."` → `"I'm here for the purse you owe Brother Basil."` → `"I'll go tell the monk to confess he's a fraud, i…"` → `"Alan of Old Kutna wants you to confess you're a …"` → `"I'm here for the purse you owe Brother Basil."` → `"The monk confesses. He says he's a charlatan and…"` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why are you forbidden from entering the town?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 59d7bf630d5b
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 59d7bf630d5b --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 59d7bf630d5b --all-paths
```

