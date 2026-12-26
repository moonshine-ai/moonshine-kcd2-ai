# Holy Jest (`1b754e7e1163`) — Score: **91.5 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Holy Jest* (`merry-salvation`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `5` (`10/19` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest 'Holy Jest' is an excellent, highly authentic adaptation of the source story that deeply understands KCD2's theological and historical grounding. The dialogue perfectly captures Benesh Bell's dour piety and Brother Thomas's weary pragmatism, complete with a historically accurate citation of Thomas Aquinas on the sin of boorishness. Mechanical execution is very strong, utilizing a custom kneeling routine for Benesh that ties directly into Henry's contextual opener. Only a few minor polish issues and a missing reaction to a broken wax seal hold it back from absolute perfection.

**Player Experience:** Players will appreciate the rich, grounded historical flavor of this quest. The tension between a joyful priest and a sour clerk feels authentically medieval, and the resolution—where a monk cites Aquinas to defend laughter—is both surprising and deeply satisfying. The pathing offers standard delivery and refusal options, and the dialogue seamlessly sets up the sequel quest without feeling heavy-handed.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **22.2** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.5** | 20.0 |
| **Overall Quality Score** | **91.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Excellent overall, but the lack of consequence or even a single line of acknowledgment when Henry breaks the specifically-warned-about wax seal creates a minor narrative dead-end on the 'opened' path. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Flawless. Henry only knows what he is told, relays information perfectly, and the custom kneeling routine matches the dialogue hook precisely. |
| **Voice & Journal Fluency** | **5 / 5** | Benesh's priggish, formal tone contrasts wonderfully with Henry's practical, earthy worldview. Journals are concise and spot-on, especially the dry gallows humor of the dead log. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Exceptional. The theological dispute, accurate exonyms, correct address of church hierarchy, and use of landmark directions firmly anchor it in 1403 Bohemia. |
| **Fun, Stakes & Agency** | **5 / 5** | A mundane fetch quest elevated by brilliant character writing and a genuinely engaging philosophical hook. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Holy Jest*) | **`SYMPATHETIC`** | The adaptation intelligently compresses the sequence by having Brother Thomas act as the Abbot's gatekeeper, retaining the exact theological punchline and character dynamics of the original story while keeping the pathing outdoors and accessible. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The quest flawlessly quotes Aquinas (Summa Theologiae II-II q. 168) on the sin of defect in mirth, and accurately reflects the distinction between secular priests (parish clergy) and regular clergy (monks). |

**Documented Scope / Pacing Adaptations:**
- Split across two scenes ('Holy Jest' -> 'Letter of the Law') leading into 'A Beggar's Heart' and 'Blind Pride' as a four-part Kuttenberg–Sedletz–Bylany arc.
- Brother Thomas at the Sedletz gate answers Benesh's inquiry in place of the Abbot indoors so the encounter occurs in accessible exterior Abbey grounds, delivering the exact Thomas Aquinas ruling on boorishness (ST II-II q. 168 a. 4).
- In 'Letter of the Law', Father Dominic's red-leather Quaestiunculae is recovered from Heinz Torwart near Havel's Tavern (lent on a wager) to give the player persuasion/intimidation/payment/stealth agency.

**Primary Historical Sources & Citations** *(Live on `kcd2.moonshine.ai/quests/holy-jest.html`)*:
- **Thomas Aquinas, Summa Theologiae II-II, q. 168, a. 2–4 ('Whether there can be a virtue about games, and whether there is a sin in lack of mirth')** (*Primary Period Work / Event*, c. 1271–72 · Standard theological authority at Prague & Sedlec c. 1400): Brother Thomas's exact reply to Benesh Bell: Aquinas rules that moderate mirth and playful speech restore the soul, whereas a man who never says anything playful and is burdensome to others' recreation is 'boorish and rude' (agrestis et durus) and sins by defect.
  - *Citation:* Thomas Aquinas, Summa Theologiae, Secunda Secundae, Quaestio 168, Articuli 2–4 (c. 1271–72), citing Aristotle's Nicomachean Ethics IV.8 on eutrapelia vs. the boorish agrestis. — [Primary Edition](https://www.newadvent.org/summa/3168.htm#article4)
  - *Primary Excerpt (trans.):* "Whatever is against reason in human affairs is sinful. Now it is against reason for a man to be burdensome to others, by offering no pleasure himself and hindering the enjoyment of others... Wherefore such men are vicious, and are called boorish and rude, a..."
