#include "language.h"
#include "prompt.h"

#include <algorithm>
#include <cctype>
#include <fstream>

namespace moonshine {

namespace {

std::string norm_tag(std::string_view tag) {
    std::string out;
    out.reserve(tag.size());
    for (char c : tag) {
        unsigned char u = static_cast<unsigned char>(c);
        if (u == '_' || u == ' ') {
            out.push_back('-');
        } else {
            out.push_back(static_cast<char>(std::tolower(u)));
        }
    }
    return out;
}

}  // namespace

const std::vector<LanguageInfo>& all_languages() {
    static const std::vector<LanguageInfo> kLangs = {
        {"en", "English", "English", "English", true,
         "medium-streaming-en", 0.0f, "phonon", ""},

        {"de", "German", "German", "Deutsch", true,
         "small-streaming-de", 0.0f, "phonon",
         "Sprich ausschließlich natürliches, zeitgemäßes Deutsch (Böhmen, 1403). "
         "Verwende 'Ihr' oder 'Du', niemals das moderne höfliche 'Sie'. "
         "Verwende die offiziellen Namen (Kuttenberg, Troskowitz, Groschen, Heinrich). "
         "Antworte niemals auf Englisch, auch wenn Notizen auf Englisch stehen."},

        {"cs", "Czech", "Czech", "Čeština", true,
         "", 0.0f, "piper",
         "Mluv výhradně přirozenou, dobovou češtinou (Čechy, 1403). "
         "Používej přirozené vykání či tykání, mužský rod při oslovení Jindřicha "
         "a oficiální názvy (Kutná Hora, Troskovice, groše). "
         "Nikdy neodpovídej anglicky, i když jsou poznámky v angličtině."},

        {"fr", "French", "French", "Français", true,
         "", 0.0f, "phonon",
         "Parle uniquement un français naturel adapté à la Bohême de 1403. "
         "Utilise les noms officiels (Kuttenberg, Troskowitz, groschen, Henry). "
         "Ne réponds jamais en anglais, même si les notes sont en anglais."},

        {"es", "Spanish", "Spanish", "Español", true,
         "small-streaming-es", 0.0f, "phonon",
         "Habla únicamente en español natural y acorde a la Bohemia de 1403. "
         "Usa los nombres oficiales (Kutná Hora, Troskovice, groschen, Henry). "
         "Nunca respondas en inglés, aunque las notas estén en inglés."},

        {"ja", "Japanese", "Japanese", "日本語", true,
         "small-streaming-ja", 13.0f, "phonon",
         "必ず1403年のボヘミアにふさわしい自然な日本語のみで話してください。"
         "設定や括弧内のメモが英語であっても、絶対に英語で返答しないでください。"},

        {"it", "Italian", "Italian", "Italiano", false,
         "", 0.0f, "phonon",
         "Parla esclusivamente in italiano naturale adatto alla Boemia del 1403. "
         "Non rispondere mai in inglese, anche se le note sono in inglese."},

        {"pl", "Polish", "Polish", "Polski", false,
         "", 0.0f, "phonon",
         "Mów wyłącznie naturalną polszczyzną pasującą do Czech z 1403 roku. "
         "Używaj oficjalnych nazw (Kuttenberg, Troskowice, grosze, Henryk). "
         "Nigdy nie odpowiadaj po angielsku, nawet jeśli notatki są po angielsku."},

        {"pt-BR", "Portuguese", "Portuguese (Brazil)", "Português (Brasil)", false,
         "", 0.0f, "phonon",
         "Fale exclusivamente em português brasileiro natural adequado à Boêmia de 1403. "
         "Nunca responda em inglês, mesmo que as notas estejam em inglês."},

        {"ko", "Korean", "Korean", "한국어", false,
         "", 0.0f, "phonon",
         "반드시 1403년 보헤미아에 어울리는 자연스러운 한국어로만 대답하세요. "
         "설정이나 메모가 영어라도 절대 영어로 답하지 마세요."},

        {"zh-Hans", "Chineses", "Simplified Chinese", "简体中文", false,
         "tiny-streaming-zh", 13.0f, "kokoro",
         "请务必只使用符合1403年波希米亚背景的自然简体中文回答。"
         "即使设定和括号内的提示是英文，也绝不要用英文回复。"},

        {"zh-Hant", "Chineset", "Traditional Chinese", "繁體中文", false,
         "tiny-streaming-zh", 13.0f, "kokoro",
         "請務必只使用符合1403年波希米亞背景的自然繁體中文回答。"
         "即使設定和括號內的提示是英文，也絕不要用英文回覆。"},

        {"ru", "Russian", "Russian", "Русский", false,
         "", 0.0f, "piper",
         "Говори исключительно на естественном русском языке, подходящем для Богемии 1403 года. "
         "Никогда не отвечай по-английски, даже если заметки написаны на английском."},

        {"uk", "Ukrainian", "Ukrainian", "Українська", false,
         "", 0.0f, "piper",
         "Говори виключно природною українською мовою, відповідною до Богемії 1403 року. "
         "Ніколи не відповідай англійською, навіть якщо нотатки написані англійською."},

        {"tr", "Turkish", "Turkish", "Türkçe", false,
         "", 0.0f, "piper",
         "Yalnızca 1403 Bohemya'sına uygun doğal bir Türkçe ile konuş. "
         "Notlar İngilizce olsa bile asla İngilizce yanıt verme."},

        {"vi", "Vietnamese", "Vietnamese", "Tiếng Việt", false,
         "tiny-streaming-vi", 0.0f, "piper",
         "Chỉ nói bằng tiếng Việt tự nhiên, phù hợp với bối cảnh Bohemia năm 1403. "
         "Không bao giờ trả lời bằng tiếng Anh, ngay cả khi ghi chú bằng tiếng Anh."},
    };
    return kLangs;
}

const LanguageInfo* find_language(std::string_view tag) {
    if (tag.empty()) return nullptr;
    const std::string key = norm_tag(tag);
    if (key == "auto") return nullptr;
    // Common aliases for Chinese / Portuguese / Czech / German.
    std::string alias = key;
    if (key == "zh" || key == "zh-cn" || key == "chs" || key == "simplified-chinese") {
        alias = "zh-hans";
    } else if (key == "zh-tw" || key == "zh-hk" || key == "cht" || key == "traditional-chinese") {
        alias = "zh-hant";
    } else if (key == "pt" || key == "pt-pt" || key == "brazilian-portuguese") {
        alias = "pt-br";
    } else if (key == "cz") {
        alias = "cs";
    } else if (key == "ger" || key == "deu" || key == "de-de") {
        alias = "de";
    } else if (key == "en-us" || key == "en-gb") {
        alias = "en";
    }

    for (const LanguageInfo& info : all_languages()) {
        if (norm_tag(info.code) == alias ||
            norm_tag(info.kcd2_name) == alias ||
            norm_tag(info.english_name) == alias) {
            return &info;
        }
    }
    return nullptr;
}

bool language_has_streaming_stt(std::string_view tag) {
    const LanguageInfo* info = find_language(tag);
    return info != nullptr && !info->stt_model.empty();
}

std::string_view canonical_language_code(std::string_view tag) {
    const LanguageInfo* info = find_language(tag);
    return info != nullptr ? info->code : std::string_view("en");
}

std::string utf8_truncate(std::string_view text, std::size_t max_bytes) {
    if (text.size() <= max_bytes) return std::string(text);
    std::size_t cut = max_bytes;
    // Step back over any UTF-8 continuation bytes (10xxxxxx).
    while (cut > 0 && (static_cast<unsigned char>(text[cut]) & 0xC0u) == 0x80u) {
        --cut;
    }
    // If cut now lands on a multi-byte lead byte whose sequence would extend past max_bytes,
    // drop that incomplete lead byte too.
    if (cut > 0 && cut < text.size()) {
        const unsigned char lead = static_cast<unsigned char>(text[cut]);
        std::size_t seq_len = 1;
        if ((lead & 0xE0u) == 0xC0u) seq_len = 2;
        else if ((lead & 0xF0u) == 0xE0u) seq_len = 3;
        else if ((lead & 0xF8u) == 0xF0u) seq_len = 4;
        if (cut + seq_len > max_bytes) {
            // cut is the start of the sequence that doesn't fit, so truncating at cut is exact.
        }
    }
    return std::string(text.substr(0, cut));
}

namespace {

std::string unescape_tsv_field(std::string_view s) {
    std::string out;
    out.reserve(s.size());
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            const char n = s[i + 1];
            if (n == 'n') { out.push_back('\n'); ++i; continue; }
            if (n == 'r') { out.push_back('\r'); ++i; continue; }
            if (n == 't') { out.push_back('\t'); ++i; continue; }
            if (n == '\\') { out.push_back('\\'); ++i; continue; }
        }
        out.push_back(s[i]);
    }
    return out;
}

