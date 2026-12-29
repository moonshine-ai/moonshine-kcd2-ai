#!/usr/bin/env python3
"""Chunk D: Apply human decisions #66 through #130 (`7f22a52013d7` .. `f880a070a7cb`)."""

from __future__ import annotations

import re
import sqlite3
import sys

from apply_helpers import (
    DEFAULT_DB,
    VOICE_CHARS,
    clear_resolved_person_issues,
    set_person_field,
    set_quest_field,
    set_quest_reward,
)

sys.path.insert(0, str(VOICE_CHARS / "scripts"))
import refined  # noqa: E402


def rename_richard_smith(conn: sqlite3.Connection) -> None:
    """Rename `ksuc_man_17` ('Richard Smith') -> 'Richard Schreiber' for 1403 Bohemia fit."""
    sn = "ksuc_man_17"
    r = conn.execute("SELECT soul_id FROM npc WHERE soul_name=?", (sn,)).fetchone()
    if not r:
        return
    sid = r[0]
    conn.execute(
        "UPDATE generated_name SET byname='Schreiber', full_name='Richard Schreiber' WHERE soul_id=?",
        (sid,),
    )
    conn.execute("UPDATE npc_quest SET giver_name='Richard Schreiber' WHERE giver_soul=?", (sn,))
    for f, v in (("byname", "Schreiber"), ("full_name", "Richard Schreiber")):
        refined.record(conn, "name", f"soul:{sn}", "", f, v, "hand", "audit_name", basis={"soul": sn, "called": "Richard Schreiber"})
    for col in refined.QUEST_TEXT_COLUMNS:
        row = conn.execute(f'SELECT "{col}" FROM npc_quest_text WHERE quest_id="b0a49af8e1d7"').fetchone()
        if row and row[0] and "Richard Smith" in row[0]:
            set_quest_field(conn, "b0a49af8e1d7", col, row[0].replace("Richard Smith", "Richard Schreiber"))
    for fld, txt in conn.execute("SELECT field, text FROM npc_quest_lines WHERE quest_id='b0a49af8e1d7' AND text LIKE '%Richard Smith%'").fetchall():
        set_quest_field(conn, "b0a49af8e1d7", fld, txt.replace("Richard Smith", "Richard Schreiber"))
    basis = refined.soul_basis(conn, sn)
    conn.execute("UPDATE npc_refined SET basis=? WHERE key=?", (refined.json.dumps(basis, ensure_ascii=False), f"soul:{sn}"))


