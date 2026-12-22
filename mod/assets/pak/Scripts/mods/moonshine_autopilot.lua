-- On-foot Autopilot Travel for Moonshine (Tier 1 + Tier 2 + automated quest testing).
-- Loaded by Data/Scripts/mods/moonshine_names.lua via Script.LoadScript.

local M = rawget(_G, "Moonshine")
if type(M) ~= "table" then return end

M.apXml = "Libs/Config/moonshine_autopilot_input.xml"
M.apMainMap = "moonshine_ap_main"
M.apActiveMap = "moonshine_ap_active"
M.apPickerMap = "moonshine_ap_picker"
M.apMapScreenMap = "moonshine_ap_map"
M.apDevMap = "moonshine_ap_dev"
M.apHudElem = "MoonshineAutopilotHud"
M.apInputDevice = "kb" -- "kb" | "xbox" | "ps"
M.apCfgPaths = {
	"mods/moonshine_names/autopilot.cfg",
	"autopilot.cfg",
}

M.apPrivateLabels = {
	"prohibited",
}
M.apIndoorGraceSec = 5.5

M.apConfig = {
	enabled = true,
	show_hints = true,
	key = "n",
}
M.apTier2Enabled = nil -- nil = defer to Tier 1 config; boolean = Tier 2 companion app override
M.apMapsLoaded = false
M.apListenerId = nil
M.apSprintHeld = false
M.apWalkToggle = false
M.apLbHeld = false
M.apTrigDown = false
M.apTrigAt = -1
M.apTrigOpenedPicker = false
M.apVoiceListening = false
M.apSeq = 0
M.apGuideDonorGuid = nil
M.apRecentNpcs = {}
M.apMapCache = {
	checkpoint = nil,
	questMarkers = {},
	parsedQuestMarkers = {},
	questTimes = {},
	poiMarkers = {},
	lastSyncedCounts = "",
}
M.apQuestLogListener = {}
M.apQuestLogRegistered = false
M.apMapUi = {
	open = false,
	instanceId = nil,
	cursorOnMap = true,
	hoveredText = nil,
	hoveredFastTravel = nil,
	lastEventAt = 0,
	pendingTarget = nil,
	launchGen = 0,
	fadeAnchored = false,
	openedCount = 0,
	closedAt = 0,
	blockReason = nil,
	placedMarker = false,
	prevCheckpoint = nil,
}
M.apQuestTouchCounter = 0
M.apQuestTouchSeq = {}
M.apQuestDigests = {}
M.apLastUpdatedQuestId = nil
M.apWatcherGen = 0
M.apPicker = {
	open = false,
	items = {},
	idx = 1,
	scroll = 1,
	visibleRows = 5,
	gen = 0,
	lastStickAt = 0,
}
M.ap = {
	active = false,
	gen = 0,
	guide = nil,
	guideName = nil,
	orderToken = nil,
	followedOnce = false,
	guideArrived = false,
	startedAt = 0,
	targetPos = nil,
	targetEntity = nil,
	areaRadius = 0,
	stopDist = 3.8,
	label = "Destination",
	allowIndoors = false,
	allowPrivate = false,
	lastHealth = nil,
	lastPos = nil,
	lastProgressAt = 0,
	indoorsSince = nil,
	trespassLogged = false,
	ambientBarkLogged = false,
	userCancelled = false,
	recoveries = 0,
	maxRecoveries = 3,
	lastRecoverAt = 0,
	followLostAt = nil,
	followArmed = false,
	guideHold = false,
	lastGuideSpeed = nil,
	moveEpoch = 0,
	legMode = "direct",
	legPos = nil,
	legTryIdx = 0,
	legFailCount = 0,
	guideStartPos = nil,
	guideLastPos = nil,
	guideLastProgressAt = 0,
	onArrived = nil,
	onStopped = nil,
	onFailed = nil,
}

local function apNow()
	if M.Now ~= nil then return M.Now() end
	return os.clock()
end

local function apBool(v)
	return v == true or v == 1
end

local function apLog(msg)
	if M.Log ~= nil then M.Log(msg) end
end

local function apDist2d(a, b)
	if a == nil or b == nil then return 1e9 end
	local dx = (a.x or a[1] or 0) - (b.x or b[1] or 0)
	local dy = (a.y or a[2] or 0) - (b.y or b[2] or 0)
	return math.sqrt(dx * dx + dy * dy)
end

local function apVec(p)
	if p == nil then return nil end
	local x = tonumber(p.x or p[1])
	local y = tonumber(p.y or p[2])
	local z = tonumber(p.z or p[3])
	if x == nil or y == nil then return nil end
	if z == nil then
		local gz = nil
		if System ~= nil and System.GetTerrainElevation ~= nil then
			pcall(function() gz = System.GetTerrainElevation({ x = x, y = y, z = 0 }) end)
		end
		z = gz or 0
	end
	return { x = x, y = y, z = z }
end

local function apBearing(from, to)
	if from == nil or to == nil then return "" end
	local dx = (to.x or 0) - (from.x or 0)
	local dy = (to.y or 0) - (from.y or 0)
	if math.abs(dx) < 0.01 and math.abs(dy) < 0.01 then return "" end
	if M.Compass ~= nil then
		local _, dir = M.Compass(dx, dy)
		return dir or ""
	end
	return ""
end

local function apBanner(text)
	if Game == nil or Game.SendInfoText == nil then return end
	pcall(function() Game.SendInfoText(text, true, nil, 3.0) end)
end

local function apEscapeHtml(s)
	s = tostring(s or "")
	s = string.gsub(s, "&", "&amp;")
	s = string.gsub(s, "<", "&lt;")
	s = string.gsub(s, ">", "&gt;")
	return s
end

-- ---- Configuration & Enable State -------------------------------------------

function M.AutopilotParseConfig(txt)
	local cfg = { enabled = true, show_hints = true, key = "n" }
	if type(txt) ~= "string" or txt == "" then return cfg end
	for line in string.gmatch(txt, "[^\r\n]+") do
		local clean = string.gsub(line, "#.*$", "")
		local k, v = string.match(clean, "^%s*([%w_]+)%s*=%s*(.-)%s*$")
		if k ~= nil and v ~= nil then
			k = string.lower(k)
			local lv = string.lower(v)
			if k == "enabled" then
				cfg.enabled = not (lv == "false" or lv == "0" or lv == "off" or lv == "no")
			elseif k == "show_hints" then
				cfg.show_hints = not (lv == "false" or lv == "0" or lv == "off" or lv == "no")
			elseif k == "key" and v ~= "" then
				cfg.key = lv
			end
		end
	end
	return cfg
end

function M.AutopilotLoadConfig()
	local txt = nil
	if System ~= nil and System.LoadTextFile ~= nil then
		local prevHold = M.diskHold
		local diskSwitched = false
		if M.Disk ~= nil then
			M.diskHold = true
			pcall(function() M.Disk(1, true); diskSwitched = true end)
		end
		for _, path in ipairs(M.apCfgPaths) do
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
	M.apConfig = M.AutopilotParseConfig(txt)
	apLog("BRIDGE autopilot config enabled=" .. tostring(M.apConfig.enabled)
		.. " hints=" .. tostring(M.apConfig.show_hints)
		.. " key=" .. tostring(M.apConfig.key))
	return M.apConfig
end

function M.AutopilotIsEnabled()
	if M.apTier2Enabled ~= nil then return M.apTier2Enabled == true end
	return M.apConfig == nil or M.apConfig.enabled ~= false
end

function M.AutopilotSetEnabled(on)
	local b = (on == true or on == 1 or on == "true" or on == "1")
	M.apTier2Enabled = b
	apLog("BRIDGE autopilot tier2_enabled=" .. tostring(b))
	if not b then
		if M.ap.active then M.AutopilotStop("disabled") end
		M.AutopilotPickerClose()
		M.AutopilotHudHide()
	end
end

-- ---- Scaleform HUD ----------------------------------------------------------

function M.AutopilotHudShow(html, bgScaleY, alpha)
	local UI = rawget(_G, "UIAction")
	if UI == nil then return end
	local h = tonumber(bgScaleY) or 40
	local topY = -(270 + h)
	pcall(function()
		if UI.ShowElement ~= nil then UI.ShowElement(M.apHudElem, 0) end
		if UI.SetVariable ~= nil then
			UI.SetVariable(M.apHudElem, 0, "barVisible", false)
			UI.SetVariable(M.apHudElem, 0, "panelVisible", true)
			UI.SetVariable(M.apHudElem, 0, "panelAlpha", alpha or 95)
			UI.SetVariable(M.apHudElem, 0, "bgY", topY)
			UI.SetVariable(M.apHudElem, 0, "bgScaleY", h)
			UI.SetVariable(M.apHudElem, 0, "bodyY", topY + 6)
			UI.SetVariable(M.apHudElem, 0, "bodyHtml", html or "")
		end
	end)
end

function M.AutopilotSetInputDevice(dev)
	if dev ~= "kb" and dev ~= "xbox" and dev ~= "ps" then return end
	if M.apInputDevice == dev then return end
	M.apInputDevice = dev
	if M.apMapUi and M.apMapUi.open then
		M.AutopilotRenderHud()
	end
end

function M.AutopilotMapBarShow(html, _alpha, groupX)
	local UI = rawget(_G, "UIAction")
	if UI == nil then return end
	local isXbox = (M.apInputDevice == "xbox")
	local isPs = (M.apInputDevice == "ps")
	local isKb = not isXbox and not isPs
	pcall(function()
		if UI.ShowElement ~= nil then UI.ShowElement(M.apHudElem, 0) end
		if UI.SetVariable ~= nil then
			UI.SetVariable(M.apHudElem, 0, "panelVisible", false)
			UI.SetVariable(M.apHudElem, 0, "barVisible", true)
			UI.SetVariable(M.apHudElem, 0, "barGroupX", groupX or -64)
			UI.SetVariable(M.apHudElem, 0, "barIconKb", isKb)
			UI.SetVariable(M.apHudElem, 0, "barIconXbox", isXbox)
			UI.SetVariable(M.apHudElem, 0, "barIconPs", isPs)
			UI.SetVariable(M.apHudElem, 0, "barHtml", html or "")
		end
	end)
end

function M.AutopilotShowMapToast(msg, holdMs)
	local UI = rawget(_G, "UIAction")
	if UI == nil then return end
	local html = "<p align='center'><font face='DefaultFont' size='24' color='#FFF5DC'>" .. apEscapeHtml(msg) .. "</font></p>"
	pcall(function()
		if UI.ShowElement ~= nil then UI.ShowElement(M.apHudElem, 0) end
		if UI.SetVariable ~= nil then
			UI.SetVariable(M.apHudElem, 0, "toastHtml", html)
		end
		if UI.CallFunction ~= nil then
			UI.CallFunction(M.apHudElem, 0, "ShowMapToast", tonumber(holdMs) or 2200)
		end
	end)
end

function M.AutopilotHideMapToast()
	local UI = rawget(_G, "UIAction")
	if UI == nil then return end
	pcall(function()
		if UI.CallFunction ~= nil then UI.CallFunction(M.apHudElem, 0, "HideMapToast") end
		if UI.SetVariable ~= nil then UI.SetVariable(M.apHudElem, 0, "toastVisible", false) end
	end)
end

function M.AutopilotHudHide()
	local UI = rawget(_G, "UIAction")
	if UI == nil then return end
	M.AutopilotHideMapToast()
	pcall(function()
		if UI.SetVariable ~= nil then
			UI.SetVariable(M.apHudElem, 0, "panelVisible", false)
			UI.SetVariable(M.apHudElem, 0, "barVisible", false)
		end
		if UI.HideElement ~= nil then UI.HideElement(M.apHudElem, 0) end
	end)
end

local function apTruncate(s, maxLen)
	s = tostring(s or "")
	if #s <= maxLen then return s end
	if maxLen <= 3 then return string.sub(s, 1, maxLen) end
	return string.sub(s, 1, maxLen - 3) .. "..."
end

function M.AutopilotShowNotice(text, _duration)
	apLog("BRIDGE autopilot notice: " .. tostring(text or ""))
end

