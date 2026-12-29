#include "doctest.h"
#include "emit.hpp"

#include <set>
#include <string>
#include <vector>

using namespace kcd2;

namespace {

Quest make_retrieve_quest(const std::string& id = "a1b2c3d4e5f6") {
    Quest q;
    q.id = id;
    q.kind = "retrieve";
    q.giver_soul = "kh_giver_01";
    q.giver_name = "Marek";
    q.giver_guid = "11111111-1111-1111-1111-111111111111";
    q.giver_gender = "male";
    q.target_soul = "kh_holder_01";
    q.target_name = "Petr";
    q.target_guid = "22222222-2222-2222-2222-222222222222";
    q.target_gender = "male";
    q.level = "kutnohorsko";
    q.item_class = "33333333-3333-3333-3333-333333333333";
    q.item_name = "work axe";
    q.reward_tier = "01 Few beers";
    q.reward_groschen = 25;
    q.skill = "persuade";
    q.difficulty = "easy";
    q.name = "The Borrowed Axe";
    q.description = "Marek wants his axe back.";
    q.objective = "Get the axe from Petr.";
    q.log_started = "Marek asked me to fetch his axe.";
    q.log_completed = "I returned the axe to Marek.";
    q.log_giver_dead = "Marek is dead.";
    q.log_abandoned = "I gave up on Marek's axe.";
    q.log_completed_persuaded = "I talked Petr into returning the axe.";
    q.giver_opener = "Good day, traveler.";
    q.giver_offer = "Could you fetch my axe from Petr?";
    return q;
}

}  // namespace

TEST_CASE("quest_commands, quest_beats, and quest_set_fingerprint are deterministic") {
    Quest q = make_retrieve_quest();
    const auto cmds = quest_commands(q);
    REQUIRE(cmds.size() >= 3);
    CHECK(cmds[0] == "accept");
    CHECK(cmds[1] == "complete");
    CHECK(cmds[2] == "complete_persuaded");

    const auto beats = quest_beats({q});
    REQUIRE(beats.size() == cmds.size());
    CHECK(beats[0].code == 1);
    CHECK(quest_port(beats[0]) == "q_a1b2c3d4e5f6_accept");
    CHECK(quest_variable("moonshine_names") == "moonshine_names_quest");

    // Fingerprint is order-independent (sorts IDs internally)
    const std::string fp1 = quest_set_fingerprint({"b", "a", "c"});
    const std::string fp2 = quest_set_fingerprint({"c", "a", "b"});
    CHECK(fp1 == fp2);
    CHECK(fp1.size() == 16);
}

TEST_CASE("quest GUID token classes are distinct per token kind") {
    Quest q = make_retrieve_quest();
    const std::vector<std::string> classes = {
        token_class(q),        cowed_class(q),         sprung_class(q),
        door_accept_class(q),  yard_class(q),          warn_class(q),
        warned_off_class(q),   taken_class(q),         paper_class(q),
        read_class(q),         counsel_notes_class(q), hail_class(q),
        street_class(q),       mark_shown_class(q),
        mark_hidden_class(q),  look_on_class(q),       look_off_class(q),
        giver_closed_class(q), giver_open_class(q),    link_open_class(q),
        key_class(q),          search_class(q),        inspect_class(q),
        stakeout_denied_class(q),
        clue_class(q, 1),      clue_shown_class(q, 1), clue_hidden_class(q, 1),
        self_class(q, 1),      self_class(q, 2),
    };
    std::set<std::string> uniq(classes.begin(), classes.end());
    CHECK(uniq.size() == classes.size());
    CHECK(stakeout_caught_class(q).size() == 36);
    for (const auto& c : classes) {
        CHECK(c.size() == 36);
    }
}

TEST_CASE("quest_runs groups same-giver chained quests and splits different-giver quests") {
    Quest q1 = make_retrieve_quest("111111111111");
    Quest q2 = make_retrieve_quest("222222222222");
    q2.after_quest_id = q1.id;
    Quest q3 = make_retrieve_quest("333333333333");
    q3.after_quest_id = q2.id;
    q3.giver_soul = "other_giver";

    const std::vector<Quest> quests = {q1, q2, q3};
    const auto runs = quest_runs(quests);
    REQUIRE(runs.size() == 2);
    CHECK(runs[0].legs.size() == 2);
    CHECK(runs[0].legs[0]->id == q1.id);
    CHECK(runs[0].legs[1]->id == q2.id);
    CHECK(runs[1].legs.size() == 1);
    CHECK(runs[1].legs[0]->id == q3.id);
    CHECK(run_head(runs, q2.id).id == q1.id);
    CHECK(find_same_giver_next(q1, quests)->id == q2.id);
    CHECK(find_same_giver_next(q2, quests) == nullptr);
}

