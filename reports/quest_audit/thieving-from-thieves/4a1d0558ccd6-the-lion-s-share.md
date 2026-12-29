# The Lion's Share (`4a1d0558ccd6`) — Score: **81.3 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Silver Linings* (`thieving-from-thieves`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `6` (`12/22` scripted sequences covered)
- **Follows**: `7f9b10570ff1` (on `any`)

## 1. Executive Summary & Scorecard

**Summary:** A strong third installment in the 'Silver Linings' chain that correctly resolves the stolen chest plot. The dialogue and character voices are excellent, and the historic parallels to Rožmberk execution records of thieving gangs splitting loot are well-grounded. The main issues are minor narrative slips: Eberhard refers to his criminal operation as a 'guild,' and the journal logs for the persuaded/threatened paths incorrectly mention a food reward instead of the scholar's book actually given in the dialogue.

**Player Experience:** Players continue to act as an out-of-town buyer, extracting the final piece of the stolen loot. The multiple paths (pay, persuade, threaten) are satisfying, and the chained transition into the final confrontation (telling Divish to leave town) happens seamlessly at hand-in.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.4** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **81.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Plot and causality are solid, but Eberhard referring to his criminal fence ring as a 'guild' is a thematic slip, and the journal logs contradict the reward given in the scene. |
| **Epistemic Hygiene & Stitching** | **5 / 5** | Zero leaks. The dialogue paths handle minimal exposition gracefully, and Divish's ungated opinions fit without spoiling the quest. |
| **Voice & Journal Fluency** | **5 / 5** | Voices are excellent. Divish's swearing by Saint Barbara fits his history as a former mine wagon guard. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | No anachronisms, handles Kuttenberg geography well, and fits the scale of a mundane local squabble perfectly. |
| **Fun, Stakes & Agency** | **4 / 5** | A compelling multi-part conclusion that offers multiple satisfying mechanical approaches (steal/pay/threaten). |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *Silver Linings*) | **`SYMPATHETIC`** | Faithfully adapts the 'thieving-from-thieves' plot from the source, splitting it cleanly across a nested chain. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Excellent parallel to the 1389 and 1401 Rožmberk execution book records of organized gangs fencing stolen goods and turning on one another. |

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

### NPC Bio, Role & Action Consistency (`CONSISTENT`)

Cast bios perfectly reflect the internal gang tension. Divish's appearance as an aging ruffian in a cellar, and Eberhard's slightly better status as the fence with a locked room, match their world states and routines.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Eberhard the Hook (`kkut_additive_man_59`) | ruffian | armed (~1274g): armour: Short gambeson; clothes: Ordinary coat; headwear: Steel skullcap, Simple hood | **`PASS`** | Routine and bio match his role as the fence. |
| **target** | Divish the Pole (`kkut_additive_man_58`) | ruffian | armed (~387g): armour: Couters with rondel, Gambeson worn; clothes: Ordinary coat; headwear: Beggar's hood | **`PASS`** | Routine and appearance match the aging ruffian. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (reward_world) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_persuaded` (P1.21): The journal claims Eberhard 'promised me food from his table' (likely leftover from early slate text), but in the actual hand-in dialogue (`thanks`), Eberhard rewards Henry with a bound scholar's book.
  - *Proposed Rewrite:* "I managed to talk Divish into handing over the silver brooch without a fight, and returned it to Eberhard, who gave me a scholar's book as a reward."
- **[MAJOR] L02** (reward_world) `[fix:QUEST_TEXT]` at `npc_quest_lines.log_completed_threatened` (P4.21): Similar to the persuade log, this journal mentions 'a bite from his table' instead of the scholar's book given in dialogue.
  - *Proposed Rewrite:* "I threatened Divish with a thrashing and he handed over the silver brooch. I gave it back to Eberhard, who rewarded me with a scholar's book."
- **[MINOR] L03** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.offer` (P1.03): Eberhard claims he needs the brooch 'for the guild'. Eberhard is a common fence and part of a criminal gang of ruffians; he does not belong to a formal Kuttenberg guild.
  - *Proposed Rewrite:* "Divish took my chest and kept the silver hunting-horn brooch. Get it back, and I'll give you a scholar's bound book from that same chest."
- **[MINOR] L04** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_text.log_giver_dead` (DEAD.01): Refers to Eberhard joining a guild, continuing the erroneous idea that the thieves' ring is a formal guild.
  - *Proposed Rewrite:* "Eberhard the Hook is dead, so he will not be fencing any more goods. At least I can sell his silver brooch."
