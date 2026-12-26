# Word of the Law (`c094c0181565`) — Score: **13.3 / 100** (`BLOCKED`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Word of the Law* (`on-this-i-swear`) | **Kind**: `travel` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P3_DEEP_REWORK` | **Paths Walked**: `5` (`9/12` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest is fundamentally broken by a severe mechanical mismatch. The writer attempted to adapt a story about getting a legal ruling on an oath using a `kind=travel` (silent observation) template. As a result, the dialogue asks Henry to 'bring back his word', but the mechanics only allow Henry to watch the scribe from afar. The quest then suffers a catastrophic epistemic collapse where the journal hallucinates a bribery plot that was never spoken, and the giver magically concludes the oath is void because Henry didn't see a bribe take place. Furthermore, the promised physical reward is missing from the data.

**Player Experience:** The player is asked to get a legal ruling from a scribe in Kuttenberg, but upon arriving, they only get a prompt to observe him. When they return, Henry reports that the scribe was walking alone, and the giver immediately declares the false oath invalid and gives the player invisible grain and bacon. The experience is baffling and completely detached from cause and effect.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **16.8** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **3.6** | 30.0 |
| Character Voice & 1403 Period Craft | **12.3** | 25.0 |
| Fun, Human Stakes & Player Agency | **2.2** | 20.0 |
| **Overall Quality Score** | **13.3** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **1 / 5** | A complete non-sequitur. Observing a scribe walking alone does not answer the legal question of whether a missing phrase invalidates an oath. |
| **Epistemic Hygiene & Stitching** | **1 / 5** | Severe leaks: The `log_started` states Hugh suspects John of bribing the scribe, but Hugh never mentions a bribe in his `offer` or `more_reply`. Hugh's `greet_owed` asks for a 'clear answer' that Henry was never equipped to get. |
| **Voice & Journal Fluency** | **3 / 5** | The core voices are passable, but Henry relies heavily on generic fallback lines ('Is there anything I can help you with?', 'I'll help you.'). |
| **1403 Bohemia & Bible Fit** | **2 / 5** | The historical texture of the oath dispute is present in the setup, but immediately abandoned for a completely ungrounded spying resolution. The missing physical reward also violates world consistency. |
| **Fun, Stakes & Agency** | **1 / 5** | The broken mechanics and logic make the quest confusing and unsatisfying to play, stripping out all the interesting moral choices of the source material. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Word of the Law*) | **`UNSYMPATHETIC`** | The original story hinges on the pedantic legal wording of an oath and the moral dilemma of passing a true ruling versus taking the swearer's counter-bribe. The mod completely Abandons this core tension, flattening it into a nonsensical 'spy from afar' mission that ignores the actual 'word of the law'. |
| **Primary Historical Grounding** (`1` linked source) | **`CONTRADICTS_SOURCE`** | The 1390 Moravian record cited is entirely about whether omitting the phrase 'on this I swear' invalidates an oath. This quest resolves that deep legal question by having a farmer conclude the oath is void simply because he didn't see his neighbour talking to a scribe in an alley. It makes a mockery of the period legal dispute. |

