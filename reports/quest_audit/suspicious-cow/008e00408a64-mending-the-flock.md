# Mending the Flock (`008e00408a64`) — Score: **93.7 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Words at the Well* (`suspicious-cow`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `5` (`9/12` scripted sequences covered)
- **Follows**: `68a8068f1368` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The third and final scene of the 'Words at the Well' arc is an outstanding, emotionally resonant 'deliver' quest that perfectly nails the KCD2 tone. The dialog is beautifully written, showing real humanity and low-stakes redemption without over-sentimentalising. Epistemic hygiene is strictly maintained (e.g., Andrew needing the letter read to him, Gregory accurately knowing about the past exile but not the current cow). The only flaws are minor generation glitches (truncations in the long bios) and a slight lexical misunderstanding by the LLM of how the phrase 'God willing' applies to time.

**Player Experience:** Players will find this a satisfying, quiet conclusion to the 3-part chain. Delivering the priest's apology letter to the gruff, defensive farmer feels earned, and the reward (an old pilgrim's badge) is a suitably modest, personal token. The option to break the seal and read the letter provides a lovely moment of character depth for Father Gregory without breaking immersion.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.5** | 20.0 |
| **Overall Quality Score** | **93.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Flawless causal logic closing out the 3-part chain. The letter delivery mechanic perfectly fits the priest's inability to face the farmer himself. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Impeccable. The letter text is appropriately vague ('your kin', 'the new beast') just in case it is intercepted, and Andrew's reaction ('I'll have someone read it to me') respects period literacy constraints. |
| **Voice & Journal Fluency** | **4 / 5** | Dialogue is a 5/5, but the score drops slightly due to the LLM forcing 'God willing' into past-tense bio sentences, betraying a slight lack of idiomatic understanding. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent use of landmark directions, period-appropriate rewards (pilgrim's badge), and a dry, gallows-humour death log for the priest. |
| **Fun, Stakes & Agency** | **5 / 5** | Provides a very satisfying, emotionally grounded conclusion to the 'cow in the dark' mystery with genuine human stakes. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Words at the Well*) | **`SYMPATHETIC`** | A beautifully sympathetic conclusion to the authored story that resolves the tension created by the previous scenes with a quiet, grace-filled apology. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Perfectly grounded. The letter's contents, the parish dynamics, and the avoidance of church correspond nicely to the 1379 Prague archidiaconal visitation records concerning parish boycotts over personal grievances. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The cast bios contain a few LLM-induced glitches, including a misuse of the phrase 'God willing' for past events, and literal string truncations in the long_bio fields.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Father Gregory (`ksta_additive_man_16`) | priest | clergy (~502g): headwear: Cleric's hood | **`UPDATE_BIO`** | Uses 'God willing' (Deo volente) incorrectly to describe events that have already happened. His long_bio contains a glitched truncation ('lead by ... when'). |
| **target** | Andrew (`ksta_man_1`) | farmer | villager_or_trade (~251g): clothes: Tunic; headwear: Coif, Silesian cap; weapons: Carpenter's axe (axe) | **`UPDATE_BIO`** | His long_bio contains a severe string truncation glitch in the middle ('His younger ... and 'shit' whenever'). Otherwise excellent. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MINOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[ksta_man_1].long_bio` (npc_person[ksta_man_1].long_bio): The LLM suffered a severe string truncation/glitch in the middle of the bio, outputting: 'The root of his isolation goes back seven years. His younger ... and 'shit' whenever he strikes a stone with his hoe.'
  - *Proposed Bio Update:* "Andrew wakes before the sun touches the hills around Old Kutna. He sleeps on a hard straw pallet in the draughty corner of the third house, rising while the air is still biting. His first act of the day is to kick the ashes in the hearth and shout for his hired man, Havel, to fetch water. They eat a thin oat gruel in silence. By first light, Andrew is out in his fields. The soil on his parcel is heavy and choked with stones. He spends the morning bent over a hoe or wrestling with a stubborn plough, sweating heavily and swearing at the earth. He takes no midday rest, only stopping to drink from a wooden flask and eat a wedge of hard cheese. At dusk, he tends to his new cow, brushing her hide and ensuring the barn is barred tight. He rarely leaves his holding. He does not go to the tavern, he does not speak to his neighbours, and he avoids the church entirely. The root of his isolation goes back seven years. His younger sister was driven from the village, and he holds a bitter grudge. He says 'kurva' and 'shit' whenever he strikes a stone with his hoe. He spits on the ground when the church is mentioned. He is vain about his endurance and his ability to survive without the village's help. He is terrified that his secret will be exposed, bringing the law down on his sister's boy. He will never admit that the isolation has nearly broken his spirit, or that he misses Hedvika fiercely."
- **[MINOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[ksta_additive_man_16].long_bio` (npc_person[ksta_additive_man_16].long_bio): A truncation glitch occurs in Gregory's bio as well: '...Gregory tries to lead by ... when he does not know what else to say.'
  - *Proposed Bio Update:* "Father Gregory wakes before first light in the small, draughty room behind the church in Old Kutna. He begins his day with the offices, praying alone before the altar. By mid-morning, he is usually out in the village, checking on the sick or trying to mediate small disputes, rubbing his forehead with a thumb and forefinger when the bickering grows too loud. He returns to the church at midday for prayer, then spends the afternoon going over the parish accounts or attempting to dictate letters to his clerk. In the evening, he shares a meager supper of bread and whatever pottage the older women of the parish have left for him, before reading by candlelight and going to sleep on a hard pallet. His hands are soft for a Kuttenberg man, though he often wrings them together when anxious. He arrived in Old Kutna just before Lent last year, taking over a parish that had grown sullen and fearful under his predecessor, Father Edmund. Edmund was a harsh man who ruled with a rod, and Gregory tries to lead by gentleness, often falling silent when he does not know what else to say. He completely avoids profanity, finding it unbecoming of his station, though he is occasionally exasperated by the stubbornness of his flock. He is slightly vain about his patience, believing it makes him a better shepherd than Edmund, but he is deeply frightened of conflict and authority, terrified that the bishop's men or the bailiff will find fault with his gentle approach."
- **[POLISH] L01** (voice_fluency) `[fix:UPDATE_BIO]` at `npc_person[ksta_additive_man_16].self_account` (npc_person[ksta_additive_man_16].self_account): Father Gregory uses 'God willing' (which implies a future conditional) to describe an event that already happened ('I arrived just before Lent last year to take up the church, God willing.').
  - *Proposed Bio Update:* "I'm the parish priest here in Old Kutna. I arrived just before Lent last year to take up the church, by the grace of God. It isn't an easy posting, for the people here work hard and have little to show for it, and the war has made everyone fearful. I try to guide them gently, to offer the solace of the Almighty rather than the rod of punishment. I spend my days tending to the sick, saying mass, and praying for those who are lost in these dark times."
- **[POLISH] L02** (voice_fluency) `[fix:UPDATE_BIO]` at `npc_opinion[ksta_additive_man_16->ksta_additive_man_17].text` (npc_opinion[ksta_additive_man_16->ksta_additive_man_17].text): Similar to the self_account, Gregory uses 'God willing' inappropriately for a present/past burden state ('It's a heavy burden to bear, God willing.').
  - *Proposed Bio Update:* "Anthony is a difficult matter. I trusted him with some of the parish silver, and he betrayed that trust to settle his own debts. It's a heavy burden to bear, Lord have mercy."
- **[POLISH] L05** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.opener` (npc_quest_lines.opener): Henry calls it 'that apology letter' in the opener, making Gregory's immediate response 'so I've written this apology' sound slightly repetitive.
  - *Proposed Rewrite:* "I'm ready to take that letter to Andrew now."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth, poignant, and mechanically sound. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | The log and dialog update cleanly without relying on skipped exposition. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **PASS** | The custom letter text is excellent, and the log accurately describes its contents. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Gregory's rebuke for keeping the letter is well-written, and the log cleanly documents the failure state. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard clean abort. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Gregory | `ksta_additive_man_16` | Old Kutna | `(2778.4, 942.9, 82.9)` | `#player:SetWorldPos({x=2778.4, y=942.9, z=82.9})` |
| **target** | Andrew | `ksta_man_1` | Old Kutna | `(3087.6, 1359.2, 98.8)` | `#player:SetWorldPos({x=3087.6, y=1359.2, z=98.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Father Gregory):** *"God bless you, my son. Could you do one more kindness for me?"*
2. **Pick Choice:** `"I can take that apology letter to Andrew now."` → **Henry:** *"I can take that apology letter to Andrew now."*
3. **Father Gregory:** *"The church wronged his family terribly, so I've written this apology. I can't take it myself, he'd shut the door in my face. Put it in his hand, lad, and I'll give you my old pilgrim's badge."*
4. **Pick Choice:** `"Why would he shut the door in your face?"` → **Henry:** *"Why would he shut the door in your face?"*
5. **Father Gregory:** *"My predecessor drove his sister from the parish years ago. The poor man has hated the church, and anyone wearing a cassock, ever since."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Father Gregory:** *"Praise be, lad. God willing, this will mend a bitter wound. You'll find him working the earth right by the village well, just a hundred paces or so to the south-east of my door."*
8. **HUD Objective:** `Deliver Father Gregory's letter to Andrew.`
9. **Journal Entry:** *"Father Gregory gave me a sealed letter for Andrew at the third house. It seems the priest wants to make amends for an old wrong."*
10. **Pick Choice:** `"I have a letter for you. From Father Gregory."` → **Henry:** *"I have a letter for you. From Father Gregory."*
11. **Andrew:** *"The priest? Kurva, what does he want with me? Give it here. I'll have someone read it to me, but I expect nothing but lies."*
12. **Journal Entry:** *"I handed the letter to Andrew. Father Gregory will want to hear it."*
13. **Opening Greeting (Father Gregory):** *"Bless yourself, my son. Has my letter of apology found its way into Andrew's hands yet?"*
14. **Pick Choice:** `"I gave your letter to Andrew."` → **Henry:** *"I gave your letter to Andrew."*
15. **Father Gregory:** *"God bless you, friend. A small step, but a necessary one. Here is the badge I promised you, may it keep you safe on the roads."*
16. **Journal Entry:** *"I handed the letter to Andrew, and the priest gave me an old pilgrim's badge just as he promised."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"I can take that apology letter to Andrew now."` → `"I'll help you."` → `"I have a letter for you. From Father Gregory."` → `"I gave your letter to Andrew."`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"I can take that apology letter to Andrew now."` → `"Why would he shut the door in your face?"` → `"I'll help you."` → `"I have a letter for you. From Father Gregory."` → `"I gave your letter to Andrew."`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"I can take that apology letter to Andrew now."` → `"Why would he shut the door in your face?"` → `"I'll help you."` → `"I've changed my mind. I won't deliver your lette…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"I can take that apology letter to Andrew now."` → `"Why would he shut the door in your face?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 008e00408a64
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 008e00408a64 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 008e00408a64 --all-paths
```

