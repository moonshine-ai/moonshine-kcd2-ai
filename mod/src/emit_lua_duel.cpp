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

void append_lua_duel(std::string& s, const std::string& g, const std::string& modid) {
    (void)modid;
    s += "function " + g + ".QuestsConsole(words)\n";
    s += "\tlocal filter = #words > 0 and string.lower(table.concat(words, \" \")) or nil\n";
    s += "\tlocal ids = {}\n";
    s += "\tfor id, q in pairs(" + g + ".quests or {}) do\n";
    s += "\t\tif type(id) == \"string\" and not string.match(id, \"^q_?qaf?_\") and (type(q) ~= \"table\" or q.kind ~= \"favor\") then\n";
    s += "\t\t\tids[#ids + 1] = id\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\ttable.sort(ids)\n";
    s += "\tlocal shown = 0\n";
    s += "\tfor i, id in ipairs(ids) do\n";
    s += "\t\tlocal q = " + g + ".quests[id]\n";
    s += "\t\tlocal gname = (" + g + ".soulNames and " + g + ".soulNames[q.giver]) or q.giver or \"?\"\n";
    s += "\t\tlocal title = (type(q.name) == \"string\" and q.name ~= \"\") and (q.name .. \" [\" .. id .. \"]\") or id\n";
    s += "\t\tlocal line = string.format(\"%d. %s (%s -> %s)\", i, title, gname, tostring(q.holder or \"-\"))\n";
    s += "\t\tif filter == nil or string.find(string.lower(line), filter, 1, true) ~= nil then\n";
    s += "\t\t\t" + g + ".Log(\"[Moonshine] \" .. line)\n";
    s += "\t\t\tshown = shown + 1\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"[Moonshine] \" .. tostring(shown) .. \" quest(s) listed (use /goto N [target] or /goto <name|soul|x y [z]>)\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".GotoConsole(words)\n";
    s += "\tif words == nil or #words == 0 then\n";
    s += "\t\t" + g + ".Log(\"[Moonshine] usage: /goto <x y [z] | questN [target] | soul_name | NPC name>\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal x, y = tonumber(words[1]), tonumber(words[2])\n";
    s += "\tif x ~= nil and y ~= nil then\n";
    s += "\t\tlocal z = tonumber(words[3]) or (" + g + ".Ground and " + g + ".Ground(x, y, 100)) or 60\n";
    s += "\t\tlocal me = " + g + ".Player()\n";
    s += "\t\tpcall(function() System.ExecuteCommand(string.format(\"goto %.2f %.2f %.2f\", x, y, z)) end)\n";
    s += "\t\tif me ~= nil and me.SetWorldPos ~= nil then\n";
    s += "\t\t\tlocal pp = me:GetWorldPos()\n";
    s += "\t\t\tif pp == nil or (pp.x - x)^2 + (pp.y - y)^2 > 4 then pcall(function() me:SetWorldPos({ x = x, y = y, z = z }) end) end\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(string.format(\"[Moonshine] /goto %.1f %.1f %.1f\", x, y, z))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal wantTarget = (#words >= 2 and string.lower(words[#words]) == \"target\")\n";
    s += "\tlocal qn = tonumber(words[1])\n";
    s += "\tif qn ~= nil then\n";
    s += "\t\tlocal ids = {}\n";
    s += "\t\tfor id, q in pairs(" + g + ".quests or {}) do\n";
    s += "\t\t\tif type(id) == \"string\" and not string.match(id, \"^q_?qaf?_\") and (type(q) ~= \"table\" or q.kind ~= \"favor\") then\n";
    s += "\t\t\t\tids[#ids + 1] = id\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\ttable.sort(ids)\n";
    s += "\t\tlocal qid = ids[qn]\n";
    s += "\t\tlocal q = qid ~= nil and " + g + ".quests[qid] or nil\n";
    s += "\t\tif q == nil then " + g + ".Log(\"[Moonshine] no quest #\" .. tostring(qn)); return end\n";
    s += "\t\tlocal soul = (wantTarget and q.holder ~= nil and q.holder ~= \"\") and q.holder or q.giver\n";
    s += "\t\tlocal lbl = (" + g + ".soulNames and " + g + ".soulNames[soul]) or soul\n";
    s += "\t\t" + g + ".Log(\"[Moonshine] \" .. tostring(" + g + ".Teleport(soul, lbl, nil)))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal qExact = " + g + ".quests and " + g + ".quests[words[1]] or nil\n";
    s += "\tif qExact ~= nil then\n";
    s += "\t\tlocal soul = (wantTarget and qExact.holder ~= nil and qExact.holder ~= \"\") and qExact.holder or qExact.giver\n";
    s += "\t\tlocal lbl = (" + g + ".soulNames and " + g + ".soulNames[soul]) or soul\n";
    s += "\t\t" + g + ".Log(\"[Moonshine] \" .. tostring(" + g + ".Teleport(soul, lbl, nil)))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal query = table.concat(words, \" \")\n";
    s += "\tif System.GetEntityByName(query) ~= nil or (" + g + ".soulNames and " + g + ".soulNames[query] ~= nil) then\n";
    s += "\t\tlocal lbl = (" + g + ".soulNames and " + g + ".soulNames[query]) or query\n";
    s += "\t\t" + g + ".Log(\"[Moonshine] \" .. tostring(" + g + ".Teleport(query, lbl, nil)))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal qlo = string.lower(query)\n";
    s += "\tlocal bestSoul, bestName, bestScore = nil, nil, 0\n";
    s += "\tfor sn, fn in pairs(" + g + ".soulNames or {}) do\n";
    s += "\t\tlocal flo = string.lower(fn)\n";
    s += "\t\tlocal score = 0\n";
    s += "\t\tif flo == qlo or string.lower(sn) == qlo then score = 4\n";
    s += "\t\telseif string.find(flo, qlo, 1, true) ~= nil then score = 2\n";
    s += "\t\telseif string.find(string.lower(sn), qlo, 1, true) ~= nil then score = 1 end\n";
    s += "\t\tif score > 0 then\n";
    s += "\t\t\tlocal loaded = (System.GetEntityByName(sn) ~= nil) and 1 or 0\n";
    s += "\t\t\tlocal total = score * 2 + loaded\n";
    s += "\t\t\tif total > bestScore then bestSoul, bestName, bestScore = sn, fn, total end\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif bestSoul ~= nil then\n";
    s += "\t\t" + g + ".Log(\"[Moonshine] \" .. tostring(" + g + ".Teleport(bestSoul, bestName, nil)))\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"[Moonshine] /goto: no loaded entity or NPC matched '\" .. query .. \"'\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Teleport(soul, label, spots)\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tif me == nil or me.GetWorldPos == nil then return \"no player to move\" end\n";
    s += "\tlabel = label or soul\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(soul) end)\n";
    s += "\tlocal to, how\n";
    s += "\tif e ~= nil and e.GetWorldPos ~= nil then\n";
    s += "\t\tlocal tp, pp = e:GetWorldPos(), me:GetWorldPos()\n";
    s += "\t\tlocal dx, dy = pp.x - tp.x, pp.y - tp.y\n";
    s += "\t\tlocal d = math.sqrt(dx * dx + dy * dy)\n";
    s += "\t\tif d < 0.01 then dx, dy, d = 1, 0, 1 end\n";
    s += "\t\tto = { x = tp.x + dx / d * 2, y = tp.y + dy / d * 2, z = tp.z }\n";
    s += "\t\thow = string.format(\"beside %s, who was %.0fm away\", label, d)\n";
    s += "\telse\n";
    s += "\t\tif type(spots) ~= \"table\" or #spots == 0 then\n";
    s += "\t\t\treturn label .. \" (\" .. soul .. \") is not loaded here and has no routine spot to go to\"\n";
    s += "\t\tend\n";
    s += "\t\tlocal hour = nil\n";
    s += "\t\tpcall(function() hour = Calendar.GetWorldHourOfDay() end)\n";
    s += "\t\tlocal minute = type(hour) == \"number\" and hour * 60 or nil\n";
    s += "\t\tlocal pick = nil\n";
    s += "\t\tif minute ~= nil then\n";
    s += "\t\t\tfor _, sp in ipairs(spots) do\n";
    s += "\t\t\t\tif sp[1] < sp[2] and minute >= sp[1] and minute < sp[2] then pick = sp; break end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif pick == nil then\n";
    s += "\t\t\tfor _, sp in ipairs(spots) do if sp[1] == sp[2] then pick = sp; break end end\n";
    s += "\t\tend\n";
    s += "\t\tif pick == nil then pick = spots[1] end\n";
    s += "\t\tto = { x = pick[3] + 2, y = pick[4], z = pick[5] }\n";
    s += "\t\thow = string.format(\"at %s's spot for %s (%s is not loaded here)\", label,\n";
    s += "\t\t\tminute ~= nil and string.format(\"%d:00\", math.floor(hour)) or \"the hour\", soul)\n";
    s += "\tend\n";
    s += "\tlocal function move()\n";
    s += "\t\tpcall(function() System.ExecuteCommand(string.format(\"goto %.2f %.2f %.2f\", to.x, to.y, to.z)) end)\n";
    s += "\t\tlocal function gap()\n";
    s += "\t\t\tlocal pp = me:GetWorldPos()\n";
    s += "\t\t\treturn math.sqrt((pp.x - to.x) ^ 2 + (pp.y - to.y) ^ 2)\n";
    s += "\t\tend\n";
    s += "\t\tif gap() > 1 then pcall(function() me:SetWorldPos(to) end) end\n";
    s += "\t\tpcall(function() Script.SetTimer(1000, function()\n";
    s += "\t\t\tlocal left = gap()\n";
    s += "\t\t\tif left <= 3 then\n";
    s += "\t\t\t\t" + g + ".Log(string.format(\"BRIDGE console Henry is %s\", how))\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\t" + g + ".Log(string.format(\"BRIDGE console the teleport did not hold, Henry is %.0fm off; is the game in -devmode?\", left))\n";
    s += "\t\t\tend\n";
    s += "\t\tend) end)\n";
    s += "\tend\n";
    s += "\tlocal mounted = false\n";
    s += "\tpcall(function() mounted = me.human:IsMounted() end)\n";
    s += "\tif mounted then\n";
    s += "\t\tpcall(function() me.human:Dismount() end)\n";
    s += "\t\tpcall(function() Script.SetTimer(4000, move) end)\n";
    s += "\t\treturn string.format(\"dismounting, then %s (%.1f %.1f %.1f)\", how, to.x, to.y, to.z)\n";
    s += "\tend\n";
    s += "\tmove()\n";
    s += "\treturn string.format(\"going %s (%.1f %.1f %.1f)\", how, to.x, to.y, to.z)\n";
    s += "end\n";
    s += "\n";
    // The giver's carrying (the app's `fast_travel` directive; npcdb.hpp has_fast_travel;
    // notes.md 25 Oct 2026): Henry taken to the quest's spot and the clock wound on to its
    // hour, as the game's own carriage does for a widow's champion. One road, the same with
    // and without -devmode (26 Oct 2026, kept so for maintenance and testing): the clock is
    // wound first, Calendar.SetWorldTime as player.lua's own wait does, and only ever
    // forward, the hour already past being tomorrow's; then me:SetWorldPos to the spot,
    // which holds for a dismounted Henry without devmode (carry_probe_nodev, 25 Oct), the
    // terrain under the spot standing in for a z written lower than it (a spot measured on
    // different ground, within reason: stand on it rather than in it; lower is paving over
    // terrain). Dismounted first, and sent once the dismount has played (mounted, no
    // teleport holds). Armed as the directive arrives, it waits for the conversation to be
    // gone (the giver's answer is still being said), a second at a time, and gives up after
    // two minutes. The log a second after he lands says where, how far off, and what the
    // clock reads. The game's own carriage (Last Will's CutsceneHandler on a level-bound
    // CutsceneHolder) and the console's `wh_pl_FakeFastTravelTo` were both tried and set
    // aside: the first wants level data the mod does not ship, the second -devmode (README,
    // "The quest's own carriage").
    // `wait` is the app's fast_travel_wait (bugs.txt 21 Nov 2026): the carry asked outside
    // its hours, and the clock to be wound on to the window's start first (FastTravelGo).
    s += "function " + g + ".FastTravelArm(id, q, tries, wait)\n";
    s += "\ttries = tries or 0\n";
    s += "\tif not " + g + ".InDialog() and not " + g + ".active then\n";
    s += "\t\t" + g + ".FastTravelGo(id, q, wait)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif tries >= 120 then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" carrying given up, the conversation never ended\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(1000, function() " + g + ".FastTravelArm(id, q, tries + 1, wait) end) end)\n";
    s += "end\n";
    // The holder set down for the carry (npcdb.hpp fast_travel_holder_to; emit.hpp
    // kCarryHolder*; README, "The holder set down at the gate"): as Henry lands, the man he
    // is to follow is put on the quest's spot, his back to the landing, and Henry's view
    // turned to him (actor:PlayerSetViewAngles, as the shipped SpawnPoint.lua turns the
    // player; no console in it), so he is before Henry's eyes and the look hint (WatchLook)
    // goes up within the watch's tick. SetWorldPos holds on a soul mid-routine and he goes
    // on with his evening from where he is put: to one of his waiting spots by the gate, or
    // home (carry_holder_probe, three evenings). Not when the street is over for this quest
    // (done, handed, seen, followed), when he is dead or not loaded, when he is in at the
    // witness's, or when he is outdoors within followLookMetres of the landing already --
    // then Henry is turned to him where he stands. For kCarryHolderChecks seconds after, a
    // second at a time, he is put back if something has taken him further than his feet
    // could (kCarryHolderStrayMetres): the clock has just been wound nine hours.
    s += g + ".carryHolderStrayMetres = " + health_text(kCarryHolderStrayMetres) + "\n";
    s += g + ".carryHolderChecks = " + std::to_string(kCarryHolderChecks) + "\n";
    s += g + ".carryWoundSettleMs = " + std::to_string(kCarryWoundSettleMs) + "\n";
    s += "function " + g + ".FaceFrom(me, from, p)\n";
    s += "\tlocal dx, dy = p.x - from.x, p.y - from.y\n";
    s += "\tif dx * dx + dy * dy < 0.01 then return end\n";
    // About z: zero is north (+y), positive to the west.
    s += "\tlocal yaw = math.atan2(-dx, dy)\n";
    s += "\tpcall(function() me.actor:PlayerSetViewAngles({ x = 0, y = 0, z = yaw }) end)\n";
    s += "end\n";
    // Reusable LookAtPoint: turns Henry's camera with BOTH horizontal yaw AND vertical pitch
    // (looking down at ground clues or up at upstairs windows).
    s += "function " + g + ".LookAtPoint(me, p)\n";
    s += "\tif me == nil or p == nil or me.GetWorldPos == nil then return end\n";
    s += "\tlocal from = me:GetWorldPos()\n";
    s += "\tlocal eyeZ = from.z + 1.65\n";
    s += "\tlocal dx, dy, dz = p.x - from.x, p.y - from.y, p.z - eyeZ\n";
    s += "\tlocal horiz = math.sqrt(dx * dx + dy * dy)\n";
    s += "\tif horiz < 0.05 and math.abs(dz) < 0.05 then return end\n";
    s += "\tlocal yaw = math.atan2(-dx, dy)\n";
    s += "\tlocal pitch = math.atan2(dz, math.max(horiz, 0.05))\n";
    s += "\tpcall(function() me.actor:PlayerSetViewAngles({ x = pitch, y = 0, z = yaw }) end)\n";
    s += "end\n";
    s += "function " + g + ".FastTravelHolder(id, q, me, to, tries)\n";
    s += "\tlocal ft = q.fastTravel\n";
    s += "\tif ft == nil or ft.holder == nil or q.target == nil then return end\n";
    s += "\ttries = tries or 0\n";
    s += "\tlocal spot = ft.holder\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\tif e == nil or e.GetWorldPos == nil then\n";
    s += "\t\tif tries == 0 then " + g + ".Log(\"BRIDGE quest \" .. id .. \" carry leaves \" .. q.target .. \": not loaded\") end\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal tp = e:GetWorldPos()\n";
    s += "\tlocal function flat(a, b) return math.sqrt((a.x - b.x) ^ 2 + (a.y - b.y) ^ 2) end\n";
    s += "\tlocal function again()\n";
    s += "\t\tif tries >= " + g + ".carryHolderChecks then return end\n";
    s += "\t\tpcall(function() Script.SetTimer(1000, function() " + g + ".FastTravelHolder(id, q, me, to, tries + 1) end) end)\n";
    s += "\tend\n";
    s += "\tif tries == 0 then\n";
    s += "\t\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\t\tlocal why, near = nil, false\n";
    s += "\t\tlocal dead = false\n";
    s += "\t\tpcall(function() dead = e.actor:IsDead() == true end)\n";
    s += "\t\tlocal inside = " + g + ".Indoors(tp)\n";
    s += "\t\tlocal home = nil\n";
    s += "\t\tif q.bedPos ~= nil then\n";
    s += "\t\t\thome = " + g + ".HomeGap(q, tp, nil)\n";
    s += "\t\telseif q.seenWith ~= nil then\n";
    s += "\t\t\tpcall(function() home = " + g + ".HomeGap(q, tp, System.GetEntityByName(q.seenWith):GetWorldPos()) end)\n";
    s += "\t\tend\n";
    s += "\t\tif dead then\n";
    s += "\t\t\twhy = \"dead\"\n";
    s += "\t\telseif f.done or f.handed or f.seen or f.followed then\n";
    s += "\t\t\twhy = \"the street is over\"\n";
    s += "\t\telseif " + g + ".entered[id] or (inside == true and home ~= nil and home <= " + g + ".enterWithMetres) then\n";
    s += "\t\t\twhy = \"in at the witness's\"\n";
    s += "\t\telseif inside ~= true and flat(tp, to) <= " + g + ".followLookMetres then\n";
    s += "\t\t\twhy, near = string.format(\"%.1fm from the landing already\", flat(tp, to)), true\n";
    s += "\t\tend\n";
    s += "\t\tif why ~= nil then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" carry leaves \" .. q.target .. \": \" .. why)\n";
    s += "\t\t\tif near then " + g + ".FaceFrom(me, to, tp) end\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\telseif flat(tp, spot) <= " + g + ".carryHolderStrayMetres then\n";
    s += "\t\treturn again()\n";
    s += "\tend\n";
    // His back to the landing: a man walking off, not one waiting for Henry.
    s += "\tlocal dx, dy = spot.x - to.x, spot.y - to.y\n";
    s += "\tlocal n = math.max(math.sqrt(dx * dx + dy * dy), 0.01)\n";
    s += "\tlocal ok = pcall(function() e:SetWorldPos({ x = spot.x, y = spot.y, z = spot.z }) end)\n";
    s += "\tpcall(function() e:SetDirectionVector({ x = dx / n, y = dy / n, z = 0 }) end)\n";
    s += "\t" + g + ".FaceFrom(me, to, spot)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s carry set %s down at %.1f %.1f %.1f, %.1fm from the landing, from %.0fm off%s%s\",\n";
    s += "\t\tid, q.target, spot.x, spot.y, spot.z, flat(spot, to), flat(tp, to),\n";
    s += "\t\ttries > 0 and string.format(\", again after %ds: he had been taken %.0fm from it\", tries, flat(tp, spot)) or \"\",\n";
    s += "\t\tok and \"\" or \", SetWorldPos raised\"))\n";
    s += "\tagain()\n";
    s += "end\n";
    // What the duel's man carries into the yard (bugs.txt 25 Nov 2026), given as the carry
    // is asked for: a torch (emit.hpp kDuelTorchClass) where he has none, which the
    // engine's auto torch lights under the graph's ForceAllowAutoTorch (yardTorch); and
    // his purse topped up to q.purse groschen (npcdb.hpp purse_groschen) where it is
    // lighter, so the spared man has it to hand over and the killed one has it on him.
    // Nothing is taken from him. Each is said in the log.
    s += "function " + g + ".DuelKit(id, q)\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\tif e == nil or e.inventory == nil then " + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. tostring(q.target) .. \" not loaded for his torch and purse\") return end\n";
    s += "\tlocal torch = nil\n";
    s += "\tpcall(function() torch = e.inventory:FindItem(" + g + ".duelTorchClass) end)\n";
    s += "\tif torch == nil then\n";
    s += "\t\tlocal ok, err = pcall(function() e.inventory:CreateItem(" + g + ".duelTorchClass, 100, 1) end)\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: a torch put in %s's pack for the yard%s\", id, q.target, ok and \"\" or (\", CreateItem raised \" .. tostring(err))))\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. q.target .. \" has a torch of his own for the yard\")\n";
    s += "\tend\n";
    s += "\tif q.purse == nil or q.purse <= 0 then return end\n";
    s += "\tlocal have = 0\n";
    s += "\tpcall(function() have = e.inventory:GetMoney() or 0 end)\n";
    s += "\tif have >= q.purse then\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s's purse reads %.1f groschen, %d wanted; left as it is\", id, q.target, have, q.purse))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal add = math.floor((q.purse - have) * 10 + 0.5)\n";
    s += "\tlocal ok, err = pcall(function() e.inventory:CreateItem(ItemUtils.itemIDs.money, 100, add) end)\n";
    s += "\tlocal after = have\n";
    s += "\tpcall(function() after = e.inventory:GetMoney() or have end)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s's purse made up from %.1f to %.1f groschen (%d wanted)%s\", id, q.target, have, after, q.purse, ok and \"\" or (\", CreateItem raised \" .. tostring(err))))\n";
    s += "end\n";
    s += "function " + g + ".FastTravelGo(id, q, wait)\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tlocal ft = q.fastTravel\n";
    s += "\tif me == nil or me.GetWorldPos == nil or ft == nil then return end\n";
    s += "\tlocal to = { x = ft.x, y = ft.y, z = ft.z }\n";
    // A duel's carry is a cut (bugs.txt 24 Nov 2026: "kept faded to black until the setup
    // is complete and we enter into the cutscene"): the screen blacked here, before the
    // dismount, the yard token, the clock and the set-down, and lit again as his say is
    // seen open (WatchDuel), or as the men are loosed without one (DuelLoose), or when
    // the spring cannot go (DuelSpring) -- and kDuelBlackMaxMs from here whatever happened.
    s += "\tif q.kind == \"duel\" then\n";
    s += "\t\t" + g + ".Black(true, \"the carry to the yard\")\n";
    s += "\t\tlocal cut = " + g + ".blackSeq\n";
    s += "\t\tpcall(function() Script.SetTimer(" + g + ".duelBlackMaxMs, function()\n";
    s += "\t\t\tif " + g + ".blackSeq == cut then " + g + ".Black(false, \"the cut's limit\") end\n";
    s += "\t\tend) end)\n";
    s += "\tend\n";
    s += "\tlocal function carry()\n";
    s += "\t\tlocal ahead = nil\n";
    s += "\t\tlocal hour, now = nil, " + g + ".WorldTime()\n";
    s += "\t\tpcall(function() hour = Calendar.GetWorldHourOfDay() end)\n";
    // A duel's carry is now (npcdb.hpp: no fast_travel_at, at -1): the clock stands --
    // unless Henry asked to wait for its hours (`wait`, the app's fast_travel_wait) with
    // the hour outside them, when it is wound on to their start (bugs.txt 21 Nov 2026).
    s += "\t\tlocal at = ft.at\n";
    s += "\t\tif wait and type(hour) == \"number\" and ft.from ~= nil and ft.to ~= nil\n";
    s += "\t\t\t\tand (hour < ft.from or hour >= ft.to) then\n";
    s += "\t\t\tat = ft.from\n";
    s += "\t\tend\n";
    s += "\t\tif type(hour) == \"number\" and now ~= nil and at ~= nil and at >= 0 then\n";
    s += "\t\t\tahead = (at - hour) % 24\n";
    s += "\t\t\tif ahead > 0.01 then pcall(function() Calendar.SetWorldTime(now + ahead * 3600) end) end\n";
    s += "\t\tend\n";
    // The clock wound, the setting down waits for the engine's re-placing of every soul
    // for the skipped hours (kCarryWoundSettleMs; bugs.txt 23 Nov 2026): a man set down in
    // the same tick was taken 47 m off his spot by it. Nothing wound, nothing waited.
    s += "\t\tlocal function land()\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal ground = System.GetTerrainElevation(to.x, to.y)\n";
    s += "\t\t\tif type(ground) == \"number\" and ground > to.z and ground - to.z <= 5 then to.z = ground end\n";
    s += "\t\tend)\n";
    s += "\t\tpcall(function() me:SetWorldPos(to) end)\n";
    // The street watch is told (WatchFollow's grace): the holder is re-placed by the clock's
    // winding and stands wherever the engine put him, often beside the gate.
    s += "\t\t" + g + ".followGraceAt = " + g + ".Now()\n";
    // The man to follow, set down in sight of the landing (FastTravelHolder, above); a
    // duel's man set down facing it, with his friends made at Henry's back (DuelSpring).
    s += "\t\tlocal okHolder, errHolder = true, nil\n";
    s += "\t\tif q.kind == \"duel\" then\n";
    s += "\t\t\tokHolder, errHolder = pcall(" + g + ".DuelSpring, id, q, me, to)\n";
    s += "\t\telse\n";
    s += "\t\t\tokHolder, errHolder = pcall(" + g + ".FastTravelHolder, id, q, me, to)\n";
    s += "\t\tend\n";
    s += "\t\tif not okHolder then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" carry's holder raised \" .. tostring(errHolder))\n";
    s += "\t\t\t" + g + ".Black(false, \"the carry's holder raised\")\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Script.SetTimer(1000, function()\n";
    s += "\t\t\tlocal pp = me:GetWorldPos()\n";
    s += "\t\t\tlocal read = nil\n";
    s += "\t\t\tpcall(function() read = Calendar.GetWorldHourOfDay() end)\n";
    s += "\t\t\t" + g + ".Log(string.format(\"BRIDGE quest %s carried Henry to %.1f %.1f %.1f, %.1fm off, %s on, the clock reads %s\",\n";
    s += "\t\t\t\tid, to.x, to.y, to.z, math.sqrt((pp.x - to.x) ^ 2 + (pp.y - to.y) ^ 2),\n";
    s += "\t\t\t\tahead ~= nil and string.format(\"%.1fh\", ahead) or \"no hours\",\n";
    s += "\t\t\t\ttype(read) == \"number\" and string.format(\"%.2f\", read) or \"nil\"))\n";
    s += "\t\tend) end)\n";
    s += "\t\tend\n";
    s += "\t\tif ahead ~= nil and ahead > 0.01 then\n";
    s += "\t\t\t" + g + ".Log(string.format(\"BRIDGE quest %s clock wound %.1fh; the carry follows once the souls are re-placed\", id, ahead))\n";
    s += "\t\t\tpcall(function() Script.SetTimer(" + g + ".carryWoundSettleMs, land) end)\n";
    s += "\t\telse\n";
    s += "\t\t\tland()\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // A duel's man's day the yard from here (q.yardToken; bugs.txt 24 Nov 2026): the token
    // first, and the carry kDuelYardLeadMs after it, so the graph has the yard tag on --
    // and the scheduler his goal moved to the wrapper on his duel spot -- before the clock
    // is wound and the engine re-places the souls for the skipped hours; without it the
    // 24 Nov runs read him 40 m off along the line to his tavern seat as his say was asked
    // for, and the forced dialogue set up where the scheduler had him.
    s += "\tlocal function go()\n";
    s += "\t\tif q.kind == \"duel\" then pcall(" + g + ".DuelKit, id, q) end\n";
    s += "\t\tif q.kind == \"duel\" and q.yardToken ~= nil then\n";
    s += "\t\t\t" + g + ".Token(q, q.yardToken)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. tostring(q.target) .. \"'s day is the yard from here; the carry follows\")\n";
    s += "\t\t\tpcall(function() Script.SetTimer(" + g + ".duelYardLeadMs, carry) end)\n";
    s += "\t\telse\n";
    s += "\t\t\tcarry()\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal mounted = false\n";
    s += "\tpcall(function() mounted = me.human:IsMounted() end)\n";
    s += "\tif mounted then\n";
    s += "\t\tpcall(function() me.human:Dismount() end)\n";
    s += "\t\tpcall(function() Script.SetTimer(4000, go) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" carrying Henry once he is off the horse\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tgo()\n";
    s += "end\n";
    s += "\n";
    // A duel sprung (npcdb.hpp kind "duel"; bugs.txt 20 Nov 2026, In the Stocks): as Henry
    // lands at the yard the man who challenged him is set down on the quest's holder spot
    // facing him (SetWorldPos, as FastTravelHolder does, and turned to the landing rather
    // than from it), and the ambush token goes in Henry's pocket for the graph's trigger.
    // Then the men: with a taunt written (npcdb.hpp duel_taunt; bugs.txt 22 Nov 2026) the
    // token brings up the man's forced dialogue first, and its end (DuelTaunted) -- or
    // kDuelTauntSeconds without it (WatchDuel) -- is when DuelLoose makes the two of
    // brawl_with kDuelBehindMetres behind Henry, a pace apart, out of their own souls
    // (random-encounter bandits, at the game's own scaling), each with a sword in hand so
    // the first blow is a blow, and sends the sprung token the graph's brawl waits on, which
    // sets the man and them on Henry together (emit_brawl: the `brawlers` asset is their
    // souls). Without a taunt they are made and the brawl begun as he lands. The spawn is the
    // engine's own System.SpawnEntity with class NPC and guidSharedSoulId (spawn_probe.lua,
    // 2 Oct 2026: the soul binds -- faction, class, name); the shipped CombatDebug.lua's
    // XGenAIModule.SpawnEntity is nil in the retail build, which is how the first duel went
    // (kcd.log 21 Nov 2026: both "could not be made", and with nobody to count down the
    // man was cowed in the same tick). Their names are kept in the store (spawned) and
    // their entity ids beside it, for WatchDuel to count them down and DuelFinish to see to the
    // breathing (the ids in memory only: an entity id is the engine's handle, not a
    // thing for the save). A soul that will not spawn is logged and the duel goes on with
    // those that did, or with the man alone.
    s += g + ".duelBehindMetres = " + health_text(kDuelBehindMetres) + "\n";
    s += g + ".duelSword = \"" + std::string(kDuelSwordPreset) + "\"\n";
    s += g + ".duelTauntSeconds = " + std::to_string(kDuelTauntSeconds) + "\n";
    s += g + ".duelSayDelayMs = " + std::to_string(kDuelSayDelayMs) + "\n";
    s += g + ".duelYardLeadMs = " + std::to_string(kDuelYardLeadMs) + "\n";
    s += g + ".duelKneelMetres = " + health_text(kDuelKneelMetres) + "\n";
    s += g + ".duelKneelFaceMs = " + std::to_string(kDuelKneelFaceMs) + "\n";
    s += g + ".duelKneelFaceTickMs = " + std::to_string(kDuelKneelFaceTickMs) + "\n";
    s += g + ".duelTorchClass = \"" + std::string(kDuelTorchClass) + "\"\n";
    s += g + ".duelCowedInClip = \"" + std::string(kDuelCowedInClip) + "\"\n";
    s += g + ".duelCowedLoopClip = \"" + std::string(kDuelCowedLoopClip) + "\"\n";
    s += g + ".duelCowedLayer = " + std::to_string(kDuelCowedLayer) + "\n";
    s += g + ".duelCowedBlend = " + health_text(kDuelCowedBlend) + "\n";
    s += g + ".duelKillHealth = " + std::to_string(kDuelKillHealth) + "\n";
    s += g + ".duelBlackMaxMs = " + std::to_string(kDuelBlackMaxMs) + "\n";
    s += g + ".duelHoldMetres = " + health_text(kDuelHoldMetres) + "\n";
    s += g + ".duelPinTickMs = " + std::to_string(kDuelPinTickMs) + "\n";
    s += g + ".duelPinMetres = " + health_text(kDuelPinMetres) + "\n";
    s += g + ".duelPinAfterMs = " + std::to_string(kDuelPinAfterMs) + "\n";
    s += g + ".duelPinMaxMs = " + std::to_string(kDuelPinMaxMs) + "\n";
    s += g + ".duelStandSeconds = " + std::to_string(kDuelStandSeconds) + "\n";
    s += g + ".duelEyeMetres = " + health_text(kDuelEyeMetres) + "\n";
    s += g + ".duelLeashMetres = " + health_text(kDuelLeashMetres) + "\n";
    s += g + ".duelLeashBackMetres = " + health_text(kDuelLeashBackMetres) + "\n";
    s += g + ".duelStuckSeconds = " + std::to_string(kDuelStuckSeconds) + "\n";
    s += g + ".duelStuckMetres = " + health_text(kDuelStuckMetres) + "\n";
    // The spot each duel's man was in fact set down on (DuelPlace: the written one, or a
    // clear quarter), and where each made man was made (DuelLoose; the stuck check).
    s += g + ".duelSpot = {}\n";
    s += g + ".duelMadeAt = {}\n";
    s += g + ".duelReplaced = {}\n";
    // Nothing solid between two points at eye height: a ray from one to the other against
    // the static world and the terrain, with Henry left out of it. An engine without the
    // ray says clear.
    s += "function " + g + ".Clear(a, b)\n";
    s += "\tlocal hit = false\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal p = " + g + ".Player()\n";
    s += "\t\tlocal hits = {}\n";
    s += "\t\tlocal from = { x = a.x, y = a.y, z = a.z + " + g + ".duelEyeMetres }\n";
    s += "\t\tlocal dir = { x = b.x - a.x, y = b.y - a.y, z = b.z - a.z }\n";
    s += "\t\tlocal n = Physics.RayWorldIntersection(from, dir, 1, ent_static + ent_terrain, p and p.id or nil, nil, hits)\n";
    s += "\t\thit = type(n) == \"number\" and n > 0\n";
    s += "\tend)\n";
    s += "\treturn not hit\n";
    s += "end\n";
    // The man's spot for the duel: the written one when nothing stands between it and the
    // landing, else the same distance out on the landing's other quarters, the first
    // clear; the floor under it from Ground. Kept per duel for the hold and the watch.
    s += "function " + g + ".DuelPlace(id, q, to)\n";
    s += "\tlocal ft = q.fastTravel\n";
    s += "\tif ft == nil or ft.holder == nil then return nil end\n";
    s += "\tlocal w = ft.holder\n";
    s += "\tlocal dx, dy = w.x - to.x, w.y - to.y\n";
    s += "\tlocal tries = {\n";
    s += "\t\t{ \"as written\", w.x, w.y }, { \"across the landing\", to.x - dx, to.y - dy },\n";
    s += "\t\t{ \"to the landing's left\", to.x - dy, to.y + dx }, { \"to the landing's right\", to.x + dy, to.y - dx } }\n";
    s += "\tfor k, t in ipairs(tries) do\n";
    s += "\t\tlocal spot = { x = t[2], y = t[3], z = " + g + ".Ground(t[2], t[3], w.z) }\n";
    s += "\t\tif " + g + ".Clear(to, spot) then\n";
    s += "\t\t\tif k > 1 then " + g + ".Log(string.format(\"BRIDGE quest %s duel: the spot as written is walled off from the landing; %s set down %s at %.1f %.1f %.1f\", id, tostring(q.target), t[1], spot.x, spot.y, spot.z)) end\n";
    s += "\t\t\t" + g + ".duelSpot[id] = spot\n";
    s += "\t\t\treturn spot\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: no clear quarter round the landing; the spot as written\")\n";
    s += "\tlocal spot = { x = w.x, y = w.y, z = " + g + ".Ground(w.x, w.y, w.z) }\n";
    s += "\t" + g + ".duelSpot[id] = spot\n";
    s += "\treturn spot\n";
    s += "end\n";
    s += "function " + g + ".DuelSpotOf(id, q)\n";
    s += "\treturn " + g + ".duelSpot[id] or (q.fastTravel and q.fastTravel.holder) or nil\n";
    s += "end\n";
    // When each duel landed and was loosed (Now, this session; a reload starts the clocks
    // again), and which made men have been seen on their feet.
    s += g + ".duelLandedAt = {}\n";
    s += g + ".duelLoosedAt = {}\n";
    s += g + ".duelStood = {}\n";
    s += g + ".duelIds = {}\n";
    // The screen blacked for the yard's cut, or lit (emit.hpp kDuelBlackMaxMs; behaviors.md
    // §8.5): the Global_User_Brightness post-process parameter at 0 is black with the HUD
    // left, at 1 the world again. It cannot be read back, so `black` is the record, and
    // the lighting is asked for only when the record says the screen is dark -- except
    // forced (a load: a save made in the dark would otherwise stay so).
    s += g + ".black = false\n";
    // Which cut this is (blackSeq): the limit timer a carry arms lifts only its own cut, not
    // a later carry's (the harness: a carry with nothing to spring, lit at once, whose
    // timer then fell in the middle of the next).
    s += g + ".blackSeq = 0\n";
    s += "function " + g + ".Black(on, why, force)\n";
    s += "\tif on == " + g + ".black and not force then return end\n";
    s += "\t" + g + ".black = on\n";
    s += "\tif on then " + g + ".blackSeq = " + g + ".blackSeq + 1 end\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tSystem.SetPostProcessFxParam(\"Global_User_Brightness\", on and 0 or 1)\n";
    s += "\t\tif not on and UIAction ~= nil and UIAction.HideElement ~= nil then\n";
    s += "\t\t\tUIAction.SetVariable(\"MoonshineFade\", 0, \"alpha\", 0)\n";
    s += "\t\t\tUIAction.HideElement(\"MoonshineFade\", 0)\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\t" + g + ".Log(\"BRIDGE screen \" .. (on and \"black\" or \"lit\") .. \" (\" .. tostring(why) .. \")\" .. (ok and \"\" or (\": \" .. tostring(err))))\n";
    s += "end\n";
    s += "function " + g + ".DuelSpring(id, q, me, to)\n";
    s += "\tlocal ft = q.fastTravel\n";
    s += "\tif ft == nil or ft.holder == nil or q.target == nil then " + g + ".Black(false, \"no yard to spring\") return end\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif f.ambushed then " + g + ".Log(\"BRIDGE quest \" .. id .. \" duel already sprung\") " + g + ".Black(false, \"already sprung\") return end\n";
    s += "\tlocal spot = ft.holder\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\tif e == nil or e.GetWorldPos == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. q.target .. \" not loaded\")\n";
    s += "\t\t" + g + ".Black(false, \"the man is not loaded\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal dead = false\n";
    s += "\tpcall(function() dead = e.actor:IsDead() == true end)\n";
    s += "\tif dead then " + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. q.target .. \" is dead\") " + g + ".Black(false, \"the man is dead\") return end\n";
    // Him on his spot -- the written one, or a clear quarter (DuelPlace) -- facing the
    // landing; Henry turned to him.
    s += "\tspot = " + g + ".DuelPlace(id, q, to) or spot\n";
    s += "\tlocal dx, dy = to.x - spot.x, to.y - spot.y\n";
    s += "\tlocal n = math.max(math.sqrt(dx * dx + dy * dy), 0.01)\n";
    s += "\tlocal ok = pcall(function() e:SetWorldPos({ x = spot.x, y = spot.y, z = spot.z }) end)\n";
    s += "\tpcall(function() e:SetDirectionVector({ x = dx / n, y = dy / n, z = 0 }) end)\n";
    s += "\t" + g + ".FaceFrom(me, to, spot)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s set down at %.1f %.1f %.1f, %.1fm from the landing%s\",\n";
    s += "\t\tid, q.target, spot.x, spot.y, spot.z, n, ok and \"\" or \", SetWorldPos raised\"))\n";
    s += "\tf.spawned = {}\n";
    s += "\tf.loosed = nil\n";
    s += "\t" + g + ".duelIds[id] = {}\n";
    s += "\t" + g + ".duelMade[id] = nil\n";
    s += "\t" + g + ".state.quests[id] = f\n";
    s += "\t" + g + ".duelLandedAt[id] = " + g + ".Now()\n";
    s += "\t" + g + ".duelStood[id] = {}\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"ambushed\")\n";
    s += "\t" + g + ".WatchArm(\"duel\")\n";
    // With a taunt written the token -- the forced dialogue -- is asked for a moment after
    // the landing (kDuelSayDelayMs), not in the tick that set the two down: the 23 Nov run
    // played it with no model in view and the man 28 m off at its end. He is put back on
    // his spot as it is asked for, should the engine have taken him in the meantime. The
    // men are made at his back now, in the dark, so the say's camera finds them there
    // (bugs.txt 25 Nov 2026); their swords stay sheathed until the loosing.
    s += "\tif q.sprungToken ~= nil then\n";
    s += "\t\t" + g + ".DuelMake(id, q, me, to)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. q.target .. \" has his say first; the men stand at Henry's back for it\")\n";
    s += "\t\t" + g + ".DuelPinStart(id)\n";
    s += "\t\tpcall(function() Script.SetTimer(" + g + ".duelSayDelayMs, function() " + g + ".DuelSay(id) end) end)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Token(q)\n";
    s += "\t\t" + g + ".DuelLoose(id, q, me, \"landing\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The say asked for (the spring token, which the graph's trigger turns into the forced
    // dialogue), the man first put back on his spot, and the taunt's count started from here.
    // Should the hold have had to move him, the token waits a second more (a few times at
    // most) rather than go in the same tick as the SetWorldPos: the 19:23 run on 23 Nov
    // put him back from 47 m and asked in one tick, and the dialogue's stand-ins and
    // camera were set up where he had been, not where he stood.
    s += "function " + g + ".DuelSay(id, tries)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif q == nil or not f.ambushed or f.loosed or f.done or f.cowed then return end\n";
    s += "\tlocal off, moved = " + g + ".DuelHold(id, q)\n";
    s += "\ttries = tries or 0\n";
    s += "\tif moved and tries < 3 then\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s's say waits a second for the put-back to take\", id, q.target))\n";
    s += "\t\tpcall(function() Script.SetTimer(1000, function() " + g + ".DuelSay(id, tries + 1) end) end)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".duelLandedAt[id] = " + g + ".Now()\n";
    s += "\t" + g + ".Token(q)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s's say asked for%s\", id, q.target,\n";
    s += "\t\toff ~= nil and string.format(\", he stands %.1fm from his spot\", off) or \", he is not loaded\"))\n";
    s += "end\n";
    s += "\n";
    // The man held on his spot while his say is waited on (bugs.txt 23 Nov 2026, the yard:
    // set down 5m from the landing out of his tavern seat, and Henry found no sign of him;
    // the engine takes a soul mid-routine back as FastTravelHolder's checks found). Each
    // tick of the wait he is measured from the spot and put back on it, facing the landing,
    // when he has gone more than a few paces from it (kDuelHoldMetres; the 23 Nov run had
    // him 28 m off and out of sight); back: how far off he was read, for the watch's log,
    // and whether he was moved.
    s += "function " + g + ".DuelHold(id, q)\n";
    s += "\tlocal ft = q.fastTravel\n";
    s += "\tif ft == nil or ft.holder == nil or q.target == nil then return nil end\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\tif e == nil or e.GetWorldPos == nil then return nil end\n";
    s += "\tlocal spot = " + g + ".DuelSpotOf(id, q)\n";
    s += "\tlocal tp = e:GetWorldPos()\n";
    s += "\tlocal off = math.sqrt((tp.x - spot.x) ^ 2 + (tp.y - spot.y) ^ 2)\n";
    s += "\tif off <= " + g + ".duelHoldMetres then return off, false end\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tlocal to = { x = ft.x, y = ft.y, z = ft.z }\n";
    s += "\tif me ~= nil and me.GetWorldPos ~= nil then to = me:GetWorldPos() end\n";
    s += "\tlocal dx, dy = to.x - spot.x, to.y - spot.y\n";
    s += "\tlocal n = math.max(math.sqrt(dx * dx + dy * dy), 0.01)\n";
    s += "\tlocal ok = pcall(function() e:SetWorldPos({ x = spot.x, y = spot.y, z = spot.z }) end)\n";
    s += "\tpcall(function() e:SetDirectionVector({ x = dx / n, y = dy / n, z = 0 }) end)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s put back on his spot from %.0fm off (read at %.1f %.1f %.1f)%s\", id, q.target, off, tp.x, tp.y, tp.z, ok and \"\" or \", SetWorldPos raised\"))\n";
    s += "\treturn off, true\n";
    s += "end\n";
    s += "\n";
    // And pinned to it from the set-down until his say has him (emit.hpp kDuelPin*; bugs.txt
    // 25 Nov 2026, the camera facing south): read every tick, put back facing Henry when
    // more than kDuelPinMetres off, quietly; one line when it lets go says how often and
    // how far. `seq` is the pin's own number, so a second carry's pin is not run twice.
    // The men made at Henry's back are held on their points by the same loop until the
    // loosing (bugs.txt 25 Nov 2026: in the say's camera they must be behind him), facing
    // him; the man's own part of it ends once his say has had him, the men's with the
    // loosing, and each is said in its own line with its count.
    s += g + ".duelPin = {}\n";
    s += "function " + g + ".DuelPinStart(id)\n";
    s += "\tlocal seq = ((" + g + ".duelPin[id] or {}).seq or 0) + 1\n";
    s += "\t" + g + ".duelPin[id] = { seq = seq, since = " + g + ".Now(), n = 0, far = 0, men = 0, menFar = 0 }\n";
    s += "\t" + g + ".DuelPin(id, seq)\n";
    s += "end\n";
    s += "function " + g + ".DuelPin(id, seq)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tlocal pin = " + g + ".duelPin[id]\n";
    s += "\tif q == nil or pin == nil or pin.seq ~= seq then return end\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tlocal why = nil\n";
    s += "\tif not f.ambushed or f.done then why = \"the duel is over\"\n";
    s += "\telseif f.loosed or f.cowed then why = \"the men are loosed\"\n";
    s += "\telseif (now - pin.since) * 1000 >= " + g + ".duelPinMaxMs then why = \"its limit\"\n";
    s += "\tend\n";
    s += "\tlocal function manLetGo(how)\n";
    s += "\t\tif pin.sayHeld then return end\n";
    s += "\t\tpin.sayHeld = true\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s pinned to his spot %d times over %.0fs, the furthest %.1fm off; let go (%s)\",\n";
    s += "\t\t\tid, tostring(q.target), pin.n, now - pin.since, pin.far, how))\n";
    // The picture, once his say has the screen: the man and his men through the camera,
    // now and at each cut while the say runs (FrameWatch; emit.hpp kFrameWatch*).
    s += "\t\tif how == \"his say has him\" then\n";
    s += "\t\t\tlocal cast = { q.target }\n";
    s += "\t\t\tfor _, name in ipairs(f.spawned or {}) do cast[#cast + 1] = name end\n";
    s += "\t\t\tpcall(" + g + ".Frame, \"duel say \" .. id, cast)\n";
    s += "\t\t\tpcall(" + g + ".FrameWatch, \"duel say \" .. id, cast)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif why ~= nil then\n";
    s += "\t\tmanLetGo(why)\n";
    s += "\t\tif #(f.spawned or {}) > 0 then\n";
    s += "\t\t\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: his men held at Henry's back %d times over %.0fs, the furthest %.1fm off; let go (%s)\",\n";
    s += "\t\t\t\tid, pin.men, now - pin.since, pin.menFar, why))\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".duelPin[id] = nil\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tlocal to = (me ~= nil and me.GetWorldPos ~= nil) and me:GetWorldPos() or { x = q.fastTravel.x, y = q.fastTravel.y, z = q.fastTravel.z }\n";
    s += "\tif not pin.sayHeld then\n";
    s += "\t\tif " + g + ".InDialog() then\n";
    s += "\t\t\tif pin.sayAt == nil then pin.sayAt = now end\n";
    s += "\t\t\tif (now - pin.sayAt) * 1000 >= " + g + ".duelPinAfterMs then manLetGo(\"his say has him\") end\n";
    s += "\t\telse\n";
    s += "\t\t\tlocal e = nil\n";
    s += "\t\t\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\t\t\tlocal spot = " + g + ".DuelSpotOf(id, q)\n";
    s += "\t\t\tif e ~= nil and e.GetWorldPos ~= nil and spot ~= nil then\n";
    s += "\t\t\t\tlocal tp = e:GetWorldPos()\n";
    s += "\t\t\t\tlocal off = math.sqrt((tp.x - spot.x) ^ 2 + (tp.y - spot.y) ^ 2)\n";
    s += "\t\t\t\tif off > " + g + ".duelPinMetres then\n";
    s += "\t\t\t\t\tlocal dx, dy = to.x - spot.x, to.y - spot.y\n";
    s += "\t\t\t\t\tlocal n = math.max(math.sqrt(dx * dx + dy * dy), 0.01)\n";
    s += "\t\t\t\t\tpcall(function() e:SetWorldPos({ x = spot.x, y = spot.y, z = spot.z }) end)\n";
    s += "\t\t\t\t\tpcall(function() e:SetDirectionVector({ x = dx / n, y = dy / n, z = 0 }) end)\n";
    s += "\t\t\t\t\tpin.n = pin.n + 1\n";
    s += "\t\t\t\t\tif off > pin.far then pin.far = off end\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // The men: each on the point he was made on, turned to Henry.
    s += "\tlocal ids, madeAt = " + g + ".duelIds[id] or {}, " + g + ".duelMadeAt[id] or {}\n";
    s += "\tfor k, name in ipairs(f.spawned or {}) do\n";
    s += "\t\tlocal at = madeAt[k]\n";
    s += "\t\tlocal down, m = " + g + ".DuelDown(name, ids[k])\n";
    s += "\t\tif at ~= nil and m ~= nil and not down then\n";
    s += "\t\t\tlocal mp = nil\n";
    s += "\t\t\tpcall(function() mp = m:GetWorldPos() end)\n";
    s += "\t\t\tlocal off = mp ~= nil and math.sqrt((mp.x - at.x) ^ 2 + (mp.y - at.y) ^ 2) or 0\n";
    s += "\t\t\tif off > " + g + ".duelPinMetres then\n";
    s += "\t\t\t\tlocal dx, dy = to.x - at.x, to.y - at.y\n";
    s += "\t\t\t\tlocal n = math.max(math.sqrt(dx * dx + dy * dy), 0.01)\n";
    s += "\t\t\t\tpcall(function() m:SetWorldPos({ x = at.x, y = at.y, z = at.z }) end)\n";
    s += "\t\t\t\tpcall(function() m:SetDirectionVector({ x = dx / n, y = dy / n, z = 0 }) end)\n";
    s += "\t\t\t\tpin.men = pin.men + 1\n";
    s += "\t\t\t\tif off > pin.menFar then pin.menFar = off end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(" + g + ".duelPinTickMs, function() " + g + ".DuelPin(id, seq) end) end)\n";
    s += "end\n";
    s += "\n";
    // The man kept within reach once the men are loosed (kDuelLeashMetres): further than
    // that from Henry he is put down a few paces from him on his spot's side, facing him.
    s += "function " + g + ".DuelLeash(id, q, pp)\n";
    s += "\tif q.target == nil then return end\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\tif e == nil or e.GetWorldPos == nil then return end\n";
    s += "\tlocal tp = e:GetWorldPos()\n";
    s += "\tlocal gap = math.sqrt((tp.x - pp.x) ^ 2 + (tp.y - pp.y) ^ 2)\n";
    s += "\tif gap <= " + g + ".duelLeashMetres then return end\n";
    s += "\tlocal spot = " + g + ".DuelSpotOf(id, q) or tp\n";
    s += "\tlocal dx, dy = spot.x - pp.x, spot.y - pp.y\n";
    s += "\tlocal n = math.max(math.sqrt(dx * dx + dy * dy), 0.01)\n";
    s += "\tlocal b = " + g + ".duelLeashBackMetres\n";
    s += "\tlocal x, y = pp.x + dx / n * b, pp.y + dy / n * b\n";
    s += "\tlocal z = " + g + ".Ground(x, y, pp.z)\n";
    s += "\tlocal ok = pcall(function() e:SetWorldPos({ x = x, y = y, z = z }) end)\n";
    s += "\tpcall(function() e:SetDirectionVector({ x = -dx / n, y = -dy / n, z = 0 }) end)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s %.0fm from Henry (read at %.1f %.1f %.1f); put down %.0fm from him at %.1f %.1f %.1f%s\",\n";
    s += "\t\tid, q.target, gap, tp.x, tp.y, tp.z, b, x, y, z, ok and \"\" or \", SetWorldPos raised\"))\n";
    s += "end\n";
    s += "\n";
    // The taunt's end (emit_taunt_dialogue's ExitScript): the men made and loosed.
    s += "function " + g + ".DuelTaunted(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. tostring(q.target) .. \" has had his say\")\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tif me == nil then return end\n";
    s += "\tpcall(" + g + ".DuelLoose, id, q, me, \"taunt\")\n";
    s += "end\n";
    s += "\n";
    // A made man's point: behind Henry on the line from the man through him, a pace to the
    // side, where nothing stands between Henry and it; else nearer on the same line, else
    // at Henry's flank on that side, else as written (bugs.txt 24 Nov 2026: the second man
    // "never appeared"). Back: x, y, the floor, and which was taken, for the log.
    s += "function " + g + ".DuelBehind(id, to, bx, by, side, k)\n";
    s += "\tlocal sx, sy = -by, bx\n";
    s += "\tlocal b = " + g + ".duelBehindMetres\n";
    s += "\tlocal tries = {\n";
    s += "\t\t{ \"behind Henry\", to.x + bx * b + sx * side, to.y + by * b + sy * side },\n";
    s += "\t\t{ \"close behind Henry\", to.x + bx * b * 0.5 + sx * side * 0.5, to.y + by * b * 0.5 + sy * side * 0.5 },\n";
    s += "\t\t{ \"at Henry's flank\", to.x + sx * side * b, to.y + sy * side * b } }\n";
    s += "\tfor i, t in ipairs(tries) do\n";
    s += "\t\tlocal z = " + g + ".Ground(t[2], t[3], to.z)\n";
    s += "\t\tif " + g + ".Clear(to, { x = t[2], y = t[3], z = z }) then\n";
    s += "\t\t\treturn t[2], t[3], z, t[1] .. (i > 1 and \" (the point behind him is walled off)\" or \"\")\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal t = tries[1]\n";
    s += "\treturn t[2], t[3], " + g + ".Ground(t[2], t[3], to.z), \"behind Henry (no clear point found)\"\n";
    s += "end\n";
    // The two made behind Henry, on along the line from the man through him, a pace to
    // either side of it, facing his back, armed with the sword sheathed. Made as Henry
    // lands, in the dark (bugs.txt 25 Nov 2026: "bandits aren't visible when cutscene
    // camera switches to Henry; they should be behind him" -- until then they were made at
    // the say's end), and held on their points by the pin until loosed. Once only.
    s += g + ".duelMade = {}\n";
    s += "function " + g + ".DuelMake(id, q, me, to)\n";
    s += "\tif " + g + ".duelMade[id] then return end\n";
    s += "\t" + g + ".duelMade[id] = true\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tto = to or me:GetWorldPos()\n";
    s += "\tlocal from = nil\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal e = System.GetEntityByName(q.target)\n";
    s += "\t\tif e ~= nil then from = e:GetWorldPos() end\n";
    s += "\tend)\n";
    s += "\tif from == nil then\n";
    s += "\t\tlocal d = me:GetDirectionVector()\n";
    s += "\t\tfrom = { x = to.x + d.x, y = to.y + d.y, z = to.z }\n";
    s += "\tend\n";
    s += "\tlocal dx, dy = to.x - from.x, to.y - from.y\n";
    s += "\tlocal n = math.max(math.sqrt(dx * dx + dy * dy), 0.01)\n";
    s += "\tlocal bx, by = dx / n, dy / n\n";
    s += "\tlocal sx, sy = -by, bx\n";
    s += "\tlocal names, ids, madeAt = {}, {}, {}\n";
    s += "\tfor k, guid in ipairs(q.spawn or {}) do\n";
    s += "\t\tlocal side = (k % 2 == 1) and 1 or -1\n";
    s += "\t\tlocal x, y, z, how = " + g + ".DuelBehind(id, to, bx, by, side, k)\n";
    s += "\t\tlocal name = \"mn_duel_\" .. id .. \"_\" .. k\n";
    s += "\t\tlocal made = nil\n";
    s += "\t\tlocal okSpawn, err = pcall(function()\n";
    s += "\t\t\tmade = System.SpawnEntity({ class = \"NPC\", name = name, position = { x = x, y = y, z = z },\n";
    s += "\t\t\t\torientation = { x = -bx, y = -by, z = 0 }, properties = { guidSharedSoulId = guid } })\n";
    s += "\t\t\tif made == nil then made = System.GetEntityByName(name) end\n";
    s += "\t\tend)\n";
    s += "\t\tif made == nil then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. name .. \" (\" .. guid .. \") could not be made\" .. (okSpawn and \"\" or (\": \" .. tostring(err))))\n";
    s += "\t\telse\n";
    // The entity's own id and the name it answers to after the soul bound (the bind may
    // rename it; the id is what DuelDown looks it up by), both kept.
    s += "\t\t\tlocal bound = name\n";
    s += "\t\t\tpcall(function() bound = made:GetName() or name end)\n";
    s += "\t\t\tnames[#names + 1] = bound\n";
    s += "\t\t\tids[#names] = made.id\n";
    s += "\t\t\tmadeAt[#names] = { x = x, y = y, z = z }\n";
    // Facing Henry's back, armed; the sword is drawn at the loosing.
    s += "\t\t\tpcall(function() made:SetDirectionVector({ x = -bx, y = -by, z = 0 }) end)\n";
    s += "\t\t\tpcall(function() made.actor:EquipWeaponPreset(" + g + ".duelSword) end)\n";
    s += "\t\t\tpcall(function() made.human:HolsterWeapon() end)\n";
    s += "\t\t\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s made at %.1f %.1f %.1f %s (id %s%s)\", id, name, x, y, z, how,\n";
    s += "\t\t\t\ttostring(made.id), bound ~= name and (\", named \" .. tostring(bound)) or \"\"))\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tf.spawned = names\n";
    s += "\t" + g + ".duelIds[id] = ids\n";
    s += "\t" + g + ".duelMadeAt[id] = madeAt\n";
    s += "\t" + g + ".duelReplaced[id] = {}\n";
    s += "\t" + g + ".state.quests[id] = f\n";
    s += "end\n";
    // The brawl loosed: the men made where they are not yet (a duel without a say, or a
    // making that failed at the landing), their swords out, and the sprung token where the
    // graph waits on one. Once only.
    s += "function " + g + ".DuelLoose(id, q, me, why)\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif f.loosed then return end\n";
    s += "\tif f.done or f.cowed then return end\n";
    // A scene staged from the console is held short of the fight unless asked for (Stage;
    // wl1 25 Nov 2026: the staged duel's men and the man killed Henry while the frame was
    // being read): the men are taken away here, the sprung token is not given, so the
    // graph's brawl does not start, and the scene is cleared to be set again.
    s += "\tif " + g + ".stageHold[id] then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE stage \" .. id .. \": the say is over and the scene is held short of the fight (\" .. tostring(why) .. \"); the men taken away. /stage \" .. id .. \" fight to let it go\")\n";
    s += "\t\t" + g + ".StageReset(id, q)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".DuelMake(id, q, me)\n";
    s += "\tf = " + g + ".state.quests[id] or f\n";
    s += "\tlocal names = f.spawned or {}\n";
    s += "\tfor k, name in ipairs(names) do\n";
    s += "\t\tlocal down, e = " + g + ".DuelDown(name, (" + g + ".duelIds[id] or {})[k])\n";
    s += "\t\tif e ~= nil then pcall(function() e.human:DrawWeapon() end) end\n";
    s += "\tend\n";
    s += "\tf.loosed = true\n";
    s += "\t" + g + ".state.quests[id] = f\n";
    s += "\t" + g + ".duelLoosedAt[id] = " + g + ".Now()\n";
    s += "\t" + g + ".duelStood[id] = {}\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: loosed on the \" .. tostring(why) .. \" with \" .. #names .. \" made\")\n";
    s += "\tif q.sprungToken ~= nil then " + g + ".Token(q, q.sprungToken) end\n";
    // The blows begin: whatever is left of the cut is lifted (a duel without a say, or one
    // whose say never came).
    s += "\t" + g + ".Black(false, \"the men are loosed\")\n";
    s += "end\n";
    s += "\n";
    // Whether a soul made for the duel is still standing: dead or unconscious is down, and
    // gone from the world (not found) is down too. Looked up by entity id first (the soul's
    // binding may have renamed it), then by name; back: down, the entity, dead, and how it
    // was found ("id", "name", "none") for the watch's log.
    s += "function " + g + ".DuelDown(name, entId)\n";
    s += "\tlocal e, how = nil, \"none\"\n";
    s += "\tif entId ~= nil then pcall(function() e = System.GetEntity(entId) end) end\n";
    s += "\tif e ~= nil then how = \"id\" end\n";
    s += "\tif e == nil then\n";
    s += "\t\tpcall(function() e = System.GetEntityByName(name) end)\n";
    s += "\t\tif e ~= nil then how = \"name\" end\n";
    s += "\tend\n";
    s += "\tif e == nil then return true, nil, false, how end\n";
    s += "\tlocal dead, down = false, false\n";
    s += "\tpcall(function() dead = e.actor:IsDead() == true end)\n";
    s += "\tif not dead then pcall(function() down = e.actor:IsUnconscious() == true end) end\n";
    s += "\treturn dead or down, e, dead, how\n";
    s += "end\n";
    s += "\n";
    // The duel's watch: the man dead -> the `killed` ending (the graph's own death trigger
    // completes the quest; the store learns it here); his made friends all down and him
    // alive -> the cowed token (the brawl stops, the objective's line, and he begs through
    // the app). Where none could be made he fought alone, and it is his own knock-out that
    // cows him -- not an empty list, which would cow him as he drew (the first duel).
    // Before the men are loosed there is nothing to count: a taunt that never plays is
    // waited out (duelTauntSeconds) and the men loosed by the watch. A man never yet seen
    // standing is not counted down inside duelStandSeconds of the loosing (the 22 Nov run
    // cowed the man eight seconds in with both his friends up and one of them on Henry), and
    // each man's state is logged through that grace so the next run can be read.
    // The friends left breathing are finished where they lie then (DuelFinish; bugs.txt
    // 25 Nov 2026: the bodies stay), so nobody wakes into a second fight. Past done: a
    // spared man kept out of the world (DuelGone) after each load.
    s += "function " + g + ".WatchDuel(id, q, pp)\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif f.done then\n";
    s += "\t\tif f.gone then " + g + ".DuelGone(id, q) end\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif not f.ambushed then return end\n";
    s += "\tif " + g + ".TargetDead(q) then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. q.target .. \" killed\")\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"killed\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // Loosed and not done -- the fight, and the begging after it -- he is kept in reach.
    s += "\tif f.loosed and not " + g + ".InDialog() then " + g + ".DuelLeash(id, q, pp) end\n";
    s += "\tif f.cowed then return end\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tif not f.loosed then\n";
    s += "\t\tif q.sprungToken == nil then return end\n";
    s += "\t\tlocal landed = " + g + ".duelLandedAt[id]\n";
    s += "\t\tif landed == nil then " + g + ".duelLandedAt[id] = now return end\n";
    // While the say plays the watch does not count it down -- but it still holds him (the
    // stand-ins are what is drawn; the man himself is kept on his spot for the fight that
    // follows) and says each tick where he reads, so the next log can be followed.
    s += "\t\tlocal off, moved = " + g + ".DuelHold(id, q)\n";
    s += "\t\tif " + g + ".InDialog() then\n";
    // His say open is the cut's end: the screen lit (Black; the carry blacked it).
    s += "\t\t\t" + g + ".Black(false, \"his say is up\")\n";
    s += "\t\t\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: say playing %.0fs, %s %s\", id, now - landed, q.target,\n";
    s += "\t\t\t\toff == nil and \"not loaded\" or moved and string.format(\"read %.1fm from his spot and put back\", off) or string.format(\"reads %.1fm from his spot\", off)))\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tif now - landed < " + g + ".duelTauntSeconds then return end\n";
    s += "\t\tlocal me = " + g + ".Player()\n";
    s += "\t\tif me == nil then return end\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. q.target .. \"'s say never came; the men are loosed anyway\" ..\n";
    s += "\t\t\t(off ~= nil and string.format(\" (he reads %.1fm from his spot)\", off) or \" (he is not loaded)\"))\n";
    s += "\t\tpcall(" + g + ".DuelLoose, id, q, me, \"watch\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal loosed = " + g + ".duelLoosedAt[id]\n";
    s += "\tif loosed == nil then loosed = now " + g + ".duelLoosedAt[id] = now end\n";
    s += "\tlocal grace = now - loosed < " + g + ".duelStandSeconds\n";
    s += "\tlocal stood = " + g + ".duelStood[id] or {}\n";
    s += "\t" + g + ".duelStood[id] = stood\n";
    s += "\tlocal standing = 0\n";
    s += "\tfor k, name in ipairs(f.spawned or {}) do\n";
    s += "\t\tlocal down, e, dead, how = " + g + ".DuelDown(name, (" + g + ".duelIds[id] or {})[k])\n";
    s += "\t\tif not down then stood[k] = true end\n";
    s += "\t\tlocal mp = nil\n";
    s += "\t\tif e ~= nil then pcall(function() mp = e:GetWorldPos() end) end\n";
    s += "\t\tlocal gap = mp ~= nil and math.sqrt((mp.x - pp.x) ^ 2 + (mp.y - pp.y) ^ 2) or nil\n";
    s += "\t\tif grace then\n";
    s += "\t\t\tlocal health = nil\n";
    s += "\t\t\tif e ~= nil then pcall(function() health = e.actor:GetHealth() end) end\n";
    s += "\t\t\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s found by %s, %s%s%s\", id, name, how,\n";
    s += "\t\t\t\tdead and \"dead\" or down and \"down\" or \"standing\", health ~= nil and (\", health \" .. tostring(health)) or \"\",\n";
    s += "\t\t\t\tmp ~= nil and string.format(\", at %.1f %.1f %.1f, %.1fm from Henry\", mp.x, mp.y, mp.z, gap) or \"\"))\n";
    s += "\t\tend\n";
    // A man standing where he was made, far from Henry, this long after the loosing, is
    // stuck (bugs.txt 24 Nov 2026): put down again on a clear point behind Henry, once.
    s += "\t\tlocal was = (" + g + ".duelMadeAt[id] or {})[k]\n";
    s += "\t\tlocal replaced = " + g + ".duelReplaced[id] or {}\n";
    s += "\t\t" + g + ".duelReplaced[id] = replaced\n";
    s += "\t\tif not down and e ~= nil and mp ~= nil and was ~= nil and not replaced[k] and now - loosed >= " + g + ".duelStuckSeconds\n";
    s += "\t\t\t\tand gap > " + g + ".duelStuckMetres and math.sqrt((mp.x - was.x) ^ 2 + (mp.y - was.y) ^ 2) < 2 then\n";
    s += "\t\t\treplaced[k] = true\n";
    s += "\t\t\tlocal me = " + g + ".Player()\n";
    s += "\t\t\tlocal d = me ~= nil and me:GetDirectionVector() or { x = 0, y = 1 }\n";
    s += "\t\t\tlocal dn = math.max(math.sqrt(d.x * d.x + d.y * d.y), 0.01)\n";
    s += "\t\t\tlocal x, y, z, how2 = " + g + ".DuelBehind(id, pp, -d.x / dn, -d.y / dn, (k % 2 == 1) and 1 or -1, k)\n";
    s += "\t\t\tlocal ok = pcall(function() e:SetWorldPos({ x = x, y = y, z = z }) end)\n";
    s += "\t\t\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s has not stirred from where he was made, %.1fm from Henry; put down again %s at %.1f %.1f %.1f%s\",\n";
    s += "\t\t\t\tid, name, gap, how2, x, y, z, ok and \"\" or \", SetWorldPos raised\"))\n";
    s += "\t\tend\n";
    // Down for the count only once seen standing, or once the grace is out.
    s += "\t\tif not down or (grace and not stood[k]) then standing = standing + 1 end\n";
    s += "\tend\n";
    s += "\tif standing > 0 then return end\n";
    s += "\tif f.spawned == nil or #f.spawned == 0 then\n";
    s += "\t\tif not " + g + ".DuelDown(q.target) then return end\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. q.target .. \" fought alone and is down; he is cowed\")\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. q.target .. \"'s friends are down; he is cowed\")\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"cowed\")\n";
    // With his begging written as the graph's forced dialogue (q.beg): him set down before
    // Henry for it in the token's tick, the two turned to each other (DuelKneel).
    s += "\tif q.beg then pcall(" + g + ".DuelKneel, id, q, pp) end\n";
    s += "\tif q.cowedToken ~= nil then " + g + ".Token(q, q.cowedToken) end\n";
    s += "\t" + g + ".DuelFinish(id, q)\n";
    s += "end\n";
    s += "\n";
    // The man set down before Henry for his begging (emit_beg_dialogue; bugs.txt 24 Nov
    // 2026): duelKneelMetres from Henry on the line to where he stands (or before Henry's
    // eyes, when he is on top of him), turned to Henry and Henry's view to him, as
    // FollowFace stands the street's two; then the turning alone every duelKneelFaceTickMs
    // for duelKneelFaceMs, or until a dialogue is on the screen, with him put back on the
    // point should his feet have taken him off it -- the graph enqueues the dialogue
    // kDuelBegDelaySeconds after the token, and weighs the two's distance then.
    s += "function " + g + ".DuelKneel(id, q, pp)\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\tif me == nil or e == nil or e.GetWorldPos == nil then return end\n";
    s += "\tlocal tp = e:GetWorldPos()\n";
    s += "\tlocal dx, dy = tp.x - pp.x, tp.y - pp.y\n";
    s += "\tlocal d = math.sqrt(dx * dx + dy * dy)\n";
    s += "\tif d < 0.1 then\n";
    s += "\t\tlocal v = me:GetDirectionVector()\n";
    s += "\t\tdx, dy = v.x, v.y\n";
    s += "\t\td = math.max(math.sqrt(dx * dx + dy * dy), 0.01)\n";
    s += "\tend\n";
    s += "\tlocal b = " + g + ".duelKneelMetres\n";
    s += "\tlocal at = { x = pp.x + dx / d * b, y = pp.y + dy / d * b }\n";
    s += "\tat.z = " + g + ".Ground(at.x, at.y, pp.z)\n";
    s += "\tlocal ok = pcall(function() e:SetWorldPos(at) end)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s set down before Henry at %.1fm, from %.1fm, for his begging%s\", id, q.target, b, d, ok and \"\" or \", SetWorldPos raised\"))\n";
    s += "\tpcall(" + g + ".DuelCow, id, q, e)\n";
    s += "\tlocal began = " + g + ".Now()\n";
    s += "\tlocal function turn()\n";
    s += "\t\tif " + g + ".InDialog() then return end\n";
    s += "\t\tlocal p = me:GetWorldPos()\n";
    s += "\t\tlocal w = e:GetWorldPos()\n";
    s += "\t\tif math.sqrt((w.x - at.x) ^ 2 + (w.y - at.y) ^ 2) > 0.5 then pcall(function() e:SetWorldPos(at) end) end\n";
    s += "\t\tlocal ex, ey = p.x - at.x, p.y - at.y\n";
    s += "\t\tpcall(function() e:SetDirectionVector({ x = ex / b, y = ey / b, z = 0 }) end)\n";
    s += "\t\t" + g + ".FaceFrom(me, p, at)\n";
    s += "\t\tif " + g + ".Now() - began < " + g + ".duelKneelFaceMs / 1000 then\n";
    s += "\t\t\tpcall(function() Script.SetTimer(" + g + ".duelKneelFaceTickMs, turn) end)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tturn()\n";
    s += "end\n";
    s += "\n";
    // The beaten man's pose (emit.hpp kDuelCowedInClip; bugs.txt 25 Nov 2026): the
    // bandit's surrender clips on layer 13, the in clip handed to the loop duelCowedBlend
    // seconds before its end, or the loop alone where the set has no in clip; nothing
    // where it has neither (a log says so). Stopped by DuelChoice.
    s += g + ".duelCowed = {}\n";
    s += "function " + g + ".DuelCow(id, q, e)\n";
    s += "\tif e == nil or e.StartAnimation == nil then return end\n";
    s += "\tlocal layer, blend = " + g + ".duelCowedLayer, " + g + ".duelCowedBlend\n";
    s += "\tlocal inLen, loopLen = 0, 0\n";
    s += "\tpcall(function() inLen = e:GetAnimationLength(0, " + g + ".duelCowedInClip) or 0 end)\n";
    s += "\tpcall(function() loopLen = e:GetAnimationLength(0, " + g + ".duelCowedLoopClip) or 0 end)\n";
    s += "\tif loopLen <= 0 and inLen <= 0 then\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s's set has neither %s nor %s; he is not posed\", id, q.target, " + g + ".duelCowedInClip, " + g + ".duelCowedLoopClip))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal function loop()\n";
    s += "\t\tif loopLen <= 0 then return end\n";
    s += "\t\tlocal ok = pcall(function() e:StartAnimation(0, " + g + ".duelCowedLoopClip, layer, blend, 1.0, true) end)\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s holds %s on layer %d%s\", id, q.target, " + g + ".duelCowedLoopClip, layer, ok and \"\" or \", StartAnimation raised\"))\n";
    s += "\tend\n";
    s += "\t" + g + ".duelCowed[id] = e\n";
    s += "\tif inLen <= 0 then loop() return end\n";
    s += "\tlocal ok = pcall(function() e:StartAnimation(0, " + g + ".duelCowedInClip, layer, 0.3, 1.0, false) end)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s cowed: %s (%.1fs) on layer %d, then the loop%s\", id, q.target, " + g + ".duelCowedInClip, inLen, layer, ok and \"\" or \", StartAnimation raised\"))\n";
    s += "\tlocal wait = math.max(inLen - blend, 0.05)\n";
    s += "\tpcall(function() Script.SetTimer(math.floor(wait * 1000), loop) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".DuelUncow(id, q, why)\n";
    s += "\tlocal e = " + g + ".duelCowed[id]\n";
    s += "\tif e == nil then return end\n";
    s += "\t" + g + ".duelCowed[id] = nil\n";
    s += "\tlocal ok = pcall(function() e:StopAnimation(0, " + g + ".duelCowedLayer) end)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s's surrender pose stopped (%s)%s\", id, tostring(q.target), why, ok and \"\" or \", StopAnimation raised\"))\n";
    s += "end\n";
    s += "\n";
    // Henry's row off the begging's menu (emit_beg_dialogue's ExitScripts): spare is the
    // plain complete, fired by the row's own port (QuestCommand's `fired`), which pays his
    // purse over and puts him out of the world (DuelSpared); kill is the blow (DuelKill),
    // whose death the graph's own trigger reads as the `dead` ending and the watch as
    // `killed`.
    s += "function " + g + ".DuelChoice(id, choice)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: Henry's word to \" .. tostring(q.target) .. \" on his knees is \" .. tostring(choice))\n";
    s += "\tif choice == \"spare\" then\n";
    s += "\t\t" + g + ".DuelUncow(id, q, \"spared\")\n";
    s += "\t\t" + g + ".QuestCommand(id, \"complete\", true)\n";
    s += "\telseif choice == \"kill\" then\n";
    s += "\t\t" + g + ".DuelUncow(id, q, \"the blow\")\n";
    s += "\t\t" + g + ".DuelKill(id, q)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The blow: health damage past any man's through the soul's DealDamage (stamina, health,
    // attacker, suppress the hit reaction; the shipped utokNaMalesov_burning.xml's call,
    // behaviors.md), the attacker 0 as there, so the watch has no crime of Henry's to read
    // in it; the body lies where he knelt with the note on it.
    s += "function " + g + ".DuelKill(id, q)\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\tif e == nil then " + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. tostring(q.target) .. \" not loaded for the blow\") return end\n";
    s += "\tlocal ok, err = pcall(function() e.soul:DealDamage(0, " + g + ".duelKillHealth, 0, false) end)\n";
    s += "\tlocal dead = false\n";
    s += "\tpcall(function() dead = e.actor:IsDead() == true end)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: the blow dealt to %s%s; he reads %s\", id, tostring(q.target), ok and \"\" or (\", DealDamage raised \" .. tostring(err)), dead and \"dead\" or \"alive\"))\n";
    s += "end\n";
    s += "\n";
    // The made ones left where they fell (bugs.txt 25 Nov 2026: "the bandit bodies should
    // remain after the duel; at the moment they're gone" -- until then the unconscious were
    // removed at the cowed token and the dead once Henry was off or the duel done). A duel
    // is to the death: a man down but breathing at the cowed token is finished where he lies,
    // by the blow DuelKill deals (health past any man's, no attacker, so no crime of
    // Henry's and nobody wakes into a second fight), and nothing is removed; the bodies
    // stay for the game's own corpse-keeping, with their swords and purses on them. The
    // store's list is kept as it is, for the watch's reading after a load.
    s += "function " + g + ".DuelFinish(id, q)\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif f.spawned == nil or #f.spawned == 0 then return end\n";
    s += "\tlocal ids = " + g + ".duelIds[id] or {}\n";
    s += "\tfor k, name in ipairs(f.spawned) do\n";
    s += "\t\tlocal down, e, dead = " + g + ".DuelDown(name, ids[k])\n";
    s += "\t\tif e ~= nil and down and not dead then\n";
    s += "\t\t\tlocal ok, err = pcall(function() e.soul:DealDamage(0, " + g + ".duelKillHealth, 0, false) end)\n";
    s += "\t\t\tlocal gone = false\n";
    s += "\t\t\tpcall(function() gone = e.actor:IsDead() == true end)\n";
    s += "\t\t\t" + g + ".Log(string.format(\"BRIDGE quest %s duel: %s finished where he lies%s; he reads %s\", id, name, ok and \"\" or (\", DealDamage raised \" .. tostring(err)), gone and \"dead\" or \"alive\"))\n";
    s += "\t\telseif e ~= nil and dead then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. name .. \" lies where he fell\")\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Spared (the app's `complete` on a duel): all his money to Henry -- what his purse holds
    // (inventory:GetMoney, groschen), or the quest's pay where the purse is lighter than
    // that, since the promise was all of it -- and he is gone from the game: hidden where he
    // stands and put under the map, and kept so after every load (WatchDuel, the store's
    // gone). The entity is not removed: he is the quest's giver and the Level's own, and a
    // level entity removed may come back with the save.
    s += "function " + g + ".DuelSpared(id, q)\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\tlocal have = 0\n";
    s += "\tif e ~= nil then pcall(function() have = e.inventory:GetMoney() or 0 end) end\n";
    s += "\tlocal sum = math.max(math.floor(have), q.pay or 0, q.reward or 0)\n";
    s += "\tif e ~= nil and have > 0 then\n";
    s += "\t\tpcall(function() e.inventory:DeleteItemOfClass(ItemUtils.itemIDs.money, math.floor(have * 10)) end)\n";
    s += "\tend\n";
    s += "\t" + g + ".PayMoney(sum, \"duel spared, his purse (\" .. tostring(have) .. \") handed over:\")\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"gone\")\n";
    s += "\t" + g + ".DuelGone(id, q)\n";
    s += "end\n";
    s += "\n";
    s += g + ".duelGoneDone = {}\n";
    s += "function " + g + ".DuelGone(id, q)\n";
    s += "\tif " + g + ".duelGoneDone[id] then return end\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\tif e == nil then return end\n";
    s += "\tlocal okHide = pcall(function() e:Hide(1) end)\n";
    s += "\tlocal okMove = false\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal p = e:GetWorldPos()\n";
    s += "\t\tif p ~= nil and p.z > -500 then e:SetWorldPos({ x = p.x, y = p.y, z = -1000 }) end\n";
    s += "\t\tokMove = true\n";
    s += "\tend)\n";
    s += "\t" + g + ".duelGoneDone[id] = true\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" duel: \" .. q.target .. \" gone from the game (hidden=\" .. tostring(okHide) .. \", under=\" .. tostring(okMove) .. \")\")\n";
    s += "end\n";
    s += "\n";
    // Long enough to read, and later long enough to hear: once the words are being
    // spoken aloud this is however long that takes. The engine wants whole seconds --
    // the reference says so of the fourth argument, and a fraction is not worth
    // finding out about -- so it is floored rather than rounded.
    s += "function " + g + ".Reading(words)\n";
    s += "\tlocal seconds = math.floor(2 + #words / 12)\n";
    s += "\tif seconds < 2 then seconds = 2 end\n";
    s += "\tif seconds > 12 then seconds = 12 end\n";
    s += "\treturn seconds\n";
    s += "end\n";
    s += "\n";
    // The font, re-read once per run of the game.
    //
    // Not selected -- DrawText has no font parameter, which a probe of seven call shapes
    // settled -- but replaced. LoadFont(name) reads fonts/<name>.xml, which the engine
    // told us itself when a name with a folder in it came back as "Can't open file
    // 'fonts/Fonts/subtitles.xml'". The mod ships its own fonts/default.xml, so asking for
    // "default" again is what makes the engine read ours over the one it loaded at
    // startup, and the only way the face these words are drawn in can be chosen at all.
    s += "function " + g + ".Font()\n";
    s += "\tif " + g + ".fontTried then return end\n";
    s += "\t" + g + ".fontTried = true\n";
    s += "\tif System.LoadFont == nil then\n";
    s += "\t\t" + g + ".Log(\"System.LoadFont is not bound, drawing in whatever is loaded\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal ok, err = pcall(function() System.LoadFont(" + g + ".drawFont) end)\n";
    s += "\tif ok then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE font \" .. " + g + ".drawFont)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"LoadFont refused \" .. " + g + ".drawFont .. \" -- \" ..\n";
    s += "\t\t\ttostring(err) .. \", drawing in the default font\")\n";
    s += "\t\t" + g + ".drawFont = \"default\"\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CVar(name)\n";
    s += "\tlocal ok, got = pcall(function() return System.GetCVar(name) end)\n";
    s += "\tif ok then return tonumber(got) end\n";
    s += "\treturn nil\n";
    s += "end\n";
    s += "\n";
    // The size of the screen DrawText draws on, which is not the one GetViewport
    // reports.
    //
    // GetViewport gives the render resolution. Measured on a 3840x1600 screen it came
    // back 2560x1067, because the game renders smaller and upscales -- the log calls
    // them "Render resolution" and "Post/Overlay resolution" and they differ by half
    // again. Text goes in the overlay, so fractions of the viewport landed every line a
    // third of the way up and left of where it was asked to be: the middle of the screen
    // instead of the bottom of it.
    //
    // r_Width and r_Height are the display size, and are taken over the viewport
    // whenever they are at least as large. Neither is trusted blindly, which is what
    // the sanity check and the log line are for.
}

}  // namespace detail
}  // namespace kcd2
