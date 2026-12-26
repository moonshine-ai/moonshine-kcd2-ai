# Cold Comfort (`8d55e08151b0`) — Score: **49.2 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Cold Comfort* (`behind-the-door`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `7` (`14/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** Cold Comfort adapts a real 1408 clerical record into a highly grounded, sympathetic local dispute over a dismissed maid's winter hood. The dialogue accurately captures the stakes and earthy tone. However, the quest logic suffers from two critical flow breaks: the 'broker' path dialogue gives Henry the hood prematurely, and a failed 'threaten' check proceeds as if Henry won the item despite a hard refusal.

**Player Experience:** The premise of an ousted maid freezing without her winter clothes after uncovering a church secret provides an excellent, relatable hook. Players who skip the optional 'more' exposition are treated to a brilliantly paranoid reaction from Father Nicholas, who blurts out the secret he assumes Lene already shared. Unfortunately, the mechanical disconnects—where the priest hands over the hood before Henry completes the brokered apology, and where a failed intimidation miraculously yields the hood anyway—thoroughly break immersion on those paths.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **19.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.6** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **49.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | Strong core logic and motivations, but severely undermined by mechanical text bugs: the threaten_no branch acts as a success despite clear refusal, and broker_reply has the priest surrender the hood before Henry fetches the apology. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Father Nicholas's paranoid blurting of the confession door secret on the minimal exposition path is great, but Henry magically knows Lene bought her cloth herself during the persuade branch, which she never told him. |
| **Voice & Journal Fluency** | **4 / 5** | Journals are crisp, concise, and in the correct 1st-person past-tense. The dialogue flows well, though a priest swearing 'Sakra' reads as too common. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent historical grounding with visitation records. The only flaw is placing the quest giver in a private trespass zone all day, which breaks the offscreen world limits for normal interaction. |
| **Fun, Stakes & Agency** | **4 / 5** | Low-stakes local drama with genuine human stakes (she is literally freezing). Multiple avenues of resolution make for strong player agency. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Cold Comfort*) | **`SYMPATHETIC`** | The quest faithfully adapts the 1408 Corrector of the Clergy record of Katherine being dismissed for finding the vicar behind the door, smoothly compressing it into a retrieve errand while keeping the scandal and genuine human stakes intact. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The church politics, referencing the absentee vicar and the mundane reality of a maid left freezing without her rightful winter garments, are perfectly grounded in the period records. |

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

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.threaten_no` (npc_quest_lines.threaten_no): When the threaten check fails, Nicholas says 'Get out!' but the journal immediately updates as if he handed the hood over (log_handed). A failed threaten check must either lead to a failure/steal state, or the dialogue should reflect a grudging surrender if the node is hardcoded to succeed.
  - **Option 1:** Fix the Skald graph so threaten_no exits without giving Henry the item, requiring him to steal it or pay substitution.
  - **Option 2:** Rewrite threaten_no dialogue so the priest capitulates out of fear despite the failed check (defeats the purpose of the stat check, but aligns with graph).
- **[MINOR] M01** (reward_world) at `npc_quest_lines.routine_day`: Quest giver spends daytime inside a private/trespass zone (`giver kkut_woman_247 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Quest giver Lene spends her entire day working inside a private trespass zone, making it a crime for the player to reach her and hiding her quest marker from normal street visibility.)
  - **Option 1:** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.
  - **Option 2:** Add an outdoor `hail` bark + `welcome=1` household trespass exemption.
  - **Option 3:** Move her daytime sweeping and animal care animations to the public yard outside the butchery.
  - **Option 4:** Change her schedule to loiter in the street or sit at a public tavern for part of the day.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[BLOCKER] L02** (narrative_sense) at `npc_quest_lines.broker_reply` (npc_quest_lines.broker_reply): Father Nicholas tells Henry 'Take the wretched hood and go' during the transition to the broker stage. The priest shouldn't hand over the hood until Henry actually returns with the apology.
  - *Proposed Rewrite:* "See that you do. Tell the wretched girl that until she admits her wickedness and begs my forgiveness, the chest stays locked."
- **[MAJOR] L04** (epistemic) at `npc_quest_lines.persuade` (npc_quest_lines.persuade): Henry says 'You know she bought that cloth herself.' Lene never told Henry she bought the cloth herself, so this is unearned knowledge.
  - *Proposed Rewrite:* "She's a poor girl and you're leaving her freezing without her hood. You're a priest, not a highwayman."
