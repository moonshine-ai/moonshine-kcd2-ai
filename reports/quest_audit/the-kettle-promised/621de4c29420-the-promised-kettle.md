# The Promised Kettle (`621de4c29420`) — Score: **70.7 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Promised Kettle* (`the-kettle-promised`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `6` (`13/20` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The Promised Kettle is a grounded domestic dispute that successfully adapts two 14th-century Moravian/Bohemian archival records. The core "law versus conscience" dilemma—a dowry held hostage over domestic abuse—is well-executed, particularly through the period-authentic interactive resolution of brokering an oath by a saint. However, the quest currently suffers from a few narrative artifacts (a reference to an absent character's wishes, and a bribery reaction that undermines the moral stakes). Furthermore, the NPC bios contain modern Czech anachronisms and severe ungated spoilers.

**Player Experience:** Players will enjoy a classic KCD2 'hear both sides' scenario. What initially appears as a straightforward retrieval of stolen property turns into a morally loaded family dispute. The option to broker a solemn oath for the abusive farmer is highly satisfying and fits the 15th-century setting perfectly, though players who choose to bribe the mother-in-law might feel her sudden capitulation betrays her protective motives.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **18.4** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **70.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong central conflict and causality. However, the 'pay' branch response undercuts the moral stakes (she shouldn't sell out her daughter's safety so casually), and the 'persuade' branch references the daughter's wishes as if she were part of the quest. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Mostly clean turn-to-turn stitching, but John's annulment topic is ungated, leaking his darkest secret to a stranger prior to the quest. |
| **Voice & Journal Fluency** | **4 / 5** | Excellent use of 'By God's wounds' and dry Henry responses. Journals and giver-dead logs hit the tone perfectly, though Cecily's 'eases the insult' feels slightly off-voice for a protective mother. |
| **1403 Bohemia & Bible Fit** | **3 / 5** | The quest text is excellent, but the background bios contain 'Dum cp. 7' (1770s house numbering) and 'Obchodnicky statek' (modernized Czech), which strictly violate the 1403 texture. |
| **Fun, Stakes & Agency** | **4 / 5** | The law vs. conscience dilemma works incredibly well, and brokering an oath is a highly satisfying interactive resolution with real human stakes. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *The Promised Kettle*) | **`SYMPATHETIC`** | Removing the daughter from the active cast and converting the 9-year cow debt to a copper kettle are smart engine adaptations that preserve the core dilemma of a dowry withheld over domestic abuse. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Excellent integration of the two historical records. The nine-year delay (from the 1380 Lipňany summons) and the oath not to strike the wife (from the 1379 Beroun visitation) are woven seamlessly into the 1403 setting. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The bios contain anachronistic modern Czech house numbers ('Dum cp. 7'), modernized farm names ('Obchodnicky statek'), the use of internal engine names ('Pritoky' instead of 'Pschitoky'), an ungated major spoiler for John's annulment plans, and a mismatch between John's herdsman persona and his physical 12-hour woodwork routine.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | John (`kpri_man_33`) | herdsman | labourer (~144g): headwear: Work scarf | **`UPDATE_BIO`** | Has an ungated secret plan for an annulment that leaks before the quest starts. Uses a modern Czech farm name and the internal settlement ID 'Pritoky' instead of 'Pschitoky'. His physical 12-hour woodwork routine also clashes with his herdsman bio. |
| **target** | Cecily (`ksuc_woman_29`) | housekeeper | villager_or_trade (~64g): clothes: Work dress; headwear: Work headscarf | **`UPDATE_BIO`** | Uses highly anachronistic 18th-century conscription numbers ('Dum cp. 7') in her bio and self-account. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L05** (npc_bio) at `npc_cast[giver:John]` (npc_routine): John is written as a herdsman who drives sheep, but his assigned KCD2 physical routine is 12 hours of continuous woodwork. This clashes visibly if the player observes him.
  - **Option 1:** Recast John to a Pschitoky NPC with an actual pastoral or farming routine.
  - **Option 2:** Change John's daily routine in the engine to 'pastoral' or 'farming'.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L01** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.pay_yes` (npc_quest_lines.pay_yes): Cecily is holding the kettle to protect her daughter from physical abuse. Accepting a 10-groschen bribe by saying 'I suppose a few groschen eases the insult' undercuts the serious stakes and makes her look like she only cared about her own pride.
  - *Proposed Rewrite:* "You think a few coins can buy my silence while that brute beats my daughter? Fine, take the cursed thing. The silver will go to Else, but tell John he's a coward for sending you."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[John:annulment_plan].after_quest` (npc_knowledge[John:annulment_plan]): John's secret plan to annul his marriage is available as an ungated freeform topic before the quest even begins, spoiling his true motives and violating epistemic gating.
  - *Proposed Bio Update:* "621de4c29420"
- **[MAJOR] L03** (bible_period) `[fix:UPDATE_BIO]` at `npc_person[Cecily].self_account` (npc_person[Cecily].self_account): Cecily refers to her location as 'Dum cp. 7'. 'č.p.' (číslo popisné / conscription number) was introduced in 1770 and is highly anachronistic for 1403 Bohemia.
  - *Proposed Bio Update:* "I keep the house for the masters here in Suchdol, and I keep it properly. A housekeeper's work is measuring out flour and making sure the ledgers balance, not sitting about gossiping. The masters expect the work of three men for a single wage, so I have no time for idlers. I have been tending hearths long enough to know when a merchant is cheating me on oats. I look after my own, and I keep my promises, which is more than I can say for some farmers in Pschitoky."
- **[MINOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.persuade_yes` (npc_quest_lines.persuade_yes): Cecily says 'If Else wants the quarrel over, take the cursed thing.' This is a leftover from the source story where Else was actually present. Henry hasn't mentioned Else wanting the quarrel over, so this response comes out of nowhere.
  - *Proposed Rewrite:* "You might be right, youngster. Nine years is a long time to carry a bitter heart. Take the cursed thing, but tell him I'll be watching him."
