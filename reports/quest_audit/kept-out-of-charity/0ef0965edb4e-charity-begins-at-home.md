# Charity Begins at Home (`0ef0965edb4e`) — Score: **66.8 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Charity Begins at Home* (`kept-out-of-charity`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `6` (`13/21` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest accurately captures the 1379 visitation record's dispute between a priest and his housekeeper, presenting a believable 'hear both sides' scenario where both parties feel justified. The dialogue generally reads well, but the quest suffers from orphaned narrative setup: the player uncovers a juicy clue about the priest's mistress in Kolin, but can never use it against him. Additionally, there are minor epistemic slips (Henry magically knowing about 'life savings' if optional questions are skipped), an awkward dialogue repetition on the brokered path, and an anachronistic use of 'minutes'.

**Player Experience:** Players will appreciate the grounded, domestic stake of retrieving an old servant's purse and the opportunity to resolve it through a face-saving compromise. The situation feels authentically period-appropriate. However, players who take the time to investigate and learn about the priest's mistress will be frustrated that the game offers no dialogue option to actually blackmail or confront him with this information, leaving the twist feeling incomplete.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **19.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **66.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The central conflict is well-structured and logical, but the plot sets up a major blackmail hook (the Kolin mistress) that is entirely dropped in the resolution. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Henry magically refers to Constance's 'life savings' in the persuade branch even if the player skipped the 'more' question. Furthermore, the 'brokered' return path awkwardly forces Henry and the priest to repeat their opening lines without acknowledging the return trip. |
| **Voice & Journal Fluency** | **4 / 5** | Constance and Father Vincent have distinct, well-realized voices. The giver-dead log is perfectly dry. However, Henry threatening to 'break your nose' to a priest is unusually coarse for his culturally pious baseline. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Strong 1403 texture overall, capturing the tone of archidiaconal visitation disputes perfectly, though it contains a minor 'minutes' walk' anachronism. |
| **Fun, Stakes & Agency** | **3 / 5** | The 'law vs. conscience' mediation where Constance must swallow her pride is excellent, but the complete lack of mechanical payoff for uncovering the Kolin mistress severely flattens the investigative reward. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Charity Begins at Home*) | **`SYMPATHETIC`** | Compressing the sacristan witness's Kolin clue into Constance's own dialogue and dropping the complex split between unpaid wages and lent savings is a valid, sympathetic pacing adaptation for a small retrieve quest. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The core dispute—a housekeeper demanding back pay/savings while the priest insists he kept her purely 'in grace' (out of charity) because she was too weak to work—is a direct and faithful adaptation of the 1379 visitation records from Rousínov and Vrané. |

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

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L01** (engagement) at `npc_quest_lines.N/A` (npc_quest_lines.more_reply): The source story's twist (blackmailing the priest about his Kolin mistress) is set up in `more_reply` but completely orphaned. Henry never brings it up to Father Vincent, making the clue useless.
  - **Option 1:** Make `more` mandatory so `persuade` can safely mention the Kolin mistress without epistemic breaches.
  - **Option 2:** Add a second conditional `persuade` branch that only unlocks if Henry heard the Kolin clue, allowing him to blackmail Father Vincent.
  - **Option 3:** Move the Kolin accusation into the base `offer` so Henry always knows about it and can use it in his baseline persuade.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MINOR] L02** (epistemic) at `npc_quest_lines.persuade` (npc_quest_lines.persuade): Henry calls the purse her 'life savings', but in `canonical_minimal_expo`, Constance never used that phrase (only 'I need that coin before I freeze').
  - *Proposed Rewrite:* "She's an old woman, Father. You took all the coin she has left to survive the winter."
- **[MINOR] L03** (voice_fluency) at `npc_quest_lines.brokered` (npc_quest_lines.brokered): On the return trip to Father Vincent, the dialogue tree forces Henry to repeat his opening, and Vincent repeats his exact demand. Henry's reply needs to acknowledge the repetition to stitch the conversation smoothly.
  - *Proposed Rewrite:* "She already has. Constance admits you kept her out of pure Christian charity."
- **[MINOR] L04** (voice_fluency) at `npc_quest_lines.threaten` (npc_quest_lines.threaten): Henry threatening to 'break your nose' to a priest is unusually thuggish for his baseline character, who is culturally reflex-Christian and generally respects the cloth even when angry.
  - *Proposed Rewrite:* "Give it here, Father, before I forget you're a man of God and take it by force."
