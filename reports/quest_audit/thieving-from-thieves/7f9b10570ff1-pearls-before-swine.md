# Pearls Before Swine (`7f9b10570ff1`) — Score: **67.0 / 100** (`NEEDS_HUMAN_DECISION`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Silver Linings* (`thieving-from-thieves`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P2_HIGH_POTENTIAL_HUMAN_CALL` | **Paths Walked**: `6` (`12/22` scripted sequences covered)
- **Follows**: `f714312ba1c8` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** The quest functions as a logical middle link in the 'Silver Linings' fencing chain, but suffers from several narrative and epistemic oversights. Henry's journal magically hallucinates the exact 25 groschen reward amount, Eberhard promises a reward from a chest he currently doesn't possess, and Henry's undercover dialogue sounds more like a town guard investigating a crime than a discreet fence. Furthermore, the target NPC's physical model fundamentally contradicts his written bio.

**Player Experience:** The core gameplay loop of posing as a fence to buy stolen goods from suspicious thieves is engaging and works well. However, players paying attention will be confused when Eberhard promises them a book from a chest that was stolen and is still missing, and the immersion breaks slightly when Henry's dialogue lacks the subtlety of an actual fence.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **18.6** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **67.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **3 / 5** | Eberhard promises a book from his stolen chest in the follow-up hook, which is logically impossible since Divish still has the chest. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | The journal on the pay branch magically records returning the necklace 'for twenty-five' groschen, a sum Eberhard never stated in dialogue. |
| **Voice & Journal Fluency** | **4 / 5** | Mostly solid, but Henry's opener ('I hear you have a pearl necklace you're looking to sell') is too blunt for an undercover fence, sounding more like an investigator. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Good street-level criminal texture, though phrases like 'I'll pay you' and 'I'm ruined' feel slightly modern or melodramatic. |
| **Fun, Stakes & Agency** | **4 / 5** | The premise of playing a fence to trick thieves is highly engaging and well-supported by the multiple resolution paths. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Silver Linings*) | **`SYMPATHETIC`** | The scene accurately adapts the second phase of the source story, successfully forcing Henry to trick the gang members one by one to confirm the inside job. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The dynamics of fencing, stolen goods, and gang betrayal align perfectly with the 1389 and 1401 Rožmberk execution records documenting receivers who double-crossed thieves. |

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

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

John Goathead's entire persona and dialogue revolve around his fury at Menhard for pawning his gambeson, yet his 3D model is visibly wearing a gambeson. Additionally, his combat level is set to 'none', which breaks the intended arc climax where the gang fights Henry to the death.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Eberhard the Hook (`kkut_additive_man_59`) | ruffian | armed (~1274g): armour: Short gambeson; clothes: Ordinary coat; headwear: Steel skullcap, Simple hood | **`PASS`** | Bio and routine align adequately for a fence. |
| **target** | John Goathead (`kkut_additive_man_60`) | ruffian | armed (~1419g): armour: Gambeson short, Couters; clothes: Ordinary coat; headwear: Steel skullcap, Wanderer's hood | **`RECAST_NPC`** | Wearing a gambeson while complaining it was pawned; combat_level=none prevents him from participating in the lethal climax. |

## 2. Actionable Issues

### A. Requires Human Input (`1` issue)

- **[MAJOR] L03** (npc_bio) at `npc_cast[target:kkut_additive_man_60]` (npc_person[kkut_additive_man_60].card): John Goathead's KCD2 model is wearing a 'Gambeson short', which visibly contradicts his bio, opinions, and knowledge that all complain about Menhard pawning his gambeson. Furthermore, he has combat_level=none, which breaks the story's climax where he must fight Henry.
  - **Option 1:** Recast John Goathead to a ruffian soul who does not wear a gambeson and has a combat level greater than none.
  - **Option 2:** Rewrite John's bio, card, and opinions to complain about a pawned sword instead of a gambeson, and adjust the story climax to account for his inability to fight.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_paid` (npc_quest_lines.log_completed_paid): The journal states Henry returned the necklace 'for twenty-five' groschen, but Eberhard only ever said 'I'll pay you' and 'Here's a few groschen' in dialogue.
  - *Proposed Rewrite:* "Playing the quiet buyer, I paid John Goathead fifteen groschen for the pearl necklace and returned it to Eberhard for a reward."
- **[MAJOR] L02** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` (4a1d0558ccd6:npc_quest_text.offer): Eberhard promises to give Henry a book 'from that same chest' if Henry recovers the brooch from Divish. However, Divish still has the stolen chest, so Eberhard cannot give Henry items from it.
  - *Proposed Rewrite:* "Divish took my chest and kept the silver hunting-horn brooch I need for the guild. Get it back, and I'll give you the key to the chest so you can take the rest."
- **[MINOR] L04** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.open` (npc_quest_lines.open): Henry's opener 'I hear you have a pearl necklace you're looking to sell' is too blunt and sounds like a town guard investigating a theft, rather than a fence making a discreet offer.
  - *Proposed Rewrite:* "Word is you've got something pretty you want to turn into silver."
