# A Blind Eye (`ba0f7a14012f`) — Score: **54.8 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Blind Eye* (`who-guards-the-guardsmen`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`14/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest suffers from severe narrative compression. By reducing a multi-stage source story into a single `ask` quest, Henry discovers a high-stakes highway robbery conspiracy merely by passing a persuasion check, reports it to a minimally-involved guard, and the quest ends abruptly with no consequences. Furthermore, the orphaned second half of the story (retrieving a tally paper) remains embedded in the target NPC's freeform bio, creating false promises in the Chat system. Finally, both cast NPCs have severely malformed overlapping daily schedules that require recasting, and their long bios contain text truncation glitches.

**Player Experience:** The player accepts a simple domestic job for an older guard afraid of losing his job over minor infractions. Upon confronting the target, the player unexpectedly unravels a massive treasonous conspiracy involving guards colluding with soldiers to rob carts. The player reports this back to the giver, who reacts with a jarring pun ('trouble was brewing') and simply pays the reward, leaving the massive conspiracy completely unresolved and ignoring the drastic tonal shift in stakes.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.3** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **6.3** | 20.0 |
| **Overall Quality Score** | **54.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The stakes escalate from a simple workplace dispute to high treason, but the quest treats the massive conspiracy like a missing horseshoe. Paying Henry and moving on makes no sense for the scale of the reveal. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Within the scripted paths, information flow is logical, but Jezhek's Chat persona leaks references to a tally paper and a 10-groschen bounty that have no mechanical backing in the quest. |
| **Voice & Journal Fluency** | **4 / 5** | Generally solid KCD voice, but Richard's hand-in reaction to a deadly conspiracy relies on a slightly modern, cheesy pun ('trouble was brewing' regarding brewers' carts). |
| **1403 Bohemia & Bible Fit** | **4 / 5** | The corruption and town guard dynamics fit perfectly, but the failure to ground the conspiracy with actual consequences slightly undercuts the setting's reality. |
| **Fun, Stakes & Agency** | **2 / 5** | Uncovering a massive secret just by passing a speech check and then being unable to act on it leaves the player feeling cheated out of the real story. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Blind Eye*) | **`PARTIAL_DRIFT`** | The quest attempts to deliver the conspiracy twist from the original source story but completely drops the critical resolution (visiting the camp to retrieve the tally paper as leverage), stranding the dramatic reveal in an anticlimactic single-step 'ask' format. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The premise of corrupt guards tipping off highwaymen aligns perfectly with the cited Rožmberk and Jihlava execution records of municipal insiders betraying merchant carts. |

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

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Jezhek's persona heavily references an orphaned quest mechanic (retrieving a tally paper from Hermann for 10 groschen) that does not exist in the quest. Both characters suffer from completely broken 00:00-00:00 overlapping schedules and string truncation errors in their writer bios.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Richard (`kkut_man_202`) | guard | armed (~15718g): armour: Noble laminar sleeves, Simple brigandine, Noble quilted trousers; clothes: Coat of arms surcoat; headwear: Saxon kettle hat; weapons: Raven's beak (mace); shield: Kuttenberg knight shield | **`RECAST_NPC`** | Schedule is heavily corrupted with multiple overlapping 00:00-00:00 and 18:00-06:00 routines. Truncation error in long_bio. |
| **target** | Jezhek (`kkut_man_286`) | guard | armed (~487g): armour: Short gambeson; clothes: Ordinary coat with crest; bareheaded; weapons: Captain's mace (mace) | **`RECAST_NPC`** | Schedule is corrupted with six simultaneous 00:00-00:00 routines. Card and opinions reference an orphaned tally paper mechanic. Truncation error in long_bio. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.thanks` (npc_quest_lines.thanks): Henry uncovers a treasonous conspiracy involving town guards and soldiers. When he reports this to Richard, Richard acts mildly surprised, makes a pun ('trouble was brewing'), and pays Henry without any further action, despite Richard's bio stating he is terrified of losing his job.
  - **Option 1:** Change Jezhek's secret to just reporting the older guards for drinking on duty and slacking, keeping the stakes low and aligned with a single-step 'ask' quest.
  - **Option 2:** Change Richard's reaction to realize he needs to warn the other corrupt guards to silence Jezhek, adding a darker, self-serving undertone to his payment.

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_man_286].card` (npc_person[kkut_man_286].card): Jezhek's freeform prompt front-loads his desire to retrieve a tally paper from Hermann for 10 groschen. This mechanic is completely absent from the quest, leading the player into a dead end if they chat with him.
  - *Proposed Bio Update:* "You stand too straight, speak in a nervous rush, and constantly glance over your shoulder as if expecting a blow. Your main trouble is that you have seen the older guards passing word of brewers' carts to the soldiers, and you are terrified they will kill you if they find out you know. When asked what is wrong, you complain about the older guards breaking the rules. You refuse to swear by anything holy, preferring a sharp intake of breath."
- **[MINOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_man_286->Hermann].text` (npc_opinion[kkut_man_286->Hermann].text): Jezhek's opinion mentions Hermann 'holds things that don't belong to him,' hinting at the orphaned tally paper mechanic.
  - *Proposed Bio Update:* "One of the king's soldiers in the camp. I have seen him whispering with the older guards when he thinks nobody is looking, and I don't trust him one bit."
