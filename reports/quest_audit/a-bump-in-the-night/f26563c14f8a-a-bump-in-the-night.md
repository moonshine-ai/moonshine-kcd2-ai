# A Bump in the Night (`f26563c14f8a`) — Score: **64.0 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Bump in the Night* (`a-bump-in-the-night`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `8` (`17/40` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A Bump in the Night is a well-written, atmospheric mystery that successfully splits the source story's scope by focusing on the household investigation and the maid's secret, paving the way for the cellar stakeout. The voice writing for Kunz and Alice is excellent, feeling perfectly grounded in 1403 Kuttenberg. However, it suffers from a blocker-severity epistemic bleed on the 'tell_secret' path, where Henry's dialogue fails to actually tell Kunz the maid's secret, despite the journal claiming he did. Additionally, Kunz's physical KCD2 body and schedule violently clash with his baker persona, and his dialogue repeatedly promises a mechanical shop discount that the quest cannot deliver.

**Player Experience:** Players will enjoy the creepy setup and the grounded detective work (finding ladder scrapes and a torn dress), followed by a very human confrontation with the maid. The branching options to extort her, keep her secret, or betray her are solid KCD2 staples. However, players who choose to betray Alice to Kunz will be utterly confused when Henry's dialogue completely omits the secret and Kunz only reacts to demons, followed by a journal update that hallucinates a furious reaction from the baker.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.3** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **16.9** | 20.0 |
| **Overall Quality Score** | **64.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong plot and grounded domestic stakes. The transition from ghost story to a teenager sneaking out to dance is classic KCD2. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | A blocker epistemic failure on the 'tell_secret' path: the 'report' dialogue is shared with the canonical path, meaning Henry never actually tells Kunz about Alice sneaking out, yet the journal claims he did and that Kunz threw her out. |
| **Voice & Journal Fluency** | **5 / 5** | Excellent voice work. Kunz's complaints about the bailiff and his 'ears full of dough' lines, and Alice's sharp defensiveness are perfectly pitched. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Very strong period texture with the salt lines, demons, and market gossip. Docked slightly because the dialogue promises a mechanical 'half price' shop discount that the engine cannot deliver via a rumour reward. |
| **Fun, Stakes & Agency** | **4 / 5** | Investigating the physical clues and confronting the maid is engaging, and the bribe/extortion path is satisfying. The ending perfectly hooks into the 'Digging in the Dark' follow-up. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Bump in the Night*) | **`SYMPATHETIC`** | Splitting the cellar stakeout (miners) into a separate scene and focusing this quest entirely on Alice's sneaking out and the household paranoia is a perfect example of sympathetic adaptation to manage scope and pacing. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The quest perfectly captures the spirit of the Old Czech Gesta Romanorum source regarding servants sneaking out to dances while masters fear demons. The use of blessed salt and chalk marks adds authentic period superstition. |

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

Alice's bio and routine are perfectly consistent with her role. Kunz's dialogue and bio claim he is a hardworking baker, but his physical in-game body wears expensive noble clothing and drinks for 12 hours a day. He also has a help_reply that prematurely assumes the quest is over.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Kunz Klein (`kkut_man_15`) | townsman | noble (~910g): clothes: Hunting coat; headwear: Noble's hood | **`RECAST_NPC`** | Written as a master baker who works the ovens at dawn, but his KCD2 body wears a 910g noble hunting coat and he drinks from 08:00 to 20:00. Recast to a working tradesman, or rewrite his persona to be a wealthy retired townsman. |
| **target** | Alice (`kkut_woman_11`) | housekeeper | villager_or_trade (~125g): clothes: Work dress; headwear: Work headscarf; weapons: Dagger (dagger) | **`PASS`** | Routine, clothing, and bio perfectly match her role as a busy, stressed housekeeper who sneaks out at night. |

## 2. Actionable Issues

### A. Requires Human Input (`3` issues)

