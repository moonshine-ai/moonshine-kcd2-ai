# A Sour Stomach (`5f8274531a7f`) — Score: **39.7 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Sour Stomach* (`sympathetic-magic`) | **Kind**: `ambush` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `6` (`12/19` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully adapts the historical premise of sympathetic magic and features excellent gallows humor in its giver-dead log. However, it suffers from two critical structural blockers. First, the `ambush` schema skips the confrontation with Roger, forcing a major plot reveal (Stinky William's name) into a phantom journal log. Second, the final hand-in dialogue promises a second phase (delivering a hood and silver to the magician) that the quest engine immediately aborts, leaving the player with contradictory instructions and missing items.

**Player Experience:** The player will enjoy the initial hook of a townsman suffering from a 'cursed' sour stomach. They go to the tavern, get directed to a graveyard, and survive an ambush. But upon returning, they'll be confused when the journal claims they interrogated Roger without any dialogue occurring. Finally, when reporting back to Ernest, they are told to take his hood and silver to the slum, only for the quest to instantly complete with no items given, leaving them feeling shortchanged and confused.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **21.5** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **10.5** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **11.2** | 20.0 |
| **Overall Quality Score** | **39.7** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **2 / 5** | The quest promises a second phase (fetching the charm) in dialogue but mechanically terminates, leaving the player confused. The phantom confrontation with Roger also breaks narrative causality. |
| **Epistemic Hygiene & Stitching** | **2 / 5** | Major violation: Henry learns Stinky William's name via a journal entry (`log_told`) describing a confrontation with Roger that never happens in gameplay. |
| **Voice & Journal Fluency** | **4 / 5** | Henry's voice is generally good, and the giver-dead log is excellent. Some generic openers and a slightly robotic abandon log hold it back. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | The premise of sympathetic magic and curses is highly authentic to the period. However, a common woodcutter offering to write a note is a noticeable literacy anachronism. |
| **Fun, Stakes & Agency** | **3 / 5** | The setup is engaging and the ambush twist is classic KCD, but the abrupt, broken ending ruins the payoff of actually meeting the magician. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Sour Stomach*) | **`PARTIAL_DRIFT`** | The quest captures the setup and the ambush twist well, but completely drops the second half of the source story (meeting the magician and getting the nonsense charm), creating a jarring cutoff that the dialogue tries and fails to bridge. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The premise of a townsman seeking a charm against a curse and paying silver/garments for it perfectly matches the cited Prague Consistory records and Hradec manuscript. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Prague Consistory Trials of Written Paper Charms (Breve / Amulets) & Synodal Bans, late 14th c.** (*Primary Period Work / Event*, 1370s–1404 · Prague & Kutná Hora): Pre-Hussite Bohemian church courts repeatedly prosecuted healers and tricksters who charged silver and demanded a client's garment in exchange for a folded paper charm (breve) of garbled words.
  - *Citation:* Ferdinand Tadra (ed.), Acta judiciaria consistorii Pragensis I–IV (1893–98); Polc & Hledíková, Pražské synody a koncily předhusitské doby (2002), banning written slips of nonsense Latin/names worn against sickness or curses. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=56)
