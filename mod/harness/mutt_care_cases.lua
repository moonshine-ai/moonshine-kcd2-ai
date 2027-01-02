-- Unit tests for Mutt Care QoL (mod/assets/pak/Scripts/mods/moonshine_mutt_care.lua):
--   1. Petting Mutt: always enabled when on-screen hint is visible, moves Mutt into position,
--      handles CanBondNow()==false, obstacles, stalls, and player abort cleanly.
--   2. Feeding Mutt: captures food dropped from ItemSelection feeding menu, positions it on
--      a clear flat spot reachable by Mutt, and freezes physics so it never rolls down slopes.

local cases = {}
local order = {}
local function case(name, fn) cases[name] = fn; order[#order + 1] = name end

local function fireUi(E, element, event, args)
	for _, l in ipairs((E.hud and E.hud.listeners) or {}) do
		if l.element == element and type(l.tbl) == "table" and type(l.tbl[l.fn]) == "function" then
			l.tbl[l.fn](l.tbl, element, l.instance or -1, event, args)
		end
	end
end

local function setupScene(E, M, px, py, pz)
	E.indoors = false
	E.terrainZ = pz or 10.0
	E.floorAt = pz or 10.0
	E.walls = {}
	player:SetWorldPos({ x = px or 0, y = py or 0, z = pz or 10.0 })
	player:SetDirectionVector({ x = 0, y = 1, z = 0 })
	M.MuttPetCancel(nil)
	M.muttFeedListenerRegistered = false
	M.muttFeedMenuOpen = false
	M.muttFeedWatchUntil = 0
	M.muttFeedSnapshot = {}
	M.muttPinnedFoods = {}
	M.muttPinnedTickRunning = false
	M.muttFeedWatchRunning = false
end

case("mutt_pet_hint_enabled_and_brings_mutt_into_position", function(E, M, check)
	setupScene(E, M, 0, 0, 10.0)
	-- Mutt is 2.8m away and CanBondNow() is initially false (vanilla would grey out the pet hint!)
	local mutt = E.dog("tvez_vorech", { pos = { x = 1.6, y = 2.3, z = 10.0 }, canBondNow = false })

	-- Simulate CryEngine returning numeric 0 (truthy in Lua!) from IsOnLadder()
	local origLadder = player.human.IsOnLadder
	player.human.IsOnLadder = function() return 0 end

	-- Simulate vanilla Dog:GetActions returning the visible but disabled companion_bond hint
	local out = {
		{ hint = "@ui_hud_bond", action = "companion_bond", enabled = false, func = function() end },
		{ hint = "@ui_hud_talk", action = "use", enabled = true, func = function() end },
	}
	M.AddDogAction(mutt, player, false, out)
	player.human.IsOnLadder = origLadder
	check(out[1].enabled == true, "visible companion_bond hint must be enabled even when CanBondNow() is false and IsOnLadder() returns 0")
	check(out[1].func == M.OnMuttPetAction, "companion_bond func must be upgraded to M.OnMuttPetAction")

	-- Also verify petting works indoors (unlike stick-fetch which is outdoors-only)
	E.indoors = true
	local outIndoor = { { hint = "@ui_hud_bond", action = "companion_bond", enabled = false, func = function() end } }
	M.AddDogAction(mutt, player, false, outIndoor)
	check(outIndoor[1].enabled == true, "pet hint upgrade must still work indoors")
	E.indoors = false

	-- Press the pet button!
	out[1].func(mutt, player, 0)
	check(M.muttPetActive ~= nil, "pressing pet while out of position must start pet approach")
	local target = M.muttPetActive.target
	check(target ~= nil, "pet approach must compute a target spot")
	local dTargetFromPlayer = math.sqrt((target.x - 0) ^ 2 + (target.y - 0) ^ 2)
	check(dTargetFromPlayer >= 0.70 and dTargetFromPlayer <= 1.05,
		"pet target spot should be ~0.85m in front of Henry, got " .. tostring(dTargetFromPlayer))

	-- Simulate Mutt walking into position and becoming bondable
	mutt:SetWorldPos({ x = target.x + 0.05, y = target.y + 0.05, z = target.z })
	mutt.canBondNow = true
	E.advance(100)
	check(mutt.bondCalls == 1, "Mutt arriving at pet spot must trigger Bond(dog.id), got " .. tostring(mutt.bondCalls))
	check(M.muttPetActive == nil, "pet approach state must clear once bonded")
end)

case("mutt_pet_snaps_when_stalled_and_avoids_walls", function(E, M, check)
	setupScene(E, M, 0, 0, 10.0)
	-- Put a wall directly 0.4m in front of Henry (+Y), forcing Mutt's pet spot to pick a clear side angle
	E.walls = { { -2.0, 0.4, 2.0, 0.4 } }
	local mutt = E.dog("tvez_vorech", { pos = { x = -2.2, y = -0.3, z = 10.0 }, canBondNow = false })

	M.OnMuttPetAction(mutt, player, 0)
	check(M.muttPetActive ~= nil, "pet approach started")
	check(M.muttPetActive.target.y < 0.4, "pet target must avoid wall directly ahead at y=0.4")

	-- Simulate Mutt getting snagged on geometry and never moving for 1.0s
	E.advance(1000)
	local mp = mutt:GetWorldPos()
	local dToTarget = math.sqrt((mp.x - M.muttPetActive.target.x) ^ 2 + (mp.y - M.muttPetActive.target.y) ^ 2)
	check(dToTarget < 0.1, "stalled Mutt must be snapped to clear pet spot, got dist=" .. tostring(dToTarget))

	-- Once snapped, Mutt becomes bondable and Bond fires
	mutt.canBondNow = true
	E.advance(120)
	check(mutt.bondCalls == 1, "snapped Mutt must complete Bond(dog.id)")
end)

case("mutt_pet_aborts_if_player_walks_away", function(E, M, check)
	setupScene(E, M, 0, 0, 10.0)
	local mutt = E.dog("tvez_vorech", { pos = { x = 0, y = 3.0, z = 10.0 }, canBondNow = false })
	M.OnMuttPetAction(mutt, player, 0)
	check(M.muttPetActive ~= nil, "pet approach started")

	-- Player sprints 4m away
	player:SetWorldPos({ x = 0, y = -4.0, z = 10.0 })
	E.advance(120)
	check(M.muttPetActive == nil, "pet approach must cancel cleanly when player walks away")
	check(mutt.bondCalls == 0, "must not bond after player walked away")
end)

case("mutt_feed_positions_food_and_prevents_slope_rolling", function(E, M, check)
	setupScene(E, M, 0, 0, 10.0)
	-- Pre-existing unrelated PickableItem on the ground (must NOT be touched!)
	local oldItem = E.item("old_apple_on_ground", { x = 0.5, y = 1.0, z = 10.0 })
	local mutt = E.dog("tvez_vorech", { pos = { x = 2.0, y = 0.0, z = 10.0 }, canBondNow = true })

	-- Ensure ItemSelection listener is installed
	M.MuttCareInstall()

	-- Open feeding menu (ItemSelection) while Mutt is nearby
	fireUi(E, "ItemSelection", "OnOpened")
	check(M.muttFeedMenuOpen == true, "ItemSelection OnOpened with Mutt nearby must arm feeding watcher")

	-- Close feeding menu and spawn dropped food (simulating a sausage dropped on a slope at bad offset)
	fireUi(E, "ItemSelection", "OnClosed")
	local food = E.item("dropped_sausage_01", { x = 0.1, y = 0.2, z = 11.1 })
	E.advance(100)

	-- Verify old item was untouched
	check(oldItem.physType == nil, "pre-existing PickableItem must not be modified")
	check(math.abs(oldItem.pos.x - 0.5) < 1e-4, "pre-existing PickableItem position must not change")

	-- Verify dropped food was positioned cleanly between Henry and Mutt (+X direction) on the ground
	check(food.pos.x > 0.5 and food.pos.x < 1.5, "dropped food should be placed between Henry and Mutt, got x=" .. tostring(food.pos.x))
	check(math.abs(food.pos.z - 10.03) < 0.02, "dropped food must rest cleanly on ground + 0.03, got z=" .. tostring(food.pos.z))
	check(food.physType == nil, "dropped food must keep native PickableItem physics (not PE_STATIC) so Mutt eats it")
	check(food.awake == 0, "dropped food physics must be put to sleep")
	check(#M.muttPinnedFoods == 1, "dropped food must be captured exactly once, got " .. tostring(#M.muttPinnedFoods))

	-- Simulate changing EntityId userdata wrapper across scans: must NOT re-capture the same named food!
	food.id = {}
	E.advance(120)
	check(#M.muttPinnedFoods == 1, "same named food must not be re-captured when userdata id changes")

	-- Simulate a steep slope / engine physics impulse trying to roll the food downhill
	local pinnedX, pinnedY, pinnedZ = food.pos.x, food.pos.y, food.pos.z
	food:SetWorldPos({ x = pinnedX + 0.8, y = pinnedY - 1.2, z = pinnedZ - 0.6 })
	E.advance(100)
	check(math.abs(food.pos.x - pinnedX) < 0.01 and math.abs(food.pos.y - pinnedY) < 0.01 and math.abs(food.pos.z - pinnedZ) < 0.01,
		"anti-roll lock must snap drifted food right back to its pinned spot")

	-- Simulate Mutt eating the food (entity removed from world) -> watcher cleans up
	System.RemoveEntity(food.id)
	E.advance(250)
	check(#M.muttPinnedFoods == 0, "pinned food record must be cleaned up once Mutt eats the food")
end)

case("mutt_feed_ignores_farkle_dice_badges_and_sitting_player", function(E, M, check)
	E.arrive()
	local me = M.Player()
	me.pos = { x = 0, y = 0, z = 10 }
	M.MuttCareInstall()

	local mutt = E.soul("mutt_dog")
	mutt:SetWorldPos({ x = 2.0, y = 0.0, z = 10.0 })
	mutt.class = "Dog"
	mutt.dog = { CanBondNow = function() return true end, Bond = function() end }
	M.FindMutt = function() return mutt end

	-- 1. Dice and golden badges spawned during Farkle must NEVER be captured even while standing
	local die = System.SpawnEntity({ class = "PickableItem", name = "die_basic008842", position = { x = 0.6, y = 0.2, z = 10.8 } })
	local badge = System.SpawnEntity({ class = "PickableItem", name = "ExtraValuebadgeGold008849", position = { x = 0.5, y = 0.3, z = 10.8 } })
	local tankard = System.SpawnEntity({ class = "PickableItem", name = "tankard_beer007838", position = { x = 0.7, y = 0.1, z = 10.8 } })
	check(M.MuttFeedCapture(die) == false, "mutt_feed must never capture Farkle dice")
	check(M.MuttFeedCapture(badge) == false, "mutt_feed must never capture Farkle golden badges")
	check(M.MuttFeedCapture(tankard) == false, "mutt_feed must never capture tavern tankards")

	-- 2. Opening ItemSelection while Henry is sitting (e.g. at a Farkle dice table) must not arm mutt_feed
	me.human = { IsSitting = function() return 1 end }
	M.muttFeedMenuOpen = false
	M.muttFeedListener:OnMuttFeedUiEvent("ItemSelection", 1, "OnOpened", {})
	check(M.muttFeedMenuOpen == false, "ItemSelection opened while sitting must not arm mutt_feed")
end)

return { order = order, cases = cases }
