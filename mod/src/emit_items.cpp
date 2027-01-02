#include "emit_internal.hpp"
#include "stall_hails.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace kcd2 {
using namespace detail;

// The mod's own item rows, by the class guid the database names them by. The generator
// derives the guid (uuid5 of "moonshine:item:<name>") and writes it into npc_slate and
// npc_quest as though it were a shipped class; this table is what makes it one. Model
// and icon are borrowed from shipped rows -- the saw's model is the carpenter's prop
// (an NPCTool with no name or icon, which is why it needs a row of its own to be carried)
// and its icon the rusty axe's, since the atlas has no saw. Type 5 / SubType 0 and the
// coefficients are the shipped misc tools' (rutina_rustyAxe).
struct CustomItem {
    const char* guid;
    const char* name;
    const char* ui_name;
    const char* ui_info;  // the line under the name in the inventory
    const char* model;
    const char* icon;
    const char* weight;
    const char* price;
};

const CustomItem kCustomItems[] = {
    {"fef6cd95-2256-534e-8ef1-747924e2581b", "moonshine_saw", "Cross-cut saw",
     "A carpenter's saw with a wooden frame, the teeth kept sharp. A man who hires out by the day "
     "is turned away without one.",
     "manmade/task_specific_props/wood_industry/carpentry/saw.cgf", "rutina_rustyAxe", "2", "42"},
    // The story favours' things (scripts/kcd2_stories.py STORY_ITEMS): the lost purse and
    // the kettle exist in the tables only as other quests' items, so each gets a row of its
    // own, with a shipped model and icon.
    {"4bd373af-31e7-5def-a343-04017ace78b4", "moonshine_purse", "Purse",
     "A drawstring purse of worn leather, with coin in it. Whose it is depends on who is asked.",
     "manmade/common_furniture/sacks/sack_wearable.cgf", "valuables_bag", "0.3", "20"},
    {"f1c7428b-7de4-5067-8d07-e42320397005", "moonshine_copper_groschen", "Copper groschen",
     "Four groschen struck in copper and washed with silver, from no mint the king knows of.",
     "manmade/common_furniture/sacks/sack_items/sack_items.cgf", "taborCertovka_exoticItem_romanCoins", "0.1", "1"},
    {"f8485116-2fb8-5498-b5c3-1f0d97c0fbd8", "moonshine_ledger", "Ledger",
     "A book of accounts in a small, careful hand, the sums not matching the shares.",
     "characters/assets/book/book_01.cdf", "lorebook_simple_03", "0.8", "15"},
    {"e03d6419-5130-515b-bf9d-977ae3a27e00", "moonshine_fables_book", "Book of fables",
     "A little book of fables, much thumbed, the fox and the wolf and the honest miller among them.",
     "characters/assets/book/book_01.cdf", "lorebook_simple_03", "0.6", "25"},
    {"ac5e3fab-7909-5f0f-b4d1-33c60b325d48", "moonshine_sealed_letter", "Sealed letter",
     "A letter under a family's seal, the wax unbroken. Whoever holds it holds the family.",
     "characters/assets/parchment_folded/parchment_folded.cdf", "letter_fancy", "0.1", "5"},
    {kCharityParchmentClass, "moonshine_burnt_parchment", "Half-burnt Mass roll",
     "A scorched strip of parchment pulled from Father Vincent's kitchen hearth. Dozens of names of "
     "the dead are still legible beside the sums their families paid for Masses never said.",
     "characters/assets/parchment_folded/parchment_folded.cdf", "letter_fancy", "0.1", "0"},
    {kCharityDiceWonClass, "moonshine_dice_won_tok", "Dice token",
     "Internal quest token.",
     "manmade/common_tools/keys_lockpicks/key_a", "rutina_rustyAxe", "0", "0"},
    {kCharityDiceLostClass, "moonshine_dice_lost_tok", "Dice token",
     "Internal quest token.",
     "manmade/common_tools/keys_lockpicks/key_a", "rutina_rustyAxe", "0", "0"},
    {kCharityDiceLeftClass, "moonshine_dice_left_tok", "Dice token",
     "Internal quest token.",
     "manmade/common_tools/keys_lockpicks/key_a", "rutina_rustyAxe", "0", "0"},
    {kNicopolisCrossClass, "moonshine_nicopolis_cross", "Dented brass cross",
     "A plain brass cross on a worn leather cord, dented deep across the centre where a Turkish arrow "
     "struck it at Nicopolis and turned aside from Constance's late husband's heart. No bishop blessed "
     "it and no pedlar would pay more than five groschen for it, yet she kept it all these years.",
     "manmade/common_furniture/sacks/sack_items/sack_items.cgf", "azZaHrob_smallBrassCross", "0.1", "50"},
    {kQaParcelClass, "moonshine_qa_parcel", "Wrapped parcel",
     "A tied bundle someone asked Henry to deliver as a small favour.",
     "manmade/common_furniture/sacks/sack_items/sack_items.cgf", "foodInSack", "0.5", "0"},
    {"eb1037c6-c59b-51f5-b814-ad88d199e4a8", "moonshine_hood", "Good hood",
     "A woman's good hood, folded round whatever else she owned.",
     "manmade/task_specific_props/clothing_industry/tailoring/cloth_folded_a.cgf", "budovaniLazni_hood", "0.4", "12"},
    {"480c8833-5e17-5cb3-a33e-721eeb12e402", "moonshine_kettle", "Copper kettle",
     "A copper kettle, the bottom blackened, the handle mended once. Promised with a dowry.",
     "manmade/task_specific_props/household/cooking_eating/jugs/jug_pewter.cgf", "loot_pewterJug", "2", "30"},
    // The set-aside stories' things (quest-design/set-aside-stories.md): a leave's jug and
    // a return's grave goods, made in Henry's pocket at accept and put down at the place.
    {"7202ff02-6d46-5aea-87c1-ad23e9e98148", "moonshine_jug_of_milk", "Jug of milk",
     "A stoneware jug of this morning's milk, a cloth tied over the mouth. For somebody who is not a person.",
     "manmade/task_specific_props/household/cooking_eating/jugs/jug_g_milk.cgf", "milk", "1.5", "2"},
    {"090599a7-2d8c-53ca-a469-379744fb98d4", "moonshine_grave_goods", "Grave goods",
     "A ring, a gilt pin and a handful of old coin, wrapped in a rag that smells of the ground they were taken from.",
     "manmade/common_furniture/sacks/sack_items/sack_items.cgf", "damaVNesnazich_goldenRing", "0.2", "60"},
    {"07ba89c1-c328-52b5-8f55-e87680fc3401", "moonshine_rules_book", "Book of rules",
     "The Quaestiunculae: a little book of questions for parish priests, what is permitted and what is "
     "not, in a small Latin hand. Laughter is not in it.",
     "characters/assets/book/book_01.cdf", "lorebook_simple_03", "0.6", "25"},
    // A buy's carried thing (set-aside-stories.md §5): the townsman's own hood, which the
    // magician wants for the sympathy of it. uuid5 of "moonshine:item:townsman_hood".
    {"28a82f49-af59-5e76-82c2-6cae124194ca", "moonshine_townsman_hood", "Townsman's hood",
     "A man's hood of good brown wool, worn at the edge where it has rubbed his neck for years. "
     "It smells of him.",
     "manmade/task_specific_props/clothing_industry/tailoring/cloth_folded_a.cgf", "budovaniLazni_hood", "0.4", "15"},
    // The 3 Oct stories' things (STORY_ITEMS): the wildmen's horns and tow (*Bal Des
    // Ardents*) and the abbey's plan of the pipes (*Where does the water come from?*).
    // uuid5 of "moonshine:item:ram_horns", "flax_and_straw", "pipe_plan".
    {"65184b80-b2a8-58b9-b726-447de5a8ac1d", "moonshine_ram_horns", "Pair of ram's horns",
     "Two ram's horns sawn from the skull, curled and ridged, still smelling of the sheep. For a mask.",
     "manmade/task_specific_props/alchemy/special/horn", "horn", "1.2", "10"},
    {"44d0efd4-007c-5ff8-9fca-71684cc8f31d", "moonshine_flax_and_straw", "Bundle of flax and straw",
     "An armful of hackled flax and clean straw tied with a cord: the hair of a wildman, before the pitch.",
     "manmade/common_furniture/sacks/sack_wearable.cgf", "loot_cloth", "1.5", "4"},
    {"9c8eb033-9391-5770-a0ed-d217d60530cb", "moonshine_pipe_plan", "Plan of the pipes",
     "The abbey's plan of the wooden pipes from the Bylany springs to the town, drawn on vellum, the "
     "leaks of twenty years marked in another hand.",
     "characters/assets/parchment_folded/parchment_folded.cdf", "letter_fancy", "0.1", "20"},
    // *Widow's View*'s keepsake (notes.md 5 Oct 2026): laid in the grass among the marigolds
    // by the Lua, the objective's marker on it (keepsake_class). The carved duck is the one
    // small whittled thing the game ships, so what is laid is a bird, and since 19 Nov 2026
    // (bugs.txt) the words say so: a songbird, Humphrey's joke on Joan's singing. The class
    // keeps its old name, since the data names it. uuid5 of "moonshine:item:wooden_heart".
    {"874897b3-25c3-5a55-8857-aa400e4399b6", "moonshine_wooden_heart", "Carved wooden songbird",
     "A little bird whittled from limewood, smooth with handling, its beak open to sing, a hole bored "
     "through the tail for a cord that has rotted away. Somebody's summer's work, lost in the grass.",
     "manmade/task_specific_props/entertainment/art/carved_figure_duck.cgf", "loot_dogToy_duck", "0.1", "2"},
    // A seek's search mark (emit.hpp kSearchMarkClass; bugs.txt 9 Nov 2026): laid by the
    // Lua where the animal is first heard once a neighbour has said where, the search
    // objective's marker on it. The hen's egg the tables ship (bazilisciVejce_roosterEgg's
    // model and icon), under a name that says the cat has been at the yard.
    {kSearchMarkClass, kSearchMarkName, "Sucked egg",
     "A hen's egg with the end bitten off and the inside licked clean, dropped in the straw. "
     "Something has been at the yard, and not a fox: a fox would have taken the hen.",
     "manmade/food/food/egg.cgf", "egg", "0.1", "0"},
    {kInspectScrapClass, kInspectScrapName, "Torn red cloth",
     "A torn scrap of dark red cloth caught on the ladder outside Kunz Klein's house.",
     "manmade/common_tools/keys_lockpicks/key_a.cgf", "budovaniLazni_hood", "0.05", "0"},
    {kChairMarkClass, kChairMarkName, "Cellar chair",
     "The wooden chair in Kunz Klein's cellar.",
     "manmade/task_specific_props/wood_industry/carpentry/saw.cgf", "rutina_rustyAxe", "0", "0"},
    {kCellarKeyClass, kCellarKeyName, "Old cellar passage key",
     "A heavy iron key that unlocks the ancient passage door in Kunz Klein's cellar.",
     "manmade/common_tools/keys_lockpicks/key_a.cgf", "key_general", "0.1", "0"},
    {kSilverBarClass, kSilverBarName, "Smuggled silver bar",
     "A cast bar of raw silver stamped at the Italian Court mint, worth fifty groschen.",
     "manmade/task_specific_props/metal_industry/silver/silver_rod_single.cgf", "poi_zasypanyDobrodruh_stolenSilver", "0.5", "500"},
    {"3c8a91e4-6b2d-5a47-8f13-9d0e2b4c6a81", "moonshine_silver_ore", "Chunk of silver ore",
     "A heavy lump of dark silver-bearing ore from the Kuttenberg shafts, veined with bright metal.",
     "manmade/common_furniture/sacks/sack_items/sack_items.cgf", "poi_zasypanyDobrodruh_stolenSilver", "0.8", "1800"},
    {"4d9b82f1-7c3e-5b58-9a24-8e1f3c5d7b92", "moonshine_grain_sack", "Sack of clean grain",
     "A woven sack of clean winnowed grain, dry and ready for the mill.",
     "manmade/common_furniture/sacks/sack_wearable.cgf", "foodInSack", "2.0", "120"},
};

