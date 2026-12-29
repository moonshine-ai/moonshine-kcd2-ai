#include "doctest.h"
#include "emit.hpp"

#include <map>
#include <stdexcept>
#include <string>
#include <vector>

using namespace kcd2;

TEST_CASE("basic key and role helpers") {
    CHECK(ui_name_key("moonshine_names", "kh_baker_01") == "moonshine_names_kh_baker_01");
    CHECK(conversation_hint_key("moonshine_names") == "moonshine_names_conversation");
    CHECK(favour_hint_key("moonshine_names") == "moonshine_names_favour");
    CHECK(say_hint_key("moonshine_names") == "moonshine_names_say_hint");
    CHECK(say_hint_text() == "Speak");

    CHECK(guard_role("moonshine_names") == "MOONSHINE_GUARD");
    CHECK(guard_metarole("moonshine_names") == "MOONSHINE_GUARD_META");
    CHECK(guard_dialogue_node() == "guard_talk");
    CHECK(guard_find_prompt_key("moonshine_names") == "moonshine_names_guard_find_prompt");
    CHECK(guard_find_prompt_text() == "Can you help me find someone?");

    CHECK(minstrel_role("moonshine_names") == "MOONSHINE_MINSTREL");
    CHECK(minstrel_metarole("moonshine_names") == "MOONSHINE_MINSTREL_META");
    CHECK(dance_silent_role("moonshine_names") == "MOONSHINE_DANCE_SILENT");
    CHECK(dance_silent_metarole("moonshine_names") == "MOONSHINE_DANCE_SILENT_META");
    CHECK(qa_shard_role(0) == "MOONSHINE_QA_0");
    CHECK(qa_shard_metarole(3) == "MOONSHINE_QA_3_META");
    CHECK(qa_dialogue_shard_node(15) == "talk_qa_15");
}

TEST_CASE("emit_storm_root with and without roles") {
    const std::string without_roles = emit_storm_root("moonshine_names", false);
    CHECK(without_roles.find("names\\moonshine_names.xml") != std::string::npos);
    CHECK(without_roles.find("roles\\moonshine_names.xml") == std::string::npos);

    const std::string with_roles = emit_storm_root("moonshine_names", true);
    CHECK(with_roles.find("names\\moonshine_names.xml") != std::string::npos);
    CHECK(with_roles.find("roles\\moonshine_names.xml") != std::string::npos);
}

