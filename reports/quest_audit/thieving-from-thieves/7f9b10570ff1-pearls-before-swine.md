# Pearls Before Swine (`7f9b10570ff1`) — Score: **80.4 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Silver Linings* (`thieving-from-thieves`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `5` (`11/21` scripted sequences covered)
- **Follows**: `f714312ba1c8` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** A solid, well-voiced second link in the 'Silver Linings' chain. Henry posing as a buyer to con a thief out of stolen goods works well, and John Goathead's dialogue is suitably indignant. The main issues are a missing `log_completed_stolen` (causing the journal to claim Henry 'scared it out of him' when stealing after a failed threaten) and an out-of-character reward promise in the chained offer for the next quest.

**Player Experience:** The player enjoys a smooth continuation of the chain. Confronting John Goathead is satisfying, especially if threatening him, which yields a great KCD-style complaint. However, if the player fails the checks and pickpockets the necklace, the journal lies about how they got it. The transition to the third quest is seamless, though Eberhard's sudden ambition to join a guild feels odd for a cellar-dwelling fence.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **23.1** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **80.4** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Clear plot and causality. The only narrative hiccup is the chained offer for the next quest, where a cellar-dwelling fence claims he's going to use a single stolen brooch to buy into a Kuttenberg guild and offers hospitality from a 'table' he doesn't own. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Zero unearned knowledge in dialogue, but the fallback journal logic causes a bleed: if the player fails to threaten John and steals the necklace instead, the journal logs `log_completed_threatened`, claiming Henry 'scared it out of him'. |
| **Voice & Journal Fluency** | **5 / 5** | Excellent voice work. John Goathead's 'Sakra, a man tries to make a little silver and gets robbed in broad daylight!' is perfect KCD2 flavor. Henry's pushback and Eberhard's dry transactional tone are spot-on. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Very strong adherence to the 1403 setting and tone. The minor deduction is for Eberhard's guild ambitions and 'my table' hospitality, which clash with his ruffian class and daily routine. |
| **Fun, Stakes & Agency** | **4 / 5** | A straightforward but fun retrieve quest. The multiple dialogue approaches (persuade, threaten) offer good roleplaying flavor, though a dedicated 'pay/buy' branch would have elevated the 'pose as a buyer' premise. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Silver Linings*) | **`SYMPATHETIC`** | Breaking the source story's complex group ambush into three individual, sequential retrieves (where Henry poses as a buyer to flush out the stolen goods) perfectly preserves the 'thieving from thieves' theme while adapting it into a highly playable, engine-friendly quest chain. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The quest's portrayal of fences, stolen silver, and internal gang disputes aligns well with the Rožmberk execution book parallels. The dialogue is authentic to the period with no anachronisms. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Rožmberk execution book (#78)** (*14th-c. Bohemian Archival Parallel*, 1389 · Netolice (Jezvin, Netolic)): 1389 Rožmberk execution confession showing Bohemian thieves stashing stolen bolts and goods with receivers who sometimes double-crossed the gang. (Archival summary: Under torture, Diviš says that Viduna stored cloth with Hlávka from Jezviny, which he had stolen near Netolice.)
  - *Citation:* Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 23 [Record #78]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1378?lpage=23) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1378/23.jpg)
  - *Primary Excerpt (trans.):* "That Diviš said that Viduna had cloth at Hlávka's from Jezviny, which he had taken at Netolice."
- **Rožmberk execution book (#185)** (*14th-c. Bohemian Archival Parallel*, 1401 · Soběslav, Písek, Krč (v Soběslavě, z Moravy do Čech, ku Piesku, mezi Krčí a Pieskem)): 1401 Rožmberk execution record of an organized gang splitting silver and fenced plunder. (Archival summary: Under torture before being hanged, Motyčka confesses that his gang rode from Moravia to Bohemia specifically to rob, ambushing merchants near Písek, stealing a fortune in silver and rosaries, and taking the merchants captive back to Moravia.)
  - *Citation:* Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 42 [Record #185]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1378?lpage=42) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1378/42.jpg)
  - *Primary Excerpt (trans.):* "Motyčka - being tortured in Soběslav and hanged there - said that he and Francús and a certain Petr the scribe, called Hladihlávek, who says he is from Záluží, Košík the shooter of Motyčka and Jan Palček with true intent rode from Moravia to Bohemia to rob..."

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
            <h3>Rožmberk execution book (#78)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1389 · Netolice (Jezvin, Netolic)</p>
          <p>1389 Rožmberk execution confession showing Bohemian thieves stashing stolen bolts and goods with receivers who sometimes double-crossed the gang. (Archival summary: Under torture, Diviš says that Viduna stored cloth with Hlávka from Jezviny, which he had stolen near Netolice.)</p>
          <blockquote class="source-quote">&ldquo;That Diviš said that Viduna had cloth at Hlávka&#x27;s from Jezviny, which he had taken at Netolice.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 23 [Record #78].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1378?lpage=23" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1378/23.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Rožmberk execution book (#185)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">1401 · Soběslav, Písek, Krč (v Soběslavě, z Moravy do Čech, ku Piesku, mezi Krčí a Pieskem)</p>
          <p>1401 Rožmberk execution record of an organized gang splitting silver and fenced plunder. (Archival summary: Under torture before being hanged, Motyčka confesses that his gang rode from Moravia to Bohemia specifically to rob, ambushing merchants near Písek, stealing a fortune in silver and rosaries, and taking the merchants captive back to Moravia.)</p>
          <blockquote class="source-quote">&ldquo;Motyčka - being tortured in Soběslav and hanged there - said that he and Francús and a certain Petr the scribe, called Hladihlávek, who says he is from Záluží, Košík the shooter of Motyčka and Jan Palček with true intent rode from Moravia to Bohemia to rob on the highways and...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Kalný, Adolf, Popravčí kniha pánů z Rožmberka (1993), p. 42 [Record #185].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1378?lpage=42" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1378/42.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MINOR] L02** (bible_period) at `npc_quest_text.offer_next` (P1.17): In the chained offer for the next quest, Eberhard claims he needs the brooch to buy into the guild and offers bread from his table. Eberhard is a ruffian renting a damp cellar; he lacks a 'table' for hospitality and cannot buy into Kuttenberg's strict guilds with a stolen brooch.
  - **Option 1:** Rewrite the chained offer in Quest 3 to: 'Denis took my chest and kept the silver hunting horn brooch. He's the last of them. Get it back, and I'll owe you a proper favour.'
  - **Option 2:** Change the reward promise to standard silver/groschen, fitting a street-level fence.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[MAJOR] L01** (epistemic) at `npc_quest_text.log_completed_stolen` (P3.22): When the player fails both persuasion and threatening (Path 3) and steals the necklace via gameplay, the quest falls back to `log_completed_threatened` ('I scared it out of him'), contradicting the failed threaten attempt.
  - *Proposed Rewrite:* "John Goathead wouldn't hand over the pearl necklace, so I had to lighten his pockets myself. I took it back to Eberhard."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence has an empty string, leaving the giver silent before the choice menu if the player walks away and returns.
  - *Proposed Rewrite:* "We're not done yet, lad. We've got more silver to recover if I'm not to be ruined."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Uses generic fallback `opener` ('Is there anything I can help you with?') instead of acknowledging that this is a continuation of the previous retrieve.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "Tell me about John Goathead and the necklace."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Eberhard the Hook"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["John Goathead"]
    Target -- "persuade" --> TurnIn["Return to Eberhard the Hook"]
    Target -- "threaten" --> TurnIn["Return to Eberhard the Hook"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Flows smoothly with good voice and logical turn-ins. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | No epistemic leaks; Eberhard explains just enough for the quest to make sense. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | When both checks fail and the player steals the item, the quest logs 'log_completed_threatened' instead of a stolen log, creating a journal contradiction. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Great character reaction from John Goathead when threatened. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard and functional. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Eberhard the Hook | `kkut_additive_man_59` | Kuttenberg | `(3164.0, 478.2, 39.2)` | `#player:SetWorldPos({x=3164.0, y=478.2, z=39.2})` |
| **target** | John Goathead | `kkut_additive_man_60` | Kuttenberg | `(3162.9, 478.8, 39.2)` | `#player:SetWorldPos({x=3162.9, y=478.8, z=39.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Eberhard the Hook:** *"Richard had the cup, so the rest of his company must be guilty. John Goathead has my pearl necklace with the dented clasp. Without those pieces I'm ruined. Go act like a buyer again and get it back. I'll pay you."*
3. **Pick Choice:** `"Why are you so sure he was in on it?"` → **Henry:** *"Why are you so sure he was in on it?"*
4. **Eberhard the Hook:** *"He sleeps in a damp cellar while I have a proper room. He resents my silver, so he split my chest to buy his ale."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Eberhard the Hook:** *"Good. You'll find him just a few paces from here, loitering around the smithy. Look for a young lad who can't stand still and spits on the cobbles."*
7. **HUD Objective:** `Get Eberhard's pearl necklace from John Goathead.`
8. **Journal Entry:** *"Eberhard the Hook wants his pearl necklace back. He reckons John Goathead took it and will try to sell it to a stranger by the Italian Court."*
9. **Pick Choice:** `"I hear you have a pearl necklace you're looking to sell."` → **Henry:** *"I hear you have a pearl necklace you're looking to sell."*
10. **John Goathead:** *"Maybe I do. Found it abandoned, so it's mine now. But I'm waiting for a proper merchant who can give me real silver for it."*
11. **Pick Choice:** `"You don't want a real merchant asking where it came from. Hand it over, and nobody asks questions."` → **Henry:** *"You don't want a real merchant asking where it came from. Hand it over, and nobody asks questions."*
12. **John Goathead:** *"Fine, take the cursed thing. Better to be rid of it than risk the guards asking after it."*
13. **Journal Entry:** *"I have the pearl necklace from John Goathead. I should take it back to Eberhard the Hook."*
14. **Opening Greeting (Eberhard the Hook):** *"Have you seen John Goathead yet? He's bound to have my pearl necklace stashed away somewhere."*
15. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
16. **Eberhard the Hook:** *"You have it. Good. Here's a few groschen. A man who lets his wares be taken is a man who will soon be begging in the dirt."*
17. **Eberhard the Hook:** *"Denis took my chest and kept the silver hunting horn brooch. I need it to buy my way into the guild. Get it back, and I'll give you a loaf or a sausage from my table whenever you pass."*
18. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
19. **Eberhard the Hook:** *"Thank God. You'll find him hanging around the Italian Court, or the tavern by the lower wall. Don't let him talk his way out of it."*
20. **Journal Entry:** *"I managed to talk John Goathead into handing over the pearl necklace, and I gave it back to Eberhard."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"I hear you have a pearl necklace you're looking …"` → `"You don't want a real merchant asking where it c…"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"Is there anything I can help you with?"` → `"Why are you so sure he was in on it?"` → `"I'll help you."` → `"I hear you have a pearl necklace you're looking …"` → `"You don't want a real merchant asking where it c…"` → `"Give me the necklace before I thrash you and tak…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"Is there anything I can help you with?"` → `"Why are you so sure he was in on it?"` → `"I'll help you."` → `"I hear you have a pearl necklace you're looking …"` → `"Give me the necklace before I thrash you and tak…"` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why are you so sure he was in on it?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 7f9b10570ff1
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7f9b10570ff1 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7f9b10570ff1 --all-paths
```