namespace {

// A shipped item whose price a story wants otherwise: the row as item.xml has it, with the
// price changed. The loader's patch replaces a row whose Id it already knows (the log counts
// them: "lines added: 0, modified: 1"), so this is the way to change one attribute of the
// game's own thing without a second item for it. In the Stocks' chalice (notes.md 14 Oct
// 2026): 500 groschen, where the tables' loot_silverChalice is 65. The table's Price is in
// tenths of a groschen (the shipped Radzig's sword is Price 55877 and the inventory shows
// 5587.7; the chalice's own 650 shows 65), so the figure here is ten times the sum wanted:
// a Price of 500 showed as 50 (notes.md 14 Oct 2026, the second note).
struct RepricedItem {
    const char* guid;
    const char* row;  // the whole element, Id and all
};

const RepricedItem kRepricedItems[] = {
    {"6dc80a04-dad0-4259-a854-e085caa74cc1",
     "<MiscItem Type=\"5\" SubType=\"2\" IconId=\"loot_silverChalice\" UIInfo=\"ui_in_loot_silverChalice\" "
     "UIName=\"ui_nm_loot_silverChalice\" DisplayInShop=\"false\" "
     "Model=\"manmade/task_specific_props/religious/chalice_silver_a.cgf\" Weight=\"0.6\" Price=\"5000\" "
     "FadeCoef=\"1\" VisibilityCoef=\"0\" Id=\"6dc80a04-dad0-4259-a854-e085caa74cc1\" Name=\"loot_silverChalice\" />"},
};

std::vector<const RepricedItem*> repriced_items_used(const std::vector<Quest>& quests) {
    std::vector<const RepricedItem*> out;
    for (const RepricedItem& item : kRepricedItems) {
        for (const Quest& q : quests) {
            if (q.item_class == item.guid || q.carry_class == item.guid || q.keepsake_class == item.guid) {
                out.push_back(&item);
                break;
            }
        }
    }
    return out;
}

std::vector<const CustomItem*> custom_items_used(const std::vector<Quest>& quests) {
    std::vector<const CustomItem*> out;
    for (const CustomItem& item : kCustomItems) {
        if (std::string(kQaParcelClass) == item.guid) {
            out.push_back(&item);
            continue;
        }
        for (const Quest& q : quests) {
            if (q.item_class == item.guid || q.carry_class == item.guid || q.keepsake_class == item.guid ||
                q.reward_class.find(item.guid) != std::string::npos ||
                q.gift_classes.find(item.guid) != std::string::npos ||
                (q.has_search() && item.guid == std::string(kSearchMarkClass)) ||
                (q.has_inspect() && q.inspect_item == item.guid) ||
                (q.has_stakeout() && !q.stakeout_chair.empty() &&
                 (std::string(kChairMarkClass) == item.guid || std::string(kCellarKeyClass) == item.guid ||
                  std::string(kSilverBarClass) == item.guid)) ||
                (q.has_dice_debtor() &&
                 (std::string(kCharityParchmentClass) == item.guid ||
                  std::string(kCharityDiceWonClass) == item.guid ||
                  std::string(kCharityDiceLostClass) == item.guid ||
                  std::string(kCharityDiceLeftClass) == item.guid ||
                  std::string(kNicopolisCrossClass) == item.guid))) {
                out.push_back(&item);
                break;
            }
        }
    }
    return out;
}

}  // namespace

