-- Mutt Care QoL: reliable petting (auto-positioning when pet hint is visible)
-- and slope-safe feeding (positioning dropped food where Mutt can eat it without rolling).
-- Loaded by Data/Scripts/mods/moonshine_names.lua via Script.LoadScript.

local M = rawget(_G, "Moonshine")
if type(M) ~= "table" then return end

M.muttCareEnabled = (M.muttCareEnabled ~= false)
M.muttPetSeq = M.muttPetSeq or 0
M.muttPetActive = M.muttPetActive or nil
M.muttPetTickMs = 60
M.muttPetTargetDist = 0.85 -- matches dog_action.xml Petting init_align0 (0.844m directly ahead)
M.muttPetMaxSec = 3.5
M.muttPetSnapSec = 1.6
M.muttPetStallSec = 0.75

M.muttFeedListener = M.muttFeedListener or {}
M.muttFeedListenerRegistered = M.muttFeedListenerRegistered or false
M.muttFeedMenuOpen = M.muttFeedMenuOpen or false
M.muttFeedMenuOpenedAt = M.muttFeedMenuOpenedAt or 0
M.muttFeedWatchUntil = M.muttFeedWatchUntil or 0
M.muttFeedWatchRunning = false
M.muttFeedSnapshot = M.muttFeedSnapshot or {}
M.muttPinnedFoods = M.muttPinnedFoods or {}
M.muttPinnedTickRunning = false
M.muttFeedGroundOffset = 0.03
M.muttFeedPinDurationSec = 25.0

local function mcTimer(ms, fn)
	if Script ~= nil and Script.SetTimer ~= nil then
		Script.SetTimer(ms, function() pcall(fn) end)
	end
end

local function mcDist2d(a, b)
	if a == nil or b == nil then return 9999 end
	local dx = a.x - b.x
	local dy = a.y - b.y
	return math.sqrt(dx * dx + dy * dy)
end

local function mcHorizontalForward(ent)
	if ent ~= nil and ent.GetDirectionVector ~= nil then
		local ok, d = pcall(function() return ent:GetDirectionVector() end)
		if ok and d ~= nil then
			local len = math.sqrt((d.x or 0) * (d.x or 0) + (d.y or 0) * (d.y or 0))
			if len > 1e-4 then
				return { x = d.x / len, y = d.y / len }
			end
		end
	end
	if ent ~= nil and ent.GetAngles ~= nil then
		local ok, ang = pcall(function() return ent:GetAngles() end)
		if ok and ang ~= nil and ang.z ~= nil then
			return { x = -math.sin(ang.z), y = math.cos(ang.z) }
		end
	end
	return { x = 0, y = 1 }
end

local function mcRotate2d(dir, deg)
	local rad = deg * math.pi / 180.0
	local c = math.cos(rad)
	local s = math.sin(rad)
	return { x = dir.x * c - dir.y * s, y = dir.x * s + dir.y * c }
end

local function mcRayClear(fromPos, toPos, zOff)
	if fromPos == nil or toPos == nil then return true end
	if Physics == nil or Physics.RayWorldIntersection == nil then return true end
	local dx = toPos.x - fromPos.x
	local dy = toPos.y - fromPos.y
	local dz = (toPos.z + (zOff or 0.45)) - (fromPos.z + (zOff or 0.45))
	local dist = math.sqrt(dx * dx + dy * dy + dz * dz)
	if dist < 0.08 then return true end
	local ok, hit = pcall(function()
		local hits = {}
		local types = (ent_static or 1) + (ent_terrain or 0)
		local n = Physics.RayWorldIntersection(
			{ x = fromPos.x, y = fromPos.y, z = fromPos.z + (zOff or 0.45) },
			{ x = dx, y = dy, z = dz },
			1, types, nil, nil, hits
		)
		if n ~= nil and n > 0 and hits[1] ~= nil then
			local hd = nil
			if hits[1].pos ~= nil then
				local hx = hits[1].pos.x - fromPos.x
				local hy = hits[1].pos.y - fromPos.y
				local hz = hits[1].pos.z - (fromPos.z + (zOff or 0.45))
				hd = math.sqrt(hx * hx + hy * hy + hz * hz)
			else
				hd = hits[1].dist
			end
			if hd == nil or hd <= dist then return true end
		end
		return false
	end)
	if ok and hit then return false end
	return true
