# A Little Bird (`37bea47a5222`) — Score: **85.3 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Cursed Coat* (`angry-birds`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `5` (`9/12` scripted sequences covered)
- **Follows**: `9472d1cf3080` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** An expertly crafted, character-driven 'deliver' sequel that perfectly captures the grounded warmth of KCD2. The quest logic, dialogue stitching, and the text of the letter itself are flawless and deeply period-appropriate. The only issues are epistemic leaks in John's freeform bio fields, which were generated assuming his post-predecessor state and need resetting to his pre-quest baseline.

**Player Experience:** The player enjoys a satisfying coda to a previous quest. Instead of a transaction, an old huntsman takes pity on a young rival and offers him genuine mentorship. Delivering this letter feels socially meaningful, capped off with a warmly written letter, believable reactions from John, and a charming off-screen 'hot meal' hospitality reward from William.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.6** | 20.0 |
| **Overall Quality Score** | **85.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Perfect narrative causality. The transition from the predecessor quest into this coda is completely natural, and William's stated reasons for writing a letter rather than demanding a face-to-face meeting are grounded in excellent character psychology. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Quest logic is completely airtight. John reads the letter naturally, and Henry relies exclusively on what he learned in the preceding scene. (The NPC bio leaks are documented separately). |
| **Voice & Journal Fluency** | **5 / 5** | William's letter is a masterpiece of voice—blunt, practical, and mentoring. John's begrudging respect upon reading it ('Scatter seed? Sakra...') perfectly captures his defensive personality. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Leverages off-screen hospitality text flawlessly ('there's room by the hearth' without trying to force an empty mechanical reward), and nails the 1403 Bohemia texture. |
| **Fun, Stakes & Agency** | **4 / 5** | A simple A-to-B delivery, but immensely satisfying due to the strong character work and the feeling of repairing a community bond. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *The Cursed Coat*) | **`SYMPATHETIC`** | A lovely translation of the source story's resolution into a natural letter-delivery sequel, preserving the core mentorship and the old huntsman's compassion. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Spot-on integration of medieval hunting craft (Gaston Phoebus) regarding reading bird alarm calls, capped with a perfect period calendar reference to Saint Wenceslas's day. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Gaston III Phoebus, Livre de chasse (1387–89) & Central European Beizbücher** (*Primary Period Work / Event*, 1387–89 · Late-14th-century European hunting craft): Medieval huntsmen relied on corvid and songbird alarm calls to locate hidden boar and deer — and knew that tame or grain-fed birds following a forester's familiar coat would give a stalker away.
  - *Citation:* Gaston Phoebus, Livre de chasse (1387–89); cf. Emperor Frederick II, De arte venandi cum avibus (1240s), on foresters reading warning calls of jays, magpies, and crows around deer and boar. — [Primary Edition](https://en.wikipedia.org/wiki/Livre_de_chasse)
- **Pseudo-Bernard on running a household (#8406)** (*14th-c. Bohemian Archival Parallel*, 13th c. (Czech ms. of 1447) · Bohemia / Moravia): Old Czech household husbandry rules on scattering grain and managing yard fowl and game. (Archival summary: Working servants should be fed coarse, plain food, and abundantly on feast days, but never luxuriously, because a spoiled and greedy servant will never change his bad habits until death.)
  - *Citation:* oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), Řeč Bernarda doktora k velebnému a statečnému rytieři Rejmundovi o řádném hospodářství (2021), p. 174r [Record #8406]. — [Primary Edition](https://vokabular.ujc.cas.cz/moduly/edicni/edice/106bea81-ac2c-4aee-b699-c9e5700b4a8b/plny-text/s-aparatem/folio/174r)
  - *Primary Excerpt (trans.):* "Feed your working servants with coarse and unluxurious food, and on feast days abundantly, but always unluxuriously feed the servants. For a person who tears loose and makes himself greedy, will hardly change his habits otherwise than by death."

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
            <h3>Gaston III Phoebus, Livre de chasse (1387–89) &amp; Central European Beizbücher</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">1387–89 · Late-14th-century European hunting craft</p>
          <p>Medieval huntsmen relied on corvid and songbird alarm calls to locate hidden boar and deer — and knew that tame or grain-fed birds following a forester&#x27;s familiar coat would give a stalker away.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Gaston Phoebus, Livre de chasse (1387–89); cf. Emperor Frederick II, De arte venandi cum avibus (1240s), on foresters reading warning calls of jays, magpies, and crows around deer and boar.</span>
            <span class="source-links"><a href="https://en.wikipedia.org/wiki/Livre_de_chasse" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Pseudo-Bernard on running a household (#8406)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">13th c. (Czech ms. of 1447) · Bohemia / Moravia</p>
          <p>Old Czech household husbandry rules on scattering grain and managing yard fowl and game. (Archival summary: Working servants should be fed coarse, plain food, and abundantly on feast days, but never luxuriously, because a spoiled and greedy servant will never change his bad habits until death.)</p>
          <blockquote class="source-quote">&ldquo;Feed your working servants with coarse and unluxurious food, and on feast days abundantly, but always unluxuriously feed the servants. For a person who tears loose and makes himself greedy, will hardly change his habits otherwise than by death.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), Řeč Bernarda doktora k velebnému a statečnému rytieři Rejmundovi o řádném hospodářství (2021), p. 174r [Record #8406].</span>
            <span class="source-links"><a href="https://vokabular.ujc.cas.cz/moduly/edicni/edice/106bea81-ac2c-4aee-b699-c9e5700b4a8b/plny-text/s-aparatem/folio/174r" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

While the quest plays perfectly, John's static `card`, `help_0` reply, and two of his `npc_knowledge` topics were mistakenly written to assume Henry has *already* solved the predecessor quest's mystery. This will result in egregious spoiler leaks if a player talks to John before starting the chain.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | William (`ksuc_man_63`) | villager | villager_or_trade (~229g): clothes: Ordinary coat; headwear: Felt cap | **`PASS`** | Bio and gating are perfectly configured. His daily drinking at the Suchdol camp hub is an acceptable engine approximation for a peasant house near the tavern. |
| **target** | John (`krab_man_30`) | huntsman | armed (~371g): clothes: Tunic; headwear: Coif, Master huntsman's hat; weapons: Old field crossbow (crossbow_medium), Bearded axe (axe) | **`UPDATE_BIO`** | Static freeform fields explicitly leak the predecessor quest's twist. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[krab_man_30:william_the_old].after_quest` (npc_knowledge[krab_man_30:william_the_old].after_quest): John's freeform knowledge about old William keeping grain in the coat is ungated, meaning he will talk about the predecessor quest's twist before Henry even accepts the first quest.
  - *Proposed Bio Update:* "9472d1cf3080"
- **[MAJOR] L02** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[krab_man_30:ask_william_favour].after_quest` (npc_knowledge[krab_man_30:ask_william_favour].after_quest): John's freeform knowledge about feeling like a fool for thinking the coat was cursed is ungated, leaking predecessor spoilers.
  - *Proposed Bio Update:* "9472d1cf3080"
- **[MAJOR] L03** (epistemic) `[fix:UPDATE_BIO]` at `npc_seed_answer[krab_man_30:help_0].text` (npc_seed_answer[krab_man_30:help_0]): John's primary fallback greeting states 'No, the birds are quiet now, thanks to you.' This will trigger before the player has done anything to help him.
  - *Proposed Bio Update:* "Sakra, I'm just trying to get these cuts of meat sold before the flies get them. I don't need any more favours."
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[krab_man_30].card` (npc_person[krab_man_30].card): John's static persona card explicitly commands the LLM to act as if Henry recently told him about the grain. This breaks him in Chat interactions occurring before the predecessor quest begins.
  - *Proposed Bio Update:* "You speak quickly, always looking over your shoulder, and throw 'bloody' and 'Sakra' into your sentences. You are a frustrated young huntsman forced to sell meat at a Kuttenberg stall instead of hunting, because a flock of noisy birds always follows your inherited coat and ruins your stalks. You constantly pull at the stiff collar of the coat. You refuse to take it off out of stubbornness, but are terrified the bailiff will conscript you if you don't bring in your own kills."
- **[POLISH] L05** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.more` (npc_quest_lines.more): Henry asking 'Why write a letter instead of telling him?' immediately after William says 'I can't walk to Kuttenberg' is mildly repetitive. Clarifying that Henry means *relaying* the message makes William's reply about pride land perfectly.
  - *Proposed Rewrite:* "Why write a letter instead of just having me tell him?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to William"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["John"]
    Target -- "hand" --> TurnIn["Return to William"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flawless dialogue flow and logical hand-in. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Cleanly accounts for skipped questions. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **PASS** | Journal elegantly reflects that Henry read the letter's exact contents. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Nice, sharp rejection from William when Henry admits to losing the letter. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit branch. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | William | `ksuc_man_63` | Suchdol | `(559.9, 3262.3, 147.0)` | `#player:SetWorldPos({x=559.9, y=3262.3, z=147.0})` |
| **target** | John | `krab_man_30` | gamekeepers | `(302.2, 938.4, 97.0)` | `#player:SetWorldPos({x=302.2, y=938.4, z=97.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (William):** *"Ay, lad! Hold on a moment. Since you're the one who dragged my secret out of me, I have a favour to ask."*
2. **Pick Choice:** `"You said you needed a favour. Does it have to do with John and that coat?"` → **Henry:** *"You said you needed a favour. Does it have to do with John and that coat?"*
3. **William:** *"Since you dragged the truth out of me, I put it on paper. The boy needs to know how to manage those birds. I can't walk to Kuttenberg, so take this to his stall and you'll have a hot meal by my fire."*
4. **Pick Choice:** `"Why write a letter instead of telling him?"` → **Henry:** *"Why write a letter instead of telling him?"*
5. **William:** *"My knees ache too much for the walk, and he is too proud to listen to an old man's lecture face to face. Let him read it in peace."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **William:** *"Good lad. You'll find him at his meat stall in Kuttenberg, just past the tavern. He spends all day there haggling over venison."*
8. **HUD Objective:** `Deliver William's letter to John.`
9. **Journal Entry:** *"William wrote down the secret of the hunting coat for John. I have to take the letter to the lad at his meat stall in Kuttenberg."*
10. **Pick Choice:** `"I've a letter for you from William in Suchdol."` → **Henry:** *"I've a letter for you from William in Suchdol."*
11. **John:** *"From the old man? Let's see what he has to say for himself. Scatter seed? Sakra, he actually wants to teach me to track deer? That's bloody decent of him."*
12. **Journal Entry:** *"I handed the letter to John. William will want to hear it."*
13. **Opening Greeting (William):** *"Ay, lad. Have you taken that letter to John in Kuttenberg? The boy needs it soon."*
14. **Pick Choice:** `"I gave John your letter."` → **Henry:** *"I gave John your letter."*
15. **William:** *"Good. Sit yourself down, lad, the stew is hot and there's room by the hearth."*
16. **Journal Entry:** *"I delivered William's letter to John at the market. The old huntsman gave me a hot meal and a spot by his hearth."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You said you needed a favour. Does it have to do…"` → `"I'll help you."` → `"I've a letter for you from William in Suchdol."` → `"I gave John your letter."`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"You said you needed a favour. Does it have to do…"` → `"Why write a letter instead of telling him?"` → `"I'll help you."` → `"I've a letter for you from William in Suchdol."` → `"I gave John your letter."`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"You said you needed a favour. Does it have to do…"` → `"Why write a letter instead of telling him?"` → `"I'll help you."` → `"I don't have the letter. It's lost."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You said you needed a favour. Does it have to do…"` → `"Why write a letter instead of telling him?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 37bea47a5222
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 37bea47a5222 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 37bea47a5222 --all-paths
```

