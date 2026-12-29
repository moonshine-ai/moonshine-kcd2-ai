# Liquid Silver (`42b8784a319b`) — Score: **68.2 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Liquid Silver* (`spirit-voices`) | **Kind**: `travel` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `5` (`10/15` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** This quest serves as an excellent, grounded first link in a multi-part chain, adapting the 'Liquid Silver' source story by having Henry act as a scout to test one of the midnight prophecies. The mundane explanation (a cruel prank by local miners) and the off-screen stakes are handled well. However, the scene suffers from two severe epistemic blockers in the NPC metadata: both Jan and Amice's freeform `card` personas prematurely reveal their secrets, completely spoiling the quest premise and the twist before the player even begins. Additionally, there is a minor narrative gap during hand-in where Jan blames the devil but then immediately pivots to suspecting his mortal bullies.

**Player Experience:** Players will enjoy the creepy but grounded premise of a superstitious shepherd hearing voices. The task is a simple, frictionless observation loop that pays off the 'mundane truth behind superstition' rule: Amice is indeed acting nervously, but it is due to hidden loot rather than magic barrels. The divergent path where lying to Jan terrifies him and correctly truncates the quest chain is a great touch of agency.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **68.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The narrative structure and branching consequences (especially the lie cutting off the follow-up quest) are strong. The only flaw is Jan's jarring pivot from concluding the false prophecy is 'a trick of the devil' to immediately suspecting his mortal bullies. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | The scripted quest paths are exceptionally clean (skipping the optional 'more' node does not cause continuity errors). However, the UNGATED freeform bio cards bleed massive spoilers, destroying the epistemic integrity of the premise. |
| **Voice & Journal Fluency** | **5 / 5** | Dialogue is wry, grounded, and fits the peasant/tavern register beautifully. Henry's literal responses and dry journal entries match the KCD2 bible perfectly. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Strictly adheres to the 'superstition is sincere, explanation is mundane' rule. Utilizes geographic landmarks and period-appropriate rewards (a valuable rumour about a sympathetic master) seamlessly. |
| **Fun, Stakes & Agency** | **4 / 5** | A highly engaging setup that rewards the player for paying attention to mundane details. The 'travel' mechanic is used smartly to allow passive observation without forcing a confrontation. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Liquid Silver*) | **`SYMPATHETIC`** | A superb example of sympathetic scope compression. Rather than compressing the entire 'fake prophecy / dog tracking / stakeout' arc into one dense scene, the writer has cleanly split it: this quest handles the scouting of the prophecy, naturally hooking into a separate quest to confront Thomas the miner. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The nocturnal voices prank perfectly mirrors late medieval comic fabliaux (like the poems of Heinrich Kaufringer and Decameron tales) and Bohemian sermons lamenting credulous peasant belief in such nightly portents. |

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

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Both cast members suffer from major freeform persona leaks and broken daily schedules. Jan's card reveals he already knows the voices are a prank, contradicting his terrified quest dialogue. Amice's card unconditionally exposes her stolen Hungarian silver. Furthermore, Amice is missing AI routines for 23 hours of the day, and Jan's farming routine clashes with his herdsman bio.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Jan (`kmis_man_31`) | herdsman | labourer (~228g): headwear: Simple hood | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |
| **target** | Amice Tanner (`kpri_woman_10`) | bartender | villager_or_trade (~60g): clothes: Work dress; headwear: Bonnet | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L04** (npc_bio) at `npc_quest_lines.npc_routine` (Amice_Daily_Schedule): Amice Tanner only has AI routines scheduled from 07:00 to 08:00. For the remaining 23 hours of the day, she has no schedule and will likely break or stand idle.
  - **Option 1:** Update Amice's routine in the database to cover the full tavern shift (e.g., 08:00-24:00 serving, 00:00-07:00 sleeping).
  - **Option 2:** Recast Amice to a different tavern maid with a complete working schedule.
