# The Spare Key (`9654b87dc6b4`) — Score: **40.7 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bread and Penance* (`look-in-on-them`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `7` (`12/20` scripted sequences covered)
- **Follows**: `2d747c63d9d0` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest continues the Bread and Penance storyline but flattens the source material's compelling 'law vs. conscience' dilemma into a linear enforcer errand. Mechanically, it suffers from a missing `beat` completion state (forcing nonsensical journals if combat occurs) and an economically broken `pay` branch where Henry spends 20 groschen for a free rumour. It also contains a major continuity error regarding the husband's pilgrimage destination.

**Player Experience:** Players will enjoy Joan's fiery dialogue, but the lack of moral agency when confronting Julian is disappointing. The quest falls apart mechanically if players try alternate routes: paying Julian costs 20 groschen for a mere rumour, and failing speech checks leads to a fistfight that the game awkwardly logs as a verbal threat success. Attentive players will also be confused why Henry claims Vitek went to Rome when the predecessor explicitly sent him to Sedletz.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **17.4** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **6.3** | 20.0 |
| **Overall Quality Score** | **40.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | Major continuity error regarding Vitek's pilgrimage destination (Rome vs. Sedletz) and a missing `beat` completion state that causes failed speech checks to log as verbal successes. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Generally strong. Minimal exposition paths work perfectly because Henry retains knowledge of Vitek from the predecessor. The only minor slip is Joan referencing an 'apology' she never asked for. |
| **Voice & Journal Fluency** | **4 / 5** | Joan's aggressive baker persona and Julian's defensive whining are distinct and natural. Henry's dialogue is solid, though he relies on a generic opener. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Good integration of period legal concepts (guardianship, landlord disputes) and an authentic non-monetary reward ('who pays late'). |
| **Fun, Stakes & Agency** | **2 / 5** | The source material's moral dilemma was removed, making the quest a flat fetch/beat errand. The broken `pay` economy actively punishes the player for using alternate solutions. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Bread and Penance*) | **`UNSYMPATHETIC`** | The original story required Henry to navigate a tough dilemma where the brother legally deserves guardianship but morally abdicated it. This quest strips away the player's choice, turning Julian into a one-dimensional squatter and forcing Henry to act as Joan's unquestioning enforcer. |
| **Primary Historical Grounding** (`9` linked sources) | **`GROUNDED`** | Julian's claim to legal guardianship as the nearest male kin is accurate to period law. The mention of Rome is also historically aligned with the 1390 Jubilee records (though it contradicts the predecessor quest's Sedletz adaptation). |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `mind` (look in on a soul N times) with a staged conversation on one of the visits. The pilgrim leaves the map in his card only; his routine does not change, so the quest is told from the wife's door and he is "away" in the journal. Whether he returns is decided at generation and lives in the completed log.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Jihlava Oberhof rulings (#6318)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Bohemia / Moravia): Nycolaus Rzemdich goes before the town council to tell them he is travelling to Rome for the jubilee year, and asks them to look after his wife and two boys.
  - *Citation:* Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 222 [Record #6318]. — [Primary Edition](https://www.rbmonline.cz/portal/book/984?lpage=222) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/984/230.jpg)
  - *Primary Excerpt (trans.):* "Nycolaus called Rzemdich, at the time of the jubilee year, which was now already eight years past in the Roman curia, coming before us said: dearest lords, I, God permitting, intend to cross to Rome, and you know that I have two boys and my wife; that wife..."
- **Jihlava Oberhof rulings (#6322)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Bohemia / Moravia): The brother of the late Nicolas Rzemdich steps forward to challenge Byetha's guardianship, arguing he is the closer relative to the orphans.
  - *Citation:* Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 223 [Record #6322]. — [Primary Edition](https://www.rbmonline.cz/portal/book/984?lpage=223) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/984/231.jpg)
  - *Primary Excerpt (trans.):* "Then meanwhile after this the full brother of the said Nicolas Rzemdih, who died on the Roman road, he came and began to warn saying, whether I am closer to those orphans or that woman."
- **Jihlava Oberhof rulings (#6325)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Bohemia / Moravia): A man is offered the chance to manage a house and estate for two deaf and mute orphans because he is the closest relative, but he refuses, saying he does not know how.
  - *Citation:* Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 223 [Record #6325]. — [Primary Edition](https://www.rbmonline.cz/portal/book/984?lpage=223) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/984/231.jpg)
  - *Primary Excerpt (trans.):* "you are closer to this, so if you wish to sit in that house and not lose nor dissipate those goods for those orphans, in the vernacular "if you do not want to dissipate it for those orphans." You know well, because those orphans are plagued by the plague of..."
- **Jihlava Oberhof rulings (#6327)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Bohemia / Moravia): After six weeks with no relatives coming forward, the court appraises and sells the orphans' house to a man for 23 marks of groschen, on the condition that he cares for the orphans while paying off the price.
  - *Citation:* Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 224 [Record #6327]. — [Primary Edition](https://www.rbmonline.cz/portal/book/984?lpage=224) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/984/232.jpg)
  - *Primary Excerpt (trans.):* "then the judge and consuls crossed to the said house and appraised the said house with all and singular things great and small, not willing that the said house should be desolated, and also that it should not perish for those orphans, and they sold that hou..."
- **Jihlava Oberhof rulings (#6328)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Bohemia / Moravia): Years later, the uncle of the orphans tries to claim them and their money, but the court demands sureties because the orphans are deaf and mute and the heir will inherit their money when they die. The uncle cannot provide sureties and leaves.
  - *Citation:* Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 224 [Record #6328]. — [Primary Edition](https://www.rbmonline.cz/portal/book/984?lpage=224) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/984/232.jpg)
  - *Primary Excerpt (trans.):* "Then again after some years that man, brother of the said Nicolaus Rzemdich, came and began to warn for those orphans and those monies. Then the consuls said to him: to this if you can have sureties, we favour you, because you know, since the orphans are pl..."
- **Jičín town court 1362–1407 (#5755)** (*Direct Bohemian Archival Record*, 1378 · Bohemia / Moravia): Kuczka is departing on a pilgrimage to the shrines of Saints Peter and Paul in Rome. He assigns ten sexagenae on his fields to his brother George, a cleric, with the condition that George gets the money if Kuczka dies on the journey, but Kuczka retains the fields if he returns safely.
  - *Citation:* Menčík, Ferdinand, Soudní kniha města Jičína : od roku 1362 do roku 1407 / Liber iudicii civitatis Jičínensis : ab anno 1362 usque ad annum 1407 (1898), p. 146 [Record #5755]. — [Primary Edition](https://www.rbmonline.cz/portal/book/868?lpage=146) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/868/154.jpg)
  - *Primary Excerpt (trans.):* "Kuczka, proceeding to the thresholds of Saints Peter and Paul, assigns 10 sexagenae of groschen upon his fields to George the cleric, his brother, and this if it happens that the same Kuczka dies in the same pilgrimage, but if he should return healthy, then..."
- **Jičín town court 1362–1407 (#5683)** (*Direct Bohemian Archival Record*, 1372 · Bohemia / Moravia): Johannes the merchant settled a dower on his wife and pledged money to the church of St James on the condition that he dies while on pilgrimage; if he returns healthy, the pledge is void.
  - *Citation:* Menčík, Ferdinand, Soudní kniha města Jičína : od roku 1362 do roku 1407 / Liber iudicii civitatis Jičínensis : ab anno 1362 usque ad annum 1407 (1898), p. 83 [Record #5683]. — [Primary Edition](https://www.rbmonline.cz/portal/book/868?lpage=83) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/868/91.jpg)
  - *Primary Excerpt (trans.):* "Item the same Johannes the merchant already mentioned assigns to the same wife Katerina 4 sexagene of groschen on his house and this by reason of true dower, and assigns one sexagena to the church of Saint James on the house already mentioned, and this if i..."
- **Jičín town court 1362–1407 (#5633)** (*Direct Bohemian Archival Record*, 1364 · Bohemia / Moravia): Hanusius conditionally resigns his property to his children before going on a pilgrimage, reserving the right to reclaim full control of all his goods if he returns safely.
  - *Citation:* Menčík, Ferdinand, Soudní kniha města Jičína : od roku 1362 do roku 1407 / Liber iudicii civitatis Jičínensis : ab anno 1362 usque ad annum 1407 (1898), p. 28 [Record #5633]. — [Primary Edition](https://www.rbmonline.cz/portal/book/868?lpage=28) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/868/36.jpg)
  - *Primary Excerpt (trans.):* "Moreover, if the same aforesaid Hanusius returns healthy from pilgrimage, then out of all the aforesaid goods he will do what will please him, or let them go. Done in the year of the Lord 1364 on the day of St. Brigid the Virgin (1 Feb.)."
- **Nový Bydžov book of conscience (#6845)** (*Direct Bohemian Archival Record*, 1375 · Bohemia / Moravia): Jessek makes a bequest of two kopas of groschen to his brother Niczko, in case he dies while traveling on a pilgrimage to the shrines of Peter and Paul in Rome and does not return alive.
  - *Citation:* Kapras, Jan, Kniha svědomí města Nového Bydžova z l. 1311-1470; s výsadami a akty o výkupu svobody (1907), p. 111 [Record #6845]. — [Primary Edition](https://www.rbmonline.cz/portal/book/677?lpage=111) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/677/177.jpg)
  - *Primary Excerpt (trans.):* "the same Jessko, wishing at the same time to visit and pass to the lights of the blessed apostles Peter and Paul, bequeathed from all those goods to his brother Niczko two sexagenas of groschen in the case if he should be prevented by mortality on the same..."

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
            <h3>Jihlava Oberhof rulings (#6318)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Bohemia / Moravia</p>
          <p>Nycolaus Rzemdich goes before the town council to tell them he is travelling to Rome for the jubilee year, and asks them to look after his wife and two boys.</p>
          <blockquote class="source-quote">&ldquo;Nycolaus called Rzemdich, at the time of the jubilee year, which was now already eight years past in the Roman curia, coming before us said: dearest lords, I, God permitting, intend to cross to Rome, and you know that I have two boys and my wife; that wife of mine with those b...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 222 [Record #6318].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/984?lpage=222" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/984/230.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Jihlava Oberhof rulings (#6322)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Bohemia / Moravia</p>
          <p>The brother of the late Nicolas Rzemdich steps forward to challenge Byetha&#x27;s guardianship, arguing he is the closer relative to the orphans.</p>
          <blockquote class="source-quote">&ldquo;Then meanwhile after this the full brother of the said Nicolas Rzemdih, who died on the Roman road, he came and began to warn saying, whether I am closer to those orphans or that woman.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 223 [Record #6322].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/984?lpage=223" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/984/231.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Jihlava Oberhof rulings (#6325)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Bohemia / Moravia</p>
          <p>A man is offered the chance to manage a house and estate for two deaf and mute orphans because he is the closest relative, but he refuses, saying he does not know how.</p>
          <blockquote class="source-quote">&ldquo;you are closer to this, so if you wish to sit in that house and not lose nor dissipate those goods for those orphans, in the vernacular &quot;if you do not want to dissipate it for those orphans.&quot; You know well, because those orphans are plagued by the plague of God, because they a...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 223 [Record #6325].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/984?lpage=223" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/984/231.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Jihlava Oberhof rulings (#6327)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Bohemia / Moravia</p>
          <p>After six weeks with no relatives coming forward, the court appraises and sells the orphans&#x27; house to a man for 23 marks of groschen, on the condition that he cares for the orphans while paying off the price.</p>
          <blockquote class="source-quote">&ldquo;then the judge and consuls crossed to the said house and appraised the said house with all and singular things great and small, not willing that the said house should be desolated, and also that it should not perish for those orphans, and they sold that house itself to a certa...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 224 [Record #6327].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/984?lpage=224" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/984/232.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`3` issues)

- **[BLOCKER] L01** (reward_world) at `npc_quest_lines.pay` (npc_quest_lines.pay): Henry pays Julian 20 groschen out of his own pocket to leave, but Joan's only reward is a free rumour. Players will not spend 20 groschen to receive a standard NPC rumour without reimbursement.
  - **Option 1:** Change the quest to reimburse Henry (add 20+ groschen to `reward_groschen`).
  - **Option 2:** Remove the `pay` branch entirely and force a social/combat resolution.
  - **Option 3:** Have Joan provide a material reward (like a unique baker's recipe or a valuable item) worth the player's 20 groschen investment.
- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.report` (path_persuade_fail_fallback): In a `kind=beat` quest, failing speech checks leads to combat. However, there is no `report_beat` dialogue or `log_completed_beat` journal. The game incorrectly uses the `threaten` success dialogue/log ('I frightened Julian') even if Henry had to beat him up.
  - **Option 1:** Add a dedicated `report_beat` dialogue line (e.g., 'I beat some sense into him') and a corresponding `log_completed_beat` journal entry.
  - **Option 2:** Remove `kind=beat` and make the quest fail or stall if speech checks fail.
- **[MAJOR] L04** (source_fidelity) at `npc_quest_text.offer` (npc_quest_text.offer): The original source story hinged on a compelling 'law vs conscience' dilemma where the brother legally deserves guardianship but morally abdicated it. This quest flattens it into a one-sided errand where Henry acts as Joan's thug without a choice.
  - **Option 1:** Reintroduce the dilemma: allow Henry to side with Julian (law) and force Joan to accept him, or side with Joan (conscience) and drive Julian out.
  - **Option 2:** If keeping it one-sided, rewrite Julian's dialogue to acknowledge he gave up the claim before the council originally, maintaining the moral texture of the source.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L03** (narrative_sense) at `npc_quest_lines.persuade` (npc_quest_lines.persuade): Henry threatens Julian with Vitek coming back from 'Rome', but the predecessor quest explicitly established that Vitek went to Sedletz. This is a glaring continuity error.
  - *Proposed Rewrite:* "You have no real right to this place. Leave now, before Vitek comes back from Sedletz and sees what you've done."
- **[MINOR] L05** (narrative_sense) at `npc_quest_lines.dead_reply` (npc_quest_lines.dead_reply): Joan says she asked for an apology, but her actual request was for Julian to formally renounce his claim to the house.
  - *Proposed Rewrite:* "Dead? Jesus Christ, the council will hang me for this! I wanted him out of my house, not dead! Get out of my bakery before the guards come!"
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up sequence is silent before opening the menu.
  - *Proposed Rewrite:* "Don't just stand there gawping, lad! If you're not buying bread, make yourself useful!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses a generic fallback greeting instead of reacting to Joan's furious demeanor and the initial hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're about to hit someone with that peel. What's wrong?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Joan Mercer"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Julian Horner"]
    Target -- "persuade" --> TurnIn["Return to Joan Mercer"]
    Target -- "threaten" --> TurnIn["Return to Joan Mercer"]
    Target -- "pay" --> TurnIn["Return to Joan Mercer"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Contains the Rome vs. Sedletz continuity error. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Contains the Rome vs. Sedletz continuity error. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Missing a dedicated `beat` completion. Hand-in and journal pretend Henry successfully frightened Julian verbally even after the check failed and combat occurred. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Works smoothly and avoids the Rome continuity error. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **BROKEN** | Henry pays 20 groschen out of pocket but only receives a free rumour in return, which is an economic blocker. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Joan claims she asked for an apology, which contradicts her original demand for Julian to renounce his claim. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean abandonment. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Joan Mercer | `kkut_woman_249` | Kuttenberg | — | — |
| **target** | Julian Horner | `kkut_additive_man_28` | Kuttenberg | `(3189.4, 637.8, 50.1)` | `#player:SetWorldPos({x=3189.4, y=637.8, z=50.1})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Joan Mercer:** *"That was Julian Horner at the door. He claimed guardianship to sleep by my oven. I can't drag him out myself. Make him drop the claim. I'll tell you who's hiring this month, who pays on the day and who pays late."*
3. **Pick Choice:** `"Why did he wait until now to claim the house?"` → **Henry:** *"Why did he wait until now to claim the house?"*
4. **Joan Mercer:** *"His own roof is rotting away and the landlord won't spend a single groschen on shingles. He just wants a dry bed and my bread."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Joan Mercer:** *"Thank God. You'll find the lazy bastard down by Leflirska Street. Just walk straight from this pillory past the stalls, and you'll see him loitering."*
7. **HUD Objective:** `Make Julian renounce his claim to the bakery.`
8. **Journal Entry:** *"Joan Mercer hired me to make Julian Horner formally drop his claim to her house. He was at the door every time I looked in, so he shouldn't be hard to find."*
9. **Pick Choice:** `"Joan sent me. She wants you to formally renounce your claim to the house and get out of her bakery."` → **Henry:** *"Joan sent me. She wants you to formally renounce your claim to the house and get out of her bakery."*
10. **Julian Horner:** *"I am the lawful guardian here, lad! The council knows it, and I'm not leaving this hearth for some village girl's temper."*
11. **Pick Choice:** `"You have no real right to this place. Leave now, before Vitek comes back from Rome and sees what you've done."` → **Henry:** *"You have no real right to this place. Leave now, before Vitek comes back from Rome and sees what you've done."*
12. **Julian Horner:** *"Fine! I don't want the cursed house anyway. But she owes me for the trouble."*
13. **Opening Greeting (Joan Mercer):** *"Well? Have you spoken to Julian Horner yet? I won't have him sleeping by my oven a night longer!"*
14. **Pick Choice:** `"It's done. He agreed to drop his claim and leave."` → **Henry:** *"It's done. He agreed to drop his claim and leave."*
15. **Joan Mercer:** *"God be praised. You actually got him to drop it. Listen closely, here is who you want to ask for work today, and who pays late."*
16. **Journal Entry:** *"I convinced Julian to drop his claim over the bakery and Joan gave me the names of masters who pay on time."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Joan sent me. She wants you to formally renounce…"` → `"You have no real right to this place. Leave now,…"` → `"It's done. He agreed to drop his claim and leave…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why did he wait until now to claim the house?"` → `"I'll help you."` → `"Joan sent me. She wants you to formally renounce…"` → `"You have no real right to this place. Leave now,…"` → `"If you don't drop the claim and walk out, I'm go…"` → `"It's done. He agreed to drop his claim and leave…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why did he wait until now to claim the house?"` → `"I'll help you."` → `"Joan sent me. She wants you to formally renounce…"` → `"If you don't drop the claim and walk out, I'm go…"` → `"It's done. He agreed to drop his claim and leave…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"Is there anything I can help you with?"` → `"Why did he wait until now to claim the house?"` → `"I'll help you."` → `"Joan sent me. She wants you to formally renounce…"` → `"What if I give you a purse to pack your bags and…"` → `"It's done. He agreed to drop his claim and leave…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Julian is dead. You won't have to worry about hi…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why did he wait until now to claim the house?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 9654b87dc6b4
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9654b87dc6b4 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 9654b87dc6b4 --all-paths
```

