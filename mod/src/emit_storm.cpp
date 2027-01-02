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

std::string ui_name_key(const std::string& modid, const std::string& soul_name) {
    return modid + "_" + soul_name;
}

std::string conversation_hint_key(const std::string& modid) {
    return modid + "_conversation";
}

std::string favour_hint_key(const std::string& modid) {
    return modid + "_favour";
}

std::string say_hint_key(const std::string& modid) {
    return modid + "_say_hint";
}

std::string say_hint_text() {
    return kSayHintText;
}

std::string emit_storm_root(const std::string& modid, bool with_roles) {
    // The task names and classes must match the game's own, since setUiName is
    // only honoured under the names class and addRole under the roles class.
    // Source paths are relative to Libs/Storm and use backslashes, as every
    // shipped storm root does.
    std::string s;
    s += "<?xml version=\"1.0\"?>\r\n";
    s += "<storm>\r\n";
    s += "\t<tasks>\r\n";
    s += "\t\t<task name=\"names\" class=\"names\">\r\n";
    s += "\t\t\t<source path=\"names\\" + modid + ".xml\" />\r\n";
    s += "\t\t</task>\r\n";
    if (with_roles) {
        s += "\t\t<task name=\"roles\" class=\"roles\">\r\n";
        s += "\t\t\t<source path=\"roles\\" + modid + ".xml\" />\r\n";
        s += "\t\t</task>\r\n";
    }
    s += "\t</tasks>\r\n";
    s += "</storm>\r\n";
    return s;
}

std::string guard_role(const std::string& modid) {
    (void)modid;
    return "MOONSHINE_GUARD";
}

std::string guard_metarole(const std::string& modid) {
    (void)modid;
    return "MOONSHINE_GUARD_META";
}

std::string guard_dialogue_node() {
    return "guard_talk";
}

std::string guard_find_prompt_key(const std::string& modid) {
    return modid + "_guard_find_prompt";
}

std::string guard_find_prompt_text() {
    return "Can you help me find someone?";
}

std::string minstrel_role(const std::string& modid) {
    (void)modid;
    return "MOONSHINE_MINSTREL";
}

std::string minstrel_metarole(const std::string& modid) {
    (void)modid;
    return "MOONSHINE_MINSTREL_META";
}

std::string dance_silent_role(const std::string& modid) {
    (void)modid;
    return "MOONSHINE_DANCE_SILENT";
}

std::string dance_silent_metarole(const std::string& modid) {
    (void)modid;
    return "MOONSHINE_DANCE_SILENT_META";
}

std::string qa_shard_role(std::size_t shard) {
    return "MOONSHINE_QA_" + std::to_string(shard);
}

std::string qa_shard_metarole(std::size_t shard) {
    return "MOONSHINE_QA_" + std::to_string(shard) + "_META";
}

std::string qa_dialogue_shard_node(std::size_t shard) {
    return "talk_qa_" + std::to_string(shard);
}

bool level_has_qa_npcs(const std::vector<QaNpc>& qa_npcs, const std::string& level) {
    for (const QaNpc& q : qa_npcs) {
        if (q.level.empty() || q.level == level) return true;
    }
    return false;
}

