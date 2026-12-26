# A Cow in the Dark (`68a8068f1368`) — Score: **56.5 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Words at the Well* (`suspicious-cow`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`15/25` scripted sequences covered)
- **Follows**: `dbea5a2dfce7` (on `truth|lied`)

## 1. Executive Summary & Scorecard

**Summary:** The quest continues an excellent, historically grounded storyline about village gossip and church resentment. The core narrative is deeply sympathetic, hitting the standard of real human stakes perfectly with a satisfying reversal. However, the scene has a fatal structural flaw: it crams the offer for a follow-up action (delivering an apology letter) directly into the hand-in sequence, reusing the start-of-quest `offer`/`accept` keys and causing a field collision. Additionally, there are minor epistemic jumps if Henry lies or threatens without gathering full exposition, and the `pay` branch undermines the target's proud character.

**Player Experience:** Players will appreciate the grounded 1403 stakes, shifting from dealing with a busybody's gossip to confronting the bitter reality of the church's past cruelty. The twist that the cow is a grateful gift from an exiled nephew lands beautifully. However, players trying to bribe Andrew will find him giving up his family's deeply guarded secret too cheaply, and players who lie to the priest will notice Henry reciting an alibi he never heard. Mechanically, the reused keys at hand-in will cause dialogue lines to overwrite or loop, causing severe confusion.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.6** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **56.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The core plot is fantastic, but the mechanical collision of packing a new quest offer into the hand-in sequence breaks the quest's structure. Furthermore, the `pay` branch has a proud, bitter man selling out his sister's safety for 10 groschen, which defies his established character. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Henry magically knows Andrew's 'distant market' alibi if he lies to the priest without ever speaking to Andrew, and Henry's `threaten` line references Andrew's 'family' even if the player skipped the exposition explaining he has one. |
| **Voice & Journal Fluency** | **4 / 5** | Father Gregory and Andrew have distinct, well-written voices that capture 1403 class and temperament perfectly. The journals are appropriately wry. Deductions are solely for generic placeholder lines on Henry's walk-up, opener, and accept nodes. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Spiritually grounded reward (a mass for Henry's dead) and great use of localized consequences (bailiff investigating bandits). Missing the 'confesses elsewhere' historical detail is a minor but easily fixable omission. |
| **Fun, Stakes & Agency** | **4 / 5** | High emotional engagement. The progression from suspicion of witchcraft/bandits to a heartbreaking story of familial sacrifice is exactly the kind of small, human story KCD2 excels at. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Words at the Well*) | **`SYMPATHETIC`** | The emotional core of the source story—the unwed pregnancy stigma, the farmer's long sacrifice, and the nephew's touching gratitude—is beautifully preserved and well-adapted into a localized dialogue dispute. |
| **Primary Historical Grounding** (`2` linked sources) | **`MINOR_SLIP`** | The dialogue drops the crucial canonical detail from the 1379 Visitation (and the source story) that Andrew avoids immediate excommunication by claiming to 'confess elsewhere'. Without this excuse, his years-long public absence from mass is historically implausible. |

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

### A. Requires Human Input (`2` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_text.offer` (P1.17): The hand-in sequence (P1.17 to P1.19) reuses the start-of-quest dialogue keys (`offer`, `accept`, `agreed`) to pitch a follow-up letter delivery. In Skald, there can only be one instance of these keys per node. This causes a field collision that overwrites the quest's opening dialogue.
  - **Option 1:** Move the apology letter delivery into a distinct Chain Link quest (e.g., Quest 3) and use a proper `greet_offer` -> `offer` sequence for it.
  - **Option 2:** Integrate the letter hand-over directly into the `thanks` or a `thanks_more` node without using the formal `offer`/`accept` mechanical keys.
- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.pay` (P5.11): Andrew sells out his sister's deeply guarded secret—which he sacrificed everything to protect—for a measly 10 groschen. This fundamentally undermines his character as a bitter, proud man.
  - **Option 1:** Remove the `pay` branch entirely, requiring the player to use `persuade` or `threaten` to break his silence.
  - **Option 2:** Rewrite the `pay` branch so Henry frames the coin as 'charity for the beast's feed,' softening Andrew's pride through unexpected kindness rather than a cheap bribe.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L03** (epistemic) at `npc_quest_lines.lie` (P6.10): If Henry lies without visiting Andrew, he magically knows Andrew's specific alibi ('distant market, just as he claims'). Henry was never told this by Gregory.
  - *Proposed Rewrite:* "He bought it at a distant market. There's no bandit secret or dark magic at all."
- **[MINOR] L04** (epistemic) at `npc_quest_lines.threaten` (P3.13): Henry threatens to have the bailiff investigate Andrew's 'family', but if the player skipped the `more` question, Henry has no idea that Andrew's family is relevant or even exists.
  - *Proposed Rewrite:* "Tell me the whole truth about that cow, or I'll tell the bailiff to investigate you and your whole farm."
- **[MINOR] L05** (bible_period) at `npc_quest_lines.more_reply` (P1.04): The dialogue drops the canonical detail from the source story (and 1379 Visitation) that Andrew avoids excommunication by claiming to confess elsewhere. Without this, his long-term absence from a 1403 parish is historically implausible.
  - *Proposed Rewrite:* "My predecessor drove his sister from the parish years ago. Andrew has held a bitter grievance against the church ever since and refuses to attend our mass, claiming he confesses elsewhere."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Missing a contextual walk-up bark for Father Gregory to transition from the previous quest to this one.
  - *Proposed Rewrite:* "Ah, friend! Come here. Now that we know what Christine is saying, we must act."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback opener instead of referencing the ongoing situation.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You said you needed me to find out about Andrew's cow?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (M03): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Generic 'I'll help you' instead of a practical statement of intent.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll go talk to him and see what I can find out."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Father Gregory"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Andrew"]
    Target -- "persuade" --> TurnIn["Return to Father Gregory"]
    Target -- "threaten" --> TurnIn["Return to Father Gregory"]
    Target -- "pay" --> TurnIn["Return to Father Gregory"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Field collision: The hand-in sequence reuses the `offer`, `accept`, and `agreed` keys, which overwrites the opening sequence. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Field collision at hand-in sequence. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **BROKEN** | Field collision at hand-in sequence. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **BROKEN** | Field collision at hand-in, plus an epistemic jump where Henry mentions Andrew's 'family' even if he didn't hear the exposition. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **BROKEN** | Field collision at hand-in, and Andrew selling out his sister for 10 groschen undermines his character. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Henry cites Andrew's specific alibi despite never having met him. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Refusal state functions correctly. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Death branch resolves logically. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandonment flow. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Gregory | `ksta_additive_man_16` | Old Kutna | `(2778.4, 942.9, 82.9)` | `#player:SetWorldPos({x=2778.4, y=942.9, z=82.9})` |
