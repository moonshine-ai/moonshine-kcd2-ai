# Fools and their Money (`59d7bf630d5b`) — Score: **51.7 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fools and their Money* (`philosopher-s-stone`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`14/25` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest effectively adapts the first half of the 'Fools and their Money' source story into a grounded, multi-branch retrieval errand. The alchemical fraud premise is historically authentic and the dialogue has strong class texture. However, the script completely forgets to execute the critical 'hand back the hoax device in words' mandate from the writer brief, which leaves the chained follow-up quest (where Henry trades the device) nonsensical. There is also an ungated NPC opinion that leaks the plot twist of the next quest, and an immersion-breaking hallucinated location name ('Tarmark').

**Player Experience:** Players will enjoy dealing with an arrogant nobleman who demands a public humiliation before paying up. The options to persuade, threaten, or broker a confession provide solid agency. The 'monk duped by an alchemist' setup feels very much like a classic 1403 Bohemia street tale. A few missing lines at hand-in will confuse players who immediately start the chained quest, as they are never told they actually retrieved the wooden box alongside the purse.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.6** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **51.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The plot causality stumbles at the finish line because Henry never retrieves the wooden box in dialogue, breaking the mandatory bridge into the follow-up quest where he must use the box as leverage. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Basil's freeform 'Tobias' opinion leaks the next quest's secret. Furthermore, the hand-in journals state Henry should take the purse back, omitting the box entirely. |
| **Voice & Journal Fluency** | **4 / 5** | Alan's cold, drawling insults and Basil's desperate whisperings read very well. The transition from the 'thanks' node to the chained 'offer' is slightly abrupt and requires a smoother pivot. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | The social and ecclesiastical dynamics are excellent, but Basil directs Henry to 'the Tarmark', a hallucinated/non-canonical landmark name for the town square. |
| **Fun, Stakes & Agency** | **4 / 5** | The 'broker' path, where Henry effectively acts as a messenger of humiliation, is a delightfully petty and very KCD resolution to a low-stakes dispute. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fools and their Money*) | **`SYMPATHETIC`** | The quest accurately preserves the initial conflict of the original 'stories.md' arc. Relying on an engine 'purse' token and offloading the wooden hoax box to spoken dialogue (per the brief) is a smart, sympathetic way to bypass inventory bloat, provided the text actually mentions it. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The narrative perfectly aligns with the historical realities outlined in Pope John XXII's 1317 decretal 'Spondent quas non exhibent', authentically portraying the late-medieval plague of fake alchemical transmutations preying on clerics. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The physical bodies and daily routines match the quest roles perfectly. However, Brother Basil has an ungated freeform opinion about the merchant Tobias that leaks the entire plot twist of the chained follow-up quest before it even begins.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Brother Basil (`ksed_man_2`) | monk | clergy (~315g): headwear: Cleric's hood | **`UPDATE_BIO`** | His ungated opinion about 'Tobias' reveals that Tobias bought the chalice from the apothecary, which he should not know yet (his next quest offer specifically asks Henry to find out if the apothecary still has it). |
| **target** | Alan of Old Kutna (`kkut_extras_man_149`) | nobleman | noble (~793g): clothes: Fitted coat; headwear: Courtier's hat, Hemmed hood; weapons: Common longsword (longsword) | **`PASS`** | Noble attire and loitering routines around the Italian Court area fit his wealthy, bored persona seamlessly. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`9` issues)

- **[BLOCKER] L01** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.persuade_yes` (npc_quest_lines.persuade_yes): The writer brief mandates that the 'device itself is spoken of and handed back in words', which is structurally required for the chained quest. Alan never hands back the box in any of his success lines.
  - *Proposed Rewrite:* "A tedious point, but fair. Take these few groschen, and you can take his wretched box too. Tell the idiot to stay out of my sight."
- **[BLOCKER] L02** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.threaten_yes` (npc_quest_lines.threaten_yes): Alan's threaten success line fails to mention handing back the wooden box in words.
  - *Proposed Rewrite:* "Have you lost your mind? Ugh, take the wretched coin and his stupid box before you soil my clothes."
