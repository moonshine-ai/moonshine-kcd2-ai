# A Beggar's Heart (`21afed4cdb2c`) — Score: **70.3 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Holy Jest* (`what-does-the-mouse-eat`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `8` (`15/23` scripted sequences covered)
- **Follows**: `1b754e7e1163` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest provides a strong, emotionally grounded bridge in the 'Holy Jest' arc, capturing the mundane yet deeply human stakes of a priest trying to mend his stubborn clerk's broken heart. The dialogue voices are excellent and the transition to the theological marriage debate is set up well. The primary issues are a major epistemic leak in the starting journal (revealing information hidden behind an optional dialogue node), a missing inventory item for the promised relic reward, and a minor anachronism regarding travel time.

**Player Experience:** Players will appreciate the quiet shift from the comedic tone of the previous quest into a poignant, character-driven errand. The interactions feel genuinely sympathetic, and the ability to lie or withhold the truth from the priest offers satisfying moral latitude.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **15.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **70.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The causality is clear and the character motivations are thoroughly believable. Deducting slightly because a beggar being bribed to reveal her deepest romantic secret is mechanically functional but mildly abrupt. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | There is a major epistemic leak: the `log_started` journal entry explicitly mentions the mother's lies, which Henry only learns if he selects the optional `more_2` dialogue path. If the player skips straight to `accept`, Henry magically knows this backstory in his journal. Furthermore, Henry's lie option is overly prescient. |
| **Voice & Journal Fluency** | **5 / 5** | Excellent character voices. Father Dominic's compassionate but exasperated tone and Ellen's dignified sorrow both shine. The dialogue avoids modern phrasing completely. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Overall world texture is great, but includes a minor slip against the Bible rules by using 'an hour or two's walk' to describe travel distance. |
| **Fun, Stakes & Agency** | **4 / 5** | It is a simple fetch-information quest, but it is elevated by having real human stakes. The player feels invested in the outcome because the characters' grief feels genuine. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Beggar's Heart*) | **`SYMPATHETIC`** | Skipping the complex 'mouse eating the host' theological debate to focus directly on Father Dominic's intervention in Benesh and Ellen's tragic romance is an excellent structural adaptation. It keeps the pacing tight while fully preserving the emotional heart and spirit of the original storyline. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | The quest beautifully sets up the impending theological debate over the estates of marriage versus virginity (rooted directly in Augustine and Peter Lombard), treating the scholastic context with authenticity and respect. |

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

### A. Requires Human Input (`1` issue)

- **[MAJOR] M03** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here is the ` — slate: "a splinter of bone in a tin case, which he holds to be a saint's and will not say which"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The dialogue explicitly promises and hands over a physical 'saint's bone' relic, but `reward_class` is empty and no item is transferred to the player's inventory.)
  - *Current text:* "Praise be, so there's still hope for the boy's heart. Here is the saint's bone I promised you."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Assign an existing miscellaneous item GUID (like a bone splinter or unlabelled relic box) to `reward_class` so the player actually receives it.
  - **Option 5:** Change the dialogue to offer a monetary reward instead (`reward_groschen=15`).
  - **Option 6:** Change the dialogue so the priest simply offers a blessing, removing the material promise.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (epistemic) at `npc_quest_text.log_started` ([P2.06] npc_quest_text.log_started): The starting log mentions that Ellen was 'driven off by his mother's lies', but Henry only learns this if he asks the optional 'And what is she to you?' question.
  - *Proposed Rewrite:* "Father Dominic asked me, under his breath, to find a beggar called Bald Ellen in Bylany, south-west of Kuttenberg, and ask whether she would ever come back. She is his clerk Benesh's old love, and the archdeacon is not to hear of it."
- **[MINOR] L03** (bible_period) at `npc_quest_lines.agreed` ([P1.08] npc_quest_lines.agreed): The priest says 'an hour or two's walk', which violates the Bible rule against using hours to measure distance or time.
  - *Proposed Rewrite:* "Bless you, lad. Take the road south-west out of the town. Bylany is the first village you come to if you keep a good pace. Ask for Bald Ellen; she keeps to the meadow past the well, and nobody there will wonder at a stranger asking after a beggar."
- **[MINOR] L04** (epistemic) at `npc_quest_lines.lie` ([P5.12] npc_quest_lines.lie): Henry's lie magically predicts Ellen's exact sentiment ('rather freeze in a ditch') without Henry having ever spoken to her.
  - *Proposed Rewrite:* "She told me she has no love left for him, and that he should leave her be."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up hook is empty, so the giver stays silently staring before opening the dialogue menu.
  - *Proposed Rewrite:* "Psst! A word with you, youngster, if you've a moment."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the generic fallback opener rather than reacting to the priest's secretive demeanor.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "What is it, Father? You look like you're hiding something."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Father Dominic"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Bald Ellen"]
    Target -- "persuade" --> TurnIn["Return to Father Dominic"]
    Target -- "pay" --> TurnIn["Return to Father Dominic"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows beautifully with all exposition acquired. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Henry's starting journal entry documents Benesh's mother's lies, which Henry was never told in this path. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Fallback to paying works mechanically and narratively. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 3 groschen | **PASS** | Provides a clean alternative for non-persuasive players. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **MINOR_ISSUES** | Henry guesses Ellen's exact phrasing ('freeze in a ditch') before ever visiting her. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Correctly penalizes the player for withholding the truth, with excellent dialogue from the priest. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | Appropriately grim ending that fits the world's tone. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandonment handler. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Dominic | `kkut_additive_man_136` | Kuttenberg | `(3100.7, 962.0, 63.3)` | `#player:SetWorldPos({x=3100.7, y=962.0, z=63.3})` |
