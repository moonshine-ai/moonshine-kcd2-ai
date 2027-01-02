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

void append_lua_quests(std::string& s, const std::string& g, const std::string& modid) {
    (void)modid;
    s += "function " + g + ".TakeBack(quest)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal want = quest.count or 1\n";
    s += "\tlocal min = quest.minHealth or 0\n";
    s += "\tlocal have = " + g + ".CountFresh(p, quest.item, min)\n";
    s += "\tif have >= 0 and have < want then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest complete wanted \" .. want .. \" but the player has \" .. have)\n";
    s += "\t\twant = have\n";
    s += "\tend\n";
    s += "\tif want < 1 then return end\n";
    s += "\tlocal moved = 0\n";
    s += "\tif min > 0 then\n";
    s += "\t\tmoved = " + g + ".TakeFresh(p, " + g + ".npc, quest.item, min, want)\n";
    s += "\t\tif moved > 0 then " + g + ".Log(\"BRIDGE quest complete moved \" .. moved .. \" fresh (at least \" .. min .. \") to the giver\") end\n";
    s += "\t\tif moved >= want then return end\n";
    s += "\t\twant = want - moved\n";
    s += "\t\tmoved = 0\n";
    s += "\tend\n";
    s += "\tmoved = moved + " + g + ".MoveN(p, " + g + ".npc, quest.item, want)\n";
    s += "\tif moved < want then\n";
    s += "\t\tlocal left = want - moved\n";
    s += "\t\tlocal ok, got = pcall(function()\n";
    s += "\t\t\treturn p.inventory:DeleteItemOfClass(quest.item, left)\n";
    s += "\t\tend)\n";
    s += "\t\tif ok then\n";
    s += "\t\t\tpcall(function() Game.ShowItemsTransfer(quest.item, -left) end)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest complete took \" .. left .. \" back by deleting\")\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest complete could not take the item: \" .. tostring(got))\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif moved > 0 then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest complete moved \" .. moved .. \" to the giver\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The giver's groschen, for a sum too small for any money_change row. Money is an
    // item class counted in tenths of a groschen (DialogUtils.ShopMoneyTransaction's
    // deciGroschen = wholeGroschen * 10, which is why the pay branch multiplies too), made
    // with inventory:CreateItem(class, health, amount) as player.lua makes it: of the
    // eight calls scripts/autopilot/money_probe.lua tried, that one and a shop
    // transaction were the two that moved the count, and ItemManager.CreateItem raised.
    // Announced with the same "+N Groschen" notice the graph's MoneyReward shows.
    // A reward that is a thing (rewardClass, from npc_quest_lines reward_class) is made in
    // his pocket here too -- one, even if he has one already, since it is his pay and not
    // a quest's token.
    s += "function " + g + ".PayReward(quest)\n";
    s += "\tif quest.rewardClass ~= nil and quest.rewardClass ~= \"\" then\n";
    s += "\t\tlocal rcnt = math.max(1, quest.rewardCount or 1)\n";
    s += "\t\tfor cls in string.gmatch(quest.rewardClass, \"[%x%-]+\") do\n";
    s += "\t\t\tif #cls >= 8 then " + g + ".GiveClass(cls, rcnt, \"reward\", true) end\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif quest.reward == nil or quest.reward <= 0 then return end\n";
    s += "\t" + g + ".PayMoney(quest.reward, \"complete paid\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".AlertGuardTheft(id, quest)\n";
    s += "\tpcall(function()\n";
    s += "\t\tif Game ~= nil and Game.SendInfoText ~= nil then\n";
    s += "\t\t\tGame.SendInfoText(\"@ui_mn_kept_guard_alert\", true, nil, 4.5)\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal pp = p ~= nil and p.GetWorldPos ~= nil and p:GetWorldPos() or nil\n";
    s += "\tlocal giver = nil\n";
    s += "\tpcall(function() giver = System.GetEntityByName(quest.giver) end)\n";
    s += "\tlocal bestG, bestD = nil, 1e9\n";
    s += "\tif pp ~= nil and System.GetEntitiesInSphere ~= nil then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal ents = System.GetEntitiesInSphere(pp, 85.0) or {}\n";
    s += "\t\t\tfor _, e in ipairs(ents) do\n";
    s += "\t\t\t\tlocal nm = " + g + ".SoulName(e) or \"\"\n";
    s += "\t\t\t\tif (" + g + ".guardSouls ~= nil and " + g + ".guardSouls[nm] ~= nil) or string.find(string.lower(nm), \"guard\", 1, true) ~= nil then\n";
    s += "\t\t\t\t\tif e.actor == nil or not e.actor:IsDead() then\n";
    s += "\t\t\t\t\t\tlocal ep = e.GetWorldPos ~= nil and e:GetWorldPos() or nil\n";
    s += "\t\t\t\t\t\tif ep ~= nil then\n";
    s += "\t\t\t\t\t\t\tlocal d = math.sqrt((ep.x - pp.x)^2 + (ep.y - pp.y)^2)\n";
    s += "\t\t\t\t\t\t\tif d < bestD then bestD = d; bestG = e end\n";
    s += "\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tif giver ~= nil and bestG ~= nil and bestG.GetWorldPos ~= nil and " + g + ".NpcRunTo ~= nil then\n";
    s += "\t\tpcall(function() " + g + ".NpcRunTo(giver, bestG:GetWorldPos()) end)\n";
    s += "\tend\n";
    s += "\tif bestG ~= nil and p ~= nil and XGenAIModule ~= nil and XGenAIModule.SendMessageToEntityData ~= nil then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal msg = XGenAIModule.MakeTableFromType ~= nil and XGenAIModule.MakeTableFromType(\"crime:attackInitiatedByConcept\") or {}\n";
    s += "\t\t\tmsg.target = p.this and p.this.id or nil\n";
    s += "\t\t\tXGenAIModule.SendMessageToEntityData(bestG.this.id, \"crime:attackInitiatedByConcept\", msg)\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. tostring(id) .. \" kept theft alert: guard=\" .. tostring(bestG and " + g + ".SoulName(bestG) or \"none\"))\n";
    s += "end\n";
    s += "\n";
    // The same purse, for any sum the mod puts in it: the reward, a buy's fee at accept,
    // the lie's extra.
    s += "function " + g + ".PayMoney(groschen, why)\n";
    s += "\tif groschen == nil or groschen <= 0 then return end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal money = ItemUtils.itemIDs.money\n";
    s += "\tlocal before = 0\n";
    s += "\tpcall(function() before = p.inventory:GetCountOfClass(money) end)\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tp.inventory:CreateItem(money, 100, groschen * 10)\n";
    s += "\t\tGame.ShowItemsTransfer(money, groschen * 10)\n";
    s += "\tend)\n";
    s += "\tif ok then\n";
    s += "\t\tlocal after = before\n";
    s += "\t\tpcall(function() after = p.inventory:GetCountOfClass(money) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. why .. \" \" .. groschen .. \" groschen, purse \"\n";
    s += "\t\t\t.. tostring(before / 10) .. \" -> \" .. tostring(after / 10))\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. why .. \" could not pay: \" .. tostring(err))\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".TakeMoney(groschen, why)\n";
    s += "\tif groschen == nil or groschen <= 0 then return true end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal money = ItemUtils.itemIDs.money\n";
    s += "\tlocal before = 0\n";
    s += "\tpcall(function() before = p.inventory:GetCountOfClass(money) end)\n";
    s += "\tlocal need = groschen * 10\n";
    s += "\tif before < need then return false end\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tp.inventory:DeleteItemOfClass(money, need)\n";
    s += "\t\tGame.ShowItemsTransfer(money, -need)\n";
    s += "\tend)\n";
    s += "\tif ok then\n";
    s += "\t\tlocal after = before\n";
    s += "\t\tpcall(function() after = p.inventory:GetCountOfClass(money) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(why) .. \" took \" .. groschen .. \" groschen, purse \"\n";
    s += "\t\t\t.. tostring(before / 10) .. \" -> \" .. tostring(after / 10))\n";
    s += "\t\treturn true\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(why) .. \" could not take coin: \" .. tostring(err))\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Charity Begins at Home: burnt Mass roll, Vincent 30g + Yara 80g lead, gold-badge dice game,
    // and 3-way turn-in (lie & keep, hand over recovered, secretly top up to 120g).
    s += g + ".charityLoan = nil\n";
    s += "function " + g + ".CharityAccept(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil or q.charityParchment == nil then return end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p == nil or p.inventory == nil then return end\n";
    s += "\tpcall(function()\n";
    s += "\t\tif p.inventory:GetCountOfClass(q.charityParchment) < 1 then\n";
    s += "\t\t\tp.inventory:CreateItem(q.charityParchment, 100, 1)\n";
    s += "\t\t\tif Game ~= nil and Game.ShowItemsTransfer ~= nil then Game.ShowItemsTransfer(q.charityParchment, 1) end\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\t" + g + ".Log(\"BRIDGE charity \" .. id .. \" gave burnt Mass roll\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CharityVincentHandover(id, how)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil then return end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p ~= nil and p.inventory ~= nil and q.charityParchment ~= nil then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal cnt = p.inventory:GetCountOfClass(q.charityParchment) or 0\n";
    s += "\t\t\tif cnt > 0 then\n";
    s += "\t\t\t\tp.inventory:DeleteItemOfClass(q.charityParchment, cnt)\n";
    s += "\t\t\t\tif Game ~= nil and Game.ShowItemsTransfer ~= nil then Game.ShowItemsTransfer(q.charityParchment, -cnt) end\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\t" + g + ".PayMoney(30, id .. \" vincent_30\")\n";
    s += "\t" + g + ".QuestHolderGave(id, how or \"persuaded\")\n";
    s += "\t" + g + ".Log(\"BRIDGE charity \" .. id .. \" Vincent handed 30g for burnt roll\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CharityStore(id)\n";
    s += "\tlocal f = " + g + ".state.quests[id]\n";
    s += "\tif type(f) ~= \"table\" then f = {}; " + g + ".state.quests[id] = f end\n";
    s += "\treturn f\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CharityVincentDebt(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil then return end\n";
    s += "\tlocal f = " + g + ".CharityStore(id)\n";
    s += "\tf.yaraOpen = true\n";
    s += "\tlocal ye = q.yara ~= nil and System ~= nil and System.GetEntityByName ~= nil and System.GetEntityByName(q.yara) or nil\n";
    s += "\tif ye ~= nil then pcall(function() " + g + ".GrantHolder(ye) end) end\n";
    s += "\tpcall(" + g + ".WatchArm, \"charity_debt\")\n";
    s += "\t" + g + ".Log(\"BRIDGE charity \" .. id .. \" Vincent named Dicer Yara\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CharityUpdateYaraTable(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil or q.yara == nil or q.yaraTableVar == nil then return 0 end\n";
    s += "\tlocal ye = System ~= nil and System.GetEntityByName ~= nil and System.GetEntityByName(q.yara) or nil\n";
    s += "\tlocal atTable = 0\n";
    s += "\tif ye ~= nil then\n";
    s += "\t\tlocal yp = ye.GetWorldPos ~= nil and ye:GetWorldPos() or nil\n";
    s += "\t\tif yp ~= nil and System.GetEntitiesInSphere ~= nil then\n";
    s += "\t\t\tlocal ents = System.GetEntitiesInSphere(yp, 8.0) or {}\n";
    s += "\t\t\tfor _, e in ipairs(ents) do\n";
    s += "\t\t\t\tlocal cls = e.class or \"\"\n";
    s += "\t\t\t\tlocal nm = e.GetName ~= nil and (e:GetName() or \"\") or \"\"\n";
    s += "\t\t\t\tif cls == \"DiceInteractor\" or e.SetDiceAvailable ~= nil or string.find(string.lower(nm), \"dicetable\", 1, true) ~= nil or string.find(string.lower(nm), \"dice_interactor\", 1, true) ~= nil then\n";
    s += "\t\t\t\t\tatTable = 1\n";
    s += "\t\t\t\t\tbreak\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif Variables ~= nil and Variables.SetGlobal ~= nil then\n";
    s += "\t\tpcall(function() Variables.SetGlobal(q.yaraTableVar, atTable) end)\n";
    s += "\tend\n";
    s += "\treturn atTable\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CharityYaraDirect(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil then return end\n";
    s += "\tlocal f = " + g + ".CharityStore(id)\n";
    s += "\tf.yaraDirect = true\n";
    s += "\tif q.yaraDirectVar ~= nil and Variables ~= nil and Variables.SetGlobal ~= nil then\n";
    s += "\t\tpcall(function() Variables.SetGlobal(q.yaraDirectVar, 1) end)\n";
    s += "\tend\n";
    s += "\tlocal atTable = " + g + ".CharityUpdateYaraTable(id)\n";
    s += "\t" + g + ".Log(\"BRIDGE charity \" .. id .. \" Yara agreed 30g direct to Constance atTable=\" .. tostring(atTable))\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CharityReclaimLoanBadge(id)\n";
    s += "\tlocal f = id ~= nil and " + g + ".CharityStore(id) or nil\n";
    s += "\tlocal guid = (" + g + ".charityLoan ~= nil and " + g + ".charityLoan.guid) or (f ~= nil and f.loanBadge) or nil\n";
    s += "\tif guid == nil then return end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p ~= nil and p.inventory ~= nil then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tif (p.inventory:GetCountOfClass(guid) or 0) > 0 then\n";
    s += "\t\t\t\tp.inventory:DeleteItemOfClass(guid, 1)\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\t" + g + ".charityLoan = nil\n";
    s += "\tif f ~= nil then f.loanBadge = nil end\n";
    s += "\t" + g + ".Log(\"BRIDGE charity \" .. tostring(id) .. \" reclaimed loaned gold badge \" .. tostring(guid))\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CharityStartDice(id, subtype, badgeGuid)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil then return end\n";
    s += "\tif not " + g + ".TakeMoney(25, id .. \" yara_stake\") then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE charity \" .. id .. \" start dice aborted: <25g\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal f = " + g + ".CharityStore(id)\n";
    s += "\tif p ~= nil and p.inventory ~= nil and badgeGuid ~= nil then\n";
    s += "\t\tpcall(function() p.inventory:CreateItem(badgeGuid, 100, 1) end)\n";
    s += "\t\t" + g + ".charityLoan = { id = id, guid = badgeGuid, subtype = subtype }\n";
    s += "\t\tf.loanBadge = badgeGuid\n";
    s += "\tend\n";
    s += "\tlocal ye = q.yara ~= nil and System ~= nil and System.GetEntityByName ~= nil and System.GetEntityByName(q.yara) or nil\n";
    s += "\tif ye ~= nil and ye.inventory ~= nil then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal yBadge = \"b9d08c7e-94cf-48ea-a82e-6abdf8c48b33\"\n";
    s += "\t\t\tif (ye.inventory:GetCountOfClass(yBadge) or 0) < 1 then ye.inventory:CreateItem(yBadge, 100, 1) end\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".WatchArm, \"charity_dice\")\n";
    s += "\t-- Smooth Scaleform fade curtain hiding the 1.5s table-cleaning and die-spawning transition\n";
    s += "\tif " + g + ".CellarFade ~= nil and Script ~= nil and Script.SetTimer ~= nil then\n";
    s += "\t\tpcall(" + g + ".CellarFade, true, 450, \"charity_dice_start\")\n";
    s += "\t\tScript.SetTimer(2800, function() pcall(" + g + ".CellarFade, false, 500, \"charity_dice_ready\") end)\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE charity \" .. id .. \" started gold-badge dice subtype=\" .. tostring(subtype) .. \" guid=\" .. tostring(badgeGuid))\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CharityDiceResult(id, outcome)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil then return end\n";
    s += "\t" + g + ".CharityReclaimLoanBadge(id)\n";
    s += "\tlocal f = " + g + ".CharityStore(id)\n";
    s += "\tif outcome == \"won\" then\n";
    s += "\t\t" + g + ".PayMoney(75, id .. \" yara_win_75\")\n";
    s += "\t\tf.yaraWon = true\n";
    s += "\t\tif q.yaraWonVar ~= nil and Variables ~= nil and Variables.SetGlobal ~= nil then\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.yaraWonVar, 1) end)\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() if Game ~= nil and Game.SendInfoText ~= nil then Game.SendInfoText(\"@ui_mn_charity_won\", true, nil, 5) end end)\n";
    s += "\telseif outcome == \"lost\" then\n";
    s += "\t\tf.yaraLost = true\n";
    s += "\t\tpcall(function() if Game ~= nil and Game.SendInfoText ~= nil then Game.SendInfoText(\"@ui_mn_charity_lost\", true, nil, 5) end end)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".PayMoney(25, id .. \" yara_refund_25\")\n";
    s += "\t\tpcall(function() if Game ~= nil and Game.SendInfoText ~= nil then Game.SendInfoText(\"@ui_mn_charity_refund\", true, nil, 5) end end)\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE charity \" .. id .. \" dice outcome=\" .. tostring(outcome))\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CharityTurnIn(id, mode, spreadWord)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil then return end\n";
    s += "\t" + g + ".CharityReclaimLoanBadge(id)\n";
    s += "\tlocal f = " + g + ".CharityStore(id)\n";
    s += "\tf.spreadWord = (spreadWord == true)\n";
    s += "\tlocal function giveCross()\n";
    s += "\t\tlocal p = " + g + ".Player()\n";
    s += "\t\tlocal cross = \"" + std::string(kNicopolisCrossClass) + "\"\n";
    s += "\t\tif p ~= nil and p.inventory ~= nil then\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tp.inventory:CreateItem(cross, 100, 1)\n";
    s += "\t\t\t\tif Game ~= nil and Game.ShowItemsTransfer ~= nil then Game.ShowItemsTransfer(cross, 1) end\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif mode == \"partial\" or mode == \"partial_yara\" then\n";
    s += "\t\t" + g + ".TakeMoney(30, id .. \" turnin_30\")\n";
    s += "\t\tgiveCross()\n";
    s += "\t\t" + g + ".QuestCommand(id, \"complete\", true)\n";
    s += "\telseif mode == \"won\" then\n";
    s += "\t\t" + g + ".TakeMoney(80, id .. \" turnin_80\")\n";
    s += "\t\tgiveCross()\n";
    s += "\t\t" + g + ".QuestCommand(id, \"complete\", true)\n";
    s += "\telseif mode == \"topup\" then\n";
    s += "\t\t" + g + ".TakeMoney(120, id .. \" turnin_120\")\n";
    s += "\t\tgiveCross()\n";
    s += "\t\t" + g + ".QuestCommand(id, \"complete\", true)\n";
    s += "\telseif mode == \"topup_yara\" then\n";
    s += "\t\t" + g + ".TakeMoney(90, id .. \" turnin_90\")\n";
    s += "\t\tgiveCross()\n";
    s += "\t\t" + g + ".QuestCommand(id, \"complete\", true)\n";
    s += "\telseif mode == \"lie\" then\n";
    s += "\t\t" + g + ".QuestCommand(id, \"complete_lied\", true)\n";
    s += "\telse\n";
    s += "\t\tgiveCross()\n";
    s += "\t\t" + g + ".QuestCommand(id, \"complete\", true)\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE charity \" .. id .. \" turnin mode=\" .. tostring(mode) .. \" spread=\" .. tostring(f.spreadWord))\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".AddDiceTalkAction(ent, user, firstFast, output)\n";
    s += "\tif ent == nil or user == nil or output == nil then return end\n";
    s += "\tlocal ep = ent.GetWorldPos ~= nil and ent:GetWorldPos() or nil\n";
    s += "\tif ep == nil then return end\n";
    s += "\tfor id, q in pairs(" + g + ".quests) do\n";
    s += "\t\tlocal f = " + g + ".state.quests[id]\n";
    s += "\t\tif q.yara ~= nil and type(f) == \"table\" and f.accepted and not f.done then\n";
    s += "\t\t\tif f.yaraOpen and not f.yaraWon then\n";
    s += "\t\t\t\tlocal ye = System ~= nil and System.GetEntityByName ~= nil and System.GetEntityByName(q.yara) or nil\n";
    s += "\t\t\t\tif ye ~= nil and ye.GetWorldPos ~= nil then\n";
    s += "\t\t\t\t\tlocal yp = ye:GetWorldPos()\n";
    s += "\t\t\t\t\tlocal d2 = (ep.x - yp.x)^2 + (ep.y - yp.y)^2\n";
    s += "\t\t\t\t\tif d2 <= 16.0 then\n";
    s += "\t\t\t\t\t\tpcall(function() " + g + ".GrantHolder(ye) end)\n";
    s += "\t\t\t\t\t\tAddInteractorAction(output, firstFast, Action():hint(\"@ui_mn_talk_yara\"):action(\"use_secondary\"):enabled(true):func(function()\n";
    s += "\t\t\t\t\t\t\tpcall(function() " + g + ".GrantHolder(ye) end)\n";
    s += "\t\t\t\t\t\t\tpcall(function() ye.actor:RequestDialog(user.id, q.yaraMeta, false, true, false) end)\n";
    s += "\t\t\t\t\t\tend))\n";
    s += "\t\t\t\t\t\treturn\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchCharityDice(pp)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p == nil or p.inventory == nil then return end\n";
    s += "\tfor id, q in pairs(" + g + ".quests) do\n";
    s += "\t\tlocal f = " + g + ".state.quests[id]\n";
    s += "\t\tif q.yara ~= nil and type(f) == \"table\" and f.accepted and not f.done then\n";
    s += "\t\t\tif Variables ~= nil and Variables.SetGlobal ~= nil then\n";
    s += "\t\t\t\tif q.yaraDirectVar ~= nil then pcall(function() Variables.SetGlobal(q.yaraDirectVar, (f and f.yaraDirect) and 1 or 0) end) end\n";
    s += "\t\t\t\tif q.yaraWonVar ~= nil then pcall(function() Variables.SetGlobal(q.yaraWonVar, (f and f.yaraWon) and 1 or 0) end) end\n";
    s += "\t\t\tend\n";
    s += "\t\t\tlocal ye = System ~= nil and System.GetEntityByName ~= nil and System.GetEntityByName(q.yara) or nil\n";
    s += "\t\t\tif ye ~= nil and f ~= nil and f.yaraOpen then pcall(function() " + g + ".GrantHolder(ye) end) end\n";
    s += "\t\t\t" + g + ".CharityUpdateYaraTable(id)\n";
    s += "\t\t\tlocal function consumeTok(cls)\n";
    s += "\t\t\t\tif cls == nil then return false end\n";
    s += "\t\t\t\tlocal c = 0\n";
    s += "\t\t\t\tpcall(function() c = p.inventory:GetCountOfClass(cls) or 0 end)\n";
    s += "\t\t\t\tif c > 0 then\n";
    s += "\t\t\t\t\tpcall(function() p.inventory:DeleteItemOfClass(cls, c) end)\n";
    s += "\t\t\t\t\treturn true\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\treturn false\n";
    s += "\t\t\tend\n";
    s += "\t\t\tif consumeTok(q.charityWonTok) then\n";
    s += "\t\t\t\t" + g + ".CharityDiceResult(id, \"won\")\n";
    s += "\t\t\telseif consumeTok(q.charityLostTok) then\n";
    s += "\t\t\t\t" + g + ".CharityDiceResult(id, \"lost\")\n";
    s += "\t\t\telseif consumeTok(q.charityLeftTok) then\n";
    s += "\t\t\t\t" + g + ".CharityDiceResult(id, \"left\")\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // One directive. handover is all inventory and asks nothing of the graph; accept
    // and complete are journal moments, so they queue the beat that fires the port,
    // and complete also collects the item first.
    // `fired` is the word that the graph already has this beat from the Talk row's own port
    // (the onward menu's hand row, a word deliver's: LegOut::row_completes), so nothing is
    // queued for the app's conversation to play -- there is none following the row to play
    // it, and a code left armed gated the next conversation's every face or was dropped at
    // its opening (bugs.txt 19 Nov 2026). Everything else of the command is done.
    s += "function " + g + ".QuestCommand(id, command, fired, whoOverride)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" \" .. tostring(command))\n";
    // Said on the screen as well as in the log: an app offering an errand this build has
    // never heard of is an app and a mod from different deals (notes.md, 5 Oct 2026 --
    // three errands accepted and never in the journal), and the player should know why
    // nothing happened rather than find out from the journal later.
    s += "\t\tpcall(function()\n";
    s += "\t\t\tif Game ~= nil and Game.SendInfoText ~= nil then\n";
    s += "\t\t\t\tGame.SendInfoText(" + g + ".HudWords(\"[Moonshine] The game's mod does not know this errand (\" .. tostring(id)\n";
    s += "\t\t\t\t\t.. \"): the app and the mod were built from different data. Send the mod again (scripts/build_mod.sh).\"), true, nil, 8)\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" \" .. command .. \" -- \" .. quest.name)\n";
    s += "\tpcall(" + g + ".StateQuest, id, command)\n";
    // The giver's carrying (FastTravelArm): nothing for the store or the book.
    s += "\tif command == \"fast_travel\" or command == \"fast_travel_wait\" then\n";
    s += "\t\tif quest.fastTravel ~= nil then " + g + ".FastTravelArm(id, quest, 0, command == \"fast_travel_wait\") end\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif command == \"handover\" then\n";
    s += "\t\t" + g + ".Handover(quest)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // The giver's word on a dispute is a fact for the store and the holder's menu, and no
    // journal moment: nothing plays.
    s += "\tif command == \"apologise\" or command == \"refuse_apology\" or command == \"broker\" then return end\n";
    // A retrieve's complete takes the thing back and pays; a deliver's letter is already
    // with the receiver, so it only pays. lie is a deliver's paid ending with the letter
    // still in Henry's pocket (the writer cannot tell), keep its unpaid one.
    // A travel's complete is the truth told and paid; lie is its paid ending too, and
    // quiet -- Henry went and will not say -- its unpaid one. Nothing changes hands.
    // A beat's, a pray's, a mind's and an ask's complete is the truth told and paid, their
    // lie the paid ending on a false word; confess -- the man is dead, and Henry says so --
    // is a beat's, a mind's or an ask's unpaid one. Nothing changes hands: they have no
    // item. A leave's and a return's are the travel's three, and their thing is already on
    // the ground where it was left, so nothing is taken back (a lie with it still in his
    // pocket leaves it there, as a deliver's does the letter).
    // An ambush's directions are Henry's to keep (the giver has no use for a false way), so
    // nothing is taken back; its three rows are the ask's. A buy's complete takes the charm
    // back and pays as a retrieve's does; its lie -- the price was more than it was -- is
    // paid, with the fee again on top, which is what the lie is for.
    // An ask whose word is carried on pays at the `onward` beat -- the giver told, paying,
    // and sending Henry on -- and its complete, fired by the one sent to's own hand row
    // (QuestCarried), pays nothing again. The one sent to is granted their menu's metarole
    // here too, for a soul an old save made before the mod.
    // A plea begged (the app's `plead`; bugs.txt 19 Nov 2026): the truth is told and the
    // giver pays here, as the telling would; Henry's answer comes as `onward` (he goes) or
    // the plain `complete` (he will not), neither paying again. No beat: the graph hears
    // the answer.
    s += "\tif command == \"plead\" then\n";
    s += "\t\t" + g + ".PayReward(quest)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif command == \"onward\" then\n";
    s += "\t\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\t\tif f.pleaded then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" sent on after the plea; paid at the plea\")\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".PayReward(quest)\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".GrantOnwardByName(quest)\n";
    s += "\tend\n";
    // Given up: nothing paid, nothing taken back (a letter or a thing stays where it is);
    // the beat alone, which fails the quest in the book with its Abandoned line.
    s += "\tif command == \"abandon\" then " + g + ".Log(\"BRIDGE quest \" .. id .. \" given up; nothing paid\") end\n";
    // Henry has told the giver about an unyielding holder's refusal (In the Stocks):
    // StateQuest already set facts.toldRebuffed and refreshed QuestFlags (g_rebuff -> 2).
    s += "\tif command == \"told_rebuffed\" then return end\n";
    // The giver has named the one who can let Henry in (In the Stocks' Benesh naming
    // Elsbeth; the app's `named` directive): the token for the graph -- the journal's
    // Named line and the optional objective with her marker -- her menu's role, and the
    // watch for the chest. No beat: the graph hears it through the token.
    s += "\tif command == \"named\" then\n";
    s += "\t\tif quest.helper ~= nil then\n";
    s += "\t\t\t" + g + ".Token(quest)\n";
    s += "\t\t\t" + g + ".GrantHelperByName(quest)\n";
    s += "\t\t\t" + g + ".WatchArm(\"named\")\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // The warning promised (the app's `warn`, beside the accept on the accept_warn row;
    // bugs.txt 23 Nov 2026): the store has it (StateQuest, the letter R, which opens the
    // scene that waits on it: QuestLinkState openOn), and the token for the graph's warn
    // objective, with the marker on the man. No beat: the graph hears it through the token.
    s += "\tif command == \"warn\" then\n";
    s += "\t\tif quest.warnToken ~= nil then " + g + ".Token(quest, quest.warnToken) end\n";
    s += "\t\tpcall(" + g + ".WatchArm, \"warn\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // A seek's clue asked (the app's `clue`, said as the clue topic is picked at one of the
    // holders): the token of that holder's class (quest.clues; emit.hpp clue_class) for the
    // graph's asked<i> trigger, which closes their objective and takes their marker off.
    // Who was asked is the soul Henry is talking to; a `clue` at anyone else (the app's
    // data and the mod's disagree) is logged and nothing is made. No beat.
    s += "\tif command == \"clue\" then\n";
    s += "\t\tlocal who = (type(whoOverride) == \"string\" and whoOverride ~= \"\") and whoOverride or \"\"\n";
    s += "\t\tif who == \"\" then pcall(function() who = " + g + ".SoulName(" + g + ".npc) end) end\n";
    s += "\t\tlocal hit = nil\n";
    s += "\t\tfor _, c in ipairs(quest.clues or {}) do\n";
    s += "\t\t\tif c.soul == who then hit = c end\n";
    s += "\t\tend\n";
    s += "\t\tif hit == nil then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" clue at \" .. tostring(who) .. \", who holds none of its clues\")\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"clue_\" .. who)\n";
    s += "\t\tpcall(" + g + ".QuestFlags)\n";
    s += "\t\t" + g + ".Token(quest, hit.token)\n";
    // The first of them asked opens the search (bugs.txt 9 Nov 2026: "Once one of the NPCs
    // has mentioned the hen yards, a marker for that area should appear"): the search
    // token for the graph's objective, and the mark laid where the animal is first heard.
    // Not a blank holder (Clue::blank): Sibyl, who knows nothing and wants to know nothing,
    // is asked and her marker comes off, and the yards stay unmentioned.
    s += "\t\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\t\tif hit.blank then " + g + ".Log(\"BRIDGE quest \" .. id .. \" clue at \" .. who .. \" gave nothing\") return end\n";
    s += "\t\tif quest.searchToken ~= nil and not f.searching then\n";
    s += "\t\t\tpcall(" + g + ".StateQuest, id, \"searching\")\n";
    s += "\t\t\t" + g + ".Token(quest, quest.searchToken)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" search opened by \" .. who)\n";
    s += "\t\t\t" + g + ".LaySearchMark(id, \"clue\")\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // A dictated letter written (the app's `wrote_<digits>`, Words Must Not Fail): the store
    // has the digits (StateQuest, above), the reading's globals and the quest's item follow
    // them (QuestFlags), the Document of that combination goes into Henry's pocket as the
    // letter would have at accept, and the token tells the graph (log_written). No beat.
    s += "\tif string.match(command, \"^wrote_%d+$\") then\n";
    s += "\t\tif quest.dictated then\n";
    s += "\t\t\t" + g + ".QuestFlags()\n";
    s += "\t\t\t" + g + ".GiveLetter(quest)\n";
    s += "\t\t\tif quest.token ~= nil then " + g + ".Token(quest) end\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" is not dictated; \" .. command .. \" ignored\")\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif command == \"complete\" then\n";
    s += "\t\tlocal f = " + g + ".state.quests[id] or {}\n";
    // A denounced bedside's complete is Henry's report with nothing in hand: nothing taken
    // back and nothing paid, and the graph's complete_denounced writes the journal.
    s += "\t\tif f.how == \"denounced\" then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" told as denounced; nothing came back, nothing paid\")\n";
    s += "\t\telse\n";
    // (A duel's item is the note on the man's body, never Henry's to hand in.)
    s += "\t\tif quest.kind ~= \"deliver\" and quest.kind ~= \"leave\" and quest.kind ~= \"return\" and quest.kind ~= \"ambush\"\n";
    s += "\t\t\t\tand quest.kind ~= \"duel\" and quest.item ~= \"\" then\n";
    s += "\t\t\t" + g + ".TakeBack(quest)\n";
    s += "\t\tend\n";
    // A find's keepsake, brought back with the things, goes to the giver too (the store's
    // `keepsake` stays set: it is what the thanks were for).
    s += "\t\tif quest.keepsake ~= nil and " + g + ".Count(" + g + ".Player(), quest.keepsake) > 0 then\n";
    s += "\t\t\tlocal moved = " + g + ".MoveOne(" + g + ".Player(), " + g + ".npc, quest.keepsake)\n";
    s += "\t\t\tif moved < 1 then pcall(function() " + g + ".Player().inventory:DeleteItemOfClass(quest.keepsake, 1) end) end\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" keepsake handed back (moved \" .. moved .. \")\")\n";
    s += "\t\tend\n";
    s += "\t\tif quest.onward ~= nil and f.onward then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" word carried on; paid at the telling\")\n";
    s += "\t\telseif f.pleaded then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" plea refused; paid at the plea\")\n";
    // The one asked fallen before the morning's meeting: the giver has nothing to pay for.
    s += "\t\telseif f.how == \"fallen\" then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" the one asked fell before the bailiff's morning; nothing paid\")\n";
    // A duel's complete is the man spared: his purse, not the giver's reward (DuelSpared).
    s += "\t\telseif quest.kind == \"duel\" then\n";
    s += "\t\t\t" + g + ".DuelSpared(id, quest)\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".PayReward(quest)\n";
    s += "\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // A retrieve's lie -- the thing is in Henry's coat and he says the holder never had it
    // (the giver's lie_have row; In the Stocks) -- is the one lie that pays nothing: the
    // giver has nothing to pay for, and the thing stays where it is.
    s += "\tif command == \"secret\" then " + g + ".PayReward(quest) end\n";
    s += "\tif (command == \"complete\" or command == \"secret\") and quest.autoNext ~= nil then\n";
    s += "\t\tlocal nxt = quest.autoNext\n";
    s += "\t\tlocal autoFired = fired == true\n";
    s += "\t\tpcall(function() Script.SetTimer(1500, function()\n";
    s += "\t\t\tlocal nf = (" + g + ".state.quests or {})[nxt] or {}\n";
    s += "\t\t\tif not nf.accepted and not nf.done then " + g + ".QuestCommand(nxt, \"accept\", autoFired) end\n";
    s += "\t\tend) end)\n";
    s += "\tend\n";
    s += "\tif command == \"threaten\" then " + g + ".Log(\"BRIDGE quest \" .. id .. \" Henry will threaten the man himself; paid at the plea\") end\n";
    s += "\tif command == \"unresolved\" then " + g + ".Log(\"BRIDGE quest \" .. id .. \" reported unresolved; nothing paid\") end\n";
    s += "\tif command == \"keep\" and quest.costKept == \"guard_theft\" then\n";
    s += "\t\t" + g + ".PayMoney(8, \"kept coin from letter\")\n";
    s += "\t\t" + g + ".AlertGuardTheft(id, quest)\n";
    s += "\tend\n";
    s += "\tif command == \"lie\" then\n";
    s += "\t\tif quest.kind == \"buy\" then\n";
    s += "\t\t\tif quest.item ~= \"\" then " + g + ".TakeBack(quest) end\n";
    s += "\t\t\t" + g + ".PayMoney(quest.pay, \"lie pocketed\")\n";
    s += "\t\tend\n";
    s += "\t\tif quest.kind == \"retrieve\" then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" lie with the thing kept; nothing paid\")\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".PayReward(quest)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // A buy's accept puts the giver's thing and the fee in Henry's hands: the carry item
    // (made, as a letter is) and pay groschen, which the holder's row takes off him again.
    s += "\tif command == \"accept\" then\n";
    // (A duel's target is its giver, with no holder menu to be granted.)
    s += "\t\tif quest.target ~= \"\" and quest.kind ~= \"travel\" and quest.kind ~= \"duel\" then " + g + ".GrantHolderByName(quest) end\n";
    s += "\t\tif quest.alt ~= nil and quest.alt ~= \"\" then " + g + ".GrantAltByName(quest) end\n";
    s += "\t\tif quest.clues ~= nil then\n";
    s += "\t\t\tfor _, c in ipairs(quest.clues) do\n";
    s += "\t\t\t\tlocal ce = nil\n";
    s += "\t\t\t\tpcall(function() ce = System.GetEntityByName(c.soul) end)\n";
    s += "\t\t\t\tif ce ~= nil then pcall(function() " + g + ".GrantHolder(ce) end) end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    // A scene opening on a warning promised (quest.openOn; npcdb.hpp open_on_quest_id),
    // taken up -- or refused, which the app says as accept and abandon in one breath -- is
    // the man warned: the warned-off token for that scene's graph closes its warn
    // objective and takes the marker off him. And the duel's door globals follow.
    s += "\t\tif quest.openOn ~= nil then\n";
    s += "\t\t\tlocal on = " + g + ".quests[quest.openOn]\n";
    s += "\t\t\tif on ~= nil and on.warnedOff ~= nil and ((" + g + ".state.quests[quest.openOn] or {}).warned == true) then\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. quest.openOn .. \" warning given: \" .. id .. \" taken up at the man\")\n";
    s += "\t\t\t\t" + g + ".Token(on, on.warnedOff)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif quest.kind == \"duel\" then pcall(" + g + ".QuestFlags) end\n";
    // A dictated letter is not written yet at accept (it comes with `wrote_<digits>`), so
    // Henry gets nothing; the reading's globals start at nothing written.
    s += "\t\tif quest.kind == \"deliver\" and not quest.dictated then " + g + ".GiveLetter(quest) end\n";
    s += "\t\tif quest.dictated then " + g + ".QuestFlags() end\n";
    s += "\t\tif quest.kind == \"leave\" or quest.kind == \"return\" then " + g + ".GiveThing(quest, quest.count or 1) end\n";
    s += "\t\tif quest.kind == \"buy\" then\n";
    s += "\t\t\t" + g + ".GiveClass(quest.carry, 1, quest.carryName)\n";
    s += "\t\t\t" + g + ".PayMoney(quest.pay, \"accept advanced\")\n";
    s += "\t\tend\n";
    s += "\t\tif quest.kind == \"mind\" or quest.kind == \"ambush\" or quest.kind == \"buy\" then " + g + ".QuestFlags() end\n";
    s += "\t\tif quest.lookVar ~= nil then " + g + ".henryLookWas[id] = nil; " + g + ".WatchHenryLook(id, quest) end\n";
    // A find's keepsake goes down where the things grow the moment the errand is taken up,
    // so the objective's marker has something to sit on; the watch tries again if not.
    s += "\t\tif quest.kind == \"find\" and quest.keepsake ~= nil then " + g + ".LayKeepsake(id, \"accept\") end\n";
    s += "\t\tif quest.inspect ~= nil then\n";
    s += "\t\t\tlocal pp = nil; pcall(function() pp = " + g + ".Player():GetWorldPos() end)\n";
    s += "\t\t\tlocal ok, err = pcall(" + g + ".WatchInspect, id, quest, pp)\n";
    s += "\t\t\tif not ok then " + g + ".Log(\"BRIDGE quest \" .. id .. \" WatchInspect(accept) raised \" .. tostring(err)) end\n";
    s += "\t\tend\n";
    s += "\t\tif quest.kind == \"travel\" or quest.kind == \"beat\" or quest.kind == \"pray\" or quest.kind == \"mind\"\n";
    s += "\t\t\t\tor quest.kind == \"ask\" or quest.kind == \"leave\" or quest.kind == \"return\"\n";
    s += "\t\t\t\tor quest.kind == \"ambush\" or quest.kind == \"buy\" or quest.kind == \"duel\"\n";
    s += "\t\t\t\tor quest.lookVar ~= nil\n";
    s += "\t\t\t\tor (quest.kind == \"find\" and quest.keepsake ~= nil)\n";
    s += "\t\t\t\tor (quest.kind == \"retrieve\" and quest.chest ~= nil) then\n";
    s += "\t\t\t" + g + ".WatchArm(\"accept\")\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif command == \"seen\" or command == \"beaten\" or command == \"prayed\" or command == \"checked\"\n";
    s += "\t\t\tor command == \"target_dead\" or command == \"left\" or command == \"heard\" or command == \"looted\"\n";
    s += "\t\t\tor command == \"cursed\" or command == \"cured\" or command == \"near\" or command == \"directed\"\n";
    s += "\t\t\tor command == \"ambushed\" or command == \"keepsake\" or command == \"keepsake_gone\"\n";
    s += "\t\t\tor command == \"rebuffed\" or command == \"letin\" or command == \"keyed\" or command == \"chest\"\n";
    s += "\t\t\tor command == \"denounced\" or command == \"paper\" or command == \"paper_gone\" or command == \"paper_read\"\n";
    s += "\t\t\tor command == \"cowed\" or command == \"killed\" or command == \"gone\" or command == \"fallen\" then return end\n";
    // Which complete: the one whose journal line says how the thing was won, when the
    // graph has a port for it. how is set at the handover; a complete with no handover
    // behind it is the player having got the thing some other way, which is stolen. A
    // deliver's lie and keep are their own completes when the journal has the line, and
    // the plain one when it has not.
    // A pleading deliver's threaten (the app's third answer to the plea: Henry will go and
    // threaten the man himself) is a complete the way "threatened", which the duel scene
    // follows; nothing is paid again (the plea paid).
    s += "\tlocal beat = command\n";
    s += "\tif command == \"lie\" or command == \"keep\" or command == \"quiet\" or command == \"secret\" or command == \"confess\" or command == \"threaten\" or command == \"unresolved\" then\n";
    s += "\t\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\t\tf.how = (command == \"lie\") and \"lied\" or command == \"keep\" and \"kept\"\n";
    s += "\t\t\tor command == \"secret\" and \"secret\" or command == \"unresolved\" and \"unresolved\"\n";
    s += "\t\t\tor command == \"confess\" and \"dead\" or command == \"threaten\" and \"threatened\" or \"quiet\"\n";
    s += "\t\t" + g + ".state.quests[id] = f\n";
    s += "\t\tbeat = \"complete\"\n";
    s += "\t\tif " + g + ".questCodes[id .. \" complete_\" .. f.how] ~= nil then beat = \"complete_\" .. f.how end\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" completes as \" .. beat)\n";
    s += "\telseif command == \"complete\" then\n";
    s += "\t\tlocal f = " + g + ".state.quests[id] or {}\n";
    // A beat with no handover behind its complete is the man knocked down (fought); a
    // retrieve's is the thing got some other way (stolen).
    s += "\t\tlocal how = f.how\n";
    s += "\t\tif how == nil and quest.kind == \"beat\" then\n";
    s += "\t\t\thow = f.beaten and \"fought\" or nil\n";
    // Kept in the store as a handover's how is, so the facts line reads :dk/fought.
    s += "\t\t\tif how ~= nil then f.how = how; " + g + ".state.quests[id] = f end\n";
    // Only a retrieve can be stolen: an ask's complete is the truth carried back, and a
    // travel's, find's or mind's plain complete has no handover to miss (the headless
    // matrix caught every told travel ending :d/stolen when this said `~= "ask"`).
    s += "\t\telseif how == nil and not f.handed and quest.kind == \"retrieve\" then\n";
    // Kept in the store too, so the dump reads :d/stolen and the app's done paragraph
    // knows the thing was never asked for.
    s += "\t\t\thow = \"stolen\"; f.how = how; " + g + ".state.quests[id] = f\n";
    s += "\t\tend\n";
    s += "\t\tif how ~= nil and " + g + ".questCodes[id .. \" complete_\" .. how] ~= nil then\n";
    s += "\t\t\tbeat = \"complete_\" .. how\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" completes as \" .. beat)\n";
    s += "\tend\n";
    s += "\tlocal code = " + g + ".questCodes[id .. \" \" .. beat]\n";
    s += "\tpcall(" + g + ".QuestFlags)\n";
    s += "\tif code == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest has no beat for \" .. command)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif fired then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" \" .. beat .. \" fired by the row's own port; no beat queued\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\ttable.insert(" + g + ".questQueue, code)\n";
    s += "\t" + g + ".QuestArm()\n";
    s += "end\n";
    s += "\n";
    // Takes the directives off the front of a turn and hands back the words. The
    // writer puts them first, three tokens each, as many as it owes, so this is a loop
    // and not a match. Words with nothing left are a turn that only did things.
    //
    // One more carries no arguments and is about the turn itself: @more says the reply
    // is still being written and these words are the text so far, so the line is
    // replaced rather than started again and the keyboard stays shut. It leaves its mark
    // in Moonshine.more.
    //
    // @memory is the app writing to the store (plan.md sections 6 and 8):
    //   @memory <soul> compact <rev> <n> <len>:<summary>   the first n entries become one
    //   @memory <soul> stat <name> <value>                  a derived stat
    //   @said <len>:<words>                                 what the player said to the app
    // The last is how the player's own words reach the store when they were spoken to
    // the app (a microphone, its console) rather than typed here: the mod only hears
    // what goes through its keyboard. The summary and the words are length-prefixed
    // rather than delimited, because they are prose with spaces in it and the words of
    // the turn follow them on the same line.
    //   @opt <row> <intent> <len>:<words>                   one row of the reply menu
    //   @heard <token>                                      the words name somebody new to Henry
    //   @lip <len>:<words>                                  a piece of the reply the voice speaks now (LipPiece)
    // A turn of @opt lines is the menu so far, whole each time (the @more rule: each
    // file replaces the last), and is taken through the reading hold since it shows
    // nothing itself. Rows are frozen once drawn: a later file fills empty rows only.
    s += "function " + g + ".Directives(words)\n";
    s += "\twhile true do\n";
    s += "\t\tlocal id, command, rest = string.match(words, \"^@quest%s+(%S+)%s+(%S+)%s*(.*)$\")\n";
    s += "\t\tif id ~= nil then\n";
    s += "\t\t\tpcall(function() " + g + ".QuestCommand(id, command) end)\n";
    s += "\t\t\twords = rest\n";
    s += "\t\telseif string.match(words, \"^@opt%s\") then\n";
    s += "\t\t\tlocal row, intent, len, tail = string.match(words, \"^@opt%s+(%d+)%s+(%S+)%s+(%d+):(.*)$\")\n";
    s += "\t\t\tif row == nil then\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE opt not understood: \" .. string.sub(words, 1, 80))\n";
    s += "\t\t\t\treturn \"\"\n";
    s += "\t\t\tend\n";
    s += "\t\t\tlen = tonumber(len)\n";
    s += "\t\t\t" + g + ".optTurn = true\n";
    s += "\t\t\tpcall(function() " + g + ".Option(tonumber(row), intent, string.sub(tail, 1, len)) end)\n";
    s += "\t\t\twords = string.match(string.sub(tail, len + 1), \"^%s*(.*)$\")\n";
    s += "\t\telseif string.match(words, \"^@said%s\") then\n";
    s += "\t\t\tlocal len, tail = string.match(words, \"^@said%s+(%d+):(.*)$\")\n";
    s += "\t\t\tif len == nil then return string.match(words, \"^@said%s*(.*)$\") or \"\" end\n";
    s += "\t\t\tlen = tonumber(len)\n";
    s += "\t\t\tpcall(" + g + ".StateSaid, string.sub(tail, 1, len))\n";
    s += "\t\t\twords = string.match(string.sub(tail, len + 1), \"^%s*(.*)$\")\n";
    s += "\t\telseif string.match(words, \"^@lip%s\") then\n";
    // @lip <len>:<words>: a piece of this reply the app's voice is speaking, or will after
    // the pieces before it, as the model finished writing it (LipPiece). The mouth for it
    // is queued under the piece's own words, the key the app writes its cues by.
    s += "\t\t\tlocal len, tail = string.match(words, \"^@lip%s+(%d+):(.*)$\")\n";
    s += "\t\t\tif len == nil then return string.match(words, \"^@lip%s*(.*)$\") or \"\" end\n";
    s += "\t\t\tlen = tonumber(len)\n";
    s += "\t\t\tpcall(" + g + ".LipPiece, \"npc\", string.sub(tail, 1, len))\n";
    s += "\t\t\twords = string.match(string.sub(tail, len + 1), \"^%s*(.*)$\")\n";
    s += "\t\telseif string.match(words, \"^@memory%s\") then\n";
    s += "\t\t\tlocal soul, rev, n, len, tail = string.match(words, \"^@memory%s+(%S+)%s+compact%s+(%d+)%s+(%d+)%s+(%d+):(.*)$\")\n";
    s += "\t\t\tif soul ~= nil then\n";
    s += "\t\t\t\tlen = tonumber(len)\n";
    s += "\t\t\t\tpcall(function() " + g + ".Compact(soul, rev, n, string.sub(tail, 1, len)) end)\n";
    s += "\t\t\t\twords = string.match(string.sub(tail, len + 1), \"^%s*(.*)$\")\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\tlocal who, name, value\n";
    s += "\t\t\t\twho, name, value, rest = string.match(words, \"^@memory%s+(%S+)%s+stat%s+(%S+)%s+(%S+)%s*(.*)$\")\n";
    s += "\t\t\t\tif who == nil then\n";
    s += "\t\t\t\t\t" + g + ".Log(\"BRIDGE state directive not understood: \" .. string.sub(words, 1, 80))\n";
    s += "\t\t\t\t\treturn string.match(words, \"^@memory%s+%S+%s+%S+%s*(.*)$\") or \"\"\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tpcall(function() " + g + ".StateStat(who, name, value) end)\n";
    s += "\t\t\t\twords = rest\n";
    s += "\t\t\tend\n";
    s += "\t\telseif string.match(words, \"^@saylabel%s+%d+:\") then\n";
    s += "\t\t\tlocal sllen, sltail = string.match(words, \"^@saylabel%s+(%d+):(.*)$\")\n";
    s += "\t\t\tlocal sln = tonumber(sllen) or 0\n";
    s += "\t\t\t" + g + ".menuSayLabel = string.sub(sltail, 1, sln)\n";
    s += "\t\t\twords = string.match(string.sub(sltail, sln + 1), \"^%s*(.*)$\")\n";
    s += "\t\telseif string.match(words, \"^@rows%s+%d+\") then\n";
    // @rows <n>: the list is whole at n rows, so the draw need not wait for more. With
    // `closed` after the count, the list is those rows alone: no say row and no way out
    // (a dictated letter's part; MenuDraw).
    s += "\t\t\tlocal n, rest2 = string.match(words, \"^@rows%s+(%d+)%s+closed%s*(.*)$\")\n";
    s += "\t\t\tif n ~= nil then " + g + ".menuClosed = true\n";
    s += "\t\t\telse n, rest2 = string.match(words, \"^@rows%s+(%d+)%s*(.*)$\") end\n";
    s += "\t\t\t" + g + ".optTurn = true\n";
    s += "\t\t\t" + g + ".optionsTotal = tonumber(n)\n";
    s += "\t\t\twords = rest2\n";
    s += "\t\telseif string.match(words, \"^@alms%s\") then\n";
    // @alms <money|food|clothes>: a beggar's row was picked; the thing goes (AlmsGive).
    s += "\t\t\tlocal kind, rest3 = string.match(words, \"^@alms%s+(%S+)%s*(.*)$\")\n";
    s += "\t\t\tpcall(function() " + g + ".AlmsGive(kind) end)\n";
    s += "\t\t\twords = rest3\n";
    s += "\t\telseif string.match(words, \"^@check%s\") then\n";
    // @check <skill> <pass|fail>: the app weighed a check of its own (the pry at a letter's
    // writer, app/src/scripted.h) and says how it went; the game's own mark goes up, the one
    // its dialogue skill checks show (DialogUtils.PersuadeByPlayer: Game.ShowStatCheckResult).
    s += "\t\t\tlocal skill, went, rest5 = string.match(words, \"^@check%s+(%S+)%s+(%S+)%s*(.*)$\")\n";
    // The enum is the engine's, not any script's (no .lua defines it), and on this game it
    // is nil (9 Oct 2026: `kind=nil shown=true`, no mark on the screen), so with it nil the
    // other shipped helper's way is taken instead -- DialogUtils.SkillCheck's
    // Game.SendInfoText('@ui_hud_succes' / '@ui_hud_fail'). Neither is called by any shipped
    // quest, so the line logs which was tried and whether it raised.
    s += "\t\t\tlocal kind = eSequenceType_Speach\n";
    s += "\t\t\tif skill == \"strength\" then kind = eSequenceType_Strength\n";
    s += "\t\t\telseif skill == \"charisma\" then kind = eSequenceType_Charisma end\n";
    s += "\t\t\tlocal shown, err\n";
    s += "\t\t\tif kind ~= nil then\n";
    s += "\t\t\t\tshown, err = pcall(function() Game.ShowStatCheckResult(kind, went == \"pass\") end)\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\tkind = \"infotext\"\n";
    s += "\t\t\t\tshown, err = pcall(function() Game.SendInfoText(went == \"pass\" and \"@ui_hud_succes\" or \"@ui_hud_fail\") end)\n";
    s += "\t\t\tend\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest check \" .. tostring(skill) .. \" \" .. tostring(went)\n";
    s += "\t\t\t\t.. \" kind=\" .. tostring(kind) .. \" shown=\" .. tostring(shown) .. (shown and \"\" or (\" \" .. tostring(err))))\n";
    s += "\t\t\twords = rest5\n";
    s += "\t\telseif string.match(words, \"^@heard%s\") then\n";
    // @heard <token>: the words of this turn name somebody Henry had not heard of, so the
    // save now has him knowing of them (state.known; read back on the dump as `known`).
    s += "\t\t\tlocal tok, rest4 = string.match(words, \"^@heard%s+(%S+)%s*(.*)$\")\n";
    s += "\t\t\tif type(" + g + ".state.known) ~= \"table\" then " + g + ".state.known = {} end\n";
    s += "\t\t\t" + g + ".state.known[tok] = true\n";
    s += "\t\t\twords = rest4\n";
    s += "\t\telseif string.match(words, \"^@locate%s\") then\n";
    // @locate <soul> [<len>:<spots>]: places a map & compass marker on the resolved soul.
    s += "\t\t\tlocal lsoul, lslen, ltail = string.match(words, \"^@locate%s+(%S+)%s+(%d+):(.*)$\")\n";
    s += "\t\t\tif lsoul ~= nil then\n";
    s += "\t\t\t\tlocal llen = tonumber(lslen) or 0\n";
    s += "\t\t\t\tlocal lspots = string.sub(ltail, 1, llen)\n";
    s += "\t\t\t\tpcall(" + g + ".Locate, lsoul, lspots)\n";
    s += "\t\t\t\twords = string.match(string.sub(ltail, llen + 1), \"^%s*(.*)$\")\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\tlocal bsoul, brest = string.match(words, \"^@locate%s+(%S+)%s*(.*)$\")\n";
    s += "\t\t\t\tif bsoul == nil then return words end\n";
    s += "\t\t\t\tpcall(" + g + ".Locate, bsoul, \"\")\n";
    s += "\t\t\t\twords = brest\n";
    s += "\t\t\tend\n";
    s += "\t\telseif string.match(words, \"^@follow%s\") then\n";
    s += "\t\t\tlocal fsoul, frest = string.match(words, \"^@follow%s+(%S+)%s*(.*)$\")\n";
    s += "\t\t\tif fsoul == nil then return words end\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE command follow \" .. fsoul)\n";
    s += "\t\t\twords = frest\n";
    s += "\t\telseif string.match(words, \"^@travel%s\") then\n";
    s += "\t\t\tlocal tplace, trest = string.match(words, \"^@travel%s+(%S+)%s*(.*)$\")\n";
    s += "\t\t\tif tplace == nil then return words end\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE command travel \" .. tplace)\n";
    s += "\t\t\twords = trest\n";
    s += "\t\telseif words == \"@dance\" or string.match(words, \"^@dance%s\") then\n";
    s += "\t\t\tlocal dvar, drole, drest = string.match(words, \"^@dance%s+(%S+)%s+(follow)%s*(.*)$\")\n";
    s += "\t\t\tif dvar == nil then\n";
    s += "\t\t\t\tdvar, drole, drest = string.match(words, \"^@dance%s+(%S+)%s+(lead)%s*(.*)$\")\n";
    s += "\t\t\tend\n";
    s += "\t\t\tif dvar == nil then\n";
    s += "\t\t\t\tdvar, drest = string.match(words, \"^@dance%s+(%S+)%s*(.*)$\")\n";
    s += "\t\t\t\tdrole = \"lead\"\n";
    s += "\t\t\tend\n";
    s += "\t\t\tif dvar == nil then\n";
    s += "\t\t\t\tdvar = \"1\"\n";
    s += "\t\t\t\tdrole = \"lead\"\n";
    s += "\t\t\t\tdrest = string.match(words, \"^@dance%s*(.*)$\") or \"\"\n";
    s += "\t\t\tend\n";
    s += "\t\t\tlocal targetEnt = " + g + ".npc\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE command dance variant=\" .. tostring(dvar) .. \" role=\" .. tostring(drole) .. \" npc=\" .. tostring(" + g + ".SoulName(targetEnt)))\n";
    s += "\t\t\tpcall(" + g + ".Face, \"smile\")\n";
    s += "\t\t\tif targetEnt ~= nil then pcall(" + g + ".DanceArm, targetEnt, dvar, drole) end\n";
    s += "\t\t\twords = drest\n";
    s += "\t\telseif words == \"@end\" or string.match(words, \"^@end%s\") then\n";
    // @end: these are the last words; the conversation closes once they are read (Heard).
    s += "\t\t\t" + g + ".ending = true\n";
    s += "\t\t\tif " + g + ".spokenAt ~= nil and (" + g + ".Now() - " + g + ".spokenAt) < 5.0 then\n";
    s += "\t\t\t\t" + g + ".spoken = true\n";
    s += "\t\t\tend\n";
    s += "\t\t\twords = string.match(words, \"^@end%s*(.*)$\")\n";
    s += "\t\telseif words == \"@voiced\" or string.match(words, \"^@voiced%s\") then\n";
    // @voiced: the app speaks what it writes and will say when a line has been heard
    // (Spoken, a hook), so Henry's line and the close wait for that. On every line, the
    // @more updates too; each new line is unspoken until the app says otherwise, so a
    // word about an earlier line cannot stand for this one.
    s += "\t\t\t" + g + ".voiced = true\n";
    s += "\t\t\tif not (" + g + ".ending and " + g + ".spokenAt ~= nil and (" + g + ".Now() - " + g + ".spokenAt) < 5.0) then\n";
    s += "\t\t\t\t" + g + ".spoken = false\n";
    s += "\t\t\tend\n";
    s += "\t\t\twords = string.match(words, \"^@voiced%s*(.*)$\")\n";
    s += "\t\telseif words == \"@beat\" or string.match(words, \"^@beat%s\") then\n";
    // @beat: the speaker has more to say -- the next turn is another line of theirs (a
    // written reply told in two beats, notes.md 7 Oct 2026). The line is shown and held
    // for its reading as any other, but the turn is not handed to Henry at the end of it:
    // the pump takes the next turn after the hold, and that one opens the menu.
    s += "\t\t\t" + g + ".beat = true\n";
    s += "\t\t\twords = string.match(words, \"^@beat%s*(.*)$\")\n";
    s += "\t\telse\n";
    s += "\t\t\trest = string.match(words, \"^@more%s*(.*)$\")\n";
    s += "\t\t\tif rest == nil then return words end\n";
    s += "\t\t\t" + g + ".more = true\n";
    s += "\t\t\twords = rest\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // What the begin line says about the quest this soul is party to: have= is how many
    // of its item the player carries, which the app reads to know a giver is being
    // approached by someone carrying what they asked for. Nothing at all for a soul with
    // no quest, so the line is what it was.
    // have= is the first quest's count, as it always was; holding=<id>:<n>,... is every
    // quest this soul is party to, for a soul on more than one (a chain's giver, a nest's
    // holder who gives the inner favour), so the app can tell which thing is in Henry's
    // hands.
    s += "function " + g + ".Holding(npc, user)\n";
    s += "\tlocal ids = " + g + ".questsBySoul[" + g + ".SoulName(npc)]\n";
    s += "\tif ids == nil then return \"\" end\n";
    s += "\tif user == nil or user.inventory == nil then user = rawget(_G, \"player\") end\n";
    s += "\tlocal out, all = \"\", \"\"\n";
    s += "\tfor i, id in ipairs(ids) do\n";
    s += "\t\tlocal quest = " + g + ".quests[id]\n";
    s += "\t\tlocal have = " + g + ".CountFresh(user, quest.item, quest.minHealth)\n";
    s += "\t\tlocal theirs = " + g + ".Count(npc, quest.item)\n";
    s += "\t\t" + g + ".Log(\"  quest \" .. id .. \" have=\" .. have .. \" theirs=\" .. theirs ..\n";
    s += "\t\t\t\" code=\" .. " + g + ".questCode .. \" queued=\" .. #" + g + ".questQueue)\n";
    s += "\t\tif have >= 0 then\n";
    s += "\t\t\tif i == 1 then out = \" have=\" .. have end\n";
    s += "\t\t\tall = all .. (all == \"\" and \" holding=\" or \",\") .. id .. \":\" .. have\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // pray=0|1 on a pray's giver: whether the player holds the perk that lets him pray at a
    // shrine at all, which the app reads to withhold the offer from someone who could not.
    s += "\tlocal pray = \"\"\n";
    s += "\tfor _, id in ipairs(ids) do\n";
    s += "\t\tif " + g + ".quests[id].kind == \"pray\" then pray = \" pray=\" .. (" + g + ".CanPray() and 1 or 0) end\n";
    s += "\tend\n";
    s += "\treturn out .. all .. pray\n";
    s += "end\n";
    s += "\n";
    // The holder's menu speaks through a role only they hold. STORM grants it to a soul
    // as it is made, which misses every soul an older save already has, so it is granted
    // again here, on sight, the same way the talk metarole is granted on conversation.
    // Once per soul per run: the grant is written into the save and the check is a
    // metarole scan, which is not something to do every frame an NPC is looked at.
    //
    // Returns true only when a grant was actually made this call. The engine's CanTalk
    // does not see a new role on the same frame -- the first live run read false on the
    // holder straight after the grant and true only after a conversation had come and
    // gone -- so the caller that granted stands back for that frame rather than offer a
    // prompt the base menu is about to make redundant.
    // Every quest the soul holds the thing of, since a soul may hold for one favour and
    // give another. Granted together, and the frame is stood back from if any was.
    s += g + ".holderGranted = {}\n";
    s += g + ".guardGranted = {}\n";
    s += g + ".lastLookedGuard = nil\n";
    s += "function " + g + ".GrantGuard(npc, fromSight)\n";
    s += "\tif npc == nil then return false end\n";
    s += "\tlocal name = EntityUtils.GetName(npc)\n";
    s += "\tif name == nil or " + g + ".guardSouls[name] == nil then return false end\n";
    s += "\tif fromSight then " + g + ".lastLookedGuard = npc end\n";
    s += "\tif " + g + ".guardGranted[name] then return false end\n";
    s += "\t" + g + ".guardGranted[name] = true\n";
    s += "\tif not " + g + ".HasMeta(npc, " + g + ".guardMeta)\n";
    s += "\t\t\tand npc.soul ~= nil and npc.soul.AddMetaRoleByName ~= nil then\n";
    s += "\t\t" + g + ".GrantName(npc, " + g + ".guardMeta)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE guard role \" .. " + g + ".guardMeta ..\n";
    s += "\t\t\t\" granted to \" .. name .. \" -> \" .. tostring(" + g + ".HasMeta(npc, " + g + ".guardMeta)))\n";
    s += "\t\treturn true\n";
    s += "\tend\n";
    s += "\treturn false\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".PointInPoly(x, y, verts)\n";
    s += "\tlocal n = #verts\n";
    s += "\tif n < 6 then return false end\n";
    s += "\tlocal inside = false\n";
    s += "\tlocal j = n - 1\n";
    s += "\tfor i = 1, n - 1, 2 do\n";
    s += "\t\tlocal xi, yi = verts[i], verts[i + 1]\n";
    s += "\t\tlocal xj, yj = verts[j], verts[j + 1]\n";
    s += "\t\tif ((yi > y) ~= (yj > y)) and (x < (xj - xi) * (y - yi) / (yj - yi + 1e-12) + xi) then\n";
    s += "\t\t\tinside = not inside\n";
    s += "\t\tend\n";
    s += "\t\tj = i\n";
    s += "\tend\n";
    s += "\treturn inside\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".DistToPoly(x, y, verts)\n";
    s += "\tif " + g + ".PointInPoly(x, y, verts) then return 0.0 end\n";
    s += "\tlocal n = #verts\n";
    s += "\tlocal best = 1e18\n";
    s += "\tlocal j = n - 1\n";
    s += "\tfor i = 1, n - 1, 2 do\n";
    s += "\t\tlocal ax, ay = verts[j], verts[j + 1]\n";
    s += "\t\tlocal bx, by = verts[i], verts[i + 1]\n";
    s += "\t\tlocal dx, dy = bx - ax, by - ay\n";
    s += "\t\tlocal len2 = dx * dx + dy * dy\n";
    s += "\t\tlocal t = 0.0\n";
    s += "\t\tif len2 > 1e-12 then\n";
    s += "\t\t\tt = ((x - ax) * dx + (y - ay) * dy) / len2\n";
    s += "\t\t\tif t < 0.0 then t = 0.0 elseif t > 1.0 then t = 1.0 end\n";
    s += "\t\tend\n";
    s += "\t\tlocal px, py = ax + t * dx - x, ay + t * dy - y\n";
    s += "\t\tlocal d2 = px * px + py * py\n";
    s += "\t\tif d2 < best then best = d2 end\n";
    s += "\t\tj = i\n";
    s += "\tend\n";
    s += "\treturn math.sqrt(best)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SettlementAt(lvl, x, y, gateMargin)\n";
    s += "\tlocal polys = " + g + ".settlementPolys[lvl]\n";
    s += "\tif polys == nil or x == nil or y == nil then return \"\" end\n";
    s += "\tfor i = 1, #polys do\n";
    s += "\t\tif " + g + ".PointInPoly(x, y, polys[i].verts) then return polys[i].id end\n";
    s += "\tend\n";
    s += "\tlocal margin = tonumber(gateMargin) or 0\n";
    s += "\tif margin > 0 then\n";
    s += "\t\tlocal bestD = margin\n";
    s += "\t\tlocal bestId = \"\"\n";
    s += "\t\tfor i = 1, #polys do\n";
    s += "\t\t\tlocal d = " + g + ".DistToPoly(x, y, polys[i].verts)\n";
    s += "\t\t\tif d <= bestD then bestD = d; bestId = polys[i].id end\n";
    s += "\t\tend\n";
    s += "\t\treturn bestId\n";
    s += "\tend\n";
    s += "\treturn \"\"\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CurrentLevel(npc)\n";
    s += "\tlocal function norm(raw)\n";
    s += "\t\tif type(raw) ~= \"string\" or raw == \"\" then return \"\" end\n";
    s += "\t\tlocal lo = string.lower(raw)\n";
    s += "\t\tif string.find(lo, \"klaster\", 1, true) then return \"klaster\" end\n";
    s += "\t\tif string.find(lo, \"kutnohorsko\", 1, true) then return \"kutnohorsko\" end\n";
    s += "\t\tif string.find(lo, \"trosecko\", 1, true) then return \"trosecko\" end\n";
    s += "\t\treturn \"\"\n";
    s += "\tend\n";
    s += "\tlocal ov = norm(" + g + ".levelOverride)\n";
    s += "\tif ov ~= \"\" then return ov end\n";
    s += "\tfor _, fn in ipairs({\n";
    s += "\t\tfunction() return System.GetCurrentLevelName and System.GetCurrentLevelName() end,\n";
    s += "\t\tfunction() return Game and Game.GetLevelName and Game.GetLevelName() end,\n";
    s += "\t\tfunction() return CryAction and CryAction.GetLevelName and CryAction.GetLevelName() end,\n";
    s += "\t}) do\n";
    s += "\t\tlocal ok, raw = pcall(fn)\n";
    s += "\t\tif ok then local got = norm(raw); if got ~= \"\" then return got end end\n";
    s += "\tend\n";
    s += "\tif npc ~= nil then\n";
    s += "\t\tlocal lvlNames = { [1] = \"trosecko\", [2] = \"kutnohorsko\", [3] = \"klaster\" }\n";
    s += "\t\tlocal name = EntityUtils.GetName(npc)\n";
    s += "\t\tlocal le = name ~= nil and " + g + ".locateSouls[name] or nil\n";
    s += "\t\tif le ~= nil and le.singleLvl and lvlNames[le.lvl] ~= nil then return lvlNames[le.lvl] end\n";
    s += "\t\tlocal def = name ~= nil and " + g + ".guardSouls[name] or \"\"\n";
    s += "\t\tif def ~= \"\" then\n";
    s += "\t\t\tfor _, k in ipairs({\"klaster\", \"trosecko\", \"kutnohorsko\"}) do\n";
    s += "\t\t\t\tlocal ps = " + g + ".settlementPolys[k] or {}\n";
    s += "\t\t\t\tfor i = 1, #ps do if ps[i].id == def then return k end end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif " + g + ".cachedLevelSoul ~= nil and " + g + ".cachedLevelName ~= nil and System.GetEntityByName ~= nil then\n";
    s += "\t\t\tlocal okA, anch = pcall(System.GetEntityByName, " + g + ".cachedLevelSoul)\n";
    s += "\t\t\tif okA and anch ~= nil then return " + g + ".cachedLevelName end\n";
    s += "\t\t\t" + g + ".cachedLevelSoul = nil\n";
    s += "\t\t\t" + g + ".cachedLevelName = nil\n";
    s += "\t\tend\n";
    s += "\t\tif System.GetEntityByName ~= nil and type(" + g + ".storySouls) == \"table\" then\n";
    s += "\t\t\tfor i = 1, #" + g + ".storySouls do\n";
    s += "\t\t\t\tlocal sn = " + g + ".storySouls[i]\n";
    s += "\t\t\t\tlocal sle = " + g + ".locateSouls[sn]\n";
    s += "\t\t\t\tif sle ~= nil and sle.singleLvl and lvlNames[sle.lvl] ~= nil then\n";
    s += "\t\t\t\t\tlocal okS, se = pcall(System.GetEntityByName, sn)\n";
    s += "\t\t\t\t\tif okS and se ~= nil then\n";
    s += "\t\t\t\t\t\t" + g + ".cachedLevelSoul = sn\n";
    s += "\t\t\t\t\t\t" + g + ".cachedLevelName = lvlNames[sle.lvl]\n";
    s += "\t\t\t\t\t\treturn " + g + ".cachedLevelName\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tlocal nowL = (" + g + ".Now ~= nil and " + g + ".Now()) or 0\n";
    s += "\t\tif " + g + ".cachedLevelMissUntil ~= nil and nowL < " + g + ".cachedLevelMissUntil then\n";
    s += "\t\t\treturn \"kutnohorsko\"\n";
    s += "\t\tend\n";
    s += "\t\tif System.GetEntitiesInSphere ~= nil and npc.GetWorldPos ~= nil then\n";
    s += "\t\t\tlocal ok, ents = pcall(function() return System.GetEntitiesInSphere(npc:GetWorldPos(), 80.0) end)\n";
    s += "\t\t\tif ok and type(ents) == \"table\" then\n";
    s += "\t\t\t\tfor i = 1, #ents do\n";
    s += "\t\t\t\t\tlocal en = EntityUtils.GetName(ents[i])\n";
    s += "\t\t\t\t\tlocal near = en ~= nil and " + g + ".locateSouls[en] or nil\n";
    s += "\t\t\t\t\tif near ~= nil and near.singleLvl and lvlNames[near.lvl] ~= nil then\n";
    s += "\t\t\t\t\t\t" + g + ".cachedLevelSoul = en\n";
    s += "\t\t\t\t\t\t" + g + ".cachedLevelName = lvlNames[near.lvl]\n";
    s += "\t\t\t\t\t\treturn " + g + ".cachedLevelName\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\t\t" + g + ".cachedLevelMissUntil = nowL + 15.0\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\treturn \"kutnohorsko\"\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".GuardLocation(npc)\n";
    s += "\tif npc == nil then return \"\" end\n";
    s += "\tlocal name = EntityUtils.GetName(npc) or \"\"\n";
    s += "\tlocal lvl = " + g + ".CurrentLevel(npc)\n";
    s += "\tlocal ok, pos = pcall(function() return npc:GetWorldPos() end)\n";
    s += "\tif ok and type(pos) == \"table\" and type(pos.x) == \"number\" and type(pos.y) == \"number\" then\n";
    s += "\t\tlocal exact = " + g + ".SettlementAt(lvl, pos.x, pos.y, 0)\n";
    s += "\t\tif exact ~= \"\" then return exact end\n";
    s += "\t\tlocal gated = " + g + ".SettlementAt(lvl, pos.x, pos.y, 60)\n";
    s += "\t\tif gated ~= \"\" then return gated end\n";
    s += "\tend\n";
    s += "\treturn " + g + ".guardSouls[name] or \"\"\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".GrantHolder(npc)\n";
    s += "\tlocal raw = EntityUtils.GetName(npc)\n";
    s += "\tlocal name = " + g + ".SoulName(npc)\n";
    s += "\tif " + g + ".holderGranted[raw] then return false end\n";
    s += "\tlocal ids = " + g + ".questsBySoul[name]\n";
    s += "\tif ids == nil then return false end\n";
    s += "\t" + g + ".holderGranted[raw] = true\n";
    s += "\tlocal granted = false\n";
    s += "\tfor _, id in ipairs(ids) do\n";
    s += "\t\tlocal quest = " + g + ".quests[id]\n";
    s += "\t\tif quest ~= nil and quest.giver == name and quest.giverMeta ~= nil and quest.giverMeta ~= \"\"\n";
    s += "\t\t\t\tand not " + g + ".HasMeta(npc, quest.giverMeta)\n";
    s += "\t\t\t\tand npc.soul ~= nil and npc.soul.AddMetaRoleByName ~= nil then\n";
    s += "\t\t\t" + g + ".GrantName(npc, quest.giverMeta)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" giver role \" .. quest.giverMeta ..\n";
    s += "\t\t\t\t\" granted to \" .. name .. \" -> \" .. tostring(" + g + ".HasMeta(npc, quest.giverMeta)))\n";
    s += "\t\tend\n";
    s += "\t\tif quest ~= nil and quest.target == name and not " + g + ".HasMeta(npc, quest.holderMeta)\n";
    s += "\t\t\t\tand npc.soul ~= nil and npc.soul.AddMetaRoleByName ~= nil then\n";
    s += "\t\t\t" + g + ".GrantName(npc, quest.holderMeta)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" holder role \" .. quest.holderMeta ..\n";
    s += "\t\t\t\t\" granted to \" .. name .. \" -> \" .. tostring(" + g + ".HasMeta(npc, quest.holderMeta)))\n";
    s += "\t\t\tgranted = true\n";
    s += "\t\tend\n";
    // The one an ask's word is carried on to speaks through a role of their own, the same
    // way, for the one hand row that completes the errand.
    s += "\t\tif quest ~= nil and quest.onward == name and not " + g + ".HasMeta(npc, quest.onwardMeta)\n";
    s += "\t\t\t\tand npc.soul ~= nil and npc.soul.AddMetaRoleByName ~= nil then\n";
    s += "\t\t\t" + g + ".GrantName(npc, quest.onwardMeta)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" onward role \" .. quest.onwardMeta ..\n";
    s += "\t\t\t\t\" granted to \" .. name .. \" -> \" .. tostring(" + g + ".HasMeta(npc, quest.onwardMeta)))\n";
    s += "\t\t\tgranted = true\n";
    s += "\t\tend\n";
    // And the one with the argument, for their chapter and verse.
    s += "\t\tif quest ~= nil and quest.counsel == name and not " + g + ".HasMeta(npc, quest.counselMeta)\n";
    s += "\t\t\t\tand npc.soul ~= nil and npc.soul.AddMetaRoleByName ~= nil then\n";
    s += "\t\t\t" + g + ".GrantName(npc, quest.counselMeta)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" counsel role \" .. quest.counselMeta ..\n";
    s += "\t\t\t\t\" granted to \" .. name .. \" -> \" .. tostring(" + g + ".HasMeta(npc, quest.counselMeta)))\n";
    s += "\t\t\tgranted = true\n";
    s += "\t\tend\n";
    s += "\t\tif quest ~= nil and quest.alt == name and quest.altMeta ~= nil and not " + g + ".HasMeta(npc, quest.altMeta)\n";
    s += "\t\t\t\tand npc.soul ~= nil and npc.soul.AddMetaRoleByName ~= nil then\n";
    s += "\t\t\t" + g + ".GrantName(npc, quest.altMeta)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" alt role \" .. quest.altMeta ..\n";
    s += "\t\t\t\t\" granted to \" .. name .. \" -> \" .. tostring(" + g + ".HasMeta(npc, quest.altMeta)))\n";
    s += "\t\t\tgranted = true\n";
    s += "\t\tend\n";
    s += "\t\tif quest ~= nil and quest.yara == name and quest.yaraMeta ~= nil and not " + g + ".HasMeta(npc, quest.yaraMeta)\n";
    s += "\t\t\t\tand npc.soul ~= nil and npc.soul.AddMetaRoleByName ~= nil then\n";
    s += "\t\t\t" + g + ".GrantName(npc, quest.yaraMeta)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" yara role \" .. quest.yaraMeta ..\n";
    s += "\t\t\t\t\" granted to \" .. name .. \" -> \" .. tostring(" + g + ".HasMeta(npc, quest.yaraMeta)))\n";
    s += "\t\t\tgranted = true\n";
    s += "\t\tend\n";
    // And a duel's man, for the word he turns on Henry with as he lands (emit_taunt_dialogue).
    s += "\t\tif quest ~= nil and quest.tauntMeta ~= nil and quest.target == name and not " + g + ".HasMeta(npc, quest.tauntMeta)\n";
    s += "\t\t\t\tand npc.soul ~= nil and npc.soul.AddMetaRoleByName ~= nil then\n";
    s += "\t\t\t" + g + ".GrantName(npc, quest.tauntMeta)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" taunt role \" .. quest.tauntMeta ..\n";
    s += "\t\t\t\t\" granted to \" .. name .. \" -> \" .. tostring(" + g + ".HasMeta(npc, quest.tauntMeta)))\n";
    s += "\t\t\tgranted = true\n";
    s += "\t\tend\n";
    // And the one who can let Henry in, for her door, her key and her way out.
    s += "\t\tif quest ~= nil and quest.helper == name and not " + g + ".HasMeta(npc, quest.helperMeta)\n";
    s += "\t\t\t\tand npc.soul ~= nil and npc.soul.AddMetaRoleByName ~= nil then\n";
    s += "\t\t\t" + g + ".GrantName(npc, quest.helperMeta)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" helper role \" .. quest.helperMeta ..\n";
    s += "\t\t\t\t\" granted to \" .. name .. \" -> \" .. tostring(" + g + ".HasMeta(npc, quest.helperMeta)))\n";
    s += "\t\t\tgranted = true\n";
    s += "\t\tend\n";
    s += "\t\tif quest ~= nil and quest.clues ~= nil and npc.soul ~= nil and npc.soul.AddMetaRoleByName ~= nil then\n";
    s += "\t\t\tfor _, c in ipairs(quest.clues) do\n";
    s += "\t\t\t\tif c.soul == name and c.meta ~= nil and not " + g + ".HasMeta(npc, c.meta) then\n";
    s += "\t\t\t\t\t" + g + ".GrantName(npc, c.meta)\n";
    s += "\t\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" clue role \" .. c.meta ..\n";
    s += "\t\t\t\t\t\t\" granted to \" .. name .. \" -> \" .. tostring(" + g + ".HasMeta(npc, c.meta)))\n";
    s += "\t\t\t\t\tgranted = true\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\treturn granted\n";
    s += "end\n";
    s += "\n";
    // The same for the one who can let Henry in, at the naming.
    s += "function " + g + ".GrantHelperByName(quest)\n";
    s += "\tif quest.helper == nil or quest.helper == \"\" then return end\n";
    s += "\tlocal soul = nil\n";
    s += "\tpcall(function() soul = System.GetEntityByName(quest.helper) end)\n";
    s += "\tif soul == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest helper \" .. quest.helper .. \" not loaded, role waits for sight\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tpcall(function() " + g + ".GrantHolder(soul) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".GrantAltByName(quest)\n";
    s += "\tif quest.alt == nil or quest.alt == \"\" then return end\n";
    s += "\tlocal soul = nil\n";
    s += "\tpcall(function() soul = System.GetEntityByName(quest.alt) end)\n";
    s += "\tif soul == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest alt \" .. quest.alt .. \" not loaded, role waits for sight\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tpcall(function() " + g + ".GrantHolder(soul) end)\n";
    s += "end\n";
    s += "\n";
    // The same for the one an ask's word is carried on to, at the `onward` beat.
    s += "function " + g + ".GrantOnwardByName(quest)\n";
    s += "\tif quest.onward == nil or quest.onward == \"\" then return end\n";
    s += "\tlocal soul = nil\n";
    s += "\tpcall(function() soul = System.GetEntityByName(quest.onward) end)\n";
    s += "\tif soul == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest onward \" .. quest.onward .. \" not loaded, role waits for sight\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tpcall(function() " + g + ".GrantHolder(soul) end)\n";
    s += "end\n";
    s += "\n";
    // The same grant at the moment the errand is taken up, by name, so the holder has
    // their role while the player is still walking over and the engine has all that
    // time to notice. On-sight granting alone left the grant and the first look at the
    // menu on the same frame. Quiet when the holder is not loaded: the on-sight grant
    // still covers them, and by then the errand has usually been accepted for a while.
    s += "function " + g + ".GrantHolderByName(quest)\n";
    s += "\tlocal holder = nil\n";
    s += "\tpcall(function() holder = System.GetEntityByName(quest.target) end)\n";
    s += "\tif holder == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest holder \" .. quest.target .. \" not loaded, role waits for sight\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tpcall(function() " + g + ".GrantHolder(holder) end)\n";
    s += "end\n";
    s += "\n";
    // After a load, the same by name for every errand under way, from the watch's first
    // ticks in the new world. A metarole granted at run time is not written into the save,
    // so the holder of a letter accepted before the save comes back without his menu's
    // role; granted on sight alone, it lands on the frame Henry looks at him, and the
    // engine's CanTalk has not caught up by the time he presses Talk -- the mod's own
    // conversation opens instead, where the receiver has no hand-in (bugs.txt 21 Nov 2026:
    // Father Adam after an autosave). Tried for regrantTicks ticks, since a soul across
    // town may not be streamed in on the first; GrantHolder's memo keeps each grant to one.
    // Every soul with a role in the quest: the holder, the one the word goes on to, the
    // one who lets Henry in, and the one with the chapter and verse.
    s += g + ".regrantTicks = " + std::to_string(kRegrantTicks) + "\n";
    s += g + ".regrantLeft = 0\n";
    s += "function " + g + ".RegrantRoles()\n";
    s += "\tif " + g + ".regrantLeft <= 0 then return end\n";
    s += "\t" + g + ".regrantLeft = " + g + ".regrantLeft - 1\n";
    s += "\tpcall(" + g + ".QuestFlags)\n";
    s += "\tlocal quests = (" + g + ".state or {}).quests or {}\n";
    s += "\tfor id, q in pairs(" + g + ".quests) do\n";
    s += "\t\tlocal f = quests[id] or {}\n";
    s += "\t\tlocal isOpen = (f.accepted == true) and (not f.done)\n";
    s += "\t\tlocal offerable = " + g + ".QuestOfferable(id)\n";
    s += "\t\tif isOpen or offerable then\n";
    s += "\t\t\tlocal names = isOpen and { q.giver, q.target, q.onward, q.helper, q.counsel, q.alt } or { q.giver }\n";
    s += "\t\t\tif isOpen and q.clues ~= nil then\n";
    s += "\t\t\t\tfor _, c in ipairs(q.clues) do names[#names + 1] = c.soul end\n";
    s += "\t\t\tend\n";
    s += "\t\t\tfor _, name in ipairs(names) do\n";
    s += "\t\t\t\tif name ~= nil and name ~= \"\" and not " + g + ".holderGranted[name] then\n";
    s += "\t\t\t\t\tlocal soul = nil\n";
    s += "\t\t\t\t\tpcall(function() soul = System.GetEntityByName(name) end)\n";
    s += "\t\t\t\t\tif soul ~= nil then pcall(function() " + g + ".GrantHolder(soul) end) end\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p ~= nil and p.GetWorldPos ~= nil and System.GetEntitiesInSphere ~= nil then\n";
    s += "\t\tlocal ok, ents = pcall(function() return System.GetEntitiesInSphere(p:GetWorldPos(), 40.0) end)\n";
    s += "\t\tif ok and type(ents) == \"table\" then\n";
    s += "\t\t\tlocal alive = " + g + ".RefreshAppAlive()\n";
    s += "\t\t\tfor i = 1, #ents do\n";
    s += "\t\t\t\tlocal e = ents[i]\n";
    s += "\t\t\t\tpcall(function() " + g + ".GrantHolder(e) end)\n";
    s += "\t\t\t\tif alive then pcall(function() " + g + ".GrantGuard(e, false) end) end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Named in the ExitScript of the holder menu's winning branches, so it runs once the
    // holder has said their piece and the port has fired. how is which branch won --
    // persuade, threaten or pay -- and pay is the one with money in it. The holder is
    // found by name rather than taken from the conversation, since there is no
    // conversation: this is the game's own dialogue, and Moonshine.npc is whoever was
    // last talked to by the other road.
    // Named in the ExitScript of a holder sequence that moves nothing -- the door (the menu
    // is about to be drawn), a check taken (`row persuade`), a check lost (`refused
    // threaten`), an early visit, the way out -- and called from the functions below for
    // the rows that do move something. A sync point: the runner reads the stage off the
    // log, or off holderStage from inside the game, where it used to count seconds.
    s += "function " + g + ".QuestStage(id, what)\n";
    s += "\t" + g + ".holderStage = { id = tostring(id), what = tostring(what), n = (" + g + ".holderStage and " + g + ".holderStage.n or 0) + 1 }\n";
    s += "\t" + g + ".Log(\"BRIDGE quest stage \" .. tostring(id) .. \" \" .. tostring(what))\n";
    // The street's Talk closing on the holder's turn (the followed sequence's exit script):
    // Henry's own word on the night (FollowOver).
    // And the row noted (followed_said), as when the mod says it itself: the global
    // down, so a press of Talk on him after it is his day's menu and not the row again.
    s += "\tif tostring(what) == \"open followed\" then\n";
    s += "\t\tpcall(" + g + ".StateQuest, tostring(id), \"followed_said\")\n";
    s += "\t\tpcall(" + g + ".FollowOver, tostring(id))\n";
    s += "\tend\n";
    // A check lost on the one asked's menu (the `refused <row>` stage): where the turn is
    // written (npcdb.hpp holder_turn), the store notes it and the menu's global goes up at
    // once, so the turn and the giving up are on the menu as it is drawn again.
    // The door's dark global (npcdb.hpp has_door_go): the hour read again as the holder's
    // Talk opens, so the rows after the duel's yes offer the carry or the wait for the hour
    // it is now, not the hour the flags were last synced at.
    s += "\tif tostring(what) == \"open\" then pcall(" + g + ".QuestDark, tostring(id)) end\n";
    s += "\tif string.sub(tostring(what), 1, 8) == \"refused \" or tostring(what) == \"sp_persuade_no\" or tostring(what) == \"sp_threaten_no\" then\n";
    s += "\t\tpcall(" + g + ".StateQuest, tostring(id), \"check_failed\")\n";
    s += "\tend\n";
    s += "\tif string.sub(tostring(what), 1, 8) == \"refused \" then\n";
    s += "\t\tlocal q = " + g + ".quests[tostring(id)]\n";
    s += "\t\tif q ~= nil and q.refusedVar ~= nil then\n";
    s += "\t\t\tpcall(" + g + ".StateQuest, tostring(id), \"refused\")\n";
    s += "\t\t\tpcall(function() Variables.SetGlobal(q.refusedVar, 1) end)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QuestHolderGave(id, how)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" gave \" .. tostring(how))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".QuestStage(id, \"won \" .. tostring(how))\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" handover -- \" .. quest.name .. \" (\" .. tostring(how) .. \")\")\n";
    // The branch, as the journal names it, kept for the complete beat. brokered is two
    // endings: the giver gave his word (the app's apologise directive is in the store),
    // or Henry said he did.
    // An ambush's truth row is its handover with nothing in hand and no how of its own:
    // told as it was is the plain completion.
    // An exposure's row: the holder caught and the thing given up for silence (exposed); the
    // bedside's blackmail won is the thing and coin (exposed_paid), lost the thing alone.
    s += "\tlocal hows = { persuade = \"persuaded\", threaten = \"threatened\", pay = \"paid\", nested = \"nested\",\n";
    s += "\t\texpose = \"exposed\", blackmail = \"exposed_paid\", blackmail_no = \"exposed\", learned = \"persuaded\" }\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif how == \"brokered\" then f.how = f.apologised and \"brokered\" or \"lied\"\n";
    s += "\telse f.how = hows[how] end\n";
    s += "\t" + g + ".state.quests[id] = f\n";
    s += "\tif f.how ~= nil then " + g + ".Log(\"BRIDGE quest \" .. id .. \" won by \" .. f.how) end\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"handover\")\n";
    // An ask with a fall: the yes is the morning's meeting arranged (StateQuest), nothing
    // paid -- the coin was for the bailiff's morning, which never comes -- and the watch
    // armed for the fall.
    s += "\tif quest.fall then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" the morning's meeting arranged at the yes; nothing paid yet\")\n";
    s += "\t\t" + g + ".WatchArm(\"arrange\")\n";
    s += "\tend\n";
    s += "\tlocal holder = nil\n";
    s += "\tpcall(function() holder = System.GetEntityByName(quest.target) end)\n";
    s += "\tif holder == nil then\n";
    s += "\t\t" + g + ".Log(\"  holder \" .. quest.target .. \" not found, the item will be made\")\n";
    s += "\tend\n";
    // Bribe accepted on a stakeout confrontation or inspect confrontation: the holder pays Henry for silence.
    s += "\tif how == \"confront_bribe\" then\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"bribed\")\n";
    s += "\t\t" + g + ".PayMoney(15, \"confront bribe accepted\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif how == \"watch\" and quest.stakeout ~= nil then\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"watch\")\n";
    s += "\t\t" + g + ".CellarAndrewExit(id, \"watch\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif how == \"bribe\" and quest.stakeout ~= nil and (quest.stakeout.bribe or 0) > 0 then\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"bribed\")\n";
    s += "\t\t" + g + ".PayMoney(quest.stakeout.bribe, \"bribe accepted\")\n";
    s += "\t\t" + g + ".CellarAndrewExit(id, \"walk_out\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif how == \"report\" and quest.stakeout ~= nil then\n";
    s += "\t\t" + g + ".CellarAndrewExit(id, \"walk_out\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif how == \"pay\" and quest.pay > 0 then\n";
    // Shops.DoMoneyTransaction is what the shipped menus pay a horse trader or a teacher
    // with: the receiving soul, the amount in decigroschen (hence the ten), and whether
    // to play a farewell bark. ShowItemsTransfer is the "-25 Groschen" notice.
    s += "\t\tlocal ok, err = pcall(function()\n";
    s += "\t\t\tShops.DoMoneyTransaction(holder.id, quest.pay * 10, 0)\n";
    s += "\t\t\tGame.ShowItemsTransfer(ItemUtils.itemIDs.money, -quest.pay * 10)\n";
    s += "\t\tend)\n";
    s += "\t\tif ok then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest paid \" .. quest.pay .. \" groschen to the holder\")\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest payment raised \" .. tostring(err))\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // A buy's price has a second part: the giver's thing goes to the holder with the money
    // (moved; deleted if the move is refused, so the terms are met either way).
    s += "\tif how == \"pay\" and quest.kind == \"buy\" and quest.carry ~= nil and quest.carry ~= \"\" then\n";
    s += "\t\tlocal p = " + g + ".Player()\n";
    s += "\t\tlocal moved = holder ~= nil and " + g + ".MoveOne(p, holder, quest.carry) or 0\n";
    s += "\t\tif moved < 1 then\n";
    s += "\t\t\tpcall(function() p.inventory:DeleteItemOfClass(quest.carry, 1) end)\n";
    s += "\t\t\tpcall(function() Game.ShowItemsTransfer(quest.carry, -1) end)\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest gave the \" .. tostring(quest.carryName) .. \" to the holder, moved \" .. moved\n";
    s += "\t\t\t.. \", have=\" .. " + g + ".Count(p, quest.carry))\n";
    s += "\t\tpcall(" + g + ".QuestFlags)\n";
    s += "\tend\n";
    // An ask's gift (Emmeram's fox-fur hat and gloves) is not made here: the winning branch
    // goes on to a menu of two, and QuestGift below has the taking or the refusing.
    // Nothing to hand over on a beat: the man's word is the whole of it. Nor on an ambush's
    // truth: the way is spoken, and the false directions stay where they are.
    s += "\tif quest.item ~= \"\" and quest.kind ~= \"ambush\" then " + g + ".Handover(quest, holder) end\n";
    // The bedside's blackmail won: his coin for Henry's silence, over the thing. Made in
    // Henry's purse as a reward is (PayMoney) rather than moved out of his: a priest's
    // pockets in the data hold nothing like it, and the shipped money transaction only runs
    // the other way.
    s += "\tif how == \"blackmail\" and (quest.blackmail or 0) > 0 then\n";
    s += "\t\t" + g + ".PayMoney(quest.blackmail, \"blackmail paid\")\n";
    s += "\tend\n";
    if (true) {
        // When a holder with `routine_gone_target` concedes (e.g. Blind Pride's Benesh Bell
        // heading to Bylany), stand him up as soon as the dialogue closes and run him toward
        // his destination for 90 s before handing back to the scheduler's `goneLink`.
        s += "\tif quest.gonePos ~= nil and holder ~= nil then\n";
        s += "\t\t" + g + ".GoneSprint(id, quest.target, quest.gonePos)\n";
        s += "\tend\n";
    }
    s += "end\n";
    s += "\n";
    s += "function " + g + ".GoneSprint(id, targetName, gonePos)\n";
    s += "\tif targetName == nil or gonePos == nil then return end\n";
    s += "\tlocal tries = 0\n";
    s += "\tlocal function launch()\n";
    s += "\t\ttries = tries + 1\n";
    s += "\t\tif tries > 120 then return end\n";
    s += "\t\tlocal twin = nil\n";
    s += "\t\tpcall(function() twin = System.GetEntityByName(\"DialogTwin_\" .. targetName) end)\n";
    s += "\t\tif " + g + ".InDialog() or twin ~= nil then\n";
    s += "\t\t\tpcall(function() Script.SetTimer(150, launch) end)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tlocal ent = nil\n";
    s += "\t\tpcall(function() ent = System.GetEntityByName(targetName) end)\n";
    s += "\t\tif ent == nil or (ent.actor ~= nil and ent.actor:IsDead()) then return end\n";
    s += "\t\tlocal ep = ent:GetWorldPos()\n";
    s += "\t\tlocal gx, gy = gonePos[1], gonePos[2]\n";
    s += "\t\tlocal gz = " + g + ".Ground(gx, gy, ep and ep.z or 60)\n";
    s += "\t\tlocal function release()\n";
    s += "\t\t\tpcall(function() " + g + ".NpcOrderCancel(ent) end)\n";
    s += "\t\tend\n";
    s += "\t\tlocal function runShort()\n";
    s += "\t\t\tif ep == nil then return end\n";
    s += "\t\t\tlocal dx, dy = gx - ep.x, gy - ep.y\n";
    s += "\t\t\tlocal dist = math.sqrt(dx * dx + dy * dy)\n";
    s += "\t\t\tif dist < 5 then return end\n";
    s += "\t\t\tlocal step = math.min(120.0, dist)\n";
    s += "\t\t\tlocal tx, ty = ep.x + dx / dist * step, ep.y + dy / dist * step\n";
    s += "\t\t\tlocal tz = " + g + ".Ground(tx, ty, ep.z)\n";
    s += "\t\t\tpcall(function() " + g + ".NpcRunTo(ent, { x = tx, y = ty, z = tz }, { speed = \"Run\", unstance = true, stopDist = 3.0 }) end)\n";
    s += "\t\t\tpcall(function() Script.SetTimer(90000, release) end)\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(id) .. \" gone sprint: \" .. tostring(targetName) .. \" -> \" .. tostring(gx) .. \",\" .. tostring(gy))\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\t" + g + ".NpcRunTo(ent, { x = gx, y = gy, z = gz }, {\n";
    s += "\t\t\t\tspeed = \"Run\", unstance = true, stopDist = 3.0,\n";
    s += "\t\t\t\tonFailed = runShort,\n";
    s += "\t\t\t})\n";
    s += "\t\tend)\n";
    s += "\t\tpcall(function() Script.SetTimer(90000, release) end)\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(150, launch) end)\n";
    s += "end\n";
    // the parish to hear where its priest sleeps. The store notes it (denounced; the letter
    // d, and the how, since the giver's report is the only complete left to this errand);
    // the port on the same row writes the journal. The thing stays where it is.
    s += "function " + g + ".QuestDenounced(id)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" denounced\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".QuestStage(id, \"denounced\")\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" denounced -- \" .. quest.name)\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"denounced\")\n";
    s += "end\n";
    s += "\n";
    // Named in the ExitScript of an unyielding holder's two rows (In the Stocks' sacristan):
    // the refusal is the only answer, Henry is shown the door, and the store notes it
    // (rebuffed; the letter n) for the app's giver, who sends him at the chest anyway and
    // names the one who can let him in. The port on the same row writes the journal.
    s += "function " + g + ".QuestRebuffed(id, row)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" rebuffed \" .. tostring(row))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".QuestStage(id, \"rebuffed \" .. tostring(row))\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" rebuffed on \" .. tostring(row) .. \" -- \" .. quest.name)\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"rebuffed\")\n";
    s += "end\n";
    s += "\n";
    // Named in the ExitScript of the unyielding holder's duel_yes row (npcdb.hpp
    // duel_quest_id; bugs.txt 23 Nov 2026): the duel the holder offered at his door, taken
    // up on the spot. The duel quest is accepted as the app's accept would have it
    // (QuestCommand with the row's own port fired, so no beat is queued: the duel's graph
    // hears it through the door token, which sets it Active with its journal entry and its
    // marker), and the store notes the way in (door; the letter D). The threat row itself
    // has already done the refusal's work (QuestRebuffed, the rebuffed port).
    // The door's dark global (npcdb.hpp has_door_go; bugs.txt 23 Nov 2026): 1 while the
    // hour is in the duel's carrying hours, read by the rows after the yes at the door --
    // the carry now, or the wait for dark with him.
    s += "function " + g + ".QuestDark(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil or q.doorDarkVar == nil or q.doorHours == nil then return end\n";
    s += "\tpcall(function() Variables.SetGlobal(q.doorDarkVar, " + g + ".HourIn(q.doorHours) and 1 or 0) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QuestDoorDuel(id, duelId)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tlocal duel = " + g + ".quests[duelId]\n";
    s += "\tif quest == nil or duel == nil or duel.doorAccept == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" door duel \" .. tostring(duelId))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal f = " + g + ".state.quests[duelId] or {}\n";
    s += "\tif f.accepted or f.done then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. duelId .. \" door duel already taken up\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".QuestStage(id, \"door duel \" .. duelId)\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. duelId .. \" taken up at the door of \" .. id .. \" -- \" .. duel.name)\n";
    s += "\t" + g + ".QuestCommand(duelId, \"accept\", true)\n";
    s += "\tpcall(" + g + ".StateQuest, duelId, \"door\")\n";
    s += "\t" + g + ".Token(duel, duel.doorAccept)\n";
    s += "end\n";
    s += "\n";
    // Named in the ExitScript of the helper menu's two winning rows. 'door': her price in
    // groschen goes to her (the holder's fee's own call), and the store notes she has let
    // Henry in (letin; the letter i) -- the port on the row opens the house. 'key': her
    // price goes to her, the chest's key is made in Henry's pocket (GiveClass, as a letter
    // is), and the store notes it (keyed; q).
    s += "function " + g + ".QuestHelper(id, what)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil or quest.helper == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" helper \" .. tostring(what))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".QuestStage(id, \"helper \" .. tostring(what))\n";
    // 'scared' (the threat row won): the door for nothing, and the store told it was fear.
    s += "\tlocal price = (what == \"key\") and (quest.keyPrice or 0) or (what == \"door\") and (quest.doorPrice or 0) or 0\n";
    s += "\tlocal helper = nil\n";
    s += "\tpcall(function() helper = System.GetEntityByName(quest.helper) end)\n";
    s += "\tif price > 0 then\n";
    s += "\t\tlocal ok, err = pcall(function()\n";
    s += "\t\t\tif helper ~= nil then Shops.DoMoneyTransaction(helper.id, price * 10, 0)\n";
    s += "\t\t\telse " + g + ".Player().inventory:DeleteItemOfClass(ItemUtils.itemIDs.money, price * 10) end\n";
    s += "\t\t\tGame.ShowItemsTransfer(ItemUtils.itemIDs.money, -price * 10)\n";
    s += "\t\tend)\n";
    s += "\t\tif ok then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" paid \" .. price .. \" groschen to \" .. tostring(quest.helperName) .. \" for the \" .. tostring(what))\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" helper payment raised \" .. tostring(err))\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif what == \"key\" and quest.keyClass ~= nil then\n";
    s += "\t\t" + g + ".GiveClass(quest.keyClass, 1, \"the key to \" .. quest.target .. \"'s chest\")\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"keyed\")\n";
    s += "\telseif what == \"door\" then\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"letin\")\n";
    s += "\telseif what == \"scared\" then\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"scared\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Named in the ExitScript of the counsel menu's ask row (Blind Pride's Brother Thomas
    // giving Henry chapter and verse): the store's counselled (letter C), which QuestFlags
    // writes to the quest's counsel global for the holder menu's learned row.
    // `heard`: every part of the answer was listened to (the last part's row; the graph's
    // heard port pays the Scholarship), or Henry left early (bugs.txt 19 Nov 2026). Either
    // way the notes are his: the Document made in his pocket, once -- a second asking is
    // no second copy.
    s += "function " + g + ".QuestCounsel(id, heard)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil or quest.counsel == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" counsel\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".QuestStage(id, heard == false and \"counselled early\" or \"counselled\")\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" counselled by \" .. tostring(quest.counselName) .. \" -- \" .. quest.name\n";
    s += "\t\t.. (heard == false and \" (left before the end)\" or (heard == true and \" (heard out)\" or \"\")))\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"counselled\")\n";
    s += "\tif quest.counselNotes ~= nil then\n";
    s += "\t\tlocal p = " + g + ".Player()\n";
    s += "\t\tif p ~= nil and p.inventory ~= nil and " + g + ".Count(p, quest.counselNotes) <= 0 then\n";
    s += "\t\t\tlocal ok, err = pcall(function() p.inventory:CreateItem(quest.counselNotes, 100, 1) end)\n";
    s += "\t\t\tif ok then " + g + ".Log(\"BRIDGE quest \" .. id .. \" counsel notes given, have=\" .. " + g + ".Count(p, quest.counselNotes))\n";
    s += "\t\t\telse " + g + ".Log(\"BRIDGE quest \" .. id .. \" counsel notes could not be made: \" .. tostring(err)) end\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Whether Henry can give chapter and verse (the disputation, npcdb.hpp DebateStage): the
    // counsel asked, or his Scholarship at the quest's bar. Read off the player's soul each
    // time, so a book read since counts.
    s += "function " + g + ".Versed(id)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\tif f.counselled then return true end\n";
    s += "\tif quest == nil or quest.debateSkill == nil then return false end\n";
    s += "\tlocal level = 0\n";
    s += "\tpcall(function() level = " + g + ".Player().soul:GetSkillLevel(\"scholarship\") or 0 end)\n";
    s += "\treturn type(level) == \"number\" and level >= quest.debateSkill\n";
    s += "end\n";
    s += "\n";
    // Named in the ExitScript of a disputation stage's sound answer, before the engine
    // picks between the holder's concession and his sound_no: the versed global written for
    // that pick, and, versed, the stage counted won (the store's debate, the debate global),
    // so the GoTo that follows the concession opens the next stage, and a later talk does.
    s += "function " + g + ".QuestDebateSound(id, k)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil or quest.debateVar == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" debate\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal versed = " + g + ".Versed(id)\n";
    s += "\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\tlocal level = -1\n";
    s += "\tpcall(function() level = " + g + ".Player().soul:GetSkillLevel(\"scholarship\") or -1 end)\n";
    s += "\t" + g + ".QuestStage(id, \"debate \" .. tostring(k) .. (versed and \" won\" or \" unversed\"))\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" debate \" .. tostring(k) .. \" sound: versed=\" .. tostring(versed) ..\n";
    s += "\t\t\" counselled=\" .. tostring(f.counselled == true) .. \" scholarship=\" .. tostring(level) .. \" of \" .. tostring(quest.debateSkill))\n";
    s += "\tif versed then pcall(" + g + ".StateQuest, id, \"debate_\" .. tostring(k)) end\n";
    s += "\tpcall(function() Variables.SetGlobal(quest.versedVar, versed and 1 or 0) end)\n";
    s += "\tpcall(" + g + ".QuestFlags)\n";
    s += "end\n";
    s += "\n";
    // Named in the ExitScript of the two rows under an ask's winning branch when the ask
    // has a bribe in it (gift_classes). 'took': the classes are made in Henry's pocket, one
    // at a time as any other thing is (GiveClass; they are Armor rows the mod ships as static
    // assets), and his to keep whatever he then tells the giver. 'refused': the holder's
    // answer is a bucket of guts -- every stitch Henry has on is fouled (AddDirt is the
    // engine's own dirt on all equipped items, AddBlood the stain of it) and he carries the
    // mod's Smelly debuff (smellyBuff, a day of the world's clock, charisma down), to the
    // sound of it landing. Either way the store keeps which (gift_took /
    // gift_refused; the letters t and f), so the giver's conversation can know.
    s += "function " + g + ".QuestGift(id, how)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" gift \" .. tostring(how))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".QuestStage(id, \"gift \" .. tostring(how))\n";
    s += "\tif how == \"took\" then\n";
    s += "\t\tif quest.gift ~= nil then\n";
    s += "\t\t\tfor _, class in ipairs(quest.gift) do " + g + ".GiveClass(class, 1, \"gift\") end\n";
    s += "\t\tend\n";
    s += "\t\tif (quest.hushBribe or 0) > 0 then\n";
    s += "\t\t\t" + g + ".PayMoney(quest.hushBribe, \"hush bribe accepted\")\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" gift took\")\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"gift_took\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif quest.gift == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" hush bribe refused\")\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"gift_refused\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal dirtied, err = pcall(function()\n";
    s += "\t\tp.actor:AddDirt(1)\n";
    s += "\t\tp.actor:AddBlood(0.5)\n";
    s += "\tend)\n";
    s += "\tif not dirtied then " + g + ".Log(\"  AddDirt raised \" .. tostring(err)) end\n";
    s += "\tlocal buffed, inst = pcall(function() return p.soul:AddBuff(" + g + ".smellyBuff) end)\n";
    s += "\tif not buffed then " + g + ".Log(\"  AddBuff raised \" .. tostring(inst)) end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" gift refused -- a bucket of guts, dirtied=\" .. tostring(dirtied)\n";
    s += "\t\t.. \" smelly=\" .. tostring(buffed and inst ~= nil))\n";
    // The sound of it, on Henry himself: the wet slap of the stuff landing and the slop
    // after. No line on the screen (noted 5 Oct 2026: it read as debug text); the Smelly
    // buff's own name and description in the stats say what happened and for how long.
    s += "\t" + g + ".Sound(p, \"" + std::string(kGutsSlapSound) + "\")\n";
    s += "\t" + g + ".Sound(p, \"" + std::string(kGutsSlopSound) + "\")\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"gift_refused\")\n";
    s += "end\n";
    s += "\n";
    // Named in the ExitScript of each of a mind target's visit rows, once the words are
    // said and the port has fired: the store counts the visit and takes the clock, and the
    // globals move on so the next row is the one on offer when its time comes.
    s += "function " + g + ".QuestChecked(id)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" checked\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"checked\")\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\t" + g + ".QuestStage(id, \"check \" .. tostring(f.checks))\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" checked \" .. tostring(f.checks) .. \" of \" .. tostring(quest.count) .. \" -- \" .. quest.name)\n";
    s += "\tif " + g + ".mindDue ~= nil then " + g + ".mindDue[id] = nil end\n";
    s += "\tpcall(" + g + ".QuestFlags)\n";
    s += "\tif (f.checks or 0) >= (quest.count or 1) then pcall(" + g + ".StateQuest, id, \"handover\") end\n";
    s += "end\n";
    s += "\n";
    // Named in the ExitScript of a dispute holder's broker row. Nothing moves; the store
    // learns Henry has offered to carry the grievance, which puts the apology on the
    // giver's menu (the app reads the b flag off the dump) and the brokered row on the
    // holder's (QuestFlags writes the global).
    s += "function " + g + ".QuestBroker(id)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" broker\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".QuestStage(id, \"row broker\")\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" broker -- \" .. quest.name)\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"broker\")\n";
    s += "end\n";
    s += "\n";
    // A deliver's letter, made in the player's pocket the moment the writer's errand is
    // taken up: inventory:CreateItem(class, health, amount), as the reward's money is
    // made, and the game's own "received" notice.
    s += "function " + g + ".GiveLetter(quest) " + g + ".GiveThing(quest, 1) end\n";
    s += "\n";
    // The same for a leave's or a return's thing, count of them (a return's grave goods are
    // two or three pieces).
    s += "function " + g + ".GiveThing(quest, count) " + g + ".GiveClass(quest.item, count, \"thing\") end\n";
    s += "\n";
    // Any class, count of them, by name for the log: a buy's carried thing at accept, an
    // ambush's directions on the first stage of its menu.
    // `again` true makes it whether or not he has one: a reward is his pay, not a token
    // the errand looks for in his pocket.
    s += "function " + g + ".GiveClass(class, count, label, again)\n";
    s += "\tif class == nil or class == \"\" then return end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif not again and " + g + ".Count(p, class) > 0 then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(label) .. \" already in the player's pocket\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // One call per piece: CreateItem's amount is a stack, and a custom MiscItem that does
    // not stack (the grave goods, three of them) came out as one when asked for three in
    // one call (return_probe, 1 Oct).
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tfor _ = 1, count do p.inventory:CreateItem(class, 100, 1) end\n";
    s += "\t\tGame.ShowItemsTransfer(class, count)\n";
    s += "\tend)\n";
    s += "\tif ok then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(label) .. \" given, have=\" .. " + g + ".Count(p, class))\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(label) .. \" could not be made: \" .. tostring(err))\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Named in the ExitScript of an ambush target's first row, once the false way is given
    // and the port has fired: the directions go into Henry's pocket as a Document, the store
    // learns it (directed), and the stage global moves on so the early row is the one on
    // offer until the trap is sprung. The Watch is armed here too, in case the errand was
    // accepted in a world the watch has since lost.
    s += "function " + g + ".QuestDirected(id)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" directed\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".QuestStage(id, \"directed\")\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" directed -- \" .. quest.name)\n";
    s += "\t" + g + ".GiveClass(quest.item, 1, \"directions\")\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"directed\")\n";
    s += "\t" + g + ".WatchArm(\"directed\")\n";
    s += "end\n";
    s += "\n";
    // Named in the ExitScript of the receiver's hand row: the letter goes from Henry's
    // pocket to the receiver's, and the store learns it was delivered, which is what the
    // writer's report row completes on. A player who has no letter to give (sold it,
    // lost it to a guard) still hands over nothing and is still believed by the game's
    // menu, which had no way to check; the log says so.
    // `how` is the interrogation's answer where the receiver asked one (the tell_* rows:
    // truth, pinned, covered, fibbed, evaded, caught) and nil from a plain hand row; the store keeps
    // it as the handover's how, which the giver's report then completes on (complete_<how>
    // where the journal has the line) and the app reads for the giver's answer.
    s += "function " + g + ".QuestBribedDeliver(id)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil then return end\n";
    s += "\t" + g + ".QuestStage(id, \"deliver_bribed\")\n";
    s += "\tif (quest.deliverBribe or 0) > 0 then\n";
    s += "\t\t" + g + ".PayMoney(quest.deliverBribe, \"deliver bribe accepted\")\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"deliver_bribed\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QuestAltPaid(id)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil then return end\n";
    s += "\t" + g + ".QuestStage(id, \"alt paid\")\n";
    s += "\tlocal price = quest.altPrice or 0\n";
    s += "\tlocal altEnt = nil\n";
    s += "\tpcall(function() altEnt = System.GetEntityByName(quest.alt) end)\n";
    s += "\tif price > 0 then\n";
    s += "\t\tlocal ok, err = pcall(function()\n";
    s += "\t\t\tif altEnt ~= nil then Shops.DoMoneyTransaction(altEnt.id, price * 10, 0)\n";
    s += "\t\t\telse " + g + ".Player().inventory:DeleteItemOfClass(ItemUtils.itemIDs.money, price * 10) end\n";
    s += "\t\t\tGame.ShowItemsTransfer(ItemUtils.itemIDs.money, -price * 10)\n";
    s += "\t\tend)\n";
    s += "\t\tif ok then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" paid \" .. price .. \" groschen to \" .. tostring(quest.altName))\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" alt payment raised \" .. tostring(err))\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tf.how = \"alt\"\n";
    s += "\t" + g + ".state.quests[id] = f\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"handover\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QuestDelivered(id, how, chained)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" delivered\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\thow = how or \"delivered\"\n";
    s += "\t" + g + ".QuestStage(id, \"hand\")\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" handover -- \" .. quest.name .. \" (\" .. how .. \")\")\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tf.how = how\n";
    s += "\t" + g + ".state.quests[id] = f\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"handover\")\n";
    // Word carried, no letter: nothing moves, and the errand is done where it was told --
    // there is nothing to carry back to the giver -- so the complete beat is queued from here,
    // the way the app's directive would queue it, and pays what the giver promised.
    s += "\tif quest.item == \"\" then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" word carried to \" .. quest.target .. \", complete on the spot\")\n";
    s += "\t\t" + g + ".QuestCommand(id, \"complete\", true)\n";
    s += "\t\tif not chained then " + g + ".QuestLead(id) end\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // The truth that settles the errand where it is told (npcdb.hpp truth_settles): the
    // thing moves as below, and then the errand is complete on the spot (the row's own
    // `truth` port is the graph's plain complete) and the scene after is led on to.
    s += "\tlocal settled = quest.truthSettles == true and how == \"truth\"\n";
    s += "\tif settled then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" the truth told to \" .. quest.target .. \" settles it; complete on the spot\")\n";
    s += "\tend\n";
    s += "\tlocal receiver = nil\n";
    s += "\tpcall(function() receiver = System.GetEntityByName(quest.target) end)\n";
    s += "\tlocal moved = 0\n";
    s += "\tif receiver ~= nil then moved = " + g + ".MoveOne(" + g + ".Player(), receiver, quest.item) end\n";
    s += "\tif moved < 1 then\n";
    s += "\t\tpcall(function() " + g + ".Player().inventory:DeleteItemOfClass(quest.item, 1) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest delivered but no letter moved (had \" .. " + g +
         ".Count(" + g + ".Player(), quest.item) .. \")\")\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest delivered, moved \" .. moved .. \" to \" .. quest.target)\n";
    s += "\tend\n";
    s += "\tif settled then\n";
    s += "\t\t" + g + ".QuestCommand(id, \"complete\", true)\n";
    s += "\t\tif not chained then " + g + ".QuestLead(id) end\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Named in the ExitScript of the onward menu's one row: the word an ask's giver sent
    // on has been said to the one it was for. Nothing moves and nothing is paid (the giver
    // paid at the telling); the errand is done where it was said, so the plain complete is
    // queued from here as a word deliver's is. `carried` is the store's record of it.
    s += "function " + g + ".QuestCarried(id)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest unknown id=\" .. tostring(id) .. \" carried\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".QuestStage(id, \"carried\")\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" word carried on to \" .. tostring(quest.onward) .. \" -- \" .. quest.name)\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tf.carried = true\n";
    s += "\tif not f.onward then\n";
    // The menu opened without the giver's telling behind it (a save from between the two,
    // or a grant made early): the telling is taken as given, since the row is only offered
    // once the graph's last objective is open.
    s += "\t\tf.onward = true\n";
    s += "\tend\n";
    s += "\t" + g + ".state.quests[id] = f\n";
    s += "\tif id == \"5b3ad4bccce6\" then " + g + ".state.meatDeal = nil end\n";
    s += "\t" + g + ".QuestCommand(id, \"complete\", true)\n";
    s += "\t" + g + ".QuestLead(id)\n";
    s += "end\n";
    s += "\n";
    // The scene after, offered on the spot (quest.leadNext; bugs.txt 19 Nov 2026): the
    // soul Henry has just said the last row to is the next scene's giver, and rather than
    // "come to me presently" and a second press, the mod waits for the game's Talk to
    // come down and opens the held conversation with them itself, `lead=<id>` on its begin
    // line, which the app opens on the offer with the accepting rows first. Only while the
    // scene is offerable (its link open, its switch on, nothing of it taken up), and only if
    // the Talk is down within kLeadWaitSeconds; a player who walked off in the meantime is
    // not pulled back (Near stops the pump on its first step), and the prompt on the giver
    // still offers it, as before.
    s += g + ".leadQuest = nil\n";
    s += g + ".leadTries = 0\n";
    s += g + ".leadClear = 0\n";
    s += "function " + g + ".QuestLead(id)\n";
    s += "\tlocal quest = " + g + ".quests[id]\n";
    s += "\tif quest == nil or quest.leadNext == nil then return end\n";
    s += "\tif not " + g + ".QuestOfferable(quest.leadNext) then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. quest.leadNext .. \" not led on to: not offerable (\" .. " + g +
         ".QuestLinkState(quest.leadNext) .. \")\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. quest.leadNext .. \" to be led on to from \" .. id .. \" once the Talk is down\")\n";
    s += "\t" + g + ".leadQuest = quest.leadNext\n";
    s += "\t" + g + ".leadTries = 0\n";
    s += "\t" + g + ".leadClear = 0\n";
    s += "\tScript.SetTimer(" + std::to_string(kLeadTickMs) + ", " + g + ".LeadTick)\n";
    s += "end\n";
    s += "function " + g + ".LeadTick()\n";
    s += "\tlocal id = " + g + ".leadQuest\n";
    s += "\tif id == nil then return end\n";
    s += "\t" + g + ".leadTries = " + g + ".leadTries + 1\n";
    s += "\tif " + g + ".leadTries > " + std::to_string(kLeadWaitSeconds * 1000 / kLeadTickMs) + " then\n";
    s += "\t\t" + g + ".leadQuest = nil\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" lead given up: the Talk did not come down\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // Down for real (bugs.txt 22 Nov 2026: opened on IsInDialog's first dip while the
    // Talk's last reply was still playing out, and the engine began nothing of ours): the
    // giver's dialogue twin gone as well, and two ticks running with nothing up.
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tlocal twin = nil\n";
    s += "\tpcall(function() twin = System.GetEntityByName(\"DialogTwin_\" .. q.giver) end)\n";
    s += "\tif " + g + ".active or " + g + ".InDialog() or twin ~= nil then\n";
    s += "\t\t" + g + ".leadClear = 0\n";
    s += "\t\tScript.SetTimer(" + std::to_string(kLeadTickMs) + ", " + g + ".LeadTick)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".leadClear = (" + g + ".leadClear or 0) + 1\n";
    s += "\tif " + g + ".leadClear < 2 then\n";
    s += "\t\tScript.SetTimer(" + std::to_string(kLeadTickMs) + ", " + g + ".LeadTick)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(q.giver) end)\n";
    s += "\tif e == nil or not " + g + ".QuestOfferable(id) then\n";
    s += "\t\t" + g + ".leadQuest = nil\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" lead dropped: \" .. (e == nil and \"no giver entity\" or \"not offerable\"))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" lead: opening with \" .. q.giver)\n";
    s += "\t" + g + ".OnConversation(e, " + g + ".Player(), nil)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".OnConversation(npc, user, slotId)\n";
    // The prompt is never offered to the other player (AddConversationAction), so this is
    // for a call from elsewhere -- a hook, a probe -- with the record untouched.
    s += "\tif not " + g + ".IsHenry(user) then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE conversation refused, the player is not Henry\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // Both fields on the one line, so the app has the look at the moment it picks the
    // greeting rather than a marker later. The soul id is a name to nobody -- it is the
    // key npcs.sqlite is built on, which is why it is what gets logged.
    // doing= is the last thing the player was seen to be interrupting, remembered from
    // the look rather than read here: by now the NPC has put the saw down to talk.
    // "none" when nothing was observed, which is what a soul spawning into view and
    // being talked to immediately looks like.
    // have= joins the line only for a soul with a quest, read before anything else here
    // so the app has it at the moment it plans the conversation.
    s += "\tlocal holding = \"\"\n";
    s += "\tpcall(function() holding = " + g + ".Holding(npc, user) end)\n";
    // alms=<letters> on a beggar: what Henry could give them (AlmsLine); nothing on anyone else.
    s += "\tpcall(function() holding = holding .. " + g + ".AlmsLine(npc, user) end)\n";
    s += "\tlocal scene = " + g + ".Seen(user) .. " + g + ".SoulState(npc) .. " + g + ".World() .. holding"
         " .. \" qset=\" .. tostring(" + g + ".questSet)\n";
    // Opened by the mod for a scene to be offered (QuestLead): the scene named, once, and
    // only on its own giver.
    s += "\tlocal soulId = " + g + ".SoulName(npc)\n";
    s += "\tpcall(function() if " + g + ".AutopilotNoteNpc then " + g + ".AutopilotNoteNpc(soulId) end end)\n";
    s += "\tlocal isLead = false\n";
    s += "\tif " + g + ".leadQuest ~= nil then\n";
    s += "\t\tlocal lq = " + g + ".quests[" + g + ".leadQuest]\n";
    s += "\t\tif lq ~= nil and lq.giver == soulId then scene = scene .. \" lead=\" .. " + g + ".leadQuest; isLead = true end\n";
    s += "\t\t" + g + ".leadQuest = nil\n";
    s += "\tend\n";
    // The store first: met goes up, this conversation's gap entry is written with the same
    // readings the begin line carries, and the soul's whole record is dumped, so that by
    // the time the app reads the begin line it already holds everything it needs to plan
    // the conversation. Under pcall, as a fault in the store is not a reason not to talk.
    s += "\tpcall(function() " + g + ".StateBegin(soulId, scene) end)\n";
    s += "\tpcall(function() " + g + ".ScanNearby(npc) end)\n";
    s += "\tif type(" + g + ".state.locate) == \"table\" and " + g + ".state.locate.soul == soulId then\n";
    s += "\t\tpcall(" + g + ".ClearLocate, \"talked\")\n";
    s += "\tend\n";
    // NPCs with Tier 1 Q&A/favors/tips/alms always open on their Tier 1 menu first (even
    // when the companion app is alive), with "(Say something else)" handing off to Tier 2
    // inside the same FaderDialog session via QaEnterFreeform().
    s += "\tlocal qaIdx = (not isLead and soulId ~= nil and " + g + ".qaNpcs ~= nil and (" + g + ".questsBySoul == nil or " + g + ".questsBySoul[soulId] == nil)) and " + g + ".qaNpcs[soulId] or nil\n";
    s += "\tif qaIdx ~= nil and not " + g + ".active then\n";
    s += "\t\t" + g + ".Log(\"  metaroles \" .. " + g + ".MetaRoles(npc))\n";
    s += "\t\tpcall(function() " + g + ".Grant(npc) end)\n";
    s += "\t\t" + g + ".Log(\"  after grant \" .. " + g + ".MetaRoles(npc))\n";
    s += "\t\t" + g + ".npc = npc\n";
    s += "\t\t" + g + ".user = user\n";
    s += "\t\tlocal named = \"\"\n";
    s += "\t\tpcall(function() named = " + g + ".soulNames[soulId] or \"\" end)\n";
    s += "\t\t" + g + ".npcName = named\n";
    s += "\t\t" + g + ".qaScene = scene\n";
    s += "\t\t" + g + ".qaReturnIdx = 0\n";
    s += "\t\t" + g + ".qaReturnSoul = nil\n";
    s += "\t\t" + g + ".qaReturnDrunk = 0\n";
    s += "\t\t" + g + ".qaDanceAsked = false\n";
    s += "\t\t" + g + ".Disk(" + g + ".diskRead, true)\n";
    s += "\t\tpcall(" + g + ".RefreshAppAlive, true)\n";
    s += "\t\t" + g + ".Disk(" + g + ".diskRest, true)\n";
    s += "\t\tlocal met = 0\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal rec = " + g + ".state and " + g + ".state.souls and " + g + ".state.souls[soulId]\n";
    s += "\t\t\tif rec ~= nil and (rec.met or 0) > 1 then met = 1 end\n";
    s += "\t\tend)\n";
    s += "\t\tpcall(" + g + ".SelfHush, \"a conversation is opening\")\n";
    s += "\t\t" + g + ".opened = false\n";
    s += "\t\t" + g + ".SetConvMode(\"tier1_menu\", \"qa open\")\n";
    s += "\t\tlocal qaState = " + g + ".QaComputeState(soulId, npc)\n";
    s += "\t\tlocal _, qaTarget, qaMsg = " + g + ".QaFindTargetGiver(soulId)\n";
    s += "\t\tpcall(function() Variables.SetGlobal(" + g + ".qaNpcVar, qaIdx) end)\n";
    s += "\t\tpcall(function() Variables.SetGlobal(" + g + ".qaMetVar, met) end)\n";
    s += "\t\tpcall(function() Variables.SetGlobal(" + g + ".qaStateVar, qaState) end)\n";
    s += "\t\tpcall(function() Variables.SetGlobal(" + g + ".qaTargetVar, qaTarget or 0) end)\n";
    s += "\t\tlocal qaDrunk = " + g + ".QaIsDrunk(soulId, npc)\n";
    s += "\t\tif " + g + ".NpcStop ~= nil and " + g + ".npcOrders ~= nil and " + g + ".npcOrders[soulId] ~= nil then pcall(" + g + ".NpcStop, npc) end\n";
    s += "\t\tpcall(function() Variables.SetGlobal(" + g + ".qaMsgVar, qaMsg or 0) end)\n";
    s += "\t\tpcall(function() Variables.SetGlobal(" + g + ".qaDrunkVar, qaDrunk) end)\n";
    s += "\t\tlocal qaDance = " + g + ".CanNpcDance(soulId, npc, user)\n";
    s += "\t\t" + g + ".SetDanceGlobal(" + g + ".qaDanceVar, qaDance)\n";
    s += "\t\tpcall(" + g + ".QaSyncSlots, soulId)\n";
    s += "\t\t" + g + ".Talking(true)\n";
    s += "\t\tif " + g + ".appAlive then pcall(function() " + g + ".TypingOpen(user) end) end\n";
    s += "\t\t" + g + ".Attempt(npc, user)\n";
    s += "\t\tpcall(" + g + ".QaWatch)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE qa start npc=\" .. tostring(soulId) .. \" idx=\" .. tostring(qaIdx) .. \" met=\" .. tostring(met) .. \" state=\" .. tostring(qaState) .. \" drunk=\" .. tostring(qaDrunk) .. \" app=\" .. tostring(" + g + ".appAlive))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE begin npc=\" .. tostring(soulId)\n";
    s += "\t\t.. \" doing=\" .. (" + g + ".lastAnim[soulId] or \"none\")\n";
    s += "\t\t.. scene)\n";
    // Says whether STORM reached this soul at all, which is the difference between
    // a save made before the mod existed and one made after.
    s += "\t" + g + ".Log(\"  metaroles \" .. " + g + ".MetaRoles(npc))\n";
    s += "\tpcall(function() " + g + ".Grant(npc) end)\n";
    // AddMetaRoleByName reports nothing and raises nothing when it declines, so the
    // only honest check is to ask again afterwards and see whether the grant stuck.
    s += "\t" + g + ".Log(\"  after grant \" .. " + g + ".MetaRoles(npc))\n";
    s += "\t" + g + ".npc = npc\n";
    s += "\t" + g + ".user = user\n";
    // Who is speaking, for the front of every line. Looked up here once rather than per
    // line, and guarded, since GetName on something odd is not worth a conversation.
    s += "\tlocal named = \"\"\n";
    s += "\tpcall(function() named = " + g + ".soulNames[soulId] or \"\" end)\n";
    s += "\t" + g + ".npcName = named\n";
    // The pump opens the session rather than this, so there is one path in and it is
    // the same one every beat afterwards runs through.
    s += "\tif " + g + ".active then return end\n";
    // A line Henry is saying to himself is cut short for it (SelfHush): the engine counts
    // his bark as a dialogue he is in, and the pump below reads IsInDialog for ours.
    s += "\tpcall(" + g + ".SelfHush, \"a conversation is opening\")\n";
    s += "\t" + g + ".SetConvMode(\"tier2_loop\", \"open\")\n";
    s += "\t" + g + ".beganAt = " + g + ".Now()\n";
    // The disk is opened for reading by the pump (Step), once the dialogue is up, and not
    // here: the dialogue coming up is a load of its own -- the faces, the cameras, the
    // sequences -- and with the disk second in line every file the paks lack is a miss
    // that goes to disk, the same cost a level load paid (Disk). The first turn takes the
    // app a second to write, and the dialogue was up at the first tick when measured (12
    // Oct 2026), so nothing waits on this. (The seven-second first line that prompted it
    // turned out to be the app's, reading the sheet in before it read the log again --
    // Session::greet; this stayed as the cheaper order of things.)
    s += "\t" + g + ".diskOn = false\n";
    // And the frame rate, for the voice engine's sake (Frames).
    s += "\tpcall(" + g + ".FramesHold)\n";
    s += "\t" + g + ".opened = false\n";
    s += "\t" + g + ".pushed = false\n";
    s += "\t" + g + ".beats = 0\n";
    s += "\t" + g + ".hold = 0\n";
    s += "\t" + g + ".Face(\"idle\")\n";
    s += "\t" + g + ".questQueue = {}\n";
    s += "\t" + g + ".SetQuestCode(0)\n";
    // Nothing is being held at the moment a conversation opens, and nothing is waiting to
    // be told about a hold, whatever the button was doing when the last one ended.
    s += "\t" + g + ".down = false\n";
    s += "\t" + g + ".pending = 0\n";
    // The keyboard, pointed at this player and with F9 armed. Typing itself waits for
    // the first line.
    s += "\tpcall(function() " + g + ".TypingOpen(user) end)\n";
    // Cleared before the first line so a conversation cannot open showing the last thing
    // the one before it said.
    s += "\t" + g + ".shown = \"\"\n";
    s += "\t" + g + ".above = \"\"\n";
    s += "\t" + g + ".drawShape = 0\n";
    s += "\t" + g + ".paints = 0\n";
    s += "\t" + g + ".paintFrom = " + g + ".ticks\n";
    s += "\t" + g + ".rateTold = false\n";
    // Before the first beat, so the game's caption is already out of the way by the time
    // the dialogue has a line to put in it. On the caption road too: our words go in an
    // element of our own (Write), and the game's widget, hidden, is only the measure of
    // where they should go -- told the player's own settings first (Plate), since the old
    // road forced its speaker row on and a measure taken that way is a line high.
    s += "\t" + g + ".wrote = nil\n";
    s += "\t" + g + ".talkCaption = false\n";
    s += "\t" + g + ".Caption(false)\n";
    s += "\tif " + g + ".mode == \"caption\" then " + g + ".Plate() end\n";
    // The hint gets the screen to itself before the first line, because a conversation
    // that has started is the one moment a player needs telling how to end one, and
    // because a line arriving on top of it would take it away again -- info text by
    // clearing its queue, drawn text by occupying the same position.
    // Holding the pump for as long as it is up is what buys it that time.
    //
    // It doubles as a canary: it is the first thing either road is asked to carry, so
    // this and then nothing means the words are being blocked rather than refused, and
    // nothing at all means the session never opened.
    s += "\tif " + g + ".leaveHint ~= \"\" then\n";
    s += "\t\tlocal seconds = " + g + ".Reading(" + g + ".leaveHint)\n";
    s += "\t\t" + g + ".Show(" + g + ".leaveHint, seconds)\n";
    // And again down the notice widget when the words are being drawn, because drawing has
    // a failure nothing can catch -- a call the engine accepts and then does not put on
    // screen, which a master build is entitled to do with anything that started life as
    // debug text -- and a player who cannot see the hint is a player with no way out at
    // all: the prompt is gone, movement is gone, and the watchdog will not fire on a
    // conversation that is working perfectly well.
    //
    // Only that road. The caption needs no such insurance and looked like exactly what it
    // was, a second message in the corner the game puts its own notices in, at the one
    // moment a player is being asked to look at a face instead.
    s += "\t\tif " + g + ".mode == \"draw\" then\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tGame.SendInfoText(" + g + ".HudWords(" + g + ".leaveHint), true, nil, seconds)\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".hold = " + g + ".ticks + math.ceil(seconds / 0.4)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE hint -- \" .. " + g + ".leaveHint)\n";
    s += "\tend\n";
    // Not the turn counter, which carries on from wherever the last conversation left
    // it. The writer numbers turns across the whole run of the game, so starting again
    // at one here would have us re-read words that have already been said.
    s += "\tpcall(" + g + ".Pump)\n";
    s += "end\n";
    s += "\n";
    // Scans all game-named friendly NPCs (`storySouls`) in the active level and reports
    // those whose live entity is currently inside the guard's Burgher settlement `loc`
    // (`add`), plus loaded entities confirmed outside `loc` (`out`, e.g. in another
    // settlement or off-map `holdingWait`). Do NOT skip `e:IsHidden()` -- WHengine marks
    // distant NPCs (>~50m from Henry) as hidden while `e:GetWorldPos()` still holds their
    // true world position; unloaded `layers/*.xml` entities return `nil` from
    // `GetEntityByName` and are emitted in neither `add` nor `out`.
    s += "function " + g + ".ScanGuardPresent(npc, loc)\n";
    s += "\tif type(loc) ~= \"string\" or loc == \"\" or System.GetEntityByName == nil then return end\n";
    s += "\tlocal lvl = " + g + ".CurrentLevel(npc)\n";
    s += "\t" + g + ".Log(\"BRIDGE guard_present reset loc=\" .. loc)\n";
    s += "\tlocal list = " + g + ".storySouls or {}\n";
    s += "\tlocal chunk = \"\"\n";
    s += "\tlocal outChunk = \"\"\n";
    s += "\tfor i = 1, #list do\n";
    s += "\t\tlocal sn = list[i]\n";
    s += "\t\tlocal okE, e = pcall(function() return System.GetEntityByName(sn) end)\n";
    s += "\t\tif okE and e ~= nil and e.GetWorldPos ~= nil then\n";
    s += "\t\t\tlocal dead = false\n";
    s += "\t\t\tpcall(function() if e.actor ~= nil and e.actor:IsDead() then dead = true end end)\n";
    s += "\t\t\tif not dead then\n";
    s += "\t\t\t\tlocal okP, pos = pcall(function() return e:GetWorldPos() end)\n";
    s += "\t\t\t\tif okP and type(pos) == \"table\" and type(pos.x) == \"number\" and type(pos.y) == \"number\" then\n";
    s += "\t\t\t\t\tif math.abs(pos.x) > 1.0 or math.abs(pos.y) > 1.0 then\n";
    s += "\t\t\t\t\t\tif " + g + ".SettlementAt(lvl, pos.x, pos.y, 0) == loc then\n";
    s += "\t\t\t\t\t\t\tlocal item = string.format(\"%s@%.1f,%.1f,%.1f\", sn, pos.x, pos.y, pos.z or 0)\n";
    s += "\t\t\t\t\t\t\tif chunk ~= \"\" and (#chunk + 1 + #item) > 400 then\n";
    s += "\t\t\t\t\t\t\t\t" + g + ".Log(\"BRIDGE guard_present add \" .. chunk)\n";
    s += "\t\t\t\t\t\t\t\tchunk = item\n";
    s += "\t\t\t\t\t\t\telseif chunk == \"\" then\n";
    s += "\t\t\t\t\t\t\t\tchunk = item\n";
    s += "\t\t\t\t\t\t\telse\n";
    s += "\t\t\t\t\t\t\t\tchunk = chunk .. \";\" .. item\n";
    s += "\t\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\t\telse\n";
    s += "\t\t\t\t\t\t\tif outChunk ~= \"\" and (#outChunk + 1 + #sn) > 400 then\n";
    s += "\t\t\t\t\t\t\t\t" + g + ".Log(\"BRIDGE guard_present out \" .. outChunk)\n";
    s += "\t\t\t\t\t\t\t\toutChunk = sn\n";
    s += "\t\t\t\t\t\t\telseif outChunk == \"\" then\n";
    s += "\t\t\t\t\t\t\t\toutChunk = sn\n";
    s += "\t\t\t\t\t\t\telse\n";
    s += "\t\t\t\t\t\t\t\toutChunk = outChunk .. \";\" .. sn\n";
    s += "\t\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif chunk ~= \"\" then " + g + ".Log(\"BRIDGE guard_present add \" .. chunk) end\n";
    s += "\tif outChunk ~= \"\" then " + g + ".Log(\"BRIDGE guard_present out \" .. outChunk) end\n";
    s += "end\n";
    s += "\n";
    // Scans named NPCs currently within 35m of `npc` (e.g. patrons sharing a tavern room
    // or immediate street corner) right before a conversation opens, so co-present souls
    // are known to the speaker even when their static home routine is on another street.
    s += "function " + g + ".ScanNearby(npc)\n";
    s += "\tif npc == nil or npc.GetWorldPos == nil or System.GetEntitiesInSphere == nil then return end\n";
    s += "\tlocal id = EntityUtils.GetName(npc)\n";
    s += "\tif type(id) ~= \"string\" or id == \"\" then return end\n";
    s += "\tlocal okP, p = pcall(function() return npc:GetWorldPos() end)\n";
    s += "\tif not okP or type(p) ~= \"table\" or type(p.x) ~= \"number\" or type(p.y) ~= \"number\" then return end\n";
    s += "\tif " + g + ".storySoulSet == nil then\n";
    s += "\t\tlocal set = {}\n";
    s += "\t\tfor _, sn in ipairs(" + g + ".storySouls or {}) do set[sn] = true end\n";
    s += "\t\t" + g + ".storySoulSet = set\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE nearby reset npc=\" .. id)\n";
    s += "\tlocal okS, ents = pcall(function() return System.GetEntitiesInSphere(p, 35.0) end)\n";
    s += "\tif not okS or type(ents) ~= \"table\" then return end\n";
    s += "\tlocal chunk = \"\"\n";
    s += "\tlocal seen = {}\n";
    s += "\tfor _, e in ipairs(ents) do\n";
    s += "\t\tif e ~= nil and e ~= npc and e.GetWorldPos ~= nil then\n";
    s += "\t\t\tlocal sn = EntityUtils.GetName(e)\n";
    s += "\t\t\tif type(sn) == \"string\" and sn ~= \"\" and sn ~= id and not seen[sn] and\n";
    s += "\t\t\t   (" + g + ".namedSouls[sn] == true or " + g + ".guardSouls[sn] ~= nil or " + g + ".storySoulSet[sn] == true) then\n";
    s += "\t\t\t\tlocal dead = false\n";
    s += "\t\t\t\tpcall(function() if e.actor ~= nil and e.actor:IsDead() then dead = true end end)\n";
    s += "\t\t\t\tif not dead then\n";
    s += "\t\t\t\t\tlocal okE, ep = pcall(function() return e:GetWorldPos() end)\n";
    s += "\t\t\t\t\tif okE and type(ep) == \"table\" and type(ep.x) == \"number\" and type(ep.y) == \"number\" then\n";
    s += "\t\t\t\t\t\tseen[sn] = true\n";
    s += "\t\t\t\t\t\tlocal item = string.format(\"%s@%.1f,%.1f,%.1f\", sn, ep.x, ep.y, ep.z or 0)\n";
    s += "\t\t\t\t\t\tif chunk ~= \"\" and (#chunk + 1 + #item) > 400 then\n";
    s += "\t\t\t\t\t\t\t" + g + ".Log(\"BRIDGE nearby add npc=\" .. id .. \" \" .. chunk)\n";
    s += "\t\t\t\t\t\t\tchunk = item\n";
    s += "\t\t\t\t\t\telseif chunk == \"\" then\n";
    s += "\t\t\t\t\t\t\tchunk = item\n";
    s += "\t\t\t\t\t\telse\n";
    s += "\t\t\t\t\t\t\tchunk = chunk .. \";\" .. item\n";
    s += "\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif chunk ~= \"\" then " + g + ".Log(\"BRIDGE nearby add npc=\" .. id .. \" \" .. chunk) end\n";
    s += "end\n";
    s += "\n";
    // Entered from `guard_talk.xml`'s `ask_find` ExitScript ("Can you help me find someone?").
    // The player is ALREADY inside the guard's FaderDialog, so Talking(true) and Face("idle")
    // go up synchronously before GoToDecision="loop" reads them, `opened = true` skips
    // Attempt(npc, user), and `hold = 0` lets "Who are you looking for?" speak at once.
    s += "function " + g + ".OpenGuardFind(npc, user, loc)\n";
    s += "\tif npc == nil or user == nil or not " + g + ".IsHenry(user) then return end\n";
    s += "\t" + g + ".Talking(true)\n";
    s += "\t" + g + ".Face(\"idle\")\n";
    s += "\tlocal name = EntityUtils.GetName(npc)\n";
    s += "\tlocal holding = \"\"\n";
    s += "\tpcall(function() holding = " + g + ".Holding(npc, user) end)\n";
    s += "\tpcall(function() holding = holding .. " + g + ".AlmsLine(npc, user) end)\n";
    s += "\tlocal scene = " + g + ".Seen(user) .. " + g + ".SoulState(npc) .. " + g + ".World() .. holding"
         " .. \" qset=\" .. tostring(" + g + ".questSet)\n";
    s += "\tpcall(function() " + g + ".StateBegin(name, scene) end)\n";
    s += "\tpcall(function() " + g + ".ScanGuardPresent(npc, loc) end)\n";
    s += "\tif type(" + g + ".state.locate) == \"table\" and " + g + ".state.locate.soul == name then\n";
    s += "\t\tpcall(" + g + ".ClearLocate, \"talked\")\n";
    s += "\tend\n";
    s += "\tlocal extra = \" mode=guard_find\" .. ((loc ~= nil and loc ~= \"\") and (\" loc=\" .. loc) or \"\")\n";
    s += "\t" + g + ".Log(\"BRIDGE begin npc=\" .. name\n";
    s += "\t\t.. \" doing=\" .. (" + g + ".lastAnim[name] or \"none\")\n";
    s += "\t\t.. scene .. extra)\n";
    s += "\t" + g + ".npc = npc\n";
    s += "\t" + g + ".user = user\n";
    s += "\tlocal named = \"\"\n";
    s += "\tpcall(function() named = " + g + ".soulNames[name] or \"Guard\" end)\n";
    s += "\t" + g + ".npcName = named\n";
    s += "\tif " + g + ".active then return end\n";
    s += "\tpcall(" + g + ".SelfHush, \"a guard conversation is opening\")\n";
    s += "\t" + g + ".SetConvMode(\"tier2_loop\", \"guard find\")\n";
    s += "\t" + g + ".beganAt = " + g + ".Now()\n";
    s += "\t" + g + ".diskOn = false\n";
    s += "\tpcall(" + g + ".FramesHold)\n";
    s += "\t" + g + ".opened = true\n";
    s += "\t" + g + ".openedAt = " + g + ".ticks\n";
    s += "\t" + g + ".turnAtOpen = " + g + ".turn\n";
    s += "\t" + g + ".appChecked = false\n";
    s += "\t" + g + ".appDown = false\n";
    s += "\t" + g + ".pushed = false\n";
    s += "\t" + g + ".beats = 0\n";
    s += "\t" + g + ".hold = 0\n";
    s += "\t" + g + ".questQueue = {}\n";
    s += "\t" + g + ".SetQuestCode(0)\n";
    s += "\t" + g + ".down = false\n";
    s += "\t" + g + ".pending = 0\n";
    s += "\tpcall(function() " + g + ".TypingOpen(user) end)\n";
    s += "\t" + g + ".shown = \"\"\n";
    s += "\t" + g + ".above = \"\"\n";
    s += "\t" + g + ".drawShape = 0\n";
    s += "\t" + g + ".paints = 0\n";
    s += "\t" + g + ".paintFrom = " + g + ".ticks\n";
    s += "\t" + g + ".rateTold = false\n";
    s += "\t" + g + ".wrote = nil\n";
    s += "\t" + g + ".talkCaption = false\n";
    s += "\t" + g + ".Caption(false)\n";
    s += "\tif " + g + ".mode == \"caption\" then " + g + ".Plate() end\n";
    s += "\tpcall(" + g + ".Pump)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".GuardFindStart()\n";
    s += "\t" + g + ".Talking(true)\n";
    s += "\t" + g + ".Face(\"idle\")\n";
    s += "\tlocal user = " + g + ".Player()\n";
    s += "\tif user == nil then return end\n";
    s += "\tlocal upos = nil\n";
    s += "\tpcall(function() upos = user:GetWorldPos() end)\n";
    s += "\tlocal function dist2(e)\n";
    s += "\t\tif upos == nil or e == nil or e.GetWorldPos == nil then return 0 end\n";
    s += "\t\tlocal ok, p = pcall(function() return e:GetWorldPos() end)\n";
    s += "\t\tif not ok or p == nil then return 1e9 end\n";
    s += "\t\tlocal dx, dy = (p.x or 0) - (upos.x or 0), (p.y or 0) - (upos.y or 0)\n";
    s += "\t\treturn dx * dx + dy * dy\n";
    s += "\tend\n";
    s += "\tlocal function aliveGuard(e)\n";
    s += "\t\tif e == nil then return false end\n";
    s += "\t\tlocal n = EntityUtils.GetName(e)\n";
    s += "\t\tif n == nil or " + g + ".guardSouls[n] == nil then return false end\n";
    s += "\t\tif e.actor ~= nil and (e.actor:IsDead() or e.actor:IsUnconscious()) then return false end\n";
    s += "\t\treturn dist2(e) <= 100.0\n";
    s += "\tend\n";
    s += "\tlocal npc = nil\n";
    s += "\tif System.GetEntitiesInSphere ~= nil and upos ~= nil then\n";
    s += "\t\tlocal ok, ents = pcall(function() return System.GetEntitiesInSphere(upos, 10.0) end)\n";
    s += "\t\tif ok and type(ents) == \"table\" then\n";
    s += "\t\t\tlocal bestD2 = 1e9\n";
    s += "\t\t\tfor i = 1, #ents do\n";
    s += "\t\t\t\tlocal e = ents[i]\n";
    s += "\t\t\t\tif aliveGuard(e) then\n";
    s += "\t\t\t\t\tlocal n = EntityUtils.GetName(e)\n";
    s += "\t\t\t\t\tlocal twin = nil\n";
    s += "\t\t\t\t\tpcall(function() twin = System.GetEntityByName(\"DialogTwin_\" .. n) end)\n";
    s += "\t\t\t\t\tif twin ~= nil then npc = e; break end\n";
    s += "\t\t\t\t\tlocal d2 = dist2(e)\n";
    s += "\t\t\t\t\tif d2 < bestD2 then bestD2 = d2; npc = e end\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif npc == nil and aliveGuard(" + g + ".lastLookedGuard) then\n";
    s += "\t\tnpc = " + g + ".lastLookedGuard\n";
    s += "\tend\n";
    s += "\tif npc == nil and System.GetEntityByName ~= nil then\n";
    s += "\t\tlocal bestD2 = 1e9\n";
    s += "\t\tfor name, _ in pairs(" + g + ".guardSouls) do\n";
    s += "\t\t\tlocal e = nil\n";
    s += "\t\t\tpcall(function() e = System.GetEntityByName(name) end)\n";
    s += "\t\t\tif aliveGuard(e) then\n";
    s += "\t\t\t\tlocal twin = nil\n";
    s += "\t\t\t\tpcall(function() twin = System.GetEntityByName(\"DialogTwin_\" .. name) end)\n";
    s += "\t\t\t\tif twin ~= nil then npc = e; break end\n";
    s += "\t\t\t\tlocal d2 = dist2(e)\n";
    s += "\t\t\t\tif d2 < bestD2 then bestD2 = d2; npc = e end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif npc == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE guard find dropped: no nearby guard entity\")\n";
    s += "\t\t" + g + ".Talking(false)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal loc = " + g + ".GuardLocation(npc)\n";
    s += "\t" + g + ".OpenGuardFind(npc, user, loc)\n";
    s += "end\n";
    s += "\n";
    // Tier 2 free-form handoff from inside a native Skald quest-giver dialogue: enters the
    // embedded `loop` carrier with full BRIDGE state + BRIDGE begin so the companion app can
    // answer freeform speech/typing and issue Option B `@quest <id> ...` directives.
    s += "function " + g + ".GiverFreeformStart(questId)\n";
    s += "\t" + g + ".Talking(true)\n";
    s += "\t" + g + ".Face(\"idle\")\n";
    s += "\tlocal user = " + g + ".Player()\n";
    s += "\tif user == nil then return end\n";
    s += "\tlocal q = questId ~= nil and " + g + ".quests[questId] or nil\n";
    s += "\tlocal npc = nil\n";
    s += "\tif q ~= nil and q.giver ~= nil and System.GetEntityByName ~= nil then\n";
    s += "\t\tpcall(function() npc = System.GetEntityByName(q.giver) end)\n";
    s += "\tend\n";
    s += "\tif npc == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE giver freeform dropped: no giver entity for \" .. tostring(questId))\n";
    s += "\t\t" + g + ".Talking(false)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal soulId = " + g + ".SoulName(npc)\n";
    s += "\tpcall(function() if " + g + ".AutopilotNoteNpc then " + g + ".AutopilotNoteNpc(soulId) end end)\n";
    s += "\tlocal holding = \"\"\n";
    s += "\tpcall(function() holding = " + g + ".Holding(npc, user) end)\n";
    s += "\tpcall(function() holding = holding .. " + g + ".AlmsLine(npc, user) end)\n";
    s += "\tlocal scene = " + g + ".Seen(user) .. " + g + ".SoulState(npc) .. " + g + ".World() .. holding .. \" qset=\" .. tostring(" + g + ".questSet)\n";
    s += "\tpcall(function() " + g + ".StateBegin(soulId, scene) end)\n";
    s += "\tpcall(function() " + g + ".ScanNearby(npc) end)\n";
    s += "\t" + g + ".Log(\"BRIDGE begin npc=\" .. tostring(soulId) .. \" doing=\" .. (" + g + ".lastAnim[soulId] or \"none\") .. scene)\n";
    s += "\t" + g + ".npc = npc\n";
    s += "\t" + g + ".user = user\n";
    s += "\t" + g + ".npcName = " + g + ".soulNames[soulId] or \"\"\n";
    s += "\tif " + g + ".active then return end\n";
    s += "\tpcall(" + g + ".SelfHush, \"giver freeform opening\")\n";
    s += "\t" + g + ".SetConvMode(\"tier2_loop\", \"giver freeform\")\n";
    s += "\t" + g + ".beganAt = " + g + ".Now()\n";
    s += "\t" + g + ".diskOn = false\n";
    s += "\tpcall(" + g + ".FramesHold)\n";
    s += "\t" + g + ".opened = true\n";
    s += "\t" + g + ".openedAt = " + g + ".ticks\n";
    s += "\t" + g + ".turnAtOpen = " + g + ".turn\n";
    s += "\t" + g + ".appChecked = false\n";
    s += "\t" + g + ".appDown = false\n";
    s += "\t" + g + ".pushed = false\n";
    s += "\t" + g + ".beats = 0\n";
    s += "\t" + g + ".hold = 0\n";
    s += "\t" + g + ".questQueue = {}\n";
    s += "\t" + g + ".SetQuestCode(0)\n";
    s += "\t" + g + ".down = false\n";
    s += "\t" + g + ".pending = 0\n";
    s += "\tpcall(function() " + g + ".TypingOpen(user) end)\n";
    s += "\t" + g + ".shown = \"\"\n";
    s += "\t" + g + ".above = \"\"\n";
    s += "\t" + g + ".drawShape = 0\n";
    s += "\t" + g + ".paints = 0\n";
    s += "\t" + g + ".paintFrom = " + g + ".ticks\n";
    s += "\t" + g + ".rateTold = false\n";
    s += "\t" + g + ".wrote = nil\n";
    s += "\t" + g + ".talkCaption = false\n";
    s += "\t" + g + ".Caption(false)\n";
    s += "\tif " + g + ".mode == \"caption\" then " + g + ".Plate() end\n";
    s += "\tpcall(" + g + ".Pump)\n";
    s += "end\n";
    s += "\n";
    // Lightweight voice-only Tier 2 session started when holding RT/V directly on a Tier 1
    // menu: keeps the standing Tier 1 menu intact while speaking and answering in voice.
    s += "function " + g + ".QaStartVoice()\n";
    s += "\tlocal npc = " + g + ".npc\n";
    s += "\tlocal user = " + g + ".user or " + g + ".Player()\n";
    s += "\tif npc == nil or user == nil or " + g + ".active then return end\n";
    s += "\tlocal soulId = " + g + ".SoulName(npc)\n";
    s += "\tpcall(function() if " + g + ".AutopilotNoteNpc then " + g + ".AutopilotNoteNpc(soulId) end end)\n";
    s += "\tpcall(" + g + ".BakedLipStop, \"qa voice\")\n";
    s += "\tlocal scene = " + g + ".qaScene\n";
    s += "\tif scene == nil or scene == \"\" then\n";
    s += "\t\tlocal holding = \"\"\n";
    s += "\t\tpcall(function() holding = " + g + ".Holding(npc, user) end)\n";
    s += "\t\tpcall(function() holding = holding .. " + g + ".AlmsLine(npc, user) end)\n";
    s += "\t\tscene = " + g + ".Seen(user) .. " + g + ".SoulState(npc) .. " + g + ".World() .. holding .. \" qset=\" .. tostring(" + g + ".questSet)\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE begin npc=\" .. tostring(soulId) .. \" doing=\" .. (" + g + ".lastAnim[soulId] or \"none\") .. scene .. \" mode=qa_freeform\")\n";
    s += "\t" + g + ".SetConvMode(\"tier1_voice\", \"qa voice\")\n";
    s += "\t" + g + ".beganAt = " + g + ".Now()\n";
    s += "\t" + g + ".diskOn = true\n";
    s += "\t" + g + ".Disk(" + g + ".diskRead)\n";
    s += "\tpcall(" + g + ".FramesHold)\n";
    s += "\t" + g + ".opened = true\n";
    s += "\t" + g + ".openedAt = " + g + ".ticks\n";
    s += "\t" + g + ".turnAtOpen = " + g + ".turn\n";
    s += "\t" + g + ".appChecked = false\n";
    s += "\t" + g + ".appDown = false\n";
    s += "\t" + g + ".pushed = false\n";
    s += "\t" + g + ".beats = 0\n";
    s += "\t" + g + ".hold = 0\n";
    s += "\t" + g + ".questQueue = {}\n";
    s += "\t" + g + ".SetQuestCode(0)\n";
    s += "\t" + g + ".down = false\n";
    s += "\t" + g + ".pending = 0\n";
    s += "\t" + g + ".shown = \"\"\n";
    s += "\t" + g + ".above = \"\"\n";
    s += "\t" + g + ".drawShape = 0\n";
    s += "\t" + g + ".paints = 0\n";
    s += "\t" + g + ".paintFrom = " + g + ".ticks\n";
    s += "\t" + g + ".rateTold = false\n";
    s += "\t" + g + ".wrote = nil\n";
    s += "\t" + g + ".talkCaption = false\n";
    s += "\t" + g + ".Caption(false)\n";
    s += "\tif " + g + ".mode == \"caption\" then " + g + ".Plate() end\n";
    s += "\tpcall(" + g + ".Pump)\n";
    s += "end\n";
    s += "\n";
    // Seamless handoff from a Tier 1 Q&A menu's "(Say something else)" into the Tier 2
    // freeform loop inside the same FaderDialog session (no duplicate opening greeting).
    s += "function " + g + ".QaEnterFreeform()\n";
    s += "\tlocal npc = " + g + ".npc\n";
    s += "\tlocal user = " + g + ".user or " + g + ".Player()\n";
    s += "\tif npc == nil or user == nil then return end\n";
    s += "\tlocal soulId = " + g + ".SoulName(npc)\n";
    s += "\tpcall(function() if " + g + ".AutopilotNoteNpc then " + g + ".AutopilotNoteNpc(soulId) end end)\n";
    s += "\tlocal qaIdx = soulId ~= nil and " + g + ".qaNpcs and " + g + ".qaNpcs[soulId] or 0\n";
    s += "\t" + g + ".qaReturnIdx = qaIdx\n";
    s += "\t" + g + ".qaReturnSoul = soulId\n";
    s += "\t" + g + ".qaReturnDrunk = " + g + ".QaIsDrunk(soulId, npc)\n";
    s += "\tpcall(" + g + ".BakedLipStop, \"qa freeform\")\n";
    s += "\tpcall(" + g + ".LipStop, \"qa freeform\")\n";
    s += "\t" + g + ".lipKey = nil\n";
    s += "\t" + g + ".lipQueue = {}\n";
    s += "\t" + g + ".lipPieced = false\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaNpcVar, 0) end)\n";
    s += "\t" + g + ".Talking(true)\n";
    s += "\t" + g + ".Face(\"idle\")\n";
    s += "\tif " + g + ".convMode == \"tier1_voice\" then\n";
    s += "\t\t" + g + ".SetConvMode(\"tier2_loop\", \"qa upgrade\")\n";
    s += "\t\tif " + g + ".menuOn then " + g + ".Choose() end\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal scene = " + g + ".qaScene\n";
    s += "\tif scene == nil or scene == \"\" then\n";
    s += "\t\tlocal holding = \"\"\n";
    s += "\t\tpcall(function() holding = " + g + ".Holding(npc, user) end)\n";
    s += "\t\tpcall(function() holding = holding .. " + g + ".AlmsLine(npc, user) end)\n";
    s += "\t\tscene = " + g + ".Seen(user) .. " + g + ".SoulState(npc) .. " + g + ".World() .. holding .. \" qset=\" .. tostring(" + g + ".questSet)\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE begin npc=\" .. tostring(soulId) .. \" doing=\" .. (" + g + ".lastAnim[soulId] or \"none\") .. scene .. \" mode=qa_freeform\")\n";
    s += "\t" + g + ".npc = npc\n";
    s += "\t" + g + ".user = user\n";
    s += "\t" + g + ".npcName = " + g + ".soulNames[soulId] or \"\"\n";
    s += "\tif " + g + ".active then return end\n";
    s += "\t" + g + ".SetConvMode(\"tier2_loop\", \"qa freeform\")\n";
    s += "\t" + g + ".beganAt = " + g + ".Now()\n";
    s += "\t" + g + ".diskOn = true\n";
    s += "\t" + g + ".Disk(" + g + ".diskRead)\n";
    s += "\tpcall(" + g + ".FramesHold)\n";
    s += "\t" + g + ".opened = true\n";
    s += "\t" + g + ".openedAt = " + g + ".ticks\n";
    s += "\t" + g + ".turnAtOpen = " + g + ".turn\n";
    s += "\t" + g + ".appChecked = false\n";
    s += "\t" + g + ".appDown = false\n";
    s += "\t" + g + ".pushed = false\n";
    s += "\t" + g + ".beats = 0\n";
    s += "\t" + g + ".hold = 0\n";
    s += "\t" + g + ".questQueue = {}\n";
    s += "\t" + g + ".SetQuestCode(0)\n";
    s += "\t" + g + ".down = false\n";
    s += "\t" + g + ".pending = 0\n";
    s += "\tpcall(function() " + g + ".TypingOpen(user) end)\n";
    s += "\t" + g + ".shown = \"\"\n";
    s += "\t" + g + ".above = \"\"\n";
    s += "\t" + g + ".drawShape = 0\n";
    s += "\t" + g + ".paints = 0\n";
    s += "\t" + g + ".paintFrom = " + g + ".ticks\n";
    s += "\t" + g + ".rateTold = false\n";
    s += "\t" + g + ".wrote = nil\n";
    s += "\t" + g + ".talkCaption = false\n";
    s += "\t" + g + ".Caption(false)\n";
    s += "\tif " + g + ".mode == \"caption\" then " + g + ".Plate() end\n";
    s += "\tif " + g + ".menuOn then " + g + ".Choose() end\n";
    s += "\tpcall(" + g + ".Pump)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaDanceFromMenu(role)\n";
    s += "\tlocal isFollow = (role == \"follow\")\n";
    s += "\tlocal npc = " + g + ".npc\n";
    s += "\tlocal user = " + g + ".user or " + g + ".Player()\n";
    s += "\tif npc == nil or user == nil then return end\n";
    s += "\tlocal soulId = " + g + ".SoulName(npc)\n";
    s += "\tlocal qaIdx = soulId ~= nil and " + g + ".qaNpcs and " + g + ".qaNpcs[soulId] or 0\n";
    s += "\t" + g + ".qaReturnIdx = qaIdx\n";
    s += "\t" + g + ".qaReturnSoul = soulId\n";
    s += "\t" + g + ".qaReturnDrunk = " + g + ".QaIsDrunk(soulId, npc)\n";
    s += "\t" + g + ".qaDanceAsked = true\n";
    s += "\t" + g + ".SetDanceGlobal(" + g + ".qaDanceVar, 0)\n";
    s += "\tpcall(" + g + ".BakedLipStop, \"qa dance\")\n";
    s += "\tpcall(" + g + ".LipStop, \"qa dance\")\n";
    s += "\t" + g + ".lipKey = nil\n";
    s += "\t" + g + ".lipQueue = {}\n";
    s += "\t" + g + ".lipPieced = false\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaNpcVar, 0) end)\n";
    s += "\t" + g + ".Talking(true)\n";
    s += "\t" + g + ".Face(\"idle\")\n";
    s += "\tif " + g + ".convMode == \"tier1_voice\" then\n";
    s += "\t\t" + g + ".SetConvMode(\"tier2_loop\", \"qa dance\")\n";
    s += "\t\t" + g + ".menuOn = false\n";
    s += "\t\t" + g + ".heard = false\n";
    s += "\t\t" + g + ".awaiting = true\n";
    s += "\t\tif isFollow then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE picked 1 dance_follow -- Care to dance? (Let him lead)\")\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE said Care to dance? (Let him lead)\")\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE picked 1 dance -- Care to dance?\")\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE said Care to dance?\")\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal scene = " + g + ".qaScene\n";
    s += "\tif scene == nil or scene == \"\" then\n";
    s += "\t\tlocal holding = \"\"\n";
    s += "\t\tpcall(function() holding = " + g + ".Holding(npc, user) end)\n";
    s += "\t\tpcall(function() holding = holding .. " + g + ".AlmsLine(npc, user) end)\n";
    s += "\t\tscene = " + g + ".Seen(user) .. " + g + ".SoulState(npc) .. " + g + ".World() .. holding .. \" qset=\" .. tostring(" + g + ".questSet)\n";
    s += "\tend\n";
    s += "\tif string.find(scene, \" music=1\", 1, true) == nil and " + g + ".MusicActiveAt(npc) then\n";
    s += "\t\tscene = scene .. \" music=1\"\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE begin npc=\" .. tostring(soulId) .. \" doing=\" .. (" + g + ".lastAnim[soulId] or \"none\") .. scene .. (isFollow and \" mode=qa_dance_follow\" or \" mode=qa_dance\"))\n";
    s += "\t" + g + ".npc = npc\n";
    s += "\t" + g + ".user = user\n";
    s += "\t" + g + ".npcName = " + g + ".soulNames[soulId] or \"\"\n";
    s += "\tif " + g + ".active then return end\n";
    s += "\t" + g + ".SetConvMode(\"tier2_loop\", \"qa dance\")\n";
    s += "\t" + g + ".beganAt = " + g + ".Now()\n";
    s += "\t" + g + ".diskOn = true\n";
    s += "\t" + g + ".Disk(" + g + ".diskRead)\n";
    s += "\tpcall(" + g + ".FramesHold)\n";
    s += "\t" + g + ".opened = true\n";
    s += "\t" + g + ".openedAt = " + g + ".ticks\n";
    s += "\t" + g + ".turnAtOpen = " + g + ".turn\n";
    s += "\t" + g + ".appChecked = false\n";
    s += "\t" + g + ".appDown = false\n";
    s += "\t" + g + ".pushed = false\n";
    s += "\t" + g + ".beats = 0\n";
    s += "\t" + g + ".hold = 0\n";
    s += "\t" + g + ".heard = false\n";
    s += "\t" + g + ".awaiting = true\n";
    s += "\t" + g + ".questQueue = {}\n";
    s += "\t" + g + ".SetQuestCode(0)\n";
    s += "\t" + g + ".down = false\n";
    s += "\t" + g + ".pending = 0\n";
    s += "\tpcall(function() " + g + ".TypingOpen(user) end)\n";
    s += "\t" + g + ".shown = \"\"\n";
    s += "\t" + g + ".above = \"\"\n";
    s += "\t" + g + ".drawShape = 0\n";
    s += "\t" + g + ".paints = 0\n";
    s += "\t" + g + ".paintFrom = " + g + ".ticks\n";
    s += "\t" + g + ".rateTold = false\n";
    s += "\t" + g + ".wrote = nil\n";
    s += "\t" + g + ".talkCaption = false\n";
    s += "\t" + g + ".Caption(false)\n";
    s += "\tif " + g + ".mode == \"caption\" then " + g + ".Plate() end\n";
    s += "\tpcall(" + g + ".Pump)\n";
    s += "end\n";
    s += "\n";
    // Return from Tier 2 freeform to the Tier 1 Q&A menu via "(Go back)" inside the same
    // FaderDialog session (qa_met_var = 2 jumps straight to qa_menu_<idx> with no greeting).
    s += "function " + g + ".QaReturnFromFreeform()\n";
    s += "\tlocal retIdx = " + g + ".qaReturnIdx or 0\n";
    s += "\tlocal retSoul = " + g + ".qaReturnSoul\n";
    s += "\tlocal retDrunk = " + g + ".qaReturnDrunk or 0\n";
    s += "\tlocal npc = " + g + ".npc\n";
    s += "\tlocal user = " + g + ".user\n";
    s += "\t" + g + ".active = false\n";
    s += "\t" + g + ".opened = false\n";
    s += "\t" + g + ".streaming = false\n";
    s += "\t" + g + ".ending = false\n";
    s += "\t" + g + ".voiced = false\n";
    s += "\t" + g + ".spoken = false\n";
    s += "\t" + g + ".henryUntil = 0\n";
    s += "\tif " + g + ".saying then " + g + ".SayStop(\"back to menu\") end\n";
    s += "\t" + g + ".SayReset()\n";
    s += "\t" + g + ".menuSpoken = false\n";
    s += "\t" + g + ".choosing = false\n";
    s += "\t" + g + ".menuWait = false\n";
    s += "\t" + g + ".menuUp = false\n";
    s += "\t" + g + ".menuToken = " + g + ".menuToken + 1\n";
    s += "\t" + g + ".SayHint(false)\n";
    s += "\t" + g + ".TypingClose()\n";
    s += "\tpcall(" + g + ".LipStop, \"back to menu\")\n";
    s += "\t" + g + ".lipKey = nil\n";
    s += "\t" + g + ".lipQueue = {}\n";
    s += "\t" + g + ".lipPieced = false\n";
    s += "\t" + g + ".Caption(false)\n";
    s += "\t" + g + ".Disk(" + g + ".diskRest)\n";
    s += "\t" + g + ".diskOn = false\n";
    s += "\t" + g + ".Log(\"BRIDGE left\")\n";
    s += "\t" + g + ".qaReturnIdx = 0\n";
    s += "\t" + g + ".qaReturnSoul = nil\n";
    s += "\t" + g + ".qaReturnDrunk = 0\n";
    s += "\tif retIdx <= 0 or npc == nil then\n";
    s += "\t\t" + g + ".Talking(false)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".npc = npc\n";
    s += "\t" + g + ".user = user\n";
    s += "\t" + g + ".SetConvMode(\"tier1_menu\", \"qa return\")\n";
    s += "\tlocal qaState = retSoul ~= nil and " + g + ".QaComputeState(retSoul, npc) or 0\n";
    s += "\tlocal _, qaTarget, qaMsg = nil, 0, 0\n";
    s += "\tif retSoul ~= nil then _, qaTarget, qaMsg = " + g + ".QaFindTargetGiver(retSoul) end\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaNpcVar, retIdx) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaMetVar, 2) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaStateVar, qaState) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaTargetVar, qaTarget or 0) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaMsgVar, qaMsg or 0) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaDrunkVar, retDrunk) end)\n";
    s += "\tif retSoul ~= nil then\n";
    s += "\t\tlocal retDance = (not " + g + ".qaDanceAsked) and " + g + ".CanNpcDance(retSoul, npc, user) or 0\n";
    s += "\t\t" + g + ".SetDanceGlobal(" + g + ".qaDanceVar, retDance)\n";
    s += "\t\tpcall(" + g + ".QaSyncSlots, retSoul)\n";
    s += "\tend\n";
    s += "\t" + g + ".Talking(true)\n";
    s += "\tif " + g + ".appAlive then\n";
    s += "\t\tpcall(function() " + g + ".TypingOpen(user) end)\n";
    s += "\t\t" + g + ".SayHint(true)\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".QaWatch)\n";
    s += "\t" + g + ".Log(\"BRIDGE qa return npc=\" .. tostring(retSoul) .. \" idx=\" .. tostring(retIdx))\n";
    s += "end\n";
    s += "\n";
    s += state_lua(g);
    // The player has this soul in their sights from talking distance -- GetActions is only
    // asked then -- and has not pressed. Told to the app as a begin that has not happened:
    // the record dumped as StateBegin would dump it, then a `look` line with the begin's
    // own readings, so the app can have the opening line ready by the time they press
    // (Session::look). Once per look, not per frame: the same soul again is not repeated
    // until the eye has been elsewhere or some seconds have passed, since the readings
    // (the hour, what they are doing) drift and a stale guess is a wasted one. Not while a
    // conversation is up, though GetActions does not run then anyway.
    s += g + ".lookAt = nil\n";
    s += g + ".lookWhen = 0\n";
    s += g + ".lookAgain = 20\n";
    s += "function " + g + ".Look(npc, user)\n";
    s += "\tif " + g + ".active then return end\n";
    s += "\tlocal id = " + g + ".SoulName(npc)\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tif " + g + ".lookAt == id and now - " + g + ".lookWhen < " + g + ".lookAgain then return end\n";
    s += "\t" + g + ".lookAt = id\n";
    s += "\t" + g + ".lookWhen = now\n";
    s += "\tlocal holding = \"\"\n";
    s += "\tpcall(function() holding = " + g + ".Holding(npc, user) end)\n";
    s += "\tlocal scene = " + g + ".Seen(user) .. " + g + ".SoulState(npc) .. " + g + ".World() .. holding"
         " .. \" qset=\" .. tostring(" + g + ".questSet)\n";
    s += "\tpcall(function() " + g + ".Dump(id, { k = \"gap\", t = " + g + ".WorldTime(), s = scene }) end)\n";
    s += "\t" + g + ".Log(\"BRIDGE look npc=\" .. id .. \" doing=\" .. (" + g + ".lastAnim[id] or \"none\") .. scene)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".AddConversationAction(npc, user, firstFast, output)\n";
    s += "\tif user == nil or user.actor == nil or npc.actor == nil then return end\n";
    s += "\tlocal rawName = npc.GetName ~= nil and tostring(npc:GetName()) or \"\"\n";
    s += "\tif " + g + ".fleeingEntities ~= nil and " + g + ".fleeingEntities[rawName] then return end\n";
    // Nothing on anyone while the player is not Henry (IsHenry): no prompt, no look-ahead,
    // no holder or guard role granted, as the game offers no quest givers to the other man either.
    s += "\tif not " + g + ".IsHenry(user) then return end\n";
    s += "\tif not user.actor:CanInteractWith(npc.id) then return end\n";
    s += "\tif npc.actor:IsDead() or npc.actor:IsUnconscious() then return end\n";
    s += "\tlocal mv = " + g + ".minstrelByEnt[rawName]\n";
    s += "\tif mv ~= nil then\n";
    s += "\t\tlocal st = " + g + ".minstrels[mv.id]\n";
    s += "\t\tif st == nil or st.playing ~= true then\n";
    s += "\t\t\tif not (firstFast and #output > 0) then\n";
    s += "\t\t\t\tlocal hasTalk = false\n";
    s += "\t\t\t\tfor i = 1, #output do\n";
    s += "\t\t\t\t\tif output[i].action == " + g + ".action then hasTalk = true; break end\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tif not hasTalk then\n";
    s += "\t\t\t\t\t" + g + ".lastMinstrelEnt = npc\n";
    s += "\t\t\t\t\tlocal have = 0\n";
    s += "\t\t\t\t\tpcall(function() if user.inventory ~= nil and user.inventory.GetMoney ~= nil then have = user.inventory:GetMoney() or 0 end end)\n";
    s += "\t\t\t\t\tlocal mHint = (have >= 2) and \"@ui_mn_minstrel_request\" or \"@ui_mn_minstrel_request_broke\"\n";
    s += "\t\t\t\t\tAddInteractorAction(output, false, Action()\n";
    s += "\t\t\t\t\t\t:hint(mHint)\n";
    s += "\t\t\t\t\t\t:action(" + g + ".action)\n";
    s += "\t\t\t\t\t\t:uiOrder(0)\n";
    s += "\t\t\t\t\t\t:interaction(inr_talk)\n";
    s += "\t\t\t\t\t\t:func(function(ent, usr)\n";
    s += "\t\t\t\t\t\t\t" + g + ".lastMinstrelEnt = ent\n";
    s += "\t\t\t\t\t\t\t" + g + ".MinstrelPayTune()\n";
    s += "\t\t\t\t\t\tend)\n";
    s += "\t\t\t\t\t\t:enabled(true))\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal npcName = " + g + ".SoulName(npc)\n";
    s += "\tif " + g + ".guardSouls[npcName] ~= nil then\n";
    s += "\t\t" + g + ".Remember(npc)\n";
    s += "\t\tif " + g + ".RefreshAppAlive() then\n";
    s += "\t\t\tpcall(function() " + g + ".GrantGuard(npc, true) end)\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal deal = (" + g + ".state or {}).meatDeal\n";
    s += "\t\tif type(deal) == \"table\" and deal.soul == npcName and not firstFast then\n";
    s += "\t\t\tlocal now = " + g + ".WorldTime() or 0\n";
    s += "\t\t\tlocal elapsed = now - (deal.startAt or 0)\n";
    s += "\t\t\tif elapsed >= 0 and elapsed <= 30 * 86400 then\n";
    s += "\t\t\t\tlocal dayIdx = math.floor(elapsed / 86400)\n";
    s += "\t\t\t\tif dayIdx > (deal.lastDay or -1) then\n";
    s += "\t\t\t\t\tAddInteractorAction(output, false, Action()\n";
    s += "\t\t\t\t\t\t:hint(\"@ui_mn_claim_butcher_meat\")\n";
    s += "\t\t\t\t\t\t:action(\"use\")\n";
    s += "\t\t\t\t\t\t:interaction(inr_scriptTrigger)\n";
    s += "\t\t\t\t\t\t:func(function()\n";
    s += "\t\t\t\t\t\t\tdeal.lastDay = dayIdx\n";
    s += "\t\t\t\t\t\t\t" + g + ".GiveClass(\"208362ca-1006-4821-8118-227e64143a3e\", 1, \"smoked beef\", true)\n";
    s += "\t\t\t\t\t\t\t" + g + ".GiveClass(\"cfe1c8ad-3788-45c3-8b89-7217c7529802\", 1, \"bacon\", true)\n";
    s += "\t\t\t\t\t\t\tif Game ~= nil and Game.SendInfoText ~= nil then\n";
    s += "\t\t\t\t\t\t\t\tGame.SendInfoText(\"@ui_mn_butcher_meat_given\", true, nil, 4.0)\n";
    s += "\t\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\t\t\t" + g + ".Log(\"BRIDGE meat deal claimed day=\" .. tostring(dayIdx) .. \" from \" .. npcName)\n";
    s += "\t\t\t\t\t\tend)\n";
    s += "\t\t\t\t\t\t:enabled(true))\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\tif " + g + ".namedSouls[npcName] ~= true then return end\n";
    s += "\n";
    s += "\t-- The whole reason the activity is readable at all: this runs while the NPC is\n";
    s += "\t-- only being looked at, so the saw is still in their hands. Remember comes\n";
    s += "\t-- first and unconditionally, because the log line below is throttled and the\n";
    s += "\t-- app needs the freshest reading regardless of what was last said.\n";
    s += "\t" + g + ".Remember(npc)\n";
    // Not keyed on the soul, so this says itself once and then only again when the hour
    // rolls over -- the point is which of the four spellings answers, not how often.
    s += "\tlocal clock = " + g + ".Clock()\n";
    s += "\t" + g + ".LogOnce(\"clock \" .. clock, \"clock \" .. clock)\n";
    s += "\t-- Keyed on the reading and not just the soul, so a villager who sits down or\n";
    s += "\t-- picks up a saw reports it, while one who carries on doing the same thing\n";
    s += "\t-- stays quiet. Looking at an NPC calls this every frame.\n";
    s += "\tlocal doing = " + g + ".Doing(npc)\n";
    s += "\t" + g + ".LogOnce(\"doing \" .. npcName .. \" \" .. doing,\n";
    s += "\t\t\"doing \" .. npcName .. \" \" .. doing)\n";
    s += "\tpcall(function() " + g + ".QuestProbe(\"world\", npc, user) end)\n";
    s += "\t-- A quest's holder is given their menu's role the first time they are looked\n";
    s += "\t-- at, so that the game has its prompt ready by the time the quest is accepted.\n";
    s += "\t-- On the frame that grants it, nothing is offered: the engine's own prompt\n";
    s += "\t-- cannot have caught up yet, and the menu is rebuilt next frame anyway.\n";
    s += "\tlocal grantedNow = false\n";
    s += "\tpcall(function() grantedNow = " + g + ".GrantHolder(npc) end)\n";
    s += "\tif grantedNow then return end\n";
    // The engine's own answer to "is there a dialogue to enter here", which is what puts
    // the base Talk on the menu. Logged for the two souls of a quest only, and again only
    // when it changes, because it is the one reading that says whether the holder's menu
    // is live: false on a holder with the errand accepted means either the quest never
    // went Active or the engine does not count our dialogue, and nothing else in the log
    // tells those apart from a menu that simply was not offered.
    s += "\tif " + g + ".questsBySoul[npcName] ~= nil then\n";
    s += "\t\t-- Re-sync Skald globals if OnLoad ran before Variables was ready, or if any giver\n";
    s += "\t\t-- offerable/open flag drifted from Lua state.\n";
    s += "\t\tlocal needSync = not " + g + ".flagsSynced\n";
    s += "\t\tif not needSync then\n";
    s += "\t\t\tfor _, qid in ipairs(" + g + ".questsBySoul[npcName]) do\n";
    s += "\t\t\t\tlocal q = " + g + ".quests[qid]\n";
    s += "\t\t\t\tif q ~= nil and q.giver == npcName and q.giverOfferVar ~= nil then\n";
    s += "\t\t\t\t\tlocal want = " + g + ".QuestOfferable(qid) and 1 or 0\n";
    s += "\t\t\t\t\tlocal okV, gotV = pcall(function() return Variables.GetGlobal(q.giverOfferVar) end)\n";
    s += "\t\t\t\t\tif not okV or gotV ~= want then needSync = true; break end\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tif q ~= nil and q.giver == npcName and q.giverTurninVar ~= nil then\n";
    s += "\t\t\t\t\tlocal f = (" + g + ".state.quests or {})[qid] or {}\n";
    s += "\t\t\t\t\tif f.accepted == true and not f.done and q.item ~= nil and q.item ~= \"\" and\n";
    s += "\t\t\t\t\t\t(q.kind == \"retrieve\" or q.kind == \"find\" or q.kind == \"buy\") then\n";
    s += "\t\t\t\t\t\tlocal need = math.max(1, q.count or 1)\n";
    s += "\t\t\t\t\t\tlocal hasNow = (" + g + ".Count(user, q.item) >= need) or f.handed == true or f.how == \"denounced\"\n";
    s += "\t\t\t\t\t\tlocal okT, gotT = pcall(function() return Variables.GetGlobal(q.giverTurninVar) end)\n";
    s += "\t\t\t\t\t\tif not okT or (hasNow and (gotT or 0) == 0) or ((not hasNow) and (gotT or 0) == 1) then\n";
    s += "\t\t\t\t\t\t\tneedSync = true\n";
    s += "\t\t\t\t\t\t\tbreak\n";
    s += "\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tif q ~= nil and q.clues ~= nil then\n";
    s += "\t\t\t\t\tlocal f = (" + g + ".state.quests or {})[qid] or {}\n";
    s += "\t\t\t\t\tfor _, c in ipairs(q.clues) do\n";
    s += "\t\t\t\t\t\tif c.soul == npcName and c.var ~= nil then\n";
    s += "\t\t\t\t\t\t\tlocal want = (f.accepted == true and not f.done and not f.heard and not (f.clues ~= nil and f.clues[c.soul] == true)) and 1 or 0\n";
    s += "\t\t\t\t\t\t\tlocal okV, gotV = pcall(function() return Variables.GetGlobal(c.var) end)\n";
    s += "\t\t\t\t\t\t\tif not okV or gotV ~= want then needSync = true; break end\n";
    s += "\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\t\tif needSync then break end\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif needSync then pcall(" + g + ".QuestFlags) end\n";
    s += "\t\tlocal ok, can = pcall(function() return npc.actor:CanTalk(user.id) end)\n";
    s += "\t\tlocal said = ok and tostring(can) or (\"raised \" .. tostring(can))\n";
    s += "\t\t" + g + ".LogOnce(\"cantalk \" .. npcName .. \" \" .. said,\n";
    s += "\t\t\t\"BRIDGE quest CanTalk on \" .. npcName .. \" -> \" .. said)\n";
    s += "\tend\n";
    s += "\n";
    s += "\t-- Give way to real dialogue, whoever's it is: a soul the game offers its own\n";
    s += "\t-- Talk for has something to say and gets to say it, whether that is a shipped\n";
    s += "\t-- line, a trader's counter, or the errand this mod's own quest gave them. Our\n";
    s += "\t-- held dialogue cannot be what put the prompt there, because every one of its\n";
    s += "\t-- entries is gated on the talking global and that is only up mid-conversation.\n";
    s += "\t-- Greyed out counts too: the game grey out its prompt for a crime or a fight,\n";
    s += "\t-- and a second prompt that works when the first does not would be a way round.\n";
    s += "\tfor i = 1, #output do\n";
    s += "\t\tif output[i].action == " + g + ".action then\n";
    s += "\t\t\t" + g + ".LogOnce(npcName,\n";
    s += "\t\t\t\t\"leaving the base talk option alone on \" .. npcName)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\n";
    s += "\t-- Non-quest NPCs do not respond to chat requests while asleep.\n";
    s += "\tif " + g + ".questsBySoul[npcName] == nil and npc.soul ~= nil and npc.soul.HasScriptContext ~= nil then\n";
    s += "\t\tlocal okS, asleep = pcall(function() return npc.soul:HasScriptContext(\"speech_sleeping\") end)\n";
    s += "\t\tif okS and asleep == true then return end\n";
    s += "\tend\n";
    s += "\n";
    s += "\t-- In Tier 1 (file-only mod, no companion app running), non-quest townsfolk do not\n";
    s += "\t-- offer a free-form Chat prompt; quest givers/holders/etc. are already served by\n";
    s += "\t-- native Skald Talk above. Tier 1 Q&A NPCs (qaNpcs) still get Chat without the app.\n";
    s += "\tif not " + g + ".RefreshAppAlive() and " + g + ".qaNpcs[npcName] == nil then return end\n";
    s += "\n";
    s += "\t-- This soul is one the conversation would be offered on, so the app is told\n";
    s += "\t-- they are being looked at. Before the firstFast return, which is most frames.\n";
    s += "\tpcall(" + g + ".Look, npc, user)\n";
    s += "\n";
    s += "\t-- firstFast asks only whether anything at all is on offer and stops at the\n";
    s += "\t-- first hit, so appending a second entry there would break the contract.\n";
    s += "\tif firstFast and #output > 0 then return end\n";
    s += "\n";
    s += "\t-- The giver of a favour still to be taken up gets the favour's own prompt; the\n";
    s += "\t-- save decides, so it goes out when the errand is accepted and never comes back\n";
    s += "\t-- once it is done -- and on a chain it lights again when the next link comes\n";
    s += "\t-- due (QuestOfferable). Holders and everyone else keep the plain one.\n";
    s += "\tlocal hint = " + g + ".hint\n";
    s += "\tpcall(function()\n";
    s += "\t\tfor _, qid in ipairs(" + g + ".questsBySoul[npcName] or {}) do\n";
    s += "\t\t\tlocal q = " + g + ".quests[qid]\n";
    s += "\t\t\tif q ~= nil and q.giver == npcName and " + g + ".QuestOfferable(qid) then\n";
    s += "\t\t\t\thint = " + g + ".favourHint\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\n";
    s += "\t-- uiOrder and interaction copy the base game's talk entry, so the prompt reads\n";
    s += "\t-- and sits where a player already expects one.\n";
    s += "\tAddInteractorAction(output, false, Action()\n";
    s += "\t\t:hint(hint)\n";
    s += "\t\t:action(" + g + ".action)\n";
    s += "\t\t:uiOrder(0)\n";
    s += "\t\t:interaction(inr_talk)\n";
    s += "\t\t:func(" + g + ".OnConversation)\n";
    s += "\t\t:enabled(true))\n";
    s += "end\n";
    s += "\n";
    s += "-- The game rules' start-of-level callback, which the engine makes once the level is\n";
    s += "-- up rather than while it is arriving. Patched again whenever the table is a new one,\n";
    s += "-- since the rules script may be run afresh for a level. False when there is nothing\n";
    s += "-- to patch yet.\n";
    s += "function " + g + ".PatchRules()\n";
    s += "\tlocal rules = rawget(_G, \"SinglePlayer\")\n";
    s += "\tif type(rules) ~= \"table\" or type(rules.Server) ~= \"table\" or type(rules.Server.OnStartLevel) ~= \"function\" then\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\tif " + g + ".rulesTable == rules then return true end\n";
    s += "\t" + g + ".rulesTable = rules\n";
    s += "\tlocal baseStart = rules.Server.OnStartLevel\n";
    s += "\trules.Server.OnStartLevel = function(self, ...)\n";
    s += "\t\tpcall(" + g + ".OnWorld, \"OnStartLevel\", self)\n";
    s += "\t\treturn baseStart(self, ...)\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"patched SinglePlayer.Server.OnStartLevel\")\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    s += g + ".actionWrappers = " + g + ".actionWrappers or {}\n";
    s += g + ".inOnAction = false\n";
    s += "\n";
    s += "function " + g + ".MakeActionWrapper(base)\n";
    s += "\tlocal fn = function(self, action, activation, value)\n";
    s += "\t\tif " + g + ".inOnAction then\n";
    s += "\t\t\tif type(base) == \"function\" then return base(self, action, activation, value) end\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".inOnAction = true\n";
    s += "\t\tpcall(" + g + ".AutoHeartbeat, \"OnAction\")\n";
    // The console pump's surest heartbeat: Client.OnUpdate never came on the Windows laptop and GetActions
    // comes only with something usable in view, but every key the player presses lands here
    // (measured 5 Oct 2026: a loaded world sat three minutes with the pump unarmed until a
    // key was pressed). Cheap while the chain lives; Console returns at once then.
    s += "\t\tpcall(" + g + ".Console, \"OnAction\")\n";
    // And the quest watch's, for the loop a load wiped (WatchArm); a comparison of two
    // numbers while it lives.
    s += "\t\tpcall(" + g + ".WatchArm, \"OnAction\")\n";
    s += "\t\tpcall(" + g + ".RayArm, self)\n";
    // Ours stop here; everything else goes on to the shipped handler. An error in ours
    // counts as not ours, so the game is never denied an action by a bug in this file.
    s += "\t\tlocal ok, taken = pcall(" + g + ".OnPlayerAction, action, activation, value)\n";
    s += "\t\tif ok and taken == true then\n";
    s += "\t\t\t" + g + ".inOnAction = false\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tif type(base) ~= \"function\" then\n";
    s += "\t\t\t" + g + ".inOnAction = false\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tlocal okBase, r1, r2, r3 = pcall(base, self, action, activation, value)\n";
    s += "\t\t" + g + ".inOnAction = false\n";
    s += "\t\tif not okBase then\n";
    s += "\t\t\t" + g + ".Log(\"  base OnAction raised \" .. tostring(r1))\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\treturn r1, r2, r3\n";
    s += "\tend\n";
    s += "\t" + g + ".actionWrappers[fn] = true\n";
    s += "\treturn fn\n";
    s += "end\n";
    s += "\n";
    // Defends against other mods overwriting Player.OnAction after init or hooking the
    // spawned player instance's OnAction directly at OnGameplayStarted. Re-wraps on top
    // so Moonshine always receives its exclusive typing map keys (mtype_*) and chains
    // non-Moonshine actions cleanly without double-running (guarded by inOnAction).
    s += "function " + g + ".EnsureActionHook(who)\n";
    s += "\tif Player ~= nil and type(Player.OnAction) == \"function\" and not " + g + ".actionWrappers[Player.OnAction] then\n";
    s += "\t\tPlayer.OnAction = " + g + ".MakeActionWrapper(Player.OnAction)\n";
    s += "\t\tPlayer.moonshineActionPatched = true\n";
    s += "\t\t" + g + ".Log(\"re-patched Player.OnAction (replaced by another mod)\")\n";
    s += "\tend\n";
    s += "\tlocal ent = who\n";
    s += "\tif ent == nil then ent = " + g + ".Player() end\n";
    s += "\tif ent ~= nil and ent ~= Player and type(ent) == \"table\" then\n";
    s += "\t\tlocal cur = ent.OnAction\n";
    s += "\t\tif type(cur) == \"function\" and not " + g + ".actionWrappers[cur] then\n";
    s += "\t\t\tent.OnAction = " + g + ".MakeActionWrapper(cur)\n";
    s += "\t\t\t" + g + ".Log(\"re-patched player.OnAction (instance hook from another mod)\")\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "-- Returns how many classes are still waiting to be patched.\n";
    s += "function " + g + ".Install()\n";
    s += "\tlocal pending = 0\n";
    // Wrapped the same way the NPC classes are, and for the same reason: the shipped
    // function has to keep running, since the pause menu and anything else the engine
    // routes through it are not ours to break.
    s += "\tif Player == nil or Player.OnAction == nil then\n";
    s += "\t\tpending = pending + 1\n";
    s += "\telseif not Player.moonshineActionPatched then\n";
    s += "\t\tPlayer.moonshineActionPatched = true\n";
    s += "\t\tPlayer.OnAction = " + g + ".MakeActionWrapper(Player.OnAction)\n";
    s += "\t\t" + g + ".Log(\"patched Player.OnAction\")\n";
    s += "\tend\n";
    // The save hooks, wrapped the same way. The shipped Player:OnSaveAI puts self.AI on
    // the table and OnLoadAI takes it back, but the build never calls either on the
    // player; the engine's own script-proxy pair, OnSave/OnLoad, is what fires (measured
    // on every save and load of the spike), so both pairs are wrapped (or defined, since
    // Player has no OnSave/OnLoad), each labelled, and the log says which one ran. Ours
    // run after the shipped body and are pcall'd, so a fault in the store can never cost
    // the player a save.
    s += "\tif Player == nil then\n";
    s += "\t\tpending = pending + 1\n";
    s += "\telseif not Player.moonshineSavePatched then\n";
    s += "\t\tPlayer.moonshineSavePatched = true\n";
    s += "\t\tlocal function wrapSave(name)\n";
    s += "\t\t\tlocal base = Player[name]\n";
    s += "\t\t\tPlayer[name] = function(self, save)\n";
    s += "\t\t\t\tif base ~= nil then base(self, save) end\n";
    s += "\t\t\t\tlocal ok, err = pcall(" + g + ".OnSave, save, name)\n";
    s += "\t\t\t\tif not ok then " + g + ".Log(\"BRIDGE state save raised \" .. tostring(err)) end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tlocal function wrapLoad(name)\n";
    s += "\t\t\tlocal base = Player[name]\n";
    s += "\t\t\tPlayer[name] = function(self, saved)\n";
    s += "\t\t\t\tif base ~= nil then base(self, saved) end\n";
    s += "\t\t\t\tlocal ok, err = pcall(" + g + ".OnLoad, saved, name)\n";
    s += "\t\t\t\tif not ok then " + g + ".Log(\"BRIDGE state load raised \" .. tostring(err)) end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\twrapSave(\"OnSaveAI\")\n";
    s += "\t\twrapLoad(\"OnLoadAI\")\n";
    s += "\t\twrapSave(\"OnSave\")\n";
    s += "\t\twrapLoad(\"OnLoad\")\n";
    // The player's spawn-time callbacks are the one sure sign a world has arrived, since
    // no load hook fired for the player on the Windows laptop and timers armed before a world never run.
    s += "\t\tlocal function wrapArrive(name)\n";
    s += "\t\t\tlocal base = Player[name]\n";
    s += "\t\t\tif base == nil then return end\n";
    s += "\t\t\tPlayer[name] = function(self, ...)\n";
    s += "\t\t\t\tpcall(" + g + ".OnWorld, name, self)\n";
    s += "\t\t\t\treturn base(self, ...)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\twrapArrive(\"OnInit\")\n";
    s += "\t\twrapArrive(\"OnSpawn\")\n";
    s += "\t\twrapArrive(\"OnReset\")\n";
    // An entity timer on the player, armed from OnInit (see OnWorld), lands here if
    // entity timers outlive the end of loading where script timers do not.
    // Per-frame control in a world: the engine calls Client.OnUpdate on an entity script
    // that has one. It is the autopilot's clock, and nothing else runs from it.
    s += "\t\tif type(Player.Client) == \"table\" then\n";
    s += "\t\t\tlocal baseUpdate = Player.Client.OnUpdate\n";
    s += "\t\t\tPlayer.Client.OnUpdate = function(self, frameTime)\n";
    s += "\t\t\t\tlocal a = " + g + ".auto\n";
    s += "\t\t\t\tif a.dueAt ~= nil or a.polling or a.awaitLoad or not " + g + ".heartbeatSources.OnUpdate then\n";
    s += "\t\t\t\t\tpcall(" + g + ".AutoHeartbeat, \"OnUpdate\")\n";
    s += "\t\t\t\tend\n";
    // The console pump's chance to arm once the player is in the world and moving; a
    // comparison of two numbers per frame while the chain lives (Console).
    s += "\t\t\t\tpcall(" + g + ".Console, \"OnUpdate\")\n";
    s += "\t\t\t\tif baseUpdate ~= nil then return baseUpdate(self, frameTime) end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tlocal baseTimer = Player.OnTimer\n";
    s += "\t\tPlayer.OnTimer = function(self, timerId, msec)\n";
    s += "\t\t\tif timerId == 31337 then pcall(" + g + ".OnWorld, \"OnTimer\") end\n";
    s += "\t\t\tif timerId == 31338 then\n";
    s += "\t\t\t\tpcall(" + g + ".WatchArm, \"OnTimer\")\n";
    s += "\t\t\t\tpcall(" + g + ".Console, \"OnTimer\")\n";
    s += "\t\t\t\tif " + g + ".watchDoubt and self ~= nil and self.SetTimer ~= nil then pcall(function() self:SetTimer(31338, 2500) end) end\n";
    s += "\t\t\tend\n";
    s += "\t\t\tif baseTimer ~= nil then return baseTimer(self, timerId, msec) end\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"patched Player.OnSaveAI, OnLoadAI, OnSave, OnLoad, OnInit, OnSpawn, OnReset, OnTimer\")\n";
    s += "\tend\n";
    // The game rules' start-of-level callback, which the engine makes once the level is
    // up rather than while it is arriving.
    // The flag is ours, not a field on the rules table: a field read there came back
    // truthy on a fresh table (an __index fallback, presumably) and the patch was skipped.
    s += "\tif " + g + ".PatchRules() == false then pending = pending + 1 end\n";
    s += "\tfor _, className in ipairs(" + g + ".classNames) do\n";
    s += "\t\tlocal class = _G[className]\n";
    s += "\t\tif class == nil or class.GetActions == nil then\n";
    s += "\t\t\tpending = pending + 1\n";
    s += "\t\telseif not class.moonshinePatched then\n";
    s += "\t\t\tlocal base = class.GetActions\n";
    s += "\t\t\tclass.moonshinePatched = true\n";
    s += "\t\t\tclass.GetActions = function(npc, user, firstFast)\n";
    s += "\t\t\t\tpcall(" + g + ".AutoHeartbeat, \"GetActions\")\n";
    s += "\t\t\t\tpcall(" + g + ".Console, \"GetActions\")\n";
    s += "\t\t\t\tpcall(" + g + ".UpdateDanceSkaldState, npc, user, firstFast)\n";
    s += "\t\t\t\tlocal output = base(npc, user, firstFast)\n";
    s += "\t\t\t\t" + g + ".AddConversationAction(npc, user, firstFast, output)\n";
    s += "\t\t\t\treturn output\n";
    s += "\t\t\tend\n";
    s += "\t\t\t" + g + ".Log(\"patched \" .. className)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal dogClass = rawget(_G, \"Dog\")\n";
    s += "\tif type(dogClass) == \"table\" and type(dogClass.GetActions) == \"function\" and not dogClass.moonshinePatched then\n";
    s += "\t\tlocal baseDog = dogClass.GetActions\n";
    s += "\t\tdogClass.moonshinePatched = true\n";
    s += "\t\tdogClass.GetActions = function(dog, user, firstFast)\n";
    s += "\t\t\tpcall(" + g + ".AutoHeartbeat, \"GetActions\")\n";
    s += "\t\t\tpcall(" + g + ".Console, \"GetActions\")\n";
    s += "\t\t\tlocal output = baseDog(dog, user, firstFast)\n";
    s += "\t\t\tpcall(" + g + ".AddDogAction, dog, user, firstFast, output)\n";
    s += "\t\t\treturn output\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"patched Dog\")\n";
    s += "\tend\n";
    s += "\tfor _, propCls in ipairs({\"AnimDoor\", \"Door\", \"Stash\", \"PickableItem\"}) do\n";
    s += "\t\tlocal pc = rawget(_G, propCls)\n";
    s += "\t\tif type(pc) == \"table\" and type(pc.GetActions) == \"function\" and not pc.moonshineWakePatched then\n";
    s += "\t\t\tlocal basePc = pc.GetActions\n";
    s += "\t\t\tpc.moonshineWakePatched = true\n";
    s += "\t\t\tpc.GetActions = function(ent, user, firstFast)\n";
    s += "\t\t\t\tpcall(" + g + ".WatchArm, \"GetActions\")\n";
    s += "\t\t\t\tpcall(" + g + ".Console, \"GetActions\")\n";
    s += "\t\t\t\treturn basePc(ent, user, firstFast)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // Hook DiceInteractor so looking at the Hole in the Wall dice board while Dicer Yara's
    // quest stage is active always exposes a secondary "Talk to Dicer Yara" prompt.
    s += "\tlocal diceCls = rawget(_G, \"DiceInteractor\")\n";
    s += "\tif type(diceCls) == \"table\" and type(diceCls.GetActions) == \"function\" and not diceCls.moonshinePatched then\n";
    s += "\t\tlocal baseDice = diceCls.GetActions\n";
    s += "\t\tdiceCls.moonshinePatched = true\n";
    s += "\t\tdiceCls.GetActions = function(ent, user, firstFast)\n";
    s += "\t\t\tlocal output = baseDice(ent, user, firstFast) or {}\n";
    s += "\t\t\tpcall(" + g + ".AddDiceTalkAction, ent, user, firstFast, output)\n";
    s += "\t\t\treturn output\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"patched DiceInteractor\")\n";
    s += "\tend\n";
    s += "\tpcall(function() if " + g + ".MuttCareInstall then " + g + ".MuttCareInstall() end end)\n";
    s += "\treturn pending\n";
    s += "end\n";
    s += "\n";
    s += "-- The mod entry point runs while the main menu is still loading, so the entity\n";
    s += "-- classes are usually but not certainly registered by now. The budget is\n";
    s += "-- generous because the menu can sit idle for as long as the player likes.\n";
    s += "function " + g + ".InstallWhenReady(attempt)\n";
    s += "\tattempt = attempt or 1\n";
    s += "\tif " + g + ".Install() == 0 then\n";
    s += "\t\t" + g + ".Log(\"conversation option ready after \" .. attempt .. \" attempt(s)\")\n";
    s += "\t\tpcall(function() if Script ~= nil and Script.SetTimer ~= nil then Script.SetTimer(500, function() pcall(" + g + ".IsBakedVoice, \"__preload__\") end) end end)\n";
    s += "\t\tpcall(function() " + g + ".QuestProbe(\"install\", nil, nil) end)\n";
    s += "\t\tlocal autoOk, autoErr = pcall(" + g + ".Autopilot)\n";
    s += "\t\tif not autoOk then " + g + ".Log(\"BRIDGE auto raised \" .. tostring(autoErr)) end\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif attempt >= 900 then\n";
    s += "\t\t" + g + ".Log(\"giving up: NPC entity classes never appeared\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".installAttempt = attempt + 1\n";
    s += "\tScript.SetTimer(1000, " + g + ".Retry)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Retry()\n";
    s += "\t" + g + ".InstallWhenReady(" + g + ".installAttempt)\n";
    s += "end\n";
    s += "\n";
    // A second generation is a hot reload into a game already installed: the console
    // commands are registered again (a new one is then live; the rest overwrite
    // themselves), the entity classes are patched if any were missed, and the install's
    // one-time work -- the disk setting, the typing map, the autopilot -- is left alone.
    // The patched handlers look their functions up by name on this table at call time,
    // so the new bodies take from the next key press and the next tick.
    s += "if " + g + ".hotGen > 1 then\n";
    s += "\tpcall(" + g + ".ConsoleRegister)\n";
    s += "\tpcall(" + g + ".Install)\n";
    s += "\tpcall(" + g + ".RayArm)\n";
    s += "\tif " + g + ".stickMode then pcall(" + g + ".StickArm) end\n";
    s += "\tpcall(function() Script.LoadScript(\"Scripts/mods/moonshine_autopilot.lua\") end)\n";
    s += "\tpcall(function() Script.LoadScript(\"Scripts/mods/moonshine_butterfly_flowers.lua\") end)\n";
    s += "\tpcall(function() Script.LoadScript(\"Scripts/mods/moonshine_butterflies.lua\") end)\n";
    s += "\tpcall(function() Script.LoadScript(\"Scripts/mods/moonshine_wildlife.lua\") end)\n";
    s += "\tpcall(function() Script.LoadScript(\"Scripts/mods/moonshine_mutt_care.lua\") end)\n";
    s += "\tpcall(function() if " + g + ".AutopilotArmMaps then " + g + ".AutopilotArmMaps() end end)\n";
    s += "\t" + g + ".Log(\"BRIDGE hot lua generation \" .. " + g + ".hotGen .. \" loaded, \" .. " +
         g + ".soulCount .. \" named souls; functions and constants replaced, state kept\")\n";
    s += "\treturn\n";
    s += "end\n";
    s += g + ".Log(\"script loaded, \" .. " + g + ".soulCount .. \" named souls\")\n";
    s += g + ".DiskStart()\n";
    s += "pcall(" + g + ".ConsoleRegister)\n";
    s += "pcall(" + g + ".LoadTyping)\n";
    s += "pcall(function() Script.LoadScript(\"Scripts/mods/moonshine_autopilot.lua\") end)\n";
    s += "pcall(function() Script.LoadScript(\"Scripts/mods/moonshine_butterfly_flowers.lua\") end)\n";
    s += "pcall(function() Script.LoadScript(\"Scripts/mods/moonshine_butterflies.lua\") end)\n";
    s += "pcall(function() Script.LoadScript(\"Scripts/mods/moonshine_wildlife.lua\") end)\n";
    s += "pcall(function() Script.LoadScript(\"Scripts/mods/moonshine_mutt_care.lua\") end)\n";
    s += g + ".InstallWhenReady()\n";
}

}  // namespace detail
}  // namespace kcd2
