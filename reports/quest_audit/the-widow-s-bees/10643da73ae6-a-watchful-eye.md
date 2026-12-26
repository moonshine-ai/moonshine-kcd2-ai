# A Watchful Eye (`10643da73ae6`) — Score: **68.8 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Watchful Eye* (`the-widow-s-bees`) | **Kind**: `mind` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `4` (`12/18` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully adapts the historical source material concerning escheat and taxable beehives into the first link of a sequential chain. The core premise is grounded and Bozhena's resentment over the 'busybodies' feels authentic. However, executing a 3-count 'mind' objective via repeating the exact same conversational prompt ('Joseph of Rabstein sent me...') back-to-back is highly unnatural in gameplay. Joseph's dialogue also suffers from a few MMO-like hooks ('I'll tell you a secret') and anachronisms ('the watch' in a tiny village). Minor line polish will make this a strong opener.

**Player Experience:** The player is sent by a bureaucratic bailiff to check on a grieving housemaid, only to find her perfectly lucid but angry about honey thieves. The revelation flows logically back to the bailiff to kick off the next stage. The main friction point is the mechanical repetition of having to talk to Bozhena three times using the exact same dialogue prompt, which breaks the illusion of a natural conversation.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **21.7** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **68.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The narrative logic holds, but the mechanical structure of talking to an NPC three times sequentially using the exact same prompt to progress through three distinct states of a single conversation is extremely artificial. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Information is strictly gated. The minimal exposition path is logically sound, and Henry never anticipates information. The conversational stitching is only marred by the repetitive 'check' prompt. |
| **Voice & Journal Fluency** | **4 / 5** | Bozhena's voice is excellent (flat, weary, firm). The journals perfectly match Henry's tight, 1st-person past-tense style. Joseph's hook ('tell you a secret') sounds a bit too game-y. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent use of domestic agricultural stakes (skeps, honey, escheat). The reference to a formal town 'watch' in a tiny village like Maleshov is a slight period slip. |
| **Fun, Stakes & Agency** | **3 / 5** | A straightforward delivery/check-in quest. The intrigue regarding the honey thief provides a decent hook for the chain, but repeating the same dialogue option three times isn't engaging gameplay. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *A Watchful Eye*) | **`SYMPATHETIC`** | The mod adapts the source story by splitting the narrative across a chain to fit engine limits. Having the bailiff dispense the clue about William rather than Bozhena keeps the mechanical progression clean while maintaining the spirit and stakes of the original record. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | The quest accurately grounds its conflict in the realities of 15th-century estate administration, specifically the collection of escheat after a death and the taxation of valuable commodities like beeswax/honey, directly reflecting the Nové Hrady accounts. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `mind` (look in on the widow N times) with a staged conversation on one visit and an optional `beat` of the friend through the staged-brawl path. Hives are not an item and cannot be placed: they are spoken of, and the theft is a card. Nobody hurts a bee.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Nové Hrady castle accounts 1390–91 (#5597)** (*Direct Bohemian Archival Record*, 1390 · molendino): Repl and two companions are paid for spending four weeks guarding the bees at the mill of a woman whose son had been killed.
  - *Citation:* Šusta, Josef, Purkrabské účty panství Novohradského z let 1390-1391 (1909), p. 36 [Record #5597]. — [Primary Edition](https://www.rbmonline.cz/portal/book/185?lpage=36) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/185/36.jpg)
  - *Primary Excerpt (trans.):* "Item, Repl with two others when he was on guard in the mill of a certain woman, whose son was killed, on account of the bees they were on guard for four weeks including expenses 44 g; Friday after St. Lucy."
- **Nové Hrady castle accounts 1390–91 (#5594)** (*Direct Bohemian Archival Record*, 1390 · Třebeč (Trzebcze)): The estate receives a payment of three threescore groschen in escheat from a miller-woman whose son was killed.
  - *Citation:* Šusta, Josef, Purkrabské účty panství Novohradského z let 1390-1391 (1909), p. 30 [Record #5594]. — [Primary Edition](https://www.rbmonline.cz/portal/book/185?lpage=30) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/185/30.jpg)
  - *Primary Excerpt (trans.):* "Received from the miller-woman below the village of Trzebcze, whose son was killed, in escheat 3 threescore."
- **Nové Hrady castle accounts 1390–91 (#5602)** (*Direct Bohemian Archival Record*, 1390 · Český Krumlov, Horní Stropnice (Chrumpnaw, opido Strobnicz)): The burgrave travels to Český Krumlov to consult with the lord regarding murders in the town of Horní Stropnice and the murder of a miller.
  - *Citation:* Šusta, Josef, Purkrabské účty panství Novohradského z let 1390-1391 (1909), p. 41 [Record #5602]. — [Primary Edition](https://www.rbmonline.cz/portal/book/185?lpage=41) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/185/41.jpg)
  - *Primary Excerpt (trans.):* "Item on Saturday and Sunday and the second feria before St. Lucy, when he was in Krumlov around the lord for various causes and especially for the homicides in the town of Stropnice and for the homicide of the miller, he spent 10 g"
- **Nový Bydžov book of conscience (#6992)** (*Direct Bohemian Archival Record*, 1451 · Bohemia / Moravia): A man's sons are ordered to provide his widow with money and a cow of her choice, and his unmarried daughter with her trousseau, while acknowledging that his wife separately owns the household's bees.
  - *Citation:* Kapras, Jan, Kniha svědomí města Nového Bydžova z l. 1311-1470; s výsadami a akty o výkupu svobody (1907), p. 250 [Record #6992]. — [Primary Edition](https://www.rbmonline.cz/portal/book/677?lpage=250) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/677/316.jpg)
  - *Primary Excerpt (trans.):* "the aforesaid sons will be bound and must give from the aforesaid goods to the wife of the aforesaid Martin, commonly Bietcze, 8 sexagenas of groschen with one cow, which shall please her, and to the unmarried daughter, commonly Swatie, 6 sexagenas of grosc..."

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
            <h3>Nové Hrady castle accounts 1390–91 (#5597)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1390 · molendino</p>
          <p>Repl and two companions are paid for spending four weeks guarding the bees at the mill of a woman whose son had been killed.</p>
          <blockquote class="source-quote">&ldquo;Item, Repl with two others when he was on guard in the mill of a certain woman, whose son was killed, on account of the bees they were on guard for four weeks including expenses 44 g; Friday after St. Lucy.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Šusta, Josef, Purkrabské účty panství Novohradského z let 1390-1391 (1909), p. 36 [Record #5597].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/185?lpage=36" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/185/36.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Nové Hrady castle accounts 1390–91 (#5594)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1390 · Třebeč (Trzebcze)</p>
          <p>The estate receives a payment of three threescore groschen in escheat from a miller-woman whose son was killed.</p>
          <blockquote class="source-quote">&ldquo;Received from the miller-woman below the village of Trzebcze, whose son was killed, in escheat 3 threescore.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Šusta, Josef, Purkrabské účty panství Novohradského z let 1390-1391 (1909), p. 30 [Record #5594].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/185?lpage=30" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/185/30.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Nové Hrady castle accounts 1390–91 (#5602)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1390 · Český Krumlov, Horní Stropnice (Chrumpnaw, opido Strobnicz)</p>
          <p>The burgrave travels to Český Krumlov to consult with the lord regarding murders in the town of Horní Stropnice and the murder of a miller.</p>
          <blockquote class="source-quote">&ldquo;Item on Saturday and Sunday and the second feria before St. Lucy, when he was in Krumlov around the lord for various causes and especially for the homicides in the town of Stropnice and for the homicide of the miller, he spent 10 g&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Šusta, Josef, Purkrabské účty panství Novohradského z let 1390-1391 (1909), p. 41 [Record #5602].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/185?lpage=41" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/185/41.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Nový Bydžov book of conscience (#6992)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1451 · Bohemia / Moravia</p>
          <p>A man&#x27;s sons are ordered to provide his widow with money and a cow of her choice, and his unmarried daughter with her trousseau, while acknowledging that his wife separately owns the household&#x27;s bees.</p>
          <blockquote class="source-quote">&ldquo;the aforesaid sons will be bound and must give from the aforesaid goods to the wife of the aforesaid Martin, commonly Bietcze, 8 sexagenas of groschen with one cow, which shall please her, and to the unmarried daughter, commonly Swatie, 6 sexagenas of groschen (p. 415.) and th...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Kapras, Jan, Kniha svědomí města Nového Bydžova z l. 1311-1470; s výsadami a akty o výkupu svobody (1907), p. 250 [Record #6992].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/677?lpage=250" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/677/316.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L01** (narrative_sense) at `npc_quest_lines.check` (npc_quest_lines.check): Henry uses the exact same dialogue line ('Joseph of Rabstein sent me to see how you are.') three times in a row. If the player does all three checks consecutively without a delay, repeating himself verbatim to get 3 escalating replies from Bozhena breaks immersion entirely.
  - **Option 1:** Collapse the three interactions into a single conversation with standard branching where Henry uncovers the theft.
  - **Option 2:** Add a time-gating/cooldown requirement between the three checks so they occur on different days.
  - **Option 3:** Change the objective to a silent observation (`kind=travel`) so Henry doesn't actually speak to her until hand-in.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MINOR] L02** (voice_fluency) at `npc_quest_text.offer` (npc_quest_text.offer): Joseph's promise ('I'll tell you a secret about a certain hired hand') sounds like an MMO quest hook rather than how a medieval bailiff would speak.
  - *Proposed Rewrite:* "That housemaid Bozhena is half-mad with grief and drink, wandering around her beehives at night. Look in on her for me a few times to ensure she hasn't taken a fall. Bring me word, and I'll let you in on something I need a quiet man for."
- **[MINOR] L03** (bible_period) at `npc_quest_text.thanks` (npc_quest_text.thanks): Joseph says 'The watch saw him creeping'. Villages as small as Pschitoky and Malesov would not have a formal town 'watch' like Kuttenberg.
  - *Proposed Rewrite:* "So she's unharmed. Good. Now, about that hired hand William. One of the herdsmen saw him creeping around the farm by night."
- **[POLISH] L07** (voice_fluency) at `npc_quest_lines.log_abandoned` (npc_quest_lines.log_abandoned): The abandon log is a bit too flat and lacks Henry's characteristic 'shrug' or practical reasoning.
  - *Proposed Rewrite:* "I told Joseph of Rabstein I wouldn't be spying on his housemaid after all. Let him check on her himself."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up sequence has an empty string, causing the giver to remain silent before the choice menu.
  - *Proposed Rewrite:* "You there. You look like a man who knows how to keep his mouth shut and his eyes open."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback ('Is there anything I can help you with?') instead of reacting to the hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "Are you looking for someone to keep watch?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (npc_quest_lines.accept): `mind` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Uses a generic fallback ('I'll help you.') instead of a contextual response.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I can take a walk down to Maleshov for you."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Joseph of Rabstein"]) --> Offer["Offer (mind)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Bozhena"]
    Target -- "talk" --> TurnIn["Return to Joseph of Rabstein"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Marred by the 3x repetition of the 'check' line and generic opener/accepts. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Epistemically sound, but suffers from the same mechanical dialogue repetition. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Bailiff's reaction to the death is properly administrative and callous. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Works as intended, though the abandon log could use a bit more of Henry's voice. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Joseph of Rabstein | `kpri_bailiff` | Pritoky | `(2251.9, 1802.4, 126.4)` | `#player:SetWorldPos({x=2251.9, y=1802.4, z=126.4})` |
| **target** | Bozhena | `kmal_woman_14` | Malesov | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Joseph of Rabstein:** *"That housemaid Bozhena is half-mad with grief and drink, wandering around her beehives at night. Look in on her for me a few times to ensure she hasn't taken a fall. Do that, and I'll tell you a secret about a certain hired hand."*
3. **Pick Choice:** `"Why do you care so much?"` → **Henry:** *"Why do you care so much?"*
4. **Joseph of Rabstein:** *"Her son died recently. She keeps the only taxable beehives on the estate, and I can't have them neglected."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Joseph of Rabstein:** *"Good. She is down at Maleshov, just a short walk south-west from here, past the tavern."*
7. **HUD Objective:** `Look in on Bozhena.`
8. **Journal Entry:** *"The bailiff Joseph asked me to look in on Bozhena three times down at the farm in Malesov, because he fears she is sick with grief and drink."*
9. **Pick Choice:** `"Joseph of Rabstein sent me to see how you are."` → **Henry:** *"Joseph of Rabstein sent me to see how you are."*
10. **Bozhena:** *"Did he now? You can tell him I'm perfectly sober and need no busybodies around my yard."*
11. **Journal Entry:** *"I looked in on Bozhena at the farm, where she complained about busybodies in her yard and told me she needed no help."*
12. **Pick Choice:** `"Joseph of Rabstein sent me to see how you are."` → **Henry:** *"Joseph of Rabstein sent me to see how you are."*
13. **Bozhena:** *"You again. I'm fine, though someone is robbing my skeps by night and the bailiff does nothing."*
14. **Journal Entry:** *"I looked in on Bozhena again. She still resents the intrusion but mentioned someone has been taking her honey."*
15. **Pick Choice:** `"Joseph of Rabstein sent me to see how you are."` → **Henry:** *"Joseph of Rabstein sent me to see how you are."*
16. **Bozhena:** *"Still here? Go back and tell the bailiff my honey is still mine, no thanks to him."*
17. **Journal Entry:** *"I looked in on Bozhena a final time and can now return to the bailiff to tell him she is unharmed."*
18. **Opening Greeting (Joseph of Rabstein):** *"Have you been keeping a close watch on Bozhena like we agreed? I need to be certain she isn't wandering into trouble among those hives."*
19. **Pick Choice:** `"She's perfectly fine, just angry about her bees."` → **Henry:** *"She's perfectly fine, just angry about her bees."*
20. **Joseph of Rabstein:** *"So she's unharmed. Good. Now, about that hired hand William. The watch saw him creeping around the farm by night."*
21. **Joseph of Rabstein:** *"If William is creeping around her farm, he must be stealing her honey. I must know why, but I can't ask without risking a valuable worker fleeing. Go to Malesov and press him for the truth. There's a few groschen in it for you."*
22. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
23. **Joseph of Rabstein:** *"Thank God. From this door, head south-west past the tavern towards the Malesov farm. You'll find him in the meadow just north-west of the stables."*
24. **Journal Entry:** *"I went back to Joseph and told him Bozhena was well, and he gave me the secret he promised in return."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Joseph of Rabstein sent me to see how you are."` → `"Joseph of Rabstein sent me to see how you are."` → `"Joseph of Rabstein sent me to see how you are."` → `"She's perfectly fine, just angry about her bees."` → `"I'll help you."`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Bozhena is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why do you care so much?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 10643da73ae6
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 10643da73ae6 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 10643da73ae6 --all-paths
```

