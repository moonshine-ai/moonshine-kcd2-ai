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
namespace detail {

std::string xml_escape(const std::string& in) {
    std::string out;
    out.reserve(in.size());
    for (char c : in) {
        switch (c) {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            default: out += c; break;
        }
    }
    return out;
}

std::string xml_unescape(std::string text) {
    auto replace = [&](const char* from, char to) {
        const std::size_t n = std::char_traits<char>::length(from);
        for (std::size_t at = 0; (at = text.find(from, at)) != std::string::npos; ) {
            text.replace(at, n, 1, to);
            ++at;
        }
    };
    replace("&quot;", '"');
    replace("&lt;", '<');
    replace("&gt;", '>');
    replace("&amp;", '&');
    return text;
}

// A Lua single-quoted string. The graph's EntryScript is that language.
std::string lua_single(const std::string& text) {
    std::string out = "'";
    for (unsigned char c : text) {
        if (c == '\\' || c == '\'') out += '\\';
        if (c == '\n' || c == '\r') {
            out += ' ';
            continue;
        }
        out += static_cast<char>(c);
    }
    out += '\'';
    return out;
}

// `<Sequence` is also the start of `<Sequences>`. Only the element that opens one
// exchange counts, which is the one whose next character is not a letter.
bool sequence_open_at(const std::string& xml, std::size_t at) {
    if (at + 9 > xml.size() || xml.compare(at, 9, "<Sequence") != 0) return false;
    if (at + 9 == xml.size()) return false;
    const char next = xml[at + 9];
    return next == ' ' || next == '>' || next == '\n' || next == '\r';
}

std::size_t find_sequence_open(const std::string& xml, std::size_t from) {
    for (std::size_t at = from;;) {
        at = xml.find("<Sequence", at);
        if (at == std::string::npos) return at;
        if (sequence_open_at(xml, at)) return at;
        at += 9;
    }
}

// The lines this sequence says itself, not the ones in a sequence nested under it:
// those are said later, when that sequence is entered.
std::string voice_script(const std::string& body, const std::string& npc, const std::string& soul) {
    std::string script;
    int depth = 0;
    for (std::size_t at = 0; at < body.size();) {
        if (sequence_open_at(body, at)) {
            ++depth;
            at += 9;
            continue;
        }
        if (body.compare(at, 12, "</Sequence>") == 0) {
            if (depth > 0) --depth;
            at += 12;
            continue;
        }
        constexpr std::string_view kRole = "<Response Role=\"";
        if (depth == 0 && body.compare(at, kRole.size(), kRole.data()) == 0) {
            const std::size_t role_at = at + kRole.size();
            const std::size_t role_end = body.find('"', role_at);
            const std::size_t resp_end = body.find("</Response>", role_at);
            if (role_end == std::string::npos || resp_end == std::string::npos) {
                at += kRole.size();
                continue;
            }
            const std::string role = body.substr(role_at, role_end - role_at);
            const std::string chunk = body.substr(role_end, resp_end - role_end);
            const std::size_t text_at = chunk.find("Text=\"");
            std::string str_name;
            const std::size_t sn_at = chunk.find("StringName=\"");
            if (sn_at != std::string::npos) {
                const std::size_t sn_begin = sn_at + 12;
                const std::size_t sn_end = chunk.find('"', sn_begin);
                if (sn_end != std::string::npos) {
                    str_name = xml_unescape(chunk.substr(sn_begin, sn_end - sn_begin));
                }
            }
            if (text_at != std::string::npos) {
                const std::size_t begin = text_at + 6;
                const std::size_t end = chunk.find('"', begin);
                if (end != std::string::npos) {
                    const std::string words = xml_unescape(chunk.substr(begin, end - begin));
                    if (!words.empty() && words.front() != '(' &&
                        role.rfind("MOONSHINE_DANCE_", 0) != 0) {
                        const std::string who = role == "HENRY" ? "henry" : npc;
                        if (!script.empty()) script += "; ";
                        // The speaker's entity name rides on the other party's lines, so
                        // the Lua can put the mouth on them outside any app session (the
                        // game's own Talk has no Moonshine.npc; notes.md 13 Oct 2026).
                        // Pass StringName as the 5th argument so Voice() suppresses
                        // companion-app TTS whenever that line has a baked native .ogg.
                        const std::string soul_arg = (role == "HENRY" || soul.empty()) ? "nil" : lua_single(soul);
                        const std::string key_arg = str_name.empty() ? "nil" : lua_single(str_name);
                        script += "Moonshine.VoiceScripted(" + key_arg + ", '" + who + "', " +
                                  lua_single(words) + ", " + soul_arg + ")";
                    }
                }
            }
            at = resp_end + 12;
            continue;
        }
        ++at;
    }
    return script;
}

// The value of `name="..."` in an element's open tag, still escaped, or empty.
std::string tag_attr(const std::string& open, const std::string& name) {
    const std::string key = " " + name + "=\"";
    const std::size_t at = open.find(key);
    if (at == std::string::npos) return {};
    const std::size_t begin = at + key.size();
    const std::size_t end = open.find('"', begin);
    return end == std::string::npos ? std::string() : open.substr(begin, end - begin);
}

// The open tag without its `name="..."`.
std::string drop_attr(std::string open, const std::string& name) {
    const std::string key = " " + name + "=\"";
    const std::size_t at = open.find(key);
    if (at == std::string::npos) return open;
    const std::size_t end = open.find('"', at + key.size());
    if (end == std::string::npos) return open;
    open.erase(at, end + 1 - at);
    return open;
}

// Ask the app to speak each line of a scripted exchange as that sequence is entered.
// `npc_gender` is the other party's: henry is always his own recording.
//
// The engine has no entry hook (an EntryScript attribute is not in WHGame.dll and is
// ignored), and ExitScript on a sequence that ends on a nested decision runs only when
// that decision has resolved -- a holder's open, row and outcome scripts all landed in
// the log together at the end of the conversation (11 Oct 2026). So the lines are
// asked for from the exit of a sequence that ends at once: each voiced sequence is
// split into the row the player sees, which keeps the prompt, the conditions and the
// skill check and plays one bare response, and whose exit asks for the lines before a
// GoTo to the body, an Autoselected decision holding the lines, the triggers, the
// original end and exit script, and whatever was nested under them. The bodies live in
// a sequence of the root decision that is never available (EntryCondition="FALSE",
// as 400 shipped sequences spell it), reached by name alone: 16806 shipped GoTos
// target a decision that is not an ancestor, and 299 shipped skill checks end on a
// GoTo and are judged (SkillcheckCondition) on the far side of it.
std::string voiced_sequences(const std::string& xml, const std::string& npc, const std::string& soul,
                             std::string& bodies) {
    std::string out;
    std::size_t i = 0;
    while (i < xml.size()) {
        const std::size_t at = find_sequence_open(xml, i);
        if (at == std::string::npos) {
            out.append(xml, i, std::string::npos);
            return out;
        }
        out.append(xml, i, at - i);
        std::size_t tag_end = std::string::npos;
        bool in_quote = false;
        for (std::size_t p = at; p < xml.size(); ++p) {
            if (xml[p] == '"') {
                in_quote = !in_quote;
            } else if (xml[p] == '>' && !in_quote) {
                tag_end = p;
                break;
            }
        }
        if (tag_end == std::string::npos) {
            out.append(xml, at, std::string::npos);
            return out;
        }
        std::size_t j = tag_end + 1;
        int depth = 1;
        while (j < xml.size() && depth > 0) {
            const std::size_t next_open = find_sequence_open(xml, j);
            const std::size_t next_close = xml.find("</Sequence>", j);
            if (next_close == std::string::npos) {
                out.append(xml, at, std::string::npos);
                return out;
            }
            if (next_open != std::string::npos && next_open < next_close) {
                ++depth;
                j = next_open + 9;
            } else {
                --depth;
                j = next_close + 12;
            }
        }
        const std::size_t close_at = j - 12;
        const std::string open = xml.substr(at, tag_end - at);
        const std::string body =
            voiced_sequences(xml.substr(tag_end + 1, close_at - (tag_end + 1)), npc, soul, bodies);
        const std::string script = voice_script(body, npc, soul);
        const std::string name = tag_attr(open, "Name");
        if (script.empty() || name.empty()) {
            out += open;
            out += '>';
            out += body;
            out += "</Sequence>";
            i = j;
            continue;
        }
        // This sequence's own prompt and first speaker: the ones before any sequence
        // nested under it. The row's one bare response is given to that speaker, so the
        // camera it opens on is the body's first.
        std::string prompt;
        std::string first_role = "HENRY";
        {
            const std::size_t nested = find_sequence_open(body, 0);
            const std::size_t p = body.find("<UiPrompt ");
            if (p != std::string::npos && (nested == std::string::npos || p < nested)) {
                const std::size_t e = body.find("/>", p);
                if (e != std::string::npos) prompt = body.substr(p, e + 2 - p);
            }
            const std::size_t r = body.find("<Response Role=\"");
            if (r != std::string::npos && (nested == std::string::npos || r < nested)) {
                const std::size_t begin = r + 16;
                const std::size_t e = body.find('"', begin);
                if (e != std::string::npos) first_role = body.substr(begin, e - begin);
            }
        }
        std::string row = drop_attr(drop_attr(drop_attr(open, "EndType"), "GoToDecision"), "ExitScript");
        row += " EndType=\"GoTo\" GoToDecision=\"" + name + "__v\" ExitScript=\"" +
               xml_escape(script) + "\"";
        out += row;
        out += '>';
        out += prompt;
        out += "<Elements><Response Role=\"" + first_role + "\" /></Elements></Sequence>";
        i = j;

        std::string inner = "<Sequence Name=\"" + name + "__b\"";
        for (const char* keep : {"EndType", "GoToDecision", "ExitScript"}) {
            const std::string value = tag_attr(open, keep);
            if (!value.empty()) inner += " " + std::string(keep) + "=\"" + value + "\"";
        }
        inner += '>';
        inner += body;
        inner += "</Sequence>";
        bodies += "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"" + name +
                  "__c\"><Decision Name=\"" + name + "__v\" Autoselect=\"true\"><Sequences>" +
                  inner + "</Sequences></Decision></Sequence>\r\n";
    }
    return out;
}

// Compact variant of voice_script for baked QA lines: passes verbatim lua_single(words)
// (KCD2 Lua has no localization string lookup API) and prefixes Moonshine.VoiceSeq(slot)
// so all voiced bodies for one NPC share a single qa_v_<idx> Decision.
std::string voice_script_compact(const std::string& body, const std::string& npc, const std::string& soul, int slot) {
    std::string script;
    std::size_t at = 0;
    int depth = 0;
    while (at < body.size()) {
        if (body.compare(at, 9, "<Sequence") == 0 &&
            (at + 9 == body.size() || body[at + 9] == ' ' || body[at + 9] == '>')) {
            ++depth;
            at += 9;
            continue;
        }
        if (body.compare(at, 12, "</Sequence>") == 0) {
            if (depth > 0) --depth;
            at += 12;
            continue;
        }
        constexpr std::string_view kRole = "<Response Role=\"";
        if (depth == 0 && body.compare(at, kRole.size(), kRole.data()) == 0) {
            const std::size_t role_at = at + kRole.size();
            const std::size_t role_end = body.find('"', role_at);
            const std::size_t resp_end = body.find("</Response>", role_at);
            if (role_end == std::string::npos || resp_end == std::string::npos) {
                at += kRole.size();
                continue;
            }
            const std::string role = body.substr(role_at, role_end - role_at);
            const std::string chunk = body.substr(role_end, resp_end - role_end);
            const std::size_t text_at = chunk.find("Text=\"");
            std::string str_name;
            const std::size_t sn_at = chunk.find("StringName=\"");
            if (sn_at != std::string::npos) {
                const std::size_t sn_begin = sn_at + 12;
                const std::size_t sn_end = chunk.find('"', sn_begin);
                if (sn_end != std::string::npos) {
                    str_name = xml_unescape(chunk.substr(sn_begin, sn_end - sn_begin));
                }
            }
            if (text_at != std::string::npos) {
                const std::size_t begin = text_at + 6;
                const std::size_t end = chunk.find('"', begin);
                if (end != std::string::npos) {
                    const std::string words = xml_unescape(chunk.substr(begin, end - begin));
                    if (!words.empty() && words.front() != '(' &&
                        role.rfind("MOONSHINE_DANCE_", 0) != 0) {
                        const std::string who = role == "HENRY" ? "henry" : npc;
                        if (script.empty()) script = "Moonshine.VoiceSeq(" + std::to_string(slot) + ")";
                        const std::string soul_arg = (role == "HENRY" || soul.empty()) ? "nil" : lua_single(soul);
                        const std::string key_arg = str_name.empty() ? "nil" : lua_single(str_name);
                        script += "; Moonshine.VoiceScripted(" + key_arg + ",'" + who + "'," + lua_single(words) + "," + soul_arg + ")";
                    }
                }
            }
            at = resp_end + 12;
            continue;
        }
        ++at;
    }
    return script;
}

// Per-NPC grouped voiced_sequences: routes all voiced sequences of one QA NPC into a single
// shared <Decision Name="<dec_name>" Autoselect="true"> gated by gvar('<vseq_var>')==<slot>.
// Cuts Skald Decision count by ~78% and eliminates all __c wrapper Sequences while preserving
// the exact ExitScript-before-Response pre-play timing of voiced_sequences.
std::string voiced_sequences_grouped(const std::string& xml, const std::string& npc, const std::string& soul,
                                     const std::string& dec_name, const std::string& vseq_var,
                                     int& next_slot, std::string& bodies) {
    std::string out;
    std::size_t i = 0;
    while (i < xml.size()) {
        const std::size_t at = find_sequence_open(xml, i);
        if (at == std::string::npos) {
            out.append(xml, i, std::string::npos);
            return out;
        }
        out.append(xml, i, at - i);
        std::size_t tag_end = std::string::npos;
        bool in_quote = false;
        for (std::size_t p = at; p < xml.size(); ++p) {
            if (xml[p] == '"') {
                in_quote = !in_quote;
            } else if (xml[p] == '>' && !in_quote) {
                tag_end = p;
                break;
            }
        }
        if (tag_end == std::string::npos) {
            out.append(xml, at, std::string::npos);
            return out;
        }
        std::size_t j = tag_end + 1;
        int depth = 1;
        while (j < xml.size() && depth > 0) {
            const std::size_t next_open = find_sequence_open(xml, j);
            const std::size_t next_close = xml.find("</Sequence>", j);
            if (next_close == std::string::npos) {
                out.append(xml, at, std::string::npos);
                return out;
            }
            if (next_open != std::string::npos && next_open < next_close) {
                ++depth;
                j = next_open + 9;
            } else {
                --depth;
                j = next_close + 12;
            }
        }
        const std::size_t close_at = j - 12;
        const std::string open = xml.substr(at, tag_end - at);
        const std::string body =
            voiced_sequences_grouped(xml.substr(tag_end + 1, close_at - (tag_end + 1)), npc, soul,
                                     dec_name, vseq_var, next_slot, bodies);
        const std::string name = tag_attr(open, "Name");
        const int slot = next_slot + 1;
        const std::string script = name.empty() ? std::string() : voice_script_compact(body, npc, soul, slot);
        if (script.empty()) {
            out += open;
            out += '>';
            out += body;
            out += "</Sequence>";
            i = j;
            continue;
        }
        next_slot = slot;
        std::string prompt;
        std::string first_role = "HENRY";
        {
            const std::size_t nested = find_sequence_open(body, 0);
            const std::size_t p = body.find("<UiPrompt ");
            if (p != std::string::npos && (nested == std::string::npos || p < nested)) {
                const std::size_t e = body.find("/>", p);
                if (e != std::string::npos) prompt = body.substr(p, e + 2 - p);
            }
            const std::size_t r = body.find("<Response Role=\"");
            if (r != std::string::npos && (nested == std::string::npos || r < nested)) {
                const std::size_t begin = r + 16;
                const std::size_t e = body.find('"', begin);
                if (e != std::string::npos) first_role = body.substr(begin, e - begin);
            }
        }
        std::string row = drop_attr(drop_attr(drop_attr(open, "EndType"), "GoToDecision"), "ExitScript");
        row += " EndType=\"GoTo\" GoToDecision=\"" + dec_name + "\" ExitScript=\"" +
               xml_escape(script) + "\"";
        out += row;
        out += '>';
        out += prompt;
        out += "<Elements><Response Role=\"" + first_role + "\" /></Elements></Sequence>";
        i = j;

        std::string inner = "<Sequence EntryCondition=\"gvar('" + xml_escape(vseq_var) + "')==" +
                            std::to_string(slot) + "\" Name=\"" + name + "__b\"";
        for (const char* keep : {"EndType", "GoToDecision", "ExitScript"}) {
            const std::string value = tag_attr(open, keep);
            if (!value.empty()) inner += " " + std::string(keep) + "=\"" + value + "\"";
        }
        inner += '>';
        inner += body;
        inner += "</Sequence>\r\n";
        bodies += inner;
    }
    return out;
}

std::string voiced_dialogue(const std::string& xml, const std::string& npc_gender, const std::string& soul) {
    const std::string npc = npc_gender == "female" ? "female" : "male";
    std::string bodies;
    std::string out = voiced_sequences(xml, npc, soul, bodies);
    if (bodies.empty()) return out;
    // The last </Sequences> closes the root decision, the outermost element that has one.
    const std::size_t root_end = out.rfind("</Sequences>");
    if (root_end == std::string::npos) return out;
    const std::string holder =
        "<Sequence EntryCondition=\"FALSE\" EndType=\"Decision\" Name=\"__voiced\"><Decision "
        "Name=\"__voiced_dec\" Autoselect=\"true\"><Sequences>\r\n" +
        bodies + "</Sequences></Decision></Sequence>\r\n";
    out.insert(root_end, holder);
    return out;
}

// The game's skill id behind a "training" reward's words (the ids SkillReward takes in
// the shipped quests: heavy_weapons, weapon_sword, weapon_unarmed, marksmanship,
// fencing, horse_riding, stealth, thievery, scholarship, craftsmanship, survival,
// alchemy, drinking). The words are the slate's reward_text; a lesson nothing here
// matches is taken for scholarship, the catch-all a townsman can teach.
std::string skill_taught(const std::string& words) {
    std::string w;
    for (char c : words) w += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    auto has = [&](const char* s) { return w.find(s) != std::string::npos; };
    if (has("heavy weapon") || has("mace") || has("axe") || has("polearm")) return "heavy_weapons";
    if (has("sword")) return "weapon_sword";
    if (has("fist") || has("unarmed") || has("wrestl") || has("brawl")) return "weapon_unarmed";
    if (has("bow") || has("crossbow") || has("marksman") || has("shoot")) return "marksmanship";
    if (has("horse") || has("riding")) return "horse_riding";
    if (has("stealth") || has("sneak") || has("quiet feet")) return "stealth";
    if (has("lockpick") || has("thiev") || has("pick a lock") || has("pocket")) return "thievery";
    if (has("alchem") || has("potion") || has("herb")) return "alchemy";
    if (has("drink")) return "drinking";
    if (has("craft") || has("smith") || has("forge") || has("repair")) return "craftsmanship";
    if (has("hunt") || has("track") || has("survival") || has("wood")) return "survival";
    return "scholarship";
}

// Lua long-bracket strings would be simpler, but soul names and the on-screen
// text both come from outside, so quote them properly.
std::string lua_escape(const std::string& in) {
    std::string out;
    out.reserve(in.size());
    for (char c : in) {
        switch (c) {
            case '\\': out += "\\\\"; break;
            case '"': out += "\\\""; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            default: out += c; break;
        }
    }
    return out;
}

// The emitted file made safe to load a second time into a running game (hot reload; see
// the head of emit_conversation_lua). Every top-level line of the form
//     Moonshine.name = <plain literal>
// where the literal is {}, nil, 0, false, true or "" is a state initialiser -- a table
// something is gathered into, a counter, a flag -- and becomes
//     if Moonshine.name == nil then Moonshine.name = <literal> end
// so what the running game holds in it survives the reload. Anything else at top level
// (a function, a constant, a table of data from the database) is replaced, which is the
// point of reloading. Done as a pass over the text rather than at each of the two
// hundred sites, so a new site written the plain way is safe without remembering this.
std::string hot_reload_safe(const std::string& lua, const std::string& g) {
    const std::string head = g + ".";
    std::string out;
    out.reserve(lua.size() + 4096);
    std::size_t at = 0;
    while (at < lua.size()) {
        std::size_t end = lua.find('\n', at);
        if (end == std::string::npos) end = lua.size();
        const std::string line = lua.substr(at, end - at);
        at = end + 1;
        bool kept = false;
        if (line.compare(0, head.size(), head) == 0) {
            std::size_t i = head.size();
            const std::size_t name_at = i;
            while (i < line.size() && (std::isalnum(static_cast<unsigned char>(line[i])) || line[i] == '_')) ++i;
            const std::string name = line.substr(name_at, i - name_at);
            if (!name.empty() && line.compare(i, 3, " = ") == 0) {
                const std::string literal = line.substr(i + 3);
                if (literal == "{}" || literal == "nil" || literal == "0" || literal == "false" ||
                    literal == "true" || literal == "\"\"") {
                    out += "if " + head + name + " == nil then " + head + name + " = " + literal + " end\n";
                    kept = true;
                }
            }
        }
        if (!kept) {
            out += line;
            out += '\n';
        }
    }
    if (!lua.empty() && lua.back() != '\n' && !out.empty()) out.pop_back();
    return out;
}

// A space-, comma- or semicolon-separated list of item class guids (npc_quest_lines'
// loot_classes, gift_classes) as the inside of a Lua table: "a", "b". Empty for none.
std::string lua_class_list(const std::string& classes) {
    std::string out;
    std::string part;
    for (char c : classes + " ") {
        if (c == ' ' || c == ',' || c == '\t' || c == '\n' || c == ';') {
            if (!part.empty()) out += (out.empty() ? "" : ", ") + ("\"" + lua_escape(part) + "\"");
            part.clear();
        } else {
            part += c;
        }
    }
    return out;
}

// Every shipped quest XML opens with a BOM and names the database it belongs to.
// A project and its definition files always agree on that name -- the Skald
// projects under Quests/Testing use "hammerheart" throughout while the shipped
// game uses "brambora" -- so the name is ours to pick but not ours to vary.
// The mod's own name, and that is fine. Every dialogue the game ships declares
// brambora or hammerheart, which reads like a registry and is not one: a database
// named for the mod was measured working, camera and spoken line and all, before
// any of this was rewritten. The shipped pair are a convention, not a requirement.
std::string skald_header(const std::string& database) {
    return "\xEF\xBB\xBF<?xml version=\"1.0\" encoding=\"utf-8\"?>\r\n"
           "<Database xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\" "
           "xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" Name=\"" +
           xml_escape(database) + "\">\r\n\t<Skald>\r\n";
}

// A role name reaches the game through <addRole> and through a dialogue's Role
// attribute, and both are matched literally, so anything that is not a plain
// identifier can only fail somewhere far from here.
void require_identifier(const std::string& name, const char* what) {
    if (name.empty()) throw std::runtime_error(std::string(what) + " cannot be empty");
    for (char c : name) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_') {
            throw std::runtime_error(std::string(what) + " '" + name +
                                     "' must be letters, digits and underscores only");
        }
    }
}

