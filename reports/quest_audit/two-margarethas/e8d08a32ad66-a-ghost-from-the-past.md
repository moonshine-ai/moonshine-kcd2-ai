# A Ghost from the Past (`e8d08a32ad66`) — Score: **77.3 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Till Death Do Us Part* (`two-margarethas`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `9` (`14/22` scripted sequences covered)
- **Follows**: `c25f8b641a23` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** A strong, historically grounded micro-quest that elegantly continues the 'Till Death Do Us Part' storyline. The domestic stakes and dialogue are highly authentic to KCD2's tone. The primary issues are a minor epistemic leak on the minimal-exposition path, a backwards-logic 'bribe' framing on the pay branch, and a bio inconsistency where Alan's ungated knowledge still claims his first wife is dead despite the events of the predecessor quest.

**Player Experience:** Players will enjoy being caught in the middle of a tense domestic fallout after delivering the fateful letter. The confrontation with Alan feels earned, and the choices (tell the truth, lie to cover for him, or keep quiet) offer satisfying moral latitude. A few dialogue beats slightly break immersion if the player skips optional questions or pays Alan for info they already know.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **77.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Plot causality and stakes are excellent. The score is held back by the 'pay' branch, where Henry essentially pays Alan for the privilege of keeping Alan's secret (reverse blackmail), and a journal entry that implies Henry is learning about Marika for the first time. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Mostly clean, but the minimal-exposition path allows Henry to magically cite Adleta's specific suspicions of a 'mistress and a bastard in Kuttenberg' during the persuade check without ever hearing them. |
| **Voice & Journal Fluency** | **4 / 5** | NPC voices are earthy and grounded. Adleta's 'I ain't playing the fool for no man' leans slightly into American Western dialect, but the rest of the dialogue and the dry 'target dead' resolution are spot-on. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless execution of KCD2's domestic scale. The stakes are a marriage, a farm, and a hot supper at the back door. The offscreen hospitality reward perfectly matches the engine constraints. |
| **Fun, Stakes & Agency** | **5 / 5** | High player agency with satisfying 'hear all sides' tension. The player holds the radioactive secret and can resolve the domestic dispute through honesty, complicity, or walking away. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Till Death Do Us Part*) | **`SYMPATHETIC`** | The quest brilliantly compresses the historical bigamy case into a single household confrontation, using the messenger mechanic to tie the two wives together. Having the second wife suspect a mistress rather than a first wife is a highly plausible and dramatic engine adaptation. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Perfectly mirrors the 1379–1382 Visitation records of peasants (like Swacho the brewer) marrying by words of the present, abandoning spouses, and taking new wives in different villages. The threat of severe punishment (which historically brought excommunication and ecclesiastical penalties, if not always secular hanging) drives the tension authentically. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Alan's ungated freeform knowledge contradicts the chronological fact that Henry already delivered the letter proving his wife is alive. Adleta's persona card also misstates her quest reward.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Adleta (`kpri_woman_7`) | housekeeper | villager_or_trade (~109g): clothes: Work dress; headwear: Women's straw hat | **`UPDATE_BIO`** | Persona card lists an incorrect reward (spare key instead of hot supper). |
| **target** | Alan (`kpri_man_21`) | farmer | villager_or_trade (~134g): headwear: Coif, Round cap | **`UPDATE_BIO`** | Ungated knowledge topic 'marika_dead' still claims she died in a fire, which contradicts him speaking to the very messenger who just brought a letter from her. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.persuade` (npc_quest_lines.persuade): If the player skips the optional 'more' node, Adleta never mentions her suspicions of a 'mistress and a bastard in Kuttenberg'. Henry magically knowing and citing this specific guess in the persuade check is an epistemic leak.
  - *Proposed Rewrite:* "She thinks you're hiding a whore from her. If you don't tell the truth, she'll tear the house apart looking for proof."
- **[MAJOR] L02** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.pay` (npc_quest_lines.pay): Henry pays Alan 10 groschen and says '...and I can keep it quiet', which is reverse blackmail. Henry should not be paying Alan for the privilege of keeping Alan's secret. The coin should be framed as help for Alan to flee.
  - *Proposed Rewrite:* "Take this coin. You might need it if you have to run. Now tell me exactly what happened with Marika so I know what I'm dealing with."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kpri_man_21:marika_dead].text` (npc_knowledge[marika_dead]): Alan's ungated topic 'marika_dead' has him telling Henry 'My first wife Marika died six years ago'. Since this quest sequentially follows Henry delivering Marika's letter to Alan, telling the messenger that the sender is dead makes no sense.
  - *Proposed Bio Update:* "My first wife Marika... God help me, I thought she died in a burning church six years ago. I built a whole new life here, and now that letter has ruined everything."
- **[MINOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_told` (npc_quest_lines.log_told): The journal phrase 'Alan confessed to me that Marika really is his first wife' implies Henry is learning this for the first time, contradicting log_started ('I already know it's from his first wife').
  - *Proposed Rewrite:* "Alan admitted he thought his first wife Marika burned in a fire six years ago. Now he's terrified Adleta will find out she's still alive."
- **[MINOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kpri_woman_7].card` (npc_person.card): Adleta's persona card states she will 'pay a stranger with the spare key to the master's chest', but in the quest she actually promises and rewards Henry with 'a hot supper at the back door'.
  - *Proposed Bio Update:* "You are the practical heart of Zelinaruv dum. You speak loudly, you are direct, and you stand with your arms crossed to watch people. You want to know what was in the secret letter your husband Alan received; he claims it is an old debt, but you saw a woman's name on it and believe he has a mistress. You will promise a stranger a hot supper from your kitchen to get the truth out of him. You are also furious that Simon Carter will not return your best pruning knife lent at Candlemas."
- **[POLISH] L06** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.greet_owed` (npc_quest_lines.greet_owed): 'I ain't playing the fool for no man' leans slightly into American Western dialect rather than Bohemian peasant voice.
  - *Proposed Rewrite:* "Did you squeeze the truth out of Alan in the yard? I'm not playing the fool for him, not if he's hiding some harlot from me."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows perfectly with full exposition. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Epistemic leak in the persuade check. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Inherits the epistemic leak from the persuade attempt. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Threatening to expose him to the village works logically and narratively. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Reverse blackmail logic; Henry shouldn't pay to keep Alan's secret. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Lying to cover for Alan works smoothly. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Refusing to tell Adleta results in a highly authentic, angry dismissal. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Excellent, dry gallows-humor resolution. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandonment. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Adleta | `kpri_woman_7` | Pritoky | — | — |
| **target** | Alan | `kpri_man_21` | Pritoky | `(2322.4, 1836.7, 131.4)` | `#player:SetWorldPos({x=2322.4, y=1836.7, z=131.4})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Adleta):** *"You there! I need someone to talk sense into my husband before I take a broom to him."*
2. **Pick Choice:** `"You seem riled up. What's the matter?"` → **Henry:** *"You seem riled up. What's the matter?"*
3. **Adleta:** *"Alan got a letter with a woman's name on it. He claims it's just an old debt, but he shouts when I ask. Get the truth out of him in the yard, and I'll promise you a hot supper at the back door and the good end of the joint."*
4. **Pick Choice:** `"Why not ask him about it yourself?"` → **Henry:** *"Why not ask him about it yourself?"*
5. **Adleta:** *"I tried, but he just shouted at me and locked himself in his silence. He won't tell his wife, but he might tell a stranger who stands their ground."*
6. **Pick Choice:** `"I'll talk to him for you."` → **Henry:** *"I'll talk to him for you."*
7. **Adleta:** *"Good. You'll find him just a few steps from here, working in the yard or the barn. Don't let him shout you down."*
8. **HUD Objective:** `Find out from Alan about the letter.`
9. **Journal Entry:** *"Adleta wants to know the truth about the letter I brought for her husband Alan. I already know it's from his first wife, but I should see if he's willing to tell her."*
10. **Pick Choice:** `"Adleta sent me. She saw the woman's name on the letter I brought you and wants to know the truth."` → **Henry:** *"Adleta sent me. She saw the woman's name on the letter I brought you and wants to know the truth."*
11. **Alan:** *"You brought the bloody thing, you tell Adleta! It's a demand for an old debt, and if I don't pay it, I'll end up in the pillory."*
12. **Pick Choice:** `"She thinks you have a mistress and a bastard in Kuttenberg. If you don't tell her, she'll tear the house apart looking for proof."` → **Henry:** *"She thinks you have a mistress and a bastard in Kuttenberg. If you don't tell her, she'll tear the house apart looking for proof."*
13. **Alan:** *"Christ almighty... It's worse. The letter was from Marika. My first wife. Pavlena told me she burned in the church, but she's alive. If anyone finds out, I'll hang."*
14. **Journal Entry:** *"Alan confessed to me that Marika really is his first wife, who didn't burn in the fire after all. He's terrified of Adleta finding out."*
15. **Opening Greeting (Adleta):** *"Did you squeeze the truth out of Alan in the yard? I ain't playing the fool for no man, not if he's hiding some harlot from me."*
16. **Pick Choice:** `"It wasn't a mistress. His first wife didn't burn in the fire, she's alive in Kuttenberg."` → **Henry:** *"It wasn't a mistress. His first wife didn't burn in the fire, she's alive in Kuttenberg."*
17. **Adleta:** *"His first wife? God almighty, a bigamist. Come to the back door whenever you like for a hot supper and the good end of the joint. Now leave me."*
18. **Journal Entry:** *"I told Adleta that Alan's first wife is alive, and she handed over her promised reward."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You seem riled up. What's the matter?"` → `"I'll talk to him for you."` → `"Adleta sent me. She saw the woman's name on the …"` → `"She thinks you have a mistress and a bastard in …"` → `"It wasn't a mistress. His first wife didn't burn…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You seem riled up. What's the matter?"` → `"Why not ask him about it yourself?"` → `"I'll talk to him for you."` → `"Adleta sent me. She saw the woman's name on the …"` → `"She thinks you have a mistress and a bastard in …"` → `"Adleta sent me. She saw the woman's name on the …"` → `"Tell me the whole truth, or I'll go to the villa…"` → `"It wasn't a mistress. His first wife didn't burn…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You seem riled up. What's the matter?"` → `"Why not ask him about it yourself?"` → `"I'll talk to him for you."` → `"Adleta sent me. She saw the woman's name on the …"` → `"Tell me the whole truth, or I'll go to the villa…"` → `"It wasn't a mistress. His first wife didn't burn…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You seem riled up. What's the matter?"` → `"Why not ask him about it yourself?"` → `"I'll talk to him for you."` → `"Adleta sent me. She saw the woman's name on the …"` → `"How about a purse for your trouble? Tell me what…"` → `"It wasn't a mistress. His first wife didn't burn…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You seem riled up. What's the matter?"` → `"Why not ask him about it yourself?"` → `"I'll talk to him for you."` → `"He's telling the truth. It's just a reminder of …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You seem riled up. What's the matter?"` → `"Why not ask him about it yourself?"` → `"I'll talk to him for you."` → `"Adleta sent me. She saw the woman's name on the …"` → `"She thinks you have a mistress and a bastard in …"` → `"I spoke to him, but I'm not going to tell you wh…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You seem riled up. What's the matter?"` → `"I'll talk to him for you."` → `"Alan is dead, so you won't be getting any answer…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You seem riled up. What's the matter?"` → `"Why not ask him about it yourself?"` → `"I'll talk to him for you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest e8d08a32ad66
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest e8d08a32ad66 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest e8d08a32ad66 --all-paths
```

