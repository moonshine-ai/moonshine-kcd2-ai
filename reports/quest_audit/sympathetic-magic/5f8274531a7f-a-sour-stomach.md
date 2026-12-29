# A Sour Stomach (`5f8274531a7f`) — Score: **66.3 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Sour Stomach* (`sympathetic-magic`) | **Kind**: `ambush` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `6` (`13/19` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A solid, highly engaging adaptation of the historical paper-charm trials with a well-executed ambush twist. The dialogue is wry, grounded, and fits the KCD2 voice perfectly. However, the quest suffers from severe epistemic hygiene issues in the NPC bios (where the target leaks the entire ambush twist before the quest even starts) and a mechanical configuration error that incorrectly disarms the quest giver instead of the ambushers.

**Player Experience:** The player meets a terrified townsman rubbing his sour stomach, is sent to a tavern, and walks into a classic midnight graveyard trap. Surviving the ambush and confronting the cowardly hired hand is highly satisfying, and the transition into a chained follow-up quest is handled seamlessly.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.3** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **66.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Plot works well, but there is a mechanical mismatch (disarming the giver instead of ambushers) and a minor journal mismatch regarding written vs spoken directions. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Severe pre-quest bio leaks spoil the twist entirely, and Ernest magically knows the beggar's exact price and garment requirement prior to the follow-up quest. |
| **Voice & Journal Fluency** | **5 / 5** | Excellent, dry KCD2 voice. Roger's panic and Ernest's disgust at magic coming 'from the dirt' fit their classes and states perfectly. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Superstition is played perfectly straight but handled mundanely; excellent landmark directions and period details. |
| **Fun, Stakes & Agency** | **5 / 5** | Great midnight graveyard ambush hook followed up by a fun confrontation with the cowardly mastermind. Stakes are clear and specific. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Sour Stomach*) | **`SYMPATHETIC`** | Effectively compresses the source story by turning the ambush into the climax of this first quest, and having the giver organically supply the silver and garment required for the chained follow-up quest in the final node. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Perfectly captures the reality of 14th-century Bohemian townsfolk secretly buying 'breves' (paper charms with holy wards) from marginal figures, mirroring the Prague Consistory prosecutions and Hradec satires. |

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

Roger's bio card describes him in a post-ambush state of terror before the quest even begins, and his freeform knowledge topics completely spoil the quest's twist and resolution.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Ernest Weaver (`kkut_additive_man_40`) | townsman | burgher (~443g): clothes: Ordinary coat; headwear: Frilled cap, Hemmed hood; weapons: Knight's sword (sword) | **`UPDATE_BIO`** | Ernest's 'finding_a_wizard' topic is ungated, and his 'the_charm' topic premature assumes he has the item from the follow-up quest. |
| **target** | Roger (`kkut_man_253`) | varlet *(routine: woodcutter)* | labourer (~91g): clothes: Short tunic; headwear: Coif, Old straw hat; weapons: Carpenter's axe (axe) | **`UPDATE_BIO`** | Roger's persona card assumes the ambush has already occurred, and his 'the_true_way' knowledge topic completely spoils the ambush twist before the quest starts. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L04** (narrative_sense) at `npc_quest_lines.custom_mechanics` (custom_mechanics): The custom mechanics include `strip_weapons_giver='1'`, which incorrectly removes weapons from Ernest (the quest giver) instead of the ambushers at the graveyard as intended by the source story ('three men will try to beat you up, unarmed').
  - **Option 1:** Change to `strip_weapons_ambushers='1'` or equivalent to ensure the graveyard attackers fight unarmed.
  - **Option 2:** Remove the weapon stripping entirely and let the ambushers fight armed, adjusting the combat difficulty.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[BLOCKER] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_man_253:the_true_way].after_quest` (npc_knowledge[kkut_man_253:the_true_way]): Roger's knowledge topic explicitly describes Henry returning unhurt from the ambush and Roger blurting out the beggar's name, but it is UNGATED, meaning the player can hear the entire quest resolution before even starting it.
  - *Proposed Bio Update:* "5f8274531a7f"
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_man_253].card` (npc_person[kkut_man_253].card): Roger's freeform persona card describes him in a post-ambush state of terror ('thought sending a stranger... but the man came back walking') as his default persona, which breaks immersion when Henry first approaches him.
  - *Proposed Bio Update:* "You shift your weight constantly and avoid looking strangers in the eye, dropping tavern oaths into every sentence. You are desperate for coin to replace the pennies you stole from Master Andrew's tally. If a stranger asks about a magician, you see an opportunity and smoothly direct them to St James's graveyard at midnight, secretly hoping Jacob and his footpads will rob them so you get a cut."
