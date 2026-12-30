-- Central Bohemian Ambient Wildlife for Moonshine (mod/WILDLIFE_PLAN.md).
-- Phase 1A: Waterside Dragonflies & Damselflies (Odonata)
--   1. Beautiful Demoiselle (Calopteryx virgo — Motýlice obecná)
--   2. Emperor Dragonfly    (Anax imperator   — Šídlo královské)
--   3. Broad-Bodied Chaser  (Libellula depressa — Vážka ploská)
--
-- Shares `Moonshine.ambientPool` (`Moonshine.ambientMaxEntities = 5`, `0.45s` smooth fade-out)
-- and zero-world-shadow invariants (`M.BflyDisableWorldShadows`) with `moonshine_butterflies.lua`.

local M = rawget(_G, "Moonshine")
if type(M) ~= "table" then return end

M.wlifeEnabled = (M.wlifeEnabled ~= false)
M.wlifeOdonataBaseSpanMm = 70.0
M.wlifeMaxOdonata = 3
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

M.wlifeSeq = M.wlifeSeq or 0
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

function M.WlifePlayClip(w, clip, speed, blend)
	if w == nil or w.ent == nil or clip == nil then return end
	local spd = speed or 1.0
	if w.clip == clip and math.abs((w.clipSpeed or 1.0) - spd) < 0.08 then return end
	w.clip = clip
	w.clipSpeed = spd
	pcall(function()
		w.ent:StartAnimation(0, clip, 0, blend or 0.18, spd, true)
	end)
end

-- Probe a point `(x, y)` for open water using `M.StickWaterDepth` (`AI.IsPointInWaterRegion`).
-- Returns `{ x, y, groundZ, waterZ, depth }` when submerged (`depth > 0.035 m`), else `nil`.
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

