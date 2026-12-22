-- Unit tests for on-foot Autopilot Travel (mod/assets/pak/Scripts/mods/moonshine_autopilot.lua).
local cases = {}
local order = {}
local function case(name, fn) cases[name] = fn; order[#order + 1] = name end

local function setupWorld(E, M)
	E.labels = { interior = false }
	E.terrainZ = 10
	player:SetWorldPos({ x = 100, y = 100, z = 10 })
	player:SetDirectionVector({ x = 0, y = 1, z = 0 })
	player.soul.states.stamina = 100
	player.soul.states.health = 100
	player.soul.stats.enc = 10
	player.soul.stats.cap = 100
	local npc = E.soul("kkut_man_1", { pos = { x = 100, y = 160, z = 10 } })
	npc.soul.GetId = function() return "guid-donor-1" end
	M.apGuideDonorGuid = nil
	M.AutopilotCleanup()
	return npc
end

case("autopilot_config_disable", function(E, M, check)
	setupWorld(E, M)
	E.files["mods/moonshine_names/autopilot.cfg"] = "# comment\nenabled = false\nshow_hints = false\nkey = k\n"
	local cfg = M.AutopilotLoadConfig()
	check(cfg.enabled == false, "cfg enabled should be false")
	check(cfg.show_hints == false, "cfg show_hints should be false")
	check(cfg.key == "k", "cfg key should be k")
	check(not M.AutopilotIsEnabled(), "AutopilotIsEnabled must be false")
	local ok, reason = M.AutopilotGo({ x = 100, y = 160, z = 10 })
	check(ok == false and reason == "disabled", "expected disabled, got " .. tostring(reason))
end)

case("autopilot_tier2_override_disable", function(E, M, check)
	setupWorld(E, M)
	E.files["mods/moonshine_names/autopilot.cfg"] = "enabled = true\n"
	M.AutopilotLoadConfig()
	check(M.AutopilotIsEnabled(), "enabled initially")
	local ok = M.AutopilotGo({ x = 100, y = 160, z = 10 })
	check(ok == true, "should start while enabled")
	M.AutopilotSetEnabled(false)
	check(not M.AutopilotIsEnabled(), "Tier 2 override must disable")
	check(M.AutopilotState().active == false, "must stop active walk on disable")
end)

case("autopilot_strictly_on_foot_refuses_mounted", function(E, M, check)
	setupWorld(E, M)
	E.mounted = true
	local ok, reason = M.AutopilotGo({ x = 100, y = 160, z = 10 })
	check(ok == false and reason == "mounted", "expected mounted refusal, got " .. tostring(reason))
end)

case("autopilot_blocks_indoors_and_private_and_allows_testing_bypass", function(E, M, check)
	setupWorld(E, M)
	E.labels = { interior = true }
	local ok1, r1 = M.AutopilotGo({ x = 100, y = 160, z = 10 })
	check(ok1 == false and r1 == "indoors", "expected indoors refusal, got " .. tostring(r1))

	E.labels = { interior = false, prohibited = true }
	local ok2, r2 = M.AutopilotGo({ x = 100, y = 160, z = 10 })
	check(ok2 == false and r2 == "private", "expected prohibited refusal, got " .. tostring(r2))

	-- Regression: Hole in the Wall yard / city gate static labels must NOT block start on their own
	for _, lbl in ipairs({ "private", "personal", "semipersonal", "closedCastleArea" }) do
		E.labels = { interior = false, [lbl] = true }
		local okL, rL = M.AutopilotGo({ x = 100, y = 160, z = 10 })
		check(okL == true, "static label '" .. lbl .. "' must NOT falsely refuse start (got " .. tostring(rL) .. ")")
		M.AutopilotStop("test")
	end

	-- Authoritative <GetTrespass> signal from interrupt_teleport.xml DOES block unless allowPrivate=true
	E.labels = { interior = false }
	local stopWhy = nil
	M.AutopilotGo({ x = 100, y = 160, z = 10 }, { onStopped = function(r) stopWhy = r end })
	local g1 = System.GetEntityByName(M.AutopilotState().guideName)
	local d1 = { mn_playerTrespassBlocked = true, mn_guideTrespassBlocked = false }
	local keep1 = M.AutopilotGuideStep(g1, d1)
	check(keep1 == false and d1.mn_followActive == false and stopWhy == "private",
		"GetTrespass blocked before follow must stop with private (got " .. tostring(stopWhy) .. ")")

	stopWhy = nil
	M.AutopilotGo({ x = 100, y = 160, z = 10 }, { onStopped = function(r) stopWhy = r end })
	local g2 = System.GetEntityByName(M.AutopilotState().guideName)
	M.ap.followedOnce = true
	local d2 = { mn_playerTrespassBlocked = false, mn_guideTrespassBlocked = true }
	local keep2 = M.AutopilotGuideStep(g2, d2)
	check(keep2 == false and d2.mn_followActive == false and stopWhy == "threshold",
		"GetTrespass blocked while following must stop with threshold (got " .. tostring(stopWhy) .. ")")

	M.AutopilotGo({ x = 100, y = 160, z = 10 }, { allowPrivate = true })
	local g3 = System.GetEntityByName(M.AutopilotState().guideName)
	local d3 = { mn_playerTrespassBlocked = true, mn_guideTrespassBlocked = true }
	local keep3 = M.AutopilotGuideStep(g3, d3)
	check(keep3 == true and d3.mn_followActive == true, "allowPrivate=true must bypass GetTrespass block")
	M.AutopilotStop("test")

	E.labels = { interior = true, prohibited = true }
	local ok3, _ = M.AutopilotGo({ x = 100, y = 160, z = 10 }, { allowIndoors = true, allowPrivate = true })
	check(ok3 == true, "allowIndoors + allowPrivate must succeed for automated testing")
	M.AutopilotStop("test")

	local ok4 = M.AutopilotConsole({ "100", "160", "10", "indoors", "private" })
	check(ok4 == true, "/autowalk x y z indoors private must succeed")
	check(M.AutopilotState().allowIndoors == true and M.AutopilotState().allowPrivate == true, "flags persisted")
	M.AutopilotStop("test")
end)

case("autopilot_area_edge_stops_at_perimeter", function(E, M, check)
	setupWorld(E, M)
	check(not M.AutopilotAreaEdgeReached({ x = 100, y = 100 }, { x = 100, y = 120 }, 15, 2.2), "20m away outside 15m radius")
	check(M.AutopilotAreaEdgeReached({ x = 100, y = 107 }, { x = 100, y = 120 }, 15, 2.2), "13m away inside 13.5m edge")

	local arrived = false
	local ok = M.AutopilotGo({ pos = { x = 100, y = 160, z = 10 }, radius = 20, label = "Bandit Camp" }, {
		onArrived = function() arrived = true end,
	})
	check(ok == true, "walk to area started")
	E.advance(700)
	player:SetWorldPos({ x = 100, y = 142, z = 10 }) -- 18m from center (< 20 - 1.5)
	E.advance(300)
	check(arrived == true and M.AutopilotState().active == false, "must stop cleanly at outer edge of area objective")
end)

case("autopilot_watchdog_aborts_danger_cliff_threshold_manual", function(E, M, check)
	setupWorld(E, M)
	-- 1. Combat danger
	local stopWhy = nil
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, { onStopped = function(r) stopWhy = r end })
	E.advance(700)
	E.combatDanger = true
	E.advance(300)
	check(stopWhy == "combat" and not M.AutopilotState().active, "must abort on combat danger: " .. tostring(stopWhy))
	E.combatDanger = false

	-- 2. HP drop
	stopWhy = nil
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, { onStopped = function(r) stopWhy = r end })
	E.advance(700)
	player.soul.states.health = 90
	E.advance(300)
	check(stopWhy == "damage", "must abort on health drop: " .. tostring(stopWhy))
	player.soul.states.health = 100

	-- 3. Cliff ahead (sheer raw-terrain drop, no nearby guide)
	stopWhy = nil
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, { onStopped = function(r) stopWhy = r end })
	E.advance(700)
	local cliffG = System.GetEntityByName(M.AutopilotState().guideName)
	if cliffG ~= nil then cliffG:SetWorldPos({ x = 100, y = 112, z = 10 }) end
	E.terrainZ = function(x, y) return (y > 101) and 2.0 or 10.0 end
	E.advance(300)
	check(stopWhy == "cliff", "must abort on cliff ahead: " .. tostring(stopWhy))
	E.terrainZ = 10

	-- 4. Prohibited boundary threshold ahead
	stopWhy = nil
	E.labels = function(p, lbl) return lbl == "prohibited" and p.y >= 101.5 end
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, { onStopped = function(r) stopWhy = r end })
	E.advance(700)
	E.advance(300)
	check(stopWhy == "threshold", "must stop at prohibited threshold: " .. tostring(stopWhy))
	E.labels = { interior = false }

	-- 4b. Brief interior archway (Kuttenberg city gatehouse) does NOT stop; staying indoors >= 5.5s DOES stop
	stopWhy = nil
	E.labels = { interior = false }
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, { onStopped = function(r) stopWhy = r end })
	E.advance(700)
	E.labels = { interior = true }
	for s = 1, 2 do
		player:SetWorldPos({ x = 100, y = 100 + s * 2, z = 10 })
		E.advance(1000)
	end
	check(stopWhy == nil and M.AutopilotState().active == true,
		"brief 2s archway passage must NOT abort autopilot (got " .. tostring(stopWhy) .. ")")
	E.labels = { interior = false }
	E.advance(500)
	E.labels = { interior = true }
	for s = 3, 9 do
		player:SetWorldPos({ x = 100, y = 100 + s * 2, z = 10 })
		E.advance(1000)
		if stopWhy ~= nil then break end
	end
	check(stopWhy == "indoors" and not M.AutopilotState().active,
		"staying indoors >= 5.5s must stop with indoors (got " .. tostring(stopWhy) .. ")")
	E.labels = { interior = false }

	-- 4c. Doorway stop when approaching an indoor target within 12m
	stopWhy = nil
	E.labels = function(p, lbl) return lbl == "interior" and p.y >= 101.5 end
	player:SetWorldPos({ x = 100, y = 100, z = 10 })
	M.AutopilotGo({ x = 100, y = 110, z = 10 }, { onStopped = function(r) stopWhy = r end })
	E.advance(700)
	E.advance(300)
	check(stopWhy == "indoors", "must stop cleanly outside indoor target doorway (got " .. tostring(stopWhy) .. ")")
	E.labels = { interior = false }

	-- 5. Manual WASD cancel
	stopWhy = nil
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, { onStopped = function(r) stopWhy = r end })
	E.advance(700)
	M.AutopilotOnAction("map_cancel_move", "press")
	check(stopWhy == "manual" and not M.AutopilotState().active, "must abort on manual move key")
