#include "doctest.h"
#include "emit.hpp"

#include <string>
#include <vector>

using namespace kcd2;

TEST_CASE("letter_class encoding and emit_item_table / item_localization") {
    Quest q;
    q.id = "0123456789ab";
    q.kind = "retrieve";
    q.giver_soul = "g1";
    q.target_soul = "t1";
    q.item_class = kSearchMarkClass;
    q.item_name = "sucked egg";
    q.chest_pos = "10,20,30";
    q.chest_paper_name = "Torn Ledger";
    q.chest_paper = "Line one.\n\nLine two.";
    q.counsel_soul = "c1";
    q.counsel_guid = "44444444-4444-4444-4444-444444444444";
    q.counsel_ask = "What should I say?";
    q.counsel_ask_yes = "Say this.";
    q.holder_learned = "I spoke to Thomas.";
    q.holder_learned_yes = "Fine.";
    q.counsel_notes = "Brother Thomas's notes.";

    CHECK(letter_class(q, "123").rfind(letter_class_prefix(), 0) == 0);
    CHECK(letter_class(q, "123").size() == 36);
    CHECK(letter_class(q, "123") != letter_class(q, "321"));
    CHECK(letter_variant_name(q, "123").find("123") != std::string::npos);

    Persona beggar{"beg_1", "Old Jan", "hh", "male", false, true, "11111111-1111-1111-1111-111111111111", "kutnohorsko"};
    LocateSoul ls{"kh_a", "Anna", "22222222-2222-2222-2222-222222222222", "kutnohorsko"};
    QaNpc qa;
    qa.id = 7;
    qa.soul_name = "kh_a";
    qa.level = "kutnohorsko";
    qa.favor.present = true;
    qa.favor.task_kind = "deliver";

    const std::string table = emit_item_table("moonshine_names", {q}, {beggar}, {ls}, {qa});
    CHECK(table.find("<database") != std::string::npos);
    CHECK(table.find(paper_class(q)) != std::string::npos);
    CHECK(table.find(counsel_notes_class(q)) != std::string::npos);
    CHECK(table.find(thanks_class(beggar)) != std::string::npos);
    CHECK(table.find(qa_npc_sel_class(7)) != std::string::npos);
    CHECK(table.find(kStickBarkClass) != std::string::npos);
    CHECK(table.find(kDanceMusicClass) != std::string::npos);

    const auto loc = item_localization("moonshine_names", {q});
    CHECK(!loc.empty());
    bool saw_paper_page = false;
    bool saw_notes_page = false;
    for (const auto& kv : loc) {
        if (kv.first == paper_page_key("moonshine_names", q)) {
            saw_paper_page = true;
            CHECK(kv.second.find("Line one.") != std::string::npos);
        }
        if (kv.first == counsel_notes_page_key("moonshine_names", q)) {
            saw_notes_page = true;
            CHECK(kv.second.find("Brother Thomas") != std::string::npos);
        }
    }
    CHECK(saw_paper_page);
    CHECK(saw_notes_page);
}
