# Silver for Silver (`c40a9b4e8264`) — Score: **41.6 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fools and their Money* (`philosopher-s-stone`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `7` (`14/23` scripted sequences covered)
- **Follows**: `32ae2d3192e8` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully maintains the authentic 1403 Bohemia tone and delivers strong character voices for both the disgraced monk and the tight-fisted merchant. However, it suffers from a major structural downgrade from its source material: by abandoning the clever 'hoax-device swap' plot in favour of standard skill checks, it forces the greedy merchant to act completely out of character by giving away an expensive silver chalice for free on the `persuade` and `broker` paths. Furthermore, the scene is hampered by severe conversational stitching errors on the opening turns and multiple ungated epistemic leaks in the NPC bios that spoil the chain's mystery before the player even begins.

**Player Experience:** Players will enjoy the authentic clerical dialogue and the grim reality of the disgraced monk's situation. However, the immersion breaks immediately when Henry approaches Tobias and is met with 'I already told you' before they've even spoken. If players choose the diplomatic routes, they will likely be baffled when a merchant who just swore he'd never part with the silver for less than he paid suddenly hands it over for free just because the monk apologized. If players speak to the NPCs before starting the quest line, they will have the entire multi-quest investigation spoiled by ungated freeform opinions.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **41.6** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | Tobias giving away expensive silver for free on the persuade and broker paths completely contradicts his tight-fisted merchant character and basic economic reality, while the absence of the source story's hoax-device swap flattens the plot. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Henry and Tobias speak as if they are mid-conversation on their very first interaction. Both characters suffer from major ungated bio leaks that spoil the chain's investigation prematurely. |
| **Voice & Journal Fluency** | **4 / 5** | Individual lines are well-written and authentic to the classes (clerical for Basil, gruff burgher for Tobias), despite the logical leaps connecting them. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Strong adherence to period texture (Angelus, pilgrim's badge, correctly localized Jewish Street) and properly utilizes the medieval alchemical fraud context without over-explaining it. |
| **Fun, Stakes & Agency** | **3 / 5** | The setup is compelling, but the resolution feels flat because the source story's clever climax was replaced by simply asking the merchant nicely or threatening him. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fools and their Money*) | **`PARTIAL_DRIFT`** | The scene entirely drops the core twist of the original source story—where the alchemist asks Henry to fraudulently sell the hoax device to the trader in a poetic scam to recover the silver—replacing it with standard persuade/pay/threaten checks. This flattens the poetic justice of the original tale. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The mention of an alchemical trick using a wooden box spitting gold (gilded lead) accurately reflects real-world late 14th-century alchemical scams referenced in Chaucer and Pope John XXII's decretal. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Pope John XXII, Extravagantes 'Spondent quas non exhibent' (1317) & Chaucer, The Canon's Yeoman's Tale (c. 1390s)** (*Primary Period Work / Event*, 1317 & c. 1390s · Papal canon law & Anglo-Bohemian court era): Both canon law and late-14th-century satire describe destitute alchemists staging rigged transmutation demonstrations with pre-hidden gold/silver to gull clerics into parting with church or personal silver.
  - *Citation:* Pope John XXII, Decretal Spondent quas non exhibent (1317, against alchemical gold-makers defrauding clerics and laymen); Geoffrey Chaucer, The Canterbury Tales: The Canon's Yeoman's Tale (c. 1390s, tricking a priest with concealed metal in a hollow rod/crucible). — [Primary Edition](https://en.wikipedia.org/wiki/The_Canon%27s_Yeoman%27s_Tale)
- **Corrector of the clergy 1407–10 (#3517)** (*14th-c. Bohemian Archival Parallel*, 1408 · Německý Brod / Uherský Brod (Broda Theotincali / Ungaricali)): 1408 Prague corrector of the clergy record of Blasius of Brod confessing to alchemical/metallurgical coin fraud. (Archival summary: Blasius de Broda Theotunicali confessed to counterfeiting groschen coins, stating he began six years ago but only worked at it for about a year and a half or less.)
  - *Citation:* Adámek, Jan, Archiv český XLIII. Acta correctoris cleri civitatis et diocesis Pragensis annis 1407-1410 comparata (2018), p. 180 [Record #3517]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1323?lpage=180) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1323/220.jpg)
  - *Primary Excerpt (trans.):* "whom he interrogated the same, from how many years he began to work the money of groschen. He responded, that from six years, but only for a middle other year or less he worked the same."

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
            <h3>Pope John XXII, Extravagantes &#x27;Spondent quas non exhibent&#x27; (1317) &amp; Chaucer, The Canon&#x27;s Yeoman&#x27;s Tale (c. 1390s)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">1317 &amp; c. 1390s · Papal canon law &amp; Anglo-Bohemian court era</p>
          <p>Both canon law and late-14th-century satire describe destitute alchemists staging rigged transmutation demonstrations with pre-hidden gold/silver to gull clerics into parting with church or personal silver.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Pope John XXII, Decretal Spondent quas non exhibent (1317, against alchemical gold-makers defrauding clerics and laymen); Geoffrey Chaucer, The Canterbury Tales: The Canon&#x27;s Yeoman&#x27;s Tale (c. 1390s, tricking a priest with concealed metal in a hollow rod/crucible).</span>
            <span class="source-links"><a href="https://en.wikipedia.org/wiki/The_Canon%27s_Yeoman%27s_Tale" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Corrector of the clergy 1407–10 (#3517)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1408 · Německý Brod / Uherský Brod (Broda Theotincali / Ungaricali)</p>
          <p>1408 Prague corrector of the clergy record of Blasius of Brod confessing to alchemical/metallurgical coin fraud. (Archival summary: Blasius de Broda Theotunicali confessed to counterfeiting groschen coins, stating he began six years ago but only worked at it for about a year and a half or less.)</p>
          <blockquote class="source-quote">&ldquo;whom he interrogated the same, from how many years he began to work the money of groschen. He responded, that from six years, but only for a middle other year or less he worked the same.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Adámek, Jan, Archiv český XLIII. Acta correctoris cleri civitatis et diocesis Pragensis annis 1407-1410 comparata (2018), p. 180 [Record #3517].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1323?lpage=180" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1323/220.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Both Brother Basil and Tobias suffer from severe ungated epistemic leaks in their freeform opinions and knowledge, spoiling the mystery of the chalice and the wooden box before the quests even begin. Basil's card also statically focuses on the first quest in the chain and ignores this finale.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Brother Basil (`ksed_man_2`) | monk | clergy (~315g): headwear: Cleric's hood | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |
| **target** | Tobias (`kkut_man_44`) | merchant | burgher (~650g): clothes: Merchant's coat; headwear: Hemmed hood | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.brokered_yes` (npc_quest_lines.brokered_yes): In both the `broker` and `persuade` paths, Tobias, explicitly established as a tight-fisted merchant who balances every ledger, happily gives away an expensive silver chalice for absolutely free. This contradicts his character and basic economic reality, and drops the source story's clever hoax-device swap.
  - **Option 1:** Restore the source story's plot where Henry fraudulently sells the hoax device to Tobias in exchange for the chalice.
  - **Option 2:** Change the broker and persuade paths so they only convince Tobias to sell it back at a discount, requiring Henry to still pay some groschen.

### B. Auto-Fixable by Model Pass (`8` issues)

- **[MAJOR] L02** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.refuse` (npc_quest_lines.refuse): Tobias says 'I already told you' to Henry when Henry opens with 'About that silver chalice...', even though this is their very first interaction in the game.
  - *Proposed Rewrite:* "I paid good silver for that cup. I'm not giving it away to some disgraced beggar unless I get my coin back, or he admits to my face he's a crook."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[ksed_man_2->kkut_man_44].text` (npc_opinion[ksed_man_2->kkut_man_44].text): Brother Basil's opinion on Tobias explicitly states Tobias bought the chalice and demands coin for it. Because this is UNGATED, it leaks this knowledge before Henry even investigates the chalice's whereabouts in the predecessor quest.
  - *Proposed Bio Update:* "I hear there are merchants in Kuttenberg who deal in silver, but I am forbidden from entering the town."
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_man_44->ksed_man_2].text` (npc_opinion[kkut_man_44->ksed_man_2].text): Tobias's opinion on Basil states that the monk wants something of his but must pay his price. This UNGATED opinion prematurely reveals that Tobias has the chalice and knows Basil wants it, before Henry ever speaks to him.
  - *Proposed Bio Update:* "A disgraced beggar from Sedletz? I have no business with monks who have been thrown out onto the street."
- **[MAJOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_man_44:sedletz_chalice].after_quest` (npc_knowledge[kkut_man_44:sedletz_chalice].after_quest): Tobias's knowledge about buying the heavy silver chalice from Joseph is UNGATED, meaning players can learn where the chalice is directly from Tobias before even starting the investigation in the predecessor quest.
  - *Proposed Bio Update:* "c40a9b4e8264"
- **[MAJOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[ksed_man_2->joseph_thatcher].text` (npc_opinion[ksed_man_2->joseph_thatcher].text): Basil's opinion on Joseph Thatcher is UNGATED and reveals the twist about the wooden box and the stolen silver, spoiling the entire quest chain if asked before the quests begin.
  - *Proposed Bio Update:* "He's an apothecary who works near the Certovka bathhouse. We... had some dealings once."
- **[MINOR] L07** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): The `greet_offer` asks 'did you find the apothecary?' which ignores the fact that the previous quest just ended with Henry telling Basil exactly what the apothecary did. It repeats the predecessor's hook awkwardly.
  - *Proposed Rewrite:* "Merciful God... tell me you'll go to the merchant."
- **[MINOR] L08** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.opener` (npc_quest_lines.opener): Henry's opener 'I spoke to Joseph about your chalice' treats the information as new, when he already delivered this news at the end of the predecessor quest.
  - *Proposed Rewrite:* "I'll go see Tobias about your chalice."
- **[MINOR] L09** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[ksed_man_2].card` (npc_person[ksed_man_2].card): Basil's card text solely focuses on getting the purse from Alan (the first quest in the chain) and never updates or mentions his ultimate goal of recovering the stolen chalice.
  - *Proposed Bio Update:* "You are consumed by shame over stealing a silver chalice from the monastery. First, you needed the coin owed by Alan of Old Kutna, but now you desperately need someone to retrieve the chalice itself from Tobias the merchant. After that, you worry about the ruined, badly healed bone in your hand and the shame of your banishment. You whisper when you speak and avoid looking anyone in the eye. You constantly cradle your bad hand against your chest. When someone asks what is wrong, you beg them to help you recover the monastery's silver so you can end your penance."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Brother Basil"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Tobias"]
    Target -- "persuade" --> TurnIn["Return to Brother Basil"]
    Target -- "threaten" --> TurnIn["Return to Brother Basil"]
    Target -- "pay" --> TurnIn["Return to Brother Basil"]
    Target -- "broker" --> Apology["Brother Basil: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Stitching errors on the opener and Tobias's refusal, plus the logical flaw of Tobias giving the silver away out of pity. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Carries the same stitching and logic errors as the full path. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | The transition to threaten works well, though the initial stitching error remains. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | The threat succeeds plausibly for a merchant terrified of losing his stock, but the opener is still disjointed. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **MINOR_ISSUES** | The most logical resolution economically, though the conversational stitching error is present. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **BROKEN** | A tight-fisted merchant willingly giving away an expensive silver chalice for absolutely free just because the original owner admitted he was a crook breaks all economic and character logic. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Functions correctly. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Brother Basil | `ksed_man_2` | Sedletz | `(3883.1, 746.8, 28.5)` | `#player:SetWorldPos({x=3883.1, y=746.8, z=28.5})` |
| **target** | Tobias | `kkut_man_44` | Kuttenberg | `(3262.1, 809.2, 48.8)` | `#player:SetWorldPos({x=3262.1, y=809.2, z=48.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Brother Basil):** *"Merciful God... did you find the apothecary?"*
2. **Pick Choice:** `"I spoke to Joseph about your chalice."` → **Henry:** *"I spoke to Joseph about your chalice."*
3. **Brother Basil:** *"The apothecary sold it to Tobias? Merciful God! I need that heavy silver chalice with the dented rim to earn Bynyek's forgiveness, or I'll be left to rot in this beggars' camp forever. I only have an old pilgrim's badge to offer you."*
4. **Pick Choice:** `"Why did you trade holy silver for a wooden box?"` → **Henry:** *"Why did you trade holy silver for a wooden box?"*
5. **Brother Basil:** *"I saw it spitting gold and truly thought it was a miracle. I foolishly believed I could make our house rich, but it was nothing but gilded lead."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Brother Basil:** *"God bless you. You'll find Tobias by day right near Jewish Street in Kuttenberg, by the baker's house. It's just a short walk to the south-west."*
8. **HUD Objective:** `Retrieve the silver chalice from Tobias.`
9. **Journal Entry:** *"The apothecary sold the stolen chalice to Tobias, a merchant by the baker's house. I have to go and convince the old man to part with his silver for Basil's sake."*
10. **Pick Choice:** `"About that silver chalice..."` → **Henry:** *"About that silver chalice..."*
11. **Tobias:** *"I already told you. I paid good silver for that cup. Unless you have my coin, or the little brother is ready to admit he's a crook, I'm keeping it."*
12. **Pick Choice:** `"He's confined to his house in disgrace. You have plenty of silver, but without that chalice he's completely ruined."` → **Henry:** *"He's confined to his house in disgrace. You have plenty of silver, but without that chalice he's completely ruined."*
13. **Tobias:** *"Sakra, fine. The ledger is unbalanced, but I suppose wringing a ruined monk for coin isn't worth the trouble. Take it and go."*
14. **Journal Entry:** *"I have the silver chalice from Tobias. I should take it back to Brother Basil."*
15. **Opening Greeting (Brother Basil):** *"Bless yourself and say the Angelus. Did you speak with the merchant Tobias? Does he still have our chalice?"*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Brother Basil:** *"Praise be! The Lord has shown me mercy through you. Here, take this badge. It brought me safely from the shrine, and I pray it keeps you safe as well."*
18. **Journal Entry:** *"I managed to talk Tobias into giving up the chalice. I brought the silver back to Brother Basil, and he gave me an old pilgrim's badge."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"I spoke to Joseph about your chalice."` → `"I'll help you."` → `"About that silver chalice..."` → `"He's confined to his house in disgrace. You have…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"I spoke to Joseph about your chalice."` → `"Why did you trade holy silver for a wooden box?"` → `"I'll help you."` → `"About that silver chalice..."` → `"He's confined to his house in disgrace. You have…"` → `"About that silver chalice..."` → `"Hand it over, or I'll smash up your shop and tak…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"I spoke to Joseph about your chalice."` → `"Why did you trade holy silver for a wooden box?"` → `"I'll help you."` → `"About that silver chalice..."` → `"Hand it over, or I'll smash up your shop and tak…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"I spoke to Joseph about your chalice."` → `"Why did you trade holy silver for a wooden box?"` → `"I'll help you."` → `"About that silver chalice..."` → `"How about a purse of silver for your trouble? Wi…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"I spoke to Joseph about your chalice."` → `"Why did you trade holy silver for a wooden box?"` → `"I'll help you."` → `"About that silver chalice..."` → `"I'll tell him what you said."` → `"Tobias says he won't give it back unless you adm…"` → `"Basil admits it. He says he's a worse crook than…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"I spoke to Joseph about your chalice."` → `"Why did you trade holy silver for a wooden box?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest c40a9b4e8264
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest c40a9b4e8264 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest c40a9b4e8264 --all-paths
```

