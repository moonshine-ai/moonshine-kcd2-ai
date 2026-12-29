# Hard Nut to Crack (`57541a40d029`) — Score: **90.3 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Hard Nut to Crack* (`walnuts-on-the-road`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `6` (`11/19` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A grounded, authentic KCD2 retrieve quest with an excellent domestic hook, flawless voice work, and a clever use of off-screen hospitality as a reward. The quest successfully adapts its primary historical source (a 1417 highway robbery involving scattered walnuts), although minor bio discrepancies regarding the target's weapon (crossbow vs. longbow) and the giver's daily schedule require clean-up.

**Player Experience:** Very satisfying. The player encounters an injured, whining pedlar who paints a vivid picture of a petty extortionist. Confronting the unrepentant soldier William feels entirely natural to the 1403 Bohemia setting, offering the player a standard suite of retrieve options (persuade, threaten, pay) with pitch-perfect dialogue that avoids lecturing.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **90.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Simple, clear causality. The economic transaction (a toll paid via a stolen knife) is highly plausible for a corrupt garrison soldier. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | No knowledge leaks across paths. Freeform opinions accurately reflect the pre-quest status of a victim and his mugger without breaking the quest logic. |
| **Voice & Journal Fluency** | **5 / 5** | Exceptional Henry and NPC voice. Phrases like 'scarred bastard', 'Sakra', and William's cynical justifications capture the world's tone perfectly. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Nails the domestic stakes and off-screen hospitality rule ('a meal and the fire, whenever you want it' without a broken item reward). Follows all KCD2 limits. |
| **Fun, Stakes & Agency** | **4 / 5** | A classic, well-executed favor quest. While it lacks a massive twist, the sharp dialogue and satisfying confrontation make it highly engaging for its tier. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Hard Nut to Crack*) | **`SYMPATHETIC`** | Beautifully adapts the specific, humiliating detail of scattered walnuts from the source story, condensing the narrative into a tight confrontation with a corrupt guard over a sentimental knife. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Directly leverages the 1417 Jihlava execution record of a pedlar robbed of half a kopa and his walnuts, alongside the 1408 Corrector of the clergy account of a scarred thief. The engine-mandated substitution of a longbow for a crossbow is a reasonable adaptation, though it creates minor bio inconsistencies. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Both characters have bios that clash slightly with their KCD2 engine realities. Andreas claims to wander the Kolin road all day, but his routine keeps him doing woodwork at the Miskowitz tavern. William's bio mentions a crossbow, but his engine loadout has a longbow, and he claims to patrol the roads full-time despite being a static guard at the Italian Court.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Andreas (`kmis_man_33`) | villager | villager_or_trade (~377g): clothes: Merchant's coat; headwear: Coif, Pointy cap; weapons: Spiked bludgeon (mace) | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |
| **target** | William (`kkut_closedCastle_vlasskyDvur_10`) | soldier | armed (~13129g): armour: Simple brigandine, Silesian brigandine sleeves, Short gambeson; clothes: Ordinary coat with crest; headwear: Open bascinet; weapons: Elm longbow (bow), Burgher's hunting sword (hunting_sword) | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MINOR] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kmis_man_33].self_account` (npc_person[kmis_man_33].self_account): Andreas's bio says he walks the Kolin road from sunrise to dusk, but his engine routines have him doing woodwork and milling at the Miskowitz tavern all day.
  - *Proposed Bio Update:* "I'm a pedlar, lad, but my knees have finally given out. I used to walk the Kolin road from sunrise to dusk, but now I'm stuck carving spoons here at the Miskowitz tavern just to afford my ale. I'm trying to scrape together enough coin to buy a hand-cart so I can get back out there without carrying a basket."
- **[MINOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_closedCastle_vlasskyDvur_10].self_account` (npc_person[kkut_closedCastle_vlasskyDvur_10].self_account): William's self_account says his primary activity is patrolling the Kolin road, but his routine_day_target places him as a static guard at the Italian Court in Kuttenberg.
  - *Proposed Bio Update:* "I'm a soldier of the Kuttenberg garrison, friend. I stand guard at the Italian Court, but when they send us to patrol the Kolin road, we make sure the watch gets its due. Before the levy, I was pulling rocks out of the dirt on a farm near Miskowitz. I took the oath for the pay, but a man has to look out for his own purse."
- **[POLISH] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_closedCastle_vlasskyDvur_10:garrison_duty].text` (npc_knowledge[kkut_closedCastle_vlasskyDvur_10:garrison_duty].text): William's knowledge says he uses a 'crossbow' (mirroring the historical record), but his engine loadout has an 'Elm longbow', which Andreas correctly cites in dialogue.
  - *Proposed Bio Update:* "I left the farm dirt behind when the levy was raised. The king's pay is nothing but a promise, but a man with a longbow and a badge can make his own wages on the road. We keep the peace, and the peace pays us."
