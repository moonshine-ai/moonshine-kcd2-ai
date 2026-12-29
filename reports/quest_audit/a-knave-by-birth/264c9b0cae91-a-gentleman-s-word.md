# A Gentleman's Word (`264c9b0cae91`) — Score: **63.5 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Gentleman's Word* (`a-knave-by-birth`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `7` (`14/23` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest is a functional 'retrieve' with a full suite of resolution options (pay, persuade, threaten, broker). However, it suffers from several epistemic breaks: the target fails to actually demand the 30 groschen debt in his dialogue before Henry offers to pay it, and the post-quest NPC knowledge topics are incorrectly written as if the quest is still ongoing. The stitching between the walk-up hook and Henry's opener is also disconnected.

**Player Experience:** Players will enjoy the varied ways to deal with the stubborn scribe, from brokering an apology to paying the debt. The dialogue mostly captures the haughty nobleman and the meticulous tradesman well. However, observant players will notice Henry paying a debt the scribe didn't explicitly ask for, and the narrative misses the fun twist from the source story about the letter potentially being a forgery.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **20.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **63.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The branching logic works and the dispute is clear, but the 'broker' path implies Erhard considers the debt paid via an apology in a slightly confusing way, and the 'pay' path lacks setup. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Henry offers to pay a debt that Erhard hasn't mentioned in the quest dialogue, and the post-quest knowledge topics are temporally broken. |
| **Voice & Journal Fluency** | **3 / 5** | The stitching between the walk-up hook and Henry's opener is highly disconnected. Some completed journal logs abruptly stop before mentioning the hand-in and reward. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent use of mundane stakes, class-appropriate voice (the haughty noble vs the clipped tradesman), and correct terminology like 'groschen' and 'Italian Court'. |
| **Fun, Stakes & Agency** | **3 / 5** | The multiple paths are good, but dropping the source story's twist about the forged letter makes the scribe's motivation purely financial, which is less compelling. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *A Gentleman's Word*) | **`PARTIAL_DRIFT`** | The core dispute over the unpaid fee is intact, but the scene completely drops the scribe's claim that the letter is a recent forgery (newer than the seal), which flattens the dispute into a simple debt collection rather than a question of authentic lineage. It also lacks the alternative hand-in to the insulting rival. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The references to the Italian Court, scribal fees for copies, Michaelmas, and public insults to lineage align well with the provided archival records and 1403 Kuttenberg setting. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `retrieve` of a custom letter from the scribe with all four paths, then a `deliver` whose destination Henry chooses. The letter can carry a few lines of real text and a forged look if the scribe is right; that fact is fixed at generation and only the completed logs know it. No duel.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Royal registers 1361–1480 (#7056)** (*Direct Bohemian Archival Record*, 1405 · Bohemia / Moravia): Kuneš of Olbramovice publicly defames Vaník, calling him a knave and claiming he is not of noble birth.
  - *Citation:* Sedláček, August, Zbytky register králů římských a českých z let 1361-1480 (1914), p. 73 [Record #7056]. — [Primary Edition](https://www.rbmonline.cz/portal/book/215?lpage=73) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/215/73.jpg)
  - *Primary Excerpt (trans.):* "because Kuneš z Olbramovic publicly accused him of knavery and that he supposedly does not come from a squirely family"
- **Jičín town court 1362–1407 (#5851)** (*Direct Bohemian Archival Record*, 1396 · Hradec Králové (Grecz Regine)): Adamecz, a citizen of Hradec Králové, formally declares a final, uncoerced settlement of his disputes with the mayor and other townsmen, dropping all lawsuits he had initiated in the district's land tables.
  - *Citation:* Menčík, Ferdinand, Soudní kniha města Jičína : od roku 1362 do roku 1407 / Liber iudicii civitatis Jičínensis : ab anno 1362 usque ad annum 1407 (1898), p. 267 [Record #5851]. — [Primary Edition](https://www.rbmonline.cz/portal/book/868?lpage=267) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/868/275.jpg)
  - *Primary Excerpt (trans.):* "I, Adamecz, citizen in Grecz Regine, protest in the present book, that I have made a complete and final concord reasonably, benevolently, not coerced, through Johannes Dubrawecz, then burgrave in Škala, general arbiter between me and my friends or relations..."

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
            <h3>Royal registers 1361–1480 (#7056)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1405 · Bohemia / Moravia</p>
          <p>Kuneš of Olbramovice publicly defames Vaník, calling him a knave and claiming he is not of noble birth.</p>
          <blockquote class="source-quote">&ldquo;because Kuneš z Olbramovic publicly accused him of knavery and that he supposedly does not come from a squirely family&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Sedláček, August, Zbytky register králů římských a českých z let 1361-1480 (1914), p. 73 [Record #7056].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/215?lpage=73" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/215/73.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Jičín town court 1362–1407 (#5851)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1396 · Hradec Králové (Grecz Regine)</p>
          <p>Adamecz, a citizen of Hradec Králové, formally declares a final, uncoerced settlement of his disputes with the mayor and other townsmen, dropping all lawsuits he had initiated in the district&#x27;s land tables.</p>
          <blockquote class="source-quote">&ldquo;I, Adamecz, citizen in Grecz Regine, protest in the present book, that I have made a complete and final concord reasonably, benevolently, not coerced, through Johannes Dubrawecz, then burgrave in Škala, general arbiter between me and my friends or relations, whatever blood-rel...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Menčík, Ferdinand, Soudní kniha města Jičína : od roku 1362 do roku 1407 / Liber iudicii civitatis Jičínensis : ab anno 1362 usque ad annum 1407 (1898), p. 267 [Record #5851].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/868?lpage=267" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/868/275.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Both the giver and target have 'after_quest' knowledge topics that are written in the present tense, asserting that the scribe still holds the letter. Additionally, the giver's bio describes him spending evenings in taverns, but his engine routine keeps him strictly on the street.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Geoffrey of Danemark (`kkut_additive_man_218`) | nobleman | noble (~374g): headwear: Chaperon, Coif; weapons: Basilard (sword) | **`UPDATE_BIO`** | His 'after_quest' knowledge needs to reflect that he has his letter back. His long_bio must be updated to replace tavern visits with loitering on the street to match his routine. |
| **target** | Erhard Dietrich (`kkut_additive_man_7`) | townsman | burgher (~533g): clothes: Gallant coat; headwear: Embroidered hood | **`UPDATE_BIO`** | His 'after_quest' knowledge needs to be updated to reflect that he no longer holds the letter. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`8` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.refuse` (npc_quest_lines.refuse): Erhard demands ONLY an apology in his refuse line, making Henry's subsequent 'pay' option an epistemic leap. It also misses the source story twist about the forgery.
  - *Proposed Rewrite:* "He brought empty hands for the copy last Michaelmas. The letter stays locked up until he pays the thirty groschen he owes me, or admits he tried to cheat a working man. And between us? That 'ancient' letter is a good deal newer than the wax seal."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_218:the_sealed_letter].text` (npc_knowledge[kkut_additive_man_218:the_sealed_letter]): Topic is gated after_quest but written in the present tense as if he still lacks the letter.
  - *Proposed Bio Update:* "Thanks to you, I have my original letter of lineage back from Erhard. I can finally answer Hynek's insults at the Italian Court and prove my grandfather's noble birth. The whole matter was a dreadful humiliation, but it is settled."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_7:the_sealed_letter].text` (npc_knowledge[kkut_additive_man_7:the_sealed_letter]): Topic is gated after_quest but written as if he still holds the letter in his chest.
  - *Proposed Bio Update:* "The high-born beggar finally got his precious letter of lineage back. Whether he paid the thirty groschen or just swallowed his pride, he's no longer my problem. I have honest charters to draft."
- **[MINOR] L04** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.opener` (npc_quest_lines.opener): Stitching mismatch: Geoffrey's greet_offer says 'You look like a man who knows how to run an errand', but Henry replies 'You look like you're waiting for something.'
  - *Proposed Rewrite:* "An errand? What kind of work is it?"
- **[MINOR] L05** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.brokered_yes` (npc_quest_lines.brokered_yes): Erhard says 'work done is work paid for' when accepting Geoffrey's apology, even though he is specifically NOT getting paid on the broker path.
  - *Proposed Rewrite:* "Ha! The high-born beggar finally bends. Very well, if he admits he's a cheat, I'll consider the debt settled in pride. Here is his precious seal."
- **[MINOR] L06** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_paid` (npc_quest_lines.log_completed_paid): The completed log for the 'pay' branch abruptly ends after getting the letter, failing to mention handing it back to Geoffrey or receiving the reward.
  - *Proposed Rewrite:* "I paid the scribe some silver from my own purse to get the letter back. I brought it to Geoffrey, who rewarded me with his old hat and gloves."
- **[MINOR] L07** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_brokered` (npc_quest_lines.log_completed_brokered): The completed log for the 'broker' branch abruptly ends after getting the letter, failing to mention handing it back to Geoffrey or receiving the reward.
  - *Proposed Rewrite:* "I told Erhard what he wanted to hear from Geoffrey, and he handed over the sealed letter. I took it back to Geoffrey, who gave me a fine hat and gloves."
- **[POLISH] L08** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_218].long_bio` (npc_person[kkut_additive_man_218].long_bio): Bio claims he spends afternoons and evenings in taverns, but his engine routine has him loitering on the street (hradecka parcel05) until 20:00 and then sleeping.
  - *Proposed Bio Update:* "Geoffrey of Danemark wakes late in his rented rooms near the Italian Court, listening to the sounds of Kuttenberg already well into its day. He arrived in the town last Easter, securing lodging on the promise of rents from his estates, a promise that has worn dangerously thin. He spends his mornings carefully brushing the dust from his doublet and checking the cuffs of his sleeves for fraying threads, ensuring he looks every inch the wealthy gentleman. By midday, he is walking the streets around the mint, keeping his chin high and his steps measured. He waves his hands dismissively at the merchants calling out their wares, a gesture practiced to hide the fact that he cannot afford to buy a single apple. He spends his afternoons and evenings loitering near his rented rooms, speaking loudly of his grand investments to anyone who will listen, all while keeping a nervous eye on the door for anyone he might owe money. At night, he retreats to his rented bed, terrified of being exposed as a fraud. Geoffrey speaks slowly, using grand titles, and absolutely refuses to swear, believing profanity is beneath his station. He is fiercely vain about his bought lineage, as it is the only thing standing between him and the common dirt."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Geoffrey of Danemark"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Erhard Dietrich"]
    Target -- "persuade" --> TurnIn["Return to Geoffrey of Danemark"]
    Target -- "threaten" --> TurnIn["Return to Geoffrey of Danemark"]
    Target -- "pay" --> TurnIn["Return to Geoffrey of Danemark"]
    Target -- "broker" --> Apology["Geoffrey of Danemark: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Disconnect between greet_offer and opener. Persuade works well. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same hook disconnect. No epistemic bleed on the minimum path. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Standard Skald loop to threaten works as expected. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threaten path works fine. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 30 groschen | **MINOR_ISSUES** | Henry offers to pay the debt before Erhard has actually mentioned the 30 groschen in dialogue. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Erhard's response 'work done is work paid for' is slightly awkward when he only receives an apology. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Abandon path functions correctly. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Geoffrey of Danemark | `kkut_additive_man_218` | Kuttenberg | `(2957.5, 758.4, 58.0)` | `#player:SetWorldPos({x=2957.5, y=758.4, z=58.0})` |
| **target** | Erhard Dietrich | `kkut_additive_man_7` | Kuttenberg | `(3120.7, 734.0, 54.8)` | `#player:SetWorldPos({x=3120.7, y=734.0, z=54.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Geoffrey of Danemark):** *"Mind your step, peasant, you're kicking dust on my boots... Actually, wait a moment. You look like a man who knows how to run an errand."*
2. **Pick Choice:** `"You look like you're waiting for something."` → **Henry:** *"You look like you're waiting for something."*
3. **Geoffrey of Danemark:** *"Erhard the scribe locked my family's sealed letter of lineage in his chest. Without it, I can't prove my birth against insults at the Court. Get it back for me, and I'll give you a fine hat and gloves I no longer wear."*
4. **Pick Choice:** `"Why did the scribe lock your letter away?"` → **Henry:** *"Why did the scribe lock your letter away?"*
5. **Geoffrey of Danemark:** *"I engaged him to draft a copy last autumn. Instead of accepting a gentleman's promise of later payment, the stubborn fool seized my property out of spite."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Geoffrey of Danemark:** *"Excellent. You'll find that insolent scribe near Town Hall Street, just a short walk north-east of my door here. Bring my seal back swiftly, lad."*
8. **HUD Objective:** `Get the sealed letter from Erhard.`
9. **Journal Entry:** *"Geoffrey of Danemark needs his family's sealed letter back to prove his noble birth. It's currently held by Erhard, a scribe at the Italian Court."*
10. **Pick Choice:** `"I've come for Geoffrey's sealed letter."` → **Henry:** *"I've come for Geoffrey's sealed letter."*
11. **Erhard Dietrich:** *"He brought empty hands for the copy last Michaelmas. The letter stays locked up until he admits he tried to cheat a working man out of his wages."*
12. **Pick Choice:** `"You've kept it long enough. A seal is a nobleman's proof, and it does you no good locked away in a box."` → **Henry:** *"You've kept it long enough. A seal is a nobleman's proof, and it does you no good locked away in a box."*
13. **Erhard Dietrich:** *"Fine, take it. The parchment isn't worth the ache in my head from arguing about it."*
14. **Journal Entry:** *"I have the sealed letter from Erhard Dietrich. I should take it back to Geoffrey of Danemark."*
15. **Opening Greeting (Geoffrey of Danemark):** *"Well? Have you retrieved my letter from that insolent scribe yet, or must I continue to suffer these indignities at Court?"*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Geoffrey of Danemark:** *"Ah, my family's seal! You have done a gentleman a great service today. Here is the hat and the gloves I promised you."*
18. **Journal Entry:** *"I managed to talk the stubborn scribe into handing over the sealed letter. I brought it back to Geoffrey, who gave me a fine hat and gloves."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're waiting for something."` → `"I'll help you."` → `"I've come for Geoffrey's sealed letter."` → `"You've kept it long enough. A seal is a nobleman…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're waiting for something."` → `"Why did the scribe lock your letter away?"` → `"I'll help you."` → `"I've come for Geoffrey's sealed letter."` → `"You've kept it long enough. A seal is a nobleman…"` → `"I've come for Geoffrey's sealed letter."` → `"Open the chest and give me the letter, or I'll s…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're waiting for something."` → `"Why did the scribe lock your letter away?"` → `"I'll help you."` → `"I've come for Geoffrey's sealed letter."` → `"Open the chest and give me the letter, or I'll s…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 30 groschen)*: `"You look like you're waiting for something."` → `"Why did the scribe lock your letter away?"` → `"I'll help you."` → `"I've come for Geoffrey's sealed letter."` → `"I have some silver here. Will this cover his deb…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"You look like you're waiting for something."` → `"Why did the scribe lock your letter away?"` → `"I'll help you."` → `"I've come for Geoffrey's sealed letter."` → `"What if Geoffrey admits he was wrong to withhold…"` → `"Erhard says you must admit you tried to cheat a …"` → `"Geoffrey admits he tried to cheat you out of you…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're waiting for something."` → `"Why did the scribe lock your letter away?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 264c9b0cae91
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 264c9b0cae91 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 264c9b0cae91 --all-paths
```

