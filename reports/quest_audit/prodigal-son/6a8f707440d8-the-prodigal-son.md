# The Prodigal Son (`6a8f707440d8`) — Score: **71.2 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bad Company* (`prodigal-son`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `5` (`9/12` scripted sequences covered)
- **Follows**: `7d3d74779aa2` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest serves as a satisfying, emotionally grounded conclusion to the 'Bad Company' 3-part chain, successfully adapting the source story's themes of a wayward student, penitential guilt, and a mother's protection. However, the target NPC (Droopy Andreas) suffers from severe epistemic leaks in his freeform bio: his ungated opinions and knowledge topics freely discuss his past in Kuttenberg taverns, completely blowing his cover as a clueless Prague orphan before the player ever forces his confession. Additionally, a minor continuity error in the quest offer contradicts the giver's established rural/peasant background by mentioning a 'shop'.

**Player Experience:** The player experiences a poignant final errand, carrying a mother's desperate letter of forgiveness to a son consumed by guilt. The option to break the soot seal and read the letter adds a nice touch of world texture. The conversational flow is mostly smooth, though the illusion breaks if the player chats with Andreas outside the quest and hears him openly judge the Kuttenberg locals he is supposed to be hiding from.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.3** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.6** | 20.0 |
| **Overall Quality Score** | **71.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The delivery errand makes perfect sense as the climax of the chain, and the letter's contents are well-written. The only flaw is the continuity slip regarding the 'shop'. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | While the scripted quest paths are clean, the freeform chat is broken. Andreas's ungated knowledge and opinions leak his true identity and past associations before the player is supposed to know them. |
| **Voice & Journal Fluency** | **4 / 5** | Isabel's voice is strong and maternal ('gentle heart', 'shame is breaking it'). Henry's lines are practical. Andreas's reaction to receiving the letter is slightly abrupt but acceptable. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent use of period details like the letter 'sealed with a thumb of soot' and the threat of the winter frost. The 'shop' mention for a rural laborer is a minor slip. |
| **Fun, Stakes & Agency** | **4 / 5** | A simple delivery, but it carries strong emotional stakes built up over the previous two quests. The option to read the letter adds good flavor. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Bad Company*) | **`SYMPATHETIC`** | The quest faithfully captures the emotional core of the source story: the mother's desperate attempt to save her son from his own guilt and her husband's wrath, and the son's genuine penitence at the shrine. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The motif of a wayward student falling into tavern violence (echoing the 'Podkoní a žák' satire) and subsequently undertaking a penitential pilgrimage to a wayside shrine is highly authentic to 1403 Bohemian religious and civic life. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Old Czech Verse Satire Podkoní a žák ('The Groom and the Student', c. 1400) & Luke 15:11–32** (*Primary Period Work / Event*, c. 1380–1400 · Kingdom of Bohemia): Contemporary Bohemian tavern satire about a wayward student squandering his youth in inns and bathhouses, paired with the medieval custom of penitential pilgrimage to wayside shrines after bloodshed.
  - *Citation:* Staročeské satiry Hradeckého rukopisu a Smilovy školy, ed. Josef Hrabák (Prague, 1962), pp. 113–129; Oxford Medieval Czech Literature overview. — [Primary Edition](https://czech.mml.ox.ac.uk/podkoni-zak)
- **Old Czech satires (Hradec ms.) (#7175)** (*14th-c. Bohemian Archival Parallel*, c. 1340–1400 · Bohemia / Moravia): Old Czech *Podkoní a žák* (Hradec Manuscript, c. 1380–1400, p. 122) portraying destitute or dissolute Prague/Bohemian students drinking in taverns. (Archival summary: In the tavern quarrel, the student boasts that when peasant women see him coming, they fall to their knees to kiss his holy pictures and gladly run to their baskets to fetch him eggs.)
  - *Citation:* Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 122 [Record #7175]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=122) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1409/126.jpg)
  - *Primary Excerpt (trans.):* "As soon as the peasant women catch sight of me, / they immediately jump towards me; / they are not lazy about it, / they fall on their knees, / they kiss my pictures / and promise to gift me, / beating their breasts exceedingly, / asking what I might deign..."
- **Old Czech satires (Hradec ms.) (#7189)** (*14th-c. Bohemian Archival Parallel*, c. 1340–1400 · Bohemia / Moravia): Old Czech *Podkoní a žák* (p. 128) on student tavern life erupting into violence. (Archival summary: The verbal argument erupts into a violent tavern brawl, with the groom and student grabbing each other by the hair, twisting heads, and exchanging loud slaps around the ears.)
  - *Citation:* Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 128 [Record #7189]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=128) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1409/132.jpg)
  - *Primary Excerpt (trans.):* "Saying this, he raised his hand at him and the student grabbed him to himself by the hair (top), and hit him in the head. Thus one tore into the other by the hair so mercilessly, one twisting the other's head. On top of that dry slaps clap around the ears."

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
            <h3>Old Czech Verse Satire Podkoní a žák (&#x27;The Groom and the Student&#x27;, c. 1400) &amp; Luke 15:11–32</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">c. 1380–1400 · Kingdom of Bohemia</p>
          <p>Contemporary Bohemian tavern satire about a wayward student squandering his youth in inns and bathhouses, paired with the medieval custom of penitential pilgrimage to wayside shrines after bloodshed.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Staročeské satiry Hradeckého rukopisu a Smilovy školy, ed. Josef Hrabák (Prague, 1962), pp. 113–129; Oxford Medieval Czech Literature overview.</span>
            <span class="source-links"><a href="https://czech.mml.ox.ac.uk/podkoni-zak" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech satires (Hradec ms.) (#7175)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1340–1400 · Bohemia / Moravia</p>
          <p>Old Czech *Podkoní a žák* (Hradec Manuscript, c. 1380–1400, p. 122) portraying destitute or dissolute Prague/Bohemian students drinking in taverns. (Archival summary: In the tavern quarrel, the student boasts that when peasant women see him coming, they fall to their knees to kiss his holy pictures and gladly run to their baskets to fetch him eggs.)</p>
          <blockquote class="source-quote">&ldquo;As soon as the peasant women catch sight of me, / they immediately jump towards me; / they are not lazy about it, / they fall on their knees, / they kiss my pictures / and promise to gift me, / beating their breasts exceedingly, / asking what I might deign to want of them. / I...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 122 [Record #7175].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=122" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1409/126.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech satires (Hradec ms.) (#7189)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1340–1400 · Bohemia / Moravia</p>
          <p>Old Czech *Podkoní a žák* (p. 128) on student tavern life erupting into violence. (Archival summary: The verbal argument erupts into a violent tavern brawl, with the groom and student grabbing each other by the hair, twisting heads, and exchanging loud slaps around the ears.)</p>
          <blockquote class="source-quote">&ldquo;Saying this, he raised his hand at him and the student grabbed him to himself by the hair (top), and hit him in the head. Thus one tore into the other by the hair so mercilessly, one twisting the other&#x27;s head. On top of that dry slaps clap around the ears.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 128 [Record #7189].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=128" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1409/132.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Droopy Andreas's freeform persona completely contradicts his quest role. He is supposed to be hiding his identity as a Kuttenberg local involved in a robbery, yet his ungated opinions and knowledge topics freely admit to drinking in Kuttenberg taverns with Menhard and knowing local residents like John and Heinz. Isabel's quest dialogue also contradicts her bio by claiming her husband 'watches the shop', whereas her bio establishes them as poor laborers working a dirt strip.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Isabel (`kkut_woman_263`) | housekeeper | villager_or_trade (~127g): clothes: Festive dress; headwear: Simple bonnet | **`UPDATE_BIO`** | Her quest dialogue mentions a 'shop', which clashes with her bio as a housekeeper in a dirt-floor house whose husband fights over a 'far strip of land'. |
| **target** | Droopy Andreas (`kbyl_man_18`) | beggar | beggar (~702g): clothes: Beggar's coat, Beggar tunic; headwear: Beggar's hood | **`UPDATE_BIO`** | His ungated opinions and knowledge topics about Kuttenberg locals (Menhard, John, Heinz) break his cover as a Prague orphan. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kbyl_man_18:menhard_varlet].after_quest` (Droopy Andreas npc_knowledge): Andreas's knowledge topic about Menhard is UNGATED, meaning he freely admits to drinking in taverns with Menhard before Lent, completely blowing his cover as a Prague orphan before the player forces his confession in the predecessor quest.
  - *Proposed Bio Update:* "7d3d74779aa2"
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kbyl_man_18->Menhard].text` (Droopy Andreas npc_opinion): Andreas's freeform opinion about Menhard reveals he knows him from Kuttenberg, breaking his cover. He should feign ignorance to maintain his persona.
  - *Proposed Bio Update:* "I know no Menhard. I told you, I am from Prague, and I know no one from Kuttenberg or its taverns."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kbyl_man_18->John].text` (Droopy Andreas npc_opinion): Andreas's freeform opinion about John reveals he knows him as an angry man in Kuttenberg, breaking his cover.
  - *Proposed Bio Update:* "I don't know any John from Kuttenberg. I try to avoid men of wrath wherever they are from."
- **[MINOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` (P1.03): Isabel tells Henry to deliver the letter 'while John watches the shop'. Her bio establishes they are poor laborers living in a dirt-floor house at Pach cp. 4, and John fights over a 'far strip of land'. They do not own a shop.
  - *Proposed Rewrite:* "He wants to take the cowl? I must stop him! Carry this letter, sealed with a thumb of soot, to the Bylany shrine while John is working the dirt outside, and you can have Andreas's bound scholar's book."
- **[POLISH] L05** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.give_up_reply` (P5.12): Isabel says 'I'll manage on my own' if Henry abandons the quest, but the entire premise is that she cannot leave the house because her husband watches her too closely.
  - *Proposed Rewrite:* "So be it. I'll have to pray the saints send someone else before it's too late."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Isabel"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Droopy Andreas"]
    Target -- "hand" --> TurnIn["Return to Isabel"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Plays well, but Isabel's offer line mentions a 'shop' which contradicts her established living situation. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Clean path, skipping the optional question works fine. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **PASS** | The letter text is well-written and aligns with the narrative stakes. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Standard refusal path. Isabel's reaction is a bit melodramatic but functional. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Isabel says 'I'll manage on my own', which contradicts her earlier statement that she is watched too closely to leave the house. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Isabel | `kkut_woman_263` | Kuttenberg | — | — |
| **target** | Droopy Andreas | `kbyl_man_18` | Bylany | `(1628.0, 1097.0, 0.0)` | `#player:SetWorldPos({x=1628.0, y=1097.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Isabel):** *"A monk... I can't let him do this."*
2. **Pick Choice:** `"You said you wanted to stop Andreas from becoming a monk?"` → **Henry:** *"You said you wanted to stop Andreas from becoming a monk?"*
3. **Isabel:** *"He wants to take the cowl? I must stop him! Carry this letter, sealed with a thumb of soot, to the Bylany shrine while John watches the shop, and you can have Andreas's bound scholar's book."*
4. **Pick Choice:** `"Are you sure a letter will change his mind?"` → **Henry:** *"Are you sure a letter will change his mind?"*
5. **Isabel:** *"It has to. He has a gentle heart, and the shame is breaking it, but I won't let him throw his life away in a cloister because of one mistake."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Isabel:** *"Praise the saints! Hurry back to him at the shrine before he does something foolish."*
8. **HUD Objective:** `Deliver the letter to Andreas.`
9. **Journal Entry:** *"Isabel wrote a letter for her son Andreas in Bylany. I need to take it to him at the village shrine."*
10. **Pick Choice:** `"I brought a letter for you from Isabel in Kuttenberg."` → **Henry:** *"I brought a letter for you from Isabel in Kuttenberg."*
11. **Droopy Andreas:** *"From my mother? God forgive me, I shouldn't take it, but... let me see it."*
12. **Journal Entry:** *"I handed the letter to Droopy Andreas. Isabel will want to hear it."*
13. **Opening Greeting (Isabel):** *"Did you take my letter to Andreas at the shrine yet, lad? John is bound to start asking questions soon."*
14. **Pick Choice:** `"It's done. I gave Andreas your letter."` → **Henry:** *"It's done. I gave Andreas your letter."*
15. **Isabel:** *"God bless you for putting it in his hands, friend. Here is Andreas's bound scholar's book, just as I promised; may its learning serve you better than the taverns served him."*
16. **Journal Entry:** *"I delivered Isabel's letter to Andreas at the Bylany shrine, and his grateful mother rewarded me with his bound scholar's book."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You said you wanted to stop Andreas from becomin…"` → `"I'll help you."` → `"I brought a letter for you from Isabel in Kutten…"` → `"It's done. I gave Andreas your letter."`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"You said you wanted to stop Andreas from becomin…"` → `"Are you sure a letter will change his mind?"` → `"I'll help you."` → `"I brought a letter for you from Isabel in Kutten…"` → `"It's done. I gave Andreas your letter."`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"You said you wanted to stop Andreas from becomin…"` → `"Are you sure a letter will change his mind?"` → `"I'll help you."` → `"I changed my mind. I'm not taking your letter."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You said you wanted to stop Andreas from becomin…"` → `"Are you sure a letter will change his mind?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 6a8f707440d8
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 6a8f707440d8 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 6a8f707440d8 --all-paths
```

