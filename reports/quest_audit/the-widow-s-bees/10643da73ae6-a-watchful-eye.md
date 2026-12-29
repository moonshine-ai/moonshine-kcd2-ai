# A Watchful Eye (`10643da73ae6`) — Score: **42.5 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Watchful Eye* (`the-widow-s-bees`) | **Kind**: `mind` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `4` (`12/18` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The first half of 'A Watchful Eye' successfully adapts real Nové Hrady estate records (1390-91) regarding guarded bees and escheat into the KCD2 framework. While the core historical framing is sound, the generated script suffered an epistemic break: Bozhena fails to name the thief as required by the source story, leaving Henry to report she is just 'angry about bees', only for the Bailiff to magically produce the culprit's name. Additionally, there are severe prompt-leaks (cutoff text) embedded within the NPCs' `long_bio` fields, and Henry's repetitive prompt for visiting Bozhena breaks continuity on the first visit.

**Player Experience:** Players will notice an immediate awkwardness when Henry walks up to Bozhena for the first time and says 'I'm just looking in on you *again*'. The 'mind' task feels unearned when Henry mechanically completes three interactions without learning anything actionable, yet the quest immediately advances to an interrogation of William as if Henry *had* confirmed his guilt. Fixing the dialogue and logs tightly reconnects the player's actions to the narrative outcome.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **18.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **42.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | Henry is sent as a spy to confirm the theft, but Henry's journal and report fail to mention confirming the thief's identity. Joseph then mysteriously names William, creating a broken plot chain. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | William's name materializes in the hand-in dialogue out of thin air because Bozhena was never scripted to say it during Henry's checks. The player is handed the twist without earning it. |
| **Voice & Journal Fluency** | **3 / 5** | NPC dialogue is solid ('half-mad with grief and drink'), but Henry repeatedly repeating the exact phrase 'I'm just looking in on you again' is robotic and violates linear time on the first visit. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Strong utilization of estate administration concerns, escheat mechanics, and KCD2's specific brand of cynical bureaucracy. Minor spelling variance ('Malesov' vs 'Maleshov'). |
| **Fun, Stakes & Agency** | **3 / 5** | Spam-clicking a 'mind' task three times sequentially without moving is mechanically weak, but the underlying emotional stakes (a mother's grief over a son's friend stealing her only asset) elevate the premise. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *A Watchful Eye*) | **`PARTIAL_DRIFT`** | The script drops a crucial beat from the source block: 'On the second visit the widow says who is taking the honey'. The generated dialogue merely has her say 'someone' is robbing the skeps, breaking the cause-and-effect flow into the follow-up quest. (Restored via AUTO_FIX rewrites). |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Faithfully adopts the 'three threescore' groschen sum from the Třebeč escheat record (#5594), and successfully translates the 'guarded bees' record (#5597) into a plausible 1403 bureaucratic estate puzzle. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Both Joseph's and Bozhena's `long_bio` strings contain literal prompt-instruction artifacts and cutoff text mid-sentence. Routine schedules and physical appearances are appropriate for a bailiff and a housemaid.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Joseph of Rabstein (`kpri_bailiff`) | bailiff | armed (~752g): clothes: Quilted coat; headwear: Hunting cap, Wanderer's hood; weapons: Knight's axe (axe) | **`UPDATE_BIO`** | Prompt leakage ('... unassailable ... on Bozhena three times, hours apart, under the guise of minding her health...') in long_bio requires pruning. |
| **target** | Bozhena (`kmal_woman_14`) | wench *(routine: maidservant)* | villager_or_trade (~127g): clothes: Work dress; headwear: Simple bonnet | **`UPDATE_BIO`** | Prompt leakage ('... hidden under ... vain about her beeswax...') in long_bio requires pruning. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`8` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.check_reply_2` (P1.14): Bozhena only says 'someone' is robbing her, breaking the source story logic. She needs to name the thief so Joseph's later dialogue makes sense.
  - *Proposed Rewrite:* "You again. I'm fine, though that hired hand William is robbing my skeps by night, and the bailiff does nothing."
- **[MAJOR] L02** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.report` (P1.20): Henry reports that she's 'fine, just angry about her bees', completely failing to report the theft he was sent to confirm.
  - *Proposed Rewrite:* "She's unharmed, but she said the hired hand William is stealing her honey by night."
- **[MAJOR] L03** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_text.thanks` (P1.21): Joseph introduces William's name entirely unprompted. It must be reframed as a response to Henry providing the proof.
  - *Proposed Rewrite:* "William? I had my suspicions. The watch saw him creeping around the farm, but I needed proof. Good. That's why I sent you."
- **[MAJOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_check_2` (P1.15): Journal log must update to reflect Henry learning William's name.
  - *Proposed Rewrite:* "I looked in on Bozhena again. She still resents the intrusion but told me the hired hand William has been taking her honey."
- **[MAJOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kpri_bailiff].long_bio` (N/A): Prompt instruction text leaked visibly into Joseph's long_bio: '... unassailable ... on Bozhena three times, hours apart, under the guise...'
  - *Proposed Bio Update:* "Joseph of Rabstein wakes at first light in the draughty stone keep of Pritoky fortress. Before the sun clears the horizon, he is already seated at his oak writing desk, inspecting the ledgers by the light of a single tallow candle. His mornings are consumed by ink and parchment, verifying the tithes and rents owed by the souls under the fortress's direct administration. At midday, he mounts his horse and rides out to the lesser holdings, particularly Richard's farm at Malesov, inspecting fences, livestock, and crop yields. He taps his belt rhythmically with his forefinger as he counts the sheaves, a constant nervous habit. By dusk, he returns to the fortress to eat a sparse, hurried meal in the hall. He sleeps alone in a narrow chamber near the estate's iron-bound strongbox, keeping the heavy iron key on a thong around his neck. His deepest fear is the coming levy. With the King seized and the Hungarian troops marauding the countryside, Joseph knows a muster roll is imminent. He believes that if his estate ledgers show perfect order and unassailable accounts, the lord will keep him stationed safely at the fortress. He suspects someone is stealing Bozhena's taxable honey and wants to root out the thief, but hides his cowardice to investigate directly behind his bureaucratic authority."
- **[MAJOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kmal_woman_14].long_bio` (N/A): Prompt instruction text leaked visibly into Bozhena's long_bio: '... hidden under ... vain about her beeswax...'
  - *Proposed Bio Update:* "Bozhena wakes before the sun touches the yard of Malesov cp. 3. She rises from a narrow pallet in the kitchen corner, pulling a shawl tight over her shoulders. Her first task is always the hearth, striking flint to get the fire catching for Richard's morning porridge. By the time the other hands stir, she is already out behind the orchard, checking the woven straw skeps where her bees are kept. At midday, she serves the men their bread and pottage, setting bowls down with a heavy, flat deliberation. She spends the afternoon mending tunics or scouring pots with sand, staring straight through the scullery wall. At dusk, she returns to the hives to make sure they are undisturbed, before laying her head back on the same hard pallet. Her late husband Stephen built those skeps ten winters ago, right before he was laid in the Malesov churchyard. Since then, Bozhena's entire world was her late son Maurice. The boy grew up on Richard's farm, becoming a field hand with a loud laugh and a jar of pennies hidden under the floorboards before he was killed. She is vain about her beeswax, proud that it burns cleaner than the tallow in the village. She is terrified that the passage of time will blur her memory of Maurice's face. And she will never admit that his death was a senseless, drunken accident; in her heart, she needs it to be a cold and deliberate murder, because a mere accident is too small a thing to take her boy away."
- **[MINOR] L07** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.check` (P1.10): Henry says 'I'm just looking in on you again' on the very first visit, breaking continuity. The prompt is also repeated three times identically.
  - *Proposed Rewrite:* "The bailiff asked me to make sure you're alright."
- **[POLISH] L08** (bible_period) `[fix:QUEST_TEXT]` at `npc_quest_text.log_started` (P1.09): Uses 'Malesov' instead of the KCD2 exonym standard 'Maleshov' used in the dialogue.
  - *Proposed Rewrite:* "The bailiff Joseph asked me to look in on Bozhena three times down at the farm in Maleshov, because he fears she is sick with grief and drink."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Epistemic leap between Bozhena keeping the thief anonymous and Joseph knowing exactly who it was. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same epistemic leap as canonical_full. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Bailiff's gallows annoyance at the paperwork a death causes perfectly hits the KCD2 tonal mark. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Resolves cleanly with dry disappointment. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Joseph of Rabstein | `kpri_bailiff` | Pritoky | `(2251.9, 1802.4, 126.4)` | `#player:SetWorldPos({x=2251.9, y=1802.4, z=126.4})` |
| **target** | Bozhena | `kmal_woman_14` | Malesov | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Joseph of Rabstein):** *"You there! I need a stranger's eyes on a delicate matter at the Maleshov farm."*
2. **Pick Choice:** `"What kind of delicate matter?"` → **Henry:** *"What kind of delicate matter?"*
3. **Joseph of Rabstein:** *"That housemaid Bozhena is half-mad with grief and drink, wandering around her beehives at night. Look in on her for me a few times to ensure she hasn't taken a fall. Do that, and I'll tell you a secret about a certain hired hand."*
4. **Pick Choice:** `"Why do you care so much?"` → **Henry:** *"Why do you care so much?"*
5. **Joseph of Rabstein:** *"Her son died recently. She keeps the only taxable beehives on the estate, and I can't have them neglected."*
6. **Pick Choice:** `"Alright, I'll keep an eye on her for you."` → **Henry:** *"Alright, I'll keep an eye on her for you."*
7. **Joseph of Rabstein:** *"Good. She is down at Maleshov, just a short walk south-west from here, past the tavern."*
8. **HUD Objective:** `Look in on Bozhena.`
9. **Journal Entry:** *"The bailiff Joseph asked me to look in on Bozhena three times down at the farm in Malesov, because he fears she is sick with grief and drink."*
10. **Pick Choice:** `"I'm just looking in on you again, for the bailiff."` → **Henry:** *"I'm just looking in on you again, for the bailiff."*
11. **Bozhena:** *"Did he now? You can tell him I'm perfectly sober and need no busybodies around my yard."*
12. **Journal Entry:** *"I looked in on Bozhena at the farm, where she complained about busybodies in her yard and told me she needed no help."*
13. **Pick Choice:** `"I'm just looking in on you again, for the bailiff."` → **Henry:** *"I'm just looking in on you again, for the bailiff."*
14. **Bozhena:** *"You again. I'm fine, though someone is robbing my skeps by night and the bailiff does nothing."*
15. **Journal Entry:** *"I looked in on Bozhena again. She still resents the intrusion but mentioned someone has been taking her honey."*
16. **Pick Choice:** `"I'm just looking in on you again, for the bailiff."` → **Henry:** *"I'm just looking in on you again, for the bailiff."*
17. **Bozhena:** *"Still here? Go back and tell the bailiff my honey is still mine, no thanks to him."*
18. **Journal Entry:** *"I looked in on Bozhena a final time and can now return to the bailiff to tell him she is unharmed."*
19. **Opening Greeting (Joseph of Rabstein):** *"Have you been keeping a close watch on Bozhena like we agreed? I need to be certain she isn't wandering into trouble among those hives."*
20. **Pick Choice:** `"She's perfectly fine, just angry about her bees."` → **Henry:** *"She's perfectly fine, just angry about her bees."*
21. **Joseph of Rabstein:** *"So she's unharmed. Good. Now, about that hired hand William. The watch saw him creeping around the farm by night."*
22. **Joseph of Rabstein:** *"If William is creeping around her farm, he must be stealing her honey. I must know why, but I can't ask without risking a valuable worker fleeing. Go to Malesov and press him for the truth. There's a few groschen in it for you."*
23. **Pick Choice:** `"I'll go down to the farm and talk to him."` → **Henry:** *"I'll go down to the farm and talk to him."*
24. **Joseph of Rabstein:** *"Thank God. From this door, head south-west past the tavern towards the Malesov farm. You'll find him in the meadow just north-west of the stables."*
25. **Journal Entry:** *"I went back to Joseph and told him Bozhena was well, and he gave me the secret he promised in return."*
26. **HUD Objective:** `[Chained Follow-Up Quest `0305400cfec7` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"What kind of delicate matter?"` → `"Alright, I'll keep an eye on her for you."` → `"I'm just looking in on you again, for the bailif…"` → `"I'm just looking in on you again, for the bailif…"` → `"I'm just looking in on you again, for the bailif…"` → `"She's perfectly fine, just angry about her bees."` → `"I'll go down to the farm and talk to him."`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"What kind of delicate matter?"` → `"Alright, I'll keep an eye on her for you."` → `"Bozhena is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"What kind of delicate matter?"` → `"Why do you care so much?"` → `"Alright, I'll keep an eye on her for you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 10643da73ae6
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 10643da73ae6 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 10643da73ae6 --all-paths
```

