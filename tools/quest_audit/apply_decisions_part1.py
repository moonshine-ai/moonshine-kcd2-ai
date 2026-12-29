#!/usr/bin/env python3
"""Chunk C: Apply human decisions #1 through #65 (`008e00408a64` .. `7d3d74779aa2`)."""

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


def rename_denis_to_divish(conn: sqlite3.Connection) -> None:
    """Decision #7: Rename `kkut_additive_man_58` ('Denis the Pole') -> 'Divish the Pole'."""
    sn = "kkut_additive_man_58"
    sid = conn.execute("SELECT soul_id FROM npc WHERE soul_name=?", (sn,)).fetchone()[0]
    conn.execute(
        "UPDATE generated_name SET given='Divish', full_name='Divish the Pole' WHERE soul_id=?",
        (sid,),
    )
    conn.execute("UPDATE npc_quest SET target_name='Divish the Pole' WHERE target_soul=?", (sn,))
    for f, v in (("given", "Divish"), ("full_name", "Divish the Pole")):
        refined.record(conn, "name", f"soul:{sn}", "", f, v, "hand", "decision_7", basis={"soul": sn, "called": "Divish the Pole"})

    def rep(txt: str) -> str:
        t = txt.replace("Denis the Pole", "Divish the Pole")
        return re.sub(r"\bDenis\b", "Divish", t)

    for qid in ("06d4f43b3574", "4a1d0558ccd6", "7f9b10570ff1", "f714312ba1c8"):
        for col in refined.QUEST_TEXT_COLUMNS:
            r = conn.execute(f'SELECT "{col}" FROM npc_quest_text WHERE quest_id=?', (qid,)).fetchone()
            if r and r[0] and "Denis" in r[0]:
                set_quest_field(conn, qid, col, rep(r[0]), note="decision_7")
        for fld, txt in conn.execute("SELECT field, text FROM npc_quest_lines WHERE quest_id=? AND text LIKE '%Denis%'", (qid,)).fetchall():
            set_quest_field(conn, qid, fld, rep(txt), note="decision_7")

    for member_sn, in conn.execute(
        "SELECT soul_name FROM npc_circle_member WHERE circle_id IN (SELECT circle_id FROM npc_circle_member WHERE soul_name=?)",
        (sn,),
    ).fetchall():
        for col, rcol in (("card", "card"), ("self_account", "self_account"), ("long_bio", "bio")):
            r = conn.execute(f"SELECT {col} FROM npc_person WHERE soul_name=?", (member_sn,)).fetchone()
            if r and r[0] and "Denis" in r[0]:
                set_person_field(conn, member_sn, rcol, rep(r[0]), note="decision_7")
        for about, txt in conn.execute("SELECT about, text FROM npc_opinion WHERE soul_name=? AND (about LIKE '%Denis%' OR text LIKE '%Denis%')", (member_sn,)).fetchall():
            new_about = rep(about)
            new_txt = rep(txt)
            if new_about != about:
                conn.execute("DELETE FROM npc_opinion WHERE soul_name=? AND about=?", (member_sn, about))
                conn.execute("DELETE FROM npc_refined WHERE tbl='person' AND key=? AND sub=?", (f"soul:{member_sn}", f"opinion:{about}"))
            conn.execute("INSERT OR REPLACE INTO npc_opinion (soul_name, about, text) VALUES (?, ?, ?)", (member_sn, new_about, new_txt))
            set_person_field(conn, member_sn, "text", new_txt, sub=f"opinion:{new_about}", note="decision_7")
        for tkey, lbl, txt in conn.execute("SELECT topic_key, label, text FROM npc_knowledge WHERE soul_name=? AND (label LIKE '%Denis%' OR text LIKE '%Denis%')", (member_sn,)).fetchall():
            if "Denis" in (lbl or ""):
                set_person_field(conn, member_sn, "label", rep(lbl), sub=f"knowledge:{tkey}", note="decision_7")
            if "Denis" in (txt or ""):
                set_person_field(conn, member_sn, "text", rep(txt), sub=f"knowledge:{tkey}", note="decision_7")

    # Rebase any refined rows on Divish's own soul key
    basis = refined.soul_basis(conn, sn)
    conn.execute("UPDATE npc_refined SET basis=? WHERE key=?", (refined.json.dumps(basis, ensure_ascii=False), f"soul:{sn}"))


