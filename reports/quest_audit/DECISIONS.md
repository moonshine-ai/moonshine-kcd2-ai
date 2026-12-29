# Human-in-the-Loop Quest Audit Decisions (`DECISIONS.md`)

**Updated:** 2026-12-26 22:42 UTC | **Decided:** `127` | **Dismissed (As-Is):** `2` | **Deferred:** `1` | **Pending Review:** `0` / `130`

> **Agent Handoff Usage:** Every item under **1. Approved Decisions to Execute** has been signed off by a human reviewer. Apply the chosen option and implementation note to the target quest/NPC tables, rebuild/test the mod, and re-run `scripts/audit_quests.py`.

## 1. Approved Decisions to Execute (`127`)

### A Beggar's Heart (`21afed4cdb2c`) — *Holy Jest* (`ask`, Enabled)

- **`21afed4cdb2c::npc_quest_lines.Skald_Structure::3b45fcaa`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.Skald Structure`
  - **Problem:** After completing the hand-in, Father Dominic immediately offers the NEXT story task (going to Sedletz to get Aquinas quotes for Benesh). Henry accepts, but the quest immediately ends with log_completed, leaving the Sedletz objective unrecorded and broken.
  - **Chosen Direction (Option 2):** Convert this into a multi-stage `ask` sequence if the engine supports it, but properly gate the objectives so it doesn't instantly complete.
- **`21afed4cdb2c::npc_quest_lines.reward_class::908f2e04`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here is the ` — slate: "a splinter of bone in a tin case, which he holds to be a saint's and will not say which"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The dialogue and slate promise a 'saint's bone in a tin case', but `reward_class` is empty and `reward_groschen=0`, so Henry receives nothing.)
  - **Current Value:** `Praise be, so there's still hope for the boy's heart. Here is the saint's bone I promised you.`
  - **Chosen Direction (Option 3):** If meant as offscreen/future hospitality (`whenever you pass my table`), rewrite `thanks` & `log_completed` so no physical object is claimed to change hands right now.

### A Bump in the Night (`f26563c14f8a`) — *A Bump in the Night* (`ask`, Enabled)

