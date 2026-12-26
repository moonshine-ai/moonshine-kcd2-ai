# Blind Pride (`b2e598e6c245`) — Score: **88.2 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Holy Jest* (`what-does-the-mouse-eat`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P4_SHIP_READY` | **Paths Walked**: `4` (`19/39` scripted sequences covered)
- **Follows**: `21afed4cdb2c` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** An exceptional adaptation of the 'Holy Jest'/'A Beggar's Heart' storyline. The scene brilliantly overrides the standard `beat` quest mechanics to deliver a 3-round theological disputation, using the `counsel` system to arm Henry with actual patristic citations. The character voices are spot-on, and the resolution is deeply satisfying. A few minor polish issues with journal length and UI prompt text, but otherwise gold-standard.

**Player Experience:** Players will feel deeply engaged by the intellectual and emotional payoff. Instead of a standard fistfight, they use medieval theology to dismantle a rigid clerk's trauma-induced worldview, leading to a touching reconciliation. The integration of real scholastic arguments makes the world feel incredibly authentic.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **17.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **30.0** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.7** | 20.0 |
| **Overall Quality Score** | **88.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | The plot causality is airtight. The progression from seeking counsel to structured debate naturally leads to Benesh's emotional breakthrough. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Information is strictly gated. Henry only knows the theological arguments after speaking with Brother Thomas, and the skip-optional-exposition paths correctly maintain context. |
| **Voice & Journal Fluency** | **4 / 5** | Dialogue is phenomenal and highly character-specific. The score is held back only by overly long UI prompts and journal entries that exceed the 13-33 word micro-quest limit, plus one minor typo referring to Benesh as a priest. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Perfectly captures the deeply Christian, scholastic worldview of 15th-century Bohemia. The resolution emphasizes forgiveness and the sanctity of everyday life without feeling modern. |
| **Fun, Stakes & Agency** | **5 / 5** | A highly rewarding intellectual 'boss fight' that resolves a long-running character arc with emotional resonance rather than violence. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Beggar's Heart*) | **`SYMPATHETIC`** | The quest wisely condenses the source story, skipping the mouse/host debate to focus on the emotional core: Benesh's heartbreak and reconciliation with Ellen. Translating the physical `beat` requirement into a structured theological debate is an inspired, sympathetic adaptation of the mechanics. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | Flawless integration of primary historical sources. Brother Thomas's citations of Augustine, Peter Lombard, and scriptural verses accurately reflect the 1403 curriculum, and Benesh's initial Tertullian-inspired misogyny perfectly captures period ascetic extremism. |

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

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`9` issues)

- **[MINOR] L08** (narrative_sense) at `npc_quest_lines.log_target_dead` (P3.08): Log incorrectly refers to Benesh as a 'young priest', but he is only a clerk/assistant.
  - *Proposed Rewrite:* "Benesh died before I could speak to him. Father Dominic will have to accept that his clerk's pride died with him."
- **[POLISH] L09** (narrative_sense) at `npc_quest_lines.greet_owed` (P1.36): Dominic asks if Henry confronted him 'in the vestry', contradicting the 'churchyard' instructions from agreed.
  - *Proposed Rewrite:* "Bless yourself, my son. Have you confronted Benesh about his mother's untruths yet?"
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence is empty, missing a chance to hook the player.
  - *Proposed Rewrite:* "Ah, Henry. Come here a moment. I need a word with you, quietly."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses generic fallback `opener` instead of reacting to the giver's hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look worried, Father. How is Benesh?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_text.log_started` (npc_quest_text.log_started): Journal entry is long (53 words; `bible.md` §3.2 micro-quest target is 13–33 words). — Journal entry is long (53 words) and violates the 13-33 word micro-quest target.
  - *Current:* "Father Dominic can't out-argue Benesh, who has his mother's texts by heart. He wants me to persuade the young clerk that Klara lied about Ellen and that marriage is a holy estate. Brother Thomas, who keeps the Abbot's door at Sedletz, can give me the chapter and verse; Benesh is about the church."
  - *Proposed Rewrite:* "Father Dominic wants me to persuade his clerk Benesh that his mother lied about Bald Ellen. Brother Thomas at Sedletz can give me the scriptural arguments I need."
- **[POLISH] M04** (voice_fluency) at `npc_quest_lines.log_completed_persuaded` (npc_quest_lines.log_completed_persuaded): Journal entry is long (60 words; `bible.md` §3.2 micro-quest target is 13–33 words). — Journal entry is long (60 words) and violates the 13-33 word target.
  - *Current:* "Benesh heard me out, three objections and three answers, and owned that his mother was wrong about Ellen and that marriage is a holy estate. Then he got up off his knees and set off for Bylany to beg her to come home. I brought the news to Father Dominic, and he promised to pray for my parents until Easter."
  - *Proposed Rewrite:* "I answered Benesh's objections with scripture. He admitted his mother was wrong about Ellen and went to Bylany to bring her home. Father Dominic promised to pray for my parents."
