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

void append_lua_core(std::string& s, const std::string& g, const std::string& modid) {
    s += "function " + g + ".Log(text)\n";
    s += "\tlocal write = System.LogAlways or System.Log\n";
    s += "\twrite(\"[" + modid + "] \" .. text)\n";
    s += "end\n";
    s += "\n";
    s += "-- GetActions runs while an NPC is merely being looked at, so anything logged\n";
    s += "-- from it has to be said once per subject rather than once per frame.\n";
    s += g + ".logged = {}\n";
    s += "function " + g + ".LogOnce(key, text)\n";
    s += "\tif " + g + ".logged[key] then return end\n";
    s += "\t" + g + ".logged[key] = true\n";
    s += "\t" + g + ".Log(text)\n";
    s += "end\n";
    s += "\n";
    // High-resolution main-thread Lua CPU budget monitor (`System.GetCurrAsyncTime` QPC clock
    // with `os.clock` fallback). Emits a prominent `WARN Lua CPU budget exceeded` line to kcd.log
    // whenever any Moonshine tick or callback exceeds `cpuWarnThresholdMs` (30.0 ms).
    s += g + ".cpuWarnThresholdMs = 30.0\n";
    s += g + ".cpuWarnCount = 0\n";
    s += g + ".cpuPeakMs = 0.0\n";
    s += g + ".cpuStats = {}\n";
    s += "function " + g + ".CpuClockMs()\n";
    s += "\tif System ~= nil and System.GetCurrAsyncTime ~= nil then\n";
    s += "\t\tlocal t = tonumber(System.GetCurrAsyncTime())\n";
    s += "\t\tif t ~= nil then return t * 1000.0 end\n";
    s += "\tend\n";
    s += "\tif type(os) == \"table\" and os.clock ~= nil then\n";
    s += "\t\tlocal t = tonumber(os.clock())\n";
    s += "\t\tif t ~= nil then return t * 1000.0 end\n";
    s += "\tend\n";
    s += "\tif " + g + ".Now ~= nil then return " + g + ".Now() * 1000.0 end\n";
    s += "\treturn 0.0\n";
    s += "end\n";
    s += "function " + g + ".RecordCpuMs(label, dtMs, detail)\n";
    s += "\tif type(dtMs) ~= \"number\" or dtMs < 0 then return dtMs end\n";
    s += "\tlocal st = " + g + ".cpuStats[label]\n";
    s += "\tif st == nil then\n";
    s += "\t\tst = { calls = 0, totalMs = 0.0, maxMs = 0.0, lastMs = 0.0 }\n";
    s += "\t\t" + g + ".cpuStats[label] = st\n";
    s += "\tend\n";
    s += "\tst.calls = st.calls + 1\n";
    s += "\tst.totalMs = st.totalMs + dtMs\n";
    s += "\tst.lastMs = dtMs\n";
    s += "\tif dtMs > st.maxMs then st.maxMs = dtMs end\n";
    s += "\tif dtMs > (" + g + ".cpuPeakMs or 0.0) then " + g + ".cpuPeakMs = dtMs end\n";
    s += "\tlocal limit = tonumber(" + g + ".cpuWarnThresholdMs) or 30.0\n";
    s += "\tif dtMs > limit then\n";
    s += "\t\t" + g + ".cpuWarnCount = (" + g + ".cpuWarnCount or 0) + 1\n";
    s += "\t\t" + g + ".Log(string.format(\"WARN Lua CPU budget exceeded in %s: %.2f ms (limit %.1f ms)%s\",\n";
    s += "\t\t\ttostring(label), dtMs, limit, (detail ~= nil and detail ~= \"\") and (\" [\" .. tostring(detail) .. \"]\") or \"\"))\n";
    s += "\tend\n";
    s += "\treturn dtMs\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".HasMeta(npc, name)\n";
    s += "\tif npc.soul == nil or npc.soul.GetMetaRoles == nil then return false end\n";
    s += "\tlocal ok, got = pcall(function() return npc.soul:GetMetaRoles() end)\n";
    s += "\tif not ok then return false end\n";
    s += "\tif type(got) == \"table\" then\n";
    s += "\t\tfor k, v in pairs(got) do\n";
    s += "\t\t\tif tostring(v) == name or tostring(k) == name then return true end\n";
    s += "\t\tend\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\treturn tostring(got) == name\n";
    s += "end\n";
    s += "\n";
    // What a soul currently carries, for the log. GetMetaRoles is the only way to
    // see any of this from Lua, and whether it hands back a table or a string is
    // not documented, so cope with both.
    s += "function " + g + ".MetaRoles(npc)\n";
    s += "\tif npc.soul == nil or npc.soul.GetMetaRoles == nil then return \"<unavailable>\" end\n";
    s += "\tlocal ok, got = pcall(function() return npc.soul:GetMetaRoles() end)\n";
    s += "\tif not ok then return \"<raised \" .. tostring(got) .. \">\" end\n";
    s += "\tif type(got) == \"table\" then\n";
    s += "\t\tlocal names = {}\n";
    s += "\t\tfor k, v in pairs(got) do names[#names + 1] = tostring(v) end\n";
    s += "\t\ttable.sort(names)\n";
    s += "\t\treturn \"(\" .. #names .. \") \" .. table.concat(names, \" \")\n";
    s += "\tend\n";
    s += "\treturn tostring(got)\n";
    s += "end\n";
    s += "\n";
    // How the player looks to the soul they walked up to, reported raw and turned into
    // prose for the model by app/src/approach.cpp. An NPC who remarks on the blood down the
    // player's front is worth more than one who says the same thing to everybody.
    //
    // Every read is wrapped, because an unarmed or soulless entity has to come out unread
    // rather than take the conversation down with it.
    s += "function " + g + ".Stat(user, name)\n";
    s += "\tif user == nil or user.soul == nil or user.soul.GetDerivedStat == nil then\n";
    s += "\t\treturn nil\n";
    s += "\tend\n";
    s += "\tlocal ok, got = pcall(function() return user.soul:GetDerivedStat(name) end)\n";
    s += "\tif not ok or type(got) ~= \"number\" then return nil end\n";
    s += "\treturn got\n";
    s += "end\n";
    s += "\n";
    // A different call with a different vocabulary: health, hunger, stamina, exhaust and
    // alcoholism are the five ids the shipped scripts ask for, health in 202 places.
    s += "function " + g + ".State(user, name)\n";
    s += "\tif user == nil or user.soul == nil or user.soul.GetState == nil then\n";
    s += "\t\treturn nil\n";
    s += "\tend\n";
    s += "\tlocal ok, got = pcall(function() return user.soul:GetState(name) end)\n";
    s += "\tif not ok or type(got) ~= \"number\" then return nil end\n";
    s += "\treturn got\n";
    s += "end\n";
    s += "\n";
    // DO NOT sweep GetDerivedStat over a list of guessed ids. An id the engine does not
    // know does not return nil and does not raise a Lua error -- it takes the process down
    // in native code, where pcall cannot reach it, and the player loses their session.
    //
    // This was learned by doing it. 110 three-letter strings were lifted from a contiguous
    // block in WHGame.dll and swept here, on the grounds that bld and drt were both in the
    // block. They were, but the block is not the derived-stat list: the strings immediately
    // around it are wh.rpgmodule.C_BuffPerk, C_CombatTechniquePerk and C_MetaPerk, so it is
    // buff and perk ids that bld and drt happen to share a neighbourhood with. The game
    // crashed on the first conversation after the sweep shipped, with kcd.log ending on the
    // look line directly above the sweep.
    //
    // Only ids confirmed by a source that knows belong here, and the source that knows is
    // the game's own Skald quest modules. Each one that reads a stat spells the id out:
    //
    //     <MemberFunction MethodName="GetDerivedStat" DeclaringType="wh::rpgmodule::I_Soul">
    //         <Constant Name="DerivedStat" Value="rch" />
    //
    // which is the same method on the same interface the mod calls. Seventeen ids are
    // confirmed that way, and five of them are the "relative" family, each normalised in
    // utils/rpg/getrelative*ininterval.xml against its own ScriptParams bounds:
    //
    //     rch  relative charisma   rpg_charisma_low/medium/high
    //     bld  bloodiness          rpg_bld_*
    //     drt  dirtiness           rpg_drt_*
    //     sml  smell               rpg_sml_*
    //     bad  badassness          rpg_bad_*
    //
    // So charisma is rch, not cha. cha survives in two places -- Negotiation.lua under a
    // KCD1 folder, and DialogUtils.ImpressByPlayer, which nothing in the 290 shipped Lua
    // files or any quest ever calls -- so it is a KCD1 id left in dead code, which is
    // exactly why it returned nil through a call that works for everything else.
    //
    // The dual read stays because it costs nothing and it is what proved the object was
    // never at fault: cha came back nil from both.
    s += "function " + g + ".PlayerStat(user, name)\n";
    s += "\tlocal got = " + g + ".Stat(user, name)\n";
    s += "\tif got ~= nil then return got, \"user\" end\n";
    s += "\tif g_localActor ~= nil then\n";
    s += "\t\tgot = " + g + ".Stat(g_localActor, name)\n";
    s += "\t\tif got ~= nil then return got, \"local\" end\n";
    s += "\tend\n";
    s += "\treturn nil, \"none\"\n";
    s += "end\n";
    s += "\n";
    // What the player looks like and what state they are in, reported as the raw numbers
    // the game gave up and nothing more. The judgement -- which of these is worth remarking
    // on, and how it reads in a prompt -- is made in app/src/approach.cpp.
    //
    // It used to be made here, and that was the mistake. The bands lived in this function
    // with copies in personadb.h and public/lib/look.js that had to be edited together, and
    // twice were not: "filthy" sat two bands off the game's own value for a day because only
    // two of the three copies were corrected. Numbers on the wire, judgement in one place.
    s += "function " + g + ".SpeechStat(who)\n";
    s += "\tif who == nil or who.soul == nil or who.soul.GetStatLevel == nil then return nil end\n";
    s += "\tfor _, name in ipairs({\"speech\", \"spc\"}) do\n";
    s += "\t\tlocal ok, v = pcall(function() return who.soul:GetStatLevel(name) end)\n";
    s += "\t\tif ok and type(v) == \"number\" and v > 0 then return v end\n";
    s += "\tend\n";
    s += "\treturn nil\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Seen(user)\n";
    s += "\tlocal rch, rchFrom = " + g + ".PlayerStat(user, \"rch\")\n";
    s += "\tlocal bld = " + g + ".PlayerStat(user, \"bld\")\n";
    s += "\tlocal drt = " + g + ".PlayerStat(user, \"drt\")\n";
    // Confirmed valid by the same standard as the rest: GetDerivitedDrunkennessInInterval.xml
    // passes <Constant Name="DerivedStat" Value="dru" /> to GetDerivedStat on I_Soul. Worth
    // stating because dru is the one relative stat with no rpg_dru_* bands in
    // ScriptParams.xml -- that module takes interval_min and interval_max as plain float
    // ports instead -- and an unbanded stat is not an invalid one.
    s += "\tlocal dru = " + g + ".PlayerStat(user, \"dru\")\n";
    s += "\tlocal hp = " + g + ".State(user, \"health\")\n";
    // Read and logged, neither sent. bad was 0.695271 to 1 across four outfits on one save
    // and sml was 0 in all four, so on this character neither separates one outfit from
    // another. An early-game or deliberately shabby save may say otherwise, and the log is
    // where that would show.
    s += "\tlocal bad = " + g + ".PlayerStat(user, \"bad\")\n";
    s += "\tlocal sml = " + g + ".PlayerStat(user, \"sml\")\n";
    s += "\tlocal drawn = false\n";
    s += "\tif user ~= nil and user.human ~= nil and user.human.IsWeaponDrawn ~= nil then\n";
    s += "\t\tlocal ok, got = pcall(function() return user.human:IsWeaponDrawn() end)\n";
    s += "\t\tdrawn = ok and got == true\n";
    s += "\tend\n";
    // rchFrom, bad and sml go to the log but not to the app, which has no use for them.
    s += "\t" + g + ".Log(\"  read rchFrom=\" .. rchFrom\n";
    s += "\t\t.. \" bad=\" .. tostring(bad) .. \" sml=\" .. tostring(sml))\n";
    // Nakedness has no stat. The game computes it two ways, neither reachable from Lua: a
    // Skald module calling soul:CheckEquipment with an array of EquipmentSlotIds
    // (body_cloth, body_chainmail, leg_trousers and so on), and an AI behaviour tree walking
    // the player's inventory subgraph for equipped items matching armor.TunicShort.* and
    // twenty-two sibling categories. No .lua in the game calls CheckEquipment and no .lua
    // names a slot id, so the Lua spelling of that enum is unknown. This says only whether
    // the function is reachable at all, and deliberately does not call it.
    s += "\tlocal soul = nil\n";
    s += "\tif user ~= nil then soul = user.soul end\n";
    s += "\t" + g + ".Log(\"  naked \" .. " + g + ".Exists(\"checkequip\", soul, \"CheckEquipment\")\n";
    s += "\t\t.. \" \" .. " + g + ".Exists(\"clothlink\", XGenAIModule, \"HasClothingLink\"))\n";
    // tostring on a nil reads "nil", which the app parses as unread -- and unread is a
    // different thing from zero, since zero dirt is a clean player.
    // bad joins the line after all: it never separated one outfit from another, which is why
    // it was left out of the greeting, but it is the game's own reading of how dangerous the
    // player looks, and that is most of what a dread check weighs.
    // And the player's Speech stat, for the one check the app weighs itself: Henry asking
    // a letter's writer what is in it (approach.h). soul:GetStatLevel takes the stat's
    // full name in this game ("speech", as CombatDebug.AddStat spells them; the "spc" the
    // KCD1-era DialogUtils.PersuadeByPlayer asks for came back nil on the quest probe), so
    // the long name first and the short one as a fallback. Left off when both fail.
    s += "\tlocal spc = " + g + ".SpeechStat(user ~= nil and user.soul ~= nil and user or g_localActor)\n";
    s += "\tif spc ~= nil then spc = string.format(\" spc=%d\", spc) else spc = \"\" end\n";
    s += "\treturn \" rch=\" .. tostring(rch) .. \" bld=\" .. tostring(bld)\n";
    s += "\t\t.. \" drt=\" .. tostring(drt) .. \" dru=\" .. tostring(dru)\n";
    s += "\t\t.. \" hp=\" .. tostring(hp) .. \" drawn=\" .. tostring(drawn)\n";
    s += "\t\t.. \" bad=\" .. tostring(bad) .. spc\n";
    s += "end\n";
    s += "\n";
    // One read, named, with whatever came back rendered for the log. Reporting the type
    // alongside the value is what turned "stance returns 3" into knowing 3 was a constant
    // rather than an activity.
    s += "function " + g + ".Try(name, call)\n";
    s += "\tlocal ok, got = pcall(call)\n";
    s += "\tif not ok then return name .. \"=<raised \" .. tostring(got) .. \">\" end\n";
    s += "\tif got == nil then return name .. \"=nil\" end\n";
    s += "\tif type(got) == \"table\" then\n";
    s += "\t\tlocal fields = {}\n";
    s += "\t\tfor k, v in pairs(got) do fields[#fields + 1] = tostring(k) end\n";
    s += "\t\ttable.sort(fields)\n";
    s += "\t\treturn name .. \"=table{\" .. table.concat(fields, \",\") .. \"}\"\n";
    s += "\tend\n";
    s += "\treturn name .. \"=\" .. type(got) .. \":\" .. tostring(got)\n";
    s += "end\n";
    s += "\n";
    // What the soul is busy with. GetCurrentAnimationState hands back the Mannequin
    // fragment by name -- LumberJackSawVAR, StonemasonChisel, CampWineDrink,
    // Bartender_TakeAndTapStein, SittingIdle -- which is the finest grain the engine
    // has, and every name it returned is one of the 2,147 in actor_anim_action.xml, so
    // the vocabulary is enumerable offline rather than only discoverable by playing.
    //
    // Sampled from GetActions, not from OnConversation. By the time a conversation
    // opens the NPC has stood up, put the saw down and turned to face the player, so
    // the activity worth naming is already over. Merely being looked at does not
    // interrupt it, which makes the look the only honest moment to ask.
    //
    // Five other calls were tried over one session and are not worth trying again:
    // actor:GetLinkedEntity, entity:GetCurAnimation(0), AI.GetPreviousBehaviorName and
    // AI.GetLastUsedSmartObject all returned nil for every NPC, soul:GetSchedule an
    // empty table, and AI.GetStance a constant 3 -- CryEngine's STANCE_RELAXED -- even
    // for souls the fragment name showed were sitting.
    // The fragment on its own, for the app. Kept separate from the log line because the
    // app wants the name and nothing else, and because it has to be remembered: asking
    // again at OnConversation returns whatever the NPC is doing about being talked to.
    s += g + ".lastAnim = {}\n";
    s += "function " + g + ".Anim(npc)\n";
    s += "\tif npc.actor == nil or npc.actor.GetCurrentAnimationState == nil then\n";
    s += "\t\treturn nil\n";
    s += "\tend\n";
    s += "\tlocal ok, got = pcall(function()\n";
    s += "\t\treturn npc.actor:GetCurrentAnimationState()\n";
    s += "\tend)\n";
    s += "\tif not ok or type(got) ~= \"string\" or got == \"\" then return nil end\n";
    s += "\treturn got\n";
    s += "end\n";
    s += "\n";
    // MotionMovement means walking, which is to say on the way somewhere rather than at
    // anything, and it is what an NPC plays while turning to face the player. Keeping it
    // would overwrite the saw the player actually walked up on.
    s += "function " + g + ".Remember(npc)\n";
    s += "\tlocal anim = " + g + ".Anim(npc)\n";
    s += "\tif anim == nil or anim == \"MotionMovement\" then return end\n";
    s += "\t" + g + ".lastAnim[npc:GetName()] = anim\n";
    s += "end\n";
    s += "\n";
    // What the hour is, which is the one reading that would separate walking to work from
    // walking home. Nothing in the engine says where an NPC is headed -- that was settled
    // by GetLastUsedSmartObject, GetSchedule and GetPreviousBehaviorName all coming back
    // empty, and it follows from how the AI is built: the scheduler moves a soul to its
    // next smart object, so the destination IS the smart object and those were the reads
    // that would have named it. The clock plus SchedulerAlias.xml's own hours -- villager
    // work 7-19, morning 5-7, freetime 18-22 -- is what is left, and it is inference
    // rather than a read.
    //
    // GetTimeOfDayHour is registered but its object is not settled. Its neighbours in the
    // binary are PHYSICPARAM_*, MTL_LAYER_*, NULL_ENTITY and GetGUID, which is System and
    // Entity globals mixed together, so both are tried along with the two names KCD uses
    // for its own clock elsewhere. Logged on its own and not per soul, because the answer
    // is the same for everybody and changes once an hour.
    // All four spellings raised, and the engine's error text is the same useless sentence
    // every time -- "Lua error. Please run with -lua_storedebug 1" -- so calling blind says
    // only that something went wrong, not whether the function is there. Asking the type
    // first separates the two cases without needing the debug flag: "nil" means not
    // registered on that object, "function" means registered and the call itself failed.
    // Existence without invocation, for a function whose arguments are not known. Reach
    // calls what it finds, which is right when the call takes nothing, and wrong for
    // something like CheckEquipment(soul, freeSlots) where the second argument is an array
    // of an engine enum with no Lua spelling anywhere in the shipped scripts. Guessing the
    // representation is how the derived-stat sweep crashed the game, so this reports whether
    // the door exists and stops there.
    s += "function " + g + ".Exists(label, holder, name)\n";
    s += "\tif holder == nil then return label .. \"=<no holder>\" end\n";
    s += "\tlocal ok, kind = pcall(function() return type(holder[name]) end)\n";
    s += "\tif not ok then return label .. \"=<holder raised>\" end\n";
    s += "\treturn label .. \"=\" .. kind\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Reach(label, holder, name)\n";
    s += "\tif holder == nil then return label .. \"=<no holder>\" end\n";
    s += "\tlocal ok, kind = pcall(function() return type(holder[name]) end)\n";
    s += "\tif not ok then return label .. \"=<holder raised>\" end\n";
    s += "\tif kind ~= \"function\" then return label .. \"=<\" .. kind .. \">\" end\n";
    s += "\tlocal fine, got = pcall(function() return holder[name](holder) end)\n";
    s += "\tif not fine then\n";
    // Dot-call as well as method-call: a global like System takes no self, and passing one
    // is enough on its own to raise.
    s += "\t\tlocal bare, plain = pcall(function() return holder[name]() end)\n";
    s += "\t\tif bare then return label .. \"=dot:\" .. tostring(plain) end\n";
    s += "\t\treturn label .. \"=<function, both calls raised>\"\n";
    s += "\tend\n";
    s += "\treturn label .. \"=self:\" .. tostring(got)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Clock()\n";
    s += "\tlocal parts = {}\n";
    s += "\tlocal function add(text) parts[#parts + 1] = text end\n";
    s += "\tadd(" + g + ".Reach(\"sys.hour\", System, \"GetTimeOfDayHour\"))\n";
    s += "\tadd(" + g + ".Reach(\"sys.tod\", System, \"GetTimeOfDay\"))\n";
    s += "\tadd(" + g + ".Reach(\"cal.hour\", Calendar, \"GetTimeOfDayHour\"))\n";
    s += "\tadd(" + g + ".Reach(\"game.hour\", Game, \"GetTimeOfDayHour\"))\n";
    // Where the game's own scripts would keep a clock if it is not on System at all.
    s += "\tadd(" + g + ".Reach(\"script.hour\", Script, \"GetTimeOfDayHour\"))\n";
    s += "\tadd(" + g + ".Reach(\"xgen.hour\", XGenAIModule, \"GetTimeOfDayHour\"))\n";
    s += "\treturn table.concat(parts, \" \")\n";
    s += "end\n";
    s += "\n";
    // The two soul contexts the app acts on, as fields for the begin marker. Both are also
    // in the Doing probe above, which logs everything it can reach; this reports only the two
    // that change what is said. A sleeper has not seen the player at all, and one already
    // mid-conversation is being interrupted rather than approached.
    s += "function " + g + ".SoulState(npc)\n";
    s += "\tlocal asleep, chatting = false, false\n";
    s += "\tif npc ~= nil and npc.soul ~= nil and npc.soul.HasScriptContext ~= nil then\n";
    s += "\t\tlocal ok, got = pcall(function()\n";
    s += "\t\t\treturn npc.soul:HasScriptContext(\"speech_sleeping\")\n";
    s += "\t\tend)\n";
    s += "\t\tasleep = ok and got == true\n";
    s += "\t\tok, got = pcall(function()\n";
    s += "\t\t\treturn npc.soul:HasScriptContext(\"speech_npcToNpcDialogActive\")\n";
    s += "\t\tend)\n";
    s += "\t\tchatting = ok and got == true\n";
    s += "\tend\n";
    // And where the soul is standing, in world metres, to the metre: the app sets it against
    // the places their routine takes them (npc_routine) to tell a woman at her cellar door
    // from the same woman met on the open road, and keeps Henry's remarks on the cellar for
    // the door (noted 4 Oct 2026: "pre-written options to discuss a cellar" on the road).
    // Left off when the read fails, as the World fields are, so unread and "at the origin"
    // cannot be confused.
    s += "\tlocal at = \"\"\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal p = npc:GetWorldPos()\n";
    s += "\t\tif type(p.x) == \"number\" and type(p.y) == \"number\" then\n";
    s += "\t\t\tat = string.format(\" at=%.0f,%.0f\", p.x, p.y)\n";
    // And whether they stand under a roof (the level's `interior` label, Indoors): the
    // app says so in its prose, since a housekeeper met sweeping the street step spoke
    // of "the kitchen" (bugs.txt 2 Nov 2026). Left off where the level cannot say.
    s += "\t\t\tlocal inside = " + g + ".Indoors(p)\n";
    s += "\t\t\tif inside ~= nil then at = at .. \" in=\" .. tostring(inside) end\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    // The soul's own Speech stat, the other half of the app's pry check (see Seen).
    s += "\tlocal nspc = " + g + ".SpeechStat(npc)\n";
    s += "\tif nspc ~= nil then nspc = string.format(\" nspc=%d\", nspc) else nspc = \"\" end\n";
    s += "\tlocal extra = \"\"\n";
    s += "\tpcall(function()\n";
    s += "\t\tif " + g + ".MusicActiveAt ~= nil and " + g + ".MusicActiveAt(npc) then extra = extra .. \" music=1\" end\n";
    s += "\t\tif " + g + ".SoulRelationship ~= nil then\n";
    s += "\t\t\tlocal rel = " + g + ".SoulRelationship(npc)\n";
    s += "\t\t\tif type(rel) == \"number\" then extra = extra .. string.format(\" rel=%.3f\", rel) end\n";
    s += "\t\tend\n";
    s += "\t\tif RPG ~= nil and " + g + ".QaFactionRep ~= nil then\n";
    s += "\t\t\tlocal frep = " + g + ".QaFactionRep(npc)\n";
    s += "\t\t\tif type(frep) == \"number\" and frep > 0 then\n";
    s += "\t\t\t\tlocal fn = frep > 1.0 and (frep / 100.0) or frep\n";
    s += "\t\t\t\textra = extra .. string.format(\" frep=%.3f\", fn)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\treturn \" asleep=\" .. tostring(asleep) .. \" chatting=\" .. tostring(chatting) .. at .. nspc .. extra\n";
    s += "end\n";
    s += "\n";
    // The world both of them are standing in, which belongs to neither. Two reads, each
    // confirmed by shipped Lua or a shipped quest graph calling it -- see
    // mods/kcd2/time-and-weather.md -- and each pcall-guarded anyway, because a read that
    // raises on a save we have not tried would take the whole conversation down with it and
    // the NPC would simply never answer.
    //
    // Raw numbers, as with the player's stats: which part of the day 16.78 is, and whether
    // 0.24 of rain is a drizzle or a downpour, is decided in app/src/approach.cpp. That is not
    // fastidiousness -- the bands used to be judged here, and the copies in the app and the
    // playground fell out of step twice.
    //
    // A field is LEFT OFF when its read fails rather than sent as a zero, because the app
    // tells those apart and they mean opposite things: no hour at all is passed over in
    // silence, and an hour of 0 is midnight.
    s += "function " + g + ".World()\n";
    s += "\tlocal parts = {}\n";
    s += "\tlocal function add(name, fn)\n";
    s += "\t\tlocal ok, got = pcall(fn)\n";
    s += "\t\tif ok and type(got) == \"number\" then\n";
    s += "\t\t\tparts[#parts + 1] = \" \" .. name .. \"=\" .. tostring(got)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // GetWorldHourOfDay, not GetTimeOfDayHour: the latter is registered on Entity only, and
    // on none of Calendar, System, Game, Script or XGenAIModule -- all six were probed and
    // came back nil.
    s += "\tif Calendar ~= nil and Calendar.GetWorldHourOfDay ~= nil then\n";
    s += "\t\tadd(\"hour\", function() return Calendar.GetWorldHourOfDay() end)\n";
    s += "\tend\n";
    // 0 is dry and 1 is heavy rain. Cloud cover and wind have no reachable getter, so rain
    // intensity is the whole of what the sky can be asked.
    s += "\tif EnvironmentModule ~= nil and EnvironmentModule.GetRainIntensity ~= nil then\n";
    s += "\t\tadd(\"rain\", function() return EnvironmentModule.GetRainIntensity() end)\n";
    s += "\tend\n";
    s += "\treturn table.concat(parts)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Doing(npc)\n";
    s += "\tlocal parts = {}\n";
    s += "\tlocal function add(text) parts[#parts + 1] = text end\n";
    s += "\tadd(\"animstate=\" .. tostring(" + g + ".Anim(npc)))\n";
    // Both answer, both were false for everyone awake and alone, so they are kept for
    // the two cases the fragment name alone would not settle: a sleeper should be woken
    // rather than greeted, and one already mid-conversation is being interrupted.
    s += "\tif npc.soul ~= nil then\n";
    s += "\t\tadd(" + g + ".Try(\"asleep\", function()\n";
    s += "\t\t\treturn npc.soul:HasScriptContext(\"speech_sleeping\")\n";
    s += "\t\tend))\n";
    s += "\t\tadd(" + g + ".Try(\"npc2npc\", function()\n";
    s += "\t\t\treturn npc.soul:HasScriptContext(\"speech_npcToNpcDialogActive\")\n";
    s += "\t\tend))\n";
    // Contexts are the one soul read already proven to answer, and these are the few of
    // the 776 that say something a conversation could use. None of them says where an NPC
    // is headed -- there is no such context, which is itself the answer to that question.
    s += "\t\tfor _, name in ipairs({\"situation_isDrunk\", \"crime_sleeping\",\n";
    s += "\t\t\t\t\"activity_seller\", \"activity_cityWalk_standing\",\n";
    s += "\t\t\t\t\"behavior_meditation\", \"situation_beggar\"}) do\n";
    s += "\t\t\tlocal ok, got = pcall(function()\n";
    s += "\t\t\t\treturn npc.soul:HasScriptContext(name)\n";
    s += "\t\t\tend)\n";
    // Only the true ones. Six false readings on every line would bury the animation.
    s += "\t\t\tif ok and got == true then add(\"ctx:\" .. name) end\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // The last read in WHGame.dll that might name what a soul is busy with. It sits
    // directly beside the literal string "XGen AI function" and HasSoulTag, so it is an
    // XGenAIModule call, but no tag vocabulary exists in any table -- so the point of
    // trying it with a plausible tag is the error it raises, which says the arity and
    // whether the tag argument is even a string.
    s += "\tadd(" + g + ".Reach(\"tag\", XGenAIModule, \"HasBehaviorTag\"))\n";
    s += "\treturn table.concat(parts, \" \")\n";
    s += "end\n";
    s += "\n";
    // Whether Lua can read Henry's journal. The binds exist on paper
    // (QuestSystem.IsQuestCompleted and friends on C_ScriptBindQuest) and are
    // rumoured not to be a global until a save is in the world -- the same late
    // arrival as HUD. One look at anyone, plus one pass at install, is enough to
    // settle both moments. Names are guesses from soul prefixes and appearance
    // folders; a raised call still tells us the global was there.
    //
    // The global may be a table or userdata, so it is probed as long as it is not
    // nil. Dot and colon are both tried on the first name: the docs write a dot
    // and CryEngine userdata often wants a colon.
    s += "function " + g + ".QuestProbe(tag, npc, user)\n";
    s += "\tlocal key = \"questprobe-\" .. tag\n";
    s += "\tif " + g + ".logged[key] then return end\n";
    s += "\t" + g + ".logged[key] = true\n";
    s += "\tlocal function dump(label, call) " + g +
        ".Log(\"BRIDGE quest \" .. tag .. \" \" .. " + g + ".Try(label, call)) end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. tag .. \" begin\")\n";
    s += "\tlocal found = {}\n";
    s += "\tfor k, v in pairs(_G) do\n";
    s += "\t\tlocal n = tostring(k)\n";
    s += "\t\tif string.find(string.lower(n), \"quest\") then\n";
    s += "\t\t\tfound[#found + 1] = n .. \":\" .. type(v)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\ttable.sort(found)\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. tag .. \" globals \" ..\n";
    s += "\t\t((#found > 0) and table.concat(found, \" \") or \"none\"))\n";
    s += "\tdump(\"QuestSystem\", function() return QuestSystem end)\n";
    s += "\tdump(\"Quest\", function() return Quest end)\n";
    s += "\tdump(\"player\", function() return player end)\n";
    s += "\tdump(\"HUD\", function() return HUD end)\n";
    s += "\tdump(\"Game\", function() return Game end)\n";
    s += "\tdump(\"System\", function() return System end)\n";
    s += "\tdump(\"XGenAIModule\", function() return XGenAIModule end)\n";
    s += "\tdump(\"UIAction\", function() return UIAction end)\n";
    s += "\tdump(\"ItemManager\", function() return ItemManager end)\n";
    s += "\tdump(\"DialogUtils\", function() return DialogUtils end)\n";
    s += "\tdump(\"Variables\", function() return Variables end)\n";
    s += "\tdump(\"GameToken\", function() return GameToken end)\n";
    s += "\tdump(\"GameUtils\", function() return GameUtils end)\n";
    s += "\tdump(\"Database\", function() return Database end)\n";
    s += "\tdump(\"DialogModule\", function() return DialogModule end)\n";
    s += "\tdump(\"GetGlobal(talk)\", function() return Variables.GetGlobal(" + g + ".talkVar) end)\n";
    s += "\tdump(\"questTable\", function()\n";
    s += "\t\tDatabase.LoadTable(\"quest\")\n";
    s += "\t\tlocal info = Database.GetTableInfo(\"quest\")\n";
    s += "\t\treturn info and info.LineCount\n";
    s += "\tend)\n";
    s += "\tdump(\"GameToken.GetToken(quest)\", function() return GameToken.GetToken(\"quest\") end)\n";
    s += "\tlocal qs = rawget(_G, \"QuestSystem\")\n";
    s += "\tif qs ~= nil then\n";
    s += "\t\tdump(\"IsQuestCompleted.dot\", function()\n";
    s += "\t\t\treturn qs.IsQuestCompleted(\"kutnohorskyTurnaj\")\n";
    s += "\t\tend)\n";
    s += "\t\tdump(\"IsQuestCompleted.colon\", function()\n";
    s += "\t\t\treturn qs:IsQuestCompleted(\"kutnohorskyTurnaj\")\n";
    s += "\t\tend)\n";
    s += "\t\tlocal names = {\n";
    s += "\t\t\t\"kutnohorskyTurnaj\", \"KuttenbergTournament\", \"q_kutnohorskyTurnaj\",\n";
    s += "\t\t\t\"storm\", \"Storm\", \"bourka\", \"drak\", \"finale\",\n";
    s += "\t\t\t\"kralovskeStribro\", \"hromovyKamen\", \"duels\",\n";
    s += "\t\t}\n";
    s += "\t\tfor _, name in ipairs(names) do\n";
    s += "\t\t\tdump(\"IsQuestCompleted(\" .. name .. \")\", function()\n";
    s += "\t\t\t\treturn qs.IsQuestCompleted(name)\n";
    s += "\t\t\tend)\n";
    s += "\t\t\tdump(\"IsQuestStarted(\" .. name .. \")\", function()\n";
    s += "\t\t\t\treturn qs.IsQuestStarted(name)\n";
    s += "\t\t\tend)\n";
    s += "\t\t\tdump(\"GetActiveObjectives(\" .. name .. \")\", function()\n";
    s += "\t\t\t\treturn qs.GetActiveObjectives(name)\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\t\tdump(\"IsObjectiveCompleted_1arg\", function()\n";
    s += "\t\t\treturn qs.IsObjectiveCompleted(\"kutnohorskyTurnaj\")\n";
    s += "\t\tend)\n";
    s += "\t\tdump(\"IsObjectiveCompleted_2arg\", function()\n";
    s += "\t\t\treturn qs.IsObjectiveCompleted(\"kutnohorskyTurnaj\", \"win\")\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tlocal p = user\n";
    s += "\tif p == nil then p = rawget(_G, \"player\") end\n";
    s += "\tif p ~= nil and p.soul ~= nil then\n";
    s += "\t\tdump(\"player.GetId\", function() return p.soul:GetId() end)\n";
    s += "\t\tdump(\"player.GetStatLevel(spc)\", function() return p.soul:GetStatLevel(\"spc\") end)\n";
    s += "\t\tdump(\"player.GetSocialClass\", function() return p.soul:GetSocialClass() end)\n";
    s += "\t\tlocal oksc, sc = pcall(function() return p.soul:GetSocialClass() end)\n";
    s += "\t\tif oksc and type(sc) == \"table\" then\n";
    s += "\t\t\tfor _, field in ipairs({\"Id\", \"Name\", \"Wealth\", \"Paleness\", \"Roughness\", \"SoulCrimeRoleId\"}) do\n";
    s += "\t\t\t\tdump(\"social.\" .. field, function() return sc[field] end)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tdump(\"soul.HasPerk\", function() return p.soul.HasPerk end)\n";
    s += "\t\tdump(\"soul.HasSoulTag\", function() return p.soul.HasSoulTag end)\n";
    s += "\t\tdump(\"soul.GetPerks\", function() return p.soul.GetPerks end)\n";
    s += "\t\tdump(\"soul.HasScriptContext\", function() return p.soul.HasScriptContext end)\n";
    s += "\t\tdump(\"HasPerk(dummy)\", function() return p.soul:HasPerk(\"00000000-0000-0000-0000-000000000000\") end)\n";
    s += "\t\tdump(\"HasSoulTag(dummy)\", function() return p.soul:HasSoulTag(\"moonshine\") end)\n";
    s += "\t\tlocal mt = getmetatable(p.soul)\n";
    s += "\t\tdump(\"soul.metatable\", function() return mt end)\n";
    s += "\t\tif type(mt) == \"table\" then\n";
    s += "\t\t\tlocal keys = {}\n";
    s += "\t\t\tfor k, v in pairs(mt) do keys[#keys + 1] = tostring(k) .. \":\" .. type(v) end\n";
    s += "\t\t\ttable.sort(keys)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. tag .. \" soul.mt \" ..\n";
    s += "\t\t\t\t((#keys > 0) and table.concat(keys, \" \") or \"empty\"))\n";
    s += "\t\t\tlocal idx = mt.__index\n";
    s += "\t\t\tif type(idx) == \"table\" then\n";
    s += "\t\t\t\tlocal ikeys = {}\n";
    s += "\t\t\t\tfor k, v in pairs(idx) do\n";
    s += "\t\t\t\t\tlocal n = tostring(k)\n";
    s += "\t\t\t\t\tif string.find(string.lower(n), \"perk\") or string.find(string.lower(n), \"quest\")\n";
    s += "\t\t\t\t\t\tor string.find(string.lower(n), \"tag\") or string.find(string.lower(n), \"relat\")\n";
    s += "\t\t\t\t\t\tor string.find(string.lower(n), \"social\") then\n";
    s += "\t\t\t\t\t\tikeys[#ikeys + 1] = n .. \":\" .. type(v)\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\ttable.sort(ikeys)\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. tag .. \" soul.index \" ..\n";
    s += "\t\t\t\t\t((#ikeys > 0) and table.concat(ikeys, \" \") or \"none\"))\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif npc ~= nil and npc.soul ~= nil then\n";
    s += "\t\t\tdump(\"GetRelationship\", function()\n";
    s += "\t\t\t\treturn npc.soul:GetRelationship(p.soul:GetId())\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. tag .. \" end\")\n";
    s += "end\n";
    s += "\n";
    // The map, listened to (bugs.txt 21 Nov 2026: fast travel from the map to a quest
    // marker in the same town). The game's map is the ApseMap UI element
    // (Libs/UI/UIElements/ApseMap.xml), and its events reach Lua through
    // UIAction.RegisterElementListener: OnDoubleClicked(Id), OnHighlightFastTravelPoint(Id,
    // Text), OnUnhighlightFastTravelPoint, OnCursorOnActiveAreaChanged, OnUpdatingChanged;
    // its arrays (QuestMarkers, PoiMarkers) through UIAction.GetArray. Whether the
    // double-click is raised for a quest marker and not only a fast travel point, and what
    // the Id of one is, is what this probe is for: every event the element raises is
    // logged with its arguments, and on OnDoubleClicked the quest marker array is read and
    // its first values logged, so the next session with the map opened says what Lua can
    // see. Nothing is done with any of it yet. Registered once a run, from the first world.
    s += g + ".mapProbed = false\n";
    s += g + ".MapListener = {}\n";
    s += "function " + g + ".MapListener:OnMapEvent(element, instance, event, args)\n";
    s += "\tlocal parts = {}\n";
    s += "\tif type(args) == \"table\" then\n";
    s += "\t\tfor k, v in pairs(args) do parts[#parts + 1] = tostring(k) .. \"=\" .. tostring(v) end\n";
    s += "\telseif args ~= nil then\n";
    s += "\t\tparts[1] = tostring(args)\n";
    s += "\tend\n";
    s += "\ttable.sort(parts)\n";
    s += "\tif tostring(event) ~= \"OnUpdateTooltip\" then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE map \" .. tostring(element) .. \"/\" .. tostring(instance) .. \" \" ..\n";
    s += "\t\t\ttostring(event) .. \" \" .. table.concat(parts, \" \"))\n";
    s += "\tend\n";
    s += "\tif tostring(event) == \"OnDoubleClicked\" then\n";
    s += "\t\tfor _, name in ipairs({ \"QuestMarkers\", \"PoiMarkers\" }) do\n";
    s += "\t\t\tlocal ok, got = pcall(function() return UIAction.GetArray(\"ApseMap\", -1, name) end)\n";
    s += "\t\t\tif not ok then\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE map \" .. name .. \" raised \" .. tostring(got))\n";
    s += "\t\t\telseif type(got) ~= \"table\" then\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE map \" .. name .. \" is \" .. type(got))\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\tlocal head = {}\n";
    s += "\t\t\t\tfor i = 1, math.min(#got, 24) do head[i] = tostring(got[i]) end\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE map \" .. name .. \" \" .. #got .. \" values: \" .. table.concat(head, \" | \"))\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tpcall(function() if " + g + ".AutopilotOnMapEvent then " + g + ".AutopilotOnMapEvent(event, args, instance) end end)\n";
    s += "end\n";
    s += "function " + g + ".MapProbe()\n";
    s += "\tif " + g + ".mapProbed then return end\n";
    s += "\t" + g + ".mapProbed = true\n";
    s += "\tif UIAction == nil or UIAction.RegisterElementListener == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE map no UIAction.RegisterElementListener; the map is not listened to\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tUIAction.RegisterElementListener(" + g + ".MapListener, \"ApseMap\", -1, \"\", \"OnMapEvent\")\n";
    s += "\tend)\n";
    s += "\t" + g + ".Log(\"BRIDGE map listener on ApseMap -> \" .. tostring(ok) .. \" \" .. tostring(err))\n";
    s += "end\n";
    s += "\n";
	// STORM assigns roles when a soul is created, so a save made before this mod
    // was enabled has souls our rules never touched, and the dialogue has nobody
    // to speak it. Granting the metarole is what reaches those souls, and it is
    // what has to happen before the request rather than after a failure: asking
    // first and granting later cost several seconds of a player pressing a button
    // and watching nothing happen.
    //
    // It has to be the metarole and not the role, because AddMetaRoleByName is the
    // only runtime grant there is, and granting a metarole is what makes the roles
    // beneath it speakable. Passing the metarole as RequestDialog's roles override
    // instead would avoid a lasting change to the soul, and was measured not to
    // work, so the lasting change is the price of reaching an old save.
    //
    // A grant used to be remembered per soul so the wrapper could tell our Talk prompt
    // from a real one. It no longer needs to: the held dialogue is gated shut between
    // conversations, so the base game never offers a prompt on our account.
    s += "function " + g + ".GrantName(npc, name)\n";
    s += "\tlocal ok, ret = pcall(function() return npc.soul:AddMetaRoleByName(name) end)\n";
    s += "\t" + g + ".Log(\"  AddMetaRoleByName(\" .. name .. \") ok=\" .. tostring(ok) ..\n";
    s += "\t\t\" ret=\" .. tostring(ret))\n";
    s += "\treturn ok\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Grant(npc)\n";
    s += "\tif npc.soul == nil or npc.soul.AddMetaRoleByName == nil then\n";
    s += "\t\t" + g + ".Log(\"  no soul:AddMetaRoleByName on this entity\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".GrantName(npc, " + g + ".metarole)\n";
    s += "\tif not " + g + ".HasMeta(npc, " + g + ".metarole) then\n";
    s += "\t\t" + g + ".GrantName(npc, " + g + ".role)\n";
    s += "\t\t" + g + ".GrantName(npc, " + g + ".role .. \"_MUZ\")\n";
    s += "\t\t" + g + ".GrantName(npc, " + g + ".role .. \"_ZENA\")\n";
    s += "\tend\n";
    s += "\tlocal sid = " + g + ".SoulName(npc)\n";
    s += "\tlocal qIdx = sid ~= nil and " + g + ".qaNpcs and " + g + ".qaNpcs[sid] or 0\n";
    s += "\tif qIdx > 0 then\n";
    s += "\t\tlocal qsh = qIdx % " + std::to_string(kQaDialogueShards) + "\n";
    s += "\t\tlocal qm = \"MOONSHINE_QA_\" .. tostring(qsh) .. \"_META\"\n";
    s += "\t\t" + g + ".GrantName(npc, qm)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // RequestDialog, which is what opened the focused session with the camera the
    // one time this worked. monologRequest by alias replaced it for a while and
    // never spoke, including for a line the game ships, so the request was not the
    // thing that needed changing.
    //
    // The fifth argument is bRequestChat: false asks for the focused session rather
    // than an ambient chat bubble.
    s += "function " + g + ".Attempt(npc, user)\n";
    s += "\tlocal ok, ret = pcall(function()\n";
    s += "\t\treturn npc.actor:RequestDialog(user.id, \"\", false, true, false)\n";
    s += "\tend)\n";
    s += "\t" + g + ".Log(\"  RequestDialog -> \" ..\n";
    s += "\t\t(ok and tostring(ret) or (\"raised \" .. tostring(ret))))\n";
    s += "\treturn ok\n";
    s += "end\n";
    s += "\n";
    // RequestDialog only queues the request. The NPC's own behaviour tree is what
    // runs it, via an unconditional loop in AI/npc/basic/switch/switch.xml feeding
    // dialogMailbox into handleDialog, and that fails quietly when no dialogue
    // matches the soul's roles. So the return value only says the request was
    // accepted, and IsInDialog is the one honest signal, which has to be read a
    // little later rather than off the call.
    //
    // ForceDialog is deliberately not the last resort here. It does start a
    // dialogue, but it starts whichever one the engine resolves rather than ours,
    // so a success would say nothing about our content.
    // Plain distance, not CanInteractWith. That call is the menu's question -- can
    // this be interacted with right now -- and it goes false as soon as the player
    // looks away, which ended conversations two seconds in while the player was
    // still standing there.
    //
    // Failing to measure is not the same as having left, so an unanswerable
    // position check keeps the conversation and leaves the slot budget as the
    // backstop.
    s += "function " + g + ".Near()\n";
    s += "\tlocal npc = " + g + ".npc\n";
    s += "\tif npc == nil then return false end\n";
    s += "\tlocal ok, gap = pcall(function()\n";
    s += "\t\tlocal a = npc:GetWorldPos()\n";
    s += "\t\tlocal b = player:GetWorldPos()\n";
    s += "\t\tlocal dx, dy, dz = a.x - b.x, a.y - b.y, a.z - b.z\n";
    s += "\t\treturn math.sqrt(dx * dx + dy * dy + dz * dz)\n";
    s += "\tend)\n";
    s += "\tif not ok or type(gap) ~= \"number\" then return true end\n";
    s += "\t" + g + ".gap = gap\n";
    s += "\treturn gap <= " + g + ".range\n";
    s += "end\n";
    s += "\n";
    // In a conversation, which a line Henry is saying to himself is not: the engine has
    // IsInDialog up on the player for the whole of a bark of his own (self_talk_pass on
    // wl1, 16 Nov 2026: up 0.1 s after SelfTalk's token and down 5.6 s on for a 5.4 s line),
    // and everything that asks this is asking whether somebody is talking with him. So
    // while a line of his is reckoned to be up (SelfTalking) the answer is no -- except
    // inside the app's own conversation, where the engine's word is taken as it always
    // was (Begin cuts his line short first). A talk of the game's own opened in those
    // few seconds is not seen until they are over; what the mod itself starts in them
    // waits them out or cuts the line (the bedside's Talk, the man turning on Henry).
    s += "function " + g + ".InDialog()\n";
    s += "\tlocal ok, got = pcall(function() return player.human:IsInDialog() end)\n";
    s += "\tif not (ok and got == true) then return false end\n";
    s += "\tif " + g + ".active then return true end\n";
    s += "\treturn not " + g + ".SelfTalking()\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Call(label, fn)\n";
    s += "\tlocal ok, ret = pcall(fn)\n";
    s += "\t" + g + ".Log(\"  \" .. label .. \" -> \" ..\n";
    s += "\t\t(ok and tostring(ret) or (\"raised \" .. tostring(ret))))\n";
    s += "\treturn ok and ret\n";
    s += "end\n";
    s += "\n";
    // Words can reach the caption without a session. That is the failure a player
    // reports as "Foo N but no camera": RequestDialog returned true, the overlay
    // wrote, and IsInDialog stayed false. Give the behaviour tree a beat to pick
    // the request up, then try the other doors that still name our own dialogue.
    // ForceDialog and a SMLOUVANI grant are not among them: both start whichever
    // prompt the engine already has for this soul, which is how a kostkar's choice
    // menu appeared instead of the focused camera.
    s += "function " + g + ".PushCamera()\n";
    s += "\tif " + g + ".pushed then return end\n";
    s += "\t" + g + ".pushed = true\n";
    s += "\tlocal npc, user = " + g + ".npc, " + g + ".user\n";
    s += "\tif npc == nil or user == nil then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE camera retry, still not in dialog\")\n";
    s += "\t" + g + ".Call(\"RequestDialog override\", function()\n";
    s += "\t\treturn npc.actor:RequestDialog(user.id, " + g + ".metarole, false, true, false)\n";
    s += "\tend)\n";
    s += "\tif " + g + ".InDialog() then return end\n";
    s += "\tlocal human = player.human\n";
    s += "\tif human ~= nil and human.ReadyForDialogWithRoles ~= nil then\n";
    s += "\t\t" + g + ".Call(\"ReadyForDialogWithRoles(npc, metarole)\", function()\n";
    s += "\t\t\treturn human:ReadyForDialogWithRoles(npc.id, " + g + ".metarole)\n";
    s += "\t\tend)\n";
    s += "\t\tif " + g + ".InDialog() then return end\n";
    s += "\t\t" + g + ".Call(\"ReadyForDialogWithRoles(metarole)\", function()\n";
    s += "\t\t\treturn human:ReadyForDialogWithRoles(" + g + ".metarole)\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Reading a turn is also how we learn it exists, since there is no way to ask
    // whether a path is there. A file that has not been written yet either hands
    // back nothing or raises, and both mean the same thing: not ready.
    // Said once each, at the first conversation, because a turn that cannot be read
    // is otherwise indistinguishable from one that has not been written: both leave
    // the pump quietly looking. Two ways in are tried, since which of them a retail
    // build exposes is not something the shipped files settle -- the game's own
    // LoadTextFile call sits inside a block its master build comments out, and
    // LoadScript is the one that mods are themselves loaded through.
    // The turn number is substituted rather than formatted: one of the paths is
    // %USER%, which the engine expands itself and string.format would read as a
    // format specifier it does not have.
    // Where the engine is willing to look for a file, which is the mod's to manage rather
    // than the player's to configure, because leaving it configured has a price.
    //
    // sys_PakPriority is 2 in this build: pak only, disk never consulted. That is the real
    // reason a loose file looked unreadable, and it is also why level loading is as quick
    // as it is. Setting it to 0 in a cfg bought the reading and cost about seven seconds of
    // every load; 1, which is pak first and disk second, still cost three and a half, since
    // the load asks for thousands of files no pak holds and each miss then goes to disk.
    //
    // A conversation opens a handful of files and a load opens tens of thousands, so 1 is
    // held for the length of a conversation and given back after it.
    s += g + ".diskRead = 1\n";
    s += g + ".diskRest = 2\n";
    s += g + ".diskWas = nil\n";
    // Whether the setting is ours to move at all -- see DiskStart.
    s += g + ".diskHold = false\n";
    // Whether a conversation has opened it for reading yet (Begin, Step).
    s += g + ".diskOn = false\n";
    s += "\n";
    // `quiet` is for the console pump, which moves it and back once a second (Console) and
    // would otherwise fill the log with the two lines.
    s += "function " + g + ".Disk(value, quiet)\n";
    s += "\tif not " + g + ".diskHold or System.SetCVar == nil then return end\n";
    s += "\tpcall(function() System.SetCVar(\"sys_PakPriority\", value) end)\n";
    s += "\tlocal got = nil\n";
    s += "\tif System.GetCVar ~= nil then\n";
    s += "\t\tpcall(function() got = System.GetCVar(\"sys_PakPriority\") end)\n";
    s += "\tend\n";
    // A second road, because a cvar the engine guards is set from a console line and not
    // from Lua, and which of the two this one answers to is not something the shipped
    // files settle. Only tried when the first did not take, and the log says what stuck
    // either way -- a value that will not move is the difference between a conversation
    // with words in it and one without.
    s += "\tif tostring(got) ~= tostring(value) and System.ExecuteCommand ~= nil then\n";
    s += "\t\tpcall(function() System.ExecuteCommand(\"sys_PakPriority \" .. value) end)\n";
    s += "\t\tif System.GetCVar ~= nil then\n";
    s += "\t\t\tpcall(function() got = System.GetCVar(\"sys_PakPriority\") end)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif quiet and tostring(got) == tostring(value) then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE asked for sys_PakPriority \" .. value ..\n";
    s += "\t\t\", it reads \" .. tostring(got))\n";
    s += "end\n";
    s += "\n";
    // Run once at load, before the first level load, which is the whole point of doing it
    // here rather than in a cfg the engine reads before either.
    //
    // 0 is left alone wherever it is found: disk first is what a loose file needs to
    // override a pak that holds the same path, so a player who set it wanted it, and
    // lowering it would break whatever wanted it -- the mod's own font override included.
    s += "function " + g + ".DiskStart()\n";
    s += "\tif System.GetCVar ~= nil then\n";
    s += "\t\tpcall(function() " + g + ".diskWas = System.GetCVar(\"sys_PakPriority\") end)\n";
    s += "\tend\n";
    s += "\tif " + g + ".diskWas == nil or tostring(" + g + ".diskWas) == \"0\" then\n";
    s += "\t\t" + g + ".Log(\"sys_PakPriority reads \" .. tostring(" + g + ".diskWas) ..\n";
    s += "\t\t\t\", leaving it where it is\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".diskHold = true\n";
    s += "\t" + g + ".Disk(" + g + ".diskRest)\n";
    s += "end\n";
    s += "\n";
    // The frame rate while a conversation is up. The app's voice engine runs on the same
    // cores and the same power budget as the game, and the game at 60 fps leaves it half
    // of real time: 11 Oct 2026 on the Windows laptop, a 6 s line took 11.6 s to make and the first word
    // came after 4.5 s, while with the game held to 30 fps the same line took 6.3 s and
    // the first word came after 2.2 s -- the game's share fell from five cores to under
    // two and the GPU from 100 W to 60, and both are what the engine was short of. A
    // dialogue is a standing camera, so the trade is made for its length and given back
    // on the way out, like Disk. The player's own cap is read first: one already at or
    // under ours is left alone, and 0 (no cap) is moved like any higher number. Whatever
    // was there is what comes back.
    s += g + ".framesTalk = 30\n";
    s += g + ".framesWas = nil\n";
    s += "\n";
    // The same two roads as Disk: Lua's SetCVar, then the console line when that did not
    // take, and a log line saying what stuck.
    s += "function " + g + ".Frames(value)\n";
    s += "\tif System.SetCVar == nil then return end\n";
    s += "\tpcall(function() System.SetCVar(\"sys_MaxFPS\", value) end)\n";
    s += "\tlocal got = nil\n";
    s += "\tif System.GetCVar ~= nil then\n";
    s += "\t\tpcall(function() got = System.GetCVar(\"sys_MaxFPS\") end)\n";
    s += "\tend\n";
    s += "\tif tostring(got) ~= tostring(value) and System.ExecuteCommand ~= nil then\n";
    s += "\t\tpcall(function() System.ExecuteCommand(\"sys_MaxFPS \" .. value) end)\n";
    s += "\t\tif System.GetCVar ~= nil then\n";
    s += "\t\t\tpcall(function() got = System.GetCVar(\"sys_MaxFPS\") end)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE asked for sys_MaxFPS \" .. value .. \", it reads \" .. tostring(got))\n";
    s += "end\n";
    s += "\n";
    // At Begin. framesWas is what FramesRest gives back, and nil when nothing was moved.
    // A hold already in place (a voiced dialogue of the game's own, VoicedFrames) is kept
    // as it is: what it read first is what the player had, and FramesRest gives it back.
    s += "function " + g + ".FramesHold()\n";
    s += "\tif " + g + ".framesWas ~= nil then return end\n";
    s += "\tif System.GetCVar == nil then return end\n";
    s += "\tlocal was = nil\n";
    s += "\tpcall(function() was = System.GetCVar(\"sys_MaxFPS\") end)\n";
    s += "\tlocal n = tonumber(was)\n";
    s += "\tif n == nil then return end\n";
    s += "\tif n > 0 and n <= " + g + ".framesTalk then return end\n";
    s += "\t" + g + ".framesWas = n\n";
    s += "\t" + g + ".Frames(" + g + ".framesTalk)\n";
    s += "end\n";
    s += "\n";
    // At Leave, the only way out of a conversation, so the cap never outlives one.
    s += "function " + g + ".FramesRest()\n";
    s += "\tlocal was = " + g + ".framesWas\n";
    s += "\tif was == nil then return end\n";
    s += "\t" + g + ".framesWas = nil\n";
    s += "\t" + g + ".Frames(was)\n";
    s += "end\n";
    s += "\n";
    // The same trade for a dialogue of the game's own that the app is voicing (the rows
    // emit.cpp rewrites to call Voice): the engine runs on the same GPU as the game, and
    // uncapped the game had enough of it that a line came out in pieces -- the stutter
    // through Paul Schmidt's lines, 12 Oct 2026, where the Begin road's cap never applied.
    // Held from the first Voice call, and given back once the dialogue has closed and a
    // few seconds have passed since the last line was asked for, so the last line is made
    // under the cap too. One chain of timers at a time, as Console does it; a Moonshine
    // conversation taking over mid-way leaves the hold to its own Leave.
    // The disk too (Disk): the mouth's cues are loose files beside the turns, and with
    // sys_PakPriority at its pak-only rest the engine never sees one -- Paul Schmidt's
    // Talk (notes.md 14 Oct 2026) armed every line and found no cue in 600 polls while
    // the app had written each within a second. Opened with the first line and given back
    // with the frames; a conversation of ours taking over mid-way owns it from there, and
    // its Leave gives it back. The console's once-a-second poll (Console), which opens and
    // shuts the disk round its own read between conversations, leaves it alone while this
    // holds it: the first build of this had the hold undone within a second.
    s += g + ".voicedGen = 0\n";
    s += g + ".voicedAt = -1\n";
    s += g + ".voicedDisk = false\n";
    s += "function " + g + ".VoicedFrames()\n";
    s += "\t" + g + ".voicedAt = " + g + ".Now()\n";
    s += "\tif " + g + ".framesWas == nil then " + g + ".FramesHold() end\n";
    s += "\tif not " + g + ".voicedDisk then\n";
    s += "\t\t" + g + ".voicedDisk = true\n";
    s += "\t\t" + g + ".Disk(" + g + ".diskRead)\n";
    s += "\tend\n";
    s += "\t" + g + ".voicedGen = " + g + ".voicedGen + 1\n";
    s += "\tlocal gen = " + g + ".voicedGen\n";
    s += "\tlocal function tick()\n";
    s += "\t\tif gen ~= " + g + ".voicedGen then return end\n";
    // A session opened over the Talk: its own caption takes over (Begin hides the game's,
    // Leave gives it back), so the Talk's is simply let go of.
    s += "\t\tif " + g + ".active then " + g + ".voicedDisk = false; " + g + ".talkCaption = false; " + g + ".lineGen = " + g + ".lineGen + 1 return end\n";
    // The Talk's caption goes the moment the Talk does, not with the frames four seconds on
    // -- and so does the voice: "BRIDGE talk over", once, the moment the dialogue that was
    // up is not, which the app takes as it takes a conversation's end and hushes the lines
    // still queued (bugs.txt 22 Nov 2026: the talk went on audibly after the view had
    // closed, especially after skipping -- a tap through the last row ends the Talk, and
    // the answer queued behind Henry's line, or a line longer in the voice than in the
    // game's reckoning, played on to nobody; nothing told the app the Talk had gone). Only
    // after the dialogue has been seen up (talkIn), so a tick before the game has it open
    // does not pass for its end; the mouth goes with it. Polled four times a second for
    // this, where once was enough for the frames.
    s += "\t\tif " + g + ".InDialog() then\n";
    s += "\t\t\t" + g + ".talkIn = true\n";
    s += "\t\telse\n";
    s += "\t\t\tpcall(" + g + ".TalkCaptionDown, \"talk over\")\n";
    s += "\t\t\tif " + g + ".talkIn and not " + g + ".talkOverSaid then\n";
    s += "\t\t\t\t" + g + ".talkOverSaid = true\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE talk over\")\n";
    s += "\t\t\t\tpcall(" + g + ".LipStop, \"talk over\")\n";
    s += "\t\t\t\t" + g + ".lipKey = nil\n";
    s += "\t\t\t\t" + g + ".lipQueue = {}\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif " + g + ".Now() - " + g + ".voicedAt < 4 or " + g + ".InDialog() then\n";
    s += "\t\t\tpcall(function() Script.SetTimer(250, tick) end)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"BRIDGE voiced dialogue over, frames given back\")\n";
    s += "\t\tpcall(" + g + ".TalkCaptionDown, \"voiced dialogue over\")\n";
    s += "\t\t" + g + ".FramesRest()\n";
    s += "\t\tif " + g + ".voicedDisk then " + g + ".voicedDisk = false; " + g + ".Disk(" + g + ".diskRest) end\n";
    s += "\t\t" + g + ".LipStop(\"voiced dialogue over\")\n";
    s += "\t\t" + g + ".lipKey = nil\n";
    s += "\t\t" + g + ".lipQueue = {}\n";
    s += "\t\t" + g + ".voicedSoul = nil\n";
    s += "\t\t" + g + ".voicedTalk = false\n";
    s += "\t\t" + g + ".talkIn = false\n";
    s += "\t\t" + g + ".talkOverSaid = false\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(250, tick) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Path(pattern, turn)\n";
    s += "\treturn (string.gsub(pattern, \"#\", tostring(turn)))\n";
    s += "end\n";
    s += "\n";
    // Reading a turn is also how we learn it exists: the words are the file, so a
    // file that is there is a turn that is ready and one that is not raises or hands
    // back nothing. Nothing is spent finding out, which is the difference that
    // matters -- polling for a turn used to mean loading a localization id, and an id
    // loaded is an id used up.
    // quiet is for a caller that looks often and expects to miss: a turn that is not
    // there yet is the usual case while a line is being streamed, not something to log.
    s += "function " + g + ".Fetch(turn, quiet)\n";
    s += "\tif System.LoadTextFile == nil then\n";
    s += "\t\t" + g + ".Log(\"System.LoadTextFile is not bound, nothing can be said\")\n";
    s += "\t\treturn nil\n";
    s += "\tend\n";
    s += "\tlocal patterns = " + g + ".inboxes\n";
    s += "\tif " + g + ".inbox ~= nil then patterns = { " + g + ".inbox } end\n";
    s += "\tfor i = 1, #patterns do\n";
    s += "\t\tlocal path = " + g + ".Path(patterns[i], turn)\n";
    s += "\t\tlocal ok, got = pcall(function() return System.LoadTextFile(path) end)\n";
    s += "\t\tif ok and type(got) == \"string\" and got ~= \"\" then\n";
    s += "\t\t\tif " + g + ".inbox == nil then\n";
    s += "\t\t\t\t" + g + ".inbox = patterns[i]\n";
    s += "\t\t\t\t" + g + ".Log(\"reading turns from \" .. patterns[i])\n";
    s += "\t\t\tend\n";
    // The writer ends the file with a newline and the reader hands back whatever is
    // in it, so the words are trimmed here rather than shown with it.
    s += "\t\t\tlocal words = (string.gsub(got, \"^%s*(.-)%s*$\", \"%1\"))\n";
    s += "\t\t\tif words ~= \"\" then return words end\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // Once per turn rather than once per poll, which is four times a second.
    s += "\tif not quiet and " + g + ".missing[turn] == nil then\n";
    s += "\t\t" + g + ".missing[turn] = true\n";
    s += "\t\t" + g + ".Log(\"turn \" .. turn .. \" is not readable under any inbox\")\n";
    s += "\tend\n";
    s += "\treturn nil\n";
    s += "end\n";
    s += "\n";
    // Whether the app is running: its heartbeat file for this bucket of the clock, or the
    // one either side (the engine's clock steps by 128 seconds, so the edge of a bucket is
    // soft). Looked for under the inbox patterns as a turn is. True when there is no way
    // to tell -- no file reading, no clock -- since a check that cannot be made must not
    // close every conversation.
    // Each way out says why in the log, once per conversation: the first the Windows laptop run (5 Oct
    // 2026, appdown_probe.lua) had the check come back alive from the pump while the same
    // call from a probe step had just said missing, and nothing in the log told which
    // road it took.
    s += "function " + g + ".AppAlive(quiet)\n";
    s += "\tlocal function unchecked(why)\n";
    s += "\t\tif not quiet then " + g + ".Log(\"BRIDGE app heartbeat not checked -- \" .. why) end\n";
    s += "\t\treturn true\n";
    s += "\tend\n";
    s += "\tif System.LoadTextFile == nil then return unchecked(\"no System.LoadTextFile\") end\n";
    s += "\tlocal clock = rawget(_G, \"os\")\n";
    s += "\tif clock == nil or clock.time == nil then return unchecked(\"no os.time\") end\n";
    s += "\tlocal ok, now = pcall(clock.time)\n";
    s += "\tif not ok or type(now) ~= \"number\" then return unchecked(\"os.time gave \" .. tostring(now)) end\n";
    s += "\tlocal bucket = math.floor(now / " + g + ".aliveBucket)\n";
    s += "\tlocal patterns = " + g + ".inboxes\n";
    s += "\tif " + g + ".inbox ~= nil then patterns = { " + g + ".inbox } end\n";
    s += "\tfor _, d in ipairs({ 0, -1, 1 }) do\n";
    s += "\t\tlocal name = string.format(\"alive_%d.txt\", bucket + d)\n";
    s += "\t\tfor i = 1, #patterns do\n";
    s += "\t\t\tlocal path = (string.gsub(patterns[i], \"turn_#%.txt\", name))\n";
    s += "\t\t\tlocal read, got = pcall(function() return System.LoadTextFile(path) end)\n";
    s += "\t\t\tif read and type(got) == \"string\" and got ~= \"\" then\n";
    s += "\t\t\t\tif not quiet then " + g + ".Log(\"BRIDGE app heartbeat \" .. name .. \" under \" .. patterns[i]) end\n";
    s += "\t\t\t\treturn true\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif not quiet then " + g + ".Log(\"BRIDGE app heartbeat missing, looked for alive_\" .. string.format(\"%d\", bucket) .. \".txt and its neighbours\") end\n";
    s += "\treturn false\n";
    s += "end\n";
    s += "\n";
    // Cached companion-app liveness mirrored into gvar('<modid>_app_alive') so Skald menus
    // (giver freeform row, guard find row) and AddConversationAction adapt automatically
    // between Tier 1 (file-only mod) and Tier 2 (companion app running).
    s += g + ".appAliveVar = \"" + lua_escape(app_alive_variable(modid)) + "\"\n";
    s += g + ".appAlive = true\n";
    s += g + ".appAliveCheckedAt = -1\n";
    s += g + ".appAliveCheckPeriod = 5\n";
    s += "function " + g + ".RefreshAppAlive(force)\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tif not force and " + g + ".appAliveCheckedAt >= 0 and (now - " + g + ".appAliveCheckedAt) < " + g + ".appAliveCheckPeriod then\n";
    s += "\t\treturn " + g + ".appAlive\n";
    s += "\tend\n";
    s += "\tlocal first = " + g + ".appAliveCheckedAt < 0\n";
    s += "\tlocal prev = " + g + ".appAlive\n";
    s += "\t" + g + ".appAliveCheckedAt = now\n";
    s += "\tlocal needDisk = not " + g + ".diskOn and not " + g + ".voicedDisk\n";
    s += "\tif needDisk then " + g + ".Disk(" + g + ".diskRead, true) end\n";
    s += "\tlocal alive = " + g + ".AppAlive(not first)\n";
    s += "\tif needDisk then " + g + ".Disk(" + g + ".diskRest, true) end\n";
    s += "\t" + g + ".appAlive = alive\n";
    s += "\tif first or alive ~= prev then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE mode \" .. (alive and \"tier2 (companion app)\" or \"tier1 (file-only)\"))\n";
    s += "\tend\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".appAliveVar, alive and 1 or 0) end)\n";
    s += "\treturn alive\n";
    s += "end\n";
    s += "\n";
    // Nobody is going to answer: say so in the other party's place, bare, and close the
    // conversation once the line has been read (@end, through Heard and EndWhenRead). The
    // turn counter moves as for any line, so an app started afterwards, which reads the
    // count off the log, carries on from the right number.
    // `line` is what the player reads; appDownLine unless the caller knows better (the
    // backstop, with the heartbeat seen, says appBusyLine).
    s += "function " + g + ".AppDown(why, line)\n";
    s += "\tif " + g + ".appDown then return end\n";
    s += "\t" + g + ".appDown = true\n";
    s += "\t" + g + ".Log(\"BRIDGE app down -- \" .. tostring(why))\n";
    s += "\t" + g + ".Say(" + g + ".turn + 1, \"@end \" .. (line or " + g + ".appDownLine), true)\n";
    s += "end\n";
    s += "\n";
    // A development hook: Lua run from hook_N.txt beside the turn files, N counting up
    // from one across the run of the game, looked for once a tick while a conversation is
    // up and once a second otherwise (Console). It is how the caption's behaviour is tried
    // without restarting the game -- what
    // parts two lines, whether the speaker field draws above or beside -- since each such
    // question used to cost a rebuild, a redeploy and a walk back to the NPC. The same
    // numbering as turns, for the same reason: the engine caches a path once read. The
    // folder is the player's own, under their saves, so this runs nothing they did not
    // put there themselves. Errors are logged, and the number moves on regardless, so one
    // bad file cannot jam the next.
    s += "function " + g + ".Hook()\n";
    // 5.1's name for it, which is the engine's Lua, with 5.2's as the fallback.
    s += "\tlocal loadstring = rawget(_G, \"loadstring\") or rawget(_G, \"load\")\n";
    s += "\tif System.LoadTextFile == nil or loadstring == nil then return end\n";
    s += "\tlocal patterns = " + g + ".inboxes\n";
    s += "\tif " + g + ".inbox ~= nil then patterns = { " + g + ".inbox } end\n";
    s += "\tlocal n = " + g + ".hooked + 1\n";
    s += "\tfor i = 1, #patterns do\n";
    s += "\t\tlocal path = " + g + ".Path((string.gsub(patterns[i], \"turn_\", \"hook_\")), n)\n";
    s += "\t\tlocal ok, got = pcall(function() return System.LoadTextFile(path) end)\n";
    s += "\t\tif ok and type(got) == \"string\" and got ~= \"\" then\n";
    s += "\t\t\t" + g + ".hooked = n\n";
    s += "\t\t\tlocal chunk, err = loadstring(got, \"hook_\" .. n)\n";
    s += "\t\t\tif chunk == nil then\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE hook \" .. n .. \" did not parse: \" .. tostring(err))\n";
    s += "\t\t\t\treturn\n";
    s += "\t\t\tend\n";
    s += "\t\t\tlocal ran, why = pcall(chunk)\n";
    s += "\t\t\tif ran then\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE hook \" .. n .. \" ran\" ..\n";
    s += "\t\t\t\t\t(why ~= nil and (\" -- \" .. tostring(why)) or \"\"))\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE hook \" .. n .. \" raised \" .. tostring(why))\n";
    s += "\t\t\tend\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The console: the hook looked for once a second whether or not anybody is being talked
    // to, so that a command typed at the app -- "/goto 27", which writes a hook calling
    // Teleport -- lands while Henry is walking about. A chain of Script.SetTimer ticks, one
    // live chain at a time (consoleGen), armed from the player's OnAction (every key), from
    // GetActions and from Client.OnUpdate (which never came on the Windows laptop, but is kept for a build
    // where it does), and from a command typed at the game's console (ConsoleSaid); re-armed
    // from the same places when the last tick is more than a
    // few seconds old: a timer armed while a save is loading is wiped when the loading ends,
    // and the engine's clock going backwards (a harness reset, a new run) reads as the same.
    // Nothing is done while a conversation is up, since Step pumps the hook itself then.
    //
    // The disk is only consulted while a conversation is up (Disk: sys_PakPriority is pak-only
    // between them, for the sake of load times), so each poll moves it to pak-first for the
    // read and back. Measured (console_probe.lua, 5 Oct 2026): without that, nothing under
    // %USER%/moonshine read at all outside a conversation -- not a hook, not a turn file
    // that had been there all along.
    //
    // Not armed from the world hooks (OnInit, OnLoad), and not polling until the world is
    // loaded: a chain armed at OnInit is wiped when the loading ends, and polling the disk
    // while a save streams in is what the pak-only setting is there to avoid.
    s += "function " + g + ".Console(why)\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tlocal at = " + g + ".consoleAt\n";
    s += "\tif at >= 0 and now >= at and now - at < 4 then return false end\n";
    s += "\tif not " + g + ".AutoLoaded() then return false end\n";
    s += "\t" + g + ".consoleGen = " + g + ".consoleGen + 1\n";
    s += "\tlocal gen = " + g + ".consoleGen\n";
    s += "\t" + g + ".consoleAt = now\n";
    s += "\tlocal function tick()\n";
    s += "\t\tif gen ~= " + g + ".consoleGen then return end\n";
    s += "\t\t" + g + ".consoleAt = " + g + ".Now()\n";
    s += "\t\tif not " + g + ".active and " + g + ".AutoLoaded() then\n";
    // Not moved while a dialogue of the game's own holds it open for the mouth's cues
    // (VoicedFrames): put back to pak-only here, between the mouth's polls, it undid
    // that hold within a second of its taking, and Paul Schmidt's Talk went on finding
    // no cue with the disk nominally open (14 Oct 2026).
    s += "\t\t\tlocal held = " + g + ".voicedDisk\n";
    s += "\t\t\tif not held then " + g + ".Disk(" + g + ".diskRead, true) end\n";
    s += "\t\t\tpcall(" + g + ".Hook)\n";
    s += "\t\t\tif not held then " + g + ".Disk(" + g + ".diskRest, true) end\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Script.SetTimer(1000, tick) end)\n";
    s += "\tend\n";
    s += "\tlocal armed = pcall(function() Script.SetTimer(1000, tick) end)\n";
    s += "\t" + g + ".Log(\"BRIDGE console \" .. (armed and \"armed\" or \"could not arm\") .. \" (\" .. tostring(why) .. \") chain \" .. gen)\n";
    s += "\treturn armed\n";
    s += "end\n";
    s += "\n";
    // The same commands from the game's own console (~), which is where somebody testing
    // by hand is already typing. System.AddCCommand registers a console command whose body
    // is Lua, with %% standing for every word typed after the name, each quoted (the typing
    // probe measured it, mods/kcd2/typing/README.md: con_restricted is 0, so a command with
    // no flags runs). The mod has no quest list with givers' names and routines to hand, and
    // cannot write a file, so the line is put in the log for the app, which answers through
    // a hook (Console::game_lua): the list written back into the log, which the console
    // shows, or the teleport. Nothing is answered when the app is not running, so that is
    // said at once, and nothing is answered before a save is loaded, since the hook pump
    // waits for the world; that is said too.
    s += g + ".consoleCommands = {\n";
    s += "\t{ \"/quests\", \"quests\", \"/quests [word] -- the quests dealt, numbered; with a word, only those that mention it\" },\n";
    s += "\t{ \"/goto\", \"goto\", \"/goto N [target] -- put Henry beside the giver of quest N (needs -devmode); target: the other party\" },\n";
    s += "\t{ \"/enable\", \"enable\", \"/enable N|word|all -- turn quest N (by /quests' number, or a word of its title) and the rest of its story on\" },\n";
    s += "\t{ \"/disable\", \"disable\", \"/disable N|word|all -- turn quest N and the rest of its story off: not offered, no marker\" },\n";
    s += "\t{ \"/help\", \"help\", \"/help -- the moonshine commands\" },\n";
    // The two the mod answers itself, with no app in the loop (verification-plan.md A5):
    // the place Henry stands, and who the camera has in its picture.
    s += "\t{ \"/mark\", \"mark\", \"/mark [label] -- Henry's spot, facing, camera, ground and the souls near him, in the log, to be copied into a quest's fields\" },\n";
    s += "\t{ \"/frame\", \"frame\", \"/frame [soul ...] -- which of these souls (or the nearest) the camera has in frame, and where\" },\n";
    s += "\t{ \"/place\", \"place\", \"/place <soul|henry> [mark] [facing] -- set a soul (or Henry) down on a /mark's spot, or Henry's, turned to Henry (or the mark's way), and hold him there; /place <soul> off lets go\" },\n";
    s += "\t{ \"/stage\", \"stage\", \"/stage <quest> [reset|fight] -- run the quest's staged scene from here, as its carry would (a duel's yard: the fade, Henry on the landing, the man on his spot, his men at Henry's back, held short of the fight unless fight is said); reset alone clears it to be set again\" },\n";
    s += "\t{ \"/ray\", \"ray\", \"/ray [on|off|log] -- toggle the ray-picker debug mode (also LB + A on gamepad; A logs the hit and player coordinates with a session index)\" },\n";
    s += "\t{ \"/order\", \"order\", \"/order <npc> walk|run|sprint <x> <y> [z] | dance [unstance] | stop -- directly command any NPC (spawned or level) to move or play an unstance via mrkev interrupt\" },\n";
    s += "\t{ \"/fetch\", \"fetch\", \"/fetch [on|off|throw [0..1]|debug] -- play stick-fetch with Mutt (also G outdoors, or look at Mutt)\" },\n";
    s += "\t{ \"/nd\", \"nd\", \"/nd [N|id|list] -- teleport Henry to the next dance venue on this level (or #N / matching id)\" },\n";
    s += "\t{ \"/pd\", \"pd\", \"/pd -- teleport Henry to the previous dance venue on this level\" },\n";
    s += "\t{ \"/autowalk\", \"autowalk\", \"/autowalk stop | next | <soul> | <x> <y> [z] [indoors] [private] -- on-foot autopilot travel\" },\n";
    s += "}\n";
    s += "function " + g + ".ConsoleSaid(cmd, ...)\n";
    s += "\tlocal text = \"/\" .. cmd\n";
    s += "\tlocal words = { ... }\n";
    s += "\tfor i = 1, #words do text = text .. \" \" .. tostring(words[i]) end\n";
    s += "\tif cmd == \"mark\" then return " + g + ".Mark(words[1] or \"here\") end\n";
    s += "\tif cmd == \"frame\" then return " + g + ".Frame(\"console\", #words > 0 and words or " + g + ".NearNames()) end\n";
    s += "\tif cmd == \"place\" then return " + g + ".Place(words) end\n";
    s += "\tif cmd == \"stage\" then return " + g + ".Stage(words) end\n";
    s += "\tif cmd == \"ray\" then return " + g + ".RayConsole(words[1]) end\n";
    s += "\tif cmd == \"order\" then return " + g + ".NpcOrderConsole(words) end\n";
    s += "\tif cmd == \"fetch\" then return " + g + ".StickConsole(words) end\n";
    s += "\tif cmd == \"nd\" then return " + g + ".DanceHopConsole(1, words) end\n";
    s += "\tif cmd == \"pd\" then return " + g + ".DanceHopConsole(-1, words) end\n";
    s += "\tif cmd == \"autowalk\" and " + g + ".AutopilotConsole ~= nil then return " + g + ".AutopilotConsole(words) end\n";
    s += "\tif not " + g + ".AutoLoaded() then\n";
    s += "\t\t" + g + ".Log(\"[Moonshine] \" .. text .. \" is answered once a save is loaded\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal needDisk = not " + g + ".diskOn and not " + g + ".voicedDisk\n";
    s += "\tif needDisk then " + g + ".Disk(" + g + ".diskRead, true) end\n";
    s += "\tlocal alive = " + g + ".AppAlive()\n";
    s += "\tif needDisk then " + g + ".Disk(" + g + ".diskRest, true) end\n";
    s += "\tif not alive then\n";
    s += "\t\tif cmd == \"goto\" then return " + g + ".GotoConsole(words) end\n";
    s += "\t\tif cmd == \"quests\" then return " + g + ".QuestsConsole(words) end\n";
    s += "\t\t" + g + ".Log(\"[Moonshine] the conversation app is not running, so nobody can answer \" .. text .. \"; start moonshine_app\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // The switches go first, so the app's list says which quests are on as the save has them.
    s += "\tpcall(" + g + ".SwitchesLine)\n";
    s += "\t" + g + ".Log(\"BRIDGE console line \" .. text)\n";
    s += "\tpcall(" + g + ".Console, \"console\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".ConsoleRegister()\n";
    s += "\tif System.AddCCommand == nil then\n";
    s += "\t\t" + g + ".Log(\"no System.AddCCommand, so the game's console has no /quests\")\n";
    s += "\t\treturn 0\n";
    s += "\tend\n";
    s += "\tlocal n = 0\n";
    s += "\tfor _, c in ipairs(" + g + ".consoleCommands) do\n";
    s += "\t\tlocal name, cmd, help = c[1], c[2], c[3]\n";
    s += "\t\t" + g + "[\"Console_\" .. cmd] = function(...) return " + g + ".ConsoleSaid(cmd, ...) end\n";
    s += "\t\tlocal ok, err = pcall(function() System.AddCCommand(name, \"" + g + ".Console_\" .. cmd .. \"(%%)\", help) end)\n";
    s += "\t\tif ok then n = n + 1 else " + g + ".Log(\"AddCCommand \" .. name .. \" raised \" .. tostring(err)) end\n";
    s += "\tend\n";
    // The quest graph's line to the mod (GraphSaid): a console command of the mod's meant
    // for the graph's ExecuteConsoleString nodes, the way the shipped
    // utils/debug/DelayedConsoleExecution runs its. The node turned out inert in the
    // release build (24 Oct 2026; no graph of ours uses it now), but the command works from
    // Lua and the probes use it. Not the player's: it is not listed in /help and goes
    // nowhere near the app.
    s += "\tpcall(function() System.AddCCommand(\"" + std::string(kGraphCommand) + "\", \"" + g +
         ".GraphSaid(%%)\", \"the quest graph's word to the mod\") end)\n";
    s += "\t" + g + ".Log(\"BRIDGE console registered \" .. n .. \" of \" .. #" + g + ".consoleCommands .. \" commands\")\n";
    s += "\tlocal langText, langAudio = \"\", \"\"\n";
    s += "\tif System ~= nil and System.GetCVar ~= nil then\n";
    s += "\t\tpcall(function() langText = tostring(System.GetCVar(\"g_language\") or \"\") end)\n";
    s += "\t\tpcall(function() langAudio = tostring(System.GetCVar(\"g_languageAudio\") or \"\") end)\n";
    s += "\tend\n";
    s += "\tif langText ~= \"\" or langAudio ~= \"\" then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE lang text=\" .. langText .. \" audio=\" .. langAudio)\n";
    s += "\tend\n";
    s += "\treturn n\n";
    s += "end\n";
    s += "\n";
    // Words for the HUD's info text. Game.SendInfoText takes each space-separated word that
    // does not begin with a digit as a localization id and puts '@' in front of it, so a plain
    // sentence comes out as "@plain @words @here" (seen on wl1, 25 Nov 2026, with every
    // leading character tried: letters, '-', '.', a quote, a no-break space; only a digit was
    // left alone). A no-break space (U+00A0) is not a word break to it and is drawn as a
    // space, so the words are joined with that: the text is one id, shown as itself with one
    // '@' at the front when it starts with a letter and none when it starts with a digit.
    s += "function " + g + ".HudWords(text)\n";
    s += "\treturn (tostring(text):gsub(\" \", \"\\194\\160\"))\n";
    s += "end\n";
    s += "\n";
    // Shows words on the HUD, replacing what was there, for the given seconds.
    s += "function " + g + ".Hud(text, seconds)\n";
    s += "\tpcall(function() Game.SendInfoText(" + g + ".HudWords(text), true, nil, seconds or 4) end)\n";
    s += "end\n";
    s += "\n";
    // A direction in the world as the game's compass reads it. The compass is skewed from
    // the level's axes: north is +x+y and east is +x-y, each over root two (the bearings
    // read off raw x and y were wrong twice in the notes, 18 and 25 Nov 2026). Returns the
    // bearing in degrees clockwise from north and the word for it.
    s += "function " + g + ".Compass(dx, dy)\n";
    s += "\tlocal north = (dx + dy) / math.sqrt(2)\n";
    s += "\tlocal east = (dx - dy) / math.sqrt(2)\n";
    s += "\tif math.abs(north) < 1e-6 and math.abs(east) < 1e-6 then return 0, \"nowhere\" end\n";
    s += "\tlocal deg = math.deg(math.atan2(east, north))\n";
    s += "\tif deg < 0 then deg = deg + 360 end\n";
    s += "\tlocal words = { \"north\", \"north-east\", \"east\", \"south-east\", \"south\", \"south-west\", \"west\", \"north-west\" }\n";
    s += "\tlocal i = math.floor((deg + 22.5) / 45) % 8 + 1\n";
    s += "\treturn deg, words[i]\n";
    s += "end\n";
    s += "\n";
    // The frame check (emit.hpp kFrameWatch*): for each soul named, where its head falls
    // in the camera's picture. Three answers a soul: in frame at x%,y% of the screen (from
    // System.ProjectToScreen's 800x600 canvas, said in hundredths), out of
    // frame (System.IsPointVisible, the frustum), or hidden (System.RayTraceCheck from the
    // camera to the head meets something); and not loaded for a name the world has no
    // entity for. One log line, "BRIDGE frame <label>: cam at X,Y,Z looking <compass> ...",
    // read by the judge and by anyone reading the log; the HUD gets a short form when the
    // console asked. Returns the line.
    s += g + ".frameWatchTickMs = " + std::to_string(kFrameWatchTickMs) + "\n";
    s += g + ".frameWatchMaxMs = " + std::to_string(kFrameWatchMaxMs) + "\n";
    s += g + ".frameCutMetres = " + health_text(kFrameCutMetres) + "\n";
    s += g + ".frameCutDegrees = " + health_text(kFrameCutDegrees) + "\n";
    s += "function " + g + ".Frame(label, names)\n";
    s += "\tlocal cam, dir = nil, nil\n";
    s += "\tpcall(function() cam = System.GetViewCameraPos(); dir = System.GetViewCameraDir() end)\n";
    s += "\tif cam == nil or dir == nil then\n";
    s += "\t\tlocal line = \"BRIDGE frame \" .. tostring(label) .. \": no camera to read\"\n";
    s += "\t\t" + g + ".Log(line)\n";
    s += "\t\treturn line\n";
    s += "\tend\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tlocal _, facing = " + g + ".Compass(dir.x, dir.y)\n";
    s += "\tlocal parts, short = {}, {}\n";
    s += "\tfor _, word in ipairs(names or {}) do\n";
    // The mod's name for a soul, or a prefix, does as well as the entity's (SoulOf).
    s += "\t\tlocal name = " + g + ".SoulOf(word) or word\n";
    s += "\t\tlocal e = nil\n";
    s += "\t\tpcall(function() e = System.GetEntityByName(name) end)\n";
    s += "\t\tlocal who = " + g + ".soulNames[name] or name\n";
    s += "\t\tlocal word\n";
    s += "\t\tif e == nil or e.GetWorldPos == nil then\n";
    s += "\t\t\tword = \"not loaded\"\n";
    s += "\t\telse\n";
    s += "\t\t\tlocal p = e:GetWorldPos()\n";
    s += "\t\t\tlocal head = { x = p.x, y = p.y, z = p.z + " + g + ".followEyeMetres }\n";
    s += "\t\t\tlocal dist = math.sqrt((head.x - cam.x) ^ 2 + (head.y - cam.y) ^ 2 + (head.z - cam.z) ^ 2)\n";
    s += "\t\t\tlocal framed = true\n";
    s += "\t\t\tpcall(function() if System.IsPointVisible(head) == false then framed = false end end)\n";
    // ProjectToScreen answers on the engine's 800x600 virtual canvas, whatever the render
    // size (CryEngine's ScriptBind_System scales the renderer's hundredths by 8 and 6;
    // measured 25 Nov 2026 on wl1 at 2560x1600: a man in the middle of the picture at
    // 460,256, one off the left at -184, one off the right at 3051), so the point is said
    // in hundredths of each.
    s += "\t\t\tlocal sx, sy = nil, nil\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tlocal a, b = System.ProjectToScreen(head)\n";
    s += "\t\t\t\tif type(a) == \"table\" then a, b = a.x, a.y end\n";
    s += "\t\t\t\tif a ~= nil and b ~= nil then sx, sy = a / 8, b / 6 end\n";
    s += "\t\t\tend)\n";
    s += "\t\t\tif sx ~= nil and (sx < 0 or sx > 100 or sy < 0 or sy > 100) then framed = false end\n";
    s += "\t\t\tlocal clear = true\n";
    s += "\t\t\tpcall(function() clear = System.RayTraceCheck(cam, head, e.id, me ~= nil and me.id or e.id) ~= false end)\n";
    s += "\t\t\tlocal _, bearing = " + g + ".Compass(head.x - cam.x, head.y - cam.y)\n";
    s += "\t\t\tif not framed then\n";
    s += "\t\t\t\tword = string.format(\"out of frame, %.1fm to the %s\", dist, bearing)\n";
    s += "\t\t\telseif not clear then\n";
    s += "\t\t\t\tword = string.format(\"hidden, %.1fm to the %s\", dist, bearing)\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\tword = string.format(\"in frame%s, %.1fm\", sx ~= nil and string.format(\" at %.0f%%,%.0f%%\", sx, sy) or \"\", dist)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tparts[#parts + 1] = who .. \" \" .. word\n";
    s += "\t\tshort[#short + 1] = who .. \": \" .. (string.match(word, \"^[^,]+\") or word)\n";
    s += "\tend\n";
    s += "\tlocal line = string.format(\"BRIDGE frame %s: cam at %.1f,%.1f,%.1f looking %s; %s\", tostring(label), cam.x, cam.y, cam.z, facing,\n";
    s += "\t\t#parts > 0 and table.concat(parts, \"; \") or \"nobody asked after\")\n";
    s += "\t" + g + ".Log(line)\n";
    s += "\tif label == \"console\" then\n";
    s += "\t\t" + g + ".Hud(\"camera looking \" .. facing .. \" -- \" .. table.concat(short, \"; \"), 6)\n";
    s += "\tend\n";
    s += "\treturn line\n";
    s += "end\n";
    s += "\n";
    // The camera watched through a staged dialogue (emit.hpp kFrameWatch*): read every tick
    // while the dialogue is up, and the frame line logged again at each cut, labelled
    // "<label> cut N"; the count said when the dialogue is over. One watch at a time per
    // label (frameWatches), so a second call with the same label starts over.
    s += g + ".frameWatches = {}\n";
    s += "function " + g + ".FrameWatch(label, names, maxMs)\n";
    s += "\tlocal cam, dir = nil, nil\n";
    s += "\tpcall(function() cam = System.GetViewCameraPos(); dir = System.GetViewCameraDir() end)\n";
    s += "\tif cam == nil or dir == nil then return end\n";
    s += "\tlocal seq = ((" + g + ".frameWatches[label] or {}).seq or 0) + 1\n";
    s += "\tlocal w = { seq = seq, since = " + g + ".Now(), cuts = 0, cam = cam, dir = dir, maxMs = maxMs or " + g + ".frameWatchMaxMs }\n";
    s += "\t" + g + ".frameWatches[label] = w\n";
    s += "\tlocal function tick()\n";
    s += "\t\tif (" + g + ".frameWatches[label] or {}).seq ~= seq then return end\n";
    s += "\t\tif not " + g + ".InDialog() or (" + g + ".Now() - w.since) * 1000 >= w.maxMs then\n";
    s += "\t\t\t" + g + ".frameWatches[label] = nil\n";
    s += "\t\t\t" + g + ".Log(string.format(\"BRIDGE frame %s: watched %.0fs, %d cuts\", tostring(label), " + g + ".Now() - w.since, w.cuts))\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tlocal c, d = nil, nil\n";
    s += "\t\tpcall(function() c = System.GetViewCameraPos(); d = System.GetViewCameraDir() end)\n";
    s += "\t\tif c ~= nil and d ~= nil then\n";
    s += "\t\t\tlocal moved = math.sqrt((c.x - w.cam.x) ^ 2 + (c.y - w.cam.y) ^ 2 + (c.z - w.cam.z) ^ 2)\n";
    s += "\t\t\tlocal dot = d.x * w.dir.x + d.y * w.dir.y + d.z * w.dir.z\n";
    s += "\t\t\tif dot > 1 then dot = 1 elseif dot < -1 then dot = -1 end\n";
    s += "\t\t\tlocal turned = math.deg(math.acos(dot))\n";
    s += "\t\t\tif moved > " + g + ".frameCutMetres or turned > " + g + ".frameCutDegrees then\n";
    s += "\t\t\t\tw.cuts = w.cuts + 1\n";
    s += "\t\t\t\tw.cam, w.dir = c, d\n";
    s += "\t\t\t\tpcall(" + g + ".Frame, tostring(label) .. \" cut \" .. w.cuts, names)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Script.SetTimer(" + g + ".frameWatchTickMs, tick) end)\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(" + g + ".frameWatchTickMs, tick) end)\n";
    s += "end\n";
    s += "\n";
    // The souls within kMarkRadiusMetres of Henry, nearest first: entity name, the mod's name
    // for them if any, the distance and the compass word from Henry. For /mark and for
    // /frame with nobody named.
    s += g + ".markRadiusMetres = " + std::to_string(kMarkRadiusMetres) + "\n";
    s += g + ".markNearCount = " + std::to_string(kMarkNearCount) + "\n";
    s += "function " + g + ".NearSouls()\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tif me == nil or me.GetWorldPos == nil then return {} end\n";
    s += "\tlocal p = me:GetWorldPos()\n";
    s += "\tlocal out, seen = {}, {}\n";
    s += "\tlocal ents = nil\n";
    s += "\tpcall(function() ents = System.GetEntitiesInSphere(p, " + g + ".markRadiusMetres) end)\n";
    s += "\tfor _, e in ipairs(ents or {}) do\n";
    s += "\t\tlocal name = nil\n";
    s += "\t\tpcall(function() name = e:GetName() end)\n";
    s += "\t\tif name ~= nil and not seen[name] and e ~= me and e.soul ~= nil and e.GetWorldPos ~= nil then\n";
    s += "\t\t\tseen[name] = true\n";
    s += "\t\t\tlocal ep = e:GetWorldPos()\n";
    s += "\t\t\tlocal dist = math.sqrt((ep.x - p.x) ^ 2 + (ep.y - p.y) ^ 2)\n";
    s += "\t\t\tlocal _, bearing = " + g + ".Compass(ep.x - p.x, ep.y - p.y)\n";
    s += "\t\t\tout[#out + 1] = { name = name, who = " + g + ".soulNames[name], dist = dist, bearing = bearing }\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\ttable.sort(out, function(a, b) return a.dist < b.dist end)\n";
    s += "\twhile #out > " + g + ".markNearCount do table.remove(out) end\n";
    s += "\treturn out\n";
    s += "end\n";
    s += "function " + g + ".NearNames()\n";
    s += "\tlocal names = {}\n";
    s += "\tfor _, n in ipairs(" + g + ".NearSouls()) do names[#names + 1] = n.name end\n";
    s += "\treturn names\n";
    s += "end\n";
    s += "\n";
    // /mark <label>: the place Henry stands, in the log, in the forms the quest fields take
    // (emit.hpp kMarkRadiusMetres). Two lines: the whole reading, and "spot X,Y,Z" alone
    // for copying. The HUD shows the short form, since the console is closed by the time
    // anyone looks. Returns the long line.
    s += g + ".marks = {}\n";
    s += g + ".lastMark = nil\n";
    s += "function " + g + ".Mark(label)\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tif me == nil or me.GetWorldPos == nil then\n";
    s += "\t\tlocal line = \"BRIDGE mark \" .. tostring(label) .. \": no Henry to read; is a save loaded?\"\n";
    s += "\t\t" + g + ".Log(line)\n";
    s += "\t\treturn line\n";
    s += "\tend\n";
    s += "\tlocal p = me:GetWorldPos()\n";
    s += "\tlocal d = { x = 0, y = 1, z = 0 }\n";
    s += "\tpcall(function() d = me:GetDirectionVector() end)\n";
    s += "\tlocal deg, facing = " + g + ".Compass(d.x, d.y)\n";
    s += "\tlocal cam, dir = nil, nil\n";
    s += "\tpcall(function() cam = System.GetViewCameraPos(); dir = System.GetViewCameraDir() end)\n";
    s += "\tlocal camWords = \"no camera\"\n";
    s += "\tif cam ~= nil and dir ~= nil then\n";
    s += "\t\tlocal _, look = " + g + ".Compass(dir.x, dir.y)\n";
    s += "\t\tcamWords = string.format(\"cam %.2f,%.2f,%.2f looking %s\", cam.x, cam.y, cam.z, look)\n";
    s += "\tend\n";
    s += "\tlocal indoors = nil\n";
    s += "\tpcall(function() indoors = System.IsPointIndoors(p) end)\n";
    s += "\tlocal ground = nil\n";
    s += "\tpcall(function() ground = System.GetTerrainElevation(p) end)\n";
    s += "\tlocal near = {}\n";
    s += "\tfor _, n in ipairs(" + g + ".NearSouls()) do\n";
    s += "\t\tnear[#near + 1] = string.format(\"%s%s %.1fm %s\", n.name, n.who ~= nil and (\" (\" .. n.who .. \")\") or \"\", n.dist, n.bearing)\n";
    s += "\tend\n";
    s += "\tlocal hour = " + g + ".HourOfDay()\n";
    s += "\tlocal line = string.format(\"BRIDGE mark %s at %.2f,%.2f,%.2f facing %s (%.0f deg; dir %.3f,%.3f) %s%s%s hour %s near: %s\",\n";
    s += "\t\ttostring(label), p.x, p.y, p.z, facing, deg, d.x, d.y, camWords,\n";
    s += "\t\tindoors == true and \" indoors\" or (indoors == false and \" outdoors\" or \"\"),\n";
    s += "\t\tground ~= nil and string.format(\" ground %.2f\", ground) or \"\",\n";
    s += "\t\thour ~= nil and string.format(\"%.1f\", hour) or \"?\",\n";
    s += "\t\t#near > 0 and table.concat(near, \", \") or \"nobody within \" .. " + g + ".markRadiusMetres .. \"m\")\n";
    s += "\t" + g + ".Log(line)\n";
    s += "\t" + g + ".marks[tostring(label)] = { x = p.x, y = p.y, z = p.z, dx = d.x, dy = d.y }\n";
    s += "\t" + g + ".lastMark = tostring(label)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE mark %s spot %.2f,%.2f,%.2f\", tostring(label), p.x, p.y, p.z))\n";
    s += "\t" + g + ".Hud(string.format(\"mark %s: %.1f,%.1f,%.1f facing %s\", tostring(label), p.x, p.y, p.z, facing), 6)\n";
    s += "\treturn line\n";
    s += "end\n";
    s += "\n";
    // /place <soul|henry> [mark] [facing] [off] (emit.hpp kPlacePinMaxMs): the soul set down
    // on a mark's spot -- the one named, else the last /mark, else where Henry stands -- and
    // turned to Henry, or the way the mark faced when "facing" is said; then held there the
    // way the duel's man is (DuelPin: read each tick, put back when more than kDuelPinMetres
    // off), since the engine takes a soul mid-routine back within seconds, until /place
    // <soul> off, a new /place of the same soul, or kPlacePinMaxMs. "henry" or "me" puts
    // Henry himself on the mark, for stepping back to a camera spot. The soul is named by
    // entity name, or by the mod's name for him with _ for a space, either case, or by a
    // prefix of either among the souls near Henry. Log lines: "BRIDGE place <soul> ..." as it
    // is set down and as it is let go, with the count of put-backs; the HUD the short form.
    // SoulOf is the name's reading, shared with /frame: the entity name, else the mod's
    // name for a soul (any case, _ for a space), else a prefix of either among the souls near
    // Henry; nil and a reason otherwise.
    s += g + ".placePinMaxMs = " + std::to_string(kPlacePinMaxMs) + "\n";
    s += g + ".placePins = {}\n";
    s += "function " + g + ".SoulOf(word)\n";
    s += "\tif word == nil then return nil end\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(word) end)\n";
    s += "\tif e ~= nil and e.GetWorldPos ~= nil then return word end\n";
    s += "\tlocal want = string.lower(string.gsub(word, \"_\", \" \"))\n";
    s += "\tlocal found, prefix = nil, nil\n";
    s += "\tfor name, who in pairs(" + g + ".soulNames) do\n";
    s += "\t\tif string.lower(who) == want then found = name break end\n";
    s += "\tend\n";
    s += "\tif found == nil then\n";
    s += "\t\tfor _, n in ipairs(" + g + ".NearSouls()) do\n";
    s += "\t\t\tlocal a, b = string.lower(n.name), string.lower(n.who or \"\")\n";
    s += "\t\t\tif string.sub(a, 1, #want) == want or string.sub(b, 1, #want) == want then\n";
    s += "\t\t\t\tif prefix ~= nil then return nil, \"more than one soul near Henry begins \" .. word end\n";
    s += "\t\t\t\tprefix = n.name\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tfound = prefix\n";
    s += "\tend\n";
    s += "\tif found == nil then return nil, \"no soul called \" .. word .. \" (an entity name, or the mod's name with _ for a space, or a prefix of one near Henry)\" end\n";
    s += "\tpcall(function() e = System.GetEntityByName(found) end)\n";
    s += "\tif e == nil or e.GetWorldPos == nil then return nil, found .. \" is not loaded\" end\n";
    s += "\treturn found\n";
    s += "end\n";
    s += "function " + g + ".PlaceLetGo(name, how)\n";
    s += "\tlocal pin = " + g + ".placePins[name]\n";
    s += "\tif pin == nil then return false end\n";
    s += "\t" + g + ".placePins[name] = nil\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE place %s let go (%s) after %d put-backs over %.0fs, the furthest %.1fm off\",\n";
    s += "\t\tname, tostring(how), pin.n, " + g + ".Now() - pin.since, pin.far))\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "function " + g + ".PlacePut(name, pin)\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(name) end)\n";
    s += "\tif e == nil or e.GetWorldPos == nil then return nil end\n";
    s += "\tlocal spot = pin.spot\n";
    s += "\tlocal dx, dy = pin.dx, pin.dy\n";
    s += "\tif dx == nil then\n";
    s += "\t\tlocal me = " + g + ".Player()\n";
    s += "\t\tlocal to = (me ~= nil and me.GetWorldPos ~= nil) and me:GetWorldPos() or spot\n";
    s += "\t\tdx, dy = to.x - spot.x, to.y - spot.y\n";
    s += "\tend\n";
    s += "\tlocal n = math.max(math.sqrt(dx * dx + dy * dy), 0.01)\n";
    s += "\tlocal ok = pcall(function() e:SetWorldPos({ x = spot.x, y = spot.y, z = spot.z }) end)\n";
    s += "\tpcall(function() e:SetDirectionVector({ x = dx / n, y = dy / n, z = 0 }) end)\n";
    s += "\treturn ok, dx / n, dy / n\n";
    s += "end\n";
    s += "function " + g + ".PlaceTick(name, seq)\n";
    s += "\tlocal pin = " + g + ".placePins[name]\n";
    s += "\tif pin == nil or pin.seq ~= seq then return end\n";
    s += "\tif (" + g + ".Now() - pin.since) * 1000 >= " + g + ".placePinMaxMs then " + g + ".PlaceLetGo(name, \"its limit\") return end\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(name) end)\n";
    s += "\tif e == nil or e.GetWorldPos == nil then " + g + ".PlaceLetGo(name, \"he is not loaded\") return end\n";
    s += "\tlocal p = e:GetWorldPos()\n";
    s += "\tlocal off = math.sqrt((p.x - pin.spot.x) ^ 2 + (p.y - pin.spot.y) ^ 2)\n";
    s += "\tif off > " + g + ".duelPinMetres then\n";
    s += "\t\t" + g + ".PlacePut(name, pin)\n";
    s += "\t\tpin.n = pin.n + 1\n";
    s += "\t\tif off > pin.far then pin.far = off end\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(" + g + ".duelPinTickMs, function() " + g + ".PlaceTick(name, seq) end) end)\n";
    s += "end\n";
    s += "function " + g + ".Place(words)\n";
    s += "\tlocal function said(line)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE place \" .. line)\n";
    s += "\t\t" + g + ".Hud(\"place: \" .. line, 6)\n";
    s += "\t\treturn \"BRIDGE place \" .. line\n";
    s += "\tend\n";
    s += "\tlocal who = words[1]\n";
    s += "\tif who == nil then return said(\"who? /place <soul|henry> [mark] [facing], or /place <soul> off\") end\n";
    s += "\tif who == \"off\" then\n";
    s += "\t\tlocal n = 0\n";
    s += "\t\tfor name in pairs(" + g + ".placePins) do if " + g + ".PlaceLetGo(name, \"/place off\") then n = n + 1 end end\n";
    s += "\t\treturn said(n .. \" let go\")\n";
    s += "\tend\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tif me == nil or me.GetWorldPos == nil then return said(\"no Henry to read; is a save loaded?\") end\n";
    s += "\tlocal henry = string.lower(who) == \"henry\" or string.lower(who) == \"me\"\n";
    s += "\tlocal name, why = who, nil\n";
    s += "\tif not henry then name, why = " + g + ".SoulOf(who) end\n";
    s += "\tif name == nil then return said(tostring(why)) end\n";
    s += "\tif words[2] == \"off\" then\n";
    s += "\t\treturn said(" + g + ".PlaceLetGo(name, \"/place off\") and (name .. \" let go\") or (name .. \" was not held\"))\n";
    s += "\tend\n";
    // The spot: the mark named, else the last mark, else Henry's feet; "facing" anywhere
    // after the soul means the mark's own way.
    s += "\tlocal facing, label = false, nil\n";
    s += "\tfor i = 2, #words do\n";
    s += "\t\tif words[i] == \"facing\" then facing = true elseif label == nil then label = words[i] end\n";
    s += "\tend\n";
    s += "\tlocal mark = nil\n";
    s += "\tif label ~= nil then\n";
    s += "\t\tmark = " + g + ".marks[label]\n";
    s += "\t\tif mark == nil then return said(\"no mark called \" .. label .. \"; /mark \" .. label .. \" where it should be first\") end\n";
    s += "\telseif " + g + ".lastMark ~= nil and " + g + ".marks[" + g + ".lastMark] ~= nil then\n";
    s += "\t\tlabel, mark = " + g + ".lastMark, " + g + ".marks[" + g + ".lastMark]\n";
    s += "\telse\n";
    s += "\t\tlocal p = me:GetWorldPos()\n";
    s += "\t\tlocal d = { x = 0, y = 1, z = 0 }\n";
    s += "\t\tpcall(function() d = me:GetDirectionVector() end)\n";
    s += "\t\tlabel, mark = \"Henry's spot\", { x = p.x, y = p.y, z = p.z, dx = d.x, dy = d.y }\n";
    s += "\tend\n";
    s += "\tif henry then\n";
    s += "\t\tlocal ok = pcall(function() me:SetWorldPos({ x = mark.x, y = mark.y, z = mark.z }) end)\n";
    s += "\t\tif facing then pcall(function() me:SetDirectionVector({ x = mark.dx, y = mark.dy, z = 0 }) end) end\n";
    s += "\t\treturn said(string.format(\"Henry put on %s at %.1f,%.1f,%.1f%s%s\", label, mark.x, mark.y, mark.z,\n";
    s += "\t\t\tfacing and \" facing its way\" or \"\", ok and \"\" or \", SetWorldPos raised\"))\n";
    s += "\tend\n";
    s += "\tlocal old = " + g + ".placePins[name]\n";
    s += "\tif old ~= nil then " + g + ".PlaceLetGo(name, \"placed again\") end\n";
    s += "\tlocal seq = ((old or {}).seq or 0) + 1\n";
    s += "\tlocal pin = { seq = seq, since = " + g + ".Now(), n = 0, far = 0, label = label,\n";
    s += "\t\tspot = { x = mark.x, y = mark.y, z = mark.z }, dx = facing and mark.dx or nil, dy = facing and mark.dy or nil }\n";
    s += "\t" + g + ".placePins[name] = pin\n";
    s += "\tlocal ok, fx, fy = " + g + ".PlacePut(name, pin)\n";
    s += "\tlocal _, way = " + g + ".Compass(fx or 0, fy or 0)\n";
    s += "\tpcall(function() Script.SetTimer(" + g + ".duelPinTickMs, function() " + g + ".PlaceTick(name, seq) end) end)\n";
    s += "\tlocal soulWho = " + g + ".soulNames[name]\n";
    s += "\treturn said(string.format(\"%s%s on %s at %.1f,%.1f,%.1f facing %s (%s), held for %ds%s\", name,\n";
    s += "\t\tsoulWho ~= nil and (\" (\" .. soulWho .. \")\") or \"\", label, mark.x, mark.y, mark.z, way,\n";
    s += "\t\tfacing and \"the mark's way\" or \"Henry\", " + g + ".placePinMaxMs / 1000, ok and \"\" or \", SetWorldPos raised\"))\n";
    s += "end\n";
    s += "\n";
    // /stage <quest> [reset] (verification-plan.md A5): the quest's staged scene run from
    // here, with nothing of the road before it -- no giver, no directive, no save: the carry
    // itself (FastTravelGo), which for a duel is the fade, Henry on the landing, the man on
    // his spot with his say to come and his men at Henry's back, and for a follow the holder
    // set down at the gate. A duel already sprung is cleared first (StageReset: the made men
    // taken away, the store's sprung/loosed/cowed and the pins let go, the screen lit), so a
    // scene is set and set again from one spot while its positions are worked out through
    // /mark, /place and /frame; "reset" alone only clears. The quest is named by id, or by a
    // word of its title, any case; more than one match is listed. Log lines begin
    // "BRIDGE stage <id>", and the scene's own lines follow as they would from the road.
    s += g + ".stageAcceptMs = " + std::to_string(kStageAcceptMs) + "\n";
    s += g + ".stageHold = {}\n";
    s += "function " + g + ".QuestOf(word)\n";
    s += "\tif word == nil then return nil, \"which quest? an id, or a word of its title\" end\n";
    s += "\tif " + g + ".quests[word] ~= nil then return word end\n";
    s += "\tlocal want, found = string.lower(string.gsub(word, \"_\", \" \")), {}\n";
    s += "\tfor id, q in pairs(" + g + ".quests) do\n";
    s += "\t\tif string.find(string.lower(q.name or \"\"), want, 1, true) then found[#found + 1] = id end\n";
    s += "\tend\n";
    s += "\ttable.sort(found)\n";
    s += "\tif #found == 1 then return found[1] end\n";
    s += "\tif #found == 0 then return nil, \"no quest called \" .. word .. \" (an id, or a word of the title)\" end\n";
    s += "\tlocal names = {}\n";
    s += "\tfor _, id in ipairs(found) do names[#names + 1] = (" + g + ".quests[id].name or id) .. \" (\" .. id .. \")\" end\n";
    s += "\treturn nil, #found .. \" quests have \" .. word .. \" in the title: \" .. table.concat(names, \", \")\n";
    s += "end\n";
    s += "function " + g + ".StageReset(id, q)\n";
    s += "\tlocal f = " + g + ".state.quests[id]\n";
    s += "\tlocal taken = 0\n";
    s += "\tif f ~= nil then\n";
    s += "\t\tfor _, name in ipairs(f.spawned or {}) do\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tlocal e = System.GetEntityByName(name)\n";
    s += "\t\t\t\tif e ~= nil then System.RemoveEntity(e.id); taken = taken + 1 end\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\t\tf.ambushed = nil; f.loosed = nil; f.cowed = nil; f.spawned = nil\n";
    s += "\tend\n";
    s += "\t" + g + ".duelPin[id] = nil\n";
    s += "\t" + g + ".duelIds[id] = nil\n";
    s += "\t" + g + ".duelMade[id] = nil\n";
    s += "\t" + g + ".duelMadeAt[id] = nil\n";
    s += "\t" + g + ".duelLandedAt[id] = nil\n";
    s += "\t" + g + ".duelStood[id] = nil\n";
    s += "\t" + g + ".stageHold[id] = nil\n";
    s += "\tif " + g + ".black then " + g + ".Black(false, \"the stage reset\") end\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE stage %s reset: %d made men taken away, the scene cleared to be set again\", id, taken))\n";
    s += "\treturn taken\n";
    s += "end\n";
    s += "function " + g + ".Stage(words)\n";
    s += "\tlocal function said(line)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE stage \" .. line)\n";
    s += "\t\t" + g + ".Hud(\"stage: \" .. line, 6)\n";
    s += "\t\treturn \"BRIDGE stage \" .. line\n";
    s += "\tend\n";
    s += "\tlocal id, why = " + g + ".QuestOf(words[1])\n";
    s += "\tif id == nil then return said(tostring(why)) end\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif words[2] == \"reset\" then\n";
    s += "\t\tlocal taken = " + g + ".StageReset(id, q)\n";
    s += "\t\treturn said(string.format(\"%s (%s) reset, %d made men taken away\", id, q.name or \"\", taken))\n";
    s += "\tend\n";
    s += "\tlocal fight = words[2] == \"fight\" or words[3] == \"fight\"\n";
    s += "\tif q.fastTravel == nil then return said(id .. \" (\" .. (q.name or \"\") .. \") has no staged scene: nothing carries Henry anywhere in it\") end\n";
    s += "\tif " + g + ".Player() == nil then return said(\"no Henry to carry; is a save loaded?\") end\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tlocal cleared = \"\"\n";
    s += "\tif q.kind == \"duel\" and f.ambushed then\n";
    s += "\t\tlocal taken = " + g + ".StageReset(id, q)\n";
    s += "\t\tcleared = string.format(\", the sprung scene cleared first (%d men taken away)\", taken)\n";
    s += "\tend\n";
    s += "\tlocal ft = q.fastTravel\n";
    // The graph's half of the scene (a duel's forced say, a follow's street) runs only
    // with the quest on in the game's own book, so one not yet accepted is accepted here
    // first, as the giver's row would (QuestCommand accept: the store, the token the graph
    // starts on), and the carry follows once the graph has had a tick to take the token
    // (wl1, 25 Nov 2026: staged unaccepted, the man was set down and his say asked for,
    // and the cut ran to its limit with no dialogue).
    // A scene in a chain (q.after, q.openOn) has its graph gated on the link's token
    // (linkOpened) and a duel its quest set Active by the door's (doorAccepted), both of
    // which the road before would have given: given here with the accept, and the store
    // told, so the graph's half runs as it would from the road.
    s += "\tlocal accepted = \"\"\n";
    s += "\tif not f.accepted then\n";
    s += "\t\tlocal given = {}\n";
    s += "\t\tif q.linkOpen ~= nil and not f.linkOpened then\n";
    s += "\t\t\tpcall(" + g + ".StateQuest, id, \"linkopen\")\n";
    s += "\t\t\t" + g + ".Token(q, q.linkOpen)\n";
    s += "\t\t\tgiven[#given + 1] = \"the link opened\"\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".QuestCommand(id, \"accept\")\n";
    s += "\t\tif q.doorAccept ~= nil then\n";
    s += "\t\t\tpcall(" + g + ".StateQuest, id, \"door\")\n";
    s += "\t\t\t" + g + ".Token(q, q.doorAccept)\n";
    s += "\t\t\tgiven[#given + 1] = \"the door's token\"\n";
    s += "\t\tend\n";
    s += "\t\taccepted = \"; accepted first, since the graph's scene needs the quest on\" .. (#given > 0 and (\", with \" .. table.concat(given, \" and \")) or \"\")\n";
    s += "\tend\n";
    // Held short of the fight unless "fight" is said (DuelLoose): the scene is for looking
    // at, and Henry is not to die of it.
    s += "\t" + g + ".stageHold[id] = (q.kind == \"duel\" and not fight) or nil\n";
    s += "\tlocal line = said(string.format(\"%s (%s): the %s's carry run from here to %.1f,%.1f,%.1f%s%s%s\", id, q.name or \"\", q.kind, ft.x, ft.y, ft.z, cleared, accepted,\n";
    s += "\t\t" + g + ".stageHold[id] and \"; held short of the fight (say fight to let it go)\" or \"\"))\n";
    s += "\tlocal function carry()\n";
    // With the scene's hours waited for (fast_travel_wait's road): outside them the clock
    // is wound on to their start, since a scene written for the dark is staged in it.
    s += "\t\tlocal ok, err = pcall(" + g + ".FastTravelGo, id, q, true)\n";
    s += "\t\tif not ok then said(id .. \": the carry raised \" .. tostring(err)) end\n";
    s += "\tend\n";
    s += "\tif accepted ~= \"\" then\n";
    s += "\t\tpcall(function() Script.SetTimer(" + g + ".stageAcceptMs, carry) end)\n";
    s += "\telse\n";
    s += "\t\tcarry()\n";
    s += "\tend\n";
    s += "\treturn line\n";
    s += "end\n";
    s += "\n";
    // ---- Ray-picker debug tool ------------------------------------------------------
    //
    // Toggled by LB + A on gamepad (or /ray at the console). While on, casts a ray from the
    // center of the screen (System.GetViewCameraPos + System.GetViewCameraDir) through
    // Physics.RayWorldIntersection against static, terrain, and rigid geometry, places a
    // small purple tetrahedron BasicEntity (non-physicalized) at the first hit, and draws
    // both the intersection and player world coordinates on-screen via System.DrawText every
    // rayTickMs. Pressing A while in this mode outputs both positions plus an incrementing
    // session index (1, 2, ...) to kcd.log.
    s += g + ".rayMap = \"" + lua_escape(modid) + "_ray_debug\"\n";
    s += g + ".rayMarkerName = \"mn_ray_marker\"\n";
    s += g + ".rayMarkerModel = \"" + std::string(kRayMarkerModel) + "\"\n";
    s += g + ".rayMarkerMaterial = \"" + std::string(kRayMarkerMaterial) + "\"\n";
    s += g + ".rayMarkerScale = " + health_text(kRayMarkerScale) + "\n";
    s += g + ".rayMaxMetres = " + health_text(kRayMaxMetres) + "\n";
    s += g + ".rayTickMs = " + std::to_string(kRayTickMs) + "\n";
    s += g + ".rayTextSize = " + health_text(kRayTextSize) + "\n";
    s += g + ".rayConfirmSeconds = " + health_text(kRayConfirmSeconds) + "\n";
    s += g + ".rayOn = false\n";
    s += g + ".rayIndex = 0\n";
    s += g + ".rayLbDown = false\n";
    s += g + ".rayMarker = nil\n";
    s += g + ".rayMarkerHidden = false\n";
    s += g + ".rayListener = nil\n";
    s += g + ".rayHit = nil\n";
    s += g + ".rayGen = 0\n";
    s += g + ".rayLastMsg = \"\"\n";
    s += g + ".rayLastAt = 0\n";
    s += g + ".rayDrawLineOk = true\n";
    s += "\n";
    s += "function " + g + ".RayArm(who)\n";
    s += "\tif not " + g + ".typingLoaded then return false end\n";
    s += "\tif who == nil or who.id == nil then who = " + g + ".Player() end\n";
    s += "\tif who == nil or who.id == nil then return false end\n";
    s += "\tif " + g + ".rayListener == who.id then return true end\n";
    s += "\tif ActionMapManager.SetActionListener ~= nil then\n";
    s += "\t\tpcall(function() ActionMapManager.SetActionListener(" + g + ".rayMap, who.id) end)\n";
    s += "\tend\n";
    s += "\tif " + g + ".TypingMap(" + g + ".rayMap, true) then\n";
    s += "\t\t" + g + ".rayListener = who.id\n";
    s += "\t\t" + g + ".Log(\"BRIDGE ray debug actionmap armed (LB + A to toggle)\")\n";
    s += "\t\treturn true\n";
    s += "\tend\n";
    s += "\treturn false\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RayCast()\n";
    s += "\tlocal cam, dir = nil, nil\n";
    s += "\tpcall(function() cam = System.GetViewCameraPos(); dir = System.GetViewCameraDir() end)\n";
    s += "\tif cam == nil or dir == nil then return nil, cam, dir end\n";
    s += "\tlocal len = math.sqrt((dir.x or 0) ^ 2 + (dir.y or 0) ^ 2 + (dir.z or 0) ^ 2)\n";
    s += "\tif len < 1e-6 then return nil, cam, dir end\n";
    s += "\tlocal d = " + g + ".rayMaxMetres / len\n";
    s += "\tlocal ray = { x = dir.x * d, y = dir.y * d, z = dir.z * d }\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tlocal skip1 = me ~= nil and me.id or nil\n";
    s += "\tlocal skip2 = " + g + ".rayMarker ~= nil and " + g + ".rayMarker.id or nil\n";
    s += "\tlocal flags = (ent_static or 1) + (ent_terrain or 256) + (ent_rigid or 2) + (ent_sleeping_rigid or 4)\n";
    s += "\tlocal hit = nil\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal hits = {}\n";
    s += "\t\tlocal n = Physics.RayWorldIntersection(cam, ray, 1, flags, skip1, skip2, hits)\n";
    s += "\t\tlocal h = hits[1]\n";
    s += "\t\tif type(n) == \"number\" and n > 0 and h ~= nil and h.pos ~= nil then\n";
    s += "\t\t\tlocal hx, hy, hz = h.pos.x, h.pos.y, h.pos.z\n";
    s += "\t\t\tlocal dist = math.sqrt((hx - cam.x) ^ 2 + (hy - cam.y) ^ 2 + (hz - cam.z) ^ 2)\n";
    s += "\t\t\tlocal name = nil\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tif h.entity ~= nil and h.entity.GetName ~= nil then name = h.entity:GetName() end\n";
    s += "\t\t\tend)\n";
    s += "\t\t\thit = { x = hx, y = hy, z = hz, dist = dist, name = name }\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\treturn hit, cam, dir\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RayMarkerClear()\n";
    s += "\tlocal m = " + g + ".rayMarker\n";
    s += "\t" + g + ".rayMarker = nil\n";
    s += "\t" + g + ".rayMarkerHidden = false\n";
    s += "\tif m ~= nil then\n";
    s += "\t\tpcall(function() if m.Hide ~= nil then m:Hide(1) end end)\n";
    s += "\t\tif m.id ~= nil then pcall(function() System.RemoveEntity(m.id) end) end\n";
    s += "\tend\n";
    s += "\tlocal old = nil\n";
    s += "\tpcall(function() old = System.GetEntityByName(" + g + ".rayMarkerName) end)\n";
    s += "\tif old ~= nil then\n";
    s += "\t\tpcall(function() if old.Hide ~= nil then old:Hide(1) end end)\n";
    s += "\t\tif old.id ~= nil then pcall(function() System.RemoveEntity(old.id) end) end\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RayMarkerPlace(hit)\n";
    s += "\tlocal m = " + g + ".rayMarker\n";
    s += "\tif m ~= nil then\n";
    s += "\t\tlocal live = nil\n";
    s += "\t\tpcall(function() live = System.GetEntityByName(" + g + ".rayMarkerName) end)\n";
    s += "\t\tif live == nil then " + g + ".rayMarker = nil; m = nil end\n";
    s += "\tend\n";
    s += "\tif hit == nil then\n";
    s += "\t\tif m ~= nil and not " + g + ".rayMarkerHidden then\n";
    s += "\t\t\tpcall(function() if m.Hide ~= nil then m:Hide(1) end end)\n";
    s += "\t\t\t" + g + ".rayMarkerHidden = true\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif m == nil then\n";
    s += "\t\t" + g + ".RayMarkerClear()\n";
    s += "\t\tlocal sc = " + g + ".rayMarkerScale\n";
    s += "\t\tlocal ok, ent = pcall(System.SpawnEntity, {\n";
    s += "\t\t\tclass = \"BasicEntity\", name = " + g + ".rayMarkerName,\n";
    s += "\t\t\tposition = { x = hit.x, y = hit.y, z = hit.z },\n";
    s += "\t\t\torientation = { x = 0, y = 1, z = 0 },\n";
    s += "\t\t\tscale = { x = sc, y = sc, z = sc },\n";
    s += "\t\t\tproperties = {\n";
    s += "\t\t\t\tobject_Model = " + g + ".rayMarkerModel,\n";
    s += "\t\t\t\tPhysics = { bPhysicalize = false, bRigidBody = false, bPushableByPlayers = false },\n";
    s += "\t\t\t},\n";
    s += "\t\t})\n";
    s += "\t\tif ok and ent ~= nil then\n";
    s += "\t\t\tpcall(function() if ent.SetMaterial ~= nil then ent:SetMaterial(" + g + ".rayMarkerMaterial) end end)\n";
    s += "\t\t\t" + g + ".rayMarker = ent\n";
    s += "\t\t\t" + g + ".rayMarkerHidden = false\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".LogOnce(\"ray_marker_fail\", \"BRIDGE ray marker could not be made: \" .. tostring(ent))\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif " + g + ".rayMarkerHidden then\n";
    s += "\t\tpcall(function() if m.Hide ~= nil then m:Hide(0) end end)\n";
    s += "\t\t" + g + ".rayMarkerHidden = false\n";
    s += "\tend\n";
    s += "\tpcall(function() m:SetWorldPos({ x = hit.x, y = hit.y, z = hit.z }) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RayTextLine(x, y, text, size, r, g2, b)\n";
    s += "\tif System.DrawText == nil then return end\n";
    s += "\tpcall(function()\n";
    s += "\t\tSystem.DrawText(x + 2, y + 2, text, size, 0, 0, 0, 0.85)\n";
    s += "\t\tSystem.DrawText(x, y, text, size, r, g2, b, 1)\n";
    s += "\tend)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RayDrawWire(hit)\n";
    s += "\tif hit == nil or not " + g + ".rayDrawLineOk or System.DrawLine == nil then return end\n";
    s += "\tlocal s = " + g + ".rayMarkerScale\n";
    s += "\tlocal x, y, z = hit.x, hit.y, hit.z\n";
    s += "\tlocal v0 = { x = x, y = y, z = z + s }\n";
    s += "\tlocal v1 = { x = x + 0.942809 * s, y = y, z = z - 0.333333 * s }\n";
    s += "\tlocal v2 = { x = x - 0.471405 * s, y = y + 0.816497 * s, z = z - 0.333333 * s }\n";
    s += "\tlocal v3 = { x = x - 0.471405 * s, y = y - 0.816497 * s, z = z - 0.333333 * s }\n";
    s += "\tlocal ok = pcall(function()\n";
    s += "\t\tSystem.DrawLine(v0, v1, 0.80, 0.20, 1.0, 1.0)\n";
    s += "\t\tSystem.DrawLine(v0, v2, 0.80, 0.20, 1.0, 1.0)\n";
    s += "\t\tSystem.DrawLine(v0, v3, 0.80, 0.20, 1.0, 1.0)\n";
    s += "\t\tSystem.DrawLine(v1, v2, 0.80, 0.20, 1.0, 1.0)\n";
    s += "\t\tSystem.DrawLine(v2, v3, 0.80, 0.20, 1.0, 1.0)\n";
    s += "\t\tSystem.DrawLine(v3, v1, 0.80, 0.20, 1.0, 1.0)\n";
    s += "\tend)\n";
    s += "\tif not ok then " + g + ".rayDrawLineOk = false end\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RayDraw(hit, p)\n";
    s += "\t" + g + ".RayDrawWire(hit)\n";
    s += "\tlocal wide, high = " + g + ".Screen()\n";
    s += "\tlocal x = math.floor(wide * 0.02)\n";
    s += "\tlocal y = math.floor(high * 0.04)\n";
    s += "\tlocal dy = math.floor(high * 0.032)\n";
    s += "\tlocal sz = " + g + ".rayTextSize\n";
    s += "\t" + g + ".RayTextLine(math.floor(wide * 0.5) - 6, math.floor(high * 0.5) - 12, \"+\", sz, 0.85, 0.45, 1.0)\n";
    s += "\tlocal header = string.format(\"[RAY DEBUG] LB+A: off | A: log (#%d logged)\", " + g + ".rayIndex)\n";
    s += "\t" + g + ".RayTextLine(x, y, header, sz, 0.85, 0.55, 1.0)\n";
    s += "\tif hit ~= nil then\n";
    s += "\t\tlocal hline = string.format(\"Hit:    %.2f, %.2f, %.2f  (%.1fm)\", hit.x, hit.y, hit.z, hit.dist or 0)\n";
    s += "\t\t" + g + ".RayTextLine(x, y + dy, hline, sz, 0.95, 0.72, 1.0)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".RayTextLine(x, y + dy, \"Hit:    none\", sz, 0.75, 0.75, 0.75)\n";
    s += "\tend\n";
    s += "\tif p ~= nil then\n";
    s += "\t\tlocal pline = string.format(\"Player: %.2f, %.2f, %.2f\", p.x, p.y, p.z)\n";
    s += "\t\t" + g + ".RayTextLine(x, y + dy * 2, pline, sz, 1.0, 1.0, 1.0)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".RayTextLine(x, y + dy * 2, \"Player: none\", sz, 0.75, 0.75, 0.75)\n";
    s += "\tend\n";
    s += "\tif " + g + ".rayLastMsg ~= \"\" and " + g + ".Now() - " + g + ".rayLastAt < " + g + ".rayConfirmSeconds then\n";
    s += "\t\t" + g + ".RayTextLine(x, y + dy * 3, " + g + ".rayLastMsg, sz, 0.45, 1.0, 0.55)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RayStep()\n";
    s += "\tif not " + g + ".rayOn then return end\n";
    s += "\tlocal hit = " + g + ".RayCast()\n";
    s += "\t" + g + ".rayHit = hit\n";
    s += "\t" + g + ".RayMarkerPlace(hit)\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tlocal p = nil\n";
    s += "\tif me ~= nil and me.GetWorldPos ~= nil then pcall(function() p = me:GetWorldPos() end) end\n";
    s += "\t" + g + ".RayDraw(hit, p)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RayStartLoop()\n";
    s += "\t" + g + ".rayGen = " + g + ".rayGen + 1\n";
    s += "\tlocal gen = " + g + ".rayGen\n";
    s += "\tlocal function tick()\n";
    s += "\t\tif gen ~= " + g + ".rayGen or not " + g + ".rayOn then return end\n";
    s += "\t\tpcall(" + g + ".RayStep)\n";
    s += "\t\tpcall(function() Script.SetTimer(" + g + ".rayTickMs, tick) end)\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".RayStep)\n";
    s += "\tpcall(function() Script.SetTimer(" + g + ".rayTickMs, tick) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RaySet(on, why)\n";
    s += "\ton = (on == true)\n";
    s += "\tif " + g + ".rayOn == on then\n";
    s += "\t\tif not on then " + g + ".RayMarkerClear() end\n";
    s += "\t\treturn on\n";
    s += "\tend\n";
    s += "\t" + g + ".rayOn = on\n";
    s += "\tif on then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE ray debug on\" .. (why ~= nil and (\" (\" .. tostring(why) .. \")\") or \"\"))\n";
    s += "\t\t" + g + ".RayStartLoop()\n";
    s += "\telse\n";
    s += "\t\t" + g + ".rayGen = " + g + ".rayGen + 1\n";
    s += "\t\t" + g + ".rayHit = nil\n";
    s += "\t\t" + g + ".RayMarkerClear()\n";
    s += "\t\t" + g + ".Log(\"BRIDGE ray debug off\" .. (why ~= nil and (\" (\" .. tostring(why) .. \")\") or \"\"))\n";
    s += "\tend\n";
    s += "\treturn on\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RayToggle(why)\n";
    s += "\treturn " + g + ".RaySet(not " + g + ".rayOn, why)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RayCapture()\n";
    s += "\tlocal hit = " + g + ".RayCast()\n";
    s += "\t" + g + ".rayHit = hit\n";
    s += "\tif " + g + ".rayOn then " + g + ".RayMarkerPlace(hit) end\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tlocal p = nil\n";
    s += "\tif me ~= nil and me.GetWorldPos ~= nil then pcall(function() p = me:GetWorldPos() end) end\n";
    s += "\tlocal idx = " + g + ".rayIndex + 1\n";
    s += "\t" + g + ".rayIndex = idx\n";
    s += "\tlocal playerStr = p ~= nil and string.format(\"%.2f,%.2f,%.2f\", p.x, p.y, p.z) or \"none\"\n";
    s += "\tlocal line\n";
    s += "\tif hit ~= nil then\n";
    s += "\t\tlocal entPart = hit.name ~= nil and (\" entity=\" .. tostring(hit.name)) or \"\"\n";
    s += "\t\tline = string.format(\"BRIDGE ray #%d hit=%.2f,%.2f,%.2f player=%s dist=%.2fm%s\",\n";
    s += "\t\t\tidx, hit.x, hit.y, hit.z, playerStr, hit.dist or 0, entPart)\n";
    s += "\t\t" + g + ".rayLastMsg = string.format(\"Logged #%d: %.2f, %.2f, %.2f\", idx, hit.x, hit.y, hit.z)\n";
    s += "\telse\n";
    s += "\t\tline = string.format(\"BRIDGE ray #%d hit=none player=%s\", idx, playerStr)\n";
    s += "\t\t" + g + ".rayLastMsg = string.format(\"Logged #%d: hit=none\", idx)\n";
    s += "\tend\n";
    s += "\t" + g + ".rayLastAt = " + g + ".Now()\n";
    s += "\t" + g + ".Log(line)\n";
    s += "\treturn line\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RayAction(action, activation)\n";
    s += "\tif action == \"mray_lb\" then\n";
    s += "\t\t" + g + ".rayLbDown = (activation == \"press\")\n";
    s += "\t\tif activation == \"press\" and not " + g + ".rayOn and not " + g + ".active and not " + g + ".InDialog() and " + g + ".spotArmed ~= nil then\n";
    s += "\t\t\tpcall(" + g + ".SpotKey)\n";
    s += "\t\tend\n";
    s += "\t\treturn true\n";
    s += "\tend\n";
    s += "\tif action == \"mray_a\" then\n";
    s += "\t\tif activation ~= \"press\" then return true end\n";
    s += "\t\tif " + g + ".typing then return true end\n";
    s += "\t\tif " + g + ".rayLbDown then\n";
    s += "\t\t\tif " + g + ".rayOn or (not " + g + ".active and not " + g + ".InDialog()) then " + g + ".RayToggle(\"LB+A\") end\n";
    s += "\t\t\treturn true\n";
    s += "\t\tend\n";
    s += "\t\tif " + g + ".rayOn and not " + g + ".active and not " + g + ".InDialog() then\n";
    s += "\t\t\t" + g + ".RayCapture()\n";
    s += "\t\tend\n";
    s += "\t\treturn true\n";
    s += "\tend\n";
    s += "\treturn false\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RayConsole(arg)\n";
    s += "\tlocal a = arg ~= nil and string.lower(tostring(arg)) or \"\"\n";
    s += "\tif a == \"on\" then " + g + ".RaySet(true, \"console\")\n";
    s += "\telseif a == \"off\" then " + g + ".RaySet(false, \"console\")\n";
    s += "\telseif a == \"log\" or a == \"mark\" then return " + g + ".RayCapture()\n";
    s += "\telse " + g + ".RayToggle(\"console\") end\n";
    s += "\treturn " + g + ".rayOn\n";
    s += "end\n";
    s += "\n";
    // ---- Direct NPC movement & animation orders (via mrkev interrupt) ---------------
    //
    // Drives any npc_basic NPC -- freshly System.SpawnEntity-spawned OR an existing
    // scheduled level NPC -- directly across the navmesh and/or into an unstance or
    // Mannequin animation without touching scheduler.xml or patching brains/souls.
    //
    // Transport: XGenAIModule.SendMessageToEntityData(wuid, "switch:teleportRequest", msg)
    // with shouldUseWuidPosition = false and positionWuid = wuid (sentinel unused by
    // vanilla teleports). npc_basic_switch dispatches AddInterrupt_interrupt_teleport on
    // the global mrkev host (Priority 255), where mod/assets/pak/AI/npc/basic/switch/
    // interrupt_teleport.xml calls Moonshine.OrderPull(entity, data) to read the order's
    // parameters and Moonshine.OrderEvent(entity, data, ev) to report lifecycle events.
    // Sending a new order (or NpcStop) preempts any active order on that NPC.
    s += g + ".npcOrders = {}\n";
    s += g + ".npcOrderSeq = 0\n";
    s += g + ".playerOrder = nil\n";
    s += g + ".npcOrderSpeeds = {\n";
    s += "\trelaxed = \"RelaxedWalk\", relaxedwalk = \"RelaxedWalk\",\n";
    s += "\twalk = \"Walk\",\n";
    s += "\talerted = \"AlertedWalk\", alertedwalk = \"AlertedWalk\",\n";
    s += "\tjog = \"Run\", run = \"Run\",\n";
    s += "\tfastrun = \"FastRun\",\n";
    s += "\tslowsprint = \"SlowSprint\",\n";
    s += "\tmoderatesprint = \"ModerateSprint\",\n";
    s += "\tsprint = \"Sprint\",\n";
    s += "\tslowestdash = \"SlowestDash\",\n";
    s += "\tslowdash = \"SlowDash\",\n";
    s += "\tdash = \"Dash\",\n";
    s += "}\n";
    s += "\n";
    s += "function " + g + ".NpcOrderWuidKey(wuid)\n";
    s += "\tif wuid == nil then return nil end\n";
    s += "\tlocal dbg = nil\n";
    s += "\tif XGenAIModule ~= nil and XGenAIModule.GetWuidDebugString ~= nil then\n";
    s += "\t\tpcall(function() dbg = XGenAIModule.GetWuidDebugString(wuid) end)\n";
    s += "\tend\n";
    s += "\tif type(dbg) == \"string\" and dbg ~= \"\" then return dbg end\n";
    s += "\treturn tostring(wuid)\n";
    s += "end\n";
    s += "\n";
}

}  // namespace detail
}  // namespace kcd2