- **`f26563c14f8a::npc_quest_lines.lie::4b8824c5`** [BLOCKER / `epistemic`] on `npc_quest_lines.lie`
  - **Problem:** In the `giver_lied` path, Henry magically guesses Alice's exact secret (sneaking out to dance) without ever inspecting the ladder or speaking to her. Kunz's reply confirms it, treating a wild guess as the solved mystery.
  - **Current Value:** `Alice has been sneaking out her window at night to go dancing, so it must be her you heard.`
  - **Chosen Direction (Option 1):** Change the ungated `lie` option to a generic dismissal (e.g., 'It's just rats and settling timber. Nothing to worry about.'), and adjust Kunz's reply.
- **`f26563c14f8a::npc_quest_lines.Skald_Branching::8d96597e`** [MAJOR / `narrative_sense`] on `npc_quest_lines.Skald Branching`
  - **Problem:** In the `tell_secret` path, Henry threatens to tell Kunz about Alice's dancing. However, the dialogue routes back into the shared `report` node, where Henry only mentions demons and says nothing about Alice. The journal then falsely claims he ruined her and Kunz swore to throw her out.
  - **Chosen Direction (Option 1):** Create a dedicated `report_secret` dialogue branch where Henry explicitly tells Kunz about the dancing, followed by a new `thanks_secret` where Kunz reacts angrily toward Alice before agreeing to the cellar stakeout.

### Words Must Not Fail (`b2cc2651365c`) — *Words Must Not Fail* (`deliver`, Enabled)

- **`b2cc2651365c::npc_quest_lines.npc_quest_lines::1a00a947`** [BLOCKER / `epistemic`] on `npc_quest_lines.npc_quest_lines`
  - **Problem:** Severe dialogue branch cross-wiring. Henry dictates a violent curse in P3, but Father Ernest reads a soft, pious prayer. In P4, Henry dictates the verbatim text, but Ernest reads the violent curse. Furthermore, the verbatim dictation in P1 does not trigger the confiscation outcome intended by the source story to unlock Part II.
  - **Chosen Direction (Option 1):** Remap the `write` (verbatim) dialogue nodes to trigger the `read_verbatim` confiscation outcome to unlock Part II.

### Under the Light of the Moon (`40b49f90c3fc`) — *In the Stocks* (`duel`, Enabled)

- **`40b49f90c3fc::npc_quest_lines.pay_groschen::014d002b`** [BLOCKER / `reward_world`] on `npc_quest_lines.pay_groschen`
  - **Problem:** Henry spares Paul in exchange for Paul's purse, but `pay_groschen=20` is set and `reward_groschen=0`. This means Henry will mechanically pay Paul 20 groschen to spare him, instead of receiving a reward.
  - **Current Value:** `20`
  - **Chosen Direction (Option 1):** Set `pay_groschen=0` and `reward_groschen=150` (or appropriate amount) to correctly reward Henry for taking Paul's purse.
- **`40b49f90c3fc::npc_quest_text.offer::ca0c1b4e`** [MAJOR / `npc_bio`] on `npc_quest_text.offer`
  - **Problem:** Paul tells Henry 'Any evening you've the stomach for it, you'll find me in the tavern.' However, his actual engine daily routine is `08:00-20:00 farming@ceska parcel02` (gravedigger's plot) and sleeping there at night. He never goes to the tavern.
  - **Current Value:** `Do you now. A vagrant and a thief's friend, come to frighten the sacristan in his own town. Listen to me, brother. You want this settled? Then we settle it like men, not like gossips running to the bailiff. There's an empty yard behind the gravedigger's. Meet me there under the light of the moon, you and I, and whichever of us walks out of it has the right of it. Any evening you've the stomach for it, you'll find me in the tavern. I'll walk you there myself.`
  - **Chosen Direction:** Custom instruction (see note below)
  - **Reviewer Note / Exact Specification:** Paul is already set to be in the tavern by the mod, so this is an erroneous finding.

### Back on the Altar (`895f926a2b54`) — *In the Stocks* (`deliver`, Enabled)

- **`895f926a2b54::npc_quest_lines.ExitScript::61f7c076`** [MAJOR / `engagement`] on `npc_quest_lines.ExitScript`
  - **Problem:** quest_lint emitted: holder ExitScript names quest 506fd2dfa88c but the current string is empty, meaning the next phase of the chain will not trigger.
  - **Chosen Direction (Option 1):** Update ExitScript in the dialogue node to correctly point to quest 506fd2dfa88c
- **`895f926a2b54::quest_lint:emitted::b1527168`** [MAJOR / `reachability`] on `quest_lint:emitted`
  - **Problem:** `quest_lint.py` [emitted]: holder ExitScript names quest 506fd2dfa88c
  - **Chosen Direction (Option 1):** If intentional cross-quest chaining (e.g. `find_holder_lead_next`), whitelist `next_quest` in `quest_lint.py`.

### In the Stocks (`979c4fccd41b`) — *In the Stocks* (`retrieve`, Enabled)

- **`979c4fccd41b::npc_quest_lines.aside:paper_read::0c1a44ba`** [MINOR / `epistemic`] on `npc_quest_lines.aside:paper_read`
  - **Problem:** Henry comments on reading watch shifts, but the objective only requires picking up the silver chalice. If there is no paper item to interact with, this bark lacks context.
  - **Chosen Direction (Option 1):** Ensure a 'watch shift schedule' readable item is placed in the chest and must be taken to trigger this bark.

### A Witness Before the Bailiff (`506fd2dfa88c`) — *In the Stocks* (`ask`, Enabled)

- **`506fd2dfa88c::npc_quest_lines.offer::efd4f510`** [MAJOR / `narrative_sense`] on `npc_quest_lines.offer`
  - **Problem:** The entire offer sequence (greet_offer, offer, accept) is a verbatim 73-word copy-paste of the predecessor quest's outro. The player must listen to and accept the exact same pitch twice.
  - **Chosen Direction (Option 1):** Auto-start this quest directly from the predecessor's end without requiring a new offer node.
- **`506fd2dfa88c::npc_person[kkut_additive_man_135].card::8fb8d1a1`** [MAJOR / `npc_bio`] on `npc_person[kkut_additive_man_135].card`
  - **Problem:** Father Adam's card and ungated knowledge topics statically state he trusts Paul and blames Benesh. During this quest, he knows Paul is the thief, causing severe freeform chat contradictions.
  - **Chosen Direction (Option 1):** Add conditional instructions to the card (e.g., 'Before Henry returns the chalice, you believe... After, you know Paul is guilty').
- **`506fd2dfa88c::npc_knowledge[kkut_additive_man_52:paul_thief].text::42dc8020`** [MAJOR / `npc_bio`] on `npc_knowledge[kkut_additive_man_52:paul_thief].text`
  - **Problem:** Benesh's ungated knowledge topic 'paul_thief' statically states 'the cup's in his chest there'. During this quest, Henry has already retrieved the cup, making this statement a continuity error.
  - **Chosen Direction (Option 1):** Add an `after_quest` gate to disable this topic once the predecessor quest completes.

### Holy Jest (`1b754e7e1163`) — *Holy Jest* (`deliver`, Enabled)

- **`1b754e7e1163::npc_quest_lines.hand_reply::1b028513`** [MINOR / `narrative_sense`] on `npc_quest_lines.hand_reply`
  - **Problem:** On the `deliver_opened` path, Brother Thomas accepts the letter and reads it without noticing or commenting on the broken wax seal, despite Benesh explicitly telling Henry the inquiry is worthless if the seal is broken.
  - **Current Value:** `Another parish grievance? Hand it here. I read everything before it wastes the Abbot's time. Let's see...`
  - **Chosen Direction (Option 1):** Add an alternate `hand_reply` specifically for the `opened` branch where Thomas wryly notes the broken seal but decides to read it anyway.

### Letter of the Law (`f813728e4e86`) — *Holy Jest* (`retrieve`, Enabled)

- **`f813728e4e86::npc_quest_text.log_started::37fa0efa`** [MINOR / `epistemic`] on `npc_quest_text.log_started`
  - **Problem:** In the `canonical_minimal_expo` path, Father Dominic never explicitly states that he wants the book back 'so he can show Benesh in Aquinas's own words that a priest may laugh', but the journal assumes Henry knows this.
  - **Current Value:** `Father Dominic wants his Quaestiunculae back from Heinz Torwart, so he can show Benesh in Aquinas's own words that a priest may laugh. Heinz holds court at Havel's tavern down the hill from the church most days.`
  - **Chosen Direction (Option 2):** Move the explanation of why he needs the book from `more_reply` into the main `offer` text.

### Forget Me Not (`69e323aa6e55`) — *Forget Me Not* (`find`, Enabled)

- **`69e323aa6e55::npc_quest_lines.thanks_keepsake::0e12f53a`** [MAJOR / `reward_world`] on `npc_quest_lines.thanks_keepsake`
  - **Problem:** The quest lacks the dialogue node and scripting branch to hand in the optional carved wooden songbird, ignoring a key emotional beat established in the writer brief.
  - **Current Value:** `You brought them. And merciful heavens, this little wooden bird. Humphrey whittled me one of these every summer. He used to say I sang as sweet as a nightingale, which I never did, and he'd carve me one to prove it, and I thought the last of them was long lost in the grass out there.

To hold it again, with his flowers in my other hand, that brings me more peace than I've had this twelvemonth. Whatever you want to know, friend, you've only to ask me. I won't forget this.`
  - **Chosen Direction (Option 1):** Add a distinct `thanks_keepsake` dialogue node that triggers conditionally if Henry has the songbird in his inventory when reporting.

### Proof Against Her (`d95f87482c53`) — *Words Must Not Fail* (`retrieve`, Enabled)

- **`d95f87482c53::npc_quest_lines.routine_day::91ce9291`** [MINOR / `reward_world`] on `npc_quest_lines.routine_day`
  - **Problem:** Quest giver spends daytime inside a private/trespass zone (`giver kkut_woman_223 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Christine spends her day in a private trespass zone, making it a crime for Henry to approach her for the hand-in.)
  - **Chosen Direction:** Custom instruction (see note below)
  - **Reviewer Note / Exact Specification:** This is an erroneous finding. The mod already forces her to be outdoors at a sweeping spot.
- **`d95f87482c53::npc_cast[target:kkut_additive_man_138]::65b7c774`** [POLISH / `bible_period`] on `npc_cast[target:kkut_additive_man_138]`
  - **Problem:** Father Ernest visibly spawns with a dagger, which may be incongruous for his pious clerical role.
  - **Chosen Direction (Option 1):** Remove the dagger from his npc_clothing loadout.

### Look Before You Leap (`9915deba67a8`) — *Look Before You Leap* (`travel`, Experimental)

- **`9915deba67a8::npc_quest_lines.reward_class::020c8fc1`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here's your ` — slate: 'a lump of ore with silver showing in it, the kind the men keep back for luck'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The quest dialogue and journal continually promise Henry 'a lump of lucky silver ore' for his troubles, but `reward_class` is completely empty and groschen is 0, meaning the game transfers no reward to Henry's inventory upon hand-in.)
  - **Current Value:** `Just sitting there? Kurva, if Walter isn't planning a fight, it has to be Tuma Mason feeding us lies. I'll have it out with him. Here's your silver ore.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### Midnight Milk (`7f22a52013d7`) — *Midnight Milk* (`leave`, Experimental)

- **`7f22a52013d7::npc_quest_lines.reward_class::3a320100`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here's the ` — slate: 'a round of cheese and a basket of eggs, and a word of thanks nobody else is to hear'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The quest dialogue explicitly promises and hands over physical goods ('Here's the cheese and eggs I promised'), but `reward_class` is empty and `reward_groschen` is 0, so the player receives absolutely nothing.)
  - **Current Value:** `God bless you, lad! If they cried out, they took it. Here's the cheese and eggs I promised. Maybe now the milk will flow again.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### Silver for Silver (`c40a9b4e8264`) — *Fools and their Money* (`retrieve`, Experimental)

- **`c40a9b4e8264::npc_quest_lines.reward_class::45ec44a7`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`take this ` — slate: "a pilgrim's badge from a shrine he walked to as a young man, and has kept since"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Quest promises and logs an immediate physical reward ('take this badge'), but `reward_groschen == 0` and `reward_class` is empty, so nothing is transferred to Henry's inventory.)
  - **Current Value:** `Praise be! The Lord has shown me mercy through you. Here, take this badge. It brought me safely from the shrine, and I pray it keeps you safe as well.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### One Cheese by St. Gall's (`ab368bb03875`) — *One Cheese by St. Gall's* (`retrieve`, Experimental)

- **`ab368bb03875::npc_quest_lines.reward_class::e01dab56`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here's your ` — slate: 'a sack of good grain and a side of bacon at the killing'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Quest promises an immediate physical reward ('a sack of good grain and a side of bacon at the killing') but reward_groschen=0 and reward_class is empty, so Henry receives nothing. Furthermore, 'at the killing' implies a future seasonal pig-slaughter event the engine cannot fulfill for a transient player.)
  - **Current Value:** `Finally. About time he learned some respect. Here's your grain and bacon.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### Through the Back Door (`a8005aa5cfc7`) — *The Beggar's Secret* (`deliver`, Experimental)

- **`a8005aa5cfc7::npc_quest_lines.reward_kind::0a6437d7`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_kind`
  - **Problem:** Markvart promises Henry a standing discount at his 'stall' and the quest uses `reward_kind="discount"`. However, Markvart (`kkut_extras_man_104`) is a generic townsman with a loitering routine, not a shopkeeper. The discount mechanic will silently fail and the dialogue promises a nonexistent reward.
  - **Chosen Direction (Option 1):** Change the reward to a groschen payout and rewrite the dialogue/logs to remove 'stall' references.

### God's Provision (`a2af1037ed1a`) — *God's Provision* (`retrieve`, Experimental)

- **`a2af1037ed1a::npc_quest_lines.npc_routine::3aede1f4`** [MAJOR / `bible_period`] on `npc_quest_lines.npc_routine`
  - **Problem:** Father Clement's physical routine inexplicably assigns him to 'maliruvLek_vykradaciHrobuHome' (a grave robber's home) instead of a parish church, completely contradicting his role as a priest.
  - **Chosen Direction (Option 1):** Assign Clement a proper daily routine loitering at the Kuttenberg parish church and sleeping at the rectory.
- **`a2af1037ed1a::npc_quest_lines.Skald_Tree::9b04c4de`** [MINOR / `epistemic`] on `npc_quest_lines.Skald Tree`
  - **Problem:** When Henry returns to Clement after brokering with Kunigunde, the dialogue tree forces him to repeat the initial 'open' line and Clement to repeat his 'refuse' line before Henry can say she agreed.
  - **Chosen Direction (Option 1):** Add a conditional root node that triggers automatically when returning with the broker agreement, bypassing the generic 'open'/'refuse' exchange.

### A Gentleman's Word (`264c9b0cae91`) — *A Gentleman's Word* (`retrieve`, Experimental)

- **`264c9b0cae91::npc_quest_lines.reward_class::968d80a3`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here is the ` — slate: 'a fine hat and a pair of gloves he no longer wears, the sort a man is noticed in'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The quest promises and logs an immediate physical reward (a hat and gloves), but reward_groschen=0 and reward_class is empty, so PayReward transfers nothing to Henry's inventory.)
  - **Current Value:** `Ah, my family's seal! You have done a gentleman a great service today. Here is the hat and the gloves I promised you.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
- **`264c9b0cae91::npc_quest_lines.pay_groschen::7da4911b`** [MINOR / `reward_world`] on `npc_quest_lines.pay_groschen`
  - **Problem:** The quest's mechanical pay_groschen is set to 20, but the bios, opinions, and knowledge tables explicitly and repeatedly state the debt is 30 groschen.
  - **Current Value:** `20`
  - **Chosen Direction (Option 1):** Increase pay_groschen to 30 in the quest mechanics to match the lore.

### Dirty Linen (`173c225b46a0`) — *Dirty Linen* (`ask`, Experimental)

- **`173c225b46a0::npc_quest_lines.npc_routine::bf4ae9df`** [MAJOR / `narrative_sense`] on `npc_quest_lines.npc_routine`
  - **Problem:** The quest premise and objective send Henry to find Andreas at Henslin Binder's bathhouse in the evening. However, Andreas's daily routine keeps him at 'ksta_homeInnHub_1' doing mining/woodwork until 20:00, then sleeping.
  - **Chosen Direction (Option 1):** Update Andreas's routine to include an evening block (e.g., 18:00-23:00) at Henslin Binder's bathhouse so he can actually be found there.

### The Spare Key (`9654b87dc6b4`) — *Bread and Penance* (`beat`, Experimental)

- **`9654b87dc6b4::npc_quest_lines.after_quest::2898df05`** [MAJOR / `npc_bio`] on `npc_quest_lines.after_quest`
  - **Problem:** Multiple knowledge topics and opinions for both Joan and Julian (e.g., husband_vitek, julian_intrusion, errand_beat, brother_vitek) assume Vitek has already left for Sedletz, but these are UNGATED. Players can trigger these dialogues before the predecessor quest (2d747c63d9d0) occurs, leaking the plot prematurely.
  - **Chosen Direction (Option 1):** Add after_quest="2d747c63d9d0" to all knowledge topics for both Joan and Julian that explicitly reference Vitek being away or Julian claiming the house.
- **`9654b87dc6b4::npc_quest_lines.npc_quest_text::6251dc41`** [POLISH / `narrative_sense`] on `npc_quest_lines.npc_quest_text`
  - **Problem:** The quest is titled 'The Spare Key' and Julian's bio highlights his constant rubbing of the iron house key he stole. Yet the key is never mentioned in dialogue, and Henry only asks him to 'renounce his claim'.
  - **Chosen Direction (Option 1):** Add the key to dialogue so Henry demands he hand over the key as proof of renouncing the claim.

### Dead Stone (`f880a070a7cb`) — *The Tally Slate* (`beat`, Experimental)

- **`f880a070a7cb::npc_quest_lines.log_completed_beaten::bd0584a3`** [MAJOR / `narrative_sense`] on `npc_quest_lines.log_completed_beaten`
  - **Problem:** On the fallback path where Henry fights Lambert after 'threaten_no' (due to kind=beat), there is no dedicated log_completed_beaten journal. The game will fall back to log_completed_threatened, which falsely implies Lambert yielded to words without a fight.
  - **Chosen Direction (Option 1):** Add a dedicated log_completed_beaten journal that acknowledges Henry had to brawl Lambert to get the coin.

### A Dog's Dinner (`2d184a8965a4`) — *Fox for Mutton* (`beat`, Experimental)

- **`2d184a8965a4::npc_quest_lines.reward_class::3e3c1dc7`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here's a ` — slate: 'his word that Henry will have what help he can give: he will tell Henry whatever he knows, when asked'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory!
  - **Current Value:** `He swore it? God bless you, lad! At least that bastard won't be feeding anyone else his vermin. Here's a few groschen for your trouble.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### Hush Money (`981171a6f443`) — *The Beggar's Secret* (`deliver`, Experimental)

- **`981171a6f443::npc_quest_lines.kept_reply::11d9ff67`** [POLISH / `narrative_sense`] on `npc_quest_lines.kept_reply`
  - **Problem:** Henry casually tells Markvart he didn't deliver the letter (which contains groschen). Markvart yells but letting Henry walk away with his silver without a threat or reputation hit feels slightly undercooked, even for a coward.
  - **Current Value:** `You didn't give it to him? Sakra, what kind of errand boy are you? You think I have silver to throw away in the mud? Get out of my sight!`
  - **Chosen Direction:** Custom instruction (see note below)
  - **Reviewer Note / Exact Specification:** Have Markvart run to tell the guard, with dialog indicating such, and make Henry a wanted man.

### Hard Nut to Crack (`57541a40d029`) — *Hard Nut to Crack* (`retrieve`, Experimental)

- **`57541a40d029::npc_quest_lines.npc_routine::886c8100`** [MINOR / `reward_world`] on `npc_quest_lines.npc_routine`
  - **Problem:** William's bio and the quest premise cast him as a corrupt guard who shakes down travelers on the Kolin road, but his KCD2 NPC (kkut_closedCastle_vlasskyDvur_10) has 'no default routine rows', meaning he acts as a static guard inside the Italian Court and will never be seen patrolling outside.
  - **Chosen Direction (Option 1):** Add a daytime patrol schedule to William so he actually walks the Kolin road.

### Thick as Pitch (`9284cd53f7fe`) — *By the Horns* (`retrieve`, Experimental)

- **`9284cd53f7fe::npc_quest_lines.reward_world::1032d288`** [MINOR / `reward_world`] on `npc_quest_lines.reward_world`
  - **Problem:** Henry pays 10 groschen of his own money to Oswald on the 'pay' branch, but Thomas rewards him with 0 groschen and no items. Henry takes a net financial loss for helping a nobleman.
  - **Chosen Direction (Option 3):** Leave as-is: it is a valid RPG choice to spend money to bypass a skill check, and fits the trope of a noble exploiting a commoner with promises of 'clout'.

### Going the Whole Hog (`b17956d4b2d6`) — *Fit for a Lord* (`find`, Experimental)

- **`b17956d4b2d6::npc_quest_lines.routine_day::7ff59c66`** [MINOR / `reward_world`] on `npc_quest_lines.routine_day`
  - **Problem:** Quest giver spends daytime inside a private/trespass zone (`giver kmis_woman_21 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Matilda spends her entire day in a private zone (RathausHub_2), making her inaccessible to Henry without trespassing.)
  - **Chosen Direction (Option 1):** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.

### Divide and Rule (`9c54370d1cab`) — *Look Before You Leap* (`ask`, Experimental)

- **`9c54370d1cab::npc_quest_lines.N/A::57557964`** [MINOR / `reward_world`] on `npc_quest_lines.N/A`
  - **Problem:** Henry can bribe Tuma Mason, a wealthy pit master, with a mere 20 groschen to confess to a highly lucrative embezzlement and manipulation scheme.
  - **Chosen Direction (Option 2):** Remove the 'pay' branch entirely and rely solely on 'persuade' and 'threaten' for a high-status NPC.

### Served in Person (`b0a49af8e1d7`) — *Served in Person* (`deliver`, Experimental)

- **`b0a49af8e1d7::npc_quest_lines.more_reply::cd8b00a6`** [BLOCKER / `bible_period`] on `npc_quest_lines.more_reply`
  - **Problem:** Implied deliberate animal cruelty (`dog fight`) prohibited by `bible.md` §5.3.
  - **Current Value:** `Because he thinks avoiding the law makes it disappear. He bickers over a dog fight wager like a petulant child instead of acting his station.`
  - **Chosen Direction (Option 2):** Replace the subplot if it hinges on harming an animal.
- **`b0a49af8e1d7::npc_quest_lines.hand_reply::edfdfb68`** [MAJOR / `engagement`] on `npc_quest_lines.hand_reply`
  - **Problem:** The source story and writer's brief specifically establish a dilemma: the nobleman fears an ambush and offers Henry a bribe to lie. The quest dialogue completely drops this, leaving a flat delivery without the promised 'Hear every side, then choose' tension.
  - **Current Value:** `What's this? A writ from Suchdol? Saint Wenceslas, I told that ink-stained fool to leave me be. I suppose I have to take it now.`
  - **Chosen Direction (Option 1):** Add a 'pay' branch where Petschkau offers Henry groschen to take the letter back and lie to the scribe.
- **`b0a49af8e1d7::npc_routine[ksuc_man_17]::668413c1`** [MAJOR / `npc_bio`] on `npc_routine[ksuc_man_17]`
  - **Problem:** Richard Smith's schedule is set to sleep 24/7 (00:00-00:00 sleeping), contradicting his role as a working scribe and making him awkward to interact with during the day.
  - **Chosen Direction (Option 1):** Assign a standard burgher or scribe routine allowing him to sit or work during the day.

### A Sour Stomach (`5f8274531a7f`) — *A Sour Stomach* (`ambush`, Experimental)

- **`5f8274531a7f::npc_quest_lines.npc_quest_lines::136607d1`** [BLOCKER / `reward_world`] on `npc_quest_lines.npc_quest_lines`
  - **Problem:** The quest auto-completes immediately after Ernest gives Henry his hood and silver to fetch the charm, leaving the player with quest items but no objective.
  - **Chosen Direction (Option 1):** Change the quest to a sequential chain so Henry actually visits Stinky William to get the charm.
- **`5f8274531a7f::npc_quest_lines.npc_quest_lines::c399f58a`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.npc_quest_lines`
  - **Problem:** The dialogue sequence completely skips the post-ambush confrontation with Roger; the narrative relies on `log_told` to assert the confrontation happened.
  - **Chosen Direction (Option 1):** Add the missing `return_confront` dialogue node where Henry returns to the Hole in the Wall and intimidates Roger to get the real name.
- **`5f8274531a7f::npc_quest_lines.offer::58eddcaf`** [MAJOR / `epistemic`] on `npc_quest_lines.offer`
  - **Problem:** Ernest says 'Roger claims Stinky William... demand twenty groschen and a worn garment', but Henry never relayed this information to him.
  - **Chosen Direction (Option 1):** Have Ernest state that 'witches of his kind always demand a garment and silver' as general knowledge, rather than attributing it to Roger.
- **`5f8274531a7f::npc_quest_lines.npc_routine::0faaa775`** [MAJOR / `reward_world`] on `npc_quest_lines.npc_routine`
  - **Problem:** The objective directs Henry to 'Ask Roger at the Hole in the Wall', but Roger's daily routine never includes a visit to any tavern (he works and sleeps at the Chmelna Gate Hub).
  - **Chosen Direction (Option 1):** Update Roger's daily routine to include an evening slot at the Hole in the Wall.

### Till Death Do Us Part (`c25f8b641a23`) — *Till Death Do Us Part* (`deliver`, Experimental)

- **`c25f8b641a23::npc_quest_lines.report::280ec9a1`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.report`
  - **Problem:** The quest drops the core dilemma. Alan begs Henry to lie, but Henry returns and just says 'I put your letter in Alan's hands.' Marika gives a reward without even asking if her husband is coming back. The emotional payoff is entirely missing.
  - **Current Value:** `I put your letter in Alan's hands.`
  - **Chosen Direction (Option 1):** Change quest structure to allow Henry to choose between 'report_truth' and 'report_lie' to Marika.
- **`c25f8b641a23::npc_quest_lines.reward_class::696d07da`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here is the ` — slate: 'a standing price at her stall or shop, below what strangers pay, for as long as she keeps it'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The quest promises a physical reward/discount ('Here is the standing price I promised') but reward_class is empty and reward_groschen=0, meaning Henry receives nothing in his inventory.)
  - **Current Value:** `God bless you. Here is the standing price I promised, for as long as I keep this stall.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### A Pattern of Spite (`3888b7f1c905`) — *A Pattern of Spite* (`retrieve`, Experimental)

- **`3888b7f1c905::npc_quest_lines.pay::6b9c62af`** [BLOCKER / `reward_world`] on `npc_quest_lines.pay`
  - **Problem:** Henry bribes Thomas with 10 groschen (`pay_groschen=10`), and in return Thomas hands over the purse AND the half a threescore (30 groschen) wages he owes. Thomas essentially accepts 10 groschen to immediately lose 30 groschen and his hostage purse, which makes absolutely zero economic or narrative sense.
  - **Current Value:** `I'll give you some silver for your trouble if you let the purse and the coin go.`
  - **Chosen Direction (Option 1):** Change the `pay` branch so Henry pays the full 30 groschen debt out of his own pocket to free the purse and pretend to the journeyman the master paid.
- **`3888b7f1c905::npc_quest_lines.Quest_Structure::26d8eddd`** [MAJOR / `source_fidelity`] on `npc_quest_lines.Quest Structure`
  - **Problem:** The adaptation flattens the compelling historical dilemma. In the source, the master reasonably argues the boy ruined expensive materials and drank, offering him an apprentice's jacket instead of coin. Here, that detail is hidden behind a failed persuasion check, and the entire `broker` path revolves around an unrelated, petty apology over a 'garrison contract'. The player has no option to side with Thomas on the merits of the ruined saddle-tree.
  - **Chosen Direction (Option 1):** Rewrite the `refuse` and `broker` paths to center on the ruined saddle-tree vs. guild strictures, allowing Henry to broker a compromise where Thomas gives up the purse and offers a jacket/lesser coin.

### Word of the Law (`c094c0181565`) — *Word of the Law* (`travel`, Experimental)

- **`c094c0181565::npc_quest_lines.kind::85af9a3f`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.kind`
  - **Problem:** Mechanical mismatch. The source story requires Henry to ask a scribe for a legal ruling. `kind=travel` only supports observing from a distance. The writer attempted to pivot to 'spying for a bribe' mid-conversation, causing massive narrative confusion.
  - **Chosen Direction (Option 1):** Change quest kind to `ask` so Henry can actually talk to David Baker and retrieve the ruling.
- **`c094c0181565::npc_quest_lines.reward_class::5f752428`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here's the ` — slate: 'a sack of good grain and a side of bacon at the killing'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Quest dialogue and slate promise 'a sack of good grain and a side of bacon', but `reward_class` is empty and `reward_groschen` is 0, so Henry receives nothing in his inventory.)
  - **Current Value:** `God be praised! So John hasn't bought him off yet, and that false oath won't stand. Here's the grain and bacon, just as I said.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### The Promised Kettle (`621de4c29420`) — *The Promised Kettle* (`retrieve`, Experimental)

- **`621de4c29420::npc_quest_lines.pay::f576644d`** [BLOCKER / `reward_world`] on `npc_quest_lines.pay`
  - **Problem:** Henry can pay Cecily 10 groschen to recover the kettle, but John only rewards Henry with an offscreen hot meal (reward_groschen=0). Henry has no reason to pay out of pocket for a stranger.
  - **Current Value:** `How about some silver for your trouble?`
  - **Chosen Direction (Option 1):** Add a groschen reward to the quest that covers the 10 groschen bribe plus a profit margin.

### Bitter Bread (`a5107bcaa496`) — *Bitter Bread* (`retrieve`, Experimental)

- **`a5107bcaa496::npc_quest_text.offer::10cfe926`** [BLOCKER / `narrative_sense`] on `npc_quest_text.offer`
  - **Problem:** The quest's central premise and economics are contradictory. The bios establish that Jan owes Heinz 40 groschen, and Heinz threw Jan's wages back due to 4 copper coins. But the quest text (`offer`, `open`, `greet_owed`) frames this as Jan 'snatching Heinz's green leather purse' and Heinz needing it so the guild doesn't take his ovens. Additionally, the `pay` branch has Henry giving Jan 10 groschen, resulting in Jan handing over a purse containing 40 groschen.
  - **Current Value:** `Jan paid in false copper! I threw it back, so he snatched my green leather purse. The guild will take my ovens without it! Fetch it, and I'll tell you which of the masters takes on a stranger without asking where he came from.`
  - **Chosen Direction (Option 1):** Rewrite the quest dialogue (`offer`, `open`, `greet_owed`, `objective`) to frame Henry as a debt collector retrieving Jan's purse of wages, and remove the `pay` branch since paying Jan 10g to hand over 40g makes no economic sense.

### Fools and their Money (`59d7bf630d5b`) — *Fools and their Money* (`retrieve`, Experimental)

- **`59d7bf630d5b::npc_quest_lines.pay::50e1a08b`** [BLOCKER / `reward_world`] on `npc_quest_lines.pay`
  - **Problem:** Henry pays 25 groschen of his own money to Alan, just so Alan will hand over a purse containing 'a few groschen' to give to Basil. This is economically nonsensical; Henry is bribing a debtor to pay a debt that is smaller than the bribe.
  - **Current Value:** `Here is some silver for your trouble. Just give me a few groschen to take back to the monk so he'll leave you alone.`
  - **Chosen Direction (Option 1):** Remove the 'pay' branch entirely, as bribing a debtor to pay a small debt makes no sense.

### The Lion's Share (`4a1d0558ccd6`) — *Silver Linings* (`retrieve`, Experimental)

- **`4a1d0558ccd6::npc_quest_lines.reward_class::78dfd229`** [BLOCKER / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** The `pay` path requires Henry to spend 10 groschen (`pay_groschen=10`), but Eberhard's reward for the quest is purely offscreen roleplay text (`reward_groschen=0`, `reward_class=(empty)`). This means Henry pays his own silver to complete the quest and receives nothing of value in return, violating the economic plausibility of playing a mercenary fence.
  - **Chosen Direction (Option 1):** Add a valuable physical item (e.g., a skill book or treasure map) to `reward_class` to compensate Henry.

### Bargain at Easter (`05826f880ba8`) — *Bargain at Easter* (`retrieve`, Experimental)

- **`05826f880ba8::npc_quest_lines.reward_groschen::678bcc29`** [BLOCKER / `reward_world`] on `npc_quest_lines.reward_groschen`
  - **Problem:** Henry pays 10 groschen on the 'pay' branch to retrieve the purse, but receives absolutely no money or physical items back at hand-in, taking a net loss to complete the micro quest.
  - **Chosen Direction (Option 2):** Assign a tangible 'reward_class' item (such as unique shoes or tool) worth at least 15 groschen so the player breaks even.
- **`05826f880ba8::npc_quest_lines.more_reply::1f709209`** [MAJOR / `source_fidelity`] on `npc_quest_lines.more_reply`
  - **Problem:** The primary historical source and the bios state this dispute was caused by Father Paul gossiping at the well. The quest text drops the priest entirely, reducing the story to a generic 'he sold me a bad horse' plot.
  - **Current Value:** `Horschan breeds weak nags fit only for the knacker's yard. He kept his mouth shut to cheat me out of a fair price.`
  - **Chosen Direction (Option 1):** Rewrite 'offer' and 'more_reply' so Nicholas explicitly blames Father Paul for letting the truth slip at the well.

### Change for the Worse (`98521309fed1`) — *Bitter Bread* (`ask`, Experimental)

- **`98521309fed1::npc_quest_lines.pay::d475f45c`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.pay`
  - **Problem:** The source story has the counterfeiter bribing Henry 20 groschen to stay quiet. Here, standard 'ask' mechanics force Henry to pay the counterfeiter 10 groschen to confess to a hanging offense, completely inverting the narrative and economic logic.
  - **Current Value:** `Here is some silver for your trouble. Just tell me where the coin came from.`
  - **Chosen Direction (Option 1):** Change this to a bespoke 'bribe' branch where Kvyetoslav pays Henry via Moonshine.PayMoney.

### The Tally Slate (`d2269763a8cc`) — *The Tally Slate* (`ask`, Experimental)

- **`d2269763a8cc::npc_quest_lines.threaten_no::e8a9b972`** [BLOCKER / `epistemic`] on `npc_quest_lines.threaten_no`
  - **Problem:** If Henry fails to persuade and fails to threaten Ralph, Ralph refuses to speak ('You won't touch me... Try it.'). However, the quest instantly updates to 'log_told' claiming Ralph admitted everything, and Henry reports the full truth to William.
  - **Current Value:** `You won't touch me in broad daylight. Try it.`
  - **Chosen Direction (Option 1):** Add a failure node where Henry returns empty-handed if he fails all checks.
- **`d2269763a8cc::npc_quest_lines.reward_class::b5bc8cd3`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here's your ` — slate: 'a lump of ore with silver showing in it, the kind the men keep back for luck'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (William verbally hands over a luck-stone ('Here's your stone.'), but reward_class is empty and reward_groschen is 0, meaning the player receives absolutely nothing.)
  - **Current Value:** `Nine baskets? Ralph's a blind fool! Lambert called twelve on Thursday, and that's what I'm owed. He just used it to rob a Czech! Here's your stone.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### Bad Company (`61b064e872ee`) — *Bad Company* (`ask`, Experimental)

- **`61b064e872ee::npc_quest_lines.reward_class_/_quest_structure::8302bc5f`** [BLOCKER / `reward_world`] on `npc_quest_lines.reward_class / quest_structure`
  - **Problem:** The hand-in sequence stitches the offer, acceptance, and directions for a second unwritten quest (going to Bylany) directly into the closing sequence. Henry accepts the new task, but the quest immediately closes via `log_completed` with no new objectives, no mechanical reward for this step (empty reward_class), and no tracking for the Bylany task.
  - **Chosen Direction (Option 1):** Split into two chained quests: Give Isabel an actual reward here (like the skill book from the source story), and move the Bylany offer to the start of Part 2.

### Bread and Penance (`2d747c63d9d0`) — *Bread and Penance* (`mind`, Experimental)

- **`2d747c63d9d0::npc_quest_lines.N/A::69cb3998`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.N/A`
  - **Problem:** The narrative premise ('giver leaves on pilgrimage and you check on his wife while he is away') fatally clashes with the `mind` quest mechanic, which requires Henry to return to the giver. Checking on someone three times implies days passing, making it absurd that Vitek is standing in Kuttenberg waiting. The completed log further breaks the illusion by noting 'he let me eat by the hearth'.
  - **Chosen Direction (Option 1):** Change the quest premise: Vitek isn't leaving yet, but is simply hiding from his wife's temper at a tavern and wants Henry to check if she's calmed down.

### A Mason's Due (`42dcfffb11e9`) — *Dirty Linen* (`beat`, Experimental)

- **`42dcfffb11e9::npc_quest_lines.pay::fc26dcf1`** [BLOCKER / `reward_world`] on `npc_quest_lines.pay`
  - **Problem:** Henry pays his own groschen TO Henslin so that Henslin can 'pay' Andreas his wages. This makes no narrative sense (Henry should just pay Andreas directly) and is a mechanical mismatch.
  - **Current Value:** `Here's some silver. Give it to Andreas and tell him it's his back wages.`
  - **Chosen Direction (Option 1):** Remove the pay branch entirely, as Henry paying the employer makes no sense.
- **`42dcfffb11e9::npc_quest_lines.reward_class::4f23759a`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Andreas promises and 'gives' his wife's grandfather's mining boots, but reward_class is (empty), meaning the player receives nothing in their inventory.
  - **Chosen Direction (Option 1):** Assign a valid item GUID to reward_class for a pair of high-quality boots.

### Dead Men's Silver (`e8ec9a1d5e47`) — *Dead Men's Silver* (`return`, Experimental)

- **`e8ec9a1d5e47::npc_quest_text.objective::24f0bf11`** [BLOCKER / `narrative_sense`] on `npc_quest_text.objective`
  - **Problem:** Mechanical mismatch: The quest requires Henry to return Ginger's stolen goods to the coffin, but Ginger never gives Henry the items, and the world action prompts Henry to 'Recover grave goods from the coffin' instead of placing them.
  - **Current Value:** `Return the grave goods to the coffin.`
  - **Chosen Direction (Option 1):** Add an item handover in the 'agreed' dialogue, and change the world node mechanic to an 'insert' or 'drop' interaction at the coffin.

### Fox for Mutton (`5b3ad4bccce6`) — *Fox for Mutton* (`ask`, Experimental)

- **`5b3ad4bccce6::npc_quest_text.onward_offer::4a984eb8`** [BLOCKER / `narrative_sense`] on `npc_quest_text.onward_offer`
  - **Problem:** Massive stitching and objective mismatch. In P1.18, Heinz asks Henry to tell Henslin Kohl the guildmaster. But in the very next line, Heinz inexplicably changes the subject, asking Henry to go confront Nicholas the huntsman at his ruined lodge. Henry then actually goes to Henslin Kohl. The onward dialogue points to the wrong NPC.
  - **Chosen Direction (Option 1):** Rewrite onward offer and agreed lines to maintain the focus on Henslin Kohl and direct Henry to the guildhall.
- **`5b3ad4bccce6::npc_quest_lines.persuade_yes::32af3914`** [MAJOR / `reward_world`] on `npc_quest_lines.persuade_yes`
  - **Problem:** Emmeram promises Henry a physical 'fox-fur hat and gloves' as a bribe for silence across all success branches, but the engine does not grant custom equippable items in an `ask` quest without explicit `gift` configuration. This creates a broken reward promise.
  - **Current Value:** `Fine! The soldiers took the deer, so I buy what Nicholas brings. Nobody has sickened. Take this fox-fur hat and gloves, made from the very beasts, and forget we spoke.`
  - **Chosen Direction:** Custom instruction (see note below)
  - **Reviewer Note / Exact Specification:** Offer free (non-fox) meat for a month, and add the mechanic to allow Henry to buy one piece of meat a day for no cost for 30 days.
- **`5b3ad4bccce6::npc_quest_lines.pay_yes::78c2cb60`** [MAJOR / `narrative_sense`] on `npc_quest_lines.pay_yes`
  - **Problem:** In the `pay` branch, Henry pays Emmeram 10 groschen to learn the truth, but Emmeram bizarrely responds by accepting the coin and then immediately offering Henry a bribe (the hat and gloves) to keep quiet. Cross-bribing makes no economic or narrative sense.
  - **Current Value:** `For a bit of silver, fine. It's fox. Venison is gone. Take this fox-fur hat and these gloves, and tell your friend it was mutton.`
  - **Chosen Direction (Option 1):** Rewrite the `pay_yes` line so Emmeram simply accepts the silver as fair compensation for lost profits and confesses without offering a counter-bribe.

### The Landlord of the Dead (`1ad9b30cd309`) — *The Landlord of the Dead* (`beat`, Experimental)

- **`1ad9b30cd309::npc_quest_lines.npc_routine::b74a91c0`** [BLOCKER / `engagement`] on `npc_quest_lines.npc_routine`
  - **Problem:** Berchta's daily routine places her inside a private trespass zone for the entire day (11 private, 12 private, 14 private), forcing Henry to commit a crime to start or hand in the quest.
  - **Chosen Direction (Option 1):** Move Berchta's daytime animal_care and loitering nodes to the public street or yard.
- **`1ad9b30cd309::npc_quest_lines.Quest_Graph::053fc070`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.Quest Graph`
  - **Problem:** In the fallback path, after Father Sebastian rejects Henry's threat (threaten_no), the quest incorrectly proceeds to the success state (greet_owed), allowing Henry to falsely report that the priest agreed to waive the fee.
  - **Chosen Direction (Option 1):** Route the failed threaten check back to the 'pay' option.
- **`1ad9b30cd309::npc_quest_lines.Quest_Design::41a7bf05`** [MAJOR / `narrative_sense`] on `npc_quest_lines.Quest Design`
  - **Problem:** The design note explicitly promises a third talkable soul (Joerg the gravedigger) as an alternate resolution for a cheaper, unblessed burial. This entire branch is missing from the compiled quest.
  - **Chosen Direction (Option 1):** Implement the third soul (Joerg) and the alternate 'pay' objective.
- **`1ad9b30cd309::npc_quest_lines.pay_groschen::2629de2d`** [MAJOR / `reward_world`] on `npc_quest_lines.pay_groschen`
  - **Problem:** Berchta states the fee is 12 groschen and she has 6, leaving a remainder of 6. However, the pay_groschen parameter charges Henry 10 groschen.
  - **Current Value:** `10`
  - **Chosen Direction (Option 1):** Change pay_groschen to 6 to match the explicit dialogue math.
- **`1ad9b30cd309::npc_quest_lines.routine_day::08c7ca17`** [MINOR / `reward_world`] on `npc_quest_lines.routine_day`
  - **Problem:** Quest giver spends daytime inside a private/trespass zone (`giver kkut_woman_229 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker.
  - **Chosen Direction (Option 1):** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.

### A Hare's Breadth (`e02914b2b5ac`) — *Fit for a Lord* (`find`, Experimental)

- **`e02914b2b5ac::npc_quest_lines.routine_day::64c6b079`** [MINOR / `reward_world`] on `npc_quest_lines.routine_day`
  - **Problem:** Quest giver spends daytime inside a private/trespass zone (`giver kmis_woman_21 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Matilda spends her day in a private zone, meaning the player will be trespassing while trying to start or hand in the quest.)
  - **Chosen Direction (Option 1):** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.

### Fit for a Lord (`8a3cbc4e2af6`) — *Fit for a Lord* (`find`, Experimental)

- **`8a3cbc4e2af6::npc_quest_lines.reward_class::101692ab`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** The source story and Matilda's bio explicitly state she rewards foragers with 'thick slices of heavy pie'. The quest gives a 'rumour' about a master builder and 0 items/groschen, which contradicts the setup.
  - **Chosen Direction:** Custom instruction (see note below)
  - **Reviewer Note / Exact Specification:** Please change the reward_kind to item, come up with a custom name for the pie (reusing an existing art asset if possible) and ensure it buffs Henry so he's constantly well-fed for two days (goes no lower than 95, and never goes over 100).
- **`8a3cbc4e2af6::npc_quest_lines.routine_day::5b46f7c2`** [MINOR / `reward_world`] on `npc_quest_lines.routine_day`
  - **Problem:** Quest giver spends daytime inside a private/trespass zone (`giver kmis_woman_21 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Matilda spends her entire daytime schedule inside `kmis_areaRathausHub_2`, which is a private trespass zone. Players cannot freely walk up to her to initiate the quest without risking a crime flag.)
  - **Chosen Direction (Option 1):** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.

### To Cap It All (`b4366797d0b5`) — *Fit for a Lord* (`find`, Experimental)

- **`b4366797d0b5::npc_quest_lines.reward_class::2dc07136`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here's your ` — slate: 'several slices of her pie, cut thick, which keep a man fed longer than bread'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Dialogue promises physical slices of pie ('Here's your pie, lad'), but reward_class is empty, meaning Henry receives no item inventory transfer.)
  - **Current Value:** `Aye, these will do nicely. Saint Lawrence be praised, the high table is saved. Here's your pie, lad, it'll keep you fed longer than any bread.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
  - **Reviewer Note / Exact Specification:** Change this to several slices of the pie mentioned in earlier stages of the quest, each slice of which keeps Henry well-fed (never below 95 or above 100) for two days, and which never goes off.
- **`b4366797d0b5::npc_quest_lines.routine_day::764da3be`** [MINOR / `reward_world`] on `npc_quest_lines.routine_day`
  - **Problem:** Quest giver spends daytime inside a private/trespass zone (`giver kmis_woman_21 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker. (Quest giver spends the daytime inside a private trespass zone, hiding the quest marker and forcing Henry to break the law to speak with her.)
  - **Chosen Direction (Option 1):** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.

