# Blind Pride (`b2e598e6c245`) — Score: **76.3 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Holy Jest* (`what-does-the-mouse-eat`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `5` (`20/40` scripted sequences covered)
- **Follows**: `21afed4cdb2c` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** A masterfully written quest that brilliantly adapts the 'A Beggar's Heart' source story into a rigorous and deeply human three-round theological disputation. The dialogue perfectly wields authentic medieval scholarship (Augustine, Lombard, Aquinas) to resolve a poignant character conflict. The only notable flaws are technical: the assigned engine souls for Benesh and Dominic severely clash with their personas (a parish clerk wearing a miner's hat, and a priest loitering at a grave robber's home), and Benesh promises a physical travel action that violates his permanent static routine.

**Player Experience:** Players will find this quest highly satisfying. After receiving the hook, they journey to Sedletz to gather theological ammunition, then engage in a fantastic battle of wits with the rigid clerk, dismantling his mother's toxic teachings verse by verse. The emotional payoff is excellent, though immersion will take a hit if they notice Benesh is dressed as a miner with a military sword.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.7** | 20.0 |
| **Overall Quality Score** | **76.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | The custom `counsel` and `debate` override of the `beat` mechanic works flawlessly. The stakes are deeply personal and elegantly resolved. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Immaculate. If the player skips the optional `more` question, Father Dominic cleanly supplies the location of Brother Thomas in the `agreed` node. Conversational stitching is fluid. |
| **Voice & Journal Fluency** | **5 / 5** | Flawless KCD2 voice. Henry's past-tense journals are wry and precise, the monks sound appropriately educated, and the gallows-humor giver-dead log is excellent. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Historically and theologically brilliant, but loses a point because Benesh promises an immediate physical journey to Bylany that his static engine schedule cannot support. |
| **Fun, Stakes & Agency** | **5 / 5** | The three-round debate against Benesh's deeply held, traumatically instilled beliefs makes for a uniquely compelling and satisfying non-violent resolution. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Beggar's Heart*) | **`SYMPATHETIC`** | The pacing adaptation to skip the mice and wasp beats in favor of directly resolving Benesh's mother-induced trauma via a theological disputation perfectly preserves the spirit, emotional core, and redemptive arc of the source story. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Exceptional integration of authentic scholastic sources. Brother Thomas and Henry accurately cite Augustine's De bono coniugali, Peter Lombard's Sententiae (officium ante peccatum, remedium post peccatum), and the Pauline epistles, directly refuting Benesh's historically accurate weaponization of Tertullian and 1 Corinthians. |

**Documented Scope / Pacing Adaptations:**
- Intentional stage skip for pacing: the sacristy mice eating the consecrated host (Aquinas ST III q. 80 a. 3) and the wasp-in-the-chalice beat from `stories.md` were deliberately omitted because the four-part 'Holy Jest' arc was already substantial; jumping directly from 'Letter of the Law' into Father Dominic's concern for Benesh's lonely heart and Bald Ellen in Bylany preserves the spirit and emotional core of the story.
- In 'Blind Pride', the `beat` quest kind is intentionally overridden with a three-round theological disputation on the goodness of marriage (armed with chapter-and-verse notes from Brother Thomas at Sedletz) rather than a literal fistfight, culminating in Benesh and Ellen's reconciliation rather than debating St. Anne's three husbands (which is carried by 'Water From a Stone').

