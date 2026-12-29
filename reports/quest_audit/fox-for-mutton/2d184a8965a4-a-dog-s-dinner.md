# A Dog's Dinner (`2d184a8965a4`) — Score: **86.2 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fox for Mutton* (`fox-for-mutton`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `8` (`13/21` scripted sequences covered)
- **Follows**: `5b3ad4bccce6` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** This quest serves as a solid, straightforward sequel to the 'Fox for Mutton' predecessor scene, smoothly handling the consequences of the uncovered meat scandal. The dialogue, tone, and logic are firmly grounded in KCD2's style, featuring excellent gallows humour in the target-dead branch and sound economic logic on the 'pay' path. Minor issues involve a visual clothing clash for the impoverished target NPC, an ungated knowledge reward from the giver, and a tense mismatch in post-quest freeform chat.

**Player Experience:** The player follows up on a local tavern scandal by tracking down an offending huntsman to enforce guild standards. The conversational flow is natural and practical, with smooth transitions across persuade, pay, threaten, and brawl paths. A particularly nice touch is Heinz's panicked reaction if the huntsman ends up dead—refusing to pay out of fear of the hangman—which perfectly reinforces his cowardly persona.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.8** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **86.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Acts as a highly logical mechanical sequel to the predecessor scene. The 'pay' path demonstrates sound mathematical logic (Henry pays 10g to earn 20g), and the 'target_dead_confess' branch features a highly plausible, character-appropriate panic from the cowardly giver. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | The narrative paths strictly respect what Henry and the NPCs know. The only epistemic flaw is that Heinz's promised 'ledger knowledge' reward is not gated in his freeform chat, allowing the player to hear his secrets before earning them. |
| **Voice & Journal Fluency** | **5 / 5** | Henry sounds practical and grounded. Heinz's dialogue perfectly captures a nervous town porter, and Nicholas sounds authentically defensive. The 'log_giver_dead' entry nails Henry's dry, gallows humour. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Deeply grounded in 1403 Bohemia's reality, referencing Hungarian soldiers stripping the woods, strict guild meat standards, and realistic landmark-based directions ('south-west from here, out past the stud farm near Old Lhota'). |
| **Fun, Stakes & Agency** | **4 / 5** | Provides a classic, grounded KCD errand with clear stakes. While mechanically standard, the variety of viable approaches and the highly entertaining 'target_dead' reaction elevate the engagement. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Fox for Mutton*) | **`SYMPATHETIC`** | The quest smartly extends the original 'Fox for Mutton' source story by splitting the consequences (making the huntsman stop) into a dedicated follow-up task, preserving the moral and practical stakes. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Directly grounded in the 1375 Consistory acts record (#2749) of Drslaus warning a client about being fed fox and wolf meat, down to the specific 'barking stew' rumour. |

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

The cast's quest dialogue aligns with their bios, but physical and epistemic mismatches exist. Target Nicholas is written as a starving huntsman but wears wealthy burgher clothing. Giver Heinz promises ledger secrets as a reward, but his related knowledge topics are ungated and accessible before the quest.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Heinz (`kkut_additive_man_10`) | varlet *(routine: town hall porter)* | labourer (~91g): clothes: Short tunic; headwear: Coif, Old straw hat; weapons: Homemade hunting sword (sword) | **`UPDATE_BIO`** | Promises ledger secrets as a reward, but his related 'npc_knowledge' topics are ungated, leaking his reward early. |
| **target** | Nicholas (`krab_man_29`) | huntsman crime authority | burgher (~511g): clothes: Merchant's coat, Tunic; headwear: Pointy cap, Cleric's hood; weapons: Ash hunting bow (bow), Military sword (sword) | **`RECAST_NPC`** | Bio describes a starving huntsman living in a rotting lodge, but his engine body wears expensive burgher clothing. Additionally, his post-quest confession knowledge uses the continuous present tense despite his oath to stop. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L01** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:krab_man_29]` (npc_cast[target:krab_man_29]): Nicholas is written as an impoverished, desperate man living in a rotting lodge who traps foxes just to keep his son from starving. However, his KCD2 engine body wears wealthy burgher clothing (~511g) including a merchant's coat and cleric's hood, visually contradicting his starving persona.
  - *Recast / Bio Action:* "Recast target to tneb_man_30 or tvid_man_7 to ensure a poorer clothing tier that matches a starving huntsman, or significantly downgrade krab_man_29's dress tier."
- **[MINOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[krab_man_29:trapping_foxes].text` (npc_knowledge[krab_man_29:trapping_foxes].text): This knowledge is gated AFTER the quest (meaning Nicholas only speaks it after swearing to Henry to stop trapping foxes). However, the text uses the continuous present tense ('I've been trapping... I chop it up'), contradicting his recent oath to stop.
  - *Proposed Bio Update:* "Keep your voice down. The deer are gone. The soldiers took them all. So I was trapping foxes and wolves. I chopped it up, mixed it in, and sold it as game. It was a crime against the trade, ay, but John and I had to eat. I've stopped now, like I swore."
- **[MINOR] L03** (reward_world) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_additive_man_10:guildmaster_kohl].after_quest` (npc_knowledge[kkut_additive_man_10:guildmaster_kohl].after_quest): Heinz promises to 'share what I know from the ledgers' as a narrative reward, and his long_bio specifies he knows guildmaster Kohl's housing secrets from these ledgers. However, this knowledge topic is UNGATED and can be accessed prior to the quest, rendering the narrative reward empty.
  - *Proposed Bio Update:* "2d184a8965a4 (any)"
- **[POLISH] L04** (reward_world) `[fix:QUEST_TEXT]` at `npc_quest_lines.fought_reply` (npc_quest_lines.fought_reply): Heinz explicitly promised 'twenty groschen and a slab of honest smoked bacon' in his offer. In the fought hand-in, he only mentions the silver ('Here's your silver'), neglecting to mention the flavour item, which feels jarring compared to the persuade hand-in.
  - *Proposed Rewrite:* "You knocked him down? Jesus Christ, what if he comes looking for me? Well, I suppose he'll think twice about his traps now. Here's your silver, and the slab of bacon I promised."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Heinz"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Nicholas"]
    Target -- "persuade" --> TurnIn["Return to Heinz"]
    Target -- "threaten" --> TurnIn["Return to Heinz"]
    Target -- "pay" --> TurnIn["Return to Heinz"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean exposition and persuasion flow with excellent directions. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Safely skips optional context without breaking epistemic logic. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Standard engine fallback causes Henry and Nicholas to strictly repeat their initial opener and refusal, mildly awkward but functional. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Intimidation fits Henry's straightforward approach well. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Economic logic holds up perfectly; Henry nets a 10g profit. |
| `beat_fought` | Beat Target in Fistfight (`fought`) | `fought` | — | **MINOR_ISSUES** | Heinz's hand-in reply omits mentioning the bacon reward promised in the offer. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Superb character reaction from Heinz; cowardly refusal to pay for fear of hanging makes perfect sense. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean quest exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Heinz | `kkut_additive_man_10` | Kuttenberg | `(3120.8, 731.3, 54.7)` | `#player:SetWorldPos({x=3120.8, y=731.3, z=54.7})` |
| **target** | Nicholas | `krab_man_29` | gamekeepers | `(300.6, 941.4, 97.1)` | `#player:SetWorldPos({x=300.6, y=941.4, z=97.1})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Heinz):** *"Ay, Henry! I need a word with you about that huntsman."*
2. **Pick Choice:** `"You look like you've got more on your mind than ledgers. What's wrong?"` → **Henry:** *"You look like you've got more on your mind than ledgers. What's wrong?"*
3. **Heinz:** *"Nicholas the huntsman is still out by Rabstejn trapping foxes for the butcher! Make him swear to stop, and I'll pay you twenty groschen and a slab of honest smoked bacon."*
4. **Pick Choice:** `"Why does he trap foxes instead of deer?"` → **Henry:** *"Why does he trap foxes instead of deer?"*
5. **Heinz:** *"Because the woods are crawling with soldiers shooting everything that moves. He traps vermin because he's too frightened to hunt the King's deer properly."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Heinz:** *"Praise be! He's out by his ruined lodge. Head south-west from here, out past the stud farm near Old Lhota, and look for him in the meadow. I'll share what I know from the ledgers."*
8. **HUD Objective:** `Make Nicholas swear to stop trapping foxes.`
9. **Journal Entry:** *"Heinz wants the huntsman Nicholas to answer for bringing fox meat into town. I have to find him at his lodge and make him swear to stop selling vermin."*
10. **Pick Choice:** `"Heinz the porter sent me. He knows about the foxes you've been selling to Emmeram, and he wants you to swear you'll stop doing it."` → **Henry:** *"Heinz the porter sent me. He knows about the foxes you've been selling to Emmeram, and he wants you to swear you'll stop doing it."*
11. **Nicholas:** *"That sniveling little rat? The soldiers take all the deer, and a man has to eat. Tell Heinz to mind his own business."*
12. **Pick Choice:** `"If the guildmaster gets proof you're trapping foxes, you'll swing for it. Swear you'll stop now, before it goes any further."` → **Henry:** *"If the guildmaster gets proof you're trapping foxes, you'll swing for it. Swear you'll stop now, before it goes any further."*
13. **Nicholas:** *"Sakra, fine! I'll stop. Tell the little coward his stew is safe."*
14. **Opening Greeting (Heinz):** *"Ay, have you made Nicholas the huntsman swear to stop trapping those bloody foxes? I can't rest easy till I know he's stopped."*
15. **Pick Choice:** `"I spoke to Nicholas. He swore he'll never bring fox meat to the butcher again."` → **Henry:** *"I spoke to Nicholas. He swore he'll never bring fox meat to the butcher again."*
16. **Heinz:** *"He swore it? God bless you, lad! Here's twenty groschen and a slab of honest smoked bacon, not a hair of fox on it."*
17. **Journal Entry:** *"I reasoned with Nicholas that the guild would hang him for selling foxes. He swore to stop, and I returned to Heinz, who promised to share what he knows from the ledgers."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you've got more on your mind than …"` → `"I'll help you."` → `"Heinz the porter sent me. He knows about the fox…"` → `"If the guildmaster gets proof you're trapping fo…"` → `"I spoke to Nicholas. He swore he'll never bring …"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you've got more on your mind than …"` → `"Why does he trap foxes instead of deer?"` → `"I'll help you."` → `"Heinz the porter sent me. He knows about the fox…"` → `"If the guildmaster gets proof you're trapping fo…"` → `"Heinz the porter sent me. He knows about the fox…"` → `"You can swear to stop now, or I can beat you unt…"` → `"I spoke to Nicholas. He swore he'll never bring …"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you've got more on your mind than …"` → `"Why does he trap foxes instead of deer?"` → `"I'll help you."` → `"Heinz the porter sent me. He knows about the fox…"` → `"You can swear to stop now, or I can beat you unt…"` → `"I spoke to Nicholas. He swore he'll never bring …"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look like you've got more on your mind than …"` → `"Why does he trap foxes instead of deer?"` → `"I'll help you."` → `"Heinz the porter sent me. He knows about the fox…"` → `"What if I make it worth your while? Take this si…"` → `"I spoke to Nicholas. He swore he'll never bring …"`
- **`beat_fought`** (Beat Target in Fistfight (`fought`)): `"You look like you've got more on your mind than …"` → `"Why does he trap foxes instead of deer?"` → `"I'll help you."` → `"I found your huntsman and knocked him down. He w…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you've got more on your mind than …"` → `"I'll help you."` → `"Nicholas the huntsman is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you've got more on your mind than …"` → `"Why does he trap foxes instead of deer?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 2d184a8965a4
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 2d184a8965a4 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 2d184a8965a4 --all-paths
```

