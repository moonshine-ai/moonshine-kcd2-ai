# Digging in the Dark (`8128f3728506`) — Score: **52.8 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Bump in the Night* (`a-bump-in-the-night`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `7` (`17/52` scripted sequences covered)
- **Follows**: `f26563c14f8a` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest delivers a compelling midnight stakeout and a classic law-vs-conscience dilemma involving a desperate miner. However, it suffers from a few significant narrative and historical slips. A leftover dialogue line from the source prompt has the baker bizarrely claim to be a 'town official', and the miner's explanation mistakenly claims he smuggles minted coins from the Italian Court rather than unassayed silver ore from the shafts. Additionally, there is a clear epistemic breach on the 'Lie' path where Henry's journal references a hidden door he never saw.

**Player Experience:** Players will enjoy the suspenseful setup and the moral latitude provided by the multiple resolutions (bribe, turn in, stay quiet, or lie). The transition from a supernatural fear to a mundane smuggling operation is very much in the spirit of KCD2. However, players exploring the Lie or Quiet paths will encounter immersion-breaking dialogue and journal leaks, and observant players will notice the discrepancy of a hewer stealing mint coins instead of digging ore.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.6** | 30.0 |
| Character Voice & 1403 Period Craft | **18.4** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.8** | 20.0 |
| **Overall Quality Score** | **52.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The core plot works well, but a leftover 'town official' line severely breaks Kunz's baker persona, and Henry's report referring to 'their man' implies Andrew was just an accomplice rather than the miner himself. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | A major epistemic leak occurs on the giver_lied path, where Henry's journal mentions the cellar's hidden passage door despite Henry never entering the cellar or discovering it. |
| **Voice & Journal Fluency** | **4 / 5** | Henry's journals are mostly dry and practical, and the NPC voices fit their class well, but the 'official' leftover and the clunky mint explanation stumble slightly. |
| **1403 Bohemia & Bible Fit** | **3 / 5** | Confusing the mining of ore with the minting of coins is a significant historical world-building slip for a Kuttenberg quest. Additionally, the giver spends his day in a trespass zone. |
| **Fun, Stakes & Agency** | **4 / 5** | The stakeout mechanic is highly engaging, and the ultimate choice between turning in a desperate miner or taking a bribe for silence provides excellent moral texture. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Bump in the Night*) | **`SYMPATHETIC`** | Splitting the original multi-stage quest into two separate scenes (one for the maid's dancing, one for the cellar stakeout) is a sympathetic and practical pacing adaptation, preserving the core smuggling dilemma. |
| **Primary Historical Grounding** (`3` linked sources) | **`CONTRADICTS_SOURCE`** | The dialogue has Andrew the miner explicitly claiming to smuggle 'silver coins' slipped into crates by a man inside the 'Italian Court mint'. This contradicts the cited primary source (Ius regale montanorum) and the fundamental reality of Kuttenberg: miners in the deep shafts smuggled unassayed silver ore, while the mint was a separate, heavily guarded royal facility. A hewer at the rock face would not be hauling minted coins out through old mine workings. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Kunz's freeform knowledge openly leaks his deep terror of demons before the quest, contradicting his long_bio which insists he is too proud to ever admit it. Additionally, Andrew the Hophead is assigned a milling routine despite being a hewer, which breaks immersion if the player observes his daily schedule.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Kunz Klein (`kkut_man_15`) | townsman | noble (~910g): clothes: Hunting coat; headwear: Noble's hood | **`UPDATE_BIO`** | Ungated 'true_fear' knowledge topic reveals his secret terror before the quest even starts. |
| **target** | Andrew the Hophead (`kkut_additive_man_214`) | miner | labourer (~107g): clothes: Miner's tunic; headwear: Wanderer's hat | **`RECAST_NPC`** | Target is assigned a 'milling' routine instead of a 'mining' routine, contradicting his identity as a hewer. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] M01** (reward_world) **`[DISMISSED]`** at `npc_quest_lines.routine_day`: Quest giver spends daytime inside a private/trespass zone (`giver kkut_man_15 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Quest giver Kunz Klein spends daytime inside a private/trespass zone, hiding his quest marker and forcing Henry to trespass to start or hand in the quest.)
  - **Option 1:** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.
  - **Option 2:** Add an outdoor `hail` bark + `welcome=1` household trespass exemption.
  - **Option 3:** Give Kunz a shopkeeper or accessible stall routine instead of woodwork@staff.
  - **Option 4:** Move his loitering and drinking routine markers to the public street outside his bakery.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_lied` (P4.13): Henry's log claims he warned Kunz about the passage door not being secure, but on the Lie path, Henry never entered the cellar and never learned about the passage door.
  - *Proposed Rewrite:* "I told Kunz the noises were just the old house settling and rats scratching beneath the floorboards. Relieved it was no demon, he promised to set traps and sell me his bread at half price."
- **[MAJOR] L02** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.quiet_reply` (P5.25): Kunz says 'I was an official of this town!', which is a leftover from the original stories.md prompt. In this adaptation, Kunz is a master baker who inherited the bakery from his father.
  - *Proposed Rewrite:* "What do you mean you won't say? It's my own house! Get out of my sight before I call the watch on you myself!"
- **[MAJOR] L03** (bible_period) `[fix:QUEST_TEXT]` at `npc_quest_lines.confront_yes` (P1.20): Andrew claims their man inside the Italian Court mint slips silver coins into cabbage crates. But Andrew is a hewer in the deep shafts; historically and logically, he would be smuggling unassayed silver ore from the mine, not minted coins from the Italian Court.
  - *Proposed Rewrite:* "Sakra, keep your voice down! Alright, you win. The name's Andrew. My boots get caked in mud down in the shafts, that's why they thud so loud. The masters starve us, so we haul unassayed silver ore out through this tunnel at night and hide it in the grocer's crates. We'll swear off Kunz's cellar for good. Take thirty groschen and keep your mouth shut, or what's it to be?"
- **[MAJOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_man_15:true_fear].after_quest` (Bio/npc_knowledge): Kunz openly confesses his terror of the house being cursed to a stranger before the quest even begins, contradicting his long_bio which states he 'will never admit to a living soul that his own house frightens him'.
  - *Proposed Bio Update:* "8128f3728506"
- **[MAJOR] L06** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_additive_man_214]` (Bio/Andrew): Andrew the Hophead's KCD2 body has a 'milling' routine, which contradicts his core identity and schedule as a miner working the deep shafts.
  - *Recast / Bio Action:* "Recast target from kkut_additive_man_214 to havirskyTurnaj_animchar_22 to ensure he runs a valid mining routine."
- **[MINOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.report` (P1.24): Henry says 'Their man ran for the tunnels and fought me', implying Andrew was just an accomplice and not the miner Henry just spoke to.
  - *Proposed Rewrite:* "A miner was using your cellar passage to smuggle silver out of the shafts. He ran for the tunnels and fought me, leaving me no choice."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Andrew's explanation of smuggling mint coins instead of ore contradicts the setting; Henry's report awkwardly refers to 'their man'. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same historical and narrative phrasing issues as canonical_full. |
