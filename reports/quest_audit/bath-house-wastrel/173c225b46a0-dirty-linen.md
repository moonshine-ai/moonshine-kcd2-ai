# Dirty Linen (`173c225b46a0`) — Score: **62.8 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Dirty Linen* (`bath-house-wastrel`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`14/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest features excellent character voices and perfectly adapts the emotional stakes of the source story within engine limits. However, there is a critical narrative blocker: the dialogue and journal direct the player to find the husband sweeping floors at the bathhouse in the evening, but his AI schedule has him sleeping at home during those hours. Fixing this routine mismatch, alongside a minor epistemic slip and a modern time unit, will make this a flawless side quest.

**Player Experience:** The player is drawn in by a believable domestic dispute. Confronting the husband reveals a sympathetic twist—he is secretly working a second job out of pride to support his family. The dialogue is snappy, the stakes are real, and the choices to lie, threaten, or pay are satisfyingly handled, provided the player doesn't end up confronting the husband in his bed instead of the bathhouse.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **18.2** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **17.4** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **62.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The narrative flow and motivations are excellent, but the complete mismatch between the quest's premise (finding Andreas working at the bathhouse at night) and his actual AI routine (sleeping at home) is a fundamental continuity break. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Generally very clean, but Henry magically knows the husband smells of 'lye' even if the player skips the optional exposition node that introduces this specific detail. |
| **Voice & Journal Fluency** | **5 / 5** | Flawless KCD voice. Christina's exasperated 'Lord above' and Andreas's defensive pride sound exactly like 15th-century Bohemian commoners. The journal entries are perfectly dry and concise. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Captures the mundane struggles of the era perfectly. Only a minor slip where Christina uses the modern time unit 'minutes'. |
| **Fun, Stakes & Agency** | **4 / 5** | High human stakes derived from a mundane premise. The choices to lie to protect his pride, or force the truth out of him, make for a very satisfying small-scale resolution. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Dirty Linen*) | **`SYMPATHETIC`** | The quest adapts the core premise perfectly. The writer intentionally omitted the fist fight and boots reward due to engine limits (as noted in the Writer Brief), focusing instead on the human dynamic of the husband's wounded pride and secret second job. This is a very sympathetic and well-executed adaptation. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The dialogue accurately reflects the precarious economic status of wage-miners (havíři) having their wages cut by the master (Udo) and moonlighting at the bathhouse, fitting the cited primary sources on Kutná Hora labour and bathhouse environments. |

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

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.routine` (World Data / npc_quest_text.offer): The quest explicitly directs the player to find Andreas at the bathhouse 'this evening' (in dialogue and journal), but Andreas's actual schedule (00:00-00:00 sleeping, 07:00-20:00 mining/loitering) never places him there. The player will confront him in his bed at home instead, breaking the narrative.
  - **Option 1:** Add an evening routine slot (e.g. 20:00-00:00) placing Andreas at Henslin Binder's bathhouse to sweep floors before he goes to sleep.
  - **Option 2:** If the routine cannot be changed, rewrite the quest premise so Henry confronts him during the day at the works or tavern instead.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MINOR] L02** (epistemic) at `npc_quest_lines.open` (npc_quest_lines.open): Henry mentions Andreas 'smelling of lye', but if the player skipped the optional 'more' question, Christina only told them he was 'smelling of the baths'. This causes unearned knowledge on the canonical_minimal_expo path.
  - *Proposed Rewrite:* "Your wife Christina sent me. She wants to know what you're really doing here every night, smelling of the baths and sporting a black eye."
- **[MINOR] M04** (bible_period) at `npc_quest_lines.agreed` (npc_quest_lines.agreed): Matched `few minutes' walk`: Modern time unit (`minute`/`minutes`) prohibited by `bible.md` §5.3 & §8. — Christina uses the modern time unit 'minutes' ('a few minutes' walk'), which is banned by the narrative bible.
  - *Current:* "Lord above, finally someone with sense. Henslin's bathhouse is just a few minutes' walk south-east of here. Find him and get the truth."
  - *Proposed Rewrite:* "Lord above, finally someone with sense. Henslin's bathhouse is just a short walk south-east of here. Find him and get the truth."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up hook is missing (empty Response), leaving the giver awkwardly silent before the UI opens.
  - *Proposed Rewrite:* "You there! I need a favour from someone who isn't afraid of a bathhouse."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback opener instead of reacting to the giver's distress.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look upset. What's wrong?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (npc_quest_lines.accept): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Uses a generic 'I'll help you' instead of a custom contextual acceptance line.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll go to the bathhouse and see what he's up to."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Andreas's schedule never places him at the bathhouse, making it impossible to naturally confront him there as the dialogue intends. Also missing custom opener/accept nodes. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Same schedule blocker. Furthermore, Henry mentions 'lye' in his open node despite skipping the 'more' question that provides this detail. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Schedule blocker. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **BROKEN** | Schedule blocker. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Schedule blocker. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Path technically functions without seeing Andreas, but is missing custom walk-up, opener, and accept nodes. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **BROKEN** | Schedule blocker. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Missing custom walk-up, opener, and accept nodes. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Missing custom walk-up, opener, and accept nodes. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Christina Oswald | `kkut_extras_woman_158` | Kuttenberg | — | — |
