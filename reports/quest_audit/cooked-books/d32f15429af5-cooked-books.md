# Cooked Books (`d32f15429af5`) — Score: **77.2 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Cooked Books* (`cooked-books`) | **Kind**: `retrieve` | **Level**: `trosecko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `6` (`13/19` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully establishes a grounded street-level dispute over a literate highwayman's ledger, drawing well on the Rožmberk execution records. However, it struggles to reconcile the source story's high economic stakes (a 200-groschen widow's portion) with the mechanical constraints of a 10-groschen `pay` branch and a purely verbal `broker` resolution, resulting in a somewhat anticlimactic payoff.

**Player Experience:** The player encounters a panicking ruffian desperate to avoid a levy, leading to a tense confrontation with his dead friend's bitter widow. The dialogue is generally strong and the epistemic flow is flawless, but the widow surrendering her financial demands for a mere verbal apology or 10 groschen feels slightly unearned.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **23.9** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **77.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The core plot is logical, but the resolution is strained: Emma demands her 'widow's portion' and Henry brokering an admission that Sparrow 'owes her silver' results in her surrendering the ledger without actually receiving any silver. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Excellent. No knowledge bleed across branches. The minimal exposition path perfectly relies only on the information Sparrow provides in his initial offer. |
| **Voice & Journal Fluency** | **4 / 5** | Largely authentic, but held back by a few modernisms ('gutless'), an awkward contraction ('who you\'re'), and a placid abandon reaction that betrays the giver's desperation. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Fits the world well. The Hungarian levy and offscreen clerk mechanics are solid. 'Morning sun' is a slightly poetic disguised compass bearing, but acceptable given the landmark ('by the well'). |
| **Fun, Stakes & Agency** | **4 / 5** | The stakes are clear and human, and the hear-both-sides dilemma is engaging, even if the final economic payoff is undercooked. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Cooked Books*) | **`PARTIAL_DRIFT`** | The emotional core of the widow's resentment over her husband's hanging is preserved, but the central tension of the source story—a hard economic negotiation over the 200-groschen widow's portion—is flattened into a simple apology or a 10-groschen payout. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately reflects the Rožmberk execution records of literate scribes working with highway bands to track silver, and plausibly integrates the threat of the Hungarian levy. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Rožmberk execution book (#185)** (*14th-c. Bohemian Archival Parallel*, 1401 · Soběslav, Písek, Krč (v Soběslavě, z Moravy do Čech, ku Piesku, mezi Krčí a Pieskem)): 1401 Rožmberk execution-book confession detailing organized Bohemian highway bands splitting silver loot and relying on receivers and tallies. (Archival summary: Under torture before being hanged, Motyčka confesses that his gang rode from Moravia to Bohemia specifically to rob, ambushing merchants near Písek, stealing a fortune in silver and rosaries, and taking the merchants captive back to Moravia.)
  - *Citation:* Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 42 [Record #185]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1378?lpage=42) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1378/42.jpg)
  - *Primary Excerpt (trans.):* "Motyčka - being tortured in Soběslav and hanged there - said that he and Francús and a certain Petr the scribe, called Hladihlávek, who says he is from Záluží, Košík the shooter of Motyčka and Jan Palček with true intent rode from Moravia to Bohemia to rob..."
- **Rožmberk execution book (#1460)** (*14th-c. Bohemian Archival Parallel*, 1423 · České Budějovice, Boršov nad Vltavou (Budějovici, Boršov)): Rožmberk execution record of a mixed band of townsmen, ploughmen, and literate clerks dividing stolen goods. (Archival summary: A confessant admits under torture that while camped before Budějovice, he and eleven others—including a plowman named Vítek and some Poles—broke into the church in Boršov and stole books and altar cloths.)
  - *Citation:* Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 75 [Record #1460]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1378?lpage=75) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1378/75.jpg)
  - *Primary Excerpt (trans.):* "Item he confessed how they lay before Budějovice, they broke into the church in Boršov, took books, tablecloths etc; first he himself, Vítek the plowman and Jakub and some Poles, and there were 12 in total."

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
            <h3>Rožmberk execution book (#185)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1401 · Soběslav, Písek, Krč (v Soběslavě, z Moravy do Čech, ku Piesku, mezi Krčí a Pieskem)</p>
          <p>1401 Rožmberk execution-book confession detailing organized Bohemian highway bands splitting silver loot and relying on receivers and tallies. (Archival summary: Under torture before being hanged, Motyčka confesses that his gang rode from Moravia to Bohemia specifically to rob, ambushing merchants near Písek, stealing a fortune in silver and rosaries, and taking the merchants captive back to Moravia.)</p>
          <blockquote class="source-quote">&ldquo;Motyčka - being tortured in Soběslav and hanged there - said that he and Francús and a certain Petr the scribe, called Hladihlávek, who says he is from Záluží, Košík the shooter of Motyčka and Jan Palček with true intent rode from Moravia to Bohemia to rob on the highways and...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 42 [Record #185].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1378?lpage=42" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1378/42.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Rožmberk execution book (#1460)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1423 · České Budějovice, Boršov nad Vltavou (Budějovici, Boršov)</p>
          <p>Rožmberk execution record of a mixed band of townsmen, ploughmen, and literate clerks dividing stolen goods. (Archival summary: A confessant admits under torture that while camped before Budějovice, he and eleven others—including a plowman named Vítek and some Poles—broke into the church in Boršov and stole books and altar cloths.)</p>
          <blockquote class="source-quote">&ldquo;Item he confessed how they lay before Budějovice, they broke into the church in Boršov, took books, tablecloths etc; first he himself, Vítek the plowman and Jakub and some Poles, and there were 12 in total.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 75 [Record #1460].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1378?lpage=75" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1378/75.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L01** (narrative_sense) at `npc_quest_lines.brokered` (npc_quest_lines.brokered): The source story and bio establish the stakes as a 200-groschen widow's portion. The quest tries to bypass this mechanically by having Emma demand an apology (`broker`), but the dialogue says Sparrow must admit 'he owes her silver.' Sparrow agrees he owes it, but pays nothing, and Emma hands over the ledger anyway. This undercuts the economic tension.
  - **Option 1:** Change Emma's motivation entirely in the bio and dialogue to focus solely on the apology and a small sum for medicine, dropping the 'widow's portion' angle.
  - **Option 2:** Implement a custom nested sequence or helper price to facilitate a real transfer of silver between Sparrow and Emma.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MINOR] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Missing a walk-up hook. The NPC stays silent before the menu opens.
  - *Proposed Rewrite:* "Kurva, this is a disaster! You there, you look like you know how to talk to people."
- **[MINOR] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback opener instead of reacting to the giver's distress.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like a man with troubles. What's wrong?"
- **[POLISH] L04** (voice_fluency) at `npc_quest_lines.give_up_reply` (P6.11): Sparrow's reaction to Henry backing out is far too calm ('So be it. I'll manage on my own') for a loudmouthed ruffian panicking about being marched off to war.
  - *Proposed Rewrite:* "Kurva! Fine, walk away! I'll just have to break into her house myself before the bailiff finds me!"
- **[POLISH] L05** (voice_fluency) at `npc_quest_lines.brokered_yes` (P5.19): The phrase 'gutless coward' uses 'gutless', which leans modern. 'Coward' is sufficient.
  - *Proposed Rewrite:* "Then he's finally admitted he's a coward. Here is the ledger."
- **[POLISH] L06** (voice_fluency) at `npc_quest_text.thanks` (P1.16): The contraction 'who you\'re' is grammatically awkward at the end of a clause.
  - *Proposed Rewrite:* "Bloody hell, you actually got it! Give it here. Like I promised, the master at the mill doesn't care who you are or what you've done."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Sparrow"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Emma"]
    Target -- "persuade" --> TurnIn["Return to Sparrow"]
    Target -- "pay" --> TurnIn["Return to Sparrow"]
    Target -- "broker" --> Apology["Sparrow: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Smooth flow, but features an awkward contraction in the thanks line. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Perfect epistemic handling; Henry uses the bribe context logically. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Emma's excuse to accept 10 groschen ('need the apothecary\'s remedy') is a smart write-around, but still clashes with her 200-groschen bio stakes. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Functions mechanically, but paying 10 groschen undercuts the high stakes established in the premise. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Emma accepts Sparrow's admission that he owes her silver, but never actually gets paid, making the resolution feel hollow. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Sparrow's reaction is too calm for a man facing a military levy. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Sparrow | `tvez_kobera` | Nomad camp | `(1038.0, 1865.1, 30.8)` | `#player:SetWorldPos({x=1038.0, y=1865.1, z=30.8})` |
| **target** | Emma | `tzel_woman_4` | Zhelejov | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Sparrow:** *"Geoffrey put me on the muster roll. I have silver for a bribe, but I need Christopher's ledger to find the buried markers. Emma has it in Zhelejov. Fetch it, and I'll tell you which master takes on strangers without asking questions."*
3. **Pick Choice:** `"Why won't she just give it to you?"` → **Henry:** *"Why won't she just give it to you?"*
4. **Sparrow:** *"Because she's a bitter witch who blames us for Christopher swinging. She thinks I owe her silver, but a man makes his own luck in the woods."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Sparrow:** *"Kurva, good! It's a little calfskin book. She works at the third house in Zhelejov. Just walk a short way down the path towards the morning sun and look by the well. Get it back before she ruins us all."*
7. **HUD Objective:** `Get Christopher's ledger from Emma.`
8. **Journal Entry:** *"Sparrow's name is on the new muster roll, and he needs Christopher's old ledger to find the coin to bribe his way out. Emma has it at the third house in Zhelejov."*
9. **Pick Choice:** `"I've come for Christopher's ledger."` → **Henry:** *"I've come for Christopher's ledger."*
10. **Emma:** *"That ledger is my rightful widow's portion. Sparrow swore to provide for me when they hanged my husband. I won't give it up until he admits what he did."*
11. **Pick Choice:** `"If he doesn't pay the bribe, they'll march him off to fight the Hungarians. Isn't that punishment enough?"` → **Henry:** *"If he doesn't pay the bribe, they'll march him off to fight the Hungarians. Isn't that punishment enough?"*
12. **Emma:** *"I suppose if they march him off to fight Hungarians, he's as good as dead anyway. Take the blasted thing."*
13. **Journal Entry:** *"I have the ledger from Emma. I should take it back to Sparrow."*
14. **Opening Greeting (Sparrow):** *"Well? Have you prized my ledger from Emma's grip yet, or are you just here to waste my time?"*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Sparrow:** *"Bloody hell, you actually got it! Give it here. Like I promised, the master at the mill doesn't care who you're or what you've done."*
17. **Journal Entry:** *"I managed to talk Emma into handing over the little calfskin book."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I've come for Christopher's ledger."` → `"If he doesn't pay the bribe, they'll march him o…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why won't she just give it to you?"` → `"I'll help you."` → `"I've come for Christopher's ledger."` → `"If he doesn't pay the bribe, they'll march him o…"` → `"I can pay you some silver for your trouble."` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why won't she just give it to you?"` → `"I'll help you."` → `"I've come for Christopher's ledger."` → `"I can pay you some silver for your trouble."` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"Why won't she just give it to you?"` → `"I'll help you."` → `"I've come for Christopher's ledger."` → `"What exactly do you want him to admit?"` → `"Emma wants you to admit you left Christopher to …"` → `"I've come for Christopher's ledger."` → `"Sparrow confessed. He said he left Christopher t…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why won't she just give it to you?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest d32f15429af5
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest d32f15429af5 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest d32f15429af5 --all-paths
```

