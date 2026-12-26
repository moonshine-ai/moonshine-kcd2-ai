# A Bump in the Night (`f26563c14f8a`) — Score: **51.7 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Bump in the Night* (`a-bump-in-the-night`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `8` (`17/39` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A Bump in the Night correctly captures the grounded, superstitious tone of early 15th-century Bohemia, dividing a larger source story into a suspenseful two-part narrative. The dialogue shines with authentic class voices and period-accurate details like laying lines of blessed salt to deter demons on Mondays. However, the quest graph suffers from severe epistemic breaches on the `giver_lied` path (where Henry magically guesses Alice's exact secret without visiting her) and a disconnected `tell_secret` branch where Henry chooses to betray Alice but lacks the dialogue to actually tell Kuenz the secret, despite the journal acting as if he did.

**Player Experience:** Players will enjoy the grounded mystery and the authentic mundane reality hiding behind the superstition of a 'demon'. Confronting Alice feels earned and branching offers solid agency. However, players who skip the investigation line to immediately lie to Kunz will be confused when Henry magically guesses the whole plot. Similarly, players who intentionally choose to betray Alice to Kunz will feel cheated when Henry's hand-in dialogue completely ignores this choice, only for the journal to later claim the betrayal happened.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **16.9** | 20.0 |
| **Overall Quality Score** | **51.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The premise and lore are compelling, but the dialogue entirely drops Henry's choice to betray Alice's secret at hand-in. Additionally, Henry awkwardly narrating his deductions across four separate consecutive aside nodes ruins the flow of the investigation. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Critical breaches on the `giver_lied` path where Henry guesses the target's precise secret (sneaking out to dance) without any investigation. Additionally, branch bleed occurs when the journal assumes Henry told the secret despite the dialogue never articulating it. |
| **Voice & Journal Fluency** | **4 / 5** | Kunz and Alice feature highly authentic, class-appropriate dialogue with fitting exclamations ('Christ almighty', 'shivers'). Henry sounds literal and practical. The only detraction is the robotic repetition in the inspection asides. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless incorporation of 1403 domestic superstition. The offscreen technical limitations are entirely respected by keeping all secondary household drama and character relations spoken-about rather than requiring unmeetable NPCs to spawn. |
| **Fun, Stakes & Agency** | **4 / 5** | The tension between a maid protecting her job and a superstitious master chasing demons is a classic KCD2 trope. The agency granted by bribes, betrayal, and cover-ups provides an engaging gameplay loop. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Bump in the Night*) | **`SYMPATHETIC`** | The quest sympathetically breaks a longer module (`stories.md` / A Bump in the Night) into two standalone quests, correctly focusing this intro quest on Alice's ladder and her domestic secret to maintain pacing and suspense before the cellar stakeout. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Excellent use of period-attested domestic friction (servants sneaking out to dances over ladders, as seen in Gesta Romanorum #7341) and authentic 15th-century Bohemian superstition mechanics (laying blessed salt, demons resting on the day after the Lord's Day). |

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

### A. Requires Human Input (`3` issues)

- **[BLOCKER] L04** (narrative_sense) at `npc_quest_lines.report` (P3.25): The `tell_secret` hand-in dialogue is missing. Henry opts to betray Alice to her face, but the dialogue string used at hand-in (`report`) only mentions demons and never tells Kunz the secret, causing severe branch bleed when the journal proceeds to claim he did.
  - **Option 1:** Add a dedicated `report_secret` dialogue branch where Henry explicitly tells Kunz about the ladder and the dancing, and Kunz reacts appropriately.
  - **Option 2:** Route the betrayal choice seamlessly to a generic failure or angry state if no unique dialogue can be written, deleting the contradictory `log_completed_secret` entry.
