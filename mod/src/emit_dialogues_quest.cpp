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

namespace {

// The game's spelling of a tier, from the generator's. The shipped range runs from
// RidiculouslyEasy to RidiculouslyHard; the generator deals only the middle three.
std::string skill_tier(const std::string& difficulty) {
    if (difficulty == "easy") return "Easy";
    if (difficulty == "hard") return "Hard";
    return "Medium";
}

// The check behind the reasonable option. persuade is what the generator deals and
// what 177 shipped sequences use; the other speech checks are honoured if a row ever
// names one, and anything else falls back to persuade rather than to a check the
// engine would not know.
std::string speech_check(const std::string& skill) {
    for (const char* known : {"persuade", "impress", "coerce", "dominate", "scholarship"}) {
        if (skill == known) return skill;
    }
    return "persuade";
}

}  // namespace

std::string emit_holder_dialogue(const std::string& modid,
                                 const Quest& raw,
                                 const Quest* next_quest) {
    const Quest quest = with_holder_lines(raw);
    auto next_key = [&](const std::string& field) {
        return xml_escape(quest_key(modid, next_quest->id, "gv_" + field));
    };
    auto next_line = [&](int depth, const std::string& who, const std::string& field, const std::string& words) {
        return talk_response(depth, who, next_key(field), words);
    };
    const bool has_holder_next = next_quest != nullptr &&
                                 ((quest.carries_word() && port_leads_on("", next_quest->after_how)) ||
                                  (quest.settles_on_truth() && port_leads_on("truth", next_quest->after_how)));
    const std::vector<std::string> next_cmds =
        has_holder_next ? quest_commands(*next_quest) : std::vector<std::string>{};
    const bool next_has_threat =
        has_holder_next && !next_quest->offer_threat.empty() && !next_quest->offer_threat_reply.empty();
    const bool next_has_abandon =
        has_holder_next && !next_quest->giver_offer_no.empty() && !next_quest->giver_offer_no_reply.empty() &&
        std::find(next_cmds.begin(), next_cmds.end(), "abandon") != next_cmds.end();
    // The other party in this graph is the holder, and target_gender is theirs. A
    // letter's receiver is not, and is spoken with it anyway until a gender is kept
    // for them.
    auto finish = [&](std::string xml) { return voiced_dialogue(std::move(xml), quest.target_gender, quest.target_soul); };
    const std::string node = holder_node(quest.id);
    const std::string role = xml_escape(holder_role(quest.id));
    const std::string hold = xml_escape(dialogue_hold_key(modid, "talk"));
    const std::string tier = skill_tier(quest.difficulty);
    auto key = [&](const char* field) {
        return xml_escape(quest_key(modid, quest.id, std::string("holder_") + field));
    };
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    // One spoken line. Text is the author's copy and StringName is what the player
    // reads; both carry the words, as every shipped file does. The camera is authored
    // per response (README, "The camera is authored, one shot at a time"): without the
    // CameraCommand the view stayed where it was for the holder's first reply (notes.md
    // 5 Oct 2026, Father Nicholas), so each line is framed on whoever says it, as the
    // held conversation's beats are.
    auto line = [&](int depth, const std::string& who, const char* field, const std::string& words) {
        return talk_response(depth, who, key(field), words);
    };
    auto prompt = [&](int depth, const char* field, const std::string& words) {
        return t(depth) + "<UiPrompt StringName=\"" + key(field) + "\" Text=\"" + xml_escape(words) +
               "\" />\r\n";
    };
    // Lua on the exit of a winning branch, which is where the item actually moves. The
    // sequence has ended by then, so the line has been said before the axe appears. The
    // handover port fires from the same branch, in the place the shipped sequences put
    // their Triggers: after the prompt, before the elements.
    auto gave = [&](const char* how) {
        return std::string("Moonshine.QuestHolderGave('") + quest.id + "', '" + how + "')";
    };
    // Lua on the exit of a sequence that moves nothing: a sync point. The door's exit is
    // the menu about to be drawn, a check's exit is the row taken, a lost check's branch
    // is the refusal, the way out is the way out. Each logs `BRIDGE quest stage <id> <what>`
    // (QuestStage), so a runner keys off the log where it used to key off a clock; the
    // branches that do move something log theirs from inside the function they call.
    auto stage = [&](const std::string& what) {
        return "Moonshine.QuestStage('" + quest.id + "', '" + what + "')";
    };
    auto emit_next_offer_dec = [&]() -> std::string {
        if (!has_holder_next) return std::string();
        std::string nx;
        const std::string n_accept = !next_quest->giver_accept.empty() ? next_quest->giver_accept : std::string("I'll help you.");
        const std::string n_agreed = !next_quest->giver_agreed.empty()
                                         ? next_quest->giver_agreed
                                         : (!next_quest->giver_offer_2.empty()
                                                ? next_quest->giver_offer_2
                                                : std::string("Thank you. Come back when it's done."));
        const std::string n_decline = (!next_quest->has_helper() && !next_quest->giver_decline_row.empty())
                                          ? next_quest->giver_decline_row
                                          : std::string("I'll think about it.");
        nx += t(6) + "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"next_offer_dec__c\">\r\n";
        nx += t(7) + "<Decision Name=\"next_offer_dec\">\r\n";
        nx += t(8) + "<Sequences>\r\n";
        if (!next_quest->giver_more.empty() && !next_quest->giver_more_reply.empty()) {
            nx += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"next_offer_dec\" Name=\"next_more\">\r\n";
            nx += t(10) + "<UiPrompt StringName=\"" + next_key("more") + "\" Text=\"" + xml_escape(next_quest->giver_more) + "\" />\r\n";
            nx += t(10) + "<Elements>\r\n";
            nx += next_line(11, "HENRY", "more", next_quest->giver_more);
            nx += next_line(11, role, "more_reply", next_quest->giver_more_reply);
            nx += t(10) + "</Elements>\r\n";
            nx += t(9) + "</Sequence>\r\n";
        }
        if (!next_quest->giver_more_2.empty() && !next_quest->giver_more_2_reply.empty()) {
            nx += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"next_offer_dec\" Name=\"next_more_2\">\r\n";
            nx += t(10) + "<UiPrompt StringName=\"" + next_key("more_2") + "\" Text=\"" + xml_escape(next_quest->giver_more_2) + "\" />\r\n";
            nx += t(10) + "<Elements>\r\n";
            nx += next_line(11, "HENRY", "more_2", next_quest->giver_more_2);
            nx += next_line(11, role, "more_2_reply", next_quest->giver_more_2_reply);
            nx += t(10) + "</Elements>\r\n";
            nx += t(9) + "</Sequence>\r\n";
        }
        if (!next_quest->giver_more_3.empty() && !next_quest->giver_more_3_reply.empty()) {
            nx += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"next_offer_dec\" Name=\"next_more_3\">\r\n";
            nx += t(10) + "<UiPrompt StringName=\"" + next_key("more_3") + "\" Text=\"" + xml_escape(next_quest->giver_more_3) + "\" />\r\n";
            nx += t(10) + "<Elements>\r\n";
            nx += next_line(11, "HENRY", "more_3", next_quest->giver_more_3);
            nx += next_line(11, role, "more_3_reply", next_quest->giver_more_3_reply);
            nx += t(10) + "</Elements>\r\n";
            nx += t(9) + "</Sequence>\r\n";
        }
        if (!next_quest->giver_refuse_lie.empty() && !next_quest->giver_refuse_lie_reply.empty()) {
            nx += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"next_offer_dec\" Name=\"next_refuse_lie\">\r\n";
            nx += t(10) + "<UiPrompt StringName=\"" + next_key("refuse_lie") + "\" Text=\"" + xml_escape(next_quest->giver_refuse_lie) + "\" />\r\n";
            nx += t(10) + "<Elements>\r\n";
            nx += next_line(11, "HENRY", "refuse_lie", next_quest->giver_refuse_lie);
            nx += next_line(11, role, "refuse_lie_reply", next_quest->giver_refuse_lie_reply);
            nx += t(10) + "</Elements>\r\n";
            nx += t(9) + "</Sequence>\r\n";
        }
        nx += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"next_accept\" ExitScript=\"Moonshine.QuestCommand('" +
              next_quest->id + "', 'accept', true)\">\r\n";
        nx += t(10) + "<UiPrompt StringName=\"" + next_key("accept") + "\" Text=\"" + xml_escape(n_accept) + "\" />\r\n";
        nx += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"next_accept\" />\r\n" + t(10) + "</Triggers>\r\n";
        nx += t(10) + "<Elements>\r\n";
        nx += next_line(11, "HENRY", "accept", n_accept);
        nx += next_line(11, role, "agreed", n_agreed);
        nx += t(10) + "</Elements>\r\n";
        nx += t(9) + "</Sequence>\r\n";
        if (!next_quest->giver_accept_warn.empty() && !next_quest->giver_accept_warn_reply.empty()) {
            nx += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"next_accept_warn\" ExitScript=\"Moonshine.QuestCommand('" +
                  next_quest->id + "', 'accept', true); Moonshine.QuestCommand('" + next_quest->id + "', 'warn', true)\">\r\n";
            nx += t(10) + "<UiPrompt StringName=\"" + next_key("accept_warn") + "\" Text=\"" + xml_escape(next_quest->giver_accept_warn) + "\" />\r\n";
            nx += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"next_accept\" />\r\n" + t(10) + "</Triggers>\r\n";
            nx += t(10) + "<Elements>\r\n";
            nx += next_line(11, "HENRY", "accept_warn", next_quest->giver_accept_warn);
            nx += next_line(11, role, "accept_warn_reply", next_quest->giver_accept_warn_reply);
            nx += t(10) + "</Elements>\r\n";
            nx += t(9) + "</Sequence>\r\n";
        }
        if (next_has_threat) {
            nx += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"next_offer_threat\" ExitScript=\"Moonshine.QuestCommand('" +
                  next_quest->id + "', 'accept', true); Moonshine.QuestCommand('" + next_quest->id + "', 'threaten', true)\">\r\n";
            nx += t(10) + "<UiPrompt StringName=\"" + next_key("offer_threat") + "\" Text=\"" + xml_escape(next_quest->offer_threat) + "\" />\r\n";
            nx += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"next_threaten\" />\r\n" + t(10) + "</Triggers>\r\n";
            nx += t(10) + "<Elements>\r\n";
            nx += next_line(11, "HENRY", "offer_threat", next_quest->offer_threat);
            nx += next_line(11, role, "offer_threat_reply", next_quest->offer_threat_reply);
            nx += t(10) + "</Elements>\r\n";
            nx += t(9) + "</Sequence>\r\n";
        }
        if (next_has_abandon) {
            nx += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"next_offer_no\" ExitScript=\"Moonshine.QuestCommand('" +
                  next_quest->id + "', 'accept', true); Moonshine.QuestCommand('" + next_quest->id + "', 'abandon', true)\">\r\n";
            nx += t(10) + "<UiPrompt StringName=\"" + next_key("offer_no") + "\" Text=\"" + xml_escape(next_quest->giver_offer_no) + "\" />\r\n";
            nx += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"next_abandon\" />\r\n" + t(10) + "</Triggers>\r\n";
            nx += t(10) + "<Elements>\r\n";
            nx += next_line(11, "HENRY", "offer_no", next_quest->giver_offer_no);
            nx += next_line(11, role, "offer_no_reply", next_quest->giver_offer_no_reply);
            nx += t(10) + "</Elements>\r\n";
            nx += t(9) + "</Sequence>\r\n";
        }
        nx += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"next_decline\">\r\n";
        nx += t(10) + "<UiPrompt StringName=\"" + next_key("decline") + "\" Text=\"" + xml_escape(n_decline) + "\" />\r\n";
        nx += t(10) + "<Elements>\r\n";
        nx += next_line(11, "HENRY", "decline", n_decline);
        if (!next_quest->has_helper() && !next_quest->giver_decline_reply.empty()) {
            nx += next_line(11, role, "decline_reply", next_quest->giver_decline_reply);
        }
        nx += t(10) + "</Elements>\r\n";
        nx += t(9) + "</Sequence>\r\n";
        nx += t(8) + "</Sequences>\r\n";
        nx += t(7) + "</Decision>\r\n";
        nx += t(6) + "</Sequence>\r\n";
        return nx;
    };
    // An ask with a bribe in it (gift_classes) does not end on the winning line: the holder
    // has pressed the hat and gloves on Henry with the truth, and Henry takes them or does
    // not. So each winning sequence ends in a Decision of two instead of EndDialogue, the
    // open sequence's shape, and its exit script (gave, the handover) has already run by the
    // time the menu is drawn -- the truth is told either way, as it is in the story. The
    // rows' exits are QuestGift: 'took' makes the classes in Henry's pocket, 'refused' is the
    // bucket of guts. Named by the branch they hang off, since a Decision's name is what a
    // GoTo finds it by and the menu has several winning branches.
    const bool has_gift_items = quest.is_ask() && !quest.gift_classes.empty();
    const bool has_hush_coin = quest.is_ask() && !quest.has_stakeout() && quest.bribe_groschen > 0 &&
                               !quest.holder_gift_take.empty() && !quest.holder_gift_refuse.empty();
    const bool bribed = has_gift_items || has_hush_coin;
    const std::string won_end = bribed ? "Decision" : "EndDialogue";
    auto gift_nest = [&](int depth, const std::string& branch) {
        if (!bribed) return std::string();
        auto took = [&](const char* how) {
            return std::string("Moonshine.QuestGift('") + quest.id + "', '" + how + "')";
        };
        std::string c;
        c += t(depth) + "<Decision Name=\"gift_" + branch + "\" Priority=\"General\">\r\n";
        c += t(depth + 1) + "<Sequences>\r\n";
        c += t(depth + 2) + "<Sequence EndType=\"EndDialogue\" Name=\"gift_" + branch + "_take\" ExitScript=\"" +
             took("took") + "\">\r\n";
        c += prompt(depth + 3, "gift_take", quest.holder_gift_take);
        c += t(depth + 3) + "<Elements>\r\n";
        c += line(depth + 4, "HENRY", "gift_take", quest.holder_gift_take);
        c += line(depth + 4, role, "gift_take_reply", quest.holder_gift_take_reply);
        c += t(depth + 3) + "</Elements>\r\n";
        c += t(depth + 2) + "</Sequence>\r\n";
        c += t(depth + 2) + "<Sequence EndType=\"EndDialogue\" Name=\"gift_" + branch + "_refuse\" ExitScript=\"" +
             took("refused") + "\">\r\n";
        c += prompt(depth + 3, "gift_refuse", quest.holder_gift_refuse);
        c += t(depth + 3) + "<Elements>\r\n";
        c += line(depth + 4, "HENRY", "gift_refuse", quest.holder_gift_refuse);
        c += line(depth + 4, role, "gift_refuse_reply", quest.holder_gift_refuse_reply);
        c += t(depth + 3) + "</Elements>\r\n";
        c += t(depth + 2) + "</Sequence>\r\n";
        c += t(depth + 1) + "</Sequences>\r\n";
        c += t(depth) + "</Decision>\r\n";
        return c;
    };

    std::string s = skald_header(modid);
    s += t(2) + "<FaderDialog Name=\"" + node + "\">\r\n";
    // In: whether the quest is Active and whether the thing has already gone. Out: that
    // it just went. Both Ins have to hold for the dialogue to be offered at all, which
    // is what makes the game's Talk prompt appear on the holder for exactly the stretch
    // of the errand and nothing either side of it.
    s += t(3) + "<Ports>\r\n";
    s += t(4) + "<Port Name=\"active\" Direction=\"In\" Type=\"bool\" />\r\n";
    s += t(4) + "<Port Name=\"handed\" Direction=\"In\" Type=\"bool\" />\r\n";
    s += t(4) + "<Port Name=\"handover\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    const bool seal_word = quest.is_deliver() && !quest.log_opened.empty() && !quest.receiver_hand_opened.empty();
    if (seal_word) s += t(4) + "<Port Name=\"opened\" Direction=\"In\" Type=\"bool\" />\r\n";
    // Whether Henry stands bare of armour (the graph's CheckEquipment; the look doors).
    if (quest.has_look()) s += t(4) + "<Port Name=\"bare\" Direction=\"In\" Type=\"bool\" />\r\n";
    if (quest.is_mind()) {
        for (int i = 1; i <= std::min(3, std::max(1, quest.count)); ++i) {
            s += t(4) + "<Port Name=\"check" + std::to_string(i) + "\" Direction=\"Out\" Type=\"trigger\" />\r\n";
        }
    }
    if (quest.is_ambush()) {
        s += t(4) + "<Port Name=\"directed\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    }
    // An unyielding holder's refusal: the row taken and Henry shown the door (the
    // objective's Updated line, the marker back on the giver).
    if (quest.is_unyielding()) {
        s += t(4) + "<Port Name=\"rebuffed\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    }
    // The truth settling the errand at the receiver (npcdb.hpp truth_settles): the truth
    // row's own port, the leg's plain complete, in place of the handover.
    if (quest.settles_on_truth()) {
        s += t(4) + "<Port Name=\"truth\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    }
    if (quest.has_dice_debtor()) {
        s += t(4) + "<Port Name=\"debt_named\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    }
    // Henry turned from the asking to the man behind it (npcdb.hpp holder_turn): the
    // `threatened` ending; and the errand given up to the one asked's face.
    if (quest.has_turn()) {
        s += t(4) + "<Port Name=\"turned\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    }
    if (quest.has_holder_abandon()) {
        s += t(4) + "<Port Name=\"abandoned\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    }
    // The bedside's denouncing: Henry walked out with nothing (the objective's Updated line,
    // the marker on the giver, who is to be told).
    if (quest.has_bedside()) {
        s += t(4) + "<Port Name=\"denounced\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    }
    if (has_holder_next) {
        s += t(4) + "<Port Name=\"next_accept\" Direction=\"Out\" Type=\"trigger\" />\r\n";
        if (next_has_threat) s += t(4) + "<Port Name=\"next_threaten\" Direction=\"Out\" Type=\"trigger\" />\r\n";
        if (next_has_abandon) s += t(4) + "<Port Name=\"next_abandon\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    }
    s += t(3) + "</Ports>\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (holder)") + "\" />\r\n";
    // A FaderDialog, so it is a conversation with a camera and a menu and not a bark,
    // and player-initiated, so the game puts a prompt on the soul for it. Greetings and
    // farewells off, as the held loop's are: with them on the game said "Farewell, good
    // sir" over the end of the menu in the soul's shipped voice, a different voice from the
    // one that had just been talking (notes.md 14 Oct 2026, Paul), so no bookends on any of
    // our menus (this one, the onward receiver's and the helper's).
    s += t(3) + kMenuDialogue;
    if (quest.has_follow()) {
        // The street written (has_follow): the root decision picks instead of asking. A
        // player-initiated dialogue presents its first decision as a menu of the entry
        // sequences whose conditions hold, with each sequence's prompt as the row -- one
        // row, Henry's opening line, which is the day door, the bedside and the denounced
        // door as the player has always seen them. On the night the holder has caught
        // Henry behind him the first line is the holder's, and the player saw a one-row
        // menu of Henry's answer before the holder had said a word (notes.md 25 Oct 2026).
        // So the root is Autoselected: the street's own sequence when the followed global
        // is up (and the catching not made), and otherwise one bare response and a GoTo to
        // the presented decision below, which holds the doors as before. The game's Talk
        // prompt reads the same conditions off the root, so it is offered exactly as it was.
        const std::string door_when = "Port('active') AND !Port('handed') AND gvar('" +
                                      xml_escape(talking_variable(modid)) + "')!=1";
        const std::string seen_var = xml_escape(quest_flag_variable(modid, quest.id, "seen"));
        const std::string followed_var = xml_escape(quest_flag_variable(modid, quest.id, "followed"));
        s += t(4) + "<Decision Name=\"dec1\" Autoselect=\"true\">\r\n";
        s += t(5) + "<Sequences>\r\n";
        s += t(6) + "<Sequence EntryCondition=\"" + door_when + " AND gvar('" + followed_var +
             "')==1 AND gvar('" + seen_var + "')!=1\" EndType=\"EndDialogue\" Name=\"open_followed\" ExitScript=\"" +
             stage("open followed") + "\">\r\n";
        s += prompt(7, "followed_reply", quest.holder_followed_reply);
        s += t(7) + "<Elements>\r\n";
        s += line(8, role, "followed", quest.holder_followed);
        s += line(8, "HENRY", "followed_reply", quest.holder_followed_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
        s += t(6) + "<Sequence EntryCondition=\"" + door_when + " AND (gvar('" + followed_var +
             "')!=1 OR gvar('" + seen_var + "')==1)\" EndType=\"GoTo\" GoToDecision=\"doors\" Name=\"to_doors\">\r\n";
        s += prompt(7, "open", quest.holder_open);
        s += t(7) + "<Elements>\r\n";
        s += t(8) + "<Response Role=\"HENRY\" />\r\n";
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
        s += t(6) + "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"doors__c\">\r\n";
        s += t(7) + "<Decision Name=\"doors\" Priority=\"General\">\r\n";
        s += t(8) + "<Sequences>\r\n";
    } else if (quest.has_stakeout() && !quest.holder_confront_excuse1.empty() &&
               !quest.holder_confront_key_call.empty() && !quest.holder_confront_excuse2.empty() &&
               !quest.holder_confront_sleep_call.empty()) {
        // Multi-round cellar stakeout: root Decision is Autoselect so Andrew's startled
        // greeting plays FIRST before any dialogue choice menu appears (same proven pattern
        // as has_follow above).
        s += t(4) + "<Decision Name=\"dec1\" Autoselect=\"true\">\r\n";
        s += t(5) + "<Sequences>\r\n";
    } else {
        s += t(4) + "<Decision Name=\"dec1\" Priority=\"General\">\r\n";
        s += t(5) + "<Sequences>\r\n";
    }
    if (quest.is_deliver()) {
        // The receiver of a letter has nothing to be talked out of, so the game's Talk on
        // him is the handover itself: Henry says who it is from, the receiver takes it,
        // the port fires and the exit script moves the letter from Henry's pocket to his.
        // One sequence and no menu -- the shipped menus are a nested Decision under an
        // opening exchange, and several sequences at the top are the quick-chat wheel,
        // not a menu -- so the leave lines the generator writes are not spoken here.
        // Under the same condition as the holder's door: the errand is on, the letter has
        // not gone, and our own held conversation is not up.
        // With a word written for a broken seal, the same exchange twice over: the one
        // offered when the page was opened on the way has the receiver's remark on it
        // between taking the letter and answering it. Same prompt, same port, same exit.
        auto hand_sequence = [&](const char* name, const std::string& when, bool remark) {
            const bool chain_word = has_holder_next && quest.carries_word();
            s += t(6) + "<Sequence EntryCondition=\"Port('active') AND !Port('handed')" + when + " AND gvar('" +
                 xml_escape(talking_variable(modid)) + "')!=1\" EndType=\"" +
                 std::string(chain_word ? "GoTo" : "EndDialogue") + "\"" +
                 (chain_word ? " GoToDecision=\"next_offer_dec\"" : "") + " Name=\"" + name + "\" "
                 "ExitScript=\"Moonshine.QuestDelivered('" + quest.id + "'" +
                 (chain_word ? ", nil, true" : "") + ")\">\r\n";
            s += prompt(7, "hand", quest.receiver_hand);
            s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"handover\" />\r\n" + t(7) + "</Triggers>\r\n";
            s += t(7) + "<Elements>\r\n";
            s += line(8, "HENRY", "hand", quest.receiver_hand);
            s += line(8, role, "hand_reply", quest.receiver_hand_reply);
            if (remark) s += line(8, role, "hand_opened", quest.receiver_hand_opened);
            // A receiver who reads it there and answers (a story's abbot laughing at the
            // question) has a third line; most have none and the sequence is the two.
            if (!quest.receiver_hand_read.empty()) {
                s += line(8, role, "hand_read", quest.receiver_hand_read);
            }
            if (chain_word) {
                const std::string n_off = !next_quest->giver_offer.empty()
                                              ? next_quest->giver_offer
                                              : (!next_quest->description.empty()
                                                     ? next_quest->description
                                                     : std::string("I could use a hand, if you have a moment."));
                s += next_line(8, role, "offer", n_off);
            }
            s += t(7) + "</Elements>\r\n";
            s += t(6) + "</Sequence>\r\n";
        };
        // The interrogation (In the Stocks' chalice, notes.md 9 Oct 2026): the door is the
        // same two lines, but the receiver's reply is a question and the sequence ends in a
        // menu rather than the handover. Every row of the menu is an answer that hands the
        // thing over and ends the talk -- the port fires and the exit script moves it, as
        // the plain hand row's does, with the how beside it (QuestDelivered's second
        // argument, kept in the store for the giver's answer and the journal's log). The
        // cover story is a question in its turn, with a nested menu of two; the dodges are
        // the holder menu's own checks (SkillCheckType, the tier), each branch an answer
        // that still hands over, since the thing is already in the receiver's sight. No
        // way out: Henry came to give it back, and he has.
        auto interrogation = [&]() {
            auto delivered = [&](const char* how, bool chained = false) {
                return std::string("Moonshine.QuestDelivered('") + quest.id + "', '" + how + "'" +
                       (chained ? ", true" : "") + ")";
            };
            // One answer: Henry's row, the receiver's reply, the handover and the end. The
            // truth's port is its own where the truth settles the errand (npcdb.hpp
            // truth_settles): the leg's plain complete, and no "Return to <giver>".
            auto answer = [&](int depth, const char* tag, const char* henry, const std::string& henry_words,
                              const char* reply, const std::string& reply_words, const char* how) {
                const bool settles = quest.settles_on_truth() && std::string(how) == "truth";
                const bool chain_truth = settles && has_holder_next;
                std::string c;
                c += t(depth) + "<Sequence EndType=\"" + std::string(chain_truth ? "GoTo" : "EndDialogue") + "\"" +
                     (chain_truth ? " GoToDecision=\"next_offer_dec\"" : "") +
                     " Name=\"" + std::string(tag) + "\" ExitScript=\"" + delivered(how, chain_truth) + "\">\r\n";
                c += prompt(depth + 1, henry, henry_words);
                c += t(depth + 1) + "<Triggers>\r\n" + t(depth + 2) + "<Port Name=\"" + (settles ? "truth" : "handover") +
                     "\" />\r\n" + t(depth + 1) + "</Triggers>\r\n";
                c += t(depth + 1) + "<Elements>\r\n";
                c += line(depth + 2, "HENRY", henry, henry_words);
                c += line(depth + 2, role, reply, reply_words);
                if (chain_truth) {
                    const std::string n_off = !next_quest->giver_offer.empty()
                                                  ? next_quest->giver_offer
                                                  : (!next_quest->description.empty()
                                                         ? next_quest->description
                                                         : std::string("I could use a hand, if you have a moment."));
                    c += next_line(depth + 2, role, "offer", n_off);
                }
                c += t(depth + 1) + "</Elements>\r\n";
                c += t(depth) + "</Sequence>\r\n";
                return c;
            };
            // A tale with the truth still open after it (npcdb.hpp has_late_truth; bugs.txt
            // 21 Nov 2026): the receiver's pushback, then a menu of two -- Henry comes clean
            // (the truth's answer, with all that follows from it) or stands by the tale
            // (the fibbed one). Without the late truth written, the tale is one answer.
            auto tale = [&](int depth, const char* tag, const char* henry, const std::string& henry_words,
                            const char* reply, const std::string& reply_words) {
                if (!quest.has_late_truth()) {
                    return answer(depth, tag, henry, henry_words, reply, reply_words, "fibbed");
                }
                std::string c;
                c += t(depth) + "<Sequence EndType=\"Decision\" Name=\"" + std::string(tag) + "\" ExitScript=\"" +
                     stage(std::string("row ") + tag) + "\">\r\n";
                c += prompt(depth + 1, henry, henry_words);
                c += t(depth + 1) + "<Elements>\r\n";
                c += line(depth + 2, "HENRY", henry, henry_words);
                c += line(depth + 2, role, reply, reply_words);
                c += t(depth + 1) + "</Elements>\r\n";
                c += t(depth + 1) + "<Decision Name=\"" + std::string(tag) + "_out\" Priority=\"General\">\r\n";
                c += t(depth + 2) + "<Sequences>\r\n";
                c += answer(depth + 3, (std::string(tag) + "_late").c_str(), "tell_late", quest.tell_late, "tell_late_reply",
                            quest.tell_late_reply, "truth");
                c += answer(depth + 3, (std::string(tag) + "_hold").c_str(), "tell_hold", quest.tell_hold, "tell_hold_reply",
                            quest.tell_hold_reply, "fibbed");
                c += t(depth + 2) + "</Sequences>\r\n";
                c += t(depth + 1) + "</Decision>\r\n";
                c += t(depth) + "</Sequence>\r\n";
                return c;
            };
            // A dodge: a check whose two branches both hand over, with their own hows.
            auto dodge = [&](int depth, const char* tag, const std::string& type, const char* henry,
                             const std::string& henry_words, const char* yes, const std::string& yes_words,
                             const char* no, const std::string& no_words) {
                std::string c;
                c += t(depth) + "<Sequence EndType=\"Decision\" SkillCheckType=\"" + type +
                     "\" Type=\"Skillcheck\" SkillCheck=\"" + tier + "\" Name=\"" + tag + "\" ExitScript=\"" +
                     stage(std::string("row ") + tag) + "\">\r\n";
                c += prompt(depth + 1, henry, henry_words);
                c += t(depth + 1) + "<Elements>\r\n";
                c += line(depth + 2, "HENRY", henry, henry_words);
                c += t(depth + 1) + "</Elements>\r\n";
                c += t(depth + 1) + "<Decision Name=\"" + std::string(tag) + "_out\" Priority=\"General\">\r\n";
                c += t(depth + 2) + "<Sequences>\r\n";
                for (const char* branch : {"yes", "no"}) {
                    const bool won = std::string(branch) == "yes";
                    c += t(depth + 3) + "<Sequence EndType=\"EndDialogue\" SkillcheckCondition=\"" +
                         (won ? "Success" : "Fail") + "\" Name=\"" + std::string(tag) + "_" + branch +
                         "\" ExitScript=\"" + delivered(won ? "evaded" : "caught") + "\">\r\n";
                    c += t(depth + 4) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) +
                         "\" />\r\n";
                    c += t(depth + 4) + "<Triggers>\r\n" + t(depth + 5) + "<Port Name=\"handover\" />\r\n" +
                         t(depth + 4) + "</Triggers>\r\n";
                    c += t(depth + 4) + "<Elements>\r\n";
                    c += line(depth + 5, role, won ? yes : no, won ? yes_words : no_words);
                    c += t(depth + 4) + "</Elements>\r\n";
                    c += t(depth + 3) + "</Sequence>\r\n";
                }
                c += t(depth + 2) + "</Sequences>\r\n";
                c += t(depth + 1) + "</Decision>\r\n";
                c += t(depth) + "</Sequence>\r\n";
                return c;
            };
            s += t(6) + "<Sequence EntryCondition=\"Port('active') AND !Port('handed') AND gvar('" +
                 xml_escape(talking_variable(modid)) + "')!=1\" EndType=\"Decision\" Name=\"hand\" ExitScript=\"" +
                 stage("open") + "\">\r\n";
            s += prompt(7, "hand", quest.receiver_hand);
            s += t(7) + "<Elements>\r\n";
            s += line(8, "HENRY", "hand", quest.receiver_hand);
            s += line(8, role, "hand_reply", quest.receiver_hand_reply);
            s += t(7) + "</Elements>\r\n";
            s += t(7) + "<Decision Name=\"menu\" Priority=\"General\">\r\n";
            s += t(8) + "<Sequences>\r\n";
            s += answer(9, "truth", "tell_truth", quest.tell_truth, "tell_truth_reply", quest.tell_truth_reply, "truth");
            const bool cover = !quest.tell_cover.empty() && !quest.tell_cover_reply.empty() &&
                               !quest.tell_named.empty() && !quest.tell_named_reply.empty() &&
                               !quest.tell_heard.empty() && !quest.tell_heard_reply.empty();
            if (cover) {
                s += t(9) + "<Sequence EndType=\"Decision\" Name=\"cover\" ExitScript=\"" + stage("row cover") + "\">\r\n";
                s += prompt(10, "tell_cover", quest.tell_cover);
                s += t(10) + "<Elements>\r\n";
                s += line(11, "HENRY", "tell_cover", quest.tell_cover);
                s += line(11, role, "tell_cover_reply", quest.tell_cover_reply);
                s += t(10) + "</Elements>\r\n";
                s += t(10) + "<Decision Name=\"cover_out\" Priority=\"General\">\r\n";
                s += t(11) + "<Sequences>\r\n";
                s += answer(12, "named", "tell_named", quest.tell_named, "tell_named_reply", quest.tell_named_reply, "pinned");
                s += answer(12, "heard", "tell_heard", quest.tell_heard, "tell_heard_reply", quest.tell_heard_reply, "covered");
                // The tales (notes.md 14 Oct 2026): a vision, and a story that sounds made
                // up. The receiver sees through both, takes the thing and ends the talk on a
                // word about lying to a priest; one how for the two, since the giver's
                // answer and the journal's line are the same for either.
                if (!quest.tell_vision.empty() && !quest.tell_vision_reply.empty()) {
                    s += tale(12, "vision", "tell_vision", quest.tell_vision, "tell_vision_reply", quest.tell_vision_reply);
                }
                if (!quest.tell_tale.empty() && !quest.tell_tale_reply.empty()) {
                    s += tale(12, "tale", "tell_tale", quest.tell_tale, "tell_tale_reply", quest.tell_tale_reply);
                }
                s += t(11) + "</Sequences>\r\n";
                s += t(10) + "</Decision>\r\n";
                s += t(9) + "</Sequence>\r\n";
            }
            if (!quest.tell_evade.empty() && !quest.tell_evade_yes.empty() && !quest.tell_evade_no.empty()) {
                s += dodge(9, "evade", speech_check(quest.skill), "tell_evade", quest.tell_evade, "tell_evade_yes",
                           quest.tell_evade_yes, "tell_evade_no", quest.tell_evade_no);
            }
            if (!quest.tell_threat.empty() && !quest.tell_threat_yes.empty() && !quest.tell_threat_no.empty() &&
                quest.target_gender != "female") {
                s += dodge(9, "threat", "dread", "tell_threat", quest.tell_threat, "tell_threat_yes",
                           quest.tell_threat_yes, "tell_threat_no", quest.tell_threat_no);
            }
            s += t(8) + "</Sequences>\r\n";
            s += t(7) + "</Decision>\r\n";
            s += t(6) + "</Sequence>\r\n";
        };
        // A dictated letter (npcdb.hpp, dictate; Words Must Not Fail): the receiver takes it
        // and reads it part by part, a remark on each as Henry wrote it, then his verdict.
        // Which remark and which verdict are the dialogue globals the Lua keeps from the
        // store's digits (QuestFlags: p1..p3 the outcomes, verdict 0 prayer / 1 cursed / 2
        // mocked), read by the entry conditions of Autoselected decisions the way the
        // mind's visits read its count. The door is the plain hand sequence, ending on a
        // GoTo into the first reading; each reading is a decision of one sequence per
        // outcome, each a GoTo on to the next, a part left out passing through on one bare
        // response (an empty Elements crashes the engine at the GoTo, as the hold loop's
        // comment records); the verdict's sequences fire the handover port and end the
        // talk through QuestDelivered with the how. The readings live in sequences the
        // root can never offer (EntryCondition="FALSE"), reached by name alone, as the
        // voiced bodies do. The voicing then splits every spoken sequence into its row and
        // body as usual; the conditions stay on the rows, the GoTos on the bodies.
        auto dictated = [&]() {
            auto var = [&](const char* flag) { return xml_escape(quest_flag_variable(modid, quest.id, flag)); };
            auto delivered = [&](const char* how) {
                return std::string("Moonshine.QuestDelivered('") + quest.id + "'" +
                       (how == nullptr ? std::string() : std::string(", '") + how + "'") + ")";
            };
            s += t(6) + "<Sequence EntryCondition=\"Port('active') AND !Port('handed') AND gvar('" +
                 xml_escape(talking_variable(modid)) + "')!=1\" EndType=\"GoTo\" GoToDecision=\"read1\" Name=\"hand\" "
                 "ExitScript=\"" + stage("open") + "\">\r\n";
            s += prompt(7, "hand", quest.receiver_hand);
            s += t(7) + "<Elements>\r\n";
            s += line(8, "HENRY", "hand", quest.receiver_hand);
            s += line(8, role, "hand_reply", quest.receiver_hand_reply);
            s += t(7) + "</Elements>\r\n";
            s += t(6) + "</Sequence>\r\n";
            for (int k = 0; k < Quest::kDictationParts; ++k) {
                const std::string n = std::to_string(k + 1);
                const std::string next = k + 1 < Quest::kDictationParts ? "read" + std::to_string(k + 2) : "verdict";
                s += t(6) + "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"read" + n + "_c\">\r\n";
                s += t(7) + "<Decision Name=\"read" + n + "\" Autoselect=\"true\">\r\n";
                s += t(8) + "<Sequences>\r\n";
                for (int outcome : quest.dictation_outcomes(k)) {
                    const std::string& words = quest.read_part[k][outcome];
                    const std::string field = "read_" + n + (outcome == 2 ? "_soft" : outcome == 3 ? "_over" : "");
                    s += t(9) + "<Sequence EntryCondition=\"gvar('" + var(("p" + n).c_str()) + "')==" +
                         std::to_string(outcome) + "\" EndType=\"GoTo\" GoToDecision=\"" + next + "\" Name=\"read" + n +
                         "_" + std::to_string(outcome) + "\">\r\n";
                    s += t(10) + "<Elements>\r\n";
                    if (outcome == 1 || words.empty()) {
                        s += t(11) + "<Response Role=\"" + role + "\" />\r\n";
                    } else {
                        s += line(11, role, field.c_str(), words);
                    }
                    s += t(10) + "</Elements>\r\n";
                    s += t(9) + "</Sequence>\r\n";
                }
                s += t(8) + "</Sequences>\r\n";
                s += t(7) + "</Decision>\r\n";
                s += t(6) + "</Sequence>\r\n";
            }
            s += t(6) + "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"verdict_c\">\r\n";
            s += t(7) + "<Decision Name=\"verdict\" Autoselect=\"true\">\r\n";
            s += t(8) + "<Sequences>\r\n";
            struct Verdict { int code; const char* name; const char* field; const std::string* words; const char* how; };
            const Verdict verdicts[] = {
                {0, "verdict_prayer", "verdict_prayer", &quest.verdict_prayer, nullptr},
                {1, "verdict_cursed", "verdict_cursed", &quest.verdict_cursed, "cursed"},
                {2, "verdict_mocked", "verdict_mocked", &quest.verdict_mocked, "mocked"},
            };
            for (const Verdict& v : verdicts) {
                s += t(9) + "<Sequence EntryCondition=\"gvar('" + var("verdict") + "')==" + std::to_string(v.code) +
                     "\" EndType=\"EndDialogue\" Name=\"" + v.name + "\" ExitScript=\"" + delivered(v.how) + "\">\r\n";
                s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"handover\" />\r\n" + t(10) + "</Triggers>\r\n";
                s += t(10) + "<Elements>\r\n";
                s += line(11, role, v.field, *v.words);
                s += t(10) + "</Elements>\r\n";
                s += t(9) + "</Sequence>\r\n";
            }
            s += t(8) + "</Sequences>\r\n";
            s += t(7) + "</Decision>\r\n";
            s += t(6) + "</Sequence>\r\n";
        };
        const bool has_deliver_bribe =
            quest.bribe_groschen > 0 && !quest.holder_bribe.empty() && !quest.holder_bribe_reply.empty();
        const std::string deliver_bribed_var =
            xml_escape(quest_flag_variable(modid, quest.id, "deliver_bribed"));
        if (quest.has_dictation()) {
            dictated();
        } else if (quest.has_interrogation()) {
            interrogation();
        } else if (has_deliver_bribe) {
            const std::string honest_prompt = !quest.holder_gift_refuse.empty()
                                                  ? quest.holder_gift_refuse
                                                  : std::string("No. You were meant to have this, and I'll say it was delivered.");
            const std::string honest_reply = !quest.holder_gift_refuse_reply.empty()
                                                 ? quest.holder_gift_refuse_reply
                                                 : (!quest.receiver_hand_read.empty()
                                                        ? quest.receiver_hand_read
                                                        : std::string("Very well. Leave it with me, then."));
            s += t(6) + "<Sequence EntryCondition=\"Port('active') AND !Port('handed') AND gvar('" +
                 deliver_bribed_var + "')!=1 AND gvar('" + xml_escape(talking_variable(modid)) +
                 "')!=1\" EndType=\"Decision\" Name=\"hand\" ExitScript=\"" + stage("open") + "\">\r\n";
            s += prompt(7, "hand", quest.receiver_hand);
            s += t(7) + "<Elements>\r\n";
            s += line(8, "HENRY", "hand", quest.receiver_hand);
            s += line(8, role, "hand_reply", quest.receiver_hand_reply);
            s += t(7) + "</Elements>\r\n";
            s += t(7) + "<Decision Name=\"deliver_bribe_dec\" Priority=\"General\">\r\n";
            s += t(8) + "<Sequences>\r\n";
            s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"deliver_honest\" ExitScript=\"Moonshine.QuestDelivered('" +
                 quest.id + "')\">\r\n";
            s += prompt(10, "gift_refuse", honest_prompt);
            s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"handover\" />\r\n" + t(10) + "</Triggers>\r\n";
            s += t(10) + "<Elements>\r\n";
            s += line(11, "HENRY", "gift_refuse", honest_prompt);
            s += line(11, role, "gift_refuse_reply", honest_reply);
            s += t(10) + "</Elements>\r\n";
            s += t(9) + "</Sequence>\r\n";
            s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"deliver_bribe\" ExitScript=\"Moonshine.QuestBribedDeliver('" +
                 quest.id + "')\">\r\n";
            s += prompt(10, "bribe", quest.holder_bribe);
            s += t(10) + "<Elements>\r\n";
            s += line(11, "HENRY", "bribe", quest.holder_bribe);
            s += line(11, role, "bribe_reply", quest.holder_bribe_reply);
            s += t(10) + "</Elements>\r\n";
            s += t(9) + "</Sequence>\r\n";
            s += t(8) + "</Sequences>\r\n";
            s += t(7) + "</Decision>\r\n";
            s += t(6) + "</Sequence>\r\n";
        } else if (seal_word) {
            hand_sequence("hand", " AND !Port('opened')", false);
            hand_sequence("hand_opened", " AND Port('opened')", true);
        } else {
            hand_sequence("hand", "", false);
        }
        s += emit_next_offer_dec();
        s += t(5) + "</Sequences>\r\n";
        s += t(4) + "</Decision>\r\n";
        s += t(3) + "</Dialogue>\r\n";
        s += t(2) + "</FaderDialog>\r\n";
        s += "\t</Skald>\r\n";
        s += "</Database>\r\n";
        return finish(s);
    }
    if (quest.is_mind()) {
        // The one looked in on. No door and no menu: each visit is one sequence, offered
        // while the errand is on, the count is not done (handed) and the visit is due -- the
        // Lua keeps two globals from the store and the game's clock: how many visits are
        // made (checksVar) and whether the next is due (dueVar). Each fires its own Out port,
        // which the quest graph wires to the objective's Updated log for that visit; the last
        // fires handover too, which closes this dialogue for good. Too soon after the last,
        // the early sequence is the one on offer, and it counts for nothing. Each visit's
        // exit script tells the store (QuestChecked), which is what moves the count on.
        const std::string checks = xml_escape(quest_flag_variable(modid, quest.id, "checks"));
        const std::string due = xml_escape(quest_flag_variable(modid, quest.id, "due"));
        const std::string door = "Port('active') AND !Port('handed') AND gvar('" +
                                 xml_escape(talking_variable(modid)) + "')!=1";
        const int visits = std::min(3, std::max(1, quest.count));
        for (int i = 0; i < visits; ++i) {
            const std::string n = std::to_string(i + 1);
            const std::string reply = ("check_reply_" + n);
            s += t(6) + "<Sequence EntryCondition=\"" + door + " AND gvar('" + checks + "')==" +
                 std::to_string(i) + " AND gvar('" + due + "')==1\" EndType=\"EndDialogue\" Name=\"check" + n +
                 "\" ExitScript=\"Moonshine.QuestChecked('" + quest.id + "')\">\r\n";
            s += prompt(7, "check", quest.target_check);
            s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"check" + n + "\" />\r\n";
            if (i + 1 == visits) s += t(8) + "<Port Name=\"handover\" />\r\n";
            s += t(7) + "</Triggers>\r\n";
            s += t(7) + "<Elements>\r\n";
            s += line(8, "HENRY", "check", quest.target_check);
            s += line(8, role, reply.c_str(), quest.target_check_reply[i]);
            s += t(7) + "</Elements>\r\n";
            s += t(6) + "</Sequence>\r\n";
        }
        s += t(6) + "<Sequence EntryCondition=\"" + door + " AND gvar('" + due + "')!=1\" "
                    "EndType=\"EndDialogue\" Name=\"early\" ExitScript=\"" + stage("early") + "\">\r\n";
        s += prompt(7, "early", quest.target_early);
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "early", quest.target_early);
        s += line(8, role, "early_reply", quest.target_early_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
        s += t(5) + "</Sequences>\r\n";
        s += t(4) + "</Decision>\r\n";
        s += t(3) + "</Dialogue>\r\n";
        s += t(2) + "</FaderDialog>\r\n";
        s += "\t</Skald>\r\n";
        s += "</Database>\r\n";
        return finish(s);
    }
    if (quest.is_ambush()) {
        // The one who knows the way, in three stages, the mind's shape: one sequence each,
        // gated on a global the Lua keeps from the store (0 before, 1 directed, 2 ambushed).
        // The first is the false way: its Out port writes the journal, and its exit script
        // (QuestDirected) makes the directions in Henry's pocket and moves the store on. The
        // second is Henry back too soon, and counts for nothing. The third, after the fight,
        // is the true way: the handover port (the journal's Told, the marker back on the
        // giver), which closes this dialogue for good.
        const std::string stage_var = xml_escape(quest_flag_variable(modid, quest.id, "stage"));
        const std::string door = "Port('active') AND !Port('handed') AND gvar('" +
                                 xml_escape(talking_variable(modid)) + "')!=1";
        s += t(6) + "<Sequence EntryCondition=\"" + door + " AND gvar('" + stage_var + "')==0\" "
                    "EndType=\"EndDialogue\" Name=\"direct\" ExitScript=\"Moonshine.QuestDirected('" + quest.id + "')\">\r\n";
        s += prompt(7, "direct", quest.target_direct);
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"directed\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "direct", quest.target_direct);
        s += line(8, role, "direct_reply", quest.target_direct_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
        s += t(6) + "<Sequence EntryCondition=\"" + door + " AND gvar('" + stage_var + "')==1\" "
                    "EndType=\"EndDialogue\" Name=\"early\" ExitScript=\"" + stage("early") + "\">\r\n";
        s += prompt(7, "early", quest.target_early);
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "early", quest.target_early);
        s += line(8, role, "early_reply", quest.target_early_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
        s += t(6) + "<Sequence EntryCondition=\"" + door + " AND gvar('" + stage_var + "')==2\" "
                    "EndType=\"EndDialogue\" Name=\"truth\" ExitScript=\"" + gave("truth") + "\">\r\n";
        s += prompt(7, "truth", quest.target_truth);
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"handover\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "truth", quest.target_truth);
        s += line(8, role, "truth_reply", quest.target_truth_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
        s += t(5) + "</Sequences>\r\n";
        s += t(4) + "</Decision>\r\n";
        s += t(3) + "</Dialogue>\r\n";
        s += t(2) + "</FaderDialog>\r\n";
        s += "\t</Skald>\r\n";
        s += "</Database>\r\n";
        return finish(s);
    }
    if (quest.is_buy()) {
        // The one with the price: the door (Henry says who sent him, the holder names the
        // terms) and a menu of two -- the pay row, offered only while Henry has both the
        // giver's thing (a global the Lua keeps from his inventory) and the sum, and the way
        // out. No argument and no threat: the terms are the terms. The pay row's exit script
        // moves the thing and the money to the holder and the charm to Henry (QuestHolderGave,
        // 'pay', which the Lua reads with the buy's extra step).
        const std::string carry = xml_escape(quest_flag_variable(modid, quest.id, "carry"));
        s += t(6) + "<Sequence EntryCondition=\"Port('active') AND !Port('handed') AND gvar('" +
             xml_escape(talking_variable(modid)) + "')!=1\" EndType=\"Decision\" Name=\"open\" ExitScript=\"" +
             stage("open") + "\">\r\n";
        s += prompt(7, "open", quest.holder_open);
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "open", quest.holder_open);
        s += line(8, role, "refuse", quest.holder_refuse);
        s += t(7) + "</Elements>\r\n";
        s += t(7) + "<Decision Name=\"menu\" Priority=\"General\">\r\n";
        s += t(8) + "<Sequences>\r\n";
        if (!raw.holder_threaten.empty() && !raw.holder_threaten_yes.empty() &&
            !raw.holder_threaten_no.empty() && quest.target_gender != "female") {
            s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"Decision\" "
                        "SkillCheckType=\"dread\" Type=\"Skillcheck\" SkillCheck=\"" + tier +
                 "\" Name=\"threaten\" ExitScript=\"" + stage("row threaten") + "\">\r\n";
            s += prompt(10, "threaten", quest.holder_threaten);
            s += t(10) + "<Elements>\r\n";
            s += line(11, "HENRY", "threaten", quest.holder_threaten);
            s += t(10) + "</Elements>\r\n";
            s += t(10) + "<Decision Name=\"threaten_out\" Priority=\"General\">\r\n";
            s += t(11) + "<Sequences>\r\n";
            s += t(12) + "<Sequence EndType=\"EndDialogue\" SkillcheckCondition=\"Success\" Name=\"threaten_yes\" ExitScript=\"" +
                 gave("threaten") + "\">\r\n";
            s += t(13) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) + "\" />\r\n";
            s += t(13) + "<Triggers>\r\n" + t(14) + "<Port Name=\"handover\" />\r\n" + t(13) + "</Triggers>\r\n";
            s += t(13) + "<Elements>\r\n";
            s += line(14, role, "threaten_yes", quest.holder_threaten_yes);
            s += t(13) + "</Elements>\r\n";
            s += t(12) + "</Sequence>\r\n";
            s += t(12) + "<Sequence EndType=\"GoTo\" GoToDecision=\"menu\" SkillcheckCondition=\"Fail\" Name=\"threaten_no\" ExitScript=\"" +
                 stage("refused threaten") + "\">\r\n";
            s += t(13) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) + "\" />\r\n";
            s += t(13) + "<Elements>\r\n";
            s += line(14, role, "threaten_no", quest.holder_threaten_no);
            s += t(13) + "</Elements>\r\n";
            s += t(12) + "</Sequence>\r\n";
            s += t(11) + "</Sequences>\r\n";
            s += t(10) + "</Decision>\r\n";
            s += t(9) + "</Sequence>\r\n";
        }
        s += t(9) + "<Sequence EntryCondition=\"gvar('" + carry + "')==1 AND GetActorMoney()[0] &gt;= " +
             std::to_string(quest.pay_groschen) + "\" EndType=\"EndDialogue\" Name=\"pay\" ExitScript=\"" +
             gave("pay") + "\">\r\n";
        s += prompt(10, "pay", quest.holder_pay);
        s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"handover\" />\r\n" + t(10) + "</Triggers>\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "pay", quest.holder_pay);
        s += line(11, role, "pay_yes", quest.holder_pay_yes);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
        s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"leave\" ExitScript=\"" + stage("row leave") + "\">\r\n";
        s += prompt(10, "leave", quest.holder_leave);
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "leave", quest.holder_leave);
        s += line(11, role, "leave_reply", quest.holder_leave_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
        s += t(8) + "</Sequences>\r\n";
        s += t(7) + "</Decision>\r\n";
        s += t(6) + "</Sequence>\r\n";
        s += t(5) + "</Sequences>\r\n";
        s += t(4) + "</Decision>\r\n";
        s += t(3) + "</Dialogue>\r\n";
        s += t(2) + "</FaderDialog>\r\n";
        s += "\t</Skald>\r\n";
        s += "</Database>\r\n";
        return finish(s);
    }
    // The one way in. Henry says what he came about and the holder makes an excuse,
    // and then the menu. No ThisSequenceUsed here: the player can come back and try
    // again, and it is the branches below that are spent, not the door.
    //
    // Shut while the held conversation is up. The first live run had the engine offer
    // our Start a conversation on the holder (CanTalk had not yet caught up with a role
    // granted the same frame), and RequestDialog then had two enterable dialogues on the
    // soul and started this one, with the model's words streaming over a menu the app
    // knew nothing about. With the talking global in the condition, this dialogue is
    // never a candidate for a request made on our account; the base menu reads CanTalk
    // with the global down, so the prompt it puts up is unaffected.
    // With the bedside written (has_bedside), this day door is only his until he is caught:
    // from the catching, the Talk opens on the bedside below instead, and after a
    // denouncing on a word of his own.
    const std::string door_when = "Port('active') AND !Port('handed') AND gvar('" +
                                  xml_escape(talking_variable(modid)) + "')!=1";
    const std::string seen_var = xml_escape(quest_flag_variable(modid, quest.id, "seen"));
    const std::string denounced_var = xml_escape(quest_flag_variable(modid, quest.id, "denounced"));
    const std::string followed_var = xml_escape(quest_flag_variable(modid, quest.id, "followed"));
    // With the street written (has_follow), the day door is shut for the night he has
    // caught Henry behind him: his Talk opens on his own line instead (open_followed).
    // And shut while the duel offered at this door is taken up and not yet fought
    // (has_door_duel; the duel_taken global, QuestFlags; bugs.txt 23 Nov 2026): with his
    // Talk up the game offers it in place of ours, and the duel's own conversation -- the
    // carry to the yard, the wait for dark -- is the app's, on the giver's side of the
    // duel. He has said his piece at the door; the chalice goes on by the house-girl and
    // the chest. Fought, his door opens again as it was.
    // And an unyielding holder's door shut once he has shown Henry it (the rebuffed global,
    // QuestFlags; bugs.txt 23 Nov 2026: "Paul's first conversation doesn't remove the Talk
    // option once you complete it"): his refusals are said in the one conversation -- each
    // row's refusal brings the menu back with that row gone, so the threat and the duel it
    // offers are there after the plea -- and after it the game's Talk is the app's again.
    const std::string duel_taken_var = xml_escape(quest_flag_variable(modid, quest.id, "duel_taken"));
    const std::string rebuffed_var = xml_escape(quest_flag_variable(modid, quest.id, "rebuffed"));
    const std::string open_when = door_when +
                                  (quest.has_bedside() ? " AND gvar('" + seen_var + "')!=1" : "") +
                                  (quest.has_follow() ? " AND gvar('" + followed_var + "')!=1" : "") +
                                  (quest.has_door_duel() ? " AND gvar('" + duel_taken_var + "')!=1" : "") +
                                  (quest.is_unyielding() ? " AND gvar('" + rebuffed_var + "')!=1" : "");
    // His first excuse cut to Henry's look (npcdb.hpp has_look; bugs.txt 22 Nov 2026): a
    // door for the soldier boy when armour is on him (the graph's `bare` port, from
    // I_Soul::CheckEquipment over the game's own five armour slots; emit.hpp), one for the
    // fop when he is bare of it and well dressed (the quest's look global, the Lua's
    // WatchHenryLook: 1 on his charisma), Henry's same line and the holder's own, going on
    // to the one menu by name (GoTo, as a failed check comes back to it), and the plain
    // door below for every other look.
    std::string look_when;
    if (quest.has_look()) {
        const std::string look_var = xml_escape(quest_flag_variable(modid, quest.id, "look"));
        auto look_door = [&](const char* tag, const std::string& when, const char* field, const std::string& words) {
            if (words.empty()) return;
            s += t(6) + "<Sequence EntryCondition=\"" + open_when + " AND " + when +
                 "\" EndType=\"GoTo\" GoToDecision=\"menu\" Name=\"" + tag +
                 "\" ExitScript=\"" + stage("open") + "\">\r\n";
            s += prompt(7, "open", quest.holder_open);
            s += t(7) + "<Elements>\r\n";
            s += line(8, "HENRY", "open", quest.holder_open);
            s += line(8, role, field, words);
            s += t(7) + "</Elements>\r\n";
            s += t(6) + "</Sequence>\r\n";
        };
        const bool soldier = !quest.holder_refuse_soldier.empty();
        look_door("open_soldier", "!Port('bare')", "refuse_soldier", quest.holder_refuse_soldier);
        look_door("open_fop", std::string(soldier ? "Port('bare') AND " : "") + "gvar('" + look_var + "')==1",
                  "refuse_fop", quest.holder_refuse_fop);
        if (soldier) look_when += " AND Port('bare')";
        if (!quest.holder_refuse_fop.empty()) look_when += " AND gvar('" + look_var + "')!=1";
    }
    if (quest.has_stakeout()) {
        const std::string caught_var = xml_escape(quest_flag_variable(modid, quest.id, "caught"));
        const std::string silver_var = xml_escape(quest_flag_variable(modid, quest.id, "silver"));
        if (quest.stakeout_chair.empty()) {
            s += t(6) + "<Sequence EntryCondition=\"" + open_when + " AND gvar('" + caught_var + "')!=1" +
                 "\" EndType=\"EndDialogue\" Name=\"open\" ExitScript=\"Moonshine.StakeoutDenied('" +
                 xml_escape(quest.id) + "')\">\r\n";
            s += prompt(7, "open", quest.holder_open);
            s += t(7) + "<Elements>\r\n";
            s += line(8, "HENRY", "open", quest.holder_open);
            s += line(8, role, "refuse", quest.holder_refuse);
            s += t(7) + "</Elements>\r\n";
            s += t(6) + "</Sequence>\r\n";
        }
        const std::string& w_unbroken_reply = !quest.holder_watch_reply_unbroken.empty()
                                                  ? quest.holder_watch_reply_unbroken
                                                  : quest.holder_watch_reply;
        const char* w_unbroken_reply_field = !quest.holder_watch_reply_unbroken.empty()
                                                 ? "watch_reply_unbroken"
                                                 : "watch_reply";
        const std::string confessed_exit = "Moonshine.StateQuest('" + xml_escape(quest.id) + "', 'confessed')";
        auto emit_res_menu = [&](int d, const std::string& pfx) -> std::string {
            std::string r;
            r += t(d) + "<Decision Name=\"" + pfx + "_res\" Priority=\"General\">\r\n";
            r += t(d + 1) + "<Sequences>\r\n";
            if (!quest.holder_watch.empty()) {
                r += t(d + 2) + "<Sequence EndType=\"EndDialogue\" Name=\"" + pfx + "_watch\" ExitScript=\"" + gave("watch") + "\">\r\n";
                r += prompt(d + 3, "watch", quest.holder_watch);
                r += t(d + 3) + "<Triggers>\r\n" + t(d + 4) + "<Port Name=\"handover\" />\r\n" + t(d + 3) + "</Triggers>\r\n";
                r += t(d + 3) + "<Elements>\r\n";
                r += line(d + 4, "HENRY", "watch", quest.holder_watch);
                r += line(d + 4, role, "watch_reply", quest.holder_watch_reply);
                r += t(d + 3) + "</Elements>\r\n";
                r += t(d + 2) + "</Sequence>\r\n";
            }
            if (!quest.holder_report.empty()) {
                r += t(d + 2) + "<Sequence EndType=\"EndDialogue\" Name=\"" + pfx + "_report\" ExitScript=\"" + gave("report") + "\">\r\n";
                r += prompt(d + 3, "report", quest.holder_report);
                r += t(d + 3) + "<Triggers>\r\n" + t(d + 4) + "<Port Name=\"handover\" />\r\n" + t(d + 3) + "</Triggers>\r\n";
                r += t(d + 3) + "<Elements>\r\n";
                r += line(d + 4, "HENRY", "report", quest.holder_report);
                r += line(d + 4, role, "report_reply", quest.holder_report_reply);
                r += t(d + 3) + "</Elements>\r\n";
                r += t(d + 2) + "</Sequence>\r\n";
            }
            if (!quest.holder_bribe.empty()) {
                r += t(d + 2) + "<Sequence EndType=\"EndDialogue\" Name=\"" + pfx + "_bribe\" ExitScript=\"" + gave("bribe") + "\">\r\n";
                r += prompt(d + 3, "bribe", quest.holder_bribe);
                r += t(d + 3) + "<Triggers>\r\n" + t(d + 4) + "<Port Name=\"handover\" />\r\n" + t(d + 3) + "</Triggers>\r\n";
                r += t(d + 3) + "<Elements>\r\n";
                r += line(d + 4, "HENRY", "bribe", quest.holder_bribe);
                r += line(d + 4, role, "bribe_reply", quest.holder_bribe_reply);
                r += t(d + 3) + "</Elements>\r\n";
                r += t(d + 2) + "</Sequence>\r\n";
            }
            r += t(d + 1) + "</Sequences>\r\n";
            r += t(d) + "</Decision>\r\n";
            return r;
        };
        auto emit_silver_seq = [&](int d, const std::string& seq_name, const char* hfield, const std::string& htext, const std::string& pfx) -> std::string {
            std::string r;
            r += t(d) + "<Sequence EntryCondition=\"gvar('" + silver_var + "')==1\" EndType=\"Decision\" Name=\"" + seq_name + "\" ExitScript=\"" + confessed_exit + "\">\r\n";
            r += prompt(d + 1, hfield, htext);
            r += t(d + 1) + "<Elements>\r\n";
            r += line(d + 2, "HENRY", hfield, htext);
            r += line(d + 2, role, "confront_silver_reply", quest.holder_confront_silver_reply.empty() ? quest.holder_confront_yes : quest.holder_confront_silver_reply);
            r += t(d + 1) + "</Elements>\r\n";
            r += emit_res_menu(d + 1, pfx);
            r += t(d) + "</Sequence>\r\n";
            return r;
        };
        if (!quest.holder_confront_excuse1.empty() && !quest.holder_confront_key_call.empty() &&
            !quest.holder_confront_excuse2.empty() && !quest.holder_confront_sleep_call.empty()) {
            // Multi-round cellar interrogation: root Decision has Autoselect="true" so
            // Andrew's startled greeting plays FIRST before any menu appears. Every round
            // offers multiple choices for Henry; silver-smuggling accusations are strictly
            // gated on gvar('<silver_var>')==1 (player found the hidden silver sack!).
            s += t(6) + "<Sequence EntryCondition=\"" + open_when + " AND gvar('" + caught_var + "')==1" +
                 "\" EndType=\"Decision\" Name=\"confront_greet\" ExitScript=\"" + stage("confront_greet") + "\">\r\n";
            s += prompt(7, "confront", quest.holder_confront);
            s += t(7) + "<Elements>\r\n";
            if (!quest.holder_confront_open.empty()) {
                s += line(8, role, "confront_open", quest.holder_confront_open);
            }
            s += t(7) + "</Elements>\r\n";
            s += t(7) + "<Decision Name=\"round1\" Priority=\"General\">\r\n";
            s += t(8) + "<Sequences>\r\n";
            // Round 1, Option 1: press on the cellar noises -> lost miner excuse -> round2
            s += t(9) + "<Sequence EndType=\"Decision\" Name=\"confront\" ExitScript=\"" + stage("confront") + "\">\r\n";
            s += prompt(10, "confront", quest.holder_confront);
            s += t(10) + "<Elements>\r\n";
            s += line(11, "HENRY", "confront", quest.holder_confront);
            s += line(11, role, "confront_excuse1", quest.holder_confront_excuse1);
            s += t(10) + "</Elements>\r\n";
            s += t(10) + "<Decision Name=\"round2\" Priority=\"General\">\r\n";
            s += t(11) + "<Sequences>\r\n";
            // Round 2, Option 1: call out the key -> sleeping excuse -> round3
            s += t(12) + "<Sequence EndType=\"Decision\" Name=\"key_call\" ExitScript=\"" + stage("key_call") + "\">\r\n";
            s += prompt(13, "confront_key_call", quest.holder_confront_key_call);
            s += t(13) + "<Elements>\r\n";
            s += line(14, "HENRY", "confront_key_call", quest.holder_confront_key_call);
            s += line(14, role, "confront_excuse2", quest.holder_confront_excuse2);
            s += t(13) + "</Elements>\r\n";
            s += t(13) + "<Decision Name=\"round3\" Priority=\"General\">\r\n";
            s += t(14) + "<Sequences>\r\n";
            // Round 3, Option 1: call out no bedding -> runs out of excuses -> interrogate_menu
            s += t(15) + "<Sequence EndType=\"Decision\" Name=\"sleep_call\" ExitScript=\"" + stage("sleep_call") + "\">\r\n";
            s += prompt(16, "confront_sleep_call", quest.holder_confront_sleep_call);
            s += t(16) + "<Elements>\r\n";
            s += line(17, "HENRY", "confront_sleep_call", quest.holder_confront_sleep_call);
            if (!quest.holder_confront_excuse3.empty()) {
                s += line(17, role, "confront_excuse3", quest.holder_confront_excuse3);
            }
            s += t(16) + "</Elements>\r\n";
            s += t(16) + "<Decision Name=\"interrogate_menu\" Priority=\"General\">\r\n";
            s += t(17) + "<Sequences>\r\n";
            // Round 4: Hard Persuade -> full confession -> resolution menu
            if (!quest.holder_persuade.empty()) {
                s += t(18) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"Decision\" "
                             "SkillCheckType=\"speech\" Type=\"Skillcheck\" SkillCheck=\"Hard\" Name=\"sp_persuade\" "
                             "ExitScript=\"" + stage("row sp_persuade") + "\">\r\n";
                s += prompt(19, "persuade", quest.holder_persuade);
                s += t(19) + "<Elements>\r\n";
                s += line(20, "HENRY", "persuade", quest.holder_persuade);
                s += t(19) + "</Elements>\r\n";
                s += t(19) + "<Decision Name=\"sp_persuade_out\" Priority=\"General\">\r\n";
                s += t(20) + "<Sequences>\r\n";
                s += t(21) + "<Sequence EndType=\"Decision\" SkillcheckCondition=\"Success\" Name=\"sp_persuade_yes\" ExitScript=\"" + confessed_exit + "\">\r\n";
                s += t(22) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) + "\" />\r\n";
                s += t(22) + "<Elements>\r\n";
                s += line(23, role, "confront_yes", quest.holder_confront_yes);
                s += t(22) + "</Elements>\r\n";
                s += emit_res_menu(22, "p");
                s += t(21) + "</Sequence>\r\n";
                s += t(21) + "<Sequence EndType=\"GoTo\" GoToDecision=\"interrogate_menu\" SkillcheckCondition=\"Fail\" Name=\"sp_persuade_no\" ExitScript=\"" + stage("sp_persuade_no") + "\">\r\n";
                s += t(22) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) + "\" />\r\n";
                s += t(22) + "<Elements>\r\n";
                s += line(23, role, "persuade_no", quest.holder_persuade_no);
                s += t(22) + "</Elements>\r\n";
                s += t(21) + "</Sequence>\r\n";
                s += t(20) + "</Sequences>\r\n";
                s += t(19) + "</Decision>\r\n";
                s += t(18) + "</Sequence>\r\n";
            }
            // Round 4: Hard Threaten -> full confession -> resolution menu
            if (!quest.holder_threaten.empty()) {
                s += t(18) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"Decision\" "
                             "SkillCheckType=\"dread\" Type=\"Skillcheck\" SkillCheck=\"Hard\" Name=\"sp_threaten\" "
                             "ExitScript=\"" + stage("row sp_threaten") + "\">\r\n";
                s += prompt(19, "threaten", quest.holder_threaten);
                s += t(19) + "<Elements>\r\n";
                s += line(20, "HENRY", "threaten", quest.holder_threaten);
                s += t(19) + "</Elements>\r\n";
                s += t(19) + "<Decision Name=\"sp_threaten_out\" Priority=\"General\">\r\n";
                s += t(20) + "<Sequences>\r\n";
                s += t(21) + "<Sequence EndType=\"Decision\" SkillcheckCondition=\"Success\" Name=\"sp_threaten_yes\" ExitScript=\"" + confessed_exit + "\">\r\n";
                s += t(22) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) + "\" />\r\n";
                s += t(22) + "<Elements>\r\n";
                s += line(23, role, "threaten_yes", quest.holder_threaten_yes.empty() ? quest.holder_confront_yes : quest.holder_threaten_yes);
                s += t(22) + "</Elements>\r\n";
                s += emit_res_menu(22, "t");
                s += t(21) + "</Sequence>\r\n";
                s += t(21) + "<Sequence EndType=\"GoTo\" GoToDecision=\"interrogate_menu\" SkillcheckCondition=\"Fail\" Name=\"sp_threaten_no\" ExitScript=\"" + stage("sp_threaten_no") + "\">\r\n";
                s += t(22) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) + "\" />\r\n";
                s += t(22) + "<Elements>\r\n";
                s += line(23, role, "threaten_no", quest.holder_threaten_no);
                s += t(22) + "</Elements>\r\n";
                s += t(21) + "</Sequence>\r\n";
                s += t(20) + "</Sequences>\r\n";
                s += t(19) + "</Decision>\r\n";
                s += t(18) + "</Sequence>\r\n";
            }
            // Round 4: Silver smuggling accusation (ONLY if player found the silver sack!)
            if (!quest.holder_confront_silver.empty()) {
                s += emit_silver_seq(18, "sp_silver", "confront_silver", quest.holder_confront_silver, "sv4");
            }
            // Round 4 fallback: haul to bailiff (triggers tunnel chase even without silver!) or demand key & warn off
            if (!quest.holder_watch_unbroken.empty() || !quest.holder_watch.empty()) {
                const char* wf = !quest.holder_watch_unbroken.empty() ? "watch_unbroken" : "watch";
                const std::string& wt = !quest.holder_watch_unbroken.empty() ? quest.holder_watch_unbroken : quest.holder_watch;
                s += t(18) + "<Sequence EndType=\"EndDialogue\" Name=\"u_watch\" ExitScript=\"" + gave("watch") + "\">\r\n";
                s += prompt(19, wf, wt);
                s += t(19) + "<Triggers>\r\n" + t(20) + "<Port Name=\"handover\" />\r\n" + t(19) + "</Triggers>\r\n";
                s += t(19) + "<Elements>\r\n";
                s += line(20, "HENRY", wf, wt);
                s += line(20, role, w_unbroken_reply_field, w_unbroken_reply);
                s += t(19) + "</Elements>\r\n";
                s += t(18) + "</Sequence>\r\n";
            }
            if (!quest.holder_report_unbroken.empty() || !quest.holder_report.empty()) {
                const char* rf = !quest.holder_report_unbroken.empty() ? "report_unbroken" : "report";
                const std::string& rt = !quest.holder_report_unbroken.empty() ? quest.holder_report_unbroken : quest.holder_report;
                s += t(18) + "<Sequence EndType=\"EndDialogue\" Name=\"u_report\" ExitScript=\"" + gave("report") + "\">\r\n";
                s += prompt(19, rf, rt);
                s += t(19) + "<Triggers>\r\n" + t(20) + "<Port Name=\"handover\" />\r\n" + t(19) + "</Triggers>\r\n";
                s += t(19) + "<Elements>\r\n";
                s += line(20, "HENRY", rf, rt);
                s += line(20, role, "report_reply", quest.holder_report_reply);
                s += t(19) + "</Elements>\r\n";
                s += t(18) + "</Sequence>\r\n";
            }
            s += t(17) + "</Sequences>\r\n";
            s += t(16) + "</Decision>\r\n";
            s += t(15) + "</Sequence>\r\n";
            // Round 3, Option 2: Silver evidence callout (ONLY if player found the silver!)
            if (!quest.holder_confront_silver_r3.empty()) {
                s += emit_silver_seq(15, "r3_silver", "confront_silver_r3", quest.holder_confront_silver_r3, "sv3");
            }
            // Round 3, Option 3: Threaten bailiff immediately -> Andrew bolts down tunnel!
            if (!quest.holder_watch_r3.empty()) {
                s += t(15) + "<Sequence EndType=\"EndDialogue\" Name=\"r3_watch\" ExitScript=\"" + gave("watch") + "\">\r\n";
                s += prompt(16, "watch_r3", quest.holder_watch_r3);
                s += t(16) + "<Triggers>\r\n" + t(17) + "<Port Name=\"handover\" />\r\n" + t(16) + "</Triggers>\r\n";
                s += t(16) + "<Elements>\r\n";
                s += line(17, "HENRY", "watch_r3", quest.holder_watch_r3);
                s += line(17, role, w_unbroken_reply_field, w_unbroken_reply);
                s += t(16) + "</Elements>\r\n";
                s += t(15) + "</Sequence>\r\n";
            }
            s += t(14) + "</Sequences>\r\n";
            s += t(13) + "</Decision>\r\n";
            s += t(12) + "</Sequence>\r\n";
            // Round 2, Option 2: Silver evidence callout (ONLY if player found the silver!)
            if (!quest.holder_confront_silver_r2.empty()) {
                s += emit_silver_seq(12, "r2_silver", "confront_silver_r2", quest.holder_confront_silver_r2, "sv2");
            }
            // Round 2, Option 3: Threaten bailiff immediately -> Andrew bolts down tunnel!
            if (!quest.holder_watch_r2.empty()) {
                s += t(12) + "<Sequence EndType=\"EndDialogue\" Name=\"r2_watch\" ExitScript=\"" + gave("watch") + "\">\r\n";
                s += prompt(13, "watch_r2", quest.holder_watch_r2);
                s += t(13) + "<Triggers>\r\n" + t(14) + "<Port Name=\"handover\" />\r\n" + t(13) + "</Triggers>\r\n";
                s += t(13) + "<Elements>\r\n";
                s += line(14, "HENRY", "watch_r2", quest.holder_watch_r2);
                s += line(14, role, w_unbroken_reply_field, w_unbroken_reply);
                s += t(13) + "</Elements>\r\n";
                s += t(12) + "</Sequence>\r\n";
            }
            s += t(11) + "</Sequences>\r\n";
            s += t(10) + "</Decision>\r\n";
            s += t(9) + "</Sequence>\r\n";
            // Round 1, Option 2: Stern alternative opening -> lost miner excuse -> GoTo round2
            if (!quest.holder_confront_alt.empty()) {
                s += t(9) + "<Sequence EndType=\"GoTo\" GoToDecision=\"round2\" Name=\"confront_alt\" ExitScript=\"" + stage("confront_alt") + "\">\r\n";
                s += prompt(10, "confront_alt", quest.holder_confront_alt);
                s += t(10) + "<Elements>\r\n";
                s += line(11, "HENRY", "confront_alt", quest.holder_confront_alt);
                s += line(11, role, "confront_excuse1", quest.holder_confront_excuse1);
                s += t(10) + "</Elements>\r\n";
                s += t(9) + "</Sequence>\r\n";
            }
            // Round 1, Option 3: Direct silver accusation (ONLY if player found the silver!)
            if (!quest.holder_confront_silver.empty()) {
                s += emit_silver_seq(9, "r1_silver", "confront_silver", quest.holder_confront_silver, "sv1");
            }
            s += t(8) + "</Sequences>\r\n";
            s += t(7) + "</Decision>\r\n";
            s += t(6) + "</Sequence>\r\n";
        } else {
            s += t(6) + "<Sequence EntryCondition=\"" + open_when + " AND gvar('" + caught_var + "')==1" +
                 "\" EndType=\"Decision\" Name=\"confront\" ExitScript=\"" + stage("confront") + "\">\r\n";
            s += prompt(7, "confront", quest.holder_confront);
            s += t(7) + "<Elements>\r\n";
            if (!quest.holder_confront_open.empty()) {
                s += line(8, role, "confront_open", quest.holder_confront_open);
            }
            s += line(8, "HENRY", "confront", quest.holder_confront);
            s += line(8, role, "confront_yes", quest.holder_confront_yes);
            s += t(7) + "</Elements>\r\n";
            s += emit_res_menu(7, "s");
            s += t(6) + "</Sequence>\r\n";
        }
        s += t(5) + "</Sequences>\r\n";
        s += t(4) + "</Decision>\r\n";
        s += t(3) + "</Dialogue>\r\n";
        s += t(2) + "</FaderDialog>\r\n";
        s += t(1) + "</Skald>\r\n";
        s += "</Database>\r\n";
        return voiced_dialogue(std::move(s), quest.target_gender, quest.target_soul);
    }
    // Reusable helper emitting the confront follow-up decision tree (press / keep secret /
    // threaten-to-tell -> Alice begs -> accept bribe / stand ground / pity) for both
    // `confront_direct` (returning after asking once) and `confront` (under `open` on first meeting).
    auto emit_confront_tell_seq = [&](int d, const std::string& pfx) -> std::string {
        if (quest.holder_confront_tell.empty() || quest.holder_confront_beg.empty()) return "";
        std::string c;
        c += t(d) + "<Sequence EndType=\"Decision\" Name=\"" + pfx + "_tell\" ExitScript=\"" + stage("row confront_tell") + "\">\r\n";
        c += prompt(d + 1, "confront_tell", quest.holder_confront_tell);
        c += t(d + 1) + "<Elements>\r\n";
        c += line(d + 2, "HENRY", "confront_tell", quest.holder_confront_tell);
        c += line(d + 2, role, "confront_beg", quest.holder_confront_beg);
        c += t(d + 1) + "</Elements>\r\n";
        c += t(d + 1) + "<Decision Name=\"" + pfx + "_beg_menu\" Priority=\"General\">\r\n";
        c += t(d + 2) + "<Sequences>\r\n";
        if (!quest.holder_confront_bribe.empty()) {
            c += t(d + 3) + "<Sequence EndType=\"" + won_end + "\" Name=\"" + pfx + "_bribe\" ExitScript=\"" + gave("confront_bribe") + "\">\r\n";
            c += prompt(d + 4, "confront_bribe", quest.holder_confront_bribe);
            c += t(d + 4) + "<Triggers>\r\n" + t(d + 5) + "<Port Name=\"handover\" />\r\n" + t(d + 4) + "</Triggers>\r\n";
            c += t(d + 4) + "<Elements>\r\n";
            c += line(d + 5, "HENRY", "confront_bribe", quest.holder_confront_bribe);
            c += line(d + 5, role, "confront_bribe_reply", quest.holder_confront_bribe_reply);
            c += t(d + 4) + "</Elements>\r\n";
            c += t(d + 3) + "</Sequence>\r\n";
        }
        if (!quest.holder_confront_stand.empty()) {
            c += t(d + 3) + "<Sequence EndType=\"" + won_end + "\" Name=\"" + pfx + "_stand\" ExitScript=\"" + gave("confront_stand") + "\">\r\n";
            c += prompt(d + 4, "confront_stand", quest.holder_confront_stand);
            c += t(d + 4) + "<Triggers>\r\n" + t(d + 5) + "<Port Name=\"handover\" />\r\n" + t(d + 4) + "</Triggers>\r\n";
            c += t(d + 4) + "<Elements>\r\n";
            c += line(d + 5, "HENRY", "confront_stand", quest.holder_confront_stand);
            c += line(d + 5, role, "confront_stand_reply", quest.holder_confront_stand_reply);
            c += t(d + 4) + "</Elements>\r\n";
            c += t(d + 3) + "</Sequence>\r\n";
        }
        if (!quest.holder_confront_pity.empty()) {
            c += t(d + 3) + "<Sequence EndType=\"" + won_end + "\" Name=\"" + pfx + "_pity\" ExitScript=\"" + gave("confront") + "\">\r\n";
            c += prompt(d + 4, "confront_pity", quest.holder_confront_pity);
            c += t(d + 4) + "<Triggers>\r\n" + t(d + 5) + "<Port Name=\"handover\" />\r\n" + t(d + 4) + "</Triggers>\r\n";
            c += t(d + 4) + "<Elements>\r\n";
            c += line(d + 5, "HENRY", "confront_pity", quest.holder_confront_pity);
            c += line(d + 5, role, "confront_pity_reply", quest.holder_confront_pity_reply);
            c += t(d + 4) + "</Elements>\r\n";
            c += t(d + 3) + "</Sequence>\r\n";
        }
        c += t(d + 2) + "</Sequences>\r\n";
        c += t(d + 1) + "</Decision>\r\n";
        c += t(d) + "</Sequence>\r\n";
        return c;
    };
    auto emit_confront_menu = [&](int d, const std::string& pfx) -> std::string {
        std::string c;
        c += t(d) + "<Decision Name=\"" + pfx + "_menu\" Priority=\"General\">\r\n";
        c += t(d + 1) + "<Sequences>\r\n";
        c += t(d + 2) + "<Sequence EndType=\"Decision\" Name=\"" + pfx + "_press\" ExitScript=\"" + stage("row confront_press") + "\">\r\n";
        c += prompt(d + 3, "confront_press", quest.holder_confront_press);
        c += t(d + 3) + "<Elements>\r\n";
        c += line(d + 4, "HENRY", "confront_press", quest.holder_confront_press);
        c += line(d + 4, role, "confront_press_reply", quest.holder_confront_press_reply);
        c += t(d + 3) + "</Elements>\r\n";
        c += t(d + 3) + "<Decision Name=\"" + pfx + "_after_press\" Priority=\"General\">\r\n";
        c += t(d + 4) + "<Sequences>\r\n";
        c += t(d + 5) + "<Sequence EndType=\"" + won_end + "\" Name=\"" + pfx + "_done_2\" ExitScript=\"" + gave("confront") + "\">\r\n";
        c += prompt(d + 6, "confront_done", quest.holder_confront_done);
        c += t(d + 6) + "<Triggers>\r\n" + t(d + 7) + "<Port Name=\"handover\" />\r\n" + t(d + 6) + "</Triggers>\r\n";
        c += t(d + 6) + "<Elements>\r\n";
        c += line(d + 7, "HENRY", "confront_done", quest.holder_confront_done);
        c += line(d + 7, role, "confront_done_reply", quest.holder_confront_done_reply);
        c += t(d + 6) + "</Elements>\r\n";
        c += t(d + 5) + "</Sequence>\r\n";
        c += emit_confront_tell_seq(d + 5, pfx + "_p");
        c += t(d + 4) + "</Sequences>\r\n";
        c += t(d + 3) + "</Decision>\r\n";
        c += t(d + 2) + "</Sequence>\r\n";
        c += t(d + 2) + "<Sequence EndType=\"" + won_end + "\" Name=\"" + pfx + "_done\" ExitScript=\"" + gave("confront") + "\">\r\n";
        c += prompt(d + 3, "confront_done", quest.holder_confront_done);
        c += t(d + 3) + "<Triggers>\r\n" + t(d + 4) + "<Port Name=\"handover\" />\r\n" + t(d + 3) + "</Triggers>\r\n";
        c += t(d + 3) + "<Elements>\r\n";
        c += line(d + 4, "HENRY", "confront_done", quest.holder_confront_done);
        c += line(d + 4, role, "confront_done_reply", quest.holder_confront_done_reply);
        c += t(d + 3) + "</Elements>\r\n";
        c += t(d + 2) + "</Sequence>\r\n";
        c += emit_confront_tell_seq(d + 2, pfx);
        c += t(d + 1) + "</Sequences>\r\n";
        c += t(d) + "</Decision>\r\n";
        return c;
    };

    std::string inspect_open_when;
    std::string open_exit = stage("open");
    if (quest.has_inspect()) {
        const std::string ins_var = xml_escape(quest_flag_variable(modid, quest.id, "inspected"));
        const std::string asked_var = xml_escape(quest_flag_variable(modid, quest.id, "asked"));
        // First time talking to Alice (even if Henry already found the clues), let her deny it
        // first via `open` -> `refuse`; only jump straight to `confront_direct` on return visits
        // after `asked` has been set.
        inspect_open_when = " AND (gvar('" + ins_var + "')!=1 OR gvar('" + asked_var + "')!=1)";
        open_exit += "; Variables.SetGlobal('" + asked_var + "', 1)";
        if (!quest.holder_confront_press.empty() && !quest.holder_confront_done.empty()) {
            s += t(6) + "<Sequence EntryCondition=\"" + open_when + " AND gvar('" + ins_var +
                 "')==1 AND gvar('" + asked_var + "')==1\" EndType=\"Decision\" Name=\"confront_direct\" ExitScript=\"" +
                 stage("row confront") + "\">\r\n";
            s += prompt(7, "confront", quest.holder_confront);
            s += t(7) + "<Elements>\r\n";
            s += line(8, "HENRY", "confront", quest.holder_confront);
            s += line(8, role, "confront_yes", quest.holder_confront_yes);
            s += t(7) + "</Elements>\r\n";
            s += emit_confront_menu(7, "confront_direct");
            s += t(6) + "</Sequence>\r\n";
        }
    }
    const std::string apologised_var = xml_escape(quest_flag_variable(modid, quest.id, "apologised"));
    std::string dispute_open_when;
    if (quest.dispute) {
        dispute_open_when = " AND gvar('" + apologised_var + "')!=1";
        s += t(6) + "<Sequence EntryCondition=\"" + open_when + " AND gvar('" + apologised_var +
             "')==1\" EndType=\"" + won_end + "\" Name=\"brokered_direct\" ExitScript=\"" +
             gave("brokered") + "\">\r\n";
        s += prompt(7, "brokered", quest.holder_brokered);
        s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"handover\" />\r\n" + t(7) + "</Triggers>\r\n";
        s += t(7) + "<Elements>\r\n";
        s += line(8, "HENRY", "brokered", quest.holder_brokered);
        s += line(8, role, "brokered_yes", quest.holder_brokered_yes);
        s += t(7) + "</Elements>\r\n";
        s += gift_nest(7, "brokered_direct");
        s += t(6) + "</Sequence>\r\n";
    }
    s += t(6) + "<Sequence EntryCondition=\"" + open_when + look_when + inspect_open_when + dispute_open_when +
         "\" EndType=\"Decision\" Name=\"open\" ExitScript=\"" + open_exit + "\">\r\n";
    s += prompt(7, "open", quest.holder_open);
    s += t(7) + "<Elements>\r\n";
    s += line(8, "HENRY", "open", quest.holder_open);
    s += line(8, role, "refuse", quest.holder_refuse);
    s += t(7) + "</Elements>\r\n";
    s += t(7) + "<Decision Name=\"menu\" Priority=\"General\">\r\n";
    s += t(8) + "<Sequences>\r\n";

    // A row that wins the thing without a check, offered while a global the Lua keeps
    // says the condition for it holds: Henry says his piece, the holder gives in, the
    // port fires and the dialogue ends. First on the menu when it is there at all,
    // since it is the row the errand was leading to.
    auto plain = [&](const char* tag, const std::string& condition, const char* henry,
                     const std::string& henry_words, const char* yes, const std::string& yes_words) {
        std::string c;
        c += t(9) + "<Sequence EntryCondition=\"" + condition + "\" EndType=\"" + won_end + "\" Name=\"" +
             std::string(tag) + "\" ExitScript=\"" + gave(tag) + "\">\r\n";
        c += prompt(10, henry, henry_words);
        c += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"handover\" />\r\n" + t(10) +
             "</Triggers>\r\n";
        c += t(10) + "<Elements>\r\n";
        c += line(11, "HENRY", henry, henry_words);
        c += line(11, role, yes, yes_words);
        c += t(10) + "</Elements>\r\n";
        c += gift_nest(10, tag);
        c += t(9) + "</Sequence>\r\n";
        return c;
    };
    // A nest: the holder's own errand (requires_quest_id) is done, which the Lua marks
    // in the quest's inner global from the store, and he keeps his word without a check.
    if (!quest.requires_quest_id.empty()) {
        s += plain("nested", "gvar('" + xml_escape(quest_flag_variable(modid, quest.id, "inner")) + "')==1",
                   "nested", quest.holder_nested, "nested_yes", quest.holder_nested_yes);
    }
    // A dispute, the second time round: Henry offered to carry the grievance (the broker
    // global), and now says the giver owned to it. Whether the giver did -- the app's
    // apologise directive -- or Henry is lying is the Lua's to know at the handover; the
    // holder believes him either way, which is the bible's lie recorded as a completion.
    if (quest.dispute) {
        s += plain("brokered",
                   "gvar('" + xml_escape(quest_flag_variable(modid, quest.id, "broker")) +
                       "')==1 AND gvar('" + apologised_var + "')!=1",
                   "brokered", quest.holder_brokered, "brokered_yes", quest.holder_brokered_yes);
    }
    // An exposure (Words Must Not Fail): Henry has caught the holder where he should not be
    // (the store's seen, written to the quest's seen global by QuestFlags), and says so; the
    // holder gives the thing up for his silence, and the errand ends `exposed`.
    if (quest.has_expose() && !quest.has_bedside()) {
        s += plain("expose", "gvar('" + seen_var + "')==1", "expose", quest.holder_expose, "expose_yes",
                   quest.holder_expose_yes);
    }
    // The counsel's argument (Blind Pride: Brother Thomas's chapter and verse put to Benesh):
    // Henry has asked the one with the argument (the store's counselled, written to the
    // quest's counsel global by QuestFlags), and the holder is talked round without a check
    // -- the persuaded ending, with lines of its own.
    if (quest.has_counsel() && !quest.has_debate()) {
        s += plain("learned", "gvar('" + xml_escape(quest_flag_variable(modid, quest.id, "counsel")) + "')==1",
                   "learned", quest.holder_learned, "learned_yes", quest.holder_learned_yes);
    }
    if (quest.has_inspect()) {
        const std::string cond = "gvar('" + xml_escape(quest_flag_variable(modid, quest.id, "inspected")) + "')==1";
        if (!quest.holder_confront_press.empty() && !quest.holder_confront_done.empty()) {
            s += t(9) + "<Sequence EntryCondition=\"" + cond + "\" EndType=\"Decision\" Name=\"confront\" ExitScript=\"" +
                 stage("row confront") + "\">\r\n";
            s += prompt(10, "confront", quest.holder_confront);
            s += t(10) + "<Elements>\r\n";
            s += line(11, "HENRY", "confront", quest.holder_confront);
            s += line(11, role, "confront_yes", quest.holder_confront_yes);
            s += t(10) + "</Elements>\r\n";
            s += emit_confront_menu(10, "confront");
            s += t(9) + "</Sequence>\r\n";
        } else {
            s += plain("confront", cond, "confront", quest.holder_confront, "confront_yes", quest.holder_confront_yes);
        }
    }
    // The disputation (npcdb.hpp DebateStage; Blind Pride, bugs.txt 19 Nov 2026). Henry's
    // row is always on the menu while the errand is on. Under it an Autoselected decision
    // of the three stages, each gated on the quest's debate global (stages won, from the
    // store), so a talk that ended on a lost stage opens on that stage's objection next
    // time. A stage is the holder's objection and a menu of three: the sound answer's
    // exit (QuestDebateSound) weighs Henry -- the counsel asked, or Scholarship of
    // kDebateScholarship -- and writes the quest's versed global, which the nested
    // Autoselected decision reads at once (the shipped DialogUtils pattern: set in an
    // ExitScript, read in an EntryCondition): versed, Henry gives chapter and verse and
    // the holder concedes the stage, a GoTo back to the stages for the next (the global
    // already moved on), or on the last the handover and the persuaded ending, on
    // learned_yes; unversed, the holder's sound_no ends the talk. The plausible and the
    // plain man's answers end it on his rebuttal. Nothing here is ThisSequenceUsed: he can
    // be argued with again.
    if (quest.has_debate()) {
        const std::string debate_var = xml_escape(quest_flag_variable(modid, quest.id, "debate"));
        const std::string versed_var = xml_escape(quest_flag_variable(modid, quest.id, "versed"));
        auto field = [](int k, const char* part) { return "debate_" + std::to_string(k + 1) + "_" + part; };
        s += t(9) + "<Sequence EndType=\"Decision\" Name=\"debate\" ExitScript=\"" + stage("row debate") + "\">\r\n";
        s += prompt(10, "debate_open", quest.debate_open);
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "debate_open", quest.debate_open);
        s += t(10) + "</Elements>\r\n";
        s += t(10) + "<Decision Name=\"debate_stages\" Autoselect=\"true\">\r\n";
        s += t(11) + "<Sequences>\r\n";
        for (int k = 0; k < Quest::kDebateStages; ++k) {
            const Quest::DebateStage& d = quest.debate[k];
            const bool last = k == Quest::kDebateStages - 1;
            const std::string n = std::to_string(k + 1);
            s += t(12) + "<Sequence EntryCondition=\"gvar('" + debate_var + "')==" + std::to_string(k) +
                 "\" EndType=\"Decision\" Name=\"debate_" + n + "\" ExitScript=\"" + stage("debate " + n) + "\">\r\n";
            s += t(13) + "<Elements>\r\n";
            s += line(14, role, field(k, "objection").c_str(), d.objection);
            s += t(13) + "</Elements>\r\n";
            s += t(13) + "<Decision Name=\"debate_" + n + "_menu\" Priority=\"General\">\r\n";
            s += t(14) + "<Sequences>\r\n";
            // The sound answer, weighed on its exit.
            std::string sound;
            sound += t(15) + "<Sequence EndType=\"Decision\" Name=\"debate_" + n + "_sound\" ExitScript=\"Moonshine.QuestDebateSound('" +
                 quest.id + "', " + n + ")\">\r\n";
            sound += prompt(16, field(k, "sound").c_str(), d.sound);
            sound += t(16) + "<Elements>\r\n";
            sound += line(17, "HENRY", field(k, "sound").c_str(), d.sound);
            sound += t(16) + "</Elements>\r\n";
            sound += t(16) + "<Decision Name=\"debate_" + n + "_out\" Autoselect=\"true\">\r\n";
            sound += t(17) + "<Sequences>\r\n";
            if (last) {
                sound += t(18) + "<Sequence EntryCondition=\"gvar('" + versed_var + "')==1\" EndType=\"" + won_end +
                     "\" Name=\"debate_" + n + "_yes\" ExitScript=\"" + gave("learned") + "\">\r\n";
                sound += t(19) + "<Triggers>\r\n" + t(20) + "<Port Name=\"handover\" />\r\n" + t(19) + "</Triggers>\r\n";
                sound += t(19) + "<Elements>\r\n";
                sound += line(20, "HENRY", field(k, "sound_cite").c_str(), d.sound_cite);
                sound += line(20, role, "learned_yes", quest.holder_learned_yes);
                sound += t(19) + "</Elements>\r\n";
                sound += gift_nest(19, "learned");
                sound += t(18) + "</Sequence>\r\n";
            } else {
                sound += t(18) + "<Sequence EntryCondition=\"gvar('" + versed_var + "')==1\" EndType=\"GoTo\" GoToDecision=\"debate_stages\" Name=\"debate_" +
                     n + "_yes\">\r\n";
                sound += t(19) + "<Elements>\r\n";
                sound += line(20, "HENRY", field(k, "sound_cite").c_str(), d.sound_cite);
                sound += line(20, role, field(k, "sound_reply").c_str(), d.sound_reply);
                sound += t(19) + "</Elements>\r\n";
                sound += t(18) + "</Sequence>\r\n";
            }
            sound += t(18) + "<Sequence EntryCondition=\"gvar('" + versed_var + "')!=1\" EndType=\"EndDialogue\" Name=\"debate_" + n +
                 "_no\" ExitScript=\"" + stage("debate " + n + " lost") + "\">\r\n";
            sound += t(19) + "<Elements>\r\n";
            sound += line(20, role, field(k, "sound_no").c_str(), d.sound_no);
            sound += t(19) + "</Elements>\r\n";
            sound += t(18) + "</Sequence>\r\n";
            sound += t(17) + "</Sequences>\r\n";
            sound += t(16) + "</Decision>\r\n";
            sound += t(15) + "</Sequence>\r\n";
            // The two that lose the stage on the holder's rebuttal.
            std::map<std::string, std::string> lost;
            for (const char* way : {"plausible", "common"}) {
                const std::string reply = std::string(way) + "_reply";
                const std::string& henry_words = std::string(way) == "plausible" ? d.plausible : d.common;
                const std::string& reply_words = std::string(way) == "plausible" ? d.plausible_reply : d.common_reply;
                std::string row;
                row += t(15) + "<Sequence EndType=\"EndDialogue\" Name=\"debate_" + n + "_" + way + "\" ExitScript=\"" +
                       stage("debate " + n + " lost") + "\">\r\n";
                row += prompt(16, field(k, way).c_str(), henry_words);
                row += t(16) + "<Elements>\r\n";
                row += line(17, "HENRY", field(k, way).c_str(), henry_words);
                row += line(17, role, field(k, reply.c_str()).c_str(), reply_words);
                row += t(16) + "</Elements>\r\n";
                row += t(15) + "</Sequence>\r\n";
                lost[way] = row;
            }
            // The three in a different order each stage (kDebateOrders), so the sound
            // answer is not always the top row and picking it takes the discernment the
            // design asks for (bugs.txt 19 Nov 2026).
            for (const char* way : kDebateOrders[k % (sizeof kDebateOrders / sizeof kDebateOrders[0])]) {
                s += std::string(way) == "sound" ? sound : lost[way];
            }
            s += t(14) + "</Sequences>\r\n";
            s += t(13) + "</Decision>\r\n";
            s += t(12) + "</Sequence>\r\n";
        }
        s += t(11) + "</Sequences>\r\n";
        s += t(10) + "</Decision>\r\n";
        s += t(9) + "</Sequence>\r\n";
    }

    // A check is a sequence with SkillCheckType and a tier, whose nested decision holds
    // one branch for each outcome; the engine weighs the player's stats against the tier
    // when the option is picked and takes the branch whose SkillcheckCondition matches.
    // Each is offered once (!ThisSequenceUsed), which is the shipped convention and what
    // stops a failed check being picked again until it passes. Henry's line is said in
    // the check sequence itself, the holder's answer in the branch.
    auto check = [&](const char* tag, const std::string& type, const char* henry,
                     const std::string& henry_words, const char* yes, const std::string& yes_words,
                     const char* no, const std::string& no_words) {
        std::string c;
        c += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"Decision\" "
                    "SkillCheckType=\"" + type + "\" Type=\"Skillcheck\" SkillCheck=\"" + tier +
             "\" Name=\"" + tag + "\" ExitScript=\"" + stage(std::string("row ") + tag) + "\">\r\n";
        c += prompt(10, henry, henry_words);
        c += t(10) + "<Elements>\r\n";
        c += line(11, "HENRY", henry, henry_words);
        c += t(10) + "</Elements>\r\n";
        c += t(10) + "<Decision Name=\"" + std::string(tag) + "_out\" Priority=\"General\">\r\n";
        c += t(11) + "<Sequences>\r\n";
        // Won: the holder gives in, the port fires, the Lua moves the thing, and the
        // dialogue ends -- there is nothing left to talk about.
        c += t(12) + "<Sequence EndType=\"" + won_end + "\" SkillcheckCondition=\"Success\" Name=\"" +
             std::string(tag) + "_yes\" ExitScript=\"" + gave(tag) + "\">\r\n";
        c += t(13) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) +
             "\" />\r\n";
        c += t(13) + "<Triggers>\r\n" + t(14) + "<Port Name=\"handover\" />\r\n" + t(13) +
             "</Triggers>\r\n";
        c += t(13) + "<Elements>\r\n";
        c += line(14, role, yes, yes_words);
        c += t(13) + "</Elements>\r\n";
        c += gift_nest(13, tag);
        c += t(12) + "</Sequence>\r\n";
        // Lost: the holder holds out and the menu comes back with this option gone.
        c += t(12) + "<Sequence EndType=\"GoTo\" GoToDecision=\"menu\" SkillcheckCondition=\"Fail\" "
                     "Name=\"" + std::string(tag) + "_no\" ExitScript=\"" +
             stage(std::string("refused ") + tag) + "\">\r\n";
        c += t(13) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) +
             "\" />\r\n";
        c += t(13) + "<Elements>\r\n";
        c += line(14, role, no, no_words);
        c += t(13) + "</Elements>\r\n";
        c += t(12) + "</Sequence>\r\n";
        c += t(11) + "</Sequences>\r\n";
        c += t(10) + "</Decision>\r\n";
        c += t(9) + "</Sequence>\r\n";
        return c;
    };
    // An unyielding holder (In the Stocks' sacristan, notes.md 13 Oct 2026): the same two
    // rows with no check behind them and the refusal the only answer, however high Henry's
    // Speech or his menace. Each fires the menu's `rebuffed` port and the Lua's
    // QuestRebuffed (the store's `rebuffed`, which the app reads to have the giver send
    // Henry at the chest anyway, and the global that shuts his door: open_when), and brings
    // the menu back with that row gone (bugs.txt 23 Nov 2026), so the other is said in the
    // same breath or Henry leaves; once he has been refused the Talk is not offered again.
    // No pay row: coin is the worst insult of all.
    auto rebuff = [&](const char* tag, const char* henry, const std::string& henry_words, const char* no,
                      const std::string& no_words) {
        std::string c;
        c += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"menu\" Name=\"" +
             std::string(tag) + "\" ExitScript=\"Moonshine.QuestRebuffed('" + quest.id + "', '" + tag + "')\">\r\n";
        c += prompt(10, henry, henry_words);
        c += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"rebuffed\" />\r\n" + t(10) + "</Triggers>\r\n";
        c += t(10) + "<Elements>\r\n";
        c += line(11, "HENRY", henry, henry_words);
        c += line(11, role, no, no_words);
        c += t(10) + "</Elements>\r\n";
        c += t(9) + "</Sequence>\r\n";
        return c;
    };
    // Optional probing questions (each asked once, returning to `menu`), so a guarded holder
    // does not spill backstory unless Henry asks probing questions.
    auto emit_probe = [&](const char* tag, const std::string& henry_words, const char* reply_tag,
                          const std::string& reply_words) {
        if (henry_words.empty() || reply_words.empty()) return;
        s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"menu\" Name=\"" +
             std::string(tag) + "\">\r\n";
        s += prompt(10, tag, henry_words);
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", tag, henry_words);
        s += line(11, role, reply_tag, reply_words);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
    };
    emit_probe("probe1", quest.holder_probe1, "probe1_reply", quest.holder_probe1_reply);
    emit_probe("probe2", quest.holder_probe2, "probe2_reply", quest.holder_probe2_reply);
    emit_probe("probe3", quest.holder_probe3, "probe3_reply", quest.holder_probe3_reply);

    // A disputation (has_debate; Blind Pride, bugs.txt 19 Nov 2026): the argument is the
    // only way. No persuade, no threat and no coin beside it -- a man at prayer is not
    // talked, scared or bought out of his pride, and the three stages are the test.
    if (quest.has_debate() || quest.has_inspect()) {
    } else if (quest.has_dice_debtor()) {
        // Confronting Father Vincent with Constance's half-burnt Mass roll: he yields the
        // 30 groschen left in the purse (church coin) in exchange for the burnt parchment,
        // then Henry may push further to learn that Dicer Yara at the Hole in the Wall owes
        // him 80 groschen, or simply take the 30 groschen back to Constance.
        const std::string p_push = !quest.holder_push_debt.empty()
                                       ? quest.holder_push_debt
                                       : std::string("That's only thirty groschen. Where is the rest of her hundred and twenty?");
        const std::string p_push_reply = !quest.holder_push_debt_reply.empty()
                                             ? quest.holder_push_debt_reply
                                             : std::string("Dicer Yara at the Hole in the Wall owes me eighty groschen from a win. Try getting it from him if you dare.");
        const std::string p_done = "I'll take the thirty groschen back to " + quest.giver_name + ".";
        s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"Decision\" Name=\"persuade\" ExitScript=\"Moonshine.CharityVincentHandover('" +
             quest.id + "', 'persuaded')\">\r\n";
        s += prompt(10, "persuade", quest.holder_persuade);
        s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"handover\" />\r\n" + t(10) + "</Triggers>\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "persuade", quest.holder_persuade);
        s += line(11, role, "persuade_yes", quest.holder_persuade_yes);
        s += t(10) + "</Elements>\r\n";
        s += t(10) + "<Decision Name=\"debt_dec\" Priority=\"General\">\r\n";
        s += t(11) + "<Sequences>\r\n";
        s += t(12) + "<Sequence EndType=\"EndDialogue\" Name=\"push_debt\" ExitScript=\"Moonshine.CharityVincentDebt('" +
             quest.id + "')\">\r\n";
        s += prompt(13, "push_debt", p_push);
        s += t(13) + "<Triggers>\r\n" + t(14) + "<Port Name=\"debt_named\" />\r\n" + t(13) + "</Triggers>\r\n";
        s += t(13) + "<Elements>\r\n";
        s += line(14, "HENRY", "push_debt", p_push);
        s += line(14, role, "push_debt_reply", p_push_reply);
        s += t(13) + "</Elements>\r\n";
        s += t(12) + "</Sequence>\r\n";
        s += t(12) + "<Sequence EndType=\"EndDialogue\" Name=\"leave_after_30\">\r\n";
        s += prompt(13, "leave_30", p_done);
        s += t(13) + "<Elements>\r\n";
        s += line(14, "HENRY", "leave_30", p_done);
        s += line(14, role, "leave_reply", quest.holder_leave_reply);
        s += t(13) + "</Elements>\r\n";
        s += t(12) + "</Sequence>\r\n";
        s += t(11) + "</Sequences>\r\n";
        s += t(10) + "</Decision>\r\n";
        s += t(9) + "</Sequence>\r\n";
    } else if (quest.is_unyielding()) {
        s += rebuff("persuade", "persuade", quest.holder_persuade, "persuade_no", quest.holder_persuade_no);
        if (quest.has_door_duel()) {
            // The duel at the door (npcdb.hpp duel_quest_id; bugs.txt 23 Nov 2026): the
            // threat is the refusal it was -- the `rebuffed` port and QuestRebuffed on the
            // row's exit, so the retrieve goes on to the chest -- but the holder's answer
            // is `duel_offer` alone, one screen that mocks the threat and offers the yard
            // (not `threaten_no` and then the offer: he showed Henry the door and called
            // him back in the next breath), and the nested decision is Henry's yes (the
            // Lua's QuestDoorDuel: the duel quest accepted on the spot, its door token for
            // its graph) or no. Each ends the talk. Offered every time, as the plain
            // refusal is; once the duel is taken up, its row is the refusal alone again.
            const std::string open_when = "gvar('" + xml_escape(quest_flag_variable(modid, quest.id, "duel_open")) + "')==1";
            s += t(9) + "<Sequence EntryCondition=\"" + open_when + "\" EndType=\"Decision\" Name=\"threaten\" ExitScript=\"Moonshine.QuestRebuffed('" +
                 quest.id + "', 'threaten')\">\r\n";
            s += prompt(10, "threaten", quest.holder_threaten);
            s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"rebuffed\" />\r\n" + t(10) + "</Triggers>\r\n";
            s += t(10) + "<Elements>\r\n";
            s += line(11, "HENRY", "threaten", quest.holder_threaten);
            s += line(11, role, "duel_offer", quest.holder_duel_offer);
            s += t(10) + "</Elements>\r\n";
            s += t(10) + "<Decision Name=\"threaten_duel\" Priority=\"General\">\r\n";
            s += t(11) + "<Sequences>\r\n";
            // The yes goes on to the duel's own carry rows where it has a carrying (npcdb.hpp
            // has_door_go; bugs.txt 23 Nov 2026: "I'll wait for dark with you" without a
            // second conversation): the carry now in the dark hours (the holder's dark
            // global, QuestDark), else the wait for them, and the leaving of it for another
            // night; the first two hand the duel's fast_travel / fast_travel_wait to the Lua,
            // which carries once the Talk is down (FastTravelArm). Without one, the yes ends
            // the talk as before.
            const bool go = quest.has_door_go();
            s += t(12) + "<Sequence EndType=\"" + (go ? "Decision" : "EndDialogue") +
                 "\" Name=\"duel_yes\" ExitScript=\"Moonshine.QuestDoorDuel('" +
                 quest.id + "', '" + quest.duel_quest_id + "')\">\r\n";
            s += prompt(13, "duel_yes", quest.holder_duel_yes);
            s += t(13) + "<Elements>\r\n";
            s += line(14, "HENRY", "duel_yes", quest.holder_duel_yes);
            s += line(14, role, "duel_yes_reply", quest.holder_duel_yes_reply);
            s += t(13) + "</Elements>\r\n";
            if (go) {
                const std::string dark = "gvar('" + xml_escape(quest_flag_variable(modid, quest.id, "dark")) + "')";
                auto carry = [&](const char* tag, const std::string& when, const char* command,
                                 const char* henry, const std::string& henry_words,
                                 const char* reply, const std::string& reply_words) {
                    s += t(15) + "<Sequence" + (when.empty() ? "" : " EntryCondition=\"" + when + "\"") +
                         " EndType=\"EndDialogue\" Name=\"" + tag + "\"" +
                         (command ? " ExitScript=\"Moonshine.QuestCommand('" + quest.duel_quest_id + "', '" + command + "', true)\"" : "") +
                         ">\r\n";
                    s += prompt(16, henry, henry_words);
                    s += t(16) + "<Elements>\r\n";
                    s += line(17, "HENRY", henry, henry_words);
                    s += line(17, role, reply, reply_words);
                    s += t(16) + "</Elements>\r\n";
                    s += t(15) + "</Sequence>\r\n";
                };
                s += t(13) + "<Decision Name=\"duel_go\" Priority=\"General\">\r\n";
                s += t(14) + "<Sequences>\r\n";
                carry("door_go", dark + "==1", "fast_travel", "door_go", quest.door_go, "door_go_reply", quest.door_go_reply);
                if (quest.has_door_wait()) {
                    carry("door_wait", dark + "!=1", "fast_travel_wait", "door_wait", quest.door_wait, "door_wait_reply", quest.door_wait_reply);
                }
                carry("door_later", "", nullptr, "door_later", quest.door_later, "door_later_reply", quest.door_later_reply);
                s += t(14) + "</Sequences>\r\n";
                s += t(13) + "</Decision>\r\n";
            }
            s += t(12) + "</Sequence>\r\n";
            s += t(12) + "<Sequence EndType=\"EndDialogue\" Name=\"duel_no\">\r\n";
            s += prompt(13, "duel_no", quest.holder_duel_no);
            s += t(13) + "<Elements>\r\n";
            s += line(14, "HENRY", "duel_no", quest.holder_duel_no);
            s += line(14, role, "duel_no_reply", quest.holder_duel_no_reply);
            s += t(13) + "</Elements>\r\n";
            s += t(12) + "</Sequence>\r\n";
            s += t(11) + "</Sequences>\r\n";
            s += t(10) + "</Decision>\r\n";
            s += t(9) + "</Sequence>\r\n";
            // And the plain refusal, for when the duel is not there to be offered (taken up
            // already, done, or the duel's scene off): its row's name kept apart.
            s += t(9) + "<Sequence EntryCondition=\"" + open_when.substr(0, open_when.size() - 3) + "!=1 AND !ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"menu\" Name=\"threaten_plain\" ExitScript=\"Moonshine.QuestRebuffed('" +
                 quest.id + "', 'threaten')\">\r\n";
            s += prompt(10, "threaten", quest.holder_threaten);
            s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"rebuffed\" />\r\n" + t(10) + "</Triggers>\r\n";
            s += t(10) + "<Elements>\r\n";
            s += line(11, "HENRY", "threaten", quest.holder_threaten);
            s += line(11, role, "threaten_no", quest.holder_threaten_no);
            s += t(10) + "</Elements>\r\n";
            s += t(9) + "</Sequence>\r\n";
        } else if (quest.target_gender != "female") {
            s += rebuff("threaten", "threaten", quest.holder_threaten, "threaten_no", quest.holder_threaten_no);
        }
    } else {
        s += check("persuade", speech_check(quest.skill), "persuade", quest.holder_persuade,
                   "persuade_yes", quest.holder_persuade_yes, "persuade_no", quest.holder_persuade_no);
        // Nobody frightens a woman for a kettle: a female holder gets no dread option, so
        // Henry talks, pays, brokers or steals (data/kcd2/quest-design/survey-followups.md §1).
        // Nor is the one asked threatened or bought where Henry may turn on the man behind
        // the asking instead (has_turn): the persuasion is the one way, and the turn and the
        // giving up are what its failing leaves.
        if (quest.target_gender != "female" && !quest.has_turn()) {
            s += check("threaten", "dread", "threaten", quest.holder_threaten, "threaten_yes",
                       quest.holder_threaten_yes, "threaten_no", quest.holder_threaten_no);
        }
    }
    // The turn (npcdb.hpp holder_turn; In the Stocks, bugs.txt 21 Nov 2026): once the
    // persuasion has failed -- the quest's `refused` global, which the Lua raises on the
    // lost check's exit (QuestStage) and keeps from the store -- Henry may say he will go to
    // the man himself, which ends the errand the way `threatened` (the menu's `turned` port,
    // the Lua's QuestCommand with the row's own port fired), or give it up to the one
    // asked's face (`abandoned`: the story fails, as the giver's give-up row has it). Each
    // ends the talk.
    if (quest.has_turn()) {
        const std::string refused_when = "gvar('" + xml_escape(quest_flag_variable(modid, quest.id, "refused")) + "')==1";
        s += t(9) + "<Sequence EntryCondition=\"" + refused_when + "\" EndType=\"EndDialogue\" Name=\"turn\" ExitScript=\"Moonshine.QuestCommand('" +
             quest.id + "', 'threaten', true)\">\r\n";
        s += prompt(10, "turn", quest.holder_turn);
        s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"turned\" />\r\n" + t(10) + "</Triggers>\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "turn", quest.holder_turn);
        s += line(11, role, "turn_reply", quest.holder_turn_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
        if (quest.has_holder_abandon()) {
            s += t(9) + "<Sequence EntryCondition=\"" + refused_when + "\" EndType=\"EndDialogue\" Name=\"abandon\" ExitScript=\"Moonshine.QuestCommand('" +
                 quest.id + "', 'abandon', true)\">\r\n";
            s += prompt(10, "abandon", quest.holder_abandon);
            s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"abandoned\" />\r\n" + t(10) + "</Triggers>\r\n";
            s += t(10) + "<Elements>\r\n";
            s += line(11, "HENRY", "abandon", quest.holder_abandon);
            s += line(11, role, "abandon_reply", quest.holder_abandon_reply);
            s += t(10) + "</Elements>\r\n";
            s += t(9) + "</Sequence>\r\n";
        }
    }

    // Money is not a check: it works if Henry has it, which is the way the shipped
    // teachers and horse traders sell -- GetActorMoney()[0] in the entry condition
    // against a figure in groschen, and the transfer on exit. Once, like the checks, and
    // only offered to a player who can afford it, so the menu never shows an option that
    // would fail for want of coin. Left off altogether when the errand has no price
    // (pay_groschen 0): the giver is paying money, and a man who pays Henry to fetch a
    // thing would sooner have paid the holder himself. And off for an unyielding holder,
    // and where the turn is written (has_turn, above).
    if (quest.pay_groschen > 0 && !quest.is_unyielding() && !quest.has_debate() && !quest.has_turn() && !quest.has_inspect()) {
        s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed() AND GetActorMoney()[0] &gt;= " +
             std::to_string(quest.pay_groschen) + "\" EndType=\"" + won_end + "\" Name=\"pay\" ExitScript=\"" +
             gave("pay") + "\">\r\n";
        s += prompt(10, "pay", quest.holder_pay);
        s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"handover\" />\r\n" + t(10) +
             "</Triggers>\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "pay", quest.holder_pay);
        s += line(11, role, "pay_yes", quest.holder_pay_yes);
        s += t(10) + "</Elements>\r\n";
        s += gift_nest(10, "pay");
        s += t(9) + "</Sequence>\r\n";
    }

    // A dispute's fifth line: Henry offers to carry the grievance to the giver. Nothing
    // changes hands; the exit script raises the broker flag in the store (and the global
    // the brokered row above reads), the giver's conversation then has the apology to
    // put to him, and the dialogue ends so Henry can go and do it. Once: the offer made
    // stands, and the row is gone while the flag is up either way.
    if (quest.dispute) {
        s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed() AND gvar('" +
             xml_escape(quest_flag_variable(modid, quest.id, "broker")) +
             "')!=1\" EndType=\"EndDialogue\" Name=\"broker\" ExitScript=\"Moonshine.QuestBroker('" +
             quest.id + "')\">\r\n";
        s += prompt(10, "broker", quest.holder_broker);
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "broker", quest.holder_broker);
        s += line(11, role, "broker_reply", quest.holder_broker_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
    }

    // And the way out, always there, so a player who has spent every check and has no
    // money is never held in a menu with nothing to pick.
    s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"leave\" ExitScript=\"" + stage("row leave") + "\">\r\n";
    s += prompt(10, "leave", quest.holder_leave);
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "leave", quest.holder_leave);
    s += line(11, role, "leave_reply", quest.holder_leave_reply);
    s += t(10) + "</Elements>\r\n";
    s += t(9) + "</Sequence>\r\n";

    s += t(8) + "</Sequences>\r\n";
    s += t(7) + "</Decision>\r\n";
    s += t(6) + "</Sequence>\r\n";

    // The bedside (npcdb.hpp has_bedside; notes.md 22 Oct 2026). From the catching, the
    // holder's Talk opens on him and not on Henry: Henry's waking line has been said over
    // the bed already, in his own voice, by the Lua (WatchExpose, `wake`), and the Lua asks
    // the engine for this Talk in the same breath; whether that or Henry's own press of
    // Talk opens it, the holder speaks first and asks what it will take (`wake_reply`).
    // Three rows and the way out: the thing for silence (expose, as above, the plain
    // `exposed`); the thing and coin besides on a Speech check at the hardest tier whatever
    // the errand's (blackmail; won, `exposed_paid`, QuestHolderGave pays blackmail_groschen
    // out of nothing, as a reward is paid; lost, the thing alone, `exposed` -- a man caught
    // in another's bed does not win the argument, he only keeps his purse); and nothing at
    // all, the parish to hear of it (denounce: the `denounced` port writes the journal,
    // QuestDenounced the store, and the errand stays open for the giver to be told). After
    // a denouncing he has one sullen line for Henry (open_denounced) and no menu.
    if (quest.has_bedside()) {
        const std::string bedside_when = door_when + " AND gvar('" + seen_var + "')==1 AND gvar('" + denounced_var + "')!=1";
        s += t(6) + "<Sequence EntryCondition=\"" + bedside_when + "\" EndType=\"Decision\" Name=\"open_caught\" ExitScript=\"" +
             stage("open caught") + "\">\r\n";
        s += prompt(7, "wake", quest.holder_wake);
        s += t(7) + "<Elements>\r\n";
        s += line(8, role, "wake_reply", quest.holder_wake_reply);
        s += t(7) + "</Elements>\r\n";
        s += t(7) + "<Decision Name=\"menu_caught\" Priority=\"General\">\r\n";
        s += t(8) + "<Sequences>\r\n";
        s += plain("expose", "gvar('" + seen_var + "')==1", "expose", quest.holder_expose, "expose_yes",
                   quest.holder_expose_yes);
        // The blackmail: a check whose two branches both hand over, with their own hows
        // (the interrogation's dodge shape).
        s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"Decision\" SkillCheckType=\"coerce\" "
                    "Type=\"Skillcheck\" SkillCheck=\"Hard\" Name=\"blackmail\" ExitScript=\"" + stage("row blackmail") + "\">\r\n";
        s += prompt(10, "blackmail", quest.holder_blackmail);
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "blackmail", quest.holder_blackmail);
        s += t(10) + "</Elements>\r\n";
        s += t(10) + "<Decision Name=\"blackmail_out\" Priority=\"General\">\r\n";
        s += t(11) + "<Sequences>\r\n";
        for (const char* branch : {"yes", "no"}) {
            const bool won = std::string(branch) == "yes";
            s += t(12) + "<Sequence EndType=\"EndDialogue\" SkillcheckCondition=\"" + (won ? "Success" : "Fail") +
                 "\" Name=\"blackmail_" + branch + "\" ExitScript=\"" + gave(won ? "blackmail" : "blackmail_no") + "\">\r\n";
            s += t(13) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) + "\" />\r\n";
            s += t(13) + "<Triggers>\r\n" + t(14) + "<Port Name=\"handover\" />\r\n" + t(13) + "</Triggers>\r\n";
            s += t(13) + "<Elements>\r\n";
            s += line(14, role, won ? "blackmail_yes" : "blackmail_no", won ? quest.holder_blackmail_yes : quest.holder_blackmail_no);
            s += t(13) + "</Elements>\r\n";
            s += t(12) + "</Sequence>\r\n";
        }
        s += t(11) + "</Sequences>\r\n";
        s += t(10) + "</Decision>\r\n";
        s += t(9) + "</Sequence>\r\n";
        s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"denounce\" ExitScript=\"Moonshine.QuestDenounced('" + quest.id +
             "')\">\r\n";
        s += prompt(10, "denounce", quest.holder_denounce);
        s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"denounced\" />\r\n" + t(10) + "</Triggers>\r\n";
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "denounce", quest.holder_denounce);
        s += line(11, role, "denounce_reply", quest.holder_denounce_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
        s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"leave_caught\" ExitScript=\"" + stage("row leave") + "\">\r\n";
        s += prompt(10, "leave", quest.holder_leave);
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "leave", quest.holder_leave);
        s += line(11, role, "leave_reply", quest.holder_leave_reply);
        s += t(10) + "</Elements>\r\n";
        s += t(9) + "</Sequence>\r\n";
        s += t(8) + "</Sequences>\r\n";
        s += t(7) + "</Decision>\r\n";
        s += t(6) + "</Sequence>\r\n";
        s += t(6) + "<Sequence EntryCondition=\"" + door_when + " AND gvar('" + denounced_var +
             "')==1\" EndType=\"EndDialogue\" Name=\"open_denounced\" ExitScript=\"" + stage("open denounced") + "\">\r\n";
        s += prompt(7, "open_denounced", quest.holder_open_denounced);
        s += t(7) + "<Elements>\r\n";
        s += line(8, role, "open_denounced", quest.holder_open_denounced);
        s += t(7) + "</Elements>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    // The street (npcdb.hpp has_follow; notes.md 23 Oct 2026, n8): the night he has caught
    // Henry behind him on his way to the witness, his Talk opens on him when Henry presses
    // Talk -- his one line and Henry's one answer, and ends -- if the forced dialogue the
    // graph brings up as he turns (emit_followed_dialogue, the same two lines) has not
    // already been played or said (followed_said takes the global down). That sequence is the
    // root's, above (open_followed, Autoselected so his line comes first); the followed
    // global is up from the Lua's verdict until the morning (QuestFlags), and down again
    // for the next night's day door. Not after the catching, when the bedside is his Talk.
    if (quest.has_follow()) {
        s += t(8) + "</Sequences>\r\n";
        s += t(7) + "</Decision>\r\n";
        s += t(6) + "</Sequence>\r\n";
    }
    s += emit_next_offer_dec();
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return finish(s);
}

