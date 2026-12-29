#include "doctest.h"
#include "emit_internal.hpp"

#include <stdexcept>
#include <string>

using namespace kcd2::detail;

TEST_CASE("xml_escape and xml_unescape round-trip special characters") {
    const std::string raw = "Tom & Jerry <\"friends\">";
    const std::string esc = xml_escape(raw);
    CHECK(esc == "Tom &amp; Jerry &lt;&quot;friends&quot;&gt;");
    CHECK(xml_unescape(esc) == raw);
}

TEST_CASE("lua_escape and lua_single escape quotes, backslashes, and newlines") {
    CHECK(lua_escape("a\"b\\c\nd\re") == "a\\\"b\\\\c\\nd\\re");
    CHECK(lua_single("can't\\do\nthis") == "'can\\'t\\\\do this'");
}

TEST_CASE("hot_reload_safe wraps simple state initialisers and leaves functions untouched") {
    const std::string src =
        "Moonshine.foo = {}\n"
        "Moonshine.count = 0\n"
        "Moonshine.flag = false\n"
        "Moonshine.constVal = 42\n"
        "function Moonshine.Bar() end\n";
    const std::string out = hot_reload_safe(src, "Moonshine");
    CHECK(out.find("if Moonshine.foo == nil then Moonshine.foo = {} end\n") != std::string::npos);
    CHECK(out.find("if Moonshine.count == nil then Moonshine.count = 0 end\n") != std::string::npos);
    CHECK(out.find("if Moonshine.flag == nil then Moonshine.flag = false end\n") != std::string::npos);
    // Non-sentinel constants and functions stay bare so hot reload updates them
    CHECK(out.find("\nMoonshine.constVal = 42\n") != std::string::npos);
    CHECK(out.find("function Moonshine.Bar() end\n") != std::string::npos);
}

TEST_CASE("lua_class_list, trim_number, require_identifier, and dance_level_nodes_for") {
    CHECK(lua_class_list("aaa, bbb ; ccc") == "\"aaa\", \"bbb\", \"ccc\"");
    CHECK(trim_number(6.0) == "6");
    CHECK(trim_number(1.5) == "1.5");
    CHECK(trim_number(2.25) == "2.25");

    CHECK_NOTHROW(require_identifier("MOONSHINE_SPEAKER_1", "role"));
    CHECK_THROWS_AS(require_identifier("", "role"), std::runtime_error);
    CHECK_THROWS_AS(require_identifier("bad role", "role"), std::runtime_error);

    CHECK(dance_level_nodes_for("kutnohorsko").size() == 8);
    CHECK(dance_level_nodes_for("trosecko").size() == 5);
    CHECK(dance_level_nodes_for("klaster").size() == 2);
}

TEST_CASE("voiced_dialogue injects VoiceScripted calls for non-empty responses") {
    const std::string xml =
        "<Sequence Name=\"s1\">"
        "<Response Role=\"NPC\"><Text StringName=\"k_1\" Text=\"Hello there.\" /></Response>"
        "</Sequence>";
    const std::string out = voiced_dialogue(xml, "male", "kh_baker");
    CHECK(out.find("VoiceScripted") != std::string::npos);
    CHECK(out.find("k_1") != std::string::npos);
    CHECK(out.find("kh_baker") != std::string::npos);
}
