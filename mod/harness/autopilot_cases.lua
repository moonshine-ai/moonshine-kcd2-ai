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

	-- 3. Cliff ahead
	stopWhy = nil
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, { onStopped = function(r) stopWhy = r end })
	E.advance(700)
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

	-- Large gap pauses guide so player catches up
	local _, h4 = M.AutopilotDesiredPace(player, 5.2)
	check(h4 == true, "gap > 4.5m -> hold")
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

	-- Simulate real wl1 ApseMap lifecycle: OnShow(130725), OnUpdatingChanged true->false, dummy instance 0 teardown
	M.AutopilotOnMapEvent("OnShow", {}, 130725)
	check(M.apMapUi.open == true and M.apMapUi.instanceId == 130725, "OnShow must open map and capture live instanceId")
	M.AutopilotOnMapEvent("OnUpdatingChanged", { [0] = true }, 130725)
	M.AutopilotOnMapEvent("OnUpdatingChanged", { [0] = false }, 130725)
	check(M.apMapUi.open == true, "OnUpdatingChanged false must NOT close the Map")
	M.AutopilotOnMapEvent("OnUnload", {}, 0)
	check(M.apMapUi.open == true, "dummy instance 0 OnUnload must NOT close live Map instance 130725")

	-- With no hovered marker, bottom bar shows subtle idle hint (panel stays hidden) and A/E passes through
	local idleBar = E.hud.vars[M.apHudElem] and E.hud.vars[M.apHudElem].barHtml or ""
	check(E.hud.shown[M.apHudElem] == true and E.hud.vars[M.apHudElem].barVisible == true
		and E.hud.vars[M.apHudElem].panelVisible == false,
		"Map open must render idle hint in mapBar with panel hidden")
	check(string.find(idleBar, "Hover marker", 1, true) ~= nil, "idle bar hint missing, got: " .. tostring(idleBar))
	check(M.AutopilotOnAction("map_ui_walk", "press") == false, "map_ui_walk must return false when not hovering a marker")

	-- Fast travel hover preserves vanilla Fast Travel (HUD hidden, A/E passes through)
	M.AutopilotOnMapEvent("OnHighlightFastTravelPoint", { [0] = "ft_1", [1] = "Kuttenberg West" }, 130725)
	M.AutopilotOnMapEvent("OnShowTooltipPos", { [0] = "Kuttenberg West", [1] = 400, [2] = 300 }, 130725)
	check(E.hud.shown[M.apHudElem] ~= true and E.hud.vars[M.apHudElem].barVisible == false,
		"HUD and mapBar must stay hidden on Fast Travel icon hover")
	check(M.AutopilotOnAction("map_ui_walk", "press") == false, "map_ui_walk must pass through on Fast Travel icon")
	M.AutopilotOnMapEvent("OnUnhighlightFastTravelPoint", {}, 130725)
	M.AutopilotOnMapEvent("OnHideTooltip", {}, 130725)

	-- Format check for raw @ui_maplegend_* localization keys
	check(M.AutopilotFormatMapLabel("@ui_maplegend_QuestGiver") == "Quest Giver",
		"expected 'Quest Giver', got " .. tostring(M.AutopilotFormatMapLabel("@ui_maplegend_QuestGiver")))
	check(M.AutopilotFormatMapLabel("@ui_maplegend_blacksmithRadovan") == "Blacksmith Radovan",
		"expected 'Blacksmith Radovan', got " .. tostring(M.AutopilotFormatMapLabel("@ui_maplegend_blacksmithRadovan")))

	-- Hover a regular marker using KCD2's real 0-based event args with raw @ui_ key
	M.AutopilotOnMapEvent("OnShowTooltipPos", { [0] = "@ui_maplegend_QuestGiver", [1] = 400, [2] = 300 }, 130725)
	check(M.apMapUi.open == true, "map view must remain open on hover")
	check(E.maps[M.apMapScreenMap] == true, "moonshine_ap_map must be enabled while Map is open")
	check(E.hud.vars[M.apHudElem].barVisible == true and E.hud.vars[M.apHudElem].panelVisible == false,
		"hover prompt must use mapBar, not floating panel")
	local h1 = E.hud.vars[M.apHudElem] and E.hud.vars[M.apHudElem].barHtml or ""
	check(string.find(h1, "[A / E]", 1, true) ~= nil and string.find(h1, "Walk to Quest Giver", 1, true) ~= nil
		and string.find(h1, "@ui_", 1, true) == nil,
		"hover barHtml prompt missing or raw key leaked, got: " .. tostring(h1))

	-- LB (zoom) and N (help guide) must both pass through while Map is open
	local lbTaken = M.AutopilotOnAction("map_pad_lb", "press")
	M.AutopilotOnAction("map_pad_lb", "hold")
	check(lbTaken == false and M.apPicker.open == false, "LB must pass through on Map (zoom)")
	local nTaken = M.AutopilotOnAction("map_trigger", "press")
	check(nTaken == false, "N must pass through on Map (help guide)")

	-- Press A/E/Enter to arm destination (does NOT start walking until Map closes)
	local taken = M.AutopilotOnAction("map_ui_walk", "press")
	check(taken == true, "map_ui_walk must consume press")
	check(M.apMapUi.pendingTarget ~= nil, "pendingTarget must be set")
	check(M.apMapUi.pendingTarget.label == "Quest Giver", "label must be formatted, got " .. tostring(M.apMapUi.pendingTarget.label))
	check(M.apMapUi.pendingTarget.pos.x == 140 and M.apMapUi.pendingTarget.pos.y == 160, "coords must match cursor")
	check(M.AutopilotState().active == false, "must not start walking while Map is still open")
	check(E.hud.vars[M.apHudElem].barVisible == true and E.hud.vars[M.apHudElem].panelVisible == false,
		"armed prompt must use mapBar, not floating panel")
	local h2 = E.hud.vars[M.apHudElem] and E.hud.vars[M.apHudElem].barHtml or ""
	check(string.find(h2, "Walk armed: Quest Giver", 1, true) ~= nil, "armed barHtml prompt missing, got: " .. tostring(h2))

	-- Pressing A/E again on the same marker cancels the armed walk
	M.AutopilotOnAction("map_ui_walk", "press")
	check(M.apMapUi.pendingTarget == nil, "second press on same spot must cancel armed target")

	-- Arm again, then close the Map (must return false so KCD2 closes the Map)
	M.AutopilotOnAction("map_ui_walk", "press")
	check(M.apMapUi.pendingTarget ~= nil, "re-armed target")
	local closeTaken = M.AutopilotOnAction("map_ui_close", "press")
	check(closeTaken == false, "map_ui_close MUST return false to pass through to apse_close")
	M.AutopilotOnMapEvent("OnHide", {}, 130725)
	check(M.apMapUi.open == false, "Map must be marked closed")
	check(E.maps[M.apMapScreenMap] == false, "moonshine_ap_map must disable on close")
	check(E.hud.shown[M.apHudElem] == false and E.hud.vars[M.apHudElem].panelVisible == false
		and E.hud.vars[M.apHudElem].barVisible == false, "HUD, panel, and mapBar must hide immediately on Map close")
	check(M.AutopilotState().active == false, "should wait for Apse fade-out before walking")

	E.advance(700)
	check(M.AutopilotState().active == true and M.AutopilotState().label == "Quest Giver",
		"autopilot must auto-start after Map closes (active=" .. tostring(M.AutopilotState().active) .. " label=" .. tostring(M.AutopilotState().label) .. ")")
	M.AutopilotStop("test")
end)

return { cases = cases, order = order }
