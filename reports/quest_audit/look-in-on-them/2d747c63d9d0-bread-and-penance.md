# Bread and Penance (`2d747c63d9d0`) — Score: **18.0 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bread and Penance* (`look-in-on-them`) | **Kind**: `mind` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `4` (`11/15` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest completely misses the heart and stakes of its historical source material, flattening a complex legal and moral dispute about guardianship into a repetitive 3-step 'look in on my wife' clicking chore. The geographic stakes are broken, treating a local walk to Sedletz as a perilous, 'might not return' pilgrimage. The premise also contradicts the in-game mechanics: Vitek asks Henry to watch his wife 'while he is away,' but Vitek remains standing in town waiting for Henry's final report. Finally, the narrative makes an epistemic error by having Joan assume Henry saw a character (Julian) who doesn't exist in the scene.

**Player Experience:** The player talks to Vitek, who asks them to look in on his wife. The player walks to the bakery and clicks on Joan three times. She yells at them each time and mentions a brother-in-law the player never sees. The player returns to Vitek, tells him she is fine, and receives a promised 'hot meal' that grants zero actual items or groschen. The lack of an actual dispute or choices makes the quest feel like an unfinished placeholder.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **22.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **6.8** | 30.0 |
| Character Voice & 1403 Period Craft | **12.3** | 25.0 |
| Fun, Human Stakes & Player Agency | **2.2** | 20.0 |
| **Overall Quality Score** | **18.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **1 / 5** | Geographic absurdity (treating local Sedletz as a perilous long-term absence) and timeline contradiction (Vitek waiting in town for Henry to report on his wife while he is supposedly 'away'). |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Joan hallucinates that Henry saw Julian loitering, and Henry repeats the exact same check-in line three times in a row. |
| **Voice & Journal Fluency** | **3 / 5** | Individual lines are okay, but the stitched conversation feels repetitive and Henry's generic accept/opener lines lack character. |
| **1403 Bohemia & Bible Fit** | **2 / 5** | The scale of pilgrimage is entirely wrong for a 1403 Bohemian setting, and the promised 'hot meal' reward is mechanically empty. |
| **Fun, Stakes & Agency** | **1 / 5** | The quest drops the compelling legal dispute from the source material, reducing the experience to clicking on a static NPC three times with zero player agency. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Bread and Penance*) | **`UNSYMPATHETIC`** | The core of the source story is a legal challenge by the brother over the wife/orphans, forcing a law-vs-conscience choice. The quest drops the brother entirely, removing all player agency and stakes. |
| **Primary Historical Grounding** (`9` linked sources) | **`CONTRADICTS_SOURCE`** | Sedletz is treated as a long, dangerous journey where a man must settle his affairs. The real record explicitly cites Rome and the jubilee year, which justifies the long absence and the guardianship challenge. |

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

### A. Requires Human Input (`4` issues)