std::string emit_metarole_table(const std::string& modid, const std::string& metarole,
                                const std::vector<Quest>& quests,
                                bool with_guards) {
    require_identifier(metarole, "dialogue metarole");
    (void)modid;

    std::string s = table_header();
    s += "\t<metaroles version=\"1\">\r\n";
    s += "\t\t<metarole metarole_name=\"" + metarole + "\" />\r\n";
    if (with_guards) {
        s += "\t\t<metarole metarole_name=\"" + guard_metarole(modid) + "\" />\r\n";
    }
    s += "\t\t<metarole metarole_name=\"" + minstrel_metarole(modid) + "\" />\r\n";
    s += "\t\t<metarole metarole_name=\"" + dance_silent_metarole(modid) + "\" />\r\n";
    for (const auto& vr : kVipDanceRoles) {
        s += "\t\t<metarole metarole_name=\"" + std::string(vr.metarole) + "\" />\r\n";
    }
    // One more per quest, for the holder alone. A dialogue speaks to whoever holds its
    // Role, so a quest's own dialogue needs a role nobody but its holder has, or every
    // talkable soul would be offering to give the axe back.
    for (const Quest& q : quests) {
        s += "\t\t<metarole metarole_name=\"" + giver_metarole(q.id) + "\" />\r\n";
        if (q.has_holder()) {   // a find or a travel has no holder to speak through one
            s += "\t\t<metarole metarole_name=\"" + holder_metarole(q.id) + "\" />\r\n";
        }
        // And one for the soul an ask's word is carried on to, for the same reason.
        if (q.carries_on()) {
            s += "\t\t<metarole metarole_name=\"" + onward_metarole(q.id) + "\" />\r\n";
        }
        // And one for the one who can let Henry in (In the Stocks' Elsbeth).
        if (q.has_helper()) {
            s += "\t\t<metarole metarole_name=\"" + helper_metarole(q.id) + "\" />\r\n";
        }
        // And one for the one with the argument (Blind Pride's Brother Thomas).
        if (q.has_counsel()) {
            s += "\t\t<metarole metarole_name=\"" + counsel_metarole(q.id) + "\" />\r\n";
        }
        if (q.has_alt()) {
            s += "\t\t<metarole metarole_name=\"" + alt_metarole(q.id) + "\" />\r\n";
        }
        if (q.has_dice_debtor()) {
            s += "\t\t<metarole metarole_name=\"" + yara_metarole(q.id) + "\" />\r\n";
        }
        // And one for each of a seek's clue-holders (Plump as a Friar's neighbours).
        for (std::size_t i = 1; i <= q.clues.size(); ++i) {
            s += "\t\t<metarole metarole_name=\"" + clue_metarole(q.id, i) + "\" />\r\n";
        }
        // And one for a duel's man, whose taunt is forced on Henry as he lands.
        if (q.has_duel_taunt()) {
            s += "\t\t<metarole metarole_name=\"" + taunt_metarole(q.id) + "\" />\r\n";
        }
    }
    for (std::size_t sh = 0; sh < kQaDialogueShards; ++sh) {
        s += "\t\t<metarole metarole_name=\"" + qa_shard_metarole(sh) + "\" />\r\n";
    }
    s += "\t</metaroles>\r\n";
    s += "</database>\r\n";
    return s;
}

