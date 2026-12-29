-- In-game KCD2 automated quest test agent.
-- Expects `Moonshine.qtestPlan` (table generated from plan.json) and optional `Moonshine.qtestRecordVideo` (bool).

local M = rawget(_G, "Moonshine")

M.qtest = {
	stepIdx = 0,
	countsYaw = 382.4,
	countsPitch = 382.4,
	mapHooked = false,
	scoutSeq = 0,
	doorFirstSeen = {},
	npcTrack = {},
}

local function qtLog(s) M.Log("BRIDGE probe qtest " .. tostring(s)) end
local function qtCmd(s)
	local rid = tostring(M.qtestRunId or "default")
	M.Log("BRIDGE qtest " .. rid .. " " .. tostring(s))
end

local function qtTimer(ms, fn)
	Script.SetTimer(ms, function()
		local ok, err = xpcall(fn, function(e) return tostring(e) end)
		if not ok then
			qtLog("FAIL lua_timer_err: " .. tostring(err))
		end
	end)
end

local function qtDist2d(a, b)
	if a == nil or b == nil then return 1e9 end
	local dx = (a.x or a[1] or 0) - (b.x or b[1] or 0)
	local dy = (a.y or a[2] or 0) - (b.y or b[2] or 0)
	return math.sqrt(dx * dx + dy * dy)
end

local function qtOutdoorGroundZ(x, y, hintZ)
	local terZ = nil
	if System ~= nil and System.GetTerrainElevation ~= nil then
		pcall(function() terZ = System.GetTerrainElevation({ x = x, y = y, z = 100.0 }) end)
	end
	local probeTop = (type(terZ) == "number" and terZ > 0) and (terZ + 2.5)
		or ((hintZ and hintZ > 0) and (hintZ + 4.0) or 120.0)
	local gz = (M.Ground ~= nil) and M.Ground(x, y, probeTop) or (terZ or hintZ or 60.0)
	if type(terZ) == "number" and terZ > 0 and gz < terZ - 2.0 then
		-- Never drop into underground Kuttenberg mine shafts beneath uphill streets!
		gz = terZ + 0.15
	end
	return gz
end

local function qtVec(p)
	if p == nil then return nil end
	local x = tonumber(p.x or p[1])
	local y = tonumber(p.y or p[2])
	local z = tonumber(p.z or p[3]) or 0
	if x == nil or y == nil then return nil end
	if z == 0 then z = qtOutdoorGroundZ(x, y, 0) end
	return { x = x, y = y, z = z }
end

local function qtReadAck(name)
	if System == nil or System.LoadTextFile == nil then return nil end
	local prevHold = M.diskHold
	if M.Disk ~= nil then M.diskHold = true; pcall(function() M.Disk(M.diskRead or 1, true) end) end
	local found = nil
	local patterns = M.inboxes or { "%USER%/moonshine/turn_#.txt" }
	for _, pat in ipairs(patterns) do
		local path = string.gsub(pat, "turn_#%.txt", "qtest/" .. name .. ".txt")
		local ok, got = pcall(function() return System.LoadTextFile(path) end)
		if ok and type(got) == "string" and got ~= "" then
			found = got
			break
		end
	end
	if M.Disk ~= nil then pcall(function() M.Disk(M.diskRest or 2, true) end); M.diskHold = prevHold end
	return found
end

local function qtResolveEntity(soulOrName)
	if soulOrName == nil or soulOrName == "" then return nil end
	if M.npcDoubles ~= nil then
		for qid, dbl in pairs(M.npcDoubles) do
			if dbl ~= nil and ("mn_double_" .. tostring(qid) == soulOrName or (M.doubleAlias and M.doubleAlias["mn_double_" .. tostring(qid)] == soulOrName)) then
				local ok, pos = pcall(function() return dbl:GetWorldPos() end)
				if ok and pos ~= nil then return dbl end
			end
		end
	end
	local e = nil
	pcall(function() e = System.GetEntityByName(soulOrName) end)
	return e
end

local QT_FAST_TRAVEL_SHIELDS = {
	-- Kuttenberg region (kutnohorsko) IsFastTravel="1" POI shields
	{ x = 3898.58, y = 749.62 },  -- Sedletz Monastery
	{ x = 3182.20, y = 973.78 },  -- Kuttenberg Ceska
	{ x = 3168.46, y = 678.88 },  -- Kuttenberg Rathaus
	{ x = 2967.93, y = 907.65 },  -- Kuttenberg Vinna
	{ x = 2988.50, y = 622.96 },  -- Kuttenberg River
	{ x = 3166.70, y = 485.87 },  -- Kuttenberg Smithy
	{ x = 3168.45, y = 333.65 },  -- Kuttenberg Chmelna
	{ x = 3068.36, y = 1358.66 }, -- Old Kutna
	{ x = 3215.91, y = 2187.20 }, -- Grunta
	{ x = 2617.06, y = 2628.72 }, -- Horschan
	{ x = 2905.10, y = 2919.51 }, -- Devil's Den
	{ x = 2301.50, y = 1824.37 }, -- Pschitoky
	{ x = 1699.29, y = 1035.10 }, -- Bylany
	{ x = 1554.66, y = 1981.47 }, -- Miskowitz
	{ x = 1577.65, y = 2824.38 }, -- Sigismund's Camp
	{ x = 1789.80, y = 2972.31 }, -- Opatowitz
	{ x = 1993.40, y = 3441.51 }, -- Bohunowitz
	{ x = 1579.36, y = 3812.63 }, -- Raborsch
	{ x = 698.24, y = 3287.76 },  -- Suchdol
	{ x = 627.49, y = 947.06 },   -- Old Lhota
	{ x = 555.80, y = 354.91 },   -- Maleshov
	{ x = 425.87, y = 2489.42 },  -- Wysoka
	{ x = 1589.79, y = 183.05 },  -- Danemark
	-- Trosky region (trosecko) IsFastTravel="1" POI shields
	{ x = 2321.63, y = 2045.59 }, -- Troskowitz
	{ x = 2506.41, y = 2549.51 }, -- Trosky Castle
	{ x = 2007.57, y = 2509.04 }, -- Tachov
	{ x = 1772.49, y = 1967.35 }, -- Zhelejov
	{ x = 1622.07, y = 2183.60 }, -- Zhelejov Wagoners' Inn
	{ x = 1613.02, y = 1594.91 }, -- Semine
	{ x = 1932.26, y = 1142.88 }, -- Nebakov
	{ x = 2088.48, y = 1344.77 }, -- Nebakov Mill
	{ x = 2405.59, y = 1420.42 }, -- Apollonia / Zdar
	{ x = 2803.96, y = 2087.38 }, -- Apollonia North
	{ x = 1130.63, y = 1375.36 }, -- Lower Semine Mill
	{ x = 1059.64, y = 1850.95 }, -- Nomads' Camp
	{ x = 1248.00, y = 2693.20 }, -- Vidlak Pond
}

local function qtNearestFastTravelShield(pt)
	local best, bestD = nil, 420.0
	for _, s in ipairs(QT_FAST_TRAVEL_SHIELDS) do
		local d = qtDist2d(pt, s)
		if d < bestD then
			bestD = d
			best = s
		end
	end
	return best or pt
end

local function qtEmitMapPoseNow()
	if M.AutopilotReadMapCursor == nil then return false end
	local wx, wy = M.AutopilotReadMapCursor()
	if wx ~= nil and wy ~= nil then
		local ft = (M.apMapUi and M.apMapUi.hoveredFastTravel and M.apMapUi.hoveredFastTravel ~= "")
			and string.gsub(tostring(M.apMapUi.hoveredFastTravel), "%s+", "_")
			or "NONE"
		local onMap = (M.apMapUi == nil or M.apMapUi.cursorOnMap ~= false) and 1 or 0
		qtCmd(string.format("map_pose %.2f %.2f %s %d", wx, wy, ft, onMap))
		return true
	end
	return false
end

local function qtHookMapTelemetry()
	if M.MapProbe ~= nil then pcall(M.MapProbe) end
	if M.qtest.mapHooked then return end
	M.qtest.mapHooked = true
	local orig = M.AutopilotOnMapEvent
	M.AutopilotOnMapEvent = function(event, args, instance)
		if type(orig) == "function" then pcall(orig, event, args, instance) end
		if M.apMapUi and M.apMapUi.open then
			qtEmitMapPoseNow()
		end
	end
end

local function qtCheckFrame(label, souls)
	if M.Frame ~= nil and type(souls) == "table" and #souls > 0 then
		pcall(function() M.Frame(label, souls) end)
	end
end

local function qtCheckClosedDoorAhead(me, pp, camDir)
	if System == nil or System.GetEntitiesInSphere == nil then return 0 end
	local ok, near = pcall(function() return System.GetEntitiesInSphere(pp, 2.5) end)
	if not ok or type(near) ~= "table" then return 0 end
	for _, e in pairs(near) do
		local nm = e.GetName and string.lower(tostring(e:GetName())) or ""
		if string.find(nm, "door") and e.Open ~= nil then
			local dp = e:GetWorldPos()
			if dp ~= nil then
				local dx, dy = dp.x - pp.x, dp.y - pp.y
				local d = math.sqrt(dx * dx + dy * dy)
				if d <= 2.4 and d > 0.1 then
					local dot = (dx / d) * (camDir.x or 0) + (dy / d) * (camDir.y or 0)
					if dot > 0.35 then
						-- KCD2 AnimDoor uses `e.nDirection` (0 = closed, +/-1 = open), NOT `e:IsOpen()`!
						local nDir = tonumber(e.nDirection)
						local isOpen = (nDir ~= nil and nDir ~= 0)
						if nDir == nil and e.IsOpen ~= nil then
							pcall(function() isOpen = (e:IsOpen() == true) end)
						end
						if not isOpen then
							local isLocked = (e.bLocked == 1 or e.bLocked == true)
							pcall(function() if e.IsLocked and e:IsLocked() == true then isLocked = true end end)
							if isLocked and e.Unlock ~= nil then
								qtLog("cheat door_unlock entity=" .. tostring(e:GetName()))
								pcall(function() e:Unlock() end)
							end
							local dkey = tostring(e.id or nm)
							local firstAt = M.qtest.doorFirstSeen[dkey]
							if firstAt == nil or (M.Now() - firstAt) > 8.0 then
								M.qtest.doorFirstSeen[dkey] = M.Now()
								return 1
							elseif (M.Now() - firstAt) > 1.8 then
								-- Simulated 'E' missed narrow door handle hitbox; open cleanly
								M.qtest.doorFirstSeen[dkey] = M.Now()
								pcall(function() if e.Unlock then e:Unlock() end; e:Open(true) end)
								return 0
							end
							return 1
						end
					end
				end
			end
		end
	end
	return 0
end

