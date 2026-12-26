# The Landlord of the Dead (`1ad9b30cd309`) — Score: **80.8 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Landlord of the Dead* (`the-landlord-of-the-dead`) | **Kind**: `beat` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `7` (`12/20` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** A highly authentic, historically grounded micro-quest revolving around a mundane but poignant issue: a widow unable to afford her husband's burial fee due to the local Cistercian abbey's demands. The narrative structure, dialogue, and off-screen hospitality reward align perfectly with the KCD2 storytelling bible. However, the quest currently suffers from a blocker-level technical issue (the giver is placed in a trespass zone all day) and a noticeable mismatch between the lore's stated monetary deficit and the mechanical groschen paid.

**Player Experience:** Players will appreciate the grounded stakes and the very human dilemma of paying for a loved one's burial. The various resolution paths (threaten, persuade, pay) provide satisfying agency, and the 'pay' branch nicely incorporates a white lie to spare the widow's pride. However, players will find it frustrating to acquire the quest if they have to trespass to speak to Berchta, and paying 10 groschen when the dialogue implies a 6-groschen gap feels mechanically inconsistent.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **19.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **80.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Clear motives and logical cause-and-effect across all branches. It only loses a point due to the narrative-mechanic disconnect where Henry pays 10 groschen mechanically to cover what the story establishes as a 6-groschen shortfall. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Flawless epistemic gating. The minimal-exposition path skips the contextual dialogue about Sedletz monks squeezing the priest, but Henry's opening line to the priest does not assume this skipped knowledge. The white lie on the pay branch is perfectly handled. |
| **Voice & Journal Fluency** | **4 / 5** | Berchta's sharp, transactional tone fits her bio well, and Father Sebastian's defensiveness is believable. The 'target dead' reply is slightly clunky and repeats words, and Henry relies on a generic opener, but overall the register is very solid. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | A prime example of a 1403 Bohemia small quest. The stakes are fiercely domestic, the religious bureaucracy is depicted mundanely, and the reward of 'bread and bacon in the morning' perfectly executes the offscreen hospitality guideline. |
| **Fun, Stakes & Agency** | **4 / 5** | The premise is compelling and the 'law vs. conscience' theme is strong. It's a quick, satisfying interaction that enriches the world, though lacking a major twist. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *The Landlord of the Dead*) | **`SYMPATHETIC`** | The quest successfully preserves the core emotional tension between the desperate widow and the unyielding priest. While the original story's alternate choice to bury the body in unblessed ground via a gravedigger was cut, this is a reasonable engine-scope compression that keeps the focus firmly on the primary dispute. |
| **Primary Historical Grounding** (`3` linked sources) | **`GROUNDED`** | Excellent use of the real 1379–82 visitation records regarding corpses left unburied over offertory fees, accurately reflecting the historical tension between Kuttenberg's populace and Sedlec Abbey's burial monopoly. |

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

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[MAJOR] L02** (narrative_sense) at `npc_quest_lines.pay_groschen` (npc_quest_lines.pay): The source story and lore imply the widow needs 6 groschen (the fee is 12, she has 6), but the mechanical 'pay_groschen' value is set to 10. Henry ends up paying 10 groschen to cover a 6-groschen debt.
  - **Option 1:** Change the engine parameter 'pay_groschen' to 6 to match the existing lore.
  - **Option 2:** Update the lore so she only has 2 groschen and needs 10.
