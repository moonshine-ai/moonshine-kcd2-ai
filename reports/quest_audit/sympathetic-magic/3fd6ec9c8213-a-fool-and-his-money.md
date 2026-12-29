# A Fool and His Money (`3fd6ec9c8213`) — Score: **44.8 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Sour Stomach* (`sympathetic-magic`) | **Kind**: `buy` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`11/17` scripted sequences covered)
- **Follows**: `5f8274531a7f` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest adapts the second half of the 'A Sour Stomach' source story, sending Henry to buy a fake charm from a beggar. While splitting the graveyard ambush and the charm purchase into two sequential quests is a sympathetic and smart pacing choice, this scene's execution suffers from a major epistemic blocker: the 'giver_lied' branch allows Henry to hand over a physical charm he never acquired. Furthermore, there are severe bio leaks where both NPCs speak about the quest's conclusion before Henry even visits them, and the conversational stitching from the predecessor quest repeats exposition jarringly.

**Player Experience:** The player is given the name 'Stinky William' at the end of the previous quest, but when starting this one, Ernest repeats the exact same instructions and hands over the items conceptually again. If the player immediately chooses to lie to Ernest, Henry magically produces a charm he hasn't fetched. If the player chats with the beggar or Ernest outside of quest nodes, they will hear spoilers about the transaction before it has taken place.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **7.3** | 30.0 |
| Character Voice & 1403 Period Craft | **18.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **44.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The 'giver_lied' branch expects Henry to physically hand over an item he has not retrieved. Conversational stitching between quests is repetitive. |
| **Epistemic Hygiene & Stitching** | **1 / 5** | Massive epistemic leaks in NPC bios reveal the quest's resolution before it begins, and the 'lie' branch completely breaks causality by bypassing the item acquisition step. |
| **Voice & Journal Fluency** | **3 / 5** | Ernest sounds appropriately miserable and paranoid, but Stinky William uses academic terms ('Sympathetic magic needs a tie to the flesh') instead of earthy 1403 superstition. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | The stakes, the fake magic, the demand for groschen, and the item hand-offs fit the setting well, with only minor vocabulary slips. |
| **Fun, Stakes & Agency** | **4 / 5** | Dealing with a charlatan beggar to cure a hypochondriac townsman's 'curse' is a classic, grounded KCD interaction. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Sour Stomach*) | **`SYMPATHETIC`** | Splitting the graveyard ambush and the charm acquisition into two linked quests (the predecessor and this one) is excellent editorial judgment that preserves the original story's mechanics and stakes without overloading a single scene. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The practice of selling folded paper slips of nonsense as protective amulets, and demanding an article of clothing from the cursed person, aligns perfectly with late 14th-century Prague Consistory trial records. However, the beggar's use of the term 'sympathetic magic' is anachronistically anthropological. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Prague Consistory Trials of Written Paper Charms (Breve / Amulets) & Synodal Bans, late 14th c.** (*Primary Period Work / Event*, 1370s–1404 · Prague & Kutná Hora): Pre-Hussite Bohemian church courts repeatedly prosecuted healers and tricksters who charged silver and demanded a client's garment in exchange for a folded paper charm (breve) of garbled words.
  - *Citation:* Ferdinand Tadra (ed.), Acta judiciaria consistorii Pragensis I–IV (1893–98); Polc & Hledíková, Pražské synody a koncily předhusitské doby (2002), banning written slips of nonsense Latin/names worn against sickness or curses. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=56)