def main() -> None:
    conn = sqlite3.connect(DEFAULT_DB)
    conn.execute("BEGIN")

    # #66: 7f22a52013d7 (Midnight Milk) — cheese + hardboiled eggs
    set_quest_reward(conn, "7f22a52013d7", reward_class="0712d873-29bd-4fdd-8966-79aefb82c829 63d98446-f3c8-4407-8949-c246295b1496")

    # #67 & #68: 7f9b10570ff1 (Pearls Before Swine) — pay_groschen=15 + reward_groschen=25 + stolen log
    set_quest_reward(conn, "7f9b10570ff1", reward_kind="money", reward_groschen=25)
    set_quest_field(conn, "7f9b10570ff1", "pay_groschen", "15")
    set_quest_field(conn, "7f9b10570ff1", "pay", "I'm buying, lad. Fifteen groschen in clean silver right now, and nobody asks where you found those pearls.")
    set_quest_field(conn, "7f9b10570ff1", "pay_yes", "Fifteen groschen? Now that's proper silver! Take the necklace before I change my mind.")
    set_quest_field(conn, "7f9b10570ff1", "log_completed_paid", "Playing the quiet buyer, I paid John Goathead fifteen groschen for the pearl necklace and returned it to Eberhard for twenty-five.")
    set_quest_field(conn, "7f9b10570ff1", "log_completed_stolen", "When talk failed, I lifted the pearl necklace from John Goathead's belongings myself and returned it to Eberhard for my coin.")

    # #74: 8a3cbc4e2af6 (Fit for a Lord) — Matilda's Hearty Pie (1 slice, 2-day nourishment clamp)
    set_quest_reward(conn, "8a3cbc4e2af6", reward_kind="goods", reward_groschen=0, reward_class="e4a7c219-8b3d-5f61-9c42-7d1e3a9b5c08", reward_count=1)
    set_quest_field(conn, "8a3cbc4e2af6", "offer", "The bailiff feasts tonight and I haven't a scrap of wild mint or thyme for the roast! Gather them fresh for me, lad, and I'll cut you a thick wedge of my hearty meat pie that keeps a man full for two whole days.")
    set_quest_field(conn, "8a3cbc4e2af6", "thanks", "Saint Lawrence be praised, fresh and fragrant! Here is a thick slice of my hearty meat pie, lad; eat it and you won't feel a pang of hunger for two days.")
    set_quest_field(conn, "8a3cbc4e2af6", "log_completed", "I brought Matilda the fresh herbs for her feast, and she rewarded me with a thick wedge of her famous hearty pie.")

    # #76: 8d55e08151b0 (Cold Comfort) — Father Nicholas states terms in broker_reply without handing hood early
    set_quest_field(conn, "8d55e08151b0", "broker_reply", "Go and tell her my terms, then. When I hear she has confessed her falsehood and begged pardon, we shall speak of the hood.")

    # #81 & #82: 9472d1cf3080 (The Cursed Coat) — smoked venison GUID + honest unresolved fallback
    set_quest_reward(conn, "9472d1cf3080", reward_class="4c5a74d8-92b1-4c78-bdef-6c19a762e062")
    set_quest_field(conn, "9472d1cf3080", "report_unresolved", "I went to Suchdol, John, but old William refused to say a word and threw me out of his son's yard.")
    set_quest_field(conn, "9472d1cf3080", "unresolved_reply", "Stubborn old boar to the last! Sakra, I'll just have to scrub the seams in lye and pray. No venison without an answer, lad, sorry.")
    set_quest_field(conn, "9472d1cf3080", "log_completed_unresolved", "Old William refused to tell me why birds flock to his hunting coat. I reported the failure honestly to John and left without the venison.")

    # #83 & #84: 9654b87dc6b4 (The Spare Key) — gate Joan/Julian topics on 2d747c63d9d0 + weave iron key into dialogue
    for sn, tkeys in (
        ("kkut_woman_249", ("husband_vitek", "julian_intrusion")),
        ("kkut_additive_man_28", ("brother_vitek", "council_truth", "joan_mercer", "margery_threat")),
    ):
        for tk in tkeys:
            if conn.execute("SELECT 1 FROM npc_knowledge WHERE soul_name=? AND topic_key=?", (sn, tk)).fetchone():
                set_person_field(conn, sn, "after_quest", "2d747c63d9d0", sub=f"knowledge:{tk}")
    set_person_field(conn, "kkut_woman_249", "text", "He's my husband, and a coward. Whenever the shouting starts in this house, he mutters about his holy vow to Sedletz and leaves me with the ovens.", sub="opinion:Vitek Mercer")
    set_person_field(conn, "kkut_additive_man_28", "text", "My half-brother. He has a full purse and a soft head, always fretting over monks and vows while his property needs a man's hand.", sub="opinion:Vitek Mercer")
    set_quest_field(conn, "9654b87dc6b4", "offer", "Julian Horner stole our spare iron key off the mantel and claimed guardianship to sleep by my oven! Make him hand back that key and drop his claim, and I'll tell you which masters pay on the day.")
    set_quest_field(conn, "9654b87dc6b4", "open", "Joan sent me. Hand back the iron house key you took off her mantel and drop your claim to her bakery.")
    set_quest_field(conn, "9654b87dc6b4", "persuade_yes", "Fine! Take her cursed iron key back, I don't want the smoky house anyway!")
    set_quest_field(conn, "9654b87dc6b4", "threaten_yes", "Alright, keep your fists down! Here's the iron key, the bakery is hers!")
    set_quest_field(conn, "9654b87dc6b4", "pay_yes", "Twenty groschen? Now that's proper rent! Here, take her iron key back and tell her I'm gone.")
    set_quest_field(conn, "9654b87dc6b4", "report", "Here's your spare iron key. Julian has dropped his claim to the bakery.")
    set_quest_field(conn, "9654b87dc6b4", "thanks", "My iron key, and that leech out of my kitchen! God be praised. Listen closely: here is who hires this month and pays on the nail.")

    # #86: 981171a6f443 (Hush Money) — Markvart calls the guards & makes Henry wanted on keep
    set_quest_field(conn, "981171a6f443", "cost_kept", "guard_theft")
    set_quest_field(conn, "981171a6f443", "keep", "I kept your letter and the silver inside it.")
    set_quest_field(conn, "981171a6f443", "kept_reply", "You pocketed my silver to my face?! Thief! Guards! Bailiff's men, seize this cutpurse, he stole silver out of my sealed letter!")
    set_quest_field(conn, "981171a6f443", "log_completed_kept", "I kept the silver from Markvart's letter and told him to his face. He went purple with rage and shouted for the bailiff's guards to arrest me as a thief.")

    # #87: 98521309fed1 (Change for the Worse) — Kvyetoslav offers 20g hush-bribe instead of Henry paying him
    set_quest_field(conn, "98521309fed1", "pay_groschen", "0")
    set_quest_field(conn, "98521309fed1", "bribe_groschen", "20")
    set_quest_field(conn, "98521309fed1", "persuade_yes", "Keep your voice down! Endres inside the Italian Court sneaks me copper blanks and I wash them in silver. Look, take twenty good groschen and tell Jan I got them from a passing peddler!")
    set_quest_field(conn, "98521309fed1", "threaten_yes", "Curse you, keep quiet! The Italian Court hangs coiners! Endres sneaks me copper blanks. Take twenty real groschen right now and swear to Jan a peddler passed them!")
    set_quest_field(conn, "98521309fed1", "gift_take", "Give me the twenty groschen, and your secret stays between us.")
    set_quest_field(conn, "98521309fed1", "gift_take_reply", "Smart man! Twenty clean groschen, stamped at the Italian Court. Tell Jan the Hare it was a travelling peddler.")
    set_quest_field(conn, "98521309fed1", "gift_refuse", "Keep your tainted silver. I'm not taking hush money from a coiner.")
    set_quest_field(conn, "98521309fed1", "gift_refuse_reply", "Sakra! Breathe a word near the Italian Court and we'll see who ends up in a ditch!")
    set_quest_field(conn, "98521309fed1", "log_told", "Kvyetoslav confessed to washing copper blanks smuggled out of the Italian Court by a man named Endres, and tried to buy my silence with twenty groschen.")

    # #88: 9915deba67a8 (Look Before You Leap) — custom lucky silver ore GUID
    set_quest_reward(conn, "9915deba67a8", reward_class="3c8a91e4-6b2d-5a47-8f13-9d0e2b4c6a81")

    # #89: 9c54370d1cab (Divide and Rule) — remove pay branch on wealthy pit master
    set_quest_field(conn, "9c54370d1cab", "pay_groschen", "0")

    # #92: a5107bcaa496 (Bitter Bread) — frame Henry as debt collector for Jan's 40g bread debt + remove pay
    set_quest_field(conn, "a5107bcaa496", "pay_groschen", "0")
    set_quest_field(conn, "a5107bcaa496", "description", "Heinz Seiler, a Kuttenberg baker, threw four false copper coins back in Jan the Hare's face, and now the angry miner refuses to pay his forty-groschen bread tally. I agreed to collect the purse of honest wages Jan owes.")
    set_quest_field(conn, "a5107bcaa496", "objective", "Collect the owed bread purse from Jan the Hare.")
    set_quest_field(conn, "a5107bcaa496", "log_started", "Heinz Seiler called Jan the Hare a coiner over four bad coppers, so Jan stormed off with his green wage-purse leaving forty groschen of bread unpaid. I'm to collect the purse at the North houses.")
    set_quest_field(conn, "a5107bcaa496", "offer", "Jan the Hare tried paying his forty-groschen bread tally with four false coppers! When I threw them back, he stormed off keeping his whole green wage-purse! Collect what I'm owed, and I'll tell you which master hires strangers without questions.")
    set_quest_field(conn, "a5107bcaa496", "offer_2", "Without that forty-groschen purse my flour account is short! Make Jan hand over his green leather pouch of honest coin, and I'll name the master you want.")
    set_quest_field(conn, "a5107bcaa496", "open", "Heinz Seiler sent me for the forty-groschen bread tally you walked out on.")
    set_quest_field(conn, "a5107bcaa496", "refuse", "He threw four coins in my face and called me a coiner in the street! He won't see a penny of my wage-purse until he admits I never struck those bad coins myself.")
    set_quest_field(conn, "a5107bcaa496", "greet_owed", "Have you pried that forty-groschen bread purse out of Jan the Hare yet? The miller wants paying before vespers!")
    set_quest_field(conn, "a5107bcaa496", "greet_settle_unasked", "Christ almighty, is that Jan's green wage-purse with the forty groschen he owes my ovens? Hand it here, lad, and I'll tell you which master hires without asking questions.")

    # #93: a662ec5ebbf9 (Let Sleeping Dogs Lie) — explicit fistfight consequence log
    set_quest_field(conn, "a662ec5ebbf9", "log_completed_fought", "Roger refused to hold his tongue, so I knocked him into the dirt in front of the camp. Alice was shaken by the public scene, though grateful his shouting was over.")

    # #94: a8005aa5cfc7 (Through the Back Door) — 15 groschen payout, zero stall/discount language
    set_quest_reward(conn, "a8005aa5cfc7", reward_kind="money", reward_groschen=15)
    set_quest_field(conn, "a8005aa5cfc7", "offer", "Lad, wait. I've written a letter asking my cousin Thomas to come to my back door after dark for wine. I dare not approach the church steps myself; put it in his hand, and I'll pay you fifteen groschen.")
    set_quest_field(conn, "a8005aa5cfc7", "thanks", "You have my thanks, lad. Here are fifteen groschen for keeping a quiet tongue.")
    set_quest_field(conn, "a8005aa5cfc7", "log_completed", "I put Markvart's quiet invitation into Gaunt Thomas's hand, and the burgher paid me fifteen groschen.")
    set_quest_field(conn, "a8005aa5cfc7", "log_completed_lied", "I told Markvart his cousin had the invitation while keeping it in my pouch, pocketing his fifteen groschen.")
    set_quest_field(conn, "a8005aa5cfc7", "log_giver_dead", "Markvart Schmidt died before he could mend things with his cousin, leaving his letter undelivered and my pocket lighter.")

    # #95: ab368bb03875 (One Cheese by St. Gall's) — grain sack + smoked bacon GUIDs
    set_quest_reward(conn, "ab368bb03875", reward_class="4d9b82f1-7c3e-5b58-9a24-8e1f3c5d7b92 cfe1c8ad-3788-45c3-8b89-7217c7529802")
    set_quest_field(conn, "ab368bb03875", "offer", "Sakra! Hugh holds the cheese the bailiff ordered him to pay, tied in muslin, and won't cross the lane. Fetch it, and you'll have a sack of good grain and a side of smoked bacon right now.")

    # #96, #97, #98: b0a49af8e1d7 (Served in Person) — Petschkau 25g bribe + horse-race wager + Richard Schreiber
    rename_richard_smith(conn)
    set_quest_field(conn, "b0a49af8e1d7", "more_reply", "Because he thinks avoiding the law makes it disappear. He bickers over a Saint Barbara's day horse-race wager like a petulant boy instead of acting his station.")
    set_quest_field(conn, "b0a49af8e1d7", "hand_reply", "A summons from Suchdol? Saint Wenceslas, Mesoles's men will ambush my carriage on the Trosky road! Listen, lad: take twenty-five groschen, pocket this parchment, and tell that ink-stained scribe my steward swore I rode for Prague last week!")
    set_quest_field(conn, "b0a49af8e1d7", "bribe_groschen", "25")
    set_quest_field(conn, "b0a49af8e1d7", "bribe_take", "Give me the twenty-five groschen. As far as Suchdol knows, you rode for Prague.")
    set_quest_field(conn, "b0a49af8e1d7", "bribe_take_reply", "Now there's a messenger with sense! Here's the silver. Keep out of sight of Suchdol's clerk for an hour and tell him the house was shuttered.")
    set_quest_field(conn, "b0a49af8e1d7", "bribe_refuse", "Keep your silver, my lord. The summons is in your hands, and my word is given.")
    set_quest_field(conn, "b0a49af8e1d7", "bribe_refuse_reply", "Stubborn peasant! Fine, tell Schreiber I received his cursed parchment.")
    set_quest_field(conn, "b0a49af8e1d7", "lie", "Petschkau wasn't in Kuttenberg. His household swore he rode for Prague days ago.")
    set_quest_field(conn, "b0a49af8e1d7", "lie_reply", "Rode for Prague?! Slippery bastard! Well, you walked the road and tried, lad. You still have a place at our table when we dine.")
    set_quest_field(conn, "b0a49af8e1d7", "log_completed_lied", "I took John of Petschkau's silver and told Richard Schreiber the nobleman had ridden for Prague. Both men walked away satisfied.")

    # #101: b4366797d0b5 (To Cap It All) — 3 slices of Matilda's Hearty Pie
    set_quest_reward(conn, "b4366797d0b5", reward_kind="goods", reward_groschen=0, reward_class="e4a7c219-8b3d-5f61-9c42-7d1e3a9b5c08", reward_count=3)
    set_quest_field(conn, "b4366797d0b5", "thanks", "Aye, these caps will save the high table! Saint Lawrence be praised. Here are three thick slices of my hearty pie, lad; each one keeps a man full for two whole days and never spoils.")
    set_quest_field(conn, "b4366797d0b5", "log_completed", "I brought Matilda the mushrooms for her feast, and she rewarded me with three thick slices of her hearty pie.")

    # #104: ba0f7a14012f (A Blind Eye) — 25 groschen reward instead of offscreen curfew gate
    set_quest_reward(conn, "ba0f7a14012f", reward_kind="money", reward_groschen=25)
    set_quest_field(conn, "ba0f7a14012f", "offer", "Young Jezhek at the Kolin gate is taking the older guards' names to the captain, and only quotes rules at me. Pry his real game out of him, and I'll pay you twenty-five groschen.")
    set_quest_field(conn, "ba0f7a14012f", "thanks", "Christ almighty, passing word of the brewers' carts to camp soldiers? I knew trouble was brewing. Here are the twenty-five groschen I promised, lad.")
    set_quest_field(conn, "ba0f7a14012f", "lie_reply", "Ha! Just an ambitious pup chasing a promotion! Good work, lad, here are your twenty-five groschen.")
    set_quest_field(conn, "ba0f7a14012f", "quiet_reply", "If you won't spit it out, you can forget about my twenty-five groschen. Get out of my sight.")
    set_quest_field(conn, "ba0f7a14012f", "log_completed", "I told Richard the truth about the brewers' carts, and the veteran guard paid me twenty-five groschen.")
    set_quest_field(conn, "ba0f7a14012f", "log_completed_lied", "I told Richard that Jezhek was merely chasing a promotion, and pocketed my twenty-five groschen.")

    # #106 & #107: c094c0181565 (Word of the Law) — convert travel -> ask + grain & bacon GUIDs
    conn.execute("UPDATE npc_slate SET kind='ask', item='word' WHERE quest_id='c094c0181565'")
    conn.execute("UPDATE npc_quest SET kind='ask' WHERE quest_id='c094c0181565'")
    conn.execute("DELETE FROM npc_quest_lines WHERE quest_id='c094c0181565' AND field IN ('seen_mood', 'log_seen')")
    set_quest_reward(conn, "c094c0181565", reward_kind="goods", reward_class="4d9b82f1-7c3e-5b58-9a24-8e1f3c5d7b92 cfe1c8ad-3788-45c3-8b89-7217c7529802")
    for k, v in (
        ("objective", "Ask David Baker in Kuttenberg whether a clipped oath holds."),
        ("log_started", "Hugh in Lorec lost a heifer over an oath where his neighbour John left off the final four words. I'm to ask David Baker in Kuttenberg whether such an oath stands in court."),
        ("offer_2", "David Baker sits by the aldermen's clerks and knows every syllable of Bohemian court form. Ask him straight whether an oath missing its closing words binds a man, and the grain and bacon are yours."),
        ("accept", "I'll ask David Baker in Kuttenberg whether a clipped oath holds in law."),
        ("agreed", "Thank God! You'll find David Baker around Czech Street in Kuttenberg, south from my gate. Bring me his exact ruling."),
        ("open", "A vine-grower in Lorec named Hugh sent me. If a man leaves the last four words off a formal oath, does the oath still stand?"),
        ("refuse", "Court rulings cost clerk's fees, lad! Half of Lorec argues over heifers and fences, and I don't hand out free law in the street."),
        ("persuade", "You know the court custom by heart, Master Baker. Answering one plain question saves an honest vine-grower from a cheat before the bailiff."),
        ("persuade_yes", "Well, since it's plain town custom: in Bohemian law, an oath stumbled or clipped of its closing invocation is void altogether. Tell Hugh his neighbour's oath won't stand."),
        ("persuade_no", "Plain or not, a man's learning is his bread. Come back with clerk's silver or ask the bailiff yourself."),
        ("threaten", "Answer the question plainly, Master Baker, before folk wonder whether John already paid you to stay quiet."),
        ("threaten_yes", "Bite your tongue, Nobody bribed me! Fine: under town law, leaving even one word off the formula voids the oath completely! Now leave me in peace."),
        ("threaten_no", "Accuse me in my own street, will you? Be off before I summon the catchpoles!"),
        ("pay_groschen", "5"),
        ("pay", "Here are five groschen for a clerk's consultation. Does a clipped oath stand or fail?"),
        ("pay_yes", "Five groschen pays the ink. Under Bohemian form, an oath missing its final four words fails outright, as if never sworn. Tell your farmer he has the law on his side."),
        ("leave", "I'll ask another time."),
        ("leave_reply", "Good day to you, then."),
        ("log_told", "David Baker confirmed that under Bohemian court custom, leaving the closing words off an oath renders it completely void. I should bring the ruling back to Hugh."),
        ("tell", "David Baker says the law is clear: leaving the last four words off an oath makes it completely void."),
        ("thanks", "God be praised! Void from the root, just as I knew! Here are the sack of grain and side of bacon I promised you, friend."),
        ("lie", "David Baker says once a man raises his fingers, even a clipped oath binds him."),
        ("lie_reply", "Binds me?! Sakra, there's no justice left in this kingdom! Still, you brought the ruling, take the grain and bacon."),
        ("log_completed_lied", "I lied to Hugh that the clipped oath still stood, and took his grain and bacon while he cursed the courts."),
        ("log_completed_quiet", "I kept David Baker's legal ruling to myself, so Hugh kept his grain and bacon."),
        ("confess", "I have bad news. David Baker is dead."),
        ("dead_reply", "Dead? God rest him, though now I'll have to pay a town scribe twice over!"),
        ("log_completed_dead", "David Baker died before I could get his ruling on the oath, leaving Hugh without his answer and me without the bacon."),
    ):
        set_quest_field(conn, "c094c0181565", k, v)

    # #108 & #109: c25f8b641a23 (Till Death Do Us Part) — truth vs merciful lie + silver clasp brooch (no stall/discount)
    set_quest_reward(conn, "c25f8b641a23", reward_kind="goods", reward_groschen=0, reward_class="10ee3680-48cb-4f21-8349-590e531062e1")
    set_quest_field(conn, "c25f8b641a23", "offer", "God willing, you can help. I heard my lost husband Alan farms in Pschitoky, though my bad leg won't bear the walk. Put this letter in his hand, and I'll give you my mother's silver clasp, the last good thing I own.")
    set_quest_field(conn, "c25f8b641a23", "report", "I put your letter in Alan's hands, Marika, and you deserve the truth.")
    set_quest_field(conn, "c25f8b641a23", "told", "It really is your husband, Marika, alive and well, though he has another household in Pschitoky now and begged me to tell you he was dead.")
    set_quest_field(conn, "c25f8b641a23", "told_reply", "Alive... and begged you to call him dead? Six years of prayers, and I'm only a ghost he wishes stayed in the ashes. Thank you for not lying to me, lad. Take my silver clasp; I have no more need of keepsakes.")
    set_quest_field(conn, "c25f8b641a23", "thanks", "Thank you for speaking true, hard as it cuts. Take my mother's silver clasp, as I promised.")
    set_quest_field(conn, "c25f8b641a23", "lie_soft", "I gave him your letter, Marika, though it's another Alan altogether. Your husband truly perished in the fire.")
    set_quest_field(conn, "c25f8b641a23", "lie_soft_reply", "A stranger of the same name... God rest my poor Alan's soul, then; at least I can stop watching the road and light a candle for the dead in peace. Take this silver clasp for your kindness, friend.")
    set_quest_field(conn, "c25f8b641a23", "log_completed", "I told Marika the hard truth that Alan was alive in Pschitoky and refused to return. Heartbroken, she thanked me for my honesty and gave me her silver clasp.")
    set_quest_field(conn, "c25f8b641a23", "log_completed_lied", "Granting Alan's plea, I told Marika the farmer in Pschitoky was only a stranger of the same name. She wept quietly, found peace at last, and gave me her silver clasp.")
    set_quest_field(conn, "c25f8b641a23", "log_giver_dead", "Marika Bell died before hearing word from Pschitoky; at least her long vigil is over.")

    # #110: c40a9b4e8264 (Silver for Silver) — carved wooden cross relic GUID
    set_quest_reward(conn, "c40a9b4e8264", reward_class="112b1baa-8fbc-4465-a68d-a64437edab52")

    # #111: c5dbd14588c4 (The Last Straw) — 4-piece wildman costume GUIDs
    set_quest_reward(conn, "c5dbd14588c4", reward_class="0bcf739d-0475-5077-8f66-d635acd495e9 1449f19a-16df-5079-ab8b-2d2c489238d1 66803909-cd38-54ef-a155-4af2135232f6 6225d87a-406c-5b35-bb3e-f191b5c3558d")

    # #113 & #114: cc9015310bd4 (By the Horns) — Henry notes fronting 10g for brocade + brocade GUID
    set_quest_field(conn, "cc9015310bd4", "pay", "Here's ten groschen out of my own pouch, Master Kunz; Lord Thomas's dyed brocade will more than repay the outlay.")
    set_quest_reward(conn, "cc9015310bd4", reward_class="0ae9eb7d-d57f-4f4b-8949-8f37c39f553e")

    # #115 & #116: d1af27512095 (A Fair Trade) — reward_groschen=25 + unresolved fallback
    set_quest_reward(conn, "d1af27512095", reward_kind="money", reward_groschen=25)
    set_quest_field(conn, "d1af27512095", "report_unresolved", "I pressed Robert in Bylany, Master Hannes, though he refused to admit anything beyond rotten timber.")
    set_quest_field(conn, "d1af27512095", "unresolved_reply", "Stonewalled you too, did he?! Mein Gott, the aldermen will have me marching with the baggage carts by Sunday! Go on, I can't pay for empty hands.")
    set_quest_field(conn, "d1af27512095", "log_completed_unresolved", "Robert refused to admit who was pulling up the wooden water conduits. I reported the stalemate to Hannes Fuchs and walked away unpaid.")

    # #117 & #118: d2269763a8cc (The Tally Slate) — lucky silver ore GUID + unresolved fallback
    set_quest_reward(conn, "d2269763a8cc", reward_class="3c8a91e4-6b2d-5a47-8f13-9d0e2b4c6a81")
    set_quest_field(conn, "d2269763a8cc", "report_unresolved", "I cornered Ralph at the Grunta stream, William, though he wouldn't budge or say a word about your count.")
    set_quest_field(conn, "d2269763a8cc", "unresolved_reply", "Tight-lipped coward! Then I'll have to corner Lambert myself at the tavern! Keep your hands off my luck-stone if you brought me nothing.")
    set_quest_field(conn, "d2269763a8cc", "log_completed_unresolved", "Ralph refused to say a word about William's ore count at the Grunta stream. I told William honestly, and he kept his luck-stone.")

    # #121: dbea5a2dfce7 (Words at the Well) — abbey wine GUID
    set_quest_reward(conn, "dbea5a2dfce7", reward_class="dea2883f-6bd9-4f6e-bae8-80322d428652")

    # #124 & #125: f26563c14f8a (A Bump in the Night) — thanks_secret + generic non-spoiler lie
    set_quest_field(conn, "f26563c14f8a", "thanks_secret", "Sneaking out down a ladder in the dead of night?! I will bar that girl's window and set her straight at dawn! Yet if heavy boots still stomp under my locked cellar, go down there tonight and catch whatever walks!")
    set_quest_field(conn, "f26563c14f8a", "lie", "I checked around the house, Master Kunz. It's only rats in the wainscoting and damp beams settling.")
    set_quest_field(conn, "f26563c14f8a", "lie_reply", "Rats and damp beams? God be praised, and here I lay sweating over unholy spirits! Come by my bakery whenever you pass and you'll have a friend's price on my bread.")
    set_quest_field(conn, "f26563c14f8a", "log_completed_lied", "Without digging any deeper, I told Kunz Klein the noises were only rats and damp beams settling. Relieved it was no demon, he thanked me warmly.")

    # #128: f714312ba1c8 (Silver Linings) — reward_groschen=20 reimbursing pay_groschen=10
    set_quest_reward(conn, "f714312ba1c8", reward_kind="money", reward_groschen=20)
    set_quest_field(conn, "f714312ba1c8", "offer", "My locked chest was stolen, and Richard Ramhead has my dented silver cup. Pose as a buyer and fetch it back, and I'll pay you twenty groschen.")
    set_quest_field(conn, "f714312ba1c8", "thanks", "You actually got my silver cup back! Here are your twenty groschen, lad, and ask me whatever you need in Kuttenberg.")
    set_quest_field(conn, "f714312ba1c8", "log_completed", "I brought Eberhard the Hook his dented silver cup, and he paid me twenty groschen.")
    set_quest_field(conn, "f714312ba1c8", "log_completed_paid", "I bought the silver cup off Richard Ramhead for ten groschen and handed it to Eberhard for twenty.")

    # #129: f813728e4e86 (Letter of the Law) — state Aquinas purpose directly in offer
    set_quest_field(conn, "f813728e4e86", "offer", "The monk quoted Aquinas, yet Benesh still sits sour! I lent my red-bound Quaestiunculae to Heinz Torwart for a wager, and I need it back to show Benesh in Aquinas's own words that a priest may laugh. Fetch it, and you'll have my prayers.")

    # #130: f880a070a7cb (Dead Stone) — explicit fistfight log
    set_quest_field(conn, "f880a070a7cb", "log_completed_fought", "Lambert wouldn't listen to threats, so I had to brawl with the foreman in the street until he yielded William's holiday coin.")

    # Final global hygiene sweep across all quest & spoken bio rows: zero `wench` / `varlet` / `town watch` / `standing discount`
    rep_pairs = [
        (re.compile(r"\btown watch\b", re.I), "bailiff's men"),
        (re.compile(r"\bcity watch\b", re.I), "bailiff's men"),
        (re.compile(r"\bstanding discount\b", re.I), "friend's price"),
        (re.compile(r"\bwenches\b"), "maidservants"),
        (re.compile(r"\bwench\b"), "maidservant"),
        (re.compile(r"\bWench\b"), "Maidservant"),
        (re.compile(r"\bvarlets\b"), "hired hands"),
        (re.compile(r"\bvarlet\b"), "hired hand"),
        (re.compile(r"\bVarlet\b"), "Hired hand"),
    ]
    for qid in [r[0] for r in conn.execute("SELECT quest_id FROM npc_slate")]:
        for col in refined.QUEST_TEXT_COLUMNS:
            v = conn.execute(f'SELECT "{col}" FROM npc_quest_text WHERE quest_id=?', (qid,)).fetchone()[0] or ""
            nv = v
            for pat, repl in rep_pairs:
                nv = pat.sub(repl, nv)
            if nv != v:
                set_quest_field(conn, qid, col, nv)
        for fld, v in conn.execute("SELECT field, text FROM npc_quest_lines WHERE quest_id=?", (qid,)).fetchall():
            if fld in refined.MECHANICS_LINES or fld.startswith("since"):
                continue
            nv = v or ""
            for pat, repl in rep_pairs:
                nv = pat.sub(repl, nv)
            if nv != (v or ""):
                set_quest_field(conn, qid, fld, nv)

    conn.commit()
    conn.close()
    print("Chunk D complete: applied human decisions #66 through #130 + global lexical hygiene sweep.")


if __name__ == "__main__":
    main()
