# Silver for Silver (`c40a9b4e8264`) — Score: **61.8 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fools and their Money* (`philosopher-s-stone`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `7` (`14/22` scripted sequences covered)
- **Follows**: `32ae2d3192e8` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest functions as a straightforward retrieve task, continuing the story of Brother Basil's alchemical folly. While the historical flavor of the gilded-lead fraud is well-preserved, the scene drops the source story's central twist—the alchemist proposing a counter-scam against the merchant—flattening the narrative into a standard fetch-and-persuade errand. Mechanically, the scene suffers from rough edges inherited from its chained predecessor, a missing physical inventory reward, and a structurally flawed dialogue loop on the broker path.

**Player Experience:** Players will appreciate following the trail of the stolen chalice to a stubborn Kuttenberg merchant. Tobias's transactional worldview provides a good foil to Basil's desperation. However, immersion is immediately broken when Henry robotically asks 'Is there anything I can help you with?' right after discussing Tobias in the predecessor's hand-in. The 'broker' path, which offers a satisfying humiliating-apology resolution, forces players to awkwardly repeat their opening introductions. Finally, players will feel cheated when promised a pilgrim's badge but receiving nothing.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **15.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.6** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **61.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The core causality holds up, but the generic chain opener breaks conversational continuity, and Basil's dialogue contradicts his actual physical status (claiming to be 'confined to the house' while stationed at an outdoor beggars' camp). |
| **Epistemic Hygiene & Stitching** | **3 / 5** | The `broker` path suffers from severe dialogue amnesia, forcing Henry and Tobias to repeat their opening `open` and `refuse` lines verbatim when Henry returns with the apology. |
| **Voice & Journal Fluency** | **4 / 5** | Strong character voices. Tobias sounds appropriately transactional and gruff, and Basil's pious despair feels authentic. Henry's dialogue is suitably practical. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent period texture. The alchemical fraud mechanics are grounded, and the use of 'Jewish Street' as a geographical landmark perfectly follows the bible's exception rules. |
| **Fun, Stakes & Agency** | **3 / 5** | The stakes are real for the disgraced monk, but the mechanical execution is a bit dry compared to the source story, relying entirely on standard skill checks and simple payouts without twists. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fools and their Money*) | **`PARTIAL_DRIFT`** | The quest flattens the source story's core moral twist—the alchemist's proposal to fraudulently sell the hoax device to the merchant to recover the church treasure. By removing this agency, the scene devolves into a standard persuade/threaten/pay interaction, drifting from the thematic 'fools and their money' grift of the original. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The portrayal of the hoax device as gilded lead spitting out fake gold perfectly matches the historical reality of 14th-century alchemical fraud, aligning with the cited decretal from Pope John XXII and Chaucer's accounts. |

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

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L02** (epistemic) at `npc_quest_lines.open` (npc_quest_lines.open): On the `broker` path, when Henry returns to Tobias with the apology, the dialogue tree forces Henry to say `open` ('I'm here about the silver chalice...') and Tobias to say `refuse` again before Henry can deliver the apology.
  - **Option 1:** Add a sequence condition to `open` so it only plays once, allowing `brokered` to be selected immediately on return.
  - **Option 2:** Move the apology delivery to a custom `greet` override for Tobias.
- **[MAJOR] M03** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`take this ` — slate: "a pilgrim's badge from a shrine he walked to as a young man, and has kept since"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Basil explicitly gives Henry a pilgrim's badge in `thanks`, but `reward_class` is empty and `reward_groschen` is 0, so no item is actually transferred to the player.)
  - *Current text:* "Praise be! The Lord has shown me mercy through you. Here, take this badge. It brought me safely from the shrine, and I pray it keeps you safe as well."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Assign a valid miscellaneous item GUID (e.g., a badge or amulet) to `reward_class`.
  - **Option 5:** Rewrite `offer`, `thanks`, and `log_completed_*` so Basil only offers prayers and blessings, removing the physical item promise.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MAJOR] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the generic 'Is there anything I can help you with?' immediately after the predecessor scene's hand-in where they just discussed Tobias. This destroys conversational continuity.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "What are you going to do about Tobias?"