end)

case("autopilot_pacing_overload_and_sprint", function(E, M, check)
	setupWorld(E, M)
	local s1, h1 = M.AutopilotDesiredPace(player, 2.0)
	check(s1 == "Run" and h1 == false, "default pace Run")

	M.apSprintHeld = true
	local s2, h2 = M.AutopilotDesiredPace(player, 2.0)
	check(s2 == "Sprint" and h2 == false, "sprint held -> Sprint")

	-- Overloaded forces Walk even when sprint held
	player.soul.stats.enc = 150
	player.soul.stats.cap = 100
	local s3, _ = M.AutopilotDesiredPace(player, 2.0)
	check(s3 == "Walk", "overloaded -> Walk")
	player.soul.stats.enc = 10

	-- Large gap pauses guide so player catches up (with hysteresis)
	local _, h4 = M.AutopilotDesiredPace(player, 5.2)
	check(h4 == true, "gap > 3.8m -> hold")
	local _, h5 = M.AutopilotDesiredPace(player, 3.0, true)
	check(h5 == true, "prevHold=true at gap=3.0m -> stay hold (>2.6m)")
	local _, h6 = M.AutopilotDesiredPace(player, 2.2, true)
	check(h6 == false, "prevHold=true at gap=2.2m -> resume (<=2.6m)")
end)

