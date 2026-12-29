# Fox for Mutton (`5b3ad4bccce6`) — Score: **74.8 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fox for Mutton* (`fox-for-mutton`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`18/32` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** Fox for Mutton is a highly authentic, grounded quest built directly on a 1375 consistory record of a man terrified he was fed fox meat. The dialogue, class voices, and branching are generally excellent. However, a major mismatch exists between the writer's brief/NPC bios (which specify a fox-fur hat bribe) and the dialogue text (which promises 'free meat for a month' and an immediate unrewarded item). Additionally, there is a truncated bio card for the guildmaster that causes runtime soft errors, and minor epistemic gaps on the persuasion path.

**Player Experience:** Players will enjoy the disgusting realization of what they've been eating and the confrontation with the unrepentant butcher. The branching allows for bribery, threats, or paying for the truth, and chaining into the guildmaster reporting creates a nice micro-arc for the town's politics. The experience is slightly marred if the player accepts the butcher's bribe and expects to receive physical inventory, only to get nothing mechanically.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **20.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.7** | 20.0 |
| **Overall Quality Score** | **74.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong core logic and causality. Henry's choices lead to distinct conclusions. Deducted one point because Henry's journal fails to explicitly acknowledge the double-cross if he takes the butcher's bribe but then reports the truth to the guild anyway. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Generally clean. The lie path relies perfectly on information Heinz provided earlier. However, the persuade-success path has Emmeram confessing to 'what Nicholas trapped' without saying 'fox', yet Henry instantly reports it as 'fox and wolf'. |
| **Voice & Journal Fluency** | **5 / 5** | Superb character voices. Emmeram's aggressive defensive posturing, Heinz's cowardly panic ('Jesus Christ, my stomach'), and Henslin's weary formality all ring completely true to KCD2's social strata. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Rich in period flavor and historically grounded excuses (Hungarians eating the king's deer). Deducted one point for the dialogue violating the 'no broken recurring shop mechanic' rule by promising a month of free meat. |
| **Fun, Stakes & Agency** | **5 / 5** | High-stakes local drama based on a visceral, funny premise. The option to threaten the butcher, pay him off, or take his bribe provides excellent roleplay agency. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Fox for Mutton*) | **`SYMPATHETIC`** | The quest brilliantly adapts the 1375 consistory record (Drslaus warning Jaroslav about fox/wolf meat) into a vivid tavern-stew panic. The choice to escalate the matter to the guildmaster perfectly aligns with the real-world 1379 visitation records involving cheating butchers. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | References to 'Hungarian soldiers stripping the woods of deer', 'Lent quarter-dues', and 'Saint Lawrence' (patron of cooks/butchers) are perfectly anchored in 1403 Kuttenberg. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): three talkable souls in one tavern circle and no item; a `travel` to the hunter and butcher with a tell / lie return. The free sausage is dialogue plus a small buff or groschen sum. The stew is never shown, which is what the butcher is counting on.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Consistory acts 1373–1379 (#2749)** (*Direct Bohemian Archival Record*, 1375 · Bohemia / Moravia): Drslaus warns a client named Jaroslav to beware because he is going to be fed meat from foxes and wolves.
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 114 [Record #2749]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1102?lpage=114) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1102/130.jpg)
  - *Primary Excerpt (trans.):* "Also he said to one client named Jaroslav, beware, because fox and wolf meats are to be given to you to eat."
- **Visitation 1379–82 (#544)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Nový Knín (Knyn)): The priest Bartholomew, supported by a town councillor, reports that the butcher Maczko sells skins and fat on credit at vastly inflated prices in nearby towns, impoverishing his buyers.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 159 [Record #544]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=159) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/161.jpg)
  - *Primary Excerpt (trans.):* "Maczko the butcher gives skins and fat on terms, having collected many skins and fat and tallow, which in ready money would scarcely be worth thirty threescores, he gives for 80 and sells in Usk, in Hostomicz and in Przibram, and the buyers buying from the..."
- **Old Czech Satires on Craftsmen and Councillors (Hradec Manuscript, c. 1360s–70s)** (*Primary Period Work / Event*, 1360s–1370s · Kingdom of Bohemia): Vernacular Old Czech town satire skewering urban butchers and tradesmen who pass off inferior meat and short-measure customers.
  - *Citation:* Staročeské satiry Hradeckého rukopisu a Smilovy školy, ed. Josef Hrabák (Prague, 1962), 'O řemeslnících' (cheating butchers, bakers, and cobblers). — [Primary Edition](https://www.rbmonline.cz/portal/book/1409)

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
            <h3>Consistory acts 1373–1379 (#2749)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1375 · Bohemia / Moravia</p>
          <p>Drslaus warns a client named Jaroslav to beware because he is going to be fed meat from foxes and wolves.</p>
          <blockquote class="source-quote">&ldquo;Also he said to one client named Jaroslav, beware, because fox and wolf meats are to be given to you to eat.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část I (1373-1379) (1893), p. 114 [Record #2749].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1102?lpage=114" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1102/130.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Visitation 1379–82 (#544)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Nový Knín (Knyn)</p>
          <p>The priest Bartholomew, supported by a town councillor, reports that the butcher Maczko sells skins and fat on credit at vastly inflated prices in nearby towns, impoverishing his buyers.</p>
          <blockquote class="source-quote">&ldquo;Maczko the butcher gives skins and fat on terms, having collected many skins and fat and tallow, which in ready money would scarcely be worth thirty threescores, he gives for 80 and sells in Usk, in Hostomicz and in Przibram, and the buyers buying from the same are impoverished.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 159 [Record #544].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=159" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/161.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech Satires on Craftsmen and Councillors (Hradec Manuscript, c. 1360s–70s)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">1360s–1370s · Kingdom of Bohemia</p>
          <p>Vernacular Old Czech town satire skewering urban butchers and tradesmen who pass off inferior meat and short-measure customers.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Staročeské satiry Hradeckého rukopisu a Smilovy školy, ed. Josef Hrabák (Prague, 1962), &#x27;O řemeslnících&#x27; (cheating butchers, bakers, and cobblers).</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Most cast bios are tightly aligned with their daily routines and quest roles, but Henslin Kohl's runtime card is heavily truncated. Emmeram's bio mentions the 'fox-fur hat' bribe, which the dialogue contradicts.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Heinz (`kkut_additive_man_10`) | varlet *(routine: town hall porter)* | labourer (~91g): clothes: Short tunic; headwear: Coif, Old straw hat; weapons: Homemade hunting sword (sword) | **`PASS`** | Terrified, nervous town hall porter. Ungated knowledge of Nicholas is perfectly aligned with his pre-quest state. |
| **target** | Butcher Emmeram (`kkut_jimram`) | butcher | villager_or_trade (~505g): clothes: Gallant coat, Short tunic; headwear: Pointy cap; weapons: Shell hunting sword (hunting_sword) | **`PASS`** | Bio mentions the fox-fur hat which the dialogue writer replaced, but the bio itself is sound. Routine and clothing match his belligerent butcher persona. |
| **onward** | Henslin Kohl (`kkut_extras_man_43`) | townsman | burgher (~664g): clothes: Merchant's coat; bareheaded; weapons: Homemade hunting sword (sword) | **`UPDATE_BIO`** | His `card` is truncated mid-sentence, causing a soft error, and fails to name Heinz. Needs an immediate text fix. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (reward_world) at `npc_quest_lines.npc_quest_lines` (npc_quest_lines.gift_take_reply): Emmeram promises 'honest beef and bacon... free every day for a month' and says 'Take today's cut right now', but the quest has no items or groschen defined for this reward. This promises a broken recurring shop mechanic and ignores the brief/bio's 'fox-fur hat' McGuffin.
  - **Option 1:** Add a custom 'fox-fur hat' to the quest's `reward_class` and rewrite Emmeram's bribe dialogue to match his bio.
  - **Option 2:** Change Emmeram's offer to a one-time groschen bribe and add `reward_groschen` to the `persuade_yes` branch.
  - **Option 3:** Rewrite the dialogue so Emmeram merely offers a vague promise of future favor, avoiding any immediate item handout.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] B01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_extras_man_43].card` (npc_person[kkut_extras_man_43].card): Henslin Kohl (`onward`, `kkut_extras_man_43`) has non-soft `npc_person.issues` (`card does not name Heinz (soft (soft; mended by quest_audit); mended by quest_audit) (soft; mended by quest_audit)`), causing `PersonaDb::written_is_sound` in `moonshine_app` to withhold their freeform persona `card` at runtime. — Henslin Kohl's freeform `card` is truncated mid-sentence ('You are deeply conc'), causing a soft error and preventing the LLM from loading his persona properly at runtime. It also fails to mention Heinz.
  - *Current:* "You speak slowly and deliberately, weighing your words with your hands. You clear your throat often. You are deeply concerned that Butcher Emmeram has not paid his guild dues, and you refuse to believe he gave the silver to your son. Your house is rotting from the roof down because your landlord Otto fled to Prague, leaving it to ruin. If someone asks what troubles you, you complain about Otto and the holes in your ceiling. You barely notice Heinz the town hall porter, considering him a nervous weakling."
  - *Proposed Bio Update:* "You speak slowly and deliberately, weighing your words with your hands. You clear your throat often. You are deeply concerned that Butcher Emmeram has not paid his guild dues. Your landlord Otto fled to Prague, leaving your house to rot. If asked, complain about the leaking roof. You barely notice Heinz the town hall porter, considering him a nervous weakling."
- **[MINOR] L03** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.persuade_yes` (npc_quest_lines.persuade_yes): Emmeram admits he 'bought what Nicholas trapped' but never explicitly says 'fox' or 'wolf'. Yet Henry's journal `log_told` and subsequent report to Heinz claim Emmeram confessed to 'fox and wolf meat'.
  - *Proposed Rewrite:* "Keep your voice down! The soldiers stripped the woods of deer, so I bought what Nicholas trapped, foxes and all. Tell Heinz his stew was mutton, and you can claim honest beef and bacon from me free every day for a month!"
- **[MINOR] L04** (voice_fluency) `[fix:QUEST_TEXT]` at `2d184a8965a4:npc_quest_text.offer` (2d184a8965a4:npc_quest_text.offer): After Heinz thanks Henry (P1.19) and tells him to carry word to Henslin Kohl, Heinz immediately chains into the next quest's offer (P1.20) without a pause or Henry speaking. This creates an awkward double-wall of text.
  - *Proposed Rewrite:* "Wait, there is one more thing. Nicholas the huntsman is still out by Rabstejn trapping foxes for the butcher! Make him swear to stop, and I'll pay you twenty groschen and a slab of honest smoked bacon."
- **[POLISH] L05** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.log_completed` (npc_quest_text.log_completed): If Henry takes Emmeram's bribe to keep quiet but then tells Heinz the truth anyway, the journal just says 'I told Henslin Kohl about Emmeram's fox meat.' It doesn't acknowledge Henry's double-cross.
  - *Proposed Rewrite:* "I brought Heinz the truth about Emmeram's fox meat, despite the butcher's bribe to keep my mouth shut. Then I passed the word on to Henslin Kohl. He wasn't exactly thrilled to hear it, but at least it's in the guild's hands now."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Heinz"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Butcher Emmeram"]
    Target -- "persuade" --> TurnIn["Return to Heinz"]
    Target -- "threaten" --> TurnIn["Return to Heinz"]
    Target -- "pay" --> TurnIn["Return to Heinz"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Emmeram promises 'free beef and bacon' and says 'Take today's cut right now', but no item is mechanically awarded. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Suffers from the same unrewarded mechanical promise. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Threaten success also promises the fake recurring meat reward. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Same unrewarded promise. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Clean interaction. Emmeram takes the 10 groschen and just tells the truth without promising fake meat. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Logically sound; Henry uses the huntsman's name that Heinz provided in the offer. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Clean withholding path. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Excellent gallows humor and systemic fallback. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard shrug. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Heinz | `kkut_additive_man_10` | Kuttenberg | `(3120.8, 731.3, 54.7)` | `#player:SetWorldPos({x=3120.8, y=731.3, z=54.7})` |
| **target** | Butcher Emmeram | `kkut_jimram` | Kuttenberg | `(3298.8, 775.6, 48.0)` | `#player:SetWorldPos({x=3298.8, y=775.6, z=48.0})` |
| **onward** | Henslin Kohl | `kkut_extras_man_43` | Kuttenberg | `(2983.3, 753.0, 57.1)` | `#player:SetWorldPos({x=2983.3, y=753.0, z=57.1})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Heinz):** *"Jesus Christ, my stomach. Hey, you there! I need someone who isn't afraid of a cleaver."*
2. **Pick Choice:** `"You look like you're about to be sick. What's the matter?"` → **Henry:** *"You look like you're about to be sick. What's the matter?"*
3. **Heinz:** *"Nicholas told me the tavern stew barks! I need to know if Butcher Emmeram is selling vermin, but I dare not ask him at his stall. Find out for me! I have no silver, but you can have this digestive potion."*
4. **Pick Choice:** `"Why are you so afraid to ask him yourself?"` → **Henry:** *"Why are you so afraid to ask him yourself?"*
5. **Heinz:** *"The man is a violent brute! If I even hinted his meat was foul, he'd take his cleaver to me right there in the street."*
6. **Pick Choice:** `"I'll go to the market and see what he's really chopping up."` → **Henry:** *"I'll go to the market and see what he's really chopping up."*
7. **Heinz:** *"Thank God! You'll find his stall in the market square. Just head up the street from here, it's only a short walk."*
8. **HUD Objective:** `Ask Butcher Emmeram about the stew.`
9. **Journal Entry:** *"Heinz wants to know exactly what meat goes into the tavern stew. He's afraid to face Butcher Emmeram himself, so I have to go to the market stall and ask."*
10. **Pick Choice:** `"Heinz wants to know what's really in the meat you sell."` → **Henry:** *"Heinz wants to know what's really in the meat you sell."*
11. **Butcher Emmeram:** *"Tell Heinz it's the finest Kuttenberg mutton and poached venison, and he can choke on it."*
12. **Pick Choice:** `"If you don't give me the truth, he'll just keep spreading rumours that'll ruin your stall's good name."` → **Henry:** *"If you don't give me the truth, he'll just keep spreading rumours that'll ruin your stall's good name."*
13. **Butcher Emmeram:** *"Keep your voice down! The soldiers stripped the woods of deer, so I bought what Nicholas trapped. Tell Heinz his stew was mutton, and you can claim honest beef and bacon from me free every day for a month!"*
14. **Pick Choice:** `"Done. A month of honest beef and bacon, and I'll keep your secret."` → **Henry:** *"Done. A month of honest beef and bacon, and I'll keep your secret."*
15. **Butcher Emmeram:** *"Smart lad! Take today's cut right now, and come by each day for the next thirty days. Just tell Heinz it was tough mutton."*
16. **Journal Entry:** *"Emmeram admitted buying fox and wolf from Nicholas because soldiers stripped the woods, and offered me a month of free honest beef and bacon to stay quiet."*
17. **Opening Greeting (Heinz):** *"Bloody hell, did you ask Butcher Emmeram about the meat? My stomach's still turning just thinking about that tavern stew."*
18. **Pick Choice:** `"It's fox and wolf meat. He's been buying whatever the huntsman traps."` → **Henry:** *"It's fox and wolf meat. He's been buying whatever the huntsman traps."*
19. **Heinz:** *"Jesus Christ, fox meat! Here, take my digestive potion, I won't touch stew again! Please, carry word straight to Henslin Kohl the guildmaster by the church so the guild puts a stop to Emmeram."*
20. **Heinz:** *"Nicholas the huntsman is still out by Rabstejn trapping foxes for the butcher! Make him swear to stop, and I'll pay you twenty groschen and a slab of honest smoked bacon."*
21. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
22. **Heinz:** *"Praise be! He's out by his ruined lodge. Head south-west from here, out past the stud farm near Old Lhota, and look for him in the meadow. I'll share what I know from the ledgers."*
23. **Journal Entry:** *"I told Henslin Kohl about Emmeram's fox meat. He wasn't exactly thrilled to hear it, but at least it's in the guild's hands now."*
24. **HUD Objective:** `[Chained Follow-Up Quest `2d184a8965a4` Automatically Activated]`
25. **Pick Choice:** `"Heinz sent me. Butcher Emmeram has been selling fox and wolf meat to the taverns."` → **Henry:** *"Heinz sent me. Butcher Emmeram has been selling fox and wolf meat to the taverns."*
26. **Henslin Kohl:** *"Fox meat? Saint Lawrence preserve us. Are you certain of this?"*
27. **Henslin Kohl:** *"This is a terrible scandal for the guild. I'll have to decide what to do about Emmeram, but I thank you for bringing it to me."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're about to be sick. What's th…"` → `"I'll go to the market and see what he's really c…"` → `"Heinz wants to know what's really in the meat yo…"` → `"If you don't give me the truth, he'll just keep …"` → `"Done. A month of honest beef and bacon, and I'll…"` → `"It's fox and wolf meat. He's been buying whateve…"` → `"I'll help you."` → `"Heinz sent me. Butcher Emmeram has been selling …"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're about to be sick. What's th…"` → `"Why are you so afraid to ask him yourself?"` → `"I'll go to the market and see what he's really c…"` → `"Heinz wants to know what's really in the meat yo…"` → `"If you don't give me the truth, he'll just keep …"` → `"Heinz wants to know what's really in the meat yo…"` → `"Tell me what's in it, or I'll go to the guildmas…"` → `"It's fox and wolf meat. He's been buying whateve…"` → `"I'll help you."` → `"Heinz sent me. Butcher Emmeram has been selling …"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're about to be sick. What's th…"` → `"Why are you so afraid to ask him yourself?"` → `"I'll go to the market and see what he's really c…"` → `"Heinz wants to know what's really in the meat yo…"` → `"Tell me what's in it, or I'll go to the guildmas…"` → `"Done. A month of honest beef and bacon, and I'll…"` → `"It's fox and wolf meat. He's been buying whateve…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look like you're about to be sick. What's th…"` → `"Why are you so afraid to ask him yourself?"` → `"I'll go to the market and see what he's really c…"` → `"Heinz wants to know what's really in the meat yo…"` → `"Here's some silver for your trouble. Just tell m…"` → `"It's fox and wolf meat. He's been buying whateve…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like you're about to be sick. What's th…"` → `"Why are you so afraid to ask him yourself?"` → `"I'll go to the market and see what he's really c…"` → `"It's just mutton. Old, tough mutton, nothing els…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like you're about to be sick. What's th…"` → `"Why are you so afraid to ask him yourself?"` → `"I'll go to the market and see what he's really c…"` → `"Heinz wants to know what's really in the meat yo…"` → `"If you don't give me the truth, he'll just keep …"` → `"Done. A month of honest beef and bacon, and I'll…"` → `"I found out, but I'm keeping it to myself."`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're about to be sick. What's th…"` → `"I'll go to the market and see what he's really c…"` → `"Emmeram is dead. I couldn't ask him."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're about to be sick. What's th…"` → `"Why are you so afraid to ask him yourself?"` → `"I'll go to the market and see what he's really c…"` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 5b3ad4bccce6
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5b3ad4bccce6 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5b3ad4bccce6 --all-paths
```

