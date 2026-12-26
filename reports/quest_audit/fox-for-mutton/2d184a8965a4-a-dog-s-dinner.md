# A Dog's Dinner (`2d184a8965a4`) — Score: **77.1 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fox for Mutton* (`fox-for-mutton`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `7` (`12/20` scripted sequences covered)
- **Follows**: `5b3ad4bccce6` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest effectively bridges the 'Fox for Mutton' arc's conclusion, delivering the necessary confrontation with the hunter while keeping stakes appropriately personal (a terrified town hall porter). Issues are largely mechanical text mismatches (reward dialogue promises groschen while mechanics grant none) and one minor anachronistic phrasing ('half an hour').

**Player Experience:** Players get a satisfying wrap-up to the fox-meat scandal by going straight to the source. The choices map well to Henry's skills (persuade, pay, threaten) and the dialogue establishes the hunter's bitter motives realistically. The reward mismatch needs addressing, but the core narrative flow holds up well.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **15.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **77.1** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Solid cause-and-effect with realistic motives. Marred mainly by a contradictory journal log and hand-in line that reference a cash payout not mechanically supported. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Excellent tracking of who knows what. Henry uses information established entirely on-screen or in the predecessor scene without unexplained leaps. |
| **Voice & Journal Fluency** | **4 / 5** | Good characterization of Heinz's anxiety and Nicholas's bitterness. Misses the custom hook/opener, using generic fallbacks instead. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Captures the everyday, domestic KCD stakes perfectly, but contains a clear period slip by using 'half an hour' as a distance measurement. |
| **Fun, Stakes & Agency** | **4 / 5** | Provides a satisfying finality to the fox meat plotline with well-supported skill checks and a fun cowardly giver. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Fox for Mutton*) | **`SYMPATHETIC`** | Wisely splits the hunter confrontation into its own follow-up scene, pacing out the investigation and allowing targeted wrap-up dialogue for Nicholas's predicament without overloading a single scene. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Perfectly grounds the fear of consuming fox/wolf meat with the exact 1375 consistory record (Drslaus warning), framing it in authentic period anxieties over food purity and guild corruption. |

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

### A. Requires Human Input (`1` issue)

- **[MAJOR] M03** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here's a ` — slate: 'his word that Henry will have what help he can give: he will tell Henry whatever he knows, when asked'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Quest dialogue and thanks claim an immediate physical reward ('Here's a few groschen...'), but `reward_groschen == 0` and slate states he gives his word/ledger access, causing a complete mechanical reward mismatch.)
  - *Current text:* "He swore it? God bless you, lad! At least that bastard won't be feeding anyone else his vermin. Here's a few groschen for your trouble."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Increase `reward_groschen` to 10 or 15 so Henry actually gets the promised coins.
  - **Option 5:** Rewrite `thanks` to remove the groschen reference and fully lean into the ledger access (e.g., 'You have my word—if ever you need a look at the town ledgers, I'm your man.').

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MINOR] L04** (bible_period) at `npc_quest_lines.agreed` (npc_quest_lines.agreed): Heinz uses 'half an hour' as a distance unit, violating the rule against using hours/minutes for time and units for distance.
  - *Proposed Rewrite:* "Praise be! He's out by his ruined lodge. Head out past the Old Lhota stud farm and look for him in the meadow. Do this, and I'll share what I know from the ledgers."
