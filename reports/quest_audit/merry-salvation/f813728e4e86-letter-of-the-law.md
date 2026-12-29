# Letter of the Law (`f813728e4e86`) — Score: **80.2 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Holy Jest* (`merry-salvation`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `6` (`11/19` scripted sequences covered)
- **Follows**: `1b754e7e1163` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** Quest 'f813728e4e86' (Letter of the Law) is a strong, character-driven bridge in the 'Holy Jest' arc. The dialogue is well-written with authentic KCD2 voice, and the theological grounding regarding Aquinas is excellent. However, there are significant clashes between the authored quest locations and the engine realities of the NPCs' daily routines, specifically Father Dominic loitering at a grave robber's home and Heinz Torwart drinking at a private house instead of Havel's tavern.

**Player Experience:** The player experiences a seamless continuation of the Sedletz monastery trip. Father Dominic's jovial, pragmatic nature contrasts well with the memory of Benesh's sourness, and dealing with a boastful, slightly drunk Heinz Torwart offers classic KCD2 social problem-solving (persuade, threaten, pay).

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **80.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot transitions logically from the previous scene and provides clear motivations, but the geographic mismatch regarding Heinz's location holds it back slightly. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Generally excellent, with all necessary directions provided on the critical path. A minor epistemic slip occurs when Father Dominic declares Benesh 'still sits sour' before having any way of knowing Benesh's reaction. |
| **Voice & Journal Fluency** | **5 / 5** | NPCs sound highly authentic. Heinz's drunken scholarly boasting ('A book on a shelf makes a room a scholar's study') and Henry's pragmatic responses fit the KCD2 idiom perfectly. Journal logs are wry and on-model. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Theological debates and use of the Quaestiunculae fit perfectly into 1403 Bohemia. Scored 4 instead of 5 due to the engine routine limits failing to support the intended 'parish priest' world texture. |
| **Fun, Stakes & Agency** | **4 / 5** | A solid, enjoyable fetch quest elevated by strong character writing and the underlying ideological conflict between the jovial priest and his dour assistant. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Holy Jest*) | **`SYMPATHETIC`** | Adapting the target from 'another priest' to a lettered townsman (Heinz Torwart) is a smart design choice that retains the core humorous premise while creating room for typical RPG social interactions (intimidation, bribery) that wouldn't fit a conversation between two priests. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The quest accurately cites Thomas Aquinas's Summa Theologiae II-II, q. 168, a. 4 on 'boorishness' (sinning by defect in mirth), maintaining excellent fidelity to period theology and the historical 1393 Kutná Hora consistory record on preaching without laughter. |

**Documented Scope / Pacing Adaptations:**
- Split across two scenes ('Holy Jest' -> 'Letter of the Law') leading into 'A Beggar's Heart' and 'Blind Pride' as a four-part Kuttenberg–Sedletz–Bylany arc.
- Brother Thomas at the Sedletz gate answers Benesh's inquiry in place of the Abbot indoors so the encounter occurs in accessible exterior Abbey grounds, delivering the exact Thomas Aquinas ruling on boorishness (ST II-II q. 168 a. 4).
- In 'Letter of the Law', Father Dominic's red-leather Quaestiunculae is recovered from Heinz Torwart near Havel's Tavern (lent on a wager) to give the player persuasion/intimidation/payment/stealth agency.

**Primary Historical Sources & Citations** *(Live on `kcd2.moonshine.ai/quests/holy-jest.html`)*:
- **Thomas Aquinas, Summa Theologiae II-II, q. 168, a. 2–4 ('Whether there can be a virtue about games, and whether there is a sin in lack of mirth')** (*Primary Period Work / Event*, c. 1271–72 · Standard theological authority at Prague & Sedlec c. 1400): Brother Thomas's exact reply to Benesh Bell: Aquinas rules that moderate mirth and playful speech restore the soul, whereas a man who never says anything playful and is burdensome to others' recreation is 'boorish and rude' (agrestis et durus) and sins by defect.
  - *Citation:* Thomas Aquinas, Summa Theologiae, Secunda Secundae, Quaestio 168, Articuli 2–4 (c. 1271–72), citing Aristotle's Nicomachean Ethics IV.8 on eutrapelia vs. the boorish agrestis. — [Primary Edition](https://www.newadvent.org/summa/3168.htm#article4)
  - *Primary Excerpt (trans.):* "Whatever is against reason in human affairs is sinful. Now it is against reason for a man to be burdensome to others, by offering no pleasure himself and hindering the enjoyment of others... Wherefore such men are vicious, and are called boorish and rude, a..."
