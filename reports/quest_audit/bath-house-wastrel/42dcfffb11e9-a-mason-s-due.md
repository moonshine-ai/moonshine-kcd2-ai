# A Mason's Due (`42dcfffb11e9`) — Score: **71.5 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Dirty Linen* (`bath-house-wastrel`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `7` (`12/20` scripted sequences covered)
- **Follows**: `173c225b46a0` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** A Mason's Due is a well-written, satisfying sequel to Dirty Linen that beautifully handles KCD2's theme of lesser evils and unintended consequences (e.g., beating up the boss might cost the giver his job, but Henry gets paid regardless). The dialogue is punchy, the character voices are grounded, and the death logs are pitch-perfect. However, the quest currently suffers from severe Epistemic Hygiene failures in the freeform NPC bios: both Andreas and Henslin have ungated knowledge, opinions, and persona cards that freely leak the core mystery of the predecessor quest before the player ever begins it. Once these bio leaks and a minor conversational stitching loop are fixed, this is a gold-standard quest.

**Player Experience:** Players will appreciate the direct narrative continuity from the previous quest and the multiple ways to lean on the stubborn bathhouse keeper. The 'fought' resolution is particularly satisfying in a wry, KCD2 way, as Henry and Andreas acknowledge that beating up a man's boss isn't actually a sound strategy for negotiating back-wages. The reward (iron-toed mining boots) feels period-accurate and valuable. However, if players use the freeform chat system with either NPC before finishing the first quest, the entire narrative twist will be spoiled prematurely due to ungated persona instructions.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **20.9** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **71.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Excellent subversion of the 'beat' quest mechanic: if Henry simply beats up Henslin, Andreas realizes he will likely face retaliation at work, but honors the deal anyway. The causal links and economic stakes are highly logical. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | The dialogue paths themselves are clean (Henry uses knowledge earned in the predecessor quest appropriately), but the ungated freeform bios completely shatter the epistemic gating of the overarching two-quest storyline. There is also a minor conversational loop upon failing persuasion. |
| **Voice & Journal Fluency** | **5 / 5** | Voices are distinct, grounded, and earthy. Andreas sounds like a tired, defensive commoner ('The plain fact is...'), Henslin is appropriately gruff, and the giver-dead logs deliver perfect KCD2 gallows humor. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent period texture regarding masons, wages, and bathhouses. The iron-toed boots are a great bespoke reward. Only minor point is the engine routine assigning a mason to 'mining'. |
| **Fun, Stakes & Agency** | **5 / 5** | The stakes are deeply human (pride, providing for family, escaping exploitation). The interaction with Henslin offers multiple believable approaches, and the 'fought' outcome is brilliantly self-aware. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Dirty Linen*) | **`SYMPATHETIC`** | The generated quest perfectly executes the Writer Brief's instruction to split the source story into two parts, moving the boots and the wage dispute to this second scene. Retaining the tension of the husband's secret while allowing the player to resolve the wage dispute fulfills the emotional core of the original design. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately reflects the precarious economic reality of 15th-century Bohemian wage-laborers without guild protection, and treats the bathhouse appropriately as a rowdy, multi-purpose evening establishment. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Kutná Hora Wage-Miners (Havíři) & Bohemian Lazebníci (Bathhouse Guilds), c. 1400** (*Primary Period Work / Event*, Late 14th c. · Kutná Hora): Wage miners (havíři) worked shift-by-shift without guild protection under German mine-shareholders (těžaři/kverci), while urban bathhouses (lázně) served simultaneously as respectable wash-houses, surgical/cupping parlours, and rowdy evening taverns.
  - *Citation:* J. Bílek, Kutnohorské dolování 9 (Czech Museum of Silver); Sociální studia: 'Město a společnost: Kutná Hora v dlouhém 14. století' (Masaryk University). — [Primary Edition](https://journals.muni.cz/socialni_studia/article/download/5542/4640)
- **Visitation 1379–82 (#492)** (*14th-c. Bohemian Archival Parallel*, late 14th–early 15th c. · Hostomice (Hostomicz)): 1379–82 Prague archidiaconal visitation record of a heated bathhouse confrontation nearly coming to blows. (Archival summary: The vicar of Jince and two other priests played dice with a bathhouse keeper in Hostomice. They ended up cursing at each other with the worst words and nearly got into a physical fight.)
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 146 [Record #492]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=146) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/148.jpg)
  - *Primary Excerpt (trans.):* "on the morrow of All Saints lord Gilko, vicar in Jinecz, and two other priests in Hostomicz around Martin played dice with a certain bath-keeper and there, with the said witness present, they rebuked each other with the worst words, wanting to strike each o..."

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
            <h3>Kutná Hora Wage-Miners (Havíři) &amp; Bohemian Lazebníci (Bathhouse Guilds), c. 1400</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">Late 14th c. · Kutná Hora</p>
          <p>Wage miners (havíři) worked shift-by-shift without guild protection under German mine-shareholders (těžaři/kverci), while urban bathhouses (lázně) served simultaneously as respectable wash-houses, surgical/cupping parlours, and rowdy evening taverns.</p>
          <div class="source-cite-foot">
            <span class="source-bib">J. Bílek, Kutnohorské dolování 9 (Czech Museum of Silver); Sociální studia: &#x27;Město a společnost: Kutná Hora v dlouhém 14. století&#x27; (Masaryk University).</span>
            <span class="source-links"><a href="https://journals.muni.cz/socialni_studia/article/download/5542/4640" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#492)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Hostomice (Hostomicz)</p>
          <p>1379–82 Prague archidiaconal visitation record of a heated bathhouse confrontation nearly coming to blows. (Archival summary: The vicar of Jince and two other priests played dice with a bathhouse keeper in Hostomice. They ended up cursing at each other with the worst words and nearly got into a physical fight.)</p>
          <blockquote class="source-quote">&ldquo;on the morrow of All Saints lord Gilko, vicar in Jinecz, and two other priests in Hostomicz around Martin played dice with a certain bath-keeper and there, with the said witness present, they rebuked each other with the worst words, wanting to strike each other.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 146 [Record #492].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=146" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/148.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Massive epistemic leaks in the ungated bios. The system cards and opinions for both Andreas and Henslin freely spoil the twist of the predecessor quest (Andreas sweeping floors at the bathhouse) before the player ever uncovers it.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Andreas Oswald (`kkut_additive_man_51`) | mason | burgher (~391g): clothes: Hunting coat; headwear: Felt cap, Hemmed hood | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |
| **target** | Henslin Binder (`kkut_man_104`) | townsman | armed (~1248g): armour: Noble gambeson; headwear: Pointy cap; weapons: Common longsword (longsword) | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L05** (npc_bio) at `npc_cast[kkut_additive_man_51]` (npc_routine (Andreas Oswald)): Andreas Oswald is supposed to be a mason working at the Italian Court, but his daily routine in the engine is 'mining' at an inn hub. Masons do not use mining animations, and he shouldn't be doing hard labor inside a tavern during the day.
  - **Option 1:** Recast Andreas Oswald to an NPC with a wallbuilding or hammering routine at the Italian Court.
  - **Option 2:** Accept the engine limitation if no better routine exists, but manually overwrite the 'mining' tags to 'loitering' or 'woodwork' so he doesn't swing a pickaxe inside an inn.
- **[MINOR] L06** (epistemic) at `npc_quest_lines.DESIGN_CHOICE` (Path persuade_fail_fallback ([P3.14]-[P3.15])): If Henry fails the 'persuade' check, the dialogue loops back to the root, causing Henry and Henslin to repeat their exact opening lines ('open' and 'refuse') verbatim before Henry can select 'threaten'. This violates the conversational stitching rule against repeating the exact same directions.
  - **Option 1:** Add a 'has_failed' condition to the 'open' node so it disappears after use, and create a secondary root hub for the follow-up skill checks.
  - **Option 2:** Make 'threaten', 'persuade', and 'fought' siblings in the dialogue tree so Henry doesn't have to re-enter the main hub after a failure.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_51].card` (npc_person.card (Andreas Oswald)): Andreas's persona card instructs him to complain about Henslin's unpaid debt for sweeping the bathhouse to anyone who asks 'what is wrong'. This is active before the quest and completely spoils the mystery of the predecessor quest, where he is desperately hiding this exact secret.
  - *Proposed Bio Update:* "You speak slowly and defensively, frequently using the words 'reckon' and 'plain fact'. You are secretly sweeping floors at Henslin's bathhouse to make rent, but are terrified your wife or the mason guild will find out, so you pretend you are just out drinking. If anyone pries into your evenings, you gruffly tell them to mind their own business. Only if they already know your secret do you bitterly complain that Henslin is cheating you out of your sweeping wages."
- **[MAJOR] L02** (epistemic) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_man_104:andreas_sweeping].after_quest` (npc_knowledge[kkut_man_104:andreas_sweeping]): Henslin Binder's knowledge about Andreas sweeping floors is UNGATED, meaning Henry can ask him about it and learn the twist of the predecessor quest before actually investigating Andreas.
  - *Proposed Bio Update:* "173c225b46a0"
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_man_104].card` (npc_person.card (Henslin Binder)): Henslin's persona card tells him to complain that Andreas wants three groschen for sweeping whenever someone asks what is wrong. This will cause Henslin to leak Andreas's secret to Henry in freeform chat before the predecessor quest is solved.
  - *Proposed Bio Update:* "You bark rather than speak, pointing with a thick finger and calling men fools and whoresons. You demand order in your bathhouse and despise your workers. If a stranger asks what is wrong, you complain about the drunken miners smashing your tubs. Only if someone specifically asks about Andreas Oswald do you complain that the proud mason expects three groschen just for unskilled sweeping."
- **[MAJOR] L04** (epistemic) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_man_104->kkut_additive_man_51].text` (npc_opinion[kkut_man_104->kkut_additive_man_51]): Henslin's opinion of Andreas explicitly mentions that Andreas 'sweeps my floors for a pittance'. Since opinions are ungated and available before the quest, this spoils the predecessor quest's mystery.
  - *Proposed Bio Update:* "He's a proud, stubborn mason who hangs around the bathhouse in the evenings. He acts like he's better than everyone else, but I know a desperate man when I see one."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Andreas Oswald"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Henslin Binder"]
    Target -- "persuade" --> TurnIn["Return to Andreas Oswald"]
    Target -- "threaten" --> TurnIn["Return to Andreas Oswald"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean exposition and logical resolution. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Henry correctly leverages knowledge (the drunken miners) that he learned during the predecessor quest. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Dialogue loops back to the root after a failed persuade, forcing Henry to repeat his exact opening greeting ('Andreas Oswald sent me...') and Henslin his exact refusal. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Clean intimidation path. |
| `beat_fought` | Beat Target in Fistfight (`fought`) | `fought` | — | **PASS** | Excellent handling of the physical violence outcome, acknowledging the real-world consequence that the boss will likely take it out on the employee. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Andreas's horrified reaction to Henry committing murder over back-wages is perfect. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Simple and effective. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Andreas Oswald | `kkut_additive_man_51` | Kuttenberg | `(3024.0, 687.0, 0.0)` | `#player:SetWorldPos({x=3024.0, y=687.0, z=0.0})` |
| **target** | Henslin Binder | `kkut_man_104` | Kuttenberg | `(2943.9, 760.4, 58.6)` | `#player:SetWorldPos({x=2943.9, y=760.4, z=58.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Andreas Oswald):** *"Henry! Come here a moment, I need a word."*
2. **Pick Choice:** `"You look like you're still nursing that black eye. What's wrong?"` → **Henry:** *"You look like you're still nursing that black eye. What's wrong?"*
3. **Andreas Oswald:** *"That skinflint Henslin at the Hradecka bathhouse owes me for sweeping his floors. He paid me a pittance because I kept the work secret. Go make him pay what's owed. I'll give you my wife's grandfather's iron-toed mining boots for your trouble."*
4. **Pick Choice:** `"Why did he pay you short in the first place?"` → **Henry:** *"Why did he pay you short in the first place?"*
5. **Andreas Oswald:** *"The plain fact is he knew I was desperate. He saw I was hiding the work from my wife and the guild, and squeezed me for it."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Andreas Oswald:** *"I reckon that's a weight off my mind. You'll find his bathhouse on the edge of town, right by the Hradecka smithy. Just walk a fair stretch to the east from this tavern."*
8. **HUD Objective:** `Get Henslin to pay the back wages.`
9. **Journal Entry:** *"Andreas Oswald asked me to pay a visit to Henslin Binder at his bathhouse in Hradecka. Henslin has been paying the mason a pittance for his evening work, and Andreas wants his rightful wages."*
10. **Pick Choice:** `"Andreas Oswald sent me. He says you've been shorting his wages for sweeping, and he wants his rightful pay."` → **Henry:** *"Andreas Oswald sent me. He says you've been shorting his wages for sweeping, and he wants his rightful pay."*
11. **Henslin Binder:** *"That clumsy fool breaks more brooms than he uses! He gets a fair wage for the little he does, and I won't give him a penny more."*
12. **Pick Choice:** `"If Andreas quits, who will throw out the drunken miners? They'll smash your tubs to splinters and cost you twice as much."` → **Henry:** *"If Andreas quits, who will throw out the drunken miners? They'll smash your tubs to splinters and cost you twice as much."*
13. **Henslin Binder:** *"Sakra. Fine, tell the whoreson he'll get his coin. I'm not dealing with the drunks myself."*
14. **Opening Greeting (Andreas Oswald):** *"God's nails, tell me you've settled my score with Henslin Binder at the bathhouse."*
15. **Pick Choice:** `"Henslin agreed to pay you what you're owed."` → **Henry:** *"Henslin agreed to pay you what you're owed."*
16. **Andreas Oswald:** *"Lord above, I didn't think you'd actually manage it! He's a stubborn old mule. Here, take the boots, just like I promised."*
17. **Journal Entry:** *"I reasoned with Henslin, pointing out that his tubs would be smashed by drunken miners if Andreas stopped coming, and he agreed to pay him."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're still nursing that black ey…"` → `"I'll help you."` → `"Andreas Oswald sent me. He says you've been shor…"` → `"If Andreas quits, who will throw out the drunken…"` → `"Henslin agreed to pay you what you're owed."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're still nursing that black ey…"` → `"Why did he pay you short in the first place?"` → `"I'll help you."` → `"Andreas Oswald sent me. He says you've been shor…"` → `"If Andreas quits, who will throw out the drunken…"` → `"Andreas Oswald sent me. He says you've been shor…"` → `"You'll pay him what you owe, or I'll drag you ou…"` → `"Henslin agreed to pay you what you're owed."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're still nursing that black ey…"` → `"Why did he pay you short in the first place?"` → `"I'll help you."` → `"Andreas Oswald sent me. He says you've been shor…"` → `"You'll pay him what you owe, or I'll drag you ou…"` → `"Henslin agreed to pay you what you're owed."`
- **`beat_fought`** (Beat Target in Fistfight (`fought`)): `"You look like you're still nursing that black ey…"` → `"Why did he pay you short in the first place?"` → `"I'll help you."` → `"I knocked Henslin down. He won't cheat you again…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're still nursing that black ey…"` → `"I'll help you."` → `"Henslin Binder is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're still nursing that black ey…"` → `"Why did he pay you short in the first place?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 42dcfffb11e9
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 42dcfffb11e9 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 42dcfffb11e9 --all-paths
```

