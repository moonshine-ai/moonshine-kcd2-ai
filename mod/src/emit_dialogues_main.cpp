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

std::string hail_alias(const std::string& modid, const std::string& quest_id) {
    return quest_key(modid, quest_id, "hail");
}

namespace {

// A line in somebody's mouth outside a conversation, as the game's own bark with the words
// in a bubble over the speaker's head: the hail's dialogue (emit_hail_dialogue, where the
// attributes are accounted for), shared by the mod's other bubbles.
std::string bubble_dialogue(const std::string& modid,
                            const std::string& node,
                            const std::string& title,
                            const std::string& alias,
                            bool female,
                            const std::string& sequence,
                            const std::string& string_key,
                            const std::string& text) {
    const std::string role = female ? "KOSTKAR_ZENA" : "KOSTKAR_MUZ";
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    std::string s = skald_header(modid);
    s += t(2) + "<Dialog Name=\"" + node + "\">\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(title) + "\" />\r\n";
    s += t(3) + "<Dialogue Type=\"ingame monolog\" TechnicalStatus=\"Enabled\" Hearing=\"35\" Initiator=\"NonPlayer\" "
                "ClashPriority=\"Crime\" GesturesNotNeeded=\"true\" ChatBubblesDistance=\"" +
         std::to_string(kHailBubbleMetres) + "\">\r\n";
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"General\" Included=\"true\" Autoselect=\"true\" Alias=\"" +
         xml_escape(alias) + "\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    s += t(6) + "<Sequence EndType=\"EndDialogue\" Name=\"" + sequence + "\">\r\n";
    s += t(7) + "<Elements>\r\n";
    // ReferenceLength is the line's length in seconds, which the shipped responses carry
    // from their recordings; ours is the app's speaking rate over the words
    // (kCaptionSpeakRate), so the engine has a length for the line it has no clip of.
    const double seconds = std::max(1.5, static_cast<double>(text.size()) / kCaptionSpeakRate);
    char length[32];
    std::snprintf(length, sizeof length, "%.2f", seconds);
    s += t(8) + "<Response Role=\"" + role + "\" ReferenceLength=\"" + length + "\">\r\n";
    s += t(9) + "<Text StringName=\"" + xml_escape(string_key) + "\" Text=\"" + xml_escape(text) + "\" />\r\n";
    s += t(8) + "</Response>\r\n";
    s += t(7) + "</Elements>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</Dialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return s;
}

}  // namespace

std::string emit_hail_dialogue(const std::string& modid, const Quest& quest) {
    // The giver's shout as the game's own bark (emit.hpp, hail_class): one `ingame monolog`
    // dialogue with one line, the shape ambient-design/plan.md section 1.1 played on the Windows laptop
    // (Included and Autoselect on the decision, or nothing is chosen; Hearing 35, the
    // shipped ambient value; GesturesNotNeeded, since the body stays the routine's;
    // ClashPriority Crime, so it is not shouldered aside by a passer-by's remark). The
    // role is the dice-game one every ordinary soul of the save holds -- KOSTKAR_MUZ or
    // KOSTKAR_ZENA by the giver's gender -- so no role of the mod's own has to reach him.
    // The text row is the hail's own (quest_localization, `hail`), so the words on the
    // screen are the words the watch voices. No audio file is shipped under its name: the
    // app's voice says the line (WatchHail), and the engine holds the bubble over his head
    // for the ReferenceLength below. ChatBubblesDistance is how far off the bubble is
    // drawn (36 shipped dialogues set it, 5 to 150); without it the engine's 12 m stands,
    // and a hail made at kHailMetres drew nothing (bark probe, 15 Nov 2026: Benesh at 14 m,
    // no bubble without the attribute, one with it).
    if (quest.hail.empty()) {
        throw std::runtime_error("quest " + quest.id + " has no hail");
    }
    return bubble_dialogue(modid, hail_node(quest.id), quest.name + " (hail)", hail_alias(modid, quest.id),
                           quest.giver_gender == "female", "hail", quest_key(modid, quest.id, "hail"), quest.hail);
}

std::string street_alias(const std::string& modid, const std::string& quest_id) {
    return quest_key(modid, quest_id, "street");
}

std::string emit_street_dialogue(const std::string& modid, const Quest& quest) {
    // A holder's `followed` row as a bubble over his head (emit.hpp, has_street_line): the
    // hail's dialogue on the holder, for the night his forced dialogue never opened and
    // the Lua says the row in the street (FollowSaid). The text row is its own
    // (quest_localization, `street`), the same words as the forced dialogue's.
    if (!has_street_line(quest)) throw std::runtime_error("quest " + quest.id + " has no row to say in the street");
    return bubble_dialogue(modid, street_node(quest.id), quest.name + " (followed, in the street)",
                           street_alias(modid, quest.id), quest.target_gender == "female", "street",
                           street_alias(modid, quest.id), quest.holder_followed);
}

std::string emit_thanks_dialogue(const std::string& modid, const std::string& level, bool female) {
    // A beggar's thanks for a garment as a bubble over his head (emit.hpp, thanks_class):
    // the hail's dialogue, a man's or a woman's, stood in each Level and asked for there of
    // the beggar the garment went to, by his own token.
    return bubble_dialogue(modid, thanks_node(female), std::string("Alms (thanks, ") + (female ? "woman" : "man") + ")",
                           thanks_alias(modid, level, female), female, "thanks", thanks_key(modid),
                           kAlmsClothesThanks);
}

std::string emit_stall_hail_dialogue(const std::string& modid, std::size_t stall_index, std::size_t variant) {
    const auto& st = kKuttenbergStallHails[stall_index];
    const bool female = std::string_view(st.gender) == "female";
    return bubble_dialogue(modid, stall_hail_node(st.soul_name, variant),
                           std::string("Stall hail (") + st.soul_name + " #" + std::to_string(variant + 1) + ")",
                           stall_hail_alias(modid, st.soul_name, variant), female, "hail",
                           stall_hail_key(modid, st.soul_name, variant), st.lines[variant]);
}

std::string self_alias(const std::string& modid, const std::string& quest_id, const SelfLine& line) {
    return quest_key(modid, quest_id, std::string("self_") + line.name);
}

std::string emit_self_dialogue(const std::string& modid, const Quest& quest, const SelfLine& line) {
    // One of Henry's own lines as the game's bark on the player (emit.hpp, SelfLine): the
    // hail's dialogue with Henry's role in the giver's -- HENRY, the role the shipped
    // quests write his barks under (bark_po_smrti_mikuse.xml) -- and no bubble distance,
    // since a player's bark is not a bubble: the engine writes it as the plain subtitle
    // over the health bar, as it does "Oof... I should go back." at the map's edge. The
    // text row is the line's own (quest_localization, self_<name>), so the words on the
    // screen are the words SelfTalk voices; no clip is shipped, and the subtitle is held
    // for the ReferenceLength, the app's speaking rate over the words.
    if (line.text.empty()) throw std::runtime_error("quest " + quest.id + " has an empty line of Henry's");
    const std::string node = self_node(quest.id, line);
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    std::string s = skald_header(modid);
    s += t(2) + "<Dialog Name=\"" + node + "\">\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (Henry, " + line.name + ")") + "\" />\r\n";
    s += t(3) + "<Dialogue Type=\"ingame monolog\" TechnicalStatus=\"Enabled\" Initiator=\"NonPlayer\" "
                "ClashPriority=\"Crime\" GesturesNotNeeded=\"true\">\r\n";
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"General\" Included=\"true\" Autoselect=\"true\" Alias=\"" +
         xml_escape(self_alias(modid, quest.id, line)) + "\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    s += t(6) + "<Sequence EndType=\"EndDialogue\" Name=\"self\">\r\n";
    s += t(7) + "<Elements>\r\n";
    char length[32];
    std::snprintf(length, sizeof length, "%.2f", self_seconds(line.text));
    s += t(8) + "<Response Role=\"HENRY\" ReferenceLength=\"" + length + "\">\r\n";
    s += t(9) + "<Text StringName=\"" + xml_escape(self_alias(modid, quest.id, line)) + "\" Text=\"" +
         xml_escape(line.text) + "\" />\r\n";
    s += t(8) + "</Response>\r\n";
    s += t(7) + "</Elements>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</Dialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return s;
}


namespace {
struct StickLineSpec {
    const char* kind;
    int idx;
    const char* text;
};
constexpr StickLineSpec kStickLineSpecs[] = {
    {"whistle", 1, "Here, Mutt! Come on, boy!"},
    {"whistle", 2, "Mutt, to heel!"},
    {"throw", 1, "Fetch, Mutt!"},
    {"throw", 2, "Go on, boy - fetch!"},
    {"throw", 3, "Get it, Mutt!"},
    {"throw", 4, "After it, lad!"},
    {"praise", 1, "Good boy, Mutt!"},
    {"praise", 2, "That's my lad!"},
    {"praise", 3, "Well fetched, boy!"},
    {"praise", 4, "Good dog, Mutt!"},
    {"pumpfake", 1, "Haha, eyes on the stick, boy!"},
    {"pumpfake", 2, "Easy, lad - haven't thrown it yet!"},
    {"unreachable", 1, "Ah, you can't get to that one, can you, boy?"},
    {"unreachable", 2, "Never mind that stick, Mutt - come on back."},
    {"unreachable", 3, "Too tricky to reach, eh, lad? Leave it."},
    {"water", 1, "Too deep out there, boy - stay dry!"},
    {"water", 2, "Best stay out of the deep water, Mutt."},
};
}  // namespace

std::string stick_self_node() { return "stick_self"; }
std::string stick_line_variable(const std::string& modid) { return modid + "_stick_line"; }