std::string emit_role_table(const std::string& modid,
                            const std::string& role,
                            const std::string& metarole,
                            const std::vector<Quest>& quests,
                            bool with_guards) {
    require_identifier(role, "dialogue role");
    require_identifier(metarole, "dialogue metarole");
    if (role == metarole) {
        throw std::runtime_error("role and metarole need different names, the way SMLOUVANI_MUZ "
                                 "sits under SMLOUVANI");
    }
    (void)modid;

    // metarole_name is the group this role belongs to. Pointing it at our own
    // group rather than the shipped NPC one is what makes the role reachable at
    // runtime, since granting a metarole satisfies the roles beneath it -- which
    // is how borrowing SMLOUVANI produced a haggling dialogue whose lines belong
    // to SMLOUVANI_MUZ. _role_string_name is the role's own display key, unused
    // here but present on all 5430 shipped rows.
    //
    // The gendered pair is load-bearing for AddMetaRoleByName. A metarole with only
    // an ungendered child was declared and merged, then silently refused to attach
    // to a living soul: after grant the metarole list was unchanged, RequestDialog
    // returned true, and no session opened. SMLOUVANI ships MUZ and ZENA; matching
    // that shape is what makes the grant take. The ungendered row stays because the
    // dialogue's Role attribute names it.
    std::string s = table_header();
    s += "\t<roles version=\"1\">\r\n";
    auto row = [&](const std::string& name, const std::string& group,
                   const std::string& string_name) {
        return "\t\t<role _locked=\"false\" _role_string_name=\"" + string_name +
               "\" metarole_name=\"" + group + "\" role_name=\"" + name + "\" />\r\n";
    };
    auto triple = [&](const std::string& name, const std::string& group) {
        s += row(name, group, "role_" + name);
        s += row(name + "_MUZ", group, "role_" + name + "_(MUZ)");
        s += row(name + "_ZENA", group, "role_" + name + "_(ZENA)");
    };
    triple(role, metarole);
    if (with_guards) {
        triple(guard_role(modid), guard_metarole(modid));
    }
    triple(minstrel_role(modid), minstrel_metarole(modid));
    triple(dance_silent_role(modid), dance_silent_metarole(modid));
    for (std::size_t sh = 0; sh < kQaDialogueShards; ++sh) {
        triple(qa_shard_role(sh), qa_shard_metarole(sh));
    }
    for (const auto& vr : kVipDanceRoles) {
        triple(vr.role, vr.metarole);
    }
    // The holder roles, the same shape under their own metaroles, since the gendered
    // pair is what lets AddMetaRoleByName reach a soul on an old save.
    for (const Quest& q : quests) {
        triple(giver_role(q.id), giver_metarole(q.id));
        if (q.has_holder()) triple(holder_role(q.id), holder_metarole(q.id));
        if (q.carries_on()) triple(onward_role(q.id), onward_metarole(q.id));
        if (q.has_helper()) triple(helper_role(q.id), helper_metarole(q.id));
        if (q.has_counsel()) triple(counsel_role(q.id), counsel_metarole(q.id));
        if (q.has_alt()) triple(alt_role(q.id), alt_metarole(q.id));
        if (q.has_dice_debtor()) triple(yara_role(q.id), yara_metarole(q.id));
        for (std::size_t i = 1; i <= q.clues.size(); ++i) {
            triple(clue_role(q.id, i), clue_metarole(q.id, i));
        }
        if (q.has_duel_taunt()) triple(taunt_role(q.id), taunt_metarole(q.id));
    }
    s += "\t</roles>\r\n";
    s += "</database>\r\n";
    return s;
}

std::string emit_storm_roles(const std::string& modid,
                             const std::vector<Persona>& personas,
                             const std::vector<std::string>& only_souls,
                             const std::string& role,
                             const std::vector<Quest>& quests,
                             std::size_t* granted,
                             const std::vector<GuardSoul>& guards,
                             const std::vector<DanceSoul>& dance_souls,
                             const std::vector<QaNpc>& qa_npcs) {
    require_identifier(role, "dialogue role");

    const std::set<std::string> allowed(only_souls.begin(), only_souls.end());

    std::string s;
    s += "<?xml version=\"1.0\"?>\r\n";
    s += "<!DOCTYPE storm SYSTEM \"..\\storm.dtd\">\r\n";
    s += "<storm>\r\n";
    s += "\t<rules>\r\n";
    std::size_t count = 0;
    auto rule = [&](const std::string& tag, const std::string& soul_name, const std::string& r) {
        const std::string soul = xml_escape(soul_name);
        s += "\t\t<rule name=\"" + modid + "_" + tag + "_" + soul + "\">\r\n";
        s += "\t\t\t<selectors><hasName name=\"" + soul + "\" /></selectors>\r\n";
        s += "\t\t\t<operations><addRole name=\"" + xml_escape(r) + "\" /></operations>\r\n";
        s += "\t\t</rule>\r\n";
    };
    for (const Persona& p : personas) {
        if (!allowed.empty() && allowed.count(p.soul_name) == 0) continue;
        rule("talk", p.soul_name, role);
        ++count;
    }
    const std::string g_role = guard_role(modid);
    for (const GuardSoul& gs : guards) {
        if (!allowed.empty() && allowed.count(gs.soul_name) == 0) continue;
        rule("guard", gs.soul_name, g_role);
    }
    for (const auto& vr : kVipDanceRoles) {
        if (!allowed.empty() && allowed.count(vr.soul) == 0) continue;
        rule("dance_vip", vr.soul, vr.role);
    }
    const std::string ds_role = dance_silent_role(modid);
    for (const DanceSoul& ds : dance_souls) {
        if (!ds.silent_vanilla) continue;
        if (!allowed.empty() && allowed.count(ds.soul_name) == 0) continue;
        rule("dance_sil", ds.soul_name, ds_role);
    }
    for (const QaNpc& q : qa_npcs) {
        if (!allowed.empty() && allowed.count(q.soul_name) == 0) continue;
        const std::size_t sh = static_cast<std::size_t>(q.id > 0 ? q.id : 0) % kQaDialogueShards;
        rule("qa", q.soul_name, qa_shard_role(sh));
    }
    // The holder of each quest gets that quest's role as well, so its dialogue has a
    // speaker from the moment the soul is made. Souls made before the mod was enabled
    // are reached at runtime instead, the same way as the talk role.
    for (const Quest& q : quests) {
        rule("give", q.giver_soul, giver_role(q.id));
        if (q.has_holder()) rule("hold", q.target_soul, holder_role(q.id));
        if (q.carries_on()) rule("onward", q.onward_soul, onward_role(q.id));
        if (q.has_helper()) rule("helper", q.helper_soul, helper_role(q.id));
        if (q.has_counsel()) rule("counsel", q.counsel_soul, counsel_role(q.id));
        if (q.has_alt()) rule("alt", q.alt_soul, alt_role(q.id));
        if (q.has_dice_debtor()) rule("yara", q.yara_soul, yara_role(q.id));
        for (std::size_t i = 1; i <= q.clues.size(); ++i) {
            rule("clue" + std::to_string(i), q.clues[i - 1].soul, clue_role(q.id, i));
        }
        // And a duel's man his taunt role (bugs.txt 23 Nov 2026, the yard: four runs of
        // AddMetaRoleByName(MSQ_…_TAUNT) read back false on him and his say never came,
        // where every role with a rule here -- holder, helper, counsel -- read true).
        if (q.has_duel_taunt()) rule("taunt", q.target_soul, taunt_role(q.id));
    }
    s += "\t</rules>\r\n";
    s += "</storm>\r\n";
    if (granted) *granted = count;
    return s;
}

