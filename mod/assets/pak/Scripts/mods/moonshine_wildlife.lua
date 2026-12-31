-- Central Bohemian Ambient Wildlife for Moonshine (mod/WILDLIFE_PLAN.md).
--   Phase 1A (Odonata):    Beautiful Demoiselle, Emperor Dragonfly, Broad-Bodied Chaser
--   Phase 1B (Amphibians): Edible Water Frog, Marsh Frog, European Fire Salamander
--   Phase 2  (Reptiles):   Grass Snake, Slow Worm, European Adder, Sand Lizard, Wall Lizard
--   Phase 3  (Arachnids):  Cross Orb-Weaver (+ radial silk web), Barn/Cellar Funnel-Weaver
--   Phase 4  (Mammals & Glow-Worms): Northern White-Breasted Hedgehog, Eurasian Red Squirrel
--                                    (rufous + dark Bohemian morph), Midsummer Glow-Worm
--
-- Shares `Moonshine.ambientPool` (`Moonshine.ambientMaxEntities = 5`, `0.45s` smooth fade-out)
-- and zero-world-shadow invariants (`M.BflyDisableWorldShadows`) with `moonshine_butterflies.lua`.

local M = rawget(_G, "Moonshine")
if type(M) ~= "table" then return end

M.wlifeEnabled = (M.wlifeEnabled ~= false)
M.wlifeOdonataBaseSpanMm = 70.0
M.wlifeMaxOdonata = 3
M.wlifeMaxIndoorWebs = 3
M.wlifeMaxOutdoorWebs = 2
M.wlifeWaterScanRadius = 15.5
M.wlifeDespawnM = 25.0
M.wlifeTickMs = 20

M.wlifeOdonataSpecies = {
	demoiselle = {
		cdf = "Objects/characters/animals/moonshine_odonata/moonshine_demoiselle.cdf",
		spanMm = 62.0,
		suborder = "zygoptera",
		dartSpeed = 1.45,
		perchClip = "demoiselle_perch",
		hoverClip = "odonata_hover",
		dartClip = "odonata_hover",
		perchChance = 0.58,
		hoverChance = 0.18,
	},
	emperor_dragonfly = {
		cdf = "Objects/characters/animals/moonshine_odonata/moonshine_emperor_dragonfly.cdf",
		spanMm = 102.0,
		suborder = "anisoptera",
		dartSpeed = 3.85,
		perchClip = "dragonfly_perch",
		hoverClip = "odonata_hover",
		dartClip = "odonata_fly_dart",
		perchChance = 0.18,
		hoverChance = 0.44,
	},
	broad_bodied_chaser = {
		cdf = "Objects/characters/animals/moonshine_odonata/moonshine_broad_bodied_chaser.cdf",
		spanMm = 74.0,
		suborder = "anisoptera",
		dartSpeed = 3.05,
		perchClip = "dragonfly_perch",
		hoverClip = "odonata_hover",
		dartClip = "odonata_fly_dart",
		perchChance = 0.44,
		hoverChance = 0.30,
	},
}

M.wlifeAmphibianSpecies = {
	edible_frog = {
		cdf = "Objects/characters/animals/moonshine_amphibian/moonshine_edible_frog.cdf",
		scale = 1.0,
		kind = "frog",
		idleClip = "frog_idle",
		jumpClip = "frog_jump",
		walkClip = "frog_walk",
	},
	marsh_frog = {
		cdf = "Objects/characters/animals/moonshine_amphibian/moonshine_marsh_frog.cdf",
		scale = 1.15,
		kind = "frog",
		idleClip = "frog_idle",
		jumpClip = "frog_jump",
		walkClip = "frog_walk",
	},
	fire_salamander = {
		cdf = "Objects/characters/animals/moonshine_amphibian/moonshine_fire_salamander.cdf",
		scale = 1.0,
		kind = "salamander",
		idleClip = "salamander_idle",
		walkClip = "salamander_walk",
		walkSpeed = 0.038,
		halfSpan = 0.09,
	},
}

M.wlifeReptileSpecies = {
	grass_snake = {
		cdf = "Objects/characters/animals/moonshine_reptile/moonshine_grass_snake.cdf",
		scale = 1.0,
		kind = "snake",
		canSwim = true,
		idleClip = "natrix_idle",
		moveClip = "natrix_slither",
		moveSpeed = 0.40,
		halfSpan = 0.28,
	},
	slow_worm = {
		cdf = "Objects/characters/animals/moonshine_reptile/moonshine_slow_worm.cdf",
		scale = 0.50,
		kind = "snake",
		canSwim = false,
		idleClip = "natrix_idle",
		moveClip = "natrix_slither",
		moveSpeed = 0.19,
		halfSpan = 0.16,
	},
	adder = {
		cdf = "Objects/characters/animals/moonshine_reptile/moonshine_adder.cdf",
		scale = 1.0,
		kind = "snake",
		canSwim = false,
		idleClip = "vipera_idle",
		moveClip = "vipera_slither",
		moveSpeed = 0.34,
		halfSpan = 0.22,
	},
	sand_lizard = {
		cdf = "Objects/characters/animals/moonshine_reptile/moonshine_sand_lizard.cdf",
		scale = 1.08,
		kind = "lizard",
		idleClip = "lizard_idle",
		moveClip = "lizard_walk",
		walkSpeed = 0.28,
		dartSpeed = 1.75,
		halfSpan = 0.08,
	},
	wall_lizard = {
		cdf = "Objects/characters/animals/moonshine_reptile/moonshine_wall_lizard.cdf",
		scale = 1.0,
		kind = "lizard",
		idleClip = "lizard_idle",
		moveClip = "lizard_walk",
		walkSpeed = 0.30,
		dartSpeed = 1.85,
		halfSpan = 0.075,
	},
}

M.wlifeSpiderSpecies = {
	cross_spider = {
		cdf = "Objects/characters/animals/moonshine_spider/moonshine_cross_spider.cdf",
		webCgf = "Objects/characters/animals/moonshine_spider/moonshine_orb_web.cgf",
		webMtl = "Objects/characters/animals/moonshine_spider/moonshine_orb_web",
		webVariants = {
			{ mtl = "Objects/characters/animals/moonshine_spider/moonshine_orb_web",    hubU = 0.50, hubV = 0.46 },
			{ mtl = "Objects/characters/animals/moonshine_spider/moonshine_orb_web_v2", hubU = 0.39, hubV = 0.41 },
			{ mtl = "Objects/characters/animals/moonshine_spider/moonshine_orb_web_v3", hubU = 0.56, hubV = 0.37 },
			{ mtl = "Objects/characters/animals/moonshine_spider/moonshine_orb_web_v4", hubU = 0.45, hubV = 0.51 },
		},
		cornerWebCgf = "Objects/characters/animals/moonshine_spider/moonshine_orb_web_corner.cgf",
		cornerWebMtl = "Objects/characters/animals/moonshine_spider/moonshine_orb_web_corner",
		cornerWebVariants = {
			{ mtl = "Objects/characters/animals/moonshine_spider/moonshine_orb_web_corner",    hubU = 0.24, hubV = 0.24 },
			{ mtl = "Objects/characters/animals/moonshine_spider/moonshine_orb_web_corner_v2", hubU = 0.30, hubV = 0.18 },
			{ mtl = "Objects/characters/animals/moonshine_spider/moonshine_orb_web_corner_v3", hubU = 0.18, hubV = 0.31 },
			{ mtl = "Objects/characters/animals/moonshine_spider/moonshine_orb_web_corner_v4", hubU = 0.22, hubV = 0.22 },
		},
		scale = 1.0,
		kind = "orb",
		idleClip = "spider_idle",
		walkClip = "spider_walk",
	},
	house_spider = {
		cdf = "Objects/characters/animals/moonshine_spider/moonshine_house_spider.cdf",
		scale = 1.15,
		kind = "funnel",
		idleClip = "spider_idle",
		walkClip = "spider_walk",
		scurrySpeed = 0.55,
	},
}

M.wlifeMammalSpecies = {
	hedgehog = {
		cdf = "Objects/characters/animals/moonshine_mammal/moonshine_hedgehog.cdf",
		scale = 1.0,
		kind = "hedgehog",
		walkClip = "hedgehog_walk",
		curlClip = "hedgehog_curl",
		ballClip = "hedgehog_ball_idle",
		walkSpeed = 0.18,
		halfSpan = 0.11,
	},
	red_squirrel = {
		cdf = "Objects/characters/animals/moonshine_mammal/moonshine_red_squirrel.cdf",
		scale = 1.0,
		kind = "squirrel",
		idleClip = "squirrel_idle",
		eatClip = "squirrel_eat",
		runClip = "squirrel_run",
		walkClip = "squirrel_walk",
		boundSpeed = 2.60,
		climbSpeed = 2.15,
		halfSpan = 0.13,
	},
	dark_squirrel = {
		cdf = "Objects/characters/animals/moonshine_mammal/moonshine_dark_squirrel.cdf",
		scale = 1.0,
		kind = "squirrel",
		idleClip = "squirrel_idle",
		eatClip = "squirrel_eat",
		runClip = "squirrel_run",
		walkClip = "squirrel_walk",
		boundSpeed = 2.60,
		climbSpeed = 2.15,
		halfSpan = 0.13,
	},
	glowworm = {
		cgf = "Objects/characters/animals/moonshine_mammal/moonshine_glowworm.cgf",
		mtl = "Objects/characters/animals/moonshine_mammal/moonshine_glowworm",
		scale = 1.0,
		kind = "glowworm",
	},
}

M.wlifeSeq = M.wlifeSeq or 0
M.wlifeSfxSeq = M.wlifeSfxSeq or 0
M.wlifeLastSound = M.wlifeLastSound or nil
M.wlifeActive = M.wlifeActive or {}
M.wlifeEntities = M.wlifeEntities or {}
M.wlifeTickRunning = false
M.wlifeWaterCache = nil
M.wlifeWaterScanAt = 0
M.wlifeWaterOrigin = nil

local function wlifeTimer(ms, fn)
	Script.SetTimer(ms, function()
		pcall(fn)
	end)
end

local function wlifeRand(lo, hi)
	if hi <= lo then return lo end
	return lo + math.random() * (hi - lo)
end

local function wlifeNorm3(v)
	local l = math.sqrt((v.x or 0) ^ 2 + (v.y or 0) ^ 2 + (v.z or 0) ^ 2)
	if l < 1e-6 then return { x = 0, y = 1, z = 0 } end
	return { x = v.x / l, y = v.y / l, z = v.z / l }
end

local function wlifeCross(a, b)
	return {
		x = a.y * b.z - a.z * b.y,
		y = a.z * b.x - a.x * b.z,
		z = a.x * b.y - a.y * b.x,
	}
end

-- Convert any 3D orthonormal frame `(fwd = +Y local, up = +Z local)` into exact CryEngine
-- `Ang3({ x = pitch, y = roll, z = yaw })` matching `Matrix33::CreateRotationXYZ = Rz * Ry * Rx`.
-- Handles slopes, vertical stone walls, orb-web hubs, and vertical tree trunks seamlessly!
function M.WlifeAnglesFromBasis(fwd, up)
	local zAxis = wlifeNorm3(up or { x = 0, y = 0, z = 1 })
	local fIn = fwd or { x = 0, y = 1, z = 0 }
	local dotFZ = fIn.x * zAxis.x + fIn.y * zAxis.y + fIn.z * zAxis.z
	local yProj = { x = fIn.x - dotFZ * zAxis.x, y = fIn.y - dotFZ * zAxis.y, z = fIn.z - dotFZ * zAxis.z }
	local yLen = math.sqrt(yProj.x ^ 2 + yProj.y ^ 2 + yProj.z ^ 2)
	local yAxis
	if yLen < 1e-4 then
		local alt = (math.abs(zAxis.z) < 0.9) and { x = 0, y = 0, z = 1 } or { x = 0, y = 1, z = 0 }
		yAxis = wlifeNorm3(wlifeCross(zAxis, alt))
	else
		yAxis = { x = yProj.x / yLen, y = yProj.y / yLen, z = yProj.z / yLen }
	end
	local xAxis = wlifeNorm3(wlifeCross(yAxis, zAxis))

	-- M = [xAxis, yAxis, zAxis] = Rz(z) * Ry(y) * Rx(x)
	local sy = math.max(-1.0, math.min(1.0, -xAxis.z))
	local ry = math.asin(sy)
	local cy = math.cos(ry)
	local rx, rz
	if math.abs(cy) > 1e-4 then
		rx = math.atan2(yAxis.z, zAxis.z)
		rz = math.atan2(xAxis.y, xAxis.x)
	else
		rx = math.atan2(-zAxis.y, yAxis.y)
		rz = 0.0
	end
	return { x = rx, y = ry, z = rz }
end

-- Two-point ground slope conformity helper for snakes, lizards, salamanders, and hedgehogs.
-- Samples ground height ahead (`+dir * halfSpan`) and behind (`-dir * halfSpan`) so long bodies
-- follow sloped banks and paths cleanly without floating or clipping.
function M.WlifeGroundPose(x, y, refZ, dir, halfSpan)
	local hs = halfSpan or 0.16
	local fx, fy = (dir and dir.x) or 0.0, (dir and dir.y) or 1.0
	local fl = math.sqrt(fx * fx + fy * fy)
	if fl < 1e-4 then fx, fy = 0.0, 1.0 else fx, fy = fx / fl, fy / fl end

	local zMid = M.Ground(x, y, (refZ or 0) + 1.2) or refZ or 0.0
	local zFwd = M.Ground(x + fx * hs, y + fy * hs, zMid + 1.0) or zMid
	local zBack = M.Ground(x - fx * hs, y - fy * hs, zMid + 1.0) or zMid
	local dz = math.max(-hs * 0.9, math.min(hs * 0.9, (zFwd - zBack) * 0.5))
	local slopeFwd = wlifeNorm3({ x = fx * hs, y = fy * hs, z = dz })
	local right = { x = fy, y = -fx, z = 0.0 }
	local up = wlifeNorm3(wlifeCross(right, slopeFwd))
	local gz = math.max(zMid, 0.5 * (zFwd + zBack))
	return gz, M.WlifeAnglesFromBasis(slopeFwd, up)
end

-- Play a one-shot world sound via a fresh uniquely-named unoccluded `AudioTriggerSpot` (SKILL.md §9).
function M.WlifePlayWorldSound(x, y, z, triggerName)
	if triggerName == nil or triggerName == "" then return false end
	M.wlifeSfxSeq = (M.wlifeSfxSeq or 0) + 1
	local nm = "mn_wlife_sfx_" .. tostring(M.wlifeSfxSeq)
	M.wlifeLastSound = { at = M.Now(), trigger = triggerName, x = x, y = y, z = z, name = nm }
	if M.SpotEntity == nil or M.Sound == nil then return false end
	local spot = M.SpotEntity(nm, x, y, z, 0)
	if spot == nil then return false end
	return M.Sound(spot, triggerName)
end

function M.WlifePlayClip(w, clip, speed, blend, loop)
	if w == nil or w.ent == nil or clip == nil then return end
	local spd = speed or 1.0
	local lp = (loop ~= false)
	if w.clip == clip and w.clipLoop == lp and math.abs((w.clipSpeed or 1.0) - spd) < 0.08 then return end
	w.clip = clip
	w.clipSpeed = spd
	w.clipLoop = lp
	pcall(function()
		w.ent:StartAnimation(0, clip, 0, blend or 0.18, spd, lp)
	end)
end

-- Locate Mutt (if nearby) so hedgehogs curl defensively for both Henry and Mutt!
-- Caches Mutt's entity handle (`O(1)` `GetWorldPos` on 20 ms ticks; only scans sphere at <= 0.4 Hz when uncached).
function M.WlifeFindDogPos(pp)
	if pp == nil or System == nil then return nil end
	if M.wlifeDogEnt ~= nil then
		local pos = nil
		local alive = false
		pcall(function()
			if M.wlifeDogEnt.id ~= nil and System.GetEntity ~= nil then
				alive = (System.GetEntity(M.wlifeDogEnt.id) == M.wlifeDogEnt)
			else
				alive = true
			end
			if alive and M.wlifeDogEnt.GetWorldPos ~= nil then
				pos = M.wlifeDogEnt:GetWorldPos()
			end
		end)
		if alive and pos ~= nil then
			return pos
		end
		M.wlifeDogEnt = nil
	end
	local now = M.Now()
	if now < (M.wlifeDogScanAt or 0) or System.GetEntitiesInSphere == nil then
		return nil
	end
	M.wlifeDogScanAt = now + 2.5
	local foundPos = nil
	pcall(function()
		local ents = System.GetEntitiesInSphere(pp, 14.0) or {}
		for _, e in ipairs(ents) do
			if e ~= nil and e.GetWorldPos ~= nil then
				local cls = tostring(e.class or "")
				local nm = string.lower(tostring(e.GetName and e:GetName() or ""))
				if cls == "Dog" or string.find(nm, "mutt", 1, true) or string.find(nm, "player_dog", 1, true) then
					M.wlifeDogEnt = e
					foundPos = e:GetWorldPos()
					break
				end
			end
		end
	end)
	return foundPos
end

local function wlifeRemoveAuxiliary(w)
	if w == nil then return end
	if w.webEnt ~= nil or w.webName ~= nil then
		if M.BflyRemoveEntity ~= nil then
			if w.webEnt ~= nil then M.BflyRemoveEntity(w.webEnt) end
			if w.webName ~= nil then M.BflyRemoveEntity(w.webName) end
		end
		if w.webName ~= nil then M.wlifeEntities[w.webName] = nil end
		w.webEnt = nil
		w.webName = nil
	end
	if w.glowLight ~= nil or w.glowLightName ~= nil then
		if M.BflyRemoveEntity ~= nil then
			if w.glowLight ~= nil then M.BflyRemoveEntity(w.glowLight) end
			if w.glowLightName ~= nil then M.BflyRemoveEntity(w.glowLightName) end
		end
		if w.glowLightName ~= nil then M.wlifeEntities[w.glowLightName] = nil end
		w.glowLight = nil
		w.glowLightName = nil
	end
end

local function wlifeStaticRay(from, dir, skipId)
	if Physics == nil or Physics.RayWorldIntersection == nil then return nil end
	local flags = (rawget(_G, "ent_static") or 1) + (rawget(_G, "ent_rigid") or 4)
	local hits = {}
	local ok, n = pcall(function()
		return Physics.RayWorldIntersection(from, dir, 1, flags, skipId, nil, hits)
	end)
	if ok and type(n) == "number" and n > 0 and hits[1] ~= nil and hits[1].pos ~= nil then
		local hp = hits[1].pos
		local nrm = hits[1].normal or { x = 0, y = 0, z = 1 }
		local nl = math.sqrt((nrm.x or 0) ^ 2 + (nrm.y or 0) ^ 2 + (nrm.z or 0) ^ 2)
		local nx, ny, nz = 0, 0, 1
		if nl > 1e-4 then nx, ny, nz = nrm.x / nl, nrm.y / nl, nrm.z / nl end
		if nx * dir.x + ny * dir.y + nz * dir.z > 0 then nx, ny, nz = -nx, -ny, -nz end
		local dist = math.sqrt((hp.x - from.x) ^ 2 + (hp.y - from.y) ^ 2 + (hp.z - from.z) ^ 2)
		return { pos = { x = hp.x, y = hp.y, z = hp.z }, normal = { x = nx, y = ny, z = nz }, dist = dist, entity = hits[1].entity }
	end
	return nil
end

-- Check whether a given wildlife taxon/species is ecologically active right now.
function M.WlifeNicheValid(taxon, species, hour, isDark, rain, openAir, indoors, w)
	local isRaining = (rain or 0) > (M.bflyMaxRainIntensity or 0.005)
	if taxon == "odonata" then
		return openAir and (not isRaining) and (not isDark) and hour >= 7.0 and hour <= 19.6
	elseif taxon == "amphibian" then
		if species == "fire_salamander" then
			return openAir and (isRaining or (not isDark and (hour <= 9.5 or hour >= 17.5)))
		end
		return openAir and (rain or 0) <= 0.03 and hour >= 7.0 and hour <= 21.5
	elseif taxon == "reptile" then
		return openAir and (not isRaining) and (not isDark) and hour >= 7.5 and hour <= 19.2
	elseif taxon == "spider" then
		if w ~= nil and w.isIndoorWeb then
			return true -- cellar & barn/outbuilding webs persist day or night, rain or shine
		end
		if species == "house_spider" then
			return true
		end
		-- Fade out exterior roof-eave (`CO`/`GO`) webs when Henry steps inside a building or roofed shed
		-- so indoor cobwebs can immediately claim ambient pool slots!
		if indoors then
			return false
		end
		return openAir and (not isRaining)
	elseif taxon == "mammal" then
		if species == "hedgehog" then
			return openAir and (not isRaining) and (isDark or hour >= 18.5 or hour <= 6.3)
		elseif species == "glowworm" then
			return openAir and isDark and (rain or 0) <= 0.01
		else
			return openAir and (not isRaining) and (not isDark) and hour >= 6.8 and hour <= 19.3
		end
	end
	return false
end

-- =============================================================================
-- WATERSIDE SCANNER (shared by Phase 1A Odonata, Phase 1B Frogs, Phase 2 Grass Snake, Phase 4 Glow-Worm)
-- =============================================================================

