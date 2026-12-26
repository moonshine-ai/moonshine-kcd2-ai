# A Ghost from the Past (`e8d08a32ad66`) — Score: **80.5 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Till Death Do Us Part* (`two-margarethas`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `9` (`14/22` scripted sequences covered)
- **Follows**: `c25f8b641a23` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** This is a highly compelling follow-up to the predecessor scene, letting Henry deal with the domestic fallout of the letter he delivered. The narrative capitalizes brilliantly on Henry's role as the messenger (e.g., Alan's panicked 'You brought the bloody thing!'). However, a few epistemic seams require tightening: Adleta's initial offer needs to supply Alan's 'old debt' excuse to justify Henry's knowledge on the lie branch, and the target-dead journal logs currently forget that Henry already knows who sent the letter. These are easily mended via AUTO_FIXABLE rewrites, resulting in a gold-standard sequential quest.

**Player Experience:** Players will appreciate the continuity of seeing the immediate consequences of their delivery in the previous quest. The interaction where Alan lashes out at Henry for stirring the pot is a standout moment of narrative reactivity. Resolving the domestic tension by blackmailing Alan, taking a bribe, or telling Adleta the truth offers rich roleplaying, and the offscreen hospitality reward perfectly reinforces the grounded, peasant-level stakes of the world.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **24.7** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **80.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | The plot elegantly follows up on the previous quest, using Henry's status as the messenger to escalate the stakes. Alan's reaction is entirely logical and dramatically satisfying. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Major slip on the 'giver_lied' branch, as Adleta never tells Henry about the 'old debt' excuse, making Henry's lie telepathic. Additionally, target-dead logs temporarily 'forget' that Henry knows Marika sent the letter. |
| **Voice & Journal Fluency** | **4 / 5** | Strong character voices, particularly Alan's desperate outbursts. Missing walk-up hooks and generic accept/opener lines slightly detract from the flow. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless adherence to offscreen hospitality rules (empty reward_class is correctly mapped to a social promise). The domestic stakes are perfectly scaled. |
| **Fun, Stakes & Agency** | **5 / 5** | Rich player agency with meaningful branches (threaten, pay, lie, truth) and excellent connective tissue to the previous quest. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Till Death Do Us Part*) | **`SYMPATHETIC`** | Splitting the complex 'Till Death Do Us Part' generated story into a sequential delivery followed by this domestic interrogation scene is excellent design. It maintains the core tension of the bigamist brewer/farmer while adhering to engine limits. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The bigamy situation perfectly mirrors the cited 1379-1382 Archdeaconry of Prague visitation records (#773, #951), capturing the messy reality of marital status and mobility in 14th-century Bohemia. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `deliver` of a custom letter to the brewer, then a return with tell / lie; the second wife is a third talkable soul who needs a few lines. Paying for the lie is the existing money transfer. Nobody's routine changes; the marriage that breaks or doesn't lives in the cards.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Visitation 1379–82 (#773)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Brandýs nad Labem (Brandiss / Mikow sub Melniko)): Jaxo reports that his parishioner Swacho the brewer has been bigamously married to a woman in Brandýs for twelve years while his legitimate wife lives near Mělník. Both wives are named Margaretha, and Swacho never takes communion.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 243 [Record #773]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=243) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/245.jpg)
  - *Primary Excerpt (trans.):* "Swacho the brewer, his parishioner, having a legitimate wife named Margareta in the village of Mikow below Melnik, married another to himself there in Brandiss, also named Margaretha twelve years ago, concerning which it was also spoken many times in past v..."
- **Visitation 1379–82 (#951)** (*Direct Bohemian Archival Record*, 1379 · Kořice; Kostelec (Korziczan; Kostelecz)): Pesko the herdsman says that fourteen years ago, before he met Wanka, he married a woman named Nedka in Kořice by words of the present, lived with her for half a year, left her, went to Kostelec, and there married Wanka (recorded as Velka) by words of the present.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 279 [Record #951]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=279) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/281.jpg)
  - *Primary Excerpt (trans.):* "Also Pesko, the aforesaid herdsman, says that he before 14 years or so, before he contracted with the said Wanka, had contracted marriage by words of the present with a certain Nedka in Korziczan, with whom he remained half a year, and leaving her went into..."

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
            <h3>Visitation 1379–82 (#773)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Brandýs nad Labem (Brandiss / Mikow sub Melniko)</p>
          <p>Jaxo reports that his parishioner Swacho the brewer has been bigamously married to a woman in Brandýs for twelve years while his legitimate wife lives near Mělník. Both wives are named Margaretha, and Swacho never takes communion.</p>
          <blockquote class="source-quote">&ldquo;Swacho the brewer, his parishioner, having a legitimate wife named Margareta in the village of Mikow below Melnik, married another to himself there in Brandiss, also named Margaretha twelve years ago, concerning which it was also spoken many times in past visitations. And the...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 243 [Record #773].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=243" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/245.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#951)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1379 · Kořice; Kostelec (Korziczan; Kostelecz)</p>
          <p>Pesko the herdsman says that fourteen years ago, before he met Wanka, he married a woman named Nedka in Kořice by words of the present, lived with her for half a year, left her, went to Kostelec, and there married Wanka (recorded as Velka) by words of the present.</p>
          <blockquote class="source-quote">&ldquo;Also Pesko, the aforesaid herdsman, says that he before 14 years or so, before he contracted with the said Wanka, had contracted marriage by words of the present with a certain Nedka in Korziczan, with whom he remained half a year, and leaving her went into Kostelecz and servi...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 279 [Record #951].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=279" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/281.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] L01** (epistemic) at `npc_quest_text.offer` (npc_quest_text.offer): Adleta never tells Henry that Alan's excuse is an 'old debt', making Henry's lie on the giver_lied branch a telepathic epistemic breach. It also lacks direct acknowledgment that Henry is the messenger.
  - *Proposed Rewrite:* "You brought Alan that letter from Kuttenberg, so you might know why he turned white reading it. He claims it's an old debt, but I saw a woman's name on the fold. Get the truth out of him, and I'll promise you a hot supper at the back door and the good end of the joint."
- **[MINOR] L02** (epistemic) at `npc_quest_text.log_target_dead` (npc_quest_text.log_target_dead): Henry claims 'before I could find out what the letter said', but he already knows its contents because he delivered it for Marika Bell. He only needed Alan's confession.
  - *Proposed Rewrite:* "Alan died before I could get him to confess to Adleta. Now I have to go and break the news to her."
- **[MINOR] L03** (epistemic) at `npc_quest_text.log_completed_dead` (npc_quest_text.log_completed_dead): Henry claims Alan passed away 'without ever revealing what the letter said' and leaves Henry with 'no answers', ignoring Henry's prior knowledge from the predecessor quest.
  - *Proposed Rewrite:* "Alan passed away without admitting the truth to his wife. I brought the news to Adleta, leaving me with empty hands."
- **[POLISH] L07** (narrative_sense) at `npc_quest_text.log_started` (npc_quest_text.log_started): The journal phrasing acts slightly as if Henry doesn't already know the letter is from Kuttenberg.
  - *Proposed Rewrite:* "Adleta wants to know the truth about the Kuttenberg letter her husband Alan received. She's sure he's hiding a mistress, and wants me to get a confession out of him."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — greet_offer is empty, missing the vital walk-up hook.
  - *Proposed Rewrite:* "You're the lad who brought that letter. A word with you!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Generic opener instead of reacting to the specific walk-up hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You seem troubled, Goodwife. Is it about the letter?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (npc_quest_lines.accept): `ask` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Generic accept line for an 'ask' quest.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "I'll see if I can get him to talk."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Adleta"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Alan"]
    Target -- "persuade" --> TurnIn["Return to Adleta"]
    Target -- "threaten" --> TurnIn["Return to Adleta"]
    Target -- "pay" --> TurnIn["Return to Adleta"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows exceptionally well, especially Alan's recognition of Henry as the messenger. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Epistemic flow works once the offer is rewritten to explicitly mention the debt. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Fallback to threaten works perfectly for Henry's tougher persona. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Valid and responsive. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Alan taking the hush money to fund his potential escape is a great detail. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Henry cites the 'old debt' excuse without having heard it from Alan or Adleta. Fixable by editing the offer text. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Adleta's angry dismissal is very much in character. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Logs claim Henry failed to 'find out what the letter said', contradicting his prior knowledge. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard early exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Adleta | `kpri_woman_7` | Pritoky | — | — |
| **target** | Alan | `kpri_man_21` | Pritoky | `(2322.4, 1836.7, 131.4)` | `#player:SetWorldPos({x=2322.4, y=1836.7, z=131.4})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Adleta:** *"Alan got a letter with a woman's name on it. He just shouts when I ask. Get the truth out of him in the yard, and I'll promise you a hot supper at the back door and the good end of the joint."*
3. **Pick Choice:** `"Why not ask him about it yourself?"` → **Henry:** *"Why not ask him about it yourself?"*
4. **Adleta:** *"I tried, but he just shouted at me and locked himself in his silence. He won't tell his wife, but he might tell a stranger who stands their ground."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Adleta:** *"Good. You'll find him just a few steps from here, working in the yard or the barn. Don't let him shout you down."*
7. **HUD Objective:** `Find out from Alan about the letter.`
8. **Journal Entry:** *"Adleta wants to know what was in the letter her husband Alan received. She's sure he's hiding a Kuttenberg mistress, but I need to ask him myself."*
9. **Pick Choice:** `"Adleta sent me. She saw the woman's name on the letter I brought you and wants to know the truth."` → **Henry:** *"Adleta sent me. She saw the woman's name on the letter I brought you and wants to know the truth."*
10. **Alan:** *"You brought the bloody thing, you tell Adleta! It's a demand for an old debt, and if I don't pay it, I'll end up in the pillory."*
11. **Pick Choice:** `"She thinks you have a mistress and a bastard in Kuttenberg. If you don't tell her, she'll tear the house apart looking for proof."` → **Henry:** *"She thinks you have a mistress and a bastard in Kuttenberg. If you don't tell her, she'll tear the house apart looking for proof."*
12. **Alan:** *"Christ almighty... It's worse. The letter was from Marika. My first wife. Pavlena told me she burned in the church, but she's alive. If anyone finds out, I'll hang."*
13. **Journal Entry:** *"Alan finally admitted the letter was from his first wife, Marika, who did not burn in the church after all."*
14. **Opening Greeting (Adleta):** *"Did you squeeze the truth out of Alan in the yard? I ain't playing the fool for no man, not if he's hiding some harlot from me."*
15. **Pick Choice:** `"It wasn't a mistress. His first wife didn't burn in the fire, she's alive in Kuttenberg."` → **Henry:** *"It wasn't a mistress. His first wife didn't burn in the fire, she's alive in Kuttenberg."*
16. **Adleta:** *"His first wife? God almighty, a bigamist. Come to the back door whenever you like for a hot supper and the good end of the joint. Now leave me."*
17. **Journal Entry:** *"I told Adleta that Alan's first wife is alive, and she handed over her promised reward."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Adleta sent me. She saw the woman's name on the …"` → `"She thinks you have a mistress and a bastard in …"` → `"It wasn't a mistress. His first wife didn't burn…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why not ask him about it yourself?"` → `"I'll help you."` → `"Adleta sent me. She saw the woman's name on the …"` → `"She thinks you have a mistress and a bastard in …"` → `"Tell me the whole truth, or I'll go to the villa…"` → `"It wasn't a mistress. His first wife didn't burn…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why not ask him about it yourself?"` → `"I'll help you."` → `"Adleta sent me. She saw the woman's name on the …"` → `"Tell me the whole truth, or I'll go to the villa…"` → `"It wasn't a mistress. His first wife didn't burn…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why not ask him about it yourself?"` → `"I'll help you."` → `"Adleta sent me. She saw the woman's name on the …"` → `"How about a purse for your trouble? Tell me what…"` → `"It wasn't a mistress. His first wife didn't burn…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why not ask him about it yourself?"` → `"I'll help you."` → `"He's telling the truth. It's just a reminder of …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why not ask him about it yourself?"` → `"I'll help you."` → `"Adleta sent me. She saw the woman's name on the …"` → `"She thinks you have a mistress and a bastard in …"` → `"I spoke to him, but I'm not going to tell you wh…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Alan is dead, so you won't be getting any answer…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why not ask him about it yourself?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest e8d08a32ad66
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest e8d08a32ad66 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest e8d08a32ad66 --all-paths
```