### Cold Comfort (`8d55e08151b0`) — *Cold Comfort* (`retrieve`, Experimental)

- **`8d55e08151b0::npc_quest_lines.broker_reply::4df6fa10`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.broker_reply`
  - **Problem:** Father Nicholas prematurely gives up the hood in his `broker_reply` ('Take the wretched hood and go'), but the script then forces Henry to go back to Lene to broker the apology, leading to a loop where Henry returns to Nicholas and triggers `open` again to get the hood a second time.
  - **Current Value:** `Is that so? Well, the Lord teaches us to forgive the repentant. Take the wretched hood and go.`
  - **Chosen Direction (Option 1):** Rewrite `broker_reply` to just accept the proposal ('Go and tell her my terms, then.') so the hood is only handed over in `brokered_yes`.
- **`8d55e08151b0::npc_quest_lines.npc_routine::8cb991a8`** [MAJOR / `npc_bio`] on `npc_quest_lines.npc_routine`
  - **Problem:** Father Nicholas is a parish priest whose dialogue directs Henry to 'find him around the church during the day'. However, his daytime routine is `loitering@maliruvLek_vykradaciHrobuHome` (a graverobber's home), which physically contradicts his bio, role, and the quest directions.
  - **Chosen Direction (Option 1):** Change Father Nicholas's routine to an idle/loiter spot at the Kuttenberg church.
- **`8d55e08151b0::npc_quest_lines.npc_routine::939dc709`** [MINOR / `engagement`] on `npc_quest_lines.npc_routine`
  - **Problem:** Lene spends 08:00-20:00 doing housekeeping inside a private zone (`havirska02Butcher`), making the quest giver inaccessible to the player without trespassing.
  - **Chosen Direction (Option 1):** Move her sweeping/housekeeping routine out to the butcher's public yard or storefront.
- **`8d55e08151b0::npc_quest_lines.routine_day::29ba8d43`** [MINOR / `reward_world`] on `npc_quest_lines.routine_day`
  - **Problem:** Quest giver spends daytime inside a private/trespass zone (`giver kkut_woman_247 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker.
  - **Chosen Direction (Option 1):** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.