- **Old Czech satires (Hradec ms.) (#7123)** (*14th-c. Bohemian Archival Parallel*, c. 1340–1400 · Bohemia / Moravia): Old Czech *Desatero kázanie božie* (Hradec Manuscript, p. 56): townspeople breaking the First Commandment by secretly seeking out wise-women and charm-makers on the edge of town to lift curses. (Archival summary: People break the first commandment by consulting old women for magical charms.)
  - *Citation:* Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 56 [Record #7123]. — [Primary Edition](https://www.rbmonline.cz/portal/book/1409?lpage=56) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/1409/60.jpg)
  - *Primary Excerpt (trans.):* "they do not hold God as God, when they seek magic from an old woman."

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
            <h3>Prague Consistory Trials of Written Paper Charms (Breve / Amulets) &amp; Synodal Bans, late 14th c.</h3>
            <span class="quest-badge">Primary Period Source</span>
          </div>
          <p class="source-meta">1370s–1404 · Prague &amp; Kutná Hora</p>
          <p>Pre-Hussite Bohemian church courts repeatedly prosecuted healers and tricksters who charged silver and demanded a client&#x27;s garment in exchange for a folded paper charm (breve) of garbled words.</p>
          <div class="source-cite-foot">
            <span class="source-bib">Ferdinand Tadra (ed.), Acta judiciaria consistorii Pragensis I–IV (1893–98); Polc &amp; Hledíková, Pražské synody a koncily předhusitské doby (2002), banning written slips of nonsense Latin/names worn against sickness or curses.</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=56" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Old Czech satires (Hradec ms.) (#7123)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">c. 1340–1400 · Bohemia / Moravia</p>
          <p>Old Czech *Desatero kázanie božie* (Hradec Manuscript, p. 56): townspeople breaking the First Commandment by secretly seeking out wise-women and charm-makers on the edge of town to lift curses. (Archival summary: People break the first commandment by consulting old women for magical charms.)</p>
          <blockquote class="source-quote">&ldquo;they do not hold God as God, when they seek magic from an old woman.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Hrabák, Josef, Staročeské satiry Hradeckého rukopisu a Smilovy školy (1962), p. 56 [Record #7123].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/1409?lpage=56" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/1409/60.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[BLOCKER] L01** (reward_world) at `npc_quest_text.offer` (P1.15 to P1.18): Ernest's final hand-in dialogue orders Henry to take his hood and silver and fetch the charm from Stinky William, promising a second phase. However, `reward_class` is empty (no items given), and the quest instantly terminates at `log_completed`. This leaves the player with contradictory instructions and missing quest items.
  - **Option 1:** Rewrite the hand-in dialogue so Ernest simply pays Henry for the name and says he'll have to find someone else to deliver his garment to the slum.
  - **Option 2:** Change the quest structure to a multi-step `kind=chain` to mechanically support the second phase of visiting Stinky William, and populate `reward_class` with the hood and groschen.
- **[BLOCKER] L02** (epistemic) at `npc_quest_lines.log_told` (P1.10 to P1.11): `log_told` claims Henry returned to the tavern and confronted Roger ('a terrified Roger confessed he set me up...'), learning Stinky William's name. But this conversation NEVER happens in the extracted dialogue paths. The entire plot reveal occurs in a phantom journal pop-up because the `ambush` schema jumps straight from the trap back to the giver.
  - **Option 1:** Have Roger reveal Stinky William's name in his initial `direct_reply` ('It's Stinky William, but meet his apprentice at the graveyard first...'), so Henry already has the name when he survives the ambush.
  - **Option 2:** If the engine allows, add a `confront` and `confront_reply` node for Henry to actually interrogate Roger after returning from the ambush.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L03** (bible_period) at `npc_quest_lines.direct_reply` (P1.10): Roger, a common woodcutter, tells Henry 'I'll write the meeting place down for you.' In 1403 Bohemia, laboring commoners were entirely illiterate and could not write notes. He should hand over a pre-existing map or give verbal directions.
  - *Proposed Rewrite:* "Ay, another poor cursed bastard! I know just the man he needs, but it's a secret, see? Here, take this crude map my mate drew up. It'll show you where to wait."
- **[MINOR] L06** (voice_fluency) at `npc_quest_lines.log_abandoned` (P6.12): The abandoned log is slightly robotic and lacks Henry's typical wry voice.
  - *Proposed Rewrite:* "I told Ernest Weaver I wouldn't be looking for any magicians. He'll have to cure his sour stomach on his own."
- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (M01): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` sequence is empty, so Ernest stares silently before the dialogue prompt appears.
  - *Proposed Rewrite:* "Christ, not another twinge... You there! You look like a man who isn't afraid of a few shadows. I need a quiet word."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (M02): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the generic fallback opener instead of reacting to Ernest's obvious stomach pain and suspicious behavior.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you've eaten something sour. What's the matter?"

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Ernest Weaver"]) --> Offer["Offer (ambush)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Roger"]
    Target -- "talk" --> TurnIn["Return to Ernest Weaver"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Phantom journal confrontation and false promise of Phase 2 at hand-in. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Phantom journal confrontation and false promise of Phase 2 at hand-in. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Bypasses the broken ambush and hand-in logic entirely. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **BROKEN** | Still relies on the phantom journal confrontation to learn the magician's name. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Generic opener, but otherwise resolves cleanly. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Generic opener and slightly robotic log. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Ernest Weaver | `kkut_additive_man_40` | Kuttenberg | `(3154.2, 667.1, 53.3)` | `#player:SetWorldPos({x=3154.2, y=667.1, z=53.3})` |
| **target** | Roger | `kkut_man_253` | Kuttenberg | `(3161.8, 356.7, 28.6)` | `#player:SetWorldPos({x=3161.8, y=356.7, z=28.6})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Ernest Weaver:** *"My purse vanished, my roof leaks, and my stomach burns! A rival cursed me. Roger at the Hole in the Wall knows a magician. I can't risk my station there, but get the name and I'll pay you."*
3. **Pick Choice:** `"Who do you think cursed you?"` → **Henry:** *"Who do you think cursed you?"*
4. **Ernest Weaver:** *"Another cloth merchant, surely. They want my stall at the market and aren't afraid to use the devil's work to get it."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Ernest Weaver:** *"Praise be. The Hole in the Wall is down in Dira, just a short walk south-east from this market. Find him there, but keep my name quiet!"*
7. **HUD Objective:** `Ask Roger at the Hole in the Wall.`
8. **Journal Entry:** *"Ernest Weaver believes a rival cursed his stomach. Too proud for the Hole in the Wall, he sent me to ask a hired hand named Roger who supposedly knows a magician."*
9. **Pick Choice:** `"A townsman sent me. He says you know a magician who can lift a curse."` → **Henry:** *"A townsman sent me. He says you know a magician who can lift a curse."*
10. **Roger:** *"Ay, another poor cursed bastard! I know just the man he needs, but it's a secret, see? Hang on, I'll write the meeting place down for you."*
11. **Journal Entry:** *"When I returned to the tavern, a terrified Roger confessed he set me up for silver. He swore the real magician is a beggar named Stinky William at the Leflirska slum."*
12. **Opening Greeting (Ernest Weaver):** *"Sakra, tell me you have spoken to Roger at the tavern. I can't suffer this foul curse on my stomach for another day."*
13. **Pick Choice:** `"Roger says it's a beggar named Stinky William at the Leflirska slum."` → **Henry:** *"Roger says it's a beggar named Stinky William at the Leflirska slum."*
14. **Ernest Weaver:** *"Stinky William, a beggar in the slum? Christ almighty, I suppose magic comes from the dirt. Here is your coin, lad, and keep quiet about this."*
15. **Ernest Weaver:** *"Roger claims Stinky William at the Leflirska slum can lift it, and that his kind always demand twenty groschen and a worn garment. I can't be seen with slum filth. Take my hood and the silver. Bring the charm, and I'll name the safe roads."*
16. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
17. **Ernest Weaver:** *"Praise be, lad. Take it and go. You'll find him in the Leflirska slum, past the bathhouse. Don't let anyone see you."*
18. **Journal Entry:** *"I told Ernest to look for Stinky William at the slum. He paid me for the name, though he didn't like dealing with a beggar."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"A townsman sent me. He says you know a magician …"` → `"Roger says it's a beggar named Stinky William at…"` → `"I'll help you."`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Who do you think cursed you?"` → `"I'll help you."` → `"Roger said the magician fled Kuttenberg a week a…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Who do you think cursed you?"` → `"I'll help you."` → `"A townsman sent me. He says you know a magician …"` → `"I found out who the magician is, but I'm keeping…"`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"Is there anything I can help you with?"` → `"I'll help you."` → `"I can't help you. Roger is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Who do you think cursed you?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 5f8274531a7f
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5f8274531a7f --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 5f8274531a7f --all-paths
```