| **target** | Andrew | `ksta_man_1` | Old Kutna | `(3087.6, 1359.2, 98.8)` | `#player:SetWorldPos({x=3087.6, y=1359.2, z=98.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Father Gregory:** *"If the bailiff hears bandit talk, he'll punish us. Andrew won't speak to me, but he's by the well and might tell a stranger about the cow. Learn the truth, and I'll say a mass for your dead next time I have the altar."*
3. **Pick Choice:** `"Why will he not speak to a priest?"` → **Henry:** *"Why will he not speak to a priest?"*
4. **Father Gregory:** *"My predecessor drove his sister from the parish years ago. Andrew has held a bitter grievance against the church ever since and refuses to attend mass."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Father Gregory:** *"God bless you, friend. You'll find Andrew working his parcel right by the well. Just head a hundred paces south-east from my door, you can't miss him."*
7. **HUD Objective:** `Get the truth of the cow from Andrew.`
8. **Journal Entry:** *"Father Gregory wants to know where Andrew at the third house got his sudden cow, but the farmer refuses to speak to him. I should visit the farm and see what the man is hiding."*
9. **Pick Choice:** `"Father Gregory sent me. He wants to know where you really got that cow."` → **Henry:** *"Father Gregory sent me. He wants to know where you really got that cow."*
10. **Andrew:** *"Tell the priest I paid honest silver at a market, just like I told everyone else. Now get off my land."*
11. **Pick Choice:** `"If you don't give the priest a real answer, the bailiff will come looking for bandits and take the cow anyway."` → **Henry:** *"If you don't give the priest a real answer, the bailiff will come looking for bandits and take the cow anyway."*
12. **Andrew:** *"Kurva... fine. My nephew Stephen gave it to me. I kept him and my sister fed when this cursed village drove them out, and he repaid me."*
13. **Journal Entry:** *"Andrew finally confessed that the cow was a gift from his nephew Stephen, a reward for keeping the boy and his exiled mother fed all these years."*
14. **Opening Greeting (Father Gregory):** *"Walk steadfast, my son. Have you managed to get Andrew to speak of that cow?"*
15. **Pick Choice:** `"His nephew Stephen brought it. It's a reward for keeping him and his exiled mother fed."` → **Henry:** *"His nephew Stephen brought it. It's a reward for keeping him and his exiled mother fed."*
16. **Father Gregory:** *"His nephew gave it to him for feeding his exiled mother? That's his sister. Lord have mercy, we wronged him terribly. I'll say that mass for you."*
17. **Father Gregory:** *"The church wronged his family terribly, so I've written this apology. I can't take it myself, he'd shut the door in my face. Put it in his hand, lad, and I'll give you my old pilgrim's badge."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Father Gregory:** *"Praise be, lad. God willing, this will mend a bitter wound. You'll find him working the earth right by the village well, just a hundred paces or so to the south-east of my door."*
20. **Journal Entry:** *"I told the priest about Andrew's nephew and he promised to say a mass for my dead. He noted that the church had wronged the farmer terribly."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Father Gregory sent me. He wants to know where y…"` → `"If you don't give the priest a real answer, the …"` → `"His nephew Stephen brought it. It's a reward for…"` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why will he not speak to a priest?"` → `"I'll help you."` → `"Father Gregory sent me. He wants to know where y…"` → `"If you don't give the priest a real answer, the …"` → `"Tell me the whole truth about who gave you that …"` → `"His nephew Stephen brought it. It's a reward for…"` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why will he not speak to a priest?"` → `"I'll help you."` → `"Father Gregory sent me. He wants to know where y…"` → `"Tell me the whole truth about who gave you that …"` → `"His nephew Stephen brought it. It's a reward for…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why will he not speak to a priest?"` → `"I'll help you."` → `"Father Gregory sent me. He wants to know where y…"` → `"How about a purse of silver to refresh your memo…"` → `"His nephew Stephen brought it. It's a reward for…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why will he not speak to a priest?"` → `"I'll help you."` → `"He bought it at a distant market, just as he cla…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why will he not speak to a priest?"` → `"I'll help you."` → `"Father Gregory sent me. He wants to know where y…"` → `"If you don't give the priest a real answer, the …"` → `"I know where it came from, but I'm keeping it to…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Andrew is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why will he not speak to a priest?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 68a8068f1368
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 68a8068f1368 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 68a8068f1368 --all-paths
```

