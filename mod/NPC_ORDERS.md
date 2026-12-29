# Direct NPC Movement & Animation Control (`Moonshine.NpcOrder`)

This document describes how `moonshine_names` commands both **runtime-spawned NPCs** (`System.SpawnEntity`) and **existing scheduled level NPCs** to walk, run, sprint, follow multi-waypoint routes, enter looping unstances (dancing, cheering, praying, kneeling, etc.), play one-shot animations, and stop cleanly — directly from Lua at runtime, without editing `scheduler.xml` or baking level files.

---

## Quick Start

```lua
-- 1. Walk an NPC (entity table or entity name string) to a world position
Moonshine.NpcWalkTo(npc, { x = 3175.5, y = 472.5, z = 38.7 })

-- 2. Run to a spot and immediately start a looping unstance on arrival
Moonshine.NpcRunTo(npc, { x = 3169.5, y = 479.5 }, {
	ground   = true,                              -- snap Z to terrain elevation
	speed    = "Run",                             -- ~2.7 m/s (default for NpcRunTo)
	stopDist = 0.6,
	unstance = "party_standing_dancing_01_male",
	hold     = 20,                                -- seconds (or omit / -1 to hold until NpcStop)
	onArrived = function(ent, rec)
		Moonshine.Log("arrived: " .. ent:GetName())
	end,
	onFailed = function(ent, reason, rec)
		Moonshine.Log("failed: " .. tostring(reason))
	end,
	onDone = function(ent, status, rec)
		Moonshine.Log("done: " .. tostring(status))
	end,
})

-- 3. Stop whatever the NPC is doing and return cleanly to standing idle
Moonshine.NpcStop(npc)

-- 4. Multi-waypoint route (supports per-waypoint speed, unstance, anim, hold)
Moonshine.NpcRoute(npc, {
	{ pos = { x = 3172, y = 476 }, speed = "Run",  ground = true },
	{ pos = { x = 3169, y = 479 }, speed = "Walk", ground = true, unstance = "cheering", hold = 5 },
	{ pos = { x = 3176, y = 471 }, speed = "Walk", ground = true },
}, {
	onWaypoint = function(ent, idx) Moonshine.Log("reached waypoint " .. idx) end,
	onDone     = function(ent, status) Moonshine.Log("route finished: " .. status) end,
})
```

From the in-game dev console (or Moonshine console bridge):

```
/order <npc_name> walk|run|sprint <x> <y> [z]
/order <npc_name> dance [unstance_name]
/order <npc_name> dancewith [1|2]
/order <npc_name> hug [short|long]
/order <npc_name> anim <fragment> [tags]
/order <npc_name> stop
```

---

## Lua API Reference

All helpers live on the `Moonshine` global table (emitted by `mod/src/emit.cpp`). Every function accepts `npc` as either an entity table or an entity name string (resolved via `System.GetEntityByName`), and returns `token, err` (where `token` is a monotonically increasing integer order ID, or `nil, errorString` on failure).

### `Moonshine.NpcOrder(npc, opts)`

Core order dispatcher. Preempts any currently running order on `npc`.