std::string emit_followed_dialogue(const std::string& modid, const Quest& raw) {
    // The holder turning on Henry in the street, forced (emit.hpp). A ForcedDialog as the
    // shipped ones are written: NonPlayer-initiated, no greeting or farewell (482 and 339 of
    // the 812 shipped say so, and ours never have them: kMenuDialogue), the root decision at
    // a side quest's priority and not Autoselected (42 of the 812 are; a dialogue the NPC
    // starts plays its first open sequence). One sequence: his line, Henry's answer, each
    // framed on its speaker, under the holder's own text rows (holder_localization), and
    // the Talk door's exit (`open followed`). Its entry asks what the Talk's door asks of
    // the globals -- followed up, the catching not made -- so a dialogue that comes off the
    // queue after the mod has said the row itself (FollowSaid takes the global down) finds
    // nothing to play. Voiced as every scripted exchange is (voiced_dialogue).
    const Quest quest = with_holder_lines(raw);
    if (!quest.has_follow()) throw std::runtime_error("quest " + quest.id + " has no street night");
    const std::string node = followed_node(quest.id);
    const std::string role = xml_escape(holder_role(quest.id));
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    auto line = [&](int depth, const std::string& who, const char* field, const std::string& words) {
        return talk_response(depth, who, xml_escape(quest_key(modid, quest.id, std::string("holder_") + field)), words);
    };
    const std::string seen_var = xml_escape(quest_flag_variable(modid, quest.id, "seen"));
    const std::string followed_var = xml_escape(quest_flag_variable(modid, quest.id, "followed"));
    std::string s = skald_header(modid);
    s += t(2) + "<ForcedDialog Name=\"" + node + "\">\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (followed)") + "\" />\r\n";
    s += t(3) + "<Dialogue TechnicalStatus=\"Enabled\" Initiator=\"NonPlayer\" AllowGreeting=\"false\" "
                "AllowFarewell=\"false\">\r\n";
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"SideQuestSubmission\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    s += t(6) + "<Sequence EntryCondition=\"gvar('" + followed_var + "')==1 AND gvar('" + seen_var +
         "')!=1\" EndType=\"EndDialogue\" Name=\"followed\" ExitScript=\"Moonshine.QuestStage('" + quest.id +
         "', 'open followed')\">\r\n";
    s += t(7) + "<Elements>\r\n";
    s += line(8, role, "followed", quest.holder_followed);
    s += line(8, "HENRY", "followed_reply", quest.holder_followed_reply);
    s += t(7) + "</Elements>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</ForcedDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return voiced_dialogue(std::move(s), quest.target_gender, quest.target_soul);
}