function M.AutopilotRenderHud()
	if not M.AutopilotIsEnabled() then
		M.AutopilotHudHide()
		return
	end
	if M.apVoiceListening then
		local html = "<p align='right'><font face='DefaultFont' size='18' color='#9EE493'>Listening: say \"Walk to ...\"</font></p>"
		M.AutopilotHudShow(html, 44, 98)
		return
	end
	if M.apMapUi and M.apMapUi.open then
		if M.apMapUi.hoveredFastTravel ~= nil or M.apMapUi.cursorOnMap == false then
			M.AutopilotHudHide()
			return
		end
		if M.apMapUi.blockReason ~= nil then
			local html = "<p align='left'><font face='DefaultFont' size='20' color='#B8B2A8'>Walk here</font></p>"
			M.AutopilotMapBarShow(html, 40, -65)
			return
		end
		if M.apMapUi.pendingTarget ~= nil then
			local html = "<p align='left'><font face='DefaultFont' size='20' color='#FFFFFF'>Walk here - Close map to start</font></p>"
			M.AutopilotMapBarShow(html, 100, -165)
			return
		end
		local html = "<p align='left'><font face='DefaultFont' size='20' color='#FFFFFF'>Walk here</font></p>"
		M.AutopilotMapBarShow(html, 100, -65)
		return
	end
	if M.apPicker.open then
		local items = M.apPicker.items or {}
		local total = #items
		if total == 0 then
			local lines = {
				"<p align='left'><font face='DefaultFont' size='18' color='#FFECA5'>Travel Destinations</font></p>",
				"<p align='left'><font face='DefaultFont' size='16' color='#D8D0C0'>No recent quest objectives</font></p>",
				"<p align='left'><font face='DefaultFont' size='14' color='#B8AC92'>Open Map (M) once to sync</font></p>",
				"<p align='left'><font face='DefaultFont' size='14' color='#CFC5B0'>[B / Esc] Close</font></p>",
			}
			M.AutopilotHudShow(table.concat(lines, ""), 4 * 27 + 22, 98)
			return
		end
		local vis = M.apPicker.visibleRows or 5
		local scroll = math.max(1, math.min(M.apPicker.scroll or 1, math.max(1, total - vis + 1)))
		M.apPicker.scroll = scroll
		local last = math.min(total, scroll + vis - 1)
		local arrows = ""
		if scroll > 1 and last < total then
			arrows = " [^/v]"
		elseif scroll > 1 then
			arrows = " [^]"
		elseif last < total then
			arrows = " [v]"
		end
		local lines = {
			string.format(
				"<p align='left'><font face='DefaultFont' size='18' color='#FFECA5'>Travel Destinations (%d/%d)%s</font></p>",
				M.apPicker.idx or 1, total, apEscapeHtml(arrows)
			)
		}
		for i = scroll, last do
			local item = items[i]
			local sel = (i == M.apPicker.idx)
			local col = sel and "#FFFFFF" or "#D8D0C0"
			local prefix = sel and "&gt; " or "  "
			local meta = string.format("%.0fm %s", item.dist or 0, item.bearing or "")
			local lbl = apTruncate(item.label, 36)
			local rowNum = (i - scroll) + 1
			lines[#lines + 1] = string.format(
				"<p align='left'><font face='DefaultFont' size='16' color='%s'>%s%d. %s </font><font face='DefaultFont' size='14' color='#B8AC92'>(%s)</font></p>",
				col, prefix, rowNum, apEscapeHtml(lbl), apEscapeHtml(meta)
			)
		end
		lines[#lines + 1] = "<p align='left'><font face='DefaultFont' size='14' color='#CFC5B0'>[A / Enter] Walk  ·  [B / Esc] Close</font></p>"
		local totalLines = #lines
		local h = math.min(240, math.max(88, totalLines * 27 + 18))
		M.AutopilotHudShow(table.concat(lines, ""), h, 98)
		return
	end
	M.AutopilotHudHide()
end

-- ---- ActionMaps -------------------------------------------------------------

function M.AutopilotEnableMap(name, on)
	if ActionMapManager == nil or ActionMapManager.EnableActionMap == nil then return false end
	local ok = pcall(function() ActionMapManager.EnableActionMap(name, on == true) end)
	return ok
end

function M.AutopilotArmMaps(who)
	if ActionMapManager == nil then return false end
	if not M.apMapsLoaded then
		if ActionMapManager.LoadFromXML == nil then return false end
		local ok, err = pcall(function() ActionMapManager.LoadFromXML(M.apXml) end)
		if not ok then
			apLog("BRIDGE autopilot LoadFromXML raised " .. tostring(err))
			return false
		end
		M.apMapsLoaded = true
	end
	if who == nil or who.id == nil then
		who = M.Player ~= nil and M.Player() or rawget(_G, "player")
	end
	if who ~= nil and who.id ~= nil and ActionMapManager.SetActionListener ~= nil and M.apListenerId ~= who.id then
		for _, nm in ipairs({ M.apMainMap, M.apActiveMap, M.apPickerMap, M.apMapScreenMap, M.apDevMap }) do
			pcall(function() ActionMapManager.SetActionListener(nm, who.id) end)
		end
		M.apListenerId = who.id
	end
	M.AutopilotEnableMap(M.apMainMap, M.AutopilotIsEnabled())
	M.AutopilotEnableMap(M.apDevMap, M.AutopilotIsEnabled())
	M.AutopilotEnableMap(M.apActiveMap, M.ap.active == true and not (M.apMapUi ~= nil and M.apMapUi.open == true))
	M.AutopilotEnableMap(M.apPickerMap, M.apPicker.open == true)
	M.AutopilotEnableMap(M.apMapScreenMap, M.apMapUi ~= nil and M.apMapUi.open == true)
	if not M.apQuestLogRegistered and UIAction ~= nil and UIAction.RegisterElementListener ~= nil then
		M.apQuestLogListener.OnQuestLogEvent = function()
			pcall(M.AutopilotSyncVanillaQuests)
		end
		local ok = pcall(function()
			UIAction.RegisterElementListener(M.apQuestLogListener, "ApseQuestLogList", -1, "", "OnQuestLogEvent")
		end)
		if ok then M.apQuestLogRegistered = true end
	end
	return true
end

-- ---- Safety Predicates ------------------------------------------------------

function M.AutopilotIsIndoors(pos)
	if pos == nil then return false end
	if M.Indoors ~= nil then
		local res = M.Indoors(pos)
		if res ~= nil then return res == true end
	end
	if XGenAIModule ~= nil and XGenAIModule.IsPointInAreaWithLabel ~= nil then
		local ok, r = pcall(function() return XGenAIModule.IsPointInAreaWithLabel(pos, "interior") end)
		if ok then return r == true end
	end
	return false
end

function M.AutopilotIsPrivate(pos)
	if pos == nil or XGenAIModule == nil or XGenAIModule.IsPointInAreaWithLabel == nil then
		return false
	end
	for _, lbl in ipairs(M.apPrivateLabels) do
		local ok, inside = pcall(function() return XGenAIModule.IsPointInAreaWithLabel(pos, lbl) end)
		if ok and inside == true then return true, lbl end
	end
	return false
end

function M.AutopilotIsMounted(me)
	if me == nil then return false end
	local mounted = false
	pcall(function()
		if me.human ~= nil and me.human.IsMounted ~= nil then
			mounted = apBool(me.human:IsMounted())
		end
	end)
	if not mounted then
		pcall(function()
			if me.soul ~= nil and me.soul.GetState ~= nil then
				mounted = apBool(me.soul:GetState("IsOnHorse"))
			end
		end)
	end
	return mounted
end

function M.AutopilotIsBlockedState(me, opts)
	if me == nil then return "no_player" end
	if M.AutopilotIsMounted(me) then return "mounted" end
	if M.active then return "dialog" end
	if M.InDialog ~= nil and M.InDialog() then
		local keepWalk = (type(opts) == "table" and opts.activeWalk == true and opts.isFollowing == true)
		if not keepWalk then return "dialog" end
	end
	local sitting = false
	pcall(function()
		if me.human ~= nil and me.human.IsSitting ~= nil and apBool(me.human:IsSitting()) then sitting = true end
		if me.human ~= nil and me.human.IsLaying ~= nil and apBool(me.human:IsLaying()) then sitting = true end
		if me.human ~= nil and me.human.IsOnLadder ~= nil and apBool(me.human:IsOnLadder()) then sitting = true end
	end)
	if sitting then return "stance" end
	local crouching = false
	pcall(function()
		if me.soul ~= nil and me.soul.IsPotentialStealth ~= nil and apBool(me.soul:IsPotentialStealth()) then
			crouching = true
		end
	end)
	if crouching then return "stealth" end
	return nil
end

function M.AutopilotIsInDanger(me)
	if me == nil or me.soul == nil then return false end
	local combat = false
	pcall(function()
		if me.soul.IsInCombatDanger ~= nil and apBool(me.soul:IsInCombatDanger()) then combat = true end
		if not combat and me.soul.IsInCombatMode ~= nil and apBool(me.soul:IsInCombatMode()) then combat = true end
		if not combat and me.soul.IsInTenseCircumstance ~= nil and apBool(me.soul:IsInTenseCircumstance()) then combat = true end
	end)
	if combat then return true, "combat" end
	local hp = nil
	pcall(function() if me.soul.GetState ~= nil then hp = tonumber(me.soul:GetState("health")) end end)
	if hp ~= nil and M.ap.lastHealth ~= nil and hp < M.ap.lastHealth - 0.5 then
		return true, "damage"
	end
	if hp ~= nil then M.ap.lastHealth = hp end
	local pp = me.GetWorldPos ~= nil and me:GetWorldPos() or nil
	if pp ~= nil and System ~= nil and System.GetEntitiesInSphere ~= nil then
		local ok, near = pcall(function() return System.GetEntitiesInSphere(pp, 24.0) end)
		if ok and type(near) == "table" then
			for _, e in pairs(near) do
				if e ~= me and e.soul ~= nil and e.actor ~= nil then
					local dead = false
					pcall(function() if e.actor.IsDead ~= nil then dead = apBool(e.actor:IsDead()) end end)
					if not dead then
						local host = false
						pcall(function()
							if e.soul.IsInCombatMode ~= nil and apBool(e.soul:IsInCombatMode()) then host = true end
							if not host and e.soul.IsInCombatDanger ~= nil and apBool(e.soul:IsInCombatDanger()) then host = true end
						end)
						if host then return true, "hostile" end
					end
				end
			end
		end
	end
	return false
end

function M.AutopilotCliffAhead(me, pp)
	if me == nil or pp == nil then return false end
	local inAir = false
	pcall(function()
		if me.soul ~= nil and me.soul.IsInAir ~= nil then inAir = apBool(me.soul:IsInAir()) end
	end)
	if inAir then return true, "air" end
	if M.ap.lastPos ~= nil and (M.ap.lastPos.z - pp.z) > 1.8 then
		return true, "drop"
	end
	if M.AutopilotIsIndoors(pp) then return false end

	-- NavMesh guide check: if our active guide is nearby, trust its walkable 3D elevation.
	local gp = (M.ap.guide ~= nil and M.ap.guide.GetWorldPos ~= nil) and M.ap.guide:GetWorldPos() or nil
	if gp ~= nil and apDist2d(pp, gp) <= 6.0 then
		if (pp.z - gp.z) > 2.8 then
			return true, "cliff"
		end
		if math.abs(pp.z - gp.z) <= 2.0 then
			return false
		end
	end

	-- Bridge-safe terrain fallback: if Henry is elevated above the heightfield (bridge/rampart/gatehouse),
	-- skip raw heightfield comparison so moats/riverbeds underneath do not trigger false cliffs.
	if System ~= nil and System.GetTerrainElevation ~= nil and me.GetDirectionVector ~= nil then
		local okTz, tz = pcall(function() return System.GetTerrainElevation({ x = pp.x, y = pp.y, z = pp.z }) end)
		if not okTz or type(tz) ~= "number" then return false end
		if (pp.z - tz) > 0.75 then return false end
		if math.abs(pp.z - tz) <= 0.75 then
			local dir = nil
			pcall(function() dir = me:GetDirectionVector() end)
			if dir ~= nil then
				local fl = math.sqrt((dir.x or 0)^2 + (dir.y or 0)^2)
				if fl > 1e-4 then
					local ax = pp.x + (dir.x / fl) * 2.0
					local ay = pp.y + (dir.y / fl) * 2.0
					local okZ, az = pcall(function() return System.GetTerrainElevation({ x = ax, y = ay, z = pp.z }) end)
					if okZ and type(az) == "number" and (tz - az) > 2.8 then
						return true, "cliff"
					end
				end
			end
		end
	end
	return false
end

function M.AutopilotAreaEdgeReached(pp, targetPos, areaRadius, stopDist)
	if pp == nil or targetPos == nil then return false end
	local d = apDist2d(pp, targetPos)
	local r = tonumber(areaRadius) or 0
	local s = tonumber(stopDist) or 3.8
	local eff = s
	if r > 0 then
		eff = math.max(s, math.max(2.0, r - 1.5))
	end
	return d <= eff
end

-- ---- Objective & Shortlist Discovery ----------------------------------------

function M.AutopilotNoteNpc(soul, label)
	if type(soul) ~= "string" or soul == "" then return end
	local disp = label
	if (disp == nil or disp == "") and M.soulNames ~= nil then disp = M.soulNames[soul] end
	if disp == nil or disp == "" then disp = soul end
	local kept = { { soul = soul, label = disp, t = apNow() } }
	for _, r in ipairs(M.apRecentNpcs) do
		if r.soul ~= soul and #kept < 6 then kept[#kept + 1] = r end
	end
	M.apRecentNpcs = kept
end

function M.AutopilotParseQuestMarkers(arr)
	local out = {}
	if type(arr) ~= "table" or #arr < 9 then return out end
	local i = 1
	local n = #arr
	while i + 8 <= n do
		local uiName = arr[i]
		local questName = arr[i + 1]
		local questType = tonumber(arr[i + 2]) or 0
		local levelId = tonumber(arr[i + 3]) or 0
		local trackingId = tonumber(arr[i + 4]) or 0
		local objIdx = tonumber(arr[i + 5]) or 0
		local wx = tonumber(arr[i + 6])
		local wy = tonumber(arr[i + 7])
		local nArea = tonumber(arr[i + 8])
		if wx == nil or wy == nil or nArea == nil then break end
		nArea = math.floor(nArea)
		if nArea < 0 or nArea > 200 or (i + 9 + 2 * nArea) > (n + 1) then break end
		local radius = 0
		if nArea > 0 then
			for k = 0, nArea - 1 do
				local vx = tonumber(arr[i + 9 + k * 2])
				local vy = tonumber(arr[i + 10 + k * 2])
				if vx ~= nil and vy ~= nil then
					local d = math.sqrt((vx - wx) * (vx - wx) + (vy - wy) * (vy - wy))
					if d > radius then radius = d end
				end
			end
		end
		i = i + 10 + 2 * nArea
		if not (wx == 0 and wy == 0) then
			local qn = tostring(questName or "")
			local lbl = tostring(uiName or "")
			if lbl == "" then lbl = qn end
			if lbl ~= "" then
				out[#out + 1] = {
					kind = "vanilla_quest",
					questName = qn,
					label = lbl,
					pos = apVec({ x = wx, y = wy }),
					radius = radius,
					trackingId = trackingId,
					objIdx = objIdx,
					questType = questType,
					levelId = levelId,
				}
			end
		end
	end
	return out
end

function M.AutopilotParseQuestLog(arr)
	local out = {}
	if type(arr) ~= "table" or #arr < 9 then return out end
	local n = #arr
	local i = 1
	while i + 8 <= n do
		local name = arr[i]
		local qtype = tonumber(arr[i + 1])
		local state = tonumber(arr[i + 2])
		local lastUpdate = tonumber(arr[i + 3])
		local trackingId = tonumber(arr[i + 4])
		local levelId = tonumber(arr[i + 5])
		local levelName = arr[i + 6]
		local isValid = arr[i + 7]
		local playerName = arr[i + 8]
		if type(name) == "string" and name ~= ""
			and qtype ~= nil and state ~= nil and lastUpdate ~= nil
			and trackingId ~= nil and levelId ~= nil
			and (type(levelName) == "string" or levelName == nil)
			and (isValid == nil or type(isValid) == "boolean" or type(isValid) == "number")
			and (type(playerName) == "string" or playerName == nil) then
			out[name] = {
				lastUpdate = lastUpdate,
				trackingId = trackingId,
				state = state,
				type = qtype,
			}
			i = i + 9
		else
			i = i + 1
		end
	end
	return out
end

local function apGetUiArray(elem, name)
	if UIAction == nil or UIAction.GetArray == nil then return nil end
	local got = nil
	pcall(function()
		got = UIAction.GetArray(elem, -1, name)
	end)
	if type(got) == "table" and #got > 0 then return got end
	pcall(function()
		got = UIAction.GetArray(elem, 0, name)
	end)
	if type(got) == "table" and #got > 0 then return got end
	return nil
end

function M.AutopilotSyncVanillaQuests()
	local qm = apGetUiArray("ApseMap", "QuestMarkers")
	if type(qm) == "table" and #qm > 0 then
		M.apMapCache.questMarkers = qm
		M.apMapCache.parsedQuestMarkers = M.AutopilotParseQuestMarkers(qm)
	end
	local ql = apGetUiArray("ApseQuestLogList", "Quests")
	if type(ql) == "table" and #ql > 0 then
		local parsed = M.AutopilotParseQuestLog(ql)
		for k, v in pairs(parsed) do
			M.apMapCache.questTimes[k] = v
		end
	end
	local nTimes = 0
	for _ in pairs(M.apMapCache.questTimes or {}) do nTimes = nTimes + 1 end
	local nMarkers = #(M.apMapCache.parsedQuestMarkers or {})
	local sig = tostring(nMarkers) .. ":" .. tostring(nTimes)
	if (nMarkers > 0 or nTimes > 0) and sig ~= M.apMapCache.lastSyncedCounts then
		M.apMapCache.lastSyncedCounts = sig
		apLog("BRIDGE autopilot synced questMarkers=" .. tostring(nMarkers) .. " questTimes=" .. tostring(nTimes))
	end
end

local function apStripHtml(s)
	if s == nil then return "" end
	local t = tostring(s)
	t = string.gsub(t, "<[^>]+>", "")
	t = string.gsub(t, "[\r\n\t]+", " ")
	t = string.gsub(t, "  +", " ")
	t = string.match(t, "^%s*(.-)%s*$") or ""
	return t
end

function M.AutopilotFormatMapLabel(raw)
	local clean = apStripHtml(raw)
	if clean == "" then return "" end
	if string.sub(clean, 1, 1) == "@" then
		local UI = rawget(_G, "UIAction")
		if UI ~= nil and UI.SetVariable ~= nil and UI.GetVariable ~= nil then
			local tr = nil
			pcall(function()
				UI.SetVariable(M.apHudElem, 0, "locText", clean)
				tr = UI.GetVariable(M.apHudElem, 0, "locText")
			end)
			if type(tr) == "string" and tr ~= "" and string.sub(tr, 1, 1) ~= "@" and tr ~= clean then
				local localized = apStripHtml(tr)
				if localized ~= "" then return localized end
			end
		end
		local s = string.sub(clean, 2)
		local lower = string.lower(s)
		for _, pref in ipairs({ "ui_maplegend_", "ui_map_", "ui_poi_", "ui_" }) do
			if string.sub(lower, 1, #pref) == pref then
				s = string.sub(s, #pref + 1)
				break
			end
		end
		s = string.gsub(s, "_", " ")
		s = string.gsub(s, "(%l)(%u)", "%1 %2")
		s = string.gsub(s, "  +", " ")
		s = string.match(s, "^%s*(.-)%s*$") or ""
		s = string.gsub(s, "(%a)([%w']*)", function(first, rest)
			return string.upper(first) .. rest
		end)
		if s ~= "" then return s end
	end
	return clean
end

function M.AutopilotReadMapCursor()
	if UIAction == nil or UIAction.CallFunction == nil then return nil, nil end
	local order = {}
	local seen = {}
	local function addInst(id)
		if id ~= nil and not seen[id] then
			seen[id] = true
			order[#order + 1] = id
		end
	end
	if M.apMapUi ~= nil then addInst(M.apMapUi.instanceId) end
	addInst(0)
	addInst(-1)
	for _, inst in ipairs(order) do
		local okX, rx = pcall(function() return UIAction.CallFunction("ApseMap", inst, "GetCurrentCursorPosX") end)
		local okY, ry = pcall(function() return UIAction.CallFunction("ApseMap", inst, "GetCurrentCursorPosY") end)
		local wx = okX and tonumber(rx) or nil
		local wy = okY and tonumber(ry) or nil
		if wx ~= nil and wy ~= nil and wx == wx and wy == wy and not (wx == 0 and wy == 0) then
			return wx, wy
		end
	end
	return nil, nil
end

function M.AutopilotIsMapVisible()
	if UIAction ~= nil and UIAction.IsVisible ~= nil then
		local ok, v = pcall(function() return UIAction.IsVisible("ApseMap", 0, "map") end)
		if ok then return v == true end
	end
	return M.apMapUi ~= nil and M.apMapUi.open == true
end

local function apMapInstances()
	local order, seen = {}, {}
	local function addInst(id)
		if id ~= nil and not seen[id] then
			seen[id] = true
			order[#order + 1] = id
		end
	end
	if M.apMapUi ~= nil then addInst(M.apMapUi.instanceId) end
	addInst(0)
	return order
end

function M.AutopilotSetMapMarker(wx, wy)
	if UIAction == nil or UIAction.CallFunction == nil then return false end
	wx, wy = tonumber(wx), tonumber(wy)
	if wx == nil or wy == nil then return false end
	if not M.apMapUi.placedMarker then
		M.apMapUi.prevCheckpoint = (M.apMapCache and M.apMapCache.checkpoint) or nil
	end
	local called = false
	for _, inst in ipairs(apMapInstances()) do
		pcall(function() UIAction.CallFunction("ApseMap", inst, "ResetCheckpoint") end)
		local ok, ret = pcall(function() return UIAction.CallFunction("ApseMap", inst, "SetCheckpoint", wx, wy) end)
		apLog(string.format("BRIDGE autopilot map_marker call inst=%s ok=%s ret=%s x=%.2f y=%.2f",
			tostring(inst), tostring(ok), tostring(ret), wx, wy))
		if ok then
			called = true
			break
		end
	end
	if called then
		M.apMapUi.placedMarker = true
		apLog(string.format("BRIDGE autopilot map_marker set x=%.2f y=%.2f", wx, wy))
	end
	return called
end

function M.AutopilotClearMapMarker()
	if not M.apMapUi.placedMarker then return false end
	local prev = M.apMapUi.prevCheckpoint
	M.apMapUi.placedMarker = false
	M.apMapUi.prevCheckpoint = nil
	if UIAction == nil or UIAction.CallFunction == nil then return false end
	for _, inst in ipairs(apMapInstances()) do
		local ok
		if prev ~= nil and prev.x ~= nil and prev.y ~= nil then
			ok = pcall(function() UIAction.CallFunction("ApseMap", inst, "SetCheckpoint", prev.x, prev.y) end)
		else
			ok = pcall(function() UIAction.CallFunction("ApseMap", inst, "ResetCheckpoint") end)
		end
		if ok then
			apLog("BRIDGE autopilot map_marker clear")
			return true
		end
	end
	return false
end

function M.AutopilotStartBlockReason(me, opts)
	opts = opts or {}
	if me == nil or me.GetWorldPos == nil then return "no_player" end
	local blocked = M.AutopilotIsBlockedState(me)
	if blocked ~= nil then return blocked end
	local danger, whyDanger = M.AutopilotIsInDanger(me)
	if danger then return whyDanger or "danger" end
	local pp = me:GetWorldPos()
	if opts.allowIndoors ~= true and M.AutopilotIsIndoors(pp) then
		return "indoors"
	end
	if opts.allowPrivate ~= true and M.AutopilotIsPrivate(pp) then
		return "private"
	end
	return nil
end

function M.AutopilotBlockMessage(reason)
	if reason == "indoors" then
		return "You can't start walking from indoors!"
	elseif reason == "private" then
		return "You can't start walking from a private area!"
	elseif reason == "mounted" then
		return "Dismount your horse to walk from here!"
	elseif reason == "combat" or reason == "hostile" or reason == "damage" or reason == "danger" then
		return "You can't start walking while in danger!"
	end
	return "You can't start walking from this location!"
end

function M.AutopilotStartMapFade(delayMs, durMs, targetAlpha)
	local UI = rawget(_G, "UIAction")
	if UI == nil then return end
	pcall(function()
		if UI.ShowElement ~= nil then UI.ShowElement(M.apHudElem, 0) end
		if UI.SetVariable ~= nil then UI.SetVariable(M.apHudElem, 0, "barAlpha", 0) end
		if UI.CallFunction ~= nil then
			UI.CallFunction(M.apHudElem, 0, "StartBarFade", tonumber(delayMs) or 900, tonumber(durMs) or 220, tonumber(targetAlpha) or 100)
		end
	end)
end

function M.AutopilotStopMapFade()
	local UI = rawget(_G, "UIAction")
	if UI == nil then return end
	M.AutopilotHideMapToast()
	pcall(function()
		if UI.CallFunction ~= nil then UI.CallFunction(M.apHudElem, 0, "StopBarFade") end
		if UI.SetVariable ~= nil then UI.SetVariable(M.apHudElem, 0, "barAlpha", 0) end
	end)
end

function M.AutopilotSetMapOpen(on)
	local b = (on == true)
	if b == M.apMapUi.open then return end
	M.apMapUi.open = b
	if b then
		if M.apPicker.open then M.AutopilotPickerClose() end
		M.AutopilotEnableMap(M.apActiveMap, false)
		M.apMapUi.placedMarker = false
		M.apMapUi.prevCheckpoint = nil
		M.apMapUi.cursorOnMap = true
		M.apMapUi.fadeAnchored = false
		local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
		M.apMapUi.blockReason = M.AutopilotStartBlockReason(me)
		local targetAlpha = (M.apMapUi.blockReason ~= nil) and 40 or 100
		M.apMapUi.openedCount = (M.apMapUi.openedCount or 0) + 1
		local isCold = (M.apMapUi.openedCount == 1)
		M.AutopilotEnableMap(M.apMapScreenMap, true)
		M.AutopilotRenderHud()
		M.AutopilotStartMapFade(isCold and 1350 or 1050, 220, targetAlpha)
	else
		local closedAt = apNow()
		M.apMapUi.closedAt = closedAt
		M.apMapUi.fadeAnchored = false
		M.apMapUi.blockReason = nil
		M.apMapUi.placedMarker = false
		M.apMapUi.prevCheckpoint = nil
		M.apMapUi.instanceId = nil
		M.apMapUi.hoveredText = nil
		M.apMapUi.hoveredFastTravel = nil
		M.AutopilotStopMapFade()
		M.AutopilotEnableMap(M.apMapScreenMap, false)
		M.AutopilotRenderHud()
		if M.ap.active then
			local myGen = M.ap.gen
			M.ap.lastProgressAt = closedAt
			M.ap.guideLastProgressAt = closedAt
			M.ap.followLostAt = nil
			M.ap.userCancelled = false
			local function resumeAfterMap()
				if not M.ap.active or M.ap.gen ~= myGen or M.apMapUi.open then return end
				local now = apNow()
				M.ap.lastProgressAt = now
				M.ap.guideLastProgressAt = now
				M.ap.followLostAt = nil
				M.AutopilotEnableMap(M.apActiveMap, true)
				if M.ap.followArmed and M.ap.guide ~= nil and M.ap.guide.id ~= nil then
					local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
					if me ~= nil and me.actor ~= nil then
						local isFol = false
						pcall(function()
							if me.actor.IsFollowing ~= nil then isFol = apBool(me.actor:IsFollowing(M.ap.guide.id)) end
						end)
						if not isFol and me.actor.StartFollow ~= nil then
							pcall(function() me.actor:StartFollow(M.ap.guide.id) end)
						end
					end
				end
			end
			if Script ~= nil and Script.SetTimer ~= nil then
				Script.SetTimer(650, resumeAfterMap)
			else
				resumeAfterMap()
			end
		end
	end
end

function M.AutopilotArmFromMap()
	if not M.AutopilotIsEnabled() then return false end
	local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
	local blockReason = M.AutopilotStartBlockReason(me)
	M.apMapUi.blockReason = blockReason
	if blockReason ~= nil then
		apLog("BRIDGE autopilot map_blocked reason=" .. tostring(blockReason))
		M.AutopilotShowMapToast(M.AutopilotBlockMessage(blockReason), 2200)
		return false
	end
	local wx, wy = M.AutopilotReadMapCursor()
	if wx == nil and M.apMapCache and M.apMapCache.checkpoint ~= nil then
		wx = M.apMapCache.checkpoint.x
		wy = M.apMapCache.checkpoint.y
	end
	apLog(string.format("BRIDGE autopilot map_cursor x=%s y=%s hover=%s ft=%s",
		tostring(wx), tostring(wy), tostring(M.apMapUi.hoveredText), tostring(M.apMapUi.hoveredFastTravel)))
	if wx == nil or wy == nil then return false end

	local label = (M.apMapUi.hoveredText ~= nil and M.apMapUi.hoveredText ~= "") and M.apMapUi.hoveredText
		or ((M.apMapUi.hoveredFastTravel ~= nil and M.apMapUi.hoveredFastTravel ~= "") and M.apMapUi.hoveredFastTravel or nil)
	local radius = 0
	local cursorPt = { x = wx, y = wy }
	local bestDist = 12.0
	local bestObj = nil

	local function considerObj(obj)
		if obj == nil or obj.pos == nil then return end
		local d = apDist2d(cursorPt, obj.pos)
		if d <= bestDist then
			bestDist = d
			bestObj = obj
		end
	end

	for _, m in ipairs((M.apMapCache and M.apMapCache.parsedQuestMarkers) or {}) do
		considerObj(m)
	end
	local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
	for _, m in ipairs(M.AutopilotShortlist(me)) do
		considerObj(m)
	end
	if bestObj ~= nil then
		wx = bestObj.pos.x
		wy = bestObj.pos.y
		radius = tonumber(bestObj.radius) or 0
		if (label == nil or label == "") and bestObj.label ~= nil and bestObj.label ~= "" then
			label = bestObj.label
		end
	end
	if label == nil or label == "" then
		label = string.format("Map Point (%.0f, %.0f)", wx, wy)
	end

	local dest = {
		pos = apVec({ x = wx, y = wy }),
		radius = radius,
		label = label,
	}
	if M.apMapUi.pendingTarget ~= nil
		and apDist2d(M.apMapUi.pendingTarget.pos, dest.pos) < 8.0 then
		M.apMapUi.pendingTarget = nil
		M.AutopilotClearMapMarker()
		apLog("BRIDGE autopilot map_armed cancelled target=" .. tostring(dest.label))
	else
		M.apMapUi.pendingTarget = dest
		M.AutopilotSetMapMarker(dest.pos.x, dest.pos.y)
		apLog(string.format("BRIDGE autopilot map_armed target=%s pos=%.2f,%.2f radius=%.1f",
			tostring(dest.label), dest.pos.x, dest.pos.y, dest.radius))
	end
	M.AutopilotRenderHud()
	return true
end

function M.AutopilotOnMapClosed(why)
	local pLabel = (M.apMapUi.pendingTarget and M.apMapUi.pendingTarget.label) or "none"
	apLog("BRIDGE autopilot map_closed why=" .. tostring(why) .. " pending=" .. tostring(pLabel))
	M.AutopilotSetMapOpen(false)
	if M.apMapUi.pendingTarget == nil then return end
	local target = M.apMapUi.pendingTarget
	M.apMapUi.pendingTarget = nil
	M.apMapUi.launchGen = (M.apMapUi.launchGen or 0) + 1
	local gen = M.apMapUi.launchGen
	local function launch()
		if gen ~= M.apMapUi.launchGen then return end
		if not M.AutopilotIsEnabled() or M.apMapUi.open then return end
		local ok, why = M.AutopilotGo(target)
		apLog("BRIDGE autopilot map_launch target=" .. tostring(target.label)
			.. " ok=" .. tostring(ok) .. " why=" .. tostring(why))
	end
	if Script ~= nil and Script.SetTimer ~= nil then
		Script.SetTimer(650, launch)
	else
		launch()
	end
end

function M.AutopilotOnMapEvent(event, args, instance)
	if event == nil then return end
	local ev = tostring(event)
	if ev == "SetCheckpoint" and type(args) == "table" then
		local x = tonumber(args.x or args[1])
		local y = tonumber(args.y or args[2])
		if x ~= nil and y ~= nil then
			M.apMapCache.checkpoint = apVec({ x = x, y = y })
			apLog(string.format("BRIDGE autopilot checkpoint %.2f,%.2f", x, y))
		end
	elseif ev == "ResetCheckpoint" then
		M.apMapCache.checkpoint = nil
	end
	M.AutopilotSyncVanillaQuests()
	if UIAction ~= nil and UIAction.GetArray ~= nil then
		pcall(function()
			local pm = apGetUiArray("ApseMap", "PoiMarkers")
			if type(pm) == "table" and #pm > 0 then M.apMapCache.poiMarkers = pm end
		end)
	end
	if ev == "OnUpdatingChanged" then
		M.apMapUi.lastEventAt = apNow()
		local upd = args
		if type(args) == "table" then
			upd = args.updating
			if upd == nil then upd = args[0] end
			if upd == nil then upd = args[1] end
		end
		if upd == true or upd == 1 or upd == "true" then
			if instance ~= nil and (M.apMapUi.instanceId == nil or instance ~= 0) then
				M.apMapUi.instanceId = instance
			end
			M.AutopilotSetMapOpen(true)
		elseif upd == false or upd == 0 or upd == "false" then
			if M.apMapUi.open and not M.apMapUi.fadeAnchored then
				M.apMapUi.fadeAnchored = true
				local isCold = ((M.apMapUi.openedCount or 1) <= 1)
				local targetAlpha = (M.apMapUi.blockReason ~= nil) and 40 or 100
				M.AutopilotStartMapFade(isCold and 1050 or 750, 220, targetAlpha)
			end
		end
	elseif ev == "OnShow"
		or ev == "OnCursorOnActiveAreaChanged"
		or ev == "OnShowTooltipPos"
		or ev == "OnUpdateTooltip"
		or ev == "OnHideTooltip"
		or ev == "OnHighlightFastTravelPoint"
		or ev == "OnUnhighlightFastTravelPoint"
		or ev == "OnDoubleClicked" then
		M.apMapUi.lastEventAt = apNow()
		if instance ~= nil and (M.apMapUi.instanceId == nil or instance ~= 0) then
			M.apMapUi.instanceId = instance
		end
		M.AutopilotSetMapOpen(true)
		if ev == "OnShow" then
			M.apMapUi.cursorOnMap = true
		elseif ev == "OnCursorOnActiveAreaChanged" and type(args) == "table" then
			local onArea = args.IsOnActiveArea
			if onArea == nil then onArea = args[0] end
			if onArea == nil then onArea = args[1] end
			if onArea ~= nil then
				local newVal = (onArea == true or onArea == 1 or onArea == "true")
				if newVal ~= M.apMapUi.cursorOnMap then
					M.apMapUi.cursorOnMap = newVal
					M.AutopilotRenderHud()
				end
			end
		elseif ev == "OnShowTooltipPos" and type(args) == "table" then
			local rawTxt = (args.Text ~= nil) and args.Text or ((args[0] ~= nil) and args[0] or args[1])
			local clean = M.AutopilotFormatMapLabel(rawTxt)
			if clean ~= "" then M.apMapUi.hoveredText = clean end
			M.AutopilotRenderHud()
		elseif ev == "OnHideTooltip" then
			M.apMapUi.hoveredText = nil
			M.AutopilotRenderHud()
		elseif ev == "OnHighlightFastTravelPoint" and type(args) == "table" then
			local ftRaw = (args.Text ~= nil) and args.Text or ((args[1] ~= nil) and args[1] or ((args.Id ~= nil) and args.Id or args[0]))
			local ftTxt = M.AutopilotFormatMapLabel(ftRaw)
			if ftTxt ~= "" then M.apMapUi.hoveredFastTravel = ftTxt end
			M.AutopilotRenderHud()
		elseif ev == "OnUnhighlightFastTravelPoint" then
			M.apMapUi.hoveredFastTravel = nil
			M.AutopilotRenderHud()
		end
	elseif ev == "OnHide" or ev == "OnUnload" or ev == "OnInstanceDestroyed" then
		if M.apMapUi.open and (instance == nil or M.apMapUi.instanceId == nil or instance == M.apMapUi.instanceId) then
			M.AutopilotOnMapClosed(ev)
		end
	elseif ev == "OnPlayAudio" and type(args) == "table" then
		local trigRaw = (args.TriggerName ~= nil) and args.TriggerName or ((args[0] ~= nil) and args[0] or args[1])
		local trig = tostring(trigRaw or "")
		if trig == "ui_apse_close" then
			M.AutopilotOnMapClosed("audio_close")
		end
	end
end

function M.AutopilotResolveSoulPos(soul)
	if type(soul) ~= "string" or soul == "" then return nil, nil end
	local e = nil
	if System ~= nil and System.GetEntityByName ~= nil then
		pcall(function() e = System.GetEntityByName(soul) end)
	end
	if e ~= nil and e.GetWorldPos ~= nil then
		local hidden = false
		pcall(function() if e.IsHidden ~= nil then hidden = e:IsHidden() == true end end)
		if not hidden then
			local p = e:GetWorldPos()
			if p ~= nil then return { x = p.x, y = p.y, z = p.z }, e end
		end
	end
	return nil, nil
end

function M.AutopilotActiveQuestObjective(id, q)
	if type(q) ~= "table" or M.state == nil or type(M.state.quests) ~= "table" then return nil end
	local st = M.state.quests[id]
	if type(st) ~= "table" or not st.accepted or st.done then return nil end
	local targetSoul, targetPos, label = nil, nil, nil
	if q.spot ~= nil and not st.handed then
		targetPos = apVec(q.spot)
		label = q.thing or q.title or q.giverName or id
	elseif st.handed and q.giver ~= nil then
		targetSoul = q.giver
		label = (M.soulNames and M.soulNames[q.giver]) or q.giverName or q.giver
	elseif q.target ~= nil and not st.handed then
		targetSoul = q.target
		label = (M.soulNames and M.soulNames[q.target]) or q.holderName or q.target
	elseif q.giver ~= nil then
		targetSoul = q.giver
		label = (M.soulNames and M.soulNames[q.giver]) or q.giverName or q.giver
	end
	if targetSoul ~= nil and targetPos == nil then
		local sp, ent = M.AutopilotResolveSoulPos(targetSoul)
		if sp ~= nil then
			return {
				id = id,
				kind = "quest",
				label = label or targetSoul,
				pos = sp,
				entity = ent,
				radius = 0,
				soul = targetSoul,
			}
		end
	elseif targetPos ~= nil then
		return {
			id = id,
			kind = "quest",
			label = label or id,
			pos = targetPos,
			entity = nil,
			radius = tonumber(q.spotRadius) or 0,
		}
	end
	return nil
end

local function apQuestDigestOne(st)
	if type(st) ~= "table" then return "" end
	local fl = {}
	if type(st.flags) == "table" then
		for k, v in pairs(st.flags) do fl[#fl + 1] = tostring(k) .. "=" .. tostring(v) end
		table.sort(fl)
	end
	return tostring(st.accepted) .. ":" .. tostring(st.handed)
		.. ":" .. tostring(st.done) .. ":" .. table.concat(fl, ",")
end

function M.AutopilotComputeStageDigest()
	if type(M.quests) ~= "table" or M.state == nil or type(M.state.quests) ~= "table" then
		return ""
	end
	local ids = {}
	for id, _ in pairs(M.state.quests) do ids[#ids + 1] = tostring(id) end
	table.sort(ids)
	local parts = {}
	for _, id in ipairs(ids) do
		local st = M.state.quests[id]
		if type(st) == "table" then
			parts[#parts + 1] = id .. ":" .. apQuestDigestOne(st)
		end
	end
	return table.concat(parts, "|")
end

function M.AutopilotSnapshotQuestDigests(markChanges)
	if type(M.state) ~= "table" or type(M.state.quests) ~= "table" then return end
	local changedIds = {}
	for id, st in pairs(M.state.quests) do
		local d = apQuestDigestOne(st)
		local prev = M.apQuestDigests[id]
		if markChanges and prev ~= d then
			changedIds[#changedIds + 1] = tostring(id)
		end
		M.apQuestDigests[id] = d
	end
	table.sort(changedIds)
	for _, id in ipairs(changedIds) do
		local st = M.state.quests[id]
		if type(st) == "table" and st.accepted and not st.done then
			M.apQuestTouchCounter = M.apQuestTouchCounter + 1
			M.apQuestTouchSeq[id] = M.apQuestTouchCounter
			M.apLastUpdatedQuestId = id
		end
	end
end

function M.AutopilotWatchQuestStage()
	local gen = M.apWatcherGen
	local function tick()
		if gen ~= M.apWatcherGen then return end
		if M.AutopilotIsEnabled() then
			M.AutopilotSnapshotQuestDigests(true)
		end
		if Script ~= nil and Script.SetTimer ~= nil then
			Script.SetTimer(2000, tick)
		end
	end
	if Script ~= nil and Script.SetTimer ~= nil then
		Script.SetTimer(2000, tick)
	end
end

function M.AutopilotShortlist(me)
	local pp = me ~= nil and me.GetWorldPos ~= nil and me:GetWorldPos() or nil
	local out = {}
	local seenKeys = {}
	local function push(entry)
		if entry == nil or entry.pos == nil then return end
		local key = tostring(entry.label or "") .. "|"
			.. tostring(math.floor((entry.pos.x or 0) / 5)) .. "|"
			.. tostring(math.floor((entry.pos.y or 0) / 5))
		if seenKeys[key] then return end
		seenKeys[key] = true
		entry.dist = pp ~= nil and apDist2d(pp, entry.pos) or 0
		entry.bearing = pp ~= nil and apBearing(pp, entry.pos) or ""
		out[#out + 1] = entry
	end

	-- 1. Active Moonshine quest objectives ordered by most recently updated first
	if type(M.quests) == "table" then
		local mList = {}
		for id, q in pairs(M.quests) do
			local obj = M.AutopilotActiveQuestObjective(id, q)
			if obj ~= nil then
				obj.dist = pp ~= nil and apDist2d(pp, obj.pos) or 0
				obj._touch = M.apQuestTouchSeq[id] or 0
				obj._isLast = (id == M.apLastUpdatedQuestId) and 1 or 0
				mList[#mList + 1] = obj
			end
		end
		table.sort(mList, function(a, b)
			if a._touch ~= b._touch then return a._touch > b._touch end
			if a._isLast ~= b._isLast then return a._isLast > b._isLast end
			if a.dist ~= b.dist then return a.dist < b.dist end
			return tostring(a.label) < tostring(b.label)
		end)
		for _, obj in ipairs(mList) do
			if #out >= 12 then break end
			obj._touch = nil
			obj._isLast = nil
			push(obj)
		end
	end

	-- 2. Cached vanilla ApseMap quest objectives ordered by LastUpdateTime desc, then tracked/trackingId desc
	local vMarkers = M.apMapCache and M.apMapCache.parsedQuestMarkers or nil
	if type(vMarkers) == "table" and #vMarkers > 0 then
		local qTimes = M.apMapCache.questTimes or {}
		local vList = {}
		for _, m in ipairs(vMarkers) do
			if m.pos ~= nil then
				local qt = qTimes[m.questName] or nil
				local lastUpd = qt and tonumber(qt.lastUpdate) or 0
				local trk = tonumber(m.trackingId) or 0
				if trk == 0 and qt and tonumber(qt.trackingId) then
					trk = tonumber(qt.trackingId)
				end
				vList[#vList + 1] = {
					kind = "vanilla_quest",
					questName = m.questName,
					label = m.label,
					pos = m.pos,
					radius = tonumber(m.radius) or 0,
					dist = pp ~= nil and apDist2d(pp, m.pos) or 0,
					_lastUpd = lastUpd,
					_tracked = (trk > 0) and 1 or 0,
					_trk = trk,
				}
			end
		end
		table.sort(vList, function(a, b)
			if a._lastUpd ~= b._lastUpd then return a._lastUpd > b._lastUpd end
			if a._tracked ~= b._tracked then return a._tracked > b._tracked end
			if a._trk ~= b._trk then return a._trk > b._trk end
			if a.dist ~= b.dist then return a.dist < b.dist end
			return tostring(a.label) < tostring(b.label)
		end)
		for _, v in ipairs(vList) do
			if #out >= 12 then break end
			v._lastUpd = nil
			v._tracked = nil
			v._trk = nil
			push(v)
		end
	end

	-- 3. Custom map waypoint if explicitly set by player
	if #out < 12 and M.apMapCache and M.apMapCache.checkpoint ~= nil then
		push({
			kind = "marker",
			label = "Map Waypoint",
			pos = M.apMapCache.checkpoint,
			radius = 0,
		})
	end

	while #out > 12 do table.remove(out) end
	return out
end

-- ---- Invisible NavMesh Guide & Watchdog -------------------------------------

function M.AutopilotFindDonorGuid(me)
	if M.apGuideDonorGuid ~= nil then return M.apGuideDonorGuid end
	if System ~= nil and System.GetEntities ~= nil then
		for _, e in pairs(System.GetEntities() or {}) do
			if e ~= me and e.soul ~= nil and e.actor ~= nil then
				local dead, hidden = false, false
				pcall(function() if e.actor.IsDead ~= nil then dead = e.actor:IsDead() == true end end)
				pcall(function() if e.IsHidden ~= nil then hidden = e:IsHidden() == true end end)
				if not dead and not hidden then
					local ok, sg = pcall(function() return e.soul:GetId() end)
					if ok and sg ~= nil then
						M.apGuideDonorGuid = sg
						return sg
					end
				end
			end
		end
	end
	if type(M.quests) == "table" then
		for _, q in pairs(M.quests) do
			if q.targetGuid ~= nil and q.targetGuid ~= "" then
				M.apGuideDonorGuid = q.targetGuid
				return q.targetGuid
			end
		end
	end
	return nil
end

function M.AutopilotRemoveGuides()
	if M.ap.guide ~= nil then
		pcall(function() if M.NpcStop ~= nil then M.NpcStop(M.ap.guide) end end)
		pcall(function() if M.ap.guide.id ~= nil and System ~= nil and System.RemoveEntity ~= nil then System.RemoveEntity(M.ap.guide.id) end end)
		M.ap.guide = nil
	end
	if System ~= nil and System.GetEntitiesByClass ~= nil then
		pcall(function()
			for _, e in pairs(System.GetEntitiesByClass("NPC") or {}) do
				local nm = e.GetName ~= nil and e:GetName() or ""
				if string.sub(nm, 1, 12) == "mn_ap_guide_" then
					if M.NpcStop ~= nil then pcall(M.NpcStop, e) end
					if e.id ~= nil and System.RemoveEntity ~= nil then pcall(System.RemoveEntity, e.id) end
				end
			end
		end)
	end
end

function M.AutopilotDesiredPace(me, gap, prevHold)
	local enc, cap, stm = 0, 100, 100
	pcall(function()
		if me.soul ~= nil then
			if me.soul.GetDerivedStat ~= nil then
				enc = tonumber(me.soul:GetDerivedStat("enc")) or 0
				cap = tonumber(me.soul:GetDerivedStat("cap")) or 100
			end
			if me.soul.GetState ~= nil then
				stm = tonumber(me.soul:GetState("stamina")) or 100
			end
		end
	end)
	local overloaded = (cap > 0 and enc > cap)
	local hold
	if prevHold == true then
		hold = (gap ~= nil and gap > 2.6)
	else
		hold = (gap ~= nil and gap > 3.8)
	end
	local speed = "Run"
	if overloaded or M.apWalkToggle or stm < 15 then
		speed = "Walk"
	elseif M.apSprintHeld and stm >= 15 then
		speed = "Sprint"
	end
	return speed, hold
end

local AP_CHUNK_CANDS = {
	{ 280, 0 }, { 280, 20 }, { 280, -20 }, { 280, 40 }, { 280, -40 },
	{ 180, 0 }, { 180, 30 }, { 180, -30 },
	{ 110, 0 }, { 110, 45 }, { 110, -45 },
}

local AP_SNAP_CANDS = {
	{ 0, 0, 3.0, 8.0 },
	{ 6, 180, 3.0, 8.0 },
	{ 12, 180, 4.0, 10.0 },
	{ 8, 135, 3.0, 8.0 },
	{ 8, -135, 3.0, 8.0 },
	{ 16, 180, 4.0, 12.0 },
	{ 12, 90, 4.0, 10.0 },
	{ 12, -90, 4.0, 10.0 },
}

local function apComputeFallbackLeg(gp, targetPos, tryIdx)
	if gp == nil or targetPos == nil then return nil end
	local dist = apDist2d(gp, targetPos)
	local dx = (targetPos.x or 0) - (gp.x or 0)
	local dy = (targetPos.y or 0) - (gp.y or 0)
	local ux, uy = (dist > 0.05) and (dx / dist) or 0, (dist > 0.05) and (dy / dist) or 1
	if dist > 260 then
		local cand = AP_CHUNK_CANDS[tryIdx]
		if cand == nil then return nil end
		local step = math.min(cand[1], math.max(20, dist - 20))
		local ang = math.rad(cand[2])
		local ca, sa = math.cos(ang), math.sin(ang)
		local rx = ux * ca - uy * sa
		local ry = ux * sa + uy * ca
		local wx = (gp.x or 0) + rx * step
		local wy = (gp.y or 0) + ry * step
		return {
			mode = "chunk",
			pos = apVec({ x = wx, y = wy }),
			stopDist = 6.0,
			successDist = 12.0,
		}
	else
		local cand = AP_SNAP_CANDS[tryIdx]
		if cand == nil then return nil end
		local off = cand[1]
		local ang = math.rad(cand[2])
		local ca, sa = math.cos(ang), math.sin(ang)
		local rx = ux * ca - uy * sa
		local ry = ux * sa + uy * ca
		local wx = (targetPos.x or 0) + rx * off
		local wy = (targetPos.y or 0) + ry * off
		return {
			mode = "snap",
			pos = apVec({ x = wx, y = wy }),
			stopDist = cand[3],
			successDist = cand[4],
		}
	end
end

local function apHideGuide(guide)
	if guide == nil then return end
	pcall(function() if guide.HideAttachmentMaster ~= nil then guide:HideAttachmentMaster(0, true) end end)
	pcall(function() if guide.HideAllAttachments ~= nil then guide:HideAllAttachments(0, true, true) end end)
	pcall(function() if guide.SetViewDistRatio ~= nil then guide:SetViewDistRatio(0) end end)
	pcall(function() if guide.SetMaterial ~= nil then guide:SetMaterial("materials/special/nodraw") end end)
end

function M.AutopilotGuideMoveDone(entity, data)
	local ap = M.ap
	if not ap.active or ap.guide == nil or entity == nil or entity.id ~= ap.guide.id then
		return false
	end
	if type(data) ~= "table" then return false end
	local gp = (entity.GetWorldPos ~= nil and entity:GetWorldPos()) or ap.guideLastPos
	local distTarget = (gp ~= nil and ap.targetPos ~= nil) and apDist2d(gp, ap.targetPos) or 0
	if ap.legMode == "chunk" and ap.targetPos ~= nil and distTarget > math.max(3.5, ap.areaRadius or 0) then
		if distTarget <= 280.0 then
			ap.legMode = "direct"
			ap.legPos = ap.targetPos
			ap.legTryIdx = 0
			ap.moveEpoch = (ap.moveEpoch or 0) + 1
			data.positionVec3 = { x = ap.targetPos.x, y = ap.targetPos.y, z = ap.targetPos.z }
			data.mn_stopDist = 0.8
			data.mn_successDist = 0.0
			data.mn_moveEpoch = ap.moveEpoch
			data.mn_followActive = true
		else
			local nextLeg = apComputeFallbackLeg(gp, ap.targetPos, 1)
			if nextLeg ~= nil then
				ap.legMode = "chunk"
				ap.legPos = nextLeg.pos
				ap.legTryIdx = 1
				ap.moveEpoch = (ap.moveEpoch or 0) + 1
				data.positionVec3 = { x = nextLeg.pos.x, y = nextLeg.pos.y, z = nextLeg.pos.z }
				data.mn_stopDist = nextLeg.stopDist
				data.mn_successDist = nextLeg.successDist
				data.mn_moveEpoch = ap.moveEpoch
				data.mn_followActive = true
				apLog(string.format("BRIDGE autopilot chunk_advance dist=%.1f leg=%.1f,%.1f",
					distTarget, nextLeg.pos.x or 0, nextLeg.pos.y or 0))
			end
		end
		ap.guideLastPos = gp
		ap.guideLastProgressAt = apNow()
		return true
	end
	ap.guideArrived = true
	ap.guideHold = true
	data.mn_guideHold = true
	return true
end

function M.AutopilotGuideMoveFailed(entity, data, why)
	local ap = M.ap
	if not ap.active or ap.guide == nil or entity == nil or entity.id ~= ap.guide.id then
		return false
	end
	if type(data) ~= "table" then return false end
	local gp = (entity.GetWorldPos ~= nil and entity:GetWorldPos()) or ap.guideLastPos
	ap.legTryIdx = (ap.legTryIdx or 0) + 1
	ap.legFailCount = (ap.legFailCount or 0) + 1
	local cand = apComputeFallbackLeg(gp, ap.targetPos, ap.legTryIdx)
	if cand ~= nil and cand.pos ~= nil then
		ap.legMode = cand.mode
		ap.legPos = cand.pos
		ap.moveEpoch = (ap.moveEpoch or 0) + 1
		ap.guideLastProgressAt = apNow()
		ap.guideLastPos = gp
		data.positionVec3 = { x = cand.pos.x, y = cand.pos.y, z = cand.pos.z }
		data.mn_stopDist = cand.stopDist
		data.mn_successDist = cand.successDist
		data.mn_moveEpoch = ap.moveEpoch
		data.mn_followActive = true
		local distTarget = (gp ~= nil and ap.targetPos ~= nil) and apDist2d(gp, ap.targetPos) or 0
		apLog(string.format("BRIDGE autopilot move_fallback why=%s mode=%s try=%d dist=%.1f leg=%.1f,%.1f",
			tostring(why or "move_failed"), tostring(cand.mode), ap.legTryIdx, distTarget,
			cand.pos.x or 0, cand.pos.y or 0))
		return true
	end
	local distTarget = (gp ~= nil and ap.targetPos ~= nil) and apDist2d(gp, ap.targetPos) or 0
	apLog(string.format("BRIDGE autopilot unreachable dist=%.1f target=%s", distTarget, tostring(ap.label)))
	data.mn_followActive = false
	M.AutopilotStop("unreachable")
	return false
end

-- Called from interrupt_teleport.xml continuously inside FollowableNPCCenter.
function M.AutopilotGuideStep(entity, data)
	if type(data) ~= "table" then return false end
	local ap = M.ap
	if not ap.active or ap.guide == nil or entity == nil or entity.id ~= ap.guide.id then
		data.mn_followActive = false
		return false
	end
	local pTresp = data.mn_playerTrespass
	local gTresp = data.mn_guideTrespass
	local pBlk = apBool(data.mn_playerTrespassBlocked)
	local gBlk = apBool(data.mn_guideTrespassBlocked)
	if not ap.trespassLogged then
		ap.trespassLogged = true
		apLog(string.format("BRIDGE autopilot trespass_init player=%s(blk=%s) guide=%s(blk=%s)",
			tostring(pTresp), tostring(pBlk), tostring(gTresp), tostring(gBlk)))
	end
	if not ap.allowPrivate and (pBlk or gBlk) then
		data.mn_followActive = false
		apLog(string.format("BRIDGE autopilot trespass_block player=%s(blk=%s) guide=%s(blk=%s) followed=%s",
			tostring(pTresp), tostring(pBlk), tostring(gTresp), tostring(gBlk), tostring(ap.followedOnce)))
		M.AutopilotStop(ap.followedOnce and "threshold" or "private")
		return false
	end
	apHideGuide(entity)
	local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
	if me == nil or me.GetWorldPos == nil then
		data.mn_followActive = false
		return false
	end
	local now = apNow()
	local pp = me:GetWorldPos()
	local gp = entity.GetWorldPos ~= nil and entity:GetWorldPos() or pp
	local gap = apDist2d(pp, gp)
	local speed, hold = M.AutopilotDesiredPace(me, gap, ap.guideHold)
	ap.guideHold = hold

	local distGoal = ap.targetPos ~= nil and apDist2d(gp, ap.targetPos) or 1e9
	if distGoal <= math.max(1.8, (ap.areaRadius or 0)) then
		ap.guideArrived = true
		hold = true
		ap.guideHold = true
	end

	-- Track guide movement and guard against silent pathfinder stalls
	if hold or ap.guideArrived or ap.guideLastPos == nil or apDist2d(gp, ap.guideLastPos) >= 0.8 then
		ap.guideLastPos = { x = gp.x, y = gp.y, z = gp.z }
		ap.guideLastProgressAt = now
	elseif (now - (ap.guideLastProgressAt or now)) >= 3.2 then
		if not M.AutopilotGuideMoveFailed(entity, data, "no_progress") then
			return false
		end
	end

	-- Rolling chunk advance while approaching intermediate long-distance waypoint
	if not ap.guideArrived and ap.legMode == "chunk" and ap.legPos ~= nil and apDist2d(gp, ap.legPos) <= 75.0 then
		if distGoal <= 280.0 then
			ap.legMode = "direct"
			ap.legPos = ap.targetPos
			ap.legTryIdx = 0
			ap.moveEpoch = (ap.moveEpoch or 0) + 1
			data.mn_stopDist = 0.8
			data.mn_successDist = 0.0
		else
			local nextLeg = apComputeFallbackLeg(gp, ap.targetPos, 1)
			if nextLeg ~= nil and nextLeg.pos ~= nil then
				ap.legPos = nextLeg.pos
				ap.legTryIdx = 1
				ap.moveEpoch = (ap.moveEpoch or 0) + 1
				data.mn_stopDist = nextLeg.stopDist
				data.mn_successDist = nextLeg.successDist
				apLog(string.format("BRIDGE autopilot chunk_advance dist=%.1f leg=%.1f,%.1f",
					distGoal, nextLeg.pos.x or 0, nextLeg.pos.y or 0))
			end
		end
	end

	if ap.lastGuideSpeed ~= nil and speed ~= ap.lastGuideSpeed then
		ap.moveEpoch = (ap.moveEpoch or 0) + 1
	end
	ap.lastGuideSpeed = speed

	local activeLeg = ap.legPos or ap.targetPos
	data.mn_followActive = true
	data.mn_guideHold = hold
	data.mn_speed = speed
	data.mn_moveEpoch = ap.moveEpoch or 0
	if ap.legMode == "direct" then
		data.mn_stopDist = 0.8
		data.mn_successDist = 0.0
	end
	if activeLeg ~= nil then
		data.positionVec3 = { x = activeLeg.x, y = activeLeg.y, z = activeLeg.z }
	end
	return true
end

function M.AutopilotState()
	local ap = M.ap
	return {
		active = ap.active,
		label = ap.label,
		targetPos = ap.targetPos,
		areaRadius = ap.areaRadius,
		allowIndoors = ap.allowIndoors,
		allowPrivate = ap.allowPrivate,
		followedOnce = ap.followedOnce,
		guideName = ap.guideName,
	}
end

local function apSpawnGuideNearPlayer(me, pp, destPos, attempt)
	attempt = tonumber(attempt) or 0
	local fx, fy = 0, 1
	local dir = nil
	if me ~= nil and me.GetDirectionVector ~= nil then
		pcall(function() dir = me:GetDirectionVector() end)
	end
	if dir ~= nil then
		local fl = math.sqrt((dir.x or 0)^2 + (dir.y or 0)^2)
		if fl > 1e-4 then
			fx, fy = dir.x / fl, dir.y / fl
		else
			local dx, dy = (destPos.x or pp.x) - pp.x, (destPos.y or pp.y) - pp.y
			local dl = math.sqrt(dx * dx + dy * dy)
			if dl > 0.05 then fx, fy = dx / dl, dy / dl end
		end
	else
		local dx, dy = (destPos.x or pp.x) - pp.x, (destPos.y or pp.y) - pp.y
		local dl = math.sqrt(dx * dx + dy * dy)
		if dl > 0.05 then fx, fy = dx / dl, dy / dl end
	end
	if attempt <= 1 then
		return pp.x, pp.y, pp.z, fx, fy
	elseif attempt == 2 then
		return pp.x - fx * 0.6, pp.y - fy * 0.6, pp.z, fx, fy
	else
		return pp.x - fy * 0.8, pp.y + fx * 0.8, pp.z, fx, fy
	end
end

function M.AutopilotStop(reason)
	local ap = M.ap
	local wasActive = ap.active
	local wasFollowed = ap.followedOnce
	local savedGuide = ap.guide
	local savedRec = ap.recoveries or 0
	local savedMaxRec = ap.maxRecoveries or 3
	reason = tostring(reason or "stopped")
	local onArrived, onStopped, onFailed = ap.onArrived, ap.onStopped, ap.onFailed
	local label = ap.label
	local ppLog, gpLog, distLog = "nil", "nil", "nil"
	if wasActive then
		local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
		if me ~= nil and me.GetWorldPos ~= nil then
			local okP, pp = pcall(function() return me:GetWorldPos() end)
			if okP and pp ~= nil then
				ppLog = string.format("%.2f,%.2f,%.2f", pp.x or 0, pp.y or 0, pp.z or 0)
				if ap.targetPos ~= nil then
					distLog = string.format("%.1f", apDist2d(pp, ap.targetPos))
				end
			end
		end
		if savedGuide ~= nil and savedGuide.GetWorldPos ~= nil then
			local okG, gp = pcall(function() return savedGuide:GetWorldPos() end)
			if okG and gp ~= nil then
				gpLog = string.format("%.2f,%.2f,%.2f", gp.x or 0, gp.y or 0, gp.z or 0)
			end
		end
	end

	ap.active = false
	ap.gen = ap.gen + 1
	ap.followedOnce = false
	ap.guideArrived = false
	ap.indoorsSince = nil
	ap.trespassLogged = false
	ap.ambientBarkLogged = false
	ap.userCancelled = false
	ap.recoveries = 0
	ap.lastRecoverAt = 0
	ap.followLostAt = nil
	ap.followArmed = false
	ap.guideHold = false
	ap.lastGuideSpeed = nil
	ap.moveEpoch = 0
	ap.legMode = "direct"
	ap.legPos = nil
	ap.legTryIdx = 0
	ap.legFailCount = 0
	ap.guideStartPos = nil
	ap.guideLastPos = nil
	ap.guideLastProgressAt = 0
	M.AutopilotRemoveGuides()
	M.AutopilotEnableMap(M.apActiveMap, false)

	if wasActive then
		apLog(string.format("BRIDGE autopilot stopped reason=%s target=%s pos=%s gp=%s dist=%s rec=%d/%d",
			reason, tostring(label), ppLog, gpLog, distLog, savedRec, savedMaxRec))
		if reason == "arrived" then
			apBanner("@ui_mn_ap_arrived")
			if type(onArrived) == "function" then pcall(onArrived, reason) end
		else
			if reason == "danger" or reason == "combat" or reason == "hostile" or reason == "damage" then
				apBanner("@ui_mn_ap_danger")
			elseif reason == "indoors" then
				apBanner("@ui_mn_ap_indoors")
			elseif reason == "private" and not wasFollowed then
				apBanner("@ui_mn_ap_private")
			elseif reason == "private" or reason == "threshold" then
				apBanner("@ui_mn_ap_blocked")
			end
			if (reason == "move_failed" or reason == "stuck" or reason == "unreachable") and type(onFailed) == "function" then
				pcall(onFailed, reason)
			elseif type(onStopped) == "function" then
				pcall(onStopped, reason)
			end
		end
	end
	M.AutopilotRenderHud()
	return wasActive
end

function M.AutopilotRecover(why)
	local ap = M.ap
	if not ap.active or ap.userCancelled then return false end
	local maxRec = ap.maxRecoveries or 3
	if (ap.recoveries or 0) >= maxRec then return false end
	local now = apNow()
	local minCool = (why == "follow_lost") and ((ap.recoveries == 0) and 1.5 or 2.5) or 3.5
	if (ap.recoveries or 0) > 0 and (now - (ap.lastRecoverAt or 0)) < minCool then
		return false
	end
	local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
	if me == nil or me.GetWorldPos == nil or ap.targetPos == nil then return false end
	local donor = M.AutopilotFindDonorGuid(me)
	if donor == nil then return false end
	local pp = me:GetWorldPos()
	local sx, sy, sz, fx, fy = apSpawnGuideNearPlayer(me, pp, ap.targetPos, (ap.recoveries or 0) + 1)

	ap.recoveries = (ap.recoveries or 0) + 1
	ap.lastRecoverAt = now
	ap.gen = ap.gen + 1
	local myGen = ap.gen

	apLog(string.format("BRIDGE autopilot recover why=%s attempt=%d/%d pos=%.2f,%.2f,%.2f target=%s",
		tostring(why), ap.recoveries, maxRec, pp.x or 0, pp.y or 0, pp.z or 0, tostring(ap.label)))

	M.AutopilotRemoveGuides()
	M.apSeq = M.apSeq + 1
	local gname = "mn_ap_guide_" .. tostring(M.apSeq)
	local okSpawn, guide = pcall(System.SpawnEntity, {
		class = "NPC",
		name = gname,
		position = { x = sx, y = sy, z = sz },
		orientation = { x = fx, y = fy, z = 0 },
		properties = {
			guidSharedSoulId = donor,
			PerceptibleObjectAI = false,
		},
	})
	if not okSpawn or guide == nil then
		return false
	end
	guide.GetActions = function() return {} end
	apHideGuide(guide)

	ap.guide = guide
	ap.guideName = gname
	ap.followedOnce = false
	ap.followLostAt = nil
	ap.followArmed = false
	ap.guideArrived = false
	ap.startedAt = now
	ap.lastPos = { x = pp.x, y = pp.y, z = pp.z }
	ap.lastProgressAt = now
	ap.trespassLogged = false
	ap.legMode = "direct"
	ap.legPos = ap.targetPos
	ap.legTryIdx = 0
	ap.legFailCount = 0
	ap.moveEpoch = 0
	ap.guideHold = false
	ap.guideStartPos = { x = sx, y = sy, z = sz }
	ap.guideLastPos = { x = sx, y = sy, z = sz }
	ap.guideLastProgressAt = now

	local initSpeed = M.AutopilotDesiredPace(me, 0)
	ap.lastGuideSpeed = initSpeed
	if M.NpcOrder ~= nil then
		local tok = M.NpcOrder(guide, {
			pos = ap.targetPos,
			speed = initSpeed,
			stopDist = 0.8,
			ground = not ap.allowIndoors,
			followable = true,
			onFailed = function(_, rwhy)
				if ap.active and ap.gen == myGen then
					if M.AutopilotRecover(rwhy or "move_failed") then return end
					M.AutopilotStop(rwhy or "move_failed")
				end
			end,
			onDone = function(_, status)
				if ap.active and ap.gen == myGen then
					if status == "ok" then
						ap.guideArrived = true
					else
						if M.AutopilotRecover(status) then return end
						M.AutopilotStop(status)
					end
				end
			end,
		})
		if tok == nil then
			return false
		end
		ap.orderToken = tok
	end

	local function startWatch()
		if not ap.active or ap.gen ~= myGen then return end
		apHideGuide(guide)
		M.AutopilotStartWatchdog(myGen)
	end
	if Script ~= nil and Script.SetTimer ~= nil then
		Script.SetTimer(250, startWatch)
	else
		startWatch()
	end
	return true
end

function M.AutopilotStartWatchdog(gen)
	local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
	local function tick()
		local ap = M.ap
		if not ap.active or ap.gen ~= gen then return end
		if not M.AutopilotIsEnabled() then M.AutopilotStop("disabled"); return end
		if M.apMapUi ~= nil and M.apMapUi.open then
			local nowPause = apNow()
			ap.lastProgressAt = nowPause
			ap.guideLastProgressAt = nowPause
			ap.followLostAt = nil
			if Script ~= nil and Script.SetTimer ~= nil then
				Script.SetTimer(200, tick)
			end
			return
		end
		me = M.Player ~= nil and M.Player() or rawget(_G, "player")
		if me == nil or me.GetWorldPos == nil then M.AutopilotStop("no_player"); return end

		local isFol = false
		if ap.guide ~= nil and ap.guide.id ~= nil then
			pcall(function()
				if me.actor ~= nil and me.actor.IsFollowing ~= nil then
					isFol = apBool(me.actor:IsFollowing(ap.guide.id))
				end
			end)
		end
		local blocked = M.AutopilotIsBlockedState(me, {
			activeWalk = true,
			isFollowing = isFol or (not ap.followArmed),
		})
		if blocked ~= nil then M.AutopilotStop(blocked); return end

		local inDlgNow = (M.InDialog ~= nil and M.InDialog()) == true
		if inDlgNow and isFol then
			if not ap.ambientBarkLogged then
				ap.ambientBarkLogged = true
				local pLog = me:GetWorldPos() or { x = 0, y = 0, z = 0 }
				apLog(string.format("BRIDGE autopilot ignore_ambient_bark pos=%.2f,%.2f,%.2f",
					pLog.x or 0, pLog.y or 0, pLog.z or 0))
			end
		else
			ap.ambientBarkLogged = false
		end

		local danger, whyDanger = M.AutopilotIsInDanger(me)
		if danger then M.AutopilotStop(whyDanger or "danger"); return end

		local now = apNow()
		local pp = me:GetWorldPos()
		local cliff, whyCliff = M.AutopilotCliffAhead(me, pp)
		if cliff then M.AutopilotStop(whyCliff or "cliff"); return end

		if not ap.allowIndoors and M.AutopilotIsIndoors(pp) then
			if ap.indoorsSince == nil then ap.indoorsSince = now end
			if (now - ap.indoorsSince) >= (M.apIndoorGraceSec or 5.5) then
				M.AutopilotStop("indoors"); return
			end
		else
			ap.indoorsSince = nil
		end
		if not ap.allowPrivate and M.AutopilotIsPrivate(pp) then
			M.AutopilotStop("private"); return
		end

		if ap.targetEntity ~= nil and ap.targetEntity.GetWorldPos ~= nil then
			local tp = ap.targetEntity:GetWorldPos()
			if tp ~= nil then ap.targetPos = { x = tp.x, y = tp.y, z = tp.z } end
		end

		if M.AutopilotAreaEdgeReached(pp, ap.targetPos, ap.areaRadius, ap.stopDist) then
			M.AutopilotStop("arrived"); return
		end

		if ap.guide == nil or ap.guide.GetWorldPos == nil then
			M.AutopilotStop("guide_lost"); return
		end
		local gp = ap.guide:GetWorldPos()
		local distGoalG = ap.targetPos ~= nil and apDist2d(gp, ap.targetPos) or 1e9
		if distGoalG <= math.max(1.8, (ap.areaRadius or 0)) then
			ap.guideArrived = true
		end
		if ap.guideArrived and apDist2d(pp, gp) <= 4.8 then
			M.AutopilotStop("arrived"); return
		end
		if not ap.allowPrivate and M.AutopilotIsPrivate(gp) then
			M.AutopilotStop("threshold"); return
		end

		local checkDoorway = (not ap.allowIndoors)
			and ap.targetPos ~= nil
			and M.AutopilotIsIndoors(ap.targetPos)
			and apDist2d(pp, ap.targetPos) <= 12.0
		if checkDoorway and M.AutopilotIsIndoors(gp) then
			M.AutopilotStop("indoors"); return
		end

		-- Lookahead 1.8m ahead of Henry for private boundary (or indoor target doorway) before crossing
		if (not ap.allowPrivate or checkDoorway) and me.GetDirectionVector ~= nil then
			local dir = nil
			pcall(function() dir = me:GetDirectionVector() end)
			if dir ~= nil then
				local fl = math.sqrt((dir.x or 0)^2 + (dir.y or 0)^2)
				if fl > 1e-4 then
					local ahead = { x = pp.x + (dir.x / fl) * 1.8, y = pp.y + (dir.y / fl) * 1.8, z = pp.z }
					if not ap.allowPrivate and M.AutopilotIsPrivate(ahead) then
						M.AutopilotStop("threshold"); return
					end
					if checkDoorway and M.AutopilotIsIndoors(ahead) then
						M.AutopilotStop("indoors"); return
					end
				end
			end
		end
		-- Anti-spin follow engagement: wait until guide has moved >= 1.2m away before calling StartFollow
		if not ap.followArmed then
			if apDist2d(pp, gp) >= 1.2 then
				ap.followArmed = true
				ap.startedAt = now
				pcall(function()
					if me.actor ~= nil and me.actor.StartFollow ~= nil then
						me.actor:StartFollow(ap.guide.id)
					end
				end)
			end
		else
			-- Check follow engagement / manual takeover / non-user drop recovery
			if isFol then
				ap.followedOnce = true
				ap.followLostAt = nil
			elseif ap.userCancelled then
				M.AutopilotStop("manual"); return
			elseif not ap.followedOnce and (now - ap.startedAt) <= 2.2 then
				pcall(function()
					if me.actor ~= nil and me.actor.CanFollow ~= nil and apBool(me.actor:CanFollow(ap.guide.id)) then
						me.actor:StartFollow(ap.guide.id)
					end
				end)
			else
				pcall(function()
					if me.actor ~= nil and me.actor.StartFollow ~= nil then
						if me.actor.CanFollow == nil or apBool(me.actor:CanFollow(ap.guide.id)) then
							me.actor:StartFollow(ap.guide.id)
						end
					end
				end)
				if ap.followLostAt == nil then ap.followLostAt = now end
				if (now - ap.followLostAt) >= 1.2 then
					if M.AutopilotRecover("follow_lost") then return end
					M.AutopilotStop("follow_lost"); return
				end
			end
		end

		-- Stuck watchdog (never disabled while guide is waiting for Henry; fast-recovers if separated)
		local gap = apDist2d(pp, gp)
		local zGap = math.abs((gp.z or 0) - (pp.z or 0))
		if ap.lastPos == nil or apDist2d(pp, ap.lastPos) >= 0.5 then
			ap.lastPos = { x = pp.x, y = pp.y, z = pp.z }
			ap.lastProgressAt = now
		else
			local stuckLimit = (zGap > 1.5 or gap > 10.0) and 2.5 or 6.0
			if (now - ap.lastProgressAt) > stuckLimit then
				local why = (zGap > 1.5 or gap > 10.0) and "guide_separated" or "stuck"
				if M.AutopilotRecover(why) then return end
				M.AutopilotStop("stuck"); return
			end
		end

		M.AutopilotRenderHud()
		if Script ~= nil and Script.SetTimer ~= nil then
			Script.SetTimer(200, tick)
		end
	end
	if Script ~= nil and Script.SetTimer ~= nil then
		Script.SetTimer(200, tick)
	end
end

function M.AutopilotGo(target, opts)
	opts = opts or {}
	if not M.AutopilotIsEnabled() then
		apBanner("@ui_mn_ap_disabled")
		return false, "disabled"
	end
	local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
	if me == nil or me.GetWorldPos == nil then return false, "no_player" end

	local allowIndoors = opts.allowIndoors == true
	local allowPrivate = opts.allowPrivate == true

	local blockReason = M.AutopilotStartBlockReason(me, opts)
	if blockReason ~= nil then
		if blockReason == "mounted" then
			apBanner("@ui_mn_ap_mounted")
		elseif blockReason == "combat" or blockReason == "hostile" or blockReason == "damage" or blockReason == "danger" then
			apBanner("@ui_mn_ap_danger")
		elseif blockReason == "indoors" then
			apBanner("@ui_mn_ap_indoors")
		elseif blockReason == "private" then
			apBanner("@ui_mn_ap_private")
		end
		return false, blockReason
	end

	local pp = me:GetWorldPos()

	-- Resolve target
	local destPos, targetEntity, areaRadius, label = nil, nil, tonumber(opts.areaRadius or opts.radius) or 0, opts.label
	if target == "next" or target == nil then
		local list = M.AutopilotShortlist(me)
		if #list == 0 then
			apBanner("@ui_mn_ap_no_target")
			return false, "no_target"
		end
		local top = list[1]
		destPos = apVec(top.pos)
		targetEntity = top.entity
		areaRadius = tonumber(top.radius) or areaRadius
		label = label or top.label
	elseif type(target) == "string" then
		local sp, ent = M.AutopilotResolveSoulPos(target)
		if sp == nil then
			apBanner("@ui_mn_ap_not_found")
			return false, "not_found"
		end
		destPos = sp
		targetEntity = ent
		label = label or (M.soulNames and M.soulNames[target]) or target
	elseif type(target) == "table" then
		if target.pos ~= nil then
			destPos = apVec(target.pos)
			targetEntity = target.entity or targetEntity
			areaRadius = tonumber(target.radius or target.areaRadius) or areaRadius
			label = label or target.label
		else
			destPos = apVec(target)
			areaRadius = tonumber(target.radius or target.areaRadius) or areaRadius
			label = label or target.label
		end
	end
	if destPos == nil then
		apBanner("@ui_mn_ap_no_target")
		return false, "invalid_target"
	end
	label = tostring(label or "Destination")
	local stopDist = tonumber(opts.stopDist) or 3.8

	if M.AutopilotAreaEdgeReached(pp, destPos, areaRadius, stopDist) then
		apBanner("@ui_mn_ap_arrived")
		return true, "already_there"
	end

	local donor = M.AutopilotFindDonorGuid(me)
	if donor == nil then return false, "no_donor" end

	if M.ap.active then M.AutopilotStop("preempted") end
	M.AutopilotPickerClose()

	M.apSeq = M.apSeq + 1
	local gname = "mn_ap_guide_" .. tostring(M.apSeq)
	local sx, sy, sz, fx, fy = apSpawnGuideNearPlayer(me, pp, destPos, 0)

	local okSpawn, guide = pcall(System.SpawnEntity, {
		class = "NPC",
		name = gname,
		position = { x = sx, y = sy, z = sz },
		orientation = { x = fx, y = fy, z = 0 },
		properties = {
			guidSharedSoulId = donor,
			PerceptibleObjectAI = false,
		},
	})
	if not okSpawn or guide == nil then
		return false, "spawn_failed"
	end
	guide.GetActions = function() return {} end
	apHideGuide(guide)

	local ap = M.ap
	ap.gen = ap.gen + 1
	local myGen = ap.gen
	ap.active = true
	ap.guide = guide
	ap.guideName = gname
	ap.followedOnce = false
	ap.guideArrived = false
	ap.startedAt = apNow()
	ap.targetPos = destPos
	ap.targetEntity = targetEntity
	ap.areaRadius = areaRadius
	ap.stopDist = stopDist
	ap.label = label
	ap.allowIndoors = allowIndoors
	ap.allowPrivate = allowPrivate
	ap.lastPos = { x = pp.x, y = pp.y, z = pp.z }
	ap.lastProgressAt = ap.startedAt
	ap.indoorsSince = nil
	ap.trespassLogged = false
	ap.ambientBarkLogged = false
	ap.userCancelled = false
	ap.recoveries = 0
	ap.lastRecoverAt = 0
	ap.followLostAt = nil
	ap.followArmed = false
	ap.guideHold = false
	ap.legMode = "direct"
	ap.legPos = destPos
	ap.legTryIdx = 0
	ap.legFailCount = 0
	ap.moveEpoch = 0
	ap.guideStartPos = { x = sx, y = sy, z = sz }
	ap.guideLastPos = { x = sx, y = sy, z = sz }
	ap.guideLastProgressAt = ap.startedAt
	ap.lastHealth = nil
	pcall(function() if me.soul ~= nil and me.soul.GetState ~= nil then ap.lastHealth = tonumber(me.soul:GetState("health")) end end)
	ap.onArrived = opts.onArrived
	ap.onStopped = opts.onStopped
	ap.onFailed = opts.onFailed

	local initSpeed = M.AutopilotDesiredPace(me, 0)
	ap.lastGuideSpeed = initSpeed
	if M.NpcOrder ~= nil then
		local tok, oerr = M.NpcOrder(guide, {
			pos = destPos,
			speed = initSpeed,
			stopDist = 0.8,
			ground = not allowIndoors,
			followable = true,
			onFailed = function(_, why)
				if ap.active and ap.gen == myGen then
					if M.AutopilotRecover(why or "move_failed") then return end
					M.AutopilotStop(why or "move_failed")
				end
			end,
			onDone = function(_, status)
				if ap.active and ap.gen == myGen then
					if status == "ok" then
						ap.guideArrived = true
					else
						if M.AutopilotRecover(status) then return end
						M.AutopilotStop(status)
					end
				end
			end,
		})
		if tok == nil then
			M.AutopilotStop(oerr or "order_failed")
			return false, oerr or "order_failed"
		end
		ap.orderToken = tok
	end

	M.AutopilotArmMaps(me)
	M.AutopilotEnableMap(M.apActiveMap, true)
	M.AutopilotRenderHud()

	local function startWatch()
		if not ap.active or ap.gen ~= myGen then return end
		apHideGuide(guide)
		M.AutopilotStartWatchdog(myGen)
	end
	if Script ~= nil and Script.SetTimer ~= nil then
		Script.SetTimer(250, startWatch)
	else
		startWatch()
	end

	apLog(string.format("BRIDGE autopilot start target=%s pos=%.2f,%.2f,%.2f radius=%.1f indoors=%s private=%s",
		label, destPos.x, destPos.y, destPos.z, areaRadius, tostring(allowIndoors), tostring(allowPrivate)))
	return true, myGen
end

-- ---- Shortlist Picker & Input Handling --------------------------------------

function M.AutopilotCanOpenPicker(me)
	if not M.AutopilotIsEnabled() then return false end
	if me == nil then return false end
	if M.active or (M.InDialog and M.InDialog()) then return false end
	if M.rayMode then return false end
	local danger = M.AutopilotIsInDanger(me)
	if danger then return false end
	return true
end

function M.AutopilotPickerGuard(gen)
	local function tick()
		if not M.apPicker.open or M.apPicker.gen ~= gen then return end
		local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
		if not M.AutopilotIsEnabled() or me == nil or M.active or (M.InDialog and M.InDialog()) or M.AutopilotIsInDanger(me) then
			M.AutopilotPickerClose()
			return
		end
		if Script ~= nil and Script.SetTimer ~= nil then
			Script.SetTimer(400, tick)
		end
	end
	if Script ~= nil and Script.SetTimer ~= nil then
		Script.SetTimer(400, tick)
	end
end

function M.AutopilotPickerOpen()
	if not M.AutopilotIsEnabled() then return false end
	local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
	if not M.AutopilotCanOpenPicker(me) then return false end
	M.AutopilotSyncVanillaQuests()
	local list = M.AutopilotShortlist(me)
	M.apPicker.gen = (M.apPicker.gen or 0) + 1
	M.apPicker.open = true
	M.apPicker.items = list
	M.apPicker.idx = (#list > 0) and 1 or 0
	M.apPicker.scroll = 1
	M.apPicker.lastStickAt = 0
	M.AutopilotEnableMap(M.apPickerMap, true)
	M.AutopilotRenderHud()
	M.AutopilotPickerGuard(M.apPicker.gen)
	apLog("BRIDGE autopilot picker open count=" .. tostring(#list))
	return true
end

function M.AutopilotPickerClose()
	M.apPicker.gen = (M.apPicker.gen or 0) + 1
	if not M.apPicker.open then return end
	M.apPicker.open = false
	M.apPicker.items = {}
	M.apPicker.idx = 1
	M.apPicker.scroll = 1
	M.AutopilotEnableMap(M.apPickerMap, false)
	M.AutopilotRenderHud()
	apLog("BRIDGE autopilot picker close")
end

function M.AutopilotPickerMove(delta)
	local items = M.apPicker.items or {}
	if not M.apPicker.open or #items == 0 then return false end
	local vis = M.apPicker.visibleRows or 5
	local idx = math.max(1, math.min(#items, (M.apPicker.idx or 1) + delta))
	local scroll = M.apPicker.scroll or 1
	if idx < scroll then scroll = idx end
	if idx > scroll + vis - 1 then scroll = idx - vis + 1 end
	M.apPicker.idx = idx
	M.apPicker.scroll = math.max(1, scroll)
	M.AutopilotRenderHud()
	return true
end

function M.AutopilotPickerChoose(idx)
	local item = M.apPicker.items[idx or M.apPicker.idx]
	M.AutopilotPickerClose()
	if item == nil then return false end
	return M.AutopilotGo(item)
end

function M.AutopilotTriggerTap()
	if not M.AutopilotIsEnabled() then return false end
	if M.ap.active then
		M.AutopilotStop("key")
		return true
	end
	if M.apPicker.open then
		if #M.apPicker.items > 0 then
			return M.AutopilotPickerChoose(M.apPicker.idx)
		end
		M.AutopilotPickerClose()
		return true
	end
	return M.AutopilotGo("next")
end

function M.AutopilotOnAction(action, activation, value)
	if not M.AutopilotIsEnabled() then return false end
	if action == "ap_dev_kb" then
		if activation == "press" or math.abs(tonumber(value) or 0) > 0.25 then
			M.AutopilotSetInputDevice("kb")
		end
		return false
	elseif action == "ap_dev_xbox" then
		if activation == "press" or math.abs(tonumber(value) or 0) > 0.25 then
			M.AutopilotSetInputDevice("xbox")
		end
		return false
	elseif action == "ap_dev_ps" then
		if activation == "press" or math.abs(tonumber(value) or 0) > 0.25 then
			M.AutopilotSetInputDevice("ps")
		end
		return false
	end
	if action == "map_ui_walk" or action == "map_ui_walk_kb" or action == "map_ui_walk_xbox" or action == "map_ui_walk_ps" then
		if action == "map_ui_walk_kb" then
			M.AutopilotSetInputDevice("kb")
		elseif action == "map_ui_walk_xbox" then
			M.AutopilotSetInputDevice("xbox")
		elseif action == "map_ui_walk_ps" then
			M.AutopilotSetInputDevice("ps")
		end
		if activation == "press" and M.apMapUi and M.apMapUi.open then
			-- Leave Fast Travel points to vanilla A/E fast travel
			if M.apMapUi.hoveredFastTravel ~= nil then
				return false
			end
			-- Do not steal A/E while cursor is outside the active map canvas (Legend/Quests panels)
			if M.apMapUi.cursorOnMap == false then
				return false
			end
			M.AutopilotArmFromMap()
			return true
		end
		return false
	elseif action == "map_ui_close" then
		if activation == "press" and M.apMapUi and M.apMapUi.open then
			M.AutopilotOnMapClosed("key")
		end
		return false
	end
	if action == "map_sprint" then
		M.apSprintHeld = (activation == "press")
		return false
	elseif action == "map_walk_toggle" then
		if activation == "press" then M.apWalkToggle = not M.apWalkToggle end
		return false
	elseif action == "map_cancel_move" or action == "map_cancel_pad" then
		local inMapGrace = M.apMapUi ~= nil and (M.apMapUi.open
			or ((M.apMapUi.closedAt or 0) > 0 and (apNow() - M.apMapUi.closedAt) < 0.75))
		if inMapGrace then return false end
		if M.ap.active and activation == "press" then
			M.ap.userCancelled = true
			M.AutopilotStop("manual")
		end
		return false
	elseif action == "map_cancel_stick_x" or action == "map_cancel_stick_y" then
		local inMapGrace = M.apMapUi ~= nil and (M.apMapUi.open
			or ((M.apMapUi.closedAt or 0) > 0 and (apNow() - M.apMapUi.closedAt) < 0.75))
		if inMapGrace then return false end
		if M.ap.active and math.abs(tonumber(value) or 0) > 0.45 then
			M.ap.userCancelled = true
			M.AutopilotStop("manual")
		end
		return false
	end

	-- Picker navigation (modal while open; persists after releasing LB/N)
	if M.apPicker.open then
		if action == "map_pick_hold_release" and activation == "release" then
			M.apTrigDown = false
			M.apTrigOpenedPicker = false
			M.apLbHeld = false
			return true
		end
		if action == "map_pick_stick_y" then
			local v = tonumber(value) or 0
			local now = apNow()
			if math.abs(v) > 0.55 and (now - (M.apPicker.lastStickAt or 0)) >= 0.20 then
				M.apPicker.lastStickAt = now
				if v > 0 then
					M.AutopilotPickerMove(-1)
				else
					M.AutopilotPickerMove(1)
				end
			end
			return true
		end
		if activation == "press" then
			local n = tonumber(string.match(action, "^map_pick_(%d)$"))
			if n ~= nil then
				local targetIdx = (M.apPicker.scroll or 1) + (n - 1)
				if M.apPicker.items[targetIdx] ~= nil then
					return M.AutopilotPickerChoose(targetIdx)
				end
				return true
			end
			if action == "map_pick_next" then
				M.AutopilotPickerMove(1)
				return true
			elseif action == "map_pick_prev" then
				M.AutopilotPickerMove(-1)
				return true
			elseif action == "map_pick_go" then
				if #M.apPicker.items > 0 then
					return M.AutopilotPickerChoose(M.apPicker.idx)
				end
				M.AutopilotPickerClose()
				return true
			elseif action == "map_pick_close" then
				M.AutopilotPickerClose()
				return true
			end
		end
		return true
	end

	-- Controller LB hold opens persistent destination picker outside combat/dialog/Look-at
	if action == "map_pad_lb" then
		if M.apMapUi and M.apMapUi.open then return false end
		if activation == "press" then
			M.apLbHeld = true
			return false
		elseif activation == "hold" then
			if not M.apLbHeld then return false end
			local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
			if M.spotArmed == nil and M.AutopilotCanOpenPicker(me) and not M.apPicker.open then
				return M.AutopilotPickerOpen()
			end
			return false
		elseif activation == "release" then
			M.apLbHeld = false
			return false
		end
		return false
	end

	-- Main trigger key (N by default): hold opens persistent destination picker outside combat; tap walks/stops
	if action == "map_trigger" then
		if M.apMapUi and M.apMapUi.open then return false end
		if M.active or (M.InDialog and M.InDialog()) then return false end
		if activation == "press" then
			M.apTrigDown = true
			M.apTrigAt = apNow()
			M.apTrigOpenedPicker = false
			return true
		elseif activation == "hold" then
			if not M.apTrigDown then return false end
			local me = M.Player ~= nil and M.Player() or rawget(_G, "player")
			if M.AutopilotCanOpenPicker(me) and not M.apPicker.open then
				M.apTrigOpenedPicker = true
				M.AutopilotPickerOpen()
			end
			return true
		elseif activation == "release" then
			local wasDown = M.apTrigDown
			local wasOpened = M.apTrigOpenedPicker
			M.apTrigDown = false
			M.apTrigOpenedPicker = false
			if M.apVoiceListening then
				M.apVoiceListening = false
				apLog("BRIDGE autopilot voice stop")
				M.AutopilotRenderHud()
				return true
			end
			if wasDown and not wasOpened and (apNow() - M.apTrigAt) < 0.38 then
				return M.AutopilotTriggerTap()
			end
			return true
		end
	end
	return false
end

-- ---- Tier 2 Voice Target Hook & Testing Console -----------------------------

function M.AutopilotVoiceTarget(kind, arg1, arg2, arg3, label)
	if not M.AutopilotIsEnabled() then
		apBanner("@ui_mn_ap_disabled")
		return false
	end
	if kind == "stop" then
		return M.AutopilotStop("voice")
	elseif kind == "next" then
		return M.AutopilotGo("next")
	elseif kind == "marker" then
		if M.apMapCache.checkpoint == nil then
			M.AutopilotShowNotice("No map waypoint set", 2.8)
			return false, "no_marker"
		end
		return M.AutopilotGo({ pos = M.apMapCache.checkpoint, label = label or "Map Waypoint" })
	elseif kind == "soul" then
		return M.AutopilotGo(tostring(arg1 or ""), { label = label })
	elseif kind == "pos" then
		local x, y, r = tonumber(arg1), tonumber(arg2), tonumber(arg3) or 0
		if x == nil or y == nil then return false, "bad_pos" end
		return M.AutopilotGo({ pos = { x = x, y = y }, radius = r, label = label or "Destination" })
	elseif kind == "notfound" then
		local what = tostring(label or arg1 or "")
		if what ~= "" then
			M.AutopilotShowNotice("Couldn't find '" .. what .. "'", 3.0)
		else
			apBanner("@ui_mn_ap_not_found")
		end
		return false
	end
	return false
end

function M.AutopilotConsole(words)
	words = words or {}
	local w1 = words[1]
	if w1 == nil or w1 == "" then
		apLog("[Moonshine] usage: /autowalk stop | next | <soul> | <x> <y> [z] [indoors] [private]")
		return false
	end
	local lw1 = string.lower(tostring(w1))
	if lw1 == "stop" then
		return M.AutopilotStop("console")
	elseif lw1 == "next" then
		return M.AutopilotGo("next")
	end
	local x, y = tonumber(words[1]), tonumber(words[2])
	if x ~= nil and y ~= nil then
		local z = tonumber(words[3])
		local allowIndoors, allowPrivate = false, false
		for i = 3, #words do
			local f = string.lower(tostring(words[i]))
			if f == "indoors" then allowIndoors = true
			elseif f == "private" then allowPrivate = true end
		end
		return M.AutopilotGo({ x = x, y = y, z = z }, {
			allowIndoors = allowIndoors,
			allowPrivate = allowPrivate,
			label = string.format("%.0f,%.0f", x, y),
		})
	end
	local allowIndoors, allowPrivate = false, false
	for i = 2, #words do
		local f = string.lower(tostring(words[i]))
		if f == "indoors" then allowIndoors = true
		elseif f == "private" then allowPrivate = true end
	end
	return M.AutopilotGo(tostring(w1), { allowIndoors = allowIndoors, allowPrivate = allowPrivate })
end

function M.AutopilotCleanup()
	M.ap.active = false
	M.ap.gen = M.ap.gen + 1
	M.ap.guideArrived = false
	M.ap.indoorsSince = nil
	M.ap.trespassLogged = false
	M.ap.ambientBarkLogged = false
	M.ap.userCancelled = false
	M.ap.recoveries = 0
	M.ap.lastRecoverAt = 0
	M.ap.followLostAt = nil
	M.ap.followArmed = false
	M.ap.guideHold = false
	M.ap.lastGuideSpeed = nil
	M.ap.moveEpoch = 0
	M.ap.legMode = "direct"
	M.ap.legPos = nil
	M.ap.legTryIdx = 0
	M.ap.legFailCount = 0
	M.ap.guideStartPos = nil
	M.ap.guideLastPos = nil
	M.ap.guideLastProgressAt = 0
	M.apWatcherGen = M.apWatcherGen + 1
	M.apVoiceListening = false
	M.apTrigDown = false
	M.apTrigOpenedPicker = false
	M.apLbHeld = false
	M.apPicker.gen = (M.apPicker.gen or 0) + 1
	M.apPicker.open = false
	M.apPicker.items = {}
	M.apPicker.idx = 1
	M.apPicker.scroll = 1
	M.apMapUi.open = false
	M.apMapUi.instanceId = nil
	M.apMapUi.hoveredText = nil
	M.apMapUi.hoveredFastTravel = nil
	M.apMapUi.pendingTarget = nil
	M.apMapUi.launchGen = (M.apMapUi.launchGen or 0) + 1
	M.apMapUi.fadeAnchored = false
	M.apMapUi.openedCount = 0
	M.apMapUi.closedAt = 0
	M.apMapUi.blockReason = nil
	M.apMapUi.placedMarker = false
	M.apMapUi.prevCheckpoint = nil
	M.apInputDevice = "kb"
	M.AutopilotStopMapFade()
	M.AutopilotEnableMap(M.apMapScreenMap, false)
	M.apListenerId = nil
	M.apQuestLogRegistered = false
	M.AutopilotRemoveGuides()
	M.AutopilotLoadConfig()
	M.AutopilotArmMaps()
	M.AutopilotHudHide()
	M.AutopilotSnapshotQuestDigests(false)
	M.AutopilotWatchQuestStage()
end