| Option | Type | Default | Description |
|---|---|---|---|
| `pos` | `{x, y, z}`, `{x, y}`, `{x, y, z}` array, or entity | `nil` | Target world position (or entity whose current `GetWorldPos()` is sampled). Omit to run an in-place unstance, animation, or stop without moving. |
| `ground` | `boolean` | `false` (`true` if `z == nil`) | When `true` or when `z` is omitted, snaps `z` via `System.GetTerrainElevation({ x, y, z })`. **Important:** off-ground `z` values cause navmesh `<Move>` to fail; set `ground = true` for outdoor points if `z` is approximate. |
| `speed` | `string` | `"Walk"` | Locomotion speed (case-insensitive; see speed table below). |
| `stopDist` | `number` | `0.8` | Arrival radius in metres (clamped to `>= 0.05`). |
| `unstance` | `string` | `nil` | Entry name from `Libs/Tables/ai/NPCStateUnstanceDatabase.xml`. Runs inside `<UnstanceElement>` so it enters, loops during `hold`, and exits cleanly when finished or preempted. |
| `anim` | `string` | `nil` | One-shot Mannequin fragment name for `<AnimationAction>` (runs inside the unstance if `unstance` is also set, or standalone otherwise). |
| `animTags` | `string` | `""` | Optional Mannequin tag string passed to `<AnimationAction>`. |
| `hold` | `number \| string \| false` | `"-1"` if `unstance` set, else `nil` | Duration to hold after moving / inside the unstance. Numbers become `"<n>s"` (real-time gameplay seconds, paused when the game pauses). `hold < 0` or `"-1"` holds indefinitely until `NpcStop` or another `NpcOrder`. `false` or `0` disables waiting. |
| `onArrived` | `function(ent, rec)` | `nil` | Called when `<Move>` succeeds. |
| `onFailed` | `function(ent, reason, rec)` | `nil` | Called if `<Move>`, `<UnstanceElement>`, or `<AnimationAction>` fails (`reason` is `"move_failed"`, `"unstance_failed"`, or `"anim_failed"`). |
| `onDone` | `function(ent, status, rec)` | `nil` | Called when the order finishes normally (`status` is `"ok"` or the failure reason). Not called if the order is preempted before reaching completion (stale tokens are ignored). |

### Convenience Wrappers

- **`Moonshine.NpcWalkTo(npc, pos, opts)`** — calls `NpcOrder` with `pos` and default `speed = "Walk"`.
- **`Moonshine.NpcRunTo(npc, pos, opts)`** — calls `NpcOrder` with `pos` and default `speed = "Run"`.
- **`Moonshine.NpcPlayUnstance(npc, unstance, opts)`** — plays an unstance in place (`pos = nil`, holds indefinitely unless `opts.hold` is given).
- **`Moonshine.NpcPlayAnim(npc, fragment, tags, opts)`** — plays a one-shot Mannequin fragment in place.
- **`Moonshine.NpcDanceWithPlayer(npc, opts)`** — launches a synchronized first-person couple dance between Henry and either a female or male NPC (~52 s). Female partners (`class = "NPC_Female"`) play `Party_DancingPlayerWithFemale_Female`; male partners (`class = "NPC"`) automatically play the vanilla `party_duo_standing_dancing_01`/`02` unstance (`Party_Duo_Standing_Dancing_In` → `_Loop` → `_Out`, no `AnimateCamera`). See [Couple Dancing with Henry](#couple-dancing-with-henry-npcdancewithplayer) below.
- **`Moonshine.NpcHugWithPlayer(npc, opts)`** — launches a synchronized hug between Henry and a female or male NPC using Warhorse's `Quest_HugShort` (4.53 s, default) or `Quest_HugLong` (6.40 s) via `<JoinedAnimationAction>` on a shared `SmartObjectHolder` lock barrier (`noAlign = true`, pre-aligned to Warhorse's exact `actor_anim_action.xml` partner offset). Female partners (`class = "NPC_Female"`) play `Quest_HugShort`/`Quest_HugLong` natively; male partners (`class = "NPC"`) automatically use the retargeted `mn_hug_{short,long}_partner_m.caf` clips bound to `Test_SynchroWalk_Fail_Capon` / `Test_SynchroWalk_V3_Fail_Capon` in `tests_male.adb` when `Data/moonshine_mouth.pak` (`scripts/build_mouthpak.py --couple-dance`) is installed (falling back to `Quest_HugShort`/`Quest_HugLong` otherwise).
- **`Moonshine.NpcStop(npc)`** — preempts any active move/unstance/hold and runs `<StanceElement stance="standing"><WaitAction /></StanceElement>` so the NPC cleanly returns to standing `MotionIdle`.
- **`Moonshine.NpcRoute(npc, waypoints, opts)`** — chains a list of positions or per-waypoint option tables (`{ pos = ..., speed = ..., unstance = ..., hold = ... }`). Stops early if any leg fails or if another order preempts the NPC. Supports `opts.speed`, `opts.stopDist`, `opts.ground`, `opts.onWaypoint(ent, idx, wp, rec)`, and `opts.onDone(ent, status, lastIdx)`.
- **`Moonshine.NpcOrderState(npc)`** — returns the latest order record (`{ token, status, doMove, pos, speed, unstance, anim, hold, failed, ... }`) for `npc`, or `nil, err`.
  - Lifecycle `status` values: `"queued"` → `"running"` → `"arrived"` → `"unstance_started"` / `"anim_done"` → `"ok"` (or `"move_failed"` / `"unstance_failed"` / `"anim_failed"` / `"send_failed"`).

