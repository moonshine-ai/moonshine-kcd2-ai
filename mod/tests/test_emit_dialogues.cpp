#include "doctest.h"
#include "emit.hpp"

#include <string>
#include <vector>

using namespace kcd2;

namespace {

Quest make_retrieve_with_expose() {
    Quest q;
    q.id = "deadbeef1234";
    q.kind = "retrieve";
    q.giver_soul = "kh_giver";
    q.giver_name = "Marek";
    q.giver_guid = "11111111-1111-1111-1111-111111111111";
    q.giver_gender = "male";
    q.target_soul = "kh_holder";
    q.target_name = "Petr";
    q.target_guid = "22222222-2222-2222-2222-222222222222";
    q.target_gender = "male";
    q.level = "kutnohorsko";
    q.item_class = "33333333-3333-3333-3333-333333333333";
    q.item_name = "silver cup";
    q.skill = "persuade";
    q.difficulty = "medium";
    q.name = "The Silver Cup";
    q.giver_opener = "Good day.";
    q.giver_offer = "Petr took my silver cup.";
    q.hail = "Hey there, friend!";
    // Expose + bedside + follow
    q.seen_with = "kh_witness";
    q.hour_from = 22;
    q.hour_to = 6;
    q.holder_expose = "I saw where you sleep.";
    q.holder_expose_yes = "Keep quiet and take it.";
    q.log_caught = "Caught Petr.";
    q.holder_followed = "Are you following me?!";
    q.holder_followed_reply = "Just walking.";
    q.log_followed = "Petr caught me following him.";
    q.holder_wake = "Wake up, Petr!";
    q.holder_wake_reply = "Who is there?!";
    q.holder_denounce = "I will tell everyone.";
    q.holder_denounce_reply = "No, wait!";
    q.holder_blackmail = "Pay me.";
    q.holder_blackmail_yes = "Here is coin.";
    q.holder_blackmail_no = "Never.";
    q.holder_open_denounced = "You again.";
    q.log_denounced = "Denounced Petr.";
    q.log_completed_denounced = "Completed denounced.";
    q.log_completed_exposed_paid = "Completed exposed paid.";
    q.blackmail_groschen = 50;
    // Counsel + alt + clue
    q.counsel_soul = "kh_counsel";
    q.counsel_guid = "44444444-4444-4444-4444-444444444444";
    q.counsel_name = "Brother Thomas";
    q.counsel_gender = "male";
    q.counsel_ask = "What argument should I use?";
    q.counsel_ask_yes = "Cite the canon.";
    q.holder_learned = "Brother Thomas says so.";
    q.holder_learned_yes = "Very well.";
    q.alt_soul = "kh_alt";
    q.alt_guid = "55555555-5555-5555-5555-555555555555";
    q.alt_name = "Havel";
    q.alt_gender = "male";
    q.alt_pay = "Cover his debt.";
    q.alt_pay_yes = "Done.";
    q.alt_groschen = 40;
    Quest::Clue c;
    c.soul = "kh_clue1";
    c.name = "Lene";
    c.gender = "female";
    c.text = "Try the yard.";
    q.clues.push_back(c);
    q.asides["intro"] = "Hmm, I should check around.";
    return q;
}

}  // namespace

TEST_CASE("emit_holder_dialogue and side dialogues emit expected Skald structures") {
    Quest q = make_retrieve_with_expose();
    const std::string holder = emit_holder_dialogue("moonshine_names", q);
    CHECK(holder.find("<FaderDialog") != std::string::npos);
    CHECK(holder.find(holder_role(q.id)) != std::string::npos);
    CHECK(holder.find("QuestHolderGave") != std::string::npos);
    CHECK(!holder_localization("moonshine_names", q).empty());

    CHECK(emit_followed_dialogue("moonshine_names", q).find("<ForcedDialog") != std::string::npos);
    CHECK(emit_bedside_dialogue("moonshine_names", q).find("<ForcedDialog") != std::string::npos);
    CHECK(emit_counsel_dialogue("moonshine_names", q).find(counsel_role(q.id)) != std::string::npos);
    CHECK(!counsel_localization("moonshine_names", q).empty());
    CHECK(emit_alt_dialogue("moonshine_names", q).find(alt_role(q.id)) != std::string::npos);
    CHECK(!alt_localization("moonshine_names", q).empty());
    CHECK(emit_clue_dialogue("moonshine_names", q, 1).find(clue_role(q.id, 1)) != std::string::npos);
    CHECK(!clue_localization("moonshine_names", q).empty());

    // Duel taunt & beg
    Quest duel = q;
    duel.kind = "duel";
    duel.log_ambushed = "Ambushed!";
    duel.log_cowed = "He yielded.";
    duel.duel_taunt = "Enough talk!";
    duel.duel_taunt_reply = "Draw!";
    duel.duel_beg = "I yield!";
    duel.duel_spare = "Run along.";
    duel.duel_spare_reply = "Bless you.";
    duel.duel_kill = "Too late.";
    duel.duel_kill_reply = "No!";
    CHECK(emit_taunt_dialogue("moonshine_names", duel).find("<ForcedDialog") != std::string::npos);
    CHECK(!taunt_localization("moonshine_names", duel).empty());
    CHECK(emit_beg_dialogue("moonshine_names", duel).find("<ForcedDialog") != std::string::npos);
    CHECK(!beg_localization("moonshine_names", duel).empty());

    // Onward (ask quest)
    Quest ask = q;
    ask.kind = "ask";
    ask.onward_soul = "kh_onward";
    ask.onward_name = "Vasek";
    CHECK(emit_onward_dialogue("moonshine_names", ask).find(onward_role(ask.id)) != std::string::npos);
    CHECK(!onward_localization("moonshine_names", ask).empty());

    // Helper (unyielding retrieve)
    Quest help = q;
    help.unyielding = true;
    help.helper_soul = "kh_helper";
    help.helper_name = "Elsbeth";
    help.helper_gender = "female";
    help.helper_door = "Let me in.";
    help.helper_door_yes = "Alright.";
    help.helper_door_price = 15;
    help.log_named = "Marek named Elsbeth.";
    help.objective_helper = "Speak to Elsbeth.";
    CHECK(emit_helper_dialogue("moonshine_names", help).find(helper_role(help.id)) != std::string::npos);
    CHECK(!helper_localization("moonshine_names", help).empty());
}

