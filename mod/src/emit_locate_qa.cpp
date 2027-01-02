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

int locate_level_code(const std::string& level) {
    if (level == "trosecko") return 1;
    if (level == "kutnohorsko") return 2;
    if (level == "klaster") return 3;
    throw std::runtime_error("unknown level for locate quest: " + level);
}

std::string locate_slot_class(std::size_t slot) {
    if (slot >= kLocateShardSize) throw std::runtime_error("locate slot out of range");
    char buf[64];
    std::snprintf(buf, sizeof(buf), "6d6f6f6e-7368-6c74-8000-%012zx", slot);
    return buf;
}

std::string locate_slot_name(std::size_t slot) {
    return "locate_slot_" + std::to_string(slot);
}

std::string locate_shard_class(const std::string& level, std::size_t shard) {
    const int lvl = locate_level_code(level);
    char buf[64];
    std::snprintf(buf, sizeof(buf), "6d6f6f6e-7368-6c6f-80%02x-%012zx", lvl, shard);
    return buf;
}

std::string locate_shard_name(const std::string& level, std::size_t shard) {
    require_identifier(level, "level");
    return "locate_open_" + level + "_" + std::to_string(shard);
}

std::string locate_shard_node(const std::string& level, std::size_t shard) {
    require_identifier(level, "level");
    return "q_locate_" + level + "_" + std::to_string(shard);
}

std::vector<const LocateSoul*> locate_souls_in_level(const std::vector<LocateSoul>& locate_souls,
                                                     const std::string& level) {
    std::vector<const LocateSoul*> out;
    for (const LocateSoul& s : locate_souls) {
        if (s.level == level) out.push_back(&s);
    }
    return out;
}

std::size_t locate_shard_count(const std::vector<LocateSoul>& locate_souls, const std::string& level) {
    const std::size_t n = locate_souls_in_level(locate_souls, level).size();
    return (n + kLocateShardSize - 1) / kLocateShardSize;
}

std::string locate_node(const std::string& level) {
    require_identifier(level, "level");
    return "q_locate_" + level;
}

bool qa_has_quest(const QaNpc& q) {
    if (!q.favor.present || q.favor.flat_refusal || q.id <= 0) return false;
    const std::string& k = q.favor.task_kind;
    return !k.empty() && k != "loan" && k != "write_letter";
}

bool qa_npc_needs_pin(const QaNpc& q) {
    return qa_has_quest(q) &&
           (q.favor.task_kind == "pray" || q.favor.task_kind == "drop_off") &&
           !q.favor.task_pos.empty();
}

std::string qa_npc_quest_node(int id) {
    return "q_qaf_" + std::to_string(id);
}

std::string qa_npc_sel_class(int id) {
    char buf[40];
    std::snprintf(buf, sizeof(buf), "6d6f6f6e-7368-7162-8000-%012x", static_cast<unsigned int>(id));
    return buf;
}

std::string qa_npc_sel_name(int id) {
    return "qa_sel_" + std::to_string(id);
}

std::string qa_npc_pin_class(int id) {
    char buf[40];
    std::snprintf(buf, sizeof(buf), "6d6f6f6e-7368-7163-8000-%012x", static_cast<unsigned int>(id));
    return buf;
}

std::string qa_npc_pin_name(int id) {
    return "qa_pin_" + std::to_string(id);
}

std::string qa_favor_node(const std::string& level) {
    require_identifier(level, "level");
    return "q_qa_favor_" + level;
}

namespace {
std::string qa_lower(std::string s) {
    for (char& c : s) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return s;
}

std::string qa_clean_task_label(const QaNpc& q, const std::string& target_name) {
    std::string lbl = q.favor.task_label;
    while (!lbl.empty() && (lbl.back() == '.' || lbl.back() == ' ')) lbl.pop_back();
    const std::string& k = q.favor.task_kind;
    if (lbl.empty()) {
        if (k == "deliver") lbl = "Deliver the wrapped parcel";
        else if (k == "message") lbl = "Carry the message";
        else if (k == "collect") lbl = "Collect what is owed";
        else if (k == "settle_tab") lbl = "Settle the tavern tab";
        else if (k == "check_in") lbl = "Check in";
        else if (k == "pray") lbl = "Pray at the marked wayside shrine";
        else if (k == "drop_off") lbl = "Leave the parcel at the marked spot";
        else if (k == "treat") lbl = "Bring the requested food or drink";
        else if (k == "supply") lbl = "Bring the requested supplies";
        else if (k == "forage") lbl = "Gather the requested fresh herbs";
        else if (k == "diagnose") lbl = "Bring the requested remedy";
        else lbl = "Complete the favour";
    } else if (lbl[0] >= 'a' && lbl[0] <= 'z') {
        lbl[0] = static_cast<char>(lbl[0] - 'a' + 'A');
    }
    if (!target_name.empty()) {
        const std::string lbl_lo = qa_lower(lbl);
        const std::string tgt_lo = qa_lower(target_name);
        const std::size_t sp = tgt_lo.find(' ');
        const std::string first_lo = (sp == std::string::npos) ? tgt_lo : tgt_lo.substr(0, sp);
        const bool has_name = (lbl_lo.find(tgt_lo) != std::string::npos) ||
                              (first_lo.size() >= 3 && lbl_lo.find(first_lo) != std::string::npos);
        if (!has_name) {
            if (k == "deliver" || k == "message") lbl += " to " + target_name;
            else if (k == "collect") lbl += " from " + target_name;
            else if (k == "settle_tab") lbl += " with " + target_name;
            else if (k == "check_in") lbl += " on " + target_name;
            else lbl += " (" + target_name + ")";
        }
    }
    return lbl;
}
}  // namespace