end

local function mcLocalSlope(x, y, gz)
	local r = 0.28
	local maxDiff = 0
	local pts = {
		{ x + r, y }, { x - r, y },
		{ x, y + r }, { x, y - r },
	}
	for i = 1, #pts do
		local z = M.Ground(pts[i][1], pts[i][2], gz + 0.5)
		local d = math.abs(z - gz)
		if d > maxDiff then maxDiff = d end
	end
	return maxDiff
end

local function mcFaceTarget(ent, targetPos)
	if ent == nil or targetPos == nil or ent.GetWorldPos == nil or ent.SetDirectionVector == nil then return end
	local p = ent:GetWorldPos()
	if p == nil then return end
	local dx = targetPos.x - p.x
	local dy = targetPos.y - p.y
	local len = math.sqrt(dx * dx + dy * dy)
	if len > 1e-3 then
		pcall(function() ent:SetDirectionVector({ x = dx / len, y = dy / len, z = 0 }) end)
	end
end

local function mcTruthy(v)
	return v == true or v == 1
end

local function mcCanBondNow(dog)
	if dog == nil or dog.dog == nil or dog.dog.CanBondNow == nil then return true end
	local ok, v = pcall(function() return mcTruthy(dog.dog:CanBondNow()) end)
	return ok and v == true
end

local function mcCallBond(dog)
	if dog == nil or dog.dog == nil or dog.dog.Bond == nil then return false end
	local ok = pcall(function() dog.dog:Bond(dog.id) end)
	return ok
end

-- =============================================================================
-- Part 1: Petting Mutt (bring Mutt into position when pet hint is visible)
-- =============================================================================

function M.MuttCanPetGuard(dog, user)
	if not M.muttCareEnabled or dog == nil or user == nil then return false end
	if user ~= M.Player() then return false end
	if not M.IsPlayerDogEntity(dog, user) then return false end
	local blocked = false
	pcall(function()
		if user.actor ~= nil then
			if user.actor.IsDead ~= nil and mcTruthy(user.actor:IsDead()) then blocked = true end
			if user.actor.IsUnconscious ~= nil and mcTruthy(user.actor:IsUnconscious()) then blocked = true end
		end
		if dog.actor ~= nil then
			if dog.actor.IsDead ~= nil and mcTruthy(dog.actor:IsDead()) then blocked = true end
			if dog.actor.IsUnconscious ~= nil and mcTruthy(dog.actor:IsUnconscious()) then blocked = true end
			if dog.actor.GetHealth ~= nil and (dog.actor:GetHealth() or 1) <= 0 then blocked = true end
		end
		if user.soul ~= nil and user.soul.IsInCombatDanger ~= nil and mcTruthy(user.soul:IsInCombatDanger()) then blocked = true end
		if user.human ~= nil then
			if user.human.IsMounted ~= nil and mcTruthy(user.human:IsMounted()) then blocked = true end
			if user.human.IsInDialog ~= nil and mcTruthy(user.human:IsInDialog()) then blocked = true end
			if user.human.IsSitting ~= nil and mcTruthy(user.human:IsSitting()) then blocked = true end
			if user.human.IsLaying ~= nil and mcTruthy(user.human:IsLaying()) then blocked = true end
			if user.human.IsOnLadder ~= nil and mcTruthy(user.human:IsOnLadder()) then blocked = true end
		end
	end)
	return not blocked
end