- **[POLISH] M05** (voice_fluency) at `npc_quest_lines.log_counselled` (npc_quest_lines.log_counselled): Journal entry is long (78 words; `bible.md` §3.2 micro-quest target is 13–33 words). — Journal entry is long (78 words) and violates the 13-33 word target.
  - *Current:* "Brother Thomas laughed at a monk being asked to speak for marriage, then gave me chapter and verse: Genesis before the Fall, Christ at Cana and in Matthew, Paul to the Ephesians and the Hebrews, Augustine's three goods, Lombard's Sentences, and Paul's warning to Timothy against those who forbid it. His vows are one road to God, he says, and they make Benesh's no lesser. He wrote the chapters down for me. Now to put it to Benesh."
  - *Proposed Rewrite:* "Brother Thomas gave me chapter and verse to prove marriage is a holy estate. Now I just need to put them to Benesh."
- **[POLISH] M06** (audio_loc) at `moonshine_names_q_b2e598e6c245_holder_debate_2_sound` (moonshine_names_q_b2e598e6c245_holder_debate_2_sound): Dialogue choice prompt is very long (204 chars; concise literal prompts read cleaner in Skald menus). — Dialogue choice prompt is very long (204 chars). Literal prompts read cleaner in Skald menus.
  - *Current:* "Adam and Eve were wed before any fruit was eaten. God made her and brought her to him Himself. Marriage was made in Paradise, Benesh, not after it. If the estate were the devil's gate, God built the gate."
  - *Proposed Rewrite:* "Marriage was made in Paradise, not after the Fall."
- **[POLISH] M07** (audio_loc) at `moonshine_names_q_b2e598e6c245_holder_debate_3_sound` (moonshine_names_q_b2e598e6c245_holder_debate_3_sound): Dialogue choice prompt is very long (195 chars; concise literal prompts read cleaner in Skald menus). — Dialogue choice prompt is very long (195 chars).
  - *Current:* "A licence, no. A remedy, and a sacrament, and the Church's own word for it. The same Apostle you quote says better to marry than to burn, and he doesn't say it to the weak. He says it to Corinth."
  - *Proposed Rewrite:* "The Apostle calls it a sacrament and a remedy."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows perfectly from counsel to debate to resolution. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Maintains necessary directions to Sedletz even when optional exposition is skipped. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Journal log incorrectly refers to the clerk Benesh as a 'young priest'. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandonment logic handles cleanly. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Dominic | `kkut_additive_man_136` | Kuttenberg | `(3100.7, 962.0, 63.3)` | `#player:SetWorldPos({x=3100.7, y=962.0, z=63.3})` |
