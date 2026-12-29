# Singing for Supper (`50e1ad8485c0`) — Score: **73.2 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Singing for Supper* (`no-more-fables`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `6` (`11/19` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest 'Singing for Supper' is a solid, historically grounded retrieve errand that successfully adapts the archival record of a Kuttenberg preacher banned from telling fables. However, it suffers from a few execution flaws: the journal for the 'pay' branch uses immersion-breaking meta-language ('reimbursed me... at hand-in'), the giver's dialogue is slightly robotic, and the giver's bio claims he plays in Kuttenberg taverns despite his daily routine keeping him entirely in Suchdol. Additionally, the quest drops the specific punchline of the source story (the condition not to sing the 'pear tree' tale).

**Player Experience:** Players will experience a straightforward but flavorful fetch quest. The setup is compelling, contrasting a terrified preacher with a carefree musician. The paths work mechanically, but players who choose to pay for the book will read a jarringly transactional journal entry. The resolution feels a bit abrupt, missing the comedic potential of the source story's conditional handover.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **18.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **73.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot causality and motives are sound, but the resolution is slightly generic and misses the specific conditional handover from the source story. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | No epistemic leaks. Henry's knowledge of the vicar forbidding the tales is properly established in the initial offer, ensuring the minimal exposition path makes sense. |
| **Voice & Journal Fluency** | **3 / 5** | The 'pay' branch journal uses immersion-breaking meta-language ('reimbursed me twenty-five groschen at hand-in'), and William's thanks line ('ask me whatever you like besides') reads like a prompt instruction leaking into dialogue. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent use of historical context (the vicar, fables, the levy), but the routine mismatch for William Horner slightly undermines the world texture. |
| **Fun, Stakes & Agency** | **4 / 5** | Good stakes for both characters, but the resolution lacks the humor of the 'pear tree' story condition from the source. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Singing for Supper*) | **`PARTIAL_DRIFT`** | The quest successfully adapts the core premise of the preacher and the musician, but it drops the specific punchline from the source story where Kramer lends the book on the condition that William swears not to sing the bawdy tale about the priest and the pear tree. Instead, Kramer just hands it over generically. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The quest accurately reflects the 1393 consistory acts regarding the Kutná Hora preacher banned from telling fables, and the fear of the vicar and the levy are well-integrated into the dialogue. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Gottfried Kramer's bio and routine match perfectly. However, William Horner's bio and self-account claim he spends his afternoons playing in Kuttenberg taverns, but his KCD2 daily routine keeps him entirely in Suchdol (at the peasants' parcel and Aulitz's camp).

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | William Horner (`ksuc_man_45`) | musician | villager_or_trade (~338g): clothes: Tunic, Merchant's coat; headwear: Pointy cap | **`UPDATE_BIO`** | Bio and self-account claim he plays in Kuttenberg taverns, but his routine is entirely in Suchdol. Needs bio updates to reflect that he plays for the men at the Suchdol camp. |
| **target** | Gottfried Kramer (`kkut_additive_man_39`) | townsman | burgher (~417g): clothes: Gallant coat; headwear: Embroidered chaperon | **`PASS`** | Bio, persona, and routine (pacing the Kuttenberg market) align perfectly. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L05** (source_fidelity) at `npc_quest_lines.persuade_yes` (Source Story Adaptation): The quest drops the specific punchline from the source story where Kramer lends the book on the condition that William swears not to sing the bawdy tale about the priest and the pear tree. Instead, Kramer just hands it over generically.
  - **Option 1:** Rewrite the `persuade` branch so Kramer demands Henry make William swear not to sing the pear tree story.
  - **Option 2:** Keep the current generic handover but add a line in `thanks` where William immediately starts singing the pear tree story.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L01** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_paid` (npc_quest_lines.log_completed_paid): The journal entry uses immersion-breaking meta-language ('reimbursed me twenty-five groschen at hand-in') which violates Henry's first-person, grounded journal voice.
  - *Proposed Rewrite:* "I paid Gottfried Kramer a few groschen for the book of fables and brought it back to William. He was thrilled and paid me well for my trouble."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[ksuc_man_45].self_account` (npc_person[ksuc_man_45].self_account): William's self-account claims he plays the lute in Kuttenberg taverns, but his KCD2 daily routine keeps him entirely in Suchdol.
  - *Proposed Bio Update:* "I'm a musician, though my brothers would call me a layabout. I play the lute here in Suchdol, singing tales for the men at the camp when they have a bit of silver to spare. A good tune is worth a pint, and a good story is worth a groschen. It beats breaking your back in the dirt, which is all my brothers know how to do. I just want to play my songs and keep my hands clean."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[ksuc_man_45].long_bio` (npc_person[ksuc_man_45].long_bio): William's long_bio claims he walks to Kuttenberg to play in taverns, contradicting his Suchdol-only daily routine.
  - *Proposed Bio Update:* "William wakes late in the farmhouse at Suchdol, long after his brothers John, Robert, and Roger have gone to the fields or the woods. He eats whatever his sister-in-law Margery has left out, ignoring the sharp tongue of his sister Emma. By midday, he walks over to the camp at Suchdol with his lute slung over his shoulder. He spends the afternoon tapping his foot and playing for pennies and pints for the men there. He stays until the crowd thins, sleeping sometimes in the hayloft or stumbling back to the farmhouse in the dark.

His greatest trouble is a book of fables he needs for his songs. He used to walk to the Kuttenberg church just to hear Gottfried Kramer preach old tales like Bruncvík and the lion or the Trojan women. William would memorise them and sing them later. But Vicar Osbert frightened Kramer into silence before Lent, forbidding the fables. Kramer locked his written book of tales away. On Saint Mark's day, William offered the preacher twenty groschen for it, ... as if keeping time to a tune only he hears. He speaks smoothly, avoiding the heavy peasant grunt of his brothers. He is vain about his soft hands, which have never touched a plough. He fears being levied for the war and sent to die on a pike, or worse, losing his lute. He will never admit that he relies on John's charity to eat when the camp is empty."
- **[MINOR] L04** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_text.thanks` (npc_quest_text.thanks): William's thanks line ('ask me whatever you like besides') is clunky and reads like a prompt instruction leaking into the dialogue.
  - *Proposed Rewrite:* "You got it! My thanks, lad. Here's the coin I promised you. Now I can finally learn some new tunes!"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Works well, though the thanks dialogue is slightly clunky. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Henry knows about the vicar from the offer, so the persuade line makes sense even without asking 'more'. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Fallback to threaten works smoothly. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threaten branch resolves logically. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **MINOR_ISSUES** | The journal entry uses immersion-breaking meta-language ('reimbursed me... at hand-in'). |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | William Horner | `ksuc_man_45` | Suchdol | `(649.3, 3258.9, 145.1)` | `#player:SetWorldPos({x=649.3, y=3258.9, z=145.1})` |