### Lead into Gold (`32ae2d3192e8`) — *Fools and their Money* (`ask`, Experimental)

- **`32ae2d3192e8::npc_quest_lines.Graph_Structure::9a13dce9`** [BLOCKER / `epistemic`] on `npc_quest_lines.Graph Structure`
  - **Problem:** In Path 3 (persuade_fail_fallback), Joseph maintains his lie ('I melted the silver down') after Henry fails the threaten check. However, the graph immediately drops into log_told, where Henry magically records that Joseph confessed to selling it to Tobias, and Henry reports this to Basil.
  - **Chosen Direction (Option 2):** Reroute `threaten_no` to a failure state where Henry must report back that the chalice is melted.
- **`32ae2d3192e8::npc_quest_lines.reward_class::d88d5ed3`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`reward_kind='wine' (a bottle of the abbey's own wine, better than anything an inn pours)` — slate: "a bottle of the abbey's own wine, better than anything an inn pours"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The quest logs and dialogue explicitly promise a physical reward ('a bottle of the abbey's own wine'), but reward_groschen=0 and reward_class is empty, so no item is transferred to the player's inventory.)
  - **Current Value:** `Lord preserve us, Tobias the merchant has it? Then it isn't ruined yet. Here, take the wine, as I promised.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### Charity Begins at Home (`0ef0965edb4e`) — *Charity Begins at Home* (`retrieve`, Experimental)

- **`0ef0965edb4e::npc_cast[target:kkut_additive_man_134]::b9891b3c`** [BLOCKER / `npc_bio`] on `npc_cast[target:kkut_additive_man_134]`
  - **Problem:** Father Vincent is a parish priest, but his KCD2 daily schedule has him milling at 'maliruvLek_vykradaciHrobuHome' (a grave robber's home) for 12 hours a day, which completely breaks his persona and world plausibility.
  - **Chosen Direction (Option 1):** Update Father Vincent's `npc_routine` to route him to a church or parsonage hub in Kuttenberg.
- **`0ef0965edb4e::npc_quest_lines.open::13956ae7`** [MINOR / `voice_fluency`] on `npc_quest_lines.open`
  - **Problem:** On the `broker` path, when Henry returns to Father Vincent, he must use the generic `open` line, which forces Vincent to repeat his exact `refuse` line before Henry can finally deliver Constance's apology.
  - **Current Value:** `I've come for Constance's leather purse.`
  - **Chosen Direction (Option 1):** Add a direct `brokered` entry node on the target that bypasses `open` and `refuse` if Henry already has Constance's apology.
- **`0ef0965edb4e::npc_quest_lines.persuade::59af3602`** [POLISH / `engagement`] on `npc_quest_lines.persuade`
  - **Problem:** Henry's `persuade` is a generic plea ('She's an old woman...'). He misses the chance to blackmail the priest with the Kolin mistress info (as played out in the source story).
  - **Current Value:** `She's an old woman. It's her life savings and she needs it to survive.`
  - **Chosen Direction (Option 1):** Move the Kolin mistress info from `more` into the main `offer` so Henry always knows it, then rewrite `persuade` to use it as an explicit blackmail option.

### The Beggar's Secret (`f6b3fd8270d8`) — *The Beggar's Secret* (`ask`, Experimental)

- **`f6b3fd8270d8::npc_quest_text.offer::cce2b311`** [BLOCKER / `reward_world`] on `npc_quest_text.offer`
  - **Problem:** Markvart's final hand-in dialogue introduces a second quest phase (delivering a letter) and a permanent shop discount, but the quest engine correctly assumes the `ask` quest is over and completes it immediately. No letter item is given, breaking the narrative promise.
  - **Current Value:** `My cousin Gaunt Thomas begs on the church steps. I'm terrified he'll demand silver to keep our blood tie quiet. I dare not be seen with a vagrant, but if you find out what he's planning, I'll pay you.`
  - **Chosen Direction (Option 1):** Remove the letter delivery and shop discount promises entirely from the hand-in, ending the quest naturally after Markvart pays Henry.

### Pearls Before Swine (`7f9b10570ff1`) — *Silver Linings* (`retrieve`, Experimental)

- **`7f9b10570ff1::npc_quest_lines.pay_groschen::3952cfa8`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.pay_groschen`
  - **Problem:** The quest premise (and Writer Brief) requires Henry to pose as a fence and *buy* the stolen goods. However, `pay_groschen=0` and there is no `pay` branch. Instead, the `persuade` branch has Henry convince a greedy thief to just hand over a valuable pearl necklace for free, which destroys the narrative logic.
  - **Current Value:** `0`
  - **Chosen Direction (Option 1):** Add a proper `pay` branch with `pay_groschen` where Henry actually buys the item.