// Legacy save-compatibility shim for q_qa_favor_<level>.xml: resets to None when
// kQaFavorClearClass is pulsed so a save made before per-NPC quests closes cleanly.
std::string emit_qa_favor_quest(const std::string& modid, const std::string& level) {
    require_identifier(modid, "modid");
    require_identifier(level, "level");
    const std::string node = qa_favor_node(level);
    const std::string rfo = " RequiredForOutput=\"" + xml_escape(level) + "\"";
    auto key = [&](const std::string& part) { return modid + "_" + node + "_" + part; };
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };

    std::string s = skald_header(modid);
    s += t(2) + "<Quest Name=\"" + node + "\" Type=\"Micro\">\r\n";
    s += t(3) + "<Ports />\r\n";
    s += t(3) + "<Nodes>\r\n";
    s += t(4) + "<ObjectProperties Name=\"playerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
    s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
    s += t(4) + "</ObjectProperties>\r\n";
    s += t(4) + "<Function Name=\"clearClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                "DeclaringType=\"wh::entitymodule\">\r\n";
    s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + std::string(kQaFavorClearClass) + "\" />\r\n";
    s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
    s += t(4) + "</Function>\r\n";
    s += t(4) + "<ItemDescriptorTrigger Name=\"clearTrig\">\r\n";
    s += t(5) + "<Edge From=\"clearClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
    s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
    s += t(5) + "<Edge From=\"questState.Active\" To=\"IsActive\" />\r\n";
    s += t(4) + "</ItemDescriptorTrigger>\r\n";
    s += t(4) + "<State Name=\"questState\"" + rfo + " TypeT=\"wh::questmodule::QuestProgress\">\r\n";
    s += t(5) + "<Edge From=\"clearTrig.OnAcquire\" To=\"SetNone\" />\r\n";
    s += t(4) + "</State>\r\n";
    s += t(4) + "<Output Name=\"Output\">\r\n";
    s += t(5) + "<Edge From=\"questState.State\" To=\"Progress\" />\r\n";
    s += t(4) + "</Output>\r\n";
    s += t(3) + "</Nodes>\r\n";
    s += t(3) + "<Assets>\r\n";
    s += t(4) + "<SoulAsset Name=\"player\" SharedSoulGuids=\"" + std::string(kPlayerSoulGuid) + "\" />\r\n";
    s += t(3) + "</Assets>\r\n";
    s += t(3) + "<Text StringName=\"" + key("title") + "\" Text=\"A Small Favour\" />\r\n";
    s += t(3) + "<QuestName StringName=\"" + key("name") + "\" Text=\"A Small Favour\" />\r\n";
    s += t(3) + "<QuestDescription StringName=\"" + key("description") +
         "\" Text=\"A local resident asked Henry for a small favour in return for answering his questions.\" />\r\n";
    s += t(3) + "<Objectives />\r\n";
    s += t(2) + "</Quest>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return s;
}

std::vector<std::pair<std::string, std::string>> qa_favor_localization(const std::string& modid,
                                                                       const std::string& level) {
    const std::string node = qa_favor_node(level);
    auto key = [&](const std::string& part) { return modid + "_" + node + "_" + part; };
    return {
        {key("title"), "A Small Favour"},
        {key("name"), "A Small Favour"},
        {key("description"), "A local resident asked Henry for a small favour in return for answering his questions."},
    };
}