- **[MAJOR] L05** (npc_bio) at `npc_quest_lines.npc_routine` (Jan_Daily_Schedule): Jan is a herdsman whose bio explicitly states he takes sheep up the hill from dawn till dusk, but his scheduled routines are woodwork and farming at a peasant parcel.
  - **Option 1:** Add a sheep-tending routine for Jan on a nearby Miskowitz pasture node.
  - **Option 2:** Adjust his bio and dialogue to reflect that he tends the butcher's farmyard animals locally rather than taking a flock up the hill.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[BLOCKER] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kmis_man_31].card` (npc_person[kmis_man_31].card): Jan's card states he already knows the prophecies are false and suspects Thomas, entirely ruining the quest premise where he believes they are real spirits and wants Henry to check.
  - *Proposed Bio Update:* "You stutter slightly when strangers speak to you, and you wring your hands together, staring at your boots. You hear voices whispering outside your hut at night, prophesying strange things. You are terrified they might be devils, but you hope they are angels. One voice said your cousin Amice's ale barrels pour liquid silver. If someone asks what is wrong, you beg them to go watch Amice's taps to see if the prophecy is true, because you are too afraid of the village lads mocking you to go yourself."
- **[BLOCKER] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kpri_woman_10].card` (npc_person[kpri_woman_10].card): Amice's card tells her to explicitly refuse to answer questions 'about silver'. This tells the player she is hiding real silver, spoiling the mundane twist that she is nervous about stolen loot rather than liquid silver.
  - *Proposed Bio Update:* "You speak loudly, as if trying to be heard over a tavern crowd, and you swear like a camp follower. You wipe your hands on your apron when you talk. You are terrified of the bailiff finding out what you did on the campaign trail, and are always looking nervously over your shoulder. You want nothing to do with your loud cousins in Miskowitz. If someone asks what is wrong, you tell them to mind their own business and aggressively shut down any questions."
- **[MAJOR] L03** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.thanks` (P1.14): When Henry reports there is no liquid silver, Jan concludes it's 'a trick of the devil'—but then immediately pivots to suspecting Thomas the miner in the next breath. He needs to realize it's a mortal trick to justify suspecting Thomas.
  - *Proposed Rewrite:* "No silver? Then the voices were lying! Christ, if they aren't angels or devils, maybe it's just someone playing a cruel trick... Thank you, friend. Go see the German master at the upper shafts, he takes anyone."
- **[POLISH] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kmis_man_31:amice_barrels].text` (npc_knowledge[kmis_man_31:amice_barrels].text): Jan's knowledge text uses the id-literal 'Pritoky' instead of the correctly anglicized 'Pschitoky' used in the main quest text.
  - *Proposed Bio Update:* "One of the spirits said Amice Tanner's ale barrels pour liquid silver, over in Pschitoky! I need to know if it's true. If it is, I'm not mad. But I can't go. If they see me, they'll laugh even harder."
- **[POLISH] L07** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kmis_man_31->kpri_woman_10].text` (npc_opinion[kmis_man_31->kpri_woman_10].text): Jan's opinion text uses 'Pritoky' instead of the properly localized 'Pschitoky'.
  - *Proposed Bio Update:* "She's our cousin, over in Pschitoky. I haven't seen her in years, but she works the taps at the inn there."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Jan"]) --> Offer["Offer (travel)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Amice Tanner"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Clean execution, but Jan's logic leap from 'it's the devil' to 'Thomas did it' in the final thanks node is slightly jarring. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Epistemically sound; Henry learns of Thomas organically at the end even if he skipped the initial questions. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | A highly satisfying consequence: Henry's lie terrifies Jan into believing she is a witch, naturally aborting the chain to investigate Thomas. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Henry keeps his findings to himself and logically loses the rumour reward. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean, standard exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Jan | `kmis_man_31` | Miskowitz | `(1575.7, 2000.3, 146.4)` | `#player:SetWorldPos({x=1575.7, y=2000.3, z=146.4})` |
