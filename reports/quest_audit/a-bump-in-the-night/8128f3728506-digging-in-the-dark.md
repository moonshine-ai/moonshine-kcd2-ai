# Digging in the Dark (`8128f3728506`) — Score: **48.0 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Bump in the Night* (`a-bump-in-the-night`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `7` (`17/52` scripted sequences covered)
- **Follows**: `f26563c14f8a` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest effectively adapts the second half of the 'A Bump in the Night' source story, capturing the tension of a midnight cellar stakeout and giving a satisfying, grounded resolution to the demon rumors. However, it suffers from significant epistemic and narrative breaks. Several paths have Henry magically knowing about the cellar door or Kunz's unvoiced suspicions of Andrew, and the minimal-exposition path assumes Henry was told about a cellar chair. Crucially, the explanation of the smuggling ring in Andrew's dialogue reverses the actual crime (stealing minted coins out of crates instead of leaving mined silver in them), contradicting both the source story and the historical realities of Kuttenberg's mining urbura.

**Player Experience:** Taking on the cellar stakeout provides a fun 'Scooby-Doo' reveal, turning the maid's ghost story into a grounded tale of desperate miners. The confrontation dialogue is tense and well-written. However, players who skip optional questions, attempt to lie immediately, or encounter Andrew's premature death will hear Henry speak of clues and names he has not yet learned. Furthermore, attentive players will be confused by Andrew's illogical claim that he is hauling minted coins back into the mine.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **19.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **18.4** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.8** | 20.0 |
| **Overall Quality Score** | **48.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The stakeout sequence is mechanically solid, but the central explanation of the smuggling ring is completely backward. Henry lying about a 'passage door' without ever entering the cellar is also a notable plot hole. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Multiple major bleeds: Henry knows Andrew is the suspect if he dies despite Kunz never naming him; Henry knows about the chair in the journal on the minimal path; and Henry knows about the 'passage door' in the lie path without checking the cellar. |
| **Voice & Journal Fluency** | **4 / 5** | Henry's and Andrew's voices are strong. Kunz is appropriately haughty. The dry humor in the logs (especially the giver-dead log) fits the KCD2 idiom perfectly. |
| **1403 Bohemia & Bible Fit** | **3 / 5** | The broader 1403 Kuttenberg mining context is excellent, but reversing the silver flow (coins instead of ore) is a noticeable slip. Additionally, the giver's daily routine places him in a trespass zone. |
| **Fun, Stakes & Agency** | **4 / 5** | The midnight confrontation is a highly engaging payoff to the demon rumors. The choices to arrest, bribe, or keep quiet offer solid player agency and consequence. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Bump in the Night*) | **`SYMPATHETIC`** | Splitting the story into two halves (investigation of Alice's clues and the midnight cellar stakeout) is a smart, sympathetic adaptation to engine constraints. The midnight stakeout utilizing the chair mechanic perfectly captures the intended climax of the original story. |
| **Primary Historical Grounding** (`3` linked sources) | **`CONTRADICTS_SOURCE`** | In his confrontation dialogue, Andrew describes the miners hauling minted coins OUT of cabbage crates and back into the mine, rather than smuggling raw unassayed silver out of the workings into the cellar to evade the royal urbura. This reverses both the historical reality of Kuttenberg mining theft and the internal logic of the source story. |

**Documented Scope / Pacing Adaptations:**
- Split into two standalone-playable scenes ('A Bump in the Night' for Alice's upstairs window/ladder clues and 'Digging in the Dark' for the midnight cellar stakeout and silver-smuggling miner Andrew the Hophead), without requiring a base-game prerequisite quest.

**Primary Historical Sources & Citations** *(Live on `kcd2.moonshine.ai/quests/a-bump-in-the-night.html`)*:
- **Wenceslas II, Ius regale montanorum (Constitutiones iuris metallici, c. 1300)** (*Primary Period Work / Event*, c. 1300–1403 · Kutná Hora (Kuttenberg)): Established the Bohemian crown's silver monopoly (urbura) administered from the Italian Court (Vlašský dvůr) and severe penalties for miners smuggling unassayed silver ore through the labyrinth of medieval shafts and burgher cellars beneath Kutná Hora.
  - *Citation:* King Wenceslas II & Gozzo of Orvieto, Ius regale montanorum (Kutná Hora mining code, c. 1300), Books II & IV; ed. Jaromíruška / J. Bílek, Kutnohorské dolování 9 (Czech Museum of Silver). — [Primary Edition](https://www.cms-kh.cz/sites/default/files/books/bilek-kutnohorske_dolovani_9Hst.pdf)
- **Old Czech Gesta Romanorum (#7341)** (*14th-c. Bohemian Archival Parallel*, late 14th c. · Bohemia / Moravia): Late-14th-century Old Czech sermon tale (*Příběhy římské*) on household servants slipping out behind their master's back to go dancing — the mundane explanation behind Alice's bolted door and ladder scrapes. (Archival summary: As soon as the master and lady leave the house, the servants abandon the child they were supposed to watch and go to a village dance, leaving the doors wide open.)
  - *Citation:* Šimek, František, Příběhy římské. Staročeská Gesta Romanorum (1967), p. 102 [Record #7341]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1514?lpage=102) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1514/102.jpg)
  - *Primary Excerpt (trans.):* "But when the master and lady left the house, all the servants also went out to the village to a dance, and left the child alone at home, having opened the doors."
- **Štítný on the householder (#8616)** (*14th-c. Bohemian Archival Parallel*, 1370s–1390s · Bohemia / Moravia): Tomáš Štítný's Czech household treatise (*Knížky o hospodářovi, o hospodyni a o čeledi*, 1370s–90s) warning masters about household members dressing up to slip off to dances and night festivities. (Archival summary: Frivolous wives falsely claim they buy extravagant clothes to please their husbands, but in truth they do it to show off to young fools at dances and festivals.)
  - *Citation:* Foch, Václav, Tomáše ze Štítného Knížky o hospodářovi, o hospodyni a o čeledi (1929), p. 30 [Record #8616]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1165?lpage=30) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1165/30.jpg)
  - *Primary Excerpt (trans.):* "If such ones take an excuse for themselves saying: "We must prepare ourselves thus for our husbands, so that we please them," it is not always true; for often some woman quarrels with her husband about it, gladly wanting to have much clothing. Therefore she..."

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
            <h3>Wenceslas II, Ius regale montanorum (Constitutiones iuris metallici, c. 1300)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">c. 1300–1403 · Kutná Hora (Kuttenberg)</p>
          <p>Established the Bohemian crown&#x27;s silver monopoly (urbura) administered from the Italian Court (Vlašský dvůr) and severe penalties for miners smuggling unassayed silver ore through the labyrinth of medieval shafts and burgher cellars beneath Kutná Hora.</p>
          <div class="source-cite-foot">
            <span class="source-bib">King Wenceslas II &amp; Gozzo of Orvieto, Ius regale montanorum (Kutná Hora mining code, c. 1300), Books II &amp; IV; ed. Jaromíruška / J. Bílek, Kutnohorské dolování 9 (Czech Museum of Silver).</span>
            <span class="source-links"><a href="https://www.cms-kh.cz/sites/default/files/books/bilek-kutnohorske_dolovani_9Hst.pdf" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech Gesta Romanorum (#7341)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">late 14th c. · Bohemia / Moravia</p>
          <p>Late-14th-century Old Czech sermon tale (*Příběhy římské*) on household servants slipping out behind their master&#x27;s back to go dancing — the mundane explanation behind Alice&#x27;s bolted door and ladder scrapes. (Archival summary: As soon as the master and lady leave the house, the servants abandon the child they were supposed to watch and go to a village dance, leaving the doors wide open.)</p>
          <blockquote class="source-quote">&ldquo;But when the master and lady left the house, all the servants also went out to the village to a dance, and left the child alone at home, having opened the doors.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Šimek, František, Příběhy římské. Staročeská Gesta Romanorum (1967), p. 102 [Record #7341].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1514?lpage=102" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1514/102.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Štítný on the householder (#8616)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1370s–1390s · Bohemia / Moravia</p>
          <p>Tomáš Štítný&#x27;s Czech household treatise (*Knížky o hospodářovi, o hospodyni a o čeledi*, 1370s–90s) warning masters about household members dressing up to slip off to dances and night festivities. (Archival summary: Frivolous wives falsely claim they buy extravagant clothes to please their husbands, but in truth they do it to show off to young fools at dances and festivals.)</p>
          <blockquote class="source-quote">&ldquo;If such ones take an excuse for themselves saying: &quot;We must prepare ourselves thus for our husbands, so that we please them,&quot; it is not always true; for often some woman quarrels with her husband about it, gladly wanting to have much clothing. Therefore she does not do it for...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Foch, Václav, Tomáše ze Štítného Knížky o hospodářovi, o hospodyni a o čeledi (1929), p. 30 [Record #8616].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1165?lpage=30" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1165/30.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L05** (epistemic) at `npc_quest_lines.confess` (npc_quest_lines.confess): If Andrew dies before the quest completes, Henry tells Kunz 'Andrew the Hophead is dead...' But Kunz never mentioned his suspicions of Andrew in the offer dialogue, so Henry has no way of knowing Andrew is the target.
  - **Option 1:** Rewrite `confess` and its associated log so Henry simply says the noises have stopped and the trail went cold, without ever naming Andrew.
  - **Option 2:** Add a line to Kunz's `offer` or `more_reply` where he explicitly shares his suspicion that Andrew the Hophead is trying to tunnel into his cellar.
- **[MINOR] M01** (reward_world) at `npc_quest_lines.routine_day`: Quest giver spends daytime inside a private/trespass zone (`giver kkut_man_15 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Kunz Klein spends his day (08:00-20:00) drinking at 'tarmark parcel06', which is flagged as a private/trespass area, making him inaccessible and hiding the quest marker.)
  - **Option 1:** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.
  - **Option 2:** Add an outdoor `hail` bark + `welcome=1` household trespass exemption.
  - **Option 3:** Move Kunz's daytime drinking to a public tavern.
  - **Option 4:** Change his daytime routine to work at a public bakery stall or shopfront.

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] L01** (source_fidelity) at `npc_quest_lines.confront_yes` (npc_quest_lines.confront_yes): Andrew claims a man in the mint slips minted silver coins into cabbage crates, which Andrew hauls OUT of the cellar into the tunnel. This makes no sense (miners mine ore) and reverses the source story (miners smuggle raw silver OUT of the mine for the vegetable trader to take).
  - *Proposed Rewrite:* "Sakra, keep your voice down! Alright, you win. The name's Andrew, Andrew the Hophead. My boots get caked in mud down in the shafts, that's why they thud so loud, and I never even noticed any salt lines! Sigismund bleeds Kuttenberg dry while the masters starve us, so me and the lads smuggle unassayed silver up through this door. Wilhelm the grocer hauls it away in his cabbage crates when he makes deliveries. We'll swear off Kunz's cellar for good. Take thirty groschen and keep your mouth shut, or what's it to be?"
- **[MAJOR] L02** (epistemic) at `npc_quest_lines.lie` (npc_quest_lines.lie): If Henry lies without doing the stakeout, he mentions 'that passage door isn't as secure as you think.' But Henry was never told about a door and didn't go down to see one.
  - *Proposed Rewrite:* "It's just old mine workings shifting right beneath your floorboards, echoing up to sound like footsteps."
- **[MAJOR] L06** (epistemic) at `npc_quest_text.log_started` (npc_quest_text.log_started): The log says 'wait on the old chair until midnight', but Henry only learns about the chair if he asks the optional 'more' question.
  - *Proposed Rewrite:* "I convinced Kunz to let me keep watch in his cellar after dark. I should head down and wait for whatever comes until midnight."
- **[MINOR] L03** (epistemic) at `npc_quest_lines.lie_reply` (npc_quest_lines.lie_reply): Kunz replies by referencing the passage doors that never opened. Because the fix above removes Henry's mention of the door, Kunz's reply needs adjustment.
  - *Proposed Rewrite:* "Old mine workings shifting beneath the house, eh? Well, the earth is riddled with shafts, but I never thought they ran so shallow here! Thank Christ it's no devil. I'll sleep easier tonight. Come by my stall anytime and you'll have my bread at half price, lad."
- **[MINOR] L04** (epistemic) at `npc_quest_text.log_completed_lied` (npc_quest_text.log_completed_lied): The journal for lying mentions the passage door, which Henry should not know about.
  - *Proposed Rewrite:* "I told Kunz the noises simply came from old mine workings shifting beneath his cellar. Relieved it was no demon, he promised to sell me his bread at half price."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up hook is empty, leaving Kunz awkwardly silent before the UI prompt opens.
  - *Proposed Rewrite:* "Are you the sort who doesn't frighten easily? I need someone with steady nerves."
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses a generic opener rather than reacting to Kunz's hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like a man who hasn't slept. What's the trouble?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Kunz Klein"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Stakeout["Midnight Cellar Stakeout"] --> Target["Andrew the Hophead"]
    Target --> TurnIn["Return to Kunz Klein"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Stakeout flows well, but Andrew's explanation of the smuggling operation is logically reversed. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Epistemic bleed in the journal (Henry knows about the chair) and the same reversed smuggling logic. |
| `stakeout_bribe` | Take Intruder's Bribe in Cellar (`bribe` -> `turnin_angry`) | `quiet` | — | **MINOR_ISSUES** | Bribe mechanics work correctly, but suffers from the reversed smuggling logic. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Major epistemic bleed: Henry mentions a passage door he has never seen. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **MINOR_ISSUES** | Quiet resolution functions as intended, barring the smuggling logic error. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **BROKEN** | Major epistemic bleed: Henry magically knows Andrew was the culprit even though Kunz never brought him up. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Kunz Klein | `kkut_man_15` | Kuttenberg | `(3080.0, 756.0, 0.0)` | `#player:SetWorldPos({x=3080.0, y=756.0, z=0.0})` |
| **target** | Andrew the Hophead | `kkut_additive_man_214` | Kuttenberg | `(2955.3, 758.9, 58.0)` | `#player:SetWorldPos({x=2955.3, y=758.9, z=58.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Kunz Klein:** *"If you have the nerve to sit down there until midnight and catch whatever haunts it, be my guest. Put an end to those noises, and I'll let you have my bread at half price whenever you come by."*
3. **Pick Choice:** `"Do you know where in the cellar the noises come from?"` → **Henry:** *"Do you know where in the cellar the noises come from?"*
4. **Kunz Klein:** *"God only knows. The footsteps echo right up through the floorboards from somewhere down there, and when I look there is never a soul to be seen. There's an old wooden chair down in the cellar if you mean to wait it out."*
5. **Pick Choice:** `"I'll keep vigil down there tonight. Let's see what comes crawling under your floorboards."` → **Henry:** *"I'll keep vigil down there tonight. Let's see what comes crawling under your floorboards."*
6. **Kunz Klein:** *"Good luck down there. Head into the cellar and wait until midnight, and keep your wits about you."*
7. **HUD Objective:** `Keep watch in Kunz Klein's cellar until midnight.`
8. **Journal Entry:** *"I convinced Kunz to let me keep watch in his cellar after dark. I should head down and wait on the old chair until midnight."*
9. **Henry Self-Talk (`SayAside`):** *"Chalk tally marks scratched onto the stone wall, the kind miners and traders use to keep count. I can't make out what sum they mean, though."*
10. **Henry Self-Talk (`SayAside`):** *"Wait, what was that? Heavy footsteps coming from behind the cellar door!"*
11. **Opening Greeting (Andrew the Hophead):** *"Sakra! Who's sitting there in the dark?!"*
12. **Pick Choice:** `"Hold it right there! So you're what's been waking this house at night. What are you doing in this cellar?"` → **Henry:** *"Hold it right there! So you're what's been waking this house at night. What are you doing in this cellar?"*
13. **Andrew the Hophead:** *"Easy, easy! Stay your hand! I'm just a miner who took a wrong turn down in the old workings. Must've wandered straight up into somebody's cellar by mistake."*
14. **Pick Choice:** `"Lost? You just unlocked that iron-bound door with a key. Nobody wanders in by accident with a key in his pocket."` → **Henry:** *"Lost? You just unlocked that iron-bound door with a key. Nobody wanders in by accident with a key in his pocket."*
15. **Andrew the Hophead:** *"Alright, alright, so I found an old key down in the shafts! Sometimes when the rain's foul and the workings flood I slip in here for a dry corner to sleep out of the weather. No harm done!"*
16. **Pick Choice:** `"Sleeping here? There's no blanket, no straw pallet, not a mark of a bed down here, and nobody in this house has ever laid eyes on you. Try again."` → **Henry:** *"Sleeping here? There's no blanket, no straw pallet, not a mark of a bed down here, and nobody in this house has ever laid eyes on you. Try again."*
17. **Andrew the Hophead:** *"Believe what you like, lad! I've got nothing more to say to you, now let me go back down the way I came."*
18. **Pick Choice:** `"Drop the lies. Chalk tallies on the wall, mud-heavy boots, and a key to a sealed tunnel. Tell me what you're really up to down here."` → **Henry:** *"Drop the lies. Chalk tallies on the wall, mud-heavy boots, and a key to a sealed tunnel. Tell me what you're really up to down here."*
19. **Andrew the Hophead:** *"Sakra, keep your voice down! Alright, you win. The name's Andrew, Andrew the Hophead. My boots get caked in mud down in the shafts, that's why they thud so loud, and I never even noticed any salt lines! Our man inside the Italian Court mint slips silver coins into the grocer's cabbage crates on his delivery route, and I come through the tunnel at night to haul them out, except Mondays since there's no Sunday delivery. Sigismund bleeds Kuttenberg dry while the masters starve us. We'll swear off Kunz's cellar for good. Take thirty groschen and keep your mouth shut, or what's it to be?"*
20. **Pick Choice:** `"You're coming with me to the bailiff, Andrew. Smuggling mint silver under a baker's house ends tonight."` → **Henry:** *"You're coming with me to the bailiff, Andrew. Smuggling mint silver under a baker's house ends tonight."*
21. **Andrew the Hophead:** *"Hang for Sigismund's silver? Like hell! Catch me if you can!"*
22. **Opening Greeting (Kunz Klein):** *"Well? Did you find out what's been walking under my floorboards? I cannot rest until I know!"*
23. **Pick Choice:** `"Miners were smuggling silver through your cellar. Their man ran for the tunnels and fought me, leaving me no choice."` → **Henry:** *"Miners were smuggling silver through your cellar. Their man ran for the tunnels and fought me, leaving me no choice."*
24. **Kunz Klein:** *"Miners smuggling silver from the royal mint through my cellar?! Those passage doors never opened even in my grandfather's day, I never imagined anyone could get in that way! Thank God you stopped the bastard for good. I'll have that door bricked shut tomorrow, and you'll have my bread at half price whenever you pass my stall, lad."*
25. **Journal Entry:** *"I caught a miner sneaking through Kunz's cellar passage and had no choice but to stop him when he fled into the tunnels and fought me. Kunz swore to have the passage bricked shut and promised me his bread at half price."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll keep vigil down there tonight. Let's see wh…"` → `"Hold it right there! So you're what's been wakin…"` → `"Lost? You just unlocked that iron-bound door wit…"` → `"Sleeping here? There's no blanket, no straw pall…"` → `"Drop the lies. Chalk tallies on the wall, mud-he…"` → `"You're coming with me to the bailiff, Andrew. Sm…"` → `"Miners were smuggling silver through your cellar…"`
- **`stakeout_bribe`** (Take Intruder's Bribe in Cellar (`bribe` -> `turnin_angry`)): `"Is there anything I can help you with?"` → `"Do you know where in the cellar the noises come …"` → `"I'll keep vigil down there tonight. Let's see wh…"` → `"Hold it right there! So you're what's been wakin…"` → `"Lost? You just unlocked that iron-bound door wit…"` → `"Sleeping here? There's no blanket, no straw pall…"` → `"Drop the lies. Chalk tallies on the wall, mud-he…"` → `"Hand over the cellar key and thirty groschen. Ge…"` → `"Miners were smuggling silver through your cellar…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Do you know where in the cellar the noises come …"` → `"I'll keep vigil down there tonight. Let's see wh…"` → `"It's just old mine workings shifting under the c…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Do you know where in the cellar the noises come …"` → `"I'll keep vigil down there tonight. Let's see wh…"` → `"Hold it right there! So you're what's been wakin…"` → `"Lost? You just unlocked that iron-bound door wit…"` → `"Sleeping here? There's no blanket, no straw pall…"` → `"Drop the lies. Chalk tallies on the wall, mud-he…"` → `"You're coming with me to the bailiff, Andrew. Sm…"` → `"I found out what he is doing, but I have decided…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll keep vigil down there tonight. Let's see wh…"` → `"Andrew the Hophead is dead. You aren't going to …"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Do you know where in the cellar the noises come …"` → `"I'll keep vigil down there tonight. Let's see wh…"` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 8128f3728506
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 8128f3728506 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 8128f3728506 --all-paths
```