- **[MAJOR] L03** (epistemic) `[fix:QUEST_TEXT]` at `3fd6ec9c8213:npc_quest_text.offer` ([P1.21] / [P2.19]): Ernest magically knows that Stinky William charges exactly twenty groschen and a worn garment immediately after hearing his name for the first time, despite being too afraid to investigate him prior.
  - *Proposed Rewrite:* "Stinky William, a beggar in the slum? I've heard of his sort, they always demand silver and a worn garment. I can't be seen there. Take my hood and twenty groschen, bring the charm, and I'll name the safe roads."
- **[MAJOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_40:finding_a_wizard].after_quest` (npc_knowledge[kkut_additive_man_40:finding_a_wizard]): Ernest's knowledge topic explicitly states he 'sent someone to follow his lead' (referring to Henry), but it is UNGATED, meaning he will say this to Henry before the quest is even offered.
  - *Proposed Bio Update:* "5f8274531a7f"
- **[MINOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_40:the_charm].after_quest` (npc_knowledge[kkut_additive_man_40:the_charm]): Ernest talks about having the parchment charm and paying his best cloth hood for it, gated by completing THIS quest `5f8274531a7f (any)`. But the charm is retrieved in the FOLLOW-UP quest `3fd6ec9c8213`. If Henry abandons this first quest, Ernest will still claim to possess the charm.
  - *Proposed Bio Update:* "3fd6ec9c8213"
- **[MINOR] L07** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_directed` ([P1.12] / [P2.10]): The journal states Roger 'wrote out directions', but in the dialogue he simply speaks them aloud. This is a narrative mismatch.
  - *Proposed Rewrite:* "I found Roger at the tavern and he gave me directions to the magician. He says the man only meets at midnight by St James's graveyard."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Ernest Weaver"]) --> Offer["Offer (ambush)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Roger"]
    Target -- "talk" --> TurnIn["Return to Ernest Weaver"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Journal says 'wrote out directions', and Ernest mysteriously knows the exact price to give Henry directly after learning the name. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same issues as canonical_full. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Clean execution. The desperate payment for a dead end is plausible. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Excellent mercenary refusal path. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Standard contingency handling. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean abandonment path. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Ernest Weaver | `kkut_additive_man_40` | Kuttenberg | `(3154.2, 667.1, 53.3)` | `#player:SetWorldPos({x=3154.2, y=667.1, z=53.3})` |