std::string item_ui_key(const std::string& modid, const std::string& name) {
    return "ui_nm_" + modid + "_" + name;
}

std::string item_info_key(const std::string& modid, const std::string& name) {
    return "ui_in_" + modid + "_" + name;
}

std::string letter_name(const Quest& quest) { return "letter_" + quest_node(quest.id); }

std::string letter_page_key(const std::string& modid, const Quest& quest) {
    return modid + "_" + letter_name(quest) + "_page";
}

std::string letter_class_prefix() { return "6d6f6f6e-7368-4c00-8"; }

std::string letter_class_suffix(const Quest& quest) {
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "-" + tail.substr(tail.size() - 12);
}

std::string letter_class(const Quest& quest, const std::string& wrote) {
    // A dictated letter's Document class for one combination of outcomes: the token's
    // shape under 4c (the letter L), with the three outcome digits in the fourth group
    // after the 8 -- "8023" is a hex group, since the digits are 0..3 -- so the Lua can
    // spell the class from the store's digits without a table (letterPrefix .. wrote ..
    // letterSuffix), and collides with nothing shipped or of ours.
    if (wrote.size() != static_cast<std::size_t>(Quest::kDictationParts)) {
        throw std::runtime_error("quest " + quest.id + " letter variant '" + wrote + "' is not " +
                                 std::to_string(Quest::kDictationParts) + " digits");
    }
    return letter_class_prefix() + wrote + letter_class_suffix(quest);
}

std::string letter_variant_name(const Quest& quest, const std::string& wrote) {
    return letter_name(quest) + "_" + wrote;
}

std::string letter_variant_page_key(const std::string& modid, const Quest& quest, const std::string& wrote) {
    return modid + "_" + letter_variant_name(quest, wrote) + "_page";
}

namespace {

// The shipped letters' page markup: one <paragraph> per paragraph, the text's newlines
// being the breaks (the whole is XML-escaped on the way into the table, as
// text_ui_items.xml carries it).
std::string page_markup(const std::string& text) {
    std::string out;
    std::string paragraph;
    auto flush = [&]() {
        std::size_t a = paragraph.find_first_not_of(" \t\r");
        if (a == std::string::npos) { paragraph.clear(); return; }
        std::size_t b = paragraph.find_last_not_of(" \t\r");
        if (!out.empty()) out += "\n";
        out += "<paragraph>" + paragraph.substr(a, b - a + 1) + "</paragraph>";
        paragraph.clear();
    };
    for (char c : text) {
        if (c == '\n') flush();
        else paragraph += c;
    }
    flush();
    return out;
}

}  // namespace

std::string letter_page(const Quest& quest) {
    return page_markup(with_holder_lines(quest).letter);
}

