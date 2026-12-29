# Idle Hands (`0d0389c3a063`) — Score: **47.5 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Liquid Silver* (`spirit-voices`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `8` (`13/21` scripted sequences covered)
- **Follows**: `42b8784a319b` (on `truth|lied`)

## 1. Executive Summary & Scorecard

**Summary:** The scene successfully adapts the 'Liquid Silver' fabliau prank into a tight conversational confrontation, remaining highly sympathetic to the source's spirit. However, the execution is hampered by a blocker in conversational stitching (verbatim repetition from the predecessor scene), a major LLM card spoiler that ruins the giver's terror, and a world-logic mismatch where the target 'miner' runs pickaxe animations at the village town hall.

**Player Experience:** Play begins awkwardly as Jan repeats the exact same paragraph he delivered to close the previous quest. Henry tracks down Thomas, who is meant to be a miner but is bafflingly swinging a pickaxe at the Miskowitz Rathaus. Depending on his approach, Henry either passes a clean persuasion check or threatens Thomas with bringing in 'the butcher'—a character neither Henry nor the player has heard of, who died five years ago. Handing the truth back to Jan feels satisfying and wry, but the visible mechanical seams heavily drag down the immersion.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **47.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The straightforward confrontational plot works, but internal contradictions (threatening to tell a dead butcher, fearing a man with a crushed hand) create noticeable logic gaps. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | A catastrophic loop of conversational stitching from the predecessor scene, an LLM card that spoils the quest premise before it begins, and an unearned epistemic leak in the 'threaten' node. |
| **Voice & Journal Fluency** | **4 / 5** | The dialogue uses appropriate earthly KCD2 phrasing ('Sakra', 'lost his wits') and Henry's journals are typically dry and observant. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent mundane explanation for a superstitious fear and solid period references to the levy, though marred by the engine-level routine bug implying a localized mine at the town hall. |
| **Fun, Stakes & Agency** | **3 / 5** | A simple 'go talk and pass a check' task. It lacks the mechanical tracking elements of the source story, though extracting the truth from the bully remains satisfying. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Liquid Silver*) | **`SYMPATHETIC`** | The quest successfully captures the core punchline—local lads crouching under the window to fake spirit voices to torment a gullible neighbor—while cleanly compressing the more complex nocturnal stakeout and dog tracking from the source story into a tight dialogue confrontation. This is good editorial judgment. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The prank closely mirrors late 14th-century fabliau traditions (such as Kaufringer's poems) of mocking credulous locals, and the reference to returning angry from 'the levy' after seeing 'the Hungarians' is a perfectly accurate nod to Sigismund's 1402-1403 incursions into Bohemia. |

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

Jan's card fatally spoils the quest by telling the LLM he already knows the prophecies are false. Thomas's routine mismatches his miner bio by performing mining animations in the village square, and his card fears violence from a man explicitly established to have a crushed hand.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Jan (`kmis_man_31`) | herdsman | labourer (~228g): headwear: Simple hood | **`UPDATE_BIO`** | Card contains a pre-quest spoiler explicitly stating he knows the prophecies are fake, completely destroying the quest premise where he is terrified they are real demons. |
| **target** | Thomas (`kmis_man_29`) | varlet *(routine: miner)* | labourer (~159g): bareheaded | **`RECAST_NPC`** | His routine is `mining` at the village town hall hub, which is an animation and logic clash, and his card fears physical violence from Prokop, who is established in Jan's bio to have a crushed hand. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L03** (reward_world) at `npc_quest_lines.npc_routine` (npc_routine (Thomas)): Thomas is billed as a miner, but his engine routine is executing `mining` actions at `kmis_areaRathausHub_2`, meaning he plays pickaxe animations in the middle of the village town hall all day.
  - **Option 1:** Move Thomas's daytime routine coordinates to an actual Kuttenberg mine shaft.
  - **Option 2:** Change his routine trade to 'farming' or 'woodwork' so he performs correct animations in the village, recasting him locally and removing 'miner' from his titles.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[BLOCKER] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` (npc_quest_lines.greet_offer): greet_offer, opener, offer, and accept are verbatim copy-pastes of the predecessor scene's closing exchange. Since this quest triggers sequentially, Henry and Jan repeat the exact same paragraph they just said to each other.
  - *Proposed Rewrite:* "Aye, thank you! Like I said, he laughs the loudest at me in the tavern. I'm certain he knows something. Please, find out what it is. I'll pay you."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kmis_man_31].card` (npc_person[kmis_man_31].card): Jan's card prompts the LLM that 'You recently learned that the prophecies... were false'. This destroys the entire quest premise before it starts, as Jan is supposed to be terrified that they are real demons and has engaged Henry to find out.
  - *Proposed Bio Update:* "You stutter slightly when strangers speak to you, and you wring your hands together, staring at your boots. You hear 'prophecies' whispered outside your hut at night. You fear they are demons, and it is driving you mad. Thomas laughs the loudest at you in the tavern, so you suspect he might know something, but you are too terrified to ask him yourself, as he is a cruel bully who might break your jaw. When asked what is wrong, you beg the player to go ask Thomas what he knows about the voices."
- **[MAJOR] L04** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.threaten` (npc_quest_lines.threaten): Henry magically knows to reference 'the butcher's farm' here, a detail Jan only reveals in off-path free-chat. Thomas then begs Henry not to tell the butcher, but the butcher actually died five years ago according to the off-screen bios.
  - *Proposed Rewrite:* "Tell me what you know right now, or I'll knock those grinning teeth down your throat."
- **[MINOR] L05** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.threaten_yes` (npc_quest_lines.threaten_yes): Fixes the response to the newly revised physical threat, removing the absurd plea not to inform the long-dead butcher.
  - *Proposed Rewrite:* "Alright, keep your fists to yourself! Me and my mates whisper the prophecies to frighten him. It's just a jest, don't break my jaw!"
- **[MINOR] L06** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.persuade_yes` (npc_quest_lines.persuade_yes): Thomas says 'Prokop will kill us if he finds out'. However, Jan's bio knowledge establishes earlier that Prokop has a crushed hand and is incapable of fighting anyone.
  - *Proposed Rewrite:* "Alright, keep your voice down! It's me and the lads. We whisper prophecies through the daub to scare him when we're bored. Just don't tell the bailiff, I can't afford a fine."
- **[MINOR] L07** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kmis_man_29].card` (npc_person[kmis_man_29].card): Thomas's card also claims he is terrified 'Prokop will find out and break your jaw', sharing the same contradiction about Prokop's crushed hand.
  - *Proposed Bio Update:* "You speak quickly, throwing in 'Sakra' whenever you make a point, and you lean in close to whoever you are talking to. You are keeping a secret about Jan the herdsman—that you and your mates are the spirits whispering outside his window. You are also furious at Otto for pawning your padded jack. When asked about the voices, you refuse to admit to the trick on Jan, claiming the man has simply lost his wits."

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
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Marred by the verbatim conversational copy-paste of the preceding quest at the very start. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Stitching overlap at start. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Threaten node magically references the butcher's farm, creating an epistemic leak. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **BROKEN** | Threaten node contains the unearned epistemic leak referencing the butcher's farm. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Functions correctly; Henry's lie is plausible and Jan is heartbroken. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Functions cleanly. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Appropriate dry resolution if Thomas dies. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean surrender state. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Jan | `kmis_man_31` | Miskowitz | `(1575.7, 2000.3, 146.4)` | `#player:SetWorldPos({x=1575.7, y=2000.3, z=146.4})` |
| **target** | Thomas | `kmis_man_29` | Miskowitz | `(1503.0, 2003.9, 146.1)` | `#player:SetWorldPos({x=1503.0, y=2003.9, z=146.1})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Jan):** *"Ay, Henry. Will you ask Thomas about those voices for me?"*
2. **Pick Choice:** `"You said you wanted me to talk to Thomas the miner?"` → **Henry:** *"You said you wanted me to talk to Thomas the miner?"*
3. **Jan:** *"Whatever the truth of those barrels, Thomas laughs the loudest at me in the tavern. He might know something of these voices. Please ask him, because he'll break my jaw if I try. I'll pay you."*
4. **Pick Choice:** `"Why would this Thomas want to torment you?"` → **Henry:** *"Why would this Thomas want to torment you?"*
5. **Jan:** *"I don't know! He came back from the campaign angry at the world. He drinks hard, and I suppose a poor herdsman is just an easy mark for him."*
6. **Pick Choice:** `"I'll find Thomas at the tavern and ask what he knows about those voices."` → **Henry:** *"I'll find Thomas at the tavern and ask what he knows about those voices."*
7. **Jan:** *"Praise the saints. You'll find him right by the tavern in the village, a short walk to the north-west from here. Just look for the loudest drunk."*
8. **HUD Objective:** `Find out what Thomas knows about the voices.`
9. **Journal Entry:** *"Jan wants me to find out what Thomas the miner knows about the spirits whispering outside his hut."*
10. **Pick Choice:** `"Jan sent me. I want to know the truth about the spirits whispering outside his hut."` → **Henry:** *"Jan sent me. I want to know the truth about the spirits whispering outside his hut."*
11. **Thomas:** *"Spirits? I know nothing of any spirits! Jan has just lost his wits from sleeping out in the freezing damp."*
12. **Pick Choice:** `"Jan might fetch the bailiff. If the watch starts asking who creeps around his hut at night, it'll mean trouble for you."` → **Henry:** *"Jan might fetch the bailiff. If the watch starts asking who creeps around his hut at night, it'll mean trouble for you."*
13. **Thomas:** *"Alright, keep your voice down! It's me and the lads. We whisper through the daub to scare him when we're bored. Prokop will kill us if he finds out."*
14. **Journal Entry:** *"Thomas admitted that he and his drinking mates are the spirits whispering outside Jan's hut to scare the poor herdsman."*
15. **Opening Greeting (Jan):** *"Christ almighty, lad. Have you asked Thomas about them spirits yet? I reckon I'll go mad if I don't know soon."*
16. **Pick Choice:** `"Thomas and his friends are sneaking under your window to whisper those prophecies."` → **Henry:** *"Thomas and his friends are sneaking under your window to whisper those prophecies."*
17. **Jan:** *"Cruel men... it was just cruel men all along! Praise the saints, it wasn't demons. Thank you, friend, here is your coin. Now I must think on what's to be done."*
18. **Journal Entry:** *"I told Jan that Thomas and his friends were the ones sneaking around his hut at night. He paid me and immediately started muttering about what to do."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You said you wanted me to talk to Thomas the min…"` → `"I'll find Thomas at the tavern and ask what he k…"` → `"Jan sent me. I want to know the truth about the …"` → `"Jan might fetch the bailiff. If the watch starts…"` → `"Thomas and his friends are sneaking under your w…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You said you wanted me to talk to Thomas the min…"` → `"Why would this Thomas want to torment you?"` → `"I'll find Thomas at the tavern and ask what he k…"` → `"Jan sent me. I want to know the truth about the …"` → `"Jan might fetch the bailiff. If the watch starts…"` → `"Jan sent me. I want to know the truth about the …"` → `"Tell me what you know, or I'll go to the butcher…"` → `"Thomas and his friends are sneaking under your w…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You said you wanted me to talk to Thomas the min…"` → `"Why would this Thomas want to torment you?"` → `"I'll find Thomas at the tavern and ask what he k…"` → `"Jan sent me. I want to know the truth about the …"` → `"Tell me what you know, or I'll go to the butcher…"` → `"Thomas and his friends are sneaking under your w…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You said you wanted me to talk to Thomas the min…"` → `"Why would this Thomas want to torment you?"` → `"I'll find Thomas at the tavern and ask what he k…"` → `"I spoke to him. He swears he knows nothing of an…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You said you wanted me to talk to Thomas the min…"` → `"Why would this Thomas want to torment you?"` → `"I'll find Thomas at the tavern and ask what he k…"` → `"Jan sent me. I want to know the truth about the …"` → `"Jan might fetch the bailiff. If the watch starts…"` → `"I found out, but I'm keeping it to myself."`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You said you wanted me to talk to Thomas the min…"` → `"I'll find Thomas at the tavern and ask what he k…"` → `"Thomas is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You said you wanted me to talk to Thomas the min…"` → `"Why would this Thomas want to torment you?"` → `"I'll find Thomas at the tavern and ask what he k…"` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 0d0389c3a063
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 0d0389c3a063 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 0d0389c3a063 --all-paths
```

