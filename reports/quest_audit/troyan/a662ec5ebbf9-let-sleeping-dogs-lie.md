# Let Sleeping Dogs Lie (`a662ec5ebbf9`) — Score: **74.2 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Let Sleeping Dogs Lie* (`troyan`) | **Kind**: `beat` | **Level**: `trosecko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `8` (`13/21` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A strong, grounded micro-quest that faithfully adapts a 1378 consistory court record into a compelling blackmail/joke dispute. The dialogue is sharp and Henry's journal entries are perfectly sized and voiced. However, the quest suffers from a major engine routine mismatch (Roger is scheduled in Kuttenberg despite the quest placing him in Trosky) and an ungated bio topic that leaks the core mystery before the quest begins. Minor polish is also needed for truncated bios and a conversational loop on the fallback path.

**Player Experience:** Players will enjoy the grounded, low-stakes drama of a bathmaid trying to hide her scandalous past from her betrothed. The confrontation with Roger offers good roleplaying variety (threaten, pay, persuade, or brawl), and the consequences of a public fistfight are realistically acknowledged by the giver. The reward of a rumor tip feels earned and appropriate for the setting.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **74.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Solid plot, simple stakes, and clean logical progression. The rumor reward matches the promise perfectly. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Good overall, but the ungated `ulrich_student` bio topic is a major spoiler leak, and the fallback path has a clumsy verbatim dialogue loop. |
| **Voice & Journal Fluency** | **4 / 5** | Henry's voice is spot on. NPCs sound natural, minus one modern sitcom phrase ('you people have no sense of humour') and an anachronism in the bio ('steel trap'). |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Adapts the historical cross-dressing and consistory court record perfectly. Fits the low stakes. The only flaw is the Nomad camp vs Kuttenberg routine clash. |
| **Fun, Stakes & Agency** | **4 / 5** | Engaging premise with the threat of public gossip, good options to resolve, and realistic reactions to violence. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Let Sleeping Dogs Lie*) | **`SYMPATHETIC`** | The quest faithfully adapts the core emotional stakes of the historical Anca record (the cross-dressing trip to Prague and the name Troyan) and the generated story's blackmail/joke premise. Moving the setting to Zhelejov and the Nomad camp is a standard and sympathetic engine adaptation. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The narrative directly lifts from the 1378 Consistory acts regarding Anca's confession of wearing breeches and being called Troyan. The stakes of reputation and marriage in 1403 Bohemia are handled authentically. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): the holder menu on the musician (persuade / threaten / pay) or a `beat`; no item. The wedding and the cooper are spoken about. The bathhouse is a shipped circle, so the gossip consequence is a card change; the face layer (`behaviors.md` §3) can put a smirk on the musician while the quest is open.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Consistory acts 1373–1379 (#2985)** (*Direct Bohemian Archival Record*, 1378 · Praha (Praga)): Anca confesses that on a trip to Prague, she wore breeches and her companion called her by the male name "Troyan".
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 262 [Record #2985]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1102?lpage=262) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1102/278.jpg)
  - *Primary Excerpt (trans.):* "Asked whether she was called by any other name, she responded that except once when she went to Prague, then her companion called her Troyan and that she also walked in breeches."
- **Visitation 1379–82 (#628)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Smolnice (Smolnicz)): A vicar is reported to wander through the village playing the lute and gittern, acting as a great brawler.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 202 [Record #628]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=202) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/204.jpg)
  - *Primary Excerpt (trans.):* "playing the lute and the gittern and is a great noisemaker."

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
            <h3>Consistory acts 1373–1379 (#2985)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1378 · Praha (Praga)</p>
          <p>Anca confesses that on a trip to Prague, she wore breeches and her companion called her by the male name &quot;Troyan&quot;.</p>
          <blockquote class="source-quote">&ldquo;Asked whether she was called by any other name, she responded that except once when she went to Prague, then her companion called her Troyan and that she also walked in breeches.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 262 [Record #2985].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1102?lpage=262" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1102/278.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#628)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Smolnice (Smolnicz)</p>
          <p>A vicar is reported to wander through the village playing the lute and gittern, acting as a great brawler.</p>
          <blockquote class="source-quote">&ldquo;playing the lute and the gittern and is a great noisemaker.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 202 [Record #628].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=202" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/204.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Alice and Roger have truncated long_bios due to generation artifacts, and Roger uses an anachronistic idiom ('steel trap'). Roger's engine routine places him in Kuttenberg shops despite living at the Trosky Nomad camp. Additionally, Roger's `ulrich_student` knowledge topic is ungated and leaks the core quest mystery before it begins.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Alice (`tzel_woman_8`) | bathhouse maid | villager_or_trade (~202g, pool f_bathmaid_04): e.g. Common ladies shoes; Frilled dress; Decorated headpiece | **`UPDATE_BIO`** | Truncated long_bio artifact needs fixing. |
| **target** | Roger (`tvez_man_21`) | gypsy *(routine: nomad of the camp)* | villager_or_trade (~279g, pool clothes_nomad_male): e.g. Loose hose; Riding boots; Miner's tunic; Felt hat | **`UPDATE_BIO`** | Truncated long_bio, anachronistic self_account, and ungated spoiler knowledge topic. Routine mismatch requires human design choice. |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L01** (npc_bio) at `npc_quest_lines.npc_routine` (P1.07): Roger (tvez_man_21) is described as living at the Nomad camp in Trosky, but his engine daily routine places him sleeping and eating at Kuttenberg shops (shop_noDesk_dedek and shop_noDesk_jew). He will not be found where Alice directs the player.
  - **Option 1:** Recast Roger to a soul that actually resides and has routines at the Trosky Nomad camp.
  - **Option 2:** Move the entire quest to Kuttenberg (recasting Alice to a Kuttenberg bathmaid).
- **[MINOR] L03** (epistemic) at `npc_quest_lines.open` (P3.14): If the player fails the persuade check, the dialogue returns to the root holder menu. But the walkthrough shows Henry and Roger repeating the exact same 'open' and 'refuse' lines verbatim before Henry can select 'threaten'.
  - **Option 1:** Unlink the `open` node from the repeatable hub so it only plays once.
  - **Option 2:** Use engine state checks to skip the `open` and `refuse` lines on subsequent hub visits.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L02** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[tvez_man_21:ulrich_student].after_quest` (Roger's Bio): The topic 'ulrich_student' reveals Alice's cross-dressing secret and is entirely ungated, meaning the player can spoil the quest's core mystery before starting it.
  - *Proposed Bio Update:* "a662ec5ebbf9"
- **[POLISH] L04** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.threaten_yes` (P3.17): The phrase 'you people have no sense of humour' sounds like a modern sitcom complaint.
  - *Proposed Rewrite:* "Keep your hands to yourself! Fine, I'll leave her be. Christ, you people are a miserable lot."
- **[POLISH] L05** (voice_fluency) `[fix:UPDATE_BIO]` at `npc_person[tvez_man_21].self_account` (Roger's Bio): 'Memory like a steel trap' is a 19th-century American idiom.
  - *Proposed Bio Update:* "I play the lute and sing for my supper, mostly out at the Nomad camp or whatever tavern will let me sit by the hearth. A quick song, a few pennies, and everyone goes home happy. I never forget a face or a tune, which comes in handy more often than you'd think. I know everyone around here by sight, and they know me. It's an honest living, so long as my strings hold out and my fingers don't freeze."
- **[POLISH] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[tzel_woman_8].long_bio` (Alice's Bio): The bio contains a generation truncation artifact: 'leaving her with nothing but ... him off.'
  - *Proposed Bio Update:* "Alice rises before the sun at the Zhelejov bathhouse, pulling her skirts over her cold legs in the draughty staff quarters. Her days are a blur of hauling wooden buckets from the well, scrubbing the wooden tubs with coarse sand, and washing the grime from levied men and tired travellers. By midday, her hands are raw and red, her back aching from the endless stooping. She works closely with Elizabeth, the only other maid she truly trusts, a young woman who covers her shifts when Alice needs to slip away. When dusk falls, Alice is still wringing out linens, her eyes darting nervously toward the yard. She sleeps on a thin pallet in the staff room, her ear pressed near a loose floorboard where she once kept a tin ring. Three years ago, Alice was a foolish girl on the Prague road. She travelled with a wandering student named Ulrich, hiding her sex beneath heavy breeches and a hood. Ulrich called her Troyan to fool the innkeepers. When his coin ran dry, he abandoned her. On top of this, the tin ring she kept as a secret reminder is missing from beneath the floorboard. She tells everyone it was her mother's, but the loss gnaws at her. Alice speaks in a low, hurried voice, constantly wiping her raw hands on her apron and glancing over her shoulder. She is vain about her hard-won respectability and terrified of being exposed as a wandering fraud."
- **[POLISH] L07** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[tvez_man_21].long_bio` (Roger's Bio): The bio contains a generation truncation artifact: 'He immediately ... tapping a rhythm on his leg...'
  - *Proposed Bio Update:* "Roger sleeps in the back of a covered wagon at the Nomad camp in the Trosky region, waking at first light when the camp begins to stir. His mornings are spent tending to his lute, checking the gut strings for wear and making small adjustments. This work takes twice as long as it should because he lacks a proper carving knife to shape the tuning pegs. Around midday, he walks into Zhelejov or whatever nearby village is holding a market, looking for a tavern or a busy crossroad where he can play for pennies. By dusk, he is usually leaning against a fence near the bathhouse, hoping to catch sight of a certain maid, before walking back to the wagons to sleep. He is young, quick-tongued, and too amused by his own wit. Three years ago, he was playing for coppers on the Prague road when he saw a loud wandering student named Ulrich walk into the tavern. Ulrich was accompanied by a remarkably pretty boy he called Troyan. Roger has a sharp eye for a face, and he immediately recognized Alice beneath the disguise. Now he amuses himself by calling out the name, always tapping a rhythm on his leg, a table, or the belly of his lute. He swears by his strings and calls people 'mate' or 'friend' whether he likes them or not. He is vain about his memory and his ear for music. He is secretly frightened of damaging his hands, which would leave him begging on the road, but he masks any worry with a quick grin and another joke."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Alice"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Roger"]
    Target -- "persuade" --> TurnIn["Return to Alice"]
    Target -- "threaten" --> TurnIn["Return to Alice"]
    Target -- "pay" --> TurnIn["Return to Alice"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean exposition and resolution. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Henry has enough context from the offer to proceed without asking 'more'. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Dialogue loops verbatim through the 'open' and 'refuse' lines before Henry can select 'threaten'. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Works well, though Roger's response contains a slightly modern idiom. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | 10 groschen is a believable bribe for silence. |
| `beat_fought` | Beat Target in Fistfight (`fought`) | `fought` | — | **PASS** | Excellent reaction from Alice regarding the public scene. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Realistic horror from Alice at the unintended escalation. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard shrug off. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Alice | `tzel_woman_8` | Zhelejov | — | — |
| **target** | Roger | `tvez_man_21` | Nomad camp | `(1086.0, 1933.0, 0.0)` | `#player:SetWorldPos({x=1086.0, y=1933.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Alice):** *"Christ, keep your voice down! What do you want?"*
2. **Pick Choice:** `"You look like you're jumping at shadows. What's wrong?"` → **Henry:** *"You look like you're jumping at shadows. What's wrong?"*
3. **Alice:** *"You're looking for work, aren't you? I can tell you which master here takes on strangers. But first, help me. A musician named Roger keeps shouting 'Troyan' at me from the fence. If Jacob, my betrothed, hears him, the wedding is ruined! I need him to stop."*
4. **Pick Choice:** `"Why does he call you that name?"` → **Henry:** *"Why does he call you that name?"*
5. **Alice:** *"I travelled with a student once, dressed as a boy to stay safe on the road. If Jacob finds out, he'll call off the wedding and I'm ruined."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Alice:** *"Thank the Lord. You'll find his wagons at the Nomad camp, just past the Lower Semine Mill. Please, make him swear to keep quiet."*
8. **HUD Objective:** `Make Roger promise to keep quiet.`
9. **Journal Entry:** *"Alice the bathmaid asked me to find a musician named Roger at the Nomad camp and make him promise to stop shouting the name Troyan at her."*
10. **Pick Choice:** `"Alice from the bathhouse sent me. She wants you to stop shouting that name at her."` → **Henry:** *"Alice from the bathhouse sent me. She wants you to stop shouting that name at her."*
11. **Roger:** *"Troyan? Ha! It's just a joke, lad. Why does she take everything so seriously?"*
12. **Pick Choice:** `"You're going to ruin her marriage over a joke. Leave the girl alone before you cause real trouble."` → **Henry:** *"You're going to ruin her marriage over a joke. Leave the girl alone before you cause real trouble."*
13. **Roger:** *"Alright, alright. If she's that worked up about it, I'll find another way to amuse myself."*
14. **Opening Greeting (Alice):** *"Well? Have you been to the Nomad camp yet? I'm still jumping at every sound expecting Roger to start shouting again."*
15. **Pick Choice:** `"It's settled. He won't be calling you that anymore."` → **Henry:** *"It's settled. He won't be calling you that anymore."*
16. **Alice:** *"Thank God. I hope I never hear that name again. As for what I promised, the master you want is the old cooper by the lower gate."*
17. **Journal Entry:** *"I made Roger see that his joke would ruin Alice's marriage. He agreed to drop the name, and Alice told me what she knew."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're jumping at shadows. What's …"` → `"I'll help you."` → `"Alice from the bathhouse sent me. She wants you …"` → `"You're going to ruin her marriage over a joke. L…"` → `"It's settled. He won't be calling you that anymo…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're jumping at shadows. What's …"` → `"Why does he call you that name?"` → `"I'll help you."` → `"Alice from the bathhouse sent me. She wants you …"` → `"You're going to ruin her marriage over a joke. L…"` → `"Alice from the bathhouse sent me. She wants you …"` → `"If you shout that name one more time, I'll beat …"` → `"It's settled. He won't be calling you that anymo…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're jumping at shadows. What's …"` → `"Why does he call you that name?"` → `"I'll help you."` → `"Alice from the bathhouse sent me. She wants you …"` → `"If you shout that name one more time, I'll beat …"` → `"It's settled. He won't be calling you that anymo…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look like you're jumping at shadows. What's …"` → `"Why does he call you that name?"` → `"I'll help you."` → `"Alice from the bathhouse sent me. She wants you …"` → `"Take this purse and forget you ever heard the na…"` → `"It's settled. He won't be calling you that anymo…"`
- **`beat_fought`** (Beat Target in Fistfight (`fought`)): `"You look like you're jumping at shadows. What's …"` → `"Why does he call you that name?"` → `"I'll help you."` → `"I knocked him into the dirt. He'll think twice b…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're jumping at shadows. What's …"` → `"I'll help you."` → `"I'm afraid Roger is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're jumping at shadows. What's …"` → `"Why does he call you that name?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest a662ec5ebbf9
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest a662ec5ebbf9 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest a662ec5ebbf9 --all-paths
```