std::string emit_item_table(const std::string& modid, const std::vector<Quest>& quests,
                            const std::vector<Persona>& personas,
                            const std::vector<LocateSoul>& locate_souls,
                            const std::vector<QaNpc>& qa_npcs) {
    const std::vector<const CustomItem*> used = custom_items_used(quests);
    const std::vector<const RepricedItem*> repriced = repriced_items_used(quests);
    std::vector<const Quest*> letters, tokens, keys, papers, hails, follows, heads, clued, counsels;
    for (const Quest& q : quests) {
        if (q.has_document()) letters.push_back(&q);
        if (q.has_token()) tokens.push_back(&q);
        if (q.has_chest()) keys.push_back(&q);
        if (q.has_paper()) papers.push_back(&q);
        if (q.has_counsel()) counsels.push_back(&q);
        if (!q.hail.empty()) hails.push_back(&q);
        if (q.has_follow()) follows.push_back(&q);
        if (q.is_seek() && !q.clues.empty()) clued.push_back(&q);
    }
    // The giver's marker gate (emit.hpp giver_closed_class): two tokens per run, the head's.
    for (const QuestRun& run : quest_runs(quests)) heads.push_back(run.legs.front());
    // Nothing to write for a build with no quests and no beggar among its souls (a
    // beggar's thanks is a token of his own, no quest's: thanks_class).
    const bool beggars = std::any_of(personas.begin(), personas.end(), [](const Persona& p) { return p.beggar; });
    if (used.empty() && repriced.empty() && letters.empty() && tokens.empty() && keys.empty() && hails.empty() &&
        follows.empty() && heads.empty() && clued.empty() && counsels.empty() && !beggars && locate_souls.empty()) {
        return {};
    }
    // The shape of item__aux.xml and the other shipped fragments: the same root as
    // item.xml, and the engine merges the rows in ("Table 'item' is patched by ...").
    std::string s;
    s += "<?xml version=\"1.0\" encoding=\"us-ascii\"?>\r\n";
    s += "<database xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" name=\"barbora\" "
         "xsi:noNamespaceSchemaLocation=\"item.xsd\">\r\n";
    s += "\t<ItemClasses version=\"8\">\r\n";
    for (const CustomItem* item : used) {
        s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"" + xml_escape(item->icon) +
             "\" UIInfo=\"" + xml_escape(item_info_key(modid, item->name)) + "\" UIName=\"" +
             xml_escape(item_ui_key(modid, item->name)) + "\" PickpocketInPouch=\"true\" Model=\"" +
             xml_escape(item->model) + "\" Weight=\"" + item->weight + "\" Price=\"" + item->price +
             "\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" + xml_escape(item->guid) +
             "\" Name=\"" + xml_escape(std::string(modid) + "_" + item->name) + "\" />\r\n";
    }
    for (const RepricedItem* item : repriced) s += "\t\t" + std::string(item->row) + "\r\n";
    // One Document per letter, in the shape of the shipped ones (letter_huntsmanRenes,
    // zikmunduv_dopis): the folded-parchment model and the plain letter icon, Book as the
    // script so it opens as a page, and DocumentContent naming the localisation row that
    // is the page itself. Not IsQuestItem: the Lua's inventory:CreateItem makes nothing of
    // a class so marked (measured on the Windows laptop -- the same row with and without the attribute,
    // count 0 -> 0 and 0 -> 1; the shipped quest letters that carry it are put in the
    // inventory by the quest graph, not by script), so the letter is an ordinary document
    // that can be sold or dropped, and the writer's keep row is what a lost letter costs.
    // The Id is the generator's letter_class guid, from npc_quest.item_class. An ambush's
    // directions and a buy's charm are the same Document under another page: a scrap of
    // directions takes the shipped map icon (the hand-drawn ways the game's own quests
    // give out carry map_book), a charm the page-of-rhyme one (pocestny_bookPageRhyme).
    // A dictated letter (npcdb.hpp, dictate) is one Document per combination of what Henry
    // wrote, under letter_class, each with its own page; the generator's class is not used,
    // since no letter of that text is ever made.
    auto document = [&](const Quest& q, const char* icon, const std::string& name, const std::string& id,
                        const std::string& page_key) {
        s += "\t\t<Document Type=\"5\" IconId=\"" + std::string(icon) + "\" UIInfo=\"" +
             xml_escape(item_info_key(modid, name)) + "\" UIName=\"" +
             xml_escape(item_ui_key(modid, name)) + "\" PickpocketInPouch=\"true\" "
             "Model=\"characters/assets/parchment_folded/parchment_folded.cdf\" EntityScript=\"Book\" "
             "Weight=\"0\" Price=\"5\" FadeCoef=\"1.333333\" VisibilityCoef=\"1\" Id=\"" +
             xml_escape(id) + "\" Name=\"" + xml_escape(modid + "_" + name) + "\">\r\n";
        s += "\t\t\t<DocumentContent Parts=\"" + xml_escape(page_key) + "\" />\r\n";
        s += "\t\t</Document>\r\n";
        (void)q;
    };
    for (const Quest* q : letters) {
        const char* icon = q->is_ambush() ? "map_book" : q->is_buy() ? "pocestny_bookPageRhyme" : "letter_simple";
        if (q->has_dictation()) {
            for (const std::string& wrote : q->dictation_variants()) {
                document(*q, icon, letter_variant_name(*q, wrote), letter_class(*q, wrote),
                         letter_variant_page_key(modid, *q, wrote));
            }
            continue;
        }
        document(*q, icon, letter_name(*q), q->item_class, letter_page_key(modid, *q));
    }
    // One token per pray: a weightless, priceless misc item in the saw's shape, made in the
    // player's pocket by the Lua when Henry has knelt and deleted a moment later, so it is
    // never seen; the graph's ItemDescriptorTrigger is what it is for.
    auto token_row = [&](const std::string& name, const std::string& id) {
        s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
             xml_escape(item_info_key(modid, name)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, name)) +
             "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
             "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" +
             xml_escape(id) + "\" Name=\"" + xml_escape(modid + "_" + name) + "\" />\r\n";
    };
    for (const Quest* q : tokens) {
        token_row(token_name(*q), token_class(*q));
        // A duel's second token, the man cowed (emit.hpp cowed_class).
        if (q->has_duel_cowed()) token_row(cowed_name(*q), cowed_class(*q));
        // And its third, the men made and the brawl loosed after the taunt (sprung_class).
        if (q->has_duel_taunt()) token_row(sprung_name(*q), sprung_class(*q));
    }
    // A duel taken up at an earlier scene's door (door_accept_class): every duel has the
    // token and the trigger, whether or not a holder's menu offers it. And a deliver's
    // warning promised and given (warn_class, warned_off_class).
    for (const Quest& q : quests) {
        if (q.is_duel()) token_row(door_accept_name(q), door_accept_class(q));
        if (q.has_yard()) token_row(yard_name(q), yard_class(q));
        if (q.has_warn()) {
            token_row(warn_name(q), warn_class(q));
            token_row(warned_off_name(q), warned_off_class(q));
        }
    }
    // One key per chest: the shipped chest keys' row (poi_vuzVJezirku_key: Type 4, the
    // general key icon and model), under the quest's own key class, which the Lua's Stash
    // is keyed to (behaviors.md §6.3). Made in Henry's pocket by the helper's key row.
    for (const Quest* q : keys) {
        const std::string name = key_name(*q);
        s += "\t\t<MiscItem Type=\"4\" IconId=\"key_general\" UIInfo=\"" + xml_escape(item_info_key(modid, name)) +
             "\" UIName=\"" + xml_escape(item_ui_key(modid, name)) +
             "\" PickpocketInPouch=\"true\" Model=\"manmade/common_tools/keys_lockpicks/key_a\" "
             "Weight=\"0\" Price=\"0\" FadeCoef=\"1\" VisibilityCoef=\"1\" Id=\"" + xml_escape(key_class(*q)) +
             "\" Name=\"" + xml_escape(modid + "_" + name) + "\" />\r\n";
        // And the chest's taken token, the pray token's row under its own class: made in
        // Henry's pocket by the watch when the thing has left the chest, and gone a moment
        // later.
        const std::string taken = taken_name(*q);
        s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
             xml_escape(item_info_key(modid, taken)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, taken)) +
             "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
             "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" +
             xml_escape(taken_class(*q)) + "\" Name=\"" + xml_escape(modid + "_" + taken) + "\" />\r\n";
        // And the paper's read token (read_class), the same row again: made by the graph as
        // Henry closes the paper, found and taken away by the watch.
        if (q->has_paper_read()) {
            const std::string read = read_name(*q);
            s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
                 xml_escape(item_info_key(modid, read)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, read)) +
                 "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
                 "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" +
                 xml_escape(read_class(*q)) + "\" Name=\"" + xml_escape(modid + "_" + read) + "\" />\r\n";
        }
    }
    // The token of each line Henry says to himself (emit.hpp, SelfLine): the same row under
    // the line's own class, made by the Lua's SelfTalk and gone a moment later.
    for (const Quest& q : quests) {
        for (const SelfLine& line : self_lines(q)) {
            const std::string name = self_name(q, line);
            s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
                 xml_escape(item_info_key(modid, name)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, name)) +
                 "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
                 "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" +
                 xml_escape(self_class(q, line.slot)) + "\" Name=\"" + xml_escape(modid + "_" + name) + "\" />\r\n";
        }
    }
    // The tokens of the mod's other bubbles (emit.hpp, street_class and thanks_class): a
    // holder's row said in the street, one per street night, and a beggar's thanks, one
    // per beggar, which are no quest's. The beggars' rows share one name and one line of
    // info (item_localization), there being nothing to tell them apart by in a pocket.
    {
        struct Bubble {
            std::string name, cls, ui;
        };
        std::vector<Bubble> bubbles;
        for (const Quest& q : quests) {
            if (has_street_line(q)) bubbles.push_back({street_name(q), street_class(q), street_name(q)});
        }
        for (const Persona& p : personas) {
            if (p.beggar) bubbles.push_back({thanks_name(p), thanks_class(p), "thanks"});
        }
        for (std::size_t si = 0; si < kKuttenbergStallHails.size(); ++si) {
            const auto& st = kKuttenbergStallHails[si];
            for (std::size_t v = 0; v < st.lines.size(); ++v) {
                bubbles.push_back({stall_hail_name(st.soul_name, v), stall_hail_class(si, v), "stall_hail"});
            }
        }
        for (const Bubble& b : bubbles) {
            s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
                 xml_escape(item_info_key(modid, b.ui)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, b.ui)) +
                 "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
                 "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" + xml_escape(b.cls) +
                 "\" Name=\"" + xml_escape(modid + "_" + b.name) + "\" />\r\n";
        }
    }
    // A hail's token: the pray token's row under the hail's class, made in Henry's pocket
    // by the watch as the giver shouts and gone a moment later (emit.hpp, hail_class).
    for (const Quest* q : hails) {
        const std::string name = hail_name(*q);
        s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
             xml_escape(item_info_key(modid, name)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, name)) +
             "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
             "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" +
             xml_escape(hail_class(*q)) + "\" Name=\"" + xml_escape(modid + "_" + name) + "\" />\r\n";
    }
    // A followed night's token: the same row under the follow class, made by the Lua when
    // it judges the holder's sighting of Henry to be the walk home (GraphSaid) and gone a
    // moment later (emit.hpp, follow_class).
    for (const Quest* q : follows) {
        const std::string name = follow_name(*q);
        s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
             xml_escape(item_info_key(modid, name)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, name)) +
             "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
             "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" +
             xml_escape(follow_class(*q)) + "\" Name=\"" + xml_escape(modid + "_" + name) + "\" />\r\n";
        // And the night's marker on him and off again (emit.hpp, mark_shown_class): two more
        // of the same row, made by the Lua as his hours come and go.
        // And the look hint up and down (emit.hpp, look_on_class): two more again.
        for (int i = 0; i < 4; ++i) {
            const std::string mname = i == 0 ? mark_shown_name(*q) : i == 1 ? mark_hidden_name(*q)
                                    : i == 2 ? look_on_name(*q) : look_off_name(*q);
            const std::string mclass = i == 0 ? mark_shown_class(*q) : i == 1 ? mark_hidden_class(*q)
                                     : i == 2 ? look_on_class(*q) : look_off_class(*q);
            s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
                 xml_escape(item_info_key(modid, mname)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, mname)) +
                 "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
                 "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" +
                 xml_escape(mclass) + "\" Name=\"" + xml_escape(modid + "_" + mname) + "\" />\r\n";
        }
    }
    // The giver's marker gate: the closed and open tokens, the same row under the head's
    // two classes, made by the Lua's WatchGiver as the giver steps in and out of where
    // Henry may not go (emit.hpp, giver_closed_class).
    for (const Quest* q : heads) {
        for (int i = 0; i < 3; ++i) {
            // And a link's open token (link_open_class), on a head that follows another scene.
            if (i == 2 && !q->is_link()) continue;
            const std::string gname = i == 0 ? giver_closed_name(*q) : i == 1 ? giver_open_name(*q) : link_open_name(*q);
            const std::string gclass = i == 0 ? giver_closed_class(*q) : i == 1 ? giver_open_class(*q) : link_open_class(*q);
            s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
                 xml_escape(item_info_key(modid, gname)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, gname)) +
                 "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
                 "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" +
                 xml_escape(gclass) + "\" Name=\"" + xml_escape(modid + "_" + gname) + "\" />\r\n";
        }
    }
    // A seek's clue-holders' asked tokens: the same row under each holder's class, made by
    // the Lua on the app's `clue` at that holder and gone a moment later (emit.hpp clue_class).
    // With them each holder's shown and hidden tokens (WatchClues; emit.hpp
    // clue_shown_class) and, where there is a place to search, the one token that opens it.
    for (const Quest* q : clued) {
        std::vector<std::pair<std::string, std::string>> tokens;
        for (std::size_t i = 1; i <= q->clues.size(); ++i) {
            tokens.emplace_back(clue_name(*q, i), clue_class(*q, i));
            tokens.emplace_back(clue_shown_name(*q, i), clue_shown_class(*q, i));
            tokens.emplace_back(clue_hidden_name(*q, i), clue_hidden_class(*q, i));
        }
        if (q->has_search()) tokens.emplace_back(search_name(*q), search_class(*q));
        for (const auto& [cname, cls] : tokens) {
            s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
                 xml_escape(item_info_key(modid, cname)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, cname)) +
                 "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
                 "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" + xml_escape(cls) +
                 "\" Name=\"" + xml_escape(modid + "_" + cname) + "\" />\r\n";
        }
    }
    for (const Quest& q : quests) {
        if (!q.has_inspect()) continue;
        std::vector<std::pair<std::string, std::string>> itoks = {{inspect_name(q), inspect_class(q)}};
        if (!q.has_follow()) {
            itoks.emplace_back(look_on_name(q), look_on_class(q));
            itoks.emplace_back(mark_shown_name(q), mark_shown_class(q));
            itoks.emplace_back(look_off_name(q), look_off_class(q));
        }
        for (const auto& [cname, cls] : itoks) {
            s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
                 xml_escape(item_info_key(modid, cname)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, cname)) +
                 "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
                 "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" + xml_escape(cls) +
                 "\" Name=\"" + xml_escape(modid + "_" + cname) + "\" />\r\n";
        }
    }
    for (const Quest& q : quests) {
        if (!q.has_stakeout() || q.has_follow()) continue;
        for (int i = 0; i < 2; ++i) {
            const std::string cname = i == 0 ? look_on_name(q) : look_off_name(q);
            const std::string cls = i == 0 ? look_on_class(q) : look_off_class(q);
            s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
                 xml_escape(item_info_key(modid, cname)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, cname)) +
                 "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
                 "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" + xml_escape(cls) +
                 "\" Name=\"" + xml_escape(modid + "_" + cname) + "\" />\r\n";
        }
    }
    for (const Quest& q : quests) {
        if (!q.has_stakeout()) continue;
        for (const auto& [cname, cls] : std::vector<std::pair<std::string, std::string>>{
                 {stakeout_denied_name(q), stakeout_denied_class(q)},
                 {stakeout_caught_name(q), stakeout_caught_class(q)}}) {
            s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
                 xml_escape(item_info_key(modid, cname)) + "\" UIName=\"" + xml_escape(item_ui_key(modid, cname)) +
                 "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
                 "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" + xml_escape(cls) +
                 "\" Name=\"" + xml_escape(modid + "_" + cname) + "\" />\r\n";
        }
    }
    // The counsel's notes (bugs.txt 19 Nov 2026): a Document of the letters' shape, made in
    // Henry's pocket by the Lua as the counsel's talk ends (QuestCounsel), its page the
    // answer written down; worth nothing, and his to keep or lose.
    for (const Quest* q : counsels) {
        const std::string name = counsel_notes_name(*q);
        s += "\t\t<Document Type=\"5\" IconId=\"letter_simple\" UIInfo=\"" + xml_escape(item_info_key(modid, name)) +
             "\" UIName=\"" + xml_escape(item_ui_key(modid, name)) + "\" PickpocketInPouch=\"true\" "
             "Model=\"characters/assets/parchment_folded/parchment_folded.cdf\" EntityScript=\"Book\" "
             "Weight=\"0\" Price=\"0\" FadeCoef=\"1.333333\" VisibilityCoef=\"1\" Id=\"" +
             xml_escape(counsel_notes_class(*q)) + "\" Name=\"" + xml_escape(modid + "_" + name) + "\">\r\n";
        s += "\t\t\t<DocumentContent Parts=\"" + xml_escape(counsel_notes_page_key(modid, *q)) + "\" />\r\n";
        s += "\t\t</Document>\r\n";
    }
    // A chest's paper: a Document of the letters' shape (a loose sheet rather than a folded
    // one), laid in the chest beside the thing by the watch, and worth nothing.
    for (const Quest* q : papers) {
        const std::string name = paper_name(*q);
        s += "\t\t<Document Type=\"5\" IconId=\"letter_simple\" UIInfo=\"" + xml_escape(item_info_key(modid, name)) +
             "\" UIName=\"" + xml_escape(item_ui_key(modid, name)) + "\" PickpocketInPouch=\"true\" "
             "Model=\"characters/assets/parchment_folded/parchment_folded.cdf\" EntityScript=\"Book\" "
             "Weight=\"0\" Price=\"0\" FadeCoef=\"1.333333\" VisibilityCoef=\"1\" Id=\"" +
             xml_escape(paper_class(*q)) + "\" Name=\"" + xml_escape(modid + "_" + name) + "\">\r\n";
        s += "\t\t\t<DocumentContent Parts=\"" + xml_escape(paper_page_key(modid, *q)) + "\" />\r\n";
        s += "\t\t</Document>\r\n";
    }
    // Legacy @locate ground pin / shown / hidden rows (kept for save compatibility) plus
    // the sharded SoulAsset 2D mux pocket tokens (locate_clear, 64 slots, per-level shards).
    s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"egg\" UIInfo=\"" +
         xml_escape(item_info_key(modid, kLocatePinName)) + "\" UIName=\"" +
         xml_escape(item_ui_key(modid, kLocatePinName)) +
         "\" PickpocketInPouch=\"true\" Model=\"manmade/food/food/egg.cgf\" Weight=\"0\" Price=\"0\" "
         "FadeCoef=\"1\" VisibilityCoef=\"0\" Id=\"" + std::string(kLocatePinClass) + "\" Name=\"" +
         xml_escape(modid + "_" + kLocatePinName) + "\" />\r\n";
    auto emit_locate_token_row = [&](const std::string& lname, const std::string& lcls, const char* ui_key_stem) {
        s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"rutina_rustyAxe\" UIInfo=\"" +
             xml_escape(item_info_key(modid, ui_key_stem)) + "\" UIName=\"" +
             xml_escape(item_ui_key(modid, ui_key_stem)) +
             "\" PickpocketInPouch=\"true\" Model=\"manmade/task_specific_props/wood_industry/carpentry/saw.cgf\" "
             "Weight=\"0\" Price=\"0\" FadeCoef=\"3.174603\" VisibilityCoef=\"1\" Id=\"" + xml_escape(lcls) +
             "\" Name=\"" + xml_escape(modid + "_" + lname) + "\" />\r\n";
    };
    emit_locate_token_row(kLocateShownName, kLocateShownClass, kLocateShownName);
    emit_locate_token_row(kLocateHiddenName, kLocateHiddenClass, kLocateHiddenName);
    emit_locate_token_row(kLocateClearName, kLocateClearClass, kLocateHiddenName);
    emit_locate_token_row(kQaFavorClearName, kQaFavorClearClass, kLocateHiddenName);
    emit_locate_token_row("qa_act_open", kQaActOpenClass, kLocateShownName);
    emit_locate_token_row("qa_act_ready", kQaActReadyClass, kLocateShownName);
    emit_locate_token_row("qa_act_done", kQaActDoneClass, kLocateHiddenName);
    emit_locate_token_row("qa_act_fail", kQaActFailClass, kLocateHiddenName);
    emit_locate_token_row("stick_bark", kStickBarkClass, kLocateShownName);
    emit_locate_token_row("dance_music", kDanceMusicClass, kLocateShownName);
    for (const QaNpc& q : qa_npcs) {
        if (!qa_has_quest(q)) continue;
        emit_locate_token_row(qa_npc_sel_name(q.id), qa_npc_sel_class(q.id), kLocateShownName);
        if (qa_npc_needs_pin(q)) {
            s += "\t\t<MiscItem Type=\"5\" SubType=\"0\" IconId=\"egg\" UIInfo=\"" +
                 xml_escape(item_info_key(modid, kLocatePinName)) + "\" UIName=\"" +
                 xml_escape(item_ui_key(modid, kLocatePinName)) +
                 "\" PickpocketInPouch=\"true\" Model=\"manmade/food/food/egg.cgf\" Weight=\"0\" Price=\"0\" "
                 "FadeCoef=\"1\" VisibilityCoef=\"0\" Id=\"" + qa_npc_pin_class(q.id) + "\" Name=\"" +
                 xml_escape(modid + "_" + qa_npc_pin_name(q.id)) + "\" />\r\n";
        }
    }
    if (!locate_souls.empty()) {
        for (std::size_t sl = 0; sl < kLocateShardSize; ++sl) {
            emit_locate_token_row(locate_slot_name(sl), locate_slot_class(sl), kLocateShownName);
        }
        for (const char* lvl : kLevels) {
            const std::size_t n_shards = locate_shard_count(locate_souls, lvl);
            for (std::size_t sh = 0; sh < n_shards; ++sh) {
                emit_locate_token_row(locate_shard_name(lvl, sh), locate_shard_class(lvl, sh), kLocateShownName);
            }
        }
    }
    s += "\t</ItemClasses>\r\n";
    s += "</database>\r\n";
    return s;
}

