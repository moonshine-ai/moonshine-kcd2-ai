-- Central Bohemian (Kuttenberg & Trosky) Butterflies & Moths for Moonshine.
-- Loaded by Data/Scripts/mods/moonshine_names.lua via Script.LoadScript.

local M = rawget(_G, "Moonshine")
if type(M) ~= "table" then return end

M.bflyEnabled = (M.bflyEnabled ~= false)
M.wildlifeCfgPaths = {
	"mods/moonshine_names/wildlife.cfg",
	"wildlife.cfg",
}

function M.WildlifeParseConfig(txt)
	local cfg = { enabled = true }
	if type(txt) ~= "string" or txt == "" then return cfg end
	for line in string.gmatch(txt, "[^\r\n]+") do
		local clean = string.gsub(line, "#.*$", "")
		local k, v = string.match(clean, "^%s*([%w_]+)%s*=%s*(.-)%s*$")
		if k ~= nil and v ~= nil then
			k = string.lower(k)
			local lv = string.lower(v)
			if k == "enabled" then
				cfg.enabled = not (lv == "false" or lv == "0" or lv == "off" or lv == "no")
			end
		end
	end
	return cfg
end

function M.WildlifeLoadConfig()
	local txt = nil
	if System ~= nil and System.LoadTextFile ~= nil then
		local prevHold = M.diskHold
		local diskSwitched = false
		if M.Disk ~= nil then
			M.diskHold = true
			pcall(function() M.Disk(1, true); diskSwitched = true end)
		end
		for _, path in ipairs(M.wildlifeCfgPaths) do
			local ok, got = pcall(function() return System.LoadTextFile(path) end)
			if ok and type(got) == "string" and got ~= "" then
				txt = got
				break
			end
		end
		if diskSwitched then
			pcall(function() M.Disk(2, true) end)
			M.diskHold = prevHold
		end
	end
	M.wildlifeConfig = M.WildlifeParseConfig(txt)
	if M.Log ~= nil then
		M.Log("BRIDGE wildlife config enabled=" .. tostring(M.wildlifeConfig.enabled))
	end
	return M.wildlifeConfig
end

function M.WildlifeIsEnabled()
	if M.wildlifeTier2Enabled ~= nil then return M.wildlifeTier2Enabled == true end
	return M.wildlifeConfig == nil or M.wildlifeConfig.enabled ~= false
end

function M.WildlifeSetEnabled(on)
	local b = (on == true or on == 1 or on == "true" or on == "1")
	M.wildlifeTier2Enabled = b
	if M.Log ~= nil then
		M.Log("BRIDGE wildlife tier2_enabled=" .. tostring(b))
	end
	if not b then
		if M.CleanupAllButterflies ~= nil then M.CleanupAllButterflies("disabled") end
		if M.CleanupAllWildlife ~= nil then M.CleanupAllWildlife("disabled") end
	end
end
M.bflyHandMap = (M.modid or "moonshine_names") .. "_bfly_hand"
M.bflyHandAnim = "mn_bfly_hand_loop"
M.bflyHandLayer = 8
M.bflyBaseSpanMm = 55.0
-- Shared cap across all ambient wildlife entities (butterflies, moths, and future frogs / grass snakes).
-- Exceeding `M.ambientMaxEntities` quickly fades out (`M.ambientFadeOutSec`) and removes the furthest creatures.
M.ambientMaxEntities = M.ambientMaxEntities or 5
M.ambientFadeOutSec = M.ambientFadeOutSec or 0.45
M.ambientPool = M.ambientPool or {}
M.bflyMaxActive = M.ambientMaxEntities
M.bflySpawnMinM = 1.1
M.bflySpawnMaxM = 15.5
M.bflyDespawnM = 24.0
M.bflyLightScanRadius = 19.0
M.bflyBucketM = 24.0
M.bflyTickMs = 20
M.bflyFingerMinSec = 5.0
M.bflyFingerMaxSec = 13.5
M.bflyMothEyeHeight = 1.62
M.bflyMaxNightMoths = M.ambientMaxEntities
M.bflyMaxRainIntensity = 0.005
M.bflyWallMargin = 0.24
M.bflyLightScanAt = 0
M.bflyRebalanceAt = 0
M.bflyCachedLights = {}

-- Cast a 3D collision ray against static geometry, terrain, fences, trees, and rigid props.
-- Returns `{ pos = {x,y,z}, normal = {x,y,z}, dist = d }` on obstacle hit, or `nil` when clear.
function M.BflyRayHit(from, to, skipEntId)
	if from == nil or to == nil then return nil end
	local dx, dy, dz = to.x - from.x, to.y - from.y, to.z - from.z
	local len = math.sqrt(dx * dx + dy * dy + dz * dz)
	if len < 1e-4 then return nil end

	local me = M.Player()
	local skip1 = me and me.id or nil
	if Physics ~= nil and Physics.RayWorldIntersection ~= nil then
		local flags = (rawget(_G, "ent_static") or 1)
			+ (rawget(_G, "ent_terrain") or 2)
			+ (rawget(_G, "ent_rigid") or 4)
			+ (rawget(_G, "ent_sleeping_rigid") or 8)
		local hits = {}
		local ok, n = pcall(function()
			return Physics.RayWorldIntersection(from, { x = dx, y = dy, z = dz }, 1, flags, skip1, skipEntId, hits)
		end)
		if ok and type(n) == "number" and n > 0 and hits[1] ~= nil and hits[1].pos ~= nil then
			local hp = hits[1].pos
			local nrm = hits[1].normal
			local nx, ny, nz = nrm and nrm.x or 0, nrm and nrm.y or 0, nrm and nrm.z or 0
			local nl = math.sqrt(nx * nx + ny * ny + nz * nz)
			if nl < 1e-4 then
				nx, ny, nz = -dx / len, -dy / len, -dz / len
			else
				nx, ny, nz = nx / nl, ny / nl, nz / nl
				if nx * dx + ny * dy + nz * dz > 0 then
					nx, ny, nz = -nx, -ny, -nz
				end
			end
			local hdist = math.sqrt((hp.x - from.x) ^ 2 + (hp.y - from.y) ^ 2 + (hp.z - from.z) ^ 2)
			return { pos = { x = hp.x, y = hp.y, z = hp.z }, normal = { x = nx, y = ny, z = nz }, dist = hdist }
		end
	elseif System ~= nil and System.RayTraceCheck ~= nil then
		local ok, clear = pcall(function() return System.RayTraceCheck(from, to, skip1, skipEntId) end)
		if ok and clear == false then
			return {
				pos = { x = from.x + dx * 0.5, y = from.y + dy * 0.5, z = from.z + dz * 0.5 },
				normal = { x = -dx / len, y = -dy / len, z = -dz / len },
				dist = len * 0.5,
			}
		end
	end
	return nil
end

-- Push an anchor point (such as a wall-mounted torch/lantern sconce or candidate waypoint)
-- outward from nearby walls/obstacles so orbits and perches stay in open air.
function M.BflyWallStandoff(x, y, z, radius, skipEntId)
	local r = radius or 0.48
	local ox, oy = x, y
	local dirs = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } }
	for i = 1, 4 do
		local vx, vy = dirs[i][1], dirs[i][2]
		local hit = M.BflyRayHit({ x = ox, y = oy, z = z }, { x = ox + vx * r, y = oy + vy * r, z = z }, skipEntId)
		if hit ~= nil and hit.dist < r then
			local push = (r - hit.dist) + 0.04
			ox = ox + hit.normal.x * push
			oy = oy + hit.normal.y * push
		end
	end
	return ox, oy
end

-- True when `p` is inside an interior volume (`XGenAIModule.IsPointInAreaWithLabel(p, "interior")`
-- with `System.IsPointIndoors` fallback when XGenAI area labels are unavailable).
function M.BflyPointIndoors(p)
	local v = M.Indoors(p)
	if v ~= nil then return v == true end
	if System ~= nil and System.IsPointIndoors ~= nil then
		local ok, s = pcall(function() return System.IsPointIndoors(p) end)
		if ok then return s == true or s == 1 end
	end
	return false
end

-- True when Henry is outdoors OR standing under an open roof eave, porch, Kuttenberg street arcade,
-- or gatehouse archway within 4.8 m of open sky (so walking right up to inspect a wall-mounted
-- lantern or wall torch under an overhanging eave never despawns active moths!).
function M.BflyPlayerNearOpenAir(pp, me)
	if pp == nil then return false end
	if not M.BflyPointIndoors(pp) then return true end
	local now = M.Now()
	local c = M.bflyOpenAirCache
	if c ~= nil and now < c.untilAt then
		local dx, dy, dz = pp.x - c.x, pp.y - c.y, pp.z - c.z
		if dx * dx + dy * dy + dz * dz < 0.42 then
			return c.val
		end
	end
	local skipId = me and me.id or nil
	local chest = { x = pp.x, y = pp.y, z = pp.z + 1.25 }
	local radii = { 2.2, 4.6 }
	local res = false
	for ri = 1, #radii do
		local r = radii[ri]
		for a = 0, 7 do
			local ang = a * 0.7853981633974483
			local probe = { x = pp.x + math.cos(ang) * r, y = pp.y + math.sin(ang) * r, z = pp.z + 1.25 }
			if not M.BflyPointIndoors(probe) and M.BflyRayHit(chest, probe, skipId) == nil then
				res = true
				break
			end
		end
		if res then break end
	end
	M.bflyOpenAirCache = { x = pp.x, y = pp.y, z = pp.z, untilAt = now + 0.45, val = res }
	return res
end

-- Check whether a butterfly/moth at `fromPos` can reach `targetPos` either directly or by
-- arcing cleanly over a low fence/hedge/cart (+1.65 m apex), rejecting tall solid walls.
-- For light targets (`targetPos.isLight`), a ray touching the lantern's own small glass/wood
-- housing within 0.36 m of `targetPos` counts as clear line-of-sight to the lantern.
function M.BflyCanReachTarget(fromPos, targetPos, skipEntId)
	if fromPos == nil or targetPos == nil then return false end
	local endPt = { x = targetPos.x, y = targetPos.y, z = targetPos.z + 0.08 }
	local function clearToTarget(a, b)
		local hit = M.BflyRayHit(a, b, skipEntId)
		if hit == nil then return true end
		if targetPos.isLight then
			local dEnd = math.sqrt((hit.pos.x - b.x) ^ 2 + (hit.pos.y - b.y) ^ 2 + (hit.pos.z - b.z) ^ 2)
			if dEnd <= 0.36 and hit.dist > 0.25 then return true end
		end
		return false
	end
	if clearToTarget(fromPos, endPt) then
		return true
	end
	local highMid = {
		x = 0.5 * (fromPos.x + endPt.x),
		y = 0.5 * (fromPos.y + endPt.y),
		z = math.max(fromPos.z, endPt.z) + 1.65,
	}
	if not M.BflyPointIndoors(highMid)
		and M.BflyRayHit(fromPos, highMid, skipEntId) == nil
		and clearToTarget(highMid, endPt) then
		return true
	end
	return false
end

-- Continuous per-tick collision sweep + tangential wall-sliding for all moving butterflies & moths.
-- Ensures no flight, orbit, cruise, or approach step ever passes through a wall, fence, tree, roof, or hill.
function M.BflySafeStepMove(b, targetPos)
	local cur = b.pos
	local dx, dy, dz = targetPos.x - cur.x, targetPos.y - cur.y, targetPos.z - cur.z
	local stepLen = math.sqrt(dx * dx + dy * dy + dz * dz)
	local skipId = (b.anchor and b.anchor.ent and b.anchor.ent.id) or nil
	local margin = M.bflyWallMargin or 0.24
	local blocked, blockNormal = false, nil
	local finalPos = { x = targetPos.x, y = targetPos.y, z = targetPos.z }

	if stepLen > 1e-4 then
		local ux, uy, uz = dx / stepLen, dy / stepLen, dz / stepLen
		local probe = {
			x = cur.x + ux * (stepLen + margin),
			y = cur.y + uy * (stepLen + margin),
			z = cur.z + uz * (stepLen + margin),
		}
		local hit = M.BflyRayHit(cur, probe, skipId)
		if hit ~= nil then
			blocked = true
			blockNormal = hit.normal
			local nx, ny, nz = blockNormal.x, blockNormal.y, blockNormal.z
			local vn = dx * nx + dy * ny + dz * nz
			local sx = dx - vn * nx
			local sy = dy - vn * ny
			local sz = dz - vn * nz
			local cand = {
				x = cur.x + sx * 0.85 + nx * 0.04,
				y = cur.y + sy * 0.85 + ny * 0.04,
				z = cur.z + sz * 0.85 + nz * 0.04,
			}
			local relN = (cand.x - hit.pos.x) * nx + (cand.y - hit.pos.y) * ny + (cand.z - hit.pos.z) * nz
			if relN < margin * 0.90 then
				local push = (margin * 0.90) - relN
				cand.x = cand.x + nx * push
				cand.y = cand.y + ny * push
				cand.z = cand.z + nz * push
			end
			local sdx, sdy, sdz = cand.x - cur.x, cand.y - cur.y, cand.z - cur.z
			local slen = math.sqrt(sdx * sdx + sdy * sdy + sdz * sdz)
			if slen > 1e-4 then
				local checkProbe = {
					x = cur.x + (sdx / slen) * (slen + margin * 0.75),
					y = cur.y + (sdy / slen) * (slen + margin * 0.75),
					z = cur.z + (sdz / slen) * (slen + margin * 0.75),
				}
				if M.BflyRayHit(cur, checkProbe, skipId) == nil then
					finalPos = cand
				else
					local nudge = { x = cur.x + nx * 0.03, y = cur.y + ny * 0.03, z = cur.z + nz * 0.02 }
					if M.BflyRayHit(cur, nudge, skipId) == nil then
						finalPos = nudge
					else
						finalPos = { x = cur.x, y = cur.y, z = cur.z }
					end
				end
			else
				finalPos = { x = cur.x, y = cur.y, z = cur.z }
			end
		end
	end

	-- Vertical terrain/floor & overhang/roof clearance guard
	b.stepCount = (b.stepCount or 0) + 1
	if dz < -0.01 or (b.stepCount % 6 == 0) then
		local floorHit = M.BflyRayHit(
			{ x = finalPos.x, y = finalPos.y, z = finalPos.z + 0.15 },
			{ x = finalPos.x, y = finalPos.y, z = finalPos.z - 0.28 },
			skipId
		)
		if floorHit ~= nil and finalPos.z < floorHit.pos.z + 0.22 then
			finalPos.z = floorHit.pos.z + 0.22
		end
	end
	if dz > 0.01 or (b.stepCount % 8 == 3) then
		local roofHit = M.BflyRayHit(
			{ x = finalPos.x, y = finalPos.y, z = finalPos.z - 0.05 },
			{ x = finalPos.x, y = finalPos.y, z = finalPos.z + 0.24 },
			skipId
		)
		if roofHit ~= nil and finalPos.z > roofHit.pos.z - 0.20 then
			finalPos.z = roofHit.pos.z - 0.20
		end
	end

	local mdx, mdy = finalPos.x - cur.x, finalPos.y - cur.y
	local mdl = math.sqrt(mdx * mdx + mdy * mdy)
	if mdl > 1e-4 then
		b.dir = { x = mdx / mdl, y = mdy / mdl, z = 0 }
	elseif blocked and blockNormal ~= nil then
		local hl = math.sqrt(blockNormal.x * blockNormal.x + blockNormal.y * blockNormal.y)
		if hl > 1e-4 then b.dir = { x = blockNormal.x / hl, y = blockNormal.y / hl, z = 0 } end
	end

	b.pos = finalPos
	pcall(function()
		b.ent:SetWorldPos(b.pos)
		if b.ent.SetDirectionVector ~= nil then b.ent:SetDirectionVector(b.dir) end
	end)
	return blocked, blockNormal
end

function M.BflyRandRange(lo, hi)
	if hi <= lo then return lo end
	return lo + math.random() * (hi - lo)
end

-- Zero-mean multi-frequency vertical undulation so moths average eye height (~1.62 m)
-- while climbing and dipping naturally by ~ +/- 0.55 m.
function M.BflyMothVerticalOffset(now, phase)
	return 0.33 * math.sin(now * 1.65 + phase)
		+ 0.19 * math.sin(now * 3.25 + phase * 2.1)
		+ 0.08 * math.sin(now * 6.10 + phase * 0.7)
end

function M.BflyPickFingerHoldSec(b)
	local bonus = (b and b.spec and b.spec.bold) and 2.0 or 0.0
	return M.BflyRandRange(M.bflyFingerMinSec + bonus * 0.6, M.bflyFingerMaxSec + bonus)
end

-- Note on `spanMm`: `bfly_day.skin` quad width is 55.0 mm, and after the 2% UV mipmap gutter +
-- 0.92 alpha-test cutout margin, the opaque wingtip-to-wingtip span is `0.89 * spanMm`.
-- Values below are calibrated against KCD2's `male.chr` 92.6 mm index finger so rendered opaque
-- wingspans match real Central Bohemian adults (e.g. Peacock 62 mm, Swallowtail 82 mm, Common Blue 35 mm).
M.bflySpecies = {
	peacock = {
		cdf = "Objects/characters/animals/moonshine_butterfly/moonshine_peacock.cdf",
		spanMm = 70.0, kind = "butterfly", glide = true, perchClip = "bfly_perch_bask", bold = true,
	},
	red_admiral = {
		cdf = "Objects/characters/animals/moonshine_butterfly/moonshine_red_admiral.cdf",
		spanMm = 72.0, kind = "butterfly", glide = true, perchClip = "bfly_perch_bask", bold = true,
	},
	small_tortoiseshell = {
		cdf = "Objects/characters/animals/moonshine_butterfly/moonshine_small_tortoiseshell.cdf",
		spanMm = 60.0, kind = "butterfly", glide = false, perchClip = "bfly_perch_bask", bold = true,
	},
	swallowtail = {
		cdf = "Objects/characters/animals/moonshine_butterfly/moonshine_swallowtail.cdf",
		spanMm = 92.0, kind = "butterfly", glide = true, perchClip = "bfly_perch_bask", bold = false,
	},
	brimstone = {
		cdf = "Objects/characters/animals/moonshine_butterfly/moonshine_brimstone.cdf",
		spanMm = 68.0, kind = "butterfly", glide = false, perchClip = "bfly_perch_bask", bold = false,
	},
	common_blue = {
		cdf = "Objects/characters/animals/moonshine_butterfly/moonshine_common_blue.cdf",
		spanMm = 42.0, kind = "butterfly", glide = false, perchClip = "bfly_perch_bask", bold = false,
	},
	large_white = {
		cdf = "Objects/characters/animals/moonshine_butterfly/moonshine_large_white.cdf",
		spanMm = 72.0, kind = "butterfly", glide = false, perchClip = "bfly_perch_bask", bold = false,
	},
	six_spot_burnet = {
		cdf = "Objects/characters/animals/moonshine_butterfly/moonshine_six_spot_burnet.cdf",
		spanMm = 44.0, kind = "moth", glide = false, perchClip = "moth_rest", bold = false, nocturnal = true,
	},
	hummingbird_hawkmoth = {
		cdf = "Objects/characters/animals/moonshine_butterfly/moonshine_hummingbird_hawkmoth.cdf",
		spanMm = 56.0, kind = "hawk", glide = false, perchClip = "hawk_hover", bold = false, nocturnal = true,
	},
	garden_tiger = {
		cdf = "Objects/characters/animals/moonshine_butterfly/moonshine_garden_tiger.cdf",
		spanMm = 78.0, kind = "moth", glide = false, perchClip = "moth_rest", bold = false, nocturnal = true,
	},
}

