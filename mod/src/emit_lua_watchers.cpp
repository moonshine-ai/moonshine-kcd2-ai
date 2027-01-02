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

void append_lua_watchers(std::string& s, const std::string& g, const std::string& modid,
                         const std::vector<LocateSoul>& locate_souls) {
    s += "function " + g + ".Player()\n";
    s += "\tlocal p = " + g + ".user\n";
    s += "\tif p == nil or p.inventory == nil then p = rawget(_G, \"player\") end\n";
    s += "\treturn p\n";
    s += "end\n";
    s += "\n";
    // Whether the player is Henry. The game has a second playable soul, Godwin
    // (player_bohuta in Libs/Tables/player.xml, soul 4666cffb-...), who takes the controls
    // for the interludes of Wedding Crashers, Divine Messenger and the Kuttenberg raid; the
    // row that makes him the player turns the game's own quest givers, fast travel and
    // clothes-changing off (QuestGiversEnabled="false"), and his part is played among souls
    // this mod renames (the Zhelejov inn and barn, the Uzhitz tailor's). Every mod quest
    // graph binds its player asset to Henry's soul and the app's approach prose names
    // Henry, so while he is not the player nothing of ours should be offered: no Talk, no
    // look-ahead, no hail, no watch. The player entity is the same global either way; what
    // differs is the soul in it, read by its ui name key (GetNameStringId: char_26_uiName
    // for Henry, char_BOHUTA_uiName for Godwin, the skald_character rows). Henry's key has
    // not been read off a live player, so the test is for the other man and fails open:
    // a key the list does not name, an empty one, or a soul that will not say, is Henry.
    // Read at most once a second, since GetActions asks every frame, and said in the log
    // when the answer changes (and the first time), so a session's log carries the key.
    s += g + ".otherPlayers = { \"bohuta\" }\n";
    s += g + ".playerWho = nil\n";
    s += g + ".playerWhoAt = -1\n";
    s += "function " + g + ".IsHenry(p)\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tif " + g + ".playerWho ~= nil and now >= " + g + ".playerWhoAt and now - " + g + ".playerWhoAt < 1 then\n";
    s += "\t\treturn " + g + ".playerWho == \"henry\"\n";
    s += "\tend\n";
    s += "\tif p == nil or p.soul == nil then p = rawget(_G, \"player\") end\n";
    s += "\tlocal key = nil\n";
    s += "\tpcall(function() if p ~= nil and p.soul ~= nil then key = p.soul:GetNameStringId() end end)\n";
    s += "\tlocal who = \"henry\"\n";
    s += "\tif type(key) == \"string\" then\n";
    s += "\t\tlocal low = string.lower(key)\n";
    s += "\t\tfor _, other in ipairs(" + g + ".otherPlayers) do\n";
    s += "\t\t\tif string.find(low, other, 1, true) ~= nil then who = other end\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // The game's own word for it, where the soul will answer for a Game-class context.
    s += "\tif who == \"henry\" then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tif p ~= nil and p.soul ~= nil and p.soul:HasScriptContext(\"player_bohuta\") == true then who = \"bohuta\" end\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tif who ~= " + g + ".playerWho then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE player \" .. who .. \" name=\" .. tostring(key))\n";
    s += "\tend\n";
    s += "\t" + g + ".playerWho = who\n";
    s += "\t" + g + ".playerWhoAt = now\n";
    s += "\treturn who == \"henry\"\n";
    s += "end\n";
    s += "\n";
    // How many of an item class someone carries, or -1 when it cannot be asked. No class
    // (a travel's) is none carried.
    s += "function " + g + ".Count(who, item)\n";
    s += "\tif item == nil or item == \"\" then return 0 end\n";
    s += "\tif who == nil or who.inventory == nil then return -1 end\n";
    s += "\tlocal ok, got = pcall(function() return who.inventory:GetCountOfClass(item) end)\n";
    s += "\tif ok and type(got) == \"number\" then return got end\n";
    s += "\treturn -1\n";
    s += "end\n";
    s += "\n";
    // Moves n of the item from one inventory to another, the way ItemUtils.GiveItem
    // does it, and says how many went. MoveItemOfClass takes the receiving inventory's
    // id, the class, the amount, and whether to say so on screen. MoveOne is the old
    // name for one.
    s += "function " + g + ".MoveN(from, to, item, n)\n";
    s += "\tif from == nil or to == nil or from.inventory == nil or to.inventory == nil then\n";
    s += "\t\treturn 0\n";
    s += "\tend\n";
    s += "\tlocal ok, got = pcall(function()\n";
    s += "\t\treturn from.inventory:MoveItemOfClass(to.inventory:GetId(), item, n, true)\n";
    s += "\tend)\n";
    s += "\tif not ok then\n";
    s += "\t\t" + g + ".Log(\"  MoveItemOfClass raised \" .. tostring(got))\n";
    s += "\t\treturn 0\n";
    s += "\tend\n";
    s += "\tif type(got) == \"number\" then return got end\n";
    s += "\treturn 0\n";
    s += "end\n";
    s += "function " + g + ".MoveOne(from, to, item)\n";
    s += "\treturn " + g + ".MoveN(from, to, item, 1)\n";
    s += "end\n";
    s += "\n";
    // The rows of an item class in someone's pocket, freshest first: { id, health, amount }
    // each, the way the game stacks them (one row per class and health; health on 0..1).
    // inventory:GetInventoryTable() lists the wuids and ItemManager.GetItem(wuid) is
    // { health, amount, id, class, entity } (scripts/autopilot/health_probe.lua, 6 Oct
    // 2026). nil when the pocket cannot be read that way.
    s += "function " + g + ".Rows(who, item)\n";
    s += "\tif who == nil or who.inventory == nil or item == nil or item == \"\" then return nil end\n";
    s += "\tlocal ok, list = pcall(function() return who.inventory:GetInventoryTable() end)\n";
    s += "\tif not ok or type(list) ~= \"table\" then return nil end\n";
    s += "\tlocal out = {}\n";
    s += "\tfor _, wuid in ipairs(list) do\n";
    s += "\t\tlocal got, it = pcall(function() return ItemManager.GetItem(wuid) end)\n";
    s += "\t\tif got and type(it) == \"table\" and it.class == item and (it.amount or 0) > 0 then\n";
    s += "\t\t\tout[#out + 1] = { id = wuid, health = tonumber(it.health) or 0, amount = it.amount }\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\ttable.sort(out, function(a, b) return a.health > b.health end)\n";
    s += "\treturn out\n";
    s += "end\n";
    s += "\n";
    // How many of the item at or above a freshness, for a find that wants them fresh
    // (quest.minHealth; Joan's marigolds from the meadow). No threshold is the plain
    // count, and so is a pocket that cannot be read by rows, rather than refusing a
    // hand-in over a reading the game would not give.
    s += "function " + g + ".CountFresh(who, item, min)\n";
    s += "\tif min == nil or min <= 0 then return " + g + ".Count(who, item) end\n";
    s += "\tlocal rows = " + g + ".Rows(who, item)\n";
    s += "\tif rows == nil then return " + g + ".Count(who, item) end\n";
    s += "\tlocal n = 0\n";
    s += "\tfor _, r in ipairs(rows) do if r.health >= min then n = n + r.amount end end\n";
    s += "\treturn n\n";
    s += "end\n";
    s += "\n";
    // Takes n of the item from one pocket to another, freshest first and none below the
    // threshold, and says how many went. The by-class movers (MoveItemOfClass,
    // DeleteItemOfClass) draw from the stalest row first, which is the opposite of what a
    // giver who asked for fresh ones should get; ItemManager.RemoveItem takes a whole row
    // (inventory:DeleteItem(wuid) answers and removes nothing), so a row bigger than the
    // need is removed and the rest made back at its own health. The receiver's are made
    // at the health they had.
    s += "function " + g + ".TakeFresh(from, to, item, min, n)\n";
    s += "\tlocal rows = " + g + ".Rows(from, item)\n";
    s += "\tif rows == nil then return 0 end\n";
    s += "\tlocal left = n\n";
    s += "\tfor _, r in ipairs(rows) do\n";
    s += "\t\tif left <= 0 then break end\n";
    s += "\t\tif r.health >= (min or 0) then\n";
    s += "\t\t\tlocal take = math.min(r.amount, left)\n";
    s += "\t\t\tlocal ok, err = pcall(function() ItemManager.RemoveItem(r.id) end)\n";
    s += "\t\t\tif not ok then\n";
    s += "\t\t\t\t" + g + ".Log(\"  RemoveItem raised \" .. tostring(err))\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\tif r.amount > take then pcall(function() from.inventory:CreateItem(item, r.health, r.amount - take) end) end\n";
    s += "\t\t\t\tif to ~= nil and to.inventory ~= nil then pcall(function() to.inventory:CreateItem(item, r.health, take) end) end\n";
    s += "\t\t\t\tleft = left - take\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif n - left > 0 then pcall(function() Game.ShowItemsTransfer(item, -(n - left)) end) end\n";
    s += "\treturn n - left\n";
    s += "end\n";
    s += "\n";
    // Alms (notes.md, 6 Oct 2026: beggars always accept food, clothing -- and wear it -- and
    // groschen; behaviors.md 6.4). The classes are the shipped tables' and ride as
    // Scripts/mods/moonshine_alms.lua in the Data pak (scripts/kcd2_alms_classes.py), a
    // table of food classes with prices and garments with price and group, loaded here
    // once; without it nothing is offered and nothing moves.
    //
    // AlmsHave reads Henry's pocket once at the begin line and says what he could give, as
    // letters: m for a purse of three groschen or more, f for any food, c for any garment
    // of the tables'. The game has no bind that says what is worn (ItemManager.GetItem is
    // amount, class, entity, health, id and no more; scripts/autopilot/alms_pick_probe.lua,
    // 15 Nov 2026), so which garment goes is not the mod's to pick: the player picks it in
    // the game's own item selection (AlmsPickOpen) once the conversation has closed. Until
    // 15 Nov 2026 the c stood for a spare -- two garments of one group, the cheaper going --
    // and with no doubled group in his pocket the row never appeared (bugs.txt). The app
    // reads the letters off the begin line (alms=mfc) and offers a row for each.
    s += g + ".almsLoaded = false\n";
    s += "function " + g + ".AlmsTable()\n";
    s += "\tif not " + g + ".almsLoaded then\n";
    s += "\t\t" + g + ".almsLoaded = true\n";
    s += "\t\tif rawget(_G, \"MoonshineAlms\") == nil then\n";
    s += "\t\t\tpcall(function() Script.LoadScript(\"Scripts/mods/moonshine_alms.lua\") end)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal t = rawget(_G, \"MoonshineAlms\")\n";
    s += "\tif type(t) ~= \"table\" or type(t.food) ~= \"table\" or type(t.clothes) ~= \"table\" then return nil end\n";
    s += "\treturn t\n";
    s += "end\n";
    s += "\n";
    // Henry's rows that are food or garments: { class, price, amount, group } each.
    s += "function " + g + ".AlmsRows(who)\n";
    s += "\tlocal t = " + g + ".AlmsTable()\n";
    s += "\tif t == nil or who == nil or who.inventory == nil then return nil end\n";
    s += "\tlocal ok, list = pcall(function() return who.inventory:GetInventoryTable() end)\n";
    s += "\tif not ok or type(list) ~= \"table\" then return nil end\n";
    s += "\tlocal food, clothes = {}, {}\n";
    s += "\tfor _, wuid in ipairs(list) do\n";
    s += "\t\tlocal got, it = pcall(function() return ItemManager.GetItem(wuid) end)\n";
    s += "\t\tif got and type(it) == \"table\" and (it.amount or 0) > 0 then\n";
    s += "\t\t\tlocal price = t.food[it.class]\n";
    s += "\t\t\tif price ~= nil then food[#food + 1] = { class = it.class, price = price, amount = it.amount } end\n";
    s += "\t\t\tlocal g = t.clothes[it.class]\n";
    s += "\t\t\tif g ~= nil then clothes[#clothes + 1] = { class = it.class, price = g[1], amount = it.amount, group = g[2] } end\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\ttable.sort(food, function(a, b) return a.price < b.price end)\n";
    s += "\ttable.sort(clothes, function(a, b) return a.price < b.price end)\n";
    s += "\treturn food, clothes\n";
    s += "end\n";
    s += "\n";
    // The spare garment, if any: the cheapest row of a group Henry carries two of (two
    // rows, or one row of two). No longer what decides the row (AlmsHave) or what goes
    // (AlmsPickOpen); the guess for a game without the item selection bind.
    s += "function " + g + ".AlmsSpare(clothes)\n";
    s += "\tlocal seen = {}\n";
    s += "\tfor _, c in ipairs(clothes) do\n";
    s += "\t\tif c.amount >= 2 then return c end\n";
    s += "\t\tif seen[c.group] ~= nil then return seen[c.group] end\n";
    s += "\t\tseen[c.group] = c\n";
    s += "\tend\n";
    s += "\treturn nil\n";
    s += "end\n";
    s += "\n";
    s += g + ".almsGroschen = 3\n";
    s += "function " + g + ".AlmsHave(user)\n";
    s += "\tlocal p = user\n";
    s += "\tif p == nil or p.inventory == nil then p = " + g + ".Player() end\n";
    s += "\tlocal food, clothes = " + g + ".AlmsRows(p)\n";
    s += "\tif food == nil then return \"\" end\n";
    s += "\tlocal out = \"\"\n";
    s += "\tlocal ok, money = pcall(function() return p.inventory:GetMoney() end)\n";
    // inventory:GetMoney() reads in groschen, with a decimal (6380.7 on the Windows laptop's save).
    s += "\tif ok and type(money) == \"number\" and money >= " + g + ".almsGroschen then out = out .. \"m\" end\n";
    s += "\tif #food > 0 then out = out .. \"f\" end\n";
    s += "\tif #clothes > 0 then out = out .. \"c\" end\n";
    s += "\treturn out\n";
    s += "end\n";
    s += "\n";
    // " alms=<letters>" for the begin line of a beggar; nothing for anyone else, and
    // nothing when the letters are empty, so the app offers no row it cannot keep.
    s += "function " + g + ".AlmsLine(npc, user)\n";
    s += "\tif npc == nil or not " + g + ".beggars[EntityUtils.GetName(npc)] then return \"\" end\n";
    s += "\tlocal have = " + g + ".AlmsHave(user)\n";
    s += "\tif have == \"\" then return \"\" end\n";
    s += "\treturn \" alms=\" .. have\n";
    s += "end\n";
    s += "\n";
    // @alms <money|food|clothes>: the app's row was picked, so the thing goes. Money by the
    // same transaction the holder's fee uses (deci-groschen, player to soul); food the
    // cheapest he carries, one of it. A garment is the player's to choose: the app closes
    // the conversation on the row, and once it is gone the game's own item selection opens
    // on Henry's clothes (AlmsPickArm); what he picks is moved and put on the beggar
    // (AlmsDress). The log line is what the harness and the eye read.
    s += "function " + g + ".AlmsGive(kind)\n";
    s += "\tlocal npc, p = " + g + ".npc, " + g + ".Player()\n";
    s += "\tif npc == nil or p == nil then return end\n";
    s += "\tlocal name = EntityUtils.GetName(npc)\n";
    s += "\tif kind == \"money\" then\n";
    s += "\t\tlocal pence = " + g + ".almsGroschen * 10\n";
    s += "\t\tlocal ok, err = pcall(function() Shops.DoMoneyTransaction(npc.id, pence, 0) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE alms money \" .. " + g + ".almsGroschen .. \" groschen to \" .. name .. (ok and \"\" or (\" raised \" .. tostring(err))))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif kind == \"clothes\" then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE alms clothes picker armed for \" .. name)\n";
    s += "\t\t" + g + ".AlmsPickArm(npc, 0)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal food = " + g + ".AlmsRows(p)\n";
    s += "\tif food == nil then " + g + ".Log(\"BRIDGE alms \" .. kind .. \" nothing to give: no table\"); return end\n";
    s += "\tlocal pick = nil\n";
    s += "\tif kind == \"food\" then pick = food[1] end\n";
    s += "\tif pick == nil then " + g + ".Log(\"BRIDGE alms \" .. kind .. \" nothing to give\"); return end\n";
    s += "\tlocal moved = " + g + ".MoveOne(p, npc, pick.class)\n";
    s += "\t" + g + ".Log(\"BRIDGE alms \" .. kind .. \" \" .. pick.class .. \" moved \" .. moved .. \" to \" .. name)\n";
    s += "end\n";
    s += "\n";
    // The game's item selection over Henry's clothes. actor:OpenItemSelectionFilter(id,
    // filter) is the bind the trigger scripts use for "use an item here" (TriggerBase.lua:
    // "food.meat.raw"), and it opens its own list -- "Select the item you want to use" --
    // outside any dialogue, over the player's pocket, with the entity it was given the id
    // of getting OnInventoryItemUsed(wuid) on a pick and OnInventoryClosed() when the list
    // goes (after the pick, or on Esc with none). Hung on the player's own table, which
    // defines neither, both arrive (alms_pick_probe.lua, 15 Nov 2026, three passes). The
    // filter is category.type.subtype, alternatives with |, and for armour the type is the
    // armor_type's name (Libs/Tables/item/armor_type.xml, as the forge wardrobe's filters
    // spell it: armor.Hood.*, armor.TunicShort.*); the third token is not read. These are
    // the clothing types, men's -- caps, coifs, hoods, shirts, coats, gloves, hose, shoes,
    // boots, aprons -- and none of the padded, mail or plate a beggar would be robbed for,
    // and no accessory (rings, belts) that would not dress him.
    s += g + ".almsFilter = \"armor.Cap.*|armor.CoifCap.*|armor.Hood.*|armor.LeatherCap.*|armor.TunicShort.*|armor.TunicLong.*|armor.Caftan.*|armor.Pourpoint.*|armor.Coat.*|armor.Waffenrock.*|armor.Habit.*|armor.Gloves.*|armor.HoseJoined.*|armor.HoseLoose.*|armor.HoseSeparate.*|armor.Shoes.*|armor.BootsAnkle.*|armor.BootsKnee.*|armor.LeatherApron.*\"\n";
    // Waits for the conversation to be gone (the beggar's "show me, then" is still being
    // said) a second at a time, as FastTravelArm does, and opens the list; gives up after
    // two minutes.
    s += "function " + g + ".AlmsPickArm(npc, tries)\n";
    s += "\tif not " + g + ".InDialog() and not " + g + ".active then\n";
    s += "\t\t" + g + ".AlmsPickOpen(npc)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif tries >= 120 then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE alms clothes picker given up, the conversation never ended\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(1000, function() " + g + ".AlmsPickArm(npc, tries + 1) end) end)\n";
    s += "end\n";
    // The two callbacks go on the player's table for this one opening and come off it as
    // the list closes; whatever was there before (nothing, in this game) is put back.
    s += "function " + g + ".AlmsPickOpen(npc)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p == nil or npc == nil then return end\n";
    s += "\tlocal name = EntityUtils.GetName(npc)\n";
    // Without the bind (none of the shipped games lacks it), the old guess: the cheaper of
    // a doubled group goes, or nothing.
    s += "\tif p.actor == nil or p.actor.OpenItemSelectionFilter == nil then\n";
    s += "\t\tlocal _, clothes = " + g + ".AlmsRows(p)\n";
    s += "\t\tlocal spare = clothes ~= nil and " + g + ".AlmsSpare(clothes) or nil\n";
    s += "\t\tif spare == nil then " + g + ".Log(\"BRIDGE alms clothes no picker on this game, nothing spare for \" .. name); return end\n";
    s += "\t\t" + g + ".Log(\"BRIDGE alms clothes no picker on this game, the spare goes\")\n";
    s += "\t\t" + g + ".AlmsDress(npc, spare.class)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal wasUsed, wasClosed = rawget(p, \"OnInventoryItemUsed\"), rawget(p, \"OnInventoryClosed\")\n";
    s += "\tlocal picked = false\n";
    s += "\tp.OnInventoryItemUsed = function(self, wuid)\n";
    s += "\t\tif picked then return end\n";
    s += "\t\tpicked = true\n";
    s += "\t\tlocal it = nil\n";
    s += "\t\tpcall(function() it = ItemManager.GetItem(wuid) end)\n";
    s += "\t\tlocal class = type(it) == \"table\" and it.class or nil\n";
    s += "\t\tif class == nil then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE alms clothes picked a row the game cannot read: \" .. tostring(wuid))\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".AlmsDress(npc, class)\n";
    s += "\tend\n";
    s += "\tp.OnInventoryClosed = function(self)\n";
    s += "\t\tp.OnInventoryItemUsed, p.OnInventoryClosed = wasUsed, wasClosed\n";
    s += "\t\tif not picked then " + g + ".Log(\"BRIDGE alms clothes nothing picked for \" .. name) end\n";
    s += "\tend\n";
    s += "\tlocal ok, err = pcall(function() return p.actor:OpenItemSelectionFilter(p.id, " + g + ".almsFilter) end)\n";
    s += "\tif not ok then\n";
    s += "\t\tp.OnInventoryItemUsed, p.OnInventoryClosed = wasUsed, wasClosed\n";
    s += "\t\t" + g + ".Log(\"BRIDGE alms clothes picker raised \" .. tostring(err))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE alms clothes picker open for \" .. name)\n";
    s += "end\n";
    // The picked garment goes over, one of it, and is put on him with
    // actor:EquipInventoryItem, the bind the game's own dressing uses (scripts/autopilot/
    // alms_probe.lua, 6 Oct 2026: moves and the equip call return without raising on a
    // sitting beggar). His thanks are a bark in his voice, the conversation being over: the
    // same line the app would have said in it, in the bubble over his head (Bubble, by the
    // token that is his alone: his Level's almsBark_<soul> asks it of him).
    s += "function " + g + ".AlmsDress(npc, class)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal name = EntityUtils.GetName(npc)\n";
    s += "\tlocal moved = " + g + ".MoveOne(p, npc, class)\n";
    s += "\tlocal worn = \"\"\n";
    s += "\tif moved > 0 and npc.actor ~= nil and npc.actor.EquipInventoryItem ~= nil then\n";
    s += "\t\tlocal wuid = nil\n";
    s += "\t\tlocal rows = " + g + ".Rows(npc, class)\n";
    s += "\t\tif rows ~= nil and rows[1] ~= nil then wuid = rows[1].id end\n";
    s += "\t\tif wuid ~= nil then\n";
    s += "\t\t\tlocal ok, err = pcall(function() npc.actor:EquipInventoryItem(wuid) end)\n";
    s += "\t\t\tworn = ok and \", worn\" or (\", equip raised \" .. tostring(err))\n";
    s += "\t\telse\n";
    s += "\t\t\tworn = \", no row to wear\"\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE alms clothes \" .. class .. \" moved \" .. moved .. \" to \" .. name .. worn)\n";
    s += "\tif moved > 0 then\n";
    s += "\t\tlocal thanks = \"" + lua_escape(kAlmsClothesThanks) + "\"\n";
    s += "\t\tlocal voice = " + g + ".beggars[name] == \"female\" and \"female\" or \"male\"\n";
    s += "\t\t" + g + ".VoiceScripted(\"" + lua_escape(thanks_key(modid)) + "\", voice, thanks, name)\n";
    s += "\t\t" + g + ".Bubble(" + g + ".thanksTokens[name], name, \"thanks for a garment\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The holder agreed, or was talked into it: the thing goes from their pockets to
    // Henry's. If they have not got it -- a save from before the default item reached
    // them, or one that was sold -- it is made rather than moved, since the agreement
    // has been reached and a promise with nothing behind it is worse than an axe from
    // nowhere. Game.ShowItemsTransfer is the game's own "received" notice. holder is
    // whoever has it: the soul in conversation when the app said so, the quest's target
    // by name when the game's own menu did.
    s += "function " + g + ".Handover(quest, holder)\n";
    s += "\tif holder == nil then holder = " + g + ".npc end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal moved = " + g + ".MoveOne(holder, p, quest.item)\n";
    s += "\tif moved < 1 then\n";
    s += "\t\tlocal ok, err = pcall(function()\n";
    // inventory:CreateItem(class, health, amount), the shape player.lua uses; the
    // ItemManager.CreateItem + AddItem pair the utils use raised from mod Lua (money_probe).
    s += "\t\t\tp.inventory:CreateItem(quest.item, 1, 1)\n";
    s += "\t\tend)\n";
    s += "\t\tif ok then\n";
    s += "\t\t\tmoved = 1\n";
    s += "\t\t\tpcall(function() Game.ShowItemsTransfer(quest.item, 1) end)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest handover made the item, the holder had none\")\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest handover failed: \" .. tostring(err))\n";
    s += "\t\tend\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest handover moved \" .. moved)\n";
    s += "\tend\n";
    s += "\tif " + g + ".Count(p, quest.item) < 1 and moved > 0 then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest handover but the player still has none\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The giver is being paid off: the thing leaves Henry for them. Moved rather than
    // deleted so that it is where the story says it went, and deleted if the move is
    // refused, so that Henry cannot be paid twice for the one axe.
    // A travel's arrival, for the store. The graph's DistanceTrigger writes the journal on
    // its own, but it cannot call back into Lua, and the app reads the store; so the same
    // distance (watchMetres, the graph's constant) is measured here, every two seconds,
    // while any travel is accepted, unseen and not done, and not at all otherwise. Armed at
    // accept, when a world arrives (OnWorld, since a save can be loaded mid-errand) and
    // from the conversation pump; one loop at a time, and a loop that has not ticked for a
    // while is taken as wiped by a load and armed again. The tick is a field of the table,
    // not a closure, for the reason Tick gives.
    s += g + ".watchMetres = " + std::to_string(kTravelSeenMetres) + "\n";
    s += g + ".watching = false\n";
    s += g + ".watchAt = 0\n";
    // What there is to watch: a travel until seen, a beat until its man is down or dead,
    // a pray until knelt, a mind until its visits are made or its one is dead, an ask until
    // the truth is told or the one who knows is dead; all only while accepted and not done.
    s += "function " + g + ".WatchPending()\n";
    s += "\tlocal out = {}\n";
    s += "\tlocal quests = (" + g + ".state or {}).quests or {}\n";
    s += "\tfor id, q in pairs(" + g + ".quests) do\n";
    s += "\t\tlocal f = quests[id]\n";
    // Before anything is accepted: a giver with a hail written, until the errand is taken
    // up or over; a holder to dress, until he has been this session. Both ride the one
    // loop, so a town with a hail in it is watched from the world's arrival on.
    s += "\t\tlocal pre = (q.hail ~= nil and not (type(f) == \"table\" and (f.accepted or f.done)))\n";
    s += "\t\t\tor ((q.dress ~= nil or q.dressGiver ~= nil or q.stripWeaponsGiver or q.stripWeaponsTarget) and " + g + ".dressed[id] ~= \"done\")\n";
    // The wed soul to dress, from the handover until she has been this session (WatchWed).
    s += "\t\t\tor (q.wedDress ~= nil and type(f) == \"table\" and f.handed and " + g + ".wedDressed[id] == nil)\n";
    // And every run's head while its giver's marker is up (WatchGiver): the gate reads where
    // he stands each tick.
    s += "\t\t\tor (q.giverClosed ~= nil and not (type(f) == \"table\" and (f.accepted or f.done)))\n";
    // Ambient clue props (red torn cloth, ladder scrapes, cellar chalk marks, lootable silver sack)
    // are always present in the world near the location even before the quest starts, while their
    // interactive Look-At/Examine prompts and Wait-for-midnight chair stay gated on acceptance.
    s += "\t\t\tor (q.inspect ~= nil and not (type(f) == \"table\" and f.done) and " + g + ".QuestOn(id))\n";
    s += "\t\t\tor (q.stakeout ~= nil and q.stakeout.chair ~= nil and not (type(f) == \"table\" and f.done) and " + g + ".QuestOn(id))\n";
    s += "\t\tif pre then out[#out + 1] = id end\n";
    s += "\t\tif type(f) == \"table\" and f.accepted and not f.done and not pre then\n";
    s += "\t\t\tif q.kind == \"travel\" and not f.seen then out[#out + 1] = id end\n";
    // A leave until its thing is down, and then until its cue has played; a return until done,
    // and past done while its curse is on Henry (the clock that lifts it runs here).
    s += "\t\t\tif q.kind == \"leave\" and q.spot ~= nil and (not f.left or " + g + ".cueDue[id] ~= nil) then out[#out + 1] = id end\n";
    s += "\t\t\tif q.kind == \"return\" and q.spot ~= nil then out[#out + 1] = id end\n";
    s += "\t\t\tif q.kind == \"beat\" and not f.beaten and not f.dead then out[#out + 1] = id end\n";
    s += "\t\t\tif q.kind == \"pray\" and not f.prayed and q.spot ~= nil then out[#out + 1] = id end\n";
    // A seek until the hand-in: the family stands (and is made again after a load) until
    // the giver has been told; and past done until the morning after, when the watch takes
    // them away (below; bugs.txt 9 Nov 2026, "Litter should vanish the day after").
    s += "\t\t\tif q.kind == \"seek\" and q.spot ~= nil then out[#out + 1] = id end\n";
    s += "\t\t\tif q.kind == \"mind\" and not f.dead and (f.checks or 0) < (q.count or 1) then out[#out + 1] = id end\n";
    s += "\t\t\tif q.kind == \"ask\" and not f.handed and not f.dead then out[#out + 1] = id end\n";
    // An ask with a fall: from the arrangement until the one asked has fallen, and past
    // that while he is to be kept out of the world after each load (FallGone).
    s += "\t\t\tif q.kind == \"ask\" and q.fall and f.arranged and (not f.fallen or " + g + ".fallGoneDone[id] == nil) then out[#out + 1] = id end\n";
    // An ambush until the truth is told or the one who knows is dead (the trap in between
    // is this watch's to spring); a buy until the charm is handed over or the holder dead,
    // for the carry global and the death.
    s += "\t\t\tif q.kind == \"ambush\" and not f.handed and not f.dead then out[#out + 1] = id end\n";
    s += "\t\t\tif q.kind == \"buy\" and not f.handed and not f.dead then out[#out + 1] = id end\n";
    // A duel from the spring (DuelSpring) until it is over, for the man's death and his
    // friends' falling; and past done for the spared man kept gone (DuelGone).
    s += "\t\t\tif q.kind == \"duel\" and f.ambushed then out[#out + 1] = id end\n";
    // A find with a keepsake: until it is laid, and then for Henry's pocket (the flag the
    // app reads for the giver's thanks).
    s += "\t\t\tif q.kind == \"find\" and q.keepsake ~= nil and q.spot ~= nil then out[#out + 1] = id end\n";
    // A retrieve whose thing lies in a chest: until the chest stands (WatchChest spawns it
    // when Henry comes near), and then until the thing has left it for Henry's pocket (the
    // taken token) or been handed in some other way.
    // An exposure's retrieve: until the holder is caught (WatchExpose) or the thing is handed
    // over some other way.
    // And, with a paper in the chest, once the chest stands and until the paper has been
    // read, done or not: for the paper in Henry's pocket (flag j) and his word on reading
    // it. Past done too (bugs.txt 18 Nov 2026: the list read after the hand-in, and nothing
    // said): the graph's trigger stays armed, since the story's graph is not over with the
    // first errand, and the read token it makes would otherwise sit in his pocket unseen.
    // And one whose holder's excuse is cut to Henry's look (WatchHenryLook), until it is handed.
    s += "\t\t\tif q.kind == \"retrieve\" and ((not f.handed and ((q.chest ~= nil and not (f.chest and f.taken))\n";
    s += "\t\t\t\t\tor (q.seenWith ~= nil and not f.seen) or q.lookVar ~= nil)) or (q.paper ~= nil and f.chest and not f.paperRead)) then out[#out + 1] = id end\n";
    s += "\t\telseif type(f) == \"table\" and f.done and q.kind == \"return\" and f.cursed and q.spot ~= nil then\n";
    s += "\t\t\tout[#out + 1] = id\n";
    s += "\t\telseif type(f) == \"table\" and f.done and q.kind == \"seek\" and q.spot ~= nil and not f.gone then\n";
    s += "\t\t\tout[#out + 1] = id\n";
    s += "\t\telseif type(f) == \"table\" and f.done and q.kind == \"retrieve\" and q.paper ~= nil and f.chest and not f.paperRead then\n";
    s += "\t\t\tout[#out + 1] = id\n";
    s += "\t\telseif type(f) == \"table\" and f.done and q.kind == \"duel\" and ((f.gone and not " + g + ".duelGoneDone[id]) or (f.spawned ~= nil and #f.spawned > 0)) then\n";
    s += "\t\t\tout[#out + 1] = id\n";
    // An ask's fallen man kept out of the world after each load, past done (FallGone).
    s += "\t\telseif type(f) == \"table\" and f.done and q.kind == \"ask\" and q.fall and f.fallen and " + g + ".fallGoneDone[id] == nil then\n";
    s += "\t\t\tout[#out + 1] = id\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal wantLoc = type(" + g + ".state.locate) == \"table\" or type(" + g + ".state.locatePoint) == \"table\"\n";
    s += "\tif not wantLoc and type(" + g + ".state.souls) == \"table\" then\n";
    s += "\t\tfor _, rec in pairs(" + g + ".state.souls) do\n";
    s += "\t\t\tif type(rec) == \"table\" and rec.qaFavor == \"active\" then wantLoc = true; break end\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif wantLoc then out[#out + 1] = \"@locate\" end\n";
    s += "\tif type(" + g + ".stallHails) == \"table\" and #" + g + ".stallHails > 0 then out[#out + 1] = \"@stalls\" end\n";
    s += "\tif type(" + g + ".danceVenues) == \"table\" and #" + g + ".danceVenues > 0 then out[#out + 1] = \"@minstrels\" end\n";
    s += "\tif type(" + g + ".worldLadderSpecs) == \"table\" and #" + g + ".worldLadderSpecs > 0 then out[#out + 1] = \"@ladders\" end\n";
    s += "\tif " + g + ".bflyEnabled ~= false and " + g + ".UpdateButterflies ~= nil then out[#out + 1] = \"@butterflies\" end\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal me = " + g + ".Player()\n";
    s += "\t\tif me ~= nil and me.soul ~= nil and me.soul.HasBuff ~= nil and me.soul:HasBuff(" + g + ".matildaPieBuff) then\n";
    s += "\t\t\tout[#out + 1] = \"@pie\"\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\tfor id, q in pairs(" + g + ".quests) do\n";
    s += "\t\tlocal f = " + g + ".state.quests[id]\n";
    s += "\t\tif q.yara ~= nil and type(f) == \"table\" and f.accepted and not f.done then\n";
    s += "\t\t\tout[#out + 1] = \"@charity:\" .. id\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\treturn out\n";
    s += "end\n";
    s += "\n";
    // A world arriving puts the loop in doubt: the timers armed while a save streams in
    // are wiped when the loading ends (AutoHeartbeat), and the loop armed at OnInit, OnLoad
    // or OnReset is one of them -- a town with a hail in it was watched by nobody until
    // the player's first conversation re-armed it from the pump, which is why Benesh never
    // called Henry over before he was spoken to (notes.md 14 Oct 2026). In doubt, a loop
    // that has not ticked for two seconds is taken as wiped and armed again, from the
    // player's own keys (OnAction, the one call the engine makes in a loaded world
    // without fail); the first tick that lands clears the doubt. A second loop armed over
    // a live one dies at its first tick, half a second or less behind the other's.
    s += g + ".watchDoubt = false\n";
    s += g + ".watchTicked = nil\n";
    s += g + ".watchQuick = false\n";
    s += "function " + g + ".WatchArm(why)\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tlocal stale = " + g + ".watchDoubt and 2 or 10\n";
    s += "\tif " + g + ".watching and now - " + g + ".watchAt < stale then return end\n";
    s += "\tlocal pending = " + g + ".WatchPending()\n";
    s += "\tif #pending == 0 then return end\n";
    s += "\t" + g + ".watching = true\n";
    s += "\t" + g + ".watchAt = now\n";
    s += "\t" + g + ".Log(\"BRIDGE watch armed (\" .. tostring(why) .. \") for \" .. table.concat(pending, \" \"))\n";
    s += "\tScript.SetTimer(2000, " + g + ".WatchTick)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchTick()\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tif " + g + ".watchTicked ~= nil and now - " + g + ".watchTicked < 0.5 and now >= " + g + ".watchTicked then return end\n";
    s += "\tlocal cpuT0 = " + g + ".CpuClockMs ~= nil and " + g + ".CpuClockMs() or nil\n";
    s += "\tlocal guardMs, bflyMs, wlifeMs = 0.0, 0.0, 0.0\n";
    s += "\t" + g + ".watchTicked = now\n";
    s += "\t" + g + ".watchDoubt = false\n";
    s += "\t" + g + ".watchAt = now\n";
    // A world just arrived: the roles its souls lost with the load, before anything else
    // (RegrantRoles), whether or not any kind has a watch of its own pending.
    s += "\tpcall(" + g + ".RegrantRoles)\n";
    s += "\tlocal pending = " + g + ".WatchPending()\n";
    s += "\tif #pending == 0 then\n";
    // Nothing of the kinds' to look at, but roles still to grant again: the loop stays
    // up for those few ticks, since a soul not yet streamed in is found on a later one.
    s += "\t\tif " + g + ".regrantLeft > 0 then\n";
    s += "\t\t\tScript.SetTimer(2000, " + g + ".WatchTick)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".watching = false\n";
    s += "\t\t" + g + ".Log(\"BRIDGE watch idle, nothing to look at\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // Not Henry's hour (IsHenry): the loop keeps ticking, since he will be back, but
    // nobody is hailed, dressed, caught, cursed or trapped for the other man.
    s += "\tif not " + g + ".IsHenry() then\n";
    s += "\t\tScript.SetTimer(2000, " + g + ".WatchTick)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal pp = nil\n";
    s += "\tpcall(function() pp = " + g + ".Player():GetWorldPos() end)\n";
    s += "\t" + g + ".watchQuick = false\n";
    s += "\t" + g + ".giverSwitches = 0\n";
    s += "\tif pp ~= nil then\n";
    s += "\t\tpcall(" + g + ".WatchCharityDice, pp)\n";
    s += "\t\t" + g + ".WatchRoad(pp, now)\n";
    s += "\t\tif System.GetEntitiesInSphere ~= nil then\n";
    s += "\t\t\tlocal gsPos = " + g + ".guardScanPos\n";
    s += "\t\t\tlocal needGuardScan = (now >= (" + g + ".guardScanAt or 0)) or (gsPos == nil)\n";
    s += "\t\t\t\tor (((pp.x - gsPos.x) ^ 2 + (pp.y - gsPos.y) ^ 2) >= 36.0)\n";
    s += "\t\t\tif needGuardScan then\n";
    s += "\t\t\t\tlocal gt0 = cpuT0 and " + g + ".CpuClockMs() or nil\n";
    s += "\t\t\t\t" + g + ".guardScanAt = now + 8.0\n";
    s += "\t\t\t\t" + g + ".guardScanPos = { x = pp.x, y = pp.y, z = pp.z }\n";
    s += "\t\t\t\tlocal ok, ents = pcall(System.GetEntitiesInSphere, pp, 35.0)\n";
    s += "\t\t\t\tif ok and type(ents) == \"table\" then\n";
    s += "\t\t\t\t\tfor i = 1, #ents do\n";
    s += "\t\t\t\t\t\tlocal ent = ents[i]\n";
    s += "\t\t\t\t\t\tif ent ~= nil and ent.soul ~= nil then pcall(" + g + ".GrantGuard, ent, false) end\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tif gt0 then guardMs = " + g + ".CpuClockMs() - gt0 end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif pp ~= nil then\n";
    s += "\t\tfor _, id in ipairs(pending) do\n";
    s += "\t\t\tif id == \"@locate\" then\n";
    s += "\t\t\t\tpcall(" + g + ".WatchLocate, pp)\n";
    s += "\t\t\telseif id == \"@stalls\" then\n";
    s += "\t\t\t\tpcall(" + g + ".WatchStallHail, pp)\n";
    s += "\t\t\telseif id == \"@minstrels\" then\n";
    s += "\t\t\t\tpcall(" + g + ".UpdateMinstrels, pp)\n";
    s += "\t\t\t\tif " + g + ".activeDance ~= nil then\n";
    s += "\t\t\t\t\tlocal me = " + g + ".Player()\n";
    s += "\t\t\t\t\tlocal danger = false\n";
    s += "\t\t\t\t\tpcall(function()\n";
    s += "\t\t\t\t\t\tif me ~= nil and me.soul ~= nil and me.soul.IsInCombatDanger ~= nil and me.soul:IsInCombatDanger() then danger = true end\n";
    s += "\t\t\t\t\t\tif me ~= nil and me.human ~= nil and me.human.IsWeaponDrawn ~= nil and me.human:IsWeaponDrawn() then danger = true end\n";
    s += "\t\t\t\t\tend)\n";
    s += "\t\t\t\t\tif danger then pcall(" + g + ".StopActiveDance, \"combat\") end\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\telseif id == \"@ladders\" then\n";
    s += "\t\t\t\tpcall(" + g + ".UpdateWorldLadders, pp)\n";
    s += "\t\t\telseif id == \"@butterflies\" then\n";
    s += "\t\t\t\tif guardMs > 3.0 then\n";
    s += "\t\t\t\t\tlocal deferPp = { x = pp.x, y = pp.y, z = pp.z }\n";
    s += "\t\t\t\t\tScript.SetTimer(55, function()\n";
    s += "\t\t\t\t\t\tpcall(" + g + ".UpdateButterflies, deferPp)\n";
    s += "\t\t\t\t\t\tif " + g + ".UpdateWildlife ~= nil then pcall(" + g + ".UpdateWildlife, deferPp) end\n";
    s += "\t\t\t\t\tend)\n";
    s += "\t\t\t\telse\n";
    s += "\t\t\t\t\tlocal bt0 = cpuT0 and " + g + ".CpuClockMs() or nil\n";
    s += "\t\t\t\t\tpcall(" + g + ".UpdateButterflies, pp)\n";
    s += "\t\t\t\t\tlocal bt1 = cpuT0 and " + g + ".CpuClockMs() or nil\n";
    s += "\t\t\t\t\tif bt0 and bt1 then bflyMs = bt1 - bt0 end\n";
    s += "\t\t\t\t\tif " + g + ".UpdateWildlife ~= nil then\n";
    s += "\t\t\t\t\t\tlocal wt0 = cpuT0 and " + g + ".CpuClockMs() or nil\n";
    s += "\t\t\t\t\t\tpcall(" + g + ".UpdateWildlife, pp)\n";
    s += "\t\t\t\t\t\tif wt0 then wlifeMs = " + g + ".CpuClockMs() - wt0 end\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\telseif id == \"@pie\" then\n";
    s += "\t\t\t\tpcall(" + g + ".WatchPieBuff)\n";
    s += "\t\t\telse\n";
    s += "\t\t\tlocal q = " + g + ".quests[id]\n";
    s += "\t\t\tif q.hail ~= nil then pcall(" + g + ".WatchHail, id, q, pp) end\n";
    s += "\t\t\tif q.dress ~= nil or q.dressGiver ~= nil or q.stripWeaponsGiver or q.stripWeaponsTarget then pcall(" + g + ".WatchDress, id, q, pp) end\n";
    s += "\t\t\tif q.wedDress ~= nil then pcall(" + g + ".WatchWed, id, q, pp) end\n";
    s += "\t\t\tif q.giverClosed ~= nil then pcall(" + g + ".WatchGiver, id, q) end\n";
    s += "\t\t\tif q.inspect ~= nil then pcall(" + g + ".WatchInspectProps, id, q, pp) end\n";
    s += "\t\t\tif q.stakeout ~= nil and q.stakeout.chair ~= nil then pcall(" + g + ".WatchCellarProps, id, q, pp) end\n";
    // The kinds' own watches are for an errand under way (every kind's line of WatchPending
    // is under `accepted`); a head pending only for its hail or its marker gate is not
    // theirs to look at, and a find's keepsake watch would read a spot it has no business with.
    s += "\t\t\tlocal f = (" + g + ".state.quests or {})[id]\n";
    s += "\t\t\tif type(f) ~= \"table\" or not f.accepted then\n";
    s += "\t\t\telseif q.kind == \"travel\" then " + g + ".WatchTravel(id, q, pp)\n";
    s += "\t\t\telseif q.kind == \"beat\" then " + g + ".WatchBeat(id, q)\n";
    s += "\t\t\telseif q.kind == \"pray\" then " + g + ".WatchPray(id, q, pp)\n";
    s += "\t\t\telseif q.kind == \"leave\" or q.kind == \"return\" then " + g + ".WatchSpot(id, q, pp)\n";
    s += "\t\t\telseif q.kind == \"seek\" then\n";
    s += "\t\t\t\tif q.clues ~= nil then pcall(" + g + ".WatchClues, id, q) end\n";
    s += "\t\t\t\t" + g + ".WatchSeek(id, q, pp)\n";
    s += "\t\t\telseif q.kind == \"mind\" then " + g + ".WatchMind(id, q)\n";
    s += "\t\t\telseif q.kind == \"ask\" then " + g + ".WatchAsk(id, q, pp)\n";
    s += "\t\t\telseif q.kind == \"ambush\" then " + g + ".WatchAmbush(id, q, pp)\n";
    s += "\t\t\telseif q.kind == \"duel\" then " + g + ".WatchDuel(id, q, pp)\n";
    s += "\t\t\telseif q.kind == \"buy\" then " + g + ".WatchBuy(id, q)\n";
    s += "\t\t\telseif q.kind == \"find\" then " + g + ".WatchKeepsake(id, q, pp)\n";
    s += "\t\t\telseif q.kind == \"retrieve\" then\n";
    s += "\t\t\t\tif q.chest ~= nil then " + g + ".WatchChest(id, q, pp) end\n";
    s += "\t\t\t\tif q.seenWith ~= nil then " + g + ".WatchExpose(id, q, pp) end\n";
    s += "\t\t\t\tif q.lookVar ~= nil then " + g + ".WatchHenryLook(id, q) end\n";
    s += "\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif cpuT0 ~= nil and " + g + ".RecordCpuMs ~= nil then\n";
    s += "\t\tlocal totalMs = " + g + ".CpuClockMs() - cpuT0\n";
    s += "\t\tlocal limit = tonumber(" + g + ".cpuWarnThresholdMs) or 30.0\n";
    s += "\t\tlocal detail = (totalMs > limit) and string.format(\"guard=%.1fms bfly=%.1fms wlife=%.1fms\", guardMs, bflyMs, wlifeMs) or nil\n";
    s += "\t\t" + g + ".RecordCpuMs(\"WatchTick\", totalMs, detail)\n";
    s += "\tend\n";
    s += "\tScript.SetTimer(" + g + ".watchQuick and " + std::to_string(kWatchQuickMs) + " or 2000, " + g +
         ".WatchTick)\n";
    s += "end\n";
    s += "\n";
    // A giver's hail (notes.md 13 Oct 2026, In the Stocks): Benesh should not wait to be
    // spoken to but shout for Henry to come over. While the errand is unasked and no
    // conversation is open, the giver's distance to Henry is measured with the rest; within
    // hailMetres his line is said -- the app voices it in his stand-in's voice from the
    // `BRIDGE voice` line, as it does any line, a token of the hail's class goes in Henry's
    // pocket for a moment, which the graph's trigger turns into a RequestMonologue of
    // q_<id>_hail.xml on him: the game's own bark channel, which turns him to Henry and
    // holds him as speaking for the line's ReferenceLength, with the words in the bark's
    // bubble over his head for as long: no clip is needed for them, and nothing else of the
    // mod's draws them. (Until 15 Nov 2026 the request forced the subtitle down and the
    // narrative subtitle carried the words as well, on the reading of hail_probe2/3, 14 Oct
    // 2026, that a line without a voice clip is not captioned; the bark probe of 15 Nov,
    // which polled the HUD's bubble clips instead of trusting the screenshots' timing, has
    // bubble1 up from the token to the end of IsInDialog, with a clip and without.) A
    // player with the game's bark subtitles off (wh_ui_BubblesEnabled) sees no words, as
    // with any bark, and hears the voice. Then not again until Henry has
    // gone off (twice hailMetres) and hailAgain seconds have passed, so a player who
    // stands about is hailed once, not every two seconds. Stopping what he is doing is not
    // here: the game's behaviour tree owns the body, and the probes
    // have no way to interrupt it that survives a frame. A load wipes `hailed`, which costs
    // one repeat at most.
    s += g + ".hailMetres = " + std::to_string(kHailMetres) + "\n";
    s += g + ".hailAgain = " + std::to_string(kHailAgainSeconds) + "\n";
    s += g + ".hailWaveTimes = " + std::to_string(kHailWaveTimes) + "\n";
    s += g + ".hailed = {}\n";
    // Shared single-active-hail lock across quest-giver hails AND stall-holder hails.
    s += g + ".hailBusyUntil = 0\n";
    s += g + ".hailSpeaker = nil\n";
    s += g + ".stallHailMetres = " + std::to_string(kStallHailMetres) + "\n";
    s += g + ".stallHailAgain = " + std::to_string(kStallHailAgainSeconds) + "\n";
    s += g + ".stallHailed = {}\n";
    s += "function " + g + ".HailBusy()\n";
    s += "\tif " + g + ".active or " + g + ".InDialog() or " + g + ".SelfTalking() or " + g + ".OnRoad() then return true end\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tif (" + g + ".hailBusyUntil or 0) - now > 60 then " + g + ".hailBusyUntil = 0; " + g + ".hailSpeaker = nil end\n";
    s += "\tif now < (" + g + ".hailBusyUntil or 0) then return true end\n";
    s += "\tlocal sp = " + g + ".hailSpeaker\n";
    s += "\tif sp ~= nil then\n";
    s += "\t\tlocal busy = false\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal e = System.GetEntityByName(sp)\n";
    s += "\t\t\tif e ~= nil and ((e.human ~= nil and e.human.IsInDialog ~= nil and e.human:IsInDialog()) or (e.actor ~= nil and e.actor.IsInDialog ~= nil and e.actor:IsInDialog())) then busy = true end\n";
    s += "\t\tend)\n";
    s += "\t\tif busy then return true end\n";
    s += "\t\t" + g + ".hailSpeaker = nil\n";
    s += "\tend\n";
    s += "\treturn false\n";
    s += "end\n";
    s += "function " + g + ".MarkHailBusy(soul, text)\n";
    s += "\tlocal dur = math.max(2.5, (#(text or \"\") / 11.0) + 1.5)\n";
    s += "\t" + g + ".hailBusyUntil = " + g + ".Now() + dur\n";
    s += "\t" + g + ".hailSpeaker = soul\n";
    s += "end\n";
    // Henry carried by the map (emit.hpp kTravelJumpMetres, kTravelClockSeconds,
    // kTravelGraceSeconds; bugs.txt 19 Nov 2026): WatchRoad keeps where he stood and what
    // the clock said last tick, and the real time of the last tick that found him stepped or
    // the clock wound too far for a walk; OnRoad is the grace after it. (WatchTravel is the
    // travel kind's own watch.)
    s += g + ".travelJumpMetres = " + health_text(kTravelJumpMetres) + "\n";
    s += g + ".travelClockSeconds = " + std::to_string(kTravelClockSeconds) + "\n";
    s += g + ".travelGraceSeconds = " + std::to_string(kTravelGraceSeconds) + "\n";
    s += g + ".travelLast = nil\n";
    s += g + ".travelGraceAt = nil\n";
    s += "function " + g + ".WatchRoad(pp, now)\n";
    s += "\tlocal clock = " + g + ".WorldTime()\n";
    s += "\tlocal last = " + g + ".travelLast\n";
    s += "\t" + g + ".travelLast = { x = pp.x, y = pp.y, clock = clock, at = now }\n";
    s += "\tif last == nil then return end\n";
    s += "\tlocal step = math.sqrt((pp.x - last.x) ^ 2 + (pp.y - last.y) ^ 2)\n";
    s += "\tlocal wound = (clock ~= nil and last.clock ~= nil) and (clock - last.clock) or 0\n";
    s += "\tif step < " + g + ".travelJumpMetres and wound < " + g + ".travelClockSeconds then return end\n";
    s += "\tif " + g + ".travelGraceAt == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE watch travelling: \" .. string.format(\"%.1f\", step) .. \"m and \" .. " + g +
         ".Whole(wound) .. \"s since last tick; no hail for \" .. " + g + ".travelGraceSeconds .. \"s after it ends\")\n";
    s += "\tend\n";
    s += "\t" + g + ".travelGraceAt = now\n";
    s += "end\n";
    s += "function " + g + ".OnRoad()\n";
    s += "\tlocal at = " + g + ".travelGraceAt\n";
    s += "\tif at == nil then return false end\n";
    s += "\tif " + g + ".Now() - at < " + g + ".travelGraceSeconds then return true end\n";
    s += "\t" + g + ".travelGraceAt = nil\n";
    s += "\t" + g + ".Log(\"BRIDGE watch travel over; hails go on\")\n";
    s += "\treturn false\n";
    s += "end\n";
    s += "function " + g + ".WatchHail(id, q, pp)\n";
    s += "\tlocal f = ((" + g + ".state or {}).quests or {})[id]\n";
    s += "\tif type(f) == \"table\" and (f.accepted or f.done) then return end\n";
    s += "\tif not " + g + ".QuestOn(id) then return end\n";
    // Not over a conversation, Henry self-talk, fast travel, or another active hail.
    s += "\tif " + g + ".HailBusy() then return end\n";
    // Her day (hail_hours; notes.md 25 Oct 2026): asleep or at her supper she does not call
    // Henry over, and her marker is off the map (the graph's giverDay).
    s += "\tif q.hailHours ~= nil and not " + g + ".HourIn(q.hailHours) then return end\n";
    s += "\tlocal gp, ge = nil, nil\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal e = System.GetEntityByName(q.giver)\n";
    s += "\t\tif e == nil or (e.actor ~= nil and e.actor:IsDead()) then return end\n";
    s += "\t\tgp = e:GetWorldPos()\n";
    s += "\t\tge = e\n";
    s += "\tend)\n";
    s += "\tif gp == nil then return end\n";
    s += "\tlocal d = math.sqrt((pp.x - gp.x) ^ 2 + (pp.y - gp.y) ^ 2)\n";
    s += "\tlocal was = " + g + ".hailed[id]\n";
    s += "\tif d > " + g + ".hailMetres then\n";
    s += "\t\tif was ~= nil and d > " + g + ".hailMetres * 2 then was.away = true end\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif was ~= nil and (not was.away or " + g + ".Now() - was.at < " + g + ".hailAgain) then return end\n";
    s += "\t" + g + ".hailed[id] = { at = " + g + ".Now(), away = false }\n";
    s += "\t" + g + ".MarkHailBusy(q.giver, q.hail)\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" hail \" .. q.giver .. \" at \" .. string.format(\"%.1f\", d) .. \"m\")\n";
    s += "\tpcall(" + g + ".RefreshAppAlive)\n";
    // The giver named as the third argument, so the shout's mouth is his (LipEntity): without
    // it the mouth was armed and found no entity (14 Oct 2026).
    s += "\t" + g + ".VoiceScripted(\"" + lua_escape(modid) + "_q_\" .. id .. \"_hail\", q.hailVoice or \"male\", q.hail, q.giver)\n";
    s += "\t" + g + ".HailWave(ge, d)\n";
    s += "\t" + g + ".HailLookStart(ge, pp, math.max(4.5, #q.hail / 13.5 + 1.5))\n";
    s += "\tif q.hailToken ~= nil then " + g + ".Token(q, q.hailToken) end\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchStallHail(pp)\n";
    s += "\tif " + g + ".activeDance ~= nil then return end\n";
    s += "\tif " + g + ".HailBusy() then return end\n";
    s += "\tif " + g + ".Indoors ~= nil and " + g + ".Indoors(pp) then return end\n";
    s += "\tif Calendar ~= nil and Calendar.GetWorldHourOfDay ~= nil then\n";
    s += "\t\tlocal okH, hr = pcall(function() return tonumber(Calendar.GetWorldHourOfDay()) end)\n";
    s += "\t\tif okH and hr ~= nil and (hr < 8.0 or hr >= 18.0) then return end\n";
    s += "\tend\n";
    s += "\tlocal list = " + g + ".stallHails\n";
    s += "\tif type(list) ~= \"table\" or #list == 0 then return end\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tlocal hailR = " + g + ".stallHailMetres or 12\n";
    s += "\tlocal best, bestE, bestD = nil, nil, hailR + 0.001\n";
    s += "\tfor i = 1, #list do\n";
    s += "\t\tlocal s = list[i]\n";
    s += "\t\tlocal was = " + g + ".stallHailed[s.soul]\n";
    s += "\t\tlocal ep, ge = nil, nil\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal e = System.GetEntityByName(s.soul)\n";
    s += "\t\t\tif e == nil then return end\n";
    s += "\t\t\tif e.IsHidden ~= nil and e:IsHidden() then return end\n";
    s += "\t\t\tif e.actor ~= nil and e.actor.IsDead ~= nil and e.actor:IsDead() then return end\n";
    s += "\t\t\tif e.human ~= nil and e.human.IsInDialog ~= nil and e.human:IsInDialog() then return end\n";
    s += "\t\t\tif e.actor ~= nil and e.actor.IsInDialog ~= nil and e.actor:IsInDialog() then return end\n";
    s += "\t\t\tif e.soul ~= nil and e.soul.HasScriptContext ~= nil and e.soul:HasScriptContext(\"speech_sleeping\") then return end\n";
    s += "\t\t\tlocal p = e:GetWorldPos()\n";
    s += "\t\t\tif p == nil then return end\n";
    s += "\t\t\tif " + g + ".Indoors ~= nil and " + g + ".Indoors(p) then return end\n";
    s += "\t\t\tlocal animLo = string.lower(" + g + ".Anim(e) or \"\")\n";
    s += "\t\t\tif string.find(animLo, \"sit\", 1, true) ~= nil or string.find(animLo, \"drink\", 1, true) ~= nil or string.find(animLo, \"danc\", 1, true) ~= nil or string.find(animLo, \"sleep\", 1, true) ~= nil then return end\n";
    s += "\t\t\tep = p\n";
    s += "\t\t\tge = e\n";
    s += "\t\tend)\n";
    s += "\t\tif ep ~= nil then\n";
    s += "\t\t\tlocal d = math.sqrt((pp.x - ep.x) ^ 2 + (pp.y - ep.y) ^ 2)\n";
    s += "\t\t\tif d > hailR * 1.8 and was ~= nil then was.away = true end\n";
    s += "\t\t\tif d < bestD and (was == nil or (was.away and (now - was.at) >= (" + g + ".stallHailAgain or 90))) then\n";
    s += "\t\t\t\tlocal skipQuest = false\n";
    s += "\t\t\t\tfor _, qid in ipairs((" + g + ".questsBySoul or {})[s.soul] or {}) do\n";
    s += "\t\t\t\t\tlocal q = (" + g + ".quests or {})[qid]\n";
    s += "\t\t\t\t\tlocal f = ((" + g + ".state or {}).quests or {})[qid]\n";
    s += "\t\t\t\t\tif q ~= nil and q.hail ~= nil and (type(f) ~= \"table\" or (not f.accepted and not f.done)) and " + g + ".QuestOn(qid) then\n";
    s += "\t\t\t\t\t\tskipQuest = true\n";
    s += "\t\t\t\t\t\tbreak\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tif not skipQuest then best, bestE, bestD = s, ge, d end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif best == nil then return end\n";
    s += "\tlocal prev = " + g + ".stallHailed[best.soul]\n";
    s += "\tlocal lastIdx = prev ~= nil and prev.last or 0\n";
    s += "\tlocal n = #best.lines\n";
    s += "\tlocal idx = math.random(1, n)\n";
    s += "\tif n > 1 and idx == lastIdx then idx = (idx % n) + 1 end\n";
    s += "\tlocal line = best.lines[idx]\n";
    s += "\tlocal tok = best.tokens[idx]\n";
    s += "\tlocal key = best.keys and best.keys[idx] or nil\n";
    s += "\t" + g + ".stallHailed[best.soul] = { at = now, last = idx, away = false }\n";
    s += "\t" + g + ".MarkHailBusy(best.soul, line)\n";
    s += "\t" + g + ".Log(\"BRIDGE stall hail \" .. best.soul .. \" #\" .. tostring(idx) .. \" at \" .. string.format(\"%.1f\", bestD) .. \"m: \" .. line)\n";
    s += "\tif key == nil or not " + g + ".IsBakedVoice(key) then\n";
    s += "\t\tpcall(" + g + ".RefreshAppAlive)\n";
    s += "\t\t" + g + ".VoiceScripted(key, best.voice or \"male\", line, best.soul)\n";
    s += "\telse\n";
    s += "\t\tpcall(" + g + ".BakedWorldLip, best.voice or \"male\", best.soul, key, line)\n";
    s += "\tend\n";
    s += "\t" + g + ".HailWave(bestE, bestD, 1)\n";
    s += "\t" + g + ".HailLookStart(bestE, pp, math.max(4.2, #line / 13.5 + 1.2))\n";
    s += "\tif tok ~= nil then " + g + ".Token(nil, tok) end\n";
    s += "end\n";
    s += "\n";
    // The wave with the shout (19 Nov 2026). The pickpocket random event's "Kind fellow,
    // could you help me with something?" waves Henry over through the engine's urgeDialog
    // behaviour (AI/speech/urgedialog.xml): the Mannequin fragment GreetingsUpperBody,
    // waveBig past five metres and waveSmall within, which the male and female databases
    // resolve to the clips greetings_wave_big_over and greetings_wave_small_over. We have no
    // smart entity to run the behaviour on, so the clip is started by hand, the way the
    // travel's face is: an upper-body clip over whatever the body is doing (a townsman
    // waved on layer 1 from his idle, hook probe 19 Nov 2026, without a hitch in his
    // stance), not looped, at the clip's own pace, and played through kHailWaveTimes times
    // one after another (bugs.txt 20 Nov 2026: a single wave was over before Henry had
    // looked up), each started as the one before runs out, so long as no conversation has
    // opened meanwhile. Nothing of the mod's rides on it landing -- a giver with a sword
    // out or his hands full does not wave in the engine's version either, and here he
    // merely fails to.
    s += "function " + g + ".HailWave(e, d, times)\n";
    s += "\tif e == nil then return end\n";
    s += "\ttimes = times or " + std::to_string(kHailWaveTimes) + "\n";
    s += "\tif times <= 0 or " + g + ".InDialog() then return end\n";
    s += "\tlocal clip = d > " + std::to_string(kHailWaveBigMetres) + " and \"greetings_wave_big_over\" or \"greetings_wave_small_over\"\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal length = e:GetAnimationLength(0, clip) or 0\n";
    s += "\t\tif length <= 0 then return end\n";
    s += "\t\te:StartAnimation(0, clip, " + std::to_string(kHailWaveLayer) + ", 0.3, 1.0, false)\n";
    s += "\t\tif times > 1 then\n";
    s += "\t\t\tScript.SetTimer(math.floor(length * 1000), function() " + g + ".HailWave(e, d, times - 1) end)\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "end\n";
    s += "\n";
    s += g + ".hailLooks = {}\n";
    s += "function " + g + ".HailCanLook(e, pp, minDot)\n";
    s += "\tif e == nil or pp == nil then return false end\n";
    s += "\tlocal ok, res = pcall(function()\n";
    s += "\t\tlocal ep = e:GetWorldPos()\n";
    s += "\t\tif ep == nil then return false end\n";
    s += "\t\tlocal dx, dy, dz = pp.x - ep.x, pp.y - ep.y, (pp.z or ep.z) - ep.z\n";
    s += "\t\tlocal d2 = math.sqrt(dx * dx + dy * dy)\n";
    s += "\t\tif d2 < 0.35 or d2 > 16.0 then return false end\n";
    s += "\t\tif math.abs(dz) / math.max(d2, 1.0) > 0.70 then return false end\n";
    s += "\t\tif e.GetDirectionVector == nil then return true end\n";
    s += "\t\tlocal fwd = e:GetDirectionVector(1)\n";
    s += "\t\tif fwd == nil then return true end\n";
    s += "\t\tlocal fl = math.sqrt((fwd.x or 0) ^ 2 + (fwd.y or 0) ^ 2)\n";
    s += "\t\tif fl < 1e-4 then return true end\n";
    s += "\t\tlocal dot = (dx * fwd.x + dy * fwd.y) / (d2 * fl)\n";
    s += "\t\treturn dot >= (minDot or -0.25)\n";
    s += "\tend)\n";
    s += "\treturn ok and res == true\n";
    s += "end\n";
    s += "function " + g + ".HailLookStart(e, pp, durationSec)\n";
    s += "\tif e == nil or " + g + ".InDialog() then return false end\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tif me == nil or e.this == nil or e.this.id == nil or me.this == nil or me.this.id == nil then return false end\n";
    s += "\tif pp == nil then pcall(function() pp = me:GetWorldPos() end) end\n";
    s += "\tif not " + g + ".HailCanLook(e, pp, -0.25) then return false end\n";
    s += "\tlocal ok = false\n";
    s += "\tpcall(function()\n";
    s += "\t\tif XGenAIModule ~= nil and XGenAIModule.AddLink ~= nil then\n";
    s += "\t\t\tlocal key = XGenAIModule.GetWuidDebugString ~= nil and XGenAIModule.GetWuidDebugString(e.this.id) or tostring(e.this.id)\n";
    s += "\t\t\t" + g + ".hailLooks[key] = { untilAt = " + g + ".Now() + (durationSec or 4.5) }\n";
    s += "\t\t\tXGenAIModule.AddLink(e.this.id, me.this.id, \"switch_forceLook\")\n";
    s += "\t\t\tok = true\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\treturn ok\n";
    s += "end\n";
    s += "function " + g + ".HailLookEnter(entity, data)\n";
    s += "\tif entity == nil or data == nil or entity.this == nil then return end\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal key = XGenAIModule ~= nil and XGenAIModule.GetWuidDebugString ~= nil and XGenAIModule.GetWuidDebugString(entity.this.id) or tostring(entity.this.id)\n";
    s += "\t\tlocal rec = (" + g + ".hailLooks or {})[key]\n";
    s += "\t\tif rec == nil then data.mn_hail = false; data.mn_keep = false; return end\n";
    s += "\t\tdata.mn_hail = true\n";
    s += "\t\tlocal me = " + g + ".Player()\n";
    s += "\t\tlocal pp = me ~= nil and me:GetWorldPos() or nil\n";
    s += "\t\tdata.mn_keep = (" + g + ".Now() < rec.untilAt) and not " + g + ".InDialog() and " + g + ".HailCanLook(entity, pp, -0.42)\n";
    s += "\t\tif not data.mn_keep then " + g + ".hailLooks[key] = nil end\n";
    s += "\tend)\n";
    s += "end\n";
    s += "function " + g + ".HailLookTick(entity, data)\n";
    s += "\tif entity == nil or data == nil or entity.this == nil then if data ~= nil then data.mn_keep = false end; return end\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal key = XGenAIModule ~= nil and XGenAIModule.GetWuidDebugString ~= nil and XGenAIModule.GetWuidDebugString(entity.this.id) or tostring(entity.this.id)\n";
    s += "\t\tlocal rec = (" + g + ".hailLooks or {})[key]\n";
    s += "\t\tif rec == nil then data.mn_keep = false; return end\n";
    s += "\t\tlocal me = " + g + ".Player()\n";
    s += "\t\tlocal pp = me ~= nil and me:GetWorldPos() or nil\n";
    s += "\t\tdata.mn_keep = (" + g + ".Now() < rec.untilAt) and not " + g + ".InDialog() and " + g + ".HailCanLook(entity, pp, -0.42)\n";
    s += "\t\tif not data.mn_keep then " + g + ".hailLooks[key] = nil end\n";
    s += "\tend)\n";
    s += "end\n";
    s += "\n";
    // Somebody else's line outside a conversation, other than a hail (a holder's row said
    // in the street, a beggar's thanks; emit.hpp, street_class and thanks_class): the token
    // of its class, for the graph's trigger to ask the engine for the line as a bark of the
    // speaker's own, the words in the bubble over his head as a hail's are. The caller
    // voices it. Nothing of the mod's is drawn: until 16 Nov 2026 these two were written on
    // the HUD's narrative subtitle (SetNarrativeSubtitles, "<name>: <words>" low on the
    // right, held about five seconds and taken down by hand), where Henry's own lines
    // were until the same day and the hail's words until the day before. A table with no
    // class for the line (an older build's) is the voice alone, and the log says so.
    s += "function " + g + ".Bubble(class, who, why)\n";
    s += "\tif class == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE bubble over \" .. tostring(who) .. \" (\" .. tostring(why) .. \"): no bark of it, the voice alone\")\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE bubble over \" .. tostring(who) .. \" (\" .. tostring(why) .. \")\")\n";
    s += "\t" + g + ".Token(nil, class)\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    // Henry to himself (emit.hpp, SelfLine; chat 16 Nov 2026): the words of q[field] in his
    // voice, and the token of that line's class for the graph's selfSaid trigger, which
    // asks the engine for the line as a bark of his own -- the game's subtitle over the
    // health bar, the way it writes "I should go back" at the map's edge. Nothing of the
    // mod's is drawn. selfUntil is when the engine will have done with the line (the
    // dialogue's ReferenceLength, self_seconds: the same reckoning), and with any line of
    // his still up before it: a second asked for while the first is up waits its turn
    // (the request's CanBeDelayed; self_talk_pass, two lines a second apart held
    // IsInDialog for 13.6 s, the 7.3 and the 6.3 end to end). Returns the line's seconds.
    //
    // SelfTalking: a line of his is up, give or take selfSlackSeconds for the token's
    // road to the graph. SelfHush: the line cut short, for a caller about to want a real
    // dialogue -- player.human:InterruptDialogs(), which Cut uses on a session; it ends
    // a bark at once, the words gone from the screen and IsInDialog down in the same
    // call, and a bark asked for straight after comes up at once (self_cut_probe, 16 Nov
    // 2026). His voice, the app's, says the line out regardless.
    s += g + ".selfMinSeconds = " + health_text(kSelfMinSeconds) + "\n";
    s += g + ".selfSlackSeconds = " + health_text(kSelfSlackSeconds) + "\n";
    s += g + ".selfUntil = 0\n";
    s += "function " + g + ".SelfTalking()\n";
    s += "\treturn " + g + ".selfUntil > 0 and " + g + ".Now() < " + g + ".selfUntil + " + g + ".selfSlackSeconds\n";
    s += "end\n";
    s += "function " + g + ".SelfHush(why)\n";
    s += "\tif not " + g + ".SelfTalking() then return false end\n";
    s += "\t" + g + ".selfUntil = 0\n";
    s += "\tlocal ok, err = pcall(function() player.human:InterruptDialogs() end)\n";
    s += "\t" + g + ".Log(\"BRIDGE Henry's own line cut short, \" .. tostring(why) .. (ok and \"\" or (\": InterruptDialogs raised \" .. tostring(err))))\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "function " + g + ".SelfTalk(id, q, field)\n";
    s += "\tlocal text = q[field]\n";
    s += "\tif (text == nil or text == \"\") and q.asideTexts ~= nil then text = q.asideTexts[field] end\n";
    s += "\tif text == nil or text == \"\" then return 0 end\n";
    s += "\tlocal asideVoiceKey = \"" + lua_escape(modid) + "_q_\" .. id .. \"_self_\" .. field\n";
    s += "\t" + g + ".VoiceScripted(asideVoiceKey, \"henry\", text, nil)\n";
    s += "\tlocal class = q.asides ~= nil and q.asides[field] or nil\n";
    s += "\tif class == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" Henry to himself (\" .. field .. \"): no bark of it, his voice alone\")\n";
    s += "\t\treturn 0\n";
    s += "\tend\n";
    s += "\tlocal seconds = math.max(" + g + ".selfMinSeconds, #text / " + g + ".speakRate)\n";
    s += "\t" + g + ".selfUntil = math.max(" + g + ".selfUntil, " + g + ".Now()) + seconds\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" Henry to himself (\" .. field .. \") for \" .. string.format(\"%.1f\", seconds) .. \"s\")\n";
    s += "\t" + g + ".Token(q, class)\n";
    s += "\treturn seconds\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SayAside(id, key)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil or key == nil or key == \"\" then return 0 end\n";
    s += "\tif " + g + ".active or " + g + ".InDialog() then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" \" .. tostring(key) .. \" aside kept back, in conversation\")\n";
    s += "\t\treturn 0\n";
    s += "\tend\n";
    s += "\tif q.asides == nil or q.asides[key] == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" ERROR: undeclared aside key=\" .. tostring(key))\n";
    s += "\t\treturn 0\n";
    s += "\tend\n";
    s += "\treturn " + g + ".SelfTalk(id, q, key)\n";
    s += "end\n";
    s += "\n";
    // A holder dressed for his part (notes.md 13 Oct 2026: Benesh says Paul Schmidt bought
    // a fine new coat, so Paul wears one). actor:EquipClothingPreset(guid) puts a shipped
    // clothing_preset on a soul -- proven on spawned NPCs (wildman-costume.md §8), tried
    // here on a level soul and said in the log either way. Once a session, when the
    // entity is loaded; a save keeps the clothes, as it keeps any inventory, and a session
    // that finds him already in it has put on the same again, which the preset tolerates.
    s += g + ".dressed = {}\n";
    s += g + ".boneProps = {}\n";
    s += g + ".bonePropSeq = 0\n";
    s += "function " + g + ".DetachProp(key)\n";
    s += "\tlocal rec = " + g + ".boneProps[key]\n";
    s += "\t" + g + ".boneProps[key] = nil\n";
    s += "\tif rec ~= nil and rec.propName ~= nil then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal e = System.GetEntityByName(rec.propName)\n";
    s += "\t\t\tif e ~= nil then\n";
    s += "\t\t\t\tif e.DetachThis ~= nil then pcall(function() e:DetachThis() end) end\n";
    s += "\t\t\t\tSystem.RemoveEntity(e.id)\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CleanupAllBoneProps()\n";
    s += "\tlocal keys = {}\n";
    s += "\tfor k, _ in pairs(" + g + ".boneProps or {}) do keys[#keys + 1] = k end\n";
    s += "\tfor _, k in ipairs(keys) do " + g + ".DetachProp(k) end\n";
    s += "\t-- Purge any BasicEntity clue/bone props deserialized from a .whs save (CryEngine strips\n";
    s += "\t-- their object_Model on reload, turning them into giant white placeholder cubes!).\n";
    s += "\tlocal function purge(nm)\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal e = System.GetEntityByName(nm)\n";
    s += "\t\t\tif e ~= nil then\n";
    s += "\t\t\t\tif e.DetachThis ~= nil then pcall(function() e:DetachThis() end) end\n";
    s += "\t\t\t\tSystem.RemoveEntity(e.id)\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tfor id, q in pairs(" + g + ".quests or {}) do\n";
    s += "\t\tif q ~= nil and q.inspect ~= nil then\n";
    s += "\t\t\tpurge(\"mn_alice_ribbon_\" .. id)\n";
    s += "\t\t\tpurge(\"mn_inspect_cloth_\" .. id)\n";
    s += "\t\t\tfor i = 1, 8 do\n";
    s += "\t\t\t\tpurge(\"mn_alice_ribbon_\" .. id .. \"_\" .. i)\n";
    s += "\t\t\t\tpurge(\"mn_inspect_cloth_\" .. id .. \"_\" .. i)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Attaches a non-physicalized static CGF prop to an NPC using AttachChild(prop.id, 1)
    // (ENTITY_ATTACH_KEEP_TRANSFORM) so CryEngine moves it natively in C++ at full render
    // framerate with zero strobing while walking. Always purges stale save-deserialized
    // copies and spawns a fresh session entity so object_Model is never lost on reload.
    s += "function " + g + ".AttachPropToBone(key, npcName, propName, model, bone, fwdOff, rightOff, upOff, scale, pitch)\n";
    s += "\tif " + g + ".boneProps[key] ~= nil then return true end\n";
    s += "\t-- Remove any legacy unsuffixed entity restored from a save file\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal stale = System.GetEntityByName(propName)\n";
    s += "\t\tif stale ~= nil then\n";
    s += "\t\t\tif stale.DetachThis ~= nil then pcall(function() stale:DetachThis() end) end\n";
    s += "\t\t\tSystem.RemoveEntity(stale.id)\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\t" + g + ".bonePropSeq = (" + g + ".bonePropSeq or 0) + 1\n";
    s += "\tlocal instName = propName .. \"_\" .. tostring(" + g + ".bonePropSeq)\n";
    s += "\tlocal rec = { key = key, npcName = npcName, propName = instName, baseName = propName, model = model,\n";
    s += "\t\tbone = bone or \"Head\", fwd = fwdOff or 0, right = rightOff or 0, up = upOff or 0,\n";
    s += "\t\tscale = scale or 0.25, pitch = pitch or 1.48, attached = false, lastDz = nil }\n";
    s += "\t" + g + ".boneProps[key] = rec\n";
    s += "\tlocal function attachNow(npc, bp, np, fx, fy, rx, ry)\n";
    s += "\t\tlocal wx = bp.x + fx * rec.fwd + rx * rec.right\n";
    s += "\t\tlocal wy = bp.y + fy * rec.fwd + ry * rec.right\n";
    s += "\t\tlocal wz = bp.z + rec.up\n";
    s += "\t\tlocal prop = System.GetEntityByName(rec.propName)\n";
    s += "\t\tif prop == nil then\n";
    s += "\t\t\tlocal ok, spawned = pcall(System.SpawnEntity, {\n";
    s += "\t\t\t\tclass = \"BasicEntity\", name = rec.propName,\n";
    s += "\t\t\t\tposition = { x = wx, y = wy, z = wz },\n";
    s += "\t\t\t\torientation = { x = 1, y = 0, z = 0 },\n";
    s += "\t\t\t\tscale = { x = rec.scale, y = rec.scale, z = rec.scale },\n";
    s += "\t\t\t\tproperties = { object_Model = rec.model,\n";
    s += "\t\t\t\t\tPhysics = { bPhysicalize = false, bRigidBody = false, bPushableByPlayers = false } },\n";
    s += "\t\t\t})\n";
    s += "\t\t\tif ok and spawned ~= nil then prop = spawned end\n";
    s += "\t\tend\n";
    s += "\t\tif prop == nil then return end\n";
    s += "\t\tif prop.DetachThis ~= nil then pcall(function() prop:DetachThis() end) end\n";
    s += "\t\tpcall(function() prop:SetWorldPos({ x = wx, y = wy, z = wz }) end)\n";
    s += "\t\tif prop.SetAngles ~= nil then\n";
    s += "\t\t\tlocal yaw = rec.pitch ~= 0 and math.atan2(-fy, -fx) or math.atan2(fy, fx)\n";
    s += "\t\t\tpcall(function() prop:SetAngles({ x = 0, y = rec.pitch, z = yaw }) end)\n";
    s += "\t\tend\n";
    s += "\t\tlocal okA = false\n";
    s += "\t\tif npc.AttachChild ~= nil then\n";
    s += "\t\t\tokA = pcall(function() npc:AttachChild(prop.id, 1) end)\n";
    s += "\t\tend\n";
    s += "\t\trec.attached = okA\n";
    s += "\t\trec.lastDz = bp.z - np.z\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE boneProp %s (%s) attached=%s dz=%.2f on %s\", key, rec.propName, tostring(okA), rec.lastDz, rec.npcName))\n";
    s += "\tend\n";
    s += "\tlocal function tick()\n";
    s += "\t\tif " + g + ".boneProps[key] ~= rec then return end\n";
    s += "\t\tlocal nextMs = 1000\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal npc = System.GetEntityByName(rec.npcName)\n";
    s += "\t\t\tlocal me = " + g + ".Player()\n";
    s += "\t\t\tif npc == nil or me == nil or npc.GetWorldPos == nil or me.GetWorldPos == nil then return end\n";
    s += "\t\t\tlocal np, mp = npc:GetWorldPos(), me:GetWorldPos()\n";
    s += "\t\t\tif np == nil or mp == nil then return end\n";
    s += "\t\t\tlocal dist = math.sqrt((np.x - mp.x) ^ 2 + (np.y - mp.y) ^ 2)\n";
    s += "\t\t\tif dist > 30 then return end\n";
    s += "\t\t\tnextMs = 250\n";
    s += "\t\t\tlocal bp = nil\n";
    s += "\t\t\tif npc.GetBonePos ~= nil then pcall(function() bp = npc:GetBonePos(rec.bone) end) end\n";
    s += "\t\t\tif type(bp) ~= \"table\" or type(bp.x) ~= \"number\" or (bp.x == 0 and bp.y == 0 and bp.z == 0) then\n";
    s += "\t\t\t\tbp = { x = np.x, y = np.y, z = np.z + 1.55 }\n";
    s += "\t\t\tend\n";
    s += "\t\t\tlocal dz = bp.z - np.z\n";
    s += "\t\t\tlocal prop = System.GetEntityByName(rec.propName)\n";
    s += "\t\t\tif not rec.attached or prop == nil or rec.lastDz == nil or math.abs(dz - rec.lastDz) > 0.08 then\n";
    s += "\t\t\t\tlocal d = npc.GetDirectionVector ~= nil and npc:GetDirectionVector() or { x = 0, y = 1, z = 0 }\n";
    s += "\t\t\t\tlocal fx, fy = d.x or 0, d.y or 1\n";
    s += "\t\t\t\tlocal len = math.sqrt(fx * fx + fy * fy)\n";
    s += "\t\t\t\tif len > 0.001 then fx, fy = fx / len, fy / len else fx, fy = 0, 1 end\n";
    s += "\t\t\t\tlocal rx, ry = fy, -fx\n";
    s += "\t\t\t\tattachNow(npc, bp, np, fx, fy, rx, ry)\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\t\tpcall(function() Script.SetTimer(nextMs, tick) end)\n";
    s += "\tend\n";
    s += "\ttick()\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    s += g + ".matildaPieBuff = \"c791e342-5a8b-5d14-9e27-4b6f8a1c3d09\"\n";
    s += g + ".emptyWeaponPreset = \"10101010-c8cb-81dd-40f1-2f0554804f83\"\n";
    s += "function " + g + ".WatchPieBuff()\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tif me == nil or me.soul == nil or me.soul.HasBuff == nil then return end\n";
    s += "\tlocal ok, has = pcall(function() return me.soul:HasBuff(" + g + ".matildaPieBuff) end)\n";
    s += "\tif not ok or has ~= true then return end\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal h = me.soul.GetState ~= nil and me.soul:GetState(\"hunger\") or nil\n";
    s += "\t\tif type(h) == \"number\" and (h < 95 or h > 100) and me.soul.SetState ~= nil then\n";
    s += "\t\t\tme.soul:SetState(\"hunger\", math.max(95, math.min(100, 98)))\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".StripNpcWeapons(e)\n";
    s += "\tif e == nil then return false end\n";
    s += "\tlocal ok = false\n";
    s += "\tif e.actor ~= nil and e.actor.EquipWeaponPreset ~= nil then\n";
    s += "\t\tok = pcall(function() e.actor:EquipWeaponPreset(" + g + ".emptyWeaponPreset) end)\n";
    s += "\tend\n";
    s += "\tif e.inventory ~= nil and e.inventory.DeleteItemOfClass ~= nil then\n";
    s += "\t\tfor _, dcls in ipairs({ \"3a640e5d-d8bd-4e8b-b61d-8cd5180e79e7\", \"00b0039b-daa4-4f32-ac7f-69a6a2e0add8\" }) do\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tlocal cnt = e.inventory.GetCountOfClass ~= nil and e.inventory:GetCountOfClass(dcls) or 0\n";
    s += "\t\t\t\tif cnt > 0 then e.inventory:DeleteItemOfClass(dcls, cnt) end\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\treturn ok\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchDress(id, q, pp)\n";
    s += "\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\tif not " + g + ".QuestOn(id) and not (f.accepted and not f.done) then return end\n";
    s += "\tif " + g + ".dressed[id] == \"done\" then return end\n";
    s += "\tlocal function applySide(tag, soulName, preset, stripWep)\n";
    s += "\t\tif preset == nil and not stripWep then return true end\n";
    s += "\t\tlocal k = id .. \":\" .. tag\n";
    s += "\t\tif " + g + ".dressed[k] ~= nil then return true end\n";
    s += "\t\tif soulName == nil or soulName == \"\" then " + g + ".dressed[k] = \"skip\"; return true end\n";
    s += "\t\tlocal e = nil\n";
    s += "\t\tpcall(function() e = System.GetEntityByName(soulName) end)\n";
    s += "\t\tif e == nil or e.actor == nil then return false end\n";
    s += "\t\tlocal ok = true\n";
    s += "\t\tif preset ~= nil and e.actor.EquipClothingPreset ~= nil then\n";
    s += "\t\t\tlocal err\n";
    s += "\t\t\tok, err = pcall(function() return e.actor:EquipClothingPreset(preset) end)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" dress \" .. soulName .. \" in \" .. preset .. \" -> \" .. tostring(ok) .. \" \" .. tostring(err))\n";
    s += "\t\tend\n";
    s += "\t\tif stripWep then\n";
    s += "\t\t\tlocal sw = " + g + ".StripNpcWeapons(e)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" strip weapons on \" .. soulName .. \" -> \" .. tostring(sw))\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".dressed[k] = ok and \"on\" or \"failed\"\n";
    s += "\t\tif ok and tag == \"t\" and q.inspect ~= nil then\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tlocal hr = Calendar.GetWorldHourOfDay()\n";
    s += "\t\t\t\tlocal ep = e:GetWorldPos()\n";
    s += "\t\t\t\tif type(hr) == \"number\" and hr >= 8.0 and hr < 19.0 and ep ~= nil and " + g + ".Indoors(ep) == true then\n";
    s += "\t\t\t\t\t" + g + ".NpcWalkTo(q.target, { x = 3053.5, y = 754.9, z = 56.5 }, { speed = \"Walk\" })\n";
    s += "\t\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" nudged \" .. q.target .. \" outdoors for daytime accessibility\")\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\t\treturn true\n";
    s += "\tend\n";
    s += "\tlocal dt = applySide(\"t\", q.target, q.dress, q.stripWeaponsTarget == true)\n";
    s += "\tlocal dg = applySide(\"g\", q.giver, q.dressGiver, q.stripWeaponsGiver == true)\n";
    s += "\tif dt and dg then " + g + ".dressed[id] = \"done\" end\n";
    s += "end\n";
    s += "\n";
    // The one the holder goes to live with, dressed for town (wed_soul, dress_wed; 20 Nov
    // 2026: Ellen out of her rags) once the wedding is reckoned -- wedHours of the calendar
    // after the handover, the same reckoning as the graph's wedTimer, which moves the pair
    // into town -- and when she is loaded. Once a session, as WatchDress: a save keeps the
    // clothes. The log line is what the first pass reads.
    s += g + ".wedDressed = {}\n";
    s += "function " + g + ".WatchWed(id, q, pp)\n";
    s += "\tif " + g + ".wedDressed[id] ~= nil then return end\n";
    s += "\tlocal f = (" + g + ".state.quests or {})[id]\n";
    s += "\tif not " + g + ".WedReckoned(id, f) then return end\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(q.wedSoul) end)\n";
    s += "\tif e == nil or e.actor == nil or e.actor.EquipClothingPreset == nil then return end\n";
    s += "\tlocal ok, err = pcall(function() return e.actor:EquipClothingPreset(q.wedDress) end)\n";
    s += "\t" + g + ".wedDressed[id] = ok and \"on\" or \"failed\"\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" wed: \" .. q.wedSoul .. \" dressed in \" .. q.wedDress .. \" -> \" .. tostring(ok) .. \" \" .. tostring(err))\n";
    s += "end\n";
    s += "\n";
    // A find's keepsake (*Widow's View*; behaviors.md §6.1a, §10.4). Laid when the errand is
    // taken up (QuestCommand accept -> LayKeepsake) and, if that failed -- the spot too far
    // out to place at, a load that wiped it -- tried again from the watch while Henry is
    // within keepsakeMetres of the spot and has not got it. The laying is the probes'
    // recipe: the class made in Henry's pocket, found, and put down on a spot entity at the
    // ground height of the spot, so an item of the class lies there for the objective's
    // ItemOnGroundAsset to mark. Then his pocket is watched: holding it is the store's
    // `keepsake` (the letter e), which the app reads to answer the hand-in with the giver's
    // thanks_keepsake; QuestDelivered takes it with the things.
    s += g + ".keepsakeMetres = " + std::to_string(kKeepsakeMetres) + "\n";
    s += g + ".arriveMetres = " + std::to_string(kFindArriveMetres) + "\n";
    s += "function " + g + ".LayKeepsake(id, why)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil or q.keepsake == nil or q.spot == nil then return false end\n";
    s += "\tlocal f = " + g + ".state.quests[id]\n";
    s += "\tif type(f) ~= \"table\" then f = {}; " + g + ".state.quests[id] = f end\n";
    s += "\tif f.laid then return true end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p == nil then return false end\n";
    // Set down a little above the ground hit (kKeepsakeLiftMetres), so it shows over the
    // flowers (bugs.txt 18 Nov 2026).
    s += "\tlocal z = " + g + ".Ground(q.spot[1], q.spot[2], q.spot[3]) + " + health_text(kKeepsakeLiftMetres) + "\n";
    s += "\tlocal spot = " + g + ".SpotEntity(\"moonshine_keepsake_\" .. id, q.spot[1], q.spot[2], z)\n";
    s += "\tif spot == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" keepsake not laid (\" .. tostring(why) .. \"): no spot entity\")\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tif " + g + ".Count(p, q.keepsake) <= 0 then p.inventory:CreateItem(q.keepsake, 100, 1) end\n";
    s += "\t\tlocal wuid = p.inventory:FindItem(q.keepsake)\n";
    s += "\t\tif wuid == nil then error(\"the keepsake could not be made\") end\n";
    s += "\t\tp.human:PlaceItem(wuid, spot.id, false)\n";
    s += "\tend)\n";
    s += "\tif not ok or " + g + ".Count(p, q.keepsake) > 0 then\n";
    s += "\t\tpcall(function() p.inventory:DeleteItemOfClass(q.keepsake, " + g + ".Count(p, q.keepsake)) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" keepsake not laid (\" .. tostring(why) .. \"): \" .. tostring(err))\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\tf.laid = true\n";
    s += "\tf.laidZ = z\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" keepsake laid at \" .. string.format(\"%.1f,%.1f,%.1f\", q.spot[1], q.spot[2], z) .. \" (\" .. tostring(why) .. \")\")\n";
    s += "\tpcall(" + g + ".QuestFlags)\n";
    s += "\t" + g + ".ScaleKeepsake(id, q, f)\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    // The keepsake drawn bigger than its model (emit.hpp kKeepsakeScale; bugs.txt 19 Nov
    // 2026): the placed item's entity, found near the spot once it is laid -- the one
    // entity there that is neither the spot nor a soul -- and scaled. The scale is the
    // entity's, not the save's, so it is done again each session from the watch (f.scaled
    // is this session's); and the engine may make the entity a frame after PlaceItem, so a
    // miss is tried again from the watch while Henry is near and has not got it.
    s += g + ".keepsakeScale = " + health_text(kKeepsakeScale) + "\n";
    s += g + ".keepsakeScaleMetres = " + health_text(kKeepsakeScaleMetres) + "\n";
    s += g + ".keepsakeScaled = {}\n";
    s += "function " + g + ".ScaleKeepsake(id, q, f)\n";
    s += "\tif " + g + ".keepsakeScaled[id] then return true end\n";
    s += "\tif " + g + ".keepsakeScale == 1 or q.spot == nil then return false end\n";
    s += "\tlocal z = f.laidZ or q.spot[3]\n";
    s += "\tlocal item = nil\n";
    s += "\tpcall(function()\n";
    s += "\t\tfor _, e in ipairs(System.GetEntitiesInSphere({ x = q.spot[1], y = q.spot[2], z = z }, " + g + ".keepsakeScaleMetres) or {}) do\n";
    s += "\t\t\tif e.class ~= \"AudioTriggerSpot\" and e.soul == nil and e.actor == nil and e.SetScale ~= nil then item = e end\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\tif item == nil then return false end\n";
    s += "\tlocal ok, err = pcall(function() item:SetScale(" + g + ".keepsakeScale) end)\n";
    s += "\tlocal now = nil\n";
    s += "\tpcall(function() now = item:GetScale() end)\n";
    s += "\t" + g + ".keepsakeScaled[id] = ok\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" keepsake scaled x\" .. tostring(" + g + ".keepsakeScale) .. \" -> \" .. tostring(ok) .. \" \" .. tostring(err or now))\n";
    s += "\treturn ok\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchKeepsake(id, q, pp)\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal has = " + g + ".Count(p, q.keepsake) > 0\n";
    s += "\tif has ~= (f.keepsake == true) then\n";
    s += "\t\t" + g + ".StateQuest(id, has and \"keepsake\" or \"keepsake_gone\")\n";
    s += "\tend\n";
    s += "\tlocal d = math.sqrt((pp.x - q.spot[1]) ^ 2 + (pp.y - q.spot[2]) ^ 2)\n";
    s += "\tif not f.laid and not has then\n";
    s += "\t\tif d <= " + g + ".keepsakeMetres then " + g + ".LayKeepsake(id, \"near\") end\n";
    s += "\tend\n";
    s += "\tif f.laid and not has and d <= " + g + ".keepsakeMetres then " + g + ".ScaleKeepsake(id, q, f) end\n";
    // Henry's word as he comes to the patch (q.arrived; bugs.txt 18 Nov 2026): once, within
    // arriveMetres, before he has the keepsake in hand -- with it he has been here.
    s += "\tif q.arrived ~= nil and not f.arrived and not has and d <= " + g + ".arriveMetres then\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"arrived\")\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" Henry at the patch, \" .. string.format(\"%.1f\", d) .. \"m from the spot\")\n";
    s += "\t\t" + g + ".SeekAside(id, q, q.arrived, \"arrived\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // A seek's search mark (bugs.txt 9 Nov 2026; emit.hpp search_class): the keepsake's
    // recipe for the thing the search objective's marker sits on, laid at the pin -- the
    // animal's first point, where she is made and calls as Henry comes within
    // seekCallMetres, so what the map marks is where she is seen and heard -- when the
    // first holder is asked (QuestCommand clue), and tried again from WatchSeek while the
    // search is open, the mark unlaid and Henry within keepsakeMetres. Henry pocketing the
    // thing takes the marker with it, as the keepsake's does; by then he is there.
    s += "function " + g + ".SearchPin(q)\n";
    s += "\tif q.path ~= nil and q.path[1] ~= nil then return q.path[1] end\n";
    s += "\treturn q.spot\n";
    s += "end\n";
    s += "function " + g + ".LaySearchMark(id, why)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil or q.searchMark == nil then return false end\n";
    s += "\tlocal at = " + g + ".SearchPin(q)\n";
    s += "\tif at == nil then return false end\n";
    s += "\tlocal f = " + g + ".state.quests[id]\n";
    s += "\tif type(f) ~= \"table\" then f = {}; " + g + ".state.quests[id] = f end\n";
    s += "\tif f.markLaid then return true end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p == nil then return false end\n";
    s += "\tlocal z = " + g + ".Ground(at[1], at[2], at[3])\n";
    s += "\tlocal spot = " + g + ".SpotEntity(\"moonshine_searchmark_\" .. id, at[1], at[2], z)\n";
    s += "\tif spot == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" search mark not laid (\" .. tostring(why) .. \"): no spot entity\")\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tif " + g + ".Count(p, q.searchMark) <= 0 then p.inventory:CreateItem(q.searchMark, 100, 1) end\n";
    s += "\t\tlocal wuid = p.inventory:FindItem(q.searchMark)\n";
    s += "\t\tif wuid == nil then error(\"the search mark could not be made\") end\n";
    s += "\t\tp.human:PlaceItem(wuid, spot.id, false)\n";
    s += "\tend)\n";
    s += "\tif not ok or " + g + ".Count(p, q.searchMark) > 0 then\n";
    s += "\t\tpcall(function() p.inventory:DeleteItemOfClass(q.searchMark, " + g + ".Count(p, q.searchMark)) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" search mark not laid (\" .. tostring(why) .. \"): \" .. tostring(err))\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"marklaid\")\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" search mark laid at \" .. string.format(\"%.1f,%.1f,%.1f\", at[1], at[2], z) .. \" (\" .. tostring(why) .. \")\")\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    // A seek's holders' marker gate (bugs.txt 9 Nov 2026, "Lene was indoors in a private
    // area when I found her"; emit.hpp clue_shown_class): WatchGiver's reading under each
    // holder still to be asked, while the errand is on and the animal unfound -- closed
    // where Henry reaching her would be trespass (Trespass), open elsewhere, a change held
    // for two ticks before it counts -- and on a change one token of her hidden or shown
    // class for the graph's triggers on her objective, the store told (`clueHidden` by
    // soul). A holder the level cannot place changes nothing. A save mid-hide keeps the
    // store with the graph, so a load puts no second token where the map already agrees.
    s += g + ".cluePending = {}\n";
    s += "function " + g + ".WatchClues(id, q)\n";
    s += "\tif q.clues == nil then return end\n";
    s += "\tlocal f = " + g + ".state.quests[id]\n";
    s += "\tif type(f) ~= \"table\" or not f.accepted or f.done or f.seen then return end\n";
    s += "\tlocal asked = f.clues or {}\n";
    s += "\tlocal hidden = f.clueHidden or {}\n";
    s += "\tlocal pending = " + g + ".cluePending[id] or {}\n";
    s += "\t" + g + ".cluePending[id] = pending\n";
    s += "\tfor _, c in ipairs(q.clues) do\n";
    s += "\t\tif not asked[c.soul] then\n";
    s += "\t\t\tlocal gp = nil\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tlocal e = System.GetEntityByName(c.soul)\n";
    s += "\t\t\t\tif e == nil or (e.actor ~= nil and e.actor:IsDead()) then return end\n";
    s += "\t\t\t\tgp = e:GetWorldPos()\n";
    s += "\t\t\tend)\n";
    s += "\t\t\tlocal closed = nil\n";
    s += "\t\t\tif gp ~= nil then closed = " + g + ".Trespass(gp) end\n";
    s += "\t\t\tif closed ~= nil then\n";
    s += "\t\t\t\tlocal has = hidden[c.soul] == true\n";
    s += "\t\t\t\tif closed == has then\n";
    s += "\t\t\t\t\tpending[c.soul] = nil\n";
    s += "\t\t\t\telseif pending[c.soul] ~= closed then\n";
    s += "\t\t\t\t\tpending[c.soul] = closed\n";
    s += "\t\t\t\telse\n";
    s += "\t\t\t\t\tpending[c.soul] = nil\n";
    s += "\t\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" clue holder \" .. (closed and \"closed\" or \"open\") .. \" \" .. c.soul\n";
    s += "\t\t\t\t\t\t.. string.format(\" at %.1f,%.1f,%.1f\", gp.x, gp.y, gp.z))\n";
    s += "\t\t\t\t\tpcall(" + g + ".StateQuest, id, (closed and \"cluehidden_\" or \"clueshown_\") .. c.soul)\n";
    s += "\t\t\t\t\t" + g + ".Token(q, closed and c.hidden or c.shown)\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // A retrieve's chest (In the Stocks' sacristan; behaviors.md §6.3, proven): the thing
    // lies in a Stash of the mod's own at q.chest rather than in the holder's pocket. Spawned
    // from the watch when Henry is within chestMetres of the spot and the errand is on --
    // once: the store's `chest` says it stands, and the entity's name is looked for first,
    // since a spawned chest and its contents survive a save and reload (§6.3) while the
    // store might not have. The shipped Prefabs/Chest/chest.xml shape: the rustic model
    // (a .cdf, which the lockpicking camera wants), the Chest category, nobody's (so
    // opening it is not the crime; the house is the holder's and his household's business,
    // which the helper's door settles), locked at chestLock on the engine's 0..1 with the
    // difficulty overridden -- the model's own would be the rustic chest's 11.2/20 -- and
    // keyed to the quest's key class, so the key the helper gets Henry offers "Unlock and
    // open" and the game's generated master keys do not. bSkipAngleCheck so it opens from
    // any side of a cramped room. The thing goes in by the proven route: made in Henry's
    // pocket, moved to the chest's inventory by class (and the paper after it, where one is
    // written). Its leaving the chest is the errand's mid-moment (notes.md 14 Oct 2026: the
    // fetch objective stood open after the chest was emptied): once the chest stands, the
    // watch looks for the thing in Henry's pocket, and the first time it is there makes the
    // quest's taken token for the graph's trigger (the fetch Completed, the return open, the
    // holder's menu closed) and notes it in the store. The chest's facing is the spot's
    // fourth figure, a yaw in degrees (0 faces +y, 90 faces +x), so it stands square to the
    // room's furniture; the pose at spawn is a forward vector.
    s += g + ".chestMetres = " + std::to_string(kChestMetres) + "\n";
    // The chest's paper once the chest stands: in Henry's pocket or not (the store's
    // `paper`, flag j, which the app reads for the giver's row about it), and read -- the
    // graph's read token found in his pocket (emit.cpp, the paperRead trigger), taken away
    // and answered with his line, once (bugs.txt 18 Nov 2026: "Strange, why does Paul
    // have the watch shifts?"). Not over a conversation; the inventory he read it from is
    // not one.
    s += "function " + g + ".WatchPaper(id, q, f)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal has = " + g + ".Count(p, q.paper) > 0\n";
    s += "\tif has ~= (f.paper == true) then\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, has and \"paper\" or \"paper_gone\")\n";
    s += "\tend\n";
    s += "\tif q.readToken == nil or f.paperRead then return end\n";
    s += "\tif " + g + ".Count(p, q.readToken) == 0 then return end\n";
    s += "\t" + g + ".TokenGone(q.readToken)\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"paper_read\")\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" Henry has read the paper\")\n";
    s += "\t" + g + ".SeekAside(id, q, q.paperRead, \"paperRead\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchChest(id, q, pp)\n";
    s += "\tlocal f = " + g + ".state.quests[id]\n";
    s += "\tif type(f) ~= \"table\" then f = {}; " + g + ".state.quests[id] = f end\n";
    s += "\tif q.chest == nil then return end\n";
    s += "\tif f.chest then\n";
    s += "\t\tif q.paper ~= nil then " + g + ".WatchPaper(id, q, f) end\n";
    s += "\t\tif not f.taken and " + g + ".Count(" + g + ".Player(), q.item) > 0 then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" thing taken from the chest, have=\" .. " + g +
         ".Count(" + g + ".Player(), q.item))\n";
    s += "\t\t\tpcall(" + g + ".StateQuest, id, \"taken\")\n";
    s += "\t\t\t" + g + ".Token(q, q.taken)\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal name = \"mn_chest_\" .. id\n";
    s += "\tlocal standing = nil\n";
    s += "\tpcall(function() standing = System.GetEntityByName(name) end)\n";
    s += "\tif standing ~= nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" chest already standing\")\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"chest\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal d = math.sqrt((pp.x - q.chest[1]) ^ 2 + (pp.y - q.chest[2]) ^ 2)\n";
    s += "\tif d > " + g + ".chestMetres then return end\n";
    s += "\tlocal ok, chest = pcall(System.SpawnEntity, {\n";
    s += "\t\tclass = \"Stash\", name = name,\n";
    s += "\t\tposition = { x = q.chest[1], y = q.chest[2], z = q.chest[3] },\n";
    s += "\t\torientation = { x = math.sin(math.rad(q.chest[4] or 0)), y = math.cos(math.rad(q.chest[4] or 0)), z = 0 },\n";
    s += "\t\tproperties = {\n";
    s += "\t\t\tobject_Model = \"objects/characters/assets/chest/chest_rustic_a.cdf\",\n";
    s += "\t\t\tsWH_AI_EntityCategory = \"Chest\", bOwnedByHome = false, bSkipAngleCheck = true,\n";
    s += "\t\t\tLock = { bLocked = true, bCanLockPick = true, bCanUnlockWithDynamicKey = false,\n";
    s += "\t\t\t\tbLockDifficultyOverride = true, fLockDifficulty = q.chestLock or 0.9,\n";
    s += "\t\t\t\tguidItemClassId = q.keyClass },\n";
    s += "\t\t\tDatabase = { sInventoryPreset = \"inventory_empty\", nRestockPeriodDays = 0, nDestockPeriodDays = 0 },\n";
    s += "\t\t},\n";
    s += "\t})\n";
    s += "\tif not ok or chest == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" chest could not be made: \" .. tostring(chest))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal moved = 0\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal okm, err = pcall(function()\n";
    s += "\t\tlocal inv = chest:GetInventoryToOpen()\n";
    s += "\t\tif inv == nil or inv == 0 then error(\"the chest has no inventory\") end\n";
    s += "\t\tp.inventory:CreateItem(q.item, 100, 1)\n";
    s += "\t\tmoved = p.inventory:MoveItemOfClass(inv, q.item, 1, true) or 0\n";
    s += "\t\tif q.paper ~= nil then\n";
    s += "\t\t\tp.inventory:CreateItem(q.paper, 100, 1)\n";
    s += "\t\t\tp.inventory:MoveItemOfClass(inv, q.paper, 1, true)\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\tif not okm then " + g + ".Log(\"BRIDGE quest \" .. id .. \" chest could not be filled: \" .. tostring(err)) end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" chest made at \" .. string.format(\"%.1f,%.1f,%.1f\", q.chest[1], q.chest[2], q.chest[3])\n";
    s += "\t\t.. \" lock=\" .. tostring(q.chestLock) .. \" moved=\" .. tostring(moved) .. \" have=\" .. " + g + ".Count(p, q.item))\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"chest\")\n";
    s += "end\n";
    s += "\n";
    // A travel: the one looked at, within the graph's distance. Not a body: the graph's
    // trigger goes quiet at the death (see the watching state), and so does this, or the
    // store would say seen where the journal says dead.
    // The face (q.mood, a fa_idle_* clip) goes on when Henry is within moodMetres -- far
    // enough out that it is set before he can read it, close enough that the clip is not
    // running on half the town -- and is stopped once seen, so a later conversation with
    // the target has its lipsync back. A load wipes layer 13 with everything else, so the
    // start is retried while he is in range and the errand unseen; StartAnimation on a
    // clip already looping is harmless.
    s += g + ".moodMetres = " + std::to_string(kTravelMoodMetres) + "\n";
    s += g + ".moodOn = {}\n";
    s += "function " + g + ".TargetFace(e, clip, on)\n";
    s += "\tlocal ok = false\n";
    s += "\tpcall(function()\n";
    s += "\t\tif on then\n";
    s += "\t\t\tif (e:GetAnimationLength(0, clip) or 0) <= 0 then return end\n";
    s += "\t\t\te:StartAnimation(0, clip, 13, 0.2, 1.0, true)\n";
    s += "\t\telse\n";
    s += "\t\t\te:StopAnimation(0, 13)\n";
    s += "\t\tend\n";
    s += "\t\tok = true\n";
    s += "\tend)\n";
    s += "\treturn ok\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchTravel(id, q, pp)\n";
    s += "\tlocal tp, ent = nil, nil\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal e = System.GetEntityByName(q.target)\n";
    s += "\t\tif e.actor ~= nil and e.actor:IsDead() then return end\n";
    s += "\t\ttp = e:GetWorldPos()\n";
    s += "\t\tent = e\n";
    s += "\tend)\n";
    s += "\tif tp == nil then return end\n";
    s += "\tlocal d = math.sqrt((pp.x - tp.x) ^ 2 + (pp.y - tp.y) ^ 2)\n";
    s += "\tif q.mood ~= nil and d <= " + g + ".moodMetres and " + g + ".moodOn[id] == nil then\n";
    s += "\t\tif " + g + ".TargetFace(ent, q.mood, true) then\n";
    s += "\t\t\t" + g + ".moodOn[id] = " + g + ".Now()\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" face \" .. q.mood .. \" on \" .. q.target)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif d <= " + g + ".watchMetres then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" seen \" .. q.target .. \" at \" .. string.format(\"%.1f\", d) .. \"m\")\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"seen\")\n";
    s += "\t\tif q.mood ~= nil then " + g + ".TargetFace(ent, q.mood, false); " + g + ".moodOn[id] = nil end\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // An exposure (Words Must Not Fail, notes.md 21 Oct 2026): the holder caught in the
    // night where he should not be. Henry within exposeMetres of the holder -- the width of
    // a room, so the wall of the house is between them otherwise -- with the holder within
    // exposeWithMetres of the one he is caught with (the two sides of a double bed are a
    // pace apart) in the quest's night window. Neither dead. Then the store (seen, which
    // QuestFlags writes to the menu's global, so the expose row is there the next time
    // Henry speaks to him) and the token for the graph's caught trigger (log_caught).
    s += g + ".exposeMetres = " + health_text(kExposeMetres) + "\n";
    s += g + ".exposeWithMetres = " + health_text(kExposeWithMetres) + "\n";
    s += g + ".enterWithMetres = " + health_text(kEnterWithMetres) + "\n";
    s += g + ".enterNearMetres = " + health_text(kEnterNearMetres) + "\n";
    s += g + ".enterSeeMetres = " + health_text(kEnterSeeMetres) + "\n";
    s += g + ".enterHoursBefore = " + health_text(kEnterHoursBefore) + "\n";
    s += g + ".entered = {}\n";
    // Whether the level labels the point `interior`: true, false, or nil when it cannot say
    // (no XGenAIModule, as in the harness).
    s += "function " + g + ".Indoors(p)\n";
    s += "\tlocal ok, r = pcall(function() return XGenAIModule.IsPointInAreaWithLabel(p, \"interior\") end)\n";
    s += "\tif not ok then return nil end\n";
    s += "\treturn r == true\n";
    s += "end\n";
    // How far the holder at tp is from her home: on the flat from the bed (q.bedPos, off
    // routine_bed_target) where the quest has one, since she is about the house and yard of
    // an evening and is no fixed point; else from her in three dimensions.
    s += "function " + g + ".HomeGap(q, tp, wp)\n";
    s += "\tif q.bedPos ~= nil then return math.sqrt((q.bedPos.x - tp.x) ^ 2 + (q.bedPos.y - tp.y) ^ 2) end\n";
    s += "\treturn math.sqrt((wp.x - tp.x) ^ 2 + (wp.y - tp.y) ^ 2 + (wp.z - tp.z) ^ 2)\n";
    s += "end\n";
    // Henry's aside at the door (notes.md 23 Oct 2026, `enters`): the holder gone in to the
    // witness in the evening, Henry near enough to have seen the door. Once a night: the
    // mark clears when the hour leaves the window, not as either of them moves (notes.md
    // 25 Oct 2026, three in one evening). See emit.hpp kEnter*.
    s += "function " + g + ".WatchEnters(id, q, pp, tp, wp)\n";
    s += "\tif q.enters == nil then return end\n";
    s += "\tif not " + g + ".HourIn({ q.hours[1] - " + g + ".enterHoursBefore, q.hours[2] }) then\n";
    s += "\t\t" + g + ".entered[id] = nil\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif " + g + ".entered[id] then return end\n";
    s += "\tlocal home = " + g + ".HomeGap(q, tp, wp)\n";
    s += "\tif home > " + g + ".enterWithMetres then return end\n";
    s += "\tlocal inside = " + g + ".Indoors(tp)\n";
    s += "\tif inside ~= true and home > " + g + ".enterNearMetres then return end\n";
    s += "\tlocal d = math.sqrt((pp.x - tp.x) ^ 2 + (pp.y - tp.y) ^ 2)\n";
    s += "\tif d > " + g + ".enterSeeMetres then return end\n";
    s += "\t" + g + ".entered[id] = true\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" enters \" .. q.target .. \" in to \" .. q.seenWith .. \" at \"\n";
    s += "\t\t.. string.format(\"%.1f\", d) .. \"m, \" .. string.format(\"%.1f\", home)\n";
    s += "\t\t.. (q.bedPos ~= nil and \"m from the bed\" or \"m from her\")\n";
    s += "\t\t.. (inside == nil and \", unlabelled\" or (inside and \"\" or \", at the door\")))\n";
    s += "\tif " + g + ".active or " + g + ".InDialog() then return end\n";
    // Nor with Henry at the bedside already, in the night's hours: this same tick is the
    // catching, which has its own line (the waking), and two barks of his asked for in
    // one breath are said one after the other, fifteen seconds of them before the Talk.
    s += "\tif " + g + ".HourIn(q.hours)\n";
    s += "\t\tand math.sqrt((pp.x - tp.x) ^ 2 + (pp.y - tp.y) ^ 2 + (pp.z - tp.z) ^ 2) <= " + g + ".exposeMetres\n";
    s += "\t\tand math.sqrt((wp.x - tp.x) ^ 2 + (wp.y - tp.y) ^ 2 + (wp.z - tp.z) ^ 2) <= " + g + ".exposeWithMetres then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" enters not said, Henry is at the bedside\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".SelfTalk(id, q, \"enters\")\n";
    s += "end\n";
    s += "function " + g + ".WatchExpose(id, q, pp)\n";
    s += "\tlocal tp, wp = nil, nil\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal e = System.GetEntityByName(q.target)\n";
    s += "\t\tif e.actor ~= nil and e.actor:IsDead() then return end\n";
    s += "\t\tlocal w = System.GetEntityByName(q.seenWith)\n";
    s += "\t\tif w.actor ~= nil and w.actor:IsDead() then return end\n";
    s += "\t\ttp = e:GetWorldPos()\n";
    s += "\t\twp = w:GetWorldPos()\n";
    s += "\tend)\n";
    // The look hint first, and with or without the two of them: a holder the level has
    // let go of is not being followed, and the hint must come down for him too.
    s += "\tif q.lookOn ~= nil then pcall(" + g + ".WatchLook, id, q, pp, tp, wp) end\n";
    s += "\tif tp == nil or wp == nil then return end\n";
    // The quick tick (emit.hpp kWatchQuickMs): the holder near Henry in the hours of the
    // door aside or the street, when a second's delay shows.
    s += "\tif (q.enters ~= nil or q.followHours ~= nil)\n";
    s += "\t\tand math.sqrt((pp.x - tp.x) ^ 2 + (pp.y - tp.y) ^ 2) <= " + g + ".enterSeeMetres\n";
    s += "\t\tand " + g + ".HourIn({ q.hours[1] - math.max(" + g + ".enterHoursBefore, " + g +
         ".followHoursBefore), q.hours[2] }) then\n";
    s += "\t\t" + g + ".watchQuick = true\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".WatchEnters, id, q, pp, tp, wp)\n";
    s += "\tif q.followHours ~= nil then\n";
    s += "\t\tpcall(" + g + ".FollowMorning, id, q)\n";
    s += "\t\tpcall(" + g + ".WatchMarker, id, q)\n";
    s += "\t\tpcall(" + g + ".WatchFollow, id, q, pp, tp, wp)\n";
    s += "\tend\n";
    s += "\tif not " + g + ".HourIn(q.hours) then return end\n";
    s += "\tlocal d = math.sqrt((pp.x - tp.x) ^ 2 + (pp.y - tp.y) ^ 2 + (pp.z - tp.z) ^ 2)\n";
    s += "\tlocal together = math.sqrt((wp.x - tp.x) ^ 2 + (wp.y - tp.y) ^ 2 + (wp.z - tp.z) ^ 2)\n";
    s += "\tif d > " + g + ".exposeMetres or together > " + g + ".exposeWithMetres then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" caught \" .. q.target .. \" with \" .. q.seenWith .. \" at \"\n";
    s += "\t\t.. string.format(\"%.1f\", d) .. \"m, \" .. string.format(\"%.1f\", together) .. \"m apart\")\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"seen\")\n";
    s += "\t" + g + ".Token(q)\n";
    // The bedside (notes.md 22 Oct 2026): Henry says what wakes the man, in his own voice
    // and as a bark of his own (SelfTalk), and the engine is asked for the holder's Talk
    // (RequestDialog, the Attempt shape) a few seconds on, once the token has landed and the
    // seen global is up so that the Talk opens on the bedside sequence and not the day's --
    // and once his own line is done, since the engine has Henry in a dialogue for as long
    // as his bark is up and the look below would take it for a talk already open.
    // Our own held conversation is never a candidate for it, since the holder has no role of
    // ours granted outside a session; the game's own Talk on him is the one match. The
    // request only queues (Attempt): if his behaviour tree sleeps through it, the player
    // presses Talk on him, and the sequence is the same.
    s += "\tif q.wake ~= nil then\n";
    // Cut any lingering door bark and wake the sleeping holder immediately so the quest
    // graph's bedside ForcedDialog (caught.OnAcquire -> bedsideTalk.EnqueueDialogue) opens
    // focused-camera dialog right away without an 8-second SelfTalk wait. Keep a 2.5s
    // fallback Attempt in case the engine's dialogue queue was busy.
    s += "\t\tpcall(" + g + ".SelfHush, \"the catching\")\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal e = System.GetEntityByName(q.target)\n";
    s += "\t\t\tif e ~= nil and " + g + ".NpcStop ~= nil then " + g + ".NpcStop(e) end\n";
    s += "\t\tend)\n";
    s += "\t\tpcall(function() Script.SetTimer(2500, function()\n";
    s += "\t\t\tif " + g + ".active or " + g + ".InDialog() then return end\n";
    s += "\t\t\tlocal e = nil\n";
    s += "\t\t\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\t\t\tif e == nil or e.actor == nil then return end\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" fallback asks for the holder's Talk at the bedside\")\n";
    s += "\t\t\t" + g + ".Attempt(e, " + g + ".Player())\n";
    s += "\t\tend) end)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The street (notes.md 23 Oct 2026, n8; npcdb.hpp has_follow; emit.hpp kFollow*). The
    // watch looks for Henry through the holder's eyes every tick (WatchExpose): the errand
    // on and nobody caught, the walk's hours, the holder not indoors nor at the witness's
    // side, and Henry in his sight -- within followSeeMetres, inside the cone about the way
    // he faces or within followHearMetres from any side, and nothing between their eyes
    // (System.RayTraceCheck, true when the ray from one to the other meets nothing but the
    // two of them; where the engine has no such call the sight is clear). Then the night
    // is his: the store's `followed` (the global his Talk reads, QuestFlags), the token for
    // the graph (his bed swapped, the journal's line, and the forced dialogue in which he
    // turns on Henry with the line: emit_followed_dialogue, the two stood for it first by
    // FollowFace); if the engine does not take the dialogue up, the mod says the row itself
    // (FollowSaid). FollowMorning clears
    // the night once the hour is past the window's end (the graph's own rest Timer clears
    // its side). The game's own perception was the first design (the graph's
    // PerceptionTrigger reporting through the console command, GraphSaid): the trigger
    // fires but ExecuteConsoleString is inert in the release build, so no sighting ever
    // arrived (24 Oct 2026); the command stays registered and GraphSaid logs what it is
    // told, for the probes.
    s += g + ".followSeeMetres = " + health_text(kFollowSeeMetres) + "\n";
    s += g + ".followHearMetres = " + health_text(kFollowHearMetres) + "\n";
    s += g + ".followHoursBefore = " + health_text(kFollowHoursBefore) + "\n";
    s += g + ".followMarkLeadHours = " + health_text(kFollowMarkLeadHours) + "\n";
    s += g + ".followCosine = " + health_text(std::cos(kFollowConeDegrees / 2.0 * 3.14159265358979 / 180.0)) + "\n";
    s += g + ".followEyeMetres = " + health_text(kFollowEyeMetres) + "\n";
    s += g + ".followWarnMetres = " + health_text(kFollowWarnMetres) + "\n";
    s += g + ".followOverMillis = " + std::to_string(kFollowOverMs) + "\n";
    s += g + ".followClearSeconds = " + std::to_string(kFollowClearHours * 3600) + "\n";
    s += g + ".followWarned = {}\n";
    s += g + ".followNight = {}\n";
    // The walk (emit.hpp kFollowStepMetres, kFollowJumpMetres, kFollowGraceSeconds,
    // kClockJumpSeconds; bugs.txt 28 Oct 2026): where the holder stood last tick and the
    // world clock's reading then, per quest, and the real moment of the last carry or clock
    // jump, for the grace.
    s += g + ".followStepMetres = " + health_text(kFollowStepMetres) + "\n";
    s += g + ".followJumpMetres = " + health_text(kFollowJumpMetres) + "\n";
    s += g + ".followGraceSeconds = " + std::to_string(kFollowGraceSeconds) + "\n";
    s += g + ".clockJumpSeconds = " + std::to_string(kClockJumpSeconds) + "\n";
    s += g + ".followStillSeconds = " + std::to_string(kFollowStillSeconds) + "\n";
    s += g + ".followTalkWaitMs = " + std::to_string(kFollowTalkWaitMs) + "\n";
    s += g + ".followFaceMetres = " + health_text(kFollowFaceMetres) + "\n";
    s += g + ".followFaceMs = " + std::to_string(kFollowFaceMs) + "\n";
    s += g + ".followFaceTickMs = " + std::to_string(kFollowFaceTickMs) + "\n";
    s += g + ".followLast = {}\n";
    s += g + ".followHeld = {}\n";
    s += g + ".followClock = nil\n";
    s += g + ".followGraceAt = nil\n";
    s += "function " + g + ".GraphSaid(kind, id, word)\n";
    s += "\tkind, id, word = tostring(kind), tostring(id), tostring(word)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE graph said \" .. kind .. \" of unknown quest \" .. id)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE graph said \" .. kind .. \" \" .. id .. \" \" .. word)\n";
    s += "end\n";
    // Whether the holder at tp, facing the way his entity does, has Henry at pp in sight:
    // the cone or the close range, then the ray between their eyes. Returns the verdict and
    // a word for the log.
    s += "function " + g + ".Sees(e, tp, pp)\n";
    s += "\tlocal dx, dy, dz = pp.x - tp.x, pp.y - tp.y, pp.z - tp.z\n";
    s += "\tlocal d = math.sqrt(dx ^ 2 + dy ^ 2 + dz ^ 2)\n";
    s += "\tif d > " + g + ".followSeeMetres then return false, \"far\" end\n";
    s += "\tlocal how = \"close\"\n";
    s += "\tif d > " + g + ".followHearMetres then\n";
    s += "\t\tlocal fwd = nil\n";
    s += "\t\tpcall(function() fwd = e:GetDirectionVector() end)\n";
    s += "\t\tif fwd ~= nil and d > 0 then\n";
    s += "\t\t\tlocal flat = math.sqrt(fwd.x ^ 2 + fwd.y ^ 2)\n";
    s += "\t\t\tif flat > 0 and (fwd.x * dx + fwd.y * dy) / (flat * math.sqrt(dx ^ 2 + dy ^ 2)) < " + g +
         ".followCosine then return false, \"behind\" end\n";
    s += "\t\t\thow = \"ahead\"\n";
    s += "\t\telse\n";
    s += "\t\t\thow = \"near\"\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal clear = true\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal up = " + g + ".followEyeMetres\n";
    s += "\t\tclear = System.RayTraceCheck({ x = tp.x, y = tp.y, z = tp.z + up }, { x = pp.x, y = pp.y, z = pp.z + up },\n";
    s += "\t\t\te.id, " + g + ".Player().id) ~= false\n";
    s += "\tend)\n";
    s += "\tif not clear then return false, \"hidden\" end\n";
    s += "\treturn true, how\n";
    s += "end\n";
    // Whether Henry at pp has the holder at tp before his eyes: the holder's head in the
    // camera's frame (System.IsPointVisible, the frustum) and nothing between their eyes
    // (the ray, as Sees asks it the other way). Where the engine has neither call the view
    // is clear. Returns the verdict and a word for the log.
    s += "function " + g + ".InView(e, tp, pp)\n";
    s += "\tlocal up = " + g + ".followEyeMetres\n";
    s += "\tlocal head = { x = tp.x, y = tp.y, z = tp.z + up }\n";
    s += "\tlocal framed = true\n";
    s += "\tpcall(function() if System.IsPointVisible(head) == false then framed = false end end)\n";
    s += "\tif not framed then return false, \"out of frame\" end\n";
    s += "\tlocal clear = true\n";
    s += "\tpcall(function()\n";
    s += "\t\tclear = System.RayTraceCheck({ x = pp.x, y = pp.y, z = pp.z + up }, head, " + g + ".Player().id, e.id) ~= false\n";
    s += "\tend)\n";
    s += "\tif not clear then return false, \"hidden\" end\n";
    s += "\treturn true, \"in view\"\n";
    s += "end\n";
    // The walk (bugs.txt 28 Oct 2026; emit.hpp kFollowStepMetres and after). Where the
    // holder stood last tick, per quest, and when he last moved a step: a sighting wants a
    // man walking (moved within followStillSeconds), not one the engine has just set down
    // -- a step of followJumpMetres or more between ticks is a re-placing, and he must walk
    // again from there. The world clock between ticks too: a jump of clockJumpSeconds or
    // more (the game's wait or sleep, the giver's carrying) opens the grace, as the carry
    // itself does (FastTravelGo), and for followGraceSeconds of real time no sighting is
    // judged. Returns nil for a walk that counts, else the word for why not.
    s += "function " + g + ".FollowStill(id, tp)\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tlocal clock = " + g + ".WorldTime()\n";
    s += "\tif clock ~= nil and " + g + ".followClock ~= nil and math.abs(clock - " + g + ".followClock) >= " + g +
         ".clockJumpSeconds then\n";
    s += "\t\t" + g + ".followGraceAt = now\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE quest follow grace, the clock jumped %.0f minutes\", (clock - " + g +
         ".followClock) / 60))\n";
    s += "\tend\n";
    s += "\tif clock ~= nil then " + g + ".followClock = clock end\n";
    s += "\tlocal last = " + g + ".followLast[id]\n";
    s += "\tlocal here = { x = tp.x, y = tp.y, movedAt = last ~= nil and last.movedAt or nil }\n";
    s += "\tlocal why = nil\n";
    s += "\tif last == nil then\n";
    s += "\t\twhy = \"first seen\"\n";
    s += "\telse\n";
    s += "\t\tlocal step = math.sqrt((tp.x - last.x) ^ 2 + (tp.y - last.y) ^ 2)\n";
    s += "\t\tif step >= " + g + ".followJumpMetres then\n";
    s += "\t\t\there.movedAt = nil\n";
    s += "\t\t\twhy = string.format(\"set down %.0fm off\", step)\n";
    s += "\t\telseif step >= " + g + ".followStepMetres then\n";
    s += "\t\t\there.movedAt = now\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".followLast[id] = here\n";
    s += "\tif why == nil and (here.movedAt == nil or now - here.movedAt > " + g + ".followStillSeconds) then why = \"standing\" end\n";
    s += "\tif " + g + ".followGraceAt ~= nil and now - " + g + ".followGraceAt < " + g + ".followGraceSeconds then\n";
    s += "\t\twhy = \"in the grace\"\n";
    s += "\tend\n";
    s += "\treturn why\n";
    s += "end\n";
    // The two stood for his dialogue (emit.hpp kFollowFace*; README, "His dialogue forced
    // when he turns on Henry"). The engine takes a forced dialogue up only with the two at
    // talking distance and turned to each other as it is enqueued, and does not wait for
    // them: with Henry a few metres behind a man walking away, or ten before him, nothing
    // came up at all. So before the token the man is set down followFaceMetres from Henry
    // on the line between them (a line the sighting's ray has just found clear), turned to
    // him, and Henry's view to the man (FaceFrom); `first` is that setting down, and without
    // it only the turning, which WatchFollow keeps up until the dialogue is on the screen,
    // since his feet turn him back to his road. He goes on with his walk from there once
    // the dialogue closes, as he does from the carry's setting down.
    s += "function " + g + ".FollowFace(id, q, e, first)\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tif me == nil or e == nil or me.GetWorldPos == nil or e.GetWorldPos == nil then return end\n";
    s += "\tlocal tp, pp = e:GetWorldPos(), me:GetWorldPos()\n";
    s += "\tlocal dx, dy = tp.x - pp.x, tp.y - pp.y\n";
    s += "\tlocal d = math.sqrt(dx * dx + dy * dy)\n";
    s += "\tif d < 0.1 then return end\n";
    s += "\tif first and d > " + g + ".followFaceMetres then\n";
    s += "\t\tlocal to = { x = pp.x + dx / d * " + g + ".followFaceMetres, y = pp.y + dy / d * " + g +
         ".followFaceMetres, z = pp.z + 0.1 }\n";
    s += "\t\tlocal ok = pcall(function() e:SetWorldPos(to) end)\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE quest %s holder set before Henry at %.1fm, from %.1fm%s\", id, " + g +
         ".followFaceMetres, d,\n";
    s += "\t\t\tok and \"\" or \", SetWorldPos raised\"))\n";
    s += "\t\ttp = to\n";
    s += "\tend\n";
    // About z as FaceFrom has it: zero is north (+y), positive to the west; his way is to Henry.
    s += "\tpcall(function() e:SetAngles({ x = 0, y = 0, z = math.atan2(dx, -dy) }) end)\n";
    s += "\t" + g + ".FaceFrom(me, pp, tp)\n";
    s += "end\n";
    s += "function " + g + ".WatchFollow(id, q, pp, tp, wp)\n";
    s += "\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\tif not f.accepted or f.done or f.handed or f.seen or f.followed then return end\n";
    // His steps and the clock are kept every tick, indoors or out, so the first tick of his
    // walk out of a door is measured from where he was and not from nothing.
    s += "\tlocal still = " + g + ".FollowStill(id, tp)\n";
    s += "\tif not " + g + ".HourIn(q.followHours) then return end\n";
    s += "\tif " + g + ".entered[id] then return end\n";
    s += "\tif " + g + ".Indoors(tp) == true then return end\n";
    s += "\tif " + g + ".HomeGap(q, tp, wp) <= " + g + ".enterWithMetres then return end\n";
    s += "\tlocal e = nil\n";
    s += "\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\tif e == nil then return end\n";
    s += "\tlocal d = math.sqrt((pp.x - tp.x) ^ 2 + (pp.y - tp.y) ^ 2)\n";
    // Henry's warning to himself (follow_warn, notes.md 25 Oct 2026): the holder on his walk
    // within followWarnMetres and before Henry's eyes (InView: in the frame, nothing between
    // them), before any sighting; once a night (FollowMorning clears it), and not over a
    // conversation. "There he goes" with the man round a corner or behind Henry was the
    // first build (notes.md 25 Oct 2026, 15:33), so the words wait on the view; a holder
    // who sees Henry first forfeits the warning, the night being his.
    s += "\tlocal seen, how = " + g + ".Sees(e, tp, pp)\n";
    s += "\tif q.followWarn ~= nil and not " + g + ".followWarned[id] and d <= " + g + ".followWarnMetres and still == nil then\n";
    s += "\t\tif seen then\n";
    s += "\t\t\t" + g + ".followWarned[id] = true\n";
    s += "\t\t\t" + g + ".followNight[id] = " + g + ".WorldTime()\n";
    s += "\t\telse\n";
    s += "\t\t\tlocal shown, why = " + g + ".InView(e, tp, pp)\n";
    s += "\t\t\tif shown then\n";
    s += "\t\t\t\t" + g + ".followWarned[id] = true\n";
    s += "\t\t\t\t" + g + ".followNight[id] = " + g + ".WorldTime()\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" follow warn, \" .. q.target .. \" at \" .. string.format(\"%.1f\", d) .. \"m, \" .. why)\n";
    s += "\t\t\t\tif not " + g + ".active and not " + g + ".InDialog() then\n";
    s += "\t\t\t\t\t" + g + ".SelfTalk(id, q, \"followWarn\")\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif not seen then return end\n";
    // Henry in his sight, but the man not on his walk (FollowStill): no night lost. Said
    // once per reason, so the log tells why and does not fill with it.
    s += "\tif still ~= nil then\n";
    s += "\t\tif " + g + ".followHeld[id] ~= still then\n";
    s += "\t\t\t" + g + ".followHeld[id] = still\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" follow held, \" .. q.target .. \" at \" .. string.format(\"%.1f\", d)\n";
    s += "\t\t\t\t.. \"m, \" .. how .. \", \" .. still)\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".followHeld[id] = nil\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" followed \" .. q.target .. \" at \" .. string.format(\"%.1f\", d)\n";
    s += "\t\t.. \"m, \" .. how)\n";
    s += "\t" + g + ".followNight[id] = " + g + ".WorldTime()\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"followed\")\n";
    // The two stood for it first (FollowFace), then the token, which is the asking: the
    // graph's forced dialogue comes up off it (emit.hpp emit_followed_dialogue,
    // kFollowTalkMs, kFollowTalkWaitMs). Not over a conversation of ours or the game's.
    // A line Henry is saying to himself -- his warning, a breath ago -- is cut short for
    // it (SelfHush), so that the looks below read the dialogue's coming up and not his bark.
    s += "\tpcall(" + g + ".SelfHush, \"he has turned on Henry\")\n";
    s += "\tlocal free = not " + g + ".active and not " + g + ".InDialog()\n";
    s += "\tif free then pcall(" + g + ".FollowFace, id, q, e, true) end\n";
    s += "\t" + g + ".Token(q, q.followToken)\n";
    s += "\tif not free then return end\n";
    // The turning kept up until the dialogue is on the screen, or followFaceMs at most.
    s += "\tlocal began = " + g + ".Now()\n";
    s += "\tlocal function hold()\n";
    s += "\t\tif " + g + ".active or " + g + ".InDialog() or (" + g + ".Now() - began) * 1000 >= " + g + ".followFaceMs then return end\n";
    s += "\t\tpcall(" + g + ".FollowFace, id, q, e, false)\n";
    s += "\t\tpcall(function() Script.SetTimer(" + g + ".followFaceTickMs, hold) end)\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(" + g + ".followFaceTickMs, hold) end)\n";
    // The Lua then only looks, twice: a dialogue on the screen is his, and the log says
    // so; none by the second look, and the mod says the row itself (FollowSaid).
    s += "\tpcall(function() Script.SetTimer(" + std::to_string(kFollowTalkMs) + ", function()\n";
    s += "\t\tif " + g + ".active then return end\n";
    s += "\t\tif " + g + ".InDialog() then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" holder's dialogue is up in the street\")\n";
    s += "\t\t\tpcall(" + g + ".Frame, \"street \" .. id, { q.target })\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Script.SetTimer(" + g + ".followTalkWaitMs, function()\n";
    s += "\t\t\tif " + g + ".active then return end\n";
    s += "\t\t\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\t\t\tif not f.followed or f.followedSaid then return end\n";
    s += "\t\t\tif " + g + ".InDialog() then\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" holder's dialogue is up in the street\")\n";
    s += "\t\t\t\tpcall(" + g + ".Frame, \"street \" .. id, { q.target })\n";
    s += "\t\t\t\treturn\n";
    s += "\t\t\tend\n";
    s += "\t\t\t" + g + ".FollowSaid(id, q)\n";
    s += "\t\tend) end)\n";
    s += "\tend) end)\n";
    s += "end\n";
    // The row said without his Talk (bugs.txt 28 Oct 2026: the sighting judged, the request
    // made and answered true, and no dialogue, no line, nothing on the screen; the night
    // lost in silence). His line in his voice and in the bubble over his head as a hail is
    // (Bubble, the graph's streetBark); Henry's answer once it has been read, a bark of his
    // own (SelfTalk); then the night given up
    // (FollowOver), as his Talk's exit would have. The store notes the row said
    // (followed_said), which takes the global down (QuestFlags) so a later press of Talk on
    // him opens his day's menu and not the row again; the night itself stands until morning.
    s += "function " + g + ".FollowSaid(id, q)\n";
    s += "\tif q.followedLine == nil or q.followedLine == \"\" then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" holder's Talk never opened, the row said in the street\")\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"followed_said\")\n";
    s += "\t" + g + ".VoiceScripted(\"" + lua_escape(modid) + "_q_\" .. id .. \"_street\", q.holderVoice or \"male\", q.followedLine, q.target)\n";
    s += "\t" + g + ".Bubble(q.streetToken, q.target, \"his row said in the street\")\n";
    s += "\tlocal wait = " + g + ".Reading(q.followedLine) * 1000\n";
    s += "\tpcall(function() Script.SetTimer(wait, function()\n";
    s += "\t\tif " + g + ".active or " + g + ".InDialog() then return end\n";
    s += "\t\t" + g + ".SelfTalk(id, q, \"followedReply\")\n";
    s += "\t\t" + g + ".FollowOver(id)\n";
    s += "\tend) end)\n";
    s += "end\n";
    // The night's marker on him (bugs.txt 28 Oct 2026; emit.hpp mark_shown_class): wanted
    // in markHours -- from his homecoming (routine_home_at) to the night window's end --
    // and not for a night already `followed`; the store's `marked` says what the map has,
    // and when the two differ the token for the graph's markShown or markHidden trigger is
    // made and the store told. Nothing while the night is still to be accepted or is over
    // (caught, handed, done): the objective's own states carry the marker then. A night
    // carried across a save keeps `marked` in the store, so a load in his hours puts no
    // second token where the map already has him.
    s += "function " + g + ".WatchMarker(id, q)\n";
    s += "\tif q.markHours == nil or q.markShown == nil or q.markHidden == nil then return end\n";
    s += "\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\tif not f.accepted or f.done or f.handed or f.seen then return end\n";
    s += "\tlocal want = " + g + ".HourIn(q.markHours) and not f.followed\n";
    s += "\tif (f.marked == true) == want then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" marker \" .. (want and \"on\" or \"off\") .. \" \" .. q.target)\n";
    s += "\tpcall(" + g + ".StateQuest, id, want and \"marked\" or \"unmarked\")\n";
    s += "\t" + g + ".Token(q, want and q.markShown or q.markHidden)\n";
    s += "end\n";
    // The look hint on him while Henry follows (chat 15 Nov 2026; emit.hpp look_on_class).
    // Following is the street's own business as WatchFollow has it: the errand on and the
    // night neither caught, handed nor lost to him, the walk's hours, the holder out of
    // doors and not yet at the witness's (the door's aside made, or him within
    // enterWithMetres of her). Within that the hint goes up when he is first before
    // Henry's eyes inside followLookMetres (InView: his head in the frame, nothing between
    // them) and then stays, in view or round a corner, until Henry is followLookLostMetres
    // behind or the following is over. The store's `looking` says what the graph's
    // followLook has, and one token goes when the two differ, as the marker's do.
    s += g + ".followLookMetres = " + health_text(kFollowLookMetres) + "\n";
    s += g + ".followLookLostMetres = " + health_text(kFollowLookLostMetres) + "\n";
    s += "function " + g + ".WatchLook(id, q, pp, tp, wp)\n";
    s += "\tif q.lookOn == nil or q.lookOff == nil or q.followHours == nil then return end\n";
    s += "\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\tlocal has = (f.looking == true)\n";
    s += "\tlocal want, d, why = false, nil, \"\"\n";
    s += "\tif tp ~= nil and wp ~= nil and f.accepted and not (f.done or f.handed or f.seen or f.followed)\n";
    s += "\t\t\tand " + g + ".HourIn(q.followHours) and not " + g + ".entered[id]\n";
    s += "\t\t\tand " + g + ".Indoors(tp) ~= true and " + g + ".HomeGap(q, tp, wp) > " + g + ".enterWithMetres then\n";
    s += "\t\td = math.sqrt((pp.x - tp.x) ^ 2 + (pp.y - tp.y) ^ 2)\n";
    s += "\t\tif has then\n";
    s += "\t\t\twant = d <= " + g + ".followLookLostMetres\n";
    s += "\t\telseif d <= " + g + ".followLookMetres then\n";
    s += "\t\t\tlocal e = nil\n";
    s += "\t\t\tpcall(function() e = System.GetEntityByName(q.target) end)\n";
    s += "\t\t\tif e ~= nil then want, why = " + g + ".InView(e, tp, pp) end\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif want == has then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" look \" .. (want and \"on\" or \"off\") .. \" \" .. q.target\n";
    s += "\t\t.. (d ~= nil and string.format(\" at %.1fm\", d) or \"\") .. (want and (\", \" .. tostring(why)) or \"\"))\n";
    s += "\tpcall(" + g + ".StateQuest, id, want and \"looking\" or \"unlooking\")\n";
    s += "\t" + g + ".Token(q, want and q.lookOn or q.lookOff)\n";
    s += "end\n";
    // The giver's marker gate (bugs.txt 7 Nov 2026, "Shield off when in trespassing space";
    // emit.hpp giver_closed_class). While the errand is still to be taken, the labels under
    // the giver are read each tick: he is `closed` where Henry reaching him would be
    // trespass by the game's own rule (Trespass, below), `open` elsewhere. A reading that
    // differs from the store's `giverHidden` must hold for two ticks before it counts, so a
    // doorway does not flicker the marker; then one token of the closed or open class goes
    // to the graph's trigger and the store is told. A giver the level cannot place (not
    // loaded, dead, no labels) changes nothing. The where-by-hour pass of 7 Nov 2026 read
    // every soul's labels from one spot, so the far ones answer too.
    s += g + ".giverPending = {}\n";
    // An off quest (QuestOn) is closed wherever its giver stands: no marker for an errand
    // that is not on offer. A game with most of the database's quests off turns most of the
    // markers off at its first ticks, so the tokens are paced (giverSwitchesPerTick a tick,
    // the rest waiting their turn) rather than all put in Henry's pocket in one breath.
    s += g + ".giverSwitchesPerTick = " + std::to_string(kGiverSwitchesPerTick) + "\n";
    s += g + ".giverSwitches = 0\n";
    s += "function " + g + ".WatchGiver(id, q)\n";
    s += "\tif q.giverClosed == nil or q.giverOpen == nil then return end\n";
    s += "\tlocal f = ((" + g + ".state or {}).quests or {})[id]\n";
    s += "\tif type(f) == \"table\" and (f.accepted or f.done) then return end\n";
    s += "\tlocal gp = nil\n";
    s += "\tlocal closed = nil\n";
    // A scene's link (q.after): closed while the favour before is not done the way the link
    // follows, and told open once, by its own token, when it is (bugs.txt 19 Nov 2026; the
    // graph's linkOpened, Or'd with the Level's before_open). The store remembers the
    // telling (linkOpened), so a load makes no second token.
    s += "\tlocal linked = q.after ~= nil and q.after ~= \"\"\n";
    s += "\tlocal linkOpen = linked and " + g + ".QuestLinkState(id) == \"open\"\n";
    s += "\tif linkOpen and q.linkOpen ~= nil and not (type(f) == \"table\" and f.linkOpened == true) then\n";
    s += "\t\tlocal byFlag = q.openOn ~= nil and not (" + g + ".state.quests[q.after] or {}).done\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" link open: \" .. (byFlag and (q.openOn .. \" \" .. q.openOnFlag) or (q.after .. \" is done its way\")))\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"linkopen\")\n";
    s += "\t\t" + g + ".Token(q, q.linkOpen)\n";
    s += "\tend\n";
    s += "\tif not " + g + ".QuestOn(id) then\n";
    s += "\t\tclosed = true\n";
    // A locked link's marker is off by the graph's own gate; nothing to hide until it opens.
    s += "\telseif linked and not linkOpen then\n";
    s += "\t\t" + g + ".giverPending[id] = nil\n";
    s += "\t\treturn\n";
    s += "\telse\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal e = System.GetEntityByName(q.giver)\n";
    s += "\t\t\tif e == nil or (e.actor ~= nil and e.actor:IsDead()) then return end\n";
    s += "\t\t\tgp = e:GetWorldPos()\n";
    s += "\t\tend)\n";
    s += "\t\tif gp == nil then return end\n";
    s += "\t\tlocal tr = " + g + ".Trespass(gp)\n";
    s += "\t\tif tr == nil then return end\n";
    s += "\t\tlocal outNow = " + g + ".GiverOutOfSpot(q, gp)\n";
    s += "\t\tclosed = tr or outNow\n";
    s += "\t\tif q._lastOutSpot ~= outNow then q._lastOutSpot = outNow; pcall(" + g + ".QuestFlags) end\n";
    s += "\tend\n";
    s += "\tlocal has = (type(f) == \"table\" and f.giverHidden == true)\n";
    s += "\tif closed == has then " + g + ".giverPending[id] = nil; return end\n";
    s += "\tif " + g + ".giverPending[id] ~= closed then " + g + ".giverPending[id] = closed; return end\n";
    s += "\tif " + g + ".giverSwitches >= " + g + ".giverSwitchesPerTick then return end\n";
    s += "\t" + g + ".giverSwitches = " + g + ".giverSwitches + 1\n";
    s += "\t" + g + ".giverPending[id] = nil\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" giver \" .. (closed and \"closed\" or \"open\") .. \" \" .. q.giver\n";
    s += "\t\t.. (gp ~= nil and string.format(\" at %.1f,%.1f,%.1f\", gp.x, gp.y, gp.z) or \" (off)\"))\n";
    s += "\tpcall(" + g + ".StateQuest, id, closed and \"closed\" or \"open\")\n";
    s += "\t" + g + ".Token(q, closed and q.giverClosed or q.giverOpen)\n";
    s += "end\n";
    // Whether Henry standing at p would be trespassing, as AI/crime/determineTrespassReaction.xml
    // decides it: inside a `private` area; with no `publicServiceTrespassOverride` or
    // `antitrespass` area over the point (a taproom, a shop floor, a room he has paid for);
    // and, where the only severity label is `semipublic` (a farmstead's yard), by night
    // only. Where a yard's `semipublic` lies over a house's `personal` the house wins
    // (trespass_nested_probe, 7 Nov 2026), which the rule reads as it stands. nil when the
    // level cannot say.
    s += "function " + g + ".Trespass(p)\n";
    s += "\tlocal function label(l)\n";
    s += "\t\tlocal ok, r = pcall(function() return XGenAIModule.IsPointInAreaWithLabel(p, l) end)\n";
    s += "\t\tif not ok then return nil end\n";
    s += "\t\treturn r == true\n";
    s += "\tend\n";
    s += "\tlocal private = label(\"private\")\n";
    s += "\tif private == nil then return nil end\n";
    s += "\tif not private then return false end\n";
    s += "\tif label(\"publicServiceTrespassOverride\") or label(\"antitrespass\") then return false end\n";
    s += "\tif label(\"semipublic\") and not (label(\"semipersonal\") or label(\"personal\") or label(\"prohibited\")) then\n";
    s += "\t\tlocal night = false\n";
    s += "\t\tpcall(function() night = Calendar.IsNightTimeOfDay() == true end)\n";
    s += "\t\treturn night\n";
    s += "\tend\n";
    s += "\treturn true\n";
    s += "end\n";
    // The morning: the hour past the window's end, and the world clock kFollowClearHours
    // on from the night's last word (the warning or the sighting; the store's followedAt
    // for a night carried across a save). The hour alone was the first rule, and the clock
    // read 20.50 a second after the carry's winding and 20.36 two minutes later with the
    // night cleared and the warning said again in between (26 Oct 2026, the user's log): a
    // reading from the minutes after Calendar.SetWorldTime is not to be trusted on its own,
    // and the clock is asked as well. The window's end is at least six and a half hours
    // from the latest sighting, so a true morning is never kept waiting.
    s += "function " + g + ".FollowMorning(id, q)\n";
    s += "\tif " + g + ".HourIn({ q.followHours[1], q.hours[2] }) then return end\n";
    s += "\tlocal now = " + g + ".WorldTime()\n";
    s += "\tlocal function fresh(at)\n";
    s += "\t\treturn at ~= nil and now ~= nil and now - at < " + g + ".followClearSeconds\n";
    s += "\tend\n";
    s += "\tif fresh(" + g + ".followNight[id]) then return end\n";
    s += "\t" + g + ".followWarned[id] = nil\n";
    s += "\t" + g + ".followNight[id] = nil\n";
    s += "\tlocal f = (" + g + ".state.quests or {})[id]\n";
    s += "\tif f == nil or not f.followed then return end\n";
    s += "\tif fresh(f.followedAt) then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" followed night over\")\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"unfollowed\")\n";
    s += "end\n";
    // The night lost (follow_over): the holder's Talk has closed on the `followed` row
    // (its exit script, QuestStage "open followed") and Henry, alone in the street again,
    // says so to himself a moment on.
    // The dialogue may still be fading when the timer first fires; it waits again, a few
    // times, and gives the line up if the player is still in some conversation.
    s += "function " + g + ".FollowOver(id, tries)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil or q.followOver == nil then return end\n";
    s += "\ttries = tries or 4\n";
    s += "\tpcall(function() Script.SetTimer(" + g + ".followOverMillis, function()\n";
    s += "\t\tif " + g + ".active then return end\n";
    s += "\t\tif " + g + ".InDialog() then\n";
    s += "\t\t\tif tries > 1 then " + g + ".FollowOver(id, tries - 1) end\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" follow over\")\n";
    s += "\t\t" + g + ".SelfTalk(id, q, \"followOver\")\n";
    s += "\tend) end)\n";
    s += "end\n";
    s += "\n";
    // A beat: the man down (actor:IsUnconscious, what the graph's SoulUnconsciousTrigger
    // fires on) or dead (which the graph's death state has too), whoever did it -- the
    // errand does not ask who. Dead first: a dead man may read as unconscious as well.
    s += "function " + g + ".WatchBeat(id, q)\n";
    s += "\tlocal down, dead = false, false\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal e = System.GetEntityByName(q.target)\n";
    s += "\t\tif e.actor == nil then return end\n";
    s += "\t\tdead = e.actor:IsDead()\n";
    s += "\t\tif not dead then down = e.actor:IsUnconscious() end\n";
    s += "\tend)\n";
    s += "\tif dead then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" target \" .. q.target .. \" dead\")\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"target_dead\")\n";
    s += "\telseif down then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" beaten \" .. q.target)\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"beaten\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // A pray: the game's own praying context on the player soul (HasScriptContext of
    // kPrayContext, up while Henry kneels at a shrine, down when the prayer ends), seen up
    // with Henry within prayMetres of the spot -- the kneel, kept per quest -- and then
    // seen down after kPrayKneelSeconds at least: the prayer said, at this shrine and not
    // another. Standing at the cross is not praying; kneeling at a different cross is not
    // this errand's; kneeling and rising at once (the game's Stop) is not a prayer. Then
    // the store, and the token in his pocket for the graph to see.
    s += g + ".prayMetres = " + std::to_string(kPrayMetres) + "\n";
    s += g + ".prayKneelSeconds = " + std::to_string(kPrayKneelSeconds) + "\n";
    s += g + ".prayContext = \"" + std::string(kPrayContext) + "\"\n";
    s += g + ".prayKneel = {}\n";
    s += "function " + g + ".WatchPray(id, q, pp)\n";
    s += "\tlocal d = math.sqrt((pp.x - q.spot[1]) ^ 2 + (pp.y - q.spot[2]) ^ 2)\n";
    s += "\tlocal praying = false\n";
    s += "\tpcall(function() praying = " + g + ".Player().soul:HasScriptContext(" + g + ".prayContext) == true end)\n";
    s += "\tif praying then\n";
    s += "\t\tif d <= " + g + ".prayMetres and " + g + ".prayKneel[id] == nil then\n";
    s += "\t\t\t" + g + ".prayKneel[id] = " + g + ".Now()\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" kneeling at \" .. string.format(\"%.1f\", d) .. \"m\")\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif " + g + ".prayKneel[id] == nil then return end\n";
    s += "\tlocal held = " + g + ".Now() - " + g + ".prayKneel[id]\n";
    s += "\t" + g + ".prayKneel[id] = nil\n";
    s += "\tif held < " + g + ".prayKneelSeconds then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" rose after \" .. string.format(\"%.0f\", held) .. \"s, not a prayer\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" prayed at \" .. string.format(\"%.1f\", d) .. \"m after \" .. string.format(\"%.0f\", held) .. \"s\")\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"prayed\")\n";
    s += "\t" + g + ".Token(q)\n";
    s += "end\n";
    s += "\n";
    // The token: one of the quest's own item class (its token, or the class given: a
    // chest's taken token) made in the player's pocket (inventory:CreateItem, as the letter
    // and the reward are made) and deleted a moment later, after the graph's
    // ItemDescriptorTrigger has seen it arrive.
    s += "function " + g + ".Token(q, class)\n";
    s += "\tclass = class or q.token\n";
    s += "\tif class == nil then return end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal ok, err = pcall(function() p.inventory:CreateItem(class, 100, 1) end)\n";
    s += "\tif not ok then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest token could not be made: \" .. tostring(err))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE quest token made, have=\" .. " + g + ".Count(p, class))\n";
    s += "\t" + g + ".tokenClass = class\n";
    // Each token's own hide, by class: two in the same breath (the street's followed and the
    // night's marker, 28 Oct 2026) would otherwise leave the first in his pocket for good.
    s += "\tScript.SetTimer(1500, function() " + g + ".TokenGone(class) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".TokenGone(class)\n";
    s += "\tclass = class or " + g + ".tokenClass\n";
    s += "\tif class == nil then return end\n";
    s += "\tif " + g + ".tokenClass == class then " + g + ".tokenClass = nil end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal have = " + g + ".Count(p, class)\n";
    s += "\tif have > 0 then pcall(function() p.inventory:DeleteItemOfClass(class, have) end) end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest token gone, have=\" .. " + g + ".Count(p, class))\n";
    s += "end\n";
    s += "\n";

    // Freeform @locate <soul> [<len>:<spots>]: opens the target soul's SoulAsset objective
    // ("Find <full_name>") inside its sharded q_locate_<level>_<shard> micro-quest via a
    // 2D (shardClass, slotClass) pocket-token mux, with zero ground items ever placed.
    // Resets cleanly via locateClearClass (SetNone) when Henry reaches/talks to the NPC,
    // asks for new directions (so at most one directions quest & marker exists at a time),
    // or after locateExpireHours in-game hours.
    s += g + ".locateClearClass = \"" + std::string(kLocateClearClass) + "\"\n";
    s += g + ".locatePinClass = \"" + std::string(kLocatePinClass) + "\"\n";
    s += g + ".locateShownClass = \"" + std::string(kLocateShownClass) + "\"\n";
    s += g + ".locatePinNeedle = \"" + lua_escape(modid + "_" + std::string(kLocatePinName)) + "\"\n";
    s += g + ".locateReachMetres = " + health_text(kLocateReachMetres) + "\n";
    s += g + ".locateExpireHours = " + health_text(kLocateExpireHours) + "\n";
    s += g + ".locateSeq = 0\n";
    s += "function " + g + ".LocateSlotClass(slot)\n";
    s += "\treturn string.format(\"6d6f6f6e-7368-6c74-8000-%012x\", slot)\n";
    s += "end\n";
    s += "function " + g + ".LocateShardClass(lvl, shard)\n";
    s += "\treturn string.format(\"6d6f6f6e-7368-6c6f-80%02x-%012x\", lvl, shard)\n";
    s += "end\n";
    {
        std::string tsv;
        for (const char* lvl_name : kLevels) {
            const int lvl_code = locate_level_code(lvl_name);
            const std::vector<const LocateSoul*> in_lvl = locate_souls_in_level(locate_souls, lvl_name);
            for (std::size_t idx = 0; idx < in_lvl.size(); ++idx) {
                const LocateSoul& ls = *in_lvl[idx];
                const std::size_t sh = idx / kLocateShardSize;
                const std::size_t sl = idx % kLocateShardSize;
                std::string clean_name = ls.full_name;
                for (char& ch : clean_name) {
                    if (ch == '\t' || ch == '\r' || ch == '\n') ch = ' ';
                }
                tsv += ls.soul_name + "\t" + std::to_string(lvl_code) + "\t" + std::to_string(sh) + "\t" +
                       std::to_string(sl) + "\t" + clean_name + "\n";
            }
        }
        s += g + ".locateSouls = {}\n";
        s += "for line in string.gmatch(\"" + lua_escape(tsv) + "\", \"[^\\n]+\") do\n";
        s += "\tlocal sn, lv, sh, sl, nm = string.match(line, \"^([^\\t]+)\\t(%d+)\\t(%d+)\\t(%d+)\\t(.+)$\")\n";
        s += "\tif sn ~= nil then\n";
        s += "\t\tlocal lvn, shn, sln = tonumber(lv), tonumber(sh), tonumber(sl)\n";
        s += "\t\tlocal cur = " + g + ".locateSouls[sn]\n";
        s += "\t\tif cur == nil then\n";
        s += "\t\t\tcur = { lvl = lvn, shard = shn, slot = sln, name = nm, singleLvl = true, byLvl = {} }\n";
        s += "\t\t\t" + g + ".locateSouls[sn] = cur\n";
        s += "\t\telseif cur.lvl ~= lvn then\n";
        s += "\t\t\tcur.singleLvl = false\n";
        s += "\t\tend\n";
        s += "\t\tcur.byLvl[lvn] = { lvl = lvn, shard = shn, slot = sln, name = nm }\n";
        s += "\tend\n";
        s += "end\n";
    }
    s += "function " + g + ".CreateLocateToken(class)\n";
    s += "\tif class == nil then return false end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p == nil then return false end\n";
    s += "\tlocal ok, err = pcall(function() p.inventory:CreateItem(class, 100, 1) end)\n";
    s += "\tif not ok then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE locate token could not be made: \" .. tostring(err))\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE locate token made \" .. class .. \", have=\" .. " + g + ".Count(p, class))\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "function " + g + ".DeleteLocateToken(class)\n";
    s += "\tif class == nil then return end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p == nil then return end\n";
    s += "\tlocal have = " + g + ".Count(p, class)\n";
    s += "\tif have > 0 then\n";
    s += "\t\tpcall(function() p.inventory:DeleteItemOfClass(class, have) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE locate token gone \" .. class .. \", have=\" .. " + g + ".Count(p, class))\n";
    s += "\tend\n";
    s += "end\n";
    s += "function " + g + ".ScrubLocateTokens(a, b)\n";
    s += "\t" + g + ".DeleteLocateToken(" + g + ".locateClearClass)\n";
    s += "\tif type(a) == \"table\" then\n";
    s += "\t\t" + g + ".DeleteLocateToken(a.shardClass)\n";
    s += "\t\t" + g + ".DeleteLocateToken(a.slotClass)\n";
    s += "\tend\n";
    s += "\tif type(b) == \"table\" then\n";
    s += "\t\t" + g + ".DeleteLocateToken(b.shardClass)\n";
    s += "\t\t" + g + ".DeleteLocateToken(b.slotClass)\n";
    s += "\tend\n";
    s += "end\n";
    s += "function " + g + ".OpenLocateTokens(loc, seq)\n";
    s += "\tif type(loc) ~= \"table\" then return end\n";
    s += "\tloc.opening = true\n";
    s += "\t" + g + ".CreateLocateToken(loc.shardClass)\n";
    s += "\tScript.SetTimer(250, function()\n";
    s += "\t\t" + g + ".DeleteLocateToken(loc.shardClass)\n";
    s += "\t\tif " + g + ".locateSeq ~= seq or " + g + ".state.locate ~= loc then return end\n";
    s += "\t\t" + g + ".CreateLocateToken(loc.slotClass)\n";
    s += "\t\tloc.opened = true\n";
    s += "\t\tloc.opening = nil\n";
    s += "\t\tScript.SetTimer(350, function()\n";
    s += "\t\t\t" + g + ".DeleteLocateToken(loc.slotClass)\n";
    s += "\t\tend)\n";
    s += "\tend)\n";
    s += "end\n";
    s += "function " + g + ".ParseSpots(raw)\n";
    s += "\tlocal out = {}\n";
    s += "\tif type(raw) ~= \"string\" or raw == \"\" then return out end\n";
    s += "\tfor entry in string.gmatch(raw, \"[^;]+\") do\n";
    s += "\t\tlocal h0, h1, sx, sy, sz = string.match(entry, \"^([^,]+),([^,]+),([^,]+),([^,]+),([^,]+)$\")\n";
    s += "\t\tif h0 ~= nil then\n";
    s += "\t\t\tlocal n0, n1, x, y, z = tonumber(h0), tonumber(h1), tonumber(sx), tonumber(sy), tonumber(sz)\n";
    s += "\t\t\tif n0 ~= nil and n1 ~= nil and x ~= nil and y ~= nil and z ~= nil then\n";
    s += "\t\t\t\tout[#out + 1] = { start = n0, stop = n1, x = x, y = y, z = z }\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\treturn out\n";
    s += "end\n";
    s += "function " + g + ".ResolveLocatePos(soul, spots)\n";
    s += "\tlocal ent = nil\n";
    s += "\tpcall(function() ent = System.GetEntityByName(soul) end)\n";
    s += "\tif ent ~= nil and ent.GetWorldPos ~= nil then\n";
    s += "\t\tlocal pos = nil\n";
    s += "\t\tpcall(function() pos = ent:GetWorldPos() end)\n";
    s += "\t\tif pos ~= nil and pos.x ~= nil and pos.y ~= nil then\n";
    s += "\t\t\treturn pos.x, pos.y, pos.z or 0, \"loaded\"\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif type(spots) == \"table\" and #spots > 0 then\n";
    s += "\t\tlocal h = 12\n";
    s += "\t\tpcall(function() h = Calendar.GetWorldHourOfDay() end)\n";
    s += "\t\tfor _, sp in ipairs(spots) do\n";
    s += "\t\t\tif sp.start <= sp.stop then\n";
    s += "\t\t\t\tif h >= sp.start and h < sp.stop then return sp.x, sp.y, sp.z, \"spot\" end\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\tif h >= sp.start or h < sp.stop then return sp.x, sp.y, sp.z, \"spot\" end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\treturn spots[1].x, spots[1].y, spots[1].z, \"spot\"\n";
    s += "\tend\n";
    s += "\treturn nil\n";
    s += "end\n";
    s += "function " + g + ".Locate(soul, rawSpots)\n";
    s += "\tif type(soul) ~= \"string\" or soul == \"\" then return false end\n";
    s += "\tlocal base = " + g + ".locateSouls[soul]\n";
    s += "\tif base == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE locate \" .. soul .. \" has no level SoulAsset\")\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\tlocal entry = base\n";
    s += "\tif type(base.byLvl) == \"table\" then\n";
    s += "\t\tlocal curName = " + g + ".CurrentLevel(" + g + ".npc)\n";
    s += "\t\tlocal codeMap = { trosecko = 1, kutnohorsko = 2, klaster = 3 }\n";
    s += "\t\tlocal want = codeMap[curName]\n";
    s += "\t\tif want ~= nil and base.byLvl[want] ~= nil then entry = base.byLvl[want] end\n";
    s += "\tend\n";
    s += "\tlocal prev = " + g + ".state.locate\n";
    s += "\tlocal spots = " + g + ".ParseSpots(rawSpots)\n";
    s += "\tlocal x, y, z, source = " + g + ".ResolveLocatePos(soul, spots)\n";
    s += "\tlocal shardClass = " + g + ".LocateShardClass(entry.lvl, entry.shard)\n";
    s += "\tlocal slotClass = " + g + ".LocateSlotClass(entry.slot)\n";
    s += "\tlocal loc = {\n";
    s += "\t\tsoul = soul, name = entry.name, lvl = entry.lvl, shard = entry.shard, slot = entry.slot,\n";
    s += "\t\tshardClass = shardClass, slotClass = slotClass, askedAt = " + g + ".WorldTime(),\n";
    s += "\t\tspots = spots, x = x, y = y, z = z, source = source or \"soul\", opened = false,\n";
    s += "\t}\n";
    s += "\t" + g + ".locateSeq = (" + g + ".locateSeq or 0) + 1\n";
    s += "\tlocal seq = " + g + ".locateSeq\n";
    s += "\t" + g + ".ScrubLocateTokens(prev, loc)\n";
    s += "\t" + g + ".state.locate = loc\n";
    s += "\tif type(prev) == \"table\" then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE locate cleared \" .. tostring(prev.soul or \"\") .. \" (replaced)\")\n";
    s += "\t\t" + g + ".CreateLocateToken(" + g + ".locateClearClass)\n";
    s += "\t\tScript.SetTimer(250, function()\n";
    s += "\t\t\t" + g + ".DeleteLocateToken(" + g + ".locateClearClass)\n";
    s += "\t\t\tif " + g + ".locateSeq ~= seq or " + g + ".state.locate ~= loc then return end\n";
    s += "\t\t\tScript.SetTimer(100, function()\n";
    s += "\t\t\t\tif " + g + ".locateSeq ~= seq or " + g + ".state.locate ~= loc then return end\n";
    s += "\t\t\t\t" + g + ".OpenLocateTokens(loc, seq)\n";
    s += "\t\t\tend)\n";
    s += "\t\tend)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".OpenLocateTokens(loc, seq)\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".WatchArm, \"locate\")\n";
    s += "\tlocal where = (x ~= nil and y ~= nil) and string.format(\" at %.1f,%.1f,%.1f (%s)\", x, y, z or 0, tostring(source)) or \" (soul)\"\n";
    s += "\t" + g + ".Log(\"BRIDGE locate \" .. soul .. \" -> Find \" .. entry.name .. where)\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "function " + g + ".ClearLocate(why)\n";
    s += "\tlocal loc = " + g + ".state.locate\n";
    s += "\tif type(loc) ~= \"table\" then return false end\n";
    s += "\tlocal soul = tostring(loc.soul or \"\")\n";
    s += "\t" + g + ".locateSeq = (" + g + ".locateSeq or 0) + 1\n";
    s += "\tlocal seq = " + g + ".locateSeq\n";
    s += "\t" + g + ".ScrubLocateTokens(loc, nil)\n";
    s += "\t" + g + ".state.locate = nil\n";
    s += "\t" + g + ".CreateLocateToken(" + g + ".locateClearClass)\n";
    s += "\tScript.SetTimer(350, function()\n";
    s += "\t\tif " + g + ".locateSeq == seq then " + g + ".DeleteLocateToken(" + g + ".locateClearClass) end\n";
    s += "\tend)\n";
    s += "\t" + g + ".Log(\"BRIDGE locate cleared \" .. soul .. \" (\" .. tostring(why) .. \")\")\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "function " + g + ".LocatePoint(x, y, z, label, noDirections)\n";
    s += "\tif type(x) ~= \"number\" or type(y) ~= \"number\" then return false end\n";
    s += "\tz = tonumber(z) or 0\n";
    s += "\tlocal prev = " + g + ".state.locatePoint\n";
    s += "\tif type(prev) == \"table\" and prev.pos ~= nil then\n";
    s += "\t\tpcall(" + g + ".ClearHiddenMarker, prev.pos, " + g + ".locatePinNeedle)\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".ClearLocate, \"replaced_by_point\")\n";
    s += "\tlocal pos = { x, y, z }\n";
    s += "\tlocal placed = false\n";
    s += "\tif not " + g + ".InDialog() then\n";
    s += "\t\tpcall(" + g + ".PlaceHiddenMarker, \"qa_spot\", \"pin\", " + g + ".locatePinClass, pos, " + g + ".locatePinNeedle)\n";
    s += "\t\tlocal p = " + g + ".Player()\n";
    s += "\t\tif p ~= nil and " + g + ".Count(p, " + g + ".locatePinClass) == 0 then placed = true end\n";
    s += "\tend\n";
    s += "\t" + g + ".state.locatePoint = { pos = pos, label = tostring(label or \"\"), askedAt = " + g + ".WorldTime(), placed = placed }\n";
    s += "\tif not noDirections then\n";
    s += "\t\t" + g + ".CreateLocateToken(" + g + ".locateShownClass)\n";
    s += "\t\tScript.SetTimer(350, function() " + g + ".DeleteLocateToken(" + g + ".locateShownClass) end)\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".WatchArm, \"locate\")\n";
    s += "\t" + g + ".Log(\"BRIDGE locate point \" .. string.format(\"%.1f,%.1f,%.1f\", x, y, z) .. \" (\" .. tostring(label or \"\") .. \")\")\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "function " + g + ".ClearPoint(why)\n";
    s += "\tlocal lp = " + g + ".state.locatePoint\n";
    s += "\tif type(lp) ~= \"table\" then return false end\n";
    s += "\tif lp.pos ~= nil then pcall(" + g + ".ClearHiddenMarker, lp.pos, " + g + ".locatePinNeedle) end\n";
    s += "\t" + g + ".state.locatePoint = nil\n";
    s += "\t" + g + ".CreateLocateToken(" + g + ".locateClearClass)\n";
    s += "\tScript.SetTimer(350, function() " + g + ".DeleteLocateToken(" + g + ".locateClearClass) end)\n";
    s += "\t" + g + ".Log(\"BRIDGE locate point cleared (\" .. tostring(why) .. \")\")\n";
    s += "\treturn true\n";
    s += "end\n";
    s += g + ".locateDwellSeconds = 30\n";
    s += "function " + g + ".WatchLocate(pp)\n";
    s += "\tpcall(" + g + ".QaWatchDeadlines)\n";
    s += "\tif pp ~= nil and " + g + ".state ~= nil and type(" + g + ".state.souls) == \"table\" then\n";
    s += "\t\tlocal inDlg = " + g + ".InDialog()\n";
    s += "\t\tlocal p = " + g + ".Player()\n";
    s += "\t\tfor sid, rec in pairs(" + g + ".state.souls) do\n";
    s += "\t\t\tif type(rec) == \"table\" and rec.qaFavor == \"active\" then\n";
    s += "\t\t\t\tlocal d = " + g + ".qaData and " + g + ".qaData[sid] or nil\n";
    s += "\t\t\t\tlocal f = d ~= nil and d.favor or nil\n";
    s += "\t\t\t\tif f ~= nil and rec.qaReady ~= true then\n";
    s += "\t\t\t\t\tif (f.kind == \"pray\" or f.kind == \"drop_off\") and f.pos ~= \"\" then\n";
    s += "\t\t\t\t\t\tlocal pt = " + g + ".QaParsePos(f.pos)\n";
    s += "\t\t\t\t\t\tif pt ~= nil then\n";
    s += "\t\t\t\t\t\t\tlocal pinCls, needle = " + g + ".QaPinInfo(sid)\n";
    s += "\t\t\t\t\t\t\tif rec.qaPinPlaced ~= true and not inDlg and pinCls ~= nil then\n";
    s += "\t\t\t\t\t\t\t\tpcall(" + g + ".PlaceHiddenMarker, \"qaf_\" .. tostring(" + g + ".qaNpcs[sid]), \"pin\", pinCls, pt, needle)\n";
    s += "\t\t\t\t\t\t\t\tif p ~= nil and " + g + ".Count(p, pinCls) == 0 then\n";
    s += "\t\t\t\t\t\t\t\t\trec.qaPinPlaced = true\n";
    s += "\t\t\t\t\t\t\t\t\t" + g + ".Log(\"BRIDGE qa pin placed npc=\" .. tostring(sid))\n";
    s += "\t\t\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\t\t\telseif rec.qaPinPlaced == true and needle ~= nil then\n";
    s += "\t\t\t\t\t\t\t\tpcall(" + g + ".HideMarkerEntities, pt, needle)\n";
    s += "\t\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\t\t\tlocal dx, dy = pp.x - pt[1], pp.y - pt[2]\n";
    s += "\t\t\t\t\t\t\tif dx * dx + dy * dy <= 1600 then pcall(" + g + ".QaSpawnShrineTrigger, sid, pt, f.kind) end\n";
    s += "\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\telseif rec.qaReadyPulsed ~= true and " + g + ".QaFavorReady(sid) then\n";
    s += "\t\t\t\t\t\trec.qaReady = true\n";
    s += "\t\t\t\t\t\trec.qaReadyPulsed = true\n";
    s += "\t\t\t\t\t\tpcall(" + g + ".QaQuestPulse, sid, \"ready\")\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal lp = " + g + ".state and " + g + ".state.locatePoint or nil\n";
    s += "\tif type(lp) == \"table\" and pp ~= nil and lp.pos ~= nil then\n";
    s += "\t\tif lp.placed ~= true and not " + g + ".InDialog() then\n";
    s += "\t\t\tpcall(" + g + ".PlaceHiddenMarker, \"qa_spot\", \"pin\", " + g + ".locatePinClass, lp.pos, " + g + ".locatePinNeedle)\n";
    s += "\t\t\tlocal p = " + g + ".Player()\n";
    s += "\t\t\tif p ~= nil and " + g + ".Count(p, " + g + ".locatePinClass) == 0 then lp.placed = true end\n";
    s += "\t\tend\n";
    s += "\t\tpcall(" + g + ".HideMarkerEntities, lp.pos, " + g + ".locatePinNeedle)\n";
    s += "\t\tlocal dx, dy = pp.x - lp.pos[1], pp.y - lp.pos[2]\n";
    s += "\t\tif dx * dx + dy * dy <= " + g + ".locateReachMetres * " + g + ".locateReachMetres then\n";
    s += "\t\t\tif lp.reachedAt == nil then\n";
    s += "\t\t\t\tlp.reachedAt = " + g + ".Now()\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE locate point near (completing in \" .. tostring(" + g + ".locateDwellSeconds) .. \"s)\")\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif lp.reachedAt ~= nil and (" + g + ".Now() - lp.reachedAt) >= " + g + ".locateDwellSeconds then\n";
    s += "\t\t\t" + g + ".ClearPoint(\"reached\")\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal loc = " + g + ".state.locate\n";
    s += "\tif type(loc) ~= \"table\" or pp == nil then return end\n";
    s += "\tif loc.legacy then\n";
    s += "\t\t" + g + ".ClearLocate(\"legacy\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif loc.opened ~= true and not loc.opening and loc.shardClass ~= nil and loc.slotClass ~= nil then\n";
    s += "\t\t" + g + ".locateSeq = (" + g + ".locateSeq or 0) + 1\n";
    s += "\t\t" + g + ".OpenLocateTokens(loc, " + g + ".locateSeq)\n";
    s += "\tend\n";
    s += "\tlocal now = " + g + ".WorldTime()\n";
    s += "\tif type(now) == \"number\" and type(loc.askedAt) == \"number\" and (now - loc.askedAt) >= " + g + ".locateExpireHours * 3600 then\n";
    s += "\t\t" + g + ".ClearLocate(\"expired\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal tx, ty, tz, source = " + g + ".ResolveLocatePos(loc.soul, loc.spots)\n";
    s += "\tif source == \"loaded\" and tx ~= nil and ty ~= nil then\n";
    s += "\t\tlocal dx, dy = pp.x - tx, pp.y - ty\n";
    s += "\t\tif dx * dx + dy * dy <= " + g + ".locateReachMetres * " + g + ".locateReachMetres then\n";
    s += "\t\t\tif loc.reachedAt == nil then\n";
    s += "\t\t\t\tloc.reachedAt = " + g + ".Now()\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE locate near \" .. tostring(loc.soul or \"\") .. \" (completing in \" .. tostring(" + g + ".locateDwellSeconds) .. \"s)\")\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif loc.reachedAt ~= nil and (" + g + ".Now() - loc.reachedAt) >= " + g + ".locateDwellSeconds then\n";
    s += "\t\t" + g + ".ClearLocate(\"reached\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";

    // A leave or a return (quest-design/set-aside-stories.md §2, §4). The place is a point
    // in the level and the hour a window; nothing is added to the map, so the objective
    // names the place in words and the marker stays on the giver. Within spotMetres of it,
    // in the window, with the thing on him, the leave key goes live -- the typing toggle's
    // own map (F9), pointed at the player and switched on only while he stands there, so a
    // stray press anywhere else reaches nobody -- and SpotKey puts every one of the thing
    // down at the spot through human:PlaceItem, which wants an entity to place at (a spawned
    // AudioTriggerSpot, removed after). A drop by hand -- the count gone from some to none
    // while he stands there -- is taken as the same. Then the store (left), the token for
    // the graph, and for a leave the cue: the sound from the dark, played from a spawned
    // spot cueMetres off a little later, heard if Henry is still near. Outside the window
    // the hint says so and nothing goes down. A return's grave has its own weather
    // (WatchGrave): the wind once as he comes, a cough now and then while he is there, the
    // robbing seen as the level's own loot rising in his pocket within lootMetres (dust and
    // bats), and the curse laid when he is curseMetres off with the goods still on him or the
    // grave robbed -- the game's plague buff, which the clock lifts after curseHours of game
    // time or putting the goods down lifts at once.
    s += g + ".spotMetres = " + std::to_string(kSpotMetres) + "\n";
    s += g + ".cueMetres = " + std::to_string(kCueMetres) + "\n";
    s += g + ".cueDelaySeconds = " + std::to_string(kCueDelaySeconds) + "\n";
    s += g + ".cueHeardMetres = " + std::to_string(kCueHeardMetres) + "\n";
    s += g + ".lootMetres = " + std::to_string(kLootMetres) + "\n";
    s += g + ".curseMetres = " + std::to_string(kCurseMetres) + "\n";
    s += g + ".curseHours = " + std::to_string(kCurseHours) + "\n";
    s += g + ".coughMetres = " + std::to_string(kCoughMetres) + "\n";
    s += g + ".coughSeconds = " + std::to_string(kCoughSeconds) + "\n";
    s += g + ".curseBuff = \"" + std::string(kCurseBuff) + "\"\n";
    s += g + ".smellyBuff = \"" + std::string(kSmellyBuff) + "\"\n";
    s += g + ".coughSound = \"" + std::string(kCoughSound) + "\"\n";
    s += g + ".windSound = \"" + std::string(kWindSound) + "\"\n";
    s += g + ".batsSound = \"" + std::string(kBatsSound) + "\"\n";
    s += g + ".batsEffect = \"" + std::string(kBatsEffect) + "\"\n";
    s += g + ".dustEffect = \"" + std::string(kDustEffect) + "\"\n";
    s += g + ".spotArmed = nil\n";
    s += g + ".spotHinted = {}\n";
    s += g + ".spotWas = {}\n";
    s += g + ".cueDue = {}\n";
    s += g + ".spotEnts = {}\n";
    s += g + ".lootSeen = {}\n";
    s += g + ".windAt = {}\n";
    s += g + ".coughAt = 0\n";
    s += g + ".curseInst = nil\n";
    // The hour window: { from, to } in game hours, to exclusive, across midnight when from
    // is the later (23, 1 is eleven at night to one in the morning). No Calendar is any hour.
    s += "function " + g + ".HourIn(hours)\n";
    s += "\tif hours == nil then return true end\n";
    s += "\tlocal h = nil\n";
    s += "\tpcall(function() h = Calendar.GetWorldHourOfDay() end)\n";
    s += "\tif type(h) ~= \"number\" then return true end\n";
    s += "\tlocal a, b = hours[1], hours[2]\n";
    s += "\tif a <= b then return h >= a and h < b end\n";
    s += "\treturn h >= a or h < b\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".HourWords(hours)\n";
    s += "\tlocal function w(h)\n";
    s += "\t\tif h == 0 or h == 24 then return \"midnight\" end\n";
    s += "\t\tif h == 12 then return \"noon\" end\n";
    s += "\t\tif h < 12 then return tostring(h) .. \" in the morning\" end\n";
    s += "\t\tif h < 18 then return tostring(h - 12) .. \" in the afternoon\" end\n";
    s += "\t\treturn tostring(h - 12) .. \" at night\"\n";
    s += "\tend\n";
    s += "\treturn \"between \" .. w(hours[1]) .. \" and \" .. w(hours[2])\n";
    s += "end\n";
    s += "\n";
    // An on-screen word about the place, once in twenty seconds per errand, since the tick
    // would say it every two.
    s += "function " + g + ".SpotHint(id, text)\n";
    s += "\tlocal at = " + g + ".spotHinted[id]\n";
    s += "\tif at ~= nil and " + g + ".Now() - at < 20 then return end\n";
    s += "\t" + g + ".spotHinted[id] = " + g + ".Now()\n";
    s += "\t" + g + ".Hud(text, 4)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SpotArm(id)\n";
    s += "\tif " + g + ".spotArmed == id then return end\n";
    s += "\t" + g + ".spotArmed = id\n";
    s += "\tif not " + g + ".typingLoaded then return end\n";
    s += "\tlocal who = " + g + ".Player()\n";
    s += "\tif who ~= nil and who.id ~= nil and ActionMapManager.SetActionListener ~= nil then\n";
    s += "\t\tpcall(function() ActionMapManager.SetActionListener(" + g + ".typingToggleMap, who.id) end)\n";
    s += "\tend\n";
    s += "\tif not " + g + ".active then " + g + ".TypingMap(" + g + ".typingToggleMap, true) end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" leave key armed\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SpotDisarm(id)\n";
    s += "\tif " + g + ".spotArmed ~= id then return end\n";
    s += "\t" + g + ".spotArmed = nil\n";
    s += "\tpcall(" + g + ".LookHint, false)\n";
    s += "\tif " + g + ".typingLoaded and not " + g + ".active then " + g + ".TypingMap(" + g + ".typingToggleMap, false) end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" leave key off\")\n";
    s += "end\n";
    s += "\n";
    // A spot entity at a point: the AudioTriggerSpot class, which has no shape and is what the
    // probes placed things against and played sounds from. Swept away after a while.
    s += "function " + g + ".SpotEntity(name, x, y, z, obstruction)\n";
    s += "\tlocal ok, ent = pcall(System.SpawnEntity, {\n";
    s += "\t\tclass = \"AudioTriggerSpot\", name = name, position = { x = x, y = y, z = z },\n";
    s += "\t\torientation = { x = 0, y = 1, z = 0 },\n";
    s += "\t\tproperties = { audioTriggerPlayTriggerName = \"\", audioTriggerStopTriggerName = \"\", bEnabled = 1,\n";
    s += "\t\t\tbPlayRandom = 0, fRadiusRandom = 0, eiSoundObstructionType = obstruction or 1 },\n";
    s += "\t})\n";
    s += "\tif not ok or ent == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE spot entity could not be made: \" .. tostring(ent))\n";
    s += "\t\treturn nil\n";
    s += "\tend\n";
    s += "\ttable.insert(" + g + ".spotEnts, { ent = ent, at = " + g + ".Now() })\n";
    s += "\tif #" + g + ".spotEnts == 1 then Script.SetTimer(30000, " + g + ".SpotSweep) end\n";
    s += "\treturn ent\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SpotSweep()\n";
    s += "\tlocal keep = {}\n";
    s += "\tfor _, e in ipairs(" + g + ".spotEnts) do\n";
    s += "\t\tif " + g + ".Now() - e.at >= 25 then\n";
    s += "\t\t\tpcall(function() e.ent:FreeSlot(1) end)\n";
    s += "\t\t\tpcall(function() System.RemoveEntity(e.ent.id) end)\n";
    s += "\t\telse\n";
    s += "\t\t\tkeep[#keep + 1] = e\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".spotEnts = keep\n";
    s += "\tif #keep > 0 then Script.SetTimer(30000, " + g + ".SpotSweep) end\n";
    s += "end\n";
    s += "\n";
    // A sound at an entity: the audio trigger by name, on the entity's own proxy.
    s += "function " + g + ".Sound(ent, name)\n";
    s += "\tif ent == nil or name == nil or name == \"\" then return false end\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tent:ExecuteAudioTrigger(Sound.GetAudioTriggerID(name), ent:GetDefaultAuxAudioProxyID())\n";
    s += "\tend)\n";
    s += "\tif not ok then " + g + ".Log(\"BRIDGE sound \" .. name .. \" raised \" .. tostring(err)) end\n";
    s += "\treturn ok\n";
    s += "end\n";
    s += "\n";
    // The floor at a point: what a ray dropped from a little above the height given first
    // meets of the built world or the terrain, within the band kGroundBandMetres about it --
    // a yard's straw floor, a shed's boards, a step -- since the terrain's own height is
    // under a building's floor, and a thing set at it there is sunk out of sight (bugs.txt
    // 9 Nov 2026, the cat and kittens unseen at the hen yard). Then the terrain's height
    // when the engine will say and it is within the band, else the height given.
    s += "function " + g + ".Ground(x, y, z)\n";
    s += "\tlocal h = nil\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal hits = {}\n";
    s += "\t\tlocal p = " + g + ".Player()\n";
    s += "\t\tlocal n = Physics.RayWorldIntersection({ x = x, y = y, z = z + " + health_text(kGroundAboveMetres) + " },\n";
    s += "\t\t\t{ x = 0, y = 0, z = -" + health_text(kGroundAboveMetres + kGroundBandMetres) + " }, 1, ent_static + ent_terrain + ent_sleeping_rigid,\n";
    s += "\t\t\tp and p.id or nil, nil, hits)\n";
    s += "\t\tif type(n) == \"number\" and n > 0 and hits[1] ~= nil and hits[1].pos ~= nil then h = hits[1].pos.z end\n";
    s += "\tend)\n";
    s += "\tif type(h) == \"number\" and math.abs(h - z) <= " + health_text(kGroundBandMetres) + " then return h end\n";
    s += "\th = nil\n";
    s += "\tpcall(function() h = System.GetTerrainElevation({ x = x, y = y, z = z }) end)\n";
    s += "\tif type(h) ~= \"number\" or h <= 0 then return z end\n";
    s += "\tif math.abs(h - z) > 6 then return z end\n";
    s += "\treturn h\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".RemoveSpotTrigger(id)\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal st = System.GetEntityByName(\"mn_spot_trig_\" .. tostring(id))\n";
    s += "\t\tif st ~= nil then System.RemoveEntity(st.id) end\n";
    s += "\tend)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SpotPlaceAt(id, via)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil then return false end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal have = " + g + ".Count(p, q.item)\n";
    s += "\tif have <= 0 then return false end\n";
    s += "\tlocal z = " + g + ".Ground(q.spot[1], q.spot[2], q.spot[3])\n";
    s += "\tlocal spot = " + g + ".SpotEntity(\"moonshine_leave_\" .. id, q.spot[1], q.spot[2], z)\n";
    s += "\tlocal placed = 0\n";
    s += "\tif spot ~= nil then\n";
    s += "\t\tfor i = 1, have do\n";
    s += "\t\t\tlocal ok, err = pcall(function()\n";
    s += "\t\t\t\tlocal wuid = p.inventory:FindItem(q.item)\n";
    s += "\t\t\t\tif wuid == nil then error(\"no item found\") end\n";
    s += "\t\t\t\tp.human:PlaceItem(wuid, spot.id, false)\n";
    s += "\t\t\tend)\n";
    s += "\t\t\tif not ok then " + g + ".Log(\"BRIDGE quest \" .. id .. \" PlaceItem raised \" .. tostring(err)); break end\n";
    s += "\t\t\tplaced = placed + 1\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal rest = " + g + ".Count(p, q.item)\n";
    s += "\tif rest > 0 then\n";
    s += "\t\tpcall(function() p.inventory:DeleteItemOfClass(q.item, rest) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" placed \" .. placed .. \", \" .. rest .. \" would not place and were taken\")\n";
    s += "\tend\n";
    s += "\tlocal pp = p:GetWorldPos()\n";
    s += "\tlocal d = math.sqrt((pp.x - q.spot[1]) ^ 2 + (pp.y - q.spot[2]) ^ 2)\n";
    s += "\t" + g + ".SpotLeft(id, q, d, (via or \"placed\") .. \" \" .. placed)\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchSpot(id, q, pp)\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tlocal d = math.sqrt((pp.x - q.spot[1]) ^ 2 + (pp.y - q.spot[2]) ^ 2)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal have = " + g + ".Count(p, q.item)\n";
    s += "\tif not f.left and not f.done then\n";
    s += "\t\tif d <= 18.0 and " + g + ".HourIn(q.hours) and have > 0 then\n";
    s += "\t\t\tlocal hKey = (q.kind == \"return\") and \"@ui_mn_return_grave_goods\" or \"@ui_mn_leave_spot_item\"\n";
    s += "\t\t\tpcall(" + g + ".SpawnClueTrigger, \"mn_spot_trig_\" .. id, q.spot, hKey, 3.5, function()\n";
    s += "\t\t\t\t" + g + ".SpotPlaceAt(id, \"prompt\")\n";
    s += "\t\t\t\treturn false\n";
    s += "\t\t\tend)\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".RemoveSpotTrigger(id)\n";
    s += "\t\tend\n";
    s += "\t\tif d <= " + g + ".spotMetres then\n";
    s += "\t\t\tif not " + g + ".HourIn(q.hours) then\n";
    s += "\t\t\t\t" + g + ".SpotDisarm(id)\n";
    s += "\t\t\t\t" + g + ".SpotHint(id, \"Not yet. This is to be done \" .. " + g + ".HourWords(q.hours) .. \".\")\n";
    s += "\t\t\telseif have <= 0 then\n";
    s += "\t\t\t\t" + g + ".SpotDisarm(id)\n";
    s += "\t\t\t\tif (" + g + ".spotWas[id] or 0) > 0 then\n";
    s += "\t\t\t\t\t" + g + ".SpotLeft(id, q, d, \"dropped\")\n";
    s += "\t\t\t\telse\n";
    s += "\t\t\t\t\t" + g + ".SpotHint(id, \"You have no \" .. q.thing .. \" to leave here.\")\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\t" + g + ".SpotArm(id)\n";
    s += "\t\t\t\t" + g + ".SpotHint(id, \"Press F9 to leave the \" .. q.thing .. \" here, or drop it.\")\n";
    s += "\t\t\tend\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".SpotDisarm(id)\n";
    s += "\t\t\t" + g + ".spotHinted[id] = nil\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".spotWas[id] = have\n";
    s += "\telse\n";
    s += "\t\t" + g + ".RemoveSpotTrigger(id)\n";
    s += "\tend\n";
    // The cue, due so many seconds after the thing went down.
    s += "\tlocal due = " + g + ".cueDue[id]\n";
    s += "\tif due ~= nil and " + g + ".Now() >= due then\n";
    s += "\t\t" + g + ".cueDue[id] = nil\n";
    s += "\t\t" + g + ".Cue(id, q, pp, d)\n";
    s += "\tend\n";
    s += "\tif q.kind == \"return\" then " + g + ".WatchGrave(id, q, pp, f, d, have) end\n";
    s += "end\n";
    s += "\n";
    // The leave key: every one of the thing out of Henry's pocket and on to the ground at
    // the spot. A piece the engine will not place is deleted, so the errand is not stuck on
    // a thing that cannot be put down; the log says which it was.
    s += "function " + g + ".SpotKey()\n";
    s += "\tlocal id = " + g + ".spotArmed\n";
    s += "\tlocal q = id ~= nil and " + g + ".quests[id] or nil\n";
    s += "\tif q == nil then return end\n";
    s += "\tif q.inspect ~= nil then\n";
    s += "\t\t" + g + ".InspectTrigger(id)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif q.stakeout ~= nil then\n";
    s += "\t\tif q.stakeout.chair ~= nil then\n";
    s += "\t\t\t" + g + ".CellarChalkLook(id)\n";
    s += "\t\t\treturn\n";
    s += "\tend\n";
    s += "\t\t" + g + ".SpotDisarm(id)\n";
    s += "\t\t" + g + ".StakeoutWait(id)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".SpotPlaceAt(id, \"placed\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SpotLeft(id, q, d, how)\n";
    s += "\t" + g + ".RemoveSpotTrigger(id)\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" left \" .. q.thing .. \" at \" .. string.format(\"%.1f\", d) .. \"m (\" .. how .. \")\")\n";
    s += "\t" + g + ".SpotDisarm(id)\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"left\")\n";
    s += "\t" + g + ".Token(q)\n";
    s += "\tif q.cue ~= nil then " + g + ".cueDue[id] = " + g + ".Now() + " + g + ".cueDelaySeconds end\n";
    // A return's curse is lifted by putting the goods back.
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif f.cursed then " + g + ".Cure(id, \"the goods are back\") end\n";
    s += "end\n";
    s += "\n";
    // The sound from the dark: a spot cueMetres off the place, on a side picked at random,
    // at ground height; heard if Henry is still within cueHeardMetres of the place.
    s += "function " + g + ".Cue(id, q, pp, d)\n";
    s += "\tlocal a = math.random() * 2 * math.pi\n";
    s += "\tlocal x = q.spot[1] + math.cos(a) * " + g + ".cueMetres\n";
    s += "\tlocal y = q.spot[2] + math.sin(a) * " + g + ".cueMetres\n";
    s += "\tlocal z = " + g + ".Ground(x, y, q.spot[3]) + 1\n";
    s += "\tlocal ent = " + g + ".SpotEntity(\"moonshine_cue_\" .. id, x, y, z)\n";
    s += "\tlocal played = " + g + ".Sound(ent, q.cue)\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" cue \" .. q.cue .. (played and \" played\" or \" failed\") .. \" with Henry at \" .. string.format(\"%.1f\", d) .. \"m\")\n";
    s += "\tif played and d <= " + g + ".cueHeardMetres then pcall(" + g + ".StateQuest, id, \"heard\") end\n";
    s += "end\n";
    s += "\n";
    // A seek (quest-design/stories.md, Sweepings and Strays): the giver's animal is the
    // mod's own, since nothing of the game's can be told to lead Henry anywhere. The points
    // are the quest's path and then its spot; the cat is a BasicEntity on the game's cat
    // character (the probes of 3-4 Nov 2026: it takes the cat's clips on layer 0, spawns at
    // any scale, and the kitten definitions under mod/assets are the same rig under a
    // younger coat), made at the first point once Henry is within seekCallMetres, sitting
    // and calling (q.cue, every seekCallSeconds) until he is within seekNearMetres, then
    // galloping to the next point -- the position moved along the straight leg twenty times
    // a second by SeekStride, since a BasicEntity has no legs of its own, so the points
    // must be walked and a corner wants a point of its own -- to sit and call again. At the
    // last point she lies down and
    // the litter is spawned round her; Henry within seekFoundMetres of them is the find
    // (seen in the store, the token for the graph's found trigger). The family is kept
    // standing until the hand-in: a load sweeps spawned entities, so a tick that finds them
    // gone with Henry near makes them again where they were (or, before the find, the cat
    // where she last sat).
    s += g + ".seekCallMetres = " + health_text(kSeekCallMetres) + "\n";
    s += g + ".seekNearMetres = " + health_text(kSeekNearMetres) + "\n";
    s += g + ".seekFoundMetres = " + health_text(kSeekFoundMetres) + "\n";
    s += g + ".seekCallSeconds = " + std::to_string(kSeekCallSeconds) + "\n";
    s += g + ".seekSpeed = " + health_text(kSeekSpeed) + "\n";
    s += g + ".seekStrideMs = " + std::to_string(kSeekStrideMs) + "\n";
    s += g + ".seekLeaveHour = " + std::to_string(kSeekLeaveHour) + "\n";
    s += g + ".seekSpotMetres = " + health_text(kSeekSpotMetres) + "\n";
    s += g + ".seekVoiceMetres = " + health_text(kSeekVoiceMetres) + "\n";
    s += g + ".seekDwellSeconds = " + std::to_string(kSeekDwellSeconds) + "\n";
    s += g + ".seekEyeMetres = " + health_text(kSeekEyeMetres) + "\n";
    s += g + ".seekKittenScale = " + health_text(kSeekKittenScale) + "\n";
    s += g + ".seekKittenSpread = " + health_text(kSeekKittenSpread) + "\n";
    s += g + ".seekKittenGap = " + health_text(kSeekKittenGap) + "\n";
    s += g + ".seekKittenWobble = {";
    for (size_t i = 0; i < sizeof kSeekKittenWobble / sizeof kSeekKittenWobble[0]; ++i) {
        const KittenWobble& w = kSeekKittenWobble[i];
        s += std::string(i ? ", " : " ") + "{ along = " + health_text(w.along) + ", out = " + health_text(w.out) +
             ", turn = " + health_text(w.turn) + " }";
    }
    s += " }\n";
    s += g + ".seekCat = \"" + std::string(kSeekCat) + "\"\n";
    s += g + ".seekKittens = {";
    for (std::size_t i = 0; i < sizeof(kSeekKittens) / sizeof(kSeekKittens[0]); ++i) {
        s += std::string(i ? ", " : " ") + "\"" + kSeekKittens[i] + "\"";
    }
    s += " }\n";
    s += g + ".seek = {}\n";
    // One animal: a BasicEntity on a cat definition, facing `face` (a unit vector, or nil
    // for north), at `scale`, with `clip` looping on layer 0. Nil when the engine would not.
    s += "function " + g + ".SeekAnimal(name, model, x, y, z, face, scale, clip)\n";
    s += "\tlocal ok, ent = pcall(System.SpawnEntity, {\n";
    s += "\t\tclass = \"BasicEntity\", name = name, position = { x = x, y = y, z = z },\n";
    s += "\t\torientation = { x = face and face.x or 0, y = face and face.y or 1, z = 0 },\n";
    s += "\t\tscale = { x = scale, y = scale, z = scale },\n";
    s += "\t\tproperties = { object_Model = model },\n";
    s += "\t})\n";
    s += "\tif not ok or ent == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE seek animal \" .. name .. \" could not be made: \" .. tostring(ent))\n";
    s += "\t\treturn nil\n";
    s += "\tend\n";
    s += "\tpcall(function() ent:StartAnimation(0, clip, 0, 0.2, 1.0, true) end)\n";
    s += "\treturn ent\n";
    s += "end\n";
    s += "\n";
    // The clip on an animal changed, and where it faces (SetDirectionVector where the entity
    // has it; the probes set the facing at spawn, so a cat that will not turn is only a cat
    // galloping sideways).
    s += "function " + g + ".SeekPose(ent, clip, face)\n";
    s += "\tif ent == nil then return end\n";
    s += "\tpcall(function() ent:StartAnimation(0, clip, 0, 0.2, 1.0, true) end)\n";
    s += "\tif face ~= nil then pcall(function() ent:SetDirectionVector({ x = face.x, y = face.y, z = 0 }) end) end\n";
    s += "end\n";
    s += "\n";
    // A unit vector from a to b on the flat, or nil when they are the same point.
    s += "function " + g + ".SeekFace(a, b)\n";
    s += "\tlocal dx, dy = b.x - a.x, b.y - a.y\n";
    s += "\tlocal len = math.sqrt(dx * dx + dy * dy)\n";
    s += "\tif len < 0.01 then return nil end\n";
    s += "\treturn { x = dx / len, y = dy / len }\n";
    s += "end\n";
    s += "\n";
    // The litter at her right side: the kitten definitions in turn, lying, in a row along
    // her (seekKittenGap apart, centred on her) seekKittenSpread out from her, each nudged
    // by its own wobble and turned a little off facing her, so it reads as a litter and
    // not a rank (bugs.txt 9 Nov 2026). `face` is the way she faces; the row runs with it
    // and her right is to the right of it. The lift is the spot's.
    s += "function " + g + ".SeekLitter(id, at, face, lift)\n";
    s += "\tlocal clips = { \"relaxed_idle_lying\", \"relaxed_idle_lying_side\", \"relaxed_idle_lying_side_var01\", \"relaxed_idle_lying\" }\n";
    s += "\tlocal out = {}\n";
    s += "\tlocal n = #" + g + ".seekKittens\n";
    s += "\tlocal f = face or { x = 0, y = 1 }\n";
    s += "\tlocal r = { x = f.y, y = -f.x }\n";
    s += "\tfor i, model in ipairs(" + g + ".seekKittens) do\n";
    s += "\t\tlocal w = " + g + ".seekKittenWobble[i] or { along = 0, out = 0, turn = 0 }\n";
    s += "\t\tlocal along = (i - (n + 1) / 2) * " + g + ".seekKittenGap + w.along\n";
    s += "\t\tlocal off = " + g + ".seekKittenSpread + w.out\n";
    s += "\t\tlocal x = at.x + f.x * along + r.x * off\n";
    s += "\t\tlocal y = at.y + f.y * along + r.y * off\n";
    s += "\t\tlocal z = " + g + ".Ground(x, y, at.z) + (lift or 0)\n";
    s += "\t\tlocal t = math.rad(w.turn)\n";
    s += "\t\tlocal kf = { x = -r.x * math.cos(t) + r.y * math.sin(t), y = -r.x * math.sin(t) - r.y * math.cos(t) }\n";
    s += "\t\tlocal ent = " + g + ".SeekAnimal(\"mn_seek_\" .. id .. \"_kit\" .. i, model, x, y, z, kf, " + g +
         ".seekKittenScale, clips[(i - 1) % #clips + 1])\n";
    s += "\t\tif ent ~= nil then out[#out + 1] = ent end\n";
    s += "\tend\n";
    s += "\treturn out\n";
    s += "end\n";
    s += "\n";
    // Arrived at the point she was running to: set down there, sitting (or, at the last
    // point, lying with the litter made round her), facing Henry, the call due soon.
    s += "function " + g + ".SeekArrive(id, S)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tlocal m = S.moving\n";
    s += "\tif q == nil or m == nil then return end\n";
    s += "\tlocal pp = nil\n";
    s += "\tpcall(function() pp = " + g + ".Player():GetWorldPos() end)\n";
    s += "\tif pp == nil then pp = m.to end\n";
    s += "\tlocal last = #S.points\n";
    s += "\tlocal z = " + g + ".Ground(m.to.x, m.to.y, m.to.z)\n";
    s += "\tif S.leg == last then z = z + (q.lift or 0) end\n";
    s += "\tpcall(function() S.cat:SetWorldPos({ x = m.to.x, y = m.to.y, z = z }) end)\n";
    s += "\tS.moving = nil\n";
    s += "\tif S.leg == last then\n";
    s += "\t\tS.settled = true\n";
    s += "\t\tlocal face = " + g + ".SeekFace(m.to, pp)\n";
    s += "\t\t" + g + ".SeekPose(S.cat, \"relaxed_idle_lying\", face)\n";
    s += "\t\tS.kittens = " + g + ".SeekLitter(id, { x = m.to.x, y = m.to.y, z = z - (q.lift or 0) }, face, q.lift)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" \" .. tostring(q.thing) .. \" settled at the spot with \" .. #S.kittens .. \" kittens\")\n";
    s += "\telse\n";
    s += "\t\t" + g + ".SeekPose(S.cat, \"relaxed_idle_sitting\", " + g + ".SeekFace(m.to, pp))\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" \" .. tostring(q.thing) .. \" at point \" .. S.leg .. \" of \" .. last)\n";
    s += "\tend\n";
    // She calls the tick she arrives, and sits (seekDwellSeconds) and has called before
    // Henry's closeness moves her on (bugs.txt 10 Nov 2026: no call at the short legs).
    s += "\tS.calledAt = " + g + ".Now() - " + g + ".seekCallSeconds\n";
    s += "\tS.arrivedAt = " + g + ".Now()\n";
    s += "\tS.calledHere = false\n";
    s += "end\n";
    s += "\n";
    // Her legs (emit.hpp kSeekStrideMs; bugs.txt 9 Nov 2026, "it teleports between spots
    // every second or so"): while any seek's animal is on her way, a timer chain of its own
    // moves her along the leg twenty times a second, at seekSpeed, the ground height read
    // under her each stride, and sets her down (SeekArrive) when the leg is run. Armed from
    // WatchSeek as she moves off; it stops itself when nobody is running. A field of the
    // table, not a closure, for the reason Tick gives. A cat swept away (a load) ends her
    // run here; WatchSeek makes her again where she was going.
    s += g + ".striding = false\n";
    s += "function " + g + ".SeekStride()\n";
    s += "\tlocal any = false\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tfor id, S in pairs(" + g + ".seek) do\n";
    s += "\t\tlocal m = S.moving\n";
    s += "\t\tif m ~= nil and S.cat ~= nil then\n";
    s += "\t\t\tlocal standing = nil\n";
    s += "\t\t\tpcall(function() standing = System.GetEntityByName(\"mn_seek_\" .. id) end)\n";
    s += "\t\t\tif standing == nil then\n";
    s += "\t\t\t\tS.moving = nil\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\tlocal t = m.len > 0 and (now - m.at) * " + g + ".seekSpeed / m.len or 1\n";
    s += "\t\t\t\tif t >= 1 then\n";
    s += "\t\t\t\t\tpcall(" + g + ".SeekArrive, id, S)\n";
    s += "\t\t\t\telse\n";
    s += "\t\t\t\t\tlocal x = m.from.x + (m.to.x - m.from.x) * t\n";
    s += "\t\t\t\t\tlocal y = m.from.y + (m.to.y - m.from.y) * t\n";
    s += "\t\t\t\t\tlocal z = " + g + ".Ground(x, y, m.from.z + (m.to.z - m.from.z) * t)\n";
    s += "\t\t\t\t\tpcall(function() S.cat:SetWorldPos({ x = x, y = y, z = z }) end)\n";
    s += "\t\t\t\t\tany = true\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif any then\n";
    s += "\t\tScript.SetTimer(" + g + ".seekStrideMs, " + g + ".SeekStride)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".striding = false\n";
    s += "\tend\n";
    s += "end\n";
    s += "function " + g + ".SeekStrideArm()\n";
    s += "\tif " + g + ".striding then return end\n";
    s += "\t" + g + ".striding = true\n";
    s += "\tScript.SetTimer(" + g + ".seekStrideMs, " + g + ".SeekStride)\n";
    s += "end\n";
    s += "\n";
    // The family gone from the spot: every entity of theirs removed, the store's gone (so
    // WatchPending lets the errand go), and the strides left nothing to move.
    // Whether the cat (a small thing: her own height, not a man's eye line) is before Henry's
    // eyes -- in the frame and nothing between -- as InView judges a holder.
    s += "function " + g + ".SeekInView(cat, pp)\n";
    s += "\tif cat == nil then return false, \"no cat\" end\n";
    s += "\tlocal tp = nil\n";
    s += "\tpcall(function() tp = cat:GetWorldPos() end)\n";
    s += "\tif tp == nil then return false, \"no position\" end\n";
    s += "\tlocal head = { x = tp.x, y = tp.y, z = tp.z + " + g + ".seekEyeMetres }\n";
    s += "\tlocal framed = true\n";
    s += "\tpcall(function() if System.IsPointVisible(head) == false then framed = false end end)\n";
    s += "\tif not framed then return false, \"out of frame\" end\n";
    s += "\tlocal clear = true\n";
    s += "\tpcall(function()\n";
    s += "\t\tclear = System.RayTraceCheck({ x = pp.x, y = pp.y, z = pp.z + " + g + ".followEyeMetres }, head, " + g + ".Player().id, cat.id) ~= false\n";
    s += "\tend)\n";
    s += "\tif not clear then return false, \"hidden\" end\n";
    s += "\treturn true, \"in view\"\n";
    s += "end\n";
    s += "\n";
    // Henry's aside on the seek (spotted, discovered) -- and, since 18 Nov 2026, a find's
    // arrival at the patch (arrived) and a retrieve's paper read (paperRead): his voice
    // and a bark of his own (SelfTalk), not over a conversation (the app's turn, or the
    // game's own Talk), and said in the log.
    s += "function " + g + ".SeekAside(id, q, text, what)\n";
    s += "\tif what ~= nil and what ~= \"\" and q ~= nil and q.asides ~= nil and q.asides[what] ~= nil then\n";
    s += "\t\treturn " + g + ".SayAside(id, what)\n";
    s += "\tend\n";
    s += "\tif text == nil or text == \"\" then return 0 end\n";
    s += "\tif " + g + ".active or " + g + ".InDialog() then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" \" .. tostring(what) .. \" aside kept back, in conversation\")\n";
    s += "\t\treturn 0\n";
    s += "\tend\n";
    s += "\treturn " + g + ".SelfTalk(id, q, what)\n";
    s += "end\n";
    s += "\n";
    // Her voice (bugs.txt 9 Nov 2026, "I don't hear any audio from the cat"; the probes of
    // that evening): a trigger run on the BasicEntity she is made of returns without error
    // and makes no sound, an AudioTriggerSpot plays -- but a spot plays a given trigger
    // once (a second execute on the same proxy is silent, stopped first or not), and the
    // game's cat cues are mixed for a cat underfoot: heard at 3 and 6 metres, faint at 9,
    // nothing from 12. So each call is a fresh spot (swept with the sound spots), placed
    // on the line from Henry towards her within kSeekVoiceMetres of him -- the direction
    // is hers, the loudness a hearing's -- or at her when she is nearer than that; and no
    // obstruction, so a yard wall does not take what is left.
    s += "function " + g + ".SeekVoice(id, S, at, pp)\n";
    s += "\tS.calls = (S.calls or 0) + 1\n";
    s += "\tlocal dx, dy = at.x - pp.x, at.y - pp.y\n";
    s += "\tlocal d = math.sqrt(dx * dx + dy * dy)\n";
    s += "\tlocal x, y, z = at.x, at.y, at.z\n";
    s += "\tif d > " + g + ".seekVoiceMetres then\n";
    s += "\t\tlocal t = " + g + ".seekVoiceMetres / d\n";
    s += "\t\tx, y = pp.x + dx * t, pp.y + dy * t\n";
    s += "\t\tz = " + g + ".Ground(x, y, pp.z)\n";
    s += "\tend\n";
    s += "\treturn " + g + ".SpotEntity(\"mn_seek_\" .. id .. \"_voice\" .. S.calls, x, y, z + 0.3, 0)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SeekLeave(id, S)\n";
    s += "\tlocal names = { \"mn_seek_\" .. id }\n";
    s += "\tfor i = 1, #" + g + ".seekKittens do names[#names + 1] = \"mn_seek_\" .. id .. \"_kit\" .. i end\n";
    s += "\tlocal n = 0\n";
    s += "\tfor _, name in ipairs(names) do\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal e = System.GetEntityByName(name)\n";
    s += "\t\t\tif e ~= nil then System.RemoveEntity(e.id); n = n + 1 end\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tS.cat = nil\n";
    s += "\tS.kittens = nil\n";
    s += "\tS.moving = nil\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"gone\")\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" family gone from the spot, \" .. n .. \" taken away\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchSeek(id, q, pp)\n";
    s += "\tif q.spot == nil then return end\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tlocal S = " + g + ".seek[id]\n";
    s += "\tif S == nil then\n";
    s += "\t\tS = { points = {}, leg = 1, calledAt = 0 }\n";
    s += "\t\tfor _, pt in ipairs(q.path or {}) do S.points[#S.points + 1] = { x = pt[1], y = pt[2], z = pt[3] } end\n";
    s += "\t\tS.points[#S.points + 1] = { x = q.spot[1], y = q.spot[2], z = q.spot[3] }\n";
    // Found already (a load, or the watch armed again): the family lies at the spot.
    s += "\t\tif f.seen then S.leg = #S.points; S.settled = true end\n";
    s += "\t\t" + g + ".seek[id] = S\n";
    s += "\tend\n";
    s += "\tlocal last = #S.points\n";
    s += "\tlocal now = " + g + ".Now()\n";
    // Handed in: the family lies where it is (not made again after a load; the giver is
    // fetching them) until seekLeaveHour of the next game day, and goes then, once Henry is
    // out of hearing of the spot (bugs.txt 9 Nov 2026). A store from before the clock
    // (no doneAt) has them go at once.
    s += "\tif f.done then\n";
    s += "\t\tif f.gone then return end\n";
    s += "\t\tlocal due = true\n";
    s += "\t\tif f.doneAt ~= nil and f.doneHour ~= nil then\n";
    s += "\t\t\tlocal wt = " + g + ".WorldTime()\n";
    s += "\t\t\tlocal leaveAt = f.doneAt + (24 - f.doneHour + " + g + ".seekLeaveHour) * 3600\n";
    s += "\t\t\tdue = wt ~= nil and wt >= leaveAt\n";
    s += "\t\tend\n";
    s += "\t\tlocal d = math.sqrt((pp.x - q.spot[1]) ^ 2 + (pp.y - q.spot[2]) ^ 2)\n";
    s += "\t\tif due and d > " + g + ".seekCallMetres then " + g + ".SeekLeave(id, S) end\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // The search mark not laid when the first holder was asked (LaySearchMark failed, or a
    // load wiped it): tried again while Henry is within keepsakeMetres of the pin.
    s += "\tif f.searching and not f.markLaid and q.searchMark ~= nil then\n";
    s += "\t\tlocal pin = " + g + ".SearchPin(q)\n";
    s += "\t\tlocal dm = math.sqrt((pp.x - pin[1]) ^ 2 + (pp.y - pin[2]) ^ 2)\n";
    s += "\t\tif dm <= " + g + ".keepsakeMetres then " + g + ".LaySearchMark(id, \"near\") end\n";
    s += "\tend\n";
    // A spawned entity swept by a load: made again where she was, when Henry is near enough
    // to hear her. Before the first spawn the same test is the spawn.
    s += "\tlocal standing = nil\n";
    s += "\tif S.cat ~= nil then pcall(function() standing = System.GetEntityByName(\"mn_seek_\" .. id) end) end\n";
    s += "\tif standing == nil then\n";
    s += "\t\tS.cat = nil\n";
    s += "\t\tS.kittens = nil\n";
    s += "\t\tS.moving = nil\n";
    s += "\t\tlocal at = S.points[S.leg]\n";
    s += "\t\tlocal d = math.sqrt((pp.x - at.x) ^ 2 + (pp.y - at.y) ^ 2)\n";
    s += "\t\tif d > " + g + ".seekCallMetres then return end\n";
    s += "\t\tlocal z = " + g + ".Ground(at.x, at.y, at.z)\n";
    s += "\t\tif S.settled then z = z + (q.lift or 0) end\n";
    s += "\t\tlocal face = " + g + ".SeekFace(at, pp)\n";
    s += "\t\tS.cat = " + g + ".SeekAnimal(\"mn_seek_\" .. id, " + g + ".seekCat, at.x, at.y, z, face, 1.0,\n";
    s += "\t\t\tS.settled and \"relaxed_idle_lying\" or \"relaxed_idle_sitting\")\n";
    s += "\t\tif S.cat == nil then return end\n";
    s += "\t\tif S.settled then S.kittens = " + g + ".SeekLitter(id, { x = at.x, y = at.y, z = z - (q.lift or 0) }, face, q.lift) end\n";
    s += "\t\tS.calledAt = now - " + g + ".seekCallSeconds + 1\n";
    s += "\t\tS.arrivedAt = now\n";
    s += "\t\tS.calledHere = false\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" \" .. tostring(q.thing) .. \" made at point \" .. S.leg .. \" of \" .. last\n";
    s += "\t\t\t.. \" \" .. string.format(\"%.1f,%.1f,%.1f\", at.x, at.y, z) .. \" with Henry at \" .. string.format(\"%.1f\", d) .. \"m\"\n";
    s += "\t\t\t.. (S.settled and \", with the litter\" or \"\"))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // On her way between points: her legs are the stride chain's (SeekStride), armed again
    // here if a load or an error dropped it; the watch keeps its quick tick meanwhile, and
    // sets her down itself if the strides have somehow let the leg run out.
    s += "\tif S.moving ~= nil then\n";
    s += "\t\tlocal m = S.moving\n";
    s += "\t\tlocal t = m.len > 0 and (now - m.at) * " + g + ".seekSpeed / m.len or 1\n";
    s += "\t\tif t >= 1 then\n";
    s += "\t\t\t" + g + ".SeekArrive(id, S)\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".SeekStrideArm()\n";
    s += "\t\t\t" + g + ".watchQuick = true\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal at = S.points[S.leg]\n";
    s += "\tlocal d = math.sqrt((pp.x - at.x) ^ 2 + (pp.y - at.y) ^ 2)\n";
    // At the end of the path: the find, once, when Henry stands over them.
    s += "\tif S.settled then\n";
    s += "\t\tif not f.seen and d <= " + g + ".seekFoundMetres then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" \" .. tostring(q.thing) .. \" found at \" .. string.format(\"%.1f\", d) .. \"m\")\n";
    s += "\t\t\tpcall(" + g + ".StateQuest, id, \"seen\")\n";
    s += "\t\t\t" + g + ".Token(q)\n";
    s += "\t\t\t" + g + ".SeekAside(id, q, q.discovered, \"discovered\")\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // Sitting and calling: on to the next point when he is close, else a call now and then
    // while he is within hearing, and a quick tick while he is near enough to close in.
    s += "\tlocal sat = now - (S.arrivedAt or 0) >= " + g + ".seekDwellSeconds and (q.cue == nil or S.calledHere)\n";
    s += "\tif d <= " + g + ".seekNearMetres and sat then\n";
    s += "\t\tlocal to = S.points[S.leg + 1]\n";
    s += "\t\tlocal len = math.sqrt((to.x - at.x) ^ 2 + (to.y - at.y) ^ 2)\n";
    s += "\t\tS.moving = { from = { x = at.x, y = at.y, z = " + g + ".Ground(at.x, at.y, at.z) }, to = to, at = now, len = len }\n";
    s += "\t\tS.leg = S.leg + 1\n";
    s += "\t\t" + g + ".SeekPose(S.cat, \"relaxed_idle_gallop\", " + g + ".SeekFace(at, to))\n";
    s += "\t\t" + g + ".SeekStrideArm()\n";
    s += "\t\t" + g + ".watchQuick = true\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" \" .. tostring(q.thing) .. \" moves off to point \" .. S.leg .. \" of \" .. last .. \", \" .. string.format(\"%.1f\", len) .. \"m\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // The sighting (q.spotted): she sits at a point within seekSpotMetres, before his eyes.
    s += "\tif q.spotted ~= nil and not f.spotted and not S.spotted and d <= " + g + ".seekSpotMetres then\n";
    s += "\t\tlocal shown, why = " + g + ".SeekInView(S.cat, pp)\n";
    s += "\t\tif shown then\n";
    s += "\t\t\tS.spotted = true\n";
    s += "\t\t\tpcall(" + g + ".StateQuest, id, \"spotted\")\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" \" .. tostring(q.thing) .. \" spotted at point \" .. S.leg .. \" with Henry at \" .. string.format(\"%.1f\", d) .. \"m\")\n";
    s += "\t\t\t" + g + ".SeekAside(id, q, q.spotted, \"spotted\")\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif d <= " + g + ".seekCallMetres and q.cue ~= nil and now - S.calledAt >= " + g + ".seekCallSeconds then\n";
    s += "\t\tS.calledAt = now\n";
    s += "\t\tS.calledHere = true\n";
    s += "\t\tlocal played = " + g + ".Sound(" + g + ".SeekVoice(id, S, at, pp), q.cue)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" \" .. tostring(q.thing) .. \" calls (\" .. tostring(q.cue) .. \") at point \" .. S.leg .. \" with Henry at \" .. string.format(\"%.1f\", d) .. \"m\" .. (played and \"\" or \", not played\"))\n";
    s += "\tend\n";
    s += "\tif d <= 3 * " + g + ".seekNearMetres then " + g + ".watchQuick = true end\n";
    s += "end\n";
    s += "\n";
    // A return's grave: see WatchSpot.
    s += "function " + g + ".WatchGrave(id, q, pp, f, d, have)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tif d <= " + g + ".coughMetres then\n";
    s += "\t\tif " + g + ".windAt[id] == nil then\n";
    s += "\t\t\t" + g + ".windAt[id] = now\n";
    s += "\t\t\tlocal ent = " + g + ".SpotEntity(\"moonshine_wind_\" .. id, q.spot[1], q.spot[2], q.spot[3] + 1)\n";
    s += "\t\t\t" + g + ".Sound(ent, " + g + ".windSound)\n";
    s += "\t\t\tif not f.near then pcall(" + g + ".StateQuest, id, \"near\") end\n";
    s += "\t\tend\n";
    s += "\t\tif now - " + g + ".coughAt >= " + g + ".coughSeconds then\n";
    s += "\t\t\t" + g + ".coughAt = now\n";
    s += "\t\t\t" + g + ".Sound(p, " + g + ".coughSound)\n";
    s += "\t\tend\n";
    s += "\telseif d > 2 * " + g + ".coughMetres then\n";
    s += "\t\t" + g + ".windAt[id] = nil\n";
    s += "\tend\n";
    // The robbing: the level's own pieces, counted in Henry's pocket only while he is at the
    // grave, against what he came with.
    s += "\tif q.loot ~= nil then\n";
    s += "\t\tif d <= " + g + ".lootMetres then\n";
    s += "\t\t\tlocal n = 0\n";
    s += "\t\t\tfor _, class in ipairs(q.loot) do n = n + " + g + ".Count(p, class) end\n";
    s += "\t\t\tlocal was = " + g + ".lootSeen[id]\n";
    s += "\t\t\tif was ~= nil and n > was and not f.looted then " + g + ".Looted(id, q) end\n";
    s += "\t\t\t" + g + ".lootSeen[id] = n\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".lootSeen[id] = nil\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // The curse: laid on the way out, lifted by the clock.
    s += "\tif f.cursed then\n";
    s += "\t\tif f.cursedAt ~= nil and " + g + ".WorldTime() - f.cursedAt >= " + g + ".curseHours * 3600 then\n";
    s += "\t\t\t" + g + ".Cure(id, \"two days are gone\")\n";
    s += "\t\tend\n";
    s += "\telseif not f.cured and f.near and d > " + g + ".curseMetres and (f.looted or (have > 0 and not f.left)) then\n";
    s += "\t\t" + g + ".Curse(id, f.looted and \"the grave robbed\" or \"the goods carried off\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Looted(id, q)\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" grave robbed\")\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"looted\")\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tpcall(function() Particle.SpawnEffect(" + g + ".dustEffect, { x = q.spot[1], y = q.spot[2], z = q.spot[3] }, { x = 0, y = 0, z = 1 }, 1.0) end)\n";
    s += "\tlocal ent = " + g + ".SpotEntity(\"moonshine_bats_\" .. id, q.spot[1], q.spot[2], q.spot[3] + 1.5)\n";
    s += "\tif ent ~= nil then\n";
    s += "\t\tpcall(function() ent:LoadParticleEffect(1, " + g + ".batsEffect, { SpeedScale = 1.5 }) end)\n";
    s += "\t\t" + g + ".Sound(ent, " + g + ".batsSound)\n";
    s += "\tend\n";
    s += "\t" + g + ".Sound(p, " + g + ".coughSound)\n";
    s += "\t" + g + ".coughAt = " + g + ".Now()\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Curse(id, why)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal ok, inst = pcall(function() return p.soul:AddBuff(" + g + ".curseBuff) end)\n";
    s += "\tif ok then " + g + ".curseInst = inst end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" cursed, \" .. why .. (ok and \"\" or (\" (buff raised \" .. tostring(inst) .. \")\")))\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"cursed\")\n";
    s += "\t" + g + ".Sound(p, " + g + ".coughSound)\n";
    s += "\t" + g + ".Hud(\"Something has come out of that place with you.\", 5)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Cure(id, why)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif " + g + ".curseInst ~= nil then pcall(function() p.soul:RemoveBuff(" + g + ".curseInst) end) end\n";
    s += "\t" + g + ".curseInst = nil\n";
    s += "\tpcall(function() p.soul:RemoveAllBuffsByGuid(" + g + ".curseBuff) end)\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" curse lifted, \" .. why)\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"cured\")\n";
    s += "end\n";
    s += "\n";
    // A mind: the one looked in on dead (the errand ends there), and the due global fresh
    // as the game's clock moves, so the target's menu offers the visit when it is time.
    s += "function " + g + ".WatchMind(id, q)\n";
    s += "\tlocal dead = false\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal e = System.GetEntityByName(q.target)\n";
    s += "\t\tif e.actor ~= nil then dead = e.actor:IsDead() end\n";
    s += "\tend)\n";
    s += "\tif dead then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" target \" .. q.target .. \" dead\")\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"target_dead\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal due = " + g + ".MindDue(id) and 1 or 0\n";
    s += "\tif " + g + ".mindDue == nil then " + g + ".mindDue = {} end\n";
    s += "\tif " + g + ".mindDue[id] ~= due then\n";
    s += "\t\t" + g + ".mindDue[id] = due\n";
    s += "\t\tpcall(function() Variables.SetGlobal(q.dueVar, due) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" visit \" .. (due == 1 and \"due\" or \"not yet due\"))\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // An ask: only the one who knows dead (the truth goes with them, and the errand ends
    // in the giver's dead_reply). Knocking them down is not asking, so nothing else is
    // watched; the telling is the menu's own handover.
    s += g + ".inspectNear = {}\n";
    s += g + ".aliceNudged = {}\n";
    s += g + ".clueLookState = {}\n";
    s += g + ".scrapeDecalsSpawned = {}\n";
    s += g + ".chalkDecalsSpawned = {}\n";
    s += "\n";
    // Reusable Phase 1 quest primitives:
    // 1. PlaceHiddenMarker / HideMarkerEntities / ClearHiddenMarker: places an ItemOnGroundAsset
    //    marker item so KCD2 draws the golden quest marker while hiding its mesh (nodraw, 0.01 scale,
    //    no pick-up action).
    s += "function " + g + ".HideMarkerEntities(pos, needle)\n";
    s += "\tif pos == nil or needle == nil then return end\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal near = System.GetEntitiesInSphere({ x = pos[1], y = pos[2], z = pos[3] }, 4.5) or {}\n";
    s += "\t\tfor _, e in ipairs(near) do\n";
    s += "\t\t\tlocal nm = e.GetName ~= nil and string.lower(tostring(e:GetName())) or \"\"\n";
    s += "\t\t\tif string.find(nm, needle, 1, true) ~= nil then\n";
    s += "\t\t\t\tif e.SetMaterial ~= nil then pcall(function() e:SetMaterial(\"materials/special/nodraw\") end) end\n";
    s += "\t\t\t\tif e.SetScale ~= nil then pcall(function() e:SetScale(0.01) end) end\n";
    s += "\t\t\t\tif e.Hide ~= nil then pcall(function() e:Hide(1) end) end\n";
    s += "\t\t\t\te.GetActions = function() return {} end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".ClearHiddenMarker(pos, needle)\n";
    s += "\tif pos == nil or needle == nil then return end\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal near = System.GetEntitiesInSphere({ x = pos[1], y = pos[2], z = pos[3] }, 4.5) or {}\n";
    s += "\t\tfor _, e in ipairs(near) do\n";
    s += "\t\t\tlocal nm = e.GetName ~= nil and string.lower(tostring(e:GetName())) or \"\"\n";
    s += "\t\t\tif string.find(nm, needle, 1, true) ~= nil then\n";
    s += "\t\t\t\tpcall(function() System.RemoveEntity(e.id) end)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".PlaceHiddenMarker(id, tag, cls, pos, needle)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p == nil or cls == nil or cls == \"\" or pos == nil then return false end\n";
    s += "\tlocal spot = " + g + ".SpotEntity(\"mn_mark_\" .. tag .. \"_\" .. id, pos[1], pos[2], pos[3])\n";
    s += "\tif spot == nil then return false end\n";
    s += "\tlocal ok = pcall(function()\n";
    s += "\t\tif " + g + ".Count(p, cls) <= 0 then p.inventory:CreateItem(cls, 100, 1) end\n";
    s += "\t\tlocal wuid = p.inventory:FindItem(cls)\n";
    s += "\t\tif wuid ~= nil then p.human:PlaceItem(wuid, spot.id, false) end\n";
    s += "\tend)\n";
    s += "\tif ok and needle ~= nil then " + g + ".HideMarkerEntities(pos, needle) end\n";
    s += "\treturn ok\n";
    s += "end\n";
    s += "\n";
    // 2. SpawnClueTrigger: native KCD2 InteractionTrigger at default scale & ground/knee height,
    //    overriding ONLY ReportUse (never GetActions), proven in poi_probe3.lua (behaviors.md §10.2).
    s += "function " + g + ".SpawnClueTrigger(name, pos, hintKey, dist, onUse)\n";
    s += "\tif System.GetEntityByName(name) ~= nil then return System.GetEntityByName(name) end\n";
    s += "\tlocal gz = " + g + ".Ground(pos[1], pos[2], pos[3])\n";
    s += "\tlocal tz = math.min(pos[3], gz + 0.35)\n";
    s += "\tlocal ok, trig = pcall(System.SpawnEntity, {\n";
    s += "\t\tclass = \"InteractionTrigger\",\n";
    s += "\t\tname = name,\n";
    s += "\t\tposition = { x = pos[1], y = pos[2], z = tz },\n";
    s += "\t\torientation = { x = 0, y = 1, z = 0 },\n";
    s += "\t\tproperties = {\n";
    s += "\t\t\tbQuestSystemTrigger = false,\n";
    s += "\t\t\tClick = { bIsActive = true, UseMessage = hintKey, fActiveDistance = dist or 3.5 },\n";
    s += "\t\t\tHold = { bIsActive = false },\n";
    s += "\t\t},\n";
    s += "\t})\n";
    s += "\tif ok and trig ~= nil then\n";
    s += "\t\ttrig.ReportUse = function(self, user, items, action)\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tif action == self.Properties.Click then self.interactionTrigger:SetPressed()\n";
    s += "\t\t\t\telse self.interactionTrigger:SetHeld() end\n";
    s += "\t\t\tend)\n";
    s += "\t\t\tlocal keep = onUse ~= nil and onUse(self, user) or false\n";
    s += "\t\t\tif not keep then\n";
    s += "\t\t\t\tpcall(function() self:SetAvailable(false) end)\n";
    s += "\t\t\t\tpcall(function() System.RemoveEntity(self.id) end)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\treturn trig\n";
    s += "\tend\n";
    s += "\treturn nil\n";
    s += "end\n";
    s += "\n";
    // 3. NpcSummonAndWalk: reliably teleports a potentially distant/scheduled/additive NPC,
    //    unhides/activates it, pins/settles for settleMs before sending NpcWalkTo (speed="Walk"),
    //    verifies NpcOrderState pull with retries, and if an additive NPC's BT refuses NpcWalkTo,
    //    places it at destPos (facing Henry) and pins it against scheduler snap-back for 15s.
    s += "function " + g + ".NpcSummonAndWalk(npcName, spawnPos, destPos, opts)\n";
    s += "\topts = opts or {}\n";
    s += "\tlocal settleMs = opts.settleMs or 700\n";
    s += "\tlocal spVec = { x = spawnPos[1] or spawnPos.x, y = spawnPos[2] or spawnPos.y, z = spawnPos[3] or spawnPos.z }\n";
    s += "\tlocal dstVec = { x = destPos[1] or destPos.x, y = destPos[2] or destPos.y, z = destPos[3] or destPos.z }\n";
    s += "\tlocal function placeAt(vec, tag)\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal e = System.GetEntityByName(npcName)\n";
    s += "\t\t\tif e ~= nil and e.SetWorldPos ~= nil then\n";
    s += "\t\t\t\tlocal before = e.GetWorldPos ~= nil and e:GetWorldPos() or nil\n";
    s += "\t\t\t\tlocal wasHidden = e.IsHidden ~= nil and e:IsHidden() or false\n";
    s += "\t\t\t\tif e.Hide ~= nil then pcall(function() e:Hide(0) end) end\n";
    s += "\t\t\t\tif e.Activate ~= nil then pcall(function() e:Activate(1) end) end\n";
    s += "\t\t\t\te:SetWorldPos(vec)\n";
    s += "\t\t\t\t" + g + ".Log(string.format(\"BRIDGE summon(%s) %s hidden=%s from %.1f,%.1f,%.1f -> %.1f,%.1f,%.1f\",\n";
    s += "\t\t\t\t\ttag, npcName, tostring(wasHidden),\n";
    s += "\t\t\t\t\tbefore and before.x or 0, before and before.y or 0, before and before.z or 0, vec.x, vec.y, vec.z))\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE summon \" .. tostring(npcName) .. \" entity nil\")\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tlocal function holdPin(vec, checks)\n";
    s += "\t\tif checks <= 0 then return end\n";
    s += "\t\tpcall(function() Script.SetTimer(1000, function()\n";
    s += "\t\t\tlocal e = System.GetEntityByName(npcName)\n";
    s += "\t\t\tlocal ep = e and e.GetWorldPos and e:GetWorldPos() or nil\n";
    s += "\t\t\tif ep ~= nil and math.sqrt((ep.x - vec.x)^2 + (ep.y - vec.y)^2) > 4.0 then\n";
    s += "\t\t\t\tplaceAt(vec, \"hold\")\n";
    s += "\t\t\tend\n";
    s += "\t\t\tholdPin(vec, checks - 1)\n";
    s += "\t\tend) end)\n";
    s += "\tend\n";
    s += "\tplaceAt(spVec, \"init\")\n";
    s += "\tlocal attempts = 0\n";
    s += "\tlocal function issue()\n";
    s += "\t\tattempts = attempts + 1\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal e = System.GetEntityByName(npcName)\n";
    s += "\t\t\tlocal ep = e and e.GetWorldPos and e:GetWorldPos() or nil\n";
    s += "\t\t\tif ep ~= nil and math.sqrt((ep.x - spVec.x)^2 + (ep.y - spVec.y)^2) > 5.0 then\n";
    s += "\t\t\t\tplaceAt(spVec, \"repin\" .. attempts)\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\t\tlocal ok, err = pcall(function()\n";
    s += "\t\t\treturn " + g + ".NpcWalkTo(npcName, dstVec, { speed = \"Walk\", stopDist = opts.stopDist or 1.2, ground = false })\n";
    s += "\t\tend)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE summon walk #\" .. attempts .. \" \" .. npcName .. \" -> \" .. tostring(ok) .. \" \" .. tostring(err))\n";
    s += "\t\tif opts.onIssue ~= nil then pcall(opts.onIssue, spVec) end\n";
    s += "\t\tpcall(function() Script.SetTimer(1200, function()\n";
    s += "\t\t\tlocal st = " + g + ".NpcOrderState ~= nil and " + g + ".NpcOrderState(npcName) or nil\n";
    s += "\t\t\tlocal status = st and st.status or \"none\"\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE summon check #\" .. attempts .. \" \" .. npcName .. \" status=\" .. tostring(status))\n";
    s += "\t\t\tif status == \"queued\" or status == \"move_failed\" then\n";
    s += "\t\t\t\tif attempts < 2 then\n";
    s += "\t\t\t\t\tissue()\n";
    s += "\t\t\t\telse\n";
    s += "\t\t\t\t\t-- Additive/hibernated NPC refused BT walk; place directly at destPos & hold pin\n";
    s += "\t\t\t\t\tplaceAt(dstVec, \"direct\")\n";
    s += "\t\t\t\t\tholdPin(dstVec, 15)\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend) end)\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(settleMs, issue) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".ClueLookSet(id, q, want)\n";
    s += "\tif " + g + ".clueLookState[id] == want then return end\n";
    s += "\t" + g + ".clueLookState[id] = want\n";
    s += "\tif want == 1 and q.look1On ~= nil then " + g + ".Token(q, q.look1On)\n";
    s += "\telseif want == 2 and q.look2On ~= nil then " + g + ".Token(q, q.look2On)\n";
    s += "\telseif want == 0 and q.lookOff ~= nil then " + g + ".Token(q, q.lookOff) end\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".InspectClue(id, which)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tlocal ins = q and q.inspect or nil\n";
    s += "\tif ins == nil then return end\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif f.inspected or f.done then " + g + ".ClueLookSet(id, q, 0); " + g + ".SpotDisarm(id); return end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tlocal pt = (which == 2 and ins.pos2 ~= nil) and ins.pos2 or ins.pos\n";
    s += "\tif p ~= nil and pt ~= nil then\n";
    s += "\t\t" + g + ".LookAtPoint(p, { x = pt[1], y = pt[2], z = pt[3] })\n";
    s += "\tend\n";
    s += "\tlocal metTarget = (((" + g + ".state or {}).souls or {})[q.target] ~= nil)\n";
    s += "\tif which == 1 and not f.inspected1 then\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"inspected1\")\n";
    s += "\t\tf = " + g + ".state.quests[id] or {}\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" inspect clue 1 examined met=\" .. tostring(metTarget))\n";
    s += "\t\tlocal rt = System.GetEntityByName(\"mn_inspect_ribbon_trig_\" .. id)\n";
    s += "\t\tif rt ~= nil then pcall(function() System.RemoveEntity(rt.id) end) end\n";
    s += "\t\tif ins.pos2 ~= nil and not f.inspected2 then\n";
    s += "\t\t\t" + g + ".SayAside(id, metTarget and \"inspected1\" or \"ribbon_unmet\")\n";
    s += "\t\tend\n";
    s += "\telseif which == 2 and not f.inspected2 then\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"inspected2\")\n";
    s += "\t\tf = " + g + ".state.quests[id] or {}\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" inspect clue 2 examined met=\" .. tostring(metTarget))\n";
    s += "\t\tlocal st2 = System.GetEntityByName(\"mn_inspect_scrape_trig_\" .. id)\n";
    s += "\t\tif st2 ~= nil then pcall(function() System.RemoveEntity(st2.id) end) end\n";
    s += "\t\tif not f.inspected1 then\n";
    s += "\t\t\t" + g + ".SayAside(id, \"inspected2\")\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".ClueLookSet(id, q, 0)\n";
    s += "\tlocal both = f.inspected1 and (ins.pos2 == nil or f.inspected2)\n";
    s += "\tif both then\n";
    s += "\t\t" + g + ".SpotDisarm(id)\n";
    s += "\t\t" + g + ".ClearHiddenMarker(ins.pos, \"moonshine_red_scrap\")\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" all inspect clues examined met=\" .. tostring(metTarget))\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"inspected\")\n";
    s += "\t\tpcall(" + g + ".QuestFlags)\n";
    s += "\t\tif q.inspectToken ~= nil then " + g + ".Token(q, q.inspectToken) end\n";
    s += "\t\t" + g + ".SayAside(id, metTarget and \"inspected\" or \"all_clues_unmet\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // LB / LAlt "Look at <clue>" ONLY turns Henry's gaze (with vertical pitch) toward the clue
    // as a hint to walk closer and press A/E "Examine" — it does NOT complete the clue!
    s += "function " + g + ".InspectTrigger(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tlocal ins = q and q.inspect or nil\n";
    s += "\tif ins == nil then return end\n";
    s += "\tlocal which = " + g + ".inspectNear[id] or 1\n";
    s += "\tlocal pt = (which == 2 and ins.pos2 ~= nil) and ins.pos2 or { 3056.90, 748.05, 56.05 }\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p ~= nil and pt ~= nil then\n";
    s += "\t\t" + g + ".LookAtPoint(p, { x = pt[1], y = pt[2], z = pt[3] })\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" Look at clue \" .. tostring(which) .. \" (camera hint only)\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchInspectProps(id, q, pp)\n";
    s += "\tlocal ins = q.inspect\n";
    s += "\tif ins == nil or ins.pos == nil or pp == nil then return end\n";
    s += "\tlocal d1 = math.sqrt((pp.x - ins.pos[1]) ^ 2 + (pp.y - ins.pos[2]) ^ 2)\n";
    s += "\tlocal d2 = ins.pos2 ~= nil and math.sqrt((pp.x - ins.pos2[1]) ^ 2 + (pp.y - ins.pos2[2]) ^ 2) or 999\n";
    s += "\t-- Single visible torn dark-red cloth scrap color-matched to Alice's dress (always present in the world; non-interactive until quest accepted)\n";
    s += "\tlocal clothKey = \"cloth_\" .. id\n";
    s += "\tif d1 <= 22 and not " + g + ".scrapeDecalsSpawned[clothKey] then\n";
    s += "\t\t" + g + ".scrapeDecalsSpawned[clothKey] = true\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal old = System.GetEntityByName(\"mn_inspect_cloth_\" .. id)\n";
    s += "\t\t\tif old ~= nil then System.RemoveEntity(old.id) end\n";
    s += "\t\tend)\n";
    s += "\t\t" + g + ".bonePropSeq = (" + g + ".bonePropSeq or 0) + 1\n";
    s += "\t\tlocal cname = \"mn_inspect_cloth_\" .. id .. \"_\" .. tostring(" + g + ".bonePropSeq)\n";
    s += "\t\tlocal sok, cloth = pcall(System.SpawnEntity, { class = \"BasicEntity\", name = cname,\n";
    s += "\t\t\tposition = { x = 3056.90, y = 748.05, z = 56.05 },\n";
    s += "\t\t\torientation = { x = 1, y = 0, z = 0 },\n";
    s += "\t\t\tscale = { x = 0.90, y = 0.90, z = 0.90 },\n";
    s += "\t\t\tproperties = { object_Model = \"Objects/quest_items/torn_cloth/torn_cloth_wb.cgf\",\n";
    s += "\t\t\t\tPhysics = { bPhysicalize = false, bRigidBody = false, bPushableByPlayers = false } } })\n";
    s += "\t\tif sok and cloth ~= nil then\n";
    s += "\t\t\t" + g + ".scrapeDecalsSpawned[clothKey .. \"_name\"] = cname\n";
    s += "\t\t\tlocal function applyRed()\n";
    s += "\t\t\t\tpcall(function()\n";
    s += "\t\t\t\t\tlocal ce = System.GetEntityByName(cname)\n";
    s += "\t\t\t\t\tif ce ~= nil then\n";
    s += "\t\t\t\t\t\tce:SetAngles({ x = 0.05, y = 0.08, z = 0.55 })\n";
    s += "\t\t\t\t\t\tce:SetMaterial(\"Objects/quest_items/torn_cloth/torn_cloth_alice_red\")\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend)\n";
    s += "\t\t\tend\n";
    s += "\t\t\tapplyRed()\n";
    s += "\t\t\tpcall(function() Script.SetTimer(500, applyRed) end)\n";
    s += "\t\t\tpcall(function() Script.SetTimer(1500, applyRed) end)\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" inspect dark red torn cloth spawned=\" .. tostring(sok and cloth ~= nil))\n";
    s += "\tend\n";
    s += "\tif d1 <= 20 and " + g + ".scrapeDecalsSpawned[clothKey .. \"_name\"] ~= nil then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal ce = System.GetEntityByName(" + g + ".scrapeDecalsSpawned[clothKey .. \"_name\"])\n";
    s += "\t\t\tif ce ~= nil then\n";
    s += "\t\t\t\tlocal mat = ce.GetMaterial ~= nil and string.lower(tostring(ce:GetMaterial())) or \"\"\n";
    s += "\t\t\t\tif string.find(mat, \"torn_cloth_alice_red\", 1, true) == nil then\n";
    s += "\t\t\t\t\tce:SetMaterial(\"Objects/quest_items/torn_cloth/torn_cloth_alice_red\")\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\t-- Deferred wall scrape decals (always present on the wall; non-interactive until quest accepted)\n";
    s += "\tif ins.pos2 ~= nil and d2 <= 40 and not " + g + ".scrapeDecalsSpawned[id] then\n";
    s += "\t\t" + g + ".scrapeDecalsSpawned[id] = true\n";
    s += "\t\tlocal cx, cy = 3057.165, 759.530\n";
    s += "\t\tlocal nrm = { x = -0.848, y = -0.530, z = 0 }\n";
    s += "\t\tlocal tx, ty = -0.530, 0.848\n";
    s += "\t\tlocal mat = \"Materials/decals/decal_leaking_black\"\n";
    s += "\t\tlocal marks = {\n";
    s += "\t\t\t{ s =  0.18, z = 62.00, sz = 0.28 }, { s =  0.18, z = 61.55, sz = 0.25 },\n";
    s += "\t\t\t{ s =  0.18, z = 62.08, sz = 0.24 }, { s =  0.18, z = 61.72, sz = 0.22 },\n";
    s += "\t\t\t{ s = -0.28, z = 61.95, sz = 0.28 }, { s = -0.28, z = 61.50, sz = 0.25 },\n";
    s += "\t\t\t{ s = -0.28, z = 62.03, sz = 0.24 }, { s = -0.28, z = 61.68, sz = 0.22 },\n";
    s += "\t\t}\n";
    s += "\t\tfor _, m in ipairs(marks) do\n";
    s += "\t\t\tpcall(Particle.CreateMatDecal, { x = cx + tx * m.s, y = cy + ty * m.s, z = m.z }, nrm, m.sz, 86400, mat, 0)\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" projected deferred ladder scrape decals on wall\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchInspect(id, q, pp)\n";
    s += "\tlocal ins = q.inspect\n";
    s += "\tif ins == nil or ins.pos == nil or pp == nil then return end\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif f.inspected or f.done then\n";
    s += "\t\t" + g + ".ClueLookSet(id, q, 0)\n";
    s += "\t\t" + g + ".SpotDisarm(id)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p == nil then return end\n";
    s += "\t" + g + ".WatchInspectProps(id, q, pp)\n";
    s += "\t-- Keep Alice accessible on the ground floor/outside during daytime (even in rain)\n";
    s += "\tif not " + g + ".aliceNudged[id] then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal hr = Calendar.GetWorldHourOfDay()\n";
    s += "\t\t\tlocal ae = System.GetEntityByName(q.target)\n";
    s += "\t\t\tlocal ap = ae and ae:GetWorldPos() or nil\n";
    s += "\t\t\tif type(hr) == \"number\" and hr >= 8.0 and hr < 19.0 and ap ~= nil and ap.z > 59.0 then\n";
    s += "\t\t\t\t" + g + ".aliceNudged[id] = true\n";
    s += "\t\t\t\tae:SetWorldPos({ x = 3066.5, y = 756.5, z = 56.5 })\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" moved \" .. q.target .. \" downstairs for daytime accessibility\")\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tlocal d1 = math.sqrt((pp.x - ins.pos[1]) ^ 2 + (pp.y - ins.pos[2]) ^ 2)\n";
    s += "\tlocal d2 = ins.pos2 ~= nil and math.sqrt((pp.x - ins.pos2[1]) ^ 2 + (pp.y - ins.pos2[2]) ^ 2) or 999\n";
    s += "\tif math.min(d1, d2) <= 45 then\n";
    s += "\t\t-- Hidden quest marker at the backyard ladder so KCD2 marks the yard (no duplicate gray cloth!)\n";
    s += "\t\tif ins.item ~= nil and ins.item ~= \"\" and not f.inspectLaid then\n";
    s += "\t\t\tif " + g + ".PlaceHiddenMarker(id, \"inspect\", ins.item, ins.pos, \"moonshine_red_scrap\") then\n";
    s += "\t\t\t\tpcall(" + g + ".StateQuest, id, \"inspectlaid\")\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" backyard hidden marker placed at \" .. tostring(ins.pos[1]) .. \",\" .. tostring(ins.pos[2]))\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".HideMarkerEntities(ins.pos, \"moonshine_red_scrap\")\n";
    s += "\t\tif not f.inspected1 then\n";
    s += "\t\t\t" + g + ".SpawnClueTrigger(\"mn_inspect_ribbon_trig_\" .. id, ins.pos, \"@ui_mn_examine_ribbon\", 3.5, function()\n";
    s += "\t\t\t\t" + g + ".InspectClue(id, 1)\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\t\tif ins.pos2 ~= nil and not f.inspected2 then\n";
    s += "\t\t\tlocal gz = " + g + ".Ground(3056.2, 758.6, 56.5)\n";
    s += "\t\t\t" + g + ".SpawnClueTrigger(\"mn_inspect_scrape_trig_\" .. id, { 3056.2, 758.6, gz + 0.3 }, \"@ui_mn_examine_ladder\", 6.5, function()\n";
    s += "\t\t\t\t" + g + ".InspectClue(id, 2)\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t-- Never show outdoor Look-at hints while Henry is indoors\n";
    s += "\tif " + g + ".Indoors(pp) == true then\n";
    s += "\t\t" + g + ".inspectNear[id] = nil\n";
    s += "\t\t" + g + ".ClueLookSet(id, q, 0)\n";
    s += "\t\t" + g + ".SpotDisarm(id)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif not f.inspected1 and d1 <= 7.0 then\n";
    s += "\t\t" + g + ".inspectNear[id] = 1\n";
    s += "\t\t" + g + ".SpotArm(id)\n";
    s += "\t\t" + g + ".ClueLookSet(id, q, 1)\n";
    s += "\telseif ins.pos2 ~= nil and not f.inspected2 and d2 <= 14.0 then\n";
    s += "\t\t" + g + ".inspectNear[id] = 2\n";
    s += "\t\t" + g + ".SpotArm(id)\n";
    s += "\t\t" + g + ".ClueLookSet(id, q, 2)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".inspectNear[id] = nil\n";
    s += "\t\t" + g + ".ClueLookSet(id, q, 0)\n";
    s += "\t\t" + g + ".SpotDisarm(id)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += g + ".stakeoutWalking = {}\n";
    s += "function " + g + ".StakeoutDenied(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil or q.stakeout == nil then return end\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif f.denied or f.caught or f.handed then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" stakeout: holder denied by day\")\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"denied\")\n";
    s += "\tpcall(" + g + ".QuestFlags)\n";
    s += "\tif q.deniedToken ~= nil then " + g + ".Token(q, q.deniedToken) end\n";
    s += "\tif q.stakeout.aside ~= nil then " + g + ".SeekAside(id, q, q.stakeout.aside, \"denied\") end\n";
    s += "\tpcall(" + g + ".WatchArm, \"denied\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".StakeoutStartWalk(id, q)\n";
    s += "\tlocal st = q.stakeout\n";
    s += "\tif st == nil or st.dest == nil then return false end\n";
    s += "\tif " + g + ".stakeoutWalking[id] then return true end\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\treturn " + g + ".NpcWalkTo(q.target, { x = st.dest[1], y = st.dest[2], z = st.dest[3] }, { moveType = \"walk\", timeout = 300 })\n";
    s += "\tend)\n";
    s += "\t" + g + ".stakeoutWalking[id] = true\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" stakeout walk started for \" .. q.target .. \" -> \" .. tostring(ok) .. \" \" .. tostring(err))\n";
    s += "\tif st.warn ~= nil then " + g + ".SeekAside(id, q, st.warn, \"follow_warn\") end\n";
    s += "\treturn ok\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".StakeoutWait(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tif q == nil or q.stakeout == nil then return end\n";
    s += "\tlocal st = q.stakeout\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tif me == nil then return end\n";
    s += "\t" + g + ".Black(true, \"stakeout wait\")\n";
    s += "\tlocal cut = " + g + ".blackSeq\n";
    s += "\tpcall(function() Script.SetTimer(8000, function()\n";
    s += "\t\tif " + g + ".blackSeq == cut then " + g + ".Black(false, \"stakeout wait limit\") end\n";
    s += "\tend) end)\n";
    s += "\tlocal targetH = st.hour or 22.75\n";
    s += "\tlocal hour, now = nil, " + g + ".WorldTime()\n";
    s += "\tpcall(function() hour = Calendar.GetWorldHourOfDay() end)\n";
    s += "\tlocal ahead = 0\n";
    s += "\tif type(hour) == \"number\" and now ~= nil then\n";
    s += "\t\tahead = (targetH - hour) % 24\n";
    s += "\t\tif ahead > 0.05 then pcall(function() Calendar.SetWorldTime(now + ahead * 3600) end) end\n";
    s += "\tend\n";
    s += "\tlocal function ready()\n";
    s += "\t\tif st.cover ~= nil then\n";
    s += "\t\t\tlocal z = " + g + ".Ground(st.cover[1], st.cover[2], st.cover[3])\n";
    s += "\t\t\tlocal to = { x = st.cover[1], y = st.cover[2], z = z }\n";
    s += "\t\t\tpcall(function() me:SetWorldPos(to) end)\n";
    s += "\t\t\tpcall(function() " + g + ".FaceFrom(me, to, { x = st.pos[1], y = st.pos[2], z = st.pos[3] }) end)\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal e = System.GetEntityByName(q.target)\n";
    s += "\t\t\tif e ~= nil and e.GetWorldPos ~= nil then\n";
    s += "\t\t\t\tlocal ep = e:GetWorldPos()\n";
    s += "\t\t\t\tif math.sqrt((ep.x - st.pos[1]) ^ 2 + (ep.y - st.pos[2]) ^ 2) > 12 then\n";
    s += "\t\t\t\t\te:SetWorldPos({ x = st.pos[1], y = st.pos[2], z = " + g + ".Ground(st.pos[1], st.pos[2], st.pos[3]) })\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\t\t" + g + ".Black(false, \"stakeout ready\")\n";
    s += "\t\t" + g + ".StakeoutStartWalk(id, q)\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s stakeout jump %.1fh -> %.2f\", id, ahead, targetH))\n";
    s += "\tpcall(function() Script.SetTimer(ahead > 0.05 and (" + g + ".carryWoundSettleMs or 2500) or 400, ready) end)\n";
    s += "end\n";
    s += "\n";
    s += g + ".doubleAlias = {}\n";
    s += g + ".npcDoubles = {}\n";
    s += "function " + g + ".SoulName(npc)\n";
    s += "\tif npc == nil then return nil end\n";
    s += "\tlocal raw = nil\n";
    s += "\tif EntityUtils ~= nil and EntityUtils.GetName ~= nil then pcall(function() raw = EntityUtils.GetName(npc) end) end\n";
    s += "\tif (raw == nil or raw == \"\") and npc.GetName ~= nil then pcall(function() raw = npc:GetName() end) end\n";
    s += "\tif raw ~= nil and " + g + ".doubleAlias[raw] ~= nil then return " + g + ".doubleAlias[raw] end\n";
    s += "\treturn raw\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".UnlockAndOpenDoor(pos, radius)\n";
    s += "\tif pos == nil or System == nil or System.GetEntitiesInSphere == nil then return nil end\n";
    s += "\tlocal found = nil\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal ents = System.GetEntitiesInSphere(pos, radius or 3.0) or {}\n";
    s += "\t\tfor _, e in ipairs(ents) do\n";
    s += "\t\t\tlocal nm = e.GetName ~= nil and string.lower(tostring(e:GetName())) or \"\"\n";
    s += "\t\t\tif string.find(nm, \"door\", 1, true) ~= nil and e.Open ~= nil then\n";
    s += "\t\t\t\tfound = e\n";
    s += "\t\t\t\tif e.Unlock ~= nil then pcall(function() e:Unlock() end) end\n";
    s += "\t\t\t\tpcall(function() e:Open(true) end)\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE unlocked & opened door \" .. tostring(e:GetName()) .. \" nDir=\" .. tostring(e.nDirection))\n";
    s += "\t\t\t\tbreak\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\treturn found\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CleanupNpcDouble(id)\n";
    s += "\tlocal rec = " + g + ".npcDoubles[id]\n";
    s += "\t" + g + ".npcDoubles[id] = nil\n";
    s += "\tlocal dname = rec ~= nil and rec.name or (\"mn_double_\" .. tostring(id))\n";
    s += "\t" + g + ".doubleAlias[dname] = nil\n";
    s += "\tif " + g + ".fleeingEntities ~= nil then " + g + ".fleeingEntities[dname] = nil end\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal e = System.GetEntityByName(dname)\n";
    s += "\t\tif e ~= nil then System.RemoveEntity(e.id) end\n";
    s += "\tend)\n";
    s += "\tlocal origName = rec ~= nil and rec.origName or ((" + g + ".quests[id] or {}).target)\n";
    s += "\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\tif origName ~= nil and origName ~= \"\" then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal orig = System.GetEntityByName(origName)\n";
    s += "\t\t\tif orig ~= nil and orig.Hide ~= nil then orig:Hide(f.andrewGone and 1 or 0) end\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tif rec ~= nil then " + g + ".Log(\"BRIDGE quest \" .. tostring(id) .. \" cleaned up double \" .. dname) end\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CleanupAllDoubles()\n";
    s += "\tlocal ids = {}\n";
    s += "\tfor id, _ in pairs(" + g + ".npcDoubles or {}) do ids[#ids + 1] = id end\n";
    s += "\tfor _, id in ipairs(ids) do " + g + ".CleanupNpcDouble(id) end\n";
    s += "\tfor id, q in pairs(" + g + ".quests or {}) do\n";
    s += "\t\tif q ~= nil and q.stakeout ~= nil and q.target ~= nil and q.target ~= \"\" then\n";
    s += "\t\t\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tlocal orig = System.GetEntityByName(q.target)\n";
    s += "\t\t\t\tif orig ~= nil and orig.Hide ~= nil then orig:Hide(f.andrewGone and 1 or 0) end\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SpawnNpcDouble(id, q, spawnPos, dirVec)\n";
    s += "\tif q == nil or q.targetGuid == nil or q.targetGuid == \"\" then return nil end\n";
    s += "\t" + g + ".CleanupNpcDouble(id)\n";
    s += "\tlocal dname = \"mn_double_\" .. tostring(id)\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal orig = System.GetEntityByName(q.target)\n";
    s += "\t\tif orig ~= nil and orig.Hide ~= nil then orig:Hide(1) end\n";
    s += "\tend)\n";
    s += "\tlocal px = spawnPos[1] or spawnPos.x\n";
    s += "\tlocal py = spawnPos[2] or spawnPos.y\n";
    s += "\tlocal pz = spawnPos[3] or spawnPos.z\n";
    s += "\tlocal ok, dbl = pcall(System.SpawnEntity, {\n";
    s += "\t\tclass = \"NPC\",\n";
    s += "\t\tname = dname,\n";
    s += "\t\tposition = { x = px, y = py, z = pz },\n";
    s += "\t\torientation = dirVec or { x = 0.85, y = -0.52, z = 0 },\n";
    s += "\t\tproperties = { guidSharedSoulId = q.targetGuid },\n";
    s += "\t})\n";
    s += "\tif not ok or dbl == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(id) .. \" SpawnNpcDouble failed: \" .. tostring(dbl))\n";
    s += "\t\t" + g + ".CleanupNpcDouble(id)\n";
    s += "\t\treturn nil\n";
    s += "\tend\n";
    s += "\t" + g + ".doubleAlias[dname] = q.target\n";
    s += "\t" + g + ".npcDoubles[id] = { name = dname, ent = dbl, origName = q.target }\n";
    s += "\tpcall(function()\n";
    s += "\t\tif dbl.soul ~= nil and dbl.soul.AddMetaRoleByName ~= nil then\n";
    s += "\t\t\tif q.holderMeta ~= nil and q.holderMeta ~= \"\" then dbl.soul:AddMetaRoleByName(q.holderMeta) end\n";
    s += "\t\t\tdbl.soul:AddMetaRoleByName(\"MOONSHINE_TALKER\")\n";
    s += "\t\tend\n";
    s += "\t\t-- Make Andrew visibly mud-caked / very dirty to match his muddy boots from the shafts\n";
    s += "\t\tif dbl.actor ~= nil and dbl.actor.AddDirt ~= nil then\n";
    s += "\t\t\tfor _ = 1, 6 do dbl.actor:AddDirt(1.0) end\n";
    s += "\t\tend\n";
    s += "\t\tif dbl.soul ~= nil and dbl.soul.SetState ~= nil then dbl.soul:SetState(\"drt\", 1.0) end\n";
    s += "\t\t-- Give him the actual cellar passage key so it can be demanded or looted if killed\n";
    s += "\t\tif dbl.inventory ~= nil and dbl.inventory.CreateItem ~= nil then\n";
    s += "\t\t\tdbl.inventory:CreateItem(\"" + std::string(kCellarKeyClass) + "\", 100, 1)\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\tpcall(" + g + ".QuestFlags)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s spawned double %s for %s (guid=%s) at %.2f,%.2f,%.2f\",\n";
    s += "\t\ttostring(id), dname, tostring(q.target), tostring(q.targetGuid), px, py, pz))\n";
    s += "\treturn dbl\n";
    s += "end\n";
    s += "\n";
    s += g + ".cellarChairPatched = {}\n";
    s += g + ".cellarDoorOpened = {}\n";
    s += g + ".cellarStepSeq = 0\n";
    s += "function " + g + ".CellarNoise(pos, triggerName)\n";
    s += "\tif pos == nil or triggerName == nil or triggerName == \"\" then return false end\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tlocal pp = me and me.GetWorldPos and me:GetWorldPos() or nil\n";
    s += "\tlocal sx, sy, sz = pos.x, pos.y, pos.z + 0.3\n";
    s += "\tif pp ~= nil then\n";
    s += "\t\tlocal dx, dy = pos.x - pp.x, pos.y - pp.y\n";
    s += "\t\tlocal d = math.sqrt(dx * dx + dy * dy)\n";
    s += "\t\tif d > 3.0 then\n";
    s += "\t\t\tlocal t = 3.0 / d\n";
    s += "\t\t\tsx, sy, sz = pp.x + dx * t, pp.y + dy * t, pp.z + 0.4\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".cellarStepSeq = (" + g + ".cellarStepSeq or 0) + 1\n";
    s += "\tlocal ent = " + g + ".SpotEntity(\"mn_cellar_snd_\" .. tostring(" + g + ".cellarStepSeq), sx, sy, sz, 0)\n";
    s += "\tlocal ok = " + g + ".Sound(ent, triggerName)\n";
    s += "\t" + g + ".Log(\"BRIDGE cellar sound \" .. tostring(triggerName) .. \" -> \" .. tostring(ok))\n";
    s += "\treturn ok\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CellarChalkLook(id)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p == nil then return end\n";
    s += "\t" + g + ".LookAtPoint(p, { x = 3063.48, y = 758.27, z = 52.49 })\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" Look at cellar Bauernzahlen chalk marks (camera hint only)\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CellarChalkInspect(id)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tlocal st = q and q.stakeout or nil\n";
    s += "\tif st == nil then return end\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif f.chalkSeen then return end\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p ~= nil then " + g + ".LookAtPoint(p, { x = 3063.48, y = 758.27, z = 52.49 }) end\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"chalk\")\n";
    s += "\tlocal trig = System.GetEntityByName(\"mn_cellar_chalk_trig_\" .. id)\n";
    s += "\tif trig ~= nil then pcall(function() System.RemoveEntity(trig.id) end) end\n";
    s += "\t" + g + ".SpotDisarm(id)\n";
    s += "\tif " + g + ".clueLookState[id] == 1 and q.chalkLookOff ~= nil then\n";
    s += "\t\t" + g + ".clueLookState[id] = 0\n";
    s += "\t\t" + g + ".Token(q, q.chalkLookOff)\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" cellar chalk marks examined\")\n";
    s += "\t" + g + ".SayAside(id, \"chalk\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CloseDoor(pos, radius)\n";
    s += "\tif pos == nil or System == nil or System.GetEntitiesInSphere == nil then return nil end\n";
    s += "\tlocal found = nil\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal ents = System.GetEntitiesInSphere(pos, radius or 3.0) or {}\n";
    s += "\t\tfor _, e in ipairs(ents) do\n";
    s += "\t\t\tlocal nm = e.GetName ~= nil and string.lower(tostring(e:GetName())) or \"\"\n";
    s += "\t\t\tif string.find(nm, \"door\", 1, true) ~= nil and (e.Close ~= nil or e.Open ~= nil) then\n";
    s += "\t\t\t\tfound = e\n";
    s += "\t\t\t\tif e.Close ~= nil then pcall(function() e:Close() end)\n";
    s += "\t\t\t\telseif e.Open ~= nil then pcall(function() e:Open(false) end) end\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE closed door \" .. tostring(e:GetName()) .. \" nDir=\" .. tostring(e.nDirection))\n";
    s += "\t\t\t\tbreak\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\treturn found\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CellarStartConfront(id, dbl)\n";
    s += "\tif dbl == nil then return end\n";
    s += "\tlocal tries = 0\n";
    s += "\tlocal reqCount = 0\n";
    s += "\tlocal cancelledOrder = false\n";
    s += "\tlocal function poll()\n";
    s += "\t\ttries = tries + 1\n";
    s += "\t\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\t\tif f.handed or f.done or tries > 26 then return end\n";
    s += "\t\tlocal cur = System.GetEntityByName(\"mn_double_\" .. tostring(id)) or dbl\n";
    s += "\t\tlocal me = " + g + ".Player()\n";
    s += "\t\tif cur == nil or me == nil then return end\n";
    s += "\t\tlocal dp = cur.GetWorldPos ~= nil and cur:GetWorldPos() or nil\n";
    s += "\t\tlocal arrived = dp ~= nil and math.sqrt((dp.x - 3059.9) ^ 2 + (dp.y - 761.5) ^ 2) <= 1.2\n";
    s += "\t\tlocal inDlg = false\n";
    s += "\t\tpcall(function() inDlg = " + g + ".InDialog() end)\n";
    s += "\t\tif reqCount > 0 and inDlg then return end\n";
    s += "\t\tif (arrived or tries >= 12) and not inDlg then\n";
    s += "\t\t\tif not cancelledOrder then\n";
    s += "\t\t\t\t-- Wait briefly for mrkev NpcOrder to complete cleanly so it never swallows RequestDialog\n";
    s += "\t\t\t\tcancelledOrder = true\n";
    s += "\t\t\t\tpcall(" + g + ".NpcOrderCancel, cur:GetName())\n";
    s += "\t\t\t\tpcall(function() Script.SetTimer(450, poll) end)\n";
    s += "\t\t\t\treturn\n";
    s += "\t\t\tend\n";
    s += "\t\t\tif reqCount < 3 then\n";
    s += "\t\t\t\treqCount = reqCount + 1\n";
    s += "\t\t\t\tlocal okR, ret = pcall(function() return cur.actor:RequestDialog(me.id, \"\", false, true, false) end)\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(id) .. \" Andrew arrival RequestDialog #\" .. tostring(reqCount) .. \" -> \" .. tostring(okR) .. \" \" .. tostring(ret))\n";
    s += "\t\t\t\tpcall(function() Script.SetTimer(950, poll) end)\n";
    s += "\t\t\t\treturn\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\treturn\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Script.SetTimer(400, poll) end)\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(1500, poll) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".GiveCellarKey(id)\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif p == nil or p.inventory == nil then return end\n";
    s += "\tlocal kcls = \"" + std::string(kCellarKeyClass) + "\"\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal dbl = System.GetEntityByName(\"mn_double_\" .. tostring(id))\n";
    s += "\t\tif dbl ~= nil and dbl.inventory ~= nil and dbl.inventory.DeleteItemOfClass ~= nil then\n";
    s += "\t\t\tdbl.inventory:DeleteItemOfClass(kcls, 1)\n";
    s += "\t\tend\n";
    s += "\t\tif " + g + ".Count(p, kcls) < 1 then\n";
    s += "\t\t\tp.inventory:CreateItem(kcls, 100, 1)\n";
    s += "\t\t\tGame.ShowItemsTransfer(kcls, 1)\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(id) .. \" transferred cellar passage key to Henry\")\n";
    s += "\tend)\n";
    s += "end\n";
    s += "\n";
    s += g + ".cellarChasing = {}\n";
    s += g + ".fleeingEntities = {}\n";
    s += "function " + g + ".CellarAndrewExit(id, mode)\n";
    s += "\tlocal tries = 0\n";
    s += "\tlocal doorVec = { x = 3059.13, y = 762.41, z = 52.5 }\n";
    s += "\tlocal outVec = { x = 3057.2, y = 763.3, z = 51.6 }\n";
    s += "\tlocal function waitClose()\n";
    s += "\t\ttries = tries + 1\n";
    s += "\t\tlocal inDlg = false\n";
    s += "\t\tpcall(function() inDlg = " + g + ".InDialog() end)\n";
    s += "\t\tif inDlg and tries < 80 then\n";
    s += "\t\t\tpcall(function() Script.SetTimer(300, waitClose) end)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tif mode == \"watch\" then\n";
    s += "\t\t\t-- Stand Henry up out of the chair immediately so he can chase Andrew down the tunnel!\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tif PlayerStateHandler ~= nil and PlayerStateHandler.ChangeUnstance ~= nil then\n";
    s += "\t\t\t\t\tPlayerStateHandler.ChangeUnstance()\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend)\n";
    s += "\t\t\t-- Andrew refuses to hang and bolts sprinting down the underground tunnel network!\n";
    s += "\t\t\tlocal dbl = System.GetEntityByName(\"mn_double_\" .. tostring(id))\n";
    s += "\t\t\tif dbl == nil then return end\n";
    s += "\t\t\t" + g + ".cellarChasing[id] = true\n";
    s += "\t\t\t-- Disable all Talk/Chat prompts on Andrew once he starts fleeing (keep body lootable if downed)\n";
    s += "\t\t\tlocal dname = dbl.GetName ~= nil and tostring(dbl:GetName()) or (\"mn_double_\" .. tostring(id))\n";
    s += "\t\t\t" + g + ".fleeingEntities[dname] = true\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tlocal q = " + g + ".quests[id]\n";
    s += "\t\t\t\tif dbl.soul ~= nil and dbl.soul.RemoveMetaRoleByName ~= nil then\n";
    s += "\t\t\t\t\tdbl.soul:RemoveMetaRoleByName(\"MOONSHINE_TALKER\")\n";
    s += "\t\t\t\t\tif q ~= nil and q.holderMeta ~= nil and q.holderMeta ~= \"\" then dbl.soul:RemoveMetaRoleByName(q.holderMeta) end\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tlocal origGA = dbl.GetActions\n";
    s += "\t\t\t\tdbl.GetActions = function(self, user, firstFast)\n";
    s += "\t\t\t\t\tlocal dead = false\n";
    s += "\t\t\t\t\tpcall(function() dead = self.actor ~= nil and (self.actor:IsDead() or self.actor:IsUnconscious()) end)\n";
    s += "\t\t\t\t\tif not dead then return {} end\n";
    s += "\t\t\t\t\treturn origGA ~= nil and origGA(self, user, firstFast) or {}\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend)\n";
    s += "\t\t\t" + g + ".UnlockAndOpenDoor(doorVec, 3.0)\n";
    s += "\t\t\tlocal fleeRoute = {\n";
    s += "\t\t\t\t{ x = 3057.4, y = 764.6, z = 50.7 },\n";
    s += "\t\t\t\t{ x = 3052.0, y = 769.5, z = 50.0 },\n";
    s += "\t\t\t\t{ x = 3042.5, y = 774.0, z = 50.0 },\n";
    s += "\t\t\t\t{ x = 3033.5, y = 776.5, z = 47.4 },\n";
    s += "\t\t\t}\n";
    s += "\t\t\tif " + g + ".NpcRoute ~= nil then\n";
    s += "\t\t\t\tpcall(function() " + g + ".NpcRoute(dbl, fleeRoute, { speed = \"Sprint\", stopDist = 1.2, ground = false }) end)\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\tpcall(function() " + g + ".NpcWalkTo(dbl, fleeRoute[4], { speed = \"Sprint\", stopDist = 1.2, ground = false }) end)\n";
    s += "\t\t\tend\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(id) .. \" Andrew bolted sprinting down the underground passage\")\n";
    s += "\t\t\tlocal ctries = 0\n";
    s += "\t\t\tlocal function watchChase()\n";
    s += "\t\t\t\tctries = ctries + 1\n";
    s += "\t\t\t\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\t\t\t\tif f.andrewGone or f.done then " + g + ".cellarChasing[id] = nil; return end\n";
    s += "\t\t\t\tlocal cur = System.GetEntityByName(\"mn_double_\" .. tostring(id))\n";
    s += "\t\t\t\tlocal me = " + g + ".Player()\n";
    s += "\t\t\t\tif cur == nil or me == nil then " + g + ".cellarChasing[id] = nil; return end\n";
    s += "\t\t\t\tlocal dead = false\n";
    s += "\t\t\t\tpcall(function() dead = cur.actor ~= nil and (cur.actor:IsDead() or cur.actor:IsUnconscious()) end)\n";
    s += "\t\t\t\tif dead then\n";
    s += "\t\t\t\t\t" + g + ".cellarChasing[id] = nil\n";
    s += "\t\t\t\t\tpcall(" + g + ".StateQuest, id, \"andrew_stopped\")\n";
    s += "\t\t\t\t\tpcall(function()\n";
    s += "\t\t\t\t\t\tlocal orig = System.GetEntityByName((" + g + ".quests[id] or {}).target or \"\")\n";
    s += "\t\t\t\t\t\tif orig ~= nil and orig.Hide ~= nil then orig:Hide(1) end\n";
    s += "\t\t\t\t\tend)\n";
    s += "\t\t\t\t\t" + g + ".SayAside(id, \"andrew_killed\")\n";
    s += "\t\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(id) .. \" Henry stopped Andrew in the tunnels (permanent)\")\n";
    s += "\t\t\t\t\treturn\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tlocal dp, mp = cur:GetWorldPos(), me:GetWorldPos()\n";
    s += "\t\t\t\tlocal dme = (dp and mp) and math.sqrt((dp.x - mp.x) ^ 2 + (dp.y - mp.y) ^ 2 + (dp.z - mp.z) ^ 2) or 0\n";
    s += "\t\t\t\tlocal ddeep = dp and math.sqrt((dp.x - 3033.5) ^ 2 + (dp.y - 776.5) ^ 2) or 99\n";
    s += "\t\t\t\tif dme >= 22.0 or (ddeep <= 3.0 and dme >= 12.0) or (ctries >= 120 and dme >= 12.0) then\n";
    s += "\t\t\t\t\t" + g + ".cellarChasing[id] = nil\n";
    s += "\t\t\t\t\tpcall(" + g + ".StateQuest, id, \"andrew_escaped\")\n";
    s += "\t\t\t\t\t" + g + ".CleanupNpcDouble(id)\n";
    s += "\t\t\t\t\t" + g + ".SayAside(id, \"andrew_escaped\")\n";
    s += "\t\t\t\t\t" + g + ".Log(string.format(\"BRIDGE quest %s Andrew vanished into the tunnels (dme=%.1fm ddeep=%.1fm)\", tostring(id), dme, ddeep))\n";
    s += "\t\t\t\t\treturn\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tpcall(function() Script.SetTimer(300, watchChase) end)\n";
    s += "\t\t\tend\n";
    s += "\t\t\tpcall(function() Script.SetTimer(400, watchChase) end)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\t-- Report or bribe: hand over the cellar key, walk Andrew back out through the door, shut it, and clean up\n";
    s += "\t\t" + g + ".GiveCellarKey(id)\n";
    s += "\t\tlocal dbl = System.GetEntityByName(\"mn_double_\" .. tostring(id))\n";
    s += "\t\tif dbl == nil then " + g + ".CleanupNpcDouble(id); return end\n";
    s += "\t\t" + g + ".UnlockAndOpenDoor(doorVec, 3.0)\n";
    s += "\t\t" + g + ".NpcWalkTo(dbl, outVec, { speed = \"Walk\", stopDist = 0.7, ground = false })\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(id) .. \" ordered Andrew double to leave cellar\")\n";
    s += "\t\tlocal wtries = 0\n";
    s += "\t\tlocal function waitOut()\n";
    s += "\t\t\twtries = wtries + 1\n";
    s += "\t\t\tlocal cur = System.GetEntityByName(\"mn_double_\" .. tostring(id))\n";
    s += "\t\t\tlocal dp = cur ~= nil and cur.GetWorldPos ~= nil and cur:GetWorldPos() or nil\n";
    s += "\t\t\tlocal left = dp == nil or math.sqrt((dp.x - outVec.x) ^ 2 + (dp.y - outVec.y) ^ 2) <= 1.2\n";
    s += "\t\t\tif left or wtries >= 16 then\n";
    s += "\t\t\t\t" + g + ".CellarNoise(doorVec, \"q_M35_door_close\")\n";
    s += "\t\t\t\t" + g + ".CloseDoor(doorVec, 3.0)\n";
    s += "\t\t\t\t" + g + ".CleanupNpcDouble(id)\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. tostring(id) .. \" Andrew left through cellar door and cleaned up\")\n";
    s += "\t\t\t\treturn\n";
    s += "\t\t\tend\n";
    s += "\t\t\tpcall(function() Script.SetTimer(350, waitOut) end)\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Script.SetTimer(700, waitOut) end)\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(400, waitClose) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CellarFade(toBlack, durationMs, why)\n";
    s += "\tlocal steps = 16\n";
    s += "\tlocal stepMs = math.max(35, math.floor((durationMs or 900) / steps))\n";
    s += "\tif toBlack then\n";
    s += "\t\t" + g + ".black = true\n";
    s += "\t\t" + g + ".blackSeq = (" + g + ".blackSeq or 0) + 1\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tif UIAction ~= nil and UIAction.ShowElement ~= nil then\n";
    s += "\t\t\t\tUIAction.ShowElement(\"MoonshineFade\", 0)\n";
    s += "\t\t\t\tUIAction.SetVariable(\"MoonshineFade\", 0, \"alpha\", 0)\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".black = false\n";
    s += "\tend\n";
    s += "\tlocal seq = " + g + ".blackSeq\n";
    s += "\tfor i = 1, steps do\n";
    s += "\t\tpcall(function() Script.SetTimer(i * stepMs, function()\n";
    s += "\t\t\tif toBlack and " + g + ".blackSeq ~= seq then return end\n";
    s += "\t\t\tlocal frac = i / steps\n";
    s += "\t\t\tlocal pct = toBlack and math.floor(frac * 100 + 0.5) or math.floor((1.0 - frac) * 100 + 0.5)\n";
    s += "\t\t\tlocal b = toBlack and (1.0 - frac) or frac\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tif UIAction ~= nil and UIAction.SetVariable ~= nil then\n";
    s += "\t\t\t\t\tUIAction.ShowElement(\"MoonshineFade\", 0)\n";
    s += "\t\t\t\t\tUIAction.SetVariable(\"MoonshineFade\", 0, \"alpha\", pct)\n";
    s += "\t\t\t\t\tif not toBlack and i == steps then UIAction.HideElement(\"MoonshineFade\", 0) end\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend)\n";
    s += "\t\t\tpcall(function() System.SetPostProcessFxParam(\"Global_User_Brightness\", b) end)\n";
    s += "\t\tend) end)\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE cellar fade \" .. (toBlack and \"out\" or \"in\") .. \" (\" .. tostring(why) .. \")\")\n";
    s += "end\n";
    s += "\n";
    s += g + ".cellarWaiting = {}\n";
    s += "function " + g + ".CellarWaitClick(id, chair)\n";
    s += "\tlocal q = " + g + ".quests[id]\n";
    s += "\tlocal st = q and q.stakeout or nil\n";
    s += "\tif st == nil then return end\n";
    s += "\tif " + g + ".cellarWaiting[id] then return end\n";
    s += "\tlocal me = " + g + ".Player()\n";
    s += "\tif me == nil then return end\n";
    s += "\tlocal hour, now = nil, " + g + ".WorldTime()\n";
    s += "\tpcall(function() hour = Calendar.GetWorldHourOfDay() end)\n";
    s += "\tlocal inWindow = type(hour) == \"number\" and (hour >= 23.75 or hour < 1.5)\n";
    s += "\t" + g + ".cellarWaiting[id] = true\n";
    s += "\tlocal dru = " + g + ".PlayerStat(me, \"dru\") or 0\n";
    s += "\tlocal wasDrunk = type(dru) == \"number\" and dru > 0.01\n";
    s += "\tlocal ahead = 0\n";
    s += "\tif not inWindow and type(hour) == \"number\" and now ~= nil then\n";
    s += "\t\tahead = (24.0 - hour) % 24\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s cellar wait triggered hour=%.2f ahead=%.2fh dru=%.3f wasDrunk=%s\", id, hour or -1, ahead, dru, tostring(wasDrunk)))\n";
    s += "\t-- 1) Smooth 1000ms pitch-black fade-out BEFORE sitting/time-skip (Global_User_Brightness alone = true RGB 0,0,0!)\n";
    s += "\t" + g + ".CellarFade(true, 1000, \"cellar wait\")\n";
    s += "\tlocal cut = " + g + ".blackSeq\n";
    s += "\tlocal waitMsg = inWindow and \"@ui_mn_wait_listening\" or \"@ui_mn_wait_evening_msg\"\n";
    s += "\tlocal doorVec = { x = 3059.13, y = 762.41, z = 52.5 }\n";
    s += "\tlocal tunnelStart = { 3052.5, 768.8, 50.0 }\n";
    s += "\tlocal doorOutside = { x = 3057.8, y = 763.3, z = 51.6 }\n";
    s += "\tlocal walkDest = { x = 3059.9, y = 761.5, z = 51.55 }\n";
    s += "\t-- Failsafe restore if anything interrupts the wait\n";
    s += "\tpcall(function() Script.SetTimer(15000, function()\n";
    s += "\t\tif " + g + ".blackSeq == cut and " + g + ".black then\n";
    s += "\t\t\t" + g + ".Black(false, \"cellar wait limit\")\n";
    s += "\t\tend\n";
    s += "\tend) end)\n";
    s += "\t-- 2) Once visibly pitch-black (1.2s): seat Henry, shut door, advance clock to midnight,\n";
    s += "\t--    and ONLY AFTER SetWorldTime returns schedule the 2.8s pitch-black hold + fade-in\n";
    s += "\t--    so SetWorldTime's ~2.5s freeze can never eat the black screen!\n";
    s += "\tlocal dbl = nil\n";
    s += "\tpcall(function() Script.SetTimer(1200, function()\n";
    s += "\t\tpcall(function() System.SetPostProcessFxParam(\"Global_User_Brightness\", 0) end)\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal link = chair ~= nil and chair.GetLinkedSmartObject ~= nil and chair:GetLinkedSmartObject() or nil\n";
    s += "\t\t\tif link ~= nil and link.smartObject ~= nil and PlayerStateHandler ~= nil and PlayerStateHandler.ChangeStance ~= nil then\n";
    s += "\t\t\t\tPlayerStateHandler.ChangeStance(link.smartObject.__this, \"sitting\")\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\t\t" + g + ".CloseDoor(doorVec, 3.0)\n";
    s += "\t\tif ahead > 0.05 and now ~= nil then\n";
    s += "\t\t\tpcall(function() Calendar.SetWorldTime(now + ahead * 3600) end)\n";
    s += "\t\tend\n";
    s += "\t\t-- Re-assert pure pitch-black right after SetWorldTime returns and show the wait banner on pure black!\n";
    s += "\t\tpcall(function() System.SetPostProcessFxParam(\"Global_User_Brightness\", 0) end)\n";
    s += "\t\tpcall(function() Game.SendInfoText(waitMsg, true, nil, 3.6) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" cellar wait pitch-black hold started (post-SetWorldTime)\")\n";
    s += "\t\tfor _, holdMs in ipairs({ 500, 1200, 2000, 2800, 3500 }) do\n";
    s += "\t\t\tpcall(function() Script.SetTimer(holdMs, function()\n";
    s += "\t\t\t\tif " + g + ".blackSeq == cut and " + g + ".black then\n";
    s += "\t\t\t\t\tpcall(function() System.SetPostProcessFxParam(\"Global_User_Brightness\", 0) end)\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend) end)\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Script.SetTimer(1200, function()\n";
    s += "\t\t\tdbl = " + g + ".SpawnNpcDouble(id, q, tunnelStart, { x = 0.72, y = -0.69, z = 0 })\n";
    s += "\t\tend) end)\n";
    s += "\t\tpcall(function() Script.SetTimer(2400, function()\n";
    s += "\t\t\t" + g + ".ClearHiddenMarker({ 3059.26, 759.08, 51.97 }, \"moonshine_chair_mark\")\n";
    s += "\t\t\tpcall(" + g + ".StateQuest, id, \"caught\")\n";
    s += "\t\t\tpcall(" + g + ".QuestFlags)\n";
    s += "\t\t\tif q.caughtToken ~= nil then " + g + ".Token(q, q.caughtToken) end\n";
    s += "\t\tend) end)\n";
    s += "\t\t-- 3) Smooth 1000ms fade-in after 4.0s of pure pitch black, while door is STILL CLOSED!\n";
    s += "\t\t--    Play 12.5s of approaching heavy boots: baked into the cellar_noises/drunk aside .ogg\n";
    s += "\t\t--    when available (Tier 1 & baked Tier 2), or via BRIDGE sfx cellar_footsteps in live Tier 2.\n";
    s += "\t\tlocal asideKey = wasDrunk and \"drunk\" or \"cellar_noises\"\n";
    s += "\t\tlocal bakedAside = " + g + ".IsBakedVoice(\"" + lua_escape(modid) + "_q_\" .. id .. \"_self_\" .. asideKey)\n";
    s += "\t\tpcall(function() Script.SetTimer(4000, function()\n";
    s += "\t\t\t" + g + ".CellarFade(false, 1000, \"cellar noises\")\n";
    s += "\t\t\tif bakedAside then\n";
    s += "\t\t\t\t" + g + ".SayAside(id, asideKey)\n";
    s += "\t\t\telseif " + g + ".appAlive then\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE sfx cellar_footsteps 12.5\")\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\t" + g + ".CellarNoise(doorVec, \"f_ge_knocking_wall\")\n";
    s += "\t\t\t\tpcall(function() Script.SetTimer(3200, function() " + g + ".CellarNoise(doorVec, \"f_ge_stone_drop\") end) end)\n";
    s += "\t\t\t\tpcall(function() Script.SetTimer(6400, function() " + g + ".CellarNoise(doorVec, \"f_ge_knocking_wall\") end) end)\n";
    s += "\t\t\tend\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" cellar stakeout unfading; awaiting 12.5s approaching footsteps\")\n";
    s += "\t\tend) end)\n";
    s += "\t\tif not bakedAside then\n";
    s += "\t\t\tpcall(function() Script.SetTimer(6800, function()\n";
    s += "\t\t\t\t" + g + ".SayAside(id, asideKey)\n";
    s += "\t\t\tend) end)\n";
    s += "\t\tend\n";
    s += "\t\t-- Start Andrew's 7m tunnel walk at +8.7s so he arrives right outside the closed door as the 12.5s footsteps crescendo\n";
    s += "\t\tpcall(function() Script.SetTimer(8700, function()\n";
    s += "\t\t\tif dbl ~= nil then\n";
    s += "\t\t\t\t" + g + ".NpcWalkTo(dbl, doorOutside, { speed = \"Walk\", stopDist = 0.6, ground = false })\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" ordered Andrew double to walk up tunnel toward closed cellar door\")\n";
    s += "\t\t\tend\n";
    s += "\t\tend) end)\n";
    s += "\t\tpcall(function() Script.SetTimer(11700, function() " + g + ".CellarNoise(doorVec, \"f_ge_stone_drop\") end) end)\n";
    s += "\t\tpcall(function() Script.SetTimer(14400, function() " + g + ".CellarNoise(doorVec, \"f_ge_brick_drag\") end) end)\n";
    s += "\t\tpcall(function() Script.SetTimer(16500, function() " + g + ".CellarNoise(doorVec, \"f_ge_door_shake\") end) end)\n";
    s += "\t\tpcall(function() Script.SetTimer(17600, function() " + g + ".CellarNoise(doorVec, \"q_M12_door_unlock\") end) end)\n";
    s += "\t\tpcall(function() Script.SetTimer(18400, function()\n";
    s += "\t\t\t" + g + ".CellarNoise(doorVec, \"q_M35_door_open\")\n";
    s += "\t\t\t" + g + ".cellarDoorOpened[id] = true\n";
    s += "\t\t\t" + g + ".UnlockAndOpenDoor(doorVec, 3.0)\n";
    s += "\t\tend) end)\n";
    s += "\t\tpcall(function() Script.SetTimer(18800, function()\n";
    s += "\t\t\t" + g + ".cellarWaiting[id] = nil\n";
    s += "\t\t\tif dbl ~= nil then\n";
    s += "\t\t\t\tpcall(function()\n";
    s += "\t\t\t\t\tlocal dp = dbl:GetWorldPos()\n";
    s += "\t\t\t\t\tif dp ~= nil and math.sqrt((dp.x - 3057.8) ^ 2 + (dp.y - 763.3) ^ 2) > 2.5 then\n";
    s += "\t\t\t\t\t\tdbl:SetWorldPos({ x = 3057.5, y = 763.3, z = 51.6 })\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend)\n";
    s += "\t\t\t\t" + g + ".stakeoutWalking[id] = true\n";
    s += "\t\t\t\t" + g + ".NpcWalkTo(dbl, walkDest, { speed = \"Walk\", stopDist = 0.7, ground = false })\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" ordered Andrew double to walk into cellar\")\n";
    s += "\t\t\t\t" + g + ".CellarStartConfront(id, dbl)\n";
    s += "\t\t\tend\n";
    s += "\t\tend) end)\n";
    s += "\tend) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".CellarPatchChair(id, q)\n";
    s += "\tlocal st = q.stakeout\n";
    s += "\tif st == nil or st.chair == nil then return end\n";
    s += "\tlocal cpos = { 3059.26, 759.08, 51.97 }\n";
    s += "\tif not " + g + ".cellarChairPatched[\"mark_\" .. id] then\n";
    s += "\t\tif " + g + ".PlaceHiddenMarker(id, \"chair\", \"" + std::string(kChairMarkClass) + "\", cpos, \"moonshine_chair_mark\") then\n";
    s += "\t\t\t" + g + ".cellarChairPatched[\"mark_\" .. id] = true\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" cellar hidden chair marker placed\")\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".HideMarkerEntities(cpos, \"moonshine_chair_mark\")\n";
    s += "\tlocal patchedReal = false\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal ents = System.GetEntitiesInSphere({ x = cpos[1], y = cpos[2], z = cpos[3] }, 2.0) or {}\n";
    s += "\t\tfor _, e in ipairs(ents) do\n";
    s += "\t\t\tlocal nm = e.GetName ~= nil and string.lower(tostring(e:GetName())) or \"\"\n";
    s += "\t\t\tif string.find(nm, \"chair\", 1, true) ~= nil and string.find(nm, \"moonshine_chair_mark\", 1, true) == nil and string.find(nm, \"mn_mark_\", 1, true) == nil then\n";
    s += "\t\t\t\tpatchedReal = true\n";
    s += "\t\t\t\tif e.GetActions ~= nil and " + g + ".cellarChairPatched[nm] ~= e then\n";
    s += "\t\t\t\t\tlocal orig = e.GetActions\n";
    s += "\t\t\t\t\te.GetActions = function(self, user, firstFast)\n";
    s += "\t\t\t\t\t\tlocal out = orig ~= nil and orig(self, user, firstFast) or {}\n";
    s += "\t\t\t\t\t\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\t\t\t\t\t\tif f.accepted and not f.caught and not f.handed and not f.done then\n";
    s += "\t\t\t\t\t\t\tlocal hr = nil\n";
    s += "\t\t\t\t\t\t\tpcall(function() hr = Calendar.GetWorldHourOfDay() end)\n";
    s += "\t\t\t\t\t\t\tlocal inWin = type(hr) == \"number\" and (hr >= 23.75 or hr < 1.5)\n";
    s += "\t\t\t\t\t\t\tlocal waitHint = inWin and \"@ui_mn_wait_noises\" or \"@ui_mn_wait_evening\"\n";
    s += "\t\t\t\t\t\t\tlocal replaced = {}\n";
    s += "\t\t\t\t\t\t\tpcall(function() AddInteractorAction(replaced, firstFast, Action():hint(waitHint):action(\"trigger_use\"):interaction(inr_scriptTrigger):enabled(true):func(function() " + g + ".CellarWaitClick(id, self) end)) end)\n";
    s += "\t\t\t\t\t\t\tif #replaced > 0 then return replaced end\n";
    s += "\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\t\treturn out\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\t\t" + g + ".cellarChairPatched[nm] = e\n";
    s += "\t\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" patched \" .. nm .. \" GetActions -> dynamic wait prompt (enabled=true)\")\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\tif not patchedReal then\n";
    s += "\t\tlocal hr = nil\n";
    s += "\t\tpcall(function() hr = Calendar.GetWorldHourOfDay() end)\n";
    s += "\t\tlocal inWin = type(hr) == \"number\" and (hr >= 23.75 or hr < 1.5)\n";
    s += "\t\t" + g + ".SpawnClueTrigger(\"mn_cellar_chair_trig_\" .. id, cpos, inWin and \"@ui_mn_wait_noises\" or \"@ui_mn_wait_evening\", 3.0, function(self)\n";
    s += "\t\t\t" + g + ".CellarWaitClick(id, self)\n";
    s += "\t\t\treturn true\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchCellarProps(id, q, pp)\n";
    s += "\tlocal st = q.stakeout\n";
    s += "\tif st == nil or st.chair == nil or pp == nil then return end\n";
    s += "\tlocal f = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\tlocal dcellar = math.sqrt((pp.x - st.dest[1]) ^ 2 + (pp.y - st.dest[2]) ^ 2)\n";
    s += "\tif dcellar > 15 or pp.z > 55.0 then return end\n";
    s += "\t-- Project medieval Bauernzahlen 150 chalk tally marks onto the stone wall (always visible; non-interactive until quest accepted)\n";
    s += "\tif st.chalkPos ~= nil and not " + g + ".chalkDecalsSpawned[id] then\n";
    s += "\t\t" + g + ".chalkDecalsSpawned[id] = true\n";
    s += "\t\tlocal lpos = { x = 3063.48, y = 758.27, z = 52.52 }\n";
    s += "\t\tlocal lnrm = { x = -0.53, y = 0.85, z = 0 }\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal ox, oy, oz = 3062.2, 759.2, 52.52\n";
    s += "\t\t\tlocal dx, dy = lpos.x - ox, lpos.y - oy\n";
    s += "\t\t\tlocal d = math.max(math.sqrt(dx * dx + dy * dy), 0.01)\n";
    s += "\t\t\tlocal hits = {}\n";
    s += "\t\t\tlocal n = Physics.RayWorldIntersection({ x = ox, y = oy, z = oz }, { x = (dx / d) * 3.5, y = (dy / d) * 3.5, z = 0 }, 1, ent_static, nil, nil, hits)\n";
    s += "\t\t\tif n and n > 0 and hits[1] ~= nil and hits[1].pos ~= nil and hits[1].normal ~= nil then\n";
    s += "\t\t\t\tlpos = hits[1].pos\n";
    s += "\t\t\t\tlnrm = hits[1].normal\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\t\tpcall(Particle.CreateMatDecal, lpos, lnrm, 0.20, 86400, \"Materials/decals/moonshine_bauernzahlen_150\", 0)\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE quest %s projected Bauernzahlen 150 chalk decal at %.2f,%.2f,%.2f nrm=%.2f,%.2f,%.2f\", id, lpos.x, lpos.y, lpos.z, lnrm.x, lnrm.y, lnrm.z))\n";
    s += "\tend\n";
    s += "\t-- Hidden lootable silver sack (3 x 50-groschen silver bars = 150 groschen) directly below the 150 tally marks (always lootable!)\n";
    s += "\tlocal sname = \"mn_cellar_silver_sack_\" .. id\n";
    s += "\tlocal sack = System.GetEntityByName(sname)\n";
    s += "\tif sack == nil then\n";
    s += "\t\tlocal okS, sEnt = pcall(System.SpawnEntity, {\n";
    s += "\t\t\tclass = \"Stash\", name = sname,\n";
    s += "\t\t\tposition = { x = 3063.59, y = 758.58, z = 51.54 },\n";
    s += "\t\t\torientation = { x = -0.82, y = 0.57, z = 0 },\n";
    s += "\t\t\tproperties = {\n";
    s += "\t\t\t\tobject_Model = \"Objects/manmade/task_specific_props/metal_industry/mining/leather_sack_silver.cgf\",\n";
    s += "\t\t\t\tsWH_AI_EntityCategory = \"Chest\", bOwnedByHome = false, bSkipAngleCheck = true,\n";
    s += "\t\t\t\tsOpenMessage = \"@ui_mn_search_sack\",\n";
    s += "\t\t\t\tsUiHeaderName = \"@ui_mn_sack_header\",\n";
    s += "\t\t\t\tLock = { bLocked = false, bCanLockPick = false, bCanUnlockWithDynamicKey = false },\n";
    s += "\t\t\t\tDatabase = { sInventoryPreset = \"inventory_empty\", nRestockPeriodDays = 0, nDestockPeriodDays = 0 },\n";
    s += "\t\t\t\tPhysics = { bPhysicalize = true, bRigidBody = false, bPushableByPlayers = false },\n";
    s += "\t\t\t},\n";
    s += "\t\t})\n";
    s += "\t\tif okS and sEnt ~= nil then\n";
    s += "\t\t\tsack = sEnt\n";
    s += "\t\t\tlocal moved = 0\n";
    s += "\t\t\tif not f.silverLaid then\n";
    s += "\t\t\t\tlocal p = " + g + ".Player()\n";
    s += "\t\t\t\tlocal okm, err = pcall(function()\n";
    s += "\t\t\t\t\tlocal inv = sack:GetInventoryToOpen()\n";
    s += "\t\t\t\t\tif inv == nil or inv == 0 then error(\"silver sack has no inventory\") end\n";
    s += "\t\t\t\t\tfor _ = 1, 3 do\n";
    s += "\t\t\t\t\t\tp.inventory:CreateItem(\"" + std::string(kSilverBarClass) + "\", 100, 1)\n";
    s += "\t\t\t\t\t\tmoved = moved + (p.inventory:MoveItemOfClass(inv, \"" + std::string(kSilverBarClass) + "\", 1, true) or 0)\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend)\n";
    s += "\t\t\t\tif not okm then " + g + ".Log(\"BRIDGE quest \" .. id .. \" silver sack fill error: \" .. tostring(err)) end\n";
    s += "\t\t\t\tpcall(" + g + ".StateQuest, id, \"silverlaid\")\n";
    s += "\t\t\tend\n";
    s += "\t\t\tlocal function onSilverInspect()\n";
    s += "\t\t\t\tlocal cf = (" + g + ".state.quests or {})[id] or {}\n";
    s += "\t\t\t\tif not cf.silverFound then\n";
    s += "\t\t\t\t\tpcall(" + g + ".StateQuest, id, \"silver\")\n";
    s += "\t\t\t\t\tpcall(" + g + ".QuestFlags)\n";
    s += "\t\t\t\t\t" + g + ".SayAside(id, \"silver_found\")\n";
    s += "\t\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" player searched hidden cellar silver sack (150g)\")\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\t\tlocal origOpen = sack.Open\n";
    s += "\t\t\tsack.Open = function(self, user, ...)\n";
    s += "\t\t\t\tonSilverInspect()\n";
    s += "\t\t\t\tif origOpen ~= nil then return origOpen(self, user, ...) end\n";
    s += "\t\t\tend\n";
    s += "\t\t\tlocal origUsed = sack.OnUsed\n";
    s += "\t\t\tsack.OnUsed = function(self, user, ...)\n";
    s += "\t\t\t\tonSilverInspect()\n";
    s += "\t\t\t\tif origUsed ~= nil then return origUsed(self, user, ...) end\n";
    s += "\t\t\tend\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" spawned hidden cellar silver sack (3x50g=150g, moved=\" .. tostring(moved) .. \") at 3063.59,758.58,51.54\")\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif not f.silverFound then\n";
    s += "\t\tlocal me = " + g + ".Player()\n";
    s += "\t\tlocal hasBar = me ~= nil and " + g + ".Count(me, \"" + std::string(kSilverBarClass) + "\") > 0\n";
    s += "\t\tif hasBar then\n";
    s += "\t\t\tpcall(" + g + ".StateQuest, id, \"silver\")\n";
    s += "\t\t\tpcall(" + g + ".QuestFlags)\n";
    s += "\t\t\t" + g + ".SayAside(id, \"silver_found\")\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" detected silver bar in player inventory\")\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchCellar(id, q, pp)\n";
    s += "\tlocal st = q.stakeout\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tlocal dcellar = math.sqrt((pp.x - st.dest[1]) ^ 2 + (pp.y - st.dest[2]) ^ 2)\n";
    s += "\tif f.handed or f.done then\n";
    s += "\t\t" + g + ".stakeoutWalking[id] = nil\n";
    s += "\t\tif q.chalkLookOff ~= nil then " + g + ".Token(q, q.chalkLookOff) end\n";
    s += "\t\t" + g + ".SpotDisarm(id)\n";
    s += "\t\t-- Keep Andrew's double in place until Henry leaves the cellar (never mid-chase!)\n";
    s += "\t\tif " + g + ".npcDoubles[id] ~= nil and not " + g + ".cellarChasing[id] and (dcellar > 18 or pp.z > 55.5) then\n";
    s += "\t\t\t" + g + ".CleanupNpcDouble(id)\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".WatchCellarProps(id, q, pp)\n";
    s += "\tif dcellar <= 30 then\n";
    s += "\t\t" + g + ".CellarPatchChair(id, q)\n";
    s += "\t\t-- Respawn Andrew double in the cellar if a save was reloaded after catching him but before talking\n";
    s += "\t\tif f.caught and not f.andrewGone and dcellar <= 20 and pp.z <= 55.0 and " + g + ".npcDoubles[id] == nil and not " + g + ".cellarWaiting[id] then\n";
    s += "\t\t\t" + g + ".UnlockAndOpenDoor({ x = 3059.13, y = 762.41, z = 52.5 }, 3.0)\n";
    s += "\t\t\t" + g + ".SpawnNpcDouble(id, q, { 3059.9, 761.5, 51.55 }, { x = 0.5, y = -0.86, z = 0 })\n";
    s += "\t\tend\n";
    s += "\t\tif st.chalkPos ~= nil and not f.chalkSeen and not f.caught then\n";
    s += "\t\t\t" + g + ".SpawnClueTrigger(\"mn_cellar_chalk_trig_\" .. id, { 3063.10, 758.15, 52.35 }, \"@ui_mn_examine_chalk\", 2.5, function()\n";
    s += "\t\t\t\t" + g + ".CellarChalkInspect(id)\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\t\t-- If Henry kept Alice's secret in Scene 1, place a pint of ale on the table once Henry enters the cellar\n";
    s += "\t\tif st.alePos ~= nil and not f.aleLaid and dcellar <= 12 and pp.z <= 55.0 then\n";
    s += "\t\t\tlocal prev = (q.after ~= nil and q.after ~= \"\") and ((" + g + ".state.quests or {})[q.after] or {}) or {}\n";
    s += "\t\t\tif prev.how ~= \"secret\" then\n";
    s += "\t\t\t\tlocal p = " + g + ".Player()\n";
    s += "\t\t\t\tlocal spot = " + g + ".SpotEntity(\"mn_cellar_ale_\" .. id, st.alePos[1], st.alePos[2], st.alePos[3] + 0.08)\n";
    s += "\t\t\t\tif p ~= nil and spot ~= nil then\n";
    s += "\t\t\t\t\tlocal aleCls = \"5afcf991-f1ce-48f6-8188-71710835e538\"\n";
    s += "\t\t\t\t\tlocal ok = pcall(function()\n";
    s += "\t\t\t\t\t\tp.inventory:CreateItem(aleCls, 100, 1)\n";
    s += "\t\t\t\t\t\tlocal wuid = p.inventory:FindItem(aleCls)\n";
    s += "\t\t\t\t\t\tif wuid ~= nil then p.human:PlaceItem(wuid, spot.id, false) end\n";
    s += "\t\t\t\t\tend)\n";
    s += "\t\t\t\t\tif ok then\n";
    s += "\t\t\t\t\t\tpcall(" + g + ".StateQuest, id, \"ale\")\n";
    s += "\t\t\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" Alice left a pint of ale on the cellar table\")\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\t-- Native Look-at on the Bauernzahlen chalk marks on the cellar wall (camera hint only; A/E examines)\n";
    s += "\t\tif st.chalkPos ~= nil and not f.chalkSeen and not f.caught then\n";
    s += "\t\t\tlocal dch = math.sqrt((pp.x - 3063.48) ^ 2 + (pp.y - 758.27) ^ 2)\n";
    s += "\t\t\tif dch <= 5.5 and pp.z <= 55.0 then\n";
    s += "\t\t\t\t" + g + ".SpotArm(id)\n";
    s += "\t\t\t\tif " + g + ".clueLookState[id] ~= 1 and q.chalkLookOn ~= nil then\n";
    s += "\t\t\t\t\t" + g + ".clueLookState[id] = 1\n";
    s += "\t\t\t\t\t" + g + ".Token(q, q.chalkLookOn)\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\t" + g + ".SpotDisarm(id)\n";
    s += "\t\t\t\tif " + g + ".clueLookState[id] == 1 and q.chalkLookOff ~= nil then\n";
    s += "\t\t\t\t\t" + g + ".clueLookState[id] = 0\n";
    s += "\t\t\t\t\t" + g + ".Token(q, q.chalkLookOff)\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif " + g + ".stakeoutWalking[id] then\n";
    s += "\t\t" + g + ".watchQuick = true\n";
    s += "\t\tlocal rec = " + g + ".npcDoubles[id]\n";
    s += "\t\tlocal e = rec ~= nil and System.GetEntityByName(rec.name) or System.GetEntityByName(q.target)\n";
    s += "\t\tlocal tp = e ~= nil and e.GetWorldPos ~= nil and e:GetWorldPos() or nil\n";
    s += "\t\tif tp ~= nil then\n";
    s += "\t\t\tlocal ddest = math.sqrt((tp.x - 3059.9) ^ 2 + (tp.y - 761.5) ^ 2)\n";
    s += "\t\t\tif ddest <= 1.2 then\n";
    s += "\t\t\t\t" + g + ".stakeoutWalking[id] = nil\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" \" .. q.target .. \" double arrived in cellar\")\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchStakeout(id, q, pp)\n";
    s += "\tlocal st = q.stakeout\n";
    s += "\tif st == nil or pp == nil then return end\n";
    s += "\tif st.chair ~= nil then " + g + ".WatchCellar(id, q, pp); return end\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif not f.denied or f.caught or f.handed or f.done then\n";
    s += "\t\t" + g + ".SpotDisarm(id)\n";
    s += "\t\t" + g + ".stakeoutWalking[id] = nil\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal hour = nil\n";
    s += "\tpcall(function() hour = Calendar.GetWorldHourOfDay() end)\n";
    s += "\tlocal targetH = st.hour or 22.75\n";
    s += "\tlocal inNight = type(hour) == \"number\" and (hour >= targetH - 0.25 or hour < 4.0)\n";
    s += "\tif not " + g + ".stakeoutWalking[id] then\n";
    s += "\t\tlocal dpos = math.sqrt((pp.x - st.pos[1]) ^ 2 + (pp.y - st.pos[2]) ^ 2)\n";
    s += "\t\tif inNight and dpos <= 45 then\n";
    s += "\t\t\t" + g + ".SpotDisarm(id)\n";
    s += "\t\t\t" + g + ".StakeoutStartWalk(id, q)\n";
    s += "\t\telseif not inNight and dpos <= 22 then\n";
    s += "\t\t\t" + g + ".SpotArm(id)\n";
    s += "\t\t\t" + g + ".SpotHint(id, \"Press F9 to stake out Andrew's yard until nightfall.\")\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".SpotDisarm(id)\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".watchQuick = true\n";
    s += "\tlocal tp = nil\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal e = System.GetEntityByName(q.target)\n";
    s += "\t\tif e ~= nil and e.GetWorldPos ~= nil then tp = e:GetWorldPos() end\n";
    s += "\tend)\n";
    s += "\tif tp == nil then return end\n";
    s += "\tlocal ddest = math.sqrt((tp.x - st.dest[1]) ^ 2 + (tp.y - st.dest[2]) ^ 2)\n";
    s += "\tlocal dme = math.sqrt((pp.x - tp.x) ^ 2 + (pp.y - tp.y) ^ 2)\n";
    s += "\tif ddest <= 6.5 and dme <= 35 then\n";
    s += "\t\t" + g + ".stakeoutWalking[id] = nil\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE quest %s stakeout caught %s at dest (%.1fm from dest, %.1fm from Henry)\", id, q.target, ddest, dme))\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"caught\")\n";
    s += "\t\tpcall(" + g + ".QuestFlags)\n";
    s += "\t\tif q.caughtToken ~= nil then " + g + ".Token(q, q.caughtToken) end\n";
    s += "\t\tif st.caughtAside ~= nil then " + g + ".SeekAside(id, q, st.caughtAside, \"caught\") end\n";
    s += "\telseif dme < 4.5 and ddest > 10 then\n";
    s += "\t\t" + g + ".stakeoutWalking[id] = nil\n";
    s += "\t\tpcall(" + g + ".NpcOrderCancel, q.target)\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE quest %s stakeout spotted! Henry %.1fm from %s\", id, dme, q.target))\n";
    s += "\t\tif st.spotted ~= nil then " + g + ".SeekAside(id, q, st.spotted, \"spotted\") end\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".WatchAsk(id, q, pp)\n";
    s += "\tif q.inspect ~= nil then\n";
    s += "\t\tlocal ok, err = pcall(" + g + ".WatchInspect, id, q, pp)\n";
    s += "\t\tif not ok then " + g + ".Log(\"BRIDGE quest \" .. id .. \" WatchInspect raised \" .. tostring(err)) end\n";
    s += "\tend\n";
    s += "\tif q.stakeout ~= nil then\n";
    s += "\t\tlocal ok, err = pcall(" + g + ".WatchStakeout, id, q, pp)\n";
    s += "\t\tif not ok then " + g + ".Log(\"BRIDGE quest \" .. id .. \" WatchStakeout raised \" .. tostring(err)) end\n";
    s += "\tend\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    // The fall (q.fall; In the Stocks' Benesh, bugs.txt 20 Nov 2026): the morning's
    // meeting arranged, and the clock past the hour, the one asked is taken out of the
    // world -- under the ground and hidden, as a spared duellist is (DuelGone), rather
    // than killed, so the graph's death trigger writes no "he is dead" line of its own:
    // Henry hears of it from the giver (the app's fallen row), which is the ending. Kept
    // gone after each load while the quest stands.
    s += "\tif q.fall and f.arranged then\n";
    s += "\t\tif f.fallen then " + g + ".FallGone(id, q); return end\n";
    s += "\t\tif f.fallAt ~= nil and " + g + ".WorldTime() >= f.fallAt then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" the fall: \" .. q.target .. \" fell this morning\")\n";
    s += "\t\t\tpcall(" + g + ".StateQuest, id, \"fallen\")\n";
    s += "\t\t\t" + g + ".FallGone(id, q)\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal dead = false\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal e = System.GetEntityByName(q.target)\n";
    s += "\t\tif e.actor ~= nil then dead = e.actor:IsDead() end\n";
    s += "\tend)\n";
    s += "\tif dead then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" target \" .. q.target .. \" dead\")\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"target_dead\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += g + ".fallGoneDone = {}\n";
    s += "function " + g + ".FallGone(id, q)\n";
    s += "\tif " + g + ".fallGoneDone[id] then return end\n";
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
    s += "\t" + g + ".fallGoneDone[id] = true\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" fall: \" .. q.target .. \" gone from the game (hidden=\" .. tostring(okHide) .. \", under=\" .. tostring(okMove) .. \")\")\n";
    s += "end\n";
    s += "\n";
    // Whether a quest's target is dead, for the watches that only end there.
    s += "function " + g + ".TargetDead(q)\n";
    s += "\tlocal dead = false\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal e = System.GetEntityByName(q.target)\n";
    s += "\t\tif e.actor ~= nil then dead = e.actor:IsDead() end\n";
    s += "\tend)\n";
    s += "\treturn dead\n";
    s += "end\n";
    s += "\n";
    // An ambush (set-aside-stories.md §5): the one who knows dead ends it as an ask's does.
    // Otherwise, once the directions are given and until the trap is sprung, Henry within
    // ambushMetres of the place with the directions on him: in the hour, the store learns
    // it (ambushed) and the token goes into his pocket for the graph's trigger, which sets
    // the three on him; outside the hour, a word on screen that it is not the time, since a
    // place at midnight is the directions' whole point. Nothing more is watched: the fight
    // is the graph's, and the truth is the menu's own handover.
    s += g + ".ambushMetres = " + std::to_string(kAmbushMetres) + "\n";
    s += "function " + g + ".WatchAmbush(id, q, pp)\n";
    s += "\tif " + g + ".TargetDead(q) then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" target \" .. q.target .. \" dead\")\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"target_dead\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal f = " + g + ".state.quests[id] or {}\n";
    s += "\tif not f.directed or f.ambushed or q.spot == nil then return end\n";
    s += "\tlocal d = math.sqrt((pp.x - q.spot[1]) ^ 2 + (pp.y - q.spot[2]) ^ 2)\n";
    s += "\tif d > " + g + ".ambushMetres then " + g + ".spotHinted[id] = nil; return end\n";
    s += "\tif not " + g + ".HourIn(q.hours) then\n";
    s += "\t\t" + g + ".SpotHint(id, \"Nobody here. The directions said \" .. " + g + ".HourWords(q.hours) .. \".\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif " + g + ".Count(" + g + ".Player(), q.item) < 1 then\n";
    s += "\t\t" + g + ".SpotHint(id, \"Nobody here. You have not got the directions on you.\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" ambushed at \" .. string.format(\"%.1f\", d) .. \"m\")\n";
    s += "\tpcall(" + g + ".StateQuest, id, \"ambushed\")\n";
    s += "\t" + g + ".Token(q)\n";
    s += "end\n";
    s += "\n";
    // Henry's dress, for a holder whose first excuse is cut to his look (npcdb.hpp has_look;
    // emit.hpp kLookFopCharisma): 1 well dressed (his relative charisma at or above the
    // mark), 0 otherwise; the reading comes back with it for the log. Armour is the quest
    // graph's own read (CheckEquipment, the dialogue's `bare` port), not the Lua's. An
    // unread stat is plain.
    s += g + ".lookFopCharisma = " + health_text(kLookFopCharisma) + "\n";
    s += "function " + g + ".HenryLook()\n";
    s += "\tlocal rch = " + g + ".PlayerStat(" + g + ".Player(), \"rch\")\n";
    s += "\tlocal look = (type(rch) == \"number\" and rch >= " + g + ".lookFopCharisma) and 1 or 0\n";
    s += "\treturn look, rch\n";
    s += "end\n";
    s += "\n";
    // The look global kept fresh as Henry dresses, so the holder's door opens on the right
    // excuse; said in the log with the reading when it changes (silent is the flags' sync,
    // which writes it over without a word).
    s += g + ".henryLookWas = {}\n";
    s += "function " + g + ".WatchHenryLook(id, q, quiet)\n";
    s += "\tlocal look, rch = " + g + ".HenryLook()\n";
    s += "\tif quiet then\n";
    s += "\t\tpcall(function() Variables.SetGlobal(q.lookVar, look) end)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif " + g + ".henryLookWas[id] == look then return end\n";
    s += "\t" + g + ".henryLookWas[id] = look\n";
    s += "\tpcall(function() Variables.SetGlobal(q.lookVar, look) end)\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE quest %s Henry looks %s (rch=%s)\", id,\n";
    s += "\t\tlook == 1 and \"well dressed\" or \"plain\", tostring(rch)))\n";
    s += "end\n";
    s += "\n";
    // A buy: the holder dead (the charm is on the body, and bringing it is the retrieve's
    // stolen), and the carry global fresh as Henry's pockets change -- sold the hood, got
    // it back -- so the menu's pay row is there exactly when he can meet the terms.
    s += "function " + g + ".WatchBuy(id, q)\n";
    s += "\tif " + g + ".TargetDead(q) then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" target \" .. q.target .. \" dead\")\n";
    s += "\t\tpcall(" + g + ".StateQuest, id, \"target_dead\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal carrying = " + g + ".Count(" + g + ".Player(), q.carry) > 0 and 1 or 0\n";
    s += "\tif " + g + ".carryWas == nil then " + g + ".carryWas = {} end\n";
    s += "\tif " + g + ".carryWas[id] ~= carrying then\n";
    s += "\t\t" + g + ".carryWas[id] = carrying\n";
    s += "\t\tpcall(function() Variables.SetGlobal(q.carryVar, carrying) end)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest \" .. id .. \" carrying the \" .. tostring(q.carryName) .. \": \" .. tostring(carrying == 1))\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // A find takes its count (quest.count, 1 for everything else), and settles for what
    // Henry has when he has fewer: the app only says complete when he has enough, so a
    // shortfall here is a save that changed under it, and the errand still closes.
    // A find that wants them fresh (quest.minHealth) counts and takes by freshness, the
    // freshest first, so the giver gets the ones from the meadow and Henry keeps the rest.
}

}  // namespace detail
}  // namespace kcd2