std::vector<std::pair<std::string, std::string>> item_localization(const std::string& modid,
                                                                   const std::vector<Quest>& quests) {
    std::vector<std::pair<std::string, std::string>> rows;
    for (const CustomItem* item : custom_items_used(quests)) {
        rows.emplace_back(item_ui_key(modid, item->name), item->ui_name);
        rows.emplace_back(item_info_key(modid, item->name), item->ui_info);
    }
    for (const Quest& q : quests) {
        if (!q.has_document()) continue;
        const std::string name = letter_name(q);
        if (q.is_ambush()) {
            rows.emplace_back(item_ui_key(modid, name), "Directions");
            rows.emplace_back(item_info_key(modid, name),
                              "A way to somebody, scrawled by " + q.target_name + " for " + q.giver_name + "'s sake.");
        } else if (q.is_buy()) {
            rows.emplace_back(item_ui_key(modid, name), "Charm");
            rows.emplace_back(item_info_key(modid, name),
                              "A scrap of writing from " + q.target_name + ", to be carried against a curse. "
                              "Whether it does anything is not written on it.");
        } else if (q.has_dictation()) {
            // One row set per combination; the words are Henry's hand, and the info says so.
            for (const std::string& wrote : q.dictation_variants()) {
                const std::string variant = letter_variant_name(q, wrote);
                rows.emplace_back(item_ui_key(modid, variant), "Letter to " + q.target_name);
                rows.emplace_back(item_info_key(modid, variant),
                                  "A folded letter, sealed, from " + q.giver_name + " to " + q.target_name +
                                      ", written in Henry's hand at " + q.giver_name + "'s dictation.");
                rows.emplace_back(letter_variant_page_key(modid, q, wrote), page_markup(q.dictated_letter(wrote)));
            }
            continue;
        } else {
            rows.emplace_back(item_ui_key(modid, name), "Letter to " + q.target_name);
            rows.emplace_back(item_info_key(modid, name),
                              "A folded letter, sealed, from " + q.giver_name + " to " + q.target_name + ".");
        }
        rows.emplace_back(letter_page_key(modid, q), letter_page(q));
    }
    for (const Quest& q : quests) {
        if (!q.has_token()) continue;
        if (q.is_pray()) {
            rows.emplace_back(item_ui_key(modid, token_name(q)), "A prayer said");
            rows.emplace_back(item_info_key(modid, token_name(q)), "A prayer said for " + q.giver_name + ".");
        } else if (q.is_return()) {
            rows.emplace_back(item_ui_key(modid, token_name(q)), "A thing put back");
            rows.emplace_back(item_info_key(modid, token_name(q)), "A thing put back for " + q.giver_name + ".");
        } else if (q.is_seek()) {
            rows.emplace_back(item_ui_key(modid, token_name(q)), "A " + q.item_name + " found");
            rows.emplace_back(item_info_key(modid, token_name(q)), q.giver_name + "'s " + q.item_name + ", found.");
        } else if (q.is_ambush()) {
            rows.emplace_back(item_ui_key(modid, token_name(q)), "A trap sprung");
            rows.emplace_back(item_info_key(modid, token_name(q)), "A trap walked into for " + q.giver_name + ".");
        } else if (q.is_duel()) {
            rows.emplace_back(item_ui_key(modid, token_name(q)), "A duel begun");
            rows.emplace_back(item_info_key(modid, token_name(q)), q.giver_name + "'s duel, and his friends behind Henry.");
            if (q.has_duel_cowed()) {
                rows.emplace_back(item_ui_key(modid, cowed_name(q)), "A man cowed");
                rows.emplace_back(item_info_key(modid, cowed_name(q)), q.giver_name + "'s friends down, and him begging.");
            }
            if (q.has_duel_taunt()) {
                rows.emplace_back(item_ui_key(modid, sprung_name(q)), "A duel sprung");
                rows.emplace_back(item_info_key(modid, sprung_name(q)), q.giver_name + "'s word said, and his friends loosed.");
            }
            if (q.has_yard()) {
                rows.emplace_back(item_ui_key(modid, yard_name(q)), "A yard gone to");
                rows.emplace_back(item_info_key(modid, yard_name(q)), q.giver_name + " waits in the yard from here.");
            }
        } else if (q.has_helper()) {
            rows.emplace_back(item_ui_key(modid, token_name(q)), "A name given");
            rows.emplace_back(item_info_key(modid, token_name(q)), q.giver_name + " named " + q.helper_name + ".");
        } else if (q.has_written_log()) {
            rows.emplace_back(item_ui_key(modid, token_name(q)), "A letter written");
            rows.emplace_back(item_info_key(modid, token_name(q)), q.giver_name + "'s words, in Henry's hand.");
        } else {
            rows.emplace_back(item_ui_key(modid, token_name(q)), "A thing left");
            rows.emplace_back(item_info_key(modid, token_name(q)), "A thing left for " + q.giver_name + ".");
        }
    }
    // A duel taken up at the door, and a warning promised and given (emit_item_table).
    for (const Quest& q : quests) {
        if (q.is_duel()) {
            rows.emplace_back(item_ui_key(modid, door_accept_name(q)), "A duel taken up");
            rows.emplace_back(item_info_key(modid, door_accept_name(q)), q.giver_name + "'s challenge, taken up at his door.");
        }
        if (q.has_warn()) {
            rows.emplace_back(item_ui_key(modid, warn_name(q)), "A warning promised");
            rows.emplace_back(item_info_key(modid, warn_name(q)), "Henry promised " + q.giver_name + " a word with " + q.warn_name + ".");
            rows.emplace_back(item_ui_key(modid, warned_off_name(q)), "A warning given");
            rows.emplace_back(item_info_key(modid, warned_off_name(q)), q.warn_name + " has had Henry's word.");
        }
    }
    for (const Quest& q : quests) {
        if (q.hail.empty()) continue;
        rows.emplace_back(item_ui_key(modid, hail_name(q)), "A shout");
        rows.emplace_back(item_info_key(modid, hail_name(q)), q.giver_name + " called Henry over.");
    }
    for (const Quest& q : quests) {
        if (!has_street_line(q)) continue;
        rows.emplace_back(item_ui_key(modid, street_name(q)), "A word in the street");
        rows.emplace_back(item_info_key(modid, street_name(q)), q.target_name + " spoke to Henry in the street.");
    }
    // One name and one line for every beggar's token (emit_item_table).
    rows.emplace_back(item_ui_key(modid, "thanks"), "A beggar's thanks");
    rows.emplace_back(item_info_key(modid, "thanks"), "A beggar thanked Henry for a garment.");
    rows.emplace_back(item_ui_key(modid, kLocatePinName), "Waymark");
    rows.emplace_back(item_info_key(modid, kLocatePinName), "Where someone pointed Henry.");
    rows.emplace_back(item_ui_key(modid, kLocateShownName), "Directions given");
    rows.emplace_back(item_info_key(modid, kLocateShownName), "Someone pointed Henry the way.");
    rows.emplace_back(item_ui_key(modid, kLocateHiddenName), "Person found");
    rows.emplace_back(item_info_key(modid, kLocateHiddenName), "Henry found who he was looking for.");
    // And the thanks itself, for its bubble (emit_thanks_dialogue).
    rows.emplace_back(thanks_key(modid), kAlmsClothesThanks);
    // Prototype: Kuttenberg outdoor stall-holder hail tokens & bubble lines.
    rows.emplace_back(item_ui_key(modid, "stall_hail"), "A stall holder's cry");
    rows.emplace_back(item_info_key(modid, "stall_hail"), "A Kuttenberg stall holder hailed Henry.");
    for (const auto& st : kKuttenbergStallHails) {
        for (std::size_t v = 0; v < st.lines.size(); ++v) {
            rows.emplace_back(stall_hail_key(modid, st.soul_name, v), st.lines[v]);
        }
    }
    for (const Quest& q : quests) {
        for (const SelfLine& line : self_lines(q)) {
            rows.emplace_back(item_ui_key(modid, self_name(q, line)), "A thought");
            rows.emplace_back(item_info_key(modid, self_name(q, line)), "Henry said something to himself.");
        }
    }
    for (const Quest& q : quests) {
        if (!q.has_follow()) continue;
        rows.emplace_back(item_ui_key(modid, follow_name(q)), "A glance back");
        rows.emplace_back(item_info_key(modid, follow_name(q)), q.target_name + " turned and saw Henry behind him.");
        rows.emplace_back(item_ui_key(modid, mark_shown_name(q)), "A night's watch");
        rows.emplace_back(item_info_key(modid, mark_shown_name(q)), q.target_name + " is on his way for the night.");
        rows.emplace_back(item_ui_key(modid, mark_hidden_name(q)), "A night's end");
        rows.emplace_back(item_info_key(modid, mark_hidden_name(q)), q.target_name + "'s night is not to be watched.");
        rows.emplace_back(item_ui_key(modid, look_on_name(q)), "A man ahead");
        rows.emplace_back(item_info_key(modid, look_on_name(q)), q.target_name + " is in sight on his way.");
        rows.emplace_back(item_ui_key(modid, look_off_name(q)), "A man lost");
        rows.emplace_back(item_info_key(modid, look_off_name(q)), q.target_name + " is not being followed.");
    }
    for (const Quest& q : quests) {
        if (!q.is_seek()) continue;
        for (std::size_t i = 1; i <= q.clues.size(); ++i) {
            rows.emplace_back(item_ui_key(modid, clue_name(q, i)), "A neighbour asked");
            rows.emplace_back(item_info_key(modid, clue_name(q, i)),
                              q.clues[i - 1].name + " was asked about " + q.giver_name + "'s " + q.item_name + ".");
            rows.emplace_back(item_ui_key(modid, clue_shown_name(q, i)), "A neighbour in the open");
            rows.emplace_back(item_info_key(modid, clue_shown_name(q, i)),
                              q.clues[i - 1].name + " is where Henry may go to her.");
            rows.emplace_back(item_ui_key(modid, clue_hidden_name(q, i)), "A neighbour's door closed");
            rows.emplace_back(item_info_key(modid, clue_hidden_name(q, i)),
                              q.clues[i - 1].name + " is where Henry may not follow.");
        }
        if (q.has_search()) {
            rows.emplace_back(item_ui_key(modid, search_name(q)), "A place to search");
            rows.emplace_back(item_info_key(modid, search_name(q)),
                              "A neighbour has said where " + q.giver_name + "'s " + q.item_name + " may be.");
        }
    }
    for (const QuestRun& run : quest_runs(quests)) {
        const Quest& q = *run.legs.front();
        rows.emplace_back(item_ui_key(modid, giver_closed_name(q)), "A door closed");
        rows.emplace_back(item_info_key(modid, giver_closed_name(q)), q.giver_name + " is somewhere Henry may not go.");
        rows.emplace_back(item_ui_key(modid, giver_open_name(q)), "A door open");
        rows.emplace_back(item_info_key(modid, giver_open_name(q)), q.giver_name + " is out where Henry may come.");
    }
    for (const Quest& q : quests) {
        if (!q.has_chest()) continue;
        rows.emplace_back(item_ui_key(modid, key_name(q)), "Key to " + q.target_name + "'s chest");
        rows.emplace_back(item_info_key(modid, key_name(q)),
                          "A small iron key on a cord, to the heavy chest in " + q.target_name + "'s room.");
        rows.emplace_back(item_ui_key(modid, taken_name(q)), "A thing taken");
        rows.emplace_back(item_info_key(modid, taken_name(q)),
                          "The " + q.item_name + " out of " + q.target_name + "'s chest.");
        if (q.has_paper()) {
            const std::string name = q.chest_paper_name.empty() ? "A sheet of names" : q.chest_paper_name;
            rows.emplace_back(item_ui_key(modid, paper_name(q)), name);
            rows.emplace_back(item_info_key(modid, paper_name(q)),
                              "A loose sheet from the bottom of " + q.target_name + "'s chest, closely written.");
            rows.emplace_back(paper_page_key(modid, q), page_markup(q.chest_paper));
            if (q.has_paper_read()) {
                rows.emplace_back(item_ui_key(modid, read_name(q)), "A paper read");
                rows.emplace_back(item_info_key(modid, read_name(q)),
                                  "Henry has read the sheet out of " + q.target_name + "'s chest.");
            }
        }
    }
    for (const Quest& raw : quests) {
        if (!raw.has_counsel()) continue;
        const Quest q = with_holder_lines(raw);
        rows.emplace_back(item_ui_key(modid, counsel_notes_name(q)), q.counsel_notes_name);
        rows.emplace_back(item_info_key(modid, counsel_notes_name(q)),
                          "What " + q.counsel_name + " had to say on the matter, written down for Henry to " +
                              "read again.");
        rows.emplace_back(counsel_notes_page_key(modid, q), page_markup(q.counsel_notes));
    }
    return rows;
}


}  // namespace kcd2
