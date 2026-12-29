# Bargain at Easter (`05826f880ba8`) — Score: **62.3 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Bargain at Easter* (`bred-in-horschan`) | **Kind**: `retrieve` | **Level**: `trosecko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `7` (`14/23` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest 'Bargain at Easter' is a beautifully grounded, sympathetic adaptation of a 1402 historical record regarding a ruined horse sale. The central dispute—a buyer backing out because of a priest's gossip vs a seller standing by a sworn bargain—is perfectly suited to the `retrieve` mechanic, and the `broker` path shines as a mediation option. However, there are significant epistemic leaks: the `log_started` assumes Henry heard information hidden behind an optional node, and both NPCs' freeform bios actively spoil the quest premise via ungated opinions and knowledge topics. Furthermore, a destitute farmhand offering expensive leather boots to recover a 20-groschen deposit breaks economic immersion.

**Player Experience:** The player will enjoy the classic KCD dynamic of mediating a stubborn rural dispute. The characters speak authentically to the setting, and the ability to broker a settlement by making the buyer swallow his pride is a highly satisfying roleplaying option. However, if the player uses the Chat system before the quest, the entire dispute is prematurely spoiled by ungated bio topics. Additionally, receiving expensive boots from a man who scraped for years to save 20 groschen feels mechanically gamey rather than narratively earned.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.6** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **62.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The core plot is solid, but Nicholas offering 'good leather boots' (worth >100g) to recover a 20-groschen deposit makes zero economic sense for a destitute farmhand who saved for two years. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | The `log_started` assumes Henry heard about the 'knackered beast' even if he skipped the `more` question. Multiple ungated bio topics leak the premise to the player beforehand. |
| **Voice & Journal Fluency** | **4 / 5** | Excellent use of class-appropriate language ('Sakra', 'Saint Wenceslas'). Walter's sudden cave-in during persuasion is slightly abrupt given his 'stubborn old fool' persona. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless integration of 1403 texture: Sedletz vows, tithe arrears, evening pottage, and localized horse-breeding prejudices. |
| **Fun, Stakes & Agency** | **4 / 5** | The inclusion of the `broker` path elevates this from a simple fetch quest to a genuine mediation, allowing Henry to force the buyer to admit fault to get the silver back. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Bargain at Easter*) | **`SYMPATHETIC`** | The quest takes the historical record of a priest ruining a horse sale by blabbing its origin and shifts the active conflict to buyer vs. seller. This is a very sympathetic and smart design adaptation that fits the `retrieve` mechanic perfectly while keeping the historical flavor intact. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The use of Horschan as a substitute for Newroda, the 20-groschen deposit dispute, and the strict adherence to the 'a bargain is a bargain' custom are entirely period-appropriate and faithful to the archival petition. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

Nicholas and Walter have rich, well-written bios that perfectly match their daily routines and the quest premise. However, several of their freeform opinions and knowledge topics leak the quest's central conflict (the stolen deposit) before the quest begins, and Nicholas's help reply assumes the quest is already completed.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Nicholas (`tzda_man_5`) | varlet *(routine: farmhand)* | labourer (~242g, pool clothes_labourer): e.g. Wide straw hat; Simple hose; Tunic; Simple shoes | **`UPDATE_BIO`** | Ungated knowledge topics, opinions, and his `help_0` reply leak the quest state before it begins. |
| **target** | Walter (`tzda_man_2`) | farmer | villager_or_trade (~352g, pool clothes_villager_male): e.g. Vagrant's boots; Simple hose; Short tunic; Simple hood; Coif; Ordinary coat | **`UPDATE_BIO`** | His ungated opinion about Nicholas explicitly leaks the deposit dispute. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L07** (reward_world) at `npc_quest_lines.reward_class` ([P1.17], [P1.03]): Nicholas is a destitute farmhand who saved for two years to get 20 groschen. Offering his 'good leather boots' (which are worth far more than 20 groschen) to get the deposit back makes no economic sense and contradicts his poverty.
  - **Option 1:** Change the reward to a modest sum of groschen or just the promised hot pottage and a bed.
  - **Option 2:** Change Nicholas's dialogue to remove the mention of boots, and update `reward_kind` to `food` or `money`.
  - **Option 3:** Rewrite Nicholas's backstory so he isn't broke, making the boot reward plausible.

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_text.log_started` ([P2.07]): The journal log states Walter tried to sell a 'knackered beast from Horschan', but if the player skips the optional `more` question, Henry only hears she was foaled in Horschan, causing an epistemic leak.
  - *Proposed Rewrite:* "Nicholas wants his twenty groschen deposit back from Walter at the east farm. He found out the mare he was buying was from Horschan, and now Walter refuses to hand back the purse."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_seed_answer[tzda_man_5:help_0].text` (Nicholas Bio): Nicholas's help reply assumes the quest is already completed ('I have my coin back'), which will trigger nonsensically if the player chats with him before or during the quest.
  - *Proposed Bio Update:* "Unless you know how to pry stolen silver from a stubborn farmer's chest, I don't need anything."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[tzda_man_5:walter_thief].after_quest` (Nicholas Bio): The topic 'walter_thief' explicitly details the stolen deposit and locked chest, but is ungated, spoiling the quest premise before Henry is offered the quest.
  - *Proposed Bio Update:* "05826f880ba8"
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[tzda_man_5:father_paul_truth].after_quest` (Nicholas Bio): The topic 'father_paul_truth' spoils Father Paul's involvement in ruining the horse sale, but is currently UNGATED.
  - *Proposed Bio Update:* "05826f880ba8"
