# Mending the Flock (`008e00408a64`) — Score: **78.0 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Words at the Well* (`suspicious-cow`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `5` (`9/12` scripted sequences covered)
- **Follows**: `68a8068f1368` (on `truth`)
- **Score Cap Applied**: *Capped at 78 (Promised physical item has empty `reward_class`)* (Raw uncapped score: `86.0`)

## 1. Executive Summary & Scorecard

**Summary:** Quest 008e00408a64 is a strong, emotional capstone to the 'Words at the Well' storyline. It executes a simple delivery mechanic flawlessly while delivering a touching payoff for the previous investigation. The letter's contents and Andrew's illiterate but suspicious reaction ground the quest beautifully in the 1403 setting. Only minor conversational stitching and a missing reward item hold it back from being perfectly polished.

**Player Experience:** The player experiences a satisfying denouement to the mystery of Andrew's cow. Having the option to break the seal and read the priest's apology provides a great window into the church's guilt and the farmer's 7-year burden. The writing is restrained and period-appropriate, avoiding modern sentimentality while offering genuine closure.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **17.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.6** | 20.0 |
| **Overall Quality Score** | **78.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | The plot flows logically as a direct consequence of the previous quest. The letter's text bridges the gap between the priest and the stubborn farmer perfectly. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Flawless epistemic gating. Minimal exposition does not leak unearned knowledge, and the journal updates gracefully when the seal is broken. |
| **Voice & Journal Fluency** | **4 / 5** | Voice is excellent across the board, particularly the letter itself and Andrew's gruff response. Minor conversational stitching issues exist with the generic opener and the logic of keeping/abandoning the item. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Superb 1403 texture. The use of a 'pilgrim's badge', Andrew's illiteracy, the parish politics, and the '100 paces' directions all perfectly align with KCD2 standards. |
| **Fun, Stakes & Agency** | **4 / 5** | While mechanically just a 'deliver' quest, the emotional stakes are high. The player feels the weight of resolving a 7-year-old injustice, making the simple walk highly rewarding. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Words at the Well*) | **`SYMPATHETIC`** | The quest perfectly captures the emotional resolution of the source story, giving closure to the unwed mother stigma and the church's guilt without forcing an unrealistic on-screen reconciliation. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The situation aligns perfectly with the 1379 Archidiaconal Visitations (refusing communion locally due to parish conflict, and the stigma of unwed pregnancy). Pilgrim badges were common 14th-century keepsakes, and Andrew needing the letter read to him is a superb period detail. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Visitation 1379–82 (#31)** (*14th-c. Bohemian Archival Parallel*, 1379 · Božkovice (Bozkowicz)): 1379 Prague archidiaconal visitation of Božkovice: a parishioner refuses to attend, confess, or take communion at his local parish church for years, claiming when pressed that he confesses elsewhere — the exact canonical detail in 'Words at the Well'. (Archival summary: The parson reports that Adam and his brother Arnestus have not confessed or taken communion at the parish church in eight years, and claim they confess elsewhere when confronted.)
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 171 [Record #31]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=171) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/173.jpg)
  - *Primary Excerpt (trans.):* "that Adam, a retainer of Bozkowicz, and Arnestus, the full brother of the same Adam, in eight years have never confessed nor communicated at his said church, nor do they ever enter it to hear divine services, and he says that when they were corrected, then..."
- **Visitation 1379–82 (#499)** (*14th-c. Bohemian Archival Parallel*, 1379 · Hostomice (Hostomicz)): 1379 visitation record of an unwed village pregnancy driving a young woman into social stigma and displacement. (Archival summary: A vicar reports that Jacobus of Radowess impregnated Tomane Marzca of Hostomice but refuses to stay with or marry her despite repeated warnings.)
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 148 [Record #499]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=148) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/150.jpg)
  - *Primary Excerpt (trans.):* "Jacobus, layman of Radowess, impregnated Tomane Marzca, a woman in Hostomicz, and often warned, does not want to stay with her nor marry her."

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
            <h3>Visitation 1379–82 (#31)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1379 · Božkovice (Bozkowicz)</p>
          <p>1379 Prague archidiaconal visitation of Božkovice: a parishioner refuses to attend, confess, or take communion at his local parish church for years, claiming when pressed that he confesses elsewhere — the exact canonical detail in &#x27;Words at the Well&#x27;. (Archival summary: The parson reports that Adam and his brother Arnestus have not confessed or taken communion at the parish church in eight years, and claim they confess elsewhere when confronted.)</p>
          <blockquote class="source-quote">&ldquo;that Adam, a retainer of Bozkowicz, and Arnestus, the full brother of the same Adam, in eight years have never confessed nor communicated at his said church, nor do they ever enter it to hear divine services, and he says that when they were corrected, then they did not care fo...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 171 [Record #31].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=171" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/173.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#499)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1379 · Hostomice (Hostomicz)</p>
          <p>1379 visitation record of an unwed village pregnancy driving a young woman into social stigma and displacement. (Archival summary: A vicar reports that Jacobus of Radowess impregnated Tomane Marzca of Hostomice but refuses to stay with or marry her despite repeated warnings.)</p>
          <blockquote class="source-quote">&ldquo;Jacobus, layman of Radowess, impregnated Tomane Marzca, a woman in Hostomicz, and often warned, does not want to stay with her nor marry her.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 148 [Record #499].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=148" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/150.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] M03** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here is the ` — slate: "a pilgrim's badge from a shrine he walked to as a young man, and has kept since"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The quest promises and logs an immediate physical reward ('pilgrim's badge'), but `reward_class` is empty and `reward_groschen` is 0, so nothing is transferred to Henry's inventory.)
  - *Current text:* "God bless you, friend. A small step, but a necessary one. Here is the badge I promised you, may it keep you safe on the roads."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Assign an appropriate miscellaneous item GUID (e.g., a generic holy medal or ring) to `reward_class`.
  - **Option 5:** Rewrite the dialogue to reward groschen and set `reward_groschen = 15`.
  - **Option 6:** Rewrite the dialogue so Gregory only offers a blessing and goodwill, removing the badge reference.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MINOR] L04** (narrative_sense) at `npc_quest_lines.kept_reply` (npc_quest_lines.kept_reply): On the `keep` path, Gregory says 'Then give it back and be gone.' However, Henry actually keeps the item. Gregory should acknowledge Henry's refusal to return it.
  - *Proposed Rewrite:* "Lord preserve us! You would deny a man his rightful peace, and steal from the church to boot? Get out of my sight!"
- **[MINOR] L05** (narrative_sense) at `npc_quest_lines.give_up_reply` (npc_quest_lines.give_up_reply): On the `abandon` path, Henry hands the letter back (it is removed from inventory), but Gregory's line 'So be it. I'll manage on my own.' doesn't acknowledge retrieving the item.
  - *Proposed Rewrite:* "So be it. Hand it back, then. I suppose I will have to brave his door myself."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty string, meaning the giver stays silent before opening the choice menu.
  - *Proposed Rewrite:* "God bless you, lad. A moment of your time? I have a burden I must pass on."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback opener ('Is there anything I can help you with?') which feels disconnected if this quest directly follows the predecessor scene in a chain.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You mentioned a letter of apology for Andrew?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Father Gregory"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Andrew"]
    Target -- "hand" --> TurnIn["Return to Father Gregory"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean and emotional core path. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Epistemically sound; the journal's mention of an 'old wrong' is supported by the offer line. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **PASS** | Letter contents are beautifully written and the journal reflects the snooping appropriately. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **MINOR_ISSUES** | Gregory demands the letter back ('give it back and be gone'), but on the 'keep' path Henry retains the item in his inventory. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Henry abandons the errand but Gregory does not explicitly ask for the letter back in his dialogue, creating a slight logical gap when the item is removed from inventory. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Gregory | `ksta_additive_man_16` | Old Kutna | `(2778.4, 942.9, 82.9)` | `#player:SetWorldPos({x=2778.4, y=942.9, z=82.9})` |
| **target** | Andrew | `ksta_man_1` | Old Kutna | `(3087.6, 1359.2, 98.8)` | `#player:SetWorldPos({x=3087.6, y=1359.2, z=98.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Father Gregory:** *"The church wronged his family terribly, so I've written this apology. I can't take it myself, he'd shut the door in my face. Put it in his hand, lad, and I'll give you my old pilgrim's badge."*
3. **Pick Choice:** `"Why would he shut the door in your face?"` → **Henry:** *"Why would he shut the door in your face?"*
4. **Father Gregory:** *"My predecessor drove his sister from the parish years ago. The poor man has hated the church, and anyone wearing a cassock, ever since."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Father Gregory:** *"Praise be, lad. God willing, this will mend a bitter wound. You'll find him working the earth right by the village well, just a hundred paces or so to the south-east of my door."*
7. **HUD Objective:** `Deliver Father Gregory's letter to Andrew.`
8. **Journal Entry:** *"Father Gregory gave me a sealed letter for Andrew at the third house. It seems the priest wants to make amends for an old wrong."*
9. **Pick Choice:** `"I have a letter for you. From Father Gregory."` → **Henry:** *"I have a letter for you. From Father Gregory."*
10. **Andrew:** *"The priest? Kurva, what does he want with me? Give it here. I'll have someone read it to me, but I expect nothing but lies."*
11. **Journal Entry:** *"I handed the letter to Andrew. Father Gregory will want to hear it."*
12. **Opening Greeting (Father Gregory):** *"Bless yourself, my son. Has my letter of apology found its way into Andrew's hands yet?"*
13. **Pick Choice:** `"I gave your letter to Andrew."` → **Henry:** *"I gave your letter to Andrew."*
14. **Father Gregory:** *"God bless you, friend. A small step, but a necessary one. Here is the badge I promised you, may it keep you safe on the roads."*
15. **Journal Entry:** *"I handed the letter to Andrew, and the priest gave me an old pilgrim's badge just as he promised."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I have a letter for you. From Father Gregory."` → `"I gave your letter to Andrew."`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"Is there anything I can help you with?"` → `"Why would he shut the door in your face?"` → `"I'll help you."` → `"I have a letter for you. From Father Gregory."` → `"I gave your letter to Andrew."`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"Is there anything I can help you with?"` → `"Why would he shut the door in your face?"` → `"I'll help you."` → `"I've changed my mind. I won't deliver your lette…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why would he shut the door in your face?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 008e00408a64
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 008e00408a64 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 008e00408a64 --all-paths
```