- **[BLOCKER] L01** (epistemic) at `npc_quest_lines.report` (P3.25 - P3.28): On the 'tell_secret' path, Henry promises to tell Kunz the truth about Alice sneaking out. However, the dialog node 'report' is shared with the canonical path, so Henry only tells Kunz about demons. The journal then falsely claims Henry told Kunz everything and that Kunz threw her out.
  - **Option 1:** Create a distinct 'report_secret' dialogue branch in Skald where Henry explicitly tells Kunz about the ladder and the dancing, and Kunz reacts with anger.
  - **Option 2:** Change the confront_stand resolution so Henry chickens out at the last second, and alter log_completed_secret to state that Henry decided not to ruin her life after all.
- **[MAJOR] L03** (reward_world) at `npc_quest_text.offer` (P1.04 / P1.27): Kunz explicitly promises a mechanical recurring shop discount ('I'll let you have my bread at half price whenever you pass my stall') but the quest reward is just 'reward_kind=rumour' (a slate text about market gossip). The game engine cannot dynamically apply a half-price discount to a standard merchant just through this quest.
  - **Option 1:** Rewrite the offer dialogue to promise the actual reward: '...and if you get to the bottom of it, I'll share a very useful secret about who owes whom in the market.'
  - **Option 2:** Keep the dialogue but frame it as offscreen hospitality rather than a mechanical price drop: '...and you are welcome to break bread at my table whenever you pass.'
- **[POLISH] L05** (voice_fluency) at `npc_quest_lines.aside` (P1.11 / P1.12): The investigation barks trigger back-to-back, causing Henry to repeat 'A torn scrap of dark red cloth' multiple times in a row if the player triggers the clues sequentially.
  - **Option 1:** Consolidate the clue interactions in Skald so they share a single unified bark.
  - **Option 2:** Rewrite the variants so they don't restate the same noun phrase if triggered back-to-back (e.g., 'That cloth I saw... it matches her dress.')

### B. Auto-Fixable by Model Pass (`2` issues)

- **[MAJOR] L02** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[giver:kkut_man_15]` (npc_cast): Kunz is written as a hardworking master baker who works the ovens at first light, but his physical KCD2 body wears a 910g noble hunting coat and he drinks at the tavern from 08:00 to 20:00 every day.
  - *Recast / Bio Action:* "Recast Kunz Klein to a common townsman NPC who has an active working routine (e.g., cooking or standing at a stall) and wears ordinary tradesman clothing (apron, linen shirt) rather than noble attire."
- **[MINOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_seed_answer[Kunz Klein:help_0].text` (npc_seed_answer): Kunz's ungated help reply claims his house is quiet. If the player asks him for help before the quest is finished, he prematurely acts as if the noises have stopped.
  - *Proposed Bio Update:* "Buy a loaf or leave me be, I have enough to worry about without strangers prying into my affairs."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Kunz Klein"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Clues["Inspect World Clues"] --> Target["Alice"]
    Target --> TurnIn["Return to Kunz Klein"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Plays perfectly, delivering the intended mystery and keeping the maid's secret. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **WALKED** |  |
| `tell_secret` | Betray Secret to Giver (`tell_secret` -> `turnin_angry`) | `quiet` | — | **BROKEN** | Henry never tells Kunz about Alice in the dialogue (he only mentions demons), but the journal explicitly claims he told Kunz and that Kunz threw her out. |
| `alice_bribe` | Extort Holder Over Clues (`confront_bribe`) | `truth` | — | **PASS** | The extortion flows well and the groschen payout is correctly handled via engine ExitScript. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Lying to Kunz about rats and damp beams works flawlessly as a mundane excuse. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **WALKED** |  |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Gallows humor on the death log fits the KCD2 standard perfectly. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **WALKED** |  |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Kunz Klein | `kkut_man_15` | Kuttenberg | `(3080.0, 756.0, 0.0)` | `#player:SetWorldPos({x=3080.0, y=756.0, z=0.0})` |
| **target** | Alice | `kkut_woman_11` | Kuttenberg | `(3069.0, 761.0, 0.0)` | `#player:SetWorldPos({x=3069.0, y=761.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Walk-Up Hail (Kunz Klein):** *"Hey, you there! A word, if you have a steady nerve and an eye for trouble!"*
2. **Opening Greeting (Kunz Klein):** *"Thank the Lord someone stopped. I have barely slept a wink all week, and the bailiff only laughed in my face."*
3. **Pick Choice:** `"Why did the bailiff laugh at you? What is going on?"` → **Henry:** *"Why did the bailiff laugh at you? What is going on?"*
4. **Kunz Klein:** *"My house is cursed with heavy footsteps under the cellar at night, and I have heard noises outside in the lane too. My maid Alice sleeps in her room upstairs. She claims she hears nothing, yet she bolts her door every night. Look about the house and lane and ask her what she knows, and if you get to the bottom of it I'll let you have my bread at half price whenever you pass my stall."*
5. **Pick Choice:** `"Have you checked the cellar or asked Alice yourself?"` → **Henry:** *"Have you checked the cellar or asked Alice yourself?"*
6. **Kunz Klein:** *"I have ventured down with a serving lad when the noises start at night, and there is never a trace of any living soul. Alice swears she hears nothing at all. Something unholy is under those stones, I tell you."*
7. **Pick Choice:** `"I will look around your house and yard and have a word with Alice."` → **Henry:** *"I will look around your house and yard and have a word with Alice."*
8. **Kunz Klein:** *"God bless you for it. Mind yourself back there, and come tell me straight away if you turn up anything."*
9. **HUD Objective:** `Inspect Kunz Klein's house and yard, then question Alice.`
10. **Journal Entry:** *"Kunz Klein hears heavy footsteps under his house and noises outside in the lane at night. He suggested speaking to his maid Alice and checking around the house and lane."*
11. **Henry Self-Talk (`SayAside`):** *"A torn scrap of dark red cloth snagged on this ladder. Someone caught their clothing climbing down here."*
12. **Henry Self-Talk (`SayAside`):** *"A torn scrap of dark red cloth caught on this ladder. That matches Alice's dark red dress. I wonder where she has been propping it."*
13. **Henry Self-Talk (`SayAside`):** *"Two fresh gray scrape marks right under that upstairs window, about the width of a ladder. Someone has been climbing in and out up there."*
14. **Henry Self-Talk (`SayAside`):** *"Ladder scrapes under Alice's upstairs window and a torn scrap of dark red cloth matching her dress snagged on the ladder down here. She has been sneaking out at night. Time to have a word with her."*
15. **Pick Choice:** `"Kunz Klein sent me. He wants to know what you hear at night."` → **Henry:** *"Kunz Klein sent me. He wants to know what you hear at night."*
16. **Alice:** *"I already told Master Kunz. I sleep like the dead up in my room upstairs and hear nothing at all. I bolt my door because the dark gives me the shivers, that is all."*
17. **Pick Choice:** `"I found ladder scrapes under your window and a torn scrap of dark red cloth from your dress snagged on a ladder outside. Do not lie, Alice."` → **Henry:** *"I found ladder scrapes under your window and a torn scrap of dark red cloth from your dress snagged on a ladder outside. Do not lie, Alice."*
18. **Alice:** *"Shh, keep your voice down! Alright, some nights I climb out my upstairs window to go dancing, so maybe I made some noise outside. Please do not tell Master Kunz, he will throw me out! But I swear the cellar is truly haunted. Mysterious chalk symbols keep appearing down there day to day, and I hear heavy footsteps even with the cellar door locked and barred. Though never on a Monday. They say even devils rest the day after the Lord's Day! Nobody has dared stay the night down there. Maybe you would?"*
19. **Pick Choice:** `"Demons? What makes you so sure it isn't just rats or a thief?"` → **Henry:** *"Demons? What makes you so sure it isn't just rats or a thief?"*
20. **Alice:** *"Because all the doors are kept locked and barred at night, and every last one of them is still locked in the morning, so no mortal man could get in! Besides, I laid lines of blessed salt across the cellar floor to keep them contained, and by morning they had been trampled right through. Only a very powerful demon could cross salt like that."*
21. **Pick Choice:** `"I will look into the cellar myself. Your secret is safe for now."` → **Henry:** *"I will look into the cellar myself. Your secret is safe for now."*
22. **Alice:** *"God bless you. If you really spend the night down there, I will leave a pint of ale on the cellar table to keep your courage up. Just take care, whatever walks under those stones is not of this world."*
23. **Journal Entry:** *"Alice confessed she sneaks out to dance, which explains the outside noise, but swore the cellar is haunted by demons that leave chalk marks, trample her salt lines, and walk every night except Monday."*
24. **Opening Greeting (Kunz Klein):** *"Did you ask my maid Alice about those cursed footsteps? I can't sleep for the noise."*
25. **Pick Choice:** `"Alice swears the cellar is haunted by demons. Let me spend the night down there and find out."` → **Henry:** *"Alice swears the cellar is haunted by demons. Let me spend the night down there and find out."*
26. **Kunz Klein:** *"Demons in my cellar? Christ almighty, I knew it was no mortal thing!"*
27. **Kunz Klein:** *"If you have the nerve to sit down there until midnight and catch whatever haunts it, be my guest. Put an end to those noises, and I'll let you have my bread at half price whenever you come by."*
28. **Journal Entry:** *"I told Kunz that Alice thinks the cellar is haunted by demons leaving chalk marks, and kept her midnight dancing to myself. Kunz agreed to let me stake out the cellar tonight."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Why did the bailiff laugh at you? What is going …"` → `"I will look around your house and yard and have …"` → `"Kunz Klein sent me. He wants to know what you he…"` → `"I found ladder scrapes under your window and a t…"` → `"Demons? What makes you so sure it isn't just rat…"` → `"I will look into the cellar myself. Your secret …"` → `"Alice swears the cellar is haunted by demons. Le…"`
- **`tell_secret`** (Betray Secret to Giver (`tell_secret` -> `turnin_angry`)): `"Why did the bailiff laugh at you? What is going …"` → `"Have you checked the cellar or asked Alice yours…"` → `"I will look around your house and yard and have …"` → `"Kunz Klein sent me. He wants to know what you he…"` → `"I found ladder scrapes under your window and a t…"` → `"I am telling Master Kunz about your sneaking out…"` → `"Keep your coin. Master Kunz deserves to know wha…"` → `"Alice swears the cellar is haunted by demons. Le…"`
- **`alice_bribe`** (Extort Holder Over Clues (`confront_bribe`)): `"Why did the bailiff laugh at you? What is going …"` → `"Have you checked the cellar or asked Alice yours…"` → `"I will look around your house and yard and have …"` → `"Kunz Klein sent me. He wants to know what you he…"` → `"I found ladder scrapes under your window and a t…"` → `"I am telling Master Kunz about your sneaking out…"` → `"Give me the fifteen groschen, and I will keep yo…"` → `"Alice swears the cellar is haunted by demons. Le…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Why did the bailiff laugh at you? What is going …"` → `"Have you checked the cellar or asked Alice yours…"` → `"I will look around your house and yard and have …"` → `"I checked around the house, Master Kunz. It's on…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Why did the bailiff laugh at you? What is going …"` → `"Have you checked the cellar or asked Alice yours…"` → `"I will look around your house and yard and have …"` → `"Kunz Klein sent me. He wants to know what you he…"` → `"I found ladder scrapes under your window and a t…"` → `"Demons? What makes you so sure it isn't just rat…"` → `"I will look into the cellar myself. Your secret …"` → `"I know what she heard, but I'm keeping it to mys…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Why did the bailiff laugh at you? What is going …"` → `"I will look around your house and yard and have …"` → `"Alice is dead, so we'll never know."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Why did the bailiff laugh at you? What is going …"` → `"Have you checked the cellar or asked Alice yours…"` → `"I will look around your house and yard and have …"` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest f26563c14f8a
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest f26563c14f8a --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest f26563c14f8a --all-paths
```