function M.MuttFindPetSpot(user, dog)
	local pp = user ~= nil and user.GetWorldPos ~= nil and user:GetWorldPos() or nil
	if pp == nil then return nil end
	local fwd = mcHorizontalForward(user)
	local angles = { 0, 25, -25, 50, -50, 80, -80, 120, -120 }
	local dists = { M.muttPetTargetDist, 0.98, 0.72 }
	local bestFlat, bestClear = nil, nil
	local bestFlatScore = 1e9
	for _, dist in ipairs(dists) do
		for ai, deg in ipairs(angles) do
			local dir = (deg == 0) and fwd or mcRotate2d(fwd, deg)
			local cx = pp.x + dir.x * dist
			local cy = pp.y + dir.y * dist
			local gz = M.Ground(cx, cy, pp.z + 0.6)
			local dz = math.abs(gz - pp.z)
			if dz <= 0.55 then
				local cand = { x = cx, y = cy, z = gz }
				local water = (M.StickWaterDepth ~= nil) and M.StickWaterDepth(cand) or -1000
				if water <= 0.20 and mcRayClear(pp, cand, 0.55) then
					local slope = mcLocalSlope(cx, cy, gz)
					local score = slope * 3.0 + (ai - 1) * 0.12 + math.abs(dist - M.muttPetTargetDist) * 0.4 + dz * 0.5
					if bestClear == nil then bestClear = cand end
					if slope <= 0.25 and score < bestFlatScore then
						bestFlat = cand
						bestFlatScore = score
					end
				end
			end
		end
		if bestFlat ~= nil then return bestFlat end
	end
	if bestClear ~= nil then return bestClear end
	local fx = pp.x + fwd.x * M.muttPetTargetDist
	local fy = pp.y + fwd.y * M.muttPetTargetDist
	return { x = fx, y = fy, z = M.Ground(fx, fy, pp.z + 0.5) }
end

function M.MuttPetCancel(reason)
	M.muttPetSeq = (M.muttPetSeq or 0) + 1
	if M.muttPetActive ~= nil then
		M.muttPetActive = nil
		if reason ~= nil then
			M.Log("BRIDGE mutt_pet cancel (" .. tostring(reason) .. ")")
		end
	end
end

function M.MuttUpgradePetAction(dog, user, output)
	if not M.muttCareEnabled or type(output) ~= "table" or dog == nil or user == nil then return end
	if not M.MuttCanPetGuard(dog, user) then return end
	for i = 1, #output do
		local a = output[i]
		if type(a) == "table" and (a.action == "companion_bond" or a.hint == "@ui_hud_bond") then
			a.enabled = true
			a.func = M.OnMuttPetAction
		end
	end
end

function M.MuttStartPetApproach(dog, user)
	if not M.MuttCanPetGuard(dog, user) then return false end
	local pp = user:GetWorldPos()
	local mp = dog:GetWorldPos()
	if pp == nil or mp == nil then return false end
	local target = M.MuttFindPetSpot(user, dog)
	if target == nil then return false end

	M.muttPetSeq = (M.muttPetSeq or 0) + 1
	local seq = M.muttPetSeq
	local now = M.Now()
	M.muttPetActive = {
		seq = seq,
		dog = dog,
		user = user,
		target = target,
		startPP = { x = pp.x, y = pp.y, z = pp.z },
		startedAt = now,
		lastPos = { x = mp.x, y = mp.y, z = mp.z },
		lastMovedAt = now,
		arrivedAt = nil,
		snapped = false,
		tries = 0,
	}
	M.MuttSendObjective(dog, M.dogObj.Move, M.dogPrio.RunAway, target, nil, "4s")
	M.Log(string.format("BRIDGE mutt_pet approaching target (%.2f,%.2f,%.2f) from d=%.2f",
		target.x, target.y, target.z, mcDist2d(pp, mp)))
	mcTimer(M.muttPetTickMs, function() M.MuttPetTick(seq) end)
	return true
end

function M.MuttPetFinish(seq, dog, mode)
	if M.muttPetActive ~= nil and M.muttPetActive.seq == seq then
		M.muttPetActive = nil
	end
	M.Log("BRIDGE mutt_pet bonded (" .. tostring(mode) .. ")")
	mcTimer(3500, function()
		if M.muttPetActive == nil and M.stickFetch == nil and M.MuttRestoreFree ~= nil then
			M.MuttRestoreFree()
		end
	end)
end

