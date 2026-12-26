# Fox for Mutton (`5b3ad4bccce6`) — Score: **50.4 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fox for Mutton* (`fox-for-mutton`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`18/32` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest features a highly authentic and grounded premise drawn directly from historical records of butchers selling fox meat. However, it suffers from two critical structural failures. First, the onward chain is schizophrenic: the giver tells Henry to report to the guildmaster, then immediately gives a contradictory objective to find an offscreen huntsman, but the path resolves with the guildmaster anyway. Second, the fallback path has a massive epistemic break where Henry fails all persuasion checks but the journal and subsequent dialogue act as if the butcher confessed and handed over the bribe.

**Player Experience:** Players will enjoy the initial setup and the confrontation with the butcher, which feels very true to the period. However, if they fail the speech checks, the quest will magically act as if they succeeded, breaking immersion. If they proceed to the onward step, they will be thoroughly confused by being told to hunt down a huntsman, only to have the quest marker point to the guildmaster.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **18.4** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.8** | 20.0 |
| **Overall Quality Score** | **50.4** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The onward chain directs the player to an unmeetable NPC but resolves with a completely different character, severely breaking plot causality and coherence. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | The fallback path grants Henry unearned knowledge and the bribe item despite failing all checks, causing a massive epistemic break. |
| **Voice & Journal Fluency** | **4 / 5** | NPC class voices are strong, but Henry uses generic default lines for his opener and accept, and 'digestive potion' sounds like an RPG mechanic. |
| **1403 Bohemia & Bible Fit** | **3 / 5** | Generally excellent mundane texture, but penalized for an anachronistic 'half an hour' walking distance direction. |
| **Fun, Stakes & Agency** | **4 / 5** | The premise is fantastic, offering a funny but genuinely fraught situation with great branching options for how to handle the butcher. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Fox for Mutton*) | **`SYMPATHETIC`** | Perfectly adapts the 1375 consistory record of Drslaus warning a client about fox and wolf meat into a grounded, low-stakes tavern mystery. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The scam of selling fox/wolf meat as mutton/venison is directly attested in the provided primary sources, and the guild dynamics are well-represented. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): three talkable souls in one tavern circle and no item; a `travel` to the hunter and butcher with a tell / lie return. The free sausage is dialogue plus a small buff or groschen sum. The stew is never shown, which is what the butcher is counting on.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Consistory acts 1373–1379 (#2749)** (*Direct Bohemian Archival Record*, 1375 · Bohemia / Moravia): Drslaus warns a client named Jaroslav to beware because he is going to be fed meat from foxes and wolves.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 114 [Record #2749]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1102?lpage=114) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1102/130.jpg)
  - *Primary Excerpt (trans.):* "Also he said to one client named Jaroslav, beware, because fox and wolf meats are to be given to you to eat."
- **Visitation 1379–82 (#544)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Nový Knín (Knyn)): The priest Bartholomew, supported by a town councillor, reports that the butcher Maczko sells skins and fat on credit at vastly inflated prices in nearby towns, impoverishing his buyers.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 159 [Record #544]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=159) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/161.jpg)
  - *Primary Excerpt (trans.):* "Maczko the butcher gives skins and fat on terms, having collected many skins and fat and tallow, which in ready money would scarcely be worth thirty threescores, he gives for 80 and sells in Usk, in Hostomicz and in Przibram, and the buyers buying from the..."
- **Old Czech Satires on Craftsmen and Councillors (Hradec Manuscript, c. 1360s–70s)** (*Primary Period Work / Event*, 1360s–1370s · Kingdom of Bohemia): Vernacular Old Czech town satire skewering urban butchers and tradesmen who pass off inferior meat and short-measure customers.
  - *Citation:* Staročeské satiry Hradeckého rukopisu a Smilovy školy, ed. Josef Hrabák (Prague, 1962), 'O řemeslnících' (cheating butchers, bakers, and cobblers). — [Primary Edition](https://www.rbmonline.cz/portal/book/1409)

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
            <h3>Consistory acts 1373–1379 (#2749)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1375 · Bohemia / Moravia</p>
          <p>Drslaus warns a client named Jaroslav to beware because he is going to be fed meat from foxes and wolves.</p>
          <blockquote class="source-quote">&ldquo;Also he said to one client named Jaroslav, beware, because fox and wolf meats are to be given to you to eat.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 114 [Record #2749].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1102?lpage=114" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1102/130.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#544)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Nový Knín (Knyn)</p>
          <p>The priest Bartholomew, supported by a town councillor, reports that the butcher Maczko sells skins and fat on credit at vastly inflated prices in nearby towns, impoverishing his buyers.</p>
          <blockquote class="source-quote">&ldquo;Maczko the butcher gives skins and fat on terms, having collected many skins and fat and tallow, which in ready money would scarcely be worth thirty threescores, he gives for 80 and sells in Usk, in Hostomicz and in Przibram, and the buyers buying from the same are impoverished.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 159 [Record #544].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=159" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/161.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech Satires on Craftsmen and Councillors (Hradec Manuscript, c. 1360s–70s)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">1360s–1370s · Kingdom of Bohemia</p>
          <p>Vernacular Old Czech town satire skewering urban butchers and tradesmen who pass off inferior meat and short-measure customers.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Staročeské satiry Hradeckého rukopisu a Smilovy školy, ed. Josef Hrabák (Prague, 1962), &#x27;O řemeslnících&#x27; (cheating butchers, bakers, and cobblers).</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`3` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.Multiple` (P1.18-P1.23): The onward chain is structurally broken and contradictory. In `thanks` (P1.18), Heinz tells Henry to go to Henslin Kohl. In the very next line `offer` (P1.19), Heinz tells Henry to go to Nicholas the huntsman at his ruined lodge. Henry then magically talks to Henslin Kohl in `onward_hand` (P1.23). Nicholas is not in the cast list and is unmeetable.
  - **Option 1:** Rewrite the onward `offer` and `agreed` nodes to correctly point to Henslin Kohl, matching the `thanks` and `onward_hand` nodes.
  - **Option 2:** Remove the onward chain entirely and end the quest after Henry reports the truth to Heinz.
- **[MAJOR] L02** (epistemic) at `npc_quest_lines.Multiple` (P3.14-P3.17): Massive epistemic break in the fallback path. Henry fails both `persuade` and `threaten`, and Emmeram tells him to get out (P3.14). However, the very next step is the `log_told` journal (P3.15) claiming Emmeram confessed and gave Henry a hat, and Henry reports the truth to Heinz.
  - **Option 1:** Add a `log_failed_ask` journal and a dialogue branch where Henry tells Heinz he couldn't get Emmeram to talk, appropriately failing the objective.
  - **Option 2:** Add a `steal` or `snoop` objective that triggers if the conversation fails, allowing Henry to find the fox pelts himself to learn the truth.
- **[MINOR] L03** (bible_period) at `npc_quest_lines.agreed` (P1.21): Contains an anachronistic distance measurement ('half an hour'). The KCD bible explicitly forbids using minutes or hours for distance.
  - **Option 1:** If keeping the bugged Nicholas objective, rewrite to use landmarks: 'Walk south-west from here, out past the stud farm near Old Lhota...'
  - **Option 2:** If fixing the onward chain to point to Henslin Kohl, rewrite entirely to describe Henslin's location by the guildhall.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[POLISH] L07** (voice_fluency) at `npc_quest_text.offer` (P1.02): Uses 'digestive potion', which sounds like a modern clinical term or an RPG item rather than a peasant remedy.
  - *Proposed Rewrite:* "Nicholas told me the tavern stew barks! I need to know if Butcher Emmeram is selling vermin, but I dare not ask him at his stall. Find out for me! I have no silver, but you can have this stomach draught."
- **[POLISH] L08** (voice_fluency) at `npc_quest_text.thanks` (P1.18): Uses 'digestive potion', which sounds like a modern clinical term.
  - *Proposed Rewrite:* "Jesus Christ, I knew it! Here, take this draught. Please, tell Henslin Kohl the guildmaster. I dare not face Emmeram myself. Find Henslin by the guildhall near the church."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (P1.01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty response, causing the giver to stare silently before the menu opens.
  - *Proposed Rewrite:* "You there! You look like a lad who isn't afraid of a butcher's cleaver. Come here a moment!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (P1.01): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses generic fallback `opener` instead of reacting to the giver's nervous demeanour and the hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're about to be sick. What's wrong?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (P1.05): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Generic Henry `accept` line.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll go and ask him what's in the pot."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Heinz"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Butcher Emmeram"]
    Target -- "persuade" --> TurnIn["Return to Heinz"]
    Target -- "threaten" --> TurnIn["Return to Heinz"]
    Target -- "pay" --> TurnIn["Return to Heinz"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Onward chain sends Henry to Nicholas but resolves with Henslin Kohl. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Onward chain sends Henry to Nicholas but resolves with Henslin Kohl. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Fails both persuasion checks but mysteriously obtains the confession, the hat, and passes the truth to Heinz anyway. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **BROKEN** | Onward chain sends Henry to Nicholas but resolves with Henslin Kohl. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Onward chain sends Henry to Nicholas but resolves with Henslin Kohl. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Works as intended without onward chain involvement. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Works as intended without onward chain involvement. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Works as intended. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Works as intended. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Heinz | `kkut_additive_man_10` | Kuttenberg | `(3120.8, 731.3, 54.7)` | `#player:SetWorldPos({x=3120.8, y=731.3, z=54.7})` |
| **target** | Butcher Emmeram | `kkut_jimram` | Kuttenberg | `(3298.8, 775.6, 48.0)` | `#player:SetWorldPos({x=3298.8, y=775.6, z=48.0})` |
| **onward** | Henslin Kohl | `kkut_extras_man_43` | Kuttenberg | `(2983.3, 753.0, 57.1)` | `#player:SetWorldPos({x=2983.3, y=753.0, z=57.1})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Heinz:** *"Nicholas told me the tavern stew barks! I need to know if Butcher Emmeram is selling vermin, but I dare not ask him at his stall. Find out for me! I have no silver, but you can have this digestive potion."*
3. **Pick Choice:** `"Why are you so afraid to ask him yourself?"` → **Henry:** *"Why are you so afraid to ask him yourself?"*
4. **Heinz:** *"The man is a violent brute! If I even hinted his meat was foul, he'd take his cleaver to me right there in the street."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Heinz:** *"Thank God! You'll find his stall in the market square. Just head up the street from here, it's only a short walk."*
7. **HUD Objective:** `Ask Butcher Emmeram about the stew.`
8. **Journal Entry:** *"Heinz wants to know exactly what meat goes into the tavern stew. He's afraid to face Butcher Emmeram himself, so I have to go to the market stall and ask."*
9. **Pick Choice:** `"Heinz wants to know what's really in the meat you sell."` → **Henry:** *"Heinz wants to know what's really in the meat you sell."*
10. **Butcher Emmeram:** *"Tell Heinz it's the finest Kuttenberg mutton and poached venison, and he can choke on it."*
11. **Pick Choice:** `"If you don't give me the truth, he'll just keep spreading rumours that'll ruin your stall's good name."` → **Henry:** *"If you don't give me the truth, he'll just keep spreading rumours that'll ruin your stall's good name."*
12. **Butcher Emmeram:** *"Fine! The soldiers took the deer, so I buy what Nicholas brings. Nobody has sickened. Take this fox-fur hat and gloves, made from the very beasts, and forget we spoke."*
13. **Pick Choice:** `"I'll take the hat and gloves."` → **Henry:** *"I'll take the hat and gloves."*
14. **Butcher Emmeram:** *"Smart lad. Now go tell your jumpy friend his stew is fine."*
15. **Journal Entry:** *"Emmeram confessed that with the soldiers stripping the woods, he has been buying fox and wolf from the huntsman. He offered me his fox-fur hat and gloves to keep my mouth shut."*
16. **Opening Greeting (Heinz):** *"Bloody hell, did you ask Butcher Emmeram about the meat? My stomach's still turning just thinking about that tavern stew."*
17. **Pick Choice:** `"It's fox and wolf meat. He's been buying whatever the huntsman traps."` → **Henry:** *"It's fox and wolf meat. He's been buying whatever the huntsman traps."*
18. **Heinz:** *"Jesus Christ, I knew it! Here, take this potion. Please, tell Henslin Kohl the guildmaster. I dare not face Emmeram myself. Find Henslin by the guildhall near the church."*
19. **Heinz:** *"Nicholas the huntsman is still out there trapping foxes for the butcher. I want him made to swear to stop selling vermin, but I dare not go myself, he's a wild man! I'll tell you whatever you need to know from the town hall."*
20. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
21. **Heinz:** *"Praise be! He's out by his ruined lodge. Walk south-west from here for about half an hour, out past the stud farm near Old Lhota, and look for him in the meadow. I'll share what I know from the ledgers."*
22. **Journal Entry:** *"I told Henslin Kohl about Emmeram's fox meat. He wasn't exactly thrilled to hear it, but at least it's in the guild's hands now."*
23. **Pick Choice:** `"Heinz sent me. Butcher Emmeram has been selling fox and wolf meat to the taverns."` → **Henry:** *"Heinz sent me. Butcher Emmeram has been selling fox and wolf meat to the taverns."*
24. **Henslin Kohl:** *"Fox meat? Saint Lawrence preserve us. Are you certain of this?"*
25. **Henslin Kohl:** *"This is a terrible scandal for the guild. I'll have to decide what to do about Emmeram, but I thank you for bringing it to me."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Heinz wants to know what's really in the meat yo…"` → `"If you don't give me the truth, he'll just keep …"` → `"I'll take the hat and gloves."` → `"It's fox and wolf meat. He's been buying whateve…"` → `"I'll help you."` → `"Heinz sent me. Butcher Emmeram has been selling …"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why are you so afraid to ask him yourself?"` → `"I'll help you."` → `"Heinz wants to know what's really in the meat yo…"` → `"If you don't give me the truth, he'll just keep …"` → `"Tell me what's in it, or I'll go to the guildmas…"` → `"It's fox and wolf meat. He's been buying whateve…"` → `"I'll help you."` → `"Heinz sent me. Butcher Emmeram has been selling …"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why are you so afraid to ask him yourself?"` → `"I'll help you."` → `"Heinz wants to know what's really in the meat yo…"` → `"Tell me what's in it, or I'll go to the guildmas…"` → `"I'll take the hat and gloves."` → `"It's fox and wolf meat. He's been buying whateve…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why are you so afraid to ask him yourself?"` → `"I'll help you."` → `"Heinz wants to know what's really in the meat yo…"` → `"Here's some silver for your trouble. Just tell m…"` → `"It's fox and wolf meat. He's been buying whateve…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why are you so afraid to ask him yourself?"` → `"I'll help you."` → `"It's just mutton. Old, tough mutton, nothing els…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why are you so afraid to ask him yourself?"` → `"I'll help you."` → `"Heinz wants to know what's really in the meat yo…"` → `"If you don't give me the truth, he'll just keep …"` → `"I'll take the hat and gloves."` → `"I found out, but I'm keeping it to myself."`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Emmeram is dead. I couldn't ask him."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why are you so afraid to ask him yourself?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 5b3ad4bccce6
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5b3ad4bccce6 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5b3ad4bccce6 --all-paths
```

