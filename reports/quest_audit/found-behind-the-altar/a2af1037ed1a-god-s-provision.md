# God's Provision (`a2af1037ed1a`) — Score: **67.0 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *God's Provision* (`found-behind-the-altar`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`13/21` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest is a highly sympathetic and grounded adaptation of historical 1370s ecclesiastical disputes over church funds. The moral dilemma (a starving widow's survival versus a decaying parish roof) is excellent and feels distinctly like KCD. However, it currently suffers from a critical broken branch logic in the `threaten_no` fallback path, which magically grants Henry the purse even after the priest refuses him.

**Player Experience:** Players will appreciate the grounded stakes and the option to broker a mutually beneficial compromise. The writing is solid and captures the voices of the respective classes well. However, the missing walk-up hook makes the start feel slightly sterile, and players will be deeply confused if they fail the threaten speech check yet the priest suddenly hands over the item anyway.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **21.7** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **67.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The premise is rock-solid, but the broken fallback on `threaten_no` (handing Henry the purse after a flat rejection) is a major mechanical-narrative contradiction. The conversational loop in the broker path also drags the score down. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Information is relayed well, particularly in the broker path where Henry learns terms from the priest and conveys them to the widow. The score is only nicked by the forced dialogue repetition of `open` in the broker return. |
| **Voice & Journal Fluency** | **4 / 5** | Dialogue voices are authentic to KCD's class lines (the priest's sternness vs. the widow's weariness). Journals are mostly written correctly, but missing `greet_offer` hooks and generic openers require minor polish. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless adherence to 1403 Bohemia's everyday religious life. Grounded, mundane stakes with zero magical elements, keeping the scale to street-level interactions. |
| **Fun, Stakes & Agency** | **4 / 5** | A compelling 'hear both sides' dilemma that gives the player real agency to act purely on charity, law, intimidation, or mediation. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *God's Provision*) | **`SYMPATHETIC`** | The quest excellently combines two historical visitation records (a priest keeping 19 kopy found at the church, and a family's missing 20-kopy donation) into a single grounded, human dilemma without flattening the tension. The adaptation of the sums and the setting to a Kuttenberg housemaid is seamless. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The stakes directly mirror the 1377 Kostomlaty and 1379 St. Benedict visitation records. Tithe arrears and the parish roof are highly period-accurate, authentic concerns for a local priest. |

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

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.threaten_no` (P3.14 - P3.15): When Henry fails the threaten check (`threaten_no`), Father Clement tells him to 'Be gone, vagrant!', but the very next step magically grants Henry the purse and logs that Clement handed it over out of fear.
  - **Option 1:** Route `threaten_no` to a failed dialogue state so Henry must find another way (like stealing the purse from a chest).
  - **Option 2:** Change `threaten_no` to a partial capitulation where Clement gives it up but reports Henry, causing a reputation drop.
- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.brokered` (P5.16 - P5.17): When Henry returns to Father Clement to finalize the broker deal, the dialogue forces him to repeat his `open` line and listen to Clement's initial `refuse` again before the `brokered` option appears.
  - **Option 1:** Add a condition to `open` so it hides when the broker return objective is active, and attach `brokered` directly to the root menu.
  - **Option 2:** Add a distinct transitional line from Clement acknowledging Henry's return before jumping to `brokered`.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[POLISH] L05** (voice_fluency) at `npc_quest_lines.refuse` (P1.10): The phrasing 'and besides her tithe arrears, this church desperately needs a new roof' is slightly mechanical.
  - *Proposed Rewrite:* "That silver was abandoned on holy ground. It belongs to God and the parish. Besides, she owes tithe arrears, and this church desperately needs a new roof."
- **[POLISH] L06** (voice_fluency) at `npc_quest_lines.log_completed_threatened` (P4.17): The completion log for threatening Clement omits the fact that Henry returned the purse to Kunigunde, even though it triggers at hand-in.
  - *Proposed Rewrite:* "I threatened Father Clement into handing over the purse, and brought it back to Kunigunde for my reward."
