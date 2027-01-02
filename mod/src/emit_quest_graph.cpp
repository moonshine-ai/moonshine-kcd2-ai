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
using namespace detail;

std::string emit_dialogue_project(const std::string& modid) {
    // Shipped projects carry PositionX/PositionY on each node for the Skald
    // canvas. They are editor state, so they are left off here.
    std::string s = skald_header(modid);
    s += "\t\t<Project Name=\"" + xml_escape(modid) + "\">\r\n";
    s += "\t\t\t<Definitions>\r\n";
    for (const char* level : kLevels) {
        s += "\t\t\t\t<Definition File=\"" + xml_escape(modid + "/" + std::string(level) + ".xml") +
             "\" />\r\n";
    }
    s += "\t\t\t</Definitions>\r\n";
    s += "\t\t\t<Nodes>\r\n";
    for (const char* level : kLevels) {
        s += "\t\t\t\t<" + std::string(level) + " Name=\"" + std::string(level) + "\" />\r\n";
    }
    s += "\t\t\t</Nodes>\r\n";
    s += "\t\t</Project>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return s;
}

std::string emit_quest_level(const std::string& modid,
                             const std::string& level,
                             const std::string& dialogue_name,
                             const std::vector<Persona>& personas,
                             const std::vector<Quest>& all_quests,
                             const std::vector<LocateSoul>& locate_souls,
                             bool with_guards,
                             const std::vector<QaNpc>& qa_npcs) {
    require_identifier(level, "level");
    // This level's quests only (Quest::level): a quest's graph belongs in the Level that is
    // awake where its parties live, and a link's before is looked for among these alone,
    // since an edge to a node in another Level names nothing.
    std::vector<Quest> quests;
    for (const Quest& q : all_quests) {
        if (q.level == level) quests.push_back(q);
    }
    std::string s = skald_header(modid);
    // The Level, under the Project above, as the shipped Barbora project nests its three
    // (Quests/Final/Barbora/trosecko.xml and the rest). A Level as the *root* of the mod's
    // graph was tried first (4 Oct 2026), with and without HibernateMode="Auto": the game
    // loaded it and ran the errand the same, and the journal still said "Different
    // region", so a root is not a level to the journal whatever it is called.
    //
    // One Level per game level, each with its own instance of the dialogue (kLevels in
    // emit.hpp). A single kutnohorsko Level carrying no HibernateMode was meant to stay
    // awake on every level and did not: around Trosky the request for the dialogue was
    // accepted and never run, so the Talk had words and no session (3 Nov 2026). The
    // attribute is the shipped Levels' own, so what sleeps and wakes with the level is
    // what the game's graphs do.
    s += "\t\t<Level Name=\"" + level + "\" HibernateMode=\"Auto\">\r\n";
    s += "\t\t\t<Definitions>\r\n";
    const std::string dir = level + "/";
    s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + dialogue_name + ".xml") + "\" />\r\n";
    if (with_guards) {
        s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + guard_dialogue_node() + ".xml") + "\" />\r\n";
    }
    // One file and one node per run (stages.md): a quest of one scene as before, a story's
    // same-giver scenes gathered under their head's name.
    const std::vector<QuestRun> runs = quest_runs(quests);
    for (const QuestRun& run : runs) {
        s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + quest_node(run.legs.front()->id) + ".xml") + "\" />\r\n";
    }
    for (const Quest& q : quests) {
        s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + giver_node(q.id) + ".xml") + "\" />\r\n";
        for (std::size_t i = 1; i <= q.clues.size(); ++i) {
            s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + clue_node(q.id, i) + ".xml") + "\" />\r\n";
        }
    }
    for (const bool female : {false, true}) {
        s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + thanks_node(female) + ".xml") + "\" />\r\n";
    }
    s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + stick_self_node() + ".xml") + "\" />\r\n";
    s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + dance_music_node() + ".xml") + "\" />\r\n";
    for (const std::string& dnode : dance_level_nodes_for(level)) {
        s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + dnode + ".xml") + "\" />\r\n";
    }
    if (level == "kutnohorsko") {
        for (const auto& st : kKuttenbergStallHails) {
            for (std::size_t v = 0; v < st.lines.size(); ++v) {
                s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + stall_hail_node(st.soul_name, v) + ".xml") + "\" />\r\n";
            }
        }
    }
    const std::size_t loc_shards = locate_shard_count(locate_souls, level);
    s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + locate_node(level) + ".xml") + "\" />\r\n";
    s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + qa_favor_node(level) + ".xml") + "\" />\r\n";
    for (const QaNpc& q : qa_npcs) {
        if (qa_has_quest(q) && q.level == level) {
            s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + qa_npc_quest_node(q.id) + ".xml") + "\" />\r\n";
        }
    }
    for (std::size_t sh = 0; sh < loc_shards; ++sh) {
        s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + locate_shard_node(level, sh) + ".xml") + "\" />\r\n";
    }
    const bool has_qa = level_has_qa_npcs(qa_npcs, level);
    if (has_qa) {
        for (std::size_t sh = 0; sh < kQaDialogueShards; ++sh) {
            s += "\t\t\t\t<Definition File=\"" + xml_escape(dir + qa_dialogue_shard_node(sh) + ".xml") + "\" />\r\n";
        }
    }
    s += "\t\t\t</Definitions>\r\n";
    s += "\t\t\t<Nodes>\r\n";
    s += "\t\t\t\t<" + dialogue_name + " Name=\"" + dialogue_name + "\" />\r\n";
    if (has_qa) {
        for (std::size_t sh = 0; sh < kQaDialogueShards; ++sh) {
            const std::string qsh = qa_dialogue_shard_node(sh);
            s += "\t\t\t\t<" + qsh + " Name=\"" + qsh + "\" />\r\n";
        }
    }
    if (with_guards) {
        const std::string gnode = guard_dialogue_node();
        s += "\t\t\t\t<" + gnode + " Name=\"" + gnode + "\" />\r\n";
    }
    for (const Quest& q : quests) {
        const std::string gv = giver_node(q.id);
        s += "\t\t\t\t<" + gv + " Name=\"" + gv + "\" />\r\n";
        for (std::size_t i = 1; i <= q.clues.size(); ++i) {
            const std::string cn = clue_node(q.id, i);
            s += "\t\t\t\t<" + cn + " Name=\"" + cn + "\" />\r\n";
        }
    }
    s += "\t\t\t\t<" + locate_node(level) + " Name=\"" + locate_node(level) + "\" />\r\n";
    s += "\t\t\t\t<" + qa_favor_node(level) + " Name=\"" + qa_favor_node(level) + "\" />\r\n";
    for (const QaNpc& q : qa_npcs) {
        if (qa_has_quest(q) && q.level == level) {
            const std::string qnode = qa_npc_quest_node(q.id);
            s += "\t\t\t\t<" + qnode + " Name=\"" + qnode + "\" />\r\n";
        }
    }
    for (std::size_t sh = 0; sh < loc_shards; ++sh) {
        const std::string sh_node = locate_shard_node(level, sh);
        s += "\t\t\t\t<" + sh_node + " Name=\"" + sh_node + "\" />\r\n";
    }
    // A beggar's thanks for a garment, in his own mouth (emit.hpp, thanks_class): the
    // hail's nodes in the Level, since a beggar is in no quest's graph, once for each
    // beggar who lives here -- his token's class, the trigger on it in Henry's pocket and
    // the request, of him by an asset of his own. One dialogue for a man and one for a
    // woman, the bark's role being by gender. The gate is a constant: a trigger with no
    // IsActive edge never fired from a mod's graph (bark probe, 15 Nov 2026), and a Level
    // has no quest state to hang one on.
    std::vector<const Persona*> beggars;
    {
        std::set<std::string> classes;
        for (const Persona& p : personas) {
            if (!thanks_in_level(p, level)) continue;
            if (!classes.insert(thanks_class(p)).second) {
                throw std::runtime_error("two beggars share the thanks token " + thanks_class(p) + " (" + p.soul_name + ")");
            }
            beggars.push_back(&p);
        }
    }
    s += "\t\t\t\t<ObjectProperties Name=\"almsPlayer\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
    s += "\t\t\t\t\t<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
    s += "\t\t\t\t</ObjectProperties>\r\n";
    s += "\t\t\t\t<Function Name=\"almsAlways\" MethodName=\"math::boolean::Or\" DeclaringType=\"math::boolean\">\r\n";
    s += "\t\t\t\t\t<Constant Name=\"A\" Value=\"true\" />\r\n";
    s += "\t\t\t\t\t<Constant Name=\"B\" Value=\"true\" />\r\n";
    s += "\t\t\t\t</Function>\r\n";
    for (const bool female : {false, true}) {
        s += "\t\t\t\t<" + thanks_node(female) + " Name=\"almsThanks" + (female ? "F" : "M") + "\" />\r\n";
    }
    s += "\t\t\t\t<" + stick_self_node() + " Name=\"stickSelf\" />\r\n";
    s += "\t\t\t\t<" + dance_music_node() + " Name=\"danceMusic\" />\r\n";
    for (const std::string& dnode : dance_level_nodes_for(level)) {
        s += "\t\t\t\t<" + dnode + " Name=\"" + dnode + "\" />\r\n";
    }
    s += "\t\t\t\t<Function Name=\"stickBarkClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
         "DeclaringType=\"wh::entitymodule\">\r\n";
    s += "\t\t\t\t\t<Constant Name=\"ItemClass\" Value=\"" + std::string(kStickBarkClass) + "\" />\r\n";
    s += "\t\t\t\t\t<Constant Name=\"Amount\" Value=\"1\" />\r\n";
    s += "\t\t\t\t</Function>\r\n";
    s += "\t\t\t\t<ItemDescriptorTrigger Name=\"stickBarkTrig\">\r\n";
    s += "\t\t\t\t\t<Edge From=\"stickBarkClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
    s += "\t\t\t\t\t<Edge From=\"almsPlayer.Inventory\" To=\"Inventory\" />\r\n";
    s += "\t\t\t\t\t<Edge From=\"almsAlways.bool\" To=\"IsActive\" />\r\n";
    s += "\t\t\t\t</ItemDescriptorTrigger>\r\n";
    s += "\t\t\t\t<Function Name=\"stickBarkReq\" MethodName=\"wh::xgenaimodule::RequestMonologue\" "
         "DeclaringType=\"wh::xgenaimodule\">\r\n";
    s += "\t\t\t\t\t<Asset Name=\"Souls\" Alias=\"player\" />\r\n";
    s += "\t\t\t\t\t<Constant Name=\"DecisionAlias\" Value=\"" +
         xml_escape(modid + "_" + level + "_stick_self") + "\" />\r\n";
    s += "\t\t\t\t\t<Constant Name=\"CanBeDelayed\" Value=\"true\" />\r\n";
    s += "\t\t\t\t\t<Constant Name=\"OverrideContextSuppress\" Value=\"true\" />\r\n";
    s += "\t\t\t\t\t<Edge From=\"stickBarkTrig.OnAcquire\" To=\"Exec\" />\r\n";
    s += "\t\t\t\t</Function>\r\n";
    s += "\t\t\t\t<Function Name=\"danceMusicClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
         "DeclaringType=\"wh::entitymodule\">\r\n";
    s += "\t\t\t\t\t<Constant Name=\"ItemClass\" Value=\"" + std::string(kDanceMusicClass) + "\" />\r\n";
    s += "\t\t\t\t\t<Constant Name=\"Amount\" Value=\"1\" />\r\n";
    s += "\t\t\t\t</Function>\r\n";
    s += "\t\t\t\t<ItemDescriptorTrigger Name=\"danceMusicTrig\">\r\n";
    s += "\t\t\t\t\t<Edge From=\"danceMusicClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
    s += "\t\t\t\t\t<Edge From=\"almsPlayer.Inventory\" To=\"Inventory\" />\r\n";
    s += "\t\t\t\t\t<Edge From=\"almsAlways.bool\" To=\"IsActive\" />\r\n";
    s += "\t\t\t\t</ItemDescriptorTrigger>\r\n";
    s += "\t\t\t\t<Function Name=\"danceMusicReq\" MethodName=\"wh::xgenaimodule::RequestMonologue\" "
         "DeclaringType=\"wh::xgenaimodule\">\r\n";
    s += "\t\t\t\t\t<Asset Name=\"Souls\" Alias=\"player\" />\r\n";
    s += "\t\t\t\t\t<Constant Name=\"DecisionAlias\" Value=\"" +
         xml_escape(modid + "_" + level + "_dance_music") + "\" />\r\n";
    s += "\t\t\t\t\t<Constant Name=\"CanBeDelayed\" Value=\"false\" />\r\n";
    s += "\t\t\t\t\t<Constant Name=\"OverrideContextSuppress\" Value=\"true\" />\r\n";
    s += "\t\t\t\t\t<Edge From=\"danceMusicTrig.OnAcquire\" To=\"Exec\" />\r\n";
    s += "\t\t\t\t</Function>\r\n";
    for (const Persona* p : beggars) {
        const std::string n = "_" + p->soul_name;
        s += "\t\t\t\t<Function Name=\"almsClass" + n + "\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
             "DeclaringType=\"wh::entitymodule\">\r\n";
        s += "\t\t\t\t\t<Constant Name=\"ItemClass\" Value=\"" + xml_escape(thanks_class(*p)) + "\" />\r\n";
        s += "\t\t\t\t\t<Constant Name=\"Amount\" Value=\"1\" />\r\n";
        s += "\t\t\t\t</Function>\r\n";
        s += "\t\t\t\t<ItemDescriptorTrigger Name=\"almsThanked" + n + "\">\r\n";
        s += "\t\t\t\t\t<Edge From=\"almsClass" + n + ".ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
        s += "\t\t\t\t\t<Edge From=\"almsPlayer.Inventory\" To=\"Inventory\" />\r\n";
        s += "\t\t\t\t\t<Edge From=\"almsAlways.bool\" To=\"IsActive\" />\r\n";
        s += "\t\t\t\t</ItemDescriptorTrigger>\r\n";
        s += "\t\t\t\t<Function Name=\"almsBark" + n + "\" MethodName=\"wh::xgenaimodule::RequestMonologue\" "
             "DeclaringType=\"wh::xgenaimodule\">\r\n";
        s += "\t\t\t\t\t<Asset Name=\"Souls\" Alias=\"" + xml_escape(thanks_asset(*p)) + "\" />\r\n";
        s += "\t\t\t\t\t<Constant Name=\"DecisionAlias\" Value=\"" +
             xml_escape(thanks_alias(modid, level, p->gender == "female")) + "\" />\r\n";
        s += "\t\t\t\t\t<Constant Name=\"CanBeDelayed\" Value=\"true\" />\r\n";
        s += "\t\t\t\t\t<Constant Name=\"OverrideContextSuppress\" Value=\"true\" />\r\n";
        s += "\t\t\t\t\t<Edge From=\"almsThanked" + n + ".OnAcquire\" To=\"Exec\" />\r\n";
        s += "\t\t\t\t</Function>\r\n";
    }
    // Prototype: suppress base-game passing greetings (crime_dontGreetPlayer) on all
    // Kuttenberg outdoor stall holders and wire their 4 custom RequestMonologue barks each.
    if (level == "kutnohorsko") {
        s += "\t\t\t\t<SetEntityContext Name=\"stallQuiet\">\r\n";
        s += "\t\t\t\t\t<Constant Name=\"Context\" Value=\"crime_dontGreetPlayer\" />\r\n";
        s += "\t\t\t\t\t<Asset Name=\"Souls\" Alias=\"stallHolders\" />\r\n";
        s += "\t\t\t\t\t<Edge From=\"almsAlways.bool\" To=\"IsActive\" />\r\n";
        s += "\t\t\t\t</SetEntityContext>\r\n";
        for (std::size_t si = 0; si < kKuttenbergStallHails.size(); ++si) {
            const auto& st = kKuttenbergStallHails[si];
            for (std::size_t v = 0; v < st.lines.size(); ++v) {
                const std::string tag = std::string("_") + st.soul_name + "_" + std::to_string(v);
                s += "\t\t\t\t<" + stall_hail_node(st.soul_name, v) + " Name=\"stallTalk" + tag + "\" />\r\n";
                s += "\t\t\t\t<Function Name=\"stallClass" + tag + "\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                     "DeclaringType=\"wh::entitymodule\">\r\n";
                s += "\t\t\t\t\t<Constant Name=\"ItemClass\" Value=\"" + xml_escape(stall_hail_class(si, v)) + "\" />\r\n";
                s += "\t\t\t\t\t<Constant Name=\"Amount\" Value=\"1\" />\r\n";
                s += "\t\t\t\t</Function>\r\n";
                s += "\t\t\t\t<ItemDescriptorTrigger Name=\"stallTrig" + tag + "\">\r\n";
                s += "\t\t\t\t\t<Edge From=\"stallClass" + tag + ".ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
                s += "\t\t\t\t\t<Edge From=\"almsPlayer.Inventory\" To=\"Inventory\" />\r\n";
                s += "\t\t\t\t\t<Edge From=\"almsAlways.bool\" To=\"IsActive\" />\r\n";
                s += "\t\t\t\t</ItemDescriptorTrigger>\r\n";
                s += "\t\t\t\t<Function Name=\"stallBark" + tag + "\" MethodName=\"wh::xgenaimodule::RequestMonologue\" "
                     "DeclaringType=\"wh::xgenaimodule\">\r\n";
                s += "\t\t\t\t\t<Asset Name=\"Souls\" Alias=\"" + xml_escape(stall_hail_asset(st.soul_name)) + "\" />\r\n";
                s += "\t\t\t\t\t<Constant Name=\"DecisionAlias\" Value=\"" +
                     xml_escape(stall_hail_alias(modid, st.soul_name, v)) + "\" />\r\n";
                s += "\t\t\t\t\t<Constant Name=\"CanBeDelayed\" Value=\"true\" />\r\n";
                s += "\t\t\t\t\t<Constant Name=\"OverrideContextSuppress\" Value=\"true\" />\r\n";
                s += "\t\t\t\t\t<Edge From=\"stallTrig" + tag + ".OnAcquire\" To=\"Exec\" />\r\n";
                s += "\t\t\t\t</Function>\r\n";
            }
        }
    }
    // Every quest hangs off the one dialogue: an Edge from the port a sequence fires
    // to the In port of the quest it belongs to, the way a shipped Level wires its
    // dialogues into its quests. From is node.port, To is the port on this node.
    // A scene's link is told when the favour before it is done the way it wants, for its
    // giver's marker: the before's `done` ports (done, done_truth, done_<untrue way>)
    // feed the link's `before_open`, through an Or here when the link follows more than
    // one way. A way the before cannot end is left out; a link whose before is not among
    // the quests is left unwired, and its marker never shows, as the Lua never offers it.
    std::vector<std::string> ors;
    const auto before_sources = [&](const Quest& q) {
        std::vector<std::string> out;
        const auto before = std::find_if(quests.begin(), quests.end(),
                                         [&](const Quest& other) { return other.id == q.after_quest_id; });
        if (before == quests.end()) return out;
        // The before's ports sit on its run's node: bare on a run of one scene, prefixed
        // with the scene on a run of several.
        const Quest& before_head = run_head(runs, before->id);
        const bool before_multi = before_head.id != before->id || [&] {
            for (const QuestRun& run : runs) {
                if (run.legs.front()->id == before_head.id) return run.legs.size() > 1;
            }
            return false;
        }();
        const std::string from = quest_node(before_head.id) + "." + (before_multi ? quest_node(before->id) + "_done" : "done");
        if (q.after_how.empty()) {
            out.push_back(from);
            return out;
        }
        const std::vector<std::string> ways = before->resolutions();
        std::size_t start = 0;
        while (start <= q.after_how.size()) {
            const std::size_t bar = q.after_how.find('|', start);
            const std::string token = q.after_how.substr(start, bar == std::string::npos ? std::string::npos : bar - start);
            if (token == "truth") {
                out.push_back(from + "_truth");
            } else if (token == "plain") {
                out.push_back(from + "_plain");
            } else if (!token.empty() && std::find(ways.begin(), ways.end(), token) != ways.end()) {
                out.push_back(from + "_" + token);
            }
            if (bar == std::string::npos) break;
            start = bar + 1;
        }
        return out;
    };
    for (const QuestRun& run : runs) {
        const Quest& q = *run.legs.front();
        const bool multi = run.legs.size() > 1;
        const std::string node = quest_node(q.id);
        // RequiredForOutput names the Level the node is exported with, as on every quest's
        // instance node in the shipped Levels (<bratriZCimburka Name="…"
        // RequiredForOutput="kutnohorsko">). It is the enclosing Level's name, always; a
        // node tagged for another level than its own has no measured meaning. On its own
        // it did nothing for the journal's region; the Level did.
        s += "\t\t\t\t<" + node + " Name=\"" + node + "\" RequiredForOutput=\"" + level + "\">\r\n";
        for (const Quest* leg : run.legs) {
            const std::string gv = giver_node(leg->id);
            for (const std::string& command : quest_commands(*leg)) {
                const std::string port = quest_port({leg->id, command, 0});
                const std::string target_port = multi ? port : command;
                s += "\t\t\t\t\t<Edge From=\"" + dialogue_name + "." + port + "\" To=\"" +
                     target_port + "\" />\r\n";
                s += "\t\t\t\t\t<Edge From=\"" + gv + "." + command + "\" To=\"" +
                     target_port + "\" />\r\n";
            }
            // If another quest `prev` auto-starts this leg on completion (`auto_next`),
            // wire `prev`'s native Skald giver complete ports directly into this leg's
            // accept port so Tier 1 / native Skald turn-in activates this leg's Skald graph
            // immediately (enabling Look-At triggers, holder Port('active'), etc.).
            // Likewise, if `prev` chains directly into this same-giver follow-up inside its
            // turn-in conversation (`next_offer_dec`), wire `prev`'s `next_accept` port into
            // this leg's accept port so accepting in the same dialogue activates this leg.
            const std::string acc_port = multi ? quest_port({leg->id, "accept", 0}) : "accept";
            for (const Quest& prev : quests) {
                if (prev.auto_next == leg->id) {
                    const std::string pgv = giver_node(prev.id);
                    s += "\t\t\t\t\t<Edge From=\"" + pgv + ".complete\" To=\"" + acc_port + "\" />\r\n";
                    const std::vector<std::string> pcmds = quest_commands(prev);
                    if (std::find(pcmds.begin(), pcmds.end(), "complete_secret") != pcmds.end()) {
                        s += "\t\t\t\t\t<Edge From=\"" + pgv + ".complete_secret\" To=\"" + acc_port + "\" />\r\n";
                    }
                }
                if (const Quest* chained = find_same_giver_next(prev, quests); chained && chained->id == leg->id) {
                    s += "\t\t\t\t\t<Edge From=\"" + giver_node(prev.id) + ".next_accept\" To=\"" + acc_port + "\" />\r\n";
                }
                if (const Quest* hchained = find_holder_lead_next(prev, quests); hchained && hchained->id == leg->id) {
                    const Quest& prev_head = run_head(runs, prev.id);
                    const bool prev_multi = prev_head.id != prev.id || [&] {
                        for (const QuestRun& pr : runs) {
                            if (pr.legs.front()->id == prev_head.id) return pr.legs.size() > 1;
                        }
                        return false;
                    }();
                    const std::string src_pfx =
                        quest_node(prev_head.id) + "." + (prev_multi ? quest_node(prev.id) + "_" : "");
                    s += "\t\t\t\t\t<Edge From=\"" + src_pfx + "next_accept\" To=\"" + acc_port + "\" />\r\n";
                    const std::vector<std::string> lcmds = quest_commands(*leg);
                    if (!leg->offer_threat.empty() && !leg->offer_threat_reply.empty()) {
                        const std::string tp =
                            std::find(lcmds.begin(), lcmds.end(), "complete_threatened") != lcmds.end()
                                ? "complete_threatened"
                                : "complete";
                        const std::string threat_port = multi ? quest_port({leg->id, tp, 0}) : tp;
                        s += "\t\t\t\t\t<Edge From=\"" + src_pfx + "next_threaten\" To=\"" + acc_port + "\" />\r\n";
                        s += "\t\t\t\t\t<Edge From=\"" + src_pfx + "next_threaten\" To=\"" + threat_port + "\" />\r\n";
                    }
                    if (!leg->giver_offer_no.empty() && !leg->giver_offer_no_reply.empty() &&
                        std::find(lcmds.begin(), lcmds.end(), "abandon") != lcmds.end()) {
                        const std::string aban_port = multi ? quest_port({leg->id, "abandon", 0}) : "abandon";
                        s += "\t\t\t\t\t<Edge From=\"" + src_pfx + "next_abandon\" To=\"" + acc_port + "\" />\r\n";
                        s += "\t\t\t\t\t<Edge From=\"" + src_pfx + "next_abandon\" To=\"" + aban_port + "\" />\r\n";
                    }
                }
            }
        }
        // A run's head may follow another giver's scene; its legs follow only each other.
        if (q.is_link()) {
            std::vector<std::string> sources = before_sources(q);
            if (sources.size() == 1) {
                s += "\t\t\t\t\t<Edge From=\"" + sources[0] + "\" To=\"before_open\" />\r\n";
            } else if (sources.size() > 1) {
                // Or'd two at a time in nodes of this project's own, named for the link.
                std::string any = sources[0];
                for (std::size_t i = 1; i < sources.size(); ++i) {
                    const std::string name = "open_" + q.id + "_" + std::to_string(i);
                    ors.push_back("\t\t\t\t<Function Name=\"" + name +
                                  "\" MethodName=\"math::boolean::Or\" DeclaringType=\"math::boolean\">\r\n"
                                  "\t\t\t\t\t<Edge From=\"" + any + "\" To=\"A\" />\r\n"
                                  "\t\t\t\t\t<Edge From=\"" + sources[i] + "\" To=\"B\" />\r\n"
                                  "\t\t\t\t</Function>\r\n");
                    any = name + ".bool";
                }
                s += "\t\t\t\t\t<Edge From=\"" + any + "\" To=\"before_open\" />\r\n";
            }
        }
        s += "\t\t\t\t</" + node + ">\r\n";
    }
    for (const std::string& node : ors) s += node;
    s += "\t\t\t</Nodes>\r\n";
    // Henry, for the thanks' triggers on his pocket (almsPlayer), and the beggars they
    // are asked of.
    s += "\t\t\t<Assets>\r\n";
    s += "\t\t\t\t<SoulAsset Name=\"player\" SharedSoulGuids=\"" + std::string(kPlayerSoulGuid) + "\" />\r\n";
    for (const Persona* p : beggars) {
        s += "\t\t\t\t<SoulAsset Name=\"" + xml_escape(thanks_asset(*p)) + "\" SharedSoulGuids=\"" +
             xml_escape(p->soul_guid) + "\" />\r\n";
    }
    if (level == "kutnohorsko") {
        std::string all_guids;
        for (std::size_t si = 0; si < kKuttenbergStallHails.size(); ++si) {
            if (si > 0) all_guids += ",";
            all_guids += kKuttenbergStallHails[si].soul_guid;
        }
        s += "\t\t\t\t<SoulAsset Name=\"stallHolders\" SharedSoulGuids=\"" + xml_escape(all_guids) + "\" />\r\n";
        for (const auto& st : kKuttenbergStallHails) {
            s += "\t\t\t\t<SoulAsset Name=\"" + xml_escape(stall_hail_asset(st.soul_name)) +
                 "\" SharedSoulGuids=\"" + xml_escape(st.soul_guid) + "\" />\r\n";
        }
    }
    s += "\t\t\t</Assets>\r\n";
    s += "\t\t</Level>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return s;
}

