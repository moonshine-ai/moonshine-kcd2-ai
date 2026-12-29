# Worn Groschen (`275bb731e79a`) — Score: **66.8 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Worn Groschen* (`hallers-and-groschen`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `8` (`13/21` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest 'Worn Groschen' is a highly authentic and historically grounded adaptation of the Jihlava Oberhof rulings concerning debt, worn coin, and civic reputation. Voice, tone, and period texture—especially the references to the Kutná Hora mint assay and coin debasement—are excellent. However, a major narrative and logical blocker exists in the `beat_fought` branch, where Henry successfully completes the quest despite explicitly stating the target 'refused the purse,' leaving the massive debt unpaid and the quest item stranded in the player's inventory. There is also a minor epistemic slip in the minimal-exposition path regarding Geoffrey's title, and a database schedule gating error on his freeform chat.

**Player Experience:** The player encounters an embarrassed councillor whose worn coin was publicly refused by a proud merchant. The dialogue feels natural and rooted in the economic anxieties of 1403. The multiple resolution paths (persuade, pay the difference, threaten, beat) offer great agency. The implicit math behind the `pay` branch—where Henry pays 20 groschen to cover the exchange rate shortfall on a massive 660-groschen debt—is a brilliant subtle touch. If the player opts for a fistfight, however, the ending suddenly abandons the core premise of clearing the debt.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **21.7** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **66.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The `beat_fought` path completely breaks the quest's logic. Beating the merchant results in him 'refusing the purse', yet the quest succeeds, leaving the 11-threescore debt active and the physical purse stranded in Henry's inventory. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Generally strong, but in the minimal-exposition path, Henry magically knows Geoffrey is a 'Kuttenberg councillor' without Geoffrey ever introducing himself as such. |
| **Voice & Journal Fluency** | **5 / 5** | Flawless KCD voice. The dialogue is grounded, pragmatic, and entirely devoid of modernisms. Geoffrey's bluster and Kunz's stubbornness are perfectly captured. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Hits all the required marks: street-level politics, genuine economic stakes, landmark directions, and deep integration of 1403 Bohemian minting realities. |
| **Fun, Stakes & Agency** | **4 / 5** | A highly engaging 'civil dispute' quest with multiple satisfying ways to solve the problem, marred only by the logical failure in the brawl outcome. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Worn Groschen*) | **`SYMPATHETIC`** | Expertly adapts the source story of the sworn man pouring out mixed coin and the creditor's refusal. Moving the alley threat into dialogue and utilizing KCD's standard dispute mechanics captures the entire spirit of the Jihlava ruling. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Perfectly integrates the Jihlava Oberhof debt rulings (#6044, #6045, #6041) with the specific historical context of Wenceslaus IV's weakening Prague groschen and the Kuttenberg mint assay. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `deliver` of a custom "purse of mixed coin" item with the holder menu's persuade / threaten / pay; the pay branch is Henry's own groschen making up the difference. The alley is offscreen. The mint gossip is the merchant's card, not a fact the quest asserts.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Jihlava Oberhof rulings (#6044)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Bohemia / Moravia): A sworn man poured out mixed coins on a table to pay a debt, offering to cover any exchange loss, but the creditor insolently pushed the money away while cursing.
  - *Citation:* Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 167 [Record #6044]. — [Primary Edition](https://www.rbmonline.cz/portal/book/984?lpage=167) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/984/175.jpg)
  - *Primary Excerpt (trans.):* "that one had poured out money for the same demander on a table and wanted to pay him hallers and large pfennigs and also platen, and the sworn man said: whatever you lose on the exchange, I will return to you. That same money he pushed insolently away from..."
- **Jihlava Oberhof rulings (#6045)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Bohemia / Moravia): The man threatened a sworn man that once he steps down and becomes a commoner, he will demand his money so aggressively that the man will be shamed for the rest of his life.
  - *Citation:* Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 167 [Record #6045]. — [Primary Edition](https://www.rbmonline.cz/portal/book/984?lpage=167) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/984/175.jpg)
  - *Primary Excerpt (trans.):* "know that you have promised me and have not kept it for me; if I live to see the day that you become a commoner as I am now, I will demand payment from you in such a way that you must be ashamed of it as long as you ever live a day"
- **Jihlava Oberhof rulings (#6041)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Bohemia / Moravia): Offered payment in pennies, Rudel angrily pushes the money away and threatens the sworn man, saying that once the man is out of office, he will confront him in an alley.
  - *Citation:* Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 168 [Record #6041]. — [Primary Edition](https://www.rbmonline.cz/portal/book/984?lpage=168) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/984/176.jpg)
  - *Primary Excerpt (trans.):* "Mr. Rudel, take the pennies, and he is said to have violently pushed them away from him and is said to have spoken that he had not kept his word to him and threatened him before a sworn man and is said to have spoken: if you do not give me my money, when yo..."
- **Kutná Hora Mining, Minting & Parish Institutions in the Long 14th Century** (*Primary Period Work / Event*, 14th–early 15th c. · Kutná Hora & Sedlec Abbey): Documents the historical tensions around Wenceslaus IV's weakening Prague groschen, Italian Court coiners, Czech hewers vs. German foremen, and Sedlec Abbey's parish/burial monopoly.
  - *Citation:* Sociální studia, 'Město a společnost: Kutná Hora v dlouhém 14. století' (Masaryk University); Wenceslas II, Ius regale montanorum (c. 1300). — [Primary Edition](https://journals.muni.cz/socialni_studia/article/download/5542/4640)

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
            <h3>Jihlava Oberhof rulings (#6044)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Bohemia / Moravia</p>
          <p>A sworn man poured out mixed coins on a table to pay a debt, offering to cover any exchange loss, but the creditor insolently pushed the money away while cursing.</p>
          <blockquote class="source-quote">&ldquo;that one had poured out money for the same demander on a table and wanted to pay him hallers and large pfennigs and also platen, and the sworn man said: whatever you lose on the exchange, I will return to you. That same money he pushed insolently away from himself with forbidd...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 167 [Record #6044].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/984?lpage=167" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/984/175.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Jihlava Oberhof rulings (#6045)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Bohemia / Moravia</p>
          <p>The man threatened a sworn man that once he steps down and becomes a commoner, he will demand his money so aggressively that the man will be shamed for the rest of his life.</p>
          <blockquote class="source-quote">&ldquo;know that you have promised me and have not kept it for me; if I live to see the day that you become a commoner as I am now, I will demand payment from you in such a way that you must be ashamed of it as long as you ever live a day&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 167 [Record #6045].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/984?lpage=167" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/984/175.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Jihlava Oberhof rulings (#6041)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Bohemia / Moravia</p>
          <p>Offered payment in pennies, Rudel angrily pushes the money away and threatens the sworn man, saying that once the man is out of office, he will confront him in an alley.</p>
          <blockquote class="source-quote">&ldquo;Mr. Rudel, take the pennies, and he is said to have violently pushed them away from him and is said to have spoken that he had not kept his word to him and threatened him before a sworn man and is said to have spoken: if you do not give me my money, when you are a common man,...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 168 [Record #6041].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/984?lpage=168" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/984/176.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Kutná Hora Mining, Minting &amp; Parish Institutions in the Long 14th Century</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">14th–early 15th c. · Kutná Hora &amp; Sedlec Abbey</p>
          <p>Documents the historical tensions around Wenceslaus IV&#x27;s weakening Prague groschen, Italian Court coiners, Czech hewers vs. German foremen, and Sedlec Abbey&#x27;s parish/burial monopoly.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Sociální studia, &#x27;Město a společnost: Kutná Hora v dlouhém 14. století&#x27; (Masaryk University); Wenceslas II, Ius regale montanorum (c. 1300).</span>
            <span class="source-links"><a href="https://journals.muni.cz/socialni_studia/article/download/5542/4640" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Both NPCs fit their roles perfectly in terms of persona and background. However, Geoffrey's freeform knowledge about the inciting incident is improperly gated, and both NPCs suffer from severely corrupted/overlapping 24/7 daily schedules in data.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Geoffrey Chandler (`kkut_additive_man_12`) | townsman | burgher (~566g): headwear: Master huntsman's hat; weapons: Dagger (dagger) | **`UPDATE_BIO`** | His crucial `tavern_humiliation` knowledge topic is gated to `after_quest`, meaning he refuses to explain his core motivation if asked mid-quest. His `npc_routine` is also corrupted (sleeping 24/7 while talking 24/7). |
| **target** | Kunz Engel (`kkut_man_249`) | merchant | burgher (~655g): headwear: Coif, Round cap | **`PASS`** | Persona and dialogue are perfect. However, his `npc_routine` is completely broken (selling 24/7, sleeping 24/7, and running three distinct actions simultaneously from 06:00 to 08:00). |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L05** (npc_bio) at `npc_quest_lines.npc_routine` (Daily Schedule): Both Geoffrey Chandler and Kunz Engel have completely broken and overlapping daily schedules in their bios (e.g., selling 24/7 while sleeping 24/7, and Kunz running three distinct actions simultaneously from 06:00 to 08:00).
  - **Option 1:** Fix Geoffrey scheduling to sleep 22:00-06:00 and work 06:00-22:00 without overlaps.
  - **Option 2:** Fix Kunz Engel scheduling to sleep at Havirska and sell at Platnerska cleanly.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[BLOCKER] L01** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.fought` (fought): In the `beat_fought` path, Henry says Kunz 'refused the purse'. This fails the entire premise of the quest (clearing the debt) and would leave the physical purse item stuck in Henry's inventory. Yet the quest completes successfully.
  - *Proposed Rewrite:* "I beat some sense into him and shoved the purse into his hands. Your debt is paid, and he won't be insulting you again."
- **[MAJOR] L02** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.fought_reply` (fought_reply): Geoffrey's reaction in the `beat_fought` path accepts the failure to pay the debt, rewarding Henry just for stopping the insults. It needs to reflect that the debt was successfully cleared via force.
  - *Proposed Rewrite:* "You brawled with him? Christ almighty, I didn't ask for a public spectacle! But as long as he took the coin and the debt is clear, I suppose it's done. I'll open those doors for you as promised."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_12:tavern_humiliation].after_quest` (Geoffrey Chandler Bio): Geoffrey's freeform knowledge topic about his humiliation at the tavern (the inciting incident of the entire quest) is gated until 'after_quest'. He will mysteriously refuse to explain his core motivation if asked via chat before or during the quest.
- **[MINOR] L04** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` (offer): In the `canonical_minimal_expo` path, Geoffrey never mentions his title. However, in Henry's `persuade` prompt, Henry relies on the knowledge that Geoffrey is a 'Kuttenberg councillor'.
  - *Proposed Rewrite:* "I'm a Kuttenberg councillor, but I owe Kunz Engel silver, and the bastard publicly called my coin scrap and insulted my brother! Take this purse to his shop outside the upper market. Make him accept it, and I'll put in a good word for you with the bailiff."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Geoffrey Chandler"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Kunz Engel"]
    Target -- "persuade" --> TurnIn["Return to Geoffrey Chandler"]
    Target -- "threaten" --> TurnIn["Return to Geoffrey Chandler"]
    Target -- "pay" --> TurnIn["Return to Geoffrey Chandler"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows perfectly and hits all narrative beats. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Henry cites Geoffrey's status as a 'Kuttenberg councillor' during persuasion, despite Geoffrey not explicitly mentioning it in the minimal offer dialogue. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Correctly transitions to a secondary skill check. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Clean intimidation logic and handover. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **PASS** | Excellent economic logic; Henry covers the literal exchange rate shortfall. |
| `beat_fought` | Beat Target in Fistfight (`fought`) | `fought` | — | **BROKEN** | Henry states the target 'refused the purse', which logically fails the task's premise (settling the debt) and strands the item in inventory, yet the giver rewards him. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Very KCD reaction from the giver complaining about the corpse. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Geoffrey Chandler | `kkut_additive_man_12` | Kuttenberg | `(3155.6, 807.0, 54.9)` | `#player:SetWorldPos({x=3155.6, y=807.0, z=54.9})` |
| **target** | Kunz Engel | `kkut_man_249` | Kuttenberg | `(3297.6, 775.9, 47.5)` | `#player:SetWorldPos({x=3297.6, y=775.9, z=47.5})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Geoffrey Chandler):** *"Sakra, this is an outrage... You there, lad! Do you have a moment for a matter of town business?"*
2. **Pick Choice:** `"You look like a man with a weight on his mind. What's the trouble?"` → **Henry:** *"You look like a man with a weight on his mind. What's the trouble?"*
3. **Geoffrey Chandler:** *"I owe Kunz Engel silver, but he publicly called my coin scrap and insulted my brother! Take this purse to his shop outside the upper market. Make him accept it, and I'll put in a good word for you with the bailiff."*
4. **Pick Choice:** `"What did he say about your brother?"` → **Henry:** *"What did he say about your brother?"*
5. **Geoffrey Chandler:** *"He accused Hugh of lightening the small groschen at the mint! An absolute lie. Then he swore he'd corner me in an alley when my term ends."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Geoffrey Chandler:** *"Praise be, I knew I could count on a stout lad like you. You'll find his shop right by the smithy in the marketplace, just a short walk north-east of here."*
8. **HUD Objective:** `Make Kunz Engel accept the purse`
9. **Journal Entry:** *"Geoffrey Chandler wants Kunz Engel to take his worn coin. I should find the merchant at his shop outside the upper market."*
10. **Pick Choice:** `"Geoffrey Chandler sent me. He wants you to take this purse and call the debt clear."` → **Henry:** *"Geoffrey Chandler sent me. He wants you to take this purse and call the debt clear."*
11. **Kunz Engel:** *"That arrogant fool! His brother steals from the mint, and he tries to pass off copper-tinged groschen as good silver. I won't touch it."*
12. **Pick Choice:** `"He's a Kuttenberg councillor. If you keep publicly refusing his coin, he'll find a legal reason to close your shop."` → **Henry:** *"He's a Kuttenberg councillor. If you keep publicly refusing his coin, he'll find a legal reason to close your shop."*
13. **Kunz Engel:** *"Fine. Give me the scrap. But tell him I'll be watching his every move."*
14. **Opening Greeting (Geoffrey Chandler):** *"Has that stubborn fool Kunz Engel taken the purse yet? I won't have my family's name dragged through the mud for another day."*
15. **Pick Choice:** `"It's done. He took the purse and the debt is cleared."` → **Henry:** *"It's done. He took the purse and the debt is cleared."*
16. **Geoffrey Chandler:** *"You made him take it? Excellent work, lad. As promised, I'll put in a good word for you with the bailiff."*
17. **Journal Entry:** *"I convinced Kunz Engel that refusing a councillor's coin would only bring him trouble, so he accepted the purse. Chandler was pleased and promised his help."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like a man with a weight on his mind. W…"` → `"I'll help you."` → `"Geoffrey Chandler sent me. He wants you to take …"` → `"He's a Kuttenberg councillor. If you keep public…"` → `"It's done. He took the purse and the debt is cle…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like a man with a weight on his mind. W…"` → `"What did he say about your brother?"` → `"I'll help you."` → `"Geoffrey Chandler sent me. He wants you to take …"` → `"He's a Kuttenberg councillor. If you keep public…"` → `"Geoffrey Chandler sent me. He wants you to take …"` → `"Take the purse, or I'll beat you until you can't…"` → `"It's done. He took the purse and the debt is cle…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like a man with a weight on his mind. W…"` → `"What did he say about your brother?"` → `"I'll help you."` → `"Geoffrey Chandler sent me. He wants you to take …"` → `"Take the purse, or I'll beat you until you can't…"` → `"It's done. He took the purse and the debt is cle…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"You look like a man with a weight on his mind. W…"` → `"What did he say about your brother?"` → `"I'll help you."` → `"Geoffrey Chandler sent me. He wants you to take …"` → `"What if I throw in a purse of good silver for yo…"` → `"It's done. He took the purse and the debt is cle…"`
- **`beat_fought`** (Beat Target in Fistfight (`fought`)): `"You look like a man with a weight on his mind. W…"` → `"What did he say about your brother?"` → `"I'll help you."` → `"I knocked him down. He refused the purse, but I …"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like a man with a weight on his mind. W…"` → `"I'll help you."` → `"Kunz Engel is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like a man with a weight on his mind. W…"` → `"What did he say about your brother?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 275bb731e79a
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 275bb731e79a --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 275bb731e79a --all-paths
```

