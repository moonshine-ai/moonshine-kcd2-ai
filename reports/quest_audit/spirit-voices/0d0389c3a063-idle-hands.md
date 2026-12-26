# Idle Hands (`0d0389c3a063`) — Score: **53.5 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Liquid Silver* (`spirit-voices`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`14/22` scripted sequences covered)
- **Follows**: `42b8784a319b` (on `truth|lied`)

## 1. Executive Summary & Scorecard

**Summary:** A straightforward and period-authentic conclusion to the 'Liquid Silver' arc, where Henry uncovers the mundane truth behind the 'spirit prophecies'. However, the scene suffers from an economic blocker on the bribe path (costing more than it rewards) and several jarring epistemic leaks where Henry and Thomas mention offscreen employers ('the butcher's farm', 'Prokop') that were never introduced in dialogue.

**Player Experience:** Catching the village pranksters is satisfying and fits the grounded 1403 tone perfectly. Unfortunately, if you try to bribe the prankster, you end up out of pocket, and if you threaten him, Henry starts citing facts about a butcher's farm he shouldn't know. A few fixes to the dialogue and reward math will make this a seamless micro-quest.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **53.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The plot follows logically from the predecessor scene, but the economy of the 'pay' branch is flawed (costing 10g to earn 8g), and Henry brings up unconnected details during threats. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Major epistemic breaches on the threaten path: Henry magically threatens Thomas with 'the butcher's farm' which is never mentioned by anyone, and Thomas mentions 'Prokop' out of nowhere. |
| **Voice & Journal Fluency** | **4 / 5** | Good overall pacing and class-appropriate vocabulary ('Sakra', 'daub'), but relies on generic stubs for the opener and accept lines, and is missing a walk-up greeting. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Real superstitions are treated mundanely and the tone is grounded. However, the directions use a compass bearing ('north-west') instead of pure landmarks. |
| **Fun, Stakes & Agency** | **4 / 5** | The prankster setup is solid, highly period-accurate, and provides a satisfying resolution to the herdsman's torment. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Liquid Silver*) | **`SYMPATHETIC`** | The scene successfully adapts the final confrontation of the 'Liquid Silver' source story. While it compresses the scope by omitting the stakeout and Mutt tracking, this is a sympathetic engine adaptation that preserves the core narrative beat: forcing the pranksters to confess to faking the prophecies. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The premise of pranksters counterfeiting nocturnal spirit voices perfectly aligns with the cited 14th-century fabliau tradition (e.g., Kaufringer) and Old Czech satires on credulity. The execution treats the superstition mundanely, exactly as required. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Heinrich Kaufringer, Gedichte (c. 1400) & Medieval Fabliau Tradition of Counterfeited Nocturnal Voices** (*Primary Period Work / Event*, c. 1350–1400 · Central European & Italian vernacular tales): Late-14th-century comic tales repeatedly feature pranksters crouching outside a gullible neighbour's shutter or bedroom at night to intone 'heavenly' or 'spirit' revelations.
  - *Citation:* Heinrich Kaufringer, Gedichte, ed. Karl Euling (1888; composed c. 1400 in neighboring Bavaria/Swabia); cf. Giovanni Boccaccio, Decameron IV.2 & VIII.9. — [Primary Edition](https://archive.org/details/bub_gb_M7ALAAAAIAAJ)
- **Old Czech satires (Hradec ms.) (#7123)** (*14th-c. Bohemian Archival Parallel*, c. 1340–1400 · Bohemia / Moravia): Old Czech *Desatero kázanie božie* (Hradec Manuscript, p. 56) on credulous belief in nocturnal signs and prophecies. (Archival summary: People break the first commandment by consulting old women for magical charms.)
  - *Citation:* Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 56 [Record #7123]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=56) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1409/60.jpg)
  - *Primary Excerpt (trans.):* "they do not hold God as God, when they seek magic from an old woman."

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
            <h3>Heinrich Kaufringer, Gedichte (c. 1400) &amp; Medieval Fabliau Tradition of Counterfeited Nocturnal Voices</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">c. 1350–1400 · Central European &amp; Italian vernacular tales</p>
          <p>Late-14th-century comic tales repeatedly feature pranksters crouching outside a gullible neighbour&#x27;s shutter or bedroom at night to intone &#x27;heavenly&#x27; or &#x27;spirit&#x27; revelations.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Heinrich Kaufringer, Gedichte, ed. Karl Euling (1888; composed c. 1400 in neighboring Bavaria/Swabia); cf. Giovanni Boccaccio, Decameron IV.2 &amp; VIII.9.</span>
            <span class="source-links"><a href="https://archive.org/details/bub_gb_M7ALAAAAIAAJ" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech satires (Hradec ms.) (#7123)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1340–1400 · Bohemia / Moravia</p>
          <p>Old Czech *Desatero kázanie božie* (Hradec Manuscript, p. 56) on credulous belief in nocturnal signs and prophecies. (Archival summary: People break the first commandment by consulting old women for magical charms.)</p>
          <blockquote class="source-quote">&ldquo;they do not hold God as God, when they seek magic from an old woman.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 56 [Record #7123].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=56" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1409/60.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (reward_world) at `npc_quest_lines.pay_groschen` (pay_groschen vs reward_groschen): Henry pays 10 groschen on the `pay` path but is only rewarded 8 groschen at the end, meaning the player loses money for completing the quest via bribery.
  - **Option 1:** Reduce `pay_groschen` to 4 so the player still profits.
  - **Option 2:** Increase `reward_groschen` to 15 to cover the bribe and leave a profit.

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] L02** (epistemic) at `npc_quest_lines.threaten` (P3.13 / P4.11): Henry threatens to tell 'the butcher's farm', but no one has mentioned a butcher's farm in the dialog. Henry magically knows Jan works for a butcher or that Thomas fears them.
  - *Proposed Rewrite:* "Tell me what you know, or I'll go to the master of your shaft and tell him what his miners do instead of sleeping."
- **[MAJOR] L03** (epistemic) at `npc_quest_lines.threaten_no` (P3.14): Thomas mentions 'Prokop's hand is useless', which relies on the unearned 'butcher's farm' context from the threaten line.
  - *Proposed Rewrite:* "Go on then! He barely pays us enough to eat, let alone care what we do in the dark. I'm not afraid of him."
- **[MINOR] L04** (epistemic) at `npc_quest_lines.persuade_yes` (P1.12 / P2.10): Thomas drops 'Prokop will kill us' without Henry knowing who Prokop is, and Henry doesn't react.
  - *Proposed Rewrite:* "Alright, keep your voice down! It's me and the lads. We whisper through the daub to scare him when we're bored. We'll be flogged if the bailiff finds out."
- **[POLISH] L08** (bible_period) at `npc_quest_lines.agreed` (P1.06): Uses 'north-west' as a map direction, which violates the rule against using compass bearings alone.
  - *Proposed Rewrite:* "Praise the saints. You'll find him right by the tavern in the village. Just look for the loudest drunk."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty string, so the giver stares silently.
  - *Proposed Rewrite:* "Ay, lad! Have you had a moment to think about Thomas?"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses generic fallback `opener` ('Is there anything I can help you with?') instead of reacting to the pre-established context.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You wanted me to speak with this Thomas about the voices?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (M03): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — `ask` quest has no custom Henry `accept` line.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll ask him what he knows, but I won't promise he'll answer."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Jan"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Thomas"]
    Target -- "persuade" --> TurnIn["Return to Jan"]
    Target -- "threaten" --> TurnIn["Return to Jan"]
    Target -- "pay" --> TurnIn["Return to Jan"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Thomas drops 'Prokop' without context in persuade_yes. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same epistemic drop of 'Prokop' as canonical_full. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Epistemic breach on threaten and threaten_no regarding the butcher's farm. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **BROKEN** | Epistemic breach on threaten regarding the butcher's farm. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Economy blocker: Henry pays 10 groschen but is only rewarded 8 groschen. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Clean lie path. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Clean quiet path. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Clean target dead path. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean abandon path. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Jan | `kmis_man_31` | Miskowitz | `(1575.7, 2000.3, 146.4)` | `#player:SetWorldPos({x=1575.7, y=2000.3, z=146.4})` |
| **target** | Thomas | `kmis_man_29` | Miskowitz | `(1503.0, 2003.9, 146.1)` | `#player:SetWorldPos({x=1503.0, y=2003.9, z=146.1})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Jan:** *"Whatever the truth of those barrels, Thomas laughs the loudest at me in the tavern. He might know something of these voices. Please ask him, because he'll break my jaw if I try. I'll pay you."*
3. **Pick Choice:** `"Why would this Thomas want to torment you?"` → **Henry:** *"Why would this Thomas want to torment you?"*
4. **Jan:** *"I don't know! He came back from the campaign angry at the world. He drinks hard, and I suppose a poor herdsman is just an easy mark for him."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Jan:** *"Praise the saints. You'll find him right by the tavern in the village, a short walk to the north-west from here. Just look for the loudest drunk."*
7. **HUD Objective:** `Find out what Thomas knows about the voices.`
8. **Journal Entry:** *"Jan wants me to find out what Thomas the miner knows about the spirits whispering outside his hut."*
9. **Pick Choice:** `"Jan sent me. I want to know the truth about the spirits whispering outside his hut."` → **Henry:** *"Jan sent me. I want to know the truth about the spirits whispering outside his hut."*
10. **Thomas:** *"Spirits? I know nothing of any spirits! Jan has just lost his wits from sleeping out in the freezing damp."*
11. **Pick Choice:** `"Jan might fetch the bailiff. If the watch starts asking who creeps around his hut at night, it'll mean trouble for you."` → **Henry:** *"Jan might fetch the bailiff. If the watch starts asking who creeps around his hut at night, it'll mean trouble for you."*
12. **Thomas:** *"Alright, keep your voice down! It's me and the lads. We whisper through the daub to scare him when we're bored. Prokop will kill us if he finds out."*
13. **Journal Entry:** *"Thomas admitted that he and his drinking mates are the spirits whispering outside Jan's hut to scare the poor herdsman."*
14. **Opening Greeting (Jan):** *"Christ almighty, lad. Have you asked Thomas about them spirits yet? I reckon I'll go mad if I don't know soon."*
15. **Pick Choice:** `"Thomas and his friends are sneaking under your window to whisper those prophecies."` → **Henry:** *"Thomas and his friends are sneaking under your window to whisper those prophecies."*
16. **Jan:** *"Men... it was just cruel men all along. Sakra, I knew it! Thank you, friend, here is your coin. Now I must think on what's to be done."*
17. **Journal Entry:** *"I told Jan that Thomas and his friends were the ones sneaking around his hut at night. He paid me and immediately started muttering about what to do."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Jan sent me. I want to know the truth about the …"` → `"Jan might fetch the bailiff. If the watch starts…"` → `"Thomas and his friends are sneaking under your w…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why would this Thomas want to torment you?"` → `"I'll help you."` → `"Jan sent me. I want to know the truth about the …"` → `"Jan might fetch the bailiff. If the watch starts…"` → `"Tell me what you know, or I'll go to the butcher…"` → `"Thomas and his friends are sneaking under your w…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why would this Thomas want to torment you?"` → `"I'll help you."` → `"Jan sent me. I want to know the truth about the …"` → `"Tell me what you know, or I'll go to the butcher…"` → `"Thomas and his friends are sneaking under your w…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why would this Thomas want to torment you?"` → `"I'll help you."` → `"Jan sent me. I want to know the truth about the …"` → `"Here's a purse for your trouble. Just tell me wh…"` → `"Thomas and his friends are sneaking under your w…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why would this Thomas want to torment you?"` → `"I'll help you."` → `"Thomas swears he has nothing to do with it. He t…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why would this Thomas want to torment you?"` → `"I'll help you."` → `"Jan sent me. I want to know the truth about the …"` → `"Jan might fetch the bailiff. If the watch starts…"` → `"I found out, but I'm keeping it to myself."`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Thomas is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why would this Thomas want to torment you?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 0d0389c3a063
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 0d0389c3a063 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 0d0389c3a063 --all-paths
```