// Individual per-NPC Type="Micro" favor quest (q_qaf_<id>.xml).
// Driven by a 2-step pocket token pulse: qa_sel_<id> arms `arm`, then one of the four
// shared action tokens (open / ready / done / fail) fires the transition and disarms `arm`.
std::string emit_qa_npc_favor_quest(const std::string& modid,
                                    const QaNpc& q,
                                    const std::string& giver_guid,
                                    const std::string& target_guid,
                                    const std::string& target_name) {
    require_identifier(modid, "modid");
    require_identifier(q.level, "level");
    const std::string node = qa_npc_quest_node(q.id);
    const std::string rfo = " RequiredForOutput=\"" + xml_escape(q.level) + "\"";
    auto key = [&](const std::string& part) { return modid + "_" + node + "_" + part; };
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };

    const std::string who = q.full_name.empty() ? q.soul_name : q.full_name;
    const std::string title = "A Favour for " + who;
    const std::string label = qa_clean_task_label(q, target_name);
    const std::string desc = who + " asked Henry for a small favour: " + label +
                             ". Finish it within three days and return to ask your questions.";
    const std::string obj1_log = who + " asked Henry to: " + label + ".";
    const std::string obj2_name = "Return to " + who;
    const std::string obj2_log = "The favour is done. Return to " + who + " to claim their answers.";
    const bool use_target = !target_guid.empty();
    const bool use_pin = !use_target && qa_npc_needs_pin(q);
    const bool use_giver = !giver_guid.empty();

    std::string s = skald_header(modid);
    s += t(2) + "<Quest Name=\"" + node + "\" Type=\"Micro\">\r\n";
    s += t(3) + "<Ports />\r\n";
    s += t(3) + "<Nodes>\r\n";
    s += t(4) + "<ObjectProperties Name=\"playerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
    s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
    s += t(4) + "</ObjectProperties>\r\n";
    s += t(4) + "<Function Name=\"alwaysTrue\" MethodName=\"math::boolean::Or\" DeclaringType=\"math::boolean\">\r\n";
    s += t(5) + "<Constant Name=\"A\" Value=\"true\" />\r\n";
    s += t(5) + "<Constant Name=\"B\" Value=\"true\" />\r\n";
    s += t(4) + "</Function>\r\n";

    auto emit_tok = [&](const char* cname, const char* tname, const std::string& cls, const char* gate) {
        s += t(4) + "<Function Name=\"" + std::string(cname) +
             "\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" DeclaringType=\"wh::entitymodule\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + cls + "\" />\r\n";
        s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
        s += t(4) + "</Function>\r\n";
        s += t(4) + "<ItemDescriptorTrigger Name=\"" + std::string(tname) + "\">\r\n";
        s += t(5) + "<Edge From=\"" + std::string(cname) + ".ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
        s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"" + std::string(gate) + "\" To=\"IsActive\" />\r\n";
        s += t(4) + "</ItemDescriptorTrigger>\r\n";
    };

    emit_tok("selClass", "selTrig", qa_npc_sel_class(q.id), "alwaysTrue.bool");
    s += t(4) + "<State Name=\"arm\" TypeT=\"bool\">\r\n";
    s += t(5) + "<Edge From=\"selTrig.OnAcquire\" To=\"SetTrue\" />\r\n";
    s += t(5) + "<Edge From=\"openTrig.OnAcquire\" To=\"SetFalse\" />\r\n";
    s += t(5) + "<Edge From=\"readyTrig.OnAcquire\" To=\"SetFalse\" />\r\n";
    s += t(5) + "<Edge From=\"doneTrig.OnAcquire\" To=\"SetFalse\" />\r\n";
    s += t(5) + "<Edge From=\"failTrig.OnAcquire\" To=\"SetFalse\" />\r\n";
    s += t(4) + "</State>\r\n";
    emit_tok("openClass", "openTrig", kQaActOpenClass, "arm.State");
    emit_tok("readyClass", "readyTrig", kQaActReadyClass, "arm.State");
    emit_tok("doneClass", "doneTrig", kQaActDoneClass, "arm.State");
    emit_tok("failClass", "failTrig", kQaActFailClass, "arm.State");

    s += t(4) + "<State Name=\"questState\"" + rfo + " TypeT=\"wh::questmodule::QuestProgress\">\r\n";
    s += t(5) + "<Edge From=\"openTrig.OnAcquire\" To=\"SetActive\" />\r\n";
    s += t(5) + "<Edge From=\"doneTrig.OnAcquire\" To=\"SetDone\" />\r\n";
    s += t(5) + "<Edge From=\"failTrig.OnAcquire\" To=\"SetFailed\" />\r\n";
    s += t(4) + "</State>\r\n";

    s += t(4) + "<State Name=\"obj1State\"" + rfo + " TypeT=\"Progress\">\r\n";
    s += t(5) + "<Edge From=\"openTrig.OnAcquire\" To=\"SetActive\" />\r\n";
    s += t(5) + "<Edge From=\"readyTrig.OnAcquire\" To=\"SetDone\" />\r\n";
    s += t(5) + "<Edge From=\"doneTrig.OnAcquire\" To=\"SetDone\" />\r\n";
    s += t(5) + "<Edge From=\"failTrig.OnAcquire\" To=\"SetNone\" />\r\n";
    s += t(4) + "</State>\r\n";
    s += t(4) + "<obj_task Name=\"obj1Vis\"" + rfo + ">\r\n";
    s += t(5) + "<Edge From=\"obj1State.State\" To=\"Progress\" />\r\n";
    s += t(4) + "</obj_task>\r\n";

    s += t(4) + "<State Name=\"obj2State\"" + rfo + " TypeT=\"Progress\">\r\n";
    s += t(5) + "<Edge From=\"readyTrig.OnAcquire\" To=\"SetActive\" />\r\n";
    s += t(5) + "<Edge From=\"doneTrig.OnAcquire\" To=\"SetDone\" />\r\n";
    s += t(5) + "<Edge From=\"failTrig.OnAcquire\" To=\"SetNone\" />\r\n";
    s += t(4) + "</State>\r\n";
    s += t(4) + "<obj_return Name=\"obj2Vis\"" + rfo + ">\r\n";
    s += t(5) + "<Edge From=\"obj2State.State\" To=\"Progress\" />\r\n";
    s += t(4) + "</obj_return>\r\n";

    s += t(4) + "<Output Name=\"Output\">\r\n";
    s += t(5) + "<Edge From=\"questState.State\" To=\"Progress\" />\r\n";
    s += t(4) + "</Output>\r\n";
    s += t(3) + "</Nodes>\r\n";

    s += t(3) + "<Assets>\r\n";
    s += t(4) + "<SoulAsset Name=\"player\" SharedSoulGuids=\"" + std::string(kPlayerSoulGuid) + "\" />\r\n";
    if (use_giver) {
        s += t(4) + "<SoulAsset Name=\"giver\" SharedSoulGuids=\"" + xml_escape(giver_guid) + "\" />\r\n";
    }
    if (use_target) {
        s += t(4) + "<SoulAsset Name=\"target\" SharedSoulGuids=\"" + xml_escape(target_guid) + "\" />\r\n";
    }
    if (use_pin) {
        s += t(4) + "<ItemOnGroundAsset Name=\"spotmark\" ItemClassGuids=\"" + qa_npc_pin_class(q.id) + "\" />\r\n";
    }
    s += t(3) + "</Assets>\r\n";

    s += t(3) + "<Text StringName=\"" + key("title") + "\" Text=\"" + xml_escape(title) + "\" />\r\n";
    s += t(3) + "<QuestName StringName=\"" + key("name") + "\" Text=\"" + xml_escape(title) + "\" />\r\n";
    s += t(3) + "<QuestDescription StringName=\"" + key("description") + "\" Text=\"" + xml_escape(desc) + "\" />\r\n";
    s += t(3) + "<Objectives>\r\n";

    s += t(4) + "<Objective TypeT=\"Progress\" Name=\"obj_task\">\r\n";
    s += t(5) + "<LocalizedName StringName=\"" + key("obj_task") + "\" Text=\"" + xml_escape(label) + "\" />\r\n";
    s += t(5) + "<Logs>\r\n";
    s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
    s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\"" +
         std::string(use_target ? " Marker=\"target\"" : (use_pin ? " Marker=\"spotmark\"" : "")) + ">\r\n";
    s += t(7) + "<Log StringName=\"" + key("log_task") + "\" Text=\"" + xml_escape(obj1_log) + "\" />\r\n";
    s += t(6) + "</EnumLog>\r\n";
    s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
    s += t(5) + "</Logs>\r\n";
    s += t(4) + "</Objective>\r\n";

    s += t(4) + "<Objective TypeT=\"Progress\" Name=\"obj_return\">\r\n";
    s += t(5) + "<LocalizedName StringName=\"" + key("obj_return") + "\" Text=\"" + xml_escape(obj2_name) + "\" />\r\n";
    s += t(5) + "<Logs>\r\n";
    s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
    s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\"" +
         std::string(use_giver ? " Marker=\"giver\"" : "") + ">\r\n";
    s += t(7) + "<Log StringName=\"" + key("log_return") + "\" Text=\"" + xml_escape(obj2_log) + "\" />\r\n";
    s += t(6) + "</EnumLog>\r\n";
    s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
    s += t(5) + "</Logs>\r\n";
    s += t(4) + "</Objective>\r\n";

    s += t(3) + "</Objectives>\r\n";
    s += t(2) + "</Quest>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return s;
}