function M.MuttPetTick(seq)
	local st = M.muttPetActive
	if st == nil or st.seq ~= seq then return end
	local dog, user = st.dog, st.user
	if not M.MuttCanPetGuard(dog, user) then
		M.MuttPetCancel("guard")
		return
	end
	local pp = user:GetWorldPos()
	local mp = dog:GetWorldPos()
	if pp == nil or mp == nil then
		M.MuttPetCancel("no_pos")
		return
	end
	local now = M.Now()
	local elapsed = now - st.startedAt
	if elapsed > M.muttPetMaxSec then
		M.MuttPetCancel("timeout")
		if M.stickFetch == nil and M.MuttRestoreFree ~= nil then M.MuttRestoreFree() end
		return
	end
	if mcDist2d(pp, st.startPP) > 2.5 then
		M.MuttPetCancel("player_moved")
		if M.stickFetch == nil and M.MuttRestoreFree ~= nil then M.MuttRestoreFree() end
		return
	end

	-- Recompute target if Henry shifted slightly (> 0.45 m)
	if mcDist2d(pp, st.target) > 1.35 or mcDist2d(pp, st.target) < 0.45 then
		local nt = M.MuttFindPetSpot(user, dog)
		if nt ~= nil then
			st.target = nt
			if not st.snapped then
				M.MuttSendObjective(dog, M.dogObj.Move, M.dogPrio.RunAway, nt, nil, "4s")
			end
		end
	end

	if mcDist2d(mp, st.lastPos) > 0.08 then
		st.lastPos = { x = mp.x, y = mp.y, z = mp.z }
		st.lastMovedAt = now
	end

	local dTarget = mcDist2d(mp, st.target)
	local dPlayer = mcDist2d(mp, pp)
	local dzPlayer = math.abs(mp.z - pp.z)
	local canNow = mcCanBondNow(dog)
	local arrived = (dTarget <= 0.42) or (dPlayer >= 0.50 and dPlayer <= 1.25 and dzPlayer <= 0.45 and canNow)

	if arrived then
		st.arrivedAt = st.arrivedAt or now
		st.tries = st.tries + 1
		local pw = nil
		pcall(function() if XGenAIModule ~= nil and XGenAIModule.GetMyWUID ~= nil then pw = XGenAIModule.GetMyWUID(user) end end)
		M.MuttSendObjective(dog, M.dogObj.Wait, M.dogPrio.RunAway, mp, pw, "2s")
		mcFaceTarget(dog, pp)
		if canNow then
			mcCallBond(dog)
			M.MuttPetFinish(seq, dog, st.snapped and "snapped_bond" or "arrived_bond")
			return
		end
		-- If Mutt is at the spot but CanBondNow() still hasn't flipped after ~0.24s, align precisely
		if st.tries >= 4 and not st.snapped then
			st.snapped = true
			if dog.SetWorldPos ~= nil then pcall(function() dog:SetWorldPos(st.target) end) end
			mcFaceTarget(dog, pp)
			M.MuttSendObjective(dog, M.dogObj.Wait, M.dogPrio.RunAway, st.target, pw, "2s")
		elseif st.tries >= 8 then
			-- Final attempt even if CanBondNow() is still lagging
			mcCallBond(dog)
			M.MuttPetFinish(seq, dog, "forced_bond")
			return
		end
		mcTimer(M.muttPetTickMs, function() M.MuttPetTick(seq) end)
		return
	end

	-- Fallback if Mutt gets snagged on a fence/bush/slope while walking over
	local stalled = (now - st.lastMovedAt) >= M.muttPetStallSec
	if not st.snapped and (elapsed >= M.muttPetSnapSec or (elapsed >= 0.65 and stalled)) then
		st.snapped = true
		local pw = nil
		pcall(function() if XGenAIModule ~= nil and XGenAIModule.GetMyWUID ~= nil then pw = XGenAIModule.GetMyWUID(user) end end)
		if dog.SetWorldPos ~= nil then pcall(function() dog:SetWorldPos(st.target) end) end
		mcFaceTarget(dog, pp)
		M.MuttSendObjective(dog, M.dogObj.Wait, M.dogPrio.RunAway, st.target, pw, "2s")
		M.Log(string.format("BRIDGE mutt_pet snapped into position (elapsed=%.2f stalled=%s)", elapsed, tostring(stalled)))
	end

	mcTimer(M.muttPetTickMs, function() M.MuttPetTick(seq) end)
end

