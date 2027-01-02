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

std::vector<std::string> quest_commands(const Quest& quest) {
    // accept and the plain complete first, in the order the codes were always dealt, then
    // a complete for each way the journal has its own line for. The Lua picks among the
    // completes by how the handover went and falls back to the plain one.
    std::vector<std::string> out = {"accept", "complete"};
    for (const std::string& how : quest.resolutions()) out.push_back("complete_" + how);
    // An ask whose word is carried on has a beat between the telling and the end: the
    // giver told and paid, Henry sent on (the objective's update and the last objective).
    if (quest.carries_on()) out.push_back("onward");
    // An ask with a fall has one too: the giver told, the morning's meeting arranged
    // (the fetch done, the arranged objective opened; Quest::has_fall).
    // And the errand given up to the giver's face (the app's give-up row, notes.md 13 Oct
    // 2026): the quest fails in the book with its own Canceled line, nothing is paid.
    out.push_back("abandon");
    return out;
}

std::vector<QuestBeat> quest_beats(const std::vector<Quest>& quests) {
    std::vector<QuestBeat> out;
    int code = 1;
    for (const Quest& q : quests) {
        for (const std::string& command : quest_commands(q)) {
            out.push_back({q.id, command, code++});
        }
    }
    return out;
}

std::string quest_flag_variable(const std::string& modid, const std::string& quest_id,
                                const std::string& flag) {
    require_identifier(flag, "quest flag");
    return modid + "_" + quest_node(quest_id) + "_" + flag;
}

std::string objective_type(const std::string& quest_id) {
    return holder_metarole(quest_id) + "_FETCH";
}

// Whether the quest has a moment in the middle that sends Henry back to the giver, and so
// a second objective saying so: the one told, seen, beaten, prayed for, put down, or the
// last of the visits. The graph and the localization both ask this, so they agree.
bool quest_returns(const Quest& quest) {
    if (quest.is_mind()) return quest.count > 0 && !quest.log_check[0].empty();
    if (quest.is_ask() || quest.is_ambush()) return !quest.log_told.empty();
    if (quest.is_travel()) return !quest.log_seen.empty();
    if (quest.is_beat()) return !quest.log_beaten.empty();
    if (quest.is_pray()) return !quest.log_prayed.empty();
    if (quest.is_spot()) return !quest.log_left.empty();
    if (quest.is_seek()) return !quest.log_found.empty();
    // A retrieve or a buy: the holder's handover is the mid-moment (notes.md, 5 Oct
    // 2026 -- Father Nicholas gave the hood and the journal still said fetch it). A
    // deliver's the same, the other way round: the receiver has taken the letter (notes.md,
    // 9 Oct 2026 -- Holy Jest delivered and "Deliver the letter" still open).
    if (quest.is_retrieve() || quest.is_buy() || quest.is_deliver()) return quest.has_holder();
    // A find: the count in Henry's pocket (the ItemDescriptorTrigger's target amount;
    // notes.md 6 Oct 2026 -- five marigolds picked and the book still said bring them).
    if (quest.is_find()) return quest.count > 0;
    return false;
}

// A 0..1 item health as the XML and the Lua write it: "0.9", not "0.900000".
std::string health_text(double h) {
    char buf[32];
    std::snprintf(buf, sizeof buf, "%.3g", h);
    return buf;
}

std::string gathered_log(const Quest& quest) {
    const std::string thing = quest.item_name.empty() ? "what was asked for" : quest.item_name;
    return "I have the " + thing + " " + quest.giver_name + " asked for. Time to take them back.";
}

std::string handed_log(const Quest& quest) {
    std::string thing = quest.item_name;
    if (thing.empty()) {
        thing = "what I came for";
    } else if (thing.compare(0, 4, "the ") != 0 && thing.compare(0, 2, "a ") != 0 &&
               thing.compare(0, 3, "an ") != 0) {
        thing = "the " + thing;
    }
    // A deliver's handover runs the other way: the thing (or the word) went to the one it
    // was for, and the giver is owed the news (notes.md, 9 Oct 2026 -- Holy Jest's letter
    // given at Sedletz and "Deliver the letter" still standing in the book).
    if (quest.is_deliver()) {
        return (quest.carries_word() ? "I gave " + quest.target_name + " " + quest.giver_name + "'s message."
                                     : "I handed " + thing + " to " + quest.target_name + ".") +
               " " + quest.giver_name + " will want to hear it.";
    }
    return "I have " + thing + " from " + quest.target_name + ". I should take it back to " +
           quest.giver_name + ".";
}

// A beat's man talked round (the holder menu's handover port: persuaded, threatened or
// paid), the journal's Updated line with the marker back on the giver; the written
// `log_yielded` where there is one, else the plain word.
std::string yielded_log(const Quest& quest) {
    if (!quest.log_yielded.empty()) return quest.log_yielded;
    return quest.target_name + " gave way without a blow and agreed to make it right. " + quest.giver_name +
           " should hear of it.";
}

// The opening of every menu of ours the player starts (the holder's, the onward
// receiver's, the helper's, the held loop's): no shipped greeting or farewell around it.
const char* const kMenuDialogue =
    "<Dialogue TechnicalStatus=\"Enabled\" Initiator=\"Player\" AllowGreeting=\"false\" AllowFarewell=\"false\">\r\n";

std::string return_objective(const Quest& quest) {
    return "Return to " + quest.giver_name;
}

const std::string* resolution_log(const Quest& quest, const std::string& how) {
    if (how == "persuaded") return &quest.log_completed_persuaded;
    if (how == "threatened") return &quest.log_completed_threatened;
    if (how == "paid") return &quest.log_completed_paid;
    if (how == "stolen") return &quest.log_completed_stolen;
    if (how == "brokered") return &quest.log_completed_brokered;
    if (how == "lied") return &quest.log_completed_lied;
    if (how == "nested") return &quest.log_completed_nested;
    if (how == "kept") return &quest.log_completed_kept;
    if (how == "quiet") return &quest.log_completed_quiet;
    if (how == "secret") return &quest.log_completed_secret;
    if (how == "fought") return &quest.log_completed_fought;
    if (how == "dead") return &quest.log_completed_dead;
    if (how == "pinned") return &quest.log_completed_pinned;
    if (how == "covered") return &quest.log_completed_covered;
    if (how == "fibbed") return &quest.log_completed_fibbed;
    if (how == "evaded") return &quest.log_completed_evaded;
    if (how == "caught") return &quest.log_completed_caught;
    if (how == "cursed") return &quest.log_completed_cursed;
    if (how == "mocked") return &quest.log_completed_mocked;
    if (how == "exposed") return &quest.log_completed_exposed;
    if (how == "exposed_paid") return &quest.log_completed_exposed_paid;
    if (how == "denounced") return &quest.log_completed_denounced;
    if (how == "fallen") return &quest.log_completed_fallen;
    if (how == "unresolved") return &quest.log_completed_unresolved;
    if (how == "alt") return &quest.log_completed_alt;
    return &quest.log_completed;
}

std::string resolution_state(const std::string& how) {
    // "persuaded" -> "Persuaded": the state names read like the shipped ones
    // (BroughtCorrectCure, AxeShown), and the port they are set from keeps the lowercase.
    std::string out = how;
    if (!out.empty()) out[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(out[0])));
    return out;
}

std::string quest_node(const std::string& quest_id) {
    require_identifier(quest_id, "quest id");
    return "q_" + quest_id;
}

