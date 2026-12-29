# The Landlord of the Dead (`1ad9b30cd309`) — Score: **47.9 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Landlord of the Dead* (`the-landlord-of-the-dead`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `9` (`14/25` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest delivers a highly authentic, grounded 1403 Bohemia slice-of-life, perfectly capturing the historical tension around Sedlec Abbey's burial monopoly and the pride of a poor widow. The dialogue is earthy, and Henry's option to secretly pay the fee himself while telling the widow the priest waived it is a brilliant, character-appropriate touch. However, the alternate resolution path (Joerg) is mechanically broken (missing dialogue) and narratively betrays the source story by whitewashing the moral dilemma of an unblessed grave.

**Player Experience:** Players will enjoy a compelling, low-stakes but highly emotional dispute. The main paths (persuade, threaten, pay, beat) flow smoothly and offer satisfying agency. However, players attempting the alternate gravedigger route will encounter a jarring epistemic gap where Henry magically pays Joerg without any dialogue, followed by a confusing narrative shift where the unblessed grave is suddenly treated as consecrated ground.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **14.8** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **47.9** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | The main paths are excellent, especially Henry lying to save Berchta's pride on the `pay` path. But the `alt` path flattens the moral dilemma and contradicts the lore entirely. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | The `alt` path completely lacks dialogue with Joerg, skipping straight to the journal log. Henry's `dead_reply` confession also features an omniscient leap by Berchta. |
| **Voice & Journal Fluency** | **4 / 5** | The voices are very good, earthy, and properly bitter ('God's nails', 'sakra'). Good dry journals. Just a few stitching polish issues. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Very grounded in period burial dues and Sedlec Abbey politics. Fits perfectly, though beating a priest is a bit borderline (but acceptable within game mechanics). |
| **Fun, Stakes & Agency** | **4 / 5** | Strong emotional stakes with a widow refusing to beg. Great law vs. conscience dilemma if the `alt` path were properly implemented. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *The Landlord of the Dead*) | **`PARTIAL_DRIFT`** | The main paths perfectly capture the historical tension of burial dues and the widow's pride. However, the `alt` path (Joerg) betrays the source story's moral dilemma by having Joerg bury Karl *inside* the consecrated wall, removing the widow's hard choice about accepting an unblessed grave. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Excellent use of the Sedlec Abbey burial monopoly and the historical reality of priests withholding burial for fees (as seen in the 1379-82 visitation records). |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): three talkable souls; the abbey branch is a `pay` in the holder menu, the waiver a persuade / threaten, the gravedigger's an alternative `pay` to a third soul with its own completed log. No grave is dug and no body is shown; the death happened offscreen on Tuesday and stays there. The widow's routine is unchanged and her card carries it.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Visitation 1379–82 (#435)** (*Direct Bohemian Archival Record*, late 14th–early 15th c. · Krč (Krcz)): Nicolaus de Krcz reports that the priest refused to bury his neighbor Pesko's deceased son for a whole day until the family paid an offertory fee.
  - *Citation:* Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 133 [Record #435]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1211?lpage=133) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1211/135.jpg)
  - *Primary Excerpt (trans.):* "Also Nicolaus de Krez says that the boy of his neighbor Pesko was dead [!] and stood an entire day unburied, for the priest did not want to allow him to be buried, unless they first had given him something for the offertory."
- **Papal letters 1378–1404 (#5317)** (*Direct Bohemian Archival Record*, 1391 · Görlitz (Gorlicz)): A petition from the parish rector claims that local Franciscan friars forcibly seized the bodies of recently deceased parishioners and buried them in their own cemetery against his protests.
  - *Citation:* Krofta, Kamil, Monumenta Vaticana res gestas Bohemica illustrantia. V. Acta Urbani VI. et Bonifatii IX. 1378-1404. (1903–⁠1904), p. 302 [Record #5317]. — [Primary Edition](https://www.rbmonline.cz/portal/book/235?lpage=302) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/235/328.jpg)
  - *Primary Excerpt (trans.):* "the rector himself being unwilling and protesting, and sometimes by force and violence they seized and at their church or cemetery buried the aforementioned bodies or caused them to be buried"
- **Kutná Hora Mining, Minting & Parish Institutions in the Long 14th Century** (*Primary Period Work / Event*, 14th–early 15th c. · Kutná Hora & Sedlec Abbey): Documents the historical tensions around Wenceslaus IV's weakening Prague groschen, Italian Court coiners, Czech hewers vs. German foremen, and Sedlec Abbey's parish/burial monopoly.
  - *Citation:* Sociální studia, 'Město a společnost: Kutná Hora v dlouhém 14. století' (Masaryk University); Wenceslas II, Ius regale montanorum (c. 1300). — [Primary Edition](https://journals.muni.cz/socialni_studia/article/download/5542/4640)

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
            <h3>Visitation 1379–82 (#435)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Krč (Krcz)</p>
          <p>Nicolaus de Krcz reports that the priest refused to bury his neighbor Pesko&#x27;s deceased son for a whole day until the family paid an offertory fee.</p>
          <blockquote class="source-quote">&ldquo;Also Nicolaus de Krez says that the boy of his neighbor Pesko was dead [!] and stood an entire day unburied, for the priest did not want to allow him to be buried, unless they first had given him something for the offertory.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hlaváček, Ivan; Hledíková, Zdeňka, Protocollum visitationis archidiaconatus Pragensis annis 1379-1382 per Paulum de Janowicz, archidiaconum Pragensem, factae / Visitační protokol pražského arcijáhenství pražského arcijáhna Pavla z Janovic z let 1379-1382 (1973), p. 133 [Record #435].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1211?lpage=133" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1211/135.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Papal letters 1378–1404 (#5317)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1391 · Görlitz (Gorlicz)</p>
          <p>A petition from the parish rector claims that local Franciscan friars forcibly seized the bodies of recently deceased parishioners and buried them in their own cemetery against his protests.</p>
          <blockquote class="source-quote">&ldquo;the rector himself being unwilling and protesting, and sometimes by force and violence they seized and at their church or cemetery buried the aforementioned bodies or caused them to be buried&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Krofta, Kamil, Monumenta Vaticana res gestas Bohemica illustrantia. V. Acta Urbani VI. et Bonifatii IX. 1378-1404. (1903–⁠1904), p. 302 [Record #5317].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/235?lpage=302" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/235/328.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Kutná Hora Mining, Minting &amp; Parish Institutions in the Long 14th Century</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">14th–early 15th c. · Kutná Hora &amp; Sedlec Abbey</p>
          <p>Documents the historical tensions around Wenceslaus IV&#x27;s weakening Prague groschen, Italian Court coiners, Czech hewers vs. German foremen, and Sedlec Abbey&#x27;s parish/burial monopoly.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Sociální studia, &#x27;Město a společnost: Kutná Hora v dlouhém 14. století&#x27; (Masaryk University); Wenceslas II, Ius regale montanorum (c. 1300).</span>
            <span class="source-links"><a href="https://journals.muni.cz/socialni_studia/article/download/5542/4640" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The bios are rich and accurately reflect the quest's premise. However, both Father Sebastian and Joerg have broken sentence fragments in their `long_bio` fields containing ellipses where text was lost.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Berchta (`kkut_woman_229`) | housekeeper | villager_or_trade (~109g): clothes: Work dress; headwear: Women's straw hat | **`PASS`** | Bio and routine perfectly match her role as a strict, grieving housekeeper. |
| **target** | Father Sebastian (`kkut_additive_man_141`) | priest | clergy (~607g): clothes: Embroidered shirt; bareheaded | **`UPDATE_BIO`** | Broken sentence fragment in `long_bio` ('He considers ... a hand to rub his temples'). |
| **alt** | Joerg (`kkut_extras_man_98`) | gravedigger | labourer (~271g): headwear: Silesian cap, Coif | **`UPDATE_BIO`** | Broken sentence fragment in `long_bio` ('Just this Tuesday past, the old miner Karl died ... watches the people'). |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_lines.alt` (holder_alt): The `holder_alt` path has no dialogue with Joerg implemented (no `alt_open`, `alt_offer`, etc.). The quest magically transitions to `log_alt` without any in-quest way for the player to actually speak to Joerg to negotiate the burial.
  - **Option 1:** Add a full `alt` dialog tree for Joerg where Henry can negotiate the burial.
  - **Option 2:** Remove the `alt` path entirely if a `beat` quest cannot easily support complex `alt` dialog gating in this configuration.
- **[MAJOR] L06** (reward_world) at `npc_quest_lines.alt_groschen` (custom_mechanics): The engine configuration sets `alt_groschen='3'`, but the text, source story, and Joerg's lore explicitly say he charges four groschen for his graves.
  - **Option 1:** Update `custom_mechanics` to set `alt_groschen='4'` to match the lore.
  - **Option 2:** Change the lore and dialogue to say three groschen.

### B. Auto-Fixable by Model Pass (`7` issues)

- **[MAJOR] L02** (source_fidelity) `[fix:QUEST_TEXT]` at `npc_quest_lines.told_alt` (P7.12): Henry's `told_alt` claims he paid Joerg to bury Karl 'inside the consecrated wall'. This contradicts the source story, Joerg's bio, and flattens the intended moral dilemma of the widow accepting an unblessed grave.
  - *Proposed Rewrite:* "Father Sebastian wouldn't budge, so I paid Joerg the gravedigger to lay Karl in the unblessed corner of the yard tonight."
- **[MAJOR] L03** (source_fidelity) `[fix:QUEST_TEXT]` at `npc_quest_lines.told_alt_reply` (P7.13): Berchta happily celebrates getting a consecrated grave, missing the grim reality that her husband is in unblessed ground.
  - *Proposed Rewrite:* "Unblessed ground? Lord forgive me... But I have no more coin, and he cannot rot in the house. You did what you could. Our loft and morning bacon are yours whenever it rains."
- **[MAJOR] L04** (source_fidelity) `[fix:QUEST_TEXT]` at `npc_quest_text.log_alt` (P7.10): `log_alt` states the grave was inside the consecrated wall and the price was 3 groschen, contradicting the 4 groschen unblessed ground lore.
  - *Proposed Rewrite:* "I paid Joerg the gravedigger to lay Karl quietly in the unblessed corner of the churchyard after vespers. I should tell Berchta the grim news."
- **[MAJOR] L05** (source_fidelity) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_alt` (P7.14): `log_completed_alt` continues the consecrated ground error.
  - *Proposed Rewrite:* "Instead of paying Father Sebastian's full fee, I paid Joerg the gravedigger to bury Karl quietly outside the blessed ground. It was a bitter pill for Berchta, but she welcomed me to her loft in thanks."
- **[MINOR] L07** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.dead_reply` (P8.12): In `target_dead_confess`, Henry simply says 'Father Sebastian is dead,' but Berchta immediately accuses him of killing the priest ('You killed him?').
  - *Proposed Rewrite:* "Dead? Christ Almighty, tell me you had nothing to do with it! I wanted a burial, not a hanging! Keep away from me before the bailiff starts asking questions!"
- **[MINOR] L08** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_additive_man_141].long_bio` (Father Sebastian bio): Father Sebastian's `long_bio` has a broken sentence fragment: 'He considers ... a hand to rub his temples'.
  - *Proposed Bio Update:* "Father Sebastian wakes before dawn in the cold stone of the parish house, a building that always feels too large and too empty. He begins his day with the canonical hours, murmuring the Latin responses alone before walking across the yard to unlock the heavy timber doors of the church. He spends his mornings tending to the altar and hearing the endless, petty sins of the Kuttenberg commoners. At midday, he breaks his fast with a heel of bread and a cup of watered wine, reviewing the parish ledgers. The Cistercians of Sedletz Abbey demand a strict accounting of every groschen owed for baptisms, weddings, and burials. In the afternoons, he walks the streets of his parish, visiting the sick and reminding the healthy of their tithes. By dusk, he returns to the parish house, rubbing his temples in sheer exhaustion. He sleeps on a narrow pallet, kept awake by the fear that he has not collected enough coin to satisfy his superiors. He knows the household at Platnerska well, as they are among his most stubborn parishioners. When stressed, he often uses a hand to rub his temples, closing his eyes as if praying for patience. His favourite word is 'duty', and he refuses to curse, though his tone can turn ice-cold. He is vain about his standing as an educated man among illiterate miners, but he is deeply frightened of the monks at Sedletz, terrified they will cast him out to become a wandering beggar if his ledgers do not balance."
- **[MINOR] L09** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_extras_man_98].long_bio` (Joerg bio): Joerg's `long_bio` has a broken sentence fragment: 'Just this Tuesday past, the old miner Karl died ... watches the people of Kuttenberg'.
  - *Proposed Bio Update:* "Joerg wakes before the bells of Saint Barbara's ring the morning. He sleeps in a small cot in the bell ringer's shed, wrapped in two wool blankets that smell faintly of turned earth and sour ale. His days are measured by the swing of his spade and the depth of the holes he digs in the churchyard. The town is gripped by winter sickness, and the graves are filling faster than the priests can bless them. By midday, Joerg is usually leaning heavily on his shovel, wiping sweat from his brow and laughing loudly at his own bleak jokes. He charges four groschen for a quiet spot outside the blessed ground, a price that keeps him in ale and bread when the abbey's official fees are too steep for the poorest folks. He has no love for Father Sebastian, the parish priest who answers to Sedletz Abbey. Joerg considers the man a coward who hides behind the Cistercian ledgers instead of doing what is right for his flock. Just this Tuesday past, the old miner Karl died in his bed. Now Joerg watches the people of Kuttenberg walk past his churchyard and calculates their worth by how much soil they will displace. He is a cynic who knows exactly what people amount to when they stop breathing, but he still feels a twinge of guilt over old Karl sitting unburied in that house, waiting for a priest who cares more for a missing piece of war gear than a dead miner's soul."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Berchta"]) --> Offer["Offer (beat)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Father Sebastian"]
    Target -- "persuade" --> TurnIn["Return to Berchta"]
    Target -- "threaten" --> TurnIn["Return to Berchta"]
    Target -- "pay" --> TurnIn["Return to Berchta"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean, well-written exposition and resolution. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Exposition is safely handled without requiring 'more' nodes. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Fallback to threaten works seamlessly. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Valid and satisfying intimidation of a greedy official. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 6 groschen | **PASS** | Brilliant narrative touch where Henry quietly pays but tells Berchta the priest waived the fee to spare her pride. |
| `beat_fought` | Beat Target in Fistfight (`fought`) | `fought` | — | **MINOR_ISSUES** | Fistfighting a priest is narratively jarring, but Berchta's shocked reaction sells it well enough. |
| `holder_alt` | Resolve via Joerg (`alt`) | `alt` | — | **BROKEN** | No dialogue implemented for Joerg; the path magically skips to the journal. The text also contradicts lore about unblessed ground. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Berchta instantly knows Henry killed the priest despite Henry only saying he is dead. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean refusal. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Berchta | `kkut_woman_229` | Kuttenberg | `(3198.0, 747.0, 0.0)` | `#player:SetWorldPos({x=3198.0, y=747.0, z=0.0})` |
| **target** | Father Sebastian | `kkut_additive_man_141` | Kuttenberg | `(3100.2, 961.1, 63.5)` | `#player:SetWorldPos({x=3100.2, y=961.1, z=63.5})` |
| **alt** | Joerg | `kkut_extras_man_98` | Kuttenberg | `(3410.5, 752.2, 40.1)` | `#player:SetWorldPos({x=3410.5, y=752.2, z=40.1})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Berchta):** *"God's nails, don't just stand there if you've got two working hands. Are you looking for work or not?"*
2. **Pick Choice:** `"You look like you're short on help. What's the matter?"` → **Henry:** *"You look like you're short on help. What's the matter?"*
3. **Berchta:** *"Karl died Tuesday, and Father Sebastian demands the full burial fee. I only have a few groschen. Make him waive the rest, and you can sleep in our stable loft any wet night, with bread and bacon in the morning."*
4. **Pick Choice:** `"Why won't he just take what you have?"` → **Henry:** *"Why won't he just take what you have?"*
5. **Berchta:** *"He claims the monks at Sedletz are squeezing him. I say he's a coward hiding behind their ledgers, and I won't beg him again."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Berchta:** *"Praise be. Father Sebastian keeps by the church, though Joerg the gravedigger by Saint Barbara's yard knows every corner the priests never check."*
8. **HUD Objective:** `Make Father Sebastian waive Karl's burial fee.`
9. **Journal Entry:** *"Berchta's husband Karl died, and Father Sebastian won't bury him without the full abbey fee. I need to find the priest by the church and change his mind."*
10. **Pick Choice:** `"Berchta sent me. Her husband Karl is dead in her house, and she wants you to waive the rest of the burial fee."` → **Henry:** *"Berchta sent me. Her husband Karl is dead in her house, and she wants you to waive the rest of the burial fee."*
11. **Father Sebastian:** *"I cannot! The Cistercians demand their due, and I've already been rebuked for waiving fees this month. The law is the law."*
12. **Pick Choice:** `"You're a priest. Will you really let a good Christian rot in his own bed over a few missing coins?"` → **Henry:** *"You're a priest. Will you really let a good Christian rot in his own bed over a few missing coins?"*
13. **Father Sebastian:** *"Lord forgive me, very well. Tell her I'll look the other way this once."*
14. **Opening Greeting (Berchta):** *"Have you knocked some sense into Father Sebastian, fellah? My poor Karl needs the earth, but the church won't budge till they've bled me dry."*
15. **Pick Choice:** `"It's settled. He's agreed to take what you have and waive the rest."` → **Henry:** *"It's settled. He's agreed to take what you have and waive the rest."*
16. **Berchta:** *"God bless you. He'll get what I have and no more. The stable loft is yours any wet night, with bread and bacon in the morning."*
17. **Journal Entry:** *"I managed to talk Father Sebastian into waiving the rest of the fee by questioning his Christian charity. I told Berchta, and she gave me what she promised."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're short on help. What's the m…"` → `"I'll help you."` → `"Berchta sent me. Her husband Karl is dead in her…"` → `"You're a priest. Will you really let a good Chri…"` → `"It's settled. He's agreed to take what you have …"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're short on help. What's the m…"` → `"Why won't he just take what you have?"` → `"I'll help you."` → `"Berchta sent me. Her husband Karl is dead in her…"` → `"You're a priest. Will you really let a good Chri…"` → `"Berchta sent me. Her husband Karl is dead in her…"` → `"Waive the fee, or I'll make sure you need a prie…"` → `"It's settled. He's agreed to take what you have …"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're short on help. What's the m…"` → `"Why won't he just take what you have?"` → `"I'll help you."` → `"Berchta sent me. Her husband Karl is dead in her…"` → `"Waive the fee, or I'll make sure you need a prie…"` → `"It's settled. He's agreed to take what you have …"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 6 groschen)*: `"You look like you're short on help. What's the m…"` → `"Why won't he just take what you have?"` → `"I'll help you."` → `"Berchta sent me. Her husband Karl is dead in her…"` → `"Here, take this silver. It covers the rest of th…"` → `"It's settled. He's agreed to take what you have …"`
- **`beat_fought`** (Beat Target in Fistfight (`fought`)): `"You look like you're short on help. What's the m…"` → `"Why won't he just take what you have?"` → `"I'll help you."` → `"I knocked him down. He'll waive the rest of the …"`
- **`holder_alt`** (Resolve via Joerg (`alt`)): `"You look like you're short on help. What's the m…"` → `"Why won't he just take what you have?"` → `"I'll help you."` → `"Father Sebastian wouldn't budge, so I paid Joerg…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're short on help. What's the m…"` → `"I'll help you."` → `"Father Sebastian is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're short on help. What's the m…"` → `"Why won't he just take what you have?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 1ad9b30cd309
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 1ad9b30cd309 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 1ad9b30cd309 --all-paths
```