- **[MINOR] M01** (reward_world) at `npc_quest_lines.routine_day`: Quest giver spends daytime inside a private/trespass zone (`giver kkut_woman_229 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Giver Berchta is scheduled in a private trespass zone (Platnerska parcel05) all day, meaning the player will be committing a crime just to approach her and accept the quest.)
  - **Option 1:** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.
  - **Option 2:** Add an outdoor `hail` bark + `welcome=1` household trespass exemption.
  - **Option 3:** Move Berchta's daytime loitering and animal_care routine to a public area (public_by_day=1) like the street outside her house.
  - **Option 4:** Change the Platnerska parcel05 zone setting to be public during the day so Henry can walk up to her freely.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[POLISH] L05** (voice_fluency) at `npc_quest_lines.dead_reply` (npc_quest_lines.dead_reply): Berchta immediately assumes Henry murdered the priest (even if he died naturally or by guards) and repeats the word 'here' awkwardly ('find you were here!').
  - *Proposed Rewrite:* "You killed him? Christ Almighty, I wanted a burial, not a hanging! If you had a hand in it, get out of here before the guards come!"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — The walk-up greet_offer is empty, meaning Berchta stares silently until Henry initiates the dialogue.
  - *Proposed Rewrite:* "Are you looking for work, lad? Or just wandering?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the generic fallback opener instead of reacting naturally to Berchta's sharp demeanor or distress.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're carrying a heavy burden. Is there something I can help with?"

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean, logical flow with appropriate persuasion. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Epistemically sound; Henry does not magically cite the monks' ledgers if he didn't ask about them. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **WALKED** |  |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Fits Henry's character perfectly and resolves logically. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **MINOR_ISSUES** | Narrative works beautifully, but the mechanical cost (10) contradicts the lore's established gap (6). |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Berchta assumes Henry murdered the priest even if he died to outside causes, and her dialogue repeats the word 'here' awkwardly. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard, believable shrug-off. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Berchta | `kkut_woman_229` | Kuttenberg | — | — |
| **target** | Father Sebastian | `kkut_additive_man_141` | Kuttenberg | `(3100.2, 961.1, 63.5)` | `#player:SetWorldPos({x=3100.2, y=961.1, z=63.5})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Berchta:** *"Karl died Tuesday, and Father Sebastian demands the full burial fee. I only have a few groschen. Make him waive the rest, and you can sleep in our stable loft any wet night, with bread and bacon in the morning."*
3. **Pick Choice:** `"Why won't he just take what you have?"` → **Henry:** *"Why won't he just take what you have?"*
4. **Berchta:** *"He claims the monks at Sedletz are squeezing him. I say he's a coward hiding behind their ledgers, and I won't beg him again."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Berchta:** *"Praise be. You'll find him by the church, just a short walk past the tavern. Make him see reason before Karl starts to turn."*
7. **HUD Objective:** `Make Father Sebastian waive Karl's burial fee.`
8. **Journal Entry:** *"Berchta's husband Karl died, and Father Sebastian won't bury him without the full abbey fee. I need to find the priest by the church and change his mind."*
9. **Pick Choice:** `"Berchta sent me. Her husband Karl is dead in her house, and she wants you to waive the rest of the burial fee."` → **Henry:** *"Berchta sent me. Her husband Karl is dead in her house, and she wants you to waive the rest of the burial fee."*
10. **Father Sebastian:** *"I cannot! The Cistercians demand their due, and I've already been rebuked for waiving fees this month. The law is the law."*
11. **Pick Choice:** `"You're a priest. Will you really let a good Christian rot in his own bed over a few missing coins?"` → **Henry:** *"You're a priest. Will you really let a good Christian rot in his own bed over a few missing coins?"*
12. **Father Sebastian:** *"Lord forgive me, very well. Tell her I'll look the other way this once."*
13. **Opening Greeting (Berchta):** *"Have you knocked some sense into Father Sebastian, fellah? My poor Karl needs the earth, but the church won't budge till they've bled me dry."*
14. **Pick Choice:** `"It's settled. He's agreed to take what you have and waive the rest."` → **Henry:** *"It's settled. He's agreed to take what you have and waive the rest."*
15. **Berchta:** *"God bless you. He'll get what I have and no more. The stable loft is yours any wet night, with bread and bacon in the morning."*
16. **Journal Entry:** *"I managed to talk Father Sebastian into waiving the rest of the fee by questioning his Christian charity. I told Berchta, and she gave me what she promised."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"Berchta sent me. Her husband Karl is dead in her…"` → `"You're a priest. Will you really let a good Chri…"` → `"It's settled. He's agreed to take what you have …"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why won't he just take what you have?"` → `"I'll help you."` → `"Berchta sent me. Her husband Karl is dead in her…"` → `"You're a priest. Will you really let a good Chri…"` → `"Waive the fee, or I'll make sure you need a prie…"` → `"It's settled. He's agreed to take what you have …"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why won't he just take what you have?"` → `"I'll help you."` → `"Berchta sent me. Her husband Karl is dead in her…"` → `"Waive the fee, or I'll make sure you need a prie…"` → `"It's settled. He's agreed to take what you have …"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why won't he just take what you have?"` → `"I'll help you."` → `"Berchta sent me. Her husband Karl is dead in her…"` → `"Here, take this silver. It covers the rest of th…"` → `"It's settled. He's agreed to take what you have …"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"Father Sebastian is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why won't he just take what you have?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 1ad9b30cd309
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 1ad9b30cd309 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 1ad9b30cd309 --all-paths
```