- **[MINOR] M03** (bible_period) at `npc_quest_lines.agreed` (npc_quest_lines.agreed): Matched `few minutes' walk`: Modern time unit (`minute`/`minutes`) prohibited by `bible.md` §5.3 & §8. — Modern time unit 'minutes' used, which violates the bible constraints on distance and time.
  - *Current:* "About time someone helped. You'll find him over by the church, just a few minutes' walk to the north-west. Don't let his holy words fool you."
  - *Proposed Rewrite:* "About time someone helped. You'll find him over by the church, just a short walk to the north-west. Don't let his holy words fool you."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence is empty, causing the giver to stare silently before the dialogue menu opens.
  - *Proposed Rewrite:* "Sakra, my back is killing me. And the Father won't even look my way."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses the generic fallback opener instead of reacting to the giver's obvious discomfort.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're in pain. Is there something wrong?"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | The Kolin clue is revealed but completely unused in the resolution. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Epistemic leak: Henry uses the phrase 'life savings' in persuade despite Constance never saying it in the offer. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Henry threatening a priest's nose is slightly out of voice. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Henry threatening a priest's nose is slightly out of voice. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Conversational stitching forces an awkward repetition of 'open' and 'refuse' lines before Henry can deliver the compromise. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Constance | `kkut_additive_woman_26` | Kuttenberg | — | — |
| **target** | Father Vincent | `kkut_additive_man_134` | Kuttenberg | `(3098.8, 962.8, 63.7)` | `#player:SetWorldPos({x=3098.8, y=962.8, z=63.7})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Constance:** *"Father Vincent took my heavy leather purse to buy draught horses. It has a frayed knot on the drawstrings. I need that coin before I freeze. I'll pay a few groschen if you get it back."*
3. **Pick Choice:** `"Where did the rest of the money go?"` → **Henry:** *"Where did the rest of the money go?"*
4. **Constance:** *"He bought spavined nags and rides to Kolin. If a man comes back smelling of cheap perfume, you've bought a whore, not a mare."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Constance:** *"About time someone helped. You'll find him over by the church, just a few minutes' walk to the north-west. Don't let his holy words fool you."*
7. **HUD Objective:** `Get Constance's leather purse from Father Vincent.`
8. **Journal Entry:** *"Constance asked me to get her heavy leather purse back from Father Vincent at the parsonage."*
9. **Pick Choice:** `"I've come for Constance's leather purse."` → **Henry:** *"I've come for Constance's leather purse."*
10. **Father Vincent:** *"That purse was a pious gift to God. Tell her I'll return it, provided she admits I kept her out of pure Christian charity."*
11. **Pick Choice:** `"She's an old woman. It's her life savings and she needs it to survive."` → **Henry:** *"She's an old woman. It's her life savings and she needs it to survive."*
12. **Father Vincent:** *"Lord have mercy. Take the wretched thing and leave me in peace."*
13. **Journal Entry:** *"I have the purse from Father Vincent. I should take it back to Constance."*
14. **Opening Greeting (Constance):** *"Did you get it back from Father Vincent yet? I'm telling you, I need that coin before the frost sets in."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Constance:** *"It's lighter than it was, but at least I have something left. Here is for your trouble."*
17. **Journal Entry:** *"I managed to talk Father Vincent into handing over Constance's heavy leather purse. I returned it to her and she gave me my reward."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I've come for Constance's leather purse."` → `"She's an old woman. It's her life savings and sh…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Where did the rest of the money go?"` → `"I'll help you."` → `"I've come for Constance's leather purse."` → `"She's an old woman. It's her life savings and sh…"` → `"Hand over that purse right now or I'll break you…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Where did the rest of the money go?"` → `"I'll help you."` → `"I've come for Constance's leather purse."` → `"Hand over that purse right now or I'll break you…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"Where did the rest of the money go?"` → `"I'll help you."` → `"I've come for Constance's leather purse."` → `"What if Constance admits you kept her out of cha…"` → `"Father Vincent wants you to admit he kept you ou…"` → `"I've come for Constance's leather purse."` → `"Constance admits you kept her out of pure Christ…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Where did the rest of the money go?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 0ef0965edb4e
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 0ef0965edb4e --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 0ef0965edb4e --all-paths
```