case("autopilot_shortlist_no_hint_and_onload_cleanup", function(E, M, check)
	setupWorld(E, M)
	E.hud.arrays = {}
	M.apMapCache.checkpoint = nil
	M.apMapCache.parsedQuestMarkers = {}
	M.apMapCache.questTimes = {}
	M.apQuestTouchCounter = 0
	M.apQuestTouchSeq = {}
	M.apQuestDigests = {}
	M.apLastUpdatedQuestId = nil

	local qid, q = nil, nil
	for id, rec in pairs(M.quests) do
		if rec.spot == nil and rec.target ~= nil and rec.giver ~= nil then qid, q = id, rec; break end
	end
	check(qid ~= nil, "need a quest with target and giver")
	local targetEnt = E.soul(q.target, { pos = { x = 220, y = 260, z = 10 } })
	M.soulNames[q.target] = "Target Person"
	-- Add a random nearby NPC that is NOT in any quest
	E.soul("random_npc_1", { pos = { x = 130, y = 100, z = 10 } })
	M.soulNames["random_npc_1"] = "Random Villager"

	M.state.quests[qid] = { accepted = true, handed = false, done = false, flags = {} }
	M.AutopilotSnapshotQuestDigests(false)
	M.state.quests[qid].flags.stage = "updated"
	M.AutopilotWatchQuestStage()
	E.advance(2100)
	local list = M.AutopilotShortlist(player)
	check(#list == 1 and list[1].label == "Target Person", "shortlist must contain only quest objective, got count=" .. tostring(#list) .. " #1=" .. tostring(list[1] and list[1].label))
	check(E.hud.shown[M.apHudElem] ~= true, "stage transition must NOT show debug hint UI")

	-- Guide invisibility & camera fix + OnLoad cleanup
	M.AutopilotGo(targetEnt:GetName())
	local gname = M.AutopilotState().guideName
	local g = System.GetEntityByName(gname)
	check(g ~= nil, "guide entity exists")
	check(g.scale == 1, "guide scale must remain 1 (got " .. tostring(g.scale) .. ") to avoid floor camera lock")
	check(#(g.drawSlotCalls or {}) == 0, "guide DrawSlot must NOT be called (breaks Slot-0 skeleton & camera pitch)")
	check(g.viewDistRatio == 0, "guide SetViewDistRatio(0) must be called")
	check(g.material == "materials/special/nodraw", "guide SetMaterial(nodraw) must be called")
	check(g.masterHidden ~= nil and g.masterHidden.slot == 0 and g.masterHidden.hide == true, "guide HideAttachmentMaster(0, true) must be called")
	check(g.attachmentsHidden ~= nil and g.attachmentsHidden.slot == 0 and g.attachmentsHidden.hide == true and g.attachmentsHidden.hideShadow == true, "guide HideAllAttachments(0, true, true) must be called")
	check(E.hud.shown[M.apHudElem] ~= true, "active walking must NOT show debug hint HUD")
	M.AutopilotCleanup()
	check(System.GetEntityByName(gname) == nil and not M.AutopilotState().active, "OnLoad cleanup removes guide")
end)

case("autopilot_arrives_at_follow_gap", function(E, M, check)
	setupWorld(E, M)
	local arrived = false
	local stopWhy = nil
	local ok = M.AutopilotGo({ x = 100, y = 114, z = 10, label = "Point Goal" }, {
		onArrived = function() arrived = true end,
		onStopped = function(r) stopWhy = r end,
	})
	check(ok == true, "point walk started")
	local g = System.GetEntityByName(M.AutopilotState().guideName)
	check(g ~= nil, "guide exists")
	-- Engage follow & watchdog
	E.advance(700)
	-- Guide settles 0.8m short of destination; Henry naturally stops ~3.5m behind guide (~4.3m from target)
	g:SetWorldPos({ x = 100, y = 113.2, z = 10 })
	player:SetWorldPos({ x = 100, y = 109.7, z = 10 })
	E.advance(300)
	check(arrived == true and stopWhy == nil and not M.AutopilotState().active,
		"must stop cleanly with reason=arrived at KCD2 follow gap (arrived=" .. tostring(arrived) .. " stopWhy=" .. tostring(stopWhy) .. ")")
end)

case("autopilot_picker_hold_lb_n_scroll_recency_and_controls", function(E, M, check)
	setupWorld(E, M)
	M.state.quests = {}
	M.apMapCache.checkpoint = nil
	M.apMapCache.parsedQuestMarkers = {}
	M.apMapCache.questTimes = {}
	M.apQuestTouchCounter = 0
	M.apQuestTouchSeq = {}
	M.apQuestDigests = {}
	M.apLastUpdatedQuestId = nil

	-- Seed a random NPC to verify it never appears in the quest-only picker
	E.soul("nonquest_man", { pos = { x = 125, y = 100, z = 10 } })
	M.soulNames["nonquest_man"] = "Gummy Lorenz"

	-- Seed 6 vanilla quest markers (one with an area polygon) and QuestLog LastUpdateTime ordering
	E.hud.arrays = {
		ApseMap = {
			QuestMarkers = {
				"Old Errand", "q_old", 1, 1, 0, 0, 150, 100, 0, 0,
				"Latest Hunt", "q_latest", 1, 1, 1, 0, 200, 120, 2, 210, 120, 200, 130, 1,
				"Middle Craft", "q_mid", 2, 1, 0, 0, 160, 140, 0, 2,
				"Fourth Talk", "q_4", 2, 1, 0, 0, 170, 150, 0, 3,
				"Fifth Guard", "q_5", 2, 1, 0, 0, 180, 160, 0, 4,
				"Sixth Camp", "q_6", 2, 1, 0, 0, 190, 170, 0, 5,
			},
		},
		ApseQuestLogList = {
			Quests = {
				"q_old", 1, 1, 100, 0, 1, "kut", true, "Henry",
				"q_mid", 2, 1, 500, 0, 1, "kut", true, "Henry",
				"q_latest", 1, 1, 900, 1, 1, "kut", true, "Henry",
				"q_4", 2, 1, 400, 0, 1, "kut", true, "Henry",
				"q_5", 2, 1, 300, 0, 1, "kut", true, "Henry",
				"q_6", 2, 1, 200, 0, 1, "kut", true, "Henry",
			},
		},
	}

	-- Add 1 active Moonshine quest (should sort above vanilla quests)
	local qid, q = nil, nil
	for id, rec in pairs(M.quests) do
		if rec.spot == nil and rec.target ~= nil then qid, q = id, rec; break end
	end
	if qid ~= nil then
		E.soul(q.target, { pos = { x = 240, y = 240, z = 10 } })
		M.soulNames[q.target] = "Moonshine Quest Target"
		M.state.quests[qid] = { accepted = true, handed = false, done = false, flags = {} }
		M.AutopilotSnapshotQuestDigests(false)
		M.state.quests[qid].flags.step = 2
		M.AutopilotSnapshotQuestDigests(true)
	end

	-- 1. Holding LB in combat must NOT open picker
	E.combatDanger = true
	M.AutopilotOnAction("map_pad_lb", "press")
	M.AutopilotOnAction("map_pad_lb", "hold")
	check(M.apPicker.open == false, "LB hold in combat must not open picker")
	M.AutopilotOnAction("map_pad_lb", "release")
	E.combatDanger = false

	-- 2. Holding LB outside combat opens picker; releasing LB leaves picker open indefinitely
	M.AutopilotOnAction("map_pad_lb", "press")
	M.AutopilotOnAction("map_pad_lb", "hold")
	check(M.apPicker.open == true, "LB hold outside combat must open picker")
	check(E.hud.shown[M.apHudElem] == true, "picker HUD visible when open")
	local html = E.hud.vars[M.apHudElem] and E.hud.vars[M.apHudElem].bodyHtml or ""
	check(string.find(html, "[v]", 1, true) ~= nil, "picker header should show ASCII [v] scroll indicator")
	check(string.find(html, "▲", 1, true) == nil and string.find(html, "▼", 1, true) == nil, "picker must not use unsupported Unicode triangle glyphs")
	M.AutopilotOnAction("map_pick_hold_release", "release")
	E.advance(15000)
	check(M.apPicker.open == true, "picker must persist after releasing LB and waiting 15s")

	-- Verify ordering: Moonshine quest first, then Latest Hunt (900), Middle Craft (500), Fourth (400)... and NO random NPC
	local items = M.apPicker.items
	check(#items == 7, "expected 7 quest objectives, got " .. tostring(#items))
	check(items[1].label == "Moonshine Quest Target", "item 1 should be Moonshine quest, got " .. tostring(items[1] and items[1].label))
	check(items[2].label == "Latest Hunt" and items[2].radius >= 9.5, "item 2 should be Latest Hunt with parsed area radius ~10m, got " .. tostring(items[2] and items[2].label) .. " r=" .. tostring(items[2] and items[2].radius))
	check(items[3].label == "Middle Craft", "item 3 should be Middle Craft, got " .. tostring(items[3] and items[3].label))
	for _, it in ipairs(items) do
		check(it.label ~= "Gummy Lorenz", "random nearby NPC must NOT appear in quest picker")
	end

	-- 3. Vertical scrolling via D-pad / arrows and analog left stick Y
	for _ = 1, 5 do M.AutopilotOnAction("map_pick_next", "press") end
	check(M.apPicker.idx == 6 and M.apPicker.scroll == 2, "scrolling down to idx 6 should slide window to scroll=2 (got idx=" .. tostring(M.apPicker.idx) .. " scroll=" .. tostring(M.apPicker.scroll) .. ")")
	E.advance(250)
	M.AutopilotOnAction("map_pick_stick_y", "press", -0.85)
	check(M.apPicker.idx == 7 and M.apPicker.scroll == 3, "stick down should advance to idx=7 scroll=3 (got idx=" .. tostring(M.apPicker.idx) .. " scroll=" .. tostring(M.apPicker.scroll) .. ")")
	E.advance(250)
	M.AutopilotOnAction("map_pick_stick_y", "press", 0.85)
	check(M.apPicker.idx == 6, "stick up should move back to idx=6 (got " .. tostring(M.apPicker.idx) .. ")")

	-- 4. B dismisses picker
	M.AutopilotOnAction("map_pick_close", "press")
	check(M.apPicker.open == false and E.hud.shown[M.apHudElem] == false, "B must dismiss picker and hide HUD")

	-- 5. Hold N opens picker even when Tier 2 M.appAlive == true; releasing N leaves it open; A starts walk
	M.appAlive = true
	M.AutopilotOnAction("map_trigger", "press")
	M.AutopilotOnAction("map_trigger", "hold")
	check(M.apPicker.open == true, "N hold must open picker even when M.appAlive == true")
	M.AutopilotOnAction("map_pick_hold_release", "release")
	check(M.apPicker.open == true, "releasing N must keep picker open")
	M.AutopilotOnAction("map_pick_next", "press")
	M.AutopilotOnAction("map_pick_go", "press")
	check(M.apPicker.open == false and M.AutopilotState().active == true, "A/Enter must close picker and start walk")
	check(M.AutopilotState().label == "Latest Hunt", "should walk to selected item (Latest Hunt), got " .. tostring(M.AutopilotState().label))
	M.appAlive = false
	M.AutopilotStop("test")
end)

case("autopilot_map_view_arm_and_launch_on_close", function(E, M, check)
	setupWorld(E, M)
	E.hud.callResults = {
		["ApseMap:GetCurrentCursorPosX"] = 140,
		["ApseMap:GetCurrentCursorPosY"] = 160,
	}

	-- Simulate real wl1 ApseMap lifecycle: cold OnShow(130725), OnUpdatingChanged true->false, dummy instance 0 teardown
	E.hud.calls = {}
	E.hud.args = {}
	M.AutopilotOnMapEvent("OnShow", {}, 130725)
	check(M.apMapUi.open == true and M.apMapUi.instanceId == 130725, "OnShow must open map and capture live instanceId")
	check(E.hud.vars[M.apHudElem].barAlpha == 0, "mapBar must start faded out (alpha=0) on OnShow")
	local sawStartFallback = false
	for i, nm in ipairs(E.hud.calls) do
		if nm == "StartBarFade" then
			local a = E.hud.args[i]
			if a and a[1] == 1350 and a[2] == 220 then sawStartFallback = true end
		end
	end
	check(sawStartFallback == true, "cold OnShow must invoke StartBarFade(1350, 220)")

	E.hud.calls = {}
	E.hud.args = {}
	M.AutopilotOnMapEvent("OnUpdatingChanged", { [0] = true }, 130725)
	M.AutopilotOnMapEvent("OnUpdatingChanged", { [0] = false }, 130725)
	check(M.apMapUi.open == true, "OnUpdatingChanged false must NOT close the Map")
	local sawStartAnchor = false
	for i, nm in ipairs(E.hud.calls) do
		if nm == "StartBarFade" then
			local a = E.hud.args[i]
			if a and a[1] == 1050 and a[2] == 220 then sawStartAnchor = true end
		end
	end
	check(sawStartAnchor == true, "cold OnUpdatingChanged(false) must invoke StartBarFade(1050, 220) to re-anchor AS2 fade")

	-- Simulate AS2 having faded barAlpha to 100; subsequent RenderHud calls must NOT overwrite barAlpha
	E.hud.vars[M.apHudElem].barAlpha = 100
	M.AutopilotOnMapEvent("OnUnload", {}, 0)
	check(M.apMapUi.open == true, "dummy instance 0 OnUnload must NOT close live Map instance 130725")

	-- Default device is keyboard E; exact unset copy is "Walk here" in native 21px white DefaultFont
	local v = E.hud.vars[M.apHudElem]
	check(E.hud.shown[M.apHudElem] == true and v.barVisible == true and v.panelVisible == false,
		"Map open must render unset hint in mapBar with panel hidden")
	check(string.find(v.barHtml or "", "Walk here", 1, true) ~= nil and string.find(v.barHtml or "", "size='20'", 1, true) ~= nil
		and string.find(v.barHtml or "", "color='#FFFFFF'", 1, true) ~= nil,
		"unset barHtml must be 20px #FFFFFF 'Walk here', got: " .. tostring(v.barHtml))
	check(v.barIconKb == true and v.barIconXbox == false and v.barIconPs == false,
		"default device icon must be keyboard E")

	-- Input device icon switching (passive tracking always returns false; must NOT overwrite AS2 barAlpha)
	check(M.AutopilotOnAction("ap_dev_xbox", "press") == false, "ap_dev_xbox must pass through")
	check(v.barIconXbox == true and v.barIconKb == false and v.barIconPs == false, "must switch icon to Xbox A")
	check(v.barAlpha == 100, "device switch RenderHud must NOT overwrite AS2 barAlpha (got " .. tostring(v.barAlpha) .. ")")
	check(M.AutopilotOnAction("ap_dev_ps", "press") == false, "ap_dev_ps must pass through")
	check(v.barIconPs == true and v.barIconKb == false and v.barIconXbox == false, "must switch icon to PS Cross")
	check(M.AutopilotOnAction("ap_dev_kb", "press") == false, "ap_dev_kb must pass through")
	check(v.barIconKb == true and v.barIconXbox == false and v.barIconPs == false, "must switch icon back to keyboard E")
	check(v.barAlpha == 100, "subsequent RenderHud must NOT overwrite AS2 barAlpha")

	-- Cursor off active map canvas (Legend/Quests panel) hides bar and passes A/E through
	M.AutopilotOnMapEvent("OnCursorOnActiveAreaChanged", { [0] = false }, 130725)
	check(E.hud.shown[M.apHudElem] ~= true and v.barVisible == false, "HUD and mapBar must hide when cursor leaves active map canvas")
	check(M.AutopilotOnAction("map_ui_walk_kb", "press") == false, "map_ui_walk_kb must pass through outside active map canvas")
	M.AutopilotOnMapEvent("OnCursorOnActiveAreaChanged", { [0] = true }, 130725)
	check(v.barVisible == true, "mapBar must reappear when cursor returns to active map canvas")

	-- Fast travel hover preserves vanilla Fast Travel (HUD hidden, A/E passes through)
	M.AutopilotOnMapEvent("OnHighlightFastTravelPoint", { [0] = "ft_1", [1] = "Kuttenberg West" }, 130725)
	M.AutopilotOnMapEvent("OnShowTooltipPos", { [0] = "Kuttenberg West", [1] = 400, [2] = 300 }, 130725)
	check(E.hud.shown[M.apHudElem] ~= true and v.barVisible == false,
		"HUD and mapBar must stay hidden on Fast Travel icon hover")
	check(M.AutopilotOnAction("map_ui_walk_kb", "press") == false, "map_ui_walk_kb must pass through on Fast Travel icon")
	M.AutopilotOnMapEvent("OnUnhighlightFastTravelPoint", {}, 130725)
	M.AutopilotOnMapEvent("OnHideTooltip", {}, 130725)

	-- Format check for raw @ui_maplegend_* localization keys
	check(M.AutopilotFormatMapLabel("@ui_maplegend_QuestGiver") == "Quest Giver",
		"expected 'Quest Giver', got " .. tostring(M.AutopilotFormatMapLabel("@ui_maplegend_QuestGiver")))
	check(M.AutopilotFormatMapLabel("@ui_maplegend_blacksmithRadovan") == "Blacksmith Radovan",
		"expected 'Blacksmith Radovan', got " .. tostring(M.AutopilotFormatMapLabel("@ui_maplegend_blacksmithRadovan")))

	-- Any-spot destination: press E on EMPTY open map terrain (hoveredText == nil) places SetCheckpoint pin
	E.hud.calls = {}
	E.hud.args = {}
	local emptyTaken = M.AutopilotOnAction("map_ui_walk_kb", "press")
	check(emptyTaken == true, "map_ui_walk_kb must consume press on any empty spot on the active map canvas")
	check(M.apMapUi.pendingTarget ~= nil and M.apMapUi.pendingTarget.pos.x == 140 and M.apMapUi.pendingTarget.pos.y == 160,
		"pendingTarget must be set at empty spot cursor coords")
	check(M.apMapUi.placedMarker == true, "placedMarker must be true after arming empty spot")
	local sawSetCp = false
	for i, nm in ipairs(E.hud.calls) do
		if nm == "SetCheckpoint" then
			local a = E.hud.args[i]
			if a and a[1] == 140 and a[2] == 160 then sawSetCp = true end
		end
	end
	check(sawSetCp == true, "must call ApseMap:SetCheckpoint(140, 160) to place a visible map marker")
	check(string.find(v.barHtml or "", "Walk here - Close map to start", 1, true) ~= nil,
		"armed barHtml must read 'Walk here - Close map to start', got: " .. tostring(v.barHtml))

	-- Pressing Xbox A again on the same spot cancels armed target, calls ResetCheckpoint, and switches icon to Xbox A
	E.hud.calls = {}
	E.hud.args = {}
	M.AutopilotOnAction("map_ui_walk_xbox", "press")
	check(M.apMapUi.pendingTarget == nil and M.apMapUi.placedMarker == false, "second press on same spot must cancel armed target & marker")
	check(v.barIconXbox == true and v.barIconKb == false, "map_ui_walk_xbox must update icon to Xbox A")
	local sawResetCp = false
	for _, nm in ipairs(E.hud.calls) do
		if nm == "ResetCheckpoint" then sawResetCp = true end
	end
	check(sawResetCp == true, "cancelling must call ApseMap:ResetCheckpoint")
	check(string.find(v.barHtml or "", "Walk here", 1, true) ~= nil and string.find(v.barHtml or "", "Close map", 1, true) == nil,
		"cancelled barHtml must return to 'Walk here', got: " .. tostring(v.barHtml))

	-- Hover a regular marker using KCD2's real 0-based event args with raw @ui_ key
	M.AutopilotOnMapEvent("OnShowTooltipPos", { [0] = "@ui_maplegend_QuestGiver", [1] = 400, [2] = 300 }, 130725)
	check(M.apMapUi.open == true, "map view must remain open on hover")
	check(E.maps[M.apMapScreenMap] == true, "moonshine_ap_map must be enabled while Map is open")

	-- LB (zoom) and N (help guide) must both pass through while Map is open
	local lbTaken = M.AutopilotOnAction("map_pad_lb", "press")
	M.AutopilotOnAction("map_pad_lb", "hold")
	check(lbTaken == false and M.apPicker.open == false, "LB must pass through on Map (zoom)")
	local nTaken = M.AutopilotOnAction("map_trigger", "press")
	check(nTaken == false, "N must pass through on Map (help guide)")

	-- Arm marker destination, close Map (returns false so KCD2 closes Map), verify auto-start after fade
	local taken = M.AutopilotOnAction("map_ui_walk_kb", "press")
	check(taken == true and M.apMapUi.pendingTarget ~= nil and M.apMapUi.pendingTarget.label == "Quest Giver",
		"arming hovered marker must format label and set pendingTarget")
	check(M.AutopilotState().active == false, "must not start walking while Map is still open")
	E.hud.calls = {}
	E.hud.args = {}
	local closeTaken = M.AutopilotOnAction("map_ui_close", "press")
	check(closeTaken == false, "map_ui_close MUST return false to pass through to apse_close")
	M.AutopilotOnMapEvent("OnHide", {}, 130725)
	local sawStopFade = false
	for _, nm in ipairs(E.hud.calls) do
		if nm == "StopBarFade" then sawStopFade = true end
	end
	check(sawStopFade == true, "closing Map (map_ui_close / OnHide) must invoke StopBarFade()")
	check(M.apMapUi.open == false, "Map must be marked closed")
	check(E.maps[M.apMapScreenMap] == false, "moonshine_ap_map must disable on close")
	check(E.hud.shown[M.apHudElem] == false and v.panelVisible == false and v.barVisible == false,
		"HUD, panel, and mapBar must hide immediately on Map close")
	check(M.AutopilotState().active == false, "should wait for Apse fade-out before walking")

	E.advance(700)
	check(M.AutopilotState().active == true and M.AutopilotState().label == "Quest Giver",
		"autopilot must auto-start after Map closes (active=" .. tostring(M.AutopilotState().active) .. " label=" .. tostring(M.AutopilotState().label) .. ")")
	M.AutopilotStop("test")
end)

case("autopilot_bridge_safe_cliff_and_fallback", function(E, M, check)
	setupWorld(E, M)
	E.labels = { interior = false }

	-- 1. Sheer raw-terrain cliff (3.5m drop, no nearby guide) -> cliff
	M.ap.guide = nil
	M.ap.lastPos = nil
	player:SetWorldPos({ x = 100, y = 100, z = 10 })
	player:SetDirectionVector({ x = 0, y = 1, z = 0 })
	E.terrainZ = function(x, y) return (y > 101) and 6.5 or 10.0 end
	local c1, r1 = M.AutopilotCliffAhead(player, player:GetWorldPos())
	check(c1 == true and r1 == "cliff", "sheer 3.5m raw-terrain cliff with no guide must stop with cliff (got " .. tostring(c1) .. "," .. tostring(r1) .. ")")

	-- 2. Elevated 3D bridge over moat/riverbed with nearby guide at bridge elevation -> safe
	M.AutopilotGo({ x = 100, y = 180, z = 35 })
	local g = System.GetEntityByName(M.AutopilotState().guideName)
	player:SetWorldPos({ x = 100, y = 100, z = 35 })
	g:SetWorldPos({ x = 100, y = 102, z = 35 })
	M.ap.lastPos = { x = 100, y = 99.5, z = 35 }
	E.terrainZ = 31.0
	local c2, r2 = M.AutopilotCliffAhead(player, player:GetWorldPos())
	check(c2 == false, "3D bridge (pp.z=35, tz=az=31, gp.z=35) must NOT trigger cliff (got " .. tostring(r2) .. ")")

	-- 2b. Elevated 3D bridge even without nearby guide -> safe
	g:SetWorldPos({ x = 100, y = 112, z = 35 })
	local c2b, r2b = M.AutopilotCliffAhead(player, player:GetWorldPos())
	check(c2b == false, "elevated bridge without nearby guide must NOT trigger cliff (got " .. tostring(r2b) .. ")")

	-- 3. Normal stairs/hill (pp.z=10, tz=10, az=8, gp.z=8.5) -> safe
	player:SetWorldPos({ x = 100, y = 100, z = 10 })
	g:SetWorldPos({ x = 100, y = 102, z = 8.5 })
	M.ap.lastPos = { x = 100, y = 99.5, z = 10 }
	E.terrainZ = function(x, y) return (y > 101) and 8.0 or 10.0 end
	local c3, r3 = M.AutopilotCliffAhead(player, player:GetWorldPos())
	check(c3 == false, "normal stairs/hill must NOT trigger cliff (got " .. tostring(r3) .. ")")

	-- 4. Nearby guide suddenly dropped >2.8m below Henry -> cliff
	g:SetWorldPos({ x = 100, y = 102, z = 6.5 })
	local c4, r4 = M.AutopilotCliffAhead(player, player:GetWorldPos())
	check(c4 == true and r4 == "cliff", "guide drop >2.8m must trigger cliff (got " .. tostring(c4) .. "," .. tostring(r4) .. ")")

	M.AutopilotStop("test")
end)

case("autopilot_auto_recovery_and_stick_cancel", function(E, M, check)
	setupWorld(E, M)
	local origStartFollow = player.actor.StartFollow

	-- 1. Anti-spin guard + unexpected IsFollowing == false triggers AutopilotRecover("follow_lost")
	local stopWhy = nil
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, { onStopped = function(r) stopWhy = r end })
	E.advance(700)
	local g1 = System.GetEntityByName(M.AutopilotState().guideName)
	check(g1 ~= nil and math.abs(g1:GetWorldPos().y - 100.0) < 0.05,
		"guide must spawn at Henry's exact position (got y=" .. tostring(g1 and g1:GetWorldPos().y) .. ")")
	check(player.actor:IsFollowing() == false and M.ap.followArmed == false,
		"anti-spin guard must NOT call StartFollow while guide is <1.2m away")
	-- Guide moves 2.0m away -> follow arms and watchdog observes followedOnce=true
	g1:SetWorldPos({ x = 100, y = 102.0, z = 10 })
	E.advance(400)
	check(M.ap.followArmed == true and M.AutopilotState().followedOnce == true,
		"watchdog must arm StartFollow once guide is >=1.2m away and observe followedOnce=true")
	player.actor.StartFollow = function() return false end
	player.followingId = nil
	E.advance(2000) -- > 1.2s followLostAt window
	check(M.AutopilotState().active == true and M.ap.recoveries >= 1 and stopWhy == nil,
		"unexpected follow drop must auto-recover (active=" .. tostring(M.AutopilotState().active)
		.. " rec=" .. tostring(M.ap.recoveries) .. " stopWhy=" .. tostring(stopWhy) .. ")")
	player.actor.StartFollow = origStartFollow

	-- 2. Left-stick cancel stops with "manual" and returns false pass-through
	local stickRet = M.AutopilotOnAction("map_cancel_stick_y", "press", 0.7)
	check(stickRet == false and stopWhy == "manual" and M.AutopilotState().active == false,
		"left-stick >0.45 must stop with manual and pass through (ret=" .. tostring(stickRet) .. " why=" .. tostring(stopWhy) .. ")")

	-- 3. Stuck >6.0s triggers recovery and exhausting maxRecoveries stops with "stuck"
	stopWhy = nil
	local failedWhy = nil
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, {
		onStopped = function(r) stopWhy = r end,
		onFailed = function(r) failedWhy = r end,
	})
	E.advance(700)
	local rec1Done = false
	for _ = 1, 14 do
		E.advance(500)
		if M.ap.recoveries >= 1 then rec1Done = true; break end
	end
	check(rec1Done == true and M.AutopilotState().active == true,
		"stuck >6.0s must trigger recovery attempt 1 (rec=" .. tostring(M.ap.recoveries) .. " active=" .. tostring(M.AutopilotState().active) .. ")")
	for _ = 1, 50 do
		E.advance(500)
		if not M.AutopilotState().active then break end
	end
	check(M.AutopilotState().active == false and failedWhy == "stuck",
		"exhausting maxRecoveries on persistent stuck must stop with stuck (active=" .. tostring(M.AutopilotState().active)
		.. " failed=" .. tostring(failedWhy) .. " stop=" .. tostring(stopWhy) .. ")")

	-- 4. Regression: hold == true (guide 5.5m away > 3.2m) MUST NOT deadlock stuck watchdog
	stopWhy = nil
	failedWhy = nil
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, {
		onStopped = function(r) stopWhy = r end,
		onFailed = function(r) failedWhy = r end,
	})
	E.advance(700)
	local holdG = System.GetEntityByName(M.AutopilotState().guideName)
	if holdG ~= nil then holdG:SetWorldPos({ x = 100, y = 105.5, z = 10 }) end
	local holdRec = false
	for _ = 1, 16 do
		E.advance(500)
		if M.ap.recoveries >= 1 then holdRec = true; break end
	end
	check(holdRec == true and M.AutopilotState().active == true,
		"hold==true (gap 5.5m) must NOT disable stuck watchdog (rec=" .. tostring(M.ap.recoveries) .. ")")
	M.AutopilotStop("test")
end)