### Couple Dancing with Henry (`NpcDanceWithPlayer`)

```lua
-- Dance with an existing female NPC (auto-walks up if > 1.7m away, faces Henry, then dances ~52s)
Moonshine.NpcDanceWithPlayer("kkut_woman_229", {
    variant = 1,          -- 1 = "variant_01" (default), 2 = "variant_02"
    dismount = true,      -- automatically dismount Pebbles first if mounted
    onDone = function(npc, status) Moonshine.Log("partner finished: " .. status) end,
    onPlayerDone = function(me, status) Moonshine.Log("Henry finished: " .. status) end,
})
```

| Option | Type | Default | Description |
|---|---|---|---|
| `variant` | `1 \| 2 \| "variant_01" \| "variant_02"` | `1` | Selects between KCD2's two wedding couple-dance choreographies (`couple_a` vs `couple_b`, each ~52 s with `in` → couple dance → `out`). |
| `dismount` | `boolean` | `false` | If Henry is mounted and `dismount = true`, dismounts him and retries after `dismountWait` seconds (default `4`). If `false` while mounted, returns `nil, "player is mounted"`. |
| `approach` | `boolean` | `true` | If `movePos` is omitted and the NPC starts farther than `approachThreshold` (default `1.7` m), walks the NPC up to `distance` (default `0.95` m, landing ~`1.25` m away after capsule stop radius) in front of Henry before starting the dance. |
| `face` | `boolean` | `true` | Turns Henry and the partner to face each other right before starting the synchronized dance (`OrderFacePlayer`). |
| `align` | `boolean` | `true` | Snaps the partner to Warhorse's exact `smartobjecthelpersetanimations.xml` start transform relative to Henry (`+1.191359 m` forward, `+0.056888 m` right, matched `Z` on slopes `<= 0.35 m`) right before `<JoinedAnimationAction>` so their hands meet accurately. |
| `speed` | `string` | `"Walk"` | Speed used for the optional approach walk. |
| `playerFragment` / `npcFragment` | `string` | `"Party_DancingPlayerWithFemale_Player"` / `"Party_DancingPlayerWithFemale_Female"` | Override Mannequin fragments for custom synchronized 2-actor animations. |
| `onDone` / `onFailed` | `function` | `nil` | Partner-side completion / failure callbacks. |
| `onPlayerDone` / `onPlayerFailed` | `function` | `nil` | Henry-side completion / failure callbacks. |

#### How couple-dance synchronization works