- **[POLISH] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kmis_man_33->kkut_closedCastle_vlasskyDvur_10].text` (npc_opinion[kmis_man_33->kkut_closedCastle_vlasskyDvur_10].text): Andreas's freeform opinion references a crossbow, clashing with the longbow in his dialogue and William's engine loadout.
  - *Proposed Bio Update:* "He's a scarred bastard who hides behind a longbow and calls himself the law. He robbed me blind on the Kolin road, and if I had half a spine I'd gut him myself."
- **[POLISH] L05** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.open` (npc_quest_lines.open): If Henry fails persuasion, the conversation node resets, and Henry repeats the long, verbatim opener 'I'm here for the horn-handled knife you took from the pedlar Andreas,' making him sound robotic.
  - *Proposed Rewrite:* "About that horn-handled knife you took from the pedlar."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth flow from offer to persuasion resolution. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | No missing context when skipping optional questions. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Slight dialogue stitching hiccup where Henry and William repeat their opening lines verbatim when the conversation restarts. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threat works cleanly and fits William's cowardly bully persona. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Bribery is perfectly justified by the mercenary nature of the target. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard shrug and dry journal update. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Andreas | `kmis_man_33` | Miskowitz | `(1538.8, 2049.7, 149.6)` | `#player:SetWorldPos({x=1538.8, y=2049.7, z=149.6})` |
| **target** | William | `kkut_closedCastle_vlasskyDvur_10` | Kuttenberg | `(3096.0, 610.0, 0.0)` | `#player:SetWorldPos({x=3096.0, y=610.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Andreas):** *"Sakra, I can't even sit without my knees screaming. And now I haven't even got my knife to cut a bit of cheese..."*
2. **Pick Choice:** `"You look like you're in pain. And what's this about a knife?"` → **Henry:** *"You look like you're in pain. And what's this about a knife?"*
3. **Andreas:** *"That scarred bastard William stopped me on the Kolin road. Took my purse, kicked my basket, and scattered my walnuts into the mud for a laugh! But worse, he stole my father's horn-handled knife. Get the knife back, lad, and I'll give you a hot meal and a spot by the fire."*
4. **Pick Choice:** `"Why didn't you try to stop him?"` → **Henry:** *"Why didn't you try to stop him?"*
5. **Andreas:** *"Stop a garrison soldier with a longbow? Are you mad? He'd have put an arrow in me for looking at him wrong."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Andreas:** *"Sakra, thank you. You'll find him in Kuttenberg, usually strutting around near the Italian Court by day. Just head east from here and follow the road."*
8. **HUD Objective:** `Get Andreas's horn-handled knife back from William.`
9. **Journal Entry:** *"Andreas wants his father's knife back from William, a scarred soldier from the Kuttenberg garrison. I should be able to find him around the Italian Court by day."*
10. **Pick Choice:** `"I'm here for the horn-handled knife you took from the pedlar Andreas."` → **Henry:** *"I'm here for the horn-handled knife you took from the pedlar Andreas."*
11. **William:** *"He didn't have enough for the toll, so I took the knife. It's a good blade, cuts my meat just fine. Why should I give it back?"*
12. **Pick Choice:** `"It belonged to his dead father. He's got nothing else. Just give it here."` → **Henry:** *"It belonged to his dead father. He's got nothing else. Just give it here."*
13. **William:** *"Fine, take it. Bloody pedlar probably couldn't even use it right anyway."*
14. **Journal Entry:** *"I have the knife from William. I should take it back to Andreas."*
15. **Opening Greeting (Andreas):** *"Please tell me you've found William and got my father's knife back. I feel naked without it, sakra."*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Andreas:** *"You got it! My father's blade. Sakra, thank you, lad. You've earned that meal and the fire, whenever you want it."*
18. **Journal Entry:** *"I managed to talk William into returning the horn-handled knife and brought it back to Andreas."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're in pain. And what's this ab…"` → `"I'll help you."` → `"I'm here for the horn-handled knife you took fro…"` → `"It belonged to his dead father. He's got nothing…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're in pain. And what's this ab…"` → `"Why didn't you try to stop him?"` → `"I'll help you."` → `"I'm here for the horn-handled knife you took fro…"` → `"It belonged to his dead father. He's got nothing…"` → `"I'm here for the horn-handled knife you took fro…"` → `"Hand it over, or I'll show you what a real beati…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're in pain. And what's this ab…"` → `"Why didn't you try to stop him?"` → `"I'll help you."` → `"I'm here for the horn-handled knife you took fro…"` → `"Hand it over, or I'll show you what a real beati…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look like you're in pain. And what's this ab…"` → `"Why didn't you try to stop him?"` → `"I'll help you."` → `"I'm here for the horn-handled knife you took fro…"` → `"How about I give you some silver for your troubl…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're in pain. And what's this ab…"` → `"Why didn't you try to stop him?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 57541a40d029
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 57541a40d029 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 57541a40d029 --all-paths
```