- **`7f9b10570ff1::npc_quest_lines.log_completed_threatened::ad276941`** [MAJOR / `epistemic`] on `npc_quest_lines.log_completed_threatened`
  - **Problem:** On the fallback path where the `threaten` check fails (P3.14 'Shove off'), the player must acquire the necklace via pickpocketing/knockout. However, the hand-in uses `log_completed_threatened` (P3.22 'I scared it out of him'), which is factually false if the dialogue failed.
  - **Current Value:** `John didn't want to part with the pearl necklace, so I scared it out of him. I returned it to Eberhard.`
  - **Chosen Direction (Option 1):** Add a `stolen` branch and `log_completed_stolen` for when Henry acquires the item outside of dialogue.

### The Golden Legend (`2ce1b27ac5b9`) — *Water From a Stone* (`retrieve`, Experimental)

- **`2ce1b27ac5b9::npc_quest_lines.Skald_branching::1bd033c4`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.Skald branching`
  - **Problem:** Path `persuade_fail_fallback` shows Henry threatening Kunz, Kunz refusing ('You don't frighten me, vagrant.'), and then the quest immediately continuing to `log_handed` ('I have the plan of the pipes...'). Failing the coerce check grants the item anyway, breaking the retrieve mechanics.
  - **Chosen Direction (Option 1):** Fix the Skald branch routing so `threaten_no` loops back to the hub, forcing Henry to pay or steal.

### The Last Straw (`c5dbd14588c4`) — *By the Horns* (`retrieve`, Experimental)

- **`c5dbd14588c4::npc_quest_lines.threaten_no::308422eb`** [BLOCKER / `epistemic`] on `npc_quest_lines.threaten_no`
  - **Problem:** When Henry fails the threaten check, Godfrey refuses to hand over the straw ('Try it, lad...'). However, the quest immediately proceeds to the log_handed state as if Henry magically acquired the bundle.
  - **Current Value:** `Try it, lad, and I'll chase you all the way to Kuttenberg with this rake!`
  - **Chosen Direction (Option 1):** Route `threaten_no` to a hard failure state, forcing Henry to steal the straw or pay for it.