TEST_CASE("emit_metarole_table and emit_role_table include base, guards, QA shards, and quest roles") {
    Quest q_ret;
    q_ret.id = "abcdef123456";
    q_ret.kind = "retrieve";
    q_ret.giver_soul = "giver_1";
    q_ret.target_soul = "holder_1";
    q_ret.counsel_soul = "counsel_1";
    q_ret.counsel_guid = "44444444-4444-4444-4444-444444444444";
    q_ret.counsel_ask = "Help me argue";
    q_ret.counsel_ask_yes = "Here is the point";
    q_ret.holder_learned = "Brother Thomas says";
    q_ret.holder_learned_yes = "Fine";
    q_ret.alt_soul = "alt_1";
    q_ret.alt_guid = "55555555-5555-5555-5555-555555555555";
    q_ret.alt_pay = "Pay him";
    q_ret.alt_pay_yes = "Done";
    q_ret.alt_groschen = 50;
    Quest::Clue c;
    c.soul = "clue_1";
    c.name = "Lene";
    c.text = "By the yard";
    q_ret.clues.push_back(c);

    Quest q_help;
    q_help.id = "112233445566";
    q_help.kind = "retrieve";
    q_help.giver_soul = "giver_2";
    q_help.target_soul = "holder_2";
    q_help.unyielding = true;
    q_help.helper_soul = "helper_1";
    q_help.helper_door = "Let me in";
    q_help.helper_door_yes = "Alright";
    q_help.helper_door_price = 10;
    q_help.log_named = "Named helper";
    q_help.objective_helper = "Speak to helper";

    Quest q_ask;
    q_ask.id = "665544332211";
    q_ask.kind = "ask";
    q_ask.giver_soul = "giver_3";
    q_ask.target_soul = "holder_3";
    q_ask.onward_soul = "onward_1";

    Quest q_duel;
    q_duel.id = "998877665544";
    q_duel.kind = "duel";
    q_duel.giver_soul = "giver_4";
    q_duel.target_soul = "holder_4";
    q_duel.log_ambushed = "Ambushed!";
    q_duel.duel_taunt = "Draw your blade!";

    const std::vector<Quest> quests = {q_ret, q_help, q_ask, q_duel};
    const std::string meta = emit_metarole_table("moonshine_names", "MOONSHINE_TALKER", quests, true);
    CHECK(meta.find("MOONSHINE_TALKER") != std::string::npos);
    CHECK(meta.find("MOONSHINE_GUARD_META") != std::string::npos);
    CHECK(meta.find("MOONSHINE_MINSTREL_META") != std::string::npos);
    CHECK(meta.find(holder_metarole(q_ret.id)) != std::string::npos);
    CHECK(meta.find(giver_metarole(q_ret.id)) != std::string::npos);
    CHECK(meta.find(helper_metarole(q_help.id)) != std::string::npos);
    CHECK(meta.find(counsel_metarole(q_ret.id)) != std::string::npos);
    CHECK(meta.find(alt_metarole(q_ret.id)) != std::string::npos);
    CHECK(meta.find(onward_metarole(q_ask.id)) != std::string::npos);
    CHECK(meta.find(taunt_metarole(q_duel.id)) != std::string::npos);
    CHECK(meta.find(clue_metarole(q_ret.id, 1)) != std::string::npos);
    CHECK(meta.find(qa_shard_metarole(0)) != std::string::npos);
    CHECK(meta.find(qa_shard_metarole(kQaDialogueShards - 1)) != std::string::npos);

    const std::string roles =
        emit_role_table("moonshine_names", "MOONSHINE_SPEAKER", "MOONSHINE_TALKER", quests, true);
    CHECK(roles.find("MOONSHINE_SPEAKER") != std::string::npos);
    CHECK(roles.find("MOONSHINE_GUARD") != std::string::npos);
    CHECK(roles.find(holder_role(q_ret.id)) != std::string::npos);
    CHECK(roles.find(giver_role(q_ret.id)) != std::string::npos);
    CHECK(roles.find(qa_shard_role(0)) != std::string::npos);

    CHECK_THROWS_AS(emit_role_table("moonshine_names", "bad role!", "MOONSHINE_TALKER", {}, false),
                    std::runtime_error);
}

TEST_CASE("emit_storm_roles grants speaker, quest, guard, dance, and QA shard roles") {
    Persona p1{"soul_a", "Jan", "hh1", "male", false, false, "guid-a", "kutnohorsko"};
    Persona p2{"soul_b", "Anna", "hh2", "female", false, false, "guid-b", "kutnohorsko"};
    GuardSoul g{"guard_1", "Watchman", "male", "kh_center"};
    DanceSoul ds{"dancer_1", "female", "wench", "", "young", "", true};
    QaNpc qa;
    qa.id = 5;
    qa.soul_name = "soul_a";
    qa.level = "kutnohorsko";

    std::size_t granted = 0;
    const std::string xml = emit_storm_roles(
        "moonshine_names", {p1, p2}, {"soul_a"}, "MOONSHINE_SPEAKER", {}, &granted, {g}, {ds}, {qa});
    CHECK(granted == 1);
    CHECK(xml.find("soul_a") != std::string::npos);
    CHECK(xml.find("MOONSHINE_SPEAKER") != std::string::npos);
    CHECK(xml.find(qa_shard_role(5 % kQaDialogueShards)) != std::string::npos);

    std::size_t granted_all = 0;
    const std::string xml_all = emit_storm_roles(
        "moonshine_names", {p1, p2}, {}, "MOONSHINE_SPEAKER", {}, &granted_all, {g}, {ds}, {qa});
    CHECK(granted_all == 2);
    CHECK(xml_all.find("guard_1") != std::string::npos);
    CHECK(xml_all.find("dancer_1") != std::string::npos);
}