std::string emit_bedside_dialogue(const std::string& modid, const Quest& raw) {
    // Forced focused-camera bedside confrontation (caught.OnAcquire -> EnqueueDialogue).
    // Speaks Henry's already-baked `self_wake` line on camera, then the holder's `wake_reply`,
    // then opens the same bedside decision menu (expose, blackmail, denounce, leave_caught)
    // as `open_caught` in `emit_holder_dialogue`, reusing all already-baked localization keys.
    const Quest quest = with_holder_lines(raw);
    if (!quest.has_bedside()) throw std::runtime_error("quest " + quest.id + " has no bedside");
    const std::string node = bedside_node(quest.id);
    const std::string role = xml_escape(holder_role(quest.id));
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    auto line = [&](int depth, const std::string& who, const char* field, const std::string& words) {
        return talk_response(depth, who, xml_escape(quest_key(modid, quest.id, std::string("holder_") + field)), words);
    };
    auto prompt = [&](int depth, const char* field, const std::string& words) {
        return t(depth) + "<UiPrompt StringName=\"" +
               xml_escape(quest_key(modid, quest.id, std::string("holder_") + field)) + "\" Text=\"" +
               xml_escape(words) + "\" />\r\n";
    };
    auto stage = [&](const char* what) {
        return "Moonshine.QuestStage('" + quest.id + "', '" + std::string(what) + "')";
    };
    auto gave = [&](const char* how) {
        return "Moonshine.QuestHolderGave('" + quest.id + "', '" + std::string(how) + "')";
    };
    const std::string hold = xml_escape(modid + "_talk_hold");
    const std::string seen_var = xml_escape(quest_flag_variable(modid, quest.id, "seen"));
    const std::string denounced_var = xml_escape(quest_flag_variable(modid, quest.id, "denounced"));
    std::string s = skald_header(modid);
    s += t(2) + "<ForcedDialog Name=\"" + node + "\">\r\n";
    s += t(3) + "<Ports>\r\n";
    s += t(4) + "<Port Name=\"handover\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    s += t(4) + "<Port Name=\"denounced\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    s += t(3) + "</Ports>\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (bedside)") + "\" />\r\n";
    s += t(3) + "<Dialogue TechnicalStatus=\"Enabled\" Initiator=\"NonPlayer\" AllowGreeting=\"false\" "
                "AllowFarewell=\"false\">\r\n";
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"SideQuestSubmission\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    s += t(6) + "<Sequence EntryCondition=\"gvar('" + seen_var + "')==1 AND gvar('" + denounced_var +
         "')!=1\" EndType=\"Decision\" Name=\"bedside\" ExitScript=\"" + stage("open caught") + "\">\r\n";
    s += t(7) + "<Elements>\r\n";
    s += talk_response(8, "HENRY", xml_escape(quest_key(modid, quest.id, "self_wake")), quest.holder_wake);
    s += line(8, role, "wake_reply", quest.holder_wake_reply);
    s += t(7) + "</Elements>\r\n";
    s += t(7) + "<Decision Name=\"menu_caught\" Priority=\"General\">\r\n";
    s += t(8) + "<Sequences>\r\n";
    s += t(9) + "<Sequence EntryCondition=\"gvar('" + seen_var +
         "')==1\" EndType=\"EndDialogue\" Name=\"expose\" ExitScript=\"" + gave("expose") + "\">\r\n";
    s += prompt(10, "expose", quest.holder_expose);
    s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"handover\" />\r\n" + t(10) + "</Triggers>\r\n";
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "expose", quest.holder_expose);
    s += line(11, role, "expose_yes", quest.holder_expose_yes);
    s += t(10) + "</Elements>\r\n";
    s += t(9) + "</Sequence>\r\n";
    s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"Decision\" SkillCheckType=\"coerce\" "
                "Type=\"Skillcheck\" SkillCheck=\"Hard\" Name=\"blackmail\" ExitScript=\"" + stage("row blackmail") + "\">\r\n";
    s += prompt(10, "blackmail", quest.holder_blackmail);
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "blackmail", quest.holder_blackmail);
    s += t(10) + "</Elements>\r\n";
    s += t(10) + "<Decision Name=\"blackmail_out\" Priority=\"General\">\r\n";
    s += t(11) + "<Sequences>\r\n";
    for (const char* branch : {"yes", "no"}) {
        const bool won = std::string(branch) == "yes";
        s += t(12) + "<Sequence EndType=\"EndDialogue\" SkillcheckCondition=\"" + (won ? "Success" : "Fail") +
             "\" Name=\"blackmail_" + branch + "\" ExitScript=\"" + gave(won ? "blackmail" : "blackmail_no") + "\">\r\n";
        s += t(13) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) + "\" />\r\n";
        s += t(13) + "<Triggers>\r\n" + t(14) + "<Port Name=\"handover\" />\r\n" + t(13) + "</Triggers>\r\n";
        s += t(13) + "<Elements>\r\n";
        s += line(14, role, won ? "blackmail_yes" : "blackmail_no",
                  won ? quest.holder_blackmail_yes : quest.holder_blackmail_no);
        s += t(13) + "</Elements>\r\n";
        s += t(12) + "</Sequence>\r\n";
    }
    s += t(11) + "</Sequences>\r\n";
    s += t(10) + "</Decision>\r\n";
    s += t(9) + "</Sequence>\r\n";
    s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"denounce\" ExitScript=\"Moonshine.QuestDenounced('" +
         quest.id + "')\">\r\n";
    s += prompt(10, "denounce", quest.holder_denounce);
    s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"denounced\" />\r\n" + t(10) + "</Triggers>\r\n";
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "denounce", quest.holder_denounce);
    s += line(11, role, "denounce_reply", quest.holder_denounce_reply);
    s += t(10) + "</Elements>\r\n";
    s += t(9) + "</Sequence>\r\n";
    s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"leave_caught\" ExitScript=\"" + stage("row leave") + "\">\r\n";
    s += prompt(10, "leave", quest.holder_leave);
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "leave", quest.holder_leave);
    s += line(11, role, "leave_reply", quest.holder_leave_reply);
    s += t(10) + "</Elements>\r\n";
    s += t(9) + "</Sequence>\r\n";
    s += t(8) + "</Sequences>\r\n";
    s += t(7) + "</Decision>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</ForcedDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return voiced_dialogue(std::move(s), quest.target_gender, quest.target_soul);
}