std::vector<std::pair<std::string, std::string>> qa_npc_favor_localization(
    const std::string& modid,
    const QaNpc& q,
    const std::string& target_name) {
    const std::string node = qa_npc_quest_node(q.id);
    auto key = [&](const std::string& part) { return modid + "_" + node + "_" + part; };
    const std::string who = q.full_name.empty() ? q.soul_name : q.full_name;
    const std::string title = "A Favour for " + who;
    const std::string label = qa_clean_task_label(q, target_name);
    const std::string desc = who + " asked Henry for a small favour: " + label +
                             ". Finish it within three days and return to ask your questions.";
    const std::string obj1_log = who + " asked Henry to: " + label + ".";
    const std::string obj2_name = "Return to " + who;
    const std::string obj2_log = "The favour is done. Return to " + who + " to claim their answers.";
    return {
        {key("title"), title},
        {key("name"), title},
        {key("description"), desc},
        {key("obj_task"), label},
        {key("log_task"), obj1_log},
        {key("obj_return"), obj2_name},
        {key("log_return"), obj2_log},
    };
}

// Legacy save-compatibility shim for q_locate_<level>.xml: carries no ItemOnGroundAsset and no
// Marker, and resets to None when kLocateClearClass is pulsed so a save made before sharding
// loses its old ground-pin markers and closes the retired task cleanly.
std::string emit_locate_quest(const std::string& modid, const std::string& level) {
    require_identifier(modid, "modid");
    require_identifier(level, "level");
    const std::string node = locate_node(level);
    const std::string rfo = " RequiredForOutput=\"" + xml_escape(level) + "\"";
    std::string upper_level = level;
    for (char& c : upper_level) {
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    }
    const std::string type_name = "MSQ_LOCATE_" + upper_level;
    auto key = [&](const char* part) {
        return modid + "_" + node + "_" + part;
    };
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };

    std::string s = skald_header(modid);
    s += t(2) + "<Quest Name=\"" + node + "\" Type=\"Micro\">\r\n";
    s += t(3) + "<Ports />\r\n";
    s += t(3) + "<Nodes>\r\n";
    s += t(4) + "<Function Name=\"alwaysTrue\" MethodName=\"math::boolean::Or\" DeclaringType=\"math::boolean\">\r\n";
    s += t(5) + "<Constant Name=\"A\" Value=\"true\" />\r\n";
    s += t(5) + "<Constant Name=\"B\" Value=\"true\" />\r\n";
    s += t(4) + "</Function>\r\n";
    s += t(4) + "<Function Name=\"spotOpenClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                "DeclaringType=\"wh::entitymodule\">\r\n";
    s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + std::string(kLocateShownClass) + "\" />\r\n";
    s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
    s += t(4) + "</Function>\r\n";
    s += t(4) + "<ItemDescriptorTrigger Name=\"spotOpen\">\r\n";
    s += t(5) + "<Edge From=\"spotOpenClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
    s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
    s += t(5) + "<Edge From=\"alwaysTrue.bool\" To=\"IsActive\" />\r\n";
    s += t(4) + "</ItemDescriptorTrigger>\r\n";
    s += t(4) + "<State Name=\"questState\"" + rfo + " TypeT=\"wh::questmodule::QuestProgress\">\r\n";
    s += t(5) + "<Edge From=\"spotOpen.OnAcquire\" To=\"SetActive\" />\r\n";
    s += t(5) + "<Edge From=\"locateClear.OnAcquire\" To=\"SetNone\" />\r\n";
    s += t(4) + "</State>\r\n";
    s += t(4) + "<ObjectProperties Name=\"playerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
    s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
    s += t(4) + "</ObjectProperties>\r\n";
    s += t(4) + "<Function Name=\"locateClearClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                "DeclaringType=\"wh::entitymodule\">\r\n";
    s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + std::string(kLocateClearClass) + "\" />\r\n";
    s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
    s += t(4) + "</Function>\r\n";
    s += t(4) + "<ItemDescriptorTrigger Name=\"locateClear\">\r\n";
    s += t(5) + "<Edge From=\"locateClearClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
    s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
    s += t(5) + "<Edge From=\"questState.Active\" To=\"IsActive\" />\r\n";
    s += t(4) + "</ItemDescriptorTrigger>\r\n";
    s += t(4) + "<State Name=\"locateState\"" + rfo + " TypeT=\"" + type_name + "\">\r\n";
    s += t(5) + "<Edge From=\"spotOpen.OnAcquire\" To=\"SetActive\" />\r\n";
    s += t(5) + "<Edge From=\"locateClear.OnAcquire\" To=\"SetNone\" />\r\n";
    s += t(4) + "</State>\r\n";
    s += t(4) + "<locate Name=\"objectiveVisualLocate\"" + rfo + ">\r\n";
    s += t(5) + "<Edge From=\"locateState.State\" To=\"Progress\" />\r\n";
    s += t(4) + "</locate>\r\n";
    s += t(4) + "<Output Name=\"Output\">\r\n";
    s += t(5) + "<Edge From=\"questState.State\" To=\"Progress\" />\r\n";
    s += t(4) + "</Output>\r\n";
    s += t(3) + "</Nodes>\r\n";
    s += t(3) + "<Types>\r\n";
    s += t(4) + "<Type TypeName=\"" + type_name + "\">\r\n";
    for (const auto& [name, value] : {std::pair{"None", "None"}, std::pair{"Active", "Started"},
                                      std::pair{"Shown", "Updated"}, std::pair{"Hidden", "Updated"},
                                      std::pair{"Done", "Completed"}, std::pair{"Canceled", "Canceled"}}) {
        s += t(5) + "<StateTypeEnumeration Name=\"" + std::string(name) + "\" ObjectiveValueType=\"" +
             value + "\" />\r\n";
    }
    s += t(4) + "</Type>\r\n";
    s += t(3) + "</Types>\r\n";
    s += t(3) + "<Assets>\r\n";
    s += t(4) + "<SoulAsset Name=\"player\" SharedSoulGuids=\"" + std::string(kPlayerSoulGuid) + "\" />\r\n";
    s += t(4) + "<ItemOnGroundAsset Name=\"spotmark\" ItemClassGuids=\"" + std::string(kLocatePinClass) + "\" />\r\n";
    s += t(3) + "</Assets>\r\n";
    s += t(3) + "<Text StringName=\"" + key("title") + "\" Text=\"Directions\" />\r\n";
    s += t(3) + "<QuestName StringName=\"" + key("name") + "\" Text=\"Directions\" />\r\n";
    s += t(3) + "<QuestDescription StringName=\"" + key("description") +
         "\" Text=\"Someone pointed Henry the way.\" />\r\n";
    s += t(3) + "<Objectives>\r\n";
    s += t(4) + "<Objective TypeT=\"" + type_name + "\" Name=\"locate\" IsOptional=\"true\">\r\n";
    s += t(5) + "<LocalizedName StringName=\"" + key("objective") + "\" Text=\"Follow the directions given\" />\r\n";
    s += t(5) + "<Logs>\r\n";
    s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
    s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"spotmark\" />\r\n";
    s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Shown\" />\r\n";
    s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Hidden\" />\r\n";
    s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
    s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
    s += t(5) + "</Logs>\r\n";
    s += t(4) + "</Objective>\r\n";
    s += t(3) + "</Objectives>\r\n";
    s += t(2) + "</Quest>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return s;
}