std::string emit_storm_rules(const std::string& modid,
                             const std::vector<Persona>& personas,
                             int rule_order) {
    std::string s;
    s += "<?xml version=\"1.0\"?>\r\n";
    s += "<!DOCTYPE storm SYSTEM \"..\\storm.dtd\">\r\n";
    s += "<storm>\r\n";
    s += "\t<rules>\r\n";
    for (const Persona& p : personas) {
        // A game-named soul cast by exception keeps the name the game gave them.
        if (p.game_named) continue;
        const std::string soul = xml_escape(p.soul_name);
        s += "\t\t<rule name=\"" + modid + "_" + soul + "\"";
        if (rule_order != 0) {
            s += " order=\"" + std::to_string(rule_order) + "\"";
        }
        s += ">\r\n";
        s += "\t\t\t<selectors><hasName name=\"" + soul + "\" /></selectors>\r\n";
        s += "\t\t\t<operations><setUiName name=\"" +
             xml_escape(ui_name_key(modid, p.soul_name)) + "\" /></operations>\r\n";
        s += "\t\t</rule>\r\n";
    }
    s += "\t</rules>\r\n";
    s += "</storm>\r\n";
    return s;
}

std::string emit_localization(
    const std::string& modid,
    const std::vector<Persona>& personas,
    const std::vector<std::pair<std::string, std::string>>& extras) {
    // The shipped text_ui_*.xml files have no XML declaration and no BOM. The
    // middle cell is ignored by the game; the third is what players read.
    auto row = [](const std::string& key, const std::string& text) {
        return "<Row><Cell>" + key + "</Cell><Cell>" + text + "</Cell><Cell>" + text +
               "</Cell></Row>\r\n";
    };

    std::string s;
    s += "<Table>\r\n";
    for (const Persona& p : personas) {
        if (p.game_named) continue;   // no rename rule, so no name row (emit_storm_rules)
        s += row(xml_escape(ui_name_key(modid, p.soul_name)), xml_escape(p.full_name));
    }
    for (const auto& e : extras) {
        s += row(xml_escape(e.first), xml_escape(e.second));
    }
    s += row("ui_mn_examine_ribbon", "Examine torn red cloth");
    s += row("ui_mn_examine_ladder", "Examine ladder marks");
    s += row("ui_mn_look_ribbon", "Look at torn red cloth");
    s += row("ui_mn_look_ladder", "Look at ladder marks");
    s += row("ui_mn_wait_noises", "Wait for the noises");
    s += row("ui_mn_wait_evening", "Wait until midnight");
    s += row("ui_mn_wait_listening", "You wait, listening for any noise...");
    s += row("ui_mn_talk_yara", "Talk to Dicer Yara");
    s += row("ui_mn_charity_won", "You won 50 groschen for Constance! Loaned badge returned.");
    s += row("ui_mn_charity_lost", "You lost the 25 groschen wager. Loaned badge returned.");
    s += row("ui_mn_charity_refund", "Dice game cancelled. Wager and loaned badge returned.");
    s += row("ui_mn_wait_evening_msg", "You wait until midnight, listening for any noise...");
    s += row("ui_mn_andrew_watch", "You march Andrew upstairs and hand him over to the bailiff...");
    s += row("ui_mn_look_chalk", "Look at chalk marks");
    s += row("ui_mn_examine_chalk", "Examine chalk marks");
    s += row("ui_mn_search_sack", "Search sack");
    s += row("ui_mn_sack_header", "Hidden sack");
    s += row("ui_mn_play_fetch", "Play fetch");
    s += row("ui_mn_put_stick_away", "Put stick away");
    s += row("ui_mn_take_stick", "Take stick");
    s += row("ui_mn_pick_stick", "Pick up stick");
    s += row("ui_mn_stick_indoors", "You cannot throw a stick indoors.");
    s += row("ui_mn_stick_no_mutt", "Mutt is not with you right now.");
    s += row("ui_mn_stick_combat", "Not now - there is danger nearby!");
    s += row("ui_mn_minstrel_paid", "The minstrel strikes up a lively tune.");
    s += row("ui_mn_minstrel_need_coin", "You need 2 groschen to pay the minstrel.");
    s += row("ui_mn_minstrel_request", "Request a tune (2 groschen)");
    s += row("ui_mn_minstrel_request_broke", "Request a tune (need 2 groschen)");
    s += row("ui_mn_dance_declined", "They shake their head and decline the dance.");
    s += row("ui_mn_ap_mounted", "Dismount your horse to walk on autopilot.");
    s += row("ui_mn_ap_indoors", "Step outside before starting autopilot travel.");
    s += row("ui_mn_ap_private", "Cannot start autopilot travel in a private area.");
    s += row("ui_mn_ap_danger", "Autopilot stopped: danger nearby!");
    s += row("ui_mn_ap_blocked", "Autopilot stopped at restricted area.");
    s += row("ui_mn_ap_arrived", "Arrived at destination.");
    s += row("ui_mn_ap_stopped", "Autopilot stopped.");
    s += row("ui_mn_hold_hand", "Hold out hand");
    s += row("ui_mn_lower_hand", "Lower hand");
    s += row("ui_mn_ap_no_target", "No autopilot destination found.");
    s += row("ui_mn_ap_disabled", "Autopilot travel is disabled.");
    s += row("ui_mn_ap_not_found", "Could not find that destination.");
    s += row("ui_mn_return_grave_goods", "Return grave goods");
    s += row("ui_mn_leave_spot_item", "Set down offering");
    s += row("ui_mn_claim_butcher_meat", "Claim daily meat");
    s += row("ui_mn_butcher_meat_given", "Emmeram wraps up a cut of honest smoked beef and bacon for you.");
    s += row("ui_mn_kept_guard_alert", "Markvart shouts for the bailiff's men!");
    s += "</Table>\r\n";
    return s;
}