case("autopilot_long_distance_chunking_and_antispins", function(E, M, check)
	setupWorld(E, M)
	M.apSprintHeld = false
	M.apWalkToggle = false
	local stopWhy, failedWhy = nil, nil
	M.AutopilotGo({ x = 3780, y = 100, z = 10, label = "Far Point" }, {
		onStopped = function(r) stopWhy = r end,
		onFailed = function(r) failedWhy = r end,
	})
	local g = System.GetEntityByName(M.AutopilotState().guideName)
	local data = { mn_playerTrespassBlocked = false, mn_guideTrespassBlocked = false }
	check(M.AutopilotGuideStep(g, data) == true, "initial GuideStep succeeds")
	local ep0 = data.mn_moveEpoch
	E.advance(400)
	check(M.AutopilotGuideStep(g, data) == true and data.mn_moveEpoch == ep0,
		"unchanged speed/leg must NOT bump moveEpoch or interrupt Move")

	-- Speed change bumps moveEpoch once
	M.apSprintHeld = true
	M.AutopilotGuideStep(g, data)
	check(data.mn_moveEpoch == ep0 + 1, "speed change must bump moveEpoch once (got " .. tostring(data.mn_moveEpoch) .. ")")
	M.apSprintHeld = false
	M.AutopilotGuideStep(g, data)
	local ep1 = data.mn_moveEpoch

	-- Long-distance Move failure triggers 280m rolling chunk fallback
	check(M.AutopilotGuideMoveFailed(g, data, "failed") == true, "first chunk fallback succeeds")
	check(M.ap.legMode == "chunk" and data.mn_moveEpoch == ep1 + 1,
		"expected chunk mode and incremented moveEpoch (mode=" .. tostring(M.ap.legMode) .. ")")
	check(data.mn_stopDist == 6.0 and data.mn_successDist == 12.0,
		"chunk tolerances must be 6.0/12.0")
	local dChunk = math.abs(M.ap.legPos.x - 100)
	check(dChunk >= 270 and dChunk <= 290, "first chunk should be ~280m ahead (got " .. tostring(dChunk) .. ")")

	-- Guide reaching within 70m of legPos advances to the next 280m chunk
	local epChunk1 = data.mn_moveEpoch
	g:SetWorldPos({ x = M.ap.legPos.x - 50, y = 100, z = 10 })
	player:SetWorldPos({ x = M.ap.legPos.x - 52, y = 100, z = 10 })
	M.AutopilotGuideStep(g, data)
	check(M.ap.legMode == "chunk" and data.mn_moveEpoch == epChunk1 + 1 and M.ap.legPos.x > 550,
		"approaching chunk must advance to next ~280m chunk (legX=" .. tostring(M.ap.legPos.x) .. ")")

	-- Reaching <= 280m from final target switches back to direct
	local epChunk2 = data.mn_moveEpoch
	g:SetWorldPos({ x = 3550, y = 100, z = 10 })
	player:SetWorldPos({ x = 3548, y = 100, z = 10 })
	M.ap.legPos = { x = 3570, y = 100, z = 10 }
	M.AutopilotGuideStep(g, data)
	check(M.ap.legMode == "direct" and data.mn_moveEpoch == epChunk2 + 1 and data.mn_stopDist == 0.8 and data.mn_successDist == 0.0,
		"within 280m of goal must switch back to direct (mode=" .. tostring(M.ap.legMode) .. ")")

	-- Off-NavMesh failure near target tries radial snap candidates then stops cleanly with unreachable
	local tries = 0
	local sawSnap = false
	for _ = 1, 15 do
		local keep = M.AutopilotGuideMoveFailed(g, data, "failed")
		if keep then
			tries = tries + 1
			if M.ap.legMode == "snap" then sawSnap = true end
		else
			break
		end
	end
	check(sawSnap == true and tries == 8 and failedWhy == "unreachable" and M.AutopilotState().active == false,
		"off-NavMesh must try 8 snap candidates then stop unreachable (snap=" .. tostring(sawSnap) .. " tries=" .. tostring(tries) .. " failed=" .. tostring(failedWhy) .. " stop=" .. tostring(stopWhy) .. ")")
end)

