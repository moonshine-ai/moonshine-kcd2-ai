# Let Sleeping Dogs Lie (`a662ec5ebbf9`) — Score: **79.8 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Let Sleeping Dogs Lie* (`troyan`) | **Kind**: `beat` | **Level**: `trosecko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `7` (`12/20` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A historically grounded and charming adaptation of the 1378 Consistory act regarding Anca and her alias 'Troyan'. The epistemic hygiene is excellent, particularly on the minimal exposition path where Henry naturally leverages the target's own dialogue to bridge knowledge gaps. The primary flaw is a geographic and routine contradiction: Alice claims Roger loiters at her fence, but his schedule permanently binds him to the Nomad camp.

**Player Experience:** Players will enjoy the authentic period flavor and the relatable, low-stakes domestic drama of the bathmaid's secret. The dialogue flows smoothly, and the alternate resolutions (threaten, pay, persuade) feel natural, featuring a particularly strong, grounded reaction from the giver if Henry happens to kill the target.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **23.9** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **79.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The plot causality is clear and motives are believable, but the geographic routine clash (Roger shouting from a Zhelejov fence while living permanently at the Nomad camp) breaks the illusion of the world. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Flawless execution. On the minimal exposition path, Henry learns the context directly from Roger's dismissal ('It's just a joke') and turns it back on him ('You're going to ruin her marriage over a joke') without magical knowledge. |
| **Voice & Journal Fluency** | **4 / 5** | Dialogue is generally very strong. Minor awkwardness in the generic opener transitioning to the offer, and Henry's use of 'purse' for a 10-groschen bribe feels slightly overly dramatic. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent mundane stakes. The giver's horror at Henry committing murder ('Get away from me before they hang us both!') rather than thanking him perfectly aligns with the narrative bible's stance on violence. |
| **Fun, Stakes & Agency** | **4 / 5** | A compelling hook with real human stakes (a ruined marriage and lost social mobility for a bathmaid) and a satisfying set of resolutions. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Let Sleeping Dogs Lie*) | **`SYMPATHETIC`** | The adaptation compresses the source story's 'whole bathhouse hears why' failure state into standard engine resolutions. This is a sensible and sympathetic design choice for a minor beat quest, preserving the core anxiety of the bathmaid. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Perfectly adapts the 1378 Consistory act of Anca travelling in breeches and being called Troyan. The substitution of a nomad musician for a brawling vicar maintains the spirit of the historical record while fitting the available KCD2 world cast. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): the holder menu on the musician (persuade / threaten / pay) or a `beat`; no item. The wedding and the cooper are spoken about. The bathhouse is a shipped circle, so the gossip consequence is a card change; the face layer (`behaviors.md` §3) can put a smirk on the musician while the quest is open.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Consistory acts 1373–1379 (#2985)** (*Direct Bohemian Archival Record*, 1378 · Praha (Praga)): Anca confesses that on a trip to Prague, she wore breeches and her companion called her by the male name "Troyan".
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 262 [Record #2985]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1102?lpage=262) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1102/278.jpg)
  - *Primary Excerpt (trans.):* "Asked whether she was called by any other name, she responded that except once when she went to Prague, then her companion called her Troyan and that she also walked in breeches."
- **Visitation 1379–82 (#628)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Smolnice (Smolnicz)): A vicar is reported to wander through the village playing the lute and gittern, acting as a great brawler.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 202 [Record #628]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=202) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/204.jpg)
  - *Primary Excerpt (trans.):* "playing the lute and the gittern and is a great noisemaker."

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
            <h3>Consistory acts 1373–1379 (#2985)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1378 · Praha (Praga)</p>
          <p>Anca confesses that on a trip to Prague, she wore breeches and her companion called her by the male name &quot;Troyan&quot;.</p>
          <blockquote class="source-quote">&ldquo;Asked whether she was called by any other name, she responded that except once when she went to Prague, then her companion called her Troyan and that she also walked in breeches.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 262 [Record #2985].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1102?lpage=262" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1102/278.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#628)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Smolnice (Smolnicz)</p>
          <p>A vicar is reported to wander through the village playing the lute and gittern, acting as a great brawler.</p>
          <blockquote class="source-quote">&ldquo;playing the lute and the gittern and is a great noisemaker.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 202 [Record #628].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=202" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/204.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L01** (narrative_sense) at `npc_quest_text.offer` (npc_quest_text.offer): Alice complains that Roger 'keeps shouting Troyan at me from the fence', implying he loiters at the Zhelejov bathhouse. However, Roger's routine confines him permanently to the Nomad camp, and Henry is immediately told to look for him there. This creates a geographic continuity error.
  - **Option 1:** Rewrite Alice's offer to state Roger shouted at her when he passed through town or when she was at the market, and he is now back at his camp.
  - **Option 2:** Assign Roger a daily travel package to loiter outside the Zhelejov bathhouse for a few hours so the in-game behavior matches the dialogue.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[POLISH] L04** (voice_fluency) at `npc_quest_lines.pay` (npc_quest_lines.pay): Henry offers a whole 'purse' for a minor 10-groschen bribe, which sounds a bit overly dramatic and modern for the KCD2 register.
  - *Proposed Rewrite:* "Here's a few groschen. Take it, and forget you ever heard the name Troyan."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu).
  - *Proposed Rewrite:* "<wringing her hands> Please, you've got to help me! If he shouts that name one more time, I'm ruined!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses generic fallback `opener` instead of reacting to the giver's demeanour or hook, making the transition to the offer feel disjointed.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're jumping at shadows. What's wrong?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Alice"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Roger"]
    Target -- "persuade" --> TurnIn["Return to Alice"]
    Target -- "threaten" --> TurnIn["Return to Alice"]
    Target -- "pay" --> TurnIn["Return to Alice"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean flow; persuasion logic holds up. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Excellent conversational stitching; Henry deduces the stakes from Roger's dialogue. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Natural fallback into the threaten branch. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Roger yields appropriately; log correctly attributes the outcome to fear. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Henry handing over a 'purse' for a 10-groschen payment is slightly inflated phrasing. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Fantastic giver reaction; perfectly demonstrates that murder is not a clean solution to a domestic dispute. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard KCD2 shrug shrug. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Alice | `tzel_woman_8` | Zhelejov | — | — |
| **target** | Roger | `tvez_man_21` | Nomad camp | `(1078.7, 1906.8, 29.8)` | `#player:SetWorldPos({x=1078.7, y=1906.8, z=29.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Alice:** *"Or maybe you're looking for work? I can tell you which master takes a stranger, but first help me. A musician named Roger keeps shouting 'Troyan' at me from the fence. If my betrothed hears him, my wedding is ruined! I need him to stop."*
3. **Pick Choice:** `"Why does he call you that name?"` → **Henry:** *"Why does he call you that name?"*
4. **Alice:** *"I travelled with a student once, dressed as a boy to stay safe on the road. If Jacob finds out, he'll call off the wedding and I'm ruined."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Alice:** *"Thank the Lord. You'll find his wagons at the Nomad camp, just past the Lower Semine Mill. Please, make him swear to keep quiet."*
7. **HUD Objective:** `Make Roger promise to keep quiet.`
8. **Journal Entry:** *"Alice the bathmaid asked me to find a musician named Roger at the Nomad camp and make him promise to stop shouting the name Troyan at her."*
9. **Pick Choice:** `"Alice from the bathhouse sent me. She wants you to stop shouting that name at her."` → **Henry:** *"Alice from the bathhouse sent me. She wants you to stop shouting that name at her."*
10. **Roger:** *"Troyan? Ha! It's just a joke, lad. Why does she take everything so seriously?"*
11. **Pick Choice:** `"You're going to ruin her marriage over a joke. Leave the girl alone before you cause real trouble."` → **Henry:** *"You're going to ruin her marriage over a joke. Leave the girl alone before you cause real trouble."*
12. **Roger:** *"Alright, alright. If she's that worked up about it, I'll find another way to amuse myself."*
13. **Opening Greeting (Alice):** *"Well? Have you been to the Nomad camp yet? I'm still jumping at every sound expecting Roger to start shouting again."*
14. **Pick Choice:** `"It's settled. He won't be calling you that anymore."` → **Henry:** *"It's settled. He won't be calling you that anymore."*
15. **Alice:** *"Thank God. I hope I never hear that name again. As for what I promised, the master you want is the old cooper by the lower gate."*
16. **Journal Entry:** *"I made Roger see that his joke would ruin Alice's marriage. He agreed to drop the name, and Alice told me what she knew."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Alice from the bathhouse sent me. She wants you …"` → `"You're going to ruin her marriage over a joke. L…"` → `"It's settled. He won't be calling you that anymo…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why does he call you that name?"` → `"I'll help you."` → `"Alice from the bathhouse sent me. She wants you …"` → `"You're going to ruin her marriage over a joke. L…"` → `"If you shout that name one more time, I'll beat …"` → `"It's settled. He won't be calling you that anymo…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why does he call you that name?"` → `"I'll help you."` → `"Alice from the bathhouse sent me. She wants you …"` → `"If you shout that name one more time, I'll beat …"` → `"It's settled. He won't be calling you that anymo…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why does he call you that name?"` → `"I'll help you."` → `"Alice from the bathhouse sent me. She wants you …"` → `"Take this purse and forget you ever heard the na…"` → `"It's settled. He won't be calling you that anymo…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm afraid Roger is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why does he call you that name?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest a662ec5ebbf9
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest a662ec5ebbf9 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest a662ec5ebbf9 --all-paths
```

