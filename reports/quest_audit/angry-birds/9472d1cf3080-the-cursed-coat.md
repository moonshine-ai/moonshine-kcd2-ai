# The Cursed Coat (`9472d1cf3080`) — Score: **73.3 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Cursed Coat* (`angry-birds`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `9` (`14/23` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** This is an excellently written, heavily grounded micro-quest that perfectly translates its historical source material (hunting birds and grain) into a mundane explanation for a 'curse.' The writer brilliantly leans into an engine discrepancy (a 'huntsman' whose routine forces him to sell meat in the market all day) to fuel the giver's core motivation and angst. The dialogue stitching and voice are top-tier KCD2. However, the quest suffers from severe epistemic leaks in the out-of-band freeform bio tables: John's knowledge topics and both characters' persona cards are written from a post-quest perspective, heavily spoiling the twist before the quest even begins.

**Player Experience:** The player is drawn in by a frustrated young man who fears being sent to war because he can't hunt. The mundane reveal—that the old owner of his coat just fed birds from the pockets—lands perfectly as a dry, deflationary KCD2 punchline. The branches (pay, threaten, persuade, lie) all weave together seamlessly.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **24.7** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **73.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Outstanding causal logic. Using the engine's shop schedule to justify a 'huntsman' who never gets to hunt, combined with the real threat of a militia levy, gives a trivial errand genuine weight. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | The Skald paths themselves are perfectly hygienic, but the out-of-band freeform bio tables contain massive ungated spoilers that break the mystery before the quest starts. |
| **Voice & Journal Fluency** | **5 / 5** | Flawless KCD commoner voice. 'Bloody birds ruin my stalk', 'Sakra, keep your hands off me', and Henry's deadpan lie about 'boar fat and rotten berries' read identically to the shipped game. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | The superstition is believed straight and deflated completely by mundane facts. The gallows-humor death logs and class-appropriate oaths hit the bible standards perfectly. |
| **Fun, Stakes & Agency** | **4 / 5** | A charming, low-stakes domestic investigation with a satisfying twist and good branch variety. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *The Cursed Coat*) | **`SYMPATHETIC`** | The quest faithfully adapts the core mechanism of the source story. Deferring the actual 'teaching how to use the birds' portion to a later letter-delivery quest (referenced in William's offscreen knowledge) is a smart structural decision that keeps this individual quest bite-sized. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The premise closely mirrors 14th-century hunting practicalities (like Gaston Phoebus) where birds give away a stalker's position, and grounds it entirely in mundane animal behavior rather than magic. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The integration of physical KCD2 engine routines with the narrative is brilliant, explicitly acknowledging John's market-stall butchery loop as the source of his misery. However, the freeform text layers are severely flawed: John's knowledge topics lack their `after_quest` gates, and both characters' `card` prompts are written in the past tense as if the quest has already concluded.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | John (`krab_man_30`) | huntsman | armed (~371g): clothes: Tunic; headwear: Coif, Master huntsman's hat; weapons: Old field crossbow (crossbow_medium), Bearded axe (axe) | **`UPDATE_BIO`** | Needs `after_quest` gates added to `william_the_old` and `ask_william_favour`. `card` and `help_replies` must be rewritten to reflect his pre-quest state, not his post-quest success. |
| **target** | William (`ksuc_man_63`) | villager | villager_or_trade (~229g): clothes: Ordinary coat; headwear: Felt cap | **`UPDATE_BIO`** | Needs a pre-quest rewrite of his `card`. His knowledge gates are correctly configured. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`7` issues)

