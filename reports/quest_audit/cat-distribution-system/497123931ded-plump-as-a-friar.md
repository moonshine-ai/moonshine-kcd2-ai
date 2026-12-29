# Plump as a Friar (`497123931ded`) — Score: **80.8 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Sweepings and Strays* (`cat-distribution-system`) | **Kind**: `seek` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `4` (`11/14` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** An excellent, highly authentic KCD2 micro-quest that perfectly captures the mundane, domestic stakes of 1403 Bohemia. The custom trail mechanic (following the cat's audio/movement to the kittens) paired with the neighbourhood investigation is charming and well-executed. The scripted quest dialogue and journals are flawless; however, severe epistemic leaks in the NPCs' freeform Chat metadata (ungated knowledge topics and spoiler-filled persona cards) threaten to reveal the mystery before the quest even begins.

**Player Experience:** Players will love this cozy, grounded slice-of-life quest. The progression from superstitious gossip to a perfectly mundane, heartwarming resolution (a litter of kittens) feels incredibly native to the game. The offscreen reward of a 'hot supper' is handled correctly as flavour rather than a broken recurring mechanic. The only risk to the experience is if a player engages the neighbours in freeform Chat before meeting Mabel, as several un-gated topics will immediately spill the beans about feeding the cat and seeing it head to the hen yards.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **24.7** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **17.1** | 20.0 |
| **Overall Quality Score** | **80.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | The plot causality is airtight, the transition from investigation to tracking makes perfect mechanical sense, and the offscreen reward is handled elegantly within engine limits. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | The scripted paths are clean, but freeform Chat metadata is disastrously leaky. Three NPCs have ungated knowledge topics about the quest's central mystery, and one has the spoiler written directly into her active persona card. |
| **Voice & Journal Fluency** | **5 / 5** | Absolutely pitch-perfect KCD2 tone. 'Plump as a friar', 'Lord preserve us', and Henry's wry, observant asides read exactly like shipped dialogue. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Nails the mandate that 'belief is always sincere and the explanation is always mundane'. The gallows-humour giver-dead log is excellent. |
| **Fun, Stakes & Agency** | **4 / 5** | A charming, low-stakes domestic quest that uses neighbourhood relationships effectively. The refusal/quiet path offers great player agency with a fittingly petty consequence. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Sweepings and Strays*) | **`SYMPATHETIC`** | A brilliant adaptation of the original prompt. Compressing the search into a seamless hub-and-spoke investigation followed by an immersive audio/movement trail elevates the design while retaining the full emotional core of the source story. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Flawless integration of period attitudes towards cats, accurately reflecting both the 13th-century papal suspicion (voiced perfectly by Sibyl) and the practical reality of mousers in burgher yards (noted by Bartholomaeus Anglicus). |

**Documented Scope / Pacing Adaptations:**
- Titled 'Plump as a Friar' in-game; preserves the full neighbourhood inquiry (including Sibyl Bauer's 'devil's playthings' superstition and two neighbours feeding scraps) and the live step-by-step cat audio/movement trail to Maggie's litter of newborn kittens.

