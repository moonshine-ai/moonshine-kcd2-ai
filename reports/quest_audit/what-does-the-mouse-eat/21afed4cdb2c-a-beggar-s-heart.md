# A Beggar's Heart (`21afed4cdb2c`) — Score: **84.2 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Holy Jest* (`what-does-the-mouse-eat`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `8` (`15/23` scripted sequences covered)
- **Follows**: `1b754e7e1163` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully bridges the 'Holy Jest' arc into its emotional core, compressing the source material sympathetically by skipping the mouse/wasp scholastic debates to focus directly on Benesh's loneliness and his mother's manipulation. The dialogue is grounded, emotional, and well-stitched across all paths. The primary issues lie outside the dialogue tree in the NPC metadata: Bald Ellen's freeform bio card explicitly leaks the central twist before the quest begins, and Father Dominic's KCD2 body runs a highly contradictory daily schedule (spending 12 hours loitering at a grave robber's home).

**Player Experience:** Players experience a quiet, emotionally resonant diplomatic mission. They are tasked with gently probing a beggar woman's feelings without revealing too much, leading to a satisfying confession of enduring love thwarted by a bitter mother. The transition into the next quest ('Blind Pride') is earned and introduces the theological debate over marriage naturally.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.8** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **84.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Causality and motivations are airtight. The chain linkage at the end of the canonical path gracefully launches the climax of the story arc. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | The Skald dialogue paths are perfectly hygienic and handle minimal-exposition well. The only deductions are for the ungated pre-quest spoiler in Bald Ellen's bio card and outdated rumors in her help_replies. |
| **Voice & Journal Fluency** | **4 / 5** | Dialogue is excellent and character-specific. A couple of journal logs (giver dead, abandoned) are slightly robotic and miss the trademark dry gallows humor of Henry's voice. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless integration of 15th-century theological debates into a deeply human, domestic problem. The constraints on offscreen consequences and rewards are perfectly respected. |
| **Fun, Stakes & Agency** | **5 / 5** | High emotional stakes. The tragic misunderstanding engineered by Klara is a compelling hook that gives the player a strong desire to mend the broken relationship. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Beggar's Heart*) | **`SYMPATHETIC`** | The quest deliberately skips the 'Quid sumit mus?' (sacristy mouse) and wasp-in-the-chalice sequences to preserve pacing, moving directly into Father Dominic's concern for Benesh's lonely heart. This is a highly sympathetic adaptation that preserves the emotional stakes and thematic progression. |
| **Primary Historical Grounding** (`4` linked sources) | **`GROUNDED`** | The transition beautifully sets up the historical 1403 debate over marriage as a sacrament vs. a lesser estate, perfectly teeing up the citations of Augustine and Peter Lombard in the next step. |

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

The quest dialogue is fully consistent with the established history, but the underlying NPC metadata contains two epistemic leaks (Ellen's card reveals her secret, and her help_replies reference a completed past quest) and one severe schedule clash for the priest.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Father Dominic (`kkut_additive_man_136`) | priest | clergy (~253g): headwear: Cleric's hood | **`RECAST_NPC`** | His daily routine places him at 'maliruvLek_vykradaciHrobuHome' (a grave robber's home) for 12 hours a day, contradicting his role as a parish priest. Additionally, his bio card front-loads the wrong quest hook (Heinz Torwart). |
| **target** | Bald Ellen (`kbyl_woman_17`) | beggar | beggar (~33g): clothes: Work dress; bareheaded | **`UPDATE_BIO`** | Her 2nd-person card explicitly tells the LLM to front-load her secret love for Benesh, creating a pre-quest spoiler leak. Her help_replies also mention Benesh's letter, which was resolved in the predecessor quest. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L02** (npc_bio) at `npc_cast[giver:kkut_additive_man_136]` (npc_cast[giver:kkut_additive_man_136]): Father Dominic's daily schedule has him loitering at 'maliruvLek_vykradaciHrobuHome' (a grave robber's home) from 07:30 to 19:30. This wildly contradicts his bio (spending days in the church) and his status as a parish priest.
  - **Option 1:** Reassign Father Dominic's schedule to use the parish church and tavern POIs so he is actually at the church during the day.
  - **Option 2:** Recast the giver role to a priest soul that already has correct parish routines.
  - **Option 3:** Adjust the quest setup if this specific NPC must be used for technical reasons.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kbyl_woman_17].card` (npc_person[kbyl_woman_17].card): Bald Ellen's 2nd-person card explicitly front-loads her secret ('First on your mind is your secret: you still love Benesh Bell'). If a player speaks to her in freeform before the quest, the LLM will immediately leak the plot twist.
  - *Proposed Bio Update:* "You speak softly, looking constantly at the ground, and use old-fashioned, courteous terms out of habit. You touch the rough cloth covering your hairless scalp when you are nervous. If asked what is wrong, you mention saving pennies for a place in a convent. You grumble about your lost standing but refuse to admit you are lonely, claiming your solitary life is a test from God."
- **[MINOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_136].card` (npc_person[kkut_additive_man_136].card): Father Dominic's card front-loads his trouble as Heinz Torwart having his Quaestiunculae book. While true in the broader story arc, this quest is specifically about checking on Bald Ellen. His card should guide the LLM to introduce this specific trouble when asked.
  - *Proposed Bio Update:* "You laugh easily, speak in plain parables, and tap your belly when making a point. Your pressing concern right now is your clerk Benesh's broken heart. You want someone to quietly ask his old love, Bald Ellen, if she would ever return. When asked what is wrong, you mention your clerk's stubborn grief."
- **[MINOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_seed_answer[kbyl_woman_17:help_0].text` (npc_seed_answer[kbyl_woman_17:help_0].text): Ellen's help replies direct Henry to go find Benesh Bell regarding an intercepted letter to Sedletz. But this quest specifically follows that exact letter quest being completed. She shouldn't be giving out outdated rumors.
  - *Proposed Bio Update:* "Look at me, sir. Do I look like a woman who hands out tasks to passing men? Keep your coin pouch hidden and your eyes open, that's all the help anyone needs."
- **[POLISH] L05** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_text.log_giver_dead` ([DEAD.01]): The giver-dead log is a bit too earnest and lacks the characteristic dry gallows humor of KCD2.
  - *Proposed Rewrite:* "Father Dominic died before I could return with the truth. He can ask St. Peter about Bald Ellen himself, but it leaves me without a reward."
- **[POLISH] L06** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_abandoned` (P8.15): The abandoned log is overly robotic ('I told Father Dominic I would not be doing it after all') and lacks Henry's wry voice.
  - *Proposed Rewrite:* "I told Father Dominic I changed my mind. I'm not walking all the way to Bylany just to meddle in his clerk's love life."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows beautifully. The hand-off to the chained quest works perfectly. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Even if Henry skips asking about Ellen's identity, the priest's opening line ('Benesh pines for his old love') provides enough context for Henry's persuasion attempt to logically succeed. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Ellen's refusal to be made a fool of twice transitions smoothly into Henry paying her for the truth. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 3 groschen | **PASS** | A 3-groschen bribe is perfectly scaled for a destitute beggar. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Henry's lie is cruel but fully supported by the narrative mechanics and logs. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Withholding the truth from the priest is a valid, stubborn roleplay choice that is correctly acknowledged. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **PASS** | The priest's reaction to Ellen's death is appropriately horrified and protective of Benesh. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Mechanically clean, though the journal log needs a slight polish for voice. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Father Dominic | `kkut_additive_man_136` | Kuttenberg | `(3129.0, 966.0, 0.0)` | `#player:SetWorldPos({x=3129.0, y=966.0, z=0.0})` |
| **target** | Bald Ellen | `kbyl_woman_17` | Bylany | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Father Dominic):** *"Psst. Henry. A word, quietly, if you have a moment."*
2. **Pick Choice:** `"You look like you're trying to hide from the archdeacon, Father. What do you need?"` → **Henry:** *"You look like you're trying to hide from the archdeacon, Father. What do you need?"*
3. **Father Dominic:** *"Keep your voice down, lad. My clerk Benesh pines for his old love, Bald Ellen, now begging in Bylany. Ask quietly if she would ever return, and you'll have my prayers at the altar and a warm cup whenever you pass."*
4. **Pick Choice:** `"Who is this woman, Father?"` → **Henry:** *"Who is this woman, Father?"*
5. **Father Dominic:** *"A beggar. Bald Ellen, they call her in Bylany. She had a name here once, and a man who loved her, and she lost both through no fault of her own. I want to know whether she would ever come back to Kuttenberg."*
6. **Pick Choice:** `"And what is she to you?"` → **Henry:** *"And what is she to you?"*
7. **Father Dominic:** *"Nothing to me. Everything to Benesh. He loved her, before he gave himself to the parish accounts and his mother's prayers, and his mother Klara drove her off with lies; told the poor girl Benesh himself wanted her gone. He has been nursing a broken heart ever since, and he'd sooner die than let me mend it. I can't move him. But if I knew her heart, I'd have somewhere to start."*
8. **Pick Choice:** `"I'll go to Bylany and ask her, Father. Quietly."` → **Henry:** *"I'll go to Bylany and ask her, Father. Quietly."*
9. **Father Dominic:** *"Bless you, lad. Take the road south-west out of the town. Bylany is the first village you come to, a good walk from here. Ask for Bald Ellen; she keeps to the meadow past the well, and nobody there will wonder at a stranger asking after a beggar."*
10. **HUD Objective:** `Ask Bald Ellen if she would return.`
11. **Journal Entry:** *"Father Dominic asked me, under his breath, to find a beggar called Bald Ellen in Bylany and ask whether she would ever come back. She is his clerk Benesh's old love, and the archdeacon is not to hear of it."*
12. **Pick Choice:** `"Father Dominic sent me. He wants to know if you would ever return to Kuttenberg."` → **Henry:** *"Father Dominic sent me. He wants to know if you would ever return to Kuttenberg."*
13. **Bald Ellen:** *"I'd rather freeze in a ditch than go near the man who had me banished. Tell Father Dominic I'm staying right here."*
14. **Pick Choice:** `"The priest thinks you still love Benesh. Don't let pride keep you freezing in a ditch."` → **Henry:** *"The priest thinks you still love Benesh. Don't let pride keep you freezing in a ditch."*
15. **Bald Ellen:** *"God help me, I still love him. If I knew it was his mother's doing and not his, I'd return to him in an instant."*
16. **Journal Entry:** *"Standing in the mud of Bylany, Bald Ellen confessed that she would return to Kuttenberg in an instant if she knew Benesh had not ordered her away."*
17. **Opening Greeting (Father Dominic):** *"Walk steadfast, my son. Were you able to find that beggar Ellen in Bylany and ask her what we discussed?"*
18. **Pick Choice:** `"She still loves him and would return if she knew he didn't banish her."` → **Henry:** *"She still loves him and would return if she knew he didn't banish her."*
19. **Father Dominic:** *"Praise be, so there is still hope for the boy's heart! You have my deepest thanks and my prayers at every mass, my son."*
20. **Father Dominic:** *"You brought me Ellen's heart, and now I have to do something with it, and God help me, I don't know what. I have tried everything with Benesh, Henry. Kindness, Scripture, plain speaking. He out-argues me every time; he has his mother's texts by heart and more Latin than I'll ever have, and he's built a wall of them: marriage a lesser estate, affection a snare, his mother Klara a saint for saying so. I can't climb it. A stranger might, with the right stones, and I know where the stones are: Brother Thomas at Sedletz, who turned him once already. Make Benesh own that Klara was wrong about Ellen, and that a priest may bless a marriage without blushing. Do that, and I'll pray for your parents until Easter."*
21. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
22. **Father Dominic:** *"Bless you. Benesh is about the church, in the churchyard at his prayers when he is not at the accounts. And Sedletz is east along the road past the vineyard, if you want Brother Thomas's chapter and verse before you face him."*
23. **Journal Entry:** *"I told Father Dominic the truth about Bald Ellen, and he thanked me warmly with his blessing and prayers."*
24. **HUD Objective:** `[Chained Follow-Up Quest `b2e598e6c245` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're trying to hide from the arc…"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"Father Dominic sent me. He wants to know if you …"` → `"The priest thinks you still love Benesh. Don't l…"` → `"She still loves him and would return if she knew…"` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're trying to hide from the arc…"` → `"Who is this woman, Father?"` → `"And what is she to you?"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"Father Dominic sent me. He wants to know if you …"` → `"The priest thinks you still love Benesh. Don't l…"` → `"Father Dominic sent me. He wants to know if you …"` → `"Here's a few groschen. Now tell me the truth."` → `"She still loves him and would return if she knew…"` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 3 groschen)*: `"You look like you're trying to hide from the arc…"` → `"Who is this woman, Father?"` → `"And what is she to you?"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"Father Dominic sent me. He wants to know if you …"` → `"Here's a few groschen. Now tell me the truth."` → `"She still loves him and would return if she knew…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like you're trying to hide from the arc…"` → `"Who is this woman, Father?"` → `"And what is she to you?"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"She cursed his name and told me she never wants …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like you're trying to hide from the arc…"` → `"Who is this woman, Father?"` → `"And what is she to you?"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"Father Dominic sent me. He wants to know if you …"` → `"The priest thinks you still love Benesh. Don't l…"` → `"I found her, but what she told me is none of you…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're trying to hide from the arc…"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"I have some bad news, Father. Bald Ellen is dead…"`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're trying to hide from the arc…"` → `"Who is this woman, Father?"` → `"And what is she to you?"` → `"I'll go to Bylany and ask her, Father. Quietly."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 21afed4cdb2c
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 21afed4cdb2c --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 21afed4cdb2c --all-paths
```

