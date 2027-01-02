// Builds the moonshine_names KCD2 mod from the persona names in npcs.sqlite.
//
// Most of the mod is data: a STORM rules file that renames one soul each via
// <hasName>/<setUiName>, plus the localization table those names resolve
// through. The one moving part is a Lua file that adds a conversation option to
// the interactor menu of exactly the souls named here.

#include <algorithm>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "emit.hpp"
#include "npcdb.hpp"
#include "pak.hpp"
#include "stall_hails.hpp"

namespace {

struct Options {
    std::string db = "data/kcd2/npcs.sqlite";
    std::string out = "build/mods/moonshine_names";
    std::string modid = "moonshine_names";
    std::string language = "all";
    std::string version = "1.0";
    // Matched against the game's wh_sys_version, which is "1.5.6" on retail 1.5.
    // A bare "1.5" matches nothing and the engine disables the mod outright, so
    // this has to be a wildcard.
    std::string kcd_version = "1.5.*";
    std::string author = "moonshine-voice-characters";
    // What the manifest says the mod is, as the game's save and a Workshop page show it.
    // Settable so a tester build can say what it needs (the companion app) without a
    // rebuild of the generator; the defaults are the words the mod has always carried.
    std::string name = "Moonshine NPC Names";
    std::string description =
        "Period-appropriate personal names for the unnamed NPCs of Kuttenberg and Trosky, "
        "and a conversation option on each of them.";
    std::string created_on;
    std::string settlements_file;
    std::string households_file;
    std::string souls_file;
    // Files that are not generated from the database but ship in the data pak as they
    // are (mod/assets): the wildman costume's table fragments, materials and
    // textures, and the fire particle library. Every file under the directory goes in
    // at its path relative to it, and the rows of the text file beside it join the
    // localization table.
    std::string assets_dir;
    std::string assets_text;
    std::string translations_dir;
    int rule_order = 0;
    // Souls with no dialogue never offer the base game's talk prompt, so the
    // focused dialogue camera and UI are unreachable for them. Shipping a dialogue
    // of our own and granting each soul the role that speaks it is what opens that
    // door. Off by default because it changes what these NPCs will do, not just
    // what they are called.
    bool dialogue = false;
    std::string dialogue_souls_file;
    // The small quests the bio generator dealt between talkable souls. They ride on
    // the dialogue -- a quest's ports are fired by its sequences -- so they need it,
    // and are shipped whenever it is unless told not to: a quest between souls that
    // cannot be talked to has no way to be offered.
    bool quests = true;
    // Every quest on in a new game, where the shipped mod has only the few stories named in
    // npcdb.cpp (apply_quest_defaults); the passes that play any quest ask for it.
    bool all_quests_on = false;
    // Invented, but unlike a setUiName key a role has to be declared in
    // Libs/Tables/rpg/role before anything can grant it, so the mod ships that
    // declaration too. The metarole is the group holding it, and needs a name of
    // its own because it is the handle a running game has: STORM cannot reach a
    // soul a save already created, while soul:AddMetaRoleByName can.
    std::string dialogue_role = "MOONSHINE_SPEAKER";
    std::string dialogue_metarole = "MOONSHINE_TALKER";
    // How long one turn of the holding loop lasts, in seconds. Nothing is said in
    // that time -- the words go through Game.SendInfoText and keep their own time on
    // screen -- so this is only how often the loop comes back to look at whether the
    // conversation is still wanted, and how long a player who has walked away might
    // wait to be let go.
    //
    // It is not free to make small: a wordless response with nothing waiting on it
    // finishes in the frame it starts, and a loop of those spins as fast as the game
    // draws -- measured at 0.06s a turn before the wait was added.
    //
    // Six, because that is what the loop was actually doing when it worked: two
    // responses of three, back when a response with a line to say took its
    // ReferenceLength. The wait now sits on the second response alone, so this is the
    // whole turn rather than half of it.
    double beat_seconds = 6;
    // Shown in the interactor menu, so it goes through the localization table. "Chat"
    // since 4 Oct 2026 (was "Start a conversation"): the game's own one-word labels.
    std::string conversation_hint = "Chat";
    // On a giver with a favour to ask, in place of the above. The game's own "Talk"
    // since 4 Oct 2026 (was "Hear them out"): with the giver now marked on the map like
    // any of the game's, the label matches the marker; the design plan's §5.5 worry
    // about cheapening the game's Talk gave way to the player's expectation.
    std::string favour_hint = "Talk";
    // Shown on the HUD on its own as a conversation starts, if set. It was
    // "(tap B to skip, hold to leave)" while holding the button was the only way out of
    // a focused conversation; now that Esc leaves from the keyboard, it is off by
    // default and kept as an option for a build without one.
    std::string leave_hint = "";
    // Which road the words take to the screen, and where they land if they are drawn.
    kcd2::ScreenText screen;
};

void usage() {
    std::cout <<
        "kcd2modgen -- build the moonshine_names KCD2 mod\n"
        "\n"
        "  --db PATH           npcs.sqlite to read (default data/kcd2/npcs.sqlite)\n"
        "  --out DIR           mod folder to write (default build/mods/moonshine_names)\n"
        "  --modid ID          mod id, lowercase letters and underscores only\n"
        "\n"
        "Scope filters, ANDed together, each a file with one value per line.\n"
        "Omit all of them to rename every soul that has a generated name.\n"
        "  --settlements FILE  only souls in these npc.settlement values\n"
        "  --households FILE   only souls in these generated_name.household_key values\n"
        "  --souls FILE        only these soul_names\n"
        "\n"
        "\n"
        "A dialogue of our own, which is what makes these souls talkable and so\n"
        "reachable by the focused dialogue camera and UI. Changes NPC behaviour\n"
        "rather than just their names, so it is opt-in.\n"
        "  --dialogue          ship a dialogue and grant each soul the role for it\n"
        "  --dialogue-souls FILE  restrict that grant to these soul_names\n"
        "  --no-quests            leave out the generated quests (npc_quest rows with\n"
        "                         text whose giver and holder are both talkable) that\n"
        "                         --dialogue otherwise ships beside the dialogue\n"
        "  --all-quests-on        have every quest on in a new game; the mod ships with only a\n"
        "                         few stories on and the rest off until /enable at the game's\n"
        "                         console\n"
        "  --dialogue-role NAME   role the dialogue speaks through, default\n"
        "                         MOONSHINE_SPEAKER\n"
        "  --dialogue-metarole NAME  group that role belongs to, and the only\n"
        "                         handle a running game has on it, default\n"
        "                         MOONSHINE_TALKER\n"
        "  --beat-seconds N       how long one turn of the holding loop lasts, which\n"
        "                         is how often it looks at whether the conversation\n"
        "                         is still wanted. Face switching is capped at 2.5s\n"
        "                         so Speak() can start and stop on a short jaw cycle;\n"
        "                         this value still wins when it is shorter. Waited\n"
        "                         out on the second of the beat's two responses,\n"
        "                         since a wait on the first holds up the fade that\n"
        "                         opens a session (default 6)\n"
        "\n"
        "  --rule-order N      write <rule order=\"N\">; omit to rely on source order\n"
        "  --hint TEXT         interactor menu label for the conversation option\n"
        "  --favour-hint TEXT  the label on a giver whose favour is still to be taken up\n"
        "  --text-mode WAY     how a line reaches the screen: caption for the dialogue\n"
        "                      caption itself through UIAction SetSubtitles, which is the\n"
        "                      game's own face, background and placing; draw for\n"
        "                      System.DrawText, which puts it where it is told in a face\n"
        "                      the mod ships; or info for Game.SendInfoText, the game's\n"
        "                      notice widget (default caption)\n"
        "  --draw-x N          where drawn text sits across the screen, as a fraction\n"
        "                      of it, taking the middle of the line (default 0.5)\n"
        "  --draw-y N          and down it, taking the top (default 0.82)\n"
        "  --draw-size N       drawn text size, picked off a ladder of six as the one\n"
        "                      nearest the game's own subtitles (default 3)\n"
        "  --draw-font NAME    the Fonts/<name>.xml the mod ships over the engine's own,\n"
        "                      which is the only way the face can be chosen since\n"
        "                      DrawText has no font parameter (default default)\n"
        "  --draw-face TTF     the face to put in it (default AlexanderQuill.ttf, the\n"
        "                      only period one the engine carries)\n"
        "  --draw-pixels N     pixels a character stands per unit of size, which only\n"
        "                      centring uses and nothing can measure (default 9)\n"
        "  --leave-hint TEXT   shown on its own as a conversation starts, saying how\n"
        "                      to end it; empty (the default) shows nothing\n"
        "  --assets DIR        ship every file under DIR in the data pak at its\n"
        "                      relative path, as it is (table fragments, .mtl, .dds)\n"
        "  --assets-text FILE  key<TAB>text rows for the localization table, one per\n"
        "                      line, the names of whatever --assets adds\n"
        "  --language NAME     localization pak language: 'all' for all 16 KCD2\n"
        "                      languages (default), a single name (e.g. English), or\n"
        "                      a comma-separated list\n"
        "  --translations-dir DIR  directory containing <Language>.tsv (key or EN<TAB>target)\n"
        "                          overlays applied to Localization/<Language>_xml.pak\n"
        "  --version V         mod version (default 1.0)\n"
        "  --kcd-version V     game version to support, wildcards ok (default 1.5.*)\n"
        "  --author NAME       mod author\n"
        "  --name TEXT         the mod's name in the manifest (default Moonshine NPC Names)\n"
        "  --description TEXT  the manifest's description, one paragraph\n"
        "  --created-on DATE   YYYY-MM-DD, defaults to today\n"
        "  -h, --help          this text\n";
}

// Blank lines and # comments are ignored so a filter file can explain itself.
std::vector<std::string> read_lines(const std::string& path) {
    std::ifstream f(path);
    if (!f) {
        throw std::runtime_error("cannot read " + path);
    }
    std::vector<std::string> out;
    std::string line;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::size_t begin = line.find_first_not_of(" \t");
        if (begin == std::string::npos) continue;
        std::size_t end = line.find_last_not_of(" \t");
        std::string trimmed = line.substr(begin, end - begin + 1);
        if (trimmed[0] == '#') continue;
        out.push_back(trimmed);
    }
    return out;
}

