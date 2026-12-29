# A Paper Shield (`3eed24aca42f`) — Score: **80.5 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *A Blind Eye* (`who-guards-the-guardsmen`) | **Kind**: `retrieve` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `6` (`11/19` scripted sequences covered)
- **Follows**: `ba0f7a14012f` (on `truth|quiet`)

## 1. Executive Summary & Scorecard

**Summary:** This is an excellent, grounded adaptation of the historical execution records that smoothly splits the source story into a clean two-part arc. It offers good roleplaying options (persuade, pay, threaten) and provides a satisfying, context-appropriate reward (mace training from a guard instead of generic groschen). The core dialogue is solid and period-accurate, though a few premature spoilers in the NPCs' freeform bios need locking down.

**Player Experience:** The player experiences a strong narrative continuation from the prequel quest. Confronting the soldier Hermann reveals he is not a generic villain but a desperate man waiting for wages, adding good moral texture. The player can use speech, coin, or force to resolve the standoff. Returning the letter grants heavy weapons training, which feels highly rewarding and logically integrated into Jezhek's character. The branching paths work smoothly, and the gallows humor in the failure logs hits the exact tone of the game.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **23.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **27.8** | 30.0 |
| Character Voice & 1403 Period Craft | **22.9** | 25.0 |
| Fun, Human Stakes & Player Agency | **18.0** | 20.0 |
| **Overall Quality Score** | **80.5** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **5 / 5** | Clear stakes, logical causality, and an excellent substitution of skill-training as a reward instead of raw groschen, which fits the guard-to-Henry dynamic perfectly. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Core dialogue paths are perfectly clean with no unearned knowledge. However, the freeform NPC bios contain several epistemic leaks and chronological gating errors. |
| **Voice & Journal Fluency** | **4 / 5** | Dialogue is generally excellent and captures Henry's wry tone well. A couple of minor slips ('A pleasure doing business' and a slightly overconfident abandon reply from a terrified character) need polish. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Flawless adherence to the narrative bible. The landmarks ('meadow, right by Pach... south-west'), oaths ('Sakra', 'God's breath'), and mundane constraints are all handled natively. |
| **Fun, Stakes & Agency** | **5 / 5** | Real human stakes anchor the errand. The target is given a relatable motive (insurance against corrupt guards while waiting for wages), giving the player a compelling street-level interaction. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *A Blind Eye*) | **`SYMPATHETIC`** | The mod intelligently compresses the original story's long chain by splitting it: the player already befriended the guard in the prequel, so this quest focuses entirely on retrieving the evidence from the camp. This preserves the core dilemma and the unique training reward while making the engine implementation robust. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | The premise of town guards and local officials colluding with highwaymen to betray merchant carts is directly attested in the 1399 Rožmberk and 1419 Jihlava execution records. The adaptation to the Kuttenberg royal encampment fits 1403 seamlessly. |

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

### NPC Bio, Role & Action Consistency (`MINOR_MISMATCH`)

The physical bodies and routines of both NPCs perfectly match their roles, but their freeform knowledge and opinions contain chronological leaks, either hinting at the letter before the prequel quest or incorrectly asserting they still have the letter after this quest is completed.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Jezhek (`kkut_man_286`) | guard | armed (~487g): armour: Short gambeson; clothes: Ordinary coat with crest; bareheaded; weapons: Captain's mace (mace) | **`UPDATE_BIO`** | His ungated opinion and knowledge about Hermann prematurely mention 'holding things that don't belong to him', leaking the quest premise. Additionally, his knowledge topic about the tally paper is gated by the prequel, causing it to persist as a volatile present-tense statement forever. |
| **target** | Hermann (`kkut_man_326`) | soldier | armed (~15638g): armour: Smooth cuirass, Silesian brigandine sleeves, Short chainmail; clothes: Embroidered heater coat; headwear: Spined kettle hat; weapons: Elm longbow (bow), Burgher's hunting sword (hunting_sword) | **`UPDATE_BIO`** | His knowledge topic about holding the tally paper is gated by 'after_quest=3eed24aca42f', meaning it only unlocks AFTER this quest is finished, when he has already given the paper away. |