case("autopilot_map_fade_fallback_timer", function(E, M, check)
	setupWorld(E, M)
	E.hud.calls = {}
	E.hud.args = {}
	M.AutopilotOnMapEvent("OnShow", {}, 130725)
	check(E.hud.vars[M.apHudElem].barAlpha == 0, "barAlpha starts at 0")
	local countStart = function()
		local n = 0
		for _, nm in ipairs(E.hud.calls) do if nm == "StartBarFade" then n = n + 1 end end
		return n
	end
	check(countStart() == 1 and E.hud.args[1][1] == 1350 and E.hud.args[1][2] == 220,
		"cold OnShow schedules fallback StartBarFade(1350, 220)")

	M.AutopilotOnMapEvent("OnUpdatingChanged", { [0] = false }, 130725)
	check(countStart() == 2 and E.hud.args[2][1] == 1050 and E.hud.args[2][2] == 220,
		"cold first OnUpdatingChanged(false) re-anchors StartBarFade(1050, 220)")
	M.AutopilotOnMapEvent("OnUpdatingChanged", { [0] = false }, 130725)
	check(countStart() == 2, "repeated OnUpdatingChanged(false) must NOT re-anchor again")

	M.AutopilotOnMapEvent("OnHide", {}, 130725)
	check(M.apMapUi.fadeAnchored == false, "OnHide must reset fadeAnchored for next open")
	E.hud.calls = {}
	E.hud.args = {}
	M.AutopilotOnMapEvent("OnShow", {}, 130725)
	M.AutopilotOnMapEvent("OnUpdatingChanged", { [0] = false }, 130725)
	check(countStart() == 2 and E.hud.args[1][1] == 1050 and E.hud.args[2][1] == 750,
		"warm second Map open uses StartBarFade(1050, 220) fallback and (750, 220) anchor")
	M.AutopilotOnMapEvent("OnHide", {}, 130725)
end)

