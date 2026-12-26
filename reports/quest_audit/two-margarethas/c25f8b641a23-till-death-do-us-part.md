# Till Death Do Us Part (`c25f8b641a23`) — Score: **19.4 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Till Death Do Us Part* (`two-margarethas`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `5` (`9/12` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest 'Till Death Do Us Part' fundamentally flattens its excellent historical source story into a mechanical fetch-and-deliver errand, stripping the player of moral agency. While Alan begs Henry to lie to his first wife, the quest offers no mechanical branch to do so, forcing Henry to mundanely report successful delivery and ignore the very drama the scene sets up. Furthermore, the quest promises a dynamic vendor discount from a giver who has no shop, resulting in a broken, empty reward.

**Player Experience:** A promising setup is ruined by a railroaded conclusion. I meet a desperate refugee in Kuttenberg who wants me to find her lost husband. When I deliver the letter to him in the next village, he panics and begs me to tell her he's dead. But my only dialogue option with the wife afterward is 'I put your letter in his hands.' I have absolutely no way to lie, confront him, or take a bribe, making the entire dramatic beat pointless. Worse, my reward is a 'stall discount' from a woman who spends her days dicing and has no shop.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **5.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **18.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **6.8** | 20.0 |
| **Overall Quality Score** | **19.4** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | Alan's panicked reaction completely misaligns with the available quest endings. He pleads with Henry to report him dead, but Henry has no option to even address this, forcing a nonsensical, robotic hand-in. Additionally, the giver promises a shop discount despite not owning a shop. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Major spatial hallucination: Marika tells Henry to find a 'greengrocer's house, just a little ways past the apothecary', but Alan lives at a peasant parcel in the rural farming village of Pschitoky, which has no apothecary. Henry's complete lack of reaction to breaking the letter's seal or Alan's bigamy confession breaks immersion. |
| **Voice & Journal Fluency** | **3 / 5** | NPC dialogue is generally acceptable, but Henry's journal logs and hand-in reports are distressingly flat, particularly passing over a husband fleeing his first wife with the line 'I put your letter in Alan's hands'. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Texture is largely correct to 1403 Bohemia's rural environment and the chaos of the wars, despite the persistent spelling error of 'Pritoky' instead of the required English exonym 'Pschitoky'. |
| **Fun, Stakes & Agency** | **2 / 5** | By gutting the 'truth vs lie' dilemma of the source material, the quest abandons what made the premise compelling, leaving a task with zero meaningful player choice or twist. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Till Death Do Us Part*) | **`UNSYMPATHETIC`** | The quest betrays the core dilemma of the `generated-stories.md` source story. The original narrative thrives on the husband asking Henry to go back and lie, presenting the player with a choice to accept a bribe or tell the truth (and deal with the second wife). This implementation cuts the lie, the bribe, and the second wife entirely, collapsing a moral quandary into a static 'deliver one item' task with no player agency. |
| **Primary Historical Grounding** (`2` linked sources) | **`MINOR_SLIP`** | While village burning and refugee displacement grounded the initial setup well, removing the bigamy angle strips the quest of its connection to the 1379-82 Visitation primary sources (Swacho the brewer / Pesko the herdsman) that inspired the prompt. |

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

### A. Requires Human Input (`3` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.hand_read` (npc_quest_lines.hand_read): The quest railroads Henry into telling the truth despite Alan begging him to lie. The complete absence of a 'lie' dialogue branch or bribe strips the drama and renders Alan's reaction pointless.
  - **Option 1:** Add a 'lie' dialogue branch where Henry can take a bribe from Alan and tell Marika he was dead.
  - **Option 2:** Add an 'extort' option where Henry demands money from Alan in exchange for keeping his secret, aligning with the source story.
- **[MAJOR] L02** (reward_world) at `npc_quest_text.offer` (npc_quest_text.offer): Marika promises a 'standing price on my goods' as a reward (M08), but her metadata reveals she is an unemployed loiterer/dicer without a shop stall. The game engine resolves her reward class as empty, leaving the player unrewarded.
  - **Option 1:** Change Marika's reward promise to her 'last hidden few groschen' and grant tangible `reward_groschen`.
  - **Option 2:** Equip Marika with an heirloom piece of jewelry she offers as physical payment.
