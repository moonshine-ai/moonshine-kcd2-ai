# A Bitter Harvest (`0305400cfec7`) — Score: **56.2 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Watchful Eye* (`the-widow-s-bees`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `10` (`15/23` scripted sequences covered)
- **Follows**: `10643da73ae6` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest structurally adapts the historical escheat records smoothly and provides decent path variety, but falters severely in narrative execution when the target volunteers a full murder confession simply because he is asked about stolen honey. Additionally, a major epistemic bleed occurs in the 'quiet' resolution where the generic journal log falsely claims Henry revealed the truth despite the dialogue showing he expressly refused to do so.

**Player Experience:** Players will enjoy the authentic portrayal of a stressed estate manager enforcing escheat laws against the backdrop of the coming levy. However, the central mystery breaks immersion when the culprit blithely confesses to manslaughter for a 10-groschen bribe about a separate theft. While the choices work mechanically, the narrative flow of the confrontation feels unearned and rushed.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **56.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | William volunteering a full confession to murder when pressed solely about honey—especially when merely bribed with 10 groschen—makes zero character sense and ruins the plot's inherent tension. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | The 'quiet' path suffers a severe cross-branch journal bleed, claiming Henry spilled the truth when he actually withheld it. Beyond that, the secrets are properly gated. |
| **Voice & Journal Fluency** | **4 / 5** | Character voices are generally strong. William's swearing and Joseph's administrative arrogance fit KCD2 well, though Henry's casual 'Joseph' opener to a bailiff needs polishing. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Escheat law and estate honey administration are wonderfully grounded in real 1403 practices. A minor routine clash in the bio slightly hurts technical integration limits. |
| **Fun, Stakes & Agency** | **3 / 5** | The premise is solid and the law-vs-conscience angle is present, but the mystery is undercut by the target instantly unloading all his secrets upon a single, low-stakes interaction. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *A Watchful Eye*) | **`PARTIAL_DRIFT`** | The script drastically compresses the source story's tension. Instead of the widow identifying her son's friend as a thief and specifically tipping Henry off to her murder suspicions, Henry approaches the friend solely about honey, only for the friend to instantly confess to the murder. This ruins the deliberate dramatic reveal of the source material. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | The references to the Nové Hrady accounts of 1390-91 regarding the 'three threescore' escheat payment and the taxability of the hives are seamlessly and accurately integrated into the bailiff's dialogue and worldview. |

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

Both Joseph's and William's long bios contain garbled and truncated text bleeding over from design templates. Joseph's bio also claims he physically rides out to Maleshov daily, contradicting his KCD2 engine routine which strictly confines him to Pritoky fortress.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Joseph of Rabstein (`kpri_bailiff`) | bailiff | armed (~752g): clothes: Quilted coat; headwear: Hunting cap, Wanderer's hood; weapons: Knight's axe (axe) | **`UPDATE_BIO`** | Long bio and card contain trailing text from the previous quest; long bio claims he rides to Maleshov but his schedule restricts him to the fortress. |
| **target** | William (`kmal_man_6`) | varlet *(routine: houseman)* | labourer (~147g): clothes: Tunic; headwear: Coif, Narrow straw hat | **`UPDATE_BIO`** | Long bio contains a truncated sentence about his friendship with Maurice and abruptly cuts off. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.pay_yes` (P1.13, P4.13, P5.13): William blurts out a full confession to murdering Maurice when Henry only asks about stolen honey, even when merely bribed with 10 groschen (`pay_yes`). This is narratively absurd and contradicts his bio trait of clinging to his innocence.
  - **Option 1:** Rewrite all success branches (`pay_yes`, `persuade_yes`, etc.) to have William only confess to stealing the honey for a debt, leaving the murder unspoken.
  - **Option 2:** Redesign the quest to require Henry to first discover a murder clue before he can push William into a confession.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_quiet` (P8.15 - P8.17): The `quiet` path (where Henry refuses to reveal what William said) lacks a bespoke log and falls back to a generic completion that creates a severe epistemic bleed, falsely claiming Henry told Joseph the truth and was paid.
  - *Proposed Rewrite:* "I refused to tell Joseph what William's secret was. The bailiff dismissed me in a fury, but I kept the lad's secret."
