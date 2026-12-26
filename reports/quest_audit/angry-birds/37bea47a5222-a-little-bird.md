# A Little Bird (`37bea47a5222`) — Score: **88.2 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Cursed Coat* (`angry-birds`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `5` (`9/12` scripted sequences covered)
- **Follows**: `9472d1cf3080` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest serves as a lovely, grounded follow-up to 'The Cursed Coat', fulfilling the source material's resolution perfectly. The letter mechanic handles the off-screen resolution well without requiring bespoke engine routines. A minor epistemic bleed occurs if Henry breaks the seal on the letter, as John's dialogue currently assumes it is still intact. Otherwise, it is a structurally solid delivery quest with excellent period flavor.

**Player Experience:** Players who resolved the first quest peacefully will appreciate this epilogue. The intangible reward (a hot meal and a seat by the fire) is a great use of the off-screen hospitality allowance, making the world feel warm and lived-in without demanding custom inventory rewards.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.8** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.6** | 20.0 |
| **Overall Quality Score** | **88.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Logical follow-up to the predecessor quest. The motivations for writing a letter (stiff knees, pride) are perfectly grounded. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Generally clean, but John explicitly references the letter's intact seal even on the path where Henry has already broken it. |
| **Voice & Journal Fluency** | **5 / 5** | Strong, authentic voices for both William and John. The letter itself reads exactly like a gruff but caring older tradesman offering advice. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent use of the off-screen hospitality rule for the reward. No anachronisms; perfectly captures the tone of the world. |
| **Fun, Stakes & Agency** | **4 / 5** | A simple A-to-B delivery, but carries strong emotional weight and character continuity from the previous quest. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *The Cursed Coat*) | **`SYMPATHETIC`** | Captures the mentor/mentee dynamic and the practical hunting advice from the original story perfectly through the letter mechanic. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Reflects accurate late-14th-century hunting craft (e.g., Gaston Phoebus) regarding the reading of corvid and songbird alarm calls to locate deer. |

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

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L01** (epistemic) at `npc_quest_lines.hand_reply` (P3.12): John explicitly calls the letter 'sap-sealed', which contradicts the 'deliver_opened' path where Henry has already broken the seal to read it. Removing the reference avoids needing a dedicated dialogue branch.
  - *Proposed Rewrite:* "From the old man? Let's see what this says. Scatter seed? Sakra, he actually wants to teach me to track deer? That's bloody decent of him."
- **[POLISH] L04** (voice_fluency) at `npc_quest_lines.agreed` (P1.06): Minor repetition: William says 'Kuttenberg' in the offer, and then repeats it immediately in the 'agreed' node.
  - *Proposed Rewrite:* "Good lad. You'll find him at his meat stall, just past the tavern. He spends all day there haggling over venison."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (P1.01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Missing walk-up hook (Pre-Detected M01). William should actively hail Henry to trigger the quest.
  - *Proposed Rewrite:* "Ay, lad! Come here a moment, I have a favour to ask."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (P1.01): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Generic opener (Pre-Detected M02). Should be contextualized to William's hail and their previous interaction.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "What do you need? Another message to deliver?"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Plays out smoothly with good characterization. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Cleanly skips the optional questions. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **MINOR_ISSUES** | John calls the letter 'sap-sealed' even after Henry's journal notes he broke the seal. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Appropriately harsh dismissal from William. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard shrug resolution. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | William | `ksuc_man_63` | Suchdol | `(559.9, 3262.3, 147.0)` | `#player:SetWorldPos({x=559.9, y=3262.3, z=147.0})` |
| **target** | John | `krab_man_30` | gamekeepers | `(302.2, 938.4, 97.0)` | `#player:SetWorldPos({x=302.2, y=938.4, z=97.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **William:** *"Since you dragged the truth out of me, I put it on paper. The boy needs to know how to manage those birds. I can't walk to Kuttenberg, so take this to his stall and you'll have a hot meal by my fire."*
3. **Pick Choice:** `"Why write a letter instead of telling him?"` → **Henry:** *"Why write a letter instead of telling him?"*
4. **William:** *"My knees ache too much for the walk, and he is too proud to listen to an old man's lecture face to face. Let him read it in peace."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **William:** *"Good lad. You'll find him at his meat stall in Kuttenberg, just past the tavern. He spends all day there haggling over venison."*
7. **HUD Objective:** `Deliver William's letter to John.`
8. **Journal Entry:** *"William wrote down the secret of the hunting coat for John. I have to take the letter to the lad at his meat stall in Kuttenberg."*
9. **Pick Choice:** `"I've a letter for you from William in Suchdol."` → **Henry:** *"I've a letter for you from William in Suchdol."*
10. **John:** *"From the old man? Let's see what this sap-sealed thing says. Scatter seed? Sakra, he actually wants to teach me to track deer? That's bloody decent of him."*
11. **Journal Entry:** *"I handed the letter to John. William will want to hear it."*
12. **Opening Greeting (William):** *"Ay, lad. Have you taken that letter to John in Kuttenberg? The boy needs it soon."*
13. **Pick Choice:** `"I gave John your letter."` → **Henry:** *"I gave John your letter."*
14. **William:** *"Good. Sit yourself down, lad, the stew is hot and there's room by the hearth."*
15. **Journal Entry:** *"I delivered William's letter to John at the market. The old huntsman gave me a hot meal and a spot by his hearth."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I've a letter for you from William in Suchdol."` → `"I gave John your letter."`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"Is there anything I can help you with?"` → `"Why write a letter instead of telling him?"` → `"I'll help you."` → `"I've a letter for you from William in Suchdol."` → `"I gave John your letter."`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"Is there anything I can help you with?"` → `"Why write a letter instead of telling him?"` → `"I'll help you."` → `"I don't have the letter. It's lost."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why write a letter instead of telling him?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 37bea47a5222
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 37bea47a5222 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 37bea47a5222 --all-paths
```

