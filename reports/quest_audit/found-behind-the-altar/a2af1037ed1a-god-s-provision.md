# God's Provision (`a2af1037ed1a`) — Score: **68.2 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *God's Provision* (`found-behind-the-altar`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `6` (`13/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** Overall, 'God's Provision' is a strong, historically grounded quest that brilliantly adapts a real 1377 consistory record into a compelling 'law vs. conscience' dilemma. The character voices are generally solid, and the dispute mediation ('broker') path is a great addition. However, the quest suffers from two major epistemic leaks in Kunigunde's ungated freeform knowledge, which spoil the quest's premise before it begins. Additionally, the journal logs for the 'threaten' and 'broker' resolutions omit the final hand-in to the widow, causing cross-branch inconsistency.

**Player Experience:** The player encounters a distressed widow and uncovers a nuanced dispute over an enormous sum of hidden silver, pitting the survival of a starving widow against the literal collapse of the parish church. The player has excellent agency to navigate this via persuasion, threats, or mediating a compromise. The pacing is tight and the stakes feel genuinely human, though players who explore Kunigunde's freeform chat before offering to help will have the twist spoiled early.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **68.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot is logically sound and the mediation path is excellent, but the 'threaten' and 'broker' journal completion logs cut off prematurely and fail to record Henry returning the silver to Kunigunde. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Severely impacted by Kunigunde's ungated knowledge topics leaking the plot prematurely. Within the quest dialogue itself, information flows cleanly, though the 'broker' path relies on a slightly awkward repetition of the 'greet_owed' line. |
| **Voice & Journal Fluency** | **4 / 5** | Henry's dialogue in the 'broker' path is a bit stiff/formal ('vows the roof is her duty too'), and the abandoned log is slightly flat. The rest of the cast sounds fantastic, especially Clement's lecturing tone. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Exceptional. The reliance on tithe arrears, the cost of roof timbers, and the theological claim over silver found on holy ground are authentic and strictly adhere to the Bible. |
| **Fun, Stakes & Agency** | **4 / 5** | A highly engaging dilemma with no clean 'good' answer. The stakes are intensely grounded, and the mediation option rewards players who listen to both sides. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *God's Provision*) | **`SYMPATHETIC`** | The quest faithfully adapts the 1377 Kostomlaty consistory record while cleanly adjusting the scope to fit engine limits (handling the hiding place in dialogue rather than as an interactable prop). |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Perfectly grounded. The staggering value of 19 kopy (sexagenas), the panic over unassigned silver on consecrated ground, and the tension over tithe arrears perfectly reflect 1403 Bohemian parish economics. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): `retrieve` of a purse from the priest; persuade / threaten / steal, with pay off (nobody buys back their own money). The hiding place is spoken about, not searchable, since the board cannot be added to the church. The widow's grief is dialogue, not a bench animation.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Consistory acts 1373–1379 (#2934)** (*Direct Bohemian Archival Record*, 1377 · Kostomlaty (Kostomlat)): A priest confesses he has 19 kopy of groschen belonging to his church, claiming he simply found the money hidden there by someone else.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 230 [Record #2934]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1102?lpage=230) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1102/246.jpg)
  - *Primary Excerpt (trans.):* "Dominus Mathias, parish priest of the church in Kostomlaty, cited ... confessed to having 19 sexagenae of groschen of his church, for which the rent of his said church must be bought, which monies he also says he found at his same church acquired by another..."
- **Visitation 1379–82 (#353)** (*Direct Bohemian Archival Record*, 1379 · Ecclesia sancti Benedicti): Nicolaus Kytansky says his family donated twenty sexagenas to the church from his mother's house sale, but the former parson Lucas took the money and its current whereabouts are unknown.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 99 [Record #353]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=99) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/101.jpg)
  - *Primary Excerpt (trans.):* "Also Nicolaus called Kytansky says that he himself gave for the said church 10 sexagenas of groschen, and his mother Margaretha called Kacinerin and Mara, sister of the said Nicolaus, 10 sexagenas from the testament of the aforesaid Margaretha, their mother..."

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
            <h3>Consistory acts 1373–1379 (#2934)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1377 · Kostomlaty (Kostomlat)</p>
          <p>A priest confesses he has 19 kopy of groschen belonging to his church, claiming he simply found the money hidden there by someone else.</p>
          <blockquote class="source-quote">&ldquo;Dominus Mathias, parish priest of the church in Kostomlaty, cited ... confessed to having 19 sexagenae of groschen of his church, for which the rent of his said church must be bought, which monies he also says he found at his same church acquired by another, which monies he pr...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 230 [Record #2934].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1102?lpage=230" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1102/246.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#353)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1379 · Ecclesia sancti Benedicti</p>
          <p>Nicolaus Kytansky says his family donated twenty sexagenas to the church from his mother&#x27;s house sale, but the former parson Lucas took the money and its current whereabouts are unknown.</p>
          <blockquote class="source-quote">&ldquo;Also Nicolaus called Kytansky says that he himself gave for the said church 10 sexagenas of groschen, and his mother Margaretha called Kacinerin and Mara, sister of the said Nicolaus, 10 sexagenas from the testament of the aforesaid Margaretha, their mother, which he the depon...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 99 [Record #353].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=99" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/101.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Kunigunde's bio and persona are well-written but feature two ungated knowledge topics that spoil the quest premise. Father Clement's base routine is bizarrely set to a grave robber's house, and his prompt card contains a minor typo.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Kunigunde (`kkut_additive_woman_1`) | wench *(routine: maidservant)* | villager_or_trade (~127g): clothes: Work dress; headwear: Embroidered bonnet | **`UPDATE_BIO`** | Two of her freeform knowledge topics ('clement_strictness' and 'tithe_arrears') explicitly mention the stolen silver but lack an 'after_quest' gate, causing massive spoilers before the quest begins. |
| **target** | Father Clement (`kkut_additive_man_137`) | priest | clergy (~253g): headwear: Cleric's hood | **`UPDATE_BIO`** | His prompt card contains a typo ('until she forgives her tithe arrears' instead of 'pays'). His base loitering schedule is set to a grave robber's house, though a custom day-target mechanic forces him to the church. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L06** (bible_period) at `npc_cast[target:kkut_additive_man_137]` (npc_cast[target:kkut_additive_man_137]): Father Clement's base loitering schedule is set to 'maliruvLek_vykradaciHrobuHome' (a grave robber's house), which clashes with his identity as a priest. While a custom day-target mechanic forces him to pray at the church, his base routine is highly irregular.
  - **Option 1:** Update Father Clement's base routine to a church or rectory node in Kuttenberg.
  - **Option 2:** Recast Father Clement to an existing priest NPC who already has a proper church routine.

### B. Auto-Fixable by Model Pass (`9` issues)

- **[MAJOR] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_woman_1:clement_strictness].after_quest` (npc_knowledge[kkut_additive_woman_1:clement_strictness].after_quest): Kunigunde's knowledge topic about Clement's strictness explicitly mentions that he found Jarda's silver and claims it for the roof, but it is UNGATED and available before the quest begins.
  - *Proposed Bio Update:* "a2af1037ed1a"
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_woman_1:tithe_arrears].after_quest` (npc_knowledge[kkut_additive_woman_1:tithe_arrears].after_quest): Kunigunde's knowledge topic about her tithe arrears explicitly mentions that the priest kept her silver, but it is UNGATED and available before the quest begins.
  - *Proposed Bio Update:* "a2af1037ed1a"
- **[MAJOR] L03** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_threatened` (npc_quest_lines.log_completed_threatened): The journal log for completing the quest via threats forgets to mention that Henry actually took the purse back to the widow and got paid, unlike the persuasion log.
  - *Proposed Rewrite:* "I threatened Father Clement and he handed over the widow's purse out of fear. I took it back to Kunigunde and she paid me."
- **[MAJOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_brokered` (npc_quest_lines.log_completed_brokered): The journal log for completing the quest via mediation forgets to mention that Henry took the purse back to the widow and got paid.
  - *Proposed Rewrite:* "Father Clement gave me the purse after I told him Kunigunde agreed to his terms. I took it back to the widow and got my reward."
- **[MINOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_137].card` (npc_person[kkut_additive_man_137].card): Father Clement's persona card contains a typo, stating he won't give the money up until Kunigunde 'forgives' her tithe arrears (she owes them, she cannot forgive them).
  - *Proposed Bio Update:* "You hold nineteen kopy of groschen you found under the altar, which Kunigunde claims, but you will not give it up until she pays her tithe arrears. You are strict, formal, and weary of sinners who lack discipline. You speak with a precise, lecturing tone and often tap your fingers against your chest as if counting. If asked what is wrong, you name Kunigunde and the purse, refusing to hand it over until she says before God that the parish roof is her duty. You do not ask strangers for help with this."
- **[POLISH] L07** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.broker` (npc_quest_lines.broker): Henry's phrasing 'vows the roof is her duty too' is a bit stiff and formal for his character.
  - *Proposed Rewrite:* "What if Kunigunde pays her tithes out of the silver, and promises to help with the roof?"
- **[POLISH] L08** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.apologise` (npc_quest_lines.apologise): Henry's phrasing when relaying the terms to Kunigunde is slightly stiff.
  - *Proposed Rewrite:* "Father Clement will give it back if you pay your tithes out of the silver, and promise to help with the roof."
- **[POLISH] L09** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.brokered` (npc_quest_lines.brokered): Henry's confirmation to Clement is slightly stiff.
  - *Proposed Rewrite:* "Kunigunde agreed to your terms. She'll pay the tithes and help with the roof."
- **[POLISH] L10** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_abandoned` (npc_quest_lines.log_abandoned): The abandoned log is a bit flat and lacks Henry's typical wry shrug.
  - *Proposed Rewrite:* "I told Kunigunde I wouldn't be getting involved after all. What can you do."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Kunigunde"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Father Clement"]
    Target -- "persuade" --> TurnIn["Return to Kunigunde"]
    Target -- "threaten" --> TurnIn["Return to Kunigunde"]
    Target -- "broker" --> Apology["Kunigunde: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean and well-paced. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Clean; Henry already learns about the altar boards in the offer line, so skipping 'more' introduces no logic leaps. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Fallback to threaten works smoothly. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | The completion log forgets to mention taking the purse back to the widow. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | The completion log forgets the final hand-in, and Henry's dialogue phrasing is slightly formal. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Functional, though the journal log could use a Henry shrug. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Kunigunde | `kkut_additive_woman_1` | Kuttenberg | — | — |
| **target** | Father Clement | `kkut_additive_man_137` | Kuttenberg | `(3109.0, 984.0, 0.0)` | `#player:SetWorldPos({x=3109.0, y=984.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Kunigunde):** *"Jesus Christ, what am I going to do... If only someone could talk some sense into him."*
2. **Pick Choice:** `"You look like you carry the weight of the world. What's wrong?"` → **Henry:** *"You look like you carry the weight of the world. What's wrong?"*
3. **Kunigunde:** *"My Jarda hid his savings under the altar boards, but Father Clement found the heavy soot-stained purse and kept it. I'll starve this winter without it. Get it back from him, and I'll pay you well."*
4. **Pick Choice:** `"How did the priest find the purse in the first place?"` → **Henry:** *"How did the priest find the purse in the first place?"*
5. **Kunigunde:** *"He was poking around the rotten floorboards by the altar. Jarda hid it there coin by coin for twenty years, and now that thief claims it's his."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Kunigunde:** *"Finally, a bit of luck. You'll find him during the day around the parish church or his rectory. He never strays far from his ledgers."*
8. **HUD Objective:** `Get Kunigunde's purse back from Father Clement.`
9. **Journal Entry:** *"Kunigunde the housemaid asked me to retrieve her late husband's purse from Father Clement. The priest found the old charcoal-burner's silver hidden under the altar."*
10. **Pick Choice:** `"I've come about the purse you found under the altar."` → **Henry:** *"I've come about the purse you found under the altar."*
11. **Father Clement:** *"That silver was abandoned on holy ground. It belongs to God and the parish, and besides her tithe arrears, this church desperately needs a new roof."*
12. **Pick Choice:** `"Kunigunde is a starving widow, Father. Surely charity comes before a new roof."` → **Henry:** *"Kunigunde is a starving widow, Father. Surely charity comes before a new roof."*
13. **Father Clement:** *"Perhaps you're right. A shepherd must care for his flock first. Take it to her."*
14. **Journal Entry:** *"I have the purse from Father Clement. I should take it back to Kunigunde."*
15. **Opening Greeting (Kunigunde):** *"Ay, did you speak to Father Clement? Please tell me you got my Jarda's savings back."*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Kunigunde:** *"You actually got it. God bless you, lad, here's a little something from the pouch for your time."*
18. **Journal Entry:** *"I managed to talk Father Clement into handing over the widow's purse. I brought it back to Kunigunde and she paid me."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you carry the weight of the world.…"` → `"I'll help you."` → `"I've come about the purse you found under the al…"` → `"Kunigunde is a starving widow, Father. Surely ch…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you carry the weight of the world.…"` → `"How did the priest find the purse in the first p…"` → `"I'll help you."` → `"I've come about the purse you found under the al…"` → `"Kunigunde is a starving widow, Father. Surely ch…"` → `"I've come about the purse you found under the al…"` → `"Hand over the widow's silver before I lose my te…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you carry the weight of the world.…"` → `"How did the priest find the purse in the first p…"` → `"I'll help you."` → `"I've come about the purse you found under the al…"` → `"Hand over the widow's silver before I lose my te…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"You look like you carry the weight of the world.…"` → `"How did the priest find the purse in the first p…"` → `"I'll help you."` → `"I've come about the purse you found under the al…"` → `"What if Kunigunde pays her tithe arrears out of …"` → `"Father Clement wants you to vow that the roof is…"` → `"Kunigunde agrees to your terms about the tithes …"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you carry the weight of the world.…"` → `"How did the priest find the purse in the first p…"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest a2af1037ed1a
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest a2af1037ed1a --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest a2af1037ed1a --all-paths
```

