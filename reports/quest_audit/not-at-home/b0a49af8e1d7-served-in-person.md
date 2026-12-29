# Served in Person (`b0a49af8e1d7`) — Score: **58.8 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Served in Person* (`not-at-home`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`10/13` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest features a brilliant, historically grounded premise adapting two primary-source summons cases into a compelling scene with strong, wry dialogue. However, it suffers from a critical mechanical and epistemic flaw: it uses a standard `deliver` quest structure while trying to support a 'target bribes player to return item' outcome by hijacking the time-gated `giver_lied` branch. This results in Henry magically knowing the exact alibi and claiming to have taken silver without ever meeting the target. Additionally, the target nobleman requires a recast as his current body runs a 13-hour market stall vendor routine.

**Player Experience:** Players will enjoy the authentic legal premise and the nobleman's defensive bluster about ambushes. However, the experience breaks down mechanically when handing over the summons: the engine removes the letter from the player's inventory instantly, contradicting the nobleman's demand to 'pocket this parchment', and the player is given no direct dialogue prompt to explicitly accept or decline the bribe. If the player waits and skips Kuttenberg entirely, they will be baffled when Henry's lie to the scribe magically cites a trip to Prague and silver changing hands.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.6** | 20.0 |
| **Overall Quality Score** | **58.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | Mechanical clash: because this is a standard `deliver` quest, the `hand` node automatically removes the letter from inventory, contradicting Petschkau's 'pocket this parchment' dialogue and denying the player an explicit choice to accept the bribe. Also features a 'horse-race' vs 'dice' wager mismatch. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Massive epistemic leak on the `giver_lied` path where Henry magically cites the exact 'rode for Prague' alibi and claims to have taken silver without ever visiting Kuttenberg. The quest attempts to overload the ungated time-skip lie branch to handle a bespoke bribe interaction. |
| **Voice & Journal Fluency** | **4 / 5** | Dialogue is very strong and fits the 1403 setting well. The scribe's irritation and Petschkau's defensive bluster ('Saint Wenceslas, Mesoles's men will ambush my carriage') are excellent. Henry is practical and the journals are dry. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Grounded deeply in primary source summons cases. The offscreen ambush and offscreen hospitality reward fit the technical limits perfectly. |
| **Fun, Stakes & Agency** | **4 / 5** | The premise of serving a summons to a stubborn nobleman who refuses to accept it is great. The twist of the ambush and the bribe offer adds good player agency, provided the mechanics are fixed to support it. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Served in Person*) | **`SYMPATHETIC`** | A highly sympathetic and clever adaptation that condenses two separate historical records—#6588 (denying being home in front of executors) and #6650 (fearing ambushes and royal indignation)—into a single, cohesive target character. The spirit of the historical evasion is perfectly preserved. |
| **Primary Historical Grounding** (`2` linked sources) | **`MINOR_SLIP`** | The legal context, the summons, and the offscreen ambush are deeply authentic to 1403 Bohemian court records. The only slip is an internal consistency error where the scribe calls it a 'horse-race wager' in dialogue, while the letter and bios correctly identify it as a dice game. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `deliver` of a custom letter, with the tell / lie return of a `travel`. The nobleman's holder menu takes the letter or refuses it; refusal is the pay branch run the other way. The ambush is spoken about, never staged.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Royal court summonses 1383–1407 (#6588)** (*Direct Bohemian Archival Record*, 1405 · domicillo suo): Two court executors report that when they went to serve a warning to Gallus in his own home, in front of his household, Gallus himself told them he was not at home.
  - *Citation:* Friedrich, Gustav, Desky dvorské Království českého. Díl VII, První kniha půhonná z let 1383-1407 (1929), p. 93 [Record #6588]. — [Primary Edition](https://www.rbmonline.cz/portal/book/306?lpage=93) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/306/127.jpg)
  - *Primary Excerpt (trans.):* "And Wenceslaus called Rus of Radkow and Johannes of Lyssina alias of Marssowicz, executors of the warning, reported that they warned this Gallus in his dwelling before his household, but Gallus himself denied that he was in the house;"
- **Royal court summonses 1383–1407 (#6650)** (*Direct Bohemian Archival Record*, 1404 · Bohemia / Moravia): Stephanus of Hlazowicz testifies that Zacharias was not properly summoned and is afraid to appear in court because he fears ambushes and the king's anger.
  - *Citation:* Friedrich, Gustav, Desky dvorské Království českého. Díl VII, První kniha půhonná z let 1383-1407 (1929), p. 129 [Record #6650]. — [Primary Edition](https://www.rbmonline.cz/portal/book/306?lpage=129) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/306/163.jpg)
  - *Primary Excerpt (trans.):* "Stephanus of Hlazowicz says that the aforesaid Zacharias is not correctly cited, and that on account of ambushes and royal indignation he does not dare to come to the terms."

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
            <h3>Royal court summonses 1383–1407 (#6588)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1405 · domicillo suo</p>
          <p>Two court executors report that when they went to serve a warning to Gallus in his own home, in front of his household, Gallus himself told them he was not at home.</p>
          <blockquote class="source-quote">&ldquo;And Wenceslaus called Rus of Radkow and Johannes of Lyssina alias of Marssowicz, executors of the warning, reported that they warned this Gallus in his dwelling before his household, but Gallus himself denied that he was in the house;&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Friedrich, Gustav, Desky dvorské Království českého. Díl VII, První kniha půhonná z let 1383-1407 (1929), p. 93 [Record #6588].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/306?lpage=93" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/306/127.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Royal court summonses 1383–1407 (#6650)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1404 · Bohemia / Moravia</p>
          <p>Stephanus of Hlazowicz testifies that Zacharias was not properly summoned and is afraid to appear in court because he fears ambushes and the king&#x27;s anger.</p>
          <blockquote class="source-quote">&ldquo;Stephanus of Hlazowicz says that the aforesaid Zacharias is not correctly cited, and that on account of ambushes and royal indignation he does not dare to come to the terms.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Friedrich, Gustav, Desky dvorské Království českého. Díl VII, První kniha půhonná z let 1383-1407 (1929), p. 129 [Record #6650].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/306?lpage=129" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/306/163.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

John of Petschkau is written as a reclusive nobleman who keeps to his townhouse, but his assigned KCD2 body runs a 13-hour market vendor routine. Additionally, the scribe's engine name is 'Richard Schreiber', but multiple bios and opinions incorrectly refer to him as 'Richard Smith'.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Richard Schreiber (`ksuc_man_17`) | scribe | burgher (~575g): clothes: Merchant's coat; headwear: Baggy cap | **`UPDATE_BIO`** | Change 'Richard Smith' to 'Richard Schreiber' across his long_bio and Petschkau's references. |
| **target** | John of Petschkau (`kkut_additive_man_115`) | nobleman | noble (~1103g): clothes: Gallant coat; headwear: Frilled cap, Noble's hood; weapons: Common longsword (longsword) | **`RECAST_NPC`** | Current routine is a 13-hour market stall vendor (`seller shop_outside24`), which is highly inappropriate for a nobleman. Needs recast to a noble idle. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[BLOCKER] L01** (epistemic) at `npc_quest_lines.lie` (npc_quest_lines.lie): Overloading the time-based `giver_lied` branch to serve as the 'accept bribe' turn-in causes a massive epistemic leak. If Henry waits 2.5 hours and returns to Richard without ever going to Kuttenberg, selecting `lie` magically cites Petschkau's exact 'rode for Prague' excuse and the journal falsely claims 'I took John of Petschkau's silver'. Additionally, since `hand` natively removes the item in a `deliver` quest, Petschkau's command to 'pocket this parchment' clashes mechanically, and Henry has no explicit prompt to accept the bribe.
  - **Option 1:** Change quest kind to a multi-stage or `travel` setup, giving a distinct `bribe` node at the target where Henry explicitly accepts the money and retains the letter.
  - **Option 2:** Remove the bribe offer from `hand_reply` so it's a straightforward delivery (Petschkau just curses his fate), and rewrite `lie` to be a generic 'I couldn't find him' without citing the Prague alibi or silver.

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L02** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_additive_man_115]` (npc_cast[target:kkut_additive_man_115]): John of Petschkau is written as a reclusive nobleman who 'keeps to his townhouse and his wine', but his assigned soul (`kkut_additive_man_115`) has a daily routine `07:50-21:10 loitering@Shop3 (seller shop_outside24)`. This forces him to stand at a market stall tending goods for 13 hours a day, which completely contradicts his class and persona.
  - *Recast / Bio Action:* "Recast to `kutnohorskyTurnaj_nobleFan01` (Franz von Bautzen) or `klasterniTajemstvi_olbram` (William of Dolany) who possess appropriate nobleman idle routines."
- **[MINOR] L03** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.more_reply` (npc_quest_lines.more_reply): Richard Schreiber refers to the origin of the debt as a 'horse-race wager', which contradicts the formal summons letter, Petschkau's bio, and his `npc_knowledge`, all of which establish it was a 'dice' game with loaded dice.
  - *Proposed Rewrite:* "Because he thinks avoiding the law makes it disappear. He bickers over a Saint Barbara's day dice wager like a petulant boy instead of acting his station."
- **[MINOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_115].card` (npc_person[kkut_additive_man_115].card): The card refers to the scribe incorrectly as 'Richard Smith' (rather than his engine name `Richard Schreiber`) and states the bribe is 10 groschen, whereas dialogue and custom mechanics pay 25 groschen.
  - *Proposed Bio Update:* "You cross your arms defensively and speak loudly, frequently swearing by Saint Wenceslas. You are terrified of a summons letter from Richard Schreiber regarding a debt, and if someone brings it, you offer them twenty-five groschen to take the letter back and lie that you have gone to Prague. You are also furious that Ralph of Mesoles kept your hunting crossbow, and you desperately want to send a message to your sister Matilda. When asked what is wrong, you complain about the summons letter."
- **[POLISH] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_additive_man_115->ksuc_man_17].text` (npc_opinion[kkut_additive_man_115->ksuc_man_17].text): Refers to the scribe as 'Richard Smith' rather than his engine name.
  - *Proposed Bio Update:* "A naive fool of a scribe who thinks a piece of parchment can command a nobleman."
- **[POLISH] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[ksuc_man_17].long_bio` (npc_person[ksuc_man_17].long_bio): Refers to the scribe as 'Richard Smith'.
  - *Proposed Bio Update:* "Richard Schreiber wakes at first light in his rented room above the bakery in Suchdol. The smell of burning wood and fresh dough rises through the floorboards, a daily reminder of his cramped surroundings. He spends his mornings at a small wooden desk near the draughty window, carefully grinding iron gall ink and trimming his quills. By midday, he is usually taking dictation from the local tradesmen or the lesser nobility, translating their vernacular complaints into formal legal Latin. He eats whatever the baker's wife has left over, usually a chunk of dark bread and some weak ale. At dusk, he puts away his tools, carefully wiping his quills, and counts the few pennies he earned that day before returning to his bed above the ovens. His immediate problem is a folded piece of parchment sealed with wax: a formal letter of summons he drew up for John of Mesoles on the Monday after Easter. Mesoles claims John of Petschkau owes him three hundred groschen from a wager made on Saint Barbara's day. Richard sent a local messenger boy to ... if at all, preferring a muttered complaint to the heavens over the earthy curses of the villagers. He is deeply vain about his penmanship and his grasp of Latin, secretly believing he is the most educated man in the district. He is terrified of dying in obscurity, trapped forever in a room smelling of burnt crusts, writing complaints about stolen pigs instead of copying the gospels in a great monastery."
- **[POLISH] L07** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_115].long_bio` (npc_person[kkut_additive_man_115].long_bio): Refers to the scribe as 'Richard Smith'.
  - *Proposed Bio Update:* "John of Petschkau wakes late in his rented townhouse in Kuttenberg, pulling himself from a feather bed that smells of old sweat and woodsmoke. He spends his mornings pacing the narrow hall, crossing his arms defensively and shouting at the servants if his wine is sour. By midday, he can be found standing near the market, loudly complaining to anyone who will listen about the state of the realm and the insolence of the local tradesmen. He refuses to leave the town walls, convinced that the roads are crawling with cutthroats. When dusk falls, he returns to his hall, drinking heavily and staring into the fire before retiring to the same stale bed. His current troubles stem from a game of dice on Saint Barbara's day. He made a wager of three hundred groschen with John of Mesoles, fully expecting to win. Mesoles brought loaded dice, clearing John's purse entirely. John refused to pay the debt, declaring it void due to deception. John of Mesoles then hired Richard Schreiber, a scribe in Suchdol, ... illiterate, he desperately wants to send word to her that he is alive, but he refuses to hire a proper courier. Instead, he constantly badgers William, a local miner, to carry a message to Prague. William is going nowhere near Prague, but John stubbornly insists he owes him a favour. John swears frequently by Saint Wenceslas, speaks loudly to mask his insecurity, and crosses his arms whenever he feels cornered."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Richard Schreiber"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["John of Petschkau"]
    Target -- "hand" --> TurnIn["Return to Richard Schreiber"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Works mechanically, but the item is removed from inventory upon handing it over, making Petschkau's command to 'pocket this parchment' awkward. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Clean epistemic gating on the minimal path, but suffers the same mechanical item-removal awkwardness. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **MINOR_ISSUES** | Journal updates correctly upon reading the letter. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | Wait >= 2.5 game hours after accept | **BROKEN** | Henry magically knows the 'rode for Prague' excuse and the journal claims he took silver, even if he never travelled to Kuttenberg. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Clean refusal and angry response from the scribe. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandonment. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Richard Schreiber | `ksuc_man_17` | Suchdol | `(767.0, 3346.0, 0.0)` | `#player:SetWorldPos({x=767.0, y=3346.0, z=0.0})` |
| **target** | John of Petschkau | `kkut_additive_man_115` | Kuttenberg | `(3138.6, 832.3, 55.6)` | `#player:SetWorldPos({x=3138.6, y=832.3, z=55.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Richard Schreiber):** *"You there! Have you a moment? I need a man who won't take no for an answer."*
2. **Pick Choice:** `"You look like a man with a problem."` → **Henry:** *"You look like a man with a problem."*
3. **Richard Schreiber:** *"I have a formal writ for John of Petschkau in Kuttenberg. The stubborn fool looked my last messenger in the eye and claimed he wasn't home. Put this parchment in his hands, and I'll guarantee you a seat at my table when we dine."*
4. **Pick Choice:** `"Why would a nobleman lie to a messenger boy?"` → **Henry:** *"Why would a nobleman lie to a messenger boy?"*
5. **Richard Schreiber:** *"Because he thinks avoiding the law makes it disappear. He bickers over a Saint Barbara's day horse-race wager like a petulant boy instead of acting his station."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Richard Schreiber:** *"Thank the Lord for a capable man. You will find him near Merchants' Street in Kuttenberg, the first large house past the swordsmith. Don't let him brush you off."*
8. **HUD Objective:** `Deliver the letter to John of Petschkau.`
9. **Journal Entry:** *"Richard Schreiber gave me a sealed parchment for John of Petschkau. I have to find the nobleman at his townhouse in Kuttenberg and put the writ right in his hand."*
10. **Pick Choice:** `"I have a parchment here for you. It's from Richard Schreiber."` → **Henry:** *"I have a parchment here for you. It's from Richard Schreiber."*
11. **John of Petschkau:** *"A summons from Suchdol? Saint Wenceslas, Mesoles's men will ambush my carriage on the Trosky road! Listen, lad: take twenty-five groschen, pocket this parchment, and tell that ink-stained scribe my steward swore I rode for Prague last week!"*
12. **Journal Entry:** *"I handed the letter to John of Petschkau. Richard Schreiber will want to hear it."*
13. **Opening Greeting (Richard Schreiber):** *"Have you put my writ into the hands of John of Petschkau yet? I won't suffer his games forever."*
14. **Pick Choice:** `"As I promised. I put the parchment directly into John of Petschkau's hands."` → **Henry:** *"As I promised. I put the parchment directly into John of Petschkau's hands."*
15. **Richard Schreiber:** *"Well you sorted that out nicely! As promised, there's a seat at my table when we dine. You've earned it."*
16. **Journal Entry:** *"I handed the parchment to John of Petschkau. The scribe was satisfied with the work and invited me to dine with his household."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like a man with a problem."` → `"I'll help you."` → `"I have a parchment here for you. It's from Richa…"` → `"As I promised. I put the parchment directly into…"`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"You look like a man with a problem."` → `"Why would a nobleman lie to a messenger boy?"` → `"I'll help you."` → `"I have a parchment here for you. It's from Richa…"` → `"As I promised. I put the parchment directly into…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)) *(Requires: Wait >= 2.5 game hours after accept)*: `"You look like a man with a problem."` → `"Why would a nobleman lie to a messenger boy?"` → `"I'll help you."` → `"Petschkau wasn't in Kuttenberg. His household sw…"`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"You look like a man with a problem."` → `"Why would a nobleman lie to a messenger boy?"` → `"I'll help you."` → `"I am not going to deliver your parchment."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like a man with a problem."` → `"Why would a nobleman lie to a messenger boy?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest b0a49af8e1d7
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest b0a49af8e1d7 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest b0a49af8e1d7 --all-paths
```