std::string emit_taunt_dialogue(const std::string& modid, const Quest& quest) {
    // A duel's man turning on Henry as he lands in the yard (emit.hpp; bugs.txt 22 Nov
    // 2026): the followed dialogue's shape, enqueued by the graph off the spring token with
    // the two turned to each other. One sequence, his taunt and Henry's answer where one is
    // written; no entry condition, since the token alone brings it up and the brawl waits
    // on its end: the ExitScript is what makes the men behind Henry and looses them
    // (DuelTaunted). Voiced as the man's own lines are.
    if (!quest.has_duel_taunt()) throw std::runtime_error("quest " + quest.id + " has no duel taunt");
    const std::string node = taunt_node(quest.id);
    const std::string role = xml_escape(taunt_role(quest.id));
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    auto line = [&](int depth, const std::string& who, const char* field, const std::string& words) {
        return talk_response(depth, who, xml_escape(quest_key(modid, quest.id, field)), words);
    };
    std::string s = skald_header(modid);
    s += t(2) + "<ForcedDialog Name=\"" + node + "\">\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (taunt)") + "\" />\r\n";
    s += t(3) + "<Dialogue TechnicalStatus=\"Enabled\" Initiator=\"NonPlayer\" AllowGreeting=\"false\" "
                "AllowFarewell=\"false\">\r\n";
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"SideQuestSubmission\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    s += t(6) + "<Sequence EndType=\"EndDialogue\" Name=\"taunt\" ExitScript=\"Moonshine.DuelTaunted('" + quest.id +
         "')\">\r\n";
    s += t(7) + "<Elements>\r\n";
    s += line(8, role, "taunt", quest.duel_taunt);
    if (!quest.duel_taunt_reply.empty()) s += line(8, "HENRY", "taunt_reply", quest.duel_taunt_reply);
    s += t(7) + "</Elements>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</ForcedDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return voiced_dialogue(std::move(s), quest.target_gender, quest.target_soul);
}

