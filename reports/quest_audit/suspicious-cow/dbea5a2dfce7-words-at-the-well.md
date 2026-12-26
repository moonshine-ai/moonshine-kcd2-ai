# Words at the Well (`dbea5a2dfce7`) — Score: **68.2 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Words at the Well* (`suspicious-cow`) | **Kind**: `travel` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `5` (`10/15` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest effectively adapts the source story by splitting it into sequential parts, starting with eavesdropping on village gossip before confronting the farmer in the next link. The stakes are delightfully grounded, treating witchcraft appropriately as a legal threat rather than a real phenomenon. To reach ship quality, the quest needs corrections for a missing inventory reward, a major epistemic leak in the starting journal, and a period violation involving distance measurements.

**Player Experience:** Players will appreciate the grounded, domestic framing of this quest. The use of the 'travel' observing mechanic makes sense for eavesdropping, and the seamless dialogue continuation into the next step of the sequential chain feels just like a built-in KCD2 micro-quest.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **14.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **68.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Logical flow and excellent use of sequential chaining. The missing physical reward transfer holds it back from a perfect score. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Major epistemic leak: Henry learns about the threat of the bailiff in the started journal log even if he skips the optional 'more' question. Also, Henry's blind lie happens to match the target's hidden biography too perfectly. |
| **Voice & Journal Fluency** | **4 / 5** | Authentic character voices and well-written, dry journal logs (including a great 'giver dead' log). We need to replace the generic fallback openers and accepts to tie it completely to the scene. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent treatment of witchcraft and period law. A minor slip occurs in giving directions using exact paces and compass bearings. |
| **Fun, Stakes & Agency** | **4 / 5** | Great everyday stakes for a priest trying to protect his parish's peace before rumours escalate into legal intervention. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Words at the Well*) | **`SYMPATHETIC`** | A prime example of a sympathetic multi-scene split. By isolating the 'eavesdrop on village rumours' phase into its own compact sequence before chaining into the direct confrontation, the pacing and suspense of the authored story are perfectly preserved. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The quest perfectly captures the 14th-century view of witchcraft: not a real supernatural threat, but a dangerous social hysteria that brings the bailiff and the harshness of the law. This accurately reflects period anxieties around illicit wealth and village cohesion. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Visitation 1379–82 (#31)** (*14th-c. Bohemian Archival Parallel*, 1379 · Božkovice (Bozkowicz)): 1379 Prague archidiaconal visitation of Božkovice: a parishioner refuses to attend, confess, or take communion at his local parish church for years, claiming when pressed that he confesses elsewhere — the exact canonical detail in 'Words at the Well'. (Archival summary: The parson reports that Adam and his brother Arnestus have not confessed or taken communion at the parish church in eight years, and claim they confess elsewhere when confronted.)
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 171 [Record #31]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=171) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/173.jpg)
  - *Primary Excerpt (trans.):* "that Adam, a retainer of Bozkowicz, and Arnestus, the full brother of the same Adam, in eight years have never confessed nor communicated at his said church, nor do they ever enter it to hear divine services, and he says that when they were corrected, then..."
- **Visitation 1379–82 (#499)** (*14th-c. Bohemian Archival Parallel*, 1379 · Hostomice (Hostomicz)): 1379 visitation record of an unwed village pregnancy driving a young woman into social stigma and displacement. (Archival summary: A vicar reports that Jacobus of Radowess impregnated Tomane Marzca of Hostomice but refuses to stay with or marry her despite repeated warnings.)
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 148 [Record #499]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=148) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/150.jpg)
  - *Primary Excerpt (trans.):* "Jacobus, layman of Radowess, impregnated Tomane Marzca, a woman in Hostomicz, and often warned, does not want to stay with her nor marry her."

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
            <h3>Visitation 1379–82 (#31)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1379 · Božkovice (Bozkowicz)</p>
          <p>1379 Prague archidiaconal visitation of Božkovice: a parishioner refuses to attend, confess, or take communion at his local parish church for years, claiming when pressed that he confesses elsewhere — the exact canonical detail in &#x27;Words at the Well&#x27;. (Archival summary: The parson reports that Adam and his brother Arnestus have not confessed or taken communion at the parish church in eight years, and claim they confess elsewhere when confronted.)</p>
          <blockquote class="source-quote">&ldquo;that Adam, a retainer of Bozkowicz, and Arnestus, the full brother of the same Adam, in eight years have never confessed nor communicated at his said church, nor do they ever enter it to hear divine services, and he says that when they were corrected, then they did not care fo...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 171 [Record #31].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=171" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/173.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#499)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1379 · Hostomice (Hostomicz)</p>
          <p>1379 visitation record of an unwed village pregnancy driving a young woman into social stigma and displacement. (Archival summary: A vicar reports that Jacobus of Radowess impregnated Tomane Marzca of Hostomice but refuses to stay with or marry her despite repeated warnings.)</p>
          <blockquote class="source-quote">&ldquo;Jacobus, layman of Radowess, impregnated Tomane Marzca, a woman in Hostomicz, and often warned, does not want to stay with her nor marry her.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 148 [Record #499].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=148" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/150.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] M04** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here is the ` — slate: "a bottle of the abbey's own wine, better than anything an inn pours"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The giver's dialogue and the slate text promise 'a bottle of the abbey's own wine', but reward_groschen is 0 and reward_class is empty, so no item is actually transferred to Henry.)
  - *Current text:* "Bandits? Oh, merciful heavens. That's bad, but at least it isn't witchcraft. Thank you, friend. Here is the wine I promised."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Assign a valid wine item GUID (e.g., 'item_wine_quality') to reward_class.
  - **Option 5:** Change the dialogue and slate text to offer a non-material reward (like a blessing or mass).

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L02** (epistemic) at `npc_quest_text.log_started` (npc_quest_text.log_started): If the player skips the optional 'more' question, they never hear Father Gregory mention the bailiff. Yet the log_started explicitly states: 'Father Gregory fears Christine's gossip... will bring the bailiff down'.
  - *Proposed Rewrite:* "Father Gregory fears Christine's gossip about Andrew's new cow will get out of hand. He wants me to stand by the well and hear what she's saying."
- **[MINOR] L03** (bible_period) at `npc_quest_lines.agreed` (npc_quest_lines.agreed): Father Gregory gives directions using exact distance units and compass bearings ('a hundred paces south-east'), violating the narrative bible's rule on 1403 navigation.
  - *Proposed Rewrite:* "God bless you, friend. You'll find Andrew working his parcel right by the well. Just head past the market stalls from my door, you can't miss him."
- **[POLISH] L07** (epistemic) at `npc_quest_lines.lie` (npc_quest_lines.lie): Henry's blind lie matches Christine's hidden biography perfectly (complaining about her chores/knife). While plausible as a lucky guess, changing it prevents bleed from the writer's notes.
  - *Proposed Rewrite:* "She wasn't talking about Andrew at all. Just gossiping about the tanner's boy."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up expected sequence has an empty string, meaning Father Gregory stands silently before Henry opens the conversation.
  - *Proposed Rewrite:* "You look like a man who knows how to walk unnoticed. Might I have a word?"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses a generic fallback opener instead of responding to the priest organically.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "Is something troubling you, Father?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (npc_quest_lines.accept): `travel` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Henry uses the generic 'I'll help you' line. The accept should literally state what he is about to do for this context.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I can stand by the well and listen for you."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Father Gregory"]) --> Offer["Offer (travel)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Christine"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Epistemic bleed in log_started, missing item transfer in reward_class, and bad compass directions in dialogue. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Exposes the epistemic leak clearly (Henry knows about the bailiff without asking); missing reward transfer. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Epistemic bleed in log_started. The lie told fits perfectly but feels slightly metagamed given the target's actual hidden bio. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **MINOR_ISSUES** | Avoids the reward bug by keeping silent, but still suffers from the log_started epistemic leak shared by all paths. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Operates cleanly as an abandon branch, but still triggers the flawed log_started. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Gregory | `ksta_additive_man_16` | Old Kutna | `(2778.4, 942.9, 82.9)` | `#player:SetWorldPos({x=2778.4, y=942.9, z=82.9})` |
| **target** | Christine | `ksta_additive_woman_4` | Old Kutna | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Father Gregory:** *"God willing, you can help me. Christine whispers at the well about Andrew's new cow. I fear she'll cry witchcraft. Could you listen to her? I can't be seen prying, but I'd give you a bottle of abbey wine for it."*
3. **Pick Choice:** `"Why do you care so much about what one maidservant says?"` → **Henry:** *"Why do you care so much about what one maidservant says?"*
4. **Father Gregory:** *"She has the loudest voice in the parish. If she cries witchcraft, the bailiff will come, and the law is rarely merciful."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Father Gregory:** *"God bless you, friend. Just walk toward the Horse Market. You will find the well there, and Christine with it."*
7. **HUD Objective:** `Listen to Christine at the well.`
8. **Journal Entry:** *"Father Gregory fears Christine's gossip about Andrew's new cow will bring the bailiff down on the parish. He wants me to stand by the well and hear what she's saying."*
9. **World Action:** Walk within sight of Christine (arrogant).
10. **Journal Entry:** *"I stood by the well and heard Christine holding court. She's telling anyone who will listen that Andrew must be dealing with bandits to afford such a beast."*
11. **Opening Greeting (Father Gregory):** *"Walk steadfast, my son. Have you lingered by the well to hear what Christine says of Andrew's cow?"*
12. **Pick Choice:** `"She's telling everyone Andrew bought the cow from bandits in the woods."` → **Henry:** *"She's telling everyone Andrew bought the cow from bandits in the woods."*
13. **Father Gregory:** *"Bandits? Oh, merciful heavens. That's bad, but at least it isn't witchcraft. Thank you, friend. Here is the wine I promised."*
14. **Father Gregory:** *"If the bailiff hears bandit talk, he'll punish us. Andrew won't speak to me, but he's by the well and might tell a stranger about the cow. Learn the truth, and I'll say a mass for your dead next time I have the altar."*
15. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
16. **Father Gregory:** *"God bless you, friend. You'll find Andrew working his parcel right by the well. Just head a hundred paces south-east from my door, you can't miss him."*
17. **Journal Entry:** *"I went back to Father Gregory and told him what Christine was saying. He gave me a bottle of the abbey's wine for my trouble."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"She's telling everyone Andrew bought the cow fro…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why do you care so much about what one maidserva…"` → `"I'll help you."` → `"She wasn't talking about Andrew at all. Just com…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why do you care so much about what one maidserva…"` → `"I'll help you."` → `"I heard her, but what she said is her own busine…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why do you care so much about what one maidserva…"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest dbea5a2dfce7
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest dbea5a2dfce7 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest dbea5a2dfce7 --all-paths
```