function M.WlifeSampleWaterAt(x, y, refZ)
	if M.StickWaterDepth == nil then return nil end
	local gz = M.Ground(x, y, (refZ or 0) + 2.5)
	if gz == nil then return nil end
	local d = M.StickWaterDepth({ x = x, y = y, z = gz })
	if type(d) ~= "number" or d <= 0.035 or d > 25.0 then
		return nil
	end
	local wz = gz + d
	if refZ ~= nil and math.abs(wz - refZ) > 7.5 then
		return nil
	end
	local pt = { x = x, y = y, z = wz + 0.20 }
	if M.BflyPointIndoors ~= nil and M.BflyPointIndoors(pt) then
		return nil
	end
	return { x = x, y = y, groundZ = gz, waterZ = wz, z = wz, depth = d }
end

function M.WlifeScanWaterside(pp, force)
	if pp == nil then return nil end
	local now = M.Now()
	if not force and M.wlifeWaterCache ~= nil and M.wlifeWaterOrigin ~= nil and now < (M.wlifeWaterScanAt or 0) then
		local dx = pp.x - M.wlifeWaterOrigin.x
		local dy = pp.y - M.wlifeWaterOrigin.y
		local maxMoveSq = M.wlifeWaterCache.hasWater and 6.25 or 81.0
		if dx * dx + dy * dy < maxMoveSq then
			return M.wlifeWaterCache
		end
	end

	M.wlifeWaterOrigin = { x = pp.x, y = pp.y, z = pp.z }

	local samples = {}
	local maxDepth = 0.0
	local closestDist = 1e9
	local radii = { 3.2, 7.2, 12.2 }
	local totalProbes = 0

	for ri = 1, #radii do
		local r = radii[ri]
		for a = 0, 11 do
			totalProbes = totalProbes + 1
			local ang = a * 0.5235987755982988 + (ri - 1) * 0.18
			local sx = pp.x + math.cos(ang) * r
			local sy = pp.y + math.sin(ang) * r
			local w = M.WlifeSampleWaterAt(sx, sy, pp.z)
			if w ~= nil then
				w.dist = r
				samples[#samples + 1] = w
				if w.depth > maxDepth then maxDepth = w.depth end
				if r < closestDist then closestDist = r end
			end
		end
	end

	if #samples == 0 then
		M.wlifeWaterScanAt = now + 4.5
		M.wlifeWaterCache = { hasWater = false, samples = {}, perches = {}, shores = {}, habitat = "dry", closestDist = 1e9 }
		return M.wlifeWaterCache
	end
	M.wlifeWaterScanAt = now + 2.0

	local waterFrac = #samples / math.max(1, totalProbes)
	local habitat = (maxDepth <= 0.65 and waterFrac < 0.30) and "stream" or "pond"

	local perches = {}
	if M.BflyNearbyFlowers ~= nil then
		local plants = M.BflyNearbyFlowers(pp, 1.1, 14.5)
		for i = 1, #plants do
			local p = plants[i]
			for j = 1, #samples do
				local ws = samples[j]
				local d2 = (p.x - ws.x) ^ 2 + (p.y - ws.y) ^ 2
				if d2 <= 3.6 * 3.6 then
					local pa = M.BflyPerchAnchor ~= nil and M.BflyPerchAnchor(p) or { x = p.x, y = p.y, z = p.topZ or p.z, lift = p.lift or 0.45, bendK = p.bendK }
					pa.isPlantPerch = true
					pa.waterZ = ws.waterZ
					perches[#perches + 1] = pa
					break
				end
			end
		end
	end

	local shores = {}
	if M.StickShoreline ~= nil then
		local step = math.max(1, math.floor(#samples / 5))
		for idx = 1, #samples, step do
			local ws = samples[idx]
			local shore = M.StickShoreline(pp, { x = ws.x, y = ws.y, z = ws.groundZ })
			if shore ~= nil then
				local ds = math.sqrt((shore.x - pp.x) ^ 2 + (shore.y - pp.y) ^ 2)
				if ds >= 1.3 and ds <= 14.5 then
					shores[#shores + 1] = {
						x = shore.x, y = shore.y, z = shore.z,
						waterX = ws.x, waterY = ws.y, waterZ = ws.waterZ, waterDepth = ws.depth,
					}
					if #perches < 6 then
						local pz = math.max(ws.waterZ + 0.24, shore.z + 0.30)
						perches[#perches + 1] = {
							x = shore.x, y = shore.y, z = pz, topZ = pz,
							lift = 0.30, bendK = 0.008, isShorePerch = true, waterZ = ws.waterZ,
						}
					end
				end
			end
			if #shores >= 6 then break end
		end
	end

	M.wlifeWaterCache = {
		hasWater = true,
		samples = samples,
		perches = perches,
		shores = shores,
		habitat = habitat,
		maxDepth = maxDepth,
		waterFrac = waterFrac,
		closestDist = closestDist,
	}
	return M.wlifeWaterCache
end

-- =============================================================================
-- HABITAT SCANNERS (Phase 3 Walls/Eaves & Phase 4 Tree Trunks)
-- =============================================================================

-- Scan around `pp` for an indoor/shaded stone/timber wall (`isIndoor == true`) OR a real
-- geometry-fitted 3D orb-web anchor (`isIndoor == false`):
--   1. True wall + ceiling/eave/branch 90-deg corner (`webKind = "corner"`)
--   2. True two-anchor gap between posts, window jambs, or branches (`webKind = "gap"`)
-- Never spawns an unanchored web floating in front of a flat wall!
function M.WlifeTerrainZ(x, y)
	if System == nil or System.GetTerrainElevation == nil then return nil end
	local ok1, v1 = pcall(System.GetTerrainElevation, { x = x, y = y, z = 0 })
	local n1 = ok1 and tonumber(v1) or nil
	if n1 ~= nil then return n1 end
	local ok2, v2 = pcall(System.GetTerrainElevation, x, y)
	return ok2 and tonumber(v2) or nil
end

local kCellarMarkers = {
	"negativ_light_underground", "_underground", "cellar", "sklep",
	"crypt", "karner", "mortuar", "dungeon", "mine_",
}

local kCleanedRoomMarkers = {
	"structures/living/", "structures/municipal/", "structures/industrial/spa",
	"structures/theological/church", "structures/theological/monaster",
	"house", "cottage", "dwelling", "tavern", "pub_", "inn_", "bedroom", "kitchen", "parlour",
	"door_house", "door_burgher",
	"bed_rich", "bed_middle", "bed_poor", "bed_inn", "bed_burgher", "bed_noble", "[bed/",
	"bedtable", "table_tavern", "table_dice", "table_rich", "table_middle", "table_eating", "[table/",
	"chair_high", "chair_rich", "[chair/", "bench_tavern", "cupboard", "wardrobe", "almara",
	"chandelier", "tapestry", "bathtub", "altar", "pew", "bookshelf", "lectern", "broom",
	"tavern_stein", "tavern_tankard", "fireplace_house", "fireplace_kitchen", "cooking", "cauldron",
}

local kOutbuildingMarkers = {
	"structures/industrial/barn", "structures/industrial/stable", "structures/industrial/shed",
	"structures/industrial/granar", "structures/industrial/mill", "structures/defensive/gatehouse",
	"structures/defensive/watchtower", "ammo_depot",
	"barn", "stable", "shed", "granary", "outhouse", "outbuilding", "watermill", "windmill",
	"stodola", "kolna", "kulna", "chliv", "chlev", "staj", "sypka", "kadibudka", "lean_to", "leanto",
	"millstone", "manger", "trough", "hay", "straw", "pitchfork", "dung", "manure",
	"wheelbarrow", "wagon", "cart", "coop", "henhouse", "pigsty", "cowshed", "woodshed", "ruin",
	"woodpile", "sawhorse", "horse", "cow", "cattle", "pig", "sheep", "chicken", "hen",
}

local kHabSkipClasses = {
	NavigationSeedPoint = true,
	TagPoint = true,
	AIAnchor = true,
	SmartObject = true,
	SchedulerHub = true,
	AreaBox = true,
	AudioTriggerSpot = true,
	ParticleEffect = true,
	Player = true,
	Torch = true,
	MoonshineTorch = true,
}

local function wlifeMatchAny(hay, needles)
	if hay == nil or hay == "" then return false end
	for i = 1, #needles do
		if string.find(hay, needles[i], 1, true) ~= nil then return true end
	end
	return false
end

local function wlifeEntityTagString(e, cls, nm)
	local mdl = ""
	-- Avoid expensive C++ `e.Properties` ScriptTable marshaling on light/NPC/item entities whose
	-- prefab path is already embedded in `nm` (e.g. `rl_shed_kh_c_1[structures/industrial/sheds/...]`);
	-- still inspect plain-table mock entities in harness tests and unbracketed static props!
	if string.find(nm, "[", 1, true) == nil then
		local rawP = (type(e) == "table") and (rawget(e, "Properties") or rawget(e, "properties")) or nil
		if type(rawP) == "table" then
			mdl = tostring(rawP.object_Model or rawP.fileModel or "")
		elseif cls == "BasicEntity" or cls == "AnimObject" or cls == "RigidBodyEx" or cls == "" then
			local props = e.Properties or e.properties
			if type(props) == "table" then
				mdl = tostring(props.object_Model or props.fileModel or "")
			end
		end
	end
	if mdl == "" then
		return string.lower(nm .. " " .. cls)
	end
	return string.lower(nm .. " " .. cls .. " " .. mdl)
end

local function wlifeHabCellKey(p)
	local gx = math.floor(p.x / 6.0) + 2048
	local gy = math.floor(p.y / 6.0) + 2048
	local gz = math.floor(p.z / 2.4) + 1024
	return (gx * 4096 + gy) * 2048 + gz
end

function M.WlifeLookupCachedHabitat(p)
	if p == nil or M.wlifeIndoorHabCache == nil or type(M.wlifeHabGrid) ~= "table" then
		return nil
	end
	local tz = M.WlifeTerrainZ(p.x, p.y)
	if tz ~= nil and p.z <= tz - 1.10 then
		return "cellar"
	end
	return M.wlifeHabGrid[wlifeHabCellKey(p)]
end

-- Fast physical roof & enclosure check for open-fronted sheds, woodsheds, lean-tos, and unlabelled
-- barns (`barn_n3`, etc.) where KCD2's `XGenAIModule.IsPointInAreaWithLabel(p, "interior")` is `false`.
-- Rejects narrow exterior roof eaves outside closed barn/house doors by requiring >= 2 non-parallel
-- enclosing walls within 11.5 m AND overhead roof continuity 1.15 m away from the nearest wall!
function M.WlifePlayerUnderRoof(pp, me, indoors)
	if indoors then return true end
	if pp == nil then return false end
	local now = M.Now()
	local rc = M.wlifeRoofCache
	if rc ~= nil and now < rc.untilAt then
		local dx, dy, dz = pp.x - rc.x, pp.y - rc.y, pp.z - rc.z
		if dx * dx + dy * dy < 0.64 and dz * dz < 0.36 then
			return rc.val
		end
	end
	local skipId = me and me.id or nil
	local hit = wlifeStaticRay({ x = pp.x, y = pp.y, z = pp.z + 0.65 }, { x = 0, y = 0, z = 5.25 }, skipId)
	local under = false
	if hit ~= nil and hit.dist >= 1.05 and hit.dist <= 5.25 and (hit.normal.z or 0) < -0.24 then
		local normals = {}
		local sumNx, sumNy = 0.0, 0.0
		for d = 0, 7 do
			local ang = d * 0.7853981633974483
			local wh = wlifeStaticRay({ x = pp.x, y = pp.y, z = pp.z + 1.45 },
				{ x = math.cos(ang) * 11.5, y = math.sin(ang) * 11.5, z = 0 }, skipId)
			if wh ~= nil and math.abs(wh.normal.z or 0) < 0.45 then
				local nx, ny = wh.normal.x or 0, wh.normal.y or 0
				local nl = math.sqrt(nx * nx + ny * ny)
				if nl > 1e-4 then
					nx, ny = nx / nl, ny / nl
					normals[#normals + 1] = { x = nx, y = ny }
					sumNx = sumNx + nx
					sumNy = sumNy + ny
				end
			end
		end
		local hasCornerOrOpposite = false
		for i = 1, #normals do
			for j = i + 1, #normals do
				if (normals[i].x * normals[j].x + normals[i].y * normals[j].y) < 0.65 then
					hasCornerOrOpposite = true
					break
				end
			end
			if hasCornerOrOpposite then break end
		end
		if hasCornerOrOpposite then
			local sl = math.sqrt(sumNx * sumNx + sumNy * sumNy)
			local ox, oy = pp.x, pp.y
			if sl > 1e-3 then
				ox = pp.x + (sumNx / sl) * 1.15
				oy = pp.y + (sumNy / sl) * 1.15
			else
				ox = pp.x + 0.85
			end
			local hit2 = wlifeStaticRay({ x = ox, y = oy, z = pp.z + 0.65 }, { x = 0, y = 0, z = 5.45 }, skipId)
			if hit2 ~= nil and hit2.dist >= 0.95 and hit2.dist <= 5.45 and (hit2.normal.z or 0) < -0.22 then
				under = true
			end
		end
	end
	M.wlifeRoofCache = { x = pp.x, y = pp.y, z = pp.z, untilAt = now + 0.85, val = under }
	return under
end

-- Verify `targetPt` (spider hub in air ~12 cm off wall) is on the SAME side of walls/closed doors as `pp`!
-- Even an 8 cm wooden barn wall/door blocks the ray 15..25 cm short of the hub on the far side.
local function wlifeSpotSameSideOfWall(pp, targetPt, skipId, ignoreEntId)
	if pp == nil or targetPt == nil or Physics == nil or Physics.RayWorldIntersection == nil then
		return true
	end
	for _, zOff in ipairs({ 1.58, 1.05 }) do
		local org = { x = pp.x, y = pp.y, z = pp.z + zOff }
		local dx, dy, dz = targetPt.x - org.x, targetPt.y - org.y, targetPt.z - org.z
		local dist = math.sqrt(dx * dx + dy * dy + dz * dz)
		if dist < 0.25 then return true end
		local hit = wlifeStaticRay(org, { x = dx, y = dy, z = dz }, skipId)
		if hit == nil or hit.dist >= dist - 0.08 or (ignoreEntId ~= nil and hit.entity ~= nil and hit.entity.id == ignoreEntId) then
			return true
		end
	end
	return false
end

-- Classify an indoor / roofed point `p`:
--   - `"cellar"`:      underground cellars, wine basements, crypts, dungeons, and hillside vaults
--                      (allowed even beneath active taverns, shops, and burgher houses!).
--   - `"outbuilding"`: barns, stables, sheds, granaries, mills, gatehouses, ruins, and open farm lean-tos
--                      (webs allowed anywhere in the structure).
--   - `nil`:           active residential / cleaned rooms (houses, tavern taprooms, bedrooms, kitchens,
--                      shops, bathhouses, churches) or unrecognized above-ground rooms -> NO webs!
function M.WlifeIndoorWebHabitat(p, me)
	if p == nil then return nil end
	local tz = M.WlifeTerrainZ(p.x, p.y)
	if tz ~= nil and p.z <= tz - 1.10 then
		return "cellar"
	end

	-- Resetting `M.wlifeIndoorHabCache = nil` (used by unit tests & level resets) also flushes `wlifeHabGrid`.
	if M.wlifeIndoorHabCache == nil then
		M.wlifeHabGrid = {}
	end
	local now = M.Now()
	local hc = M.wlifeIndoorHabCache
	if hc ~= nil and now < hc.untilAt then
		local dx, dy, dz = p.x - hc.x, p.y - hc.y, p.z - hc.z
		if dx * dx + dy * dy < 3.24 and dz * dz < 1.44 then
			return hc.val
		end
	end

	M.wlifeHabGrid = M.wlifeHabGrid or {}
	local ckey = wlifeHabCellKey(p)
	local cached = M.wlifeHabGrid[ckey]
	if cached ~= nil then
		local v = (cached ~= false) and cached or nil
		M.wlifeIndoorHabCache = { x = p.x, y = p.y, z = p.z, untilAt = now + 3.5, val = v }
		return v
	end

	local hasCellarEnt = false
	local hasCleanedRoom = false
	local hasOutbuilding = false
	local canBeCellarEnt = (tz == nil or p.z <= tz + 0.65)

	if System ~= nil and System.GetEntitiesInSphere ~= nil then
		local okE, ents = pcall(System.GetEntitiesInSphere, p, 9.5)
		if okE and type(ents) == "table" then
			for i = 1, #ents do
				local e = ents[i]
				if e ~= nil and e ~= me then
					local cls = tostring(e.class or "")
					if not kHabSkipClasses[cls] then
						local nm = tostring(e.GetName and e:GetName() or "")
						if nm ~= "HolsterItem" and string.sub(nm, 1, 3) ~= "mn_" then
							local ep = e.GetWorldPos and e:GetWorldPos() or e.pos
							local dz = ep and math.abs((ep.z or p.z) - p.z) or 0.0
							-- Restrict furniture/structure checks to the SAME floor (`|dz| <= 2.35 m`) so an active
							-- tavern taproom upstairs never suppresses a cellar below or a stable next door!
							if dz <= 2.35 then
								local tag = wlifeEntityTagString(e, cls, nm)
								local d2 = ep and ((ep.x - p.x) ^ 2 + (ep.y - p.y) ^ 2) or 0.0
								if canBeCellarEnt and d2 <= 81.0 and wlifeMatchAny(tag, kCellarMarkers) then
									hasCellarEnt = true
									break
								end
								if not hasCleanedRoom and wlifeMatchAny(tag, kCleanedRoomMarkers) then
									hasCleanedRoom = true
									if not canBeCellarEnt then
										break
									end
								end
								if not hasOutbuilding and wlifeMatchAny(tag, kOutbuildingMarkers) then
									hasOutbuilding = true
								end
							end
						end
					end
				end
			end
		end
	end

	local result = nil
	if hasCellarEnt then
		result = "cellar"
	elseif tz ~= nil and p.z <= tz + 0.35 and not hasCleanedRoom then
		-- Walk-in hillside cellars dug into steep embankments (`>= 2` surrounding terrain samples rise > 1.55 m above `p.z`)
		local buriedSides = 0
		local offs = { { 3.5, 0 }, { -3.5, 0 }, { 0, 3.5 }, { 0, -3.5 } }
		for i = 1, 4 do
			local otz = M.WlifeTerrainZ(p.x + offs[i][1], p.y + offs[i][2])
			if otz ~= nil and otz >= p.z + 1.55 then
				buriedSides = buriedSides + 1
			end
		end
		if buriedSides >= 2 then
			result = "cellar"
		end
	end

	if result == nil and not hasCleanedRoom and hasOutbuilding then
		result = "outbuilding"
	end
	M.wlifeHabGrid[ckey] = (result ~= nil) and result or false
	M.wlifeIndoorHabCache = { x = p.x, y = p.y, z = p.z, untilAt = now + 3.5, val = result }
	return result
end

local function wlifeHitIsDoorOrCloth(hitEnt)
	if hitEnt == nil then return false end
	local nm = string.lower(tostring(hitEnt.GetName and hitEnt:GetName() or ""))
	if nm == "" then return false end
	return string.find(nm, "door", 1, true) ~= nil
		or string.find(nm, "shutter", 1, true) ~= nil
		or string.find(nm, "cloth", 1, true) ~= nil
		or string.find(nm, "curtain", 1, true) ~= nil
		or string.find(nm, "laundry", 1, true) ~= nil
		or string.find(nm, "sheet", 1, true) ~= nil
end

local function wlifeWebAirClear(pt, nrm, skipId)
	-- Fast 2-ray `ent_all` clearance check (zero `GetEntitiesInSphere` allocations inside raycast loops!)
	if Physics ~= nil and Physics.RayWorldIntersection ~= nil then
		local flags = rawget(_G, "ent_all") or rawget(_G, "ent_static") or 1
		local rwi = rawget(_G, "rwi_stop_at_pierceable") or 0
		for _, sgn in ipairs({ 1.0, -1.0 }) do
			local hits = {}
			local o = { x = pt.x + nrm.x * sgn * 0.06, y = pt.y + nrm.y * sgn * 0.06, z = pt.z }
			local ok, nh = pcall(Physics.RayWorldIntersection, o, { x = nrm.x * sgn * 0.80, y = nrm.y * sgn * 0.80, z = 0 }, 1, flags, skipId, nil, hits, rwi)
			if ok and (nh or 0) == 0 then
				return true
			end
		end
		return false
	end
	return true
end

local function wlifeSpotAllowedAndSpaced(pt, playerIndoors, found, existingList, minSepSq, isWallOnly)
	-- When scanning from outdoors, reject rays that enter an indoor volume through an open residential doorway
	-- (`O(1)` area-label check — never runs `GetEntitiesInSphere` per candidate ray!).
	if not playerIndoors and M.BflyPointIndoors ~= nil and M.BflyPointIndoors(pt) then
		return false
	end
	local sep2 = minSepSq or (1.80 * 1.80)
	local wantWall = (isWallOnly == true)
	for i = 1, #found do
		local f = found[i]
		local fp = f.hubApprox or f
		if (fp.x - pt.x) ^ 2 + (fp.y - pt.y) ^ 2 + (fp.z - pt.z) ^ 2 < sep2 then
			return false
		end
	end
	if type(existingList) == "table" then
		for i = 1, #existingList do
			local w = existingList[i]
			if w ~= nil and not w.fadingOut and w.taxon == "spider" and ((w.webEnt == nil) == wantWall) and w.pos ~= nil then
				if (w.pos.x - pt.x) ^ 2 + (w.pos.y - pt.y) ^ 2 + (w.pos.z - pt.z) ^ 2 < sep2 then
					return false
				end
			end
		end
	end
	return true
end

-- Discover up to `maxCount` real 3D geometry-fitted spider spots around `pp` within a strict ray budget (< 1.5 ms):
--   - `isWallOnly == true`: flat stone/timber walls for scurrying `house_spider`.
--   - `isWallOnly == false`:
--       1. Wall + flat/sloped-rafter/vault-shoulder ceiling 90-deg corner (`webKind = "corner"`)
--       2. 90-deg wall-to-wall room / alcove / pillar corner (`webKind = "corner"`, works under curved Gothic/barrel vaults!)
--       3. Two-anchor open-air horizontal bridge between opposing posts, barrel racks, jambs, or trunks (`webKind = "gap"`)
function M.WlifeFindSpiderSpots(pp, me, isWallOnly, maxCount, existingList, forceIndoorMode)
	if pp == nil then return {} end
	local want = math.max(1, tonumber(maxCount) or 1)
	local skipId = me and me.id or nil
	local playerIndoors = (forceIndoorMode == true) or (M.BflyPointIndoors ~= nil and M.BflyPointIndoors(pp)) or false
	local origins = { { x = pp.x, y = pp.y, z = pp.z } }
	if not isWallOnly then
		-- At most 1 step-out probe (ahead of Henry outdoors, rotating alcove angle indoors) so narrow porch/jamb gaps
		-- and cellar bays are reached while keeping total rays < 64!
		local odx, ody = 0.0, 1.0
		if playerIndoors then
			M.wlifeScanRot = ((M.wlifeScanRot or 0) + 1) % 4
			local oang = M.wlifeScanRot * 1.5707963267948966 + 0.39
			odx, ody = math.cos(oang), math.sin(oang)
		elseif M.StickCameraBasis ~= nil then
			local _, cfwd = M.StickCameraBasis(me)
			if cfwd ~= nil then
				local cl = math.sqrt((cfwd.x or 0) ^ 2 + (cfwd.y or 0) ^ 2)
				if cl > 1e-4 then odx, ody = cfwd.x / cl, cfwd.y / cl end
			end
		end
		local ohit = wlifeStaticRay({ x = pp.x, y = pp.y, z = pp.z + 1.05 }, { x = odx * 2.4, y = ody * 2.4, z = 0 }, skipId)
		local stepR = (ohit ~= nil) and math.min(2.0, math.max(0.0, ohit.dist - 0.55)) or 2.0
		if stepR >= 1.10 then
			local ox, oy = pp.x + odx * stepR, pp.y + ody * stepR
			local ogz = M.Ground(ox, oy, pp.z + 1.2) or pp.z
			if math.abs(ogz - pp.z) <= 1.10 then
				origins[2] = { x = ox, y = oy, z = ogz }
			end
		end
	end

	local maxR = isWallOnly and 5.5 or 8.0
	local nAng = isWallOnly and 8 or 16
	local angStep = (2.0 * math.pi) / nAng
	local found = {}
	local gapFallbacks = {}

	for oi = 1, #origins do
		local org = origins[oi]
		local zProbes = isWallOnly and { org.z + 1.25 } or ((oi == 1) and { org.z + 2.18, org.z + 1.35 } or { org.z + 1.95 })
		for _, zProbe in ipairs(zProbes) do
			for a = 0, nAng - 1 do
				local ang = a * angStep
				local dx, dy = math.cos(ang), math.sin(ang)
				local hit = wlifeStaticRay({ x = org.x, y = org.y, z = zProbe }, { x = dx * maxR, y = dy * maxR, z = 0 }, skipId)
				if hit ~= nil and hit.dist >= 0.85 and math.abs(hit.normal.z) < 0.42 and not wlifeHitIsDoorOrCloth(hit.entity) then
					local nx, ny = hit.normal.x, hit.normal.y
					local nl = math.sqrt(nx * nx + ny * ny)
					if nl > 1e-4 then
						nx, ny = nx / nl, ny / nl
						if isWallOnly then
							local wp = { x = hit.pos.x + nx * 0.008, y = hit.pos.y + ny * 0.008, z = hit.pos.z }
							if wlifeSpotAllowedAndSpaced(wp, playerIndoors, found, existingList, 2.25, true) then
								found[#found + 1] = { x = wp.x, y = wp.y, z = wp.z, normal = { x = nx, y = ny, z = 0 }, hubApprox = wp }
								if #found >= want then return found end
							end
						else
							-- Priority 1A: Wall + ceiling / beam / eave / sloped barn rafter / cellar arch shoulder corner!
							local pNear = { x = hit.pos.x + nx * 0.14, y = hit.pos.y + ny * 0.14, z = hit.pos.z }
							local ceilHit = wlifeStaticRay(pNear, { x = 0, y = 0, z = 3.15 }, skipId)
							local addedThisRay = false
							if ceilHit ~= nil and ceilHit.dist >= 0.16 and ceilHit.normal.z < -0.26 then
								local ceilZ = ceilHit.pos.z
								-- Re-measure the actual inner wall/beam face right below `ceilZ` (`wTop` at `ceilZ - 0.08`) so:
								--   1. Diagonal barn knee-braces at `zProbe` that don't reach `ceilZ` are rejected (`wTop == nil`),
								--   2. Protruding horizontal top-plate beams along barn walls anchor on their inner face (`wTop.pos`)
								--      rather than burying the cobweb inside the beam!
								local pTopProbe = { x = hit.pos.x + nx * 0.48, y = hit.pos.y + ny * 0.48, z = ceilZ - 0.08 }
								local wTop = wlifeStaticRay(pTopProbe, { x = -nx * 0.68, y = -ny * 0.68, z = 0 }, skipId)
								if wTop ~= nil and math.abs(wTop.normal.z or 0) < 0.40 and not wlifeHitIsDoorOrCloth(wTop.entity) then
									local wallX, wallY = wTop.pos.x, wTop.pos.y
									local isHighBarn = (ceilZ - org.z) >= 2.80
									local outProbes = isHighBarn and { 0.32, 0.48, 0.64 } or { 0.32, 0.48 }
									local verifiedOut = 0.0
									local lastOutZ = ceilZ
									for _, testOut in ipairs(outProbes) do
										local pOut = { x = wallX + nx * testOut, y = wallY + ny * testOut, z = ceilZ - 0.44 }
										local cOut = wlifeStaticRay(pOut, { x = 0, y = 0, z = 0.92 }, skipId)
										if cOut ~= nil and (cOut.pos.z - ceilZ) >= -0.44 and (cOut.pos.z - ceilZ) <= 0.36 then
											verifiedOut = testOut
											lastOutZ = cOut.pos.z
										else
											break
										end
									end
									if verifiedOut >= 0.32 then
										local maxSpan = isHighBarn and 0.66 or 0.58
										local span = math.min(maxSpan, verifiedOut * 0.98)
										local pLowProbe = { x = wallX + nx * 0.42, y = wallY + ny * 0.42, z = ceilZ - span * 0.88 }
										local wLow = wlifeStaticRay(pLowProbe, { x = -nx * 0.60, y = -ny * 0.60, z = 0 }, skipId)
										-- Require continuous vertical wall/beam contact (`<= 12 cm` step between top and bottom of web!)
										if wLow ~= nil and math.abs((wLow.dist or 0) - 0.42) <= 0.12 and math.abs(wLow.normal.z or 0) < 0.42 then
											local slopeAng = math.max(-0.62, math.min(0.30, math.atan2(lastOutZ - ceilZ, verifiedOut)))
											local ca, sa = math.cos(slopeAng), math.sin(slopeAng)
											local e1 = { x = nx * ca, y = ny * ca, z = sa }
											local e2 = { x = nx * sa, y = ny * sa, z = -ca }
											local nPlane = wlifeNorm3(wlifeCross(e1, e2))
											local tuckIn = 0.016 + math.max(0.0, sa) * span * 0.85
											local ox = wallX - nx * tuckIn
											local oy = wallY - ny * tuckIn
											local oz = ceilZ + 0.016
											local hubApprox = {
												x = ox + (e1.x + e2.x) * (0.24 * span),
												y = oy + (e1.y + e2.y) * (0.24 * span),
												z = oz + (e1.z + e2.z) * (0.24 * span),
											}
											if wlifeSpotAllowedAndSpaced(hubApprox, playerIndoors, found, existingList)
												and wlifeWebAirClear(hubApprox, nPlane, skipId) then
												found[#found + 1] = {
													webKind = "corner",
													x = ox, y = oy, z = oz,
													span = span,
													normal = nPlane,
													wallNormal = { x = nx, y = ny, z = 0 },
													edgeX = e1,
													edgeNegZ = e2,
													hubApprox = hubApprox,
												}
												addedThisRay = true
												if #found >= want then return found end
											end
										end
									end
								end
							end

							-- Priority 1B: 90-deg Wall-to-Wall Room / Pillar / Alcove Corner (works in 100% of curved stone barrel-vault cellars!)
							if not addedThisRay and playerIndoors and zProbe >= org.z + 1.30 then
								local tx, ty = -ny, nx
								for _, sgn in ipairs({ 1.0, -1.0 }) do
									local wB = wlifeStaticRay(pNear, { x = tx * sgn * 1.35, y = ty * sgn * 1.35, z = 0 }, skipId)
									if wB ~= nil and wB.dist >= 0.12 and wB.dist <= 1.25 and math.abs(wB.normal.z) < 0.36 and not wlifeHitIsDoorOrCloth(wB.entity) then
										local nbx, nby = wB.normal.x, wB.normal.y
										local nbl = math.sqrt(nbx * nbx + nby * nby)
										if nbl > 1e-4 then
											nbx, nby = nbx / nbl, nby / nbl
											local dotAB = nx * nbx + ny * nby
											if math.abs(dotAB) <= 0.30 then
												local obx, oby = nbx - dotAB * nx, nby - dotAB * ny
												local obl = math.sqrt(obx * obx + oby * oby)
												if obl > 0.5 then
													obx, oby = obx / obl, oby / obl
													local cx = wB.pos.x - nx * 0.06
													local cy = wB.pos.y - ny * 0.06
													local cz = math.min(hit.pos.z + 0.22, org.z + 2.05)
													local span = 0.46
													local pitchA = 0.56
													local e1 = { x = nx, y = ny, z = 0.0 }
													local e2 = { x = obx * math.cos(pitchA), y = oby * math.cos(pitchA), z = -math.sin(pitchA) }
													local nPlane = wlifeNorm3(wlifeCross(e1, e2))
													local ox = cx - (nx + obx) * 0.015
													local oy = cy - (ny + oby) * 0.015
													local oz = cz
													local hubApprox = {
														x = ox + (e1.x + e2.x) * (0.24 * span),
														y = oy + (e1.y + e2.y) * (0.24 * span),
														z = oz + (e1.z + e2.z) * (0.24 * span),
													}
													if wlifeSpotAllowedAndSpaced(hubApprox, playerIndoors, found, existingList) then
														local chkB = wlifeStaticRay({ x = cx + nx * 0.38 + obx * 0.16, y = cy + ny * 0.38 + oby * 0.16, z = cz }, { x = -obx * 0.30, y = -oby * 0.30, z = 0 }, skipId)
														local chkA = wlifeStaticRay({ x = cx + obx * 0.34 + nx * 0.16, y = cy + oby * 0.34 + ny * 0.16, z = cz - 0.20 }, { x = -nx * 0.30, y = -ny * 0.30, z = 0 }, skipId)
														if chkB ~= nil and chkA ~= nil and wlifeWebAirClear(hubApprox, nPlane, skipId) then
															found[#found + 1] = {
																webKind = "corner",
																x = ox, y = oy, z = oz,
																span = span,
																normal = nPlane,
																wallNormal = { x = nx, y = ny, z = 0 },
																edgeX = e1,
																edgeNegZ = e2,
																hubApprox = hubApprox,
															}
															addedThisRay = true
															if #found >= want then return found end
															break
														end
													end
												end
											end
										end
									end
								end
							end

							-- Priority 2: Real two-anchor horizontal bridge across OPEN AIR between two opposing vertical surfaces,
							-- strictly above Henry's head height (`bottom edge >= org.z + 1.90 m`) so Henry walks cleanly underneath!
							if not addedThisRay and #gapFallbacks < want then
								local pA = { x = hit.pos.x + nx * 0.03, y = hit.pos.y + ny * 0.03, z = hit.pos.z }
								local oppHit = wlifeStaticRay(pA, { x = nx * 1.08, y = ny * 1.08, z = 0 }, skipId)
								if oppHit ~= nil and oppHit.dist >= 0.32 and oppHit.dist <= 1.02 and math.abs(oppHit.normal.z) < 0.35
									and (oppHit.normal.x * nx + oppHit.normal.y * ny) < -0.35 and not wlifeHitIsDoorOrCloth(oppHit.entity) then
									local fullDist = oppHit.dist + 0.03
									local span = fullDist + 0.04
									local halfD = 0.5 * fullDist
									local halfZ = 0.45 * span
									local mx = 0.5 * (hit.pos.x + oppHit.pos.x)
									local my = 0.5 * (hit.pos.y + oppHit.pos.y)
									local minGapZ = org.z + 1.92 + halfZ
									local zMid = math.max(hit.pos.z, minGapZ)
									local midPt = { x = mx, y = my, z = zMid }
									if wlifeSpotAllowedAndSpaced(midPt, playerIndoors, found, existingList)
										and wlifeSpotAllowedAndSpaced(midPt, playerIndoors, gapFallbacks, existingList) then
										local zRay0 = math.min(hit.pos.z, zMid - 0.10)
										local upClear = wlifeStaticRay({ x = mx, y = my, z = zRay0 }, { x = 0, y = 0, z = (zMid - zRay0) + halfZ + 0.08 }, skipId)
										if upClear ~= nil and upClear.pos.z < zMid + halfZ + 0.02 then
											zMid = upClear.pos.z - halfZ - 0.02
											midPt.z = zMid
										end
										if (zMid - halfZ) >= (org.z + 1.88) then
											local aTop = wlifeStaticRay({ x = mx, y = my, z = zMid + halfZ }, { x = -nx * (halfD + 0.16), y = -ny * (halfD + 0.16), z = 0 }, skipId)
											local aBot = wlifeStaticRay({ x = mx, y = my, z = zMid - halfZ }, { x = -nx * (halfD + 0.16), y = -ny * (halfD + 0.16), z = 0 }, skipId)
											local bTop = wlifeStaticRay({ x = mx, y = my, z = zMid + halfZ }, { x = nx * (halfD + 0.16), y = ny * (halfD + 0.16), z = 0 }, skipId)
											local bBot = wlifeStaticRay({ x = mx, y = my, z = zMid - halfZ }, { x = nx * (halfD + 0.16), y = ny * (halfD + 0.16), z = 0 }, skipId)
											if aTop ~= nil and aBot ~= nil and bTop ~= nil and bBot ~= nil
												and aTop.dist >= 0.04 and aTop.dist <= halfD + 0.16
												and bTop.dist >= 0.04 and bTop.dist <= halfD + 0.16
												and aBot.dist >= 0.06 and aBot.dist <= halfD + 0.16
												and bBot.dist >= 0.06 and bBot.dist <= halfD + 0.16 then
												local nGap = { x = -ny, y = nx, z = 0 }
												if wlifeWebAirClear(midPt, nGap, skipId) then
													gapFallbacks[#gapFallbacks + 1] = {
														webKind = "gap",
														x = mx, y = my, z = zMid,
														span = span,
														normal = nGap,
														hubApprox = midPt,
													}
												end
											end
										end
									end
								end
							end
						end
					end
				end
			end
		end
	end

	for i = 1, #gapFallbacks do
		if #found >= want then break end
		local g = gapFallbacks[i]
		if wlifeSpotAllowedAndSpaced(g.hubApprox or g, playerIndoors, found, existingList) then
			found[#found + 1] = g
		end
	end
	return found
end

function M.WlifeHasPrebakedWebs(lv)
	if M.wlifeIgnorePrebaked then return false end
	local tbl = rawget(_G, "MoonshineSpiderWebs")
	if type(tbl) ~= "table" or lv == nil then return false end
	local lvTbl = tbl[lv]
	return type(lvTbl) == "table" and next(lvTbl) ~= nil
end

local function wlifeParseWebCell(raw)
	local list = {}
	if type(raw) ~= "string" or raw == "" then return list end
	for line in string.gmatch(raw, "[^\r\n]+") do
		local code = string.sub(line, 1, 2)
		if code == "CI" or code == "CO" then
			local xs, ys, zs, sps, e1xs, e1ys, e1zs, e2xs, e2ys, e2zs = string.match(
				line, "^C[IO]%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)$"
			)
			if xs and e2zs then
				local x, y, z, span = tonumber(xs), tonumber(ys), tonumber(zs), tonumber(sps) or 0.46
				local e1 = { x = tonumber(e1xs) or 1, y = tonumber(e1ys) or 0, z = tonumber(e1zs) or 0 }
				local e2 = { x = tonumber(e2xs) or 0, y = tonumber(e2ys) or 0, z = tonumber(e2zs) or -1 }
				local nPlane = wlifeNorm3(wlifeCross(e1, e2))
				local hub = {
					x = x + (e1.x + e2.x) * (0.24 * span),
					y = y + (e1.y + e2.y) * (0.24 * span),
					z = z + (e1.z + e2.z) * (0.24 * span),
				}
				list[#list + 1] = {
					webKind = "corner",
					isIndoorWeb = (code == "CI"),
					isWallOnly = false,
					x = x, y = y, z = z,
					span = span,
					normal = nPlane,
					edgeX = e1,
					edgeNegZ = e2,
					hubApprox = hub,
				}
			end
		elseif code == "GI" or code == "GO" then
			local xs, ys, zs, sps, nxs, nys = string.match(
				line, "^G[IO]%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)$"
			)
			if xs and nys then
				local x, y, z, span = tonumber(xs), tonumber(ys), tonumber(zs), tonumber(sps) or 0.48
				local nGap = { x = tonumber(nxs) or 0, y = tonumber(nys) or 1, z = 0 }
				list[#list + 1] = {
					webKind = "gap",
					isIndoorWeb = (code == "GI"),
					isWallOnly = false,
					x = x, y = y, z = z,
					span = span,
					normal = nGap,
					hubApprox = { x = x, y = y, z = z + 0.04 * span },
				}
			end
		elseif code == "WI" then
			local xs, ys, zs, nxs, nys = string.match(
				line, "^WI%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)$"
			)
			if xs and nys then
				local x, y, z = tonumber(xs), tonumber(ys), tonumber(zs)
				local wp = { x = x, y = y, z = z }
				list[#list + 1] = {
					isIndoorWeb = true,
					isWallOnly = true,
					x = x, y = y, z = z,
					normal = { x = tonumber(nxs) or 0, y = tonumber(nys) or 1, z = 0 },
					hubApprox = wp,
				}
			end
		end
	end
	return list
end

-- O(1) prebaked spider/web lookup: parses at most the 4 nearest 32m x 32m cell strings on first visit,
-- performing ZERO runtime raycasts (`RayWorldIntersection`) and ZERO `GetEntitiesInSphere` scans!
function M.WlifePrebakedSpiderSpots(lv, pp, isIndoor, isWallOnly, maxCount, existingList)
	local out = {}
	local tbl = rawget(_G, "MoonshineSpiderWebs")
	if type(tbl) ~= "table" or lv == nil or pp == nil then return out end
	local lvTbl = tbl[lv]
	if type(lvTbl) ~= "table" then return out end

	M.wlifeWebParsed = M.wlifeWebParsed or {}
	local parsedLv = M.wlifeWebParsed[lv]
	if parsedLv == nil then
		parsedLv = {}
		M.wlifeWebParsed[lv] = parsedLv
	end

	local bsz = tonumber(tbl.bucketM) or 32
	local maxR = isWallOnly and 6.5 or 9.2
	local maxR2 = maxR * maxR
	local minZ = isIndoor and (pp.z + 0.35) or (pp.z - 1.95)
	local maxZ = isIndoor and (pp.z + 4.95) or (pp.z + 4.50)
	local bxMin = math.floor((pp.x - maxR) / bsz)
	local bxMax = math.floor((pp.x + maxR) / bsz)
	local byMin = math.floor((pp.y - maxR) / bsz)
	local byMax = math.floor((pp.y + maxR) / bsz)

	local cands = {}
	for bx = bxMin, bxMax do
		for by = byMin, byMax do
			local key = bx * 4096 + by
			local cell = parsedLv[key]
			local raw = lvTbl[key]
			if cell == nil and raw ~= nil then
				cell = wlifeParseWebCell(raw)
				parsedLv[key] = cell
			end
			if cell ~= nil then
				for i = 1, #cell do
					local sp = cell[i]
					if not sp._invalidGap and (sp.isWallOnly == (isWallOnly == true)) and (sp.isIndoorWeb == (isIndoor == true)) then
						local h = sp.hubApprox or sp
						if h.z >= minZ and h.z <= maxZ then
							local d2 = (h.x - pp.x) ^ 2 + (h.y - pp.y) ^ 2
							if d2 >= 0.64 and d2 <= maxR2 then
								local sortD2 = (sp.webKind == "gap") and (d2 * 0.45) or d2
								cands[#cands + 1] = { d2 = sortD2, sp = sp }
							end
						end
					end
				end
			end
		end
	end

	if #cands == 0 then return out end
	table.sort(cands, function(a, b) return a.d2 < b.d2 end)

	local want = math.max(1, tonumber(maxCount) or 1)
	local sep2 = isWallOnly and 2.25 or 3.24
	for i = 1, #cands do
		local sp = cands[i].sp
		local h = sp.hubApprox or sp
		local ok = true
		for j = 1, #out do
			local oh = out[j].hubApprox or out[j]
			if (oh.x - h.x) ^ 2 + (oh.y - h.y) ^ 2 + (oh.z - h.z) ^ 2 < sep2 then
				ok = false
				break
			end
		end
		if ok and type(existingList) == "table" then
			local wantWall = (isWallOnly == true)
			for j = 1, #existingList do
				local w = existingList[j]
				if w ~= nil and not w.fadingOut and w.taxon == "spider" and ((w.webEnt == nil) == wantWall) and w.pos ~= nil then
					if (w.pos.x - h.x) ^ 2 + (w.pos.y - h.y) ^ 2 + (w.pos.z - h.z) ^ 2 < sep2 then
						ok = false
						break
					end
				end
			end
		end
		if ok then
			out[#out + 1] = sp
			if #out >= want then break end
		end
	end
	return out
end

function M.WlifeFindSpiderSpot(pp, me, isIndoor)
	local list = M.WlifeFindSpiderSpots(pp, me, isIndoor, 1, M.wlifeActive)
	return list[1]
end

-- Permanently cache dynamically discovered outbuilding/cellar spots into `M.wlifeWebParsed[lv]`
-- so subsequent visits to the same unseeded shed/barn/cellar run in O(1) (`0` rays, `0` spheres)!
function M.WlifeCacheDiscoveredSpots(lv, spots, isIndoor, isWallOnly)
	if lv == nil or type(spots) ~= "table" or #spots == 0 then return 0 end
	local tbl = rawget(_G, "MoonshineSpiderWebs")
	local bsz = (type(tbl) == "table" and tonumber(tbl.bucketM)) or 32
	local lvTbl = (type(tbl) == "table" and type(tbl[lv]) == "table") and tbl[lv] or nil
	M.wlifeWebParsed = M.wlifeWebParsed or {}
	local parsedLv = M.wlifeWebParsed[lv]
	if parsedLv == nil then
		parsedLv = {}
		M.wlifeWebParsed[lv] = parsedLv
	end
	local added = 0
	for i = 1, #spots do
		local sp = spots[i]
		if sp ~= nil then
			sp.isIndoorWeb = (isIndoor == true)
			sp.isWallOnly = (isWallOnly == true)
			local h = sp.hubApprox or sp
			local bx = math.floor(h.x / bsz)
			local by = math.floor(h.y / bsz)
			local key = bx * 4096 + by
			local cell = parsedLv[key]
			if cell == nil then
				cell = (lvTbl ~= nil and lvTbl[key] ~= nil) and wlifeParseWebCell(lvTbl[key]) or {}
				parsedLv[key] = cell
			end
			local dup = false
			for j = 1, #cell do
				local ex = cell[j]
				if (ex.isWallOnly == sp.isWallOnly) and (ex.isIndoorWeb == sp.isIndoorWeb) then
					local eh = ex.hubApprox or ex
					if (eh.x - h.x) ^ 2 + (eh.y - h.y) ^ 2 + (eh.z - h.z) ^ 2 < 2.25 then
						dup = true
						break
					end
				end
			end
			if not dup then
				cell[#cell + 1] = sp
				added = added + 1
			end
		end
	end
	return added
end

-- Evict/fade out up to `countNeeded` outdoor creatures from `M.ambientPool` (furthest from `pp` first)
-- so indoor cellar/shed/outbuilding cobwebs always claim pool slots immediately even when open doorways
-- keep outdoor moths, butterflies, or hedgehogs active!
function M.WlifeEvictOutdoorForIndoor(pp, now, countNeeded)
	local need = math.floor(tonumber(countNeeded) or 0)
	if need <= 0 or type(M.ambientPool) ~= "table" or M.StartAmbientFadeOut == nil then return 0 end
	local ref = pp or { x = 0, y = 0, z = 0 }
	local cands = {}
	for i = 1, #M.ambientPool do
		local r = M.ambientPool[i]
		if r ~= nil and not r.fadingOut
			and (M.AmbientEntityLive == nil or M.AmbientEntityLive(r))
			and r ~= M.bflyHandButterfly
			and not r.isIndoorWeb
			and r.species ~= "house_spider" then
			local rp = r.pos or ref
			local d2 = (rp.x - ref.x) ^ 2 + (rp.y - ref.y) ^ 2 + ((rp.z - ref.z) * 0.5) ^ 2
			cands[#cands + 1] = { rec = r, d2 = d2 }
		end
	end
	table.sort(cands, function(a, b) return a.d2 > b.d2 end)
	local evicted = 0
	for i = 1, math.min(need, #cands) do
		if M.StartAmbientFadeOut(cands[i].rec, now, M.ambientFadeOutSec) then
			evicted = evicted + 1
		end
	end
	return evicted
end

-- Deferred quiet-frame room probe for sheds, woodsheds, barns, stables, and cellars that lack
-- prebaked `CI` seeds in `MoonshineSpiderWebs[lv]`. Runs `75 ms` off `WatchTick` (at most once
-- per `7m x 7m x 2.5m` room cell per session, with 1 streaming-settle retry if 0 walls were ready!)
-- so outdoor exploration has zero frame spikes.
function M.WlifeProbeUnseededRoom(lv, rkey)
	M.wlifeRoomProbePending = false
	if not M.wlifeEnabled or M.bflyHandMode or lv == nil then return end
	local cpuT0 = M.CpuClockMs ~= nil and M.CpuClockMs() or nil
	local me = M.Player()
	local pp = me and me.GetWorldPos and me:GetWorldPos() or nil
	if me == nil or pp == nil then return end
	local indoors = M.BflyPointIndoors ~= nil and M.BflyPointIndoors(pp) or false
	local underRoof = M.WlifePlayerUnderRoof(pp, me, indoors)
	local hab = nil
	local addedWebs, addedWall = 0, 0
	if underRoof then
		hab = M.WlifeIndoorWebHabitat(pp, me)
		if hab == "outbuilding" or hab == "cellar" then
			M.wlifePlayerInShelter = true
			local skipId = me and me.id or nil
			local rawSpots = M.WlifeFindSpiderSpots(pp, me, false, (M.wlifeMaxIndoorWebs or 3) + 2, M.wlifeActive, true)
			local spots = {}
			for i = 1, #rawSpots do
				local s = rawSpots[i]
				if wlifeSpotSameSideOfWall(pp, s.hubApprox or s, skipId) then
					spots[#spots + 1] = s
					if #spots >= (M.wlifeMaxIndoorWebs or 3) then break end
				end
			end
			local rawWall = M.WlifeFindSpiderSpots(pp, me, true, 2, M.wlifeActive, true)
			local wallSpots = {}
			for i = 1, #rawWall do
				if wlifeSpotSameSideOfWall(pp, rawWall[i], skipId) then
					wallSpots[1] = rawWall[i]
					break
				end
			end
			addedWebs = M.WlifeCacheDiscoveredSpots(lv, spots, true, false)
			addedWall = M.WlifeCacheDiscoveredSpots(lv, wallSpots, true, true)
			-- If streaming physics wasn't ready yet right after a fast arrival (`addedWebs == 0`), allow 1 retry!
			if addedWebs == 0 and rkey ~= nil then
				M.wlifeRoomRetries = M.wlifeRoomRetries or {}
				local tries = (M.wlifeRoomRetries[rkey] or 0) + 1
				M.wlifeRoomRetries[rkey] = tries
				if tries < 2 and M.wlifeProbedRooms and M.wlifeProbedRooms[lv] then
					M.wlifeProbedRooms[lv][rkey] = nil
				end
			end
		end
	end
	if cpuT0 ~= nil and M.RecordCpuMs ~= nil then
		M.RecordCpuMs("WlifeProbeUnseededRoom", M.CpuClockMs() - cpuT0,
			string.format("hab=%s webs=%d wall=%d", tostring(hab), addedWebs, addedWall))
	end
	if addedWebs > 0 or addedWall > 0 then
		M.UpdateWildlife(pp)
	end
end

-- Detect a nearby vertical outdoor tree trunk (`diameter ~0.22..1.25 m`, hits at both `gz+1.2m` and `gz+2.8m`).
function M.WlifeFindTreeTrunk(pp, me)
	if pp == nil then return nil end
	local skipId = me and me.id or nil
	for a = 0, 15 do
		local ang = a * 0.39269908169872414
		local dx, dy = math.cos(ang), math.sin(ang)
		local rMax = 11.5
		local hLow = wlifeStaticRay({ x = pp.x, y = pp.y, z = pp.z + 1.20 }, { x = dx * rMax, y = dy * rMax, z = 0 }, skipId)
		if hLow ~= nil and hLow.dist >= 2.2 and math.abs(hLow.normal.z) < 0.28 then
			local hHigh = wlifeStaticRay({ x = pp.x, y = pp.y, z = pp.z + 2.85 }, { x = dx * (hLow.dist + 0.45), y = dy * (hLow.dist + 0.45), z = 0 }, skipId)
			if hHigh ~= nil and math.abs(hHigh.dist - hLow.dist) <= 0.35 then
				-- Confirm it's a slender vertical trunk (not a wide building wall) by checking tangential clearance 0.72 m aside
				local nx, ny = hLow.normal.x, hLow.normal.y
				local nl = math.sqrt(nx * nx + ny * ny)
				if nl > 1e-4 then
					nx, ny = nx / nl, ny / nl
					local tx, ty = -ny, nx
					local sidePt = { x = hLow.pos.x + nx * 0.35 + tx * 0.72, y = hLow.pos.y + ny * 0.35 + ty * 0.72, z = pp.z + 1.4 }
					local sideWall = wlifeStaticRay(sidePt, { x = -nx * 0.70, y = -ny * 0.70, z = 0 }, skipId)
					if sideWall == nil then
						local gx = hLow.pos.x + nx * 0.04
						local gy = hLow.pos.y + ny * 0.04
						local gz = M.Ground(gx, gy, pp.z + 1.5) or pp.z
						local rawTz = (System ~= nil and System.GetTerrainElevation ~= nil) and System.GetTerrainElevation(gx, gy) or nil
						local tz = tonumber(rawTz) or gz
						local ptAir = { x = gx + nx * 0.5, y = gy + ny * 0.5, z = gz + 0.5 }
						if math.abs(gz - tz) < 0.85 and (M.BflyPointIndoors == nil or not M.BflyPointIndoors(ptAir)) then
							return {
								x = gx, y = gy, z = gz,
								normal = { x = nx, y = ny, z = 0 },
								dist = hLow.dist,
							}
						end
					end
				end
			end
		end
	end
	return nil
end

-- =============================================================================
-- PHASE 1A: ODONATA (Dragonflies & Damselflies)
-- =============================================================================

function M.WlifePickOdonataSpecies(habitat, seed)
	local k = math.abs(math.floor(seed or 0)) % 20
	if habitat == "stream" then
		if k < 13 then return "demoiselle" end
		return "broad_bodied_chaser"
	end
	if k < 9 then
		return "emperor_dragonfly"
	elseif k < 17 then
		return "broad_bodied_chaser"
	else
		return "demoiselle"
	end
end

local function pickWaterSkimTarget(info, pp, fromPos, seed)
	local samples = info and info.samples or {}
	if #samples == 0 then return nil end
	local _, fwd = M.StickCameraBasis(M.Player())
	local fx, fy = (fwd and fwd.x) or 0.0, (fwd and fwd.y) or 1.0
	local best, bestScore = nil, -1e9
	for attempt = 1, math.min(#samples, 10) do
		local idx = ((math.abs(math.floor((seed or 0) + attempt * 5))) % #samples) + 1
		local ws = samples[idx]
		local jitterAng = ((seed or 0) * 1.7 + attempt * 2.1) % 6.28318
		local tx = ws.x + math.cos(jitterAng) * 0.85
		local ty = ws.y + math.sin(jitterAng) * 0.85
		local tz = ws.waterZ + wlifeRand(0.24, 0.54)
		local cand = { x = tx, y = ty, z = tz, waterZ = ws.waterZ }
		local dPlayer = math.sqrt((tx - pp.x) ^ 2 + (ty - pp.y) ^ 2)
		local dMove = fromPos and math.sqrt((tx - fromPos.x) ^ 2 + (ty - fromPos.y) ^ 2) or 4.0
		if dPlayer >= 1.4 and dPlayer <= 15.5 and dMove >= 1.2 then
			local clear = (fromPos == nil) or (M.BflyRayHit == nil) or (M.BflyRayHit(fromPos, cand) == nil)
			if clear then
				local dot = ((tx - pp.x) * fx + (ty - pp.y) * fy) / math.max(0.1, dPlayer)
				local score = (dot > 0.15 and dot * 2.4 or 0.0) - math.abs(dPlayer - 5.2) * 0.32 + math.min(dMove, 6.0) * 0.22
				if score > bestScore then
					bestScore = score
					best = cand
				end
			end
		end
	end
	if best ~= nil then return best end
	local ws = samples[((math.abs(math.floor(seed or 0))) % #samples) + 1]
	return { x = ws.x, y = ws.y, z = ws.waterZ + 0.34, waterZ = ws.waterZ }
end

local function pickWatersidePerch(info, pp, fromPos, excludeW)
	local perches = info and info.perches or {}
	if #perches == 0 then return nil end
	local best, bestScore = nil, -1e9
	local _, fwd = M.StickCameraBasis(M.Player())
	local fx, fy = (fwd and fwd.x) or 0.0, (fwd and fwd.y) or 1.0
	for i = 1, #perches do
		local p = perches[i]
		local occupied = false
		for j = 1, #M.wlifeActive do
			local o = M.wlifeActive[j]
			if o ~= excludeW and not o.fadingOut and o.perchAnchor ~= nil then
				if (o.perchAnchor.x - p.x) ^ 2 + (o.perchAnchor.y - p.y) ^ 2 < 0.75 then
					occupied = true
					break
				end
			end
		end
		if not occupied then
			local d = math.sqrt((p.x - pp.x) ^ 2 + (p.y - pp.y) ^ 2)
			if d >= 1.2 and d <= 14.5 then
				local clear = (fromPos == nil) or (M.BflyCanReachTarget == nil) or M.BflyCanReachTarget(fromPos, p)
				if clear then
					local dot = ((p.x - pp.x) * fx + (p.y - pp.y) * fy) / math.max(0.1, d)
					local score = (dot > 0.2 and dot * 2.5 or 0.0) + (p.isPlantPerch and 1.2 or 0.0) - d * 0.35
					if score > bestScore then
						bestScore = score
						best = p
					end
				end
			end
		end
	end
	return best
end

function M.WlifeStartSkimDart(w, target, now, fastStartle)
	if w == nil or target == nil then return end
	w.perchAnchor = nil
	w.dartFrom = { x = w.pos.x, y = w.pos.y, z = w.pos.z }
	w.dartTo = { x = target.x, y = target.y, z = target.z, waterZ = target.waterZ }
	local dx, dy, dz = target.x - w.pos.x, target.y - w.pos.y, target.z - w.pos.z
	local dist = math.max(0.4, math.sqrt(dx * dx + dy * dy + dz * dz))
	local spd = (w.spec.dartSpeed or 3.0) * (fastStartle and 1.30 or wlifeRand(0.88, 1.14))
	w.dartT0 = now
	w.dartDur = math.max(0.42, math.min(4.2, dist / spd))
	w.dartArcZ = (w.spec.suborder == "zygoptera") and wlifeRand(0.10, 0.24) or wlifeRand(0.03, 0.11)
	w.dartSide = ((w.id % 2 == 0) and 1.0 or -1.0) * math.min(0.45, dist * 0.08)
	w.state = target.isPerchDest and "approach_perch" or "skim_dart"
	if target.isPerchDest then
		w.perchAnchor = target
	end
	local clipSpd = (w.spec.suborder == "zygoptera") and 0.92 or (fastStartle and 1.55 or 1.30)
	M.WlifePlayClip(w, w.spec.dartClip or "odonata_fly_dart", clipSpd, 0.12)
end

function M.WlifeStartHoverGuard(w, now)
	w.state = "hover_guard"
	w.hoverOrigin = { x = w.pos.x, y = w.pos.y, z = w.pos.z }
	w.stateUntil = now + wlifeRand(1.5, 3.6)
	w.nextYawSnapAt = now + wlifeRand(0.65, 1.45)
	M.WlifePlayClip(w, w.spec.hoverClip or "odonata_hover", (w.spec.suborder == "zygoptera") and 0.88 or 1.18, 0.14)
end

local function spawnWildlifeEntity(prefix, model, pos, dir, scale, mtlOverride)
	if System == nil or System.SpawnEntity == nil then return nil, nil end
	M.wlifeSeq = (M.wlifeSeq or 0) + 1
	local nm = "mn_wlife_" .. prefix .. "_" .. tostring(M.wlifeSeq)
	local sc = scale or 1.0
	local ok, ent = pcall(System.SpawnEntity, {
		class = "BasicEntity",
		name = nm,
		position = { x = pos.x, y = pos.y, z = pos.z },
		orientation = { x = dir.x or 0, y = dir.y or 1, z = dir.z or 0 },
		scale = { x = sc, y = sc, z = sc },
		properties = {
			object_Model = model,
			bCastShadow = 0,
			Render = { bCastShadow = 0 },
			Physics = { bPhysicalize = false, bRigidBody = false, bPushableByPlayers = false },
		},
	})
	if not ok or ent == nil then return nil, nil end
	if ent.SetScale ~= nil then pcall(function() ent:SetScale(sc) end) end
	if ent.SetViewDistUnlimited ~= nil then pcall(function() ent:SetViewDistUnlimited() end) end
	if mtlOverride ~= nil and ent.SetMaterial ~= nil then pcall(function() ent:SetMaterial(mtlOverride) end) end
	if M.BflyDisableWorldShadows ~= nil then M.BflyDisableWorldShadows(ent) end
	M.wlifeEntities[nm] = true
	return ent, nm
end

function M.WlifeSpawnOdonata(speciesSlug, info, pp, now, slotIdx)
	local spec = M.wlifeOdonataSpecies[speciesSlug]
	if spec == nil then return nil end

	local scale = (spec.spanMm or 70.0) / M.wlifeOdonataBaseSpanMm
	local yaw = (((M.wlifeSeq or 0) * 137.5) % 360.0) * math.pi / 180.0
	local fx, fy = math.cos(yaw), math.sin(yaw)

	local startPerched = (math.random() < (spec.perchChance or 0.35))
	local perch = startPerched and pickWatersidePerch(info, pp, nil, nil) or nil
	local sx, sy, sz
	local initState = "hover_guard"
	if perch ~= nil then
		local bx, by, bz = 0.0, 0.0, 0.0
		if perch.isPlantPerch and M.BflyBloomSwayOffset ~= nil then
			bx, by, bz = M.BflyBloomSwayOffset(perch, M.BflyShaderTime and M.BflyShaderTime(now) or now)
		end
		sx, sy, sz = perch.x + bx, perch.y + by, perch.z + bz
		initState = "perch_bank"
	else
		local skimPt = pickWaterSkimTarget(info, pp, nil, (M.wlifeSeq or 0) + (slotIdx or 1) * 7)
		if skimPt == nil then return nil end
		sx, sy, sz = skimPt.x, skimPt.y, skimPt.z
		initState = (((M.wlifeSeq or 0) % 2) == 0) and "hover_guard" or "skim_dart"
	end

	local ent, nm = spawnWildlifeEntity("odo", spec.cdf, { x = sx, y = sy, z = sz }, { x = fx, y = fy, z = 0 }, scale)
	if ent == nil then return nil end

	local w = {
		id = M.wlifeSeq,
		name = nm,
		ent = ent,
		isBfly = false,
		isWildlife = true,
		taxon = "odonata",
		species = speciesSlug,
		spec = spec,
		scale = scale,
		pos = { x = sx, y = sy, z = sz },
		dir = { x = fx, y = fy, z = 0 },
		phase = (M.wlifeSeq * 1.91) % 6.28318,
		state = initState,
		perchAnchor = perch,
		hoverOrigin = (initState == "hover_guard") and { x = sx, y = sy, z = sz } or nil,
		stateUntil = now + (initState == "perch_bank" and wlifeRand(4.5, 9.8) or wlifeRand(1.6, 3.4)),
		nextYawSnapAt = now + wlifeRand(0.7, 1.5),
		clip = "",
		clipSpeed = 1.0,
	}

	if initState == "perch_bank" then
		M.WlifePlayClip(w, spec.perchClip, wlifeRand(0.88, 1.12), 0.12)
	elseif initState == "skim_dart" then
		local nxt = pickWaterSkimTarget(info, pp, w.pos, M.wlifeSeq + 13)
		if nxt ~= nil then
			M.WlifeStartSkimDart(w, nxt, now, false)
		else
			M.WlifeStartHoverGuard(w, now)
		end
	else
		M.WlifePlayClip(w, spec.hoverClip, (spec.suborder == "zygoptera") and 0.88 or 1.18, 0.12)
	end

	M.wlifeActive[#M.wlifeActive + 1] = w
	if M.RegisterAmbientEntity ~= nil then M.RegisterAmbientEntity(w, pp, now) end
	M.WlifeEnsureFastTick()
	return w
end

function M.WlifeChooseNextAction(w, info, pp, now)
	if info == nil or not info.hasWater then
		if M.StartAmbientFadeOut ~= nil then M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec) end
		return
	end
	local roll = math.random()
	if roll < (w.spec.perchChance or 0.30) then
		local perch = pickWatersidePerch(info, pp, w.pos, w)
		if perch ~= nil then
			local dest = {
				x = perch.x, y = perch.y, z = perch.z,
				lift = perch.lift, bendK = perch.bendK,
				isPlantPerch = perch.isPlantPerch, isShorePerch = perch.isShorePerch,
				waterZ = perch.waterZ, isPerchDest = true,
			}
			M.WlifeStartSkimDart(w, dest, now, false)
			return
		end
	end
	if w.state ~= "hover_guard" and roll < ((w.spec.perchChance or 0.30) + (w.spec.hoverChance or 0.32)) then
		M.WlifeStartHoverGuard(w, now)
		return
	end
	local nxt = pickWaterSkimTarget(info, pp, w.pos, w.id * 11 + math.floor(now * 3))
	if nxt ~= nil then
		M.WlifeStartSkimDart(w, nxt, now, false)
	else
		M.WlifeStartHoverGuard(w, now)
	end
end

-- =============================================================================
-- PHASE 1B: AMPHIBIANS (Pond Frogs & Rainy-Weather Fire Salamanders)
-- =============================================================================

function M.WlifeSpawnAmphibian(speciesSlug, pos, waterTarget, pp, now)
	local spec = M.wlifeAmphibianSpecies[speciesSlug]
	if spec == nil or pos == nil then return nil end

	local dir = { x = 0, y = 1, z = 0 }
	if waterTarget ~= nil then
		local dx, dy = waterTarget.x - pos.x, waterTarget.y - pos.y
		local dl = math.sqrt(dx * dx + dy * dy)
		if dl > 1e-3 then dir = { x = dx / dl, y = dy / dl, z = 0 } end
	else
		local yaw = (((M.wlifeSeq or 0) * 113.0) % 360.0) * math.pi / 180.0
		dir = { x = math.cos(yaw), y = math.sin(yaw), z = 0 }
	end

	local gz, ang = M.WlifeGroundPose(pos.x, pos.y, pos.z, dir, spec.halfSpan or 0.08)
	local sp = { x = pos.x, y = pos.y, z = gz }
	local ent, nm = spawnWildlifeEntity("amp", spec.cdf, sp, dir, spec.scale or 1.0)
	if ent == nil then return nil end
	if ent.SetAngles ~= nil then pcall(function() ent:SetAngles(ang) end) end

	local w = {
		id = M.wlifeSeq,
		name = nm,
		ent = ent,
		isBfly = false,
		isWildlife = true,
		taxon = "amphibian",
		species = speciesSlug,
		spec = spec,
		scale = spec.scale or 1.0,
		pos = sp,
		dir = dir,
		state = (spec.kind == "frog") and "frog_sit" or "sal_walk",
		waterTarget = waterTarget,
		nextCroakAt = now + wlifeRand(2.5, 7.5),
		stateUntil = now + wlifeRand(4.0, 9.0),
		clip = "",
		clipSpeed = 1.0,
	}

	if spec.kind == "frog" then
		M.WlifePlayClip(w, spec.idleClip, wlifeRand(0.92, 1.08), 0.14, true)
	else
		M.WlifePlayClip(w, spec.walkClip, 0.95, 0.16, true)
	end

	M.wlifeActive[#M.wlifeActive + 1] = w
	if M.RegisterAmbientEntity ~= nil then M.RegisterAmbientEntity(w, pp, now) end
	M.WlifeEnsureFastTick()
	return w
end

function M.WlifeFrogStartLeap(w, now)
	if w == nil or w.state == "frog_leap" or w.state == "frog_dive" then return end
	local wt = w.waterTarget
	if wt == nil then
		wt = { x = w.pos.x + w.dir.x * 1.45, y = w.pos.y + w.dir.y * 1.45, waterZ = w.pos.z - 0.08 }
	end
	local dx, dy = wt.x - w.pos.x, wt.y - w.pos.y
	local dl = math.sqrt(dx * dx + dy * dy)
	local jumpDist = math.min(2.1, math.max(1.1, dl))
	if dl > 1e-3 then
		dx, dy = dx / dl, dy / dl
		w.dir = { x = dx, y = dy, z = 0 }
	else
		dx, dy = w.dir.x, w.dir.y
	end
	w.jumpFrom = { x = w.pos.x, y = w.pos.y, z = w.pos.z }
	w.jumpTo = {
		x = w.pos.x + dx * jumpDist,
		y = w.pos.y + dy * jumpDist,
		z = (wt.waterZ or w.pos.z) - 0.02,
		waterZ = wt.waterZ or w.pos.z,
	}
	w.jumpT0 = now
	w.jumpDur = 0.68
	w.jumpApex = 0.42
	w.state = "frog_leap"
	M.WlifePlayClip(w, w.spec.jumpClip or "frog_jump", 1.35, 0.08, false)
end

-- =============================================================================
-- PHASE 2: REPTILES (Grass Snake, Slow Worm, Adder, Sand Lizard, Wall Lizard)
-- =============================================================================

function M.WlifeSpawnReptile(speciesSlug, pos, dirIn, pp, now, wallNormal)
	local spec = M.wlifeReptileSpecies[speciesSlug]
	if spec == nil or pos == nil then return nil end

	local dir = dirIn
	if dir == nil then
		local yaw = (((M.wlifeSeq or 0) * 97.0) % 360.0) * math.pi / 180.0
		dir = { x = math.cos(yaw), y = math.sin(yaw), z = 0 }
	end

	local sp, ang
	if wallNormal ~= nil then
		sp = { x = pos.x, y = pos.y, z = pos.z }
		ang = M.WlifeAnglesFromBasis(dir, wallNormal)
	else
		local gz
		gz, ang = M.WlifeGroundPose(pos.x, pos.y, pos.z, dir, spec.halfSpan or 0.16)
		sp = { x = pos.x, y = pos.y, z = gz }
	end

	local ent, nm = spawnWildlifeEntity("rep", spec.cdf, sp, dir, spec.scale or 1.0)
	if ent == nil then return nil end
	if ent.SetAngles ~= nil then pcall(function() ent:SetAngles(ang) end) end

	local w = {
		id = M.wlifeSeq,
		name = nm,
		ent = ent,
		isBfly = false,
		isWildlife = true,
		taxon = "reptile",
		species = speciesSlug,
		spec = spec,
		scale = spec.scale or 1.0,
		pos = sp,
		dir = dir,
		wallNormal = wallNormal,
		state = "rep_bask",
		stateUntil = now + wlifeRand(4.5, 11.0),
		clip = "",
		clipSpeed = 1.0,
	}

	M.WlifePlayClip(w, spec.idleClip, wlifeRand(0.88, 1.12), 0.16, true)
	M.wlifeActive[#M.wlifeActive + 1] = w
	if M.RegisterAmbientEntity ~= nil then M.RegisterAmbientEntity(w, pp, now) end
	M.WlifeEnsureFastTick()
	return w
end

-- =============================================================================
-- PHASE 3: ARACHNIDS (Cross Orb-Weaver + Radial Web & Barn/Cellar Funnel-Weaver)
-- =============================================================================

function M.WlifePickWebVariant(spec, spot, isCorner)
	if spec == nil then return nil, 1 end
	local list = isCorner and spec.cornerWebVariants or spec.webVariants
	if type(list) ~= "table" or #list == 0 then
		local mtl = isCorner and (spec.cornerWebMtl or spec.webMtl) or spec.webMtl
		return { mtl = mtl, hubU = isCorner and 0.24 or 0.50, hubV = isCorner and 0.24 or 0.46 }, 1
	end
	local n = #list
	local idx = tonumber(spot and spot.variant)
	if idx == nil then
		local sx = tonumber(spot and spot.x) or 0.0
		local sy = tonumber(spot and spot.y) or 0.0
		local sz = tonumber(spot and spot.z) or 0.0
		local h = math.floor(math.abs(sx * 13.7 + sy * 29.3 + sz * 7.1) + 0.5)
		idx = (h % n) + 1
	else
		idx = ((math.floor(idx) - 1) % n) + 1
	end
	return list[idx], idx
end

function M.WlifeSpawnSpider(speciesSlug, spot, pp, now)
	local spec = M.wlifeSpiderSpecies[speciesSlug]
	if spec == nil or spot == nil or spot._invalidGap then return nil end

	local nrm = wlifeNorm3(spot.normal or { x = 0, y = -1, z = 0 })
	local scale = spec.scale or 1.0
	local webSpan = tonumber(spot.span) or 0.44
	local isCorner = (spec.kind == "orb" and spot.webKind == "corner")
	local webVar, webVarIdx = M.WlifePickWebVariant(spec, spot, isCorner)
	local webPos = { x = spot.x, y = spot.y, z = spot.z }
	local sp
	local retreatPos = nil
	local e1, e2 = nil, nil
	local fwd
	if isCorner then
		-- Unified 3D corner basis: local +X = `e1`, local -Z = `e2` (`e1 . e2 == 0` for ceiling corners,
		-- sloped barn rafters/vault shoulders, AND 90-deg wall-to-wall cellar corners!).
		local wn = wlifeNorm3(spot.wallNormal or { x = nrm.y, y = -nrm.x, z = 0 })
		e1 = spot.edgeX and wlifeNorm3(spot.edgeX) or wn
		e2 = spot.edgeNegZ and wlifeNorm3(spot.edgeNegZ) or { x = 0, y = 0, z = -1 }
		-- Spawn-time ceiling & exposed-beam flush anchor check (runs once per spawned web, <= 2 rays = ~0.003 ms):
		-- Exposed KCD2 wooden beam ceilings (`mat_wood`, slab thickness >= 0.22 m) have chamfered wall sockets
		-- and ~0.38 m beam widths; tucking +0.062 m into the beam with a 0.39 m span bridges rounded beam ends
		-- and wall-beam crevices cleanly without overhanging past wall-parallel beams.
		if e2.z < -0.82 and Physics ~= nil and Physics.RayWorldIntersection ~= nil then
			local flags = (rawget(_G, "ent_static") or 1) + (rawget(_G, "ent_terrain") or 16) + (rawget(_G, "ent_sleeping_rigid") or 2)
			local hUp = {}
			local okUp, nUp = pcall(Physics.RayWorldIntersection,
				{ x = webPos.x + e1.x * 0.16, y = webPos.y + e1.y * 0.16, z = webPos.z - 0.35 },
				{ x = 0, y = 0, z = 0.85 }, 1, flags, nil, nil, hUp)
			if okUp and type(nUp) == "number" and nUp > 0 and hUp[1] ~= nil and hUp[1].pos ~= nil then
				local cz = hUp[1].pos.z
				local surf = (System ~= nil and System.GetSurfaceTypeNameById ~= nil and hUp[1].surface ~= nil)
					and tostring(System.GetSurfaceTypeNameById(hUp[1].surface) or "") or ""
				if string.find(surf, "wood", 1, true) ~= nil then
					local hDn = {}
					local okDn, nDn = pcall(Physics.RayWorldIntersection,
						{ x = webPos.x + e1.x * 0.16, y = webPos.y + e1.y * 0.16, z = cz + 0.52 },
						{ x = 0, y = 0, z = -0.50 }, 1, flags, nil, nil, hDn)
					local beamThick = (okDn and type(nDn) == "number" and nDn > 0 and hDn[1] ~= nil and hDn[1].pos ~= nil)
						and (hDn[1].pos.z - cz) or 0.0
					if beamThick >= 0.22 then
						webPos.z = cz + 0.062
						webSpan = math.min(webSpan, 0.39)
						webPos.x = webPos.x - e1.x * 0.012
						webPos.y = webPos.y - e1.y * 0.012
					else
						webPos.z = cz + 0.026
					end
				elseif math.abs(cz - webPos.z) <= 0.35 then
					webPos.z = cz + 0.026
				end
			end
		end
		nrm = wlifeNorm3(wlifeCross(e1, e2))
		local hu = (webVar and webVar.hubU) or 0.24
		local hv = (webVar and webVar.hubV) or 0.24
		sp = {
			x = webPos.x + (e1.x * hu + e2.x * hv) * webSpan,
			y = webPos.y + (e1.y * hu + e2.y * hv) * webSpan,
			z = webPos.z + (e1.z * hu + e2.z * hv) * webSpan,
		}
		retreatPos = {
			x = webPos.x + (e1.x + e2.x) * 0.04,
			y = webPos.y + (e1.y + e2.y) * 0.04,
			z = webPos.z + (e1.z + e2.z) * 0.04,
		}
		fwd = wlifeNorm3({ x = e1.x * hu + e2.x * hv, y = e1.y * hu + e2.y * hv, z = e1.z * hu + e2.z * hv })
	else
		-- Side-attached bridge web (`moonshine_orb_web*`):
		--   1. Enforce above-head clearance (`bottom edge >= floorZ + 1.90 m`, above Henry's 1.85 m head!) by lifting
		--      low prebaked/dynamic `gap` spots up between the same two opposing jambs/walls/trunks (and rejecting
		--      short waist/chest-high props where the side supports or overhead ceiling cannot clear 1.90 m!).
		--   2. Snap exact midpoint & span across the opposing jambs at the elevated height and cache onto `spot`!
		if spec.kind == "orb" and Physics ~= nil and Physics.RayWorldIntersection ~= nil and not spot._elevatedGap then
			local flags = (rawget(_G, "ent_static") or 1) + (rawget(_G, "ent_terrain") or 16) + (rawget(_G, "ent_sleeping_rigid") or 2)
			local skipId = (M.Player ~= nil and M.Player() ~= nil) and M.Player().id or nil
			local hFlr = {}
			local okF, nF = pcall(Physics.RayWorldIntersection,
				{ x = webPos.x, y = webPos.y, z = webPos.z + 0.25 },
				{ x = 0, y = 0, z = -5.50 }, 1, flags, skipId, nil, hFlr)
			local floorZ = (okF and type(nF) == "number" and nF > 0 and hFlr[1] ~= nil and hFlr[1].pos ~= nil)
				and hFlr[1].pos.z
				or ((pp ~= nil and ((webPos.x - pp.x) ^ 2 + (webPos.y - pp.y) ^ 2) <= 100.0) and pp.z or (webPos.z - 2.40))
			local zCeil0 = math.max(webPos.z - 0.10, floorZ + 1.55)
			local hCeil = {}
			local okCl, nCl = pcall(Physics.RayWorldIntersection,
				{ x = webPos.x, y = webPos.y, z = zCeil0 },
				{ x = 0, y = 0, z = (floorZ + 3.85) - zCeil0 }, 1, flags, skipId, nil, hCeil)
			local ceilZ = (okCl and type(nCl) == "number" and nCl > 0 and hCeil[1] ~= nil and hCeil[1].pos ~= nil)
				and hCeil[1].pos.z or nil
			if ceilZ ~= nil and ceilZ < floorZ + 2.02 then
				spot._invalidGap = true
				return nil
			end

			local gx, gy = nrm.y, -nrm.x
			local gl = math.sqrt(gx * gx + gy * gy)
			if gl > 1e-4 then
				gx, gy = gx / gl, gy / gl
				local maxHalf = math.max(0.85, webSpan * 0.85)
				local tryZs = { math.max(webPos.z, floorZ + 2.22), floorZ + 2.08, floorZ + 2.42 }
				if ceilZ ~= nil then
					table.insert(tryZs, 1, math.max(floorZ + 2.04, math.min(ceilZ - 0.24, floorZ + 2.38)))
				end
				local placed = false
				for _, tryZ in ipairs(tryZs) do
					if ceilZ == nil or tryZ < ceilZ - 0.12 then
						local probePt = { x = webPos.x, y = webPos.y, z = tryZ }
						local hPos, hNeg = {}, {}
						local okP, nP = pcall(Physics.RayWorldIntersection, probePt, { x = gx * maxHalf, y = gy * maxHalf, z = 0 }, 1, flags, skipId, nil, hPos)
						local okN, nN = pcall(Physics.RayWorldIntersection, probePt, { x = -gx * maxHalf, y = -gy * maxHalf, z = 0 }, 1, flags, skipId, nil, hNeg)
						if okP and okN and type(nP) == "number" and nP > 0 and type(nN) == "number" and nN > 0
							and hPos[1] ~= nil and hPos[1].pos ~= nil and hNeg[1] ~= nil and hNeg[1].pos ~= nil then
							local fullW = (hPos[1].dist or 0) + (hNeg[1].dist or 0)
							if fullW >= 0.22 and fullW <= 1.35 then
								local midX = 0.5 * (hPos[1].pos.x + hNeg[1].pos.x)
								local midY = 0.5 * (hPos[1].pos.y + hNeg[1].pos.y)
								local newSpan = fullW + 0.05
								local halfW = 0.5 * fullW
								local halfZ = 0.44 * newSpan
								local candZ = math.max(tryZ, floorZ + 1.90 + halfZ)
								if ceilZ ~= nil then
									candZ = math.min(candZ, ceilZ - halfZ - 0.02)
								end
								if (candZ - halfZ) >= (floorZ + 1.88) then
									local cornersOk = true
									for _, dzCorner in ipairs({ halfZ, -halfZ }) do
										local minCornerD = (dzCorner > 0) and 0.03 or 0.06
										for _, sgn in ipairs({ 1.0, -1.0 }) do
											local hc = {}
											local okC, nC = pcall(Physics.RayWorldIntersection,
												{ x = midX, y = midY, z = candZ + dzCorner },
												{ x = gx * sgn * (halfW + 0.18), y = gy * sgn * (halfW + 0.18), z = 0 },
												1, flags, skipId, nil, hc)
											if not (okC and type(nC) == "number" and nC > 0 and hc[1] ~= nil
												and (hc[1].dist or 0) >= minCornerD and (hc[1].dist or 0) <= (halfW + 0.18)) then
												cornersOk = false
												break
											end
										end
										if not cornersOk then break end
									end
									if cornersOk then
										webPos.x = midX
										webPos.y = midY
										webPos.z = candZ
										webSpan = newSpan
										spot.x = midX
										spot.y = midY
										spot.z = candZ
										spot.span = newSpan
										spot.hubApprox = { x = midX, y = midY, z = candZ + (0.50 - ((webVar and webVar.hubV) or 0.46)) * newSpan }
										spot._elevatedGap = true
										placed = true
										break
									end
								end
							end
						end
					end
				end
				if not placed then
					spot._invalidGap = true
					return nil
				end
			end
		end
		if spec.kind == "orb" then
			local hu = (webVar and webVar.hubU) or 0.50
			local hv = (webVar and webVar.hubV) or 0.46
			local lat = (hu - 0.50) * webSpan
			sp = {
				x = webPos.x + nrm.y * lat,
				y = webPos.y - nrm.x * lat,
				z = webPos.z + (0.50 - hv) * webSpan,
			}
			local retSign = (hu >= 0.50) and 1.0 or -1.0
			retreatPos = {
				x = webPos.x + nrm.y * (retSign * webSpan * 0.46),
				y = webPos.y - nrm.x * (retSign * webSpan * 0.46),
				z = webPos.z + webSpan * 0.44,
			}
			fwd = { x = 0, y = 0, z = -1 }
		else
			sp = { x = webPos.x, y = webPos.y, z = webPos.z }
			fwd = wlifeNorm3({ x = -nrm.y, y = nrm.x, z = 0.25 })
		end
	end

	local ent, nm = spawnWildlifeEntity("spi", spec.cdf, sp, fwd, scale)
	if ent == nil then return nil end
	local ang = M.WlifeAnglesFromBasis(fwd, nrm)
	if ent.SetAngles ~= nil then pcall(function() ent:SetAngles(ang) end) end

	local webEnt, webNm = nil, nil
	local chosenMtl = (webVar and webVar.mtl) or (isCorner and (spec.cornerWebMtl or spec.webMtl) or spec.webMtl)
	if spec.kind == "orb" then
		local cgf = isCorner and (spec.cornerWebCgf or spec.webCgf) or spec.webCgf
		if cgf ~= nil then
			webEnt, webNm = spawnWildlifeEntity("web", cgf, webPos, nrm, webSpan, chosenMtl)
			if webEnt ~= nil and webEnt.SetAngles ~= nil then
				if isCorner then
					-- `WlifeAnglesFromBasis(yAxis = e1 x e2, zAxis = -e2)` maps local +X -> `e1` and local -Z -> `e2`!
					local webAng = M.WlifeAnglesFromBasis(nrm, { x = -e2.x, y = -e2.y, z = -e2.z })
					pcall(function() webEnt:SetAngles(webAng) end)
				else
					local webYaw = math.atan2(-nrm.x, nrm.y)
					pcall(function() webEnt:SetAngles({ x = 0, y = 0, z = webYaw }) end)
				end
			end
		end
	end

	local w = {
		id = M.wlifeSeq,
		name = nm,
		ent = ent,
		webEnt = webEnt,
		webName = webNm,
		webMtl = chosenMtl,
		webVariant = webVar,
		webVariantIdx = webVarIdx,
		webKind = spot.webKind or "gap",
		webSpan = webSpan,
		isIndoorWeb = (spot.isIndoorWeb == true),
		isBfly = false,
		isWildlife = true,
		taxon = "spider",
		species = speciesSlug,
		spec = spec,
		scale = scale,
		pos = sp,
		hubPos = { x = sp.x, y = sp.y, z = sp.z },
		hubFwd = fwd,
		retreatPos = retreatPos,
		dir = fwd,
		wallNormal = nrm,
		state = (spec.kind == "orb") and "orb_hub" or "wall_pause",
		stateUntil = now + wlifeRand(4.0, 9.0),
		clip = "",
		clipSpeed = 1.0,
		onFadeDone = wlifeRemoveAuxiliary,
	}
	if w.isIndoorWeb then
		-- Protect indoor cobwebs in Henry's current shed/barn/cellar (`<= 12 m`, `<= 5.2 m` height) from being
		-- evicted by outdoor moths, butterflies, or mammals while `openAir == true`!
		w.isProtected = function(rec)
			if not M.wlifePlayerInShelter or rec == nil or rec.pos == nil then return false end
			local meP = M.Player ~= nil and M.Player() or nil
			local curP = meP and meP.GetWorldPos and meP:GetWorldPos() or nil
			if curP == nil then return false end
			local dx, dy = rec.pos.x - curP.x, rec.pos.y - curP.y
			return (dx * dx + dy * dy) <= 144.0 and math.abs(rec.pos.z - curP.z) <= 5.2
		end
	end

	M.WlifePlayClip(w, spec.idleClip, 1.0, 0.14, true)
	M.wlifeActive[#M.wlifeActive + 1] = w
	if M.RegisterAmbientEntity ~= nil then M.RegisterAmbientEntity(w, pp, now) end
	M.WlifeEnsureFastTick()
	return w
end

-- =============================================================================
-- PHASE 4: MAMMALS (Hedgehog, Eurasian Red Squirrel) & MIDSUMMER GLOW-WORMS
-- =============================================================================

function M.WlifeSpawnHedgehog(pos, dirIn, pp, now)
	local spec = M.wlifeMammalSpecies.hedgehog
	if spec == nil or pos == nil then return nil end

	local dir = dirIn
	if dir == nil then
		local yaw = (((M.wlifeSeq or 0) * 71.0) % 360.0) * math.pi / 180.0
		dir = { x = math.cos(yaw), y = math.sin(yaw), z = 0 }
	end
	local gz, ang = M.WlifeGroundPose(pos.x, pos.y, pos.z, dir, spec.halfSpan)
	local sp = { x = pos.x, y = pos.y, z = gz }
	local ent, nm = spawnWildlifeEntity("mam", spec.cdf, sp, dir, spec.scale or 1.0)
	if ent == nil then return nil end
	if ent.SetAngles ~= nil then pcall(function() ent:SetAngles(ang) end) end

	local w = {
		id = M.wlifeSeq,
		name = nm,
		ent = ent,
		isBfly = false,
		isWildlife = true,
		taxon = "mammal",
		species = "hedgehog",
		spec = spec,
		scale = spec.scale or 1.0,
		pos = sp,
		dir = dir,
		state = "hog_walk",
		stateUntil = now + wlifeRand(6.0, 14.0),
		clip = "",
		clipSpeed = 1.0,
	}

	M.WlifePlayClip(w, spec.walkClip, 1.0, 0.16, true)
	M.wlifeActive[#M.wlifeActive + 1] = w
	if M.RegisterAmbientEntity ~= nil then M.RegisterAmbientEntity(w, pp, now) end
	M.WlifeEnsureFastTick()
	return w
end

function M.WlifeSpawnSquirrel(speciesSlug, trunk, pp, now)
	local slug = (speciesSlug == "dark_squirrel") and "dark_squirrel" or "red_squirrel"
	local spec = M.wlifeMammalSpecies[slug]
	if spec == nil or trunk == nil then return nil end

	local nrm = wlifeNorm3(trunk.normal or { x = 0, y = -1, z = 0 })
	local fx, fy = nrm.x * 1.65 - nrm.y * 0.45, nrm.y * 1.65 + nrm.x * 0.45
	local sx, sy = trunk.x + fx, trunk.y + fy
	local dir = wlifeNorm3({ x = -nrm.y, y = nrm.x, z = 0 })
	local gz, ang = M.WlifeGroundPose(sx, sy, trunk.z, dir, spec.halfSpan)
	local sp = { x = sx, y = sy, z = gz }
	local ent, nm = spawnWildlifeEntity("mam", spec.cdf, sp, dir, spec.scale or 1.0)
	if ent == nil then return nil end
	if ent.SetAngles ~= nil then pcall(function() ent:SetAngles(ang) end) end

	local w = {
		id = M.wlifeSeq,
		name = nm,
		ent = ent,
		isBfly = false,
		isWildlife = true,
		taxon = "mammal",
		species = slug,
		spec = spec,
		scale = spec.scale or 1.0,
		pos = sp,
		dir = dir,
		trunk = { x = trunk.x, y = trunk.y, z = trunk.z, normal = nrm },
		state = "sq_forage",
		peekDone = false,
		stateUntil = now + wlifeRand(3.2, 6.8),
		clip = "",
		clipSpeed = 1.0,
	}

	M.WlifePlayClip(w, spec.eatClip, 1.0, 0.16, true)
	M.wlifeActive[#M.wlifeActive + 1] = w
	if M.RegisterAmbientEntity ~= nil then M.RegisterAmbientEntity(w, pp, now) end
	M.WlifeEnsureFastTick()
	return w
end

function M.WlifeSpawnGlowworm(pos, pp, now)
	local spec = M.wlifeMammalSpecies.glowworm
	if spec == nil or pos == nil then return nil end

	local yaw = (((M.wlifeSeq or 0) * 149.0) % 360.0) * math.pi / 180.0
	local dir = { x = math.cos(yaw), y = math.sin(yaw), z = 0 }
	local gz, ang = M.WlifeGroundPose(pos.x, pos.y, pos.z, dir, 0.04)
	local sp = { x = pos.x, y = pos.y, z = gz + 0.015 }
	local ent, nm = spawnWildlifeEntity("glw", spec.cgf, sp, dir, spec.scale or 1.0, spec.mtl)
	if ent == nil then return nil end
	if ent.SetAngles ~= nil then pcall(function() ent:SetAngles(ang) end) end

	-- Subtle local chartreuse bioluminescent point light (nCastShadows = 0, radius 0.35 m)
	local glEnt, glNm = nil, nil
	if System ~= nil and System.SpawnEntity ~= nil then
		M.wlifeSeq = (M.wlifeSeq or 0) + 1
		glNm = "mn_wlife_gll_" .. tostring(M.wlifeSeq)
		local okL, lt = pcall(System.SpawnEntity, {
			class = "Light",
			name = glNm,
			position = { x = sp.x, y = sp.y, z = sp.z + 0.05 },
			properties = {
				bActive = true,
				Radius = 0.16,
				fAttenuationBulbSize = 0.025,
				Color = { clrDiffuse = { x = 0.48, y = 1.0, z = 0.16 }, fDiffuseMultiplier = 0.018, fSpecularMultiplier = 0.0 },
				Options = { bAmbient = false, bFakeLight = false },
				Shadows = { nCastShadows = 0 },
			},
		})
		if okL and lt ~= nil then
			glEnt = lt
			M.wlifeEntities[glNm] = true
			pcall(function() if lt.OnPropertyChange ~= nil then lt:OnPropertyChange() end end)
		end
	end

	local w = {
		id = M.wlifeSeq,
		name = nm,
		ent = ent,
		glowLight = glEnt,
		glowLightName = glNm,
		isBfly = false,
		isWildlife = true,
		taxon = "mammal",
		species = "glowworm",
		spec = spec,
		scale = spec.scale or 1.0,
		pos = sp,
		dir = dir,
		phase = (M.wlifeSeq * 2.13) % 6.28318,
		state = "glow_rest",
		onFadeDone = wlifeRemoveAuxiliary,
	}

	M.wlifeActive[#M.wlifeActive + 1] = w
	if M.RegisterAmbientEntity ~= nil then M.RegisterAmbientEntity(w, pp, now) end
	M.WlifeEnsureFastTick()
	return w
end

-- =============================================================================
-- PER-TICK STATE MACHINES (20 ms)
-- =============================================================================

local function stepAmphibian(w, me, pp, now, stepDt)
	local dPlayer = math.sqrt((w.pos.x - pp.x) ^ 2 + (w.pos.y - pp.y) ^ 2)
	if w.spec.kind == "frog" then
		if w.state == "frog_sit" then
			local wep = false
			pcall(function() if me.human and me.human.IsWeaponDrawn and me.human:IsWeaponDrawn() then wep = true end end)
			local startleDist = ((M.bflyPlayerSpeed or 0) > 2.4 or wep) and 5.2 or 3.6
			if dPlayer < startleDist then
				M.WlifeFrogStartLeap(w, now)
				return true
			end
			if dPlayer <= 10.5 and now >= (w.nextCroakAt or 0) then
				w.nextCroakAt = now + wlifeRand(6.5, 14.0)
				local trig = "a_l_frogs0" .. tostring((w.id % 4) + 1)
				M.WlifePlayWorldSound(w.pos.x, w.pos.y, w.pos.z + 0.08, trig)
			end
			return true

		elseif w.state == "frog_leap" and w.jumpFrom ~= nil and w.jumpTo ~= nil then
			local t = math.min(1.0, math.max(0.0, (now - w.jumpT0) / math.max(0.15, w.jumpDur)))
			local x = w.jumpFrom.x + (w.jumpTo.x - w.jumpFrom.x) * t
			local y = w.jumpFrom.y + (w.jumpTo.y - w.jumpFrom.y) * t
			local z = w.jumpFrom.z + (w.jumpTo.z - w.jumpFrom.z) * t + (w.jumpApex or 0.40) * 4.0 * t * (1.0 - t)
			w.pos = { x = x, y = y, z = z }
			local pitch = (1.0 - 2.0 * t) * 0.65
			local yaw = math.atan2(-w.dir.x, w.dir.y)
			pcall(function()
				w.ent:SetWorldPos(w.pos)
				if w.ent.SetAngles ~= nil then w.ent:SetAngles({ x = pitch, y = 0, z = yaw }) end
			end)
			if t >= 1.0 then
				M.WlifePlayWorldSound(w.jumpTo.x, w.jumpTo.y, w.jumpTo.waterZ or w.jumpTo.z, "f_n_water_ground_splash")
				w.state = "frog_dive"
				if M.StartAmbientFadeOut ~= nil then
					M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec)
				end
			end
			return true
		end
		return true
	end

	-- Rainy-weather Fire Salamander slow two-point terrain crawl
	if w.state == "sal_walk" then
		local spd = w.spec.walkSpeed or 0.038
		local nx = w.pos.x + w.dir.x * spd * stepDt
		local ny = w.pos.y + w.dir.y * spd * stepDt
		local gz, ang = M.WlifeGroundPose(nx, ny, w.pos.z, w.dir, w.spec.halfSpan or 0.09)
		w.pos = { x = nx, y = ny, z = gz }
		pcall(function()
			w.ent:SetWorldPos(w.pos)
			if w.ent.SetAngles ~= nil then w.ent:SetAngles(ang) end
		end)
		if now >= (w.stateUntil or 0) then
			w.state = "sal_idle"
			w.stateUntil = now + wlifeRand(2.5, 6.0)
			M.WlifePlayClip(w, w.spec.idleClip, 0.95, 0.22, true)
		end
	else
		if now >= (w.stateUntil or 0) then
			local curYaw = math.atan2(w.dir.y, w.dir.x) + wlifeRand(-0.7, 0.7)
			w.dir = { x = math.cos(curYaw), y = math.sin(curYaw), z = 0 }
			w.state = "sal_walk"
			w.stateUntil = now + wlifeRand(4.0, 8.5)
			M.WlifePlayClip(w, w.spec.walkClip, 0.95, 0.22, true)
		end
	end
	return true
end

local function stepReptile(w, me, pp, now, stepDt)
	local dPlayer = math.sqrt((w.pos.x - pp.x) ^ 2 + (w.pos.y - pp.y) ^ 2)
	local isSnake = (w.spec.kind == "snake")
	local startleR = isSnake and 3.2 or 2.8

	if w.state == "rep_bask" then
		if dPlayer < startleR then
			local ax, ay = w.pos.x - pp.x, w.pos.y - pp.y
			local al = math.sqrt(ax * ax + ay * ay)
			if al > 1e-3 then w.dir = { x = ax / al, y = ay / al, z = 0 } end
			w.state = "rep_flee"
			w.stateUntil = now + (isSnake and 4.8 or 2.1)
			M.WlifePlayClip(w, w.spec.moveClip, isSnake and 1.15 or 1.45, 0.14, true)
			return true
		end
		if not isSnake and now >= (w.stateUntil or 0) then
			local curYaw = math.atan2(w.dir.y, w.dir.x) + wlifeRand(-1.1, 1.1)
			w.dir = { x = math.cos(curYaw), y = math.sin(curYaw), z = 0 }
			w.state = "rep_reposition"
			w.stateUntil = now + wlifeRand(0.8, 1.6)
			M.WlifePlayClip(w, w.spec.moveClip, 1.0, 0.14, true)
		end
		return true

	elseif w.state == "rep_flee" or w.state == "rep_reposition" or w.state == "rep_swim" then
		local spd = isSnake and (w.spec.moveSpeed or 0.38)
			or ((w.state == "rep_flee") and (w.spec.dartSpeed or 1.75) or (w.spec.walkSpeed or 0.28))
		local nx = w.pos.x + w.dir.x * spd * stepDt
		local ny = w.pos.y + w.dir.y * spd * stepDt

		-- Grass snake transitions smoothly into surface swimming when entering water!
		if w.spec.canSwim and M.StickWaterDepth ~= nil then
			local gzCheck = M.Ground(nx, ny, w.pos.z + 1.0) or w.pos.z
			local wd = M.StickWaterDepth({ x = nx, y = ny, z = gzCheck })
			if type(wd) == "number" and wd > 0.08 then
				w.state = "rep_swim"
				local waterZ = gzCheck + wd
				w.pos = { x = nx, y = ny, z = waterZ - 0.006 }
				local yaw = math.atan2(-w.dir.x, w.dir.y)
				pcall(function()
					w.ent:SetWorldPos(w.pos)
					if w.ent.SetAngles ~= nil then w.ent:SetAngles({ x = 0.07, y = 0, z = yaw }) end
				end)
				if now >= (w.stateUntil or 0) and M.StartAmbientFadeOut ~= nil then
					M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec)
				end
				return true
			end
		end

		local gz, ang = M.WlifeGroundPose(nx, ny, w.pos.z, w.dir, w.spec.halfSpan or 0.16)
		w.pos = { x = nx, y = ny, z = gz }
		pcall(function()
			w.ent:SetWorldPos(w.pos)
			if w.ent.SetAngles ~= nil then w.ent:SetAngles(ang) end
		end)

		if now >= (w.stateUntil or 0) then
			if w.state == "rep_flee" then
				if M.StartAmbientFadeOut ~= nil then M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec) end
			else
				w.state = "rep_bask"
				w.stateUntil = now + wlifeRand(4.0, 9.0)
				M.WlifePlayClip(w, w.spec.idleClip, 1.0, 0.16, true)
			end
		end
	end
	return true
end

local function stepSpider(w, me, pp, now, stepDt)
	local nearZ = math.max(pp.z, math.min(pp.z + 1.85, w.pos.z))
	local dPlayer = math.sqrt((w.pos.x - pp.x) ^ 2 + (w.pos.y - pp.y) ^ 2 + (w.pos.z - nearZ) ^ 2)
	if w.spec.kind == "orb" then
		if w.state == "orb_hub" then
			local wep = false
			pcall(function() if me.human and me.human.IsWeaponDrawn and me.human:IsWeaponDrawn() then wep = true end end)
			if dPlayer < (wep and 1.85 or 1.05) then
				w.state = "orb_retreat"
				w.dir = { x = 0, y = 0, z = 1 }
				M.WlifePlayClip(w, w.spec.walkClip, 1.65, 0.10, true)
			end
		elseif w.state == "orb_retreat" then
			local rt = w.retreatPos or { x = w.pos.x, y = w.pos.y, z = (w.hubPos and w.hubPos.z or w.pos.z) + 0.18 }
			local dx, dy, dz = rt.x - w.pos.x, rt.y - w.pos.y, rt.z - w.pos.z
			local dist = math.sqrt(dx * dx + dy * dy + dz * dz)
			local step = 0.28 * stepDt
			if dist <= step + 0.004 then
				w.pos = { x = rt.x, y = rt.y, z = rt.z }
				w.state = "orb_eave_hide"
				M.WlifePlayClip(w, w.spec.idleClip, 1.0, 0.14, true)
			else
				local fdir = { x = dx / dist, y = dy / dist, z = dz / dist }
				w.pos = { x = w.pos.x + fdir.x * step, y = w.pos.y + fdir.y * step, z = w.pos.z + fdir.z * step }
				local ang = M.WlifeAnglesFromBasis(fdir, w.wallNormal)
				pcall(function()
					w.ent:SetWorldPos(w.pos)
					if w.ent.SetAngles ~= nil then w.ent:SetAngles(ang) end
				end)
			end
		elseif w.state == "orb_eave_hide" and dPlayer > 3.2 then
			w.state = "orb_return"
			M.WlifePlayClip(w, w.spec.walkClip, 0.90, 0.12, true)
		elseif w.state == "orb_return" then
			local hub = w.hubPos or w.pos
			local dx, dy, dz = hub.x - w.pos.x, hub.y - w.pos.y, hub.z - w.pos.z
			local dist = math.sqrt(dx * dx + dy * dy + dz * dz)
			local step = 0.12 * stepDt
			if dist <= step + 0.004 then
				w.pos = { x = hub.x, y = hub.y, z = hub.z }
				w.state = "orb_hub"
				local ang = M.WlifeAnglesFromBasis(w.hubFwd or { x = 0, y = 0, z = -1 }, w.wallNormal)
				pcall(function()
					w.ent:SetWorldPos(w.pos)
					if w.ent.SetAngles ~= nil then w.ent:SetAngles(ang) end
				end)
				M.WlifePlayClip(w, w.spec.idleClip, 1.0, 0.14, true)
			else
				local fdir = { x = dx / dist, y = dy / dist, z = dz / dist }
				w.pos = { x = w.pos.x + fdir.x * step, y = w.pos.y + fdir.y * step, z = w.pos.z + fdir.z * step }
				local ang = M.WlifeAnglesFromBasis(fdir, w.wallNormal)
				pcall(function()
					w.ent:SetWorldPos(w.pos)
					if w.ent.SetAngles ~= nil then w.ent:SetAngles(ang) end
				end)
			end
		end
		return true
	end

	-- Barn / cellar funnel-weaver scurrying along wall plane
	if w.state == "wall_pause" then
		if dPlayer < 1.85 then
			w.state = "wall_scurry"
			w.stateUntil = now + 2.2
			M.WlifePlayClip(w, w.spec.walkClip, 1.55, 0.10, true)
		end
	elseif w.state == "wall_scurry" then
		local spd = w.spec.scurrySpeed or 0.55
		w.pos = {
			x = w.pos.x + w.dir.x * spd * stepDt,
			y = w.pos.y + w.dir.y * spd * stepDt,
			z = w.pos.z + w.dir.z * spd * stepDt,
		}
		local ang = M.WlifeAnglesFromBasis(w.dir, w.wallNormal)
		pcall(function()
			w.ent:SetWorldPos(w.pos)
			if w.ent.SetAngles ~= nil then w.ent:SetAngles(ang) end
		end)
		if now >= (w.stateUntil or 0) and M.StartAmbientFadeOut ~= nil then
			M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec)
		end
	end
	return true
end

local function stepMammal(w, me, pp, now, stepDt)
	local dPlayer = math.sqrt((w.pos.x - pp.x) ^ 2 + (w.pos.y - pp.y) ^ 2)

	if w.spec.kind == "hedgehog" then
		local threatD = dPlayer
		local dp = M.WlifeFindDogPos(pp)
		if dp ~= nil then
			local dd = math.sqrt((w.pos.x - dp.x) ^ 2 + (w.pos.y - dp.y) ^ 2)
			if dd < threatD then threatD = dd end
		end

		if w.state == "hog_walk" then
			if threatD < 2.8 then
				w.state = "hog_curling"
				w.curlUntil = now + 3.0
				M.WlifePlayClip(w, w.spec.curlClip, 1.0, 0.14, false)
				return true
			end
			local spd = w.spec.walkSpeed or 0.18
			local nx = w.pos.x + w.dir.x * spd * stepDt
			local ny = w.pos.y + w.dir.y * spd * stepDt
			local gz, ang = M.WlifeGroundPose(nx, ny, w.pos.z, w.dir, w.spec.halfSpan or 0.11)
			w.pos = { x = nx, y = ny, z = gz }
			pcall(function()
				w.ent:SetWorldPos(w.pos)
				if w.ent.SetAngles ~= nil then w.ent:SetAngles(ang) end
			end)
			if now >= (w.stateUntil or 0) then
				local curYaw = math.atan2(w.dir.y, w.dir.x) + wlifeRand(-0.9, 0.9)
				w.dir = { x = math.cos(curYaw), y = math.sin(curYaw), z = 0 }
				w.stateUntil = now + wlifeRand(5.0, 11.0)
			end
		elseif w.state == "hog_curling" then
			if now >= (w.curlUntil or 0) then
				w.state = "hog_ball"
				M.WlifePlayClip(w, w.spec.ballClip, 1.0, 0.10, true)
			end
		elseif w.state == "hog_ball" then
			if threatD > 4.8 then
				w.state = "hog_walk"
				w.stateUntil = now + wlifeRand(5.0, 10.0)
				M.WlifePlayClip(w, w.spec.walkClip, 1.0, 0.25, true)
			end
		end
		return true

	elseif w.spec.kind == "squirrel" then
		local tr = w.trunk
		if w.state == "sq_forage" then
			if dPlayer < 6.5 and tr ~= nil then
				w.state = "sq_bound"
				M.WlifePlayClip(w, w.spec.runClip, 1.15, 0.12, true)
				return true
			end
			if now >= (w.stateUntil or 0) then
				local nextClip = (w.clip == w.spec.eatClip) and w.spec.idleClip or w.spec.eatClip
				w.stateUntil = now + wlifeRand(3.0, 6.5)
				M.WlifePlayClip(w, nextClip, 1.0, 0.18, true)
			end
		elseif w.state == "sq_bound" and tr ~= nil then
			local bx = tr.x + tr.normal.x * 0.06
			local by = tr.y + tr.normal.y * 0.06
			local dx, dy = bx - w.pos.x, by - w.pos.y
			local dist = math.sqrt(dx * dx + dy * dy)
			local step = (w.spec.boundSpeed or 2.60) * stepDt
			if dist <= step + 0.12 then
				w.pos = { x = bx, y = by, z = tr.z + 0.22 }
				w.state = "sq_climb"
				local ang = M.WlifeAnglesFromBasis({ x = 0, y = 0, z = 1 }, tr.normal)
				pcall(function()
					w.ent:SetWorldPos(w.pos)
					if w.ent.SetAngles ~= nil then w.ent:SetAngles(ang) end
				end)
				M.WlifePlayClip(w, w.spec.runClip, 1.25, 0.10, true)
			else
				w.dir = { x = dx / dist, y = dy / dist, z = 0 }
				local nx, ny = w.pos.x + w.dir.x * step, w.pos.y + w.dir.y * step
				local gz, ang = M.WlifeGroundPose(nx, ny, w.pos.z, w.dir, w.spec.halfSpan or 0.13)
				w.pos = { x = nx, y = ny, z = gz }
				pcall(function()
					w.ent:SetWorldPos(w.pos)
					if w.ent.SetAngles ~= nil then w.ent:SetAngles(ang) end
				end)
			end
		elseif w.state == "sq_climb" and tr ~= nil then
			local peekZ = tr.z + 2.60
			local canopyZ = tr.z + 4.30
			if not w.peekDone and w.pos.z >= peekZ then
				w.peekDone = true
				w.state = "sq_peek"
				w.stateUntil = now + 0.85
				M.WlifePlayClip(w, w.spec.idleClip, 1.0, 0.14, true)
				return true
			end
			w.pos.z = w.pos.z + (w.spec.climbSpeed or 2.15) * stepDt
			local ang = M.WlifeAnglesFromBasis({ x = 0, y = 0, z = 1 }, tr.normal)
			pcall(function()
				w.ent:SetWorldPos(w.pos)
				if w.ent.SetAngles ~= nil then w.ent:SetAngles(ang) end
			end)
			if w.pos.z >= canopyZ and M.StartAmbientFadeOut ~= nil then
				M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec)
			end
		elseif w.state == "sq_peek" then
			if now >= (w.stateUntil or 0) then
				w.state = "sq_climb"
				M.WlifePlayClip(w, w.spec.runClip, 1.25, 0.10, true)
			end
		end
		return true

	elseif w.spec.kind == "glowworm" then
		-- Gentle organic bioluminescence breathing (`560 nm` chartreuse)
		return true
	end
	return true
end

function M.WlifeStepOne(w, me, pp, now)
	if w == nil or w.ent == nil then return false end
	if M.AmbientEntityLive ~= nil and not M.AmbientEntityLive(w) then
		wlifeRemoveAuxiliary(w)
		w.ent = nil
		return false
	end

	local stepDt = math.min(0.08, math.max(0.005, now - (w.lastStepAt or (now - M.wlifeTickMs * 0.001))))
	w.lastStepAt = now

	if w.fadingOut then
		if M.StepAmbientFadeOut ~= nil then
			local alive = M.StepAmbientFadeOut(w, now)
			if not alive then wlifeRemoveAuxiliary(w) end
			return alive
		end
		wlifeRemoveAuxiliary(w)
		return false
	end

	w.stepCount = (w.stepCount or 0) + 1
	if (w.shadowAssertTicks or 0) < 8 or (w.stepCount % 25 == 0) then
		w.shadowAssertTicks = (w.shadowAssertTicks or 0) + 1
		if M.BflyDisableWorldShadows ~= nil then
			M.BflyDisableWorldShadows(w.ent)
			if w.webEnt ~= nil then M.BflyDisableWorldShadows(w.webEnt) end
		end
	end
	if w.scale ~= nil and math.abs(w.scale - 1.0) > 0.03 and w.ent.SetScale ~= nil then
		pcall(function()
			if w.ent.GetScale == nil or math.abs((tonumber(w.ent:GetScale()) or 1.0) - w.scale) > 0.02 then
				w.ent:SetScale(w.scale)
			end
		end)
	end

	local d2 = (w.pos.x - pp.x) ^ 2 + (w.pos.y - pp.y) ^ 2
	local wrongFloor = (w.taxon == "spider" and w.isIndoor and (w.pos.z < pp.z + 0.15 or w.pos.z > pp.z + 3.60))
	if d2 > M.wlifeDespawnM * M.wlifeDespawnM or wrongFloor then
		if M.StartAmbientFadeOut ~= nil then
			M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec)
			return M.StepAmbientFadeOut(w, now)
		end
		wlifeRemoveAuxiliary(w)
		return false
	end

	if w.taxon == "amphibian" then
		return stepAmphibian(w, me, pp, now, stepDt)
	elseif w.taxon == "reptile" then
		return stepReptile(w, me, pp, now, stepDt)
	elseif w.taxon == "spider" then
		return stepSpider(w, me, pp, now, stepDt)
	elseif w.taxon == "mammal" then
		return stepMammal(w, me, pp, now, stepDt)
	end

	-- Phase 1A: Odonata
	local info = M.wlifeWaterCache

	if w.state == "perch_bank" then
		local dPlayer = math.sqrt(d2)
		local wep = false
		pcall(function() if me.human and me.human.IsWeaponDrawn and me.human:IsWeaponDrawn() then wep = true end end)
		if dPlayer < 2.05 and ((M.bflyPlayerSpeed or 0) > 1.7 or dPlayer < 1.15 or wep) then
			local esc = info and pickWaterSkimTarget(info, pp, w.pos, w.id + math.floor(now * 10)) or nil
			if esc ~= nil then
				M.WlifeStartSkimDart(w, esc, now, true)
				return true
			end
		end

		if w.perchAnchor ~= nil then
			local sx, sy, sz = 0.0, 0.0, 0.0
			if M.BflyStepBloomSway ~= nil then
				sx, sy, sz = M.BflyStepBloomSway(w, w.perchAnchor, now, stepDt)
			end
			w.pos = { x = w.perchAnchor.x + sx, y = w.perchAnchor.y + sy, z = w.perchAnchor.z + sz }
			M.WlifePlayClip(w, w.spec.perchClip, 0.90 + (w.id % 4) * 0.06, 0.22)
			pcall(function()
				w.ent:SetWorldPos(w.pos)
				if w.ent.SetAngles ~= nil then
					local yaw = math.atan2(-w.dir.x, w.dir.y)
					local stemH = math.max(0.24, tonumber(w.perchAnchor.lift) or 0.40)
					local pitch = -0.06 - math.max(-0.20, math.min(0.20, ((sx * w.dir.x + sy * w.dir.y) / stemH) * 0.55))
					local roll = math.max(-0.20, math.min(0.20, ((sx * w.dir.y - sy * w.dir.x) / stemH) * 0.55))
					w.ent:SetAngles({ x = pitch, y = roll, z = yaw })
				elseif w.ent.SetDirectionVector ~= nil then
					w.ent:SetDirectionVector(w.dir)
				end
			end)
		end

		if now >= (w.stateUntil or 0) then
			M.WlifeChooseNextAction(w, info, pp, now)
		end
		return true

	elseif w.state == "hover_guard" then
		local org = w.hoverOrigin or w.pos
		local isDem = (w.spec.suborder == "zygoptera")
		local bobAmp = isDem and 0.036 or 0.010
		local swayAmp = isDem and 0.030 or 0.008
		local nx = org.x + math.sin(now * 3.8 + w.phase) * swayAmp
		local ny = org.y + math.cos(now * 3.1 + w.phase * 1.3) * swayAmp
		local nz = org.z + math.sin(now * (isDem and 4.4 or 7.2) + w.phase) * bobAmp

		if not isDem and now >= (w.nextYawSnapAt or 0) then
			w.nextYawSnapAt = now + wlifeRand(0.75, 1.65)
			local curYaw = math.atan2(w.dir.y, w.dir.x)
			local turn = ((math.random(0, 1) == 0) and 1.0 or -1.0) * wlifeRand(0.55, 1.55)
			w.dir = { x = math.cos(curYaw + turn), y = math.sin(curYaw + turn), z = 0 }
		end

		w.pos = { x = nx, y = ny, z = nz }
		M.WlifePlayClip(w, w.spec.hoverClip or "odonata_hover", isDem and 0.88 or 1.20, 0.14)
		pcall(function()
			w.ent:SetWorldPos(w.pos)
			if w.ent.SetDirectionVector ~= nil then w.ent:SetDirectionVector(w.dir) end
		end)

		if now >= (w.stateUntil or 0) then
			M.WlifeChooseNextAction(w, info, pp, now)
		end
		return true

	elseif (w.state == "skim_dart" or w.state == "approach_perch") and w.dartFrom ~= nil and w.dartTo ~= nil then
		local dest = w.dartTo
		if w.state == "approach_perch" and w.perchAnchor ~= nil and M.BflyStepBloomSway ~= nil then
			local lsx, lsy, lsz = M.BflyStepBloomSway(w, w.perchAnchor, now, stepDt)
			dest = { x = w.perchAnchor.x + lsx, y = w.perchAnchor.y + lsy, z = w.perchAnchor.z + lsz, waterZ = w.dartTo.waterZ }
		end

		local t = math.min(1.0, math.max(0.0, (now - w.dartT0) / math.max(0.15, w.dartDur)))
		local u = t * t * (3.0 - 2.0 * t)
		local env = math.sin(t * math.pi)
		local dx, dy = dest.x - w.dartFrom.x, dest.y - w.dartFrom.y
		local hl = math.sqrt(dx * dx + dy * dy)
		local px, py = 0.0, 0.0
		if hl > 1e-3 then px, py = -dy / hl, dx / hl end

		local isDem = (w.spec.suborder == "zygoptera")
		local flutterZ = isDem and (math.sin(now * 7.2 + w.phase) * 0.032 * env) or 0.0
		local targetPos = {
			x = w.dartFrom.x + dx * u + px * (w.dartSide or 0) * env,
			y = w.dartFrom.y + dy * u + py * (w.dartSide or 0) * env,
			z = w.dartFrom.z + (dest.z - w.dartFrom.z) * u + (w.dartArcZ or 0.06) * env + flutterZ,
		}
		if dest.waterZ ~= nil and w.state ~= "approach_perch" then
			targetPos.z = math.max(dest.waterZ + 0.18, targetPos.z)
		end

		if t >= 1.0 then
			w.pos = { x = dest.x, y = dest.y, z = dest.z }
			pcall(function()
				w.ent:SetWorldPos(w.pos)
				if w.ent.SetDirectionVector ~= nil then w.ent:SetDirectionVector(w.dir) end
			end)
			if w.state == "approach_perch" and w.perchAnchor ~= nil then
				w.state = "perch_bank"
				w.stateUntil = now + wlifeRand(4.5, 10.2)
				M.WlifePlayClip(w, w.spec.perchClip, wlifeRand(0.88, 1.10), 0.18)
			else
				M.WlifeStartHoverGuard(w, now)
			end
			return true
		end

		local blocked = false
		if w.state == "approach_perch" and t >= 0.82 then
			local mdx, mdy = targetPos.x - w.pos.x, targetPos.y - w.pos.y
			local mdl = math.sqrt(mdx * mdx + mdy * mdy)
			if mdl > 1e-4 then w.dir = { x = mdx / mdl, y = mdy / mdl, z = 0 } end
			w.pos = targetPos
			pcall(function()
				w.ent:SetWorldPos(w.pos)
				if w.ent.SetDirectionVector ~= nil then w.ent:SetDirectionVector(w.dir) end
			end)
		elseif M.BflySafeStepMove ~= nil then
			blocked = M.BflySafeStepMove(w, targetPos)
		else
			local mdx, mdy = targetPos.x - w.pos.x, targetPos.y - w.pos.y
			local mdl = math.sqrt(mdx * mdx + mdy * mdy)
			if mdl > 1e-4 then w.dir = { x = mdx / mdl, y = mdy / mdl, z = 0 } end
			w.pos = targetPos
			pcall(function()
				w.ent:SetWorldPos(w.pos)
				if w.ent.SetDirectionVector ~= nil then w.ent:SetDirectionVector(w.dir) end
			end)
		end

		if blocked then
			M.WlifeStartHoverGuard(w, now)
		end
		return true
	end

	return true
end

-- =============================================================================
-- CLEANUP & MAIN SCHEDULER LOOP
-- =============================================================================

function M.CleanupAllWildlife(why)
	if type(M.ambientPool) == "table" then
		local keptPool = {}
		for _, r in ipairs(M.ambientPool) do
			if r.isWildlife then
				wlifeRemoveAuxiliary(r)
				if M.BflyRemoveEntity ~= nil then
					M.BflyRemoveEntity(r.ent)
					if r.name ~= nil then M.BflyRemoveEntity(r.name) end
				end
			elseif M.AmbientEntityLive == nil or M.AmbientEntityLive(r) then
				keptPool[#keptPool + 1] = r
			end
		end
		M.ambientPool = keptPool
	end
	for i = 1, #(M.wlifeActive or {}) do
		local w = M.wlifeActive[i]
		if w ~= nil then
			wlifeRemoveAuxiliary(w)
			if M.BflyRemoveEntity ~= nil then
				M.BflyRemoveEntity(w.ent)
				if w.name ~= nil then M.BflyRemoveEntity(w.name) end
			end
			w.ent = nil
		end
	end
	M.wlifeActive = {}
	for nm, _ in pairs(M.wlifeEntities or {}) do
		if M.BflyRemoveEntity ~= nil then M.BflyRemoveEntity(nm) end
	end
	M.wlifeEntities = {}
	M.wlifeWaterCache = nil
	M.wlifeWaterScanAt = 0
	M.wlifeWaterOrigin = nil
	M.wlifeIndoorHabCache = nil
	M.wlifeHabGrid = nil
	M.wlifeRoofCache = nil
	M.wlifeProbedRooms = nil
	M.wlifeRoomRetries = nil
	M.wlifeRoomProbePending = false
	M.wlifePlayerInShelter = false
	M.wlifeWebParsed = nil
	M.wlifeSpiderScanAt = 0
	M.wlifeSpiderScanPos = nil
	M.wlifeTrunkScanAt = 0
	M.wlifeTrunkScanPos = nil
	M.wlifeDogEnt = nil
	M.wlifeDogScanAt = 0
	M.wlifeTickRunning = false
	M.wlifeTickGen = (M.wlifeTickGen or 0) + 1
	M.wlifeTickAt = 0

	-- Purge any saved mn_wlife_* BasicEntity placeholders from .whs save files once per session/load
	if not M.wlifeSaveSwept or why == "load" or why == "reset" then
		M.wlifeSaveSwept = true
		pcall(function()
			local me = M.Player()
			if me ~= nil and me.GetWorldPos ~= nil and System ~= nil and System.GetEntitiesInSphere ~= nil then
				local pp = me:GetWorldPos()
				if pp ~= nil then
					local ents = System.GetEntitiesInSphere(pp, 60.0) or {}
					for _, e in ipairs(ents) do
						local nm = tostring(e and e.GetName and e:GetName() or "")
						if string.sub(nm, 1, 9) == "mn_wlife_" and M.BflyRemoveEntity ~= nil then
							M.BflyRemoveEntity(e)
						end
					end
				end
			end
		end)
	end
	local prefixes = { "odo", "amp", "rep", "spi", "web", "mam", "glw", "gll" }
	for _, pfx in ipairs(prefixes) do
		for i = 1, 24 do
			if M.BflyRemoveEntity ~= nil then
				M.BflyRemoveEntity("mn_wlife_" .. pfx .. "_" .. i)
			end
		end
	end
end

function M.WlifeFastTick(gen)
	if gen ~= nil and gen ~= M.wlifeTickGen then return end
	if not M.wlifeEnabled or #M.wlifeActive == 0 then
		M.wlifeTickRunning = false
		return
	end
	local me = M.Player()
	local pp = me and me.GetWorldPos and me:GetWorldPos() or nil
	if me == nil or pp == nil then
		M.CleanupAllWildlife("no_player")
		M.wlifeTickRunning = false
		return
	end

	local cpuT0 = M.CpuClockMs ~= nil and M.CpuClockMs() or nil
	local now = M.Now()
	M.wlifeTickAt = now
	local hour = M.BflyWorldHour ~= nil and M.BflyWorldHour() or 12.0
	local isDark = M.BflyIsDark ~= nil and M.BflyIsDark(hour) or false
	local rain = M.BflyRainIntensity ~= nil and M.BflyRainIntensity() or 0.0
	local indoors = (M.BflyPointIndoors ~= nil and M.BflyPointIndoors(pp) or false) or (M.wlifePlayerInShelter == true)
	local openAir = (M.BflyPlayerNearOpenAir == nil) or M.BflyPlayerNearOpenAir(pp, me)

	local kept = {}
	local anyFastMoving = false
	for i = 1, #M.wlifeActive do
		local w = M.wlifeActive[i]
		if not w.fadingOut and not M.WlifeNicheValid(w.taxon, w.species, hour, isDark, rain, openAir, indoors, w) then
			if M.StartAmbientFadeOut ~= nil then
				M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec)
			end
		end
		if M.WlifeStepOne(w, me, pp, now) then
			kept[#kept + 1] = w
			if w.fadingOut or w.taxon == "odonata"
				or w.state == "frog_leap" or w.state == "sal_walk"
				or w.state == "rep_flee" or w.state == "rep_reposition" or w.state == "rep_swim"
				or w.state == "orb_retreat" or w.state == "orb_return" or w.state == "wall_scurry"
				or w.state == "hog_walk" or w.state == "hog_curling"
				or w.state == "sq_bound" or w.state == "sq_climb" then
				anyFastMoving = true
			end
		end
	end
	M.wlifeActive = kept
	if M.StepAmbientPool ~= nil then
		M.StepAmbientPool(pp, now)
	end

	if #M.wlifeActive > 0 then
		-- Idle stationary spiders/frogs/glowworms tick at 8 Hz (125 ms) instead of 50 Hz (20 ms)!
		local nextMs = anyFastMoving and M.wlifeTickMs or 125
		local myGen = M.wlifeTickGen
		wlifeTimer(nextMs, function() M.WlifeFastTick(myGen) end)
	else
		M.wlifeTickRunning = false
	end
	if cpuT0 ~= nil and M.RecordCpuMs ~= nil then
		M.RecordCpuMs("WlifeFastTick", M.CpuClockMs() - cpuT0)
	end
end

function M.WlifeEnsureFastTick()
	local now = M.Now()
	local lastAt = M.wlifeTickAt or 0
	if M.wlifeTickRunning and now >= lastAt and (now - lastAt) < 0.80 then
		return
	end
	M.wlifeTickGen = (M.wlifeTickGen or 0) + 1
	local myGen = M.wlifeTickGen
	M.wlifeTickRunning = true
	M.wlifeTickAt = now
	wlifeTimer(M.wlifeTickMs, function() M.WlifeFastTick(myGen) end)
end

function M.UpdateWildlife(pp)
	if not M.wlifeEnabled or pp == nil then return end
	if M.bflyHandMode then return end
	local cpuT0 = M.CpuClockMs ~= nil and M.CpuClockMs() or nil
	local function finishCpu()
		if cpuT0 ~= nil and M.RecordCpuMs ~= nil then
			M.RecordCpuMs("UpdateWildlife", M.CpuClockMs() - cpuT0)
		end
	end
	local me = M.Player()
	local lv = M.BflyCurrentLevelName ~= nil and M.BflyCurrentLevelName(pp) or nil
	if me == nil or lv == nil then
		if #M.wlifeActive > 0 then M.CleanupAllWildlife("no_level") end
		finishCpu()
		return
	end

	local now = M.Now()
	local hour = M.BflyWorldHour ~= nil and M.BflyWorldHour() or 12.0
	local isDark = M.BflyIsDark ~= nil and M.BflyIsDark(hour) or false
	local rain = M.BflyRainIntensity ~= nil and M.BflyRainIntensity() or 0.0
	local isRaining = rain > (M.bflyMaxRainIntensity or 0.005)
	local indoors = M.BflyPointIndoors ~= nil and M.BflyPointIndoors(pp) or false
	local openAir = (M.BflyPlayerNearOpenAir == nil) or M.BflyPlayerNearOpenAir(pp, me)
	local hasPrebaked = M.WlifeHasPrebakedWebs(lv)
	local underRoof = M.WlifePlayerUnderRoof(pp, me, indoors)

	-- O(1) prebaked / session-cached indoor web lookup (`0` raycasts and `0` sphere scans when `indoors == true`!)
	local preInSpots = (hasPrebaked and underRoof) and M.WlifePrebakedSpiderSpots(lv, pp, true, false, (M.wlifeMaxIndoorWebs or 3) + 3, M.wlifeActive) or nil
	local cachedHab = underRoof and M.WlifeLookupCachedHabitat(pp) or nil
	local inShelter = indoors
		or (preInSpots ~= nil and #preInSpots > 0)
		or (underRoof and (cachedHab == "outbuilding" or cachedHab == "cellar"))
	if cachedHab == false then
		inShelter = false
	end
	M.wlifePlayerInShelter = inShelter

	local kept = {}
	local counts = {
		odonata = 0, amphibian = 0, reptile = 0, spider = 0,
		inWeb = 0, outWeb = 0, houseSpider = 0, mammal = 0, glowworm = 0,
	}
	local despawnSq = (M.wlifeDespawnM or 25.0) ^ 2
	for i = 1, #M.wlifeActive do
		local w = M.wlifeActive[i]
		local wp = w and w.pos or nil
		local d2 = wp and ((wp.x - pp.x) ^ 2 + (wp.y - pp.y) ^ 2) or 0.0
		local dz = wp and math.abs((wp.z or pp.z) - pp.z) or 0.0
		if d2 > despawnSq or dz > 14.0 then
			wlifeRemoveAuxiliary(w)
			if M.BflyRemoveEntity ~= nil then
				M.BflyRemoveEntity(w.ent)
				if w.name ~= nil then M.BflyRemoveEntity(w.name) end
			end
			w.ent = nil
		elseif M.AmbientEntityLive == nil or M.AmbientEntityLive(w) then
			-- Room-local indoor cobweb / house_spider range (`13.5 m` horizontal, `5.2 m` vertical):
			-- fading out when Henry walks to a neighboring farmyard shed, climbs upstairs, or steps to
			-- the opposite side of a closed unlabelled barn wall frees `counts.inWeb` immediately!
			local outOfRoom = (w.isIndoorWeb or w.species == "house_spider") and (d2 > 182.25 or dz > 5.2)
			if not outOfRoom and not indoors and inShelter and w.isIndoorWeb and wp ~= nil then
				if not wlifeSpotSameSideOfWall(pp, wp, me and me.id or nil, w.webEnt and w.webEnt.id or nil) then
					outOfRoom = true
				end
			end
			if not w.fadingOut and (outOfRoom or not M.WlifeNicheValid(w.taxon, w.species, hour, isDark, rain, openAir, indoors or inShelter, w)) then
				if M.StartAmbientFadeOut ~= nil then M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec) end
			end
			kept[#kept + 1] = w
			if not w.fadingOut then
				if w.species == "glowworm" then
					counts.glowworm = counts.glowworm + 1
				elseif w.taxon == "spider" then
					counts.spider = counts.spider + 1
					if w.webEnt ~= nil then
						if w.isIndoorWeb then
							counts.inWeb = counts.inWeb + 1
						else
							counts.outWeb = counts.outWeb + 1
						end
					else
						counts.houseSpider = counts.houseSpider + 1
					end
				elseif counts[w.taxon] ~= nil then
					counts[w.taxon] = counts[w.taxon] + 1
				end
			end
		else
			wlifeRemoveAuxiliary(w)
		end
	end
	M.wlifeActive = kept

	local maxGlobal = M.ambientMaxEntities or 5
	local function slotsLeft()
		local active = M.AmbientActiveCount ~= nil and M.AmbientActiveCount() or #M.wlifeActive
		return math.max(0, maxGlobal - active)
	end

	-- 1. INDOOR & ROOFED OUTBUILDING HABITATS (cellars, barns, stables, sheds, woodsheds, lean-tos):
	--    - Uses O(1) `MoonshineSpiderWebs[lv]` + `M.wlifeWebParsed[lv]` lookup first (`0` rays, `0` spheres!).
	--    - Evicts distant outdoor creatures (`WlifeEvictOutdoorForIndoor`) when open doorways keep `ambientPool` full!
	--    - If an indoor/roofed room has `0` prebaked spots, schedules a one-shot `75 ms` quiet-frame probe
	--      (`WlifeProbeUnseededRoom`, at most once per `7m` room cell per session) that caches discovered spots!
	if underRoof then
		local maxInWebs = M.wlifeMaxIndoorWebs or 3
		local wantInWebs = math.max(0, maxInWebs - counts.inWeb)
		if hasPrebaked then
			if preInSpots ~= nil and #preInSpots > 0 then
				if wantInWebs > 0 and slotsLeft() < wantInWebs then
					M.WlifeEvictOutdoorForIndoor(pp, now, math.min(wantInWebs, #preInSpots) - slotsLeft())
				end
				local needWebs = math.min(slotsLeft(), wantInWebs)
				local spawned = 0
				for si = 1, #preInSpots do
					if spawned >= needWebs or slotsLeft() <= 0 then break end
					if M.WlifeSpawnSpider("cross_spider", preInSpots[si], pp, now) ~= nil then
						spawned = spawned + 1
						counts.inWeb = counts.inWeb + 1
					end
				end
			end
			if counts.houseSpider == 0 then
				local wallSpots = M.WlifePrebakedSpiderSpots(lv, pp, true, true, 1, M.wlifeActive)
				if wallSpots[1] ~= nil then
					if slotsLeft() <= 0 and counts.inWeb < maxInWebs then
						M.WlifeEvictOutdoorForIndoor(pp, now, 1)
					end
					if slotsLeft() > 0 then
						M.WlifeSpawnSpider("house_spider", wallSpots[1], pp, now)
					end
				end
			end
			-- If this roofed/indoor room had ZERO prebaked indoor cobwebs, schedule a single quiet-frame
			-- probe (`75 ms` later, once per `7m x 7m x 2.5m` room cell) so unseeded sheds/barns get webs too!
			if counts.inWeb == 0 and (preInSpots == nil or #preInSpots == 0) then
				M.wlifeProbedRooms = M.wlifeProbedRooms or {}
				local probedLv = M.wlifeProbedRooms[lv]
				if probedLv == nil then
					probedLv = {}
					M.wlifeProbedRooms[lv] = probedLv
				end
				local rx = math.floor(pp.x / 7.0) + 2048
				local ry = math.floor(pp.y / 7.0) + 2048
				local rz = math.floor(pp.z / 2.5) + 1024
				local rkey = (rx * 4096 + ry) * 2048 + rz
				if not probedLv[rkey] and not M.wlifeRoomProbePending then
					probedLv[rkey] = true
					M.wlifeRoomProbePending = true
					wlifeTimer(75, function() M.WlifeProbeUnseededRoom(lv, rkey) end)
				end
			end
			if not openAir then
				if #M.wlifeActive > 0 then M.WlifeEnsureFastTick() end
				finishCpu()
				return
			end
		else
			local indoorHab = M.WlifeIndoorWebHabitat(pp, me)
			if indoorHab == nil then
				M.wlifePlayerInShelter = false
				if indoors and not openAir then
					if #M.wlifeActive > 0 then M.WlifeEnsureFastTick() end
					finishCpu()
					return
				end
			else
				M.wlifePlayerInShelter = true
				local spOrg = M.wlifeSpiderScanPos
				local canScanWebs = (now >= (M.wlifeSpiderScanAt or 0))
					or (spOrg == nil)
					or (((pp.x - spOrg.x) ^ 2 + (pp.y - spOrg.y) ^ 2 + (pp.z - spOrg.z) ^ 2) >= 10.24)
				if wantInWebs > 0 and canScanWebs then
					M.wlifeSpiderScanAt = now + 4.0
					M.wlifeSpiderScanPos = { x = pp.x, y = pp.y, z = pp.z }
					local spots = M.WlifeFindSpiderSpots(pp, me, false, wantInWebs, M.wlifeActive, true)
					if #spots > 0 and slotsLeft() < #spots then
						M.WlifeEvictOutdoorForIndoor(pp, now, #spots - slotsLeft())
					end
					for si = 1, #spots do
						if slotsLeft() <= 0 then break end
						spots[si].isIndoorWeb = true
						if M.WlifeSpawnSpider("cross_spider", spots[si], pp, now) ~= nil then
							counts.inWeb = counts.inWeb + 1
						end
					end
				end
				if counts.houseSpider == 0 and slotsLeft() > 0 and canScanWebs then
					local wallSpots = M.WlifeFindSpiderSpots(pp, me, true, 1, M.wlifeActive, true)
					if wallSpots[1] ~= nil then
						M.WlifeSpawnSpider("house_spider", wallSpots[1], pp, now)
					end
				end
				if not openAir then
					if #M.wlifeActive > 0 then M.WlifeEnsureFastTick() end
					finishCpu()
					return
				end
			end
		end
	end

	if not openAir then
		finishCpu()
		return
	end

	-- 1B. OUTDOOR EAVES / PORCHES / WINDOWS (O(1) pregenerated lookup day or night when dry!)
	if not indoors and not M.wlifePlayerInShelter and not isRaining and hasPrebaked then
		local maxOutWebs = M.wlifeMaxOutdoorWebs or 2
		local freeWebSlots = math.min(slotsLeft(), math.max(0, maxOutWebs - counts.outWeb))
		if freeWebSlots > 0 then
			local orbSpots = M.WlifePrebakedSpiderSpots(lv, pp, false, false, freeWebSlots + 3, M.wlifeActive)
			local spawned = 0
			for si = 1, #orbSpots do
				if spawned >= freeWebSlots or slotsLeft() <= 0 then break end
				if M.WlifeSpawnSpider("cross_spider", orbSpots[si], pp, now) ~= nil then
					spawned = spawned + 1
				end
			end
		end
	end

	-- 2. RAINY WEATHER NICHE: European Fire Salamander (`fire_salamander`)
	if isRaining then
		if counts.amphibian < 2 and slotsLeft() > 0 then
			local _, fwd = M.StickCameraBasis(me)
			local fx, fy = (fwd and fwd.x) or 0.0, (fwd and fwd.y) or 1.0
			local sx = pp.x + fx * wlifeRand(2.4, 5.2) + (-fy) * wlifeRand(-1.8, 1.8)
			local sy = pp.y + fy * wlifeRand(2.4, 5.2) + fx * wlifeRand(-1.8, 1.8)
			local wd = M.StickWaterDepth ~= nil and M.StickWaterDepth({ x = sx, y = sy, z = pp.z }) or -1000
			if type(wd) ~= "number" or wd <= 0.02 then
				M.WlifeSpawnAmphibian("fire_salamander", { x = sx, y = sy, z = pp.z }, nil, pp, now)
			end
		end
		if #M.wlifeActive > 0 then M.WlifeEnsureFastTick() end
		finishCpu()
		return
	end

	-- 3. WATERSIDE SCAN (Odonata, Pond Frogs, Grass Snakes, Night Glow-Worms)
	local info = M.WlifeScanWaterside(pp, false)
	local hasWater = (info ~= nil and info.hasWater)

	-- 3A. NIGHT DARKNESS: Midsummer Glow-Worms (`glowworm`) & Dusk/Night Hedgehogs (`hedgehog`)
	if isDark then
		local nearBrightLight = (#(M.bflyCachedLights or {}) > 0)
		if counts.glowworm < 2 and slotsLeft() > 0 and not nearBrightLight and hasWater and #info.shores > 0 then
			local sh = info.shores[((M.wlifeSeq or 0) % #info.shores) + 1]
			M.WlifeSpawnGlowworm({ x = sh.x, y = sh.y, z = sh.z }, pp, now)
		end
		if counts.mammal == 0 and slotsLeft() > 0 then
			local _, fwd = M.StickCameraBasis(me)
			local fx, fy = (fwd and fwd.x) or 0.0, (fwd and fwd.y) or 1.0
			local hx = pp.x + fx * wlifeRand(4.2, 7.5) + (-fy) * wlifeRand(-2.2, 2.2)
			local hy = pp.y + fy * wlifeRand(4.2, 7.5) + fx * wlifeRand(-2.2, 2.2)
			local wd = M.StickWaterDepth ~= nil and M.StickWaterDepth({ x = hx, y = hy, z = pp.z }) or -1000
			if type(wd) ~= "number" or wd <= 0.02 then
				M.WlifeSpawnHedgehog({ x = hx, y = hy, z = pp.z }, nil, pp, now)
			end
		end
		if #M.wlifeActive > 0 then M.WlifeEnsureFastTick() end
		finishCpu()
		return
	end

	-- 3B. DUSK/DAWN HEDGEHOG WINDOW (`18:30..20:45` or `05:00..06:18`)
	if (hour >= 18.5 or hour <= 6.3) and counts.mammal == 0 and slotsLeft() > 0 then
		local _, fwd = M.StickCameraBasis(me)
		local fx, fy = (fwd and fwd.x) or 0.0, (fwd and fwd.y) or 1.0
		local hx = pp.x + fx * wlifeRand(4.5, 8.0)
		local hy = pp.y + fy * wlifeRand(4.5, 8.0)
		M.WlifeSpawnHedgehog({ x = hx, y = hy, z = pp.z }, nil, pp, now)
	end

	-- 4. DAYTIME WATERSIDE: Odonata + Pond Frogs + Grass Snake
	if hasWater then
		local odonataDay = (hour >= 7.0 and hour <= 19.6)
		if odonataDay then
			local wantOdo = math.min(M.wlifeMaxOdonata or 3, math.max(2, math.min(3, math.ceil(#info.samples / 3))))
			local freeSlots = math.max(0, math.min(slotsLeft(), wantOdo - counts.odonata))
			if freeSlots == 0 and counts.odonata == 0 and (info.closestDist or 99) <= 8.5 then
				local farD = 0.0
				for i = 1, #(M.ambientPool or {}) do
					local r = M.ambientPool[i]
					if not r.fadingOut and (M.AmbientEntityLive == nil or M.AmbientEntityLive(r)) and r ~= M.bflyHandButterfly then
						local rp = r.pos or pp
						local d = math.sqrt((rp.x - pp.x) ^ 2 + (rp.y - pp.y) ^ 2)
						if d > farD then farD = d end
					end
				end
				if farD > (info.closestDist or 5.0) + 2.5 then
					freeSlots = math.min(2, wantOdo)
				end
			end
			for k = 1, freeSlots do
				local seed = math.floor(pp.x * 5 + pp.y * 11 + M.wlifeSeq + k * 7)
				local slug = M.WlifePickOdonataSpecies(info.habitat, seed)
				M.WlifeSpawnOdonata(slug, info, pp, now, k)
			end
		end

		-- Pond Frogs (`edible_frog` / `marsh_frog`) on shoreline facing water
		if counts.amphibian == 0 and slotsLeft() > 0 and #info.shores > 0 and hour >= 7.0 and hour <= 21.5 then
			local sh = info.shores[((M.wlifeSeq or 0) % #info.shores) + 1]
			local frogSlug = ((math.floor(pp.x + pp.y) % 3) == 0) and "marsh_frog" or "edible_frog"
			M.WlifeSpawnAmphibian(frogSlug, { x = sh.x, y = sh.y, z = sh.z },
				{ x = sh.waterX, y = sh.waterY, waterZ = sh.waterZ, depth = sh.waterDepth }, pp, now)
		end

		-- Grass Snake basking on sunny waterside bank
		if counts.reptile == 0 and slotsLeft() > 0 and #info.shores > 0 and hour >= 8.5 and hour <= 18.0 then
			local sh = info.shores[((M.wlifeSeq or 0) % #info.shores) + 1]
			local awayX, awayY = sh.x - sh.waterX, sh.y - sh.waterY
			local al = math.sqrt(awayX * awayX + awayY * awayY)
			if al > 1e-3 then awayX, awayY = awayX / al, awayY / al else awayX, awayY = 0, 1 end
			M.WlifeSpawnReptile("grass_snake",
				{ x = sh.x + awayX * 0.85, y = sh.y + awayY * 0.85, z = sh.z },
				{ x = -awayY, y = awayX, z = 0 }, pp, now)
		end
	end

	-- 5. OUTDOOR EAVES / PORCHES / WINDOWS / HEDGEROWS (synthetic unit-test fallback when prebaked table is absent)
	if not indoors and not M.wlifePlayerInShelter and not isRaining and not hasPrebaked then
		local maxOutWebs = M.wlifeMaxOutdoorWebs or 2
		local freeWebSlots = math.min(slotsLeft(), math.max(0, maxOutWebs - counts.outWeb))
		if freeWebSlots == 0 and counts.outWeb == 0 then
			-- Allow a nearby (<6.5 m) exterior eave/window web to claim 1 slot if another ambient entity is >14 m behind Henry
			local farD = 0.0
			for i = 1, #(M.ambientPool or {}) do
				local r = M.ambientPool[i]
				local prot = (r == M.bflyHandButterfly) or (r.isProtected ~= nil and r.isProtected(r) == true)
				if not r.fadingOut and not prot and (M.AmbientEntityLive == nil or M.AmbientEntityLive(r)) then
					local rp = r.pos or pp
					local d = math.sqrt((rp.x - pp.x) ^ 2 + (rp.y - pp.y) ^ 2)
					if d > farD then farD = d end
				end
			end
			if farD > 14.0 then freeWebSlots = 1 end
		end
		local spOrg = M.wlifeSpiderScanPos
		local canScanOutWebs = (now >= (M.wlifeSpiderScanAt or 0))
			or (spOrg == nil)
			or (((pp.x - spOrg.x) ^ 2 + (pp.y - spOrg.y) ^ 2) >= 12.25)
		if freeWebSlots > 0 and canScanOutWebs then
			M.wlifeSpiderScanAt = now + 4.0
			M.wlifeSpiderScanPos = { x = pp.x, y = pp.y, z = pp.z }
			local orbSpots = M.WlifeFindSpiderSpots(pp, me, false, freeWebSlots, M.wlifeActive)
			for si = 1, #orbSpots do
				orbSpots[si].isIndoorWeb = false
				M.WlifeSpawnSpider("cross_spider", orbSpots[si], pp, now)
			end
		end
	end

	-- 6. DAYTIME WOODLAND / VILLAGE / MEADOW NICHES: Squirrel, Lizards & Upland Snakes
	if slotsLeft() > 0 and hour >= 6.8 and hour <= 19.3 then
		-- Eurasian Red Squirrel (65% rufous / 35% dark Bohemian morph) near vertical tree trunks
		local trOrg = M.wlifeTrunkScanPos
		local canScanTrunk = (now >= (M.wlifeTrunkScanAt or 0))
			or (trOrg == nil)
			or (((pp.x - trOrg.x) ^ 2 + (pp.y - trOrg.y) ^ 2) >= 16.0)
		if counts.mammal == 0 and slotsLeft() > 0 and canScanTrunk then
			M.wlifeTrunkScanAt = now + 4.0
			M.wlifeTrunkScanPos = { x = pp.x, y = pp.y, z = pp.z }
			local trunk = M.WlifeFindTreeTrunk(pp, me)
			if trunk ~= nil then
				local sqSlug = ((math.abs(math.floor(trunk.x * 7 + trunk.y * 13)) % 20) < 13) and "red_squirrel" or "dark_squirrel"
				M.WlifeSpawnSquirrel(sqSlug, trunk, pp, now)
			end
		end

		-- Upland Sand/Wall Lizard or Slow Worm / Adder on sunny dry banks/walls
		if counts.reptile == 0 and slotsLeft() > 0 and hour >= 9.0 and hour <= 17.8 then
			local _, fwd = M.StickCameraBasis(me)
			local fx, fy = (fwd and fwd.x) or 0.0, (fwd and fwd.y) or 1.0
			local rx = pp.x + fx * wlifeRand(4.5, 8.0) + (-fy) * wlifeRand(-2.0, 2.0)
			local ry = pp.y + fy * wlifeRand(4.5, 8.0) + fx * wlifeRand(-2.0, 2.0)
			local wd = M.StickWaterDepth ~= nil and M.StickWaterDepth({ x = rx, y = ry, z = pp.z }) or -1000
			if type(wd) ~= "number" or wd <= 0.02 then
				local roll = math.abs(math.floor(rx * 3 + ry * 7)) % 10
				local repSlug = (roll < 4) and "sand_lizard"
					or (roll < 7) and "wall_lizard"
					or (roll < 9) and "slow_worm"
					or "adder"
				M.WlifeSpawnReptile(repSlug, { x = rx, y = ry, z = pp.z }, nil, pp, now)
			end
		end
	end

	if #M.wlifeActive > 0 then
		M.WlifeEnsureFastTick()
	end
	finishCpu()
end