// A number written the way the files that hold it are written. Shipped
// ReferenceLengths go both ways -- round "5" alongside measured "1.63" -- so trailing
// zeros are trimmed rather than padded out to a fixed width, which suits a screen
// position in Lua as well as a length in seconds in XML.
std::string trim_number(double value) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%.2f", value);
    std::string out = buf;
    while (out.size() > 1 && out.back() == '0') out.pop_back();
    if (!out.empty() && out.back() == '.') out.pop_back();
    return out;
}



// us-ascii, tabs and CRLF are what every shipped table under Libs/Tables uses,
// and the database name there is "barbora" -- not the "brambora" the Skald quest
// files carry. A fragment repeats the whole wrapper, since the loader merges
// documents rather than concatenating rows, and says so when it works:
// "Table 'role' is patched by 'role__moonshine_names', lines added: 1".
std::string table_header() {
    return "<?xml version=\"1.0\" encoding=\"us-ascii\"?>\r\n"
           "<database xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" name=\"barbora\" "
           "xsi:noNamespaceSchemaLocation=\"../database.xsd\">\r\n";
}


std::vector<std::string> dance_level_nodes_for(const std::string& level) {
    std::vector<std::string> nodes = {"minstrel_talk", "dance_silent_talk_v"};
    if (level == "kutnohorsko") {
        for (const char* ns : {"zikmunduvTabor", "prijezdNaSuchdol", "finale",
                               "utokNaMalesov", "rozinaKniha", "papezskyLegat"}) {
            nodes.emplace_back(ns);
        }
    } else if (level == "trosecko") {
        for (const char* ns : {"prepadeni", "svatba", "nebakovObrana"}) {
            nodes.emplace_back(ns);
        }
    }
    return nodes;
}


}  // namespace detail

}  // namespace kcd2