std::string routine_tag(const std::string& modid, const std::string& quest_id) {
    require_identifier(quest_id, "quest id");
    return modid + "_routine_" + quest_id;
}

std::string alert_tag(const std::string& modid, const std::string& quest_id) {
    require_identifier(quest_id, "quest id");
    return modid + "_alert_" + quest_id;
}

std::string gone_tag(const std::string& modid, const std::string& quest_id) {
    require_identifier(quest_id, "quest id");
    return modid + "_gone_" + quest_id;
}

std::string yard_tag(const std::string& modid, const std::string& quest_id) {
    require_identifier(quest_id, "quest id");
    return modid + "_yard_" + quest_id;
}

std::string kneel_tag(const std::string& modid, const std::string& quest_id) {
    require_identifier(quest_id, "quest id");
    return modid + "_kneel_" + quest_id;
}

std::string wed_tag(const std::string& modid, const std::string& quest_id) {
    require_identifier(quest_id, "quest id");
    return modid + "_wed_" + quest_id;
}

std::string quest_port(const QuestBeat& beat) {
    require_identifier(beat.command, "quest command");
    return quest_node(beat.quest_id) + "_" + beat.command;
}

std::string quest_variable(const std::string& modid) { return modid + "_quest"; }

std::string quest_set_fingerprint(const std::vector<std::string>& quest_ids) {
    std::vector<std::string> ids = quest_ids;
    std::sort(ids.begin(), ids.end());
    std::string joined;
    for (std::size_t i = 0; i < ids.size(); ++i) {
        if (i) joined += '\n';
        joined += ids[i];
    }
    std::uint64_t hash = 14695981039346656037ULL;
    for (unsigned char c : joined) {
        hash ^= c;
        hash *= 1099511628211ULL;
    }
    char hex[17];
    std::snprintf(hex, sizeof hex, "%016llx", static_cast<unsigned long long>(hash));
    return hex;
}

std::string quest_key(const std::string& modid, const std::string& quest_id,
                      const std::string& field) {
    return modid + "_" + quest_node(quest_id) + "_" + field;
}

std::string holder_metarole(const std::string& quest_id) {
    require_identifier(quest_id, "quest id");
    std::string upper;
    for (char c : quest_id) upper += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return "MSQ_" + upper;
}

std::string holder_role(const std::string& quest_id) {
    return holder_metarole(quest_id) + "_HOLDER";
}

std::string holder_node(const std::string& quest_id) {
    return quest_node(quest_id) + "_holder";
}

std::string app_alive_variable(const std::string& modid) {
    return modid + "_app_alive";
}

std::string giver_metarole(const std::string& quest_id) {
    return holder_metarole(quest_id) + "_GIVER";
}

std::string giver_role(const std::string& quest_id) {
    return giver_metarole(quest_id) + "_ROLE";
}

std::string giver_node(const std::string& quest_id) {
    return quest_node(quest_id) + "_giver";
}

std::string giver_freeform_prompt_key(const std::string& modid) {
    return modid + "_giver_freeform_prompt";
}

std::string giver_freeform_prompt_text() {
    return "(Say something else)";
}

std::string followed_node(const std::string& quest_id) {
    return quest_node(quest_id) + "_followed";
}

std::string bedside_node(const std::string& quest_id) {
    return quest_node(quest_id) + "_bedside";
}

std::string taunt_node(const std::string& quest_id) { return quest_node(quest_id) + "_taunt"; }
std::string beg_node(const std::string& quest_id) { return quest_node(quest_id) + "_beg"; }
std::string taunt_metarole(const std::string& quest_id) { return holder_metarole(quest_id) + "_TAUNT"; }
std::string taunt_role(const std::string& quest_id) { return taunt_metarole(quest_id) + "_MAN"; }

std::string token_class(const Quest& quest) {
    // A pray's token item class: a guid of the mod's own, made from the quest id (twelve
    // hex characters, which is the last group of a guid) under a fixed prefix, so it is
    // stable across builds and collides with nothing shipped. The item row is emitted with
    // it (emit_item_table) and the Lua makes and unmakes one of it (Moonshine.Token).
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-5000-8000-" + tail.substr(tail.size() - 12);
}

std::string token_name(const Quest& quest) { return "token_" + quest_node(quest.id); }

std::string cowed_class(const Quest& quest) {
    // A duel's cowed token: the token's shape under its own prefix (59, the letter Y, the
    // store's letter for it).
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-5900-8000-" + tail.substr(tail.size() - 12);
}

std::string cowed_name(const Quest& quest) { return "cowed_" + quest_node(quest.id); }

std::string door_accept_class(const Quest& quest) {
    // A duel taken up at the door (bugs.txt 23 Nov 2026): the same shape under 41, the
    // letter A.
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-4100-8000-" + tail.substr(tail.size() - 12);
}

std::string door_accept_name(const Quest& quest) { return "door_" + quest_node(quest.id); }

std::string yard_class(const Quest& quest) {
    // A duel's carry begun, the man's day the yard (bugs.txt 24 Nov 2026): the same shape
    // under 5a, the letter Z, for the yard's ground.
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-5a00-8000-" + tail.substr(tail.size() - 12);
}

std::string yard_name(const Quest& quest) { return "yard_" + quest_node(quest.id); }

std::string warn_class(const Quest& quest) {
    // A deliver's warning promised: the same shape under 57, the letter W.
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-5700-8000-" + tail.substr(tail.size() - 12);
}

std::string warn_name(const Quest& quest) { return "warn_" + quest_node(quest.id); }

std::string warned_off_class(const Quest& quest) {
    // And the warning given: the same shape under 44, the letter D.
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-4400-8000-" + tail.substr(tail.size() - 12);
}

std::string warned_off_name(const Quest& quest) { return "warned_" + quest_node(quest.id); }

std::string sprung_class(const Quest& quest) {
    // A duel's sprung token: the same shape under its own prefix (53, the letter S).
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-5300-8000-" + tail.substr(tail.size() - 12);
}

std::string sprung_name(const Quest& quest) { return "sprung_" + quest_node(quest.id); }

std::string key_class(const Quest& quest) {
    // A chest's key item class: the token's shape under its own prefix (6b, the letter k),
    // so a quest with both has two classes that collide with nothing.
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-6b00-8000-" + tail.substr(tail.size() - 12);
}

std::string key_name(const Quest& quest) { return "key_" + quest_node(quest.id); }

std::string taken_class(const Quest& quest) {
    // The chest's taken token: the same shape under 74 (the letter t).
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-7400-8000-" + tail.substr(tail.size() - 12);
}

std::string taken_name(const Quest& quest) { return "taken_" + quest_node(quest.id); }

std::string hail_class(const Quest& quest) {
    // The hail's token: the same shape under 48 (the letter H). Made by the watch when the
    // giver shouts, so the graph can put the shout in his mouth (RequestMonologue).
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-4800-8000-" + tail.substr(tail.size() - 12);
}

std::string hail_name(const Quest& quest) { return "hail_" + quest_node(quest.id); }

// The look hint's words, as the game writes its own ("Look at Victoria", "Look at
// Christopher" in text_ui_misc.xml).
std::string hail_look_text(const Quest& quest) { return "Look at " + quest.giver_name; }

bool has_street_line(const Quest& quest) { return quest.has_follow() && !quest.holder_followed.empty(); }