- **[POLISH] L06** (bible_period) `[fix:UPDATE_BIO]` at `npc_person[John].self_account` (npc_person[John].self_account): John introduces himself using 'Obchodnicky statek', which is a modernized Czech term, and the internal engine spelling 'Pritoky' rather than the localized German exonym 'Pschitoky'.
  - *Proposed Bio Update:* "I'm John, master of the large farmstead here in Pschitoky. I run the herds and manage the fields, though it takes a hard hand to keep this household from falling apart. We breed good sheep, and I pay an honest wage when the coin is there. I took the headship from my father Leonard when his hands went stiff, and I have kept us fed through the levies. I have a wife, Else, though there's little enough to say about her."
- **[POLISH] L07** (bible_period) `[fix:UPDATE_BIO]` at `npc_person[Cecily].long_bio` (npc_person[Cecily].long_bio): Contains the modern Czech house numbering 'Dum cp. 7'.
  - *Proposed Bio Update:* "Cecily wakes in the dark at the master's house in Suchdol. She lights the kitchen hearth before the other servants stir, setting the heavy iron pots for the morning porridge. As a housekeeper for the institution, she oversees the stores, measures out the flour, and ensures the younger maids do not idle. She spends her midday scrubbing the wooden tables and checking the ledgers, trusting no one else to count the groschen and pennies properly. Her colleague Mabel helps with the mending, but Cecily prefers to manage the provisioning herself. By dusk, she is locking the pantry and checking the fires. She sleeps in a small alcove near the kitchen, keeping one ear open for thieves or lazy hired hands creeping about. The heaviest weight on her mind is a copper kettle she holds on her own hearth. Nine years ago, before Saint Michael's day, John the farmer married Else. Cecily promised the kettle to finish the dowry. Shortly after the wedding, Else came to her with a bruised cheek. Cecily kept the kettle and refused to send it to John, using it as a scolding whenever someone is foolish or clumsy. She is intensely proud of her clean hearth and her honest ledgers, viewing any mistake as a mark of bad character. She is secretly terrified that her brother Jarda is dead in Prague, though she will never admit it aloud. She also refuses to acknowledge that her stubborn grip on the copper kettle might cause Else more trouble than it prevents."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Cecily's `persuade_yes` refers to Else wanting the quarrel over, an unearned reference to an absent character. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same issue with the unearned reference to Else. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | The `pay_yes` line undermines the stakes by treating domestic abuse as a personal insult that can be eased with a 10-groschen bribe. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Same issue with the `pay_yes` line. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **PASS** | A highly satisfying resolution combining dialogue mechanics with period-authentic oath-swearing. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean refusal and journal fallback. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | John | `kpri_man_33` | Pritoky | `(2319.2, 1797.2, 131.0)` | `#player:SetWorldPos({x=2319.2, y=1797.2, z=131.0})` |