| **target** | Roger | `kkut_man_253` | Kuttenberg | `(3174.0, 362.0, 0.0)` | `#player:SetWorldPos({x=3174.0, y=362.0, z=0.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Ernest Weaver):** *"Ugh, my stomach... Every day it burns worse! Are you looking for work, lad?"*
2. **Pick Choice:** `"You look like you're in pain. Can I help?"` → **Henry:** *"You look like you're in pain. Can I help?"*
3. **Ernest Weaver:** *"My purse vanished, my roof leaks, and my stomach burns! A rival cursed me. Roger at the Hole in the Wall knows a magician. I can't risk my station there, but get the name and I'll pay you."*
4. **Pick Choice:** `"Who do you think cursed you?"` → **Henry:** *"Who do you think cursed you?"*
5. **Ernest Weaver:** *"Another cloth merchant, surely. They want my stall at the market and aren't afraid to use the devil's work to get it."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Ernest Weaver:** *"Praise be. The Hole in the Wall is down in Dira, just a short walk south-east from this market. Find him there, but keep my name quiet!"*
8. **HUD Objective:** `Ask Roger at the Hole in the Wall.`
9. **Journal Entry:** *"Ernest Weaver believes a rival cursed his stomach. Too proud for the Hole in the Wall, he sent me to ask a hired hand named Roger who supposedly knows a magician."*
10. **Pick Choice:** `"A townsman sent me. He says you know a magician who can lift a curse."` → **Henry:** *"A townsman sent me. He says you know a magician who can lift a curse."*
11. **Roger:** *"Ay, another poor cursed bastard! I know just the man he needs, but it's a secret, see? Go to St James's graveyard at midnight. Wait by the old charnel house, and the magician will find you."*
12. **Journal Entry:** *"I found Roger at the tavern and he wrote out directions to the magician. He says the man only meets at midnight by St James's graveyard."*
13. **World Action:** Go to the graveyard by St James's, at midnight and defeat the ambushers (kkut_additive_man_146 kkut_additive_man_147 kkut_additive_man_148).
14. **Journal Entry:** *"Roger's directions were a trap, as there was no magician at the graveyard, only three men waiting to rob me."*
15. **Pick Choice:** `"Your three friends at the graveyard weren't very magical. Now give me the real name."` → **Henry:** *"Your three friends at the graveyard weren't very magical. Now give me the real name."*
16. **Roger:** *"Bloody hell! Look, I'm sorry, I owe my master coin! The real man is Stinky William, a beggar in the Leflirska slum!"*
17. **Journal Entry:** *"When I returned to the tavern, a terrified Roger confessed he set me up for silver. He swore the real magician is a beggar named Stinky William at the Leflirska slum."*
18. **Opening Greeting (Ernest Weaver):** *"Sakra, tell me you have spoken to Roger at the tavern. I can't suffer this foul curse on my stomach for another day."*
19. **Pick Choice:** `"Roger says it's a beggar named Stinky William at the Leflirska slum."` → **Henry:** *"Roger says it's a beggar named Stinky William at the Leflirska slum."*
20. **Ernest Weaver:** *"Stinky William, a beggar in the slum? Christ almighty, I suppose magic comes from the dirt. Here is your coin, lad, and keep quiet about this."*
21. **Ernest Weaver:** *"Stinky William at the Leflirska slum lifts curses, and witches of his sort always demand twenty groschen and a worn garment. I can't be seen there. Take my hood and silver, bring the charm, and I'll name the safe roads."*
22. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
23. **Ernest Weaver:** *"Praise be, lad. Take it and go. You'll find him in the Leflirska slum, past the bathhouse. Don't let anyone see you."*
24. **Journal Entry:** *"I told Ernest to look for Stinky William at the slum. He paid me for the name, though he didn't like dealing with a beggar."*
25. **HUD Objective:** `[Chained Follow-Up Quest `3fd6ec9c8213` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're in pain. Can I help?"` → `"I'll help you."` → `"A townsman sent me. He says you know a magician …"` → `"Your three friends at the graveyard weren't very…"` → `"Roger says it's a beggar named Stinky William at…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like you're in pain. Can I help?"` → `"Who do you think cursed you?"` → `"I'll help you."` → `"Roger said the magician fled Kuttenberg a week a…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like you're in pain. Can I help?"` → `"Who do you think cursed you?"` → `"I'll help you."` → `"A townsman sent me. He says you know a magician …"` → `"Your three friends at the graveyard weren't very…"` → `"I found out who the magician is, but I'm keeping…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're in pain. Can I help?"` → `"I'll help you."` → `"I can't help you. Roger is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're in pain. Can I help?"` → `"Who do you think cursed you?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 5f8274531a7f
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5f8274531a7f --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5f8274531a7f --all-paths
```