-- Scan a 3-ring radial grid around `pp` (`3.2m`, `7.2m`, `12.2m` x 12 azimuths) to find
-- nearby streams, brooks, millraces, rivers, and ponds, plus bankside plant perches.
function M.WlifeScanWaterside(pp, force)
	if pp == nil then return nil end
	local now = M.Now()
	if not force and M.wlifeWaterCache ~= nil and M.wlifeWaterOrigin ~= nil and now < (M.wlifeWaterScanAt or 0) then
		local dx = pp.x - M.wlifeWaterOrigin.x
		local dy = pp.y - M.wlifeWaterOrigin.y
		if dx * dx + dy * dy < 6.25 then
			return M.wlifeWaterCache
		end
	end

	M.wlifeWaterScanAt = now + 1.5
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
		M.wlifeWaterCache = { hasWater = false, samples = {}, perches = {}, habitat = "dry", closestDist = 1e9 }
		return M.wlifeWaterCache
	end

	-- Classify narrow shallow brook/stream/millrace vs. open pond/lake/river
	local waterFrac = #samples / math.max(1, totalProbes)
	local habitat = (maxDepth <= 0.65 and waterFrac < 0.30) and "stream" or "pond"

	-- Gather waterside plant/reed perches within 3.6 m of detected water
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

	-- Supplement with shoreline sedge/reed bank perches along the water's edge
	if #perches < 4 and M.StickShoreline ~= nil then
		local step = math.max(1, math.floor(#samples / 4))
		for idx = 1, #samples, step do
			local ws = samples[idx]
			local shore = M.StickShoreline(pp, { x = ws.x, y = ws.y, z = ws.groundZ })
			if shore ~= nil then
				local ds = math.sqrt((shore.x - pp.x) ^ 2 + (shore.y - pp.y) ^ 2)
				if ds >= 1.3 and ds <= 14.5 then
					local pz = math.max(ws.waterZ + 0.24, shore.z + 0.30)
					perches[#perches + 1] = {
						x = shore.x, y = shore.y, z = pz, topZ = pz,
						lift = 0.30, bendK = 0.008, isShorePerch = true, waterZ = ws.waterZ,
					}
				end
			end
			if #perches >= 6 then break end
		end
	end

	M.wlifeWaterCache = {
		hasWater = true,
		samples = samples,
		perches = perches,
		habitat = habitat,
		maxDepth = maxDepth,
		waterFrac = waterFrac,
		closestDist = closestDist,
	}
	return M.wlifeWaterCache
end

-- Ecological species selection by Bohemian water habitat:
--   * Narrow brooks / millraces ("stream"): Beautiful Demoiselle (~65%) + Broad-Bodied Chaser (~35%)
--   * Open ponds / lakes / wide rivers ("pond"): Emperor Dragonfly (~45%) + Broad-Bodied Chaser (~40%) + Demoiselle (~15%)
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
	local cam, fwd = M.StickCameraBasis(M.Player())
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

function M.WlifeSpawnOdonata(speciesSlug, info, pp, now, slotIdx)
	local spec = M.wlifeOdonataSpecies[speciesSlug]
	if spec == nil or System == nil or System.SpawnEntity == nil then return nil end

	M.wlifeSeq = (M.wlifeSeq or 0) + 1
	local nm = "mn_wlife_odo_" .. tostring(M.wlifeSeq)
	local scale = (spec.spanMm or 70.0) / M.wlifeOdonataBaseSpanMm
	local yaw = ((M.wlifeSeq * 137.5) % 360.0) * math.pi / 180.0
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
		local skimPt = pickWaterSkimTarget(info, pp, nil, M.wlifeSeq + (slotIdx or 1) * 7)
		if skimPt == nil then return nil end
		sx, sy, sz = skimPt.x, skimPt.y, skimPt.z
		initState = ((M.wlifeSeq % 2) == 0) and "hover_guard" or "skim_dart"
	end

	local ok, ent = pcall(System.SpawnEntity, {
		class = "BasicEntity",
		name = nm,
		position = { x = sx, y = sy, z = sz },
		orientation = { x = fx, y = fy, z = 0 },
		scale = { x = scale, y = scale, z = scale },
		properties = {
			object_Model = spec.cdf,
			bCastShadow = 0,
			Render = { bCastShadow = 0 },
			Physics = { bPhysicalize = false, bRigidBody = false, bPushableByPlayers = false },
		},
	})
	if not ok or ent == nil then return nil end

	if ent.SetScale ~= nil then
		pcall(function() ent:SetScale(scale) end)
	end
	if M.BflyDisableWorldShadows ~= nil then
		M.BflyDisableWorldShadows(ent)
	end

	M.wlifeEntities[nm] = true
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
	if M.RegisterAmbientEntity ~= nil then
		M.RegisterAmbientEntity(w, pp, now)
	end
	M.WlifeEnsureFastTick()
	return w
end

function M.WlifeChooseNextAction(w, info, pp, now)
	if info == nil or not info.hasWater then
		if M.StartAmbientFadeOut ~= nil then
			M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec)
		end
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

function M.WlifeStepOne(w, me, pp, now)
	if w == nil or w.ent == nil then return false end
	if M.AmbientEntityLive ~= nil and not M.AmbientEntityLive(w) then
		w.ent = nil
		return false
	end

	local stepDt = math.min(0.08, math.max(0.005, now - (w.lastStepAt or (now - M.wlifeTickMs * 0.001))))
	w.lastStepAt = now

	if w.fadingOut then
		if M.StepAmbientFadeOut ~= nil then
			return M.StepAmbientFadeOut(w, now)
		end
		return false
	end

	-- Re-assert shadow suppression & calibrated species wingspan scale after async .cdf load
	w.stepCount = (w.stepCount or 0) + 1
	if (w.shadowAssertTicks or 0) < 8 or (w.stepCount % 25 == 0) then
		w.shadowAssertTicks = (w.shadowAssertTicks or 0) + 1
		if M.BflyDisableWorldShadows ~= nil then M.BflyDisableWorldShadows(w.ent) end
	end
	if w.scale ~= nil and math.abs(w.scale - 1.0) > 0.03 and w.ent.SetScale ~= nil then
		pcall(function()
			if w.ent.GetScale == nil or math.abs((tonumber(w.ent:GetScale()) or 1.0) - w.scale) > 0.02 then
				w.ent:SetScale(w.scale)
			end
		end)
	end

	local d2 = (w.pos.x - pp.x) ^ 2 + (w.pos.y - pp.y) ^ 2
	if d2 > M.wlifeDespawnM * M.wlifeDespawnM then
		if M.StartAmbientFadeOut ~= nil then
			M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec)
			return M.StepAmbientFadeOut(w, now)
		end
		return false
	end

	local info = M.wlifeWaterCache

	if w.state == "perch_bank" then
		-- Startle briskly out over the water if Henry walks closely (`< 2.0 m` moving or weapon drawn)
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

		-- Characteristic dragonfly mid-air yaw snap-turns while scanning territory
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
		-- Dragonflies accelerate briskly and brake crisply into hover/perch (`smoothstep`)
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

function M.CleanupAllWildlife(why)
	if type(M.ambientPool) == "table" then
		local keptPool = {}
		for _, r in ipairs(M.ambientPool) do
			if r.isWildlife then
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

	-- Purge any saved mn_wlife_* BasicEntity placeholders from .whs save files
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
	for i = 1, 24 do
		if M.BflyRemoveEntity ~= nil then
			M.BflyRemoveEntity("mn_wlife_odo_" .. i)
		end
	end