function M.OnMuttPetAction(dog, user, slot)
	if not M.MuttCanPetGuard(dog, user) then return end
	local pp = user:GetWorldPos()
	local mp = dog:GetWorldPos()
	if pp == nil or mp == nil then return end

	local d2d = mcDist2d(pp, mp)
	local dz = math.abs(mp.z - pp.z)
	local canNow = mcCanBondNow(dog)
	local fwd = mcHorizontalForward(user)
	local dot = 0
	if d2d > 1e-3 then
		dot = ((mp.x - pp.x) * fwd.x + (mp.y - pp.y) * fwd.y) / d2d
	end
	M.Log(string.format("BRIDGE mutt_pet pressed d=%.2f dz=%.2f dot=%.2f canNow=%s", d2d, dz, dot, tostring(canNow)))

	-- Fast path: Mutt is already directly in front of Henry at petting distance and CanBondNow() is true.
	if canNow and d2d >= 0.55 and d2d <= 1.15 and dz <= 0.35 and dot >= 0.70 then
		M.MuttPetCancel(nil)
		local seq = M.muttPetSeq
		mcFaceTarget(dog, pp)
		mcCallBond(dog)
		-- Verify after 220ms that Bond actually engaged; if CanBondNow() is still true, move Mutt into position.
		mcTimer(220, function()
			if M.muttPetSeq ~= seq or M.muttPetActive ~= nil then return end
			if M.MuttCanPetGuard(dog, user) and mcCanBondNow(dog) then
				M.Log("BRIDGE mutt_pet fast bond did not engage; moving Mutt into position")
				M.MuttStartPetApproach(dog, user)
			end
		end)
		return
	end

	M.MuttStartPetApproach(dog, user)
end

-- =============================================================================
-- Part 2: Feeding Mutt (place dropped food cleanly & prevent slope rolling)
-- =============================================================================

local function mcEntityKey(e)
	if e == nil then return nil end
	-- Always prefer entity name: in CryEngine Lua, e.id is a userdata whose tostring()
	-- wrapper address can change between GetEntitiesInSphere calls!
	if e.GetName ~= nil then
		local ok, nm = pcall(function() return e:GetName() end)
		if ok and type(nm) == "string" and nm ~= "" then return "nm:" .. nm end
	end
	if e.id ~= nil then return "id:" .. tostring(e.id) end
	return nil
end

local function mcIsPickableFoodCandidate(e)
	if e == nil then return false end
	if e == M.Player() then return false end
	if e.soul ~= nil or e.actor ~= nil then return false end
	local cls = e.class
	if cls ~= "PickableItem" and cls ~= "Item" and e.item == nil then return false end
	local nm = ""
	if e.GetName ~= nil then
		local ok, n = pcall(function() return e:GetName() end)
		if ok and type(n) == "string" then nm = n end
	end
	if nm ~= "" then
		if M.stickEntities ~= nil and M.stickEntities[nm] then return false end
		if string.find(nm, "moonshine_", 1, true) == 1 then return false end
		local low = string.lower(nm)
		-- Never capture Farkle dice, dice badges, tavern props, instruments, or weapons
		if string.find(low, "^die") ~= nil
			or string.find(low, "dice", 1, true) ~= nil
			or string.find(low, "badge", 1, true) ~= nil
			or string.find(low, "tankard", 1, true) ~= nil
			or string.find(low, "flute", 1, true) ~= nil
			or string.find(low, "lute", 1, true) ~= nil
			or string.find(low, "mace", 1, true) ~= nil
			or string.find(low, "sword", 1, true) ~= nil
			or string.find(low, "dagger", 1, true) ~= nil
			or string.find(low, "torch", 1, true) ~= nil
			or string.find(low, "cup", 1, true) ~= nil then
			return false
		end
	end
	local hidden = false
	if e.IsHidden ~= nil then
		pcall(function() hidden = mcTruthy(e:IsHidden()) end)
	end
	if hidden then return false end
	return true
end

