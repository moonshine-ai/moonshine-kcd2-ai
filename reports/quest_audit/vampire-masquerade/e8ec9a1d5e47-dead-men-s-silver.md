# Dead Men's Silver (`e8ec9a1d5e47`) — Score: **74.5 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Dead Men's Silver* (`vampire-masquerade`) | **Kind**: `return` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `5` (`9/12` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The atmospheric 'Dead Men's Silver' adapts a revenant and damp-mine story into a faithful KCD2 micro-quest. It accurately grounds period superstition in mundane reality (foul air in the Kuttenberg tunnels). However, it suffers from a major epistemic breach where Henry psychically learns of a partner's offscreen death before it is spoken, an immersion-breaking modern idiom ('death warmed up'), and a severe visual clash where the explicitly destitute thief wears top-tier plate armour.

**Player Experience:** Players will enjoy a spooky, grounded descent into Kuttenberg's old workings, reflecting authentic medieval fears of miasma and the undead. The branches for returning, keeping, or withholding the truth work cleanly. But the illusion cracks if they notice Henry divining the partner's death telepathically, or the 'impoverished' thief wearing heavy poleyns.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **74.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong plot and consequence, but Ginger's 'abandon' reply ('I'll manage on my own') contradicts the entire premise that he is too terrified to ever return to the tunnels. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Major breach: Henry asks what killed the partner in the `more` prompt, despite the partner's death never having been mentioned yet. |
| **Voice & Journal Fluency** | **4 / 5** | NPC voice is perfectly tuned to an earthy, terrified commoner. Henry's voice slips into a decidedly 20th-century British idiom ('death warmed up') in the opener. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless KCD2 texture. Superstition offered straight and deflated by events; the use of the abandoned Kuttenberg tunnels and mundane miasma hazards hits the sweet spot. |
| **Fun, Stakes & Agency** | **4 / 5** | Creepy, atmospheric, and provides a clear moral dilemma. Returning the items out of pity vs keeping them for profit is classically KCD2. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Dead Men's Silver*) | **`SYMPATHETIC`** | A highly sympathetic adaptation of the original brief and period Bohemian revenant/miasma chronicles. Framing the partner's death as 'bad air vs dead man's wrath' perfectly fits the KCD2 mandate of sincere superstition mapped to mundane hazards. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Spot-on integration of period archival anxieties (illicit grave looting as recorded in the 1379 Radotín visitation) and the very real dangers of bad air ('damp') in Kutná Hora's deep workings. Toponyms like Tandlmark provide authentic anchor points. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Abbot Jan Neplach of Opatovice, Summula chronicae tam Romanae quam Bohemicae (c. 1360s) — Bohemian Revenant Accounts (1336 & 1344)** (*Primary Period Work / Event*, 1336–1360s · Kingdom of Bohemia): Famous 14th-century Bohemian monastic chronicle recording panics over uncorrupted corpses (revenants/vampires) in Bohemia, here paired with the mundane medieval hazard of foul miasma ('damp') in sealed Kutná Hora vaults.
  - *Citation:* Jan Neplach, Summula chronicae tam Romanae quam Bohemicae, in Fontes rerum Bohemicarum, Tom. III, ed. Josef Emler (Prague, 1882), entries for 1336 (Myslata of Blov near Kadaň) and 1344 (woman of Lewin). — [Primary Edition](https://en.wikipedia.org/wiki/Jan_Neplach)
- **Visitation 1379–82 (#1127)** (*14th-c. Bohemian Archival Parallel*, 1379 · Radotín (Radotin)): 1379 Radotín visitation record of illicit grave-opening and theft of burial goods from a church tomb. (Archival summary: Consuls report that last year, when his mother died, the priest buried her in the grave of a former priest named Clement, exhuming Clement's body and stealing the vestments he was buried in.)
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 319 [Record #1127]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=319) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/321.jpg)
  - *Primary Excerpt (trans.):* "Also they say, that their plebanus himself in the year recently past before the feast of Saint Matthias the apostle, his mother being dead, buried her in the grave of dominus Clement, his third predecessor, and exhumed dominus Clement himself and from the s..."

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
            <h3>Abbot Jan Neplach of Opatovice, Summula chronicae tam Romanae quam Bohemicae (c. 1360s) — Bohemian Revenant Accounts (1336 &amp; 1344)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">1336–1360s · Kingdom of Bohemia</p>
          <p>Famous 14th-century Bohemian monastic chronicle recording panics over uncorrupted corpses (revenants/vampires) in Bohemia, here paired with the mundane medieval hazard of foul miasma (&#x27;damp&#x27;) in sealed Kutná Hora vaults.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Jan Neplach, Summula chronicae tam Romanae quam Bohemicae, in Fontes rerum Bohemicarum, Tom. III, ed. Josef Emler (Prague, 1882), entries for 1336 (Myslata of Blov near Kadaň) and 1344 (woman of Lewin).</span>
            <span class="source-links"><a href="https://en.wikipedia.org/wiki/Jan_Neplach" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#1127)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1379 · Radotín (Radotin)</p>
          <p>1379 Radotín visitation record of illicit grave-opening and theft of burial goods from a church tomb. (Archival summary: Consuls report that last year, when his mother died, the priest buried her in the grave of a former priest named Clement, exhuming Clement&#x27;s body and stealing the vestments he was buried in.)</p>
          <blockquote class="source-quote">&ldquo;Also they say, that their plebanus himself in the year recently past before the feast of Saint Matthias the apostle, his mother being dead, buried her in the grave of dominus Clement, his third predecessor, and exhumed dominus Clement himself and from the same grave took yet v...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 319 [Record #1127].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=319" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/321.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Ginger's visual KCD2 body entirely contradicts his bio. An impoverished alley loiterer who allegedly pawned a gambeson for ale money and has 'soles wearing through' is currently walking around in nearly 1,000 groschen worth of armour (poleyns and a long gambeson). Also, a pre-quest generic help reply leaks his specific terror of 'the dark'.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Ginger (`kkut_additive_man_73`) | ruffian | armed (~925g): armour: Poleyn, Gambeson long, Padded chausses; headwear: Miner's hood | **`RECAST_NPC`** | Wears heavy/expensive armor (poleyn, long gambeson) contradicting his deep poverty. Needs recast to a beggar/townsman. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.more` (P1.04): Henry asks 'What exactly killed your partner down there?' but Ginger only said 'Me and Nickel went down' and never mentioned that Nickel died.
  - *Proposed Rewrite:* "Where's Nickel? Why can't he take them back?"
- **[MAJOR] L02** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[giver:Ginger]` (Ginger's Body): Ginger's KCD2 body wears expensive poleyns and a long gambeson (~925g), which completely contradicts his bio of extreme poverty, wearing-through boots, and pawning a gambeson for ale money.
  - *Recast / Bio Action:* "Recast Ginger to an impoverished, unarmed beggar or drunkard soul, such as `budovaniLazni_drunkard1`, to match his bio of extreme poverty."
- **[MAJOR] L03** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.give_up_reply` (P5.12): Ginger says 'I'll manage on my own' if Henry abandons the quest, which contradicts his absolute terror and refusal to ever go back into the dark.
  - *Proposed Rewrite:* "Then I'm a dead man. The saints have mercy on my soul, because I'm never going back into that dark."
- **[MINOR] L04** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.opener` (P1.02): Henry uses the phrase 'death warmed up', which is a 20th-century modern idiom and breaks period immersion.
  - *Proposed Rewrite:* "You look terrible. What's the matter with you?"
- **[POLISH] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_seed_answer[Ginger:help_0].text` (Ginger's Help Reply): Ginger's generic help reply blurts out 'I'm staying out of the dark from now on' even if asked for directions before the quest begins, leaking his specific trauma out of context.
  - *Proposed Bio Update:* "I'm not doing any favours. You go bother someone else."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Ginger"]) --> Offer["Offer (return)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> WorldObj["Complete return Objective"] --> TurnIn["Return to Ginger"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Henry asks about Nickel's death before it is established. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Plays out cleanly. Skipping the exposition avoids the epistemic breach. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Henry keeping the items and bluffing the terrified thief works smoothly. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | A highly characteristic rogue branch where Henry refuses to reassure the thief. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Ginger's reaction to Henry abandoning the quest makes him suddenly brave enough to go into the dark himself. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Ginger | `kkut_additive_man_73` | Kuttenberg | `(3094.9, 515.6, 41.6)` | `#player:SetWorldPos({x=3094.9, y=515.6, z=41.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Ginger):** *"Jesus Christ... my bones are freezing..."*
2. **Pick Choice:** `"You look like death warmed up. What's wrong with you?"` → **Henry:** *"You look like death warmed up. What's wrong with you?"*
3. **Ginger:** *"It's a curse, I swear it! Me and Nickel went down into the old tunnels below the town... found a coffin in the dark. I took a few trinkets off the corpse, and now this fever's eating me alive! Put them back for me, I beg you! I'll tell you whatever you want to know if you do."*
4. **Pick Choice:** `"What exactly killed your partner down there?"` → **Henry:** *"What exactly killed your partner down there?"*
5. **Ginger:** *"Nickel went back for the gold left in the coffin. The bad air caught him, or the bad luck did. They found him dead near the wooden gallery."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Ginger:** *"Praise Saint Jude! Go to the Tandlmark, there's a grate leading down into the dark. Head past the crossroads till you hit the end of the wooden gallery. Here, take the trinkets... and may God protect you."*
8. **HUD Objective:** `Return the grave goods to the coffin.`
9. **Journal Entry:** *"Ginger stole grave goods from the coffin at the end of the wooden gallery past the crossroads, in the tunnels under the town. I have to put them back."*
10. **World Action:** Place 3x grave goods (handed over by Ginger) back into the coffin at the end of the wooden gallery past the crossroads, in the tunnels under the town.
11. **Journal Entry:** *"I found the pale corpse and put Ginger's stolen things back by the coffin."*
12. **Opening Greeting (Ginger):** *"Bloody hell, tell me you put those cursed trinkets back in the dirt. This fever is eating me alive and I need them gone."*
13. **Pick Choice:** `"I left the things right by the coffin."` → **Henry:** *"I left the things right by the coffin."*
14. **Ginger:** *"Christ almighty, you actually did it. Whatever you want to know from me, lad, you've only to ask."*
15. **Journal Entry:** *"Ginger swore to help me however he can, whatever I ask him, since I put the stolen trinkets back."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like death warmed up. What's wrong with…"` → `"I'll help you."` → `"I left the things right by the coffin."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like death warmed up. What's wrong with…"` → `"What exactly killed your partner down there?"` → `"I'll help you."` → `"I put your trinkets back in the coffin. Your bad…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like death warmed up. What's wrong with…"` → `"What exactly killed your partner down there?"` → `"I'll help you."` → `"I went down, but what I did there's my business."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like death warmed up. What's wrong with…"` → `"What exactly killed your partner down there?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest e8ec9a1d5e47
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest e8ec9a1d5e47 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest e8ec9a1d5e47 --all-paths
```

