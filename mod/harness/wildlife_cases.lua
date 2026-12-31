-- Unit tests for Central Bohemian Ambient Wildlife (mod/assets/pak/Scripts/mods/moonshine_wildlife.lua).
local cases = {}
local order = {}
local function case(name, fn) cases[name] = fn; order[#order + 1] = name end

local function setupWaterside(E, M, x, y, z, hour, waterFn)
	E.indoors = false
	E.interior = false
	E.rain = 0
	E.hour = hour or 13.5
	E.levelName = "kutnohorsko"
	E.terrainZ = z or 120.0
	E.floorAt = z or 120.0
	E.waterDepth = waterFn
	player:SetWorldPos({ x = x or 500.0, y = y or 500.0, z = z or 120.0 })
	player:SetDirectionVector({ x = 0, y = 1, z = 0 })
	player.human:HolsterWeapon()
	M.CleanupAllButterflies("test_setup")
	M.CleanupAllWildlife("test_setup")
	M.wlifeIgnorePrebaked = true
	M.bflyTickRunning = false
	M.wlifeTickRunning = false
end

case("wildlife_odonata_waterside_ecology_and_species_selection", function(E, M, check)
	check(type(M.wlifeOdonataSpecies) == "table", "Odonata species registry loaded")
	local count = 0
	for slug, spec in pairs(M.wlifeOdonataSpecies) do
		count = count + 1
		check(type(spec.cdf) == "string" and string.sub(spec.cdf, -4) == ".cdf", "valid .cdf for " .. slug)
		check((spec.spanMm or 0) >= 55 and (spec.spanMm or 0) <= 110, "calibrated wingspan for " .. slug)
	end
	check(count == 3, "expected 3 Phase 1A Odonata species, got " .. tostring(count))

	-- 1. Dry upland (no water within 15.5 m): zero Odonata spawn
	setupWaterside(E, M, 500.0, 500.0, 120.0, 13.5, -1000)
	local dryInfo = M.WlifeScanWaterside(player:GetWorldPos(), true)
	check(dryInfo ~= nil and dryInfo.hasWater == false, "dry upland reports hasWater == false")
	M.UpdateWildlife(player:GetWorldPos())
	local odoDry = 0
	for _, w in ipairs(M.wlifeActive) do if w.taxon == "odonata" then odoDry = odoDry + 1 end end
	check(odoDry == 0, "no Odonata may spawn away from water, got " .. tostring(odoDry))

	-- 2. Narrow shallow forest brook (`depth = 0.28 m` along a 2.5m-wide strip `x in [502..504.5]`):
	--    classified as `"stream"`, favoring Beautiful Demoiselle (`demoiselle`) and Broad-Bodied Chaser!
	setupWaterside(E, M, 500.0, 500.0, 120.0, 13.5, function(pt)
		if pt.x >= 502.2 and pt.x <= 504.6 then return 0.28 end
		return -1000
	end)
	local brookInfo = M.WlifeScanWaterside(player:GetWorldPos(), true)
	check(brookInfo.hasWater == true and brookInfo.habitat == "stream",
		"narrow shallow brook classified as 'stream', got " .. tostring(brookInfo and brookInfo.habitat))
	check(M.WlifePickOdonataSpecies("stream", 0) == "demoiselle", "stream slot 0 selects Beautiful Demoiselle")
	check(M.WlifePickOdonataSpecies("stream", 15) == "broad_bodied_chaser", "stream slot 15 selects Broad-Bodied Chaser")

	-- 3. Open deep fishpond (`depth = 1.45 m` for `y >= 502.5`): classified as `"pond"`,
	--    favoring Emperor Dragonfly (`emperor_dragonfly`) and Broad-Bodied Chaser!
	setupWaterside(E, M, 500.0, 500.0, 120.0, 13.5, function(pt)
		if pt.y >= 502.5 then return 1.45 end
		return -1000
	end)
	local pondInfo = M.WlifeScanWaterside(player:GetWorldPos(), true)
	check(pondInfo.hasWater == true and pondInfo.habitat == "pond",
		"broad deep fishpond classified as 'pond', got " .. tostring(pondInfo and pondInfo.habitat))
	check(M.WlifePickOdonataSpecies("pond", 0) == "emperor_dragonfly", "pond slot 0 selects Emperor Dragonfly")
	check(M.WlifePickOdonataSpecies("pond", 10) == "broad_bodied_chaser", "pond slot 10 selects Broad-Bodied Chaser")
end)

case("wildlife_odonata_flight_hover_perch_no_shadow_and_weather_guards", function(E, M, check)
	setupWaterside(E, M, 600.0, 600.0, 95.0, 14.0, function(pt)
		if pt.y >= 602.5 then return 1.20 end
		return -1000
	end)

	M.UpdateWildlife(player:GetWorldPos())
	check(#M.wlifeActive >= 2, "expected >= 2 waterside Odonata spawned at sunlit pond, got " .. tostring(#M.wlifeActive))

	local w1 = M.wlifeActive[1]
	check(w1.ent ~= nil and System.GetEntityByName(w1.name) == w1.ent, "Odonata BasicEntity registered")
	check(w1.ent.spec.properties.Physics.bPhysicalize == false, "Odonata entity is non-physicalized")
	check(w1.ent.castsShadow == false and (w1.ent:GetFlags() % 4) < 2,
		"Odonata must never cast world shadow-map shadows (ENTITY_FLAG_CASTSHADOW cleared)")
	check(#w1.ent.anims >= 1, "initial .caf animation started on Odonata")

	-- Test skim_dart -> hover_guard transition above water surface (`waterZ = 95.0 + 1.20 = 96.20`)
	M.WlifeStartSkimDart(w1, { x = 602.0, y = 606.0, z = 96.52, waterZ = 96.20 }, M.Now(), false)
	check(w1.state == "skim_dart", "WlifeStartSkimDart enters skim_dart")
	E.advance(math.floor((w1.dartDur + 0.15) * 1000))
	check(w1.state == "hover_guard", "skim_dart brakes cleanly into mid-air hover_guard, got " .. tostring(w1.state))
	check(w1.pos.z >= 96.18, "Odonata stays above water surface elevation")

	-- Test bankside perching + startle out over water when Henry draws a weapon nearby
	w1.perchAnchor = { x = 600.5, y = 602.2, z = 96.45, lift = 0.35, bendK = 0.01, isShorePerch = true, waterZ = 96.20 }
	w1.pos = { x = 600.5, y = 602.2, z = 96.45 }
	w1.state = "perch_bank"
	w1.stateUntil = M.Now() + 20.0
	player:SetWorldPos({ x = 600.5, y = 600.9, z = 95.0 })
	player.human:DrawWeapon()
	E.advance(120)
	check(w1.state == "skim_dart", "drawing weapon near perched Odonata startles it out over water")
	player.human:HolsterWeapon()

	-- Nightfall fades out diurnal Odonata cleanly
	E.hour = 22.5
	E.advance(650)
	local odoNight = 0
	for _, w in ipairs(M.wlifeActive) do if w.taxon == "odonata" then odoNight = odoNight + 1 end end
	check(odoNight == 0, "diurnal Odonata fade out cleanly after nightfall, got " .. tostring(odoNight))

	-- Rain suppresses Odonata cleanly via smooth fade
	E.hour = 13.0
	E.rain = 0.0
	M.UpdateWildlife(player:GetWorldPos())
	local odoSunny = 0
	for _, w in ipairs(M.wlifeActive) do if w.taxon == "odonata" then odoSunny = odoSunny + 1 end end
	check(odoSunny >= 2, "Odonata respawn in sunny weather")
	E.rain = 0.08
	E.advance(600)
	local odoRain = 0
	for _, w in ipairs(M.wlifeActive) do if w.taxon == "odonata" then odoRain = odoRain + 1 end end
	check(odoRain == 0, "rain suppresses active Odonata cleanly, got " .. tostring(odoRain))
end)

case("wildlife_shared_ambient_pool_5_entity_cap_with_butterflies", function(E, M, check)
	-- Meadow with flowers at (42.0, 1882.0, 166.80) AND a pond just north (`y >= 1885.2`):
	-- combined butterflies + Odonata must share `Moonshine.ambientMaxEntities = 5` and fade out excess!
	setupWaterside(E, M, 42.0, 1882.0, 166.80, 13.5, function(pt)
		if pt.y >= 1885.2 then return 1.10 end
		return -1000
	end)

	M.UpdateButterflies(player:GetWorldPos())
	M.UpdateWildlife(player:GetWorldPos())
	local activeCount = M.AmbientActiveCount()
	check(#M.bflyActive >= 1 and #M.wlifeActive >= 1,
		string.format("expected both butterflies (%d) and Odonata (%d) coexisting", #M.bflyActive, #M.wlifeActive))
	check(activeCount <= (M.ambientMaxEntities or 5),
		"combined non-fading ambient wildlife must never exceed cap 5, got " .. tostring(activeCount))

	-- Push 2 extra distant butterflies 18 m behind Henry and spawn another waterside dragonfly close by:
	-- furthest distant creatures must enter `fadingOut` and vanish within `0.45s`!
	for k = 1, 2 do
		M.BflySpawnOne("peacock", { code = "C", x = 42.0 + k, y = 1864.0, z = 167.35, topZ = 167.35, lift = 0.55 }, M.Now())
	end
	local postCapActive = M.AmbientActiveCount()
	check(postCapActive <= 5, "EnforceAmbientEntityLimit caps combined butterflies + Odonata at 5, got " .. tostring(postCapActive))
	E.advance(600)
	local _, totalLive = M.AmbientActiveCount()
	check(totalLive <= 5, "faded-out excess creatures removed from world within 0.6s, got " .. tostring(totalLive))
end)

case("wildlife_phase1b_frogs_splash_and_rainy_salamander", function(E, M, check)
	-- 1. Pond frog on shoreline leaps along a ballistic arc into water + triggers `f_n_water_ground_splash`!
	setupWaterside(E, M, 610.0, 610.0, 95.0, 14.0, function(pt)
		if pt.y >= 615.0 then return 0.90 end
		return -1000
	end)
	local frog = M.WlifeSpawnAmphibian("edible_frog", { x = 610.0, y = 614.6, z = 95.0 },
		{ x = 610.0, y = 616.2, waterZ = 95.90, depth = 0.90 }, player:GetWorldPos(), M.Now())
	check(frog ~= nil and frog.state == "frog_sit", "edible_frog spawned sitting on shoreline")
	check(frog.ent.castsShadow == false and (frog.ent:GetFlags() % 4) < 2, "frog casts no world shadow")

	-- Approach within 3.6 m -> leaps along ballistic arc into water & splashes!
	M.wlifeLastSound = nil
	player:SetWorldPos({ x = 610.0, y = 612.0, z = 95.0 })
	E.advance(80)
	check(frog.state == "frog_leap", "approaching shoreline frog triggers ballistic frog_leap, got " .. tostring(frog.state))
	E.advance(800)
	check(M.wlifeLastSound ~= nil and M.wlifeLastSound.trigger == "f_n_water_ground_splash",
		"frog water entry triggers f_n_water_ground_splash, got " .. tostring(M.wlifeLastSound and M.wlifeLastSound.trigger))
	E.advance(600)
	check(System.GetEntityByName(frog.name) == nil, "dived frog fades out and removes cleanly beneath waterZ")

	-- 2. Fire salamander emerges specifically during rain (`E.rain = 0.15`) while diurnal insects/reptiles suppress!
	setupWaterside(E, M, 620.0, 620.0, 100.0, 14.0, -1000)
	E.rain = 0.15
	M.UpdateWildlife(player:GetWorldPos())
	local sal = nil
	for _, w in ipairs(M.wlifeActive) do
		if w.species == "fire_salamander" then sal = w end
	end
	check(sal ~= nil, "fire_salamander spawns during rainfall (E.rain = 0.15)")
	check(sal.ent.castsShadow == false and (sal.ent:GetFlags() % 4) < 2, "salamander casts no world shadow")
	local x0, y0 = sal.pos.x, sal.pos.y
	E.advance(400)
	local moved = math.sqrt((sal.pos.x - x0) ^ 2 + (sal.pos.y - y0) ^ 2)
	check(moved > 0.005 and not sal.fadingOut, "fire_salamander stays active and crawls during rain, moved=" .. tostring(moved))
end)

case("wildlife_phase2_snakes_swim_and_lizards_dart", function(E, M, check)
	-- 1. Two-point slope conformity on sloped bank (`z = 100 + 0.25 * (y - 700)`)
	setupWaterside(E, M, 700.0, 700.0, 100.0, 13.5, function(pt)
		if pt.y >= 705.2 then return 0.65 end
		return -1000
	end)
	E.floorAt = nil
	E.terrainZ = function(x, y) return 100.0 + 0.25 * (y - 700.0) end
	local gz, ang = M.WlifeGroundPose(700.0, 702.0, 100.5, { x = 0, y = 1, z = 0 }, 0.28)
	check(math.abs(gz - 100.5) < 0.05 and ang.x > 0.15,
		string.format("two-point slope alignment pitches uphill (gz=%.2f, pitch=%.3f)", gz, ang.x))

	-- 2. Grass snake startles and smoothly enters surface swimming (`rep_swim`) when reaching water!
	E.terrainZ = 100.0
	E.floorAt = 100.0
	local gs = M.WlifeSpawnReptile("grass_snake", { x = 700.0, y = 704.9, z = 100.0 },
		{ x = 0, y = 1, z = 0 }, player:GetWorldPos(), M.Now())
	check(gs ~= nil and gs.state == "rep_bask", "grass_snake spawned basking on bank")
	check(gs.ent.castsShadow == false and (gs.ent:GetFlags() % 4) < 2, "grass_snake casts no world shadow")
	player:SetWorldPos({ x = 700.0, y = 702.5, z = 100.0 })
	E.advance(120)
	check(gs.state == "rep_flee" or gs.state == "rep_swim", "approaching grass_snake startles into flee/swim, got " .. tostring(gs.state))
	E.advance(1200)
	check(gs.state == "rep_swim", "grass_snake transitions into surface swimming on water entry, got " .. tostring(gs.state))

	-- 3. Sand lizard darts briskly away when approached within 2.8 m
	local liz = M.WlifeSpawnReptile("sand_lizard", { x = 705.0, y = 700.0, z = 100.0 },
		{ x = 1, y = 0, z = 0 }, player:GetWorldPos(), M.Now())
	check(liz ~= nil and liz.state == "rep_bask", "sand_lizard spawned basking")
	local lx0 = liz.pos.x
	player:SetWorldPos({ x = 703.2, y = 700.0, z = 100.0 })
	E.advance(300)
	check(liz.state == "rep_flee" and liz.pos.x > lx0 + 0.3,
		string.format("sand_lizard darts briskly away on approach (state=%s, dx=%.2f)", tostring(liz.state), liz.pos.x - lx0))
end)

case("wildlife_phase3_orb_weaver_web_and_indoor_house_spider", function(E, M, check)
	-- 1. Outdoor two-post gap (`0.60 m` wide between two opposing vertical posts) fits `moonshine_orb_web.cgf` across open air!
	setupWaterside(E, M, 800.0, 800.0, 110.0, 14.0, -1000)
	E.walls = {
		{ 800.55, 802.4, 800.55, 803.6, zMin = 109.0, zMax = 114.0 },
		{ 801.15, 802.4, 801.15, 803.6, zMin = 109.0, zMax = 114.0 },
	}
	local spot = M.WlifeFindSpiderSpot(player:GetWorldPos(), player, false)
	check(spot ~= nil and spot.webKind == "gap", "WlifeFindSpiderSpot discovers real two-anchor gap")
	local orb = M.WlifeSpawnSpider("cross_spider", spot, player:GetWorldPos(), M.Now())
	check(orb ~= nil and orb.webEnt ~= nil, "cross_spider spawns paired photo-derived moonshine_orb_web.cgf entity")
	local webWorldPos = orb.webEnt:GetWorldPos()
	local webBottomZ = webWorldPos.z - 0.44 * orb.webSpan
	check(webBottomZ >= 110.0 + 1.88,
		string.format("side-to-side bridge web spawns strictly above Henry's head height (bottomZ=%.2f >= 111.88)", webBottomZ))
	check(orb.ent.castsShadow == false and orb.webEnt.castsShadow == false,
		"neither cross_spider nor moonshine_orb_web casts world shadows")
	local webName = orb.webName

	-- Close approach causes orb-weaver to retreat rapidly up the web toward the eave
	local zHub = orb.pos.z
	player:SetWorldPos({ x = orb.pos.x, y = orb.pos.y - 0.65, z = 110.0 })
	E.advance(300)
	check(orb.state == "orb_retreat" or orb.state == "orb_eave_hide", "close approach triggers orb_retreat")
	check(orb.pos.z > zHub + 0.04, "orb-weaver climbs upward along web radius")

	-- Cleanup removes both spider AND paired silk web cleanly
	M.CleanupAllWildlife("test_web_cleanup")
	check(System.GetEntityByName(webName) == nil, "paired moonshine_orb_web removed on cleanup")

	-- Also verify low prebaked side-to-side spots (`z = floorZ + 1.35`) automatically elevate above head height when walls allow
	player:SetWorldPos({ x = 800.0, y = 800.0, z = 110.0 })
	local lowPrebaked = {
		webKind = "gap", isIndoorWeb = true,
		x = 800.85, y = 803.0, z = 111.35, span = 0.65,
		normal = { x = 0, y = -1, z = 0 },
	}
	local liftedOrb = M.WlifeSpawnSpider("cross_spider", lowPrebaked, player:GetWorldPos(), M.Now())
	check(liftedOrb ~= nil and (liftedOrb.webEnt:GetWorldPos().z - 0.44 * liftedOrb.webSpan) >= 110.0 + 1.88,
		"low prebaked side-to-side web lifts above Henry's head height along tall opposing walls")
	M.CleanupAllWildlife("test_lifted_cleanup")

	-- Verify all 4 corner & 4 bridge web variations and exact per-variation hub alignment
	local seenBridgeMtls, seenCornerMtls = {}, {}
	for vIdx = 1, 4 do
		local bTest = M.WlifeSpawnSpider("cross_spider", {
			webKind = "gap", variant = vIdx, _elevatedGap = true,
			x = 800.85, y = 803.0, z = 112.40, span = 0.64,
			normal = { x = 0, y = -1, z = 0 },
		}, player:GetWorldPos(), M.Now())
		check(bTest ~= nil and bTest.webMtl ~= nil, "bridge variant " .. tostring(vIdx) .. " spawns")
		seenBridgeMtls[bTest.webMtl] = true
		check(math.abs(bTest.pos.z - (112.40 + (0.50 - bTest.webVariant.hubV) * 0.64)) < 0.01,
			"bridge variant " .. tostring(vIdx) .. " aligns spider to exact hubV")

		local cTest = M.WlifeSpawnSpider("cross_spider", {
			webKind = "corner", variant = vIdx,
			x = 800.0 + vIdx * 1.1, y = 803.0, z = 112.0, span = 0.50,
			normal = { x = 1, y = 0, z = 0 }, wallNormal = { x = 0, y = -1, z = 0 },
		}, player:GetWorldPos(), M.Now())
		check(cTest ~= nil and cTest.webMtl ~= nil, "corner variant " .. tostring(vIdx) .. " spawns")
		seenCornerMtls[cTest.webMtl] = true
		check(math.abs(cTest.pos.z - (112.0 - cTest.webVariant.hubV * 0.50)) < 0.01,
			"corner variant " .. tostring(vIdx) .. " aligns spider to exact corner hubV")
		M.CleanupAllWildlife("test_var_" .. tostring(vIdx))
	end
	local nBridge, nCorner = 0, 0
	for _ in pairs(seenBridgeMtls) do nBridge = nBridge + 1 end
	for _ in pairs(seenCornerMtls) do nCorner = nCorner + 1 end
	check(nBridge == 4 and nCorner == 4, "4 distinct bridge web materials and 4 distinct corner web materials active")

	-- Verify short waist-high posts (`zMax = 111.65`) are rejected for side-to-side `gap` webs!
	E.walls = {
		{ 800.55, 802.4, 800.55, 803.6, zMin = 109.0, zMax = 111.65 },
		{ 801.15, 802.4, 801.15, 803.6, zMin = 109.0, zMax = 111.65 },
	}
	player:SetWorldPos({ x = 800.0, y = 800.0, z = 110.0 })
	check(M.WlifeFindSpiderSpot(player:GetWorldPos(), player, false) == nil,
		"short waist-high posts (< 1.88 m) rejected by WlifeFindSpiderSpot so Henry never walks into low bridge webs")
	local shortPrebaked = {
		webKind = "gap", isIndoorWeb = false,
		x = 800.85, y = 803.0, z = 111.30, span = 0.65,
		normal = { x = 0, y = -1, z = 0 },
	}
	check(M.WlifeSpawnSpider("cross_spider", shortPrebaked, player:GetWorldPos(), M.Now()) == nil and shortPrebaked._invalidGap == true,
		"short waist-high prebaked gap spot rejected and marked _invalidGap at spawn")

	-- 2. Tavern cellar (`z <= terrainZ - 1.10`) spawns BOTH vaulted 90-deg stone wall-corner webs (`cross_spider`)
	--    AND wall funnel-weavers (`house_spider`), even at night and during rain!
	setupWaterside(E, M, 810.0, 810.0, 106.5, 22.0, -1000)
	E.terrainZ = 110.0
	E.indoors = true
	E.interior = true
	E.rain = 0.75
	-- Vaulted cellar box (4 perpendicular stone walls meeting at 90-deg corners, no flat ceiling needed!)
	E.walls = {
		{ 807.5, 812.6, 812.5, 812.6, zMin = 106.0, zMax = 109.2 },
		{ 812.5, 807.5, 812.5, 812.6, zMin = 106.0, zMax = 109.2 },
		{ 807.5, 807.5, 812.5, 807.5, zMin = 106.0, zMax = 109.2 },
		{ 807.5, 807.5, 807.5, 812.6, zMin = 106.0, zMax = 109.2 },
	}
	check(M.WlifeIndoorWebHabitat(player:GetWorldPos(), player) == "cellar",
		"sub-surface tavern basement classified as 'cellar'")
	M.UpdateWildlife(player:GetWorldPos())
	local hs, cellarWebs = nil, 0
	for _, w in ipairs(M.wlifeActive) do
		if w.species == "house_spider" then hs = w end
		if w.species == "cross_spider" and w.webEnt ~= nil then cellarWebs = cellarWebs + 1 end
	end
	check(cellarWebs >= 2, "vaulted tavern cellar spawns multiple corner webs (got " .. tostring(cellarWebs) .. ")")
	check(hs ~= nil and hs.ent.castsShadow == false, "house_spider also spawns on cellar wall with no shadow")

	-- 3. Active cleaned residential / tavern taproom above ground (`z == terrainZ`, `table_tavern` / `structures/living/`):
	--    strictly NO webs or spiders allowed!
	setupWaterside(E, M, 830.0, 830.0, 110.0, 14.0, -1000)
	E.terrainZ = 110.0
	E.indoors = true
	E.interior = true
	E.walls = {
		{ 827.5, 832.6, 832.5, 832.6, zMin = 109.5, zMax = 113.2 },
		{ 832.5, 827.5, 832.5, 832.6, zMin = 109.5, zMax = 113.2 },
	}
	local tapTable = System.SpawnEntity({
		class = "BasicEntity",
		name = "table1[table/table_tavern2]",
		position = { x = 831.0, y = 831.0, z = 110.0 },
		properties = {},
	})
	check(M.WlifeIndoorWebHabitat(player:GetWorldPos(), player) == nil,
		"active tavern taproom / residential room rejected (`nil`)")
	M.UpdateWildlife(player:GetWorldPos())
	check(#M.wlifeActive == 0, "zero webs or spiders spawned in active cleaned residential/taproom")
	System.RemoveEntity(tapTable.id)

	-- 4. Barn / stable / outbuilding above ground (`structures/industrial/barns` / `manger`): webs allowed anywhere!
	setupWaterside(E, M, 850.0, 850.0, 110.0, 14.0, -1000)
	E.terrainZ = 110.0
	E.indoors = true
	E.interior = true
	E.walls = {
		{ 847.2, 852.8, 852.8, 852.8, zMin = 109.5, zMax = 114.0 },
		{ 852.8, 847.2, 852.8, 852.8, zMin = 109.5, zMax = 114.0 },
		{ 847.2, 847.2, 852.8, 847.2, zMin = 109.5, zMax = 114.0 },
	}
	local barnDoor = System.SpawnEntity({
		class = "BasicEntity",
		name = "AnimDoor[structures/industrial/barns/barn_a:Door/door1]",
		position = { x = 850.0, y = 847.2, z = 110.0 },
		properties = {},
	})
	check(M.WlifeIndoorWebHabitat(player:GetWorldPos(), player) == "outbuilding",
		"above-ground barn classified as 'outbuilding'")
	M.UpdateWildlife(player:GetWorldPos())
	local barnWebs = 0
	for _, w in ipairs(M.wlifeActive) do
		if w.webEnt ~= nil then barnWebs = barnWebs + 1 end
	end
	check(barnWebs >= 1, "above-ground barn spawns corner/beam webs anywhere inside")
	System.RemoveEntity(barnDoor.id)
	E.walls = {}
end)

case("wildlife_phase4_hedgehog_curl_squirrel_climb_and_glowworm", function(E, M, check)
	-- 1. Dusk/night Hedgehog waddles and curls into a spiny ball (`hedgehog_curl` -> `hedgehog_ball_idle`) within 2.8 m!
	setupWaterside(E, M, 900.0, 900.0, 115.0, 21.5, -1000)
	local hog = M.WlifeSpawnHedgehog({ x = 900.0, y = 904.5, z = 115.0 }, { x = 1, y = 0, z = 0 }, player:GetWorldPos(), M.Now())
	check(hog ~= nil and hog.state == "hog_walk", "hedgehog spawns waddling at dusk/night")
	check(hog.ent.castsShadow == false and (hog.ent:GetFlags() % 4) < 2, "hedgehog casts no world shadow")

	player:SetWorldPos({ x = 900.0, y = 902.5, z = 115.0 })
	E.advance(120)
	check(hog.state == "hog_curling", "approaching within 2.8 m triggers hedgehog_curl, got " .. tostring(hog.state))
	E.advance(3200)
	check(hog.state == "hog_ball", "hedgehog transitions into stationary hog_ball after curl, got " .. tostring(hog.state))

	player:SetWorldPos({ x = 900.0, y = 895.0, z = 115.0 })
	E.advance(120)
	check(hog.state == "hog_walk", "hedgehog uncurls and resumes waddling once Henry moves > 4.8 m away")

	-- 2. Daytime Eurasian Red Squirrel: 3-state loop (`sq_forage` -> `sq_bound` -> vertical `sq_climb` -> canopy fade)!
	setupWaterside(E, M, 920.0, 920.0, 115.0, 13.0, -1000)
	-- Slender vertical tree trunk (`0.5 m` wide face at `y = 925.5`, `z = 114..122`)
	E.walls = {
		{ 919.75, 925.5, 920.25, 925.5, zMin = 114.0, zMax = 122.0 },
	}
	local trunk = M.WlifeFindTreeTrunk(player:GetWorldPos(), player)
	check(trunk ~= nil, "WlifeFindTreeTrunk detects slender vertical tree trunk")
	local sq = M.WlifeSpawnSquirrel("red_squirrel", trunk, player:GetWorldPos(), M.Now())
	check(sq ~= nil and sq.state == "sq_forage", "red_squirrel spawns foraging near trunk base")
	check(sq.ent.castsShadow == false, "red_squirrel casts no world shadow")

	-- Step within 6.5 m -> bounds to trunk -> climbs vertically up bark!
	player:SetWorldPos({ x = 920.0, y = 921.5, z = 115.0 })
	E.advance(120)
	check(sq.state == "sq_bound", "squirrel bounds toward tree trunk when Henry comes within 6.5 m, got " .. tostring(sq.state))
	E.advance(1200)
	check(sq.state == "sq_climb" or sq.state == "sq_peek",
		"squirrel transitions to vertical bark climb, got " .. tostring(sq.state))
	check(sq.pos.z > trunk.z + 0.5, "squirrel climbs vertically up the trunk, z=" .. tostring(sq.pos.z))
	E.walls = {}

	-- 3. Dark-night Midsummer Glow-Worm spawns with non-shadow chartreuse Light and cleans up!
	setupWaterside(E, M, 940.0, 940.0, 115.0, 23.0, function(pt)
		if pt.y >= 944.0 then return 0.55 end
		return -1000
	end)
	local gw = M.WlifeSpawnGlowworm({ x = 940.0, y = 943.5, z = 115.0 }, player:GetWorldPos(), M.Now())
	check(gw ~= nil and gw.glowLight ~= nil, "glowworm spawns with paired chartreuse point light")
	check(gw.ent.castsShadow == false, "glowworm casts no world shadow")
	local glName = gw.glowLightName
	M.CleanupAllWildlife("test_glow_cleanup")
	check(System.GetEntityByName(glName) == nil, "glowworm paired point light removed cleanly on cleanup")
end)

case("wildlife_perf_cache_and_ray_budget", function(E, M, check)
	local origSphere = System.GetEntitiesInSphere
	local origRwi = Physics.RayWorldIntersection
	local sphereCalls, rwiCalls = 0, 0
	System.GetEntitiesInSphere = function(...)
		sphereCalls = sphereCalls + 1
		return origSphere(...)
	end
	Physics.RayWorldIntersection = function(...)
		rwiCalls = rwiCalls + 1
		return origRwi(...)
	end

	-- 1. Indoor vaulted cellar: initial UpdateWildlife stays within ray budget, and repeated UpdateWildlife +
	--    400 ms of WlifeFastTick timers perform ZERO sphere scans and ZERO raycasts!
	setupWaterside(E, M, 960.0, 960.0, 106.5, 2.1, -1000)
	E.terrainZ = 110.0
	E.indoors = true
	E.interior = true
	E.walls = {
		{ 957.5, 962.6, 962.5, 962.6, zMin = 106.0, zMax = 109.2 },
		{ 962.5, 957.5, 962.5, 962.6, zMin = 106.0, zMax = 109.2 },
	}
	sphereCalls, rwiCalls = 0, 0
	M.UpdateWildlife(player:GetWorldPos())
	check(sphereCalls == 0, "below-terrain cellar UpdateWildlife needs 0 GetEntitiesInSphere calls, got " .. tostring(sphereCalls))
	check(rwiCalls <= 140, "cellar initial scan stays under strict ray budget (got " .. tostring(rwiCalls) .. ")")

	sphereCalls, rwiCalls = 0, 0
	M.UpdateWildlife(player:GetWorldPos())
	E.advance(400)
	check(sphereCalls == 0, "cached cellar ticks perform 0 GetEntitiesInSphere calls, got " .. tostring(sphereCalls))
	check(rwiCalls == 0, "cached stationary cellar ticks perform 0 raycasts, got " .. tostring(rwiCalls))

	-- 2. Outdoor night scene with active hedgehog + Mutt + static lights:
	--    Mutt entity handle and static light outdoor anchors are cached (`0` repeated sphere/ray bursts)!
	setupWaterside(E, M, 980.0, 980.0, 115.0, 2.1, -1000)
	local mutt = System.SpawnEntity({ class = "Dog", name = "player_dog_mutt", position = { x = 983.0, y = 983.0, z = 115.0 }, properties = {} })
	local sconce = System.SpawnEntity({ class = "Light", name = "Light1[staticlights/torchWallRustic]", position = { x = 982.0, y = 984.0, z = 116.8 }, properties = { bActive = true, Radius = 4.0 } })
	M.WlifeSpawnHedgehog({ x = 980.0, y = 985.0, z = 115.0 }, { x = 1, y = 0, z = 0 }, player:GetWorldPos(), M.Now())
	M.BflyNearbyNightLights(player:GetWorldPos(), 23.0)
	-- Warm Mutt handle on first tick, then verify 20 ticks (`400 ms`) do ZERO GetEntitiesInSphere calls!
	E.advance(25)
	sphereCalls = 0
	E.advance(400)
	check(sphereCalls == 0, "cached Mutt handle performs 0 GetEntitiesInSphere calls across 20 hedgehog ticks, got " .. tostring(sphereCalls))

	rwiCalls = 0
	M.BflyNearbyNightLights(player:GetWorldPos(), 23.0)
	check(rwiCalls == 0, "cached static night light performs 0 raycasts on subsequent BflyNearbyNightLights scan, got " .. tostring(rwiCalls))

	-- 3. Prebaked `MoonshineSpiderWebs` O(1) lookup performs ZERO raycasts and ZERO sphere scans even on cold start!
	setupWaterside(E, M, 3048.0, 724.0, 52.6, 2.1, -1000)
	E.indoors = true
	E.interior = true
	M.wlifeIgnorePrebaked = false
	local savedTbl = rawget(_G, "MoonshineSpiderWebs")
	local bkx = math.floor(3048.0 / 32)
	local bky = math.floor(724.0 / 32)
	_G.MoonshineSpiderWebs = {
		bucketM = 32,
		kutnohorsko = {
			[bkx * 4096 + bky] = "CI 3049.50 725.50 54.10 0.48 1.000 0.000 0.000 0.000 0.847 -0.531\nWI 3050.20 723.10 53.80 -1.000 0.000",
		},
	}
	sphereCalls, rwiCalls = 0, 0
	M.UpdateWildlife(player:GetWorldPos())
	check(sphereCalls == 0 and rwiCalls == 0,
		string.format("prebaked MoonshineSpiderWebs cold UpdateWildlife uses 0 rays & 0 spheres (got rwi=%d, sph=%d)", rwiCalls, sphereCalls))
	check(#M.wlifeActive == 2, "prebaked cellar cell spawns corner web + wall funnel-weaver (got " .. tostring(#M.wlifeActive) .. ")")

	-- Standing on the ground floor directly above the cellar (`z = 56.20` > cellar webs at `z = 53.8..54.1`) must NOT spawn cellar webs below Henry's feet!
	M.CleanupAllWildlife("floor_sep_test")
	M.wlifeIgnorePrebaked = false
	player:SetWorldPos({ x = 3048.0, y = 724.0, z = 56.2 })
	M.UpdateWildlife(player:GetWorldPos())
	check(#M.wlifeActive == 0, "upstairs ground floor does not spawn cellar webs beneath floorboards (got " .. tostring(#M.wlifeActive) .. ")")

	-- Exposed wooden ceiling beam (`mat_wood`, 0.40 m thick `59.43 -> 59.83`) tucks +0.062 m with 0.39 m span so rounded sockets & parallel beams connect flush!
	local origSurf = System.GetSurfaceTypeNameById
	System.GetSurfaceTypeNameById = function(id) return (id == 77) and "mat_wood" or "" end
	Physics.RayWorldIntersection = function(from, dir, maxHits, flags, skip1, skip2, hits)
		if dir.z > 0 and from.z < 59.43 and from.z + dir.z >= 59.43 then
			hits[1] = { pos = { x = from.x, y = from.y, z = 59.43 }, normal = { x = 0, y = 0, z = -1 }, dist = 59.43 - from.z, surface = 77 }
			return 1
		elseif dir.z < 0 and from.z > 59.83 and from.z + dir.z <= 59.83 then
			hits[1] = { pos = { x = from.x, y = from.y, z = 59.83 }, normal = { x = 0, y = 0, z = 1 }, dist = from.z - 59.83, surface = 77 }
			return 1
		end
		return origRwi(from, dir, maxHits, flags, skip1, skip2, hits)
	end
	local beamWeb = M.WlifeSpawnSpider("cross_spider", {
		webKind = "corner", isIndoorWeb = true,
		x = 3092.91, y = 877.43, z = 59.45, span = 0.47,
		normal = { x = 0.927, y = -0.375, z = 0 },
		edgeX = { x = -0.375, y = -0.927, z = 0 },
		edgeNegZ = { x = 0, y = 0, z = -1 },
	}, { x = 3096.25, y = 875.55, z = 56.89 }, M.Now())
	local bwp = beamWeb and beamWeb.webEnt and beamWeb.webEnt:GetWorldPos() or nil
	check(bwp ~= nil and math.abs(bwp.z - (59.43 + 0.062)) < 0.005 and math.abs((beamWeb.webSpan or 0) - 0.39) < 0.005,
		string.format("thick mat_wood ceiling beam tucks +0.062 m with 0.39 m span (got z=%.3f, span=%.2f)", bwp and bwp.z or -1, beamWeb and beamWeb.webSpan or -1))
	M.CleanupAllWildlife("beam_tuck_test")
	System.GetSurfaceTypeNameById = origSurf
	_G.MoonshineSpiderWebs = savedTbl

	System.RemoveEntity(mutt.id)
	System.RemoveEntity(sconce.id)
	E.walls = {}
	System.GetEntitiesInSphere = origSphere
	Physics.RayWorldIntersection = origRwi
end)

case("wildlife_shed_pool_eviction_unseeded_woodshed_and_cpu_budget_warn", function(E, M, check)
	-- 1. Open-doorway shed (`shed_kh_c1` reproduction: `indoors = true`, `openAir = true`, `MoonshineSpiderWebs`
	--    has 2 indoor `CI` webs + 2 exterior `CO` eave webs, while `ambientPool` is 5/5 full with 2 moths,
	--    1 hedgehog, and 2 exterior `CO` webs!). Entering the shed must fade out the exterior `CO` webs +
	--    furthest outdoor creature and immediately spawn both indoor `CI` cobwebs + `WI` wall spider!
	setupWaterside(E, M, 2913.6, 1050.4, 79.0, 22.0, -1000)
	E.indoors = false
	E.interior = false
	M.wlifeIgnorePrebaked = false
	local savedTbl = rawget(_G, "MoonshineSpiderWebs")
	local bkx = math.floor(2913.6 / 32)
	local bky = math.floor(1050.4 / 32)
	_G.MoonshineSpiderWebs = {
		bucketM = 32,
		kutnohorsko = {
			[bkx * 4096 + bky] = table.concat({
				"CI 2915.68 1049.07 80.99 0.47 -0.871 -0.491 0.007 -0.006 -0.003 -1.000",
				"CI 2908.95 1050.14 80.60 0.46 0.490 -0.872 0.000 0.739 0.415 -0.531",
				"WI 2915.47 1049.37 80.28 -0.871 -0.491",
				"CO 2912.48 1047.13 81.51 0.47 0.471 -0.867 -0.165 -0.079 0.145 -0.986",
				"CO 2912.97 1053.15 81.95 0.31 -0.425 0.757 -0.497 0.243 -0.433 -0.868",
			}, "\n"),
		},
	}

	-- Fill all 5/5 ambient slots outside the shed first (2 moths + 1 hedgehog + 2 exterior CO webs)
	M.BflySpawnOne("garden_tiger", { x = 2916.0, y = 1052.0, z = 80.6, topZ = 80.6, code = "A", isAir = true }, M.Now())
	M.BflySpawnOne("garden_tiger", { x = 2917.5, y = 1048.0, z = 80.6, topZ = 80.6, code = "A", isAir = true }, M.Now())
	M.WlifeSpawnHedgehog({ x = 2922.2, y = 1055.8, z = 79.0 }, { x = 1, y = 0, z = 0 }, player:GetWorldPos(), M.Now())
	M.UpdateWildlife(player:GetWorldPos())
	local outWebBefore = 0
	for _, w in ipairs(M.wlifeActive) do
		if w.webEnt ~= nil and not w.isIndoorWeb and not w.fadingOut then outWebBefore = outWebBefore + 1 end
	end
	check(outWebBefore == 2 and M.AmbientActiveCount() == 5,
		string.format("approaching shed fills 5/5 ambient pool with 2 exterior CO webs (outWeb=%d, active=%d)", outWebBefore, M.AmbientActiveCount()))

	-- Step inside the open-doorway shed (`indoors = true`, while `BflyPlayerNearOpenAir` stays `true`!)
	E.indoors = true
	E.interior = true
	local origOpenAir = M.BflyPlayerNearOpenAir
	M.BflyPlayerNearOpenAir = function() return true end
	M.UpdateWildlife(player:GetWorldPos())

	local inWebAfter, outWebLive, wallAfter = 0, 0, 0
	for _, w in ipairs(M.wlifeActive) do
		if not w.fadingOut then
			if w.webEnt ~= nil then
				if w.isIndoorWeb then inWebAfter = inWebAfter + 1 else outWebLive = outWebLive + 1 end
			elseif w.species == "house_spider" then
				wallAfter = wallAfter + 1
			end
		end
	end
	check(outWebLive == 0, "exterior CO eave webs fade out immediately when Henry steps inside shed (got " .. tostring(outWebLive) .. ")")
	check(inWebAfter == 2 and wallAfter == 1,
		string.format("open-doorway shed immediately spawns 2 indoor CI cobwebs + 1 WI wall spider despite full pool (inWeb=%d, wall=%d)", inWebAfter, wallAfter))

	-- Verify subsequent UpdateButterflies while standing in the open-doorway shed does NOT evict the indoor cobwebs!
	local light = System.SpawnEntity({ class = "Light", name = "Light1[staticlights/lampTableLeather9]", position = { x = 2914.2, y = 1050.8, z = 80.5 }, properties = { bActive = true, Radius = 4.0 } })
	M.UpdateButterflies(player:GetWorldPos())
	local inWebKept = 0
	for _, w in ipairs(M.wlifeActive) do
		if w.webEnt ~= nil and w.isIndoorWeb and not w.fadingOut then inWebKept = inWebKept + 1 end
	end
	check(inWebKept == 2, "indoor shed cobwebs stay protected against outdoor moth eviction while Henry is inside shed")
	System.RemoveEntity(light.id)
	M.BflyPlayerNearOpenAir = origOpenAir
	M.CleanupAllButterflies("shed_pool_done")
	M.CleanupAllWildlife("shed_pool_done")

	-- 2. Unseeded & unlabelled open-fronted woodshed (`indoors = false` because no XGenAI interior AreaBox,
	--    but physical roof slab `2.6 m` overhead + `structures/industrial/sheds/woodshed` entity, and `0`
	--    prebaked records in `MoonshineSpiderWebs`): `75 ms` quiet-frame probe discovers & caches shed webs!
	setupWaterside(E, M, 2410.0, 1310.0, 74.0, 14.0, -1000)
	E.indoors = false
	E.interior = false
	M.wlifeIgnorePrebaked = false
	_G.MoonshineSpiderWebs = { bucketM = 32, kutnohorsko = { [1] = "CO 100.0 100.0 50.0 0.45 1 0 0 0 0 -1" } }
	local shedEnt = System.SpawnEntity({
		class = "ReflexLight",
		name = "rl_1[structures/industrial/sheds/woodshed_a]",
		position = { x = 2411.0, y = 1310.5, z = 75.4 },
		properties = {},
	})
	E.walls = {
		{ 2407.8, 1312.4, 2412.5, 1312.4, zMin = 73.8, zMax = 76.8 },
		{ 2412.5, 1308.0, 2412.5, 1312.4, zMin = 73.8, zMax = 76.8 },
	}
	local origRwi = Physics.RayWorldIntersection
	Physics.RayWorldIntersection = function(from, dir, maxHits, flags, skip1, skip2, hits)
		-- Simulate wooden shed roof slab at z = 76.55 covering [2407.5..2412.8] x [1307.8..1312.6]
		if dir.z > 0 and from.x >= 2407.5 and from.x <= 2412.8 and from.y >= 1307.8 and from.y <= 1312.6
			and from.z < 76.55 and (from.z + dir.z) >= 76.55 then
			hits[1] = { pos = { x = from.x, y = from.y, z = 76.55 }, normal = { x = 0, y = 0, z = -1 }, dist = 76.55 - from.z }
			return 1
		end
		return origRwi(from, dir, maxHits, flags, skip1, skip2, hits)
	end

	M.UpdateWildlife(player:GetWorldPos())
	E.advance(100) -- fire 75 ms quiet-frame `WlifeProbeUnseededRoom`
	local unseededWebs = 0
	for _, w in ipairs(M.wlifeActive) do
		if w.webEnt ~= nil and w.isIndoorWeb and not w.fadingOut then unseededWebs = unseededWebs + 1 end
	end
	check(unseededWebs >= 1, "unseeded open-fronted woodshed under physical roof discovers & spawns indoor cobwebs (got " .. tostring(unseededWebs) .. ")")

	-- Revisit after despawn uses cached `wlifeWebParsed` with ZERO `GetEntitiesInSphere` scans!
	for _, w in ipairs(M.wlifeActive) do
		if M.BflyRemoveEntity ~= nil then M.BflyRemoveEntity(w.ent) end
		if w.webEnt ~= nil and M.BflyRemoveEntity ~= nil then M.BflyRemoveEntity(w.webEnt) end
	end
	M.wlifeActive = {}
	M.ambientPool = {}
	local origSphere = System.GetEntitiesInSphere
	local revisitSpheres = 0
	System.GetEntitiesInSphere = function(...)
		revisitSpheres = revisitSpheres + 1
		return origSphere(...)
	end
	M.UpdateWildlife(player:GetWorldPos())
	local cachedSpawned = 0
	for _, w in ipairs(M.wlifeActive) do
		if w.webEnt ~= nil and w.isIndoorWeb then cachedSpawned = cachedSpawned + 1 end
	end
	check(cachedSpawned >= 1 and revisitSpheres == 0,
		string.format("revisiting cached woodshed spawns cobwebs in O(1) with 0 sphere scans (webs=%d, sph=%d)", cachedSpawned, revisitSpheres))

	-- 2B. Tall unlabelled barn (`barn_n3` reproduction: ceiling at `z = 78.20` = `floor + 4.20 m`, closed door/wall at `x = 2412.5`):
	--     Standing OUTSIDE the closed barn door (`x = 2413.2`) under a narrow `0.85 m` exterior roof overhang must NOT
	--     count as `underRoof` (`false`), whereas stepping INSIDE (`x = 2410.0`) discovers & spawns the `+4.2 m` high rafter webs!
	M.CleanupAllWildlife("barn_eave_vs_interior")
	Physics.RayWorldIntersection = function(from, dir, maxHits, flags, skip1, skip2, hits)
		-- Barn roof at z = 78.20 (+4.20 m above floor 74.0), overhanging 0.90 m East past the x = 2412.5 door wall to x = 2413.40
		if dir.z > 0 and from.x >= 2407.5 and from.x <= 2413.40 and from.y >= 1307.8 and from.y <= 1312.6
			and from.z < 78.20 and (from.z + dir.z) >= 78.20 then
			hits[1] = { pos = { x = from.x, y = from.y, z = 78.20 }, normal = { x = 0, y = 0, z = -1 }, dist = 78.20 - from.z }
			return 1
		end
		return origRwi(from, dir, maxHits, flags, skip1, skip2, hits)
	end
	E.walls = {
		{ 2407.8, 1312.4, 2412.5, 1312.4, zMin = 73.8, zMax = 78.3 }, -- North barn wall
		{ 2407.8, 1308.0, 2412.5, 1308.0, zMin = 73.8, zMax = 78.3 }, -- South barn wall
		{ 2412.5, 1308.0, 2412.5, 1312.4, zMin = 73.8, zMax = 78.3 }, -- Closed East barn door/wall
	}
	player:SetWorldPos({ x = 2413.15, y = 1310.2, z = 74.0 }) -- Outside closed door under 0.9m eave!
	check(M.WlifePlayerUnderRoof(player:GetWorldPos(), player, false) == false,
		"standing outside closed barn door under narrow exterior roof overhang must NOT count as inside barn")
	M.UpdateWildlife(player:GetWorldPos())
	E.advance(100)
	local extFalseIndoor = 0
	for _, w in ipairs(M.wlifeActive) do
		if w.isIndoorWeb then extFalseIndoor = extFalseIndoor + 1 end
	end
	check(extFalseIndoor == 0, "zero indoor webs spawned while standing outside closed barn doors")

	-- Now step inside the tall barn (`x = 2410.0`, ceiling `+4.20 m` overhead) -> spawns high rafter webs (`z > 77.8`)!
	player:SetWorldPos({ x = 2410.0, y = 1310.2, z = 74.0 })
	M.wlifeRoofCache = nil
	check(M.WlifePlayerUnderRoof(player:GetWorldPos(), player, false) == true,
		"stepping inside multi-wall barn under 4.2m roof counts as underRoof")
	M.UpdateWildlife(player:GetWorldPos())
	E.advance(100)
	local tallBarnWebs = 0
	for _, w in ipairs(M.wlifeActive) do
		if w.webEnt ~= nil and w.isIndoorWeb and not w.fadingOut and w.pos.z >= 77.6 then
			tallBarnWebs = tallBarnWebs + 1
		end
	end
	check(tallBarnWebs >= 2, "tall 4.2m barn spawns interior high-rafter cobwebs (got " .. tostring(tallBarnWebs) .. ")")

	System.GetEntitiesInSphere = origSphere
	Physics.RayWorldIntersection = origRwi
	E.walls = {}
	System.RemoveEntity(shedEnt.id)
	_G.MoonshineSpiderWebs = savedTbl
	M.CleanupAllWildlife("woodshed_done")

	-- 3. Verify `> 30 ms` Lua CPU budget guard (`Moonshine.RecordCpuMs`) stays silent on fast ticks
	--    and logs `WARN Lua CPU budget exceeded` when any tick exceeds `cpuWarnThresholdMs` (30.0 ms)!
	local prevWarns = M.cpuWarnCount or 0
	local mark = E.mark()
	M.RecordCpuMs("UnitTestFastTick", 4.2)
	check((M.cpuWarnCount or 0) == prevWarns and E.find("WARN Lua CPU budget exceeded", mark) == nil,
		"sub-30ms Lua execution logs no CPU budget warning")
	M.RecordCpuMs("UnitTestSlowTick", 34.75, "simulated spike")
	check((M.cpuWarnCount or 0) == prevWarns + 1 and E.find("WARN Lua CPU budget exceeded in UnitTestSlowTick: 34.75 ms", mark) ~= nil,
		">30ms Lua execution logs WARN Lua CPU budget exceeded with millisecond timing & detail")
	M.cpuWarnCount = prevWarns
end)

return { cases = cases, order = order }
