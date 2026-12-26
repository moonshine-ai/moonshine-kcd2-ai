# A Fool and His Money (`3fd6ec9c8213`) — Score: **44.8 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Sour Stomach* (`sympathetic-magic`) | **Kind**: `buy` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `5` (`10/14` scripted sequences covered)
- **Follows**: `5f8274531a7f` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest effectively adapts the historical reality of 14th-century written paper charms and serves as a solid continuation of its predecessor scene. However, a severe structural flaw in the `giver_lied` branch allows the player to claim they have the charm and complete the quest without ever visiting the target, breaking the narrative logic. Furthermore, a glaring 19th-century anachronism ('Sympathetic magic') breaks immersion, and Henry unnecessarily reveals his client's name despite instructions to keep the transaction anonymous.

**Player Experience:** Players on the canonical path will enjoy a flavorful, period-authentic exchange with a slum charlatan and will appreciate the useful, hyper-local advice given as a reward. However, players who select the unguarded lie option before visiting the target will experience a confusing and broken sequence where Henry hands over an item he does not possess. Fixing this branch logic, polishing the scene transitions, and replacing the modern academic terminology will elevate this quest to KCD2 standards.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **18.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **44.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The narrative completely breaks if the player chooses the `lie` option, allowing them to finish the quest without ever doing the core errand or actually acquiring the required item. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | The `giver_lied` path causes a severe epistemic leak. Additionally, Henry inexplicably drops Ernest Weaver's full name to the beggar, directly contradicting his client's explicit desire for anonymity established in the prior scene. |
| **Voice & Journal Fluency** | **3 / 5** | Voice is generally good, but suffers from an empty walk-up greeting, a generic opener, and the use of the 19th-century academic term 'Sympathetic magic'. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Strong adherence to 1403 Bohemia's superstitious landscape and a delightfully grounded reward (advice on road tolls/patrols). Only the anachronistic phrasing holds it back. |
| **Fun, Stakes & Agency** | **3 / 5** | The premise is solid and the reward feels earned, but the broken alternate path and slightly repetitive dialogue stitching weaken the overall engagement. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Sour Stomach*) | **`SYMPATHETIC`** | The quest successfully adapts the core dynamic of buying a charm from a charlatan. While the graveyard ambush from the source text was skipped/compressed in the predecessor scene, dividing the story into a clean setup-and-execution chain is a sympathetic editorial choice. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The charcoal-scribbled ward fits perfectly with the primary source records of pre-Hussite Prague synodal bans against healers selling folded paper charms (breve) of nonsense writing in exchange for silver and garments. |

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

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (epistemic) at `npc_quest_lines.lie` (npc_quest_lines.lie): The `lie` branch is accessible without Henry ever visiting Stinky William or acquiring the charm, leading to Henry handing over an item he does not have and skipping the entire errand.
  - **Option 1:** Gate the `lie` option behind an `<Objective state="Completed" />` or an inventory check for the charm, ensuring Henry actually met William first.
  - **Option 2:** Remove the `lie` branch entirely if the quest engine cannot support gating hand-in options based on target visitation.

### B. Auto-Fixable by Model Pass (`8` issues)

- **[MAJOR] L02** (bible_period) at `npc_quest_lines.refuse` (npc_quest_lines.refuse): Stinky William uses the term 'Sympathetic magic', which is a 19th-century anthropological term coined by James Frazer, severely breaking period immersion.
  - *Proposed Rewrite:* "For the magic to work, I need a tie to his flesh. I require a garment the sufferer has worn, and twenty groschen for my trouble. Not a penny less, lad."
- **[MINOR] L03** (epistemic) at `npc_quest_lines.open` (npc_quest_lines.open): Henry blurts out Ernest Weaver's full name to the beggar, contradicting Ernest's explicit instructions in the predecessor scene to keep his identity a secret.
  - *Proposed Rewrite:* "A townsman sent me. He says you can lift a curse."
- **[MINOR] L04** (epistemic) at `npc_quest_lines.pay` (npc_quest_lines.pay): Henry again uses Weaver's name in the transaction, compromising the client's anonymity.
  - *Proposed Rewrite:* "Here's the twenty groschen and his hood. Give me the charm."
- **[MINOR] L05** (narrative_sense) at `npc_quest_text.log_giver_dead` (npc_quest_text.log_giver_dead): The log claims Ernest saved the cost of the charm by dying, but Ernest already gave Henry the twenty groschen and his hood upfront.
  - *Proposed Rewrite:* "Ernest Weaver died with his sour stomach uncured. At least I can keep his hood and the twenty groschen."
- **[MINOR] L06** (narrative_sense) at `npc_quest_lines.abandon` (npc_quest_lines.abandon): Henry abandons the quest without acknowledging the hood and silver he was given, which he mechanically keeps.
  - *Proposed Rewrite:* "I won't be helping you with this after all."
