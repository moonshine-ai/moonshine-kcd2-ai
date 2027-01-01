#include <doctest/doctest.h>

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "command.h"
#include "gamelog.h"
#include "language.h"
#include "listen.h"
#include "prompt.h"
#include "sentence.h"
#include "visemes.h"
#include "../gui/settings.h"

using namespace moonshine;

namespace {

bool is_valid_utf8(std::string_view s) {
    for (std::size_t i = 0; i < s.size();) {
        const unsigned char b = static_cast<unsigned char>(s[i]);
        std::size_t more = 0;
        if (b < 0x80) more = 0;
        else if ((b & 0xE0) == 0xC0) more = 1;
        else if ((b & 0xF0) == 0xE0) more = 2;
        else if ((b & 0xF8) == 0xF0) more = 3;
        else return false;
        if (i + more >= s.size()) return false;
        for (std::size_t k = 1; k <= more; ++k) {
            if ((static_cast<unsigned char>(s[i + k]) & 0xC0) != 0x80) return false;
        }
        i += more + 1;
    }
    return true;
}

}  // namespace

TEST_CASE("language registry covers all 16 retail KCD2 languages") {
    CHECK(all_languages().size() == 16);

    const LanguageInfo* de = find_language("German");
    REQUIRE(de != nullptr);
    CHECK(de->code == "de");
    CHECK(de->kcd2_name == "German");
    CHECK(de->stt_model == "small-streaming-de");
    CHECK(de->tts_engine == "phonon");

    const LanguageInfo* cs = find_language("Czech");
    REQUIRE(cs != nullptr);
    CHECK(cs->code == "cs");
    CHECK(cs->stt_model.empty());
    CHECK(cs->tts_engine == "piper");

    CHECK(find_language("Chineses")->code == "zh-Hans");
    CHECK(find_language("Chineset")->code == "zh-Hant");
    CHECK(find_language("zh-CN")->code == "zh-Hans");
    CHECK(find_language("cz")->code == "cs");
    CHECK(find_language("auto") == nullptr);
    CHECK(canonical_language_code("auto") == "en");
}

TEST_CASE("STT is strictly enabled only for languages with Moonshine streaming models") {
    CHECK(language_has_streaming_stt("en"));
    CHECK(language_has_streaming_stt("de"));
    CHECK(language_has_streaming_stt("es"));
    CHECK(language_has_streaming_stt("ja"));
    CHECK(language_has_streaming_stt("zh-Hans"));
    CHECK(language_has_streaming_stt("vi"));

    CHECK_FALSE(language_has_streaming_stt("cs"));
    CHECK_FALSE(language_has_streaming_stt("fr"));
    CHECK_FALSE(language_has_streaming_stt("pl"));
    CHECK_FALSE(language_has_streaming_stt("it"));
    CHECK_FALSE(language_has_streaming_stt("ru"));
    CHECK_FALSE(language_has_streaming_stt("tr"));

    CHECK(find_stt_model_for_language("cs").empty());
    CHECK(find_stt_model_for_language("fr").empty());
}

TEST_CASE("utf8_truncate never splits multi-byte characters") {
    const std::string cz = "Na co je dobrý heřmánek a rulík zlomocný?";
    for (std::size_t n = 0; n <= cz.size() + 2; ++n) {
        const std::string cut = utf8_truncate(cz, n);
        CHECK(cut.size() <= n);
        CHECK(is_valid_utf8(cut));
    }
    const std::string ja = "こんにちは、クッテンベルクへようこそ。";
    for (std::size_t n = 0; n <= ja.size() + 2; ++n) {
        const std::string cut = utf8_truncate(ja, n);
        CHECK(cut.size() <= n);
        CHECK(is_valid_utf8(cut));
    }
}

TEST_CASE("shared_prefix stays unchanged for English and appends directive for DE/CS") {
    const std::string en_default = shared_prefix("Bohemia 1403.");
    const std::string en_explicit = shared_prefix("Bohemia 1403.", "en");
    CHECK(en_default == en_explicit);

    const std::string de_prefix = shared_prefix("Bohemia 1403.", "de");
    CHECK(de_prefix.find("Deutsch") != std::string::npos);
    CHECK(de_prefix.find("Bohemia 1403.") == 0);

    const std::string cs_prefix = shared_prefix("Bohemia 1403.", "cs");
    CHECK(cs_prefix.find("češtinou") != std::string::npos);
}