std::string emit_stick_self_dialogue(const std::string& modid, const std::string& level) {
    require_identifier(modid, "modid");
    require_identifier(level, "level");
    const std::string var = xml_escape(stick_line_variable(modid));
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    std::string s = skald_header(modid);
    s += t(2) + "<Dialog Name=\"" + stick_self_node() + "\">\r\n";
    s += t(3) + "<Text Text=\"Stick Fetch (Henry)\" />\r\n";
    s += t(3) + "<Dialogue Type=\"ingame monolog\" TechnicalStatus=\"Enabled\" Initiator=\"NonPlayer\" "
                "ClashPriority=\"Crime\" GesturesNotNeeded=\"true\">\r\n";
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"General\" Included=\"true\" Autoselect=\"true\" Alias=\"" +
         xml_escape(modid + "_" + level + "_stick_self") + "\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    int num = 0;
    for (const StickLineSpec& sp : kStickLineSpecs) {
        ++num;
        const std::string key = modid + "_stick_" + std::string(sp.kind) + "_" + std::to_string(sp.idx);
        char length[32];
        std::snprintf(length, sizeof length, "%.2f", self_seconds(sp.text));
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + var + "')==" + std::to_string(num) +
             "\" EndType=\"EndDialogue\" Name=\"stick_" + std::to_string(num) + "\">\r\n";
        s += t(7) + "<Elements>\r\n";
        s += t(8) + "<Response Role=\"HENRY\" ReferenceLength=\"" + length + "\">\r\n";
        s += t(9) + "<Text StringName=\"" + xml_escape(key) + "\" Text=\"" + xml_escape(sp.text) + "\" />\r\n";
        s += t(8) + "</Response>\r\n";
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</Dialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return s;
}

std::vector<std::pair<std::string, std::string>> stick_self_localization(const std::string& modid) {
    std::vector<std::pair<std::string, std::string>> out;
    for (const StickLineSpec& sp : kStickLineSpecs) {
        out.emplace_back(modid + "_stick_" + std::string(sp.kind) + "_" + std::to_string(sp.idx), sp.text);
    }
    return out;
}

std::string dance_music_node() { return "dance_music"; }
std::string dance_music_variable(const std::string& modid) { return modid + "_dance_music"; }

std::string emit_dance_music_dialogue(const std::string& modid, const std::string& level) {
    require_identifier(modid, "modid");
    require_identifier(level, "level");
    const std::string var = xml_escape(dance_music_variable(modid));
    const std::string key_salt = modid + "_dance_music_saltarello";
    const std::string key_est = modid + "_dance_music_estampie";
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    std::string s = skald_header(modid);
    s += t(2) + "<Dialog Name=\"" + dance_music_node() + "\">\r\n";
    s += t(3) + "<Text Text=\"Dance Music (Tier 1 Native)\" />\r\n";
    s += t(3) + "<Dialogue Type=\"ingame monolog\" TechnicalStatus=\"Enabled\" Initiator=\"NonPlayer\" "
                "ClashPriority=\"Crime\" GesturesNotNeeded=\"true\">\r\n";
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"General\" Included=\"true\" Autoselect=\"true\" Alias=\"" +
         xml_escape(modid + "_" + level + "_dance_music") + "\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    s += t(6) + "<Sequence EntryCondition=\"gvar('" + var + "')==1\" EndType=\"EndDialogue\" Name=\"dance_music_1\">\r\n";
    s += t(7) + "<Elements>\r\n";
    s += t(8) + "<Response Role=\"HENRY\" ReferenceLength=\"49.00\">\r\n";
    s += t(9) + "<Text StringName=\"" + xml_escape(key_salt) + "\" Text=\"Saltarello by Milosz Sienkiewicz\" />\r\n";
    s += t(8) + "</Response>\r\n";
    s += t(7) + "</Elements>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(6) + "<Sequence EntryCondition=\"gvar('" + var + "')==2\" EndType=\"EndDialogue\" Name=\"dance_music_2\">\r\n";
    s += t(7) + "<Elements>\r\n";
    s += t(8) + "<Response Role=\"HENRY\" ReferenceLength=\"49.00\">\r\n";
    s += t(9) + "<Text StringName=\"" + xml_escape(key_est) + "\" Text=\"Estampie by Milosz Sienkiewicz\" />\r\n";
    s += t(8) + "</Response>\r\n";
    s += t(7) + "</Elements>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</Dialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return s;
}

std::vector<std::pair<std::string, std::string>> dance_music_localization(const std::string& modid) {
    return {
        {modid + "_dance_music_saltarello", "Saltarello by Milosz Sienkiewicz"},
        {modid + "_dance_music_estampie", "Estampie by Milosz Sienkiewicz"},
    };
}


std::string talking_variable(const std::string& modid) { return modid + "_talking"; }
std::string qa_npc_variable(const std::string& modid) { return modid + "_qa_npc"; }
std::string qa_met_variable(const std::string& modid) { return modid + "_qa_met"; }
std::string qa_state_variable(const std::string& modid) { return modid + "_qa_state"; }
std::string qa_target_variable(const std::string& modid) { return modid + "_qa_target"; }
std::string qa_msg_variable(const std::string& modid) { return modid + "_qa_msg"; }
std::string qa_tip_variable(const std::string& modid) { return modid + "_qa_tip"; }
std::string qa_drunk_variable(const std::string& modid) { return modid + "_qa_drunk"; }
std::string qa_dance_variable(const std::string& modid) { return modid + "_qa_dance"; }
std::string minstrel_state_variable(const std::string& modid) { return modid + "_minstrel_state"; }
std::string dance_silent_state_variable(const std::string& modid) { return modid + "_dance_silent_state"; }
std::string dance_vip_variable(const std::string& modid, const std::string& tag) {
    return modid + "_dance_vip_" + tag;
}

std::vector<std::pair<std::string, std::string>> dance_localization(const std::string& modid) {
    return {
        {modid + "_dance_ask", "Care to dance?"},
        {modid + "_dance_ask_follow", "Care to dance? (Let him lead)"},
        {modid + "_dance_yes_silent", "(Nods warmly.)"},
        {modid + "_dance_no_silent", "(Shakes head.)"},
        {modid + "_minstrel_pay", "Strike up a lively tune. (2 groschen)"},
        {modid + "_minstrel_broke", "Could you play a tune? (Need 2 groschen)"},
    };
}

namespace {

std::string emit_voice_ns_module(const std::string& modid,
                                 const std::string& ns_name,
                                 const std::vector<std::string>& dialog_nodes) {
    std::string s = skald_header(modid);
    s += "\t\t<Module Name=\"" + xml_escape(ns_name) + "\" VoiceNamespace=\"true\">\r\n";
    s += "\t\t\t<Definitions>\r\n";
    for (const std::string& dn : dialog_nodes) {
        s += "\t\t\t\t<Definition File=\"" + xml_escape(ns_name + "/" + dn + ".xml") + "\" />\r\n";
    }
    s += "\t\t\t</Definitions>\r\n";
    s += "\t\t\t<Nodes>\r\n";
    for (const std::string& dn : dialog_nodes) {
        s += "\t\t\t\t<" + dn + " Name=\"" + dn + "\" />\r\n";
    }
    s += "\t\t\t</Nodes>\r\n";
    s += "\t\t</Module>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return s;
}

std::string emit_vip_dance_fader(const std::string& modid,
                                 const std::string& node_name,
                                 const std::string& role,
                                 const std::string& var_name,
                                 int want_val,
                                 const std::string& exit_script,
                                 const std::string& string_name,
                                 const std::string& fallback_text,
                                 double ref_len,
                                 bool happy,
                                 bool henry_svatba_voiced = false,
                                 bool include_silent_decline = false,
                                 const std::string& silent_decline_exit = "",
                                 bool include_follow = false,
                                 const std::string& follow_exit_script = "") {
    const std::string talk_var = xml_escape(talking_variable(modid));
    const std::string ask_key = xml_escape(modid + "_dance_ask");
    const std::string ask_follow_key = xml_escape(modid + "_dance_ask_follow");
    const std::string r_esc = xml_escape(role);
    const std::string v_esc = xml_escape(var_name);
    std::string s = skald_header(modid);
    s += "\t\t<FaderDialog Name=\"" + xml_escape(node_name) + "\">\r\n";
    s += "\t\t\t<Text Text=\"" + xml_escape(node_name) + "\" />\r\n";
    s += "\t\t\t" + std::string(kMenuDialogue);
    s += "\t\t\t\t<Decision Name=\"dec1\" Priority=\"General\">\r\n";
    s += "\t\t\t\t\t<Sequences>\r\n";
    s += "\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + talk_var + "')!=1 AND gvar('" + v_esc +
         "')==" + std::to_string(want_val) + "\" EndType=\"EndDialogue\" Name=\"seq1\" ExitScript=\"" +
         xml_escape(exit_script) + "\">\r\n";
    s += "\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_key + "\" Text=\"Care to dance?\" />\r\n";
    s += "\t\t\t\t\t\t\t<Elements>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"HENRY\" ReferenceLength=\"1.5\">\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + ask_key + "\" Text=\"Care to dance?\" />\r\n";
    s += "\t\t\t\t\t\t\t\t</Response>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"" + r_esc + "\" ReferenceLength=\"" + trim_number(ref_len) + "\">\r\n";
    if (!string_name.empty()) {
        s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + xml_escape(string_name) + "\" Text=\"" +
             xml_escape(fallback_text) + "\" />\r\n";
    }
    s += "\t\t\t\t\t\t\t\t\t<Commands>";
    s += "<FacialMoodCommand Role=\"" + r_esc + "\" FacialMood=\"" + (happy ? "happy1" : "angry1") + "\" />";
    s += "<CameraCommand Role=\"" + r_esc + "\" CameraType=\"CloseUp\" />";
    s += "</Commands>\r\n";
    s += "\t\t\t\t\t\t\t\t</Response>\r\n";
    s += "\t\t\t\t\t\t\t</Elements>\r\n";
    s += "\t\t\t\t\t\t</Sequence>\r\n";
    if (include_follow) {
        const std::string f_exit = follow_exit_script.empty() ? exit_script : follow_exit_script;
        s += "\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + talk_var + "')!=1 AND gvar('" + v_esc +
             "')==" + std::to_string(want_val) + "\" EndType=\"EndDialogue\" Name=\"seq_follow\" ExitScript=\"" +
             xml_escape(f_exit) + "\">\r\n";
        s += "\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_follow_key +
             "\" Text=\"Care to dance? (Let him lead)\" />\r\n";
        s += "\t\t\t\t\t\t\t<Elements>\r\n";
        s += "\t\t\t\t\t\t\t\t<Response Role=\"HENRY\" ReferenceLength=\"1.5\">\r\n";
        s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + ask_key + "\" Text=\"Care to dance?\" />\r\n";
        s += "\t\t\t\t\t\t\t\t</Response>\r\n";
        s += "\t\t\t\t\t\t\t\t<Response Role=\"" + r_esc + "\" ReferenceLength=\"" + trim_number(ref_len) + "\">\r\n";
        if (!string_name.empty()) {
            s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + xml_escape(string_name) + "\" Text=\"" +
                 xml_escape(fallback_text) + "\" />\r\n";
        }
        s += "\t\t\t\t\t\t\t\t\t<Commands>";
        s += "<FacialMoodCommand Role=\"" + r_esc + "\" FacialMood=\"" + (happy ? "happy1" : "angry1") + "\" />";
        s += "<CameraCommand Role=\"" + r_esc + "\" CameraType=\"CloseUp\" />";
        s += "</Commands>\r\n";
        s += "\t\t\t\t\t\t\t\t</Response>\r\n";
        s += "\t\t\t\t\t\t\t</Elements>\r\n";
        s += "\t\t\t\t\t\t</Sequence>\r\n";
    }
    if (include_silent_decline) {
        s += "\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + talk_var + "')!=1 AND gvar('" + v_esc +
             "')==2\" EndType=\"EndDialogue\" Name=\"seq_no\" ExitScript=\"" +
             xml_escape(silent_decline_exit) + "\">\r\n";
        s += "\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_key + "\" Text=\"Care to dance?\" />\r\n";
        s += "\t\t\t\t\t\t\t<Elements>\r\n";
        s += "\t\t\t\t\t\t\t\t<Response Role=\"HENRY\" ReferenceLength=\"1.5\">\r\n";
        s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + ask_key + "\" Text=\"Care to dance?\" />\r\n";
        s += "\t\t\t\t\t\t\t\t</Response>\r\n";
        s += "\t\t\t\t\t\t\t\t<Response Role=\"" + r_esc + "\" ReferenceLength=\"1.6\">\r\n";
        s += "\t\t\t\t\t\t\t\t\t<Commands><FacialMoodCommand Role=\"" + r_esc +
             "\" FacialMood=\"angry1\" /><CameraCommand Role=\"" + r_esc +
             "\" CameraType=\"CloseUp\" /></Commands>\r\n";
        s += "\t\t\t\t\t\t\t\t</Response>\r\n";
        s += "\t\t\t\t\t\t\t</Elements>\r\n";
        s += "\t\t\t\t\t\t</Sequence>\r\n";
    }
    s += "\t\t\t\t\t</Sequences>\r\n";
    s += "\t\t\t\t</Decision>\r\n";
    s += "\t\t\t</Dialogue>\r\n";
    s += "\t\t</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    s = voiced_dialogue(s, "npc", "");
    // Strip leading tab indentation per line to shrink Skald XML parsing overhead.
    std::string compact;
    compact.reserve(s.size());
    bool line_start = true;
    for (char c : s) {
        if (line_start && c == '\t') continue;
        compact.push_back(c);
        line_start = (c == '\n');
    }
    return compact;
}

std::string emit_minstrel_talk_xml(const std::string& modid) {
    const std::string talk_var = xml_escape(talking_variable(modid));
    const std::string m_var = xml_escape(minstrel_state_variable(modid));
    const std::string role = xml_escape(minstrel_role(modid));
    const std::string pay_k = xml_escape(modid + "_minstrel_pay");
    const std::string broke_k = xml_escape(modid + "_minstrel_broke");
    std::string s = skald_header(modid);
    s += "\t\t<FaderDialog Name=\"minstrel_talk\">\r\n";
    s += "\t\t\t<Text Text=\"minstrel_talk\" />\r\n";
    s += "\t\t\t" + std::string(kMenuDialogue);
    s += "\t\t\t\t<Decision Name=\"dec1\" Priority=\"General\">\r\n";
    s += "\t\t\t\t\t<Sequences>\r\n";
    s += "\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + talk_var + "')!=1 AND gvar('" + m_var +
         "')==1\" EndType=\"EndDialogue\" Name=\"pay_tune\" ExitScript=\"Moonshine.MinstrelPayTune()\">\r\n";
    s += "\t\t\t\t\t\t\t<UiPrompt StringName=\"" + pay_k + "\" Text=\"Strike up a lively tune. (2 groschen)\" />\r\n";
    s += "\t\t\t\t\t\t\t<Elements>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"HENRY\" />\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"" + role + "\" ReferenceLength=\"1.7\">\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Commands><FacialMoodCommand Role=\"" + role + "\" FacialMood=\"happy1\" />"
         "<AnimationHeadCommand Role=\"" + role + "\" Delay=\"0.15\" FragmentId=\"ADLG_FA_Smile\" "
         "Guid=\"3213f1a5-7cef-42a5-a0ab-01b102460ffc\" Variant=\"1\" />"
         "<CameraCommand Role=\"" + role + "\" CameraType=\"CloseUp\" /></Commands>\r\n";
    s += "\t\t\t\t\t\t\t\t</Response>\r\n";
    s += "\t\t\t\t\t\t\t</Elements>\r\n";
    s += "\t\t\t\t\t\t</Sequence>\r\n";
    s += "\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + talk_var + "')!=1 AND gvar('" + m_var +
         "')==2\" EndType=\"EndDialogue\" Name=\"broke_tune\" ExitScript=\"Moonshine.MinstrelNoCoin()\">\r\n";
    s += "\t\t\t\t\t\t\t<UiPrompt StringName=\"" + broke_k + "\" Text=\"Could you play a tune? (Need 2 groschen)\" />\r\n";
    s += "\t\t\t\t\t\t\t<Elements>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"HENRY\" />\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"" + role + "\" ReferenceLength=\"1.5\">\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Commands><FacialMoodCommand Role=\"" + role + "\" FacialMood=\"angry1\" />"
         "<CameraCommand Role=\"" + role + "\" CameraType=\"CloseUp\" /></Commands>\r\n";
    s += "\t\t\t\t\t\t\t\t</Response>\r\n";
    s += "\t\t\t\t\t\t\t</Elements>\r\n";
    s += "\t\t\t\t\t\t</Sequence>\r\n";
    s += "\t\t\t\t\t</Sequences>\r\n";
    s += "\t\t\t\t</Decision>\r\n";
    s += "\t\t\t</Dialogue>\r\n";
    s += "\t\t</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    s = voiced_dialogue(s, "npc", "");
    // Strip leading tab indentation per line to shrink Skald XML parsing overhead.
    std::string compact;
    compact.reserve(s.size());
    bool line_start = true;
    for (char c : s) {
        if (line_start && c == '\t') continue;
        compact.push_back(c);
        line_start = (c == '\n');
    }
    return compact;
}

std::string emit_dance_silent_talk_xml(const std::string& modid) {
    const std::string talk_var = xml_escape(talking_variable(modid));
    const std::string s_var = xml_escape(dance_silent_state_variable(modid));
    const std::string role = xml_escape(dance_silent_role(modid));
    const std::string ask_k = xml_escape(modid + "_dance_ask");
    const std::string ask_f_k = xml_escape(modid + "_dance_ask_follow");
    const std::string yes_k = xml_escape(modid + "_dance_yes_silent");
    const std::string no_k = xml_escape(modid + "_dance_no_silent");
    std::string s = skald_header(modid);
    s += "\t\t<FaderDialog Name=\"dance_silent_talk_v\">\r\n";
    s += "\t\t\t<Text Text=\"dance_silent_talk_v\" />\r\n";
    s += "\t\t\t" + std::string(kMenuDialogue);
    s += "\t\t\t\t<Decision Name=\"dec1\" Priority=\"General\">\r\n";
    s += "\t\t\t\t\t<Sequences>\r\n";
    s += "\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + talk_var + "')!=1 AND (gvar('" + s_var +
         "')==1 OR gvar('" + s_var + "')==3)\" EndType=\"EndDialogue\" Name=\"dance_yes\" ExitScript=\"Moonshine.SilentDanceAccept()\">\r\n";
    s += "\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_k + "\" Text=\"Care to dance?\" />\r\n";
    s += "\t\t\t\t\t\t\t<Elements>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"HENRY\" ReferenceLength=\"1.5\">\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + ask_k + "\" Text=\"Care to dance?\" />\r\n";
    s += "\t\t\t\t\t\t\t\t</Response>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"" + role + "\" ReferenceLength=\"1.8\">\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + yes_k + "\" Text=\"(Nods warmly.)\" />\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Commands><FacialMoodCommand Role=\"" + role + "\" FacialMood=\"happy1\" />"
         "<AnimationHeadCommand Role=\"" + role + "\" Delay=\"0.15\" FragmentId=\"ADLG_FA_Smile\" "
         "Guid=\"3213f1a5-7cef-42a5-a0ab-01b102460ffc\" Variant=\"1\" />"
         "<CameraCommand Role=\"" + role + "\" CameraType=\"CloseUp\" /></Commands>\r\n";
    s += "\t\t\t\t\t\t\t\t</Response>\r\n";
    s += "\t\t\t\t\t\t\t</Elements>\r\n";
    s += "\t\t\t\t\t\t</Sequence>\r\n";
    s += "\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + talk_var + "')!=1 AND gvar('" + s_var +
         "')==3\" EndType=\"EndDialogue\" Name=\"dance_yes_follow\" ExitScript=\"Moonshine.SilentDanceAccept('follow')\">\r\n";
    s += "\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_f_k + "\" Text=\"Care to dance? (Let him lead)\" />\r\n";
    s += "\t\t\t\t\t\t\t<Elements>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"HENRY\" ReferenceLength=\"1.5\">\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + ask_k + "\" Text=\"Care to dance?\" />\r\n";
    s += "\t\t\t\t\t\t\t\t</Response>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"" + role + "\" ReferenceLength=\"1.8\">\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + yes_k + "\" Text=\"(Nods warmly.)\" />\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Commands><FacialMoodCommand Role=\"" + role + "\" FacialMood=\"happy1\" />"
         "<AnimationHeadCommand Role=\"" + role + "\" Delay=\"0.15\" FragmentId=\"ADLG_FA_Smile\" "
         "Guid=\"3213f1a5-7cef-42a5-a0ab-01b102460ffc\" Variant=\"1\" />"
         "<CameraCommand Role=\"" + role + "\" CameraType=\"CloseUp\" /></Commands>\r\n";
    s += "\t\t\t\t\t\t\t\t</Response>\r\n";
    s += "\t\t\t\t\t\t\t</Elements>\r\n";
    s += "\t\t\t\t\t\t</Sequence>\r\n";
    s += "\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + talk_var + "')!=1 AND (gvar('" + s_var +
         "')==2 OR gvar('" + s_var + "')==4)\" EndType=\"EndDialogue\" Name=\"dance_no\" ExitScript=\"Moonshine.SilentDanceRefuse()\">\r\n";
    s += "\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_k + "\" Text=\"Care to dance?\" />\r\n";
    s += "\t\t\t\t\t\t\t<Elements>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"HENRY\" ReferenceLength=\"1.5\">\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + ask_k + "\" Text=\"Care to dance?\" />\r\n";
    s += "\t\t\t\t\t\t\t\t</Response>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"" + role + "\" ReferenceLength=\"2.2\">\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + no_k + "\" Text=\"(Shakes head.)\" />\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Commands><FacialMoodCommand Role=\"" + role + "\" FacialMood=\"angry1\" />"
         "<AnimationHeadCommand Role=\"" + role + "\" Delay=\"0.1\" FragmentId=\"ADLG_Disagree\" "
         "Guid=\"4d177964-b54a-d919-9459-ebcec124645f\" Variant=\"1\" />"
         "<CameraCommand Role=\"" + role + "\" CameraType=\"CloseUp\" /></Commands>\r\n";
    s += "\t\t\t\t\t\t\t\t</Response>\r\n";
    s += "\t\t\t\t\t\t\t</Elements>\r\n";
    s += "\t\t\t\t\t\t</Sequence>\r\n";
    s += "\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + talk_var + "')!=1 AND gvar('" + s_var +
         "')==4\" EndType=\"EndDialogue\" Name=\"dance_no_follow\" ExitScript=\"Moonshine.SilentDanceRefuse()\">\r\n";
    s += "\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_f_k + "\" Text=\"Care to dance? (Let him lead)\" />\r\n";
    s += "\t\t\t\t\t\t\t<Elements>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"HENRY\" ReferenceLength=\"1.5\">\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + ask_k + "\" Text=\"Care to dance?\" />\r\n";
    s += "\t\t\t\t\t\t\t\t</Response>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"" + role + "\" ReferenceLength=\"2.2\">\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Text StringName=\"" + no_k + "\" Text=\"(Shakes head.)\" />\r\n";
    s += "\t\t\t\t\t\t\t\t\t<Commands><FacialMoodCommand Role=\"" + role + "\" FacialMood=\"angry1\" />"
         "<AnimationHeadCommand Role=\"" + role + "\" Delay=\"0.1\" FragmentId=\"ADLG_Disagree\" "
         "Guid=\"4d177964-b54a-d919-9459-ebcec124645f\" Variant=\"1\" />"
         "<CameraCommand Role=\"" + role + "\" CameraType=\"CloseUp\" /></Commands>\r\n";
    s += "\t\t\t\t\t\t\t\t</Response>\r\n";
    s += "\t\t\t\t\t\t\t</Elements>\r\n";
    s += "\t\t\t\t\t\t</Sequence>\r\n";
    s += "\t\t\t\t\t</Sequences>\r\n";
    s += "\t\t\t\t</Decision>\r\n";
    s += "\t\t\t</Dialogue>\r\n";
    s += "\t\t</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    s = voiced_dialogue(s, "npc", "");
    // Strip leading tab indentation per line to shrink Skald XML parsing overhead.
    std::string compact;
    compact.reserve(s.size());
    bool line_start = true;
    for (char c : s) {
        if (line_start && c == '\t') continue;
        compact.push_back(c);
        line_start = (c == '\n');
    }
    return compact;
}

}  // namespace

std::vector<std::pair<std::string, std::string>> emit_dance_dialogues_for_level(
    const std::string& modid, const std::string& level) {
    std::vector<std::pair<std::string, std::string>> files;
    files.emplace_back("minstrel_talk.xml", emit_minstrel_talk_xml(modid));
    files.emplace_back("dance_silent_talk_v.xml", emit_dance_silent_talk_xml(modid));

    const auto vvar = [&](const char* tag) { return dance_vip_variable(modid, tag); };

    if (level == "kutnohorsko") {
        files.emplace_back("zikmunduvTabor.xml",
                           emit_voice_ns_module(modid, "zikmunduvTabor", {"dance_kat_yes_v"}));
        files.emplace_back(
            "zikmunduvTabor/dance_kat_yes_v.xml",
            emit_vip_dance_fader(modid, "dance_kat_yes_v", "MOONSHINE_DANCE_KATERINA",
                                 vvar("katerina"), 1, "Moonshine.VipDanceAccept('ttro_katerina')",
                                 "cust_katerina_no_dobre_ty_VrTz",
                                 "Very well, my bold blacksmith, as you wish...", 4.18, true));

        files.emplace_back("prijezdNaSuchdol.xml",
                           emit_voice_ns_module(modid, "prijezdNaSuchdol", {"dance_kat_no_v"}));
        files.emplace_back(
            "prijezdNaSuchdol/dance_kat_no_v.xml",
            emit_vip_dance_fader(modid, "dance_kat_no_v", "MOONSHINE_DANCE_KATERINA",
                                 vvar("katerina"), 2, "Moonshine.VipDanceRefuse('ttro_katerina')",
                                 "kate_katerina_promin_ale__u8hh",
                                 "Not now, thanks. Some other time maybe...", 3.99, false));

        files.emplace_back("finale.xml",
                           emit_voice_ns_module(modid, "finale", {"dance_hans_kh_yes_v"}));
        files.emplace_back(
            "finale/dance_hans_kh_yes_v.xml",
            emit_vip_dance_fader(modid, "dance_hans_kh_yes_v", "MOONSHINE_DANCE_PTACEK",
                                 vvar("ptacek"), 1, "Moonshine.VipDanceAccept('tkop_ptacek')",
                                 "s_pt_ptacek_proc_ne_to_bu_qIgN",
                                 "Why not? That's kind of you.", 2.2, true,
                                 false, false, "", true,
                                 "Moonshine.VipDanceAccept('tkop_ptacek', 'follow')"));

        files.emplace_back("utokNaMalesov.xml",
                           emit_voice_ns_module(modid, "utokNaMalesov", {"dance_hans_kh_no_v"}));
        files.emplace_back(
            "utokNaMalesov/dance_hans_kh_no_v.xml",
            emit_vip_dance_fader(modid, "dance_hans_kh_no_v", "MOONSHINE_DANCE_PTACEK",
                                 vvar("ptacek"), 2, "Moonshine.VipDanceRefuse('tkop_ptacek')",
                                 "ptac_ptacek_ted_ne_jindro_8GI0", "Not now, Henry.", 1.6, false,
                                 false, false, "", true,
                                 "Moonshine.VipDanceRefuse('tkop_ptacek')"));

        files.emplace_back("rozinaKniha.xml",
                           emit_voice_ns_module(modid, "rozinaKniha", {"dance_roza_yes_v"}));
        files.emplace_back(
            "rozinaKniha/dance_roza_yes_v.xml",
            emit_vip_dance_fader(modid, "dance_roza_yes_v", "MOONSHINE_DANCE_ROZA",
                                 vvar("roza"), 1, "Moonshine.VipDanceAccept('kkut_rozaRuthard')",
                                 "ph_r_roza_ruth_no_tak_dob_NAzq",
                                 "Very well, then. It'd just be a bit of a tease anyway...", 3.2,
                                 true));

        files.emplace_back("papezskyLegat.xml",
                           emit_voice_ns_module(modid, "papezskyLegat", {"dance_roza_no_v"}));
        files.emplace_back(
            "papezskyLegat/dance_roza_no_v.xml",
            emit_vip_dance_fader(modid, "dance_roza_no_v", "MOONSHINE_DANCE_ROZA",
                                 vvar("roza"), 2, "Moonshine.VipDanceRefuse('kkut_rozaRuthard')",
                                 "proz_roza_ruth_rada_bych__Tp4o",
                                 "Would you please leave me alone?", 2.2, false));
    } else if (level == "trosecko") {
        files.emplace_back("prepadeni.xml",
                           emit_voice_ns_module(modid, "prepadeni", {"dance_hans_tr_yes_v"}));
        files.emplace_back(
            "prepadeni/dance_hans_tr_yes_v.xml",
            emit_vip_dance_fader(modid, "dance_hans_tr_yes_v", "MOONSHINE_DANCE_PTACEK",
                                 vvar("ptacek"), 1, "Moonshine.VipDanceAccept('tkop_ptacek')",
                                 "ptac_ptacek_no_tak_pojd_HqVh", "Alright, come on then!", 1.51,
                                 true, false, false, "", true,
                                 "Moonshine.VipDanceAccept('tkop_ptacek', 'follow')"));

        files.emplace_back(
            "svatba.xml",
            emit_voice_ns_module(modid, "svatba",
                                 {"dance_hans_tr_no_v", "dance_myska_v", "dance_doubravka_v"}));
        files.emplace_back(
            "svatba/dance_hans_tr_no_v.xml",
            emit_vip_dance_fader(modid, "dance_hans_tr_no_v", "MOONSHINE_DANCE_PTACEK",
                                 vvar("ptacek"), 2, "Moonshine.VipDanceRefuse('tkop_ptacek')",
                                 "s_pt_ptacek_ted_tancim_s__L2zX",
                                 "I'm dancing with a lady now. You'll have to wait.", 2.44, false,
                                 true, false, "", true,
                                 "Moonshine.VipDanceRefuse('tkop_ptacek')"));
        files.emplace_back(
            "svatba/dance_myska_v.xml",
            emit_vip_dance_fader(modid, "dance_myska_v", "MOONSHINE_DANCE_MYSKA", vvar("myska"), 1,
                                 "Moonshine.VipDanceAccept('tsem_woman_2')",
                                 "s_my_dcera_kuc_ale_ted_to_3DOp",
                                 "Let's leave it for now and go and dance!", 2.3, true, true, true,
                                 "Moonshine.VipDanceRefuse('tsem_woman_2')"));
        files.emplace_back(
            "svatba/dance_doubravka_v.xml",
            emit_vip_dance_fader(modid, "dance_doubravka_v", "MOONSHINE_DANCE_DOUBRAVKA",
                                 vvar("doubravka"), 1, "Moonshine.VipDanceAccept('tsla_woman_2')",
                                 "vyzv_nesikovna_takze_jdem_uI2P", "So, shall we dance?", 1.73,
                                 true, true, true, "Moonshine.VipDanceRefuse('tsla_woman_2')"));

        files.emplace_back("nebakovObrana.xml",
                           emit_voice_ns_module(modid, "nebakovObrana", {"dance_klara_v"}));
        files.emplace_back(
            "nebakovObrana/dance_klara_v.xml",
            emit_vip_dance_fader(modid, "dance_klara_v", "MOONSHINE_DANCE_KLARA", vvar("klara"), 1,
                                 "Moonshine.VipDanceAccept('tneb_klara')",
                                 "os_k_klara_tak_dobre_Imdz", "Alright, then...", 0.88, true, false,
                                 true, "Moonshine.VipDanceRefuse('tneb_klara')"));
    }
    return files;
}
std::string qa_slot_variable(const std::string& modid, int slot) {
    return modid + "_qa_s" + std::to_string(slot);
}

std::string qa_line_key(const std::string& modid, const std::string& soul, const std::string& field) {
    return modid + "_qa_" + soul + "_" + field;
}

std::vector<std::pair<std::string, std::string>> qa_localization(
    const std::string& modid, const std::vector<QaNpc>& qa_npcs) {
    std::vector<std::pair<std::string, std::string>> out;
    if (qa_npcs.empty()) return out;
    out.push_back({modid + "_qa_ask_about", "Tell me about yourself."});
    out.push_back({modid + "_qa_ask_q", "I'd like to ask you a question."});
    out.push_back({modid + "_qa_back", "Let's talk of something else."});
    out.push_back({modid + "_qa_accept_def", "Very well, I'll do it."});
    out.push_back({modid + "_qa_decline_def", "Not right now."});
    out.push_back({modid + "_qa_complete_def", "I've done what you asked."});
    out.push_back({modid + "_qa_leave", "I'll be on my way."});
    out.push_back({modid + "_qa_say", "(Say something else)"});
    out.push_back({"ui_mn_qa_pray", "Say a prayer"});
    out.push_back({"ui_mn_qa_praying", "You kneel and say a quiet prayer..."});
    out.push_back({"ui_mn_qa_dropoff", "Leave parcel"});
    out.push_back({"ui_mn_qa_dropped", "You leave the parcel at the spot."});
    out.push_back({"ui_mn_qa_writing", "You pen the letter..."});
    out.push_back({"ui_mn_qa_favor_done", "Favor completed. Return to ask your questions."});
    out.push_back({"ui_mn_qa_favor_expired", "You took too long to keep your word. Word of it has spread."});
    out.push_back({"ui_mn_qa_beggar_thanks", "They thank you warmly and are ready to answer your questions."});
    out.push_back({modid + "_qa_alms_p", "I'd like to give you something."});
    out.push_back({modid + "_qa_alms_coin", "Coin."});
    out.push_back({modid + "_qa_alms_c1", "Give 1 Groschen."});
    out.push_back({modid + "_qa_alms_c1_s", "Here's a groschen for you."});
    out.push_back({modid + "_qa_alms_c5", "Give 5 Groschen."});
    out.push_back({modid + "_qa_alms_c5_s", "Here's five groschen for you."});
    out.push_back({modid + "_qa_alms_c10", "Give 10 Groschen."});
    out.push_back({modid + "_qa_alms_c10_s", "Here's ten groschen—buy yourself a proper meal."});
    out.push_back({modid + "_qa_alms_food", "Food."});
    out.push_back({modid + "_qa_alms_food_s", "Here, take something to eat."});
    out.push_back({modid + "_qa_alms_drink", "Drink."});
    out.push_back({modid + "_qa_alms_drink_s", "Here, have something to drink."});
    out.push_back({modid + "_qa_alms_cloth", "Clothing."});
    out.push_back({modid + "_qa_alms_cloth_s", "Here, take some clothes to keep warm."});
    out.push_back({modid + "_qa_alms_back", "I've changed my mind."});
    out.push_back({modid + "_qa_beggar_thanks_r", "God bless you, kind sir! That's a true mercy—ask me whatever you wish."});
    out.push_back({modid + "_qa_beggar_thanks_r_drk", "God bless you, kind sir! That's a true mercy—ask me whatever you wish."});
    out.push_back({modid + "_qa_tip_nodir", "Thanks, I'll keep an eye out for them."});
    out.push_back({modid + "_qa_rep_refusal", "I've heard about your doings around here. I'm not trusting you to carry anything of mine."});
    out.push_back({modid + "_qa_t_deliv_p", "I have a wrapped parcel to deliver to you."});
    out.push_back({modid + "_qa_t_deliv_r", "Ah, thank you for bringing that over. Let them know I received it safely."});
    out.push_back({modid + "_qa_t_msg_p", "I've a message to pass along to you."});
    out.push_back({modid + "_qa_t_msg_r", "I see. Thank you for bringing me word—tell them I understood."});
    out.push_back({modid + "_qa_t_tab_p", "I'm here to settle a tavern tab on someone's behalf."});
    out.push_back({modid + "_qa_t_tab_r", "Coin's coin—their tab is settled. You can tell them they're clear."});
    out.push_back({modid + "_qa_t_col_p", "Someone says you owe them coin—I'm here to collect."});
    out.push_back({modid + "_qa_t_col_r", "Fine, fine—take it and tell them we're square. I want no trouble."});
    out.push_back({modid + "_qa_t_chk_p", "Someone sent me to check in and make sure you're alright."});
    out.push_back({modid + "_qa_t_chk_r", "Still on my feet, as you can see. Tell them there's no need to fret."});
    for (const QaNpc& q : qa_npcs) {
        if (!q.greet_first.empty()) out.push_back({qa_line_key(modid, q.soul_name, "g0"), q.greet_first});
        if (!q.greet_repeat.empty() && q.greet_repeat != q.greet_first) {
            out.push_back({qa_line_key(modid, q.soul_name, "g1"), q.greet_repeat});
        }
        if (!q.about.empty()) out.push_back({qa_line_key(modid, q.soul_name, "about"), q.about});
        if (q.favor.present) {
            const QaFavor& f = q.favor;
            auto add = [&](const char* fld, const std::string& txt) {
                if (!txt.empty()) out.push_back({qa_line_key(modid, q.soul_name, fld), txt});
            };
            add("f_flat", f.flat_refusal_line);
            add("f_cha", f.charisma_refusal);
            add("f_byp", f.bypass_line);
            add("f_pitch", f.refusal_pitch);
            add("f_acc_p", f.accept_prompt);
            add("f_acc_r", f.accept_reply);
            add("f_dec_p", f.decline_prompt);
            add("f_rem", f.reminder_line);
            add("f_cmp_p", f.complete_prompt);
            add("f_cmp_r", f.complete_reply);
            add("f_diag_p", f.task_diag_prompt);
            add("f_diag_y", f.task_diag_yes);
            add("f_diag_n", f.task_diag_no);
            add("t_msg", f.task_message);
            for (std::size_t li = 0; li < f.letter_stages.size(); ++li) {
                const std::string pfx = "wl" + std::to_string(li + 1) + "_";
                add((pfx + "npc").c_str(), f.letter_stages[li].npc_line);
                add((pfx + "lit").c_str(), f.letter_stages[li].lit_prompt);
                add((pfx + "imp").c_str(), f.letter_stages[li].imp_prompt);
                add((pfx + "dec_p").c_str(), f.letter_stages[li].dec_prompt);
                add((pfx + "dec_s").c_str(), f.letter_stages[li].dec_spoken);
            }
        }
        for (const QaPair& pr : q.pairs) {
            const std::string sn = std::to_string(pr.slot);
            out.push_back({qa_line_key(modid, q.soul_name, "q" + sn), pr.question});
            out.push_back({qa_line_key(modid, q.soul_name, "a" + sn), pr.answer});
        }
        if (q.tip.present) {
            out.push_back({qa_line_key(modid, q.soul_name, "tip_q"), q.tip.question});
            out.push_back({qa_line_key(modid, q.soul_name, "tip_a"), q.tip.answer});
            if (!q.tip.is_tipster && !q.tip.dir_prompt.empty() && !q.tip.dir_reply.empty()) {
                out.push_back({qa_line_key(modid, q.soul_name, "tip_dp"), q.tip.dir_prompt});
                out.push_back({qa_line_key(modid, q.soul_name, "tip_dr"), q.tip.dir_reply});
            }
        }
        if (q.is_beggar && !q.favor.flat_refusal) {
            auto add_drk = [&](const std::string& fld, const std::string& txt) {
                if (!txt.empty()) out.push_back({qa_line_key(modid, q.soul_name, fld + "_drk"), txt});
            };
            add_drk("g0", q.greet_first);
            if (!q.greet_repeat.empty() && q.greet_repeat != q.greet_first) add_drk("g1", q.greet_repeat);
            add_drk("about", q.about);
            if (q.favor.present) {
                const QaFavor& f = q.favor;
                add_drk("f_byp", f.bypass_line);
                add_drk("f_pitch", f.refusal_pitch);
                add_drk("f_acc_r", f.accept_reply);
                add_drk("f_rem", f.reminder_line);
                add_drk("f_cmp_r", f.complete_reply);
                add_drk("f_diag_y", f.task_diag_yes);
                add_drk("f_diag_n", f.task_diag_no);
                for (std::size_t li = 0; li < f.letter_stages.size(); ++li) {
                    add_drk("wl" + std::to_string(li + 1) + "_npc", f.letter_stages[li].npc_line);
                }
            }
            for (const QaPair& pr : q.pairs) {
                add_drk("a" + std::to_string(pr.slot), pr.answer);
            }
            if (q.tip.present) {
                add_drk("tip_a", q.tip.answer);
                if (!q.tip.is_tipster && !q.tip.dir_prompt.empty() && !q.tip.dir_reply.empty()) {
                    add_drk("tip_dr", q.tip.dir_reply);
                }
            }
        }
    }
    return out;
}

std::string face_variable(const std::string& modid) { return modid + "_face"; }

// One Autoselect sequence per value of gvar('<modid>_face'). Commands on a response
// are static, so switching expression means switching sequence, the same way the
// hold loop already switches on gvar('<modid>_talking'). Codes are the index in
// this table; Lua's Face() / Speak() write that integer and nothing else.
//
// Idle is camera only. Speak is the OpenMouth/Hmm stack that already read as a
// talking mouth on a wordless beat. Moods are FacialMoodCommand, which need no
// guid. Head clips are AnimationHeadCommand; guid and variant are copied from a
// shipped line and name the clip, not the character.
//
// customLipSync is omitted on purpose: shipped lines use it to suppress ordinary
// lipsync (laugh, drink, silence), not to start talking.
const FaceDef kFaces[] = {
    {"idle", FaceDef::Idle, nullptr, nullptr, nullptr, nullptr},
    {"speak", FaceDef::Speak, nullptr, nullptr, nullptr, nullptr},

    {"thinking1", FaceDef::Mood, "thinking1", nullptr, nullptr, nullptr},
    {"thinking2", FaceDef::Mood, "thinking2", nullptr, nullptr, nullptr},
    {"thinking3", FaceDef::Mood, "thinking3", nullptr, nullptr, nullptr},
    {"happy1", FaceDef::Mood, "happy1", nullptr, nullptr, nullptr},
    {"happy2", FaceDef::Mood, "happy2", nullptr, nullptr, nullptr},
    {"happy3", FaceDef::Mood, "happy3", nullptr, nullptr, nullptr},
    {"angry1", FaceDef::Mood, "angry1", nullptr, nullptr, nullptr},
    {"angry2", FaceDef::Mood, "angry2", nullptr, nullptr, nullptr},
    {"angry3", FaceDef::Mood, "angry3", nullptr, nullptr, nullptr},
    {"nervous1", FaceDef::Mood, "nervous1", nullptr, nullptr, nullptr},
    {"nervous2", FaceDef::Mood, "nervous2", nullptr, nullptr, nullptr},
    {"nervous3", FaceDef::Mood, "nervous3", nullptr, nullptr, nullptr},
    {"sad1", FaceDef::Mood, "sad1", nullptr, nullptr, nullptr},
    {"sad2", FaceDef::Mood, "sad2", nullptr, nullptr, nullptr},
    {"sad3", FaceDef::Mood, "sad3", nullptr, nullptr, nullptr},
    {"arrogant1", FaceDef::Mood, "arrogant1", nullptr, nullptr, nullptr},
    {"arrogant2", FaceDef::Mood, "arrogant2", nullptr, nullptr, nullptr},
    {"arrogant3", FaceDef::Mood, "arrogant3", nullptr, nullptr, nullptr},
    {"confusion1", FaceDef::Mood, "confusion1", nullptr, nullptr, nullptr},
    {"confusion2", FaceDef::Mood, "confusion2", nullptr, nullptr, nullptr},
    {"confusion3", FaceDef::Mood, "confusion3", nullptr, nullptr, nullptr},
    {"neutral", FaceDef::Mood, "neutral", nullptr, nullptr, nullptr},
    {"yell", FaceDef::Mood, "yell", nullptr, nullptr, nullptr},
    {"whisper", FaceDef::Mood, "whisper", nullptr, nullptr, nullptr},

    {"smile", FaceDef::Head, nullptr, "ADLG_FA_Smile",
     "3213f1a5-7cef-42a5-a0ab-01b102460ffc", "1"},
    {"smile_teeth", FaceDef::Head, nullptr, "ADLG_FA_SmileTeeth",
     "c82caf95-869f-4844-b809-a31d53223f1b", "3"},
    {"smile_forced", FaceDef::Head, nullptr, "ADLG_FA_SmileForced",
     "1a0c3261-1c40-41f6-b231-282929ff99a4", "1"},
    {"laugh", FaceDef::Head, nullptr, "ADLG_FA_Laugh",
     "9612b042-252b-4f80-b303-5a4cdf0d3adb", "1"},
    {"haha", FaceDef::Head, nullptr, "ADLG_FA_Haha",
     "feebdd52-d36a-4b63-a107-c97e942887a7", "1"},
    {"haha_evil", FaceDef::Head, nullptr, "ADLG_FA_HahaEvil",
     "380b99fa-060b-432e-846a-0694d9645854", "0"},
    {"sigh", FaceDef::Head, nullptr, "ADLG_FA_Sigh",
     "549cfbd4-f1db-4883-a27d-a482ba56fe7b", "0"},
    {"surprise", FaceDef::Head, nullptr, "ADLG_FA_Surprise",
     "aa9827dc-8a8d-4799-a681-11bf3b0e8c73", "7"},
    {"annoyed", FaceDef::Head, nullptr, "ADLG_FA_Annoyed",
     "58af5ebf-08bc-4e4b-8e0e-e0d88d2135ae", "2"},
    {"suspicious", FaceDef::Head, nullptr, "ADLG_FA_Suspicious",
     "a451da38-f7ed-453e-9508-cae8f8692b3a", "0"},
    {"disgust", FaceDef::Head, nullptr, "ADLG_FA_Disgust",
     "94596c54-c8c8-4d47-b90d-5185dd8db46a", "0"},
    {"disgust_taste", FaceDef::Head, nullptr, "ADLG_FA_DisgustTaste",
     "a294381c-6288-4e5a-ab94-11881c5bca0e", "2"},
    {"wink", FaceDef::Head, nullptr, "ADLG_FA_Wink",
     "1fe4c3eb-c034-4b2c-a31b-cb1aee640dd8", "0"},
    {"wink_surprised", FaceDef::Head, nullptr, "ADLG_FA_WinkSurprised",
     "e662c989-944b-4be3-82b2-228c925506b1", "1"},
    {"eyebrows", FaceDef::Head, nullptr, "ADLG_FA_EyebrowsRaise",
     "6e30f870-e652-4054-abc7-46ae86863652", "0"},
    {"eyebrow_left", FaceDef::Head, nullptr, "ADLG_FA_EyebrowRaise_Left",
     "58bccf36-fb2d-4a50-8616-916837cc774d", "0"},
    {"eyebrow_right", FaceDef::Head, nullptr, "ADLG_FA_EyebrowRaise_Right",
     "af7eb8d8-db3a-404a-9b2e-312c0f795776", "0"},
    {"hmm", FaceDef::Head, nullptr, "ADLG_FA_Hmm",
     "bac33065-1c6c-4def-969b-86d9bf436af1", "1"},
    {"hmm_suspicious", FaceDef::Head, nullptr, "ADLG_FA_HmmSuspicious",
     "d9ab3809-c4ba-4bef-82b3-1e2500904988", "1"},
    {"open_mouth", FaceDef::Head, nullptr, "ADLG_FA_OpenMouth",
     "79fbefd0-5b94-4a4e-9efa-650bcdddd59d", "0"},
    {"shrug", FaceDef::Head, nullptr, "ADLG_FA_IDontKnow",
     "d227ac07-3fc2-4fe1-892a-712f70fd76a1", "1"},
    {"awkward", FaceDef::Head, nullptr, "ADLG_FA_Awkward",
     "8410c1c8-cfc7-41ef-bd65-24c4d7026e52", "0"},
    {"cough", FaceDef::Head, nullptr, "ADLG_FA_Cough",
     "deaabd21-879f-410e-8842-636e2b789de6", "0"},
    {"chew", FaceDef::Head, nullptr, "ADLG_FA_Chew",
     "66c129fa-b544-4f72-ba30-84ebb8442520", "1"},
    {"give_up", FaceDef::Head, nullptr, "ADLG_FA_GiveUpTalk",
     "63fe3fcf-3a8d-4fc3-94c0-0ef90454bc4b", "0"},
};

const int kFaceCount = static_cast<int>(sizeof(kFaces) / sizeof(kFaces[0]));

std::string dialogue_hold_key(const std::string& modid, const std::string& name) {
    return modid + "_" + name + "_hold";
}

std::string menu_row_key(const std::string& modid, int row) {
    return modid + "_menu_" + std::to_string(row);
}

std::string emit_dialogue(const std::string& modid,
                          const std::string& name,
                          const std::string& role,
                          double beat_seconds,
                          const std::vector<QuestBeat>& beats,
                          const std::vector<QaNpc>& qa_npcs,
                          bool is_qa_shard,
                          std::size_t shard_idx) {
    if (beat_seconds <= 0) throw std::runtime_error("a beat needs a length in seconds");
    require_identifier(role, "dialogue role");

    std::string s = skald_header(modid);
    // FaderDialog, not Dialog. The element name is what decides whether this is a
    // conversation or a remark: of the shipped player-initiated dialogues that
    // offer a prompt and move the camera, 173 are FaderDialog against 11 Dialog,
    // while 254 plain Dialogs offer neither. Every real conversation read while
    // working this out, from sitting on a bench to talking round Benedikt, is a
    // FaderDialog.
    s += "\t\t<FaderDialog Name=\"" + xml_escape(name) + "\">\r\n";
    // One Out trigger per quest beat, fired by the sequence of the same name below
    // and wired into the quest by the project. Ports come before Text in every
    // shipped dialogue that has them.
    if (!beats.empty()) {
        s += "\t\t\t<Ports>\r\n";
        for (const QuestBeat& b : beats) {
            s += "\t\t\t\t<Port Name=\"" + xml_escape(quest_port(b)) +
                 "\" Direction=\"Out\" Type=\"trigger\" />\r\n";
        }
        s += "\t\t\t</Ports>\r\n";
    }
    s += "\t\t\t<Text Text=\"" + xml_escape(name) + "\" />\r\n";
    // Player as Initiator is what separates this from a bark, which the NPC
    // starts by itself. TechnicalStatus has to say Enabled or it is skipped.
    //
    // AllowGreeting is what stops "Greetings, what do you need?" landing on top of
    // the first thing the other party has to say. 1747 shipped dialogues set it and
    // not one sets it true, so false is the only value it is ever given; the
    // farewell beside it is the same at the other end.
    //
    // Nothing else belongs here. Type and ClashPriority are what an ambient line
    // carries, and carrying them is what got this played as one: ClashPriority
    // "Flavor" appears on 201 shipped dialogues that offer no prompt and exactly
    // one that does, while conversations leave both attributes off entirely.
    s += "\t\t\t<Dialogue TechnicalStatus=\"Enabled\" Initiator=\"Player\""
         " AllowGreeting=\"false\" AllowFarewell=\"false\">\r\n";
    // The camera is authored, not implied: a response with no CameraCommand leaves
    // the view exactly where it was, which is why a dialogue can run to completion
    // and still look like an overheard remark. CloseUp and CloseShot are the two
    // the shipped dialogues reach for most, 36405 uses between them.
    //
    // Role is who the camera looks at, which is not the same as who is talking --
    // shipped commands point it away from the speaker 2702 times against 13 --
    // because the usual shot is the other party reacting. Left off, a greeting
    // opens on the back of the player's head, so each line here is framed on
    // whoever says it.
    //
    // Faces are a bank, not a probe. The camera is on every beat; the mouth and
    // expression sit beside it and only fire when Lua has asked for that sequence.
    // Role stays the other party on both halves of the beat, so a face does not
    // drop when the graph steps to Henry.
    //
    // Speak is suggestive talking, not visemes. The engine's real mouth is driven
    // by voiceover, which this wordless beat does not have. OpenMouth and Hmm are
    // one-shot jaw clips; stacked with delays they read as the mouth working. Guids
    // are copied from shipped lines and name the clip, not the character.
    auto commands_for = [&](const FaceDef& face, const std::string& subject) {
        const std::string who = xml_escape(role);
        std::string c = "\t\t\t\t\t\t\t\t\t<Commands>";
        if (face.kind == FaceDef::Speak) {
            c += "<AnimationHeadCommand Role=\"" + who +
                 "\" Delay=\"0.15\" FragmentId=\"ADLG_FA_OpenMouth\" "
                 "Guid=\"79fbefd0-5b94-4a4e-9efa-650bcdddd59d\" Variant=\"0\" />"
                 "<AnimationHeadCommand Role=\"" + who +
                 "\" Delay=\"1.1\" FragmentId=\"ADLG_FA_Hmm\" "
                 "Guid=\"bac33065-1c6c-4def-969b-86d9bf436af1\" Variant=\"1\" />"
                 "<AnimationHeadCommand Role=\"" + who +
                 "\" Delay=\"2.0\" FragmentId=\"ADLG_FA_OpenMouth\" "
                 "Guid=\"79fbefd0-5b94-4a4e-9efa-650bcdddd59d\" Variant=\"0\" />";
        } else if (face.kind == FaceDef::Mood) {
            c += "<FacialMoodCommand Role=\"" + who + "\" FacialMood=\"" +
                 xml_escape(face.mood) + "\" />";
        } else if (face.kind == FaceDef::Head) {
            c += "<AnimationHeadCommand Role=\"" + who +
                 "\" Delay=\"0.15\" FragmentId=\"" + xml_escape(face.fragment) +
                 "\" Guid=\"" + xml_escape(face.guid) + "\" Variant=\"" +
                 xml_escape(face.variant) + "\" />";
        }
        c += "<CameraCommand Role=\"" + xml_escape(subject) +
             "\" CameraType=\"CloseUp\" /></Commands>\r\n";
        return c;
    };

    // One line, said over and over, and the same id behind it every time. That is
    // what makes it free: an id keeps the first words it is given, which only hurts
    // when each turn needs different ones, and this one says the same thing on the
    // thousandth beat as on the first.
    //
    // It is a blank rather than nothing at all. A response with no Text child is a shape
    // the game ships -- hracovo_modleni.xml loops on nothing else -- and a dialogue built
    // that way was measured not to open: the request was accepted, the camera never
    // moved, and the beat's exit script never ran, which is what a session opening and
    // closing inside a frame looks like. The shipped examples that do it are monologues
    // and forced dialogues; a player-initiated one presents its root decision as a menu,
    // and neither a promptless sequence nor a wordless line can be presented.
    //
    // The presentable part is the prompt, and only the prompt. The responses say nothing at
    // all -- no Text child, no id, no row -- because whatever they say is a caption, and the
    // caption is where our own words are going.
    //
    // Three attempts were made at wording that line away first, and all three showed
    // something: three dots showed three dots, a non-breaking space showed a small box
    // (a font meeting a character it has no glyph for), and an empty string showed
    // `@moonshine_names_talk_line`, since an id resolving to nothing is an id the engine
    // reports as missing. Then the widget was hidden, then written over eight times a
    // second, and the caption still blinked wherever a response began -- because the
    // dialogue was not setting that field, it was clearing and re-playing it.
    //
    // A wordless response is ordinary rather than daring: 7104 of the shipped
    // FaderDialogs' responses carry no Text child, against 72526 that do, and 167 of
    // those carry ReferenceLength, which is the one thing this shape needs to keep.
    //
    // What paces a silent beat is StartDelay, not ReferenceLength.
    //
    // ReferenceLength is how long a line takes when no recorded audio decides it, and
    // with a line to say that is what held a beat to six seconds. With nothing to say it
    // is ignored: the first wordless run came round every 0.06s, 1032 beats in 69
    // seconds, which is the loop turning at the frame rate. Nothing looked wrong on
    // screen, because the words run on their own clock, but every beat re-evaluates two
    // decisions, runs an exit script and issues a camera command.
    //
    // StartDelay is a wait rather than a duration, so it does not need a line to measure.
    // It is used 17505 times in the shipped graphs, in seconds, and 72 of those are on
    // responses with no Text -- some carrying both, exactly as here:
    // <Response Role="HENRY" StartDelay="1.81" ReferenceLength="5">. The length is kept
    // beside it because it says what the beat is meant to be worth, and costs nothing if
    // the engine goes on ignoring it.
    //
    // All of the wait goes on the second response and none on the first, because the fade
    // to black that opens a session waits for the first response to begin: a delay there
    // is a delay before the player sees anything, and three seconds of it was noticeable
    // as a longer fade than the game's own.
    const std::string hold_key = dialogue_hold_key(modid, name);
    auto beat = [&](const std::string& speaker, double wait, double length,
                    const std::string& cmds) {
        std::string e;
        e += "\t\t\t\t\t\t\t\t<Response Role=\"" + xml_escape(speaker) + "\"";
        if (wait > 0) e += " StartDelay=\"" + trim_number(wait) + "\"";
        e += " ReferenceLength=\"" + trim_number(length) + "\">\r\n";
        e += cmds;
        e += "\t\t\t\t\t\t\t\t</Response>\r\n";
        return e;
    };

    // The loop that holds the camera. Two responses in the beat rather than one,
    // because a sequence holding a single response finishes the instant it starts:
    // the session opens and closes inside a frame, the fade and the camera never
    // land, and the request that asked for it still returns true, which reads
    // exactly like a refusal. Both are framed on the other party, so a beat is one
    // held shot rather than a cut back and forth.
    //
    // EndType="Decision" nests the branch inside the sequence, the way the shipped
    // tipster and praying dialogues do, and 123 player-initiated FaderDialogs use it.
    //
    // Autoselect is what makes a decision pick instead of ask, and leaving it off is
    // what held a session open for a minute with nothing happening: the root played
    // its beat, the graph reached the nested decision, and it waited for a choice from
    // a menu whose entries carry no prompt and so cannot be presented. The log said
    // indialog=true throughout and the exit script never ran, since a sequence ending
    // on a decision has not ended until the decision resolves.
    //
    // A dialogue the player starts presents every decision it reaches, which is the
    // difference from the shipped wordless loops: those are all NonPlayer-initiated,
    // so nothing in them is ever offered. 6143 shipped decisions set this, always
    // true, and 1932 of them are nested one sequence deep exactly as the hold
    // branch is.
    //
    // One sequence per face, Autoselected by gvar. Exclusive equalities so exactly
    // one entry is available, which is what keeps this from becoming a menu. The
    // prompt is on every sequence because any of them can be the one the session
    // opens on, and a sequence with no prompt cannot be presented.
    const std::string talk_var = talking_variable(modid);
    const std::string face_var = face_variable(modid);
    const std::string quest_var = quest_variable(modid);
    // Speak retriggers the jaw stack about as often as the stacked delays last.
    // Idle and moods use the same wait, so a Speak() or Face() lands on the next
    // 2.5s boundary rather than waiting out a 6-second camera hold. --beat-seconds
    // still wins when it is shorter.
    const double wait = std::min(beat_seconds, 2.5);

    const std::string sfx = is_qa_shard ? ("_s" + std::to_string(shard_idx)) : std::string();
    const std::string root_dec = "dec1" + sfx;
    const std::string t2_dec = is_qa_shard ? ("dec_t2" + sfx) : root_dec;
    // One beat of the loop: the prompt, the two wordless responses, and the nested
    // hold-or-leave decision. Faces and quest beats share it; they differ only in the
    // entry condition, the commands, the triggers and what the exit script is told.
    auto sequence = [&](const std::string& tag, const std::string& condition,
                        const std::string& triggers, const std::string& cmds,
                        const std::string& exit) {
        const std::string utag = tag + sfx;
        std::string e;
        e += "\t\t\t\t\t\t<Sequence EntryCondition=\"" + condition +
             "\" EndType=\"Decision\" Name=\"" + utag + "\" ExitScript=\"" + exit + "\">\r\n";
        e += "\t\t\t\t\t\t\t<UiPrompt StringName=\"" + xml_escape(hold_key) + "\" Text=\"" +
             xml_escape(kHoldPrompt) + "\" />\r\n";
        e += triggers;
        e += "\t\t\t\t\t\t\t<Elements>\r\n";
        e += beat(role, 0, wait / 2, cmds);
        e += beat("HENRY", wait, wait / 2, cmds);
        e += "\t\t\t\t\t\t\t</Elements>\r\n";
        e += "\t\t\t\t\t\t\t<Decision Name=\"hold_" + utag + "\" Autoselect=\"true\">\r\n";
        e += "\t\t\t\t\t\t\t\t<Sequences>\r\n";
        e += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + xml_escape(talk_var) +
             "')==1\" EndType=\"GoTo\" GoToDecision=\"" + t2_dec + "\" Name=\"stay_" + utag + "\">\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + xml_escape(role) + "\" />\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
        e += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + xml_escape(talk_var) +
             "')!=1\" EndType=\"EndDialogue\" Name=\"go_" + utag + "\" ExitScript=\"" +
             std::string("Moonshine") + ".OnClosed()\">\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + xml_escape(role) + "\" />\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
        e += "\t\t\t\t\t\t\t\t</Sequences>\r\n";
        e += "\t\t\t\t\t\t\t</Decision>\r\n";
        e += "\t\t\t\t\t\t</Sequence>\r\n";
        return e;
    };

    // The quest gate on every face, so that while a quest beat is asked for no face
    // is available and exactly one sequence still is. Only written when there are
    // quests, so a mod without any is byte-for-byte what it was.
    const std::string no_quest =
        beats.empty() ? std::string() : " AND gvar('" + xml_escape(quest_var) + "')==0";
    // And the talking gate on everything, which is what keeps this dialogue out of the
    // base game's menu. The game offers its own Talk prompt for any soul with a dialogue
    // it could start, and it decides that by looking for an entry sequence whose
    // condition holds -- so a loop that was always enterable made every one of these
    // souls look like a quest character, and the wrapper had to tell our prompt from a
    // real one by the metarole, which stopped telling them apart the moment a soul had
    // both. Lua raises this global just before it asks for the session and lowers it
    // when the conversation ends, so between conversations nothing here can be entered
    // and a Talk prompt on one of these souls is always the game's own.
    const std::string qa_var = qa_npc_variable(modid);
    const std::string qa_met_var = qa_met_variable(modid);
    const std::string talking =
        "gvar('" + xml_escape(talk_var) + "')==1 AND gvar('" + xml_escape(qa_var) + "')==0 AND ";

    s += "\t\t\t\t<Decision Name=\"" + root_dec + "\" Autoselect=\"true\">\r\n";
    s += "\t\t\t\t\t<Sequences>\r\n";
    if (is_qa_shard) {
        s += "\t\t\t\t\t\t<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"__t2" + sfx + "\">\r\n";
        s += "\t\t\t\t\t\t\t<Decision Name=\"" + t2_dec + "\" Autoselect=\"true\">\r\n";
        s += "\t\t\t\t\t\t\t\t<Sequences>\r\n";
    }
    for (int i = 0; i < kFaceCount; ++i) {
        const FaceDef& face = kFaces[i];
        s += sequence("face_" + xml_escape(face.name),
                      talking + "gvar('" + xml_escape(face_var) + "')==" + std::to_string(i) +
                          no_quest,
                      "", commands_for(face, role), "Moonshine.Beat()");
    }
    // Henry's beat: the one shot in the loop that frames him, for while his own line is
    // being spoken. The menu turns the camera on him to pick, and the row picked sent the
    // graph straight back to a face beat framed on the other party, so with a voice his
    // words were heard over a shot of the person listening (noted 12 Oct 2026). Two past
    // the bank (the menu is one past), camera only, held for as long as Lua keeps the code
    // up: until the app says the voice is done with his words, or the reading time plus a
    // grace has gone by.
    s += sequence("face_henry",
                  talking + "gvar('" + xml_escape(face_var) + "')==" + std::to_string(kFaceCount + 1) +
                      no_quest,
                  "", commands_for(kFaces[0], "HENRY"), "Moonshine.Beat()");
    // A quest beat is a camera-only beat that also fires a port. The Triggers element
    // is what fires it, in the place the shipped sequences put it (after the prompt,
    // before Elements); the exit script hands the code back so the next loop is a
    // face again, and the Lua also times the code out in case the exit never runs.
    for (const QuestBeat& b : beats) {
        const std::string port = xml_escape(quest_port(b));
        const std::string triggers =
            "\t\t\t\t\t\t\t<Triggers>\r\n\t\t\t\t\t\t\t\t<Port Name=\"" + port +
            "\" />\r\n\t\t\t\t\t\t\t</Triggers>\r\n";
        s += sequence(port,
                      talking + "gvar('" + xml_escape(quest_var) + "')==" + std::to_string(b.code),
                      triggers, commands_for(kFaces[0], role),
                      "Moonshine.QuestBeat(" + std::to_string(b.code) + ")");
    }

    // The menu: the face code one past the bank plays this instead of a beat. Its own
    // responses only turn the camera on Henry; what holds the session is the decision
    // under them, which is not Autoselected and so is presented and waited on. A menu
    // the engine is waiting on is the one state of this graph with no beat boundary,
    // and a boundary is what clears the HUD's list (measured: a list drawn from Lua
    // survives both responses of a beat and is gone the frame after the exit script,
    // so the clearing is in the step from one sequence to the next, not in a response
    // starting). Drawn over from Lua after it is presented, the list stays up for as
    // long as the player takes.
    //
    // The rows' prompts are placeholders, dots, since the words they will carry are
    // decided while the game is running. Every row but the last goes back to the top
    // of the loop; the last is the way out. Each row's exit script says which it was,
    // which is how the pick reaches Lua without any input handling of our own: the
    // engine's own dialogue navigation moves the highlight and confirms.
    {
        const std::string henry_camera =
            "\t\t\t\t\t\t\t\t\t<Commands><CameraCommand Role=\"HENRY\" CameraType=\"CloseUp\" />"
            "</Commands>\r\n";
        s += "\t\t\t\t\t\t<Sequence EntryCondition=\"" + talking + "gvar('" + xml_escape(face_var) +
             "')==" + std::to_string(kFaceCount) + no_quest +
             "\" EndType=\"Decision\" Name=\"menu" + sfx + "\">\r\n";
        s += "\t\t\t\t\t\t\t<UiPrompt StringName=\"" + xml_escape(hold_key) + "\" Text=\"" +
             xml_escape(kHoldPrompt) + "\" />\r\n";
        s += "\t\t\t\t\t\t\t<Elements>\r\n";
        // Two responses, as in a beat, since one finishes inside a frame; short, since the
        // camera is all they are for and the menu should be up as soon as it has turned.
        s += beat(role, 0, 0.25, henry_camera);
        s += beat("HENRY", 0.25, 0.25, henry_camera);
        s += "\t\t\t\t\t\t\t</Elements>\r\n";
        s += "\t\t\t\t\t\t\t<Decision Name=\"pick" + sfx + "\">\r\n";
        s += "\t\t\t\t\t\t\t\t<Sequences>\r\n";
        for (int row = 1; row <= kMenuRows; ++row) {
            const bool last = row == kMenuRows;
            s += "\t\t\t\t\t\t\t\t\t<Sequence EndType=\"" +
                 std::string(last ? "EndDialogue" : ("GoTo\" GoToDecision=\"" + t2_dec)) +
                 "\" Name=\"row_" + std::to_string(row) + sfx + "\" ExitScript=\"Moonshine.Picked(" +
                 std::to_string(row) + ")\">\r\n";
            s += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" +
                 xml_escape(menu_row_key(modid, row)) + "\" Text=\"" + xml_escape(kHoldPrompt) +
                 "\" />\r\n";
            s += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
            s += "\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + xml_escape(role) + "\" />\r\n";
            s += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
            s += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
        }
        s += "\t\t\t\t\t\t\t\t</Sequences>\r\n";
        s += "\t\t\t\t\t\t\t</Decision>\r\n";
        s += "\t\t\t\t\t\t</Sequence>\r\n";
    }
    if (is_qa_shard) {
        s += "\t\t\t\t\t\t\t\t</Sequences>\r\n";
        s += "\t\t\t\t\t\t\t</Decision>\r\n";
        s += "\t\t\t\t\t\t</Sequence>\r\n";
    }
    if (!qa_npcs.empty()) {
        std::string qa_bodies;
        const std::string ask_about_key = xml_escape(modid + "_qa_ask_about");
        const std::string ask_q_key = xml_escape(modid + "_qa_ask_q");
        const std::string back_key = xml_escape(modid + "_qa_back");
        const std::string acc_def_key = xml_escape(modid + "_qa_accept_def");
        const std::string dec_def_key = xml_escape(modid + "_qa_decline_def");
        const std::string cmp_def_key = xml_escape(modid + "_qa_complete_def");
        const std::string leave_key = xml_escape(modid + "_qa_leave");
        const std::string say_key = xml_escape(modid + "_qa_say");
        const std::string app_var = xml_escape(app_alive_variable(modid));
        const std::string state_var = xml_escape(qa_state_variable(modid));
        const std::string target_var = xml_escape(qa_target_variable(modid));
        const std::string msg_var = xml_escape(qa_msg_variable(modid));
        const std::string drunk_var = xml_escape(qa_drunk_variable(modid));
        const std::string dance_var = xml_escape(qa_dance_variable(modid));
        const std::string dance_ask_key = xml_escape(modid + "_dance_ask");
        const std::string role_esc = xml_escape(role);
        std::map<std::string, std::vector<const QaNpc*>> msg_by_target;
        for (const QaNpc& mq : qa_npcs) {
            if (mq.favor.present && mq.favor.task_kind == "message" &&
                !mq.favor.task_target_soul.empty() && !mq.favor.task_message.empty()) {
                msg_by_target[mq.favor.task_target_soul].push_back(&mq);
            }
        }
        for (std::size_t i = 0; i < qa_npcs.size(); ++i) {
            const QaNpc& q = qa_npcs[i];
            const std::string idx = std::to_string(q.id > 0 ? q.id : static_cast<int>(i + 1));
            const bool has_drunk = (q.is_beggar && !q.favor.flat_refusal);
            const std::string cond = "gvar('" + xml_escape(talk_var) + "')==1 AND gvar('" +
                                     xml_escape(qa_var) + "')==" + idx +
                                     (has_drunk ? (" AND gvar('" + drunk_var + "')==0") : "");
            const std::string g0_key = xml_escape(qa_line_key(modid, q.soul_name, "g0"));
            const std::string g1_key = xml_escape(qa_line_key(
                modid, q.soul_name,
                (!q.greet_repeat.empty() && q.greet_repeat != q.greet_first) ? "g1" : "g0"));
            const std::string g1_text =
                (!q.greet_repeat.empty() && q.greet_repeat != q.greet_first) ? q.greet_repeat
                                                                             : q.greet_first;

            std::string npc_xml;
            if (q.is_beggar && !q.favor.flat_refusal) {
                const std::string thxk = xml_escape(modid + "_qa_beggar_thanks_r");
                const std::string soul_lua_thx = xml_escape(lua_escape(q.soul_name));
                const std::string thx_dest = (!q.pairs.empty() || q.tip.present) ? ("qa_qmenu_" + idx) : ("qa_menu_" + idx);
                npc_xml += "\t\t\t\t\t\t<Sequence EntryCondition=\"" + cond + " AND gvar('" + state_var +
                           "')==8\" EndType=\"GoTo\" GoToDecision=\"" + thx_dest + "\" Name=\"qa_alms_thx_" + idx +
                           "\" ExitScript=\"Moonshine.QaAlmsThanksDone('" + soul_lua_thx + "')\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t<Elements>\r\n";
                npc_xml += talk_response(8, role_esc, thxk,
                                         "God bless you, kind sir! That's a true mercy—ask me whatever you wish.");
                npc_xml += "\t\t\t\t\t\t\t</Elements>\r\n";
                npc_xml += "\t\t\t\t\t\t</Sequence>\r\n";
            }
            const std::string not_thx = (q.is_beggar && !q.favor.flat_refusal)
                                            ? (" AND gvar('" + state_var + "')!=8")
                                            : "";
            npc_xml += "\t\t\t\t\t\t<Sequence EntryCondition=\"" + cond + " AND gvar('" +
                       xml_escape(qa_met_var) + "')==0" + not_thx + "\" EndType=\"GoTo\" GoToDecision=\"qa_menu_" +
                       idx + "\" Name=\"qa_g0_" + idx + "\">\r\n";
            npc_xml += "\t\t\t\t\t\t\t<Elements>\r\n";
            npc_xml += talk_response(8, role_esc, g0_key, q.greet_first);
            npc_xml += "\t\t\t\t\t\t\t</Elements>\r\n";
            npc_xml += "\t\t\t\t\t\t</Sequence>\r\n";

            npc_xml += "\t\t\t\t\t\t<Sequence EntryCondition=\"" + cond + " AND gvar('" +
                       xml_escape(qa_met_var) + "')==1" + not_thx + "\" EndType=\"GoTo\" GoToDecision=\"qa_menu_" +
                       idx + "\" Name=\"qa_g1_" + idx + "\">\r\n";
            npc_xml += "\t\t\t\t\t\t\t<Elements>\r\n";
            npc_xml += talk_response(8, role_esc, g1_key, g1_text);
            npc_xml += "\t\t\t\t\t\t\t</Elements>\r\n";
            npc_xml += "\t\t\t\t\t\t</Sequence>\r\n";

            // Returned from Tier 2 freeform via "(Go back)": jump straight to the Tier 1
            // menu without replaying a greeting.
            npc_xml += "\t\t\t\t\t\t<Sequence EntryCondition=\"" + cond + " AND gvar('" +
                       xml_escape(qa_met_var) + "')==2" + not_thx + "\" EndType=\"GoTo\" GoToDecision=\"qa_menu_" +
                       idx + "\" Name=\"qa_res_" + idx + "\">\r\n";
            npc_xml += "\t\t\t\t\t\t\t<Elements><Response Role=\"HENRY\" /></Elements>\r\n";
            npc_xml += "\t\t\t\t\t\t</Sequence>\r\n";

            npc_xml += "\t\t\t\t\t\t<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"qa_mhold_" +
                       idx + "\">\r\n";
            npc_xml += "\t\t\t\t\t\t\t<Decision Name=\"qa_menu_" + idx + "\">\r\n";
            npc_xml += "\t\t\t\t\t\t\t\t<Sequences>\r\n";
            {
                const std::string soul_lua = xml_escape(lua_escape(q.soul_name));
                const std::pair<const char*, const char*> tgt_rows[5] = {
                    {"deliv", "I have a wrapped parcel to deliver to you."},
                    {"msg", "I've a message to pass along to you."},
                    {"tab", "I'm here to settle a tavern tab on someone's behalf."},
                    {"col", "Someone says you owe them coin—I'm here to collect."},
                    {"chk", "Someone sent me to check in and make sure you're alright."},
                };
                const char* tgt_replies[5] = {
                    "Ah, thank you for bringing that over. Let them know I received it safely.",
                    "I see. Thank you for bringing me word—tell them I understood.",
                    "Coin's coin—their tab is settled. You can tell them they're clear.",
                    "Fine, fine—take it and tell them we're square. I want no trouble.",
                    "Still on my feet, as you can see. Tell them there's no need to fret.",
                };
                for (int ti = 0; ti < 5; ++ti) {
                    const std::string pk = xml_escape(modid + "_qa_t_" + tgt_rows[ti].first + "_p");
                    const std::string rk = xml_escape(modid + "_qa_t_" + tgt_rows[ti].first + "_r");
                    std::string tcond = "gvar('" + target_var + "')==" + std::to_string(ti + 1);
                    if (ti == 1) tcond += " AND gvar('" + msg_var + "')==0";
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"" + tcond +
                               "\" EndType=\"GoTo\" GoToDecision=\"qa_menu_" + idx +
                               "\" Name=\"qa_tgt_" + std::to_string(ti + 1) + "_" + idx +
                               "\" ExitScript=\"Moonshine.QaTargetHandover('" + soul_lua + "')\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + pk + "\" Text=\"" +
                               xml_escape(tgt_rows[ti].second) + "\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", pk, tgt_rows[ti].second);
                    npc_xml += talk_response(11, role_esc, rk, tgt_replies[ti]);
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
                auto mit = msg_by_target.find(q.soul_name);
                if (mit != msg_by_target.end()) {
                    const std::string rk = xml_escape(modid + "_qa_t_msg_r");
                    for (const QaNpc* mq : mit->second) {
                        const std::string gidx = std::to_string(mq->id);
                        const std::string mk = xml_escape(qa_line_key(modid, mq->soul_name, "t_msg"));
                        npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + target_var +
                                   "')==2 AND gvar('" + msg_var + "')==" + gidx +
                                   "\" EndType=\"GoTo\" GoToDecision=\"qa_menu_" + idx +
                                   "\" Name=\"qa_tmsg_" + gidx + "_" + idx +
                                   "\" ExitScript=\"Moonshine.QaTargetHandover('" + soul_lua + "')\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + mk + "\" Text=\"" +
                                   xml_escape(mq->favor.task_message) + "\" />\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                        npc_xml += talk_response(11, "HENRY", mk, mq->favor.task_message);
                        npc_xml += talk_response(11, role_esc, rk, tgt_replies[1]);
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                    }
                }
            }
            if (q.favor.present || !q.pairs.empty()) {
                const QaFavor& f = q.favor;
                const std::string soul_lua = xml_escape(lua_escape(q.soul_name));
                const std::string qmenu = "qa_qmenu_" + idx;
                if (f.present && f.flat_refusal && !f.flat_refusal_line.empty()) {
                    const std::string fk = xml_escape(qa_line_key(modid, q.soul_name, "f_flat"));
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + state_var +
                               "')==0\" EndType=\"GoTo\" GoToDecision=\"qa_menu_" + idx +
                               "\" Name=\"qa_flat_" + idx + "\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_q_key +
                               "\" Text=\"I'd like to ask you a question.\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", ask_q_key, "I'd like to ask you a question.");
                    npc_xml += talk_response(11, role_esc, fk, f.flat_refusal_line);
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
                if (f.present && f.min_charisma > 0 && !f.charisma_refusal.empty()) {
                    const std::string ck = xml_escape(qa_line_key(modid, q.soul_name, "f_cha"));
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + state_var +
                               "')==1\" EndType=\"GoTo\" GoToDecision=\"qa_menu_" + idx +
                               "\" Name=\"qa_cha_" + idx + "\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_q_key +
                               "\" Text=\"I'd like to ask you a question.\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", ask_q_key, "I'd like to ask you a question.");
                    npc_xml += talk_response(11, role_esc, ck, f.charisma_refusal);
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
                if (f.present && !f.flat_refusal && f.task_kind == "deliver") {
                    const std::string rrk = xml_escape(modid + "_qa_rep_refusal");
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + state_var +
                               "')==7\" EndType=\"GoTo\" GoToDecision=\"qa_menu_" + idx +
                               "\" Name=\"qa_rep_" + idx + "\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_q_key +
                               "\" Text=\"I'd like to ask you a question.\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", ask_q_key, "I'd like to ask you a question.");
                    npc_xml += talk_response(11, role_esc, rrk,
                                             "I've heard about your doings around here. I'm not trusting you to carry anything of mine.");
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
                if (f.present && !f.flat_refusal && !f.refusal_pitch.empty()) {
                    const std::string pk = xml_escape(qa_line_key(modid, q.soul_name, "f_pitch"));
                    const std::string dec_k = f.decline_prompt.empty()
                                                  ? dec_def_key
                                                  : xml_escape(qa_line_key(modid, q.soul_name, "f_dec_p"));
                    const std::string dec_t = f.decline_prompt.empty() ? "Not right now." : f.decline_prompt;
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + state_var +
                               "')==2\" EndType=\"Decision\" Name=\"qa_pitch_" + idx + "\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_q_key +
                               "\" Text=\"I'd like to ask you a question.\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", ask_q_key, "I'd like to ask you a question.");
                    npc_xml += talk_response(11, role_esc, pk, f.refusal_pitch);
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Decision Name=\"qa_fdec_" + idx + "\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t<Sequences>\r\n";
                    if (f.task_kind == "diagnose" && !f.task_diag_prompt.empty()) {
                        const std::string sk = f.task_skill.empty() ? "scholarship" : xml_escape(f.task_skill);
                        const std::string df = f.task_difficulty.empty() ? "Medium" : xml_escape(f.task_difficulty);
                        const std::string dpk = xml_escape(qa_line_key(modid, q.soul_name, "f_diag_p"));
                        const std::string dyk = xml_escape(qa_line_key(modid, q.soul_name, "f_diag_y"));
                        const std::string dnk = xml_escape(qa_line_key(modid, q.soul_name, "f_diag_n"));
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Sequence EndType=\"Decision\" SkillCheckType=\"" + sk +
                                   "\" Type=\"Skillcheck\" SkillCheck=\"" + df + "\" Name=\"qa_diag_" + idx + "\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + dpk + "\" Text=\"" +
                                   xml_escape(f.task_diag_prompt) + "\" />\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                        npc_xml += talk_response(14, "HENRY", dpk, f.task_diag_prompt);
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Decision Name=\"qa_diag_res_" + idx +
                                   "\" Priority=\"General\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t\t<Sequences>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t<Sequence SkillcheckCondition=\"Success\" "
                                   "EndType=\"GoTo\" GoToDecision=\"" +
                                   qmenu + "\" Name=\"qa_diag_ok_" + idx +
                                   "\" ExitScript=\"Moonshine.QaFavorDone('" + soul_lua + "')\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                        npc_xml += talk_response(17, role_esc, dyk, f.task_diag_yes);
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t<Sequence SkillcheckCondition=\"Fail\" "
                                   "EndType=\"GoTo\" GoToDecision=\"qa_menu_" +
                                   idx + "\" Name=\"qa_diag_no_" + idx +
                                   "\" ExitScript=\"Moonshine.QaFavorAccept('" + soul_lua + "')\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                        npc_xml += talk_response(17, role_esc, dnk, f.task_diag_no);
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t\t</Sequences>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t</Decision>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                    } else if (f.task_kind == "write_letter" && f.letter_stages.size() == 3) {
                        const std::string acc_k = f.accept_prompt.empty()
                                                      ? acc_def_key
                                                      : xml_escape(qa_line_key(modid, q.soul_name, "f_acc_p"));
                        const std::string acc_t = f.accept_prompt.empty() ? "I can write the letter for you." : f.accept_prompt;
                        const std::string wl1_nk = xml_escape(qa_line_key(modid, q.soul_name, "wl1_npc"));
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Sequence EndType=\"GoTo\" GoToDecision=\"qa_wl1_" + idx +
                                   "\" Name=\"qa_acc_" + idx + "\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + acc_k + "\" Text=\"" +
                                   xml_escape(acc_t) + "\" />\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                        npc_xml += talk_response(14, "HENRY", acc_k, acc_t);
                        npc_xml += talk_response(14, role_esc, wl1_nk, f.letter_stages[0].npc_line);
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                    } else {
                        const std::string acc_k = f.accept_prompt.empty()
                                                      ? acc_def_key
                                                      : xml_escape(qa_line_key(modid, q.soul_name, "f_acc_p"));
                        const std::string acc_t = f.accept_prompt.empty() ? "Very well, I'll do it." : f.accept_prompt;
                        const bool instant = (f.task_kind == "loan" || f.task_kind == "write_letter");
                        const std::string acc_cond =
                            (f.task_kind == "loan" && f.task_groschen > 0)
                                ? (" EntryCondition=\"GetActorMoney()[0] &gt;= " + std::to_string(f.task_groschen) +
                                   "\"")
                                : "";
                        const std::string acc_dest = instant ? qmenu : ("qa_menu_" + idx);
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Sequence" + acc_cond +
                                   " EndType=\"GoTo\" GoToDecision=\"" + acc_dest + "\" Name=\"qa_acc_" + idx +
                                   "\" ExitScript=\"Moonshine.QaFavorAccept('" + soul_lua + "')\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + acc_k + "\" Text=\"" +
                                   xml_escape(acc_t) + "\" />\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                        npc_xml += talk_response(14, "HENRY", acc_k, acc_t);
                        if (!f.accept_reply.empty()) {
                            const std::string ark = xml_escape(qa_line_key(modid, q.soul_name, "f_acc_r"));
                            npc_xml += talk_response(14, role_esc, ark, f.accept_reply);
                        }
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                    }
                    if (q.is_beggar) {
                        const std::string alms_k = xml_escape(modid + "_qa_alms_p");
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Sequence EndType=\"GoTo\" GoToDecision=\"qa_alms_menu_" +
                                   idx + "\" Name=\"qa_alms_" + idx + "\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + alms_k +
                                   "\" Text=\"I'd like to give you something.\" />\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                        npc_xml += talk_response(14, "HENRY", alms_k, "I'd like to give you something.");
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                    }
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Sequence EndType=\"GoTo\" GoToDecision=\"qa_menu_" + idx +
                               "\" Name=\"qa_dec_" + idx + "\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + dec_k + "\" Text=\"" +
                               xml_escape(dec_t) + "\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(14, "HENRY", dec_k, dec_t);
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t</Sequences>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Decision>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
                if (f.present && !f.flat_refusal && !f.reminder_line.empty()) {
                    const std::string rk = xml_escape(qa_line_key(modid, q.soul_name, "f_rem"));
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + state_var +
                               "')==3\" EndType=\"GoTo\" GoToDecision=\"qa_menu_" + idx +
                               "\" Name=\"qa_rem_" + idx + "\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_q_key +
                               "\" Text=\"I'd like to ask you a question.\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", ask_q_key, "I'd like to ask you a question.");
                    npc_xml += talk_response(11, role_esc, rk, f.reminder_line);
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
                if (q.is_beggar && f.present && !f.flat_refusal) {
                    const std::string alms_k = xml_escape(modid + "_qa_alms_p");
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + state_var +
                               "')==3\" EndType=\"EndDialogue\" Name=\"qa_alms_act_" + idx +
                               "\" ExitScript=\"Moonshine.QaBeggarTransfer('" + soul_lua + "')\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + alms_k +
                               "\" Text=\"Here, take some food or coin.\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", alms_k, "Here, take some food or coin.");
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
                if (f.present && !f.flat_refusal && !q.pairs.empty()) {
                    const std::string cpk = f.complete_prompt.empty()
                                                ? cmp_def_key
                                                : xml_escape(qa_line_key(modid, q.soul_name, "f_cmp_p"));
                    const std::string cpt = f.complete_prompt.empty() ? "I've done what you asked." : f.complete_prompt;
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + state_var +
                               "')==4\" EndType=\"GoTo\" GoToDecision=\"" + qmenu + "\" Name=\"qa_cmp_" + idx +
                               "\" ExitScript=\"Moonshine.QaFavorComplete('" + soul_lua + "')\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + cpk + "\" Text=\"" +
                               xml_escape(cpt) + "\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", cpk, cpt);
                    if (!f.complete_reply.empty()) {
                        const std::string crk = xml_escape(qa_line_key(modid, q.soul_name, "f_cmp_r"));
                        npc_xml += talk_response(11, role_esc, crk, f.complete_reply);
                    }
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
                if (!q.pairs.empty() && !f.flat_refusal) {
                    if (f.present && !f.bypass_line.empty()) {
                        const std::string bk = xml_escape(qa_line_key(modid, q.soul_name, "f_byp"));
                        npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + state_var +
                                   "')==6\" EndType=\"GoTo\" GoToDecision=\"" + qmenu + "\" Name=\"qa_byp_" + idx +
                                   "\" ExitScript=\"Moonshine.QaFavorBypass('" + soul_lua + "')\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_q_key +
                                   "\" Text=\"I'd like to ask you a question.\" />\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                        npc_xml += talk_response(11, "HENRY", ask_q_key, "I'd like to ask you a question.");
                        npc_xml += talk_response(11, role_esc, bk, f.bypass_line);
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                    }
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + state_var +
                               "')==5\" EndType=\"GoTo\" GoToDecision=\"" + qmenu + "\" Name=\"qa_open_" + idx +
                               "\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_q_key +
                               "\" Text=\"I'd like to ask you a question.\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", ask_q_key, "I'd like to ask you a question.");
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
                if (q.is_beggar && !f.flat_refusal) {
                    const std::string alms_k = xml_escape(modid + "_qa_alms_p");
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EndType=\"GoTo\" GoToDecision=\"qa_alms_menu_" + idx +
                               "\" Name=\"qa_alms_top_" + idx + "\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + alms_k +
                               "\" Text=\"I'd like to give you something.\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", alms_k, "I'd like to give you something.");
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
            }
            if (!q.about.empty()) {
                const std::string ab_key = xml_escape(qa_line_key(modid, q.soul_name, "about"));
                npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EndType=\"GoTo\" GoToDecision=\"qa_menu_" +
                           idx + "\" Name=\"qa_about_" + idx + "\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + ask_about_key +
                           "\" Text=\"Tell me about yourself.\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                npc_xml += talk_response(11, "HENRY", ask_about_key, "Tell me about yourself.");
                npc_xml += talk_response(11, role_esc, ab_key, q.about);
                npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
            }
            {
                const std::string soul_lua = xml_escape(lua_escape(q.soul_name));
                const std::string dance_ask_follow_key = xml_escape(modid + "_dance_ask_follow");
                const std::string dance_yes_key = xml_escape(modid + "_dance_yes_silent");
                const std::string dance_no_key = xml_escape(modid + "_dance_no_silent");
                npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + app_var +
                           "')==1 AND gvar('" + dance_var +
                           "')&gt;0\" EndType=\"GoTo\" GoToDecision=\"" + t2_dec + "\" Name=\"qa_dance_app_" + idx +
                           "\" ExitScript=\"Moonshine.QaDanceFromMenu()\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + dance_ask_key +
                           "\" Text=\"Care to dance?\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                npc_xml += talk_response(11, "HENRY", dance_ask_key, "Care to dance?");
                npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + app_var +
                           "')!=1 AND gvar('" + dance_var +
                           "')==1\" EndType=\"EndDialogue\" Name=\"qa_dance_yes_" + idx +
                           "\" ExitScript=\"Moonshine.QaDanceAccept('" + soul_lua + "')\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + dance_ask_key +
                           "\" Text=\"Care to dance?\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                npc_xml += talk_response(11, "HENRY", dance_ask_key, "Care to dance?");
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + role_esc + "\" ReferenceLength=\"1.8\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Text StringName=\"" + dance_yes_key + "\" Text=\"(Nods warmly.)\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Commands><FacialMoodCommand Role=\"" + role_esc +
                           "\" FacialMood=\"happy1\" /><AnimationHeadCommand Role=\"" + role_esc +
                           "\" Delay=\"0.15\" FragmentId=\"ADLG_FA_Smile\" "
                           "Guid=\"3213f1a5-7cef-42a5-a0ab-01b102460ffc\" Variant=\"1\" />"
                           "<CameraCommand Role=\"" + role_esc + "\" CameraType=\"CloseUp\" /></Commands>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t</Response>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + app_var +
                           "')!=1 AND gvar('" + dance_var +
                           "')==2\" EndType=\"GoTo\" GoToDecision=\"qa_menu_" + idx +
                           "\" Name=\"qa_dance_no_" + idx +
                           "\" ExitScript=\"Moonshine.QaDanceRefuse('" + soul_lua + "')\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + dance_ask_key +
                           "\" Text=\"Care to dance?\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                npc_xml += talk_response(11, "HENRY", dance_ask_key, "Care to dance?");
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + role_esc + "\" ReferenceLength=\"2.2\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Text StringName=\"" + dance_no_key + "\" Text=\"(Shakes head.)\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Commands><FacialMoodCommand Role=\"" + role_esc +
                           "\" FacialMood=\"angry1\" /><AnimationHeadCommand Role=\"" + role_esc +
                           "\" Delay=\"0.1\" FragmentId=\"ADLG_Disagree\" "
                           "Guid=\"4d177964-b54a-d919-9459-ebcec124645f\" Variant=\"1\" />"
                           "<CameraCommand Role=\"" + role_esc + "\" CameraType=\"CloseUp\" /></Commands>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t</Response>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                if (q.gender == "male") {
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + app_var +
                               "')==1 AND gvar('" + dance_var +
                               "')&gt;0\" EndType=\"GoTo\" GoToDecision=\"" + t2_dec + "\" Name=\"qa_dance_app_f_" + idx +
                               "\" ExitScript=\"Moonshine.QaDanceFromMenu('follow')\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + dance_ask_follow_key +
                               "\" Text=\"Care to dance? (Let him lead)\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", dance_ask_key, "Care to dance?");
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + app_var +
                               "')!=1 AND gvar('" + dance_var +
                               "')==1\" EndType=\"EndDialogue\" Name=\"qa_dance_yes_f_" + idx +
                               "\" ExitScript=\"Moonshine.QaDanceAccept('" + soul_lua + "', 'follow')\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + dance_ask_follow_key +
                               "\" Text=\"Care to dance? (Let him lead)\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", dance_ask_key, "Care to dance?");
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + role_esc + "\" ReferenceLength=\"1.8\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Text StringName=\"" + dance_yes_key + "\" Text=\"(Nods warmly.)\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Commands><FacialMoodCommand Role=\"" + role_esc +
                               "\" FacialMood=\"happy1\" /><AnimationHeadCommand Role=\"" + role_esc +
                               "\" Delay=\"0.15\" FragmentId=\"ADLG_FA_Smile\" "
                               "Guid=\"3213f1a5-7cef-42a5-a0ab-01b102460ffc\" Variant=\"1\" />"
                               "<CameraCommand Role=\"" + role_esc + "\" CameraType=\"CloseUp\" /></Commands>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t</Response>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + app_var +
                               "')!=1 AND gvar('" + dance_var +
                               "')==2\" EndType=\"GoTo\" GoToDecision=\"qa_menu_" + idx +
                               "\" Name=\"qa_dance_no_f_" + idx +
                               "\" ExitScript=\"Moonshine.QaDanceRefuse('" + soul_lua + "')\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + dance_ask_follow_key +
                               "\" Text=\"Care to dance? (Let him lead)\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", dance_ask_key, "Care to dance?");
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + role_esc + "\" ReferenceLength=\"2.2\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Text StringName=\"" + dance_no_key + "\" Text=\"(Shakes head.)\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Commands><FacialMoodCommand Role=\"" + role_esc +
                               "\" FacialMood=\"angry1\" /><AnimationHeadCommand Role=\"" + role_esc +
                               "\" Delay=\"0.1\" FragmentId=\"ADLG_Disagree\" "
                               "Guid=\"4d177964-b54a-d919-9459-ebcec124645f\" Variant=\"1\" />"
                               "<CameraCommand Role=\"" + role_esc + "\" CameraType=\"CloseUp\" /></Commands>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t</Response>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
            }
            npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + app_var +
                       "')==1\" EndType=\"GoTo\" GoToDecision=\"" + t2_dec + "\" Name=\"qa_say_" + idx +
                       "\" ExitScript=\"Moonshine.QaEnterFreeform()\">\r\n";
            npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + say_key +
                       "\" Text=\"(Say something else)\" />\r\n";
            npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements><Response Role=\"HENRY\" /></Elements>\r\n";
            npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
            npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EndType=\"EndDialogue\" Name=\"qa_leave_" + idx +
                       "\" ExitScript=\"Moonshine.QaEnd()\">\r\n";
            npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + leave_key +
                       "\" Text=\"I'll be on my way.\" />\r\n";
            npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements><Response Role=\"HENRY\" /></Elements>\r\n";
            npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
            npc_xml += "\t\t\t\t\t\t\t\t</Sequences>\r\n";
            npc_xml += "\t\t\t\t\t\t\t</Decision>\r\n";
            npc_xml += "\t\t\t\t\t\t</Sequence>\r\n";

            if (!q.pairs.empty() && !q.favor.flat_refusal) {
                const std::string soul_lua = xml_escape(lua_escape(q.soul_name));
                const std::string qmenu = "qa_qmenu_" + idx;
                npc_xml += "\t\t\t\t\t\t<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"qa_qhold_" +
                           idx + "\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t<Decision Name=\"" + qmenu + "\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t<Sequences>\r\n";
                for (const QaPair& pr : q.pairs) {
                    const std::string sn = std::to_string(pr.slot);
                    const std::string qk = xml_escape(qa_line_key(modid, q.soul_name, "q" + sn));
                    const std::string ak = xml_escape(qa_line_key(modid, q.soul_name, "a" + sn));
                    const std::string sv = xml_escape(qa_slot_variable(modid, pr.slot));
                    npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + sv +
                               "')==1\" EndType=\"GoTo\" GoToDecision=\"" + qmenu + "\" Name=\"qa_p" + sn + "_" + idx +
                               "\" ExitScript=\"Moonshine.QaPairAsked('" + soul_lua + "', " + sn + ")\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + qk + "\" Text=\"" +
                               xml_escape(pr.question) + "\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(11, "HENRY", qk, pr.question);
                    npc_xml += talk_response(11, role_esc, ak, pr.answer);
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
                if (q.tip.present) {
                    const std::string tqk = xml_escape(qa_line_key(modid, q.soul_name, "tip_q"));
                    const std::string tak = xml_escape(qa_line_key(modid, q.soul_name, "tip_a"));
                    const std::string tv = xml_escape(qa_tip_variable(modid));
                    const bool has_dir = !q.tip.is_tipster && !q.tip.ref_soul.empty() &&
                                         !q.tip.dir_prompt.empty() && !q.tip.dir_reply.empty();
                    if (has_dir) {
                        const std::string dpk = xml_escape(qa_line_key(modid, q.soul_name, "tip_dp"));
                        const std::string drk = xml_escape(qa_line_key(modid, q.soul_name, "tip_dr"));
                        const std::string nodir_k = xml_escape(modid + "_qa_tip_nodir");
                        npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + tv +
                                   "')==1\" EndType=\"Decision\" Name=\"qa_tip_" + idx +
                                   "\" ExitScript=\"Moonshine.QaTipAsked('" + soul_lua + "')\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + tqk + "\" Text=\"" +
                                   xml_escape(q.tip.question) + "\" />\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                        npc_xml += talk_response(11, "HENRY", tqk, q.tip.question);
                        npc_xml += talk_response(11, role_esc, tak, q.tip.answer);
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t<Decision Name=\"qa_tipdir_" + idx + "\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t<Sequences>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Sequence EndType=\"GoTo\" GoToDecision=\"" + qmenu +
                                   "\" Name=\"qa_tipdir_y_" + idx +
                                   "\" ExitScript=\"Moonshine.QaTipDirections('" + soul_lua + "')\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + dpk + "\" Text=\"" +
                                   xml_escape(q.tip.dir_prompt) + "\" />\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                        npc_xml += talk_response(14, "HENRY", dpk, q.tip.dir_prompt);
                        npc_xml += talk_response(14, role_esc, drk, q.tip.dir_reply);
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Sequence EndType=\"GoTo\" GoToDecision=\"" + qmenu +
                                   "\" Name=\"qa_tipdir_n_" + idx + "\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + nodir_k +
                                   "\" Text=\"Thanks, I'll keep an eye out for them.\" />\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Elements><Response Role=\"HENRY\" /></Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t\t</Sequences>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t</Decision>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                    } else {
                        npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + tv +
                                   "')==1\" EndType=\"GoTo\" GoToDecision=\"" + qmenu + "\" Name=\"qa_tip_" + idx +
                                   "\" ExitScript=\"Moonshine.QaTipAsked('" + soul_lua + "')\">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + tqk + "\" Text=\"" +
                                   xml_escape(q.tip.question) + "\" />\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                        npc_xml += talk_response(11, "HENRY", tqk, q.tip.question);
                        npc_xml += talk_response(11, role_esc, tak, q.tip.answer);
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                    }
                }
                npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EndType=\"GoTo\" GoToDecision=\"qa_menu_" + idx +
                           "\" Name=\"qa_qback_" + idx + "\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + back_key +
                           "\" Text=\"Let's talk of something else.\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements><Response Role=\"HENRY\" /></Elements>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t</Sequences>\r\n";
                npc_xml += "\t\t\t\t\t\t\t</Decision>\r\n";
                npc_xml += "\t\t\t\t\t\t</Sequence>\r\n";
            }
            if (q.is_beggar && !q.favor.flat_refusal) {
                const std::string soul_lua = xml_escape(lua_escape(q.soul_name));
                const std::string dest_after = (!q.pairs.empty() || q.tip.present) ? ("qa_qmenu_" + idx) : ("qa_menu_" + idx);
                const std::string k_coin = xml_escape(modid + "_qa_alms_coin");
                const std::string k_c1 = xml_escape(modid + "_qa_alms_c1");
                const std::string k_c1s = xml_escape(modid + "_qa_alms_c1_s");
                const std::string k_c5 = xml_escape(modid + "_qa_alms_c5");
                const std::string k_c5s = xml_escape(modid + "_qa_alms_c5_s");
                const std::string k_c10 = xml_escape(modid + "_qa_alms_c10");
                const std::string k_c10s = xml_escape(modid + "_qa_alms_c10_s");
                const std::string k_food = xml_escape(modid + "_qa_alms_food");
                const std::string k_foods = xml_escape(modid + "_qa_alms_food_s");
                const std::string k_drink = xml_escape(modid + "_qa_alms_drink");
                const std::string k_drinks = xml_escape(modid + "_qa_alms_drink_s");
                const std::string k_cloth = xml_escape(modid + "_qa_alms_cloth");
                const std::string k_cloths = xml_escape(modid + "_qa_alms_cloth_s");
                const std::string k_back = xml_escape(modid + "_qa_alms_back");
                const std::string k_thx = xml_escape(modid + "_qa_beggar_thanks_r");
                const std::string thx_txt = "God bless you, kind sir! That's a true mercy—ask me whatever you wish.";
                npc_xml += "\t\t\t\t\t\t<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"qa_almshold_" + idx + "\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t<Decision Name=\"qa_alms_menu_" + idx + "\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t<Sequences>\r\n";
                // 1. Coin (sub-menu: 1, 5, 10 Groschen, I've changed my mind)
                npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EndType=\"Decision\" Name=\"qa_alms_coin_" + idx + "\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + k_coin + "\" Text=\"Coin.\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements><Response Role=\"HENRY\" /></Elements>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<Decision Name=\"qa_alms_cdec_" + idx + "\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t<Sequences>\r\n";
                struct CoinOpt { int amt; std::string pk; std::string pt; std::string sk; std::string st; };
                const CoinOpt copts[3] = {
                    {1, k_c1, "Give 1 Groschen.", k_c1s, "Here's a groschen for you."},
                    {5, k_c5, "Give 5 Groschen.", k_c5s, "Here's five groschen for you."},
                    {10, k_c10, "Give 10 Groschen.", k_c10s, "Here's ten groschen—buy yourself a proper meal."},
                };
                for (const CoinOpt& co : copts) {
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"GetActorMoney()[0] &gt;= " +
                               std::to_string(co.amt) + "\" EndType=\"GoTo\" GoToDecision=\"" + dest_after +
                               "\" Name=\"qa_alms_c" + std::to_string(co.amt) + "_" + idx +
                               "\" ExitScript=\"Moonshine.QaBeggarGiveCoin('" + soul_lua + "', " +
                               std::to_string(co.amt) + ")\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + co.pk + "\" Text=\"" +
                               xml_escape(co.pt) + "\" />\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                    npc_xml += talk_response(14, "HENRY", co.sk, co.st);
                    npc_xml += talk_response(14, role_esc, k_thx, thx_txt);
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                }
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t<Sequence EndType=\"GoTo\" GoToDecision=\"qa_alms_menu_" + idx +
                           "\" Name=\"qa_alms_cback_" + idx + "\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + k_back +
                           "\" Text=\"I've changed my mind.\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Elements><Response Role=\"HENRY\" /></Elements>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t\t</Sequences>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t</Decision>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                // 2. Food
                npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EndType=\"EndDialogue\" Name=\"qa_alms_food_" + idx +
                           "\" ExitScript=\"Moonshine.QaBeggarTransfer('" + soul_lua + "', 'food')\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + k_food + "\" Text=\"Food.\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                npc_xml += talk_response(11, "HENRY", k_foods, "Here, take something to eat.");
                npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                // 3. Drink
                npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EndType=\"EndDialogue\" Name=\"qa_alms_drink_" + idx +
                           "\" ExitScript=\"Moonshine.QaBeggarTransfer('" + soul_lua + "', 'drink')\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + k_drink + "\" Text=\"Drink.\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                npc_xml += talk_response(11, "HENRY", k_drinks, "Here, have something to drink.");
                npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                // 4. Clothing
                npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EndType=\"EndDialogue\" Name=\"qa_alms_cloth_" + idx +
                           "\" ExitScript=\"Moonshine.QaBeggarTransfer('" + soul_lua + "', 'clothes')\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + k_cloth + "\" Text=\"Clothing.\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                npc_xml += talk_response(11, "HENRY", k_cloths, "Here, take some clothes to keep warm.");
                npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                // 5. I've changed my mind
                npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EndType=\"GoTo\" GoToDecision=\"qa_menu_" + idx +
                           "\" Name=\"qa_alms_back_" + idx + "\">\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + k_back +
                           "\" Text=\"I've changed my mind.\" />\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements><Response Role=\"HENRY\" /></Elements>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                npc_xml += "\t\t\t\t\t\t\t\t</Sequences>\r\n";
                npc_xml += "\t\t\t\t\t\t\t</Decision>\r\n";
                npc_xml += "\t\t\t\t\t\t</Sequence>\r\n";
            }
            if (q.favor.present && !q.favor.flat_refusal && q.favor.task_kind == "write_letter" &&
                q.favor.letter_stages.size() == 3) {
                const QaFavor& f = q.favor;
                const std::string soul_lua = xml_escape(lua_escape(q.soul_name));
                const std::string qmenu = "qa_qmenu_" + idx;
                const std::string cmp_rk = f.complete_reply.empty()
                                               ? xml_escape(qa_line_key(modid, q.soul_name, "f_acc_r"))
                                               : xml_escape(qa_line_key(modid, q.soul_name, "f_cmp_r"));
                const std::string cmp_rt = f.complete_reply.empty()
                                               ? (f.accept_reply.empty() ? "Thank you kindly—that's a weight off my mind."
                                                                         : f.accept_reply)
                                               : f.complete_reply;
                for (std::size_t si = 0; si < 3; ++si) {
                    const std::string sn = std::to_string(si + 1);
                    const std::string pfx = "wl" + sn + "_";
                    const auto& st = f.letter_stages[si];
                    const bool last = (si == 2);
                    const std::string next_dec = last ? qmenu : ("qa_wl" + std::to_string(si + 2) + "_" + idx);
                    const std::string next_nk = last ? cmp_rk
                                                     : xml_escape(qa_line_key(modid, q.soul_name,
                                                                              "wl" + std::to_string(si + 2) + "_npc"));
                    const std::string next_nt = last ? cmp_rt : f.letter_stages[si + 1].npc_line;
                    npc_xml += "\t\t\t\t\t\t<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"qa_wl" + sn +
                               "hold_" + idx + "\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t<Decision Name=\"qa_wl" + sn + "_" + idx + "\">\r\n";
                    npc_xml += "\t\t\t\t\t\t\t\t<Sequences>\r\n";
                    struct WlOpt {
                        const char* tag;
                        std::string pk;
                        std::string pt;
                        std::string sk;
                        std::string st;
                    };
                    const WlOpt opts[3] = {
                        {"lit", xml_escape(qa_line_key(modid, q.soul_name, pfx + "lit")), st.lit_prompt,
                         xml_escape(qa_line_key(modid, q.soul_name, pfx + "lit")), st.lit_prompt},
                        {"imp", xml_escape(qa_line_key(modid, q.soul_name, pfx + "imp")), st.imp_prompt,
                         xml_escape(qa_line_key(modid, q.soul_name, pfx + "imp")), st.imp_prompt},
                        {"dec", xml_escape(qa_line_key(modid, q.soul_name, pfx + "dec_p")), st.dec_prompt,
                         xml_escape(qa_line_key(modid, q.soul_name, pfx + "dec_s")), st.dec_spoken},
                    };
                    for (const WlOpt& o : opts) {
                        const std::string exit_attr =
                            last ? (" ExitScript=\"Moonshine.QaWriteLetterDone('" + soul_lua + "', '" + o.tag + "')\"")
                                 : "";
                        npc_xml += "\t\t\t\t\t\t\t\t\t<Sequence EndType=\"GoTo\" GoToDecision=\"" + next_dec +
                                   "\" Name=\"qa_wl" + sn + "_" + o.tag + "_" + idx + "\"" + exit_attr + ">\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + o.pk + "\" Text=\"" +
                                   xml_escape(o.pt) + "\" />\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
                        npc_xml += talk_response(11, "HENRY", o.sk, o.st);
                        npc_xml += talk_response(11, role_esc, next_nk, next_nt);
                        npc_xml += "\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
                        npc_xml += "\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
                    }
                    npc_xml += "\t\t\t\t\t\t\t\t</Sequences>\r\n";
                    npc_xml += "\t\t\t\t\t\t\t</Decision>\r\n";
                    npc_xml += "\t\t\t\t\t\t</Sequence>\r\n";
                }
            }

            const std::string npc_gender = q.gender == "female" ? "female" : "male";
            const std::string vseq_var = modid + "_vseq";
            const std::string vdec = "qa_v_" + idx;
            std::string npc_vbodies;
            int next_slot = 0;
            s += voiced_sequences_grouped(npc_xml, npc_gender, q.soul_name, vdec, vseq_var, next_slot, npc_vbodies);
            if (has_drunk) {
                // Emit a mirrored drunken-inflection branch for this beggar gated on gvar(qa_drunk)==1.
                std::string drk_xml = npc_xml;
                auto replace_all = [](std::string& str, const std::string& from, const std::string& to) {
                    std::size_t pos = 0;
                    while ((pos = str.find(from, pos)) != std::string::npos) {
                        str.replace(pos, from.size(), to);
                        pos += to.size();
                    }
                };
                replace_all(drk_xml, "Name=\"qa_", "Name=\"qad_");
                replace_all(drk_xml, "GoToDecision=\"qa_", "GoToDecision=\"qad_");
                replace_all(drk_xml, "gvar('" + drunk_var + "')==0", "gvar('" + drunk_var + "')==1");
                // Append _drk to every NPC-spoken StringName for this beggar (and beggar thanks).
                const std::string npc_pfx = "StringName=\"" + xml_escape(modid + "_qa_" + q.soul_name + "_");
                const std::string resp_tag = "<Response Role=\"" + role_esc + "\"";
                std::size_t rpos = 0;
                while ((rpos = drk_xml.find(resp_tag, rpos)) != std::string::npos) {
                    const std::size_t rend = drk_xml.find("</Response>", rpos);
                    if (rend == std::string::npos) break;
                    const std::string thx_from = "StringName=\"" + xml_escape(modid + "_qa_beggar_thanks_r") + "\"";
                    const std::string thx_to = "StringName=\"" + xml_escape(modid + "_qa_beggar_thanks_r_drk") + "\"";
                    const std::size_t tpos = drk_xml.find(thx_from, rpos);
                    if (tpos != std::string::npos && tpos < rend) {
                        drk_xml.replace(tpos, thx_from.size(), thx_to);
                        rpos = rend + (thx_to.size() - thx_from.size());
                        continue;
                    }
                    const std::size_t spos = drk_xml.find(npc_pfx, rpos);
                    if (spos != std::string::npos && spos < rend) {
                        const std::size_t qend = drk_xml.find('"', spos + 12);
                        if (qend != std::string::npos && qend < rend) {
                            drk_xml.insert(qend, "_drk");
                            rpos = rend + 4;
                            continue;
                        }
                    }
                    rpos = rend + 11;
                }
                s += voiced_sequences_grouped(drk_xml, npc_gender, q.soul_name, vdec, vseq_var, next_slot, npc_vbodies);
            }
            if (!npc_vbodies.empty()) {
                qa_bodies += "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"" + vdec +
                             "__c\"><Decision Name=\"" + vdec + "\" Autoselect=\"true\"><Sequences>\r\n" +
                             npc_vbodies + "</Sequences></Decision></Sequence>\r\n";
            }
        }
        if (!qa_bodies.empty()) {
            s += "\t\t\t\t\t\t<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"__voiced" + sfx + "\">"
                 "<Decision Name=\"__voiced_dec" + sfx + "\" Autoselect=\"true\"><Sequences>\r\n" +
                 qa_bodies + "</Sequences></Decision></Sequence>\r\n";
        }
    }
    s += "\t\t\t\t\t</Sequences>\r\n";
    s += "\t\t\t\t</Decision>\r\n";

    s += "\t\t\t</Dialogue>\r\n";
    s += "\t\t</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    // QA NPC sequences are already wrapped once per NPC by voiced_sequences_grouped above;
    // the Tier 2 face/menu beats have no spoken <Text> responses.
    // Strip leading tab indentation per line to shrink Skald XML parsing overhead.
    std::string compact;
    compact.reserve(s.size());
    bool line_start = true;
    for (char c : s) {
        if (line_start && c == '\t') continue;
        compact.push_back(c);
        line_start = (c == '\n');
    }
    return compact;
}