- **[MINOR] L05** (narrative_sense) at `npc_quest_lines.log_completed_persuaded` (npc_quest_lines.log_completed_persuaded): The completed log claims Henry 'was paid', contradicting the verbal reward established in the prompt which is ledger information/his word rather than coin.
  - *Proposed Rewrite:* "I reasoned with Nicholas that the guild would hang him for selling foxes. He swore to stop, and I returned to Heinz to claim his promise of help."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty `<Response />`.
  - *Proposed Rewrite:* "Over here, lad! Shh! I need a word."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses generic fallback `opener` instead of reacting to the giver's nervous hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're jumping at shadows. What's wrong?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Heinz"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Nicholas"]
    Target -- "persuade" --> TurnIn["Return to Heinz"]
    Target -- "threaten" --> TurnIn["Return to Heinz"]
    Target -- "pay" --> TurnIn["Return to Heinz"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Reward mismatch in text, 'half an hour' modern phrase. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Reward mismatch in text, 'half an hour' modern phrase. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Reward mismatch in text, 'half an hour' modern phrase. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Reward mismatch in text, 'half an hour' modern phrase. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Reward mismatch in text, 'half an hour' modern phrase. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Clean resolution. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean resolution. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Heinz | `kkut_additive_man_10` | Kuttenberg | `(3120.8, 731.3, 54.7)` | `#player:SetWorldPos({x=3120.8, y=731.3, z=54.7})` |
| **target** | Nicholas | `krab_man_29` | gamekeepers | `(300.6, 941.4, 97.1)` | `#player:SetWorldPos({x=300.6, y=941.4, z=97.1})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Heinz:** *"Nicholas the huntsman is still out there trapping foxes for the butcher. I want him made to swear to stop selling vermin, but I dare not go myself, he's a wild man! I'll tell you whatever you need to know from the town hall."*
3. **Pick Choice:** `"Why does he trap foxes instead of deer?"` → **Henry:** *"Why does he trap foxes instead of deer?"*
4. **Heinz:** *"Because the woods are crawling with soldiers shooting everything that moves. He traps vermin because he's too frightened to hunt the King's deer properly."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Heinz:** *"Praise be! He's out by his ruined lodge. Walk south-west from here for about half an hour, out past the stud farm near Old Lhota, and look for him in the meadow. I'll share what I know from the ledgers."*
7. **HUD Objective:** `Make Nicholas swear to stop trapping foxes.`
8. **Journal Entry:** *"Heinz wants the huntsman Nicholas to answer for bringing fox meat into town. I have to find him at his lodge and make him swear to stop selling vermin."*
9. **Pick Choice:** `"Heinz the porter sent me. He knows about the foxes you've been selling to Emmeram, and he wants you to swear you'll stop doing it."` → **Henry:** *"Heinz the porter sent me. He knows about the foxes you've been selling to Emmeram, and he wants you to swear you'll stop doing it."*
10. **Nicholas:** *"That sniveling little rat? The soldiers take all the deer, and a man has to eat. Tell Heinz to mind his own business."*
11. **Pick Choice:** `"If the guildmaster gets proof you're trapping foxes, you'll swing for it. Swear you'll stop now, before it goes any further."` → **Henry:** *"If the guildmaster gets proof you're trapping foxes, you'll swing for it. Swear you'll stop now, before it goes any further."*
12. **Nicholas:** *"Sakra, fine! I'll stop. Tell the little coward his stew is safe."*
13. **Opening Greeting (Heinz):** *"Ay, have you made Nicholas the huntsman swear to stop trapping those bloody foxes? I can't rest easy till I know he's stopped."*
14. **Pick Choice:** `"I spoke to Nicholas. He swore he'll never bring fox meat to the butcher again."` → **Henry:** *"I spoke to Nicholas. He swore he'll never bring fox meat to the butcher again."*
15. **Heinz:** *"He swore it? God bless you, lad! At least that bastard won't be feeding anyone else his vermin. Here's a few groschen for your trouble."*
16. **Journal Entry:** *"I reasoned with Nicholas that the guild would hang him for selling foxes. He swore to stop, and I returned to Heinz and was paid."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Heinz the porter sent me. He knows about the fox…"` → `"If the guildmaster gets proof you're trapping fo…"` → `"I spoke to Nicholas. He swore he'll never bring …"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why does he trap foxes instead of deer?"` → `"I'll help you."` → `"Heinz the porter sent me. He knows about the fox…"` → `"If the guildmaster gets proof you're trapping fo…"` → `"You can swear to stop now, or I can beat you unt…"` → `"I spoke to Nicholas. He swore he'll never bring …"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why does he trap foxes instead of deer?"` → `"I'll help you."` → `"Heinz the porter sent me. He knows about the fox…"` → `"You can swear to stop now, or I can beat you unt…"` → `"I spoke to Nicholas. He swore he'll never bring …"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why does he trap foxes instead of deer?"` → `"I'll help you."` → `"Heinz the porter sent me. He knows about the fox…"` → `"What if I make it worth your while? Take this si…"` → `"I spoke to Nicholas. He swore he'll never bring …"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Nicholas the huntsman is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why does he trap foxes instead of deer?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 2d184a8965a4
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 2d184a8965a4 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 2d184a8965a4 --all-paths
```

