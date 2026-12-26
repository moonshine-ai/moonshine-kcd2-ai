# Dead Men's Silver (`e8ec9a1d5e47`) — Score: **78.5 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Dead Men's Silver* (`vampire-masquerade`) | **Kind**: `return` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `5` (`9/12` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully adapts a spooky premise (looting a 'vampire' corpse) into a grounded 1403 narrative by attributing the supernatural curse to the very real danger of 'bad air' (mine damp) in the Kuttenberg tunnels. The dialogue captures the ruffian voice well, and the landmark directions are excellent. However, there are a few noticeable dialogue slips: Henry inexplicably refers to the stolen grave goods as a 'rag' during the lie branch, Ginger's reaction to Henry abandoning the quest contradicts his terror of the tunnels, and the opening sequence lacks a proper hook.

**Player Experience:** Players will enjoy the creepy atmosphere of descending into the dark tunnels to return stolen grave goods. The stakes are clear—Ginger is terrified and sweating from fever—and the mundane explanation of 'bad air' killing his partner provides a great period-accurate deflation of the supernatural. The quest flows well overall, though players might be confused when Henry suddenly mentions returning a 'rag' if they choose to lie, and the opening interaction feels slightly abrupt due to a missing greet hook.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **21.7** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **78.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | Generally solid, but the 'lie' branch contains a continuity error where Henry refers to the stolen trinkets (ring, pin, coin) as a 'rag'. Additionally, Ginger's reaction in the 'abandon' branch contradicts his established terror. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Good structural hygiene. Minimal exposition paths work flawlessly, as the location of the coffin is provided in the initial offer. The only slip is Henry citing a 'rag' that was never mentioned. |
| **Voice & Journal Fluency** | **4 / 5** | Ginger's voice is well-written with appropriate profanity, panic, and class markers ('Praise Saint Jude', 'lad'). Henry's lines are mostly practical, but the generic fallback opener and missing greet_offer slightly diminish the natural conversational flow. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Perfect adherence to KCD2 standards. Directions use local landmarks ('Tarmark', 'wooden gallery past the crossroads'), the superstition is grounded in the reality of mine gas, and the stakes are distinctly low-level and human. |
| **Fun, Stakes & Agency** | **4 / 5** | A compelling, eerie micro-quest. The stakes are real to the giver, and the player gets to explore a creepy subterranean location with the choice to do the right thing or selfishly keep the silver. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Dead Men's Silver*) | **`SYMPATHETIC`** | A smart adaptation. The original story's mechanical complexity (Henry catching a disease if he keeps the items) is streamlined into a standard 'return' quest driven by Ginger's terror and fever, preserving the emotional core and moral choice (returning them vs. lying and keeping them) without over-burdening the engine. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Excellent use of the 'bad air' (miasma/mine damp) detail. It perfectly aligns with the KCD rule of 'superstition offered straight, deflated by events' by grounding 14th-century Bohemian revenant/curse fears in the mundane, deadly reality of sealed Kutná Hora vaults. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Abbot Jan Neplach of Opatovice, Summula chronicae tam Romanae quam Bohemicae (c. 1360s) — Bohemian Revenant Accounts (1336 & 1344)** (*Primary Period Work / Event*, 1336–1360s · Kingdom of Bohemia): Famous 14th-century Bohemian monastic chronicle recording panics over uncorrupted corpses (revenants/vampires) in Bohemia, here paired with the mundane medieval hazard of foul miasma ('damp') in sealed Kutná Hora vaults.
  - *Citation:* Jan Neplach, Summula chronicae tam Romanae quam Bohemicae, in Fontes rerum Bohemicarum, Tom. III, ed. Josef Emler (Prague, 1882), entries for 1336 (Myslata of Blov near Kadaň) and 1344 (woman of Lewin). — [Primary Edition](https://en.wikipedia.org/wiki/Jan_Neplach)
- **Visitation 1379–82 (#1127)** (*14th-c. Bohemian Archival Parallel*, 1379 · Radotín (Radotin)): 1379 Radotín visitation record of illicit grave-opening and theft of burial goods from a church tomb. (Archival summary: Consuls report that last year, when his mother died, the priest buried her in the grave of a former priest named Clement, exhuming Clement's body and stealing the vestments he was buried in.)
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 319 [Record #1127]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=319) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/321.jpg)
  - *Primary Excerpt (trans.):* "Also they say, that their plebanus himself in the year recently past before the feast of Saint Matthias the apostle, his mother being dead, buried her in the grave of dominus Clement, his third predecessor, and exhumed dominus Clement himself and from the s..."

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
            <h3>Abbot Jan Neplach of Opatovice, Summula chronicae tam Romanae quam Bohemicae (c. 1360s) — Bohemian Revenant Accounts (1336 &amp; 1344)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">1336–1360s · Kingdom of Bohemia</p>
          <p>Famous 14th-century Bohemian monastic chronicle recording panics over uncorrupted corpses (revenants/vampires) in Bohemia, here paired with the mundane medieval hazard of foul miasma (&#x27;damp&#x27;) in sealed Kutná Hora vaults.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Jan Neplach, Summula chronicae tam Romanae quam Bohemicae, in Fontes rerum Bohemicarum, Tom. III, ed. Josef Emler (Prague, 1882), entries for 1336 (Myslata of Blov near Kadaň) and 1344 (woman of Lewin).</span>
            <span class="source-links"><a href="https://en.wikipedia.org/wiki/Jan_Neplach" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#1127)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1379 · Radotín (Radotin)</p>
          <p>1379 Radotín visitation record of illicit grave-opening and theft of burial goods from a church tomb. (Archival summary: Consuls report that last year, when his mother died, the priest buried her in the grave of a former priest named Clement, exhuming Clement&#x27;s body and stealing the vestments he was buried in.)</p>
          <blockquote class="source-quote">&ldquo;Also they say, that their plebanus himself in the year recently past before the feast of Saint Matthias the apostle, his mother being dead, buried her in the grave of dominus Clement, his third predecessor, and exhumed dominus Clement himself and from the same grave took yet v...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 319 [Record #1127].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=319" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/321.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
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

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (narrative_sense) at `npc_quest_lines.lie` (npc_quest_lines.lie): Henry says 'I put the rag back in the coffin.' Ginger never mentioned a rag; the items are 'trinkets' (a ring, a pin, and a coin).
  - *Proposed Rewrite:* "I put the trinkets back by the coffin. Your bad luck should be over."
- **[MINOR] L02** (narrative_sense) at `npc_quest_lines.give_up_reply` (npc_quest_lines.give_up_reply): Ginger responds to Henry abandoning the quest by saying 'I'll manage on my own.' This contradicts his extreme terror and refusal to ever go back to the tunnels.
  - *Proposed Rewrite:* "Then I'm a dead man. I'll never go back down there... Christ have mercy on me."
- **[POLISH] L03** (narrative_sense) at `npc_quest_lines.agreed` (npc_quest_lines.agreed): Ginger asks Henry to return the items but never verbally hands them over. Adding a handover phrase makes the physical exchange clear.
  - *Proposed Rewrite:* "Praise Saint Jude! Here, take the bloody things. Walk up the street to Tarmark. You'll find a grate leading down into the dark, then head past the crossroads to the end of the wooden gallery."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Missing `greet_offer` leaves the NPC standing silently in a menu state instead of hooking the player with his panic.
  - *Proposed Rewrite:* "Christ... you don't look like you're afraid of the dark, lad. I need help."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Generic fallback opener 'Is there anything I can help you with?' fails to react to Ginger's obvious distress and sweating fever.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're about to drop dead. What's wrong?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Ginger"]) --> Offer["Offer (return)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> WorldObj["Complete return Objective"] --> TurnIn["Return to Ginger"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows well; the explanation of Nickel's death establishes the real danger of the tunnels. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Works perfectly; the core objective and location are given upfront. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Henry refers to the stolen items as a 'rag', which contradicts the 'trinkets' (ring, pin, coin) established in the bio and dialogue. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | A bit abrupt, but functional for a player refusing to disclose their actions. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Ginger says 'I'll manage on my own', which directly contradicts his feverish refusal to ever go back down. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Ginger | `kkut_additive_man_73` | Kuttenberg | `(3094.9, 515.6, 41.6)` | `#player:SetWorldPos({x=3094.9, y=515.6, z=41.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Ginger:** *"I took these trinkets from the coffin at the end of the wooden gallery past the crossroads, in the tunnels under the town. I caught a fever and won't go back! Put them back, and I'll tell you whatever you want to know."*
3. **Pick Choice:** `"What exactly killed your partner down there?"` → **Henry:** *"What exactly killed your partner down there?"*
4. **Ginger:** *"Nickel went back for the gold left in the coffin. The bad air caught him, or the bad luck did. They found him dead near the wooden gallery."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Ginger:** *"Praise Saint Jude! Walk up the street to Tarmark. You'll find a grate leading down into the dark, then head past the crossroads to the end of the wooden gallery."*
7. **HUD Objective:** `Return the grave goods to the coffin.`
8. **Journal Entry:** *"Ginger stole grave goods from the coffin at the end of the wooden gallery past the crossroads, in the tunnels under the town. I have to put them back."*
9. **World Action:** Recover grave goods from the coffin at the end of the wooden gallery past the crossroads, in the tunnels under the town.
10. **Journal Entry:** *"I found the pale corpse and put Ginger's stolen things back by the coffin."*
11. **Opening Greeting (Ginger):** *"Bloody hell, tell me you put those cursed trinkets back in the dirt. This fever is eating me alive and I need them gone."*
12. **Pick Choice:** `"I left the things right by the coffin."` → **Henry:** *"I left the things right by the coffin."*
13. **Ginger:** *"Christ almighty, you actually did it. Whatever you want to know from me, lad, you've only to ask."*
14. **Journal Entry:** *"Ginger swore to help me however he can, whatever I ask him, since I put the stolen trinkets back."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I left the things right by the coffin."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"What exactly killed your partner down there?"` → `"I'll help you."` → `"I put the rag back in the coffin. Your bad luck …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"What exactly killed your partner down there?"` → `"I'll help you."` → `"I went down, but what I did there's my business."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"What exactly killed your partner down there?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest e8ec9a1d5e47
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest e8ec9a1d5e47 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest e8ec9a1d5e47 --all-paths
```