std::vector<std::pair<std::string, std::string>> taunt_localization(const std::string& modid, const Quest& quest) {
    std::vector<std::pair<std::string, std::string>> rows;
    if (!quest.has_duel_taunt()) return rows;
    rows.emplace_back(quest_key(modid, quest.id, "taunt"), quest.duel_taunt);
    if (!quest.duel_taunt_reply.empty()) rows.emplace_back(quest_key(modid, quest.id, "taunt_reply"), quest.duel_taunt_reply);
    return rows;
}

std::string emit_beg_dialogue(const std::string& modid, const Quest& quest) {
    // A duel's man on his knees (emit.hpp; bugs.txt 24 Nov 2026: "When the bandits are
    // beaten, automatically enter into a conversation with Paul ... let him go ... kill
    // him. There should be no other options"; the watch row of the first cut taken out on
    // the 25th: "Remove the 'take him to the watch/bailiff' option"): the taunt dialogue's
    // shape, enqueued by the graph off the cowed token (begTalk) with the man set down
    // before Henry (DuelKneel). His plea is the root sequence, which ends in a decision of
    // Henry's two rows -- the shipped forced dialogues nest a player's menu the same way
    // (se_zachariasem_po_duelu.xml) -- and each row ends the dialogue: there is no
    // farewell, so no "(End dialog)" row, and no way back. The spare row fires the
    // `spared` port (the graph's plain complete: the objective's Done with log_completed);
    // the kill row fires nothing, since the Lua's blow (DuelKill) is a death the graph's
    // own trigger reads as the `dead` ending. Each ExitScript hands the Lua the choice
    // (DuelChoice).
    if (!quest.has_duel_beg()) throw std::runtime_error("quest " + quest.id + " has no duel begging");
    const std::string node = beg_node(quest.id);
    const std::string role = xml_escape(taunt_role(quest.id));
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    auto key = [&](const char* field) { return xml_escape(quest_key(modid, quest.id, field)); };
    auto line = [&](int depth, const std::string& who, const char* field, const std::string& words) {
        return talk_response(depth, who, key(field), words);
    };
    auto row = [&](const char* name, const char* henry, const std::string& henry_words, const char* reply,
                   const std::string& reply_words, const char* port) {
        std::string c;
        c += t(8) + "<Sequence EndType=\"EndDialogue\" Name=\"" + std::string(name) + "\" ExitScript=\"Moonshine.DuelChoice('" +
             quest.id + "', '" + name + "')\">\r\n";
        c += t(9) + "<UiPrompt StringName=\"" + key(henry) + "\" Text=\"" + xml_escape(henry_words) + "\" />\r\n";
        if (port != nullptr) {
            c += t(9) + "<Triggers>\r\n" + t(10) + "<Port Name=\"" + std::string(port) + "\" />\r\n" + t(9) + "</Triggers>\r\n";
        }
        c += t(9) + "<Elements>\r\n";
        c += line(10, "HENRY", henry, henry_words);
        c += line(10, role, reply, reply_words);
        c += t(9) + "</Elements>\r\n";
        c += t(8) + "</Sequence>\r\n";
        return c;
    };
    std::string s = skald_header(modid);
    s += t(2) + "<ForcedDialog Name=\"" + node + "\">\r\n";
    s += t(3) + "<Ports>\r\n";
    s += t(4) + "<Port Name=\"spared\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    s += t(3) + "</Ports>\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (beg)") + "\" />\r\n";
    s += t(3) + "<Dialogue TechnicalStatus=\"Enabled\" Initiator=\"NonPlayer\" AllowGreeting=\"false\" "
                "AllowFarewell=\"false\">\r\n";
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"SideQuestSubmission\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    s += t(6) + "<Sequence EndType=\"Decision\" Name=\"beg\">\r\n";
    s += t(7) + "<Elements>\r\n";
    s += line(8, role, "beg", quest.duel_beg);
    s += t(7) + "</Elements>\r\n";
    s += t(7) + "<Decision Name=\"beg_out\" Priority=\"General\">\r\n";
    s += t(8) + "<Sequences>\r\n";
    // In the order of the note: let him go, kill him.
    s += row("spare", "spare", quest.duel_spare, "spare_reply", quest.duel_spare_reply, "spared");
    s += row("kill", "kill", quest.duel_kill, "kill_reply", quest.duel_kill_reply, nullptr);
    s += t(8) + "</Sequences>\r\n";
    s += t(7) + "</Decision>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</ForcedDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return voiced_dialogue(std::move(s), quest.target_gender, quest.target_soul);
}