std::string today() {
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#ifdef _WIN32
    gmtime_s(&tm, &t);
#else
    gmtime_r(&t, &tm);
#endif
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1,
                  tm.tm_mday);
    return buf;
}

bool valid_modid(const std::string& id) {
    if (id.empty()) return false;
    return std::all_of(id.begin(), id.end(),
                       [](unsigned char c) { return (c >= 'a' && c <= 'z') || c == '_'; });
}

Options parse_args(int argc, char** argv, bool* want_help) {
    Options o;
    const std::map<std::string, std::string*> string_opts = {
        {"--db", &o.db},
        {"--out", &o.out},
        {"--modid", &o.modid},
        {"--settlements", &o.settlements_file},
        {"--households", &o.households_file},
        {"--souls", &o.souls_file},
        {"--dialogue-souls", &o.dialogue_souls_file},
        {"--dialogue-role", &o.dialogue_role},
        {"--dialogue-metarole", &o.dialogue_metarole},
        {"--assets", &o.assets_dir},
        {"--assets-text", &o.assets_text},
        {"--translations-dir", &o.translations_dir},
        {"--language", &o.language},
        {"--version", &o.version},
        {"--kcd-version", &o.kcd_version},
        {"--author", &o.author},
        {"--name", &o.name},
        {"--description", &o.description},
        {"--created-on", &o.created_on},
        {"--hint", &o.conversation_hint},
        {"--favour-hint", &o.favour_hint},
        {"--leave-hint", &o.leave_hint},
        {"--text-mode", &o.screen.mode},
        {"--draw-font", &o.screen.font},
        {"--draw-face", &o.screen.face},
    };
    const std::map<std::string, double*> number_opts = {
        {"--beat-seconds", &o.beat_seconds},
        {"--draw-x", &o.screen.x},
        {"--draw-y", &o.screen.y},
        {"--draw-size", &o.screen.size},
        {"--draw-pixels", &o.screen.pixels},
    };
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            *want_help = true;
            return o;
        }
        auto it = string_opts.find(arg);
        if (it != string_opts.end()) {
            if (i + 1 >= argc) throw std::runtime_error(arg + " needs a value");
            *it->second = argv[++i];
            continue;
        }
        if (arg == "--dialogue") {
            o.dialogue = true;
            continue;
        }
        if (arg == "--no-quests") {
            o.quests = false;
            continue;
        }
        if (arg == "--all-quests-on") {
            o.all_quests_on = true;
            continue;
        }
        if (arg == "--rule-order") {
            if (i + 1 >= argc) throw std::runtime_error(arg + " needs a value");
            o.rule_order = std::stoi(argv[++i]);
            continue;
        }
        auto num = number_opts.find(arg);
        if (num != number_opts.end()) {
            if (i + 1 >= argc) throw std::runtime_error(arg + " needs a value");
            *num->second = std::stod(argv[++i]);
            continue;
        }
        throw std::runtime_error("unknown argument " + arg);
    }
    return o;
}

}  // namespace