- **`c5dbd14588c4::npc_quest_lines.reward_class::e892b0a2`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here is your ` — slate: "a wildman's costume of his own, pitch and tow, to wear at the rehearsal"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Thomas hands Henry his wildman suit and tells him to meet in the woods, but `reward_class` is empty and `reward_groschen=0`, so Henry receives nothing in his inventory.)
  - **Current Value:** `By Saint Wenceslas, we have everything! Here is your wildman suit, lad. Keep it away from open flames, mind you. Meet us in the woods for the rehearsal.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### Let Sleeping Dogs Lie (`a662ec5ebbf9`) — *Let Sleeping Dogs Lie* (`beat`, Experimental)

- **`a662ec5ebbf9::npc_quest_lines.threaten_no::0af1c8ee`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.threaten_no`
  - **Problem:** The quest lacks a post-combat `ask_surrender` node after `threaten_no` triggers a fistfight. It jumps straight to the generic hand-in, and uses `log_completed_threatened` which falsely claims Henry 'frightened' Roger without fighting. It also fails to implement the source story's consequence that violence causes a public scene.
  - **Current Value:** `I'd like to see you try it, youngster.`
  - **Chosen Direction (Option 1):** Add an `ask_surrender` node and a unique `log_completed_beaten` that acknowledges the physical fight.

### Words at the Well (`dbea5a2dfce7`) — *Words at the Well* (`travel`, Experimental)

- **`dbea5a2dfce7::npc_quest_lines.reward_class::fae591db`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here is the ` — slate: "a bottle of the abbey's own wine, better than anything an inn pours"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The quest dialogue and slate explicitly promise a bottle of abbey wine, but `reward_class` is empty and `reward_groschen=0`, so `PayReward` gives the player nothing.)
  - **Current Value:** `Bandits? Oh, merciful heavens. That's bad, but at least it isn't witchcraft. Thank you, friend. Here is the wine I promised.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### A Mother's Plea (`7d3d74779aa2`) — *Bad Company* (`ask`, Experimental)