std::string_view trim_ascii(std::string_view s) {
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.front()))) s.remove_prefix(1);
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) s.remove_suffix(1);
    return s;
}

}  // namespace

bool TranslationOverlay::load(const std::filesystem::path& tsv_path, std::string_view language_code) {
    clear();
    std::ifstream in(tsv_path, std::ios::binary);
    if (!in) return false;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        const std::size_t tab = line.find('\t');
        if (tab == std::string::npos) continue;
        std::string key = unescape_tsv_field(std::string_view(line).substr(0, tab));
        std::string val = unescape_tsv_field(std::string_view(line).substr(tab + 1));
        if (!key.empty() && !val.empty()) {
            map_[std::move(key)] = std::move(val);
        }
    }
    language_ = std::string(canonical_language_code(language_code));
    return !map_.empty();
}

void TranslationOverlay::clear() {
    language_.clear();
    map_.clear();
}

std::string TranslationOverlay::translate(std::string_view en) const {
    if (map_.empty() || en.empty()) return std::string(en);
    const std::string key(trim_ascii(en));
    const auto it = map_.find(key);
    return it != map_.end() ? it->second : std::string(en);
}

void TranslationOverlay::translate_in_place(std::string& s) const {
    if (map_.empty() || s.empty()) return;
    const std::string key(trim_ascii(s));
    const auto it = map_.find(key);
    if (it != map_.end()) s = it->second;
}