**Documented Scope / Pacing Adaptations:**
- Engine scope & world-limit design note (`Feasibility`): `travel` to the scribe (the marker sits on his soul), talk, return, with the tell / lie branches the travel errand already has. Nothing is carried. The heifer and the cross are spoken about.

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Moravian summonses 1374–1411 (#4900)** (*Direct Bohemian Archival Record*, 1390 · Bohemia / Moravia): A man taking an oath failed to say the required phrase "on this I swear", saying everything else, and the principals and witnesses could not decide if the oath was valid or not.
  - *Citation:* Brandl, Vincencz, Libri citationum et sententiarum, seu, Knihy půhonné a nálezové. Tomus I (1872), p. 82 [Record #4900]. — [Primary Edition](https://www.rbmonline.cz/portal/book/803?lpage=82) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/803/91.jpg)
  - *Primary Excerpt (trans.):* "But the swearer did not say: "on this I swear" bringing forth all other things due for the oath, and Jenyco de Dobroticz the principal, Jarco de Hluchow, Medlico de Wrahouicz, Vicen de Senicz, Philippus and Adam de Sczithonicz could not find whether he had..."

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
            <h3>Moravian summonses 1374–1411 (#4900)</h3>
            <span class="quest-badge">Bohemian Archival Record</span>
          </div>
          <p class="source-meta">1390 · Bohemia / Moravia</p>
          <p>A man taking an oath failed to say the required phrase &quot;on this I swear&quot;, saying everything else, and the principals and witnesses could not decide if the oath was valid or not.</p>
          <blockquote class="source-quote">&ldquo;But the swearer did not say: &quot;on this I swear&quot; bringing forth all other things due for the oath, and Jenyco de Dobroticz the principal, Jarco de Hluchow, Medlico de Wrahouicz, Vicen de Senicz, Philippus and Adam de Sczithonicz could not find whether he had proceeded well or ba...&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Brandl, Vincencz, Libri citationum et sententiarum, seu, Knihy půhonné a nálezové. Tomus I (1872), p. 82 [Record #4900].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/803?lpage=82" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/803/91.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

## 2. Actionable Issues

### A. Requires Human Input (`3` issues)

- **[BLOCKER] L01** (narrative_sense) at `npc_quest_text.offer` (npc_quest_text.offer): Mechanical mismatch causing plot collapse: The quest is `kind=travel` (silent observation), but Hugh asks Henry to 'Bring me his word' (a verbal ruling). The journal then hallucinates a bribery plot that Hugh never mentioned, and the resolution pretends Henry proved the oath void by not seeing a bribe.
  - **Option 1:** Change `kind` to `ask` so Henry can actually talk to David Baker and get the verbal legal ruling, restoring the original source story.
  - **Option 2:** Keep `kind=travel` but completely rewrite Hugh's dialogue to remove the request for a ruling, making it explicitly clear in the `offer` that he only wants Henry to spy on Baker to catch a bribe.
- **[MAJOR] L03** (epistemic) at `npc_quest_text.log_started` (npc_quest_text.log_started): The journal states 'Hugh thinks his neighbour John is in Kuttenberg bribing David Baker', but Hugh never mentions a bribe in his dialogue—he only asks Henry to get the scribe's 'word' on the oath.
  - **Option 1:** Rewrite the `offer` dialogue so Hugh explicitly shares his suspicion of a bribe with Henry.
  - **Option 2:** Rewrite the journal log to remove the mention of the bribe, focusing only on observing the scribe.
- **[MAJOR] M04** (reward_world) at `npc_quest_lines.reward_class`: Quest promises/logs an immediate physical reward (`Here's the ` — slate: 'a sack of good grain and a side of bacon at the killing'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Hugh says 'Here's the grain and bacon', and the logs confirm Henry received it, but `reward_class` is empty and `reward_groschen` is 0, meaning the player receives absolutely nothing.)
  - *Current text:* "God be praised! So John hasn't bought him off yet, and that false oath won't stand. Here's the grain and bacon, just as I said."
  - **Option 1:** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Option 2:** Set `reward_groschen` > 0 and update `offer`/`thanks`/`log_completed` to pay in groschen.
  - **Option 3:** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.
  - **Option 4:** Assign valid item GUIDs for a sack of grain and a side of bacon to `reward_class`.
  - **Option 5:** Rewrite the `thanks` line and logs so Hugh pays in groschen, and set `reward_groschen` to a positive integer.

### B. Auto-Fixable by Model Pass (`3` issues)

- **[POLISH] M01** (voice_fluency) at `npc_quest_lines.greet_offer` (npc_quest_lines.greet_offer): Walk-up `greet_offer` sequence has an empty `<Response />` (giver stays silent before opening choice menu). — Walk-up `greet_offer` is empty, causing the NPC to stay completely silent before the dialogue prompt opens.
  - *Proposed Rewrite:* "Bloody John... I swear, if he thinks he can buy his way out of an oath..."
- **[POLISH] M02** (voice_fluency) at `npc_quest_lines.opener` (npc_quest_lines.opener): Uses generic fallback `opener` ("Is there anything I can help you with?") instead of reacting to the giver's demeanour or hook. — Henry uses the generic fallback opener rather than reacting to the giver's demeanour.
  - *Current:* "Is there anything I can help you with?"
  - *Proposed Rewrite:* "You look like you're ready to hit someone. What's the matter?"
- **[POLISH] M03** (voice_fluency) at `npc_quest_lines.accept` (npc_quest_lines.accept): `travel` quest has no custom Henry `accept` line (`SKILL.md` §10.A). — Henry uses the generic 'I'll help you' fallback instead of a specific acceptance suited to a travel/spy errand.
  - *Current:* "I'll help you."
  - *Proposed Rewrite:* "Alright, I'll go to Kuttenberg and see what I can find out."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Hugh"]) --> Offer["Offer (travel)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["David Baker"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **BROKEN** | Epistemic leaps, nonsensical resolution, and the promised physical reward is not delivered. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **BROKEN** | Fails for the same logical and mechanical reasons as the full path. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **BROKEN** | Henry lies about a bribe plot that the giver never actually articulated to him in the offer. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **BROKEN** | Henry says 'what he was doing is my business', which makes little sense since the player knows they were sent to get a legal ruling, not spy. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Ends cleanly, but suffers from the missing walk-up polish and generic opener. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Hugh | `klor_man_9` | Lorec | `(3475.9, 1127.0, 63.8)` | `#player:SetWorldPos({x=3475.9, y=1127.0, z=63.8})` |
| **target** | David Baker | `kkut_extras_man_74` | Kuttenberg | `(3164.8, 942.0, 57.7)` | `#player:SetWorldPos({x=3164.8, y=942.0, z=57.7})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Pick Choice:** `"Is there anything I can help you with?"` → **Henry:** *"Is there anything I can help you with?"*
2. **Hugh:** *"John left the last four words off his oath and says it still holds. David Baker in Kuttenberg sits where oaths are sworn; he knows the form. I can't leave these vines. Bring me his word, and I'll pay grain and bacon."*
3. **Pick Choice:** `"Why not just ask him yourself?"` → **Henry:** *"Why not just ask him yourself?"*
4. **Hugh:** *"If I walk into town looking for a ruling, the others will laugh me out of the yard. I won't give John the satisfaction of seeing me fret."*
5. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
6. **Hugh:** *"Thank God. You'll find him around Czech Street in Kuttenberg. From my door here, just follow the path south. See what he's up to and come straight back."*
7. **HUD Objective:** `Observe David Baker in Kuttenberg.`
8. **Journal Entry:** *"Hugh thinks his neighbour John is in Kuttenberg bribing David Baker to make a broken oath legal. I'm to watch the scribe from a distance and see if they meet."*
9. **World Action:** Walk within sight of David Baker (nervous).
10. **Journal Entry:** *"I found David Baker wandering the streets of Kuttenberg. He looked very nervous and kept rubbing his fingers, but there was no sign of John."*
11. **Opening Greeting (Hugh):** *"Did you get a clear answer out of David Baker yet? I can't rest easy until I know if John's false oath is going to hold."*
12. **Pick Choice:** `"He was wandering the streets alone and looking nervous. There was no sign of John anywhere near him."` → **Henry:** *"He was wandering the streets alone and looking nervous. There was no sign of John anywhere near him."*
13. **Hugh:** *"God be praised! So John hasn't bought him off yet, and that false oath won't stand. Here's the grain and bacon, just as I said."*
14. **Journal Entry:** *"I brought Hugh the word that an oath with its last words left off is no oath at all. He paid me the grain and bacon he promised."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"Is there anything I can help you with?"` → `"I'll help you."` → `"He was wandering the streets alone and looking n…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"Is there anything I can help you with?"` → `"Why not just ask him yourself?"` → `"I'll help you."` → `"John was there. I saw him slip the scribe a heav…"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"Is there anything I can help you with?"` → `"Why not just ask him yourself?"` → `"I'll help you."` → `"I saw him, but what he was doing is my business."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"Is there anything I can help you with?"` → `"Why not just ask him yourself?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest c094c0181565
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest c094c0181565 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest c094c0181565 --all-paths
```

