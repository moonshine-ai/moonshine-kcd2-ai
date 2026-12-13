#pragma once

#include <array>
#include <cstddef>

namespace kcd2 {

// Prototype: Kuttenberg outdoor stall holders (53 NPCs x 4 variations = 212 lines).
// Base-game passing greetings are suppressed via SetEntityContext(crime_dontGreetPlayer)
// in the kutnohorsko Level module, and replaced with these custom RequestMonologue
// bubbles + companion-app TTS voices (with a shared single-active-hail lock across
// both quest-giver hails and stall-holder hails).
struct StallHail {
    const char* soul_name;
    const char* soul_guid;
    const char* gender;
    std::array<const char*, 4> lines;
};

inline constexpr std::array<StallHail, 53> kKuttenbergStallHails = {{
    {"kkut_additive_man_284", "21b743cc-6257-41b8-9eae-f403a22a14d5", "male", {
        "Good day, friend, step up, step up, I have fair wares at a fair price!",
        "Come look at my stall, good sir, coin well spent today!",
        "Wait a moment, master! Take a look before you pass me by!",
        "God bless you, good man, spare a groschen and take something fine home!",
    }},
    {"kkut_additive_man_285", "155e6537-48e6-47de-b8a2-6b4cb4b74a28", "male", {
        "Good morning to you, fine goods here, if you have a mind to look.",
        "Step closer, friend. Honest wares on this board, no tricks.",
        "Good day, sir. Stop by my stall if you need anything for the road.",
        "Take a look here, good man, solid work, priced as it ought to be.",
    }},
    {"kkut_additive_man_286", "e9d69cdc-640c-4784-a60d-433d517a2779", "male", {
        "By Saint James, you will not find better value on this street, come look!",
        "Step right up, friend! Fresh stock laid out this very morning!",
        "Hold on there, good sir, come see what I have got on the board!",
        "God be with you! Have a quick look before the best of it is gone!",
    }},
    {"kkut_additive_man_287", "80d1554d-bc96-47f7-85cc-d3054d76d0ba", "male", {
        "Good day, good sir! Fair weight, fair count, and fair coin right here!",
        "Step over here, friend, two groschen saved is two groschen earned!",
        "Come take a look! I have tallied the best bargains on the square!",
        "Good morning to you! Stop by and see what a sharp eye can buy!",
    }},
    {"kkut_additive_man_288", "82835a86-33af-48e8-b9b2-cb6d47ca8bec", "male", {
        "Good day, friend. If you know quality when you see it, step closer.",
        "Come here, friend. My stall is for men who will not settle for scraps.",
        "A moment, friend. Look over proper Kuttenberg wares, not pedlar's junk.",
        "God keep you, friend. You will not find cleaner trade on this market.",
    }},
    {"kkut_additive_man_289", "bf7991fc-8d23-4595-b863-24fa39fddd86", "male", {
        "Good day, sir. Honest prices here, counted to the last farthing.",
        "Step up if you are buying, good wares and no wasted breath.",
        "Come look over the board, friend. Worth every coin you lay down.",
        "Good morning to you. Fine goods, priced cleanly for a quick sale.",
    }},
    {"kkut_additive_man_290", "75e7510c-07d2-4491-be8f-a78f99b23cb2", "male", {
        "Saint Barbara keep you, friend, come see what I have set out today.",
        "Good day to you, sir. Honest trade here, if fortune smiles on us both.",
        "Step up, good man, may Saint Barbara bless a fair bargain between us!",
        "Come look at my stall, friend. Good wares, and I will not rob you.",
    }},
    {"kkut_additive_man_291", "4faec732-6f04-4a14-b4c9-522d9f6f1c81", "male", {
        "Good day. Come look if you are buying.",
        "Step up, sir. What you see on the board is what I sell.",
        "Need something for the road? Look here, then.",
        "Good wares, fair coin. Take your pick and move along.",
    }},
    {"kkut_additive_man_292", "d5e4a34d-a3a9-49a9-a892-349211977de7", "male", {
        "Fresh fish! Step right up, sir, caught at first light!",
        "Good day, friend, carp and pike, still glistening from the net!",
        "Come quick before the sun warms them! Finest fish on the market!",
        "Over here, good sir! Sweet river fish, priced to sell fast!",
    }},
    {"kkut_additive_man_293", "4ef70652-82e4-4bc7-8887-c8b910c33d3d", "male", {
        "Christ's peace to you, friend, fresh catch on the slab today.",
        "Step closer, sir. Good river fish, cleaned and ready for the pot.",
        "In Christ's name, do not buy stale fish elsewhere, look right here.",
        "Good day to you. Fine carp here, straight from the water this dawn.",
    }},
    {"kkut_additive_man_312", "f00a5d89-dc20-4571-916b-cf1cc3929dcf", "male", {
        "True weight and honest measure! Step up and see for yourself, sir!",
        "Good day, friend, not a fraction short on my scales, I swear it!",
        "Come look at my wares! Fair measure for every groschen you spend!",
        "Step over here, good man! Good stock, weighed true to the grain!",
    }},
    {"kkut_additive_woman_152", "651d30d9-2a73-4177-9ed7-7e177eb58199", "female", {
        "Lord knows you will not find a fairer bargain on this street, come look!",
        "Good day, sir! Lord knows I have laid out the best of my stock today.",
        "Step up, good man, Lord knows a traveler always needs good supplies!",
        "Come see my stall, friend. Honest goods, and Lord knows I price them fair.",
    }},
    {"kkut_additive_woman_153", "e4521d30-52c6-4087-8f38-64bf67a87467", "female", {
        "Good day, sir. Sound wares here, priced without a wasted coin.",
        "Step closer if you are looking for honest value, friend.",
        "Come inspect the board, good quality, and I keep a fair tally.",
        "Good morning to you. Fine goods here for a sensible buyer.",
    }},
    {"kkut_additive_woman_154", "f93e9344-9b08-4677-954f-958724f3bcae", "female", {
        "Good day, sir, step right up, everything laid out neat and proper!",
        "Come take a quick look, friend! Fine wares here, fresh on the board!",
        "Wait, good man, see what I have got before you walk on!",
        "God bless you, sir! Fair prices today, come have a look!",
    }},
    {"kkut_additive_woman_155", "01020925-a216-4c2b-ab73-2622a0c574ec", "female", {
        "Lord save us, do not walk past without looking, good sir!",
        "Good day, friend! Come see my stall, Lord save us, it is the best on the square!",
        "Step closer, master! Fine wares here, priced fair and square!",
        "Lord save us, a man of your look needs proper goods, come see!",
    }},
    {"kkut_additive_woman_156", "527f872b-54a9-47fc-99f1-89d18cc319c9", "female", {
        "By Christ's wounds, step up and look at proper wares, lad!",
        "Good day to you! Do not pass my stall with your nose in the air!",
        "Come here, good sir, by Christ's wounds, I have the finest stock on this lane!",
        "Have a look, friend! Good goods, and I will not be haggled into the dirt!",
    }},
    {"kkut_additive_woman_157", "3cf797f6-72ed-4bf2-8271-200abdc16600", "female", {
        "Good day, sir. Look over my wares if you have coin to spend.",
        "Step up, friend. Solid goods here, and my price stands.",
        "Come see what is on the board. No empty chatter, just fair trade.",
        "Good morning to you. If you want wares that last, look right here.",
    }},
    {"kkut_additive_woman_158", "fe2dc7fd-545a-4ce3-838b-c57c65a61c7d", "female", {
        "Good day, sir! Come look at a proper merchant's stall, not common scraps.",
        "Step closer, friend, you will see the difference in quality at a glance.",
        "Fine goods right here! Only the cleanest wares sit on my table.",
        "Good morning to you. Treat yourself to something well made today.",
    }},
    {"kkut_additive_woman_159", "28be22c2-7083-45db-a53f-e10a6da0aaba", "female", {
        "Good day, sir! Quick, come have a look at what I have set out!",
        "Step up, friend, good wares here, priced to move this very hour!",
        "Over here, good man! Honest trade, come see before it is gone!",
        "God keep you, sir! Spare a moment and look over my stall!",
    }},
    {"kkut_additive_woman_160", "fd6d208f-3ee5-4039-b3f3-7aa689979445", "female", {
        "Oi! Over here, sir! Fresh spices and dry goods, come smell for yourself!",
        "Good day! Do not stand gawping, come buy before I shut the board!",
        "Step right up! Good stock here, sorted by hand since sunrise!",
        "Hey there, friend! Need something for the kitchen or the road? Look here!",
    }},
    {"kkut_additive_woman_161", "9579f97e-3fa4-420c-ac1b-dcfeaf369b14", "female", {
        "Good day, sir... please, come look if you need anything.",
        "Step closer, friend. I have good wares here, priced gently.",
        "God keep you, good man. Take a look at my stall if you have a moment.",
        "Good morning... honest goods here, sir, if anything catches your eye.",
    }},
    {"kkut_additive_woman_162", "e4e5fa95-a4c6-454f-8e4b-14a4d4acddbd", "female", {
        "Good day, dear! Come have a look at what I have laid out today.",
        "Step over here, love, fine wares, and I will treat you kindly.",
        "God bless you, dear. Stop a moment and see if anything suits you.",
        "Come look at my board, love, honest goods at an honest price.",
    }},
    {"kkut_additive_woman_170", "738355f9-f1a2-4397-803f-e2da3aba5276", "female", {
        "Good day, sir! Come look at my stall, fine wares, priced fair!",
        "Step up, friend, step up! Take a quick look before you go!",
        "Good morning to you! Everything fresh and ready on the board!",
        "Wait a moment, good sir, see if I have what you need today!",
    }},
    {"kkut_man_221", "ad09ae5a-1e72-47be-8b38-b7a9f75d50a4", "male", {
        "Good day, sir! Fine wares from near and far, step up and look!",
        "Come see my stall, friend! Honest coin buys honest goods here!",
        "Step closer, good man! Best selection on this side of the square!",
        "God be with you! Have a look at my stock before you move on!",
    }},
    {"kkut_man_230", "846dcb75-f6b4-4eb8-8e97-580a6355c2a8", "male", {
        "Good charcoal here! Burns hot and clean, step up if you need it.",
        "Good day, sir. Dry coal by the sack, none of that wet rubbish.",
        "Need fuel for hearth or forge? Look right here, friend.",
        "Honest charcoal, weighed true. Come buy if you know what burns.",
    }},
    {"kkut_man_232", "e7988a42-6732-42e1-b1f2-683f3ccf9274", "male", {
        "Good day, sir... good coal and ore here, if you are looking.",
        "Step closer, friend... dry charcoal, straight from the kilns.",
        "Good morning... fair prices here, sir, if you need anything.",
        "Come take a look... honest stock, and I will not keep you long.",
    }},
    {"kkut_man_238", "c864b0b4-aad8-4c19-866f-acbf629d2df5", "male", {
        "Good day, friend! Fine wool and country goods, thick fleece, clean and dry!",
        "Step right up, sir! Best produce from the pastures around Kuttenberg!",
        "Come look here, good man! Honest farm wares, fresh off the cart!",
        "God keep you! Good fleece and provisions, come see for yourself!",
    }},
    {"kkut_man_243", "50a25131-0f48-49fd-b0d4-f6f9fcd598ea", "male", {
        "Hey! Over here! Fresh cabbage and roots, straight from the soil!",
        "Good day to you! Come buy honest country food, not city slop!",
        "Step up, friend! Good turnips, good greens, and no damn nonsense!",
        "Do not walk past empty-handed! Best harvest on the square right here!",
    }},
    {"kkut_man_249", "cf4c0224-520e-4a0f-b5c0-29fad0a2d276", "male", {
        "Good day. True weights, clear prices, step up if you are buying.",
        "Come look at the board, sir. I deal in numbers, not idle talk.",
        "Fair wares, counted to the groschen. Take a look.",
        "Good morning, friend. Honest measure here, name what you need.",
    }},
    {"kkut_man_250", "b9d88b37-0291-496b-8802-57620612b3af", "male", {
        "By Saint Lawrence, come look at fresh meat, cut this very morning!",
        "Step up, friend! Prime pork and beef, none of that grey muck!",
        "Good day to you! By Saint Lawrence, a man cannot fight on bread alone, buy some meat!",
        "Fresh sausages and joints right here! Come get them before the flies do!",
    }},
    {"kkut_man_32", "1674d8f3-2b36-4196-8fd6-e08671da4b33", "male", {
        "Good iron here! Step up and test the edge yourself, friend!",
        "Hey there, sir! Blades, nails, and horseshoes, forged hot and true!",
        "Come look at real smith's work! Not a soft piece of iron on this board!",
        "Good day! Need steel that will not snap in your hand? Look right here!",
    }},
    {"kkut_man_336", "161dd06f-09cc-45f2-a6c8-94346dcebc88", "male", {
        "Good day, sir! Come look over my wares, priced fair for town and road!",
        "Step right up, friend! Fresh stock laid out on the square today!",
        "Over here, good man! Fine goods, and I am always open to an honest trade!",
        "God bless you, sir! Stop a moment and see what catches your eye!",
    }},
    {"kkut_man_337", "ced05810-0db2-4daa-a3a7-4eb4a99e5925", "male", {
        "Good morning, friend! Step up and browse, fine goods on every shelf!",
        "Come closer, good sir! Quality wares for a traveler who knows his coin!",
        "Good day to you! Take a look here before you spend your groschen elsewhere!",
        "Step over to my stall, friend, honest wares and a fair handshake!",
    }},
    {"kkut_man_338", "5346df56-cf35-453e-8e4d-316a513bb3fd", "male", {
        "Good day, sir! Solid wares here, built to last, come have a look!",
        "Step right up, friend! Best bargains on this row, come see!",
        "Over here, good man! Fresh stock just unpacked this morning!",
        "God keep you, sir! Spare a glance at my board before you pass!",
    }},
    {"kkut_man_339", "2d666d4f-0a76-4de4-824a-e472c10a8f41", "male", {
        "Good day, friend. Got coin in your pouch? Come see what it buys.",
        "Step up, sir. Good wares on the board, and I do not bite.",
        "Take a look here, good man, fair trade, quick and easy.",
        "Good morning to you. Something useful here for a man on the move.",
    }},
    {"kkut_man_345", "e8a4e176-54ad-457a-823e-db20174341c3", "male", {
        "Good day, friend! Fine ironwork here, tools, fittings, and strong steel!",
        "Step up, sir! Forged clean and tempered right, come inspect my wares!",
        "Need a stout blade or solid hardware? Look right here, good man!",
        "God keep you! Honest smith's work at an honest Kuttenberg price!",
    }},
    {"kkut_man_347", "ed41422e-3742-4a1a-830e-a8d2891ca586", "male", {
        "Step right up, friend! Finest iron on the market, hammered true!",
        "Good day, sir! Do not buy tin from pedlars, come look at real steel!",
        "Over here, good man! Strong tools and sharp edges, ready for work!",
        "Come see my stall! Good Kuttenberg iron, and I stand behind every piece!",
    }},
    {"kkut_man_349", "f9fc0d1e-ed5b-430a-9cc9-6d559aa30557", "male", {
        "Good day, friend! Fresh dairy, wool, and country goods right here!",
        "Step up, sir! Straight from the pastures this morning!",
        "Come look at my stall, good man, honest farm fare for the road!",
        "God bless you! Good country wares, priced fair and fresh!",
    }},
    {"kkut_man_350", "3362f31b-78db-458a-9bfa-5d60b13925e0", "male", {
        "Good day, sir. Stout plates and shields here, if you need protection.",
        "Step up. Honest armour, riveted tight, built to turn a blade.",
        "Come look over the mail and bucklers, friend. Good steel saves a life.",
        "Need repairs or a strong piece of plate? Look right here.",
    }},
    {"kkut_man_351", "67456737-9481-4371-a77d-a2d7ff2814c2", "male", {
        "Good day, sir! Fine saddles, bridles, and girth straps, fairly priced!",
        "Step up, friend! Strong stitched leather for horse and rider alike!",
        "Come look here! Not a weak seam in the lot, worth every groschen!",
        "Good morning! Treat your mount to proper tack before you ride out!",
    }},
    {"kkut_man_352", "198dce96-5d79-4da5-a5f0-049deab6bdb9", "male", {
        "Good day to you, friend. Fresh fish on the board, caught this dawn.",
        "Step closer, sir. Good plump carp, takes no time at all to cook.",
        "Come look at the catch, good man. Clean water fish, fair price.",
        "Good morning. Take a fresh fish home for supper, friend.",
    }},
    {"kkut_man_381", "266b7cc1-51fe-4475-9135-2ae1f4928820", "male", {
        "Good day, sir! Freshly oiled leather, reins, pouches, and sturdy saddles!",
        "Step right up, friend! Supple hides, stitched tight by hand!",
        "Come look at my tack, good man! Built for long roads and hard riding!",
        "God keep you! Best leatherwork on this edge of Kuttenberg, come see!",
    }},
    {"kkut_man_44", "fc76bcff-7bb6-4e89-9718-1d21ffed106d", "male", {
        "Good day, sir. Fine goods here, priced cleanly, with no foolishness.",
        "Step over here, friend. Look at wares that hold their value.",
        "Come inspect my stall, good man. Quality costs less in the long run.",
        "Good morning to you. Honest trade, fair coin, see what you need.",
    }},
    {"kkut_woman_17", "dfe6f0cc-fed0-4b3a-b543-0bdf98c198c8", "female", {
        "Good day, sir. Remedies, draughts, and dry goods, step closer if you please.",
        "Come look at my table, friend. Quiet wares for sharp minds and sore limbs.",
        "Good morning to you. Honest tonics and supplies, carefully kept.",
        "Step up, good man. You may find just the cure you did not know you needed.",
    }},
    {"kkut_woman_212", "94556e8c-f032-464b-a5c0-c682bc5fcb51", "female", {
        "Good day! Come look at fine cloth and thread, bloody sight better than the rest!",
        "Step up, sir! Neat stitching and stout linen right here on the board!",
        "Do not just walk past, have a bloody look at my wares, friend!",
        "Good morning to you! Need cloth that will not fray in a week? Look here!",
    }},
    {"kkut_woman_245", "5d11aa4c-1a59-40fb-ae79-95e27e83d932", "female", {
        "Good day, dear! Come take a look at my stall, fine wares today.",
        "Step closer, dear. Everything set out nice and neat for you.",
        "God keep you, dear! See if anything on my board catches your eye.",
        "Good morning, dear. Honest goods here, and a fair price for a kind face.",
    }},
    {"kkut_woman_249", "09c0a268-6e79-4928-a922-85a8c7ce2c5d", "female", {
        "Fresh bread! Step right up before the loaves go cold!",
        "Good day! Warm rolls, crusty rye, and honey cakes, buy now or miss out!",
        "Come on, friend, smell that crust! Best oven in Kuttenberg!",
        "Hot from the hearth, sir! Take a loaf for the road and do not dawdle!",
    }},
    {"kkut_woman_268", "f6b08262-17fe-42a1-ad62-3b9a757b2e56", "female", {
        "By Saint Wenceslas, step up and look at my stall, good sir!",
        "Hey there! Do not walk past me, finest wares on the square right here!",
        "Good day to you! By Saint Wenceslas, you will not beat my prices today!",
        "Come over here, friend! Fresh goods laid out and ready for your coin!",
    }},
    {"kkut_woman_269", "b56bf0a7-50da-4f95-81f2-75632cc485bd", "female", {
        "Good day, my lad. Step over here and look at proper wares.",
        "Come closer, my lad, take your time and see what I have set out.",
        "God keep you, my lad. Honest goods on this board, no trickery.",
        "Have a look here, my lad. You will find something useful before you go.",
    }},
    {"kkut_woman_270", "9e90e23b-7d58-43d2-a2ca-ae54b04d19b5", "female", {
        "Step right up! Good wares here, look with your eyes and pay with your coin!",
        "Good day, sir! Best stock on this street, come see for yourself!",
        "Over here, friend! Fresh goods, priced fair, and keep your hands where I can see them!",
        "Come look at my stall! Solid wares, and not a rotten piece among them!",
    }},
    {"kkut_woman_271", "3192d3e5-bf0d-41f6-a571-bf14e8c7185c", "female", {
        "Good day, friend! Cold ale and hot provisions right here, step up!",
        "Hey there, sir! Parched from the road? Come grab a drink and a bite!",
        "Over here! Good brew and honest fare, poured fresh!",
        "Do not go thirsty in Kuttenberg! Step right up and wet your whistle!",
    }},
    {"kkut_woman_276", "7874ce38-ba11-4179-a72f-12bf3a511a85", "female", {
        "Good day, sir... fresh herbs and dried roots, if you have need of them.",
        "Um, step closer if you like... chamomile, marigold, and sage, picked this morning.",
        "Good morning, friend... sweet herbs here, very gentle and clean.",
        "Please, take a look if you have a moment... good remedies for the road.",
    }},
    {"kkut_woman_36", "3cc3bad1-6f1c-4c87-b715-399e1590dfde", "female", {
        "Fresh loaves! Crisp crust, honest weight, step up, friend.",
        "Good day, sir. Rye bread and pretzels, baked before dawn.",
        "Come buy bread while it is warm. Fair price, counted to the copper.",
        "Good loaves right here. Fills a belly better than tavern stew.",
    }},
}};

}  // namespace kcd2
