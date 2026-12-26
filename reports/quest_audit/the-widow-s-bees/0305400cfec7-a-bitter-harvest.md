# A Bitter Harvest (`0305400cfec7`) — Score: **31.9 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Watchful Eye* (`the-widow-s-bees`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`14/22` scripted sequences covered)
- **Follows**: `10643da73ae6` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully executes the 'ask' mechanic but suffers from a catastrophic narrative escalation. In the source story, William was cleared of Maurice's murder by an inquest, and the stakes revolve purely around him stealing honey to recoup a petty debt while Bozhena unjustly suspects him. Here, William casually confesses to the actual murder over a 10-groschen bribe or a basic speech check, and the Bailiff reacts to this capital crime by handing Henry pocket change and saying he'll 'think on how to handle this.' This completely shatters the grounded KCD2 tone and historical plausibility. Additionally, the Skald graph contains a major epistemic bug where failing the threaten check (`threaten_no`) incorrectly routes directly into the success journal (`log_told`).

**Player Experience:** Players will experience severe tonal whiplash. Henry talks to a peasant who cheerfully admits to a brutal murder just because Henry asked nicely, and then the local magistrate (the Bailiff) essentially ignores the homicide to focus on the stolen honey. It feels like a placeholder script rather than a living world. Furthermore, players who fail the threaten check will magically receive the confession in their journal anyway due to a graph logic error, breaking immersion entirely.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **15.5** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **31.9** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The causal chain breaks down completely when a petty theft investigation escalates into a casual murder confession that both Henry and the Bailiff treat as a minor administrative nuisance. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | A failed `threaten_no` skill check incorrectly routes directly into the success state `log_told`, granting the player unearned knowledge of the theft's motive. |
| **Voice & Journal Fluency** | **3 / 5** | Joseph lacks his defining formal vocabulary in the offer, and William misses his saintly oaths. Henry's dialogue openers are also generic placeholders. |
| **1403 Bohemia & Bible Fit** | **3 / 5** | The setup respects period estate law, but the resolution violates the 'grounded and domestic' rule by treating a confessed homicide like a stolen horseshoe. |
| **Fun, Stakes & Agency** | **3 / 5** | The premise of playing proxy investigator for a Bailiff afraid of losing a worker is solid, but the absurd murder confession ruins the payoff. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *A Watchful Eye*) | **`PARTIAL_DRIFT`** | The quest retains the core premise of William taking honey for a debt, but completely derails the tone and stakes by having William casually confess to Maurice's murder. In the source story, William was cleared by the inquest, and the tension is that Bozhena suspects him unjustly while he just wants his coin. Having him be a confessed murderer ruins the small-stakes nature of the trouble. |
| **Primary Historical Grounding** (`4` linked sources) | **`MINOR_SLIP`** | While the estate economics (escheat, taxable hives, ledgers, muster) are well-placed and faithful to the Nové Hrady accounts, a bailiff's reaction to a direct confession of homicide would not be a mild shrug and a 10-groschen tip. Murder was a capital crime requiring immediate arrest, not 'thinking on how to handle this'. |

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

- **[MAJOR] L10** (epistemic) at `npc_quest_lines.threaten_no` (P3.14): The graph incorrectly routes the failure node `threaten_no` directly into the success state `log_told`, allowing the player to report the truth without succeeding the skill check.
  - **Option 1:** Fix the Skald graph so `threaten_no` routes to a failure state or initiates a brawl without granting the secret.
  - **Option 2:** Rename the node and rewrite it to be a reluctant concession if it is intended to grant the secret upon success.

### B. Auto-Fixable by Model Pass (`9` issues)

- **[BLOCKER] L04** (narrative_sense) at `npc_quest_lines.persuade_yes` (P1.12): William casually confesses to murder for a simple speech check, violating the source story (where he was cleared) and escalating the stakes absurdly.
  - *Proposed Rewrite:* "By all the saints, keep your voice down! Yes, I take it. Maurice owed me two groschen before he got himself stabbed, and his mother won't pay. But I didn't kill him, whatever she says!"
- **[BLOCKER] L05** (narrative_sense) at `npc_quest_lines.threaten_yes` (P4.12): William confesses to murder under threat, completely derailing the small-stakes nature of the trouble.
  - *Proposed Rewrite:* "Holy Mother of God, alright! I take the honey! Maurice owed me for a wager before that stranger knifed him. The bailiff cleared me of the killing, so I'm just taking what's mine!"
- **[BLOCKER] L06** (narrative_sense) at `npc_quest_lines.pay_yes` (P5.12): William confesses to murder for a 10-groschen bribe, which is highly implausible.
  - *Proposed Rewrite:* "By St. Peter... fine. Maurice owed me silver. Everyone knows the inquest cleared me of his murder, so I'm just taking the honey to get my coin back."
- **[BLOCKER] L07** (narrative_sense) at `npc_quest_lines.report` (P1.15): Henry reports a murder confession to the Bailiff as if it's a minor detail.
  - *Proposed Rewrite:* "He's taking the honey to cover a debt Maurice owed him. He's terrified you'll think he killed the boy over it, though."
- **[BLOCKER] L08** (narrative_sense) at `npc_quest_text.thanks` (P1.16): The Bailiff reacts to a murder confession with a mild shrug and a 10-groschen tip. He should react to the theft instead.
  - *Proposed Rewrite:* "A debt? Damn it. My inquest already proved a vagrant killed the boy, but I cannot have William taking the estate's honey as payment. I shall have to discipline him. Here is your coin."
