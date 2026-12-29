# Reap What You Sow (`7f2cec070864`) — Score: **84.8 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Reap What You Sow* (`two-strips-of-barley`) | **Kind**: `travel` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `5` (`9/12` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest delivers a highly authentic 1403 Bohemian slice-of-life vignette, perfectly executing the 'rumour as reward' mechanic and capturing the wry vernacular of disgruntled farmers. The source adaptation is excellent: it smartly compresses the original story's scope into a workable `travel` errand while preserving the core historical usury dilemma and Father Maresh's judgment. Only minor polishing is required: `AUTO_FIXABLE` quest text adjustments to resolve a clash between the dialogue ('hoeing') and the engine's functional override (Paul sitting on a bench), alongside closing a slight epistemic leak in the minimal-exposition journal, and fixing a tense mismatch in Walter's post-quest bio.

**Player Experience:** The player is drawn in by an excellent walk-up hook from Walter, an angry farmer at the Lorec vineyard. The dialogue flows seamlessly and possesses exactly the earthy, practical tone of the base game. The historical setup (paying loan interest via field strips to circumvent usury bans) is completely period-accurate and grounds the small stakes. During the errand, if the player skips the optional questions, the journal prematurely assumes Henry knows what Paul's 'fair share' was supposed to be. Additionally, the player will observe Paul sitting on a bench (due to a mechanical override) rather than hoeing the field as the dialogue claims. Handing in the quest provides a satisfyingly mundane, highly useful world-reward (a tip on which tradesmen pay on time), reinforcing Henry's grounded mercenary nature.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **84.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot causality and rumor reward are beautifully integrated. The only slip is the physical action mismatch where Henry reports seeing Paul 'hoeing' despite the engine strictly pinning Paul to a bench during the errand. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Mostly clean, but the `minimal_expo` path contains a leak: Henry's journal notes Paul planted 'much more than his fair share' even if Henry skipped the `more` node and never learned what the fair share or loan terms actually were. |
| **Voice & Journal Fluency** | **5 / 5** | Flawless KCD2 voice. Walter and Paul sound exactly like bitter leaseholders ('By Christ's wounds', 'Sakra', 'spit blood'), and Henry is perfectly practical. The `giver_dead` log is a textbook example of dry gallows humor. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Exceptional period texture. The entire premise hinges on authentic 14th-century Bohemian agricultural usury loopholes, down to the kopa of groschen and the specific counting of field strips. |
| **Fun, Stakes & Agency** | **4 / 5** | A solid, flavorful world-building errand. Even though the mechanical interaction is limited to observing a target from afar, the strong character writing, plausible animosity, and useful rumor reward carry the scene. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Reap What You Sow*) | **`SYMPATHETIC`** | The quest intentionally compresses the original generated story by dropping the direct confrontation with the neighbour to fit a `travel` kind (observation) template. This is a sound editorial adaptation of the engine's limits while perfectly preserving the emotional core and premise of the source. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The quest accurately reflects the 1379-82 Visitation records (#728 and #1176) regarding the specific local practice of using field strips to mask interest, and the parish priest correctly identifying the illicit contract as usury. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): the `travel`/look errand as emitted: the marker sits on the neighbour, the `look` completes only in his hoeing window (`Calendar.GetWorldHourOfDay` against `npc_routine`), and the return is tell / lie. The field is whichever one his routine puts him in, and the offer must name the real hours. The number of strips is dialogue, not something the player counts.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Visitation 1379–82 (#728)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Pchery (Pcher)): The parish priest testifies that Marziko of Saky lends money to people on the condition that they allow him to sow two or three measures of grain in their fields as a form of usury. The vicar also reports him for usury.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 230 [Record #728]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=230) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/232.jpg)
  - *Primary Excerpt (trans.):* "Sir Johannes, priest there in the 20th year, questioned says, that the aforesaid lends money to men, so that they give to him in their fields to sow two or three strichs of some grain in the name of usury."
