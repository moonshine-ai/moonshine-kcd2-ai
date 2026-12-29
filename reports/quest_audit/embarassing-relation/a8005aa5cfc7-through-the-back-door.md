# Through the Back Door (`a8005aa5cfc7`) — Score: **81.8 / 100** (`AUTO_MEND_READY`)

[← Back to Master Audit Leaderboard](../INDEX.md)

- **Story**: *The Beggar's Secret* (`embarassing-relation`) | **Kind**: `deliver` | **Level**: `kutnohorsko` | **Mod Status**: Experimental (Off by Default)
- **Priority Queue**: `P1_QUICK_PROMOTE` | **Paths Walked**: `5` (`9/12` scripted sequences covered)
- **Follows**: `f6b3fd8270d8` (on `truth`)

## 1. Executive Summary & Scorecard

**Summary:** The quest is a strong, emotional continuation of *The Beggar's Secret*, leveraging the themes of burgher status anxiety and familial shame very effectively. The historical grounding is excellent, and Henry's voice and journals are perfectly dialed in. However, because it directly follows a predecessor scene where the central mystery was resolved, the freeform LLM persona cards and post-quest knowledge topics for both characters are now glaringly obsolete and actively contradict the new state of the story. Additionally, a minor conversational stitching error causes Markvart to redundantly say 'Lad, wait.' during the initial greeting.

**Player Experience:** Players experience a satisfying, quiet errand that pays off the emotional beat of the previous quest. Delivering the letter feels meaningful, and Henry's dry, practical involvement keeps it grounded. However, if the player uses the freeform chat system during or after this quest, immersion will break, as Markvart and Thomas will revert to fearing blackmail and hiding intentions that were already resolved in the prior scene.

| Subscore Component | Score | Max |
|---|---:|---:|
| Mechanical, Graph & Parity Health | **25.0** | 25.0 |
| Narrative Sense & Epistemic Hygiene | **25.2** | 30.0 |
| Character Voice & 1403 Period Craft | **25.0** | 25.0 |
| Fun, Human Stakes & Player Agency | **15.6** | 20.0 |
| **Overall Quality Score** | **81.8** | **100.0** |

### Subjective LLM Rubric Breakdown (`1–5`)

| Dimension | Score | Rationale |
|---|---:|---|
| **Narrative Sense & Causality** | **4 / 5** | Solid narrative causality and emotional payoff, but the mechanics promise a shop discount (`slate_reward_text`) from a character with no shop, and the letter promises a physical meeting that the NPCs' schedules won't execute. |
| **Epistemic Hygiene & Stitching** | **4 / 5** | Generally clean, but the `offer` dialogue features a copy-paste stitching error ('Lad, wait.') that disrupts the conversational flow right after the opening greeting. |
| **Voice & Journal Fluency** | **5 / 5** | Henry's dialogue is terse and practical, the journals are flawless 1st-person past-tense, and the NPCs sound perfectly class-appropriate. |
| **1403 Bohemia & Bible Fit** | **5 / 5** | Excellent execution of a small, domestic story rooted in period-accurate class anxiety without reaching for high politics or melodrama. |
| **Fun, Stakes & Agency** | **4 / 5** | A quiet, satisfying conclusion to the arc. While mechanically simple (just a delivery), the stakes feel real because the player understands the emotional weight of the letter. |

### Source-Story Sympathy & Primary Historical Grounding

