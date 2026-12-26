# Letter of the Law (`f813728e4e86`) — Score: **74.8 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Holy Jest* (`merry-salvation`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `6` (`11/19` scripted sequences covered)
- **Follows**: `1b754e7e1163` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** This quest is a highly successful and charming continuation of the 'Holy Jest' arc, masterfully adapting the source story by splitting it to add a localized retrieval objective with excellent character writing. The historical integration of Aquinas's ruling on mirth is seamless. However, there is one severe dialogue logic blocker: if the player fails the Intimidation check, the holder refuses to hand over the book, but the quest graph incorrectly treats this as a success and gives the player the item anyway.

**Player Experience:** Players will enjoy the witty, grounded interaction with Heinz Torwart, whose defense of keeping a parish theology book to 'improve his mind' at the tavern is a perfect example of KCD2's wry tone. The transition from the previous quest via the `opener` is smooth. The only disruption occurs on the failed intimidation path, where the game magically grants the item despite Heinz explicitly refusing.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **19.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **23.9** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **74.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | Plot causality and character motives are superb, but the score is pulled down heavily by a severe logic routing error where a failed 'threaten' check still instantly awards the quest item to the player. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Flawless. The modular exposition handles skipped backstory questions perfectly, and Henry's `opener` accurately bridges the knowledge gained from the predecessor scene without leaps in logic. |
| **Voice & Journal Fluency** | **5 / 5** | Outstanding dialogue. Heinz's lines ('A book on a shelf makes a room a scholar's study. Take it away and it's just a drunkard's corner.') and Father Dominic's compassionate but exasperated tone feel indistinguishable from the shipped game. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | World texture and locations are excellent, but hit a minor snag with the use of the anachronistic modern time unit 'by the minute' in the priest's greeting. |
| **Fun, Stakes & Agency** | **5 / 5** | The stakes are deeply human, and the minor dispute over whether the book was lost via a 'wager' or granted as a 'gift' is exactly the kind of pedestrian, everyday friction that makes KCD2 quests so engaging. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Holy Jest*) | **`SYMPATHETIC`** | The decision to split the 'Holy Jest' storyline to create a dedicated retrieval task for the Quaestiunculae is an excellent adaptation. It gives the player an active role with multiple approaches (pay, persuade, threaten) while preserving Father Dominic's heartfelt sympathy for his dour assistant. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The quest accurately and organically deploys Thomas Aquinas's ruling from Summa Theologiae II-II, q. 168, a. 4 (that those who are burdensome to others' recreation by lacking mirth 'sin by defect'), authentically grounding the theological dispute. |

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

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.dialogue_graph` (npc_quest_lines.threaten_no): If Henry fails the Intimidation check (`threaten_no`), Heinz explicitly refuses ('You wouldn't dare strike a lettered man.'), but the plot incorrectly proceeds directly to `log_handed`, giving Henry the item anyway as if he had succeeded.
  - **Option 1:** Re-route the dialogue so `threaten_no` exits the conversation without giving the item, leaving Henry to carefully steal it or return to try paying.
  - **Option 2:** Add a follow-up node where Henry forcibly beats or snatches the book from him anyway, triggering a custom 'I took it by force' journal log and a local reputation hit.

### B. Auto-Fixable by Model Pass (`2` issues)

- **[MINOR] M02** (bible_period) at `npc_quest_lines.greet_owed` (M02): Matched `minute`: Modern time unit (`minute`/`minutes`) prohibited by `bible.md` §5.3 & §8. — The phrase 'by the minute' uses a modern time unit, prohibited by `bible.md` §5.3 & §8.
  - *Current:* "Walk steadfast, my son. Have you had any luck retrieving my Quaestiunculae from Heinz Torwart? Benesh is growing sourer by the minute."
  - *Proposed Rewrite:* "Walk steadfast, my son. Have you had any luck retrieving my Quaestiunculae from Heinz Torwart? Benesh is sourer every time I look at him."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up `greet_offer` sequence has an empty string, meaning the giver stays awkwardly silent before the dialogue menu opens.
  - *Proposed Rewrite:* "Walk steadfast, lad. If you've come from the churchyard, I hope Benesh hasn't soured your mood."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth, well-stitched dialogue with excellent exposition delivery. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Safely avoids referencing Klara/the mother's backstory if the player chooses to skip asking about it. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | When 'threaten_no' triggers (failed intimidation check), the NPC refuses verbally, but the dialogue immediately advances to 'log_handed', granting Henry the item regardless. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Successful intimidation resolves logically with appropriate dialogue. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **PASS** | Henry sacrifices his own 20 groschen to help the penniless priest; perfectly aligned with the initial warning that Dominic had no coin to reward him. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean, logical abandonment state. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Dominic | `kkut_additive_man_136` | Kuttenberg | `(3100.7, 962.0, 63.3)` | `#player:SetWorldPos({x=3100.7, y=962.0, z=63.3})` |
| **target** | Heinz Torwart | `kkut_additive_man_172` | Kuttenberg | `(3086.6, 857.6, 60.2)` | `#player:SetWorldPos({x=3086.6, y=857.6, z=60.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"I took Benesh's letter to Sedletz. The monk there says Aquinas holds a man who never makes others laugh sins by defect."` → **Henry:** *"I took Benesh's letter to Sedletz. The monk there says Aquinas holds a man who never makes others laugh sins by defect."*
2. **Father Dominic:** *"So the monk quoted Aquinas, and Benesh still sits there sour. I lent my Quaestiunculae, a little book bound in red leather, to Heinz Torwart for a wager. Fetch it back. I have no coin, but I'll pray for you."*
3. **Pick Choice:** `"Why is Benesh so set against you?"` → **Henry:** *"Why is Benesh so set against you?"*
4. **Father Dominic:** *"Not against me. Against anything that looks like joy. His mother Klara kept him on a short rein: prayers before dawn, no games, no friends, and a God who frowned. She died before she could unlearn any of it, and he took it up as his inheritance. When I joke in the pulpit he hears her turning in her grave. I'd like him to hear Aquinas instead."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Father Dominic:** *"God bless you. Go down the hill from the church to Havel's tavern; Heinz holds court there most days, at a table with a jug in front of him. You'll know him by the talk. He's never short of it."*
7. **HUD Objective:** `Get Father Dominic's book of rules from Heinz.`
8. **Journal Entry:** *"Father Dominic wants his Quaestiunculae back from Heinz Torwart, so he can show Benesh in Aquinas's own words that a priest may laugh. Heinz holds court at Havel's tavern down the hill from the church most days."*
9. **Pick Choice:** `"Father Dominic wants his book of rules back."` → **Henry:** *"Father Dominic wants his book of rules back."*
10. **Heinz Torwart:** *"The Quaestiunculae? The priest gave me that to improve my mind, and improve it it has. A bound book is worth more than any favour he can do me. He can have it back the day he finds me its equal, and not before."*
11. **Pick Choice:** `"You know it belongs to the parish. Don't make me fetch the bailiff."` → **Henry:** *"You know it belongs to the parish. Don't make me fetch the bailiff."*
12. **Heinz Torwart:** *"Alright, alright, take the blasted thing. A man can't even keep a gift these days."*
13. **Journal Entry:** *"I have the book of rules from Heinz Torwart. I should take it back to Father Dominic."*
14. **Opening Greeting (Father Dominic):** *"Walk steadfast, my son. Have you had any luck retrieving my Quaestiunculae from Heinz Torwart? Benesh is growing sourer by the minute."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Father Dominic:** *"Ah, you have it! Now I can put Aquinas in front of the lad. You have my thanks, friend, and my prayers. God go with you."*
17. **Journal Entry:** *"I managed to talk Heinz into handing over the book. Father Dominic thanked me and promised his prayers."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"I took Benesh's letter to Sedletz. The monk ther…"` → `"I'll help you."` → `"Father Dominic wants his book of rules back."` → `"You know it belongs to the parish. Don't make me…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"I took Benesh's letter to Sedletz. The monk ther…"` → `"Why is Benesh so set against you?"` → `"I'll help you."` → `"Father Dominic wants his book of rules back."` → `"You know it belongs to the parish. Don't make me…"` → `"Hand over the book before I knock some sense int…"` → `"I have what you asked for."`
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

