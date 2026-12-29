# Word of the Law (`c094c0181565`) — Score: **73.0 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *Word of the Law* (`on-this-i-swear`) | **Kind**: `ask` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `9` (`14/22` scripted sequences covered)

## 1. Executive Summary & Scorecard

**Summary:** The quest successfully adapts a fascinating 1390 Moravian court record about a clipped oath into a grounded, highly authentic KCD2 micro-quest. The dialogue is wry, the stakes (a heifer and village pride) are perfectly scaled, and the legal dispute structure works well. However, there are a few epistemic leaks (Henry's journal claiming he mentioned John's absence when he didn't, and the scribe's ungated bio implying John already visited) as well as a visual mismatch where the 'destitute' scribe is wearing 850-groschen noble clothing.

**Player Experience:** Players will enjoy the authentic period legal flavor of disputing a clipped oath. They are given a solid hook, clear directions, and multiple ways to extract the ruling from the reluctant scribe (pay, persuade, threaten). Handing the truth back to Hugh, or lying to him for a laugh, feels appropriately petty and rewarding for a small village dispute.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **22.1** | 30.0 |
| Character Voice & 1403 Period Craft | **21.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.1** | 20.0 |
| **Overall Quality Score** | **73.0** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Strong causality and motive. The only logical slip is Hugh complaining he'll have to pay a scribe 'twice over' if David Baker dies, despite never having paid him in the first place. |
| **Epistemic Hygiene & Stitching** | **3 / 5** | Major bleed in the canonical completion log, where Henry writes that he told Hugh there was 'no sign of John', but Henry never actually says this in his spoken report. David Baker's bio also leaks John's visit prematurely. |
| **Voice & Journal Fluency** | **4 / 5** | Excellent use of KCD2 peasant and burgher voice ('chewing on a sour apple', 'void from the root'). A stray capitalization typo in the threaten branch is the only flaw. |
| **1403 Bohemia & Bible Fit** | **4 / 5** | Perfect use of domestic stakes, period legalism, and wayside crosses. The slightly too-definitive legal ruling is the only minor historical deviation. |
| **Fun, Stakes & Agency** | **4 / 5** | A compelling, highly specific dispute that gives Henry a chance to act as an impromptu legal investigator. The lie/quiet branches give good roleplay latitude. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`generated-stories.md`: *Word of the Law*) | **`SYMPATHETIC`** | The quest beautifully captures the bizarre but genuine historical reality of the 1390 Moravian court summons (#4900). Trimming the swearer's on-road interception is an explicitly documented adaptation for engine scope, retaining the narrative core. |
| **Primary Historical Grounding** (`1` linked source) | **`MINOR_SLIP`** | The primary source notes the 1390 court 'could not find whether he had proceeded well or badly' (ambiguous), whereas the quest has the scribe definitively state that Bohemian law renders the clipped oath completely void. This is a minor drift from the record to provide the player with a cleaner mechanical resolution. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

David Baker's physical KCD2 clothing implies wealth that clashes with his destitute bio, and his ungated freeform opinions leak information that undermines the quest's tension.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Hugh (`klor_man_9`) | farmer | villager_or_trade (~314g): headwear: Narrow straw hat | **`PASS`** | His bio, opinions, and clothing align perfectly with his role as an aggrieved, stubborn farmer. |
| **target** | David Baker (`kkut_extras_man_74`) | townsman | noble (~850g): headwear: Round cap, Burgher's hood | **`UPDATE_BIO`** | His noble/burgher clothing (~850g) clashes with his 'thin blanket and cheap meat pie' backstory. More importantly, his ungated opinion on John implies John has already visited him, ruining the quest's premise. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`5` issues)

