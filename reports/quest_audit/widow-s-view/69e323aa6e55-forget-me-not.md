# Forget Me Not (`69e323aa6e55`) — Score: **87.2 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Forget Me Not* (`widow-s-view`) | **Kind**: `find` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `3` (`7/10` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest 'Forget Me Not' provides a beautifully authentic, grounded slice-of-life that perfectly matches KCD2's tone of domestic struggles and mourning. The premise, dialogue, and historical grounding are excellent. However, a major structural omission holds it back: the player can optionally find the carved wooden songbird keepsake, but there is no dialogue branch or journal entry for returning it, completely missing the intended emotional climax. Once the keepsake hand-in is added and a few minor text polishing updates are made, this will be a gold-standard quest.

**Player Experience:** Players encounter a grieving widow who gives a touching, mundane task grounded in a real human want. Searching the meadow for flowers is straightforward, but the discovery of the hidden wooden songbird rewards thorough exploration with a poignant narrative detail. Currently, returning to the widow falls flat because she does not react to the songbird. Fixing this will create a memorable, bittersweet conclusion.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **24.2** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **16.3** | 20.0 |
| **Overall Quality Score** | **87.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The core causality and stakes are extremely strong and believable. However, the lack of a hand-in branch for the optional keepsake leaves the story's climax unresolved. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Flawless. No unearned knowledge is assumed, and the paths cleanly separate essential instructions from optional lore. |
| **Voice & Journal Fluency** | **4 / 5** | Joan's voice carries appropriate grief and class markers. Henry's dialogue is solid, though his abandoned journal log lacks his characteristic shrug. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | A perfect fit for the world's tone. The stakes are domestic, death is treated with grounded realism, and directions use landmarks. |
| **Fun, Stakes & Agency** | **4 / 5** | The emotional hook is deeply compelling. Resolving the missing keepsake payoff will elevate this to a 5/5, rewarding players who explore and pay attention. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Forget Me Not*) | **`SYMPATHETIC`** | The quest gracefully preserves the emotional core of the source story. Changing the 'wooden heart' to a 'carved wooden songbird' is an excellent, sympathetic adaptation that uses an authentic in-game physical prop without losing the narrative beat. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The themes of faithful widowhood, grave visitation, and tender remembrance align perfectly with late 14th-century Bohemian custom and the cited primary sources (e.g., Johannes von Tepl's Der Ackermann aus Böhmen and the Sedlec consistory records). |

**Documented Scope / Pacing Adaptations:**
- The whittled wooden keepsake in the wild meadow grass is a carved wooden songbird (Humphrey teased Joan she sang as sweet as a nightingale) rather than a wooden heart, using an authentic in-game physical prop while keeping the exact emotional beat.

**Primary Historical Sources & Citations** *(Live on `kcd2.moonshine.ai/quests/forget-me-not.html`)*:
- **Johannes von Tepl (Jan ze Žatce), Der Ackermann aus Böhmen (c. 1401)** (*Primary Period Work / Event*, c. 1401 · Žatec & Prague, Kingdom of Bohemia): Bohemia's most celebrated work of personal spousal grief written almost to the year of KCD2's 1403 setting, testifying to the tender domestic remembrance of a late spouse in turn-of-the-century Bohemia.
  - *Citation:* Johannes von Tepl, Der Ackermann aus Böhmen / Oráč z Čech (composed in Bohemia c. 1401 following his wife Margaretha's death in 1400). — [Primary Edition](https://en.wikipedia.org/wiki/Der_Ackermann_aus_B%C3%B6hmen)
- **Štítný on the estates (chess book) (#8773)** (*14th-c. Bohemian Archival Parallel*, c. 1376–1400 · Bohemia / Moravia): Tomáš Štítný's Old Czech treatise (*Knížky o hře šachové a jiné*, c. 1376–1400) on the devotion and spiritual estate of faithful widows in late-14th-century Bohemia. (Archival summary: A widow does not sin if she remarries properly, but if she remains single without explicitly resolving to do so for God's sake, she will not receive the heavenly reward given to those who intentionally dedicate their widowhood to God.)
  - *Citation:* Šimek, František, Knížky o hře šachové a jiné (Tomáš ze Štítného) (1956), p. 76 [Record #8773]. — [Primary Edition](https://www.rbmonline.cz/portal/book/808?lpage=76) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/808/76.jpg)
  - *Primary Excerpt (trans.):* "However, just as a virgin, so also a widow, if she marries properly, by this she does not sin; and the same I say to men as to women. But if she dies, even being a widow, not having resolved above all things to remain a widow for God, she will not have the..."
- **Consistory acts 1392–1393 and 1396–1398 (#1565)** (*14th-c. Bohemian Archival Parallel*, 1392 · Sedlec (Sedlecz)): 1392 Sedlec & Kutná Hora consistory record establishing annual anniversary vigils and remembrance rites (*anniversarium*) for departed spouses and kin. (Archival summary: In exchange for the donation, the priest of Sedlec must perform annual vigils and masses for the dead, specifically for the donors' parents and for Jesco Chomerda and Dorothea.)
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 32 [Record #1565]. — [Primary Edition](https://www.rbmonline.cz/portal/book/461?lpage=32) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/461/50.jpg)
  - *Primary Excerpt (trans.):* "that the aforesaid lord pleban and his successors, by reason of the prescribed donation, four times through the circle of the year in perpetual times in the evening shall be bound to sing vigils of three lessons and on the morrow one mass for the dead and r..."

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
            <h3>Johannes von Tepl (Jan ze Žatce), Der Ackermann aus Böhmen (c. 1401)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">c. 1401 · Žatec &amp; Prague, Kingdom of Bohemia</p>
          <p>Bohemia&#x27;s most celebrated work of personal spousal grief written almost to the year of KCD2&#x27;s 1403 setting, testifying to the tender domestic remembrance of a late spouse in turn-of-the-century Bohemia.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Johannes von Tepl, Der Ackermann aus Böhmen / Oráč z Čech (composed in Bohemia c. 1401 following his wife Margaretha&#x27;s death in 1400).</span>
            <span class="source-links"><a href="https://en.wikipedia.org/wiki/Der_Ackermann_aus_B%C3%B6hmen" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Štítný on the estates (chess book) (#8773)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1376–1400 · Bohemia / Moravia</p>
          <p>Tomáš Štítný&#x27;s Old Czech treatise (*Knížky o hře šachové a jiné*, c. 1376–1400) on the devotion and spiritual estate of faithful widows in late-14th-century Bohemia. (Archival summary: A widow does not sin if she remarries properly, but if she remains single without explicitly resolving to do so for God&#x27;s sake, she will not receive the heavenly reward given to those who intentionally dedicate their widowhood to God.)</p>
          <blockquote class="source-quote">&ldquo;However, just as a virgin, so also a widow, if she marries properly, by this she does not sin; and the same I say to men as to women. But if she dies, even being a widow, not having resolved above all things to remain a widow for God, she will not have the reward from her wido...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Šimek, František, Knížky o hře šachové a jiné (Tomáš ze Štítného) (1956), p. 76 [Record #8773].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/808?lpage=76" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/808/76.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1392–1393 and 1396–1398 (#1565)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1392 · Sedlec (Sedlecz)</p>
          <p>1392 Sedlec &amp; Kutná Hora consistory record establishing annual anniversary vigils and remembrance rites (*anniversarium*) for departed spouses and kin. (Archival summary: In exchange for the donation, the priest of Sedlec must perform annual vigils and masses for the dead, specifically for the donors&#x27; parents and for Jesco Chomerda and Dorothea.)</p>
          <blockquote class="source-quote">&ldquo;that the aforesaid lord pleban and his successors, by reason of the prescribed donation, four times through the circle of the year in perpetual times in the evening shall be bound to sing vigils of three lessons and on the morrow one mass for the dead and read four masses in t...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 32 [Record #1565].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/461?lpage=32" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/461/50.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L01** (reward_world) at `npc_quest_lines.thanks_keepsake` (P1.12): The player can find an optional 'carved wooden songbird' keepsake, but there is no dialogue branch for handing it over or Joan reacting to it, depriving the quest of its emotional payoff.
  - **Option 1:** Create a `has_keepsake` dialogue branch where Henry hands over the bird and Joan reacts emotionally to her husband's whittling.
  - **Option 2:** Add a `log_completed_keepsake` journal state to record that Henry returned the special memento.
  - **Option 3:** Pace the resulting dialogue across two nodes if she needs a beat to react, as suggested by the writer's brief.

### B. Auto-Fixable by Model Pass (`2` issues)

- **[POLISH] L03** (voice_fluency) at `npc_quest_text.log_abandoned` (P3.12): The abandoned journal log is functional but lacks Henry's signature wry shrug or closing thought.
  - *Proposed Rewrite:* "I told Joan I wouldn't be fetching any flowers after all. She'll have to manage on her own. What can you do."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu).
  - *Proposed Rewrite:* "Oh, Humphrey... <sniffles> What am I to do without you?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Joan"]) --> Offer["Offer (find)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> WorldObj["Complete find Objective"] --> TurnIn["Return to Joan"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Plays well for the marigolds, but lacks the necessary dialogue branch and emotional payoff for handing in the optional songbird keepsake. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Clean, logical branch that works perfectly without the extra exposition. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Works structurally, though the journal log is a little dry and could use a classic Henry shrug. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Joan | `khor_woman_3` | Horany | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"You look troubled. Is something bothering you?"` → **Henry:** *"You look troubled. Is something bothering you?"*
2. **Joan:** *"It's my Humphrey. A year gone, and I want marigolds for his grave from the meadow past the chapel where we courted. My swollen legs won't carry me. Bring me a handful, and I'll offer you what help I can, whatever you ask."*
3. **Pick Choice:** `"Why that specific meadow?"` → **Henry:** *"Why that specific meadow?"*
4. **Joan:** *"It's where Humphrey courted me before we wed. Bringing a piece of that place to his grave means more to me than you know."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Joan:** *"Thank you, friend. My door is here by the chapel. Follow the path past it towards the trees, and you will find the meadow thick with them."*
7. **HUD Objective:** `Bring Joan 5 marigolds, fresh from the meadow.`
8. **Journal Entry:** *"Joan wants 5 marigolds to put on her husband's grave for the anniversary of his death, fresh from the wild meadow past the chapel where they courted."*
9. **Henry Self-Talk (`SayAside`):** *"This looks like the place. Marigolds, as far as you can see. No wonder they courted here."*
10. **World Action:** Gather 5x marigolds (plus optional carved wooden songbird)
11. **Opening Greeting (Joan):** *"Have you been to the meadow for my Humphrey's marigolds yet? It breaks my heart to see his resting place looking so terribly bare."*
12. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
13. **Joan:** *"Ah, you brought them. God bless you, friend. I'll set them by his cross. You have my word: whatever you want to know, you've only to ask me."*
14. **Journal Entry:** *"I brought Joan the marigolds for Humphrey's grave. She thanked me and promised to help me however she can: whatever I ask her, she'll answer."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look troubled. Is something bothering you?"` → `"I'll help you."` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look troubled. Is something bothering you?"` → `"Why that specific meadow?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 69e323aa6e55
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 69e323aa6e55 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 69e323aa6e55 --all-paths
```

