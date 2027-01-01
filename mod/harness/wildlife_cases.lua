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

	-- Test continuous flight: hovering Odonata never perch and startle out over water when Henry draws a weapon within 1 m
	w1.hoverOrigin = { x = 600.5, y = 602.2, z = 96.45 }
	w1.pos = { x = 600.5, y = 602.2, z = 96.45 }
	w1.state = "hover_guard"
	w1.stateUntil = M.Now() + 20.0
	player:SetWorldPos({ x = 600.5, y = 601.4, z = 95.0 })
	player.human:DrawWeapon()
	E.advance(120)
	check(w1.state == "skim_dart", "drawing weapon near hovering Odonata startles it out over water")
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

	-- Approach within 1.0 m -> leaps along ballistic arc into water & splashes with ripple effect!
	M.wlifeLastSound = nil
	local splashFx = nil
	local origSpawnFx = Particle.SpawnEffect
	Particle.SpawnEffect = function(name, pos, dir, scale) splashFx = { name = name, pos = pos, scale = scale } end
	player:SetWorldPos({ x = 610.0, y = 613.9, z = 95.0 })
	E.advance(80)
	check(frog.state == "frog_leap", "approaching shoreline frog triggers ballistic frog_leap, got " .. tostring(frog.state))
	E.advance(800)
	Particle.SpawnEffect = origSpawnFx
	check(M.wlifeLastSound ~= nil and M.wlifeLastSound.trigger == "f_n_water_ground_splash",
		"frog water entry triggers f_n_water_ground_splash, got " .. tostring(M.wlifeLastSound and M.wlifeLastSound.trigger))
	check(splashFx ~= nil and splashFx.name == "cinematics.water.water_splash_b",
		"frog water entry spawns water splash/ripple particle effect")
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
	player:SetWorldPos({ x = 700.0, y = 704.1, z = 100.0 })
	E.advance(120)
	check(gs.state == "rep_flee" or gs.state == "rep_swim", "approaching grass_snake startles into flee/swim, got " .. tostring(gs.state))
	E.advance(1200)
	check(gs.state == "rep_swim", "grass_snake transitions into surface swimming on water entry, got " .. tostring(gs.state))

	-- 3. Sand lizard darts briskly away when approached within 1.0 m
	local liz = M.WlifeSpawnReptile("sand_lizard", { x = 705.0, y = 700.0, z = 100.0 },
		{ x = 1, y = 0, z = 0 }, player:GetWorldPos(), M.Now())
	check(liz ~= nil and liz.state == "rep_bask", "sand_lizard spawned basking")
	local lx0 = liz.pos.x
	player:SetWorldPos({ x = 704.2, y = 700.0, z = 100.0 })
	E.advance(300)
	check(liz.state == "rep_flee" and liz.pos.x > lx0 + 0.3,
		string.format("sand_lizard darts briskly away on approach (state=%s, dx=%.2f)", tostring(liz.state), liz.pos.x - lx0))
end)