local function qtFineAimAtPoint(targetPtOrFn, triesLeft, onDone, stepMs)
	local settleMs = stepMs or 180
	local targetPt = type(targetPtOrFn) == "function" and targetPtOrFn() or targetPtOrFn
	if targetPt == nil then onDone(); return end
	local cd = System.GetViewCameraDir()
	local cp = System.GetViewCameraPos()
	local vx, vy, vz = targetPt.x - cp.x, targetPt.y - cp.y, targetPt.z - cp.z
	local vh = math.sqrt(vx * vx + vy * vy)
	local ch = math.sqrt(cd.x * cd.x + cd.y * cd.y)
	if vh < 0.05 or ch < 1e-4 then
		onDone()
		return
	end
	local yawErr = math.atan2((cd.x / ch) * (vy / vh) - (cd.y / ch) * (vx / vh), (cd.x / ch) * (vx / vh) + (cd.y / ch) * (vy / vh))
	local pitchTarget = math.asin(math.max(-0.92, math.min(0.92, vz / math.sqrt(vx * vx + vy * vy + vz * vz))))
	local pitchCur = math.asin(math.max(-0.92, math.min(0.92, cd.z)))
	local pitchErr = pitchTarget - pitchCur

	if (math.abs(yawErr) > 0.045 or math.abs(pitchErr) > 0.06) and triesLeft > 0 then
		local dx = math.floor(-yawErr * M.qtest.countsYaw * 0.88 + 0.5)
		local dy = math.floor(-pitchErr * M.qtest.countsPitch * 0.88 + 0.5)
		qtCmd(string.format("aim_delta %d %d", dx, dy))
		qtTimer(settleMs, function() qtFineAimAtPoint(targetPtOrFn, triesLeft - 1, onDone, settleMs) end)
		return
	end
	onDone()
end

-- Stand Henry up if seated on a chair/bench SmartObject
local function qtEnsureStanding()
	pcall(function()
		if PlayerStateHandler ~= nil and PlayerStateHandler.ChangeUnstance ~= nil then
			PlayerStateHandler.ChangeUnstance()
		end
	end)
end

-- Track live horizontal velocity of an NPC so Henry intercepts walking NPCs from ahead instead of walking into their backs!
local function qtTrackNpcVel(npc)
	if npc == nil or npc.GetWorldPos == nil then return 0, 0, 0 end
	local np = npc:GetWorldPos()
	if np == nil then return 0, 0, 0 end
	local key = tostring(npc.id or (npc.GetName and npc:GetName()) or "npc")
	local now = M.Now()
	local tr = M.qtest.npcTrack[key]
	if tr == nil then
		M.qtest.npcTrack[key] = { x = np.x, y = np.y, t = now, vx = 0, vy = 0, spd = 0 }
		return 0, 0, 0
	end
	local dt = now - tr.t
	if dt >= 0.18 then
		local rvx = (np.x - tr.x) / dt
		local rvy = (np.y - tr.y) / dt
		tr.vx = tr.vx * 0.45 + rvx * 0.55
		tr.vy = tr.vy * 0.45 + rvy * 0.55
		tr.spd = math.sqrt(tr.vx * tr.vx + tr.vy * tr.vy)
		tr.x, tr.y, tr.t = np.x, np.y, now
	end
	return tr.vx, tr.vy, tr.spd
end