std::string emit_font_xml(const std::string& face) {
    if (face.empty()) throw std::runtime_error("a font definition needs a face");
    std::string s;
    s += "<fontshader>\r\n";
    // The width and height are the glyph cache the face is rasterised into, and 512 is
    // what shipped subtitles.xml gives AlexanderQuill. VeraMono is given 288x416 there,
    // so this is per-face rather than a constant, and too small a cache is how glyphs
    // come out clipped.
    s += "\t<font path=\"" + xml_escape(face) + "\" w=\"512\" h=\"512\"/>\r\n";
    s += "\t<effect name=\"default\">\r\n";
    s += "\t\t<pass>\r\n";
    s += "\t\t</pass>\r\n";
    s += "\t\t<pass>\r\n";
    s += "\t\t\t<color r=\"0\" g=\"0\" b=\"0\" a=\"1\"/>\r\n";
    s += "\t\t\t<pos x=\"1\" y=\"1\"/>\r\n";
    s += "\t\t</pass>\r\n";
    s += "\t</effect>\r\n";
    // Named in shipped default.xml and subtitles.xml both, and something else may ask for
    // it by name, so it is kept rather than dropped.
    s += "\t<effect name=\"simple\">\r\n";
    s += "\t\t<pass>\r\n";
    s += "\t\t</pass>\r\n";
    s += "\t</effect>\r\n";
    s += "</fontshader>\r\n";
    return s;
}