-- Ecological mapping from KCD2 flower/plant code (both pickable Alchemy herbs AND non-pickable
-- colorful wildflowers, clovers, field blossoms, heather, and courtyard rosebushes) to native
-- Central Bohemian daytime butterfly visitors (strictly diurnal — moths only emerge in the dark!).
M.bflyPlantVisitors = {
	C = { "peacock", "swallowtail", "red_admiral", "small_tortoiseshell" },                 -- Thistles & Burdocks
	P = { "peacock", "swallowtail", "large_white", "small_tortoiseshell" },                 -- Scarlet, White & Garden Poppies
	B = { "common_blue", "swallowtail", "peacock", "brimstone", "small_tortoiseshell" },    -- Blue Cornflower, Chicory, Forget-me-not, Bugle, Speedwell
	K = { "common_blue", "peacock", "small_tortoiseshell", "swallowtail", "brimstone" },    -- Red/White Clover, Pink Campion, Bistort, Great Burnet
	W = { "peacock", "red_admiral", "small_tortoiseshell", "common_blue", "swallowtail" },  -- Violet Wildflower Clumps, Teasel, Purple Heather
	Y = { "brimstone", "swallowtail", "large_white", "small_tortoiseshell", "common_blue" },-- Buttercup, Cowslip, Rapeseed, Mustard, Rue, Bedstraw
	G = { "swallowtail", "peacock", "red_admiral", "large_white", "common_blue" },          -- Courtyard Rosebushes & Flowering Garden Beds
	S = { "large_white", "common_blue", "swallowtail", "peacock" },                         -- Sage & Flowering Rosemary
	M = { "small_tortoiseshell", "peacock", "brimstone", "red_admiral", "large_white" },    -- Orange Marigold
	V = { "swallowtail", "peacock", "red_admiral", "large_white", "brimstone" },            -- Valerian, Meadowsweet, Ramsons, Garlic Mustard
	F = { "brimstone", "peacock", "red_admiral", "small_tortoiseshell" },                   -- Comfrey
	J = { "common_blue", "brimstone", "small_tortoiseshell", "swallowtail" },               -- St. John's Wort
	H = { "common_blue", "large_white", "small_tortoiseshell", "peacock" },                 -- Chamomile, Feverfew & White Wildflower Clumps
	D = { "peacock", "small_tortoiseshell", "brimstone", "swallowtail" },                   -- Golden Dandelion
	I = { "large_white", "common_blue", "small_tortoiseshell" },                            -- Mint
	T = { "large_white", "common_blue", "small_tortoiseshell" },                            -- Feverfew
	E = { "common_blue", "brimstone", "small_tortoiseshell" },                              -- Eyebright
	N = { "peacock", "red_admiral", "small_tortoiseshell" },                                -- Nettle (larval host — lowest priority)
}

M.bflySeq = M.bflySeq or 0
M.bflyActive = M.bflyActive or {}
M.bflyEntities = M.bflyEntities or {}
M.bflyGridLevel = M.bflyGridLevel or nil
M.bflyGrid = M.bflyGrid or {}
M.bflyTickRunning = false
M.bflyTickGen = M.bflyTickGen or 0
M.bflyTickAt = M.bflyTickAt or 0
M.bflyHandMode = false
M.bflyHandStartedAt = 0
M.bflyHandButterfly = nil
M.bflyPromptEnt = nil
M.bflyPromptName = ""
M.bflyPromptTarget = nil
M.bflyFingerShadowEnt = nil
M.bflyFingerShadowName = ""
M.bflyFingerShadowRad = 0
M.bflySwarmSpot = nil
M.bflySwarmName = ""
M.bflySwarmSlot = nil
M.bflyLastPlayerPos = nil
M.bflyLastPlayerAt = 0
M.bflyPlayerSpeed = 0

local function bflyTimer(ms, fn)
	Script.SetTimer(ms, function()
		pcall(fn)
	end)
end

-- Clear world shadow-map casting on any butterfly/moth entity.
-- CRITICAL KCD2 `WHGame.dll` (`0x37cc5dc` `CScriptBind_Entity::RenderShadow`) TRAP:
-- Calling 1-arg `ent:RenderShadow(false)` leaves `iSlot = -1` (`ecx = esi + 1 = 0`), which takes
-- the `orq $0x40000008` branch and FORCES `ERF_CASTSHADOWMAPS | ERF_HAS_CASTSHADOWMAPS` ON!
-- Always clear `ENTITY_FLAG_CASTSHADOW` (`2`) AND pass 2-arg `ent:RenderShadow(false, 0)` (`iSlot = 0`
-- -> `andq $-9`, clearing `ERF_CASTSHADOWMAPS` on `IEntityRenderProxy`), plus `MTL_FLAG_NOSHADOW` (`0x20`) in `.mtl`.
function M.BflyDisableWorldShadows(ent)
	if ent == nil then return end
	pcall(function()
		if ent.SetFlags ~= nil then
			ent:SetFlags(rawget(_G, "ENTITY_FLAG_CASTSHADOW") or 2, 2)
		end
		if ent.RenderShadow ~= nil then
			ent:RenderShadow(false, 0)
		end
	end)
end

function M.BflyRemoveEntity(entOrName)
	if entOrName == nil then return end
	pcall(function()
		local e = type(entOrName) == "string" and System.GetEntityByName(entOrName) or entOrName
		if e ~= nil then
			if e.SetAvailable ~= nil then pcall(function() e:SetAvailable(false) end) end
			if e.Hide ~= nil then pcall(function() e:Hide(1) end) end
			if e.id ~= nil then System.RemoveEntity(e.id) end
		end
	end)
end

-- ============================================================================
-- Shared Ambient Wildlife Pool (`Moonshine.ambientMaxEntities = 5`)
-- Caps total active ambient creatures (butterflies, moths, and future additions
-- like frogs or grass snakes) and smoothly fades out + removes the furthest
-- creatures from the player whenever the limit is exceeded.
-- ============================================================================

function M.AmbientEntityLive(rec)
	if rec == nil or rec.ent == nil then return false end
	local live = nil
	pcall(function()
		if rec.ent.id ~= nil and System.GetEntity ~= nil then
			live = System.GetEntity(rec.ent.id)
		end
		if live == nil and rec.name ~= nil and rec.name ~= "" and System.GetEntityByName ~= nil then
			live = System.GetEntityByName(rec.name)
		end
	end)
	return live == rec.ent
end

function M.AmbientActiveCount()
	local active, total = 0, 0
	for i = 1, #(M.ambientPool or {}) do
		local r = M.ambientPool[i]
		if M.AmbientEntityLive(r) then
			total = total + 1
			if not r.fadingOut then active = active + 1 end
		end
	end
	return active, total
end

-- Number of non-fading, unprotected butterflies/moths currently in `M.ambientPool`.
-- Higher-priority wildlife (dragonflies, frogs, salamanders, snakes, lizards, hedgehogs,
-- squirrels, glow-worms) may reclaim these slots when their habitat conditions are met.
function M.AmbientEvictableButterflyCount()
	local n = 0
	for i = 1, #(M.ambientPool or {}) do
		local r = M.ambientPool[i]
		if r ~= nil and r.isBfly and not r.fadingOut and M.AmbientEntityLive(r) then
			local prot = (r == M.bflyHandButterfly) or (r.isProtected ~= nil and r.isProtected(r) == true)
			if not prot then n = n + 1 end
		end
	end
	return n
end

function M.StartAmbientFadeOut(rec, now, dur)
	if rec == nil or rec.fadingOut then return false end
	rec.fadingOut = true
	rec.fadeT0 = now or M.Now()
	rec.fadeDur = dur or M.ambientFadeOutSec or 0.45
	rec.fadeAlpha = 1.0
	if rec.ent ~= nil and rec.ent.CloneMaterial ~= nil then
		pcall(function() rec.ent:CloneMaterial(0) end)
	end
	return true
end

function M.StepAmbientFadeOut(rec, now)
	if rec == nil or rec.ent == nil then return false end
	local dur = math.max(0.05, rec.fadeDur or M.ambientFadeOutSec or 0.45)
	local u = math.min(1.0, math.max(0.0, ((now or M.Now()) - (rec.fadeT0 or 0)) / dur))
	local alpha = 1.0 - u
	rec.fadeAlpha = alpha
	if u >= 1.0 then
		if M.BflyClearWindSensor ~= nil then M.BflyClearWindSensor(rec) end
		M.BflyRemoveEntity(rec.ent)
		if rec.name ~= nil then M.bflyEntities[rec.name] = nil end
		rec.ent = nil
		if rec.onFadeDone ~= nil then pcall(rec.onFadeDone, rec) end
		return false
	end
	local baseScale = rec.scale or 1.0
	local curScale = baseScale * math.max(0.05, alpha ^ 0.55)
	pcall(function()
		if rec.ent.SetMaterialFloat ~= nil then
			local aTest = 0.32 + u * 0.67
			rec.ent:SetMaterialFloat(0, 0, "opacity", alpha)
			rec.ent:SetMaterialFloat(0, 1, "opacity", alpha)
			rec.ent:SetMaterialFloat(0, 0, "alpha", aTest)
			rec.ent:SetMaterialFloat(0, 1, "alpha", aTest)
		end
		if rec.ent.SetScale ~= nil then
			rec.ent:SetScale(curScale)
		end
	end)
	return true
end