std::vector<std::pair<std::string, std::string>> beg_localization(const std::string& modid, const Quest& quest) {
    std::vector<std::pair<std::string, std::string>> rows;
    if (!quest.has_duel_beg()) return rows;
    const std::pair<const char*, const std::string*> fields[] = {
        {"beg", &quest.duel_beg},     {"spare", &quest.duel_spare}, {"spare_reply", &quest.duel_spare_reply},
        {"kill", &quest.duel_kill},   {"kill_reply", &quest.duel_kill_reply},
    };
    for (const auto& f : fields) rows.emplace_back(quest_key(modid, quest.id, f.first), *f.second);
    return rows;
}

std::vector<std::pair<std::string, std::string>> holder_localization(const std::string& modid,
                                                                     const Quest& raw) {
    const Quest quest = with_holder_lines(raw);
    auto key = [&](const char* field) {
        return quest_key(modid, quest.id, std::string("holder_") + field);
    };
    // The disputation's rows (npcdb.hpp DebateStage), as the holder menu names them.
    auto debate_rows = [&](std::vector<std::pair<std::string, std::string>>& rows) {
        if (!quest.has_debate()) return;
        rows.emplace_back(key("debate_open"), quest.debate_open);
        for (int k = 0; k < Quest::kDebateStages; ++k) {
            const Quest::DebateStage& d = quest.debate[k];
            auto f = [&](const char* part) { return ("debate_" + std::to_string(k + 1) + "_" + part); };
            rows.emplace_back(key(f("objection").c_str()), d.objection);
            rows.emplace_back(key(f("sound").c_str()), d.sound);
            rows.emplace_back(key(f("sound_cite").c_str()), d.sound_cite);
            if (k != Quest::kDebateStages - 1) rows.emplace_back(key(f("sound_reply").c_str()), d.sound_reply);
            rows.emplace_back(key(f("sound_no").c_str()), d.sound_no);
            rows.emplace_back(key(f("plausible").c_str()), d.plausible);
            rows.emplace_back(key(f("plausible_reply").c_str()), d.plausible_reply);
            rows.emplace_back(key(f("common").c_str()), d.common);
            rows.emplace_back(key(f("common_reply").c_str()), d.common_reply);
        }
        if (!quest.has_counsel()) rows.emplace_back(key("learned_yes"), quest.holder_learned_yes);
    };
    if (quest.is_deliver()) {
        std::vector<std::pair<std::string, std::string>> rows = {
            {key("hand"), quest.receiver_hand}, {key("hand_reply"), quest.receiver_hand_reply}};
        if (!quest.receiver_hand_read.empty()) {
            rows.emplace_back(key("hand_read"), quest.receiver_hand_read);
        }
        if (quest.bribe_groschen > 0 && !quest.holder_bribe.empty() && !quest.holder_bribe_reply.empty()) {
            const std::string honest_prompt = !quest.holder_gift_refuse.empty()
                                                  ? quest.holder_gift_refuse
                                                  : std::string("No. You were meant to have this, and I'll say it was delivered.");
            const std::string honest_reply = !quest.holder_gift_refuse_reply.empty()
                                                 ? quest.holder_gift_refuse_reply
                                                 : (!quest.receiver_hand_read.empty()
                                                        ? quest.receiver_hand_read
                                                        : std::string("Very well. Leave it with me, then."));
            rows.emplace_back(key("gift_refuse"), honest_prompt);
            rows.emplace_back(key("gift_refuse_reply"), honest_reply);
            rows.emplace_back(key("bribe"), quest.holder_bribe);
            rows.emplace_back(key("bribe_reply"), quest.holder_bribe_reply);
        }
        if (!quest.log_opened.empty() && !quest.receiver_hand_opened.empty()) {
            rows.emplace_back(key("hand_opened"), quest.receiver_hand_opened);
        }
        if (quest.has_interrogation()) {
            const std::pair<const char*, const std::string*> tells[] = {
                {"tell_truth", &quest.tell_truth}, {"tell_truth_reply", &quest.tell_truth_reply},
                {"tell_cover", &quest.tell_cover}, {"tell_cover_reply", &quest.tell_cover_reply},
                {"tell_named", &quest.tell_named}, {"tell_named_reply", &quest.tell_named_reply},
                {"tell_heard", &quest.tell_heard}, {"tell_heard_reply", &quest.tell_heard_reply},
                {"tell_vision", &quest.tell_vision}, {"tell_vision_reply", &quest.tell_vision_reply},
                {"tell_tale", &quest.tell_tale}, {"tell_tale_reply", &quest.tell_tale_reply},
                {"tell_evade", &quest.tell_evade}, {"tell_evade_yes", &quest.tell_evade_yes},
                {"tell_evade_no", &quest.tell_evade_no}, {"tell_threat", &quest.tell_threat},
                {"tell_threat_yes", &quest.tell_threat_yes}, {"tell_threat_no", &quest.tell_threat_no},
            };
            for (const auto& [field, words] : tells) {
                if (!words->empty()) rows.emplace_back(key(field), *words);
            }
            // The truth after a tale (has_late_truth): the two rows and their answers.
            if (quest.has_late_truth()) {
                rows.emplace_back(key("tell_late"), quest.tell_late);
                rows.emplace_back(key("tell_late_reply"), quest.tell_late_reply);
                rows.emplace_back(key("tell_hold"), quest.tell_hold);
                rows.emplace_back(key("tell_hold_reply"), quest.tell_hold_reply);
            }
        }
        // A dictated letter's reading: a remark per part per outcome, and the verdicts.
        if (quest.has_dictation()) {
            for (int k = 0; k < Quest::kDictationParts; ++k) {
                const std::string n = std::to_string(k + 1);
                for (int outcome : {0, 2, 3}) {
                    const std::string& words = quest.read_part[k][outcome];
                    if (words.empty()) continue;
                    const std::string field = "read_" + n + (outcome == 2 ? "_soft" : outcome == 3 ? "_over" : "");
                    rows.emplace_back(key(field.c_str()), words);
                }
            }
            rows.emplace_back(key("verdict_prayer"), quest.verdict_prayer);
            rows.emplace_back(key("verdict_cursed"), quest.verdict_cursed);
            rows.emplace_back(key("verdict_mocked"), quest.verdict_mocked);
        }
        return rows;
    }
    if (quest.is_mind()) {
        std::vector<std::pair<std::string, std::string>> rows = {
            {key("check"), quest.target_check},
            {key("early"), quest.target_early},
            {key("early_reply"), quest.target_early_reply},
        };
        for (int i = 0; i < std::min(3, std::max(1, quest.count)); ++i) {
            rows.emplace_back(key(("check_reply_" + std::to_string(i + 1)).c_str()), quest.target_check_reply[i]);
        }
        return rows;
    }
    if (quest.is_ambush()) {
        return {
            {key("direct"), quest.target_direct},
            {key("direct_reply"), quest.target_direct_reply},
            {key("early"), quest.target_early},
            {key("early_reply"), quest.target_early_reply},
            {key("truth"), quest.target_truth},
            {key("truth_reply"), quest.target_truth_reply},
        };
    }
    if (quest.is_buy()) {
        std::vector<std::pair<std::string, std::string>> rows = {
            {key("open"), quest.holder_open},
            {key("refuse"), quest.holder_refuse},
            {key("pay"), quest.holder_pay},
            {key("pay_yes"), quest.holder_pay_yes},
            {key("leave"), quest.holder_leave},
            {key("leave_reply"), quest.holder_leave_reply},
        };
        if (!raw.holder_threaten.empty() && !raw.holder_threaten_yes.empty() &&
            !raw.holder_threaten_no.empty() && quest.target_gender != "female") {
            rows.emplace_back(key("threaten"), quest.holder_threaten);
            rows.emplace_back(key("threaten_yes"), quest.holder_threaten_yes);
            rows.emplace_back(key("threaten_no"), quest.holder_threaten_no);
        }
        return rows;
    }
    if (quest.is_beat() || quest.is_ask()) {
        std::vector<std::pair<std::string, std::string>> rows = {
            {key("open"), quest.holder_open},
            {key("refuse"), quest.holder_refuse},
            {key("persuade"), quest.holder_persuade},
            {key("persuade_yes"), quest.holder_persuade_yes},
            {key("persuade_no"), quest.holder_persuade_no},
            {key("threaten"), quest.holder_threaten},
            {key("threaten_yes"), quest.holder_threaten_yes},
            {key("threaten_no"), quest.holder_threaten_no},
            {key("pay"), quest.holder_pay},
            {key("pay_yes"), quest.holder_pay_yes},
            {key("leave"), quest.holder_leave},
            {key("leave_reply"), quest.holder_leave_reply},
        };
        if (quest.is_ask() &&
            (!quest.gift_classes.empty() ||
             (!quest.has_stakeout() && quest.bribe_groschen > 0 && !quest.holder_gift_take.empty() &&
              !quest.holder_gift_refuse.empty()))) {
            rows.emplace_back(key("gift_take"), quest.holder_gift_take);
            rows.emplace_back(key("gift_take_reply"), quest.holder_gift_take_reply);
            rows.emplace_back(key("gift_refuse"), quest.holder_gift_refuse);
            rows.emplace_back(key("gift_refuse_reply"), quest.holder_gift_refuse_reply);
        }
        // The turn to the man behind the asking, and the giving up (has_turn).
        if (quest.has_turn()) {
            rows.emplace_back(key("turn"), quest.holder_turn);
            rows.emplace_back(key("turn_reply"), quest.holder_turn_reply);
        }
        if (quest.has_holder_abandon()) {
            rows.emplace_back(key("abandon"), quest.holder_abandon);
            rows.emplace_back(key("abandon_reply"), quest.holder_abandon_reply);
        }
        // The counsel's argument put to a beat's target (Blind Pride).
        if (quest.has_counsel()) {
            rows.emplace_back(key("learned"), quest.holder_learned);
            rows.emplace_back(key("learned_yes"), quest.holder_learned_yes);
        }
        if (quest.has_inspect()) {
            rows.emplace_back(key("confront"), quest.holder_confront);
            rows.emplace_back(key("confront_yes"), quest.holder_confront_yes);
            if (!quest.holder_confront_press.empty()) {
                rows.emplace_back(key("confront_press"), quest.holder_confront_press);
                rows.emplace_back(key("confront_press_reply"), quest.holder_confront_press_reply);
            }
            if (!quest.holder_confront_done.empty()) {
                rows.emplace_back(key("confront_done"), quest.holder_confront_done);
                rows.emplace_back(key("confront_done_reply"), quest.holder_confront_done_reply);
            }
            if (!quest.holder_confront_tell.empty()) {
                rows.emplace_back(key("confront_tell"), quest.holder_confront_tell);
                rows.emplace_back(key("confront_beg"), quest.holder_confront_beg);
                if (!quest.holder_confront_bribe.empty()) {
                    rows.emplace_back(key("confront_bribe"), quest.holder_confront_bribe);
                    rows.emplace_back(key("confront_bribe_reply"), quest.holder_confront_bribe_reply);
                }
                if (!quest.holder_confront_stand.empty()) {
                    rows.emplace_back(key("confront_stand"), quest.holder_confront_stand);
                    rows.emplace_back(key("confront_stand_reply"), quest.holder_confront_stand_reply);
                }
                if (!quest.holder_confront_pity.empty()) {
                    rows.emplace_back(key("confront_pity"), quest.holder_confront_pity);
                    rows.emplace_back(key("confront_pity_reply"), quest.holder_confront_pity_reply);
                }
            }
        }
        if (quest.has_stakeout()) {
            if (!quest.holder_confront_open.empty()) {
                rows.emplace_back(key("confront_open"), quest.holder_confront_open);
            }
            if (!quest.holder_confront_alt.empty()) {
                rows.emplace_back(key("confront_alt"), quest.holder_confront_alt);
            }
            if (!quest.holder_confront_silver.empty()) {
                rows.emplace_back(key("confront_silver"), quest.holder_confront_silver);
            }
            if (!quest.holder_confront_silver_r2.empty()) {
                rows.emplace_back(key("confront_silver_r2"), quest.holder_confront_silver_r2);
            }
            if (!quest.holder_confront_silver_r3.empty()) {
                rows.emplace_back(key("confront_silver_r3"), quest.holder_confront_silver_r3);
            }
            if (!quest.holder_confront_silver_reply.empty()) {
                rows.emplace_back(key("confront_silver_reply"), quest.holder_confront_silver_reply);
            }
            if (!quest.holder_confront_excuse1.empty()) {
                rows.emplace_back(key("confront_excuse1"), quest.holder_confront_excuse1);
            }
            if (!quest.holder_confront_key_call.empty()) {
                rows.emplace_back(key("confront_key_call"), quest.holder_confront_key_call);
            }
            if (!quest.holder_confront_excuse2.empty()) {
                rows.emplace_back(key("confront_excuse2"), quest.holder_confront_excuse2);
            }
            if (!quest.holder_confront_sleep_call.empty()) {
                rows.emplace_back(key("confront_sleep_call"), quest.holder_confront_sleep_call);
            }
            if (!quest.holder_confront_excuse3.empty()) {
                rows.emplace_back(key("confront_excuse3"), quest.holder_confront_excuse3);
            }
            rows.emplace_back(key("confront"), quest.holder_confront);
            rows.emplace_back(key("confront_yes"), quest.holder_confront_yes);
            if (!quest.holder_persuade.empty()) {
                rows.emplace_back(key("persuade"), quest.holder_persuade);
                rows.emplace_back(key("persuade_no"), quest.holder_persuade_no);
            }
            if (!quest.holder_threaten.empty()) {
                rows.emplace_back(key("threaten"), quest.holder_threaten);
                if (!quest.holder_threaten_yes.empty()) rows.emplace_back(key("threaten_yes"), quest.holder_threaten_yes);
                rows.emplace_back(key("threaten_no"), quest.holder_threaten_no);
            }
            if (!quest.holder_watch.empty()) {
                rows.emplace_back(key("watch"), quest.holder_watch);
            }
            if (!quest.holder_watch_unbroken.empty()) {
                rows.emplace_back(key("watch_unbroken"), quest.holder_watch_unbroken);
            }
            if (!quest.holder_watch_r2.empty()) {
                rows.emplace_back(key("watch_r2"), quest.holder_watch_r2);
            }
            if (!quest.holder_watch_r3.empty()) {
                rows.emplace_back(key("watch_r3"), quest.holder_watch_r3);
            }
            if (!quest.holder_watch_reply.empty()) {
                rows.emplace_back(key("watch_reply"), quest.holder_watch_reply);
            }
            if (!quest.holder_watch_reply_unbroken.empty()) {
                rows.emplace_back(key("watch_reply_unbroken"), quest.holder_watch_reply_unbroken);
            }
            if (!quest.holder_bribe.empty()) {
                rows.emplace_back(key("bribe"), quest.holder_bribe);
                rows.emplace_back(key("bribe_reply"), quest.holder_bribe_reply);
            }
            if (!quest.holder_report.empty()) {
                rows.emplace_back(key("report"), quest.holder_report);
            }
            if (!quest.holder_report_unbroken.empty()) {
                rows.emplace_back(key("report_unbroken"), quest.holder_report_unbroken);
            }
            if (!quest.holder_report_reply.empty()) {
                rows.emplace_back(key("report_reply"), quest.holder_report_reply);
            }
        }
        debate_rows(rows);
        return rows;
    }
    std::vector<std::pair<std::string, std::string>> rows = {
        {key("open"), quest.holder_open},
        {key("refuse"), quest.holder_refuse},
        {key("persuade"), quest.holder_persuade},
        {key("persuade_yes"), quest.holder_persuade_yes},
        {key("persuade_no"), quest.holder_persuade_no},
        {key("threaten"), quest.holder_threaten},
        {key("threaten_yes"), quest.holder_threaten_yes},
        {key("threaten_no"), quest.holder_threaten_no},
        {key("pay"), quest.holder_pay},
        {key("pay_yes"), quest.holder_pay_yes},
        {key("leave"), quest.holder_leave},
        {key("leave_reply"), quest.holder_leave_reply},
    };
    if (quest.has_look()) {
        if (!quest.holder_refuse_fop.empty()) rows.emplace_back(key("refuse_fop"), quest.holder_refuse_fop);
        if (!quest.holder_refuse_soldier.empty()) rows.emplace_back(key("refuse_soldier"), quest.holder_refuse_soldier);
    }
    if (!quest.holder_probe1.empty() && !quest.holder_probe1_reply.empty()) {
        rows.emplace_back(key("probe1"), quest.holder_probe1);
        rows.emplace_back(key("probe1_reply"), quest.holder_probe1_reply);
    }
    if (!quest.holder_probe2.empty() && !quest.holder_probe2_reply.empty()) {
        rows.emplace_back(key("probe2"), quest.holder_probe2);
        rows.emplace_back(key("probe2_reply"), quest.holder_probe2_reply);
    }
    if (!quest.holder_probe3.empty() && !quest.holder_probe3_reply.empty()) {
        rows.emplace_back(key("probe3"), quest.holder_probe3);
        rows.emplace_back(key("probe3_reply"), quest.holder_probe3_reply);
    }
    if (quest.has_dice_debtor()) {
        if (!quest.holder_push_debt.empty()) rows.emplace_back(key("push_debt"), quest.holder_push_debt);
        if (!quest.holder_push_debt_reply.empty()) rows.emplace_back(key("push_debt_reply"), quest.holder_push_debt_reply);
        rows.emplace_back(key("leave_30"), "I'll take the thirty groschen back to " + quest.giver_name + ".");
    }
    if (quest.dispute) {
        rows.emplace_back(key("broker"), quest.holder_broker);
        rows.emplace_back(key("broker_reply"), quest.holder_broker_reply);
        rows.emplace_back(key("brokered"), quest.holder_brokered);
        rows.emplace_back(key("brokered_yes"), quest.holder_brokered_yes);
    }
    if (!quest.requires_quest_id.empty()) {
        rows.emplace_back(key("nested"), quest.holder_nested);
        rows.emplace_back(key("nested_yes"), quest.holder_nested_yes);
    }
    // The duel at the door (has_door_duel): the offer after the refusal, and the yes and no.
    if (quest.has_door_duel()) {
        rows.emplace_back(key("duel_offer"), quest.holder_duel_offer);
        rows.emplace_back(key("duel_yes"), quest.holder_duel_yes);
        rows.emplace_back(key("duel_yes_reply"), quest.holder_duel_yes_reply);
        rows.emplace_back(key("duel_no"), quest.holder_duel_no);
        rows.emplace_back(key("duel_no_reply"), quest.holder_duel_no_reply);
        if (quest.has_door_go()) {
            rows.emplace_back(key("door_go"), quest.door_go);
            rows.emplace_back(key("door_go_reply"), quest.door_go_reply);
            rows.emplace_back(key("door_later"), quest.door_later);
            rows.emplace_back(key("door_later_reply"), quest.door_later_reply);
        }
        if (quest.has_door_wait()) {
            rows.emplace_back(key("door_wait"), quest.door_wait);
            rows.emplace_back(key("door_wait_reply"), quest.door_wait_reply);
        }
    }
    if (quest.has_expose()) {
        rows.emplace_back(key("expose"), quest.holder_expose);
        rows.emplace_back(key("expose_yes"), quest.holder_expose_yes);
    }
    if (quest.has_counsel()) {
        rows.emplace_back(key("learned"), quest.holder_learned);
        rows.emplace_back(key("learned_yes"), quest.holder_learned_yes);
    }
    debate_rows(rows);
    if (quest.has_follow()) {
        rows.emplace_back(key("followed"), quest.holder_followed);
        rows.emplace_back(key("followed_reply"), quest.holder_followed_reply);
    }
    if (quest.has_bedside()) {
        rows.emplace_back(key("wake"), quest.holder_wake);
        rows.emplace_back(key("wake_reply"), quest.holder_wake_reply);
        rows.emplace_back(key("denounce"), quest.holder_denounce);
        rows.emplace_back(key("denounce_reply"), quest.holder_denounce_reply);
        rows.emplace_back(key("blackmail"), quest.holder_blackmail);
        rows.emplace_back(key("blackmail_yes"), quest.holder_blackmail_yes);
        rows.emplace_back(key("blackmail_no"), quest.holder_blackmail_no);
        rows.emplace_back(key("open_denounced"), quest.holder_open_denounced);
    }
    return rows;
}

