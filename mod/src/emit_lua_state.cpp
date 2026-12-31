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
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace kcd2 {

namespace detail {

// The store that rides in the save, the hooks that carry it there and back, and the
// autopilot that lets a run of the game be driven from a file with nobody at the keyboard.
// See data/kcd2/state-design/plan.md; this is its section 2 (the spike) and the skeleton of
// its section 3 (the store).
std::string state_lua(const std::string& g) {
    std::string s;
    s += "-- ---------------------------------------------------------------------------\n";
    s += "-- The store: what the save remembers on this mod's account.\n";
    s += "--\n";
    s += "-- One versioned table under one key of the player's save table. The player entity\n";
    s += "-- is the host because it is always there; an NPC's script table is streamed out\n";
    s += "-- with the NPC. Everything that changes during play and that the app or the mod\n";
    s += "-- wants back after a load goes in here and nowhere else -- never a file beside the\n";
    s += "-- saves, which is keyed to the machine and not to the world the player is in.\n";
    s += g + ".stateVersion = 1\n";
    s += "function " + g + ".FreshState()\n";
    // known: who Henry has heard of without meeting -- the people an NPC named in his
    // hearing, by the token the app sends on @heard (a soul id, or name:<name> for somebody
    // not in the game). The app reads it back off the dump with the souls met, and offers a
    // question about a person only once he could know of them (notes.md 7 Oct 2026).
    // switch: the quests the player has turned on or off at the game's console, by id,
    // over what the generator shipped (QuestOn). Only the ones that differ from it.
    s += "\treturn { version = " + g + ".stateVersion, souls = {}, quests = {}, known = {}, switch = {} }\n";
    s += "end\n";
    // Kept across a hot reload: what has been remembered this run is not thrown away for
    // a new copy of the functions that read it.
    s += g + ".state = " + g + ".state or " + g + ".FreshState()\n";
    s += "\n";
    // A clock for measuring our own part of a save or load. Neither spelling is certain
    // to be bound, so the first that answers is used and a silent zero is the fallback.
    s += "function " + g + ".Now()\n";
    s += "\tlocal ok, t = pcall(function() return System.GetCurrAsyncTime() end)\n";
    s += "\tif ok and type(t) == \"number\" then return t end\n";
    s += "\tok, t = pcall(function() return os.clock() end)\n";
    s += "\tif ok and type(t) == \"number\" then return t end\n";
    s += "\treturn 0\n";
    s += "end\n";
    s += "\n";
    // Text bytes in a table, which is the number the budget is set in. Keys count too,
    // since the serializer writes them.
    s += "function " + g + ".Bytes(v, seen)\n";
    s += "\tseen = seen or {}\n";
    s += "\tlocal t = type(v)\n";
    s += "\tif t == \"string\" then return #v end\n";
    s += "\tif t ~= \"table\" or seen[v] then return 0 end\n";
    s += "\tseen[v] = true\n";
    s += "\tlocal n = 0\n";
    s += "\tfor k, x in pairs(v) do\n";
    s += "\t\tn = n + " + g + ".Bytes(k, seen) + " + g + ".Bytes(x, seen)\n";
    s += "\tend\n";
    s += "\treturn n\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Tally(t)\n";
    s += "\tlocal n = 0\n";
    s += "\tif type(t) == \"table\" then for _ in pairs(t) do n = n + 1 end end\n";
    s += "\treturn n\n";
    s += "end\n";
    s += "\n";
    // Called from the wrapped Player.OnSave (the hook the shipped build actually calls;
    // OnSaveAI never fires, see the state-design plan). The whole store goes on the table
    // by reference; the engine serializes it after this returns, so the milliseconds
    // logged here are ours alone (0.3 ms at 100 MB) and the engine's part is measured
    // from outside, by the autopilot, as the gap to the .whs appearing (under 2 s).
    // Two rules the engine imposes on what goes on the table, both measured on the Windows laptop: no
    // string of 65,536 bytes or more (the save writes and then will not load), which is
    // what stateChunk and Chunk() below are for; and numbers are 32-bit floats, exact
    // only below 2^24.
    s += "function " + g + ".OnSave(save, via)\n";
    s += "\tlocal t0 = " + g + ".Now()\n";
    s += "\tsave.moonshine = " + g + ".state\n";
    s += "\tlocal bytes = string.format(\"%d\", " + g + ".Bytes(" + g + ".state))\n";
    s += "\t" + g + ".Log(\"BRIDGE state saved via \" .. tostring(via) .. \" version=\" .. tostring(" + g + ".state.version) ..\n";
    s += "\t\t\" souls=\" .. " + g + ".Tally(" + g + ".state.souls) .. \" bytes=\" .. bytes ..\n";
    s += "\t\t\" ms=\" .. string.format(\"%.1f\", (" + g + ".Now() - t0) * 1000))\n";
    s += "end\n";
    s += "\n";
    // Called from the wrapped Player.OnLoad. A load is the player changing worlds, so the
    // store is replaced, not merged: whatever was in memory belonged to the save before.
    // Nothing under the key -- a save from before the mod, or a new game -- is a fresh
    // store; but note the engine does not call OnLoad at all for a save with nothing of
    // ours in it, so the reset for that case has to happen when the world arrives
    // (OnInit, which fires before OnLoad on every load measured). A store from a newer
    // mod is kept as it is and said so; rewriting it would be the older mod destroying
    // what the newer one knew.
    s += g + ".worldHooks = {}\n";
    s += "function " + g + ".OnWorld(via, entity)\n";
    // A conversation the load came down over (the player loading from the pause menu
    // mid-talk) is over: the dialogue session went with the old world, and the pump's
    // timer was wiped with it, so nothing of ours would ever close it -- `active` stayed
    // up, every Begin after it returned at once (no Talk on anyone), and the caption
    // element kept the last line (bugs.txt 21 Nov 2026: Father Adam's greeting stayed
    // on the screen after an earlier save was loaded). Left here, before the store is
    // reset, so the ending is written into the store that is about to go, not the new one.
    // Only on the hooks a load fires: OnWorld also comes round from the player's OnTimer
    // and OnSpawn, which are no world change (the timer fires five seconds into a run,
    // conversation or not).
    s += "\tif " + g + ".active and (via == \"OnInit\" or via == \"OnLoad\" or via == \"OnLoadAI\") then\n";
    s += "\t\tpcall(" + g + ".Leave, \"a world arrived over the conversation\")\n";
    s += "\tend\n";
    // Every time, not once: a load is the player changing worlds, and the engine does not
    // call OnLoad for a save that has nothing of ours, so this is the only reset that
    // save gets. OnLoad, when it comes, replaces the fresh store with what was saved.
    // On OnLoad as well as OnInit: the first load of a run fires both, but a load made
    // from the pause menu with the game already up fires OnLoad alone (kcd.log, 21 Nov
    // 2026: "a world is arriving" once a run, "loaded via OnLoad" at every load), and
    // without the reset the watch read the new world's first tick as a jump from where
    // Henry stood in the old one and held its hails for the travel grace (bugs.txt 21
    // Nov 2026: Benesh did not hail). The fresh store OnLoad makes here is replaced by
    // the saved one a moment later, so it costs nothing.
    s += "\tif via == \"OnInit\" or via == \"OnLoad\" then\n";
    // A yard's cut (Black) is the last world's: the screen lit, whatever the record says,
    // since the parameter cannot be read back and a save made in the dark would stay so.
    s += "\t\tpcall(" + g + ".Black, false, \"a world arrived\", true)\n";
    s += "\t\t" + g + ".state = " + g + ".FreshState()\n";
    s += "\t\t" + g + ".stateSoul = nil\n";
    // The world's entities are new with it: a keepsake scaled in the last one is not
    // scaled in this (ScaleKeepsake).
    s += "\t\t" + g + ".keepsakeScaled = {}\n";
    // And where Henry stood is the last world's (WatchRoad): the new one's first tick is
    // a reading, not a step.
    s += "\t\t" + g + ".travelLast = nil\n";
    s += "\t\t" + g + ".travelGraceAt = nil\n";
    s += "\t\t" + g + ".hailBusyUntil = 0\n";
    s += "\t\t" + g + ".hailSpeaker = nil\n";
    s += "\t\t" + g + ".stallHailed = {}\n";
    // A Talk's caption of ours is the last world's too; the new world's HUD is its own.
    s += "\t\t" + g + ".talkCaption = false\n";
    s += "\t\t" + g + ".voicedTalk = false\n";
    s += "\t\t" + g + ".talkIn = false\n";
    s += "\t\t" + g + ".talkOverSaid = false\n";
    s += "\t\t" + g + ".bakedLineQueue = {}\n";
    s += "\t\t" + g + ".bakedShowing = false\n";
    s += "\t\t" + g + ".bakedLineAt = -10\n";
    s += "\t\t" + g + ".bakedTalkIn = false\n";
    s += "\t\t" + g + ".bakedLipEnt = nil\n";
    s += "\t\t" + g + ".skipLineAt = -1\n";
    // And the roles granted to the last world's souls went with it: a metarole added at
    // run time is not in the save, so every holder of an errand under way is granted
    // theirs again by name from the watch (RegrantRoles), and the once-per-soul memo of
    // the on-sight grant is emptied so that a soul seen before the load is not passed
    // over after it (bugs.txt 21 Nov 2026: no hand-in on Father Adam after a load).
    s += "\t\t" + g + ".holderGranted = {}\n";
    s += "\t\t" + g + ".guardGranted = {}\n";
    s += "\t\t" + g + ".lastLookedGuard = nil\n";
    s += "\t\t" + g + ".regrantLeft = " + g + ".regrantTicks\n";
    s += "\t\tpcall(" + g + ".RaySet, false, \"world\")\n";
    s += "\t\t" + g + ".rayLbDown = false\n";
    s += "\t\t" + g + ".rayListener = nil\n";
    s += "\t\tpcall(" + g + ".StickResetWorld, via)\n";
    s += "\t\t" + g + ".stickListener = nil\n";
    s += "\t\t" + g + ".npcOrders = {}\n";
    s += "\t\t" + g + ".dictateDraft = {}\n";
    s += "\t\t" + g + ".npcOrderSeq = 0\n";
    s += "\t\t" + g + ".playerOrder = nil\n";
    s += "\t\t" + g + ".danceGranted = {}\n";
    s += "\t\t" + g + ".lastDanceCandidate = nil\n";
    s += "\t\t" + g + ".lastMinstrelEnt = nil\n";
    s += "\t\tpcall(" + g + ".StopActiveDance, \"world\")\n";
    s += "\t\tpcall(" + g + ".CleanupAllMinstrels)\n";
    s += "\t\tpcall(" + g + ".CleanupAllButterflies, \"world\")\n";
    s += "\t\tif " + g + ".CleanupAllWildlife ~= nil then pcall(" + g + ".CleanupAllWildlife, \"world\") end\n";
    s += "\t\tpcall(" + g + ".CleanupWorldLadders, true)\n";
    s += "\t\tpcall(" + g + ".ResetDanceGlobals)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE state reset, a world is arriving (\" .. tostring(via) .. \")\")\n";
    s += "\tend\n";
    s += "\tif not " + g + ".worldHooks[via] then\n";
    s += "\t\t" + g + ".worldHooks[via] = true\n";
    s += "\t\t" + g + ".Log(\"BRIDGE state hook \" .. tostring(via) .. \" fired\")\n";
    s += "\t\tif via == \"OnInit\" then\n";
    s += "\t\t\tpcall(" + g + ".PatchRules)\n";
    s += "\t\t\tpcall(" + g + ".MapProbe)\n";
    s += "\t\t\tlocal ok, err = pcall(function() entity:SetTimer(31337, 5000) end)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE state hook entity:SetTimer -> \" .. tostring(ok) .. \" \" .. tostring(err))\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".AutoHeartbeat(via)\n";
    s += "\tif " + g + ".auto ~= nil and " + g + ".auto.awaitLoad then\n";
    s += "\t\t" + g + ".auto.awaitLoad = false\n";
    s += "\t\t" + g + ".auto.keyLoad = false\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto \" .. tostring(via) .. \" fired, a world is arriving\")\n";
    s += "\t\t" + g + ".AutoAfter(2000)\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".AutoArmNudge, entity)\n";
    // The loop armed here is in doubt until it ticks (WatchArm): a load wipes it.
    // Arm dedicated entity timer 31338 (separate from 31337 / AutoHeartbeat) so empty indoor
    // rooms with no NPCs in view still wake WatchArm and Console within 2.5s of save load.
    s += "\tif via == \"OnInit\" or via == \"OnReset\" or via == \"OnLoad\" then\n";
    s += "\t\t" + g + ".watchDoubt = true\n";
    s += "\t\tif entity ~= nil and entity.SetTimer ~= nil then pcall(function() entity:SetTimer(31338, 2500) end) end\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".WatchArm, via)\n";
    s += "\tpcall(" + g + ".RayArm, entity)\n";
    s += "\tif " + g + ".EnsureActionHook ~= nil then pcall(" + g + ".EnsureActionHook, entity) end\n";
    s += "end\n";
    s += "\n";
    // After a load the engine gives the autopilot no heartbeat of its own until the player
    // does something: no OnUpdate, no GetActions with nobody in view, and the timers armed
    // during loading are wiped. The runs that went on had a Player:OnAction thirty seconds
    // in, which turned out to be a gamepad Steam kept re-reading; when it went to sleep,
    // every run sat at waitloaded until the runner's idle kill. Plain keys do not reach
    // OnAction outside the mod's own actionmaps, so while a script is waiting for a world
    // the F9 map (the typing toggle, which does nothing between conversations) is pointed
    // at the player and switched on, and the runner presses F9 -- one OnAction, one
    // heartbeat -- until the world has been seen; then the map goes back off.
    s += "function " + g + ".AutoArmNudge(entity)\n";
    s += "\tlocal a = " + g + ".auto\n";
    s += "\tif a == nil or a.steps == nil or #a.steps == 0 or a.finished or a.nudgeArmed then return end\n";
    s += "\tif not " + g + ".typingLoaded then return end\n";
    s += "\tlocal who = entity\n";
    s += "\tif who == nil or who.id == nil then who = rawget(_G, \"player\") end\n";
    s += "\tif who == nil or who.id == nil then return end\n";
    s += "\tif ActionMapManager.SetActionListener ~= nil then\n";
    s += "\t\tpcall(function() ActionMapManager.SetActionListener(" + g + ".typingToggleMap, who.id) end)\n";
    s += "\tend\n";
    s += "\tif " + g + ".TypingMap(" + g + ".typingToggleMap, true) then\n";
    s += "\t\ta.nudgeArmed = true\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto F9 armed for the runner's nudge\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".AutoDisarmNudge()\n";
    s += "\tlocal a = " + g + ".auto\n";
    s += "\tif a == nil or not a.nudgeArmed then return end\n";
    s += "\ta.nudgeArmed = false\n";
    s += "\tif not " + g + ".active then " + g + ".TypingMap(" + g + ".typingToggleMap, false) end\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".OnLoad(saved, via)\n";
    s += "\t" + g + ".OnWorld(via)\n";
    s += "\tpcall(" + g + ".CleanupAllDoubles)\n";
    s += "\tpcall(" + g + ".CleanupAllBoneProps)\n";
    s += "\tpcall(" + g + ".CleanupAllStickEntities)\n";
    s += "\tpcall(" + g + ".CleanupAllMinstrels)\n";
    s += "\tpcall(" + g + ".CleanupAllButterflies, \"load\")\n";
    s += "\tif " + g + ".CleanupAllWildlife ~= nil then pcall(" + g + ".CleanupAllWildlife, \"load\") end\n";
    s += "\tpcall(" + g + ".CleanupWorldLadders, true)\n";
    s += "\tpcall(function() if " + g + ".AutopilotCleanup then " + g + ".AutopilotCleanup() end end)\n";
    s += "\t" + g + ".dressed = {}\n";
    s += "\t" + g + ".scrapeDecalsSpawned = {}\n";
    s += "\t" + g + ".chalkDecalsSpawned = {}\n";
    s += "\t" + g + ".cellarChairPatched = {}\n";
    s += "\t" + g + ".cellarDoorOpened = {}\n";
    s += "\t" + g + ".cellarWaiting = {}\n";
    s += "\tfor qid, _ in pairs(" + g + ".quests or {}) do\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal st = System.GetEntityByName(\"mn_spot_trig_\" .. qid)\n";
    s += "\t\t\tif st ~= nil then System.RemoveEntity(st.id) end\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tlocal t0 = " + g + ".Now()\n";
    s += "\tlocal got = nil\n";
    s += "\tif type(saved) == \"table\" then got = saved.moonshine end\n";
    s += "\tif type(got) ~= \"table\" then\n";
    s += "\t\t" + g + ".state = " + g + ".FreshState()\n";
    s += "\t\t" + g + ".Log(\"BRIDGE state loaded via \" .. tostring(via) .. \" none, fresh store\")\n";
    // The app hears the switches on a new game too, so its setting for them can be asserted.
    s += "\t\tpcall(" + g + ".SwitchesLine)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif type(got.version) ~= \"number\" then got.version = 0 end\n";
    s += "\tif type(got.souls) ~= \"table\" then got.souls = {} end\n";
    s += "\tif type(got.quests) ~= \"table\" then got.quests = {} end\n";
    s += "\tif type(got.known) ~= \"table\" then got.known = {} end\n";
    s += "\tif type(got.switch) ~= \"table\" then got.switch = {} end\n";
    s += "\t" + g + ".state = got\n";
    s += "\t" + g + ".Log(\"BRIDGE state loaded via \" .. tostring(via) .. \" version=\" .. got.version ..\n";
    s += "\t\t\" souls=\" .. " + g + ".Tally(got.souls) .. \" bytes=\" .. string.format(\"%d\", " + g + ".Bytes(got)) ..\n";
    s += "\t\t\" ms=\" .. string.format(\"%.1f\", (" + g + ".Now() - t0) * 1000))\n";
    s += "\tif got.version > " + g + ".stateVersion then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE state is from a newer mod (\" .. got.version .. \" > \" ..\n";
    s += "\t\t\t" + g + ".stateVersion .. \"), kept as it is\")\n";
    s += "\tend\n";
    // The holder menus' globals follow the store, not the save's own copy of them.
    s += "\t" + g + ".flagsSynced = false\n";
    s += "\tpcall(" + g + ".QuestFlags)\n";
    s += "\tpcall(" + g + ".SwitchesLine)\n";
    // A find's placed keepsake may not survive the load (behaviors.md §6.1a). `laid`
    // would otherwise stay true and WatchKeepsake would never try again. Cleared here;
    // the watch re-lays when Henry is near and the heart is not in his pocket.
    s += "\tfor id, f in pairs(" + g + ".state.quests or {}) do\n";
    s += "\t\tlocal q = " + g + ".quests[id]\n";
    s += "\t\tif type(f) == \"table\" and q ~= nil and q.kind == \"find\" and q.keepsake ~= nil then\n";
    s += "\t\t\tf.laid = nil\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif type(" + g + ".state.locate) == \"table\" then\n";
    s += "\t\t" + g + ".state.locate.opening = nil\n";
    s += "\t\tif " + g + ".state.locate.shard == nil then " + g + ".state.locate.legacy = true end\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The store's contents (plan.md section 3). Per soul: met, first, last, rev, memory,
    // stats; quest facts at the top level by quest id, because both parties to a quest
    // are told the same facts and the app looks them up by the quest, not the soul.
    // Everything here is Lua the app never sees; what it sees is Dump(), below.
    s += "-- The soul's record, made on first sight. Fields a later version adds are filled in\n";
    s += "-- here too, so a record from an older save is never missing one.\n";
    s += "function " + g + ".Soul(id)\n";
    s += "\tlocal souls = " + g + ".state.souls\n";
    s += "\tlocal soul = souls[id]\n";
    s += "\tif type(soul) ~= \"table\" then\n";
    s += "\t\tsoul = { met = 0, rev = 0, memory = {}, stats = {} }\n";
    s += "\t\tsouls[id] = soul\n";
    s += "\tend\n";
    s += "\tif type(soul.met) ~= \"number\" then soul.met = 0 end\n";
    s += "\tif type(soul.rev) ~= \"number\" then soul.rev = 0 end\n";
    s += "\tif type(soul.memory) ~= \"table\" then soul.memory = {} end\n";
    s += "\tif type(soul.stats) ~= \"table\" then soul.stats = {} end\n";
    s += "\treturn soul\n";
    s += "end\n";
    s += "\n";
    // Calendar.GetWorldTime() is seconds since the game's epoch. Nil when the calendar is
    // not there to ask, which the app reads as an unknown gap rather than a zero one.
    s += "function " + g + ".WorldTime()\n";
    s += "\tlocal ok, t = pcall(function() return Calendar.GetWorldTime() end)\n";
    s += "\tif ok and type(t) == \"number\" then return t end\n";
    s += "\treturn nil\n";
    s += "end\n";
    s += "\n";
    // The game's hour of the day (0..24, fractional), or nil.
    s += "function " + g + ".HourOfDay()\n";
    s += "\tlocal ok, h = pcall(function() return Calendar.GetWorldHourOfDay() end)\n";
    s += "\tif ok and type(h) == \"number\" then return h end\n";
    s += "\treturn nil\n";
    s += "end\n";
    s += "\n";
    // A number for the log: whole seconds, or nil spelled out. %d and not .., since the
    // game's Lua prints large numbers in exponent form.
    s += "function " + g + ".Whole(n)\n";
    s += "\tif type(n) ~= \"number\" then return \"nil\" end\n";
    s += "\treturn string.format(\"%d\", n)\n";
    s += "end\n";
    s += "\n";
    // One entry appended. The 65,535-byte rule is enforced here, on the one road into the
    // memory: a spoken line is never near it and a summary is bounded by the app, so a cut
    // is a fault being contained rather than a thing that happens.
    s += "function " + g + ".StateRemember(id, entry)\n";
    s += "\tif type(entry.s) == \"string\" and #entry.s > " + g + ".stateChunk then\n";
    s += "\t\tentry.s = string.sub(entry.s, 1, " + g + ".stateChunk)\n";
    s += "\tend\n";
    s += "\tlocal soul = " + g + ".Soul(id)\n";
    s += "\tsoul.memory[#soul.memory + 1] = entry\n";
    s += "end\n";
    s += "\n";
    // The facts of a quest, set by the same directives that drive the game's graph, so
    // the two agree. handover is what the holder's own dialogue reports through
    // QuestHolderGave; accept and complete come from the app's directives.
    // Three more are a dispute's: broker, when Henry offers the holder to carry his
    // grievance (the holder menu's own exit script); apologise and refuse_apology, the
    // giver's answer when Henry puts it to him (the app's directives). And how, set at
    // the handover, is which branch won the thing, for the completed log.
    s += "function " + g + ".StateQuest(id, command)\n";
    s += "\tlocal quests = " + g + ".state.quests\n";
    s += "\tlocal facts = quests[id]\n";
    s += "\tif type(facts) ~= \"table\" then facts = {}; quests[id] = facts end\n";
    // The accept's clock reading stays with the first accept: a letter's writer withholds
    // "it is delivered" until the trip could have been made (the app's kLieHours).
    s += "\tif command == \"accept\" then\n";
    s += "\t\tfacts.accepted = true\n";
    s += "\t\tif facts.acceptedAt == nil then facts.acceptedAt = " + g + ".WorldTime() end\n";
    s += "\tend\n";
    // With the clock at the handover (handedAt), for what waits on it: the wedding (WatchWed).
    s += "\tif command == \"handover\" then facts.handed = true\n";
    s += "\t\tif facts.handedAt == nil then facts.handedAt = " + g + ".WorldTime() end\n";
    // An ask with a fall (In the Stocks' Benesh; bugs.txt 20 and 22 Nov 2026): the yes with
    // its condition is the arrangement itself -- Henry is not sent back to tell the giver
    // first -- so the handover sets the morning (the letter A) and the clock the one asked
    // falls at: the fall hour of the next calendar day, so the meeting is never the same
    // day's and the giver's Talk before it is "come back tomorrow" (the app's greet_arranged).
    // Fallen (WatchAsk; the letter F, and x: he is dead) is the ending the giver's Talk
    // completes as.
    s += "\t\tlocal q = " + g + ".quests[id] or {}\n";
    s += "\t\tif q.fall and not facts.arranged then\n";
    s += "\t\t\tfacts.arranged = true\n";
    s += "\t\t\tif facts.fallAt == nil then\n";
    s += "\t\t\t\tlocal hour = " + g + ".HourOfDay() or 12\n";
    s += "\t\t\t\tlocal ahead = (q.fallHour or " + std::to_string(kFallHour) + ") - hour + 24\n";
    s += "\t\t\t\tfacts.fallAt = " + g + ".WorldTime() + ahead * 3600\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // With the game's clock at the hand-in (doneAt), for what waits a day on it: a seek's
    // family leaves the morning after (WatchSeek).
    // (threaten is a pleading deliver's third answer, QuestCommand; killed a duel's man dead
    // in it, WatchDuel, which is the `dead` how.)
    s += "\tif command == \"complete\" or command == \"secret\" or command == \"lie\" or command == \"keep\" or command == \"quiet\"\n";
    s += "\t\t\tor command == \"confess\" or command == \"threaten\" or command == \"killed\" or command == \"unresolved\" then\n";
    s += "\t\tfacts.accepted = true; facts.done = true\n";
    s += "\t\tif command == \"unresolved\" then facts.how = \"unresolved\" end\n";
    s += "\t\tif facts.doneAt == nil then facts.doneAt = " + g + ".WorldTime(); facts.doneHour = " + g + ".HourOfDay() end\n";
    s += "\tend\n";
    s += "\tif command == \"check_failed\" then facts.checksFailed = (facts.checksFailed or 0) + 1 end\n";
    s += "\tif command == \"deliver_bribed\" then facts.deliverBribed = true end\n";
    s += "\tif command == \"inspected\" then facts.inspected = true end\n";
    s += "\tif command == \"inspected1\" then facts.inspected1 = true end\n";
    s += "\tif command == \"inspected2\" then facts.inspected2 = true end\n";
    s += "\tif command == \"inspectlaid\" then facts.inspectLaid = true end\n";
    s += "\tif command == \"denied\" then facts.denied = true end\n";
    s += "\tif command == \"caught\" then facts.caught = true end\n";
    s += "\tif command == \"bribed\" then facts.bribed = true; facts.how = \"bribed\" end\n";
    s += "\tif command == \"watch\" then facts.how = \"watch\" end\n";
    s += "\tif command == \"andrew_stopped\" then facts.arrested = true; facts.andrewGone = true; facts.how = \"watch\" end\n";
    s += "\tif command == \"andrew_escaped\" then facts.escaped = true; facts.andrewGone = true; facts.how = \"escaped\" end\n";
    s += "\tif command == \"silver\" then facts.silverFound = true end\n";
    s += "\tif command == \"silverlaid\" then facts.silverLaid = true end\n";
    s += "\tif command == \"confessed\" then facts.confessed = true end\n";
    s += "\tif command == \"chalk\" then facts.chalkSeen = true end\n";
    s += "\tif command == \"ale\" then facts.aleLaid = true end\n";
    s += "\tif command == \"killed\" then facts.dead = true; facts.how = \"dead\" end\n";
    // Given up to the giver's face (the app's give-up row): over, and the dump says how
    // (:d/abandoned), so the app plans the giver as somebody Henry let down.
    s += "\tif command == \"abandon\" then facts.accepted = true; facts.done = true; facts.how = \"abandoned\"\n";
    s += "\t\tif facts.doneAt == nil then facts.doneAt = " + g + ".WorldTime(); facts.doneHour = " + g + ".HourOfDay() end\n";
    s += "\tend\n";
    s += "\tif command == \"seen\" then facts.seen = true end\n";
    // The one asked's persuasion failed (QuestStage), for the turn's menu rows.
    s += "\tif command == \"refused\" then facts.refused = true end\n";
    // A seek's family gone from the place (the morning after the hand-in, bugs.txt 9 Nov
    // 2026: "Litter should vanish the day after the quest is handed in").
    s += "\tif command == \"gone\" then facts.gone = true end\n";
    // Henry's sighting of her said (WatchSeek), so a load does not have him say it again.
    s += "\tif command == \"spotted\" then facts.spotted = true end\n";
    // A find's arrival at the patch (WatchKeepsake), so the line is said once.
    s += "\tif command == \"arrived\" then facts.arrived = true end\n";
    // A beat's man down, a beat's or a mind's target dead, a pray knelt, a mind's visit made
    // (with the game's clock at the moment, for the next to be due against).
    s += "\tif command == \"beaten\" then facts.beaten = true end\n";
    s += "\tif command == \"target_dead\" then facts.dead = true end\n";
    s += "\tif command == \"prayed\" then facts.prayed = true end\n";
    // A leave's or a return's thing put down at the place, its cue heard from the dark; a
    // return's grave robbed (looted) and its curse laid (cursed, with the clock) and lifted.
    s += "\tif command == \"near\" then facts.near = true end\n";
    s += "\tif command == \"left\" then facts.left = true end\n";
    s += "\tif command == \"heard\" then facts.heard = true end\n";
    s += "\tif command == \"looted\" then facts.looted = true end\n";
    s += "\tif command == \"cursed\" then facts.cursed = true; facts.cursedAt = " + g + ".WorldTime() end\n";
    s += "\tif command == \"cured\" then facts.cursed = false; facts.cursedAt = nil; facts.cured = true end\n";
    // An ambush's directions given and its trap sprung (a duel's spring is the same word);
    // a duel's man cowed (WatchDuel; the letter Y).
    s += "\tif command == \"directed\" then facts.directed = true end\n";
    s += "\tif command == \"ambushed\" then facts.ambushed = true end\n";
    s += "\tif command == \"cowed\" then facts.cowed = true end\n";
    s += "\tif command == \"checked\" then\n";
    s += "\t\tfacts.checks = (facts.checks or 0) + 1\n";
    s += "\t\tfacts.checkedAt = " + g + ".WorldTime()\n";
    s += "\tend\n";
    s += "\tif command == \"broker\" then facts.broker = true end\n";
    s += "\tif command == \"apologise\" then facts.apologised = true end\n";
    s += "\tif command == \"refuse_apology\" then facts.refused = true end\n";
    // An ask's bribe taken or thrown back (QuestGift); the letters t and f.
    s += "\tif command == \"gift_took\" then\n";
    s += "\t\tfacts.gift = \"took\"\n";
    s += "\t\tif id == \"5b3ad4bccce6\" and facts.how == \"persuaded\" then\n";
    s += "\t\t\tlocal q5 = " + g + ".quests[id] or {}\n";
    s += "\t\t\t" + g + ".state.meatDeal = { soul = q5.target or \"kkut_jimram\", startAt = " + g + ".WorldTime() or 0, lastDay = -1 }\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif command == \"gift_refused\" then facts.gift = \"refused\" end\n";
    // An ask's word carried on: the giver told and paid, Henry sent on (the app's `onward`
    // directive; the letter w). The quest is not done until the one sent to is told.
    s += "\tif command == \"onward\" then\n";
    s += "\t\tfacts.accepted = true; facts.onward = true\n";
    s += "\t\tif id == \"5b3ad4bccce6\" then " + g + ".state.meatDeal = nil end\n";
    s += "\tend\n";
    s += "\tif command == \"fallen\" then facts.fallen = true; facts.dead = true; facts.how = \"fallen\" end\n";
    // A plea begged and not yet answered (the app's `plead`; bugs.txt 19 Nov 2026: Henry
    // chooses whether to carry it): the giver has heard the truth and paid, and waits on
    // Henry's yes (onward) or no (complete). The letter P.
    s += "\tif command == \"plead\" then facts.accepted = true; facts.pleaded = true end\n";
    // A find's keepsake in Henry's pocket, or out of it again (WatchKeepsake; the letter e).
    s += "\tif command == \"keepsake\" then facts.keepsake = true end\n";
    s += "\tif command == \"keepsake_gone\" then facts.keepsake = false end\n";
    // An unyielding holder's refusal (QuestRebuffed; the letter n), the giver's naming of
    // the one who can let Henry in (the app's `named` directive; a), the door bought (i)
    // and the key got (q) from her (QuestHelper); and the chest spawned and the thing taken
    // out of it (WatchChest, no letters: the app reads Henry's pocket).
    s += "\tif command == \"rebuffed\" then facts.rebuffed = true end\n";
    // Henry has told the giver of the refusal (the app's `told_rebuffed`; the letter T): the
    // giver has named the house-girl in answer and waits on whether Henry will go to her
    // (bugs.txt 20 Nov 2026: the telling used to close the talk and name her at once).
    s += "\tif command == \"told_rebuffed\" then facts.toldRebuffed = true end\n";
    // The bedside's denouncing (QuestDenounced; the letter d): Henry walked out with nothing,
    // and the how is settled there, since the giver's report is the only complete left.
    s += "\tif command == \"denounced\" then facts.denounced = true; facts.how = \"denounced\" end\n";
    // The street's night (WatchFollow): the holder has caught Henry behind him, until the
    // morning clears it (no letter: the app has no part in it, and it is gone by day). The
    // clock of the sighting goes with it, for FollowMorning to measure the night by.
    // The night's marker comes off him with the sighting (the graph's Followed state carries
    // none), so the store says so without a token (WatchMarker); the row said by the mod
    // itself when his Talk never opened (FollowSaid) takes the global down.
    s += "\tif command == \"followed\" then facts.followed = true; facts.followedAt = " + g + ".WorldTime(); facts.marked = false end\n";
    s += "\tif command == \"followed_said\" then facts.followedSaid = true end\n";
    s += "\tif command == \"unfollowed\" then facts.followed = nil; facts.followedAt = nil; facts.followedSaid = nil end\n";
    // The street night's marker on him or off (WatchMarker; bugs.txt 28 Oct 2026).
    s += "\tif command == \"marked\" then facts.marked = true end\n";
    s += "\tif command == \"unmarked\" then facts.marked = false end\n";
    // The street night's look hint up or down (WatchLook): what the graph's followLook has.
    s += "\tif command == \"looking\" then facts.looking = true end\n";
    s += "\tif command == \"unlooking\" then facts.looking = false end\n";
    // The giver's marker gate (WatchGiver): what the map has of the giver's marker before
    // the accept, hidden where he stands in a trespass area. Facts for a quest not yet
    // accepted carry no stage (QuestLine reads none without `accepted`), so the app sees
    // nothing of them.
    s += "\tif command == \"closed\" then facts.giverHidden = true end\n";
    s += "\tif command == \"open\" then facts.giverHidden = false end\n";
    // A scene's link told open to the graph by the mod's token (WatchGiver), once.
    s += "\tif command == \"linkopen\" then facts.linkOpened = true end\n";
    s += "\tif command == \"named\" then facts.accepted = true; facts.named = true end\n";
    // A seek's clue asked at a holder (QuestCommand's `clue`, by soul): which of them Henry
    // has asked, for the dump's count (one flag letter z each; QuestFlagLetters).
    s += "\tlocal clued = string.match(command, \"^clue_(.+)$\")\n";
    s += "\tif clued ~= nil then facts.clues = facts.clues or {}; facts.clues[clued] = true end\n";
    // A holder's marker gate (WatchClues): which of them the map has hidden, where she
    // stands in a trespass area; and the search opened and its mark laid (LaySearchMark).
    s += "\tlocal hid = string.match(command, \"^cluehidden_(.+)$\")\n";
    s += "\tif hid ~= nil then facts.clueHidden = facts.clueHidden or {}; facts.clueHidden[hid] = true end\n";
    s += "\tlocal shown = string.match(command, \"^clueshown_(.+)$\")\n";
    s += "\tif shown ~= nil then facts.clueHidden = facts.clueHidden or {}; facts.clueHidden[shown] = false end\n";
    s += "\tif command == \"searching\" then facts.searching = true end\n";
    s += "\tif command == \"marklaid\" then facts.markLaid = true end\n";
    s += "\tif command == \"letin\" then facts.letin = true end\n";
    // The door frightened open (the helper menu's threat row; letin besides, since the house
    // is as open either way, and the letter S for the app to know it was fear, not coin).
    s += "\tif command == \"scared\" then facts.letin = true; facts.scared = true end\n";
    s += "\tif command == \"keyed\" then facts.keyed = true end\n";
    // The counsel asked (QuestCounsel; the letter C): the holder's learned row opens, through
    // the quest's counsel global (QuestFlags).
    s += "\tif command == \"counselled\" then facts.counselled = true end\n";
    // The warning promised (the app's `warn` beside the accept; the letter R): a later
    // scene's second way in (QuestLinkState openOn) and the warn objective's token.
    s += "\tif command == \"warn\" then facts.warned = true end\n";
    // A duel taken up at the holder's door of an earlier scene (QuestDoorDuel; the letter D).
    s += "\tif command == \"door\" then facts.door = true end\n";
    // A stage of the disputation won (QuestDebateSound): debate_<k>, the count kept.
    s += "\tlocal won = string.match(command, \"^debate_(%d+)$\")\n";
    s += "\tif won ~= nil then facts.debate = math.max(facts.debate or 0, tonumber(won)) end\n";
    s += "\tif command == \"chest\" then facts.chest = true end\n";
    s += "\tif command == \"taken\" then facts.taken = true end\n";
    // The paper out of the chest in Henry's pocket (flag j, for the giver's row about it),
    // and read (his line said once).
    s += "\tif command == \"paper\" then facts.paper = true end\n";
    s += "\tif command == \"paper_gone\" then facts.paper = false end\n";
    s += "\tif command == \"paper_read\" then facts.paperRead = true end\n";
    // A dictated letter written: the three outcome digits (the flag W<digits>).
    s += "\tlocal wrote = string.match(command, \"^wrote_(%d+)$\")\n";
    s += "\tif wrote ~= nil then facts.accepted = true; facts.wrote = wrote end\n";
    s += "\t" + g + ".Log(\"BRIDGE state quest \" .. tostring(id) .. \" \" .. tostring(command) ..\n";
    s += "\t\t\" accepted=\" .. tostring(facts.accepted == true) .. \" handed=\" .. tostring(facts.handed == true) ..\n";
    s += "\t\t\" done=\" .. tostring(facts.done == true) .. \" flags=\" .. " + g + ".QuestFlagLetters(facts, id))\n";
    s += "\tpcall(" + g + ".QuestFlags)\n";
    s += "end\n";
    s += "\n";
    // The flags after a quest's stage letter on the dump, and how the app reads them:
    // b, Henry offered to broker; p, the giver apologised; r, he refused to; s, a travel's
    // one looked at has been seen; k, a beat's man is down; x, the target is dead; y, a pray
    // is knelt; one c per visit a mind has made; l, a leave's or a return's thing is put
    // down, h, its cue was heard; o, a return's grave was robbed, u, its curse is on him now;
    // g, an ambush's directions are given, m, its trap is sprung (a duel's too), Y, a duel's
    // man is cowed, his friends down; w, an ask's giver has
    // been told and sent Henry on with the word; P, a plea's giver has begged and waits on
    // Henry's answer; A, an ask's giver has been told and the morning's meeting arranged, F,
    // the one asked has fallen before it; e, a find's keepsake is in Henry's pocket;
    // n, an unyielding holder has rebuffed Henry; T, Henry has told the giver so; a, the
    // giver has named the one who can let him in; i, she has let him in; q, she has got him the key; d, the bedside's holder
    // was denounced and Henry walked out with nothing; v, a seek's family has gone from the
    // place (the morning after the hand-in, fetched home); j, the chest's paper is in
    // Henry's pocket; M, the wedding that follows a handover is reckoned to have happened
    // (WedReckoned); S, the helper was frightened rather than paid; C, the counsel has been
    // asked; R, a deliver's warning has been promised (the app's `warn`); D, a duel was
    // taken up at the holder's door (QuestDoorDuel); one z per clue-holder a seek's
    // Henry has asked; W followed by three
    // digits, a dictated letter is written, each digit a part's outcome (0 as said, 1 left
    // out, 2 softened, 3 made larger), last so the digits run to the end of the letters.
    // `id` is the quest's, for the letters that turn on the quest's own table and the clock
    // rather than the store alone (M, the wedding reckoned: WedReckoned); the log's call and
    // the dump's pass it, a call without it writes none of those.
    s += "function " + g + ".QuestFlagLetters(facts, id)\n";
    s += "\treturn (facts.broker and \"b\" or \"\") .. (facts.apologised and \"p\" or \"\") .. (facts.refused and \"r\" or \"\")\n";
    s += "\t\t.. (facts.seen and \"s\" or \"\") .. (facts.beaten and \"k\" or \"\") .. (facts.dead and \"x\" or \"\")\n";
    s += "\t\t.. (facts.prayed and \"y\" or \"\") .. (facts.left and \"l\" or \"\") .. (facts.heard and \"h\" or \"\")\n";
    s += "\t\t.. (facts.looted and \"o\" or \"\") .. (facts.cursed and \"u\" or \"\") .. (facts.directed and \"g\" or \"\")\n";
    s += "\t\t.. (facts.ambushed and \"m\" or \"\") .. (facts.cowed and \"Y\" or \"\") .. string.rep(\"c\", facts.checks or 0)\n";
    s += "\t\t.. (facts.gift == \"took\" and \"t\" or \"\") .. (facts.gift == \"refused\" and \"f\" or \"\")\n";
    s += "\t\t.. (facts.onward and \"w\" or \"\") .. (facts.keepsake and \"e\" or \"\")\n";
    s += "\t\t.. (facts.pleaded and \"P\" or \"\")\n";
    s += "\t\t.. (facts.arranged and \"A\" or \"\") .. (facts.fallen and \"F\" or \"\")\n";
    s += "\t\t.. (facts.rebuffed and \"n\" or \"\") .. (facts.toldRebuffed and \"T\" or \"\") .. (facts.named and \"a\" or \"\")\n";
    s += "\t\t.. (facts.letin and \"i\" or \"\") .. (facts.keyed and \"q\" or \"\")\n";
    s += "\t\t.. (facts.denounced and \"d\" or \"\") .. (facts.gone and \"v\" or \"\") .. (facts.arrested and \"Z\" or \"\") .. (facts.escaped and \"E\" or \"\") .. ((facts.silverFound or facts.confessed) and \"K\" or \"\")\n";
    s += "\t\t.. (facts.paper and \"j\" or \"\")\n";
    s += "\t\t.. (facts.scared and \"S\" or \"\") .. (facts.counselled and \"C\" or \"\")\n";
    s += "\t\t.. (facts.warned and \"R\" or \"\") .. (facts.door and \"D\" or \"\")\n";
    s += "\t\t.. (" + g + ".WedReckoned(id, facts) and \"M\" or \"\")\n";
    s += "\t\t.. string.rep(\"z\", " + g + ".CountKeys(facts.clues))\n";
    s += "\t\t.. (facts.wrote and (\"W\" .. facts.wrote) or \"\")\n";
    s += "end\n";
    s += "\n";
    // Whether a quest's wedding is reckoned to have happened: kWedHours of the calendar
    // after the holder's handover (the graph's wedTimer, WatchWed's clock), on a quest
    // with a wed soul. Before it the two are on the road (he gone to her; the gone tag),
    // after it they are man and wife in town; the app reads the letter M for the second
    // and plans both of them by it (bugs.txt 20 Nov 2026).
    s += "function " + g + ".WedReckoned(id, facts)\n";
    s += "\tif id == nil or type(facts) ~= \"table\" then return false end\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil or q.wedHours == nil or not facts.handed or facts.handedAt == nil then return false end\n";
    s += "\tlocal now = " + g + ".WorldTime()\n";
    s += "\tif type(now) ~= \"number\" then return false end\n";
    s += "\treturn now - facts.handedAt >= q.wedHours * 3600\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CountKeys(t)\n";
    s += "\tlocal n = 0\n";
    s += "\tfor _ in pairs(t or {}) do n = n + 1 end\n";
    s += "\treturn n\n";
    s += "end\n";
    s += "\n";
    // A dictated letter's Document class for what was written: the digits spelt into the
    // class (emit.cpp letter_class), so the Lua needs no table of the combinations.
    s += "function " + g + ".LetterClass(q, wrote)\n";
    s += "\tif q.letterPrefix == nil or wrote == nil then return q.letterBase or q.item end\n";
    s += "\treturn q.letterPrefix .. wrote .. q.letterSuffix\n";
    s += "end\n";
    s += "\n";
    // The receiver's verdict on a dictated letter, as the reading's global has it: 2 (mocked)
    // where any part was made larger, 1 (cursed) where a curse part went down as said, 0
    // (the prayer taken) otherwise. Nothing written reads as 0, which no verdict sequence
    // is reached with.
    s += "function " + g + ".DictationVerdict(q, wrote)\n";
    s += "\tif wrote == nil then return 0 end\n";
    s += "\tif string.find(wrote, \"3\", 1, true) then return 2 end\n";
    s += "\tfor _, k in ipairs(q.curseParts or {}) do\n";
    s += "\t\tif string.sub(wrote, k, k) == \"0\" then return 1 end\n";
    s += "\tend\n";
    s += "\treturn 0\n";
    s += "end\n";
    s += "\n";
    // Native Skald dictation choice callback (Words Must Not Fail): records each part's
    // outcome digit (1..3) and emits `wrote_<digits>` on part 3 so the exact Document is made.
    s += g + ".dictateDraft = " + g + ".dictateDraft or {}\n";
    s += "function " + g + ".QuestDictatePart(id, part, outcome)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil or not q.dictated then return end\n";
    s += "\tlocal d = " + g + ".dictateDraft[id]\n";
    s += "\tif part == 1 or type(d) ~= \"table\" then d = {}; " + g + ".dictateDraft[id] = d end\n";
    s += "\td[part] = tostring(outcome)\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" dictate part \" .. tostring(part) .. \" = \" .. tostring(outcome))\n";
    s += "\tif part >= 3 then\n";
    s += "\t\tlocal digits = (d[1] or \"0\") .. (d[2] or \"0\") .. (d[3] or \"0\")\n";
    s += "\t\t" + g + ".dictateDraft[id] = nil\n";
    s += "\t\t" + g + ".QuestCommand(id, \"wrote_\" .. digits, true)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The game's clock in seconds of world time, for a mind's hours between visits; the
    // real clock when the Calendar is not there to ask (a test harness), so nothing waits
    // for ever.
    s += "function " + g + ".WorldTime()\n";
    s += "\tlocal t = nil\n";
    s += "\tpcall(function() t = Calendar.GetWorldTime() end)\n";
    s += "\tif type(t) ~= \"number\" then return " + g + ".Now() end\n";
    s += "\treturn t\n";
    s += "end\n";
    s += "\n";
    // Whether a mind's next visit is due: the first at once, each after by the gap in
    // game hours since the last; none once the count is made.
    s += "function " + g + ".MindDue(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\tlocal made = f.checks or 0\n";
    s += "\tif q == nil or made >= (q.count or 1) then return false end\n";
    s += "\tif made == 0 or f.checkedAt == nil then return true end\n";
    s += "\treturn " + g + ".WorldTime() - f.checkedAt >= (q.gap or " + std::to_string(kMindGapHours) + ") * 3600\n";
    s += "end\n";
    s += "\n";
    // The holder's menu cannot read the store, only dialogue globals, so the two facts it
    // turns on are written out as globals whenever the store changes and after a load:
    // the broker flag, and whether the favour this one requires is done. From the store
    // rather than the other way round, so a save from before the flag existed reads as it
    // should, and so the app and the menu can never disagree about it.
    s += "function " + g + ".QuestFlags()\n";
    s += "\tlocal quests = " + g + ".state.quests or {}\n";
    s += "\tfor id, q in pairs(" + g + ".quests) do\n";
    s += "\t\tlocal f = quests[id] or {}\n";
    s += "\t\tif q.dispute then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.brokerVar, f.broker and 1 or 0) end)\n";
    s += "\t\t\tif q.apologisedVar ~= nil then\n";
    s += "\t\t\t\tpcall(function() Variables.SetGlobal(q.apologisedVar, f.apologised and 1 or 0) end)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif q.deliverBribedVar ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.deliverBribedVar, f.deliverBribed and 1 or 0) end)\n";
    s += "\t\tend\n";
    s += "\t\tif q.requires ~= nil and q.requires ~= \"\" then\n";
    s += "\t\t\tlocal inner = quests[q.requires] or {}\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.innerVar, inner.done and 1 or 0) end)\n";
    s += "\t\tend\n";
    // A mind's menu reads the visits made and whether the next is due; the Watch keeps
    // the second fresh as the clock moves.
    s += "\t\tif q.kind == \"mind\" then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.checksVar, f.checks or 0) end)\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.dueVar, " + g + ".MindDue(id) and 1 or 0) end)\n";
    s += "\t\tend\n";
    // An ambush's menu reads its stage: 0 before the directions, 1 after, 2 after the trap.
    s += "\t\tif q.kind == \"ambush\" then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.stageVar, f.ambushed and 2 or f.directed and 1 or 0) end)\n";
    s += "\t\tend\n";
    // A holder's door cut to Henry's look reads the look global; the Watch keeps it fresh.
    s += "\t\tif q.lookVar ~= nil then pcall(" + g + ".WatchHenryLook, id, q, true) end\n";
    // A buy's menu reads whether the giver's thing is on Henry; the Watch keeps it fresh.
    s += "\t\tif q.kind == \"buy\" then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.carryVar, " + g + ".Count(" + g + ".Player(), q.carry) > 0 and 1 or 0) end)\n";
    s += "\t\tend\n";
    // A dictated letter: the receiver's reading reads each part's outcome and the verdict,
    // and the quest's item is the Document actually written, so the begin line's count and
    // the handover move the right class (nothing of the base class is ever made).
    s += "\t\tif q.dictated then\n";
    s += "\t\t\tfor k, var in ipairs(q.partVars or {}) do\n";
    s += "\t\t\t\tlocal digit = f.wrote and tonumber(string.sub(f.wrote, k, k)) or 0\n";
    s += "\t\t\t\tpcall(function() Variables.SetGlobal(var, digit) end)\n";
    s += "\t\t\tend\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.verdictVar, " + g + ".DictationVerdict(q, f.wrote)) end)\n";
    s += "\t\t\tq.item = " + g + ".LetterClass(q, f.wrote)\n";
    s += "\t\tend\n";
    // An exposure's menu reads whether the holder has been caught (the expose row); and a
    // retrieve of the letter an earlier dictation wrote takes its class from that quest's
    // digits, so the handover moves the very Document the holder was given.
    s += "\t\tif q.seenVar ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.seenVar, f.seen and 1 or 0) end)\n";
    s += "\t\tend\n";
    s += "\t\tif q.denouncedVar ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.denouncedVar, f.denounced and 1 or 0) end)\n";
    s += "\t\tend\n";
    // The counsel asked (QuestCounsel): the holder menu's learned row reads it.
    s += "\t\tif q.counselVar ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.counselVar, f.counselled and 1 or 0) end)\n";
    s += "\t\tend\n";
    // The disputation (QuestDebateSound): stages won, and whether Henry is versed as of now.
    s += "\t\tif q.debateVar ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.debateVar, f.debate or 0) end)\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.versedVar, " + g + ".Versed(id) and 1 or 0) end)\n";
    s += "\t\tend\n";
    s += "\t\tif q.followedVar ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.followedVar, (f.followed and not f.followedSaid) and 1 or 0) end)\n";
    s += "\t\tend\n";
    // The duel at the door (npcdb.hpp duel_quest_id): the holder's threat row offers the
    // duel while that quest is on and not yet taken up or done -- its own way in, so the
    // duel's link is not asked (QuestOfferable would say locked).
    // And his door shut while the duel is taken up and not fought (duelTakenVar; the
    // holder's openers read it), so the game's Talk gives way to ours on the duel.
    s += "\t\tif q.duelOpenVar ~= nil and q.duelQuest ~= nil then\n";
    s += "\t\t\tlocal d = quests[q.duelQuest] or {}\n";
    s += "\t\t\tlocal open = " + g + ".QuestOn(q.duelQuest) and not d.accepted and not d.done\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.duelOpenVar, open and 1 or 0) end)\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.duelTakenVar, (d.accepted and not d.done) and 1 or 0) end)\n";
    s += "\t\t\tpcall(" + g + ".QuestDark, id)\n";
    s += "\t\tend\n";
    // An unyielding holder's door shut once he has refused Henry (the holder's openers
    // read it; bugs.txt 23 Nov 2026).
    s += "\t\tif q.rebuffedVar ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.rebuffedVar, f.rebuffed and 1 or 0) end)\n";
    s += "\t\tend\n";
    s += "\t\tif q.inspectVar ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.inspectVar, f.inspected and 1 or 0) end)\n";
    s += "\t\tend\n";
    s += "\t\tif q.deniedVar ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.deniedVar, f.denied and 1 or 0) end)\n";
    s += "\t\tend\n";
    s += "\t\tif q.caughtVar ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.caughtVar, f.caught and 1 or 0) end)\n";
    s += "\t\tend\n";
    s += "\t\tif q.silverVar ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.silverVar, f.silverFound and 1 or 0) end)\n";
    s += "\t\tend\n";
    // The one asked's persuasion failed (QuestStage): the turn and the giving up read it.
    s += "\t\tif q.refusedVar ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.refusedVar, f.refused and 1 or 0) end)\n";
    s += "\t\tend\n";
    s += "\t\tif q.letterOf ~= nil then\n";
    s += "\t\t\tlocal of, off = " + g + ".quests[q.letterOf], quests[q.letterOf] or {}\n";
    s += "\t\t\tif of ~= nil and of.dictated and off.wrote ~= nil then q.item = " + g + ".LetterClass(of, off.wrote) end\n";
    s += "\t\tend\n";
    // Native Skald quest-giver dialogue globals (Tier 1 + Tier 2 unified).
    s += "\t\tlocal offerable = " + g + ".QuestOfferable(id)\n";
    s += "\t\tlocal isOpen = (f.accepted == true) and (not f.done)\n";
    s += "\t\tlocal hasItem = false\n";
    s += "\t\tif isOpen and q.item ~= nil and q.item ~= \"\" then\n";
    s += "\t\t\tlocal need = math.max(1, q.count or 1)\n";
    s += "\t\t\tlocal me = " + g + ".Player()\n";
    s += "\t\t\tif me ~= nil then hasItem = " + g + ".Count(me, q.item) >= need end\n";
    s += "\t\tend\n";
    s += "\t\tlocal turnin = false\n";
    s += "\t\tif isOpen then\n";
    s += "\t\t\tif q.kind == \"retrieve\" or q.kind == \"find\" or q.kind == \"buy\" then\n";
    s += "\t\t\t\tturnin = hasItem or f.handed == true or f.how == \"denounced\"\n";
    s += "\t\t\telseif q.kind == \"deliver\" then\n";
    s += "\t\t\t\tturnin = f.handed == true\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\tturnin = f.handed == true or f.seen == true or f.beaten == true or f.prayed == true\n";
    s += "\t\t\t\t\tor f.checked == true or f.left == true or f.heard == true or f.ambushed == true\n";
    s += "\t\t\t\t\tor f.caught == true or f.fallen == true\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tlocal brokerReady = isOpen and q.dispute == true and f.broker == true and not f.promised and not f.refused\n";
    s += "\t\tlocal ftReady = isOpen and q.fastTravel ~= nil\n";
    s += "\t\tlocal turninVal = 0\n";
    s += "\t\tif turnin then\n";
    s += "\t\t\tif q.dictated and f.how == \"cursed\" then\n";
    s += "\t\t\t\tturninVal = 4\n";
    s += "\t\t\telseif q.dictated and f.how == \"mocked\" then\n";
    s += "\t\t\t\tturninVal = 5\n";
    s += "\t\t\telseif q.hasExposedTurnin and f.how == \"exposed\" then\n";
    s += "\t\t\t\tturninVal = 6\n";
    s += "\t\t\telseif q.hasExposedTurnin and f.how == \"exposed_paid\" then\n";
    s += "\t\t\t\tturninVal = 7\n";
    s += "\t\t\telseif q.hasDenouncedTurnin and f.how == \"denounced\" then\n";
    s += "\t\t\t\tturninVal = 8\n";
    s += "\t\t\telseif q.hasFoughtTurnin and f.beaten == true and not f.handed then\n";
    s += "\t\t\t\tturninVal = 9\n";
    s += "\t\t\telseif q.hasFallenTurnin and f.fallen == true then\n";
    s += "\t\t\t\tturninVal = 10\n";
    s += "\t\t\telseif q.hasAltTurnin and f.how == \"alt\" then\n";
    s += "\t\t\t\tturninVal = 11\n";
    s += "\t\t\telseif q.hasEscapedTruth and f.escaped == true and not f.arrested then\n";
    s += "\t\t\t\tturninVal = 3\n";
    s += "\t\t\telseif q.hasAngryTruth and not f.arrested and not f.escaped then\n";
    s += "\t\t\t\tturninVal = 2\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\tturninVal = 1\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif q.giverOfferVar ~= nil then pcall(function() Variables.SetGlobal(q.giverOfferVar, offerable and 1 or 0) end) end\n";
    s += "\t\tif q.giverOpenVar ~= nil then pcall(function() Variables.SetGlobal(q.giverOpenVar, isOpen and 1 or 0) end) end\n";
    s += "\t\tif q.giverTurninVar ~= nil then pcall(function() Variables.SetGlobal(q.giverTurninVar, turninVal) end) end\n";
    s += "\t\tif q.giverDeadVar ~= nil then pcall(function() Variables.SetGlobal(q.giverDeadVar, (isOpen and (f.dead or f.targetDead) and not f.fallen) and 1 or 0) end) end\n";
    s += "\t\tif q.giverKeepsakeVar ~= nil then pcall(function() Variables.SetGlobal(q.giverKeepsakeVar, (isOpen and f.keepsake == true) and 1 or 0) end) end\n";
    s += "\t\tif q.giverSecretVar ~= nil then pcall(function() Variables.SetGlobal(q.giverSecretVar, (isOpen and turnin and f.inspected == true) and 1 or 0) end) end\n";
    s += "\t\tif q.giverUnresolvedVar ~= nil then pcall(function() Variables.SetGlobal(q.giverUnresolvedVar, (isOpen and (not turnin) and ((f.checksFailed or 0) >= 1)) and 1 or 0) end) end\n";
    s += "\t\tif q.giverBrokerVar ~= nil then pcall(function() Variables.SetGlobal(q.giverBrokerVar, brokerReady and 1 or 0) end) end\n";
    s += "\t\tif q.giverFtVar ~= nil then pcall(function() Variables.SetGlobal(q.giverFtVar, ftReady and 1 or 0) end) end\n";
    s += "\t\tif q.giverPaperVar ~= nil then pcall(function() Variables.SetGlobal(q.giverPaperVar, (isOpen and f.paper) and 1 or 0) end) end\n";
    s += "\t\tlocal rebuffVal = 0\n";
    s += "\t\tif isOpen and not turnin and f.rebuffed == true and not f.named and not f.seen then\n";
    s += "\t\t\trebuffVal = f.toldRebuffed and 2 or 1\n";
    s += "\t\tend\n";
    s += "\t\tif q.giverRebuffVar ~= nil then pcall(function() Variables.SetGlobal(q.giverRebuffVar, rebuffVal) end) end\n";
    s += "\t\tif q.clues ~= nil then\n";
    s += "\t\t\tfor _, c in ipairs(q.clues) do\n";
    s += "\t\t\t\tlocal clueOpen = isOpen and not f.heard and not (f.clues ~= nil and f.clues[c.soul] == true)\n";
    s += "\t\t\t\tif c.var ~= nil then pcall(function() Variables.SetGlobal(c.var, clueOpen and 1 or 0) end) end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".RefreshAppAlive)\n";
    s += "\t" + g + ".flagsSynced = true\n";
    s += "end\n";
    s += g + ".flagsSynced = false\n";
    s += "\n";
    // Whether a giver's favour can be taken up now: neither accepted nor done, and, on a
    // chain, the link before it done. What the hint and the app's director both mean by
    // "offerable"; the app decides it for itself from the dump, this is the mod's copy.
    // Whether the player can pray at a shrine at all: the game gates its praying spots on
    // Basic Theology, and a pray is not asked of somebody who could not do it (the app is
    // told on the begin line, pray=0|1, and withholds the offer; the hint stays off here).
    s += "function " + g + ".CanPray()\n";
    s += "\tlocal can = false\n";
    s += "\tpcall(function() can = " + g + ".Player().soul:HasPerk(\"" + std::string(kPrayPerk) + "\", false) == true end)\n";
    s += "\treturn can\n";
    s += "end\n";
    s += "\n";
    // Whether a quest is on: what the player has said at the game's console (/enable,
    // /disable; the store's `switch`), else what the generator shipped (`off`, the quest's
    // default in a new game). An off quest is not offered by its giver (QuestOfferable here,
    // and the app reads the dump's `off=` to the same end), is not called over for (WatchHail),
    // dresses nobody (WatchDress) and has no marker on its giver (WatchGiver). One already
    // taken up is not undone by it: an errand under way goes on.
    // Every quest on regardless, the app's "Enable experimental quests" setting (bugs.txt
    // 18 Nov 2026): set by QuestAll from the app's hook, said on the switches line (all=),
    // and not in the store -- it is the app's setting, asserted again on every load, so
    // turning it off there is enough; the save keeps the switches as they were.
    s += g + ".experimental = false\n";
    s += "function " + g + ".QuestOn(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil then return false end\n";
    s += "\tif " + g + ".experimental then return true end\n";
    s += "\tlocal set = (" + g + ".state or {}).switch\n";
    s += "\tif type(set) == \"table\" and set[id] ~= nil then return set[id] == true end\n";
    s += "\treturn not q.off\n";
    s += "end\n";
    s += "\n";
    // The ids that are off, sorted, for the dump and the console's line.
    s += "function " + g + ".QuestsOff()\n";
    s += "\tlocal out = {}\n";
    s += "\tfor id in pairs(" + g + ".quests) do\n";
    s += "\t\tif not " + g + ".QuestOn(id) then out[#out + 1] = id end\n";
    s += "\tend\n";
    s += "\ttable.sort(out)\n";
    s += "\treturn out\n";
    s += "end\n";
    s += "\n";
    // The switches to the app, which keeps them for /quests ("BRIDGE switches off=a,b"): said
    // when a save loads, whenever one is thrown, and before every command typed at the game's
    // console. Empty after `off=` when every quest is on.
    // `all=1` after the list when every quest is on by the app's setting (QuestAll), `all=0`
    // when not; a mod without it is too old for the setting, which the app says.
    s += "function " + g + ".SwitchesLine()\n";
    s += "\t" + g + ".Log(\"BRIDGE switches off=\" .. table.concat(" + g + ".QuestsOff(), \",\")\n";
    s += "\t\t.. \" all=\" .. (" + g + ".experimental and \"1\" or \"0\"))\n";
    s += "end\n";
    s += "\n";
    // The app's "Enable experimental quests" setting: every quest on (true) or back to the
    // switches (false), for this run of the game; the watch is woken for the markers and
    // the hails, as a thrown switch wakes it.
    s += "function " + g + ".QuestAll(on)\n";
    s += "\t" + g + ".experimental = (on == true)\n";
    s += "\t" + g + ".Log(\"BRIDGE quests all \" .. (on == true and \"on\" or \"as switched\"))\n";
    s += "\tpcall(" + g + ".SwitchesLine)\n";
    s += "\tpcall(" + g + ".WatchArm, \"switch\")\n";
    s += "end\n";
    s += "\n";
    // Turn quests on or off: `ids` a list of quest ids, `on` true or false. Kept in the store
    // only where it differs from the shipped default, so the save stays small and a quest the
    // player put back to its default follows the generator again. Unknown ids are skipped.
    // Returns how many changed, for the console's answer.
    s += "function " + g + ".QuestSwitch(ids, on)\n";
    s += "\tif type(" + g + ".state.switch) ~= \"table\" then " + g + ".state.switch = {} end\n";
    s += "\tlocal changed = 0\n";
    s += "\tfor _, id in ipairs(ids or {}) do\n";
    s += "\t\tlocal q = " + g + ".quests[id]\n";
    s += "\t\tif q ~= nil then\n";
    s += "\t\t\tif " + g + ".QuestOn(id) ~= (on == true) then changed = changed + 1 end\n";
    s += "\t\t\tlocal default = not q.off\n";
    s += "\t\t\tif (on == true) == default then " + g + ".state.switch[id] = nil\n";
    s += "\t\t\telse " + g + ".state.switch[id] = (on == true) end\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".SwitchesLine)\n";
    // The marker gates and the hails are the watch's; wake it for the change.
    s += "\tpcall(" + g + ".WatchArm, \"switch\")\n";
    s += "\treturn changed\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QuestSwitchAll(on)\n";
    s += "\tlocal ids = {}\n";
    s += "\tfor id in pairs(" + g + ".quests) do ids[#ids + 1] = id end\n";
    s += "\ttable.sort(ids)\n";
    s += "\treturn " + g + ".QuestSwitch(ids, on)\n";
    s += "end\n";
    s += "\n";
    // If a quest defines a location-specific `routine_day` spot (`@x,y`, such as Benesh
    // praying in the churchyard in Holy Jest), keep its offer and map shield closed while
    // the loaded giver is still commuting (> 22 m away). When the giver is unloaded/nil
    // (or in headless LuaJIT tests), returns false so offline state is unaffected.
    s += "function " + g + ".GiverOutOfSpot(q, gp)\n";
    s += "\tif q == nil or q.giverSpot == nil then return false end\n";
    s += "\tif gp == nil and System ~= nil and System.GetEntityByName ~= nil then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal e = System.GetEntityByName(q.giver)\n";
    s += "\t\t\tif e ~= nil and not (e.actor ~= nil and e.actor:IsDead()) then gp = e:GetWorldPos() end\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tif gp == nil or gp.x == nil or gp.y == nil then return false end\n";
    s += "\tlocal dx, dy = gp.x - q.giverSpot[1], gp.y - q.giverSpot[2]\n";
    s += "\treturn (dx * dx + dy * dy) > (22.0 * 22.0)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QuestOfferable(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil then return false end\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif f.accepted or f.done then return false end\n";
    s += "\tif not " + g + ".QuestOn(id) then return false end\n";
    s += "\tif " + g + ".GiverOutOfSpot(q, nil) then return false end\n";
    s += "\tif q.kind == \"pray\" and not " + g + ".CanPray() then return false end\n";
    s += "\tif q.chain ~= nil and q.chain ~= \"\" and q.order > 1 then\n";
    s += "\t\tfor other, oq in pairs(" + g + ".quests) do\n";
    s += "\t\t\tif oq.chain == q.chain and oq.order == q.order - 1 then\n";
    s += "\t\t\t\tlocal of = " + g + ".state.quests[other] or {}\n";
    s += "\t\t\t\tif not of.done then return false end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif q.after ~= nil and q.after ~= \"\" and " + g + ".QuestLinkState(id) ~= \"open\" then return false end\n";
    // A scene voided once another is done (npcdb.hpp void_if_done_quest_id): the priest has
    // no witness to ask for once Paul has answered to Henry in the yard.
    s += "\tif q.voidIfDone ~= nil and (" + g + ".state.quests[q.voidIfDone] or {}).done then return false end\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    // A scene's link: locked while the favour before it is not done; void when it is done
    // but ended a way the link does not follow (the scene is never offered); open otherwise.
    // How a favour ended is its how in the store -- the holder menu's branch, or the giver's
    // lie/kept/quiet/dead ending, or the receiver's interrogation dodged (pinned, covered,
    // fibbed, evaded, caught) -- and "truth" is any ending that is none of those (npcdb.hpp
    // untrue_how): the plain complete, persuaded, threatened, paid, stolen, brokered,
    // nested, fought.
    // "plain" is the plain complete alone (npcdb.hpp kResolutions): a how that is no way of
    // the favour before with a line of its own (its questCodes have no complete_<how>), and
    // not given up either. The before's id is wanted for that; without it, the plain hows
    // the store writes (none, the deliver's "delivered", the interrogation's "truth").
    s += "function " + g + ".QuestHowMatches(how, wanted, beforeId)\n";
    s += "\tif wanted == nil or wanted == \"\" then return true end\n";
    s += "\thow = how or \"\"\n";
    s += "\tlocal untrue = { lied = true, quiet = true, kept = true, dead = true, fallen = true,\n";
    s += "\t\tpinned = true, covered = true, fibbed = true, evaded = true, caught = true, abandoned = true, unresolved = true }\n";
    s += "\tfor token in string.gmatch(wanted, \"[^|]+\") do\n";
    s += "\t\tif token == how then return true end\n";
    s += "\t\tif token == \"truth\" and not untrue[how] then\n";
    s += "\t\t\treturn true\n";
    s += "\t\tend\n";
    s += "\t\tif token == \"plain\" and how ~= \"abandoned\" then\n";
    s += "\t\t\tif how == \"\" or how == \"delivered\" or how == \"truth\" then return true end\n";
    s += "\t\t\tif beforeId ~= nil and " + g + ".questCodes[beforeId .. \" complete_\" .. how] == nil then return true end\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\treturn false\n";
    s += "end\n";
    s += "\n";
    // A link's second way in (npcdb.hpp open_on_quest_id): open while the quest named has
    // the store flag named -- the duel on the warning promised to the bell-ringer -- whatever
    // the favour before has come to. And a scene already taken up is open, whichever way it
    // was (a duel accepted at the door, QuestDoorDuel).
    s += "function " + g + ".QuestLinkState(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil or q.after == nil or q.after == \"\" then return \"open\" end\n";
    s += "\tlocal own = " + g + ".state.quests[id] or {}\n";
    s += "\tif own.accepted or own.done then return \"open\" end\n";
    s += "\tif q.openOn ~= nil and q.openOnFlag ~= nil then\n";
    s += "\t\tlocal on = " + g + ".state.quests[q.openOn] or {}\n";
    s += "\t\tif on[q.openOnFlag] == true then return \"open\" end\n";
    s += "\tend\n";
    s += "\tlocal before = " + g + ".state.quests[q.after] or {}\n";
    s += "\tif not before.done then return \"locked\" end\n";
    s += "\tif " + g + ".QuestHowMatches(before.how, q.afterHow, q.after) then return \"open\" end\n";
    s += "\treturn \"void\"\n";
    s += "end\n";
    s += "\n";
    // Text on a log line. Backslash first, then the line breaks a log line cannot carry,
    // then the marker itself, broken so that nothing a player typed can read as one of
    // the mod's own lines to the app. The app undoes exactly these four.
    s += "function " + g + ".Escape(text)\n";
    s += "\ttext = string.gsub(tostring(text), \"\\\\\", \"\\\\\\\\\")\n";
    s += "\ttext = string.gsub(text, \"\\n\", \"\\\\n\")\n";
    s += "\ttext = string.gsub(text, \"\\r\", \"\\\\r\")\n";
    s += "\ttext = string.gsub(text, \"BRIDGE\", \"BR\\\\IDGE\")\n";
    s += "\treturn text\n";
    s += "end\n";
    s += "\n";
    // The soul's record to the app, before the begin line so that the app has it when
    // the conversation opens and has nothing to wait for. One line per entry rather than
    // a packed chunk: entries are short (a spoken line, a paragraph of summary), a line
    // carries 3,855 bytes, and one entry per line is one parser. The count is on the
    // header and the end line says the run is over; the app opens on either.
    // `ahead` is a gap entry not yet in the record: the one StateBegin would append if the
    // player pressed now. With it, the dump is the record as the begin's dump would be --
    // met counting the conversation, the entry closing the list -- and nothing is stored;
    // the app builds the same sheet from it that the begin will bring, which is what lets
    // the opening line be guessed on a look (Look below) and then said on the press.
    s += g + ".memoryLine = 3000\n";
    s += "function " + g + ".Dump(id, ahead)\n";
    // Peeked rather than made: a look at a soul is not a reason to open a record on them
    // in the store, so a soul not yet in it is dumped as the empty record they would be.
    s += "\tlocal soul = ahead ~= nil and (" + g + ".state.souls[id] or { met = 0, rev = 0, memory = {}, stats = {} })\n";
    s += "\t\tor " + g + ".Soul(id)\n";
    s += "\tif ahead ~= nil then\n";
    s += "\t\tlocal memory = {}\n";
    s += "\t\tfor i = 1, #(soul.memory or {}) do memory[i] = soul.memory[i] end\n";
    s += "\t\tmemory[#memory + 1] = ahead\n";
    s += "\t\tsoul = { met = (tonumber(soul.met) or 0) + 1, rev = soul.rev or 0, memory = memory,\n";
    s += "\t\t\tstats = soul.stats or {}, first = soul.first or ahead.t, last = ahead.t }\n";
    s += "\tend\n";
    s += "\tlocal facts = \"\"\n";
    s += "\tlocal questId = " + g + ".questBySoul ~= nil and " + g + ".questBySoul[id] or nil\n";
    s += "\tif questId ~= nil then\n";
    s += "\t\tlocal f = " + g + ".state.quests[questId] or {}\n";
    s += "\t\tfacts = \" quest=\" .. questId .. \" accepted=\" .. tostring(f.accepted == true) ..\n";
    s += "\t\t\t\" handed=\" .. tostring(f.handed == true) .. \" done=\" .. tostring(f.done == true)\n";
    s += "\tend\n";
    // Every quest the save has moved, by its furthest stage, so the app can tell whether a
    // favour this soul refers Henry to -- somebody else's -- is still there to be taken up.
    // Absent means untouched, which is what most of them are.
    // After the stage letter, the flags (QuestFlagLetters): a dispute's broker offer and
    // the giver's answer to it. The app reads the first letter as the stage and the rest
    // as flags, so a mod from before the flags reads the same. Then, after a slash, how
    // the favour ended when the store knows (/persuaded, /lied ...), which is what a
    // later scene's link turns on; the app reads it and gates its own offers by it. Last,
    // after a tilde, the game hours since the accept when the store has the clock reading
    // (memory.cpp reads it off first; a store from before it has none, and the app
    // withholds nothing for it).
    s += "\tlocal all = \"\"\n";
    s += "\tlocal now = " + g + ".WorldTime()\n";
    s += "\tfor qid, f in pairs(" + g + ".state.quests or {}) do\n";
    s += "\t\tif type(qid) == \"string\" and type(f) == \"table\" then\n";
    s += "\t\t\tlocal stage = (f.done and \"d\") or (f.handed and \"h\") or (f.accepted and \"a\") or nil\n";
    s += "\t\t\tif stage ~= nil then\n";
    s += "\t\t\t\tall = all .. (all == \"\" and \" quests=\" or \",\") .. qid .. \":\" .. stage .. " + g + ".QuestFlagLetters(f, qid)\n";
    s += "\t\t\t\t\t.. (f.how ~= nil and (\"/\" .. tostring(f.how)) or \"\")\n";
    s += "\t\t\t\t\t.. ((type(f.acceptedAt) == \"number\" and type(now) == \"number\")\n";
    s += "\t\t\t\t\t\tand string.format(\"~%.1f\", math.max(0, now - f.acceptedAt) / 3600) or \"\")\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tfacts = facts .. all\n";
    // The quests that are off (QuestOn), for the app to withhold from the givers' offers;
    // absent when every quest is on, and from a mod from before the switches.
    s += "\tlocal off = " + g + ".QuestsOff()\n";
    s += "\tif #off > 0 then facts = facts .. \" off=\" .. table.concat(off, \",\") end\n";
    s += "\tlocal stats = \"\"\n";
    s += "\tfor name, value in pairs(soul.stats) do\n";
    s += "\t\tif type(name) == \"string\" and type(value) == \"number\" then\n";
    s += "\t\t\tstats = stats .. \" stat:\" .. name .. \"=\" .. string.format(\"%.3f\", value)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal n = #soul.memory\n";
    s += "\t" + g + ".Log(\"BRIDGE state npc=\" .. id .. \" met=\" .. " + g + ".Whole(soul.met) ..\n";
    s += "\t\t\" first=\" .. " + g + ".Whole(soul.first) .. \" last=\" .. " + g + ".Whole(soul.last) ..\n";
    s += "\t\t\" rev=\" .. " + g + ".Whole(soul.rev) .. \" entries=\" .. n .. facts .. stats)\n";
    // Who Henry knows of, for the questions the app may offer about people: every soul
    // the save has him meeting, by id, and everyone an NPC has named in his hearing
    // (state.known, written by @heard). On lines of their own after the header, as many
    // as it takes under the log's line length, since a long game knows hundreds.
    s += "\tlocal known = \"\"\n";
    s += "\tlocal function knownAdd(tok)\n";
    s += "\t\tif #known + #tok + 1 > " + g + ".memoryLine then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE known npc=\" .. id .. known)\n";
    s += "\t\t\tknown = \"\"\n";
    s += "\t\tend\n";
    s += "\t\tknown = known .. \" \" .. tok\n";
    s += "\tend\n";
    s += "\tfor sid, rec in pairs(" + g + ".state.souls) do\n";
    s += "\t\tif type(sid) == \"string\" and type(rec) == \"table\" and (tonumber(rec.met) or 0) > 0 then knownAdd(sid) end\n";
    s += "\tend\n";
    s += "\tfor tok, on in pairs(" + g + ".state.known or {}) do\n";
    s += "\t\tif type(tok) == \"string\" and on and (" + g + ".state.souls[tok] == nil or (tonumber(" + g + ".state.souls[tok].met) or 0) == 0) then knownAdd(tok) end\n";
    s += "\tend\n";
    s += "\tif known ~= \"\" then " + g + ".Log(\"BRIDGE known npc=\" .. id .. known) end\n";
    s += "\tfor i = 1, n do\n";
    s += "\t\tlocal e = soul.memory[i]\n";
    s += "\t\t" + g + ".Log(\"BRIDGE memory npc=\" .. id .. \" \" .. i .. \"/\" .. n .. \" k=\" .. tostring(e.k) ..\n";
    s += "\t\t\t\" t=\" .. " + g + ".Whole(e.t) .. \" s=\" .. " + g + ".Escape(string.sub(tostring(e.s or \"\"), 1, " + g + ".memoryLine)))\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE memory npc=\" .. id .. \" end\")\n";
    s += "end\n";
    s += "\n";
    // A conversation opening: met, first and last, the gap entry that carries this
    // conversation's time and scene (the same key=value readings the begin line has, so
    // the app reads them with the one parser it already owns), then the dump. The words
    // that follow are appended as they are said, by StateSaid and StateReply, to whoever
    // this set as the open soul.
    s += g + ".stateSoul = nil\n";
    s += "function " + g + ".StateBegin(id, scene)\n";
    s += "\tlocal soul = " + g + ".Soul(id)\n";
    s += "\tsoul.met = soul.met + 1\n";
    s += "\tlocal now = " + g + ".WorldTime()\n";
    s += "\tif soul.first == nil then soul.first = now end\n";
    s += "\tsoul.last = now\n";
    s += "\t" + g + ".StateRemember(id, { k = \"gap\", t = now, s = scene or \"\" })\n";
    s += "\t" + g + ".stateSoul = id\n";
    s += "\t" + g + ".Dump(id)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".StateSaid(line)\n";
    s += "\tif " + g + ".stateSoul == nil or line == nil or line == \"\" then return end\n";
    s += "\t" + g + ".StateRemember(" + g + ".stateSoul, { k = \"p\", s = line })\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".StateReply(words)\n";
    s += "\tif " + g + ".stateSoul == nil or words == nil or words == \"\" then return end\n";
    s += "\t" + g + ".StateRemember(" + g + ".stateSoul, { k = \"n\", s = words })\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".StateEnd()\n";
    s += "\t" + g + ".stateSoul = nil\n";
    s += "end\n";
    s += "\n";
    // Compaction, asked for by the app (plan.md section 6): the first n entries become one
    // sum entry, dated from the first of them. rev is the soul's revision the app saw on
    // the dump; a request against another revision is a stale view and is refused, so a
    // race can only lose a compaction, never a line. The prefix is what is compacted, so
    // the request may arrive during a conversation with the same soul and still be right.
    s += "function " + g + ".Compact(id, rev, n, summary)\n";
    s += "\tlocal soul = " + g + ".state.souls[id]\n";
    s += "\tn = tonumber(n)\n";
    s += "\trev = tonumber(rev)\n";
    s += "\tif soul == nil or n == nil or rev == nil or rev ~= soul.rev or n < 1 or n > #soul.memory\n";
    s += "\t\t\tor type(summary) ~= \"string\" or summary == \"\" then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE state compact refused npc=\" .. tostring(id) .. \" rev=\" .. tostring(rev) ..\n";
    s += "\t\t\t\" have=\" .. tostring(soul and soul.rev) .. \" n=\" .. tostring(n) .. \" entries=\" .. tostring(soul and #soul.memory))\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\tif #summary > " + g + ".stateChunk then summary = string.sub(summary, 1, " + g + ".stateChunk) end\n";
    s += "\tlocal kept = { { k = \"sum\", t = soul.memory[1].t, s = summary } }\n";
    s += "\tfor i = n + 1, #soul.memory do kept[#kept + 1] = soul.memory[i] end\n";
    s += "\tsoul.memory = kept\n";
    s += "\tsoul.rev = soul.rev + 1\n";
    s += "\t" + g + ".Log(\"BRIDGE state compacted npc=\" .. id .. \" n=\" .. n .. \" rev=\" .. soul.rev ..\n";
    s += "\t\t\" entries=\" .. #soul.memory .. \" bytes=\" .. string.format(\"%d\", " + g + ".Bytes(soul.memory)))\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    // A derived stat the app worked out after a conversation (plan.md section 8).
    s += "function " + g + ".StateStat(id, name, value)\n";
    s += "\tvalue = tonumber(value)\n";
    s += "\tif value == nil or name == nil or name == \"\" then return false end\n";
    s += "\t" + g + ".Soul(id).stats[name] = value\n";
    s += "\t" + g + ".Log(\"BRIDGE state stat npc=\" .. id .. \" \" .. name .. \"=\" .. string.format(\"%.3f\", value))\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    // The spike. A synthetic table with every shape the real store will have -- one long
    // string, many short ones, nesting, a number and a boolean -- put under the store so
    // it goes through the same door. The checksum is over samples rather than every byte,
    // so a hundred-megabyte blob is checked in the time a frame takes: what it catches is
    // truncation, a boundary gone wrong and a string swapped for another, which is what a
    // serializer that fails will do. The marker is whatever the run wants to see come back.
    s += "function " + g + ".Checksum(str)\n";
    s += "\tlocal n = #str\n";
    s += "\tif n == 0 then return \"0:0\" end\n";
    s += "\tlocal stride = math.max(1, math.floor(n / 65536))\n";
    s += "\tlocal sum = 0\n";
    s += "\tfor i = 1, n, stride do\n";
    s += "\t\tsum = (sum * 31 + string.byte(str, i)) % 2147483647\n";
    s += "\tend\n";
    s += "\treturn string.format(\"%d:%d\", n, sum)\n";
    s += "end\n";
    s += "\n";
    // The save's serializer writes a string's length in two bytes: a 64,512-byte string
    // came back whole and a 65,536-byte one made the whole save unloadable ("Game load
    // failed", nothing in kcd.log), measured on the Windows laptop with a probe script. So no string
    // that goes in the save may reach 65,536 bytes, and the store keeps long text as
    // a list of pieces of at most stateChunk bytes.
    s += g + ".stateChunk = 61440\n";
    s += "\n";
    s += "function " + g + ".Chunk(str)\n";
    s += "\tlocal pieces = {}\n";
    s += "\tlocal size = " + g + ".stateChunk\n";
    s += "\tfor i = 1, math.max(#str, 1), size do\n";
    s += "\t\tpieces[#pieces + 1] = string.sub(str, i, i + size - 1)\n";
    s += "\tend\n";
    s += "\treturn pieces\n";
    s += "end\n";
    s += "\n";
    // 1 KB is exactly 64 repeats of a 16-character run, so the length is easy to read.
    // Varied rather than one repeated character so a compressor cannot make it vanish
    // and hide the real cost. The blob is made a chunk at a time and never joined: a
    // 32 MB string came out of Chunk() 272 bytes longer than it went in, which is what
    // string.sub does when its positions pass 2^24 and the number type cannot hold
    // them exactly; so nothing here indexes past a chunk, and the store will not either.
    s += "function " + g + ".SpikeKilo()\n";
    s += "\tlocal unit = \"0123456789abcdef\"\n";
    s += "\tlocal parts = {}\n";
    s += "\tfor i = 1, 64 do\n";
    s += "\t\tparts[i] = string.sub(unit, (i % 16) + 1) .. string.sub(unit, 1, i % 16)\n";
    s += "\tend\n";
    s += "\treturn table.concat(parts)\n";
    s += "end\n";
    s += "\n";
    // kb kilobytes as pieces of stateChunk bytes (60 KB each), the last one shorter.
    s += "function " + g + ".SpikeChunks(kb)\n";
    s += "\tlocal kilo = " + g + ".SpikeKilo()\n";
    s += "\tlocal perChunk = math.floor(" + g + ".stateChunk / 1024)\n";
    s += "\tlocal whole = {}\n";
    s += "\tfor i = 1, perChunk do whole[i] = kilo end\n";
    s += "\tlocal full = table.concat(whole)\n";
    s += "\tlocal chunks = {}\n";
    s += "\tlocal left = kb or 0\n";
    s += "\twhile left > 0 do\n";
    s += "\t\tif left >= perChunk then\n";
    s += "\t\t\tchunks[#chunks + 1] = full\n";
    s += "\t\t\tleft = left - perChunk\n";
    s += "\t\telse\n";
    s += "\t\t\tchunks[#chunks + 1] = string.sub(full, 1, left * 1024)\n";
    s += "\t\t\tleft = 0\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\treturn chunks\n";
    s += "end\n";
    s += "\n";
    // One checksum over a list of pieces: each piece's own, folded together, with the
    // piece count and the summed length in front. Every number stays under 2^24 except
    // the total, which is only reported.
    s += "function " + g + ".ChunksSum(chunks)\n";
    s += "\tlocal total, fold = 0, 0\n";
    s += "\tfor i = 1, #chunks do\n";
    s += "\t\tlocal piece = chunks[i]\n";
    s += "\t\ttotal = total + #piece\n";
    s += "\t\tlocal _, sum = string.match(" + g + ".Checksum(piece), \"^(%d+):(%d+)$\")\n";
    s += "\t\tfold = (fold * 7 + (tonumber(sum) or 0) % 1000003 + #piece) % 16777213\n";
    s += "\tend\n";
    s += "\treturn string.format(\"%d:%d:%d\", #chunks, total, fold)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SpikeFill(kb, count, marker)\n";
    s += "\tlocal t0 = " + g + ".Now()\n";
    s += "\tlocal chunks = " + g + ".SpikeChunks(kb)\n";
    s += "\tlocal many = {}\n";
    s += "\tfor i = 1, (count or 0) do many[i] = \"line \" .. i .. \" of the spike\" end\n";
    s += "\t" + g + ".state.spike = {\n";
    s += "\t\tmarker = tostring(marker or \"none\"),\n";
    s += "\t\tchunks = chunks,\n";
    s += "\t\tsum = " + g + ".ChunksSum(chunks),\n";
    s += "\t\tmany = many,\n";
    s += "\t\tcount = #many,\n";
    s += "\t\tnested = { a = { b = { c = { deep = \"deep\", n = 42, yes = true } } } },\n";
    s += "\t}\n";
    s += "\t" + g + ".Log(\"BRIDGE spike filled marker=\" .. tostring(marker) .. \" kb=\" .. tostring(kb) ..\n";
    s += "\t\t\" sum=\" .. " + g + ".state.spike.sum .. \" count=\" .. #many .. \" bytes=\" .. string.format(\"%d\", " + g + ".Bytes(" + g + ".state.spike)) ..\n";
    s += "\t\t\" ms=\" .. string.format(\"%.1f\", (" + g + ".Now() - t0) * 1000))\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SpikeCheck()\n";
    s += "\tlocal t0 = " + g + ".Now()\n";
    s += "\tlocal sp = " + g + ".state.spike\n";
    s += "\tif type(sp) ~= \"table\" then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE spike check: no spike in the store\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal sum = " + g + ".ChunksSum(type(sp.chunks) == \"table\" and sp.chunks or {})\n";
    s += "\tlocal deep = nil\n";
    s += "\tpcall(function() deep = sp.nested.a.b.c end)\n";
    s += "\t" + g + ".Log(\"BRIDGE spike check marker=\" .. tostring(sp.marker) ..\n";
    s += "\t\t\" sum=\" .. sum .. \" stored=\" .. tostring(sp.sum) ..\n";
    s += "\t\t\" intact=\" .. tostring(sum == sp.sum) ..\n";
    s += "\t\t\" many=\" .. " + g + ".Tally(sp.many) .. \"/\" .. tostring(sp.count) ..\n";
    s += "\t\t\" last=\" .. tostring(type(sp.many) == \"table\" and sp.many[sp.count or 0] or nil) ..\n";
    s += "\t\t\" deep=\" .. tostring(deep and deep.deep) .. \"/\" .. tostring(deep and deep.n) ..\n";
    s += "\t\t\"/\" .. tostring(deep and deep.yes) .. \" ms=\" .. string.format(\"%.1f\", (" + g + ".Now() - t0) * 1000))\n";
    s += "end\n";
    s += "\n";
    // How long a log line survives. The chunk size for shipping the store to the app is
    // set from the answer, so this says its own length up front and ends in a word the
    // harness can look for.
    s += "function " + g + ".LongLine(n)\n";
    s += "\t" + g + ".Log(\"BRIDGE longline n=\" .. n .. \" \" .. string.rep(\"x\", n) .. \" END\")\n";
    s += "end\n";
    s += "\n";
    s += "-- ---------------------------------------------------------------------------\n";
    s += "-- The autopilot: a run of the game driven from a file, for tests that need a save\n";
    s += "-- written and read back with nobody at the keyboard.\n";
    s += "--\n";
    s += "-- autopilot.txt beside the turn files is Lua, read once when the mod is installed,\n";
    s += "-- which is while the main menu is up. It usually calls " + g + ".Run with a list of\n";
    s += "-- steps; each runs when the one before has finished, and a step that raises is\n";
    s += "-- logged and skipped so a run always reaches its quit. The file is the player's own,\n";
    s += "-- under their saves, the same standing as the hook files.\n";
    // Kept across a hot reload, so a run under way is not restarted by one.
    s += g + ".auto = " + g + ".auto or { steps = {}, at = 0, waited = 0 }\n";
    s += "function " + g + ".Run(steps)\n";
    s += "\t" + g + ".auto.steps = steps or {}\n";
    s += "\t" + g + ".auto.at = 0\n";
    s += "\t" + g + ".AutoNext()\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".AutoNext()\n";
    s += "\tlocal a = " + g + ".auto\n";
    s += "\ta.at = a.at + 1\n";
    s += "\tlocal step = a.steps[a.at]\n";
    s += "\tif step == nil then\n";
    s += "\t\ta.finished = true\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto done\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE auto step \" .. a.at .. \" \" .. tostring(step[1]))\n";
    // The nudge map, if a waitloaded armed it, comes down here rather than at the moment
    // the world was seen (see AutoPoll); a load step arms it again.
    s += "\tpcall(" + g + ".AutoDisarmNudge)\n";
    s += "\tlocal ok, err = pcall(" + g + ".AutoStep, step)\n";
    s += "\tif not ok then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto step \" .. a.at .. \" raised \" .. tostring(err))\n";
    s += "\t\t" + g + ".AutoAfter(100)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Time in the autopilot is a due moment, not a timer. Script timers armed before a
    // world or while one is loading are wiped when the loading ends (measured: none of
    // them ever came back), so a step sets when it is due and the heartbeat moves the
    // run on when that moment has passed. Before a world there is no heartbeat either,
    // and nothing to wait for, so the run goes straight on -- unless it has just asked
    // for a load, when the world arriving is what carries it.
    // The autopilot's clock is its own pulse (below): a half-second timer chain, so a due
    // moment is a tick count. Two clocks were tried before it and both lied. Now()
    // (System.GetCurrAsyncTime) reads as seconds since the level loaded inside a
    // Script.SetTimer callback and as seconds since the process started elsewhere
    // (measured: dueAt=190.4 against now=84.2, fourteen seconds apart in real time), so a
    // due moment set in one place never came in the other. os.time() then, whole seconds
    // from one source -- except that this engine's Lua keeps its numbers in single
    // precision, and at 1.79e9 a float has a step of 128: os.time() held one value for up
    // to two minutes and then jumped (logged as 1.79054e+09). A poll gated on "a second
    // since the last" waited for the jump, which is where the twenty to ninety seconds of
    // Henry sitting on his horse after every load went; and a settle of twenty seconds,
    // now + 20 rounded back to now, took none.
    //
    // So: due in ticks of the pulse; and a timer as well, for when timers run, which is
    // the finer clock -- it marks the moment due itself rather than reading any clock.
    s += "function " + g + ".AutoAfter(ms)\n";
    s += "\tlocal a = " + g + ".auto\n";
    s += "\tlocal loaded, why = " + g + ".AutoLoaded()\n";
    s += "\tif not loaded and not a.awaitLoad then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto no heartbeat before a world (\" .. tostring(why) .. \"), going straight on\")\n";
    s += "\t\t" + g + ".AutoNext()\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\ta.dueAt = (a.pulseN or 0) + math.max(1, math.ceil(ms / 500))\n";
    s += "\ta.dueNow = false\n";
    s += "\ta.token = (a.token or 0) + 1\n";
    s += "\tlocal token = a.token\n";
    s += "\tpcall(function() Script.SetTimer(ms, function() if a.token == token then a.dueNow = true " + g + ".AutoHeartbeat(\"timer\") end end, nil, true) end)\n";
    s += "end\n";
    s += "\n";
    // The heartbeat: called from wherever the engine gives the mod control in a world --
    // the player's per-frame OnUpdate, OnAction, GetActions, a timer. Cheap when there is
    // nothing due. The first call from each source is logged, so the log says which of
    // them the engine actually makes.
    s += g + ".heartbeatSources = {}\n";
    s += "function " + g + ".AutoHeartbeat(source)\n";
    s += "\tlocal a = " + g + ".auto\n";
    s += "\tif a == nil then return end\n";
    s += "\tif source ~= nil and not " + g + ".heartbeatSources[source] then\n";
    s += "\t\t" + g + ".heartbeatSources[source] = true\n";
    s += "\t\tif a.steps ~= nil and #a.steps > 0 then " + g + ".Log(\"BRIDGE auto heartbeat from \" .. source) end\n";
    s += "\tend\n";
    // A pulse of its own once there is a world, since the engine's own calls are not
    // to be relied on for one: GetActions comes only while the player is looking at
    // something usable, OnUpdate never came at all, and a run whose player faced a wall
    // sat at its settle step for three minutes until the runner killed the game. Timers
    // armed after the world has arrived survive (the conversation pump runs on them),
    // so the first heartbeat from a loaded world arms a half-second chain that re-arms
    // itself until the run is done.
    //
    // Armed once, and armed again when it has died: the first heartbeat of a loaded world
    // comes while the save is still streaming in (OnLoad, the player entity up and the
    // engine not yet saying it is loading), and a timer armed then is wiped with the rest
    // when the loading ends (measured: "pulse dead at tick 0" on every load). Whether it is
    // alive is read off its own tick count: a heartbeat from anywhere else that finds the
    // count where the last such heartbeat left it, two seconds or more later on the async
    // clock (both readings from outside a timer, so from the one clock), with the world
    // loaded, has caught a dead pulse. Those other heartbeats are the runner's F9 nudges,
    // so a wiped pulse costs one nudge's wait, not a run's. Each chain carries its
    // generation and a chain of an older one stops itself: without that, a heartbeat that
    // came thirty times in one frame (a key's OnAction) armed thirty chains, and the tick
    // count ran to 36000 in a three-minute run.
    s += "\tif source ~= \"pulse\" and a.pulsing and " + g + ".AutoLoaded() then\n";
    s += "\t\tlocal t = " + g + ".Now()\n";
    s += "\t\tif a.pulseSeenAt == nil or t - a.pulseSeenAt >= 2 then\n";
    s += "\t\t\tif a.pulseSeenAt ~= nil and a.pulseSeen == a.pulseN then\n";
    s += "\t\t\t\ta.pulsing = false\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE auto pulse dead at tick \" .. tostring(a.pulseN) .. \" (\" .. tostring(source) .. \"), arming again\")\n";
    s += "\t\t\tend\n";
    s += "\t\t\ta.pulseSeen = a.pulseN\n";
    s += "\t\t\ta.pulseSeenAt = t\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif not a.pulsing and a.steps ~= nil and #a.steps > 0 and not a.finished and " + g + ".AutoLoaded() then\n";
    s += "\t\ta.pulsing = true\n";
    s += "\t\ta.pulseN = a.pulseN or 0\n";
    s += "\t\ta.pulseSeen = a.pulseN\n";
    s += "\t\ta.pulseSeenAt = nil\n";
    s += "\t\ta.pulseGen = (a.pulseGen or 0) + 1\n";
    s += "\t\tlocal gen = a.pulseGen\n";
    s += "\t\tlocal function pulse()\n";
    s += "\t\t\tif a.pulseGen ~= gen then return end\n";
    s += "\t\t\tif a.finished then a.pulsing = false return end\n";
    s += "\t\t\ta.pulseN = a.pulseN + 1\n";
    s += "\t\t\t" + g + ".AutoHeartbeat(\"pulse\")\n";
    s += "\t\t\tpcall(function() Script.SetTimer(500, pulse) end)\n";
    s += "\t\tend\n";
    s += "\t\tlocal armed = pcall(function() Script.SetTimer(500, pulse) end)\n";
    s += "\t\tif not armed then a.pulsing = false end\n";
    s += "\tend\n";
    s += "\tif a.dueAt ~= nil and (a.dueNow or (a.pulseN or 0) >= a.dueAt) then\n";
    s += "\t\ta.dueAt = nil\n";
    s += "\t\ta.dueNow = false\n";
    s += "\t\ta.token = (a.token or 0) + 1\n";
    s += "\t\t" + g + ".AutoNext()\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // The poll for a world rides the pulse -- every other tick, a second -- and any
    // heartbeat from elsewhere polls too, since those are few (the world's own hooks and
    // the runner's nudges). It was gated on a second of os.time since the last poll, and
    // with os.time stepping by 128 (see AutoAfter) a run's polls were two: the arriving
    // world's, and whichever heartbeat came after the step, twenty to ninety seconds on
    // (measured over eleven passes: "loaded after 2s" every time).
    s += "\tif a.polling and (source ~= \"pulse\" or a.pulseN % 2 == 0) then\n";
    s += "\t\t" + g + ".AutoPoll(source)\n";
    s += "\tend\n";
    // An until step's wait is counted on the pulse alone, a second every other tick: the
    // other heartbeats come as often as the engine likes (GetActions every frame with a
    // usable thing in view) and counted a 900 s wait out in seconds on the first sweep.
    // They still look at the flag, so a road's end is seen at once.
    s += "\tif a.untilFlag ~= nil then\n";
    s += "\t\tif source == \"pulse\" then\n";
    s += "\t\t\tif a.pulseN % 2 == 0 then " + g + ".AutoUntilPoll(true) end\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".AutoUntilPoll(false)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // Spaced on the async clock, not os.time (see AutoAfter); before a world these heartbeats
    // are the arriving world's own hooks, so the spacing hardly matters.
    s += "\tif a.awaitLoad and not a.keyLoad and a.lastTry ~= nil and " + g + ".Now() - a.lastTry >= 3 then\n";
    s += "\t\t" + g + ".AutoTryLoad(source or \"heartbeat\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Loaded is: a player entity exists and the engine is not mid-load. Both are read
    // through pcall since neither is certain at the menu. A settle after that, because
    // the first seconds in a level are the streaming and the AI waking, and a save asked
    // for then is a save of a world still arriving.
    s += "function " + g + ".AutoLoaded()\n";
    s += "\tlocal p = rawget(_G, \"player\")\n";
    s += "\tif p == nil then return false, \"player=nil\" end\n";
    s += "\tif p.soul == nil then return false, \"player.soul=nil\" end\n";
    s += "\tlocal ok, loading = pcall(function() return Game.IsLoadingEngineSaveGame() end)\n";
    s += "\tif ok and loading == true then return false, \"IsLoadingEngineSaveGame=true\" end\n";
    s += "\treturn true, \"\"\n";
    s += "end\n";
    s += "\n";
    // Each poll's line says where it came from and which pulse tick it was on; the first
    // few and then every tenth, since a poll is a second.
    s += "function " + g + ".AutoPoll(source)\n";
    s += "\tlocal a = " + g + ".auto\n";
    s += "\ta.waited = a.waited + 1\n";
    s += "\tif not a.polling then return end\n";
    s += "\tlocal loaded, why = " + g + ".AutoLoaded()\n";
    s += "\tif a.waited <= 3 or a.waited % 10 == 1 then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto poll \" .. a.waited .. \" from \" .. tostring(source) .. \" \" .. tostring(why) .. \" async=\" .. string.format(\"%.1f\", " + g + ".Now()) .. \" pulse=\" .. tostring(a.pulseN))\n";
    s += "\tend\n";
    s += "\tif loaded then\n";
    s += "\t\ta.polling = false\n";
    // The F9 map stays armed through the settle (AutoNext takes it down): the settle's
    // timer and the pulse are both wiped when the save finishes streaming, which is often
    // after this line, and a run whose Henry faced a wall (no GetActions) then sat at the
    // settle until the idle kill (26 Oct 2026). The runner nudges until the next step.
    s += "\t\t" + g + ".Log(\"BRIDGE auto loaded after \" .. a.waited .. \"s, settling \" .. a.settle .. \"s\")\n";
    s += "\t\t" + g + ".AutoAfter(a.settle * 1000)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif a.waited >= a.timeout then\n";
    s += "\t\ta.polling = false\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto: no loaded world after \" .. a.waited .. \"s\")\n";
    s += "\t\t" + g + ".AutoAfter(100)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The script runs before the startup video, when QuickLoad says false; the heartbeat
    // asks again every few seconds until a world arrives or the tries run out. A world
    // arriving (OnWorld) ends the retries by clearing awaitLoad.
    s += "function " + g + ".AutoTryLoad(from)\n";
    s += "\tlocal a = " + g + ".auto\n";
    s += "\tif not a.awaitLoad then return end\n";
    s += "\tif a.loadTries >= 40 then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto no world after \" .. a.loadTries .. \" load tries, giving up\")\n";
    s += "\t\ta.awaitLoad = false\n";
    s += "\t\t" + g + ".AutoNext()\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\ta.loadTries = a.loadTries + 1\n";
    s += "\ta.lastTry = " + g + ".Now()\n";
    s += "\tlocal quick = nil\n";
    s += "\t" + g + ".AutoCall(\"Game.QuickLoad try \" .. a.loadTries .. \" from \" .. from, function() quick = Game.QuickLoad(); return quick end)\n";
    s += "end\n";
    s += "\n";
    // Flags are how a lua step that works on its own timers tells the run it is finished:
    // the step's code raises one (AutoFlag) and an `until` step waits for it. A flag is
    // one-shot, taken by the until that consumes it, so a sweep that raises the same name
    // once a road waits for a fresh one each time. Raised before anything waits on it, it
    // is kept until something does.
    s += g + ".auto.flags = {}\n";
    s += "function " + g + ".AutoFlag(name)\n";
    s += "\tlocal a = " + g + ".auto\n";
    s += "\tif a.flags == nil then a.flags = {} end\n";
    s += "\ta.flags[tostring(name)] = true\n";
    s += "\t" + g + ".Log(\"BRIDGE auto flag \" .. tostring(name))\n";
    s += "\tif a.untilFlag == tostring(name) then " + g + ".AutoUntilPoll(false) end\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".AutoUntilPoll(count)\n";
    s += "\tlocal a = " + g + ".auto\n";
    s += "\tlocal name = a.untilFlag\n";
    s += "\tif name == nil then return end\n";
    s += "\tif count then a.untilWaited = (a.untilWaited or 0) + 1 end\n";
    s += "\tif a.flags ~= nil and a.flags[name] then\n";
    s += "\t\ta.flags[name] = nil\n";
    s += "\t\ta.untilFlag = nil\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto until \" .. name .. \" after \" .. a.untilWaited .. \"s\")\n";
    s += "\t\t" + g + ".AutoAfter(100)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif a.untilWaited >= a.untilTimeout then\n";
    s += "\t\ta.untilFlag = nil\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto until \" .. name .. \" timed out after \" .. a.untilWaited .. \"s\")\n";
    s += "\t\t" + g + ".AutoAfter(100)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The rebaseline step's answer: the runner, having written the baseline back over the
    // saves, presses F9 (the nudge key, armed for it), and the first press while one is
    // awaited is the acknowledgement. Without the runner the step times out and the load
    // after it takes whatever save is newest, which the report will show.
    s += "function " + g + ".AutoAck(from)\n";
    s += "\tlocal a = " + g + ".auto\n";
    s += "\tif a == nil or not a.awaitAck then return false end\n";
    s += "\ta.awaitAck = false\n";
    s += "\t" + g + ".Log(\"BRIDGE auto rebaseline acknowledged (\" .. tostring(from) .. \")\")\n";
    s += "\tpcall(" + g + ".AutoDisarmNudge)\n";
    s += "\t" + g + ".AutoFlag(\"rebaselined\")\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".AutoCall(label, fn)\n";
    s += "\tlocal t0 = " + g + ".Now()\n";
    s += "\tlocal ok, ret = pcall(fn)\n";
    s += "\t" + g + ".Log(\"BRIDGE auto \" .. label .. \" -> \" ..\n";
    s += "\t\t(ok and tostring(ret) or (\"raised \" .. tostring(ret))) ..\n";
    s += "\t\t\" ms=\" .. string.format(\"%.1f\", (" + g + ".Now() - t0) * 1000))\n";
    s += "\treturn ok\n";
    s += "end\n";
    s += "\n";
    // The steps. Each either arms AutoAfter itself or hands over to a poll that will.
    //   wait S               sit for S seconds
    //   load                 await a world: Game.QuickLoad() is asked (it says false at
    //                        the menu) and the game's own autoload, from the user.cfg
    //                        the runner writes, is what actually brings the save
    //   waitloaded T S       poll up to T seconds for a world, then settle S seconds
    //   fill KB N MARKER     put the spike in the store
    //   check                say what the spike in the store looks like now
    //   save                 Game.QuickSave()
    //   rest                 Game.SaveGameViaResting(), the other road to a save
    //   savecmd              the console's wh_sys_TestSaveGame, the third
    //   cmd STRING           any console command, through System.ExecuteCommand
    //   cvar NAME VALUE      System.SetCVar, then GetCVar read back into the log
    //   tokenfill KB MARKER  the same blob through GameToken.SetToken, the other road
    //                        the engine is known to carry through a save
    //   tokencheck           what GameToken.GetToken gives back for it
    //   longline N           a log line of N x's
    //   lua CODE             anything else
    //   until NAME T         wait up to T seconds (600) for Moonshine.AutoFlag(NAME), which
    //                        a lua step's own timers raise when their work is done
    //   rebaseline T [FROM]  ask the runner to write the baseline back over the saves
    //                        ("BRIDGE auto rebaseline N"; it answers with F9) and wait up
    //                        to T seconds (120) for the answer; a `reload` follows. FROM
    //                        names a kept save (QUEST/BEAT, below) to write back instead
    //   keep QUEST BEAT      save by resting, then ask the runner to keep that save as
    //                        saves_backup/QUEST/BEAT.whs with the hour, Henry's spot and
    //                        the quest's flags on its index line (verification-plan.md A4)
    //   reload               the newest save loaded from inside a world: the runner walks
    //                        the pause menu (kReloadKeys) on the step's line, gated by the
    //                        step's pulses, then the next step when the world's hooks fire
    //                        again; a `waitloaded` follows
    //   quit                 System.Quit()
    s += "function " + g + ".AutoStep(step)\n";
    s += "\tlocal name = step[1]\n";
    s += "\tif name == \"wait\" then\n";
    s += "\t\t" + g + ".AutoAfter((tonumber(step[2]) or 1) * 1000)\n";
    s += "\telseif name == \"load\" then\n";
    // The next step is reached from OnInit when the world arrives, or from the timer
    // if timers happen to run here; whichever comes first takes the token.
    // A load asked for from inside a world (a sweep going back to its baseline between
    // roads) is said so, since the runner's nudges after a load start from that line.
    s += "\t\tif " + g + ".AutoLoaded() then " + g + ".Log(\"BRIDGE auto reload asked from a loaded world\") end\n";
    s += "\t\t" + g + ".auto.awaitLoad = true\n";
    s += "\t\t" + g + ".auto.loadTries = 0\n";
    s += "\t\t" + g + ".AutoTryLoad(\"step\")\n";
    s += "\telseif name == \"waitloaded\" then\n";
    s += "\t\t" + g + ".auto.polling = true\n";
    s += "\t\t" + g + ".auto.waited = 0\n";
    s += "\t\t" + g + ".auto.timeout = tonumber(step[2]) or 180\n";
    s += "\t\t" + g + ".auto.settle = tonumber(step[3]) or 10\n";
    s += "\t\tpcall(function() Script.SetTimer(1000, function() " + g + ".AutoHeartbeat(\"timer\") end, nil, true) end)\n";
    s += "\telseif name == \"fill\" then\n";
    s += "\t\t" + g + ".SpikeFill(tonumber(step[2]) or 64, tonumber(step[3]) or 1000, step[4])\n";
    s += "\t\t" + g + ".AutoAfter(100)\n";
    s += "\telseif name == \"check\" then\n";
    s += "\t\t" + g + ".SpikeCheck()\n";
    s += "\t\t" + g + ".AutoAfter(100)\n";
    s += "\telseif name == \"save\" then\n";
    s += "\t\t" + g + ".AutoCall(\"Game.QuickSave\", function() return Game.QuickSave() end)\n";
    s += "\t\t" + g + ".AutoAfter(1000)\n";
    s += "\telseif name == \"rest\" then\n";
    s += "\t\t" + g + ".AutoCall(\"Game.SaveGameViaResting\", function() return Game.SaveGameViaResting() end)\n";
    s += "\t\t" + g + ".AutoAfter(1000)\n";
    s += "\telseif name == \"savecmd\" then\n";
    s += "\t\t" + g + ".AutoCall(\"wh_sys_TestSaveGame\", function() return System.ExecuteCommand(\"wh_sys_TestSaveGame\") end)\n";
    s += "\t\t" + g + ".AutoAfter(1000)\n";
    s += "\telseif name == \"cvar\" then\n";
    s += "\t\tlocal cname = tostring(step[2])\n";
    s += "\t\tlocal before = nil\n";
    s += "\t\tpcall(function() before = System.GetCVar(cname) end)\n";
    s += "\t\tlocal ok, err = pcall(function() System.SetCVar(cname, step[3]) end)\n";
    s += "\t\tlocal after = nil\n";
    s += "\t\tpcall(function() after = System.GetCVar(cname) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto cvar \" .. cname .. \" was \" .. tostring(before) .. \", set \" .. tostring(step[3]) .. \" -> \" .. tostring(after) .. (ok and \"\" or (\" (raised \" .. tostring(err) .. \")\")))\n";
    s += "\t\t" + g + ".AutoAfter(100)\n";
    s += "\telseif name == \"cmd\" then\n";
    s += "\t\t" + g + ".AutoCall(tostring(step[2]), function() return System.ExecuteCommand(tostring(step[2])) end)\n";
    s += "\t\t" + g + ".AutoAfter(1000)\n";
    s += "\telseif name == \"tokenfill\" then\n";
    s += "\t\tlocal kb = tonumber(step[2]) or 64\n";
    s += "\t\tlocal blob = table.concat(" + g + ".SpikeChunks(kb))\n";
    s += "\t\t" + g + ".AutoCall(\"GameToken.SetToken moonshine.marker\", function() return GameToken.SetToken(\"moonshine.marker\", tostring(step[3])) end)\n";
    s += "\t\t" + g + ".AutoCall(\"GameToken.SetToken moonshine.blob \" .. #blob .. \" bytes\", function() return GameToken.SetToken(\"moonshine.blob\", blob) end)\n";
    s += "\t\t" + g + ".AutoCall(\"GameToken.SetToken moonshine.sum\", function() return GameToken.SetToken(\"moonshine.sum\", " + g + ".Checksum(blob)) end)\n";
    s += "\t\t" + g + ".AutoAfter(100)\n";
    s += "\telseif name == \"tokencheck\" then\n";
    s += "\t\tlocal marker, blob, sum\n";
    s += "\t\tpcall(function() marker = GameToken.GetToken(\"moonshine.marker\") end)\n";
    s += "\t\tpcall(function() blob = GameToken.GetToken(\"moonshine.blob\") end)\n";
    s += "\t\tpcall(function() sum = GameToken.GetToken(\"moonshine.sum\") end)\n";
    s += "\t\tlocal now = type(blob) == \"string\" and " + g + ".Checksum(blob) or \"-\"\n";
    s += "\t\t" + g + ".Log(\"BRIDGE spike token marker=\" .. tostring(marker) .. \" blob=\" .. tostring(type(blob) == \"string\" and #blob or type(blob)) ..\n";
    s += "\t\t\t\" sum=\" .. now .. \" stored=\" .. tostring(sum) .. \" intact=\" .. tostring(sum ~= nil and now == sum))\n";
    s += "\t\t" + g + ".AutoAfter(100)\n";
    s += "\telseif name == \"longline\" then\n";
    s += "\t\t" + g + ".LongLine(tonumber(step[2]) or 8000)\n";
    s += "\t\t" + g + ".AutoAfter(100)\n";
    s += "\telseif name == \"lua\" then\n";
    s += "\t\tlocal loadstring = rawget(_G, \"loadstring\") or rawget(_G, \"load\")\n";
    s += "\t\tlocal chunk, err = loadstring(tostring(step[2]), \"auto\")\n";
    s += "\t\tif chunk == nil then error(err) end\n";
    s += "\t\t" + g + ".AutoCall(\"lua\", chunk)\n";
    s += "\t\t" + g + ".AutoAfter(100)\n";
    s += "\telseif name == \"until\" then\n";
    s += "\t\t" + g + ".auto.untilFlag = tostring(step[2])\n";
    s += "\t\t" + g + ".auto.untilWaited = 0\n";
    s += "\t\t" + g + ".auto.untilTimeout = tonumber(step[3]) or 600\n";
    s += "\t\t" + g + ".AutoUntilPoll(false)\n";
    s += "\telseif name == \"rebaseline\" then\n";
    s += "\t\tlocal a = " + g + ".auto\n";
    s += "\t\ta.rebaselines = (a.rebaselines or 0) + 1\n";
    s += "\t\ta.awaitAck = true\n";
    s += "\t\ta.nudgeArmed = false\n";
    s += "\t\tpcall(" + g + ".AutoArmNudge, rawget(_G, \"player\"))\n";
    s += "\t\ta.untilFlag = \"rebaselined\"\n";
    s += "\t\ta.untilWaited = 0\n";
    s += "\t\ta.untilTimeout = tonumber(step[2]) or 120\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto rebaseline \" .. a.rebaselines .. (step[3] ~= nil and (\" from \" .. tostring(step[3])) or \"\"))\n";
    s += "\telseif name == \"keep\" then\n";
    // The save first, the line after it has had time to land, since the runner takes the
    // newest save written in the half minute before the line.
    s += "\t\tlocal quest, beat = tostring(step[2]), tostring(step[3])\n";
    s += "\t\t" + g + ".AutoCall(\"Game.SaveGameViaResting for \" .. quest .. \"/\" .. beat, function() return Game.SaveGameViaResting() end)\n";
    s += "\t\tpcall(function() Script.SetTimer(" + std::to_string(kKeepSaveMs) + ", function()\n";
    s += "\t\t\tlocal me = " + g + ".Player()\n";
    s += "\t\t\tlocal p = me and me:GetWorldPos() or { x = 0, y = 0, z = 0 }\n";
    s += "\t\t\tlocal f = (" + g + ".state and " + g + ".state.quests and " + g + ".state.quests[quest]) or {}\n";
    s += "\t\t\t" + g + ".Log(string.format(\"BRIDGE auto keep %s/%s : hour %.2f henry %.1f,%.1f,%.1f accepted=%s handed=%s done=%s flags=%s\",\n";
    s += "\t\t\t\tquest, beat, " + g + ".HourOfDay() or -1, p.x, p.y, p.z, tostring(f.accepted == true), tostring(f.handed == true), tostring(f.done == true), " + g + ".QuestFlagLetters(f, quest)))\n";
    s += "\t\t\t" + g + ".AutoNext()\n";
    s += "\t\tend) end)\n";
    s += "\telseif name == \"reload\" then\n";
    // The runner walks the pause menu to Load Game on this line (wl1_autopilot.ps1:
    // Escape, then, once the pulses below have stopped, the keys of kReloadKeys), and
    // starts its nudges again once the new world's OnLoad shows. The walk was queued
    // from here as key lines at first; it is the runner's now, gated by the pulses,
    // since keys sent blind into a world whose pause menu did not open went to the
    // world (wl2, 25 Nov 2026: Enter talks to whoever is in front, and Henry was dead
    // in combat later that night). QuickLoad is not tried meanwhile (keyLoad), and the
    // world's hooks firing again take the step on.
    s += "\t\tlocal a = " + g + ".auto\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto reload asked from a loaded world\")\n";
    s += "\t\ta.awaitLoad = true\n";
    s += "\t\ta.keyLoad = true\n";
    s += "\t\ta.loadTries = 0\n";
    s += "\t\ta.lastTry = " + g + ".Now()\n";
    // A pulse every two seconds while the load is awaited, which is how the runner
    // knows the game's state: the game paused under a menu stops this script's timers
    // and the pulses with them (the Escape reached the menu; the walk can go on, or a
    // confirm may still be waiting on Enter), while pulses that go on say the world is
    // still running and the Escape did not open it (seen on wl2, 25 Nov 2026, once with
    // a screen left up from the road before). Ends with the new world (keyLoad cleared)
    // or after five minutes, which outlasts the runner's retries (three walks, a walk
    // that landed on Save Game undone and begun again).
    s += "\t\ta.reloadPulse = 0\n";
    s += "\t\tlocal function pulse()\n";
    s += "\t\t\tif not a.awaitLoad or not a.keyLoad or a.reloadPulse >= 150 then return end\n";
    s += "\t\t\ta.reloadPulse = a.reloadPulse + 1\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE auto reload pulse \" .. a.reloadPulse)\n";
    s += "\t\t\tpcall(function() Script.SetTimer(2000, pulse) end)\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Script.SetTimer(2000, pulse) end)\n";
    s += "\telseif name == \"quit\" then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE auto quitting\")\n";
    s += "\t\t" + g + ".AutoCall(\"System.Quit\", function() return System.Quit() end)\n";
    s += "\telse\n";
    s += "\t\terror(\"unknown step \" .. tostring(name))\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Found the way turns are: under whichever inbox pattern answers, with autopilot.txt
    // in place of turn_#.txt. Read once, at install, which is the main menu -- and at the
    // main menu a loose file under %USER% reads as nil (measured), so the runner ships the
    // script inside a small pak in the mod's Data folder, where "moonshine/autopilot.txt"
    // reads the way the mod's own Lua does. A game is one process and the engine's cache
    // of a path read is the process's, so the next launch reads the file afresh.
    s += "function " + g + ".Autopilot()\n";
    s += "\tlocal loadstring = rawget(_G, \"loadstring\") or rawget(_G, \"load\")\n";
    s += "\tif System.LoadTextFile == nil or loadstring == nil then return end\n";
    s += "\tlocal looked = {}\n";
    s += "\tfor i = 1, #" + g + ".inboxes do\n";
    s += "\t\tlocal path = (string.gsub(" + g + ".inboxes[i], \"turn_#%.txt\", \"autopilot.txt\"))\n";
    s += "\t\tlocal ok, got = pcall(function() return System.LoadTextFile(path) end)\n";
    s += "\t\tif ok and type(got) == \"string\" and got ~= \"\" then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE auto script from \" .. path .. \", \" .. #got .. \" bytes\")\n";
    s += "\t\t\tlocal chunk, err = loadstring(got, \"autopilot\")\n";
    s += "\t\t\tif chunk == nil then\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE auto script did not parse: \" .. tostring(err))\n";
    s += "\t\t\t\treturn\n";
    s += "\t\t\tend\n";
    s += "\t\t\tlocal ran, why = pcall(chunk)\n";
    s += "\t\t\tif not ran then " + g + ".Log(\"BRIDGE auto script raised \" .. tostring(why)) end\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tlooked[#looked + 1] = path .. \"=\" .. tostring(ok and type(got) or got)\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE auto no script: \" .. table.concat(looked, \" \"))\n";
    s += "end\n";
    s += "\n";
    return s;
}

}  // namespace detail

}  // namespace kcd2