case("autopilot_ignores_ambient_bark_but_stops_on_modal_dialog", function(E, M, check)
	setupWorld(E, M)
	local origInDialog = M.InDialog
	local stopWhy = nil
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, { onStopped = function(r) stopWhy = r end })
	E.advance(300)
	local g = System.GetEntityByName(M.AutopilotState().guideName)
	g:SetWorldPos({ x = 100, y = 102.0, z = 10 })
	E.advance(400)
	check(M.ap.followArmed == true and player.actor:IsFollowing(g.id) == true, "follow must be armed and active")

	-- 1. Ambient passing bark: InDialog()==true while KCD2 keeps Henry following -> ignore
	M.InDialog = function() return true end
	E.advance(600)
	check(M.AutopilotState().active == true and stopWhy == nil,
		"ambient bark while IsFollowing==true must NOT stop autopilot (got " .. tostring(stopWhy) .. ")")

	-- 2. Modal dialog takes over (IsFollowing drops while InDialog()==true) -> stop dialog immediately
	player.followingId = nil
	E.advance(400)
	check(M.AutopilotState().active == false and stopWhy == "dialog",
		"modal dialog (IsFollowing==false, InDialog==true) must stop with dialog (got " .. tostring(stopWhy) .. ")")

	-- 3. Moonshine conversation (M.active==true) stops immediately even while IsFollowing==true
	stopWhy = nil
	M.InDialog = origInDialog
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, { onStopped = function(r) stopWhy = r end })
	E.advance(300)
	local g2 = System.GetEntityByName(M.AutopilotState().guideName)
	g2:SetWorldPos({ x = 100, y = 102.0, z = 10 })
	E.advance(400)
	M.active = true
	E.advance(400)
	check(M.AutopilotState().active == false and stopWhy == "dialog",
		"Moonshine M.active==true must always stop with dialog (got " .. tostring(stopWhy) .. ")")

	M.active = false
	M.InDialog = origInDialog