- **[MAJOR] L05** (reward_world) at `npc_quest_text.thanks` (P1.26): The mechanical reward `reward_kind=rumour` (`slate_reward_text` about market credit) is never delivered in the hand-in dialogue. Kunz only mentions the narrative half-price bread.
  - **Option 1:** Append the rumor delivery ('I'll tell you who in the market owes whom...') directly to the `thanks` node.
  - **Option 2:** Change `reward_kind` to `none` in the quest mechanics if the rumor actually belongs to the sequel quest.
- **[MINOR] L08** (epistemic) at `npc_quest_lines.inspect_aside` (P2.09): Henry repetitively narrates the clues four times across `aside:ribbon_unmet` and multiple `inspect_aside` nodes. Additionally, he magically recognizes the cloth as matching Alice's dress before ever laying eyes on her.
  - **Option 1:** Consolidate the multiple `inspect_aside` lines into a single smooth deduction.
  - **Option 2:** Replace the premature recognition of Alice's dress with a generic observation like 'A woman's dark red dress', saving the concrete connection for when he actually meets and confronts her.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[BLOCKER] L01** (epistemic) at `npc_quest_lines.lie` (P5.12): Henry magically knows Alice's exact secret (sneaking out to go dancing) without ever investigating the clues or talking to her. The lie must be an invention.
  - *Proposed Rewrite:* "She claims it's just rats in the walls and the wind rattling the shutters, nothing more."
- **[BLOCKER] L02** (epistemic) at `npc_quest_lines.lie_reply` (P5.13): Kunz's reply assumes Henry told him about Alice dancing, which breaks epistemic hygiene on the lie path.
  - *Proposed Rewrite:* "Rats? Christ almighty, they must be the size of badgers to make that racket! But if that's all it is, I suppose I can put out some poison. Come by my stall anytime and you'll have my bread at half price, as promised."
- **[BLOCKER] L03** (epistemic) at `npc_quest_lines.log_completed_lied` (P5.14): The journal records Henry lying about Alice dancing, which he cannot know. It must match the newly invented mundane lie.
  - *Proposed Rewrite:* "I told Kunz the noises were just rats in the walls, closing the matter early. Relieved it was no demon, he promised to put out poison and sell me his bread at half price."
- **[MAJOR] L06** (reward_world) at `npc_quest_lines.confront_beg` (P4.20): Alice offers a bribe of 'fifteen groschen', but the engine block defines `pay_groschen=10`. To avoid a text-to-inventory mismatch, the dialogue should match the mechanical value.
  - *Proposed Rewrite:* "Please, no! If he puts me out on the street I have nowhere to go! Look, I have ten groschen saved from my wages. Take it, just swear you will not tell him!"
- **[MAJOR] L07** (reward_world) at `npc_quest_lines.confront_bribe` (P4.21): Henry demands 'fifteen groschen', contradicting the expected engine value of 10 groschen.
  - *Proposed Rewrite:* "Give me the ten groschen, and I will keep your dancing to myself."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Plays well overall, though the four back-to-back asides during inspection are clunky. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Henry miraculously identifies the scrap of cloth as matching Alice's dress before he has ever met her. |
| `tell_secret` | Betray Secret to Giver (`tell_secret` -> `turnin_angry`) | `quiet` | — | **BROKEN** | Henry never actually tells Kunz the secret in the dialogue sequence (reverting to the generic demon report), yet the journal updates as if he successfully betrayed her. |
| `alice_bribe` | Extort Holder Over Clues (`confront_bribe`) | `truth` | — | **MINOR_ISSUES** | The dialogue text cites a 15 groschen bribe, conflicting with standard mechanical blocks that default to 10. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Henry magically uses Alice's real secret (dancing) as a fabricated lie without having investigated anything. The lie needs to be a blind invention. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | The silent refusal paths and Kunz's angry dismissal trigger correctly. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | A dry, functionally sound contingency path. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Cleanly aborts the quest as expected. |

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
18. **Alice:** *"Shh, keep your voice down! Alright, some nights I climb out my upstairs window to go dancing, so maybe I made some noise outside. Please do not tell Master Kunz, he will throw me out! But I swear the cellar is truly haunted. Mysterious chalk symbols keep appearing down there day to day, and I hear heavy footsteps even with the cellar door locked and barred, though never on a Monday. Proof of devilish forces, resting the day after the Lord's Day! Nobody has dared stay the night down there. Maybe you would?"*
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
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Why did the bailiff laugh at you? What is going …"` → `"Have you checked the cellar or asked Alice yours…"` → `"I will look around your house and yard and have …"` → `"Alice has been sneaking out her window at night …"`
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