std::filesystem::path find_translation_tsv(std::string_view language,
                                           const std::filesystem::path& db_path) {
    const LanguageInfo* info = find_language(language);
    if (info == nullptr || info->code == "en") return {};
    const std::string filename = std::string(info->kcd2_name) + ".tsv";
    namespace fs = std::filesystem;
    std::vector<fs::path> candidates;
    if (!db_path.empty()) {
        const fs::path dir = db_path.parent_path();
        candidates.push_back(dir / "translations" / filename);
        candidates.push_back(dir.parent_path() / "translations" / filename);
    }
    candidates.push_back(fs::path("translations") / filename);
    candidates.push_back(fs::path("build") / "translations" / filename);
    std::error_code ec;
    for (const fs::path& c : candidates) {
        if (fs::is_regular_file(c, ec)) return c;
    }
    return {};
}

void apply_translations(Persona& persona, const TranslationOverlay& tr) {
    if (tr.empty()) return;
    tr.translate_in_place(persona.greeting);
    tr.translate_in_place(persona.scripted.offer);
    tr.translate_in_place(persona.scripted.help);
    tr.translate_in_place(persona.scripted.help_row);
    tr.translate_in_place(persona.scripted.about);
    tr.translate_in_place(persona.scripted.accept_row);
    tr.translate_in_place(persona.scripted.accept_reply);
    tr.translate_in_place(persona.scripted.more_row);
    tr.translate_in_place(persona.scripted.more_reply);
    tr.translate_in_place(persona.scripted.more_2_row);
    tr.translate_in_place(persona.scripted.more_2_reply);
    tr.translate_in_place(persona.scripted.more_3_row);
    tr.translate_in_place(persona.scripted.more_3_reply);
    for (Topic& topic : persona.scripted.topics) {
        tr.translate_in_place(topic.label);
        tr.translate_in_place(topic.text);
    }
    for (Remark& remark : persona.scripted.remarks) {
        tr.translate_in_place(remark.row);
        tr.translate_in_place(remark.text);
    }
    tr.translate_in_place(persona.quest_of.offer);
    tr.translate_in_place(persona.quest_of.thanks);
}

}  // namespace moonshine
