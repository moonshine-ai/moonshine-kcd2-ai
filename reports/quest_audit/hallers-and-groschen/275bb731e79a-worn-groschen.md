# Worn Groschen (`275bb731e79a`) — Score: **90.7 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Worn Groschen* (`hallers-and-groschen`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `7` (`12/20` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest is a strong, highly authentic adaptation of historical Jihlava Oberhof rulings concerning a sworn councillor trying to force payment with worn coin. Epistemic hygiene is completely clean across all paths, with information revealed organically without journal leaks. The mechanical mapping of a `beat` errand to a debt dispute works flawlessly. Minor polish is needed on dialogue to replace some slightly modern bureaucratic phrasing ('legal reason to close your shop') with more earthy, period-accurate idioms.

**Player Experience:** Players encounter an angry Kuttenberg councillor whose pride was wounded at a tavern, and are tasked with enforcing his debt repayment in dubious coin. Confronting the merchant reveals the councillor's brother works at the mint, giving Henry a choice to bully the merchant on behalf of the corrupt official, or pay the difference out of pocket to resolve the feud quietly. It is a nicely grounded, low-stakes urban dispute that perfectly captures the socio-legal flavor of 1403 Bohemia.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **90.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Plot logic is sound. Using the `beat` structure (persuade/threaten/pay constraints) for forcing acceptance of a sub-par payment is an excellent, inventive reuse of standard mechanics. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Flawless. In the minimal exposition path, Kunz brings up the mint naturally, and Henry leverages the councillor status he already knows. No journal bleed. |
| **Voice & Journal Fluency** | **4 / 5** | Generally strong, but with slight modernisms in the legal threats ('find a legal reason to close your shop') and some generic coercive barks. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Superb historical texture, bringing the realities of guild politics, weakening currency, and civic term limits directly into the dialogue. |
| **Fun, Stakes & Agency** | **5 / 5** | A compelling 'law vs. conscience' setup. The councillor is legally untouchable but morally passing bad coin; the merchant is sympathetic but aggressively stubborn. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Worn Groschen*) | **`SYMPATHETIC`** | Accurately and cleanly adapts the `hallers-and-groschen` brief into the `beat` structural template. The core confrontation over worn small groschen and the threat to confront the official once his term expires are seamlessly integrated. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Perfectly maps to the Jihlava Oberhof rulings (#6044, #6045, #6041) regarding sworn men, worn coin, and the socio-legal shield of civic office. |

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

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MINOR] L04** (voice_fluency) at `npc_quest_lines.persuade` (P1.11): The phrase 'find a legal reason to close your shop' sounds like modern bureaucracy; a medieval town official would just find an excuse to shut the stall.
  - *Proposed Rewrite:* "He's a sworn councillor. If you keep insulting his family, he'll find a way to shut your stall for good."
- **[POLISH] L03** (voice_fluency) at `npc_quest_text.offer` (P1.02): Lacks the visceral anger of the tavern incident and sounds more like a reported summary than a man airing a fresh grievance.
  - *Proposed Rewrite:* "I owe Kunz Engel silver, but the bastard threw my purse back at me in the tavern! Called my coin scrap and insulted my brother for the whole room to hear. Take this purse to his shop outside the upper market. Make him take it, and I'll put in a good word for you with the bailiff."
- **[POLISH] L05** (bible_period) at `npc_quest_lines.more_reply` (P1.04): The threat from the primary source specifically hinged on the councillor becoming a 'common man' again; exposing this phrase enhances the strict period legality at play.
  - *Proposed Rewrite:* "He accused Hugh of lightening the small groschen at the mint! A bloody lie. Then he swore he'd corner me in an alley when my term on the council ends and I'm a common man again."