function M.MuttFeedSnapshotNearby(me)
	M.muttFeedSnapshot = {}
	me = me or M.Player()
	if me == nil or me.GetWorldPos == nil or System == nil or System.GetEntitiesInSphere == nil then return end
	local pp = me:GetWorldPos()
	if pp == nil then return end
	local ok, ents = pcall(function() return System.GetEntitiesInSphere(pp, 8.0) end)
	if not ok or type(ents) ~= "table" then return end
	for i = 1, #ents do
		local e = ents[i]
		if mcIsPickableFoodCandidate(e) then
			local k = mcEntityKey(e)
			if k ~= nil then M.muttFeedSnapshot[k] = true end
		end
	end
end

function M.MuttFindFeedSpot(me, mutt)
	local pp = me ~= nil and me.GetWorldPos ~= nil and me:GetWorldPos() or nil
	if pp == nil then return nil end
	local mp = (mutt ~= nil and mutt.GetWorldPos ~= nil) and mutt:GetWorldPos() or nil
	local muttNear = (mp ~= nil and mcDist2d(pp, mp) <= 6.0)

	-- Prefer placing food in the direction toward Mutt if Mutt is nearby, otherwise in front of Henry.
	local baseDir = mcHorizontalForward(me)
	if muttNear then
		local dx = mp.x - pp.x
		local dy = mp.y - pp.y
		local len = math.sqrt(dx * dx + dy * dy)
		if len > 0.25 then
			baseDir = { x = dx / len, y = dy / len }
		end
	end

	local angles = { 0, 25, -25, 50, -50, 80, -80, 120, -120 }
	local dists = { 0.95, 1.15, 0.78, 1.35 }
	local bestSpot = nil
	local bestScore = 1e9

	for _, dist in ipairs(dists) do
		for ai, deg in ipairs(angles) do
			local dir = (deg == 0) and baseDir or mcRotate2d(baseDir, deg)
			local cx = pp.x + dir.x * dist
			local cy = pp.y + dir.y * dist
			local gz = M.Ground(cx, cy, pp.z + 0.65)
			local dzPlayer = math.abs(gz - pp.z)
			local dzMutt = muttNear and math.abs(gz - mp.z) or 0
			if dzPlayer <= 0.65 and dzMutt <= 0.75 then
				local cand = { x = cx, y = cy, z = gz }
				local water = (M.StickWaterDepth ~= nil) and M.StickWaterDepth(cand) or -1000
				if water <= 0.08 and mcRayClear(pp, cand, 0.45) then
					local clearMutt = (not muttNear) or mcRayClear(mp, cand, 0.40)
					if clearMutt then
						local slope = mcLocalSlope(cx, cy, gz)
						local dToMutt = muttNear and mcDist2d(cand, mp) or 0
						local score = slope * 4.0
							+ (ai - 1) * 0.18
							+ dzMutt * 0.8
							+ dzPlayer * 0.4
							+ math.abs(dist - 0.95) * 0.25
							+ dToMutt * 0.08
						if score < bestScore then
							bestScore = score
							bestSpot = cand
						end
					end
				end
			end
		end
	end

	if bestSpot ~= nil then return bestSpot end
	local fx = pp.x + baseDir.x * 0.95
	local fy = pp.y + baseDir.y * 0.95
	return { x = fx, y = fy, z = M.Ground(fx, fy, pp.z + 0.65) }
end

