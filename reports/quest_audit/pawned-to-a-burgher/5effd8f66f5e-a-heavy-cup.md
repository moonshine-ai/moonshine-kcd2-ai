# A Heavy Cup (`5effd8f66f5e`) — Score: **72.7 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Heavy Cup* (`pawned-to-a-burgher`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `7` (`14/23` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A historically grounded and engaging retrieve quest that faithfully adapts the pawned-chalice consistory records. The writing features strong period texture and excellent character voices. However, the mechanical implementation of the `pay` and `broker` branches creates logical gaps regarding the transfer of the 20 groschen, and Henry makes a small epistemic leap in an optional question.

**Player Experience:** Players will enjoy the moral ambiguity of a priest who misspent church funds and a rigid burgher demanding his due. The 'broker' path offers a satisfying blackmail resolution. The dialogue is crisp, and the gallows humor in the giver-dead log is spot-on. A few dialogue lines need tweaking so the math of the debt makes sense.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **72.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The premise is excellent, but the `pay` and `broker` branches suffer from mechanical gaps where Karl Schwarz implicitly demands or accepts 20 groschen that never mechanically changes hands. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Henry magically knows about a 'harness' in the `more` option despite it not being mentioned in the offer. The `broker` path also has Henry referencing a 'lower sum' that he doesn't possess. |
| **Voice & Journal Fluency** | **5 / 5** | Impeccable voice work. Henry's practical tone, the priest's pious deflections, and the burgher's ledger-focused rigidity all sound indistinguishable from shipped KCD2 dialogue. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless period texture, utilizing archdeacon visitations, glebe horses, pewter cups, and 'brothers' cheese'. |
| **Fun, Stakes & Agency** | **4 / 5** | High stakes for the priest and a fun dispute. The blackmail resolution in the broker path is particularly engaging. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *A Heavy Cup*) | **`PARTIAL_DRIFT`** | The quest drifts from the source brief by removing the priest's upfront confession about spending the coin on a woman, instead moving this revelation entirely to the burgher's blackmail in the 'broker' path. This alters the emotional dynamic but remains a sympathetic and effective adaptation of the core secret. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Perfectly grounded in the 1376 Kolín consistory act (#2822) where a priest pawned his chalice to a Kuttenberg citizen. The visitation stakes and 40-groschen debt fit the 1403 Bohemian parish economy. |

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

### NPC Bio, Role & Action Consistency (`CONSISTENT`)

Both Father Paul and Karl Schwarz have detailed, period-appropriate bios that align with their quest roles and in-game routines. Ungated knowledge and opinions provide excellent flavor without spoiling quest twists prematurely.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Father Paul (`kkut_additive_man_140`) | priest | clergy (~292g): headwear: Cleric's hood | **`PASS`** | Bio, appearance, and schedule checked. |
| **target** | Karl Schwarz (`kkut_extras_man_118`) | townsman | burgher (~522g): headwear: Round cap | **`PASS`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L01** (reward_world) at `npc_quest_lines.pay` (P5.12): Henry offers to 'make up the difference' (paying 20 groschen), but the priest never gave Henry his 20 groschen. Thus, Karl mechanically accepts only 20 groschen from Henry to clear a 40 groschen debt, contradicting Karl's prior refusal to take 20.
  - **Option 1:** Rewrite `pay` and `pay_yes` so Henry convinces Karl to accept a 20-groschen loss just to be rid of the cursed priest and avoid town gossip.
  - **Option 2:** Add a script action in `offer` where the priest actually gives Henry 20 groschen, and increase `pay_groschen` to 40 so Karl gets the full sum.
- **[MINOR] L05** (source_fidelity) at `npc_quest_lines.more_reply` (P1.05): The quest script drops the priest's upfront confession about the woman from the `more` option (as requested in the source brief) and reassigns it to Karl Schwarz's blackmail in the `broker` branch.
  - **Option 1:** Keep the current design where Karl reveals the secret in the broker path, which creates good blackmail tension.
  - **Option 2:** Restore the priest's confession to the `more_reply` and rewrite the `broker` branch to use a different leverage.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MAJOR] L02** (reward_world) `[fix:QUEST_TEXT]` at `npc_quest_lines.broker_reply` (P6.13): Karl says 'he can have his cup for what he has in his pocket' (implying Karl wants the 20 groschen), but the broker path mechanically involves no money transfer.
  - *Proposed Rewrite:* "Tell the good Father that if he admits he spent church coin on a woman, he can have his cup back. Seeing a hypocrite confess is worth more than silver."
- **[MAJOR] L03** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.apologise` (P6.15): Henry says 'he'll take the lower sum', which contradicts the fact that Henry holds no coin to give Karl in the broker path.
  - *Proposed Rewrite:* "Karl says he'll waive the rest of the debt, but only if you admit you spent church coin on a woman."
- **[MINOR] L04** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.more` (P4.04): Henry asks 'Why didn't you just pawn the horses' harness instead?' but the priest only mentioned 'glebe horses' in the offer, not a harness. Henry magically knows they had a harness.
  - *Proposed Rewrite:* "Why did you pawn the church's chalice instead of something else?"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Henry makes an epistemic leap by asking about a harness that wasn't mentioned. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Smooth and logical when the optional question is skipped. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Inherits the harness epistemic leap. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Inherits the harness epistemic leap. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **MINOR_ISSUES** | Henry offers to 'make up the difference', but mechanically only pays 20 groschen total, making Karl's acceptance illogical. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Dialogue implies Karl expects to collect the 'lower sum' alongside the confession, but no coin changes hands. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean abandonment. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Paul | `kkut_additive_man_140` | Kuttenberg | `(3099.3, 961.6, 63.3)` | `#player:SetWorldPos({x=3099.3, y=961.6, z=63.3})` |
| **target** | Karl Schwarz | `kkut_extras_man_118` | Kuttenberg | `(3144.4, 687.5, 53.7)` | `#player:SetWorldPos({x=3144.4, y=687.5, z=53.7})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Father Paul):** *"<sighs> The Lord tests me, my son. He truly tests me."*
2. **Pick Choice:** `"You look like you're carrying a heavy burden, Father. Can I help?"` → **Henry:** *"You look like you're carrying a heavy burden, Father. Can I help?"*
3. **Father Paul:** *"The archdeacon's visitation is coming. When our glebe horses were stolen, I pawned our silver chalice, the one with the dented base, to Karl Schwarz, but he refuses what coin I have. I'll lose my parish! I'll give you a wheel of brothers' cheese and a loaf for your help."*
4. **Pick Choice:** `"Why didn't you just pawn the horses' harness instead?"` → **Henry:** *"Why didn't you just pawn the horses' harness instead?"*
5. **Father Paul:** *"The harness was old and worthless. Only the chalice was heavy enough to matter, but now I'm terrified someone will notice it's gone."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Father Paul:** *"Praise be to God, lad! You'll find Karl by the armourer's, just a short walk south-east from the church door. May the Lord guide your steps."*
8. **HUD Objective:** `Get the silver chalice from Karl Schwarz.`
9. **Journal Entry:** *"Father Paul pawned his silver chalice to Karl Schwarz and needs it back before the archdeacon arrives. I should pay the burgher a visit."*
10. **Pick Choice:** `"I'm here for Father Paul's silver chalice."` → **Henry:** *"I'm here for Father Paul's silver chalice."*
11. **Karl Schwarz:** *"I gave him good silver for it, and until I see my exact pledge returned, it sits in my chest. A contract is a contract."*
12. **Pick Choice:** `"The priest is desperate. Surely a good Christian burgher can show a little mercy before the visitation?"` → **Henry:** *"The priest is desperate. Surely a good Christian burgher can show a little mercy before the visitation?"*
13. **Karl Schwarz:** *"Sakra. Fine, take the cursed thing. I won't have the whole town saying I beggar the church, but he's a fool."*
14. **Journal Entry:** *"I have the silver chalice from Karl Schwarz. I should take it back to Father Paul."*
15. **Opening Greeting (Father Paul):** *"Walk steadfast. Have you managed to persuade Karl Schwarz to return our silver chalice?"*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Father Paul:** *"God bless you, lad. You saved my parish from the archdeacon's wrath. Here is a wheel of cheese and a loaf for you."*
18. **Journal Entry:** *"I talked Karl Schwarz into giving up the chalice and returned it to Father Paul."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're carrying a heavy burden, Fa…"` → `"I'll help you."` → `"I'm here for Father Paul's silver chalice."` → `"The priest is desperate. Surely a good Christian…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're carrying a heavy burden, Fa…"` → `"Why didn't you just pawn the horses' harness ins…"` → `"I'll help you."` → `"I'm here for Father Paul's silver chalice."` → `"The priest is desperate. Surely a good Christian…"` → `"I'm here for Father Paul's silver chalice."` → `"Hand over the cup, or I'll drag you out into the…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're carrying a heavy burden, Fa…"` → `"Why didn't you just pawn the horses' harness ins…"` → `"I'll help you."` → `"I'm here for Father Paul's silver chalice."` → `"Hand over the cup, or I'll drag you out into the…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"You look like you're carrying a heavy burden, Fa…"` → `"Why didn't you just pawn the horses' harness ins…"` → `"I'll help you."` → `"I'm here for Father Paul's silver chalice."` → `"What if I make up the difference with my own sil…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"You look like you're carrying a heavy burden, Fa…"` → `"Why didn't you just pawn the horses' harness ins…"` → `"I'll help you."` → `"I'm here for Father Paul's silver chalice."` → `"He hasn't got the full sum. Is there nothing els…"` → `"Karl says he'll take the lower sum, but only if …"` → `"He admits it. He spent the coin on a woman."` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're carrying a heavy burden, Fa…"` → `"Why didn't you just pawn the horses' harness ins…"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 5effd8f66f5e
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5effd8f66f5e --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5effd8f66f5e --all-paths
```