end)

case("autopilot_map_open_close_preserves_active_walk", function(E, M, check)
	setupWorld(E, M)
	local stopWhy = nil
	M.AutopilotGo({ x = 100, y = 180, z = 10, label = "First Goal" }, {
		onStopped = function(r) stopWhy = r end,
	})
	E.advance(300)
	local g = System.GetEntityByName(M.AutopilotState().guideName)
	g:SetWorldPos({ x = 100, y = 102.0, z = 10 })
	E.advance(400)
	check(M.ap.followArmed == true and M.AutopilotState().followedOnce == true, "initial walk armed and following")

	-- Open Map -> active cancel map must disable while walk stays active
	M.AutopilotOnMapEvent("OnShow", {}, 130725)
	check(E.maps[M.apActiveMap] == false and M.AutopilotState().active == true,
		"Map open must disable moonshine_ap_active and keep walk active")

	-- Panning/closing inputs while Map is open must NOT cancel walking
	check(M.AutopilotOnAction("map_cancel_move", "press") == false, "WASD/Esc returns false in Map")
	check(M.AutopilotOnAction("map_cancel_stick_x", "press", 0.9) == false, "stick pan returns false in Map")
	check(M.AutopilotOnAction("map_cancel_pad", "press") == false, "B returns false in Map")
	E.advance(10000) -- 10s paused in Map must NOT trigger stuck
	check(M.AutopilotState().active == true and stopWhy == nil,
		"staying in Map 10s with no new destination must NOT stop walk (why=" .. tostring(stopWhy) .. ")")

	-- Close Map via map_ui_close / OnHide without setting a new destination
	check(M.AutopilotOnAction("map_ui_close", "press") == false, "map_ui_close returns false")
	M.AutopilotOnMapEvent("OnHide", {}, 130725)
	check(M.AutopilotState().active == true and stopWhy == nil, "closing Map without new dest keeps walk active")

	-- Close grace window (<750ms): B / Esc must still not cancel walking
	E.advance(200)
	check(M.AutopilotOnAction("map_cancel_pad", "press") == false, "grace window B returns false")
	check(M.AutopilotOnAction("map_cancel_move", "press") == false, "grace window Esc returns false")
	check(M.AutopilotState().active == true and stopWhy == nil, "grace window must not cancel walk")

	-- Past grace window: active cancel map re-enables and manual key now cancels cleanly
	E.advance(800)
	check(E.maps[M.apActiveMap] == true and M.AutopilotState().active == true,
		"after grace window moonshine_ap_active must re-enable and walk stays active")
	M.AutopilotOnAction("map_cancel_move", "press")
	check(M.AutopilotState().active == false and stopWhy == "manual",
		"manual key after grace window must cancel with manual (got " .. tostring(stopWhy) .. ")")

	-- Opening Map during walk, arming a NEW destination, and closing Map switches to the new target
	M.AutopilotGo({ x = 100, y = 180, z = 10, label = "Old Goal" })
	E.hud.callResults = {
		["ApseMap:GetCurrentCursorPosX"] = 220,
		["ApseMap:GetCurrentCursorPosY"] = 260,
	}
	M.AutopilotOnMapEvent("OnShow", {}, 130725)
	M.AutopilotOnMapEvent("OnShowTooltipPos", { [0] = "New Spot", [1] = 400, [2] = 300 }, 130725)
	check(M.AutopilotOnAction("map_ui_walk_kb", "press") == true, "arming new destination in Map")
	M.AutopilotOnMapEvent("OnHide", {}, 130725)
	E.advance(700)
	check(M.AutopilotState().active == true and M.AutopilotState().label == "New Spot",
		"closing Map with new armed target must switch to New Spot (got " .. tostring(M.AutopilotState().label) .. ")")
	M.AutopilotStop("test")
end)