- **Consistory acts 1392–1393 and 1396–1398 (#1684)** (*14th-c. Bohemian Archival Parallel*, 1393 · Kutná Hora (Montibus Chuttnis)): Direct 1393 Kutná Hora consistory record: a Kutná Hora preacher was forced to swear under pain of a year's imprisonment neither to tell fables nor to laugh or weep during sermons — the historical spark for Benesh Bell's complaint against Father Dominic. (Archival summary: A preacher from Kutná Hora is made to swear under threat of imprisonment that he will stop telling fables and apocryphal stories to the people, and that he will neither laugh nor cry during his sermons.)
  - *Citation:* Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 109 [Record #1684]. — [Primary Edition](https://www.rbmonline.cz/portal/book/461?lpage=109) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/461/127.jpg)
  - *Primary Excerpt (trans.):* "promised that he henceforth will not preach fables (?) or other apocryphal writings to the people, but only the gospel and holy scripture approved by holy fathers, as catholic preachers are accustomed to preach, and promised in sermons neither to laugh nor..."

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
            <h3>Thomas Aquinas, Summa Theologiae II-II, q. 168, a. 2–4 (&#x27;Whether there can be a virtue about games, and whether there is a sin in lack of mirth&#x27;)</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">c. 1271–72 · Standard theological authority at Prague &amp; Sedlec c. 1400</p>
          <p>Brother Thomas&#x27;s exact reply to Benesh Bell: Aquinas rules that moderate mirth and playful speech restore the soul, whereas a man who never says anything playful and is burdensome to others&#x27; recreation is &#x27;boorish and rude&#x27; (agrestis et durus) and sins by defect.</p>
          <blockquote class="source-quote">&ldquo;Whatever is against reason in human affairs is sinful. Now it is against reason for a man to be burdensome to others, by offering no pleasure himself and hindering the enjoyment of others... Wherefore such men are vicious, and are called boorish and rude, as the Philosopher st...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Thomas Aquinas, Summa Theologiae, Secunda Secundae, Quaestio 168, Articuli 2–4 (c. 1271–72), citing Aristotle&#x27;s Nicomachean Ethics IV.8 on eutrapelia vs. the boorish agrestis.</span>
            <span class="source-links"><a href="https://www.newadvent.org/summa/3168.htm#article4" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Consistory acts 1392–1393 and 1396–1398 (#1684)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1393 · Kutná Hora (Montibus Chuttnis)</p>
          <p>Direct 1393 Kutná Hora consistory record: a Kutná Hora preacher was forced to swear under pain of a year&#x27;s imprisonment neither to tell fables nor to laugh or weep during sermons — the historical spark for Benesh Bell&#x27;s complaint against Father Dominic. (Archival summary: A preacher from Kutná Hora is made to swear under threat of imprisonment that he will stop telling fables and apocryphal stories to the people, and that he will neither laugh nor cry during his sermons.)</p>
          <blockquote class="source-quote">&ldquo;promised that he henceforth will not preach fables (?) or other apocryphal writings to the people, but only the gospel and holy scripture approved by holy fathers, as catholic preachers are accustomed to preach, and promised in sermons neither to laugh nor to cry under penalty...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tadra, Ferdinand, Acta judiciaria consistorii Pragensis / Soudní akta konsistoře Pražské. Část III (1392-1393, 1396-1398) (1896), p. 109 [Record #1684].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/461?lpage=109" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/461/127.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L01** (narrative_sense) at `npc_quest_lines.hand_reply` (P3.12): Benesh explicitly warns Henry that the letter must reach Brother Thomas with its wax seal unbroken, or it is 'worth nothing.' However, if Henry breaks the seal (Path 3), Brother Thomas has no branch to notice or comment on the broken seal, making the `opened` state mechanically and narratively invisible.
  - **Option 1:** Add a `hand_opened` node for Brother Thomas to chide Henry for breaking the seal before dismissing it ('The seal is broken. Do you make a habit of reading other men's inquiries? No matter, I open them anyway...').
  - **Option 2:** Remove Benesh's strict warning about the unbroken seal in `agreed` so the player isn't waiting for a consequence that doesn't exist.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MINOR] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty response, meaning Benesh stares silently before Henry's prompt instead of vocalizing his frustration.
  - *Proposed Rewrite:* "Lord, grant me patience... Treating the holy mass like a tavern comedy... It is a scandal..."
- **[POLISH] L03** (voice_fluency) at `npc_quest_text.log_abandoned` (P5.12): The abandon log is a bit generic ('I told Benesh Bell I would not be doing it after all.') and lacks Henry's usual wry voice.
  - *Proposed Rewrite:* "I agreed to carry Benesh's inquiry to Sedletz, but I changed my mind. I'm not walking all that way just to ruin a priest's jokes."
- **[POLISH] L04** (voice_fluency) at `npc_quest_text.log_completed_kept` (P4.12): The log says 'I told Benesh I wouldn't deliver his letter', which sounds like an abandon log. In a `keep` path, Henry effectively steals/refuses to return the letter, which should be explicitly reflected.
  - *Proposed Rewrite:* "I decided not to deliver Benesh's letter, and I didn't give it back to him either. He was furious, but the Abbot of Sedletz probably has better things to do anyway."
- **[POLISH] L05** (voice_fluency) at `npc_quest_lines.give_up_reply` (P5.11): Benesh's response to Henry abandoning the quest is too generic ('So be it. I'll manage on my own.') and drops his sour, pious character voice.
  - *Proposed Rewrite:* "Then I will wait for a courier who keeps his word. May God forgive your idleness."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Benesh Bell"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Brother Thomas"]
    Target -- "hand" --> TurnIn["Return to Benesh Bell"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Perfect pacing, accurate relays, and strong setup for the companion arc. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Smooth skip of optional details with no logic gaps. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **MINOR_ISSUES** | The letter is read properly, but Brother Thomas does not react to the broken seal despite Benesh's earlier explicit warning. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | A bit rigid in the log description, but functionally works as Henry refusing to hand the letter back. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Mechanically sound, though the dialogue and logs are slightly generic. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Benesh Bell | `kkut_additive_man_17` | Kuttenberg | `(3129.0, 966.0, 0.0)` | `#player:SetWorldPos({x=3129.0, y=966.0, z=0.0})` |
| **target** | Brother Thomas | `ksed_man_1` | Sedletz | `(3884.2, 746.9, 28.6)` | `#player:SetWorldPos({x=3884.2, y=746.9, z=28.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Why are you out here praying in the churchyard, and not in the church?"` → **Henry:** *"Why are you out here praying in the churchyard, and not in the church?"*
2. **Benesh Bell:** *"Because in there Father Dominic makes the mass a tavern comedy, and I won't kneel to laughter. I have an urgent, sealed inquiry for Brother Thomas at the Sedletz gates. I can't leave the accounts. Put it in his hands, and I'll pay you."*
3. **Pick Choice:** `"Why can't you go to Sedletz yourself?"` → **Henry:** *"Why can't you go to Sedletz yourself?"*
4. **Benesh Bell:** *"I swore a holy vow to walk there barefoot in penance, and I... I am not yet spiritually prepared. Just mind your own business and take it."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Benesh Bell:** *"Praise the saints. Mind the seal: the cross pressed into the wax reaches Brother Thomas unbroken, or the inquiry is worth nothing. It is a question of church law, not for common eyes. Head east from here, out of the town and along the Sedletz road, past the beggars' camp at the vineyard. He'll be in the meadow beyond the gravedigger's."*
7. **HUD Objective:** `Deliver Benesh Bell's letter to the Sedletz monastery.`
8. **Journal Entry:** *"Benesh Bell gave me a sealed letter meant for the Abbot of Sedletz. He wants a formal ruling to stop Father Dominic from making jokes in the pulpit."*
9. **Pick Choice:** `"I have a letter for the Abbot, from Benesh Bell."` → **Henry:** *"I have a letter for the Abbot, from Benesh Bell."*
10. **Brother Thomas:** *"Another parish grievance? Hand it here. I read everything before it wastes the Abbot's time. Let's see..."*
11. **Brother Thomas:** *"Hah! Unless the jokes are indecent, your flock is lucky. This is for secular priests. Tell him Aquinas says a man who never makes others laugh sins by defect."*
12. **Journal Entry:** *"I handed the letter to Brother Thomas. Benesh Bell will want to hear it."*
13. **Opening Greeting (Benesh Bell):** *"Have you taken that sealed inquiry to Sedletz yet? Brother Thomas keeps the Abbot's door; put it in his hands. The parish accounts won't balance themselves while I wait."*
14. **Pick Choice:** `"He won't trouble the Abbot. He says Aquinas holds a man who never makes others laugh sins by defect."` → **Henry:** *"He won't trouble the Abbot. He says Aquinas holds a man who never makes others laugh sins by defect."*
15. **Benesh Bell:** *"Sins by defect? Aquinas said no such thing. Well. Perhaps he did. Here is your coin. I shall have to pray on this."*
16. **Benesh Bell:** *"And you, Henry? You've walked to Sedletz and back on this. What do you make of it? Has a priest any business making his flock laugh?"*
17. **Pick Choice:** `"I think God likes laughter. He made us able to, didn't He?"` → **Henry:** *"I think God likes laughter. He made us able to, didn't He?"*
18. **Benesh Bell:** *"He made us able to sin, too, and I don't hear anyone calling that a blessing. But... Aquinas. Hm. Go and tell Father Dominic what the monk said, if you like; he'll enjoy it more than I do, and he may have a use for a man who's walked to Sedletz and back."*
19. **Journal Entry:** *"I delivered Benesh's letter, but the monk at the door just laughed. He sent back word that a man who never jokes is the one committing a sin."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Why are you out here praying in the churchyard, …"` → `"I'll help you."` → `"I have a letter for the Abbot, from Benesh Bell."` → `"He won't trouble the Abbot. He says Aquinas hold…"` → `"I think God likes laughter. He made us able to, …"`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"Why are you out here praying in the churchyard, …"` → `"Why can't you go to Sedletz yourself?"` → `"I'll help you."` → `"I have a letter for the Abbot, from Benesh Bell."` → `"He won't trouble the Abbot. He says Aquinas hold…"` → `"I think God likes laughter. He made us able to, …"`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"Why are you out here praying in the churchyard, …"` → `"Why can't you go to Sedletz yourself?"` → `"I'll help you."` → `"I'm not carrying your letter to Sedletz."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Why are you out here praying in the churchyard, …"` → `"Why can't you go to Sedletz yourself?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 1b754e7e1163
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 1b754e7e1163 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 1b754e7e1163 --all-paths
```

