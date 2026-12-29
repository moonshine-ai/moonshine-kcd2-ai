#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "emit.hpp"

namespace kcd2 {

// Internal symbols in namespace kcd2 shared across emit_*.cpp translation units
// (not part of the public emit.hpp API).
extern const char* const kMenuDialogue;

std::string health_text(double h);
std::string gathered_log(const Quest& quest);
std::string handed_log(const Quest& quest);
std::string yielded_log(const Quest& quest);
const std::string* resolution_log(const Quest& quest, const std::string& how);
std::string hail_look_text(const Quest& quest);
std::string follow_class(const Quest& quest);
std::string follow_name(const Quest& quest);
std::string follow_look_text(const Quest& quest);
std::string talk_response(int depth, const std::string& who, const std::string& string_name,
                          const std::string& words);

std::string item_ui_key(const std::string& modid, const std::string& name);
std::string item_info_key(const std::string& modid, const std::string& name);
std::string letter_name(const Quest& quest);
std::string letter_page_key(const std::string& modid, const Quest& quest);
std::string letter_variant_page_key(const std::string& modid, const Quest& quest,
                                    const std::string& wrote);
std::string letter_page(const Quest& quest);

std::string qa_dance_variable(const std::string& modid);
std::string minstrel_state_variable(const std::string& modid);
std::string dance_silent_state_variable(const std::string& modid);
std::string dance_vip_variable(const std::string& modid, const std::string& tag);

struct FaceDef {
    const char* name;
    enum Kind { Idle, Speak, Mood, Head } kind;
    const char* mood;
    const char* fragment;
    const char* guid;
    const char* variant;
};
extern const FaceDef kFaces[];
extern const int kFaceCount;

namespace detail {

// Shared constants (originally in emit.cpp's top anonymous namespace).
inline constexpr const char* kHoldPrompt = "...";
inline constexpr const char* kCaptionClip = "bc.subtitles";
inline constexpr const char* kCaptionElement = "MoonshineCaption";
inline constexpr const char* kCaptionNameColor = "0xFFEE99";
inline constexpr const char* kCaptionPlayerColor = "0x66BFFF";
inline constexpr const char* kCaptionRowGap = "2.8";
inline constexpr const char* kSayHintText = "Speak";
inline constexpr const char* kSayHintId = "moonshine_say";
inline constexpr int kHintHold = 2;
inline constexpr int kHintClassBasic = 0;
inline constexpr int kHudHintHold = 1;
inline constexpr int kHudHintClassBasic = 0;
inline constexpr int kHudControlKeyV = 46;
inline constexpr int kHudControlKeyLAlt = 55;
inline constexpr int kHudControlPadTriggerR = 512 + 33;
inline constexpr int kHudControlPadShoulderL = 512 + 8;
inline constexpr int kHudControlPadR2 = 1024 + 8;
inline constexpr int kHudControlPadL1 = 1024 + 6;
inline constexpr const char* kHudNoControl = "4294967295";
inline constexpr int kSayHintAgainMillis = 400;
inline constexpr int kAliveBucketSeconds = 300;
inline constexpr const char* kAppDownLine =
    "[Moonshine] The conversation app is not running, so nobody here can answer you. "
    "Start moonshine_app and talk to them again.";
inline constexpr const char* kAppBusyLine =
    "[Moonshine] The conversation app did not answer in time. Give it a moment and talk to "
    "them again.";

struct VipDanceRole {
    const char* soul;
    const char* tag;
    const char* role;
    const char* metarole;
};

inline constexpr VipDanceRole kVipDanceRoles[] = {
    {"ttro_katerina",    "katerina",  "MOONSHINE_DANCE_KATERINA",  "MOONSHINE_DANCE_KATERINA_META"},
    {"tkop_ptacek",      "ptacek",    "MOONSHINE_DANCE_PTACEK",    "MOONSHINE_DANCE_PTACEK_META"},
    {"kkut_rozaRuthard", "roza",      "MOONSHINE_DANCE_ROZA",      "MOONSHINE_DANCE_ROZA_META"},
    {"tneb_klara",       "klara",     "MOONSHINE_DANCE_KLARA",     "MOONSHINE_DANCE_KLARA_META"},
    {"tsem_woman_2",     "myska",     "MOONSHINE_DANCE_MYSKA",     "MOONSHINE_DANCE_MYSKA_META"},
    {"tsla_woman_2",     "doubravka", "MOONSHINE_DANCE_DOUBRAVKA", "MOONSHINE_DANCE_DOUBRAVKA_META"},
};

// Common XML, Lua, and Skald helpers (emit_common.cpp).
std::string xml_escape(const std::string& in);
std::string xml_unescape(std::string text);
std::string lua_single(const std::string& text);
std::string voice_script(const std::string& body, const std::string& npc, const std::string& soul);
std::string voiced_sequences(const std::string& xml, const std::string& npc, const std::string& soul,
                             const std::string& skip_sequence = "");
std::string voiced_sequences_grouped(const std::string& xml, const std::string& npc, const std::string& soul,
                                     const std::string& dec_name, const std::string& vseq_var,
                                     int& next_slot, std::string& bodies);
std::string voiced_dialogue(const std::string& xml, const std::string& npc_gender, const std::string& soul);
std::string skill_taught(const std::string& words);
std::string lua_escape(const std::string& in);
std::string hot_reload_safe(const std::string& lua, const std::string& g);
std::string lua_class_list(const std::string& classes);
std::string skald_header(const std::string& database);
void require_identifier(const std::string& name, const char* what);
std::string trim_number(double value);
std::string table_header();
std::vector<std::string> dance_level_nodes_for(const std::string& level);

// Quest helpers shared across emit_quest_*.cpp and emit_dialogues_*.cpp (emit_quest_ids.cpp).
Quest with_holder_lines(Quest q);
std::string emit_brawl(const Quest& quest, bool seen);
bool port_leads_on(const std::string& how, const std::string& after_how);
std::string giver_var(const std::string& modid, const std::string& quest_id, const char* tag);

// Lua runtime section emitters (emit_lua_*.cpp).
std::string state_lua(const std::string& g);
void append_lua_core(std::string& s, const std::string& g, const std::string& modid);
void append_lua_npc_orders(std::string& s, const std::string& g, const std::string& modid);
void append_lua_mutt(std::string& s, const std::string& g, const std::string& modid);
void append_lua_duel(std::string& s, const std::string& g, const std::string& modid);
void append_lua_conversation(std::string& s, const std::string& g, const std::string& modid);
void append_lua_watchers(std::string& s, const std::string& g, const std::string& modid,
                         const std::vector<LocateSoul>& locate_souls);
void append_lua_quests(std::string& s, const std::string& g, const std::string& modid);

}  // namespace detail
}  // namespace kcd2
