# A Pattern of Spite (`3888b7f1c905`) — Score: **39.9 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Pattern of Spite* (`four-groschen-a-week`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `7` (`14/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully adapts a real 1461 Prague guild dispute into a believable Kuttenberg errand. However, a critical mechanical mismatch in the 'threaten' fallback path rewards the player for a failed intimidation check, acting as a blocker. Furthermore, the quest hides its best moral ambiguity (the master's counter-argument about the ruined saddle-tree) behind a persuasion failure state, and the dispute-broker path suffers from looping robotic dialogue.

**Player Experience:** Players will appreciate the grounded, petty nature of the guild rivalry. If they successfully persuade the target, the interaction is brief but functional. If they fail the persuasion and attempt to threaten, the target will angrily reject the threat—yet the game will bizarrely behave as if the threat succeeded, awkwardly handing over the items. Players attempting to mediate the dispute will also notice Henry and Thomas repeating their initial greetings verbatim before discussing the elder's apology.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **9.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.3** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **39.9** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | Severely impacted by a logic flaw where failing the threaten check still triggers the item-handed state, creating a broken plot sequence. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | No unearned knowledge, but poor conversational stitching on the broker path forces Henry and Thomas to repeat their initial dialogue verbatim. |
| **Voice & Journal Fluency** | **4 / 5** | NPC voices are appropriately wry and stubborn. Henry's terminal journal logs read like mid-quest updates, requiring polish. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent use of 1403 Bohemia's guild economics, pillory landmarks, and petty civic grudges without touching high politics. |
| **Fun, Stakes & Agency** | **3 / 5** | The 'hear all sides' pillar is undercut because Thomas's excellent justification for withholding the wages (the ruined wood and drinking) is only visible if the player fails their persuasion check. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *A Pattern of Spite*) | **`SYMPATHETIC`** | Condenses the extensive source story (where the master offered a fustian jacket instead of coin) into a streamlined 'retrieve' quest by having Henry collect the coin and a physical purse. The core dynamic of the embarrassed elder and the spiteful, counter-accusing master remains intact. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Appropriately uses terms like 'half a threescore' (kopa), 'pattern purse', 'saddle-tree', and accurate guild wage limits. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `retrieve` of money from the master through the holder menu, with the elder as giver and the journeyman as a third soul who reacts to which ending Henry brings. The jacket branch hands a hood- or tunic-class item to the journeyman instead of coin. Guild meetings happen offscreen.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Prague painters' guild book (#5575)** (*Direct Bohemian Archival Record*, 1461 · Bohemia / Moravia): A journeyman named Urban sued his master, Lame Nicholas, for unpaid wages after working for him for sixteen weeks. Because Nicholas refused to face the guild and the case went to his lords, Urban lost half of what he was owed, receiving only half a kopa of groschen instead of the standard four groschen a week.
  - *Citation:* Patera, Adolf; Tadra, Ferdinand, Das Buch der Prager Malerzeche (Kniha bratrstva malířského v Praze) 1348-1527 ; vollständiger Text nebst einem kritischen Commentar (1878), p. 80 [Record #5575]. — [Primary Edition](https://www.rbmonline.cz/portal/book/669?lpage=80) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/669/81.jpg)
  - *Primary Excerpt (trans.):* "to Urban his journeyman, who worked for him for 16 weeks, he did [it] such that Urban, wanting his wages from Nicholas, could not have them in any way other than he had to sue him before his lords, and he did not want to stand before us about it in the guil..."
- **Prague painters' guild book (#5559)** (*Direct Bohemian Archival Record*, 1452 · Staré Město pražské): Brožek, a painter and burgher, confesses to hiring an apprentice and paying him extra, against the rules of the masters, for which he was previously punished and had promised to stop but ignored his promise. As a result, the masters shut down his trade.
  - *Citation:* Patera, Adolf; Tadra, Ferdinand, Das Buch der Prager Malerzeche (Kniha bratrstva malířského v Praze) 1348-1527 ; vollständiger Text nebst einem kritischen Commentar (1878), p. 73 [Record #5559]. — [Primary Edition](https://www.rbmonline.cz/portal/book/669?lpage=73) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/669/74.jpg)
  - *Primary Excerpt (trans.):* "I Brožek the painter, burgher of the Old Town of Prague, not of compulsion but voluntarily confess by this record before every living man, that my masters laid worthy faults on me, for which they had also closed my trade. And these are the faults: First, th..."
- **Prague painters' guild book (#5567)** (*Direct Bohemian Archival Record*, 1445 · Bohemia / Moravia): Master Ssycha agrees to provide Johannes, son of master Sczepanko, with a white fustian jacket, shoes, and drink-money in exchange for one year of service and training in the painter's art.
  - *Citation:* Patera, Adolf; Tadra, Ferdinand, Das Buch der Prager Malerzeche (Kniha bratrstva malířského v Praze) 1348-1527 ; vollständiger Text nebst einem kritischen Commentar (1878), p. 72 [Record #5567]. — [Primary Edition](https://www.rbmonline.cz/portal/book/669?lpage=72) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/669/73.jpg)
  - *Primary Excerpt (trans.):* "master Ssycha is bound to buy for the aforesaid Johannes son of Sczepanko a jacket of white fustian, and for a whole year to entirely provide the footwear and also drink-money which pertain to him. And the above mentioned Johannes is bound to serve him for..."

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
            <h3>Prague painters&#x27; guild book (#5575)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1461 · Bohemia / Moravia</p>
          <p>A journeyman named Urban sued his master, Lame Nicholas, for unpaid wages after working for him for sixteen weeks. Because Nicholas refused to face the guild and the case went to his lords, Urban lost half of what he was owed, receiving only half a kopa of groschen instead of the standard four groschen a week.</p>
          <blockquote class="source-quote">&ldquo;to Urban his journeyman, who worked for him for 16 weeks, he did [it] such that Urban, wanting his wages from Nicholas, could not have them in any way other than he had to sue him before his lords, and he did not want to stand before us about it in the guild. And so through th...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Patera, Adolf; Tadra, Ferdinand, Das Buch der Prager Malerzeche (Kniha bratrstva malířského v Praze) 1348-1527 ; vollständiger Text nebst einem kritischen Commentar (1878), p. 80 [Record #5575].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/669?lpage=80" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/669/81.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Prague painters&#x27; guild book (#5559)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1452 · Staré Město pražské</p>
          <p>Brožek, a painter and burgher, confesses to hiring an apprentice and paying him extra, against the rules of the masters, for which he was previously punished and had promised to stop but ignored his promise. As a result, the masters shut down his trade.</p>
          <blockquote class="source-quote">&ldquo;I Brožek the painter, burgher of the Old Town of Prague, not of compulsion but voluntarily confess by this record before every living man, that my masters laid worthy faults on me, for which they had also closed my trade. And these are the faults: First, that I hired a youth o...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Patera, Adolf; Tadra, Ferdinand, Das Buch der Prager Malerzeche (Kniha bratrstva malířského v Praze) 1348-1527 ; vollständiger Text nebst einem kritischen Commentar (1878), p. 73 [Record #5559].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/669?lpage=73" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/669/74.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Prague painters&#x27; guild book (#5567)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1445 · Bohemia / Moravia</p>
          <p>Master Ssycha agrees to provide Johannes, son of master Sczepanko, with a white fustian jacket, shoes, and drink-money in exchange for one year of service and training in the painter&#x27;s art.</p>
          <blockquote class="source-quote">&ldquo;master Ssycha is bound to buy for the aforesaid Johannes son of Sczepanko a jacket of white fustian, and for a whole year to entirely provide the footwear and also drink-money which pertain to him. And the above mentioned Johannes is bound to serve him for one whole year&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Patera, Adolf; Tadra, Ferdinand, Das Buch der Prager Malerzeche (Kniha bratrstva malířského v Praze) 1348-1527 ; vollständiger Text nebst einem kritischen Commentar (1878), p. 72 [Record #5567].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/669?lpage=72" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/669/73.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`3` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.threaten_no` (P3.14 - P3.15): If the player fails the threaten check, Thomas tells Henry to 'Get out before I call the watch!' yet the quest immediately progresses to log_handed and Henry magically obtains the purse and coin. A failed intimidation check should not reward the item.
  - **Option 1:** Branch the 'threaten_no' node to a genuine failure state (e.g., locking out the dialogue and forcing the player to steal or pay).
  - **Option 2:** Rewrite 'threaten_no' dialogue to represent a grudging success where Thomas is cowed but angry, aligning with the mechanical item delivery.
- **[MAJOR] L02** (voice_fluency) at `npc_quest_lines.brokered` (P6.16 - P6.17): When returning to Thomas on the broker path, Henry and Thomas repeat their exact introductory open and refuse lines before Henry delivers the elder's apology, destroying conversational immersion.
  - **Option 1:** Add a direct entry node for the brokered return so Henry can say 'I spoke to the elder...' without passing through the initial open loop.
  - **Option 2:** If the engine requires passing through the root, swap the open line to conditional logic so Thomas says 'Back again? Did he admit it?' when the broker flag is active.
- **[MAJOR] L03** (engagement) at `npc_quest_lines.refuse` (P1.11 - P1.12 vs P3.12): The entire moral tension of the source story—Thomas claiming the journeyman ruined a saddle-tree and drank his time away—is hidden behind the 'persuade_no' line. A player who successfully persuades Thomas never hears his side of the story.
  - **Option 1:** Move Thomas's counter-argument about the ruined wood into his initial 'refuse' line so the player hears both sides before making a choice.
  - **Option 2:** Add an optional 'more' question on Thomas's root dialogue allowing Henry to ask 'Why won't you pay him?' to hear the justification.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] M03** (narrative_sense) at `npc_quest_lines.log_completed_persuaded` (Terminal Logs): Terminal `log_completed_persuaded` journal log reads like a mid-quest `Updated` log (tells the player they still need to return/hand in after the quest already closed!). — The terminal log reads like a mid-quest 'Updated' log, telling the player they still need to return the purse after the quest has already concluded.
  - *Current:* "I managed to talk Thomas Cooper into handing over the purse and the wages for the journeyman. Now I just need to return them."
  - *Proposed Rewrite:* "I managed to talk Thomas Cooper into handing over the purse and the wages for the journeyman, and returned them to Heinz Fair."
- **[MAJOR] M04** (narrative_sense) at `npc_quest_lines.log_completed_threatened` (Terminal Logs): Terminal `log_completed_threatened` journal log reads like a mid-quest `Updated` log (tells the player they still need to return/hand in after the quest already closed!). — The terminal log reads like a mid-quest 'Updated' log, telling the player they still need to return the purse after the quest has already concluded.
  - *Current:* "I threatened to beat Thomas Cooper if he didn't hand over the purse and the coin. Now I need to take them back to the elder."
  - *Proposed Rewrite:* "I threatened to beat Thomas Cooper if he didn't hand over the purse and the coin, and brought them back to the elder."
- **[MINOR] L06** (narrative_sense) at `npc_quest_lines.pay` (P5.11): Henry's bribe line 'give you some silver... if you let the purse and the coin go' is functionally fine, but could be clearer that he is paying a convenience bribe rather than settling the debt.
  - *Proposed Rewrite:* "Take a few groschen for yourself, and let the purse and the boy's coin go. It's not worth the headache."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (Walk-up Event): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up greet_offer sequence is empty, leaving the giver silent before opening the menu.
  - *Proposed Rewrite:* "You look like a lad who knows how to handle stubborn fools. Are you looking for work?"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (Opening Hook): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the generic fallback opener instead of reacting to the giver's hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're out of patience with someone. What kind of work is it?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Heinz Fair"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Thomas Cooper"]
    Target -- "persuade" --> TurnIn["Return to Heinz Fair"]
    Target -- "threaten" --> TurnIn["Return to Heinz Fair"]
    Target -- "pay" --> TurnIn["Return to Heinz Fair"]
    Target -- "broker" --> Apology["Heinz Fair: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Terminal log behaves like an update; moral ambiguity is hidden from successful players. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Works as intended. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Thomas rejects the threat, but Henry magically receives the purse and the journal marks the retrieval as successful. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Works as intended. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Henry paying the master to release the boy's wages is functional but the dialogue could clarify it's a separate bribe. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Looping root dialogue before delivering the brokered message. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Heinz Fair | `kkut_man_384` | Kuttenberg | `(2920.7, 849.9, 65.2)` | `#player:SetWorldPos({x=2920.7, y=849.9, z=65.2})` |
| **target** | Thomas Cooper | `kkut_man_351` | Kuttenberg | `(3202.5, 673.6, 51.1)` | `#player:SetWorldPos({x=3202.5, y=673.6, z=51.1})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Heinz Fair:** *"Thomas Cooper owes a crippled journeyman his winter wages. He barricades his shop and holds onto the red leather pattern purse I lent him, mocking my authority. Get them back, and you'll have my thanks and answers to whatever you ask."*
3. **Pick Choice:** `"What does this pattern purse look like?"` → **Henry:** *"What does this pattern purse look like?"*
4. **Heinz Fair:** *"It has my father's stamp pressed into the leather. A man who holds onto another master's pattern is spitting in the eye of the whole fellowship."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Heinz Fair:** *"Good. You'll find Thomas by day in the marketplace, right by the pillory. It's only a short walk to the east from this door."*
7. **HUD Objective:** `Collect the purse and coin from Thomas Cooper.`
8. **Journal Entry:** *"The saddler Heinz Fair sent me to collect a pattern purse and a journeyman's wages from Thomas Cooper. I should find him at his shop."*
9. **Pick Choice:** `"Heinz Fair sent me for his pattern purse and the journeyman's wages."` → **Henry:** *"Heinz Fair sent me for his pattern purse and the journeyman's wages."*
10. **Thomas Cooper:** *"I'm not giving that pompous old fool anything until he admits he's only squeezing me because I took that garrison contract out from under him."*
11. **Pick Choice:** `"The guild already ruled you owe the boy his wages. Give me the purse and the coin."` → **Henry:** *"The guild already ruled you owe the boy his wages. Give me the purse and the coin."*
12. **Thomas Cooper:** *"Fine, take the blasted purse and the coin. I have better things to do than argue with the elder's lackeys."*
13. **Journal Entry:** *"I have the purse from Thomas Cooper. I should take it back to Heinz Fair."*
14. **Opening Greeting (Heinz Fair):** *"Has Thomas Cooper handed over my pattern purse and the boy's wages yet? That barricaded shop of his is a stain on the guild's honour!"*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Heinz Fair:** *"You've done the guild a service, lad. I don't have coin to spare, but you have my thanks. Whatever you want to know, you've only to ask me."*
17. **Journal Entry:** *"I managed to talk Thomas Cooper into handing over the purse and the wages for the journeyman. Now I just need to return them."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Heinz Fair sent me for his pattern purse and the…"` → `"The guild already ruled you owe the boy his wage…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"What does this pattern purse look like?"` → `"I'll help you."` → `"Heinz Fair sent me for his pattern purse and the…"` → `"The guild already ruled you owe the boy his wage…"` → `"Hand over the purse and the boy's coin before I …"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"What does this pattern purse look like?"` → `"I'll help you."` → `"Heinz Fair sent me for his pattern purse and the…"` → `"Hand over the purse and the boy's coin before I …"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"What does this pattern purse look like?"` → `"I'll help you."` → `"Heinz Fair sent me for his pattern purse and the…"` → `"I'll give you some silver for your trouble if yo…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"What does this pattern purse look like?"` → `"I'll help you."` → `"Heinz Fair sent me for his pattern purse and the…"` → `"I'll tell the elder what you said about the garr…"` → `"Thomas won't pay unless you admit you're squeezi…"` → `"Heinz Fair sent me for his pattern purse and the…"` → `"The elder admits he's still angry about the garr…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"What does this pattern purse look like?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 3888b7f1c905
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 3888b7f1c905 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 3888b7f1c905 --all-paths
```