- **[BLOCKER] L03** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.brokered_yes` (npc_quest_lines.brokered_yes): Alan's brokered success line fails to mention handing back the wooden box in words.
  - *Proposed Rewrite:* "Ha! His humiliation is worth a few groschen. Take the coin, and his worthless box, and tell him to stay out of my sight."
- **[MAJOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_handed` (npc_quest_lines.log_handed): Henry's journal only mentions retrieving the purse, failing to acknowledge that he also retrieved the hoax device in words.
  - *Proposed Rewrite:* "I have the purse and the wooden box from Alan of Old Kutna. I should take them back to Brother Basil."
- **[MAJOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[ksed_man_2->Tobias].text` (npc_opinion[ksed_man_2->Tobias].text): Basil's ungated opinion about Tobias leaks the plot twist of the subsequent quest (that Tobias bought the chalice from the apothecary), contradicting Basil's own lack of knowledge at this point in the timeline.
  - *Proposed Bio Update:* "I know nothing of this merchant. I am a penitent monk, forbidden from entering Kuttenberg or dealing with town traders."
- **[MINOR] L06** (bible_period) `[fix:QUEST_TEXT]` at `npc_quest_lines.agreed` (npc_quest_lines.agreed): The phrase 'lingering by the Tarmark' uses a hallucinated out-of-universe landmark name.
  - *Proposed Rewrite:* "Praise the Lord. You can find him in Kuttenberg, lingering in the town square. It's just a short walk past the church from here."
- **[POLISH] L07** (voice_fluency) `[fix:QUEST_TEXT]` at `32ae2d3192e8:npc_quest_text.offer` (32ae2d3192e8:npc_quest_text.offer): The chained offer jumps abruptly from thanking Henry to stating 'Joseph took our silver chalice', requiring a connective phrase.
  - *Proposed Rewrite:* "Now I must recover what I stole. Joseph took our silver chalice for his box. He's at the Certovka bathhouse, but I'm forbidden from town. Find out if he still has it, and I'll give you a bottle of the abbey's wine."
- **[POLISH] L08** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` (npc_quest_text.offer): Contains an exclamation mark, which is slightly too excitable/modern for the standard KCD2 journal/offer tone.
  - *Proposed Rewrite:* "A nobleman, Alan of Old Kutna, bought my gold-making device. When he realised it was a hoax, he kept the box as a joke and refused to pay the purse we agreed on. I need that coin to recover what I lost. Fetch it, and I'll pray for your dead."
- **[POLISH] L09** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.broker_reply` (npc_quest_lines.broker_reply): Alan says 'and the purse is his' when speaking to Henry about the monk, which is slightly clunky since he is handing it to Henry.
  - *Proposed Rewrite:* "Tell him to admit it, and I'll hand over the purse."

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
    Target -- "broker" --> Apology["Brother Basil: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Missing the 'box hand-back' text in Alan's success line and Henry's journal. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Missing the 'box hand-back' text. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Missing the 'box hand-back' text in the threaten resolution. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Missing the 'box hand-back' text. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Missing the 'box hand-back' text. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Cleanly exits with a natural shrug. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Brother Basil | `ksed_man_2` | Sedletz | `(3883.1, 746.8, 28.5)` | `#player:SetWorldPos({x=3883.1, y=746.8, z=28.5})` |
| **target** | Alan of Old Kutna | `kkut_extras_man_149` | Kuttenberg | `(3037.5, 760.5, 56.5)` | `#player:SetWorldPos({x=3037.5, y=760.5, z=56.5})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Brother Basil):** *"God be with you, stranger. Could you spare a moment for a wretched brother?"*
2. **Pick Choice:** `"You look like you're in a bad way, Brother. Is there something I can do?"` → **Henry:** *"You look like you're in a bad way, Brother. Is there something I can do?"*
3. **Brother Basil:** *"A nobleman, Alan of Old Kutna, bought my gold-making device. When he realised it was a hoax, he kept the box as a joke and refused to pay the purse we agreed on! I need that coin to recover what I lost. Fetch it, and I'll pray for your dead."*
4. **Pick Choice:** `"Why are you forbidden from entering the town?"` → **Henry:** *"Why are you forbidden from entering the town?"*
5. **Brother Basil:** *"Superior Bynyek discovered I took the monastery's silver to pay for the device. He cast me out into the dirt and forbade me to return without it."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Brother Basil:** *"Praise the Lord. You can find him in Kuttenberg, lingering by the Tarmark. It's just a short walk past the church from here."*
8. **HUD Objective:** `Get the purse from Alan of Old Kutna.`
9. **Journal Entry:** *"Brother Basil wants me to collect the purse Alan of Old Kutna owes him for some alchemical device. I can usually find the nobleman mingling in the town square."*
10. **Pick Choice:** `"I'm here for the purse you owe Brother Basil."` → **Henry:** *"I'm here for the purse you owe Brother Basil."*
11. **Alan of Old Kutna:** *"That sweaty little monk sold me a crude trick of gilded lead. I won't hand over a single penny until he admits aloud that he's a charlatan and a cheat."*
12. **Pick Choice:** `"You agreed to a price, didn't you? A lord's word should mean something, even to a simple monk."` → **Henry:** *"You agreed to a price, didn't you? A lord's word should mean something, even to a simple monk."*
13. **Alan of Old Kutna:** *"A tedious point, but fair. Take these few groschen, and tell the idiot to stay out of my sight."*
14. **Journal Entry:** *"I have the purse from Alan of Old Kutna. I should take it back to Brother Basil."*
15. **Opening Greeting (Brother Basil):** *"God be with you. Have you retrieved my purse from Alan of Old Kutna yet?"*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Brother Basil:** *"Oh, praise be! It's less than we agreed on, but better than nothing. I cannot approach the altar, but I will kneel in the dirt and pray the Office of the Dead for your family tonight."*
18. **Brother Basil:** *"Joseph took our silver chalice for his box. He's at the Certovka bathhouse, but I'm forbidden from town. Find out if he still has it, and I'll give you a bottle of the abbey's wine."*
19. **Pick Choice:** `"I'll go to the bathhouse and ask him."` → **Henry:** *"I'll go to the bathhouse and ask him."*
20. **Brother Basil:** *"God bless you. You'll find him working at the Certovka bathhouse, right by the tavern. Just follow the road west."*
21. **Journal Entry:** *"I managed to talk Alan of Old Kutna into handing over the purse."*
22. **HUD Objective:** `[Chained Follow-Up Quest `32ae2d3192e8` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're in a bad way, Brother. Is t…"` → `"I'll help you."` → `"I'm here for the purse you owe Brother Basil."` → `"You agreed to a price, didn't you? A lord's word…"` → `"I have what you asked for."` → `"I'll go to the bathhouse and ask him."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're in a bad way, Brother. Is t…"` → `"Why are you forbidden from entering the town?"` → `"I'll help you."` → `"I'm here for the purse you owe Brother Basil."` → `"You agreed to a price, didn't you? A lord's word…"` → `"I'm here for the purse you owe Brother Basil."` → `"Hand over the purse, or I'll drag you out here a…"` → `"I have what you asked for."` → `"I'll go to the bathhouse and ask him."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're in a bad way, Brother. Is t…"` → `"Why are you forbidden from entering the town?"` → `"I'll help you."` → `"I'm here for the purse you owe Brother Basil."` → `"Hand over the purse, or I'll drag you out here a…"` → `"I have what you asked for."` → `"I'll go to the bathhouse and ask him."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"You look like you're in a bad way, Brother. Is t…"` → `"Why are you forbidden from entering the town?"` → `"I'll help you."` → `"I'm here for the purse you owe Brother Basil."` → `"I'll go tell the monk to confess he's a fraud, i…"` → `"Alan of Old Kutna wants you to confess you're a …"` → `"The monk confesses. He says he's a charlatan and…"` → `"I have what you asked for."` → `"I'll go to the bathhouse and ask him."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're in a bad way, Brother. Is t…"` → `"Why are you forbidden from entering the town?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 59d7bf630d5b
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 59d7bf630d5b --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 59d7bf630d5b --all-paths
```

