# Bargain at Easter (`05826f880ba8`) — Score: **84.7 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bargain at Easter* (`bred-in-horschan`) | **Kind**: `retrieve` | **Level**: `trosecko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `7` (`14/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** Bargain at Easter is a beautifully grounded, authentic commoner dispute that translates a 1402 historical record into an everyday village-level quarrel. The economic logic of the deposit, the stubbornness of both parties, and the creative use of offscreen narrative rewards ('hot pottage and a place by the fire') perfectly capture the KCD2 idiom without running afoul of technical constraints. Character voices are spot-on. The only needed fixes are a minor epistemic bleed in the starting journal log (if the player skips optional exposition), missing walk-up lines, and slightly repetitive loop stitching on the broker path.

**Player Experience:** The player is drawn into a petty but deeply believable rural dispute over a horse deposit. The ability to persuade, threaten, buy off, or broker an apology between two stubborn farmers feels highly organic and offers excellent roleplay for Henry as a mediator. The lack of a physical item reward is well-masked by the immersive promise of a warm hearth and a meal.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.8** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **84.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | The plot causality, the dispute over the twenty-groschen deposit, and Henry's avenues to resolve it (paying ten groschen to buy off the seller, demanding an apology) are logically sound and deeply grounded in the rural economy. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Largely excellent, but suffers from one instance of epistemic bleed in the starting log if the player skips the optional 'more' dialogue, and a minor conversational stitch issue on the broker path. |
| **Voice & Journal Fluency** | **5 / 5** | The dialogue is stellar. 'Saint Wenceslas, keep your voice down!', 'A bargain is a bargain', and 'Sakra. You make a fair point, lad' sound exactly like shipped KCD2 commoners. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless adherence to constraints. The offscreen reward is handled elegantly, the swearing is appropriate, and the stakes are entirely domestic. |
| **Fun, Stakes & Agency** | **4 / 5** | A highly engaging micro-quest with multiple viable approaches, allowing the player to side with the letter of the law (the sworn bargain) or the spirit of fair play (the concealed horse origin). |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Bargain at Easter*) | **`SYMPATHETIC`** | Adapting the papal record by moving the blabbing priest offscreen and focusing the gameplay on the financial fallout between the buyer and seller is an excellent, sympathetic translation of the historical anecdote into an interactive quest format. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The dispute over a horse's provenance (substituting Horschan for Newroda), the deposit mechanics, and the stubborn laymen's reactions all map perfectly to the 1402 Bohemian record and the game's setting. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): a `retrieve` of a purse from the seller through the holder menu (persuade / threaten / pay), plus a third talkable soul. The mare is spoken about, never shown. Both givers' cards must agree on the facts and disagree on what they mean.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Papal letters 1378–1404 (#5525)** (*Direct Bohemian Archival Record*, 1402 · Ottendorff; Newroda): A petition records that the layman Hanczlinus, perhaps half-drunk, insulted the priest Johannes, accusing him of ruining the sale of his horse by blabbing to the buyer that the animal was raised in Newroda instead of Ottendorff.
  - *Citation:* Krofta, Kamil, Monumenta Vaticana res gestas Bohemica illustrantia. V. Acta Urbani VI. et Bonifatii IX. 1378-1404. (1903–⁠1904), p. 1156 [Record #5525]. — [Primary Edition](https://www.rbmonline.cz/portal/book/235?lpage=1156) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/235/1182.jpg)
  - *Primary Excerpt (trans.):* "the same layman it is not known by what spirit led, but perhaps half-drunk, standing on the ground with the cart, beginning to disparage you said: 'malicious priest, you caused it that today I did not sell my horse; for you are like a woman, not knowing how..."
- **Papal letters 1378–1404 (#5528)** (*Direct Bohemian Archival Record*, 1402 · Bohemia / Moravia): A petition records that the priest Johannes and the layman Hanczlinus reconciled the day after their fight and forgave each other, but Hanczlinus subsequently died from the spear wound.
  - *Citation:* Krofta, Kamil, Monumenta Vaticana res gestas Bohemica illustrantia. V. Acta Urbani VI. et Bonifatii IX. 1378-1404. (1903–⁠1904), p. 1157 [Record #5528]. — [Primary Edition](https://www.rbmonline.cz/portal/book/235?lpage=1157) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/235/1183.jpg)
  - *Primary Excerpt (trans.):* "and then with you having returned to the house on the morrow between you amicably reconciled and made friends the one to the other voluntarily remitted the injury inflicted upon him; and so successively the aforesaid layman from this kind of wound inflicted..."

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
            <h3>Papal letters 1378–1404 (#5525)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1402 · Ottendorff; Newroda</p>
          <p>A petition records that the layman Hanczlinus, perhaps half-drunk, insulted the priest Johannes, accusing him of ruining the sale of his horse by blabbing to the buyer that the animal was raised in Newroda instead of Ottendorff.</p>
          <blockquote class="source-quote">&ldquo;the same layman it is not known by what spirit led, but perhaps half-drunk, standing on the ground with the cart, beginning to disparage you said: &#x27;malicious priest, you caused it that today I did not sell my horse; for you are like a woman, not knowing how to conceal, you sai...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Krofta, Kamil, Monumenta Vaticana res gestas Bohemica illustrantia. V. Acta Urbani VI. et Bonifatii IX. 1378-1404. (1903–⁠1904), p. 1156 [Record #5525].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/235?lpage=1156" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/235/1182.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Papal letters 1378–1404 (#5528)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1402 · Bohemia / Moravia</p>
          <p>A petition records that the priest Johannes and the layman Hanczlinus reconciled the day after their fight and forgave each other, but Hanczlinus subsequently died from the spear wound.</p>
          <blockquote class="source-quote">&ldquo;and then with you having returned to the house on the morrow between you amicably reconciled and made friends the one to the other voluntarily remitted the injury inflicted upon him; and so successively the aforesaid layman from this kind of wound inflicted on him by you, as i...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Krofta, Kamil, Monumenta Vaticana res gestas Bohemica illustrantia. V. Acta Urbani VI. et Bonifatii IX. 1378-1404. (1903–⁠1904), p. 1157 [Record #5528].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/235?lpage=1157" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/235/1183.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L04** (voice_fluency) at `npc_quest_lines.open` (P6.16-P6.17): On the broker path, when Henry returns to Walter, they repeat the exact same 'open' and 'refuse' lines ('I'm here about Nicholas...' / 'A bargain is a bargain...') before Henry can deliver the apology.
  - **Option 1:** Add a condition so Henry goes directly to the `brokered` node without passing through `open` again.
  - **Option 2:** Provide a shorter, alternate `open_return` line for Walter if the broker condition is active, such as 'Does the lad admit his fault yet?'

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L01** (epistemic) at `npc_quest_text.log_started` (npc_quest_text.log_started): The started log states that Walter 'kept quiet about where a mare was foaled', but Henry only learns this if he asks the optional 'more' question. If the player skips it, this is unearned knowledge.
  - *Proposed Rewrite:* "Nicholas wants his twenty groschen deposit back from Walter at the east farm. He found out the mare he was buying is a knackered beast from Horschan, and now Walter refuses to hand back the purse."
- **[POLISH] L05** (voice_fluency) at `npc_quest_text.offer` (npc_quest_text.offer): The detail identifying the purse ('It has a broken tie') is tacked on as an abrupt, separate sentence.
  - *Proposed Rewrite:* "I paid Walter a deposit for a mare, but she's a knackered beast from Horschan. I need my twenty groschen back so I can hire out as a carter. The purse has a broken leather tie, you'll know it. Get it, and you'll have a hot meal and a place by the fire."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up hook is empty, leaving Henry to talk to a silent NPC before opening the dialogue menu.
  - *Proposed Rewrite:* "Sakra... that stubborn old fool Walter has my silver!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses a generic fallback instead of reacting to the giver's hook.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look angry. Who has your silver?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Nicholas"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Walter"]
    Target -- "persuade" --> TurnIn["Return to Nicholas"]
    Target -- "threaten" --> TurnIn["Return to Nicholas"]
    Target -- "pay" --> TurnIn["Return to Nicholas"]
    Target -- "broker" --> Apology["Nicholas: Apology"] --> Target
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows beautifully with all exposition earned. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Journal log assumes knowledge of Walter's concealment, which Henry hasn't heard on this path. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Natural fallback to threats. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Walter's reaction to the bailiff threat is pitch-perfect. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Paying 10 groschen to recover the 20 groschen purse functions nicely as a cancellation fee. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | When returning to Walter with the apology, the dialogue awkwardly repeats the entire opening sequence. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit with appropriate shrug. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Nicholas | `tzda_man_5` | farms | `(2031.3, 1513.7, 69.9)` | `#player:SetWorldPos({x=2031.3, y=1513.7, z=69.9})` |
| **target** | Walter | `tzda_man_2` | farms | `(2441.2, 1723.5, 88.5)` | `#player:SetWorldPos({x=2441.2, y=1723.5, z=88.5})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Nicholas:** *"I paid Walter a deposit for a mare, but she's a knackered beast from Horschan. I need that purse to hire out as a carter. It has a broken tie. Get it, and you'll have a hot meal and a place by the fire."*
3. **Pick Choice:** `"Why does it matter where she was foaled?"` → **Henry:** *"Why does it matter where she was foaled?"*
4. **Nicholas:** *"Horschan breeds weak nags fit only for the knacker's yard. He kept his mouth shut to cheat me out of a fair price."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Nicholas:** *"Thank Christ for that. Walter is over by the east farm. Just follow the cart track past the mill, you can't miss the stubborn old fool."*
7. **HUD Objective:** `Get Nicholas's purse from Walter.`
8. **Journal Entry:** *"Nicholas wants his twenty groschen deposit back from Walter at the east farm. Walter kept quiet about where a mare was foaled, and now he refuses to hand back the purse."*
9. **Pick Choice:** `"I'm here about Nicholas and the deposit he gave you for the mare."` → **Henry:** *"I'm here about Nicholas and the deposit he gave you for the mare."*
10. **Walter:** *"A bargain is a bargain. If he wants his deposit back, he can stand here and admit he breaks his sworn word and the fault is his own."*
11. **Pick Choice:** `"You kept the mare, Walter. You can't keep the coin too."` → **Henry:** *"You kept the mare, Walter. You can't keep the coin too."*
12. **Walter:** *"Sakra. You make a fair point, lad. I'll open the chest and get his purse."*
13. **Journal Entry:** *"I have the purse from Walter. I should take it back to Nicholas."*
14. **Opening Greeting (Nicholas):** *"Reckon you've managed to pry my purse from Walter yet, lad?"*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Nicholas:** *"Ah, my purse! Thank God. Come to the shed tonight, I'll see you get hot pottage and a place by the fire."*
17. **Journal Entry:** *"I managed to talk Walter into giving up the purse. I brought it back to Nicholas, and he told me to come to the shed tonight for my pottage."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I'm here about Nicholas and the deposit he gave …"` → `"You kept the mare, Walter. You can't keep the co…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why does it matter where she was foaled?"` → `"I'll help you."` → `"I'm here about Nicholas and the deposit he gave …"` → `"You kept the mare, Walter. You can't keep the co…"` → `"Hand over the purse, Walter, before I go to the …"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why does it matter where she was foaled?"` → `"I'll help you."` → `"I'm here about Nicholas and the deposit he gave …"` → `"Hand over the purse, Walter, before I go to the …"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why does it matter where she was foaled?"` → `"I'll help you."` → `"I'm here about Nicholas and the deposit he gave …"` → `"I have some silver here. How about I pay you for…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"Is there anything I can help you with?"` → `"Why does it matter where she was foaled?"` → `"I'll help you."` → `"I'm here about Nicholas and the deposit he gave …"` → `"What if Nicholas admits he broke the bargain and…"` → `"Walter says he won't give it back unless you adm…"` → `"I'm here about Nicholas and the deposit he gave …"` → `"Nicholas admits he broke the bargain and the fau…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why does it matter where she was foaled?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 05826f880ba8
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 05826f880ba8 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 05826f880ba8 --all-paths
```

