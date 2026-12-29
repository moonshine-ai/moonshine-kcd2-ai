# Charity Begins at Home (`0ef0965edb4e`) — Score: **87.3 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Charity Begins at Home* (`kept-out-of-charity`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `6` (`13/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A highly authentic and engaging adaptation of a 14th-century visitation record. The quest features excellent KCD2 voice, a compelling dispute with a satisfying 'lesser evil' compromise path, and strong epistemic hygiene. The primary issues are physical routine clashes: the priest spends his day at a grave robber's home, and the servant's bio claims she scrubs all day while her engine routine is 'loitering'.

**Player Experience:** Players will enjoy a classic KCD2 domestic dispute with real historical flavor. The dialogue is sharp and characterful, and the option to broker a humiliating but practical compromise for the servant feels perfectly aligned with the game's moral latitude. The twist involving the Kolin mistress is well-integrated.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.8** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **87.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | The plot causality, motives, and economic plausibility are rock solid. The three resolution paths (persuade, threaten, broker) all make perfect sense and resolve the dispute logically. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Very strong overall. The Kolin secret is properly established in the offer, preventing any epistemic leaks on the minimal exposition path. The only flaw is a minor dialogue loop when the persuade check fails. |
| **Voice & Journal Fluency** | **5 / 5** | Flawless KCD2 voice. The dialogue uses period-appropriate phrasing ('spavined nags', 'Saints preserve us!'), and Henry's journal entries are perfectly dry and concise. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | The narrative perfectly captures the mundane, grounded tone of 1403 Bohemia and the historical source material. However, the priest's routine at a grave robber's home breaks immersion. |
| **Fun, Stakes & Agency** | **5 / 5** | The stakes are deeply human, and the 'law vs. conscience' dynamic is handled beautifully, especially in the brokered path where Constance must swallow her pride to get her money back. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Charity Begins at Home*) | **`SYMPATHETIC`** | The quest elegantly compresses the historical visitation records (#1088, #1251) into a direct dispute between the priest and the servant. Removing the sacristan witness and giving the Kolin secret directly to Constance streamlines the narrative while preserving the core moral tension and historical stakes. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The dispute over unpaid wages, charity, and stolen horses perfectly mirrors the 1379-82 visitation records and 1401-1404 consistory acts. The dialogue captures the period's clerical and domestic dynamics flawlessly. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `retrieve` of money via the holder menu, with a third soul as an optional witness who opens a second persuasion line. The servant is paid or not; her routine is the same either way, so the consequence is entirely in her card and Henry's log.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Visitation 1379–82 (#1088)** (*Direct Bohemian Archival Record*, 1379 · Vrané nad Vltavou (Wrany)): Voyka complains that the priest hasn't paid her yearly wage of 40 groschen for five and a half years, and that she has also lent him money, bringing his total debt to her to 230 groschen.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 310 [Record #1088]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=310) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/312.jpg)
  - *Primary Excerpt (trans.):* "for five and a half years the parish priest never paid her anything for wages, though in any year he ought to pay her 40 groschen and she also lent him money, which money extends to 4 threescore minus 10 groschen."
- **Visitation 1379–82 (#1251)** (*Direct Bohemian Archival Record*, 1379 · Rousínov (Russinow)): The priest explains that his housekeeper Prziba has been with him for nine years; he used to pay her 40 groschen a year, but for the last four years he has kept her out of charity because she is too weak to work.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 350 [Record #1251]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=350) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/352.jpg)
  - *Primary Excerpt (trans.):* "Also he says, that he keeps Prziba for nine years, to whom for four years for her wage he paid 40 groschen each year, but now for four years because she is weakened and cannot work, he keeps her in grace."
- **Consistory acts 1401–1404 (#4105)** (*Direct Bohemian Archival Record*, 1403 · Hořetice (Horzieticz)): Johannes, the parish priest of Hořetice, claims he suffered financial damage because robbers from Meissen stole his horses.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. část IV (1401-1404) (1898), p. 294 [Record #4105]. — [Primary Edition](https://www.rbmonline.cz/portal/book/448?lpage=294) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/448/308.jpg)
  - *Primary Excerpt (trans.):* "loss of horses taken from him by Meissen robbers, as he asserted"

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
            <h3>Visitation 1379–82 (#1088)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1379 · Vrané nad Vltavou (Wrany)</p>
          <p>Voyka complains that the priest hasn&#x27;t paid her yearly wage of 40 groschen for five and a half years, and that she has also lent him money, bringing his total debt to her to 230 groschen.</p>
          <blockquote class="source-quote">&ldquo;for five and a half years the parish priest never paid her anything for wages, though in any year he ought to pay her 40 groschen and she also lent him money, which money extends to 4 threescore minus 10 groschen.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 310 [Record #1088].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=310" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/312.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#1251)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1379 · Rousínov (Russinow)</p>
          <p>The priest explains that his housekeeper Prziba has been with him for nine years; he used to pay her 40 groschen a year, but for the last four years he has kept her out of charity because she is too weak to work.</p>
          <blockquote class="source-quote">&ldquo;Also he says, that he keeps Prziba for nine years, to whom for four years for her wage he paid 40 groschen each year, but now for four years because she is weakened and cannot work, he keeps her in grace.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 350 [Record #1251].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=350" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/352.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1401–1404 (#4105)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1403 · Hořetice (Horzieticz)</p>
          <p>Johannes, the parish priest of Hořetice, claims he suffered financial damage because robbers from Meissen stole his horses.</p>
          <blockquote class="source-quote">&ldquo;loss of horses taken from him by Meissen robbers, as he asserted&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. část IV (1401-1404) (1898), p. 294 [Record #4105].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/448?lpage=294" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/448/308.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The character personas and dialogue are excellent, but there are significant clashes with their physical KCD2 routines. Father Vincent has an invalid schedule for a priest, and Constance's bio claims she does heavy labor while her engine routine is 'loitering'.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Constance (`kkut_additive_woman_26`) | wench *(routine: maidservant)* | villager_or_trade (~150g): clothes: Work dress; headwear: Simple bonnet | **`UPDATE_BIO`** | Her self_account claims she scrubs floors from dawn till dusk, but her routine is 'loitering'. Her bio should be updated to reflect that she is now too frail for heavy work, which aligns with her routine and Vincent's claims. |
| **target** | Father Vincent (`kkut_additive_man_134`) | priest | clergy (~749g): clothes: Embroidered shirt; bareheaded | **`RECAST_NPC`** | His daily routine has him milling at a grave robber's home ('maliruvLek_vykradaciHrobuHome'), which is a severe clash for a parish priest. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L03** (voice_fluency) at `npc_quest_lines.persuade_no` (npc_quest_lines.persuade_no): When the `persuade` check fails, the dialogue loops back to the root, causing Henry and Vincent to repeat their exact same `open` and `refuse` lines ('I've come for Constance's leather purse.' / 'That purse was a pious gift...').
  - **Option 1:** Attach the `threaten` and `broker` options directly to the `refuse` hub so returning from a failed check doesn't replay the opener.
  - **Option 2:** Create an alternate return hub where Vincent says 'I've said my piece. Are you going to be reasonable or not?'

### B. Auto-Fixable by Model Pass (`2` issues)

- **[MAJOR] L01** (npc_bio) `[fix:RECAST_NPC]` at `npc_quest_lines.npc_cast` (npc_cast[target:kkut_additive_man_134]): Father Vincent is a parish priest, but his daily routine has him milling at a grave robber's home (`maliruvLek_vykradaciHrobuHome`) all day. This is a severe physical/schedule clash with his role.
  - *Recast / Bio Action:* "Recast Father Vincent to an available Kuttenberg priest soul with a valid church or parsonage routine (e.g., praying, writing, or milling at a church hub), as his current routine at a grave robber's home is invalid for his role."
- **[MINOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_woman_26].self_account` (npc_person[kkut_additive_woman_26].self_account): Constance claims in her self_account that she scrubs floors from dawn till dusk, but her physical KCD2 routine is entirely `loitering@staff`. Her bio should align with her engine behavior by leaning into her being physically unable to do heavy work anymore, which also matches Vincent's claims.
  - *Proposed Bio Update:* "I'm a housemaid here at the parsonage. Kept Father Vincent's hearth since ninety-one. We agreed on ten groschen a year, paid at Martinmas, and I earned every penny of it. I used to be able to do the work of two men before the chest fever took me five winters ago. Now my bones ache in the damp, and I can barely manage the sweeping. He says I'm kept out of Christian charity now. Charity, heh. If it's charity, why does he still owe me fifty groschen? Anyway, I get by."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Constance"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Father Vincent"]
    Target -- "persuade" --> TurnIn["Return to Constance"]
    Target -- "threaten" --> TurnIn["Return to Constance"]
    Target -- "broker" --> Apology["Constance: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flawless execution of the primary persuasion path. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Epistemically sound; the Kolin secret is established in the offer, so Henry's use of it in persuasion is earned. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Failing the persuade check loops back to the root, causing Henry and Vincent to awkwardly repeat their exact opening lines. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Clean and effective intimidation path. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **PASS** | An excellent, highly engaging compromise path that perfectly fits the KCD2 design philosophy. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard and functional. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Constance | `kkut_additive_woman_26` | Kuttenberg | — | — |
| **target** | Father Vincent | `kkut_additive_man_134` | Kuttenberg | `(3129.0, 966.0, 0.0)` | `#player:SetWorldPos({x=3129.0, y=966.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Constance):** *"You there, lad. You look like you've got strong legs and a moment to spare for an old woman."*
2. **Pick Choice:** `"You look troubled. What's the matter?"` → **Henry:** *"You look troubled. What's the matter?"*
3. **Constance:** *"Father Vincent took my heavy leather purse, claiming it was for draught horses, yet he rides to Kolin and comes back smelling of cheap perfume! Get my savings back, and I'll pay you."*
4. **Pick Choice:** `"Are you sure he spent it all on horses?"` → **Henry:** *"Are you sure he spent it all on horses?"*
5. **Constance:** *"He bought spavined nags and rides to Kolin. If a man comes back smelling of cheap perfume, you've bought a whore, not a mare."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Constance:** *"About time someone helped. You'll find him over by the church, just a short walk to the north-west. Don't let his holy words fool you."*
8. **HUD Objective:** `Get Constance's leather purse from Father Vincent.`
9. **Journal Entry:** *"Constance asked me to get her heavy leather purse back from Father Vincent at the parsonage."*
10. **Pick Choice:** `"I've come for Constance's leather purse."` → **Henry:** *"I've come for Constance's leather purse."*
11. **Father Vincent:** *"That purse was a pious gift to God. Tell her I'll return it, provided she admits I kept her out of pure Christian charity."*
12. **Pick Choice:** `"Constance knows those nags carry you to a woman in Kolin, Father. Return her purse quietly before the archdeacon hears where the parish silver goes."` → **Henry:** *"Constance knows those nags carry you to a woman in Kolin, Father. Return her purse quietly before the archdeacon hears where the parish silver goes."*
13. **Father Vincent:** *"Keep your voice down, for the love of God! Take the wretched purse and hold your tongue about Kolin."*
14. **Journal Entry:** *"I have the purse from Father Vincent. I should take it back to Constance."*
15. **Opening Greeting (Constance):** *"Did you get it back from Father Vincent yet? I'm telling you, I need that coin before the frost sets in."*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Constance:** *"It's lighter than it was, but at least I have something left. Here is for your trouble."*
18. **Journal Entry:** *"I managed to talk Father Vincent into handing over Constance's heavy leather purse. I returned it to her and she gave me my reward."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look troubled. What's the matter?"` → `"I'll help you."` → `"I've come for Constance's leather purse."` → `"Constance knows those nags carry you to a woman …"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look troubled. What's the matter?"` → `"Are you sure he spent it all on horses?"` → `"I'll help you."` → `"I've come for Constance's leather purse."` → `"Constance knows those nags carry you to a woman …"` → `"I've come for Constance's leather purse."` → `"Hand over that purse right now or I'll break you…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look troubled. What's the matter?"` → `"Are you sure he spent it all on horses?"` → `"I'll help you."` → `"I've come for Constance's leather purse."` → `"Hand over that purse right now or I'll break you…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"You look troubled. What's the matter?"` → `"Are you sure he spent it all on horses?"` → `"I'll help you."` → `"I've come for Constance's leather purse."` → `"What if Constance admits you kept her out of cha…"` → `"Father Vincent wants you to admit he kept you ou…"` → `"Constance admits you kept her out of pure Christ…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look troubled. What's the matter?"` → `"Are you sure he spent it all on horses?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 0ef0965edb4e
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 0ef0965edb4e --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 0ef0965edb4e --all-paths
```