- **[MAJOR] M08** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here is the ` — slate: 'a standing price at her stall or shop, below what strangers pay, for as long as she keeps it'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory!
  - *Current text:* "God bless you. Here is the standing price I promised, for as long as I keep this stall."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.

### B. Auto-Fixable by Model Pass (`8` issues)

- **[MAJOR] L03** (epistemic) at `npc_quest_lines.agreed` (npc_quest_lines.agreed): Marika gives directions mentioning an 'apothecary' and 'greengrocer's house', but the target is a farmer living at a peasant parcel in the rural village of Pschitoky.
  - *Proposed Rewrite:* "God bless you. He's in Pschitoky, a short walk west from here. Just ask around the peasant houses, someone is bound to know him."
- **[MINOR] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Pre-detected M01: Walk-up `greet_offer` sequence is completely empty, providing no hook for the player.
  - *Proposed Rewrite:* "Please... is there a kind soul heading west? My leg won't carry me..."
- **[MINOR] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Pre-detected M02: Uses a generic fallback opener rather than reacting to the giver's hook condition.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You said you have a bad leg. Do you need help?"
- **[MINOR] M03** (bible_period) at `npc_quest_text.description`: Inconsistent Czech spelling `Pritoky`; KCD2 English exonym in `bible.md` §8 is `Pschitoky`.
  - *Current:* "Marika Bell, a townswoman in Kuttenberg, believes her long-lost husband Alan is farming in Pritoky. She gave me a letter to put in his hands. Let's see if this farmer is really her ghost."
  - *Proposed Rewrite:* "Use standard KCD2 English settlement/landmark naming."
- **[MINOR] M04** (bible_period) at `npc_quest_text.log_started` (npc_quest_text.log_started): Inconsistent Czech spelling `Pritoky`; KCD2 English exonym in `bible.md` §8 is `Pschitoky`. — Pre-detected M04: Misspelled 'Pritoky' instead of 'Pschitoky'.
  - *Current:* "Marika Bell gave me a letter for a farmer named Alan in Pritoky, hoping he's her lost husband. I just have to hand it to him."
  - *Proposed Rewrite:* "Marika Bell gave me a letter for a farmer named Alan in Pschitoky, hoping he's her lost husband. I just have to hand it to him."
- **[MINOR] M05** (bible_period) at `npc_quest_text.objective` (npc_quest_text.objective): Inconsistent Czech spelling `Pritoky`; KCD2 English exonym in `bible.md` §8 is `Pschitoky`. — Pre-detected M05: The settlement 'Pritoky' is improperly spelled under KCD2 exonym standard; should be 'Pschitoky'.
  - *Current:* "Deliver Marika's letter to Alan in Pritoky."
  - *Proposed Rewrite:* "Deliver Marika's letter to Alan in Pschitoky."
- **[MINOR] M06** (bible_period) at `npc_quest_lines.greet_owed`: Inconsistent Czech spelling `Pritoky`; KCD2 English exonym in `bible.md` §8 is `Pschitoky`.
  - *Current:* "Have you made it out to Pritoky yet? I won't sleep a wink until I know that letter is safe in Alan's hands."
  - *Proposed Rewrite:* "Use standard KCD2 English settlement/landmark naming."
- **[MINOR] M07** (bible_period) at `npc_quest_lines.letter`: Inconsistent Czech spelling `Pritoky`; KCD2 English exonym in `bible.md` §8 is `Pschitoky`.
  - *Current:* "My dearest Alan. If this finds you, know that your Marika did not perish in the church fire. I hid in the woods and dragged myself to Kuttenberg with Benesh and the others. My leg is badly healed and we live poorly under a ruined roof, but I have never stopped asking for you. They say a farmer with your face lives in Pritoky. If it is you, I beg you to come to the silver town. Your devoted wife, Marika."
  - *Proposed Rewrite:* "Use standard KCD2 English settlement/landmark naming."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Marika Bell"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Alan"]
    Target -- "hand" --> TurnIn["Return to Marika Bell"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Ignores the target's dramatic plea and concludes with a fake, unredeemable reward. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Same flaws as canonical_full. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **BROKEN** | Fails to acknowledge that Henry read the letter; Henry remains a robotic messenger. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Refusal state is structurally sound, if emotionally empty. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Works as intended for dropping the quest. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Marika Bell | `kkut_extras_woman_150` | Kuttenberg | — | — |
| **target** | Alan | `kpri_man_21` | Pritoky | `(2322.4, 1836.7, 131.4)` | `#player:SetWorldPos({x=2322.4, y=1836.7, z=131.4})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Marika Bell:** *"God willing, you can help. I heard my lost husband Alan farms in Pschitoky, but my bad leg won't bear the walk. Carry this letter straight to his hand, and I'll give you a standing price on my goods."*
3. **Pick Choice:** `"What if he isn't your husband?"` → **Henry:** *"What if he isn't your husband?"*
4. **Marika Bell:** *"Then he'll tell you he knows no Marika. But God willing, it's my Alan, and he has been searching for me all this time."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Marika Bell:** *"God bless you. He's in Pschitoky, a short walk to the west from here. Look for the greengrocer's house, just a little ways past the apothecary."*
7. **HUD Objective:** `Deliver Marika's letter to Alan in Pritoky.`
8. **Journal Entry:** *"Marika Bell gave me a letter for a farmer named Alan in Pritoky, hoping he's her lost husband. I just have to hand it to him."*
9. **Pick Choice:** `"I have a letter for you, from Marika Bell."` → **Henry:** *"I have a letter for you, from Marika Bell."*
10. **Alan:** *"Marika? What is this nonsense? Give it here."*
11. **Alan:** *"God's nails... no. Listen to me, lad. Tell her I'm dead, tell her anything you want. I'm not going back to Kuttenberg."*
12. **Journal Entry:** *"I handed the letter to Alan. Marika Bell will want to hear it."*
13. **Opening Greeting (Marika Bell):** *"Have you made it out to Pritoky yet? I won't sleep a wink until I know that letter is safe in Alan's hands."*
14. **Pick Choice:** `"I put your letter in Alan's hands."` → **Henry:** *"I put your letter in Alan's hands."*
15. **Marika Bell:** *"God bless you. Here is the standing price I promised, for as long as I keep this stall."*
16. **Journal Entry:** *"I gave the letter to Alan, and Marika granted me a standing price at her stall just as she promised."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I have a letter for you, from Marika Bell."` → `"I put your letter in Alan's hands."`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"Is there anything I can help you with?"` → `"What if he isn't your husband?"` → `"I'll help you."` → `"I have a letter for you, from Marika Bell."` → `"I put your letter in Alan's hands."`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"Is there anything I can help you with?"` → `"What if he isn't your husband?"` → `"I'll help you."` → `"I'm sorry, but I lost your letter."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"What if he isn't your husband?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest c25f8b641a23
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest c25f8b641a23 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest c25f8b641a23 --all-paths
```

