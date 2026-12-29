# Bad Company (`61b064e872ee`) — Score: **66.2 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bad Company* (`prodigal-son`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `9` (`15/25` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest 'Bad Company' is a compelling, grounded adaptation of its source story, featuring real human stakes (a mother's desperate search for her son) and a well-executed cover-up by his accomplices. The narrative flow is generally strong, but it suffers from a significant engine-routine clash for the target NPC and a few severe epistemic leaks (ungated bio topics spoiling the quest, and a 'giver_lied' path where Henry magically quotes the target's exact alibi).

**Player Experience:** Players will enjoy the conspiratorial hook and the believable tavern-crime premise. However, observant players might notice Menhard milling flour instead of loading carts as his bio claims, or stumble upon quest spoilers if they chat with the NPCs before the quest activates.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **66.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong core narrative with logical twists. Minor mismatches exist between the slate reward text and the mechanical reward, and between the 'lied' journal log and the actual dialogue. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Suffers from a major epistemic leak on the 'giver_lied' path, where Henry magically guesses Menhard's exact 'Prague' cover story without speaking to him. Pre-quest ungated topics also break epistemic boundaries. |
| **Voice & Journal Fluency** | **4 / 5** | Dialogue is natural and class-appropriate. The giver-dead log is appropriately dry and sardonic. Some exposition in the offer is slightly dense but acceptable. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Good use of local geography and 1403 elements. Fails slightly on technical offscreen limits due to the target's physical routine clashing with his spoken routine. |
| **Fun, Stakes & Agency** | **4 / 5** | The mother's genuine distress provides excellent stakes, and the intimidation/bribery mechanics work well with the shady target. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Bad Company*) | **`SYMPATHETIC`** | Faithfully adapts the core premise of the 'Bad Company' source story. The mother's fear, the son's bad tavern crowd, the hanged accomplice, and the flight to a village (Bylany) are all perfectly preserved. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Accurately reflects the atmosphere of the 'Podkoní a žák' satire regarding dissolute student tavern life, and appropriately incorporates the 1403 Lent execution as backstory. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Old Czech Verse Satire Podkoní a žák ('The Groom and the Student', c. 1400) & Luke 15:11–32** (*Primary Period Work / Event*, c. 1380–1400 · Kingdom of Bohemia): Contemporary Bohemian tavern satire about a wayward student squandering his youth in inns and bathhouses, paired with the medieval custom of penitential pilgrimage to wayside shrines after bloodshed.
  - *Citation:* Staročeské satiry Hradeckého rukopisu a Smilovy školy, ed. Josef Hrabák (Prague, 1962), pp. 113–129; Oxford Medieval Czech Literature overview. — [Primary Edition](https://czech.mml.ox.ac.uk/podkoni-zak)
- **Old Czech satires (Hradec ms.) (#7175)** (*14th-c. Bohemian Archival Parallel*, c. 1340–1400 · Bohemia / Moravia): Old Czech *Podkoní a žák* (Hradec Manuscript, c. 1380–1400, p. 122) portraying destitute or dissolute Prague/Bohemian students drinking in taverns. (Archival summary: In the tavern quarrel, the student boasts that when peasant women see him coming, they fall to their knees to kiss his holy pictures and gladly run to their baskets to fetch him eggs.)
  - *Citation:* Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 122 [Record #7175]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=122) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1409/126.jpg)
  - *Primary Excerpt (trans.):* "As soon as the peasant women catch sight of me, / they immediately jump towards me; / they are not lazy about it, / they fall on their knees, / they kiss my pictures / and promise to gift me, / beating their breasts exceedingly, / asking what I might deign..."
- **Old Czech satires (Hradec ms.) (#7189)** (*14th-c. Bohemian Archival Parallel*, c. 1340–1400 · Bohemia / Moravia): Old Czech *Podkoní a žák* (p. 128) on student tavern life erupting into violence. (Archival summary: The verbal argument erupts into a violent tavern brawl, with the groom and student grabbing each other by the hair, twisting heads, and exchanging loud slaps around the ears.)
  - *Citation:* Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 128 [Record #7189]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=128) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1409/132.jpg)
  - *Primary Excerpt (trans.):* "Saying this, he raised his hand at him and the student grabbed him to himself by the hair (top), and hit him in the head. Thus one tore into the other by the hair so mercilessly, one twisting the other's head. On top of that dry slaps clap around the ears."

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
            <h3>Old Czech Verse Satire Podkoní a žák (&#x27;The Groom and the Student&#x27;, c. 1400) &amp; Luke 15:11–32</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">c. 1380–1400 · Kingdom of Bohemia</p>
          <p>Contemporary Bohemian tavern satire about a wayward student squandering his youth in inns and bathhouses, paired with the medieval custom of penitential pilgrimage to wayside shrines after bloodshed.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Staročeské satiry Hradeckého rukopisu a Smilovy školy, ed. Josef Hrabák (Prague, 1962), pp. 113–129; Oxford Medieval Czech Literature overview.</span>
            <span class="source-links"><a href="https://czech.mml.ox.ac.uk/podkoni-zak" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech satires (Hradec ms.) (#7175)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1340–1400 · Bohemia / Moravia</p>
          <p>Old Czech *Podkoní a žák* (Hradec Manuscript, c. 1380–1400, p. 122) portraying destitute or dissolute Prague/Bohemian students drinking in taverns. (Archival summary: In the tavern quarrel, the student boasts that when peasant women see him coming, they fall to their knees to kiss his holy pictures and gladly run to their baskets to fetch him eggs.)</p>
          <blockquote class="source-quote">&ldquo;As soon as the peasant women catch sight of me, / they immediately jump towards me; / they are not lazy about it, / they fall on their knees, / they kiss my pictures / and promise to gift me, / beating their breasts exceedingly, / asking what I might deign to want of them. / I...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 122 [Record #7175].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=122" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1409/126.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech satires (Hradec ms.) (#7189)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1340–1400 · Bohemia / Moravia</p>
          <p>Old Czech *Podkoní a žák* (p. 128) on student tavern life erupting into violence. (Archival summary: The verbal argument erupts into a violent tavern brawl, with the groom and student grabbing each other by the hair, twisting heads, and exchanging loud slaps around the ears.)</p>
          <blockquote class="source-quote">&ldquo;Saying this, he raised his hand at him and the student grabbed him to himself by the hair (top), and hit him in the head. Thus one tore into the other by the hair so mercilessly, one twisting the other&#x27;s head. On top of that dry slaps clap around the ears.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 128 [Record #7189].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=128" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1409/132.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Menhard's KCD2 engine routine ('miller's man' performing 'milling') contradicts both his written persona as a cart-loader in the square and Isabel's dialogue placing him at the smithy. Additionally, both characters possess ungated knowledge topics that spoil the quest premise and twists before the quest is triggered.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Isabel (`kkut_woman_263`) | housekeeper | villager_or_trade (~127g): clothes: Festive dress; headwear: Simple bonnet | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |
| **target** | Menhard (`kkut_additive_man_61`) | varlet *(routine: miller's man)* | labourer (~218g): headwear: Felt hat; weapons: Club (mace) | **`RECAST_NPC`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`8` issues)

- **[MAJOR] L01** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_additive_man_61]` (Cast Bios): Menhard's engine body has a `routine_trade=miller's man` (routine: milling), which directly contradicts his bio persona as a cart-loader hanging around the square, and Isabel's dialogue placing him 'by the smithy'.
  - *Recast / Bio Action:* "Recast target to kkut_man_27 (John, varlet) or kkut_man_42 (Benjamin, varlet) to avoid the miller's man routine clash with his cart-loading persona."
- **[MAJOR] L02** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.lie` (P6.11): Henry magically guesses the exact same cover story Menhard uses ('went to Prague to study at the university') without ever having spoken to Menhard.
  - *Proposed Rewrite:* "I couldn't find Menhard, but I asked around the taverns. People say he packed his bags and went to Prague to study."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_woman_263:menhard_inquiry].after_quest` (Cast Bios): This topic leaks the exact quest premise ('I need someone to question Menhard...') before the quest even begins.
  - *Proposed Bio Update:* ""61b064e872ee""
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_61:isabel_inquiry].after_quest` (Cast Bios): This topic gives away Menhard's specific lie about Andreas going to Prague before the quest begins, breaking the flow if Henry asks him early.
  - *Proposed Bio Update:* ""61b064e872ee""
- **[MINOR] L05** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.agreed` (P1.07): Isabel tells Henry that Menhard loiters 'by the smithy', which clashes with his cart-loading bio and his engine routine. A more generic direction is safer for a recast varlet.
  - *Proposed Rewrite:* "Oh, praise the saints. You'll usually find Menhard loitering around the square or the taverns, looking for cart work."
- **[MINOR] L06** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.log_started` (P1.09): Matches the specific 'by the smithy' location which is being changed in `agreed`.
  - *Proposed Rewrite:* "Isabel wants me to find Menhard the hired hand and ask what happened to her son Andreas. She is too afraid of her husband to do it herself."
- **[MINOR] L07** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.log_completed_lied` (P6.13): The log claims Isabel 'promised to tell me whatever I ask her', but in `lie_reply` she explicitly just pays the twenty groschen.
  - *Proposed Rewrite:* "I told Isabel the lie about Andreas going to Prague to study, and she paid me the twenty groschen she promised."
- **[MINOR] L08** (reward_world) `[fix:QUEST_TEXT]` at `npc_quest_text.slate_reward_text` (Quest Description & Giver-Dead Journal): The slate reward text says 'her word that Henry will have what help she can give', but the mechanics and dialogue award 20 groschen.
  - *Proposed Rewrite:* "twenty groschen from her hidden savings"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Isabel"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Menhard"]
    Target -- "persuade" --> TurnIn["Return to Isabel"]
    Target -- "threaten" --> TurnIn["Return to Isabel"]
    Target -- "pay" --> TurnIn["Return to Isabel"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows logically and resolves the mystery cleanly. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Skipping the 'more' question does not break Henry's understanding of the situation. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Clean transition from a failed persuasion attempt to a threat. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threat works appropriately. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Bribe mechanics align with the dialogue. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Henry guesses the exact same 'Prague' lie that Menhard uses, creating an epistemic leak. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Isabel's angry reaction to Henry withholding the truth is perfectly characterized. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Handles the target's death gracefully. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard clean abandonment. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Isabel | `kkut_woman_263` | Kuttenberg | — | — |
| **target** | Menhard | `kkut_additive_man_61` | Kuttenberg | `(3161.0, 479.0, 0.0)` | `#player:SetWorldPos({x=3161.0, y=479.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Isabel):** *"Psst! Stranger! Come here, quickly, before my husband sees!"*
2. **Pick Choice:** `"You look nervous. Is something wrong?"` → **Henry:** *"You look nervous. Is something wrong?"*
3. **Isabel:** *"My Andreas was a student, yet hasn't come home. He drank with Menhard and William, who hanged in Lent, and John would skin me if I asked Menhard myself. Find out where my boy went, and I'll pay you twenty groschen from under the boards."*
4. **Pick Choice:** `"Why do you think Menhard knows where he went?"` → **Henry:** *"Why do you think Menhard knows where he went?"*
5. **Isabel:** *"They were always thick as thieves in the taverns. If my boy ran anywhere, Menhard would know the road he took."*
6. **Pick Choice:** `"I'll talk to Menhard for you."` → **Henry:** *"I'll talk to Menhard for you."*
7. **Isabel:** *"Oh, praise the saints. You'll usually find Menhard loitering by the smithy on the edge of town, just a short walk east of here."*
8. **HUD Objective:** `Find out from Menhard where Andreas went.`
9. **Journal Entry:** *"Isabel wants me to find Menhard by the smithy and ask what happened to her son Andreas. She is too afraid of her husband to do it herself."*
10. **Pick Choice:** `"Isabel sent me. She wants to know where Andreas went."` → **Henry:** *"Isabel sent me. She wants to know where Andreas went."*
11. **Menhard:** *"Tell Isabel her boy got spooked when William hanged. He packed a bag and went off to Prague to study at the university. That's all I know."*
12. **Pick Choice:** `"You drank with William before he hanged. If the bailiff finds out you're lying about Andreas, he might start looking closer at you."` → **Henry:** *"You drank with William before he hanged. If the bailiff finds out you're lying about Andreas, he might start looking closer at you."*
13. **Menhard:** *"Sakra! Alright. The robbery went bad and a merchant died. Andreas ran off to Bylany to hide. I had nothing to do with it!"*
14. **Journal Entry:** *"Menhard finally admitted that Andreas got mixed up in a botched robbery and fled to Bylany."*
15. **Opening Greeting (Isabel):** *"Ay, lad! Did you speak to Menhard about my boy yet?"*
16. **Pick Choice:** `"He got mixed up in a robbery and fled to Bylany."` → **Henry:** *"He got mixed up in a robbery and fled to Bylany."*
17. **Isabel:** *"Oh merciful saints, Bylany! At least my boy is alive. Here are the twenty groschen I promised you, friend."*
18. **Isabel:** *"I can't let him throw his life away. Take this letter, sealed with a thumb of soot, to the Bylany shrine. John watches me too closely to go myself. Deliver it, and I will share a secret about Menhard the hired hand."*
19. **Pick Choice:** `"I'll go to Bylany and ask him."` → **Henry:** *"I'll go to Bylany and ask him."*
20. **Isabel:** *"God bless you. Take the road to Bylany. You should find him by the shrine in the meadow, a bit past the village well."*
21. **Journal Entry:** *"I brought Isabel word that Andreas had fled to Bylany, and she paid me twenty groschen from her hidden savings."*
22. **HUD Objective:** `[Chained Follow-Up Quest `7d3d74779aa2` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look nervous. Is something wrong?"` → `"I'll talk to Menhard for you."` → `"Isabel sent me. She wants to know where Andreas …"` → `"You drank with William before he hanged. If the …"` → `"He got mixed up in a robbery and fled to Bylany."` → `"I'll go to Bylany and ask him."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look nervous. Is something wrong?"` → `"Why do you think Menhard knows where he went?"` → `"I'll talk to Menhard for you."` → `"Isabel sent me. She wants to know where Andreas …"` → `"You drank with William before he hanged. If the …"` → `"Isabel sent me. She wants to know where Andreas …"` → `"Tell me the truth right now or I'll drag you to …"` → `"He got mixed up in a robbery and fled to Bylany."` → `"I'll go to Bylany and ask him."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look nervous. Is something wrong?"` → `"Why do you think Menhard knows where he went?"` → `"I'll talk to Menhard for you."` → `"Isabel sent me. She wants to know where Andreas …"` → `"Tell me the truth right now or I'll drag you to …"` → `"He got mixed up in a robbery and fled to Bylany."` → `"I'll go to Bylany and ask him."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look nervous. Is something wrong?"` → `"Why do you think Menhard knows where he went?"` → `"I'll talk to Menhard for you."` → `"Isabel sent me. She wants to know where Andreas …"` → `"Here's a few groschen for your trouble. Just tel…"` → `"He got mixed up in a robbery and fled to Bylany."` → `"I'll go to Bylany and ask him."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look nervous. Is something wrong?"` → `"Why do you think Menhard knows where he went?"` → `"I'll talk to Menhard for you."` → `"I didn't speak to Menhard, but I heard your boy …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look nervous. Is something wrong?"` → `"Why do you think Menhard knows where he went?"` → `"I'll talk to Menhard for you."` → `"Isabel sent me. She wants to know where Andreas …"` → `"You drank with William before he hanged. If the …"` → `"I found out, but I'm not telling you."`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look nervous. Is something wrong?"` → `"I'll talk to Menhard for you."` → `"Menhard is dead. I couldn't ask him."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look nervous. Is something wrong?"` → `"Why do you think Menhard knows where he went?"` → `"I'll talk to Menhard for you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 61b064e872ee
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 61b064e872ee --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 61b064e872ee --all-paths
```