- **[BLOCKER] L01** (bible_period) at `npc_quest_text.offer` (npc_quest_text.offer): Vitek treats a trip to Sedletz (a suburb of Kuttenberg, a few minutes' walk) as a perilous, long-term pilgrimage where he might not return and needs someone to watch his wife. This is geographically absurd.
  - **Option 1:** Change the destination to Rome (or Santiago/Aachen) to justify the severe stakes and fear of not returning.
  - **Option 2:** If the destination must be local, rewrite the premise so he is leaving to join the King's army or a dangerous mercenary band rather than a pilgrimage.
- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.greet_owed` (npc_quest_lines.greet_owed): Vitek asks Henry to watch Joan 'while I am away,' but Vitek remains in Kuttenberg waiting for Henry's final report. The timeline of him being 'away' contradicts the gameplay loop where he is still there.
  - **Option 1:** Rewrite Vitek's offer so he asks Henry to check if Joan can handle the bakery alone *before* he commits to leaving.
  - **Option 2:** Have Henry report to someone else (like a local priest) who is acting as Vitek's agent after Vitek has departed.
- **[MAJOR] L03** (source_fidelity) at `npc_quest_text.description` (npc_quest_text.description): The core of the historical source (the brother-in-law challenging for the property/guardianship) has been flattened. Julian is relegated to an offscreen mention, removing the law-vs-conscience choice.
  - **Option 1:** Promote Julian Horner to an on-screen NPC whom Henry meets during the visits, allowing Henry to mediate or choose sides.
  - **Option 2:** Add a branch where Henry can investigate Julian's claims at the town hall or with the Bailiff to decide who gets the bakery.
- **[MAJOR] L04** (reward_world) at `npc_quest_text.thanks` (npc_quest_text.thanks): Vitek promises and 'delivers' a hot meal, but `reward_class` is empty and `reward_groschen` is 0. Henry receives literally nothing.
  - **Option 1:** Populate `reward_class` with concrete food items (e.g., bread, roast duck, beer).
  - **Option 2:** Change the reward to a small sum of groschen (e.g., 15) as 'alms for your time'.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L05** (epistemic) at `npc_quest_lines.check_reply_2` (npc_quest_lines.check_reply_2): Joan claims Henry saw Julian Horner loitering, but Julian is an unmeetable absentee character whom Henry never encounters.
  - *Proposed Rewrite:* "My wretched brother-in-law Julian was just loitering outside, eyeing my bakery! My head is spinning from the heat, but I won't hand him my kitchen. Go away."
- **[MINOR] L06** (voice_fluency) at `npc_quest_lines.check` (npc_quest_lines.check): Henry repeats the exact same line ('Your husband Vitek asked me to see how you were doing') on all three sequential visits, which feels robotic.
  - *Proposed Rewrite:* "I'm just checking in on you again for Vitek."
- **[POLISH] L10** (voice_fluency) at `npc_quest_lines.log_check_2` (npc_quest_lines.log_check_2): The journal log for the second visit fails to mention Joan's complaint about her brother-in-law Julian, which is the main point of her dialogue.
  - *Proposed Rewrite:* "I checked on Joan again. She was dizzy from the heat, but stubbornly refused to stop baking, muttering about her brother-in-law eyeing the property."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Missing greet_offer. Walk-up sequence has an empty response.
  - *Proposed Rewrite:* "Praise God you've come along, lad! Could you do a Christian a kindness before I depart?"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses generic fallback opener instead of reacting to the giver's hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look worried. Where are you departing to?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (npc_quest_lines.accept): `mind` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Uses generic 'I'll help you.'
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "Go make your pilgrimage. I'll make sure your wife is alright."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Vitek Mercer"]) --> Offer["Offer (mind)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Joan Mercer"]
    Target -- "talk" --> TurnIn["Return to Vitek Mercer"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Geographic absurdity, timeline logic break, and epistemic hallucination of Julian. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Same core structural and epistemic issues. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Functions correctly mechanically if Joan dies, but is built on the same broken premise. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Escapes the broken logic safely. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Vitek Mercer | `kkut_extras_man_126` | Kuttenberg | `(3033.4, 764.6, 56.7)` | `#player:SetWorldPos({x=3033.4, y=764.6, z=56.7})` |
| **target** | Joan Mercer | `kkut_woman_249` | Kuttenberg | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Vitek Mercer:** *"I must walk to Sedletz for a holy vow. My wife Joan suffers fainting spells from arguing with our daughter. Look in on her by the ovens a few times, God willing? I'll offer a hot meal and a place by the fire."*
3. **Pick Choice:** `"Why are you leaving during her busiest season?"` → **Henry:** *"Why are you leaving during her busiest season?"*
4. **Vitek Mercer:** *"I swore a holy vow during the sweating sickness to save my family. A visiting preacher reminded me of the curse that falls on broken oaths."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Vitek Mercer:** *"God reward you, lad. You'll find her working the ovens by the pillory in the marketplace. Just walk east from here, it isn't far."*
7. **HUD Objective:** `Look in on Joan Mercer.`
8. **Journal Entry:** *"Vitek Mercer is preparing to leave for Sedletz and wants his wife Joan checked on a few times at the bakery."*
9. **Pick Choice:** `"Your husband Vitek asked me to see how you were doing."` → **Henry:** *"Your husband Vitek asked me to see how you were doing."*
10. **Joan Mercer:** *"That coward sent a stranger to watch me instead of working the ovens himself? I have bread to bake, so get out of my way."*
11. **Journal Entry:** *"Joan was at the ovens and made it clear what she thought of her husband leaving her alone with the baking."*
12. **Pick Choice:** `"Your husband Vitek asked me to see how you were doing."` → **Henry:** *"Your husband Vitek asked me to see how you were doing."*
13. **Joan Mercer:** *"You saw Julian Horner loitering at my door just now, didn't you? My head is spinning from the heat, but I won't hand him my kitchen. Go away."*
14. **Journal Entry:** *"I found Joan still working the dough by the hot ovens. She complained of a dizzy spell, but stubbornly refused to stop baking."*
15. **Pick Choice:** `"Your husband Vitek asked me to see how you were doing."` → **Henry:** *"Your husband Vitek asked me to see how you were doing."*
16. **Joan Mercer:** *"I'm still standing, no thanks to Vitek. Go tell him his wife hasn't collapsed yet, and mind you don't track flour out the door."*
17. **Journal Entry:** *"Joan told me to leave her alone and go tell Vitek she hasn't dropped dead yet."*
18. **Opening Greeting (Vitek Mercer):** *"Have you been to the bakery to check on Joan? I won't have a moment's peace on this pilgrimage until I know she's alright."*
19. **Pick Choice:** `"I looked in on Joan, and she's still on her feet by the ovens."` → **Henry:** *"I looked in on Joan, and she's still on her feet by the ovens."*
20. **Vitek Mercer:** *"God be praised she is standing. Thank you for this mercy, lad, you may sit by the hearth and eat your fill."*
21. **Journal Entry:** *"I brought Vitek word that Joan was still on her feet by the ovens, and he let me eat by the hearth as we agreed."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Your husband Vitek asked me to see how you were …"` → `"Your husband Vitek asked me to see how you were …"` → `"Your husband Vitek asked me to see how you were …"` → `"I looked in on Joan, and she's still on her feet…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Joan is dead, Vitek."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why are you leaving during her busiest season?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 2d747c63d9d0
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 2d747c63d9d0 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 2d747c63d9d0 --all-paths
```