case("autopilot_map_disables_and_toasts_in_blocked_location", function(E, M, check)
	setupWorld(E, M)
	E.hud.callResults = {
		["ApseMap:GetCurrentCursorPosX"] = 140,
		["ApseMap:GetCurrentCursorPosY"] = 160,
	}

	-- 1. Indoors: dimmed bar (#B8B2A8, targetAlpha=40) and refusal toast on E/A press
	E.labels = { interior = true }
	E.hud.calls = {}
	E.hud.args = {}
	M.AutopilotOnMapEvent("OnShow", {}, 130725)
	M.AutopilotOnMapEvent("OnUpdatingChanged", { [0] = false }, 130725)
	check(M.apMapUi.blockReason == "indoors", "blockReason should be indoors, got " .. tostring(M.apMapUi.blockReason))
	local v = E.hud.vars[M.apHudElem]
	check(string.find(v.barHtml or "", "#B8B2A8", 1, true) ~= nil, "blocked barHtml must be dimmed #B8B2A8, got " .. tostring(v.barHtml))
	local sawDimFade = false
	for i, nm in ipairs(E.hud.calls) do
		if nm == "StartBarFade" and E.hud.args[i] and E.hud.args[i][3] == 40 then sawDimFade = true end
	end
	check(sawDimFade == true, "StartBarFade must receive targetAlpha=40 when blocked")

	E.hud.calls = {}
	E.hud.args = {}
	local taken = M.AutopilotOnAction("map_ui_walk_kb", "press")
	check(taken == true, "blocked E press on map canvas must be consumed")
	check(M.apMapUi.pendingTarget == nil, "must NOT arm pendingTarget when blocked")
	local sawSetCp, sawToast = false, false
	for _, nm in ipairs(E.hud.calls) do
		if nm == "SetCheckpoint" then sawSetCp = true end
		if nm == "ShowMapToast" then sawToast = true end
	end
	check(sawSetCp == false, "must NOT call SetCheckpoint when blocked")
	check(sawToast == true, "must call ShowMapToast when blocked")
	check(string.find(v.toastHtml or "", "You can't start walking from indoors!", 1, true) ~= nil,
		"expected indoors toast text, got " .. tostring(v.toastHtml))

	E.hud.calls = {}
	E.hud.args = {}
	M.AutopilotOnMapEvent("OnHide", {}, 130725)
	local sawHideToast = false
	for _, nm in ipairs(E.hud.calls) do
		if nm == "HideMapToast" then sawHideToast = true end
	end
	check(sawHideToast == true and M.apMapUi.blockReason == nil, "OnHide must hide toast and clear blockReason")
	E.advance(700)
	check(M.AutopilotState().active == false, "closing Map after blocked press must NOT start walking")

	-- 2. Mounted
	E.labels = { interior = false }
	E.mounted = true
	M.AutopilotOnMapEvent("OnShow", {}, 130725)
	check(M.apMapUi.blockReason == "mounted", "expected mounted blockReason")
	M.AutopilotOnAction("map_ui_walk_xbox", "press")
	check(string.find(v.toastHtml or "", "Dismount your horse", 1, true) ~= nil,
		"expected mounted toast text, got " .. tostring(v.toastHtml))
	M.AutopilotOnMapEvent("OnHide", {}, 130725)
	E.mounted = false

	-- 3. Private / prohibited area
	E.labels = { interior = false, prohibited = true }
	M.AutopilotOnMapEvent("OnShow", {}, 130725)
	check(M.apMapUi.blockReason == "private", "expected private blockReason")
	M.AutopilotOnAction("map_ui_walk_kb", "press")
	check(string.find(v.toastHtml or "", "private area", 1, true) ~= nil,
		"expected private toast text, got " .. tostring(v.toastHtml))
	M.AutopilotOnMapEvent("OnHide", {}, 130725)
	E.labels = { interior = false }
end)

return { cases = cases, order = order }