- **[MINOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kpri_bailiff].long_bio` (npc_person.long_bio): Joseph's bio claims he physically rides out to Maleshov at midday, but his KCD2 routine firmly locks him to Pritoky fortress. It also contains trailing garbled text from a previous quest.
  - *Proposed Bio Update:* "Joseph of Rabstein wakes at first light in the draughty stone keep of Pritoky fortress. Before the sun clears the horizon, he is already seated at his oak writing desk, inspecting the ledgers by the light of a single tallow candle. His mornings are consumed by ink and parchment, verifying the tithes and rents owed by the souls under the fortress's direct administration. At midday, he receives field reports from Richard's farm at Malesov without leaving his desk. He taps his belt rhythmically with his forefinger as he counts the sheaves, a constant nervous habit. By dusk, he eats a sparse, hurried meal in the hall. He sleeps alone in a narrow chamber near the estate's iron-bound strongbox, keeping the heavy iron key on a thong around his neck. His deepest fear is the coming levy. With the King seized, Joseph knows a muster roll is imminent. He believes that if his estate ledgers show perfect order, the lord will deem him too valuable to send away."
- **[MINOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kmal_man_6].long_bio` (npc_person.long_bio): William's bio contains truncated and garbled text mid-sentence ('He became fast friends with Maurice, the ... breeches and avoids looking').
  - *Proposed Bio Update:* "William sleeps in the hayloft above Richard's stables at the farm known as Malesov cp. 3. He wakes before the cock crows, sliding down the wooden ladder to begin the morning chores. His hands are calloused from gripping pitchforks and hauling water buckets from the well. By midday, he is usually out in the fields or repairing the split-rail fences, taking his bread and cheese away from the main house. At dusk, he returns to groom the draught horses and lock the sheds. He goes out of his way to avoid the orchard and the beehives at the back of the property, at least when the sun is up. Three years ago, William arrived at Malesov looking for a wage. He desperately wants a small tenancy of his own to keep his name off the muster rolls. He became fast friends with Maurice, but the friendship ended in a fatal brawl over an unpaid debt. Now, he rubs his palms on his breeches and avoids looking anyone in the eye for more than a heartbeat. He swears by the saints constantly, using piety as a shield, unable to admit he murdered his friend."