- **[MINOR] L04** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_man_286]` (npc_cast[target:kkut_man_286]): Jezhek's schedule has six 00:00-00:00 entries running simultaneously, which will break his pathing and AI.
  - *Recast / Bio Action:* "extraGuards_kutnaHora_soldiers_guards_1"
- **[MINOR] L05** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[giver:kkut_man_202]` (npc_cast[giver:kkut_man_202]): Richard's schedule is severely malformed with multiple overlapping 00:00-00:00 and 18:00-06:00 entries.
  - *Recast / Bio Action:* "extraGuards_kutnaHora_soldiers_guards_2"
- **[POLISH] L06** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.thanks` (npc_quest_lines.thanks): Saying 'trouble was brewing' in response to uncovering a highway robbery ring targeting 'brewers' carts' is a cheesy pun that undercuts the supposed seriousness of the revelation.
  - *Proposed Rewrite:* "Christ almighty, passing word of the carts to the camp? So that's what they've been whispering about. Better to know what he's writing down than to guess. Here are the twenty-five groschen I promised, lad."
- **[POLISH] L07** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_man_286].long_bio` (npc_person[kkut_man_286].long_bio): The long_bio contains an engine string truncation error ('and ... shoulders locked').
  - *Proposed Bio Update:* "Jezhek wakes before dawn on a pallet in the guardhouse by the Kolin gate. He eats whatever stale bread was left from the night watch and immediately begins inspecting his badge and his leather points. By first light, he is standing at the gate, stopping every cart and looking under the canvas. He does not lean against the stonework. At midday, when the sun is highest, he eats a heel of cheese while standing. In the evening, when the other men go to the ale-wife's bench, he stays by the archway, watching the road until the captain dismisses him. He sleeps in the same guardhouse, though he stays awake long past dark listening to the breathing of the older men. He despises Standa and James. They are the veterans who left Frantishek standing in the sleet last month while they drank in a cellar. Frantishek was Jezhek's only true companion on the watch, a lad who shared his fears, and when the cold broke him and he wandered off, the captain dismissed him. Jezhek blames the older men entirely and keeps his shoulders locked, constantly looking over his shoulder. He will not swear by anything holy, preferring a sharp intake of breath instead. He is vain about the polish on his badge, spending an hour every night rubbing it clean. He is terrified of ending up like Frantishek, disgraced and sent walking to Prague with nothing, but he will never admit that he is frightened of the dark outside the gate."
- **[POLISH] L08** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_man_202].long_bio` (npc_person[kkut_man_202].long_bio): The long_bio contains an engine string truncation error ('miserable and ... Peter when annoyed').
  - *Proposed Bio Update:* "Richard begins his days pulling himself up from a straw mattress in the guardhouse behind the radnicni. He does not hurry. The morning air in Kuttenberg is sharp, and he takes his time finding his boots, cursing the damp that settles into the leather overnight. He spends the daylight hours stationed near the town hall, leaning heavily on his belt and watching the merchants bustle past. The work is mostly a matter of looking imposing, chasing off the ragged beggars who wander too close to the aldermen, and turning a blind eye when the wealthier townsfolk argue over debts. By midday, his stomach demands attention, and he usually finds an excuse to slip away to Marion's cellar for a pint and a chunk of bread. When dusk falls, he takes the night watch. He prefers the dark. There is less shouting, the magistrates are asleep, and a man can rest on a bench without a captain barking at him. Last winter, the war forced Richard and the older guards out with the levy. They marched through the frost, miserable and terrified. He is vain about his years on the watch, pretending he knows every secret in Kuttenberg, but he is secretly terrified of being cast out. An old guard with bad knees and no trade starves quickly. He will not admit that he relies entirely on men like Udo to navigate the dangers of the town, preferring to look like a man who simply chooses not to act."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Ends in an anticlimax with Richard ignoring the scale of the conspiracy. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Ends in an anticlimax with Richard ignoring the scale of the conspiracy. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Threaten branch works logically. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threaten branch works logically. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Pay branch works logically. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Lying avoids the massive reveal cleanly. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Withholding the truth works nicely. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Standard target dead fallback. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandon logic. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Richard | `kkut_man_202` | Kuttenberg | `(3178.0, 702.0, 0.0)` | `#player:SetWorldPos({x=3178.0, y=702.0, z=0.0})` |