- **Consistory acts 1392–1393 and 1396–1398 (#1684)** (*14th-c. Bohemian Archival Parallel*, 1393 · Kutná Hora (Montibus Chuttnis)): Direct 1393 Kutná Hora consistory record: a Kutná Hora preacher was forced to swear under pain of a year's imprisonment neither to tell fables nor to laugh or weep during sermons — the historical spark for Benesh Bell's complaint against Father Dominic. (Archival summary: A preacher from Kutná Hora is made to swear under threat of imprisonment that he will stop telling fables and apocryphal stories to the people, and that he will neither laugh nor cry during his sermons.)
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 109 [Record #1684]. — [Primary Edition](https://www.rbmonline.cz/portal/book/461?lpage=109) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/461/127.jpg)
  - *Primary Excerpt (trans.):* "promised that he henceforth will not preach fables (?) or other apocryphal writings to the people, but only the gospel and holy scripture approved by holy fathers, as catholic preachers are accustomed to preach, and promised in sermons neither to laugh nor..."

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
            <h3>Thomas Aquinas, Summa Theologiae II-II, q. 168, a. 2–4 (&#x27;Whether there can be a virtue about games, and whether there is a sin in lack of mirth&#x27;)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">c. 1271–72 · Standard theological authority at Prague &amp; Sedlec c. 1400</p>
          <p>Brother Thomas&#x27;s exact reply to Benesh Bell: Aquinas rules that moderate mirth and playful speech restore the soul, whereas a man who never says anything playful and is burdensome to others&#x27; recreation is &#x27;boorish and rude&#x27; (agrestis et durus) and sins by defect.</p>
          <blockquote class="source-quote">&ldquo;Whatever is against reason in human affairs is sinful. Now it is against reason for a man to be burdensome to others, by offering no pleasure himself and hindering the enjoyment of others... Wherefore such men are vicious, and are called boorish and rude, as the Philosopher st...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Thomas Aquinas, Summa Theologiae, Secunda Secundae, Quaestio 168, Articuli 2–4 (c. 1271–72), citing Aristotle&#x27;s Nicomachean Ethics IV.8 on eutrapelia vs. the boorish agrestis.</span>
            <span class="source-links"><a href="https://www.newadvent.org/summa/3168.htm#article4" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1392–1393 and 1396–1398 (#1684)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1393 · Kutná Hora (Montibus Chuttnis)</p>
          <p>Direct 1393 Kutná Hora consistory record: a Kutná Hora preacher was forced to swear under pain of a year&#x27;s imprisonment neither to tell fables nor to laugh or weep during sermons — the historical spark for Benesh Bell&#x27;s complaint against Father Dominic. (Archival summary: A preacher from Kutná Hora is made to swear under threat of imprisonment that he will stop telling fables and apocryphal stories to the people, and that he will neither laugh nor cry during his sermons.)</p>
          <blockquote class="source-quote">&ldquo;promised that he henceforth will not preach fables (?) or other apocryphal writings to the people, but only the gospel and holy scripture approved by holy fathers, as catholic preachers are accustomed to preach, and promised in sermons neither to laugh nor to cry under penalty...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 109 [Record #1684].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/461?lpage=109" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/461/127.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The dialogue and lore are strong, but the engine routines clash with the narrative. Father Dominic, a parish priest, spends his day loitering at a grave robber's home instead of the church. Heinz Torwart drinks at a merchant house, but the quest text sends Henry to a public tavern. Additionally, Heinz's persona card mentions a mead bribe that doesn't exist in the quest branches.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Father Dominic (`kkut_additive_man_136`) | priest | clergy (~253g): headwear: Cleric's hood | **`RECAST_NPC`** | Routine 'maliruvLek_vykradaciHrobuHome' (grave robber home) is nonsensical for a parish priest who supposedly spends mornings in church and evenings at the tavern. |
| **target** | Heinz Torwart (`kkut_additive_man_172`) | townsman | burgher (~632g): clothes: Embroidered coat; headwear: Embroidered hood; weapons: Knight's sword (sword) | **`RECAST_NPC`** | Routine 'drinking@kkut_homeKupecka12Hub_1' puts him in a private house, clashing with the quest's direction to Havel's tavern. His card also mentions an unimplemented mead bribe. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L03** (npc_bio) at `npc_cast[giver:kkut_additive_man_136]` (npc_cast[giver:kkut_additive_man_136]): Father Dominic is a parish priest, but his daily routine consists entirely of loitering at a grave robber's home ('maliruvLek_vykradaciHrobuHome'). This heavily clashes with his intended role and bio.
  - **Option 1:** Assign Father Dominic to an uncast priest body that has a standard parish church schedule.
  - **Option 2:** Keep the current body but rewrite his bio to remove references to him spending mornings in the church and evenings at the tavern, accepting the engine limitation.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MAJOR] L02** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_additive_man_172]` (npc_cast[target:kkut_additive_man_172]): Heinz Torwart's engine routine has him drinking at a private merchant house ('kkut_homeKupecka12Hub_1'), but the quest text explicitly sends Henry to Havel's tavern down the hill from the church.
  - *Recast / Bio Action:* "Recast Heinz Torwart to `budovaniLazni_drunkard2` (Heinz Schwarz, townsman) so his daily routine places him at a public tavern, preserving the 'Havel's tavern' location established in the dialogue and journal logs."
- **[MINOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` (npc_quest_text.offer): Father Dominic says 'The monk quoted Aquinas, yet Benesh still sits sour!' immediately after Henry arrives from Sedletz. Dominic hasn't seen Benesh yet to know his reaction.
  - *Proposed Rewrite:* "The monk quoted Aquinas? Hah! A pity Benesh will likely plug his ears to it. I lent my red-bound Quaestiunculae to Heinz Torwart for a wager, and I need it back to show Benesh in Aquinas's own words that a priest may laugh. Fetch it, and you'll have my prayers."
- **[POLISH] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_172].card` (npc_person[kkut_additive_man_172].card): Heinz's persona card mentions he will yield the book if bought a 'jug of house mead', but this bypass does not exist in the quest branches (only the 20 groschen option).
  - *Proposed Bio Update:* "You hold Father Dominic's book of rules for parish priests, the Quaestiunculae, which you believe was a gift to improve your mind. You will not give it back unless a stranger pays you twenty groschen for your trouble. You also owe a heavy dice debt to William Grey. You use long words casually, slur slightly in the evenings, and gesture broadly with your cup. When asked what is wrong, you complain that someone is trying to take your book of rules without proper payment."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Father Dominic"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Heinz Torwart"]
    Target -- "persuade" --> TurnIn["Return to Father Dominic"]
    Target -- "threaten" --> TurnIn["Return to Father Dominic"]
    Target -- "pay" --> TurnIn["Return to Father Dominic"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Complete and satisfying. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Flows perfectly without the optional exposition. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Fallback to threaten works seamlessly. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Intimidation dialogue is punchy and effective. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **PASS** | Economic transaction is smooth and properly logged. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit with appropriate journal entry. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Dominic | `kkut_additive_man_136` | Kuttenberg | `(3129.0, 966.0, 0.0)` | `#player:SetWorldPos({x=3129.0, y=966.0, z=0.0})` |
| **target** | Heinz Torwart | `kkut_additive_man_172` | Kuttenberg | `(3086.6, 857.6, 60.2)` | `#player:SetWorldPos({x=3086.6, y=857.6, z=60.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Father Dominic):** *"God bless you, Henry. I was hoping to see you again."*
2. **Pick Choice:** `"I took Benesh's letter to Sedletz. The monk there says Aquinas holds a man who never makes others laugh sins by defect."` → **Henry:** *"I took Benesh's letter to Sedletz. The monk there says Aquinas holds a man who never makes others laugh sins by defect."*
3. **Father Dominic:** *"The monk quoted Aquinas, yet Benesh still sits sour! I lent my red-bound Quaestiunculae to Heinz Torwart for a wager, and I need it back to show Benesh in Aquinas's own words that a priest may laugh. Fetch it, and you'll have my prayers."*
4. **Pick Choice:** `"Why is Benesh so set against you?"` → **Henry:** *"Why is Benesh so set against you?"*
5. **Father Dominic:** *"Not against me. Against anything that looks like joy. His mother Klara kept him on a short rein: prayers before dawn, no games, no friends, and a God who frowned. She died before she could unlearn any of it, and he took it up as his inheritance. When I joke in the pulpit he hears her turning in her grave. I'd like him to hear Aquinas instead."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Father Dominic:** *"God bless you. Go down the hill from the church to Havel's tavern; Heinz holds court there most days, at a table with a jug in front of him. You'll know him by the talk. He's never short of it."*
8. **HUD Objective:** `Get Father Dominic's book of rules from Heinz.`
9. **Journal Entry:** *"Father Dominic wants his Quaestiunculae back from Heinz Torwart, so he can show Benesh in Aquinas's own words that a priest may laugh. Heinz holds court at Havel's tavern down the hill from the church most days."*
10. **Pick Choice:** `"Father Dominic wants his book of rules back."` → **Henry:** *"Father Dominic wants his book of rules back."*
11. **Heinz Torwart:** *"The Quaestiunculae? The priest gave me that to improve my mind, and improve it it has. A bound book is worth more than any favour he can do me. He can have it back the day he finds me its equal, and not before."*
12. **Pick Choice:** `"You know it belongs to the parish. Don't make me fetch the bailiff."` → **Henry:** *"You know it belongs to the parish. Don't make me fetch the bailiff."*
13. **Heinz Torwart:** *"Alright, alright, take the blasted thing. A man can't even keep a gift these days."*
14. **Journal Entry:** *"I have the book of rules from Heinz Torwart. I should take it back to Father Dominic."*
15. **Opening Greeting (Father Dominic):** *"Walk steadfast, my son. Have you had any luck retrieving my Quaestiunculae from Heinz Torwart? Benesh is growing sourer by the day."*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Father Dominic:** *"Ah, you have it! Now I can put Aquinas in front of the lad. You have my thanks, friend, and my prayers. God go with you."*
18. **Journal Entry:** *"I managed to talk Heinz into handing over the book. Father Dominic thanked me and promised his prayers."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"I took Benesh's letter to Sedletz. The monk ther…"` → `"I'll help you."` → `"Father Dominic wants his book of rules back."` → `"You know it belongs to the parish. Don't make me…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"I took Benesh's letter to Sedletz. The monk ther…"` → `"Why is Benesh so set against you?"` → `"I'll help you."` → `"Father Dominic wants his book of rules back."` → `"You know it belongs to the parish. Don't make me…"` → `"Father Dominic wants his book of rules back."` → `"Hand over the book before I knock some sense int…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"I took Benesh's letter to Sedletz. The monk ther…"` → `"Why is Benesh so set against you?"` → `"I'll help you."` → `"Father Dominic wants his book of rules back."` → `"Hand over the book before I knock some sense int…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"I took Benesh's letter to Sedletz. The monk ther…"` → `"Why is Benesh so set against you?"` → `"I'll help you."` → `"Father Dominic wants his book of rules back."` → `"How about I give you some silver for your troubl…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"I took Benesh's letter to Sedletz. The monk ther…"` → `"Why is Benesh so set against you?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest f813728e4e86
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest f813728e4e86 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest f813728e4e86 --all-paths
```