- **[MINOR] L07** (narrative_sense) at `npc_quest_lines.give_up_reply` (npc_quest_lines.give_up_reply): Ernest's response to Henry abandoning the quest is too mild and ignores that Henry is walking away with his hood and twenty groschen.
  - *Proposed Rewrite:* "You ungrateful bastard! I suppose I'll never see my hood or my silver again. Get out of my sight!"
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence is completely empty, leaving the giver silent before opening the dialogue menu.
  - *Proposed Rewrite:* "Over here, lad! Shh, keep your voice down. The burning in my belly is worse than ever!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback opener ('Is there anything I can help you with?') rather than acknowledging the ongoing storyline from the predecessor scene.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "I'm ready to find that magician for you."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Ernest Weaver"]) --> Offer["Offer (buy)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Stinky William"]
    Target -- "pay" --> TurnIn["Return to Ernest Weaver"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Good flow, but Henry reveals the giver's name unnecessarily, and Stinky William uses modern anthropological terminology. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same issues as canonical_full. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 20 groschen | **MINOR_ISSUES** | Functions correctly mechanically, but shares the same dialogue terminology issues. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Allows the player to skip the errand entirely, lying about the charm's price and handing it in without ever possessing the item. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Henry walks away with the upfront hood and silver, but the dialogue fails to acknowledge this theft appropriately. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Ernest Weaver | `kkut_additive_man_40` | Kuttenberg | `(3154.2, 667.1, 53.3)` | `#player:SetWorldPos({x=3154.2, y=667.1, z=53.3})` |
| **target** | Stinky William | `kkut_begginMonk_4` | Kuttenberg | `(3224.1, 629.2, 49.0)` | `#player:SetWorldPos({x=3224.1, y=629.2, z=49.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Ernest Weaver:** *"Roger claims Stinky William at the Leflirska slum can lift it, and that his kind always demand twenty groschen and a worn garment. I can't be seen with slum filth. Take my hood and the silver. Bring the charm, and I'll name the safe roads."*
3. **Pick Choice:** `"Why send a stranger to do this?"` → **Henry:** *"Why send a stranger to do this?"*
4. **Ernest Weaver:** *"I'm a respectable townsman in the cloth trade. If the bailiff or my neighbours saw me dealing with a slum beggar, they'd laugh me out of Kuttenberg."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Ernest Weaver:** *"Praise be, lad. Take it and go. You'll find him in the Leflirska slum, past the bathhouse. Don't let anyone see you."*
7. **HUD Objective:** `Buy the charm from William.`
8. **Journal Entry:** *"Ernest Weaver gave me his cloth hood and twenty groschen to buy a magic charm from Stinky William in the Leflirska slum. I just need to hand them over."*
9. **Pick Choice:** `"Ernest Weaver sent me. He says you can lift a curse."` → **Henry:** *"Ernest Weaver sent me. He says you can lift a curse."*
10. **Stinky William:** *"Sympathetic magic needs a tie to the flesh. I require a garment the sufferer has worn, and twenty groschen for my trouble. Not a penny less, lad."*
11. **Pick Choice:** `"Here's twenty groschen and Weaver's hood. Give me the charm."` → **Henry:** *"Here's twenty groschen and Weaver's hood. Give me the charm."*
12. **Stinky William:** *"Good cloth, this. Here is the ward. Tell him to keep it pressed to his belly and never read the words aloud, or the devil will hear him."*
13. **Journal Entry:** *"I have the charm from Stinky William. I should take it back to Ernest Weaver."*
14. **Opening Greeting (Ernest Weaver):** *"My luck is only getting worse by the hour! Have you brought me that holy ward from Stinky William?"*
15. **Pick Choice:** `"Here's the charm. It cost twenty groschen and the hood, just like you said."` → **Henry:** *"Here's the charm. It cost twenty groschen and the hood, just like you said."*
16. **Ernest Weaver:** *"Praise be! Give it here. Just charcoal scribbles, but I suppose that's how holy wards work. As I promised, avoid the Kolin road. Sigismund's men are stopping every cart."*
17. **Journal Entry:** *"I brought Ernest the charm from Stinky William, and he paid me with advice on the safest routes."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Ernest Weaver sent me. He says you can lift a cu…"` → `"Here's twenty groschen and Weaver's hood. Give m…"` → `"Here's the charm. It cost twenty groschen and th…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 20 groschen)*: `"Is there anything I can help you with?"` → `"Why send a stranger to do this?"` → `"I'll help you."` → `"Ernest Weaver sent me. He says you can lift a cu…"` → `"Here's twenty groschen and Weaver's hood. Give m…"` → `"Here's the charm. It cost twenty groschen and th…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why send a stranger to do this?"` → `"I'll help you."` → `"Here is the charm, but he wanted forty groschen.…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why send a stranger to do this?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 3fd6ec9c8213
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 3fd6ec9c8213 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 3fd6ec9c8213 --all-paths
```