std::string onward_metarole(const std::string& quest_id) { return holder_metarole(quest_id) + "_ONWARD"; }
std::string onward_role(const std::string& quest_id) { return onward_metarole(quest_id) + "_TOLD"; }
std::string onward_node(const std::string& quest_id) { return quest_node(quest_id) + "_onward"; }

std::string emit_onward_dialogue(const std::string& modid, const Quest& raw) {
    // The one an ask's word is carried on to has nothing to be talked out of, so, as a
    // letter's receiver, the game's Talk on them is the saying itself: Henry says who sent
    // him and what the matter is, they answer, and say what they make of it; the port fires
    // and the exit script completes the quest (QuestCarried: the plain complete, nothing
    // paid again -- the giver paid at the telling). One sequence and no menu, under the
    // holder door's condition: the last leg is open, the word not yet said, and our own
    // held conversation not up.
    if (!raw.carries_on()) {
        throw std::runtime_error("quest " + raw.id + " does not carry its word on");
    }
    const Quest quest = with_holder_lines(raw);
    const std::string node = onward_node(quest.id);
    const std::string role = xml_escape(onward_role(quest.id));
    auto key = [&](const char* field) {
        return xml_escape(quest_key(modid, quest.id, std::string("onward_") + field));
    };
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    // Framed on the speaker, as the holder's lines are (the camera is authored per response).
    auto line = [&](int depth, const std::string& who, const char* field, const std::string& words) {
        return talk_response(depth, who, key(field), words);
    };
    std::string s = skald_header(modid);
    s += t(2) + "<FaderDialog Name=\"" + node + "\">\r\n";
    s += t(3) + "<Ports>\r\n";
    s += t(4) + "<Port Name=\"active\" Direction=\"In\" Type=\"bool\" />\r\n";
    s += t(4) + "<Port Name=\"handed\" Direction=\"In\" Type=\"bool\" />\r\n";
    s += t(4) + "<Port Name=\"handover\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    s += t(3) + "</Ports>\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (onward)") + "\" />\r\n";
    s += t(3) + kMenuDialogue;
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"General\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    s += t(6) + "<Sequence EntryCondition=\"Port('active') AND !Port('handed') AND gvar('" +
         xml_escape(talking_variable(modid)) + "')!=1\" EndType=\"EndDialogue\" Name=\"hand\" "
         "ExitScript=\"Moonshine.QuestCarried('" + quest.id + "')\">\r\n";
    s += t(7) + "<UiPrompt StringName=\"" + key("hand") + "\" Text=\"" + xml_escape(quest.onward_hand) +
         "\" />\r\n";
    s += t(7) + "<Triggers>\r\n" + t(8) + "<Port Name=\"handover\" />\r\n" + t(7) + "</Triggers>\r\n";
    s += t(7) + "<Elements>\r\n";
    s += line(8, "HENRY", "hand", quest.onward_hand);
    s += line(8, role, "hand_reply", quest.onward_hand_reply);
    if (!quest.onward_hand_read.empty()) {
        s += line(8, role, "hand_read", quest.onward_hand_read);
    }
    s += t(7) + "</Elements>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    // onward_soul's gender is not on the quest. The holder's is the nearest one kept.
    return voiced_dialogue(s, quest.target_gender, quest.onward_soul);
}

std::vector<std::pair<std::string, std::string>> onward_localization(const std::string& modid,
                                                                     const Quest& raw) {
    if (!raw.carries_on()) return {};
    const Quest quest = with_holder_lines(raw);
    auto key = [&](const char* field) {
        return quest_key(modid, quest.id, std::string("onward_") + field);
    };
    std::vector<std::pair<std::string, std::string>> rows = {
        {key("hand"), quest.onward_hand}, {key("hand_reply"), quest.onward_hand_reply}};
    if (!quest.onward_hand_read.empty()) {
        rows.emplace_back(key("hand_read"), quest.onward_hand_read);
    }
    return rows;
}

std::string emit_helper_dialogue(const std::string& modid, const Quest& raw) {
    // The one who can let Henry in (In the Stocks' Elsbeth, notes.md 13 Oct 2026): the
    // holder menu's shape -- a door and a menu -- under a role of her own, offered while
    // her optional objective is open (Port active) and our held conversation is not up.
    // The door row is money and no check (the shipped teachers' GetActorMoney condition),
    // offered until taken (Port letin, a graph bool off its own Out port, so a save keeps
    // it gone); its exit script takes the groschen (QuestHelper 'door') and the port opens
    // the holder's house. The key row is a Speech check at helper_skill and more money,
    // offered until won (Port keyed) and once a visit (!ThisSequenceUsed, the holder
    // menu's convention, so a lost check is not picked again until Henry comes back): won,
    // the port fires and the exit makes the key in his pocket (QuestHelper 'key'); lost,
    // the menu comes back without it. Then the way out.
    if (!raw.has_helper()) {
        throw std::runtime_error("quest " + raw.id + " has no helper");
    }
    const Quest quest = with_holder_lines(raw);
    const std::string node = helper_node(quest.id);
    const std::string role = xml_escape(helper_role(quest.id));
    const std::string hold = xml_escape(dialogue_hold_key(modid, "talk"));
    const std::string tier = skill_tier(quest.helper_skill.empty() ? "hard" : quest.helper_skill);
    auto key = [&](const char* field) {
        return xml_escape(quest_key(modid, quest.id, std::string("helper_") + field));
    };
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    auto line = [&](int depth, const std::string& who, const char* field, const std::string& words) {
        return talk_response(depth, who, key(field), words);
    };
    auto prompt = [&](int depth, const char* field, const std::string& words) {
        return t(depth) + "<UiPrompt StringName=\"" + key(field) + "\" Text=\"" + xml_escape(words) +
               "\" />\r\n";
    };
    auto helped = [&](const char* what) {
        return std::string("Moonshine.QuestHelper('") + quest.id + "', '" + what + "')";
    };
    auto stage = [&](const std::string& what) {
        return "Moonshine.QuestStage('" + quest.id + "', 'helper " + what + "')";
    };
    std::string s = skald_header(modid);
    s += t(2) + "<FaderDialog Name=\"" + node + "\">\r\n";
    s += t(3) + "<Ports>\r\n";
    s += t(4) + "<Port Name=\"active\" Direction=\"In\" Type=\"bool\" />\r\n";
    s += t(4) + "<Port Name=\"letin\" Direction=\"In\" Type=\"bool\" />\r\n";
    if (quest.has_key()) s += t(4) + "<Port Name=\"keyed\" Direction=\"In\" Type=\"bool\" />\r\n";
    s += t(4) + "<Port Name=\"door\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    if (quest.has_key()) s += t(4) + "<Port Name=\"key\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    // The threat won: the house opens as on the door's port, with the journal's own line.
    if (quest.has_helper_threat()) s += t(4) + "<Port Name=\"scared\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    // Fired by every row that ends the talk, paid or not: Henry has spoken to her, which is
    // what her objective asks (notes.md 14 Oct 2026: it stayed open after the door was
    // bought, since it closed only with the quest).
    s += t(4) + "<Port Name=\"spoken\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    s += t(3) + "</Ports>\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (helper)") + "\" />\r\n";
    s += t(3) + kMenuDialogue;
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"General\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    s += t(6) + "<Sequence EntryCondition=\"Port('active') AND gvar('" + xml_escape(talking_variable(modid)) +
         "')!=1\" EndType=\"Decision\" Name=\"open\" ExitScript=\"" + stage("open") + "\">\r\n";
    s += prompt(7, "open", quest.helper_open);
    s += t(7) + "<Elements>\r\n";
    s += line(8, "HENRY", "open", quest.helper_open);
    s += line(8, role, "open_reply", quest.helper_open_reply);
    s += t(7) + "</Elements>\r\n";
    s += t(7) + "<Decision Name=\"menu\" Priority=\"General\">\r\n";
    s += t(8) + "<Sequences>\r\n";
    // The door: money, once.
    s += t(9) + "<Sequence EntryCondition=\"!Port('letin') AND GetActorMoney()[0] &gt;= " +
         std::to_string(quest.helper_door_price) + "\" EndType=\"EndDialogue\" Name=\"door\" ExitScript=\"" +
         helped("door") + "\">\r\n";
    s += prompt(10, "door", quest.helper_door);
    s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"door\" />\r\n" + t(11) + "<Port Name=\"spoken\" />\r\n" +
         t(10) + "</Triggers>\r\n";
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "door", quest.helper_door);
    s += line(11, role, "door_yes", quest.helper_door_yes);
    s += t(10) + "</Elements>\r\n";
    s += t(9) + "</Sequence>\r\n";
    // The key: a check and more money, once a visit until won.
    if (quest.has_key()) {
        s += t(9) + "<Sequence EntryCondition=\"!Port('keyed') AND !ThisSequenceUsed() AND GetActorMoney()[0] &gt;= " +
             std::to_string(quest.helper_key_price) + "\" EndType=\"Decision\" SkillCheckType=\"" +
             speech_check(quest.skill) + "\" Type=\"Skillcheck\" SkillCheck=\"" + tier + "\" Name=\"key\" ExitScript=\"" +
             stage("row key") + "\">\r\n";
        s += prompt(10, "key", quest.helper_key);
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "key", quest.helper_key);
        s += t(10) + "</Elements>\r\n";
        s += t(10) + "<Decision Name=\"key_out\" Priority=\"General\">\r\n";
        s += t(11) + "<Sequences>\r\n";
        s += t(12) + "<Sequence EndType=\"EndDialogue\" SkillcheckCondition=\"Success\" Name=\"key_yes\" ExitScript=\"" +
             helped("key") + "\">\r\n";
        s += t(13) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) + "\" />\r\n";
        s += t(13) + "<Triggers>\r\n" + t(14) + "<Port Name=\"key\" />\r\n" + t(14) + "<Port Name=\"spoken\" />\r\n" +
             t(13) + "</Triggers>\r\n";
        s += t(13) + "<Elements>\r\n";
        s += line(14, role, "key_yes", quest.helper_key_yes);
        s += t(13) + "</Elements>\r\n";
        s += t(12) + "</Sequence>\r\n";
        s += t(12) + "<Sequence EndType=\"GoTo\" GoToDecision=\"menu\" SkillcheckCondition=\"Fail\" Name=\"key_no\" ExitScript=\"" +
             stage("refused key") + "\">\r\n";
        s += t(13) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) + "\" />\r\n";
        s += t(13) + "<Elements>\r\n";
        s += line(14, role, "key_no", quest.helper_key_no);
        s += t(13) + "</Elements>\r\n";
        s += t(12) + "</Sequence>\r\n";
        s += t(11) + "</Sequences>\r\n";
        s += t(10) + "</Decision>\r\n";
        s += t(9) + "</Sequence>\r\n";
    }
    // The threat (bugs.txt 18 Nov 2026: "be able to threaten Elsbeth to avoid paying her"): a
    // coerce check at the same tier, once a visit until the door is open one way or the
    // other (!Port('letin')). Won, its own port opens the house as the door's does (the
    // graph's letin bool hears both) with the journal's scared line, and the exit takes no
    // money (QuestHelper 'scared'); lost, the menu comes back without it, and the door is
    // still for sale.
    if (quest.has_helper_threat()) {
        s += t(9) + "<Sequence EntryCondition=\"!Port('letin') AND !ThisSequenceUsed()\" EndType=\"Decision\" "
                    "SkillCheckType=\"dread\" Type=\"Skillcheck\" SkillCheck=\"" + tier + "\" Name=\"threat\" ExitScript=\"" +
             stage("row threat") + "\">\r\n";
        s += prompt(10, "threat", quest.helper_threat);
        s += t(10) + "<Elements>\r\n";
        s += line(11, "HENRY", "threat", quest.helper_threat);
        s += t(10) + "</Elements>\r\n";
        s += t(10) + "<Decision Name=\"threat_out\" Priority=\"General\">\r\n";
        s += t(11) + "<Sequences>\r\n";
        s += t(12) + "<Sequence EndType=\"EndDialogue\" SkillcheckCondition=\"Success\" Name=\"threat_yes\" ExitScript=\"" +
             helped("scared") + "\">\r\n";
        s += t(13) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) + "\" />\r\n";
        s += t(13) + "<Triggers>\r\n" + t(14) + "<Port Name=\"scared\" />\r\n" + t(14) + "<Port Name=\"spoken\" />\r\n" +
             t(13) + "</Triggers>\r\n";
        s += t(13) + "<Elements>\r\n";
        s += line(14, role, "threat_yes", quest.helper_threat_yes);
        s += t(13) + "</Elements>\r\n";
        s += t(12) + "</Sequence>\r\n";
        s += t(12) + "<Sequence EndType=\"GoTo\" GoToDecision=\"menu\" SkillcheckCondition=\"Fail\" Name=\"threat_no\" ExitScript=\"" +
             stage("refused threat") + "\">\r\n";
        s += t(13) + "<UiPrompt StringName=\"" + hold + "\" Text=\"" + xml_escape(kHoldPrompt) + "\" />\r\n";
        s += t(13) + "<Elements>\r\n";
        s += line(14, role, "threat_no", quest.helper_threat_no);
        s += t(13) + "</Elements>\r\n";
        s += t(12) + "</Sequence>\r\n";
        s += t(11) + "</Sequences>\r\n";
        s += t(10) + "</Decision>\r\n";
        s += t(9) + "</Sequence>\r\n";
    }
    s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"leave\" ExitScript=\"" + stage("row leave") + "\">\r\n";
    s += prompt(10, "leave", quest.helper_leave);
    s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"spoken\" />\r\n" + t(10) + "</Triggers>\r\n";
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "leave", quest.helper_leave);
    s += line(11, role, "leave_reply", quest.helper_leave_reply);
    s += t(10) + "</Elements>\r\n";
    s += t(9) + "</Sequence>\r\n";
    s += t(8) + "</Sequences>\r\n";
    s += t(7) + "</Decision>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return voiced_dialogue(s, quest.helper_gender.empty() ? "female" : quest.helper_gender, quest.helper_soul);
}

std::vector<std::pair<std::string, std::string>> helper_localization(const std::string& modid,
                                                                     const Quest& raw) {
    if (!raw.has_helper()) return {};
    const Quest quest = with_holder_lines(raw);
    auto key = [&](const char* field) {
        return quest_key(modid, quest.id, std::string("helper_") + field);
    };
    std::vector<std::pair<std::string, std::string>> rows = {
        {key("open"), quest.helper_open},         {key("open_reply"), quest.helper_open_reply},
        {key("door"), quest.helper_door},         {key("door_yes"), quest.helper_door_yes},
        {key("leave"), quest.helper_leave},       {key("leave_reply"), quest.helper_leave_reply},
    };
    if (quest.has_key()) {
        rows.emplace_back(key("key"), quest.helper_key);
        rows.emplace_back(key("key_yes"), quest.helper_key_yes);
        rows.emplace_back(key("key_no"), quest.helper_key_no);
    }
    if (quest.has_helper_threat()) {
        rows.emplace_back(key("threat"), quest.helper_threat);
        rows.emplace_back(key("threat_yes"), quest.helper_threat_yes);
        rows.emplace_back(key("threat_no"), quest.helper_threat_no);
    }
    return rows;
}

std::string emit_counsel_dialogue(const std::string& modid, const Quest& raw) {
    // The one with the argument (Blind Pride's Brother Thomas at Sedletz, bugs.txt 18 Nov
    // 2026): a menu under a role of their own, offered while their optional objective is
    // open (Port active: from the accept until Henry has asked, or the errand ends) and
    // our held conversation is not up. One row that matters: Henry asks, they answer at
    // length, the talk ends, the port fires (the graph's journal line and the objective
    // closed) and the exit notes it in the store (QuestCounsel), which opens the holder
    // menu's learned row. Then the way out.
    if (!raw.has_counsel()) {
        throw std::runtime_error("quest " + raw.id + " has no counsel");
    }
    const Quest quest = with_holder_lines(raw);
    const std::string node = counsel_node(quest.id);
    const std::string role = xml_escape(counsel_role(quest.id));
    auto key = [&](const char* field) {
        return xml_escape(quest_key(modid, quest.id, std::string("counsel_") + field));
    };
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    auto line = [&](int depth, const std::string& who, const char* field, const std::string& words) {
        return talk_response(depth, who, key(field), words);
    };
    auto prompt = [&](int depth, const char* field, const std::string& words) {
        return t(depth) + "<UiPrompt StringName=\"" + key(field) + "\" Text=\"" + xml_escape(words) +
               "\" />\r\n";
    };
    auto stage = [&](const std::string& what) {
        return "Moonshine.QuestStage('" + quest.id + "', 'counsel " + what + "')";
    };
    std::string s = skald_header(modid);
    s += t(2) + "<FaderDialog Name=\"" + node + "\">\r\n";
    s += t(3) + "<Ports>\r\n";
    s += t(4) + "<Port Name=\"active\" Direction=\"In\" Type=\"bool\" />\r\n";
    s += t(4) + "<Port Name=\"asked\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    s += t(4) + "<Port Name=\"heard\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    s += t(3) + "</Ports>\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (counsel)") + "\" />\r\n";
    s += t(3) + kMenuDialogue;
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"General\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    s += t(6) + "<Sequence EntryCondition=\"Port('active') AND gvar('" + xml_escape(talking_variable(modid)) +
         "')!=1\" EndType=\"Decision\" Name=\"open\" ExitScript=\"" + stage("open") + "\">\r\n";
    s += prompt(7, "open", quest.counsel_open);
    s += t(7) + "<Elements>\r\n";
    s += line(8, "HENRY", "open", quest.counsel_open);
    s += line(8, role, "open_reply", quest.counsel_open_reply);
    s += t(7) + "</Elements>\r\n";
    s += t(7) + "<Decision Name=\"menu\" Priority=\"General\">\r\n";
    s += t(8) + "<Sequences>\r\n";
    // The answer in parts (bugs.txt 19 Nov 2026: Brother Thomas's filled the screen). The
    // ask row gives the first part; after each part but the last a decision of two rows,
    // "Go on" for the next part and "I've got to go" to leave with the counsel's word and
    // the notes; the last part ends the talk with the notes and the Scholarship reward
    // (the heard port). Every way out is the counsel asked (QuestCounsel, the asked port):
    // the notes say the rest. One part, and the talk is as it was: the ask row ends it.
    const std::vector<std::string> parts = quest.counsel_parts();
    const int n = static_cast<int>(parts.size());
    auto part_field = [](int k) { return "part_" + std::to_string(k); };
    auto heard = [&](int depth) {
        return t(depth) + "<Triggers>\r\n" + t(depth + 1) + "<Port Name=\"asked\" />\r\n" + t(depth + 1) +
               "<Port Name=\"heard\" />\r\n" + t(depth) + "</Triggers>\r\n";
    };
    auto asked = [&](int depth) {
        return t(depth) + "<Triggers>\r\n" + t(depth + 1) + "<Port Name=\"asked\" />\r\n" + t(depth) + "</Triggers>\r\n";
    };
    // The part k (1-based) under its row: the last ends the dialogue heard out; the others
    // open the next decision. `depth` is the row's own.
    std::function<void(int, int, const char*, const std::string&)> part_row =
        [&](int k, int depth, const char* henry_field, const std::string& henry_words) {
            const bool last = k == n;
            const std::string name = k == 1 ? "ask" : "more_" + std::to_string(k);
            if (last) {
                s += t(depth) + "<Sequence EndType=\"EndDialogue\" Name=\"" + name +
                     "\" ExitScript=\"Moonshine.QuestCounsel('" + quest.id + "', true)\">\r\n";
            } else {
                s += t(depth) + "<Sequence EndType=\"Decision\" Name=\"" + name + "\" ExitScript=\"" +
                     stage("part " + std::to_string(k)) + "\">\r\n";
            }
            s += prompt(depth + 1, henry_field, henry_words);
            if (last) s += heard(depth + 1);
            s += t(depth + 1) + "<Elements>\r\n";
            s += line(depth + 2, "HENRY", henry_field, henry_words);
            const std::string pf = n == 1 ? std::string("ask_yes") : part_field(k);
            s += line(depth + 2, role, pf.c_str(), parts[static_cast<std::size_t>(k - 1)]);
            s += t(depth + 1) + "</Elements>\r\n";
            if (!last) {
                s += t(depth + 1) + "<Decision Name=\"more_dec_" + std::to_string(k) + "\" Priority=\"General\">\r\n";
                s += t(depth + 2) + "<Sequences>\r\n";
                part_row(k + 1, depth + 3, "more", quest.counsel_more);
                s += t(depth + 3) + "<Sequence EndType=\"EndDialogue\" Name=\"go_" + std::to_string(k) +
                     "\" ExitScript=\"Moonshine.QuestCounsel('" + quest.id + "', false)\">\r\n";
                s += prompt(depth + 4, "go", quest.counsel_go);
                s += asked(depth + 4);
                s += t(depth + 4) + "<Elements>\r\n";
                s += line(depth + 5, "HENRY", "go", quest.counsel_go);
                s += line(depth + 5, role, "go_reply", quest.counsel_go_reply);
                s += t(depth + 4) + "</Elements>\r\n";
                s += t(depth + 3) + "</Sequence>\r\n";
                s += t(depth + 2) + "</Sequences>\r\n";
                s += t(depth + 1) + "</Decision>\r\n";
            }
            s += t(depth) + "</Sequence>\r\n";
        };
    part_row(1, 9, "ask", quest.counsel_ask);
    s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"leave\" ExitScript=\"" + stage("row leave") + "\">\r\n";
    s += prompt(10, "leave", quest.counsel_leave);
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "leave", quest.counsel_leave);
    s += line(11, role, "leave_reply", quest.counsel_leave_reply);
    s += t(10) + "</Elements>\r\n";
    s += t(9) + "</Sequence>\r\n";
    s += t(8) + "</Sequences>\r\n";
    s += t(7) + "</Decision>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return voiced_dialogue(s, quest.counsel_gender.empty() ? "male" : quest.counsel_gender, quest.counsel_soul);
}