def main() -> None:
    conn = sqlite3.connect(DEFAULT_DB)
    conn.execute("BEGIN")

    # #1 & #2: 008e00408a64 (Mending the Flock) — cryptic letter + silver pilgrim brooch
    set_quest_field(
        conn, "008e00408a64", "letter",
        "To Andrew at the third house.\n\nI write this because I know I am the last man you wish to see at your door. I know the truth of the new beast in your shed, and I know your kin was gravely wronged under my predecessor. I will not compound that sin. What stands under your roof is yours, and neither the parish nor the bailiff will hear a word from my lips. You have carried that burden alone for seven years. Whenever you can find it in your heart, the church door stands open to you.\n\nFather Gregory",
    )
    set_quest_field(conn, "008e00408a64", "log_opened", "I broke the seal on Father Gregory's letter. Without naming names in case a neighbour reads it aloud, he assures Andrew the secret of his new beast is safe and apologises for an old wrong.")
    set_quest_reward(conn, "008e00408a64", reward_class="10ee3680-48cb-4f21-8349-590e531062e1")

    # #3 & #4: 0305400cfec7 (A Bitter Harvest) — reward_groschen=25 + convert ask -> beat
    conn.execute("UPDATE npc_slate SET kind='beat', item='beating' WHERE quest_id='0305400cfec7'")
    conn.execute("UPDATE npc_quest SET kind='beat' WHERE quest_id='0305400cfec7'")
    set_quest_reward(conn, "0305400cfec7", reward_kind="money", reward_groschen=25)
    for k, v in (
        ("report", "He takes the honey for a debt Maurice owed him, and it was William's knife that killed the boy."),
        ("fought", "I had to beat it out of him. He takes the honey for a debt Maurice owed him, and his knife killed the boy."),
        ("fought_reply", "You beat him? Sakra, I hope he can still swing a scythe! Over a petty debt, and the killing was his doing... Here is your silver, I must think on this."),
        ("log_beaten", "William came at me rather than answer, so I knocked him into the grass until he confessed to the debt and Maurice's death."),
        ("log_completed_fought", "After I knocked William down, he admitted taking the honey for a debt and killing Maurice in a scuffle. Joseph paid me and looked grim."),
        ("log_completed_persuaded", "I talked William into confessing about Maurice's debt and the fatal scuffle, and reported the truth to Bailiff Joseph for my silver."),
        ("log_completed_threatened", "A hard warning broke William's silence about Maurice's debt and death. Bailiff Joseph paid me my coin and went quiet."),
        ("log_completed_paid", "I paid William ten groschen to loosen his tongue, then brought his confession back to Bailiff Joseph for a tidy profit."),
    ):
        set_quest_field(conn, "0305400cfec7", k, v)

    # #5 & #6: 05826f880ba8 (Bargain at Easter) — Father Paul at the well + sturdy boots reward
    set_quest_reward(conn, "05826f880ba8", reward_kind="clothing", reward_class="0d098cc5-4eb4-4ed6-84d2-a88d86084f8a")
    set_quest_field(conn, "05826f880ba8", "offer", "I paid Walter twenty groschen on a mare before Father Paul let slip by the well that she was foaled in Horschan! Get my frayed-tie purse back, and you'll have my good leather boots and hot pottage.")
    set_quest_field(conn, "05826f880ba8", "more_reply", "Horschan pastures breed weak-legged nags fit for the knacker's yard! Walter kept quiet, and I'd never have known if Father Paul hadn't blabbed it at the well.")
    set_quest_field(conn, "05826f880ba8", "thanks", "Ah, my purse! Thank God. Here are the sturdy leather boots I promised, and come by the shed tonight for hot pottage by the fire.")
    set_quest_field(conn, "05826f880ba8", "thanks_rough", "You actually pried it loose? Good on you. Take these leather boots as promised, and come by the shed tonight for pottage.")
    set_quest_field(conn, "05826f880ba8", "log_completed", "I brought Nicholas his deposit purse back, and he handed over a sturdy pair of leather boots along with a promise of hot pottage.")
    set_quest_field(conn, "05826f880ba8", "log_completed_paid", "I paid Walter ten groschen to part with the purse, and Nicholas rewarded me with a pair of sturdy leather boots worth more than my outlay.")
    set_quest_field(conn, "05826f880ba8", "log_completed_persuaded", "I talked Walter into returning the deposit purse, and Nicholas handed over a fine pair of leather boots for my trouble.")

    # #7 & #8: 06d4f43b3574 (Thieves Among Thieves) — Divish the Pole + cellar key & 35 groschen
    rename_denis_to_divish(conn)
    set_quest_reward(conn, "06d4f43b3574", reward_kind="key", reward_groschen=35, reward_class="11998443-a033-4f6d-b982-bd6a7f8e676a")
    set_quest_field(conn, "06d4f43b3574", "thanks", "God be praised, Divish is gone! Here is the key to our cellar chest and thirty-five groschen from what I kept back.")
    set_quest_field(conn, "06d4f43b3574", "fought_reply", "You fought him? Sakra, so long as he keeps walking! Take the cellar key and this silver, and leave me in peace.")
    set_quest_field(conn, "06d4f43b3574", "log_completed_paid", "I paid Divish ten groschen to leave Kuttenberg, and Eberhard handed me the cellar key along with thirty-five groschen.")

    # #9: 0d0389c3a063 (Idle Hands) — remove pay branch
    set_quest_field(conn, "0d0389c3a063", "pay_groschen", "0")

    # #11 & #12: 0ef0965edb4e (Charity Begins at Home) — Kolin mistress in offer & persuade
    set_quest_field(conn, "0ef0965edb4e", "offer", "Father Vincent took my heavy leather purse, claiming it was for draught horses, yet he rides to Kolin and comes back smelling of cheap perfume! Get my savings back, and I'll pay you.")
    set_quest_field(conn, "0ef0965edb4e", "persuade", "Constance knows those nags carry you to a woman in Kolin, Father. Return her purse quietly before the archdeacon hears where the parish silver goes.")
    set_quest_field(conn, "0ef0965edb4e", "persuade_yes", "Keep your voice down, for the love of God! Take the wretched purse and hold your tongue about Kolin.")

    # #15-#19: 1ad9b30cd309 (The Landlord of the Dead) — pay_groschen=6 + Joerg third-party alt burial
    set_quest_field(conn, "1ad9b30cd309", "pay_groschen", "6")
    set_quest_field(conn, "1ad9b30cd309", "agreed", "Praise be. Father Sebastian keeps by the church, though Joerg the gravedigger by Saint Barbara's yard knows every corner the priests never check.")
    for k, v in (
        ("alt_soul", "kkut_extras_man_98"),
        ("alt_name", "Joerg"),
        ("alt_groschen", "3"),
        ("alt_open", "Berchta's husband Karl died on Tuesday, and Father Sebastian won't bury him short of twelve groschen."),
        ("alt_open_reply", "Twelve groschen for a prayer! Give me three for my spade-work, lad, and I'll lay Karl under the consecrated wall after vespers where Sebastian never looks."),
        ("alt_pay", "Here's three groschen. Put Karl in consecrated ground tonight, quietly."),
        ("alt_pay_yes", "Done. Have Berchta wrap him clean at dusk, and he'll sleep under good Christian turf before the moon's up."),
        ("alt_leave", "Hold on. Let me try the priest again first."),
        ("alt_leave_reply", "Suit yourself, lad, though the dead don't get any fresher."),
        ("objective_alt", "Or arrange a quiet burial with Joerg the gravedigger."),
        ("log_alt", "I paid Joerg the gravedigger three groschen to lay Karl quietly inside the consecrated churchyard wall after vespers. I should tell Berchta."),
        ("log_completed_alt", "Instead of paying Father Sebastian's full fee, I gave Joerg the gravedigger three groschen to bury Karl quietly inside the churchyard wall. Berchta was grateful and welcomed me to her loft."),
        ("told_alt", "Father Sebastian wouldn't budge, so I paid Joerg the gravedigger to lay Karl inside the consecrated wall tonight."),
        ("told_alt_reply", "Under the consecrated wall, without that greedy priest taking my last coin? God bless you and Joerg both! Our loft and morning bacon are yours whenever it rains."),
    ):
        set_quest_field(conn, "1ad9b30cd309", k, v)

    # #22: 21afed4cdb2c (A Beggar's Heart) — offscreen priestly prayers/blessing instead of empty relic
    set_quest_reward(conn, "21afed4cdb2c", reward_kind="prayer", reward_groschen=0, reward_class="")
    set_quest_field(conn, "21afed4cdb2c", "offer", "Keep your voice down, lad. My clerk Benesh pines for his old love, Bald Ellen, now begging in Bylany. Ask quietly if she would ever return, and you'll have my prayers at the altar and a warm cup whenever you pass.")
    set_quest_field(conn, "21afed4cdb2c", "offer_2", "Just one quiet question to Bald Ellen in Bylany: would she ever return to Kuttenberg. Bring me her honest word, and I'll remember you at mass.")
    set_quest_field(conn, "21afed4cdb2c", "thanks", "Praise be, so there is still hope for the boy's heart! You have my deepest thanks and my prayers at every mass, my son.")
    set_quest_field(conn, "21afed4cdb2c", "lie_reply", "I feared as much. Her heart was broken too deeply. Still, you walked the road for me, and I shall remember you in my prayers.")
    set_quest_field(conn, "21afed4cdb2c", "quiet_reply", "You went all that way to tell me nothing? Keep your silence then, lad, and go without my blessing.")
    set_quest_field(conn, "21afed4cdb2c", "log_completed", "I told Father Dominic the truth about Bald Ellen, and he thanked me warmly with his blessing and prayers.")
    set_quest_field(conn, "21afed4cdb2c", "log_completed_lied", "I told Father Dominic that Ellen refused ever to return to Kuttenberg. He sighed and promised to remember me in his prayers.")
    set_quest_field(conn, "21afed4cdb2c", "log_completed_quiet", "I learned the truth from Ellen but kept it from Father Dominic, walking away without his blessing.")

    # #23 & #24: 264c9b0cae91 (A Gentleman's Word) — pay_groschen=30 + fine hat & gloves
    set_quest_field(conn, "264c9b0cae91", "pay_groschen", "30")
    set_quest_reward(conn, "264c9b0cae91", reward_class="0175e8ac-0777-4ad4-8bf9-dba35921dca8 0531f403-6772-44a6-939d-01a335c0b424")

    # #25: 275bb731e79a (Worn Groschen) — explicit fistfight log
    set_quest_field(conn, "275bb731e79a", "log_completed_fought", "Words failed with Kunz Engel, so I beat some sense into him with my fists until he stopped slandering Chandler's family.")

    # #27: 2d184a8965a4 (A Dog's Dinner) — smoked bacon + 20 groschen matching spoken thanks
    set_quest_reward(conn, "2d184a8965a4", reward_kind="goods", reward_groschen=20, reward_class="cfe1c8ad-3788-45c3-8b89-7217c7529802")
    set_quest_field(conn, "2d184a8965a4", "offer", "Nicholas the huntsman is still out by Rabstejn trapping foxes for the butcher! Make him swear to stop, and I'll pay you twenty groschen and a slab of honest smoked bacon.")
    set_quest_field(conn, "2d184a8965a4", "thanks", "He swore it? God bless you, lad! Here's twenty groschen and a slab of honest smoked bacon, not a hair of fox on it.")

    # #28: 2d747c63d9d0 (Bread and Penance) — Vitek hiding at tavern waiting for Joan's temper to cool
    set_quest_field(conn, "2d747c63d9d0", "description", "Vitek Mercer claims he is preparing for a penance walk to Sedletz, though for now he is hiding at the tavern from his wife Joan's fierce temper while she works the ovens. I agreed to check on her a few times.")
    set_quest_field(conn, "2d747c63d9d0", "log_started", "Vitek Mercer is keeping his head down away from home before setting out for Sedletz, and asked me to check on his wife Joan by the bakery ovens a few times.")
    set_quest_field(conn, "2d747c63d9d0", "offer", "Before I dare set out on my penance walk to Sedletz, I must know my wife Joan hasn't fainted by the ovens or torn the roof down in her fury! Look in on her a few times while I bide here, and I'll stand you a hot meal.")
    set_quest_field(conn, "2d747c63d9d0", "greet_owed", "Have you looked in on Joan at the bakery yet? I dare not set foot on the Sedletz road or cross our threshold till I know how she fares.")
    set_quest_field(conn, "2d747c63d9d0", "thanks", "God be praised she is still on her feet! Now I can finally set out on my vow with a clear conscience. Come eat your fill first, lad.")
    set_quest_field(conn, "2d747c63d9d0", "log_completed", "I brought Vitek word that Joan was still standing firm by the ovens. Relieved enough to finally set out on his vow, he stood me a hot meal as promised.")

    # #29 & #30: 32ae2d3192e8 (Lead into Gold) — abbey wine GUID + honest unresolved fallback
    set_quest_reward(conn, "32ae2d3192e8", reward_class="dea2883f-6bd9-4f6e-bae8-80322d428652")
    set_quest_field(conn, "32ae2d3192e8", "report_unresolved", "I pressed Joseph at the bathhouse, Father, but he stood firm and swore he already melted the chalice down.")
    set_quest_field(conn, "32ae2d3192e8", "unresolved_reply", "Stone-faced to the end, was he? Lord have mercy on my soul if he speaks true. Go with God, lad, though I have nothing to celebrate with.")
    set_quest_field(conn, "32ae2d3192e8", "log_completed_unresolved", "Joseph refused to budge from his claim that he melted the chalice down. I reported the stalemate honestly to Brother Basil and left empty-handed.")

    # #31 & #32: 3888b7f1c905 (A Pattern of Spite) — pay_groschen=30 + ruined saddle-tree & jacket compromise
    set_quest_field(conn, "3888b7f1c905", "pay_groschen", "30")
    set_quest_field(conn, "3888b7f1c905", "pay", "Here are thirty groschen from my own pouch to clear the boy's ruined saddle-tree. Give me the elder's pattern purse and let the lad have his due.")
    set_quest_field(conn, "3888b7f1c905", "pay_yes", "Thirty groschen? Well, if a stranger wants to pay for split beechwood out of his own pocket, I won't refuse good silver. Take the elder's purse and the wages.")
    set_quest_field(conn, "3888b7f1c905", "refuse", "That boy drank at the bench and split two seasoned saddle-trees! Tell Heinz Fair I'll return his pattern purse and give the lad a warm apprentice's jacket with half the coin if the elder admits ruined timber comes off a man's pay.")
    set_quest_field(conn, "3888b7f1c905", "broker", "What if Heinz Fair accepts your terms: half the wages and an apprentice's jacket to account for the ruined saddle-tree?")
    set_quest_field(conn, "3888b7f1c905", "broker_reply", "If the elder admits before the fellowship that spoiled saddle-trees count against wages, he'll have his pattern purse and the boy gets the jacket and fifteen groschen.")
    set_quest_field(conn, "3888b7f1c905", "apologise", "Thomas says the boy split two seasoned saddle-trees drinking. He'll return your purse, an apprentice's jacket, and half the coin if you allow the deduction.")
    set_quest_field(conn, "3888b7f1c905", "apologise_yes", "Split two beech trees, did he? The boy left that part out. Fine, tell Cooper I accept the jacket and half-pay for the lad, so long as my father's purse comes back.")
    set_quest_field(conn, "3888b7f1c905", "apologise_no", "A master teaches his lad not to split timber! I won't let Cooper dock a crippled boy's winter bread.")
    set_quest_field(conn, "3888b7f1c905", "brokered", "Heinz Fair heard about the split saddle-trees and accepts your compromise: the jacket, half the coin, and his pattern purse.")
    set_quest_field(conn, "3888b7f1c905", "brokered_yes", "Now that's honest guild reckoning! Here is the old man's pattern purse, the jacket, and fifteen groschen for the lad.")
    set_quest_field(conn, "3888b7f1c905", "log_completed_brokered", "Once Heinz Fair heard the journeyman had split two saddle-trees, I brokered a fair settlement: the pattern purse back, plus a warm jacket and half-wages for the boy.")
    set_quest_field(conn, "3888b7f1c905", "log_completed_lied", "I told Thomas Cooper the elder accepted his saddle-tree deduction, though Heinz Fair never agreed, and brought back the purse and settlement.")
    set_quest_field(conn, "3888b7f1c905", "log_completed_paid", "I paid thirty groschen out of my own pocket to cover the ruined saddle-trees, freeing the elder's pattern purse and the boy's full wages.")

    # #33, #34 & #55: 3fd6ec9c8213 (A Fool and His Money) — remove Roger attribution + add threaten on William
    set_quest_field(conn, "3fd6ec9c8213", "offer", "Stinky William at the Leflirska slum lifts curses, and witches of his sort always demand twenty groschen and a worn garment. I can't be seen there. Take my hood and silver, bring the charm, and I'll name the safe roads.")
    set_quest_field(conn, "3fd6ec9c8213", "threaten", "Hand over that scribbled charm for nothing, William, before I tell the parish priest and bailiff you're peddling hedge-magic in the slum.")
    set_quest_field(conn, "3fd6ec9c8213", "threaten_yes", "Curse your eyes, keep your voice down! The priests would have me whipped at the pillory! Take the ward and keep Ernest's twenty groschen for yourself, just don't name me!")
    set_quest_field(conn, "3fd6ec9c8213", "threaten_no", "Ha! Tell the bailiff a rich cloth-seller sent you to buy witchcraft and watch who hangs first! Twenty groschen and the hood, lad, or walk on.")
    set_quest_field(conn, "3fd6ec9c8213", "log_completed_threatened", "I frightened Stinky William with talk of the parish priest and bailiff until he handed over the charm for free, letting me pocket Ernest's twenty groschen and still earn his road advice.")

    # #35: 40b49f90c3fc (Under the Light of the Moon) — duel purse floor=150, reward=150 (purse=250)
    set_quest_field(conn, "40b49f90c3fc", "pay_groschen", "150")
    set_quest_reward(conn, "40b49f90c3fc", reward_kind="money", reward_groschen=150)

    # #38 & #39: 42dcfffb11e9 (A Mason's Due) — remove pay branch + sturdy boots GUID
    set_quest_field(conn, "42dcfffb11e9", "pay_groschen", "0")
    set_quest_reward(conn, "42dcfffb11e9", reward_class="0d098cc5-4eb4-4ed6-84d2-a88d86084f8a")

    # #41: 4a1d0558ccd6 (The Lion's Share) — stolen scholarship book reward
    set_quest_reward(conn, "4a1d0558ccd6", reward_kind="goods", reward_class="70282815-415c-4003-a752-8d9f8e3ab9c1")
    set_quest_field(conn, "4a1d0558ccd6", "offer", "Divish took my chest and kept the silver hunting-horn brooch I need for the guild. Get it back, and I'll give you a scholar's bound book from that same chest.")
    set_quest_field(conn, "4a1d0558ccd6", "thanks", "You actually got my brooch back! Thank God. Here, take this bound scholar's book from the chest, I've no use for Latin ink.")
    set_quest_field(conn, "4a1d0558ccd6", "log_completed", "I returned the silver brooch to Eberhard, and he rewarded me with a valuable scholar's book he had no use for.")
    set_quest_field(conn, "4a1d0558ccd6", "log_completed_paid", "I paid Divish ten groschen for the brooch, and Eberhard compensated me generously with a bound scholar's book.")

    # #42, #43, #44: 506fd2dfa88c (A Witness Before the Bailiff) — Benesh & Father Adam gates/cards + concise offer
    set_person_field(conn, "kkut_additive_man_52", "after_quest", "979c4fccd41b", sub="knowledge:paul_thief")
    set_person_field(conn, "kkut_additive_man_52", "text", "Paul Schmidt kept the parish chalice locked in his chest at the gravedigger's house while I sat in the stocks for it. Even with the cup found, his friends on the gate watch still terrify me.", sub="knowledge:paul_thief")
    set_person_field(
        conn, "kkut_additive_man_135", "card",
        "You are Father Adam, parish priest since old Father Bartel died. You speak quickly, nervously touching your collar, and drop occasional Latin phrases. You fret over two quiet debts: you pawned Father Clement's war gear and lent your best carpentry tool to Father Dominic. Before the parish silver chalice is returned, you rely on sacristan Paul Schmidt and assume Benesh took it; once the chalice has been brought back from Paul's chest, you are horrified that you put an innocent man in the stocks and want Benesh to stand witness before the bailiff.",
    )
    for tkey in ("the_theft", "paul_sacristan", "benesh_bellringer"):
        if conn.execute("SELECT 1 FROM npc_knowledge WHERE soul_name='kkut_additive_man_135' AND topic_key=?", (tkey,)).fetchone():
            set_person_field(conn, "kkut_additive_man_135", "after_quest", "895f926a2b54", sub=f"knowledge:{tkey}")
    set_person_field(conn, "kkut_additive_man_135", "text", "God forgive me, I had Benesh put in the stocks at Easter while my own sacristan Paul Schmidt hid the chalice in his chest. Without Benesh's testimony, the bailiff will never touch Paul.", sub="knowledge:the_theft")
    set_person_field(conn, "kkut_additive_man_135", "text", "Paul kept the parish keys for eleven years and I trusted him blindly, never dreaming he was robbing the altar and drinking with the gate guards.", sub="knowledge:paul_sacristan")
    set_person_field(conn, "kkut_additive_man_135", "text", "I wronged Benesh terribly at Easter and stopped his wages over a theft he never committed. I pray he finds the courage to speak before the bailiff.", sub="knowledge:benesh_bellringer")
    clear_resolved_person_issues(conn, "kkut_additive_man_135")
    set_quest_field(conn, "506fd2dfa88c", "offer", "The bailiff won't take a priest's word alone against his sacristan, and Benesh won't come for my asking. Persuade him to stand with us at first light, and you'll have thirty groschen from the offertory.")

    # #45: 50e1ad8485c0 (Singing for Supper) — reimburse 20g + profit (25 groschen)
    set_quest_reward(conn, "50e1ad8485c0", reward_kind="money", reward_groschen=25)
    set_quest_field(conn, "50e1ad8485c0", "offer", "I can't earn my keep without good stories, and Father Kramer locked away his book of fables after the vicar forbade them. Fetch it for me, and I'll pay you twenty-five groschen.")
    set_quest_field(conn, "50e1ad8485c0", "thanks", "You got it! My thanks, lad, here are the twenty-five groschen I promised, and ask me whatever you like besides.")
    set_quest_field(conn, "50e1ad8485c0", "log_completed", "I brought the book of fables to William Horner, and he gladly paid me twenty-five groschen.")
    set_quest_field(conn, "50e1ad8485c0", "log_completed_paid", "I paid Gottfried Kramer twenty groschen for the book of fables, and William Horner reimbursed me twenty-five groschen at hand-in.")

    # #47: 59d7bf630d5b (Fools and their Money) — remove nonsensical pay branch
    set_quest_field(conn, "59d7bf630d5b", "pay_groschen", "0")

    # #48, #49, #50: 5b3ad4bccce6 (Fox for Mutton) — honest meat daily deal for 30 days + clean pay_yes + Henslin focus
    set_quest_field(conn, "5b3ad4bccce6", "gift_classes", "208362ca-1006-4821-8118-227e64143a3e cfe1c8ad-3788-45c3-8b89-7217c7529802")
    set_quest_field(conn, "5b3ad4bccce6", "pay_yes", "Ten groschen covers a quiet tongue, I suppose. Fine: the soldiers stripped the woods of deer, so I bought what Nicholas trapped, fox included. Nobody sickened.")
    set_quest_field(conn, "5b3ad4bccce6", "persuade_yes", "Keep your voice down! The soldiers stripped the woods of deer, so I bought what Nicholas trapped. Tell Heinz his stew was mutton, and you can claim honest beef and bacon from me free every day for a month!")
    set_quest_field(conn, "5b3ad4bccce6", "threaten_yes", "Sakra, lower your voice! It was fox meat, the woods are bare! Keep quiet and tell your friend it was mutton, and I'll give you good beef and bacon free every day for a month.")
    set_quest_field(conn, "5b3ad4bccce6", "gift_take", "Done. A month of honest beef and bacon, and I'll keep your secret.")
    set_quest_field(conn, "5b3ad4bccce6", "gift_take_reply", "Smart lad! Take today's cut right now, and come by each day for the next thirty days. Just tell Heinz it was tough mutton.")
    set_quest_field(conn, "5b3ad4bccce6", "gift_refuse", "Keep your meat, Emmeram. I won't be bribed to cover up fox stew.")
    set_quest_field(conn, "5b3ad4bccce6", "gift_refuse_reply", "Stubborn fool! Say what you like then, and see what the guild cares in wartime!")
    set_quest_field(conn, "5b3ad4bccce6", "log_told", "Emmeram admitted buying fox and wolf from Nicholas because soldiers stripped the woods, and offered me a month of free honest beef and bacon to stay quiet.")
    set_quest_field(conn, "5b3ad4bccce6", "thanks", "Jesus Christ, fox meat! Here, take my digestive potion, I won't touch stew again! Please, carry word straight to Henslin Kohl the guildmaster by the church so the guild puts a stop to Emmeram.")

    # #51: 5effd8f66f5e (A Heavy Cup) — cheese + bread GUIDs
    set_quest_reward(conn, "5effd8f66f5e", reward_class="0712d873-29bd-4fdd-8966-79aefb82c829 18694c4b-2c87-4e11-8790-5ffdc4df322e")

    # #56 & #57: 5fca71286f7c (Water From a Stone) — spoiler-free Hannes bio + 20 groschen reward
    set_person_field(
        conn, "kkut_additive_man_84", "card",
        "You are desperate to discover where Kuttenberg's main fountain water comes from before the council notices the flow failing and sends you to the bailiff's levy, and you will pay twenty groschen to anyone who gets the answer out of Alan the miner. You are Hannes Fuchs, hired from Prague after old Master Reginald was killed and his apprentice fled with every map. You speak anxiously, wiping your brow, and dare not admit your ignorance to the aldermen.",
    )
    set_person_field(conn, "kkut_additive_man_84", "after_quest", "5fca71286f7c", sub="knowledge:kunz_neumann")
    set_person_field(conn, "kkut_additive_man_84", "after_quest", "2ce1b27ac5b9", sub="knowledge:robert_farmer")
    conn.execute("DELETE FROM npc_opinion WHERE soul_name='kkut_additive_man_84' AND about IN ('Kunz Neumann', 'Robert')")
    conn.execute("DELETE FROM npc_refined WHERE tbl='person' AND key='soul:kkut_additive_man_84' AND sub IN ('opinion:Kunz Neumann', 'opinion:Robert')")
    clear_resolved_person_issues(conn, "kkut_additive_man_84")
    set_quest_reward(conn, "5fca71286f7c", reward_kind="money", reward_groschen=20)
    set_quest_field(conn, "5fca71286f7c", "offer", "Please, the apprentice fled with every map and I don't know where the fountain water comes from! Alan the miner knows, but he hates Prague men. Get the answer from him, and I'll pay you twenty groschen.")
    set_quest_field(conn, "5fca71286f7c", "thanks", "Bylany, on the monastery lands! That explains everything. Thank you, lad, here are your twenty groschen.")
    set_quest_field(conn, "5fca71286f7c", "lie_reply", "Dried up completely? God help me, I'm ruined! Take your twenty groschen and leave me to weep.")
    set_quest_field(conn, "5fca71286f7c", "log_completed", "I told Hannes Fuchs the fountain water runs from springs at Bylany, and he paid me twenty groschen.")

    # #58 & #63: 61b064e872ee (Bad Company -> 20g) & 6a8f707440d8 (The Prodigal Son -> scholarship book)
    set_quest_reward(conn, "61b064e872ee", reward_kind="money", reward_groschen=20)
    set_quest_field(conn, "61b064e872ee", "offer", "My Andreas was a student, yet hasn't come home. He drank with Menhard and William, who hanged in Lent, and John would skin me if I asked Menhard myself. Find out where my boy went, and I'll pay you twenty groschen from under the boards.")
    set_quest_field(conn, "61b064e872ee", "thanks", "Oh merciful saints, Bylany! At least my boy is alive. Here are the twenty groschen I promised you, friend.")
    set_quest_field(conn, "61b064e872ee", "lie_reply", "Prague, safe with his books? Oh, praise God! Here are the twenty groschen I promised you, lad.")
    set_quest_field(conn, "61b064e872ee", "log_completed", "I brought Isabel word that Andreas had fled to Bylany, and she paid me twenty groschen from her hidden savings.")

    set_quest_reward(conn, "6a8f707440d8", reward_kind="goods", reward_groschen=0, reward_class="70282815-415c-4003-a752-8d9f8e3ab9c1")
    set_quest_field(conn, "6a8f707440d8", "offer", "He wants to take the cowl? I must stop him! Carry this letter, sealed with a thumb of soot, to the Bylany shrine while John watches the shop, and you can have Andreas's bound scholar's book.")
    set_quest_field(conn, "6a8f707440d8", "offer_2", "Put it straight into Andreas's hand at the Bylany shrine, lad, and his bound scholar's treatise is yours.")
    set_quest_field(conn, "6a8f707440d8", "thanks", "God bless you for putting it in his hands, friend. Here is Andreas's bound scholar's book, just as I promised; may its learning serve you better than the taverns served him.")
    set_quest_field(conn, "6a8f707440d8", "log_completed", "I delivered Isabel's letter to Andreas at the Bylany shrine, and his grateful mother rewarded me with his bound scholar's book.")

    # #59: 621de4c29420 (The Promised Kettle) — 20g + smoked bacon so pay_groschen=10 nets profit
    set_quest_reward(conn, "621de4c29420", reward_kind="goods", reward_groschen=20, reward_class="cfe1c8ad-3788-45c3-8b89-7217c7529802")
    set_quest_field(conn, "621de4c29420", "offer", "By God's wounds, my mother-in-law Cecily in Suchdol still keeps my dowry copper kettle! Fetch it back, and I'll give you twenty groschen and a slab of smoked bacon by the hearth.")
    set_quest_field(conn, "621de4c29420", "thanks", "About time! Set it by the hearth, lad. Here are your twenty groschen and smoked bacon, just as I promised.")
    set_quest_field(conn, "621de4c29420", "thanks_rough", "Ruffled her feathers, did you? Good! Here are your twenty groschen and smoked bacon by the fire.")
    set_quest_field(conn, "621de4c29420", "log_completed", "I brought John his dowry copper kettle in Pschitoky, and he rewarded me with twenty groschen and smoked bacon.")
    set_quest_field(conn, "621de4c29420", "log_completed_paid", "I paid Cecily ten groschen to part with the kettle, and John paid me twenty groschen and smoked bacon on my return.")

    # #60: 68a8068f1368 (A Cow in the Dark) — remove pay branch
    set_quest_field(conn, "68a8068f1368", "pay_groschen", "0")

    # #65: 7d3d74779aa2 (A Mother's Plea) — reward_kind='gratitude' for offscreen hot supper
    set_quest_reward(conn, "7d3d74779aa2", reward_kind="gratitude", reward_groschen=0, reward_class="")

    conn.commit()
    conn.close()
    print("Chunk C complete: applied human decisions #1 through #65.")


if __name__ == "__main__":
    main()