- **[POLISH] L05** (narrative_sense) `[fix:QUEST_TEXT]` at `06d4f43b3574:npc_quest_lines.agreed` (P1.20): In the auto-triggered follow-up quest dialogue, Eberhard says 'Go to the Italian Court' (offer) but then says 'He's still loitering right by the smithy' (agreed). Divish is at the Italian Court; Richard Ramhead was the one by the smithy.
  - *Proposed Rewrite:* "Thank God. He's still loitering by the Italian Court. Make sure he knows I mean it."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Eberhard the Hook"]) --> Offer["Offer (retrieve)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Divish the Pole"]
    Target -- "persuade" --> TurnIn["Return to Eberhard the Hook"]
    Target -- "threaten" --> TurnIn["Return to Eberhard the Hook"]
    Target -- "pay" --> TurnIn["Return to Eberhard the Hook"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Journal log misstates the reward. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Journal log misstates the reward. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **MINOR_ISSUES** | Journal log misstates the reward. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Journal log misstates the reward. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Journal log correctly mentions the scholar's book. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Clean exit. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Eberhard the Hook | `kkut_additive_man_59` | Kuttenberg | `(3164.0, 478.2, 39.2)` | `#player:SetWorldPos({x=3164.0, y=478.2, z=39.2})` |
| **target** | Divish the Pole | `kkut_additive_man_58` | Kuttenberg | `(3162.8, 477.8, 39.2)` | `#player:SetWorldPos({x=3162.8, y=477.8, z=39.2})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Eberhard the Hook):** *"You there! I have one last job for you, and it's the most important of all."*
2. **Pick Choice:** `"You look anxious. Have you found out who has the rest of your silver?"` → **Henry:** *"You look anxious. Have you found out who has the rest of your silver?"*
3. **Eberhard the Hook:** *"Divish took my chest and kept the silver hunting-horn brooch I need for the guild. Get it back, and I'll give you a scholar's bound book from that same chest."*
4. **Pick Choice:** `"Why would he steal from his own company?"` → **Henry:** *"Why would he steal from his own company?"*
5. **Eberhard the Hook:** *"Because he thinks he kept us fed through the hard times and is owed. But taking a man's locked chest is pure treachery."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Eberhard the Hook:** *"Thank God. You'll find him hanging around the Italian Court, or the tavern by the lower wall. Don't let him talk his way out of it."*
8. **HUD Objective:** `Get the silver brooch from Divish the Pole.`
9. **Journal Entry:** *"Eberhard wants his silver brooch back from Divish. I can usually find Divish hanging around the Italian Court or the tavern by the lower wall."*
10. **Pick Choice:** `"I hear you have a silver hunting horn brooch for sale."` → **Henry:** *"I hear you have a silver hunting horn brooch for sale."*
11. **Divish the Pole:** *"Maybe I do. But I don't know you, lad. How do you know what I have in my pockets?"*
12. **Pick Choice:** `"I'm a buyer from out of town, and I ask no questions. Name your price, and you won't have to look over your shoulder."` → **Henry:** *"I'm a buyer from out of town, and I ask no questions. Name your price, and you won't have to look over your shoulder."*
13. **Divish the Pole:** *"Sakra. Fine, take it. It's too fine a piece to fence locally anyway."*
14. **Journal Entry:** *"I have the silver brooch from Divish the Pole. I should take it back to Eberhard the Hook."*
15. **Opening Greeting (Eberhard the Hook):** *"Have you managed to get my silver brooch back from Divish yet? I need it to settle my own debts."*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Eberhard the Hook:** *"You actually got my brooch back! Thank God. Here, take this bound scholar's book from the chest, I've no use for Latin ink."*
18. **Eberhard the Hook:** *"Divish still has the rest of the silver from my chest. He'll cut my throat to keep me quiet. Go to the Italian Court and tell him to leave Kuttenberg. If he goes, I'll give you the key to our shared chest."*
19. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
20. **Eberhard the Hook:** *"Thank God. He's still loitering right by the smithy. Make sure he knows I mean it."*
21. **Journal Entry:** *"I managed to talk Divish into handing over the silver brooch without a fight, and returned it to Eberhard, who promised me food from his table."*
22. **HUD Objective:** `[Chained Follow-Up Quest `06d4f43b3574` Automatically Activated]`

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look anxious. Have you found out who has the…"` → `"I'll help you."` → `"I hear you have a silver hunting horn brooch for…"` → `"I'm a buyer from out of town, and I ask no quest…"` → `"I have what you asked for."` → `"I'll help you."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look anxious. Have you found out who has the…"` → `"Why would he steal from his own company?"` → `"I'll help you."` → `"I hear you have a silver hunting horn brooch for…"` → `"I'm a buyer from out of town, and I ask no quest…"` → `"I hear you have a silver hunting horn brooch for…"` → `"Give me the brooch, or I'll give you a thrashing…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look anxious. Have you found out who has the…"` → `"Why would he steal from his own company?"` → `"I'll help you."` → `"I hear you have a silver hunting horn brooch for…"` → `"Give me the brooch, or I'll give you a thrashing…"` → `"I have what you asked for."` → `"I'll help you."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look anxious. Have you found out who has the…"` → `"Why would he steal from his own company?"` → `"I'll help you."` → `"I hear you have a silver hunting horn brooch for…"` → `"How about I give you ten groschen for it right n…"` → `"I have what you asked for."` → `"I'll help you."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look anxious. Have you found out who has the…"` → `"Why would he steal from his own company?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 4a1d0558ccd6
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 4a1d0558ccd6 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 4a1d0558ccd6 --all-paths
```