| **target** | Cecily | `ksuc_woman_29` | Suchdol | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (John):** *"By God's wounds, nine years since the wedding and that old woman still keeps what's mine!"*
2. **Pick Choice:** `"You sound angry enough to chew iron. Who kept what's yours?"` → **Henry:** *"You sound angry enough to chew iron. Who kept what's yours?"*
3. **John:** *"By God's wounds, my mother-in-law Cecily in Suchdol still keeps my dowry copper kettle! Fetch it back, and I'll give you twenty groschen and a slab of smoked bacon by the hearth."*
4. **Pick Choice:** `"Why did she keep it out of spite?"` → **Henry:** *"Why did she keep it out of spite?"*
5. **John:** *"I lost my temper once, nine years ago, and she never forgot it. Now she uses it as an excuse to steal my lawful property."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **John:** *"Good man. It's heavy copper with a dent in the side. She works in Suchdol, just down the road to the west. Look for her right by the tavern, near the army camp."*
8. **HUD Objective:** `Get John's copper kettle from Cecily.`
9. **Journal Entry:** *"John wants me to fetch a copper kettle from his mother-in-law Cecily in Suchdol. I should look for her by the tavern near the army camp."*
10. **Pick Choice:** `"I'm here about John's copper kettle."` → **Henry:** *"I'm here about John's copper kettle."*
11. **Cecily:** *"Lord above, I'll see it melt in the fire before I hand it to that brute. He strikes my poor Else, and now he wants her dowry too?"*
12. **Pick Choice:** `"It's been nine years. Isn't it time to let the anger go?"` → **Henry:** *"It's been nine years. Isn't it time to let the anger go?"*
13. **Cecily:** *"You might be right, youngster. If Else wants the quarrel over, take the cursed thing."*
14. **Journal Entry:** *"I have the copper kettle from Cecily. I should take it back to John."*
15. **Opening Greeting (John):** *"By God's wounds, I need to boil my oats! Did you pry my copper kettle away from Cecily yet?"*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **John:** *"About time! Set it by the hearth, lad. Here are your twenty groschen and smoked bacon, just as I promised."*
18. **Journal Entry:** *"I managed to talk Cecily into giving up the dowry kettle and carried it back to Pschitoky. John was satisfied and gave me a hot meal."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You sound angry enough to chew iron. Who kept wh…"` → `"I'll help you."` → `"I'm here about John's copper kettle."` → `"It's been nine years. Isn't it time to let the a…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You sound angry enough to chew iron. Who kept wh…"` → `"Why did she keep it out of spite?"` → `"I'll help you."` → `"I'm here about John's copper kettle."` → `"It's been nine years. Isn't it time to let the a…"` → `"I'm here about John's copper kettle."` → `"How about some silver for your trouble?"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You sound angry enough to chew iron. Who kept wh…"` → `"Why did she keep it out of spite?"` → `"I'll help you."` → `"I'm here about John's copper kettle."` → `"How about some silver for your trouble?"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"You sound angry enough to chew iron. Who kept wh…"` → `"Why did she keep it out of spite?"` → `"I'll help you."` → `"I'm here about John's copper kettle."` → `"What if I make John swear he won't strike her ag…"` → `"Cecily demands you swear by Saint Peter that you…"` → `"John swore by Saint Peter that he struck her unj…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You sound angry enough to chew iron. Who kept wh…"` → `"Why did she keep it out of spite?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 621de4c29420
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 621de4c29420 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 621de4c29420 --all-paths
```