| **target** | Andreas Oswald | `kkut_additive_man_51` | Kuttenberg | `(3060.7, 697.5, 52.6)` | `#player:SetWorldPos({x=3060.7, y=697.5, z=52.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Christina Oswald:** *"My Andreas is a mason, but lately comes home smelling of the baths and sporting a black eye. He's squandering our rent at Henslin Binder's place at Hradecka. I can't cross that threshold. Find him and demand the truth, and I'll pay you."*
3. **Pick Choice:** `"How long has he been coming home late?"` → **Henry:** *"How long has he been coming home late?"*
4. **Christina Oswald:** *"Since before Lent. He used to come straight home from the Italian Court, but now he stinks of cheap wine and lye every single night."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Christina Oswald:** *"Lord above, finally someone with sense. Henslin's bathhouse is just a few minutes' walk south-east of here. Find him and get the truth."*
7. **HUD Objective:** `Get the truth from Andreas.`
8. **Journal Entry:** *"Christina Oswald thinks her husband Andreas is seeing a woman at the bathhouse. She's too proud to go there herself, so she wants me to find him this evening and ask."*
9. **Pick Choice:** `"Your wife Christina sent me. She wants to know what you're really doing here every night, smelling of lye and sporting a black eye."` → **Henry:** *"Your wife Christina sent me. She wants to know what you're really doing here every night, smelling of lye and sporting a black eye."*
10. **Andreas Oswald:** *"Tell Christina a man who works hard stone all day is entitled to a bath and a jug of ale without being questioned by the whole town."*
11. **Pick Choice:** `"She thinks you're spending the rent on bath-maids. If you don't tell me, she'll probably come down here herself and cause a scene."` → **Henry:** *"She thinks you're spending the rent on bath-maids. If you don't tell me, she'll probably come down here herself and cause a scene."*
12. **Andreas Oswald:** *"Christ! Don't let her come here. Udo cut our wages, so I sweep Henslin's floors and throw out drunks for rent. Just don't tell the other masons."*
13. **Journal Entry:** *"Andreas confessed his wages were cut. He sweeps floors and throws out drunks at the bathhouse to make the rent, but was too ashamed to admit it."*
14. **Opening Greeting (Christina Oswald):** *"Tell me you've been to Henslin Binder's! Is my Andreas squandering our rent on those maids?"*
15. **Pick Choice:** `"He isn't seeing a bath-maid. His wages were cut, so he sweeps floors at the bathhouse to pay your rent."` → **Henry:** *"He isn't seeing a bath-maid. His wages were cut, so he sweeps floors at the bathhouse to pay your rent."*
16. **Christina Oswald:** *"Sweeping floors? My Andreas, hauling dirty water like a common servant? Lord above. Here's your coin, lad."*
17. **Journal Entry:** *"I told Christina the truth about Andreas sweeping floors at the bathhouse, and she paid me. She was more shocked that he was working like a servant than anything else."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Your wife Christina sent me. She wants to know w…"` → `"She thinks you're spending the rent on bath-maid…"` → `"He isn't seeing a bath-maid. His wages were cut,…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"How long has he been coming home late?"` → `"I'll help you."` → `"Your wife Christina sent me. She wants to know w…"` → `"She thinks you're spending the rent on bath-maid…"` → `"Tell me what you're doing, or I'll tell the othe…"` → `"He isn't seeing a bath-maid. His wages were cut,…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"How long has he been coming home late?"` → `"I'll help you."` → `"Your wife Christina sent me. She wants to know w…"` → `"Tell me what you're doing, or I'll tell the othe…"` → `"He isn't seeing a bath-maid. His wages were cut,…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"How long has he been coming home late?"` → `"I'll help you."` → `"Your wife Christina sent me. She wants to know w…"` → `"I'll give you a few groschen from my own purse i…"` → `"He isn't seeing a bath-maid. His wages were cut,…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"How long has he been coming home late?"` → `"I'll help you."` → `"He's just drinking and throwing dice with the ot…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"How long has he been coming home late?"` → `"I'll help you."` → `"Your wife Christina sent me. She wants to know w…"` → `"She thinks you're spending the rent on bath-maid…"` → `"I spoke to him, but it's not my place to tell yo…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Andreas is dead. He died before I could find out…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"How long has he been coming home late?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 173c225b46a0
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 173c225b46a0 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 173c225b46a0 --all-paths
```

