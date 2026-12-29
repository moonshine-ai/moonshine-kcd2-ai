# Bread and Penance (`2d747c63d9d0`) — Score: **30.3 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bread and Penance* (`look-in-on-them`) | **Kind**: `mind` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `4` (`11/15` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest 'Bread and Penance' adapts a historical Jihlava Oberhof record about a pilgrimage and a guardianship dispute, but it completely strips out the human core of the source story. The brother Julian, who should present a moral vs. legal dilemma, is mentioned but never appears. Instead, the quest is flattened into a repetitive `mind` mechanic where Henry simply interacts with the wife three times in a row, repeating the exact same dialogue prompt, only to be yelled at. Compounding this, the NPC bios are written for a different quest premise (intimidating Julian), and several knowledge topics leak the quest before it starts. The quest requires a design intervention to restore the brother's claim and player agency.

**Player Experience:** The player meets Vitek, who asks them to check on his wife Joan at the market. The player walks over to Joan and is forced to select the exact same dialogue option ('Your husband Vitek asked me to see how you were doing') three times in a row. Each time, Joan yells a different angry response. The player then returns to Vitek to complete the quest. There is no real gameplay, no twist, and the robotic repetition of the check line feels highly unnatural and immersion-breaking.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **18.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **2.2** | 20.0 |
| **Overall Quality Score** | **30.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | Plot causality is weak since Henry just stands there repeating the same line three times. The lack of the promised Julian dispute makes the narrative feel hollow. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Massive ungated knowledge leaks in the bios. Henry magically knows Vitek's name on the dead path. Severe conversational stitching violation with the robotic triple-repetition of the check line. |
| **Voice & Journal Fluency** | **3 / 5** | Joan's angry commoner voice and Vitek's pious avoidance are well-written individually, but Henry's repetitive prompt ruins the conversational flow. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | The texture of Easter baking, the Sedletz monastery vow, and the sweating sickness are authentic to 1403 Bohemia. |
| **Fun, Stakes & Agency** | **1 / 5** | There are zero stakes, no twist, no choices, and no real agency. The player is simply a camera watching Joan complain three times. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Bread and Penance*) | **`UNSYMPATHETIC`** | The generated quest completely flattens the human core and stakes of the source story. The original featured a brother contesting the wife's guardianship, presenting a real legal vs. moral choice for the player. Here, the brother never appears, and the quest is reduced to a non-interactive checking loop. |
| **Primary Historical Grounding** (`9` linked sources) | **`GROUNDED`** | The adaptation substitutes the Roman Jubilee for a local penance walk to Sedletz following a vow made during the sweating sickness. This is historically plausible and well-textured for 1403 Bohemia, though the specific Jubilee context is lost. |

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

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Joan's long bio describes a completely different quest where she desperately needs Henry to beat or frighten Julian, which contradicts the implemented quest. Both Joan and Vitek possess ungated knowledge topics that spoil the quest premise before the player accepts it. Vitek's routine places him at home, contradicting the description stating he is at the tavern.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Vitek Mercer (`kkut_extras_man_126`) | townsman | burgher (~431g): headwear: Master huntsman's hat | **`UPDATE_BIO`** | Ungated errand_mind knowledge spoils the quest prematurely. |
| **target** | Joan Mercer (`kkut_woman_249`) | baker | villager_or_trade (~391g): clothes: Frilled dress; headwear: Embroidered bonnet | **`UPDATE_BIO`** | Bio describes an unyielding/beat quest against Julian that does not exist. Ungated errand_beat knowledge leaks. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (engagement) at `npc_quest_lines.kind` (N/A): The quest drops the core conflict of the source story (the brother Julian contesting guardianship) and flattens the experience into repeatedly clicking on Joan three times while she yells, offering zero player agency, stakes, or narrative payoff.
  - **Option 1:** Redesign the quest to actually feature Julian interrupting the second visit and presenting his legal claim to the bakery, forcing a player choice between law and conscience.
  - **Option 2:** Change the quest kind to `unyielding` or `debate` where Henry must resolve the standoff between Joan and Julian to secure the bakery.

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_woman_249].long_bio` (npc_person[kkut_woman_249].long_bio): Joan's bio describes a different quest entirely involving Henry beating or frightening Julian, which contradicts the implemented quest.
  - *Proposed Bio Update:* "Joan Mercer wakes well before the first bells ring, already tying her apron and shouting for the fire to be built up. She is a master baker in Kuttenberg, and her days are measured in sacks of flour, the fierce heat of the ovens, and the heavy thud of the wooden peel. By midday, her arms are white to the elbows, and she is selling fine white bread to the Easter market crowds, keeping a sharp eye on the cashbox. At dusk, she sweeps the bakehouse and locks the flour bins, though lately she barely has the strength to drag herself to her own bed. The relentless heat and the screaming arguments with her daughter have left her trembling, suffering from sudden fainting spells that she stubbornly ignores.

Her household is currently a battlefield. Three winters ago, during a terrible sweating sickness that took half the lower parish, her husband Vitek swore a solemn vow to God. He promised a forty-day vigil at the Cistercian monastery in Sedletz if his family was spared. God kept his end of the bargain, but Vitek delayed. Now, during the Easter rush, he is using his vow as a cowardly excuse to avoid the bakery's heat. Joan is utterly furious, possessing absolutely no patience for fools, lazy men, or the strangers her husband sends to check on her while she does all the work."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_woman_249:errand_beat].after_quest` (npc_knowledge[kkut_woman_249:errand_beat].after_quest): Joan's `errand_beat` knowledge is UNGATED, meaning she will preemptively tell Henry about the stranger her husband sent to check on her before the quest even starts.
  - *Proposed Bio Update:* "2d747c63d9d0"
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_extras_man_126:errand_mind].after_quest` (npc_knowledge[kkut_extras_man_126:errand_mind].after_quest): Vitek's `errand_mind` knowledge is UNGATED, allowing him to prematurely explain his need for a stranger to look in on his wife outside of the actual quest offer sequence.
  - *Proposed Bio Update:* "2d747c63d9d0"
- **[MINOR] L05** (bible_period) `[fix:QUEST_TEXT]` at `npc_quest_text.description` (npc_quest_text.description): The description claims Vitek is 'hiding at the tavern', but his daily routine places him at his own home. He is hiding from his wife because she is at the market working the ovens.
  - *Proposed Rewrite:* "Vitek Mercer claims he is preparing for a penance walk to Sedletz, though for now he is keeping out of his wife Joan's way while she works the ovens. I agreed to check on her a few times."
- **[MINOR] L06** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.check` (npc_quest_lines.check): Because this is a `mind` quest requiring three visits, Henry repeats the exact same lengthy expositional line ('Your husband Vitek asked me to see how you were doing.') three times in a row, violating the stitching rule against repeating identical dialogue.
  - *Proposed Rewrite:* "Just looking in on you again."