case("wildlife_phase4_hedgehog_curl_squirrel_climb_and_glowworm", function(E, M, check)
	-- 1. Dusk/night Hedgehog waddles and curls into a spiny ball (`hedgehog_curl` -> `hedgehog_ball_idle`) within 2.8 m!
	setupWaterside(E, M, 900.0, 900.0, 115.0, 21.5, -1000)
	local hog = M.WlifeSpawnHedgehog({ x = 900.0, y = 904.5, z = 115.0 }, { x = 1, y = 0, z = 0 }, player:GetWorldPos(), M.Now())
	check(hog ~= nil and hog.state == "hog_walk", "hedgehog spawns waddling at dusk/night")
	check(hog.ent.castsShadow == false and (hog.ent:GetFlags() % 4) < 2, "hedgehog casts no world shadow")

	player:SetWorldPos({ x = 900.0, y = 903.8, z = 115.0 })
	E.advance(120)
	check(hog.state == "hog_curling", "approaching within 1.0 m triggers hedgehog_curl, got " .. tostring(hog.state))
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

	-- Step within 1.0 m -> bounds to trunk -> climbs vertically up bark -> waits in sq_peek -> returns to sq_forage after 10s clear!
	player:SetWorldPos({ x = sq.pos.x, y = sq.pos.y - 0.7, z = 115.0 })
	E.advance(120)
	check(sq.state == "sq_bound", "squirrel bounds toward tree trunk when Henry comes within 1.0 m, got " .. tostring(sq.state))
	E.advance(2200)
	check(sq.state == "sq_peek",
		"squirrel climbs to peek height and waits on trunk, got " .. tostring(sq.state))
	check(sq.pos.z > trunk.z + 2.0, "squirrel climbs vertically up the trunk, z=" .. tostring(sq.pos.z))

	-- Back away out of range: stays in sq_peek for 10 s, then climbs back down and resumes sq_forage!
	player:SetWorldPos({ x = 920.0, y = 918.0, z = 115.0 })
	E.advance(5000)
	check(sq.state == "sq_peek", "squirrel stays peeking on trunk during 10s cooldown, got " .. tostring(sq.state))
	E.advance(9000)
	check(sq.state == "sq_forage" and not sq.fadingOut,
		"squirrel climbs back down and resumes foraging after 10s out of range, got " .. tostring(sq.state))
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

case("wildlife_perf_cache_and_cpu_budget_warn", function(E, M, check)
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

	-- 1. Outdoor night scene with active hedgehog + Mutt + static lights:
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

	System.RemoveEntity(mutt.id)
	System.RemoveEntity(sconce.id)
	E.walls = {}
	System.GetEntitiesInSphere = origSphere
	Physics.RayWorldIntersection = origRwi

	-- 2. Verify `> 30 ms` Lua CPU budget guard (`Moonshine.RecordCpuMs`) stays silent on fast ticks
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

case("wildlife_butterflies_lowest_priority_in_5_entity_cap", function(E, M, check)
	-- Fill all 5 ambient slots with 5 butterflies near a sunlit pond (`y >= 1885.2`):
	-- higher-priority wildlife (Odonata, frog, grass snake) must reclaim slots and fade out
	-- the butterflies FIRST, even if a butterfly is closer to Henry than a dragonfly!
	setupWaterside(E, M, 42.0, 1882.0, 166.80, 13.5, function(pt)
		if pt.y >= 1885.2 then return 1.10 end
		return -1000
	end)
	for k = 1, 5 do
		M.BflySpawnOne("peacock", {
			code = "C", x = 42.0 + (k - 3) * 0.4, y = 1883.2, z = 167.35, topZ = 167.35, lift = 0.55,
		}, M.Now())
	end
	check(M.AmbientActiveCount() == 5 and #M.bflyActive == 5, "5 butterflies fill all 5 ambient slots")

	-- Now run UpdateWildlife at the pond: dragonflies/frogs/snake must spawn and evict butterflies first!
	M.UpdateWildlife(player:GetWorldPos())
	local liveWlife, liveBfly = 0, 0
	for _, w in ipairs(M.wlifeActive) do if not w.fadingOut then liveWlife = liveWlife + 1 end end
	for _, b in ipairs(M.bflyActive) do if not b.fadingOut then liveBfly = liveBfly + 1 end end
	check(liveWlife >= 3, "higher-priority pond wildlife reclaims slots from butterflies (got " .. tostring(liveWlife) .. ")")
	check(M.AmbientActiveCount() <= 5, "total non-fading creatures stay capped at 5 (got " .. tostring(M.AmbientActiveCount()) .. ")")

	-- Subsequent UpdateButterflies must NEVER evict active non-butterfly wildlife!
	local beforeWlife = liveWlife
	M.UpdateButterflies(player:GetWorldPos())
	local afterWlife = 0
	for _, w in ipairs(M.wlifeActive) do if not w.fadingOut then afterWlife = afterWlife + 1 end end
	check(afterWlife == beforeWlife,
		string.format("UpdateButterflies never evicts higher-priority wildlife (before=%d, after=%d)", beforeWlife, afterWlife))

	-- Hand-perched butterfly (`M.bflyHandButterfly`) remains protected even when wildlife spawns!
	setupWaterside(E, M, 900.0, 900.0, 115.0, 21.5, -1000)
	local handBfly = M.BflySpawnOne("peacock", {
		code = "C", x = 900.0, y = 901.0, z = 115.8, topZ = 115.8, lift = 0.55,
	}, M.Now())
	M.bflyHandButterfly = handBfly
	for k = 1, 4 do
		M.WlifeSpawnHedgehog({ x = 900.0 + k * 2.0, y = 905.0, z = 115.0 }, { x = 1, y = 0, z = 0 }, player:GetWorldPos(), M.Now())
	end
	M.WlifeSpawnHedgehog({ x = 901.0, y = 902.0, z = 115.0 }, { x = 1, y = 0, z = 0 }, player:GetWorldPos(), M.Now())
	check(not handBfly.fadingOut, "butterfly perched on Henry's hand is never evicted")
	M.bflyHandButterfly = nil
end)

case("wildlife_disable_via_cfg_and_tier2_toggle", function(E, M, check)
	-- 1. Standalone `mods/moonshine_names/wildlife.cfg` (`enabled = false`) disables both butterflies & wildlife!
	setupWaterside(E, M, 42.0, 1882.0, 166.80, 13.5, function(pt)
		if pt.y >= 1885.2 then return 1.10 end
		return -1000
	end)
	M.wildlifeTier2Enabled = nil
	E.files["mods/moonshine_names/wildlife.cfg"] = "# standalone override\nenabled = false\n"
	local cfg = M.WildlifeLoadConfig()
	check(cfg.enabled == false and M.WildlifeIsEnabled() == false, "wildlife.cfg enabled = false disables wildlife")

	M.UpdateButterflies(player:GetWorldPos())
	M.UpdateWildlife(player:GetWorldPos())
	check(#M.bflyActive == 0 and #M.wlifeActive == 0, "zero butterflies or wildlife spawn when wildlife.cfg disables them")

	-- Re-enable via wildlife.cfg -> creatures spawn normally
	E.files["mods/moonshine_names/wildlife.cfg"] = "enabled = true\n"
	M.WildlifeLoadConfig()
	check(M.WildlifeIsEnabled() == true, "wildlife.cfg enabled = true re-enables wildlife")
	M.UpdateButterflies(player:GetWorldPos())
	M.UpdateWildlife(player:GetWorldPos())
	check((#M.bflyActive + #M.wlifeActive) >= 1, "creatures spawn when enabled")

	-- 2. Companion app Tier 2 toggle (`Moonshine.WildlifeSetEnabled(false)`) immediately removes all active creatures!
	M.WildlifeSetEnabled(false)
	check(M.WildlifeIsEnabled() == false, "WildlifeSetEnabled(false) overrides config")
	check(#M.bflyActive == 0 and #M.wlifeActive == 0, "WildlifeSetEnabled(false) immediately cleans up active butterflies & wildlife")
	M.UpdateButterflies(player:GetWorldPos())
	M.UpdateWildlife(player:GetWorldPos())
	check(#M.bflyActive == 0 and #M.wlifeActive == 0, "no creatures spawn while WildlifeSetEnabled(false)")

	-- Restore default enabled state for subsequent tests
	M.wildlifeTier2Enabled = nil
	E.files["mods/moonshine_names/wildlife.cfg"] = nil
	M.WildlifeLoadConfig()
end)

return { cases = cases, order = order }