std::string street_class(const Quest& quest) {
    // The token of a holder's row said in the street as a bubble over his head (emit.hpp):
    // the same shape under 42 (the letter B). Made by the Lua's FollowSaid.
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-4200-8000-" + tail.substr(tail.size() - 12);
}

std::string street_name(const Quest& quest) { return "street_" + quest_node(quest.id); }

std::string street_node(const std::string& quest_id) { return quest_node(quest_id) + "_street"; }

std::string thanks_class(const Persona& beggar) {
    // The token of a beggar's thanks (emit.hpp): no quest's, so the tail is his own, the
    // last twelve hex digits of his soul_id, under 54 (the letter T).
    std::string hex;
    for (const char c : beggar.soul_guid) {
        if (std::isxdigit(static_cast<unsigned char>(c))) hex += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    if (hex.size() < 12) throw std::runtime_error("beggar " + beggar.soul_name + " has no soul_id to name him by");
    return "6d6f6f6e-7368-5400-8000-" + hex.substr(hex.size() - 12);
}

std::string thanks_name(const Persona& beggar) {
    // The token's item row and the stem of his nodes in the Level: the soul's own name,
    // which the database keeps to letters, digits and underscores.
    require_identifier(beggar.soul_name, "beggar's soul_name");
    return "thanks_" + beggar.soul_name;
}

std::string thanks_asset(const Persona& beggar) {
    require_identifier(beggar.soul_name, "beggar's soul_name");
    return "alms_" + beggar.soul_name;
}

bool thanks_in_level(const Persona& beggar, const std::string& level) {
    return beggar.beggar && (beggar.level.empty() || beggar.level == level);
}

std::string thanks_node(bool female) { return female ? "alms_thanks_f" : "alms_thanks_m"; }

std::string thanks_alias(const std::string& modid, const std::string& level, bool female) {
    require_identifier(level, "level");
    return modid + "_" + level + "_alms_thanks_" + (female ? "f" : "m");
}

std::string thanks_key(const std::string& modid) { return modid + "_alms_thanks"; }

std::string stall_hail_class(std::size_t stall_index, std::size_t variant) {
    // Stall-holder hail token GUIDs under 7368 ("sh"): 1-based sequential id.
    char tail[16];
    std::snprintf(tail, sizeof tail, "%012zx", stall_index * 4 + variant + 1);
    return std::string("6d6f6f6e-7368-7368-8000-") + tail;
}

std::string stall_hail_name(const char* soul_name, std::size_t variant) {
    return std::string("stall_hail_") + soul_name + "_" + std::to_string(variant);
}

std::string stall_hail_asset(const char* soul_name) {
    return std::string("stall_") + soul_name;
}

std::string stall_hail_node(const char* soul_name, std::size_t variant) {
    return std::string("stall_") + soul_name + "_" + std::to_string(variant);
}

std::string stall_hail_alias(const std::string& modid, const char* soul_name, std::size_t variant) {
    return modid + "_stall_" + soul_name + "_" + std::to_string(variant);
}

std::string stall_hail_key(const std::string& modid, const char* soul_name, std::size_t variant) {
    return modid + "_stall_" + soul_name + "_" + std::to_string(variant);
}

std::string follow_class(const Quest& quest) {
    // The followed token: the same shape under 46 (the letter F). Made by the Lua when it
    // judges a sighting the graph reported to be the holder catching Henry behind him on
    // his way to the witness (GraphSaid), so the graph can flip his bed and write the line.
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-4600-8000-" + tail.substr(tail.size() - 12);
}

std::string follow_name(const Quest& quest) { return "follow_" + quest_node(quest.id); }

std::string mark_shown_class(const Quest& quest) {
    // The street night's marker tokens (emit.hpp): the same shape under 4d (the letter M)
    // for the marker put on him and 6d (m) for it taken off. Made by the Lua's WatchMarker
    // as his hours come and go, for the graph's two triggers on the fetch objective.
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-4d00-8000-" + tail.substr(tail.size() - 12);
}

std::string mark_shown_name(const Quest& quest) { return "shown_" + quest_node(quest.id); }

std::string mark_hidden_class(const Quest& quest) {
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-6d00-8000-" + tail.substr(tail.size() - 12);
}

std::string mark_hidden_name(const Quest& quest) { return "hidden_" + quest_node(quest.id); }

std::string look_on_class(const Quest& quest) {
    // The street night's look hint tokens (emit.hpp): the same shape under 56 (the letter V,
    // the holder in view) for the hint put up and 76 (v) for it taken down. L and l are not
    // free: the letters' classes begin 4c (letter_class_prefix). Made by the Lua's WatchLook.
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-5600-8000-" + tail.substr(tail.size() - 12);
}

std::string look_on_name(const Quest& quest) { return "look_" + quest_node(quest.id); }

std::string look_off_class(const Quest& quest) {
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-7600-8000-" + tail.substr(tail.size() - 12);
}

std::string look_off_name(const Quest& quest) { return "unlook_" + quest_node(quest.id); }

// The hint's words on the holder, as the hail's on the giver (hail_look_text).
std::string follow_look_text(const Quest& quest) { return "Look at " + quest.target_name; }

std::string giver_closed_class(const Quest& quest) {
    // The giver's marker gate (bugs.txt 7 Nov 2026, "Shield off when in trespassing
    // space"): the same shape under 43 (the letter C) for the giver gone where Henry may
    // not follow and 4f (O) for him back in the open. Made by the Lua's WatchGiver while
    // the errand is still to be taken, for the graph's two triggers on the run's head,
    // whose giverHidden state takes the QuestGiver marker off the map and puts it back.
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-4300-8000-" + tail.substr(tail.size() - 12);
}

std::string giver_closed_name(const Quest& quest) { return "closed_" + quest_node(quest.id); }

std::string giver_open_class(const Quest& quest) {
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-4f00-8000-" + tail.substr(tail.size() - 12);
}

std::string giver_open_name(const Quest& quest) { return "open_" + quest_node(quest.id); }

std::string link_open_class(const Quest& quest) {
    // A scene's link told open from the Lua (bugs.txt 19 Nov 2026: no marker on Father
    // Dominic once Holy Jest was done): the same shape under 4c (the letter L), made once by
    // WatchGiver when the store has the favour before done the way the link follows, for the
    // head's linkOpened trigger, which is Or'd with the Level's before_open port -- the
    // marker shows on either word, the graph's or the mod's.
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-4c00-8000-" + tail.substr(tail.size() - 12);
}

std::string link_open_name(const Quest& quest) { return "link_" + quest_node(quest.id); }

std::string hail_node(const std::string& quest_id) { return quest_node(quest_id) + "_hail"; }

std::vector<SelfLine> self_lines(const Quest& quest) {
    // Every line Henry says to himself in this quest, under the conditions the Lua table
    // carries its words by (conversation_lua): the exposure's door, the street night's
    // warning, answer and giving up, the bedside's waking, a seek's sighting and find.
    std::vector<SelfLine> lines;
    auto add = [&](int slot, const char* field, const char* name, const std::string& text) {
        if (!text.empty()) lines.push_back({slot, field, name, text});
    };
    if (quest.has_expose()) {
        add(1, "enters", "enters", quest.holder_enters);
        if (quest.has_follow()) {
            add(2, "followWarn", "follow_warn", quest.holder_follow_warn);
            add(3, "followedReply", "followed_reply", quest.holder_followed_reply);
            add(4, "followOver", "follow_over", quest.holder_follow_over);
        }
    }
    if (quest.has_bedside()) add(5, "wake", "wake", quest.holder_wake);
    if (quest.is_seek()) {
        add(6, "spotted", "spotted", quest.spotted);
        add(7, "discovered", "discovered", quest.discovered);
    }
    if (quest.has_keepsake()) add(8, "arrived", "arrived", quest.arrived);
    if (quest.has_paper_read()) add(9, "paperRead", "paper_read", quest.chest_paper_read);
    if (quest.has_inspect()) {
        add(10, "inspected1", "inspected1", quest.inspect_aside_1);
        add(11, "inspected2", "inspected2", quest.inspect_aside_2);
        add(12, "inspected", "inspected", quest.inspect_aside);
    }
    if (quest.has_stakeout()) {
        add(13, "chalk", "chalk", quest.stakeout_chalk_aside);
        add(14, "drunk", "drunk", quest.stakeout_drunk_aside);
        add(15, "denied", "denied", quest.stakeout_aside);
        add(16, "follow_warn", "follow_warn", quest.stakeout_warn);
        add(17, "caught", "caught", quest.stakeout_caught_aside);
    }
    int next_slot = 20;
    for (const auto& [akey, atext] : quest.asides) {
        if (!atext.empty() && next_slot <= 255) {
            lines.push_back({next_slot++, akey, akey, atext});
        }
    }
    return lines;
}

std::string self_class(const Quest& quest, int slot) {
    // The token of one of Henry's own lines (emit.hpp): the pray's shape under 4a (the
    // letter J) with the line's slot in the byte after it, as a clue's has its holder.
    require_identifier(quest.id, "quest id");
    if (slot < 1 || slot > 255) throw std::runtime_error("quest " + quest.id + " self line slot out of range");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    char byte[3];
    std::snprintf(byte, sizeof byte, "%02x", slot);
    return "6d6f6f6e-7368-4a" + std::string(byte) + "-8000-" + tail.substr(tail.size() - 12);
}

std::string self_name(const Quest& quest, const SelfLine& line) {
    return std::string("self_") + line.name + "_" + quest_node(quest.id);
}

std::string self_node(const std::string& quest_id, const SelfLine& line) {
    return quest_node(quest_id) + "_self_" + line.name;
}

double self_seconds(const std::string& text) {
    return std::max(kSelfMinSeconds, static_cast<double>(text.size()) / kCaptionSpeakRate);
}

double talk_seconds(const std::string& text) {
    return std::max(kTalkMinSeconds, kTalkLeadSeconds + static_cast<double>(text.size()) / kTalkSpeakRate);
}

// A voiced Talk's line as the engine plays it: the words (the caption's, under the app's
// voice), the camera on the speaker, and the hold the voice needs (talk_seconds; emit.hpp
// kTalkSpeakRate).
std::string talk_response(int depth, const std::string& who, const std::string& string_name,
                          const std::string& words) {
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    return t(depth) + "<Response Role=\"" + who + "\" ReferenceLength=\"" + trim_number(talk_seconds(words)) +
           "\">\r\n" + t(depth + 1) + "<Text StringName=\"" + string_name + "\" Text=\"" + xml_escape(words) +
           "\" />\r\n" + t(depth + 1) + "<Commands><CameraCommand Role=\"" + who +
           "\" CameraType=\"CloseUp\" /></Commands>\r\n" + t(depth) + "</Response>\r\n";
}

std::string clue_class(const Quest& quest, std::size_t index) {
    // A clue-holder's asked token (emit.hpp): the same shape under 41 (the letter A), the
    // holder's one-based index in the byte after it, so each of a seek's holders has a
    // class of their own for their own trigger. Made by the Lua on the app's `clue`.
    require_identifier(quest.id, "quest id");
    if (index == 0 || index > 255) throw std::runtime_error("quest " + quest.id + " clue index out of range");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    char byte[3];
    std::snprintf(byte, sizeof byte, "%02zx", index);
    return "6d6f6f6e-7368-41" + std::string(byte) + "-8000-" + tail.substr(tail.size() - 12);
}

std::string clue_name(const Quest& quest, std::size_t index) {
    return "clue" + std::to_string(index) + "_" + quest_node(quest.id);
}

namespace {
std::string clue_family_class(const Quest& quest, const char* letter, std::size_t index) {
    require_identifier(quest.id, "quest id");
    if (index == 0 || index > 255) throw std::runtime_error("quest " + quest.id + " clue index out of range");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    char byte[3];
    std::snprintf(byte, sizeof byte, "%02zx", index);
    return "6d6f6f6e-7368-" + std::string(letter) + byte + "-8000-" + tail.substr(tail.size() - 12);
}
}  // namespace

std::string clue_shown_class(const Quest& quest, std::size_t index) {
    // The holder's marker back on (emit.hpp): the clue family under 53 (the letter S).
    return clue_family_class(quest, "53", index);
}

std::string clue_shown_name(const Quest& quest, std::size_t index) {
    return "clueshown" + std::to_string(index) + "_" + quest_node(quest.id);
}

std::string clue_hidden_class(const Quest& quest, std::size_t index) {
    // The holder's marker off, where she stands in a trespass area: 68 (the letter h).
    return clue_family_class(quest, "68", index);
}

std::string clue_hidden_name(const Quest& quest, std::size_t index) {
    return "cluehidden" + std::to_string(index) + "_" + quest_node(quest.id);
}

std::string clue_type(const std::string& quest_id, std::size_t index) {
    return holder_metarole(quest_id) + "_CLUE" + std::to_string(index);
}

std::string search_class(const Quest& quest) {
    // The search opened (emit.hpp): the pray's shape under 73 (the letter s), made once by
    // the Lua as the first holder is asked.
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-7300-8000-" + tail.substr(tail.size() - 12);
}

std::string search_name(const Quest& quest) { return "search_" + quest_node(quest.id); }

std::string inspect_class(const Quest& quest) {
    // An ask's inspection clue found (emit.hpp): the pray's shape under 69 (letter i).
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-6900-8000-" + tail.substr(tail.size() - 12);
}

std::string inspect_name(const Quest& quest) { return "inspect_" + quest_node(quest.id); }

std::string stakeout_denied_class(const Quest& quest) {
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-7500-8000-" + tail.substr(tail.size() - 12);
}

std::string stakeout_denied_name(const Quest& quest) { return "stakeout_denied_" + quest_node(quest.id); }

std::string stakeout_caught_class(const Quest& quest) {
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-7600-8000-" + tail.substr(tail.size() - 12);
}

std::string stakeout_caught_name(const Quest& quest) { return "stakeout_caught_" + quest_node(quest.id); }

std::string clue_objective(std::size_t index) { return "ask_" + std::to_string(index); }

std::string clue_objective_text(const Quest& quest, std::size_t index) {
    // The holder's objective line: "Ask Sibyl Teller about the cat", in the book's plain
    // imperative like the return's and the helper's.
    const std::string& name = quest.clues.at(index - 1).name;
    return "Ask " + name + " about the " + (quest.item_name.empty() ? std::string("animal") : quest.item_name);
}

std::string search_objective_text(const Quest& quest) {
    // "Search the hen yards behind the houses on Wine Street": the place as the neighbours
    // name it (Quest::clue_text), in the same plain imperative.
    return "Search " + quest.clue_text;
}

std::string paper_class(const Quest& quest) {
    // The chest's paper: the same shape under 70 (the letter p).
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-7000-8000-" + tail.substr(tail.size() - 12);
}

std::string paper_name(const Quest& quest) { return "paper_" + quest_node(quest.id); }

std::string counsel_notes_class(const Quest& quest) {
    // The counsel's notes: the same shape under 4e (the letter N).
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-4e00-8000-" + tail.substr(tail.size() - 12);
}

std::string counsel_notes_name(const Quest& quest) { return "notes_" + quest_node(quest.id); }

std::string counsel_notes_page_key(const std::string& modid, const Quest& quest) {
    return modid + "_" + counsel_notes_name(quest) + "_page";
}

std::string read_class(const Quest& quest) {
    // The paper's read token: the same shape under 72 (the letter r).
    require_identifier(quest.id, "quest id");
    std::string tail = quest.id;
    while (tail.size() < 12) tail = "0" + tail;
    return "6d6f6f6e-7368-7200-8000-" + tail.substr(tail.size() - 12);
}

std::string read_name(const Quest& quest) { return "read_" + quest_node(quest.id); }

std::string paper_page_key(const std::string& modid, const Quest& quest) {
    return modid + "_" + paper_name(quest) + "_page";
}

std::string helper_metarole(const std::string& quest_id) { return holder_metarole(quest_id) + "_HELPER"; }
std::string helper_role(const std::string& quest_id) { return helper_metarole(quest_id) + "_LETIN"; }
std::string helper_node(const std::string& quest_id) { return quest_node(quest_id) + "_helper"; }
std::string counsel_metarole(const std::string& quest_id) { return holder_metarole(quest_id) + "_COUNSEL"; }
std::string counsel_role(const std::string& quest_id) { return counsel_metarole(quest_id) + "_ASK"; }
std::string counsel_node(const std::string& quest_id) { return quest_node(quest_id) + "_counsel"; }
std::string alt_metarole(const std::string& quest_id) { return holder_metarole(quest_id) + "_ALT"; }
std::string alt_role(const std::string& quest_id) { return alt_metarole(quest_id) + "_ROLE"; }
std::string alt_node(const std::string& quest_id) { return quest_node(quest_id) + "_alt"; }
std::string yara_metarole(const std::string& quest_id) { return holder_metarole(quest_id) + "_YARA"; }
std::string yara_role(const std::string& quest_id) { return yara_metarole(quest_id) + "_ROLE"; }
std::string yara_node(const std::string& quest_id) { return quest_node(quest_id) + "_yara"; }
std::string clue_metarole(const std::string& quest_id, std::size_t index) {
    return holder_metarole(quest_id) + "_CLUEHOLDER" + std::to_string(index);
}
std::string clue_role(const std::string& quest_id, std::size_t index) {
    return clue_metarole(quest_id, index) + "_ASK";
}
std::string clue_node(const std::string& quest_id, std::size_t index) {
    return quest_node(quest_id) + "_clue_" + std::to_string(index);
}
std::string clue_var(const std::string& modid, const std::string& quest_id, std::size_t index) {
    return quest_flag_variable(modid, quest_id, "clue_" + std::to_string(index));
}


namespace detail {


// The holder's lines with the gaps filled. The generator writes the holder's own words
// from the holder's own call; until it has, or for a slot it left blank, these plain
// lines keep the errand finishable. They name the parties and the thing and nothing
// else, so they are never wrong, only dull.
Quest with_holder_lines(Quest q) {
    const std::string& owner = q.giver_name;
    const std::string& item = q.item_name;
    auto fill = [](std::string& slot, const std::string& plain) {
        if (slot.empty()) slot = plain;
    };
    if (q.carries_word()) {
        // Word, not a letter: Henry says what he was sent to say, and the one told answers.
        fill(q.receiver_hand, owner + " sent me with a word for you, which he dare not bring himself.");
        fill(q.receiver_hand_reply, "Did he. Say it, then, and I will decide what it is worth.");
        fill(q.holder_leave, "Never mind. Another time.");
        fill(q.holder_leave_reply, "As you like.");
        return q;
    }
    if (q.carries_thing()) {
        // A thing of the game's own brought back to the one it belongs to: no letter to
        // write, and the receiver's menu is his asking how Henry came by it. The rows that
        // make the interrogation are written or there is no interrogation (has_interrogation),
        // so only the door and the way out are filled here.
        fill(q.receiver_hand, "I have something that belongs to you: " + (item.empty() ? std::string("this") : "the " + item) + ".");
        fill(q.receiver_hand_reply, "Have you now. Give it here, and tell me how it comes to be in your hands.");
        fill(q.holder_leave, "Never mind. Another time.");
        fill(q.holder_leave_reply, "As you like.");
        return q;
    }
    if (q.is_deliver()) {
        // The receiver's two rows, and the letter itself when the generator has not
        // written one: a page that says who it is from and to, so it can still be read.
        fill(q.receiver_hand, "I have a letter for you, from " + owner + ".");
        fill(q.receiver_hand_reply, "From " + owner + "? Give it here, then.");
        fill(q.holder_leave, "Never mind. Another time.");
        fill(q.holder_leave_reply, "As you like.");
        fill(q.letter, "To " + q.target_name + ".\nThe bearer of this has it from me, " + owner +
                       ", and is to be trusted with the answer.\n" + owner);
        // The plea carried back to the receiver once the giver hears the truth was told
        // (Quest::pleads): plain words at the receiver's, and the journal's for the last
        // leg, until the generator has written them.
        if (q.pleads()) {
            fill(q.onward_hand, owner + " sent me back to you. He begs you to let the matter rest, and name nobody.");
            fill(q.onward_hand_reply, "Does he. No. What was done was done, and the one who did it will answer for it.");
            fill(q.onward_hand_read, "Tell him so, and tell him I am sorry for his part in it. Go on.");
            fill(q.log_onward, owner + " went white when he heard what I had told " + q.onward_name +
                               ", and begged me to go back and plead with him to let the matter rest.");
            fill(q.objective_onward, "Plead with " + q.onward_name);
        }
        return q;
    }
    if (q.is_beat()) {
        // The man who must answer: Henry names who sent him and what is asked, the man
        // answers; the argument, the threat, the pay-off (always priced: it is the man's own
        // price, not the giver's), leaving.
        fill(q.holder_open, owner + " sent me. He says you have wronged him, and he wants it made right.");
        fill(q.holder_refuse, "Did he. And he sent a stranger to say so. What of it?");
        fill(q.holder_persuade, "It would cost you a word to make it right, and it is costing you more every day you do not.");
        fill(q.holder_persuade_yes, "All right. Tell him it will be made right. I want no more of this.");
        fill(q.holder_persuade_no, "Go back and tell him to come himself. I have nothing to say to you.");
        fill(q.holder_threaten, "Make it right with him, or I make it right with you, here, and you will not like my way.");
        fill(q.holder_threaten_yes, "All right, all right. Tell him he will have what he wants. No need for that.");
        fill(q.holder_threaten_no, "You do not frighten me. Go and tell him that.");
        fill(q.holder_pay, "Here is silver for your trouble. Make it right with " + owner + " and we are done.");
        fill(q.holder_pay_yes, "For that, I can be reasonable. Tell him it is settled.");
        fill(q.holder_leave, "Never mind. Another time.");
        fill(q.holder_leave_reply, "See that there is no other time.");
        return q;
    }
    if (q.is_ask()) {
        // The one who knows: Henry names who sent him and what he wants to know, the other
        // tells the tale he tells everyone; the argument, the threat and the pay-off (always
        // priced: it is Henry's own silver) each get the same bare truth, and leaving.
        fill(q.holder_open, owner + " sent me. He wants to know a thing he says only you can tell him.");
        fill(q.holder_refuse, "Then he knows all there is, and so do you. Tell him what I have told him.");
        fill(q.holder_persuade, "He will go on guessing, and his guesses are worse than the truth. Tell me, and it stops.");
        fill(q.holder_persuade_yes, "All right. It is as he fears, near enough. Tell him, and tell him I am sorry for it.");
        fill(q.holder_persuade_no, "I have said what I have to say. Go back and tell him that.");
        fill(q.holder_threaten, "Tell me the truth of it, or I tell him the worst of what I can guess, and he believes me.");
        fill(q.holder_threaten_yes, "All right, all right. It is as he fears. There. You have it. Now leave me be.");
        fill(q.holder_threaten_no, "Tell him what you like. He will not believe you over me.");
        fill(q.holder_pay, "Here is silver for your trouble. The truth, and " + owner + " never hears who told me.");
        fill(q.holder_pay_yes, "For that, then. It is as he fears. Keep my name out of it.");
        fill(q.holder_leave, "Never mind. Another time.");
        fill(q.holder_leave_reply, "There is nothing more to tell, now or another time.");
        // The bribe's menu, only drawn when there is one (gift_classes): plain words for a
        // holder the generator has not written these for yet.
        if (!q.gift_classes.empty()) {
            fill(q.holder_gift_take, "I will take them. And he hears nothing from me.");
            fill(q.holder_gift_take_reply, "Good. Wear them in health, and keep your mouth shut.");
            fill(q.holder_gift_refuse, "Keep them. I am not bought.");
            fill(q.holder_gift_refuse_reply, "Not bought? Then have this instead, and tell him what you like!");
        }
        // The word carried on (onward_soul): plain words at the one sent to's, and the
        // journal's for the last leg, until the generator has written them.
        if (q.carries_on()) {
            fill(q.onward_hand, owner + " sent me to you with what he has learned. He dare not bring it himself.");
            fill(q.onward_hand_reply, "Did he. Say it, then, and I will decide what it is worth.");
            fill(q.onward_hand_read, "I see. Well. That is for me to deal with now, and not for you. Go on.");
            fill(q.log_onward, owner + " paid me and asked one thing more: to carry what I had learned to " +
                               q.onward_name + ", since he will not go himself.");
            fill(q.objective_onward, "Tell " + q.onward_name);
        }
        return q;
    }
    if (q.is_mind()) {
        // The one looked in on: Henry says who sent him, and one answer per visit; and the
        // answer to coming back too soon.
        fill(q.target_check, owner + " asked me to look in on you. How are you keeping?");
        fill(q.target_check_reply[0], "Did he. Well, I am still here, as you see. Tell him that.");
        fill(q.target_check_reply[1], "You again. No worse than this morning, and no better. Tell him.");
        fill(q.target_check_reply[2], "Still here. Tell " + owner + " he can stop sending people; I am not dying today.");
        fill(q.target_early, "Just looking in.");
        fill(q.target_early_reply, "You were here not an hour since. Come back later, if you must.");
        return q;
    }
    if (q.is_ambush()) {
        // The one who knows the way: Henry says who sent him and what he is after, the man
        // gives him a way (the wrong one, written down); back too soon, he is sent on; back
        // after the fight, frightened, he gives the right one.
        fill(q.target_direct, owner + " sent me. He says you know of somebody who can help him, and where to find them.");
        fill(q.target_direct_reply, "I might. Here, I will set it down for you. Go there, and go at the hour it says, or they will not see you.");
        fill(q.target_early, "I have not been yet. Is there anything more I should know?");
        fill(q.target_early_reply, "Only what I wrote. Go at the hour, and go alone.");
        fill(q.target_truth, "Your directions led me to three men in the dark. Now the true way, before I lose my temper.");
        fill(q.target_truth_reply, "Christ. You are still standing. All right -- all right. The real one is this, and I never sent you anywhere, you understand?");
        fill(q.letter, "Go to the churchyard when the bell has gone midnight. Wait by the wall. Somebody will come.\nTell nobody.");
        return q;
    }
    if (q.is_buy()) {
        // The one with the price: Henry says who sent him, the holder names the terms --
        // the thing and the sum -- and the pay row is Henry meeting them.
        fill(q.holder_open, owner + " sent me. He says you can help him, and he will pay.");
        fill(q.holder_refuse, "Help him I can. The price is a thing he has worn, and " + std::to_string(q.pay_groschen) +
                              " groschen. Bring both, or do not come back.");
        fill(q.holder_pay, "Here. The " + (q.carry_name.empty() ? std::string("thing") : q.carry_name) + ", and your " +
                           std::to_string(q.pay_groschen) + " groschen.");
        fill(q.holder_pay_yes, "Good. Take this to him. He is to keep it on him and tell nobody what it says.");
        fill(q.holder_leave, "I will come back when I have what you ask.");
        fill(q.holder_leave_reply, "Do.");
        fill(q.letter, "By the three names and the seven, bound and turned back.\nWhat was sent, returns; what was wished, withers.\nCarry this and fear nothing.");
        return q;
    }
    fill(q.holder_open, owner + " says you have his " + item + ". He wants it back.");
    fill(q.holder_refuse, "Does he now. I have not finished with it.");
    fill(q.holder_persuade, "It is his " + item + ". You have had your use of it. Be fair.");
    fill(q.holder_persuade_yes, "Aye, well. Fair is fair. Take it, and tell him I was going to bring it.");
    fill(q.holder_persuade_no, "I will bring it back when I am done with it, and not before.");
    fill(q.holder_threaten, "Hand it over, or I take it off you and " + owner + " gets it either way.");
    fill(q.holder_threaten_yes, "All right, all right. Take the damned thing. No need for that.");
    fill(q.holder_threaten_no, "You do not frighten me. Go and tell him that.");
    if (q.pay_groschen > 0) {
        fill(q.holder_pay, "Here is silver for your trouble. Now give me the " + item + ".");
        fill(q.holder_pay_yes, "For that I can find another. Take it.");
    }
    if (q.dispute) {
        fill(q.holder_broker, "What if I put that to " + owner + " and he owns to it?");
        fill(q.holder_broker_reply, "Do that. He says it, and he can have his " + item + ".");
        fill(q.holder_brokered, owner + " owns to it. Now the " + item + ".");
        fill(q.holder_brokered_yes, "Does he. Well then. Take it to him.");
    }
    if (!q.requires_quest_id.empty()) {
        fill(q.holder_nested, "Your own business is settled, as you asked. Now " + owner + "'s " + item + ".");
        fill(q.holder_nested_yes, "So it is. Fair is fair. Take it to him.");
    }
    fill(q.holder_leave, "Never mind. I will leave it.");
    fill(q.holder_leave_reply, "Do that.");
    // An unyielding holder's refusals are the persuade_no / threaten_no above, said to
    // every attempt. The one who can let Henry in has plain words for the door, the key
    // and the way out until the generator writes hers.
    if (q.is_unyielding()) {
        fill(q.log_rebuffed, q.target_name + " would not hear a word of it and showed me the door. " + owner +
                                 " should know.");
    }
    if (q.has_counsel()) {
        // The one with the argument (Blind Pride's Brother Thomas): the greeting and the way
        // out have plain defaults; the ask and the holder's learned row are the story's own.
        fill(q.counsel_open, "Brother, I need a learned word on a matter of marriage.");
        fill(q.counsel_open_reply, "Then you have come to the right door. Ask.");
        fill(q.counsel_leave, "Another time, Brother.");
        fill(q.counsel_leave_reply, "Go with God.");
        fill(q.log_counselled, q.counsel_name + " gave me chapter and verse. Now to put it to " + q.target_name + ".");
        fill(q.objective_counsel, "Ask " + q.counsel_name + " for the argument");
        // The answer in parts (bugs.txt 19 Nov 2026): Henry's two rows between them, the
        // counsel's word to one who leaves early, and the notes he writes either way.
        fill(q.counsel_more, "Go on.");
        fill(q.counsel_go, "I've got to go, Brother.");
        fill(q.counsel_go_reply, "Then take the notes and read the rest on the road. God keep you.");
        fill(q.counsel_notes_name, q.counsel_name + "'s notes");
        fill(q.counsel_notes, q.counsel_ask_yes);
    }
    if (q.has_helper()) {
        const std::string& who = q.target_name;
        fill(q.helper_open, "You keep house here? " + who + " lodges under this roof.");
        fill(q.helper_open_reply, "He does. He is out. What is it to you?");
        fill(q.helper_door_yes, "Keep your voice down. The door is on the latch. I never saw you.");
        if (q.has_key()) {
            fill(q.helper_key_yes, "Wait here. (She is gone a moment, and comes back with a key.) If he asks, "
                                   "I never saw you.");
            fill(q.helper_key_no, "No. The door I can forget to bar; a key is my neck. Go.");
        }
        fill(q.helper_leave, "Never mind. Forget I asked.");
        fill(q.helper_leave_reply, "Already have.");
        fill(q.log_letin, q.helper_name + " took the money and will leave the door on the latch while " + who +
                              " is out.");
        if (q.has_helper_threat()) {
            fill(q.log_scared, q.helper_name + " will leave the door on the latch while " + who +
                                   " is out. It cost me nothing but her good opinion.");
        }
        if (q.has_key()) {
            fill(q.log_keyed, q.helper_name + " got me the key to " + who + "'s chest. It cost me dear, but it spares "
                                  "me the lock.");
        }
    }
    return q;
}

// The nodes that make a travel's arrival a fight, appended inside the quest's <Nodes>
// after the `seen` DistanceTrigger they hang off. The shape is the one proven on the Windows laptop
// (behaviors.md §7): a relation of -1 between the brawlers and the target, the contexts
// that keep it bare-handed and nobody's business, and the game's own first-punch message
// (`crime:attackInitiatedByConcept`, what the shipped utils/combat/fightstart sends) to
// every brawler a few seconds on -- the relation alone starts nothing. The shipped
// skirmish modules add an EnableBehavior on a level SmartArea a mod cannot bind; the
// message is enough without it.
//
// One bool state, `brawl`, is the whole fight: true on the match, false at the first
// knock-out on either side or when the timer runs out, and every effect node reverts
// with it, so the same edge that ends the fight puts the relation and contexts back.
// StopFight on its OnFalse is what makes the last man standing stop swinging at a body
// (seen in the probe from the knock-out at 55 s until the timer at 100 s). The waking
// reaction is held down for the aftermath separately, since the loser comes round after
// the fight is over.
//
// An ambush (set-aside-stories.md §5) is the same module with Henry for the victim: the
// start edge is the token trigger's OnAcquire (the Lua has him at the place in the hour),
// the other side is the `player` asset, the contexts leave out the invisibility (he is in
// it) and the never-surrender (robbers run), and the knock-out trigger covers him too, so
// his going down ends it as a brawler's does. The waking suppression on the brawlers keeps
// them from coming round shouting robbery at the man they set on.
std::string emit_brawl(const Quest& quest, bool seen) {
    const bool ambush = quest.is_ambush();
    // A duel (npcdb.hpp; emit.hpp kDuelContexts): the man challenged alone on the player,
    // armed and to the death, off the same token as an ambush's; stopped by the cowed token
    // (his two made friends down, WatchDuel), the first man down on either side, or the clock.
    const bool duel = quest.is_duel();
    if (!seen) {
        throw std::runtime_error("quest " + quest.id + " stages a brawl but has no " +
                                 ((ambush || duel) ? "log_ambushed" : "log_seen") + " to hang it on");
    }
    // A duel with a taunt waits for the sprung token (the taunt said, the men made:
    // DuelLoose) rather than the spring's.
    const std::string start = (duel && quest.has_duel_taunt()) ? "sprung.OnAcquire"
                              : (ambush || duel)               ? "ambushed.OnAcquire"
                                                               : "seen.OnMatch";
    const std::string victim = (ambush || duel) ? "player" : "target";
    // A duel's side is the man and the friends the Lua makes behind Henry (the `brawlers`
    // asset, their souls; a SoulAsset binds to a soul spawned after the module started,
    // spawn_fight_probe.lua 2 Oct 2026), joined as `duelSide` -- so the relation, the
    // contexts and the first-blow message reach the made men through the graph rather than
    // trusting their faction to turn them on Henry. Without friends to make, the man alone.
    const bool sided = duel && !quest.brawl_guids.empty();
    const std::string brawlers = duel ? "target" : "brawlers";
    const int seconds = duel ? kDuelSeconds : ambush ? kAmbushSeconds : kBrawlSeconds;
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    // The attacking side as a node's input: the asset by alias, or the duel's joined array.
    auto side_in = [&](const std::string& port) {
        if (sided) return t(5) + "<Edge From=\"duelSide.Array\" To=\"" + port + "\" />\r\n";
        return t(5) + "<Asset Name=\"" + port + "\" Alias=\"" + brawlers + "\" />\r\n";
    };
    std::string s;
    s += t(4) + "<State Name=\"brawl\" TypeT=\"bool\">\r\n";
    s += t(5) + "<Edge From=\"" + start + "\" To=\"SetTrue\" />\r\n";
    s += t(5) + "<Edge From=\"brawlKo.OnUnconscious\" To=\"SetFalse\" />\r\n";
    s += t(5) + "<Edge From=\"brawlStop.OnFinished\" To=\"SetFalse\" />\r\n";
    if (quest.has_duel_cowed()) s += t(5) + "<Edge From=\"cowed.OnAcquire\" To=\"SetFalse\" />\r\n";
    if (duel) s += t(5) + "<Edge From=\"targetDeath.OnDeath\" To=\"SetFalse\" />\r\n";
    s += t(4) + "</State>\r\n";
    s += t(4) + "<Timer Name=\"brawlStop\">\r\n";
    s += t(5) + "<Constant Name=\"Duration\" Value=\"" + std::to_string(seconds) + "s\" />\r\n";
    s += t(5) + "<Constant Name=\"TimeType\" Value=\"GameTime\" />\r\n";
    s += t(5) + "<Edge From=\"" + start + "\" To=\"SetRunning\" />\r\n";
    s += t(4) + "</Timer>\r\n";
    if (sided) {
        s += t(4) + "<Function Name=\"duelSide\" TypeT=\"wh::rpgmodule::Souls\" "
                    "MethodName=\"utilities::array::JoinArrays\" DeclaringType=\"utilities::array\">\r\n";
        s += t(5) + "<Asset Name=\"A\" Alias=\"target\" />\r\n";
        s += t(5) + "<Asset Name=\"B\" Alias=\"brawlers\" />\r\n";
        s += t(4) + "</Function>\r\n";
    }
    // Everybody in the fight, for the contexts, the knock-out trigger and the stop.
    s += t(4) + "<Function Name=\"brawlAll\" TypeT=\"wh::rpgmodule::Souls\" "
                "MethodName=\"utilities::array::JoinArrays\" DeclaringType=\"utilities::array\">\r\n";
    s += side_in("A");
    s += t(5) + "<Asset Name=\"B\" Alias=\"" + victim + "\" />\r\n";
    s += t(4) + "</Function>\r\n";
    s += t(4) + "<AddFactionRelationBetweenArrays Name=\"brawlHostile\">\r\n";
    s += t(5) + "<Constant Name=\"RelationValue\" Value=\"-1\" />\r\n";
    s += side_in("SoulArray0");
    s += t(5) + "<Asset Name=\"SoulArray1\" Alias=\"" + victim + "\" />\r\n";
    s += t(5) + "<Edge From=\"brawl.State\" To=\"IsActive\" />\r\n";
    s += t(4) + "</AddFactionRelationBetweenArrays>\r\n";
    // And on one side among themselves, so that two brawlers who happen to be enemies do
    // not take the occasion.
    s += t(4) + "<AddFactionRelationWithinArray Name=\"brawlFriends\">\r\n";
    s += t(5) + "<Constant Name=\"RelationValue\" Value=\"1\" />\r\n";
    s += side_in("SoulArray");
    s += t(5) + "<Edge From=\"brawl.State\" To=\"IsActive\" />\r\n";
    s += t(4) + "</AddFactionRelationWithinArray>\r\n";
    int n = 0;
    auto context_node = [&](const char* context, const char* souls) {
        s += t(4) + "<SetEntityContext Name=\"brawlContext" + std::to_string(++n) + "\">\r\n";
        s += t(5) + "<Constant Name=\"Context\" Value=\"" + std::string(context) + "\" />\r\n";
        if (std::string(souls) == "brawlAll") {
            s += t(5) + "<Edge From=\"brawlAll.Array\" To=\"Souls\" />\r\n";
        } else {
            s += side_in("Souls");
        }
        s += t(5) + "<Edge From=\"brawl.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</SetEntityContext>\r\n";
    };
    if (duel) {
        for (const char* context : kDuelContexts) context_node(context, "brawlAll");
    } else if (ambush) {
        // The contexts go on the brawlers only: Henry fights as the player always does.
        for (const char* context : kAmbushContexts) context_node(context, "brawlers");
    } else {
        for (const char* context : kBrawlContexts) context_node(context, "brawlAll");
    }
    // The first punch: each brawler is told to go for the target, a moment after the
    // relation has taken (it reads -1 within the same tick, but the shipped fightstart
    // is never sent in the frame the relation is set either).
    s += t(4) + "<Timer Name=\"brawlKick\">\r\n";
    s += t(5) + "<Constant Name=\"Duration\" Value=\"" + std::to_string(kBrawlKickSeconds) + "s\" />\r\n";
    s += t(5) + "<Constant Name=\"TimeType\" Value=\"GameTime\" />\r\n";
    s += t(5) + "<Edge From=\"" + start + "\" To=\"SetRunning\" />\r\n";
    s += t(4) + "</Timer>\r\n";
    s += t(4) + "<ForEach Name=\"brawlEach\" TypeT=\"wh::rpgmodule::Souls\">\r\n";
    s += side_in("Array");
    s += t(5) + "<Edge From=\"brawlKick.OnFinished\" To=\"Begin\" />\r\n";
    s += t(4) + "</ForEach>\r\n";
    s += t(4) + "<FirstElement Name=\"brawlVictim\" TypeT=\"wh::rpgmodule::Souls\">\r\n";
    s += t(5) + "<Asset Name=\"Array\" Alias=\"" + victim + "\" />\r\n";
    s += t(4) + "</FirstElement>\r\n";
    s += t(4) + "<InstantSendMessage Name=\"brawlAttack\" MessageType=\"crime:attackInitiatedByConcept\">\r\n";
    s += t(5) + "<Edge From=\"brawlEach.Value\" To=\"Receiver\" />\r\n";
    s += t(5) + "<Edge From=\"brawlVictim.Value\" To=\"Content_target\" />\r\n";
    s += t(5) + "<Constant Name=\"Content_priorityTarget\" Value=\"true\" />\r\n";
    s += t(5) + "<Edge From=\"brawlEach.OnValue\" To=\"Exec\" />\r\n";
    s += t(4) + "</InstantSendMessage>\r\n";
    // The end: the first one down on either side, or the clock. A duel ends on Henry's
    // knock-out only: a made man going down is the fight going Henry's way (WatchDuel
    // counts them, and cows the challenger when the last is down), and the challenger's
    // death has its own edge above.
    s += t(4) + "<SoulUnconsciousTrigger Name=\"brawlKo\">\r\n";
    if (duel) {
        s += t(5) + "<Asset Name=\"Souls\" Alias=\"" + victim + "\" />\r\n";
    } else {
        s += t(5) + "<Edge From=\"brawlAll.Array\" To=\"Souls\" />\r\n";
    }
    s += t(5) + "<Edge From=\"brawl.State\" To=\"IsActive\" />\r\n";
    s += t(4) + "</SoulUnconsciousTrigger>\r\n";
    s += t(4) + "<Function Name=\"brawlStopFight\" MethodName=\"wh::rpgmodule::StopFight\" "
                "DeclaringType=\"wh::rpgmodule\">\r\n";
    s += t(5) + "<Edge From=\"brawl.OnFalse\" To=\"Exec\" />\r\n";
    s += t(5) + "<Edge From=\"brawlAll.Array\" To=\"Souls\" />\r\n";
    s += t(4) + "</Function>\r\n";
    // The aftermath: the loser wakes into the game's robbed-and-beaten reaction unless told
    // not to (the shipped rvacka event holds this context over its fighters for the same
    // reason), and he wakes after the fight is over, so this outlasts `brawl`.
    s += t(4) + "<State Name=\"brawlAftermath\" TypeT=\"bool\">\r\n";
    s += t(5) + "<Edge From=\"" + start + "\" To=\"SetTrue\" />\r\n";
    s += t(5) + "<Edge From=\"brawlAftermathOver.OnFinished\" To=\"SetFalse\" />\r\n";
    s += t(4) + "</State>\r\n";
    s += t(4) + "<Timer Name=\"brawlAftermathOver\">\r\n";
    s += t(5) + "<Constant Name=\"Duration\" Value=\"" + std::to_string(kBrawlAftermathMinutes) + "m\" />\r\n";
    s += t(5) + "<Constant Name=\"TimeType\" Value=\"GameTime\" />\r\n";
    s += t(5) + "<Edge From=\"" + start + "\" To=\"SetRunning\" />\r\n";
    s += t(4) + "</Timer>\r\n";
    s += t(4) + "<SetEntityContext Name=\"brawlWaking\">\r\n";
    s += t(5) + "<Constant Name=\"Context\" Value=\"crime_suppressReactionAfterGainingConsciousness\" />\r\n";
    if (ambush || duel) {
        s += side_in("Souls");
    } else {
        s += t(5) + "<Edge From=\"brawlAll.Array\" To=\"Souls\" />\r\n";
    }
    s += t(5) + "<Edge From=\"brawlAftermath.State\" To=\"IsActive\" />\r\n";
    s += t(4) + "</SetEntityContext>\r\n";
    return s;
}


}  // namespace detail

}  // namespace kcd2