int main(int argc, char** argv) {
    try {
        bool want_help = false;
        Options o = parse_args(argc, argv, &want_help);
        if (want_help) {
            usage();
            return 0;
        }
        if (!valid_modid(o.modid)) {
            throw std::runtime_error("modid '" + o.modid +
                                     "' must be lowercase letters and underscores only");
        }
        if (o.created_on.empty()) o.created_on = today();

        kcd2::Filter filter;
        if (!o.settlements_file.empty()) filter.settlements = read_lines(o.settlements_file);
        if (!o.households_file.empty()) filter.households = read_lines(o.households_file);
        if (!o.souls_file.empty()) filter.souls = read_lines(o.souls_file);

        std::vector<kcd2::Persona> personas = kcd2::read_personas(o.db, filter);
        if (personas.empty()) {
            throw std::runtime_error("no personas matched; nothing to build");
        }
        std::vector<kcd2::LocateSoul> locate_souls =
            o.dialogue ? kcd2::read_locate_souls(o.db, filter) : std::vector<kcd2::LocateSoul>{};
        std::vector<std::string> story_souls =
            o.dialogue ? kcd2::read_story_souls(o.db, filter) : std::vector<std::string>{};
        std::vector<kcd2::QaNpc> qa_npcs =
            o.dialogue ? kcd2::read_qa_npcs(o.db, personas) : std::vector<kcd2::QaNpc>{};
        std::vector<kcd2::DanceSoul> dance_souls =
            o.dialogue ? kcd2::read_dance_souls(o.db, filter, personas) : std::vector<kcd2::DanceSoul>{};

        // Two souls sharing a soul_name would mean two rules fighting over one
        // <hasName> selector, so refuse rather than ship an ambiguous mod.
        std::vector<std::string> names;
        names.reserve(personas.size());
        for (const auto& p : personas) names.push_back(p.soul_name);
        std::sort(names.begin(), names.end());
        auto dup = std::adjacent_find(names.begin(), names.end());
        if (dup != names.end()) {
            throw std::runtime_error("duplicate soul_name '" + *dup + "' in the database");
        }

        // The interactor label, plus a row per spoken line once there is a
        // dialogue to speak. Both end up in the same table as the persona names.
        std::vector<std::pair<std::string, std::string>> loc_extras = {
            {kcd2::conversation_hint_key(o.modid), o.conversation_hint},
            {kcd2::favour_hint_key(o.modid), o.favour_hint},
            {kcd2::say_hint_key(o.modid), kcd2::say_hint_text()}};

        // The concept graph reaches the dialogue beside it by relative path, so
        // the node, the file and the string keys are all named from this.
        const std::string dialogue_name = "talk";

        // Where the game looks for a turn's words, tried in this order. All of them
        // work: System.LoadTextFile reached a loose file under every one of these
        // paths, which is the measurement the whole design now rests on, since it is
        // how words decided outside the game get inside it.
        //
        // A turn is a text file holding the words and nothing else -- no table, no id,
        // no wrapper -- because the call that shows them takes the text itself.
        // The turn number goes where the # is. Not a printf placeholder, because
        // %USER% is a path the engine expands itself and would be read as one.
        const std::vector<std::string> inboxes = {
            "%USER%/moonshine/turn_#.txt",
            "moonshine/turn_#.txt",
            "Data/moonshine/turn_#.txt",
            "mods/" + o.modid + "/Data/moonshine/turn_#.txt",
            "mods/" + o.modid + "/moonshine/turn_#.txt",
        };

        kcd2::Pak data_pak;
        const std::map<std::string, std::string> ui_prompts = [&]() {
            std::map<std::string, std::string> m;
            if (o.dialogue) {
                for (auto& kv : kcd2::read_ui_prompts(o.db, o.modid)) {
                    m.emplace(std::move(kv.first), std::move(kv.second));
                }
            }
            return m;
        }();
        std::map<std::string, std::string> emitted_ui_loc;
        const auto add_dialogue_xml = [&](const std::string& path, std::string content) {
            if (!ui_prompts.empty()) {
                content = kcd2::apply_ui_prompts_to_xml(content, o.modid, ui_prompts, emitted_ui_loc);
            }
            data_pak.add(path, std::move(content));
        };
        data_pak.add("Libs/Storm/storm__" + o.modid + ".xml",
                     kcd2::emit_storm_root(o.modid, o.dialogue));
        data_pak.add("Libs/Storm/names/" + o.modid + ".xml",
                     kcd2::emit_storm_rules(o.modid, personas, o.rule_order));
        std::size_t talkable = 0;
        std::vector<kcd2::Quest> quests;
        std::vector<kcd2::GuardSoul> guard_souls;
        std::size_t beats = 0;  // one per quest command in the dialogue, for the summary
        if (o.dialogue) {
            std::vector<std::string> only;
            if (!o.dialogue_souls_file.empty()) only = read_lines(o.dialogue_souls_file);
            // Quests between souls that can be talked to, which is the renamed set
            // narrowed by --dialogue-souls when there is one. A quest is offered and
            // paid off through the dialogue, so both parties have to have it. Read
            // before the roles, since each quest's holder gets a role of their own.
            if (o.quests) {
                std::vector<kcd2::Persona> talkers;
                const std::set<std::string> allowed(only.begin(), only.end());
                for (const auto& p : personas) {
                    if (allowed.empty() || allowed.count(p.soul_name)) talkers.push_back(p);
                }
                quests = kcd2::read_quests(o.db, talkers);
                kcd2::apply_quest_defaults(quests, o.all_quests_on);
            }
            guard_souls = kcd2::read_guard_souls(o.db, filter, quests);
            const bool with_guards = !guard_souls.empty();
            std::string roles = kcd2::emit_storm_roles(o.modid, personas, only, o.dialogue_role,
                                                       quests, &talkable, guard_souls, dance_souls, qa_npcs);
            if (talkable == 0) {
                throw std::runtime_error("--dialogue-souls matched none of the renamed souls");
            }
            // Declared before either is granted or spoken through. A name missing
            // from these tables resolves to nothing at every end, and nothing
            // anywhere says so.
            data_pak.add("Libs/Tables/rpg/metarole__" + o.modid + ".xml",
                         kcd2::emit_metarole_table(o.modid, o.dialogue_metarole, quests, with_guards));
            data_pak.add("Libs/Tables/rpg/role__" + o.modid + ".xml",
                         kcd2::emit_role_table(o.modid, o.dialogue_role, o.dialogue_metarole,
                                               quests, with_guards));
            data_pak.add("Libs/Storm/roles/" + o.modid + ".xml", roles);

            // The project, listing a Level per game level. A definition the project
            // does not name is a file the graph never reads.
            data_pak.add("Quests/" + o.modid + ".xml", kcd2::emit_dialogue_project(o.modid));
            // The dialogue, the same words in every Level: a Level's graph is awake on its
            // own level only (emit.hpp kLevels), so each needs its own instance for a
            // Talk pressed there to find. Every quest's ports are on every copy -- the
            // Each Level gets only the QA NPCs belonging to that level (preserving each NPC's
            // stable q.id for gvar('moonshine_names_qa_npc')), avoiding 3x duplication of the
            // 80 MB talk.xml graph across kutnohorsko, trosecko, and klaster.
            const std::vector<kcd2::QuestBeat> all_beats = kcd2::quest_beats(quests);
            beats = all_beats.size();
            for (auto& row : kcd2::qa_localization(o.modid, qa_npcs)) {
                loc_extras.push_back(std::move(row));
            }
            for (auto& row : kcd2::stick_self_localization(o.modid)) {
                loc_extras.push_back(std::move(row));
            }
            for (auto& row : kcd2::dance_music_localization(o.modid)) {
                loc_extras.push_back(std::move(row));
            }
            for (auto& row : kcd2::dance_localization(o.modid)) {
                loc_extras.push_back(std::move(row));
            }
            const std::string guard_dialogue =
                with_guards ? kcd2::emit_guard_dialogue(o.modid, kcd2::guard_dialogue_node(),
                                                        kcd2::guard_role(o.modid), o.beat_seconds)
                            : std::string();
            for (const char* level : kcd2::kLevels) {
                // The Level, which is where the dialogue and that level's quests sit (the
                // journal's region comes from it), and its folder, where their files go.
                const std::string level_dir = "Quests/" + o.modid + "/" + level + "/";
                data_pak.add("Quests/" + o.modid + "/" + level + ".xml",
                             kcd2::emit_quest_level(o.modid, level, dialogue_name, personas, quests,
                                                    locate_souls, with_guards, qa_npcs));
                // Base talk.xml holds only Tier 2 freeform + story quest beats (~0.8 MB).
                add_dialogue_xml(level_dir + dialogue_name + ".xml",
                                 kcd2::emit_dialogue(o.modid, dialogue_name, o.dialogue_role,
                                                     o.beat_seconds, all_beats, {}, false, 0));
                // Shard this level's QA NPCs across 16 dedicated-metarole talk_qa_0..15 FaderDialogs
                // (each ~3.3 MB / ~600 Decisions / ~6,100 Sequences) to defeat O(S^2) Skald hydration.
                if (kcd2::level_has_qa_npcs(qa_npcs, level)) {
                    std::vector<std::vector<kcd2::QaNpc>> buckets(kcd2::kQaDialogueShards);
                    for (const kcd2::QaNpc& q : qa_npcs) {
                        if (q.level.empty() || q.level == level) {
                            const std::size_t sh = static_cast<std::size_t>(q.id > 0 ? q.id : 0) % kcd2::kQaDialogueShards;
                            buckets[sh].push_back(q);
                        }
                    }
                    const std::vector<kcd2::QuestBeat> no_beats;
                    for (std::size_t sh = 0; sh < kcd2::kQaDialogueShards; ++sh) {
                        const std::string sh_node = kcd2::qa_dialogue_shard_node(sh);
                        add_dialogue_xml(level_dir + sh_node + ".xml",
                                         kcd2::emit_dialogue(o.modid, sh_node, kcd2::qa_shard_role(sh),
                                                             o.beat_seconds, no_beats, buckets[sh], true, sh));
                    }
                }
                if (with_guards) {
                    add_dialogue_xml(level_dir + kcd2::guard_dialogue_node() + ".xml", guard_dialogue);
                }
                // And a beggar's thanks for a garment, a man's and a woman's, stood in the
                // Level (thanks_class).
                for (const bool female : {false, true}) {
                    data_pak.add(level_dir + kcd2::thanks_node(female) + ".xml",
                                 kcd2::emit_thanks_dialogue(o.modid, level, female));
                }
                data_pak.add(level_dir + kcd2::stick_self_node() + ".xml",
                             kcd2::emit_stick_self_dialogue(o.modid, level));
                add_dialogue_xml(level_dir + kcd2::dance_music_node() + ".xml",
                                 kcd2::emit_dance_music_dialogue(o.modid, level));
                for (auto& df : kcd2::emit_dance_dialogues_for_level(o.modid, level)) {
                    add_dialogue_xml(level_dir + df.first, df.second);
                }
                if (std::string_view(level) == "kutnohorsko") {
                    for (std::size_t si = 0; si < kcd2::kKuttenbergStallHails.size(); ++si) {
                        const auto& st = kcd2::kKuttenbergStallHails[si];
                        for (std::size_t v = 0; v < st.lines.size(); ++v) {
                            data_pak.add(level_dir + kcd2::stall_hail_node(st.soul_name, v) + ".xml",
                                         kcd2::emit_stall_hail_dialogue(o.modid, si, v));
                        }
                    }
                }
                // Legacy @locate save-compatibility shim + sharded per-soul SoulAsset quests.
                data_pak.add(level_dir + kcd2::locate_node(level) + ".xml",
                             kcd2::emit_locate_quest(o.modid, level));
                for (auto& row : kcd2::locate_localization(o.modid, level)) {
                    loc_extras.push_back(std::move(row));
                }
                // Legacy single-slot QA favor save-compatibility shim.
                data_pak.add(level_dir + kcd2::qa_favor_node(level) + ".xml",
                             kcd2::emit_qa_favor_quest(o.modid, level));
                for (auto& row : kcd2::qa_favor_localization(o.modid, level)) {
                    loc_extras.push_back(std::move(row));
                }
                const std::vector<const kcd2::LocateSoul*> lvl_souls =
                    kcd2::locate_souls_in_level(locate_souls, level);
                for (std::size_t sh = 0; sh * kcd2::kLocateShardSize < lvl_souls.size(); ++sh) {
                    const std::size_t from = sh * kcd2::kLocateShardSize;
                    const std::size_t to = std::min(from + kcd2::kLocateShardSize, lvl_souls.size());
                    std::vector<const kcd2::LocateSoul*> slice(lvl_souls.begin() + from,
                                                               lvl_souls.begin() + to);
                    data_pak.add(level_dir + kcd2::locate_shard_node(level, sh) + ".xml",
                                 kcd2::emit_locate_shard_quest(o.modid, level, sh, slice));
                }
            }
            for (auto& row : kcd2::locate_souls_localization(o.modid, locate_souls)) {
                loc_extras.push_back(std::move(row));
            }
            // Individual per-NPC micro favor quests (q_qaf_<id>.xml).
            {
                std::map<std::string, std::string> soul_guids;
                std::map<std::string, std::string> soul_names;
                for (const auto& ls : locate_souls) {
                    if (!ls.soul_guid.empty()) soul_guids[ls.soul_name] = ls.soul_guid;
                    if (!ls.full_name.empty()) soul_names[ls.soul_name] = ls.full_name;
                }
                for (const auto& p : personas) {
                    if (!p.soul_guid.empty()) soul_guids[p.soul_name] = p.soul_guid;
                    if (!p.full_name.empty()) soul_names[p.soul_name] = p.full_name;
                }
                for (const auto& q : qa_npcs) {
                    if (!kcd2::qa_has_quest(q)) continue;
                    const std::string qdir = "Quests/" + o.modid + "/" + q.level + "/";
                    auto git = soul_guids.find(q.soul_name);
                    const std::string giver_guid = (git != soul_guids.end()) ? git->second : "";
                    std::string target_guid;
                    std::string target_name;
                    if (!q.favor.task_target_soul.empty()) {
                        auto tit = soul_guids.find(q.favor.task_target_soul);
                        if (tit != soul_guids.end()) target_guid = tit->second;
                        auto nit = soul_names.find(q.favor.task_target_soul);
                        if (nit != soul_names.end()) target_name = nit->second;
                    }
                    data_pak.add(qdir + kcd2::qa_npc_quest_node(q.id) + ".xml",
                                 kcd2::emit_qa_npc_favor_quest(o.modid, q, giver_guid, target_guid, target_name));
                    for (auto& row : kcd2::qa_npc_favor_localization(o.modid, q, target_name)) {
                        loc_extras.push_back(std::move(row));
                    }
                }
            }
            // One file per quest beside its level's dialogue, and its journal rows in the
            // same table as everything else the mod says.
            // One file per run (a story's same-giver scenes under one journal entry,
            // stages.md), named for its head; the holder's and onward's files and the
            // journal rows per scene as before. A run's legs share a giver, so a level.
            const auto level_dir_of = [&](const kcd2::Quest& q) {
                return "Quests/" + o.modid + "/" + q.level + "/";
            };
            for (const kcd2::QuestRun& run : kcd2::quest_runs(quests)) {
                data_pak.add(level_dir_of(*run.legs.front()) + kcd2::quest_node(run.legs.front()->id) + ".xml",
                             kcd2::emit_quest(o.modid, run, quests));
            }
            if (!quests.empty()) {
                loc_extras.emplace_back(kcd2::giver_freeform_prompt_key(o.modid),
                                        kcd2::giver_freeform_prompt_text());
            }
            for (const auto& q : quests) {
                const std::string level_dir = level_dir_of(q);
                std::string auto_next_offer;
                if (!q.auto_next.empty()) {
                    for (const auto& nq : quests) {
                        if (nq.id == q.auto_next) {
                            auto_next_offer = nq.giver_offer;
                            break;
                        }
                    }
                }
                const kcd2::Quest* next_quest = kcd2::find_same_giver_next(q, quests);
                add_dialogue_xml(level_dir + kcd2::giver_node(q.id) + ".xml",
                                 kcd2::emit_giver_dialogue(o.modid, q, o.beat_seconds, all_beats,
                                                           auto_next_offer, next_quest));
                for (auto& row : kcd2::giver_localization(o.modid, q, auto_next_offer, next_quest)) {
                    loc_extras.push_back(std::move(row));
                }
                for (auto& row : kcd2::quest_localization(o.modid, q)) {
                    loc_extras.push_back(std::move(row));
                }
                // And the one an ask's word is carried on to, their one row beside it.
                if (q.carries_on()) {
                    add_dialogue_xml(level_dir + kcd2::onward_node(q.id) + ".xml", kcd2::emit_onward_dialogue(o.modid, q));
                    for (auto& row : kcd2::onward_localization(o.modid, q)) {
                        loc_extras.push_back(std::move(row));
                    }
                }
                // And the one who can let Henry in (In the Stocks' Elsbeth), her menu.
                if (q.has_helper()) {
                    add_dialogue_xml(level_dir + kcd2::helper_node(q.id) + ".xml", kcd2::emit_helper_dialogue(o.modid, q));
                    for (auto& row : kcd2::helper_localization(o.modid, q)) {
                        loc_extras.push_back(std::move(row));
                    }
                }
                // And the one with the argument (Blind Pride's Brother Thomas), their menu.
                if (q.has_counsel()) {
                    add_dialogue_xml(level_dir + kcd2::counsel_node(q.id) + ".xml", kcd2::emit_counsel_dialogue(o.modid, q));
                    for (auto& row : kcd2::counsel_localization(o.modid, q)) {
                        loc_extras.push_back(std::move(row));
                    }
                }
                if (q.has_alt()) {
                    add_dialogue_xml(level_dir + kcd2::alt_node(q.id) + ".xml", kcd2::emit_alt_dialogue(o.modid, q));
                    for (auto& row : kcd2::alt_localization(o.modid, q)) {
                        loc_extras.push_back(std::move(row));
                    }
                }
                if (q.has_dice_debtor()) {
                    add_dialogue_xml(level_dir + kcd2::yara_node(q.id) + ".xml", kcd2::emit_yara_dialogue(o.modid, q));
                    for (auto& row : kcd2::yara_localization(o.modid, q)) {
                        loc_extras.push_back(std::move(row));
                    }
                }
                // And a seek's clue-holders (Plump as a Friar's neighbours), their native Talk rows.
                if (!q.clues.empty()) {
                    for (std::size_t i = 1; i <= q.clues.size(); ++i) {
                        add_dialogue_xml(level_dir + kcd2::clue_node(q.id, i) + ".xml",
                                         kcd2::emit_clue_dialogue(o.modid, q, i));
                    }
                    for (auto& row : kcd2::clue_localization(o.modid, q)) {
                        loc_extras.push_back(std::move(row));
                    }
                }
                // And the giver's hail as a bark of his own (In the Stocks' Benesh).
                if (!q.hail.empty()) {
                    data_pak.add(level_dir + kcd2::hail_node(q.id) + ".xml", kcd2::emit_hail_dialogue(o.modid, q));
                }
                // And a holder's row said in the street as a bubble over his head.
                if (kcd2::has_street_line(q)) {
                    data_pak.add(level_dir + kcd2::street_node(q.id) + ".xml", kcd2::emit_street_dialogue(o.modid, q));
                }
                // And each line Henry says to himself as a bark of his own (SelfLine).
                for (const kcd2::SelfLine& line : kcd2::self_lines(q)) {
                    data_pak.add(level_dir + kcd2::self_node(q.id, line) + ".xml",
                                 kcd2::emit_self_dialogue(o.modid, q, line));
                }
                // A duel's man's word as Henry lands, forced on him before the blows
                // (emit_taunt_dialogue), and its rows.
                if (q.has_duel_taunt()) {
                    add_dialogue_xml(level_dir + kcd2::taunt_node(q.id) + ".xml", kcd2::emit_taunt_dialogue(o.modid, q));
                    for (auto& row : kcd2::taunt_localization(o.modid, q)) {
                        loc_extras.push_back(std::move(row));
                    }
                }
                // And his begging once his friends are down, with Henry's three rows
                // (emit_beg_dialogue), and its rows.
                if (q.has_duel_beg()) {
                    add_dialogue_xml(level_dir + kcd2::beg_node(q.id) + ".xml", kcd2::emit_beg_dialogue(o.modid, q));
                    for (auto& row : kcd2::beg_localization(o.modid, q)) {
                        loc_extras.push_back(std::move(row));
                    }
                }
                // And the holder's menu beside it, which the quest file lists as its own
                // definition, with the twelve lines it says. A find has no holder.
                if (!q.has_holder()) continue;
                const kcd2::Quest* holder_next = kcd2::find_holder_lead_next(q, quests);
                add_dialogue_xml(level_dir + kcd2::holder_node(q.id) + ".xml",
                                 kcd2::emit_holder_dialogue(o.modid, q, holder_next));
                // And, for a holder who can catch Henry behind him in the street, the forced
                // dialogue he turns on him with (its two lines are the holder's own rows).
                if (q.has_follow()) {
                    add_dialogue_xml(level_dir + kcd2::followed_node(q.id) + ".xml", kcd2::emit_followed_dialogue(o.modid, q));
                }
                if (q.has_bedside()) {
                    add_dialogue_xml(level_dir + kcd2::bedside_node(q.id) + ".xml", kcd2::emit_bedside_dialogue(o.modid, q));
                }
                for (auto& row : kcd2::holder_localization(o.modid, q)) {
                    loc_extras.push_back(std::move(row));
                }
            }
            // The mod's own item rows, when a favour is about a thing the shipped tables
            // cannot put in a pocket, and their names for the inventory.
            if (const std::string items = kcd2::emit_item_table(o.modid, quests, personas, locate_souls, qa_npcs); !items.empty()) {
                data_pak.add("Libs/Tables/item/item__" + o.modid + ".xml", items);
                for (auto& row : kcd2::item_localization(o.modid, quests)) {
                    loc_extras.push_back(std::move(row));
                }
            }
            // Two rows, and the same two on every beat of every conversation. That is
            // what took the ceiling off: the cost was never the id, it was needing a
            // *new* id per turn -- an id keeps the first wording it is given, so
            // changing words meant a fresh id and a sequence authored to name it. Words
            // that change go through the caption directly and need no id at all.
            //
            // One row, and it is the prompt: a sequence with nothing to show cannot be
            // offered, and this is the only thing in the dialogue that has to be shown. The
            // responses say nothing at all now, no id and no row, because anything they said
            // would be a caption and the caption is where our own words go.
            loc_extras.push_back(
                {kcd2::dialogue_hold_key(o.modid, dialogue_name), "..."});
            if (with_guards) {
                loc_extras.push_back(
                    {kcd2::dialogue_hold_key(o.modid, kcd2::guard_dialogue_node()), "..."});
                loc_extras.push_back(
                    {kcd2::guard_find_prompt_key(o.modid), kcd2::guard_find_prompt_text()});
            }
            // And one per row of the reply menu, the same dots: the rows are drawn over
            // with the words of the moment, and these are what shows if that ever fails.
            for (int row = 1; row <= kcd2::kMenuRows; ++row) {
                loc_extras.push_back({kcd2::menu_row_key(o.modid, row), "..."});
            }
        }
        // The keyboard a reply is typed on. Shipped with the dialogue rather than only
        // with it, because the Lua below loads it at start-up whether or not any soul is
        // talkable, and a load that finds no file warns on every launch.
        // Static assets, verbatim. Table fragments among them must carry a suffix of
        // their own (item__<modid>_wildman.xml, not item__<modid>.xml): the loader takes
        // any suffix, as the shipped item__aux.xml shows, and the generated item table
        // above already owns the plain one.
        std::size_t assets = 0;
        if (!o.assets_dir.empty()) {
            namespace fs = std::filesystem;
            const fs::path root(o.assets_dir);
            if (!fs::is_directory(root)) {
                throw std::runtime_error("--assets " + o.assets_dir + " is not a directory");
            }
            std::vector<fs::path> files;
            for (const auto& entry : fs::recursive_directory_iterator(root)) {
                if (entry.is_regular_file()) files.push_back(entry.path());
            }
            std::sort(files.begin(), files.end());
            for (const auto& file : files) {
                std::ifstream in(file, std::ios::binary);
                if (!in) throw std::runtime_error("cannot read " + file.string());
                std::string bytes((std::istreambuf_iterator<char>(in)),
                                  std::istreambuf_iterator<char>());
                data_pak.add(fs::relative(file, root).generic_string(), bytes);
                ++assets;
            }
        }
        if (!o.assets_text.empty()) {
            for (const std::string& line : read_lines(o.assets_text)) {
                const std::size_t tab = line.find('\t');
                if (tab == std::string::npos) {
                    throw std::runtime_error("--assets-text line without a tab: " + line);
                }
                loc_extras.push_back({line.substr(0, tab), line.substr(tab + 1)});
            }
        }
        data_pak.add(kcd2::typing_actionmaps_path(o.modid), kcd2::emit_typing_actionmaps(o.modid));
        data_pak.add("Scripts/mods/" + o.modid + ".lua",
                     kcd2::emit_conversation_lua(o.modid, personas, o.dialogue_role,
                                                 o.dialogue_metarole, o.leave_hint, o.screen,
                                                 inboxes, quests, locate_souls, guard_souls,
                                                 story_souls, qa_npcs, dance_souls));
        data_pak.write(o.out + "/Data/" + o.modid + ".pak");

        for (auto& kv : emitted_ui_loc) {
            loc_extras.emplace_back(kv.first, std::move(kv.second));
        }
        // All 16 retail KCD2 Localization/*_xml.pak languages (verified against KCD2 1.5).
        // Emitting every language pak with English fallback ensures players running KCD2 in
        // German, Czech, or any other language never see raw @ui_moonshine_* keys while
        // per-language translations are rolled out.
        static const std::vector<std::string> kAllLanguages = {
            "Chineses",   "Chineset",  "Czech",      "English",
            "French",     "German",    "Italian",    "Japanese",
            "Korean",     "Polish",    "Portuguese", "Russian",
            "Spanish",    "Turkish",   "Ukrainian",  "Vietnamese",
        };
        std::vector<std::string> languages;
        if (o.language == "all" || o.language.empty()) {
            languages = kAllLanguages;
        } else {
            std::size_t pos = 0;
            while (pos < o.language.size()) {
                std::size_t comma = o.language.find(',', pos);
                std::string lang = (comma == std::string::npos)
                                       ? o.language.substr(pos)
                                       : o.language.substr(pos, comma - pos);
                if (!lang.empty()) languages.push_back(std::move(lang));
                if (comma == std::string::npos) break;
                pos = comma + 1;
            }
        }
        auto unescape_tsv = [](std::string_view s) {
            std::string out;
            out.reserve(s.size());
            for (std::size_t i = 0; i < s.size(); ++i) {
                if (s[i] == '\\' && i + 1 < s.size()) {
                    char n = s[i + 1];
                    if (n == 'n') { out.push_back('\n'); ++i; continue; }
                    if (n == 'r') { out.push_back('\r'); ++i; continue; }
                    if (n == 't') { out.push_back('\t'); ++i; continue; }
                    if (n == '\\') { out.push_back('\\'); ++i; continue; }
                }
                out.push_back(s[i]);
            }
            return out;
        };
        auto load_translation_tsv = [&](const std::string& lang) {
            std::map<std::string, std::string> tr;
            if (o.translations_dir.empty() || lang == "English") return tr;
            const std::filesystem::path p = std::filesystem::path(o.translations_dir) / (lang + ".tsv");
            std::ifstream in(p);
            if (!in) return tr;
            std::string line;
            while (std::getline(in, line)) {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                if (line.empty() || line[0] == '#') continue;
                const std::size_t tab = line.find('\t');
                if (tab == std::string::npos) continue;
                std::string k = unescape_tsv(std::string_view(line).substr(0, tab));
                std::string v = unescape_tsv(std::string_view(line).substr(tab + 1));
                if (!k.empty() && !v.empty()) tr[std::move(k)] = std::move(v);
            }
            return tr;
        };

        const std::string en_loc_xml = kcd2::emit_localization(o.modid, personas, loc_extras);
        for (const std::string& lang : languages) {
            kcd2::Pak loc_pak;
            const auto tr = load_translation_tsv(lang);
            if (tr.empty()) {
                loc_pak.add("text__" + o.modid + ".xml", en_loc_xml);
            } else {
                std::vector<std::pair<std::string, std::string>> localized = loc_extras;
                std::size_t replaced = 0;
                for (auto& kv : localized) {
                    auto it = tr.find(kv.first);
                    if (it == tr.end()) it = tr.find(kv.second);
                    if (it != tr.end()) {
                        kv.second = it->second;
                        ++replaced;
                    }
                }
                loc_pak.add("text__" + o.modid + ".xml",
                            kcd2::emit_localization(o.modid, personas, localized));
                std::cout << "  localized " << lang << "_xml.pak: " << replaced
                          << " strings from " << lang << ".tsv\n";
            }
            loc_pak.write(o.out + "/Localization/" + lang + "_xml.pak");
        }

        // Only wanted by the road that draws its own words. The caption comes in the game's
        // own face, which is Scaleform's and not the engine font system's to replace.
        //
        // Outside the pak, outside the mod folder, and under Engine rather than beside it.
        // All three were found the hard way. Inside the mod's own pak it changed nothing,
        // because an engine pak outranks a mod's. Loose in the game folder it also changed
        // nothing, because the fonts LoadFont reads are not there: it prepends a bare
        // "fonts/" and that resolves against the engine root, which is where Engine.pak
        // lives -- so fonts/subtitles.xml means Engine/Fonts/subtitles.xml, and a
        // game-folder Fonts is never consulted. Loose under Engine/Fonts does win, but only
        // at sys_PakPriority = 0, which opens from disk before looking in a pak -- and that
        // setting costs about seven seconds of every level load, so it is not on any more.
        // Overriding a file a pak also holds needs it; merely being found on disk, which is
        // all the words need, is satisfied by 1.
        if (o.screen.mode == "draw") {
            kcd2::write_file(o.out + "/loose/Engine/Fonts/" + o.screen.font + ".xml",
                             kcd2::emit_font_xml(o.screen.face));
        }

        kcd2::write_file(o.out + "/mod.manifest",
                         kcd2::emit_manifest(o.modid, o.name, o.description,
                                             o.version, o.author, o.kcd_version,
                                             o.created_on));
        if (!std::filesystem::exists(o.out + "/autopilot.cfg")) {
            kcd2::write_file(o.out + "/autopilot.cfg",
                             "# Moonshine on-foot autopilot travel (Tier 1 standalone config)\n"
                             "# Set enabled = false to disable autopilot travel, hints, and keybinds.\n"
                             "enabled = true\n"
                             "show_hints = true\n");
        }
        if (!std::filesystem::exists(o.out + "/wildlife.cfg")) {
            kcd2::write_file(o.out + "/wildlife.cfg",
                             "# Moonshine ambient Bohemian wildlife (Tier 1 standalone config)\n"
                             "# Set enabled = false to disable all added creatures\n"
                             "# (butterflies, moths, dragonflies, damselflies, and squirrels).\n"
                             "enabled = true\n");
        }

        std::cout << "wrote " << o.out << "\n"
                  << "  souls renamed: " << personas.size() << "\n"
                  << "  rule order:    "
                  << (o.rule_order ? std::to_string(o.rule_order) : std::string("source order"))
                  << "\n"
                  << "  assets:        " << assets << " files from "
                  << (o.assets_dir.empty() ? std::string("nowhere") : o.assets_dir) << "\n"
                  << "  menu option:   " << o.conversation_hint << "\n"
                  << "  on a giver:    " << o.favour_hint << "\n"
                  << "  dialogue:      "
                  << (o.dialogue ? std::to_string(talkable) + " souls given " + o.dialogue_role +
                                       " under " + o.dialogue_metarole +
                                       ", lines unlimited, beat " +
                                       std::to_string(o.beat_seconds).substr(0, 4) + "s"
                                 : std::string("none"))
                  << "\n"
                  << "  quests:        "
                  << (!o.dialogue ? std::string("none, they need the dialogue")
                      : !o.quests ? std::string("left out")
                      : quests.empty()
                          ? std::string("none written between talkable souls")
                          : std::to_string(quests.size()) + " between talkable souls (" +
                                std::to_string(std::count_if(quests.begin(), quests.end(),
                                                             [](const kcd2::Quest& q) { return !q.off_by_default; })) +
                                " on in a new game), " + std::to_string(beats) + " beats in the dialogue")
                  << "\n"
                  << "  words on screen: "
                  << (o.screen.mode == "caption"
                          ? std::string("a caption of the mod's own (Libs/UI/MoonshineCaption."
                                        "gfx), the game's face and place, set once a line")
                          : o.screen.mode == "draw"
                          ? "drawn " + std::to_string(o.screen.x).substr(0, 4) + " across and " +
                                std::to_string(o.screen.y).substr(0, 4) +
                                " down the screen, size " +
                                std::to_string(o.screen.size).substr(0, 4) + " in " +
                                o.screen.face + " through Fonts/" + o.screen.font + ".xml"
                          : std::string("the game's own notice widget"))
                  << "\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "kcd2modgen: " << e.what() << "\n";
        return 1;
    }
}