std::string typing_actionmaps_path(const std::string& modid) {
    return "Libs/Config/" + modid + "_typing.xml";
}

std::string emit_typing_actionmaps(const std::string& modid) {
    // The names the Lua enables and disables by. Prefixed with the modid because
    // CActionMapManager::LoadFromXML warns and skips a map whose name is already taken,
    // and a second mod trying the same trick should not silence this one.
    const std::string toggle = modid + "_typing_toggle";
    const std::string keys = modid + "_typing";
    const std::string ray = modid + "_ray_debug";
    const std::string stickAim = modid + "_stick_aim";
    const std::string danceMap = modid + "_dance";
    const std::string bflyHandMap = modid + "_bfly_hand";

    // The keys a line is made of.
    const auto letters = [](std::string& out) {
        // Backspace repeats while held, at the rate a text field would.
        out += "\t\t<action name=\"mtype_backspace\" onPress=\"1\" onHold=\"1\" "
               "holdTriggerDelay=\"0.4\" holdRepeatDelay=\"0.05\" keyboard=\"backspace\" />\n";
        out += "\t\t<action name=\"mtype_space\" onPress=\"1\" keyboard=\"space\" />\n";
        // Both edges, since shift is state rather than a keystroke.
        out += "\t\t<action name=\"mtype_lshift\" onPress=\"1\" onRelease=\"1\" keyboard=\"lshift\" />\n";
        out += "\t\t<action name=\"mtype_rshift\" onPress=\"1\" onRelease=\"1\" keyboard=\"rshift\" />\n";
        for (const char* name : {"comma", "period", "apostrophe", "minus", "slash", "semicolon"}) {
            out += "\t\t<action name=\"mtype_" + std::string(name) + "\" onPress=\"1\" keyboard=\"" +
                   name + "\" />\n";
        }
        for (char c = '0'; c <= '9'; ++c) {
            out += "\t\t<action name=\"mtype_" + std::string(1, c) + "\" onPress=\"1\" keyboard=\"" +
                   std::string(1, c) + "\" />\n";
        }
        for (char c = 'a'; c <= 'z'; ++c) {
            out += "\t\t<action name=\"mtype_" + std::string(1, c) + "\" onPress=\"1\" keyboard=\"" +
                   std::string(1, c) + "\" />\n";
        }
    };

    std::string s;
    s += "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n";
    s += "<!-- " + modid + ": a keyboard, as actionmaps. Generated by kcd2modgen.\n";
    s += "  The root tag and version attribute mirror Libs/Config/defaultProfile.xml, since\n";
    s += "  LoadFromXML refuses a root without \"version\" and reads <actionmap> children off\n";
    s += "  it. Priorities are names from that file's <priorities> block: \"cheats\" (13) is\n";
    s += "  what the game's own debug maps use so they survive every exclusive gameplay map,\n";
    s += "  and \"cheats_haste\" (14) is where its own exclusive haste map sits. F9 is the one\n";
    s += "  F-key no shipped map binds.\n";
    s += "  An exclusive map silences every map under it for every key (that is how the\n";
    s += "  game's own dialog map takes movement away), so when the keyboard is open from the\n";
    s += "  menu's say row the pad's A and B and the mouse button are bound here again under\n";
    s += "  the dialogue's own action names: A or the button sends the line as Enter does, B\n";
    s += "  clears it or brings the menu back as escape does. The names reach the mod's\n";
    s += "  OnAction only; the engine's dialogue does not listen to a map that is not its own.\n";
    s += "  The talk button (mtalk) sits in the toggle map beside F9, both edges, since the\n";
    s += "  line is spoken for as long as it is held: the right trigger on the pad\n";
    s += "  (xi_triggerr_btn, the digital edge of the trigger, the name the game's own\n";
    s += "  dialog_move_next binds; the dialogue's map itself binds only A and B), and V on\n";
    s += "  the keyboard. While the typing map is up it is silenced with everything else\n";
    s += "  under it, which is the typed slot taking keys only. -->\n";
    s += "<profile version=\"0\">\n";
    s += "\t<actionmap name=\"" + toggle + "\" priority=\"cheats\" exclusivity=\"0\">\n";
    s += "\t\t<action name=\"mtype_toggle\" onPress=\"1\" keyboard=\"f9\" />\n";
    s += "\t\t<action name=\"minspect\" onPress=\"1\" keyboard=\"lalt\" xboxpad=\"xi_shoulderl\" />\n";
    s += "\t\t<action name=\"mtalk\" onPress=\"1\" onRelease=\"1\" keyboard=\"v\" xboxpad=\"xi_triggerr_btn\" />\n";
    s += "\t</actionmap>\n";
    s += "\t<actionmap name=\"" + keys + "\" priority=\"cheats_haste\" exclusivity=\"1\">\n";
    s += "\t\t<action name=\"mtype_toggle\" onPress=\"1\" keyboard=\"f9\" />\n";
    s += "\t\t<action name=\"mtype_enter\" onPress=\"1\" keyboard=\"enter\" />\n";
    s += "\t\t<action name=\"mtype_escape\" onPress=\"1\" keyboard=\"escape\" />\n";
    s += "\t\t<action name=\"dialog_confirm\" onPress=\"1\" onRelease=\"1\" xboxpad=\"xi_a\" mouse=\"mouse1\" />\n";
    s += "\t\t<action name=\"dialog_cancel\" onPress=\"1\" onRelease=\"1\" xboxpad=\"xi_b\" />\n";
    letters(s);
    s += "\t</actionmap>\n";
    s += "\t<actionmap name=\"" + ray + "\" priority=\"cheats\" exclusivity=\"0\">\n";
    s += "\t\t<action name=\"mray_lb\" onPress=\"1\" onRelease=\"1\" xboxpad=\"xi_shoulderl\" pspad=\"pad_l1\" />\n";
    s += "\t\t<action name=\"mray_a\" onPress=\"1\" onRelease=\"1\" xboxpad=\"xi_a\" pspad=\"pad_cross\" />\n";
    s += "\t</actionmap>\n";
    s += "\t<actionmap name=\"" + stickAim + "\" priority=\"cheats\" exclusivity=\"0\">\n";
    s += "\t\t<action name=\"mstick_throw\" onPress=\"1\" onRelease=\"1\" mouse=\"mouse1\" xboxpad=\"xi_triggerr_btn\" pspad=\"pad_r2\" />\n";
    s += "\t\t<action name=\"mstick_cancel\" onPress=\"1\" mouse=\"mouse2\" xboxpad=\"xi_triggerl_btn\" pspad=\"pad_l2\" />\n";
    s += "\t\t<action name=\"mstick_exit\" onPress=\"1\" keyboard=\"x\" xboxpad=\"xi_b\" pspad=\"pad_circle\" />\n";
    s += "\t\t<action name=\"mstick_take\" onPress=\"1\" keyboard=\"e\" xboxpad=\"xi_a\" pspad=\"pad_cross\" />\n";
    s += "\t</actionmap>\n";
    s += "\t<actionmap name=\"" + danceMap + "\" priority=\"cheats\" exclusivity=\"0\">\n";
    s += "\t\t<action name=\"mdance_stop\" onHold=\"1\" holdTriggerDelay=\"0.4\" holdRepeatDelay=\"2.0\" keyboard=\"space\" xboxpad=\"xi_b\" pspad=\"pad_circle\" />\n";
    s += "\t\t<action name=\"mdance_stop_tap\" onPress=\"1\" keyboard=\"x\" />\n";
    s += "\t</actionmap>\n";
    s += "\t<actionmap name=\"" + bflyHandMap + "\" priority=\"cheats\" exclusivity=\"0\">\n";
    s += "\t\t<action name=\"mbfly_lower\" onPress=\"1\" keyboard=\"x\" xboxpad=\"xi_b\" pspad=\"pad_circle\" />\n";
    s += "\t</actionmap>\n";
    s += "</profile>\n";
    return s;
}