| **target** | Amice Tanner | `kpri_woman_10` | Pritoky | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Jan):** *"Ay, stranger! Could you do a favour for a desperate man?"*
2. **Pick Choice:** `"You look like you haven't slept in a week. What's wrong?"` → **Henry:** *"You look like you haven't slept in a week. What's wrong?"*
3. **Jan:** *"Voices in the dark said my cousin Amice pours liquid silver from her ale barrels in Pschitoky! I can't go look without the lads mocking me, but if you watch her taps for me, I'll make it worth your while."*
4. **Pick Choice:** `"Why do you think these spirits chose to speak to you?"` → **Henry:** *"Why do you think these spirits chose to speak to you?"*
5. **Jan:** *"I don't know! I'm just a simple herdsman. But Thomas and the young miners call me a seer and laugh at me, and I can't bear it anymore."*
6. **Pick Choice:** `"I'll go watch her taps for you."` → **Henry:** *"I'll go watch her taps for you."*
7. **Jan:** *"Praise be. Thank you, friend. When you get back, I'll tell you which master takes on strangers. You'll find her over at the Wagoners' Inn in Pschitoky, just follow the cart track past the shrine."*
8. **HUD Objective:** `Watch Amice Tanner at the inn in Pschitoky.`
9. **Journal Entry:** *"Jan the herdsman thinks his cousin Amice pours liquid silver from her ale barrels in Pschitoky. I promised to watch her taps to see if his spirit voices spoke true."*
10. **World Action:** Walk within sight of Amice Tanner (nervous).
11. **Journal Entry:** *"I watched Amice working the taps at the inn. She was pouring ordinary ale and looking nervously over her shoulder, but there was no silver to be seen."*
12. **Opening Greeting (Jan):** *"Ay ay, fellah. Did you watch Amice's taps in Pschitoky yet? The voices are driving me mad, heh heh."*
13. **Pick Choice:** `"I watched her drawing the ale. There was no silver at all, Jan, just ordinary ale."` → **Henry:** *"I watched her drawing the ale. There was no silver at all, Jan, just ordinary ale."*
14. **Jan:** *"Praise be, so it's just a trick of the devil after all. Thank you, friend. Go see the German master at the upper shafts, he takes anyone."*
15. **Jan:** *"Whatever the truth of those barrels, Thomas laughs the loudest at me in the tavern. He might know something of these voices. Please ask him, because he'll break my jaw if I try. I'll pay you."*
16. **Pick Choice:** `"I'll find Thomas at the tavern and ask what he knows about those voices."` → **Henry:** *"I'll find Thomas at the tavern and ask what he knows about those voices."*
17. **Jan:** *"Praise the saints. You'll find him right by the tavern in the village, a short walk to the north-west from here. Just look for the loudest drunk."*
18. **Journal Entry:** *"I told Jan his cousin was only pouring weak beer. He gave me the name of a master who hires strangers without asking questions, just as he promised."*
19. **HUD Objective:** `[Chained Follow-Up Quest `0d0389c3a063` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you haven't slept in a week. What'…"` → `"I'll go watch her taps for you."` → `"I watched her drawing the ale. There was no silv…"` → `"I'll find Thomas at the tavern and ask what he k…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like you haven't slept in a week. What'…"` → `"Why do you think these spirits chose to speak to…"` → `"I'll go watch her taps for you."` → `"The spirits spoke true. I saw her pouring liquid…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like you haven't slept in a week. What'…"` → `"Why do you think these spirits chose to speak to…"` → `"I'll go watch her taps for you."` → `"I watched her, but what I saw is my own business…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you haven't slept in a week. What'…"` → `"Why do you think these spirits chose to speak to…"` → `"I'll go watch her taps for you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 42b8784a319b
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 42b8784a319b --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 42b8784a319b --all-paths
```