| Cross-Check | Verdict | Assessment |
|---|---|---|
| **Source Story Adaptation** (`stories.md`: *The Beggar's Secret*) | **`SYMPATHETIC`** | Captures the core dynamic of the source story perfectly—the burgher's desperate fear of shame contrasted with the beggar's simple desire for fellowship, resolved through a secretive but heartfelt compromise. |
| **Primary Historical Grounding** (`2` linked sources) | **`GROUNDED`** | Accurately reflects 1403 burgher status anxiety; Markvart's terror of losing his guild standing if seen with a vagrant perfectly mirrors the Jihlava Oberhof rulings and Pseudo-Bernard's warnings on public shame. |

**Primary Historical Sources & Citations** *(Ready for future quest landing page)*:
- **Pseudo-Bernard on running a household (#8404)** (*14th-c. Bohemian Archival Parallel*, 13th c. (Czech ms. of 1447) · Bohemia / Moravia): Old Czech *Řeč Bernarda doktora o řádném hospodářství* on burgher household status anxiety, prudence, and fear of public shame. (Archival summary: It is wise to frequently check the state of one's affairs, because it brings less shame to cut back on expenses voluntarily before a fall than to be forced to do so after ruin strikes.)
  - *Citation:* oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), Řeč Bernarda doktora k velebnému a statečnému rytieři Rejmundovi o řádném hospodářství (2021), p. 174r [Record #8404]. — [Primary Edition](https://vokabular.ujc.cas.cz/moduly/edicni/edice/106bea81-ac2c-4aee-b699-c9e5700b4a8b/plny-text/s-aparatem/folio/174r)
  - *Primary Excerpt (trans.):* "To frequently look after one's things, which they are and how they are, is great prudence, for it is less shame to restrain oneself in time before a fall, than when one would already have fallen."
- **Jihlava Oberhof rulings (#6045)** (*14th-c. Bohemian Archival Parallel*, late 14th–early 15th c. · Bohemia / Moravia): Jihlava Oberhof ruling illustrating the acute sensitivity of rising burghers and councillors to public disgrace in the street. (Archival summary: The man threatened a sworn man that once he steps down and becomes a commoner, he will demand his money so aggressively that the man will be shamed for the rest of his life.)
  - *Citation:* Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 167 [Record #6045]. — [Primary Edition](https://www.rbmonline.cz/portal/book/984?lpage=167) · [Page Scan](https://www.rbmonline.cz/portal/book_by_id/984/175.jpg)
  - *Primary Excerpt (trans.):* "know that you have promised me and have not kept it for me; if I live to see the day that you become a commoner as I am now, I will demand payment from you in such a way that you must be ashamed of it as long as you ever live a day"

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
            <h3>Pseudo-Bernard on running a household (#8404)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">13th c. (Czech ms. of 1447) · Bohemia / Moravia</p>
          <p>Old Czech *Řeč Bernarda doktora o řádném hospodářství* on burgher household status anxiety, prudence, and fear of public shame. (Archival summary: It is wise to frequently check the state of one&#x27;s affairs, because it brings less shame to cut back on expenses voluntarily before a fall than to be forced to do so after ruin strikes.)</p>
          <blockquote class="source-quote">&ldquo;To frequently look after one&#x27;s things, which they are and how they are, is great prudence, for it is less shame to restrain oneself in time before a fall, than when one would already have fallen.&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">oddělení vývoje jazyka ÚJČ AV ČR (Vokabulář webový), Řeč Bernarda doktora k velebnému a statečnému rytieři Rejmundovi o řádném hospodářství (2021), p. 174r [Record #8404].</span>
            <span class="source-links"><a href="https://vokabular.ujc.cas.cz/moduly/edicni/edice/106bea81-ac2c-4aee-b699-c9e5700b4a8b/plny-text/s-aparatem/folio/174r" rel="noopener" target="_blank">Read primary edition &rarr;</a></span>
          </div>
        </article>
        <article class="source-card">
          <div class="source-card-top">
            <h3>Jihlava Oberhof rulings (#6045)</h3>
            <span class="quest-badge">14th-c. Bohemian Parallel</span>
          </div>
          <p class="source-meta">late 14th–early 15th c. · Bohemia / Moravia</p>
          <p>Jihlava Oberhof ruling illustrating the acute sensitivity of rising burghers and councillors to public disgrace in the street. (Archival summary: The man threatened a sworn man that once he steps down and becomes a commoner, he will demand his money so aggressively that the man will be shamed for the rest of his life.)</p>
          <blockquote class="source-quote">&ldquo;know that you have promised me and have not kept it for me; if I live to see the day that you become a commoner as I am now, I will demand payment from you in such a way that you must be ashamed of it as long as you ever live a day&rdquo;</blockquote>
          <div class="source-cite-foot">
            <span class="source-bib">Tomaschek, Johann Adolf, Der Oberhof Iglau in Mähren und seine Schöffensprüche aus dem 13. bis 16. Jahrhundert (1868), p. 167 [Record #6045].</span>
            <span class="source-links"><a href="https://www.rbmonline.cz/portal/book/984?lpage=167" rel="noopener" target="_blank">Read primary edition &rarr;</a> &middot; <a href="https://www.rbmonline.cz/portal/book_by_id/984/175.jpg" rel="noopener" target="_blank">View page scan &rarr;</a></span>
          </div>
        </article>
      </div>
    </div>
  </section>
```
</details>

### NPC Bio, Role & Action Consistency (`CONTRADICTORY`)

Both Markvart and Thomas have static `card` prompts and gated `knowledge` topics that reflect the blackmail fears of the PREVIOUS quest. Because this quest takes place after those fears are resolved, their freeform personas actively contradict the current narrative reality.

| Role | NPC (`soul_name`) | Occupation / Routine Trade | Appearance (`npc_clothing`) | Bio Check | Notes |
|---|---|---|---|---|---|
| **giver** | Markvart Schmidt (`kkut_extras_man_104`) | townsman | burgher (~427g): headwear: Master huntsman's hat | **`UPDATE_BIO`** | Persona card and `the_blood_tie` topic need updating to reflect that he now knows Thomas doesn't want money, but remains ashamed and afraid of public association. |
| **target** | Gaunt Thomas (`kkut_begginMonk_1`) | beggar | clergy (~283g): clothes: Wanderer's robe; headwear: Cleric's hood | **`UPDATE_BIO`** | Persona card needs updating to reflect that he has already revealed his true, benign intentions to Henry. |

## 2. Actionable Issues

### A. Requires Human Input (`2` issues)

- **[POLISH] L05** (reward_world) at `mechanics.slate_reward_text` (slate_reward_text): The slate_reward_text promises 'the first pick of what comes in' (implying a shop inventory discount), but Markvart is just a townsman with no shop, and the dialogue only ever promises 15 groschen.
  - **Option 1:** Clear the slate_reward_text completely.
  - **Option 2:** Change it to simply state '15 groschen'.
- **[POLISH] L06** (bible_period) at `npc_quest_lines.letter` (npc_quest_lines.letter): The letter promises a specific physical meeting ('come to the alley behind my lodgings after dark'), but the NPCs lack a custom package to actually go there. Players who stake out the alley will just see Thomas go to sleep in the slum, breaking immersion.
  - **Option 1:** Rewrite the letter to be less specific about time/place (e.g., 'I will send word when it is safe to meet').
  - **Option 2:** Accept the offscreen promise as a standard engine limitation, since the quest completes beforehand.

### B. Auto-Fixable by Model Pass (`4` issues)

- **[MAJOR] L01** (npc_bio) `[fix:UPDATE_BIO]` at `npc_knowledge[kkut_extras_man_104:the_blood_tie].text` (npc_knowledge[kkut_extras_man_104:the_blood_tie]): This topic is gated to unlock AFTER the predecessor quest, but the text expresses active fear of blackmail ('I'm sick with fear he will demand a ruinous sum of silver')—a fear the predecessor quest just resolved!
  - *Proposed Bio Update:* "Keep your voice down! Yes, Gaunt Thomas is my mother's sister's son. For years I was sick with fear he would demand silver to keep quiet, but I now know he only wants to remember our youth. Still, if the aldermen see me embracing a vagrant, they will turn their backs on me."
- **[MAJOR] L02** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_extras_man_104].card` (npc_person.card): Markvart's freeform persona card instructs the LLM that his main worry is blackmail and he needs a stranger to find out Thomas's intentions. This is obsolete and contradicts the state of this follow-up quest.
  - *Proposed Bio Update:* "You speak quickly and nervously, always glancing over your shoulder. You constantly smooth your clothes, terrified of looking dirty. You recently learned your beggar cousin Gaunt Thomas does not want to blackmail you, but merely wants your fellowship. You are deeply ashamed of how you treated him, but still terrified that associating with a vagrant will ruin your standing. You are also fretting because Veit Muller pawned your costly war gear. If asked what is wrong, you mention needing a quiet messenger."
- **[MAJOR] L03** (npc_bio) `[fix:UPDATE_BIO]` at `npc_person[kkut_begginMonk_1].card` (npc_person.card): Thomas's card instructs the LLM to act as if he is still keeping his intentions secret ('Markvart Schmidt wants to know what you intend...'), which contradicts his confession in the predecessor quest.
  - *Proposed Bio Update:* "You speak slowly with a raspy cough, staring at the ground, frequently rubbing your lame leg. You recently admitted to a stranger that you do not want your cousin Markvart's groschen, only his fellowship. You are waiting to see if Markvart will finally acknowledge you, but you remain a quiet beggar who listens more than he speaks."
- **[MINOR] L04** (voice_fluency) `[fix:QUEST_TEXT]` at `npc_quest_lines.offer` (npc_quest_lines.offer): The line starts with 'Lad, wait.' which makes no sense directly after Henry approaches and asks 'What is it now?'. It appears copy-pasted from the end of the predecessor scene.
  - *Proposed Rewrite:* "I've written a letter asking my cousin Thomas to come to my back door after dark for wine. I dare not approach the church steps myself; put it in his hand, and I'll pay you fifteen groschen."

## 3. Conversation Tree & Walked Paths

```mermaid
flowchart LR
    Start(["Walk up to Markvart Schmidt"]) --> Offer["Offer (deliver)"]
    Offer -. "optional more Q&A" .-> Offer
    Offer -- "decline" --> Declined(["Not Accepted"])
    Offer -- "accept" --> Active["Quest Active"]
    Active --> Target["Gaunt Thomas"]
    Target -- "hand" --> TurnIn["Return to Markvart Schmidt"]
    TurnIn -- "turnin" --> EndTruth(["Completed (Truth)"])
    Active -- "keep item" --> EndKept(["Completed (Kept)"])
    Active -- "abandon" --> EndAbandon(["Canceled (Abandoned)"])
```

| Path ID | Walkthrough Description | Ending | Preconditions | Verdict | Notes |
|---|---|---|---|---|---|
| `canonical_full` | Canonical Path (Full Exposition & Primary Resolution) | `truth` | — | **MINOR_ISSUES** | Conversational stitching error in the offer dialogue. |
| `canonical_minimal_expo` | Minimal-Exposition Path (Skip Optional `more` Questions) | `truth` | — | **MINOR_ISSUES** | Conversational stitching error in the offer dialogue. |
| `deliver_opened` | Break Seal & Read Letter En Route (`opened`) | `truth` | — | **MINOR_ISSUES** | Conversational stitching error in the offer dialogue. |
| `giver_kept` | Keep Item / Refuse Delivery (`keep`) | `kept` | — | **PASS** | Smoothly handles the player losing or keeping the letter. |
| `abandon` | Abandon Errand at Giver (`abandon`) | `abandoned` | — | **PASS** | Standard abandonment flow works correctly. |

## 4. In-Game Quest Testing & Walkthrough Guide

### Cast, Coordinates & Dev-Mode Teleport Commands

| Role | Name | Soul ID | Settlement | Daytime `(x, y, z)` | Console Teleport (`-devmode`) |
|---|---|---|---|---|---|
| **giver** | Markvart Schmidt | `kkut_extras_man_104` | Kuttenberg | `(3174.0, 656.0, 0.0)` | `#player:SetWorldPos({x=3174.0, y=656.0, z=0.0})` |
| **target** | Gaunt Thomas | `kkut_begginMonk_1` | Kuttenberg | `(3225.0, 630.6, 49.0)` | `#player:SetWorldPos({x=3225.0, y=630.6, z=49.0})` |

### Canonical Successful Walkthrough (`canonical_full`)

1. **Opening Greeting (Markvart Schmidt):** *"Lad! Come here, quickly. I have one last favour to ask."*
2. **Pick Choice:** `"You still look like you're sweating. What is it now?"` → **Henry:** *"You still look like you're sweating. What is it now?"*
3. **Markvart Schmidt:** *"Lad, wait. I've written a letter asking my cousin Thomas to come to my back door after dark for wine. I dare not approach the church steps myself; put it in his hand, and I'll pay you fifteen groschen."*
4. **Pick Choice:** `"Why can't you just talk to him?"` → **Henry:** *"Why can't you just talk to him?"*
5. **Markvart Schmidt:** *"If the merchant council sees me speaking with a vagrant, my standing is ruined. I want to mend things, but I won't lose my trade over it."*
6. **Pick Choice:** `"I'll help you."` → **Henry:** *"I'll help you."*
7. **Markvart Schmidt:** *"Thank the saints. You know where to find him by the marketplace. Keep it hidden, lad."*
8. **HUD Objective:** `Deliver Markvart's letter to Gaunt Thomas.`
9. **Journal Entry:** *"Markvart Schmidt gave me a letter for his cousin Gaunt Thomas, who sits on the church steps. It's an invitation for a drink, though Markvart insists it has to be kept quiet."*
10. **Pick Choice:** `"I've got a letter for you, from Markvart Schmidt."` → **Henry:** *"I've got a letter for you, from Markvart Schmidt."*
11. **Gaunt Thomas:** *"From Markvart? Let me see that... Well I never. I'll read it when the priests aren't watching."*
12. **Journal Entry:** *"I handed the letter to Gaunt Thomas. Markvart Schmidt will want to hear it."*
13. **Opening Greeting (Markvart Schmidt):** *"Well, lad? Is the letter safely in my cousin's hands, or are you trying to ruin me?"*
14. **Pick Choice:** `"I gave your cousin the letter."` → **Henry:** *"I gave your cousin the letter."*
15. **Markvart Schmidt:** *"You have my thanks, lad. Here are fifteen groschen for keeping a quiet tongue."*
16. **Journal Entry:** *"I put Markvart's quiet invitation into Gaunt Thomas's hand, and the burgher paid me fifteen groschen."*

### Alternate Branch Playtest Matrix

- **`canonical_minimal_expo`** (Minimal-Exposition Path (Skip Optional `more` Questions)): `"You still look like you're sweating. What is it …"` → `"I'll help you."` → `"I've got a letter for you, from Markvart Schmidt…"` → `"I gave your cousin the letter."`
- **`deliver_opened`** (Break Seal & Read Letter En Route (`opened`)): `"You still look like you're sweating. What is it …"` → `"Why can't you just talk to him?"` → `"I'll help you."` → `"I've got a letter for you, from Markvart Schmidt…"` → `"I gave your cousin the letter."`
- **`giver_kept`** (Keep Item / Refuse Delivery (`keep`)): `"You still look like you're sweating. What is it …"` → `"Why can't you just talk to him?"` → `"I'll help you."` → `"I'm sorry, I lost your letter."`
- **`abandon`** (Abandon Errand at Giver (`abandon`)): `"You still look like you're sweating. What is it …"` → `"Why can't you just talk to him?"` → `"I'll help you."` → `"I can't help you with this after all."`

### Automated E2E Quest Runner Commands (`wl2`)

```sh
# Compile & inspect deterministic JSON test plan locally:
python3 tools/quest_test/plan_compiler.py --quest a8005aa5cfc7
# Run canonical simulated-input playthrough + OCR/ASR verification on wl2:
scripts/run_quest_test.sh --host wl2 --quest a8005aa5cfc7 --single-scene --record-video
# Run all enumerated branches on wl2:
scripts/run_quest_test.sh --host wl2 --quest a8005aa5cfc7 --all-paths
```