| **target** | Gottfried Kramer | `kkut_additive_man_39` | Kuttenberg | `(3156.0, 666.9, 53.3)` | `#player:SetWorldPos({x=3156.0, y=666.9, z=53.3})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (William Horner):** *"Ay, fellah! Come listen to a tune... though I'm fresh out of new ones, sakra."*
2. **Pick Choice:** `"You look like you're missing a string. What's wrong?"` → **Henry:** *"You look like you're missing a string. What's wrong?"*
3. **William Horner:** *"I can't earn my keep without good stories, and Father Kramer locked away his book of fables after the vicar forbade them. Fetch it for me, and I'll pay you twenty-five groschen."*
4. **Pick Choice:** `"Why is the preacher so afraid of this vicar?"` → **Henry:** *"Why is the preacher so afraid of this vicar?"*
5. **William Horner:** *"Osbert rules his preachers with an iron fist. Kramer is terrified of losing his place, so he cowers in the dark instead of sharing a good story."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **William Horner:** *"My thanks, lad. You'll find Kramer around the market over in Kuttenberg. He spends his days pacing the stalls there."*
8. **HUD Objective:** `Get the book of fables from Gottfried Kramer.`
9. **Journal Entry:** *"William Horner asked me to get a book of fables from Gottfried Kramer, who can usually be found pacing around the market in Kuttenberg."*
10. **Pick Choice:** `"William Horner sent me for your book of fables."` → **Henry:** *"William Horner sent me for your book of fables."*
11. **Gottfried Kramer:** *"I cannot! If I let him sing those tales in a tavern, Vicar Osbert will hear of it and cast me out. I'd sooner burn it."*
12. **Pick Choice:** `"The vicar forbade your tales, so you have no use for the book anymore. Why keep it hidden away?"` → **Henry:** *"The vicar forbade your tales, so you have no use for the book anymore. Why keep it hidden away?"*
13. **Gottfried Kramer:** *"Heaven help me, you speak the truth. Take it, before I lose my nerve."*
14. **Journal Entry:** *"I have the book of fables from Gottfried Kramer. I should take it back to William Horner."*
15. **Opening Greeting (William Horner):** *"Ay lad! Have you had any luck prying my book of fables from Kramer yet?"*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **William Horner:** *"You got it! My thanks, lad, here are the twenty-five groschen I promised, and ask me whatever you like besides."*
18. **Journal Entry:** *"I managed to talk the book of fables out of Gottfried Kramer and brought it to William."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're missing a string. What's wr…"` → `"I'll help you."` → `"William Horner sent me for your book of fables."` → `"The vicar forbade your tales, so you have no use…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're missing a string. What's wr…"` → `"Why is the preacher so afraid of this vicar?"` → `"I'll help you."` → `"William Horner sent me for your book of fables."` → `"The vicar forbade your tales, so you have no use…"` → `"William Horner sent me for your book of fables."` → `"Hand it over, Preacher, or I'll show you what a …"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're missing a string. What's wr…"` → `"Why is the preacher so afraid of this vicar?"` → `"I'll help you."` → `"William Horner sent me for your book of fables."` → `"Hand it over, Preacher, or I'll show you what a …"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"You look like you're missing a string. What's wr…"` → `"Why is the preacher so afraid of this vicar?"` → `"I'll help you."` → `"William Horner sent me for your book of fables."` → `"What if I offer a few groschen for your trouble?"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're missing a string. What's wr…"` → `"Why is the preacher so afraid of this vicar?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 50e1ad8485c0
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 50e1ad8485c0 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 50e1ad8485c0 --all-paths
```

