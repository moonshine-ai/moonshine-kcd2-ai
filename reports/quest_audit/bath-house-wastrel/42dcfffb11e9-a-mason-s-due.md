# A Mason's Due (`42dcfffb11e9`) — Score: **71.5 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Dirty Linen* (`bath-house-wastrel`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `7` (`12/20` scripted sequences covered)
- **Follows**: `173c225b46a0` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** This quest is a sympathetic, well-grounded adaptation of the 'Dirty Linen' source story. It correctly follows the writer brief by focusing on the wage dispute and omitting the messy 3-NPC fistfight, keeping the core tension of the worker's exploitation intact. The dialogue voice is strong, and the bathhouse setting is authentic to 1403 Kuttenberg. However, it suffers from a few mechanical mismatches: the 'pay' branch requires Henry to nonsensically subsidize the exploitative employer, the 'threaten' combat flow lacks a post-fight surrender dialogue (leaving the 'he agreed' journal log unearned if Henry just beats him up), and the promised mining boots are not actually granted to the player's inventory due to an empty reward class.

**Player Experience:** Players will enjoy the grounded, working-class stakes and the satisfying continuation of Andreas's story from the predecessor scene. The dialogue for Henslin and Andreas is characterful and authentic. However, players who fail the intimidation check and get into a fistfight will find the transition jarring when Henslin never explicitly surrenders but the quest acts as if he agreed. Furthermore, players will feel cheated when they are promised grandfather's iron-toed boots but receive nothing in their inventory at the end.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **23.9** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **71.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | Stakes are clear, but the 'pay' branch logic is economically baffling (paying the boss to pay the worker), and the lack of a post-fight yield dialogue means the resolution of the combat path happens offscreen. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Flawless. The minimal-exposition path works perfectly since Henry only speaks of facts established in the initial offer, with no knowledge bleed. |
| **Voice & Journal Fluency** | **4 / 5** | NPC voices are excellent ('stubborn old mule', 'That clumsy fool breaks more brooms than he uses!'). Some of Henry's journal logs are slightly dry and lack his typical wry shrug, but the dialogue flows naturally. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Fits the 1403 Bohemia setting beautifully. The mundane reality of sweeping floors at the bathhouse, the drunken miners, and the wage theft all align with the grounded, earthy tone required. |
| **Fun, Stakes & Agency** | **4 / 5** | Resolving a wage dispute for a desperate worker is a compelling, human-scale hook. The options to persuade, threaten, or pay are standard and provide good player agency. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Dirty Linen*) | **`SYMPATHETIC`** | The quest correctly follows the writer brief by cutting the 3-NPC fistfight from the source story and focusing entirely on the realistic wage dispute, preserving the core theme of the worker's exploitation and pride. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately reflects the dynamic of Kutná Hora wage-miners (havíři) working shifts and visiting urban bathhouses that doubled as rowdy evening taverns. |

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

## 2. Actionable Issues

### A. Requires Human Input (`3` issues)

- **[MAJOR] L01** (reward_world) at `npc_quest_lines.reward_class` (reward_class): Andreas promises and hands over 'iron-toed mining boots', but `reward_class` is empty, meaning the player receives no actual item in their inventory.
  - **Option 1:** Assign a specific boot item GUID to `reward_class` (e.g., `mining_boots_heavy`).
  - **Option 2:** Change the reward to `money` and have him pay groschen instead.
- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.threaten_no` (npc_quest_lines.threaten_no): Failing the threaten check leads to a fight, but there is no `won_fight`/`yield` dialogue node. If Henry beats Henslin unconscious, Henslin never explicitly agrees to pay, yet Henry's journal claims he 'agreed to pay'.
  - **Option 1:** Add a `won_fight` dialog node where Henslin surrenders and verbally agrees to pay the wages.
  - **Option 2:** Rewrite the `log_completed_threatened` and Henry's `report` to acknowledge that Henry had to beat the promise out of him.
- **[MAJOR] L03** (narrative_sense) at `npc_quest_lines.pay` (npc_quest_lines.pay): In the `pay` branch, Henry pays 20 groschen to Henslin so that Henslin will pay Andreas his back wages. It is economically nonsensical for Henry to subsidize the exploitative employer.
  - **Option 1:** Rewrite the `pay` branch so Henry bribes Henslin to permanently raise Andreas's wage ('Here is some silver to cover the difference for the season').
  - **Option 2:** Change the `pay` branch so Henry just lies to Andreas and gives him the 20 groschen directly.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MINOR] L04** (narrative_sense) at `npc_quest_lines.dead_reply` (npc_quest_lines.dead_reply): Andreas immediately accuses Henry of murder ('I'm not giving you anything for murder!') even though Henslin could have died of natural causes or by someone else's hand offscreen.
  - *Proposed Rewrite:* "Dead? Jesus Christ, lad, I only wanted my wages, not for him to turn up a corpse! Just keep away from me, I don't want any part of this."
- **[POLISH] L07** (voice_fluency) at `npc_quest_lines.log_completed_persuaded` (npc_quest_lines.log_completed_persuaded): The journal log for persuading Henslin is slightly clunky and literal.
  - *Proposed Rewrite:* "I reminded Henslin that without Andreas around to throw out the drunks, the miners would smash his bathhouse to splinters. He saw sense and agreed to pay up."
- **[POLISH] L08** (voice_fluency) at `npc_quest_lines.log_abandoned` (npc_quest_lines.log_abandoned): The abandoned journal log is a bit stiff and lacks Henry's typical wry shrug.
  - *Proposed Rewrite:* "I promised to help Andreas get his wages out of the bathhouse keeper, but I changed my mind. He'll have to settle his own disputes. What can you do."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty string, leaving the giver silent before the choice menu.
  - *Proposed Rewrite:* "Ay, lad! You helped my Christina see sense, didn't you? Come here, I need to ask you a favour."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Generic opener does not hook into the giver's situation.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you've got something on your mind."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Andreas Oswald"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Henslin Binder"]
    Target -- "persuade" --> TurnIn["Return to Andreas Oswald"]
    Target -- "threaten" --> TurnIn["Return to Andreas Oswald"]
    Target -- "pay" --> TurnIn["Return to Andreas Oswald"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth, logical, and well-voiced. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Clean epistemic execution; Henry doesn't leak facts he skipped. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Missing a 'won_fight' surrender dialogue, making the jump from combat to 'he agreed' jarring. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Works well as a straightforward intimidation check. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **MINOR_ISSUES** | The narrative logic of Henry giving 20 groschen to the boss so the boss will pay the worker his back wages is confusing. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Andreas immediately accuses Henry of murder even if the target died of natural causes offscreen. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Works as intended. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Andreas Oswald | `kkut_additive_man_51` | Kuttenberg | `(3060.7, 697.5, 52.6)` | `#player:SetWorldPos({x=3060.7, y=697.5, z=52.6})` |