namespace {

std::string replace_all(std::string text, const std::string& from, const std::string& to) {
    std::size_t at = 0;
    while ((at = text.find(from, at)) != std::string::npos) {
        text.replace(at, from.size(), to);
        at += to.size();
    }
    return text;
}

}  // namespace

namespace detail {

// Whether an ending on a hand-in port leads on to a scene gated by `after_how` -- the
// Level's before_sources rule, read from the port's side: "" is the plain complete (the
// truth, as far as the graph can tell: every untrue way with a journal line has a port of
// its own), a way is itself, and an empty gate follows any ending.
bool port_leads_on(const std::string& how, const std::string& after_how) {
    if (after_how.empty()) return true;
    std::size_t start = 0;
    while (start <= after_how.size()) {
        const std::size_t bar = after_how.find('|', start);
        const std::string token = after_how.substr(start, bar == std::string::npos ? std::string::npos : bar - start);
        if (token == "truth") {
            if (how != "lied" && how != "quiet" && how != "kept" && how != "dead") return true;
        } else if (token == "plain") {
            // The plain complete alone (npcdb.hpp kResolutions): not any way with a line of
            // its own, truthful or not.
            if (how.empty()) return true;
        } else if (!token.empty() && token == how) {
            return true;
        }
        if (bar == std::string::npos) break;
        start = bar + 1;
    }
    return false;
}

}  // namespace detail

const Quest* find_same_giver_next(const Quest& prev, const std::vector<Quest>& quests) {
    if (!prev.auto_next.empty()) return nullptr;
    if (!prev.giver_opinion_ask.empty() && !prev.giver_opinion_rows[0].empty()) return nullptr;
    for (const Quest& cand : quests) {
        if (cand.id == prev.id) continue;
        if (cand.after_quest_id != prev.id) continue;
        if (cand.giver_soul != prev.giver_soul) continue;
        if (port_leads_on("", cand.after_how) ||
            (prev.has_dictation() && port_leads_on("cursed", cand.after_how))) {
            return &cand;
        }
    }
    return nullptr;
}

const Quest* find_holder_lead_next(const Quest& prev, const std::vector<Quest>& quests) {
    if (prev.target_soul.empty() || (!prev.carries_word() && !prev.settles_on_truth())) return nullptr;
    const std::string how = prev.settles_on_truth() ? "truth" : "";
    for (const Quest& cand : quests) {
        if (cand.id == prev.id) continue;
        if (cand.after_quest_id != prev.id) continue;
        if (cand.giver_soul != prev.target_soul) continue;
        if (cand.level != prev.level) continue;
        if (port_leads_on(how, cand.after_how)) return &cand;
    }
    return nullptr;
}

std::vector<QuestRun> quest_runs(const std::vector<Quest>& quests) {
    // A scene joins its predecessor's run when the giver is the same; the head of a run
    // is a scene with no such predecessor. Runs in slate order of their heads, legs in link
    // order from the head (a branch's legs side by side, in slate order).
    std::map<std::string, const Quest*> by_id;
    for (const Quest& q : quests) by_id[q.id] = &q;
    const auto joins = [&](const Quest& q) -> const Quest* {
        if (q.after_quest_id.empty()) return nullptr;
        const auto it = by_id.find(q.after_quest_id);
        if (it == by_id.end() || it->second->giver_soul != q.giver_soul) return nullptr;
        return it->second;
    };
    std::vector<QuestRun> runs;
    for (const Quest& q : quests) {
        if (joins(q)) continue;
        QuestRun run;
        run.legs.push_back(&q);
        for (std::size_t i = 0; i < run.legs.size(); ++i) {
            for (const Quest& other : quests) {
                if (joins(other) == run.legs[i]) run.legs.push_back(&other);
            }
            if (run.legs.size() > quests.size()) throw std::runtime_error("scene links loop at " + q.id);
        }
        runs.push_back(std::move(run));
    }
    return runs;
}

const Quest& run_head(const std::vector<QuestRun>& runs, const std::string& quest_id) {
    for (const QuestRun& run : runs) {
        for (const Quest* leg : run.legs) {
            if (leg->id == quest_id) return *run.legs.front();
        }
    }
    throw std::runtime_error("quest " + quest_id + " is in no run");
}

namespace {

// One scene's share of a quest file: everything but the run's own nodes (questState, the
// giver's death, the household, the routine, the giver's marker, the Output). A quest of
// one scene is a run of one leg, and its text is byte for byte what it was before runs
// (stages.md); a run of several gets each leg's names suffixed (suffix_leg) and its ports
// the talk's own.
struct LegCtx {
    bool multi = false;
    // Whether the ending on this port ("" for the plain complete, else the way) leads on
    // to another scene of the run -- then the run is not done and the return stands.
    std::function<bool(const std::string&)> leads_on = [](const std::string&) { return false; };
    // The accept ports of the scenes that follow this one, which close its return.
    std::vector<std::string> follower_accepts;
    const Quest* holder_next = nullptr;
};

struct LegOut {
    std::string before;       // objState .. the onward nodes
    std::string after;        // targetDeath .. the holder
    std::string done_logic;   // isDone_<how>, untrue_N, not_untrue, isDoneTruth
    std::string types;        // the StateTypeEnumerations of the leg's Type
    std::string extra_types;  // whole <Type>s of the leg's other objectives (a seek's clues)
    std::string assets_a;     // target, onward, keepsake
    std::string assets_b;     // brawlers
    std::string objectives;
    std::string elements;     // the quest's <Elements>: the hail's look prompt
    std::string definitions;  // the holder's and the onward's files
    std::vector<std::string> in_ports, out_ports, trigger_out_ports;
    std::vector<std::string> done_edges, trigger_out_edges;  // Output edges, "<from> <to>"
    bool wants_player = false;
    std::vector<std::string> ways;
    std::vector<std::string> untrue_ways;
    std::vector<std::string> complete_ports;  // the leg's complete* ports, as named
    std::vector<std::string> row_completes;   // and the Talk rows among them, "<node>.<port>"
    // And the triggers among them that end the leg a way of their own with no row said (a
    // duel's man killed: "targetDeath.OnDeath", "dead"), for the run's Done.
    std::vector<std::pair<std::string, std::string>> way_completes;
    // And the Talk rows that give the errand up where they are said (the one asked's
    // abandon row: "holder.abandoned"), for the run's Failed beside the giver's give-up.
    std::vector<std::string> fail_sources;
};

LegOut emit_leg(const std::string& modid, const Quest& quest, const LegCtx& ctx) {
    LegOut out;
    if (quest.giver_guid.empty() ||
        (quest.target_guid.empty() && !quest.is_find() && !quest.is_pray() && !quest.is_spot() &&
         !quest.is_seek())) {
        throw std::runtime_error("quest " + quest.id + " needs both souls' guids");
    }
    // A find has nobody at the other end: no holder menu, no receiver, no default item,
    // and the marker sits on the giver, since the thing is wherever Henry finds it. A
    // travel has somebody at the other end but no dealings with them: the target is the
    // marker and the DistanceTrigger's origin, and nothing else -- no holder menu, no
    // item at all.
    // A beat has somebody at the other end with a menu of his own and no thing: the
    // SoulUnconsciousTrigger on him is the moment the journal marks. A pray has nobody and
    // nothing: the Lua's token item in the player's pocket is what the graph sees. A mind has
    // somebody with a menu, and its Out ports are the visits. A leave or a return is a
    // pray with a thing in Henry's pocket (made at accept, as a letter is) and a place to
    // put it down; the Lua's token is again what the graph sees, and the marker stays on
    // the giver (nothing can be added to the level, so the place is named in words). A
    // seek is a pray with the mod's own animal at the place: the Lua's token when Henry
    // stands over it is what the graph sees, and the marker again stays on the giver.
    const bool find = quest.is_find();
    const bool travel = quest.is_travel();
    const bool beat = quest.is_beat();
    const bool pray = quest.is_pray();
    const bool spot = quest.is_spot();
    const bool seek = quest.is_seek();
    const bool mind = quest.is_mind();
    const bool ask = quest.is_ask();
    // An ambush has somebody at the other end with a three-stage menu and a Document (the
    // directions, made in Henry's pocket by the Lua on the first stage's exit); the Lua's
    // token at the place in the hour is what the graph sees, and it sets the brawlers on
    // the player. A buy is a retrieve with a two-part price: the charm is seeded on the
    // holder as any retrieve's thing is, and the menu is the holder's own.
    const bool ambush = quest.is_ambush();
    const bool holder = quest.has_holder();
    // A duel (npcdb.hpp) is the man challenged on the player, sprung by the Lua's token as
    // Henry lands at the yard (the ambush's shape, with the brawl's victim the player and
    // the brawlers the target alone), his death the `dead` ending at once, and the note on
    // his body seeded as a retrieve's thing is, when one is written.
    const bool duel = quest.is_duel();
    const bool thingless = travel || beat || pray || seek || mind || ask || duel || quest.carries_word();
    // A find with a keepsake is marked on the keepsake itself, lying where the things grow
    // (an ItemOnGroundAsset, behaviors.md §10.4; the Lua lays it at accept): the first
    // marker on a place rather than a soul.
    const bool keepsake = quest.has_keepsake();
    // A seek whose giver cannot say where the animal went has an optional objective per
    // neighbour who can (Quest::clues), each marked on its holder, so the map says who to
    // ask; its own objective keeps the giver's marker like a pray's.
    const bool clues = seek && !quest.clues.empty();
    // And, once one of them has been asked, the place to search, marked on a thing the Lua
    // lays where the animal is first heard (Quest::has_search; emit.hpp search_class).
    const bool search = clues && quest.has_search();
    const bool inspect = quest.has_inspect();
    const bool stakeout = quest.has_stakeout();
    const bool cellar_chair = stakeout && !quest.stakeout_chair.empty();
    const char* marker = keepsake ? "keepsake" : cellar_chair ? "chairmark" : (find || pray || spot || seek) ? "giver" : "target";
    if (quest.item_class.empty() && !thingless) {
        throw std::runtime_error("quest " + quest.id + " names no item class");
    }
    auto key = [&](const char* field) { return xml_escape(quest_key(modid, quest.id, field)); };
    // The port a command arrives on: bare in a quest of one scene, the talk's own
    // q_<id>_<command> in a run of several (the Level wires like to like).
    auto P = [&](const std::string& command) {
        return ctx.multi ? quest_port({quest.id, command, 0}) : command;
    };
    // What the leg's own nodes read for "this errand is on": the run's questState in a
    // quest of one scene, the leg's own bool in a run (legActive, suffixed below).
    const std::string active_bool = ctx.multi ? "legActive.State" : "questState.Active";
    const std::string on_active = ctx.multi ? P("accept") : "questState.OnActive";
    const std::string done_bool = ctx.multi ? "legDone.State" : "questState.Done";
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };

    const std::vector<std::string> commands = quest_commands(quest);
    const std::vector<std::string> ways = quest.resolutions();
    const std::vector<std::string> untrue_ways = [&] {
        std::vector<std::string> list;
        for (const std::string& how : ways) {
            if (untrue_how(how)) list.push_back(how);
        }
        return list;
    }();
    out.ways = ways;
    out.untrue_ways = untrue_ways;
    for (const std::string& command : commands) {
        out.in_ports.push_back(P(command));
        if (command != "accept" && command != "onward" && command != "abandon") out.complete_ports.push_back(P(command));
    }
    // What fires the leg's reward and save: the quest's Done in a quest of one scene, the
    // leg's own hand-in ports in a run (the run is done only at its last).
    const bool onward = quest.carries_on();
    const bool fall = quest.has_fall();
    // The rows of the game's own Talks that end the errand where they are said -- the one
    // an ask's or a plea's word is carried on to (the onward menu's hand row), the one a
    // word deliver tells (the holder's hand row) -- are the graph's plain complete as much
    // as the giver's complete port is, and are wired here as that. Until 19 Nov 2026 the
    // row's exit script queued the complete as a beat for the app's conversation to play,
    // and no conversation followed the row to play it: after Father Adam's refusal the
    // journal kept "Return the silver chalice" and "Beg Father Adam" open with their
    // markers (bugs.txt 19 Nov 2026). The Lua no longer queues it (QuestCarried,
    // QuestDelivered: QuestCommand's `fired`).
    std::vector<std::string> plain_completes = {P("complete")};
    if (onward) out.row_completes.push_back("onwardTalk.handover");
    if (quest.carries_word() && holder) out.row_completes.push_back("holder.handover");
    // The truth told where it settles the errand (npcdb.hpp truth_settles): the receiver
    // menu's own `truth` port is the plain complete, the way a word deliver's hand row is.
    const bool settles = quest.settles_on_truth() && holder;
    if (settles) out.row_completes.push_back("holder.truth");
    // A duel's man spared off his begging's menu (emit_beg_dialogue; bugs.txt 24 Nov 2026):
    // the forced dialogue's own `spared` port is the plain complete, the way the onward
    // menu's hand row is; the Lua pays his purse over at the row (DuelChoice).
    const bool beg = quest.has_duel_beg();
    if (beg) out.row_completes.push_back("begTalk.spared");
    for (const std::string& src : out.row_completes) {
        plain_completes.push_back(src);
        out.complete_ports.push_back(src);
    }
    const std::vector<std::string> on_done =
        ctx.multi ? out.complete_ports : std::vector<std::string>{"questState.OnDone"};
    if (holder) out.definitions += t(4) + "<Definition File=\"" + xml_escape(holder_node(quest.id) + ".xml") + "\" />\r\n";
    if (quest.has_follow()) {
        out.definitions += t(4) + "<Definition File=\"" + xml_escape(followed_node(quest.id) + ".xml") + "\" />\r\n";
    }
    if (quest.has_bedside()) {
        out.definitions += t(4) + "<Definition File=\"" + xml_escape(bedside_node(quest.id) + ".xml") + "\" />\r\n";
    }
    if (quest.has_duel_taunt()) {
        out.definitions += t(4) + "<Definition File=\"" + xml_escape(taunt_node(quest.id) + ".xml") + "\" />\r\n";
    }
    if (beg) out.definitions += t(4) + "<Definition File=\"" + xml_escape(beg_node(quest.id) + ".xml") + "\" />\r\n";
    if (onward) out.definitions += t(4) + "<Definition File=\"" + xml_escape(onward_node(quest.id) + ".xml") + "\" />\r\n";
    if (quest.has_helper()) {
        out.definitions += t(4) + "<Definition File=\"" + xml_escape(helper_node(quest.id) + ".xml") + "\" />\r\n";
    }
    if (quest.has_counsel()) {
        out.definitions += t(4) + "<Definition File=\"" + xml_escape(counsel_node(quest.id) + ".xml") + "\" />\r\n";
    }
    if (quest.has_alt()) {
        out.definitions += t(4) + "<Definition File=\"" + xml_escape(alt_node(quest.id) + ".xml") + "\" />\r\n";
    }
    if (quest.has_dice_debtor()) {
        out.definitions += t(4) + "<Definition File=\"" + xml_escape(yara_node(quest.id) + ".xml") + "\" />\r\n";
    }
    if (!quest.hail.empty()) {
        out.definitions += t(4) + "<Definition File=\"" + xml_escape(hail_node(quest.id) + ".xml") + "\" />\r\n";
    }
    for (const SelfLine& line : self_lines(quest)) {
        out.definitions += t(4) + "<Definition File=\"" + xml_escape(self_node(quest.id, line) + ".xml") + "\" />\r\n";
    }
    if (has_street_line(quest)) {
        out.definitions += t(4) + "<Definition File=\"" + xml_escape(street_node(quest.id) + ".xml") + "\" />\r\n";
    }
    const std::string rfo = " RequiredForOutput=\"" + xml_escape(quest.level) + "\"";
    std::string s;
    // The one objective follows the quest state, and its own State is what the logs hang
    // off. Its type is the quest's own (Types, below), the way the shipped quests write
    // a journal line per ending (nemocnaDevecka's BroughtWrongCure / BroughtCorrectCure
    // are both Completed): Started when the quest goes Active, one Completed per way
    // the thing was won -- set straight from the complete port that says which, since
    // the quest's own OnDone cannot -- and Canceled on Failed. Updated, with the holder's
    // name still on the marker, when the holder dies with the thing on him.
    s += t(4) + "<State Name=\"objState\"" + rfo + " TypeT=\"" + xml_escape(objective_type(quest.id)) + "\">\r\n";
    s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetActive\" />\r\n";
    for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetDone\" />\r\n";
    for (const std::string& how : ways) {
        s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"Set" + resolution_state(how) + "\" />\r\n";
    }
    if (!quest.log_target_dead.empty()) {
        s += t(5) + "<Edge From=\"targetDeath.OnDeath\" To=\"SetTargetDead\" />\r\n";
    }
    // A duel's man killed in it: his death is the `dead` ending's Completed, with no row
    // said (LegOut::way_completes; the trigger below).
    const bool duel_dead = duel && std::find(ways.begin(), ways.end(), "dead") != ways.end();
    if (duel_dead) {
        s += t(5) + "<Edge From=\"targetDeath.OnDeath\" To=\"Set" + resolution_state("dead") + "\" />\r\n";
        out.way_completes.emplace_back("targetDeath.OnDeath", "dead");
        out.complete_ports.push_back("targetDeath.OnDeath");
    }
    // Given up to the giver's face (the app's `abandon`): the objective's own Canceled
    // line, and the quest's failure follows (questState below) for everything else.
    s += t(5) + "<Edge From=\"" + P("abandon") + "\" To=\"SetAbandoned\" />\r\n";
    // Henry turned from an ask to the man behind it (npcdb.hpp holder_turn): the one
    // asked's menu's `turned` port is the `threatened` ending, with no row said at the
    // giver's (LegOut::way_completes); and given up to the one asked's face, the same
    // Canceled line as the giver's give-up, with the run's failure (fail_sources).
    const bool turn = quest.has_turn() && holder;
    if (turn) {
        s += t(5) + "<Edge From=\"holder.turned\" To=\"Set" + resolution_state("threatened") + "\" />\r\n";
        out.way_completes.emplace_back("holder.turned", "threatened");
        out.complete_ports.push_back("holder.turned");
    }
    if (quest.has_holder_abandon() && holder) {
        s += t(5) + "<Edge From=\"holder.abandoned\" To=\"SetAbandoned\" />\r\n";
        out.fail_sources.push_back("holder.abandoned");
    }
    // A letter read on the way: the seal is broken the moment the page opens, and the
    // objective says so (Updated, log_opened), whoever it was meant for.
    const bool opened = quest.is_deliver() && !quest.log_opened.empty();
    if (opened) {
        s += t(5) + "<Edge From=\"opened.OnOpened\" To=\"SetOpened\" />\r\n";
    }
    // A travel's arrival: Henry within a dozen paces of the one he was sent to look at,
    // and the objective says so (Updated, log_seen) with the marker back on the giver.
    const bool seen = travel && !quest.log_seen.empty();
    if (seen) {
        s += t(5) + "<Edge From=\"seen.OnMatch\" To=\"SetSeen\" />\r\n";
    }
    // A beat's moment: the man goes down, and the objective says so (Updated, log_beaten)
    // with the marker back on the giver.
    const bool beaten = beat && !quest.log_beaten.empty();
    if (beaten) {
        s += t(5) + "<Edge From=\"beaten.OnUnconscious\" To=\"SetBeaten\" />\r\n";
    }
    // A beat's other moment: the man talked round at his menu (the handover port, whichever
    // of persuade, threaten or pay won it), and the objective says so (Completed,
    // log_yielded) with the marker back on the giver. Until 20 Nov 2026 only the knock-down
    // moved the objective, so Benesh persuaded kept his marker and "Persuade Benesh" stood
    // in the book while he walked to Bylany (bugs.txt 20 Nov 2026).
    const bool yielded = beaten && holder;
    if (yielded) {
        s += t(5) + "<Edge From=\"holder.handover\" To=\"SetYielded\" />\r\n";
    }
    // A pray's: the token the Lua makes when Henry has knelt (Updated, log_prayed).
    const bool prayed = pray && !quest.log_prayed.empty();
    // A leave's or a return's: the token the Lua makes when the thing is put down (Updated,
    // log_left).
    const bool left = spot && !quest.log_left.empty();
    // A seek's: the token the Lua makes when Henry stands over the animal found (Updated,
    // log_found).
    const bool found = seek && !quest.log_found.empty();
    if (prayed) {
        s += t(5) + "<Edge From=\"prayed.OnAcquire\" To=\"SetPrayed\" />\r\n";
    }
    if (left) {
        s += t(5) + "<Edge From=\"left.OnAcquire\" To=\"SetLeft\" />\r\n";
    }
    if (found) {
        s += t(5) + "<Edge From=\"found.OnAcquire\" To=\"SetFound\" />\r\n";
    }
    // An ask's moment: the one asked gives up the truth, which is the menu's handover port
    // (whichever of persuade, threaten or pay won it), and the objective says so (Updated,
    // log_told) with the marker back on the giver.
    const bool told = (ask || ambush) && !quest.log_told.empty();
    if (told) {
        s += t(5) + "<Edge From=\"holder.handover\" To=\"SetTold\" />\r\n";
    }
    // A retrieve's or a buy's mid-moment: the holder has given the thing up, and the
    // journal says so (Updated, log_handed) with the marker back on the giver. A
    // deliver's: the receiver has taken it (its menu's handover port is the same).
    // Not a word deliver's: its hand row is the plain complete (above), with nothing to
    // carry back and no "Return to <giver>".
    const bool handed = (quest.is_retrieve() || quest.is_buy() || (quest.is_deliver() && !quest.carries_word())) && holder;
    if (handed) {
        s += t(5) + "<Edge From=\"holder.handover\" To=\"SetHanded\" />\r\n";
        if (quest.has_bedside()) s += t(5) + "<Edge From=\"bedsideTalk.handover\" To=\"SetHanded\" />\r\n";
        // Or taken out of the chest (the watch's taken token; notes.md 14 Oct 2026).
        if (quest.has_chest()) s += t(5) + "<Edge From=\"taken.OnAcquire\" To=\"SetHanded\" />\r\n";
    }
    // An unyielding holder's refusal (In the Stocks): the menu's `rebuffed` port, the
    // journal's Updated line with the marker back on the giver. With a helper, the giver's
    // naming of them (the Lua's token on the app's `named` directive: Updated, log_named,
    // the optional objective opened), the door bought (the helper menu's `door` port:
    // Updated, log_letin) and the key got (its `key` port: Updated, log_keyed).
    const Quest filled = with_holder_lines(quest);
    const bool rebuffed = quest.is_unyielding();
    const bool named = quest.has_helper();
    const bool keyed = quest.has_key();
    if (rebuffed) s += t(5) + "<Edge From=\"holder.rebuffed\" To=\"SetRebuffed\" />\r\n";
    const bool scared = quest.has_helper_threat();
    if (named) {
        s += t(5) + "<Edge From=\"named.OnAcquire\" To=\"SetNamed\" />\r\n";
        s += t(5) + "<Edge From=\"helperTalk.door\" To=\"SetLetin\" />\r\n";
        // The threat row won fires its own port, not the door's, so the journal has the
        // scared line and not the one about her money.
        if (scared) s += t(5) + "<Edge From=\"helperTalk.scared\" To=\"SetScared\" />\r\n";
        if (keyed) s += t(5) + "<Edge From=\"helperTalk.key\" To=\"SetKeyed\" />\r\n";
    }
    // The counsel's argument got (Blind Pride's Brother Thomas; the counsel menu's `asked`
    // port): Updated, log_counselled, the marker back on the holder it is to be put to.
    const bool counselled = quest.has_counsel();
    if (counselled) s += t(5) + "<Edge From=\"counselTalk.asked\" To=\"SetCounselled\" />\r\n";
    const bool alt_opt = quest.has_alt();
    const bool yara_opt = quest.has_dice_debtor();
    if (alt_opt && !quest.log_alt.empty()) s += t(5) + "<Edge From=\"altTalk.paid\" To=\"SetAlt\" />\r\n";
    // The warning promised (npcdb.hpp warn_soul): its own optional objective, below; the
    // fetch objective has no line of it.
    const bool warned = quest.has_warn();
    // A dictated letter written (the Lua's token on the app's `wrote_<digits>` directive,
    // the naming's shape): Updated, log_written, the marker on the receiver.
    const bool written = quest.has_written_log();
    if (written) s += t(5) + "<Edge From=\"written.OnAcquire\" To=\"SetWritten\" />\r\n";
    // An exposure's holder caught where he should not be (the Lua's token when Henry finds
    // him with the witness in the night hours: WatchExpose): Updated, log_caught, the marker
    // staying on the holder, who is now to be faced with it.
    const bool caught = quest.has_expose();
    if (caught) s += t(5) + "<Edge From=\"caught.OnAcquire\" To=\"SetCaught\" />\r\n";
    // The holder turning on Henry behind him in the street (the Lua's token on a sighting
    // the graph's PerceptionTrigger reported and the Lua judged: GraphSaid): Updated,
    // log_followed, the marker staying on him.
    const bool followed = quest.has_follow();
    if (followed) s += t(5) + "<Edge From=\"followed.OnAcquire\" To=\"SetFollowed\" />\r\n";
    // The street night's marker on him and off again (emit.hpp mark_shown_class): the two
    // tokens the Lua makes as his hours come and go (WatchMarker), through the triggers
    // below, live while there is a night still to be caught (marking).
    if (followed) {
        s += t(5) + "<Edge From=\"markShown.OnAcquire\" To=\"SetShown\" />\r\n";
        s += t(5) + "<Edge From=\"markHidden.OnAcquire\" To=\"SetHidden\" />\r\n";
    }
    // The bedside's denouncing (the holder menu's `denounced` port): Henry walked out with
    // nothing, and the giver is to be told so (Updated, log_denounced, the marker on her).
    const bool bedside = quest.has_bedside();
    if (bedside) {
        s += t(5) + "<Edge From=\"holder.denounced\" To=\"SetDenouncing\" />\r\n";
        s += t(5) + "<Edge From=\"bedsideTalk.denounced\" To=\"SetDenouncing\" />\r\n";
    }
    // A find's mid-moment: the count of the thing in Henry's pocket reaches what was asked
    // (the ItemDescriptorTrigger below, the shape of the shipped zasobovani/sber_raku).
    // The gathering objective is Completed at that moment (log_gathered), the way the
    // game's own collecting errands tick the gather off and open the return, so the
    // "5/5" does not stand as an open objective beside "Return to Joan" (notes.md,
    // 7 Oct 2026). Dropping below the count afterwards changes nothing: the trigger is
    // switched off at the same moment (the `gathering` state below), as the shipped
    // graph's hidden Progress state switches its own off, so the hand-in's taking of
    // the things cannot flash "1/5" on the HUD while the quest closes.
    const bool gathered = find && quest.count > 0;
    if (gathered) {
        s += t(5) + "<Edge From=\"gathered.OnTargetAmountAcquire\" To=\"SetGathered\" />\r\n";
    }
    // And, for an ask whose word is carried on, the giver told and Henry sent on (Updated,
    // log_onward) with the marker on the one he is sent to; the last objective (below)
    // opens off the same port. Not when the mid-moment ticked this objective off (the
    // thing handed, the truth got): an Updated after the Completed stood "Return the
    // silver chalice to Father Adam" open again in the book after Benesh's plea (bugs.txt
    // 20 Nov 2026), so there the onward line goes on the last objective's own Started.
    const bool onward_on_fetch = onward && !(told || handed);
    if (onward_on_fetch) {
        s += t(5) + "<Edge From=\"" + P("onward") + "\" To=\"SetOnward\" />\r\n";
    }
    // An ambush's two moments before that: the directions given (the menu's first stage,
    // its own Out port: Updated, log_directed) and the trap sprung (the token the Lua makes
    // with Henry at the place in the hour: Updated, log_ambushed).
    const bool directed = ambush && !quest.log_directed.empty();
    const bool ambushed = (ambush || duel) && !quest.log_ambushed.empty();
    if (directed) {
        s += t(5) + "<Edge From=\"holder.directed\" To=\"SetDirected\" />\r\n";
    }
    // A duel with a taunt (npcdb.hpp duel_taunt) is sprung at the taunt's end, when the men
    // are made (DuelLoose's sprung token), and its journal line and brawl hang off that.
    const std::string sprung_port = quest.has_duel_taunt() ? "sprung.OnAcquire" : "ambushed.OnAcquire";
    if (ambushed) {
        s += t(5) + "<Edge From=\"" + sprung_port + "\" To=\"SetAmbushed\" />\r\n";
    }
    // A duel's two made ones down and the man begging (the Lua's cowed token: Updated,
    // log_cowed, the brawl stopped).
    const bool cowed = quest.has_duel_cowed();
    if (cowed) {
        s += t(5) + "<Edge From=\"cowed.OnAcquire\" To=\"SetCowed\" />\r\n";
    }
    // A mind's visits: the target's own menu fires one port per visit (Updated, log_check_N).
    int checks = 0;
    if (mind) {
        for (int i = 0; i < 3 && i < quest.count && !quest.log_check[i].empty(); ++i) {
            s += t(5) + "<Edge From=\"holder.check" + std::to_string(i + 1) + "\" To=\"SetCheck" +
                 std::to_string(i + 1) + "\" />\r\n";
            checks = i + 1;
        }
    }
    // Failed on the giver's death alone, not on the quest's OnFailed, which the give-up
    // raises too and whose line would land on top of the Abandoned one.
    s += t(5) + "<Edge From=\"giverDeath.OnDeath\" To=\"SetFailed\" />\r\n";
    s += t(4) + "</State>\r\n";
    // The objective's node is named by the objective, the way the shipped files do it
    // (<predej_vdove_krizek Name="objectiveVisual5">): the element is the objective,
    // the Progress edge is what it shows.
    s += t(4) + "<fetch Name=\"objectiveVisual\"" + rfo + ">\r\n";
    s += t(5) + "<Edge From=\"objState.State\" To=\"Progress\" />\r\n";
    // The trigger's Tracker on the objective is what draws "2/5" in the book and on the
    // HUD (the shipped nasbirej_raky objective wires its tracker the same way).
    if (gathered) s += t(5) + "<Edge From=\"gathered.Tracker\" To=\"Tracker\" />\r\n";
    s += t(4) + "</fetch>\r\n";
    // The second objective, "Return to <giver>", for the kinds with a moment in the middle
    // that sends Henry back: the journal's objective line never changed on the first alone
    // (noted 4 Oct 2026 at an ask: the beggar told, and the book still said find out what
    // he knows), since one objective has one name. It goes Active off the same port that
    // writes the first's Updated line, so the journal gains the line and the marker moves
    // to the giver, and it is done or cancelled with the quest. ProgressFailable is the
    // game's own type for it (poustevnik_a_vdova.xml), with no log of its own: the first
    // objective's Updated entry already tells the story of the moment, and self-closing
    // EnumLogs are what 274 of the shipped objectives write where there is nothing to say.
    const std::string return_from = [&]() -> std::string {
        if (checks > 0) return "holder.check" + std::to_string(checks);
        // An ask with a fall sends Henry nowhere: the yes is the morning's meeting arranged
        // (arrangedState below opens off the same port; bugs.txt 22 Nov 2026).
        if (fall) return "";
        if (told || handed) return "holder.handover";
        if (seen) return "seen.OnMatch";
        if (beaten) return "beaten.OnUnconscious";
        if (prayed) return "prayed.OnAcquire";
        if (left) return "left.OnAcquire";
        if (found) return "found.OnAcquire";
        if (gathered) return "gathered.OnTargetAmountAcquire";
        if (alt_opt) return "altTalk.paid";
        return "";
    }();
    if (!return_from.empty()) {
        s += t(4) + "<State Name=\"returnState\"" + rfo + " TypeT=\"ProgressFailable\">\r\n";
        s += t(5) + "<Edge From=\"" + return_from + "\" To=\"SetActive\" />\r\n";
        // A beat's man talked round sends Henry back as the knock-down does.
        if (yielded) s += t(5) + "<Edge From=\"holder.handover\" To=\"SetActive\" />\r\n";
        if (alt_opt && return_from != "altTalk.paid") s += t(5) + "<Edge From=\"altTalk.paid\" To=\"SetActive\" />\r\n";
        if (bedside) s += t(5) + "<Edge From=\"bedsideTalk.handover\" To=\"SetActive\" />\r\n";
        // The thing out of the chest is another way to have it (the taken trigger writes
        // the first objective's Handed line, above), so the return opens from it too: until
        // 18 Nov 2026 only the holder's handover did, and a player who picked the lock had
        // the chalice and no "Return to Benesh" in the book or on the map (bugs.txt).
        if (quest.has_chest()) s += t(5) + "<Edge From=\"taken.OnAcquire\" To=\"SetActive\" />\r\n";
        // Done at the hand-in -- unless the ending leads on to another scene of this run,
        // when "Return to <giver>" stands until the next errand is taken up (its accept
        // closes it), so a player who walks out mid-offer still has the marker.
        if (!ctx.leads_on("")) for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetDone\" />\r\n";
        for (const std::string& how : ways) {
            if (!ctx.leads_on(how)) s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"SetDone\" />\r\n";
        }
        for (const std::string& port : ctx.follower_accepts) {
            s += t(5) + "<Edge From=\"" + port + "\" To=\"SetDone\" />\r\n";
        }
        // Henry is back, and sent on: the return is done and the last leg opens.
        if (onward) s += t(5) + "<Edge From=\"" + P("onward") + "\" To=\"SetDone\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetCanceled\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + std::string(kReturnObjective) + " Name=\"objectiveVisual2\"" + rfo + ">\r\n";
        s += t(5) + "<Edge From=\"returnState.State\" To=\"Progress\" />\r\n";
        s += t(4) + "</" + std::string(kReturnObjective) + ">\r\n";
    }
    // The third objective, for an ask whose word is carried on: "Tell <onward>", open from
    // the `onward` port (the giver told and paid, Henry sent on) with the marker on the one
    // sent to, done with the quest (the plain complete, which the onward menu fires), and
    // cancelled if the giver dies first. The same ProgressFailable shape as the return.
    if (onward) {
        s += t(4) + "<State Name=\"onwardState\"" + rfo + " TypeT=\"ProgressFailable\">\r\n";
        s += t(5) + "<Edge From=\"" + P("onward") + "\" To=\"SetActive\" />\r\n";
        for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetDone\" />\r\n";
        for (const std::string& how : ways) {
            s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"SetDone\" />\r\n";
        }
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetCanceled\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + std::string(kOnwardObjective) + " Name=\"objectiveVisual3\"" + rfo + ">\r\n";
        s += t(5) + "<Edge From=\"onwardState.State\" To=\"Progress\" />\r\n";
        s += t(4) + "</" + std::string(kOnwardObjective) + ">\r\n";
        // The onward soul's menu: offered while the last leg is open, and closed the moment
        // the word is said (its own handover port; the Lua on that row's exit completes
        // the quest).
        s += t(4) + "<State Name=\"carried\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"onwardTalk.handover\" To=\"SetTrue\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + onward_node(quest.id) + " Name=\"onwardTalk\">\r\n";
        s += t(5) + "<Edge From=\"onwardState.Active\" To=\"active\" />\r\n";
        s += t(5) + "<Edge From=\"carried.State\" To=\"handed\" />\r\n";
        s += t(4) + "</" + onward_node(quest.id) + ">\r\n";
    }
    // The morning's meeting, for an ask with a fall (Quest::has_fall): "Accompany <giver>
    // and <the one asked> to the bailiff", open from the holder's handover (the yes with its
    // condition is the arrangement; bugs.txt 22 Nov 2026) with the marker on the giver, done
    // with the quest -- the giver's Talk the morning after, which is the fallen ending --
    // and cancelled if the giver dies first. Its Started entry says nothing: the first
    // objective's Updated line (log_told) is the journal's word of the moment.
    if (fall) {
        s += t(4) + "<State Name=\"arrangedState\"" + rfo + " TypeT=\"ProgressFailable\">\r\n";
        s += t(5) + "<Edge From=\"holder.handover\" To=\"SetActive\" />\r\n";
        for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetDone\" />\r\n";
        for (const std::string& how : ways) {
            s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"SetDone\" />\r\n";
        }
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetCanceled\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + std::string(kArrangedObjective) + " Name=\"objectiveVisual9\"" + rfo + ">\r\n";
        s += t(5) + "<Edge From=\"arrangedState.State\" To=\"Progress\" />\r\n";
        s += t(4) + "</" + std::string(kArrangedObjective) + ">\r\n";
    }
    out.before = s;
    s.clear();
    // And the holder, when the journal has a line for it: the errand goes on -- the
    // thing is on the body -- so this only updates the objective.
    if (!quest.log_target_dead.empty() || duel_dead) {
        s += t(4) + "<SoulDeathTrigger Name=\"targetDeath\">\r\n";
        s += t(5) + "<Asset Name=\"Souls\" Alias=\"target\" />\r\n";
        s += t(5) + "<Edge From=\"" + active_bool + "\" To=\"IsActive\" />\r\n";
        s += t(4) + "</SoulDeathTrigger>\r\n";
    }
    if (duel) {
        // The yard: the Lua's token as Henry lands there (DuelSpring, with the man set
        // down facing him and the two made at his back), the ambush's trigger, and the brawl
        // module with the man and the two on the player; then the cowed token (WatchDuel: the two
        // down), which stops the brawl. Each live until it fires. The note on his body is
        // seeded as a retrieve's thing is (AddSoulDefaultItem), when one is written.
        if (ambushed) {
            s += t(4) + "<State Name=\"watching\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"ambushed.OnAcquire\" To=\"SetFalse\" />\r\n";
            for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<ObjectProperties Name=\"playerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
            s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
            s += t(4) + "</ObjectProperties>\r\n";
            s += t(4) + "<Function Name=\"tokenClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(token_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"ambushed\">\r\n";
            s += t(5) + "<Edge From=\"tokenClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"watching.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            if (quest.has_duel_taunt()) {
                // His word first (emit_taunt_dialogue; bugs.txt 22 Nov 2026): the spring
                // token enqueues the forced dialogue, the followed one's shape, the two
                // turned to each other; its ExitScript has the Lua make the men and send
                // the sprung token, which the brawl, the journal line and the cowing wait
                // on. WatchDuel sends it itself (kDuelTauntSeconds) if the dialogue never
                // plays.
                s += t(4) + "<Function Name=\"tauntParams\" MethodName=\"wh::dialogmodule::CreateDialogParams\" "
                            "DeclaringType=\"wh::dialogmodule\">\r\n";
                s += t(5) + "<Asset Name=\"Participants\" Alias=\"target\" />\r\n";
                s += t(5) + "<Constant Name=\"RotateParticipants\" Value=\"true\" />\r\n";
                s += t(4) + "</Function>\r\n";
                s += t(4) + "<" + taunt_node(quest.id) + " Name=\"tauntTalk\">\r\n";
                s += t(5) + "<Edge From=\"ambushed.OnAcquire\" To=\"EnqueueDialogue\" />\r\n";
                s += t(5) + "<Edge From=\"tauntParams.DialogParams\" To=\"DialogParams\" />\r\n";
                s += t(4) + "</" + taunt_node(quest.id) + ">\r\n";
                s += t(4) + "<State Name=\"loosing\" TypeT=\"bool\">\r\n";
                s += t(5) + "<Edge From=\"ambushed.OnAcquire\" To=\"SetTrue\" />\r\n";
                s += t(5) + "<Edge From=\"sprung.OnAcquire\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"targetDeath.OnDeath\" To=\"SetFalse\" />\r\n";
                for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
                s += t(4) + "</State>\r\n";
                s += t(4) + "<Function Name=\"sprungClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                            "DeclaringType=\"wh::entitymodule\">\r\n";
                s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(sprung_class(quest)) + "\" />\r\n";
                s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
                s += t(4) + "</Function>\r\n";
                s += t(4) + "<ItemDescriptorTrigger Name=\"sprung\">\r\n";
                s += t(5) + "<Edge From=\"sprungClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
                s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
                s += t(5) + "<Edge From=\"loosing.State\" To=\"IsActive\" />\r\n";
                s += t(4) + "</ItemDescriptorTrigger>\r\n";
            }
            if (cowed) {
                s += t(4) + "<State Name=\"cowing\" TypeT=\"bool\">\r\n";
                s += t(5) + "<Edge From=\"" + sprung_port + "\" To=\"SetTrue\" />\r\n";
                s += t(5) + "<Edge From=\"cowed.OnAcquire\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"targetDeath.OnDeath\" To=\"SetFalse\" />\r\n";
                for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
                s += t(4) + "</State>\r\n";
                s += t(4) + "<Function Name=\"cowedClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                            "DeclaringType=\"wh::entitymodule\">\r\n";
                s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(cowed_class(quest)) + "\" />\r\n";
                s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
                s += t(4) + "</Function>\r\n";
                s += t(4) + "<ItemDescriptorTrigger Name=\"cowed\">\r\n";
                s += t(5) + "<Edge From=\"cowedClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
                s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
                s += t(5) + "<Edge From=\"cowing.State\" To=\"IsActive\" />\r\n";
                s += t(4) + "</ItemDescriptorTrigger>\r\n";
            }
            // The man's day the yard from the carry (has_yard; bugs.txt 24 Nov 2026: the
            // forced dialogue's camera and stand-ins were set up where the scheduler had
            // him, 40 m off toward his tavern seat, with nobody in sight): the Lua's yard
            // token (FastTravelGo, before the clock is wound) turns the yard tag on, under
            // which the scheduler override's added link on his NPC hub makes the wrapper
            // his duel spot is written on his goal (build_scheduler.py), so the engine's
            // pull and the set-down agree. Off when the duel is done, either way, or he
            // is dead; the shape is the gone link's (goneLink).
            if (quest.has_yard()) {
                s += t(4) + "<State Name=\"placing\" TypeT=\"bool\">\r\n";
                s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
                s += t(5) + "<Edge From=\"placed.OnAcquire\" To=\"SetFalse\" />\r\n";
                s += t(4) + "</State>\r\n";
                s += t(4) + "<Function Name=\"yardClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                            "DeclaringType=\"wh::entitymodule\">\r\n";
                s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(yard_class(quest)) + "\" />\r\n";
                s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
                s += t(4) + "</Function>\r\n";
                s += t(4) + "<ItemDescriptorTrigger Name=\"placed\">\r\n";
                s += t(5) + "<Edge From=\"yardClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
                s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
                s += t(5) + "<Edge From=\"placing.State\" To=\"IsActive\" />\r\n";
                s += t(4) + "</ItemDescriptorTrigger>\r\n";
                s += t(4) + "<State Name=\"atYard\" TypeT=\"bool\">\r\n";
                s += t(5) + "<Edge From=\"placed.OnAcquire\" To=\"SetTrue\" />\r\n";
                for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"targetDeath.OnDeath\" To=\"SetFalse\" />\r\n";
                s += t(4) + "</State>\r\n";
                s += t(4) + "<SchedulerLinkActivation Name=\"yardLink\">\r\n";
                s += t(5) + "<Constant Name=\"LinkTag\" Value=\"" + xml_escape(yard_tag(modid, quest.id)) + "\" />\r\n";
                s += t(5) + "<Edge From=\"atYard.State\" To=\"IsActive\" />\r\n";
                s += t(4) + "</SchedulerLinkActivation>\r\n";
                // And a torch in his hand while his day is the yard (bugs.txt 25 Nov 2026:
                // "Paul Schmidt should be carrying a torch so he's more visible in the cut
                // scenes"): the engine draws and lights an NPC's light-source item of its
                // own accord at night out of doors, and this context (the shipped
                // interrupt_lookAround's, held over an NPC while he looks about with his
                // torch) forces it whatever his activity; the torch itself the Lua puts in
                // his inventory at the yard token (DuelKit, kDuelTorchClass). The fight's
                // own ForceForbidAutoTorch puts it away for the blows.
                s += t(4) + "<SetEntityContext Name=\"yardTorch\">\r\n";
                s += t(5) + "<Constant Name=\"Context\" Value=\"" + std::string(kDuelTorchContext) + "\" />\r\n";
                s += t(5) + "<Asset Name=\"Souls\" Alias=\"target\" />\r\n";
                s += t(5) + "<Edge From=\"atYard.State\" To=\"IsActive\" />\r\n";
                s += t(4) + "</SetEntityContext>\r\n";
            }
            // And on his knees once cowed (has_kneel; bugs.txt 24 Nov 2026: "he didn't
            // cower once the two bandits were beaten, he just walked around like normal"):
            // the kneel tag on from the cowed token, under which the added link above the
            // yard's takes him to the kneeling wrapper by routine_cowed_target; off with
            // the duel's end as the yard's is.
            if (quest.has_kneel()) {
                s += t(4) + "<State Name=\"kneeling\" TypeT=\"bool\">\r\n";
                s += t(5) + "<Edge From=\"cowed.OnAcquire\" To=\"SetTrue\" />\r\n";
                for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"targetDeath.OnDeath\" To=\"SetFalse\" />\r\n";
                s += t(4) + "</State>\r\n";
                s += t(4) + "<SchedulerLinkActivation Name=\"kneelLink\">\r\n";
                s += t(5) + "<Constant Name=\"LinkTag\" Value=\"" + xml_escape(kneel_tag(modid, quest.id)) + "\" />\r\n";
                s += t(5) + "<Edge From=\"kneeling.State\" To=\"IsActive\" />\r\n";
                s += t(4) + "</SchedulerLinkActivation>\r\n";
            }
            // His begging as a forced dialogue (emit_beg_dialogue; bugs.txt 24 Nov 2026):
            // enqueued kDuelBegDelaySeconds after the cowed token, by which the Lua has set
            // him down before Henry and turned the two to each other (DuelKneel; the
            // dialogue is weighed once, as it is enqueued, and wants them within arm's
            // reach), with the brawl already stopped by the token. The rows' ports are
            // wired where the leg's endings are (row_completes, way_completes).
            if (beg) {
                s += t(4) + "<Timer Name=\"begDelay\">\r\n";
                s += t(5) + "<Constant Name=\"Duration\" Value=\"" + std::to_string(kDuelBegDelaySeconds) + "s\" />\r\n";
                s += t(5) + "<Constant Name=\"TimeType\" Value=\"GameTime\" />\r\n";
                s += t(5) + "<Edge From=\"cowed.OnAcquire\" To=\"SetRunning\" />\r\n";
                s += t(4) + "</Timer>\r\n";
                s += t(4) + "<Function Name=\"begParams\" MethodName=\"wh::dialogmodule::CreateDialogParams\" "
                            "DeclaringType=\"wh::dialogmodule\">\r\n";
                s += t(5) + "<Asset Name=\"Participants\" Alias=\"target\" />\r\n";
                s += t(5) + "<Constant Name=\"RotateParticipants\" Value=\"true\" />\r\n";
                s += t(4) + "</Function>\r\n";
                s += t(4) + "<" + beg_node(quest.id) + " Name=\"begTalk\">\r\n";
                s += t(5) + "<Edge From=\"begDelay.OnFinished\" To=\"EnqueueDialogue\" />\r\n";
                s += t(5) + "<Edge From=\"begParams.DialogParams\" To=\"DialogParams\" />\r\n";
                s += t(4) + "</" + beg_node(quest.id) + ">\r\n";
            }
            s += emit_brawl(quest, ambushed);
        }
        if (!quest.item_class.empty()) {
            s += t(4) + "<State Name=\"always\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Constant Name=\"DefaultValue\" Value=\"true\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<AddSoulDefaultItem Name=\"holderItem\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(quest.item_class) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Purpose\" Value=\"Inventory\" />\r\n";
            s += t(5) + "<Constant Name=\"Mode\" Value=\"Create\" />\r\n";
            s += t(5) + "<Asset Name=\"Souls\" Alias=\"target\" />\r\n";
            s += t(5) + "<Edge From=\"always.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</AddSoulDefaultItem>\r\n";
        }
    } else if (travel) {
        // Nothing to seed and nothing to hand over. What the graph watches is the
        // ground: a DistanceTrigger between the one looked at and the player, the way
        // the shipped graphs watch a soul coming near (Operator/Distance constants,
        // OnMatch when it holds), live from the moment the errand is taken up until the
        // first match, so a second visit does not write the journal twice -- and not past
        // the death of the one looked at either: the journal has said there is nobody left
        // to observe, and standing over the body must not then say what they were doing
        // (measured: the pass that kills her put Henry beside her to do it, and the watch
        // wrote log_seen over log_target_dead).
        if (seen) {
            s += t(4) + "<State Name=\"watching\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"seen.OnMatch\" To=\"SetFalse\" />\r\n";
            if (!quest.log_target_dead.empty()) {
                s += t(5) + "<Edge From=\"targetDeath.OnDeath\" To=\"SetFalse\" />\r\n";
            }
            s += t(4) + "</State>\r\n";
            s += t(4) + "<DistanceTrigger Name=\"seen\">\r\n";
            s += t(5) + "<Asset Name=\"Origin\" Alias=\"target\" />\r\n";
            s += t(5) + "<Asset Name=\"Target\" Alias=\"player\" />\r\n";
            s += t(5) + "<Constant Name=\"Operator\" Value=\"LessEquals\" />\r\n";
            s += t(5) + "<Constant Name=\"Distance\" Value=\"" + std::to_string(kTravelSeenMetres) + "\" />\r\n";
            s += t(5) + "<Edge From=\"watching.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</DistanceTrigger>\r\n";
        }
        if (quest.has_brawl()) s += emit_brawl(quest, seen);
    } else if (beat) {
        // Nothing to seed. What the graph watches is the man: a SoulUnconsciousTrigger on
        // him (In IsActive, Souls; Out OnUnconscious), live from the moment the errand is
        // taken up until he goes down or dies, so a second knock-down does not write the
        // journal twice. His menu closes at the same moment (handed, below).
        if (beaten) {
            s += t(4) + "<State Name=\"watching\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"beaten.OnUnconscious\" To=\"SetFalse\" />\r\n";
            if (!quest.log_target_dead.empty()) {
                s += t(5) + "<Edge From=\"targetDeath.OnDeath\" To=\"SetFalse\" />\r\n";
            }
            s += t(4) + "</State>\r\n";
            s += t(4) + "<SoulUnconsciousTrigger Name=\"beaten\">\r\n";
            s += t(5) + "<Asset Name=\"Souls\" Alias=\"target\" />\r\n";
            s += t(5) + "<Edge From=\"watching.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</SoulUnconsciousTrigger>\r\n";
        }
    } else if (pray || spot || seek) {
        // Nothing to seed and nobody at the other end. The graph cannot see Henry kneel
        // (the shrines' interactions are bound per level in waitinglinks.xml, which a mod
        // cannot author), so the Lua watches his position and, when he has stood at the spot
        // long enough, makes a token of this quest's own item class in his pocket for a
        // moment; an ItemDescriptorTrigger on the player's inventory (the shape of the shipped
        // utils/item/itemclasstrigger_playerinventory module) fires OnAcquire on it. Live until
        // the first, so a second kneeling does not write the journal twice. A leave's and a
        // return's thing put down at the place is the same token under another name, and
        // so is a seek's animal found.
        if (prayed || left || found) {
            const char* trigger = prayed ? "prayed" : left ? "left" : "found";
            s += t(4) + "<State Name=\"watching\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"" + std::string(trigger) + ".OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<ObjectProperties Name=\"playerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
            s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
            s += t(4) + "</ObjectProperties>\r\n";
            s += t(4) + "<Function Name=\"tokenClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(token_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"" + std::string(trigger) + "\">\r\n";
            s += t(5) + "<Edge From=\"tokenClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"watching.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
        }
        if (clues) {
            // The seek's clue-holders (Quest::clues; emit.hpp clue_class): one optional
            // objective each, Active from the accept with the marker on the holder, Done
            // when Henry has asked them -- the app says `@quest <id> clue` as the clue topic
            // is picked at them, and the Lua makes a token of that holder's class, which
            // the asked<i> trigger here sees -- and Canceled when the animal is found without them,
            // or with the quest. The triggers are live only while the holder is still to be
            // asked (clueLive<i>), so a second asking changes nothing.
            //
            // Her marker off while she stands where Henry may not go (bugs.txt 9 Nov 2026,
            // "Lene was indoors in a private area when I found her"; emit.hpp
            // clue_shown_class): the objective's type is its own (clue_type), with the
            // street night's two marker-only states, Shown (Marker on her) and Hidden
            // (none), set by two tokens of hers from the Lua's WatchClues, which reads the
            // trespass labels under her each tick as WatchGiver does under the giver. Her
            // Active state carries the marker as before, so the accept marks her at once.
            if (!(prayed || left || found)) {
                s += t(4) + "<ObjectProperties Name=\"playerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
                s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
                s += t(4) + "</ObjectProperties>\r\n";
            }
            auto token_trigger = [&](const std::string& name, const std::string& cls, const std::string& live) {
                s += t(4) + "<Function Name=\"" + name + "Class\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                            "DeclaringType=\"wh::entitymodule\">\r\n";
                s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(cls) + "\" />\r\n";
                s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
                s += t(4) + "</Function>\r\n";
                s += t(4) + "<ItemDescriptorTrigger Name=\"" + name + "\">\r\n";
                s += t(5) + "<Edge From=\"" + name + "Class.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
                s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
                s += t(5) + "<Edge From=\"" + live + "\" To=\"IsActive\" />\r\n";
                s += t(4) + "</ItemDescriptorTrigger>\r\n";
            };
            for (std::size_t i = 1; i <= quest.clues.size(); ++i) {
                const std::string n = std::to_string(i);
                s += t(4) + "<State Name=\"askState" + n + "\"" + rfo + " TypeT=\"" + xml_escape(clue_type(quest.id, i)) + "\">\r\n";
                s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetActive\" />\r\n";
                s += t(5) + "<Edge From=\"clueShown" + n + ".OnAcquire\" To=\"SetShown\" />\r\n";
                s += t(5) + "<Edge From=\"clueHidden" + n + ".OnAcquire\" To=\"SetHidden\" />\r\n";
                s += t(5) + "<Edge From=\"asked" + n + ".OnAcquire\" To=\"SetDone\" />\r\n";
                if (found) s += t(5) + "<Edge From=\"found.OnAcquire\" To=\"SetCanceled\" />\r\n";
                for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetCanceled\" />\r\n";
                for (const std::string& how : ways) {
                    s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"SetCanceled\" />\r\n";
                }
                s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetCanceled\" />\r\n";
                s += t(4) + "</State>\r\n";
                s += t(4) + "<" + clue_objective(i) + " Name=\"objectiveVisualClue" + n + "\"" + rfo + ">\r\n";
                s += t(5) + "<Edge From=\"askState" + n + ".State\" To=\"Progress\" />\r\n";
                s += t(4) + "</" + clue_objective(i) + ">\r\n";
                // Still to be asked: true from the accept until asked, found or over. The
                // three triggers below are live on it (Shown and Hidden are not Active).
                s += t(4) + "<State Name=\"clueLive" + n + "\" TypeT=\"bool\">\r\n";
                s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
                s += t(5) + "<Edge From=\"asked" + n + ".OnAcquire\" To=\"SetFalse\" />\r\n";
                if (found) s += t(5) + "<Edge From=\"found.OnAcquire\" To=\"SetFalse\" />\r\n";
                for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetFalse\" />\r\n";
                for (const std::string& how : ways) {
                    s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"SetFalse\" />\r\n";
                }
                s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
                s += t(4) + "</State>\r\n";
                token_trigger("asked" + n, clue_class(quest, i), "clueLive" + n + ".State");
                token_trigger("clueShown" + n, clue_shown_class(quest, i), "clueLive" + n + ".State");
                token_trigger("clueHidden" + n, clue_hidden_class(quest, i), "clueLive" + n + ".State");
            }
            // The place to search (Quest::has_search; emit.hpp search_class): its objective
            // Active on the token the Lua makes as the first holder is asked, with the
            // marker on the thing the Lua lays at the animal's first point then; Done on the
            // find. Left None when the animal is found with nobody asked, Canceled with the
            // quest's failing (a seek found and told cannot fail, so no cancel on the
            // complete ports: the find has closed it).
            if (search) {
                s += t(4) + "<State Name=\"searchState\"" + rfo + " TypeT=\"ProgressFailable\">\r\n";
                s += t(5) + "<Edge From=\"searched.OnAcquire\" To=\"SetActive\" />\r\n";
                s += t(5) + "<Edge From=\"found.OnAcquire\" To=\"SetDone\" />\r\n";
                s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetCanceled\" />\r\n";
                s += t(4) + "</State>\r\n";
                s += t(4) + "<" + std::string(kSearchObjective) + " Name=\"objectiveVisualSearch\"" + rfo + ">\r\n";
                s += t(5) + "<Edge From=\"searchState.State\" To=\"Progress\" />\r\n";
                s += t(4) + "</" + std::string(kSearchObjective) + ">\r\n";
                // Live until the find, on the fetch's own gate: a second token (none is
                // made; the Lua makes one for the first holder only) would re-start nothing
                // either way, since the Lua's `searching` keeps it to one.
                s += t(4) + "<State Name=\"searchLive\" TypeT=\"bool\">\r\n";
                s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
                s += t(5) + "<Edge From=\"searched.OnAcquire\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"found.OnAcquire\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
                s += t(4) + "</State>\r\n";
                token_trigger("searched", search_class(quest), "searchLive.State");
            }
        }
    } else if (ambush) {
        // Nothing to seed: the directions are made in Henry's pocket by the Lua when the
        // menu's first stage is played. What the graph watches is the token (the pray's
        // shape): the Lua makes one of this quest's class in his pocket when he is at the
        // place in the hour with the directions on him, the ItemDescriptorTrigger fires
        // OnAcquire, and the brawl module below sets the three on him. Live until the first,
        // so a second night at the place is not a second fight.
        if (ambushed) {
            s += t(4) + "<State Name=\"watching\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"ambushed.OnAcquire\" To=\"SetFalse\" />\r\n";
            for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<ObjectProperties Name=\"playerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
            s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
            s += t(4) + "</ObjectProperties>\r\n";
            s += t(4) + "<Function Name=\"tokenClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(token_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"ambushed\">\r\n";
            s += t(5) + "<Edge From=\"tokenClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"watching.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            if (quest.has_brawl()) s += emit_brawl(quest, ambushed);
        }
    } else if (mind) {
        // Nothing to seed and nothing to watch here: the visits are the target's own menu,
        // whose ports are wired to the objective above and whose rows the Lua gates by game
        // time through dialogue globals.
    } else if (ask) {
        // Nothing to seed and nothing to watch but the menu: the truth is given up through
        // it, and its handover port is wired to the objective above. No unconscious trigger
        // -- knocking the one asked down is not a way of asking -- so the menu stays open
        // until the truth is told or the one asked is dead (the Lua watches IsDead).
    } else if (find) {
        // Nothing to seed: the thing is the shipped tables' and is wherever Henry finds
        // it, and the Lua takes the count of it at the hand-in. What the graph watches is
        // his pocket: an ItemDescriptorTrigger on the player's inventory for `count` of the
        // class (the shipped utils/item/itemclasstrigger_playerinventory, unwrapped), live
        // from the moment the errand is taken up until the count is reached (`gathering`,
        // the pray's `watching` shape; the shipped sber_raku gates its own on a hidden
        // Progress state the same way). Its Tracker is the "2/5" on the objective above;
        // OnTargetAmountAcquire is the mid-moment, which completes that objective. Off from
        // then on, so the hand-in's TakeFresh does not count the things down on the HUD
        // ("1/5" seen at the hand-in, notes.md 7 Oct 2026) and a stale or dropped flower
        // does not reopen a ticked objective; the app's hand-in still wants the fresh
        // count (CountFresh), so a stale lot is turned back in words at the door.
        if (gathered) {
            s += t(4) + "<State Name=\"gathering\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"gathered.OnTargetAmountAcquire\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<ObjectProperties Name=\"playerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
            s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
            s += t(4) + "</ObjectProperties>\r\n";
            s += t(4) + "<Function Name=\"gatherClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(quest.item_class) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"" + std::to_string(quest.count) + "\" />\r\n";
            // Fresh ones only, where the giver wants them so: the descriptor's own
            // MinimumHealth (the Cumans-at-Trosky playeritemtrigger and the wedding's
            // descriptor_jidla_pro_chude wire it), on the engine's 0..1 item health. The
            // Lua's hand-in counts and takes by the same figure (CountFresh / TakeFresh).
            if (quest.min_health > 0) {
                s += t(5) + "<Constant Name=\"MinimumHealth\" Value=\"" + health_text(quest.min_health) + "\" />\r\n";
            }
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"gathered\">\r\n";
            s += t(5) + "<Edge From=\"gatherClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"gathering.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
        }
    } else if (quest.is_deliver()) {
        // A letter is not in anybody's pocket until the writer hands it over, which the Lua
        // does at accept (GiveLetter); so no default item. What the graph watches instead
        // is the page: UseBookTrigger fires OnOpened when the player reads a Document of
        // this class, the way dopis_od_rynese.xml watches Rynesh's letter, and the
        // objective's Opened state above is what it drives. Only while Active, so a letter
        // read after it is delivered (the receiver's, pickpocketed back) says nothing.
        if (opened) {
            s += t(4) + "<UseBookTrigger Name=\"opened\">\r\n";
            s += t(5) + "<Constant Name=\"Book\" Value=\"" + xml_escape(quest.item_class) + "\" />\r\n";
            s += t(5) + "<Edge From=\"" + active_bool + "\" To=\"IsActive\" />\r\n";
            s += t(4) + "</UseBookTrigger>\r\n";
        }
    } else if (quest.has_chest()) {
        // The thing lies in a chest the Lua spawns at chest_pos when Henry first comes near
        // (WatchChest; behaviors.md §6.3), locked and keyed to the quest's own key class, so
        // nothing is seeded on the holder: his pocket is empty and the chest is the errand.
        // Its leaving the chest is the taken trigger below.
    } else if (quest.takes_letter_of()) {
        // The thing is the Document an earlier quest of ours put in the holder's hands (the
        // dictated letter he was given and kept): nothing is seeded, and the Lua names the
        // class from that quest's store at the handover (QuestFlags, letterOf).
    } else {
        // The thing to be fetched, in the holder's pockets from the start rather than
        // from the moment of asking, since the bio says they have had it since Candlemas.
        // Default items are how the shipped quests seed an inventory (355 uses); Purpose
        // Inventory rather than an equip slot because a work axe is carried, not worn.
        // The IsActive bool is a constant-true State because the node wants a bool port
        // and there is no literal.
        s += t(4) + "<State Name=\"always\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Constant Name=\"DefaultValue\" Value=\"true\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<AddSoulDefaultItem Name=\"holderItem\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(quest.item_class) + "\" />\r\n";
        s += t(5) + "<Constant Name=\"Purpose\" Value=\"Inventory\" />\r\n";
        s += t(5) + "<Constant Name=\"Mode\" Value=\"Create\" />\r\n";
        s += t(5) + "<Asset Name=\"Souls\" Alias=\"target\" />\r\n";
        s += t(5) + "<Edge From=\"always.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</AddSoulDefaultItem>\r\n";
    }
    {
        // What the graph sees of the helper is the token the Lua makes on the app's `named`
        // directive -- the giver has named the one who can let Henry in -- an
        // ItemDescriptorTrigger of the pray's shape, live from accept until it fires, so a
        // second naming does not reopen the objective. A chest's taken token is another of
        // the same shape, on its own class: the thing has left the chest for Henry's pocket.
        if (named || quest.has_chest() || written || caught) {
            s += t(4) + "<ObjectProperties Name=\"playerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
            s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
            s += t(4) + "</ObjectProperties>\r\n";
        }
        if (caught) {
            // The exposure's token (WatchExpose: Henry at the holder's bedside with the witness
            // in it, in the night window), live from the accept until it fires or the thing is
            // handed over some other way, so a second night does not write the line twice.
            s += t(4) + "<State Name=\"catching\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"caught.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"holder.handover\" To=\"SetFalse\" />\r\n";
            if (quest.has_bedside()) s += t(5) + "<Edge From=\"bedsideTalk.handover\" To=\"SetFalse\" />\r\n";
            for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<Function Name=\"caughtClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(token_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"caught\">\r\n";
            s += t(5) + "<Edge From=\"caughtClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"catching.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            if (quest.has_bedside()) {
                s += t(4) + "<Function Name=\"bedsideParams\" MethodName=\"wh::dialogmodule::CreateDialogParams\" "
                            "DeclaringType=\"wh::dialogmodule\">\r\n";
                s += t(5) + "<Asset Name=\"Participants\" Alias=\"target\" />\r\n";
                s += t(5) + "<Constant Name=\"RotateParticipants\" Value=\"true\" />\r\n";
                s += t(4) + "</Function>\r\n";
                s += t(4) + "<" + bedside_node(quest.id) + " Name=\"bedsideTalk\">\r\n";
                s += t(5) + "<Edge From=\"caught.OnAcquire\" To=\"EnqueueDialogue\" />\r\n";
                s += t(5) + "<Edge From=\"bedsideParams.DialogParams\" To=\"DialogParams\" />\r\n";
                s += t(4) + "</" + bedside_node(quest.id) + ">\r\n";
            }
        }
        if (quest.has_follow()) {
            // The holder turning on Henry in the street (npcdb.hpp has_follow; emit.hpp
            // kFollow*). The sighting is the Lua's (WatchFollow: the hour, the street, the
            // holder's facing, the distance, the line of sight), and its verdict comes as
            // the followed token (follow_class), the way the catching comes: `followed`
            // fires, the night is `alerted` -- the scheduler tag on, his sleep links swapped
            // to his own bed (alert_tag; the override's split of them in
            // build_scheduler.py), the journal's line -- until the rest Timer runs out
            // in the morning (WorldTime, the calendar's hours, past his waking), when the
            // tag drops and `watching` is up again for another night. The catching or the
            // handover ends both for good. The Timer's TimeType matters: the shipped graphs
            // pair every hour and day duration with WorldTime and GameTime only with seconds
            // and minutes (GameTime is play time, which sleep, wait and the clock's winding
            // do not advance), and this one was GameTime until 26 Oct 2026, so the tag stayed
            // on for the rest of the session and he walked past her door the next night too
            // (notes.md). The graph's own perception was tried first (a PerceptionTrigger on the
            // holder handing each cone to the Lua through ExecuteConsoleString, the shape of
            // the shipped utils/debug/DelayedConsoleExecution): the trigger fires, but the
            // console node does nothing in the release build (probes of 24 Oct 2026).
            s += t(4) + "<State Name=\"watching\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"followed.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"followRest.OnFinished\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"caught.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"holder.handover\" To=\"SetFalse\" />\r\n";
            if (quest.has_bedside()) s += t(5) + "<Edge From=\"bedsideTalk.handover\" To=\"SetFalse\" />\r\n";
            for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<Function Name=\"followClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(follow_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"followed\">\r\n";
            s += t(5) + "<Edge From=\"followClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"watching.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            // And he turns on Henry with it (emit.hpp emit_followed_dialogue; chat 16 Nov
            // 2026): the same token enqueues the leg's forced dialogue, the shipped shape
            // (Quests/Testing/tv/dialog_basics/chat.xml's bohutafforced, and 856 files of
            // the game's own): CreateDialogParams with the holder as the participant beside
            // the player and the two turned to each other, its DialogParams and the trigger
            // into the ForcedDialog's node. The engine stops him, takes the dialogue's
            // camera and plays the row; nothing of it is asked for from the Lua.
            s += t(4) + "<Function Name=\"followedParams\" MethodName=\"wh::dialogmodule::CreateDialogParams\" "
                        "DeclaringType=\"wh::dialogmodule\">\r\n";
            s += t(5) + "<Asset Name=\"Participants\" Alias=\"target\" />\r\n";
            s += t(5) + "<Constant Name=\"RotateParticipants\" Value=\"true\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<" + followed_node(quest.id) + " Name=\"followedTalk\">\r\n";
            s += t(5) + "<Edge From=\"followed.OnAcquire\" To=\"EnqueueDialogue\" />\r\n";
            s += t(5) + "<Edge From=\"followedParams.DialogParams\" To=\"DialogParams\" />\r\n";
            s += t(4) + "</" + followed_node(quest.id) + ">\r\n";
            s += t(4) + "<State Name=\"alerted\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"followed.OnAcquire\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"followRest.OnFinished\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"caught.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"holder.handover\" To=\"SetFalse\" />\r\n";
            if (quest.has_bedside()) s += t(5) + "<Edge From=\"bedsideTalk.handover\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<Timer Name=\"followRest\">\r\n";
            s += t(5) + "<Constant Name=\"Duration\" Value=\"" + std::to_string(kFollowRestHours) + "h\" />\r\n";
            s += t(5) + "<Constant Name=\"TimeType\" Value=\"WorldTime\" />\r\n";
            s += t(5) + "<Edge From=\"followed.OnAcquire\" To=\"SetRunning\" />\r\n";
            s += t(4) + "</Timer>\r\n";
            s += t(4) + "<SchedulerLinkActivation Name=\"alertLink\">\r\n";
            s += t(5) + "<Constant Name=\"LinkTag\" Value=\"" + xml_escape(alert_tag(modid, quest.id)) + "\" />\r\n";
            s += t(5) + "<Edge From=\"alerted.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</SchedulerLinkActivation>\r\n";
            // The street night's marker (emit.hpp mark_shown_class; bugs.txt 28 Oct 2026):
            // the Lua's WatchMarker makes the shown token as his homecoming hour comes and
            // the hidden one as his night's window closes or the night is `followed`, and
            // each moves the objective to its marker-only state. Live from the accept until
            // the night is caught or given up (the catching, the handover, the denouncing,
            // his death), after which the objective's own states carry the marker.
            s += t(4) + "<State Name=\"marking\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"caught.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"holder.handover\" To=\"SetFalse\" />\r\n";
            if (quest.has_bedside()) {
                s += t(5) + "<Edge From=\"bedsideTalk.handover\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"holder.denounced\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"bedsideTalk.denounced\" To=\"SetFalse\" />\r\n";
            }
            if (!quest.log_target_dead.empty()) s += t(5) + "<Edge From=\"targetDeath.OnDeath\" To=\"SetFalse\" />\r\n";
            for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<Function Name=\"markShownClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(mark_shown_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"markShown\">\r\n";
            s += t(5) + "<Edge From=\"markShownClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"marking.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            s += t(4) + "<Function Name=\"markHiddenClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(mark_hidden_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"markHidden\">\r\n";
            s += t(5) + "<Edge From=\"markHiddenClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"marking.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            // The street night's look hint (emit.hpp look_on_class; chat 15 Nov 2026): the
            // hail's pair (hailLookHold, hailLookCam above) on the holder, for as long as
            // Henry is following him. The Lua's WatchLook makes the on token when the man on
            // his walk is first before Henry's eyes and the off one when the following is
            // over, the marker's two-token shape under the marker's own gate; his turning
            // on Henry, the catching and the handover take it down here as well, in the
            // same breath and not a tick later. No timer and no OnEnter edge, unlike the
            // hail's: the prompt stays while he is followed, and the hold keeps the view on
            // a man who is walking.
            s += t(4) + "<Function Name=\"lookOnClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(look_on_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"lookOn\">\r\n";
            s += t(5) + "<Edge From=\"lookOnClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"marking.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            s += t(4) + "<Function Name=\"lookOffClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(look_off_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"lookOff\">\r\n";
            s += t(5) + "<Edge From=\"lookOffClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"marking.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            s += t(4) + "<State Name=\"followLook\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"lookOn.OnAcquire\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"lookOff.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"followed.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"caught.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"holder.handover\" To=\"SetFalse\" />\r\n";
            if (quest.has_bedside()) {
                s += t(5) + "<Edge From=\"bedsideTalk.handover\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"holder.denounced\" To=\"SetFalse\" />\r\n";
                s += t(5) + "<Edge From=\"bedsideTalk.denounced\" To=\"SetFalse\" />\r\n";
            }
            if (!quest.log_target_dead.empty()) s += t(5) + "<Edge From=\"targetDeath.OnDeath\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<InfiniteHoldInteractionTrigger Name=\"followLookHold\">\r\n";
            s += t(5) + "<Constant Name=\"StartActionPrompt\" Value=\"" +
                 xml_escape(quest_key(modid, quest.id, "look_holder")) + "\" />\r\n";
            s += t(5) + "<Edge From=\"followLook.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</InfiniteHoldInteractionTrigger>\r\n";
            s += t(4) + "<FocusCamera Name=\"followLookCam\">\r\n";
            s += t(5) + "<Asset Name=\"Target\" Alias=\"target\" />\r\n";
            s += t(5) + "<Constant Name=\"HorizontalLimits\" Value=\"0.5,0.5\" />\r\n";
            s += t(5) + "<Constant Name=\"VerticalLimits\" Value=\"0.5,0.5\" />\r\n";
            s += t(5) + "<Edge From=\"followLookHold.IsPressed\" To=\"IsActive\" />\r\n";
            s += t(4) + "</FocusCamera>\r\n";
            out.elements += t(4) + "<ActionPromptElement>\r\n";
            out.elements += t(5) + "<Text StringName=\"" + xml_escape(quest_key(modid, quest.id, "look_holder")) +
                            "\" Text=\"" + xml_escape(follow_look_text(quest)) + "\" />\r\n";
            out.elements += t(4) + "</ActionPromptElement>\r\n";
        }
        if (written) {
            // Live from the accept until the token arrives, so a second writing (none is
            // possible, but a save from mid-dictation is) does not reopen the line.
            s += t(4) + "<State Name=\"writing\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"written.OnAcquire\" To=\"SetFalse\" />\r\n";
            for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<Function Name=\"writtenClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(token_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"written\">\r\n";
            s += t(5) + "<Edge From=\"writtenClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"writing.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
        }
        if (quest.has_chest()) {
            s += t(4) + "<State Name=\"taking\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"taken.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"holder.handover\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<Function Name=\"takenClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(taken_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"taken\">\r\n";
            s += t(5) + "<Edge From=\"takenClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"taking.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            // The paper read (Quest::has_paper_read; bugs.txt 18 Nov 2026): the graph is the
            // one party that hears the player read a Document -- UseBookTrigger, as a
            // deliver's letter is watched, on the paper's class, live from the accept until
            // it has fired once -- and its word to the Lua is an item: CreateItems (the
            // shipped haste_maliruv_lek.xml's shape, with a constant class) puts one of the
            // read class in Henry's pocket as he closes the page, and the watch, which
            // counts his pocket each tick, finds it there, takes it away and says his line
            // (WatchChest, SelfTalk). OnClosed rather than OnOpened: the words come as he
            // puts the sheet away, having read it.
            if (quest.has_paper_read()) {
                s += t(4) + "<State Name=\"unread\" TypeT=\"bool\">\r\n";
                s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
                s += t(5) + "<Edge From=\"paperRead.OnClosed\" To=\"SetFalse\" />\r\n";
                s += t(4) + "</State>\r\n";
                s += t(4) + "<UseBookTrigger Name=\"paperRead\">\r\n";
                s += t(5) + "<Constant Name=\"Book\" Value=\"" + xml_escape(paper_class(quest)) + "\" />\r\n";
                s += t(5) + "<Edge From=\"unread.State\" To=\"IsActive\" />\r\n";
                s += t(4) + "</UseBookTrigger>\r\n";
                s += t(4) + "<EventMemberFunction Name=\"readToken\" MethodName=\"CreateItems\" "
                            "DeclaringType=\"wh::entitymodule::Inventory\">\r\n";
                s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(read_class(quest)) + "\" />\r\n";
                s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
                s += t(5) + "<Edge From=\"paperRead.OnClosed\" To=\"Exec\" />\r\n";
                s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
                s += t(4) + "</EventMemberFunction>\r\n";
            }
        }
        // The giver's hail in his own mouth (notes.md 14 Oct 2026): the watch says when
        // (WatchHail) by a token of the hail's class, the pray's channel, and the trigger on
        // it -- live while the quest is unasked, the hail's whole season -- requests the
        // one-line monologue q_<id>_hail.xml on him, the game's bark with our words: the
        // bubble over his head, the shape ambient-design/plan.md section 1.1 proved.
        // OverrideContextSuppress, since a routine's gossip context suppresses barks
        // otherwise; CanBeDelayed, so a soul mid-sentence finishes first. No ForceSubtitles:
        // it is the trees' `subtitlesDown`, which moves the words from the bubble to the
        // bottom of the screen, and until 15 Nov 2026 the hail asked for it (bark probe on
        // wl1, Benesh at 4 m: with it the engine's subtitle low in the middle, without it
        // HUD bubble1 up over his head for the line's whole ReferenceLength, no clip needed).
        if (!quest.hail.empty()) {
            // The dialogue is a node of the graph, as the shipped shouts have it (the
            // DialogWrapper of mlynaruvUcen's pacholek_krici_u_mlyna lists the Dialog's
            // definition and stands an instance of it beside the RequestMonologue); listed
            // and not stood, its alias is nobody's and the request plays nothing.
            s += t(4) + "<" + hail_node(quest.id) + " Name=\"hailTalk\" />\r\n";
            s += t(4) + "<ObjectProperties Name=\"playerSoulHail\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
            s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
            s += t(4) + "</ObjectProperties>\r\n";
            s += t(4) + "<Function Name=\"hailClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(hail_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"hailed\">\r\n";
            s += t(5) + "<Edge From=\"hailClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoulHail.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"questState.None\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            s += t(4) + "<Function Name=\"hailBark\" MethodName=\"wh::xgenaimodule::RequestMonologue\" "
                        "DeclaringType=\"wh::xgenaimodule\">\r\n";
            s += t(5) + "<Asset Name=\"Souls\" Alias=\"giver\" />\r\n";
            s += t(5) + "<Constant Name=\"DecisionAlias\" Value=\"" + xml_escape(hail_alias(modid, quest.id)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"CanBeDelayed\" Value=\"true\" />\r\n";
            s += t(5) + "<Constant Name=\"OverrideContextSuppress\" Value=\"true\" />\r\n";
            s += t(5) + "<Edge From=\"hailed.OnAcquire\" To=\"Exec\" />\r\n";
            s += t(4) + "</Function>\r\n";
            // Who is calling: the game's "hold to look" hint on the giver for a few seconds
            // from the shout, the pair the shipped scenes use (viktorka's focus_camera_a_bark,
            // the night battle's mrtvy_krystof; proven from a mod graph on a soul, behaviors.md
            // section 10.4, run 23). The hold trigger puts its StartActionPrompt at the lower
            // right while its state is on -- "Look at <giver>", Left Alt or LB -- and its
            // IsPressed runs a FocusCamera on him, which steers Henry's own view and leaves
            // it there. The limits are the game's module's (0.5,0.5: him in the middle of
            // the screen; the node's default stops well short). Off again when the timer
            // runs out, when the camera has him (OnEnter, the shipped "has looked") and when
            // the errand is taken.
            s += t(4) + "<State Name=\"hailLook\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"hailed.OnAcquire\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"hailLookOver.OnFinished\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"hailLookCam.OnEnter\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<Timer Name=\"hailLookOver\">\r\n";
            s += t(5) + "<Constant Name=\"Duration\" Value=\"" + std::to_string(kHailLookSeconds) + "s\" />\r\n";
            s += t(5) + "<Constant Name=\"TimeType\" Value=\"GameTime\" />\r\n";
            s += t(5) + "<Edge From=\"hailed.OnAcquire\" To=\"SetRunning\" />\r\n";
            s += t(4) + "</Timer>\r\n";
            s += t(4) + "<InfiniteHoldInteractionTrigger Name=\"hailLookHold\">\r\n";
            s += t(5) + "<Constant Name=\"StartActionPrompt\" Value=\"" + xml_escape(quest_key(modid, quest.id, "look")) +
                 "\" />\r\n";
            s += t(5) + "<Edge From=\"hailLook.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</InfiniteHoldInteractionTrigger>\r\n";
            s += t(4) + "<FocusCamera Name=\"hailLookCam\">\r\n";
            s += t(5) + "<Asset Name=\"Target\" Alias=\"giver\" />\r\n";
            s += t(5) + "<Constant Name=\"HorizontalLimits\" Value=\"0.5,0.5\" />\r\n";
            s += t(5) + "<Constant Name=\"VerticalLimits\" Value=\"0.5,0.5\" />\r\n";
            s += t(5) + "<Edge From=\"hailLookHold.IsPressed\" To=\"IsActive\" />\r\n";
            s += t(4) + "</FocusCamera>\r\n";
            // The prompt's words, declared as the shipped quests declare theirs (the
            // quest's <Elements>, after its <Text>).
            out.elements += t(4) + "<ActionPromptElement>\r\n";
            out.elements += t(5) + "<Text StringName=\"" + xml_escape(quest_key(modid, quest.id, "look")) + "\" Text=\"" +
                            xml_escape(hail_look_text(quest)) + "\" />\r\n";
            out.elements += t(4) + "</ActionPromptElement>\r\n";
        }
        // Native KCD2 "Look at <clue>" hold triggers for inspect clues and cellar chalk marks:
        // uses <InfiniteHoldInteractionTrigger> + <ActionPromptElement> toggled by Lua tokens
        // (look1On/look2On/lookOff), so the bottom-right LB / LAlt prompt renders natively
        // without fighting C_UIActionHintManager.
        if (quest.has_inspect() && !quest.has_follow()) {
            s += t(4) + "<State Name=\"clueLooking\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"inspected.OnAcquire\" To=\"SetFalse\" />\r\n";
            for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<ObjectProperties Name=\"playerSoulClueLook\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
            s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
            s += t(4) + "</ObjectProperties>\r\n";
            s += t(4) + "<Function Name=\"clueLook1OnClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(look_on_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"clueLook1On\">\r\n";
            s += t(5) + "<Edge From=\"clueLook1OnClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoulClueLook.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"clueLooking.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            s += t(4) + "<Function Name=\"clueLook2OnClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(mark_shown_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"clueLook2On\">\r\n";
            s += t(5) + "<Edge From=\"clueLook2OnClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoulClueLook.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"clueLooking.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            s += t(4) + "<Function Name=\"clueLookOffClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(look_off_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"clueLookOff\">\r\n";
            s += t(5) + "<Edge From=\"clueLookOffClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoulClueLook.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"clueLooking.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            s += t(4) + "<State Name=\"clueLook1\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"clueLook1On.OnAcquire\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"clueLook2On.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"clueLookOff.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"inspected.OnAcquire\" To=\"SetFalse\" />\r\n";
            for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<InfiniteHoldInteractionTrigger Name=\"clueLook1Hold\">\r\n";
            s += t(5) + "<Constant Name=\"StartActionPrompt\" Value=\"ui_mn_look_ribbon\" />\r\n";
            s += t(5) + "<Edge From=\"clueLook1.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</InfiniteHoldInteractionTrigger>\r\n";
            s += t(4) + "<State Name=\"clueLook2\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"clueLook2On.OnAcquire\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"clueLook1On.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"clueLookOff.OnAcquire\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"inspected.OnAcquire\" To=\"SetFalse\" />\r\n";
            for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<InfiniteHoldInteractionTrigger Name=\"clueLook2Hold\">\r\n";
            s += t(5) + "<Constant Name=\"StartActionPrompt\" Value=\"ui_mn_look_ladder\" />\r\n";
            s += t(5) + "<Edge From=\"clueLook2.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</InfiniteHoldInteractionTrigger>\r\n";
            out.elements += t(4) + "<ActionPromptElement>\r\n";
            out.elements += t(5) + "<Text StringName=\"ui_mn_look_ribbon\" Text=\"Look at torn red cloth\" />\r\n";
            out.elements += t(4) + "</ActionPromptElement>\r\n";
            out.elements += t(4) + "<ActionPromptElement>\r\n";
            out.elements += t(5) + "<Text StringName=\"ui_mn_look_ladder\" Text=\"Look at ladder marks\" />\r\n";
            out.elements += t(4) + "</ActionPromptElement>\r\n";
        }
        if (quest.has_stakeout() && !quest.has_follow()) {
            s += t(4) + "<State Name=\"chalkLooking\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<ObjectProperties Name=\"playerSoulChalkLook\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
            s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
            s += t(4) + "</ObjectProperties>\r\n";
            s += t(4) + "<Function Name=\"chalkLookOnClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(look_on_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"chalkLookOn\">\r\n";
            s += t(5) + "<Edge From=\"chalkLookOnClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoulChalkLook.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"chalkLooking.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            s += t(4) + "<Function Name=\"chalkLookOffClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(look_off_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"chalkLookOff\">\r\n";
            s += t(5) + "<Edge From=\"chalkLookOffClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoulChalkLook.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"chalkLooking.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            s += t(4) + "<State Name=\"chalkLook\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"chalkLookOn.OnAcquire\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"chalkLookOff.OnAcquire\" To=\"SetFalse\" />\r\n";
            for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<InfiniteHoldInteractionTrigger Name=\"chalkLookHold\">\r\n";
            s += t(5) + "<Constant Name=\"StartActionPrompt\" Value=\"ui_mn_look_chalk\" />\r\n";
            s += t(5) + "<Edge From=\"chalkLook.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</InfiniteHoldInteractionTrigger>\r\n";
            out.elements += t(4) + "<ActionPromptElement>\r\n";
            out.elements += t(5) + "<Text StringName=\"ui_mn_look_chalk\" Text=\"Look at chalk marks\" />\r\n";
            out.elements += t(4) + "</ActionPromptElement>\r\n";
        }
        // Henry's own lines as barks of the game's (emit.hpp, SelfLine): for each, the
        // hail's three nodes with the player in the giver's place -- the dialogue stood as
        // a node so its alias is somebody's, the trigger on the line's token, and the
        // RequestMonologue on `player` it fires, which is how the shipped quests have him
        // remark on a thing (zakopanyZitrek's jidnra_barkuje_o_smrti_mikuse_v_openworldu).
        // The engine writes a player's bark as the plain subtitle over the health bar.
        // The gate is always on (the run's questState is None, or it is not): a trigger
        // with no IsActive edge never fired from a mod's graph (bark probe, 15 Nov 2026),
        // and when a line is due is the Lua's to say, whatever state the save has the
        // errand in.
        const std::vector<SelfLine> asides = self_lines(quest);
        const bool street = has_street_line(quest);
        if (!asides.empty() || street) {
            s += t(4) + "<ObjectProperties Name=\"playerSoulSelf\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
            s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
            s += t(4) + "</ObjectProperties>\r\n";
            s += t(4) + "<Function Name=\"selfNotNone\" MethodName=\"math::boolean::Not\" DeclaringType=\"math::boolean\">\r\n";
            s += t(5) + "<Edge From=\"questState.None\" To=\"Value\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<Function Name=\"selfAlways\" MethodName=\"math::boolean::Or\" DeclaringType=\"math::boolean\">\r\n";
            s += t(5) + "<Edge From=\"questState.None\" To=\"A\" />\r\n";
            s += t(5) + "<Edge From=\"selfNotNone.bool\" To=\"B\" />\r\n";
            s += t(4) + "</Function>\r\n";
        }
        for (const SelfLine& line : asides) {
            const std::string n = std::to_string(line.slot);
            s += t(4) + "<" + self_node(quest.id, line) + " Name=\"selfTalk" + n + "\" />\r\n";
            s += t(4) + "<Function Name=\"selfClass" + n + "\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(self_class(quest, line.slot)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"selfSaid" + n + "\">\r\n";
            s += t(5) + "<Edge From=\"selfClass" + n + ".ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoulSelf.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"selfAlways.bool\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            s += t(4) + "<Function Name=\"selfBark" + n + "\" MethodName=\"wh::xgenaimodule::RequestMonologue\" "
                        "DeclaringType=\"wh::xgenaimodule\">\r\n";
            s += t(5) + "<Asset Name=\"Souls\" Alias=\"player\" />\r\n";
            s += t(5) + "<Constant Name=\"DecisionAlias\" Value=\"" + xml_escape(self_alias(modid, quest.id, line)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"CanBeDelayed\" Value=\"true\" />\r\n";
            s += t(5) + "<Constant Name=\"OverrideContextSuppress\" Value=\"true\" />\r\n";
            s += t(5) + "<Edge From=\"selfSaid" + n + ".OnAcquire\" To=\"Exec\" />\r\n";
            s += t(4) + "</Function>\r\n";
        }
        // A holder's `followed` row said in the street, in his own mouth (emit.hpp,
        // has_street_line): the hail's three nodes again with the holder in the giver's
        // place and Henry's lines' gate, since the Lua says when (FollowSaid: the night
        // his forced dialogue never opened) and the errand is under way by then. The
        // words are the bubble over his head, as a hail's are.
        if (street) {
            s += t(4) + "<" + street_node(quest.id) + " Name=\"streetTalk\" />\r\n";
            s += t(4) + "<Function Name=\"streetClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(street_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"streetSaid\">\r\n";
            s += t(5) + "<Edge From=\"streetClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoulSelf.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"selfAlways.bool\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
            s += t(4) + "<Function Name=\"streetBark\" MethodName=\"wh::xgenaimodule::RequestMonologue\" "
                        "DeclaringType=\"wh::xgenaimodule\">\r\n";
            s += t(5) + "<Asset Name=\"Souls\" Alias=\"target\" />\r\n";
            s += t(5) + "<Constant Name=\"DecisionAlias\" Value=\"" + xml_escape(street_alias(modid, quest.id)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"CanBeDelayed\" Value=\"true\" />\r\n";
            s += t(5) + "<Constant Name=\"OverrideContextSuppress\" Value=\"true\" />\r\n";
            s += t(5) + "<Edge From=\"streetSaid.OnAcquire\" To=\"Exec\" />\r\n";
            s += t(4) + "</Function>\r\n";
        }
        if (named) {
            s += t(4) + "<State Name=\"naming\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
            s += t(5) + "<Edge From=\"named.OnAcquire\" To=\"SetFalse\" />\r\n";
            for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
            s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
            s += t(4) + "</State>\r\n";
            s += t(4) + "<Function Name=\"tokenClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                        "DeclaringType=\"wh::entitymodule\">\r\n";
            s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(token_class(quest)) + "\" />\r\n";
            s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
            s += t(4) + "</Function>\r\n";
            s += t(4) + "<ItemDescriptorTrigger Name=\"named\">\r\n";
            s += t(5) + "<Edge From=\"tokenClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
            s += t(5) + "<Edge From=\"playerSoul.Inventory\" To=\"Inventory\" />\r\n";
            s += t(5) + "<Edge From=\"naming.State\" To=\"IsActive\" />\r\n";
            s += t(4) + "</ItemDescriptorTrigger>\r\n";
        }
    }
    // Paid on the transition to Done, once. The money tier is the row the generator
    // priced the favour at in money_change.xml -- when it priced it at a tier at all:
    // the smallest row is fifty groschen, a townsman's sum, and a varlet's five or ten
    // has no row, so the tier is empty and the Lua pays the groschen at the hand-in
    // (QuestCommand "complete") instead. The experience and reputation are the
    // smallest steps the shipped micro quests hand out, since this is an afternoon's
    // errand and not a chapter.
    s += t(4) + "<AddReward Name=\"reward\">\r\n";
    for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"AddReward\" />\r\n";
    s += t(5) + "<Rewards>\r\n";
    if (!quest.reward_tier.empty()) {
        s += t(6) + "<MoneyReward Amount=\"" + xml_escape(quest.reward_tier) + "\" />\r\n";
    }
    // A "training" reward is the one spoken reward the game can make good on: a
    // SkillReward in the skill the words name, at the step the shipped sides pay a
    // lesson at (base-game-quests.md: SkillReward 1-micro to 4-normal).
    if (quest.reward_kind == "training") {
        s += t(6) + "<SkillReward Type=\"" + skill_taught(quest.reward_text) +
             "\" ExperienceChange=\"3-small\" />\r\n";
    }
    s += t(6) + "<StatReward Type=\"storyProgress\" ExperienceChange=\"2-minor\" />\r\n";
    s += t(6) + "<SoulReputationReward ReputationChange=\"quest_reward_2_minor\" "
                "Target=\"giver\" />\r\n";
    s += t(5) + "</Rewards>\r\n";
    s += t(4) + "</AddReward>\r\n";
    s += t(4) + "<SaveGame Name=\"save\">\r\n";
    s += t(5) + "<Constant Name=\"Objective\" Value=\"fetch\" />\r\n";
    for (const std::string& port : on_done) s += t(5) + "<Edge From=\"" + port + "\" To=\"EnqueueSave\" />\r\n";
    s += t(4) + "</SaveGame>\r\n";
    // What the interrogation's dodges cost (notes.md 9 Oct 2026, In the Stocks): the
    // question talked or frightened round, the receiver thinks the less of Henry and so does
    // the town (evaded); the check lost, the receiver has him for a thief's friend and says
    // the bailiff's men will hear of it -- the game has no node that makes Henry wanted on a
    // quest's say-so (nothing in the shipped Lua or the quest XML raises a crime on the
    // player), so the nearest thing is the soldiers' regard, which is what the guard's
    // manner towards him is made of, taken down a step with the townsfolk's (caught). The
    // steps are the shipped quest_decrease rows, aimed at the settlement's factions as the
    // shipped Kuttenberg quests aim them; a soul whose town has no such factions in the data
    // loses the receiver's regard alone. Paid once, on the complete port for that how. A tale
    // the receiver saw through (fibbed) costs his regard alone: he said so to Henry's face
    // and no further.
    if (quest.has_interrogation()) {
        const std::string town = quest.giver_soul.compare(0, 5, "kkut_") == 0 ? "kutnohorsko_settlements_kutnaHora" : "";
        for (const std::string& how : ways) {
            if (how != "evaded" && how != "caught" && how != "fibbed") continue;
            const bool caught = how == "caught";
            s += t(4) + "<AddReward Name=\"cost_" + how + "\">\r\n";
            s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"AddReward\" />\r\n";
            s += t(5) + "<Rewards>\r\n";
            s += t(6) + "<SoulReputationReward ReputationChange=\"" + (caught ? "quest_decrease_4_normal" : "quest_decrease_2_minor") +
                 "\" Target=\"target\" />\r\n";
            if (!town.empty() && how != "fibbed") {
                s += t(6) + "<FactionReputationReward ReputationChange=\"" + (caught ? "quest_decrease_3_small" : "quest_decrease_2_minor") +
                     "\" Target=\"" + town + "_commonFolk\" />\r\n";
                if (caught) {
                    s += t(6) + "<FactionReputationReward ReputationChange=\"quest_decrease_4_normal\" Target=\"" + town +
                         "_soldiers\" />\r\n";
                }
            }
            s += t(5) + "</Rewards>\r\n";
            s += t(4) + "</AddReward>\r\n";
        }
    }
    // The holder's side of the errand is the game's own menu, not a conversation: a
    // dialogue that is offered while the quest is Active and the thing has not yet
    // changed hands, and stops being offered the moment it has. The handover port is
    // fired by whichever of its branches wins the thing, and the Lua on that branch's
    // exit moves it; the state here is what closes the menu afterwards.
    if (holder) {
        s += t(4) + "<State Name=\"handed\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"holder.handover\" To=\"SetTrue\" />\r\n";
        if (bedside) s += t(5) + "<Edge From=\"bedsideTalk.handover\" To=\"SetTrue\" />\r\n";
        // The truth that settles the errand closes the receiver's menu as the handover would
        // (npcdb.hpp truth_settles); the turn and the giving up close the one asked's.
        if (settles) s += t(5) + "<Edge From=\"holder.truth\" To=\"SetTrue\" />\r\n";
        if (turn) s += t(5) + "<Edge From=\"holder.turned\" To=\"SetTrue\" />\r\n";
        if (quest.has_holder_abandon()) s += t(5) + "<Edge From=\"holder.abandoned\" To=\"SetTrue\" />\r\n";
        // The thing out of the chest closes the holder's menu as his giving it would.
        if (quest.has_chest()) s += t(5) + "<Edge From=\"taken.OnAcquire\" To=\"SetTrue\" />\r\n";
        // A beat's menu also closes when the man goes down: there is nothing left to talk
        // him out of.
        if (beaten) s += t(5) + "<Edge From=\"beaten.OnUnconscious\" To=\"SetTrue\" />\r\n";
        if (alt_opt) s += t(5) + "<Edge From=\"altTalk.paid\" To=\"SetTrue\" />\r\n";
        s += t(4) + "</State>\r\n";
        // A receiver with a word for a broken seal is told whether the page was opened:
        // the trigger's OnOpened held in a bool, read by his dialogue's entry conditions
        // (notes.md, 9 Oct 2026 -- Holy Jest's monk, remarking on it and no more).
        const bool seal_word = opened && !quest.receiver_hand_opened.empty();
        if (seal_word) {
            s += t(4) + "<State Name=\"wasOpened\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"opened.OnOpened\" To=\"SetTrue\" />\r\n";
            s += t(4) + "</State>\r\n";
        }
        // Whether Henry stands bare of armour, for a holder whose first excuse is cut to
        // his look (npcdb.hpp has_look): I_Soul::CheckEquipment with the five slots the
        // game's players_appearance_scan.xml asks after as FreeSlots -- true when all five
        // are empty -- read by his dialogue's doors as Port('bare') at the Talk.
        if (quest.has_look()) {
            s += t(4) + "<MakeArray Name=\"armourSlots\" TypeT=\"wh::entitymodule::EquipmentSlotIds\">\r\n";
            s += t(5) + "<Constant Name=\"A\" Value=\"body_chainmail\" />\r\n";
            s += t(5) + "<Constant Name=\"B\" Value=\"body_plate\" />\r\n";
            s += t(5) + "<Constant Name=\"C\" Value=\"head_helmet\" />\r\n";
            s += t(5) + "<Constant Name=\"D\" Value=\"leg_armor\" />\r\n";
            s += t(5) + "<Constant Name=\"E\" Value=\"sleeves\" />\r\n";
            s += t(4) + "</MakeArray>\r\n";
            s += t(4) + "<MemberFunction Name=\"bareOfArmour\" MethodName=\"CheckEquipment\" "
                        "DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
            s += t(5) + "<Asset Name=\"Soul\" Alias=\"player\" />\r\n";
            s += t(5) + "<Edge From=\"armourSlots.Array\" To=\"FreeSlots\" />\r\n";
            s += t(4) + "</MemberFunction>\r\n";
        }
        s += t(4) + "<" + holder_node(quest.id) + " Name=\"holder\">\r\n";
        s += t(5) + "<Edge From=\"" + active_bool + "\" To=\"active\" />\r\n";
        s += t(5) + "<Edge From=\"handed.State\" To=\"handed\" />\r\n";
        if (seal_word) s += t(5) + "<Edge From=\"wasOpened.State\" To=\"opened\" />\r\n";
        if (quest.has_look()) s += t(5) + "<Edge From=\"bareOfArmour.bool\" To=\"bare\" />\r\n";
        s += t(4) + "</" + holder_node(quest.id) + ">\r\n";
    }
    // The one who can let Henry in (In the Stocks' Elsbeth): her optional objective opens
    // off the naming token and closes with the quest (the return's ProgressFailable shape;
    // IsOptional on the objective below), and her menu is offered while it is open. Two
    // bools hold what she has done -- the door bought (`letin`), the key got (`keyed`) --
    // so the rows are gone once taken and a save keeps them gone. The door is the giver's
    // welcome over the holder's household: everyone who sleeps under his roof, and her,
    // carry the game's "the player is expected" contexts from then on (notes.md 13 Oct
    // 2026: Henry let into the house by day, no trespass), for good -- she said she never
    // saw him, and nobody takes that back -- unless the errand fails.
    if (named) {
        // Her objective is done the first time Henry has spoken to her (the menu's `spoken`,
        // off every row that ends the talk), or with the quest; the menu itself stays
        // offered from the naming to the end on its own bool, so he can come back for the
        // key after the door (notes.md 14 Oct 2026: the objective had closed only with the
        // quest, and the menu rode the objective's state).
        s += t(4) + "<State Name=\"helperState\"" + rfo + " TypeT=\"ProgressFailable\">\r\n";
        s += t(5) + "<Edge From=\"named.OnAcquire\" To=\"SetActive\" />\r\n";
        s += t(5) + "<Edge From=\"helperTalk.spoken\" To=\"SetDone\" />\r\n";
        for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetDone\" />\r\n";
        for (const std::string& how : ways) {
            s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"SetDone\" />\r\n";
        }
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetCanceled\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + std::string(kHelperObjective) + " Name=\"objectiveVisual4\"" + rfo + ">\r\n";
        s += t(5) + "<Edge From=\"helperState.State\" To=\"Progress\" />\r\n";
        s += t(4) + "</" + std::string(kHelperObjective) + ">\r\n";
        s += t(4) + "<State Name=\"helperOpen\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"named.OnAcquire\" To=\"SetTrue\" />\r\n";
        for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetFalse\" />\r\n";
        for (const std::string& how : ways) {
            s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"SetFalse\" />\r\n";
        }
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<State Name=\"letin\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"helperTalk.door\" To=\"SetTrue\" />\r\n";
        if (scared) s += t(5) + "<Edge From=\"helperTalk.scared\" To=\"SetTrue\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
        s += t(4) + "</State>\r\n";
        if (keyed) {
            s += t(4) + "<State Name=\"keyed\" TypeT=\"bool\">\r\n";
            s += t(5) + "<Edge From=\"helperTalk.key\" To=\"SetTrue\" />\r\n";
            s += t(4) + "</State>\r\n";
        }
        s += t(4) + "<" + helper_node(quest.id) + " Name=\"helperTalk\">\r\n";
        s += t(5) + "<Edge From=\"helperOpen.State\" To=\"active\" />\r\n";
        s += t(5) + "<Edge From=\"letin.State\" To=\"letin\" />\r\n";
        if (keyed) s += t(5) + "<Edge From=\"keyed.State\" To=\"keyed\" />\r\n";
        s += t(4) + "</" + helper_node(quest.id) + ">\r\n";
        s += t(4) + "<SetEntityContextPreset Name=\"letinPreset\">\r\n";
        s += t(5) + "<Constant Name=\"Preset\" Value=\"" + std::string(kWelcomePreset) + "\" />\r\n";
        s += t(5) + "<Asset Name=\"Souls\" Alias=\"holderHousehold\" />\r\n";
        s += t(5) + "<Edge From=\"letin.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</SetEntityContextPreset>\r\n";
        s += t(4) + "<SetEntityContext Name=\"letinExtended\">\r\n";
        s += t(5) + "<Constant Name=\"Context\" Value=\"" + std::string(kWelcomeExtended) + "\" />\r\n";
        s += t(5) + "<Asset Name=\"Souls\" Alias=\"holderHousehold\" />\r\n";
        s += t(5) + "<Edge From=\"letin.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</SetEntityContext>\r\n";
    }
    // The one with the argument (Blind Pride's Brother Thomas): their optional objective
    // open from the accept until Henry has asked them (the counsel menu's `asked`), the
    // holder has given in (handover) or the errand is over; their menu offered on the same
    // bool. The marker sits on them, so Henry knows where the argument is to be had.
    if (counselled) {
        s += t(4) + "<State Name=\"counselState\"" + rfo + " TypeT=\"ProgressFailable\">\r\n";
        s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetActive\" />\r\n";
        s += t(5) + "<Edge From=\"counselTalk.asked\" To=\"SetDone\" />\r\n";
        s += t(5) + "<Edge From=\"holder.handover\" To=\"SetCanceled\" />\r\n";
        for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetCanceled\" />\r\n";
        for (const std::string& how : ways) {
            s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"SetCanceled\" />\r\n";
        }
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetCanceled\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + std::string(kCounselObjective) + " Name=\"objectiveVisual6\"" + rfo + ">\r\n";
        s += t(5) + "<Edge From=\"counselState.State\" To=\"Progress\" />\r\n";
        s += t(4) + "</" + std::string(kCounselObjective) + ">\r\n";
        s += t(4) + "<State Name=\"counselOpen\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
        s += t(5) + "<Edge From=\"counselTalk.asked\" To=\"SetFalse\" />\r\n";
        s += t(5) + "<Edge From=\"holder.handover\" To=\"SetFalse\" />\r\n";
        for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetFalse\" />\r\n";
        for (const std::string& how : ways) {
            s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"SetFalse\" />\r\n";
        }
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + counsel_node(quest.id) + " Name=\"counselTalk\">\r\n";
        s += t(5) + "<Edge From=\"counselOpen.State\" To=\"active\" />\r\n";
        s += t(4) + "</" + counsel_node(quest.id) + ">\r\n";
        // The answer heard out to its last part (bugs.txt 19 Nov 2026): a small Scholarship
        // reward, in the shape the shipped quests pay a lesson (SkillReward; the step under
        // a training reward's 3-small).
        s += t(4) + "<AddReward Name=\"counselHeard\">\r\n";
        s += t(5) + "<Edge From=\"counselTalk.heard\" To=\"AddReward\" />\r\n";
        s += t(5) + "<Rewards>\r\n";
        s += t(6) + "<SkillReward Type=\"scholarship\" ExperienceChange=\"2-minor\" />\r\n";
        s += t(5) + "</Rewards>\r\n";
        s += t(4) + "</AddReward>\r\n";
    }
    if (alt_opt) {
        s += t(4) + "<State Name=\"altState\"" + rfo + " TypeT=\"ProgressFailable\">\r\n";
        s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetActive\" />\r\n";
        s += t(5) + "<Edge From=\"altTalk.paid\" To=\"SetDone\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetCanceled\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + std::string(kAltObjective) + " Name=\"objectiveVisualAlt\"" + rfo + ">\r\n";
        s += t(5) + "<Edge From=\"altState.State\" To=\"Progress\" />\r\n";
        s += t(4) + "</" + std::string(kAltObjective) + ">\r\n";
        s += t(4) + "<State Name=\"altOpen\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetTrue\" />\r\n";
        s += t(5) + "<Edge From=\"altTalk.paid\" To=\"SetFalse\" />\r\n";
        if (holder) s += t(5) + "<Edge From=\"holder.handover\" To=\"SetFalse\" />\r\n";
        if (beaten) s += t(5) + "<Edge From=\"beaten.OnUnconscious\" To=\"SetFalse\" />\r\n";
        for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetFalse\" />\r\n";
        for (const std::string& how : ways) {
            s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"SetFalse\" />\r\n";
        }
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + alt_node(quest.id) + " Name=\"altTalk\">\r\n";
        s += t(5) + "<Edge From=\"altOpen.State\" To=\"active\" />\r\n";
        s += t(4) + "</" + alt_node(quest.id) + ">\r\n";
    }
    if (yara_opt) {
        s += t(4) + "<State Name=\"yaraState\"" + rfo + " TypeT=\"ProgressFailable\">\r\n";
        s += t(5) + "<Edge From=\"holder.debt_named\" To=\"SetActive\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnDone\" To=\"SetDone\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetCanceled\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + std::string(kYaraObjective) + " Name=\"objectiveVisualYara\"" + rfo + ">\r\n";
        s += t(5) + "<Edge From=\"yaraState.State\" To=\"Progress\" />\r\n";
        s += t(4) + "</" + std::string(kYaraObjective) + ">\r\n";
        s += t(4) + "<State Name=\"yaraOpen\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"holder.debt_named\" To=\"SetTrue\" />\r\n";
        for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetFalse\" />\r\n";
        for (const std::string& how : ways) {
            s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"SetFalse\" />\r\n";
        }
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + yara_node(quest.id) + " Name=\"yaraTalk\">\r\n";
        s += t(5) + "<Edge From=\"yaraOpen.State\" To=\"active\" />\r\n";
        s += t(4) + "</" + yara_node(quest.id) + ">\r\n";
        // Native gold-badge quest dice launch (isQuest=true skips vanilla money/badge transfer)
        static const char* const kBadgeEnums[11] = {
            "headstart", "formations", "null", "extraValue", "antibust",
            "doubleTake", "multiplier", "extraDice", "rerollDice", "setDice", "rerollPips"
        };
        s += t(4) + "<State Name=\"yaraBadge\" TypeT=\"dice_badgeEffects\">\r\n";
        for (int bi = 0; bi < 11; ++bi) {
            s += t(5) + "<Edge From=\"yaraTalk.start_dice_" + std::to_string(bi) + "\" To=\"Set" + kBadgeEnums[bi] + "\" />\r\n";
        }
        s += t(4) + "</State>\r\n";
        s += t(4) + "<Timer Name=\"yaraDiceDelay\">\r\n";
        s += t(5) + "<Constant Name=\"Duration\" Value=\"0.5s\" />\r\n";
        s += t(5) + "<Constant Name=\"TimeType\" Value=\"RealTime\" />\r\n";
        for (int bi = 0; bi < 11; ++bi) {
            s += t(5) + "<Edge From=\"yaraTalk.start_dice_" + std::to_string(bi) + "\" To=\"SetRunning\" />\r\n";
        }
        s += t(4) + "</Timer>\r\n";
        s += t(4) + "<State Name=\"yaraDiceStarting\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"yaraDiceCs.BeforePlay\" To=\"SetTrue\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceInitRes.OnNotification\" To=\"SetFalse\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceCsTimeout.OnFinished\" To=\"SetFalse\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnDone\" To=\"SetFalse\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<AIConceptSignalTrigger Name=\"yaraDiceInitRes\" NotificationName=\"dice_minigameInitResult\">\r\n";
        s += t(5) + "<Edge From=\"yaraDiceStarting.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</AIConceptSignalTrigger>\r\n";
        s += t(4) + "<Timer Name=\"yaraDiceCsTimeout\">\r\n";
        s += t(5) + "<Constant Name=\"Duration\" Value=\"8s\" />\r\n";
        s += t(5) + "<Constant Name=\"TimeType\" Value=\"RealTime\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceCs.BeforePlay\" To=\"SetRunning\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceInitRes.OnNotification\" To=\"SetStopped\" />\r\n";
        s += t(4) + "</Timer>\r\n";
        s += t(4) + "<CutsceneHandler Name=\"yaraDiceCs\">\r\n";
        s += t(5) + "<Asset Name=\"CutsceneHolder\" Alias=\"ch_dicePreMinigame\" />\r\n";
        s += t(5) + "<Constant Name=\"AutoFinish\" Value=\"false\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceDelay.OnFinished\" To=\"EnqueueCutscene\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceInitRes.OnNotification\" To=\"FinishCutscene\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceCsTimeout.OnFinished\" To=\"FinishCutscene\" />\r\n";
        s += t(4) + "</CutsceneHandler>\r\n";
        s += t(4) + "<Switch Name=\"yaraBadgeInt\" TypeT=\"dice_badgeEffects\" ValueTypes=\"int\" "
                    "SwitchValues=\"headstart null extraValue antibust doubleTake multiplier extraDice rerollDice setDice rerollPips\">\r\n";
        s += t(5) + "<Constant Name=\"headstartValue1\" Value=\"0\" />\r\n";
        s += t(5) + "<Constant Name=\"nullValue1\" Value=\"2\" />\r\n";
        s += t(5) + "<Constant Name=\"extraValueValue1\" Value=\"3\" />\r\n";
        s += t(5) + "<Constant Name=\"antibustValue1\" Value=\"4\" />\r\n";
        s += t(5) + "<Constant Name=\"doubleTakeValue1\" Value=\"5\" />\r\n";
        s += t(5) + "<Constant Name=\"multiplierValue1\" Value=\"6\" />\r\n";
        s += t(5) + "<Constant Name=\"extraDiceValue1\" Value=\"7\" />\r\n";
        s += t(5) + "<Constant Name=\"rerollDiceValue1\" Value=\"8\" />\r\n";
        s += t(5) + "<Constant Name=\"setDiceValue1\" Value=\"9\" />\r\n";
        s += t(5) + "<Constant Name=\"rerollPipsValue1\" Value=\"10\" />\r\n";
        s += t(5) + "<Constant Name=\"DefaultValue1\" Value=\"1\" />\r\n";
        s += t(5) + "<Edge From=\"yaraBadge.State\" To=\"Switch\" />\r\n";
        s += t(4) + "</Switch>\r\n";
        s += t(4) + "<InstantSendMessage Name=\"yaraStartDice\" MessageType=\"dice:initDialogResult\">\r\n";
        s += t(5) + "<Constant Name=\"Content_type\" Value=\"startMinigame\" />\r\n";
        s += t(5) + "<Constant Name=\"Content_isQuest\" Value=\"true\" />\r\n";
        s += t(5) + "<Constant Name=\"Content_gameLevel\" Value=\"cardinal\" />\r\n";
        s += t(5) + "<Asset Name=\"Receiver\" Alias=\"yara\" />\r\n";
        s += t(5) + "<Asset Name=\"Content_opponent\" Alias=\"yara\" />\r\n";
        s += t(5) + "<Edge From=\"yaraBadgeInt.Value1\" To=\"Content_forceBadgeSubtype\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceCs.BeforePlay\" To=\"Exec\" />\r\n";
        s += t(4) + "</InstantSendMessage>\r\n";
        s += t(4) + "<State Name=\"yaraDiceActive\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"yaraDiceCs.BeforePlay\" To=\"SetTrue\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceResult.OnNotification\" To=\"SetFalse\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnDone\" To=\"SetFalse\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<AIConceptSignalTrigger Name=\"yaraDiceResult\" NotificationName=\"dice_minigameResult\">\r\n";
        s += t(5) + "<Asset Name=\"opponent_filter\" Alias=\"yara\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceActive.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</AIConceptSignalTrigger>\r\n";
        s += t(4) + "<ObjectProperties Name=\"yaraPlayerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
        s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
        s += t(4) + "</ObjectProperties>\r\n";
        s += t(4) + "<IfFunction Name=\"yaraIfWon\" TypeT=\"dice_minigameResult\" MethodName=\"Control::Compare\" DeclaringType=\"Control\">\r\n";
        s += t(5) + "<Constant Name=\"Op\" Value=\"Equals\" />\r\n";
        s += t(5) + "<Constant Name=\"ValueB\" Value=\"playerWon\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceResult.result\" To=\"ValueA\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceResult.OnNotification\" To=\"Exec\" />\r\n";
        s += t(4) + "</IfFunction>\r\n";
        s += t(4) + "<IfFunction Name=\"yaraIfLost\" TypeT=\"dice_minigameResult\" MethodName=\"Control::Compare\" DeclaringType=\"Control\">\r\n";
        s += t(5) + "<Constant Name=\"Op\" Value=\"Equals\" />\r\n";
        s += t(5) + "<Constant Name=\"ValueB\" Value=\"playerLost\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceResult.result\" To=\"ValueA\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceResult.OnNotification\" To=\"Exec\" />\r\n";
        s += t(4) + "</IfFunction>\r\n";
        s += t(4) + "<IfFunction Name=\"yaraIfLeft\" TypeT=\"dice_minigameResult\" MethodName=\"Control::Compare\" DeclaringType=\"Control\">\r\n";
        s += t(5) + "<Constant Name=\"Op\" Value=\"Equals\" />\r\n";
        s += t(5) + "<Constant Name=\"ValueB\" Value=\"playerLeft\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceResult.result\" To=\"ValueA\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceResult.OnNotification\" To=\"Exec\" />\r\n";
        s += t(4) + "</IfFunction>\r\n";
        s += t(4) + "<IfFunction Name=\"yaraIfInt\" TypeT=\"dice_minigameResult\" MethodName=\"Control::Compare\" DeclaringType=\"Control\">\r\n";
        s += t(5) + "<Constant Name=\"Op\" Value=\"Equals\" />\r\n";
        s += t(5) + "<Constant Name=\"ValueB\" Value=\"gameInterrupted\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceResult.result\" To=\"ValueA\" />\r\n";
        s += t(5) + "<Edge From=\"yaraDiceResult.OnNotification\" To=\"Exec\" />\r\n";
        s += t(4) + "</IfFunction>\r\n";
        s += t(4) + "<EventMemberFunction Name=\"yaraGiveWon\" MethodName=\"CreateItems\" DeclaringType=\"wh::entitymodule::Inventory\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + std::string(kCharityDiceWonClass) + "\" />\r\n";
        s += t(5) + "<Edge From=\"yaraPlayerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"yaraIfWon.True\" To=\"Exec\" />\r\n";
        s += t(4) + "</EventMemberFunction>\r\n";
        s += t(4) + "<EventMemberFunction Name=\"yaraGiveLost\" MethodName=\"CreateItems\" DeclaringType=\"wh::entitymodule::Inventory\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + std::string(kCharityDiceLostClass) + "\" />\r\n";
        s += t(5) + "<Edge From=\"yaraPlayerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"yaraIfLost.True\" To=\"Exec\" />\r\n";
        s += t(4) + "</EventMemberFunction>\r\n";
        s += t(4) + "<EventMemberFunction Name=\"yaraGiveLeft\" MethodName=\"CreateItems\" DeclaringType=\"wh::entitymodule::Inventory\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + std::string(kCharityDiceLeftClass) + "\" />\r\n";
        s += t(5) + "<Edge From=\"yaraPlayerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"yaraIfLeft.True\" To=\"Exec\" />\r\n";
        s += t(5) + "<Edge From=\"yaraIfInt.True\" To=\"Exec\" />\r\n";
        s += t(4) + "</EventMemberFunction>\r\n";
    }
    // The warning promised (npcdb.hpp warn_soul; bugs.txt 23 Nov 2026: "the Paul objective
    // never seemed to appear"): the Lua's warn token on the app's `warn` -- said beside the
    // accept when the accept_warn row is picked -- opens the optional objective with the
    // marker on the one to be warned (the journal's log_warn on its Started), and the
    // warned-off token, which the Lua makes when the scene that opens on the warning is
    // taken up or refused at him (QuestCommand accept), closes it; so does the errand's
    // end either way, the thing carried home being the first of the two promises.
    if (warned) {
        s += t(4) + "<ObjectProperties Name=\"warnPlayerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
        s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
        s += t(4) + "</ObjectProperties>\r\n";
        s += t(4) + "<Function Name=\"warnClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                    "DeclaringType=\"wh::entitymodule\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(warn_class(quest)) + "\" />\r\n";
        s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
        s += t(4) + "</Function>\r\n";
        s += t(4) + "<ItemDescriptorTrigger Name=\"warn\">\r\n";
        s += t(5) + "<Edge From=\"warnClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
        s += t(5) + "<Edge From=\"warnPlayerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"" + active_bool + "\" To=\"IsActive\" />\r\n";
        s += t(4) + "</ItemDescriptorTrigger>\r\n";
        s += t(4) + "<Function Name=\"warnedOffClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                    "DeclaringType=\"wh::entitymodule\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(warned_off_class(quest)) + "\" />\r\n";
        s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
        s += t(4) + "</Function>\r\n";
        s += t(4) + "<ItemDescriptorTrigger Name=\"warnedOff\">\r\n";
        s += t(5) + "<Edge From=\"warnedOffClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
        s += t(5) + "<Edge From=\"warnPlayerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"warnState.Active\" To=\"IsActive\" />\r\n";
        s += t(4) + "</ItemDescriptorTrigger>\r\n";
        s += t(4) + "<State Name=\"warnState\"" + rfo + " TypeT=\"ProgressFailable\">\r\n";
        s += t(5) + "<Edge From=\"warn.OnAcquire\" To=\"SetActive\" />\r\n";
        s += t(5) + "<Edge From=\"warnedOff.OnAcquire\" To=\"SetDone\" />\r\n";
        for (const std::string& src : plain_completes) s += t(5) + "<Edge From=\"" + src + "\" To=\"SetDone\" />\r\n";
        for (const std::string& how : ways) {
            s += t(5) + "<Edge From=\"" + P("complete_" + how) + "\" To=\"SetDone\" />\r\n";
        }
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetCanceled\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + std::string(kWarnObjective) + " Name=\"objectiveVisual10\"" + rfo + ">\r\n";
        s += t(5) + "<Edge From=\"warnState.State\" To=\"Progress\" />\r\n";
        s += t(4) + "</" + std::string(kWarnObjective) + ">\r\n";
    }
    if (inspect) {
        s += t(4) + "<ObjectProperties Name=\"inspectPlayerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
        s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
        s += t(4) + "</ObjectProperties>\r\n";
        s += t(4) + "<Function Name=\"inspectClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                    "DeclaringType=\"wh::entitymodule\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(inspect_class(quest)) + "\" />\r\n";
        s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
        s += t(4) + "</Function>\r\n";
        s += t(4) + "<ItemDescriptorTrigger Name=\"inspected\">\r\n";
        s += t(5) + "<Edge From=\"inspectClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
        s += t(5) + "<Edge From=\"inspectPlayerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"inspectState.Active\" To=\"IsActive\" />\r\n";
        s += t(4) + "</ItemDescriptorTrigger>\r\n";
        s += t(4) + "<State Name=\"inspectState\"" + rfo + " TypeT=\"ProgressFailable\">\r\n";
        s += t(5) + "<Edge From=\"" + on_active + "\" To=\"SetActive\" />\r\n";
        s += t(5) + "<Edge From=\"inspected.OnAcquire\" To=\"SetDone\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetCanceled\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + std::string(kInspectObjective) + " Name=\"objectiveVisualInspect\"" + rfo + ">\r\n";
        s += t(5) + "<Edge From=\"inspectState.State\" To=\"Progress\" />\r\n";
        s += t(4) + "</" + std::string(kInspectObjective) + ">\r\n";
    }
    if (stakeout) {
        s += t(4) + "<ObjectProperties Name=\"stakeoutPlayerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
        s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
        s += t(4) + "</ObjectProperties>\r\n";
        s += t(4) + "<Function Name=\"stakeoutDeniedClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                    "DeclaringType=\"wh::entitymodule\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(stakeout_denied_class(quest)) + "\" />\r\n";
        s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
        s += t(4) + "</Function>\r\n";
        s += t(4) + "<ItemDescriptorTrigger Name=\"stakeoutDenied\">\r\n";
        s += t(5) + "<Edge From=\"stakeoutDeniedClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
        s += t(5) + "<Edge From=\"stakeoutPlayerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"" + active_bool + "\" To=\"IsActive\" />\r\n";
        s += t(4) + "</ItemDescriptorTrigger>\r\n";
        s += t(4) + "<Function Name=\"stakeoutCaughtClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                    "DeclaringType=\"wh::entitymodule\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(stakeout_caught_class(quest)) + "\" />\r\n";
        s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
        s += t(4) + "</Function>\r\n";
        s += t(4) + "<ItemDescriptorTrigger Name=\"stakeoutCaught\">\r\n";
        s += t(5) + "<Edge From=\"stakeoutCaughtClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
        s += t(5) + "<Edge From=\"stakeoutPlayerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"stakeoutState.Active\" To=\"IsActive\" />\r\n";
        s += t(4) + "</ItemDescriptorTrigger>\r\n";
        s += t(4) + "<State Name=\"stakeoutState\"" + rfo + " TypeT=\"ProgressFailable\">\r\n";
        s += t(5) + "<Edge From=\"stakeoutDenied.OnAcquire\" To=\"SetActive\" />\r\n";
        s += t(5) + "<Edge From=\"stakeoutCaught.OnAcquire\" To=\"SetDone\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetCanceled\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<" + std::string(kStakeoutObjective) + " Name=\"objectiveVisualStakeout\"" + rfo + ">\r\n";
        s += t(5) + "<Edge From=\"stakeoutState.State\" To=\"Progress\" />\r\n";
        s += t(4) + "</" + std::string(kStakeoutObjective) + ">\r\n";
    }
    // The holder gone for good once he has given in (routine_gone_target; bugs.txt 19 Nov
    // 2026: Benesh up from his prayers and away to Ellen's camp): the gone tag on from the
    // handover, which the scheduler override's added link on his NPC hub reads
    // (build_scheduler.py, HaltOnInvalid and Urgency, so the prayer is dropped at once and
    // the camp is where he goes). Never off: he lives there now. The shape is the routine's
    // (routineLink, behaviors.md §4.6) and the alert's (alertLink).
    if (quest.has_gone()) {
        s += t(4) + "<State Name=\"gone\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"holder.handover\" To=\"SetTrue\" />\r\n";
        if (quest.has_wed()) s += t(5) + "<Edge From=\"wedTimer.OnFinished\" To=\"SetFalse\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<SchedulerLinkActivation Name=\"goneLink\">\r\n";
        s += t(5) + "<Constant Name=\"LinkTag\" Value=\"" + xml_escape(gone_tag(modid, quest.id)) + "\" />\r\n";
        s += t(5) + "<Edge From=\"gone.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</SchedulerLinkActivation>\r\n";
    }
    // And the wedding (wed_soul; 20 Nov 2026: Benesh and Ellen, man and wife in Kuttenberg):
    // kWedHours of the calendar after the handover -- the afternoon and the night at her
    // camp, the walk into town the morning after -- the gone tag goes off and the wed tag
    // on, for good. Under it the scheduler override's added links take both to their work
    // in town by day and to his own sleeping place by night (build_scheduler.py). The
    // Timer's shape is the follow's rest (followRest, WorldTime).
    if (quest.has_wed()) {
        s += t(4) + "<Timer Name=\"wedTimer\">\r\n";
        s += t(5) + "<Constant Name=\"Duration\" Value=\"" + std::to_string(kWedHours) + "h\" />\r\n";
        s += t(5) + "<Constant Name=\"TimeType\" Value=\"WorldTime\" />\r\n";
        s += t(5) + "<Edge From=\"holder.handover\" To=\"SetRunning\" />\r\n";
        s += t(4) + "</Timer>\r\n";
        s += t(4) + "<State Name=\"wed\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"wedTimer.OnFinished\" To=\"SetTrue\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<SchedulerLinkActivation Name=\"wedLink\">\r\n";
        s += t(5) + "<Constant Name=\"LinkTag\" Value=\"" + xml_escape(wed_tag(modid, quest.id)) + "\" />\r\n";
        s += t(5) + "<Edge From=\"wed.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</SchedulerLinkActivation>\r\n";
    }
    // An exposure (Words Must Not Fail): the house the holder is caught in -- the witness's
    // household, and him -- expects Henry from the catching on, the giver's welcome shape,
    // so that once he has seen them he can stand there, wake the man and come and go
    // without a crime. Not before (notes.md 22 Oct 2026): the house is private until he
    // has seen them, and getting in at night is his own affair, as it would be. For good
    // once done, as a giver's is, and off if the errand fails.
    if (caught) {
        s += t(4) + "<State Name=\"exposeWelcome\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"caught.OnAcquire\" To=\"SetTrue\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<SetEntityContextPreset Name=\"exposePreset\">\r\n";
        s += t(5) + "<Constant Name=\"Preset\" Value=\"" + std::string(kWelcomePreset) + "\" />\r\n";
        s += t(5) + "<Asset Name=\"Souls\" Alias=\"holderHousehold\" />\r\n";
        s += t(5) + "<Edge From=\"exposeWelcome.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</SetEntityContextPreset>\r\n";
        s += t(4) + "<SetEntityContext Name=\"exposeExtended\">\r\n";
        s += t(5) + "<Constant Name=\"Context\" Value=\"" + std::string(kWelcomeExtended) + "\" />\r\n";
        s += t(5) + "<Asset Name=\"Souls\" Alias=\"holderHousehold\" />\r\n";
        s += t(5) + "<Edge From=\"exposeWelcome.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</SetEntityContext>\r\n";
    }
    // A run's leg keeps its own "on" and "done" (the run's questState is shared): on from
    // its accept to its hand-in or the run's failure; done from its hand-in.
    if (ctx.multi) {
        s += t(4) + "<State Name=\"legActive\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"" + P("accept") + "\" To=\"SetTrue\" />\r\n";
        for (const std::string& port : out.complete_ports) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetFalse\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<State Name=\"legDone\" TypeT=\"bool\">\r\n";
        for (const std::string& port : out.complete_ports) s += t(5) + "<Edge From=\"" + port + "\" To=\"SetTrue\" />\r\n";
        s += t(4) + "</State>\r\n";
    }
    out.after = s;
    s.clear();
    // How this one ended, for the link after it: done, and done each way with a line of
    // its own (the objective's own Completed state for it), done no untrue way (truth),
    // and done no way at all (plain: the plain complete alone, which a link after a
    // pleading deliver's yes or no takes, since its threatened is the truth too; npcdb.hpp
    // kResolutions). An Or of the ways is built two at a time, and the untrue ones among
    // them again for the truth.
    for (const std::string& how : ways) {
        s += t(4) + "<Function Name=\"isDone_" + how + "\" MethodName=\"math::boolean::And\" DeclaringType=\"math::boolean\">\r\n";
        s += t(5) + "<Edge From=\"" + done_bool + "\" To=\"A\" />\r\n";
        s += t(5) + "<Edge From=\"objState." + resolution_state(how) + "\" To=\"B\" />\r\n";
        s += t(4) + "</Function>\r\n";
    }
    auto any_of = [&](const std::vector<std::string>& list, const char* stem) {
        std::string any = "objState." + resolution_state(list[0]);
        for (std::size_t i = 1; i < list.size(); ++i) {
            const std::string name = std::string(stem) + "_" + std::to_string(i);
            s += t(4) + "<Function Name=\"" + name + "\" MethodName=\"math::boolean::Or\" DeclaringType=\"math::boolean\">\r\n";
            s += t(5) + "<Edge From=\"" + any + "\" To=\"A\" />\r\n";
            s += t(5) + "<Edge From=\"objState." + resolution_state(list[i]) + "\" To=\"B\" />\r\n";
            s += t(4) + "</Function>\r\n";
            any = name + ".bool";
        }
        return any;
    };
    auto done_not = [&](const std::string& any, const char* not_name, const char* is_name) {
        s += t(4) + "<Function Name=\"" + std::string(not_name) + "\" MethodName=\"math::boolean::Not\" DeclaringType=\"math::boolean\">\r\n";
        s += t(5) + "<Edge From=\"" + any + "\" To=\"Value\" />\r\n";
        s += t(4) + "</Function>\r\n";
        s += t(4) + "<Function Name=\"" + std::string(is_name) + "\" MethodName=\"math::boolean::And\" DeclaringType=\"math::boolean\">\r\n";
        s += t(5) + "<Edge From=\"" + done_bool + "\" To=\"A\" />\r\n";
        s += t(5) + "<Edge From=\"" + std::string(not_name) + ".bool\" To=\"B\" />\r\n";
        s += t(4) + "</Function>\r\n";
    };
    if (!untrue_ways.empty()) done_not(any_of(untrue_ways, "untrue"), "not_untrue", "isDoneTruth");
    if (!ways.empty()) done_not(any_of(ways, "anyway"), "not_anyway", "isDonePlain");
    out.done_logic = s;
    // How this one ended, for the link after it (the Out ports): done, done each way, done
    // no untrue way, done no way.
    const std::string done_port = ctx.multi ? quest_node(quest.id) + "_done" : "done";
    out.out_ports.push_back(done_port);
    out.out_ports.push_back(done_port + "_truth");
    out.out_ports.push_back(done_port + "_plain");
    for (const std::string& how : ways) out.out_ports.push_back(done_port + "_" + how);
    out.done_edges.push_back(done_bool + " " + done_port);
    out.done_edges.push_back(std::string(untrue_ways.empty() ? done_bool : "isDoneTruth.bool") + " " + done_port + "_truth");
    out.done_edges.push_back(std::string(ways.empty() ? done_bool : "isDonePlain.bool") + " " + done_port + "_plain");
    for (const std::string& how : ways) {
        out.done_edges.push_back("isDone_" + how + ".bool " + done_port + "_" + how);
    }
    if (holder && ctx.holder_next != nullptr) {
        const std::string pfx = ctx.multi ? quest_node(quest.id) + "_" : "";
        out.trigger_out_ports.push_back(pfx + "next_accept");
        out.trigger_out_edges.push_back("holder.next_accept " + pfx + "next_accept");
        const std::vector<std::string> ncmds = quest_commands(*ctx.holder_next);
        if (!ctx.holder_next->offer_threat.empty() && !ctx.holder_next->offer_threat_reply.empty()) {
            out.trigger_out_ports.push_back(pfx + "next_threaten");
            out.trigger_out_edges.push_back("holder.next_threaten " + pfx + "next_threaten");
        }
        if (!ctx.holder_next->giver_offer_no.empty() && !ctx.holder_next->giver_offer_no_reply.empty() &&
            std::find(ncmds.begin(), ncmds.end(), "abandon") != ncmds.end()) {
            out.trigger_out_ports.push_back(pfx + "next_abandon");
            out.trigger_out_edges.push_back("holder.next_abandon " + pfx + "next_abandon");
        }
    }
    s.clear();
    auto state = [&](const char* name, const char* value) {
        return t(5) + "<StateTypeEnumeration Name=\"" + std::string(name) +
               "\" ObjectiveValueType=\"" + value + "\" />\r\n";
    };
    s += state("None", "None");
    s += state("Active", "Started");
    if (!quest.log_target_dead.empty()) s += state("TargetDead", "Updated");
    if (opened) s += state("Opened", "Updated");
    // The moment that opens the return objective ticks this one off, not merely notes it:
    // the gather's "5/5" first (7 Oct 2026), and now the ask's truth got, the retrieve's
    // thing handed over, the travel's look, the beat, the prayer, the thing put down, the
    // mind's last visit the same -- "Find out from Matilda" stood open on the map beside
    // "Return to Anna" after Matilda had talked (notes.md, 8 Oct 2026). The shipped types
    // write Updated after Completed too (drak.xml's standoff), so an ask carried on still
    // gets its Onward line on the ticked objective, and the last leg is its own objective.
    const char* const mid = return_from.empty() ? "Updated" : "Completed";
    if (seen) s += state("Seen", mid);
    if (beaten) s += state("Beaten", mid);
    if (yielded) s += state("Yielded", mid);
    if (prayed) s += state("Prayed", mid);
    if (left) s += state("Left", mid);
    if (found) s += state("Found", mid);
    if (directed) s += state("Directed", "Updated");
    if (ambushed) s += state("Ambushed", "Updated");
    if (cowed) s += state("Cowed", "Updated");
    if (told) s += state("Told", mid);
    if (handed) s += state("Handed", mid);
    if (gathered) s += state("Gathered", "Completed");
    if (onward_on_fetch) s += state("Onward", "Updated");
    if (rebuffed) s += state("Rebuffed", "Updated");
    if (named) s += state("Named", "Updated");
    if (named) s += state("Letin", "Updated");
    if (scared) s += state("Scared", "Updated");
    if (keyed) s += state("Keyed", "Updated");
    if (counselled) s += state("Counselled", "Updated");
    if (alt_opt && !quest.log_alt.empty()) s += state("Alt", mid);
    if (written) s += state("Written", "Updated");
    if (caught) s += state("Caught", "Updated");
    if (followed) s += state("Followed", "Updated");
    if (followed) s += state("Shown", "Updated");
    if (followed) s += state("Hidden", "Updated");
    if (bedside) s += state("Denouncing", "Updated");
    for (int i = 1; i <= checks; ++i) {
        s += state(("Check" + std::to_string(i)).c_str(), i == checks ? mid : "Updated");
    }
    s += state("Done", "Completed");
    for (const std::string& how : ways) s += state(resolution_state(how).c_str(), "Completed");
    s += state("Abandoned", "Canceled");
    s += state("Failed", "Canceled");
    out.types = s;
    s.clear();
    if (!find && !pray && !spot && !seek) {
        s += t(4) + "<SoulAsset Name=\"target\" SharedSoulGuids=\"" + xml_escape(quest.target_guid) +
             "\" />\r\n";
    }
    // The one an ask's word is carried on to: the last objective's marker sits on them.
    if (onward) {
        s += t(4) + "<SoulAsset Name=\"onward\" SharedSoulGuids=\"" + xml_escape(quest.onward_guid) +
             "\" />\r\n";
    }
    // A find's keepsake, lying in the grass: the marker binds to any item of the class on
    // the ground, as *Sacks* (socky.xml) binds to the sacks the player dropped.
    if (keepsake) {
        s += t(4) + "<ItemOnGroundAsset Name=\"keepsake\" ItemClassGuids=\"" + xml_escape(quest.keepsake_class) +
             "\" />\r\n";
    }
    // The place to search, marked on the thing the Lua lays at the animal's first point
    // (any of the class on the ground, as the keepsake).
    if (search) {
        s += t(4) + "<ItemOnGroundAsset Name=\"searchmark\" ItemClassGuids=\"" + std::string(kSearchMarkClass) +
             "\" />\r\n";
    }
    if (inspect) {
        s += t(4) + "<ItemOnGroundAsset Name=\"inspectmark\" ItemClassGuids=\"" + xml_escape(quest.inspect_item) +
             "\" />\r\n";
    }
    if (cellar_chair) {
        s += t(4) + "<ItemOnGroundAsset Name=\"chairmark\" ItemClassGuids=\"" + std::string(kChairMarkClass) +
             "\" />\r\n";
    }
    // The seek's clue-holders, an asset each for their own objective's marker.
    if (clues) {
        for (std::size_t i = 1; i <= quest.clues.size(); ++i) {
            s += t(4) + "<SoulAsset Name=\"clue" + std::to_string(i) + "\" SharedSoulGuids=\"" +
                 xml_escape(quest.clues[i - 1].guid) + "\" />\r\n";
        }
    }
    // The one who can let Henry in, and the holder's household her door opens (the holder,
    // everyone who sleeps under his roof, and her).
    // An exposure's is the witness's household and the holder in it (npcdb read_helper).
    if (named) {
        s += t(4) + "<SoulAsset Name=\"helper\" SharedSoulGuids=\"" + xml_escape(quest.helper_guid) + "\" />\r\n";
    }
    if (counselled) {
        s += t(4) + "<SoulAsset Name=\"counsel\" SharedSoulGuids=\"" + xml_escape(quest.counsel_guid) + "\" />\r\n";
    }
    if (alt_opt) {
        s += t(4) + "<SoulAsset Name=\"alt\" SharedSoulGuids=\"" + xml_escape(quest.alt_guid) + "\" />\r\n";
    }
    if (yara_opt) {
        s += t(4) + "<SoulAsset Name=\"yara\" SharedSoulGuids=\"" + xml_escape(quest.yara_guid) + "\" />\r\n";
    }
    // The one to be warned, for the warning's objective marker.
    if (warned) {
        s += t(4) + "<SoulAsset Name=\"warn\" SharedSoulGuids=\"" + xml_escape(quest.warn_guid) + "\" />\r\n";
    }
    if (named || caught) {
        std::string guids;
        for (const std::string& g : quest.holder_household_guids) {
            if (!guids.empty()) guids += ' ';
            guids += g;
        }
        s += t(4) + "<SoulAsset Name=\"holderHousehold\" SharedSoulGuids=\"" + xml_escape(guids) + "\" />\r\n";
    }
    out.assets_a = s;
    out.wants_player = seen || prayed || left || found || ambushed || gathered || named || written || caught || warned || inspect || stakeout;
    s.clear();
    // (A duel's brawl_with are the Lua's to make (DuelSpring); the asset is the same, and
    // emit_brawl joins them to the target as the side set on the player.)
    if (quest.has_brawl() && (seen || ambushed)) {
        std::string guids;
        for (const std::string& g : quest.brawl_guids) {
            if (!guids.empty()) guids += ' ';
            guids += g;
        }
        s += t(4) + "<SoulAsset Name=\"brawlers\" SharedSoulGuids=\"" + xml_escape(guids) + "\" />\r\n";
    }
    out.assets_b = s;
    s.clear();
    s += t(4) + "<Objective TypeT=\"" + xml_escape(objective_type(quest.id)) + "\" Name=\"fetch\">\r\n";
    s += t(5) + "<LocalizedName StringName=\"" + key("objective") + "\" Text=\"" +
         xml_escape(quest.objective) + "\" />\r\n";
    s += t(5) + "<Logs>\r\n";
    s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
    // A street night's (has_follow) Started carries no marker: the holder's is the Lua's to
    // put on and take off with his hours (Shown/Hidden below; emit.hpp mark_shown_class).
    // Nor does a seek's with clue-holders: the giver cannot say where, so the markers are
    // the holders' objectives' (ask_<i> below), one each, until Henry has asked them.
    s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\"" +
         std::string(followed || clues ? "" : " Marker=\"" + std::string(marker) + "\"") + ">\r\n";
    s += t(7) + "<Log StringName=\"" + key("log_started") + "\" Text=\"" +
         xml_escape(quest.log_started) + "\" />\r\n";
    s += t(6) + "</EnumLog>\r\n";
    if (!quest.log_target_dead.empty()) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"TargetDead\" Marker=\"target\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_target_dead") + "\" Text=\"" +
             xml_escape(quest.log_target_dead) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (opened) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Opened\" Marker=\"target\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_opened") + "\" Text=\"" +
             xml_escape(quest.log_opened) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    // The mid-moment's line: Completed when it opens the return objective (the type above
    // says the same), with no marker of its own since the return's Started line carries
    // the giver's from the same moment; Updated with the giver's marker where there is no
    // return to open.
    const auto mid_log = [&](const char* name) {
        return return_from.empty()
                   ? "<EnumLog Type=\"Updated\" Name=\"" + std::string(name) + "\" Marker=\"giver\">\r\n"
                   : "<EnumLog Type=\"Completed\" Name=\"" + std::string(name) + "\">\r\n";
    };
    if (seen) {
        s += t(6) + mid_log("Seen");
        s += t(7) + "<Log StringName=\"" + key("log_seen") + "\" Text=\"" +
             xml_escape(quest.log_seen) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (beaten) {
        s += t(6) + mid_log("Beaten");
        s += t(7) + "<Log StringName=\"" + key("log_beaten") + "\" Text=\"" +
             xml_escape(quest.log_beaten) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (yielded) {
        s += t(6) + mid_log("Yielded");
        s += t(7) + "<Log StringName=\"" + key("log_yielded") + "\" Text=\"" +
             xml_escape(yielded_log(quest)) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (prayed) {
        s += t(6) + mid_log("Prayed");
        s += t(7) + "<Log StringName=\"" + key("log_prayed") + "\" Text=\"" +
             xml_escape(quest.log_prayed) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (left) {
        s += t(6) + mid_log("Left");
        s += t(7) + "<Log StringName=\"" + key("log_left") + "\" Text=\"" +
             xml_escape(quest.log_left) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (found) {
        s += t(6) + mid_log("Found");
        s += t(7) + "<Log StringName=\"" + key("log_found") + "\" Text=\"" +
             xml_escape(quest.log_found) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    // An ambush's directions keep the marker on the one who gave them (the place is named
    // in words, and Henry comes back to him), and so does the trap sprung.
    if (directed) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Directed\" Marker=\"target\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_directed") + "\" Text=\"" +
             xml_escape(quest.log_directed) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (ambushed) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Ambushed\" Marker=\"target\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_ambushed") + "\" Text=\"" +
             xml_escape(quest.log_ambushed) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    // The duel's man begging, with the marker still on him (Henry is to answer him).
    if (cowed) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Cowed\" Marker=\"target\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_cowed") + "\" Text=\"" +
             xml_escape(quest.log_cowed) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    // The dictated letter written and sealed: the marker stays on the one it goes to.
    if (written) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Written\" Marker=\"target\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_written") + "\" Text=\"" +
             xml_escape(quest.log_written) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    // The holder caught where he should not be: the marker stays on him, since he is the
    // one to be faced with it.
    if (caught) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Caught\" Marker=\"target\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_caught") + "\" Text=\"" +
             xml_escape(quest.log_caught) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    // The holder has caught Henry following him: he sleeps at home tonight, and the marker
    // comes off him for the night (bugs.txt 28 Oct 2026) -- the Lua takes `marked` down
    // with the sighting, and this state carries none of its own. Shown and Hidden are the
    // marker's own states, written by the Lua's tokens as his hours come and go: marker-only
    // Updated lines without journal text, as 21 shipped objectives write theirs.
    if (followed) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Followed\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_followed") + "\" Text=\"" +
             xml_escape(quest.log_followed) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Shown\" Marker=\"target\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Hidden\" />\r\n";
    }
    // Denounced at the bedside: the thing stays his, and the giver is to be told.
    if (bedside) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Denouncing\" Marker=\"giver\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_denounced") + "\" Text=\"" +
             xml_escape(quest.log_denounced) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (told) {
        s += t(6) + mid_log("Told");
        s += t(7) + "<Log StringName=\"" + key("log_told") + "\" Text=\"" +
             xml_escape(quest.log_told) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (handed) {
        s += t(6) + mid_log("Handed");
        s += t(7) + "<Log StringName=\"" + key("log_handed") + "\" Text=\"" +
             xml_escape(handed_log(quest)) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (gathered) {
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Gathered\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_gathered") + "\" Text=\"" +
             xml_escape(gathered_log(quest)) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    // The word sent on: the giver has been told and paid, and the marker moves to the one
    // Henry is to carry it to (the last objective below is tracked the same way).
    if (onward_on_fetch) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Onward\" Marker=\"onward\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_onward") + "\" Text=\"" +
             xml_escape(quest.log_onward) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    // The unyielding holder's refusal sends Henry back to the giver (marker on him); the
    // giver's naming, the door and the key keep this objective's marker on the holder --
    // the thing is still his, in his chest -- while the optional objective below marks the
    // one who can let Henry in.
    if (rebuffed) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Rebuffed\" Marker=\"giver\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_rebuffed") + "\" Text=\"" +
             xml_escape(filled.log_rebuffed) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (named) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Named\" Marker=\"target\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_named") + "\" Text=\"" +
             xml_escape(filled.log_named) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Letin\" Marker=\"target\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_letin") + "\" Text=\"" +
             xml_escape(filled.log_letin) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (scared) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Scared\" Marker=\"target\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_scared") + "\" Text=\"" +
             xml_escape(filled.log_scared) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (keyed) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Keyed\" Marker=\"target\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_keyed") + "\" Text=\"" +
             xml_escape(filled.log_keyed) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (counselled) {
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Counselled\" Marker=\"target\">\r\n";
        s += t(7) + "<Log StringName=\"" + key("log_counselled") + "\" Text=\"" +
             xml_escape(filled.log_counselled) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    if (alt_opt && !quest.log_alt.empty()) {
        s += t(6) + mid_log("Alt");
        s += t(7) + "<Log StringName=\"" + key("log_alt") + "\" Text=\"" +
             xml_escape(quest.log_alt) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    // A mind's visits keep the marker on the one looked in on until the last, which sends
    // Henry back to the giver.
    for (int i = 1; i <= checks; ++i) {
        const std::string field = "log_check_" + std::to_string(i);
        s += t(6) + (i == checks ? mid_log(("Check" + std::to_string(i)).c_str())
                                 : "<EnumLog Type=\"Updated\" Name=\"Check" + std::to_string(i) +
                                       "\" Marker=\"target\">\r\n");
        s += t(7) + "<Log StringName=\"" + key(field.c_str()) + "\" Text=\"" +
             xml_escape(quest.log_check[i - 1]) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\">\r\n";
    s += t(7) + "<Log StringName=\"" + key("log_completed") + "\" Text=\"" +
         xml_escape(quest.log_completed) + "\" />\r\n";
    s += t(6) + "</EnumLog>\r\n";
    for (const std::string& how : ways) {
        const std::string field = "log_completed_" + how;
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"" + resolution_state(how) + "\">\r\n";
        s += t(7) + "<Log StringName=\"" + key(field.c_str()) + "\" Text=\"" +
             xml_escape(*resolution_log(quest, how)) + "\" />\r\n";
        s += t(6) + "</EnumLog>\r\n";
    }
    s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Abandoned\">\r\n";
    s += t(7) + "<Log StringName=\"" + key("log_abandoned") + "\" Text=\"" +
         xml_escape(quest.abandoned_log()) + "\" />\r\n";
    s += t(6) + "</EnumLog>\r\n";
    s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Failed\">\r\n";
    s += t(7) + "<Log StringName=\"" + key("log_giver_dead") + "\" Text=\"" +
         xml_escape(quest.log_giver_dead) + "\" />\r\n";
    s += t(6) + "</EnumLog>\r\n";
    s += t(5) + "</Logs>\r\n";
    s += t(4) + "</Objective>\r\n";
    if (!return_from.empty()) {
        s += t(4) + "<Objective TypeT=\"ProgressFailable\" Name=\"" + std::string(kReturnObjective) + "\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + key("objective_return") + "\" Text=\"" +
             xml_escape(return_objective(quest)) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"giver\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
    }
    if (onward) {
        s += t(4) + "<Objective TypeT=\"ProgressFailable\" Name=\"" + std::string(kOnwardObjective) + "\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + key("objective_onward") + "\" Text=\"" +
             xml_escape(quest.objective_onward) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        // The onward line is this objective's Started where the first was ticked off at
        // the mid-moment (onward_on_fetch, above); the first's Updated carries it otherwise.
        if (onward_on_fetch) {
            s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"onward\" />\r\n";
        } else {
            s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"onward\">\r\n";
            s += t(7) + "<Log StringName=\"" + key("log_onward") + "\" Text=\"" +
                 xml_escape(quest.log_onward) + "\" />\r\n";
            s += t(6) + "</EnumLog>\r\n";
        }
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
    }
    // The morning's meeting (Quest::has_fall): tracked with the marker on the giver from the
    // yes, with no line of its own (the first objective's Updated entry is the journal's).
    if (fall) {
        s += t(4) + "<Objective TypeT=\"ProgressFailable\" Name=\"" + std::string(kArrangedObjective) + "\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + key("objective_arranged") + "\" Text=\"" +
             xml_escape(quest.objective_arranged) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"giver\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
    }
    // The optional objective, "Speak to <helper>": IsOptional as the shipped side steps
    // are written, tracked with the marker on her from the naming until the quest closes.
    if (named) {
        s += t(4) + "<Objective TypeT=\"ProgressFailable\" Name=\"" + std::string(kHelperObjective) + "\" IsOptional=\"true\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + key("objective_helper") + "\" Text=\"" +
             xml_escape(filled.objective_helper) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"helper\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
    }
    // The optional objective, "Ask <counsel> for the argument": IsOptional, tracked with
    // the marker on them from the accept until asked.
    if (counselled) {
        s += t(4) + "<Objective TypeT=\"ProgressFailable\" Name=\"" + std::string(kCounselObjective) + "\" IsOptional=\"true\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + key("objective_counsel") + "\" Text=\"" +
             xml_escape(filled.objective_counsel) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"counsel\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
    }
    if (alt_opt) {
        const std::string a_obj = !quest.objective_alt.empty() ? quest.objective_alt : ("Speak to " + quest.alt_name);
        s += t(4) + "<Objective TypeT=\"ProgressFailable\" Name=\"" + std::string(kAltObjective) + "\" IsOptional=\"true\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + key("objective_alt") + "\" Text=\"" +
             xml_escape(a_obj) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"alt\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
    }
    if (yara_opt) {
        const std::string y_obj = "Talk to " + quest.yara_name + " at the Hole in the Wall";
        s += t(4) + "<Objective TypeT=\"ProgressFailable\" Name=\"" + std::string(kYaraObjective) + "\" IsOptional=\"true\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + key("objective_yara") + "\" Text=\"" +
             xml_escape(y_obj) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"yara\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
    }
    // The warning promised, "Find <warn_name> and warn him off": IsOptional, tracked with
    // the marker on him from the promise until he has had it or the errand is over, with
    // the journal's log_warn as its Started line where one is written.
    if (warned) {
        s += t(4) + "<Objective TypeT=\"ProgressFailable\" Name=\"" + std::string(kWarnObjective) + "\" IsOptional=\"true\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + key("objective_warn") + "\" Text=\"" +
             xml_escape(quest.objective_warn) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        if (quest.log_warn.empty()) {
            s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"warn\" />\r\n";
        } else {
            s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"warn\">\r\n";
            s += t(7) + "<Log StringName=\"" + key("log_warn") + "\" Text=\"" + xml_escape(quest.log_warn) + "\" />\r\n";
            s += t(6) + "</EnumLog>\r\n";
        }
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
    }
    // A seek's clue-holders' objectives, "Ask <name> about the <animal>": IsOptional, one
    // each, tracked with the marker on the holder from the accept until Henry has asked
    // them or the animal is found (askState<i> above).
    // Each of a type of its own (clue_type, declared with the fetch's in the run's Types)
    // for the marker's Shown and Hidden states: marker-only Updated lines, the street
    // night's shape, written by the holder's two tokens as she goes in and comes out.
    for (std::size_t i = 1; i <= (clues ? quest.clues.size() : 0); ++i) {
        const std::string n = std::to_string(i);
        s += t(4) + "<Objective TypeT=\"" + xml_escape(clue_type(quest.id, i)) + "\" Name=\"" + clue_objective(i) +
             "\" IsOptional=\"true\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + key(("objective_clue_" + n).c_str()) + "\" Text=\"" +
             xml_escape(clue_objective_text(quest, i)) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"clue" + n + "\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Shown\" Marker=\"clue" + n + "\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Updated\" Name=\"Hidden\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
        out.extra_types += t(4) + "<Type TypeName=\"" + xml_escape(clue_type(quest.id, i)) + "\">\r\n";
        for (const auto& [name, value] : {std::pair{"None", "None"}, std::pair{"Active", "Started"},
                                          std::pair{"Shown", "Updated"}, std::pair{"Hidden", "Updated"},
                                          std::pair{"Done", "Completed"}, std::pair{"Canceled", "Canceled"}}) {
            out.extra_types += t(5) + "<StateTypeEnumeration Name=\"" + std::string(name) + "\" ObjectiveValueType=\"" +
                               value + "\" />\r\n";
        }
        out.extra_types += t(4) + "</Type>\r\n";
    }
    // The place to search, "Search the hen yards behind the houses on Wine Street": tracked
    // with the marker on the laid thing from the first holder asked until the find.
    if (search) {
        s += t(4) + "<Objective TypeT=\"ProgressFailable\" Name=\"" + std::string(kSearchObjective) + "\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + key("objective_search") + "\" Text=\"" +
             xml_escape(search_objective_text(quest)) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"searchmark\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
    }
    if (inspect) {
        s += t(4) + "<Objective TypeT=\"ProgressFailable\" Name=\"" + std::string(kInspectObjective) + "\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + key("objective_inspect") + "\" Text=\"" +
             xml_escape(quest.inspect_objective.empty() ? std::string("Inspect the house and yard.") : quest.inspect_objective) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"inspectmark\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\"";
        if (!quest.log_inspected.empty()) {
            s += ">\r\n" + t(7) + "<Log StringName=\"" + key("log_inspected") + "\" Text=\"" +
                 xml_escape(quest.log_inspected) + "\" />\r\n" + t(6) + "</EnumLog>\r\n";
        } else {
            s += " />\r\n";
        }
        s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
    }
    if (stakeout) {
        s += t(4) + "<Objective TypeT=\"ProgressFailable\" Name=\"" + std::string(kStakeoutObjective) + "\">\r\n";
        s += t(5) + "<LocalizedName StringName=\"" + key("objective_stakeout") + "\" Text=\"" +
             xml_escape(quest.stakeout_objective.empty() ? std::string("Follow the suspect at night.") : quest.stakeout_objective) + "\" />\r\n";
        s += t(5) + "<Logs>\r\n";
        s += t(6) + "<EnumLog Type=\"None\" Name=\"None\" />\r\n";
        s += t(6) + "<EnumLog Type=\"Started\" Name=\"Active\" IsTracked=\"true\" Marker=\"target\"";
        if (!quest.log_denied.empty()) {
            s += ">\r\n" + t(7) + "<Log StringName=\"" + key("log_denied") + "\" Text=\"" +
                 xml_escape(quest.log_denied) + "\" />\r\n" + t(6) + "</EnumLog>\r\n";
        } else {
            s += " />\r\n";
        }
        s += t(6) + "<EnumLog Type=\"Completed\" Name=\"Done\"";
        if (!quest.stakeout_log_caught.empty()) {
            s += ">\r\n" + t(7) + "<Log StringName=\"" + key("stakeout_log_caught") + "\" Text=\"" +
                 xml_escape(quest.stakeout_log_caught) + "\" />\r\n" + t(6) + "</EnumLog>\r\n";
        } else {
            s += " />\r\n";
        }
        s += t(6) + "<EnumLog Type=\"Canceled\" Name=\"Canceled\" />\r\n";
        s += t(5) + "</Logs>\r\n";
        s += t(4) + "</Objective>\r\n";
    }
    out.objectives = s;
    return out;
}

// A run of several scenes: every name a leg owns gets the leg's suffix, so two legs' nodes,
// assets, objectives and types sit in one file without a collision. The names are the
// leg's own node-level elements (four tabs in), its assets and its objectives; the run's
// shared names (questState, giver, household, player...) are never among them. Edges
// From a leg's node, Alias= of a leg's asset, the objective element tags and the save's
// Objective constant are rewritten to match.
std::string suffix_leg(LegOut& leg, const std::string& sfx) {
    if (sfx.empty()) return {};
    std::set<std::string> names;
    static const std::regex node_re("\n\t\t\t\t<([A-Za-z_0-9]+) Name=\"([A-Za-z_0-9]+)\"");
    for (const std::string* part : {&leg.before, &leg.after, &leg.done_logic}) {
        const std::string text = "\n" + *part;
        for (std::sregex_iterator it(text.begin(), text.end(), node_re), end; it != end; ++it) {
            names.insert((*it)[2].str());
        }
    }
    for (const char* alias : {"target", "onward", "keepsake", "searchmark", "inspectmark", "brawlers", "helper", "holderHousehold", "counsel", "alt", "warn"}) {
        names.insert(alias);
    }
    // A seek's clue-holders' assets, clue1, clue2... (one each, so they are not a fixed list).
    static const std::regex clue_re("<SoulAsset Name=\"(clue[0-9]+)\"");
    for (std::sregex_iterator it(leg.assets_a.begin(), leg.assets_a.end(), clue_re), end; it != end; ++it) {
        names.insert((*it)[1].str());
    }
    std::vector<std::string> objectives = {"fetch", kReturnObjective, kOnwardObjective, kArrangedObjective, kHelperObjective, kCounselObjective, kAltObjective, kYaraObjective, kWarnObjective};
    static const std::regex objective_re("<Objective TypeT=\"[^\"]*\" Name=\"([A-Za-z_0-9]+)\"");
    for (std::sregex_iterator it(leg.objectives.begin(), leg.objectives.end(), objective_re), end; it != end; ++it) {
        if (std::find(objectives.begin(), objectives.end(), (*it)[1].str()) == objectives.end()) {
            objectives.push_back((*it)[1].str());
        }
    }
    auto rewrite = [&](std::string& text) {
        for (const std::string& name : names) {
            text = replace_all(text, "Name=\"" + name + "\"", "Name=\"" + name + sfx + "\"");
            text = replace_all(text, "Alias=\"" + name + "\"", "Alias=\"" + name + sfx + "\"");
            // The EnumLog's Marker names an asset alias too: left bare, a follower's
            // "Deliver the letter" marker sat on the head's holder (notes.md, 9 Oct
            // 2026 -- In the Stocks, Father Adam's letter marked on Paul Schmidt).
            text = replace_all(text, "Marker=\"" + name + "\"", "Marker=\"" + name + sfx + "\"");
            text = replace_all(text, "From=\"" + name + ".", "From=\"" + name + sfx + ".");
        }
        for (const std::string& name : objectives) {
            text = replace_all(text, "<" + name + " Name=\"", "<" + name + sfx + " Name=\"");
            text = replace_all(text, "</" + name + ">", "</" + name + sfx + ">");
            text = replace_all(text, "Name=\"" + name + "\">", "Name=\"" + name + sfx + "\">");
            // An optional objective's Name is followed by IsOptional, not the close (the
            // counsel's in a story's second scene: Blind Pride, 18 Nov 2026).
            text = replace_all(text, "Name=\"" + name + "\" IsOptional=", "Name=\"" + name + sfx + "\" IsOptional=");
            text = replace_all(text, "Value=\"" + name + "\"", "Value=\"" + name + sfx + "\"");
        }
    };
    for (std::string* part : {&leg.before, &leg.after, &leg.done_logic, &leg.assets_a, &leg.assets_b, &leg.objectives}) {
        rewrite(*part);
    }
    for (std::string& edge : leg.done_edges) {
        for (const std::string& name : names) {
            if (edge.compare(0, name.size() + 1, name + ".") == 0) edge = name + sfx + edge.substr(name.size());
        }
    }
    for (std::string& edge : leg.trigger_out_edges) {
        for (const std::string& name : names) {
            if (edge.compare(0, name.size() + 1, name + ".") == 0) edge = name + sfx + edge.substr(name.size());
        }
    }
    for (std::string& src : leg.row_completes) {
        for (const std::string& name : names) {
            if (src.compare(0, name.size() + 1, name + ".") == 0) src = name + sfx + src.substr(name.size());
        }
    }
    for (auto& way : leg.way_completes) {
        for (const std::string& name : names) {
            if (way.first.compare(0, name.size() + 1, name + ".") == 0) way.first = name + sfx + way.first.substr(name.size());
        }
    }
    for (std::string& src : leg.fail_sources) {
        for (const std::string& name : names) {
            if (src.compare(0, name.size() + 1, name + ".") == 0) src = name + sfx + src.substr(name.size());
        }
    }
    return sfx;
}

}  // namespace

std::string emit_quest(const std::string& modid, const Quest& quest) {
    return emit_quest(modid, QuestRun{{&quest}}, {});
}

std::string emit_quest(const std::string& modid,
                       const QuestRun& run,
                       const std::vector<Quest>& all_quests) {
    if (run.legs.empty()) throw std::runtime_error("a run with no scenes");
    const Quest& head = *run.legs.front();
    const bool multi = run.legs.size() > 1;
    const std::string node = quest_node(head.id);
    auto t = [](int n) { return std::string(static_cast<std::size_t>(n), '\t'); };
    auto key = [&](const char* field) { return xml_escape(quest_key(modid, head.id, field)); };

    // Each scene's share, then its names suffixed for its place in the run (the head's
    // are bare, so a save with the head under way reads on).
    std::vector<LegOut> legs;
    for (std::size_t i = 0; i < run.legs.size(); ++i) {
        const Quest& leg = *run.legs[i];
        LegCtx ctx;
        ctx.multi = multi;
        ctx.holder_next = all_quests.empty() ? nullptr : find_holder_lead_next(leg, all_quests);
        std::vector<const Quest*> followers;
        for (const Quest* other : run.legs) {
            if (other->after_quest_id == leg.id) followers.push_back(other);
        }
        ctx.leads_on = [followers](const std::string& how) {
            for (const Quest* f : followers) {
                if (port_leads_on(how, f->after_how)) return true;
            }
            return false;
        };
        for (const Quest* f : followers) ctx.follower_accepts.push_back(quest_port({f->id, "accept", 0}));
        legs.push_back(emit_leg(modid, leg, ctx));
        suffix_leg(legs.back(), i == 0 ? "" : "_" + std::to_string(i + 1));
    }

    std::string s = skald_header(modid);
    // Micro is the type the shipped fetch-and-return errands carry (U02 Hříšná duše,
    // U304 Starý mnich), and the journal groups them under the same heading. No
    // Difficulty or ProductionCode: both are editor bookkeeping.
    s += t(2) + "<Quest Name=\"" + node + "\" Type=\"Micro\">\r\n";
    // The moments the dialogue reports: the errand taken up, and it paid off -- once
    // plainly, and once for each way the journal has its own line for. Everything the
    // quest does follows from one state driven by them, which is the shape of
    // poustevnik_a_vdova.xml with the middle taken out. A run of several scenes has each
    // scene's ports, named as the talk names them.
    s += t(3) + "<Ports>\r\n";
    for (const LegOut& leg : legs) {
        for (const std::string& port : leg.in_ports) {
            s += t(4) + "<Port Name=\"" + port + "\" Direction=\"In\" Type=\"trigger\" />\r\n";
        }
    }
    // The giver's map marker (below) is up while the errand can be taken: for a scene's
    // link that is only once the favour before it is done, and done a way the link
    // follows, which the favour before says on these Out ports and the project wires to
    // this In port. `done_truth` is the Lua's "truth": any ending that is not one of the
    // four the giver was lied to, kept from, left quiet about or outlived.
    if (head.is_link()) {
        s += t(4) + "<Port Name=\"before_open\" Direction=\"In\" Type=\"bool\" />\r\n";
    }
    for (const LegOut& leg : legs) {
        for (const std::string& port : leg.out_ports) {
            s += t(4) + "<Port Name=\"" + port + "\" Direction=\"Out\" Type=\"bool\" />\r\n";
        }
        for (const std::string& port : leg.trigger_out_ports) {
            s += t(4) + "<Port Name=\"" + port + "\" Direction=\"Out\" Type=\"trigger\" />\r\n";
        }
    }
    s += t(3) + "</Ports>\r\n";
    // The holder's dialogue is this quest's own definition, listed here the way a
    // shipped quest lists the dialogues under it, and resolved against this file's
    // folder.
    std::string definitions;
    for (const LegOut& leg : legs) definitions += leg.definitions;
    if (!definitions.empty()) {
        s += t(3) + "<Definitions>\r\n" + definitions + t(3) + "</Definitions>\r\n";
    }
    s += t(3) + "<Nodes>\r\n";
    // wh::questmodule::QuestProgress is the state the journal reads. SetActive puts the
    // quest in the book, SetDone completes it, SetFailed fails it -- the three ends the
    // shipped micro quests wire, in the same names.
    // RequiredForOutput on the quest's state and objective nodes as the shipped files have
    // it (sedmStatecnych.xml's questProgress, poustevnik_a_vdova.xml's questState and
    // objectiveVisual5): the Level the quest sits in (Quest::level; a run's legs share a
    // giver, so one level).
    const std::string rfo = " RequiredForOutput=\"" + xml_escape(head.level) + "\"";
    s += t(4) + "<State Name=\"questState\"" + rfo + " TypeT=\"wh::questmodule::QuestProgress\">\r\n";
    s += t(5) + "<Edge From=\"" + legs.front().in_ports.front() + "\" To=\"SetActive\" />\r\n";
    // A duel taken up at an earlier scene's door (npcdb.hpp duel_quest_id; bugs.txt 23 Nov
    // 2026): the Lua's door token (QuestDoorDuel) sets it Active as the talk's accept
    // would, through the doorAccepted trigger below. A duel of one scene only: a run's leg
    // has no port of its own for a token to stand in for.
    const bool door = head.is_duel() && !multi;
    if (door) s += t(5) + "<Edge From=\"doorAccepted.OnAcquire\" To=\"SetActive\" />\r\n";
    // `onward` is a beat in the middle (the giver told and paid, Henry sent on), not an
    // end: the quest stays Active until the word is said where it is going. In a run, a
    // hand-in whose ending leads on to another scene is not an end either: the run is
    // done at the hand-in no scene follows (stages.md).
    for (std::size_t i = 0; i < legs.size(); ++i) {
        const Quest& leg = *run.legs[i];
        std::vector<const Quest*> followers;
        for (const Quest* other : run.legs) {
            if (other->after_quest_id == leg.id) followers.push_back(other);
        }
        auto leads_on = [&](const std::string& how) {
            for (const Quest* f : followers) {
                if (port_leads_on(how, f->after_how)) return true;
            }
            return false;
        };
        for (const std::string& command : quest_commands(leg)) {
            if (command == "accept" || command == "onward" || command == "abandon") continue;
            const std::string how = command == "complete" ? "" : command.substr(std::string("complete_").size());
            if (leads_on(how)) continue;
            s += t(5) + "<Edge From=\"" + (multi ? quest_port({leg.id, command, 0}) : command) + "\" To=\"SetDone\" />\r\n";
        }
        // And the Talk rows that are the leg's plain complete (LegOut::row_completes).
        if (!leads_on("")) {
            for (const std::string& src : legs[i].row_completes) {
                s += t(5) + "<Edge From=\"" + src + "\" To=\"SetDone\" />\r\n";
            }
        }
        // And the triggers that end it a way of their own (LegOut::way_completes).
        for (const auto& way : legs[i].way_completes) {
            if (!leads_on(way.second)) s += t(5) + "<Edge From=\"" + way.first + "\" To=\"SetDone\" />\r\n";
        }
    }
    // Given up to any giver's face: the quest (a run's whole story) fails in the book, and
    // everything that follows OnFailed (the welcome, a leg's "on", the return) closes.
    for (std::size_t i = 0; i < legs.size(); ++i) {
        s += t(5) + "<Edge From=\"" + (multi ? quest_port({run.legs[i]->id, "abandon", 0}) : std::string("abandon")) +
             "\" To=\"SetFailed\" />\r\n";
        // And to the one asked's face (LegOut::fail_sources).
        for (const std::string& src : legs[i].fail_sources) {
            s += t(5) + "<Edge From=\"" + src + "\" To=\"SetFailed\" />\r\n";
        }
    }
    s += t(5) + "<Edge From=\"giverDeath.OnDeath\" To=\"SetFailed\" />\r\n";
    s += t(4) + "</State>\r\n";
    if (multi) {
        for (const LegOut& leg : legs) s += leg.before + leg.after;
    } else {
        s += legs.front().before;
    }
    // Only watched while the quest is Active: a giver who dies before Henry ever
    // heard of the errand fails nothing, and one who dies after it is paid is not a
    // failure either.
    s += t(4) + "<SoulDeathTrigger Name=\"giverDeath\">\r\n";
    s += t(5) + "<Asset Name=\"Souls\" Alias=\"giver\" />\r\n";
    s += t(5) + "<Edge From=\"questState.Active\" To=\"IsActive\" />\r\n";
    s += t(4) + "</SoulDeathTrigger>\r\n";
    // The giver's house open to Henry (head.welcome): from the moment the errand is taken
    // up, and for good after it is done -- a man who carried her husband's flowers is not
    // a stranger at her door the next day -- the household's souls carry the game's own
    // "the player is expected" context, which is how the shipped quests open a house to
    // him (utils/crime/trespass/expectedeffect: the preset, and the extended context that
    // keeps it until he has left the private area; 248 uses in the Final graphs). Only
    // the household, not the rooms: a TriggerArea reaches a quest through the level's own
    // Link rows, which a mod cannot write, so an AreaLabelEffect "public" is not open to
    // us. Off again if the errand fails -- the giver dead, the house someone else's.
    const bool welcome = head.welcome && !head.welcome_guids.empty();
    if (welcome) {
        s += t(4) + "<State Name=\"welcome\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"questState.OnActive\" To=\"SetTrue\" />\r\n";
        s += t(5) + "<Edge From=\"questState.OnFailed\" To=\"SetFalse\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<SetEntityContextPreset Name=\"welcomePreset\">\r\n";
        s += t(5) + "<Constant Name=\"Preset\" Value=\"" + std::string(kWelcomePreset) + "\" />\r\n";
        s += t(5) + "<Asset Name=\"Souls\" Alias=\"household\" />\r\n";
        s += t(5) + "<Edge From=\"welcome.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</SetEntityContextPreset>\r\n";
        s += t(4) + "<SetEntityContext Name=\"welcomeExtended\">\r\n";
        s += t(5) + "<Constant Name=\"Context\" Value=\"" + std::string(kWelcomeExtended) + "\" />\r\n";
        s += t(5) + "<Asset Name=\"Souls\" Alias=\"household\" />\r\n";
        s += t(5) + "<Edge From=\"welcome.State\" To=\"IsActive\" />\r\n";
        s += t(4) + "</SetEntityContext>\r\n";
    }
    // The giver's day before the errand (head.routine; behaviors.md §4.6): until Henry
    // takes it up, the scheduler tag is on, which in the level's scheduler override
    // (scripts/build_scheduler.py) turns her work link into the one to the wrapper
    // hub with that behaviour for her work hours -- Joan weeping on the farm bench from
    // ten to seven instead of the yard -- and moves her way to work to a home-hub link
    // dead under the tag. The accept is what gives her hope: the tag goes off with it
    // (questState leaves None), the bench link is HaltOnInvalid and drops her at once,
    // and she is at her chores again; done or failed keep it off. The shape is svatyne's
    // `questProgress_svatyne.None -> IsActive` (painterForcedStanding). Beside it the
    // game's own "don't comment on the player" preset on her over the same span, so the one
    // on the bench does not look up with "At your service, sir" -- the double tried before
    // this did exactly that (§8.7) -- nor "What a good doggy" at Mutt (notes.md 8 Oct 2026;
    // the greeting context alone left the dog bark, which is its own reaction). Note that
    // only the graph moves questState: a QuestCommand from Lua alone moves the store, so a
    // routine is tested through her menu.
    if (!head.routine.empty()) {
        s += t(4) + "<SchedulerLinkActivation Name=\"routineLink\">\r\n";
        s += t(5) + "<Constant Name=\"LinkTag\" Value=\"" + xml_escape(routine_tag(modid, head.id)) + "\" />\r\n";
        s += t(5) + "<Edge From=\"questState.None\" To=\"IsActive\" />\r\n";
        s += t(4) + "</SchedulerLinkActivation>\r\n";
        s += t(4) + "<SetEntityContextPreset Name=\"routineQuiet\">\r\n";
        s += t(5) + "<Constant Name=\"Preset\" Value=\"" + std::string(kRoutineQuiet) + "\" />\r\n";
        s += t(5) + "<Asset Name=\"Souls\" Alias=\"giver\" />\r\n";
        s += t(5) + "<Edge From=\"questState.None\" To=\"IsActive\" />\r\n";
        s += t(4) + "</SetEntityContextPreset>\r\n";
    }
    if (!multi) s += legs.front().after;
    // The giver on the map while the errand can be taken up, with the marker the shipped
    // quests put on theirs (ShowMapMarker, MarkerType QuestGiver, as kovar.xml and
    // certiNaTroskach.xml do; the utils QuestProgressExpanded module is the same node
    // behind its SetAvailable). Up while the quest is None -- not yet taken, not failed --
    // and, for a scene's link, while the favour before it is done the way the link wants;
    // gone the moment the errand is accepted, when the objective's own marker takes over.
    // Asked for in the notes of 4 Oct 2026: every giver on the map like the game's own.
    // And only in her day where one is written (hail_hours; notes.md 25 Oct 2026: "only
    // active when she's in her daytime routine, not sleeping or eating"): a
    // TimeOfDayInterval (klaster_hibernate_mode.xml's shape, Constants `8h`/`20h`, live
    // while the quest is None) sets and clears a bool State the marker's And reads, as the
    // Lua's WatchHail reads the same hours (HourIn) before shouting.
    std::string marker_on = head.is_link() ? "giverMarkerOn.bool" : "questState.None";
    if (head.is_link()) {
        // The link told open either way (bugs.txt 19 Nov 2026: Holy Jest done and no marker
        // on Father Dominic for the scenes that follow it): the Level's before_open port
        // from the favour before's done ports, or the mod's own token (link_open_class),
        // made once by WatchGiver when the store has that favour done the way the link
        // follows -- the mod's word does not ride on a bool crossing two quest nodes in the
        // Level, which no probe has yet seen do so.
        s += t(4) + "<ObjectProperties Name=\"linkPlayerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
        s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
        s += t(4) + "</ObjectProperties>\r\n";
        s += t(4) + "<Function Name=\"linkOpenClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                    "DeclaringType=\"wh::entitymodule\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(link_open_class(head)) + "\" />\r\n";
        s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
        s += t(4) + "</Function>\r\n";
        s += t(4) + "<ItemDescriptorTrigger Name=\"linkOpened\">\r\n";
        s += t(5) + "<Edge From=\"linkOpenClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
        s += t(5) + "<Edge From=\"linkPlayerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"questState.None\" To=\"IsActive\" />\r\n";
        s += t(4) + "</ItemDescriptorTrigger>\r\n";
        s += t(4) + "<State Name=\"linkOpen\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"linkOpened.OnAcquire\" To=\"SetTrue\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<Function Name=\"giverMarkerLink\" MethodName=\"math::boolean::Or\" DeclaringType=\"math::boolean\">\r\n";
        s += t(5) + "<Edge From=\"before_open\" To=\"A\" />\r\n";
        s += t(5) + "<Edge From=\"linkOpen.State\" To=\"B\" />\r\n";
        s += t(4) + "</Function>\r\n";
        s += t(4) + "<Function Name=\"giverMarkerOn\" MethodName=\"math::boolean::And\" DeclaringType=\"math::boolean\">\r\n";
        s += t(5) + "<Edge From=\"questState.None\" To=\"A\" />\r\n";
        s += t(5) + "<Edge From=\"giverMarkerLink.bool\" To=\"B\" />\r\n";
        s += t(4) + "</Function>\r\n";
    }
    // The duel's door token (door_accept_class; questState above): watched for while the
    // quest is None, the link's trigger's shape.
    if (door) {
        s += t(4) + "<ObjectProperties Name=\"doorPlayerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
        s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
        s += t(4) + "</ObjectProperties>\r\n";
        s += t(4) + "<Function Name=\"doorClass\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                    "DeclaringType=\"wh::entitymodule\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(door_accept_class(head)) + "\" />\r\n";
        s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
        s += t(4) + "</Function>\r\n";
        s += t(4) + "<ItemDescriptorTrigger Name=\"doorAccepted\">\r\n";
        s += t(5) + "<Edge From=\"doorClass.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
        s += t(5) + "<Edge From=\"doorPlayerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"questState.None\" To=\"IsActive\" />\r\n";
        s += t(4) + "</ItemDescriptorTrigger>\r\n";
    }
    if (head.has_hail_hours()) {
        s += t(4) + "<TimeOfDayInterval Name=\"giverDayInterval\">\r\n";
        s += t(5) + "<Constant Name=\"TimeOfDayStart\" Value=\"" + std::to_string(head.hail_hour_from) + "h\" />\r\n";
        s += t(5) + "<Constant Name=\"TimeOfDayEnd\" Value=\"" + std::to_string(head.hail_hour_to) + "h\" />\r\n";
        s += t(5) + "<Edge From=\"questState.None\" To=\"IsActive\" />\r\n";
        s += t(4) + "</TimeOfDayInterval>\r\n";
        s += t(4) + "<State Name=\"giverDay\" TypeT=\"bool\">\r\n";
        s += t(5) + "<Edge From=\"giverDayInterval.OnIntervalStarted\" To=\"SetTrue\" />\r\n";
        s += t(5) + "<Edge From=\"giverDayInterval.OnIntervalEnded\" To=\"SetFalse\" />\r\n";
        s += t(4) + "</State>\r\n";
        s += t(4) + "<Function Name=\"giverMarkerDay\" MethodName=\"math::boolean::And\" DeclaringType=\"math::boolean\">\r\n";
        s += t(5) + "<Edge From=\"" + marker_on + "\" To=\"A\" />\r\n";
        s += t(5) + "<Edge From=\"giverDay.State\" To=\"B\" />\r\n";
        s += t(4) + "</Function>\r\n";
        marker_on = "giverMarkerDay.bool";
    }
    // And off while he stands where Henry may not go (bugs.txt 7 Nov 2026, "Shield off when
    // in trespassing space"; emit.hpp giver_closed_class): the Lua's WatchGiver reads the
    // trespass labels under him each tick and on a change makes one token, closed or open,
    // for the two triggers here; the giverHidden state they set and clear is ANDed against
    // the marker, the shape of the street night's markShown/markHidden on the holder. Live
    // while the quest is None, as the marker is; a state saved mid-hide is read back with
    // the quest and the Lua's store agrees with it (WatchGiver's `giverHidden`), so a load
    // puts no second token where the map already agrees. The player's soul is named for
    // the triggers' Inventory (assets, below: wants_player).
    s += t(4) + "<ObjectProperties Name=\"giverPlayerSoul\" DeclaringType=\"wh::rpgmodule::I_Soul\">\r\n";
    s += t(5) + "<Asset Name=\"I_Soul\" Alias=\"player\" />\r\n";
    s += t(4) + "</ObjectProperties>\r\n";
    for (int i = 0; i < 2; ++i) {
        const std::string which = i == 0 ? "giverClosed" : "giverOpen";
        const std::string cls = i == 0 ? giver_closed_class(head) : giver_open_class(head);
        s += t(4) + "<Function Name=\"" + which + "Class\" MethodName=\"wh::entitymodule::CreateItemClassDescriptor\" "
                    "DeclaringType=\"wh::entitymodule\">\r\n";
        s += t(5) + "<Constant Name=\"ItemClass\" Value=\"" + xml_escape(cls) + "\" />\r\n";
        s += t(5) + "<Constant Name=\"Amount\" Value=\"1\" />\r\n";
        s += t(4) + "</Function>\r\n";
        s += t(4) + "<ItemDescriptorTrigger Name=\"" + which + "\">\r\n";
        s += t(5) + "<Edge From=\"" + which + "Class.ItemDescriptor\" To=\"ItemDescriptor\" />\r\n";
        s += t(5) + "<Edge From=\"giverPlayerSoul.Inventory\" To=\"Inventory\" />\r\n";
        s += t(5) + "<Edge From=\"questState.None\" To=\"IsActive\" />\r\n";
        s += t(4) + "</ItemDescriptorTrigger>\r\n";
    }
    s += t(4) + "<State Name=\"giverHidden\" TypeT=\"bool\">\r\n";
    s += t(5) + "<Edge From=\"giverClosed.OnAcquire\" To=\"SetTrue\" />\r\n";
    s += t(5) + "<Edge From=\"giverOpen.OnAcquire\" To=\"SetFalse\" />\r\n";
    s += t(4) + "</State>\r\n";
    s += t(4) + "<Function Name=\"giverShown\" MethodName=\"math::boolean::Not\" DeclaringType=\"math::boolean\">\r\n";
    s += t(5) + "<Edge From=\"giverHidden.State\" To=\"Value\" />\r\n";
    s += t(4) + "</Function>\r\n";
    s += t(4) + "<Function Name=\"giverMarkerOpen\" MethodName=\"math::boolean::And\" DeclaringType=\"math::boolean\">\r\n";
    s += t(5) + "<Edge From=\"" + marker_on + "\" To=\"A\" />\r\n";
    s += t(5) + "<Edge From=\"giverShown.bool\" To=\"B\" />\r\n";
    s += t(4) + "</Function>\r\n";
    marker_on = "giverMarkerOpen.bool";
    s += t(4) + "<ShowMapMarker Name=\"giverMarker\">\r\n";
    s += t(5) + "<Asset Name=\"MarkerObject\" Alias=\"giver\" />\r\n";
    s += t(5) + "<Constant Name=\"MarkerType\" Value=\"QuestGiver\" />\r\n";
    s += t(5) + "<Edge From=\"" + marker_on + "\" To=\"IsActive\" />\r\n";
    s += t(4) + "</ShowMapMarker>\r\n";
    for (const LegOut& leg : legs) s += leg.done_logic;
    s += t(4) + "<Output Name=\"Output\">\r\n";
    s += t(5) + "<Edge From=\"questState.State\" To=\"Progress\" />\r\n";
    for (const LegOut& leg : legs) {
        for (const std::string& edge : leg.done_edges) {
            const std::size_t space = edge.find(' ');
            s += t(5) + "<Edge From=\"" + edge.substr(0, space) + "\" To=\"" + edge.substr(space + 1) + "\" />\r\n";
        }
        for (const std::string& edge : leg.trigger_out_edges) {
            const std::size_t space = edge.find(' ');
            s += t(5) + "<Edge From=\"" + edge.substr(0, space) + "\" To=\"" + edge.substr(space + 1) + "\" />\r\n";
        }
    }
    s += t(4) + "</Output>\r\n";
    s += t(3) + "</Nodes>\r\n";
    // The objective's own state type, one enumeration per journal line above. The
    // shipped quests declare theirs the same way, between the nodes and the assets.
    s += t(3) + "<Types>\r\n";
    for (std::size_t i = 0; i < legs.size(); ++i) {
        s += t(4) + "<Type TypeName=\"" + xml_escape(objective_type(run.legs[i]->id)) + "\">\r\n";
        s += legs[i].types;
        s += t(4) + "</Type>\r\n";
        s += legs[i].extra_types;
    }
    s += t(3) + "</Types>\r\n";
    // SharedSoulGuids is soul.xml's soul_id, which is the key npcs.sqlite is built on.
    s += t(3) + "<Assets>\r\n";
    s += t(4) + "<SoulAsset Name=\"giver\" SharedSoulGuids=\"" + xml_escape(head.giver_guid) +
         "\" />\r\n";
    // The player's soul, as every shipped graph names it (Haste.xml, Barbora.xml). Every
    // ItemDescriptorTrigger on Henry's pocket needs it: the find's went without for a day
    // (6 Oct 2026) and its playerSoul.Inventory watched nothing -- no "n/5", no Gathered,
    // no "Return to Joan" -- while the same trigger on the pray and ambush tokens, whose
    // kinds name the asset, fired. Four in-game passes bisected everything else first.
    // Since the giver's marker gate (giverClosed / giverOpen, above) every run has one.
    bool wants_player = true;
    for (const LegOut& leg : legs) {
        s += leg.assets_a;
        wants_player = wants_player || leg.wants_player;
    }
    if (wants_player) {
        s += t(4) + "<SoulAsset Name=\"player\" SharedSoulGuids=\"" + std::string(kPlayerSoulGuid) + "\" />\r\n";
    }
    for (const LegOut& leg : legs) s += leg.assets_b;
    // The giver's household (welcome, above): the giver and everyone who sleeps under the
    // same roof, several guids to the one asset as the brawlers are.
    if (welcome) {
        std::string guids;
        for (const std::string& g : head.welcome_guids) {
            if (!guids.empty()) guids += ' ';
            guids += g;
        }
        s += t(4) + "<SoulAsset Name=\"household\" SharedSoulGuids=\"" + xml_escape(guids) + "\" />\r\n";
    }
    s += t(3) + "</Assets>\r\n";
    // Text is the designer's name for the graph; QuestName and QuestDescription are
    // what the journal shows. All three carry the words too, since every shipped file
    // does, but it is the StringName that the game reads.
    s += t(3) + "<Text StringName=\"" + key("title") + "\" Text=\"" + xml_escape(head.name) +
         "\" />\r\n";
    // The action prompts the graph names (the hail's "Look at <giver>"), where the shipped
    // quests keep theirs: between the Text and the QuestName (morovyOblek.xml).
    std::string elements;
    for (const LegOut& leg : legs) elements += leg.elements;
    if (!elements.empty()) s += t(3) + "<Elements>\r\n" + elements + t(3) + "</Elements>\r\n";
    s += t(3) + "<QuestName StringName=\"" + key("name") + "\" Text=\"" + xml_escape(head.name) +
         "\" />\r\n";
    s += t(3) + "<QuestDescription StringName=\"" + key("description") + "\" Text=\"" +
         xml_escape(head.description) + "\" />\r\n";
    // Marker on the holder while the objective is open, which is the map pin that
    s += t(3) + "<Objectives>\r\n";
    for (const LegOut& leg : legs) s += leg.objectives;
    s += t(3) + "</Objectives>\r\n";
    s += t(2) + "</Quest>\r\n";
    s += "\t</Skald>\r\n";
    s += "</Database>\r\n";
    return s;
}


}  // namespace kcd2