TEST_CASE("emit_dialogue_project and emit_quest_level emit valid level wiring") {
    const std::string proj = emit_dialogue_project("moonshine_names");
    CHECK(proj.find("kutnohorsko.xml") != std::string::npos);
    CHECK(proj.find("trosecko.xml") != std::string::npos);
    CHECK(proj.find("klaster.xml") != std::string::npos);

    Quest q = make_retrieve_quest();
    Persona beggar{"beggar_1", "Old Pavel", "hh", "male", false, true, "aaaa1111-1111-1111-1111-111111111111", "kutnohorsko"};
    LocateSoul ls{"kh_baker", "Baker Jan", "bbbb2222-2222-2222-2222-222222222222", "kutnohorsko"};
    QaNpc qa;
    qa.id = 1;
    qa.soul_name = "kh_baker";
    qa.full_name = "Baker Jan";
    qa.level = "kutnohorsko";
    qa.favor.present = true;
    qa.favor.task_kind = "deliver";
    qa.favor.task_target_soul = "kh_smith";

    const std::string lvl =
        emit_quest_level("moonshine_names", "kutnohorsko", "talk", {beggar}, {q}, {ls}, true, {qa});
    CHECK(lvl.find("q_a1b2c3d4e5f6.xml") != std::string::npos);
    CHECK(lvl.find("guard_talk.xml") != std::string::npos);
    CHECK(lvl.find(locate_shard_node("kutnohorsko", 0) + ".xml") != std::string::npos);
    CHECK(lvl.find(qa_npc_quest_node(1) + ".xml") != std::string::npos);
    CHECK(lvl.find(thanks_node(false) + ".xml") != std::string::npos);
}

TEST_CASE("emit_quest emits retrieve, duel, seek, and chained run quest graphs") {
    Quest q = make_retrieve_quest();
    const std::string xml = emit_quest("moonshine_names", q);
    CHECK(xml.find("<Quest ") != std::string::npos);
    CHECK(xml.find("Name=\"accept\"") != std::string::npos);
    CHECK(xml.find("Name=\"complete\"") != std::string::npos);
    CHECK(xml.find(q.giver_guid) != std::string::npos);
    CHECK(xml.find(q.target_guid) != std::string::npos);

    // Duel quest with taunt & beg
    Quest duel = make_retrieve_quest("d0e1f2a3b4c5");
    duel.kind = "duel";
    duel.spot_pos = "100,200,30";
    duel.log_ambushed = "Ambushed in the yard!";
    duel.log_cowed = "He yielded.";
    duel.duel_taunt = "You dare come here?";
    duel.duel_taunt_reply = "Let's settle this.";
    duel.duel_beg = "Spare me!";
    duel.duel_spare = "Live, then.";
    duel.duel_spare_reply = "Thank you!";
    duel.duel_kill = "No mercy.";
    duel.duel_kill_reply = "Wait—";
    const std::string duel_xml = emit_quest("moonshine_names", duel);
    CHECK(duel_xml.find(taunt_node(duel.id)) != std::string::npos);
    CHECK(duel_xml.find(beg_node(duel.id)) != std::string::npos);
    CHECK(duel_xml.find(cowed_class(duel)) != std::string::npos);

    // Seek quest with clues and search mark
    Quest seek = make_retrieve_quest("5ee4c10e0001");
    seek.kind = "seek";
    seek.spot_pos = "10,20,5";
    seek.path = "1,2,3;10,20,5";
    seek.clue_text = "the hen yards";
    Quest::Clue c;
    c.soul = "kh_lene";
    c.guid = "44444444-4444-4444-4444-444444444444";
    c.name = "Lene";
    c.text = "She went to the hen yards.";
    seek.clues.push_back(c);
    seek.log_found = "Found the cat!";
    const std::string seek_xml = emit_quest("moonshine_names", seek);
    CHECK(seek_xml.find(kSearchMarkClass) != std::string::npos);
    CHECK(seek_xml.find(clue_class(seek, 1)) != std::string::npos);

    const auto loc = quest_localization("moonshine_names", q);
    CHECK(!loc.empty());
}

TEST_CASE("locate and QA favor quests emit valid XML and localization") {
    LocateSoul ls{"kh_smith", "Smith Karel", "55555555-5555-5555-5555-555555555555", "kutnohorsko"};
    CHECK(locate_level_code("trosecko") == 1);
    CHECK(locate_level_code("kutnohorsko") == 2);
    CHECK(locate_level_code("klaster") == 3);
    CHECK(locate_shard_count({ls}, "kutnohorsko") == 1);

    const std::string legacy = emit_locate_quest("moonshine_names", "kutnohorsko");
    CHECK(legacy.find("<Quest ") != std::string::npos);

    const std::string shard = emit_locate_shard_quest("moonshine_names", "kutnohorsko", 0, {&ls});
    CHECK(shard.find(ls.soul_guid) != std::string::npos);
    CHECK(shard.find(kLocateClearClass) != std::string::npos);

    CHECK(!locate_localization("moonshine_names", "kutnohorsko").empty());
    CHECK(!locate_souls_localization("moonshine_names", {ls}).empty());

    QaNpc qa;
    qa.id = 42;
    qa.soul_name = "kh_smith";
    qa.full_name = "Smith Karel";
    qa.level = "kutnohorsko";
    qa.favor.present = true;
    qa.favor.task_kind = "deliver";
    qa.favor.task_target_soul = "kh_baker";
    qa.favor.task_label = "Deliver parcel";
    CHECK(qa_has_quest(qa));
    const std::string qaf = emit_qa_npc_favor_quest(
        "moonshine_names", qa, "55555555-5555-5555-5555-555555555555",
        "66666666-6666-6666-6666-666666666666", "Baker Jan");
    CHECK(qaf.find(qa_npc_sel_class(42)) != std::string::npos);
    CHECK(!qa_npc_favor_localization("moonshine_names", qa, "Baker Jan").empty());
    CHECK(!emit_qa_favor_quest("moonshine_names", "kutnohorsko").empty());
    CHECK(!qa_favor_localization("moonshine_names", "kutnohorsko").empty());
}
