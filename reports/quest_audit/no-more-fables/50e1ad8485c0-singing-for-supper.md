# Singing for Supper (`50e1ad8485c0`) — Score: **73.2 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Singing for Supper* (`no-more-fables`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `6` (`11/19` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest closely adapts a historical record of a Kuttenberg preacher banned from telling fables. The narrative is well-grounded, and the characters' voices are authentic to 1403 Bohemia. The primary issues are mechanical and structural: a broken economy where the player can lose 20 groschen without reimbursement despite the giver's bio promising payment, and an epistemic journal bug where failing a threat check still triggers a journal log claiming the NPC was successfully frightened.

**Player Experience:** The player enjoys a thematic, historically rich interaction uncovering local church politics and a musician's need for material. However, those who choose to pay the preacher out of pocket will feel cheated when the giver offers no monetary reward, and those who steal the book after failing dialogue checks will notice their journal falsely claims they successfully intimidated the preacher.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.6** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **73.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | Economic plausibility is broken on the `pay` branch, and the giver's bio explicitly states he would pay 20 groschen, which contradicts the actual zero-groschen game reward. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Cross-branch journal bleed occurs on fallback paths: failing a threaten check and stealing the item still logs that the threat succeeded. |
| **Voice & Journal Fluency** | **5 / 5** | Excellent, dry dialogue that perfectly captures class distinctions. Lines like 'I fear the vicar's judgment more than your fists, vagrant' are spot on. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Brilliant integration of the historical record regarding the Kuttenberg preacher, references to St. Mark's day, and the reality of levies. |
| **Fun, Stakes & Agency** | **4 / 5** | A solid, low-stakes hook that reveals interesting world details, though it lacks a tangible reward or secondary twist to elevate the conclusion. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Singing for Supper*) | **`SYMPATHETIC`** | The quest excellently adapts the historical record of the Kuttenberg preacher forced to swear off fables, focusing on a musician seeking his now-useless book. Compressing the story into a simple retrieve without showing a live sermon is a valid and pragmatic engine adaptation. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Perfectly grounded. Incorporates the exact details from the 1393 Consistory acts (a vicar banning fables, the preacher's fear of losing his position) naturally into the dialogue, alongside authentic period concerns like the bailiff's levy. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `retrieve` of a custom book from the preacher (persuade / pay / steal) handed on to the musician; the book can carry a page or two of real text since custom books are in scope. No sermon is heard: the halved congregation is in the preacher's card and his routine is untouched.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Consistory acts 1392–1393 and 1396–1398 (#1684)** (*Direct Bohemian Archival Record*, 1393 · Kutná Hora (Montibus Chuttnis)): A preacher from Kutná Hora is made to swear under threat of imprisonment that he will stop telling fables and apocryphal stories to the people, and that he will neither laugh nor cry during his sermons.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 109 [Record #1684]. — [Primary Edition](https://www.rbmonline.cz/portal/book/461?lpage=109) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/461/127.jpg)
  - *Primary Excerpt (trans.):* "promised that he henceforth will not preach fables (?) or other apocryphal writings to the people, but only the gospel and holy scripture approved by holy fathers, as catholic preachers are accustomed to preach, and promised in sermons neither to laugh nor..."
- **Consistory acts 1401–1404 (#4138)** (*Direct Bohemian Archival Record*, 1404 · Škvorec (castrum Sqworcz)): A poor man named Mathias lends a paper volume bound in parchment, containing a treatise on penance and a statute of Archbishop Arnestus, to Wenceslaus, the chaplain of Škvorec castle.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. část IV (1401-1404) (1898), p. 318 [Record #4138]. — [Primary Edition](https://www.rbmonline.cz/portal/book/448?lpage=318) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/448/332.jpg)
  - *Primary Excerpt (trans.):* "dominus Mathias the poor in the presence of dominus Wenceslaus chaplain of the castle Škvorec, yielded to the same dominus Wenceslaus the chaplain a certain book on paper concerning penance and confession, which begins 'to the honor of the holy Trinity', an..."
- **Old Czech Bruncvík, Kronika trojánská & Příběhy římské (Gesta Romanorum), late 14th c.** (*Primary Period Work / Event*, Late 14th c. · Kingdom of Bohemia): The shared narrative stock between pulpit exempla and tavern entertainment in late-14th-century Bohemian towns.
  - *Citation:* Příběhy římské: Staročeská Gesta Romanorum, ed. František Šimek (Prague, 1967, rbmonline book 1514); Old Czech Bruncvík & Kronika trojánská (late 14th c.). — [Primary Edition](https://www.rbmonline.cz/portal/book/1514)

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
            <h3>Consistory acts 1392–1393 and 1396–1398 (#1684)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1393 · Kutná Hora (Montibus Chuttnis)</p>
          <p>A preacher from Kutná Hora is made to swear under threat of imprisonment that he will stop telling fables and apocryphal stories to the people, and that he will neither laugh nor cry during his sermons.</p>
          <blockquote class="source-quote">&ldquo;promised that he henceforth will not preach fables (?) or other apocryphal writings to the people, but only the gospel and holy scripture approved by holy fathers, as catholic preachers are accustomed to preach, and promised in sermons neither to laugh nor to cry under penalty...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 109 [Record #1684].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/461?lpage=109" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/461/127.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1401–1404 (#4138)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1404 · Škvorec (castrum Sqworcz)</p>
          <p>A poor man named Mathias lends a paper volume bound in parchment, containing a treatise on penance and a statute of Archbishop Arnestus, to Wenceslaus, the chaplain of Škvorec castle.</p>
          <blockquote class="source-quote">&ldquo;dominus Mathias the poor in the presence of dominus Wenceslaus chaplain of the castle Škvorec, yielded to the same dominus Wenceslaus the chaplain a certain book on paper concerning penance and confession, which begins &#x27;to the honor of the holy Trinity&#x27;, and the second tract t...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. část IV (1401-1404) (1898), p. 318 [Record #4138].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/448?lpage=318" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/448/332.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech Bruncvík, Kronika trojánská &amp; Příběhy římské (Gesta Romanorum), late 14th c.</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">Late 14th c. · Kingdom of Bohemia</p>
          <p>The shared narrative stock between pulpit exempla and tavern entertainment in late-14th-century Bohemian towns.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Příběhy římské: Staročeská Gesta Romanorum, ed. František Šimek (Prague, 1967, rbmonline book 1514); Old Czech Bruncvík &amp; Kronika trojánská (late 14th c.).</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1514" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L01** (reward_world) at `npc_quest_lines.reward_class` (Path 5 / Giver Bio): The giver's bio promises he 'would gladly pay twenty groschen for it', but the quest's mechanical reward is 0 groschen (only offering to answer questions). If the player takes the `pay` branch, they spend 20 groschen and suffer a net loss for the quest.
  - **Option 1:** Add a `reward_groschen` payout (e.g., 30 groschen) to reimburse the player and match the bio's stakes.
  - **Option 2:** Change Horner's bio and dialogue to explicitly state he has no coin but will trade a valuable secret or favor instead.
- **[MAJOR] L02** (epistemic) at `npc_quest_lines.log_completed_threatened` (P3.14 - P3.19): If Henry fails the `threaten` check (`threaten_no`) and acquires the book via gameplay (stealing), the hand-in still incorrectly fires `log_completed_threatened` ('I frightened Gottfried Kramer into handing over the book...'), contradicting the failed dialogue.
  - **Option 1:** Add a dedicated `TalkedToHolderSteal` graph condition and `log_completed_stolen` log.
  - **Option 2:** Generalize `log_completed_threatened` (and others) to simply state 'I got the book from Kramer' so it accommodates both successful dialogue and post-failure theft.

### B. Auto-Fixable by Model Pass (`2` issues)

- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The `greet_offer` line is empty, meaning the giver just stares silently before the UI prompt appears.
  - *Proposed Rewrite:* "Ay, lad! Stop a moment. You look like a man with good legs and an ear for a story."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — The `opener` uses a generic placeholder rather than contextualizing Henry's approach.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You've got a story to tell?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to William Horner"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Gottfried Kramer"]
    Target -- "persuade" --> TurnIn["Return to William Horner"]
    Target -- "threaten" --> TurnIn["Return to William Horner"]
    Target -- "pay" --> TurnIn["Return to William Horner"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Works cleanly; exposition flows well. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Clean epistemic gating; Henry relies on the hook's knowledge to persuade. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Fires the wrong journal log upon completion, falsely claiming a successful threat after the check failed. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Smooth coercion path with excellent voice. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **MINOR_ISSUES** | Player loses 20 groschen out of pocket with no reimbursement from the giver. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean refusal. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | William Horner | `ksuc_man_45` | Suchdol | `(649.3, 3258.9, 145.1)` | `#player:SetWorldPos({x=649.3, y=3258.9, z=145.1})` |
| **target** | Gottfried Kramer | `kkut_additive_man_39` | Kuttenberg | `(3156.0, 666.9, 53.3)` | `#player:SetWorldPos({x=3156.0, y=666.9, z=53.3})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **William Horner:** *"I can't earn my keep without good stories. Father Kramer locked away his little book of fables after the vicar forbade them. Get it for me, and I'll answer whatever you want to ask me."*
3. **Pick Choice:** `"Why is the preacher so afraid of this vicar?"` → **Henry:** *"Why is the preacher so afraid of this vicar?"*
4. **William Horner:** *"Osbert rules his preachers with an iron fist. Kramer is terrified of losing his place, so he cowers in the dark instead of sharing a good story."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **William Horner:** *"My thanks, lad. You'll find Kramer around the church over in Kuttenberg. He spends his days pacing the yard there."*
7. **HUD Objective:** `Get the book of fables from Gottfried Kramer.`
8. **Journal Entry:** *"William Horner asked me to get a book of fables from Gottfried Kramer, who can usually be found around the Kuttenberg church."*
9. **Pick Choice:** `"William Horner sent me for your book of fables."` → **Henry:** *"William Horner sent me for your book of fables."*
10. **Gottfried Kramer:** *"I cannot! If I let him sing those tales in a tavern, Vicar Osbert will hear of it and cast me out. I'd sooner burn it."*
11. **Pick Choice:** `"The vicar forbade your tales, so you have no use for the book anymore. Why keep it hidden away?"` → **Henry:** *"The vicar forbade your tales, so you have no use for the book anymore. Why keep it hidden away?"*
12. **Gottfried Kramer:** *"Heaven help me, you speak the truth. Take it, before I lose my nerve."*
13. **Journal Entry:** *"I have the book of fables from Gottfried Kramer. I should take it back to William Horner."*
14. **Opening Greeting (William Horner):** *"Ay lad! Have you had any luck prying my book of fables from Kramer yet?"*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **William Horner:** *"You got it! My thanks, lad. Whatever you want to know from me now, you just ask."*
17. **Journal Entry:** *"I managed to talk the book of fables out of Gottfried Kramer and brought it to William."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"William Horner sent me for your book of fables."` → `"The vicar forbade your tales, so you have no use…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why is the preacher so afraid of this vicar?"` → `"I'll help you."` → `"William Horner sent me for your book of fables."` → `"The vicar forbade your tales, so you have no use…"` → `"Hand it over, Father, or I'll show you what a re…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why is the preacher so afraid of this vicar?"` → `"I'll help you."` → `"William Horner sent me for your book of fables."` → `"Hand it over, Father, or I'll show you what a re…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"Is there anything I can help you with?"` → `"Why is the preacher so afraid of this vicar?"` → `"I'll help you."` → `"William Horner sent me for your book of fables."` → `"What if I offer a few groschen for your trouble?"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why is the preacher so afraid of this vicar?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 50e1ad8485c0
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 50e1ad8485c0 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 50e1ad8485c0 --all-paths
```