- **[POLISH] L06** (narrative_sense) at `npc_quest_lines.pay` (P5.11): The phrase 'throw in a purse of good silver' awkwardly implies Henry is giving Kunz an entire second full purse of silver, rather than just covering the loss of exchange value.
  - *Proposed Rewrite:* "What if I make up the difference with my own good silver?"
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty string, depriving the scene of a hook where Chandler should be noticeably fuming.
  - *Proposed Rewrite:* "Sakra, the nerve of the man! Throws my money back at me..."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback opener instead of Henry reacting functionally to Chandler's obvious foul mood.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're ready to break someone's neck."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows logically with full context. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Clean. Kunz raises the mint issue organically, and Henry negotiates relying only on the 'councillor' status he already knows without breaking continuity. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Threat escalation from a failed persuasion works naturally. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | A blunt, direct resolution appropriate for a mercenary playthrough. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **PASS** | Paying out of pocket to smooth over the exchange loss makes perfect sense and provides a clean mechanical bypass. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Chandler's panicked reaction sharply reflects his fear of public scandal. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard refusal and closure. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Geoffrey Chandler | `kkut_additive_man_12` | Kuttenberg | `(3155.6, 807.0, 54.9)` | `#player:SetWorldPos({x=3155.6, y=807.0, z=54.9})` |
| **target** | Kunz Engel | `kkut_man_249` | Kuttenberg | `(3297.6, 775.9, 47.5)` | `#player:SetWorldPos({x=3297.6, y=775.9, z=47.5})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Geoffrey Chandler:** *"I owe Kunz Engel silver, but he publicly called my coin scrap and insulted my brother! Take this purse to his shop outside the upper market. Make him accept it, and I'll put in a good word for you with the bailiff."*
3. **Pick Choice:** `"What did he say about your brother?"` → **Henry:** *"What did he say about your brother?"*
4. **Geoffrey Chandler:** *"He accused Hugh of lightening the small groschen at the mint! An absolute lie. Then he swore he'd corner me in an alley when my term ends."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Geoffrey Chandler:** *"Praise be, I knew I could count on a stout lad like you. You'll find his shop right by the smithy in the marketplace, just a short walk north-east of here."*
7. **HUD Objective:** `Make Kunz Engel accept the purse`
8. **Journal Entry:** *"Geoffrey Chandler wants Kunz Engel to take his worn coin. I should find the merchant at his shop outside the upper market."*
9. **Pick Choice:** `"Geoffrey Chandler sent me. He wants you to take this purse and call the debt clear."` → **Henry:** *"Geoffrey Chandler sent me. He wants you to take this purse and call the debt clear."*
10. **Kunz Engel:** *"That arrogant fool! His brother steals from the mint, and he tries to pass off copper-tinged groschen as good silver. I won't touch it."*
11. **Pick Choice:** `"He's a councillor. If you keep insulting his family, he'll find a legal reason to close your shop."` → **Henry:** *"He's a councillor. If you keep insulting his family, he'll find a legal reason to close your shop."*
12. **Kunz Engel:** *"Fine. Give me the scrap. But tell him I'll be watching his every move."*
13. **Opening Greeting (Geoffrey Chandler):** *"Has that stubborn fool Kunz Engel taken the purse yet? I won't have my family's name dragged through the mud for another day."*
14. **Pick Choice:** `"It's done. He took the purse and the debt is cleared."` → **Henry:** *"It's done. He took the purse and the debt is cleared."*
15. **Geoffrey Chandler:** *"You made him take it? Excellent work, lad. As promised, I'll put in a good word for you with the bailiff."*
16. **Journal Entry:** *"I convinced Kunz Engel that refusing a councillor's coin would only bring him trouble, so he accepted the purse. Chandler was pleased and promised his help."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Geoffrey Chandler sent me. He wants you to take …"` → `"He's a councillor. If you keep insulting his fam…"` → `"It's done. He took the purse and the debt is cle…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"What did he say about your brother?"` → `"I'll help you."` → `"Geoffrey Chandler sent me. He wants you to take …"` → `"He's a councillor. If you keep insulting his fam…"` → `"Take the purse, or I'll beat you until you can't…"` → `"It's done. He took the purse and the debt is cle…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"What did he say about your brother?"` → `"I'll help you."` → `"Geoffrey Chandler sent me. He wants you to take …"` → `"Take the purse, or I'll beat you until you can't…"` → `"It's done. He took the purse and the debt is cle…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"Is there anything I can help you with?"` → `"What did he say about your brother?"` → `"I'll help you."` → `"Geoffrey Chandler sent me. He wants you to take …"` → `"What if I throw in a purse of good silver for yo…"` → `"It's done. He took the purse and the debt is cle…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Kunz Engel is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"What did he say about your brother?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 275bb731e79a
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 275bb731e79a --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 275bb731e79a --all-paths
```