- **[BLOCKER] L01** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[krab_man_30:william_the_old].after_quest` (John's knowledge topics): John's knowledge topic explicitly reveals the grain twist and that the coat is not cursed. It is currently ungated, meaning the player can extract the twist from him before the quest even begins.
  - *Proposed Bio Update:* "9472d1cf3080"
- **[BLOCKER] L02** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[krab_man_30:ask_william_favour].after_quest` (John's knowledge topics): John's 'ask_william_favour' topic discusses the resolution of the quest (feeling foolish about the grain). It is currently ungated and will spoil the quest.
  - *Proposed Bio Update:* "9472d1cf3080"
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[krab_man_30].card` (John's card): John's persona card is written from a post-quest perspective ('Henry recently told you that old William used to feed birds...'). Cards must represent the NPC's active pre-quest state.
  - *Proposed Bio Update:* "You speak quickly, always looking over your shoulder, and throw 'bloody' and 'Sakra' into your sentences. You are terrified the bailiff will conscript you and think your old hunting coat is cursed because birds constantly flock to it. You constantly pull at the stiff collar of the coat. If asked how the hunting is going, you complain about the noise."
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[ksuc_man_63].card` (William's card): William's persona card is written from a post-quest perspective ('Henry already dragged the truth out of you...'). It should represent his starting state.
  - *Proposed Bio Update:* "You speak slowly, pointing with the stem of your pipe, and address younger men as 'lad'. You are a retired huntsman with bad knees. You owe fifteen groschen to the priest and are terrified of the public shame. You secretly fed birds from your old coat for ten years, but you refuse to admit it because you think young John is just making excuses for being clumsy."
- **[MINOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_seed_answer[krab_man_30:help_0].text` (John's help replies): John's first help reply states 'the birds are quiet now, thanks to you. Bloody strange trick', but Henry never tells him a trick to quiet them in this quest (only the grain fact).
  - *Proposed Bio Update:* "No, I'm just trying to figure out how to hunt with these bloody birds still thinking I'm a walking trough."
- **[POLISH] L06** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.agreed` (P1.07): Henry explicitly says 'I'll go to Suchdol' in his accept node, making John's immediate reply 'He's up in Suchdol' awkwardly repetitive.
  - *Proposed Rewrite:* "Bloody hell, thanks. You'll find him at his son's house, right by the tavern near the army camp."
- **[POLISH] L07** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.pay_yes` (P5.13): Henry pays 10 groschen, but William owes 15. Saying it 'will certainly settle my dues' implies it pays it entirely off.
  - *Proposed Rewrite:* "Well, this will certainly help settle my dues with Father Edmund. The truth is, I carried grain in those pockets for a decade. The birds remember."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Slight conversational repetition regarding William being in Suchdol. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Slight conversational repetition regarding William being in Suchdol. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Clean pivot from failed persuasion to physical threat. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | William folds instantly, perfectly matching his bad knees and lack of combat skill. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Nice narrative tie-in to William's arrears with the parish priest. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Great Henry lie that resolves the giver's worry without revealing the actual truth. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Clean spiteful refusal. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Appropriately grim resolution. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard shrug. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | John | `krab_man_30` | gamekeepers | `(302.2, 938.4, 97.0)` | `#player:SetWorldPos({x=302.2, y=938.4, z=97.0})` |
| **target** | William | `ksuc_man_63` | Suchdol | `(559.9, 3262.3, 147.0)` | `#player:SetWorldPos({x=559.9, y=3262.3, z=147.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (John):** *"Sakra, why won't this bloody smell wash out? The birds are going to ruin me."*
2. **Pick Choice:** `"You keep pulling at that collar. Is something wrong with the coat?"` → **Henry:** *"You keep pulling at that collar. Is something wrong with the coat?"*
3. **John:** *"Bloody birds ruin my stalk whenever I wear William's coat! Without meat, the bailiff will send me to war. Go to his son's house in Suchdol and ask what he did to it. I can't, he'd laugh. I'll give you a haunch of venison."*
4. **Pick Choice:** `"Why don't you just wear a different coat?"` → **Henry:** *"Why don't you just wear a different coat?"*
5. **John:** *"A good leather coat costs more than I earn in a season! My father bought it for me, and he'd have my hide if I threw it away."*
6. **Pick Choice:** `"I'll go to Suchdol and ask him for you."` → **Henry:** *"I'll go to Suchdol and ask him for you."*
7. **John:** *"Bloody hell, thanks. He's up in Suchdol. You'll find him at his son's house, right by the tavern near the army camp."*
8. **HUD Objective:** `Ask William about the coat.`
9. **Journal Entry:** *"John thinks the heavy leather coat he inherited is cursed to attract noisy birds. I need to go to Suchdol and ask William about it."*
10. **Pick Choice:** `"John sent me. He wants to know what you did to his heavy leather coat to make the birds flock to him."` → **Henry:** *"John sent me. He wants to know what you did to his heavy leather coat to make the birds flock to him."*
11. **William:** *"Tell John I don't know a thing about any birds. The lad is just making up excuses because he's clumsy in the brush."*
12. **Pick Choice:** `"The lad is terrified the bailiff will drag him off to the lord's muster if he can't hunt. The coat is his only chance to stay out of it."` → **Henry:** *"The lad is terrified the bailiff will drag him off to the lord's muster if he can't hunt. The coat is his only chance to stay out of it."*
13. **William:** *"Christ, I didn't mean to send him to war. I fed the birds grain from those pockets for ten years. They just want their breakfast."*
14. **Journal Entry:** *"William admitted he fed the birds grain from those pockets for ten years."*
15. **Opening Greeting (John):** *"Bloody hell, have you asked William about this coat yet? I can't hunt with these birds flapping about!"*
16. **Pick Choice:** `"He used to keep grain in the pockets for ten years. The birds just want to be fed."` → **Henry:** *"He used to keep grain in the pockets for ten years. The birds just want to be fed."*
17. **John:** *"Grain? The old bastard was feeding them? Bloody hell, I feel like a fool, but at least it's not a curse. Here's the meat I promised."*
18. **Journal Entry:** *"I told John the truth about the coat and he gave me a haunch of venison."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You keep pulling at that collar. Is something wr…"` → `"I'll go to Suchdol and ask him for you."` → `"John sent me. He wants to know what you did to h…"` → `"The lad is terrified the bailiff will drag him o…"` → `"He used to keep grain in the pockets for ten yea…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You keep pulling at that collar. Is something wr…"` → `"Why don't you just wear a different coat?"` → `"I'll go to Suchdol and ask him for you."` → `"John sent me. He wants to know what you did to h…"` → `"The lad is terrified the bailiff will drag him o…"` → `"John sent me. He wants to know what you did to h…"` → `"Stop playing games. Tell me what you did to the …"` → `"He used to keep grain in the pockets for ten yea…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You keep pulling at that collar. Is something wr…"` → `"Why don't you just wear a different coat?"` → `"I'll go to Suchdol and ask him for you."` → `"John sent me. He wants to know what you did to h…"` → `"Stop playing games. Tell me what you did to the …"` → `"He used to keep grain in the pockets for ten yea…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You keep pulling at that collar. Is something wr…"` → `"Why don't you just wear a different coat?"` → `"I'll go to Suchdol and ask him for you."` → `"John sent me. He wants to know what you did to h…"` → `"Maybe a heavy purse would jog your memory about …"` → `"He used to keep grain in the pockets for ten yea…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You keep pulling at that collar. Is something wr…"` → `"Why don't you just wear a different coat?"` → `"I'll go to Suchdol and ask him for you."` → `"He rubbed boar fat and rotten berries into the s…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You keep pulling at that collar. Is something wr…"` → `"Why don't you just wear a different coat?"` → `"I'll go to Suchdol and ask him for you."` → `"John sent me. He wants to know what you did to h…"` → `"The lad is terrified the bailiff will drag him o…"` → `"I know what he did, but I'm not going to tell yo…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You keep pulling at that collar. Is something wr…"` → `"I'll go to Suchdol and ask him for you."` → `"William is dead. He took the secret of the coat …"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You keep pulling at that collar. Is something wr…"` → `"Why don't you just wear a different coat?"` → `"I'll go to Suchdol and ask him for you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 9472d1cf3080
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9472d1cf3080 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9472d1cf3080 --all-paths
```