- **`7d3d74779aa2::npc_quest_lines.reward_class::820b7093`** [BLOCKER / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** reward_kind is set to 'goods' but reward_class is empty. The engine will crash or fail when attempting to grant a null item during hand-in.
  - **Chosen Direction (Option 1):** Change reward_kind to 'none' since the dialogue only promises offscreen hospitality (a hot supper).
- **`7d3d74779aa2::npc_quest_lines.npc_cast::ae64311c`** [MAJOR / `npc_bio`] on `npc_quest_lines.npc_cast`
  - **Problem:** Droopy Andreas's character is built entirely around sitting at a shrine all day in strict penitential prayer. However, his engine schedule is '07:00-19:00 drinking@kbyl_home3Hub_2'. He will be physically seen drinking in a tavern hub all day.
  - **Chosen Direction (Option 1):** Recast the target to an NPC with a purely loitering/sitting routine without a drinking schedule.

### A Fool and His Money (`3fd6ec9c8213`) — *A Sour Stomach* (`buy`, Experimental)

- **`3fd6ec9c8213::npc_quest_lines.lie::1a127c98`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.lie`
  - **Problem:** The `lie` branch allows Henry to lie to the giver without doing the errand, magically producing the charm out of thin air to hand over to Weaver.
  - **Current Value:** `Here is the charm, but he wanted forty groschen. I covered the rest myself.`
  - **Chosen Direction (Option 1):** Move this `lie` branch to the hand-in sequence so it is only available AFTER Henry has acquired the charm from William.
- **`3fd6ec9c8213::npc_quest_lines.npc_quest_lines::b2d80858`** [MINOR / `engagement`] on `npc_quest_lines.npc_quest_lines`
  - **Problem:** The interaction with Stinky William is entirely linear. There is no option to persuade him, intimidate him as a false holy man, or pickpocket the charm.
  - **Chosen Direction (Option 1):** Add a `threaten` branch where Henry threatens to report him to the parish/watch for selling fake charms.

### A Blind Eye (`ba0f7a14012f`) — *A Blind Eye* (`ask`, Experimental)

- **`ba0f7a14012f::npc_quest_lines.reward_class::6acf6740`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Richard promises 'the gate will open for you one night' in his dialogue and journals, but reward_class is empty. The game has no systemic way to honor this promise offscreen without a custom script or a physical key, leading to player frustration.
  - **Chosen Direction (Option 1):** Change the dialogue and journals to promise and deliver a few groschen instead, setting reward_groschen=25.
- **`ba0f7a14012f::npc_quest_lines.giver_routine::4ed189c8`** [MAJOR / `reward_world`] on `npc_quest_lines.giver routine`
  - **Problem:** Giver kkut_man_202 (Richard) spends his 24-hour guard_post schedule inside a private hub (kkut_homeAreaRadnicni16Hub_1), where Henry would be trespassing to speak with him, hiding the quest marker.
  - **Chosen Direction (Option 1):** Change Richard's daily routine to stand at a public guard post marker near the town hall.
- **`ba0f7a14012f::npc_quest_lines.routine_day::0f2c89da`** [MINOR / `reward_world`] on `npc_quest_lines.routine_day`
  - **Problem:** Quest giver spends daytime inside a private/trespass zone (`giver kkut_man_202 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker.
  - **Chosen Direction (Option 1):** Add a `routine_day` bench/street override in `npc_quest_lines` so the giver stands in a public spot by day.

### The Prodigal Son (`6a8f707440d8`) — *Bad Company* (`deliver`, Experimental)

- **`6a8f707440d8::npc_quest_lines.reward_class::29f354ac`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** The primary source story explicitly states: 'The mother will give a reward of a skill book for scholarship'. However, this quest gives 0 groschen and only a mechanically useless 'rumour' about Menhard pawning war gear—a character Henry already confronted and resolved two quests ago.
  - **Chosen Direction (Option 1):** Change `reward_kind` to `item`, assign a scholarship skill book GUID to `reward_class`, and rewrite Isabel's `thanks` dialogue to hand over Andreas's old book.

### A Fair Trade (`d1af27512095`) — *Water From a Stone* (`ask`, Experimental)

- **`d1af27512095::npc_quest_lines.threaten_no::2b204538`** [MAJOR / `narrative_sense`] on `npc_quest_lines.threaten_no`
  - **Problem:** In the `persuade_fail_fallback` path, Robert's defiant denial (`threaten_no`) is immediately followed by `log_told`, making Henry magically know the answer anyway. There is no failure state for this interaction.
  - **Current Value:** `Go ahead and tell him. I'd like to see a Kuttenberg bailiff try to prove it.`
  - **Chosen Direction (Option 1):** Create a `log_unresolved` state where Henry reports to Hannes that Robert refused to talk, potentially failing the quest.
- **`d1af27512095::npc_quest_lines.reward_groschen::586bb7ac`** [MINOR / `reward_world`] on `npc_quest_lines.reward_groschen`
  - **Problem:** The quest's `pay_groschen` is 10, and the `reward_groschen` is 10. A player taking the 'pay' branch will do the entire quest for a net-zero return.
  - **Chosen Direction (Option 1):** Increase `reward_groschen` to 20 or 25 so the player still turns a profit if they pay Robert.

### The Cursed Coat (`9472d1cf3080`) — *The Cursed Coat* (`ask`, Experimental)

- **`9472d1cf3080::npc_quest_lines.threaten_no::4a5e44ce`** [BLOCKER / `epistemic`] on `npc_quest_lines.threaten_no`
  - **Problem:** If Henry fails his final skill check (threaten_no), William refuses to speak and tells him to leave, but the quest immediately logs `log_told` and allows Henry to report the truth to John as if he succeeded.
  - **Current Value:** `You think a few hard words frighten a man who's stared down angry boars? Get out of my son's house.`
  - **Chosen Direction (Option 1):** Add a failure state journal log for when all checks fail, leading to Henry reporting to John that William refused to speak.
- **`9472d1cf3080::npc_quest_lines.reward_class::5b8c50f7`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here's the ` — slate: 'a haunch of venison, quietly, and the next one too'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (John explicitly promises and hands over a haunch of venison, but `reward_class` is empty and `reward_groschen` is 0, so the player receives nothing in their inventory.)
  - **Current Value:** `Grain? The old bastard was feeding them? Bloody hell, I feel like a fool, but at least it's not a curse. Here's the meat I promised.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### Mending the Flock (`008e00408a64`) — *Words at the Well* (`deliver`, Experimental)

- **`008e00408a64::npc_quest_lines.hand_reply::b0e9392e`** [BLOCKER / `narrative_sense`] on `npc_quest_lines.hand_reply`
  - **Problem:** Andrew is illiterate and says 'I'll have someone read it to me'. But the letter explicitly details the explosive secret of the cow, Hedvika, and Stephen! If any villager reads it for him, the secret is exposed, defeating the priest's entire goal of quiet reassurance.
  - **Current Value:** `The priest? Kurva, what does he want with me? Give it here. I'll have someone read it to me, but I expect nothing but lies.`
  - **Chosen Direction (Option 1):** Rewrite the letter text to be safely cryptic, e.g., 'I know the truth of the new beast, and I know your kin was wronged. I will not compound the sin.'
- **`008e00408a64::npc_quest_lines.reward_class::90ca9c87`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here is the ` — slate: "a pilgrim's badge from a shrine he walked to as a young man, and has kept since"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The dialogue promises and the journal logs the receipt of a pilgrim's badge, but `reward_class` is empty so Henry receives nothing in his inventory.)
  - **Current Value:** `God bless you, friend. A small step, but a necessary one. Here is the badge I promised you, may it keep you safe on the roads.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### A Watchful Eye (`10643da73ae6`) — *A Watchful Eye* (`mind`, Experimental)

- **`10643da73ae6::npc_quest_text.offer::1dbad097`** [BLOCKER / `narrative_sense`] on `npc_quest_text.offer`
  - **Problem:** The writer attempts to start a second quest (pressing William) by reusing the `offer`, `accept`, and `agreed` fields at the end of the same quest. A single quest table only has one set of these fields, meaning the engine will overwrite the initial quest start or break.
  - **Current Value:** `That housemaid Bozhena is half-mad with grief and drink, wandering around her beehives at night. Look in on her for me a few times to ensure she hasn't taken a fall. Do that, and I'll tell you a secret about a certain hired hand.`
  - **Chosen Direction (Option 1):** End the quest after the bailiff shares the rumour in `thanks`, moving the 'press William' task to a separate follow-up quest.

### Worn Groschen (`275bb731e79a`) — *Worn Groschen* (`beat`, Experimental)

- **`275bb731e79a::npc_quest_text.log_completed_beaten::2549c168`** [MAJOR / `narrative_sense`] on `npc_quest_text.log_completed_beaten`
  - **Problem:** The quest lacks a 'log_completed_beaten'. If 'threaten' fails and the player is forced to beat the merchant in combat, the journal reports 'I frightened Kunz Engel', ignoring the actual violence.
  - **Chosen Direction (Option 1):** Add a `log_completed_beaten` specifically for winning the fistfight, acknowledging the violence ('I beat some sense into him until he took the coin.').

### A Bitter Harvest (`0305400cfec7`) — *A Watchful Eye* (`ask`, Experimental)

- **`0305400cfec7::npc_quest_lines.threaten_no::4a6ff7b0`** [BLOCKER / `epistemic`] on `npc_quest_lines.threaten_no`
  - **Problem:** When William refuses the threat in `threaten_no` ('Try it, you bastard...'), the script immediately fires `log_told` stating 'William finally spat it out' and letting Henry report the full confession to Joseph, even though William explicitly refused to speak and no fight occurred.
  - **Current Value:** `Try it, you bastard. I've got a pitchfork right here.`
  - **Chosen Direction (Option 1):** Change `kind` to `beat` so `threaten_no` initiates a fistfight that yields the confession upon victory.
- **`0305400cfec7::npc_quest_lines.pay::9240fbc1`** [MAJOR / `reward_world`] on `npc_quest_lines.pay`
  - **Problem:** Henry pays 10 groschen out of pocket on the `pay` branch, but the quest's total reward is exactly 10 groschen. The player nets zero groschen for completing the errand on this branch, making the mechanical choice feel pointless.
  - **Current Value:** `Here's a few groschen. Now tell me what's really going on.`
  - **Chosen Direction (Option 1):** Increase `reward_groschen` to 25 to ensure Henry turns a profit even if he pays.

### Thieves Among Thieves (`06d4f43b3574`) — *Silver Linings* (`beat`, Experimental)

- **`06d4f43b3574::npc_quest_lines.reward_class::fd9773ea`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here is the ` — slate: "the key to the gang's shared loot chest, and everything in it"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (Eberhard promises and logs giving Henry a key, but `reward_class` is empty, so no item is given. Furthermore, on the `pay` branch, Henry spends 10 groschen of his own money to receive literally nothing, breaking economic logic.)
  - **Current Value:** `God be praised. He's gone? Good. Here is the key to the chest we kept in the cellar. Take whatever is left.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
- **`06d4f43b3574::npc_person.name::d546b128`** [MINOR / `bible_period`] on `npc_person.name`
  - **Problem:** The name 'Denis' is anachronistically French/English for a Polish or Bohemian commoner in 1403. The accurate equivalent would be Diviš or Dionizy.
  - **Chosen Direction (Option 1):** Rename the character to 'Divish the Pole' (anglicized Czech).

### Silver Linings (`f714312ba1c8`) — *Silver Linings* (`retrieve`, Experimental)

- **`f714312ba1c8::npc_quest_lines.reward_groschen::9d22cc2c`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_groschen`
  - **Problem:** Henry pays 10 groschen to Richard Ramhead out of pocket on the 'pay' branch, but Eberhard gives 0 groschen upon return, contradicting Eberhard's promise of 'good silver' and creating an unrewarded net loss for the player.
  - **Chosen Direction (Option 1):** Set 'reward_groschen' to 15+ to reimburse the 10 groschen and reward the player.
- **`f714312ba1c8::npc_cast[target:kkut_additive_man_68]::7eef0df5`** [MAJOR / `npc_bio`] on `npc_cast[target:kkut_additive_man_68]`
  - **Problem:** Richard Ramhead's Engine Body has 'combat_level=none', which fundamentally breaks his narrative role as a feared brawler who 'breaks heads' if the player initiates a fight on the threaten branch.
  - **Chosen Direction (Option 1):** Change his backend configuration to 'combat_level=competent' or higher.

### Liquid Silver (`42b8784a319b`) — *Liquid Silver* (`travel`, Experimental)

- **`42b8784a319b::npc_quest_text.offer::9ee8252a`** [MAJOR / `narrative_sense`] on `npc_quest_text.offer`
  - **Problem:** The transcript assigns the follow-up request about Thomas to `npc_quest_text.offer` [P1.14], but that field was already used for the initial quest offer [P1.02]. An engine quest can only have one `offer` string.
  - **Current Value:** `Voices in the dark said my cousin Amice pours liquid silver from her ale barrels in Pschitoky! I can't go look without the lads mocking me, but if you watch her taps for me, I'll make it worth your while.`
  - **Chosen Direction (Option 1):** Move the Thomas follow-up dialogue into the next sequential quest's `offer` node.

### By the Horns (`cc9015310bd4`) — *By the Horns* (`retrieve`, Experimental)

- **`cc9015310bd4::npc_quest_lines.reward_class::1782fd85`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here is the ` — slate: 'a length of dyed cloth and the name of a tailor who will cut it for nothing on his word'), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The quest dialogue and slate promise 'a length of dyed cloth', but `reward_class` is empty, so PayReward transfers nothing to the player's inventory.)
  - **Current Value:** `Saint Wenceslas, you actually got them! A perfect set. Here is the length of dyed cloth I promised, and tell the tailor at the lower square I sent you.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.
- **`cc9015310bd4::npc_quest_lines.pay_groschen::da967bd7`** [MINOR / `narrative_sense`] on `npc_quest_lines.pay_groschen`
  - **Problem:** Thomas's bio card says he is willing to pay the 10 groschen, but he never hands Henry the coin. If Henry uses the 'pay' branch, he pays out-of-pocket for a noble's errand without any acknowledgement that he's fronting the cash.
  - **Current Value:** `10`
  - **Chosen Direction (Option 2):** Change Henry's 'pay' dialogue to acknowledge he's intentionally paying out of pocket to secure the valuable cloth reward.

### Idle Hands (`0d0389c3a063`) — *Liquid Silver* (`ask`, Experimental)

- **`0d0389c3a063::npc_quest_lines.pay_groschen::cc4fab37`** [MAJOR / `reward_world`] on `npc_quest_lines.pay_groschen`
  - **Problem:** pay_groschen is 10, but reward_groschen is 8. On the 'pay' branch, Henry spends more to bribe Thomas than he earns from completing the quest.
  - **Current Value:** `10`
  - **Chosen Direction (Option 3):** Remove the 'pay' branch entirely, relying only on persuade/threaten.

### A Heavy Cup (`5effd8f66f5e`) — *A Heavy Cup* (`retrieve`, Experimental)

- **`5effd8f66f5e::npc_quest_lines.reward_class::b76a3116`** [MAJOR / `reward_world`] on `npc_quest_lines.reward_class`
  - **Problem:** Quest promises/logs an immediate physical reward (`Here is a ` — slate: "a wheel of the brothers' cheese and a loaf, and the same again whenever Henry passes"), but `reward_groschen == 0` and `reward_class` is empty, so `PayReward` transfers nothing to Henry's inventory! (The quest promises a physical reward (cheese and bread) in `offer` and `thanks`, but `reward_groschen` is 0 and `reward_class` is empty. The items will not be transferred to Henry's inventory.)
  - **Current Value:** `God bless you, lad. You saved my parish from the archdeacon's wrath. Here is a wheel of cheese and a loaf for you.`
  - **Chosen Direction (Option 1):** Assign a matching KCD2 item GUID from `Tables.pak` (or custom item) to `npc_quest_lines.reward_class` so `PayReward` creates it on screen.