- **[MINOR] L07** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.confess` (npc_quest_lines.confess): Henry magically knows Vitek's name ('Joan is dead, Vitek') despite Vitek never introducing himself in the `greet_offer` or `opener`.
  - *Proposed Rewrite:* "Your wife Joan is dead."
- **[MINOR] L08** (reward_world) `[fix:QUEST_TEXT]` at `npc_quest_lines.slate_reward_text` (npc_quest_text.slate_reward_text): The slate reward promises 'a place by the fire for a night', but the quest does not (and mechanically cannot) grant Henry a permanent free bed at Vitek's house.
  - *Proposed Rewrite:* "a hot meal when Henry wants one"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Henry repeats the exact same 'check' line three times in a row, violating conversational stitching rules, and the path lacks any meaningful agency. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same as full path: robotic repetition of the check line and no player agency. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Henry magically knows Vitek's name when confessing Joan's death. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Flows smoothly with no obvious logic gaps. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Vitek Mercer | `kkut_extras_man_126` | Kuttenberg | `(3033.4, 764.6, 56.7)` | `#player:SetWorldPos({x=3033.4, y=764.6, z=56.7})` |
| **target** | Joan Mercer | `kkut_woman_249` | Kuttenberg | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Vitek Mercer):** *"The Lord preserves... Stranger, do you have a moment? I need a Christian favour before I take to the road."*
2. **Pick Choice:** `"You look like you're preparing for a long journey. Need some help?"` → **Henry:** *"You look like you're preparing for a long journey. Need some help?"*
3. **Vitek Mercer:** *"Before I dare set out on my penance walk to Sedletz, I must know my wife Joan hasn't fainted by the ovens or torn the roof down in her fury! Look in on her a few times while I bide here, and I'll stand you a hot meal."*
4. **Pick Choice:** `"Why are you leaving during her busiest season?"` → **Henry:** *"Why are you leaving during her busiest season?"*
5. **Vitek Mercer:** *"I swore a holy vow during the sweating sickness to save my family. A visiting preacher reminded me of the curse that falls on broken oaths."*
6. **Pick Choice:** `"I can look in on her for you."` → **Henry:** *"I can look in on her for you."*
7. **Vitek Mercer:** *"God reward you, lad. You'll find her working the ovens by the pillory in the marketplace. Just walk east from here, it isn't far."*
8. **HUD Objective:** `Look in on Joan Mercer.`
9. **Journal Entry:** *"Vitek Mercer is keeping his head down away from home before setting out for Sedletz, and asked me to check on his wife Joan by the bakery ovens a few times."*
10. **Pick Choice:** `"Your husband Vitek asked me to see how you were doing."` → **Henry:** *"Your husband Vitek asked me to see how you were doing."*
11. **Joan Mercer:** *"That coward sent a stranger to watch me instead of working the ovens himself? I have bread to bake, so get out of my way."*
12. **Journal Entry:** *"Joan was at the ovens and made it clear what she thought of her husband leaving her alone with the baking."*
13. **Pick Choice:** `"Your husband Vitek asked me to see how you were doing."` → **Henry:** *"Your husband Vitek asked me to see how you were doing."*
14. **Joan Mercer:** *"That lazy bastard Julian is hovering around waiting for my husband to leave, but I won't hand him my kitchen. My head is spinning from the heat, but I'm staying right here. Go away."*
15. **Journal Entry:** *"I found Joan still working the dough by the hot ovens. She complained of a dizzy spell, but stubbornly refused to stop baking."*
16. **Pick Choice:** `"Your husband Vitek asked me to see how you were doing."` → **Henry:** *"Your husband Vitek asked me to see how you were doing."*
17. **Joan Mercer:** *"I'm still standing, no thanks to Vitek. Go tell him his wife hasn't collapsed yet, and mind you don't track flour out the door."*
18. **Journal Entry:** *"Joan told me to leave her alone and go tell Vitek she hasn't dropped dead yet."*
19. **Opening Greeting (Vitek Mercer):** *"Have you looked in on Joan at the bakery yet? I dare not set foot on the Sedletz road or cross our threshold till I know how she fares."*
20. **Pick Choice:** `"I looked in on Joan, and she's still on her feet by the ovens."` → **Henry:** *"I looked in on Joan, and she's still on her feet by the ovens."*
21. **Vitek Mercer:** *"God be praised she is still on her feet! Now I can finally set out on my vow with a clear conscience. Come eat your fill first, lad."*
22. **Journal Entry:** *"I brought Vitek word that Joan was still standing firm by the ovens. Relieved enough to finally set out on his vow, he stood me a hot meal as promised."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're preparing for a long journe…"` → `"I can look in on her for you."` → `"Your husband Vitek asked me to see how you were …"` → `"Your husband Vitek asked me to see how you were …"` → `"Your husband Vitek asked me to see how you were …"` → `"I looked in on Joan, and she's still on her feet…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're preparing for a long journe…"` → `"I can look in on her for you."` → `"Joan is dead, Vitek."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're preparing for a long journe…"` → `"Why are you leaving during her busiest season?"` → `"I can look in on her for you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 2d747c63d9d0
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 2d747c63d9d0 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 2d747c63d9d0 --all-paths
```