| **target** | Bald Ellen | `kbyl_woman_17` | Bylany | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Father Dominic:** *"Keep your voice down, lad. My clerk Benesh pines for his old love, Bald Ellen, now begging in Bylany. Ask if she would ever return. I daren't go myself, lest the archdeacon asks questions. I can offer a holy relic, a saint's bone."*
3. **Pick Choice:** `"Who is this woman, Father?"` → **Henry:** *"Who is this woman, Father?"*
4. **Father Dominic:** *"A beggar. Bald Ellen, they call her in Bylany. She had a name here once, and a man who loved her, and she lost both through no fault of her own. I want to know whether she would ever come back to Kuttenberg."*
5. **Pick Choice:** `"And what is she to you?"` → **Henry:** *"And what is she to you?"*
6. **Father Dominic:** *"Nothing to me. Everything to Benesh. He loved her, before he gave himself to the parish accounts and his mother's prayers, and his mother Klara drove her off with lies; told the poor girl Benesh himself wanted her gone. He has been nursing a broken heart ever since, and he'd sooner die than let me mend it. I can't move him. But if I knew her heart, I'd have somewhere to start."*
7. **Pick Choice:** `"I'll go to Bylany and ask her, Father. Quietly."` → **Henry:** *"I'll go to Bylany and ask her, Father. Quietly."*
8. **Father Dominic:** *"Bless you, lad. Take the road south-west out of the town. Bylany is the first village you come to, an hour or two's walk at a good pace. Ask for Bald Ellen; she keeps to the meadow past the well, and nobody there will wonder at a stranger asking after a beggar."*
9. **HUD Objective:** `Ask Bald Ellen if she would return.`
10. **Journal Entry:** *"Father Dominic asked me, under his breath, to find a beggar called Bald Ellen in Bylany, south-west of Kuttenberg, and ask whether she would ever come back. She is Benesh's old love, driven off by his mother's lies, and the archdeacon is not to hear of it."*
11. **Pick Choice:** `"Father Dominic sent me. He wants to know if you would ever return to Kuttenberg."` → **Henry:** *"Father Dominic sent me. He wants to know if you would ever return to Kuttenberg."*
12. **Bald Ellen:** *"I'd rather freeze in a ditch than go near the man who had me banished. Tell Father Dominic I'm staying right here."*
13. **Pick Choice:** `"The priest thinks you still love Benesh. Don't let pride keep you freezing in a ditch."` → **Henry:** *"The priest thinks you still love Benesh. Don't let pride keep you freezing in a ditch."*
14. **Bald Ellen:** *"God help me, I still love him. If I knew it was his mother's doing and not his, I'd return to him in an instant."*
15. **Journal Entry:** *"Standing in the mud of Bylany, Bald Ellen confessed that she would return to Kuttenberg in an instant if she knew Benesh had not ordered her away."*
16. **Opening Greeting (Father Dominic):** *"Walk steadfast, my son. Were you able to find that beggar Ellen in Bylany and ask her what we discussed?"*
17. **Pick Choice:** `"She still loves him and would return if she knew he didn't banish her."` → **Henry:** *"She still loves him and would return if she knew he didn't banish her."*
18. **Father Dominic:** *"Praise be, so there's still hope for the boy's heart. Here is the saint's bone I promised you."*
19. **Father Dominic:** *"You brought me Ellen's heart, and now I have to do something with it, and God help me, I don't know what. I have tried everything with Benesh, Henry. Kindness, Scripture, plain speaking. He out-argues me every time; he has his mother's texts by heart and more Latin than I'll ever have, and he's built a wall of them: marriage a lesser estate, affection a snare, his mother Klara a saint for saying so. I can't climb it. A stranger might, with the right stones, and I know where the stones are: Brother Thomas at Sedletz, who turned him once already. Make Benesh own that Klara was wrong about Ellen, and that a priest may bless a marriage without blushing. Do that, and I'll pray for your parents until Easter."*
20. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
21. **Father Dominic:** *"Bless you. Benesh is about the church, in the churchyard at his prayers when he is not at the accounts. And Sedletz is east along the road past the vineyard, if you want Brother Thomas's chapter and verse before you face him."*
22. **Journal Entry:** *"I told Father Dominic the truth about Ellen and he gave me a bone splinter in a tin case as thanks."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"Father Dominic sent me. He wants to know if you …"` → `"The priest thinks you still love Benesh. Don't l…"` → `"She still loves him and would return if she knew…"` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Who is this woman, Father?"` → `"And what is she to you?"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"Father Dominic sent me. He wants to know if you …"` → `"The priest thinks you still love Benesh. Don't l…"` → `"Here's a few groschen. Now tell me the truth."` → `"She still loves him and would return if she knew…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 3 groschen)*: `"Is there anything I can help you with?"` → `"Who is this woman, Father?"` → `"And what is she to you?"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"Father Dominic sent me. He wants to know if you …"` → `"Here's a few groschen. Now tell me the truth."` → `"She still loves him and would return if she knew…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Who is this woman, Father?"` → `"And what is she to you?"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"She told me she'd rather freeze in a ditch than …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Who is this woman, Father?"` → `"And what is she to you?"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"Father Dominic sent me. He wants to know if you …"` → `"The priest thinks you still love Benesh. Don't l…"` → `"I found her, but what she told me is none of you…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"I have some bad news, Father. Bald Ellen is dead…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Who is this woman, Father?"` → `"And what is she to you?"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 21afed4cdb2c
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 21afed4cdb2c --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 21afed4cdb2c --all-paths
```

