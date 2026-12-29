# Cold Comfort (`8d55e08151b0`) — Score: **68.7 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Cold Comfort* (`behind-the-door`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `7` (`14/23` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** Cold Comfort is a historically rich and narratively compelling retrieve quest that cleverly weaves together three real archival records into a grounded, low-stakes domestic dispute. The dialogue is generally strong, and Henry's epistemic hygiene is well-maintained even if the player skips optional exposition. However, the quest suffers from severe engine-level clashes: Father Nicholas's daily routine places him at a grave robber's home instead of the church, and Lene wears an expensive festive dress despite freezing on the street. Additionally, there is a noticeable conversational loop if the player fails the persuade check, and Lene's ungated bio opinions spoil the quest's central twist before it begins.

**Player Experience:** The player encounters a freezing, desperate maid who was unjustly fired and robbed of her only warm clothes by a defensive parish priest. The twist—that she was fired for discovering the vicar eavesdropping on confessions—adds excellent flavor and moral ambiguity. The player has multiple satisfying ways to resolve the dispute, including brokering an apology, paying out of pocket for charity, or threatening the priest. The experience is highly immersive, though slightly marred by the priest's bizarre daily routine and a repetitive dialogue loop if a skill check is failed.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **68.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot works well and the stakes are solid. The 'pay' branch where Henry pays out of pocket for charity fits his character perfectly. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Henry's dialogue respects what he knows, but the conversational loop on failure (Path 3) and the repetition of greet_owed on the broker path drag the score down, along with the ungated bio spoiler. |
| **Voice & Journal Fluency** | **4 / 5** | Mostly excellent. Nicholas is defensive and pompous, Lene is suitably desperate, though a few lines like 'manage on my own' are a bit flat. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Fantastic use of the historical source material, but the engine routines and clothing clash hard with the 1403 reality of the characters. |
| **Fun, Stakes & Agency** | **4 / 5** | Strong 'hear both sides' dynamic and low-stakes human drama. Fun use of the historical record with multiple satisfying resolutions. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Cold Comfort*) | **`SYMPATHETIC`** | The quest beautifully merges three historical records (the dismissed maid Petra, the vicar Symon behind the door, and the broken seal of confession) into a single cohesive narrative. The adaptation of the confession room into a locked-door secret is a smart, sympathetic compression of the source material. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The dialogue and premise accurately reflect the 1408 Paštiky record of a maid dismissed for finding the vicar behind the door, and the 1379 Zlatníky record of a maid demanding her clothes back. The ecclesiastical dynamics are authentic to 1403 Bohemia. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): `retrieve` of a hood (or a custom bundle) from the priest, all four approaches; the vicar's offer is a third-soul pay branch. Nothing about the confession room is shown or verified; it lives in three cards that agree on the facts.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Corrector of the clergy 1407–10 (#3377)** (*Direct Bohemian Archival Record*, 1408 · Paštiky (Pastik)): Katherine testifies that she was fired by her parish priest because she discovered his vicar, Symon, standing behind the door.
  - *Citation:* Adámek, Jan, Archiv český XLIII. Acta correctoris cleri civitatis et diocesis Pragensis annis 1407-1410 comparata (2018), p. 124 [Record #3377]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1323?lpage=124) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1323/164.jpg)
  - *Primary Excerpt (trans.):* "she was licensed [dismissed] by the parish priest for this, because she found lord Symon, his vicar, standing before the commode behind the door."
- **Visitation 1379–82 (#1091)** (*Direct Bohemian Archival Record*, 1379 · Zlatníky (Zlatnik)): Parishioners report that the parson's maid Petra, whom he called his sister, left three days ago but returned yesterday asking for her job or her clothes back. The parson refused to give her clothes back, and the village rumor is that she was his concubine.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 311 [Record #1091]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=311) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/313.jpg)
  - *Primary Excerpt (trans.):* "Also they say, that their parson had a certain woman Petra in his parsonage as a maid from the time he has been parson of the said church, whom he called sister, who three days ago left and yesterday was at the parsonage wanting that he take her back or res..."
- **Consistory acts 1373–1379 (#3101)** (*Direct Bohemian Archival Record*, 1379 · Praha (Praga)): A priest admits there is a rumor that he broke the seal of confession and betrayed the sins of a venison seller's wife.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 342 [Record #3101]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1102?lpage=342) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1102/358.jpg)
  - *Primary Excerpt (trans.):* "Lord Lucas, vicar and sacristan of the church of St Leonard in Prague, sworn and interrogated by Master Cuno whether he is the confessor of Elizabeth, wife of Mikeš the seller of venison in Prague, responded that she has confessed to him twice. Interrogated..."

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
            <h3>Corrector of the clergy 1407–10 (#3377)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1408 · Paštiky (Pastik)</p>
          <p>Katherine testifies that she was fired by her parish priest because she discovered his vicar, Symon, standing behind the door.</p>
          <blockquote class="source-quote">&ldquo;she was licensed [dismissed] by the parish priest for this, because she found lord Symon, his vicar, standing before the commode behind the door.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Adámek, Jan, Archiv český XLIII. Acta correctoris cleri civitatis et diocesis Pragensis annis 1407-1410 comparata (2018), p. 124 [Record #3377].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1323?lpage=124" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1323/164.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#1091)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1379 · Zlatníky (Zlatnik)</p>
          <p>Parishioners report that the parson&#x27;s maid Petra, whom he called his sister, left three days ago but returned yesterday asking for her job or her clothes back. The parson refused to give her clothes back, and the village rumor is that she was his concubine.</p>
          <blockquote class="source-quote">&ldquo;Also they say, that their parson had a certain woman Petra in his parsonage as a maid from the time he has been parson of the said church, whom he called sister, who three days ago left and yesterday was at the parsonage wanting that he take her back or restore her clothes to...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 311 [Record #1091].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=311" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/313.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1373–1379 (#3101)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1379 · Praha (Praga)</p>
          <p>A priest admits there is a rumor that he broke the seal of confession and betrayed the sins of a venison seller&#x27;s wife.</p>
          <blockquote class="source-quote">&ldquo;Lord Lucas, vicar and sacristan of the church of St Leonard in Prague, sworn and interrogated by Master Cuno whether he is the confessor of Elizabeth, wife of Mikeš the seller of venison in Prague, responded that she has confessed to him twice. Interrogated whether there was a...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 342 [Record #3101].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1102?lpage=342" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1102/358.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Father Nicholas has a routine placing him at a grave robber's home instead of the church, and Lene is wearing an expensive festive dress despite freezing and being penniless. Additionally, Lene's ungated opinion on David spoils the quest's core secret.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Lene (`kkut_woman_247`) | housekeeper | villager_or_trade (~178g): clothes: Festive dress; headwear: Simple veil | **`RECAST_NPC`** | Wears an expensive Festive dress despite the story requiring her to be freezing and impoverished. Also needs an UPDATE_BIO for her ungated opinion on David. |
| **target** | Father Nicholas (`kkut_additive_man_139`) | priest | clergy (~502g): headwear: Cleric's hood | **`RECAST_NPC`** | He is a parish priest but his routine places him loitering at a grave robber's home all day. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L04** (voice_fluency) at `npc_quest_lines.npc_quest_lines` ([P3.13] to [P3.16]): When Henry fails the persuade check, the dialogue tree kicks him back to the root, forcing him to repeat 'open' and Nicholas to repeat 'refuse' verbatim before he can select 'threaten'. This creates an unnatural conversational loop.
  - **Option 1:** Convert the 'refuse' node into a proper hub so Henry can try 'threaten' without repeating 'open'.
  - **Option 2:** Add an intermediate 'fail_return' node that bridges smoothly back to the available choices.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L01** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_additive_man_139]` (npc_routine for Father Nicholas): Father Nicholas is a parish priest, but his daily routine consists entirely of loitering at a grave robber's home (maliruvLek_vykradaciHrobuHome), breaking his role completely.
  - *Recast / Bio Action:* "Recast to an available Kuttenberg priest soul with a valid daily routine at the church or parsonage, as the current soul loiters at a grave robber's home all day."
- **[MAJOR] L02** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[giver:kkut_woman_247]` (npc_clothing for Lene): Lene claims to be freezing to death and impoverished, but her KCD2 body wears a Festive dress worth 178g.
  - *Recast / Bio Action:* "Recast to kkut_woman_102 (Grete) or kkut_woman_2 (Alice) to ensure she wears poor/working clothes that match her freezing, impoverished state."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_woman_247->David].text` (npc_opinion on David): Lene's ungated opinion on David spoils the quest's secret twist (that he hides and listens to confessions) before the quest even begins.
  - *Proposed Bio Update:* "He's a frail man who never leaves the heated rooms of the parsonage. Father Nicholas treats him like glass."
- **[MINOR] L05** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.greet_owed` ([P6.14] and [P6.20]): On the broker path, Lene uses the exact same greet_owed ('Have you been to see Father Nicholas yet?') when Henry returns with the hood, even though he literally just came back from Nicholas ten minutes prior to get her apology.
  - *Proposed Rewrite:* "Did you get it? Please say you have my hood, I'm freezing to the bone."
- **[POLISH] L06** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.give_up_reply` ([P7.12]): Lene's response to Henry abandoning her while she freezes ('So be it. I'll manage on my own.') sounds modern, casual, and inappropriate for the stakes.
  - *Proposed Rewrite:* "Then I suppose I'll just freeze. God reward you for your charity."
- **[POLISH] L07** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_text.log_completed_threatened` ([P4.18]): Ambiguous grammar ('until he handed over Lene's hood and brought it back to her') makes it sound like Father Nicholas brought the hood back to Lene.
  - *Proposed Rewrite:* "I threatened Father Nicholas with a beating until he handed over Lene's hood, and then I brought it back to her."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Lene"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Father Nicholas"]
    Target -- "persuade" --> TurnIn["Return to Lene"]
    Target -- "threaten" --> TurnIn["Return to Lene"]
    Target -- "pay" --> TurnIn["Return to Lene"]
    Target -- "broker" --> Apology["Lene: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean and engaging. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Nicholas volunteering the information unprompted works well as a guilty conscience slip; Henry does not magically know the secret. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Conversational loop forces Henry to repeat 'open' and Nicholas to repeat 'refuse' verbatim before 'threaten' can be selected. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Works perfectly. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Works perfectly. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Lene repeats her initial greet_owed verbatim even after Henry has already spoken to her and is returning with the hood. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Works, though the dialogue is slightly modern. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Lene | `kkut_woman_247` | Kuttenberg | `(3328.0, 766.0, 0.0)` | `#player:SetWorldPos({x=3328.0, y=766.0, z=0.0})` |
| **target** | Father Nicholas | `kkut_additive_man_139` | Kuttenberg | `(3129.0, 966.0, 0.0)` | `#player:SetWorldPos({x=3129.0, y=966.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Lene):** *"Please, you have to help me! I'm freezing to death out here."*
2. **Pick Choice:** `"You look like you're in a bad way. What's wrong?"` → **Henry:** *"You look like you're in a bad way. What's wrong?"*
3. **Lene:** *"Father Nicholas threw me out and kept my bundle in his chest. I'm freezing without my good hood! Get my things back, and I'll pray for you every night I have a roof over my head. I have nothing else to give."*
4. **Pick Choice:** `"Why did he throw you out in the first place?"` → **Henry:** *"Why did he throw you out in the first place?"*
5. **Lene:** *"I went in for the firewood early and saw the vicar hiding behind the door where Nicholas hears confessions. He slapped me to keep me quiet."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Lene:** *"Thank God! You'll find him around the church during the day, just a short walk west from here. Don't let him talk down to you."*
8. **HUD Objective:** `Get Lene's hood back from Father Nicholas.`
9. **Journal Entry:** *"Lene's hood is locked in Father Nicholas's chest at the Kuttenberg parsonage. I should go there and see if I can get it back."*
10. **Pick Choice:** `"I've come for Lene's bundle. You have her hood locked away in the parsonage's chest."` → **Henry:** *"I've come for Lene's bundle. You have her hood locked away in the parsonage's chest."*
11. **Father Nicholas:** *"That chest is church property. If she admits she's a wicked, lying girl who imagined the vicar behind the door, and asks my forgiveness, maybe I'll relent."*
12. **Pick Choice:** `"She's freezing out there. A priest shouldn't be stealing a poor girl's only warm clothes."` → **Henry:** *"She's freezing out there. A priest shouldn't be stealing a poor girl's only warm clothes."*
13. **Father Nicholas:** *"Have it, then! Just keep that wretched girl away from my church."*
14. **Journal Entry:** *"I have the hood from Father Nicholas. I should take it back to Lene."*
15. **Opening Greeting (Lene):** *"Have you been to see Father Nicholas yet? I'm freezing to the bone without that hood, I truly am."*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Lene:** *"Thank God, you brought it! I have nothing else to give, but I'll say a prayer for you every night I have a roof over my head."*
18. **Journal Entry:** *"I managed to talk Father Nicholas into handing over Lene's hood. I brought it back to her and accepted her thanks."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're in a bad way. What's wrong?"` → `"I'll help you."` → `"I've come for Lene's bundle. You have her hood l…"` → `"She's freezing out there. A priest shouldn't be …"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're in a bad way. What's wrong?"` → `"Why did he throw you out in the first place?"` → `"I'll help you."` → `"I've come for Lene's bundle. You have her hood l…"` → `"She's freezing out there. A priest shouldn't be …"` → `"I've come for Lene's bundle. You have her hood l…"` → `"Give me the hood before I lose my temper and for…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're in a bad way. What's wrong?"` → `"Why did he throw you out in the first place?"` → `"I'll help you."` → `"I've come for Lene's bundle. You have her hood l…"` → `"Give me the hood before I lose my temper and for…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look like you're in a bad way. What's wrong?"` → `"Why did he throw you out in the first place?"` → `"I'll help you."` → `"I've come for Lene's bundle. You have her hood l…"` → `"What if I offer a few groschen for the parsonage…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"You look like you're in a bad way. What's wrong?"` → `"Why did he throw you out in the first place?"` → `"I'll help you."` → `"I've come for Lene's bundle. You have her hood l…"` → `"I'll go and tell her what your terms are."` → `"Father Nicholas says you have to admit you're a …"` → `"I told her your terms. She begs your forgiveness…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're in a bad way. What's wrong?"` → `"Why did he throw you out in the first place?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 8d55e08151b0
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 8d55e08151b0 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 8d55e08151b0 --all-paths
```

