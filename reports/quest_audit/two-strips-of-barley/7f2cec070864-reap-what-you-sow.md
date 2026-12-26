# Reap What You Sow (`7f2cec070864`) — Score: **49.0 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Reap What You Sow* (`two-strips-of-barley`) | **Kind**: `travel` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `5` (`9/12` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** Reap What You Sow is a grounded, slice-of-life peasant dispute drawn directly from primary historical records of usurious barley-sowing arrangements. The engine adaptation to condense the 'hear both sides' structure into a silent observation errand is a well-considered sympathetic concession to world limits. However, the scene mechanically breaks in execution: the feasibility notes require Henry to observe Paul during his 'hoeing window,' but Paul's daily routine contains no field work, and Walter's directions fail to tell the player what time of day to go. Additionally, the minimal exposition path suffers from a minor epistemic bleed.

**Player Experience:** The player is drawn into a believable, petty neighborly grudge with real economic stakes. The setup and dialogue feel highly authentic to the period. However, without knowing *when* to check the field, players will be forced to guess or camp at the marker. If they do find Paul, they are rewarded with a lore-friendly rumor about the local economy rather than generic coin, which is a nice immersive touch. Unfortunately, the underlying schedule error makes the actual stakeout impossible without human intervention.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **22.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.3** | 30.0 |
| Character Voice & 1403 Period Craft | **18.4** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **49.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The premise is solid, but the quest's mechanical dependencies (time-restricted field observation) clash fatally with the NPC routines. The script demands an action that the world's ground truth does not support. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Mostly clean, but the canonical_minimal_expo path forces an epistemic bleed right at the start: Henry's journal knows he is looking for 'barley' even if the player skips the optional question where Walter mentions it. |
| **Voice & Journal Fluency** | **4 / 5** | Journals are concise, dry, and wryly observant ('having clearly planted much more than his fair share'). Minor deductions for the use of the overly legalistic word 'leasehold' in Henry's internal logs, and the generic placeholder walk-ups. |
| **1403 Bohemia & Bible Fit** | **3 / 5** | High marks for the core usury and land stakes. Major deduction because directions lack the required time-of-day landmarking (e.g., 'in the morning'). |
| **Fun, Stakes & Agency** | **3 / 5** | The stakes are mundane but real. The inability to actually speak to the target makes it a passive experience, though the option to lie to Walter and walk away with the reward maintains good player agency. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Reap What You Sow*) | **`SYMPATHETIC`** | The original source story allows Henry to speak with the neighbor (Paul) and hear his side or deliver the priest's threat. The quest omits this entirely in favor of a silent 'travel/look' mechanic. Given the explicit Feasibility notes outlining this engine/world-limit adaptation, this is treated as a sympathetic editorial judgment to keep the quest scoped properly. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Accurately represents late 14th/early 15th-century Bohemian debt practices (lending in exchange for sown land strips instead of pure monetary interest) and the subsequent parish accusations of usury, perfectly matching the provided 1379-1382 citation from the Prague archdeaconry. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): the `travel`/look errand as emitted: the marker sits on the neighbour, the `look` completes only in his hoeing window (`Calendar.GetWorldHourOfDay` against `npc_routine`), and the return is tell / lie. The field is whichever one his routine puts him in, and the offer must name the real hours. The number of strips is dialogue, not something the player counts.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Visitation 1379–82 (#728)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Pchery (Pcher)): The parish priest testifies that Marziko of Saky lends money to people on the condition that they allow him to sow two or three measures of grain in their fields as a form of usury. The vicar also reports him for usury.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 230 [Record #728]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=230) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/232.jpg)
  - *Primary Excerpt (trans.):* "Sir Johannes, priest there in the 20th year, questioned says, that the aforesaid lends money to men, so that they give to him in their fields to sow two or three strichs of some grain in the name of usury."