- **[MINOR] L04** (narrative_sense) at `npc_quest_text.offer` (npc_quest_text.offer): Basil claims he will be 'kept confined to the house forever', but his daily routine places him begging at the outdoor Beggars' Camp, and in the previous quest he explicitly stated he was 'cast out into the dirt'.
  - *Proposed Rewrite:* "The apothecary sold it to Tobias? Merciful God! I need that heavy silver chalice with the dented rim to earn Bynyek's forgiveness, or I'll be stuck begging in the dirt forever. I only have an old pilgrim's badge to offer you."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` is empty, leaving Basil unnaturally silent when Henry approaches for this chained link.
  - *Proposed Rewrite:* "It is a sign from God that it isn't melted!"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Jarring chain opener and missing physical reward item. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Jarring chain opener and missing physical reward item. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Jarring chain opener and missing physical reward item. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Jarring chain opener and missing physical reward item. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **MINOR_ISSUES** | Jarring chain opener and missing physical reward item. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **BROKEN** | Forces Henry and Tobias to repeat their initial introduction and refusal before delivering the apology; missing physical reward. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Functions correctly, though the chain opener remains jarring. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Brother Basil | `ksed_man_2` | Sedletz | `(3883.1, 746.8, 28.5)` | `#player:SetWorldPos({x=3883.1, y=746.8, z=28.5})` |
| **target** | Tobias | `kkut_man_44` | Kuttenberg | `(3262.1, 809.2, 48.8)` | `#player:SetWorldPos({x=3262.1, y=809.2, z=48.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Brother Basil:** *"The apothecary sold it to Tobias? Merciful God! I need that heavy silver chalice with the dented rim to earn Bynyek's forgiveness, or I'm kept confined to the house forever. I only have an old pilgrim's badge to offer you."*
3. **Pick Choice:** `"Why did you trade holy silver for a wooden box?"` → **Henry:** *"Why did you trade holy silver for a wooden box?"*
4. **Brother Basil:** *"I saw it spitting gold and truly thought it was a miracle. I foolishly believed I could make our house rich, but it was nothing but gilded lead."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Brother Basil:** *"God bless you. You'll find Tobias by day right near Jewish Street in Kuttenberg, by the baker's house. It's just a short walk to the south-west."*
7. **HUD Objective:** `Retrieve the silver chalice from Tobias.`
8. **Journal Entry:** *"The apothecary sold the stolen chalice to Tobias, a merchant by the baker's house. I have to go and convince the old man to part with his silver for Basil's sake."*
9. **Pick Choice:** `"I'm here about the silver chalice you bought from the apothecary."` → **Henry:** *"I'm here about the silver chalice you bought from the apothecary."*
10. **Tobias:** *"I paid good silver for that cup. Tell the little brother to admit he is a worse crook than any merchant before I hand it over."*
11. **Pick Choice:** `"He's confined to his house in disgrace. You have plenty of silver, but without that chalice he's completely ruined."` → **Henry:** *"He's confined to his house in disgrace. You have plenty of silver, but without that chalice he's completely ruined."*
12. **Tobias:** *"Sakra, fine. The ledger is unbalanced, but I suppose wringing a ruined monk for coin isn't worth the trouble. Take it and go."*
13. **Journal Entry:** *"I have the silver chalice from Tobias. I should take it back to Brother Basil."*
14. **Opening Greeting (Brother Basil):** *"Bless yourself and say the Angelus. Did you speak with the merchant Tobias? Does he still have our chalice?"*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Brother Basil:** *"Praise be! The Lord has shown me mercy through you. Here, take this badge. It brought me safely from the shrine, and I pray it keeps you safe as well."*
17. **Journal Entry:** *"I managed to talk Tobias into giving up the chalice. I brought the silver back to Brother Basil, and he gave me an old pilgrim's badge."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm here about the silver chalice you bought fro…"` → `"He's confined to his house in disgrace. You have…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why did you trade holy silver for a wooden box?"` → `"I'll help you."` → `"I'm here about the silver chalice you bought fro…"` → `"He's confined to his house in disgrace. You have…"` → `"Hand it over, or I'll smash up your shop and tak…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why did you trade holy silver for a wooden box?"` → `"I'll help you."` → `"I'm here about the silver chalice you bought fro…"` → `"Hand it over, or I'll smash up your shop and tak…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"Is there anything I can help you with?"` → `"Why did you trade holy silver for a wooden box?"` → `"I'll help you."` → `"I'm here about the silver chalice you bought fro…"` → `"How about a purse of silver for your trouble? Wi…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"Why did you trade holy silver for a wooden box?"` → `"I'll help you."` → `"I'm here about the silver chalice you bought fro…"` → `"I'll tell him what you said."` → `"Tobias says he won't give it back unless you adm…"` → `"I'm here about the silver chalice you bought fro…"` → `"Basil admits it. He says he's a worse crook than…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why did you trade holy silver for a wooden box?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest c40a9b4e8264
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest c40a9b4e8264 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest c40a9b4e8264 --all-paths
```