- **[POLISH] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kpri_bailiff].card` (npc_person.card): Joseph's acting card directs him to ask a stranger to 'check on the woman three times to catch the thief' (the plot of the previous quest) rather than focusing on pressing William.
  - *Proposed Bio Update:* "You speak formally and use long words to keep the peasantry at a distance. Your mind is fixed on catching whoever is stealing the taxable honey from Bozhena's hives at Malesov. You know William the houseman is the culprit, but you are terrified of accusing your strongest worker and driving him away before the levy. You want a stranger to press him for the truth instead. When impatient, you tap a steady rhythm on your belt."
- **[POLISH] L06** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.opener` (P1.02): Henry greets the lord's bailiff simply as 'Joseph', which is overly familiar for a commoner. He should use an honorific.
  - *Proposed Rewrite:* "Master Joseph. You're drumming on your belt again. What's the matter?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Joseph of Rabstein"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["William"]
    Target -- "persuade" --> TurnIn["Return to Joseph of Rabstein"]
    Target -- "threaten" --> TurnIn["Return to Joseph of Rabstein"]
    Target -- "pay" --> TurnIn["Return to Joseph of Rabstein"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | William immediately blurts out a murder confession without Henry bringing up the death. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Shares the same implausible confession issue as the full path. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Shares the same implausible confession issue upon being threatened. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Shares the same implausible confession issue. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Narratively jarring that William sells a murder confession for 10 groschen. |
| `beat_fought` | Beat Target in Fistfight (`fought`) | `fought` | — | **MINOR_ISSUES** | Beating him extracts the confession, which is slightly more plausible but still rushed. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Logic holds up nicely; Joseph accepts a mundane lie and pays for it. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **BROKEN** | Epistemic bleed: the journal claims Henry told Joseph about the murder, completely contradicting the dialogue where Henry refused to tell. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Cleanly resolves the quest if William dies independently. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Functions correctly. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Joseph of Rabstein | `kpri_bailiff` | Pritoky | `(2251.9, 1802.4, 126.4)` | `#player:SetWorldPos({x=2251.9, y=1802.4, z=126.4})` |
| **target** | William | `kmal_man_6` | Malesov | `(594.5, 305.0, 110.4)` | `#player:SetWorldPos({x=594.5, y=305.0, z=110.4})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Joseph of Rabstein):** *"There you are. I have need of someone who can be discreet."*
2. **Pick Choice:** `"Joseph. You're drumming on your belt again. What's the matter?"` → **Henry:** *"Joseph. You're drumming on your belt again. What's the matter?"*
3. **Joseph of Rabstein:** *"If William is creeping around her farm, he must be stealing her honey. I must know why, but I can't ask without risking a valuable worker fleeing. Go to Malesov and press him for the truth. There's a few groschen in it for you."*
4. **Pick Choice:** `"Why are you so afraid of losing him?"` → **Henry:** *"Why are you so afraid of losing him?"*
5. **Joseph of Rabstein:** *"The King is seized and the muster is coming. I need the estate ledgers perfect, which means I need hands in the fields."*
6. **Pick Choice:** `"I'll go down to the farm and talk to him."` → **Henry:** *"I'll go down to the farm and talk to him."*
7. **Joseph of Rabstein:** *"Thank God. From this door, head south-west past the tavern towards the Malesov farm. You'll find him in the meadow just north-west of the stables."*
8. **HUD Objective:** `Get the truth of the honey from William.`
9. **Journal Entry:** *"The bailiff Joseph wants to know why William is stealing Bozhena's honey. He's afraid to ask himself in case the lad runs off, so I have to find William at the Malesov farm and press him for the truth."*
10. **Pick Choice:** `"Joseph sent me. He knows you're taking Bozhena's honey."` → **Henry:** *"Joseph sent me. He knows you're taking Bozhena's honey."*
11. **William:** *"Tell Joseph I haven't been near that orchard since Shrovetide, just as I've told everyone else."*
12. **Pick Choice:** `"If you don't tell me, the bailiff will come down here himself, and he won't be asking nicely."` → **Henry:** *"If you don't tell me, the bailiff will come down here himself, and he won't be asking nicely."*
13. **William:** *"Alright, yes! Maurice owed me coin and wouldn't pay. It was my knife that killed him, and I take the honey because I'm owed!"*
14. **Opening Greeting (Joseph of Rabstein):** *"Well? Have you been to Malesov and pressed William for an answer yet? I can't have a thief running amok on the estate."*
15. **Pick Choice:** `"He takes the honey for a debt Maurice owed him, and it was William's knife that killed the boy."` → **Henry:** *"He takes the honey for a debt Maurice owed him, and it was William's knife that killed the boy."*
16. **Joseph of Rabstein:** *"Sakra. Over a petty debt? And the killing was his doing... I must think on how to handle this. Here's a little something for your troubles."*
17. **Journal Entry:** *"I talked William into confessing about Maurice's debt and the fatal scuffle, and reported the truth to Bailiff Joseph for my silver."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Joseph. You're drumming on your belt again. What…"` → `"I'll go down to the farm and talk to him."` → `"Joseph sent me. He knows you're taking Bozhena's…"` → `"If you don't tell me, the bailiff will come down…"` → `"He takes the honey for a debt Maurice owed him, …"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Joseph. You're drumming on your belt again. What…"` → `"Why are you so afraid of losing him?"` → `"I'll go down to the farm and talk to him."` → `"Joseph sent me. He knows you're taking Bozhena's…"` → `"If you don't tell me, the bailiff will come down…"` → `"Joseph sent me. He knows you're taking Bozhena's…"` → `"Tell me the truth, or I'll beat it out of you ri…"` → `"He takes the honey for a debt Maurice owed him, …"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Joseph. You're drumming on your belt again. What…"` → `"Why are you so afraid of losing him?"` → `"I'll go down to the farm and talk to him."` → `"Joseph sent me. He knows you're taking Bozhena's…"` → `"Tell me the truth, or I'll beat it out of you ri…"` → `"He takes the honey for a debt Maurice owed him, …"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Joseph. You're drumming on your belt again. What…"` → `"Why are you so afraid of losing him?"` → `"I'll go down to the farm and talk to him."` → `"Joseph sent me. He knows you're taking Bozhena's…"` → `"Here's a few groschen. Now tell me what's really…"` → `"He takes the honey for a debt Maurice owed him, …"`
- **`beat_fought`** (Beat Target in Fistfight (`fought`)): `"Joseph. You're drumming on your belt again. What…"` → `"Why are you so afraid of losing him?"` → `"I'll go down to the farm and talk to him."` → `"I had to beat it out of him. He takes the honey …"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Joseph. You're drumming on your belt again. What…"` → `"Why are you so afraid of losing him?"` → `"I'll go down to the farm and talk to him."` → `"He says he's just stealing it because he's hungr…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Joseph. You're drumming on your belt again. What…"` → `"Why are you so afraid of losing him?"` → `"I'll go down to the farm and talk to him."` → `"Joseph sent me. He knows you're taking Bozhena's…"` → `"If you don't tell me, the bailiff will come down…"` → `"I talked to him, but I'm not going to tell you w…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Joseph. You're drumming on your belt again. What…"` → `"I'll go down to the farm and talk to him."` → `"William is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Joseph. You're drumming on your belt again. What…"` → `"Why are you so afraid of losing him?"` → `"I'll go down to the farm and talk to him."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 0305400cfec7
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 0305400cfec7 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 0305400cfec7 --all-paths
```

