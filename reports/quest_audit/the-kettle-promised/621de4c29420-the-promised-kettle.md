# The Promised Kettle (`621de4c29420`) — Score: **63.3 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Promised Kettle* (`the-kettle-promised`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `6` (`13/19` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The Promised Kettle is a conceptually brilliant side quest that seamlessly fuses two distinct 14th-century historical records into a deeply engaging 'law vs. conscience' dilemma. However, its execution suffers from a major epistemic leak where Henry divines the un-met daughter's exact wishes, likely a hangover from an earlier draft that included her as a third NPC. Paired with a conversational stitching error on the brokered return path, the quest requires a minor dialogue rewrite to achieve gold-standard quality.

**Player Experience:** Players are drawn in by a simple retrieval task that immediately complicates into a thorny domestic dispute. The off-screen presence of the abused wife casts a shadow over the abusive farmer's lawful claim to his dowry. The options to pay off the mother-in-law, coerce the farmer into a formal oath, or persuade the mother by appealing to the wife's safety provide excellent player agency and a satisfying, historically grounded resolution.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **14.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.3** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **63.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong domestic stakes and compelling causal links. The only flaw is the phantom presence of Else's inner thoughts in the persuade branch, which breaks logic since she cannot be met. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Major epistemic breach: Henry persuades Cecily by citing exactly what Else wants ('Else just wants peace in the family'), despite never speaking to Else. Additionally, the brokered path forces Henry and Cecily to repeat their exact initial greeting and shock verbatim upon his return. |
| **Voice & Journal Fluency** | **4 / 5** | Excellent use of class-appropriate profanity ('By God's wounds', 'Lord above') and literal, practical dialogue options from Henry. The logs are appropriately dry. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Perfect application of the 'Saint Peter' oath and offscreen hospitality rewards (a meal and fire instead of groschen). Only minor spelling (Pritoky) and distance unit slips mar it. |
| **Fun, Stakes & Agency** | **5 / 5** | A quintessential KCD2 quest structure: hear both sides, navigate a lesser-evil dilemma, and choose between mechanical solutions (pay, persuade, broker) that all have satisfying, distinct narrative flavors. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *The Promised Kettle*) | **`SYMPATHETIC`** | The quest merges two historical records (Jessco's 9-year overdue cow dowry and Marziko's oath not to beat his wife) into a single, cohesive narrative. Dropping the daughter from the cast for engine feasibility is a sympathetic adaptation, provided the dialogue is adjusted to match. |
| **Primary Historical Grounding** (`2` linked sources) | **`MINOR_SLIP`** | The legal and social customs (dowry property rights vs. the formal oath to cease abuse) are extremely well-grounded in the provided primary sources. The only minor slip is the anachronistic 'half hour's walk' time-distance measurement. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): `retrieve` of the copper kettle item from the mother-in-law; three talkable souls. "At the washing" is a real routine slot (`launder`) in many villages, but check the cast's `npc_routine` before the offer names it. The violence is spoken about and disputed, never shown, and the quest does not decide who is telling the truth.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Moravian summonses 1374–1411 (#4912)** (*Direct Bohemian Archival Record*, 1380 · Lipňany (Lipnan)): Jessco claims that Jana promised to give him and his wife a cow, and nine years have passed without her fulfilling the promise.
  - *Citation:* Brandl, Vincencz, Libri citationum et sententiarum, seu, Knihy půhonné a nálezové. Tomus I (1872), p. 87 [Record #4912]. — [Primary Edition](https://www.rbmonline.cz/portal/book/803?lpage=87) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/803/96.jpg)
  - *Primary Excerpt (trans.):* "to the same and to his wife he had promised to give a cow and of this promise nine years have passed"
- **Visitation 1379–82 (#441)** (*Direct Bohemian Archival Record*, 1379 · Beroun (Verona)): The parish priest reports that a townsman named Marziko beat his wife so severely that she was given the last rites, and he recently beat her again and threw her out of the house. Marziko later swore an oath not to beat her without cause.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 135 [Record #441]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=135) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/137.jpg)
  - *Primary Excerpt (trans.):* "Marziko, citizen of the said city, beat his legitimate wife one time so greatly that she, scarcely half-alive, was provided with the sacraments, and now newly he has repelled and removed her from himself with beatings."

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
            <h3>Moravian summonses 1374–1411 (#4912)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1380 · Lipňany (Lipnan)</p>
          <p>Jessco claims that Jana promised to give him and his wife a cow, and nine years have passed without her fulfilling the promise.</p>
          <blockquote class="source-quote">&ldquo;to the same and to his wife he had promised to give a cow and of this promise nine years have passed&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Brandl, Vincencz, Libri citationum et sententiarum, seu, Knihy půhonné a nálezové. Tomus I (1872), p. 87 [Record #4912].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/803?lpage=87" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/803/96.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#441)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1379 · Beroun (Verona)</p>
          <p>The parish priest reports that a townsman named Marziko beat his wife so severely that she was given the last rites, and he recently beat her again and threw her out of the house. Marziko later swore an oath not to beat her without cause.</p>
          <blockquote class="source-quote">&ldquo;Marziko, citizen of the said city, beat his legitimate wife one time so greatly that she, scarcely half-alive, was provided with the sacraments, and now newly he has repelled and removed her from himself with beatings.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 135 [Record #441].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=135" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/137.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L03** (voice_fluency) at `npc_quest_lines.open` ([P5.16]-[P5.17]): When Henry returns to Cecily after getting John's oath, he uses the generic 'open' prompt and Cecily repeats her shocked 'refuse' line verbatim, treating him like he never left.
  - **Option 1:** Add a condition to bypass the `refuse` line if the quest state is currently 'brokering_oath', jumping Henry straight to the `brokered` prompt.
  - **Option 2:** Add a dedicated `open_return` node for Henry returning to the target after speaking to the giver.
  - **Option 3:** Rewrite the `brokered` line to acknowledge the repetition (e.g., 'I know you said you'd melt it, but John swore...').

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] L01** (epistemic) at `npc_quest_lines.persuade` ([P1.11]): Henry states 'Else just wants peace in the family', but Else is not a talkable NPC in this quest and Henry has never met her. He cannot know this.
  - *Proposed Rewrite:* "If you keep his lawful property, he might just take his anger out on Else."
- **[MAJOR] L02** (epistemic) at `npc_quest_lines.persuade_yes` ([P1.12]): Cecily's response relies on Henry's phantom knowledge of Else's wishes ('If Else wants the quarrel over...').
  - *Proposed Rewrite:* "Lord, you might be right... I don't want to bring him down on her again. Take the cursed thing."
- **[MINOR] M03** (bible_period) at `npc_quest_text.description` (M03): Inconsistent Czech spelling `Pritoky`; KCD2 English exonym in `bible.md` §8 is `Pschitoky`. — Inconsistent Czech spelling 'Pritoky'; KCD2 standard is 'Pschitoky'.
  - *Current:* "John, a farmer in Pritoky, wants his dowry copper kettle back from his mother-in-law Cecily in Suchdol. He claims it is his lawful property, but I'll see what I can do."
  - *Proposed Rewrite:* "John, a farmer in Pschitoky, wants his dowry copper kettle back from his mother-in-law Cecily in Suchdol. He claims it is his lawful property, but I'll see what I can do."
- **[MINOR] M04** (bible_period) at `npc_quest_lines.agreed` (M04): Matched `hour's walk`: Time-based walking distance (`an hour's walk`); `bible.md` §3.2 & §8 require directions by landmark and road. — Uses modern time-based distance measurement ('half hour's walk') instead of landmark directions.
  - *Current:* "Good man. It's heavy copper with a dent in the side. She works in Suchdol, just a half hour's walk to the west. Look for her right by the tavern, near the army camp."
  - *Proposed Rewrite:* "Good man. It's heavy copper with a dent in the side. She works in Suchdol, just head west along the path. Look for her right by the tavern, near the army camp."
- **[MINOR] M05** (bible_period) at `npc_quest_lines.log_completed_persuaded` (M05): Inconsistent Czech spelling `Pritoky`; KCD2 English exonym in `bible.md` §8 is `Pschitoky`. — Inconsistent Czech spelling 'Pritoky'; KCD2 standard is 'Pschitoky'.
  - *Current:* "I managed to talk Cecily into giving up the dowry kettle and carried it back to Pritoky. John was satisfied and gave me a hot meal."
  - *Proposed Rewrite:* "I managed to talk Cecily into giving up the dowry kettle and carried it back to Pschitoky. John was satisfied and gave me a hot meal."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Missing walk-up greet_offer sequence; giver stays silent before the choice menu.
  - *Proposed Rewrite:* "You look like a lad who gets around. Got time to do a man a favour?"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback opener instead of reacting to the giver's state.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You're waving your arms about. What's the matter?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to John"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Cecily"]
    Target -- "persuade" --> TurnIn["Return to John"]
    Target -- "pay" --> TurnIn["Return to John"]
    Target -- "broker" --> Apology["John: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Features the epistemic leak where Henry knows Else's wishes without having met her. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Epistemic leak regarding Else's wishes. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Clean fallback logic, though the initial persuade attempt still contains the epistemic leak. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Clean execution. Paying the bribe perfectly skirts the moral debate. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Stitching breaks when Henry returns with the oath; Cecily repeats her initial shocked refusal verbatim. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean and well-voiced. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | John | `kpri_man_33` | Pritoky | `(2319.2, 1797.2, 131.0)` | `#player:SetWorldPos({x=2319.2, y=1797.2, z=131.0})` |
| **target** | Cecily | `ksuc_woman_29` | Suchdol | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **John:** *"By God's wounds, my mother-in-law Cecily in Suchdol owes me a dowry copper kettle. I need it to boil oats, but she kept it. Fetch it, and you'll get a hot meal and a place by the fire."*
3. **Pick Choice:** `"Why did she keep it out of spite?"` → **Henry:** *"Why did she keep it out of spite?"*
4. **John:** *"I lost my temper once, nine years ago, and she never forgot it. Now she uses it as an excuse to steal my lawful property."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **John:** *"Good man. It's heavy copper with a dent in the side. She works in Suchdol, just a half hour's walk to the west. Look for her right by the tavern, near the army camp."*
7. **HUD Objective:** `Get John's copper kettle from Cecily.`
8. **Journal Entry:** *"John wants me to fetch a copper kettle from his mother-in-law Cecily in Suchdol. I should look for her by the tavern near the army camp."*
9. **Pick Choice:** `"I'm here about John's copper kettle."` → **Henry:** *"I'm here about John's copper kettle."*
10. **Cecily:** *"Lord above, I'll see it melt in the fire before I hand it to that brute. He strikes my poor Else, and now he wants her dowry too?"*
11. **Pick Choice:** `"Else just wants peace in the family. Let it go."` → **Henry:** *"Else just wants peace in the family. Let it go."*
12. **Cecily:** *"You might be right, youngster. If Else wants the quarrel over, take the cursed thing."*
13. **Journal Entry:** *"I have the copper kettle from Cecily. I should take it back to John."*
14. **Opening Greeting (John):** *"By God's wounds, I need to boil my oats! Did you pry my copper kettle away from Cecily yet?"*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **John:** *"About time. Set it by the hearth, lad. Sit down and you'll get your hot meal and a place by the fire, as I promised."*
17. **Journal Entry:** *"I managed to talk Cecily into giving up the dowry kettle and carried it back to Pritoky. John was satisfied and gave me a hot meal."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm here about John's copper kettle."` → `"Else just wants peace in the family. Let it go."` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why did she keep it out of spite?"` → `"I'll help you."` → `"I'm here about John's copper kettle."` → `"Else just wants peace in the family. Let it go."` → `"How about some silver for your trouble?"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why did she keep it out of spite?"` → `"I'll help you."` → `"I'm here about John's copper kettle."` → `"How about some silver for your trouble?"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"Why did she keep it out of spite?"` → `"I'll help you."` → `"I'm here about John's copper kettle."` → `"What if I make John swear he won't strike her ag…"` → `"Cecily demands you swear by Saint Peter that you…"` → `"I'm here about John's copper kettle."` → `"John swore by Saint Peter that he struck her unj…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why did she keep it out of spite?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 621de4c29420
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 621de4c29420 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 621de4c29420 --all-paths
```