std::string emit_locate_shard_quest(const std::string& modid,
                                    const std::string& level,
                                    std::size_t shard,
                                    const std::vector<const LocateSoul*>& shard_souls) {
    require_identifier(modid, "modid");
    require_identifier(level, "level");
    if (shard_souls.empty() || shard_souls.size() > kLocateShardSize) {
        throw std::runtime_error("invalid locate shard size");
    }
    const std::string node = locate_shard_node(level, shard);
    const std::string rfo = " RequiredForOutput=\"" + xml_escape(level) + "\"";
    auto shared_key = [&](const char* part) { return modid + "_q_locate_shared_" + part; };
    auto soul_key = [&](const LocateSoul& ls, const char* part) {
        require_identifier(ls.soul_name, "locate soul_name");
        return modid + "_q_locate_soul_" + ls.soul_name + "_" + part;
    };
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };

    std::string s = skald_header(modid);
    s += t(2) + "<Quest Name=\"" + node + "\" Type=\"Micro\">\r\n";
    s += t(3) + "<Ports />\r\n";
    s += t(3) + "<Nodes>\r\n";
    s += t(4) + "<ObjectProperties Name=\"playerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
    s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
    s += t(4) + "</ObjectProperties>\r\n";
    s += t(4) + "<Function Name=\"alwaysTrue\" MethodName=\"math::boolean::Or\" DeclaringType=\"math::boolean\">\r\n";
    s += t(5) + "<Constant Name=\"A\" Value=\"true\" />\r\n";
    s += t(5) + "<Constant Name=\"B\" Value=\"true\" />\r\n";
    s += t(4) + "</Function>\r\n";
    s += t(4) + "<Function Name=\"shardOpenClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                "DeclaringType=\"wh::entitymodule\">\r\n";
    s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + locate_shard_class(level, shard) + "\" />\r\n";
    s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
    s += t(4) + "</Function>\r\n";
    s += t(4) + "<ItemDescriptorTrigger Name=\"shardOpen\">\r\n";
    s += t(5) + "<Edge From=\"shardOpenClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
    s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
    s += t(5) + "<Edge From=\"alwaysTrue.bool\" To=\"IsActive\" />\r\n";
    s += t(4) + "</ItemDescriptorTrigger>\r\n";
    s += t(4) + "<Function Name=\"locateClearClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                "DeclaringType=\"wh::entitymodule\">\r\n";
    s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + std::string(kLocateClearClass) + "\" />\r\n";
    s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
    s += t(4) + "</Function>\r\n";
    s += t(4) + "<ItemDescriptorTrigger Name=\"locateClear\">\r\n";
    s += t(5) + "<Edge From=\"locateClearClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
    s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
    s += t(5) + "<Edge From=\"questState.Active\" To=\"IsActive\" />\r\n";
    s += t(4) + "</ItemDescriptorTrigger>\r\n";
    s += t(4) + "<State Name=\"questState\"" + rfo + " TypeT=\"wh::questmodule::QuestProgress\">\r\n";
    s += t(5) + "<Edge From=\"shardOpen.OnAcquire\" To=\"SetActive\" />\r\n";
    s += t(5) + "<Edge From=\"locateClear.OnAcquire\" To=\"SetNone\" />\r\n";
    s += t(4) + "</State>\r\n";
    s += t(4) + "<State Name=\"armSlots\" TypeT=\"bool\">\r\n";
    s += t(5) + "<Edge From=\"shardOpen.OnAcquire\" To=\"SetTrue\" />\r\n";
    s += t(5) + "<Edge From=\"locateClear.OnAcquire\" To=\"SetFalse\" />\r\n";
    for (std::size_t i = 0; i < shard_souls.size(); ++i) {
        s += t(5) + "<Edge From=\"slot_" + std::to_string(i) + ".OnAcquire\" To=\"SetFalse\" />\r\n";
    }
    s += t(4) + "</State>\r\n";
    for (std::size_t i = 0; i < shard_souls.size(); ++i) {
        const std::string idx = std::to_string(i);
        s += t(4) + "<Function Name=\"slotClass_" + idx +
             "\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" DeclaringType=\"wh::entitymodule\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + locate_slot_class(i) + "\" />\r\n";
        s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
        s += t(4) + "</Function>\r\n";
        s += t(4) + "<ItemDescriptorTrigger Name=\"slot_" + idx + "\">\r\n";
        s += t(5) + "<Edge From=\"slotClass_" + idx + ".ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
        s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"armSlots.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</ItemDescriptorTrigger>\r\n";
        s += t(4) + "<State Name=\"objState_" + idx + "\"" + rfo + " TypeT=\"Progress\">\r\n";
        s += t(5) + "<Edge From=\"slot_" + idx + ".OnAcquire\" To=\"SetActive\" />\r\n";
        s += t(5) + "<Edge From=\"locateClear.OnAcquire\" To=\"SetNone\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<obj_" + idx + " Name=\"objVis_" + idx + "\"" + rfo + ">\r\n";
        s += t(5) + "<Edge From=\"objState_" + idx + ".State\" To=\"Progress\" />\r\n";
        s += t(4) + "</obj_" + idx + ">\r\n";
    }
    s += t(4) + "<Output Name=\"Output\">\r\n";
    s += t(5) + "<Edge From=\"questState.State\" To=\"Progress\" />\r\n";
    s += t(4) + "</Output>\r\n";
    s += t(3) + "</Nodes>\r\n";
    s += t(3) + "<Assets>\r\n";
    s += t(4) + "<SoulAsset Name=\"player\" SharedSoulGuids=\"" + std::string(kPlayerSoulGuid) + "\" />\r\n";
    for (std::size_t i = 0; i < shard_souls.size(); ++i) {
        s += t(4) + "<SoulAsset Name=\"soul_" + std::to_string(i) + "\" SharedSoulGuids=\"" +
             xml_escape(shard_souls[i]->soul_guid) + "\" />\r\n";
    }
    s += t(3) + "</Assets>\r\n";
    s += t(3) + "<Text StringName=\"" + shared_key("title") + "\" Text=\"Directions\" />\r\n";
    s += t(3) + "<QuestName StringName=\"" + shared_key("name") + "\" Text=\"Directions\" />\r\n";
    s += t(3) + "<QuestDescription StringName=\"" + shared_key("description") +
         "\" Text=\"Someone pointed me the way.\" />\r\n";
    s += t(3) + "<Objectives>\r\n";
    for (std::size_t i = 0; i < shard_souls.size(); ++i) {
        const LocateSoul& ls = *shard_souls[i];
        const std::string idx = std::to_string(i);
        const std::string obj_text = "Find " + ls.full_name;
        const std::string log_text = "I asked the way to " + ls.full_name + " and had it pointed out to me.";
        s += t(4) + "<Objective TypeT=\"Progress\" Name=\"obj_" + idx + "\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + soul_key(ls, "obj") + "\" Text=\"" +
             xml_escape(obj_text) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"soul_" + idx + "\">\r\n";
        s += t(7) + "<Log StringName=\"" + soul_key(ls, "log") + "\" Text=\"" + xml_escape(log_text) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
    }
    s += t(3) + "</Objectives>\r\n";
    s += t(2) + "</Quest>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return s;
}