- **[POLISH] L05** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` (npc_quest_text.offer): Eberhard's 'Without those pieces I'm ruined' is slightly melodramatic for a hardened fence, and 'I'll pay you' is a bit modern.
  - *Proposed Rewrite:* "Richard had the cup, so the rest of his company must be guilty. John Goathead has my pearl necklace with the dented clasp. Go act like a buyer again and get it back. There's good silver in it for you."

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
    Target -- "pay" --> TurnIn["Return to Eberhard the Hook"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Follow-up hook contains a logic error regarding the stolen chest. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Follow-up hook contains a logic error regarding the stolen chest. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Follow-up hook contains a logic error regarding the stolen chest. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Follow-up hook contains a logic error regarding the stolen chest. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 15 groschen | **MINOR_ISSUES** | Journal magically records the exact 25 groschen reward amount. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Eberhard the Hook | `kkut_additive_man_59` | Kuttenberg | `(3164.0, 478.2, 39.2)` | `#player:SetWorldPos({x=3164.0, y=478.2, z=39.2})` |
| **target** | John Goathead | `kkut_additive_man_60` | Kuttenberg | `(3162.9, 478.8, 39.2)` | `#player:SetWorldPos({x=3162.9, y=478.8, z=39.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Eberhard the Hook):** *"You handled Richard well. Now I need you to do the same for the next piece."*
2. **Pick Choice:** `"You said you needed another piece recovered?"` → **Henry:** *"You said you needed another piece recovered?"*
3. **Eberhard the Hook:** *"Richard had the cup, so the rest of his company must be guilty. John Goathead has my pearl necklace with the dented clasp. Without those pieces I'm ruined. Go act like a buyer again and get it back. I'll pay you."*
4. **Pick Choice:** `"Why are you so sure he was in on it?"` → **Henry:** *"Why are you so sure he was in on it?"*
5. **Eberhard the Hook:** *"He sleeps in a damp cellar while I have a proper room. He resents my silver, so he split my chest to buy his ale."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Eberhard the Hook:** *"Good. You'll find him just a few paces from here, loitering around the smithy. Look for a young lad who can't stand still and spits on the cobbles."*
8. **HUD Objective:** `Get Eberhard's pearl necklace from John Goathead.`
9. **Journal Entry:** *"Eberhard the Hook wants his pearl necklace back. He reckons John Goathead took it and will try to sell it to a stranger by the Italian Court."*
10. **Pick Choice:** `"I hear you have a pearl necklace you're looking to sell."` → **Henry:** *"I hear you have a pearl necklace you're looking to sell."*
11. **John Goathead:** *"Maybe I do. Found it abandoned, so it's mine now. But I'm waiting for a proper merchant who can give me real silver for it."*
12. **Pick Choice:** `"You don't want a real merchant asking where it came from. Hand it over, and nobody asks questions."` → **Henry:** *"You don't want a real merchant asking where it came from. Hand it over, and nobody asks questions."*
13. **John Goathead:** *"Fine, take the cursed thing. Better to be rid of it than risk the guards asking after it."*
14. **Journal Entry:** *"I have the pearl necklace from John Goathead. I should take it back to Eberhard the Hook."*
15. **Opening Greeting (Eberhard the Hook):** *"Have you seen John Goathead yet? He's bound to have my pearl necklace stashed away somewhere."*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Eberhard the Hook:** *"You have it. Good. Here's a few groschen. A man who lets his wares be taken is a man who will soon be begging in the dirt."*
18. **Eberhard the Hook:** *"Divish took my chest and kept the silver hunting-horn brooch I need for the guild. Get it back, and I'll give you a scholar's bound book from that same chest."*
19. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
20. **Eberhard the Hook:** *"Thank God. You'll find him hanging around the Italian Court, or the tavern by the lower wall. Don't let him talk his way out of it."*
21. **Journal Entry:** *"I managed to talk John Goathead into handing over the pearl necklace, and I gave it back to Eberhard."*
22. **HUD Objective:** `[Chained Follow-Up Quest `4a1d0558ccd6` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You said you needed another piece recovered?"` → `"I'll help you."` → `"I hear you have a pearl necklace you're looking …"` → `"You don't want a real merchant asking where it c…"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You said you needed another piece recovered?"` → `"Why are you so sure he was in on it?"` → `"I'll help you."` → `"I hear you have a pearl necklace you're looking …"` → `"You don't want a real merchant asking where it c…"` → `"I hear you have a pearl necklace you're looking …"` → `"Give me the necklace before I thrash you and tak…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You said you needed another piece recovered?"` → `"Why are you so sure he was in on it?"` → `"I'll help you."` → `"I hear you have a pearl necklace you're looking …"` → `"Give me the necklace before I thrash you and tak…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 15 groschen)*: `"You said you needed another piece recovered?"` → `"Why are you so sure he was in on it?"` → `"I'll help you."` → `"I hear you have a pearl necklace you're looking …"` → `"I'm buying, lad. Fifteen groschen in clean silve…"` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You said you needed another piece recovered?"` → `"Why are you so sure he was in on it?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 7f9b10570ff1
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7f9b10570ff1 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 7f9b10570ff1 --all-paths
```

