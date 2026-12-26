# A Blind Eye (`ba0f7a14012f`) — Score: **60.5 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Blind Eye* (`who-guards-the-guardsmen`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`14/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A Blind Eye sets up a highly authentic, street-level conflict between a cynical, self-preserving veteran watchman and an overly rigid new recruit. The dialogue is snappy, earthy, and excellent at presenting a 'lesser evil' moral landscape. However, the quest currently suffers from two blocker/major issues: the promised reward is a false gameplay mechanic (dynamically opening the town gate at night) paired with a broken empty inventory reward class, and a skill-check failure path magically grants Henry the target's secret without him speaking it.

**Player Experience:** Henry is hailed by Richard, an aging watchman who wants Henry to lean on a new recruit, Jezhek, to find out why he is spying on the veterans. Henry confronts Jezhek and can use persuasion, intimidation, or bribery to learn the truth: veterans are tipping off highwaymen about brewers' carts. Henry can then report back to Richard, lie to protect the boy, or withhold the information entirely. The narrative choices are highly engaging and firmly grounded in the setting.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **18.2** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **60.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The plot causality and stakes are excellent, but the reward structure is broken. Promising to dynamically 'open the gate after curfew' is a gameplay mechanic the engine does not support for side quests, and pairing it with an empty 'goods' reward class breaks the quest's mechanical closure. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Severely compromised by one specific path: if Henry fails the `threaten` check, Jezhek explicitly refuses to confess ('Go ahead and try'), yet the quest immediately falls through to `log_told` and grants Henry the truth anyway. |
| **Voice & Journal Fluency** | **5 / 5** | Excellent use of class voices. Richard's cynical justification for corruption ('an old guard with bad knees... starves quickly') and Jezhek's panicked breathlessness are perfectly captured. Henry's dialogue options are suitably practical. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Very strong period texture and moral latitude (allowing Henry to lie, walk away, or side with the corrupt guards). Docked slightly because the quest giver's daytime routine is placed entirely within a private trespass zone. |
| **Fun, Stakes & Agency** | **5 / 5** | A highly compelling 'hear both sides' scenario with real stakes for both men. The branching resolutions allow for great player agency and moral ambiguity. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Blind Eye*) | **`SYMPATHETIC`** | The generated scene heavily compresses the source story (dropping the bandit camp investigation and blackmail elements), but as noted in the writer's brief, this is an intentional split where this scene functions as the first act. The emotional core—the corrupt guards vs. the scared, honest recruit—remains intact. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The central premise of guards/innkeepers tracking merchant carts leaving town and tipping off highwaymen for a share of the loot perfectly matches the cited 14th/15th-century execution records from Dubá and Jihlava. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Rožmberk execution book (#191)** (*14th-c. Bohemian Archival Parallel*, 1399 · Dubá): 1399 Rožmberk execution confession revealing armed retainers and local officials colluding with highwaymen to ambush merchants' caravans. (Archival summary: Jakeš from Zhoř confesses under torture that he and other servants captured a merchant from Lübeck and his four companions, delivering them and their goods to Lord Vaněk and his burgrave at Dubá.)
  - *Citation:* Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 48 [Record #191]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1378?lpage=48) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1378/48.jpg)
  - *Primary Excerpt (trans.):* "Jakeš from Zhoř confessed on torture that he and Šiška and Mikuláš and Petr, servants of Lord Vaněk of Dubá, having captured Petr the Merchant of Lübeck and his four merchant companions with all their merchandise, led them to Lord Vaněk at Dubá, and Vaník t..."
- **Jihlava execution records (#4758)** (*14th-c. Bohemian Archival Parallel*, 1419 · Sswybie): Jihlava execution record of insiders tipping off highway robbers about merchant wagons leaving town. (Archival summary: Under torture, a captured thief reports that an innkeeper named Smil is in league with all the thieves. He provides them a hideout and tips them off whenever a merchant's cart passes.)
  - *Citation:* Hoffmann, František, Archiv český, čili, Staré písemné památky české i moravské sebrané z archivů domácích i cizích. Díl XXXVIII. Popravčí a psanecké zápisy jihlavské z let 1405-1457 (2000), p. 75 [Record #4758]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1326?lpage=75) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1326/113.jpg)
  - *Primary Excerpt (trans.):* "In Sswyba innkeeper Smyl. With him all thieves have a hideout and he has a league with them. When some cart goes or a merchant, then he immediately betrays them to Bítov or to Drozdovice or to Karlštejn in Podolí."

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
            <h3>Rožmberk execution book (#191)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1399 · Dubá</p>
          <p>1399 Rožmberk execution confession revealing armed retainers and local officials colluding with highwaymen to ambush merchants&#x27; caravans. (Archival summary: Jakeš from Zhoř confesses under torture that he and other servants captured a merchant from Lübeck and his four companions, delivering them and their goods to Lord Vaněk and his burgrave at Dubá.)</p>
          <blockquote class="source-quote">&ldquo;Jakeš from Zhoř confessed on torture that he and Šiška and Mikuláš and Petr, servants of Lord Vaněk of Dubá, having captured Petr the Merchant of Lübeck and his four merchant companions with all their merchandise, led them to Lord Vaněk at Dubá, and Vaník the burgrave, he rece...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 48 [Record #191].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1378?lpage=48" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1378/48.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Jihlava execution records (#4758)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1419 · Sswybie</p>
          <p>Jihlava execution record of insiders tipping off highway robbers about merchant wagons leaving town. (Archival summary: Under torture, a captured thief reports that an innkeeper named Smil is in league with all the thieves. He provides them a hideout and tips them off whenever a merchant&#x27;s cart passes.)</p>
          <blockquote class="source-quote">&ldquo;In Sswyba innkeeper Smyl. With him all thieves have a hideout and he has a league with them. When some cart goes or a merchant, then he immediately betrays them to Bítov or to Drozdovice or to Karlštejn in Podolí.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hoffmann, František, Archiv český, čili, Staré písemné památky české i moravské sebrané z archivů domácích i cizích. Díl XXXVIII. Popravčí a psanecké zápisy jihlavské z let 1405-1457 (2000), p. 75 [Record #4758].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1326?lpage=75" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1326/113.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`3` issues)

- **[BLOCKER] L01** (reward_world) at `npc_quest_lines.reward_class` (reward_class / npc_quest_text.thanks): Richard promises 'the gate will open for you one night', and the quest sets reward_kind=goods with an empty reward_class. The game engine cannot dynamically unlock town gates for the player as a bespoke side-quest favor, making this a false mechanical promise. Furthermore, an empty 'goods' class will fail to trigger correctly.
  - **Option 1:** Change the narrative promise and reward to a purse of groschen.
  - **Option 2:** Change the reward to a tangible confiscated item (e.g. a seized dagger or dice) and populate reward_class with its GUID.
- **[MAJOR] L02** (epistemic) at `npc_quest_lines.threaten_no` (npc_quest_lines.threaten_no): In the `persuade_fail_fallback` path, if Henry fails the `threaten` check, Jezhek explicitly refuses to speak ('Go ahead and try'). However, the quest graph incorrectly routes this failure straight to `log_told`, magically granting Henry the secret about the brewers' carts.
  - **Option 1:** Route `threaten_no` to a failed/blocked state so Henry cannot report the truth without finding another way.
  - **Option 2:** Add a fallback branch where Jezhek accidentally blurts out the truth in his panic even during the failure node.
- **[MINOR] M01** (reward_world) at `npc_quest_lines.routine_day`: Quest giver spends daytime inside a private/trespass zone (`giver kkut_man_202 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Giver Richard's daytime routine (kkut_homeAreaRadnicni16Hub_1) is located in a private trespass zone, meaning the player will be committing a crime to receive or hand in the quest during the day.)
  - **Option 1:** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.
  - **Option 2:** Add an outdoor `hail` bark + `welcome=1` household trespass exemption.
  - **Option 3:** Relocate Richard's daytime `guard_post` schedule to a public street or bench in Kuttenberg.
  - **Option 4:** Change Richard's routine area flag to public_by_day=1 if the area is supposed to be accessible.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[POLISH] L07** (voice_fluency) at `npc_quest_lines.log_target_dead` (npc_quest_lines.log_target_dead): The target dead log ('Jezhek is dead, and his secrets died with him...') is a bit dry and lacks the required KCD gallows humor constraint.
  - *Proposed Rewrite:* "Jezhek died before I could ask him anything. Whatever rules the older guards were breaking, it won't be bothering him in the graveyard."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up hook is completely empty, causing Richard to stand silently before Henry enters dialogue.
  - *Proposed Rewrite:* "You there, youngster. Come here a moment."
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback opener instead of responding to the watchman's hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You wanted a word with me, watchman?"
- **[POLISH] M04** (voice_fluency) at `npc_quest_lines.accept` (npc_quest_lines.accept): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Uses a generic fallback accept line.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll talk to the lad and see what he's playing at."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Richard"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Jezhek"]
    Target -- "persuade" --> TurnIn["Return to Richard"]
    Target -- "threaten" --> TurnIn["Return to Richard"]
    Target -- "pay" --> TurnIn["Return to Richard"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Clean epistemic flow, but the reward promise at the end is unfulfillable. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Skipping optional exposition works perfectly; no assumed knowledge. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Major epistemic leak. Jezhek refuses to speak after a failed threaten check, but Henry immediately logs the truth anyway. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Successful coercion works cleanly. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Economic logic holds up well; Jezhek takes the bribe because he fears for his life. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Henry invents a plausible lie that fits Richard's worldview without relying on unearned secrets. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Excellent withheld-truth resolution. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Works logically, but the journal log lacks the required KCD gallows humor. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Richard | `kkut_man_202` | Kuttenberg | `(3163.3, 699.4, 52.7)` | `#player:SetWorldPos({x=3163.3, y=699.4, z=52.7})` |
| **target** | Jezhek | `kkut_man_286` | Kuttenberg | `(3181.1, 966.3, 57.8)` | `#player:SetWorldPos({x=3181.1, y=966.3, z=57.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Richard:** *"That boy Jezhek at the Kolin gate is taking the older guards' names to the captain, but if I ask him, he just quotes rules. Pry his real game out of him, and I'll see the gate opened for you after curfew."*
3. **Pick Choice:** `"Why do you care so much about what he's writing down?"` → **Henry:** *"Why do you care so much about what he's writing down?"*
4. **Richard:** *"Because an old guard with bad knees and no trade starves quickly if the captain throws him out. We need to know if he's trying to ruin us."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Richard:** *"Good lad. He's at the Kolin gate guardhouse. Just walk west from here, past the stalls. You can't miss his shiny badge."*
7. **HUD Objective:** `Find out Jezhek's true game.`
8. **Journal Entry:** *"Richard the town watchman wants to know why Jezhek is spying on the older guards, but won't ask him himself. I should find Jezhek at the Kolin gate and ask him."*
9. **Pick Choice:** `"Richard from the town hall sent me. He wants to know why you're really watching the older guards."` → **Henry:** *"Richard from the town hall sent me. He wants to know why you're really watching the older guards."*
10. **Jezhek:** *"Tell Richard I watch them because they break the rules! A guard's oath means something, even if he's forgotten it."*
11. **Pick Choice:** `"If you don't tell me, Richard is going to assume the worst and have you thrown out, or worse."` → **Henry:** *"If you don't tell me, Richard is going to assume the worst and have you thrown out, or worse."*
12. **Jezhek:** *"Jesus Christ, fine! I saw guards telling the soldiers when the brewers' carts leave town. I don't know who, and if they find out I know, they'll kill me!"*
13. **Journal Entry:** *"Jezhek finally admitted he saw guards passing word of brewers' carts to the soldiers, but he's too scared to report it."*
14. **Opening Greeting (Richard):** *"Have you managed to pry the truth out of young Jezhek yet? I don't like being kept in the dark."*
15. **Pick Choice:** `"He saw guards telling the camp soldiers about the brewers' carts, but he doesn't know who."` → **Henry:** *"He saw guards telling the camp soldiers about the brewers' carts, but he doesn't know who."*
16. **Richard:** *"Christ almighty. Passing word to the camp? I knew this would bring trouble. A deal's a deal, lad. The gate will open for you one night, without a word said."*
17. **Journal Entry:** *"I told Richard the truth about the brewers' carts. He wasn't exactly thrilled, but he gave me his word about a time the gate would open after curfew."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Richard from the town hall sent me. He wants to …"` → `"If you don't tell me, Richard is going to assume…"` → `"He saw guards telling the camp soldiers about th…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why do you care so much about what he's writing …"` → `"I'll help you."` → `"Richard from the town hall sent me. He wants to …"` → `"If you don't tell me, Richard is going to assume…"` → `"You'd better tell me the truth, boy, or I'll dra…"` → `"He saw guards telling the camp soldiers about th…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why do you care so much about what he's writing …"` → `"I'll help you."` → `"Richard from the town hall sent me. He wants to …"` → `"You'd better tell me the truth, boy, or I'll dra…"` → `"He saw guards telling the camp soldiers about th…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why do you care so much about what he's writing …"` → `"I'll help you."` → `"Richard from the town hall sent me. He wants to …"` → `"How about a nice purse of coin for your trouble?…"` → `"He saw guards telling the camp soldiers about th…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why do you care so much about what he's writing …"` → `"I'll help you."` → `"He's just taking names to impress the captain an…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why do you care so much about what he's writing …"` → `"I'll help you."` → `"Richard from the town hall sent me. He wants to …"` → `"If you don't tell me, Richard is going to assume…"` → `"I know what he's doing, but I'm not going to tel…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"I couldn't ask Jezhek. He's dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why do you care so much about what he's writing …"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest ba0f7a14012f
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest ba0f7a14012f --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest ba0f7a14012f --all-paths
```