TEST_CASE("sentence splitter handles CJK full-width terminators without spaces") {
    SentenceBuffer buf(1);
    std::vector<std::string> got = buf.push("これは最初の文です。次は二番目の文です！最後は質問ですか？");
    if (auto tail = buf.flush()) got.push_back(std::move(*tail));
    REQUIRE(got.size() == 3);
    CHECK(got[0] == "これは最初の文です。");
    CHECK(got[1] == "次は二番目の文です！");
    CHECK(got[2] == "最後は質問ですか？");
}

TEST_CASE("viseme table maps German, Czech, and French IPA sounds") {
    CHECK(viseme_of("ç") == "KG");
    CHECK(viseme_of("x") == "KG");
    CHECK(viseme_of("y") == "UW");
    CHECK(viseme_of("ø") == "OH");
    CHECK(viseme_of("pf") == "PBM");
    CHECK(viseme_of("ts") == "TD");
    CHECK(viseme_of("r̝") == "R");
    CHECK(viseme_of("ɲ") == "TD");
    CHECK(viseme_of("ɦ") == "KG");
    CHECK(viseme_of("ɑ̃") == "AA");
    CHECK(viseme_of("ɛ̃") == "EH");
    CHECK(viseme_of("ɔ̃") == "OH");
}

TEST_CASE("compact command grammar accepts UTF-8 targets") {
    const std::string grammar(kCompactCommandGrammar);
    CHECK(grammar.find("[A-Za-z") == std::string::npos);
    CHECK(grammar.find("[^\\r\\n\\t]") != std::string::npos);
}

TEST_CASE("GUI settings round-trip language selection") {
    gui::Settings s;
    CHECK(s.language.empty());
    s.language = "de";
    const std::string written = gui::merge_settings("", s);
    CHECK(written.find("language = de") != std::string::npos);
    const gui::Settings parsed = gui::parse_settings(written);
    CHECK(parsed.language == "de");
}

TEST_CASE("gamelog parses BRIDGE lang text and audio CVars") {
    const Event ev = classify("[Lua] [moonshine_names] BRIDGE lang text=German audio=German");
    CHECK(ev.marker == Marker::Lang);
    CHECK(ev.intent == "German");
    CHECK(ev.said == "German");
}

TEST_CASE("TranslationOverlay loads escaped TSV and applies to Persona dialogue without touching sheet") {
    const std::filesystem::path tmp = std::filesystem::temp_directory_path() / "moonshine_test_de.tsv";
    {
        std::ofstream out(tmp, std::ios::binary);
        out << "# comment\n";
        out << "Looking for a remedy?\\nCome closer.\tSucht Ihr ein Heilmittel?\\nKommt näher.\n";
        out << "I sell chamomile here.\tIch verkaufe hier Kamille.\n";
        out << "Here is the chalice.\tHier ist der Kelch.\n";
    }
    TranslationOverlay tr;
    REQUIRE(tr.load(tmp, "de"));
    CHECK(tr.size() == 3);
    CHECK(tr.language() == "de");
    CHECK(tr.translate("Looking for a remedy?\nCome closer.") == "Sucht Ihr ein Heilmittel?\nKommt näher.");
    CHECK(tr.translate("Untranslated line.") == "Untranslated line.");

    Persona p;
    p.sheet = "You are Else Bauer, a herbalist in Kuttenberg.";
    p.greeting = "Looking for a remedy?\nCome closer.";
    p.scripted.about = "I sell chamomile here.";
    p.quest_of.offer = "Here is the chalice.";
    apply_translations(p, tr);
    CHECK(p.sheet == "You are Else Bauer, a herbalist in Kuttenberg.");
    CHECK(p.greeting == "Sucht Ihr ein Heilmittel?\nKommt näher.");
    CHECK(p.scripted.about == "Ich verkaufe hier Kamille.");
    CHECK(p.quest_of.offer == "Hier ist der Kelch.");
    std::error_code ec;
    std::filesystem::remove(tmp, ec);
}
