# Holy Jest (`1b754e7e1163`) — Score: **76.2 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Holy Jest* (`merry-salvation`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Enabled (`kQuestsOnByDefault`)
- **Priority Queue**: `P0_ENABLED_CANARY` | **Paths Walked**: `6` (`12/19` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** Holy Jest is a brilliantly written, historically grounded delivery quest that perfectly captures the dry, theological humor of the source material. The dialogue is sharp, and the citation of Aquinas is flawlessly executed. However, there is a major epistemic bug in the 'lie_soft' journal log, which assumes the letter was never delivered, contradicting the path where Henry lies about the Abbot's response after delivering it. Additionally, Benesh Bell's physical KCD2 body (a sword-wielding, wealthy townsman) severely clashes with his ascetic clerk persona, requiring a recast, and Brother Thomas's bio card contains a pre-quest spoiler.

**Player Experience:** The player encounters Benesh Bell, a sour and rigid parish clerk, praying in the churchyard because he refuses to listen to his superior's jokes during mass. Henry is hired to deliver a formal complaint to the Sedletz monastery. Upon finding Brother Thomas at the beggars' camp, the monk laughs at the letter and sends back a ruling from Thomas Aquinas: a man who never jokes sins by defect. The player can deliver this theological burn to Benesh, lie to spare his feelings, or break the seal to read the letter themselves. The hand-in seamlessly hooks into the next quest in the chain.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.5** | 20.0 |
| **Overall Quality Score** | **76.2** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong plot and motivation, but the internal logic of the lie_soft journal contradicts the path events, and there is a slight mismatch in Benesh's directions regarding the Sedletz gates versus the meadow. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | A major epistemic clash occurs in the lie_soft journal, where Henry's internal monologue claims the letter is still in his pouch despite having just watched Thomas read it on screen. Brother Thomas's bio card also leaks the letter's existence pre-quest. |
| **Voice & Journal Fluency** | **5 / 5** | Exceptional dialogue that flawlessly captures the formal, stiff indignation of Benesh Bell and the weary, amused superiority of Brother Thomas. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | The theological debate and historical grounding are superb. Minor deduction for the physical engine clashes and the routine misalignments. |
| **Fun, Stakes & Agency** | **5 / 5** | A highly engaging premise with a genuinely funny theological punchline that offers the player agency in how brutal they want to be at hand-in. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Holy Jest*) | **`SYMPATHETIC`** | The quest beautifully captures the dour assistant and the theological punchline. Moving the interaction to Brother Thomas outside the abbey is a sympathetic engine adaptation that preserves the exact Aquinas ruling while keeping the quest accessible. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The citation of Thomas Aquinas (ST II-II q. 168) regarding eutrapelia and the sin of boorishness by defect is perfectly accurate to the primary source and period theology. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The bios are richly written and capture the characters well, but there are a few pre-quest epistemic leaks (Brother Thomas's card holding the letter before Henry arrives) and a severe physical body/routine clash for Benesh Bell (a wealthy townsman with a sword and miner's hat acting as an ascetic clerk).

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Benesh Bell (`kkut_additive_man_17`) | townsman | burgher (~352g): clothes: Merchant's coat; headwear: Miner's hat; weapons: Military sword (sword) | **`RECAST_NPC`** | His KCD2 body (wealthy townsman, miner's hat, military sword, milling routine) severely clashes with his role as an ascetic, pious parish clerk. His card also states he has already paid the 11 groschen before the quest begins. |
| **target** | Brother Thomas (`ksed_man_1`) | monk | clergy (~315g): headwear: Cleric's hood | **`UPDATE_BIO`** | His card states he is already holding Benesh's sealed letter, which spoils the quest premise before Henry actually delivers it. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_text.log_completed_lied` (npc_quest_text.log_completed_lied): The journal states "while it was still in my pouch", implying Henry never delivered the letter. However, the giver_lie_soft path shows Henry delivering the letter, hearing Brother Thomas's response, and then lying to Benesh that the Abbot is "looking into it" to spare his feelings.
  - *Proposed Rewrite:* "I delivered the letter to Sedletz, but I lied to Benesh about the monk's response, telling him the Abbot was considering it. Better that than breaking his heart with the truth. He paid me and suspected nothing."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[ksed_man_1].card` (npc_person[ksed_man_1].card): The card states "You are also holding a sealed letter from Benesh Bell... you intend to answer it yourself", which spoils the quest premise before Henry even arrives to deliver the letter.
  - *Proposed Bio Update:* "You sigh frequently and speak with a weary patience, keeping your hands tucked into the sleeves of your habit. You are terrified of the coming levy because the bailiff knows your secular name, and you pray the troops ignore the monastery. You keep the door for the abbot, but spend much of your time overseeing the beggars' camp. When someone asks what troubles you, you mention the fear of the bailiff and the levy."
- **[MAJOR] L03** (npc_bio) `[fix:RECAST_NPC]` at `npc_cast[giver:kkut_additive_man_17]` (npc_cast[giver:kkut_additive_man_17]): Benesh Bell is written as an ascetic, pious parish clerk who eats dry bread and sweeps the altar. However, his KCD2 body is a wealthy townsman wearing a Merchant's coat, a Miner's hat, and a Military sword, with a daily routine of milling at a shop. Even with quest-specific overrides, his base body and post-quest routine clash severely with his persona.
  - *Recast / Bio Action:* "Recast to a poorer townsman or church-affiliated NPC (e.g., a scribe or poor clerk) who does not carry a military sword or wear a miner's hat, and whose daily routine involves the church or loitering rather than milling at a shop."
- **[MINOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_17].card` (npc_person[kkut_additive_man_17].card): The card states "you have paid eleven groschen to send a formal letter", implying the transaction already happened, but in the quest he offers to pay Henry 11 groschen upon completion.
  - *Proposed Bio Update:* "You speak quickly and tightly, rarely making eye contact with the person in front of you. You frequently cross yourself when irritated or offended. Your greatest trouble is Father Dominic's scandalous behaviour; you are willing to pay eleven groschen to anyone who will deliver a formal letter of inquiry to Sedletz, demanding a ruling on priests making jokes. You are also terrified of a barefoot vow you made and keep delaying. When asked what is wrong, you complain bitterly about Father Dominic's conduct."
- **[MINOR] L05** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.offer` (npc_quest_lines.offer): Benesh tells Henry to find Brother Thomas "at the Sedletz gates" in the offer, but in agreed gives directions to "the meadow beyond the gravedigger's" (the beggars' camp), which matches Thomas's actual engine routine.
  - *Proposed Rewrite:* "Because in there Father Dominic makes the mass a tavern comedy, and I won't kneel to laughter. I have an urgent, sealed inquiry for Brother Thomas, who keeps the Abbot's ear at Sedletz. I can't leave the accounts. Put it in his hands, and I'll pay you."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Smooth delivery with the full theological ruling passed flawlessly. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Safely skips the barefoot vow exposition without breaking flow. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **PASS** | Excellent worldly reaction from Brother Thomas when presented with a cracked seal. |
| `giver_lie_soft` | Lie at Hand-In After Delivering (`lie_soft`) | `lied` | — | **MINOR_ISSUES** | The interaction works visually, but the log_completed_lied journal blatantly contradicts the path by claiming the letter was never delivered. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Functions correctly as a refusal to deliver. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean abandonment logic. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Benesh Bell | `kkut_additive_man_17` | Kuttenberg | `(3129.0, 966.0, 0.0)` | `#player:SetWorldPos({x=3129.0, y=966.0, z=0.0})` |
| **target** | Brother Thomas | `ksed_man_1` | Sedletz | `(3884.2, 746.9, 28.6)` | `#player:SetWorldPos({x=3884.2, y=746.9, z=28.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Benesh Bell):** *"Are you just going to stand there, or do you have business with the parish?"*
2. **Pick Choice:** `"Why are you out here praying in the churchyard, and not in the church?"` → **Henry:** *"Why are you out here praying in the churchyard, and not in the church?"*
3. **Benesh Bell:** *"Because in there Father Dominic makes the mass a tavern comedy, and I won't kneel to laughter. I have an urgent, sealed inquiry for Brother Thomas at the Sedletz gates. I can't leave the accounts. Put it in his hands, and I'll pay you."*
4. **Pick Choice:** `"Why can't you go to Sedletz yourself?"` → **Henry:** *"Why can't you go to Sedletz yourself?"*
5. **Benesh Bell:** *"I swore a holy vow to walk there barefoot in penance, and I... I am not yet spiritually prepared. Just mind your own business and take it."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Benesh Bell:** *"Praise the saints. Mind the seal: the cross pressed into the wax reaches Brother Thomas unbroken, or the inquiry is worth nothing. It is a question of church law, not for common eyes. Head east from here, out of the town and along the Sedletz road, past the beggars' camp at the vineyard. He'll be in the meadow beyond the gravedigger's."*
8. **HUD Objective:** `Deliver Benesh Bell's letter to the Sedletz monastery.`
9. **Journal Entry:** *"Benesh Bell gave me a sealed letter meant for the Abbot of Sedletz. He wants a formal ruling to stop Father Dominic from making jokes in the pulpit."*
10. **Pick Choice:** `"I have a letter for the Abbot, from Benesh Bell."` → **Henry:** *"I have a letter for the Abbot, from Benesh Bell."*
11. **Brother Thomas:** *"Another parish grievance? Hand it here. I read everything before it wastes the Abbot's time. Let's see..."*
12. **Brother Thomas:** *"Hah! Unless the jokes are indecent, your flock is lucky. This is for secular priests. Tell him Aquinas says a man who never makes others laugh sins by defect."*
13. **Journal Entry:** *"I handed the letter to Brother Thomas. Benesh Bell will want to hear it."*
14. **Opening Greeting (Benesh Bell):** *"Have you taken that sealed inquiry to Sedletz yet? Brother Thomas keeps the Abbot's door; put it in his hands. The parish accounts won't balance themselves while I wait."*
15. **Pick Choice:** `"He won't trouble the Abbot. He says Aquinas holds a man who never makes others laugh sins by defect."` → **Henry:** *"He won't trouble the Abbot. He says Aquinas holds a man who never makes others laugh sins by defect."*
16. **Benesh Bell:** *"Sins by defect? Aquinas said no such thing. Well. Perhaps he did. Here is your coin. I shall have to pray on this."*
17. **Benesh Bell:** *"And you, Henry? You've walked to Sedletz and back on this. What do you make of it? Has a priest any business making his flock laugh?"*
18. **Pick Choice:** `"I think God likes laughter. He made us able to, didn't He?"` → **Henry:** *"I think God likes laughter. He made us able to, didn't He?"*
19. **Benesh Bell:** *"He made us able to sin, too, and I don't hear anyone calling that a blessing. But... Aquinas. Hm. Go and tell Father Dominic what the monk said, if you like; he'll enjoy it more than I do, and he may have a use for a man who's walked to Sedletz and back."*
20. **Journal Entry:** *"I delivered Benesh's letter, but the monk at the door just laughed. He sent back word that a man who never jokes is the one committing a sin."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Why are you out here praying in the churchyard, …"` → `"I'll help you."` → `"I have a letter for the Abbot, from Benesh Bell."` → `"He won't trouble the Abbot. He says Aquinas hold…"` → `"I think God likes laughter. He made us able to, …"`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"Why are you out here praying in the churchyard, …"` → `"Why can't you go to Sedletz yourself?"` → `"I'll help you."` → `"I have a letter for the Abbot, from Benesh Bell."` → `"He won't trouble the Abbot. He says Aquinas hold…"` → `"I think God likes laughter. He made us able to, …"`
- **`giver_lie_soft`** (Lie at Hand-In After Delivering (`lie_soft`)): `"Why are you out here praying in the churchyard, …"` → `"Why can't you go to Sedletz yourself?"` → `"I'll help you."` → `"I have a letter for the Abbot, from Benesh Bell."` → `"(Lie) He's looking into it. You'll hear from the…"`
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