function M.EnforceAmbientEntityLimit(pp, now, customMax)
	local cap = customMax or M.ambientMaxEntities or 5
	if cap < 1 then cap = 1 end
	local me = M.Player()
	local refPos = pp or (me and me.GetWorldPos and me:GetWorldPos()) or { x = 0, y = 0, z = 0 }
	local tNow = now or M.Now()

	local kept = {}
	local activeList = {}
	for i = 1, #(M.ambientPool or {}) do
		local r = M.ambientPool[i]
		if M.AmbientEntityLive(r) then
			if r.pos == nil and r.ent.GetWorldPos ~= nil then
				pcall(function() r.pos = r.ent:GetWorldPos() end)
			end
			kept[#kept + 1] = r
			if not r.fadingOut then
				activeList[#activeList + 1] = r
			end
		end
	end
	M.ambientPool = kept

	local excess = #activeList - cap
	if excess <= 0 then return 0 end

	local evictable = {}
	for i = 1, #activeList do
		local r = activeList[i]
		local prot = (r == M.bflyHandButterfly) or (r.isProtected ~= nil and r.isProtected(r) == true)
		if not prot then
			local rp = r.pos or refPos
			local d2 = (rp.x - refPos.x) ^ 2 + (rp.y - refPos.y) ^ 2 + ((rp.z - refPos.z) * 0.5) ^ 2
			-- Butterflies and moths have the lowest priority (`prio = 0`) so dragonflies, frogs,
			-- salamanders, snakes, lizards, hedgehogs, squirrels, and glow-worms (`prio = 1`)
			-- are preserved whenever the 5-entity ambient cap is exceeded.
			local prio = r.isBfly and 0 or 1
			evictable[#evictable + 1] = { rec = r, d2 = d2, prio = prio }
		end
	end
	table.sort(evictable, function(a, b)
		if a.prio ~= b.prio then return a.prio < b.prio end
		if math.abs(a.d2 - b.d2) > 0.01 then return a.d2 > b.d2 end
		return (a.rec.id or 0) < (b.rec.id or 0)
	end)

	local faded = 0
	for i = 1, math.min(excess, #evictable) do
		if M.StartAmbientFadeOut(evictable[i].rec, tNow, M.ambientFadeOutSec) then
			faded = faded + 1
		end
	end
	return faded
end

function M.RegisterAmbientEntity(rec, pp, now)
	if rec == nil or rec.ent == nil then return nil end
	M.ambientPool = M.ambientPool or {}
	if rec.scale == nil then
		rec.scale = 1.0
		pcall(function()
			if rec.ent.GetScale ~= nil then
				local gs = tonumber(rec.ent:GetScale())
				if gs ~= nil and gs > 0 then rec.scale = gs end
			end
		end)
	end
	if rec.pos == nil and rec.ent.GetWorldPos ~= nil then
		pcall(function() rec.pos = rec.ent:GetWorldPos() end)
	end
	rec.spawnedAt = rec.spawnedAt or now or M.Now()
	for i = 1, #M.ambientPool do
		if M.ambientPool[i] == rec or M.ambientPool[i].ent == rec.ent then
			M.EnforceAmbientEntityLimit(pp, now)
			return rec
		end
	end
	M.ambientPool[#M.ambientPool + 1] = rec
	M.EnforceAmbientEntityLimit(pp, now)
	M.BflyEnsureFastTick()
	return rec
end

function M.StepAmbientPool(pp, now)
	if type(M.ambientPool) ~= "table" or #M.ambientPool == 0 then return end
	local kept = {}
	for i = 1, #M.ambientPool do
		local r = M.ambientPool[i]
		if M.AmbientEntityLive(r) then
			if r.pos == nil or (not r.isBfly and r.ent.GetWorldPos ~= nil) then
				pcall(function() r.pos = r.ent:GetWorldPos() end)
			end
			if r.fadingOut then
				-- Butterfly/moth entries step their own fade in BflyStepOne; step external wildlife (frogs/snakes) here!
				if not r.isBfly then
					if M.StepAmbientFadeOut(r, now) then kept[#kept + 1] = r end
				else
					kept[#kept + 1] = r
				end
			else
				kept[#kept + 1] = r
			end
		end
	end
	M.ambientPool = kept
	M.EnforceAmbientEntityLimit(pp, now)
end

function M.BflySetHandMap(on)
	if not M.typingLoaded then return end
	if on then
		local me = M.Player()
		if me ~= nil and me.id ~= nil and ActionMapManager ~= nil and ActionMapManager.SetActionListener ~= nil then
			pcall(function() ActionMapManager.SetActionListener(M.bflyHandMap, me.id) end)
		end
		M.TypingMap(M.bflyHandMap, true)
	else
		M.TypingMap(M.bflyHandMap, false)
	end
end

function M.BflyClearPrompt()
	if M.bflyPromptEnt ~= nil or M.bflyPromptName ~= "" then
		M.BflyRemoveEntity(M.bflyPromptEnt)
		if M.bflyPromptName ~= "" then M.BflyRemoveEntity(M.bflyPromptName) end
	end
	M.bflyPromptEnt = nil
	M.bflyPromptName = ""
	M.bflyPromptTarget = nil
end

function M.BflyClearFingerShadow()
	if M.bflyFingerShadowEnt ~= nil or (M.bflyFingerShadowName ~= nil and M.bflyFingerShadowName ~= "") then
		M.BflyRemoveEntity(M.bflyFingerShadowEnt)
		if M.bflyFingerShadowName ~= nil and M.bflyFingerShadowName ~= "" then
			M.BflyRemoveEntity(M.bflyFingerShadowName)
			M.bflyEntities[M.bflyFingerShadowName] = nil
		end
	end
	M.bflyFingerShadowEnt = nil
	M.bflyFingerShadowName = ""
	M.bflyFingerShadowRad = 0
	M.bflyFingerShadowMult = 0
end

local function deepCopyLightProps(t)
	if type(t) ~= "table" then return t end
	local out = {}
	for k, v in pairs(t) do
		out[k] = deepCopyLightProps(v)
	end
	return out
end

-- Render a soft, diffuse, feathered warm contact-shadow blob directly onto Henry's dorsal finger
-- skin/glove underneath a landed butterfly using a localized subtractive deferred `Light`
-- (`Options.bAmbient = false`, `fDiffuseMultiplier < 0`) positioned at `fpos.z + 5.3 mm` (above the
-- upward-facing dorsal skin `N·L > 0` and below the butterfly's cambered upper wings `N·L <= 0`,
-- so neither the butterfly's dorsal wings nor the finger's underside are darkened).
-- Active ONLY during finger touchdown / perch — never in the world otherwise.
function M.BflyUpdateFingerShadow(b, fpos, faxis, now, strength)
	local s = math.max(0.0, math.min(1.0, tonumber(strength) or 1.0))
	if b == nil or fpos == nil or s <= 0.02 then
		M.BflyClearFingerShadow()
		return
	end

	local fx, fy = 0.0, 1.0
	if faxis ~= nil then
		local fl = math.sqrt((faxis.x or 0) ^ 2 + (faxis.y or 0) ^ 2)
		if fl > 1e-4 then fx, fy = faxis.x / fl, faxis.y / fl end
	end
	local shPos = {
		x = fpos.x - fx * 0.004,
		y = fpos.y - fy * 0.004,
		z = fpos.z + 0.0053,
	}
	local baseR = 0.048 * math.sqrt(math.max(0.5, b.scale or 1.0))
	local baskPulse = (s >= 0.98) and (1.0 + 0.05 * math.sin((now or 0) * 1.85)) or 1.0
	local targetR = math.max(0.018, baseR * (0.45 + 0.55 * s) * baskPulse)
	local hour = M.BflyWorldHour()
	local elev = math.sin(math.max(0.0, math.min(1.0, (hour - 6.0) / 14.0)) * math.pi)
	local sunFactor = math.max(0.18, elev ^ 1.75)
	local negMult = -0.0044 * s * sunFactor

	local live = nil
	if M.bflyFingerShadowEnt ~= nil then
		pcall(function()
			if M.bflyFingerShadowEnt.id ~= nil and System.GetEntity ~= nil then
				live = System.GetEntity(M.bflyFingerShadowEnt.id)
			elseif M.bflyFingerShadowName ~= "" and System.GetEntityByName ~= nil then
				live = System.GetEntityByName(M.bflyFingerShadowName)
			end
		end)
	end

	if live ~= M.bflyFingerShadowEnt
		or M.bflyFingerShadowEnt == nil
		or math.abs(negMult - (M.bflyFingerShadowMult or 0)) > 0.0006 then
		M.BflyClearFingerShadow()
		local baseLight = rawget(_G, "Light")
		local props = (type(baseLight) == "table" and type(baseLight.Properties) == "table")
			and deepCopyLightProps(baseLight.Properties)
			or {
				bActive = true,
				Radius = targetR,
				fAttenuationBulbSize = targetR * 0.86,
				Color = {},
				Options = {},
				Projector = {},
				Shadows = {},
				Shape = {},
				Style = {},
			}
		props.bActive = true
		props.Radius = targetR
		props.fAttenuationBulbSize = targetR * 0.86
		props.Color = props.Color or {}
		-- Subtract less red than green/blue so human skin retains warm subsurface scatter in shadow
		props.Color.clrDiffuse = { x = 0.65, y = 0.89, z = 1.00 }
		props.Color.fDiffuseMultiplier = negMult
		props.Color.fSpecularMultiplier = 0
		props.Options = props.Options or {}
		props.Options.bAmbient = false
		props.Options.bFakeLight = false
		props.Shadows = props.Shadows or {}
		props.Shadows.nCastShadows = 0

		M.bflySeq = (M.bflySeq or 0) + 1
		local snm = "mn_bfly_fshadow_" .. tostring(M.bflySeq)
		local ok, sh = pcall(System.SpawnEntity, {
			class = "Light",
			name = snm,
			position = shPos,
			properties = props,
		})
		if ok and sh ~= nil then
			M.bflyFingerShadowEnt = sh
			M.bflyFingerShadowName = snm
			M.bflyFingerShadowRad = targetR
			M.bflyFingerShadowMult = negMult
			M.bflyEntities[snm] = true
			pcall(function() if sh.OnPropertyChange ~= nil then sh:OnPropertyChange() end end)
		end
		return
	end

	pcall(function() M.bflyFingerShadowEnt:SetWorldPos(shPos) end)
end

function M.BflyStopHandPose(blendSec)
	local me = M.Player()
	if me ~= nil and me.StopAnimation ~= nil then
		pcall(function() me:StopAnimation(0, M.bflyHandLayer, blendSec or 0.35) end)
	end
end

function M.CleanupAllButterflies(why)
	M.bflyTickRunning = false
	M.bflyTickGen = (M.bflyTickGen or 0) + 1
	M.bflyTickAt = 0
	if M.bflyHandMode then
		M.bflyHandMode = false
		M.BflySetHandMap(false)
		M.BflyStopHandPose()
	end
	M.bflyHandButterfly = nil
	M.bflyCachedLights = {}
	M.bflyLightScanAt = 0
	M.bflyLightScanOrigin = nil
	M.bflyStaticLightAnchorCache = {}
	M.bflyStaticLightAnchorCount = 0
	M.bflyOpenAirCache = nil
	M.bflyDynFlowers = {}
	M.bflyDynFlowerScanAt = 0
	M.BflyClearFingerShadow()
	M.BflyClearPrompt()
	if M.bflySwarmSpot ~= nil or M.bflySwarmName ~= "" then
		pcall(function()
			if M.bflySwarmSpot ~= nil and M.bflySwarmSlot ~= nil and M.bflySwarmSpot.FreeSlot ~= nil then
				M.bflySwarmSpot:FreeSlot(M.bflySwarmSlot)
			end
		end)
		M.BflyRemoveEntity(M.bflySwarmSpot)
		if M.bflySwarmName ~= "" then M.BflyRemoveEntity(M.bflySwarmName) end
		M.bflySwarmSpot = nil
		M.bflySwarmName = ""
		M.bflySwarmSlot = nil
	end
	local keptPool = {}
	for _, r in ipairs(M.ambientPool or {}) do
		if r.isBfly then
			M.BflyRemoveEntity(r.ent)
			if r.name ~= nil then M.BflyRemoveEntity(r.name) end
		elseif M.AmbientEntityLive(r) then
			keptPool[#keptPool + 1] = r
		end
	end
	M.ambientPool = keptPool
	for _, b in ipairs(M.bflyActive or {}) do
		if M.BflyClearWindSensor ~= nil then M.BflyClearWindSensor(b) end
		M.BflyRemoveEntity(b.ent)
		M.BflyRemoveEntity(b.name)
	end
	M.bflyActive = {}
	for nm, _ in pairs(M.bflyEntities or {}) do
		M.BflyRemoveEntity(nm)
	end
	M.bflyEntities = {}
	if why == "world" or why == "load" or why == "reset" then
		M.cachedLevelSoul = nil
		M.cachedLevelName = nil
		M.cachedLevelMissUntil = nil
	end
	-- Sweep any saved mn_bfly_* placeholders from .whs save files once per session/load
	if not M.bflySaveSwept or why == "load" or why == "reset" then
		M.bflySaveSwept = true
		pcall(function()
			local me = M.Player()
			if me ~= nil and me.GetWorldPos ~= nil and System.GetEntitiesInSphere ~= nil then
				local pp = me:GetWorldPos()
				if pp ~= nil then
					local ents = System.GetEntitiesInSphere(pp, 60.0) or {}
					for _, e in ipairs(ents) do
						local nm = tostring(e and e.GetName and e:GetName() or "")
						if string.sub(nm, 1, 8) == "mn_bfly_" then
							M.BflyRemoveEntity(e)
						end
					end
				end
			end
		end)
	end
	for i = 1, 24 do
		M.BflyRemoveEntity("mn_bfly_ent_" .. i)
		M.BflyRemoveEntity("mn_bfly_trig_" .. i)
		M.BflyRemoveEntity("mn_bfly_fshadow_" .. i)
		M.BflyRemoveEntity("mn_bfly_wind_" .. i)
	end
end

function M.BflyCurrentLevelName(pp)
	if M.bflyForcedLevel then return M.bflyForcedLevel end
	for _, fn in ipairs({
		function() return System ~= nil and System.GetLevelName ~= nil and System.GetLevelName() end,
		function() return System ~= nil and System.GetCurrentLevelName ~= nil and System.GetCurrentLevelName() end,
		function() return Game ~= nil and Game.GetLevelName ~= nil and Game.GetLevelName() end,
		function() return CryAction ~= nil and CryAction.GetLevelName ~= nil and CryAction.GetLevelName() end,
	}) do
		local ok, raw = pcall(fn)
		if ok and type(raw) == "string" and raw ~= "" then
			local lv = string.lower(raw)
			if string.find(lv, "kutno", 1, true) then return "kutnohorsko" end
			if string.find(lv, "tros", 1, true) then return "trosecko" end
			if string.find(lv, "klast", 1, true) then return "klaster" end
		end
	end
	-- In retail KCD2 `System.GetLevelName` is nil; fall back to `M.CurrentLevel` in live game,
	-- while keeping `nil` in harness cases that leave `Engine.levelName == nil`.
	if System == nil or System.GetLevelName == nil then
		if M.CurrentLevel ~= nil then
			local ok, got = pcall(function() return M.CurrentLevel(M.Player()) end)
			if ok and type(got) == "string" and got ~= "" then return got end
		end
		return "kutnohorsko"
	end
	return nil
end

function M.BflyParseGridChunk(levelName)
	local srcTbl = rawget(_G, "MoonshineButterflyFlowers")
	if type(srcTbl) ~= "table" or M.bflyGridLevel ~= levelName then
		M.bflyGridParsing = false
		return
	end
	local raw = srcTbl[levelName]
	if type(raw) ~= "string" or raw == "" then
		M.bflyGridParsing = false
		return
	end
	local sliceT0 = M.CpuClockMs ~= nil and M.CpuClockMs() or 0.0
	local lifts = srcTbl.lifts or {}
	local exactTops = srcTbl.exactTops
	local bsz = M.bflyBucketM
	local grid = M.bflyGrid
	local len = #raw
	local pos = M.bflyGridCursor or 1
	local count = 0
	-- Time-sliced parser (`<= 11.5 ms` real QPC wall-clock per 20 ms tick in live KCD2;
	-- in the offline LuaJIT harness `Engine.seconds()` is fixed within a tick so all rows parse synchronously!).
	while pos <= len do
		local nl = string.find(raw, "\n", pos, true)
		local lineEnd = nl and (nl - 1) or len
		if lineEnd >= pos and string.byte(raw, lineEnd) == 13 then lineEnd = lineEnd - 1 end
		if lineEnd >= pos then
			local line = string.sub(raw, pos, lineEnd)
			local code, xs, ys, zs, bks = string.match(line, "^(%u)%s+([%-%d%.]+)%s+([%-%d%.]+)%s+([%-%d%.]+)%s*([%-%d%.]*)$")
			if code and xs and ys and zs then
				local x, y, z = tonumber(xs), tonumber(ys), tonumber(zs)
				local bendK = (bks ~= nil and bks ~= "") and tonumber(bks) or 0.0
				if x and y and z then
					local bx = math.floor(x / bsz)
					local by = math.floor(y / bsz)
					local key = bx * 8192 + by
					local cell = grid[key]
					if cell == nil then
						cell = {}
						grid[key] = cell
					end
					cell[#cell + 1] = {
						code = code, x = x, y = y, z = z,
						topZ = exactTops and z or nil,
						lift = lifts[code] or 0.55,
						bendK = bendK,
					}
				end
			end
		end
		pos = nl and (nl + 1) or (len + 1)
		count = count + 1
		if (count % 256 == 0) and M.CpuClockMs ~= nil and (M.CpuClockMs() - sliceT0) >= 11.5 then
			break
		end
	end
	M.bflyGridCursor = pos
	if M.CpuClockMs ~= nil and M.RecordCpuMs ~= nil then
		M.RecordCpuMs("BflyParseGridChunk", M.CpuClockMs() - sliceT0)
	end
	if pos <= len then
		M.bflyGridParsing = true
		bflyTimer(20, function() M.BflyParseGridChunk(levelName) end)
	else
		M.bflyGridParsing = false
	end
end

function M.BflyEnsureGrid(levelName)
	local srcTbl = rawget(_G, "MoonshineButterflyFlowers")
	if type(srcTbl) ~= "table" then return {} end
	if M.bflyGridLevel == levelName and (M.bflyGridParsing or next(M.bflyGrid) ~= nil) then
		return M.bflyGrid
	end
	M.bflyGrid = {}
	M.bflyGridLevel = levelName
	M.bflyGridCursor = 1
	M.bflyGridParsing = false
	local raw = srcTbl[levelName]
	if type(raw) ~= "string" or raw == "" then return M.bflyGrid end
	M.BflyParseGridChunk(levelName)
	return M.bflyGrid
end

function M.BflyRainIntensity()
	local rain = 0.0
	pcall(function()
		if EnvironmentModule ~= nil and EnvironmentModule.GetRainIntensity ~= nil then
			rain = tonumber(EnvironmentModule.GetRainIntensity()) or 0.0
		end
	end)
	return rain
end

-- Suppress all butterflies and moths whenever it is raining (`GetRainIntensity() > 0.005`;
-- in KCD2 light/moderate rain is `0.02..0.28`, so `0.35` let creatures fly in the rain!).
function M.BflyWeatherClear()
	if M.bflyForceClear then return true end
	return M.BflyRainIntensity() <= (M.bflyMaxRainIntensity or 0.005)
end

function M.BflyWorldHour()
	local h = 12.0
	pcall(function()
		if Calendar ~= nil and Calendar.GetWorldHourOfDay ~= nil then
			h = tonumber(Calendar.GetWorldHourOfDay()) or h
		elseif Entity ~= nil and Entity.GetTimeOfDayHour ~= nil then
			h = tonumber(Entity.GetTimeOfDayHour()) or h
		elseif Calendar ~= nil and Calendar.GetWorldTime ~= nil then
			h = (tonumber(Calendar.GetWorldTime()) / 3600.0) % 24.0
		end
	end)
	return h
end

-- True ONLY when it is genuinely dark outdoors (in KCD2 summer Bohemia, 17:30..20:30 and
-- 05:30..06:48 still have bright sun `GetSunColor() = 0.07..4.27`, whereas true night darkness
-- `20:51..05:03` has `GetSunColor() <= 0.007` and `Calendar.IsNightTimeOfDay() == true`).
function M.BflyIsDark(hourNow)
	local hr = (hourNow ~= nil) and hourNow or M.BflyWorldHour()
	if hourNow == nil and System ~= nil and System.GetSunColor ~= nil then
		local okS, sc = pcall(System.GetSunColor)
		if okS and type(sc) == "table" then
			local sunPeak = math.max(tonumber(sc.x) or 0, tonumber(sc.y) or 0, tonumber(sc.z) or 0)
			if sunPeak > 0.04 then
				return false
			end
		end
	end
	if hourNow == nil and Calendar ~= nil and Calendar.IsNightTimeOfDay ~= nil then
		local okN, isN = pcall(Calendar.IsNightTimeOfDay)
		if okN and (isN == true or isN == 1) then
			return true
		end
	end
	return (hr >= 20.85 or hr <= 5.05)
end

M.bflyDynFlowers = M.bflyDynFlowers or {}
M.bflyDynFlowerScanAt = 0

-- Match placed runtime flower/rosebush/garden/herb entities (courtyards, pots, bouquets, gardens,
-- or non-merged flower props) -> `(plantCode, localBloomX, localBloomY, localBloomZ)`.
M.bflyEntityFlowerPatterns = {
	{ pat = "rosa_a",            code = "G", bx = -0.076, by =  0.011, lift = 1.557 },
	{ pat = "flowergarden",      code = "G", bx =  0.000, by =  0.000, lift = 0.550 },
	{ pat = "flower_bouquet",    code = "G", bx =  0.000, by =  0.000, lift = 0.280 },
	{ pat = "wreath_flowers",    code = "G", bx =  0.000, by =  0.000, lift = 0.160 },
	{ pat = "wild_flowers_viol", code = "W", bx = -0.027, by =  0.662, lift = 0.893 },
	{ pat = "wild_flowers_whit", code = "H", bx = -0.130, by = -0.457, lift = 0.913 },
	{ pat = "centaurea",         code = "B", bx =  0.041, by =  0.015, lift = 0.587 },
	{ pat = "cichorium",         code = "B", bx =  0.050, by =  0.013, lift = 0.446 },
	{ pat = "myosotis",          code = "B", bx = -0.011, by =  0.008, lift = 0.607 },
	{ pat = "trifolium",         code = "K", bx = -0.164, by = -0.449, lift = 0.476 },
	{ pat = "lychnis",           code = "K", bx = -0.125, by =  0.140, lift = 0.404 },
	{ pat = "bistorta",          code = "K", bx =  0.132, by =  0.046, lift = 0.940 },
	{ pat = "calluna",           code = "W", bx = -0.040, by = -0.011, lift = 0.162 },
	{ pat = "ranunculus",        code = "Y", bx = -0.106, by =  0.047, lift = 0.326 },
	{ pat = "primula",           code = "Y", bx = -0.020, by = -0.015, lift = 0.271 },
	{ pat = "rapeseed",          code = "Y", bx = -0.073, by =  0.058, lift = 0.801 },
	{ pat = "mustard",           code = "Y", bx =  0.012, by =  0.000, lift = 0.595 },
	{ pat = "papaver",           code = "P", bx = -0.100, by =  0.067, lift = 0.746 },
	{ pat = "calendula",         code = "M", bx =  0.048, by =  0.130, lift = 0.773 },
	{ pat = "cirsium",           code = "C", bx = -0.035, by = -0.175, lift = 0.806 },
	{ pat = "salvia",            code = "S", bx =  0.049, by =  0.059, lift = 0.328 },
	{ pat = "chamomil",          code = "H", bx =  0.131, by =  0.092, lift = 0.657 },
	{ pat = "hypericum",         code = "J", bx =  0.029, by = -0.025, lift = 0.488 },
	{ pat = "symphytum",         code = "F", bx = -0.089, by = -0.003, lift = 0.648 },
	{ pat = "taraxacum",         code = "D", bx =  0.010, by = -0.009, lift = 0.279 },
}

local kNonFlowerClasses = {
	NPC = true, NPC_Female = true, Player = true, Dog = true, Horse = true,
	Light = true, SwitchableLight = true, AnimLight = true, ReflexLight = true, EnvironmentLight = true,
	AnimDoor = true, SmartObject = true, SchedulerHub = true, AIAnchor = true,
	ActionTrigger = true, InteractionTrigger = true, AreaBox = true, WH_TriggerArea = true, TriggerArea = true,
	AudioTriggerSpot = true, TagPoint = true, NavigationSeedPoint = true, LedgeObject = true,
	Torch = true, MoonshineTorch = true, Lamp = true, MoonshineLantern = true,
	ParticleEffect = true, Stash = true, RigidBodyEx = true, MissileWeapon = true,
}

function M.BflyInspectFlowerEntity(e)
	if e == nil or kNonFlowerClasses[e.class] or e.GetWorldPos == nil then return nil end
	local nm = e.GetName and e:GetName() or ""
	if nm == "" or nm == "HolsterItem" or string.sub(nm, 1, 8) == "mn_bfly_" or string.sub(nm, 1, 9) == "mn_wlife_" then return nil end
	local lnm = string.lower(tostring(nm))
	if string.find(lnm, "no_blossoms", 1, true)
		or string.find(lnm, "herbs_pouch", 1, true)
		or string.find(lnm, "dried", 1, true)
		or string.find(lnm, "potion", 1, true)
		or string.find(lnm, "flour", 1, true) then
		return nil
	end
	local matched = nil
	for i = 1, #M.bflyEntityFlowerPatterns do
		local rule = M.bflyEntityFlowerPatterns[i]
		if string.find(lnm, rule.pat, 1, true) then
			matched = rule
			break
		end
	end
	-- Only marshal C++ `e.Properties` when `nm` itself didn't match AND `e` is a `BasicEntity` or harness table!
	if matched == nil then
		local mdl = ""
		local rawP = (type(e) == "table") and (rawget(e, "Properties") or rawget(e, "properties")) or nil
		if type(rawP) == "table" then
			mdl = tostring(rawP.object_Model or rawP.fileModel or rawP.Model or "")
		elseif e.class == "BasicEntity" and string.find(nm, "[", 1, true) == nil then
			local props = e.Properties
			if type(props) == "table" then
				mdl = tostring(props.object_Model or props.fileModel or props.Model or "")
			end
		end
		if mdl == "" then return nil end
		local lmdl = string.lower(mdl)
		if string.find(lmdl, "no_blossoms", 1, true)
			or string.find(lmdl, "herbs_pouch", 1, true)
			or string.find(lmdl, "dried", 1, true) then
			return nil
		end
		for i = 1, #M.bflyEntityFlowerPatterns do
			local rule = M.bflyEntityFlowerPatterns[i]
			if string.find(lmdl, rule.pat, 1, true) then
				matched = rule
				break
			end
		end
		if matched == nil then return nil end
	end
	local hidden = false
	pcall(function() if e.IsHidden ~= nil and e:IsHidden() then hidden = true end end)
	if hidden then return nil end
	-- Skip items carried inside an actor's hand/inventory
	local held = false
	pcall(function()
		if e.item ~= nil and e.item.GetOwnerId ~= nil and e.item:GetOwnerId() ~= nil then held = true end
	end)
	if held then return nil end

	local ep = nil
	pcall(function() ep = e:GetWorldPos() end)
	if ep == nil then return nil end
	local sc = 1.0
	pcall(function()
		if e.GetScale ~= nil then
			local gs = tonumber(e:GetScale())
			if gs ~= nil and gs > 0.2 and gs <= 3.0 then sc = gs end
		end
	end)
	-- Rotate local bloom offset `(bx, by)` by entity's horizontal forward (+Y) & right (+X) basis
	local fx, fy = 0.0, 1.0
	pcall(function()
		if e.GetDirectionVector ~= nil then
			local dv = e:GetDirectionVector()
			if dv ~= nil then
				local dl = math.sqrt((dv.x or 0) ^ 2 + (dv.y or 0) ^ 2)
				if dl > 1e-4 then fx, fy = dv.x / dl, dv.y / dl end
			end
		end
	end)
	local rx, ry = fy, -fx
	local lbx = (matched.bx or 0.0) * sc
	local lby = (matched.by or 0.0) * sc
	local wx = ep.x + rx * lbx + fx * lby
	local wy = ep.y + ry * lbx + fy * lby
	local topZ = ep.z + matched.lift * sc
	pcall(function()
		if e.GetLocalBBox ~= nil and (matched.bx or 0.0) == 0.0 and (matched.by or 0.0) == 0.0 then
			local _, bmax = e:GetLocalBBox()
			if bmax ~= nil and type(bmax.z) == "number" and bmax.z > 0.08 and bmax.z <= 2.4 then
				topZ = ep.z + bmax.z * sc * 0.90
			end
		end
	end)
	return { code = matched.code, x = wx, y = wy, z = topZ, topZ = topZ, lift = matched.lift * sc, bendK = 0.0, isEntityFlower = true }
end

function M.BflyNearbyEntityFlowers(pp, maxR)
	if System == nil or System.GetEntitiesInSphere == nil then return {} end
	local now = M.Now()
	if now < (M.bflyDynFlowerScanAt or 0) and M.bflyDynFlowerOrigin ~= nil then
		local dx = pp.x - M.bflyDynFlowerOrigin.x
		local dy = pp.y - M.bflyDynFlowerOrigin.y
		if dx * dx + dy * dy < 36.0 then
			return M.bflyDynFlowers or {}
		end
	end
	M.bflyDynFlowerScanAt = now + 4.5
	M.bflyDynFlowerOrigin = { x = pp.x, y = pp.y, z = pp.z }
	local found = {}
	local ok, ents = pcall(function() return System.GetEntitiesInSphere(pp, maxR or M.bflySpawnMaxM) end)
	if ok and type(ents) == "table" then
		for i = 1, #ents do
			local f = M.BflyInspectFlowerEntity(ents[i])
			if f ~= nil and not M.BflyPointIndoors(f) then
				found[#found + 1] = f
			end
		end
	end
	M.bflyDynFlowers = found
	return found
end

function M.BflyNearbyFlowers(pp, minR, maxR)
	local lv = M.BflyCurrentLevelName(pp)
	local grid = M.BflyEnsureGrid(lv)
	local bsz = M.bflyBucketM
	local bx0 = math.floor(pp.x / bsz)
	local by0 = math.floor(pp.y / bsz)
	local rMax = maxR or M.bflySpawnMaxM
	local rMin2 = (minR or 0) * (minR or 0)
	local rMax2 = rMax * rMax
	local span = math.max(1, math.ceil(rMax / bsz))
	local out = {}
	for dx = -span, span do
		for dy = -span, span do
			local cell = grid[(bx0 + dx) * 8192 + (by0 + dy)]
			if cell ~= nil then
				for i = 1, #cell do
					local p = cell[i]
					local d2 = (p.x - pp.x) * (p.x - pp.x) + (p.y - pp.y) * (p.y - pp.y)
					if d2 >= rMin2 and d2 <= rMax2 and math.abs(p.z - pp.z) <= 6.5 then
						out[#out + 1] = p
					end
				end
			end
		end
	end
	-- Also merge any placed runtime flower / rosebush / courtyard garden entities in range!
	local dyn = M.BflyNearbyEntityFlowers(pp, rMax)
	for i = 1, #dyn do
		local p = dyn[i]
		local d2 = (p.x - pp.x) * (p.x - pp.x) + (p.y - pp.y) * (p.y - pp.y)
		if d2 >= rMin2 and d2 <= rMax2 and math.abs(p.z - pp.z) <= 6.5 then
			local dup = false
			for j = 1, #out do
				if (out[j].x - p.x) ^ 2 + (out[j].y - p.y) ^ 2 < 0.8 then dup = true; break end
			end
			if not dup then out[#out + 1] = p end
		end
	end
	return out
end

-- Resolve an open-air, collision-free 3D orbit anchor for any environmental light source.
-- Uses an outside-in radial probe from open sky (`not M.Indoors(probe)`) toward `ep` so:
--   1. Exterior wall torches (`torchWall*`), wall lanterns (`lampWall*`), fatwood cressets (`fatwood_*`),
--      hanging porch/arcade lanterns (`lampHanging*`), campfires, braziers, forges, and glowing night
--      windows under 1.5..4.6 m roof eaves are accepted even when `ep` sits inside a static iron/wood
--      lantern cage (`0.09..0.68 m`) or under an overhanging roof (`M.Indoors(ep) == true`),
--   2. True indoor room lights behind `>= 0.75 m` exterior building walls (`dHitToEp > 0.70 m`) are rejected,
--   3. Returned `{ x, y, z }` sits ~0.44..0.48 m outside the sconce/cage/wall in proven-clear outdoor air
--      (and never mistakes an overhead roof eave `gz > ep.z` for a low ground floor!).
function M.BflyResolveOutdoorLightAnchor(ep, skipEntId, liftLowFlame)
	if ep == nil then return nil end
	local fz = ep.z
	if liftLowFlame then
		local gz = M.Ground(ep.x, ep.y, ep.z + 0.25)
		if gz ~= nil and gz <= ep.z + 0.05 and (ep.z - gz) < 0.95 then
			local liftZ = math.min(ep.z + 0.45, gz + 1.15)
			if M.BflyRayHit(ep, { x = ep.x, y = ep.y, z = liftZ + 0.15 }, skipEntId) == nil then
				fz = liftZ
			end
		end
	end

	local bestX, bestY, bestRank = nil, nil, -1e9
	local openCageDir = {}
	local radii = { 1.8, 3.2, 4.6 }
	local dzList = { 0.0, -0.45 }
	for di = 1, #dzList do
		local dz = dzList[di]
		for ri = 1, #radii do
			local r = radii[ri]
			for a = 0, 7 do
				local ang = a * 0.7853981633974483
				local ux, uy = math.cos(ang), math.sin(ang)
				local probe = { x = ep.x + ux * r, y = ep.y + uy * r, z = fz + dz }
				if not M.BflyPointIndoors(probe) then
					local behind = { x = ep.x - ux * 0.52, y = ep.y - uy * 0.52, z = fz }
					local hit = M.BflyRayHit(probe, behind, skipEntId)
					if hit == nil then
						local sx, sy = M.BflyWallStandoff(ep.x, ep.y, fz, 0.48, skipEntId)
						return { x = sx, y = sy, z = fz }
					elseif hit.dist >= 0.45 then
						local dEp = math.sqrt((ep.x - probe.x) ^ 2 + (ep.y - probe.y) ^ 2 + (fz - probe.z) ^ 2)
						local dHitEp = math.sqrt((hit.pos.x - ep.x) ^ 2 + (hit.pos.y - ep.y) ^ 2 + (hit.pos.z - fz) ^ 2)
						if dHitEp <= 0.28 and ri == 1 and di == 1 then
							openCageDir[a] = true
						end
						if hit.dist >= dEp - 0.02 and dHitEp <= 0.60 then
							-- Ray reached `ep` through open air and hit the wall just behind `ep`
							local outX, outY = ux, uy
							local nh = math.sqrt(hit.normal.x * hit.normal.x + hit.normal.y * hit.normal.y)
							if nh > 0.35 and (hit.normal.x * ux + hit.normal.y * uy) > 0.1 then
								outX, outY = hit.normal.x / nh, hit.normal.y / nh
							end
							local rank = 2.0 - dHitEp * 0.2 - ri * 0.02
							if rank > bestRank then
								bestRank = rank
								bestX = hit.pos.x + outX * 0.48
								bestY = hit.pos.y + outY * 0.48
							end
						elseif dHitEp <= 0.70 then
							-- Ray travelled through open air from street right up to the exterior lantern cage / sconce;
							-- favor head-on outward normals so wall sconces anchor straight out into the street.
							local align = math.max(0.0, hit.normal.x * ux + hit.normal.y * uy)
							local rank = 1.0 - dHitEp + align * 0.12 - ri * 0.02 - math.abs(dz) * 0.05
							if rank > bestRank then
								bestRank = rank
								bestX = hit.pos.x + ux * 0.46
								bestY = hit.pos.y + uy * 0.46
							end
						end
					end
				end
			end
			-- Freestanding / hanging lanterns (`lampHangingLeather*`, table lanterns) have clear street air on
			-- opposite sides of their small <=0.28 m lantern housing: keep anchor centered on the glowing lantern
			-- so moths circle right around the lit panes instead of orbiting 0.6 m off to one side in shadow!
			if ri == 1 and di == 1 and not M.BflyPointIndoors(ep) then
				local oppPairs = 0
				for a = 0, 3 do
					if openCageDir[a] and openCageDir[a + 4] then oppPairs = oppPairs + 1 end
				end
				if oppPairs >= 2 then
					return { x = ep.x, y = ep.y, z = fz }
				end
			end
			if bestRank >= 1.8 then break end
		end
		if bestRank >= 1.8 then break end
	end

	if bestX ~= nil and bestY ~= nil then
		local sx, sy = M.BflyWallStandoff(bestX, bestY, fz, 0.46, skipEntId)
		return { x = sx, y = sy, z = fz }
	end
	return nil
end

function M.BflyCachedStaticLightAnchor(x, y, z, skipEntId, liftLowFlame)
	local cache = M.bflyStaticLightAnchorCache
	if type(cache) ~= "table" then
		cache = {}
		M.bflyStaticLightAnchorCache = cache
		M.bflyStaticLightAnchorCount = 0
	end
	local key = string.format("%.2f,%.2f,%.2f,%s", x, y, z, liftLowFlame and "1" or "0")
	local hit = cache[key]
	if hit ~= nil then
		if not hit.ok then return nil end
		return { x = hit.x, y = hit.y, z = hit.z }
	end
	local resolved = M.BflyResolveOutdoorLightAnchor({ x = x, y = y, z = z }, skipEntId, liftLowFlame)
	if (M.bflyStaticLightAnchorCount or 0) >= 320 then
		cache = {}
		M.bflyStaticLightAnchorCache = cache
		M.bflyStaticLightAnchorCount = 0
	end
	M.bflyStaticLightAnchorCount = (M.bflyStaticLightAnchorCount or 0) + 1
	if resolved == nil then
		cache[key] = { ok = false }
		return nil
	end
	cache[key] = { ok = true, x = resolved.x, y = resolved.y, z = resolved.z }
	return resolved
end

function M.BflyLightAccessibleOutdoors(ep, skipEntId)
	return M.BflyResolveOutdoorLightAnchor(ep, skipEntId, false) ~= nil
end

local kLightCandidateClasses = {
	Light = "light", light = "light",
	SwitchableLight = "switchablelight", switchablelight = "switchablelight",
	AnimLight = "animlight", animlight = "animlight",
	Torch = "torch", torch = "torch",
	MoonshineTorch = "moonshinetorch", moonshinetorch = "moonshinetorch",
	Lamp = "lamp", lamp = "lamp",
	MoonshineLantern = "moonshinelantern", moonshinelantern = "moonshinelantern",
	RuntimePrefabAutoPhase = "runtimeprefabautophase", runtimeprefabautophase = "runtimeprefabautophase",
	RuntimePrefab = "runtimeprefab", runtimeprefab = "runtimeprefab",
	PickableItem = "pickableitem", pickableitem = "pickableitem",
}

function M.BflyInspectLightEntity(e, me, hourNow)
	if e == nil or e.GetWorldPos == nil then return nil end
	local rawCls = e.class
	local cls = (rawCls ~= nil and kLightCandidateClasses[rawCls]) or nil
	if cls == nil and type(rawCls) == "string" then
		cls = kLightCandidateClasses[string.lower(rawCls)]
	end
	if cls == nil then
		-- Never query C++ ScriptTable `__index` (`e.bIsBurning` / `e.bLit`) on non-light CryEngine entities!
		-- Plain Lua tables in harness tests are checked via `rawget` in 0.05 us.
		if type(e) ~= "table" or (rawget(e, "bIsBurning") == nil and rawget(e, "bLit") == nil) then
			return nil
		end
	end

	local nm = tostring(e.GetName and e:GetName() or "")
	if string.sub(nm, 1, 8) == "mn_bfly_" or nm == "HolsterItem" then return nil end
	local lnm = string.lower(nm)
	cls = cls or string.lower(tostring(rawCls or ""))

	if cls == "pickableitem" then
		local rawLit = (type(e) == "table") and rawget(e, "bLit") or nil
		if rawLit == nil and not string.find(lnm, "lantern", 1, true) and not string.find(lnm, "lamp", 1, true) and not string.find(lnm, "torch", 1, true) then
			return nil
		end
		if e.bLit == nil
			and not (type(e.nLightSlot) == "number" and e.nLightSlot >= 0)
			and not (type(e.nParticleSlot) == "number" and e.nParticleSlot >= 0) then
			return nil
		end
	end
	local hidden = false
	pcall(function() if e.IsHidden ~= nil and e:IsHidden() then hidden = true end end)
	if hidden then return nil end

	-- Skip non-physical fill/darkness/UI helper lights (`NPCAuxTorchLight` duplicates held `Torch` entities;
	-- `negativ_light_*` are underground darkness volumes; `table_dice*` are tiny 0.44m board bounce helpers)
	if lnm == "playerheadlight"
		or lnm == "playerauxtorchlight"
		or lnm == "npcauxtorchlight"
		or string.find(lnm, "negativ", 1, true)
		or string.find(lnm, "underground", 1, true)
		or string.find(lnm, "beauty_", 1, true)
		or string.find(lnm, "cutscene", 1, true)
		or string.find(lnm, "char_light", 1, true)
		or string.find(lnm, "table_dice", 1, true) then
		return nil
	end

	local ep = nil
	pcall(function() ep = e:GetWorldPos() end)
	if ep == nil then return nil end

	local holder = nil
	pcall(function()
		if e.item ~= nil and e.item.GetEntityHoldingInHand ~= nil then
			holder = e.item:GetEntityHoldingInHand()
		end
	end)

	-- 1. Handheld or fixed Torch / MoonshineTorch (KCD2 sets bIsBurning=true and nParticleSlot>=0 when lit)
	if cls == "torch" or e.bIsBurning ~= nil then
		if e.bIsBurning == false then return nil end
		local fx, fy, fz = ep.x, ep.y, ep.z
		local gotSlot = false
		pcall(function()
			if type(e.nParticleSlot) == "number" and e.nParticleSlot >= 0 and e.GetSlotWorldPos ~= nil then
				local sp = e:GetSlotWorldPos(e.nParticleSlot)
				if sp ~= nil then fx, fy, fz = sp.x, sp.y, sp.z; gotSlot = true end
			elseif e.Properties ~= nil and e.Properties.sHelper ~= nil and e.GetSlotHelperPos ~= nil then
				local hp = e:GetSlotHelperPos(0, e.Properties.sHelper, false)
				if hp ~= nil then fx, fy, fz = hp.x, hp.y, hp.z; gotSlot = true end
			end
		end)
		if not gotSlot and holder ~= nil and holder.GetWorldPos ~= nil then
			local hp = holder:GetWorldPos()
			if hp ~= nil then fz = math.max(ep.z + 0.35, hp.z + M.bflyMothEyeHeight) end
		end
		if holder == nil then
			local resolved = M.BflyCachedStaticLightAnchor(fx, fy, fz, e.id, not gotSlot)
			if resolved == nil then return nil end
			fx, fy, fz = resolved.x, resolved.y, resolved.z
		end
		-- Player-held torch/lantern = 3.0; NPC-held = 1.40 (below fixed wall torches/lanterns 1.95..2.05
		-- so passing villagers never lure moths away from environmental wall sconces!)
		local prio = (me ~= nil and holder == me) and 3.0 or ((holder ~= nil) and 1.40 or 2.0)
		return {
			code = "L", x = fx, y = fy, z = fz, topZ = fz,
			isLight = true, isHeld = (holder ~= nil), priority = prio,
			ent = e, entName = nm,
		}
	end

	-- 2. Handheld or placed Lantern (MoonshineLantern, NPC Lamp / lamp_tool / lamp_leather_wearable)
	local hasLitSlot = (type(e.nLightSlot) == "number" and e.nLightSlot >= 0)
		or (type(e.nParticleSlot) == "number" and e.nParticleSlot >= 0)
	local activeLampSlot = nil
	if cls == "lamp" and e.GetSlotCount ~= nil and e.IsSlotLight ~= nil then
		pcall(function()
			local sc = tonumber(e:GetSlotCount()) or 0
			for s = 0, math.min(sc - 1, 10) do
				local isL = e:IsSlotLight(s)
				if isL == true or isL == 1 then activeLampSlot = s; break end
			end
		end)
	end
	local isItemLamp = (e.bLit == true)
		or (cls == "lamp" and (hasLitSlot or activeLampSlot ~= nil or e.GetSlotCount == nil))
		or (cls == "pickableitem" and hasLitSlot and (string.find(lnm, "lantern", 1, true) or string.find(lnm, "lamp", 1, true)))
	if isItemLamp then
		if e.bLit == false then return nil end
		local fx, fy, fz = ep.x, ep.y, ep.z
		local gotSlot = false
		pcall(function()
			local slot = (type(e.nParticleSlot) == "number" and e.nParticleSlot >= 0) and e.nParticleSlot
				or ((type(e.nLightSlot) == "number" and e.nLightSlot >= 0) and e.nLightSlot or activeLampSlot)
			if type(slot) == "number" and slot >= 0 and e.GetSlotWorldPos ~= nil then
				local sp = e:GetSlotWorldPos(slot, { x = 0, y = 0, z = 0 })
				if sp ~= nil and (sp.x ~= 0 or sp.y ~= 0 or sp.z ~= 0) then fx, fy, fz = sp.x, sp.y, sp.z; gotSlot = true end
			end
		end)
		if not gotSlot and holder ~= nil and holder.GetWorldPos ~= nil then
			local hp = holder:GetWorldPos()
			if hp ~= nil then fz = math.max(ep.z + 0.15, hp.z + 1.48) end
		end
		if holder == nil then
			local resolved = M.BflyCachedStaticLightAnchor(fx, fy, fz, e.id, not gotSlot)
			if resolved == nil then return nil end
			fx, fy, fz = resolved.x, resolved.y, resolved.z
		end
		local prio = (me ~= nil and holder == me) and 3.0 or ((holder ~= nil) and 1.40 or 2.0)
		return {
			code = "L", x = fx, y = fy, z = fz, topZ = fz,
			isLight = true, isHeld = (holder ~= nil), priority = prio,
			ent = e, entName = nm,
		}
	end

	-- Never match unlit PickableItem props (e.g. firewoodChipsSingle*)
	if cls == "pickableitem" then return nil end

	local isDuskOrNight = M.BflyIsDark(hourNow)

	-- 3. All active environmental engine lights (`Light`, `SwitchableLight`, `AnimLight`):
	--    Covers wall-mounted torches (`Standard.Light_Torch_Projector*`, `torchWallRustic_24h*`, `torchWallFancy*`),
	--    wall-mounted lanterns (`lampWallRustic*`, `lampWallFancy*`), hanging porch/arcade lanterns (`lampHanging*`),
	--    table/tavern/standing lanterns (`lampTable*`, `lampTavern*`, `lampStanding*`), pine-splint cressets (`fatwood_*`),
	--    candles & chandeliers (`candle*`, `candlestick*`, `chandelier*`), campfires/braziers/hearths (`Light_Fire*`, `fire*`),
	--    blacksmith forges (`light_forge*`, `light_hot*`), entrance/stairway lights, and glowing night windows (`window_ambient*`).
	if cls == "light" or cls == "switchablelight" or cls == "animlight" then
		if e.Properties ~= nil and e.Properties.bActive == false then return nil end
		local lx, ly, lz = ep.x, ep.y, ep.z
		if e.GetSlotCount ~= nil and e.IsSlotLight ~= nil then
			local slotLit = false
			pcall(function()
				local sc = tonumber(e:GetSlotCount()) or 0
				for s = 0, math.min(sc - 1, 12) do
					local isL = e:IsSlotLight(s)
					if isL == true or isL == 1 then
						slotLit = true
						if e.GetSlotWorldPos ~= nil then
							local sp = e:GetSlotWorldPos(s, { x = 0, y = 0, z = 0 })
							if sp ~= nil and (sp.x ~= 0 or sp.y ~= 0 or sp.z ~= 0) then
								local d2 = (sp.x - ep.x) ^ 2 + (sp.y - ep.y) ^ 2 + (sp.z - ep.z) ^ 2
								if d2 <= 6.25 then lx, ly, lz = sp.x, sp.y, sp.z end
							end
						end
						break
					end
				end
			end)
			if not slotLit then return nil end
		end

		local isExplicitFixture = string.find(lnm, "torch", 1, true) ~= nil
			or string.find(lnm, "lamp", 1, true) ~= nil
			or string.find(lnm, "lantern", 1, true) ~= nil
			or string.find(lnm, "fatwood", 1, true) ~= nil
			or string.find(lnm, "brazier", 1, true) ~= nil
			or string.find(lnm, "cresset", 1, true) ~= nil
			or string.find(lnm, "fire", 1, true) ~= nil
			or string.find(lnm, "forge", 1, true) ~= nil
			or string.find(lnm, "candle", 1, true) ~= nil
			or string.find(lnm, "chandelier", 1, true) ~= nil
			or string.find(lnm, "light_hot", 1, true) ~= nil

		local rad = tonumber(e.Properties and e.Properties.Radius) or 3.0
		if not isExplicitFixture then
			if rad < 0.85 or not isDuskOrNight then return nil end
		end

		local liftLow = string.find(lnm, "fire", 1, true) ~= nil
			or string.find(lnm, "camp", 1, true) ~= nil
			or string.find(lnm, "brazier", 1, true) ~= nil
			or string.find(lnm, "forge", 1, true) ~= nil
		local resolved = M.BflyCachedStaticLightAnchor(lx, ly, lz, e.id, liftLow)
		if resolved == nil then return nil end

		local prio = 1.65
		if isExplicitFixture then
			prio = (string.find(lnm, "projector", 1, true) ~= nil) and 1.95 or 2.05
		end
		return {
			code = "L", x = resolved.x, y = resolved.y, z = resolved.z, topZ = resolved.z,
			isLight = true, isHeld = false, priority = prio,
			ent = e, entName = nm,
		}
	end

	-- 4. RuntimePrefabAutoPhase / RuntimePrefab wall-mounted torches & braziers (e.g. `torch_runtime_prefab[staticlights/torchWallRustic*]`)
	if (cls == "runtimeprefabautophase" or cls == "runtimeprefab") and isDuskOrNight then
		if string.find(lnm, "_off", 1, true)
			or string.find(lnm, "empty", 1, true)
			or string.find(lnm, "burned", 1, true)
			or string.find(lnm, "bowl", 1, true)
			or string.find(lnm, "chimney", 1, true) then
			return nil
		end
		local isFixturePrefab = string.find(lnm, "torch", 1, true) ~= nil
			or string.find(lnm, "lamp", 1, true) ~= nil
			or string.find(lnm, "lantern", 1, true) ~= nil
			or string.find(lnm, "brazier", 1, true) ~= nil
			or string.find(lnm, "fatwood", 1, true) ~= nil
			or string.find(lnm, "cresset", 1, true) ~= nil
			or string.find(lnm, "fire", 1, true) ~= nil
		if isFixturePrefab then
			local fz = ep.z + (string.find(lnm, "torch", 1, true) and 0.22 or 0.0)
			local resolved = M.BflyCachedStaticLightAnchor(ep.x, ep.y, fz, e.id, not string.find(lnm, "torch", 1, true))
			if resolved ~= nil then
				return {
					code = "L", x = resolved.x, y = resolved.y, z = resolved.z, topZ = resolved.z,
					isLight = true, isHeld = false, priority = 1.45,
					ent = e, entName = nm,
				}
			end
		end
	end

	return nil
end

function M.BflyRefreshLightAnchor(anchor, me)
	if anchor == nil or not anchor.isLight then return false end
	if anchor.ent == nil then return true end
	local live = nil
	pcall(function()
		-- Always look up by unique entity `id` first: many KCD2 runtime lights share non-unique names
		-- like `"Standard.Light_Torch_Projector1"` or `"Standard.Light_Fire_Medium1"` across the map!
		if anchor.ent.id ~= nil and System.GetEntity ~= nil then
			live = System.GetEntity(anchor.ent.id)
		end
		if live == nil and anchor.entName ~= nil and anchor.entName ~= "" and System.GetEntityByName ~= nil then
			live = System.GetEntityByName(anchor.entName)
		end
	end)
	if live ~= anchor.ent then return false end
	local info = M.BflyInspectLightEntity(anchor.ent, me or M.Player())
	if info == nil then return false end
	anchor.x = info.x
	anchor.y = info.y
	anchor.z = info.z
	anchor.topZ = info.topZ
	anchor.isHeld = info.isHeld
	anchor.priority = info.priority
	return true
end

function M.BflyNearbyNightLights(pp, maxR)
	local out = {}
	if System.GetEntitiesInSphere == nil or pp == nil then return out end
	local r = maxR or M.bflyLightScanRadius or 30.0
	local ok, ents = pcall(function() return System.GetEntitiesInSphere(pp, r) end)
	if not ok or type(ents) ~= "table" then return out end
	local me = M.Player()
	local hr = M.BflyWorldHour()
	for _, e in ipairs(ents) do
		local info = M.BflyInspectLightEntity(e, me, hr)
		if info ~= nil and math.abs(info.z - pp.z) <= 8.0 then
			-- Deduplicate multi-light lantern/torch prefabs (e.g. Light_glow + Light_projector on the same sconce)
			local dup = false
			for j = 1, #out do
				local ex = out[j]
				local d2 = (ex.x - info.x) ^ 2 + (ex.y - info.y) ^ 2 + (ex.z - info.z) ^ 2
				if d2 < 0.90 * 0.90 then
					if (info.priority or 1) > (ex.priority or 1) then
						out[j] = info
					end
					dup = true
					break
				end
			end
			if not dup then
				out[#out + 1] = info
			end
		end
	end
	table.sort(out, function(a, b)
		local da = (a.x - pp.x) ^ 2 + (a.y - pp.y) ^ 2
		local db = (b.x - pp.x) ^ 2 + (b.y - pp.y) ^ 2
		return da < db
	end)
	return out
end

function M.BflyCountMothsAtLight(L, excludeB)
	if L == nil then return 0 end
	local crowd = 0
	for _, other in ipairs(M.bflyActive or {}) do
		if other ~= excludeB and not other.fadingOut and other.anchor and other.anchor.isLight then
			if (L.ent ~= nil and other.anchor.ent == L.ent) then
				crowd = crowd + 1
			else
				local od2 = (other.anchor.x - L.x) ^ 2 + (other.anchor.y - L.y) ^ 2 + (other.anchor.z - L.z) ^ 2
				if od2 < 1.35 * 1.35 then crowd = crowd + 1 end
			end
		end
	end
	return crowd
end

function M.BflyScoreLightForPlayer(L, pp, cam, fwd, crowdOverride)
	local crowd = (crowdOverride ~= nil) and crowdOverride or M.BflyCountMothsAtLight(L)
	local dist = math.sqrt((L.x - pp.x) ^ 2 + (L.y - pp.y) ^ 2)
	local gazeBonus = 0.0
	if cam ~= nil and fwd ~= nil then
		local dx, dy, dz = L.x - cam.x, L.y - cam.y, L.z - cam.z
		local dl = math.sqrt(dx * dx + dy * dy + dz * dz)
		if dl > 0.05 and dl <= 14.0 then
			local dot = (dx * fwd.x + dy * fwd.y + dz * fwd.z) / dl
			if dot > 0.45 then gazeBonus = dot * 3.6 end
		end
	end
	local envBonus = 0.0
	if not L.isHeld then
		envBonus = 2.6
	elseif (L.priority or 1) >= 3.0 then
		envBonus = (crowd == 0) and 3.0 or -3.5
	else
		envBonus = -1.6 -- NPC villagers' torches/belt-lamps never outrank nearby wall lights
	end
	return envBonus + gazeBonus + (L.priority or 1) * 0.75 - dist * 0.48 - crowd * 5.2, dist
end

function M.BflyPickAttractLight(b, pp, lights)
	if type(lights) ~= "table" or #lights == 0 then return nil end
	-- Spread moths across all reachable environmental & handheld light sources so fixed wall lanterns,
	-- wall torches, braziers, forges, and handheld torches all receive moths instead of crowding one torch.
	local best, bestScore = nil, -1e9
	for i = 1, #lights do
		local L = lights[i]
		local d = math.sqrt((L.x - b.pos.x) ^ 2 + (L.y - b.pos.y) ^ 2)
		local skipId = (L.ent and L.ent.id) or nil
		if d <= 28.0 and M.BflyCanReachTarget(b.pos, L, skipId) then
			local crowd = M.BflyCountMothsAtLight(L, b)
			local cap = 2
			local penalty = (crowd >= cap) and (10.0 + crowd * 4.0) or (crowd * 4.8)
			local score = (L.priority or 1) * 3.2 - d * 0.25 - penalty
			if score > bestScore then
				bestScore = score
				best = L
			end
		end
	end
	return best
end

function M.BflyPickSpeciesForPatch(patch, seed)
	if patch.isLight then return "garden_tiger" end
	local list = M.bflyPlantVisitors[patch.code] or M.bflyPlantVisitors.C
	local idx = (math.abs(math.floor(seed)) % #list) + 1
	return list[idx]
end

function M.BflyPlayClip(b, clip, speed, blend)
	if b == nil or b.ent == nil then return end
	local spd = speed or 1.0
	if b.clip == clip and math.abs((b.clipSpeed or 1.0) - spd) < 0.08 then return end
	b.clip = clip
	b.clipSpeed = spd
	pcall(function()
		b.ent:StartAnimation(0, clip, 0, blend or 0.22, spd, true)
	end)
end

function M.BflyPerchAnchor(patch)
	if patch.isLight then
		local z = patch.topZ or patch.z
		return {
			x = patch.x, y = patch.y, z = z, topZ = z,
			code = patch.code or "L", isLight = true,
			isHeld = patch.isHeld, priority = patch.priority,
			ent = patch.ent, entName = patch.entName,
		}
	end
	if patch.isAir then
		local z = patch.topZ or patch.z
		return { x = patch.x, y = patch.y, z = z, topZ = z, code = "A", isAir = true }
	end
	if patch.topZ ~= nil then
		return {
			x = patch.x, y = patch.y, z = patch.topZ, topZ = patch.topZ,
			lift = patch.lift or 0.55, bendK = patch.bendK, isEntityFlower = patch.isEntityFlower,
			code = patch.code, isLight = patch.isLight,
		}
	end
	local gz = M.Ground(patch.x, patch.y, patch.z + 0.6)
	if math.abs(gz - patch.z) > 2.2 then gz = patch.z end
	local lift = patch.lift or 0.55
	return {
		x = patch.x, y = patch.y, z = gz + lift, lift = lift, bendK = patch.bendK,
		code = patch.code, isLight = patch.isLight,
	}
end

function M.BflyClearWindSensor(b)
	if b == nil then return end
	if b.windSensor ~= nil or (b.windSensorName ~= nil and b.windSensorName ~= "") then
		M.BflyRemoveEntity(b.windSensor)
		if b.windSensorName ~= nil and b.windSensorName ~= "" then
			M.BflyRemoveEntity(b.windSensorName)
			M.bflyEntities[b.windSensorName] = nil
		end
	end
	b.windSensor = nil
	b.windSensorName = nil
	b.windSensorBorn = nil
end

-- Return KCD2's saved-world / shader animation timer (`System.GetCurrTime()` / `_time`, which feeds
-- `g_VS_AnimGenParams.z` in `Engine/Shaders.pak` `ModificatorVT.cfi`), rather than `GetCurrAsyncTime()`
-- (`M.Now()`, which counts process-boot seconds and has an unrelated phase).
function M.BflyShaderTime(fallbackNow)
	if System ~= nil and System.GetCurrTime ~= nil then
		local ok, ct = pcall(System.GetCurrTime)
		if ok and type(ct) == "number" then
			return ct
		end
	end
	local gt = rawget(_G, "_time")
	if type(gt) == "number" then
		return gt
	end
	return fallbackNow or M.Now()
end

-- Sample the live Time-of-Day / weather global wind vector (`WHGame.dll` `0x39a919c`).
-- Note: KCD2 missions set `BreezeGeneration="0"` in `CryPhysics` (`PE_PARTICLE`/`PE_ROPE`/`PE_SOFT`
-- all read `0,0,0` wind), while `C3DEngine`'s `WindGrid` is private to `PVRNUpdateSpines`.
function M.BflySampleLocalWind()
	local gwx, gwy = 0.0, 0.0
	if System ~= nil and System.GetWind ~= nil then
		pcall(function()
			local w = System.GetWind()
			if type(w) == "table" then
				gwx = tonumber(w.x) or 0.0
				gwy = tonumber(w.y) or 0.0
			end
		end)
	end
	return gwx, gwy
end

-- Compute the flower bloom's wind-bent position + exact `ModificatorVT.cfi` (`DecodeBending`)
-- sub-centimetre botanical sway (`fWaveFreq = 0.4 / (stemH + 1) + 0.2`, `sin((_time * vFreq + pos.xy * 0.125) * pi)`,
-- calibrated against 60-FPS sub-pixel stereo bursts on `wl1`: `3.6-11.6 mm` peak-to-peak at `~0.34 Hz`
-- so perched butterflies gently breathe with the wind while staying 100% planted inside the petal crown).
function M.BflyBloomSwayOffset(anchor, shaderTime, windOverride)
	if anchor == nil or anchor.isLight or anchor.isAir then
		return 0.0, 0.0, 0.0
	end
	local t = (shaderTime ~= nil) and shaderTime or M.BflyShaderTime()
	local stemH = math.max(0.14, math.min(0.95, tonumber(anchor.lift) or 0.45))
	local wx, wy = 0.0, 0.0
	if type(windOverride) == "table" then
		wx = tonumber(windOverride.x or windOverride[1]) or 0.0
		wy = tonumber(windOverride.y or windOverride[2]) or 0.0
	else
		wx, wy = M.BflySampleLocalWind()
	end
	local bk = anchor.bendK
	if type(bk) ~= "number" then
		bk = anchor.isEntityFlower and 0.0 or 0.012
	end
	if bk <= 0.0005 then
		return 0.0, 0.0, 0.0
	end

	-- Exact `ModificatorVT.cfi` `DecodeBending` phase & frequency (`sin((fTime * vFreq + vPhase) * pi)`)
	local waveFreq = 0.40 / (stemH + 1.0) + 0.20
	local phPar = ((anchor.x or 0) * 0.125 + t * waveFreq) * math.pi
	local phCross = ((anchor.y or 0) * 0.125 + t * waveFreq * 1.125) * math.pi

	local wmag = math.sqrt(wx * wx + wy * wy)
	if wmag < 0.03 then
		local calmAmp = math.min(0.0025, 0.0008 + bk * 0.04)
		local sx = calmAmp * math.sin(phPar)
		local sy = calmAmp * math.sin(phCross)
		return sx, sy, -0.50 * (sx * sx + sy * sy) / math.max(0.22, stemH)
	end

	local ux, uy = wx / wmag, wy / wmag
	local px, py = -uy, ux
	local wScale = 1.0 / (1.0 + 0.22 * wmag)
	local parAmp = math.min(0.0038, bk * wmag * 0.055)
	local crossAmp = math.min(0.0016, bk * wmag * 0.022)
	local dPar = parAmp * math.sin(phPar)
	local dCross = crossAmp * math.sin(phCross)

	local sx = math.max(-0.14, math.min(0.14, wx * wScale * bk + ux * dPar + px * dCross))
	local sy = math.max(-0.14, math.min(0.14, wy * wScale * bk + uy * dPar + py * dCross))
	local sz = -0.50 * (sx * sx + sy * sy) / math.max(0.22, stemH)
	return sx, sy, sz
end

-- Step a 2nd-order damped elastic stem state `(stemDispX, stemDispY, stemVelX, stemVelY)` driven by
-- `M.BflyShaderTime()` (`System.GetCurrTime()`) + `BflyBloomSwayOffset` so weather wind shifts settle smoothly.
function M.BflyStepBloomSway(b, anchor, now, dt)
	if anchor == nil or anchor.isLight or anchor.isAir then
		return 0.0, 0.0, 0.0
	end
	local lwx, lwy = M.BflySampleLocalWind()
	local shTime = M.BflyShaderTime(now)
	local tx, ty, _ = M.BflyBloomSwayOffset(anchor, shTime, { x = lwx, y = lwy })
	local stemH = math.max(0.14, math.min(0.95, tonumber(anchor.lift) or 0.45))
	if b == nil then
		return tx, ty, -0.50 * (tx * tx + ty * ty) / math.max(0.22, stemH)
	end
	if b.stemDispX == nil or b.stemAnchor ~= anchor then
		b.stemAnchor = anchor
		b.stemDispX, b.stemDispY = tx, ty
		b.stemVelX, b.stemVelY = 0.0, 0.0
		return tx, ty, -0.50 * (tx * tx + ty * ty) / math.max(0.22, stemH)
	end
	local h = math.min(0.06, math.max(0.005, dt or 0.02))
	local stiff = 36.0
	local damp = 9.0
	local ax = (tx - b.stemDispX) * stiff - (b.stemVelX or 0.0) * damp
	local ay = (ty - b.stemDispY) * stiff - (b.stemVelY or 0.0) * damp
	b.stemVelX = (b.stemVelX or 0.0) + ax * h
	b.stemVelY = (b.stemVelY or 0.0) + ay * h
	b.stemDispX = math.max(-0.16, math.min(0.16, b.stemDispX + b.stemVelX * h))
	b.stemDispY = math.max(-0.16, math.min(0.16, b.stemDispY + b.stemVelY * h))
	local sz = -0.50 * (b.stemDispX * b.stemDispX + b.stemDispY * b.stemDispY) / math.max(0.22, stemH)
	return b.stemDispX, b.stemDispY, sz
end

function M.BflyRandomAirWaypoint(pp, seed, fromPos, preferDir)
	local origin = fromPos or { x = pp.x, y = pp.y, z = pp.z + M.bflyMothEyeHeight }
	local bestShort = nil
	for attempt = 1, 10 do
		local ang
		if attempt == 1 and seed ~= nil then
			ang = (seed * 2.39996) % 6.28318
		elseif preferDir ~= nil and attempt <= 6 then
			local baseAng = math.atan2(preferDir.y, preferDir.x)
			ang = baseAng + M.BflyRandRange(-1.15, 1.15)
		else
			ang = M.BflyRandRange(0.0, 6.28318)
		end
		local rad = M.BflyRandRange(2.8, 9.2)
		local wx = pp.x + math.cos(ang) * rad
		local wy = pp.y + math.sin(ang) * rad
		local gz = M.Ground(wx, wy, pp.z + 2.5)
		if math.abs(gz - pp.z) > 5.0 then gz = pp.z end
		local wz = gz + M.bflyMothEyeHeight
		wx, wy = M.BflyWallStandoff(wx, wy, wz, 0.45)
		local cand = { code = "A", x = wx, y = wy, z = wz, topZ = wz, isAir = true }
		if not M.Indoors(cand) then
			local hit = M.BflyRayHit(origin, cand)
			if hit == nil then
				return cand
			elseif hit.dist > 1.5 and bestShort == nil then
				local sx = hit.pos.x + hit.normal.x * 0.48
				local sy = hit.pos.y + hit.normal.y * 0.48
				local sgz = M.Ground(sx, sy, pp.z + 2.0)
				if math.abs(sgz - pp.z) > 5.0 then sgz = pp.z end
				local sz = sgz + M.bflyMothEyeHeight
				if not M.Indoors({ x = sx, y = sy, z = sz }) and M.BflyRayHit(origin, { x = sx, y = sy, z = sz }) == nil then
					bestShort = { code = "A", x = sx, y = sy, z = sz, topZ = sz, isAir = true }
				end
			end
		end
	end
	if bestShort ~= nil then return bestShort end
	local fz = pp.z + M.bflyMothEyeHeight
	local fx, fy = M.BflyWallStandoff(pp.x, pp.y, fz, 0.45)
	return { code = "A", x = fx, y = fy, z = fz, topZ = fz, isAir = true }
end

function M.BflySpawnOne(speciesSlug, patch, now)
	local spec = M.bflySpecies[speciesSlug]
	if spec == nil then return nil end
	local anchor = M.BflyPerchAnchor(patch)
	M.bflySeq = (M.bflySeq or 0) + 1
	local nm = "mn_bfly_ent_" .. tostring(M.bflySeq)
	local scale = (spec.spanMm or 55.0) / M.bflyBaseSpanMm
	local yaw = ((M.bflySeq * 137.5) % 360.0) * math.pi / 180.0
	local fx, fy = math.cos(yaw), math.sin(yaw)
	local phase = (M.bflySeq * 1.73) % 6.28

	-- Hawkmoths hover 2.5 cm out from the flower spike; torch moths start on an eye-height orbit;
	-- free-cruising moths start at eye height (~1.62 m above ground); flower butterflies start right on
	-- the wind-bent bloom head!
	local sx, sy, sz = anchor.x, anchor.y, anchor.z
	if spec.kind == "hawk" then
		sx = anchor.x - fx * 0.025
		sy = anchor.y - fy * 0.025
		sz = anchor.z + 0.012
	elseif not anchor.isLight and not anchor.isAir then
		local bxOff, byOff, bzOff = M.BflyBloomSwayOffset(anchor, M.BflyShaderTime(now))
		sx, sy, sz = anchor.x + bxOff, anchor.y + byOff, anchor.z + bzOff
	elseif anchor.isLight then
		local placed = false
		local skipId = anchor.ent and anchor.ent.id or nil
		for k = 0, 5 do
			local angTry = (now or 0) * 2.4 + phase + k * 1.0472
			local radTry = 0.25
			local cx = anchor.x + math.cos(angTry) * radTry
			local cy = anchor.y + math.sin(angTry) * radTry
			local cz = anchor.z + 0.12 * math.sin((now or 0) * 2.8 + phase)
			local inner = {
				x = anchor.x + math.cos(angTry) * 0.16,
				y = anchor.y + math.sin(angTry) * 0.16,
				z = cz,
			}
			if M.BflyRayHit(inner, { x = cx, y = cy, z = cz }, skipId) == nil then
				sx, sy, sz = cx, cy, cz
				placed = true
				break
			end
		end
		if not placed then
			sx, sy, sz = anchor.x, anchor.y, anchor.z
		end
	elseif anchor.isAir then
		sz = anchor.z + M.BflyMothVerticalOffset(now or 0, phase)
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
	-- CryEngine ignores `scale` in the SpawnEntity table on BasicEntity; set it explicitly so
	-- wingspans match calibrated species sizes (e.g. 78 mm Garden Tiger = 1.42x, 92 mm Swallowtail = 1.67x).
	if ent.SetScale ~= nil then
		pcall(function() ent:SetScale(scale) end)
	end
	-- Butterflies and moths must NEVER cast world shadow-map shadows (finger contact shading is
	-- handled exclusively by `M.BflyUpdateFingerShadow` while landing/perched on Henry's finger).
	M.BflyDisableWorldShadows(ent)

	local initState = "perched"
	if anchor.isLight then
		initState = "orbit_light"
	elseif anchor.isAir then
		initState = "cruise_air"
	elseif spec.kind == "hawk" then
		initState = "hover_feed"
	end

	M.bflyEntities[nm] = true
	local b = {
		id = M.bflySeq,
		name = nm,
		ent = ent,
		isBfly = true,
		kind = spec.kind,
		species = speciesSlug,
		spec = spec,
		scale = scale,
		pos = { x = sx, y = sy, z = sz },
		dir = { x = fx, y = fy, z = 0 },
		anchor = anchor,
		orbitCenter = anchor.isLight and { x = anchor.x, y = anchor.y, z = anchor.z } or nil,
		cruiseFrom = anchor.isAir and { x = sx, y = sy, z = anchor.z } or nil,
		cruiseTo = anchor.isAir and M.BflyRandomAirWaypoint({ x = sx, y = sy, z = anchor.z - M.bflyMothEyeHeight }, nil, { x = sx, y = sy, z = sz }) or nil,
		cruiseT0 = now or 0,
		cruiseDur = M.BflyRandRange(3.2, 5.8),
		nextLightCheck = (now or 0) + 0.35,
		state = initState,
		stateUntil = now + (anchor.isLight and M.BflyRandRange(9.0, 18.0) or (spec.kind == "hawk" and M.BflyRandRange(3.2, 7.8) or M.BflyRandRange(3.8, 9.2))),
		phase = phase,
		clip = "",
		clipSpeed = 1.0,
		isProtected = function(r) return r == M.bflyHandButterfly end,
	}
	if b.state == "orbit_light" or b.state == "cruise_air" then
		M.BflyPlayClip(b, "bfly_flap_fast", 2.25, 0.1)
	elseif b.state == "hover_feed" then
		M.BflyPlayClip(b, "hawk_hover", 2.4, 0.1)
	else
		M.BflyPlayClip(b, spec.perchClip, 0.85 + (M.bflySeq % 4) * 0.1, 0.1)
	end
	M.bflyActive[#M.bflyActive + 1] = b
	local me = M.Player()
	local pp = me and me.GetWorldPos and me:GetWorldPos() or nil
	M.RegisterAmbientEntity(b, pp, now)
	return b
end

function M.BflyStartFlight(b, destAnchor, now, fastStartle)
	if b ~= nil then
		b.stemAnchor = nil
		b.stemDispX = nil
		b.stemDispY = nil
		if destAnchor == nil or destAnchor.isLight or destAnchor.isAir then
			M.BflyClearWindSensor(b)
		end
	end
	local p0 = { x = b.pos.x, y = b.pos.y, z = b.pos.z }
	local p3 = { x = destAnchor.x, y = destAnchor.y, z = destAnchor.z }
	if not destAnchor.isLight and not destAnchor.isAir and b.spec.kind ~= "hawk" then
		local bsx, bsy, bsz = M.BflyBloomSwayOffset(destAnchor, M.BflyShaderTime(now))
		p3.x, p3.y, p3.z = p3.x + bsx, p3.y + bsy, p3.z + bsz
	end
	if b.spec.kind == "hawk" then
		local dx, dy = p3.x - p0.x, p3.y - p0.y
		local dl = math.sqrt(dx * dx + dy * dy)
		if dl > 0.05 then
			p3.x = p3.x - (dx / dl) * 0.025
			p3.y = p3.y - (dy / dl) * 0.025
		end
		p3.z = p3.z + 0.012
	end
	local dist = math.sqrt((p3.x - p0.x) ^ 2 + (p3.y - p0.y) ^ 2 + (p3.z - p0.z) ^ 2)
	local isMoth = (b.spec.kind == "moth")
	local spd = b.spec.kind == "hawk" and 2.6 or (fastStartle and 2.1 or (isMoth and 1.55 or 1.25))
	local dur = math.max(0.85, math.min(5.5, dist / spd))
	local lift = math.min(1.15, math.max(0.32, dist * 0.24))
	-- Sideways curve offset so flight paths wind naturally across meadows
	local nx, ny = -(p3.y - p0.y), (p3.x - p0.x)
	local nl = math.sqrt(nx * nx + ny * ny)
	if nl > 1e-3 then nx, ny = nx / nl, ny / nl else nx, ny = 1, 0 end
	local bend = ((b.id % 2 == 0) and 1 or -1) * math.min(0.85, dist * 0.18)

	local midTopZ1 = math.max(p0.z, p3.z) + lift
	local midTopZ2 = math.max(p0.z, p3.z) + lift * 0.75
	if isMoth then
		local mx, my = 0.5 * (p0.x + p3.x), 0.5 * (p0.y + p3.y)
		local gz = M.Ground(mx, my, math.max(p0.z, p3.z) + 1.5)
		local eyeZ = gz + M.bflyMothEyeHeight
		midTopZ1 = math.max(midTopZ1, eyeZ + 0.22)
		midTopZ2 = math.max(midTopZ2, eyeZ + 0.12)
	end

	local skipId = (destAnchor.ent and destAnchor.ent.id) or nil
	local function evalBezierPt(c1, c2, g3, t)
		local u = 1.0 - t
		return {
			x = u * u * u * p0.x + 3 * u * u * t * c1.x + 3 * u * t * t * c2.x + t * t * t * g3.x,
			y = u * u * u * p0.y + 3 * u * u * t * c1.y + 3 * u * t * t * c2.y + t * t * t * g3.y,
			z = u * u * u * p0.z + 3 * u * u * t * c1.z + 3 * u * t * t * c2.z + t * t * t * g3.z,
		}
	end
	local function arcClear(c1, c2, g3)
		local prev = { x = p0.x, y = p0.y, z = p0.z + 0.06 }
		for step = 1, 8 do
			local tt = step / 8.0
			local nxt = evalBezierPt(c1, c2, g3, tt)
			if step == 8 then nxt.z = nxt.z + 0.08 end
			if M.BflyRayHit(prev, nxt, skipId) ~= nil then return false end
			if step >= 2 and step <= 7 then
				local lowPrev = { x = prev.x, y = prev.y, z = prev.z - 0.30 }
				local lowNxt = { x = nxt.x, y = nxt.y, z = nxt.z - 0.30 }
				if M.BflyRayHit(lowPrev, lowNxt, skipId) ~= nil then return false end
			end
			prev = nxt
		end
		return true
	end

	local chosenP1, chosenP2, chosenP3 = nil, nil, p3
	local extraLifts = { 0.0, 1.15, 2.05 }
	local bendChoices = { bend, -bend, 0.0 }
	for li = 1, #extraLifts do
		local el = extraLifts[li]
		for bi = 1, #bendChoices do
			local bd = bendChoices[bi]
			local c1 = { x = p0.x + (p3.x - p0.x) * 0.33 + nx * bd, y = p0.y + (p3.y - p0.y) * 0.33 + ny * bd, z = midTopZ1 + el }
			local c2 = { x = p0.x + (p3.x - p0.x) * 0.68 - nx * bd * 0.4, y = p0.y + (p3.y - p0.y) * 0.68 - ny * bd * 0.4, z = midTopZ2 + el }
			if (el == 0.0 or not M.Indoors(c1)) and arcClear(c1, c2, p3) then
				chosenP1, chosenP2 = c1, c2
				if el > 0.5 then dur = math.min(6.0, dur + el * 0.35) end
				break
			end
		end
		if chosenP1 ~= nil then break end
	end

	if chosenP1 == nil then
		local hit = M.BflyRayHit({ x = p0.x, y = p0.y, z = p0.z + 0.08 }, { x = p3.x, y = p3.y, z = p3.z + 0.08 }, skipId)
		if hit ~= nil and hit.dist > 0.65 then
			local safeZ = isMoth and math.max(hit.pos.z, p0.z) or (hit.pos.z + 0.15)
			chosenP3 = {
				x = hit.pos.x + hit.normal.x * 0.46,
				y = hit.pos.y + hit.normal.y * 0.46,
				z = safeZ,
			}
			destAnchor = { x = chosenP3.x, y = chosenP3.y, z = chosenP3.z, topZ = chosenP3.z, code = "A", isAir = isMoth }
			dur = math.max(0.75, math.min(4.0, hit.dist / spd))
		end
		chosenP1 = { x = p0.x + (chosenP3.x - p0.x) * 0.33, y = p0.y + (chosenP3.y - p0.y) * 0.33, z = math.max(p0.z, chosenP3.z) + 0.35 }
		chosenP2 = { x = p0.x + (chosenP3.x - p0.x) * 0.68, y = p0.y + (chosenP3.y - p0.y) * 0.68, z = math.max(p0.z, chosenP3.z) + 0.25 }
	end

	b.flight = {
		p0 = p0,
		p1 = chosenP1,
		p2 = chosenP2,
		p3 = chosenP3,
		t0 = now,
		dur = dur,
	}
	b.blockedTicks = 0
	b.anchor = destAnchor
	if destAnchor.isLight then
		b.orbitCenter = { x = destAnchor.x, y = destAnchor.y, z = destAnchor.z }
	end
	b.state = "flying"
	local flapClip = b.spec.kind == "hawk" and "hawk_hover" or "bfly_flap_fast"
	M.BflyPlayClip(b, flapClip, fastStartle and 2.8 or 2.35, 0.15)
end

-- Compute Henry's extended right index fingertip perch in world space (locking directly
-- onto `RightHandIndex3` when animated on `male.chr`, with camera-basis fallback for tests).
function M.BflyFingerWorldPos(me, now)
	local cam, fwd, right, up = M.StickCameraBasis(me)
	if cam == nil then return nil, nil end
	local breath = math.sin((now or 0) * 2.1) * 0.0035
	local ideal = {
		x = cam.x + fwd.x * 0.34 + right.x * 0.035 + up.x * (-0.095 + breath),
		y = cam.y + fwd.y * 0.34 + right.y * 0.035 + up.y * (-0.095 + breath),
		z = cam.z + fwd.z * 0.34 + right.z * 0.035 + up.z * (-0.095 + breath),
	}
	local fingerAxis = {
		x = -right.x * 0.86 + fwd.x * 0.50,
		y = -right.y * 0.86 + fwd.y * 0.50,
		z = 0,
	}
	local bp3, bp2 = nil, nil
	if me ~= nil and me.GetBonePos ~= nil then
		pcall(function()
			bp3 = me:GetBonePos("RightHandIndex3")
			bp2 = me:GetBonePos("RightHandIndex2")
		end)
	end
	if bp3 ~= nil and me ~= nil and me.GetWorldPos ~= nil then
		local pp = me:GetWorldPos()
		if pp ~= nil then
			local function toWorld(bp)
				if bp == nil then return nil end
				local wx, wy, wz = bp.x, bp.y, bp.z
				if math.abs(wx) < 4.0 and math.abs(wy) < 4.0 and (math.abs(pp.x) > 20.0 or math.abs(pp.y) > 20.0) then
					local pdir = me.GetDirectionVector and me:GetDirectionVector() or { x = fwd.x, y = fwd.y, z = 0 }
					local pfx, pfy = pdir.x or 0, pdir.y or 1
					local pfl = math.sqrt(pfx * pfx + pfy * pfy)
					if pfl > 1e-4 then pfx, pfy = pfx / pfl, pfy / pfl else pfx, pfy = 0, 1 end
					local prx, pry = pfy, -pfx
					wx = pp.x + prx * bp.x + pfx * bp.y
					wy = pp.y + pry * bp.x + pfy * bp.y
					wz = pp.z + bp.z
				end
				return { x = wx, y = wy, z = wz }
			end
			local w3 = toWorld(bp3)
			local w2 = toWorld(bp2)
			local dpp = math.sqrt((w3.x - pp.x) ^ 2 + (w3.y - pp.y) ^ 2)
			if dpp <= 1.25 and w3.z >= pp.z + 0.5 and w3.z <= pp.z + 2.1 then
				local tx, ty = fingerAxis.x, fingerAxis.y
				if w2 ~= nil then
					local fdx, fdy = w3.x - w2.x, w3.y - w2.y
					local fdl = math.sqrt(fdx * fdx + fdy * fdy)
					if fdl > 1e-4 then
						tx, ty = fdx / fdl, fdy / fdl
					end
				end
				return {
					x = w3.x + tx * 0.011,
					y = w3.y + ty * 0.011,
					z = w3.z + 0.006,
				}, { x = tx, y = ty, z = 0 }
			end
		end
	end
	return ideal, fingerAxis
end

function M.BflyPlayerIsMoving(me)
	if M.ap ~= nil and M.ap.active == true then return true end
	if (M.bflyPlayerSpeed or 0) > 0.15 then return true end
	if me == nil then return false end
	local moving = false
	pcall(function()
		if me.GetSpeed ~= nil then
			local sp = tonumber(me:GetSpeed())
			if sp ~= nil and sp > 0.15 then moving = true end
		end
		if not moving and me.GetVelocity ~= nil then
			local v = me:GetVelocity()
			if type(v) == "table" then
				local vx, vy = tonumber(v.x) or 0, tonumber(v.y) or 0
				if (vx * vx + vy * vy) > (0.15 * 0.15) then moving = true end
			end
		end
	end)
	return moving
end

function M.BflyPlayerCanOfferHand(me)
	if me == nil then return false end
	if M.active or M.InDialog() or M.stickMode or M.activeDance ~= nil then return false end
	if M.BflyPlayerIsMoving(me) then return false end
	local blocked = false
	pcall(function()
		if me.actor ~= nil and me.actor.IsDead ~= nil and me.actor:IsDead() then blocked = true end
		if me.soul ~= nil and me.soul.IsInCombatDanger ~= nil and me.soul:IsInCombatDanger() then blocked = true end
		if me.human ~= nil and me.human.IsWeaponDrawn ~= nil and me.human:IsWeaponDrawn() then blocked = true end
		if me.human ~= nil and me.human.IsMounted ~= nil and me.human:IsMounted() then blocked = true end
	end)
	return not blocked
end

function M.BflyFindLookedButterfly(me)
	local cam, fwd = M.StickCameraBasis(me)
	if cam == nil or #M.bflyActive == 0 then return nil end
	local now = M.Now()
	local best, bestScore = nil, -1
	for _, b in ipairs(M.bflyActive) do
		if b.ent ~= nil and b.spec.kind == "butterfly" and now >= (b.ignorePromptUntil or 0) then
			local dx, dy, dz = b.pos.x - cam.x, b.pos.y - cam.y, b.pos.z - cam.z
			local d = math.sqrt(dx * dx + dy * dy + dz * dz)
			if d >= 0.45 and d <= 4.2 then
				local dot = (dx * fwd.x + dy * fwd.y + dz * fwd.z) / d
				if dot >= 0.84 and M.BflyRayHit(cam, b.pos, b.ent.id) == nil then
					local score = dot - d * 0.06 + (b.spec.bold and 0.04 or 0)
					if score > bestScore then
						bestScore = score
						best = b
					end
				end
			end
		end
	end
	return best
end

function M.BflyHasNearbyInteractable(pp)
	if System.GetEntitiesInSphere == nil then return false end
	local ok, ents = pcall(function() return System.GetEntitiesInSphere(pp, 2.1) end)
	if not ok or type(ents) ~= "table" then return false end
	for _, e in ipairs(ents) do
		if e ~= nil then
			local nm = tostring(e.GetName and e:GetName() or "")
			if string.sub(nm, 1, 8) ~= "mn_bfly_" and e ~= M.Player() then
				if e.soul ~= nil or e.Open ~= nil then return true end
			end
		end
	end
	return false
end

function M.BflyUpdatePrompt(me, pp)
	if M.bflyHandMode then
		M.BflyClearPrompt()
		return
	end
	-- Check `BflyFindLookedButterfly` (`< 0.003 ms` pure math; immediately nil for night moths & when not aiming
	-- directly at a daytime butterfly!) BEFORE calling `BflyPlayerCanOfferHand` or `BflyHasNearbyInteractable`
	-- (`GetEntitiesInSphere`), eliminating 50 Hz sphere scans!
	local looked = M.BflyFindLookedButterfly(me)
	if looked == nil then
		M.BflyClearPrompt()
		return
	end
	if not M.BflyPlayerCanOfferHand(me) or M.BflyHasNearbyInteractable(pp) then
		M.BflyClearPrompt()
		return
	end
	M.bflyPromptTarget = looked
	local cam, fwd = M.StickCameraBasis(me)
	local tx = pp.x + (fwd and fwd.x or 0) * 1.15
	local ty = pp.y + (fwd and fwd.y or 1) * 1.15
	local gz = M.Ground(tx, ty, pp.z + 0.5)
	local tz = math.min(pp.z + 0.25, gz + 0.30)

	if M.bflyPromptEnt ~= nil and M.bflyPromptName ~= "" and System.GetEntityByName(M.bflyPromptName) == M.bflyPromptEnt then
		pcall(function() M.bflyPromptEnt:SetWorldPos({ x = tx, y = ty, z = tz }) end)
		return
	end

	M.BflyClearPrompt()
	M.bflySeq = (M.bflySeq or 0) + 1
	local tnm = "mn_bfly_trig_" .. tostring(M.bflySeq)
	local trig = M.SpawnClueTrigger(tnm, { tx, ty, tz }, "@ui_mn_hold_hand", 3.2, function()
		M.BflyOfferHand("prompt")
		return false
	end)
	if trig ~= nil then
		M.bflyPromptEnt = trig
		M.bflyPromptName = tnm
		M.bflyEntities[tnm] = true
	end
end

function M.BflyOfferHand(via)
	local me = M.Player()
	if not M.BflyPlayerCanOfferHand(me) then return false end
	local target = M.bflyPromptTarget or M.BflyFindLookedButterfly(me)
	if target == nil and #M.bflyActive > 0 then
		for _, b in ipairs(M.bflyActive) do
			if b.spec.kind == "butterfly" then target = b; break end
		end
	end
	if target == nil then return false end

	M.BflyClearPrompt()
	local now = M.Now()
	M.bflyHandMode = true
	M.bflyHandStartedAt = now
	M.bflyHandButterfly = target
	M.bflyLastPlayerPos = me.GetWorldPos and me:GetWorldPos() or nil
	M.BflySetHandMap(true)

	-- Align Henry's torso horizontally with his camera and lift steep downward flower-gaze
	-- up to his outstretched hand (~ -13 deg pitch) so his finger frames cleanly in 1st person.
	local _, fwd = M.StickCameraBasis(me)
	if fwd ~= nil then
		local hl = math.sqrt(fwd.x * fwd.x + fwd.y * fwd.y)
		if hl > 1e-3 then
			local yaw = math.atan2(-fwd.x, fwd.y)
			pcall(function()
				if me.SetAngles ~= nil then me:SetAngles({ x = 0, y = 0, z = yaw }) end
				if me.actor ~= nil and me.actor.PlayerSetViewAngles ~= nil and (fwd.z < -0.34 or fwd.z > -0.12) then
					me.actor:PlayerSetViewAngles({ x = -0.24, y = 0, z = yaw })
				end
			end)
		end
	end

	-- Raise Henry's right arm & extended index finger on unoccupied layer 8
	if me.StartAnimation ~= nil then
		pcall(function() me:StartAnimation(0, M.bflyHandAnim, M.bflyHandLayer, 0.35, 1.0, true) end)
	end

	M.BflyClearWindSensor(target)
	target.state = "approaching_finger"
	target.approachStart = { x = target.pos.x, y = target.pos.y, z = target.pos.z }
	target.approachT0 = now
	local fpos = M.BflyFingerWorldPos(me, now) or target.pos
	local dist = math.sqrt((fpos.x - target.pos.x) ^ 2 + (fpos.y - target.pos.y) ^ 2 + (fpos.z - target.pos.z) ^ 2)
	target.approachDur = math.max(1.15, math.min(2.4, dist / 1.35))
	M.BflyPlayClip(target, "bfly_flap_fast", 2.4, 0.15)
	M.Log("BRIDGE butterfly " .. tostring(target.species) .. " approaching Henry's finger (" .. tostring(via) .. ")")
	M.BflyEnsureFastTick()
	return true
end

function M.BflyEndHandMode(why)
	if not M.bflyHandMode then return false end
	local now = M.Now()
	M.bflyHandMode = false
	M.BflySetHandMap(false)
	M.BflyClearFingerShadow()
	M.BflyStopHandPose(why == "flew_off" and 0.55 or 0.35)
	local b = M.bflyHandButterfly
	M.bflyHandButterfly = nil
	if b ~= nil and b.ent ~= nil then
		b.fingerUntil = nil
		b.ignorePromptUntil = now + 3.5
		local me = M.Player()
		local pp = me and me.GetWorldPos and me:GetWorldPos() or b.pos
		local _, fwd = M.StickCameraBasis(me)
		local fx, fy = (fwd and fwd.x) or 0.6, (fwd and fwd.y) or 0.8
		local patches = M.BflyNearbyFlowers(pp, 2.5, 14.5)
		local dest = nil
		if #patches > 0 then
			local ahead, reachable = {}, {}
			for i = 1, #patches do
				local p = patches[i]
				local pa = M.BflyPerchAnchor(p)
				if M.BflyCanReachTarget(b.pos, pa) then
					reachable[#reachable + 1] = pa
					if (pa.x - pp.x) * fx + (pa.y - pp.y) * fy > 0.2 then
						ahead[#ahead + 1] = pa
					end
				end
			end
			local pool = (#ahead > 0) and ahead or reachable
			if #pool > 0 then
				dest = pool[math.random(1, #pool)]
			end
		end
		if dest == nil then
			local wp = M.BflyRandomAirWaypoint(pp, nil, b.pos, { x = fx, y = fy })
			dest = { x = wp.x, y = wp.y, z = b.pos.z + M.BflyRandRange(0.35, 0.95) }
		end
		M.BflyStartFlight(b, dest, now, false)
	end
	M.Log("BRIDGE butterfly hand lowered (" .. tostring(why) .. ")")
	return true
end

function M.BflyAction(action, activation)
	if action == "mbfly_lower" and activation == "press" and M.bflyHandMode then
		return M.BflyEndHandMode("player_key")
	end
	return false
end

local function cubicBezier(p0, p1, p2, p3, t)
	local u = 1.0 - t
	local tt = t * t
	local uu = u * u
	local uuu = uu * u
	local ttt = tt * t
	return {
		x = uuu * p0.x + 3 * uu * t * p1.x + 3 * u * tt * p2.x + ttt * p3.x,
		y = uuu * p0.y + 3 * uu * t * p1.y + 3 * u * tt * p2.y + ttt * p3.y,
		z = uuu * p0.z + 3 * uu * t * p1.z + 3 * u * tt * p2.z + ttt * p3.z,
	}
end

function M.BflyStepOne(b, me, pp, now)
	if b.ent == nil then
		M.BflyClearWindSensor(b)
		return false
	end
	local live = nil
	pcall(function() live = System.GetEntityByName(b.name) end)
	if live ~= b.ent then
		M.BflyClearWindSensor(b)
		return false
	end

	local stepDt = math.min(0.08, math.max(0.005, now - (b.lastStepAt or (now - M.bflyTickMs * 0.001))))
	b.lastStepAt = now

	if b.fadingOut then
		-- Smoothly continue a gentle drift while rapidly fading out (`0.45s`) and disappearing
		if b.state == "orbit_light" and b.orbitCenter ~= nil then
			b.orbitDir = b.orbitDir or 1.0
			b.orbitAng = (b.orbitAng or b.phase) + b.orbitDir * 2.0 * stepDt
			local rad = 0.24
			M.BflySafeStepMove(b, {
				x = b.orbitCenter.x + math.cos(b.orbitAng) * rad,
				y = b.orbitCenter.y + math.sin(b.orbitAng) * rad,
				z = b.pos.z + 0.01,
			})
		end
		return M.StepAmbientFadeOut(b, now)
	end

	-- CryEngine async `.cdf` loading resets BasicEntity scale and shadow flags a frame after SpawnEntity;
	-- re-assert both (periodically as well as during initial stream-in) so moths/butterflies never cast world shadows.
	if (b.shadowAssertTicks or 0) < 8 or ((b.stepCount or 0) % 25 == 0) then
		b.shadowAssertTicks = (b.shadowAssertTicks or 0) + 1
		M.BflyDisableWorldShadows(b.ent)
	end
	if b.scale ~= nil and math.abs(b.scale - 1.0) > 0.03 and b.ent.SetScale ~= nil then
		pcall(function()
			if b.ent.GetScale == nil or math.abs((tonumber(b.ent:GetScale()) or 1.0) - b.scale) > 0.02 then
				b.ent:SetScale(b.scale)
			end
		end)
	end

	if b ~= M.bflyHandButterfly then
		local d2 = (b.pos.x - pp.x) ^ 2 + (b.pos.y - pp.y) ^ 2
		if d2 > M.bflyDespawnM * M.bflyDespawnM then
			M.StartAmbientFadeOut(b, now, M.ambientFadeOutSec)
			return M.StepAmbientFadeOut(b, now)
		end
	end

	if b.state == "perched" or b.state == "hover_feed" then
		-- Startle into flight if Henry sprints or draws a weapon right beside the flower
		local dPlayer = math.sqrt((b.pos.x - pp.x) ^ 2 + (b.pos.y - pp.y) ^ 2)
		local wep = false
		pcall(function() if me.human and me.human.IsWeaponDrawn and me.human:IsWeaponDrawn() then wep = true end end)
		if not M.bflyHandMode and dPlayer < 1.0 and (M.bflyPlayerSpeed > 2.4 or wep) then
			local patches = M.BflyNearbyFlowers(pp, 4.0, 15.0)
			local dest = nil
			for attempt = 1, math.min(6, #patches) do
				local cand = M.BflyPerchAnchor(patches[((b.id + attempt) % #patches) + 1])
				if M.BflyCanReachTarget(b.pos, cand) then dest = cand; break end
			end
			if dest == nil then
				local away = { x = b.pos.x - pp.x, y = b.pos.y - pp.y }
				local wp = M.BflyRandomAirWaypoint(pp, nil, b.pos, away)
				dest = { x = wp.x, y = wp.y, z = b.pos.z + 0.6 }
			end
			M.BflyStartFlight(b, dest, now, true)
			return true
		end

		if b.state == "hover_feed" then
			local sx, sy, sz = M.BflyStepBloomSway(b, b.anchor, now, stepDt)
			local wobX = math.sin(now * 5.2 + b.phase) * 0.008
			local wobY = math.cos(now * 4.7 + b.phase) * 0.008
			local wobZ = math.sin(now * 7.5 + b.phase) * 0.006
			M.BflySafeStepMove(b, {
				x = b.anchor.x + sx - b.dir.x * 0.025 + wobX,
				y = b.anchor.y + sy - b.dir.y * 0.025 + wobY,
				z = b.anchor.z + sz + 0.012 + wobZ,
			})
		elseif b.anchor ~= nil and not b.anchor.isLight and not b.anchor.isAir then
			-- Keep perched butterfly physically planted on the wind-bent flower bloom head via
			-- `System.GetCurrTime()` (`_time`) + `ModificatorVT.cfi` stem wave + 2nd-order elastic spring,
			-- with continuous open-wing basking and gentle stem-coupled blossom head tilt!
			local sx, sy, sz = M.BflyStepBloomSway(b, b.anchor, now, stepDt)
			b.pos = { x = b.anchor.x + sx, y = b.anchor.y + sy, z = b.anchor.z + sz }
			if b.spec and b.spec.kind == "butterfly" then
				M.BflyPlayClip(b, "bfly_perch_bask", 0.84 + (b.id % 4) * 0.06, 0.28)
			end
			pcall(function()
				b.ent:SetWorldPos(b.pos)
				if b.ent.SetAngles ~= nil then
					local yaw = math.atan2(-b.dir.x, b.dir.y)
					local tiltSign = ((b.id % 2) == 0) and 1.0 or -1.0
					local stemH = math.max(0.24, tonumber(b.anchor.lift) or 0.50)
					local fwdSlope = (sx * b.dir.x + sy * b.dir.y) / stemH
					local rightSlope = (sx * b.dir.y - sy * b.dir.x) / stemH
					local roll = tiltSign * 0.18 + math.max(-0.28, math.min(0.28, rightSlope * 0.70))
					local pitch = -0.11 - math.max(-0.25, math.min(0.25, fwdSlope * 0.65))
					b.ent:SetAngles({ x = pitch, y = roll, z = yaw })
				elseif b.ent.SetDirectionVector ~= nil then
					b.ent:SetDirectionVector(b.dir)
				end
			end)
		end

		if now >= b.stateUntil then
			local patches = M.BflyNearbyFlowers(pp, 2.0, 15.0)
			local dest = nil
			for _ = 1, math.min(8, #patches) do
				local cand = M.BflyPerchAnchor(patches[math.random(1, #patches)])
				if M.BflyCanReachTarget(b.pos, cand) then dest = cand; break end
			end
			if dest ~= nil then
				M.BflyStartFlight(b, dest, now, false)
			else
				b.stateUntil = now + M.BflyRandRange(4.0, 9.0)
			end
		end
		return true

	elseif b.state == "flying" and b.flight ~= nil then
		local fl = b.flight
		if b.anchor and b.anchor.isLight then
			local skipId = b.anchor.ent and b.anchor.ent.id or nil
			if M.BflyRefreshLightAnchor(b.anchor, me) and M.BflyCanReachTarget(b.pos, b.anchor, skipId) then
				fl.p3.x = b.anchor.x
				fl.p3.y = b.anchor.y
				fl.p3.z = b.anchor.z
			else
				b.flight = nil
				local wp = M.BflyRandomAirWaypoint(pp, nil, b.pos)
				b.anchor = wp
				b.cruiseFrom = { x = b.pos.x, y = b.pos.y, z = wp.z }
				b.cruiseTo = wp
				b.cruiseT0 = now
				b.cruiseDur = M.BflyRandRange(3.2, 5.6)
				b.state = "cruise_air"
				M.BflyPlayClip(b, "bfly_flap_fast", 2.25, 0.16)
				return true
			end
		elseif b.anchor and not b.anchor.isLight and not b.anchor.isAir and b.spec.kind ~= "hawk" then
			-- Continuously track the live wind-swaying blossom target during approach so touchdown is seamless!
			local lsx, lsy, lsz = M.BflyStepBloomSway(b, b.anchor, now, stepDt)
			fl.p3.x = b.anchor.x + lsx
			fl.p3.y = b.anchor.y + lsy
			fl.p3.z = b.anchor.z + lsz
		end

		local t = (now - fl.t0) / fl.dur
		if t >= 1.0 then
			if b.anchor and not b.anchor.isLight and not b.anchor.isAir then
				-- Snap directly onto the exact 3D flower bloom head (without BflySafeStepMove's +0.22 m
				-- airborne floor-clearance push, which would float butterflies above low clovers/heather!)
				b.pos = { x = fl.p3.x, y = fl.p3.y, z = fl.p3.z }
				pcall(function()
					b.ent:SetWorldPos(b.pos)
					if b.ent.SetDirectionVector ~= nil then b.ent:SetDirectionVector(b.dir) end
				end)
			else
				M.BflySafeStepMove(b, fl.p3)
			end
			b.flight = nil
			b.blockedTicks = 0
			if b.anchor and b.anchor.isLight then
				b.state = "orbit_light"
				b.orbitCenter = { x = b.pos.x, y = b.pos.y, z = b.pos.z }
				b.stateUntil = now + M.BflyRandRange(7.0, 15.0)
				M.BflyPlayClip(b, "bfly_flap_fast", 2.25, 0.18)
			elseif b.anchor and b.anchor.isAir then
				b.state = "cruise_air"
				b.cruiseFrom = { x = b.pos.x, y = b.pos.y, z = b.anchor.z }
				b.cruiseTo = M.BflyRandomAirWaypoint(pp, nil, b.pos)
				b.cruiseT0 = now
				b.cruiseDur = M.BflyRandRange(3.2, 5.8)
				M.BflyPlayClip(b, "bfly_flap_fast", 2.2, 0.16)
			elseif b.spec.kind == "hawk" then
				b.state = "hover_feed"
				b.stateUntil = now + M.BflyRandRange(3.2, 7.8)
				M.BflyPlayClip(b, "hawk_hover", 2.4, 0.15)
			else
				b.state = "perched"
				b.stateUntil = now + M.BflyRandRange(4.2, 9.5)
				M.BflyPlayClip(b, b.spec.perchClip or "bfly_perch_bask", M.BflyRandRange(0.84, 1.10), 0.25)
			end
			return true
		end

		-- Smooth ease-in-out + erratic flutter envelope; moths carry richer vertical variations!
		local env = math.sin(t * math.pi)
		local p = cubicBezier(fl.p0, fl.p1, fl.p2, fl.p3, t)
		if b.spec.kind == "moth" then
			p.x = p.x + math.sin(now * 6.2 + b.phase) * 0.065 * env
			p.y = p.y + math.cos(now * 5.4 + b.phase * 1.3) * 0.065 * env
			p.z = p.z + M.BflyMothVerticalOffset(now, b.phase) * 0.65 * env
		elseif b.spec.kind ~= "hawk" then
			p.x = p.x + math.sin(now * 6.8 + b.phase) * 0.045 * env
			p.y = p.y + math.cos(now * 5.9 + b.phase * 1.3) * 0.045 * env
			p.z = p.z + math.sin(now * 9.4 + b.phase) * 0.032 * env
			-- Brief soaring dihedral glide mid-flight on Nymphalids & Swallowtails
			if b.spec.glide and t > 0.35 and t < 0.62 and (math.floor(now * 2.2 + b.id) % 3 == 0) then
				M.BflyPlayClip(b, "bfly_glide", 1.0, 0.16)
			else
				M.BflyPlayClip(b, "bfly_flap_fast", 2.35, 0.14)
			end
		end
		local hitWall, wallNrm = false, nil
		if b.anchor and not b.anchor.isLight and not b.anchor.isAir and t >= 0.86 then
			local mdx, mdy = p.x - b.pos.x, p.y - b.pos.y
			local mdl = math.sqrt(mdx * mdx + mdy * mdy)
			if mdl > 1e-4 then b.dir = { x = mdx / mdl, y = mdy / mdl, z = 0 } end
			b.pos = { x = p.x, y = p.y, z = p.z }
			pcall(function()
				b.ent:SetWorldPos(b.pos)
				if b.ent.SetDirectionVector ~= nil then b.ent:SetDirectionVector(b.dir) end
			end)
		else
			hitWall, wallNrm = M.BflySafeStepMove(b, p)
		end
		if hitWall then
			b.blockedTicks = (b.blockedTicks or 0) + 1
			if b.blockedTicks >= 4 then
				b.flight = nil
				b.blockedTicks = 0
				local wp = M.BflyRandomAirWaypoint(pp, nil, b.pos, wallNrm)
				if b.spec.kind == "moth" then
					b.anchor = wp
					b.cruiseFrom = { x = b.pos.x, y = b.pos.y, z = wp.z }
					b.cruiseTo = wp
					b.cruiseT0 = now
					b.cruiseDur = M.BflyRandRange(3.0, 5.2)
					b.state = "cruise_air"
				else
					M.BflyStartFlight(b, { x = wp.x, y = wp.y, z = math.max(b.pos.z, pp.z + 0.85) }, now, false)
				end
			end
		else
			b.blockedTicks = 0
		end
		return true

	elseif b.state == "cruise_air" then
		-- Free-flying moth cruising around eye height (~1.62 m above ground) with vertical variations,
		-- ready to lock onto any lit handheld/fixed torch or lantern that comes within range!
		if now >= (b.nextLightCheck or 0) then
			b.nextLightCheck = now + 0.45
			local bestL = M.BflyPickAttractLight(b, pp, M.bflyCachedLights)
			if bestL ~= nil then
				M.BflyStartFlight(b, M.BflyPerchAnchor(bestL), now, false)
				return true
			end
		end

		if b.cruiseFrom == nil or b.cruiseTo == nil then
			local wp0 = M.BflyRandomAirWaypoint(pp, nil, b.pos)
			b.cruiseFrom = { x = b.pos.x, y = b.pos.y, z = wp0.z }
			b.cruiseTo = wp0
			b.cruiseT0 = now
			b.cruiseDur = M.BflyRandRange(3.2, 5.8)
		end
		local ct = (now - (b.cruiseT0 or now)) / math.max(0.8, b.cruiseDur or 4.0)
		if ct >= 1.0 then
			b.cruiseFrom = { x = b.cruiseTo.x, y = b.cruiseTo.y, z = b.cruiseTo.z }
			b.cruiseTo = M.BflyRandomAirWaypoint(pp, nil, b.pos)
			b.cruiseT0 = now
			b.cruiseDur = M.BflyRandRange(3.2, 5.8)
			ct = 0.0
		end
		local smooth = ct * ct * (3.0 - 2.0 * ct)
		local bx = b.cruiseFrom.x + (b.cruiseTo.x - b.cruiseFrom.x) * smooth
		local by = b.cruiseFrom.y + (b.cruiseTo.y - b.cruiseFrom.y) * smooth
		local baseZ = b.cruiseFrom.z + (b.cruiseTo.z - b.cruiseFrom.z) * smooth
		local nx = bx + math.sin(now * 2.9 + b.phase) * 0.22
		local ny = by + math.cos(now * 2.4 + b.phase * 1.4) * 0.22
		local nz = baseZ + M.BflyMothVerticalOffset(now, b.phase)
		M.BflyPlayClip(b, "bfly_flap_fast", 2.2, 0.16)
		local hitWall, wallNrm = M.BflySafeStepMove(b, { x = nx, y = ny, z = nz })
		if hitWall then
			b.cruiseFrom = { x = b.pos.x, y = b.pos.y, z = baseZ }
			b.cruiseTo = M.BflyRandomAirWaypoint(pp, nil, b.pos, wallNrm)
			b.cruiseT0 = now
			b.cruiseDur = M.BflyRandRange(2.8, 5.0)
		end
		return true

	elseif b.state == "orbit_light" then
		local skipId = b.anchor and b.anchor.ent and b.anchor.ent.id or nil
		local needRefresh = (now >= (b.nextAnchorRefresh or 0))
		local stillLit = true
		local reachable = (b.anchorReachable ~= false)
		if needRefresh then
			b.nextAnchorRefresh = now + ((b.anchor and b.anchor.isHeld) and 0.12 or 0.55)
			stillLit = M.BflyRefreshLightAnchor(b.anchor, me)
			if stillLit and b.anchor.isHeld then
				local sx, sy = M.BflyWallStandoff(b.anchor.x, b.anchor.y, b.anchor.z, 0.44, skipId)
				b.anchor.x, b.anchor.y = sx, sy
			end
			reachable = stillLit and M.BflyCanReachTarget(b.pos, b.anchor, skipId)
			b.anchorReachable = reachable
		end
		if not stillLit or not reachable then
			local alt = M.BflyPickAttractLight(b, pp, M.bflyCachedLights)
			if alt ~= nil then
				M.BflyStartFlight(b, M.BflyPerchAnchor(alt), now, false)
			else
				local wp = M.BflyRandomAirWaypoint(pp, nil, b.pos)
				b.anchor = wp
				b.cruiseFrom = { x = b.pos.x, y = b.pos.y, z = wp.z }
				b.cruiseTo = wp
				b.cruiseT0 = now
				b.cruiseDur = M.BflyRandRange(3.2, 5.8)
				b.state = "cruise_air"
			end
			return true
		end

		-- Keep moths orbiting fixed wall lanterns/torches instead of abandoning them for NPC torches;
		-- only peel off 1 moth to Henry's newly drawn handheld torch if Henry comes within 6.5 m AND
		-- either this wall light has a spare moth or is > 4.0 m from Henry.
		if (b.anchor.priority or 1) < 3.0 and now >= (b.nextLightCheck or 0) then
			b.nextLightCheck = now + 0.6
			local dSelfPlayer = math.sqrt((b.anchor.x - pp.x) ^ 2 + (b.anchor.y - pp.y) ^ 2)
			local canSpareFromWall = b.anchor.isHeld or dSelfPlayer > 3.5 or M.BflyCountMothsAtLight(b.anchor, b) >= 1
			if canSpareFromWall then
				for i = 1, #(M.bflyCachedLights or {}) do
					local L = M.bflyCachedLights[i]
					if (L.priority or 1) >= 3.0 and M.BflyCountMothsAtLight(L, b) < 1 then
						local dHeld = math.sqrt((L.x - b.pos.x) ^ 2 + (L.y - b.pos.y) ^ 2)
						local lSkip = L.ent and L.ent.id or nil
						if dHeld <= 6.5 and M.BflyCanReachTarget(b.pos, L, lSkip) then
							M.BflyStartFlight(b, M.BflyPerchAnchor(L), now, false)
							return true
						end
					end
				end
			end
		end

		if b.orbitCenter == nil then
			b.orbitCenter = { x = b.anchor.x, y = b.anchor.y, z = b.anchor.z }
		end
		local lagDx = b.anchor.x - b.orbitCenter.x
		local lagDy = b.anchor.y - b.orbitCenter.y
		local lagDz = b.anchor.z - b.orbitCenter.z
		local lagDist = math.sqrt(lagDx * lagDx + lagDy * lagDy + lagDz * lagDz)
		if lagDist > 2.6 then
			M.BflyStartFlight(b, b.anchor, now, true)
			return true
		end
		local nextCx = b.orbitCenter.x + lagDx * 0.24
		local nextCy = b.orbitCenter.y + lagDy * 0.24
		local nextCz = b.orbitCenter.z + lagDz * 0.24
		if M.BflyRayHit(b.orbitCenter, { x = nextCx, y = nextCy, z = nextCz }, skipId) == nil then
			b.orbitCenter.x, b.orbitCenter.y, b.orbitCenter.z = nextCx, nextCy, nextCz
		end

		-- Moths orbiting an NPC's torch may re-evaluate nearby wall sconces periodically; moths already
		-- orbiting a fixed environmental wall torch or lantern within 14 m stay loyal to that light!
		if now >= (b.stateUntil or (now + 10.0)) then
			if b.anchor.isHeld and (b.anchor.priority or 1) < 3.0 and #M.bflyCachedLights > 1 then
				local pick = M.BflyPickAttractLight(b, pp, M.bflyCachedLights)
				if pick ~= nil and not pick.isHeld then
					M.BflyStartFlight(b, M.BflyPerchAnchor(pick), now, false)
					return true
				end
			end
			b.stateUntil = now + M.BflyRandRange(9.0, 16.0)
		end

		b.orbitDir = b.orbitDir or ((b.id % 2 == 0) and 1.0 or -1.0)
		b.orbitAng = (b.orbitAng or b.phase) + b.orbitDir * 2.75 * stepDt
		-- Tight, bright 15..32 cm orbit right around the flame/lantern panes so moths stay brightly lit
		-- and inside the camera frustum even when Henry stands ~1 m from a wall-mounted torch or lantern!
		local rad = 0.23 + 0.09 * math.sin(now * 1.9 + b.phase)
		local dz = 0.18 * math.sin(now * 2.85 + b.phase) + 0.11 * math.sin(now * 5.20 + b.phase * 1.8)
		local nx = b.orbitCenter.x + math.cos(b.orbitAng) * rad
		local ny = b.orbitCenter.y + math.sin(b.orbitAng) * rad
		local nz = math.max(pp.z + 0.85, b.orbitCenter.z + dz)
		M.BflyPlayClip(b, "bfly_flap_fast", 2.3, 0.16)
		local hitWall = M.BflySafeStepMove(b, { x = nx, y = ny, z = nz })
		if hitWall then
			b.orbitDir = -b.orbitDir
			b.orbitAng = b.orbitAng + b.orbitDir * 0.22
		end
		return true

	elseif b.state == "approaching_finger" then
		local fpos, faxis = M.BflyFingerWorldPos(me, now)
		if fpos == nil or not M.bflyHandMode then
			M.BflyEndHandMode("lost_hand")
			return true
		end
		local t = math.min(1.0, (now - b.approachT0) / b.approachDur)
		local ease = 1.0 - (1.0 - t) ^ 2.2
		local env = math.sin(t * math.pi)
		local spiral = (1.0 - t) * 0.18
		local px = b.approachStart.x + (fpos.x - b.approachStart.x) * ease + math.cos(now * 6.5) * spiral
		local py = b.approachStart.y + (fpos.y - b.approachStart.y) * ease + math.sin(now * 6.5) * spiral
		local pz = b.approachStart.z + (fpos.z - b.approachStart.z) * ease + 0.14 * env
		if t < 0.92 then
			M.BflySafeStepMove(b, { x = px, y = py, z = pz })
		else
			local dx, dy = px - b.pos.x, py - b.pos.y
			local dl = math.sqrt(dx * dx + dy * dy)
			if dl > 1e-4 then b.dir = { x = dx / dl, y = dy / dl, z = 0 } end
			b.pos = { x = px, y = py, z = pz }
			pcall(function()
				b.ent:SetWorldPos(b.pos)
				if b.ent.SetDirectionVector ~= nil then b.ent:SetDirectionVector(b.dir) end
			end)
		end
		if t >= 0.68 then
			M.BflyUpdateFingerShadow(b, fpos, faxis, now, (t - 0.68) / 0.32)
		else
			M.BflyClearFingerShadow()
		end
		if t >= 1.0 then
			b.state = "on_finger"
			b.landedAt = now
			b.fingerHoldSec = M.BflyPickFingerHoldSec(b)
			b.fingerUntil = now + b.fingerHoldSec
			M.BflyPlayClip(b, "bfly_perch_bask", 0.90, 0.28)
			M.BflyUpdateFingerShadow(b, fpos, faxis, now, 1.0)
			M.Log(string.format("BRIDGE butterfly %s landed on Henry's finger (will stay %.1fs)", tostring(b.species), b.fingerHoldSec))
		end
		return true

	elseif b.state == "on_finger" then
		local fpos, faxis = M.BflyFingerWorldPos(me, now)
		if fpos == nil or not M.bflyHandMode then
			M.BflyEndHandMode("lost_hand")
			return true
		end
		local shadowStrength = 1.0
		if b.fingerUntil ~= nil then
			if now >= b.fingerUntil then
				M.BflyEndHandMode("flew_off")
				return true
			elseif now >= b.fingerUntil - 0.45 then
				-- Brief pre-takeoff wing flutter right before lifting off Henry's finger
				M.BflyPlayClip(b, "bfly_flap_fast", 1.65, 0.18)
				shadowStrength = 0.55 + 0.45 * math.max(0.0, (b.fingerUntil - now) / 0.45)
			end
		end
		M.BflyUpdateFingerShadow(b, fpos, faxis, now, shadowStrength)
		b.pos = { x = fpos.x, y = fpos.y, z = fpos.z }
		if faxis ~= nil then
			local fl = math.sqrt(faxis.x * faxis.x + faxis.y * faxis.y)
			if fl > 1e-4 then b.dir = { x = faxis.x / fl, y = faxis.y / fl, z = 0 } end
		end
		pcall(function()
			b.ent:SetWorldPos(b.pos)
			-- Roll ~12 deg around forward axis (+Y) so dorsal wings tilt slightly toward Henry's eyes
			if b.ent.SetAngles ~= nil then
				local yaw = math.atan2(-b.dir.x, b.dir.y)
				b.ent:SetAngles({ x = 0, y = -0.21, z = yaw })
			elseif b.ent.SetDirectionVector ~= nil then
				b.ent:SetDirectionVector(b.dir)
			end
		end)
		return true
	end
	return true
end

function M.BflyFastTick(gen)
	if gen ~= nil and gen ~= M.bflyTickGen then return end
	if not M.bflyEnabled or (#M.bflyActive == 0 and not M.bflyHandMode) then
		M.BflyClearPrompt()
		M.bflyTickRunning = false
		return
	end
	local me = M.Player()
	local pp = me and me.GetWorldPos and me:GetWorldPos() or nil
	if me == nil or pp == nil or not M.BflyPlayerNearOpenAir(pp, me) or not M.BflyWeatherClear() then
		M.CleanupAllButterflies("indoors_or_rain")
		M.bflyTickRunning = false
		return
	end

	local now = M.Now()
	M.bflyTickAt = now
	if M.bflyLastPlayerPos ~= nil and now > M.bflyLastPlayerAt then
		local dt = math.max(0.02, now - M.bflyLastPlayerAt)
		local stepDist = math.sqrt((pp.x - M.bflyLastPlayerPos.x) ^ 2 + (pp.y - M.bflyLastPlayerPos.y) ^ 2)
		M.bflyPlayerSpeed = (stepDist < 2.5) and (stepDist / dt) or 0
	end
	M.bflyLastPlayerPos = { x = pp.x, y = pp.y, z = pp.z }
	M.bflyLastPlayerAt = now

	if M.bflyHandMode then
		if not M.BflyPlayerCanOfferHand(me) or (now - M.bflyHandStartedAt > 0.6 and M.bflyPlayerSpeed > 0.65) then
			M.BflyEndHandMode("player_moved")
		end
	end

	-- Periodically refresh nearby handheld/fixed torches & lanterns ONLY when it is dark!
	local cpuT0 = M.CpuClockMs ~= nil and M.CpuClockMs() or nil
	local isDarkNow = M.BflyIsDark()
	-- Refresh `M.bflyCachedLights` at <= 0.67 Hz only when `UpdateButterflies` hasn't already scanned recently!
	if isDarkNow then
		local lsOrg = M.bflyLightScanOrigin
		local movedFar = (lsOrg == nil) or (((pp.x - lsOrg.x) ^ 2 + (pp.y - lsOrg.y) ^ 2) >= 9.0)
		if now >= (M.bflyLightScanAt or 0) or movedFar then
			M.bflyLightScanAt = now + 0.8
			M.bflyLightScanOrigin = { x = pp.x, y = pp.y, z = pp.z }
			M.bflyCachedLights = M.BflyNearbyNightLights(pp, M.bflyLightScanRadius)
		end
	else
		M.bflyCachedLights = {}
	end

	local kept = {}
	for i = 1, #M.bflyActive do
		local b = M.bflyActive[i]
		-- Immediately fade out any moth if daylight/dawn breaks (`not isDarkNow`)!
		if b.spec and b.spec.nocturnal and not isDarkNow and not b.fadingOut then
			M.StartAmbientFadeOut(b, now, M.ambientFadeOutSec)
		end
		if M.BflyStepOne(b, me, pp, now) then
			kept[#kept + 1] = b
		end
	end
	M.bflyActive = kept
	M.StepAmbientPool(pp, now)
	M.BflyUpdatePrompt(me, pp)

	if now >= (M.bflyRebalanceAt or 0) then
		M.bflyRebalanceAt = now + 1.0
		if isDarkNow and #(M.bflyCachedLights or {}) > 0 then
			M.UpdateButterflies(pp)
		end
	end

	if #M.bflyActive > 0 or M.bflyHandMode then
		local myGen = M.bflyTickGen
		bflyTimer(M.bflyTickMs, function() M.BflyFastTick(myGen) end)
	else
		M.BflyClearPrompt()
		M.bflyTickRunning = false
	end
	if cpuT0 ~= nil and M.RecordCpuMs ~= nil then
		M.RecordCpuMs("BflyFastTick", M.CpuClockMs() - cpuT0)
	end
end

function M.BflyEnsureFastTick()
	local now = M.Now()
	local lastAt = M.bflyTickAt or 0
	-- Guard against CryEngine wiping `Script.SetTimer` across save loads / level streaming:
	-- if no fast-tick has landed in >= 0.60 s (or clock reset backwards), increment `bflyTickGen`
	-- and arm a fresh single-owner timer chain so moths & butterflies never freeze in place!
	if M.bflyTickRunning and now >= lastAt and (now - lastAt) < 0.60 then
		return
	end
	M.bflyTickGen = (M.bflyTickGen or 0) + 1
	local myGen = M.bflyTickGen
	M.bflyTickRunning = true
	M.bflyTickAt = now
	bflyTimer(M.bflyTickMs, function() M.BflyFastTick(myGen) end)
end

-- Note: 2D sprite particle swarms (`meadow.swarm` using `textures/particles/butterfly_diff.tif`)
-- are intentionally disabled because untinted white cabbage-butterfly sprites blow out to pure
-- white (`RGB 255,255,239`) in HDR sunlight and bypass the 5-entity 3D wildlife cap.
function M.BflyUpdateDistantSwarm(pp, candidates)
	if M.bflySwarmSpot ~= nil then
		pcall(function()
			if M.bflySwarmSlot ~= nil and M.bflySwarmSpot.FreeSlot ~= nil then
				M.bflySwarmSpot:FreeSlot(M.bflySwarmSlot)
			end
		end)
		M.BflyRemoveEntity(M.bflySwarmSpot)
		M.bflySwarmSpot = nil
		M.bflySwarmName = ""
		M.bflySwarmSlot = nil
	end
end

function M.UpdateButterflies(pp)
	if M.Console ~= nil then pcall(M.Console, "bfly") end
	if not M.bflyEnabled or not M.WildlifeIsEnabled() then
		if #M.bflyActive > 0 or M.bflyHandMode then
			M.CleanupAllButterflies("disabled")
		end
		return
	end
	if pp == nil then return end
	local cpuT0 = M.CpuClockMs ~= nil and M.CpuClockMs() or nil
	local me = M.Player()
	local lv = M.BflyCurrentLevelName(pp)
	if me == nil or lv == nil or not M.BflyPlayerNearOpenAir(pp, me) or not M.BflyWeatherClear() then
		if #M.bflyActive > 0 or M.bflyHandMode then
			M.CleanupAllButterflies("weather_or_indoors")
		end
		if cpuT0 ~= nil and M.RecordCpuMs ~= nil then
			M.RecordCpuMs("UpdateButterflies", M.CpuClockMs() - cpuT0)
		end
		return
	end

	local now = M.Now()
	local hour = M.BflyWorldHour()
	local isDark = M.BflyIsDark(hour)
	local isDay = (not isDark) and (hour >= 6.5 and hour <= 19.8)
	local lights = isDark and M.BflyNearbyNightLights(pp, M.bflyLightScanRadius) or {}
	M.bflyCachedLights = lights
	M.bflyLightScanOrigin = { x = pp.x, y = pp.y, z = pp.z }
	M.bflyLightScanAt = now + 0.8
	local playerEye = { x = pp.x, y = pp.y, z = pp.z + 1.55 }
	local reachableLights = {}
	for i = 1, #lights do
		local L = lights[i]
		if M.BflyCanReachTarget(playerEye, L, L.ent and L.ent.id or nil) then
			reachableLights[#reachableLights + 1] = L
		end
	end
	-- Moths ONLY come out when it is genuinely dark (`M.BflyIsDark(hour)` == true) — never during
	-- daylight, late-afternoon sun (`17:30..20:30`), or bright dawn (`05:15+`), even near burning fires/torches!
	local mothActiveWindow = isDark

	-- Despawn diurnal species at night and nocturnal species in bright daylight when no active lights remain
	local kept = {}
	local dayCount = 0
	local nightMothCount = 0
	for _, b in ipairs(M.bflyActive) do
		local wrongHour = (b.spec.nocturnal and not mothActiveWindow) or (not b.spec.nocturnal and not isDay)
		if wrongHour and b ~= M.bflyHandButterfly then
			M.BflyClearWindSensor(b)
			M.BflyRemoveEntity(b.ent)
			M.bflyEntities[b.name] = nil
		else
			kept[#kept + 1] = b
			if not b.fadingOut then
				if b.spec.nocturnal then
					nightMothCount = nightMothCount + 1
				else
					dayCount = dayCount + 1
				end
			end
		end
	end
	M.bflyActive = kept
	M.EnforceAmbientEntityLimit(pp, now)

	local maxGlobal = M.ambientMaxEntities or 5
	local activeAmbient = M.AmbientActiveCount()
	local cam, fwd = M.StickCameraBasis(me)

	-- Helper: distance from `pp` to the furthest currently non-fading, non-protected butterfly/moth
	-- (butterflies/moths never evict higher-priority wildlife like dragonflies, frogs, or hedgehogs).
	local function furthestActiveAmbientDist()
		local maxD = 0.0
		local hasNpcHeld = false
		for i = 1, #(M.ambientPool or {}) do
			local r = M.ambientPool[i]
			local prot = (r == M.bflyHandButterfly) or (r.isProtected ~= nil and r.isProtected(r) == true)
			if r.isBfly and not r.fadingOut and not prot and M.AmbientEntityLive(r) then
				local rp = r.pos or pp
				local d = math.sqrt((rp.x - pp.x) ^ 2 + (rp.y - pp.y) ^ 2)
				if d > maxD then maxD = d end
				if r.anchor and r.anchor.isHeld and (r.anchor.priority or 1) < 3.0 then
					hasNpcHeld = true
				end
			end
		end
		return maxD, hasNpcHeld
	end

	if isDay then
		local flowers = M.BflyNearbyFlowers(pp, M.bflySpawnMinM, M.bflySpawnMaxM)
		M.BflyUpdateDistantSwarm(pp, flowers)
		if #flowers > 0 then
			local fx, fy = (fwd and fwd.x) or 0.0, (fwd and fwd.y) or 1.0
			local function flowerEffScore(p)
				local dx, dy = p.x - pp.x, p.y - pp.y
				local d = math.sqrt(dx * dx + dy * dy)
				local dot = (d > 0.05) and ((dx * fx + dy * fy) / d) or 0.0
				-- Prioritize prominent colorful blooms ahead of Henry's gaze that stand clearly above grass height
				local gazeBonus = (dot > 0.25) and (dot * 2.8) or 0.0
				local relH = (p.topZ or p.z) - pp.z
				local lowBloomPen = (relH < 0.24) and 1.85 or 0.0
				local nettlePen = (p.code == "N") and 6.0 or 0.0
				return d - gazeBonus + lowBloomPen + nettlePen
			end
			table.sort(flowers, function(a, b)
				return flowerEffScore(a) < flowerEffScore(b)
			end)
			local function patchAvailable(patch)
				local perch = M.BflyPerchAnchor(patch)
				if M.BflyPointIndoors(perch) or not M.BflyCanReachTarget(playerEye, perch) then
					return false
				end
				for _, ex in ipairs(M.bflyActive) do
					if not ex.fadingOut and (ex.anchor.x - patch.x) ^ 2 + (ex.anchor.y - patch.y) ^ 2 < 1.2 then
						return false
					end
				end
				return true
			end
			local freeSlots = math.max(0, math.min(maxGlobal - activeAmbient, M.bflyMaxActive - dayCount))
			-- If all 5 slots are full (e.g. butterflies left 13..22 m behind Henry as he walks), allow a close
			-- unoccupied colorful flower patch near/ahead of Henry to claim a slot and fade out the furthest one!
			if freeSlots == 0 then
				local farD = furthestActiveAmbientDist()
				for k = 1, math.min(#flowers, 8) do
					local cand = flowers[k]
					if cand.code ~= "N" and patchAvailable(cand) then
						local dc = math.sqrt((cand.x - pp.x) ^ 2 + (cand.y - pp.y) ^ 2)
						if dc <= 8.5 and farD > math.max(dc + 4.0, dc * 1.75) then
							freeSlots = 1
						end
						break
					end
				end
			end
			local need = math.min(freeSlots, math.min(3, #flowers))
			local spawned = 0
			for k = 1, math.min(#flowers, math.max(need * 4, 8)) do
				if spawned >= need then break end
				local patch = flowers[k]
				if patchAvailable(patch) then
					local slug = M.BflyPickSpeciesForPatch(patch, math.floor(patch.x * 7 + patch.y * 13 + k))
					local spDef = M.bflySpecies[slug]
					if spDef ~= nil and not spDef.nocturnal then
						M.BflySpawnOne(slug, patch, now)
						spawned = spawned + 1
					end
				end
			end
		end
	end

	activeAmbient = M.AmbientActiveCount()
	if mothActiveWindow then
		local maxCap = math.min(maxGlobal, M.bflyMaxNightMoths)
		local targetMoths = (#reachableLights > 0)
			and math.min(maxCap, math.max(2, #reachableLights + 1))
			or 2
		local freeSlots = math.max(0, math.min(maxGlobal - activeAmbient, targetMoths - nightMothCount))

		-- If all 5 ambient slots are currently full (e.g. distant street lights 10..20 m away or NPC torches),
		-- check whether a much closer environmental wall torch or lantern near/in front of Henry has 0 moths:
		-- spawning onto that close light triggers `EnforceAmbientEntityLimit`, rapidly fading out the furthest entity!
		if freeSlots == 0 and #reachableLights > 0 then
			local bestUnpop, bestUnpopDist = nil, 1e9
			for i = 1, #reachableLights do
				local cand = reachableLights[i]
				if not cand.isHeld and M.BflyCountMothsAtLight(cand) == 0 then
					local _, d = M.BflyScoreLightForPlayer(cand, pp, cam, fwd, 0)
					if d < bestUnpopDist then
						bestUnpop = cand
						bestUnpopDist = d
					end
				end
			end
			if bestUnpop ~= nil and bestUnpopDist <= 9.0 then
				local farD, hasNpcHeld = furthestActiveAmbientDist()
				if farD > math.max(bestUnpopDist + 3.2, bestUnpopDist * 1.75) or (bestUnpopDist <= 5.0 and hasNpcHeld) then
					-- If an NPC villager's held lamp/torch is closer than the furthest wall moth, fade the NPC-torch moth
					-- when needed, or let EnforceAmbientEntityLimit fade the furthest creature from the player!
					if farD <= bestUnpopDist + 3.2 and hasNpcHeld then
						for i = 1, #(M.bflyActive or {}) do
							local m = M.bflyActive[i]
							if not m.fadingOut and m.anchor and m.anchor.isHeld and (m.anchor.priority or 1) < 3.0 then
								M.StartAmbientFadeOut(m, now, M.ambientFadeOutSec)
								break
							end
						end
					end
					freeSlots = 1
				end
			end
		end

		local toSpawn = math.min(3, freeSlots)
		for k = 1, toSpawn do
			if #reachableLights > 0 then
				local chosenL, chosenScore = nil, -1e9
				for i = 1, #reachableLights do
					local cand = reachableLights[i]
					local score = M.BflyScoreLightForPlayer(cand, pp, cam, fwd)
					if score > chosenScore then
						chosenScore = score
						chosenL = cand
					end
				end
				local L = chosenL or reachableLights[((k - 1) % #reachableLights) + 1]
				-- Spawn fixed environmental light moths directly on their orbit around `L` so a wall torch
				-- 1 m in front of Henry has visible moths immediately instead of getting blocked behind corners;
				-- only fly in from air when Henry draws a handheld torch right in his hand!
				if L.isHeld and math.sqrt((L.x - pp.x) ^ 2 + (L.y - pp.y) ^ 2) < 2.2 then
					local startWp = M.BflyRandomAirWaypoint(pp, M.bflySeq + k * 5, playerEye)
					local moth = M.BflySpawnOne("garden_tiger", startWp, now)
					if moth ~= nil then
						M.BflyStartFlight(moth, M.BflyPerchAnchor(L), now, false)
					end
				else
					M.BflySpawnOne("garden_tiger", L, now)
				end
			else
				local wp = M.BflyRandomAirWaypoint(pp, M.bflySeq + k * 7, playerEye)
				M.BflySpawnOne("garden_tiger", wp, now)
			end
		end
	end

	if #M.bflyActive > 0 then
		M.BflyEnsureFastTick()
		M.BflyUpdatePrompt(me, pp)
	end
	if cpuT0 ~= nil and M.RecordCpuMs ~= nil then
		M.RecordCpuMs("UpdateButterflies", M.CpuClockMs() - cpuT0)
	end
end

M.WildlifeLoadConfig()