std::vector<std::pair<std::string, std::string>> locate_localization(const std::string& modid,
                                                                     const std::string& level) {
    const std::string node = locate_node(level);
    auto key = [&](const char* part) { return modid + "_" + node + "_" + part; };
    return {
        {key("title"), "Directions"},
        {key("name"), "Directions"},
        {key("description"), "Someone pointed Henry the way."},
        {key("objective"), "Follow the directions given"},
    };
}

std::vector<std::pair<std::string, std::string>> locate_souls_localization(
    const std::string& modid, const std::vector<LocateSoul>& locate_souls) {
    std::vector<std::pair<std::string, std::string>> rows;
    if (locate_souls.empty()) return rows;
    auto shared_key = [&](const char* part) { return modid + "_q_locate_shared_" + part; };
    rows.emplace_back(shared_key("title"), "Directions");
    rows.emplace_back(shared_key("name"), "Directions");
    rows.emplace_back(shared_key("description"), "Someone pointed me the way.");
    rows.reserve(3 + locate_souls.size() * 2);
    std::set<std::string> seen;
    for (const LocateSoul& ls : locate_souls) {
        require_identifier(ls.soul_name, "locate soul_name");
        if (!seen.insert(ls.soul_name).second) continue;
        const std::string prefix = modid + "_q_locate_soul_" + ls.soul_name + "_";
        rows.emplace_back(prefix + "obj", "Find " + ls.full_name);
        rows.emplace_back(prefix + "log", "I asked the way to " + ls.full_name + " and had it pointed out to me.");
    }
    return rows;
}


