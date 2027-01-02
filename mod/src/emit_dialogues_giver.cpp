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

namespace detail {

std::string giver_var(const std::string& modid, const std::string& quest_id, const char* tag) {
    return modid + "_" + quest_id + "_g_" + tag;
}

}  // namespace detail

namespace {

std::string giver_default_opener(const Quest& quest) {
    return !quest.giver_opener.empty() ? quest.giver_opener : "Is there anything I can help you with?";
}

std::string giver_default_offer(const Quest& quest) {
    if (!quest.giver_offer.empty()) return quest.giver_offer;
    if (!quest.description.empty()) return quest.description;
    return "I could use a hand, if you have a moment.";
}

std::string giver_default_accept(const Quest& quest) {
    return !quest.giver_accept.empty() ? quest.giver_accept : "I'll help you.";
}

std::string giver_default_agreed(const Quest& quest) {
    if (!quest.giver_agreed.empty()) return quest.giver_agreed;
    if (!quest.giver_offer_2.empty()) return quest.giver_offer_2;
    return "Thank you. Come back when it's done.";
}

std::string giver_default_decline(const Quest& quest) {
    // On an unyielding helper quest (In the Stocks), decline_row is the post-rebuff chest
    // refusal ("That sounds like thieving..."), never the initial quest offer's decline.
    if (quest.has_helper()) return "I'll think about it.";
    return !quest.giver_decline_row.empty() ? quest.giver_decline_row : "I'll think about it.";
}

std::string giver_default_greet_rebuffed_ask(const Quest& quest) {
    return !quest.giver_greet_rebuffed_ask.empty() ? quest.giver_greet_rebuffed_ask
                                                   : "Well? You have been to him. What did he say?";
}

std::string giver_default_rebuffed_row(const Quest& quest) {
    return !quest.giver_rebuffed_row.empty() ? quest.giver_rebuffed_row
                                             : "He would not hear a word of it. He showed me the door.";
}

std::string giver_default_named_row(const Quest& quest) {
    if (!quest.giver_named_row.empty()) return quest.giver_named_row;
    const std::string& she = !quest.helper_name.empty() ? quest.helper_name : std::string("her");
    return "The chest, then. I'll find this " + she + ".";
}

std::string giver_default_decline_chest(const Quest& quest) {
    return !quest.giver_decline_row.empty()
               ? quest.giver_decline_row
               : "That sounds like thieving to me. I'll not break into a man's chest.";
}

std::string giver_default_turnin_prompt(const Quest& quest) {
    if (!quest.giver_report.empty()) return quest.giver_report;
    if (!quest.giver_tell.empty()) return quest.giver_tell;
    if (quest.is_retrieve() || quest.is_find() || quest.is_buy()) return "I have what you asked for.";
    return "It's done.";
}

std::string giver_default_thanks(const Quest& quest) {
    if (!quest.giver_thanks.empty()) return quest.giver_thanks;
    return "Thank you. Here is what I promised.";
}

std::string giver_default_give_up_reply(const Quest& quest) {
    if (!quest.giver_give_up_reply.empty()) return quest.giver_give_up_reply;
    return "So be it. I'll manage on my own.";
}

}  // namespace