std::string emit_guard_dialogue(const std::string& modid,
                                const std::string& name,
                                const std::string& role,
                                double beat_seconds) {
    if (beat_seconds <= 0) throw std::runtime_error("a beat needs a length in seconds");
    require_identifier(role, "guard dialogue role");

    std::string s = skald_header(modid);
    s += "\t\t<FaderDialog Name=\"" + xml_escape(name) + "\">\r\n";
    s += "\t\t\t<Text Text=\"" + xml_escape(name) + "\" />\r\n";
    s += "\t\t\t<Dialogue TechnicalStatus=\"Enabled\" Initiator=\"Player\""
         " AllowGreeting=\"false\" AllowFarewell=\"false\">\r\n";

    auto commands_for = [&](const FaceDef& face, const std::string& subject) {
        const std::string who = xml_escape(role);
        std::string c = "\t\t\t\t\t\t\t\t\t\t\t<Commands>";
        if (face.kind == FaceDef::Speak) {
            c += "<AnimationHeadCommand Role=\"" + who +
                 "\" Delay=\"0.15\" FragmentId=\"ADLG_FA_OpenMouth\" "
                 "Guid=\"79fbefd0-5b94-4a4e-9efa-650bcdddd59d\" Variant=\"0\" />"
                 "<AnimationHeadCommand Role=\"" + who +
                 "\" Delay=\"1.1\" FragmentId=\"ADLG_FA_Hmm\" "
                 "Guid=\"bac33065-1c6c-4def-969b-86d9bf436af1\" Variant=\"1\" />"
                 "<AnimationHeadCommand Role=\"" + who +
                 "\" Delay=\"2.0\" FragmentId=\"ADLG_FA_OpenMouth\" "
                 "Guid=\"79fbefd0-5b94-4a4e-9efa-650bcdddd59d\" Variant=\"0\" />";
        } else if (face.kind == FaceDef::Mood) {
            c += "<FacialMoodCommand Role=\"" + who + "\" FacialMood=\"" +
                 xml_escape(face.mood) + "\" />";
        } else if (face.kind == FaceDef::Head) {
            c += "<AnimationHeadCommand Role=\"" + who +
                 "\" Delay=\"0.15\" FragmentId=\"" + xml_escape(face.fragment) +
                 "\" Guid=\"" + xml_escape(face.guid) + "\" Variant=\"" +
                 xml_escape(face.variant) + "\" />";
        }
        c += "<CameraCommand Role=\"" + xml_escape(subject) +
             "\" CameraType=\"CloseUp\" /></Commands>\r\n";
        return c;
    };

    const std::string hold_key = dialogue_hold_key(modid, name);
    auto beat = [&](const std::string& speaker, double wait, double length,
                    const std::string& cmds) {
        std::string e;
        e += "\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + xml_escape(speaker) + "\"";
        if (wait > 0) e += " StartDelay=\"" + trim_number(wait) + "\"";
        e += " ReferenceLength=\"" + trim_number(length) + "\">\r\n";
        e += cmds;
        e += "\t\t\t\t\t\t\t\t\t\t</Response>\r\n";
        return e;
    };

    const std::string talk_var = talking_variable(modid);
    const std::string face_var = face_variable(modid);
    const double wait = std::min(beat_seconds, 2.5);

    auto sequence = [&](const std::string& tag, const std::string& condition,
                        const std::string& cmds, const std::string& exit) {
        std::string e;
        e += "\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"" + condition +
             "\" EndType=\"Decision\" Name=\"" + tag + "\" ExitScript=\"" + exit + "\">\r\n";
        e += "\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + xml_escape(hold_key) + "\" Text=\"" +
             xml_escape(kHoldPrompt) + "\" />\r\n";
        e += "\t\t\t\t\t\t\t\t\t<Elements>\r\n";
        e += beat(role, 0, wait / 2, cmds);
        e += beat("HENRY", wait, wait / 2, cmds);
        e += "\t\t\t\t\t\t\t\t\t</Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t<Decision Name=\"hold_" + tag + "\" Autoselect=\"true\">\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t<Sequences>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + xml_escape(talk_var) +
             "')==1\" EndType=\"GoTo\" GoToDecision=\"loop\" Name=\"stay_" + tag + "\">\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + xml_escape(role) + "\" />\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + xml_escape(talk_var) +
             "')!=1\" EndType=\"EndDialogue\" Name=\"go_" + tag + "\" ExitScript=\""
             "Moonshine.OnClosed()\">\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + xml_escape(role) + "\" />\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t</Sequences>\r\n";
        e += "\t\t\t\t\t\t\t\t\t</Decision>\r\n";
        e += "\t\t\t\t\t\t\t\t</Sequence>\r\n";
        return e;
    };

    const std::string talking = "gvar('" + xml_escape(talk_var) + "')==1 AND ";

    // Priority="General" (never Autoselect) merges "Can you help me find someone?" into
    // the guard's existing conversation menu alongside any vanilla options (such as
    // "I want to turn in a gang" in Kuttenberg). Picking it enters the unreachable
    // carrier's Autoselected `loop` decision via GoToDecision="loop".
    s += "\t\t\t\t<Decision Name=\"dec1\" Priority=\"General\">\r\n";
    s += "\t\t\t\t\t<Sequences>\r\n";
    s += "\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + xml_escape(talk_var) +
         "')!=1 AND gvar('" + xml_escape(app_alive_variable(modid)) +
         "')==1\" EndType=\"GoTo\" GoToDecision=\"loop\" Name=\"ask_find\" "
         "ExitScript=\"Moonshine.GuardFindStart()\">\r\n";
    s += "\t\t\t\t\t\t\t<UiPrompt StringName=\"" + xml_escape(guard_find_prompt_key(modid)) +
         "\" Text=\"" + xml_escape(guard_find_prompt_text()) + "\" />\r\n";
    s += "\t\t\t\t\t\t\t<Elements>\r\n";
    s += "\t\t\t\t\t\t\t\t<Response Role=\"" + xml_escape(role) + "\" />\r\n";
    s += "\t\t\t\t\t\t\t</Elements>\r\n";
    s += "\t\t\t\t\t\t</Sequence>\r\n";

    s += "\t\t\t\t\t\t<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"loop_c\">\r\n";
    s += "\t\t\t\t\t\t\t<Decision Name=\"loop\" Autoselect=\"true\">\r\n";
    s += "\t\t\t\t\t\t\t\t<Sequences>\r\n";
    for (int i = 0; i < kFaceCount; ++i) {
        const FaceDef& face = kFaces[i];
        s += sequence("face_" + xml_escape(face.name),
                      talking + "gvar('" + xml_escape(face_var) + "')==" + std::to_string(i),
                      commands_for(face, role), "Moonshine.Beat()");
    }
    s += sequence("face_henry",
                  talking + "gvar('" + xml_escape(face_var) + "')==" + std::to_string(kFaceCount + 1),
                  commands_for(kFaces[0], "HENRY"), "Moonshine.Beat()");
    {
        const std::string henry_camera =
            "\t\t\t\t\t\t\t\t\t\t\t<Commands><CameraCommand Role=\"HENRY\" CameraType=\"CloseUp\" />"
            "</Commands>\r\n";
        s += "\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"" + talking + "gvar('" +
             xml_escape(face_var) + "')==" + std::to_string(kFaceCount) +
             "\" EndType=\"Decision\" Name=\"menu\">\r\n";
        s += "\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + xml_escape(hold_key) + "\" Text=\"" +
             xml_escape(kHoldPrompt) + "\" />\r\n";
        s += "\t\t\t\t\t\t\t\t\t<Elements>\r\n";
        s += beat(role, 0, 0.25, henry_camera);
        s += beat("HENRY", 0.25, 0.25, henry_camera);
        s += "\t\t\t\t\t\t\t\t\t</Elements>\r\n";
        s += "\t\t\t\t\t\t\t\t\t<Decision Name=\"pick\">\r\n";
        s += "\t\t\t\t\t\t\t\t\t\t<Sequences>\r\n";
        for (int row = 1; row <= kMenuRows; ++row) {
            const bool last = row == kMenuRows;
            s += "\t\t\t\t\t\t\t\t\t\t\t<Sequence EndType=\"" +
                 std::string(last ? "EndDialogue" : "GoTo\" GoToDecision=\"loop") +
                 "\" Name=\"row_" + std::to_string(row) + "\" ExitScript=\"Moonshine.Picked(" +
                 std::to_string(row) + ")\">\r\n";
            s += "\t\t\t\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" +
                 xml_escape(menu_row_key(modid, row)) + "\" Text=\"" + xml_escape(kHoldPrompt) +
                 "\" />\r\n";
            s += "\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
            s += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + xml_escape(role) + "\" />\r\n";
            s += "\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
            s += "\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
        }
        s += "\t\t\t\t\t\t\t\t\t\t</Sequences>\r\n";
        s += "\t\t\t\t\t\t\t\t\t</Decision>\r\n";
        s += "\t\t\t\t\t\t\t\t</Sequence>\r\n";
    }
    s += "\t\t\t\t\t\t\t\t</Sequences>\r\n";
    s += "\t\t\t\t\t\t\t</Decision>\r\n";
    s += "\t\t\t\t\t\t</Sequence>\r\n";
    s += "\t\t\t\t\t</Sequences>\r\n";
    s += "\t\t\t\t</Decision>\r\n";

    s += "\t\t\t</Dialogue>\r\n";
    s += "\t\t</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    s = voiced_dialogue(s, "npc", "");
    // Strip leading tab indentation per line to shrink Skald XML parsing overhead.
    std::string compact;
    compact.reserve(s.size());
    bool line_start = true;
    for (char c : s) {
        if (line_start && c == '\t') continue;
        compact.push_back(c);
        line_start = (c == '\n');
    }
    return compact;
}


}  // namespace kcd2