| `stakeout_bribe` | Take Intruder's Bribe in Cellar (`bribe` -> `turnin_angry`) | `quiet` | — | **MINOR_ISSUES** | Mechanically sound, though the lore error regarding mint coins still applies during the confrontation. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Epistemic breach: Henry's completed journal references the passage door not being secure, but on this path, Henry never entered the cellar or discovered the door. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **BROKEN** | Kunz's reply includes the line 'I was an official of this town!', a leftover from the source prompt that completely contradicts his current character as a baker. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Cleanly handles the target dying before the stakeout. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard and clean. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Kunz Klein | `kkut_man_15` | Kuttenberg | `(3080.0, 756.0, 0.0)` | `#player:SetWorldPos({x=3080.0, y=756.0, z=0.0})` |
| **target** | Andrew the Hophead | `kkut_additive_man_214` | Kuttenberg | `(2955.3, 758.9, 58.0)` | `#player:SetWorldPos({x=2955.3, y=758.9, z=58.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Kunz Klein):** *"Sakra, my cellar is still locked tight and the thuds under those stones haven't let up."*
2. **Pick Choice:** `"I'm ready to keep watch in your cellar tonight."` → **Henry:** *"I'm ready to keep watch in your cellar tonight."*
3. **Kunz Klein:** *"If you have the nerve to sit down there until midnight and catch whatever haunts it, be my guest. Put an end to those noises, and I'll let you have my bread at half price whenever you come by."*
4. **Pick Choice:** `"Do you know where in the cellar the noises come from?"` → **Henry:** *"Do you know where in the cellar the noises come from?"*
5. **Kunz Klein:** *"God only knows. The footsteps echo right up through the floorboards from somewhere down there, and when I look there is never a soul to be seen. There's an old wooden chair down in the cellar if you mean to wait it out."*
6. **Pick Choice:** `"I'll keep vigil down there tonight. Let's see what comes crawling under your floorboards."` → **Henry:** *"I'll keep vigil down there tonight. Let's see what comes crawling under your floorboards."*
7. **Kunz Klein:** *"Good luck down there. Head into the cellar and wait until midnight, and keep your wits about you."*
8. **HUD Objective:** `Keep watch in Kunz Klein's cellar until midnight.`
9. **Journal Entry:** *"I convinced Kunz to let me keep watch in his cellar after dark. I should head down and wait until midnight."*
10. **Henry Self-Talk (`SayAside`):** *"Chalk tally marks scratched onto the stone wall, the kind miners and traders use to keep count. I can't make out what sum they mean, though."*
11. **Henry Self-Talk (`SayAside`):** *"Wait, what was that? Heavy footsteps coming from behind the cellar door!"*
12. **Opening Greeting (Andrew the Hophead):** *"Sakra! Who's sitting there in the dark?!"*
13. **Pick Choice:** `"Hold it right there! So you're what's been waking this house at night. What are you doing in this cellar?"` → **Henry:** *"Hold it right there! So you're what's been waking this house at night. What are you doing in this cellar?"*
14. **Andrew the Hophead:** *"Easy, easy! Stay your hand! I'm just a miner who took a wrong turn down in the old workings. Must've wandered straight up into somebody's cellar by mistake."*
15. **Pick Choice:** `"Lost? You just unlocked that iron-bound door with a key. Nobody wanders in by accident with a key in his pocket."` → **Henry:** *"Lost? You just unlocked that iron-bound door with a key. Nobody wanders in by accident with a key in his pocket."*
16. **Andrew the Hophead:** *"Alright, alright, so I found an old key down in the shafts! Sometimes when the rain's foul and the workings flood I slip in here for a dry corner to sleep out of the weather. No harm done!"*
17. **Pick Choice:** `"Sleeping here? There's no blanket, no straw pallet, not a mark of a bed down here, and nobody in this house has ever laid eyes on you. Try again."` → **Henry:** *"Sleeping here? There's no blanket, no straw pallet, not a mark of a bed down here, and nobody in this house has ever laid eyes on you. Try again."*
18. **Andrew the Hophead:** *"Believe what you like, lad! I've got nothing more to say to you, now let me go back down the way I came."*
19. **Pick Choice:** `"Drop the lies. Chalk tallies on the wall, mud-heavy boots, and a key to a sealed tunnel. Tell me what you're really up to down here."` → **Henry:** *"Drop the lies. Chalk tallies on the wall, mud-heavy boots, and a key to a sealed tunnel. Tell me what you're really up to down here."*
20. **Andrew the Hophead:** *"Sakra, keep your voice down! Alright, you win. The name's Andrew, Andrew the Hophead. My boots get caked in mud down in the shafts, that's why they thud so loud, and I never even noticed any salt lines! Our man inside the Italian Court mint slips silver coins into the grocer's cabbage crates on his delivery route, and I come through the tunnel at night to haul them out, except Mondays since there's no Sunday delivery. Sigismund bleeds Kuttenberg dry while the masters starve us. We'll swear off Kunz's cellar for good. Take thirty groschen and keep your mouth shut, or what's it to be?"*
21. **Pick Choice:** `"You're coming with me to the bailiff, Andrew. Smuggling mint silver under a baker's house ends tonight."` → **Henry:** *"You're coming with me to the bailiff, Andrew. Smuggling mint silver under a baker's house ends tonight."*
22. **Andrew the Hophead:** *"Hang for Sigismund's silver? Like hell! Catch me if you can!"*
23. **Opening Greeting (Kunz Klein):** *"Well? Did you find out what's been walking under my floorboards? I cannot rest until I know!"*
24. **Pick Choice:** `"Miners were smuggling silver through your cellar. Their man ran for the tunnels and fought me, leaving me no choice."` → **Henry:** *"Miners were smuggling silver through your cellar. Their man ran for the tunnels and fought me, leaving me no choice."*
25. **Kunz Klein:** *"Miners smuggling silver from the royal mint through my cellar?! Those passage doors never opened even in my grandfather's day, I never imagined anyone could get in that way! Thank God you stopped the bastard for good. I'll have that door bricked shut tomorrow, and you'll have my bread at half price whenever you pass my stall, lad."*
26. **Journal Entry:** *"I caught a miner sneaking through Kunz's cellar passage and had no choice but to stop him when he fled into the tunnels and fought me. Kunz swore to have the passage bricked shut and promised me his bread at half price."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"I'm ready to keep watch in your cellar tonight."` → `"I'll keep vigil down there tonight. Let's see wh…"` → `"Hold it right there! So you're what's been wakin…"` → `"Lost? You just unlocked that iron-bound door wit…"` → `"Sleeping here? There's no blanket, no straw pall…"` → `"Drop the lies. Chalk tallies on the wall, mud-he…"` → `"You're coming with me to the bailiff, Andrew. Sm…"` → `"Miners were smuggling silver through your cellar…"`
- **`stakeout_bribe`** (Take Intruder's Bribe in Cellar (`bribe` -> `turnin_angry`)): `"I'm ready to keep watch in your cellar tonight."` → `"Do you know where in the cellar the noises come …"` → `"I'll keep vigil down there tonight. Let's see wh…"` → `"Hold it right there! So you're what's been wakin…"` → `"Lost? You just unlocked that iron-bound door wit…"` → `"Sleeping here? There's no blanket, no straw pall…"` → `"Drop the lies. Chalk tallies on the wall, mud-he…"` → `"Hand over the cellar key and thirty groschen. Ge…"` → `"Miners were smuggling silver through your cellar…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"I'm ready to keep watch in your cellar tonight."` → `"Do you know where in the cellar the noises come …"` → `"I'll keep vigil down there tonight. Let's see wh…"` → `"It's just the old house settling in the night, a…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"I'm ready to keep watch in your cellar tonight."` → `"Do you know where in the cellar the noises come …"` → `"I'll keep vigil down there tonight. Let's see wh…"` → `"Hold it right there! So you're what's been wakin…"` → `"Lost? You just unlocked that iron-bound door wit…"` → `"Sleeping here? There's no blanket, no straw pall…"` → `"Drop the lies. Chalk tallies on the wall, mud-he…"` → `"You're coming with me to the bailiff, Andrew. Sm…"` → `"I found out what he is doing, but I have decided…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"I'm ready to keep watch in your cellar tonight."` → `"I'll keep vigil down there tonight. Let's see wh…"` → `"You won't have more trouble. A miner skulking ar…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"I'm ready to keep watch in your cellar tonight."` → `"Do you know where in the cellar the noises come …"` → `"I'll keep vigil down there tonight. Let's see wh…"` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 8128f3728506
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 8128f3728506 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 8128f3728506 --all-paths
```