- **[MINOR] L05** (voice_fluency) at `npc_quest_lines.threaten_yes` (npc_quest_lines.threaten_yes): Father Nicholas exclaims 'Sakra!' which is commoner profanity. As a formal clergy member, he should use religious oaths even when flustered.
  - *Proposed Rewrite:* "God Almighty, keep your hands off me! Take the wretched thing and begone!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.greet_offer` (M02): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up greet sequence has an empty string, meaning the giver stares silently before opening the UI.
  - *Proposed Rewrite:* "Praise God you're here. Are you looking for work? I've been robbed!"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.opener` (M03): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses a generic fallback opener instead of verbally reading the room or reacting to the setup hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look half-frozen. Who robbed you?"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Smooth path, but features an epistemic leap where Henry claims Lene bought the cloth herself. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Henry also makes the epistemic leap here, though the paranoid priest's unprompted defense of the vicar is wonderfully handled. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | When the threaten check fails and the priest yells 'Get out!', the journal still logs success and Henry magically acquires the item. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Works as intended, aside from the priest using peasant profanity. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Clean, logical flow matching the bible's standards for pay resolution. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **BROKEN** | Father Nicholas tells Henry to 'Take the wretched hood' in the transition reply, abandoning the entire structural point of the broker sequence before it begins. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Proper shrug closer used for abandonment. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Lene | `kkut_woman_247` | Kuttenberg | — | — |
| **target** | Father Nicholas | `kkut_additive_man_139` | Kuttenberg | `(3098.4, 962.1, 63.2)` | `#player:SetWorldPos({x=3098.4, y=962.1, z=63.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Lene:** *"Father Nicholas threw me out and kept my bundle in his chest. I'm freezing without my good hood! Get my things back, and I'll pray for you every night I have a roof over my head. I have nothing else to give."*
3. **Pick Choice:** `"Why did he throw you out in the first place?"` → **Henry:** *"Why did he throw you out in the first place?"*
4. **Lene:** *"I went in for the firewood early and saw the vicar hiding behind the door where Nicholas hears confessions. He slapped me to keep me quiet."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Lene:** *"Thank God! You'll find him around the church during the day, just a short walk west from here. Don't let him talk down to you."*
7. **HUD Objective:** `Get Lene's hood back from Father Nicholas.`
8. **Journal Entry:** *"Lene's hood is locked in Father Nicholas's chest at the Kuttenberg parsonage. I should go there and see if I can get it back."*
9. **Pick Choice:** `"I've come for Lene's bundle. You have her hood locked away in the parsonage's chest."` → **Henry:** *"I've come for Lene's bundle. You have her hood locked away in the parsonage's chest."*
10. **Father Nicholas:** *"That chest is church property. If she admits she's a wicked, lying girl who imagined the vicar behind the door, and asks my forgiveness, maybe I'll relent."*
11. **Pick Choice:** `"You know she bought that cloth herself. A priest shouldn't be stealing a poor girl's only warm clothes."` → **Henry:** *"You know she bought that cloth herself. A priest shouldn't be stealing a poor girl's only warm clothes."*
12. **Father Nicholas:** *"Have it, then! Just keep that wretched girl away from my church."*
13. **Journal Entry:** *"I have the hood from Father Nicholas. I should take it back to Lene."*
14. **Opening Greeting (Lene):** *"Have you been to see Father Nicholas yet? I'm freezing to the bone without that hood, I truly am."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Lene:** *"Thank God, you brought it! I have nothing else to give, but I'll say a prayer for you every night I have a roof over my head."*
17. **Journal Entry:** *"I managed to talk Father Nicholas into handing over Lene's hood. I brought it back to her and accepted her thanks."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I've come for Lene's bundle. You have her hood l…"` → `"You know she bought that cloth herself. A priest…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why did he throw you out in the first place?"` → `"I'll help you."` → `"I've come for Lene's bundle. You have her hood l…"` → `"You know she bought that cloth herself. A priest…"` → `"Give me the hood before I beat the holy spirit o…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why did he throw you out in the first place?"` → `"I'll help you."` → `"I've come for Lene's bundle. You have her hood l…"` → `"Give me the hood before I beat the holy spirit o…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why did he throw you out in the first place?"` → `"I'll help you."` → `"I've come for Lene's bundle. You have her hood l…"` → `"What if I offer a few groschen for the parsonage…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"Why did he throw you out in the first place?"` → `"I'll help you."` → `"I've come for Lene's bundle. You have her hood l…"` → `"I'll go and tell her what your terms are."` → `"Father Nicholas says you have to admit you're a …"` → `"I've come for Lene's bundle. You have her hood l…"` → `"I told her your terms. She begs your forgiveness…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why did he throw you out in the first place?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 8d55e08151b0
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 8d55e08151b0 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 8d55e08151b0 --all-paths
```