## 2. Actionable Issues

### A. Requires Human Input (`0` issues)

_None — no structural, mechanic, or design blockers require human sign-off._

### B. Auto-Fixable by Model Pass (`6` issues)

- **[MAJOR] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_opinion[kkut_man_286->kkut_man_326].text` (npc_opinion[kkut_man_286->kkut_man_326].text): Jezhek's ungated opinion mentions Hermann 'holds things that don't belong to him' before the player even starts the prequel quest, leaking the existence of the letter prematurely.
  - *Proposed Bio Update:* "One of the king's soldiers in the camp. I have seen him watching the carts a little too closely."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_man_286:hermann_the_soldier].text` (npc_knowledge[kkut_man_286:hermann_the_soldier].text): Ungated knowledge says 'he has things that other people want', leaking the quest premise before it begins.
  - *Proposed Bio Update:* "He sits out there with the rest of the soldiers. I have seen him whispering with the older guards when he thinks nobody is looking. I don't trust him at all."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_man_326:the_held_tally].text` (npc_knowledge[kkut_man_326:the_held_tally].text): Gated by `after_quest='3eed24aca42f'`, meaning it unlocks AFTER this quest is finished. But the text says 'I have the tally paper... Ten groschen, and it's his', even though he has already given it to Henry.
  - *Proposed Bio Update:* "I gave that tally paper to a lad who came asking. It's the town watch's problem now, not mine. I've got enough to worry about just waiting for my wages."
- **[MAJOR] L04** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_man_286:the_tally_paper].text` (npc_knowledge[kkut_man_286:the_tally_paper].text): Gated by the prequel, this volatile present-tense quest state ('Hermann has a piece of parchment') persists forever even after Henry retrieves the item. It should be rewritten as a post-quest reflection (and ideally its gate updated to this quest).
  - *Proposed Bio Update:* "Thanks to you, I have the tally paper. With this in hand, those older guards won't dare pass another message to the camp. I owe you for that."