- **Visitation 1379–82 (#1176)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Krtely (Krtna)): The priest Peter reports that locals lend money on the condition that the debtor sows a measure of barley for them as interest. When he cited some parishioners to the Prague official for this illicit contract, the official rebuked the priest for harassing people and declared it was not usury.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 327 [Record #1176]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=327) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/329.jpg)
  - *Primary Excerpt (trans.):* "there are some in his parish who lend one sexagena of groschen under such a condition that the debtor sows a mutually agreed measure (strych) of barley in the name of usury; and he says that he had cited some of the said laymen on account of such illicit co..."
- **Moravian summonses 1374–1411 (#4918)** (*Direct Bohemian Archival Record*, 1398 · Chudobín, Měrotín (Chudobin, Mezicz)): Before arbitration finished, Benessius de Chudobin had the disputed meadows mowed, so the commissioner Wilhelmus arrested Vlricus's man, his cart, horses, and scythe.
  - *Citation:* Brandl, Vincencz, Libri citationum et sententiarum, seu, Knihy půhonné a nálezové. Tomus I (1872), p. 92 [Record #4918]. — [Primary Edition](https://www.rbmonline.cz/portal/book/803?lpage=92) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/803/101.jpg)
  - *Primary Excerpt (trans.):* "Benessius de Chudobin not waiting for the arbitration of good men, to whom they had come from both sides, procured to mow the grasses in the same meadows, about which the matter between them is turned, and there Wilhelmus the true commissioner arrested the..."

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
            <h3>Visitation 1379–82 (#728)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Pchery (Pcher)</p>
          <p>The parish priest testifies that Marziko of Saky lends money to people on the condition that they allow him to sow two or three measures of grain in their fields as a form of usury. The vicar also reports him for usury.</p>
          <blockquote class="source-quote">&ldquo;Sir Johannes, priest there in the 20th year, questioned says, that the aforesaid lends money to men, so that they give to him in their fields to sow two or three strichs of some grain in the name of usury.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 230 [Record #728].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=230" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/232.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#1176)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Krtely (Krtna)</p>
          <p>The priest Peter reports that locals lend money on the condition that the debtor sows a measure of barley for them as interest. When he cited some parishioners to the Prague official for this illicit contract, the official rebuked the priest for harassing people and declared it was not usury.</p>
          <blockquote class="source-quote">&ldquo;there are some in his parish who lend one sexagena of groschen under such a condition that the debtor sows a mutually agreed measure (strych) of barley in the name of usury; and he says that he had cited some of the said laymen on account of such illicit contracts before the o...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 327 [Record #1176].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=327" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/329.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Moravian summonses 1374–1411 (#4918)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1398 · Chudobín, Měrotín (Chudobin, Mezicz)</p>
          <p>Before arbitration finished, Benessius de Chudobin had the disputed meadows mowed, so the commissioner Wilhelmus arrested Vlricus&#x27;s man, his cart, horses, and scythe.</p>
          <blockquote class="source-quote">&ldquo;Benessius de Chudobin not waiting for the arbitration of good men, to whom they had come from both sides, procured to mow the grasses in the same meadows, about which the matter between them is turned, and there Wilhelmus the true commissioner arrested the man of Vlricus, the...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Brandl, Vincencz, Libri citationum et sententiarum, seu, Knihy půhonné a nálezové. Tomus I (1872), p. 92 [Record #4918].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/803?lpage=92" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/803/101.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.npc_routine` (Cast & Daily Routines): The Feasibility note relies on Paul being in his 'hoeing window' for the objective script to fire. However, Paul's routine ONLY lists sleeping, eating, cooking, loitering, and milling. He has no field or hoeing schedule, making the travel/look condition unmeetable.
  - **Option 1:** Add a morning field/hoeing behavior to Paul's daily schedule array (e.g., 07:00-11:00 field@location).
  - **Option 2:** Change the quest script to trigger merely on proximity to Paul wherever he is, removing the time restriction.

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.agreed` (P1.06 / P2.04 / P3.06): The Feasibility note dictates the quest relies on 'Calendar.GetWorldHourOfDay' during the target's hoeing window. However, Walter's directions fail to tell the player *when* to go check the field.
  - *Proposed Rewrite:* "Good lad. He's out in the meadow every morning. From my door, just walk past the well and keep going a short way down the slope."
- **[MAJOR] L03** (epistemic) at `npc_quest_text.offer` (P2.02 / P2.06): On the minimal exposition path, Walter never mentions barley (only 'rotted seed' and 'stealing my land'), but Henry's journal magically logs that he is looking for 'sown with barley'.
  - *Proposed Rewrite:* "By Christ's wounds, Paul is stealing my land! I won't face him in the meadow just to watch him hoe my rotted seed into his barley strips. Go see how much he's planted. I'll tell you who's hiring this month, who pays on the day and who pays late."
- **[POLISH] L04** (voice_fluency) at `npc_quest_text.log_giver_dead` (DESC / DEAD.01): The term 'leasehold' sounds slightly formal/legalistic for Henry's journal. A peasant would just say 'land' or 'field'.
  - *Proposed Rewrite:* "Walter died, which means I won't be finding out which foreman pays on the day. I suppose his land is the Lord's problem now."
- **[POLISH] L05** (voice_fluency) at `npc_quest_text.log_started` (P1.08 / P2.06 / P3.08): Use of 'leasehold' in Henry's initial journal log; recommend swapping to 'field'.
  - *Proposed Rewrite:* "Walter the farmer wants me to see how much of his field Paul has sown with barley, since he refuses to go himself."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Empty walk-up string leaves the NPC staring silently before the interaction menu opens.
  - *Proposed Rewrite:* "Over here, lad! You look like a man with eyes in his head."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Generic default opener fails to acknowledge Walter's frustrated demeanor.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You seem angry about something."
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (M03): `travel` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Generic default accept instead of contextually agreeing to 'travel/look'.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll go and take a look for you."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Walter"]) --> Offer["Offer (travel)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Paul"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Fails mechanically because Paul's daily routine ('milling', 'cooking', 'eating') entirely lacks the field/hoeing behavior required for the travel observation script to fire. Path also lacks the time-of-day clue in dialogue. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Same mechanical failure as canonical_full, plus an epistemic bleed where Henry's journal knows about 'barley' despite Walter never mentioning it on this branch. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Does not require traveling to the broken target schedule, making it fully playable. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **BROKEN** | Requires completing the unmeetable observation condition on Paul. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Resolves properly without engaging the broken mechanics. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Walter | `klor_man_21` | Lorec | `(3387.9, 955.2, 40.1)` | `#player:SetWorldPos({x=3387.9, y=955.2, z=40.1})` |
| **target** | Paul | `klor_man_19` | Lorec | `(3390.1, 953.3, 40.2)` | `#player:SetWorldPos({x=3390.1, y=953.3, z=40.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Walter:** *"By Christ's wounds, Paul is stealing my land! I won't face him in the barn just to watch him gloat over my rotted seed. Go see what he's doing. I'll tell you who's hiring this month, who pays on the day and who pays late."*
3. **Pick Choice:** `"Why is he planting your field in the first place?"` → **Henry:** *"Why is he planting your field in the first place?"*
4. **Walter:** *"I needed coin for my hearth tax, so I let him sow two strips. Now Father Maresh calls it usury and has barred us both from confession."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Walter:** *"Good lad. He's out in the meadow. From my door, just walk past the well and keep going a short way down the slope."*
7. **HUD Objective:** `See how much barley Paul planted.`
8. **Journal Entry:** *"Walter the farmer wants me to see how much of his leasehold Paul has sown with barley, since he refuses to go himself."*
9. **World Action:** Walk within sight of Paul (arrogant).
10. **Journal Entry:** *"I went to the field and saw Paul hoeing away with a smug look, having clearly planted much more than his fair share."*
11. **Opening Greeting (Walter):** *"Sakra, what's taking so long? Have you had a look at Paul's fields yet, or is he still laughing at my ruin?"*
12. **Pick Choice:** `"He's out there hoeing the whole field, looking mighty pleased with himself."` → **Henry:** *"He's out there hoeing the whole field, looking mighty pleased with himself."*
13. **Walter:** *"Bloody hell, I knew it! The greedy bastard. Well, as promised: the cooper pays on the day, but avoid the smith."*
14. **Journal Entry:** *"I told Walter that Paul planted nearly the whole field, and he told me which tradesman pays on the day as promised."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"He's out there hoeing the whole field, looking m…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why is he planting your field in the first place…"` → `"I'll help you."` → `"He only sowed a small patch. The rest of the fie…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why is he planting your field in the first place…"` → `"I'll help you."` → `"I saw him, but what he's doing is his own busine…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why is he planting your field in the first place…"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 7f2cec070864
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7f2cec070864 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7f2cec070864 --all-paths
```