TEST_CASE("emit_storm_rules respects rule_order and escapes XML") {
    Persona p{"soul_x", "Tom & Jerry", "hh", "male", false, false, "", "kutnohorsko"};
    const std::string r0 = emit_storm_rules("moonshine_names", {p}, 0);
    CHECK(r0.find("<rule name=\"moonshine_names_soul_x\">") != std::string::npos);
    CHECK(r0.find("order=") == std::string::npos);

    const std::string r5 = emit_storm_rules("moonshine_names", {p}, 5);
    CHECK(r5.find("<rule name=\"moonshine_names_soul_x\" order=\"5\">") != std::string::npos);
    CHECK(r5.find(ui_name_key("moonshine_names", "soul_x")) != std::string::npos);
}

TEST_CASE("emit_localization enforces UTF-8 no BOM, no XML declaration, CRLF, and XML escaping") {
    Persona p{"soul_1", "O'Brien & <Sons>", "hh", "male", false, false, "", "kutnohorsko"};
    const std::string xml = emit_localization("moonshine_names", {p}, {{"extra_key", "He said \"hi\""}});
    REQUIRE(xml.size() >= 7);
    CHECK_FALSE(static_cast<unsigned char>(xml[0]) == 0xEF);
    CHECK(xml.find("<?xml") == std::string::npos);
    CHECK(xml.rfind("<Table>\r\n", 0) == 0);
    CHECK(xml.find("</Table>\r\n") != std::string::npos);
    CHECK(xml.find("O'Brien &amp; &lt;Sons&gt;") != std::string::npos);
    CHECK(xml.find("He said &quot;hi&quot;") != std::string::npos);
}

TEST_CASE("emit_font_xml, emit_typing_actionmaps, apply_ui_prompts_to_xml, emit_manifest") {
    const std::string font = emit_font_xml("AlexanderQuill.ttf");
    CHECK(font.find("AlexanderQuill.ttf") != std::string::npos);

    CHECK(typing_actionmaps_path("moonshine_names") == "Libs/Config/moonshine_names_typing.xml");
    const std::string maps = emit_typing_actionmaps("moonshine_names");
    CHECK(maps.find("mtype_") != std::string::npos);
    CHECK(maps.find("mtalk") != std::string::npos);

    const std::string sample_xml =
        "<Sequence Name=\"s1\"><UiPrompt StringName=\"k_one\" Text=\"Long verbose text\" />"
        "<Response StringName=\"k_one\" Text=\"Long verbose text\" /></Sequence>";
    std::map<std::string, std::string> prompts = {{"k_one", "Short prompt"}};
    std::map<std::string, std::string> emitted;
    const std::string rewritten = apply_ui_prompts_to_xml(sample_xml, "moonshine_names", prompts, emitted);
    CHECK(rewritten.find("<UiPrompt StringName=\"ui_k_one\" Text=\"Short prompt\" />") != std::string::npos);
    CHECK(rewritten.find("<Response StringName=\"k_one\" Text=\"Long verbose text\" />") != std::string::npos);
    CHECK(emitted["ui_k_one"] == "Short prompt");

    const std::string manifest =
        emit_manifest("moonshine_names", "Moonshine", "Desc & more", "1.2.3", "Author", "1.5.*", "2026-12-28");
    CHECK(manifest.find("<modid>moonshine_names</modid>") != std::string::npos);
    CHECK(manifest.find("<kcd_version>1.5.*</kcd_version>") != std::string::npos);
    CHECK(manifest.find("Desc &amp; more") != std::string::npos);
}
