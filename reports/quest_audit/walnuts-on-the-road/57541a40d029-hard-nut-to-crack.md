# Hard Nut to Crack (`57541a40d029`) — Score: **64.2 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Hard Nut to Crack* (`walnuts-on-the-road`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`11/19` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully captures the grounded, everyday stakes of KCD2 by focusing on a pedlar's sentimental attachment to his late father's knife, supported by solid period details and character voices. However, a major structural bug in the coercion failure path breaks the narrative logic by granting the player the knife even after they fail to intimidate the holder. Additionally, the signature 'walnut' detail from the source story is missing from the spoken dialogue.

**Player Experience:** Players will enjoy a straightforward, low-stakes dispute with multiple valid approaches (persuade, threaten, pay). The dialogue is punchy and characterful, especially William's pragmatic defense of his toll-taking. However, if the player attempts to threaten William and fails, the scene immediately glitches to Henry possessing the knife without a fight, breaking immersion and causing the final journal to lie about what happened.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **64.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The core setup is highly plausible and the offscreen hospitality reward fits the world perfectly. However, the broken transition on the failed threaten branch undermines the cause-and-effect of the scene. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | A critical flaw in the threaten failure path causes Henry to magically acquire the knife despite William's spoken refusal, and the journal falsely logs it as a successful intimidation. |
| **Voice & Journal Fluency** | **4 / 5** | Excellent class voices: William is appropriately threatening and Andreas sounds like a genuine aggrieved peasant. Minor deductions for missing a contextual walk-up greeting and using a generic opener. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Perfect alignment with the narrative bible. Low stakes, grounded domestic items (a horn-handled knife), landmark-based directions, and the 'giver dead' log has the exact required brand of dry gallows humor. |
| **Fun, Stakes & Agency** | **4 / 5** | A nice, tight micro-quest with multiple valid skill approaches and a compelling emotional hook regarding the father's knife. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Hard Nut to Crack*) | **`PARTIAL_DRIFT`** | While the core robbery and the sentimental knife are intact, the quest drops the pedlar's obsessive complaining about his spilled walnuts from the dialogue entirely, even though it is the title of the quest and the primary hook of the source story. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Faithfully adapts the Jihlava execution record of the robbed pedlar and the Kolin road setting. Mentions of the crossbow, the scarred face, and the toll abuse by garrison soldiers fit 1403 Bohemia perfectly. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): `beat` on the bandit with `SoulUnconsciousTrigger`, or `retrieve` of the knife item from his inventory by pay / steal / threaten. The camp is an existing one. If the pedlar is a wayfarer his routine may carry him off, so the giver-gone log matters here.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Jihlava execution records (#4713)** (*Direct Bohemian Archival Record*, 1417 · Blížkovice (Blyzkowiczy)): Under torture, it is confessed that the gang robbed a peddler behind Blížkovice, taking half a kopa of coins and scattering his walnuts across the road. They were accompanied by Syman, who used to live at Dobeš's and carried a crossbow.
  - *Citation:* Hoffmann, František, Archiv český, čili, Staré písemné památky české i moravské sebrané z archivů domácích i cizích. Díl XXXVIII. Popravčí a psanecké zápisy jihlavské z let 1405-1457 (2000), p. 59 [Record #4713]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1326?lpage=59) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1326/97.jpg)
  - *Primary Excerpt (trans.):* "Behind Blížkovice they took from one Krosnař [basket-maker/peddler] a half kopa of haléře [coins] and scattered his walnuts for him. And with them there was Syman, who used to live at Dobeš's. And who [had] a crossbow"
- **Corrector of the clergy 1407–10 (#3527)** (*Direct Bohemian Archival Record*, 1408 · Přelouč; Humpolec (ecclesia circa Przelucz; Humpolecz)): Johannes stole a chalice from a church near Přelouč with an accomplice named Michael Archangelus Piknosus, who had a facial scar and a missing finger. They sold the chalice to the notary of the lord of Humpolec.
  - *Citation:* Adámek, Jan, Archiv český XLIII. Acta correctoris cleri civitatis et diocesis Pragensis annis 1407-1410 comparata (2018), p. 183 [Record #3527]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1323?lpage=183) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1323/223.jpg)
  - *Primary Excerpt (trans.):* "Also with Michael Archangelus Piknosus, who has a scar on his face and is lacking one finger, in a church around Přelouč [they received] one chalice, which he sold to the notary at that time of the lord of Humpolec."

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
            <h3>Jihlava execution records (#4713)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1417 · Blížkovice (Blyzkowiczy)</p>
          <p>Under torture, it is confessed that the gang robbed a peddler behind Blížkovice, taking half a kopa of coins and scattering his walnuts across the road. They were accompanied by Syman, who used to live at Dobeš&#x27;s and carried a crossbow.</p>
          <blockquote class="source-quote">&ldquo;Behind Blížkovice they took from one Krosnař [basket-maker/peddler] a half kopa of haléře [coins] and scattered his walnuts for him. And with them there was Syman, who used to live at Dobeš&#x27;s. And who [had] a crossbow&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hoffmann, František, Archiv český, čili, Staré písemné památky české i moravské sebrané z archivů domácích i cizích. Díl XXXVIII. Popravčí a psanecké zápisy jihlavské z let 1405-1457 (2000), p. 59 [Record #4713].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1326?lpage=59" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1326/97.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Corrector of the clergy 1407–10 (#3527)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1408 · Přelouč; Humpolec (ecclesia circa Przelucz; Humpolecz)</p>
          <p>Johannes stole a chalice from a church near Přelouč with an accomplice named Michael Archangelus Piknosus, who had a facial scar and a missing finger. They sold the chalice to the notary of the lord of Humpolec.</p>
          <blockquote class="source-quote">&ldquo;Also with Michael Archangelus Piknosus, who has a scar on his face and is lacking one finger, in a church around Přelouč [they received] one chalice, which he sold to the notary at that time of the lord of Humpolec.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Adámek, Jan, Archiv český XLIII. Acta correctoris cleri civitatis et diocesis Pragensis annis 1407-1410 comparata (2018), p. 183 [Record #3527].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1323?lpage=183" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1323/223.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.threaten_no` (P3.14 - P3.15): When the threaten check fails (threaten_no), William refuses to hand over the knife. However, the dialog immediately ends and the state jumps to log_handed, acting as if Henry received the knife, and the final journal claims Henry successfully threatened him.
  - **Option 1:** Correct the Skald graph so threaten_no properly fails the dialog and forces the player to fight or steal the knife offscreen.
  - **Option 2:** Add a beat resolution branch in the dialog and a specific log_completed_beat journal entry for taking it by force.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[POLISH] L02** (source_fidelity) at `npc_quest_text.offer` (P1.02): The source story (and quest description) highlights that the pedlar is most vocal about his scattered walnuts, but Andreas never mentions them in his actual dialogue.
  - *Proposed Rewrite:* "That scarred bastard William took my purse on the road, scattered my walnuts in the dirt just for a laugh, and stole my father's horn-handled knife. It cut every loaf we ate. Get it back, lad, and I'll give you a hot meal and a spot by the fire."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up greet_offer sequence is missing, leaving the giver silent before the choice menu opens.
  - *Proposed Rewrite:* "<sighs> My poor knee... and my walnuts all over the mud... What a bloody miserable day."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses a generic opener instead of contextually reacting to the giver's visible distress.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're in a bad way. What happened to you?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Andreas"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["William"]
    Target -- "persuade" --> TurnIn["Return to Andreas"]
    Target -- "threaten" --> TurnIn["Return to Andreas"]
    Target -- "pay" --> TurnIn["Return to Andreas"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean exposition and a logical, satisfying persuasion check. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Safely skips the crossbow exposition without creating plot holes or epistemic breaks. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Failing the threaten check immediately grants the item and logs a success, skipping the necessary combat or steal resolution. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threaten success properly resolves the conflict in character. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Payment branch works logically and highlights Henry's soft heart. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Properly handles Henry voluntarily walking away from the quest. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Andreas | `kmis_man_33` | Miskowitz | `(1538.8, 2049.7, 149.6)` | `#player:SetWorldPos({x=1538.8, y=2049.7, z=149.6})` |
| **target** | William | `kkut_closedCastle_vlasskyDvur_10` | Kuttenberg | `(3100.1, 599.3, 49.9)` | `#player:SetWorldPos({x=3100.1, y=599.3, z=49.9})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Andreas:** *"That scarred bastard William took my purse on the road and stole my father's horn-handled knife. It cut every loaf we ate. Get it back, lad, and I'll give you a hot meal and a spot by the fire."*
3. **Pick Choice:** `"Why didn't you try to stop him?"` → **Henry:** *"Why didn't you try to stop him?"*
4. **Andreas:** *"Stop a garrison soldier with a crossbow? Are you mad? He'd have put a bolt in me for looking at him wrong."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Andreas:** *"Sakra, thank you. You'll find him in Kuttenberg, usually strutting around near the Italian Court by day. Just head east from here and follow the road."*
7. **HUD Objective:** `Get Andreas's horn-handled knife back from William.`
8. **Journal Entry:** *"Andreas wants his father's knife back from William, a scarred soldier from the Kuttenberg garrison. I should be able to find him around the Italian Court by day."*
9. **Pick Choice:** `"I'm here for the horn-handled knife you took from the pedlar Andreas."` → **Henry:** *"I'm here for the horn-handled knife you took from the pedlar Andreas."*
10. **William:** *"He didn't have enough for the toll, so I took the knife. It's a good blade, cuts my meat just fine. Why should I give it back?"*
11. **Pick Choice:** `"It belonged to his dead father. He's got nothing else. Just give it here."` → **Henry:** *"It belonged to his dead father. He's got nothing else. Just give it here."*
12. **William:** *"Fine, take it. Bloody pedlar probably couldn't even use it right anyway."*
13. **Journal Entry:** *"I have the knife from William. I should take it back to Andreas."*
14. **Opening Greeting (Andreas):** *"Please tell me you've found William and got my father's knife back. I feel naked without it, sakra."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Andreas:** *"You got it! My father's blade. Sakra, thank you, lad. You've earned that meal and the fire, whenever you want it."*
17. **Journal Entry:** *"I managed to talk William into returning the horn-handled knife and brought it back to Andreas."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm here for the horn-handled knife you took fro…"` → `"It belonged to his dead father. He's got nothing…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why didn't you try to stop him?"` → `"I'll help you."` → `"I'm here for the horn-handled knife you took fro…"` → `"It belonged to his dead father. He's got nothing…"` → `"Hand it over, or I'll show you what a real beati…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why didn't you try to stop him?"` → `"I'll help you."` → `"I'm here for the horn-handled knife you took fro…"` → `"Hand it over, or I'll show you what a real beati…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why didn't you try to stop him?"` → `"I'll help you."` → `"I'm here for the horn-handled knife you took fro…"` → `"How about I give you some silver for your troubl…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why didn't you try to stop him?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 57541a40d029
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 57541a40d029 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 57541a40d029 --all-paths
```