**Primary Historical Sources & Citations** *(Live on `kcd2.moonshine.ai/quests/holy-jest.html`)*:
- **Augustine, De bono coniugali & Peter Lombard, Sententiae IV, dist. 26** (*Primary Period Work / Event*, 401 & c. 1155 · Core curriculum of Charles University & Cistercian studia): The exact patristic and scholastic texts Brother Thomas writes down for Henry in 'Blind Pride' to refute Benesh's misreadings of 1 Corinthians 7 and Tertullian: marriage was instituted by God in Paradise as a duty before the Fall and blessed as a sacrament and remedy after it, while forbidding marriage is condemned in 1 Timothy 4:1–3.
  - *Citation:* Augustine of Hippo, De bono coniugali (401 CE), §§3–24 (proles, fides, sacramentum); Peter Lombard, Libri IV Sententiarum (c. 1155), Lib. IV, dist. 26, c. 1–2 ('officium ante peccatum, remedium post peccatum'). — [Primary Edition](https://www.newadvent.org/fathers/1309.htm)
- **Thomas Aquinas, Summa Theologiae III, q. 80, a. 3 ad 3 ('Whether a mouse or brute animal eating the consecrated host receives the Body of Christ')** (*Primary Period Work / Event*, c. 1273 · Famous medieval scholastic quaestio ('Quid sumit mus?')): Inspired the authored `stories.md` stage (deliberately skipped in-game to keep the four-part questline concise while preserving its spirit) in which a mouse nibbles a church wafer and theologians debate how the sacramental species behaves outside human reception.
  - *Citation:* Thomas Aquinas, Summa Theologiae, Tertia Pars, Quaestio 80, Articulus 3, ad 3 (c. 1273); cf. Peter Lombard, Sententiae IV, dist. 13 ('Quid sumit mus?'). — [Primary Edition](https://www.newadvent.org/summa/4080.htm#article3)
- **Consistory acts 1392–1393 and 1396–1398 (#1684)** (*14th-c. Bohemian Archival Parallel*, 1393 · Kutná Hora (Montibus Chuttnis)): 1393 Kutná Hora consistory act binding a local preacher neither to laugh nor tell fables in the pulpit — anchoring the parish quarrel that opens the four-part 'Holy Jest' storyline. (Archival summary: A preacher from Kutná Hora is made to swear under threat of imprisonment that he will stop telling fables and apocryphal stories to the people, and that he will neither laugh nor cry during his sermons.)
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 109 [Record #1684]. — [Primary Edition](https://www.rbmonline.cz/portal/book/461?lpage=109) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/461/127.jpg)
  - *Primary Excerpt (trans.):* "promised that he henceforth will not preach fables (?) or other apocryphal writings to the people, but only the gospel and holy scripture approved by holy fathers, as catholic preachers are accustomed to preach, and promised in sermons neither to laugh nor..."
- **Štítný on the estates (chess book) (#8729)** (*14th-c. Bohemian Archival Parallel*, c. 1376–1400 · Bohemia / Moravia): Tomáš Štítný's Old Czech *Knížky o hře šachové a jiné* (c. 1376–1400) explaining the thirty-fold, sixty-fold, and hundred-fold spiritual fruit of marriage, widowhood, and virginity in Bohemian lay households — the exact hierarchy Klara twisted against marriage. (Archival summary: The word of God yields thirty-fold in the hearts of the married, sixty-fold in the widowed, and a hundred-fold in the hearts of virgins.)
  - *Citation:* Šimek, František, Knížky o hře šachové a jiné (Tomáš ze Štítného) (1956), p. 62 [Record #8729]. — [Primary Edition](https://www.rbmonline.cz/portal/book/808?lpage=62) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/808/62.jpg)
  - *Primary Excerpt (trans.):* "the word of God, when it falls into good hearts of people of the married estate, brings thirty of yield, and when into good hearts of people (of) the widowed estate, then in those sixty, but in good virgin hearts the word of God can bring a hundred of yield."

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
            <h3>Augustine, De bono coniugali &amp; Peter Lombard, Sententiae IV, dist. 26</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">401 &amp; c. 1155 · Core curriculum of Charles University &amp; Cistercian studia</p>
          <p>The exact patristic and scholastic texts Brother Thomas writes down for Henry in &#x27;Blind Pride&#x27; to refute Benesh&#x27;s misreadings of 1 Corinthians 7 and Tertullian: marriage was instituted by God in Paradise as a duty before the Fall and blessed as a sacrament and remedy after it, while forbidding marriage is condemned in 1 Timothy 4:1–3.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Augustine of Hippo, De bono coniugali (401 CE), §§3–24 (proles, fides, sacramentum); Peter Lombard, Libri IV Sententiarum (c. 1155), Lib. IV, dist. 26, c. 1–2 (&#x27;officium ante peccatum, remedium post peccatum&#x27;).</span>
            <span class="source-links"><a href="https://www.newadvent.org/fathers/1309.htm" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Thomas Aquinas, Summa Theologiae III, q. 80, a. 3 ad 3 (&#x27;Whether a mouse or brute animal eating the consecrated host receives the Body of Christ&#x27;)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">c. 1273 · Famous medieval scholastic quaestio (&#x27;Quid sumit mus?&#x27;)</p>
          <p>Inspired the authored `stories.md` stage (deliberately skipped in-game to keep the four-part questline concise while preserving its spirit) in which a mouse nibbles a church wafer and theologians debate how the sacramental species behaves outside human reception.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Thomas Aquinas, Summa Theologiae, Tertia Pars, Quaestio 80, Articulus 3, ad 3 (c. 1273); cf. Peter Lombard, Sententiae IV, dist. 13 (&#x27;Quid sumit mus?&#x27;).</span>
            <span class="source-links"><a href="https://www.newadvent.org/summa/4080.htm#article3" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1392–1393 and 1396–1398 (#1684)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1393 · Kutná Hora (Montibus Chuttnis)</p>
          <p>1393 Kutná Hora consistory act binding a local preacher neither to laugh nor tell fables in the pulpit — anchoring the parish quarrel that opens the four-part &#x27;Holy Jest&#x27; storyline. (Archival summary: A preacher from Kutná Hora is made to swear under threat of imprisonment that he will stop telling fables and apocryphal stories to the people, and that he will neither laugh nor cry during his sermons.)</p>
          <blockquote class="source-quote">&ldquo;promised that he henceforth will not preach fables (?) or other apocryphal writings to the people, but only the gospel and holy scripture approved by holy fathers, as catholic preachers are accustomed to preach, and promised in sermons neither to laugh nor to cry under penalty...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 109 [Record #1684].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/461?lpage=109" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/461/127.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Štítný on the estates (chess book) (#8729)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1376–1400 · Bohemia / Moravia</p>
          <p>Tomáš Štítný&#x27;s Old Czech *Knížky o hře šachové a jiné* (c. 1376–1400) explaining the thirty-fold, sixty-fold, and hundred-fold spiritual fruit of marriage, widowhood, and virginity in Bohemian lay households — the exact hierarchy Klara twisted against marriage. (Archival summary: The word of God yields thirty-fold in the hearts of the married, sixty-fold in the widowed, and a hundred-fold in the hearts of virgins.)</p>
          <blockquote class="source-quote">&ldquo;the word of God, when it falls into good hearts of people of the married estate, brings thirty of yield, and when into good hearts of people (of) the widowed estate, then in those sixty, but in good virgin hearts the word of God can bring a hundred of yield.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Šimek, František, Knížky o hře šachové a jiné (Tomáš ze Štítného) (1956), p. 62 [Record #8729].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/808?lpage=62" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/808/62.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The textual personas and dialogue are wonderfully consistent, but the assigned physical souls are egregiously mismatched to their roles, and several 2nd-person `card` prompts are stuck referencing the first quest in this story chain.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Father Dominic (`kkut_additive_man_136`) | priest | clergy (~253g): headwear: Cleric's hood | **`RECAST_NPC`** | The parish priest's daily routine currently places him loitering at a grave robber's home all day instead of attending the church. |
| **target** | Benesh Bell (`kkut_additive_man_17`) | townsman | burgher (~352g): clothes: Merchant's coat; headwear: Miner's hat; weapons: Military sword (sword) | **`RECAST_NPC`** | A pious parish clerk should not wear a miner's hat and military sword, nor have a daily routine of milling at a shop. |
| **counsel** | Brother Thomas (`ksed_man_1`) | monk | clergy (~315g): headwear: Cleric's hood | **`UPDATE_BIO`** | His card claims he is holding Benesh's sealed letter, which contradicts the fact that Henry delivers it in the predecessor quest. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`8` issues)

- **[MAJOR] L01** (bible_period) `[fix:QUEST_TEXT]` at `npc_quest_lines.learned_yes` (npc_quest_lines.learned_yes): Benesh promises to physically go to Bylany right now ('I am going to Bylany, now, as I stand'), which violates the technical restriction that NPCs keep their permanent static schedules (his is milling in Kuttenberg). Offscreen consequences should be handled by sending word.
  - *Proposed Rewrite:* "Genesis before the Fall. Hebrews thirteen. I know those pages; I have known them since I was a boy, and I read past them every time because she told me to. A doctrine of devils. God forgive me. God forgive her. She was afraid, and she made me afraid, and she called it holiness. Ellen was not a temptation but a blessing, and I sent her into the mud for it. I must make this right. I will send a message to Bylany this very day, and beg her to forgive me and come home. Tell Father Dominic he was right, and that I shall say so to his face."
- **[MAJOR] L02** (bible_period) `[fix:QUEST_TEXT]` at `npc_quest_lines.report` (npc_quest_lines.report): Henry reports that Benesh physically left for Bylany, which clashes with the NPC's immutable schedule.
  - *Proposed Rewrite:* "It's done. He admitted his mother was wrong about Ellen, and he's sending a message to Bylany to beg her to come home."
- **[MAJOR] L03** (bible_period) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_persuaded` (npc_quest_lines.log_completed_persuaded): The journal logs Benesh's physical departure for Bylany, violating schedule constraints.
  - *Proposed Rewrite:* "Benesh heard me out and finally admitted his mother lied. He promised to send for Ellen to return, and Father Dominic promised to pray for my parents."
- **[MAJOR] L04** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[target:kkut_additive_man_17]` (npc_cast): Benesh's persona is a pious, rigid parish clerk, but his assigned soul wears a miner's hat, carries a military sword, and runs a daily milling routine at a shop.
  - *Recast / Bio Action:* "Recast Benesh Bell to a townsman or clerk soul whose physical body has no weapons or miner's hat, and whose daily routine involves sweeping or loitering at the church and vestry rather than milling at a shop."
- **[MAJOR] L05** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[giver:kkut_additive_man_136]` (npc_cast): Father Dominic is the parish priest, but his daily schedule has him loitering at a grave robber's home all day instead of the church.
  - *Recast / Bio Action:* "Recast Father Dominic to a priest soul whose daily routine actually visits the Kuttenberg church during the day and a tavern in the evening, rather than loitering at a grave robber's home."
- **[MINOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_17].card` (npc_person.card): Benesh's card is locked to the specific pending letter plot from the first quest in the chain ('Holy Jest'), making it outdated and inaccurate for this later scene.
  - *Proposed Bio Update:* "You speak quickly and tightly, rarely making eye contact with the person in front of you. You frequently cross yourself when irritated or offended. You are the strict parish clerk, struggling to uphold the dignity of the church while your superior, Father Dominic, makes jokes and drinks in the tavern. You are also terrified of a barefoot vow you made and keep delaying. When asked what is wrong, you complain bitterly about the lax morals of the Kuttenberg flock and Father Dominic's conduct."
- **[MINOR] L07** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_136].card` (npc_person.card): Father Dominic's card is locked to the missing Quaestiunculae book plot from an earlier quest in the chain, making it inaccurate for this scene.
  - *Proposed Bio Update:* "You laugh easily, speak in plain parables, and tap your belly when making a point. You are the parish priest of Kuttenberg, trying to guide a messy flock with gentle patience while managing your rigid, overly devout assistant, Benesh Bell. When asked what is wrong, you mention the challenge of keeping the peace between the common folk and Benesh's harsh demands for penance."
- **[MINOR] L08** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[ksed_man_1].card` (npc_person.card): Brother Thomas's card states he is holding Benesh's sealed letter, which contradicts the fact that Henry actually delivers it to him.
  - *Proposed Bio Update:* "You sigh frequently and speak with a weary patience, keeping your hands tucked into the sleeves of your habit. You are terrified of the coming levy because the bailiff knows your secular name, and you pray the troops ignore the monastery. You keep the abbot's door, turning away frivolous complaints from parish priests. When someone asks what troubles you, you mention the fear of the bailiff and the levy."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Father Dominic"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Counsel["Counsel: Brother Thomas"] --> Target["Benesh Bell"]
    Target -- "debate" --> TurnIn["Return to Father Dominic"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Benesh promises to walk to Bylany immediately, which violates his static daily routine constraint. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same schedule/routine contradiction on Benesh's resolution. |
| `beat_fought` | Beat Target in Fistfight (`fought`) | `fought` | — | **PASS** | Fistfighting the target triggers a delightfully pragmatic set of journals and dialogue. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Giver cleanly reacts with appropriate horror to the target's death. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Cleanly handles Henry walking away. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Dominic | `kkut_additive_man_136` | Kuttenberg | `(3129.0, 966.0, 0.0)` | `#player:SetWorldPos({x=3129.0, y=966.0, z=0.0})` |
| **target** | Benesh Bell | `kkut_additive_man_17` | Kuttenberg | `(3129.0, 966.0, 0.0)` | `#player:SetWorldPos({x=3129.0, y=966.0, z=0.0})` |
| **counsel** | Brother Thomas | `ksed_man_1` | Sedletz | `(3884.2, 746.9, 28.6)` | `#player:SetWorldPos({x=3884.2, y=746.9, z=28.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Father Dominic):** *"Henry! Over here, lad. I have need of your silver tongue."*
2. **Pick Choice:** `"You look like you're carrying the weight of the parish, Father. What's wrong?"` → **Henry:** *"You look like you're carrying the weight of the parish, Father. What's wrong?"*
3. **Father Dominic:** *"You brought me Ellen's heart, and now I have to do something with it, and God help me, I don't know what. I have tried everything with Benesh, Henry. Kindness, Scripture, plain speaking. He out-argues me every time; he has his mother's texts by heart and more Latin than I'll ever have, and he's built a wall of them: marriage a lesser estate, affection a snare, his mother Klara a saint for saying so. I can't climb it. A stranger might, with the right stones, and I know where the stones are: Brother Thomas at Sedletz, who turned him once already. Make Benesh own that Klara was wrong about Ellen, and that a priest may bless a marriage without blushing. Do that, and I'll pray for your parents until Easter."*
4. **Pick Choice:** `"How am I to out-argue a clerk with Latin? And what has Brother Thomas to do with it?"` → **Henry:** *"How am I to out-argue a clerk with Latin? And what has Brother Thomas to do with it?"*
5. **Father Dominic:** *"You're not to out-argue him. You're to out-read him, and you can't, so borrow somebody who can. Brother Thomas keeps the Abbot's door at Sedletz; he turned Benesh once with a line of Aquinas, and he knows what Scripture and the Fathers say of marriage, that it is holy and not merely suffered. Go to him. Ask him for it chapter and verse, and carry it to Benesh. The lad will not take it from me, but he will take it from a page, and Thomas has the pages. Sedletz is east along the road, past the vineyard."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Father Dominic:** *"Bless you. Benesh is about the church, in the churchyard at his prayers when he is not at the accounts. And Sedletz is east along the road past the vineyard, if you want Brother Thomas's chapter and verse before you face him."*
8. **HUD Objective:** `Persuade Benesh that his mother was wrong about Ellen.`
9. **Journal Entry:** *"Father Dominic can't out-argue Benesh on marriage. He wants me to get chapter and verse from Brother Thomas at Sedletz to prove the clerk wrong."*
10. **Pick Choice:** `"Brother Thomas. Your line of Aquinas did its work on Benesh Bell. I've come for more of the same, on a harder matter."` → **Henry:** *"Brother Thomas. Your line of Aquinas did its work on Benesh Bell. I've come for more of the same, on a harder matter."*
11. **Brother Thomas:** *"Did it, now. God be thanked for small victories. And you've come to a monk for more of the same on... what, exactly? Tell me what the clerk has set his face against this time."*
12. **Pick Choice:** `"Marriage. He holds it a lesser thing, a snare for the weak, and his mother a saint for saying so. What do Scripture and the Fathers say?"` → **Henry:** *"Marriage. He holds it a lesser thing, a snare for the weak, and his mother a saint for saying so. What do Scripture and the Fathers say?"*
13. **Brother Thomas:** *"Marriage. You've walked to Sedletz to ask a man in a cowl to speak up for marriage. Forgive me, Henry, but God has a sense of humour, and tell Benesh I said so. All right. It's a long answer, so I'll set the heads of it down on paper for you to carry; but hear it first, so you can say it as your own."*
14. **Pick Choice:** `"Go on, Brother."` → **Henry:** *"Go on, Brother."*
15. **Brother Thomas:** *"He has read half his books and shut the other half. Start at the beginning. In the beginning God made them male and female, and said it is not good for man to be alone: Genesis, the second chapter, before any sin was in the world. Marriage was instituted in Paradise, not in the Fall."*
16. **Pick Choice:** `"Go on, Brother."` → **Henry:** *"Go on, Brother."*
17. **Brother Thomas:** *"Then Our Lord. What God hath joined together, let no man put asunder: Matthew, the nineteenth. And He worked His first miracle at a wedding, at Cana. The Apostle calls it a great sacrament, in Christ and the Church: Ephesians, the fifth. And the Hebrews, the thirteenth: marriage is honourable in all, and the bed undefiled."*
18. **Pick Choice:** `"Go on, Brother."` → **Henry:** *"Go on, Brother."*
19. **Brother Thomas:** *"If he wants a Father, give him Augustine, On the Good of Marriage: three goods, faith, children and the sacrament. If he wants a Master, Peter Lombard, the fourth book of the Sentences: a duty before the Fall and a remedy after it. And if his mother taught him to forbid it, tell him Paul wrote to Timothy that forbidding marriage is a doctrine of devils."*
20. **Pick Choice:** `"Go on, Brother."` → **Henry:** *"Go on, Brother."*
21. **Brother Thomas:** *"I took vows, and I don't regret them; they are one road to God. They do not make his a lesser road. And say it yourself, not as my messenger. He'll hear it better from a man on the same road as him than from one who turned off it at the gate. Here, the notes; the chapters are on them, so you needn't trust your memory."*
22. **Pick Choice:** `"Father Dominic sent me. We need to talk about Bald Ellen, and the lies your mother told about her."` → **Henry:** *"Father Dominic sent me. We need to talk about Bald Ellen, and the lies your mother told about her."*
23. **Benesh Bell:** *"How dare you speak of my mother! She was a saint, and that woman was a temptation sent to ruin me. I won't hear another word of this!"*
24. **Pick Choice:** `"Leave Ellen out of it a moment. Let's talk about marriage itself, Benesh. You hold it a lesser thing. I say God made it good, and I'll stand here and argue it."` → **Henry:** *"Leave Ellen out of it a moment. Let's talk about marriage itself, Benesh. You hold it a lesser thing. I say God made it good, and I'll stand here and argue it."*
25. **Benesh Bell:** *"Lesser is the Apostle's own word, not mine. He that giveth his virgin in marriage doeth well, but he that giveth her not doeth better. Virginity is the most holy estate in God's eyes; everything else is a falling short of it. My mother lived so after my father died, and she was right to."*
26. **Pick Choice:** `"Better and well are not holy and sinful. The same Apostle says the man who marries does well. A higher road doesn't make the lower one a ditch."` → **Henry:** *"Better and well are not holy and sinful. The same Apostle says the man who marries does well. A higher road doesn't make the lower one a ditch."*
27. **Henry:** *"First Corinthians, the seventh chapter: if thou take a wife, thou hast not sinned. And the Hebrews, the thirteenth: marriage is honourable in all, and the bed undefiled. Honourable, Benesh. In all."*
28. **Benesh Bell:** *"...Honourable in all. I know the verse. I have read past it a hundred times. Very well: the estate is honourable. That does not make Ellen's coming to my door the work of God rather than the other one."*
29. **Benesh Bell:** *"Then take the first marriage of all. Eve was made for Adam and led him straight to the fruit. Woman is the gate by which the devil came in; my mother had that from Tertullian, and she was not wrong. Ellen was that gate, for me."*
30. **Pick Choice:** `"Adam and Eve were wed before any fruit was eaten."` → **Henry:** *"Adam and Eve were wed before any fruit was eaten."*
31. **Henry:** *"Genesis, the second chapter: it is not good for man to be alone; I will make him a help like unto himself. And the Lord brought her to the man. Before the serpent, before the Fall. Lombard says it in the fourth book of the Sentences: a duty before sin, a remedy after. You've read Lombard."*
32. **Benesh Bell:** *"I have read Lombard. ...Officium ante peccatum. Before sin. Yes. I had that page by heart at twelve, and she told me what it meant, and what she told me is not what it says. Go on. You've one more wall to climb."*
33. **Benesh Bell:** *"Then here is the last of it, and it's the one she would put to you. Carnal thoughts are sin. Marriage is a licence to think them. The Apostle says it is good for a man not to touch a woman, and I have not, and I will not, and no page of yours will make my body holy."*
34. **Pick Choice:** `"The Church calls marriage a sacrament, not a licence."` → **Henry:** *"The Church calls marriage a sacrament, not a licence."*
35. **Henry:** *"First Corinthians seven again: it is better to marry than to burn. Augustine, On the Good of Marriage: three goods, faith, children, the sacrament. The Apostle to the Ephesians: a great sacrament, in Christ and the Church. And Paul to Timothy, the fourth chapter: in the last times some shall depart from the faith, forbidding to marry. He calls it a doctrine of devils, Benesh. Your mother forbade it. Which of them was wrong, the Apostle or Klara?"*
36. **Benesh Bell:** *"Genesis before the Fall. Hebrews thirteen. I know those pages; I have known them since I was a boy, and I read past them every time because she told me to. A doctrine of devils. God forgive me. God forgive her. She was afraid, and she made me afraid, and she called it holiness. Ellen was not a temptation but a blessing, and I sent her into the mud for it. No more waiting on God to do my walking for me. She is at Bylany, you said. Then I am going to Bylany, now, as I stand, and I will beg her on my knees to come home. Tell Father Dominic he was right, and that I shall say so to his face when I am back, with her, God willing."*
37. **Opening Greeting (Father Dominic):** *"Bless yourself, my son. Have you confronted Benesh in the vestry about his mother's untruths yet?"*
38. **Pick Choice:** `"It's done. He admitted his mother was wrong about Ellen, and he's gone to Bylany himself to bring her home."` → **Henry:** *"It's done. He admitted his mother was wrong about Ellen, and he's gone to Bylany himself to bring her home."*
39. **Father Dominic:** *"Praise be! If he has finally spoken the truth aloud, there's hope for his soul yet. As I promised, my prayers are yours until Easter."*
40. **Journal Entry:** *"Benesh heard me out and finally admitted his mother lied. He set off for Bylany to beg Ellen to return, and Father Dominic promised to pray for my parents."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're carrying the weight of the …"` → `"I'll help you."` → `"Brother Thomas. Your line of Aquinas did its wor…"` → `"Marriage. He holds it a lesser thing, a snare fo…"` → `"Go on, Brother."` → `"Go on, Brother."` → `"Go on, Brother."` → `"Go on, Brother."` → `"Father Dominic sent me. We need to talk about Ba…"` → `"Leave Ellen out of it a moment. Let's talk about…"` → `"Better and well are not holy and sinful. The sam…"` → `"Adam and Eve were wed before any fruit was eaten…"` → `"The Church calls marriage a sacrament, not a lic…"` → `"It's done. He admitted his mother was wrong abou…"`
- **`beat_fought`** (Beat Target in Fistfight (`fought`)): `"You look like you're carrying the weight of the …"` → `"How am I to out-argue a clerk with Latin? And wh…"` → `"I'll help you."` → `"I had to knock him to the floor, but he won't be…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're carrying the weight of the …"` → `"I'll help you."` → `"I'm sorry, Father, but Benesh is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're carrying the weight of the …"` → `"How am I to out-argue a clerk with Latin? And wh…"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest b2e598e6c245
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest b2e598e6c245 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest b2e598e6c245 --all-paths
```