| **target** | Benesh Bell | `kkut_additive_man_17` | Kuttenberg | `(3129.0, 966.0, 0.0)` | `#player:SetWorldPos({x=3129.0, y=966.0, z=0.0})` |
| **counsel** | Brother Thomas | `ksed_man_1` | Sedletz | `(3884.2, 746.9, 28.6)` | `#player:SetWorldPos({x=3884.2, y=746.9, z=28.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Father Dominic:** *"You brought me Ellen's heart, and now I have to do something with it, and God help me, I don't know what. I have tried everything with Benesh, Henry. Kindness, Scripture, plain speaking. He out-argues me every time; he has his mother's texts by heart and more Latin than I'll ever have, and he's built a wall of them: marriage a lesser estate, affection a snare, his mother Klara a saint for saying so. I can't climb it. A stranger might, with the right stones, and I know where the stones are: Brother Thomas at Sedletz, who turned him once already. Make Benesh own that Klara was wrong about Ellen, and that a priest may bless a marriage without blushing. Do that, and I'll pray for your parents until Easter."*
3. **Pick Choice:** `"How am I to out-argue a clerk with Latin? And what has Brother Thomas to do with it?"` → **Henry:** *"How am I to out-argue a clerk with Latin? And what has Brother Thomas to do with it?"*
4. **Father Dominic:** *"You're not to out-argue him. You're to out-read him, and you can't, so borrow somebody who can. Brother Thomas keeps the Abbot's door at Sedletz; he turned Benesh once with a line of Aquinas, and he knows what Scripture and the Fathers say of marriage, that it is holy and not merely suffered. Go to him. Ask him for it chapter and verse, and carry it to Benesh. The lad will not take it from me, but he will take it from a page, and Thomas has the pages. Sedletz is east along the road, past the vineyard."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Father Dominic:** *"Bless you. Benesh is about the church, in the churchyard at his prayers when he is not at the accounts. And Sedletz is east along the road past the vineyard, if you want Brother Thomas's chapter and verse before you face him."*
7. **HUD Objective:** `Persuade Benesh that his mother was wrong about Ellen.`
8. **Journal Entry:** *"Father Dominic can't out-argue Benesh, who has his mother's texts by heart. He wants me to persuade the young clerk that Klara lied about Ellen and that marriage is a holy estate. Brother Thomas, who keeps the Abbot's door at Sedletz, can give me the chapter and verse; Benesh is about the church."*
9. **Pick Choice:** `"Brother Thomas. Your line of Aquinas did its work on Benesh Bell. I've come for more of the same, on a harder matter."` → **Henry:** *"Brother Thomas. Your line of Aquinas did its work on Benesh Bell. I've come for more of the same, on a harder matter."*
10. **Brother Thomas:** *"Did it, now. God be thanked for small victories. And you've come to a monk for more of the same on... what, exactly? Tell me what the clerk has set his face against this time."*
11. **Pick Choice:** `"Marriage. He holds it a lesser thing, a snare for the weak, and his mother a saint for saying so. What do Scripture and the Fathers say?"` → **Henry:** *"Marriage. He holds it a lesser thing, a snare for the weak, and his mother a saint for saying so. What do Scripture and the Fathers say?"*
12. **Brother Thomas:** *"Marriage. You've walked to Sedletz to ask a man in a cowl to speak up for marriage. Forgive me, Henry, but God has a sense of humour, and tell Benesh I said so. All right. It's a long answer, so I'll set the heads of it down on paper for you to carry; but hear it first, so you can say it as your own."*
13. **Pick Choice:** `"Go on, Brother."` → **Henry:** *"Go on, Brother."*
14. **Brother Thomas:** *"He has read half his books and shut the other half. Start at the beginning. In the beginning God made them male and female, and said it is not good for man to be alone: Genesis, the second chapter, before any sin was in the world. Marriage was instituted in Paradise, not in the Fall."*
15. **Pick Choice:** `"Go on, Brother."` → **Henry:** *"Go on, Brother."*
16. **Brother Thomas:** *"Then Our Lord. What God hath joined together, let no man put asunder: Matthew, the nineteenth. And He worked His first miracle at a wedding, at Cana. The Apostle calls it a great sacrament, in Christ and the Church: Ephesians, the fifth. And the Hebrews, the thirteenth: marriage is honourable in all, and the bed undefiled."*
17. **Pick Choice:** `"Go on, Brother."` → **Henry:** *"Go on, Brother."*
18. **Brother Thomas:** *"If he wants a Father, give him Augustine, On the Good of Marriage: three goods, faith, children and the sacrament. If he wants a Master, Peter Lombard, the fourth book of the Sentences: a duty before the Fall and a remedy after it. And if his mother taught him to forbid it, tell him Paul wrote to Timothy that forbidding marriage is a doctrine of devils."*
19. **Pick Choice:** `"Go on, Brother."` → **Henry:** *"Go on, Brother."*
20. **Brother Thomas:** *"I took vows, and I don't regret them; they are one road to God. They do not make his a lesser road. And say it yourself, not as my messenger. He'll hear it better from a man on the same road as him than from one who turned off it at the gate. Here, the notes; the chapters are on them, so you needn't trust your memory."*
21. **Pick Choice:** `"Father Dominic sent me. We need to talk about Bald Ellen, and the lies your mother told about her."` → **Henry:** *"Father Dominic sent me. We need to talk about Bald Ellen, and the lies your mother told about her."*
22. **Benesh Bell:** *"How dare you speak of my mother! She was a saint, and that woman was a temptation sent to ruin me. I won't hear another word of this!"*
23. **Pick Choice:** `"Leave Ellen out of it a moment. Let's talk about marriage itself, Benesh. You hold it a lesser thing. I say God made it good, and I'll stand here and argue it."` → **Henry:** *"Leave Ellen out of it a moment. Let's talk about marriage itself, Benesh. You hold it a lesser thing. I say God made it good, and I'll stand here and argue it."*
24. **Benesh Bell:** *"Lesser is the Apostle's own word, not mine. He that giveth his virgin in marriage doeth well, but he that giveth her not doeth better. Virginity is the most holy estate in God's eyes; everything else is a falling short of it. My mother lived so after my father died, and she was right to."*
25. **Pick Choice:** `"Better and well are not holy and sinful. The same Apostle says the man who marries does well. A higher road doesn't make the lower one a ditch."` → **Henry:** *"Better and well are not holy and sinful. The same Apostle says the man who marries does well. A higher road doesn't make the lower one a ditch."*
26. **Henry:** *"First Corinthians, the seventh chapter: if thou take a wife, thou hast not sinned. And the Hebrews, the thirteenth: marriage is honourable in all, and the bed undefiled. Honourable, Benesh. In all."*
27. **Benesh Bell:** *"...Honourable in all. I know the verse. I have read past it a hundred times. Very well: the estate is honourable. That does not make Ellen's coming to my door the work of God rather than the other one."*
28. **Benesh Bell:** *"Then take the first marriage of all. Eve was made for Adam and led him straight to the fruit. Woman is the gate by which the devil came in; my mother had that from Tertullian, and she was not wrong. Ellen was that gate, for me."*
29. **Pick Choice:** `"Adam and Eve were wed before any fruit was eaten. God made her and brought her to him Himself. Marriage was made in Paradise, Benesh, not after it. If the estate were the devil's gate, God built the gate."` → **Henry:** *"Adam and Eve were wed before any fruit was eaten. God made her and brought her to him Himself. Marriage was made in Paradise, Benesh, not after it. If the estate were the devil's gate, God built the gate."*
30. **Henry:** *"Genesis, the second chapter: it is not good for man to be alone; I will make him a help like unto himself. And the Lord brought her to the man. Before the serpent, before the Fall. Lombard says it in the fourth book of the Sentences: a duty before sin, a remedy after. You've read Lombard."*
31. **Benesh Bell:** *"I have read Lombard. ...Officium ante peccatum. Before sin. Yes. I had that page by heart at twelve, and she told me what it meant, and what she told me is not what it says. Go on. You've one more wall to climb."*
32. **Benesh Bell:** *"Then here is the last of it, and it's the one she would put to you. Carnal thoughts are sin. Marriage is a licence to think them. The Apostle says it is good for a man not to touch a woman, and I have not, and I will not, and no page of yours will make my body holy."*
33. **Pick Choice:** `"A licence, no. A remedy, and a sacrament, and the Church's own word for it. The same Apostle you quote says better to marry than to burn, and he doesn't say it to the weak. He says it to Corinth."` → **Henry:** *"A licence, no. A remedy, and a sacrament, and the Church's own word for it. The same Apostle you quote says better to marry than to burn, and he doesn't say it to the weak. He says it to Corinth."*
34. **Henry:** *"First Corinthians seven again: it is better to marry than to burn. Augustine, On the Good of Marriage: three goods, faith, children, the sacrament. The Apostle to the Ephesians: a great sacrament, in Christ and the Church. And Paul to Timothy, the fourth chapter: in the last times some shall depart from the faith, forbidding to marry. He calls it a doctrine of devils, Benesh. Your mother forbade it. Which of them was wrong, the Apostle or Klara?"*
35. **Benesh Bell:** *"Genesis before the Fall. Hebrews thirteen. I know those pages; I have known them since I was a boy, and I read past them every time because she told me to. A doctrine of devils. God forgive me. God forgive her. She was afraid, and she made me afraid, and she called it holiness. Ellen was not a temptation but a blessing, and I sent her into the mud for it. No more waiting on God to do my walking for me. She is at Bylany, you said. Then I am going to Bylany, now, as I stand, and I will beg her on my knees to come home. Tell Father Dominic he was right, and that I shall say so to his face when I am back, with her, God willing."*
36. **Opening Greeting (Father Dominic):** *"Bless yourself, my son. Have you confronted Benesh in the vestry about his mother's untruths yet?"*
37. **Pick Choice:** `"It's done. He admitted his mother was wrong about Ellen, and he's gone to Bylany himself to bring her home."` → **Henry:** *"It's done. He admitted his mother was wrong about Ellen, and he's gone to Bylany himself to bring her home."*
38. **Father Dominic:** *"Praise be! If he has finally spoken the truth aloud, there's hope for his soul yet. As I promised, my prayers are yours until Easter."*
39. **Journal Entry:** *"Benesh heard me out, three objections and three answers, and owned that his mother was wrong about Ellen and that marriage is a holy estate. Then he got up off his knees and set off for Bylany to beg her to come home. I brought the news to Father Dominic, and he promised to pray for my parents until Easter."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Brother Thomas. Your line of Aquinas did its wor…"` → `"Marriage. He holds it a lesser thing, a snare fo…"` → `"Go on, Brother."` → `"Go on, Brother."` → `"Go on, Brother."` → `"Go on, Brother."` → `"Father Dominic sent me. We need to talk about Ba…"` → `"Leave Ellen out of it a moment. Let's talk about…"` → `"Better and well are not holy and sinful. The sam…"` → `"Adam and Eve were wed before any fruit was eaten…"` → `"A licence, no. A remedy, and a sacrament, and th…"` → `"It's done. He admitted his mother was wrong abou…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm sorry, Father, but Benesh is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"How am I to out-argue a clerk with Latin? And wh…"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest b2e598e6c245
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest b2e598e6c245 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest b2e598e6c245 --all-paths
```

