# A Pattern of Spite (`3888b7f1c905`) — Score: **56.8 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Pattern of Spite* (`four-groschen-a-week`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `7` (`14/23` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest features a well-written, historically grounded dispute between two master saddlers over guild rules, ruined materials, and unpaid wages. However, it suffers from a massive mechanical and narrative disconnect: the dialogue constantly references Henry collecting the journeyman's wages (coin) and a fustian jacket, but the journeyman is missing from the cast, and the engine only handles the retrieval of a pattern purse. Consequently, phantom items vanish into the void upon hand-in. Furthermore, the `pay` branch requires Henry to spend 30 groschen out of pocket for zero reward.

**Player Experience:** Players will enjoy the authentic guild politics and the ability to broker a compromise by hearing both sides. However, they will be confused when the coin and jacket they supposedly collected never appear in their inventory and are never handed over to anyone. Players who choose the `pay` branch will feel cheated when they lose 30 groschen to solve a stranger's business dispute for a mere 'thanks'.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **17.4** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **56.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The missing journeyman and phantom coin/jacket create a massive narrative hole where Henry supposedly carries items that don't exist and hands them to a void. The `pay` branch makes no economic sense for Henry. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Good gating on `npc_knowledge` and minimal exposition works well. The only flaw is the repeated `greet_owed` on the broker path, which breaks conversational flow. |
| **Voice & Journal Fluency** | **4 / 5** | Henry's voice is mostly good, though slightly blunt in places. Heinz Fair and Thomas Cooper sound exactly like proud, stubborn craftsmen. The gallows humor on the giver-dead log is perfect. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Excellent use of guild politics, journeyman wages, and fustian jackets. Fits the 1403 setting and the KCD2 tone perfectly. |
| **Fun, Stakes & Agency** | **3 / 5** | The dispute is interesting (ruined saddle-trees vs. guild rules), but the mechanical execution (missing the journeyman and phantom items) undercuts the satisfaction of resolving it. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *A Pattern of Spite*) | **`SYMPATHETIC`** | The author cleverly combined three distinct historical guild records (unpaid wages, extra pay/fustian jacket, and ruined materials) into a single cohesive dispute between two master saddlers. Adapting the original painters' guild records to saddlers works perfectly for the Kuttenberg setting. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | The quest accurately reflects period guild dynamics, the standard wage of four groschen a week, the use of fustian jackets for apprentices rather than journeymen, and the tension between guild elders and independent-minded masters. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `retrieve` of money from the master through the holder menu, with the elder as giver and the journeyman as a third soul who reacts to which ending Henry brings. The jacket branch hands a hood- or tunic-class item to the journeyman instead of coin. Guild meetings happen offscreen.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Prague painters' guild book (#5575)** (*Direct Bohemian Archival Record*, 1461 · Bohemia / Moravia): A journeyman named Urban sued his master, Lame Nicholas, for unpaid wages after working for him for sixteen weeks. Because Nicholas refused to face the guild and the case went to his lords, Urban lost half of what he was owed, receiving only half a kopa of groschen instead of the standard four groschen a week.
  - *Citation:* Patera, Adolf; Tadra, Ferdinand, Das Buch der Prager Malerzeche (Kniha bratrstva malířského v Praze) 1348-1527 ; vollständiger Text nebst einem kritischen Commentar (1878), p. 80 [Record #5575]. — [Primary Edition](https://www.rbmonline.cz/portal/book/669?lpage=80) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/669/81.jpg)
  - *Primary Excerpt (trans.):* "to Urban his journeyman, who worked for him for 16 weeks, he did [it] such that Urban, wanting his wages from Nicholas, could not have them in any way other than he had to sue him before his lords, and he did not want to stand before us about it in the guil..."
- **Prague painters' guild book (#5559)** (*Direct Bohemian Archival Record*, 1452 · Staré Město pražské): Brožek, a painter and burgher, confesses to hiring an apprentice and paying him extra, against the rules of the masters, for which he was previously punished and had promised to stop but ignored his promise. As a result, the masters shut down his trade.
  - *Citation:* Patera, Adolf; Tadra, Ferdinand, Das Buch der Prager Malerzeche (Kniha bratrstva malířského v Praze) 1348-1527 ; vollständiger Text nebst einem kritischen Commentar (1878), p. 73 [Record #5559]. — [Primary Edition](https://www.rbmonline.cz/portal/book/669?lpage=73) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/669/74.jpg)
  - *Primary Excerpt (trans.):* "I Brožek the painter, burgher of the Old Town of Prague, not of compulsion but voluntarily confess by this record before every living man, that my masters laid worthy faults on me, for which they had also closed my trade. And these are the faults: First, th..."
- **Prague painters' guild book (#5567)** (*Direct Bohemian Archival Record*, 1445 · Bohemia / Moravia): Master Ssycha agrees to provide Johannes, son of master Sczepanko, with a white fustian jacket, shoes, and drink-money in exchange for one year of service and training in the painter's art.
  - *Citation:* Patera, Adolf; Tadra, Ferdinand, Das Buch der Prager Malerzeche (Kniha bratrstva malířského v Praze) 1348-1527 ; vollständiger Text nebst einem kritischen Commentar (1878), p. 72 [Record #5567]. — [Primary Edition](https://www.rbmonline.cz/portal/book/669?lpage=72) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/669/73.jpg)
  - *Primary Excerpt (trans.):* "master Ssycha is bound to buy for the aforesaid Johannes son of Sczepanko a jacket of white fustian, and for a whole year to entirely provide the footwear and also drink-money which pertain to him. And the above mentioned Johannes is bound to serve him for..."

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
            <h3>Prague painters&#x27; guild book (#5575)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1461 · Bohemia / Moravia</p>
          <p>A journeyman named Urban sued his master, Lame Nicholas, for unpaid wages after working for him for sixteen weeks. Because Nicholas refused to face the guild and the case went to his lords, Urban lost half of what he was owed, receiving only half a kopa of groschen instead of the standard four groschen a week.</p>
          <blockquote class="source-quote">&ldquo;to Urban his journeyman, who worked for him for 16 weeks, he did [it] such that Urban, wanting his wages from Nicholas, could not have them in any way other than he had to sue him before his lords, and he did not want to stand before us about it in the guild. And so through th...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Patera, Adolf; Tadra, Ferdinand, Das Buch der Prager Malerzeche (Kniha bratrstva malířského v Praze) 1348-1527 ; vollständiger Text nebst einem kritischen Commentar (1878), p. 80 [Record #5575].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/669?lpage=80" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/669/81.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Prague painters&#x27; guild book (#5559)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1452 · Staré Město pražské</p>
          <p>Brožek, a painter and burgher, confesses to hiring an apprentice and paying him extra, against the rules of the masters, for which he was previously punished and had promised to stop but ignored his promise. As a result, the masters shut down his trade.</p>
          <blockquote class="source-quote">&ldquo;I Brožek the painter, burgher of the Old Town of Prague, not of compulsion but voluntarily confess by this record before every living man, that my masters laid worthy faults on me, for which they had also closed my trade. And these are the faults: First, that I hired a youth o...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Patera, Adolf; Tadra, Ferdinand, Das Buch der Prager Malerzeche (Kniha bratrstva malířského v Praze) 1348-1527 ; vollständiger Text nebst einem kritischen Commentar (1878), p. 73 [Record #5559].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/669?lpage=73" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/669/74.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Prague painters&#x27; guild book (#5567)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1445 · Bohemia / Moravia</p>
          <p>Master Ssycha agrees to provide Johannes, son of master Sczepanko, with a white fustian jacket, shoes, and drink-money in exchange for one year of service and training in the painter&#x27;s art.</p>
          <blockquote class="source-quote">&ldquo;master Ssycha is bound to buy for the aforesaid Johannes son of Sczepanko a jacket of white fustian, and for a whole year to entirely provide the footwear and also drink-money which pertain to him. And the above mentioned Johannes is bound to serve him for one whole year&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Patera, Adolf; Tadra, Ferdinand, Das Buch der Prager Malerzeche (Kniha bratrstva malířského v Praze) 1348-1527 ; vollständiger Text nebst einem kritischen Commentar (1878), p. 72 [Record #5567].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/669?lpage=72" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/669/73.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Thomas Cooper's bio mentions 'Easter wages' instead of 'winter wages', and Heinz Fair's card claims he will 'pay a stranger' despite offering no coin in the quest.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Heinz Fair (`kkut_man_384`) | saddler | villager_or_trade (~364g): headwear: Headscarf | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |
| **target** | Thomas Cooper (`kkut_man_351`) | saddler | burgher (~408g): clothes: Leather apron; bareheaded | **`UPDATE_BIO`** | Bio, appearance, and schedule checked. |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[BLOCKER] L01** (reward_world) at `npc_quest_text.objective` (P1.08, P6.18, P6.21): The quest dialogue constantly references Henry collecting the boy's wages (coin) and an apprentice's jacket, and the source notes mention the journeyman as a third soul who receives them. However, the journeyman is missing from the cast, the objective is 'Collect the purse and coin', but mechanically Henry only retrieves the `purse` (`reward_groschen=0`). Henry hands the purse to Heinz Fair, and the coin/jacket vanish into the void without Heinz acknowledging receiving them.
  - **Option 1:** Add the journeyman (Heinz Bauer) as a third cast member and split the hand-in: Henry gives the purse to Heinz Fair, and the coin/jacket to the journeyman.
  - **Option 2:** Rewrite the dialogue so Henry only retrieves the pattern purse for Heinz Fair, and Thomas agrees to pay the boy directly offscreen, removing all references to Henry carrying the coin/jacket.
- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.pay` (P5.12, P5.17): On the `pay` branch, Henry pays 30 groschen out of his own pocket to cover the ruined saddle-trees. Thomas then hands over the purse and the wages. But Henry receives no mechanical reimbursement from Heinz Fair (`reward_groschen=0`, `reward_class=(empty)`), meaning Henry permanently loses 30 groschen just to solve a dispute between two saddlers for a 'thanks'.
  - **Option 1:** Remove the `pay` branch entirely, as Henry has no reason to pay a master saddler's business debts out of pocket.
  - **Option 2:** Change the `pay` branch so Henry simply bribes Thomas (e.g., 10 groschen) to hand over the purse, ignoring the wages.
  - **Option 3:** Have Heinz Fair reimburse Henry the 30 groschen upon hand-in by adding `reward_groschen=30` to the quest mechanics.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MINOR] L03** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.greet_owed` (P6.14, P6.20): Heinz Fair's `greet_owed` ('Has Thomas Cooper handed over my pattern purse and the boy's wages yet? That barricaded shop of his is a stain on the guild's honour!') plays both when Henry first returns to broker the compromise, AND when Henry returns with the purse. Repeating this aggressive line immediately after agreeing to the compromise is jarring.
  - *Proposed Rewrite:* "Well? Have you settled the matter with Thomas Cooper?"
- **[MINOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_man_384].card` (npc_person.card): Heinz Fair's card says 'you will pay a stranger to fetch it', but in the quest he explicitly states he has no coin to spare and only offers information/thanks (`reward_groschen=0`).
  - *Proposed Bio Update:* "You speak slowly and deliberately, resting your heavy hands on your belt. You never raise your voice, letting your absolute certainty do the work. You need a lent leather pattern purse recovered from Thomas Cooper, who is withholding it, and you will ask a stranger to fetch it along with the half a threescore groschen Thomas owes a crippled journeyman, offering your gratitude and answers in return. When someone asks what troubles you, you name Thomas Cooper and his refusal to pay. You are also entirely sick of your brother John complaining about his share of your father's land."
- **[POLISH] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_man_351].long_bio` (npc_person.long_bio): Thomas Cooper's long_bio states he 'refused to pay his Easter wages', but the quest dialogue (and Heinz Fair) explicitly refers to 'winter wages'.
  - *Proposed Bio Update:* "Thomas Cooper rises at first light in his household at leflirska2, breaking his fast with a heel of bread before crossing the yard to his shop outside. He is a master saddler in Kuttenberg, sharp with his tools and sharper with his ledgers. Through the morning, he measures hides, cuts patterns, and drives his awl with precise, practiced motions. At midday, he inspects the work of any hands he has hired, checking for wasted leather or sloppy stitching. He works until the light fails, counting the day's takings before returning to his bed. He answers to no one but himself, a point of pride that dictates his every waking hour. His greatest trouble is a bitter dispute with the guild elder, Heinz Fair. Sixteen weeks ago, just after Martinmas, Thomas hired young Heinz Bauer as a journeyman. Midway through the term, the boy ruined a costly saddle-tree. Thomas, furious at the waste of good wood, accused Bauer of drinking away his time and refused to pay his winter wages, offering only a fustian jacket and shoes. Heinz Fair took the ... his arms defensively, especially when challenged on his prices or his refusal to obey the elder. He is vain about his independence and his ability to win large contracts, but deeply frightened of ending up under another man's thumb, be it his father's or the guild's. He will never admit that his refusal to pay young Bauer might be driven by the same spite he accuses Heinz Fair of harbouring."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Heinz Fair"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Thomas Cooper"]
    Target -- "persuade" --> TurnIn["Return to Heinz Fair"]
    Target -- "threaten" --> TurnIn["Return to Heinz Fair"]
    Target -- "pay" --> TurnIn["Return to Heinz Fair"]
    Target -- "broker" --> Apology["Heinz Fair: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Phantom coin mentioned but not mechanically handled. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Phantom coin mentioned but not mechanically handled. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Phantom coin mentioned but not mechanically handled. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Phantom coin mentioned but not mechanically handled. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 30 groschen | **BROKEN** | Henry pays 30 groschen out of pocket for zero reward, and the wages vanish. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **BROKEN** | Henry brokers a deal involving a jacket and coin, but mechanically only retrieves the purse, and the repeated `greet_owed` breaks conversational flow. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Heinz Fair | `kkut_man_384` | Kuttenberg | `(2920.7, 849.9, 65.2)` | `#player:SetWorldPos({x=2920.7, y=849.9, z=65.2})` |
| **target** | Thomas Cooper | `kkut_man_351` | Kuttenberg | `(3202.5, 673.6, 51.1)` | `#player:SetWorldPos({x=3202.5, y=673.6, z=51.1})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Heinz Fair):** *"Are you looking for work, lad? I have a matter that needs a stranger's hand."*
2. **Pick Choice:** `"You said you had a matter for a stranger. What kind of matter?"` → **Henry:** *"You said you had a matter for a stranger. What kind of matter?"*
3. **Heinz Fair:** *"Thomas Cooper owes a crippled journeyman his winter wages. He barricades his shop and holds onto the red leather pattern purse I lent him, mocking my authority. Get them back, and you'll have my thanks and answers to whatever you ask."*
4. **Pick Choice:** `"What does this pattern purse look like?"` → **Henry:** *"What does this pattern purse look like?"*
5. **Heinz Fair:** *"It has my father's stamp pressed into the leather. A man who holds onto another master's pattern is spitting in the eye of the whole fellowship."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Heinz Fair:** *"Good. You'll find Thomas by day in the marketplace, right by the pillory. It's only a short walk to the east from this door."*
8. **HUD Objective:** `Collect the purse and coin from Thomas Cooper.`
9. **Journal Entry:** *"The saddler Heinz Fair sent me to collect a pattern purse and a journeyman's wages from Thomas Cooper. I should find him at his shop."*
10. **Pick Choice:** `"Heinz Fair sent me for his pattern purse and the journeyman's wages."` → **Henry:** *"Heinz Fair sent me for his pattern purse and the journeyman's wages."*
11. **Thomas Cooper:** *"That boy drank at the bench and split two seasoned saddle-trees! Tell Heinz Fair I'll return his pattern purse and give the lad a warm apprentice's jacket with half the coin if the elder admits ruined timber comes off a man's pay."*
12. **Pick Choice:** `"The elder says you owe the boy his winter wages. Give me the purse and the coin."` → **Henry:** *"The elder says you owe the boy his winter wages. Give me the purse and the coin."*
13. **Thomas Cooper:** *"Fine, take the blasted purse and the coin. I have better things to do than argue with the elder's lackeys."*
14. **Journal Entry:** *"I have the purse from Thomas Cooper. I should take it back to Heinz Fair."*
15. **Opening Greeting (Heinz Fair):** *"Has Thomas Cooper handed over my pattern purse and the boy's wages yet? That barricaded shop of his is a stain on the guild's honour!"*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Heinz Fair:** *"You've done the guild a service, lad. I don't have coin to spare, but you have my thanks. Whatever you want to know, you've only to ask me."*
18. **Journal Entry:** *"I managed to talk Thomas Cooper into handing over the purse and the wages. I returned them to Heinz Fair, who was pleased to have the guild's honour restored."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You said you had a matter for a stranger. What k…"` → `"I'll help you."` → `"Heinz Fair sent me for his pattern purse and the…"` → `"The elder says you owe the boy his winter wages.…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You said you had a matter for a stranger. What k…"` → `"What does this pattern purse look like?"` → `"I'll help you."` → `"Heinz Fair sent me for his pattern purse and the…"` → `"The elder says you owe the boy his winter wages.…"` → `"Heinz Fair sent me for his pattern purse and the…"` → `"Hand over the purse and the boy's coin before I …"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You said you had a matter for a stranger. What k…"` → `"What does this pattern purse look like?"` → `"I'll help you."` → `"Heinz Fair sent me for his pattern purse and the…"` → `"Hand over the purse and the boy's coin before I …"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 30 groschen)*: `"You said you had a matter for a stranger. What k…"` → `"What does this pattern purse look like?"` → `"I'll help you."` → `"Heinz Fair sent me for his pattern purse and the…"` → `"Here are thirty groschen from my own pouch to cl…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"You said you had a matter for a stranger. What k…"` → `"What does this pattern purse look like?"` → `"I'll help you."` → `"Heinz Fair sent me for his pattern purse and the…"` → `"What if Heinz Fair accepts your terms: half the …"` → `"Thomas says the boy split two seasoned saddle-tr…"` → `"Heinz Fair heard about the split saddle-trees an…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You said you had a matter for a stranger. What k…"` → `"What does this pattern purse look like?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 3888b7f1c905
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 3888b7f1c905 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 3888b7f1c905 --all-paths
```

