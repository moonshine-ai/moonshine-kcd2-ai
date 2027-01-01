// Language registry for all 16 retail Kingdom Come: Deliverance II languages.
//
// Maps KCD2's g_language names (English, German, Czech, Chineses, Chineset, ...) and ISO
// codes (en, de, cs, zh-Hans, zh-Hant, ...) to:
//   - Moonshine streaming STT availability (STT is only enabled on languages that have a
//     Moonshine streaming STT model; others are typing-only)
//   - Non-Latin Moonshine STT max_tokens_per_second override (13.0)
//   - Primary local TTS engine hint (phonon / piper / kokoro)
//   - Period-appropriate 1403 Bohemia system-prompt language & register directive
//   - UTF-8-safe string truncation helper so logs and CLI output never split multi-byte chars.
#ifndef MOONSHINE_LANGUAGE_H
#define MOONSHINE_LANGUAGE_H

#include <cstddef>
#include <filesystem>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace moonshine {

struct Persona;

struct LanguageInfo {
    std::string_view code;             // canonical ISO-like code: "en", "de", "cs", "zh-Hans", ...
    std::string_view kcd2_name;        // KCD2 Localization/<name>_xml.pak & g_language value
    std::string_view english_name;     // "English", "German", "Czech", ...
    std::string_view native_name;      // "English", "Deutsch", "Čeština", ...
    bool kcd2_full_audio = false;      // true for KCD2's 6 full-audio languages
    std::string_view stt_model;        // Moonshine streaming STT model name, or empty (typing-only)
    float stt_max_tokens_per_sec = 0;  // 13.0f for non-Latin Moonshine streaming models, else 0
    std::string_view tts_engine;       // "phonon", "piper", or "kokoro"
    std::string_view prompt_directive; // appended to shared_prefix for non-English languages
};

// All 16 retail KCD2 languages (verified against KCD2 1.5 Localization/*_xml.pak).
const std::vector<LanguageInfo>& all_languages();

// Look up a language by ISO code ("de", "cs", "zh-Hans", "pt-BR"), KCD2 g_language name
// ("German", "Czech", "Chineses", "Chineset"), or English name, case-insensitively.
// Returns nullptr for unknown tags or "auto".
const LanguageInfo* find_language(std::string_view tag);

// True if this language has a Moonshine streaming STT model enabled.
bool language_has_streaming_stt(std::string_view tag);

// Canonical code for a language tag, defaulting to "en" if empty, "auto", or unknown.
std::string_view canonical_language_code(std::string_view tag);

// Truncates `text` to at most `max_bytes` bytes without splitting a UTF-8 code point.
std::string utf8_truncate(std::string_view text, std::size_t max_bytes);

// In-memory EN -> Target string overlay loaded from <Language>.tsv (exported by
// tools/translate_dialog.py --export-tsv). Used by moonshine_app to serve localized
// greetings, seed answers, remarks, and quest dialogue for non-English languages.
class TranslationOverlay {
public:
    bool load(const std::filesystem::path& tsv_path, std::string_view language_code);
    void clear();

    bool empty() const { return map_.empty(); }
    std::size_t size() const { return map_.size(); }
    const std::string& language() const { return language_; }

    // Returns the translated text for `en`, or `en` unchanged if not present.
    std::string translate(std::string_view en) const;
    // Translates `s` in place if a match exists.
    void translate_in_place(std::string& s) const;

private:
    std::string language_;
    std::unordered_map<std::string, std::string> map_;
};

// Locates <Language>.tsv (e.g. German.tsv, Czech.tsv) beside `db_path` (translations/ or
// build/translations/) or under the current working directory. Empty if not found or English.
std::filesystem::path find_translation_tsv(std::string_view language,
                                           const std::filesystem::path& db_path = {});

// Applies `tr` to a Persona's pregenerated player-visible dialogue (greeting, scripted
// answers, remarks, and quest offer/thanks) while leaving `persona.sheet` in English for
// the LLM.
void apply_translations(Persona& persona, const TranslationOverlay& tr);

}  // namespace moonshine

#endif  // MOONSHINE_LANGUAGE_H