- **[MAJOR] L01** (epistemic) `[fix:QUEST_TEXT]` at `npc_quest_lines.report` (npc_quest_lines.report): Henry's log_completed explicitly says 'I told Hugh that I saw the scribe alone... with no sign of John', but Henry's spoken report never actually mentions John or his absence.
  - *Proposed Rewrite:* "I found him alone, with no sign of John. He says the law is clear: leaving the last four words off an oath makes it completely void."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_extras_man_74->John].text` (npc_opinion[kkut_extras_man_74->John].text): David Baker's ungated opinion on John states 'He played a trick... still tracks muck on my floor', implying John has already visited him. This spoils the tension of the quest and contradicts Henry's report that John wasn't there.
  - *Proposed Bio Update:* "A Lorec farmer who thinks he's sharper than the rest. I've heard the labourers arguing about some trick he played at a wayside cross, but thankfully he hasn't brought his muck to my lodgings yet."
- **[MINOR] L03** (narrative_sense) `[fix:QUEST_TEXT]` at `npc_quest_lines.dead_reply` (npc_quest_lines.dead_reply): Hugh complains 'now I'll have to pay a town scribe twice over!', but he never paid David Baker (he only offered Henry bacon to go look).
  - *Proposed Rewrite:* "Dead? God rest him. Sakra, now I'll have to find another scribe and probably pay through the nose just to get an answer!"
- **[MINOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_extras_man_74].long_bio` (npc_person[kkut_extras_man_74].long_bio): David Baker's bio describes him as destitute, shivering under a thin blanket, and eating cheap meat pies. This severely clashes with his KCD2 engine body, which wears 850-groschen noble clothing (Burgher's hood).
  - *Proposed Bio Update:* "David Baker is a well-dressed Kuttenberg scribe who lives beyond his means. He drafts charters for local merchants, but his expensive tastes and a grasping former landlady, Felice, drain his purse faster than he can fill it. Desperate to cover a sudden debt, he pawned a piece of war gear belonging to Andrew Newman. He rubs his ink-stained fingers together when nervous, terrified of being exposed as a fraud. He looks down on the common labourers of Lorec, yet happily takes their coin when they argue over heifers."