std::vector<std::pair<std::string, std::string>> counsel_localization(const std::string& modid,
                                                                      const Quest& raw) {
    if (!raw.has_counsel()) return {};
    const Quest quest = with_holder_lines(raw);
    auto key = [&](const char* field) {
        return quest_key(modid, quest.id, std::string("counsel_") + field);
    };
    std::vector<std::pair<std::string, std::string>> rows{
        {key("open"), quest.counsel_open},         {key("open_reply"), quest.counsel_open_reply},
        {key("ask"), quest.counsel_ask},           {key("ask_yes"), quest.counsel_ask_yes},
        {key("leave"), quest.counsel_leave},       {key("leave_reply"), quest.counsel_leave_reply},
    };
    // The answer in parts, and Henry's rows between them (emit_counsel_dialogue).
    const std::vector<std::string> parts = quest.counsel_parts();
    if (parts.size() > 1) {
        for (std::size_t k = 0; k < parts.size(); ++k) {
            rows.emplace_back(key(("part_" + std::to_string(k + 1)).c_str()), parts[k]);
        }
        rows.emplace_back(key("more"), quest.counsel_more);
        rows.emplace_back(key("go"), quest.counsel_go);
        rows.emplace_back(key("go_reply"), quest.counsel_go_reply);
    }
    return rows;
}

std::string emit_alt_dialogue(const std::string& modid, const Quest& raw) {
    if (!raw.has_alt()) {
        throw std::runtime_error("quest " + raw.id + " has no alt_soul");
    }
    const Quest quest = with_holder_lines(raw);
    const std::string node = alt_node(quest.id);
    const std::string role = xml_escape(alt_role(quest.id));
    auto key = [&](const char* field) {
        return xml_escape(quest_key(modid, quest.id, std::string("alt_") + field));
    };
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    auto line = [&](int depth, const std::string& who, const char* field, const std::string& words) {
        return talk_response(depth, who, key(field), words);
    };
    auto prompt = [&](int depth, const char* field, const std::string& words) {
        return t(depth) + "<UiPrompt StringName=\"" + key(field) + "\" Text=\"" + xml_escape(words) +
               "\" />\r\n";
    };
    const std::string a_open = !quest.alt_open.empty() ? quest.alt_open : ("Excuse me. I came about " + quest.giver_name + ".");
    const std::string a_open_reply = !quest.alt_open_reply.empty() ? quest.alt_open_reply : std::string("Aye? What about them?");
    const std::string a_leave = !quest.alt_leave.empty() ? quest.alt_leave : std::string("Never mind. I'll come back.");
    const std::string a_leave_reply = !quest.alt_leave_reply.empty() ? quest.alt_leave_reply : std::string("Suit yourself.");

    std::string s = skald_header(modid);
    s += t(2) + "<FaderDialog Name=\"" + node + "\">\r\n";
    s += t(3) + "<Ports>\r\n";
    s += t(4) + "<Port Name=\"active\" Direction=\"In\" Type=\"bool\" />\r\n";
    s += t(4) + "<Port Name=\"paid\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    s += t(3) + "</Ports>\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (alt)") + "\" />\r\n";
    s += t(3) + kMenuDialogue;
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"General\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    s += t(6) + "<Sequence EntryCondition=\"Port('active') AND gvar('" + xml_escape(talking_variable(modid)) +
         "')!=1\" EndType=\"Decision\" Name=\"open\" ExitScript=\"Moonshine.QuestStage('" + quest.id + "', 'alt open')\">\r\n";
    s += prompt(7, "open", a_open);
    s += t(7) + "<Elements>\r\n";
    s += line(8, "HENRY", "open", a_open);
    s += line(8, role, "open_reply", a_open_reply);
    s += t(7) + "</Elements>\r\n";
    s += t(7) + "<Decision Name=\"menu\" Priority=\"General\">\r\n";
    s += t(8) + "<Sequences>\r\n";
    s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed() AND GetActorMoney()[0] &gt;= " +
         std::to_string(quest.alt_groschen) + "\" EndType=\"EndDialogue\" Name=\"pay\" ExitScript=\"Moonshine.QuestAltPaid('" +
         quest.id + "')\">\r\n";
    s += prompt(10, "pay", quest.alt_pay);
    s += t(10) + "<Triggers>\r\n" + t(11) + "<Port Name=\"paid\" />\r\n" + t(10) + "</Triggers>\r\n";
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "pay", quest.alt_pay);
    s += line(11, role, "pay_yes", quest.alt_pay_yes);
    s += t(10) + "</Elements>\r\n";
    s += t(9) + "</Sequence>\r\n";
    s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"leave\" ExitScript=\"Moonshine.QuestStage('" + quest.id +
         "', 'alt leave')\">\r\n";
    s += prompt(10, "leave", a_leave);
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "leave", a_leave);
    s += line(11, role, "leave_reply", a_leave_reply);
    s += t(10) + "</Elements>\r\n";
    s += t(9) + "</Sequence>\r\n";
    s += t(8) + "</Sequences>\r\n";
    s += t(7) + "</Decision>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return voiced_dialogue(s, quest.alt_gender.empty() ? "male" : quest.alt_gender, quest.alt_soul);
}

std::vector<std::pair<std::string, std::string>> alt_localization(const std::string& modid,
                                                                  const Quest& raw) {
    if (!raw.has_alt()) return {};
    const Quest quest = with_holder_lines(raw);
    auto key = [&](const char* field) {
        return quest_key(modid, quest.id, std::string("alt_") + field);
    };
    const std::string a_open = !quest.alt_open.empty() ? quest.alt_open : ("Excuse me. I came about " + quest.giver_name + ".");
    const std::string a_open_reply = !quest.alt_open_reply.empty() ? quest.alt_open_reply : std::string("Aye? What about them?");
    const std::string a_leave = !quest.alt_leave.empty() ? quest.alt_leave : std::string("Never mind. I'll come back.");
    const std::string a_leave_reply = !quest.alt_leave_reply.empty() ? quest.alt_leave_reply : std::string("Suit yourself.");
    return {
        {key("open"), a_open},
        {key("open_reply"), a_open_reply},
        {key("pay"), quest.alt_pay},
        {key("pay_yes"), quest.alt_pay_yes},
        {key("leave"), a_leave},
        {key("leave_reply"), a_leave_reply},
    };
}

namespace {
struct GoldBadgeSpec {
    int subtype;
    const char* tag;
    const char* label;
    const char* guid;
};
constexpr GoldBadgeSpec kGoldBadges[] = {
    {0, "badge_0", "Gold Headstart badge", "b9d08c7e-94cf-48ea-a82e-6abdf8c48b33"},
    {1, "badge_1", "Priest's Advantage badge", "d9d807a4-58d1-4504-a904-7c2c8d15c092"},
    {2, "badge_2", "Gold Defence badge", "b26e6c86-2970-4106-a25b-9e4ffa181972"},
    {3, "badge_3", "Gold Emperor's badge", "24da7902-d6be-4410-b774-e8907fe71714"},
    {4, "badge_4", "Gold Resurrection badge", "b26e6c86-2970-4106-a25b-9e4ffa181979"},
    {5, "badge_5", "Gold Doppelganger badge", "1ee30641-d703-4556-80d9-db9ece7cbfd3"},
    {6, "badge_6", "Gold Warlord badge", "a16e6c86-2970-4106-a25b-9f4ffa181983"},
    {7, "badge_7", "Gold Might badge", "6d2453f5-e251-4604-ae1e-863322604399"},
    {8, "badge_8", "Gold Fortune badge", "d55221a0-e40c-11ec-8fea-0242ac120002"},
    {9, "badge_9", "Gold Transmutation badge", "f16e6c86-2970-4106-a21c-9f4ffa181983"},
    {10, "badge_10", "Gold Swap-out badge", "6692bde3-cd11-48e6-a796-06e6cda4a690"},
};
}  // namespace

std::string emit_yara_dialogue(const std::string& modid, const Quest& raw) {
    if (!raw.has_dice_debtor()) {
        throw std::runtime_error("quest " + raw.id + " has no dice debtor");
    }
    const Quest quest = with_holder_lines(raw);
    const std::string node = yara_node(quest.id);
    const std::string role = xml_escape(yara_role(quest.id));
    auto key = [&](const std::string& field) {
        return xml_escape(quest_key(modid, quest.id, "yara_" + field));
    };
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    auto line = [&](int depth, const std::string& who, const std::string& field, const std::string& words) {
        return talk_response(depth, who, key(field), words);
    };
    auto prompt = [&](int depth, const std::string& field, const std::string& words) {
        return t(depth) + "<UiPrompt StringName=\"" + key(field) + "\" Text=\"" + xml_escape(words) + "\" />\r\n";
    };
    const std::string y_open = quest.yara_open;
    const std::string y_outrage = quest.yara_outrage;
    const std::string y_intim = !quest.yara_intimidate.empty()
                                    ? quest.yara_intimidate
                                    : std::string("Pay up, or I'll knock the teeth out of your head.");
    const std::string y_intim_reply = !quest.yara_intimidate_reply.empty()
                                          ? quest.yara_intimidate_reply
                                          : std::string("Ha! Touch a hair on my head and you won't leave this tavern alive, lad. I'm among friends here.");
    const std::string y_const = !quest.yara_constance.empty()
                                    ? quest.yara_constance
                                    : std::string("Forget the priest. That coin is old Constance's life savings, and he threw her out.");
    const std::string y_const_reply = !quest.yara_constance_reply.empty()
                                          ? quest.yara_constance_reply
                                          : std::string("Old Constance? God's wounds, I didn't know he'd been staking her savings. I'll put thirty groschen in her hand myself. For the other fifty, put up twenty-five and play me for it, and I'll lend you any golden badge you like for the game.");
    const std::string y_play_offer = !quest.yara_play_offer.empty()
                                         ? quest.yara_play_offer
                                         : std::string("It's a deal. Lend me a golden badge and let's roll for the fifty groschen.");
    const std::string y_ui_play_offer = "Play Yara for 50 groschen (25 groschen)";
    const std::string y_no_coin = !quest.yara_play_not_enough.empty()
                                      ? quest.yara_play_not_enough
                                      : std::string("Come back when you've got twenty-five groschen to put on the board.");
    const std::string y_no_table = !quest.yara_play_not_at_table.empty()
                                       ? quest.yara_play_not_at_table
                                       : std::string("Catch me when I'm sitting at the dice table and we'll roll for it.");
    const std::string y_start = !quest.yara_play_start.empty()
                                    ? quest.yara_play_start
                                    : std::string("Good choice. Keep it clean, and give it back when we're done. Let's roll.");
    const std::string y_rematch = !quest.yara_rematch.empty()
                                      ? quest.yara_rematch
                                      : std::string("About that fifty groschen for Constance. I'm ready to play you for it.");
    const std::string y_leave = !quest.yara_leave.empty() ? quest.yara_leave : std::string("I'll leave it for now.");
    const std::string y_leave_reply = !quest.yara_leave_reply.empty() ? quest.yara_leave_reply : std::string("You know where to find me.");
    const std::string v_table = xml_escape(quest_flag_variable(modid, quest.id, "yara_table"));
    const std::string v_won = xml_escape(quest_flag_variable(modid, quest.id, "yara_won"));
    const std::string v_direct = xml_escape(quest_flag_variable(modid, quest.id, "yara_direct"));
    const std::string not_talking = "gvar('" + xml_escape(talking_variable(modid)) + "')!=1";

    auto emit_play_decision = [&](int depth, const std::string& dec_name, const std::string& badge_dec_name) {
        std::string p;
        p += t(depth) + "<Decision Name=\"" + dec_name + "\" Priority=\"General\">\r\n";
        p += t(depth + 1) + "<Sequences>\r\n";
        // Option 1: Henry has >= 25 groschen and Yara is at the dice table -> choose any golden badge
        p += t(depth + 2) + "<Sequence EntryCondition=\"GetActorMoney()[0] &gt;= 25 AND gvar('" + v_table +
             "')==1\" EndType=\"Decision\" Name=\"" + dec_name + "_pick\">\r\n";
        p += prompt(depth + 3, "ui_play_offer", y_ui_play_offer);
        p += t(depth + 3) + "<Elements>\r\n";
        p += line(depth + 4, "HENRY", "play_offer", y_play_offer);
        p += t(depth + 3) + "</Elements>\r\n";
        p += t(depth + 3) + "<Decision Name=\"" + badge_dec_name + "\" Priority=\"General\">\r\n";
        p += t(depth + 4) + "<Sequences>\r\n";
        for (const GoldBadgeSpec& b : kGoldBadges) {
            p += t(depth + 5) + "<Sequence EndType=\"EndDialogue\" Name=\"" + badge_dec_name + "_" + b.tag +
                 "\" ExitScript=\"Moonshine.CharityStartDice('" + quest.id + "', " + std::to_string(b.subtype) +
                 ", '" + b.guid + "')\">\r\n";
            p += prompt(depth + 6, b.tag, b.label);
            p += t(depth + 6) + "<Triggers>\r\n" + t(depth + 7) + "<Port Name=\"start_dice_" +
                 std::to_string(b.subtype) + "\" />\r\n" + t(depth + 6) + "</Triggers>\r\n";
            p += t(depth + 6) + "<Elements>\r\n";
            p += line(depth + 7, role, "play_start", y_start);
            p += t(depth + 6) + "</Elements>\r\n";
            p += t(depth + 5) + "</Sequence>\r\n";
        }
        p += t(depth + 5) + "<Sequence EndType=\"EndDialogue\" Name=\"" + badge_dec_name + "_cancel\">\r\n";
        p += prompt(depth + 6, "leave", y_leave);
        p += t(depth + 6) + "<Elements>\r\n";
        p += line(depth + 7, "HENRY", "leave", y_leave);
        p += line(depth + 7, role, "leave_reply", y_leave_reply);
        p += t(depth + 6) + "</Elements>\r\n";
        p += t(depth + 5) + "</Sequence>\r\n";
        p += t(depth + 4) + "</Sequences>\r\n";
        p += t(depth + 3) + "</Decision>\r\n";
        p += t(depth + 2) + "</Sequence>\r\n";
        // Option 2: Henry is short on coin
        p += t(depth + 2) + "<Sequence EntryCondition=\"GetActorMoney()[0] &lt; 25\" EndType=\"EndDialogue\" Name=\"" +
             dec_name + "_nocoin\">\r\n";
        p += prompt(depth + 3, "ui_play_offer", y_ui_play_offer);
        p += t(depth + 3) + "<Elements>\r\n";
        p += line(depth + 4, role, "play_not_enough", y_no_coin);
        p += t(depth + 3) + "</Elements>\r\n";
        p += t(depth + 2) + "</Sequence>\r\n";
        // Option 3: Yara isn't at his dice table right now
        p += t(depth + 2) + "<Sequence EntryCondition=\"GetActorMoney()[0] &gt;= 25 AND gvar('" + v_table +
             "')!=1\" EndType=\"EndDialogue\" Name=\"" + dec_name + "_notable\">\r\n";
        p += prompt(depth + 3, "ui_play_offer", y_ui_play_offer);
        p += t(depth + 3) + "<Elements>\r\n";
        p += line(depth + 4, role, "play_not_at_table", y_no_table);
        p += t(depth + 3) + "</Elements>\r\n";
        p += t(depth + 2) + "</Sequence>\r\n";
        // Option 4: Decline for now
        p += t(depth + 2) + "<Sequence EndType=\"EndDialogue\" Name=\"" + dec_name + "_later\">\r\n";
        p += prompt(depth + 3, "leave", y_leave);
        p += t(depth + 3) + "<Elements>\r\n";
        p += line(depth + 4, "HENRY", "leave", y_leave);
        p += line(depth + 4, role, "leave_reply", y_leave_reply);
        p += t(depth + 3) + "</Elements>\r\n";
        p += t(depth + 2) + "</Sequence>\r\n";
        p += t(depth + 1) + "</Sequences>\r\n";
        p += t(depth) + "</Decision>\r\n";
        return p;
    };

    std::string s = skald_header(modid);
    s += t(2) + "<FaderDialog Name=\"" + node + "\">\r\n";
    s += t(3) + "<Ports>\r\n";
    s += t(4) + "<Port Name=\"active\" Direction=\"In\" Type=\"bool\" />\r\n";
    for (const GoldBadgeSpec& b : kGoldBadges) {
        s += t(4) + "<Port Name=\"start_dice_" + std::to_string(b.subtype) + "\" Direction=\"Out\" Type=\"trigger\" />\r\n";
    }
    s += t(3) + "</Ports>\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (Dicer Yara)") + "\" />\r\n";
    s += t(3) + kMenuDialogue;
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"General\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    // First visit (before mentioning Constance): outrage -> menu (intimidate / Constance / leave)
    s += t(6) + "<Sequence EntryCondition=\"Port('active') AND gvar('" + v_direct + "')!=1 AND " + not_talking +
         "\" EndType=\"Decision\" Name=\"open\" ExitScript=\"Moonshine.QuestStage('" + quest.id + "', 'yara open'); Moonshine.CharityUpdateYaraTable('" + quest.id + "')\">\r\n";
    s += prompt(7, "open", y_open);
    s += t(7) + "<Elements>\r\n";
    s += line(8, "HENRY", "open", y_open);
    s += line(8, role, "outrage", y_outrage);
    s += t(7) + "</Elements>\r\n";
    s += t(7) + "<Decision Name=\"yara_menu\" Priority=\"General\">\r\n";
    s += t(8) + "<Sequences>\r\n";
    // Intimidate: Yara laughs it off ("among friends") and returns to menu
    s += t(9) + "<Sequence EntryCondition=\"!ThisSequenceUsed()\" EndType=\"GoTo\" GoToDecision=\"yara_menu\" Name=\"intimidate\">\r\n";
    s += prompt(10, "intimidate", y_intim);
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "intimidate", y_intim);
    s += line(11, role, "intimidate_reply", y_intim_reply);
    s += t(10) + "</Elements>\r\n";
    s += t(9) + "</Sequence>\r\n";
    // Mention Constance: Yara softens, agrees to give 30 direct, offers 25-for-50 dice with gold badge loan
    s += t(9) + "<Sequence EndType=\"Decision\" Name=\"constance\" ExitScript=\"Moonshine.CharityYaraDirect('" +
         quest.id + "')\">\r\n";
    s += prompt(10, "constance", y_const);
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "constance", y_const);
    s += line(11, role, "constance_reply", y_const_reply);
    s += t(10) + "</Elements>\r\n";
    s += emit_play_decision(10, "play_dec", "badge_dec");
    s += t(9) + "</Sequence>\r\n";
    // Leave
    s += t(9) + "<Sequence EndType=\"EndDialogue\" Name=\"leave\">\r\n";
    s += prompt(10, "leave", y_leave);
    s += t(10) + "<Elements>\r\n";
    s += line(11, "HENRY", "leave", y_leave);
    s += line(11, role, "leave_reply", y_leave_reply);
    s += t(10) + "</Elements>\r\n";
    s += t(9) + "</Sequence>\r\n";
    s += t(8) + "</Sequences>\r\n";
    s += t(7) + "</Decision>\r\n";
    s += t(6) + "</Sequence>\r\n";
    // Return visit (after softening, before winning the 50 groschen game)
    s += t(6) + "<Sequence EntryCondition=\"Port('active') AND gvar('" + v_direct + "')==1 AND gvar('" + v_won +
         "')!=1 AND " + not_talking + "\" EndType=\"Decision\" Name=\"rematch\">\r\n";
    s += prompt(7, "rematch", y_rematch);
    s += t(7) + "<Elements>\r\n";
    s += line(8, "HENRY", "rematch", y_rematch);
    s += t(7) + "</Elements>\r\n";
    s += emit_play_decision(7, "rematch_play_dec", "rematch_badge_dec");
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return voiced_dialogue(s, "male", quest.yara_soul);
}

std::vector<std::pair<std::string, std::string>> yara_localization(const std::string& modid,
                                                                   const Quest& raw) {
    if (!raw.has_dice_debtor()) return {};
    const Quest quest = with_holder_lines(raw);
    auto key = [&](const std::string& field) {
        return quest_key(modid, quest.id, "yara_" + field);
    };
    std::vector<std::pair<std::string, std::string>> rows = {
        {key("open"), quest.yara_open},
        {key("outrage"), quest.yara_outrage},
        {key("intimidate"), !quest.yara_intimidate.empty() ? quest.yara_intimidate : "Pay up, or I'll knock the teeth out of your head."},
        {key("intimidate_reply"), !quest.yara_intimidate_reply.empty() ? quest.yara_intimidate_reply : "Ha! Touch a hair on my head and you won't leave this tavern alive, lad. I'm among friends here."},
        {key("constance"), !quest.yara_constance.empty() ? quest.yara_constance : "Forget the priest. That coin is old Constance's life savings, and he threw her out."},
        {key("constance_reply"), !quest.yara_constance_reply.empty() ? quest.yara_constance_reply : "Old Constance? God's wounds, I didn't know he'd been staking her savings. I'll put thirty groschen in her hand myself. For the other fifty, put up twenty-five and play me for it, and I'll lend you any golden badge you like for the game."},
        {key("ui_play_offer"), "Play Yara for 50 groschen (25 groschen)"},
        {key("play_offer"), !quest.yara_play_offer.empty() ? quest.yara_play_offer : "It's a deal. Lend me a golden badge and let's roll for the fifty groschen."},
        {key("play_not_enough"), !quest.yara_play_not_enough.empty() ? quest.yara_play_not_enough : "Come back when you've got twenty-five groschen to put on the board."},
        {key("play_not_at_table"), !quest.yara_play_not_at_table.empty() ? quest.yara_play_not_at_table : "Catch me when I'm sitting at the dice table and we'll roll for it."},
        {key("play_start"), !quest.yara_play_start.empty() ? quest.yara_play_start : "Good choice. Keep it clean, and give it back when we're done. Let's roll."},
        {key("rematch"), !quest.yara_rematch.empty() ? quest.yara_rematch : "About that fifty groschen for Constance. I'm ready to play you for it."},
        {key("leave"), !quest.yara_leave.empty() ? quest.yara_leave : "I'll leave it for now."},
        {key("leave_reply"), !quest.yara_leave_reply.empty() ? quest.yara_leave_reply : "You know where to find me."},
    };
    for (const GoldBadgeSpec& b : kGoldBadges) {
        rows.emplace_back(key(b.tag), b.label);
    }
    return rows;
}

std::string emit_clue_dialogue(const std::string& modid, const Quest& quest, std::size_t index) {
    if (index == 0 || index > quest.clues.size()) {
        throw std::runtime_error("quest " + quest.id + " clue index out of range");
    }
    const Quest::Clue& clue = quest.clues[index - 1];
    const std::string node = clue_node(quest.id, index);
    const std::string role = xml_escape(clue_role(quest.id, index));
    const std::string v_open = clue_var(modid, quest.id, index);
    const std::string pfx = "clue_" + std::to_string(index) + "_";
    auto key = [&](const char* field) {
        return xml_escape(quest_key(modid, quest.id, pfx + field));
    };
    const std::string ask_text =
        "Have you seen " + quest.giver_name + "'s " +
        (quest.item_name.empty() ? std::string("animal") : quest.item_name) + "?";
    const std::string reply_text =
        !clue.text.empty() ? clue.text : std::string("I saw it heading off down the lane not long ago.");
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    std::string s = skald_header(modid);
    s += t(2) + "<FaderDialog Name=\"" + node + "\">\r\n";
    s += t(3) + "<Text Text=\"" + xml_escape(quest.name + " (clue " + std::to_string(index) + ")") + "\" />\r\n";
    s += t(3) + kMenuDialogue;
    s += t(4) + "<Decision Name=\"dec1\" Priority=\"General\">\r\n";
    s += t(5) + "<Sequences>\r\n";
    s += t(6) + "<Sequence EntryCondition=\"gvar('" + xml_escape(v_open) + "')==1 AND gvar('" +
         xml_escape(talking_variable(modid)) + "')!=1\" EndType=\"EndDialogue\" Name=\"ask\" "
         "ExitScript=\"Moonshine.QuestCommand('" + quest.id + "', 'clue', true, '" +
         lua_escape(clue.soul) + "')\">\r\n";
    s += t(7) + "<UiPrompt StringName=\"" + key("ask") + "\" Text=\"" + xml_escape(ask_text) + "\" />\r\n";
    s += t(7) + "<Elements>\r\n";
    s += talk_response(8, "HENRY", key("ask"), ask_text);
    s += talk_response(8, role, key("reply"), reply_text);
    s += t(7) + "</Elements>\r\n";
    s += t(6) + "</Sequence>\r\n";
    s += t(5) + "</Sequences>\r\n";
    s += t(4) + "</Decision>\r\n";
    s += t(3) + "</Dialogue>\r\n";
    s += t(2) + "</FaderDialog>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return voiced_dialogue(s, clue.gender.empty() ? "female" : clue.gender, clue.soul);
}

std::vector<std::pair<std::string, std::string>> clue_localization(const std::string& modid,
                                                                   const Quest& quest) {
    std::vector<std::pair<std::string, std::string>> rows;
    const std::string ask_text =
        "Have you seen " + quest.giver_name + "'s " +
        (quest.item_name.empty() ? std::string("animal") : quest.item_name) + "?";
    for (std::size_t i = 1; i <= quest.clues.size(); ++i) {
        const Quest::Clue& clue = quest.clues[i - 1];
        const std::string pfx = "clue_" + std::to_string(i) + "_";
        const std::string reply_text =
            !clue.text.empty() ? clue.text : std::string("I saw it heading off down the lane not long ago.");
        rows.emplace_back(quest_key(modid, quest.id, pfx + "ask"), ask_text);
        rows.emplace_back(quest_key(modid, quest.id, pfx + "reply"), reply_text);
    }
    return rows;
}


}  // namespace kcd2
