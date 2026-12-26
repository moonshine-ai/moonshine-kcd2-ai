# A Paper Shield (`3eed24aca42f`) — Score: **75.7 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Blind Eye* (`who-guards-the-guardsmen`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `6` (`11/19` scripted sequences covered)
- **Follows**: `ba0f7a14012f` (on `truth|quiet`)

## 1. Executive Summary & Scorecard

**Summary:** A structurally tight, rewarding retrieval quest that smartly adapts the 'A Blind Eye' source story. By placing the insurance letter in the hands of a camp soldier rather than requiring a full bandit-camp raid, the scene maintains the source's moral tension (keeping the letter as leverage vs. reporting) while fitting neatly into the urban guard ecology. The primary issues are minor anachronisms ('minutes', 'magistrate', 'shiny badge') and a journal bleed on the threaten path that incorrectly assumes a physical fight occurred.

**Player Experience:** The player follows up on the previous quest's revelation, stepping into a tense standoff between a terrified informant and a cynical soldier. The dialogue is snappy, and rewarding the player with mace/axe training rather than groschen creates a memorable and highly valuable payoff. The branches accommodate multiple playstyles smoothly.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **14.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **75.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | The plot causality is rock solid and the stakes are human and clear. The only flaw is a journal entry that claims Henry committed physical violence when he only used verbal intimidation. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Information flows perfectly. The minimal exposition path is fully supported by the initial offer, and there are no magical leaps in logic on alternate paths. |
| **Voice & Journal Fluency** | **4 / 5** | NPCs and Henry mostly sound authentic to their class, though a few lines lean on modern idioms ('Wait a minute', 'shiny badge') or generic fallback openers. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Overall strong, but slips slightly with the use of 'minutes' for distance and 'magistrate' rather than Captain or Bailiff for local authority. |
| **Fun, Stakes & Agency** | **5 / 5** | The non-monetary heavy weapons training reward is a fantastic motivator, and the conflict between the two men is compelling and grounded. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Blind Eye*) | **`SYMPATHETIC`** | Compressing the trip to an active bandit camp into confronting a corrupt royal camp soldier (Hermann) is an excellent editorial choice that preserves the 'insurance' dilemma, the target's fear of reprisal, and the skill-training reward while keeping the scope grounded. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Aligns perfectly with the 1399 Rožmberk and 1419 Jihlava execution records detailing systemic collusion between local officials, innkeepers, and highwaymen. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Rožmberk execution book (#191)** (*14th-c. Bohemian Archival Parallel*, 1399 · Dubá): 1399 Rožmberk execution confession revealing armed retainers and local officials colluding with highwaymen to ambush merchants' caravans. (Archival summary: Jakeš from Zhoř confesses under torture that he and other servants captured a merchant from Lübeck and his four companions, delivering them and their goods to Lord Vaněk and his burgrave at Dubá.)
  - *Citation:* Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 48 [Record #191]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1378?lpage=48) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1378/48.jpg)
  - *Primary Excerpt (trans.):* "Jakeš from Zhoř confessed on torture that he and Šiška and Mikuláš and Petr, servants of Lord Vaněk of Dubá, having captured Petr the Merchant of Lübeck and his four merchant companions with all their merchandise, led them to Lord Vaněk at Dubá, and Vaník t..."
- **Jihlava execution records (#4758)** (*14th-c. Bohemian Archival Parallel*, 1419 · Sswybie): Jihlava execution record of insiders tipping off highway robbers about merchant wagons leaving town. (Archival summary: Under torture, a captured thief reports that an innkeeper named Smil is in league with all the thieves. He provides them a hideout and tips them off whenever a merchant's cart passes.)
  - *Citation:* Hoffmann, František, Archiv český, čili, Staré písemné památky české i moravské sebrané z archivů domácích i cizích. Díl XXXVIII. Popravčí a psanecké zápisy jihlavské z let 1405-1457 (2000), p. 75 [Record #4758]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1326?lpage=75) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1326/113.jpg)
  - *Primary Excerpt (trans.):* "In Sswyba innkeeper Smyl. With him all thieves have a hideout and he has a league with them. When some cart goes or a merchant, then he immediately betrays them to Bítov or to Drozdovice or to Karlštejn in Podolí."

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
            <h3>Rožmberk execution book (#191)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1399 · Dubá</p>
          <p>1399 Rožmberk execution confession revealing armed retainers and local officials colluding with highwaymen to ambush merchants&#x27; caravans. (Archival summary: Jakeš from Zhoř confesses under torture that he and other servants captured a merchant from Lübeck and his four companions, delivering them and their goods to Lord Vaněk and his burgrave at Dubá.)</p>
          <blockquote class="source-quote">&ldquo;Jakeš from Zhoř confessed on torture that he and Šiška and Mikuláš and Petr, servants of Lord Vaněk of Dubá, having captured Petr the Merchant of Lübeck and his four merchant companions with all their merchandise, led them to Lord Vaněk at Dubá, and Vaník the burgrave, he rece...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 48 [Record #191].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1378?lpage=48" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1378/48.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Jihlava execution records (#4758)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1419 · Sswybie</p>
          <p>Jihlava execution record of insiders tipping off highway robbers about merchant wagons leaving town. (Archival summary: Under torture, a captured thief reports that an innkeeper named Smil is in league with all the thieves. He provides them a hideout and tips them off whenever a merchant&#x27;s cart passes.)</p>
          <blockquote class="source-quote">&ldquo;In Sswyba innkeeper Smyl. With him all thieves have a hideout and he has a league with them. When some cart goes or a merchant, then he immediately betrays them to Bítov or to Drozdovice or to Karlštejn in Podolí.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hoffmann, František, Archiv český, čili, Staré písemné památky české i moravské sebrané z archivů domácích i cizích. Díl XXXVIII. Popravčí a psanecké zápisy jihlavské z let 1405-1457 (2000), p. 75 [Record #4758].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1326?lpage=75" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1326/113.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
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

### B. Auto-Fixable by Model Pass (`8` issues)

- **[MAJOR] L01** (epistemic) at `npc_quest_text.log_completed_threatened` (P4.17): Journal text 'I slapped Hermann around a little' claims Henry committed physical violence, which contradicts the `threaten_yes` path where Hermann verbally surrenders the letter without a fight.
  - *Proposed Rewrite:* "I threatened Hermann until he handed over the sealed letter, and brought it back to Jezhek. He had his proof, and taught me how to use a mace."
- **[MINOR] L06** (bible_period) at `npc_quest_lines.more` (P1.03): Henry suggests going to the 'magistrate'. In 1403 Kuttenberg, the local authority would be the Captain or the Bailiff.
  - *Proposed Rewrite:* "<Response Role="HENRY"><Text>Why don't you just tell the Captain of the guards?</Text></Response>"
- **[MINOR] M03** (bible_period) at `npc_quest_lines.agreed` (P1.06): Matched `few minutes' walk`: Modern time unit (`minute`/`minutes`) prohibited by `bible.md` §5.3 & §8. — Uses the modern time unit 'few minutes' walk', prohibited by bible.md.
  - *Current:* "Praise be! You'll find him in the meadow, right by Pach. It's just a few minutes' walk south-west from here. Look for the muddy tents."
  - *Proposed Rewrite:* "<Response Role="JEZHEK"><Text>Praise be! You'll find him in the meadow, right by Pach. It's just a short walk south-west from here. Look for the muddy tents.</Text></Response>"
- **[MINOR] M04** (bible_period) at `npc_quest_lines.greet_settle_unasked` (M04): Matched `Wait a minute`: Modern time unit (`minute`/`minutes`) prohibited by `bible.md` §5.3 & §8. — Uses the modern idiom 'Wait a minute', prohibited by bible.md.
  - *Current:* "Wait a minute, is that my sealed letter? How in God's name did you get that back from Hermann?"
  - *Proposed Rewrite:* "<Response Role="JEZHEK"><Text>Hold on, is that my sealed letter? How in God's name did you get that back from Hermann?</Text></Response>"
- **[MINOR] M05** (bible_period) at `npc_quest_lines.persuade` (P1.11): Matched `town watch`: Wrong civic institution; 1403 Kuttenberg/Trosky law is enforced by the `bailiff`, `catchpoles`, or `guards` (`SKILL.md` §10.B). — Refers to the 'town watch'. The more appropriate KCD2 localized terminology is 'town guards'.
  - *Current:* "You don't need a fight with the town watch over one piece of parchment."
  - *Proposed Rewrite:* "<Response Role="HENRY"><Text>You don't need a fight with the town guards over one piece of parchment.</Text></Response>"
- **[POLISH] L08** (bible_period) at `npc_quest_lines.refuse` (P1.10): Hermann calls Jezhek a 'boy with a shiny badge', which evokes a modern police trope. A tabard or livery fits 1403 better.
  - *Proposed Rewrite:* "<Response Role="HERMANN"><Text>That paper is my insurance against the guards. You think I'll just give it away to some boy in his new tabard? Not a chance.</Text></Response>"
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (P1.01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty response, leaving the giver silently staring before the dialogue menu opens.
  - *Proposed Rewrite:* "<Response Role="JEZHEK"><Text>Over here, Henry. Keep your voice down.</Text></Response>"
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (P1.01): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses the generic fallback `opener` rather than reacting to Jezhek's nervous, shoulder-glancing demeanour established in his bio.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "<Response Role="HENRY"><Text>You're looking jumpy. Is everything alright?</Text></Response>"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Jezhek"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Hermann"]
    Target -- "persuade" --> TurnIn["Return to Jezhek"]
    Target -- "threaten" --> TurnIn["Return to Jezhek"]
    Target -- "pay" --> TurnIn["Return to Jezhek"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows cleanly; narrative stakes are clearly communicated. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | The offer gives enough context for Henry to proceed without asking 'more'. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Mechanically correct; the threat fails, leading to implied offscreen gameplay/theft to acquire the item. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Journal log bleed: states Henry slapped Hermann around, but the dialogue shows a peaceful (if tense) surrender without blows. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Trading 10 groschen for heavy weapons training is an excellent bargain for the player. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit with appropriate shrug journal. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Jezhek | `kkut_man_286` | Kuttenberg | `(3181.1, 966.3, 57.8)` | `#player:SetWorldPos({x=3181.1, y=966.3, z=57.8})` |
| **target** | Hermann | `kkut_man_326` | Kuttenberg | `(2781.5, 644.5, 35.8)` | `#player:SetWorldPos({x=2781.5, y=644.5, z=35.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Jezhek:** *"You kept my secret. The guards pass messages to the camp in sealed letters, and I need one as proof to stop them. Hermann has one with a thumbprint in the wax. Bring it, and I'll teach you the mace and axe."*
3. **Pick Choice:** `"Why don't you just tell the magistrate?"` → **Henry:** *"Why don't you just tell the magistrate?"*
4. **Jezhek:** *"A known informer doesn't last a week on the watch. They'd find me in an alley with my legs broken."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Jezhek:** *"Praise be! You'll find him in the meadow, right by Pach. It's just a few minutes' walk south-west from here. Look for the muddy tents."*
7. **HUD Objective:** `Retrieve the sealed letter from Hermann.`
8. **Journal Entry:** *"Jezhek wants me to get a sealed letter back from Hermann, a soldier encamped in the meadow to the south-west. With it in hand, he can stop the older guards from thieving."*
9. **Pick Choice:** `"I've come for Jezhek's sealed letter."` → **Henry:** *"I've come for Jezhek's sealed letter."*
10. **Hermann:** *"That paper is my insurance against the watchmen. You think I'll just give it away to a boy with a shiny badge? Not a chance."*
11. **Pick Choice:** `"You don't need a fight with the town watch over one piece of parchment."` → **Henry:** *"You don't need a fight with the town watch over one piece of parchment."*
12. **Hermann:** *"Sakra. Fine, take it. I've got enough trouble waiting for my wages without looking over my shoulder for guards."*
13. **Journal Entry:** *"I have the sealed letter from Hermann. I should take it back to Jezhek."*
14. **Opening Greeting (Jezhek):** *"Have you had any luck with Hermann yet? I really need that sealed letter back before he does something stupid with it."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Jezhek:** *"God's breath, you actually got it! Now those bastards will have to listen to me. Come here, let me show you how to swing that mace properly."*
17. **Journal Entry:** *"I managed to talk Hermann into handing over the sealed letter and gave it to Jezhek. He had his proof against the guards, and taught me how to use a mace."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I've come for Jezhek's sealed letter."` → `"You don't need a fight with the town watch over …"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why don't you just tell the magistrate?"` → `"I'll help you."` → `"I've come for Jezhek's sealed letter."` → `"You don't need a fight with the town watch over …"` → `"Hand it over now, or I'll beat you until you can…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why don't you just tell the magistrate?"` → `"I'll help you."` → `"I've come for Jezhek's sealed letter."` → `"Hand it over now, or I'll beat you until you can…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"Is there anything I can help you with?"` → `"Why don't you just tell the magistrate?"` → `"I'll help you."` → `"I've come for Jezhek's sealed letter."` → `"I'll pay a bit of silver for your trouble."` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why don't you just tell the magistrate?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 3eed24aca42f
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 3eed24aca42f --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 3eed24aca42f --all-paths
```