- **[POLISH] L05** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.threaten_yes` (npc_quest_lines.threaten_yes): Capitalization typo after a comma: 'Bite your tongue, Nobody bribed me!'
  - *Proposed Rewrite:* "Bite your tongue, nobody bribed me! Fine: under town law, leaving even one word off the formula voids the oath completely! Now leave me in peace."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Hugh"]) --> Offer["Offer (ask)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["David Baker"]
    Target -- "persuade" --> TurnIn["Return to Hugh"]
    Target -- "threaten" --> TurnIn["Return to Hugh"]
    Target -- "pay" --> TurnIn["Return to Hugh"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "lie early" --> EndLied(["Completed (Lied)"])
    TurnIn -- "quiet / withhold" --> EndQuiet(["Completed (Quiet)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Epistemic bleed between the spoken report and the log_completed regarding John's absence. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Same epistemic bleed in the final turn-in. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Good structural flow and fallback logic. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **MINOR_ISSUES** | Contains a typo ('Nobody') in the middle of a sentence. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 5 groschen | **PASS** | Mechanically and narratively sound. |
| `giver_lied` | Lie to Giver Without Doing Errand (`lie`) | `lied` | — | **PASS** | Excellent rogue option with a great reaction from Hugh. |
| `giver_quiet` | Withhold Truth at Hand-In (`quiet`) | `quiet` | — | **PASS** | Valid refusal to disclose. |
| `target_dead_confess` | Target Dies -> Confess to Giver (`confess`) | `dead` | Target dies | **MINOR_ISSUES** | Hugh claims he has to pay 'twice over', which contradicts the fact he hadn't paid the scribe yet. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard clean break. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Hugh | `klor_man_9` | Lorec | `(3475.9, 1127.0, 63.8)` | `#player:SetWorldPos({x=3475.9, y=1127.0, z=63.8})` |
| **target** | David Baker | `kkut_extras_man_74` | Kuttenberg | `(3164.8, 942.0, 57.7)` | `#player:SetWorldPos({x=3164.8, y=942.0, z=57.7})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Hugh):** *"Ay! You there. You've got the look of a man who can walk where he pleases."*
2. **Pick Choice:** `"You look like you're chewing on a sour apple. What's the matter?"` → **Henry:** *"You look like you're chewing on a sour apple. What's the matter?"*
3. **Hugh:** *"John left the last four words off his oath, and I'm terrified he's gone to Kuttenberg to bribe David Baker, the scribe, to rule it valid. I can't leave these vines. Go and see if they're meeting, and I'll pay grain and bacon."*
4. **Pick Choice:** `"Why not just ask him yourself?"` → **Henry:** *"Why not just ask him yourself?"*
5. **Hugh:** *"If I walk into town looking for a ruling, the others will laugh me out of the yard. I won't give John the satisfaction of seeing me fret."*
6. **Pick Choice:** `"I'll ask David Baker in Kuttenberg whether a clipped oath holds in law."` → **Henry:** *"I'll ask David Baker in Kuttenberg whether a clipped oath holds in law."*
7. **Hugh:** *"Thank God! You'll find David Baker around Czech Street in Kuttenberg, south from my gate. Bring me his exact ruling."*
8. **HUD Objective:** `Ask David Baker in Kuttenberg whether a clipped oath holds.`
9. **Journal Entry:** *"Hugh in Lorec lost a heifer over an oath where his neighbour John left off the final four words. I'm to ask David Baker in Kuttenberg whether such an oath stands in court."*
10. **Pick Choice:** `"A vine-grower in Lorec named Hugh sent me. If a man leaves the last four words off a formal oath, does the oath still stand?"` → **Henry:** *"A vine-grower in Lorec named Hugh sent me. If a man leaves the last four words off a formal oath, does the oath still stand?"*
11. **David Baker:** *"Court rulings cost clerk's fees, lad! Half of Lorec argues over heifers and fences, and I don't hand out free law in the street."*
12. **Pick Choice:** `"You know the court custom by heart, Master Baker. Answering one plain question saves an honest vine-grower from a cheat before the bailiff."` → **Henry:** *"You know the court custom by heart, Master Baker. Answering one plain question saves an honest vine-grower from a cheat before the bailiff."*
13. **David Baker:** *"Well, since it's plain town custom: in Bohemian law, an oath stumbled or clipped of its closing invocation is void altogether. Tell Hugh his neighbour's oath won't stand."*
14. **Journal Entry:** *"David Baker confirmed that under Bohemian court custom, leaving the closing words off an oath renders it completely void. I should bring the ruling back to Hugh."*
15. **Opening Greeting (Hugh):** *"Ay! Did you see them? Has John bought him off?"*
16. **Pick Choice:** `"David Baker says the law is clear: leaving the last four words off an oath makes it completely void."` → **Henry:** *"David Baker says the law is clear: leaving the last four words off an oath makes it completely void."*
17. **Hugh:** *"God be praised! Void from the root, just as I knew! Here are the sack of grain and side of bacon I promised you, friend."*
18. **Journal Entry:** *"I told Hugh that I saw the scribe alone in Kuttenberg, with no sign of John. He was relieved that no bribe had taken place, and he gave me the grain and bacon he promised."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you're chewing on a sour apple. Wh…"` → `"I'll ask David Baker in Kuttenberg whether a cli…"` → `"A vine-grower in Lorec named Hugh sent me. If a …"` → `"You know the court custom by heart, Master Baker…"` → `"David Baker says the law is clear: leaving the l…"`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you're chewing on a sour apple. Wh…"` → `"Why not just ask him yourself?"` → `"I'll ask David Baker in Kuttenberg whether a cli…"` → `"A vine-grower in Lorec named Hugh sent me. If a …"` → `"You know the court custom by heart, Master Baker…"` → `"A vine-grower in Lorec named Hugh sent me. If a …"` → `"Answer the question plainly, Master Baker, befor…"` → `"David Baker says the law is clear: leaving the l…"`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you're chewing on a sour apple. Wh…"` → `"Why not just ask him yourself?"` → `"I'll ask David Baker in Kuttenberg whether a cli…"` → `"A vine-grower in Lorec named Hugh sent me. If a …"` → `"Answer the question plainly, Master Baker, befor…"` → `"David Baker says the law is clear: leaving the l…"`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 5 groschen)*: `"You look like you're chewing on a sour apple. Wh…"` → `"Why not just ask him yourself?"` → `"I'll ask David Baker in Kuttenberg whether a cli…"` → `"A vine-grower in Lorec named Hugh sent me. If a …"` → `"Here are five groschen for a clerk's consultatio…"` → `"David Baker says the law is clear: leaving the l…"`
- **`giver_lied`** (Lie to Giver Without Doing Errand (`lie`)): `"You look like you're chewing on a sour apple. Wh…"` → `"Why not just ask him yourself?"` → `"I'll ask David Baker in Kuttenberg whether a cli…"` → `"David Baker says once a man raises his fingers, …"`
- **`giver_quiet`** (Withhold Truth at Hand-In (`quiet`)): `"You look like you're chewing on a sour apple. Wh…"` → `"Why not just ask him yourself?"` → `"I'll ask David Baker in Kuttenberg whether a cli…"` → `"A vine-grower in Lorec named Hugh sent me. If a …"` → `"You know the court custom by heart, Master Baker…"` → `"I saw him, but what he was doing is my business."`
- **`target_dead_confess`** (Target Dies -> Confess to Giver (`confess`)) *(Requires: Target dies)*: `"You look like you're chewing on a sour apple. Wh…"` → `"I'll ask David Baker in Kuttenberg whether a cli…"` → `"I have bad news. David Baker is dead."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you're chewing on a sour apple. Wh…"` → `"Why not just ask him yourself?"` → `"I'll ask David Baker in Kuttenberg whether a cli…"` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest c094c0181565
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest c094c0181565 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest c094c0181565 --all-paths
```