std::vector<std::pair<std::string, std::string>> quest_localization(const std::string& modid,
                                                                    const Quest& quest) {
    std::vector<std::pair<std::string, std::string>> rows = {
        {quest_key(modid, quest.id, "title"), quest.name},
        {quest_key(modid, quest.id, "name"), quest.name},
        {quest_key(modid, quest.id, "description"), quest.description},
        {quest_key(modid, quest.id, "objective"), quest.objective},
        {quest_key(modid, quest.id, "log_started"), quest.log_started},
        {quest_key(modid, quest.id, "log_completed"), quest.log_completed},
        {quest_key(modid, quest.id, "log_giver_dead"), quest.log_giver_dead},
        {quest_key(modid, quest.id, "log_abandoned"), quest.abandoned_log()},
    };
    if (quest_returns(quest)) {
        rows.emplace_back(quest_key(modid, quest.id, "objective_return"), return_objective(quest));
    }
    if (!quest.log_cowed.empty()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_cowed"), quest.log_cowed);
    }
    if (!quest.log_target_dead.empty()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_target_dead"), quest.log_target_dead);
    }
    if (quest.is_deliver() && !quest.log_opened.empty()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_opened"), quest.log_opened);
    }
    if (quest.is_travel() && !quest.log_seen.empty()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_seen"), quest.log_seen);
    }
    if (quest.is_beat() && !quest.log_beaten.empty()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_beaten"), quest.log_beaten);
        if (quest.has_holder()) rows.emplace_back(quest_key(modid, quest.id, "log_yielded"), yielded_log(quest));
    }
    if (quest.is_pray() && !quest.log_prayed.empty()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_prayed"), quest.log_prayed);
    }
    if (quest.is_spot() && !quest.log_left.empty()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_left"), quest.log_left);
    }
    if (quest.is_seek() && !quest.log_found.empty()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_found"), quest.log_found);
    }
    if (quest.is_mind()) {
        for (int i = 0; i < 3 && i < quest.count && !quest.log_check[i].empty(); ++i) {
            rows.emplace_back(quest_key(modid, quest.id, "log_check_" + std::to_string(i + 1)), quest.log_check[i]);
        }
    }
    if ((quest.is_ask() || quest.is_ambush()) && !quest.log_told.empty()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_told"), quest.log_told);
    }
    if ((quest.is_retrieve() || quest.is_buy() || quest.is_deliver()) && quest.has_holder()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_handed"), handed_log(quest));
    }
    if (quest.is_find() && quest.count > 0) {
        rows.emplace_back(quest_key(modid, quest.id, "log_gathered"), gathered_log(quest));
    }
    if (quest.carries_on()) {
        const Quest filled = with_holder_lines(quest);
        rows.emplace_back(quest_key(modid, quest.id, "log_onward"), filled.log_onward);
        rows.emplace_back(quest_key(modid, quest.id, "objective_onward"), filled.objective_onward);
    }
    if (quest.has_fall()) {
        rows.emplace_back(quest_key(modid, quest.id, "objective_arranged"), quest.objective_arranged);
    }
    // The unyielding holder's journal (In the Stocks): the rebuff, and with a helper the
    // naming, the optional objective, the door and the key.
    if (quest.is_unyielding()) {
        const Quest filled = with_holder_lines(quest);
        rows.emplace_back(quest_key(modid, quest.id, "log_rebuffed"), filled.log_rebuffed);
        if (quest.has_helper()) {
            rows.emplace_back(quest_key(modid, quest.id, "log_named"), filled.log_named);
            rows.emplace_back(quest_key(modid, quest.id, "objective_helper"), filled.objective_helper);
            rows.emplace_back(quest_key(modid, quest.id, "log_letin"), filled.log_letin);
            if (quest.has_helper_threat()) rows.emplace_back(quest_key(modid, quest.id, "log_scared"), filled.log_scared);
            if (quest.has_key()) rows.emplace_back(quest_key(modid, quest.id, "log_keyed"), filled.log_keyed);
        }
    }
    // The counsel's journal (Blind Pride): the argument got, and the optional objective.
    if (quest.has_counsel()) {
        const Quest filled = with_holder_lines(quest);
        rows.emplace_back(quest_key(modid, quest.id, "log_counselled"), filled.log_counselled);
        rows.emplace_back(quest_key(modid, quest.id, "objective_counsel"), filled.objective_counsel);
    }
    if (quest.has_alt()) {
        const std::string a_obj = !quest.objective_alt.empty() ? quest.objective_alt : ("Speak to " + quest.alt_name);
        rows.emplace_back(quest_key(modid, quest.id, "objective_alt"), a_obj);
        if (!quest.log_alt.empty()) rows.emplace_back(quest_key(modid, quest.id, "log_alt"), quest.log_alt);
    }
    if (quest.has_dice_debtor()) {
        rows.emplace_back(quest_key(modid, quest.id, "objective_yara"), "Talk to " + quest.yara_name + " at the Hole in the Wall");
        if (!quest.log_vincent_debt.empty()) rows.emplace_back(quest_key(modid, quest.id, "log_vincent_debt"), quest.log_vincent_debt);
        if (!quest.log_yara_won.empty()) rows.emplace_back(quest_key(modid, quest.id, "log_yara_won"), quest.log_yara_won);
        if (!quest.log_yara_lost.empty()) rows.emplace_back(quest_key(modid, quest.id, "log_yara_lost"), quest.log_yara_lost);
        if (!quest.log_completed_topup.empty()) rows.emplace_back(quest_key(modid, quest.id, "log_completed_topup"), quest.log_completed_topup);
    }
    // The warning promised (npcdb.hpp warn_soul): the optional objective and its line.
    if (quest.has_warn()) {
        rows.emplace_back(quest_key(modid, quest.id, "objective_warn"), quest.objective_warn);
        if (!quest.log_warn.empty()) rows.emplace_back(quest_key(modid, quest.id, "log_warn"), quest.log_warn);
    }
    // A seek's clue-holders' objectives (emit.hpp clue_objective).
    if (quest.is_seek()) {
        for (std::size_t i = 1; i <= quest.clues.size(); ++i) {
            rows.emplace_back(quest_key(modid, quest.id, "objective_clue_" + std::to_string(i)),
                              clue_objective_text(quest, i));
        }
        if (quest.has_search()) {
            rows.emplace_back(quest_key(modid, quest.id, "objective_search"), search_objective_text(quest));
        }
    }
    if (quest.has_inspect()) {
        rows.emplace_back(quest_key(modid, quest.id, "objective_inspect"),
                          quest.inspect_objective.empty() ? std::string("Inspect the house and yard.")
                                                          : quest.inspect_objective);
        if (!quest.log_inspected.empty()) {
            rows.emplace_back(quest_key(modid, quest.id, "log_inspected"), quest.log_inspected);
        }
    }
    if (quest.has_stakeout()) {
        rows.emplace_back(quest_key(modid, quest.id, "objective_stakeout"),
                          quest.stakeout_objective.empty() ? std::string("Follow the suspect at night.")
                                                           : quest.stakeout_objective);
        if (!quest.log_denied.empty()) {
            rows.emplace_back(quest_key(modid, quest.id, "log_denied"), quest.log_denied);
        }
        if (!quest.stakeout_log_caught.empty()) {
            rows.emplace_back(quest_key(modid, quest.id, "stakeout_log_caught"), quest.stakeout_log_caught);
        }
    }
    if (quest.is_ambush() && !quest.log_directed.empty()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_directed"), quest.log_directed);
    }
    // Henry's own lines, for their barks' subtitles (emit_self_dialogue).
    for (const SelfLine& line : self_lines(quest)) {
        rows.emplace_back(self_alias(modid, quest.id, line), line.text);
    }
    // A holder's row said in the street, for its bubble (emit_street_dialogue).
    if (has_street_line(quest)) {
        rows.emplace_back(street_alias(modid, quest.id), quest.holder_followed);
    }
    // The hail's words, for the bark's subtitle (emit_hail_dialogue).
    if (!quest.hail.empty()) {
        rows.emplace_back(quest_key(modid, quest.id, "hail"), quest.hail);
        // And the look hint that goes up with it (emit_leg, hailLook).
        rows.emplace_back(quest_key(modid, quest.id, "look"), hail_look_text(quest));
    }
    // A street night's look hint on the holder (emit_leg, followLook).
    if (quest.has_follow()) {
        rows.emplace_back(quest_key(modid, quest.id, "look_holder"), follow_look_text(quest));
    }
    if ((quest.is_ambush() || quest.is_duel()) && !quest.log_ambushed.empty()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_ambushed"), quest.log_ambushed);
    }
    if (quest.has_written_log()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_written"), quest.log_written);
    }
    if (quest.has_expose()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_caught"), quest.log_caught);
    }
    if (quest.has_follow()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_followed"), quest.log_followed);
    }
    if (quest.has_bedside()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_denounced"), quest.log_denounced);
    }
    for (const std::string& how : quest.resolutions()) {
        rows.emplace_back(quest_key(modid, quest.id, "log_completed_" + how),
                          *resolution_log(quest, how));
    }
    return rows;
}


}  // namespace kcd2
