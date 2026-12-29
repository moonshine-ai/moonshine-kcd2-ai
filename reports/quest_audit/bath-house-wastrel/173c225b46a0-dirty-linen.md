# Dirty Linen (`173c225b46a0`) — Score: **63.4 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Dirty Linen* (`bath-house-wastrel`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`14/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A strong, grounded domestic quest about pride and poverty, adapted sympathetically from the source story. However, it suffers from a broken 'pay' branch economy (net zero profit) and severe NPC routine/bio mismatches, particularly Andreas's daily schedule and leaked cut-content in both characters' persona cards.

**Player Experience:** Players will enjoy the relatable stakes of a wife suspecting infidelity and the twist of a proud husband secretly working a menial job. The 'quiet' ending where Henry protects the husband's pride is a nice touch. However, the immersion breaks if the player uses the 'pay' option and earns no profit, or if they notice Andreas never actually goes to the bathhouse or the Italian Court in his daily routine.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **21.7** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **63.4** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The plot itself is solid, but the economic mismatch on the pay branch and Andreas's completely incorrect daily routine undermine the logic. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Generally clean, with no unearned knowledge. However, the persuade-fail fallback loops Henry and Andreas through their exact opening lines verbatim. |
| **Voice & Journal Fluency** | **5 / 5** | Excellent use of class voice. Christina's brisk, proud tone and Andreas's defensive, weary demeanor are distinct and authentic. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Fits the 1403 Bohemia setting well, though the engine mechanics failing to properly schedule Andreas at the bathhouse in the evening is a technical slip. |
| **Fun, Stakes & Agency** | **4 / 5** | High domestic stakes with a satisfying twist and a good opportunity for Henry to exercise moral latitude (the 'quiet' ending). |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Dirty Linen*) | **`SYMPATHETIC`** | The quest wisely compresses the source story, dropping the fistfight and boss-negotiation to focus purely on the domestic tension between Christina and Andreas. The emotional core is intact. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Properly grounds the story in the Kuttenberg mason trade and the dual nature of period bathhouses as wash-houses and rowdy taverns. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Kutná Hora Wage-Miners (Havíři) & Bohemian Lazebníci (Bathhouse Guilds), c. 1400** (*Primary Period Work / Event*, Late 14th c. · Kutná Hora): Wage miners (havíři) worked shift-by-shift without guild protection under German mine-shareholders (těžaři/kverci), while urban bathhouses (lázně) served simultaneously as respectable wash-houses, surgical/cupping parlours, and rowdy evening taverns.
  - *Citation:* J. Bílek, Kutnohorské dolování 9 (Czech Museum of Silver); Sociální studia: 'Město a společnost: Kutná Hora v dlouhém 14. století' (Masaryk University). — [Primary Edition](https://journals.muni.cz/socialni_studia/article/download/5542/4640)
- **Visitation 1379–82 (#492)** (*14th-c. Bohemian Archival Parallel*, late 14th–early 15th c. · Hostomice (Hostomicz)): 1379–82 Prague archidiaconal visitation record of a heated bathhouse confrontation nearly coming to blows. (Archival summary: The vicar of Jince and two other priests played dice with a bathhouse keeper in Hostomice. They ended up cursing at each other with the worst words and nearly got into a physical fight.)
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 146 [Record #492]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=146) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/148.jpg)
  - *Primary Excerpt (trans.):* "on the morrow of All Saints lord Gilko, vicar in Jinecz, and two other priests in Hostomicz around Martin played dice with a certain bath-keeper and there, with the said witness present, they rebuked each other with the worst words, wanting to strike each o..."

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
            <h3>Kutná Hora Wage-Miners (Havíři) &amp; Bohemian Lazebníci (Bathhouse Guilds), c. 1400</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">Late 14th c. · Kutná Hora</p>
          <p>Wage miners (havíři) worked shift-by-shift without guild protection under German mine-shareholders (těžaři/kverci), while urban bathhouses (lázně) served simultaneously as respectable wash-houses, surgical/cupping parlours, and rowdy evening taverns.</p>
          <div class="source-cite-foot">
            <span class="source-bib">J. Bílek, Kutnohorské dolování 9 (Czech Museum of Silver); Sociální studia: &#x27;Město a společnost: Kutná Hora v dlouhém 14. století&#x27; (Masaryk University).</span>
            <span class="source-links"><a href="https://journals.muni.cz/socialni_studia/article/download/5542/4640" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#492)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Hostomice (Hostomicz)</p>
          <p>1379–82 Prague archidiaconal visitation record of a heated bathhouse confrontation nearly coming to blows. (Archival summary: The vicar of Jince and two other priests played dice with a bathhouse keeper in Hostomice. They ended up cursing at each other with the worst words and nearly got into a physical fight.)</p>
          <blockquote class="source-quote">&ldquo;on the morrow of All Saints lord Gilko, vicar in Jinecz, and two other priests in Hostomicz around Martin played dice with a certain bath-keeper and there, with the said witness present, they rebuked each other with the worst words, wanting to strike each other.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 146 [Record #492].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=146" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/148.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Both NPCs have severe inconsistencies. Andreas's daily routine does not match his job or residence, and his card leaks a plot point about extorting his boss. Christina's card and knowledge topics promise mining boots as a reward, which were cut from the quest in favor of groschen.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Christina Oswald (`kkut_extras_woman_158`) | townsman | burgher (~178g): clothes: Festive dress; headwear: Simple veil | **`UPDATE_BIO`** | Card and 'grandfathers_boots' knowledge promise boots as a reward, contradicting the 10 groschen payout. |
| **target** | Andreas Oswald (`kkut_additive_man_51`) | mason | burgher (~391g): clothes: Hunting coat; headwear: Felt cap, Hemmed hood | **`RECAST_NPC`** | Routine has him sleeping at an inn hub and mining/woodworking instead of masonry. Card leaks a cut plot about frightening his boss for coin. |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[BLOCKER] L01** (reward_world) at `npc_quest_lines.reward_groschen` (P5.12): Henry pays 10 groschen to Andreas on the 'pay' branch, but Christina's total reward for the quest is only 10 groschen. Henry makes zero profit.
  - **Option 1:** Increase Christina's reward_groschen to 20 or 30 so Henry makes a profit.
  - **Option 2:** Change the 'pay_groschen' amount for Andreas to a smaller bribe like 2 or 3 groschen.
  - **Option 3:** Remove the 'pay' branch entirely, as Andreas is hiding his shame, not trying to extort Henry.
- **[MINOR] L05** (voice_fluency) at `npc_quest_lines.open` (P3.14): If the player fails the 'persuade' check, the fallback loop causes Henry and Andreas to repeat their exact 'open' and 'refuse' lines verbatim, breaking conversational flow.
  - **Option 1:** Add alternate 'open_2' and 'refuse_2' lines for the fallback loop.
  - **Option 2:** Allow the player to trigger 'threaten' directly from the 'persuade_no' node without looping back through the opener.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L02** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_additive_man_51]` (Andreas Oswald): Andreas's KCD2 routine does not match his role. He is supposed to be a mason living with Christina, but his schedule has him sleeping at an inn hub, doing mining/woodwork, and never visiting the bathhouse.
  - *Recast / Bio Action:* "Recast Andreas Oswald to a townsman/mason NPC whose daily schedule includes sleeping at `ceska parcel09` and who can be scheduled at the bathhouse in the evening."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_extras_woman_158].card` (Christina Oswald): Christina's card explicitly promises her grandfather's metal-toed mining boots as payment, but the quest only rewards 10 groschen due to engine limitations cutting the boots.
  - *Proposed Bio Update:* "You speak briskly, crossing your arms and sighing heavily. You use the phrase 'Lord above' when exasperated and refuse to raise your voice in public. The first thing on your mind is your husband Andreas: you suspect he is drinking and spending his wages on a wench at Henslin Binder's bathhouse, and you want a stranger to go in and find the truth. You offer a few groschen from your household money as payment for the truth. When someone asks what is wrong, you name this trouble immediately. You often rub your arms as if you are cold."
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_51].card` (Andreas Oswald): Andreas's card leaks a cut plot point about wanting to hire a stranger to frighten Henslin Binder for unpaid wages. In this quest, his only role is hiding his floor-sweeping from his wife.
  - *Proposed Bio Update:* "You speak slowly and defensively, frequently using the words 'reckon' and 'plain fact'. You often rub your face or your sore knuckles when talking. Your greatest trouble is that your wages at the Italian Court were cut, forcing you to secretly sweep floors at Henslin Binder's bathhouse to pay the rent. You are hiding this second job from your wife Christina, letting her think you are out drinking instead, because you are too proud to admit you cannot provide. When asked what is wrong, you defensively insist a man is entitled to a jug of ale after work."
- **[MINOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_extras_woman_158:grandfathers_boots].text` (Christina Oswald): Christina's 'grandfathers_boots' knowledge topic discusses the boots that were cut from the quest as a reward. The text implies they might be given away, which is misleading.
  - *Proposed Bio Update:* "They were my grandfather's. Heavy mining boots with iron toes, meant to save a man's legs if the rock falls in the deep shafts. I keep them polished by the hearth. They are too small for Andreas, but they're the most valuable thing I own, and I'd never part with them. Real, honest work went into them."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Christina Oswald"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Andreas Oswald"]
    Target -- "persuade" --> TurnIn["Return to Christina Oswald"]
    Target -- "threaten" --> TurnIn["Return to Christina Oswald"]
    Target -- "pay" --> TurnIn["Return to Christina Oswald"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean exposition and resolution. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Henry assumes facts correctly based on the offer. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Repeats 'open' and 'refuse' lines verbatim after the failed persuasion. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Logical threat based on Christina's information. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Henry pays 10 groschen and receives 10 groschen, resulting in net zero profit. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Plausible lie that Christina readily accepts. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Excellent roleplay option allowing Henry to protect Andreas's pride. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Standard target dead handling. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandon handling. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Christina Oswald | `kkut_extras_woman_158` | Kuttenberg | — | — |
| **target** | Andreas Oswald | `kkut_additive_man_51` | Kuttenberg | `(3024.0, 687.0, 0.0)` | `#player:SetWorldPos({x=3024.0, y=687.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Christina Oswald):** *"Are you looking for work? I need a stranger's help."*
2. **Pick Choice:** `"You seem agitated. Is there something I can do?"` → **Henry:** *"You seem agitated. Is there something I can do?"*
3. **Christina Oswald:** *"My Andreas is a mason, but lately comes home smelling of the baths and sporting a black eye. He's squandering our rent at Henslin Binder's place at Hradecka. I can't cross that threshold. Find him and demand the truth, and I'll pay you."*
4. **Pick Choice:** `"How long has he been coming home late?"` → **Henry:** *"How long has he been coming home late?"*
5. **Christina Oswald:** *"Since before Lent. He used to come straight home from the Italian Court, but now he stinks of cheap wine and lye every single night."*
6. **Pick Choice:** `"I'll go to the bathhouse and ask him."` → **Henry:** *"I'll go to the bathhouse and ask him."*
7. **Christina Oswald:** *"Lord above, finally someone with sense. Henslin's bathhouse is just a short walk south-east of here. Find him and get the truth."*
8. **HUD Objective:** `Get the truth from Andreas.`
9. **Journal Entry:** *"Christina Oswald thinks her husband Andreas is seeing a woman at the bathhouse. She's too proud to go there herself, so she wants me to find him this evening and ask."*
10. **Pick Choice:** `"Your wife Christina sent me. She wants to know what you're really doing here every night, smelling of the baths and sporting a black eye."` → **Henry:** *"Your wife Christina sent me. She wants to know what you're really doing here every night, smelling of the baths and sporting a black eye."*
11. **Andreas Oswald:** *"Tell Christina a man who works hard stone all day is entitled to a bath and a jug of ale without being questioned by the whole town."*
12. **Pick Choice:** `"She thinks you're spending the rent on bath-maids. If you don't tell me, she'll probably come down here herself and cause a scene."` → **Henry:** *"She thinks you're spending the rent on bath-maids. If you don't tell me, she'll probably come down here herself and cause a scene."*
13. **Andreas Oswald:** *"Christ! Don't let her come here. Udo cut our wages, so I sweep Henslin's floors and throw out drunks for rent. Just don't tell the other masons."*
14. **Journal Entry:** *"Andreas confessed his wages were cut. He sweeps floors and throws out drunks at the bathhouse to make the rent, but was too ashamed to admit it."*
15. **Opening Greeting (Christina Oswald):** *"Tell me you've been to Henslin Binder's! Is my Andreas squandering our rent on those maids?"*
16. **Pick Choice:** `"He isn't seeing a bath-maid. His wages were cut, so he sweeps floors at the bathhouse to pay your rent."` → **Henry:** *"He isn't seeing a bath-maid. His wages were cut, so he sweeps floors at the bathhouse to pay your rent."*
17. **Christina Oswald:** *"Sweeping floors? My Andreas, hauling dirty water like a common servant? Lord above. Here's your coin, lad."*
18. **Journal Entry:** *"I told Christina the truth about Andreas sweeping floors at the bathhouse, and she paid me. She was more shocked that he was working like a servant than anything else."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You seem agitated. Is there something I can do?"` → `"I'll go to the bathhouse and ask him."` → `"Your wife Christina sent me. She wants to know w…"` → `"She thinks you're spending the rent on bath-maid…"` → `"He isn't seeing a bath-maid. His wages were cut,…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You seem agitated. Is there something I can do?"` → `"How long has he been coming home late?"` → `"I'll go to the bathhouse and ask him."` → `"Your wife Christina sent me. She wants to know w…"` → `"She thinks you're spending the rent on bath-maid…"` → `"Your wife Christina sent me. She wants to know w…"` → `"Tell me what you're doing, or I'll tell the othe…"` → `"He isn't seeing a bath-maid. His wages were cut,…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You seem agitated. Is there something I can do?"` → `"How long has he been coming home late?"` → `"I'll go to the bathhouse and ask him."` → `"Your wife Christina sent me. She wants to know w…"` → `"Tell me what you're doing, or I'll tell the othe…"` → `"He isn't seeing a bath-maid. His wages were cut,…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You seem agitated. Is there something I can do?"` → `"How long has he been coming home late?"` → `"I'll go to the bathhouse and ask him."` → `"Your wife Christina sent me. She wants to know w…"` → `"I'll give you a few groschen from my own purse i…"` → `"He isn't seeing a bath-maid. His wages were cut,…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You seem agitated. Is there something I can do?"` → `"How long has he been coming home late?"` → `"I'll go to the bathhouse and ask him."` → `"He's just drinking and throwing dice with the ot…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You seem agitated. Is there something I can do?"` → `"How long has he been coming home late?"` → `"I'll go to the bathhouse and ask him."` → `"Your wife Christina sent me. She wants to know w…"` → `"She thinks you're spending the rent on bath-maid…"` → `"I spoke to him, but it's not my place to tell yo…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You seem agitated. Is there something I can do?"` → `"I'll go to the bathhouse and ask him."` → `"Andreas is dead. He died before I could find out…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You seem agitated. Is there something I can do?"` → `"How long has he been coming home late?"` → `"I'll go to the bathhouse and ask him."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 173c225b46a0
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 173c225b46a0 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 173c225b46a0 --all-paths
```