function M.MuttFreezeFoodAt(ent, spot, yaw)
	if ent == nil or spot == nil then return end
	local placed = { x = spot.x, y = spot.y, z = spot.z + M.muttFeedGroundOffset }
	if ent.SetWorldPos ~= nil then pcall(function() ent:SetWorldPos(placed) end) end
	if ent.SetAngles ~= nil then pcall(function() ent:SetAngles({ x = 0, y = 0, z = yaw or 0 }) end) end
	-- Keep native PickableItem physics type intact (do NOT call Physicalize PE_STATIC, which
	-- breaks KCD2's FoodDropped / dog_eatObjective AI detection). Instead zero velocity and
	-- put the rigid body to sleep; MuttPinnedTick snaps back any slope drift immediately.
	if ent.SetPhysicParams ~= nil and PHYSICPARAM_VELOCITY ~= nil then
		pcall(function() ent:SetPhysicParams(PHYSICPARAM_VELOCITY, { v = { x = 0, y = 0, z = 0 }, w = { x = 0, y = 0, z = 0 } }) end)
	end
	if ent.AwakePhysics ~= nil then
		pcall(function() ent:AwakePhysics(0) end)
	end
end

local function mcIsAlreadyPinned(k)
	for i = 1, #M.muttPinnedFoods do
		if M.muttPinnedFoods[i].key == k then return true end
	end
	return false
end

function M.MuttFeedCapture(ent)
	if not M.muttCareEnabled or not mcIsPickableFoodCandidate(ent) then return false end
	local me = M.Player()
	if me == nil or me.GetWorldPos == nil then return false end
	local busy = false
	pcall(function()
		if me.human ~= nil then
			if me.human.IsSitting ~= nil and mcTruthy(me.human:IsSitting()) then busy = true end
			if me.human.IsInDialog ~= nil and mcTruthy(me.human:IsInDialog()) then busy = true end
		end
	end)
	if busy then return false end
	local k = mcEntityKey(ent)
	if k == nil or M.muttFeedSnapshot[k] or mcIsAlreadyPinned(k) then return false end
	local pp = me:GetWorldPos()
	local ep = ent.GetWorldPos ~= nil and ent:GetWorldPos() or nil
	if pp == nil or ep == nil or mcDist2d(pp, ep) > 5.5 then return false end

	local mutt = nil
	if M.FindMutt ~= nil then
		mutt = M.FindMutt(me, 20.0)
	end
	local spot = M.MuttFindFeedSpot(me, mutt)
	if spot == nil then return false end

	local yaw = 0
	if me.GetAngles ~= nil then
		pcall(function() local a = me:GetAngles(); if a ~= nil and a.z ~= nil then yaw = a.z end end)
	end
	M.MuttFreezeFoodAt(ent, spot, yaw)

	local now = M.Now()
	local nm = nil
	if ent.GetName ~= nil then pcall(function() nm = ent:GetName() end) end
	M.muttPinnedFoods[#M.muttPinnedFoods + 1] = {
		key = k,
		ent = ent,
		id = ent.id,
		name = nm,
		spot = { x = spot.x, y = spot.y, z = spot.z },
		yaw = yaw,
		pinnedAt = now,
		untilAt = now + M.muttFeedPinDurationSec,
	}
	M.muttFeedSnapshot[k] = true
	M.Log(string.format("BRIDGE mutt_feed pinned %s at (%.2f,%.2f,%.2f)",
		tostring(nm or k), spot.x, spot.y, spot.z + M.muttFeedGroundOffset))
	M.MuttEnsurePinnedTick()
	return true
end

function M.MuttEnsurePinnedTick()
	if M.muttPinnedTickRunning then return end
	M.muttPinnedTickRunning = true
	mcTimer(50, M.MuttPinnedTick)
end

function M.MuttPinnedTick()
	if #M.muttPinnedFoods == 0 then
		M.muttPinnedTickRunning = false
		return
	end
	local now = M.Now()
	local needFast = false
	local i = 1
	while i <= #M.muttPinnedFoods do
		local rec = M.muttPinnedFoods[i]
		local live = nil
		if rec.name ~= nil and System ~= nil and System.GetEntityByName ~= nil then
			pcall(function() live = System.GetEntityByName(rec.name) end)
		end
		if live == nil and rec.id ~= nil and System ~= nil and System.GetEntity ~= nil then
			pcall(function() live = System.GetEntity(rec.id) end)
		end
		local hidden = false
		if live ~= nil and live.IsHidden ~= nil then
			pcall(function() hidden = mcTruthy(live:IsHidden()) end)
		end
		if live == nil or hidden or now > rec.untilAt then
			table.remove(M.muttPinnedFoods, i)
		else
			local ep = live.GetWorldPos ~= nil and live:GetWorldPos() or nil
			if ep ~= nil then
				local targetZ = rec.spot.z + M.muttFeedGroundOffset
				local dx = ep.x - rec.spot.x
				local dy = ep.y - rec.spot.y
				local dz = ep.z - targetZ
				if (dx * dx + dy * dy + dz * dz) > (0.025 * 0.025) then
					M.MuttFreezeFoodAt(live, rec.spot, rec.yaw)
				end
			end
			if (now - rec.pinnedAt) < 1.5 then needFast = true end
			i = i + 1
		end
	end
	if #M.muttPinnedFoods == 0 then
		M.muttPinnedTickRunning = false
		return
	end
	mcTimer(needFast and 50 or 200, M.MuttPinnedTick)
end

function M.MuttFeedScanNearby()
	local me = M.Player()
	if me == nil or me.GetWorldPos == nil or System == nil or System.GetEntitiesInSphere == nil then return 0 end
	local pp = me:GetWorldPos()
	if pp == nil then return 0 end
	local ok, ents = pcall(function() return System.GetEntitiesInSphere(pp, 5.5) end)
	if not ok or type(ents) ~= "table" then return 0 end
	local found = 0
	for i = 1, #ents do
		if M.MuttFeedCapture(ents[i]) then found = found + 1 end
	end
	return found
end

function M.MuttFeedStartWatch(durSec)
	M.muttFeedWatchUntil = math.max(M.muttFeedWatchUntil or 0, M.Now() + (durSec or 4.0))
	if M.muttFeedWatchRunning then return end
	M.muttFeedWatchRunning = true
	mcTimer(50, M.MuttFeedWatchTick)
end

function M.MuttFeedWatchTick()
	if not M.muttCareEnabled or (not M.muttFeedMenuOpen and M.Now() > (M.muttFeedWatchUntil or 0)) then
		M.muttFeedWatchRunning = false
		return
	end
	M.MuttFeedScanNearby()
	mcTimer(50, M.MuttFeedWatchTick)
end

function M.muttFeedListener:OnMuttFeedUiEvent(element, instance, event, args)
	if not M.muttCareEnabled then return end
	local ev = tostring(event or "")
	if ev == "OnOpened" then
		local me = M.Player()
		local busy = false
		pcall(function()
			if me ~= nil and me.human ~= nil then
				if me.human.IsSitting ~= nil and mcTruthy(me.human:IsSitting()) then busy = true end
				if me.human.IsInDialog ~= nil and mcTruthy(me.human:IsInDialog()) then busy = true end
			end
		end)
		if busy then return end
		local mutt = (M.FindMutt ~= nil) and M.FindMutt(me, 20.0) or nil
		if mutt ~= nil then
			M.muttFeedMenuOpen = true
			M.muttFeedMenuOpenedAt = M.Now()
			M.MuttFeedSnapshotNearby(me)
			M.Log("BRIDGE mutt_feed menu opened; snapshotted nearby PickableItems")
		end
	elseif ev == "OnDoubleClicked" or ev == "OnAmountDialogConfirmClicked" then
		if M.muttFeedMenuOpen or (M.Now() - (M.muttFeedMenuOpenedAt or 0)) < 60.0 then
			M.MuttFeedStartWatch(4.0)
		end
	elseif ev == "OnClosed" then
		if M.muttFeedMenuOpen or (M.Now() - (M.muttFeedMenuOpenedAt or 0)) < 60.0 then
			M.muttFeedMenuOpen = false
			M.MuttFeedStartWatch(4.0)
			M.MuttFeedScanNearby()
		end
	end
end

function M.MuttCareInstall()
	if not M.muttFeedListenerRegistered and UIAction ~= nil and UIAction.RegisterElementListener ~= nil then
		local ok = pcall(function()
			UIAction.RegisterElementListener(M.muttFeedListener, "ItemSelection", -1, "", "OnMuttFeedUiEvent")
		end)
		if ok then
			M.muttFeedListenerRegistered = true
			M.Log("BRIDGE mutt_feed listener registered on ItemSelection")
		end
	end
	local pi = rawget(_G, "PickableItem")
	if type(pi) == "table" and not pi.moonshineFeedPatched then
		local basePhys = pi.OnEnablePhysics
		pi.moonshineFeedPatched = true
		pi.OnEnablePhysics = function(self, ...)
			if type(basePhys) == "function" then basePhys(self, ...) end
			if M.muttCareEnabled and (M.muttFeedMenuOpen or M.Now() <= (M.muttFeedWatchUntil or 0)) then
				pcall(M.MuttFeedCapture, self)
			end
		end
	end
end

pcall(M.MuttCareInstall)