- **[POLISH] L07** (voice_fluency) at `npc_quest_lines.log_completed_brokered` (P5.24): The completion log for brokering omits the fact that Henry returned the purse to Kunigunde, ending abruptly on getting it from Clement.
  - *Proposed Rewrite:* "Father Clement gave me the purse after I told him Kunigunde agreed to his terms. I took it back to her and got my reward."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up `greet_offer` hook is empty, so Kunigunde stares silently before Henry initiates conversation.
  - *Proposed Rewrite:* "Ay, lad! You look capable. Could you help a poor widow who's been robbed by the church?"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the generic 'Is there anything I can help you with?' instead of naturally reacting to Kunigunde's hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "Robbed by the church? What do you mean?"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean exposition and persuasion. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Clean minimal branch. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Failing the threaten check (`threaten_no`) results in Clement telling Henry to leave, but the quest immediately gives Henry the purse. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Successful threaten works logically. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Returning to Clement to finalize the deal forces Henry to repeat the opening question and get the refusal again before brokering. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Abandons cleanly. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Kunigunde | `kkut_additive_woman_1` | Kuttenberg | — | — |
| **target** | Father Clement | `kkut_additive_man_137` | Kuttenberg | `(3101.5, 961.5, 63.3)` | `#player:SetWorldPos({x=3101.5, y=961.5, z=63.3})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Kunigunde:** *"My Jarda hid his savings under the altar boards, but Father Clement found the heavy soot-stained purse and kept it. I'll starve this winter without it. Get it back from him, and I'll pay you well."*
3. **Pick Choice:** `"How did the priest find the purse in the first place?"` → **Henry:** *"How did the priest find the purse in the first place?"*
4. **Kunigunde:** *"He was poking around the rotten floorboards by the altar. Jarda hid it there coin by coin for twenty years, and now that thief claims it's his."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Kunigunde:** *"Finally, a bit of luck. You'll find him during the day out in the meadow north-west of here, just past the well in Old Kutna."*
7. **HUD Objective:** `Get Kunigunde's purse back from Father Clement.`
8. **Journal Entry:** *"Kunigunde the housemaid asked me to retrieve her late husband's purse from Father Clement. The priest found the old charcoal-burner's silver hidden under the altar."*
9. **Pick Choice:** `"I've come about the purse you found under the altar."` → **Henry:** *"I've come about the purse you found under the altar."*
10. **Father Clement:** *"That silver was abandoned on holy ground. It belongs to God and the parish, and besides her tithe arrears, this church desperately needs a new roof."*
11. **Pick Choice:** `"Kunigunde is a starving widow, Father. Surely charity comes before a new roof."` → **Henry:** *"Kunigunde is a starving widow, Father. Surely charity comes before a new roof."*
12. **Father Clement:** *"Perhaps you're right. A shepherd must care for his flock first. Take it to her."*
13. **Journal Entry:** *"I have the purse from Father Clement. I should take it back to Kunigunde."*
14. **Opening Greeting (Kunigunde):** *"Ay, did you speak to Father Clement? Please tell me you got my Jarda's savings back."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Kunigunde:** *"You actually got it. God bless you, lad, here's a little something from the pouch for your time."*
17. **Journal Entry:** *"I managed to talk Father Clement into handing over the widow's purse. I brought it back to Kunigunde and she paid me."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I've come about the purse you found under the al…"` → `"Kunigunde is a starving widow, Father. Surely ch…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"How did the priest find the purse in the first p…"` → `"I'll help you."` → `"I've come about the purse you found under the al…"` → `"Kunigunde is a starving widow, Father. Surely ch…"` → `"Hand over the widow's silver before I lose my te…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"How did the priest find the purse in the first p…"` → `"I'll help you."` → `"I've come about the purse you found under the al…"` → `"Hand over the widow's silver before I lose my te…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"How did the priest find the purse in the first p…"` → `"I'll help you."` → `"I've come about the purse you found under the al…"` → `"What if Kunigunde pays her tithe arrears out of …"` → `"Father Clement wants you to vow that the roof is…"` → `"I've come about the purse you found under the al…"` → `"Kunigunde agrees to your terms about the tithes …"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"How did the priest find the purse in the first p…"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest a2af1037ed1a
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest a2af1037ed1a --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest a2af1037ed1a --all-paths
```