std::string apply_ui_prompts_to_xml(const std::string& xml,
                                    const std::string& modid,
                                    const std::map<std::string, std::string>& ui_prompts,
                                    std::map<std::string, std::string>& emitted_ui_loc) {
    if (ui_prompts.empty() || xml.find("<UiPrompt ") == std::string::npos) {
        return xml;
    }
    const std::string menu_prefix = modid + "_menu_";
    std::string out;
    out.reserve(xml.size());
    std::size_t cur = 0;
    while (true) {
        const std::size_t pos = xml.find("<UiPrompt ", cur);
        if (pos == std::string::npos) {
            out.append(xml, cur, xml.size() - cur);
            break;
        }
        out.append(xml, cur, pos - cur);
        const std::size_t end = xml.find("/>", pos);
        if (end == std::string::npos) {
            out.append(xml, pos, xml.size() - pos);
            break;
        }
        const std::size_t tag_len = (end + 2) - pos;
        const std::string_view tag(xml.data() + pos, tag_len);
        cur = end + 2;

        static constexpr std::string_view kAttr = "StringName=\"";
        const std::size_t ks = tag.find(kAttr);
        if (ks == std::string_view::npos) {
            out.append(tag);
            continue;
        }
        const std::size_t kstart = ks + kAttr.size();
        const std::size_t kend = tag.find('"', kstart);
        if (kend == std::string_view::npos) {
            out.append(tag);
            continue;
        }
        const std::string key(tag.substr(kstart, kend - kstart));
        const bool is_hold = key.size() >= 5 && key.compare(key.size() - 5, 5, "_hold") == 0;
        if (key.empty() || is_hold || key.rfind("ui_", 0) == 0 || key.rfind(menu_prefix, 0) == 0) {
            out.append(tag);
            continue;
        }
        const auto it = ui_prompts.find(key);
        if (it == ui_prompts.end() || it->second.empty()) {
            out.append(tag);
            continue;
        }
        const std::string ui_key = "ui_" + key;
        out += "<UiPrompt StringName=\"" + xml_escape(ui_key) + "\" Text=\"" +
               xml_escape(it->second) + "\" />";
        emitted_ui_loc[ui_key] = it->second;
    }
    return out;
}