- **Old Czech satires (Hradec ms.) (#7123)** (*14th-c. Bohemian Archival Parallel*, c. 1340–1400 · Bohemia / Moravia): Old Czech *Desatero kázanie božie* (Hradec Manuscript, p. 56): townspeople breaking the First Commandment by secretly seeking out wise-women and charm-makers on the edge of town to lift curses. (Archival summary: People break the first commandment by consulting old women for magical charms.)
  - *Citation:* Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 56 [Record #7123]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=56) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1409/60.jpg)
  - *Primary Excerpt (trans.):* "they do not hold God as God, when they seek magic from an old woman."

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
            <h3>Prague Consistory Trials of Written Paper Charms (Breve / Amulets) &amp; Synodal Bans, late 14th c.</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">1370s–1404 · Prague &amp; Kutná Hora</p>
          <p>Pre-Hussite Bohemian church courts repeatedly prosecuted healers and tricksters who charged silver and demanded a client&#x27;s garment in exchange for a folded paper charm (breve) of garbled words.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Ferdinand Tadra (ed.), Acta judiciaria consistorii Pragensis I–IV (1893–98); Polc &amp; Hledíková, Pražské synody a koncily předhusitské doby (2002), banning written slips of nonsense Latin/names worn against sickness or curses.</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=56" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech satires (Hradec ms.) (#7123)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1340–1400 · Bohemia / Moravia</p>
          <p>Old Czech *Desatero kázanie božie* (Hradec Manuscript, p. 56): townspeople breaking the First Commandment by secretly seeking out wise-women and charm-makers on the edge of town to lift curses. (Archival summary: People break the first commandment by consulting old women for magical charms.)</p>
          <blockquote class="source-quote">&ldquo;they do not hold God as God, when they seek magic from an old woman.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 56 [Record #7123].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=56" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1409/60.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Both cast members suffer from severe temporal and epistemic leaks. Ernest Weaver's knowledge about possessing the charm unlocks immediately after the predecessor quest, spoiling this one. Stinky William's freeform card and ungated opinions assume he has already dealt with Ernest and taken his hood before the quest even begins.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Ernest Weaver (`kkut_additive_man_40`) | townsman | burgher (~443g): clothes: Ordinary coat; headwear: Frilled cap, Hemmed hood; weapons: Knight's sword (sword) | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |
| **target** | Stinky William (`kkut_begginMonk_4`) | beggar | clergy (~296g): headwear: Cleric's hood | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (epistemic) at `npc_quest_lines.lie` ([P5.11]): Henry lies to Ernest and hands over the physical charm item WITHOUT ever visiting Stinky William. The game logic will fail if the item is missing, and narratively it makes no sense for him to possess it here.
  - **Option 1:** Move the `lie` branch to the hand-in phase AFTER Henry has visited William and obtained the charm, so he only lies about the price.
  - **Option 2:** Add a branch where Henry can use parchment and charcoal to forge the fake charm himself before returning to Ernest.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_40:the_charm].after_quest` (Ernest Weaver npc_knowledge): Ernest's knowledge about carrying the charm and paying 20 groschen is gated to the predecessor quest (5f8274531a7f). He will speak of this before the current quest even begins.
  - *Proposed Bio Update:* "3fd6ec9c8213"
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_begginMonk_4].card` (Stinky William npc_person.card): William's card states he already took 20 groschen and the hood from Ernest, contradicting the active quest where he is bargaining for them.
  - *Proposed Bio Update:* "You speak in a raspy, dramatic voice, waving your hands as if casting a spell, but drop the act to swear plainly when irritated. You sell fake charms and prayers to gullible townsfolk for silver. You are furious with your son Lorenz for wanting to marry Agnes, a thief's daughter. You despise Gaunt Thomas for blaming you for Lambert's death. When asked what is wrong, you complain about your idiot sons."
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_begginMonk_4->kkut_additive_man_40].text` (Stinky William npc_opinion): William's ungated opinion about Ernest Weaver treats their transaction as an established fact before Henry introduces them.
  - *Proposed Bio Update:* "I don't know any townsman by that name. But if he's frightened of shadows and has silver to spare, I'll happily take his coin."
- **[MINOR] L05** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` ([P1.01] - [P1.03]): Ernest repeats the exact same exposition ('Stinky William at the Leflirska slum... Take my hood and silver') that he delivered at the very end of the predecessor quest.
  - *Proposed Rewrite:* "You have the silver and my hood. Go to the Leflirska slum, past the bathhouse, and find this Stinky William. Bring me the charm, and I'll name the safe roads."
- **[POLISH] L06** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.refuse` ([P1.11]): The phrase 'Sympathetic magic needs a tie to the flesh' is too academic and modern for a 1403 beggar faking a curse removal.
  - *Proposed Rewrite:* "The ward won't work without a tie to the cursed man's flesh. I need a garment he's sweated in, and twenty groschen for my trouble. Not a penny less, lad."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Ernest Weaver"]) --> Offer["Offer (buy)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Stinky William"]
    Target -- "threaten" --> TurnIn["Return to Ernest Weaver"]
    Target -- "pay" --> TurnIn["Return to Ernest Weaver"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Awkward repetitive stitching in the opener; William's dialogue is too scholarly. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same issues as canonical_full. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | William yields the charm but the text forgets whether he still gets the hood, which he requires in his bio. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **MINOR_ISSUES** | Standard functional path. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Henry hands over the charm item immediately at quest start without ever visiting William to get it. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Ernest Weaver | `kkut_additive_man_40` | Kuttenberg | `(3154.2, 667.1, 53.3)` | `#player:SetWorldPos({x=3154.2, y=667.1, z=53.3})` |
| **target** | Stinky William | `kkut_begginMonk_4` | Kuttenberg | `(3224.1, 629.2, 49.0)` | `#player:SetWorldPos({x=3224.1, y=629.2, z=49.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Ernest Weaver):** *"Keep your voice down, lad. My gut still burns like hot coals, and we have business to finish."*
2. **Pick Choice:** `"So, do you want me to fetch this charm from him?"` → **Henry:** *"So, do you want me to fetch this charm from him?"*
3. **Ernest Weaver:** *"Stinky William at the Leflirska slum lifts curses, and witches of his sort always demand twenty groschen and a worn garment. I can't be seen there. Take my hood and silver, bring the charm, and I'll name the safe roads."*
4. **Pick Choice:** `"Why send a stranger to do this?"` → **Henry:** *"Why send a stranger to do this?"*
5. **Ernest Weaver:** *"I'm a respectable townsman in the cloth trade. If the bailiff or my neighbours saw me dealing with a slum beggar, they'd laugh me out of Kuttenberg."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Ernest Weaver:** *"Praise be, lad. Take it and go. You'll find him in the Leflirska slum, past the bathhouse. Don't let anyone see you."*
8. **HUD Objective:** `Buy the charm from William.`
9. **Journal Entry:** *"Ernest Weaver gave me his cloth hood and twenty groschen to buy a magic charm from Stinky William in the Leflirska slum. I just need to hand them over."*
10. **Pick Choice:** `"Ernest Weaver sent me. He says you can lift a curse."` → **Henry:** *"Ernest Weaver sent me. He says you can lift a curse."*
11. **Stinky William:** *"Sympathetic magic needs a tie to the flesh. I require a garment the sufferer has worn, and twenty groschen for my trouble. Not a penny less, lad."*
12. **Pick Choice:** `"Here's twenty groschen and Weaver's hood. Give me the charm."` → **Henry:** *"Here's twenty groschen and Weaver's hood. Give me the charm."*
13. **Stinky William:** *"Good cloth, this. Here is the ward. Tell him to keep it pressed to his belly and never read the words aloud, or the devil will hear him."*
14. **Journal Entry:** *"I have the charm from Stinky William. I should take it back to Ernest Weaver."*
15. **Opening Greeting (Ernest Weaver):** *"My luck is only getting worse by the hour! Have you brought me that holy ward from Stinky William?"*
16. **Pick Choice:** `"Here's the charm. It cost twenty groschen and the hood, just like you said."` → **Henry:** *"Here's the charm. It cost twenty groschen and the hood, just like you said."*
17. **Ernest Weaver:** *"Praise be! Give it here. Just charcoal scribbles, but I suppose that's how holy wards work. As I promised, avoid the Kolin road. Sigismund's men are stopping every cart."*
18. **Journal Entry:** *"I brought Ernest the charm from Stinky William, and he paid me with advice on the safest routes."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"So, do you want me to fetch this charm from him?"` → `"I'll help you."` → `"Ernest Weaver sent me. He says you can lift a cu…"` → `"Here's twenty groschen and Weaver's hood. Give m…"` → `"Here's the charm. It cost twenty groschen and th…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"So, do you want me to fetch this charm from him?"` → `"Why send a stranger to do this?"` → `"I'll help you."` → `"Ernest Weaver sent me. He says you can lift a cu…"` → `"Hand over that scribbled charm for nothing, Will…"` → `"Here's the charm. It cost twenty groschen and th…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"So, do you want me to fetch this charm from him?"` → `"Why send a stranger to do this?"` → `"I'll help you."` → `"Ernest Weaver sent me. He says you can lift a cu…"` → `"Here's twenty groschen and Weaver's hood. Give m…"` → `"Here's the charm. It cost twenty groschen and th…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"So, do you want me to fetch this charm from him?"` → `"Why send a stranger to do this?"` → `"I'll help you."` → `"Here is the charm, but he wanted forty groschen.…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"So, do you want me to fetch this charm from him?"` → `"Why send a stranger to do this?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 3fd6ec9c8213
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 3fd6ec9c8213 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 3fd6ec9c8213 --all-paths
```

