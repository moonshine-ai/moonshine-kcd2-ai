#include "doctest.h"
#include "emit.hpp"

#include <stdexcept>
#include <string>
#include <vector>

using namespace kcd2;

TEST_CASE("emit_conversation_lua validates inputs") {
    ScreenText screen;
    CHECK_THROWS_AS(
        emit_conversation_lua("moonshine_names", {}, "ROLE", "META", "", screen, {}, {}),
        std::runtime_error);

    ScreenText bad_mode;
    bad_mode.mode = "bogus";
    CHECK_THROWS_AS(
        emit_conversation_lua("moonshine_names", {}, "ROLE", "META", "", bad_mode, {"/tmp/in"}, {}),
        std::runtime_error);

    ScreenText bad_ms;
    bad_ms.repaint_millis = 0;
    CHECK_THROWS_AS(
        emit_conversation_lua("moonshine_names", {}, "ROLE", "META", "", bad_ms, {"/tmp/in"}, {}),
        std::runtime_error);
}

TEST_CASE("emit_conversation_lua emits hot-reloadable Lua with all major subsystems") {
    Persona p{"kh_baker_01", "Jan the Baker", "hh1", "male", false, false, "11111111-1111-1111-1111-111111111111",
              "kutnohorsko"};
    GuardSoul g{"kh_guard_01", "Watchman", "male", "kh_center"};
    LocateSoul ls{"kh_baker_01", "Jan the Baker", "11111111-1111-1111-1111-111111111111", "kutnohorsko"};
    DanceSoul ds{"kh_dancer_01", "female", "wench", "", "young", "", false};
    QaNpc qa;
    qa.id = 1;
    qa.soul_name = "kh_baker_01";
    qa.full_name = "Jan the Baker";
    qa.gender = "male";
    qa.level = "kutnohorsko";
    qa.favor.present = true;
    qa.favor.task_kind = "loan";
    qa.favor.task_groschen = 10;

    Quest q;
    q.id = "abcdef012345";
    q.kind = "retrieve";
    q.giver_soul = "kh_baker_01";
    q.giver_name = "Jan the Baker";
    q.target_soul = "kh_smith_01";
    q.target_name = "Karel";
    q.level = "kutnohorsko";
    q.item_class = "33333333-3333-3333-3333-333333333333";
    q.name = "Test Errand";

    ScreenText screen;
    screen.mode = "caption";
    const std::string lua = emit_conversation_lua(
        "moonshine_names", {p}, "MOONSHINE_SPEAKER", "MOONSHINE_TALKER", "Hold B to leave",
        screen, {"/tmp/moonshine"}, {q}, {ls}, {g}, {"story_npc_1"}, {qa}, {ds});

    CHECK(lua.find("Moonshine = Moonshine or {}") != std::string::npos);
    CHECK(lua.find("Moonshine.hotGen") != std::string::npos);
    CHECK(lua.find("[\"kh_baker_01\"]=true") != std::string::npos);
    CHECK(lua.find("[\"kh_guard_01\"]=\"kh_center\"") != std::string::npos);
    CHECK(lua.find("function Moonshine.FreshState(") != std::string::npos);
    CHECK(lua.find("function Moonshine.NpcOrder(") != std::string::npos);
    CHECK(lua.find("function Moonshine.StickThrow(") != std::string::npos);
    CHECK(lua.find("function Moonshine.WatchDuel(") != std::string::npos);
    CHECK(lua.find("function Moonshine.Step(") != std::string::npos);
    CHECK(lua.find("function Moonshine.WatchTick(") != std::string::npos);
    CHECK(lua.find("function Moonshine.QuestCommand(") != std::string::npos);
    CHECK(lua.find("function Moonshine.Install(") != std::string::npos);
    // Hot-reload guard wraps state initialisers
    CHECK(lua.find(" == nil then Moonshine.") != std::string::npos);
}
