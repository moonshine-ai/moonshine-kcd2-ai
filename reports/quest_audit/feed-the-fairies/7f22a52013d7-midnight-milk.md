# Midnight Milk (`7f22a52013d7`) — Score: **78.5 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Midnight Milk* (`feed-the-fairies`) | **Kind**: `leave` | **Level**: `trosecko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `5` (`9/12` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** Midnight Milk is a highly authentic, grounded micro-quest that successfully adapts a historical folklore practice (leaving milk for fairies/old gods to cure dry cows). The tone, stakes, and gallows humor are excellent. However, there are significant bio/knowledge gating issues: Vendula's post-quest knowledge node contains her quest offer, and her secret vow is available as an ungated conversation topic, spoiling the quest's exposition. Minor epistemic polish is needed on Henry's dialogue.

**Player Experience:** The player encounters a terrified farmer's wife who asks them to sneak into the woods at midnight with an offering. The task is simple but atmospheric. The option to lie by guessing what would happen if the milk was left is a nice touch. The hand-in rewards the player with cheese and eggs, fitting the domestic stakes perfectly.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **78.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot and mechanics align perfectly, though the 'something cried out' is left slightly too ambiguous rather than definitively mundane. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Henry brings up 'fairies' before Vendula does, and the journal for the lie path claims Henry said the fairies 'cried out in thanks' when he only said he heard something 'moving'. |
| **Voice & Journal Fluency** | **5 / 5** | Vendula's voice is perfectly grounded in a 1403 commoner's register, and Henry's journals (especially the giver-dead log) hit the exact KCD2 tone. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless integration of 14th-century Bohemian folk religion existing in the cracks of Christianity, with entirely mundane stakes. |
| **Fun, Stakes & Agency** | **4 / 5** | A great atmospheric micro-quest. The stakes are real for the giver, and the 'lie' path is cleverly implemented. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Midnight Milk*) | **`SYMPATHETIC`** | The quest perfectly captures the spirit and mechanics of the source story, retaining the midnight offering, the animal noise, and the domestic stakes. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The practice of leaving milk/offerings at old idols or stones for livestock health is well-attested in the 1349 Synodal Statutes of Prague, and the script treats the belief with the exact mix of sincerity and secrecy required. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Synodal Statutes of Prague (Statuta synodalia Arnesti, 1349 & 1360s)** (*Primary Period Work / Event*, 1349–1390s · Archdiocese of Prague): Ecclesiastical prohibitions from pre-Hussite Bohemia provide primary evidence that rural households continued leaving nocturnal offerings at stones, springs, and woods to protect dairy cattle.
  - *Citation:* Jaroslav Polc & Zdeňka Hledíková (eds.), Pražské synody a koncily předhusitské doby (Prague: Karolinum, 2002), statutes of Archbishop Arnošt of Pardubice condemning rural offerings, charms over livestock, and nocturnal folk rites. — [Primary Edition](https://en.wikipedia.org/wiki/Arno%C5%A1t_of_Pardubice)
- **Old Czech satires (Hradec ms.) (#7123)** (*14th-c. Bohemian Archival Parallel*, c. 1340–1400 · Bohemia / Moravia): Old Czech *Desatero kázanie božie* (Hradec Manuscript, p. 56) rebuking laypeople who turn to folk charms and offerings when misfortune strikes. (Archival summary: People break the first commandment by consulting old women for magical charms.)
  - *Citation:* Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 56 [Record #7123]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=56) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1409/60.jpg)
  - *Primary Excerpt (trans.):* "they do not hold God as God, when they seek magic from an old woman."
- **Herbal with health rules (c. 1410) (#8257)** (*14th-c. Bohemian Archival Parallel*, c. 1410 · Bohemia / Moravia): Old Czech *Herbář se zdravovědou* (c. 1410, fol. 276v) prescribing boiled wild mallow in water and butter when cows lose their milk. (Archival summary: Wild mallow boiled with water and butter softens a stopped belly, and when boiled as a drink it increases the milk of wet nurses and cows.)
  - *Citation:* oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), [herbář se zdravovědou] (2021), p. 276v [Record #8257]. — [Primary Edition](https://vokabular.ujc.cas.cz/moduly/edicni/edice/1c50e040-5397-4ee0-bb45-31970e9f5f35/plny-text/s-aparatem/folio/276v)
  - *Primary Excerpt (trans.):* "Also whoever boils it with water and adds butter and eats without bread, softens belly very much and what stopped in a person, lightly drives out. Also is helpful to wet nurses, who boils and drinks it. Also whoever boils it and gives to cows, their milk wi..."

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
            <h3>Synodal Statutes of Prague (Statuta synodalia Arnesti, 1349 &amp; 1360s)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">1349–1390s · Archdiocese of Prague</p>
          <p>Ecclesiastical prohibitions from pre-Hussite Bohemia provide primary evidence that rural households continued leaving nocturnal offerings at stones, springs, and woods to protect dairy cattle.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Jaroslav Polc &amp; Zdeňka Hledíková (eds.), Pražské synody a koncily předhusitské doby (Prague: Karolinum, 2002), statutes of Archbishop Arnošt of Pardubice condemning rural offerings, charms over livestock, and nocturnal folk rites.</span>
            <span class="source-links"><a href="https://en.wikipedia.org/wiki/Arno%C5%A1t_of_Pardubice" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech satires (Hradec ms.) (#7123)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1340–1400 · Bohemia / Moravia</p>
          <p>Old Czech *Desatero kázanie božie* (Hradec Manuscript, p. 56) rebuking laypeople who turn to folk charms and offerings when misfortune strikes. (Archival summary: People break the first commandment by consulting old women for magical charms.)</p>
          <blockquote class="source-quote">&ldquo;they do not hold God as God, when they seek magic from an old woman.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 56 [Record #7123].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=56" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1409/60.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Herbal with health rules (c. 1410) (#8257)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1410 · Bohemia / Moravia</p>
          <p>Old Czech *Herbář se zdravovědou* (c. 1410, fol. 276v) prescribing boiled wild mallow in water and butter when cows lose their milk. (Archival summary: Wild mallow boiled with water and butter softens a stopped belly, and when boiled as a drink it increases the milk of wet nurses and cows.)</p>
          <blockquote class="source-quote">&ldquo;Also whoever boils it with water and adds butter and eats without bread, softens belly very much and what stopped in a person, lightly drives out. Also is helpful to wet nurses, who boils and drinks it. Also whoever boils it and gives to cows, their milk will increase.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), [herbář se zdravovědou] (2021), p. 276v [Record #8257].</span>
            <span class="source-links"><a href="https://vokabular.ujc.cas.cz/moduly/edicni/edice/1c50e040-5397-4ee0-bb45-31970e9f5f35/plny-text/s-aparatem/folio/276v" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Vendula's freeform knowledge nodes leak quest information. Her 'fairies_offering' node is gated to appear AFTER the quest, yet contains the quest offer dialogue. Her 'unkept_vow' node is ungated, spoiling her secret confession before the quest begins.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Vendula (`tsem_woman_13`) | housekeeper | villager_or_trade (~188g, pool clothes_villager_female): e.g. Common ladies shoes; Festive dress; Bonnet | **`UPDATE_BIO`** | Gating on 'fairies_offering' is backward, and 'unkept_vow' is an ungated spoiler. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[BLOCKER] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[Vendula:fairies_offering].text` (npc_knowledge[Vendula:fairies_offering].text): The knowledge node is gated `after_quest='7f22a52013d7'`, meaning it only appears when the quest is done. However, the text is the quest offer ('I need someone to take a jug of milk...'). This makes no sense post-quest.
  - *Proposed Bio Update:* "The milk is flowing again, praise be! I knew the old ones just wanted their due. Thomas thinks it was the new feed, but we know better, eh?"
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[Vendula:unkept_vow].after_quest` (npc_knowledge[Vendula:unkept_vow].after_quest): The node is UNGATED, meaning Henry can ask her about her broken vow to the Virgin before the quest starts, spoiling the twist in `more_reply`.
  - *Proposed Bio Update:* "7f22a52013d7"
- **[MINOR] L03** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.more` (P1.04): Henry asks 'And what makes you think it's the fairies?' but Vendula only mentioned 'a curse' and 'old idols' in the offer.
  - *Proposed Rewrite:* "Old idols? What makes you think this curse is from them?"
- **[MINOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_lied` (P3.13): The journal says Henry told Vendula the fairies 'cried out in thanks', but his actual lie dialogue was just 'heard something moving in the dark'.
  - *Proposed Rewrite:* "I told Vendula I left the milk and heard something moving in the dark. She believed the fairies took it and gave me the cheese and eggs anyway."
- **[POLISH] L05** (bible_period) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_left` (P1.11): The KCD2 bible prefers supernatural events to be gently deflated by mundane reality. 'Something cried out' is a bit too ambiguous; implying it was just an animal fits Henry's voice better.
  - *Proposed Rewrite:* "I put the jug of milk down by the old idols in the woods. Soon after, a fox or some other beast cried out from the dark."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Vendula"]) --> Offer["Offer (leave)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> WorldObj["Complete leave Objective"] --> TurnIn["Return to Vendula"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Henry asks about fairies before Vendula mentions them. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Flows well. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Journal claims Henry said they 'cried out in thanks', but dialogue only says he heard something moving. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Good pushback from the giver. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandon flow. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Vendula | `tsem_woman_13` | Semin | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Vendula):** *"Ay! You there, lad. You look like a man who knows how to keep a secret."*
2. **Pick Choice:** `"You look troubled. What kind of secret?"` → **Henry:** *"You look troubled. What kind of secret?"*
3. **Vendula:** *"My cows are dry, lad. I fear a curse! Take this jug of milk to the old idols in the wood below Semine around midnight and listen for what happens. Thomas and the priest can't know. I'll pay you in cheese and eggs."*
4. **Pick Choice:** `"And what makes you think it's the fairies?"` → **Henry:** *"And what makes you think it's the fairies?"*
5. **Vendula:** *"It's my own fault. I made a holy vow last winter and never kept it. Now the old ones smell the sin on me and take their due."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Vendula:** *"Thank you, lad! Head south-east from the door here, just a short walk past the lower mill. The idols sit right out in the open."*
8. **HUD Objective:** `Leave the jug of milk at the old idols at midnight.`
9. **Journal Entry:** *"Vendula's dairy cows have gone dry. She wants me to take a jug of milk to the old idols in the wood below Semine at midnight to appease the fairies."*
10. **World Action:** Place jug of milk at the old idols in the wood below Semin.
11. **Journal Entry:** *"I put the jug of milk down by the old idols in the woods. Soon after, something cried out from the dark."*
12. **Opening Greeting (Vendula):** *"Ay, lad, is it done? Tell me you left the milk in the woods before Thomas catches wind of it."*
13. **Pick Choice:** `"I left the jug where you asked. Soon after I put it down, something cried out from the dark."` → **Henry:** *"I left the jug where you asked. Soon after I put it down, something cried out from the dark."*
14. **Vendula:** *"God bless you, lad! If they cried out, they took it. Here's the cheese and eggs I promised. Maybe now the milk will flow again."*
15. **Journal Entry:** *"I told Vendula about the strange cry I heard in the woods. She took it as proof the fairies were appeased and handed over the cheese and eggs."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look troubled. What kind of secret?"` → `"I'll help you."` → `"I left the jug where you asked. Soon after I put…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look troubled. What kind of secret?"` → `"And what makes you think it's the fairies?"` → `"I'll help you."` → `"I left the milk where you asked, and heard somet…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look troubled. What kind of secret?"` → `"And what makes you think it's the fairies?"` → `"I'll help you."` → `"I left the jug where you asked, but what I heard…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look troubled. What kind of secret?"` → `"And what makes you think it's the fairies?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 7f22a52013d7
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7f22a52013d7 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7f22a52013d7 --all-paths
```