std::string emit_manifest(const std::string& modid,
                          const std::string& name,
                          const std::string& description,
                          const std::string& version,
                          const std::string& author,
                          const std::string& kcd_version,
                          const std::string& created_on) {
    std::string s;
    s += "<?xml version=\"1.0\" encoding=\"utf-8\"?>\r\n";
    s += "<kcd_mod>\r\n";
    s += "\t<info>\r\n";
    s += "\t\t<name>" + xml_escape(name) + "</name>\r\n";
    s += "\t\t<modid>" + xml_escape(modid) + "</modid>\r\n";
    s += "\t\t<description>" + xml_escape(description) + "</description>\r\n";
    s += "\t\t<author>" + xml_escape(author) + "</author>\r\n";
    s += "\t\t<version>" + xml_escape(version) + "</version>\r\n";
    s += "\t\t<created_on>" + xml_escape(created_on) + "</created_on>\r\n";
    s += "\t\t<modifies_level>false</modifies_level>\r\n";
    s += "\t</info>\r\n";
    s += "\t<supports>\r\n";
    s += "\t\t<kcd_version>" + xml_escape(kcd_version) + "</kcd_version>\r\n";
    s += "\t</supports>\r\n";
    s += "</kcd_mod>\r\n";
    return s;
}


}  // namespace kcd2