1. **Female vs. male partner routing**:
   - **Female (`class = "NPC_Female"`)**: Plays `Party_DancingPlayerWithFemale_Female` (`variant_01` / `variant_02`) from `female_party.adb` synchronized via `<JoinedAnimationAction>` on a shared `SmartObjectHolder` (`so_party`) lock barrier with Henry's `Party_DancingPlayerWithFemale_Player`. When spawning a female NPC at runtime, pass `class = "NPC_Female"` so the female ADB loads.
   - **Male (`class = "NPC"`)**: When `Data/moonshine_mouth.pak` (`scripts/build_mouthpak.py --couple-dance`) is installed, male partners automatically play `mn_couple_{in,a,b,out}_partner_m.caf` (retargeted from Warhorse's wedding partner clips onto `male.chr` and bound to the two unused precompiled `tests_male.adb` fragments `Test_Party_Standing_Dancing_In` and `Test_HalberdierGuard_Transition` so binary `.tbl` tables are never touched) via `<JoinedAnimationAction>` on the same shared `SmartObjectHolder` lock barrier as female partners. If `moonshine_mouth.pak` is absent (`GetAnimationLength(0, "mn_couple_in_partner_m") == 0`), `NpcDanceWithPlayer` gracefully falls back to the vanilla `party_duo_standing_dancing_01` (or `_02` for `variant = 2`) unstance (`Moonshine.playerOrder.solo = true`).
2. **Shared SmartObject lock barrier (female partners)**: `Moonshine.NpcSpawnDanceAnchor` spawns a temporary `SmartObjectHolder` (`guidSmartObjectType = "857fb1ca-8210-4895-bae7-c7c2a51f63d2"`, `so_party`) at the midpoint to obtain a real `WUID:(SmartObject)...` lock context.
3. **Dual BehaviorTree execution**:
   - The partner enters `interrupt_teleport.xml` (on `mrkev`), optionally walks up, runs `Moonshine.OrderFacePlayer`, fires `<AddInterrupt Target="$__player" Host="$__land" Behavior="'interrupt_player_waitAction'" Priority="255" ... />`, and enters either `<JoinedAnimationAction>` (female) or `<UnstanceElement>` + `<Wait>` + `<StanceElement stance="standing">` (male).
   - Henry enters the patched `interrupt_player_waitAction` in `mod/assets/pak/AI/world/sa_land.xml`. `Moonshine.PlayerOrderPull` checks `Moonshine.playerOrder`; when absent or already consumed, vanilla `interrupt_player_waitAction` runs unchanged. When active, Henry enters either `<JoinedAnimationAction>` (female partner) or immediate `<AnimationAction>` (`$mn_solo = true`, male partner).
   - Once both Henry and the partner finish (returning cleanly to `MotionIdle` with full player camera/control restored), the temporary `SmartObjectHolder` anchor is automatically removed.

### Supported Speed Names

Mapped case-insensitively to KCD2's `<MoveParamsDecorator>` / `<Move>` speed enum:

| Lua `speed` | KCD2 BT speed | Notes |
|---|---|---|
| `"relaxed"`, `"RelaxedWalk"` | `RelaxedWalk` | Stroll |
| `"walk"`, `"Walk"` | `Walk` | Standard walk (~1.45 m/s measured) |
| `"alerted"`, `"AlertedWalk"` | `AlertedWalk` | Cautious walk |
| `"jog"`, `"run"`, `"Run"` | `Run` | Jog / run (~2.7 m/s measured) |
| `"fastrun"`, `"FastRun"` | `FastRun` | Fast run |
| `"slowsprint"`, `"SlowSprint"` | `SlowSprint` | Slow sprint |
| `"moderatesprint"`, `"ModerateSprint"` | `ModerateSprint` | Medium sprint |
| `"sprint"`, `"Sprint"` | `Sprint` | Full sprint |
| `"slowestdash"`, `"SlowestDash"` | `SlowestDash` | Dash tier 1 |
| `"slowdash"`, `"SlowDash"` | `SlowDash` | Dash tier 2 |
| `"dash"`, `"Dash"` | `Dash` | Maximum dash |

Unknown speed names log a warning and fall back to `"Walk"`.

---

## Architecture: Why This Works (and Why Pure Lua APIs Don't)

### Why pure Lua movement fails in retail KCD2

Every pure-Lua movement API tested in retail KCD2 (1.5.6) is either absent, stubbed out, or non-functional for driving unscheduled NPCs:

| Tested API | Result in retail KCD2 |
|---|---|
| `npc.actor:SetMovementTarget` | `nil` (not exposed) |
| `AI.GoTo` / `AI.SetForcedNavigation` | No-op (NPC stays in `MotionIdle`) |
| `AI.CreateGoalPipe` / `AI.SelectPipe` | Crashes the engine |
| `npc.actor:StartFollow` | Returns `false` |
| `XGenAIModule.AddLink` | Persists in `FindLinks`, but does not move unscheduled NPCs |
| Custom `subbrain_type="1"` BT + `<Move>` | Hangs indefinitely (no body ownership; `<Move>` requires a body-owning behavior hosted on a SmartObject) |

### How `Moonshine.NpcOrder` drives the XGenAI body layer

1. **Universal entry point (`npc_basic_switch`)**: Every `npc_basic` NPC — including NPCs freshly spawned with `System.SpawnEntity({ class = "NPC", ... })` as well as existing scheduled level NPCs — automatically runs `npc_basic_switch`, which listens for the `switch:teleportRequest` XGenAI message and invokes `callInterrupt_teleport` to attach `interrupt_teleport` onto the global `mrkev` (`so_interrupt`) SmartObject host at **Priority 255**. Because `mrkev` owns the NPC's body subbrain, `<Move>`, `<UnstanceElement>`, `<StanceElement>`, and `<AnimationAction>` all execute natively with full navmesh pathfinding, obstacle avoidance, and Mannequin animation transitions.
2. **Non-invasive sentinel routing**: Vanilla callers of `switch:teleportRequest` either set `shouldUseWuidPosition = true` (teleport to an entity WUID) or set `shouldUseWuidPosition = false` with an empty `positionWuid` (teleport to `positionVec3`). `Moonshine.NpcOrder` sets:
   - `shouldUseWuidPosition = false`
   - `positionWuid = wuid` (the NPC's own WUID — never used by vanilla)
   - `positionVec3 = dest`
   
   Both `mod/assets/pak/AI/npc/basic/switch/callInterrupt_teleport.xml` and `mod/assets/pak/AI/npc/basic/switch/interrupt_teleport.xml` check `~$useWuidPosition & $positionWuid == $this.id`, leaving 100% of vanilla alive and dead WUID/Vec3 teleports untouched.
3. **Instant preemption**: In vanilla `callInterrupt_teleport.xml`, `AddInterrupt_interrupt_teleport` has `IgnorePriorityOnPreviousInterrupt="false"`, which prevents a second Priority 255 order from interrupting an active `<Move>` or `<Wait>`. On the Moonshine sentinel branch, `callInterrupt_teleport.xml` sets `IgnorePriorityOnPreviousInterrupt="true"`, so sending a new `NpcOrder` or `NpcStop` immediately aborts the running interrupt and unwinds any active `<UnstanceElement>`.
4. **Lua ↔ BehaviorTree data bridge**: Inside `interrupt_teleport.xml`, `<ExecuteLua>` has access to both `entity` and `data` (the BehaviorTree's `<Variables>` table). On entry, `Moonshine.OrderPull(entity, data)` populates `$mn_doMove`, `$mn_speed`, `$mn_stopDist`, `$mn_doUnstance`, `$mn_unstance`, `$mn_doAnim`, `$mn_animFrag`, `$mn_animTags`, `$mn_doHold`, `$mn_hold`, and `$mn_token` from `Moonshine.npcOrders[wuidKey]`. As each phase completes or fails, `Moonshine.OrderEvent(entity, data, ev)` updates `rec.status` and fires Lua callbacks, ignoring any stale token left over from a preempted order.
5. **Clean state reset**: `Moonshine.npcOrders` and `Moonshine.npcOrderSeq` are cleared automatically on level load (`state_lua` reset).

---

## Files

- **`mod/src/emit.cpp`** — Lua API (`NpcOrder`, `NpcWalkTo`, `NpcRunTo`, `NpcPlayUnstance`, `NpcPlayAnim`, `NpcDanceWithPlayer`, `NpcRoute`, `NpcStop`, `NpcOrderState`, `NpcOrderConsole`, `OrderPull`, `OrderFacePlayer`, `OrderEvent`, `PlayerOrderPull`, `PlayerOrderEvent`) and `/order` console command registration.
- **`mod/assets/pak/AI/npc/basic/switch/callInterrupt_teleport.xml`** — enables `IgnorePriorityOnPreviousInterrupt="true"` for the Moonshine sentinel branch so orders preempt cleanly.
- **`mod/assets/pak/AI/npc/basic/switch/interrupt_teleport.xml`** — executes the optional Move → JoinPlayer (`AddInterrupt` + synchronized `<JoinedAnimationAction>`) / UnstanceElement / AnimationAction / Wait → Standing reset sequence.
- **`mod/assets/pak/AI/world/sa_land.xml`** — extends `interrupt_player_waitAction` so `Moonshine.playerOrder` runs synchronized `<JoinedAnimationAction>` on Henry without affecting vanilla `interrupt_player_waitAction` callers.
- **`mod/harness/engine.lua` & `mod/harness/cases.lua`** — LuaJIT test doubles for `XGenAIModule` messaging and `System.GetTerrainElevation`, plus unit tests covering movement, speed aliases, unstances, callbacks, preemption, multi-waypoint routes, and `/order`.

Both XML files are automatically packed into `Data/moonshine_names.pak` by `scripts/build_mod.sh`.

---

## Practical Notes & Pitfalls

1. **`UseLocationObject` on unstances**: In `Libs/Tables/ai/NPCStateUnstanceDatabase.xml`, `UseLocationObject` defaults to `true`. Passing an empty `locationObject=""` causes C++ to reject most unstances on frame 0. `interrupt_teleport.xml` passes `locationObject="$this.id"` inside `<UnstanceElement>`, which anchors the unstance to the NPC's own world position and orientation.
2. **Gender / role matching on unstances**: Some unstances in `NPCStateUnstanceDatabase.xml` only have Mannequin clips for specific genders or roles. Choosing a mismatched clip causes the NPC to fall back to an A-pose while the unstance is active (though `Moonshine.NpcStop(npc)` cleanly recovers them to `MotionIdle`).
   - Verified on male NPCs: `party_standing_dancing_01_male` (spectator dance: arms folded, swaying/nodding to music), `party_standing_talking_01_male`, `cheering` (`TournamentCheersHappy`), `mildCheering` (`Soldier_Cheers`), `PrayStanding`, `Kneel`, `Cower`.
   - Known gender/role-specific pitfalls on a generic male NPC: `party_standing_dancing_02` and the loop phase of `party_duo_standing_dancing_01` (its `Party_Duo_Standing_Dancing_In` intro plays normally with partner-invite steps and turn, then the loop A-poses without a female/duo tag).
3. **`<Wait>` `timeType`**: Only `"GameTime"` (real-time gameplay seconds that pause when the game pauses) and `"WorldTime"` (in-game clock time) are valid in KCD2 BehaviorTrees; `"RealTime"` is invalid. `interrupt_teleport.xml` uses `timeType="GameTime"`.
4. **Target `z` coordinate**: Always pass an accurate ground `z` or set `ground = true` (or omit `z` completely) so `NpcOrderPos` resolves terrain elevation via `System.GetTerrainElevation(x, y)`. A point floating above or buried below the navmesh causes `<Move>` to fail immediately with `move_failed`.
5. **Existing scheduled NPCs**: Ordering a scheduled level NPC immediately overrides their current routine (Priority 255 on `mrkev`). Once the order finishes (or `NpcStop` is called) and `hold` expires, the NPC returns to their normal scheduler behavior.