| **target** | Jezhek | `kkut_man_286` | Kuttenberg | `(3181.1, 966.3, 57.8)` | `#player:SetWorldPos({x=3181.1, y=966.3, z=57.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Richard):** *"You look like a man who knows how to keep his mouth shut. I have a small problem you might be able to help with."*
2. **Pick Choice:** `"What sort of problem?"` → **Henry:** *"What sort of problem?"*
3. **Richard:** *"Young Jezhek at the Kolin gate is taking the older guards' names to the captain, and only quotes rules at me. Pry his real game out of him, and I'll pay you twenty-five groschen."*
4. **Pick Choice:** `"Why do you care so much about what he's writing down?"` → **Henry:** *"Why do you care so much about what he's writing down?"*
5. **Richard:** *"Because an old guard with bad knees and no trade starves quickly if the captain throws him out. We need to know if he's trying to ruin us."*
6. **Pick Choice:** `"I'll see what I can find out for you."` → **Henry:** *"I'll see what I can find out for you."*
7. **Richard:** *"Good lad. He's at the Kolin gate guardhouse. Just walk west from here, past the stalls. You can't miss his shiny badge."*
8. **HUD Objective:** `Find out Jezhek's true game.`
9. **Journal Entry:** *"Richard the town watchman wants to know why Jezhek is spying on the older guards, but won't ask him himself. I should find Jezhek at the Kolin gate and ask him."*
10. **Pick Choice:** `"Richard from the town hall sent me. He wants to know why you're really watching the older guards."` → **Henry:** *"Richard from the town hall sent me. He wants to know why you're really watching the older guards."*
11. **Jezhek:** *"Tell Richard I watch them because they break the rules! A guard's oath means something, even if he's forgotten it."*
12. **Pick Choice:** `"If you don't tell me, Richard is going to assume the worst and have you thrown out, or worse."` → **Henry:** *"If you don't tell me, Richard is going to assume the worst and have you thrown out, or worse."*
13. **Jezhek:** *"Jesus Christ, fine! I saw guards telling the soldiers when the brewers' carts leave town. I don't know who, and if they find out I know, they'll kill me!"*
14. **Journal Entry:** *"Jezhek finally admitted he saw guards passing word of brewers' carts to the soldiers, but he's too scared to report it."*
15. **Opening Greeting (Richard):** *"Have you managed to pry the truth out of young Jezhek yet? I don't like being kept in the dark."*
16. **Pick Choice:** `"He saw guards telling the camp soldiers about the brewers' carts, but he doesn't know who."` → **Henry:** *"He saw guards telling the camp soldiers about the brewers' carts, but he doesn't know who."*
17. **Richard:** *"Christ almighty, passing word of the brewers' carts to camp soldiers? I knew trouble was brewing. Here are the twenty-five groschen I promised, lad."*
18. **Journal Entry:** *"I told Richard the truth about the brewers' carts, and the veteran guard paid me twenty-five groschen."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"What sort of problem?"` → `"I'll see what I can find out for you."` → `"Richard from the town hall sent me. He wants to …"` → `"If you don't tell me, Richard is going to assume…"` → `"He saw guards telling the camp soldiers about th…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"What sort of problem?"` → `"Why do you care so much about what he's writing …"` → `"I'll see what I can find out for you."` → `"Richard from the town hall sent me. He wants to …"` → `"If you don't tell me, Richard is going to assume…"` → `"Richard from the town hall sent me. He wants to …"` → `"You'd better tell me the truth, boy, or I'll dra…"` → `"He saw guards telling the camp soldiers about th…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"What sort of problem?"` → `"Why do you care so much about what he's writing …"` → `"I'll see what I can find out for you."` → `"Richard from the town hall sent me. He wants to …"` → `"You'd better tell me the truth, boy, or I'll dra…"` → `"He saw guards telling the camp soldiers about th…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"What sort of problem?"` → `"Why do you care so much about what he's writing …"` → `"I'll see what I can find out for you."` → `"Richard from the town hall sent me. He wants to …"` → `"How about a nice purse of coin for your trouble?…"` → `"He saw guards telling the camp soldiers about th…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"What sort of problem?"` → `"Why do you care so much about what he's writing …"` → `"I'll see what I can find out for you."` → `"He's just taking names to impress the captain an…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"What sort of problem?"` → `"Why do you care so much about what he's writing …"` → `"I'll see what I can find out for you."` → `"Richard from the town hall sent me. He wants to …"` → `"If you don't tell me, Richard is going to assume…"` → `"I know what he's doing, but I'm not going to tel…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"What sort of problem?"` → `"I'll see what I can find out for you."` → `"I couldn't ask Jezhek. He's dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"What sort of problem?"` → `"Why do you care so much about what he's writing …"` → `"I'll see what I can find out for you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest ba0f7a14012f
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest ba0f7a14012f --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest ba0f7a14012f --all-paths
```

