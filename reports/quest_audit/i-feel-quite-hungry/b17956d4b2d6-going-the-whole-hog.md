# Going the Whole Hog (`b17956d4b2d6`) — Score: **81.8 / 100** (`SHIP_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Fit for a Lord* (`i-feel-quite-hungry`) | **Kind**: `find` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P4_SHIP_READY` | **Paths Walked**: `3` (`8/13` scripted sequences covered)
- **Follows**: `e02914b2b5ac` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The third part of the 'Fit for a Lord' chain successfully escalates the demands of the high-strung Miskowitz cook. Matilda's frantic, earthy voice carries the simple gather mechanic well, and the quest handles off-screen hospitality rewards perfectly within Bible constraints. However, it requires a routine fix to ensure the quest giver is accessible without trespassing, and minor line polish to replace generic openers and robotic abandon logs.

**Player Experience:** The player experiences a seamless continuation from the previous hare-hunting objective. Matilda's growing panic about the housemaids ruining the bread provides amusing narrative urgency. The promise of hot meals 'whenever you visit' feels like a satisfying, immersive reward that doesn't rely on generic inventory hand-outs.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **19.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **81.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Plot causality is strong and the off-screen reward handling is a perfect application of Bible rules. The only drawback is the mechanical mismatch of the giver spending her day in a private trespass zone. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Perfect. The 'log_started' references the butcher, which is safely established in the unskippable 'offer' line ('I won't serve the butcher's old sows'), bypassing the typical minimal_expo trap where skipped optional questions break journal continuity. |
| **Voice & Journal Fluency** | **4 / 5** | Matilda's voice is excellent, utilizing strong period oaths ('Saint Lawrence be praised') and vivid complaints ('taste of mud and boots'). However, Henry's default opener and the abandon log feel generic and robotic. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Mostly strong, but slightly relies on a compass bearing ('to the north-west') rather than pure landmark navigation. The handling of commoner life and kitchen duties is authentic. |
| **Fun, Stakes & Agency** | **4 / 5** | A straightforward fetch task elevated by highly entertaining character work. The seamless, almost breathless transition into the next quest (mushrooms) at the hand-in keeps momentum high. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Fit for a Lord*) | **`SYMPATHETIC`** | The adaptation successfully captures the spirit of the demanding cook and her need for extremely fresh ingredients, elegantly abstracting the mechanical '90% freshness' requirement into characterful dialogue and complaints about 'the butcher's old sows'. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately reflects the necessity of high game (boar, venison) for a lord's feast, and the period dynamic where a commoner might be tasked with illicitly poaching the lord's own prerogative to provision the noble's table. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Bohemian Forest/Hunting Prerogative (Ondřej z Dubé, Práva zemská česká, c. 1400) & Medieval Central European Feast Cookery** (*Primary Period Work / Event*, c. 1350–1400 · Bohemia & Central Europe): High game (red deer, wild boar) belonged to the lord's forest prerogative, making illicit procurement poaching, while noble banquets demanded fresh venison, hare, wild mushrooms, and spiced meat pies.
  - *Citation:* Ondřej z Dubé, Práva zemská česká (c. 1400), ed. F. Čáda (1930, rbmonline book 541); cf. Daz buoch von guoter spise (c. 1350) & 15th-century Old Czech culinary receipts (Kuchařství). — [Primary Edition](https://www.rbmonline.cz/portal/book/541)
- **Pseudo-Bernard on running a household (#8405)** (*14th-c. Bohemian Archival Parallel*, 13th c. (Czech ms. of 1447) · Bohemia / Moravia): Old Czech *Řeč Bernarda doktora* on lavish lordly feasts and household provisioning. (Archival summary: Spending money on knighthood or helping friends is wise and honorable, but costly feasts bring ruin without honor, and money given to squanderers is entirely wasted.)
  - *Citation:* oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), Řeč Bernarda doktora k velebnému a statečnému rytieři Rejmundovi o řádném hospodářství (2021), p. 174r [Record #8405]. — [Primary Edition](https://vokabular.ujc.cas.cz/moduly/edicni/edice/106bea81-ac2c-4aee-b699-c9e5700b4a8b/plny-text/s-aparatem/folio/174r)
  - *Primary Excerpt (trans.):* "Expensive weddings or feasts cause damage without honor. Expense on knighthood is reasonable and honorable. Expense to help friends is worthy and reasonable. But expense to help squanderers is lost and vain."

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
            <h3>Bohemian Forest/Hunting Prerogative (Ondřej z Dubé, Práva zemská česká, c. 1400) &amp; Medieval Central European Feast Cookery</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">c. 1350–1400 · Bohemia &amp; Central Europe</p>
          <p>High game (red deer, wild boar) belonged to the lord&#x27;s forest prerogative, making illicit procurement poaching, while noble banquets demanded fresh venison, hare, wild mushrooms, and spiced meat pies.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Ondřej z Dubé, Práva zemská česká (c. 1400), ed. F. Čáda (1930, rbmonline book 541); cf. Daz buoch von guoter spise (c. 1350) &amp; 15th-century Old Czech culinary receipts (Kuchařství).</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/541" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Pseudo-Bernard on running a household (#8405)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">13th c. (Czech ms. of 1447) · Bohemia / Moravia</p>
          <p>Old Czech *Řeč Bernarda doktora* on lavish lordly feasts and household provisioning. (Archival summary: Spending money on knighthood or helping friends is wise and honorable, but costly feasts bring ruin without honor, and money given to squanderers is entirely wasted.)</p>
          <blockquote class="source-quote">&ldquo;Expensive weddings or feasts cause damage without honor. Expense on knighthood is reasonable and honorable. Expense to help friends is worthy and reasonable. But expense to help squanderers is lost and vain.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), Řeč Bernarda doktora k velebnému a statečnému rytieři Rejmundovi o řádném hospodářství (2021), p. 174r [Record #8405].</span>
            <span class="source-links"><a href="https://vokabular.ujc.cas.cz/moduly/edicni/edice/106bea81-ac2c-4aee-b699-c9e5700b4a8b/plny-text/s-aparatem/folio/174r" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] M01** (reward_world) at `npc_quest_lines.routine_day`: Quest giver spends daytime inside a private/trespass zone (`giver kmis_woman_21 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Matilda spends her daytime schedule inside a private/trespass zone, making it a crime for Henry to approach her for the quest or hand-in.)
  - **Option 1:** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.
  - **Option 2:** Add an outdoor `hail` bark + `welcome=1` household trespass exemption.
  - **Option 3:** Adjust Matilda's daytime routine to include time in the public bailey or yard.
  - **Option 4:** Change the trespass zone of the keep's kitchen/hearth area to be public during the day.

### B. Auto-Fixable by Model Pass (`5` issues)

- **[POLISH] L04** (bible_period) at `npc_quest_lines.agreed` (P1.06): Uses a compass bearing ('to the north-west') which, even with a landmark, is less authentic than pure landmark navigation.
  - *Proposed Rewrite:* "Good. Head past the old mill and into the deep woods behind it. It's a fair walk, but you'll find a boar rooting around in the thickets there."
- **[POLISH] L05** (voice_fluency) at `npc_quest_lines.give_up_reply` (P3.11): Matilda's reaction to Henry abandoning the hunt ('So be it. I'll manage on my own.') is entirely too serene for a stressed cook whose bread is burning.
  - *Proposed Rewrite:* "Saint Lawrence preserve me from useless men! Get out of my sight before I take a cleaver to you!"
- **[POLISH] L06** (voice_fluency) at `npc_quest_text.log_abandoned` (P3.12): The abandon log ('I told Matilda Cross I would not be doing it after all.') is robotic and modern.
  - *Proposed Rewrite:* "I agreed to hunt a boar for Matilda, but I changed my mind. The master will just have to eat something else."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.greet_offer` (M02): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up sequence is silent. A frantic cook should immediately bark at Henry before he initiates dialogue.
  - *Proposed Rewrite:* "By Saint Lawrence, what now? If you're not bringing me meat, get out of my kitchen!"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.opener` (P1.01): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the generic fallback opener, which ignores the momentum of the chain and Matilda's established panic.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You still need more for this feast?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Matilda Cross"]) --> Offer["Offer (find)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> WorldObj["Complete find Objective"] --> TurnIn["Return to Matilda Cross"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Plays well, but needs a walk-up hook and a better opener to match the frantic pacing. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Epistemically sound, avoiding knowledge gaps when 'more' is skipped. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Matilda's reaction is far too calm for her character, and Henry's log is stiff. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Matilda Cross | `kmis_woman_21` | Miskowitz | — | — |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Matilda Cross:** *"The hares will do, but the master needs a wild boar. I won't serve the butcher's old sows, and if I leave, the housemaids will burn the bread! Hunt one, and you'll get a hot meal and the good end of the joint."*
3. **Pick Choice:** `"Why won't you just buy from the butcher?"` → **Henry:** *"Why won't you just buy from the butcher?"*
4. **Matilda Cross:** *"He sells old sows that taste of mud and boots! I won't have the master choking on his feast just because that cheat is a lazy bastard."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Matilda Cross:** *"Good. Head past the old mill and into the deep woods to the north-west. It's a fair walk, but you'll find a boar rooting around in the thickets there."*
7. **HUD Objective:** `Bring Matilda 1 boar meat.`
8. **Journal Entry:** *"Matilda wants 1 piece of wild boar meat for the master's table. She refuses to buy from the butcher, so I'll have to hunt one down myself."*
9. **World Action:** Gather 1x boar meat
10. **Opening Greeting (Matilda Cross):** *"Have you got that wild boar yet? I can't keep stalling the master's table forever!"*
11. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
12. **Matilda Cross:** *"Saint Lawrence be praised, fine meat! Give it here before the housemaids ruin it. You've earned your hot meals and the good end of the joint whenever you visit."*
13. **Matilda Cross:** *"The boar's turning, but the gravies need wild boletus. The market only sells dried husks, and I can't step away from this hearth. Forage me a handful from the deep woods, and I'll pay you in thick slices of my pie."*
14. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
15. **Matilda Cross:** *"Saint Lawrence preserve us, finally some sense! Head past Prokop's yard, straight into the deep woods for a short walk, and check under the oldest oaks."*
16. **Journal Entry:** *"I brought Matilda the boar meat for the master's table. She took it and promised me a hot meal from the kitchen whenever I pass by."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why won't you just buy from the butcher?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest b17956d4b2d6
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest b17956d4b2d6 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest b17956d4b2d6 --all-paths
```