TEST_CASE("emit_giver_dialogue and giver_localization") {
    Quest q = make_retrieve_with_expose();
    const auto beats = quest_beats({q});
    const std::string giver = emit_giver_dialogue("moonshine_names", q, 6.0, beats);
    CHECK(giver.find("<FaderDialog") != std::string::npos);
    CHECK(giver.find(giver_role(q.id)) != std::string::npos);
    CHECK(giver.find(app_alive_variable("moonshine_names")) != std::string::npos);
    CHECK(!giver_localization("moonshine_names", q).empty());
}

TEST_CASE("emit_dialogue base and QA shard, emit_guard_dialogue, dance dialogues") {
    Quest q = make_retrieve_with_expose();
    const auto beats = quest_beats({q});

    const std::string base = emit_dialogue("moonshine_names", "talk", "MOONSHINE_SPEAKER", 6.0, beats);
    CHECK(base.find("<FaderDialog") != std::string::npos);
    CHECK(base.find("MOONSHINE_SPEAKER") != std::string::npos);
    CHECK(base.find(quest_port(beats[0])) != std::string::npos);
    CHECK(base.find(talking_variable("moonshine_names")) != std::string::npos);
    CHECK(base.find(face_variable("moonshine_names")) != std::string::npos);

    QaNpc qa;
    qa.id = 1;
    qa.soul_name = "kh_baker";
    qa.full_name = "Baker Jan";
    qa.gender = "male";
    qa.level = "kutnohorsko";
    qa.greet_first = "Good morning!";
    qa.greet_repeat = "Back again?";
    qa.about = "I bake bread.";
    QaPair pr;
    pr.slot = 1;
    pr.category = "trade";
    pr.question = "How is business?";
    pr.answer = "Flour is dear.";
    qa.pairs.push_back(pr);

    const std::string shard = emit_dialogue("moonshine_names", qa_dialogue_shard_node(1),
                                            qa_shard_role(1), 6.0, {}, {qa}, true, 1);
    CHECK(shard.find("<FaderDialog") != std::string::npos);
    CHECK(shard.find(qa_shard_role(1)) != std::string::npos);
    CHECK(shard.find("kh_baker") != std::string::npos);
    CHECK(!qa_localization("moonshine_names", {qa}).empty());

    const std::string guard = emit_guard_dialogue("moonshine_names", guard_dialogue_node(),
                                                  guard_role("moonshine_names"), 6.0);
    CHECK(guard.find("<FaderDialog") != std::string::npos);
    CHECK(guard.find(guard_find_prompt_key("moonshine_names")) != std::string::npos);

    const auto dance_files = emit_dance_dialogues_for_level("moonshine_names", "kutnohorsko");
    CHECK(!dance_files.empty());
    CHECK(!dance_localization("moonshine_names").empty());
}

TEST_CASE("bark, self, stick, and dance music dialogues") {
    Quest q = make_retrieve_with_expose();
    CHECK(emit_hail_dialogue("moonshine_names", q).find("ingame monolog") != std::string::npos);
    CHECK(emit_street_dialogue("moonshine_names", q).find("ingame monolog") != std::string::npos);
    CHECK(emit_thanks_dialogue("moonshine_names", "kutnohorsko", false).find("KOSTKAR_MUZ") != std::string::npos);
    CHECK(emit_thanks_dialogue("moonshine_names", "kutnohorsko", true).find("KOSTKAR_ZENA") != std::string::npos);
    CHECK(emit_stall_hail_dialogue("moonshine_names", 0, 0).find("ingame monolog") != std::string::npos);

    const auto sl = self_lines(q);
    REQUIRE(!sl.empty());
    CHECK(emit_self_dialogue("moonshine_names", q, sl[0]).find("HENRY") != std::string::npos);
    CHECK(self_seconds("short") >= kSelfMinSeconds);
    CHECK(talk_seconds("short") >= kTalkMinSeconds);

    CHECK(emit_stick_self_dialogue("moonshine_names", "kutnohorsko").find(stick_line_variable("moonshine_names")) !=
          std::string::npos);
    CHECK(!stick_self_localization("moonshine_names").empty());
    CHECK(emit_dance_music_dialogue("moonshine_names", "kutnohorsko").find(dance_music_variable("moonshine_names")) !=
          std::string::npos);
    CHECK(!dance_music_localization("moonshine_names").empty());
}