end

function M.WlifeFastTick()
	if not M.wlifeEnabled or #M.wlifeActive == 0 then
		M.wlifeTickRunning = false
		return
	end
	local me = M.Player()
	local pp = me and me.GetWorldPos and me:GetWorldPos() or nil
	local openAir = (M.BflyPlayerNearOpenAir == nil) or M.BflyPlayerNearOpenAir(pp, me)
	local weatherOk = (M.BflyWeatherClear == nil) or M.BflyWeatherClear()
	if me == nil or pp == nil or not openAir or not weatherOk then
		M.CleanupAllWildlife("indoors_or_rain")
		M.wlifeTickRunning = false
		return
	end

	local now = M.Now()
	local isDark = M.BflyIsDark ~= nil and M.BflyIsDark() or false

	local kept = {}
	for i = 1, #M.wlifeActive do
		local w = M.wlifeActive[i]
		if w.taxon == "odonata" and isDark and not w.fadingOut and M.StartAmbientFadeOut ~= nil then
			M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec)
		end
		if M.WlifeStepOne(w, me, pp, now) then
			kept[#kept + 1] = w
		end
	end
	M.wlifeActive = kept
	if M.StepAmbientPool ~= nil then
		M.StepAmbientPool(pp, now)
	end

	if #M.wlifeActive > 0 then
		wlifeTimer(M.wlifeTickMs, M.WlifeFastTick)
	else
		M.wlifeTickRunning = false
	end
end

function M.WlifeEnsureFastTick()
	if M.wlifeTickRunning then return end
	M.wlifeTickRunning = true
	wlifeTimer(M.wlifeTickMs, M.WlifeFastTick)
end

function M.UpdateWildlife(pp)
	if not M.wlifeEnabled or pp == nil then return end
	local me = M.Player()
	local lv = M.BflyCurrentLevelName ~= nil and M.BflyCurrentLevelName(pp) or nil
	local openAir = (M.BflyPlayerNearOpenAir == nil) or M.BflyPlayerNearOpenAir(pp, me)
	local weatherOk = (M.BflyWeatherClear == nil) or M.BflyWeatherClear()
	if me == nil or lv == nil or not openAir or not weatherOk then
		if #M.wlifeActive > 0 then
			M.CleanupAllWildlife("weather_or_indoors")
		end
		return
	end

	local now = M.Now()
	local hour = M.BflyWorldHour ~= nil and M.BflyWorldHour() or 12.0
	local isDark = M.BflyIsDark ~= nil and M.BflyIsDark(hour) or false
	local odonataDayWindow = (not isDark) and (hour >= 7.0 and hour <= 19.6)

	local kept = {}
	local odonataCount = 0
	for i = 1, #M.wlifeActive do
		local w = M.wlifeActive[i]
		if M.AmbientEntityLive == nil or M.AmbientEntityLive(w) then
			if w.taxon == "odonata" and not odonataDayWindow then
				if not w.fadingOut and M.StartAmbientFadeOut ~= nil then
					M.StartAmbientFadeOut(w, now, M.ambientFadeOutSec)
				end
			end
			kept[#kept + 1] = w
			if not w.fadingOut and w.taxon == "odonata" then
				odonataCount = odonataCount + 1
			end
		end
	end
	M.wlifeActive = kept

	if not odonataDayWindow then
		return
	end

	local info = M.WlifeScanWaterside(pp, false)
	if info == nil or not info.hasWater then
		return
	end

	local maxGlobal = M.ambientMaxEntities or 5
	local activeAmbient = M.AmbientActiveCount ~= nil and M.AmbientActiveCount() or #M.wlifeActive
	local wantOdo = math.min(M.wlifeMaxOdonata or 3, math.max(2, math.min(3, math.ceil(#info.samples / 3))))
	local freeSlots = math.max(0, math.min(maxGlobal - activeAmbient, wantOdo - odonataCount))

	-- When Henry walks right up to a stream or pond (`closestDist <= 8.5 m`) while distant meadow
	-- butterflies behind him hold all 5 slots, allow waterside Odonata to claim up to 2 slots so
	-- `EnforceAmbientEntityLimit` smoothly fades out the furthest creatures behind the player!
	if freeSlots == 0 and odonataCount == 0 and (info.closestDist or 99) <= 8.5 then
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

	if #M.wlifeActive > 0 then
		M.WlifeEnsureFastTick()
	end
end