### A Cow in the Dark (`68a8068f1368`) — *Words at the Well* (`ask`, Experimental)

- **`68a8068f1368::npc_quest_text.offer::92a20c15`** [BLOCKER / `narrative_sense`] on `npc_quest_text.offer`
  - **Problem:** The hand-in sequence contains a second set of `offer`/`accept`/`agreed` lines offering a pilgrim's badge to deliver an apology. This overwrites the quest's actual start fields in the Skald schema, breaking the database.
  - **Current Value:** `If the bailiff hears bandit talk, he'll punish us. Andrew won't speak to me, but he's by the well and might tell a stranger about the cow. Learn the truth, and I'll say a mass for your dead next time I have the altar.`
  - **Chosen Direction (Option 1):** Split P1.17-P1.19 into a new chained quest ID (e.g., 'Mending Fences').
- **`68a8068f1368::npc_quest_lines.pay::f9aaa02a`** [MAJOR / `narrative_sense`] on `npc_quest_lines.pay`
  - **Problem:** Mechanical mismatch. Andrew is fiercely protective of his sister's exile, deeply resentful of the parish, and refuses to give them a single groschen. He would not sell his most guarded family secret to a stranger for 10 groschen.
  - **Current Value:** `How about a purse of silver to refresh your memory?`
  - **Chosen Direction (Option 1):** Remove the `pay` branch entirely and rely strictly on `persuade` and `threaten`.

### Water From a Stone (`5fca71286f7c`) — *Water From a Stone* (`ask`, Experimental)

- **`5fca71286f7c::npc_person[kkut_additive_man_84].card::7ac29b4f`** [BLOCKER / `npc_bio`] on `npc_person[kkut_additive_man_84].card`
  - **Problem:** Hannes's bio (card, opinions, and knowledge) explicitly states he knows the water comes from monastery land, that Kunz holds the deeds, and that Robert is breaking pipes in Bylany. This completely breaks the premise of this quest, where Hannes claims he doesn't know where the water comes from.
  - **Chosen Direction (Option 1):** Rewrite Hannes's entire bio to remove all mentions of Robert, Kunz Neumann, and Bylany until Part 2.
- **`5fca71286f7c::npc_quest_lines.pay_groschen::36a6f540`** [MAJOR / `reward_world`] on `npc_quest_lines.pay_groschen`
  - **Problem:** Henry pays Alan 10 groschen on the `pay` branch, but the quest's `reward_groschen=0` and Hannes only gives a rumour (`reward_kind=rumour`). This means Henry loses 10 groschen out of his own pocket to complete the quest.
  - **Current Value:** `10`
  - **Chosen Direction (Option 1):** Increase `reward_groschen` to 15+ so Henry is compensated.

### Singing for Supper (`50e1ad8485c0`) — *Singing for Supper* (`retrieve`, Experimental)

- **`50e1ad8485c0::npc_quest_lines.reward_groschen::e253198f`** [BLOCKER / `reward_world`] on `npc_quest_lines.reward_groschen`
  - **Problem:** Henry must pay 20 groschen out of pocket on the `pay` branch to get the book, but the quest reward is 0 groschen (`gratitude`). William's card states he would 'gladly pay twenty groschen', yet he never gives Henry the funds upfront or reimburses him, breaking mechanical plausibility.
  - **Chosen Direction (Option 1):** Increase `reward_groschen` to 20 or more so Henry is reimbursed upon hand-in.

### Plump as a Friar (`497123931ded`) — *Sweepings and Strays* (`seek`, Enabled)

- **`497123931ded::npc_quest_lines.npc_knowledge::d9de8982`** [MINOR / `epistemic`] on `npc_quest_lines.npc_knowledge`
  - **Problem:** The clue topics `the_cat_fed` and `the_cat_yards` in `npc_knowledge` are UNGATED. If the engine's `clue_quest` flag does not implicitly hard-gate them, players could ask Christine and Lene about feeding the cat before the quest begins, leaking the cat's location early.
  - **Chosen Direction (Option 1):** Move the clue dialogue from `npc_knowledge` into explicit `npc_quest_lines` dialogue nodes gated by the quest's started state.

## 2. Dismissed / Intentional As-Is (`2`)

- **Digging in the Dark** (`8128f3728506`, `npc_quest_lines.npc_routine`): Quest giver Kunz Klein spends the day in his bakery, which is marked as a private trespass zone, making it difficult for the player to reach him legally.
- **Digging in the Dark** (`8128f3728506`, `npc_quest_lines.routine_day`): Quest giver spends daytime inside a private/trespass zone (`giver kkut_man_15 spends the day where Henry would trespass (11 private, 12 private, 14 private, noon next day private)`), hiding their quest marker.

## 3. Deferred for Later (`1`)

- **Digging in the Dark** (`8128f3728506`, `npc_quest_lines.confront_yes`): The economic logic of the smuggling is backwards and contradicts Kuttenberg mining history. Miners smuggle unassayed silver out of the mine to a trader, they do not haul minted coins from cabbage crates into a tunnel.