- **[MINOR] L05** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.give_up_reply` (P6.12): Jezhek is terrified of the corrupt guards and previously stated they would break his legs if he acted openly. Saying 'So be it. I'll manage on my own' sounds far too confident.
  - *Proposed Rewrite:* "God's nails... what am I supposed to do now? I can't go out there myself."
- **[POLISH] L06** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.pay_yes` (P5.13): 'A pleasure doing business' is a slightly modern idiom that feels out of place for a desperate 15th-century soldier selling black-market leverage.
  - *Proposed Rewrite:* "Now you're talking sense. Here's the letter. May it serve you better than it did me."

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
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **PASS** | Clean exposition and resolution. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **PASS** | Log text safely relies on the offer line, avoiding reliance on skipped questions. |
| `persuade_fail_fallback` | Persuasion Check Fails -> Fallback Way | `truth` | Low Speech (check fails) | **PASS** | Standard hub-looping works properly when a check fails. |
| `holder_threaten` | Win Holder via `threaten` | `threaten` | High Coerce / Dread | **PASS** | Intimidation branch flows naturally. |
| `holder_pay` | Win Holder via `pay` | `pay` | Player has >= 10 groschen | **PASS** | Paying out of pocket for the item makes sense given the unique training reward from the giver. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **MINOR_ISSUES** | Jezhek's reply is slightly out of character given his established terror of acting alone. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Jezhek | `kkut_man_286` | Kuttenberg | `(3181.1, 966.3, 57.8)` | `#player:SetWorldPos({x=3181.1, y=966.3, z=57.8})` |
| **target** | Hermann | `kkut_man_326` | Kuttenberg | `(2781.5, 644.5, 35.8)` | `#player:SetWorldPos({x=2781.5, y=644.5, z=35.8})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Jezhek):** *"You're back. I've been thinking about what we discussed."*
2. **Pick Choice:** `"You look like you've made a decision."` → **Henry:** *"You look like you've made a decision."*
3. **Jezhek:** *"You kept my secret. The guards pass messages to the camp in sealed letters, and I need one as proof to stop them. Hermann has one with a thumbprint in the wax. Bring it, and I'll teach you the mace and axe."*
4. **Pick Choice:** `"Why don't you just tell the magistrate?"` → **Henry:** *"Why don't you just tell the magistrate?"*
5. **Jezhek:** *"A known informer doesn't last a week on the watch. They'd find me in an alley with my legs broken."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Jezhek:** *"Praise be! You'll find him in the meadow, right by Pach. It's just a short walk south-west from here. Look for the muddy tents."*
8. **HUD Objective:** `Retrieve the sealed letter from Hermann.`
9. **Journal Entry:** *"Jezhek wants me to get a sealed letter back from Hermann, a soldier encamped in the meadow to the south-west. With it in hand, he can stop the older guards from thieving."*
10. **Pick Choice:** `"I've come for Jezhek's sealed letter."` → **Henry:** *"I've come for Jezhek's sealed letter."*
11. **Hermann:** *"That paper is my insurance against the watchmen. You think I'll just give it away to a boy with a shiny badge? Not a chance."*
12. **Pick Choice:** `"You don't need a fight with the town guards over one piece of parchment."` → **Henry:** *"You don't need a fight with the town guards over one piece of parchment."*
13. **Hermann:** *"Sakra. Fine, take it. I've got enough trouble waiting for my wages without looking over my shoulder for guards."*
14. **Journal Entry:** *"I have the sealed letter from Hermann. I should take it back to Jezhek."*
15. **Opening Greeting (Jezhek):** *"Have you had any luck with Hermann yet? I really need that sealed letter back before he does something stupid with it."*
16. **Pick Choice:** `"I have what you asked for."` → **Henry:** *"I have what you asked for."*
17. **Jezhek:** *"God's breath, you actually got it! Now those bastards will have to listen to me. Come here, let me show you how to swing that mace properly."*
18. **Journal Entry:** *"I managed to talk Hermann into handing over the sealed letter and gave it to Jezhek. He had his proof against the guards, and taught me how to use a mace."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You look like you've made a decision."` → `"I'll help you."` → `"I've come for Jezhek's sealed letter."` → `"You don't need a fight with the town guards over…"` → `"I have what you asked for."`
- **`persuade_fail_fallback`** (Persuasion Check Fails -> Fallback Way) *(Requires: Low Speech (check fails))*: `"You look like you've made a decision."` → `"Why don't you just tell the magistrate?"` → `"I'll help you."` → `"I've come for Jezhek's sealed letter."` → `"You don't need a fight with the town guards over…"` → `"I've come for Jezhek's sealed letter."` → `"Hand it over now, or I'll beat you until you can…"` → `"I have what you asked for."`
- **`holder_threaten`** (Win Holder via `threaten`) *(Requires: High Coerce / Dread)*: `"You look like you've made a decision."` → `"Why don't you just tell the magistrate?"` → `"I'll help you."` → `"I've come for Jezhek's sealed letter."` → `"Hand it over now, or I'll beat you until you can…"` → `"I have what you asked for."`
- **`holder_pay`** (Win Holder via `pay`) *(Requires: Player has >= 10 groschen)*: `"You look like you've made a decision."` → `"Why don't you just tell the magistrate?"` → `"I'll help you."` → `"I've come for Jezhek's sealed letter."` → `"I'll pay a bit of silver for your trouble."` → `"I have what you asked for."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You look like you've made a decision."` → `"Why don't you just tell the magistrate?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest 3eed24aca42f
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest 3eed24aca42f --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest 3eed24aca42f --all-paths
```