- **[BLOCKER] L09** (narrative_sense) at `npc_quest_lines.log_told` (P1.13): The log claims William admitted his knife killed the boy, perpetuating the murder confession error.
  - *Proposed Rewrite:* "William finally spat it out. He's stealing the honey to cover a debt Maurice owed him, though he swears by all the saints he had nothing to do with the boy's murder."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu).
  - *Proposed Rewrite:* "You there! Come here, I have a matter requiring discretion."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses generic fallback `opener` instead of reacting to the giver's demeanour or hook (tapping his belt).
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You were tapping your belt. Is something troubling you, Bailiff?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (M03): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — `ask` quest has no custom Henry `accept` line.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll go to Malesov and see what he has to say."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Joseph of Rabstein"]) --> Offer["Offer (ask)"]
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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | William casually confesses to murder; Bailiff treats it as a minor annoyance. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Murder confession absurdity remains. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Failed threaten check (threaten_no) incorrectly grants the success journal (log_told). |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **BROKEN** | Murder confession absurdity remains. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Confesses to murder for a 10-groschen bribe. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Lie path is logically sound. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Quiet path resolves appropriately. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Dead target fallback works cleanly. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Abandon path works. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Joseph of Rabstein | `kpri_bailiff` | Pritoky | `(2251.9, 1802.4, 126.4)` | `#player:SetWorldPos({x=2251.9, y=1802.4, z=126.4})` |
| **target** | William | `kmal_man_6` | Malesov | `(594.5, 305.0, 110.4)` | `#player:SetWorldPos({x=594.5, y=305.0, z=110.4})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Joseph of Rabstein:** *"If William is creeping around her farm, he must be stealing her honey. I must know why, but I can't ask without risking a valuable worker fleeing. Go to Malesov and press him for the truth. There's a few groschen in it for you."*
3. **Pick Choice:** `"Why are you so afraid of losing him?"` → **Henry:** *"Why are you so afraid of losing him?"*
4. **Joseph of Rabstein:** *"The King is seized and the muster is coming. I need the estate ledgers perfect, which means I need hands in the fields."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Joseph of Rabstein:** *"Thank God. From this door, head south-west past the tavern towards the Malesov farm. You'll find him in the meadow just north-west of the stables."*
7. **HUD Objective:** `Get the truth of the honey from William.`
8. **Journal Entry:** *"The bailiff Joseph wants to know why William is stealing Bozhena's honey. He's afraid to ask himself in case the lad runs off, so I have to find William at the Malesov farm and press him for the truth."*
9. **Pick Choice:** `"Joseph sent me. He knows you're taking Bozhena's honey."` → **Henry:** *"Joseph sent me. He knows you're taking Bozhena's honey."*
10. **William:** *"Tell Joseph I haven't been near that orchard since Shrovetide, just as I've told everyone else."*
11. **Pick Choice:** `"If you don't tell me, the bailiff will come down here himself, and he won't be asking nicely."` → **Henry:** *"If you don't tell me, the bailiff will come down here himself, and he won't be asking nicely."*
12. **William:** *"Alright, yes! Maurice owed me coin and wouldn't pay. It was my knife that killed him, and I take the honey because I'm owed!"*
13. **Journal Entry:** *"William finally spat it out. He's stealing the honey to cover a debt Maurice owed him, and he admitted it was his knife that killed the boy."*
14. **Opening Greeting (Joseph of Rabstein):** *"Well? Have you been to Malesov and pressed William for an answer yet? I can't have a thief running amok on the estate."*
15. **Pick Choice:** `"He takes it for a debt Maurice owed him. Also, William was the one who drew the knife that night."` → **Henry:** *"He takes it for a debt Maurice owed him. Also, William was the one who drew the knife that night."*
16. **Joseph of Rabstein:** *"Sakra. Over a petty debt? And the killing was his doing... I must think on how to handle this. Here's a little something for your troubles."*
17. **Journal Entry:** *"I told Joseph that William is taking the honey for a debt and that he killed Maurice. The bailiff paid me and said he would have to think on it."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Joseph sent me. He knows you're taking Bozhena's…"` → `"If you don't tell me, the bailiff will come down…"` → `"He takes it for a debt Maurice owed him. Also, W…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why are you so afraid of losing him?"` → `"I'll help you."` → `"Joseph sent me. He knows you're taking Bozhena's…"` → `"If you don't tell me, the bailiff will come down…"` → `"Tell me the truth, or I'll beat it out of you ri…"` → `"He takes it for a debt Maurice owed him. Also, W…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why are you so afraid of losing him?"` → `"I'll help you."` → `"Joseph sent me. He knows you're taking Bozhena's…"` → `"Tell me the truth, or I'll beat it out of you ri…"` → `"He takes it for a debt Maurice owed him. Also, W…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why are you so afraid of losing him?"` → `"I'll help you."` → `"Joseph sent me. He knows you're taking Bozhena's…"` → `"Here's a few groschen. Now tell me what's really…"` → `"He takes it for a debt Maurice owed him. Also, W…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why are you so afraid of losing him?"` → `"I'll help you."` → `"He says he's just stealing it because he's hungr…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why are you so afraid of losing him?"` → `"I'll help you."` → `"Joseph sent me. He knows you're taking Bozhena's…"` → `"If you don't tell me, the bailiff will come down…"` → `"I talked to him, but I'm not going to tell you w…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"William is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why are you so afraid of losing him?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 0305400cfec7
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 0305400cfec7 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 0305400cfec7 --all-paths
```

