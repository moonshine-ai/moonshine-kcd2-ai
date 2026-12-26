# A Heavy Cup (`5effd8f66f5e`) — Score: **59.9 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Heavy Cup* (`pawned-to-a-burgher`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `7` (`14/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A Heavy Cup is a well-written, historically grounded quest that perfectly captures the mundane, slightly cynical tone of KCD2. The core dispute between a desperate priest and a stubborn burgher, layered with the priest's hidden shame, provides excellent roleplay opportunities. However, the quest currently suffers from a major epistemic blocker where Henry asks about a horses' harness that was never mentioned, and an unfulfilled inventory reward.

**Player Experience:** The player gets a grounded, satisfying errand with multiple approaches. The 'broker' path is a standout, allowing Henry to leverage town gossip to resolve the quest without violence or coin, culminating in a delightfully dry exchange. Once the epistemic leak in the dialogue and the missing reward items are patched, this will feel indistinguishable from a shipped micro-quest.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **15.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.3** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **59.9** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot causality and stakes are very strong. The only minor deductions are the conversational looping on the broker path and the missing physical reward breaking the promised outcome. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | A blocker-level epistemic breach occurs when Henry asks about the horses' harness without the priest ever mentioning it. Additionally, the priest's greeting assumes Henry used persuasion regardless of the actual path taken. |
| **Voice & Journal Fluency** | **4 / 5** | Voices are excellent: Karl sounds like a true Kuttenberg burgher ('Mein Gott', 'Sakra', 'A contract is a contract'), and Father Paul's pious deflection is great. Deductions for the missing walk-up hook and generic opener. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless integration of 1403 Bohemian church politics, pawn trade, and civic dynamics. No modernisms, and the gallows humor in the giver-dead log is spot on. |
| **Fun, Stakes & Agency** | **4 / 5** | Real human stakes (losing the parish vs. honoring a contract) make the dispute engaging. The broker path offering a blackmail-lite resolution is very satisfying. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *A Heavy Cup*) | **`SYMPATHETIC`** | The quest sympathetically adapts the Kolín priest's historical consistory record by moving the priest to Kuttenberg for feasibility, while perfectly preserving the core stakes of the archdeacon's visitation, the pawned chalice, and the hidden shame of the washerwoman. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Accurately reflects the historical reality of priests pawning church goods to Kuttenberg burghers (as seen in the 1376 and 1385 consistory acts), archidiaconal visitations, and the exact sums typical of such pledges. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): `retrieve` of a chalice or goblet item from the burgher with all four approaches; the priest's twenty groschen is a partial `pay` the holder menu already prices. The visitation is a deadline in dialogue, not a timer; the pewter cup is never seen on any altar. Kuttenberg's pawn trade is exactly what `inspiration.md` says the burghers did.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Consistory acts 1373–1379 (#2822)** (*Direct Bohemian Archival Record*, 1376 · Kolín (Nova Colonia)): The parish priest of Kolín confessed to pawning a church chalice for two score groschen to a citizen in Kutná Hora.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 162 [Record #2822]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1102?lpage=162) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1102/178.jpg)
  - *Primary Excerpt (trans.):* "Lord Andreas, parish priest in Nova Colonia, spontaneously confessed that he had pledged one chalice of his church for two sexagenae of Prague groschen to a citizen in Montes Cuthni"
- **Consistory acts 1380–1387 (#2452)** (*Direct Bohemian Archival Record*, 1385 · Klecany (Kleczan)): Laurencius, rector in Klecany, confesses to having pawned church vestments and a chalice, and promises to redeem them by the feast of the Assumption.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část II (1380-1387) (1893), p. 334 [Record #2452]. — [Primary Edition](https://www.rbmonline.cz/portal/book/305?lpage=334) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/305/348.jpg)
  - *Primary Excerpt (trans.):* "I, Laurencius, rector of the parish church in Kleczan, before you honorable men and lords Mathias Scrampnik and Nicolaus Puchnik, ... confess that I have alienated and pledged from the said church one complete set of vestments to the value of fifteen sexage..."
- **Consistory acts 1401–1404 (#4105)** (*Direct Bohemian Archival Record*, 1403 · Hořetice (Horzieticz)): Johannes, the parish priest of Hořetice, claims he suffered financial damage because robbers from Meissen stole his horses.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. část IV (1401-1404) (1898), p. 294 [Record #4105]. — [Primary Edition](https://www.rbmonline.cz/portal/book/448?lpage=294) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/448/308.jpg)
  - *Primary Excerpt (trans.):* "loss of horses taken from him by Meissen robbers, as he asserted"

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
            <h3>Consistory acts 1373–1379 (#2822)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1376 · Kolín (Nova Colonia)</p>
          <p>The parish priest of Kolín confessed to pawning a church chalice for two score groschen to a citizen in Kutná Hora.</p>
          <blockquote class="source-quote">&ldquo;Lord Andreas, parish priest in Nova Colonia, spontaneously confessed that he had pledged one chalice of his church for two sexagenae of Prague groschen to a citizen in Montes Cuthni&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 162 [Record #2822].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1102?lpage=162" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1102/178.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1380–1387 (#2452)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1385 · Klecany (Kleczan)</p>
          <p>Laurencius, rector in Klecany, confesses to having pawned church vestments and a chalice, and promises to redeem them by the feast of the Assumption.</p>
          <blockquote class="source-quote">&ldquo;I, Laurencius, rector of the parish church in Kleczan, before you honorable men and lords Mathias Scrampnik and Nicolaus Puchnik, ... confess that I have alienated and pledged from the said church one complete set of vestments to the value of fifteen sexagenae of Prague grosch...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část II (1380-1387) (1893), p. 334 [Record #2452].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/305?lpage=334" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/305/348.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1401–1404 (#4105)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1403 · Hořetice (Horzieticz)</p>
          <p>Johannes, the parish priest of Hořetice, claims he suffered financial damage because robbers from Meissen stole his horses.</p>
          <blockquote class="source-quote">&ldquo;loss of horses taken from him by Meissen robbers, as he asserted&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. část IV (1401-1404) (1898), p. 294 [Record #4105].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/448?lpage=294" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/448/308.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] M03** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here is a ` — slate: "a wheel of the brothers' cheese and a loaf, and the same again whenever Henry passes"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Father Paul explicitly hands over 'a wheel of cheese and a loaf' in his thanks dialogue, but reward_class is empty and reward_groschen is 0, so the player receives nothing in their inventory.)
  - *Current text:* "God bless you, lad. You saved my parish from the archdeacon's wrath. Here is a wheel of cheese and a loaf for you."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Add the appropriate food item GUIDs (cheese, bread) to `reward_class`.
  - **Option 5:** Rewrite the `thanks` line to offer offscreen hospitality instead (e.g., 'Whenever you pass this way, you are welcome at my table.').
- **[MINOR] L03** (narrative_sense) at `npc_quest_lines.open` (P6.16): On the broker path, when Henry returns to Karl, the conversation repeats the initial `open` ('I'm here for Father Paul's silver chalice') and `refuse` lines exactly, which feels robotic on a second visit.
  - **Option 1:** Rewrite `open` and `refuse` to work naturally on a repeat visit (e.g., `open`: 'About Father Paul's chalice...' / `refuse`: 'My chest stays locked until I see my silver or hear his confession.').
  - **Option 2:** Add a dedicated `return_broker` hub in the dialog graph to bypass the `open`/`refuse` loop.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[BLOCKER] L01** (epistemic) at `npc_quest_lines.more` (P1.03): Henry asks why the priest didn't pawn the horses' harness, but Father Paul never mentioned horses in the offer. Henry displays unearned telepathic knowledge.
  - *Proposed Rewrite:* "Couldn't you have pawned something else?"
- **[MINOR] L04** (voice_fluency) at `npc_quest_lines.greet_owed` (P1.14): Father Paul greets Henry by asking if he managed to 'persuade' Karl, which presumes the method of resolution and is awkward if Henry used threats, coin, or is returning mid-quest on the broker path.
  - *Proposed Rewrite:* "Walk steadfast. Have you spoken with Karl about the chalice?"
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up `greet_offer` hook is empty, leaving the priest staring silently before Henry opens the dialogue menu.
  - *Proposed Rewrite:* "Lord, have mercy... How will I explain this to the archdeacon?"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the generic fallback `opener` instead of acknowledging the priest's visible distress.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look troubled, Father. Is something wrong?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Father Paul"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Karl Schwarz"]
    Target -- "persuade" --> TurnIn["Return to Father Paul"]
    Target -- "threaten" --> TurnIn["Return to Father Paul"]
    Target -- "pay" --> TurnIn["Return to Father Paul"]
    Target -- "broker" --> Apology["Father Paul: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Blocked by the epistemic breach in the 'more' question where Henry asks about horses. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Bypasses the epistemic blocker, but suffers from the missing reward item and presumptuous 'greet_owed' line. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Contains the epistemic breach in 'more'. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **BROKEN** | Contains the epistemic breach in 'more'. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **BROKEN** | Contains the epistemic breach in 'more'. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **BROKEN** | Contains the epistemic breach in 'more', plus a robotic conversational loop when returning to Karl. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **BROKEN** | Contains the epistemic breach in 'more'. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Paul | `kkut_additive_man_140` | Kuttenberg | `(3099.3, 961.6, 63.3)` | `#player:SetWorldPos({x=3099.3, y=961.6, z=63.3})` |
| **target** | Karl Schwarz | `kkut_extras_man_118` | Kuttenberg | `(3144.4, 687.5, 53.7)` | `#player:SetWorldPos({x=3144.4, y=687.5, z=53.7})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Father Paul:** *"The archdeacon's visitation is coming. I pawned our silver chalice, the one with the dented base, to Karl Schwarz, but he refuses what coin I have. I'll lose my parish! I'll give you a wheel of brothers' cheese and a loaf for your help."*
3. **Pick Choice:** `"Why didn't you just pawn the horses' harness instead?"` → **Henry:** *"Why didn't you just pawn the horses' harness instead?"*
4. **Father Paul:** *"The harness was old and worthless. Only the chalice was heavy enough to matter, but now I'm terrified someone will notice it's gone."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Father Paul:** *"Praise be to God, lad! You'll find Karl by the armourer's, just a short walk south-east from the church door. May the Lord guide your steps."*
7. **HUD Objective:** `Get the silver chalice from Karl Schwarz.`
8. **Journal Entry:** *"Father Paul pawned his silver chalice to Karl Schwarz and needs it back before the archdeacon arrives. I should pay the burgher a visit."*
9. **Pick Choice:** `"I'm here for Father Paul's silver chalice."` → **Henry:** *"I'm here for Father Paul's silver chalice."*
10. **Karl Schwarz:** *"I gave him good silver for it, and until I see my exact pledge returned, it sits in my chest. A contract is a contract."*
11. **Pick Choice:** `"The priest is desperate. Surely a good Christian burgher can show a little mercy before the visitation?"` → **Henry:** *"The priest is desperate. Surely a good Christian burgher can show a little mercy before the visitation?"*
12. **Karl Schwarz:** *"Sakra. Fine, take the cursed thing. I won't have the whole town saying I beggar the church, but he's a fool."*
13. **Journal Entry:** *"I have the silver chalice from Karl Schwarz. I should take it back to Father Paul."*
14. **Opening Greeting (Father Paul):** *"Walk steadfast. Have you managed to persuade Karl Schwarz to return our silver chalice?"*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Father Paul:** *"God bless you, lad. You saved my parish from the archdeacon's wrath. Here is a wheel of cheese and a loaf for you."*
17. **Journal Entry:** *"I talked Karl Schwarz into giving up the chalice and returned it to Father Paul."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm here for Father Paul's silver chalice."` → `"The priest is desperate. Surely a good Christian…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why didn't you just pawn the horses' harness ins…"` → `"I'll help you."` → `"I'm here for Father Paul's silver chalice."` → `"The priest is desperate. Surely a good Christian…"` → `"Hand over the cup, or I'll drag you out into the…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why didn't you just pawn the horses' harness ins…"` → `"I'll help you."` → `"I'm here for Father Paul's silver chalice."` → `"Hand over the cup, or I'll drag you out into the…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"Is there anything I can help you with?"` → `"Why didn't you just pawn the horses' harness ins…"` → `"I'll help you."` → `"I'm here for Father Paul's silver chalice."` → `"What if I make up the difference with my own sil…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"Why didn't you just pawn the horses' harness ins…"` → `"I'll help you."` → `"I'm here for Father Paul's silver chalice."` → `"He hasn't got the full sum. Is there nothing els…"` → `"Karl says he'll take the lower sum, but only if …"` → `"I'm here for Father Paul's silver chalice."` → `"He admits it. He spent the coin on a woman."` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why didn't you just pawn the horses' harness ins…"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 5effd8f66f5e
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5effd8f66f5e --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5effd8f66f5e --all-paths
```