-- Compute a clear face-to-face standing spot in front of an NPC (leading ahead when the NPC is walking!).
local function qtFrontOfNpcPos(npc, mePos, baseDist)
	if npc == nil or npc.GetWorldPos == nil then return nil end
	local np = npc:GetWorldPos()
	if np == nil then return nil end
	local vx, vy, spd = qtTrackNpcVel(npc)
	local fx, fy = 1.0, 0.0
	if spd > 0.28 then
		fx, fy = vx / spd, vy / spd
	else
		local dir = nil
		pcall(function() if npc.GetDirectionVector then dir = npc:GetDirectionVector() end end)
		if dir ~= nil then
			local dl = math.sqrt((dir.x or 0) * (dir.x or 0) + (dir.y or 0) * (dir.y or 0))
			if dl > 1e-4 then fx, fy = dir.x / dl, dir.y / dl end
		end
	end
	local leadM = baseDist or 1.45
	if spd > 0.28 then
		leadM = math.max(leadM, math.min(2.45, 1.45 + spd * 0.65))
	end

	-- Collect nearby bystander positions so we pick the front angle farthest from bench/street neighbors
	local neighbors = {}
	if System ~= nil and System.GetEntitiesInSphere ~= nil then
		for _, oth in pairs(System.GetEntitiesInSphere(np, 3.2) or {}) do
			local onm = (oth and oth.GetName and tostring(oth:GetName())) or ""
			if oth ~= nil and oth.actor ~= nil and oth.id ~= npc.id
				and (M.Player() == nil or oth.id ~= M.Player().id)
				and not string.find(onm, "^mn_qtest_scout") and not string.find(onm, "^DialogTwin_") then
				local hid = false
				pcall(function() hid = oth:IsHidden() == true end)
				if not hid and oth.GetWorldPos ~= nil then
					local op = oth:GetWorldPos()
					if op ~= nil then neighbors[#neighbors + 1] = op end
				end
			end
		end
	end

	local meUx, meUy = fx, fy
	if mePos ~= nil then
		local mdx, mdy = mePos.x - np.x, mePos.y - np.y
		local ml = math.sqrt(mdx * mdx + mdy * mdy)
		if ml > 0.2 then meUx, meUy = mdx / ml, mdy / ml end
	end

	local angles = { 0.0, 0.50, -0.50, 0.85, -0.85 }
	local mask = (ent_static or 1) + (ent_terrain or 2) + (ent_sleeping_rigid or 16)
	local bestPt = nil
	local bestScore = -1e9
	for _, ang in ipairs(angles) do
		local ca, sa = math.cos(ang), math.sin(ang)
		local rx = fx * ca - fy * sa
		local ry = fx * sa + fy * ca
		local cx = np.x + rx * leadM
		local cy = np.y + ry * leadM
		local clear = true
		pcall(function()
			local hits = {}
			local n = Physics.RayWorldIntersection(
				{ x = np.x, y = np.y, z = np.z + 0.95 },
				{ x = rx * (leadM + 0.12), y = ry * (leadM + 0.12), z = 0 },
				1, mask, npc.id, nil, hits
			)
			if type(n) == "number" and n > 0 then clear = false end
		end)
		if clear then
			local gz = M.Ground and M.Ground(cx, cy, np.z + 0.8) or np.z
			if math.abs(gz - np.z) <= 0.85 then
				local minNeighborD = 4.0
				for _, nb in ipairs(neighbors) do
					local dn = math.sqrt((cx - nb.x) * (cx - nb.x) + (cy - nb.y) * (cy - nb.y))
					if dn < minNeighborD then minNeighborD = dn end
				end
				-- Prefer neighbor-clear front side with mild hysteresis toward Henry's current side (never flip-flopping!)
				local sideCont = (rx * meUx + ry * meUy) * 0.30
				local score = minNeighborD * 2.0 - math.abs(ang) * 0.40 + sideCont
				if score > bestScore then
					bestScore = score
					bestPt = { x = cx, y = cy, z = gz }
				end
			end
		end
	end
	return bestPt or np
end

-- Only ignore collision-avoidance with the target NPC when Henry is ALREADY in front of them (never walk into their back!)
local function qtShouldIgnoreTargetNpc(mePos, npc)
	if npc == nil or mePos == nil or npc.GetWorldPos == nil then return nil end
	local np = npc:GetWorldPos()
	if np == nil then return npc.id end
	local vx, vy, spd = qtTrackNpcVel(npc)
	if spd < 0.25 then return npc.id end
	local fx, fy = vx / spd, vy / spd
	local mx, my = mePos.x - np.x, mePos.y - np.y
	if (mx * fx + my * fy) >= -0.15 then
		return npc.id
	end
	-- Henry is behind a walking NPC: keep pedestrian avoidance ON so Henry arcs cleanly around their shoulder!
	return nil
end

-- Wall-whisker + pedestrian avoidance steering adjustment so Henry glides smoothly around stair walls & NPCs
local function qtSteerAvoidance(me, pMe, ux, uy, ignoreNpcId)
	local mask = (ent_static or 1) + (ent_terrain or 2) + (ent_sleeping_rigid or 16)
	local function rayDist(angRad, maxLen)
		local ca, sa = math.cos(angRad), math.sin(angRad)
		local dx = ux * ca - uy * sa
		local dy = ux * sa + uy * ca
		local dHit = maxLen
		pcall(function()
			local hits = {}
			local n = Physics.RayWorldIntersection(
				{ x = pMe.x, y = pMe.y, z = pMe.z + 0.92 },
				{ x = dx * maxLen, y = dy * maxLen, z = 0 },
				1, mask, me.id, nil, hits
			)
			if type(n) == "number" and n > 0 and hits[1] and hits[1].dist then
				dHit = math.min(maxLen, tonumber(hits[1].dist) or maxLen)
			end
		end)
		return dHit
	end

	local dL = rayDist(0.60, 1.15)  -- +34 deg (left whisker)
	local dR = rayDist(-0.60, 1.15) -- -34 deg (right whisker)
	local dC = rayDist(0.0, 0.90)   -- center whisker
	local biasAng = 0.0

	-- 1. Stairwell & corridor wall centering
	if dL < 1.10 or dR < 1.10 then
		local pushRight = math.max(0.0, (1.10 - dL) / 1.10)
		local pushLeft = math.max(0.0, (1.10 - dR) / 1.10)
		biasAng = biasAng + (pushLeft - pushRight) * 0.58
	end
	if dC < 0.78 then
		biasAng = biasAng + ((dL >= dR) and 0.65 or -0.65) * ((0.78 - dC) / 0.78)
	end

	-- 2. Pedestrian / NPC avoidance using live Lua world coordinates (never get stuck behind walking/standing NPCs!)
	local nearPedestrian = false
	if System ~= nil and System.GetEntitiesInSphere ~= nil then
		local near = System.GetEntitiesInSphere(pMe, 3.8) or {}
		for _, other in pairs(near) do
			local onm = (other and other.GetName and tostring(other:GetName())) or ""
			if other ~= nil and other.actor ~= nil and other.id ~= me.id and other.id ~= ignoreNpcId
				and not string.find(onm, "^mn_qtest_scout") and not string.find(onm, "^DialogTwin_") then
				local hidden = false
				pcall(function() hidden = other:IsHidden() == true end)
				if not hidden and other.GetWorldPos ~= nil then
					local op = other:GetWorldPos()
					if op ~= nil and math.abs((op.z or 0) - pMe.z) < 1.8 then
						local ox, oy = op.x - pMe.x, op.y - pMe.y
						local proj = ox * ux + oy * uy
						local lat = ox * (-uy) + oy * ux
						if proj > -0.10 and proj < 3.0 and math.abs(lat) < 1.05 then
							if proj < 1.65 and math.abs(lat) < 0.65 then nearPedestrian = true end
							local closeness = (3.0 - proj) / 3.0
							local sideSign
							if math.abs(lat) > 0.22 then
								-- Pass on the side Henry is already on unless blocked by a wall
								sideSign = (lat > 0) and -1.0 or 1.0
								if sideSign < 0 and dR < 0.75 and dL > 0.95 then sideSign = 1.0 end
								if sideSign > 0 and dL < 0.75 and dR > 0.95 then sideSign = -1.0 end
							else
								sideSign = (dL >= dR) and 1.0 or -1.0
							end
							biasAng = biasAng + sideSign * (0.45 + 0.42 * closeness)
						end
					end
				end
			end
		end
	end

	biasAng = math.max(-1.05, math.min(1.05, biasAng))
	local cb, sb = math.cos(biasAng), math.sin(biasAng)
	return ux * cb - uy * sb, ux * sb + uy * cb, nearPedestrian
end

local function qtPilotWalkLocal(destFn, stopDist, allowIndoors, maxSec, onArrived, ignoreNpcId)
	local me = M.Player()
	local pp0 = me:GetWorldPos()
	local dInit = destFn()
	if dInit == nil then
		qtLog("FAIL walk target nil")
		onArrived(false)
		return
	end
	local initDist = qtDist2d(pp0, dInit)
	if initDist <= stopDist then
		onArrived(true)
		return
	end

	-- Spawn invisible MNM NavMesh breadcrumb scout
	M.qtest.scoutSeq = M.qtest.scoutSeq + 1
	local sname = "mn_qtest_scout_" .. tostring(M.qtest.scoutSeq)
	local donor = M.AutopilotFindDonorGuid and M.AutopilotFindDonorGuid(me) or nil
	local scout = nil
	if donor ~= nil then
		local okS, entS = pcall(System.SpawnEntity, {
			class = "NPC",
			name = sname,
			position = { x = pp0.x, y = pp0.y, z = pp0.z },
			orientation = { x = 1, y = 0, z = 0 },
			properties = { guidSharedSoulId = donor, PerceptibleObjectAI = false },
		})
		if okS and entS ~= nil then
			scout = entS
			scout.GetActions = function() return {} end
			pcall(function() scout:HideAttachmentMaster(0, true) end)
			pcall(function() scout:HideAllAttachments(0, true, true) end)
			pcall(function() scout:SetViewDistRatio(0) end)
			pcall(function() scout:SetMaterial("materials/special/nodraw") end)
		end
	end

	local crumbs = {}
	local scoutArrived = false
	local function spawnScoutAt(pt)
		if scout ~= nil then
			pcall(function() if M.NpcStop then M.NpcStop(scout) end; System.RemoveEntity(scout.id) end)
			scout = nil
		end
		if donor == nil then return end
		M.qtest.scoutSeq = M.qtest.scoutSeq + 1
		local sn = "mn_qtest_scout_" .. tostring(M.qtest.scoutSeq)
		local okS2, entS2 = pcall(System.SpawnEntity, {
			class = "NPC",
			name = sn,
			position = { x = pt.x, y = pt.y, z = pt.z },
			orientation = { x = 1, y = 0, z = 0 },
			properties = { guidSharedSoulId = donor, PerceptibleObjectAI = false },
		})
		if okS2 and entS2 ~= nil then
			scout = entS2
			scout.GetActions = function() return {} end
			pcall(function() scout:HideAttachmentMaster(0, true) end)
			pcall(function() scout:HideAllAttachments(0, true, true) end)
			pcall(function() scout:SetViewDistRatio(0) end)
			pcall(function() scout:SetMaterial("materials/special/nodraw") end)
		end
	end

	local scoutFallbackAngleIdx = 0
	local scoutDirectFailed = false
	local scoutFallbackAngles = { 0.0, 0.52, -0.52, 1.05, -1.05, 1.57, -1.57 }

	local function orderScoutLeg(holdScout)
		if scout == nil or M.NpcOrder == nil then return end
		local sp = scout:GetWorldPos()
		local goal = destFn()
		if sp == nil or goal == nil then return end
		local dg = qtDist2d(sp, goal)
		local legTarget = goal
		-- Always prefer `goal` directly (an NPC/clue standing on real NavMesh) so straight-line
		-- midpoint slicing never drops `legTarget` into an off-navmesh cliff or walled courtyard
		-- (`ev=move_failed`). Only step via radial 130m probes if direct pathfinding to `goal` fails.
		if scoutDirectFailed and dg > 150.0 then
			local ux, uy = (goal.x - sp.x) / dg, (goal.y - sp.y) / dg
			local ang = scoutFallbackAngles[((scoutFallbackAngleIdx - 1) % #scoutFallbackAngles) + 1] or 0.0
			local ca, sa = math.cos(ang), math.sin(ang)
			local rx, ry = ux * ca - uy * sa, ux * sa + uy * ca
			legTarget = qtVec({ x = sp.x + rx * 130.0, y = sp.y + ry * 130.0 })
		end
		M.NpcOrder(scout, {
			pos = legTarget,
			speed = holdScout and "Walk" or "Sprint",
			stopDist = 1.2,
			ground = not allowIndoors,
			onFailed = function()
				if dg > 150.0 then
					scoutDirectFailed = true
					scoutFallbackAngleIdx = scoutFallbackAngleIdx + 1
				end
			end,
			onArrived = function()
				if scoutDirectFailed and qtDist2d(scout and scout:GetWorldPos() or sp, goal) > 25.0 then
					scoutDirectFailed = false
				end
			end,
		})
	end

	qtTimer(450, function()
		orderScoutLeg(initDist < 45.0)
		local timeout = maxSec or math.max(45.0, initDist * 0.70 + 30.0)
		qtCmd(string.format("steer_start %.2f %.1f", stopDist, timeout))
		local t0 = M.Now()
		local lastScoutOrder = t0
		local lastWalkBeat = t0
		local scoutPaused = false
		local prevUx, prevUy = nil, nil
		local lastMePos = { x = pp0.x, y = pp0.y, z = pp0.z }
		local lastProgressAt = t0
		local reseedCount = 0

		local function cleanupScout()
			if scout ~= nil then
				pcall(function() if M.NpcStop then M.NpcStop(scout) end; System.RemoveEntity(scout.id) end)
				scout = nil
			end
		end

		local function tick()
			local pMe = me:GetWorldPos()
			local pGoal = destFn()
			if pGoal == nil then
				qtCmd("steer_stop")
				cleanupScout()
				onArrived(false)
				return
			end
			local dxP, dyP, dzP = pMe.x - lastMePos.x, pMe.y - lastMePos.y, (pMe.z or 0) - (lastMePos.z or 0)
			if (dxP * dxP + dyP * dyP + dzP * dzP) >= (0.42 * 0.42) then
				lastMePos = { x = pMe.x, y = pMe.y, z = pMe.z }
				lastProgressAt = M.Now()
			elseif (M.Now() - lastProgressAt) >= 5.5 then
				-- Henry got snagged; re-spawn scout right at Henry (with 900ms mrkev init settle) to trace fresh corner crumbs!
				reseedCount = reseedCount + 1
				lastProgressAt = M.Now()
				crumbs = {}
				scoutPaused = false
				scoutArrived = false
				spawnScoutAt(pMe)
				lastScoutOrder = M.Now() + 0.9
				qtTimer(900, function() orderScoutLeg(true) end)
				qtLog(string.format("reseeded navmesh scout #%d at (%.1f, %.1f)", reseedCount, pMe.x, pMe.y))
			end

			if scout ~= nil and scout.GetWorldPos ~= nil then
				pcall(function() scout:SetMaterial("materials/special/nodraw"); scout:SetViewDistRatio(0) end)
				local sp = scout:GetWorldPos()
				if sp ~= nil then
					if #crumbs == 0 or qtDist2d(sp, crumbs[#crumbs]) >= 0.50 then
						crumbs[#crumbs + 1] = { x = sp.x, y = sp.y, z = sp.z }
					end
					local dMeScout = qtDist2d(pMe, sp)
					if #crumbs <= 1 and dMeScout > 9.0 and qtDist2d(pMe, pGoal) > 5.0 and (M.Now() - lastScoutOrder) > 1.5 then
						-- Scout is behind a wall/corner >9m ahead with no intermediate crumbs: snap scout back to Henry!
						crumbs = {}
						scoutPaused = false
						scoutArrived = false
						pcall(function() scout:SetWorldPos(pMe) end)
						lastScoutOrder = M.Now()
						orderScoutLeg(true)
					elseif qtDist2d(sp, pGoal) <= 1.6 then
						scoutArrived = true
					elseif dMeScout > 9.5 and not scoutPaused and #crumbs >= 3 then
						-- Leash scout (only when Henry has >=3 crumbs queued!) so it never outruns Henry or closes doors!
						scoutPaused = true
						pcall(function() if M.NpcStop then M.NpcStop(scout) end end)
					elseif scoutPaused and (dMeScout <= 6.5 or #crumbs <= 1) then
						scoutPaused = false
						lastScoutOrder = M.Now()
						orderScoutLeg(true)
					elseif not scoutPaused and not scoutArrived and (M.Now() - lastScoutOrder) > 3.5 then
						lastScoutOrder = M.Now()
						orderScoutLeg(dMeScout > 5.5 or qtDist2d(pMe, pGoal) < 45.0)
					end
				end
			end

			local dist2d = qtDist2d(pMe, pGoal)
			local dzGoal = math.abs((pMe.z or 0) - (pGoal.z or 0))
			-- 3D elevation-aware effective distance so Henry never declares arrival upstairs above a cellar goal!
			local effDist = (dzGoal > 2.0) and math.sqrt(dist2d * dist2d + dzGoal * dzGoal * 2.5) or dist2d
			local indoorsNow = (M.AutopilotIsIndoors and M.AutopilotIsIndoors(pMe)) == true

			-- Detect real stairs (indoors, or steep >34% rise/run grade) vs gentle outdoor sloped streets!
			local onStairs = indoorsNow and (dzGoal > 1.6 and dist2d < 16.0)
			if #crumbs >= 1 then
				local c1d = math.max(0.45, qtDist2d(pMe, crumbs[1]))
				local c1dz = math.abs((crumbs[1].z or pMe.z) - pMe.z)
				if (indoorsNow and c1dz > 0.18) or (c1dz > 0.32 and (c1dz / c1d) > 0.34) then onStairs = true end
			end
			if indoorsNow and #crumbs >= 2 and math.abs((crumbs[2].z or pMe.z) - pMe.z) > 0.30 then onStairs = true end
			local sharpCorner = false
			if #crumbs >= 2 then
				local ax, ay = crumbs[1].x - pMe.x, crumbs[1].y - pMe.y
				local bx, by = crumbs[2].x - crumbs[1].x, crumbs[2].y - crumbs[1].y
				local al = math.sqrt(ax * ax + ay * ay)
				local bl = math.sqrt(bx * bx + by * by)
				if al > 0.15 and bl > 0.15 and ((ax * bx + ay * by) / (al * bl)) < 0.82 then
					sharpCorner = true
				end
			end

			local pruneRadius = (onStairs or sharpCorner) and 0.82 or 1.55
			while #crumbs >= 1 do
				local d1 = qtDist2d(pMe, crumbs[1])
				local dz1 = math.abs((crumbs[1].z or pMe.z) - pMe.z)
				if d1 <= pruneRadius and dz1 <= 1.2 then
					table.remove(crumbs, 1)
				elseif not onStairs and not sharpCorner and #crumbs >= 2 then
					local v1x, v1y = crumbs[1].x - pMe.x, crumbs[1].y - pMe.y
					local v2x, v2y = crumbs[2].x - crumbs[1].x, crumbs[2].y - crumbs[1].y
					if (v1x * v2x + v1y * v2y) < -0.10 and qtDist2d(pMe, crumbs[2]) < d1 + 1.5 then
						table.remove(crumbs, 1)
					else
						break
					end
				elseif not onStairs and #crumbs == 1 and dz1 <= 1.2 then
					-- Never turn 180 deg backward to chase a passed single breadcrumb (even at effDist >= 12m)!
					local c1x, c1y = crumbs[1].x - pMe.x, crumbs[1].y - pMe.y
					local gx, gy = pGoal.x - pMe.x, pGoal.y - pMe.y
					if (c1x * gx + c1y * gy) <= 0.15 then
						table.remove(crumbs, 1)
					else
						break
					end
				else
					break
				end
			end

			-- Continuous arc-length lookahead along the breadcrumb polyline (3.2m on open streets, 1.15m on stairs/corners!)
			local lookAheadM = (onStairs or sharpCorner) and 1.15 or 3.20
			local wx, wy, wz = pGoal.x, pGoal.y, pGoal.z
			if #crumbs >= 1 and effDist > 2.2 then
				local rem = lookAheadM
				local curPt = pMe
				for ci = 1, #crumbs do
					local nxtPt = crumbs[ci]
					local seg = qtDist2d(curPt, nxtPt)
					if seg >= rem and seg > 0.05 then
						local t = rem / seg
						wx = curPt.x + (nxtPt.x - curPt.x) * t
						wy = curPt.y + (nxtPt.y - curPt.y) * t
						wz = curPt.z + (nxtPt.z - curPt.z) * t
						rem = 0
						break
					end
					rem = rem - seg
					curPt = nxtPt
					wx, wy, wz = nxtPt.x, nxtPt.y, nxtPt.z
					-- Stop lookahead right at any indoor stair inflection!
					if indoorsNow and ci < #crumbs and math.abs((crumbs[ci + 1].z or nxtPt.z) - nxtPt.z) > 0.22 then
						break
					end
				end
			end

			-- Apply stairwell wall-whiskers + Lua NPC pedestrian avoidance + exponential direction smoothing
			local rawDx, rawDy = wx - pMe.x, wy - pMe.y
			local rawLen = math.sqrt(rawDx * rawDx + rawDy * rawDy)
			local nearPed = false
			if rawLen > 0.08 then
				local ux, uy = rawDx / rawLen, rawDy / rawLen
				local resolvedIgnoreId = type(ignoreNpcId) == "function" and ignoreNpcId(pMe) or ignoreNpcId
				ux, uy, nearPed = qtSteerAvoidance(me, pMe, ux, uy, effDist < 2.3 and resolvedIgnoreId or nil)
				if prevUx ~= nil and (prevUx * ux + prevUy * uy) > 0.25 then
					ux = prevUx * 0.50 + ux * 0.50
					uy = prevUy * 0.50 + uy * 0.50
					local nl = math.sqrt(ux * ux + uy * uy)
					if nl > 1e-4 then ux, uy = ux / nl, uy / nl end
				end
				prevUx, prevUy = ux, uy
				wx = pMe.x + ux * math.max(1.5, rawLen)
				wy = pMe.y + uy * math.max(1.5, rawLen)
			end

			local cDir = System.GetViewCameraDir()
			local doorFlags = qtCheckClosedDoorAhead(me, pMe, cDir)
			local stm = 100.0
			pcall(function() stm = tonumber(me.soul:GetState("stamina")) or 100.0 end)
			-- Walk calmly (no sprint) on stairs, indoors, around tight corners, or when passing pedestrians!
			if onStairs or sharpCorner or indoorsNow or nearPed then stm = 0.0 end
			-- Bit 2 = steep stairs (step-hop, never back down); Bit 4 = flat indoor room (gentle back+nudge if snagged on furniture)
			if onStairs then doorFlags = doorFlags + 2
			elseif indoorsNow then doorFlags = doorFlags + 4 end
			local aimZ = (effDist < 5.5) and (pGoal.z + 1.38) or (wz + 1.55)

			qtCmd(string.format("pose %.3f %.3f %.3f %.4f %.4f %.4f %.3f %.3f %.3f %.3f %d %.3f %.1f",
				pMe.x, pMe.y, pMe.z, cDir.x, cDir.y, cDir.z, wx, wy, wz, effDist, doorFlags, aimZ, stm))

			if (M.Now() - lastWalkBeat) >= 20.0 then
				lastWalkBeat = M.Now()
				qtLog(string.format("walk_progress dist=%.1fm dz=%.1fm elapsed=%.0fs", dist2d, dzGoal, M.Now() - t0))
			end
			if dist2d <= stopDist and dzGoal <= 2.1 then
				qtCmd("steer_stop")
				cleanupScout()
				qtLog(string.format("walk_arrived dist=%.2fm in %.1fs", dist2d, M.Now() - t0))
				onArrived(true)
				return
			end
			if (M.Now() - t0) >= timeout then
				qtCmd("steer_stop")
				cleanupScout()
				qtLog(string.format("WARN walk_timeout dist=%.2fm after %.1fs", dist2d, M.Now() - t0))
				onArrived(false)
				return
			end
			qtTimer(50, tick)
		end
		tick()
	end)
end

local function qtTravelStep(stepIdx, step, nextFn)
	qtEnsureStanding()
	local me = M.Player()
	local targetEntId = nil
	local function getGoal()
		if step.target_soul ~= nil and step.target_soul ~= "" then
			local e = qtResolveEntity(step.target_soul)
			if e ~= nil then
				targetEntId = e.id
				-- Walk to a face-to-face spot ~1.45m in front of the NPC so Henry never runs up behind their back!
				local fp = qtFrontOfNpcPos(e, me:GetWorldPos())
				if fp ~= nil then return fp end
				local p = e:GetWorldPos()
				if p ~= nil then return p end
			end
		end
		if step.target_pos ~= nil then return qtVec(step.target_pos) end
		if step.fallback_pos ~= nil then return qtVec(step.fallback_pos) end
		return nil
	end

	local g0 = getGoal()
	if g0 == nil and step.target_soul ~= nil then
		-- Target soul might be in an unstreamed chunk across the map; check known soul position fallback
		if M.AutopilotResolveSoulPos ~= nil then
			local sp = M.AutopilotResolveSoulPos(step.target_soul)
			if sp ~= nil then g0 = sp end
		end
	end
	if g0 == nil then
		qtLog("WARN step " .. stepIdx .. " could not resolve target " .. tostring(step.target_soul))
		nextFn()
		return
	end

	local pp = me:GetWorldPos()
	local d0 = qtDist2d(pp, g0)
	local stopDist = (step.target_soul ~= nil and step.target_soul ~= "") and 0.95 or (tonumber(step.stop_dist) or 2.1)
	local allowIn = step.allow_indoors == true
	qtLog(string.format("step %d travel_to '%s' dist=%.1fm", stepIdx, tostring(step.label), d0))

	local function localLeg()
		local dCur = qtDist2d(me:GetWorldPos(), getGoal() or g0)
		local walkCap = (step.target_soul ~= nil and step.target_soul ~= "")
			and math.max(160.0, dCur * 0.85 + 60.0)
			or nil
		local ignoreFn = function(pMe)
			if step.target_soul == nil or step.target_soul == "" then return targetEntId end
			return qtShouldIgnoreTargetNpc(pMe, qtResolveEntity(step.target_soul))
		end
		qtPilotWalkLocal(getGoal, stopDist, true, walkCap, function(_ok)
			nextFn()
		end, ignoreFn)
	end

	local candShield = qtNearestFastTravelShield(g0)
	local useMapFt = (d0 > 600.0) or (d0 > 380.0 and candShield ~= nil and qtDist2d(candShield, g0) < d0 * 0.45)
	if useMapFt then
		-- Simulated Map Fast Travel for long cross-settlement legs (> 600 m)
		qtHookMapTelemetry()
		local function startMapFt()
			local shieldPt = qtNearestFastTravelShield(g0)
			qtLog(string.format("step %d starting Simulated Map Fast Travel toward shield (%.1f, %.1f) for goal (%.1f, %.1f)",
				stepIdx, shieldPt.x, shieldPt.y, g0.x, g0.y))
			qtCmd(string.format("map_ft_start %d %.2f %.2f", stepIdx, shieldPt.x, shieldPt.y))
			local waited = 0
			local lastFtBeat = 0
			local lastEventTap = 0
			local function finishAfterMapClose(ackStr)
				qtTimer(4500, function()
					local gAfter = getGoal() or g0
					local dAfter = qtDist2d(me:GetWorldPos(), gAfter)
					qtLog(string.format("step %d map_ft post-arrival dist=%.1fm (ack=%s)", stepIdx, dAfter, tostring(ackStr)))
					if dAfter > 450.0 then
						-- Fallback only if the destination village's Fast Travel shield wasn't discovered in the save
						qtLog(string.format("cheat fast_travel_undiscovered_shield quest=%s dist=%.1fm", tostring(step.quest_id), dAfter))
						pcall(function() System.ExecuteCommand(string.format("goto %.2f %.2f %.2f", gAfter.x, gAfter.y, gAfter.z)) end)
						pcall(function() me:SetWorldPos(gAfter) end)
						qtTimer(3500, function()
							local liveTgt = step.target_soul and qtResolveEntity(step.target_soul) or nil
							local lp = (liveTgt and liveTgt:GetWorldPos()) or getGoal() or gAfter
							local stagePt = nil
							-- Pick a 4.8m spot at the same elevation with unobstructed waist-height line-of-sight (never across a wall!)
							for ai = 0, 7 do
								local ang = ai * (math.pi / 4.0)
								local cx, cy = lp.x + math.cos(ang) * 4.8, lp.y + math.sin(ang) * 4.8
								local cz = M.Ground and M.Ground(cx, cy, lp.z + 1.2) or lp.z
								if math.abs(cz - lp.z) < 0.95 then
									local clear = true
									if Physics ~= nil and Physics.RayWorldIntersection ~= nil then
										local hits = {}
										local okR, nH = pcall(function()
											return Physics.RayWorldIntersection(
												{ x = lp.x, y = lp.y, z = lp.z + 1.0 },
												{ x = cx - lp.x, y = cy - lp.y, z = (cz + 1.0) - (lp.z + 1.0) },
												1, ent_all or 255, liveTgt and liveTgt.id or me.id, me.id, hits)
										end)
										if okR and type(nH) == "number" and nH > 0 then clear = false end
									end
									if clear then
										stagePt = { x = cx, y = cy, z = cz }
										break
									end
								end
							end
							if stagePt == nil then
								stagePt = (liveTgt and qtFrontOfNpcPos(liveTgt, lp)) or { x = lp.x + 1.5, y = lp.y, z = lp.z }
							end
							pcall(function() System.ExecuteCommand(string.format("goto %.2f %.2f %.2f", stagePt.x, stagePt.y, stagePt.z)) end)
							pcall(function() me:SetWorldPos(stagePt) end)
							pcall(function() if liveTgt ~= nil and M.HailLookStart ~= nil then M.HailLookStart(liveTgt, stagePt, 12.0) end end)
							qtTimer(2200, localLeg)
						end)
						return
					end
					localLeg()
				end)
			end
			local lastMeFtPos = me:GetWorldPos()
			local lastMeMoveAt = 0
			local function pollMapAck()
				waited = waited + 0.15
				local ack = qtReadAck("qtest_map_" .. stepIdx)
				-- Note: `UIAction.IsVisible("ApseMap", 0, "map")` stays true on HUD instance 0 after close;
				-- `M.apMapUi.open` tracks the actual full-screen ApseMap (`OnShow` .. `OnHide`/`OnUnload`)!
				local mapVis = (M.apMapUi ~= nil and M.apMapUi.open == true)
				if ack == nil and mapVis then
					qtEmitMapPoseNow()
				end
				local mpCur = me:GetWorldPos()
				if mpCur ~= nil and lastMeFtPos ~= nil and qtDist2d(mpCur, lastMeFtPos) > 4.0 then
					lastMeFtPos = mpCur
					lastMeMoveAt = waited
				end
				if (waited - lastFtBeat) >= 15.0 then
					lastFtBeat = waited
					qtLog(string.format("map_ft_progress step=%d waited=%.0fs mapVis=%s dist=%.1fm ack=%s",
						stepIdx, waited, tostring(mapVis), mpCur and qtDist2d(mpCur, g0) or -1, tostring(ack)))
				end
				if ack ~= nil and string.sub(tostring(ack), 1, 3) == "ok:" and mapVis and waited >= 12.0
					and (waited - lastMeMoveAt) >= 6.0 and (waited - lastEventTap) >= 6.0 then
					-- Random roadside encounter paused Fast Travel on ApseMap: choose 'Avoid / Continue' (2)
					lastEventTap = waited
					qtCmd("tap 2 80")
				end
				if ack ~= nil then
					local isOk = (string.sub(tostring(ack), 1, 3) == "ok:")
					if not mapVis or waited > (isOk and 105.0 or 32.0) then
						if mapVis then qtCmd("tap escape 70") end
						finishAfterMapClose(ack)
						return
					end
				end
				if waited > 36.0 and ack == nil then
					qtLog("WARN step " .. stepIdx .. " map_ft ack timed out; closing map")
					if mapVis then qtCmd("tap escape 70") end
					finishAfterMapClose("timeout")
					return
				end
				qtTimer(150, pollMapAck)
			end
			qtTimer(1000, pollMapAck)
		end

		if (M.AutopilotIsIndoors and M.AutopilotIsIndoors(pp)) or (M.AutopilotIsPrivate and M.AutopilotIsPrivate(pp)) then
			local ux, uy = (g0.x - pp.x) / d0, (g0.y - pp.y) / d0
			local outPt = qtVec({ x = pp.x + ux * 18.0, y = pp.y + uy * 18.0 })
			qtPilotWalkLocal(function() return outPt end, 3.0, true, 18.0, function() startMapFt() end)
		else
			startMapFt()
		end
	else
		localLeg()
	end
end

local function qtInspectClueStep(stepIdx, step, nextFn)
	qtEnsureStanding()
	local pt = qtVec(step.pos)
	if pt == nil then nextFn(); return end
	local gz = pt.z
	if step.allow_indoors then
		gz = M.Ground and M.Ground(pt.x, pt.y, pt.z) or pt.z
	else
		-- Outdoor clue: use outdoor terrain/ground near pt.z, never an upstairs bedroom floorboard overhead!
		local terZ = nil
		pcall(function() terZ = System.GetTerrainElevation({ x = pt.x, y = pt.y, z = pt.z }) end)
		if type(terZ) == "number" and terZ > 0 and math.abs(terZ - pt.z) < 4.5 then
			gz = M.Ground and M.Ground(pt.x, pt.y, terZ + 0.5) or terZ
		else
			gz = M.Ground and M.Ground(pt.x, pt.y, pt.z) or pt.z
		end
	end
	local aimRaw = step.aim_pos and qtVec(step.aim_pos) or pt
	local function resolveWalkPt()
		if step.trig_name ~= nil and step.trig_name ~= "" then
			local te = System.GetEntityByName(step.trig_name)
			if te ~= nil and te.GetWorldPos ~= nil then
				local tp = te:GetWorldPos()
				if tp ~= nil then
					return { x = tp.x, y = tp.y, z = M.Ground and M.Ground(tp.x, tp.y, tp.z) or tp.z }
				end
			end
		end
		return { x = pt.x, y = pt.y, z = gz }
	end
	local walkPt = resolveWalkPt()
	local triggerAimPt = { x = aimRaw.x, y = aimRaw.y, z = math.min(aimRaw.z, walkPt.z + 1.85) }
	qtLog(string.format("step %d inspect_clue '%s' walk=(%.2f, %.2f, %.2f) aim=(%.2f, %.2f, %.2f)",
		stepIdx, tostring(step.label), walkPt.x, walkPt.y, walkPt.z, aimRaw.x, aimRaw.y, aimRaw.z))

	local function doExamine()
		qtPilotWalkLocal(resolveWalkPt, 2.0, true, nil, function()
			walkPt = resolveWalkPt()
			qtFineAimAtPoint(triggerAimPt, 4, function()
				qtCmd(string.format("ocr_hud %d examine_prompt", stepIdx))
				qtTimer(450, function()
					qtCmd("aside_start " .. stepIdx)
					qtCmd("tap e 85")
					-- Wait 1.4s; if an InteractionTrigger near walkPt wasn't hit by raycast angle, invoke ReportUse cleanly
					qtTimer(1400, function()
						if not M.InDialog() then
							local near = System.GetEntitiesInSphere(walkPt, 4.0) or {}
							for _, tr in pairs(near) do
								local nm = tr.GetName and tostring(tr:GetName()) or ""
								if string.find(nm, "mn_") and type(tr.ReportUse) == "function" then
									qtLog("note step " .. stepIdx .. " trigger raycast assist on " .. nm)
									pcall(function() tr:ReportUse(M.Player()) end)
									break
								end
							end
						end
						-- Wait for RequestMonologue (`SayAside`) to start and finish speaking
						local w = 0
						local sawSpeak = false
						local function waitAside()
							w = w + 0.3
							if M.InDialog() then sawSpeak = true end
							if (sawSpeak and not M.InDialog() and w >= 2.0) or w >= 11.0 then
								qtTimer(500, function()
									qtCmd("aside_stop " .. stepIdx)
									qtTimer(400, nextFn)
								end)
								return
							end
							qtTimer(300, waitAside)
						end
						qtTimer(300, waitAside)
					end)
				end)
			end)
		end)
	end

	if step.test_look_at then
		qtPilotWalkLocal(resolveWalkPt, 4.4, true, nil, function()
			qtCmd(string.format("ocr_hud %d look_prompt", stepIdx))
			qtTimer(500, function()
				local cBefore = System.GetViewCameraDir()
				qtCmd("tap lalt 850")
				qtTimer(1100, function()
					local cAfter = System.GetViewCameraDir()
					local qst = (M.state and M.state.quests and M.state.quests[step.quest_id]) or {}
					qtLog(string.format("step %d look_at camera z %.3f -> %.3f premature_inspected=%s",
						stepIdx, cBefore.z or 0, cAfter.z or 0, tostring(qst.inspected == true)))
					doExamine()
				end)
			end)
		end)
	else
		doExamine()
	end
end

local function qtTalkSkaldStep(stepIdx, step, nextFn)
	local me = M.Player()
	local soul = step.soul
	local npc = qtResolveEntity(soul) or qtResolveEntity(step.fallback_soul)
	if npc == nil then
		qtLog("FAIL step " .. stepIdx .. " talk_skald entity not found: " .. tostring(soul))
		nextFn()
		return
	end

	local function launchDialogDriver()
		qtCheckFrame("step_" .. stepIdx .. "_talk", { soul })
		qtCmd("dialog_run " .. stepIdx)

		local sawOpen = (M.InDialog() == true)
		local closedTicks = 0
		local elapsed = 0
		local lastDlgBeat = 0
		local notifiedClosed = false
		local npcEntName = (npc.GetName and tostring(npc:GetName())) or tostring(soul)

		local function watchDialog()
			elapsed = elapsed + 0.25
			if (elapsed - lastDlgBeat) >= 20.0 then
				lastDlgBeat = elapsed
				qtLog(string.format("dialog_progress step=%d elapsed=%.0fs", stepIdx, elapsed))
			end
			local inDlg = M.InDialog()
			if inDlg then
				sawOpen = true
				closedTicks = 0
			elseif sawOpen and elapsed >= 1.2 then
				local twin = System.GetEntityByName("DialogTwin_" .. npcEntName) or System.GetEntityByName("DialogTwin_" .. tostring(soul))
				if twin == nil then
					closedTicks = closedTicks + 1
					if closedTicks >= 3 and not notifiedClosed then
						notifiedClosed = true
						qtCmd("dialog_closed " .. stepIdx)
					end
				end
			end

			local ack = qtReadAck("qtest_ack_" .. stepIdx)
			if ack ~= nil then
				qtLog("step " .. stepIdx .. " talk_skald done (" .. tostring(ack) .. ")")
				-- Wait until KCD2 fully tears down DialogTwin and InDialog() before starting any back-to-back Talk step!
				local settle = 0
				local function waitTearDown()
					settle = settle + 0.3
					local twinLeft = System.GetEntityByName("DialogTwin_" .. npcEntName) or System.GetEntityByName("DialogTwin_" .. tostring(soul))
					if (not M.InDialog() and twinLeft == nil and settle >= 2.1) or settle >= 8.0 then
						pcall(M.QuestFlags)
						nextFn()
						return
					end
					qtTimer(300, waitTearDown)
				end
				qtTimer(300, waitTearDown)
				return
			end
			if elapsed >= 260.0 then
				qtLog("FAIL step " .. stepIdx .. " talk_skald timed out")
				if not notifiedClosed then qtCmd("dialog_closed " .. stepIdx) end
				qtTimer(600, nextFn)
				return
			end
			qtTimer(250, watchDialog)
		end
		qtTimer(250, watchDialog)
	end

	if step.already_open_forced then
		launchDialogDriver()
		return
	end

	local function findBlockingBystander(ppNow, npNow)
		if System == nil or System.GetEntitiesInSphere == nil then return nil, 0 end
		local dx, dy = npNow.x - ppNow.x, npNow.y - ppNow.y
		local dNpc = math.sqrt(dx * dx + dy * dy)
		if dNpc < 0.15 then return nil, 0 end
		local ux, uy = dx / dNpc, dy / dNpc
		local near = System.GetEntitiesInSphere(ppNow, 3.0) or {}
		for _, other in pairs(near) do
			local onm = (other and other.GetName and tostring(other:GetName())) or ""
			if other ~= nil and other.actor ~= nil and other.id ~= me.id and other.id ~= npc.id
				and not string.find(onm, "^mn_qtest_scout") and not string.find(onm, "^DialogTwin_") then
				local hidden = false
				pcall(function() hidden = other:IsHidden() == true end)
				if not hidden and other.GetWorldPos ~= nil then
					local op = other:GetWorldPos()
					if op ~= nil then
						local ox, oy = op.x - ppNow.x, op.y - ppNow.y
						local dOth = math.sqrt(ox * ox + oy * oy)
						if dOth > 0.1 and dOth < dNpc + 0.40 then
							local proj = ox * ux + oy * uy
							local lat = ox * (-uy) + oy * ux
							if proj > -0.15 and math.abs(lat) < 0.72 then
								return other, lat
							end
						end
					end
				end
			end
		end
		return nil, 0
	end

	local function engageAndOpen(tryNum, clearTries)
		clearTries = clearTries or 0
		npc = qtResolveEntity(soul) or qtResolveEntity(step.fallback_soul) or npc
		-- Z-offset sweep: covers standing chest (1.06/1.22), bench-seated (0.90), and ground-crouched beggars (0.55/0.72)!
		local zOffsets = { 1.06, 0.55, 0.90, 1.22, 0.72 }
		local zOff = zOffsets[tryNum] or 0.98

		local function headFn()
			local cur = qtResolveEntity(soul) or npc
			if cur == nil then return nil end
			local p = cur:GetWorldPos()
			if p == nil then return nil end
			local h = { x = p.x, y = p.y, z = p.z + zOff }
			pcall(function()
				-- Note: CryEngine GetBonePos returns entity-local offset (0.25..0.55 ground beggar, 0.95 seated, 1.55 standing), NOT world Z!
				local hb = cur:GetBonePos("Bip01 Head")
				if hb and hb.z and hb.z > 0.22 and hb.z < 2.10 and tryNum == 1 then
					h = { x = p.x, y = p.y, z = p.z + math.max(0.38, hb.z - 0.10) }
				end
			end)
			return h
		end

		local function aimAndPressE()
			npc = qtResolveEntity(soul) or npc
			local npNow = npc and npc:GetWorldPos() or nil
			local ppNow = me:GetWorldPos()
			if npNow ~= nil and ppNow ~= nil and qtDist2d(ppNow, npNow) > 2.55 then
				if tryNum < 6 then
					qtLog(string.format("WARN step %d %s still %.1fm away; walking closer", stepIdx, tostring(soul), qtDist2d(ppNow, npNow)))
					engageAndOpen(tryNum + 1, clearTries)
				else
					qtLog("FAIL step " .. stepIdx .. " could not reach " .. tostring(soul))
					nextFn()
				end
				return
			end

			-- Check if a passing bystander or adjacent bench sitter is inside the raycast cylinder!
			if npNow ~= nil and ppNow ~= nil and clearTries < 6 then
				local blocker, lat = findBlockingBystander(ppNow, npNow)
				if blocker ~= nil then
					local bName = (blocker.GetName and tostring(blocker:GetName())) or "bystander"
					local strafeKey = (lat >= 0) and "d" or "a"
					qtLog(string.format("note step %d bystander %s (lat=%.2fm) occluding %s; strafing '%s' to clear",
						stepIdx, bName, lat, tostring(soul), strafeKey))
					qtCmd("tap " .. strafeKey .. " 620")
					qtTimer(750, function() engageAndOpen(tryNum, clearTries + 1) end)
					return
				end
			end

			local _, _, npcSpd = qtTrackNpcVel(npc)
			if tryNum >= 2 and npcSpd > 0.30 and npNow ~= nil and M.NpcOrder ~= nil then
				-- Walking NPC slipped past try 1: ask them to pause & face Henry cleanly instead of chasing down the street!
				pcall(function() M.NpcOrder(npc, { pos = npNow, lookAt = me, speed = "Walk", stopDist = 0.6 }) end)
			end
			pcall(M.QuestFlags)
			pcall(function() M.GrantHolder(npc) end)
			pcall(function()
				if M.HailLookStart then M.HailLookStart(npc, me:GetWorldPos(), 5.0) end
			end)
			local aimTries = (npcSpd > 0.25) and 2 or 4
			local aimStepMs = (npcSpd > 0.25) and 110 or 180
			qtFineAimAtPoint(headFn, aimTries, function()
				local dAfterAim = qtDist2d(me:GetWorldPos(), npc:GetWorldPos())
				if dAfterAim > 2.85 and tryNum < 6 then
					qtLog(string.format("WARN step %d %s walked out to %.1fm during aim; re-approaching", stepIdx, tostring(soul), dAfterAim))
					engageAndOpen(tryNum + 1, clearTries)
					return
				end
				local canTalk = false
				pcall(function() canTalk = npc.actor:CanTalk(me.id) == true end)
				qtLog(string.format("step %d pre_talk try=%d %s dist=%.2fm zOff=%.2f canTalk=%s",
					stepIdx, tryNum, tostring(soul), dAfterAim, zOff, tostring(canTalk)))
				qtCmd("pre_talk_engage " .. stepIdx)
				local polls = 0
				local npcEntName = (npc.GetName and tostring(npc:GetName())) or tostring(soul)
				local function findAnyDialogTwin()
					local rightTwin = System.GetEntityByName("DialogTwin_" .. npcEntName)
						or System.GetEntityByName("DialogTwin_" .. tostring(soul))
					if rightTwin ~= nil then return "right", rightTwin end
					if System.GetEntitiesInSphere ~= nil then
						for _, e in pairs(System.GetEntitiesInSphere(me:GetWorldPos(), 16.0) or {}) do
							local enm = (e and e.GetName and tostring(e:GetName())) or ""
							if string.find(enm, "^DialogTwin_") then
								if enm == ("DialogTwin_" .. npcEntName) or enm == ("DialogTwin_" .. tostring(soul)) then
									return "right", e
								else
									return "wrong", e
								end
							end
						end
					end
					return "none", nil
				end

				local function waitOpen()
					polls = polls + 1
					if M.InDialog() then
						-- Poll up to 2.5s for DialogTwin_* to finish spawning (never mistake a 600ms spawn delay for a bystander!)
						local twinChecks = 0
						local function verifyTwin()
							twinChecks = twinChecks + 1
							local kind, twEnt = findAnyDialogTwin()
							if kind == "right" or (kind == "none" and twinChecks >= 10 and M.InDialog()) then
								pcall(function() if M.NpcStop then M.NpcStop(npc) end end)
								qtLog(string.format("step %d dialog opened with %s on try %d (%.2fs, twin=%s)",
									stepIdx, tostring(soul), tryNum, polls * 0.15, kind))
								launchDialogDriver()
								return
							elseif kind == "wrong" then
								local wrongNm = (twEnt and twEnt.GetName and tostring(twEnt:GetName())) or "unknown"
								qtLog(string.format("WARN step %d opened bystander %s instead of %s; backing out",
									stepIdx, wrongNm, tostring(soul)))
								qtCmd("exit_wrong_dialog " .. stepIdx)
								local wExit = 0
								local function pollExitWrong()
									wExit = wExit + 0.4
									if not M.InDialog() or wExit >= 24.0 then
										local blk, blat = findBlockingBystander(me:GetWorldPos(), npc:GetWorldPos())
										local escKey = (blk ~= nil) and ((blat >= 0) and "d" or "a") or ((tryNum % 2 == 1) and "a" or "d")
										qtCmd("tap " .. escKey .. " 680")
										qtTimer(850, function() engageAndOpen(math.min(6, tryNum + 1), 0) end)
										return
									end
									qtTimer(400, pollExitWrong)
								end
								qtTimer(800, pollExitWrong)
								return
							end
							qtTimer(250, verifyTwin)
						end
						qtTimer(250, verifyTwin)
						return
					end
					if polls >= 14 then
						if tryNum < 6 then
							qtLog(string.format("WARN step %d Talk engage try %d missed; repositioning around %s", stepIdx, tryNum, tostring(soul)))
							local sideKey = (tryNum % 2 == 0) and "a" or "d"
							qtCmd("tap " .. sideKey .. " 550")
							qtTimer(700, function() engageAndOpen(tryNum + 1, clearTries) end)
						else
							qtLog("FAIL step " .. stepIdx .. " could not open Talk dialogue after 6 tries")
							nextFn()
						end
						return
					end
					qtTimer(150, waitOpen)
				end
				qtTimer(150, waitOpen)
			end)
		end

		local np = npc:GetWorldPos()
		local pp = me:GetWorldPos()
		local wantDist = (tryNum >= 2) and 1.45 or 1.75
		if np ~= nil and pp ~= nil and qtDist2d(pp, np) > (wantDist + 0.15) then
			local stepStopDist = (tryNum >= 2) and 0.85 or 0.90
			local leadM = (tryNum >= 2) and 1.32 or 1.48
			qtPilotWalkLocal(function()
				local cur = qtResolveEntity(soul) or npc
				return (cur and qtFrontOfNpcPos(cur, me:GetWorldPos(), leadM)) or np
			end, stepStopDist, true, 40.0, function() aimAndPressE() end, function(pMe)
				return qtShouldIgnoreTargetNpc(pMe, qtResolveEntity(soul) or npc)
			end)
		else
			aimAndPressE()
		end
	end

	qtTimer(200, function() engageAndOpen(1, 0) end)
end

local function qtWorldTriggerStep(stepIdx, step, nextFn)
	local pt = qtVec(step.pos)
	local kind = step.trigger_kind
	qtLog(string.format("step %d use_world_trigger %s '%s'", stepIdx, tostring(kind), tostring(step.label)))

	if kind == "chair_stakeout" then
		-- Walk down into cellar to chair and trigger 'Wait for the Noises'
		qtPilotWalkLocal(function() return pt end, 1.75, true, nil, function()
			qtFineAimAtPoint({ x = pt.x, y = pt.y, z = pt.z + 0.35 }, 4, function()
				qtCmd(string.format("ocr_hud %d chair_prompt", stepIdx))
				qtTimer(500, function()
					qtCmd("tap e 95")
					-- Invoke patched chair handler if camera ray missed narrow wooden chair frame
					qtTimer(1500, function()
						if M.CellarWaitClick and not (M.cellarWaiting and M.cellarWaiting[step.quest_id]) then
							local chairEnt = nil
							pcall(function()
								for _, e in pairs(System.GetEntitiesInSphere(pt, 2.5) or {}) do
									local nm = e.GetName and string.lower(tostring(e:GetName())) or ""
									if string.find(nm, "chair", 1, true) and not string.find(nm, "mark", 1, true) then
										chairEnt = e; break
									end
								end
							end)
							qtLog("note step " .. stepIdx .. " chair raycast assist via CellarWaitClick")
							pcall(function() M.CellarWaitClick(step.quest_id, chairEnt) end)
						end
						-- Wait until midnight cut + footsteps + Andrew walk-in opens forced confrontation (`DialogTwin_mn_double_<id>`)
						-- Ignore Henry's own `cellar_noises` SayAside monologue (`M.SelfTalking()` / no NPC `DialogTwin`)!
						local w = 0
						local lastBeat = 0
						local intruderTwinName = "DialogTwin_mn_double_" .. tostring(step.quest_id)
						local function waitIntruder()
							w = w + 0.5
							if (w - lastBeat) >= 20.0 then
								lastBeat = w
								qtLog(string.format("stakeout_progress step=%d waited=%.0fs", stepIdx, w))
							end
							local twinEnt = System.GetEntityByName(intruderTwinName)
							local selfTalking = (M.SelfTalking and M.SelfTalking()) == true
							if M.InDialog() and not selfTalking and (twinEnt ~= nil or w >= 32.0) then
								qtLog(string.format("step %d stakeout intruder dialogue opened after %.1fs (twin=%s)",
									stepIdx, w, tostring(twinEnt ~= nil)))
								nextFn()
								return
							end
							if w >= 85.0 then
								qtLog("FAIL step " .. stepIdx .. " stakeout intruder dialogue did not open in 85s")
								nextFn()
								return
							end
							qtTimer(500, waitIntruder)
						end
						qtTimer(1000, waitIntruder)
					end)
				end)
			end)
		end)
	elseif kind == "stash_loot" then
		qtPilotWalkLocal(function() return pt end, 1.8, true, 20.0, function()
			qtFineAimAtPoint({ x = pt.x, y = pt.y, z = pt.z + 0.35 }, 4, function()
				qtCmd(string.format("ocr_hud %d stash_prompt", stepIdx))
				qtTimer(500, function()
					qtCmd("tap e 90")
					qtTimer(1400, function()
						qtCmd("tap x 90")
						qtTimer(600, function()
							qtCmd("tap escape 80")
							if step.item_class and step.item_class ~= "" and M.Count(M.Player(), step.item_class) < 1 then
								qtLog("cheat loot_transfer item=" .. tostring(step.item_class))
								pcall(function() M.Player().inventory:CreateItem(step.item_class, 100, 1) end)
							end
							qtTimer(600, nextFn)
						end)
					end)
				end)
			end)
		end)
	else
		qtFineAimAtPoint(pt, 3, function()
			qtCmd("tap e 90")
			qtTimer(800, function()
				qtCmd("tap f9 80")
				qtTimer(2500, nextFn)
			end)
		end)
	end
end

local function qtCheatStep(stepIdx, step, nextFn)
	local ck = step.cheat_kind
	qtLog(string.format("cheat %s quest=%s reason=%s", tostring(ck), tostring(step.quest_id), tostring(step.reason)))
	local me = M.Player()

	if ck == "advance_clock" then
		local hrs = tonumber(step.hours) or 1.0
		pcall(function() Calendar.SetWorldTime(Calendar.GetWorldTime() + hrs * 3600.0) end)
		pcall(M.QuestFlags)
		qtTimer(1000, nextFn)
	elseif ck == "set_hour" then
		local cur = (M.HourOfDay and M.HourOfDay()) or 12.0
		local want = tonumber(step.hour) or 21.0
		local dh = (want - cur) % 24.0
		if dh > 0.25 and dh < 23.75 then
			pcall(function() Calendar.SetWorldTime(Calendar.GetWorldTime() + dh * 3600.0) end)
		end
		pcall(M.QuestFlags)
		qtTimer(2000, nextFn)
	elseif ck == "give_items" then
		local cnt = tonumber(step.count) or 1
		pcall(function() me.inventory:CreateItem(step.item_class, 100, cnt) end)
		qtTimer(600, nextFn)
	elseif ck == "lockpick_stash" then
		local pt = qtVec(step.pos)
		if pt ~= nil then
			for _, e in pairs(System.GetEntitiesInSphere(pt, 3.5) or {}) do
				if e.Unlock ~= nil then pcall(function() e:Unlock() end) end
			end
		end
		qtWorldTriggerStep(stepIdx, {
			trigger_kind = "stash_loot",
			pos = step.pos,
			item_class = step.item_class,
			label = "Open unlocked chest",
		}, nextFn)
	elseif ck == "combat_ko" then
		qtEnsureStanding()
		-- Give fleeing/hostile NPC 1.2s to start sprinting before applying sanctioned knockout
		qtTimer(1200, function()
			local tgt = qtResolveEntity(step.soul)
			if step.expected_aside_text and step.expected_aside_text ~= "" then
				qtCmd("aside_start " .. stepIdx)
			end
			if tgt ~= nil and tgt.soul ~= nil then
				pcall(function() tgt.soul:AddBuff("46683e3b-e261-412f-b402-99ee17dda62a") end) -- Unconscious buff
				pcall(function() tgt.soul:DealDamage(250, 250) end)
			end
			if step.loot_cellar_key and M.GiveCellarKey ~= nil then
				qtTimer(800, function() pcall(function() M.GiveCellarKey(step.quest_id) end) end)
			end
			if step.expected_aside_text and step.expected_aside_text ~= "" then
				local w = 0
				local sawSpeak = false
				local function waitKoAside()
					w = w + 0.3
					if M.InDialog() or (M.SelfTalking and M.SelfTalking()) then sawSpeak = true end
					if (sawSpeak and not M.InDialog() and not (M.SelfTalking and M.SelfTalking()) and w >= 2.0) or w >= 13.0 then
						qtTimer(450, function()
							qtCmd("aside_stop " .. stepIdx)
							qtTimer(400, nextFn)
						end)
						return
					end
					qtTimer(300, waitKoAside)
				end
				qtTimer(300, waitKoAside)
			else
				qtTimer(2200, nextFn)
			end
		end)
	else
		qtTimer(500, nextFn)
	end
end

local function qtAssertStep(stepIdx, step, nextFn)
	local qid = step.quest_id
	local st = (M.state and M.state.quests and M.state.quests[qid]) or {}
	local ok = true
	if step.accepted ~= nil and (st.accepted == true) ~= step.accepted then ok = false end
	if step.handed ~= nil and (st.handed == true) ~= step.handed then ok = false end
	if step.done ~= nil and (st.done == true) ~= step.done then ok = false end
	if step.how ~= nil and step.how ~= "" and tostring(st.how or "") ~= tostring(step.how) then ok = false end
	qtLog(string.format("assert %s step=%d quest=%s accepted=%s handed=%s done=%s how=%s",
		ok and "PASS" or "FAIL", stepIdx, tostring(qid),
		tostring(st.accepted), tostring(st.handed), tostring(st.done), tostring(st.how)))
	nextFn()
end

local function qtSetupStep(stepIdx, step, nextFn)
	local me = M.Player()
	-- Keep game audio & music full-volume even if a background Windows task briefly touches focus!
	pcall(function() System.ExecuteCommand("s_NoFocusVolume 1") end)
	if type(step.quest_ids) == "table" and M.QuestSwitch ~= nil then
		M.QuestSwitch(step.quest_ids, true)
	end
	pcall(M.QuestFlags)

	-- Guarantee deterministic skill-check passes when requested
	if step.player_rch ~= nil or step.player_speech ~= nil then
		local origStat = M.PlayerStat
		local origSpeech = M.SpeechStat
		if origStat ~= nil and not M.qtestOrigStat then
			M.qtestOrigStat = origStat
			M.PlayerStat = function(u, nm)
				if nm == "rch" and step.player_rch ~= nil then return tonumber(step.player_rch), "qtest" end
				return origStat(u, nm)
			end
		end
		if origSpeech ~= nil and not M.qtestOrigSpeech and step.player_speech ~= nil then
			M.qtestOrigSpeech = origSpeech
			M.SpeechStat = function(u) return tonumber(step.player_speech) end
		end
		pcall(function()
			if me.soul and me.soul.AdvanceToStatLevel then
				me.soul:AdvanceToStatLevel("speech", tonumber(step.player_speech) or 28)
				me.soul:SetState("health", 100)
				me.soul:SetState("stamina", 100)
			end
		end)
	end
	if step.player_groschen ~= nil and M.PayMoney ~= nil then
		local have = 0
		pcall(function() have = me.inventory:GetMoney() or 0 end)
		if have < step.player_groschen then
			pcall(function() M.PayMoney(step.player_groschen - have, "qtest_seed") end)
		end
	end

	local function afterDismount()
		local wantH = tonumber(step.hour) or 11.0
		local curH = (M.HourOfDay and M.HourOfDay()) or nil
		local needWind = false
		if curH ~= nil then
			if wantH >= 8.5 and wantH <= 18.5 then
				needWind = (curH < 8.5 or curH > 18.5)
			else
				needWind = math.abs(curH - wantH) > 1.5
			end
		end

		local function stageNearAnchor()
			pcall(M.QuestFlags)
			local nearSoul = step.start_near_soul
			local offsetM = tonumber(step.start_offset_m) or 22.0
			local anchor = nil
			if step.anchor_pos ~= nil then anchor = qtVec(step.anchor_pos) end
			if anchor == nil then
				local e0 = qtResolveEntity(nearSoul)
				if e0 ~= nil then anchor = e0:GetWorldPos() end
			end
			if anchor == nil and M.AutopilotResolveSoulPos ~= nil then anchor = M.AutopilotResolveSoulPos(nearSoul) end

			-- Gate on live mouse-look responsiveness so we NEVER start while a loading/time-skip screen freezes input!
			local function calibrateAndBegin(tryN)
				if type(tryN) ~= "number" then tryN = 1 end
				pcall(M.QuestFlags)
				local c0 = System.GetViewCameraDir()
				qtCmd("cal_yaw 500")
				qtTimer(550, function()
					local c1 = System.GetViewCameraDir()
					local dYaw = math.atan2(c0.x * c1.y - c0.y * c1.x, c0.x * c1.x + c0.y * c1.y)
					if math.abs(dYaw) < 0.08 and tryN < 30 then
						qtLog(string.format("waiting for live input readiness (try %d, dYaw=%.4f)...", tryN, dYaw))
						qtTimer(2000, function() calibrateAndBegin(tryN + 1) end)
						return
					end
					if math.abs(dYaw) > 0.02 then M.qtest.countsYaw = 500.0 / math.abs(dYaw) end
					local p0 = math.asin(math.max(-1, math.min(1, c1.z)))
					qtCmd("cal_pitch 250")
					qtTimer(550, function()
						local c2 = System.GetViewCameraDir()
						local p1 = math.asin(math.max(-1, math.min(1, c2.z)))
						if math.abs(p1 - p0) > 0.02 then M.qtest.countsPitch = 250.0 / math.abs(p1 - p0) end
						qtCmd(string.format("set_sens %.1f %.1f", M.qtest.countsYaw, M.qtest.countsPitch))
						qtLog(string.format("setup complete sens=(%.1f, %.1f) after %d readiness check(s)",
							M.qtest.countsYaw, M.qtest.countsPitch, tryN))
						if M.qtestRecordVideo then
							qtCmd("video_start")
						end
						qtTimer(500, nextFn)
					end)
				end)
			end

			local function pickStreetCandidates(origin, distM)
				local cands = {}
				local radii = { math.min(14.0, distM), distM }
				for _, r in ipairs(radii) do
					for i = 0, 7 do
						local ang = i * (math.pi / 4.0)
						local cx = origin.x + math.cos(ang) * r
						local cy = origin.y + math.sin(ang) * r
						local terZ = nil
						pcall(function() terZ = System.GetTerrainElevation({ x = cx, y = cy, z = origin.z }) end)
						local probeTop = (type(terZ) == "number" and terZ > 0) and (terZ + 1.35) or (origin.z + 1.50)
						local cz = M.Ground and M.Ground(cx, cy, probeTop) or (terZ or origin.z)
						local onRoof = (type(terZ) == "number" and terZ > 0 and math.abs(cz - terZ) > 1.45)
						local cand = { x = cx, y = cy, z = cz }
						local indoors = (M.AutopilotIsIndoors and M.AutopilotIsIndoors(cand)) or false
						if not indoors and not onRoof and math.abs(cz - origin.z) < 4.5 then
							cands[#cands + 1] = cand
						end
					end
				end
				return cands
			end

			if anchor ~= nil then
				pcall(function() System.ExecuteCommand(string.format("goto %.2f %.2f %.2f", anchor.x, anchor.y, anchor.z)) end)
				pcall(function() me:SetWorldPos(anchor) end)
				qtTimer(4500, function()
					local firstQid = (type(step.quest_ids) == "table" and step.quest_ids[1]) or nil
					local qObj = (firstQid and M.quests and M.quests[firstQid]) or nil
					local liveE = qtResolveEntity(nearSoul)
					local lp = (liveE and liveE:GetWorldPos()) or anchor

					-- If this quest requires its giver at a routine_day spot (e.g. Benesh Bell in the churchyard),
					-- first verify that QuestOfferable is gated OFF if he woke up away from giverSpot, then seat him
					-- at his routine_day spot before video recording starts so the scene takes place in the churchyard!
					local function proceedWithStage(lpNow)
						if step.giver_spot == nil and qtDist2d(lpNow, anchor) > 8.0 then
							pcall(function() System.ExecuteCommand(string.format("goto %.2f %.2f %.2f", lpNow.x, lpNow.y, lpNow.z)) end)
							pcall(function() me:SetWorldPos(lpNow) end)
						end
						local cands = pickStreetCandidates(lpNow, offsetM)
						local donor = (liveE and liveE.soul and liveE.soul:GetId()) or (M.AutopilotFindDonorGuid and M.AutopilotFindDonorGuid(me)) or nil
						local setupScout = nil
						if donor ~= nil and M.NpcOrder ~= nil and #cands > 0 then
							local okSc, sc = pcall(System.SpawnEntity, {
								class = "NPC",
								name = "mn_qtest_setup_scout",
								position = { x = lpNow.x, y = lpNow.y, z = lpNow.z },
								orientation = { x = 1, y = 0, z = 0 },
								properties = { guidSharedSoulId = donor, PerceptibleObjectAI = false },
							})
							if okSc and sc ~= nil then
								setupScout = sc
								sc.GetActions = function() return {} end
								pcall(function() sc:HideAttachmentMaster(0, true); sc:HideAllAttachments(0, true, true); sc:SetViewDistRatio(0); sc:SetMaterial("materials/special/nodraw") end)
							end
						end

						local function finalizeStage(bestPt)
							if setupScout ~= nil then
								pcall(function() if M.NpcStop then M.NpcStop(setupScout) end; System.RemoveEntity(setupScout.id) end)
								setupScout = nil
							end
							if bestPt == nil then
								-- Guaranteed same-navmesh fallback 4.2m in front of NPC (never an unverified roof/courtyard!)
								local fp = liveE and qtFrontOfNpcPos(liveE, { x = lpNow.x + 4.0, y = lpNow.y, z = lpNow.z }) or nil
								if fp ~= nil then
									local vx, vy = fp.x - lpNow.x, fp.y - lpNow.y
									local vl = math.sqrt(vx * vx + vy * vy)
									if vl > 0.1 then
										local sx, sy = lpNow.x + (vx / vl) * 4.2, lpNow.y + (vy / vl) * 4.2
										bestPt = { x = sx, y = sy, z = M.Ground and M.Ground(sx, sy, lpNow.z + 1.2) or lpNow.z }
									else
										bestPt = fp
									end
								else
									bestPt = { x = lpNow.x + 3.5, y = lpNow.y, z = M.Ground and M.Ground(lpNow.x + 3.5, lpNow.y, lpNow.z + 1.2) or lpNow.z }
								end
							end
							qtLog(string.format("staged Henry at (%.2f, %.2f, %.2f), %.1fm from %s",
								bestPt.x, bestPt.y, bestPt.z, qtDist2d(bestPt, lpNow), tostring(nearSoul)))
							pcall(function() System.ExecuteCommand(string.format("goto %.2f %.2f %.2f", bestPt.x, bestPt.y, bestPt.z)) end)
							pcall(function() me:SetWorldPos(bestPt) end)
							pcall(function() me:SetAngles({ x = 0, y = 0, z = 0.5 }) end)
							pcall(function() if liveE ~= nil and M.HailLookStart ~= nil then M.HailLookStart(liveE, bestPt, 14.0) end end)
							qtTimer(2500, function() calibrateAndBegin(1) end)
						end

						local function tryCandIdx(cIdx)
							if setupScout == nil or cIdx > math.min(#cands, 6) then
								finalizeStage(nil)
								return
							end
							pcall(function() setupScout:SetWorldPos(lpNow) end)
							M.NpcOrder(setupScout, { pos = cands[cIdx], speed = "Sprint", stopDist = 1.0, ground = true })
							qtTimer(2200, function()
								local sp = setupScout and setupScout:GetWorldPos() or nil
								if sp ~= nil and qtDist2d(sp, lpNow) >= 5.5 then
									finalizeStage({ x = sp.x, y = sp.y, z = M.Ground and M.Ground(sp.x, sp.y, sp.z + 0.8) or sp.z })
								else
									tryCandIdx(cIdx + 1)
								end
							end)
						end

						tryCandIdx(1)
					end

					if qObj ~= nil and qObj.giverSpot ~= nil and liveE ~= nil and M.GiverOutOfSpot ~= nil and M.GiverOutOfSpot(qObj, lp) then
						pcall(M.QuestFlags)
						local offWhileAway = (M.QuestOfferable ~= nil and M.QuestOfferable(firstQid) == true)
						qtLog(string.format("assert %s step=0 quest=%s giver_gated_out_of_spot=true dist=%.1fm offerable=%s",
							(not offWhileAway) and "PASS" or "FAIL", tostring(firstQid), qtDist2d(lp, qObj.giverSpot), tostring(offWhileAway)))
						local sx, sy = qObj.giverSpot[1], qObj.giverSpot[2]
						local spotZ = qtOutdoorGroundZ(sx, sy, anchor.z)
						local spotPt = { x = sx, y = sy, z = spotZ }
						pcall(function() liveE:SetWorldPos(spotPt) end)
						if M.NpcOrder ~= nil then
							pcall(function() M.NpcOrder(liveE, { pos = spotPt, speed = "Walk", stopDist = 0.5, ground = true }) end)
						end
						qtTimer(3500, function()
							pcall(function() if M.NpcStop ~= nil then M.NpcStop(liveE) end end)
							pcall(M.QuestFlags)
							local lpAfter = (liveE and liveE:GetWorldPos()) or spotPt
							local onInSpot = (M.QuestOfferable ~= nil and M.QuestOfferable(firstQid) == true)
							qtLog(string.format("assert %s step=0 quest=%s giver_in_spot=true dist=%.1fm offerable=%s",
								onInSpot and "PASS" or "FAIL", tostring(firstQid), qtDist2d(lpAfter, qObj.giverSpot), tostring(onInSpot)))
							proceedWithStage(lpAfter)
						end)
					elseif liveE ~= nil and anchor ~= nil and qtDist2d(lp, anchor) > 60.0 then
						-- NPC woke up far from their daytime routine anchor (e.g. baseline save predated a new
						-- scheduler_override.pak routine_day, causing Urgency="Fast" to march them 500m across town).
						-- Place them at their daytime routine anchor and let AI settle before staging Henry!
						local ax, ay = anchor.x, anchor.y
						local az = qtOutdoorGroundZ(ax, ay, anchor.z)
						local apt = { x = ax, y = ay, z = az }
						qtLog(string.format("settling %s at daytime routine anchor (%.1f, %.1f) (was %.1fm away)",
							tostring(nearSoul), ax, ay, qtDist2d(lp, anchor)))
						pcall(function() System.ExecuteCommand(string.format("goto %.2f %.2f %.2f", ax, ay, az)) end)
						pcall(function() me:SetWorldPos(apt) end)
						pcall(function() liveE:SetWorldPos(apt) end)
						qtTimer(3500, function()
							local lpAfter = (liveE and liveE:GetWorldPos()) or apt
							proceedWithStage(lpAfter)
						end)
					else
						proceedWithStage(lp)
					end
				end)
			else
				calibrateAndBegin(1)
			end
		end

		if needWind and curH ~= nil then
			-- Move 3km outside Kuttenberg's 3D AI bubble BEFORE SetWorldTime so KCD2's offline
			-- scheduler places quest NPCs at their daytime routine spots instead of marching across town!
			local farPt = { x = 698.0, y = 3287.0, z = M.Ground and M.Ground(698.0, 3287.0, 120.0) or 120.0 }
			pcall(function() System.ExecuteCommand(string.format("goto %.1f %.1f %.1f", farPt.x, farPt.y, farPt.z)) end)
			pcall(function() me:SetWorldPos(farPt) end)
			qtTimer(1800, function()
				local dh = (wantH - ((M.HourOfDay and M.HourOfDay()) or curH)) % 24.0
				qtLog(string.format("winding clock %.2f -> %.2f (+%.2fh) off-bubble", curH, wantH, dh))
				pcall(function() Calendar.SetWorldTime(Calendar.GetWorldTime() + dh * 3600.0) end)
				qtTimer(2500, stageNearAnchor)
			end)
		else
			qtLog(string.format("keeping loaded daytime hour=%.2f (want=%.2f, zero time-skip)", curH or -1, wantH))
			stageNearAnchor()
		end
	end

	local mounted = false
	pcall(function() mounted = me.human:IsMounted() end)
	if mounted then
		pcall(function() me.human:Dismount() end)
		qtTimer(4000, afterDismount)
	else
		afterDismount()
	end
end

function M.RunQuestTestPlan()
	local plan = M.qtestPlan
	if type(plan) ~= "table" or type(plan.steps) ~= "table" then
		qtLog("FAIL no qtestPlan loaded")
		qtCmd("quit_driver")
		M.AutoFlag("qtest_done")
		return
	end
	qtLog(string.format("BEGIN title=%q path=%s steps=%d", tostring(plan.title), tostring(plan.path), #plan.steps))

	local function runStep(idx)
		if idx > #plan.steps then
			qtLog("COMPLETE all " .. tostring(#plan.steps) .. " steps finished")
			if M.qtestRecordVideo then
				qtCmd("video_stop")
			end
			qtTimer(1500, function()
				qtCmd("quit_driver")
				M.AutoFlag("qtest_done")
			end)
			return
		end
		local st = plan.steps[idx]
		local op = st.op
		-- 0-based index passed to C# driver so it indexes plan["steps"][idx - 1] directly!
		local cIdx = idx - 1
		local function nxt() qtTimer(250, function() runStep(idx + 1) end) end

		if op == "setup" then qtSetupStep(cIdx, st, nxt)
		elseif op == "travel_to" then qtTravelStep(cIdx, st, nxt)
		elseif op == "inspect_clue" then qtInspectClueStep(cIdx, st, nxt)
		elseif op == "talk_skald" then qtTalkSkaldStep(cIdx, st, nxt)
		elseif op == "use_world_trigger" then qtWorldTriggerStep(cIdx, st, nxt)
		elseif op == "cheat" then qtCheatStep(cIdx, st, nxt)
		elseif op == "assert_state" then qtAssertStep(cIdx, st, nxt)
		else
			qtLog("WARN unknown op=" .. tostring(op))
			nxt()
		end
	end

	runStep(1)
end

Moonshine.Run({
	{ "load" },
	{ "waitloaded", 180, 8 },
	{ "lua", "Moonshine.RunQuestTestPlan()" },
	{ "until", "qtest_done", Moonshine.qtestTimeoutSec or 2400 },
	{ "wait", 2 },
	{ "quit" },
})
