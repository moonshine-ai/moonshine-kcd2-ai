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

	E.labels = { interior = false, private = true }
	local ok2, r2 = M.AutopilotGo({ x = 100, y = 160, z = 10 })
	check(ok2 == false and r2 == "private", "expected private refusal, got " .. tostring(r2))

	E.labels = { interior = true, private = true }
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

	-- 4. Private boundary threshold ahead
	stopWhy = nil
	E.labels = function(p, lbl) return lbl == "private" and p.y >= 101.5 end
	M.AutopilotGo({ x = 100, y = 180, z = 10 }, { onStopped = function(r) stopWhy = r end })
	E.advance(700)
	E.advance(300)
	check(stopWhy == "threshold", "must stop at private threshold: " .. tostring(stopWhy))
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

case("autopilot_shortlist_hint_and_onload_cleanup", function(E, M, check)
	setupWorld(E, M)
	local qid, q = nil, nil
	for id, rec in pairs(M.quests) do
		if rec.target ~= nil and rec.giver ~= nil then qid, q = id, rec; break end
	end
	check(qid ~= nil, "need a quest with target and giver")
	local targetEnt = E.soul(q.target, { pos = { x = 220, y = 260, z = 10 } })
	M.soulNames[q.target] = "Target Person"
	M.state.quests[qid] = { accepted = true, handed = false, done = false, flags = {} }

	M.apStageDigest = "old"
	M.AutopilotWatchQuestStage()
	E.advance(2100)
	local list = M.AutopilotShortlist(player)
	check(#list >= 1 and list[1].label == "Target Person", "shortlist #1 should be active quest target, got " .. tostring(list[1] and list[1].label))
	check(E.hud.shown[M.apHudElem] == true, "stage transition hint should show on HUD")

	-- OnLoad cleanup removes spawned guide entity
	M.AutopilotGo(targetEnt:GetName())
	local gname = M.AutopilotState().guideName
	check(gname ~= nil and System.GetEntityByName(gname) ~= nil, "guide entity exists")
	M.AutopilotCleanup()
	check(System.GetEntityByName(gname) == nil and not M.AutopilotState().active, "OnLoad cleanup removes guide")
end)

return { cases = cases, order = order }