**Primary Historical Sources & Citations** *(Live on `kcd2.moonshine.ai/quests/plump-as-a-friar.html`)*:
- **Bartholomaeus Anglicus, De proprietatibus rerum, Book XVIII, c. 76 (De murilego / musione)** (*Primary Period Work / Event*, 13th–14th c. · Circulated across Latin & Czech clerical libraries): Standard medieval encyclopaedic portrait of the domestic tabby mouser (murilegus / cattus): playful in youth, a fierce hunter of mice in grain-stores and hen-yards, and fiercely protective of a hidden litter.
  - *Citation:* Bartholomaeus Anglicus, De proprietatibus rerum (c. 1240; widely copied in 14th-century Prague university & monastic manuscripts), Lib. XVIII, cap. 76 ('De musione / murilego'). — [Primary Edition](https://archive.org/details/medievalencastle00steeuoft)
- **Pope Gregory IX, Papal Bull Vox in Rama (1233)** (*Primary Period Work / Event*, 1233 · Mainz & Central Europe): Monumental papal letter associating cats with diabolical night gatherings — the theological root of medieval European suspicion (voiced by Sibyl Bauer) that cats were 'the devil's playthings'.
  - *Citation:* Gregory IX, Vox in Rama (11–13 June 1233), in Epistolae saeculi XIII e regestis pontificum Romanorum, ed. C. Rodenberg, MGH (1883), no. 537. — [Primary Edition](https://en.wikipedia.org/wiki/Vox_in_Rama)
- **Old Czech satires (Hradec ms.) (#7123)** (*14th-c. Bohemian Archival Parallel*, c. 1340–1400 · Bohemia / Moravia): Mid-14th-century Old Czech *Desatero kázanie božie* (Hradec Manuscript) condemning townsfolk who see witchcraft, charms, and devilry in everyday neighbourhood life — echoing Sibyl Bauer's suspicion on Wine Street. (Archival summary: People break the first commandment by consulting old women for magical charms.)
  - *Citation:* Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 56 [Record #7123]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=56) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1409/60.jpg)
  - *Primary Excerpt (trans.):* "they do not hold God as God, when they seek magic from an old woman."
- **Pseudo-Bernard on running a household (#8406)** (*14th-c. Bohemian Archival Parallel*, 13th c. (Czech ms. of 1447) · Bohemia / Moravia): Late-14th-century Old Czech household manual (*Řeč Bernarda doktora o řádném hospodářství*) on plain kitchen fare and scraps in burgher yards. (Archival summary: Working servants should be fed coarse, plain food, and abundantly on feast days, but never luxuriously, because a spoiled and greedy servant will never change his bad habits until death.)
  - *Citation:* oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), Řeč Bernarda doktora k velebnému a statečnému rytieři Rejmundovi o řádném hospodářství (2021), p. 174r [Record #8406]. — [Primary Edition](https://vokabular.ujc.cas.cz/moduly/edicni/edice/106bea81-ac2c-4aee-b699-c9e5700b4a8b/plny-text/s-aparatem/folio/174r)
  - *Primary Excerpt (trans.):* "Feed your working servants with coarse and unluxurious food, and on feast days abundantly, but always unluxuriously feed the servants. For a person who tears loose and makes himself greedy, will hardly change his habits otherwise than by death."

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
            <h3>Bartholomaeus Anglicus, De proprietatibus rerum, Book XVIII, c. 76 (De murilego / musione)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">13th–14th c. · Circulated across Latin &amp; Czech clerical libraries</p>
          <p>Standard medieval encyclopaedic portrait of the domestic tabby mouser (murilegus / cattus): playful in youth, a fierce hunter of mice in grain-stores and hen-yards, and fiercely protective of a hidden litter.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Bartholomaeus Anglicus, De proprietatibus rerum (c. 1240; widely copied in 14th-century Prague university &amp; monastic manuscripts), Lib. XVIII, cap. 76 (&#x27;De musione / murilego&#x27;).</span>
            <span class="source-links"><a href="https://archive.org/details/medievalencastle00steeuoft" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Pope Gregory IX, Papal Bull Vox in Rama (1233)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">1233 · Mainz &amp; Central Europe</p>
          <p>Monumental papal letter associating cats with diabolical night gatherings — the theological root of medieval European suspicion (voiced by Sibyl Bauer) that cats were &#x27;the devil&#x27;s playthings&#x27;.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Gregory IX, Vox in Rama (11–13 June 1233), in Epistolae saeculi XIII e regestis pontificum Romanorum, ed. C. Rodenberg, MGH (1883), no. 537.</span>
            <span class="source-links"><a href="https://en.wikipedia.org/wiki/Vox_in_Rama" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech satires (Hradec ms.) (#7123)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1340–1400 · Bohemia / Moravia</p>
          <p>Mid-14th-century Old Czech *Desatero kázanie božie* (Hradec Manuscript) condemning townsfolk who see witchcraft, charms, and devilry in everyday neighbourhood life — echoing Sibyl Bauer&#x27;s suspicion on Wine Street. (Archival summary: People break the first commandment by consulting old women for magical charms.)</p>
          <blockquote class="source-quote">&ldquo;they do not hold God as God, when they seek magic from an old woman.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 56 [Record #7123].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=56" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1409/60.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Pseudo-Bernard on running a household (#8406)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">13th c. (Czech ms. of 1447) · Bohemia / Moravia</p>
          <p>Late-14th-century Old Czech household manual (*Řeč Bernarda doktora o řádném hospodářství*) on plain kitchen fare and scraps in burgher yards. (Archival summary: Working servants should be fed coarse, plain food, and abundantly on feast days, but never luxuriously, because a spoiled and greedy servant will never change his bad habits until death.)</p>
          <blockquote class="source-quote">&ldquo;Feed your working servants with coarse and unluxurious food, and on feast days abundantly, but always unluxuriously feed the servants. For a person who tears loose and makes himself greedy, will hardly change his habits otherwise than by death.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), Řeč Bernarda doktora k velebnému a statečnému rytieři Rejmundovi o řádném hospodářství (2021), p. 174r [Record #8406].</span>
            <span class="source-links"><a href="https://vokabular.ujc.cas.cz/moduly/edicni/edice/106bea81-ac2c-4aee-b699-c9e5700b4a8b/plny-text/s-aparatem/folio/174r" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The cast bios heavily support their roles, but three of the clue-givers have ungated Chat knowledge topics that prematurely leak the quest. Additionally, Sibyl Bauer's physical clothing is far too expensive for her described poverty, and Lene's active prompt card explicitly instructs the AI to confess the quest's secret.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Mabel Eldris (`kkut_additive_woman_42`) | townsman | burgher (~198g): bareheaded | **`PASS`** | Bio and routine align well with her role as the worried mother hen of Wine Street. |
| **clue_1** | Sibyl Bauer (`kkut_additive_woman_41`) | townsman | burgher (~147g): clothes: Festive dress; bareheaded | **`RECAST_NPC`** | Her KCD2 body wears a Festive dress (~147g), which violently clashes with her bio description as a poor woman living in a cramped room who borrows tools to survive. |
| **clue_2** | Christine Cooper (`kkut_extras_woman_30`) | townsman | burgher (~107g): clothes: Work dress; headwear: Women's hood | **`UPDATE_BIO`** | Her 'the_cat_fed' knowledge topic is ungated, allowing the player to extract the cat clue via Chat before the quest starts. |
| **clue_3** | Lene (`kkut_woman_105`) | wench *(routine: maidservant)* | villager_or_trade (~64g): clothes: Work dress; headwear: Work headscarf | **`UPDATE_BIO`** | Her active persona card and her 'the_cat_yards' knowledge topic both contain major spoilers that will cause the AI to leak the clue prematurely. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_woman_105].card` (Lene's card): Lene's active persona card explicitly reveals she fed the cat and saw it go to the hen yards. If the player opens freeform Chat before the quest, the AI will prematurely leak the quest's mystery.
  - *Proposed Bio Update:* "You look at the ground when you speak, and the words come tumbling out in a nervous rush. You constantly wring your hands or wipe them on your apron. You are terrified because you pawned Eberhard Preng's war gear to Karl the pawnbroker to buy shoes, and you cannot afford to redeem it before the muster. When asked what is wrong, you mutter about the pawned war gear."
- **[MAJOR] L02** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_woman_105:the_cat_yards].after_quest` (Lene's knowledge): Lene's specific knowledge topic about the cat going to the hen yards is ungated. In freeform chat, the player can ask about this and get the clue before starting the quest.
  - *Proposed Bio Update:* "497123931ded"
- **[MAJOR] L03** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_extras_woman_30:the_cat_fed].after_quest` (Christine Cooper's knowledge): Christine's knowledge topic about feeding the cat is ungated, allowing the player to extract the clue via freeform Chat before the quest begins.
  - *Proposed Bio Update:* "497123931ded"
- **[MAJOR] L04** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_woman_41:the_cat].after_quest` (Sibyl Bauer's knowledge): Sibyl's knowledge topic about Mabel's cat is ungated, leaking her reaction prematurely if spoken to in Chat before the quest.
  - *Proposed Bio Update:* "497123931ded"
- **[MINOR] L05** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[clue_1:kkut_additive_woman_41]` (Sibyl Bauer's appearance): Sibyl's bio describes her as living in a cramped room and borrowing tools to survive, yet her KCD2 body wears an expensive Festive dress (~147g), which is far too wealthy for her described status.
  - *Recast / Bio Action:* "kkut_woman_16"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Mabel Eldris"]) --> Offer["Offer (seek)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> WorldObj["Complete seek Objective"] --> TurnIn["Return to Mabel Eldris"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows smoothly with excellent conversational stitching. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Mabel naturally volunteers the neighbours' names in her 'agreed' line, preventing any epistemic jumps if the player skips the optional question. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | A highly authentic rogue option where Henry's refusal to share the discovery costs him the supper, perfectly documented in the journal. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard, functional abandonment flow. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Mabel Eldris | `kkut_additive_woman_42` | Kuttenberg | `(2985.0, 862.0, 0.0)` | `#player:SetWorldPos({x=2985.0, y=862.0, z=0.0})` |
| **clue_1** | Sibyl Bauer | `kkut_additive_woman_41` | Kuttenberg | — | — |
| **clue_2** | Christine Cooper | `kkut_extras_woman_30` | Kuttenberg | — | — |
| **clue_3** | Lene | `kkut_woman_105` | Kuttenberg | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Walk-Up Hail (Mabel Eldris):** *"You there! Young man, you've got the legs for it. Have you seen a cat go by? A big grey tabby, fat as a friar."*
2. **Opening Greeting (Mabel Eldris):** *"There you are. Don't look so wary, I only want a word about my cat. Maggie hasn't come home in days. You've eyes in your head and legs under you, which is more than I've got to spare today."*
3. **Pick Choice:** `"A cat, you said. Go on, then."` → **Henry:** *"A cat, you said. Go on, then."*
4. **Mabel Eldris:** *"I've asked at every door round here about her and had nothing but shrugs. Somebody knows something. Go and ask them, look for her, and there's a hot supper in it for you."*
5. **Pick Choice:** `"Who round here would know?"` → **Henry:** *"Who round here would know?"*
6. **Mabel Eldris:** *"Christine Cooper and Lene the maid are always about. Sibyl watches from her window, though she's more likely to cross herself than give a straight answer."*
7. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
8. **Mabel Eldris:** *"Praise the saints. Start with Sibyl Bauer or Christine Cooper, they see everything that goes on around here, and Lene, the tailor's maid, is always about. Just don't let Sibyl preach your ear off."*
9. **HUD Objective:** `Ask the neighbours about Mabel's cat.`
10. **Journal Entry:** *"Mabel Eldris's cat Maggie, a big grey tabby, has not come home in days. She has asked round the neighbourhood and been told nothing. The neighbours may say more to me than to her."*
11. **Pick Choice:** `"Have you seen Mabel Eldris's cat?"` → **Henry:** *"Have you seen Mabel Eldris's cat?"*
12. **Sibyl Bauer:** *"Mabel's cat? I know nothing about it, and I want to know nothing. Cats are the devil's playthings, slipping through the shadows and carrying disease. If the creature has gone, Lord preserve us, it's for the best, though I'll not say so to her face."*
13. **Pick Choice:** `"Have you seen Mabel Eldris's cat?"` → **Henry:** *"Have you seen Mabel Eldris's cat?"*
14. **Christine Cooper:** *"I fed Mabel's cat, yes. The grey tabby came begging, and I gave it scraps. I thought it was just a stray with a fat belly. I saw it wander off towards the hen yards behind Wine Street, looking for a quiet place."*
15. **Pick Choice:** `"Have you seen Mabel Eldris's cat?"` → **Henry:** *"Have you seen Mabel Eldris's cat?"*
16. **Lene:** *"God preserve us, yes. Christine and I fed that grey tabby. We thought it was just a fat stray begging at the doors. I saw it waddle off toward the hen yards behind Wine Street. It was plump as a friar, that much is certain."*
17. **Henry Self-Talk (`SayAside`):** *"A big grey tabby, and greedy-looking with it. That'll be Mabel's Maggie. Let's see where she's off to."*
18. **Henry Self-Talk (`SayAside`):** *"Well now. Kittens. So that's where the extra feeding went. Mabel will want to hear of this."*
19. **Opening Greeting (Mabel Eldris):** *"Ay, have you had any luck finding my Maggie? I reckon someone round here knows something they're not telling."*
20. **Pick Choice:** `"I found her. She's lying up by the hen coops behind Wine Street with a litter of newborn kittens, yowling her head off."` → **Henry:** *"I found her. She's lying up by the hen coops behind Wine Street with a litter of newborn kittens, yowling her head off."*
21. **Mabel Eldris:** *"Kittens! So that's where the fat went, the sly madam. I'll fetch the lot home tonight and share the kittens round the neighbours. Come to the back door after."*
22. **Journal Entry:** *"I told Mabel Eldris her Maggie is lying up by the hen coops with a litter of kittens. She was as pleased as I have seen her, and will share them round."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"A cat, you said. Go on, then."` → `"I'll help you."` → `"Have you seen Mabel Eldris's cat?"` → `"Have you seen Mabel Eldris's cat?"` → `"Have you seen Mabel Eldris's cat?"` → `"I found her. She's lying up by the hen coops beh…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"A cat, you said. Go on, then."` → `"Who round here would know?"` → `"I'll help you."` → `"Have you seen Mabel Eldris's cat?"` → `"Have you seen Mabel Eldris's cat?"` → `"Have you seen Mabel Eldris's cat?"` → `"I went looking. What I found is my business."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"A cat, you said. Go on, then."` → `"Who round here would know?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 497123931ded
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 497123931ded --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 497123931ded --all-paths
```