std::string emit_giver_dialogue(const std::string& modid,
                                const Quest& quest,
                                double beat_seconds,
                                const std::vector<QuestBeat>& all_beats,
                                const std::string& auto_next_offer,
                                const Quest* next_quest) {
    if (beat_seconds <= 0) throw std::runtime_error("a beat needs a length in seconds");
    const std::string node = giver_node(quest.id);
    const std::string role = xml_escape(giver_role(quest.id));
    const std::string talk_var = talking_variable(modid);
    const std::string face_var = face_variable(modid);
    const std::string quest_var = quest_variable(modid);
    const std::string app_var = app_alive_variable(modid);
    const std::string hold_key = modid + "_hold";

    const std::string v_offer = giver_var(modid, quest.id, "offer");
    const std::string v_open = giver_var(modid, quest.id, "open");
    const std::string v_turnin = giver_var(modid, quest.id, "turnin");
    const std::string v_dead = giver_var(modid, quest.id, "dead");
    const std::string v_broker = giver_var(modid, quest.id, "broker");
    const std::string v_ft = giver_var(modid, quest.id, "ft");
    const std::string v_paper = giver_var(modid, quest.id, "paper");
    const std::string v_rebuff = giver_var(modid, quest.id, "rebuff");
    const std::string v_keepsake = giver_var(modid, quest.id, "keepsake");
    const std::string v_secret = giver_var(modid, quest.id, "secret");
    const std::string v_unresolved = giver_var(modid, quest.id, "unresolved");
    const bool has_dict = quest.has_dictation();
    const bool has_keepsake_turnin = quest.has_keepsake() && !quest.giver_thanks_keepsake.empty();
    const bool has_secret_turnin = !quest.giver_tell_secret.empty();
    const bool has_unresolved_turnin = !quest.giver_report_unresolved.empty() && !quest.giver_unresolved_reply.empty();

    const std::vector<std::string> cmds = quest_commands(quest);
    const auto has_port = [&](const std::string& p) {
        return std::find(cmds.begin(), cmds.end(), p) != cmds.end();
    };
    const auto port_or_complete = [&](const std::string& preferred) -> std::string {
        return has_port(preferred) ? preferred : "complete";
    };

    auto key = [&](const std::string& field) {
        return xml_escape(quest_key(modid, quest.id, "gv_" + field));
    };
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    auto line = [&](int depth, const std::string& who, const std::string& field, const std::string& words) {
        return talk_response(depth, who, key(field), words);
    };

    const bool has_opinion = !quest.giver_opinion_ask.empty() && !quest.giver_opinion_rows[0].empty();
    const bool has_chained_next = next_quest != nullptr && auto_next_offer.empty() && !has_opinion;
    const bool has_chained_plain = has_chained_next && !(has_dict && next_quest->after_how == "cursed");
    const bool has_chained_cursed = has_chained_next && has_dict && next_quest->after_how == "cursed";
    const bool has_accept_ft = !has_dict && quest.has_fast_travel() && !quest.fast_travel_row.empty() &&
                               !quest.fast_travel_reply.empty() && !quest.fast_travel_later_row.empty() &&
                               !quest.fast_travel_later_reply.empty();
    const bool has_next_accept_ft = has_chained_next && next_quest->has_fast_travel() &&
                                    !next_quest->fast_travel_row.empty() && !next_quest->fast_travel_reply.empty() &&
                                    !next_quest->fast_travel_later_row.empty() &&
                                    !next_quest->fast_travel_later_reply.empty();
    auto next_key = [&](const std::string& field) {
        return xml_escape(quest_key(modid, next_quest->id, "gv_" + field));
    };
    auto next_line = [&](int depth, const std::string& who, const std::string& field, const std::string& words) {
        return talk_response(depth, who, next_key(field), words);
    };

    const std::string opener = giver_default_opener(quest);
    const std::string offer = giver_default_offer(quest);
    const std::string accept = giver_default_accept(quest);
    const std::string agreed = giver_default_agreed(quest);
    const std::string decline = giver_default_decline(quest);
    const std::string turnin_prompt = giver_default_turnin_prompt(quest);
    const std::string thanks = giver_default_thanks(quest);
    const std::string give_up_reply = giver_default_give_up_reply(quest);

    const std::string not_talking = "gvar('" + xml_escape(talk_var) + "')!=1";

    std::string s = skald_header(modid);
    s += t(2) + "<FaderDialog Name=\"" + xml_escape(node) + "\">\r\n";
    s += t(3) + "<Ports>\r\n";
    for (const std::string& cmd : cmds) {
        s += t(4) + "<Port Name=\"" + xml_escape(cmd) + "\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    }
    if (has_chained_next) {
        s += t(4) + "<Port Name=\"next_accept\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    }
    s += t(3) + "</Ports>\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (giver)") + "\" />\r\n";
    const bool has_helper_rebuff = quest.has_helper() && !quest.giver_greet_rebuffed.empty();
    const bool has_expose_rebuff = quest.has_expose() && !quest.giver_greet_rebuffed.empty();
    const bool has_greet_handed = !quest.giver_greet_handed.empty();
    const bool has_greet = !quest.giver_greet_offer.empty() || !quest.giver_greet_owed.empty() ||
                           has_greet_handed || has_helper_rebuff || has_expose_rebuff;
    s += t(3) + kMenuDialogue;
    if (has_greet) {
        s += t(4) + "<Decision Name=\"dec1\" Autoselect=\"true\">\r\n";
        s += t(5) + "<Sequences>\r\n";
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_offer) + "')==1 AND " +
             not_talking + "\" EndType=\"GoTo\" GoToDecision=\"menu_dec\" Name=\"greet_offer\">\r\n";
        s += t(7) + "<Elements>\r\n";
        if (!quest.giver_greet_offer.empty()) {
            s += line(8, role, "greet_offer", quest.giver_greet_offer);
        } else {
            s += t(8) + "<Response Role=\"" + role + "\" />\r\n";
        }
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
        if (has_helper_rebuff) {
            s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
                 xml_escape(v_rebuff) + "')==1 AND " + not_talking +
                 "\" EndType=\"GoTo\" GoToDecision=\"menu_dec\" Name=\"greet_rebuffed_ask\">\r\n";
            s += t(7) + "<Elements>\r\n";
            s += line(8, role, "greet_rebuffed_ask", giver_default_greet_rebuffed_ask(quest));
            s += t(7) + "</Elements>\r\n";
            s += t(6) + "</Sequence>\r\n";
        } else if (has_expose_rebuff) {
            s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
                 xml_escape(v_rebuff) + "')==1 AND " + not_talking +
                 "\" EndType=\"GoTo\" GoToDecision=\"menu_dec\" Name=\"greet_rebuffed\">\r\n";
            s += t(7) + "<Elements>\r\n";
            s += line(8, role, "greet_rebuffed", quest.giver_greet_rebuffed);
            s += t(7) + "</Elements>\r\n";
            s += t(6) + "</Sequence>\r\n";
        }
        if (has_greet_handed) {
            s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
                 xml_escape(v_turnin) + "')>=1 AND " + not_talking +
                 "\" EndType=\"GoTo\" GoToDecision=\"menu_dec\" Name=\"greet_handed\">\r\n";
            s += t(7) + "<Elements>\r\n";
            s += line(8, role, "greet_handed", quest.giver_greet_handed);
            s += t(7) + "</Elements>\r\n";
            s += t(6) + "</Sequence>\r\n";
        }
        const std::string owed_rebuff_guard =
            std::string((has_helper_rebuff || has_expose_rebuff) ? " AND gvar('" + xml_escape(v_rebuff) + "')!=1" : "") +
            std::string(has_greet_handed ? " AND gvar('" + xml_escape(v_turnin) + "')==0" : "");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1" + owed_rebuff_guard +
             " AND " + not_talking + "\" EndType=\"GoTo\" GoToDecision=\"menu_dec\" Name=\"greet_owed\">\r\n";
        s += t(7) + "<Elements>\r\n";
        if (!quest.giver_greet_owed.empty()) {
            s += line(8, role, "greet_owed", quest.giver_greet_owed);
        } else {
            s += t(8) + "<Response Role=\"" + role + "\" />\r\n";
        }
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
        s += t(6) + "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"menu_dec__c\">\r\n";
        s += t(7) + "<Decision Name=\"menu_dec\" Priority=\"General\">\r\n";
        s += t(8) + "<Sequences>\r\n";
    } else {
        s += t(4) + "<Decision Name=\"dec1\" Priority=\"General\">\r\n";
        s += t(5) + "<Sequences>\r\n";
    }

    // 1. Offer branch (g_offer == 1)
    s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_offer) + "')==1 AND " +
         not_talking + "\" EndType=\"Decision\" Name=\"offer\">\r\n";
    s += t(7) + "<UiPrompt StringName=\"" + key("opener") + "\" Text=\"" + xml_escape(opener) + "\" />\r\n";
    s += t(7) + "<Elements>\r\n";
    s += line(8, "HENRY", "opener", opener);
    s += line(8, role, "offer", offer);
    s += t(7) + "</Elements>\r\n";
    s += t(7) + "<Decision Name=\"offer_dec\">\r\n";
    s += t(8) + "<Sequences>\r\n";
    if (!quest.giver_more.empty() && !quest.giver_more_reply.empty()) {
        s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"offer_dec\" Name=\"more\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + key("more") + "\" Text=\"" + xml_escape(quest.giver_more) + "\" />\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "more", quest.giver_more);
        s += line(11, role, "more_reply", quest.giver_more_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
    }
    if (!quest.giver_more_2.empty() && !quest.giver_more_2_reply.empty()) {
        s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"offer_dec\" Name=\"more_2\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + key("more_2") + "\" Text=\"" + xml_escape(quest.giver_more_2) + "\" />\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "more_2", quest.giver_more_2);
        s += line(11, role, "more_2_reply", quest.giver_more_2_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
    }
    if (!quest.giver_more_3.empty() && !quest.giver_more_3_reply.empty()) {
        s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"offer_dec\" Name=\"more_3\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + key("more_3") + "\" Text=\"" + xml_escape(quest.giver_more_3) + "\" />\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "more_3", quest.giver_more_3);
        s += line(11, role, "more_3_reply", quest.giver_more_3_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
    }
    if (!quest.giver_refuse_lie.empty() && !quest.giver_refuse_lie_reply.empty()) {
        s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"offer_dec\" Name=\"refuse_lie\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + key("refuse_lie") + "\" Text=\"" + xml_escape(quest.giver_refuse_lie) + "\" />\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "refuse_lie", quest.giver_refuse_lie);
        s += line(11, role, "refuse_lie_reply", quest.giver_refuse_lie_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
    }
    if (has_dict) {
        s += t(9) + "<Sequence EndType=\"GoTo\" GoToDecision=\"dictate_1_dec\" Name=\"accept\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'accept', true)\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + key("accept") + "\" Text=\"" + xml_escape(accept) + "\" />\r\n";
        s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"accept\" />\r\n" + t(10) + "</Triggers>\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "accept", accept);
        if (!quest.dictate_begin.empty()) s += line(11, role, "dictate_begin", quest.dictate_begin);
        s += line(11, role, "dictate_1", quest.dictate[0]);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
    } else {
        const std::string charity_accept = quest.has_dice_debtor()
                                               ? ("; Moonshine.CharityAccept('" + quest.id + "')")
                                               : std::string();
        s += t(9) + "<Sequence EndType=\"" + std::string(has_accept_ft ? "GoTo\" GoToDecision=\"accept_ft_dec" : "EndDialogue") +
             "\" Name=\"accept\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'accept', true)" + charity_accept + "\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + key("accept") + "\" Text=\"" + xml_escape(accept) + "\" />\r\n";
        s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"accept\" />\r\n" + t(10) + "</Triggers>\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "accept", accept);
        s += line(11, role, "agreed", agreed);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
    }
    if (!quest.giver_accept_warn.empty() && !quest.giver_accept_warn_reply.empty()) {
        s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"accept_warn\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'accept', true); Moonshine.QuestCommand('" + quest.id + "', 'warn', true)\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + key("accept_warn") + "\" Text=\"" + xml_escape(quest.giver_accept_warn) + "\" />\r\n";
        s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"accept\" />\r\n" + t(10) + "</Triggers>\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "accept_warn", quest.giver_accept_warn);
        s += line(11, role, "accept_warn_reply", quest.giver_accept_warn_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
    }
    if (!quest.offer_threat.empty() && !quest.offer_threat_reply.empty()) {
        const std::string tp = port_or_complete("complete_threatened");
        s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"offer_threat\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'accept', true); Moonshine.QuestCommand('" + quest.id + "', 'threaten', true)\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + key("offer_threat") + "\" Text=\"" + xml_escape(quest.offer_threat) + "\" />\r\n";
        s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"" + xml_escape(tp) + "\" />\r\n" + t(10) + "</Triggers>\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "offer_threat", quest.offer_threat);
        s += line(11, role, "offer_threat_reply", quest.offer_threat_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
    }
    if (!quest.giver_offer_no.empty() && !quest.giver_offer_no_reply.empty()) {
        s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"offer_no\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'accept', true); Moonshine.QuestCommand('" + quest.id + "', 'abandon', true)\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + key("offer_no") + "\" Text=\"" + xml_escape(quest.giver_offer_no) + "\" />\r\n";
        if (has_port("abandon")) {
            s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"abandon\" />\r\n" + t(10) + "</Triggers>\r\n";
        }
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "offer_no", quest.giver_offer_no);
        s += line(11, role, "offer_no_reply", quest.giver_offer_no_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
    }
    s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"decline\">\r\n";
    s += t(10) + "<UiPrompt StringName=\"" + key("decline") + "\" Text=\"" + xml_escape(decline) + "\" />\r\n";
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "decline", decline);
    if (!quest.has_helper() && !quest.giver_decline_reply.empty()) {
        s += line(11, role, "decline_reply", quest.giver_decline_reply);
    }
    s += t(10) + "</Elements>\r\n";
    s += t(9) + "</Sequence>\r\n";
    s += t(8) + "</Sequences>\r\n";
    s += t(7) + "</Decision>\r\n";
    s += t(6) + "</Sequence>\r\n";

    // 2. Turn-in branches (TOP of menu_dec when g_turnin >= 1: truth option always comes first!)
    // When a same-giver follow-up quest chains immediately off this turn-in (e.g. In the Stocks ->
    // Back on the Altar), `turnin` uses EndType="GoTo" GoToDecision="next_offer_dec" (a sibling
    // unreachable decision) rather than a nested Decision so its ExitScript (QuestCommand complete,
    // which takes back the item) finishes BEFORE next_accept runs GiveLetter for the follow-up.
    const bool plain_told = !quest.giver_told.empty() && !quest.giver_told_reply.empty();
    const bool plain_give = !plain_told && !quest.giver_give.empty();
    const std::string keepsake_guard =
        has_keepsake_turnin ? " AND gvar('" + xml_escape(v_keepsake) + "')!=1" : "";
    if (quest.has_dice_debtor()) {
        // Charity Begins at Home 3-way turn-in:
        // 1) Hand over what was recovered (30 from Vincent, or 30 + Yara's 30 direct, or 80 + Yara's 30 direct)
        // 2) Secretly top up from Henry's own purse to give her the full 120 groschen
        // 3) Lie and pocket everything ("there was nothing left")
        const std::string v_ydir = xml_escape(quest_flag_variable(modid, quest.id, "yara_direct"));
        const std::string v_ywon = xml_escape(quest_flag_variable(modid, quest.id, "yara_won"));
        const std::string t_partial_yara = !quest.giver_turnin_partial_yara.empty()
                                               ? quest.giver_turnin_partial_yara
                                               : std::string("Father Vincent only had thirty groschen left, and Dicer Yara promised to bring you thirty more himself.");
        const std::string t_partial_yara_reply = !quest.giver_turnin_partial_yara_reply.empty()
                                                     ? quest.giver_turnin_partial_yara_reply
                                                     : std::string("Sixty groschen out of a hundred and twenty... Well, it will keep the wolf from my door this winter. God bless you, lad.");
        const std::string t_won = !quest.giver_turnin_won.empty()
                                      ? quest.giver_turnin_won
                                      : std::string("I got thirty groschen from Father Vincent, and I won another fifty back from Dicer Yara at dice. Yara's bringing you thirty more himself.");
        const std::string t_won_reply = !quest.giver_turnin_won_reply.empty()
                                            ? quest.giver_turnin_won_reply
                                            : std::string("Saints above, a hundred and ten groschen! I never dared hope to see the half of it again. Bless you, lad.");
        const std::string t_topup = !quest.giver_turnin_topup.empty()
                                        ? quest.giver_turnin_topup
                                        : std::string("Here is your full hundred and twenty groschen, Constance. Every last coin.");
        const std::string t_topup_reply = !quest.giver_turnin_topup_reply.empty()
                                              ? quest.giver_turnin_topup_reply
                                              : std::string("Every single groschen... All hundred and twenty! May the Virgin watch over you, lad, you've saved an old woman's life.");
        const std::string t_topup_yara_reply = !quest.giver_turnin_topup_yara_reply.empty()
                                                   ? quest.giver_turnin_topup_yara_reply
                                                   : std::string("Ninety groschen, and thirty from Yara makes all hundred and twenty! Bless your kind heart, lad.");
        const std::string t_lie = !quest.giver_turnin_lie.empty()
                                      ? quest.giver_turnin_lie
                                      : std::string("I'm sorry, Constance. The purse was empty. Father Vincent gambled every last groschen away.");
        const std::string t_lie_reply = !quest.giver_turnin_lie_reply.empty()
                                            ? quest.giver_turnin_lie_reply
                                            : std::string("Empty? All my years of scrubbing, gone to the dice... God forgive him, for I never will.");
        const std::string t_spread_ask = !quest.giver_spread_ask.empty()
                                             ? quest.giver_spread_ask
                                             : std::string("Take this little brass cross, lad. My Tomash wore it at Nicopolis when a Turkish arrow struck him square in the chest and turned aside. It's worth barely five groschen, not a relic, just all I have left to thank you with. Tell me one thing though: are you going to let the parish know what Father Vincent did with their Mass silver?");
        const std::string t_spread_yes = !quest.giver_spread_yes.empty()
                                             ? quest.giver_spread_yes
                                             : std::string("Aye. Folks ought to know what kind of priest is taking their coin for the dead.");
        const std::string t_spread_yes_reply = !quest.giver_spread_yes_reply.empty()
                                                   ? quest.giver_spread_yes_reply
                                                   : std::string("Good. Let him face the widows himself, for once. God keep you, lad.");
        const std::string t_spread_no = !quest.giver_spread_no.empty()
                                            ? quest.giver_spread_no
                                            : std::string("No. I gave him my word I'd hold my tongue once he paid up. Better let it lie.");
        const std::string t_spread_no_reply = !quest.giver_spread_no_reply.empty()
                                                  ? quest.giver_spread_no_reply
                                                  : std::string("A man who keeps his word, even to a scoundrel. May that little cross watch over you, lad.");
        auto emit_spread_dec = [&](const std::string& dec_name, const std::string& mode) {
            std::string d;
            d += t(7) + "<Decision Name=\"" + dec_name + "\" Priority=\"General\">\r\n";
            d += t(8) + "<Sequences>\r\n";
            d += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"" + dec_name + "_yes\" ExitScript=\"Moonshine.CharityTurnIn('" +
                 quest.id + "', '" + mode + "', true)\">\r\n";
            d += t(10) + "<UiPrompt StringName=\"" + key("spread_yes") + "\" Text=\"" + xml_escape(t_spread_yes) + "\" />\r\n";
            d += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"complete\" />\r\n" + t(10) + "</Triggers>\r\n";
            d += t(10) + "<Elements>\r\n";
            d += line(11, "HENRY", "spread_yes", t_spread_yes);
            d += line(11, role, "spread_yes_reply", t_spread_yes_reply);
            d += t(10) + "</Elements>\r\n";
            d += t(9) + "</Sequence>\r\n";
            d += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"" + dec_name + "_no\" ExitScript=\"Moonshine.CharityTurnIn('" +
                 quest.id + "', '" + mode + "', false)\">\r\n";
            d += t(10) + "<UiPrompt StringName=\"" + key("spread_no") + "\" Text=\"" + xml_escape(t_spread_no) + "\" />\r\n";
            d += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"complete\" />\r\n" + t(10) + "</Triggers>\r\n";
            d += t(10) + "<Elements>\r\n";
            d += line(11, "HENRY", "spread_no", t_spread_no);
            d += line(11, role, "spread_no_reply", t_spread_no_reply);
            d += t(10) + "</Elements>\r\n";
            d += t(9) + "</Sequence>\r\n";
            d += t(8) + "</Sequences>\r\n";
            d += t(7) + "</Decision>\r\n";
            return d;
        };
        // 1a. Recovered 30 groschen (no Yara direct)
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==1 AND gvar('" + v_ydir + "')!=1 AND gvar('" + v_ywon + "')!=1 AND " +
             not_talking + "\" EndType=\"Decision\" Name=\"turnin\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("turnin") + "\" Text=\"" + xml_escape(turnin_prompt) + "\" />\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "turnin", turnin_prompt);
        s += line(8, role, "thanks", thanks);
        s += line(8, role, "spread_ask", t_spread_ask);
        s += t(7) + "</Elements>\r\n";
        s += emit_spread_dec("spread_partial_dec", "partial");
        s += t(6) + "</Sequence>\r\n";
        // 1b. Recovered 30 groschen + Yara promised 30 direct (did not win dice)
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==1 AND gvar('" + v_ydir + "')==1 AND gvar('" + v_ywon + "')!=1 AND " +
             not_talking + "\" EndType=\"Decision\" Name=\"turnin_partial_yara\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("turnin_partial_yara") + "\" Text=\"" + xml_escape(t_partial_yara) + "\" />\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "turnin_partial_yara", t_partial_yara);
        s += line(8, role, "turnin_partial_yara_reply", t_partial_yara_reply);
        s += line(8, role, "spread_ask", t_spread_ask);
        s += t(7) + "</Elements>\r\n";
        s += emit_spread_dec("spread_py_dec", "partial_yara");
        s += t(6) + "</Sequence>\r\n";
        // 1c. Recovered 80 groschen (Vincent 30 + won Yara 50) + Yara direct 30
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==1 AND gvar('" + v_ywon + "')==1 AND " +
             not_talking + "\" EndType=\"Decision\" Name=\"turnin_won\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("turnin_won") + "\" Text=\"" + xml_escape(t_won) + "\" />\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "turnin_won", t_won);
        s += line(8, role, "turnin_won_reply", t_won_reply);
        s += line(8, role, "spread_ask", t_spread_ask);
        s += t(7) + "</Elements>\r\n";
        s += emit_spread_dec("spread_won_dec", "won");
        s += t(6) + "</Sequence>\r\n";
        // 2a. Secretly top up to full 120 groschen (no Yara direct -> Henry hands 120)
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==1 AND gvar('" + v_ydir + "')!=1 AND GetActorMoney()[0] &gt;= 120 AND " +
             not_talking + "\" EndType=\"Decision\" Name=\"turnin_topup\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("ui_turnin_topup") + "\" Text=\"Give her all 120 groschen (make up the rest yourself)\" />\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "turnin_topup", t_topup);
        s += line(8, role, "turnin_topup_reply", t_topup_reply);
        s += line(8, role, "spread_ask", t_spread_ask);
        s += t(7) + "</Elements>\r\n";
        s += emit_spread_dec("spread_topup_dec", "topup");
        s += t(6) + "</Sequence>\r\n";
        // 2b. Secretly top up to full 120 groschen (with Yara direct 30 -> Henry hands 90)
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==1 AND gvar('" + v_ydir + "')==1 AND GetActorMoney()[0] &gt;= 90 AND " +
             not_talking + "\" EndType=\"Decision\" Name=\"turnin_topup_yara\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("ui_turnin_topup") + "\" Text=\"Give her all 120 groschen (make up the rest yourself)\" />\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "turnin_topup", t_topup);
        s += line(8, role, "turnin_topup_yara_reply", t_topup_yara_reply);
        s += line(8, role, "spread_ask", t_spread_ask);
        s += t(7) + "</Elements>\r\n";
        s += emit_spread_dec("spread_topupy_dec", "topup_yara");
        s += t(6) + "</Sequence>\r\n";
        // 3. Lie and keep all recovered coin
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==1 AND " +
             not_talking + "\" EndType=\"EndDialogue\" Name=\"turnin_lie\" ExitScript=\"Moonshine.CharityTurnIn('" +
             quest.id + "', 'lie', false)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("ui_turnin_lie") + "\" Text=\"The purse was empty. (Lie)\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"complete\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "turnin_lie", t_lie);
        s += line(8, role, "turnin_lie_reply", t_lie_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    } else {
    s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
         xml_escape(v_turnin) + "')==1" + keepsake_guard + " AND " + not_talking + "\" EndType=\"" +
         std::string(has_opinion ? "Decision" : (has_chained_plain ? "GoTo" : "EndDialogue")) + "\"" +
         (has_chained_plain ? " GoToDecision=\"next_offer_dec\"" : "") + " Name=\"turnin\"" +
         (has_opinion ? "" : " ExitScript=\"Moonshine.QuestCommand('" + quest.id + "', 'complete', true)\"") + ">\r\n";
    if (plain_told) {
        s += t(7) + "<UiPrompt StringName=\"" + key("told") + "\" Text=\"" + xml_escape(quest.giver_told) + "\" />\r\n";
    } else if (plain_give) {
        s += t(7) + "<UiPrompt StringName=\"" + key("give") + "\" Text=\"" + xml_escape(quest.giver_give) + "\" />\r\n";
    } else {
        s += t(7) + "<UiPrompt StringName=\"" + key("turnin") + "\" Text=\"" + xml_escape(turnin_prompt) + "\" />\r\n";
    }
    if (!has_opinion) {
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"complete\" />\r\n" + t(7) + "</Triggers>\r\n";
    }
    s += t(7) + "<Elements>\r\n";
    if (plain_told) {
        s += line(8, "HENRY", "told", quest.giver_told);
        s += line(8, role, "told_reply", quest.giver_told_reply);
    } else {
        if (plain_give) {
            s += line(8, "HENRY", "give", quest.giver_give);
        } else {
            s += line(8, "HENRY", "turnin", turnin_prompt);
        }
        if (has_chained_plain && !quest.giver_thanks_onward.empty()) {
            s += line(8, role, "thanks_onward", quest.giver_thanks_onward);
        } else {
            s += line(8, role, "thanks", thanks);
        }
    }
    if (has_chained_plain) {
        s += next_line(8, role, "offer", giver_default_offer(*next_quest));
    } else if (!auto_next_offer.empty()) {
        s += line(8, role, "auto_next_offer", auto_next_offer);
    }
    if (has_opinion) {
        s += line(8, role, "opinion_ask", quest.giver_opinion_ask);
    }
    s += t(7) + "</Elements>\r\n";
    if (has_opinion) {
        s += t(7) + "<Decision Name=\"opinion_dec\">\r\n";
        s += t(8) + "<Sequences>\r\n";
        for (int oi = 0; oi < 3; ++oi) {
            if (quest.giver_opinion_rows[oi].empty()) continue;
            const std::string otag = "opinion_" + std::to_string(oi + 1);
            s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"" + otag +
                 "\" ExitScript=\"Moonshine.QuestCommand('" + quest.id + "', 'complete', true)\">\r\n";
            s += t(10) + "<UiPrompt StringName=\"" + key(otag) + "\" Text=\"" +
                 xml_escape(quest.giver_opinion_rows[oi]) + "\" />\r\n";
            s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"complete\" />\r\n" + t(10) + "</Triggers>\r\n";
            s += t(10) + "<Elements>\r\n";
            s += line(11, "HENRY", otag, quest.giver_opinion_rows[oi]);
            if (!quest.giver_opinion_replies[oi].empty()) {
                s += line(11, role, otag + "_reply", quest.giver_opinion_replies[oi]);
            }
            s += t(10) + "</Elements>\r\n";
            s += t(9) + "</Sequence>\r\n";
        }
        s += t(8) + "</Sequences>\r\n";
        s += t(7) + "</Decision>\r\n";
    }
    s += t(6) + "</Sequence>\r\n";
    }
    if (has_keepsake_turnin) {
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==1 AND gvar('" + xml_escape(v_keepsake) + "')==1 AND " +
             not_talking + "\" EndType=\"" +
             std::string(has_chained_plain ? "GoTo" : "EndDialogue") + "\"" +
             (has_chained_plain ? " GoToDecision=\"next_offer_dec\"" : "") +
             " Name=\"turnin_keepsake\" ExitScript=\"Moonshine.QuestCommand('" + quest.id + "', 'complete', true)\">\r\n";
        if (plain_told) {
            s += t(7) + "<UiPrompt StringName=\"" + key("told") + "\" Text=\"" + xml_escape(quest.giver_told) + "\" />\r\n";
        } else if (plain_give) {
            s += t(7) + "<UiPrompt StringName=\"" + key("give") + "\" Text=\"" + xml_escape(quest.giver_give) + "\" />\r\n";
        } else {
            s += t(7) + "<UiPrompt StringName=\"" + key("turnin") + "\" Text=\"" + xml_escape(turnin_prompt) + "\" />\r\n";
        }
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"complete\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        if (plain_give) {
            s += line(8, "HENRY", "give", quest.giver_give);
        } else if (plain_told) {
            s += line(8, "HENRY", "told", quest.giver_told);
        } else {
            s += line(8, "HENRY", "turnin", turnin_prompt);
        }
        s += line(8, role, "thanks_keepsake", quest.giver_thanks_keepsake);
        if (has_chained_plain) {
            s += next_line(8, role, "offer", giver_default_offer(*next_quest));
        } else if (!auto_next_offer.empty()) {
            s += line(8, role, "auto_next_offer", auto_next_offer);
        }
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (has_secret_turnin) {
        const std::string sp = port_or_complete("complete_secret");
        const std::string s_reply = !quest.giver_thanks_secret.empty() ? quest.giver_thanks_secret : thanks;
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')>=1 AND gvar('" + xml_escape(v_secret) + "')==1 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"report_secret\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'secret', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("tell_secret") + "\" Text=\"" +
             xml_escape(quest.giver_tell_secret) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(sp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "tell_secret", quest.giver_tell_secret);
        s += line(8, role, "thanks_secret", s_reply);
        if (!auto_next_offer.empty()) {
            s += line(8, role, "auto_next_offer", auto_next_offer);
        }
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (quest.is_beat() && !quest.giver_fought.empty() && !quest.giver_fought_reply.empty()) {
        const std::string fp = port_or_complete("complete_fought");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==9 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"turnin_fought\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'complete', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("fought") + "\" Text=\"" +
             xml_escape(quest.giver_fought) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(fp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "fought", quest.giver_fought);
        s += line(8, role, "fought_reply", quest.giver_fought_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (quest.has_fall() && !quest.giver_fallen.empty() && !quest.giver_fallen_reply.empty()) {
        const std::string flp = port_or_complete("complete_fallen");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==10 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"turnin_fallen\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'complete', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("fallen") + "\" Text=\"" +
             xml_escape(quest.giver_fallen) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(flp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "fallen", quest.giver_fallen);
        s += line(8, role, "fallen_reply", quest.giver_fallen_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (quest.has_alt()) {
        const std::string alp = port_or_complete("complete_alt");
        const std::string a_prompt = !quest.giver_told_alt.empty() ? quest.giver_told_alt : turnin_prompt;
        const std::string a_reply = !quest.giver_told_alt_reply.empty() ? quest.giver_told_alt_reply : thanks;
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==11 AND " + not_talking + "\" EndType=\"" +
             std::string(has_chained_plain ? "GoTo" : "EndDialogue") + "\"" +
             (has_chained_plain ? " GoToDecision=\"next_offer_dec\"" : "") +
             " Name=\"turnin_alt\" ExitScript=\"Moonshine.QuestCommand('" + quest.id + "', 'complete', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("told_alt") + "\" Text=\"" + xml_escape(a_prompt) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(alp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "told_alt", a_prompt);
        s += line(8, role, "told_alt_reply", a_reply);
        if (has_chained_plain) {
            s += next_line(8, role, "offer", giver_default_offer(*next_quest));
        }
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (!quest.giver_tell_angry.empty() && !quest.giver_thanks_angry.empty()) {
        const std::string ap = port_or_complete("complete_quiet");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==2 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"turnin_angry\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'quiet', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("tell_angry") + "\" Text=\"" + xml_escape(quest.giver_tell_angry) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(ap) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "tell_angry", quest.giver_tell_angry);
        s += line(8, role, "thanks_angry", quest.giver_thanks_angry);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (!quest.giver_tell_escaped.empty() && !quest.giver_thanks_escaped.empty()) {
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==3 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"turnin_escaped\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'complete', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("tell_escaped") + "\" Text=\"" + xml_escape(quest.giver_tell_escaped) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"complete\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "tell_escaped", quest.giver_tell_escaped);
        s += line(8, role, "thanks_escaped", quest.giver_thanks_escaped);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (has_dict && !quest.giver_told_cursed.empty() && !quest.giver_told_reply_cursed.empty()) {
        const std::string cp = port_or_complete("complete_cursed");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==4 AND " + not_talking + "\" EndType=\"" +
             std::string(has_chained_cursed ? "GoTo" : "EndDialogue") + "\"" +
             (has_chained_cursed ? " GoToDecision=\"next_offer_dec\"" : "") +
             " Name=\"turnin_cursed\" ExitScript=\"Moonshine.QuestCommand('" + quest.id + "', 'complete', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("told_cursed") + "\" Text=\"" +
             xml_escape(quest.giver_told_cursed) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(cp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "told_cursed", quest.giver_told_cursed);
        s += line(8, role, "told_reply_cursed", quest.giver_told_reply_cursed);
        if (has_chained_cursed) {
            s += next_line(8, role, "offer", giver_default_offer(*next_quest));
        }
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (has_dict && !quest.giver_told_mocked.empty() && !quest.giver_told_reply_mocked.empty()) {
        const std::string mp = port_or_complete("complete_mocked");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==5 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"turnin_mocked\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'complete', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("told_mocked") + "\" Text=\"" +
             xml_escape(quest.giver_told_mocked) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(mp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "told_mocked", quest.giver_told_mocked);
        s += line(8, role, "told_reply_mocked", quest.giver_told_reply_mocked);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (!quest.giver_give_exposed.empty() && !quest.giver_thanks_exposed.empty()) {
        const std::string ep = port_or_complete("complete_exposed");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==6 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"turnin_exposed\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'complete', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("give_exposed") + "\" Text=\"" +
             xml_escape(quest.giver_give_exposed) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(ep) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "give_exposed", quest.giver_give_exposed);
        s += line(8, role, "thanks_exposed", quest.giver_thanks_exposed);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
        const std::string epp = port_or_complete("complete_exposed_paid");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==7 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"turnin_exposed_paid\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'complete', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("give_exposed") + "\" Text=\"" +
             xml_escape(quest.giver_give_exposed) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(epp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "give_exposed", quest.giver_give_exposed);
        s += line(8, role, "thanks_exposed", quest.giver_thanks_exposed);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (!quest.giver_told_denounced.empty() && !quest.giver_told_reply_denounced.empty()) {
        const std::string dnp = port_or_complete("complete_denounced");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==8 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"turnin_denounced\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'complete', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("told_denounced") + "\" Text=\"" +
             xml_escape(quest.giver_told_denounced) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(dnp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "told_denounced", quest.giver_told_denounced);
        s += line(8, role, "told_reply_denounced", quest.giver_told_reply_denounced);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }

    // 2b. Unyielding helper rebuff flow (In the Stocks): after Paul shows Henry the door
    // (g_rebuff == 1), Henry reports the refusal, Benesh reveals the chest and names Elsbeth,
    // and Henry chooses whether to go to Elsbeth (`named`), ask about her, or refuse as
    // thieving (`abandon`). On a later return before deciding (g_rebuff == 2), the chest
    // options appear directly in menu_dec.
    if (has_helper_rebuff) {
        const std::string r_row = giver_default_rebuffed_row(quest);
        const std::string n_row = giver_default_named_row(quest);
        const std::string d_row = giver_default_decline_chest(quest);
        const std::string d_reply = !quest.giver_decline_reply.empty() ? quest.giver_decline_reply : give_up_reply;
        auto emit_chest_choices = [&](int depth, const std::string& pfx, const std::string& cond_prefix,
                                      const std::string& more_goto, bool include_later) {
            std::string c;
            const std::string ec = cond_prefix.empty() ? "" : " EntryCondition=\"" + cond_prefix + "\"";
            // Accept the chest plan -> fires `named` token (log_named + Elsbeth objective & marker)
            c += t(depth) + "<Sequence" + ec + " EndType=\"EndDialogue\" Name=\"" + pfx +
                 "take_chest\" ExitScript=\"Moonshine.QuestCommand('" + quest.id + "', 'named', true)\">\r\n";
            c += t(depth + 1) + "<UiPrompt StringName=\"" + key("named_row") + "\" Text=\"" + xml_escape(n_row) + "\" />\r\n";
            c += t(depth + 1) + "<Elements>\r\n";
            c += line(depth + 2, "HENRY", "named_row", n_row);
            if (!quest.giver_named_reply.empty()) {
                c += line(depth + 2, role, "named_reply", quest.giver_named_reply);
            }
            c += t(depth + 1) + "</Elements>\r\n";
            c += t(depth) + "</Sequence>\r\n";
            // Ask about the chest / helper (loops back to the decision)
            const std::string q_cond = cond_prefix.empty() ? " EntryCondition=\"!ThisSequenceUsed()\""
                                                           : " EntryCondition=\"" + cond_prefix + " AND !ThisSequenceUsed()\"";
            if (!quest.giver_named_more.empty() && !quest.giver_named_more_reply.empty()) {
                c += t(depth) + "<Sequence" + q_cond + " EndType=\"GoTo\" GoToDecision=\"" + more_goto + "\" Name=\"" +
                     pfx + "named_more\">\r\n";
                c += t(depth + 1) + "<UiPrompt StringName=\"" + key("named_more") + "\" Text=\"" +
                     xml_escape(quest.giver_named_more) + "\" />\r\n";
                c += t(depth + 1) + "<Elements>\r\n";
                c += line(depth + 2, "HENRY", "named_more", quest.giver_named_more);
                c += line(depth + 2, role, "named_more_reply", quest.giver_named_more_reply);
                c += t(depth + 1) + "</Elements>\r\n";
                c += t(depth) + "</Sequence>\r\n";
            }
            if (!quest.giver_named_more_2.empty() && !quest.giver_named_more_2_reply.empty()) {
                c += t(depth) + "<Sequence" + q_cond + " EndType=\"GoTo\" GoToDecision=\"" + more_goto + "\" Name=\"" +
                     pfx + "named_more_2\">\r\n";
                c += t(depth + 1) + "<UiPrompt StringName=\"" + key("named_more_2") + "\" Text=\"" +
                     xml_escape(quest.giver_named_more_2) + "\" />\r\n";
                c += t(depth + 1) + "<Elements>\r\n";
                c += line(depth + 2, "HENRY", "named_more_2", quest.giver_named_more_2);
                c += line(depth + 2, role, "named_more_2_reply", quest.giver_named_more_2_reply);
                c += t(depth + 1) + "</Elements>\r\n";
                c += t(depth) + "</Sequence>\r\n";
            }
            if (!quest.giver_named_more_3.empty() && !quest.giver_named_more_3_reply.empty()) {
                c += t(depth) + "<Sequence" + q_cond + " EndType=\"GoTo\" GoToDecision=\"" + more_goto + "\" Name=\"" +
                     pfx + "named_more_3\">\r\n";
                c += t(depth + 1) + "<UiPrompt StringName=\"" + key("named_more_3") + "\" Text=\"" +
                     xml_escape(quest.giver_named_more_3) + "\" />\r\n";
                c += t(depth + 1) + "<Elements>\r\n";
                c += line(depth + 2, "HENRY", "named_more_3", quest.giver_named_more_3);
                c += line(depth + 2, role, "named_more_3_reply", quest.giver_named_more_3_reply);
                c += t(depth + 1) + "</Elements>\r\n";
                c += t(depth) + "</Sequence>\r\n";
            }
            // Refuse as thieving -> abandons the quest
            c += t(depth) + "<Sequence" + ec + " EndType=\"EndDialogue\" Name=\"" + pfx +
                 "decline_chest\" ExitScript=\"Moonshine.QuestCommand('" + quest.id + "', 'abandon', true)\">\r\n";
            c += t(depth + 1) + "<UiPrompt StringName=\"" + key("decline_chest") + "\" Text=\"" + xml_escape(d_row) + "\" />\r\n";
            if (has_port("abandon")) {
                c += t(depth + 1) + "<Triggers>\r\n" + t(depth + 2) + "<Port Name=\"abandon\" />\r\n" + t(depth + 1) + "</Triggers>\r\n";
            }
            c += t(depth + 1) + "<Elements>\r\n";
            c += line(depth + 2, "HENRY", "decline_chest", d_row);
            c += line(depth + 2, role, "decline_chest_reply", d_reply);
            c += t(depth + 1) + "</Elements>\r\n";
            c += t(depth) + "</Sequence>\r\n";
            if (include_later) {
                c += t(depth) + "<Sequence EndType=\"EndDialogue\" Name=\"" + pfx + "chest_later\">\r\n";
                c += t(depth + 1) + "<UiPrompt StringName=\"" + key("chest_later") + "\" Text=\"I need to think about this.\" />\r\n";
                c += t(depth + 1) + "<Elements>\r\n";
                c += line(depth + 2, "HENRY", "chest_later", "I need to think about this.");
                c += t(depth + 1) + "</Elements>\r\n";
                c += t(depth) + "</Sequence>\r\n";
            }
            return c;
        };

        // First return after rebuff (g_rebuff == 1)
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_rebuff) + "')==1 AND " + not_talking +
             "\" EndType=\"Decision\" Name=\"report_rebuffed\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'told_rebuffed', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("rebuffed_row") + "\" Text=\"" + xml_escape(r_row) + "\" />\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "rebuffed_row", r_row);
        s += line(8, role, "greet_rebuffed", quest.giver_greet_rebuffed);
        s += t(7) + "</Elements>\r\n";
        s += t(7) + "<Decision Name=\"chest_dec\">\r\n";
        s += t(8) + "<Sequences>\r\n";
        s += emit_chest_choices(9, "", "", "chest_dec", true);
        s += t(8) + "</Sequences>\r\n";
        s += t(7) + "</Decision>\r\n";
        s += t(6) + "</Sequence>\r\n";

        // Subsequent return after telling the giver, before choosing (g_rebuff == 2)
        const std::string ret_cond = "gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
                                     xml_escape(v_rebuff) + "')==2 AND " + not_talking;
        s += emit_chest_choices(6, "ret_", ret_cond, "menu_dec", false);
    }

    // 3. Alternate endings when open: target dead, lie, keep, quiet
    if (!quest.giver_confess.empty() && !quest.giver_dead_reply.empty()) {
        const std::string dp = port_or_complete("complete_dead");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_dead) + "')==1 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"confess\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'confess', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("confess") + "\" Text=\"" + xml_escape(quest.giver_confess) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(dp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "confess", quest.giver_confess);
        s += line(8, role, "dead_reply", quest.giver_dead_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    const std::string dict_carry_guard =
        (has_dict || quest.is_deliver()) ? " AND gvar('" + xml_escape(v_turnin) + "')==0" : "";
    if (!quest.giver_lie_soft.empty() && !quest.giver_lie_soft_reply.empty()) {
        const std::string lp = port_or_complete("complete_lied");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==1 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"lie_soft\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'lie', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("lie_soft_prompt") + "\" Text=\"" +
             xml_escape("(Lie) " + quest.giver_lie_soft) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(lp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "lie_soft", quest.giver_lie_soft);
        s += line(8, role, "lie_soft_reply", quest.giver_lie_soft_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (!quest.giver_lie_big.empty() && !quest.giver_lie_big_reply.empty()) {
        const std::string lp = port_or_complete("complete_lied");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==1 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"lie_big\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'lie', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("lie_big_prompt") + "\" Text=\"" +
             xml_escape("(Lie) " + quest.giver_lie_big) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(lp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "lie_big", quest.giver_lie_big);
        s += line(8, role, "lie_big_reply", quest.giver_lie_big_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (!quest.giver_lie.empty() && !quest.giver_lie_reply.empty()) {
        const std::string lp = port_or_complete("complete_lied");
        const std::string buy_lie_guard =
            quest.is_buy() ? (" AND gvar('" + xml_escape(v_turnin) + "')>=1") : dict_carry_guard;
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1" + buy_lie_guard + " AND " +
             not_talking + "\" EndType=\"EndDialogue\" Name=\"lie\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'lie', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("lie") + "\" Text=\"" + xml_escape(quest.giver_lie) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(lp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "lie", quest.giver_lie);
        s += line(8, role, "lie_reply", quest.giver_lie_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (!quest.giver_lie_have.empty()) {
        const std::string lp = port_or_complete("complete_lied");
        const std::string lh_reply = !quest.giver_lie_have_reply.empty()
                                         ? quest.giver_lie_have_reply
                                         : (!quest.giver_lie_reply.empty() ? quest.giver_lie_reply : give_up_reply);
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')==1 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"lie_have\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'lie', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("lie_have_prompt") + "\" Text=\"" +
             xml_escape("(Lie) " + quest.giver_lie_have) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(lp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "lie_have", quest.giver_lie_have);
        s += line(8, role, "lie_have_reply", lh_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (has_unresolved_turnin) {
        const std::string up = port_or_complete("complete_unresolved");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_unresolved) + "')==1 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"report_unresolved\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'unresolved', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("report_unresolved") + "\" Text=\"" +
             xml_escape(quest.giver_report_unresolved) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(up) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "report_unresolved", quest.giver_report_unresolved);
        s += line(8, role, "unresolved_reply", quest.giver_unresolved_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (!quest.giver_keep.empty() && !quest.giver_kept_reply.empty()) {
        const std::string kp = port_or_complete("complete_kept");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1" + dict_carry_guard + " AND " +
             not_talking + "\" EndType=\"EndDialogue\" Name=\"keep\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'keep', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("keep") + "\" Text=\"" + xml_escape(quest.giver_keep) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(kp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "keep", quest.giver_keep);
        s += line(8, role, "kept_reply", quest.giver_kept_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (!quest.giver_quiet.empty() && !quest.giver_quiet_reply.empty()) {
        const std::string qp = port_or_complete("complete_quiet");
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_turnin) + "')>=1 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"quiet\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'quiet', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("quiet") + "\" Text=\"" + xml_escape(quest.giver_quiet) + "\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"" + xml_escape(qp) + "\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "quiet", quest.giver_quiet);
        s += line(8, role, "quiet_reply", quest.giver_quiet_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }

    // 4. In-progress helper rows: dispute apology, fast travel, paper, remind, abandon
    if (!quest.giver_apologise.empty() && !quest.giver_apologise_yes.empty()) {
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_broker) + "')==1 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"apologise\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'apologise', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("apologise") + "\" Text=\"" + xml_escape(quest.giver_apologise) + "\" />\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "apologise", quest.giver_apologise);
        s += line(8, role, "apologise_yes", quest.giver_apologise_yes);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (quest.has_fast_travel() && !quest.fast_travel_row.empty() && !quest.fast_travel_reply.empty()) {
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_ft) + "')==1 AND " + not_talking +
             "\" EndType=\"EndDialogue\" Name=\"fast_travel\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'fast_travel', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("fast_travel") + "\" Text=\"" + xml_escape(quest.fast_travel_row) + "\" />\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "fast_travel", quest.fast_travel_row);
        s += line(8, role, "fast_travel_reply", quest.fast_travel_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    if (!quest.giver_paper_ask.empty() && !quest.giver_paper_reply.empty()) {
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
             xml_escape(v_paper) + "')==1 AND " + not_talking + "\" EndType=\"EndDialogue\" Name=\"paper_ask\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("paper_ask") + "\" Text=\"" + xml_escape(quest.giver_paper_ask) + "\" />\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "paper_ask", quest.giver_paper_ask);
        s += line(8, role, "paper_reply", quest.giver_paper_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    const std::string remind_rebuff_guard =
        has_helper_rebuff ? " AND gvar('" + xml_escape(v_rebuff) + "')==0" : "";
    s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
         xml_escape(v_turnin) + "')==0" + remind_rebuff_guard + " AND " + not_talking +
         "\" EndType=\"EndDialogue\" Name=\"remind\">\r\n";
    s += t(7) + "<UiPrompt StringName=\"" + key("remind") + "\" Text=\"Remind me what you needed.\" />\r\n";
    s += t(7) + "<Elements>\r\n";
    s += line(8, "HENRY", "remind", "Remind me what you needed.");
    s += line(8, role, "offer", offer);
    s += t(7) + "</Elements>\r\n";
    s += t(6) + "</Sequence>\r\n";
    if (has_port("abandon")) {
        s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND " +
             not_talking + "\" EndType=\"EndDialogue\" Name=\"abandon\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'abandon', true)\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("abandon") + "\" Text=\"I can't help you with this after all.\" />\r\n";
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"abandon\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "abandon", "I can't help you with this after all.");
        s += line(8, role, "give_up_reply", give_up_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }

    // 5. Tier 2 free-form handoff row (gvar('<app_alive>') == 1) + embedded carrier loop (Option B)
    s += t(6) + "<Sequence EntryCondition=\"(gvar('" + xml_escape(v_offer) + "')==1 OR gvar('" +
         xml_escape(v_open) + "')==1) AND gvar('" + xml_escape(app_var) + "')==1 AND " +
         not_talking + "\" EndType=\"GoTo\" GoToDecision=\"loop\" Name=\"freeform\" "
         "ExitScript=\"Moonshine.GiverFreeformStart('" + quest.id + "')\">\r\n";
    s += t(7) + "<UiPrompt StringName=\"" + xml_escape(giver_freeform_prompt_key(modid)) +
         "\" Text=\"" + xml_escape(giver_freeform_prompt_text()) + "\" />\r\n";
    s += t(7) + "<Elements>\r\n";
    s += t(8) + "<Response Role=\"" + role + "\" />\r\n";
    s += t(7) + "</Elements>\r\n";
    s += t(6) + "</Sequence>\r\n";
    if (has_greet) {
        s += t(6) + "<Sequence EndType=\"EndDialogue\" Name=\"leave\">\r\n";
        s += t(7) + "<UiPrompt StringName=\"" + key("leave") + "\" Text=\"I'll be on my way.\" />\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "leave", "I'll be on my way.");
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
        s += t(8) + "</Sequences>\r\n";
        s += t(7) + "</Decision>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }

    // Chained same-giver follow-up offer decision (reached via GoTo from `turnin` after
    // `quest` has completed, reusing `next_quest`'s existing localization & baked-voice keys).
    if (has_chained_next) {
        const std::string n_accept = giver_default_accept(*next_quest);
        const std::string n_agreed = giver_default_agreed(*next_quest);
        const std::string n_decline = giver_default_decline(*next_quest);
        s += t(6) + "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"next_offer_dec__c\">\r\n";
        s += t(7) + "<Decision Name=\"next_offer_dec\">\r\n";
        s += t(8) + "<Sequences>\r\n";
        if (!next_quest->giver_more.empty() && !next_quest->giver_more_reply.empty()) {
            s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"next_offer_dec\" Name=\"next_more\">\r\n";
            s += t(10) + "<UiPrompt StringName=\"" + next_key("more") + "\" Text=\"" +
                 xml_escape(next_quest->giver_more) + "\" />\r\n";
            s += t(10) + "<Elements>\r\n";
            s += next_line(11, "HENRY", "more", next_quest->giver_more);
            s += next_line(11, role, "more_reply", next_quest->giver_more_reply);
            s += t(10) + "</Elements>\r\n";
            s += t(9) + "</Sequence>\r\n";
        }
        if (!next_quest->giver_more_2.empty() && !next_quest->giver_more_2_reply.empty()) {
            s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"next_offer_dec\" Name=\"next_more_2\">\r\n";
            s += t(10) + "<UiPrompt StringName=\"" + next_key("more_2") + "\" Text=\"" +
                 xml_escape(next_quest->giver_more_2) + "\" />\r\n";
            s += t(10) + "<Elements>\r\n";
            s += next_line(11, "HENRY", "more_2", next_quest->giver_more_2);
            s += next_line(11, role, "more_2_reply", next_quest->giver_more_2_reply);
            s += t(10) + "</Elements>\r\n";
            s += t(9) + "</Sequence>\r\n";
        }
        if (!next_quest->giver_more_3.empty() && !next_quest->giver_more_3_reply.empty()) {
            s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"next_offer_dec\" Name=\"next_more_3\">\r\n";
            s += t(10) + "<UiPrompt StringName=\"" + next_key("more_3") + "\" Text=\"" +
                 xml_escape(next_quest->giver_more_3) + "\" />\r\n";
            s += t(10) + "<Elements>\r\n";
            s += next_line(11, "HENRY", "more_3", next_quest->giver_more_3);
            s += next_line(11, role, "more_3_reply", next_quest->giver_more_3_reply);
            s += t(10) + "</Elements>\r\n";
            s += t(9) + "</Sequence>\r\n";
        }
        if (!next_quest->giver_refuse_lie.empty() && !next_quest->giver_refuse_lie_reply.empty()) {
            s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"next_offer_dec\" Name=\"next_refuse_lie\">\r\n";
            s += t(10) + "<UiPrompt StringName=\"" + next_key("refuse_lie") + "\" Text=\"" +
                 xml_escape(next_quest->giver_refuse_lie) + "\" />\r\n";
            s += t(10) + "<Elements>\r\n";
            s += next_line(11, "HENRY", "refuse_lie", next_quest->giver_refuse_lie);
            s += next_line(11, role, "refuse_lie_reply", next_quest->giver_refuse_lie_reply);
            s += t(10) + "</Elements>\r\n";
            s += t(9) + "</Sequence>\r\n";
        }
        s += t(9) + "<Sequence EndType=\"" +
             std::string(has_next_accept_ft ? "GoTo\" GoToDecision=\"next_accept_ft_dec" : "EndDialogue") +
             "\" Name=\"next_accept\" ExitScript=\"Moonshine.QuestCommand('" +
             next_quest->id + "', 'accept', true)\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + next_key("accept") + "\" Text=\"" + xml_escape(n_accept) + "\" />\r\n";
        s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"next_accept\" />\r\n" + t(10) + "</Triggers>\r\n";
        s += t(10) + "<Elements>\r\n";
        s += next_line(11, "HENRY", "accept", n_accept);
        s += next_line(11, role, "agreed", n_agreed);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
        if (!next_quest->giver_accept_warn.empty() && !next_quest->giver_accept_warn_reply.empty()) {
            s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"next_accept_warn\" ExitScript=\"Moonshine.QuestCommand('" +
                 next_quest->id + "', 'accept', true); Moonshine.QuestCommand('" + next_quest->id + "', 'warn', true)\">\r\n";
            s += t(10) + "<UiPrompt StringName=\"" + next_key("accept_warn") + "\" Text=\"" +
                 xml_escape(next_quest->giver_accept_warn) + "\" />\r\n";
            s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"next_accept\" />\r\n" + t(10) + "</Triggers>\r\n";
            s += t(10) + "<Elements>\r\n";
            s += next_line(11, "HENRY", "accept_warn", next_quest->giver_accept_warn);
            s += next_line(11, role, "accept_warn_reply", next_quest->giver_accept_warn_reply);
            s += t(10) + "</Elements>\r\n";
            s += t(9) + "</Sequence>\r\n";
        }
        s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"next_decline\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + next_key("decline") + "\" Text=\"" + xml_escape(n_decline) + "\" />\r\n";
        s += t(10) + "<Elements>\r\n";
        s += next_line(11, "HENRY", "decline", n_decline);
        if (!next_quest->has_helper() && !next_quest->giver_decline_reply.empty()) {
            s += next_line(11, role, "decline_reply", next_quest->giver_decline_reply);
        }
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
        s += t(8) + "</Sequences>\r\n";
        s += t(7) + "</Decision>\r\n";
        s += t(6) + "</Sequence>\r\n";
        if (has_next_accept_ft) {
            s += t(6) + "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"next_accept_ft_dec__c\">\r\n";
            s += t(7) + "<Decision Name=\"next_accept_ft_dec\">\r\n";
            s += t(8) + "<Sequences>\r\n";
            s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"next_accept_ft_go\" ExitScript=\"Moonshine.QuestCommand('" +
                 next_quest->id + "', 'fast_travel', true)\">\r\n";
            s += t(10) + "<UiPrompt StringName=\"" + next_key("fast_travel") + "\" Text=\"" +
                 xml_escape(next_quest->fast_travel_row) + "\" />\r\n";
            s += t(10) + "<Elements>\r\n";
            s += next_line(11, "HENRY", "fast_travel", next_quest->fast_travel_row);
            s += next_line(11, role, "fast_travel_reply", next_quest->fast_travel_reply);
            s += t(10) + "</Elements>\r\n";
            s += t(9) + "</Sequence>\r\n";
            s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"next_accept_ft_later\">\r\n";
            s += t(10) + "<UiPrompt StringName=\"" + next_key("fast_travel_later") + "\" Text=\"" +
                 xml_escape(next_quest->fast_travel_later_row) + "\" />\r\n";
            s += t(10) + "<Elements>\r\n";
            s += next_line(11, "HENRY", "fast_travel_later", next_quest->fast_travel_later_row);
            s += next_line(11, role, "fast_travel_later_reply", next_quest->fast_travel_later_reply);
            s += t(10) + "</Elements>\r\n";
            s += t(9) + "</Sequence>\r\n";
            s += t(8) + "</Sequences>\r\n";
            s += t(7) + "</Decision>\r\n";
            s += t(6) + "</Sequence>\r\n";
        }
    }

    if (has_accept_ft) {
        s += t(6) + "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"accept_ft_dec__c\">\r\n";
        s += t(7) + "<Decision Name=\"accept_ft_dec\">\r\n";
        s += t(8) + "<Sequences>\r\n";
        s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"accept_ft_go\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'fast_travel', true)\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + key("fast_travel") + "\" Text=\"" +
             xml_escape(quest.fast_travel_row) + "\" />\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "fast_travel", quest.fast_travel_row);
        s += line(11, role, "fast_travel_reply", quest.fast_travel_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
        s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"accept_ft_later\">\r\n";
        s += t(10) + "<UiPrompt StringName=\"" + key("fast_travel_later") + "\" Text=\"" +
             xml_escape(quest.fast_travel_later_row) + "\" />\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "fast_travel_later", quest.fast_travel_later_row);
        s += line(11, role, "fast_travel_later_reply", quest.fast_travel_later_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
        s += t(8) + "</Sequences>\r\n";
        s += t(7) + "</Decision>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }

    // Dictation decisions (Words Must Not Fail): 3 sequential parts where Henry chooses
    // how each part goes down (0=write as said, 1=reconsider/omit, 2=soften, 3=embellish).
    // Each choice records its digit in Lua via Moonshine.QuestDictatePart; part 3 finalizes
    // the Document (`wrote_<digits>`) and closes with dictate_done + agreed.
    if (has_dict) {
        static const char* kOutcomeTag[4] = {"write", "reconsider", "soften", "embellish"};
        for (int k = 0; k < Quest::kDictationParts; ++k) {
            const std::string n = std::to_string(k + 1);
            const bool last = (k + 1 == Quest::kDictationParts);
            const std::string next_dec = "dictate_" + std::to_string(k + 2) + "_dec";
            s += t(6) + "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"dictate_" + n + "_dec__c\">\r\n";
            s += t(7) + "<Decision Name=\"dictate_" + n + "_dec\">\r\n";
            s += t(8) + "<Sequences>\r\n";
            for (int outcome : quest.dictation_outcomes(k)) {
                const std::string tag = kOutcomeTag[outcome];
                const std::string choice_field = tag + "_" + n;
                const std::string reply_field = choice_field + "_reply";
                std::string choice_text =
                    (outcome == 1) ? quest.reconsider_row[k] : quest.dictate_choice[k][outcome];
                if (choice_text.empty()) choice_text = "I'll write it as you say it.";
                const std::string& reply_text = quest.dictate_choice_reply[k][outcome];
                s += t(9) + "<Sequence EndType=\"" + (last ? "EndDialogue" : "GoTo") + "\"" +
                     (last ? "" : " GoToDecision=\"" + next_dec + "\"") + " Name=\"dict_" + choice_field +
                     "\" ExitScript=\"Moonshine.QuestDictatePart('" + quest.id + "', " + n + ", " +
                     std::to_string(outcome) + ")\">\r\n";
                s += t(10) + "<UiPrompt StringName=\"" + key(choice_field) + "\" Text=\"" +
                     xml_escape(choice_text) + "\" />\r\n";
                s += t(10) + "<Elements>\r\n";
                s += line(11, "HENRY", choice_field, choice_text);
                if (!reply_text.empty()) s += line(11, role, reply_field, reply_text);
                if (last) {
                    if (!quest.dictate_done.empty()) s += line(11, role, "dictate_done", quest.dictate_done);
                    s += line(11, role, "agreed", agreed);
                } else {
                    s += line(11, role, "dictate_" + std::to_string(k + 2), quest.dictate[k + 1]);
                }
                s += t(10) + "</Elements>\r\n";
                s += t(9) + "</Sequence>\r\n";
            }
            s += t(8) + "</Sequences>\r\n";
            s += t(7) + "</Decision>\r\n";
            s += t(6) + "</Sequence>\r\n";
        }
    }

    // Embedded unreachable carrier loop (same mechanics as emit_guard_dialogue, plus Option B
    // quest-command beats so freeform `@quest <id> accept|complete|...` fires this quest's ports).
    auto commands_for = [&](const FaceDef& face, const std::string& subject) {
        std::string c = "\t\t\t\t\t\t\t\t\t\t\t<Commands>";
        if (face.kind == FaceDef::Speak) {
            c += "<AnimationHeadCommand Role=\"" + role +
                 "\" Delay=\"0.15\" FragmentId=\"ADLG_FA_OpenMouth\" "
                 "Guid=\"79fbefd0-5b94-4a4e-9efa-650bcdddd59d\" Variant=\"0\" />"
                 "<AnimationHeadCommand Role=\"" + role +
                 "\" Delay=\"1.1\" FragmentId=\"ADLG_FA_Hmm\" "
                 "Guid=\"bac33065-1c6c-4def-969b-86d9bf436af1\" Variant=\"1\" />"
                 "<AnimationHeadCommand Role=\"" + role +
                 "\" Delay=\"2.0\" FragmentId=\"ADLG_FA_OpenMouth\" "
                 "Guid=\"79fbefd0-5b94-4a4e-9efa-650bcdddd59d\" Variant=\"0\" />";
        } else if (face.kind == FaceDef::Mood) {
            c += "<FacialMoodCommand Role=\"" + role + "\" FacialMood=\"" +
                 xml_escape(face.mood) + "\" />";
        } else if (face.kind == FaceDef::Head) {
            c += "<AnimationHeadCommand Role=\"" + role +
                 "\" Delay=\"0.15\" FragmentId=\"" + xml_escape(face.fragment) +
                 "\" Guid=\"" + xml_escape(face.guid) + "\" Variant=\"" +
                 xml_escape(face.variant) + "\" />";
        }
        c += "<CameraCommand Role=\"" + xml_escape(subject) +
             "\" CameraType=\"CloseUp\" /></Commands>\r\n";
        return c;
    };
    auto beat = [&](const std::string& speaker, double delay, double length, const std::string& commands) {
        std::string e;
        e += "\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + xml_escape(speaker) + "\"";
        if (delay > 0) e += " StartDelay=\"" + trim_number(delay) + "\"";
        e += " ReferenceLength=\"" + trim_number(length) + "\"";
        if (commands.empty()) {
            e += " />\r\n";
        } else {
            e += ">\r\n" + commands + "\t\t\t\t\t\t\t\t\t\t</Response>\r\n";
        }
        return e;
    };
    const double wait = beat_seconds;
    const std::string talking = "gvar('" + xml_escape(talk_var) + "')==1 AND ";
    const std::string no_quest = " AND gvar('" + xml_escape(quest_var) + "')==0";
    auto carrier_seq = [&](const std::string& tag, const std::string& cond,
                           const std::string& commands, const std::string& exit,
                           const std::string& triggers) {
        std::string e;
        e += "\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"" + cond +
             "\" EndType=\"Decision\" Name=\"" + tag + "\" ExitScript=\"" + exit + "\">\r\n";
        e += "\t\t\t\t\t\t\t\t\t<UiPrompt StringName=\"" + xml_escape(hold_key) + "\" Text=\"" +
             xml_escape(kHoldPrompt) + "\" />\r\n";
        if (!triggers.empty()) e += triggers;
        e += "\t\t\t\t\t\t\t\t\t<Elements>\r\n";
        e += beat(role, 0, wait / 2, commands);
        e += beat("HENRY", wait, wait / 2, commands);
        e += "\t\t\t\t\t\t\t\t\t</Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t<Decision Name=\"hold_" + tag + "\" Autoselect=\"true\">\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t<Sequences>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + xml_escape(talk_var) +
             "')==1\" EndType=\"GoTo\" GoToDecision=\"loop\" Name=\"stay_" + tag + "\">\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + role + "\" />\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"gvar('" + xml_escape(talk_var) +
             "')!=1\" EndType=\"EndDialogue\" Name=\"go_" + tag + "\" ExitScript=\"Moonshine.OnClosed()\">\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t\t<Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + role + "\" />\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
        e += "\t\t\t\t\t\t\t\t\t\t</Sequences>\r\n";
        e += "\t\t\t\t\t\t\t\t\t</Decision>\r\n";
        e += "\t\t\t\t\t\t\t\t</Sequence>\r\n";
        return e;
    };

    s += t(6) + "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"loop_c\">\r\n";
    s += t(7) + "<Decision Name=\"loop\" Autoselect=\"true\">\r\n";
    s += t(8) + "<Sequences>\r\n";
    for (int i = 0; i < kFaceCount; ++i) {
        const FaceDef& face = kFaces[i];
        s += carrier_seq("face_" + xml_escape(face.name),
                         talking + "gvar('" + xml_escape(face_var) + "')==" + std::to_string(i) + no_quest,
                         commands_for(face, role), "Moonshine.Beat()", "");
    }
    s += carrier_seq("face_henry",
                     talking + "gvar('" + xml_escape(face_var) + "')==" + std::to_string(kFaceCount + 1) + no_quest,
                     commands_for(kFaces[0], "HENRY"), "Moonshine.Beat()", "");
    for (const QuestBeat& qb : all_beats) {
        if (qb.quest_id != quest.id) continue;
        const std::string trig = "\t\t\t\t\t\t\t\t\t<Triggers>\r\n"
                                 "\t\t\t\t\t\t\t\t\t\t<Port Name=\"" + xml_escape(qb.command) + "\" />\r\n"
                                 "\t\t\t\t\t\t\t\t\t</Triggers>\r\n";
        s += carrier_seq("qb_" + xml_escape(qb.command),
                         talking + "gvar('" + xml_escape(quest_var) + "')==" + std::to_string(qb.code),
                         commands_for(kFaces[0], role), "Moonshine.Beat()", trig);
    }
    {
        const std::string henry_camera =
            "\t\t\t\t\t\t\t\t\t\t\t<Commands><CameraCommand Role=\"HENRY\" CameraType=\"CloseUp\" />"
            "</Commands>\r\n";
        s += "\t\t\t\t\t\t\t\t<Sequence EntryCondition=\"" + talking + "gvar('" +
             xml_escape(face_var) + "')==" + std::to_string(kFaceCount) + no_quest +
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
            s += "\t\t\t\t\t\t\t\t\t\t\t\t\t<Response Role=\"" + role + "\" />\r\n";
            s += "\t\t\t\t\t\t\t\t\t\t\t\t</Elements>\r\n";
            s += "\t\t\t\t\t\t\t\t\t\t\t</Sequence>\r\n";
        }
        s += "\t\t\t\t\t\t\t\t\t\t</Sequences>\r\n";
        s += "\t\t\t\t\t\t\t\t\t</Decision>\r\n";
        s += "\t\t\t\t\t\t\t\t</Sequence>\r\n";
    }
    s += t(8) + "</Sequences>\r\n";
    s += t(7) + "</Decision>\r\n";
    s += t(6) + "</Sequence>\r\n";

    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return voiced_dialogue(s, quest.giver_gender, quest.giver_soul);
}

std::vector<std::pair<std::string, std::string>> giver_localization(const std::string& modid,
                                                                    const Quest& quest,
                                                                    const std::string& auto_next_offer,
                                                                    const Quest* next_quest) {
    auto key = [&](const std::string& field) {
        return quest_key(modid, quest.id, "gv_" + field);
    };
    std::vector<std::pair<std::string, std::string>> rows;
    auto add = [&](const std::string& field, const std::string& text) {
        if (!text.empty()) rows.emplace_back(key(field), text);
    };
    const bool has_helper_rebuff = quest.has_helper() && !quest.giver_greet_rebuffed.empty();
    const bool has_expose_rebuff = quest.has_expose() && !quest.giver_greet_rebuffed.empty();
    const bool has_dict = quest.has_dictation();
    add("greet_offer", quest.giver_greet_offer);
    add("greet_owed", quest.giver_greet_owed);
    add("greet_handed", quest.giver_greet_handed);
    if (!quest.giver_told.empty() && !quest.giver_told_reply.empty()) {
        add("told", quest.giver_told);
        add("told_reply", quest.giver_told_reply);
    }
    if (has_dict) {
        add("dictate_begin", quest.dictate_begin);
        add("dictate_done", quest.dictate_done);
        static const char* kOutcomeTag[4] = {"write", "reconsider", "soften", "embellish"};
        for (int k = 0; k < Quest::kDictationParts; ++k) {
            const std::string n = std::to_string(k + 1);
            add("dictate_" + n, quest.dictate[k]);
            for (int outcome : quest.dictation_outcomes(k)) {
                const std::string field = std::string(kOutcomeTag[outcome]) + "_" + n;
                std::string choice_text =
                    (outcome == 1) ? quest.reconsider_row[k] : quest.dictate_choice[k][outcome];
                if (choice_text.empty()) choice_text = "I'll write it as you say it.";
                add(field, choice_text);
                add(field + "_reply", quest.dictate_choice_reply[k][outcome]);
            }
        }
        if (!quest.giver_told_cursed.empty() && !quest.giver_told_reply_cursed.empty()) {
            add("told_cursed", quest.giver_told_cursed);
            add("told_reply_cursed", quest.giver_told_reply_cursed);
        }
        if (!quest.giver_told_mocked.empty() && !quest.giver_told_reply_mocked.empty()) {
            add("told_mocked", quest.giver_told_mocked);
            add("told_reply_mocked", quest.giver_told_reply_mocked);
        }
    }
    if (!quest.giver_give.empty()) {
        add("give", quest.giver_give);
    }
    if (!quest.giver_give_exposed.empty() && !quest.giver_thanks_exposed.empty()) {
        add("give_exposed", quest.giver_give_exposed);
        add("thanks_exposed", quest.giver_thanks_exposed);
    }
    if (!quest.giver_told_denounced.empty() && !quest.giver_told_reply_denounced.empty()) {
        add("told_denounced", quest.giver_told_denounced);
        add("told_reply_denounced", quest.giver_told_reply_denounced);
    }
    if (has_helper_rebuff) {
        add("greet_rebuffed_ask", giver_default_greet_rebuffed_ask(quest));
        add("greet_rebuffed", quest.giver_greet_rebuffed);
        add("rebuffed_row", giver_default_rebuffed_row(quest));
        add("named_row", giver_default_named_row(quest));
        add("named_reply", quest.giver_named_reply);
        if (!quest.giver_named_more.empty() && !quest.giver_named_more_reply.empty()) {
            add("named_more", quest.giver_named_more);
            add("named_more_reply", quest.giver_named_more_reply);
        }
        if (!quest.giver_named_more_2.empty() && !quest.giver_named_more_2_reply.empty()) {
            add("named_more_2", quest.giver_named_more_2);
            add("named_more_2_reply", quest.giver_named_more_2_reply);
        }
        if (!quest.giver_named_more_3.empty() && !quest.giver_named_more_3_reply.empty()) {
            add("named_more_3", quest.giver_named_more_3);
            add("named_more_3_reply", quest.giver_named_more_3_reply);
        }
        add("decline_chest", giver_default_decline_chest(quest));
        add("decline_chest_reply",
            !quest.giver_decline_reply.empty() ? quest.giver_decline_reply : giver_default_give_up_reply(quest));
        add("chest_later", "I need to think about this.");
    } else if (has_expose_rebuff) {
        add("greet_rebuffed", quest.giver_greet_rebuffed);
    }
    if (!quest.giver_greet_offer.empty() || !quest.giver_greet_owed.empty() ||
        !quest.giver_greet_handed.empty() || has_helper_rebuff || has_expose_rebuff) {
        add("leave", "I'll be on my way.");
    }
    add("opener", giver_default_opener(quest));
    add("offer", giver_default_offer(quest));
    add("accept", giver_default_accept(quest));
    add("agreed", giver_default_agreed(quest));
    add("decline", giver_default_decline(quest));
    if (!quest.has_helper()) add("decline_reply", quest.giver_decline_reply);
    if (!quest.giver_more.empty() && !quest.giver_more_reply.empty()) {
        add("more", quest.giver_more);
        add("more_reply", quest.giver_more_reply);
    }
    if (!quest.giver_more_2.empty() && !quest.giver_more_2_reply.empty()) {
        add("more_2", quest.giver_more_2);
        add("more_2_reply", quest.giver_more_2_reply);
    }
    if (!quest.giver_more_3.empty() && !quest.giver_more_3_reply.empty()) {
        add("more_3", quest.giver_more_3);
        add("more_3_reply", quest.giver_more_3_reply);
    }
    if (!quest.giver_refuse_lie.empty() && !quest.giver_refuse_lie_reply.empty()) {
        add("refuse_lie", quest.giver_refuse_lie);
        add("refuse_lie_reply", quest.giver_refuse_lie_reply);
    }
    if (!quest.giver_accept_warn.empty() && !quest.giver_accept_warn_reply.empty()) {
        add("accept_warn", quest.giver_accept_warn);
        add("accept_warn_reply", quest.giver_accept_warn_reply);
    }
    if (!quest.offer_threat.empty() && !quest.offer_threat_reply.empty()) {
        add("offer_threat", quest.offer_threat);
        add("offer_threat_reply", quest.offer_threat_reply);
    }
    if (!quest.giver_offer_no.empty() && !quest.giver_offer_no_reply.empty()) {
        add("offer_no", quest.giver_offer_no);
        add("offer_no_reply", quest.giver_offer_no_reply);
    }
    add("turnin", giver_default_turnin_prompt(quest));
    add("thanks", giver_default_thanks(quest));
    if (quest.has_dice_debtor()) {
        add("turnin_partial_yara",
            !quest.giver_turnin_partial_yara.empty()
                ? quest.giver_turnin_partial_yara
                : "Father Vincent only had thirty groschen left, and Dicer Yara promised to bring you thirty more himself.");
        add("turnin_partial_yara_reply",
            !quest.giver_turnin_partial_yara_reply.empty()
                ? quest.giver_turnin_partial_yara_reply
                : "Sixty groschen out of a hundred and twenty... Well, it will keep the wolf from my door this winter. God bless you, lad.");
        add("turnin_won",
            !quest.giver_turnin_won.empty()
                ? quest.giver_turnin_won
                : "I got thirty groschen from Father Vincent, and I won another fifty back from Dicer Yara at dice. Yara's bringing you thirty more himself.");
        add("turnin_won_reply",
            !quest.giver_turnin_won_reply.empty()
                ? quest.giver_turnin_won_reply
                : "Saints above, a hundred and ten groschen! I never dared hope to see the half of it again. Bless you, lad.");
        add("turnin_topup",
            !quest.giver_turnin_topup.empty()
                ? quest.giver_turnin_topup
                : "Here is your full hundred and twenty groschen, Constance. Every last coin.");
        add("turnin_topup_reply",
            !quest.giver_turnin_topup_reply.empty()
                ? quest.giver_turnin_topup_reply
                : "Every single groschen... All hundred and twenty! May the Virgin watch over you, lad, you've saved an old woman's life.");
        add("turnin_topup_yara_reply",
            !quest.giver_turnin_topup_yara_reply.empty()
                ? quest.giver_turnin_topup_yara_reply
                : "Ninety groschen, and thirty from Yara makes all hundred and twenty! Bless your kind heart, lad.");
        add("ui_turnin_topup", "Give her all 120 groschen (make up the rest yourself)");
        add("ui_turnin_lie", "The purse was empty. (Lie)");
        add("turnin_lie",
            !quest.giver_turnin_lie.empty()
                ? quest.giver_turnin_lie
                : "I'm sorry, Constance. The purse was empty. Father Vincent gambled every last groschen away.");
        add("turnin_lie_reply",
            !quest.giver_turnin_lie_reply.empty()
                ? quest.giver_turnin_lie_reply
                : "Empty? All my years of scrubbing, gone to the dice... God forgive him, for I never will.");
        add("spread_ask",
            !quest.giver_spread_ask.empty()
                ? quest.giver_spread_ask
                : "Take this little brass cross, lad. My Tomash wore it at Nicopolis when a Turkish arrow struck him square in the chest and turned aside. It's worth barely five groschen, not a relic, just all I have left to thank you with. Tell me one thing though: are you going to let the parish know what Father Vincent did with their Mass silver?");
        add("spread_yes",
            !quest.giver_spread_yes.empty()
                ? quest.giver_spread_yes
                : "Aye. Folks ought to know what kind of priest is taking their coin for the dead.");
        add("spread_yes_reply",
            !quest.giver_spread_yes_reply.empty()
                ? quest.giver_spread_yes_reply
                : "Good. Let him face the widows himself, for once. God keep you, lad.");
        add("spread_no",
            !quest.giver_spread_no.empty()
                ? quest.giver_spread_no
                : "No. I gave him my word I'd hold my tongue once he paid up. Better let it lie.");
        add("spread_no_reply",
            !quest.giver_spread_no_reply.empty()
                ? quest.giver_spread_no_reply
                : "A man who keeps his word, even to a scoundrel. May that little cross watch over you, lad.");
    }
    const bool has_opinion = !quest.giver_opinion_ask.empty() && !quest.giver_opinion_rows[0].empty();
    if (next_quest != nullptr && auto_next_offer.empty() && !has_opinion && !quest.giver_thanks_onward.empty()) {
        add("thanks_onward", quest.giver_thanks_onward);
    }
    if (!auto_next_offer.empty()) {
        add("auto_next_offer", auto_next_offer);
    }
    if (!quest.giver_tell_angry.empty() && !quest.giver_thanks_angry.empty()) {
        add("tell_angry", quest.giver_tell_angry);
        add("thanks_angry", quest.giver_thanks_angry);
    }
    if (!quest.giver_tell_escaped.empty() && !quest.giver_thanks_escaped.empty()) {
        add("tell_escaped", quest.giver_tell_escaped);
        add("thanks_escaped", quest.giver_thanks_escaped);
    }
    if (quest.has_keepsake() && !quest.giver_thanks_keepsake.empty()) {
        add("thanks_keepsake", quest.giver_thanks_keepsake);
    }
    if (!quest.giver_tell_secret.empty()) {
        add("tell_secret", quest.giver_tell_secret);
        add("thanks_secret",
            !quest.giver_thanks_secret.empty() ? quest.giver_thanks_secret : giver_default_thanks(quest));
    }
    if (quest.is_beat() && !quest.giver_fought.empty() && !quest.giver_fought_reply.empty()) {
        add("fought", quest.giver_fought);
        add("fought_reply", quest.giver_fought_reply);
    }
    if (quest.has_fall() && !quest.giver_fallen.empty() && !quest.giver_fallen_reply.empty()) {
        add("fallen", quest.giver_fallen);
        add("fallen_reply", quest.giver_fallen_reply);
    }
    if (quest.has_alt()) {
        add("told_alt", !quest.giver_told_alt.empty() ? quest.giver_told_alt : giver_default_turnin_prompt(quest));
        add("told_alt_reply",
            !quest.giver_told_alt_reply.empty() ? quest.giver_told_alt_reply : giver_default_thanks(quest));
    }
    if (!quest.giver_lie_have.empty()) {
        add("lie_have_prompt", "(Lie) " + quest.giver_lie_have);
        add("lie_have", quest.giver_lie_have);
        add("lie_have_reply",
            !quest.giver_lie_have_reply.empty()
                ? quest.giver_lie_have_reply
                : (!quest.giver_lie_reply.empty() ? quest.giver_lie_reply : giver_default_give_up_reply(quest)));
    }
    if (!quest.giver_report_unresolved.empty() && !quest.giver_unresolved_reply.empty()) {
        add("report_unresolved", quest.giver_report_unresolved);
        add("unresolved_reply", quest.giver_unresolved_reply);
    }
    if (!quest.giver_opinion_ask.empty() && !quest.giver_opinion_rows[0].empty()) {
        add("opinion_ask", quest.giver_opinion_ask);
        for (int oi = 0; oi < 3; ++oi) {
            if (quest.giver_opinion_rows[oi].empty()) continue;
            const std::string otag = "opinion_" + std::to_string(oi + 1);
            add(otag, quest.giver_opinion_rows[oi]);
            add(otag + "_reply", quest.giver_opinion_replies[oi]);
        }
    }
    if (!quest.giver_confess.empty() && !quest.giver_dead_reply.empty()) {
        add("confess", quest.giver_confess);
        add("dead_reply", quest.giver_dead_reply);
    }
    if (!quest.giver_lie_soft.empty() && !quest.giver_lie_soft_reply.empty()) {
        add("lie_soft_prompt", "(Lie) " + quest.giver_lie_soft);
        add("lie_soft", quest.giver_lie_soft);
        add("lie_soft_reply", quest.giver_lie_soft_reply);
    }
    if (!quest.giver_lie_big.empty() && !quest.giver_lie_big_reply.empty()) {
        add("lie_big_prompt", "(Lie) " + quest.giver_lie_big);
        add("lie_big", quest.giver_lie_big);
        add("lie_big_reply", quest.giver_lie_big_reply);
    }
    if (!quest.giver_lie.empty() && !quest.giver_lie_reply.empty()) {
        add("lie", quest.giver_lie);
        add("lie_reply", quest.giver_lie_reply);
    }
    if (!quest.giver_keep.empty() && !quest.giver_kept_reply.empty()) {
        add("keep", quest.giver_keep);
        add("kept_reply", quest.giver_kept_reply);
    }
    if (!quest.giver_quiet.empty() && !quest.giver_quiet_reply.empty()) {
        add("quiet", quest.giver_quiet);
        add("quiet_reply", quest.giver_quiet_reply);
    }
    if (!quest.giver_apologise.empty() && !quest.giver_apologise_yes.empty()) {
        add("apologise", quest.giver_apologise);
        add("apologise_yes", quest.giver_apologise_yes);
    }
    if (quest.has_fast_travel() && !quest.fast_travel_row.empty() && !quest.fast_travel_reply.empty()) {
        add("fast_travel", quest.fast_travel_row);
        add("fast_travel_reply", quest.fast_travel_reply);
        if (!quest.fast_travel_later_row.empty() && !quest.fast_travel_later_reply.empty()) {
            add("fast_travel_later", quest.fast_travel_later_row);
            add("fast_travel_later_reply", quest.fast_travel_later_reply);
        }
    }
    if (!quest.giver_paper_ask.empty() && !quest.giver_paper_reply.empty()) {
        add("paper_ask", quest.giver_paper_ask);
        add("paper_reply", quest.giver_paper_reply);
    }
    add("remind", "Remind me what you needed.");
    add("abandon", "I can't help you with this after all.");
    add("give_up_reply", giver_default_give_up_reply(quest));
    return rows;
}


}  // namespace kcd2