| **target** | Henslin Binder | `kkut_man_104` | Kuttenberg | `(2943.9, 760.4, 58.6)` | `#player:SetWorldPos({x=2943.9, y=760.4, z=58.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Andreas Oswald:** *"That skinflint Henslin at the Hradecka bathhouse owes me for sweeping his floors. He paid me a pittance because I kept the work secret. Go make him pay what's owed. I'll give you my wife's grandfather's iron-toed mining boots for your trouble."*
3. **Pick Choice:** `"Why did he pay you short in the first place?"` → **Henry:** *"Why did he pay you short in the first place?"*
4. **Andreas Oswald:** *"The plain fact is he knew I was desperate. He saw I was hiding the work from my wife and the guild, and squeezed me for it."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Andreas Oswald:** *"I reckon that's a weight off my mind. You'll find his bathhouse on the edge of town, right by the Hradecka smithy. Just walk a fair stretch to the east from this tavern."*
7. **HUD Objective:** `Get Henslin to pay the back wages.`
8. **Journal Entry:** *"Andreas Oswald asked me to pay a visit to Henslin Binder at his bathhouse in Hradecka. Henslin has been paying the mason a pittance for his evening work, and Andreas wants his rightful wages."*
9. **Pick Choice:** `"Andreas Oswald sent me. He says you've been shorting his wages for sweeping, and he wants his rightful pay."` → **Henry:** *"Andreas Oswald sent me. He says you've been shorting his wages for sweeping, and he wants his rightful pay."*
10. **Henslin Binder:** *"That clumsy fool breaks more brooms than he uses! He gets a fair wage for the little he does, and I won't give him a penny more."*
11. **Pick Choice:** `"If Andreas quits, who will throw out the drunken miners? They'll smash your tubs to splinters and cost you twice as much."` → **Henry:** *"If Andreas quits, who will throw out the drunken miners? They'll smash your tubs to splinters and cost you twice as much."*
12. **Henslin Binder:** *"Sakra. Fine, tell the whoreson he'll get his coin. I'm not dealing with the drunks myself."*
13. **Opening Greeting (Andreas Oswald):** *"God's nails, tell me you've settled my score with Henslin Binder at the bathhouse."*
14. **Pick Choice:** `"Henslin agreed to pay you what you're owed."` → **Henry:** *"Henslin agreed to pay you what you're owed."*
15. **Andreas Oswald:** *"Lord above, I didn't think you'd actually manage it! He's a stubborn old mule. Here, take the boots, just like I promised."*
16. **Journal Entry:** *"I reasoned with Henslin, pointing out that his tubs would be smashed by drunken miners if Andreas stopped coming, and he agreed to pay him."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Andreas Oswald sent me. He says you've been shor…"` → `"If Andreas quits, who will throw out the drunken…"` → `"Henslin agreed to pay you what you're owed."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why did he pay you short in the first place?"` → `"I'll help you."` → `"Andreas Oswald sent me. He says you've been shor…"` → `"If Andreas quits, who will throw out the drunken…"` → `"You'll pay him what you owe, or I'll drag you ou…"` → `"Henslin agreed to pay you what you're owed."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why did he pay you short in the first place?"` → `"I'll help you."` → `"Andreas Oswald sent me. He says you've been shor…"` → `"You'll pay him what you owe, or I'll drag you ou…"` → `"Henslin agreed to pay you what you're owed."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"Is there anything I can help you with?"` → `"Why did he pay you short in the first place?"` → `"I'll help you."` → `"Andreas Oswald sent me. He says you've been shor…"` → `"Here's some silver. Give it to Andreas and tell …"` → `"Henslin agreed to pay you what you're owed."`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Henslin Binder is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why did he pay you short in the first place?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 42dcfffb11e9
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 42dcfffb11e9 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 42dcfffb11e9 --all-paths
```

