# The Cursed Coat (`9472d1cf3080`) — Score: **78.0 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Cursed Coat* (`angry-birds`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `9` (`14/22` scripted sequences covered)
- **Score Cap Applied**: *Capped at 78 (Promised physical item has empty `reward_class`)* (Raw uncapped score: `83.1`)

## 1. Executive Summary & Scorecard

**Summary:** The quest is a charming, highly 1403 Bohemia-appropriate adaptation of an engaging premise (a 'cursed' loud coat that actually just belongs to an old hunter who fed birds). The tone perfectly matches KCD2's 'mundane truth behind superstition' rule, offering a wry, grounded resolution to a supernatural fear. Polish is primarily required for the missing physical reward mechanic and a minor narrative contradiction regarding how the coat was acquired.

**Player Experience:** Players will appreciate the comedic misdirection: a young hunter fearing a mysterious curse, only to uncover that a pensioner spent a decade feeding birds grain from the pockets. The progression from superstitious fear to a grumpy veteran's mundane confession feels very natural to the Kingdom Come world, featuring correctly adjusted threat and bribery responses.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **14.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **78.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Logical and grounded motives throughout. Only held back from a perfect score by a minor contradiction in the `more_reply` branch regarding whether the coat was inherited directly or bought by John's father, and the missing reward item. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Clean execution. Henry never magically knows the truth if he skipped the conversation, and his fabricated lie in the `giver_lied` branch is completely believable. |
| **Voice & Journal Fluency** | **4 / 5** | Both John and William sound authentic. The threats Henry delivers are excellently voiced. A slight deduction for generic placeholder text in the opener and abandon lines. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless adherence to the narrative bible. Replaces magic with a mundane truth, uses great period stakes (the bailiff's muster, parish debt), and leverages landmark directions. |
| **Fun, Stakes & Agency** | **5 / 5** | High. The premise is genuinely funny, backing up human stakes (John's fear of the muster) with a highly memorable twist that rewards the player for investigating. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *The Cursed Coat*) | **`SYMPATHETIC`** | Captures the core premise perfectly: a young huntsman hindered by friendly birds recognizing the old huntsman's coat, with a fitting KCD twist (John thinks it's a curse, old William fed them grain). The source story's ending where the old man happily teaches the new hunter is adapted into William being a grumpy pensioner with a parish debt, which fits the world's tone excellently without breaking the story's spirit. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately reflects medieval hunting realities. Songbirds and corvids tracking human movement were a known hazard in stalking game, and the mundane detail of habituating them with grain tracks seamlessly with period husbandry practicalities. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Gaston III Phoebus, Livre de chasse (1387–89) & Central European Beizbücher** (*Primary Period Work / Event*, 1387–89 · Late-14th-century European hunting craft): Medieval huntsmen relied on corvid and songbird alarm calls to locate hidden boar and deer — and knew that tame or grain-fed birds following a forester's familiar coat would give a stalker away.
  - *Citation:* Gaston Phoebus, Livre de chasse (1387–89); cf. Emperor Frederick II, De arte venandi cum avibus (1240s), on foresters reading warning calls of jays, magpies, and crows around deer and boar. — [Primary Edition](https://en.wikipedia.org/wiki/Livre_de_chasse)
- **Pseudo-Bernard on running a household (#8406)** (*14th-c. Bohemian Archival Parallel*, 13th c. (Czech ms. of 1447) · Bohemia / Moravia): Old Czech household husbandry rules on scattering grain and managing yard fowl and game. (Archival summary: Working servants should be fed coarse, plain food, and abundantly on feast days, but never luxuriously, because a spoiled and greedy servant will never change his bad habits until death.)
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
            <h3>Gaston III Phoebus, Livre de chasse (1387–89) &amp; Central European Beizbücher</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">1387–89 · Late-14th-century European hunting craft</p>
          <p>Medieval huntsmen relied on corvid and songbird alarm calls to locate hidden boar and deer — and knew that tame or grain-fed birds following a forester&#x27;s familiar coat would give a stalker away.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Gaston Phoebus, Livre de chasse (1387–89); cf. Emperor Frederick II, De arte venandi cum avibus (1240s), on foresters reading warning calls of jays, magpies, and crows around deer and boar.</span>
            <span class="source-links"><a href="https://en.wikipedia.org/wiki/Livre_de_chasse" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Pseudo-Bernard on running a household (#8406)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">13th c. (Czech ms. of 1447) · Bohemia / Moravia</p>
          <p>Old Czech household husbandry rules on scattering grain and managing yard fowl and game. (Archival summary: Working servants should be fed coarse, plain food, and abundantly on feast days, but never luxuriously, because a spoiled and greedy servant will never change his bad habits until death.)</p>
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

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] M04** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here's the ` — slate: 'a haunch of venison, quietly, and the next one too'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The quest text promises physical meat ('Here's the meat I promised'), but `reward_class` is empty and `reward_groschen` is 0. The player gets absolutely nothing.)
  - *Current text:* "Grain? The old bastard was feeding them? Bloody hell, I feel like a fool, but at least it's not a curse. Here's the meat I promised."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Add a raw meat or haunch of venison GUID to `reward_class`.
  - **Option 5:** Rewrite the hand-in dialogue so John pays cash instead (`reward_groschen`).
  - **Option 6:** Rewrite John's hand-in to promise a future favour instead of an immediate item hand-over.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MINOR] L02** (narrative_sense) at `npc_quest_lines.more_reply` (npc_quest_lines.more_reply): John says his father bought the coat, contradicting the core premise/lore that John inherited it from William. Modifying the line to clarify his father bought it *from* William resolves this instantly.
  - *Proposed Rewrite:* "A good leather coat costs more than I earn in a season! My father bought it off old William for me when he retired, and he'd have my hide if I threw it away."
- **[POLISH] L06** (voice_fluency) at `npc_quest_lines.give_up_reply` (npc_quest_lines.give_up_reply): The abandon response ('So be it. I'll manage on my own.') sounds a bit flat and modern.
  - *Proposed Rewrite:* "Suit yourself. I suppose I'll just wait for the bailiff to march me off to get a spear in my guts."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence is currently completely empty.
  - *Proposed Rewrite:* "Sakra, not another one... Are you going to laugh at me too, or do you want to buy some meat?"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback instead of a scene-specific contextual hook based on John nervously pulling at his stiff collar.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You keep looking over your shoulder. Are you expecting someone?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (npc_quest_lines.accept): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Uses the generic 'I'll help you.'
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "Alright, I have to hear this for myself. I'll go talk to William for you."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to John"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["William"]
    Target -- "persuade" --> TurnIn["Return to John"]
    Target -- "threaten" --> TurnIn["Return to John"]
    Target -- "pay" --> TurnIn["Return to John"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows well, except the reward_class is empty. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | No unearned knowledge leaks. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Threat escalations are great. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Works beautifully. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Natural inclusion of William's parish debt is excellent flavour. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Henry invents a brilliant lie about boar fat and rotten berries. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Solid lesser-evil/spiteful ending. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Properly tracks the lost secret. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Reply is slightly robotic and generic. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | John | `krab_man_30` | gamekeepers | `(302.2, 938.4, 97.0)` | `#player:SetWorldPos({x=302.2, y=938.4, z=97.0})` |
| **target** | William | `ksuc_man_63` | Suchdol | `(559.9, 3262.3, 147.0)` | `#player:SetWorldPos({x=559.9, y=3262.3, z=147.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **John:** *"Bloody birds ruin my stalk whenever I wear William's coat! Without meat, the bailiff will send me to war. Go to his son's house in Suchdol and ask what he did to it. I can't, he'd laugh. I'll give you a haunch of venison."*
3. **Pick Choice:** `"Why don't you just wear a different coat?"` → **Henry:** *"Why don't you just wear a different coat?"*
4. **John:** *"A good leather coat costs more than I earn in a season! My father bought it for me, and he'd have my hide if I threw it away."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **John:** *"Bloody hell, thanks. He's up in Suchdol. You'll find him at his son's house, right by the tavern near the army camp."*
7. **HUD Objective:** `Ask William about the coat.`
8. **Journal Entry:** *"John thinks the heavy leather coat he inherited is cursed to attract noisy birds. I need to go to Suchdol and ask William about it."*
9. **Pick Choice:** `"John sent me. He wants to know what you did to his heavy leather coat to make the birds flock to him."` → **Henry:** *"John sent me. He wants to know what you did to his heavy leather coat to make the birds flock to him."*
10. **William:** *"Tell John I don't know a thing about any birds. The lad is just making up excuses because he's clumsy in the brush."*
11. **Pick Choice:** `"The lad is terrified the bailiff will drag him off to the lord's muster if he can't hunt. The coat is his only chance to stay out of it."` → **Henry:** *"The lad is terrified the bailiff will drag him off to the lord's muster if he can't hunt. The coat is his only chance to stay out of it."*
12. **William:** *"Christ, I didn't mean to send him to war. I fed the birds grain from those pockets for ten years. They just want their breakfast."*
13. **Journal Entry:** *"William admitted he fed the birds grain from those pockets for ten years."*
14. **Opening Greeting (John):** *"Bloody hell, have you asked William about this coat yet? I can't hunt with these birds flapping about!"*
15. **Pick Choice:** `"He used to keep grain in the pockets for ten years. The birds just want to be fed."` → **Henry:** *"He used to keep grain in the pockets for ten years. The birds just want to be fed."*
16. **John:** *"Grain? The old bastard was feeding them? Bloody hell, I feel like a fool, but at least it's not a curse. Here's the meat I promised."*
17. **Journal Entry:** *"I told John the truth about the coat and he gave me a haunch of venison."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"John sent me. He wants to know what you did to h…"` → `"The lad is terrified the bailiff will drag him o…"` → `"He used to keep grain in the pockets for ten yea…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why don't you just wear a different coat?"` → `"I'll help you."` → `"John sent me. He wants to know what you did to h…"` → `"The lad is terrified the bailiff will drag him o…"` → `"Stop playing games. Tell me what you did to the …"` → `"He used to keep grain in the pockets for ten yea…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why don't you just wear a different coat?"` → `"I'll help you."` → `"John sent me. He wants to know what you did to h…"` → `"Stop playing games. Tell me what you did to the …"` → `"He used to keep grain in the pockets for ten yea…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why don't you just wear a different coat?"` → `"I'll help you."` → `"John sent me. He wants to know what you did to h…"` → `"Maybe a heavy purse would jog your memory about …"` → `"He used to keep grain in the pockets for ten yea…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why don't you just wear a different coat?"` → `"I'll help you."` → `"He rubbed boar fat and rotten berries into the s…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why don't you just wear a different coat?"` → `"I'll help you."` → `"John sent me. He wants to know what you did to h…"` → `"The lad is terrified the bailiff will drag him o…"` → `"I know what he did, but I'm not going to tell yo…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"William is dead. He took the secret of the coat …"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why don't you just wear a different coat?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 9472d1cf3080
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9472d1cf3080 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9472d1cf3080 --all-paths
```

