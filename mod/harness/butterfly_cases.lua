-- Unit tests for Central Bohemian Butterflies & Moths (mod/assets/pak/Scripts/mods/moonshine_butterflies.lua).
local cases = {}
local order = {}
local function case(name, fn) cases[name] = fn; order[#order + 1] = name end

local function setupMeadow(E, M, x, y, z, hour)
	E.indoors = false
	E.rain = 0
	E.hour = hour or 13.0
	E.levelName = "kutnohorsko"
	E.terrainZ = z or 167.30
	E.floorAt = z or 167.30
	player:SetWorldPos({ x = x or 45.7, y = y or 1885.5, z = z or 167.30 })
	player:SetDirectionVector({ x = 0, y = 1, z = 0 })
	player.human:HolsterWeapon()
	M.CleanupAllButterflies("test_setup")
	M.bflyTickRunning = false
end

case("bfly_flower_grid_and_species_ecology", function(E, M, check)
	local tbl = rawget(_G, "MoonshineButterflyFlowers")
	check(type(tbl) == "table", "MoonshineButterflyFlowers table loaded")
	check(type(tbl.kutnohorsko) == "string" and #tbl.kutnohorsko > 50000, "kutnohorsko flower table populated")
	check(type(tbl.trosecko) == "string" and #tbl.trosecko > 20000, "trosecko flower table populated")
	check(type(tbl.klaster) == "string" and #tbl.klaster > 10000, "klaster flower table populated")

	setupMeadow(E, M, 1312.5, 1988.5, 173.30, 13.0)
	local near = M.BflyNearbyFlowers(player:GetWorldPos(), 0.2, 15.0)
	check(#near >= 1, "expected nearby kutnohorsko flower patch near (1312.5, 1988.5), got " .. tostring(#near))

	-- Verify all 10 species have valid .cdf paths and calibrated wingspan scales
	local count = 0
	for slug, spec in pairs(M.bflySpecies) do
		count = count + 1
		check(type(spec.cdf) == "string" and string.sub(spec.cdf, -4) == ".cdf", "valid cdf for " .. slug)
		check((spec.spanMm or 0) >= 30 and (spec.spanMm or 0) <= 96, "plausible spanMm for " .. slug)
	end
	check(count == 10, "expected 10 Central Bohemian species, got " .. tostring(count))

	-- Verify ecological plant-visitor selection (daytime flowers strictly select diurnal butterflies; night lights select moths)
	check(M.BflyPickSpeciesForPatch({ code = "S" }, 0) == "large_white", "Sage slot 0 selects diurnal butterfly large_white")
	check(M.BflyPickSpeciesForPatch({ code = "C" }, 0) == "peacock", "Thistle slot 0 selects peacock")
	check(M.BflyPickSpeciesForPatch({ code = "L", isLight = true }, 5) == "garden_tiger", "Night light selects garden_tiger")
	for pCode, list in pairs(M.bflyPlantVisitors) do
		for _, slug in ipairs(list) do
			local sp = M.bflySpecies[slug]
			check(sp ~= nil and not sp.nocturnal and sp.kind == "butterfly",
				"daytime plant " .. tostring(pCode) .. " must only list diurnal butterflies, got " .. tostring(slug))
		end
	end
end)

case("bfly_meadow_spawn_flight_and_startle", function(E, M, check)
	-- Place Henry near dense wildflower perches in Kuttenberg countryside (~3 perches within 11 m)
	setupMeadow(E, M, 42.0, 1882.0, 166.80, 13.5)
	M.UpdateButterflies(player:GetWorldPos())
	check(#M.bflyActive >= 2, "expected >= 2 butterflies spawned near meadow patches, got " .. tostring(#M.bflyActive))

	local b1 = M.bflyActive[1]
	check(b1.ent ~= nil and System.GetEntityByName(b1.name) == b1.ent, "butterfly BasicEntity registered")
	check(b1.ent.spec.properties.Physics.bPhysicalize == false, "butterfly entity must be non-physicalized")
	check(b1.ent.castsShadow == false and (b1.ent:GetFlags() % 4) < 2,
		"butterflies and moths must never cast world shadow-map shadows (ENTITY_FLAG_CASTSHADOW cleared)")
	check(M.bflyFingerShadowEnt == nil, "no finger shadow entity may exist during normal world flight/perching")
	check(#b1.ent.anims >= 1, "initial .caf animation started on butterfly")

	-- Advance past initial perch duration so butterfly takes Bezier flight to a neighboring flower
	b1.stateUntil = M.Now() + 0.05
	E.advance(200)
	check(b1.state == "flying" and b1.flight ~= nil, "butterfly should take off into Bezier flight, got " .. tostring(b1.state))
	local durMs = math.floor((b1.flight.dur + 0.25) * 1000)
	E.advance(durMs)
	check(b1.state == "perched" or b1.state == "hover_feed", "butterfly should land after Bezier flight, got " .. tostring(b1.state))

	-- Startle liftoff when Henry draws a weapon within 1.0 m of a perched butterfly
	b1.state = "perched"
	b1.stateUntil = M.Now() + 30.0
	player:SetWorldPos({ x = b1.pos.x, y = b1.pos.y - 0.7, z = b1.pos.z - 0.3 })
	player.human:DrawWeapon()
	E.advance(120)
	check(b1.state == "flying", "drawing weapon within 1.0m must startle perched butterfly into flight")
	player.human:HolsterWeapon()

	-- Any rain (including light drizzle `0.02` and moderate `0.26` KCD2 showers, even mid-tick
	-- before UpdateButterflies runs) suppresses diurnal butterflies cleanly and prevents spawning!
	E.rain = 0.02
	E.advance(100)
	check(#M.bflyActive == 0 and M.AmbientActiveCount() == 0,
		"light rain (0.02) must immediately suppress active butterflies on fast tick")
	M.UpdateButterflies(player:GetWorldPos())
	check(#M.bflyActive == 0, "butterflies must not spawn while raining")

	-- Also verify nocturnal moths around burning torches/lanterns are suppressed in rain (`0.26`)!
	E.hour = 23.0
	E.rain = 0.0
	local rainLamp = System.SpawnEntity({
		class = "Light",
		name = "Standard.Light_Torch_Projector1",
		position = { x = 43.5, y = 1883.5, z = 169.1 },
		properties = { bActive = true, Radius = 8.0 },
	})
	M.UpdateButterflies(player:GetWorldPos())
	check(#M.bflyActive >= 1, "moths spawned around wall torch in dry night weather")
	E.rain = 0.26
	E.advance(100)
	check(#M.bflyActive == 0 and M.AmbientActiveCount() == 0,
		"moderate rain (0.26) must immediately suppress moths around torches/lanterns")
	M.UpdateButterflies(player:GetWorldPos())
	check(#M.bflyActive == 0, "moths must stay suppressed while it is raining")
	System.RemoveEntity(rainLamp.id)
end)

case("bfly_nocturnal_moth_eye_height_and_torch_lantern_attraction", function(E, M, check)
	setupMeadow(E, M, 200.0, 200.0, 50.0, 23.0)

	-- 1. Without any lit torch/lantern nearby, nocturnal moths cruise around eye height (~1.62 m above ground)
	--    with rich vertical variations (never hugging ground level!)
	M.UpdateButterflies(player:GetWorldPos())
	check(#M.bflyActive >= 2, "expected free-cruising night moths even without a torch, got " .. tostring(#M.bflyActive))
	local cruiser = M.bflyActive[1]
	check(cruiser.species == "garden_tiger", "expected garden_tiger at night, got " .. tostring(cruiser.species))
	check(cruiser.state == "cruise_air", "expected cruise_air state when no lights nearby, got " .. tostring(cruiser.state))

	local zMin, zMax, zSum, zN = 1e9, -1e9, 0.0, 0
	for _ = 1, 80 do
		E.advance(100)
		local relZ = cruiser.pos.z - 50.0
		if relZ < zMin then zMin = relZ end
		if relZ > zMax then zMax = relZ end
		zSum = zSum + relZ
		zN = zN + 1
	end
	local zMean = zSum / zN
	check(zMean >= 1.35 and zMean <= 1.90, string.format("moth flight should average near eye height (~1.62m), got %.2fm", zMean))
	check((zMax - zMin) >= 0.40, string.format("moth flight must have vertical variations (>=0.40m span), got %.2fm", zMax - zMin))
	check(zMin >= 0.90, string.format("moth must never drop to ground level, min relZ=%.2fm", zMin))

	-- 2. Fixed KCD2 street/wall lantern (`Light` class named `staticlights/lampWallRustic*`) attracts cruising moths
	--    and preserves its real lantern elevation (never snapped down to ground + 0.25m!)
	local wallLamp = System.SpawnEntity({
		class = "Light",
		name = "Light31[staticlights/lampWallRustic_a48]",
		position = { x = 203.5, y = 204.0, z = 51.85 },
		properties = {},
	})
	check(wallLamp ~= nil, "spawned fixed wall lantern")
	E.advance(1200)
	check(cruiser.anchor ~= nil and cruiser.anchor.isLight == true, "cruising moth attracted to fixed wall lantern")
	check(math.abs(cruiser.anchor.z - 51.85) < 0.05,
		string.format("lantern elevation must stay at 51.85m (not snapped to ground), got %.2f", cruiser.anchor.z))

	-- Advance until moth arrives and orbits the fixed lantern with vertical variations around lantern height
	E.advance(5500)
	check(cruiser.state == "orbit_light", "expected orbit_light at fixed lantern, got " .. tostring(cruiser.state))
	local ozMin, ozMax = 1e9, -1e9
	for _ = 1, 35 do
		E.advance(100)
		if cruiser.pos.z < ozMin then ozMin = cruiser.pos.z end
		if cruiser.pos.z > ozMax then ozMax = cruiser.pos.z end
	end
	check(ozMin > 51.20 and (ozMax - ozMin) >= 0.25,
		string.format("lantern orbit must stay elevated with vertical bobbing, got [%.2f..%.2f]", ozMin, ozMax))

	-- 3. Handheld burning torch (`Torch` with `bIsBurning = true`, `nParticleSlot = 1`, held by Henry)
	--    attracts moths with higher priority and dynamically tracks Henry's flame as he walks!
	local flameWorld = { x = 200.2, y = 200.4, z = 51.75 }
	local heldTorch = System.SpawnEntity({
		class = "Torch",
		name = "torch_weapon_player",
		position = { x = 200.0, y = 200.3, z = 51.15 },
		properties = {},
	})
	heldTorch.bIsBurning = true
	heldTorch.nParticleSlot = 1
	heldTorch.item = { GetEntityHoldingInHand = function() return player end }
	heldTorch.GetSlotWorldPos = function(_, slot)
		if slot == 1 then return { x = flameWorld.x, y = flameWorld.y, z = flameWorld.z } end
		return nil
	end

	E.advance(1600)
	local torchMoth = nil
	for _, m in ipairs(M.bflyActive) do
		if m.anchor ~= nil and m.anchor.ent == heldTorch then
			torchMoth = m
			break
		end
	end
	check(torchMoth ~= nil, "moth switched attraction to Henry's handheld torch")
	E.advance(4500)
	check(torchMoth.state == "orbit_light", "moth orbiting Henry's handheld torch")

	-- Walk Henry +5 m North-East while carrying the lit torch: moth must follow the moving flame at eye height!
	for step = 1, 20 do
		local nx = 200.0 + step * 0.20
		local ny = 200.0 + step * 0.25
		player:SetWorldPos({ x = nx, y = ny, z = 50.0 })
		heldTorch:SetWorldPos({ x = nx, y = ny + 0.3, z = 51.15 })
		flameWorld.x, flameWorld.y, flameWorld.z = nx + 0.2, ny + 0.4, 51.78
		E.advance(120)
	end
	local dToFlame = math.sqrt((torchMoth.pos.x - flameWorld.x) ^ 2 + (torchMoth.pos.y - flameWorld.y) ^ 2)
	check(dToFlame < 1.35 and torchMoth.pos.z > 51.10,
		string.format("moth must track moving handheld torch at eye height, dist=%.2f z=%.2f", dToFlame, torchMoth.pos.z))

	-- Also verify handheld MoonshineLantern (`PickableItem` with `bLit = true`) is recognized as a priority held light
	local heldLantern = System.SpawnEntity({
		class = "PickableItem",
		name = "moonshine_lantern_01",
		position = { x = 204.0, y = 205.0, z = 51.55 },
		properties = {},
	})
	heldLantern.bLit = true
	heldLantern.nParticleSlot = 0
	heldLantern.item = { GetEntityHoldingInHand = function() return player end }
	heldLantern.GetSlotWorldPos = function() return { x = 204.1, y = 205.2, z = 51.62 } end
	local lInfo = M.BflyInspectLightEntity(heldLantern, player)
	check(lInfo ~= nil and lInfo.isHeld == true and lInfo.priority == 3 and math.abs(lInfo.z - 51.62) < 0.02,
		"handheld MoonshineLantern detected at exact bulb height with player priority")

	-- Extinguishing / holstering all lights returns the moth smoothly to eye-height cruise_air
	System.RemoveEntity(wallLamp.id)
	heldTorch.bIsBurning = false
	heldLantern.bLit = false
	E.advance(800)
	check(torchMoth.state == "cruise_air" and cruiser.state == "cruise_air",
		"extinguishing lights returns moths to eye-height cruise_air, got " .. tostring(torchMoth.state))

	-- Dawn / daylight (`05:30`, `06:30`, `10:30`, `13:30`, `18:00`, `20:00`) despawns all moths and never spawns moths,
	-- EVEN when a burning handheld torch or 24h wall torch/hearth is right next to Henry!
	heldTorch.bIsBurning = true
	local daySconce = System.SpawnEntity({
		class = "Light",
		name = "Standard.Light_Torch_Projector1",
		position = { x = 201.2, y = 201.0, z = 51.8 },
		properties = { bActive = true, Radius = 8.0 },
	})
	for _, brightHour in ipairs({ 5.5, 6.5, 10.5, 13.5, 18.0, 20.0 }) do
		E.hour = brightHour
		check(M.BflyIsDark(brightHour) == false, "hour " .. tostring(brightHour) .. " must not be treated as dark")
		M.UpdateButterflies(player:GetWorldPos())
		E.advance(550)
		for _, cr in ipairs(M.bflyActive) do
			check(not cr.spec.nocturnal and cr.spec.kind == "butterfly",
				string.format("no moths may exist at non-dark hour %.1f even near burning torches, got %s", brightHour, tostring(cr.species)))
		end
	end
	check(System.GetEntityByName(cruiser.name) == nil, "nocturnal garden_tiger must despawn when daylight arrives")
	heldTorch.bIsBurning = false
	System.RemoveEntity(daySconce.id)
end)

case("bfly_hold_out_hand_prompt_finger_landing_and_lower", function(E, M, check)
	setupMeadow(E, M, 300.0, 300.0, 25.0, 14.0)
	M.typingLoaded = true
	-- Spawn a Peacock butterfly perched 1.8 m straight ahead of Henry at flower height
	local b = M.BflySpawnOne("peacock", { code = "C", x = 300.0, y = 301.8, z = 25.0, lift = 1.35 }, M.Now())
	check(b ~= nil, "spawned peacock butterfly")
	b.stateUntil = M.Now() + 60.0

	-- Looking straight at the butterfly unarmed spawns @ui_mn_hold_hand InteractionTrigger
	M.BflyUpdatePrompt(player, player:GetWorldPos())
	check(M.bflyPromptEnt ~= nil and M.bflyPromptName ~= "", "expected @ui_mn_hold_hand prompt trigger")
	check(M.bflyPromptEnt.Properties.Click.UseMessage == "@ui_mn_hold_hand",
		"prompt UseMessage must be @ui_mn_hold_hand, got " .. tostring(M.bflyPromptEnt.Properties.Click.UseMessage))

	-- Weapon drawn suppresses the prompt
	player.human:DrawWeapon()
	M.BflyUpdatePrompt(player, player:GetWorldPos())
	check(M.bflyPromptEnt == nil, "drawn weapon must suppress @ui_mn_hold_hand prompt")
	player.human:HolsterWeapon()

	-- Nearby NPC within 2.1 m suppresses prompt so Talk is never crowded
	local villager = E.soul("kkut_villager_near", { pos = { x = 300.4, y = 300.8, z = 25.0 } })
	M.BflyUpdatePrompt(player, player:GetWorldPos())
	check(M.bflyPromptEnt == nil, "nearby NPC must suppress @ui_mn_hold_hand prompt")
	System.RemoveEntity(villager.id)

	-- Moving Henry suppresses both the prompt and the BflyOfferHand action
	M.bflyPlayerSpeed = 1.6
	M.BflyUpdatePrompt(player, player:GetWorldPos())
	check(M.bflyPromptEnt == nil, "moving player must suppress @ui_mn_hold_hand prompt")
	check(M.BflyOfferHand("prompt") == false and M.bflyHandMode == false,
		"moving player must block BflyOfferHand action")
	M.bflyPlayerSpeed = 0

	local origGetSpeed = player.GetSpeed
	player.GetSpeed = function() return 2.2 end
	M.BflyUpdatePrompt(player, player:GetWorldPos())
	check(M.bflyPromptEnt == nil, "player:GetSpeed() > 0.15 must suppress @ui_mn_hold_hand prompt")
	check(M.BflyOfferHand("prompt") == false and M.bflyHandMode == false,
		"player:GetSpeed() > 0.15 must block BflyOfferHand action")
	player.GetSpeed = origGetSpeed

	-- Re-aim and press "Hold out hand"
	M.BflyUpdatePrompt(player, player:GetWorldPos())
	check(M.bflyPromptEnt ~= nil, "prompt restored once clear and unarmed")
	M.bflyPromptEnt:ReportUse(player)

	check(M.bflyHandMode == true, "bflyHandMode active after ReportUse")
	check(E.maps[M.bflyHandMap] == true, "bfly_hand actionmap enabled")
	check(b.state == "approaching_finger", "butterfly entered approaching_finger")
	local raisedAnim = false
	for _, a in ipairs(player.anims) do
		if a.clip == "mn_bfly_hand_loop" and a.layer == 8 then raisedAnim = true end
	end
	check(raisedAnim, "Henry started mn_bfly_hand_loop on layer 8")

	-- Advance until butterfly lands on Henry's extended index finger
	E.advance(2600)
	check(b.state == "on_finger", "expected butterfly state == on_finger, got " .. tostring(b.state))
	check(b.clip == "bfly_perch_bask", "perched butterfly on finger should play bfly_perch_bask, got " .. tostring(b.clip))
	check(b.ent.castsShadow == false and (b.ent:GetFlags() % 4) < 2,
		"butterfly mesh itself keeps world shadow-casting disabled")
	-- Verify diffuse feathered contact-shadow Light is active ONLY on Henry's finger beneath the butterfly,
	-- does not count toward the 5-creature ambientPool, and is never mistaken for a moth-attracting light!
	local fsh = M.bflyFingerShadowEnt
	check(fsh ~= nil and System.GetEntityByName(M.bflyFingerShadowName) == fsh,
		"expected diffuse finger contact-shadow Light while butterfly is perched on Henry's finger")
	check(fsh.Properties ~= nil and fsh.Properties.Options ~= nil and fsh.Properties.Options.bAmbient == false,
		"finger shadow must use directional N·L subtractive point Light (bAmbient == false) so only upward-facing finger skin is shaded")
	check(fsh.Properties.Color ~= nil and type(fsh.Properties.Color.fDiffuseMultiplier) == "number"
		and fsh.Properties.Color.fDiffuseMultiplier < 0 and fsh.Properties.Color.fDiffuseMultiplier > -0.02,
		"finger shadow fDiffuseMultiplier must be in calibrated negative HDR lux range, got " .. tostring(fsh.Properties.Color and fsh.Properties.Color.fDiffuseMultiplier))
	local fposNow = M.BflyFingerWorldPos(player, M.Now())
	local fshPos = fsh:GetWorldPos()
	check(math.abs(fshPos.z - (fposNow.z + 0.0053)) < 0.003,
		string.format("finger shadow must sit between dorsal skin and butterfly wings (+5.3 mm), dz=%.4f", fshPos.z - fposNow.z))
	check(M.BflyInspectLightEntity(fsh, player, 23.0) == nil,
		"mn_bfly_fshadow_* must never be treated as an environmental moth light")
	check(M.AmbientActiveCount() == 1, "finger shadow Light must not consume an ambientPool wildlife slot")
	check(type(b.fingerHoldSec) == "number" and b.fingerHoldSec >= M.bflyFingerMinSec and b.fingerHoldSec <= M.bflyFingerMaxSec + 2.1,
		"fingerHoldSec must be within variable window, got " .. tostring(b.fingerHoldSec))
	check(type(b.fingerUntil) == "number" and b.fingerUntil > M.Now(), "fingerUntil deadline set on landing")

	-- Verify finger hold durations vary naturally across draws
	local d0 = M.BflyPickFingerHoldSec(b)
	local varied = false
	for _ = 1, 8 do
		local di = M.BflyPickFingerHoldSec(b)
		check(di >= M.bflyFingerMinSec and di <= M.bflyFingerMaxSec + 2.1, "sampled hold duration in bounds")
		if math.abs(di - d0) > 0.05 then varied = true end
	end
	check(varied, "BflyPickFingerHoldSec must produce variable durations across landings")

	for _, txt in ipairs(E.infoTexts) do
		check(txt ~= "@ui_mn_bfly_landed", "finger landing should not display an on-screen SendInfoText message")
		check(string.sub(tostring(txt), 1, 1) == "@", "SendInfoText must only receive @localized keys, got " .. tostring(txt))
	end

	-- Wait out the remaining variable finger-perch seconds without moving or pressing any key:
	-- butterfly stirs its wings and flies off on its own, and Henry lowers his hand automatically
	local fshNameBefore = M.bflyFingerShadowName
	local remainMs = math.max(200, math.floor((b.fingerUntil - M.Now() + 0.20) * 1000))
	E.advance(remainMs)
	check(b.state == "flying" and b.flight ~= nil, "butterfly must fly off automatically after variable seconds, got " .. tostring(b.state))
	check(M.bflyHandMode == false, "automatic butterfly fly-off must end bflyHandMode")
	check(M.bflyFingerShadowEnt == nil and System.GetEntityByName(fshNameBefore) == nil,
		"finger contact shadow must be removed immediately when butterfly flies off Henry's finger")
	check(E.maps[M.bflyHandMap] == false, "bfly_hand actionmap disabled after automatic fly-off")
	local stoppedAuto = false
	for _, lyr in ipairs(player.stops) do
		if lyr == 8 then stoppedAuto = true end
	end
	check(stoppedAuto, "Henry lowered layer 8 hand pose when butterfly flew off")

	-- Also verify manual early lower (mbfly_lower) while perched on finger
	local b2 = M.BflySpawnOne("red_admiral", { code = "C", x = 300.0, y = 301.7, z = 25.0, lift = 1.35 }, M.Now())
	M.bflyPromptTarget = b2
	M.BflyOfferHand("manual_lower_test")
	E.advance(2600)
	check(b2.state == "on_finger", "second butterfly landed on finger")
	player.stops = {}
	Player.OnAction(player, "mbfly_lower", "press", 1)
	check(M.bflyHandMode == false, "mbfly_lower exited bflyHandMode")
	check(E.maps[M.bflyHandMap] == false, "bfly_hand actionmap disabled on exit")
	local stoppedManual = false
	for _, lyr in ipairs(player.stops) do
		if lyr == 8 then stoppedManual = true end
	end
	check(stoppedManual, "Henry stopped layer 8 hand pose on manual lower")
	check(b2.state == "flying", "butterfly launched back into flight on manual hand lower")
end)

case("bfly_save_reload_purges_entities", function(E, M, check)
	setupMeadow(E, M, 300.0, 300.0, 25.0, 14.0)
	local b = M.BflySpawnOne("red_admiral", { code = "C", x = 300.0, y = 301.7, z = 25.0, lift = 1.35 }, M.Now())
	check(b ~= nil and System.GetEntityByName(b.name) ~= nil, "spawned red_admiral")
	M.BflyOfferHand("test")
	check(M.bflyHandMode == true, "in hand mode before save")

	local saved = E.save()
	local ok, err = E.load(saved, { reload = true })
	check(ok == true, "save reloaded cleanly: " .. tostring(err))
	check(M.bflyHandMode == false, "OnLoad cleared bflyHandMode")
	check(#M.bflyActive == 0, "OnLoad cleared bflyActive")
	check(System.GetEntityByName(b.name) == nil, "OnLoad purged mn_bfly_ent_* entity to prevent .whs white box")
end)

case("bfly_wall_and_fence_obstacle_avoidance", function(E, M, check)
	setupMeadow(E, M, 200.0, 200.0, 50.0, 23.0)

	-- 1. Tall stone house wall at x = 202.5 (spanning y in [180..220]):
	--    - Cruising moths on Henry's side (x < 202.5) must NEVER cross x > 202.5
	--    - A lantern hidden behind the tall stone wall (x = 206.0) must NOT attract moths through the wall
	--    - A wall-mounted sconce lantern 10 cm in front of the wall (x = 202.40) is pushed out to safe standoff
	--      and orbited cleanly without ever clipping past x = 202.5!
	E.walls = {
		{ 202.5, 180.0, 202.5, 220.0 },
	}
	local hiddenLamp = System.SpawnEntity({
		class = "Light",
		name = "Light31[staticlights/lampWallRustic_behind]",
		position = { x = 206.0, y = 200.0, z = 51.80 },
		properties = {},
	})
	check(hiddenLamp ~= nil, "spawned lantern behind solid tall wall")

	M.UpdateButterflies(player:GetWorldPos())
	check(#M.bflyActive >= 2, "spawned night moths in walled alley")
	for _, m in ipairs(M.bflyActive) do
		check(m.pos.x < 202.45, "moth must spawn on player's side of wall, got x=" .. tostring(m.pos.x))
		check(not (m.anchor and m.anchor.ent == hiddenLamp), "moth must NOT target lantern through solid tall wall")
	end

	-- Force a butterfly & a moth to attempt flying directly toward x = 207.0 (through the tall stone wall):
	-- both must stop/deflect cleanly on the x < 202.5 side!
	local bfly = M.BflySpawnOne("peacock", { code = "C", x = 200.0, y = 200.0, z = 50.0, topZ = 50.8 }, M.Now())
	M.BflyStartFlight(bfly, { x = 207.0, y = 200.0, z = 51.2 }, M.Now(), false)
	for _ = 1, 80 do
		E.advance(60)
		check(bfly.pos.x <= 202.35, string.format("butterfly must never fly through tall wall (x=%.2f)", bfly.pos.x))
		for _, m in ipairs(M.bflyActive) do
			check(m.pos.x <= 202.35, string.format("cruising/flying moth must never cross tall wall (x=%.2f)", m.pos.x))
		end
	end

	-- Mount a wall sconce lantern 10 cm on Henry's side of the wall (x = 202.40):
	-- standoff pushes anchor to x <= 202.00 and orbiting moths sweep in front of the wall without crossing x = 202.5!
	local sconce = System.SpawnEntity({
		class = "Light",
		name = "Light31[staticlights/lampWallRustic_front]",
		position = { x = 202.40, y = 201.0, z = 51.85 },
		properties = {},
	})
	local sInfo = M.BflyInspectLightEntity(sconce, player)
	check(sInfo ~= nil and sInfo.x <= 202.02, string.format("wall sconce must stand off from wall, got x=%.2f", sInfo and sInfo.x or -1))
	local m1 = M.bflyActive[1]
	M.BflyStartFlight(m1, M.BflyPerchAnchor(sInfo), M.Now(), false)
	for _ = 1, 90 do
		E.advance(60)
		check(m1.pos.x <= 202.35, string.format("sconce-orbiting moth must never clip into wall behind sconce (x=%.2f)", m1.pos.x))
	end

	-- 2. Low garden fence (zMax = 51.15 m, i.e. 1.15 m tall at x = 202.5) during daytime:
	--    A butterfly flying from x = 200.5 to a flower at x = 204.5 on the other side of the low fence
	--    must plan an elevated Bezier arc OVER the fence (peak z > 51.35 m) instead of clipping through it!
	E.hour = 13.0
	E.walls = {
		{ 202.5, 180.0, 202.5, 220.0, zMax = 51.15 },
	}
	local jumper = M.BflySpawnOne("swallowtail", { code = "V", x = 200.5, y = 200.0, z = 50.0, topZ = 50.70 }, M.Now())
	M.BflyStartFlight(jumper, { x = 204.5, y = 200.0, z = 50.70, topZ = 50.70 }, M.Now(), false)
	M.BflyEnsureFastTick()
	local maxArcZ = 0
	for _ = 1, 70 do
		E.advance(60)
		if jumper.pos.z > maxArcZ then maxArcZ = jumper.pos.z end
		if math.abs(jumper.pos.x - 202.5) < 0.22 then
			check(jumper.pos.z > 51.15, string.format("butterfly crossing fence x=202.5 must be above fence top 51.15m, got z=%.2f", jumper.pos.z))
		end
	end
	check(maxArcZ > 51.35 and jumper.pos.x > 203.8,
		string.format("butterfly should hop cleanly over low fence to reach flower, maxZ=%.2f endX=%.2f", maxArcZ, jumper.pos.x))

	E.walls = nil
end)

case("bfly_all_environmental_light_sources_and_eave_sconces", function(E, M, check)
	setupMeadow(E, M, 196.0, 200.0, 50.0, 23.0)

	-- Simulate a medieval house wall at x = 202.5 with:
	--   * a 2.8 m overhanging roof eave (interior label true for x >= 199.7, open street for x < 199.7),
	--   * a static 0.24 m iron lantern cage around (202.35, 200.0) so rays to `ep` hit the cage at x = 202.23,
	--   * a roof surface above (`E.floorAt = 53.5` > `ep.z = 51.85`) verifying wall lanterns never snap onto roofs!
	E.interior = function(p)
		return p.x >= 199.7
	end
	E.walls = {
		{ 202.5, 180.0, 202.5, 220.0 }, -- house exterior stone wall
		-- static iron lantern cage around ep = (202.35, 200.0)
		{ 202.23, 199.88, 202.23, 200.12, zMin = 51.65, zMax = 52.05 },
		{ 202.23, 199.88, 202.47, 199.88, zMin = 51.65, zMax = 52.05 },
		{ 202.23, 200.12, 202.47, 200.12, zMin = 51.65, zMax = 52.05 },
	}
	E.floorAt = 53.50 -- roof overhang above sconce; street Henry is at z = 50.0

	-- 1. Exterior wall lantern inside static cage + under 2.8 m roof overhang
	local cagedWallLamp = System.SpawnEntity({
		class = "Light",
		name = "Light31[staticlights/lampWallRustic_eave]",
		position = { x = 202.35, y = 200.0, z = 51.85 },
		properties = { bActive = true, Radius = 3.5 },
	})
	cagedWallLamp.GetSlotCount = function() return 2 end
	cagedWallLamp.IsSlotLight = function(_, s) return s == 1 end
	cagedWallLamp.GetSlotWorldPos = function(_, s)
		if s == 1 then return { x = 202.35, y = 200.0, z = 51.85 } end
		return nil
	end
	local cwInfo = M.BflyInspectLightEntity(cagedWallLamp, player, 23.0)
	check(cwInfo ~= nil, "caged wall lantern under 2.8m roof eave must be detected")
	check(cwInfo.x < 202.05, string.format("anchor must stand outside static lantern cage (<202.05), got x=%.2f", cwInfo.x))
	check(math.abs(cwInfo.z - 51.85) < 0.03,
		string.format("wall lantern under roof must keep z=51.85 (never snap to roof 53.5!), got z=%.2f", cwInfo.z))
	check(M.BflyCanReachTarget({ x = 196.0, y = 200.0, z = 51.55 }, cwInfo, cagedWallLamp.id),
		"street moth/player must have unobstructed reach to standoff anchor outside lantern cage")

	-- 2. Deep indoor tavern lamp behind the house wall (`x = 205.2`, `2.7 m` behind `x = 202.5`) must be REJECTED
	local indoorTavernLamp = System.SpawnEntity({
		class = "Light",
		name = "Light33[staticlights/lampTavern1_indoor]",
		position = { x = 205.2, y = 200.0, z = 51.85 },
		properties = { bActive = true, Radius = 4.0 },
	})
	check(M.BflyInspectLightEntity(indoorTavernLamp, player, 23.0) == nil,
		"indoor tavern lamp behind closed house wall must be rejected")

	-- 3. Diverse KCD2 environmental light sources on the street side (`x < 199.7`)
	E.floorAt = 50.0
	local wallTorchProj = System.SpawnEntity({
		class = "Light",
		name = "Standard.Light_Torch_Projector1",
		position = { x = 202.15, y = 206.0, z = 52.35 },
		properties = { bActive = true, Radius = 8.0 },
	})
	local wallTorchPrefab = System.SpawnEntity({
		class = "RuntimePrefabAutoPhase",
		name = "torch_runtime_prefab[staticlights/torchWallRustic18_test]",
		position = { x = 202.38, y = 206.0, z = 52.12 },
		properties = {},
	})
	local fatwoodCresset = System.SpawnEntity({
		class = "Light",
		name = "Light20[staticlights/fatwood_a9_test]",
		position = { x = 202.25, y = 194.0, z = 51.90 },
		properties = { bActive = true, Radius = 3.5 },
	})
	local smithyForge = System.SpawnEntity({
		class = "Light",
		name = "light_forge[profession/blacksmith/smithy_workshop]",
		position = { x = 193.0, y = 205.0, z = 50.85 },
		properties = { bActive = true, Radius = 5.0 },
	})
	local glowingWindow = System.SpawnEntity({
		class = "Light",
		name = "window_ambient2[structures/living/houses/kutna_hora_house]",
		position = { x = 202.35, y = 211.0, z = 52.10 },
		properties = { bActive = true, Radius = 2.0 },
	})

	check(M.BflyInspectLightEntity(wallTorchProj, player, 23.0) ~= nil, "Standard.Light_Torch_Projector1 detected")
	check(M.BflyInspectLightEntity(wallTorchPrefab, player, 23.0) ~= nil, "RuntimePrefabAutoPhase wall torch detected")
	check(M.BflyInspectLightEntity(fatwoodCresset, player, 23.0) ~= nil, "fatwood pine-splint wall cresset detected")
	check(M.BflyInspectLightEntity(smithyForge, player, 23.0) ~= nil, "blacksmith forge light detected")
	check(M.BflyInspectLightEntity(glowingWindow, player, 23.0) ~= nil, "glowing night window light detected")

	-- 4. Non-source / inactive lights must be ignored
	local negDarkness = System.SpawnEntity({
		class = "Light", name = "negativ_light_underground_4",
		position = { x = 195.0, y = 198.0, z = 50.5 }, properties = { bActive = true, Radius = 20.0 },
	})
	local diceHelper = System.SpawnEntity({
		class = "Light", name = "Light1[Table/table_dice3]",
		position = { x = 195.0, y = 199.0, z = 50.8 }, properties = { bActive = true, Radius = 0.44 },
	})
	local offDayLight = System.SpawnEntity({
		class = "Light", name = "Light_tod_off",
		position = { x = 195.0, y = 201.0, z = 51.5 }, properties = { bActive = true, Radius = 4.0 },
	})
	offDayLight.GetSlotCount = function() return 2 end
	offDayLight.IsSlotLight = function() return false end -- turned off by Time-of-Day
	local unlitHearth = System.SpawnEntity({
		class = "RuntimePrefab", name = "Procedural/Fireplace/fireplace_off1_prc[Fireplace/fireplace_camp12]",
		position = { x = 194.0, y = 197.0, z = 50.2 }, properties = {},
	})
	check(M.BflyInspectLightEntity(negDarkness, player, 23.0) == nil, "negative underground darkness helper rejected")
	check(M.BflyInspectLightEntity(diceHelper, player, 23.0) == nil, "tiny dice-table helper light rejected")
	check(M.BflyInspectLightEntity(offDayLight, player, 23.0) == nil, "ToD-inactive Light (IsSlotLight==false) rejected")
	check(M.BflyInspectLightEntity(unlitHearth, player, 23.0) == nil, "fireplace_off RuntimePrefab rejected")

	-- 5. Multi-light coexistence: even when Henry AND an NPC watchman carry burning torches,
	--    fixed environmental lights (wall lantern, wall torch, fatwood, forge) still get moths!
	local henryTorch = System.SpawnEntity({
		class = "Torch", name = "torch_player_coexist",
		position = { x = 196.2, y = 200.3, z = 51.7 }, properties = {},
	})
	henryTorch.bIsBurning = true
	henryTorch.item = { GetEntityHoldingInHand = function() return player end }

	local guard = E.soul("kmis_watchman", { pos = { x = 190.0, y = 196.0, z = 50.0 } })
	local guardTorch = System.SpawnEntity({
		class = "Torch", name = "torch_guard_coexist",
		position = { x = 190.2, y = 196.2, z = 51.7 }, properties = {},
	})
	guardTorch.bIsBurning = true
	guardTorch.item = { GetEntityHoldingInHand = function() return guard end }

	M.UpdateButterflies(player:GetWorldPos())
	M.UpdateButterflies(player:GetWorldPos())
	local onEnvFixed, onHenry = 0, 0
	for _, m in ipairs(M.bflyActive) do
		if m.anchor and m.anchor.isLight then
			if m.anchor.ent == henryTorch then
				onHenry = onHenry + 1
			elseif not m.anchor.isHeld then
				onEnvFixed = onEnvFixed + 1
			end
		end
	end
	check(onEnvFixed >= 3, string.format("fixed environmental wall lights must get moths alongside held torches, got %d", onEnvFixed))
	check(onHenry >= 1 and onHenry <= 2, string.format("Henry's held torch should get 1..2 moths without starving wall lights, got %d", onHenry))

	-- Advance 4s and confirm moths on fixed wall sconces do NOT abandon them for the guard's or Henry's already-occupied torch
	E.advance(4000)
	local stillEnvFixed = 0
	for _, m in ipairs(M.bflyActive) do
		if m.anchor and m.anchor.isLight and not m.anchor.isHeld then
			stillEnvFixed = stillEnvFixed + 1
		end
	end
	check(stillEnvFixed >= 3, string.format("moths on wall sconces must remain around fixed lights, got %d", stillEnvFixed))

	-- 6. Walking right up under the 2.8 m overhanging roof eave (`x = 200.8 >= 199.7`, where `M.Indoors(pp) == true`!)
	--    to inspect the wall-mounted lantern/torch up close must NOT despawn the active moths, whereas walking
	--    deep inside the closed building (`x = 206.0 > 202.5` behind the wall) DOES clean them up!
	player:SetWorldPos({ x = 200.8, y = 200.0, z = 50.0 })
	M.UpdateButterflies(player:GetWorldPos())
	E.advance(500)
	check(#M.bflyActive >= 4,
		"standing under an exterior roof eave/arcade next to wall sconces must keep moths active, got " .. tostring(#M.bflyActive))

	player:SetWorldPos({ x = 206.5, y = 200.0, z = 50.0 })
	M.UpdateButterflies(player:GetWorldPos())
	check(#M.bflyActive == 0, "entering closed indoor room behind stone wall must clean up outdoor moths")

	-- 7. Duplicate entity-name regression guard: KCD2 spawns dozens of wall torches all sharing the exact
	--    non-unique name `"Standard.Light_Torch_Projector1"`. Verify `BflyRefreshLightAnchor` looks up by
	--    unique `ent.id` first so a moth orbiting wallTorchB is NEVER evicted by `GetEntityByName` returning wallTorchA!
	E.interior = false
	player:SetWorldPos({ x = 196.0, y = 206.0, z = 50.0 })
	local dupTorchFar = System.SpawnEntity({
		class = "Light",
		name = "Standard.Light_Torch_Projector1_far",
		position = { x = 800.0, y = 800.0, z = 90.0 },
		properties = { bActive = true, Radius = 8.0 },
	})
	dupTorchFar.GetName = function() return "Standard.Light_Torch_Projector1" end
	check(dupTorchFar ~= wallTorchProj, "spawned second wall torch with duplicate name")
	-- Simulate GetEntityByName("Standard.Light_Torch_Projector1") returning the distant duplicate torch
	local origGetByName = System.GetEntityByName
	System.GetEntityByName = function(nm)
		if nm == "Standard.Light_Torch_Projector1" then return dupTorchFar end
		return origGetByName(nm)
	end
	local wtInfo = M.BflyInspectLightEntity(wallTorchProj, player, 23.0)
	local wtMoth = M.BflySpawnOne("garden_tiger", wtInfo, M.Now())
	check(wtMoth ~= nil and wtMoth.state == "orbit_light", "spawned moth on wallTorchProj")
	E.advance(1000)
	check(wtMoth.state == "orbit_light" and wtMoth.anchor.ent == wallTorchProj,
		"moth must keep orbiting wallTorchProj even when GetEntityByName returns a distant duplicate-named torch")
	System.GetEntityByName = origGetByName

	E.interior = nil
	E.walls = nil
end)

case("bfly_shared_ambient_entity_cap_and_furthest_fade_out", function(E, M, check)
	setupMeadow(E, M, 500.0, 500.0, 40.0, 22.5)
	check(M.ambientMaxEntities == 5, "default shared ambient entity limit should be 5, got " .. tostring(M.ambientMaxEntities))

	-- 1. Mixed wildlife pool (moths, butterflies, plus simulated future frog & grass_snake entities):
	--    Spawning > 5 entities must immediately start fading out the FURTHEST entities from Henry,
	--    smoothly ramping material opacity (1 -> 0) and scale before removing them within ~0.5 s!
	local frogFar = System.SpawnEntity({
		class = "BasicEntity", name = "mn_frog_ent_1",
		position = { x = 500.0, y = 518.0, z = 40.0 }, properties = {},
	})
	local frogRec = M.RegisterAmbientEntity({
		id = 9001, name = "mn_frog_ent_1", ent = frogFar, kind = "frog",
		pos = { x = 500.0, y = 518.0, z = 40.0 }, scale = 1.0,
	}, player:GetWorldPos(), M.Now())

	local snakeMid = System.SpawnEntity({
		class = "BasicEntity", name = "mn_snake_ent_1",
		position = { x = 500.0, y = 514.0, z = 40.0 }, properties = {},
	})
	local snakeRec = M.RegisterAmbientEntity({
		id = 9002, name = "mn_snake_ent_1", ent = snakeMid, kind = "grass_snake",
		pos = { x = 500.0, y = 514.0, z = 40.0 }, scale = 1.0,
	}, player:GetWorldPos(), M.Now())

	-- Add 3 butterflies/moths at 9m, 6m, 4m -> hits exact cap of 5 active entities, none fading yet!
	local b9 = M.BflySpawnOne("peacock", { code = "C", x = 500.0, y = 509.0, z = 40.0, topZ = 40.8 }, M.Now())
	local b6 = M.BflySpawnOne("swallowtail", { code = "V", x = 500.0, y = 506.0, z = 40.0, topZ = 40.8 }, M.Now())
	local b4 = M.BflySpawnOne("garden_tiger", { code = "A", x = 500.0, y = 504.0, z = 41.6, topZ = 41.6, isAir = true }, M.Now())
	check(M.AmbientActiveCount() == 5, "expected 5 active ambient wildlife entities at cap")
	check(not frogRec.fadingOut and not snakeRec.fadingOut, "no entities should fade while <= 5")

	-- Spawn 2 closer butterflies at 2.5m and 1.8m: because butterflies/moths have the lowest priority,
	-- the 2 furthest BUTTERFLIES (`b9` at 9m and `b6` at 6m) must fade out first while the higher-priority
	-- frog (18m) and grass snake (14m) stay active!
	local b25 = M.BflySpawnOne("red_admiral", { code = "C", x = 500.0, y = 502.5, z = 40.0, topZ = 40.8 }, M.Now())
	local b18 = M.BflySpawnOne("common_blue", { code = "H", x = 500.0, y = 501.8, z = 40.0, topZ = 40.6 }, M.Now())
	check(b25 ~= nil and b18 ~= nil, "spawned two closer butterflies")
	check(M.AmbientActiveCount() == 5, "non-fading active count must never exceed 5")
	check(b9.fadingOut == true and b6.fadingOut == true,
		"the two furthest low-priority butterflies (9m, 6m) must be chosen to fade out first")
	check(not frogRec.fadingOut and not snakeRec.fadingOut and not b4.fadingOut and not b25.fadingOut and not b18.fadingOut,
		"higher-priority wildlife (frog, grass_snake) and closer 3 butterflies/moths must remain active")
	check(b9.ent.matCloned == 0, "fading entity must CloneMaterial(0) before adjusting opacity")

	-- Advance mid-fade (200 ms into 450 ms fade): opacity should be strictly between 0 and 1, entity still smoothly visible
	local b9Name, b6Name = b9.name, b6.name
	E.advance(200)
	local midOpacity = b9.ent:GetMaterialFloat(0, 0, "opacity")
	check(midOpacity > 0.10 and midOpacity < 0.90,
		string.format("expected mid-fade opacity in (0.10..0.90), got %.2f", midOpacity))
	check(System.GetEntityByName(b9Name) ~= nil, "fading entity still present mid-fade")

	-- Advance past 450 ms fade duration: both furthest butterflies must be completely removed from the world!
	E.advance(350)
	check(System.GetEntityByName(b9Name) == nil and System.GetEntityByName(b6Name) == nil,
		"furthest faded-out entities must disappear and be removed after ~0.45s")
	local activeAfter, totalAfter = M.AmbientActiveCount()
	check(activeAfter == 5 and totalAfter == 5,
		string.format("pool must settle to exactly 5 total entities, got active=%d total=%d", activeAfter, totalAfter))
	M.BflyRemoveEntity(frogFar)
	M.BflyRemoveEntity(snakeMid)

	-- 2. Live wl1 wall-torch scenario: 5 moths are initially occupied at distant lamps (11..16 m behind Henry)
	--    and NPC villagers' torches; Henry turns off his own torch and faces a wall-mounted torch 1.1 m ahead.
	--    `UpdateButterflies` must fade out the furthest distant/NPC moth and populate the 1.1 m wall torch!
	M.CleanupAllButterflies("wall_torch_rebalance_test")
	player:SetWorldPos({ x = 500.0, y = 500.0, z = 40.0 })
	player:SetDirectionVector({ x = 0, y = 1, z = 0 })

	for idx = 1, 4 do
		System.SpawnEntity({
			class = "Light",
			name = "Light_distant_" .. tostring(idx),
			position = { x = 500.0 + idx * 1.5, y = 486.0 - idx * 1.2, z = 41.8 }, -- 14..19m behind Henry!
			properties = { bActive = true, Radius = 3.5 },
		})
	end
	local npc = E.soul("kmis_villager_torch", { pos = { x = 503.0, y = 496.0, z = 40.0 } })
	local npcTorch = System.SpawnEntity({
		class = "Torch", name = "torch_npc_walker",
		position = { x = 503.2, y = 496.2, z = 41.6 }, properties = {},
	})
	npcTorch.bIsBurning = true
	npcTorch.item = { GetEntityHoldingInHand = function() return npc end }

	M.UpdateButterflies(player:GetWorldPos())
	M.UpdateButterflies(player:GetWorldPos())
	check(M.AmbientActiveCount() == 5, "all 5 slots initially filled by distant lights + NPC torch")

	-- Now spawn/approach a burning wall-mounted torch 1.1 m dead ahead of Henry (with Henry's own torch OFF!)
	local closeWallTorch = System.SpawnEntity({
		class = "Light",
		name = "Standard.Light_Torch_Projector1",
		position = { x = 500.0, y = 501.1, z = 41.75 },
		properties = { bActive = true, Radius = 8.0 },
	})
	M.UpdateButterflies(player:GetWorldPos())
	check(M.AmbientActiveCount() <= 5, "active count must stay <= 5 during close wall-torch rebalance")
	check(M.BflyCountMothsAtLight({ x = 500.0, y = 501.1, z = 41.75, ent = closeWallTorch }) >= 1,
		"wall-mounted torch 1.1m in front of Henry (with player torch off) must immediately receive an orbiting moth")

	E.advance(600)
	local _, settledTotal = M.AmbientActiveCount()
	check(settledTotal <= 5, "total spawned entities must settle <= 5 after furthest moth finishes 0.45s fade-out")
	check(M.BflyCountMothsAtLight({ x = 500.0, y = 501.1, z = 41.75, ent = closeWallTorch }) >= 1,
		"moth must stay orbiting the close wall-mounted torch without being stolen by NPC torches")

	M.CleanupAllButterflies("done_cap_test")
end)

case("bfly_two_sided_dorsal_and_ventral_wing_materials", function(_, M, check)
	local ioMod = rawget(_G, "io")
	if type(ioMod) ~= "table" or ioMod.open == nil then return end
	local checked = 0
	for slug, _ in pairs(M.bflySpecies) do
		local path = "mod/assets/pak/Objects/characters/animals/moonshine_butterfly/moonshine_" .. slug .. ".mtl"
		local f = ioMod.open(path, "r")
		if f == nil then
			path = "../" .. path
			f = ioMod.open(path, "r")
		end
		check(f ~= nil, "expected species .mtl on disk for " .. slug)
		if f ~= nil then
			local txt = f:read("*a")
			f:close()
			local d1 = tonumber(string.match(txt, 'Name="SubMtl1"[^>]-Diffuse="([%d%.]+),'))
			local d2 = tonumber(string.match(txt, 'Name="SubMtl2"[^>]-Diffuse="([%d%.]+),'))
			check(d1 ~= nil and d1 <= 0.56,
				slug .. " SubMtl1 dorsal Diffuse should be toned down (<= 0.56) so normal maps show variations, got " .. tostring(d1))
			local sub2Shader = string.match(txt, 'Name="SubMtl2"[^>]-Shader="([^"]+)"')
			check(sub2Shader == "Illum",
				slug .. " SubMtl2 must use matte Illum (not Vegetation %LEAVES, which washes flapping wings out white), got " .. tostring(sub2Shader))
			check(d2 ~= nil and d2 > d1 and d2 <= 0.60,
				slug .. " SubMtl2 ventral Diffuse must gently exceed dorsal Diffuse (" .. tostring(d2) .. " vs " .. tostring(d1) .. ") without washing out")
			local spec2 = string.match(txt, 'Name="SubMtl2"[^>]-Specular="([^"]+)"')
			check(spec2 == "0,0,0",
				slug .. " SubMtl2 must set Specular=\"0,0,0\" so f90 grazing sky Fresnel stays 0 at middle distance, got " .. tostring(spec2))
			local mf1 = tonumber(string.match(txt, 'Name="SubMtl1"[^>]-MtlFlags="(%d+)"'))
			local mf2 = tonumber(string.match(txt, 'Name="SubMtl2"[^>]-MtlFlags="(%d+)"'))
			check(mf1 ~= nil and (mf1 % 64) >= 32 and mf2 ~= nil and (mf2 % 64) >= 32,
				slug .. " SubMtl1/SubMtl2 MtlFlags must set MTL_FLAG_NOSHADOW (0x20 = 32), got " .. tostring(mf1) .. "/" .. tostring(mf2))
			local ind2 = tonumber(string.match(txt, 'Name="SubMtl2".-IndirectColor="([%d%.]+),'))
			check(ind2 ~= nil and ind2 >= 0.50 and ind2 <= 0.70,
				slug .. " SubMtl2 IndirectColor must lift shadow ambient without boosting direct sun, got " .. tostring(ind2))
			checked = checked + 1
		end
	end
	check(checked == 10, "verified two-sided dorsal/ventral .mtl parameters across all 10 species")
	check(M.bflySwarmSpot == nil, "2D white butterfly_diff.tif particle swarm must stay disabled")
	if ioMod ~= nil and ioMod.open ~= nil then
		local pf = ioMod.open("mod/assets/pak/Textures/particles/butterfly_diff.dds", "rb")
			or ioMod.open("../mod/assets/pak/Textures/particles/butterfly_diff.dds", "rb")
		check(pf ~= nil, "expected blank Textures/particles/butterfly_diff.dds override to suppress vanilla glowing-white 2D sprite butterflies")
		if pf ~= nil then pf:close() end
	end
end)

case("bfly_non_herb_colorful_flowers_and_runtime_entities_spawn_butterflies", function(E, M, check)
	setupMeadow(E, M, -450.0, -450.0, 50.0, 13.0)

	-- 1. Verify spatial flower index includes non-pickable colorful flower classes (B: blue cornflower/chicory,
	-- K: clover/campion, W: violet wildflowers/heather/teasel, Y: buttercup/rapeseed/mustard, G: rosebushes/gardens)
	local rawTbl = rawget(_G, "MoonshineButterflyFlowers")
	check(type(rawTbl) == "table", "expected MoonshineButterflyFlowers loaded")
	for _, code in ipairs({ "B", "K", "W", "Y", "G" }) do
		check(type(M.bflyPlantVisitors[code]) == "table" and #M.bflyPlantVisitors[code] >= 3,
			"expected diurnal butterfly visitor roster for non-herb flower code " .. code)
		check(string.find(rawTbl.kutnohorsko or "", "\n" .. code .. " ", 1, true) ~= nil
			or string.sub(rawTbl.kutnohorsko or "", 1, 2) == (code .. " "),
			"expected non-herb flower code " .. code .. " present in kutnohorsko flower index")
	end

	-- 2. Verify a standalone courtyard rosebush / non-pickable wildflower entity spawns butterflies even in an empty bucket,
	--    attaching directly onto the rotated 3D bloom head (NOT `(0, 0)` stem trunk) with open-wing basking & stem wind sway!
	M.bflyDynFlowerScanAt = 0
	local rose = System.SpawnEntity({
		class = "BasicEntity",
		name = "courtyard_rosa_a_1",
		position = { x = -447.0, y = -446.5, z = 50.0 },
		orientation = { x = 1, y = 0, z = 0 }, -- facing +X -> right is (0, -1)
		properties = { object_Model = "Objects/natural/vegetation/bushes/rosa/rosa_a.cgf" },
	})
	local violetClump = System.SpawnEntity({
		class = "BasicEntity",
		name = "meadow_wild_flowers_violet_1",
		position = { x = -452.5, y = -446.0, z = 50.0 },
		orientation = { x = 0, y = 1, z = 0 }, -- facing +Y -> local (-0.027, +0.662, 0.893) maps to (-452.527, -445.338, 50.893)
		properties = { object_Model = "Objects/natural/vegetation/grass/grass_groups/wild_flowers_violet.cgf" },
	})
	check(rose ~= nil and violetClump ~= nil, "spawned non-pickable flower props")

	local nearby = M.BflyNearbyFlowers(player:GetWorldPos(), 1.0, 15.0)
	check(#nearby == 2, "expected 2 runtime non-pickable flower entities detected, got " .. tostring(#nearby))
	local foundVioletBloom = false
	for _, fp in ipairs(nearby) do
		if fp.code == "W" then
			check(math.abs(fp.x - (-452.527)) < 0.02 and math.abs(fp.y - (-445.338)) < 0.02 and math.abs(fp.z - 50.893) < 0.02,
				string.format("violet wildflower clump must attach to exact local bloom head (-0.027, +0.662, +0.893), got (%.3f, %.3f, %.3f)", fp.x, fp.y, fp.z))
			foundVioletBloom = true
		end
	end
	check(foundVioletBloom, "verified rotated 3D bloom attachment on violet wildflower clump")

	-- Also verify low-bloom landing (e.g. 0.16 m purple heather) stays right on the bloom without BflySafeStepMove +0.22 m float!
	local lowHeatherAnchor = { x = -449.0, y = -447.0, z = 50.16, topZ = 50.16, lift = 0.16, code = "W" }
	local lowBlue = M.BflySpawnOne("common_blue", { code = "B", x = -450.0, y = -448.0, z = 50.55, topZ = 50.55, lift = 0.45 }, M.Now())
	check(lowBlue.spec.perchClip == "bfly_perch_bask", "common_blue must default to visible open-wing bfly_perch_bask on blooms")
	M.BflyStartFlight(lowBlue, lowHeatherAnchor, M.Now(), false)
	local flMs = math.floor((lowBlue.flight.dur + 0.25) * 1000)
	E.advance(flMs)
	check(lowBlue.state == "perched", "common_blue landed on low heather bloom")
	check(math.abs(lowBlue.pos.z - 50.16) < 0.015,
		string.format("landed butterfly must touch exact 50.16m bloom without +0.22m floor push, got z=%.3f", lowBlue.pos.z))
	local swayMinX, swayMaxX = 1e9, -1e9
	for _ = 1, 25 do
		E.advance(120)
		if lowBlue.pos.x < swayMinX then swayMinX = lowBlue.pos.x end
		if lowBlue.pos.x > swayMaxX then swayMaxX = lowBlue.pos.x end
		check(math.sqrt((lowBlue.pos.x - lowHeatherAnchor.x) ^ 2 + (lowBlue.pos.y - lowHeatherAnchor.y) ^ 2) <= 0.015,
			"perched butterfly must remain attached within <=15mm of bloom head during wind sway")
	end
	check((swayMaxX - swayMinX) > 0.0005, "perched butterfly should gently sway with flower stem")
	M.CleanupAllButterflies("done_low_bloom_test")

	-- Verify `System.GetCurrTime()` (`_time`) shader-clock wind tracking on flexible vs rigid (`bendK = 0`) flower blooms,
	-- keeping oscillation within the measured 4-14 mm botanical petal crown so perched butterflies never skate off the bloom!
	local origGetWind = System.GetWind
	System.GetWind = function() return { x = 0.50, y = -1.50, z = 0.0 } end
	local rigidAnchor = M.BflyPerchAnchor({ code = "W", x = -450.0, y = -447.0, z = 50.85, topZ = 50.85, lift = 0.75, bendK = 0.0 })
	local flexAnchor = M.BflyPerchAnchor({ code = "M", x = -448.0, y = -447.0, z = 50.65, topZ = 50.65, lift = 0.60, bendK = 0.045 })
	local rx0, ry0, _ = M.BflyBloomSwayOffset(rigidAnchor, 0.0)
	local fx0, fy0, fz0 = M.BflyBloomSwayOffset(flexAnchor, 0.0)
	check(rx0 == 0.0 and ry0 == 0.0,
		"rigid bendK=0 flower clump must have zero artificial wind drift")
	check(fx0 > 0.008 and fy0 < -0.028 and fz0 < 0.0,
		string.format("flexible flower stem must track downwind arc (+x, -y, -z), got (%.4f, %.4f, %.4f)", fx0, fy0, fz0))

	local windyBfly = M.BflySpawnOne("swallowtail", { code = "B", x = -448.0, y = -447.0, z = 50.65, topZ = 50.65, lift = 0.60, bendK = 0.076 }, M.Now())
	windyBfly.state = "perched"
	windyBfly.stateUntil = M.Now() + 10.0
	local minY, maxY = 1e9, -1e9
	for _ = 1, 35 do
		E.advance(120)
		if windyBfly.pos.y < minY then minY = windyBfly.pos.y end
		if windyBfly.pos.y > maxY then maxY = windyBfly.pos.y end
	end
	local spanY = maxY - minY
	check(spanY >= 0.004 and spanY <= 0.016,
		string.format("perched butterfly on windy flower must gently sway 4-16 mm inside the blossom crown (never frozen or skating off petals), got %.4f m", spanY))
	M.CleanupAllButterflies("done_windy_sway_test")
	System.GetWind = origGetWind

	M.UpdateButterflies(player:GetWorldPos())
	check(#M.bflyActive == 2, "expected butterflies to spawn on non-pickable rosebush and violet wildflower clump, got " .. tostring(#M.bflyActive))
	for _, b in ipairs(M.bflyActive) do
		check(not b.spec.nocturnal, "expected diurnal butterfly on daytime flower")
	end
	M.CleanupAllButterflies("done_non_herb_test")
end)

case("butterfly_moths_keep_moving_after_save_load_timer_wipe", function(E, M, check)
	-- Regression test: CryEngine wipes all `Script.SetTimer` callbacks when a save finishes loading.
	-- Previously, `bflyTickRunning` stayed `true` across `CleanupAllButterflies("load")` and/or a raw
	-- `Script.SetTimer` wipe, causing newly spawned night moths to flap in place without ever stepping!
	setupMeadow(E, M, 200.0, 200.0, 50.0, 23.0)

	-- 1. Spawn active moths so `bflyTickRunning == true`, then simulate save-load timer wipe + CleanupAllButterflies("load")
	M.UpdateButterflies(player:GetWorldPos())
	check(#M.bflyActive >= 1 and M.bflyTickRunning == true, "initial night moths spawned with fast-tick armed")
	E.timers = {}
	M.CleanupAllButterflies("load")
	check(M.bflyTickRunning == false, "CleanupAllButterflies('load') must clear bflyTickRunning")

	-- Spawn post-load moths and verify they actively move from their initial positions!
	M.UpdateButterflies(player:GetWorldPos())
	check(#M.bflyActive >= 1, "post-load night moths spawned")
	local m1 = M.bflyActive[1]
	local x0, y0, z0 = m1.pos.x, m1.pos.y, m1.pos.z
	E.advance(1200)
	local moved1 = math.sqrt((m1.pos.x - x0) ^ 2 + (m1.pos.y - y0) ^ 2 + (m1.pos.z - z0) ^ 2)
	check(moved1 > 0.15 and (m1.lastStepAt or 0) > 0,
		string.format("moth must actively fly/orbit after save-load cleanup (moved=%.3fm, lastStepAt=%s)", moved1, tostring(m1.lastStepAt)))

	-- 2. Simulate an unannounced mid-stream `Script.SetTimer` wipe (`E.timers = {}` while `bflyTickRunning == true`!)
	--    and verify the next `UpdateButterflies` self-heals the stale timer chain and resumes movement!
	E.timers = {}
	E.now = E.now + 1000
	local x1, y1, z1 = m1.pos.x, m1.pos.y, m1.pos.z
	M.UpdateButterflies(player:GetWorldPos())
	E.advance(1200)
	local moved2 = math.sqrt((m1.pos.x - x1) ^ 2 + (m1.pos.y - y1) ^ 2 + (m1.pos.z - z1) ^ 2)
	check(moved2 > 0.15,
		string.format("moth must self-heal and resume flying after raw Script.SetTimer wipe (moved=%.3fm)", moved2))
	M.CleanupAllButterflies("done_moth_timer_wipe_test")
end)

return { cases = cases, order = order }