- **Visitation 1379–82 (#1176)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Krtely (Krtna)): The priest Peter reports that locals lend money on the condition that the debtor sows a measure of barley for them as interest. When he cited some parishioners to the Prague official for this illicit contract, the official rebuked the priest for harassing people and declared it was not usury.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 327 [Record #1176]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=327) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/329.jpg)
  - *Primary Excerpt (trans.):* "there are some in his parish who lend one sexagena of groschen under such a condition that the debtor sows a mutually agreed measure (strych) of barley in the name of usury; and he says that he had cited some of the said laymen on account of such illicit co..."
- **Moravian summonses 1374–1411 (#4918)** (*Direct Bohemian Archival Record*, 1398 · Chudobín, Měrotín (Chudobin, Mezicz)): Before arbitration finished, Benessius de Chudobin had the disputed meadows mowed, so the commissioner Wilhelmus arrested Vlricus's man, his cart, horses, and scythe.
  - *Citation:* Brandl, Vincencz, Libri citationum et sententiarum, seu, Knihy půhonné a nálezové. Tomus I (1872), p. 92 [Record #4918]. — [Primary Edition](https://www.rbmonline.cz/portal/book/803?lpage=92) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/803/101.jpg)
  - *Primary Excerpt (trans.):* "Benessius de Chudobin not waiting for the arbitration of good men, to whom they had come from both sides, procured to mow the grasses in the same meadows, about which the matter between them is turned, and there Wilhelmus the true commissioner arrested the..."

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
            <h3>Visitation 1379–82 (#728)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Pchery (Pcher)</p>
          <p>The parish priest testifies that Marziko of Saky lends money to people on the condition that they allow him to sow two or three measures of grain in their fields as a form of usury. The vicar also reports him for usury.</p>
          <blockquote class="source-quote">&ldquo;Sir Johannes, priest there in the 20th year, questioned says, that the aforesaid lends money to men, so that they give to him in their fields to sow two or three strichs of some grain in the name of usury.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 230 [Record #728].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=230" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/232.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#1176)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Krtely (Krtna)</p>
          <p>The priest Peter reports that locals lend money on the condition that the debtor sows a measure of barley for them as interest. When he cited some parishioners to the Prague official for this illicit contract, the official rebuked the priest for harassing people and declared it was not usury.</p>
          <blockquote class="source-quote">&ldquo;there are some in his parish who lend one sexagena of groschen under such a condition that the debtor sows a mutually agreed measure (strych) of barley in the name of usury; and he says that he had cited some of the said laymen on account of such illicit contracts before the o...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 327 [Record #1176].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=327" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/329.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Moravian summonses 1374–1411 (#4918)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1398 · Chudobín, Měrotín (Chudobin, Mezicz)</p>
          <p>Before arbitration finished, Benessius de Chudobin had the disputed meadows mowed, so the commissioner Wilhelmus arrested Vlricus&#x27;s man, his cart, horses, and scythe.</p>
          <blockquote class="source-quote">&ldquo;Benessius de Chudobin not waiting for the arbitration of good men, to whom they had come from both sides, procured to mow the grasses in the same meadows, about which the matter between them is turned, and there Wilhelmus the true commissioner arrested the man of Vlricus, the...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Brandl, Vincencz, Libri citationum et sententiarum, seu, Knihy půhonné a nálezové. Tomus I (1872), p. 92 [Record #4918].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/803?lpage=92" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/803/101.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Cast bios and freeform personas are richly developed and match their quest roles well. However, Walter's gated post-quest knowledge topic uses the present tense as if he is still seeking a helper, and the text's description of Paul's actions clashes with his mechanical bench routine.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Walter (`klor_man_21`) | farmer | villager_or_trade (~147g): clothes: Tunic; headwear: Coif, Narrow straw hat | **`UPDATE_BIO`** | His `the_barley_errand` knowledge topic is gated to `after_quest`, but the dialogue text is written in the present tense ('I need someone to walk by my field...'). |
| **target** | Paul (`klor_man_19`) | farmer | villager_or_trade (~265g): headwear: Wide straw hat | **`PASS`** | His bio, persona, and opinions are flawless. The discrepancy regarding his 'hoeing' stems from quest dialogue conflicting with a necessary engine override (bench sitting), which will be addressed via quest text rewrites. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_seen` (P2.09): Epistemic leak on the minimal exposition path: Henry didn't ask the `more` question, so he never learned what Paul's 'fair share' was supposed to be, yet the journal claims he saw him plant more than his fair share. Additionally, the log states Paul is 'hoeing away', but the quest engine specifically forces Paul to sit on a bench.
  - *Proposed Rewrite:* "I went down to the field and saw Paul sitting out there looking mighty smug, surveying all the land he had taken over."
- **[MINOR] L02** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.report` (P1.13): Henry reports that Paul is 'hoeing the whole field', but the engine uses custom mechanics (`routine_day_target='use@Bench'`) to pin Paul to a bench so the travel marker resolves cleanly. The dialogue must match the animation.
  - *Proposed Rewrite:* "He's sitting out there surveying the whole field, looking mighty pleased with himself."
- **[MINOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[klor_man_21:the_barley_errand].text` (Bio entry): Walter's knowledge topic about the finished errand is gated to `after_quest='7f2cec070864'`, yet it is written in the active present tense ('I need someone to walk by my field...') as if the player hasn't done it yet.
  - *Proposed Bio Update:* "I had Henry walk by my field and count the strips Paul sowed. He was only supposed to do two for the loan, but he planted more. I refused to go look myself and give him the satisfaction."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Walter"]) --> Offer["Offer (travel)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Paul"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Henry reports Paul is 'hoeing the whole field', but the engine mechanic sets Paul's routine target to a bench. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Epistemic leak in `log_seen` assumes knowledge of Paul's 'fair share' without asking the optional exposition question; identical 'hoeing' action clash. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Henry successfully invents a plausible lie that consoles the farmer and yields the reward without doing the legwork. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | The 'none of my business' response logically denies the player the rumour reward with appropriate scolding from Walter. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit with a perfectly weighted shrug in the journal. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Walter | `klor_man_21` | Lorec | `(3387.9, 955.2, 40.1)` | `#player:SetWorldPos({x=3387.9, y=955.2, z=40.1})` |
| **target** | Paul | `klor_man_19` | Lorec | `(3386.0, 950.0, 0.0)` | `#player:SetWorldPos({x=3386.0, y=950.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Walter):** *"Sakra! If he thinks I won't notice what he's doing..."*
2. **Pick Choice:** `"You look like you're ready to spit blood."` → **Henry:** *"You look like you're ready to spit blood."*
3. **Walter:** *"By Christ's wounds, Paul is stealing my land! I won't face him in the barn just to watch him gloat over my rotted seed. Go see what he's doing. I'll tell you who's hiring this month, who pays on the day and who pays late."*
4. **Pick Choice:** `"Why is he planting your field in the first place?"` → **Henry:** *"Why is he planting your field in the first place?"*
5. **Walter:** *"My seed corn rotted in the damp last winter, so I borrowed a kopa from him and let him sow two strips to pay for it. Now Father Maresh calls it usury and has barred us both from confession."*
6. **Pick Choice:** `"I can take a walk and see what he's up to."` → **Henry:** *"I can take a walk and see what he's up to."*
7. **Walter:** *"Good lad. He's out in the meadow. From my door, just walk past the well and keep going a short way down the slope."*
8. **HUD Objective:** `See how much barley Paul planted.`
9. **Journal Entry:** *"Walter the farmer wants me to see how much of his leasehold Paul has sown with barley, since he refuses to go himself."*
10. **World Action:** Walk within sight of Paul (arrogant).
11. **Journal Entry:** *"I went to the field and saw Paul hoeing away with a smug look, having clearly planted much more than his fair share."*
12. **Opening Greeting (Walter):** *"Sakra, what's taking so long? Have you had a look at Paul's fields yet, or is he still laughing at my ruin?"*
13. **Pick Choice:** `"He's out there hoeing the whole field, looking mighty pleased with himself."` → **Henry:** *"He's out there hoeing the whole field, looking mighty pleased with himself."*
14. **Walter:** *"Bloody hell, I knew it! The greedy bastard. Well, as promised: the cooper pays on the day, but avoid the smith."*
15. **Journal Entry:** *"I told Walter that Paul planted nearly the whole field, and he told me which tradesman pays on the day as promised."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're ready to spit blood."` → `"I can take a walk and see what he's up to."` → `"He's out there hoeing the whole field, looking m…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like you're ready to spit blood."` → `"Why is he planting your field in the first place…"` → `"I can take a walk and see what he's up to."` → `"He only sowed a small patch. The rest of the fie…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like you're ready to spit blood."` → `"Why is he planting your field in the first place…"` → `"I can take a walk and see what he's up to."` → `"I saw him, but what he's doing is his own busine…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're ready to spit blood."` → `"Why is he planting your field in the first place…"` → `"I can take a walk and see what he's up to."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 7f2cec070864
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7f2cec070864 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7f2cec070864 --all-paths
```