- **[MAJOR] L05** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[tzda_man_5->Walter].text` (Nicholas Bio): Opinions cannot be quest-gated. Nicholas's opinion explicitly mentions Walter keeping his 'twenty groschen deposit', leaking the quest premise to players who chat before the quest starts.
  - *Proposed Bio Update:* "A thief in farmer's clothes! I don't want to talk about him, it just makes my blood boil."
- **[MAJOR] L06** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[tzda_man_2->Nicholas].text` (Walter Bio): Walter's opinion about Nicholas explicitly references the disputed deposit, which leaks the quest premise since opinions are ungated.
  - *Proposed Bio Update:* "A boy who wants to be his own master but hasn't half the stomach or sense for it."
- **[POLISH] L08** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.persuade_yes` ([P1.12]): Walter is described as a 'stubborn old fool' whose entire philosophy is 'a bargain is a bargain', but he caves instantly to a very basic logical point during persuasion.
  - *Proposed Rewrite:* "Sakra. I suppose taking the coin and keeping the beast is pushing God's patience. I'll open the chest and get his purse."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Reward mismatch (boots for a poor farmhand). |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Epistemic leak in `log_started` which references 'knackered beast' not heard on this path. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Reward mismatch. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Reward mismatch. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Reward mismatch. |
| `holder_broker` | Win Holder via `broker` | `broker` | Dispute mediation | **MINOR_ISSUES** | Reward mismatch. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean abandonment flow. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Nicholas | `tzda_man_5` | farms | `(2031.3, 1513.7, 69.9)` | `#player:SetWorldPos({x=2031.3, y=1513.7, z=69.9})` |
| **target** | Walter | `tzda_man_2` | farms | `(2441.2, 1723.5, 88.5)` | `#player:SetWorldPos({x=2441.2, y=1723.5, z=88.5})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Nicholas):** *"Ay, lad! You look like a man who knows how to deal with stubborn folks."*
2. **Pick Choice:** `"You look like you're carrying a heavy load. What's the trouble?"` → **Henry:** *"You look like you're carrying a heavy load. What's the trouble?"*
3. **Nicholas:** *"I paid Walter twenty groschen on a mare before Father Paul let slip by the well that she was foaled in Horschan! Get my frayed-tie purse back, and you'll have my good leather boots and hot pottage."*
4. **Pick Choice:** `"Why does it matter where she was foaled?"` → **Henry:** *"Why does it matter where she was foaled?"*
5. **Nicholas:** *"Horschan pastures breed weak-legged nags fit for the knacker's yard! Walter kept quiet, and I'd never have known if Father Paul hadn't blabbed it at the well."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Nicholas:** *"Thank Christ for that. Walter is over by the east farm. Just follow the cart track past the mill, you can't miss the stubborn old fool."*
8. **HUD Objective:** `Get Nicholas's purse from Walter.`
9. **Journal Entry:** *"Nicholas wants his twenty groschen deposit back from Walter at the east farm. He says Walter tried to sell him a knackered beast from Horschan, but Walter refuses to hand back the purse."*
10. **Pick Choice:** `"I'm here about Nicholas and the deposit he gave you for the mare."` → **Henry:** *"I'm here about Nicholas and the deposit he gave you for the mare."*
11. **Walter:** *"A bargain is a bargain. If he wants his deposit back, he can stand here and admit he breaks his sworn word and the fault is his own."*
12. **Pick Choice:** `"You kept the mare, Walter. You can't keep the coin too."` → **Henry:** *"You kept the mare, Walter. You can't keep the coin too."*
13. **Walter:** *"Sakra. You make a fair point, lad. I'll open the chest and get his purse."*
14. **Journal Entry:** *"I have the purse from Walter. I should take it back to Nicholas."*
15. **Opening Greeting (Nicholas):** *"Reckon you've managed to pry my purse from Walter yet, lad?"*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Nicholas:** *"Ah, my purse! Thank God. Here are the sturdy leather boots I promised, and come by the shed tonight for hot pottage by the fire."*
18. **Journal Entry:** *"I talked Walter into returning the deposit purse, and Nicholas handed over a fine pair of leather boots for my trouble."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're carrying a heavy load. What…"` → `"I'll help you."` → `"I'm here about Nicholas and the deposit he gave …"` → `"You kept the mare, Walter. You can't keep the co…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're carrying a heavy load. What…"` → `"Why does it matter where she was foaled?"` → `"I'll help you."` → `"I'm here about Nicholas and the deposit he gave …"` → `"You kept the mare, Walter. You can't keep the co…"` → `"I'm here about Nicholas and the deposit he gave …"` → `"Hand over the purse, Walter, before I go to the …"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're carrying a heavy load. What…"` → `"Why does it matter where she was foaled?"` → `"I'll help you."` → `"I'm here about Nicholas and the deposit he gave …"` → `"Hand over the purse, Walter, before I go to the …"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look like you're carrying a heavy load. What…"` → `"Why does it matter where she was foaled?"` → `"I'll help you."` → `"I'm here about Nicholas and the deposit he gave …"` → `"I have some silver here. How about I pay you for…"` → `"I have what you asked for."`
- **`holder_broker`** (Win Holder via `broker`) *(Requires: Dispute mediation)*: `"You look like you're carrying a heavy load. What…"` → `"Why does it matter where she was foaled?"` → `"I'll help you."` → `"I'm here about Nicholas and the deposit he gave …"` → `"What if Nicholas admits he broke the bargain and…"` → `"Walter says he won't give it back unless you adm…"` → `"Nicholas admits he broke the bargain and the fau…"` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're carrying a heavy load. What…"` → `"Why does it matter where she was foaled?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 05826f880ba8
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 05826f880ba8 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 05826f880ba8 --all-paths
```

