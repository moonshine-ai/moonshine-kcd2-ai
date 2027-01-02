---
name: kcd2-quest-mechanics
description: >-
  Authoritative cookbook and standards for implementing common KCD2 quest mechanics in
  moonshine-kcd2-ai: clues (Look at / Examine / decals), Henry self-talk, point quest markers,
  "Press A to X" object/furniture overrides, waiting & time-skip cuts, placing/summoning/moving
  NPCs, clothing & prop attachments, world audio, branching holder dialogues, historical/epistemic
  dialogue review, and pre-deploy QA (including mandatory two-position human-in-the-loop screenshot
  verification for visual changes). Load before authoring, refactoring, or debugging any KCD2 quest
  feature, and update it whenever a new engine quirk or reusable primitive is proven.
---

# KCD2 Quest Mechanics — Standardized Primitives & Cookbook

This skill is the living reference for reusable KCD2 quest mechanics in `moonshine-kcd2-ai` (`mod/src/emit.cpp`, `mod/src/npcdb.hpp`, `mod/src/npcdb.cpp`, `mod/assets/pak/`) and `../moonshine-voice-characters` (`npcs.sqlite`).

**Living-document rule:** Whenever you prove a new KCD2 engine behavior, discover a pitfall, or add/upgrade a reusable primitive in `mod/src/emit.cpp`, **update this `SKILL.md`** in the same session so future runs never repeat solved bugs.

---

## Quick Anti-Pattern Reference (Never Do → Always Do)

| Trap (Proven Broken) | Standard Solution |
|---|---|
| Passing raw English text to `Game.SendInfoText` / `Moonshine.Hud` or `Action():hint(...)` (splits words into `@Wait @for ...`) | Add a key to `text__moonshine_names.xml` (`emit_localization`) and pass `"@ui_mn_<key>"`, or use `SayAside` for spoken lines. **Never pass raw English strings to `Game.SendInfoText`.** |
| Using `UIAction.SetActionHints` (`LookHint`) in free roam | C++ `C_UIActionHintManager` wipes it on the next frame and does not resolve `@` keys. Always use quest-graph `<InfiniteHoldInteractionTrigger>` + `<ActionPromptElement>`. |
| Overriding `GetActions` on a newly spawned `InteractionTrigger` or omitting `:enabled(true)` on a patched `ActionTrigger` | For new triggers, use `Moonshine.SpawnClueTrigger` (default scale, ground/knee height, override **`ReportUse`** only). When patching an existing `ActionTrigger`'s `GetActions`, **always** chain `:enabled(true)`. |
| Spawning `.cgf` meshes as `BasicEntity` for wall/floor marks | Floats, Z-fights, backface-culls, and produces degenerate triangles on non-axis-aligned walls. Always use `Particle.CreateMatDecal` with raycasted position & normal. |
| Calling `SetWorldPos` + `NpcWalkTo` on a distant/hidden `*_additive_*` soul at night | Additive/hibernated souls have `IsHidden() == true`, ignore `mrkev` orders (`status=queued`), and snap back to their routine origin every tick. Spawn a runtime `NPC`/`NPC_Female` double with `guidSharedSoulId` (hiding the real soul), or use a `scheduler_override.pak` routine. |
| Calling `ExecuteAudioTrigger` on a `BasicEntity`, reusing a dead `AudioTriggerSpot`, or playing actor-RTPC `fs_*` footsteps on an empty spot | `BasicEntity` & reused spots are silent, and `fs_*` events require FMOD actor velocity/surface RTPCs (0 dB on empty spots). Always spawn a **fresh uniquely-named** `AudioTriggerSpot` (`obstruction = 0`, ≤ 3.0 m) with a verified **non-RTPC** trigger (`f_ge_*`, `q_*`), or let a walking NPC double emit native footsteps. |
| Calling `System.GetEntityByName("door_village_left5")` on a prefab door | Returns `nil` because level doors carry prefab prefixes (`AnimDoor[structures/...:Door/door_village_left5[...]`). Always use `Moonshine.UnlockAndOpenDoor(pos, radius)` (`System.GetEntitiesInSphere` matching `"door"` & `e.Open ~= nil`). |
| Wiring quest completion (`plain_completes` / `complete_<how>`) to `SetCanceled` on a `ProgressFailable` sub-objective | Overwrites a completed green checkmark (`Done`) with a failed red `X` (`Canceled`). Only wire `questState.OnFailed` to `SetCanceled`. |
| Arming `<ItemDescriptorTrigger>` with `questState.Started` | `quest_lint` flags it (`never true`). Always arm with a `<State TypeT="bool">` driven by `on_active`/`on_done`, or `selfAlways.bool`. |
| Calling `FaceFrom` for elevated or ground clues | `FaceFrom` sets `x = 0` (head height only). Always use `Moonshine.LookAtPoint(me, p)` for horizontal yaw **and** vertical pitch. |
| Using `AttachChild` + `SetPos` (sets world coords, teleporting prop to `(0,0,0)`) or >2 `CreateBoneAttachment`s | Crashes (>2–6 bones) or misplaces props in world space. Use `clothing_preset` or `Moonshine.AttachPropToBone` (`npc:AttachChild(prop.id, 1)` with `ENTITY_ATTACH_KEEP_TRANSFORM`). |
| Verifying a visual prop/decal from a single screenshot or ungrounded mid-air `SetWorldPos` | Single angles hide depth/lateral offsets and mid-air teleports hide Z-floating. Always ground Henry (`Moonshine.Ground`) and supply **two distinct grounded camera angles (~60°–90° apart)** to the user for human-in-the-loop review (§3.C). |
| Trusting `ExecuteAudioTrigger -> true`, `ev=arrived`, or `Global_User_Brightness = 0` logs as proof the player heard/saw it | FMOD wall/door occlusion and missing RTPCs mute `true` triggers to 0 dB (`BRIDGE sfx` solves behind-wall audio); `Night Crawler` perk, `ColorK`, or open Stash UIs defeat/mask post-process fades (`MoonshineFade.gfx` solves black cuts). |
| Touching NPC features without checking runtime `SpawnNpcDouble` entities (`mn_double_<id>`) | Always audit all double touchpoints: `SoulName`, `LipEntity` (`DialogTwin_mn_double_<id>`), `NpcOrderCancel` + 450 ms settle before `RequestDialog`, flee talk-suppression (`GetActions = {}` while alive, lootable when dead), and `OnLoad` cleanup (§7). |
| Writing modern idioms (`standing discount`, `8 PM`, `conspiracy`), wrong civic terms (`watch`), or unearned Henry knowledge (`Bauernzahlen`, unread cipher sums, unknown NPC names) | Run the 1403 Bohemia, Henry-voice & epistemic knowledge-gating audit (§10.B) on every hand-written or mended line before playtesting. |
| Calling `tonumber(Moonshine.PlayerStat(...))` or `tonumber(Moonshine.SpeechStat(...))` without extra parentheses, or passing `player.soul:GetId()` to `npc.soul:GetRelationship(...)` | `PlayerStat` returns `(val, source)` so bare `tonumber(f())` passes `source` as the numeric `base` and raises in Lua! Always wrap in extra parens `tonumber((Moonshine.PlayerStat(me, "rch")))`. `npc.soul:GetRelationship(player.this.id)` takes **`player.this.id` (WUID)** and returns `0..1` (`0.5` neutral). |
| Using `NpcOrder` (`mrkev`) or `SetAngles` to turn an NPC's head toward Henry on a free-roam hail | Interrupts SmartObjects/seated poses or twists necks 180° backwards. Use `Moonshine.HailLookStart(e, pp, dur)` (`XGenAIModule.AddLink(e.this.id, me.this.id, "switch_forceLook")`, `persistent="0"`, `handleforcelook.xml`) gated to natural FOV (`dot >= -0.25` start, `dot >= -0.42` keep). |
| Dropping out of Skald `<FaderDialog>` (`EndDialogue` + Tier-2 `QuestLead`) between linked scenes, or baking Henry (`tmck_`) lines with Gemini TTS | Chain same-giver (`find_same_giver_next`) and holder-becomes-giver (`find_holder_lead_next`) follow-ups directly inside Skald via `GoToDecision="next_offer_dec"` (`QuestDelivered(id, how, true)`), and bake **all** Henry (`tmck_`) Skald lines exclusively with Phonon `spencer` (`scripts/bake_henry_phonon.py`). **Never** emit `GoToDecision` before an early `return` omits the target `<Decision>` — dangling `GoToDecision` crashes `WHGame.dll` (`C_ModuleBase::ActivateNode` null deref) on save load (`build_mod.sh` now gates all `Quests/*.xml`). |
| Enabling an always-on `<actionmap priority="cheats">` on free-roam gameplay keys (e.g. `G`, `LB`, `N`) | Swallows vanilla KCD2 actions (such as `G` for Mutt's radial command menu / surrender). Gate mode-specific actionmaps (e.g. `stickAimMap`, `danceMap`) so they are **only** enabled after the player explicitly enters that mode via an entity/UI interaction (such as Mutt's `@ui_mn_play_fetch` prompt), and immediately disable them on exit. |
| Treating CryEngine C++ bool getters (`IsOnLadder()`, etc.) as Lua booleans, keying entities by `tostring(e.id)`, or calling `Physicalize(0, PE_STATIC)` on dropped `PickableItem` food | `IsOnLadder()` returns numeric `0` (truthy in Lua!) — always check `v == true or v == 1`. `e.id` is a userdata whose `tostring()` address changes across `GetEntitiesInSphere` scans — key by `e:GetName()` first. `PE_STATIC` on dropped `PickableItem` breaks Mutt's `FoodDropped`/`Eat` AI — keep native physics with zeroed velocity + `AwakePhysics(0)` + drift-snap (`moonshine_mutt_care.lua`). |
| Relying on `Script.SetTimer` armed in `OnLoad` (or `OnInit`-only `entity:SetTimer`) to wake background watchers in empty rooms, or calling `Moonshine.Ground` to probe sub-surface cellars | `OnLoad` wipes `Script.SetTimer` when streaming finishes, and empty cellars with no NPCs in view never fire `NPC.GetActions` — always arm a dedicated player entity timer (`entity:SetTimer(31338, 2500)` in `OnLoad`/`OnReset` calling `WatchArm` & `Console`, separate from autopilot's `31337`). For sub-surface cellar floors, cast direct downward `Physics.RayWorldIntersection` steps past ground floorboards and stone vault-arch exteriors instead of `Moonshine.Ground` (which starts at `z + 2.5 m` and falls back to `GetTerrainElevation`). |
| Accessing C++ entity ScriptTable fields (`e.Properties`, `e.bIsBurning`, `e.bLit`) across raw `System.GetEntitiesInSphere` results or inside 50 Hz ticks | CryEngine's C++ `__index` metatable marshals the entire entity property table on every access (~`8–19 ms` across 500–800 Kuttenberg entities!). Always filter `e.class` and `e:GetName()` first (using `rawget` for plain-table harness mocks), cache static anchor raycasts (`BflyCachedStaticLightAnchor`, `wlifeHabGrid`, `wlifeWebParsed`), and monitor Lua frame budgets with `Moonshine.CpuClockMs()` (`System.GetCurrAsyncTime()`) + `Moonshine.RecordCpuMs` (`> 30 ms` `WARN Lua CPU budget exceeded`). |
| Launching a quest Farkle game via vanilla open-world dice dialog or assuming seated dicers expose `Talk` | Vanilla open-world dice deducts hardcoded tier bets (`ScriptParams.xml`) and `DiceInteractor` on the table intercepts focus with only `"Play dice"`. For custom-stakes quest Farkle with temporary golden badge loans: send Skald `<InstantSendMessage MessageType="dice:initDialogResult">` with `Content_type="startMinigame"`, `Content_isQuest="true"` (which skips all vanilla money/badge transfers in `AI/world/so_diceTable_new.xml`!), `Content_gameLevel="cardinal"` (gold badge tier), `Content_forceBadgeSubtype` (`0..10`), and `Receiver`/`Content_opponent` = the dicer's `SoulAsset` (the dicer's `use_challenger`/`use_opponent` BT forwards it straight to `$table`). Catch outcomes with `<AIConceptSignalTrigger NotificationName="dice_minigameResult">` -> `<EventMemberFunction MethodName="CreateItems" DeclaringType="wh::entitymodule::Inventory">` result tokens, and hook `DiceInteractor.GetActions` to add a secondary `Talk` prompt (`@ui_mn_talk_yara`) while the quest stage is active. |

---

## 1. Clues: "Look at" (`LB` / `LAlt`) + "Examine" (`A` / `E`)

**Core UX rule:** `"Look at <clue>"` (`LB`/`LAlt`) and `"Examine <clue>"` (`A`/`E`) are **two distinct phases**:
1. **`Look at` (`LB`/`LAlt`)** is a **camera hint only** — pressing it aims Henry's camera toward the clue (with vertical pitch via `Moonshine.LookAtPoint`) so the player spots it and walks closer. It must **never** complete the clue or fire self-talk.
2. **`Examine` (`A`/`E`)** is the **close-range world interaction** — pressing it up close aims Henry at the clue, marks it examined, removes the trigger, and plays Henry's native self-talk.

### A. Native "Look at" Prompt (`<InfiniteHoldInteractionTrigger>`)
- In `emit_quest_xml` (`mod/src/emit.cpp`), emit a `<State Name="clueLooking" TypeT="bool">` set by `on_active` and cleared by `inspected`/`on_done`/`questState.OnFailed`.
- Wire `ItemDescriptorTrigger`s (`lookOn` / `lookOff` tokens, armed by `clueLooking.State`) into a bool `<State>` feeding `<InfiniteHoldInteractionTrigger>`:
  ```xml
  <InfiniteHoldInteractionTrigger Name="clueLook1Hold">
      <Constant Name="StartActionPrompt" Value="ui_mn_look_clue" /> <!-- NO leading @ -->
      <Edge From="clueLook1.State" To="IsActive" />
  </InfiniteHoldInteractionTrigger>
  ```
- Add `<ActionPromptElement><Text StringName="ui_mn_look_clue" Text="Look at ..." /></ActionPromptElement>` to `out.elements`.
- In Lua (`Watch*`), pulse tokens only on state transitions (`ClueLookSet`) and **always suppress outdoor clues when `Moonshine.Indoors(pp) == true`**.
- Note on `FocusCamera`: KCD2's `FocusCamera` only binds to a `SoulAsset` or level-bound asset (not `ItemOnGroundAsset` or raw coordinates). For world clues, use `SpotArm` + `InspectTrigger` -> `Moonshine.LookAtPoint(p, pt)` to steer yaw and pitch cleanly.

### B. Native "Examine" Prompt (`Moonshine.SpawnClueTrigger`)
Proven in `poi_probe3.lua` (`behaviors.md` §10.2). Always use `Moonshine.SpawnClueTrigger(name, pos, hintKey, dist, onUse)` (`mod/src/emit.cpp`):
- Spawns `class = "InteractionTrigger"` with **default scale** (never set custom/non-uniform `scale`), `orientation = { x = 0, y = 1, z = 0 }`, at **ground or knee height** (`math.min(pos[3], gz + 0.35)`), `bQuestSystemTrigger = false`, `Click.UseMessage = "@ui_mn_..."`.
- **Never override `GetActions`** — override **`ReportUse`** only, call `self.interactionTrigger:SetPressed()`, run `onUse`, and disable/remove the trigger (unless `onUse` returns `true` for reusable triggers).
- For elevated wall clues (e.g. upstairs window marks), place the ground-level `InteractionTrigger` right where the player naturally stands in the yard and increase `fActiveDistance` (e.g. `5.5`–`6.5` m).

### C. Camera Aiming With Pitch (`Moonshine.LookAtPoint`)
```lua
-- Computes both yaw (z) and vertical pitch (x) from Henry's eye height (from.z + 1.65)
Moonshine.LookAtPoint(player, { x = pt[1], y = pt[2], z = pt[3] })
```

---

## 2. Henry Self-Talk & Clean On-Screen Text

### A. Declarative Henry Self-Talk (`aside:<key>` + `Moonshine.SayAside`)
Never try to fake Henry self-talk with `Voice()` + `Hud()` — without a running `RequestMonologue`, `IsInDialog()` stays `false` and captions immediately tear down.

1. Add any self-talk line to `npc_quest_lines` with field name **`aside:<key>`** (e.g. `aside:too_early`, `aside:cellar_noises`, `aside:ribbon_unmet`). Existing `inspect_aside*` and `stakeout_*_aside` fields are also auto-registered.
2. `npcdb.cpp` loads `aside:*` into `Quest::asides`; `self_lines(quest)` (`mod/src/emit.cpp`) assigns deterministic slots `10+`/`20+` and automatically generates:
   - Unique token item class (`self_class(quest, slot)`)
   - One-line dialogue XML `q_<id>_self_<name>.xml` with `ReferenceLength`
   - Quest-graph `ItemDescriptorTrigger` (armed by `selfAlways.bool`) -> `wh::xgenaimodule::RequestMonologue` on `player`
   - Lua `q.asides.<key>` + `q.asideTexts.<key>`
3. Trigger from Lua with one call:
   ```lua
   Moonshine.SayAside(id, "too_early")
   ```
   This speaks Henry's TTS voice **and** renders KCD2's native bottom subtitle cleanly for the exact line duration.

### B. Localized UI Strings (Hints & Banners)
- Add every UI prompt or status banner string in `emit_localization` (`mod/src/emit.cpp`, written to `Localization/text__moonshine_names.xml`, UTF-8 no BOM, no XML declaration):
  ```cpp
  s += row("ui_mn_wait_listening", "You wait, listening for any noise...");
  ```
- Reference with leading `@` in Lua (`Action():hint("@ui_mn_wait_noises")`, `Game.SendInfoText("@ui_mn_wait_listening", true, nil, 4.2)`), and **without** `@` in XML `<ActionPromptElement>` / `StartActionPrompt`.

---

## 3. World Decals & Visual Props

### A. Deferred Wall/Floor Decals (`Particle.CreateMatDecal`)
Always use CryEngine deferred decals instead of `BasicEntity` decal meshes:
```lua
Particle.CreateMatDecal(pos, normal, size, 86400, "Materials/decals/<material>", angleRad)
```
- **Measure the actual wall first:** Kuttenberg buildings are often rotated (e.g. Tarmark č.p. 6's west wall is rotated ~32°, normal `(-0.848, -0.530, 0)`). Never assume a wall is axis-aligned; use `Physics.RayWorldIntersection(origin, dir, 1, ent_static, nil, nil, hits)` to get exact `hits[1].pos` and `hits[1].normal`.
- **Distance & session-flag gating:** `Particle.CreateMatDecal` projects onto loaded static geometry (call only when player is within `<= 40 m`) and returns `nil` (no entity handle), so guard on a per-session Lua table (`Moonshine.myDecalsSpawned[id]`) — never `GetEntityByName` — which also re-projects automatically after save reload.
- **Attach to static walls, never moving doors:** Project decals onto the stone wall/frame *beside* a door, never onto the door leaf itself, or they will float in mid-air when the door swings open.
- **Proven decal materials (`IPL_GameData.pak` `Materials/decals/`):**
  - Dark vertical scrapes on light plaster: `Materials/decals/decal_leaking_black` (organic feathered edges, no hard rectangular border).
  - White chalk smuggler/underground marks: `Materials/decals/burglar_signs_underground`, `Materials/decals/chalk_cross`, `Materials/decals/decal_flour_a`, `Materials/decals/decal_graffiti_01..12`.
- **Custom chalk/sign decals (proven on `wl1`):** Author a `512×512` unsplit DX10 DDS with **`DXGI_FORMAT_BC3_UNORM_SRGB` (78)** + 8 mipmaps under `mod/assets/pak/Textures/decals/<name>_diff.dds` and a `.mtl` under `mod/assets/pak/Materials/decals/<name>.mtl` (`Shader="Illum"`, `StringGenMask="%DECAL%NORMAL_MAP%SUBSURFACE_SCATTERING"`, `MtlFlags="524288"`, referencing `.tif` in the diffuse slot and reusing `textures/decals/burglar_signs_underground_ddna.tif` for stone-grain normal bump). **Orientation quirk:** `Particle.CreateMatDecal(..., 0)` projects wall decals **180° upside-down** relative to standard top-down image UV — rotate the DDS 180° (or pass `math.pi` rotation) and verify live with a screenshot! Keep radius `~0.35` on cramped walls so chalk doesn't bleed onto adjacent furniture.
- **Visual verification rule:** For any new decal or world prop placement, run a live raycast + screenshot probe (prefer `wl2` when reachable so `wl1` isn't disturbed) and inspect the rendered PNG with `read_file` before baking coordinates into `emit.cpp`.

### B. Static World Props (`BasicEntity`)
- Disable physics (`Physics = { bPhysicalize = false, bRigidBody = false, bPushableByPlayers = false }`) for decorative clue props so Henry never snags or kicks them.
- **Texture & async material caveat:** `ent:SetMaterial(...)` does **not** reliably recolor `.cgf` meshes whose diffuse texture is baked in (e.g. `ribbon_a.cgf` renders orange/yellow regardless of `SetMaterial`), and calling `SetMaterial` from >35 m away can race async `.cgf` streaming and fall back to default gray. Defer prop spawn until `dist <= 22 m` and re-assert `SetMaterial` on nearby ticks.
- **Two-sided cutout & gossamer translucent silk meshes (cobwebs, lace, foliage) & exposed ceiling beams (proven on `wl1`):**
  - Never use `Emissive` or high `IndirectColor` (`> 0.25`) on indoor cobwebs — those make dark-cellar webs self-glow neon-white.
  - Note two CryEngine material pitfalls: (a) setting **any** `AlphaTest > 0` (even `0.015`) overrides `Opacity < 1` into binary `EF_ALPHATEST` cutout (`100%` opaque ribbons), and (b) `Shader="Hair"` ignores `Opacity < 1` when `AlphaTest` is omitted (rendering opaque `4×4` blocks).
  - For **true gossamer translucency + directional spider-silk glints** at `75%` lower VRAM (`853 KB` vs `3.33 MB` per `1024×1024` web): pair a 2-quad opposite-winding `.cgf` (`y = 0` & `y = 0.0002`) with single-sided `MtlFlags="524464"` (`NOSHADOW | LIGHTING`, avoiding double-draw), `Shader="Illum"`, `Opacity="0.92"` (**no** `AlphaTest`), `Emittance="0,0,0,0"`, `IndirectColor="0.25,0.25,0.25"`, a `512×512` coverage-preserving `BC3_UNORM_SRGB` `_diff.dds` (`alpha = 0..0.56`, `341 KB`), and a `512×512` `BOX`-integrated `76°` cylindrical-filament + viscid glue-bead `_ddna.dds` (`smoothness = 0.76..0.94`, max-tilt `argmax(nx^2+ny^2)` mipmaps so opposite cylinder flanks never cancel at distance, `512 KB`, `CRYF` `0x43525946` DX10 DDS header).
  - Also note that KCD2's exposed wooden ceiling beams (`mat_wood`, ~`0.40 m` slab thickness) use a single flat box physics proxy across all beams and chamfered wall sockets; tuck corner webs `+0.062 m` into thick `mat_wood` beams with a `0.39 m` span so they bridge rounded beam sockets without overhanging into open bays.

### C. Mandatory Two-Position Human-in-the-Loop Visual Verification
Single-angle probe screenshots repeatedly missed floating props (`z` 1.4 m off the floor hidden by a top-down mid-air camera), lateral offsets away from level ladders/walls (invisible along a single view ray or behind a passing NPC), and aesthetic/scale issues (`3×` oversized or too-smooth chalk decals).

Whenever an iteration adds or modifies **any** visual element (world prop, decal, custom `.dds`/`.mtl`, container/item placement, NPC outfit/dirt/prop attachment, or screen fade):
1. **Ground & clean the camera first:** Place Henry on real floor geometry (`z = Moonshine.Ground(x, y, z)` — never float Henry in mid-air!), close all inventory/stash/dialog UIs, verify no passing NPC occludes the target, and log `player:GetAngles()` to confirm a resting controller stick isn't pitching the camera straight at the ceiling (`pitch ≈ ±1.5`).
2. **Capture TWO distinct grounded viewpoints (~60°–90° apart):**
   - **Position 1 — Player Approach / Context View (~2.5–3.5 m away, normal standing eye height):** Shows overall scale relative to surrounding walls, ladders, doors, or furniture, floor groundedness, and what the player sees walking up.
   - **Position 2 — Oblique / Grazing Close-Up (~0.9–1.4 m away, rotated ~60°–90° around the target so Position 1's depth axis becomes lateral):** Proves zero Z-float above the floor, flush contact with the ladder/wall/table, correct orientation (not 180° flipped), texture roughness/color fidelity, and the active `"Examine ..."` / `"Open ..."` prompt.
3. **Supply both screenshots to the user at the end of the iteration:** Copy both PNGs into `<appDataDir>/brain/<conversation-id>/` and present them (inline carousel or clickable `file://` links) in your iteration summary for **human-in-the-loop visual review** so spatial, scale, or material problems are caught in seconds before manual playtesting.

---

## 4. Point Quest Markers on Arbitrary Coordinates

KCD2 mods cannot add level `TriggerArea` or `TagPoint` map markers (`behaviors.md` §6.2). The proven way to mark any world coordinate on the compass and map (`behaviors.md` §10.4) is a **hidden `ItemOnGroundAsset`**:

1. **Declare** a custom item class GUID in `kCustomItems[]` (`emit.hpp` / `emit.cpp`) and `<ItemOnGroundAsset Name="mymark" ItemClassGuids="<guid>" />` in `emit_quest_xml`, referenced by `<EnumLog Type="Started" ... IsTracked="true" Marker="mymark" />`.
2. **Place & hide from Lua** using our reusable primitives:
   ```lua
   Moonshine.PlaceHiddenMarker(id, "chair", kChairMarkClass, { x, y, z }, "moonshine_chair_mark")
   -- Keep hidden across reloads/streaming:
   Moonshine.HideMarkerEntities({ x, y, z }, "moonshine_chair_mark")
   -- Clean up once sub-objective completes:
   Moonshine.ClearHiddenMarker({ x, y, z }, "moonshine_chair_mark")
   ```
   `HideMarkerEntities` sets `materials/special/nodraw`, `SetScale(0.01)`, `Hide(1)`, and `e.GetActions = function() return {} end` so no saw/duplicate prop ever appears and the marker never intercepts nearby interactions. **Critical needle-matching rule:** Always match the needle string passed to `PlaceHiddenMarker`/`HideMarkerEntities`/`ClearHiddenMarker` to the exact `Name="..."` stem of the item in `emit.hpp` (never guess a different alias!), and always give hidden marker items a tiny neutral model (`manmade/common_tools/keys_lockpicks/key_a`), **never** a visible clue prop mesh like `torn_cloth_wb.cgf`, so a mismatched needle can never leave a stray gray duplicate prop on screen.
3. **`ProgressFailable` objective states:** Wire `subObjDone.OnAcquire` → `SetDone`, and **only** `questState.OnFailed` → `SetCanceled`. Never wire normal quest completion to `SetCanceled` on a completed sub-objective.

---

## 5. "Press A to X" Objects & Furniture Overrides

### A. Overriding an Existing Level Object / Chair (`ActionTrigger`)
- Level furniture entities carry prefab prefixes (e.g. `actiontrigger2[chair/chair_high17_...]`), so `System.GetEntityByName("chairEntity2")` returns `nil`. Always discover nearby targets with `System.GetEntitiesInSphere(pos, 2.0)` matching substring `"chair"` (excluding any `"moonshine_chair_mark"` marker entities!).
- When wrapping `e.GetActions`:
  ```lua
  AddInteractorAction(replaced, firstFast,
      Action():hint("@ui_mn_wait_noises"):action("trigger_use")
              :interaction(inr_scriptTrigger):enabled(true)
              :func(function() Moonshine.MyHandler(id, self) end))
  ```
  **Critical:** Always include `:enabled(true)`, `:action("trigger_use")`, `:interaction(inr_scriptTrigger)`, and a `@ui_mn_*` localized hint key.
- **Seating Henry natively on a chair `ActionTrigger`:**
  ```lua
  local link = chair.GetLinkedSmartObject and chair:GetLinkedSmartObject() or nil
  if link and link.smartObject and PlayerStateHandler and PlayerStateHandler.ChangeStance then
      PlayerStateHandler.ChangeStance(link.smartObject.__this, "sitting")
  end
  ```
- **Unlocking & opening a locked `AnimDoor`:** Prefab doors carry long prefixed entity names (`AnimDoor[structures/...:Door/door_village_left5[...]`), so `System.GetEntityByName` returns `nil`. Always use `Moonshine.UnlockAndOpenDoor(pos, radius)` which searches `System.GetEntitiesInSphere(pos, radius or 3.0)` for `string.find(nm, "door")` with `e.Open ~= nil` and calls `e:Unlock(); e:Open(true)`.

### B. Placing a New Pickable Item (e.g. Ale Tankard on a Table) or Lootable Container (`Stash`)
- **Single pickable item:** Use `p.inventory:CreateItem(classGuid, 100, 1)` → `FindItem` → `p.human:PlaceItem(wuid, spot.id, false)` (`behaviors.md` §6.1a). Defer until Henry is in the room/cellar (`dist <= 12 m` and matching floor `z`) and place `~0.08 m` above the tabletop so it doesn't clip through the table or get swept away during a long daytime time-skip.
- **Lootable container (`Stash` sack/chest, proven on `wl1`):** Spawn `class = "Stash"` with `sWH_AI_EntityCategory = "Chest", bOwnedByHome = false, bSkipAngleCheck = true`, `Database = { sInventoryPreset = "inventory_empty", nRestockPeriodDays = 0, nDestockPeriodDays = 0 }`, `sOpenMessage = "@ui_mn_..."`, `sUiHeaderName = "@ui_mn_..."`, and a real mining/loot mesh (e.g. `Objects/manmade/task_specific_props/metal_industry/mining/leather_sack_silver.cgf`). **Inventory fill rule:** `Stash` entities do **not** expose `stash.inventory:CreateItem` — fetch the inventory WUID with `local inv = stash:GetInventoryToOpen()`, create items in `player.inventory`, and transfer with `player.inventory:MoveItemOfClass(inv, cls, 1, true)` (looping 1 at a time for multi-item stacks so all N items move reliably). Hook both `stash.Open` and `stash.OnUsed` (plus poll `Moonshine.Count(player, cls) > 0`) to detect discovery immediately.

---

## 6. Waiting, Time-Skipping & Black-Screen Cuts

Proven in `behaviors.md` §8.5 (`cut_probe3.lua` / `cut_probe4.lua`) and Iteration 13 on `wl1`:
- **Smooth fade to black BEFORE `Calendar.SetWorldTime` (`MoonshineFade.gfx`, proven live on `wl1`):** Do **NOT** rely on `Global_User_Brightness` alone for midnight/perk cuts — `Night Crawler` perk activation or midnight HDR resets can override `Global_User_Brightness` mid-wait, and setting `Global_User_ColorK` washes it out. Use `Moonshine.CellarFade(toBlack, durationMs, why)` which drives our dedicated 208-byte Scaleform curtain (`Libs/UI/MoonshineFade.gfx` + `UIElements/MoonshineFade.xml` on layer 19, generated by `tools/gen_fade_gfx.py` using a spec-compliant `2000×2000 px` / `40,000` twips shape scaled `300%` so SWF's 4-bit `StraightEdgeRecord` `NumBits` never overflows!). It smoothly ramps `curtain._alpha` `0→100→0` above the 3D world and below HUD info banners (`Game.SendInfoText`), and schedules the post-skip hold + fade-in **inside** the callback *after* `Calendar.SetWorldTime` returns so time-skip hitches never consume the black hold. Always hide `MoonshineFade` in `Black(false)` / `OnLoad`.
- **Wall-occlusion-proof ambient / approaching SFX (`BRIDGE sfx`):** KCD2's FMOD wall/door geometry heavily attenuates walking NPC footsteps behind thick cellar stone walls & closed doors. For guaranteed-audible muffled approaching footsteps (or similar dramatic off-screen cues), log `Moonshine.Log("BRIDGE sfx cellar_footsteps <duration_sec>")` — `moonshine_app` parses `Marker::Sfx` and plays synthesized multi-tap stone-tunnel footsteps asynchronously via `waveOut`/`AudioQueue` (`play_sfx_async`), so Henry's self-talk voices cleanly right over them with zero wall occlusion.
- **On-screen wait message:** Display a **localized** string via `Game.SendInfoText("@ui_mn_wait_listening", true, nil, 3.0)` during the black hold (never raw text).
- **Time-window convenience UX:** If a player triggers a night-only wait spot during the day, **do not force them to manually use the game's Wait wheel** — offer an option (or secondary hold/click action, or automatic fast-forward under the black fade) to advance the clock with `Calendar.SetWorldTime(now + ahead * 3600)` straight to the target hour!
- **Teleporting Henry during a cut:** Only works **dismounted** (`player:SetWorldPos` is ignored while mounted on a horse).
- **Autopilot fade screenshot timing:** `wl1_autopilot.sh`'s `BRIDGE auto shot` watcher captures ~2–3 s *after* the log line, so request fade screenshots early (`+0.7 s` into a `3.2 s` hold) or they will land mid-fade-in.

---

## 7. Placing, Summoning, Moving & Controlling NPCs

Choose the right tool based on what kind of NPC you are controlling:

| Scenario | Proven Method | Reference |
|---|---|---|
| **Move / animate a nearby, active, non-hidden NPC** | `Moonshine.NpcWalkTo` / `NpcRunTo` / `NpcPlayUnstance` / `NpcRoute` (`mrkev` Priority 255). Valid `opts` keys: `speed` (`"Walk"`/`"Run"`/`"Sprint"`), `stopDist`, `ground`, `unstance`, `anim`, `hold`, `onArrived`, `onFailed`, `onDone`. *(Note: `moveType` and `timeout` are NOT valid keys!)* | [NPC_ORDERS.md](file:///Users/petewarden/projects/moonshine-kcd2-ai/mod/NPC_ORDERS.md) |
| **Keep a quest giver/target accessible during the day** | Set `routine_day` / `routine_day_target` / `routine_bed_target` in `npc_quest_lines` (compiled into `scheduler_override.pak`). Remember: heavy rain sends outdoor sweepers indoors, so prefer covered benches or add a daytime downstairs nudge if `ep.z > floorZ`. | `behaviors.md` §4.7 |
| **Summon a distant, sleeping, or `*_additive_*` NPC to a specific room/time** | **Do NOT rely on `SetWorldPos` + `NpcWalkTo` alone** — `*_additive_*` souls have `IsHidden() == true` at night, ignore `mrkev` orders (`status=queued`), and snap back to their routine origin every tick! **Use a runtime NPC double** (below). | `behaviors.md` §8.2, §8.3, §8.7 |
| **Turn an NPC's head toward Henry during a free-roam hail without breaking their SmartObject / routine** | `Moonshine.HailLookStart(e, pp, durationSec)` (`XGenAIModule.AddLink(e.this.id, me.this.id, "switch_forceLook")` + `mod/assets/pak/AI/npc/basic/switch/handleforcelook.xml`). Non-persistent (`persistent="0"` in `LinkTagDefinitions.xml`, never saved in `.whs`), sleeps natively in `<LinkGate>` at 0% idle CPU, drives Mannequin `Looking` IK (`<ForceLook>`), and gates FOV (`dot >= -0.25` [~105°] start, `dot >= -0.42` keep, `0.35 <= d2 <= 16.0`, `|dz|/max(d2,1) <= 0.70`) so NPCs never twist their necks backwards. | `emit.cpp` `HailLook*` |

### Runtime NPC Double Pattern (`Moonshine.SpawnNpcDouble`)
Proven live on `wl1` (`probe_iter9_v2.lua`) and `behaviors.md` §8.2–§8.3 & §8.7:
```lua
local dbl = Moonshine.SpawnNpcDouble(id, q, { x, y, z }, { x = dx, y = dy, z = 0 })
-- Wait ~1.0 s after spawn for NavMesh/AI settle, then walk:
Moonshine.NpcWalkTo(dbl, destVec, { speed = "Walk", stopDist = 0.7, ground = false })
```
- Uses `System.SpawnEntity({ class = "NPC" / "NPC_Female", name = "mn_double_" .. id, position = ..., orientation = ..., properties = { guidSharedSoulId = q.targetGuid } })`.
- Spawns in the same frame with the soul's exact clothes, face, faction, and localized name, has **no scheduler hub** (never snaps back!), and obeys `NpcWalkTo` right through unlocked doors.
- **7-Point NPC Double Integration Audit:** Whenever a scene uses `SpawnNpcDouble` — or whenever you add a new NPC mechanic — verify every touchpoint works on `mn_double_<id>` (not just the level soul!):
  1. **No duplicate visible NPC:** Hide the distant real NPC (`orig:Hide(1)`) while the double exists, never spawn a giver/target copy next to a visible level NPC, and run `Moonshine.CleanupAllDoubles()` unconditionally in `OnLoad`.
  2. **Alias & dialogue role:** Grant `q.holderMeta` + `"MOONSHINE_TALKER"` on `dbl.soul`, sync `Moonshine.QuestFlags()`, and register `Moonshine.doubleAlias["mn_double_" .. id] = q.target` (read by `Moonshine.SoulName(npc)` across `AddConversationAction`, `OnConversation`, `Look`, `Holding`, `GrantHolder`).
  3. **Lip-sync (`Moonshine.LipEntity`):** `Moonshine.LipEntity(who)` must check `Moonshine.npcDoubles` **before** `System.GetEntityByName(voicedSoul)` so lip-sync resolves `DialogTwin_mn_double_<id>` instead of animating the hidden original soul's jaw off-screen!
  4. **Arrival dialogue handoff:** Cancel any active `mrkev` order (`NpcOrderCancel`) and wait ~450 ms before calling `dbl.actor:RequestDialog(...)` (with retries if `not InDialog()`), and use root `Autoselect="true"` if the NPC speaks first (§10.A).
  5. **Post-dialogue persistence & reload:** Never despawn a double right in front of Henry when `f.handed` fires — wait until Henry leaves (`dist > 18 m` or floor `z` changes), and respawn in `Watch*` if a save is loaded mid-confrontation (`f.caught and not f.handed and not f.andrewGone`).
  6. **Pursuit / sprint escape & talk-suppression (`CellarAndrewExit`):** When a double bolts (`Moonshine.NpcRoute(dbl, waypoints, { speed = "Sprint", stopDist = 1.2, ground = false })`), **immediately disable talking while alive** (`Moonshine.fleeingEntities[dname] = true`, strip `MOONSHINE_TALKER`/`q.holderMeta`, and wrap `dbl.GetActions` to return `{}` while alive while passing through once dead/unconscious so the body stays lootable!). Set `Moonshine.cellarChasing[id] = true` so `Watch*` doesn't despawn the double at `18 m`, stand Henry up if seated via **`PlayerStateHandler.ChangeUnstance()`** (`LeaveSmartObject` does not exist), poll every 300 ms for death/KO (`andrew_stopped`/`Z`) or `dme >= 22.0` escape (`andrew_escaped`/`E`), and keep `orig:Hide(1)` on reload whenever `f.andrewGone` is true.
  7. **Mud / dirt appearance:** Call `dbl.actor:AddDirt(1.0)` 6× + `dbl.soul:SetState("drt", 1.0)`. **Never** call `actor:SetClothingDirtLevel(...)` (Lua error).

---

## 8. Clothing, Visual Accessories & Prop Attachments on NPCs

### A. Changing an NPC's Outfit (`clothing_preset`) & Color-Matching Clue Props
- Add a PTF table file `mod/assets/pak/Libs/Tables/item/clothing_preset__moonshine_names_<tag>.xml` referencing real `Armor` item GUIDs from `Data/Tables.pak` (`Libs/Tables/item/item.xml`).
- Set `dress_target` in `npc_quest_lines` to the preset GUID; `WatchDress` calls `e.actor:EquipClothingPreset(q.dress)`.
- **Always verify visually in-game:** `item.xml` UI names don't tell you exact colors (e.g. `F_Wreath_m03` is a leafy crown, not an orange ribbon!).
- **Color-matching a torn cloth clue to an NPC's dress (preferred over attaching floating accessories to NPCs):** Spawn `Objects/quest_items/torn_cloth/torn_cloth_wb.cgf` as a fresh session-suffixed non-physicalized `BasicEntity` and apply a custom `.mtl` in `mod/assets/pak/Objects/quest_items/torn_cloth/<name>.mtl` referencing `Objects/quest_items/torn_cloth/cloth_diff.tif` with a tuned `Diffuse="R,G,B"` (e.g. `0.48,0.075,0.06` for dark crimson in shade), via `cloth:SetMaterial("Objects/quest_items/torn_cloth/<name>")`. Always purge `mn_inspect_cloth_<id>` and `mn_inspect_cloth_<id>_1..8` in `CleanupAllBoneProps()` on `OnLoad` so save reloads never turn them into white boxes.

### B. Attaching a `.cgf` Prop Directly to an NPC (`Moonshine.AttachPropToBone`)
When a quest needs an NPC to visibly wear or carry the **exact same `.cgf` prop** found as a clue:
- **CRITICAL SAVE-RELOAD TRAP (proven on `wl1`):** CryEngine serializes runtime-spawned `BasicEntity` props into `.whs` save files **without their `object_Model`**, so after saving and reloading, any reused `BasicEntity` turns into a giant white `editor/box` placeholder cube (`3m × 3m × scale`)! Always purge saved `mn_*` `BasicEntity` props unconditionally in `OnLoad` (`CleanupAllBoneProps`) and spawn fresh session-suffixed names (`propName .. "_" .. seq`).
- **Do NOT use `CreateBoneAttachment`** (flips transforms or crashes at 6 bones, `behaviors.md` §6.1d), and **do NOT rely on a 60 ms Lua `SetWorldPos` timer** (visibly strobes when the NPC walks).
- Use **`Moonshine.AttachPropToBone(key, npcName, propName, model, bone, fwdOff, rightOff, upOff, scale, pitch)`** (`mod/src/emit.cpp`):
  - Purges any stale saved copy, spawns a fresh non-physicalized `BasicEntity` (`Physics = { bPhysicalize = false, bRigidBody = false, bPushableByPlayers = false }`), sets exact world pos + vertical drape angles (`scale = 0.25`, `pitch = 1.48`, `yaw = atan2(-fy, -fx)`), and parents it via **`npc:AttachChild(prop.id, 1)`** (`ENTITY_ATTACH_KEEP_TRANSFORM`) so CryEngine moves it natively in C++ at full render framerate with **zero strobing** while walking!
  - A lightweight 250 ms watcher only detaches and re-anchors when `|dz - lastDz| > 0.08 m` (e.g. when the NPC transitions between sitting and standing).
  - Automatically purged in `OnLoad` via `Moonshine.CleanupAllBoneProps()` and re-attached in `WatchDress`.

---

## 9. World Audio & Sound Effects

Proven live on `wl1` (`probe_cellar_alice.lua`, `probe_iter9_v2.lua`, Iteration 14):
- **"True in the log ≠ audible to the player":** `ExecuteAudioTrigger` and `GetAudioTriggerID` return non-zero IDs and `true` even when FMOD outputs **0 dB**!
  - **Never** execute audio on a `BasicEntity` or reuse a spent `AudioTriggerSpot` — both silently output 0 dB.
  - **Never** use actor/surface-RTPC triggers (`fs_*`, `f_ladder_step`) on empty `AudioTriggerSpot`s — without live actor velocity/ladder switches, FMOD renders them at 0 dB!
  - **Never** assume a real walking NPC's footsteps behind a thick stone wall & closed wooden door will be audible inside an enclosed cellar — KCD2's FMOD geometry occlusion (`obstruction = 1.0`) attenuates behind-wall footsteps to near-silence even when `ev=arrived` succeeds in the log!
- **Two proven solutions for guaranteed-audible world cues:**
  1. **Direct companion-app SFX (`BRIDGE sfx`, 100% immune to FMOD occlusion/RTPCs):** Log `Moonshine.Log("BRIDGE sfx cellar_footsteps <duration_sec>")` (`Marker::Sfx` → `synthesize_sfx_pcm` + `play_sfx_async` in `app/src/voice.cpp`), which mixes asynchronous `waveOut`/`AudioQueue` footsteps cleanly underneath Henry's TTS self-talk.
  2. **Close-range unoccluded `AudioTriggerSpot` (`<= 3.0 m`, `obstruction = 0`):** Spawn a fresh uniquely-named `Moonshine.SpotEntity("mn_<tag>_" .. seq, sx, sy, sz, 0)` within 3.0 m of Henry using a verified non-RTPC foley/quest trigger (`f_ge_*`, `q_*`).
- **Pacing rule for ambush/arrival scenes (measure full stopwatch duration!):** Unfade (`CellarFade(false, 900)`) *while the door is still closed*, start `BRIDGE sfx cellar_footsteps 12.5` + spawn the NPC double far enough back (~18–20 m down the approach corridor) so **at least 8–12 seconds** of suspenseful approaching footsteps and Henry's aside play before `q_M35_door_open` + `UnlockAndOpenDoor`. Walk the double into the room, **cancel any lingering `NpcOrder` (`NpcOrderCancel`) and wait ~450 ms before calling `dbl.actor:RequestDialog(me.id, "", false, true, false)`** (with up to 3 retries if `not InDialog()`), so `mrkev` never swallows the arrival dialogue!
- **Post-dialogue NPC exit:** Always check **`Moonshine.InDialog()`** (NOT `IsInDialog()`, which does not exist and silently fails inside `pcall`!) before starting an NPC's post-dialogue walkout or sprint chase, so the NPC finishes their final spoken line before moving. On peaceful outcomes, walk the double back out through the doorway, close the door (`CloseDoor` + `q_M35_door_close`), and call `CleanupNpcDouble(id)` (`CellarAndrewExit`).
- **Verified non-RTPC audio triggers (`IPL_GameData.pak` `Libs/GameAudio/*.xml`):**
  - Impact / stone / wood foley: `f_ge_stone_drop`, `f_ge_brick_drag`, `f_ge_knocking_wall`, `f_ge_wood_kick` *(avoid `f_ladder_step` & `fs_*` — RTPC-gated!)*
  - Lock, rattle & door cues: `f_ge_door_shake`, `q_M12_door_unlock`, `q_M35_door_open`, `q_M35_door_close`

---

## 10. Branching Holder Dialogues & Pre-Deploy QA Checklist

### A. Holder Dialogue Gating & Multi-Choice Menus
- **NPC-speaks-first confrontation (greeting BEFORE any choice menu):** On a `FaderDialog` where the NPC must deliver a startled greeting *before* the player sees any dialogue options, put `Autoselect="true"` on the root `<Decision Name="dec1" Autoselect="true">` (still include `<UiPrompt>` on the root sequence so `CanTalk` recognizes it). Verified live on `wl1` with `voiced_dialogue()`: `RequestDialog` immediately plays the NPC's opening line (`"Sakra! Who's sitting there in the dark?!"`) before entering the nested interrogation `<Decision>`!
- **`npcdb.cpp` field routing pitfall:** Shared `npc_quest_lines` field names (like `report`, used by both `deliver` givers and `ask` stakeout holders) must dispatch on `q.is_ask()` in `npcdb.cpp`'s `slot()` — otherwise the earlier branch silently swallows the field and leaves the holder option + localization missing (`quest_lint.py` catches this as `no text row`).
- **First-meeting vs. return-visit gating:** Never jump straight into an accusation (`confront_direct`) on the very first meeting even if Henry already found clues first — track an `asked` global (`Variables.SetGlobal('<modid>_<id>_asked', 1)` in `open`'s `ExitScript`) so first meetings always let the NPC deny/react (`open` → `refuse` → `menu`), while return visits (`inspected == 1 AND asked == 1`) jump straight to `confront_direct`.
- **Backing out safely:** Only put `<Port Name="handover" />` and `gave(...)` on terminal choices so leaving a conversation early never locks out the confrontation or sub-options.
- **No copy-pasted XML trees:** Extract shared C++ lambdas (like `emit_confront_menu` / `emit_confront_tell_seq`) when a decision subtree appears in more than one door.
- **Bribe / money payouts:** Handle in `QuestHolderGave` via `Moonshine.PayMoney(groschen, reason)` (and record `f.how = "bribed"` if downstream scenes check whether Henry acted out of kindness vs. greed).
- **Custom Henry `accept` rows:** Always set `accept` in `npc_quest_lines` on non-standard `ask` quests so `app/src/scripted.cpp` doesn't fall back to *"I'll go to \<target\> and get the truth of it for you."*
- **Seamless multi-scene Skald chaining (`next_offer_dec`) & voice consistency:** When one scene's turn-in or delivery immediately leads into the next scene with the same speaker — either same-giver (`find_same_giver_next`, e.g. *In the Stocks* → *Back on the Altar*) or holder-becomes-giver (`find_holder_lead_next`, e.g. *Back on the Altar* `truth` → *A Witness Before the Bailiff*) — chain `EndType="GoTo" GoToDecision="next_offer_dec"` inside the Skald `<FaderDialog>` (`QuestDelivered(id, how, true)` skips `QuestLead`) and wire `next_accept` / `next_threaten` / `next_abandon` trigger Out ports to the follow-up quest node. This keeps the focused camera uninterrupted and plays the NPC's baked Skald `.ogg` clips with the exact same accent in both Tier 1 and Tier 2. Speak only `next_quest`'s `offer` (not `greet_offer` + `offer`) on a chained transition so the cold walk-up hook isn't repeated, and break long giver pitches across `more` / `more_2` / `more_3` (or `named_more` / `named_more_2` / `named_more_3`) guarded by `!ThisSequenceUsed()`.
- **Henry (`tmck_`) Phonon `spencer`-only voice rule:** Every Henry Skald `.ogg` (`tmck_*`) must be synthesized **exclusively** via Phonon `spencer` (`scripts/bake_henry_phonon.py` / `app/build/moonshine_app --actor spencer`), never Gemini/Cloud TTS (`scripts/build_mod.sh` enforces `backend == "phonon_spencer"` across `_audio_cache_meta.json`). Keep each quest NPC on a single uniform TTS backend across all scenes of a story.
- **Keep `npc_refined` synced:** Whenever hand-editing `npc_quest_lines` / `npc_quest_text` in `npcs.sqlite`, update matching `npc_refined` rows in the same change so `quest_lint` never sees stale text.

### B. 1403 Bohemia, Henry Voice & Epistemic (Player-Knowledge) Audit
Before deploying any new or edited dialogue, audit every line against five recurring multi-round traps:
1. **No modern idioms, legalese, or clock times:** Ban phrases like `"8 PM"` (use `"in the late evening, before midnight"`), `"standing discount"` (use `"a friend's price on my bread"`), `"criminal conspiracy"`, `"keep your shirt on"`, or forbidden words (`wench`).
2. **Authentic KCD2 Kuttenberg institutions:** Refer to the **`bailiff`** (not `"town watch"` / `"police"`) and **`stamped by the Italian Court`** (not generic `"from the mint"`).
3. **Humane, grounded 1403 Henry voice:** Henry is neither a cold-blooded killer (never `"I put him down"`) nor a modern historian/accountant — have him describe unfamiliar chalk ciphers plainly as **`"tally marks"`** whose meaning he can't read, and describe physical silver bars by their **Italian Court stamp** without quoting exact groschen market values in spoken dialogue.
4. **Strict epistemic (player-knowledge) gating across ALL menus:** Every proper name (e.g. an intruder's name before he introduces himself), secret motive, or physical clue (e.g. accusing an NPC of smuggling silver or reporting silver to the quest giver) **must** be gated on a quest flag (`asked`, `inspected`, `silver_known` / `flags=K`) proving the player actually discovered it on *that* branch. Check **both** holder menus and giver turn-in options!
5. **Routine/location-agnostic phrasing & line-pair stitching:** Never write `"close the door on your way out"` or `"did you spend all night"` if the NPC can be spoken to outdoors or at 8 PM, and read every stitched pair (`greet_offer → opener → offer → accept → agreed`, Scene 1 `thanks` → Scene 2 `offer`) via `story_roads.py --read` so consecutive lines never repeat the exact same thought.

### C. Mandatory Pre-Deploy QA & Iteration Sign-Off Loop
- **"Two-Strikes → Isolated Probe" Rule:** If any KCD2 mechanic (clue prompt, decal, fade, audio, NPC double, door, stash) fails in playtesting **twice**, **stop guessing inside full quest builds** — write a focused 30-second `wl1_autopilot.sh` probe (or spawn a research subagent against `IPL_GameData.pak` and `behaviors.md`) to prove the exact engine primitive in isolation first.
- **Uncontaminated E2E probes:** Always start quest-state probes through `Moonshine.OnConversation(giver)` (so Skald `Port('active')` fires natively — never set flags behind Skald's back!), and **close all inventory/stash/dialog UIs** before testing screen fades or HUD prompts so open menus don't mask broken fades.

Run all steps before declaring an iteration ready:
1. **Fluency, historical & epistemic pass (when editing dialogue):**
   ```sh
   cd ../moonshine-voice-characters && .venv/bin/python scripts/story_roads.py --read --story <slug>
   ```
   Verify §10.B (no anachronisms, no unearned player knowledge, no redundant consecutive lines).
2. **Quest lint (0 findings):**
   ```sh
   python3 ../moonshine-voice-characters/scripts/quest_lint.py --quest <id>
   ```
3. **Local mod build + Lua parse + LuaJIT harness (221+ tests):**
   ```sh
   scripts/build_mod.sh /tmp/moonshine_names_out
   ```
   *(When promoting a finished quest story into the default install, add all scene IDs to `kQuestsOnByDefault` in [npcdb.cpp](file:///Users/petewarden/projects/moonshine-kcd2-ai/mod/src/npcdb.cpp) and update the default-on count assertion in [cases.lua](file:///Users/petewarden/projects/moonshine-kcd2-ai/mod/harness/cases.lua).)*
4. **Local C++ tests (if `app/` touched):**
   ```sh
   cmake --build app/build -j8 && app/build/moonshine_tests
   ```
5. **Live E2E autopilot probe + Automated Quest Runner (`scripts/run_quest_test.sh`) + Two-Position Visual Sign-Off:**
   - For full simulated-input playthrough verification (WASD + mouse steering, `LAlt`/`E` clues, closed-loop OCR menu navigation, WASAPI loopback Moonshine ASR verification, and optional `--record-video` MP4 review), run `scripts/run_quest_test.sh --host wl2 --quest <id> [--path <branch>|--all-paths] [--story] [--record-video]` (§16).
   - Deploy and run `../moonshine-voice-characters/scripts/wl1_autopilot.sh --script ... --shots /tmp/wl1_shots` verifying both logs (`BRIDGE` lines, `CanTalk == true`, pixel luminance on fades, stopwatch duration on arrivals) and rendered PNGs (`read_file`).
   - **Autopilot hygiene:** Prevent Windows idle display sleep before `CopyFromScreen` (`[uint32]"0x80000003"`), verify camera `GetAngles()` isn't tilted to the ceiling by a resting controller stick, request fade shots `+0.7 s` into a `>= 3.2 s` hold, and wait **at least 6 seconds** after the final `BRIDGE auto shot` before `System.Quit()`.
   - **Human-in-the-loop visual sign-off (§3.C):** For every visual addition or modification, copy the **two grounded screenshots (~60°–90° apart: Approach Context + Oblique Contact Close-Up)** into `<appDataDir>/brain/<conversation-id>/` and present them to the user at the end of the iteration!
6. **Deploy & launch on `wl1` for playtesting:**
   ```sh
   scripts/start-moonshine-on-wl1.sh --skip-models
   ```
   After playtesting, inspect `kcd.log` on `wl1` via `scripts/ps_stdin.sh wl1` for `BRIDGE` lines (`summon`, `Henry to himself`, `Look at`, `inspect`, `projected`, `sfx`) to verify every mechanic fired cleanly.

---

## 11. Companion Dog Mutt (`companion_playerDog`), Jaw Carry & Rigid-Body Props

Proven live via `WHGame.dll` disassembly and `stick_probe1`–`stick_probe4` (`Moonshine.Stick*` in [emit.cpp](file:///Users/petewarden/projects/moonshine-kcd2-ai/mod/src/emit.cpp)):

1. **Unambiguous Mutt Lookup (`Moonshine.FindMutt`)**:
   - Out of 63 `Dog` entities in `kutnohorsko`, **only Mutt (`tvez_vorech`)** has `XGenAIModule.FindLinks(wuid, "isPlayerDog")` non-empty and `d.dog:IsBondable(player) == true`.
   - Check `not mutt:IsHidden()` and `not mutt.actor:IsDead()` (`mutt:IsHidden()` is `true` when Mutt is dismissed or unrescued).
2. **Driving Mutt's AI (`dog:objectiveChangeRequestSkald` Integer Enums)**:
   - Mutt runs subbrain `companion_playerDog` (`subbrain_type="8"`, `AI/animal/companion_playerDog.xml`), NOT `npc_basic_switch` — **`Moonshine.NpcOrder` (`switch:teleportRequest`) returns `false` on Mutt.**
   - Send `XGenAIModule.MakeTableFromType("dog:objectiveChangeRequestSkald")` via `XGenAIModule.SendMessageToEntityData(wuid, "dog:objectiveChangeRequestSkald", msg)`.
   - **CRITICAL:** `msg.objective` and `msg.priority` **must be C++ integers** (strings silently leave `0 = Wait`):
     - `E_DogObjective`: `Wait = 0, Mark = 1, Bark = 2, Dig = 3, Follow = 4, FollowHeel = 5, FollowRider = 6, Search = 7, MeleeCombat = 8, Fetch = 9, Hunt = 10, Runaway = 11, Alarm = 12, Fail = 13, Move = 14, FunMove = 15, FunOnSo = 16, FunOnPoint = 17, Chase = 18, Eat = 19, ShakeOut = 20, Distract = 21, Pet = 22, SearchItem = 23, Teleport = 24`.
     - `E_DogCompanionPriority` (new request preempts active iff `new >= current`): `Impossible = 0, Lowest = 1, Doable = 2, BestFun = 3, Duty = 4, Follow = 5, Attack = 6, ExecutingOrder = 7, Hit = 8, GettingOrder = 9, RunAway = 10`.
     - `E_DogCompanionMode` (`XGenAIModule.SetPlayerDogMode(int)`): `Wait = 0, Follow = 1, Free = 2, Aggressive = 3, Search = 4, Hunt = 5, Guard = 6, Ambush = 7`. Always restore `SetPlayerDogMode(2)` (`Free`) when finished or aborted.
3. **Mutt Jaw Bone Carry & Verified Dog Animations**:
   - Mutt exposes live `Jaw` and `JawEnd` bones (`mutt:GetBonePos("Jaw")`, `mutt:GetBonePos("JawEnd")`). Updating a non-physicalized `BasicEntity` at `0.35 * Jaw + 0.65 * JawEnd + (0, 0, 0.012)` with crosswise direction `(sfy, -sfx, 0)` (where `(sfx, sfy) = normalize(JawEnd - Jaw)`) every `16 ms` holds a stick cleanly across Mutt's teeth while sprinting, sitting, and turning his head.
   - Verified `Dog` clips: `slow_pick_up_thing_from_stand`, `put_thing_on_ground_from_stand`, `relaxed_wiggle_tail_add` (layer 1 loop), `relaxed_standing_bark1..4`, plus `ShakeOut = 20`.
   - Adding a prompt on Mutt: patch `_G["Dog"].GetActions` in `Install()` (and guard `AddDogAction` idempotently) using `:action(Moonshine.action):uiOrder(0):interaction(inr_talk)` (`"use"` `E`/`A` is unoccupied on Mutt in free roam).
4. **Rigid-Body Thrown Props & Water Depth Detection**:
   - Many quest stick meshes (e.g. `stick_for_young_henry.cgf`) have **no CryPhysics collision proxy** and freeze in mid-air after `AddImpulse`. `Objects/manmade/task_specific_props/household/firewood/branches/branch_a.cgf` (`44.3 cm` along local `Y`) has a full rigid-body hull (`Mass = 0.45`, `AwakePhysics(1)` + `AddImpulse`), deals 0 HP damage, and triggers zero crime/guard reactions.
   - Use a camera-space 1st-person viewmodel (`IsWeaponDrawn() == false`) + `exclusivity="0"` `ActionMapManager` map rather than equipping a `<MeleeWeapon>`, so town guards stay peaceful and WASD/mouse movement remains unblocked.
   - `AI.IsPointInWaterRegion(pt)` returns `-1e6` on dry land and exact water depth in metres in rivers/ponds (`<= 0.32 m` wadeable + `ShakeOut = 20`; `> 0.32 m` ray-march back to `<= 0.12 m` shoreline).
   - Purge all `mn_stick_*` `BasicEntity` and `InteractionTrigger` instances by prefix in `OnLoad` (`CleanupAllStickEntities`) to prevent `.whs` white-cube placeholders.

---

## 12. Runtime Climbable Ladders & Navmesh-Free Areas

### A. Spawning a Climbable `Ladder` at Runtime
Proven live on `wl1` (2026-12-07): `System.SpawnEntity({ class = "Ladder", ... })` creates a fully climbable ladder without editing level paks:
- Clone `Properties` from an existing level `Ladder` (or set `fileModel`, `height`, `soclass_SmartObjectHelpers`, and `guidSmartObjectType = "450aabee-95e7-4ff6-eca8-3d783b1664ae"`).
- Verified rustic ladder variants in `kutnohorsko`: `ladder_rustic_225.cgf` (`2.25`, `Ladder_225`), `ladder_rustic_250.cgf` (`2.5`, `Ladder_250`), `ladder_rustic_300.cgf` (`3`, `Ladder_300`), `ladder_rustic_350.cgf` (`3.5`, `Ladder_350`), `ladder_rustic_400.cgf` (`4`, `Ladder_400`).
- **Orientation:** Local `+Y` (`fwd`) faces **away** from the wall toward the climber; `pitch = 0.17` rad (~10°) leans the top in the `-fwd` direction onto the wall (`yaw = math.atan2(-nx, ny)` for outward wall normal `(nx, ny)`). Place the base `~h * sin(0.17) - 0.12` m out from the wall face, then call `SetAngles({ x = 0.17, y = 0, z = yaw })`, `OnReset()`, `OnPropertyChange()`, and `SetAngles(...)` again.

### B. Permanent St. Barbara's Cathedral Yard Access & NavMesh (`kutnohorsko`)
- **Interior yard reference spot:** `(2696.89, 735.72, 70.97)` (terrain & static collision intact; vanilla `recast.pak` omits 46 `16 m × 16 m` tiles here, now permanently patched by `scripts/build_navmesh.py` → `Data/Levels/kutnohorsko/moonshine_navmesh.pak` from `mod/assets/navmesh/kutnohorsko_st_barbara.txt`, §15).
- **`mn_st_barbara_ladder_inside` (NW / inside wall, climbing out SE):** `4.0 m` (`ladder_rustic_400.cgf` / `Ladder_400`) permanently managed by `Moonshine.UpdateWorldLadders` (`emit.cpp`) at `(2741.45, 715.88, 68.97)`, `ang = (0.17, 0.00, 0.72)` (`fwd = (-0.65, 0.74, 0.17)` facing NW).
- **`mn_st_barbara_ladder_outside` (SE / outside wall, climbing in NW):** `4.0 m` (`ladder_rustic_400.cgf` / `Ladder_400`) permanently managed by `Moonshine.UpdateWorldLadders` (`emit.cpp`) at `(2741.92, 712.14, 69.23)`, `ang = (0.17, 0.00, -2.43)` (`fwd = (0.65, -0.74, 0.17)` facing SE).

---

## 13. Official KCD2 Modding Tools & Dev Build Reference (Warhorse `KM-A-55`)

Reference from Warhorse Knowledge Base `KM-A-55` (*The Modding Tools*, separate Steam app **Kingdom Come: Deliverance II Modding tools**):

- **Install & Path Length Limit:** Install into a SteamLibrary as close to drive root as possible (e.g. `Z:\SteamLibrary\...`). KCD2 quest paths reach **192 chars** from game root, leaving very little headroom under Windows' 255-char path limit once `SteamLibrary/steamapps/common/KCD2Mod/mods/<modname>` is added.
- **Setup & Dependencies:** Run `Tools\ModdingWorkspaceSetup\WorkspaceSetup.exe` as **Admin** to symlink `.pak` files from the retail game (requires **.NET Desktop Runtime 6**; `Skald`/`Smid` require **.NET Framework 4.8**). **Never delete `Data/Developer.pak`** — it is only distributed with Modding Tools (not retail) and cannot be recreated by WorkspaceSetup.
- **Development Build (`Bin\Win64ReleaseSteamLTO_DLL`):**
  - Save-compatible with retail, slower due to full debug commands/functions, and includes `Editor.exe` (CryEngine Sandbox; opens `Data/Levels/` source files) plus Haste quest debug (`Data/Quests/Debug/`, hotkey `H`).
  - **Loads loose files** from `Data/` and `mods/` (retail only loads `.pak`s and loose `.cfg`s) — useful for fast iteration without repacking.
  - Does **not** load Steam Workshop mods subscribed to the retail KCD2 app (separate Steam AppID).
- **Internal Debug HTTP Server (`localhost:1403`):** Both dev game and `Editor.exe` expose a localhost-only server serving `Data/Libs/CryHttp/` plus `/api` bound directly to game C++ code:
  - Landing page: `http://localhost:1403`
  - Interactive API bindings browser: `http://localhost:1403/static/apiBrowser.html`
- **Key Bundled Tools & Docs:**
  - `Tools/modding/docs/` — **official documentation for all Lua bindings**.
  - `Tools/RemoteConsole/` — external console client for a running game instance.
  - `Tools/TraceServer/` — live game log analyzer (auto-started by dev game / Editor).
  - `Tools/GeneratedDatabase/` — DLL with the full game database schema.
  - `Tools/rc/` — CryEngine `ResourceCompiler` (compiles textures/animations, builds `.pak`s; required by Editor).
  - `Tools/Skald/` (quest scripts & dialogues), `Tools/Smid/` (NPC clothing, body parts, inventories), `Tools/SteamWorkshopUploader/` (Workshop publishing), `Tools/modding/excelAddin/` (game table editing), `Data/objects/characters/` (human & horse skeletons).

---

## 14. Tavern Minstrels, Studio Voice Reuse (`VoiceNamespace="true"`) & Couple Dancing

Proven in `emit.cpp` (`UpdateMinstrels`, `CanNpcDance`, `StartVenueDance`), `app/src/dance.cpp`, and `scripts/build_mouthpak.py`:

1. **Reusing Shipped Studio Audio & Lip-Sync In-Place (`VoiceNamespace="true"`)**:
   - Wrap a custom `<FaderDialog>` inside `<Module Name="<vanilla_quest_ns>" VoiceNamespace="true">` under `<Level Name="<level>">` (e.g. `Quests/<modid>/kutnohorsko/zikmunduvTabor.xml` → `<Definition File="zikmunduvTabor/dance_kat_yes.xml" />`). Note exact camelCase sensitivity (`papezskyLegat`, `rozinaKniha`, `nebakovObrana`).
   - KCD2 resolves `<abbr>` in `dialog/<level>/<ns>/<abbr>_<StringName>.ogg` from the speaking `I_Soul`'s `voice_id` (`jand` Katherine, `ldal` Hans Capon, `kgri` Rosa, `tmck` Henry), NOT from the custom Skald `Role` name — so zero `.ogg` files need to be copied or redistributed.
   - Ensure `scripts/bake_voice_pak.py` skips all `<Module ... VoiceNamespace="true">` child XMLs so TTS is never generated over studio-recorded lines.
2. **Runtime Tavern Minstrels (`<HandContentElement>` + Non-Swept `AudioTriggerSpot`)**:
   - Spawn runtime `NPC` entities sharing vanilla musician `guidSharedSoulId`s (`f8f92bf1-22e3-46b1-ad6e-5f6590d61377`, etc.) and drive them via `Moonshine.NpcOrder(ent, { unstance = "party_standing_playingLute_holdingLute_01", handItem = Moonshine.luteItemClass, hold = "-1" })` (`interrupt_teleport.xml`'s `<HandContentElement>` natively equips and puts away the lute `1bf1bb07-2484-4244-97c8-068f147bf64c` or flute `47c3bd7b-1411-4da7-83e7-669385331d92`).
   - **`<HandContentElement saveVersion="2">` BT schema:** In KCD2 BehaviorTrees (`saveVersion="2"`), `<HandContentElement>` requires explicit `<Search canSkip="1"><Success /></Search>` and `<Exec canSkip="1"><UnstanceElement ... /></Exec>` child slots inside `<EntityContextElement context="activity_party" enabled="true">` (matching `AI/special/party/party_standing.xml`), and `$mn_handItem` (`_wuid`) must be an inventory item instance WUID (`ent.inventory:FindItem(cls)` after `CreateItem(cls, 100, 1)`), not a raw item class GUID string. Omitting `<Search>`/`<Exec>` causes `<HandContentElement>` to fail immediately with `unstance_failed`.
   - **Post-spawn `mrkev` settle & obstacle raycasts:** Sending `NpcOrder` on the exact same frame as `System.SpawnEntity` can arrive before `mrkev` initializes (`anim = MotionIdle`) — re-send `NpcOrder` `~1.4 s` after spawn and self-heal if `playing == true` while `not IsLiveMusicAnim(Anim(ent))`. When raycasting dance-floor or camera clearance in KCD2 Lua, **always pass a `hitTbl = {}` as the 7th argument** to `Physics.RayWorldIntersection(origin, dir, 1, mask, skip1, skip2, hitTbl)` at both shin (`+0.45 m`) and waist (`+1.05 m`) height so low tavern barrels and market stall posts are detected.
   - Use dedicated `mn_minstrel_aud_*` `AudioTriggerSpot`s (never `mn_spot_*`, which `SpotSweep` deletes after 30 s!) with verified world-audible triggers (`q_M09_music`, `q_M05_music`, `q_M47_music`, `f_ge_flute_song_looped`), and call `CleanupAllMinstrels()` in both `OnWorld` and `OnLoad`.
3. **Full-Body `.caf` Retargeting & `<JoinedAnimationAction>` Male Couple Dancing (`build_mouthpak.py --couple-dance`)**:
   - CryEngine loads only **one** `Animations/Animations.img` override across all paks, so custom body `.caf` headers and optional facial `.caf` headers must live together in `Data/moonshine_mouth.pak` (`ZIP_STORED`, no extra fields).
   - `female.chr` and `male.chr` differ significantly in bind-pose wrist/arm roll (`LeftHand` matrix delta `0.93`) and have three weapon-slot bones (`BackSlot_quiver`, `DaggerSlot`, `LeftWeaponSheath`) with different parent bones. Retarget character-space rotations via $q_M[b] = C[p]^{-1} \otimes q_F[b] \otimes C[b]$ where $C[b] = B_F[b]^{-1} B_M[b]$, map `Human_Female` → `Human_Male`, scale `Hips.z` by `0.904 / 0.861`, preserve `Align` / `*_IKTarget` / `FA_POSE_*` tracks, skip parent-mismatched weapon slots, sort controller chunks ascending by CRC32 ID, and inherit `flags | 0x2000`, `startLoc`, and `endLoc` in `CHUNK_CAF_HEADER`.
   - **CRITICAL `.tbl` BINARY TABLE RULE (proven live on `wl1`):** `Libs/Tables/action/actor_anim_action.tbl` and `Libs/Tables/animation/anim_fragment.tbl` are **precompiled engine metadata tables**, NOT Barbora XSD tables — adding `actor_anim_action__moonshine_names.xml` / `anim_fragment__moonshine_names.xml` causes KCD2 to abort startup with `"Database system error - tables can't be loaded"`, while brand-new fragment IDs missing from `actor_anim_action.tbl` fail XGenAI lookup (`ev=anim_failed` / `ev=join_failed`). Instead, repurpose unused precompiled `Test_*` fragments in `Animations/Mannequin/ADB/tests_male.adb` (`Test_Party_Standing_Dancing_In` `GUID="66ac6333-e60c-4ad9-9030-1107707d5610"` for `variant_01`, and `Test_HalberdierGuard_Transition` `GUID="15ec5454-31da-4c80-bd0f-7d62015c7657"` for `variant_02` — both have `isOneShot="true"`, `hasAlignProcclip="false"`, identity `init_align0`, and zero references anywhere in `Scripts.pak`/`IPL_GameData.pak`), keeping their exact precompiled GUIDs and upgrading their scopes in `kcd_male_controllerdefs.xml` to `FullBody+FacialExpression+Looking`.
   - **MANDATORY `<Procedural type="PositionAdjustAlignBone">` & seated-NPC `<StanceElement stance="standing">`:** Warhorse's `Party_DancingPlayerWithFemale_{Player,Female}` fragments drive floor trajectories via the `Align` bone track (`<Procedural type="PositionAdjustAlignBone">` with `UseZAxis="true"`, `RotateInAll="false"`, `AlignWOBone="false"`, `ForceAfterBlendIn="true"`). Omitting `PositionAdjustAlignBone` from `tests_male.adb` causes CryEngine's root locator (`startLoc → endLoc`) to drift the male partner ~`3.0 m` away from Henry (`0.69–0.88 m` with `PositionAdjustAlignBone`). Also place `<StanceElement smartObject="" stance="standing" allowAny="false" enabled="true"><WaitAction /></StanceElement>` immediately before `OrderFacePlayer` in `interrupt_teleport.xml` so seated tavern patrons (`SittingIdle` on a SmartObject bench) stand up cleanly before `SetWorldPos` snaps them to `+1.191359 m` in front of Henry, and never let `DanceArm` time out mid-dialogue while `Moonshine.active or Moonshine.InDialog()`.
   - Early-exiting a `<JoinedAnimationAction>` cleanly requires **both** `mn_cancelled` in `sa_land.xml` (so breaking the joined lock doesn't fall through into a solo fallback `<AnimationAction>`) and `mn_releasePlayer` in `interrupt_teleport.xml` (`IgnorePriorityOnPreviousInterrupt="true"` wait-action on `$__player`).

---

## 15. Custom NavMesh Tile Injection (`recast/rdnavmesh_1.{hdr,nav}`)

Proven live on `wl1` in St. Barbara's walled outdoor cathedral yard (`tx = 164..171, ty = 41..49`, where 46 `16 m × 16 m` tiles are omitted from vanilla `Data/Levels/kutnohorsko/recast.pak`):

1. **Runtime rebuild commands are compiled-out stubs in retail `WHGame.dll`:**
   - `wh_ai_RebuildNavmesh` and `wh_ai_RebuildNavmeshFromCache` both point to `ret 0` (`c2 00 00`), `RDTileCache` is absent from retail paks, and there is no `Navigation.*` Lua script bind.
   - However, level paks in `Mods/<modid>/Data/Levels/<level>/*.pak` mount at root `data\levels\<level>\` **after** `recast.pak`, overriding `recast/rdnavmesh_1.hdr` and `recast/rdnavmesh_1.nav` cleanly without touching `level.pak`.
2. **Exact KCD2 `rdnavmesh_1` Binary Format (`C_NavMeshFileSerializer`, Detour v14 `'DNAV'`):**
   - **`recast/rdnavmesh_1.hdr`:** Contiguous little-endian `uint32` records sorted by `(ty, tx)`: `(tx, ty, byteOffsetInNav, layerCount, layerSize_0, ...)` where `tx = floor(worldX / 16)` and `ty = floor(worldY / 16)`.
   - **`recast/rdnavmesh_1.nav`:** 60-byte `RDNavmesh` header (`uint32 totalLayerCount` at byte offset `56`), followed contiguously (zero gap bytes) by Detour tile blobs of exact size `112 + 4 * packedVertCount + 28 * groundPolyCount + 68 * offMeshConCount` (`C_NavMeshFileSerializer` reconstructs runtime `dtLink` arrays and `dtBVNode` trees automatically on tile stream-in):
     - **112-byte `dtMeshHeader` (`<17i11f`):** `(0x444E4156, 14, tx, ty, layer, 0, polyCount, vertCount, packedVertCount, intEdges + 2, max(4, 2 * extEdges + 4), 0, 0, 0, 0, offMeshConCount, groundPolyCount, 1.76, 0.32, 0.32, 0.8, bminX, bminY, bminZ, bmaxX, bmaxY, max(bmaxZ, bminZ + 0.08), 12.5)`.
     - **`4 B × packedVertCount` quantized vertices (`uint32`):** `(qx << 21) | (qy << 10) | qz` where `qx, qy ∈ [0..2047]` (11 bits) and `qz ∈ [0..1023]` (10 bits) normalized over `bmin..bmax` in CryEngine Z-up coordinates.
     - **`28 B × groundPolyCount` polygons (`<6H6HBBBB`):** `uint16 verts[6]` (**clockwise** in XY: `SW → NW → NE → SE`; split non-planar quads with `|z_sw + z_ne - z_nw - z_se| > 0.06 m` into two CW triangles), `uint16 neis[6]` (`0` = wall, `1..polyCount` = 1-indexed neighbor in tile, or portal `0x8000` `+X` / `0x8002` `+Y` / `0x8004` `-X` / `0x8006` `-Y`), `flags_lo = 1`, `vertCount = 3..6`, `area = 0`, `polyType = 1`.
3. **Raycasting & Border Stitching Rules:**
   - Step downward past overhead scaffolding/buttresses (`curTop = hit.z - 0.35` down to terrain) and pick the **lowest** walkable hit (`normal.z >= 0.707`, `1.78 m` headroom, `0.36 m` 8-way shin/chest clearance) so overhead scaffolding planks don't shadow the yard floor below.
   - On adjacent border tiles that already exist in `rdnavmesh_1.nav`, append non-overlapping yard cells as an extra layer (`layer = len(existing_layers)`) while filtering out cells inside existing street polygons so street navmesh is never duplicated.
   - Note: NPCs and Mutt immediately walk/run/route naturally across injected tiles (`<Move>` uses `rdnavmesh_1` directly), whereas climbing runtime-spawned ladders across walls still requires a level-baked `so_ladder` `SmartObjectHolder` (`C_SmartObjectNavigationComponentLadder`).

---

## 16. Automated In-Game E2E Quest Testing (`scripts/run_quest_test.sh`)

Proven live on `wl1` and `wl2` (`tools/quest_test/{plan_compiler.py,quest_agent.lua,win_driver.ps1,wav_transcribe.cpp,judge.py}` + `scripts/run_quest_test.sh`):

1. **Standard Commands (prefer `wl2` for unattended runs so `wl1` stays free; `--story` is enabled by default, pass `--single-scene` for one quest):**
   ```sh
   python3 -m unittest tools/quest_test/test_quest_test.py -v
   scripts/run_quest_test.sh --host wl2 --quest <id-or-name> --record-video
   scripts/run_quest_test.sh --host wl2 --quest <id-or-name> --single-scene --path <alt>
   scripts/run_quest_test.sh --host wl2 --quest <id-or-name> --all-paths
   ```
2. **Proven Engine Quirks & Synchronization Invariants:**
   - **Shipped Lua I/O & 20 Hz closed-loop telemetry:** Retail/GOG KCD2 has `io == nil` and `System.SaveTextFile == nil`, while `System.LoadTextFile` caches contents per filename for the life of the process. Stream 20 Hz Lua → C# telemetry via `System.LogAlways` (`kcd.log` opened with `FileShare.ReadWrite`, scoped by a per-run `runId` token and pre-truncated before launching the desktop driver), and write uniquely named C# → Lua ack files (`%USER%/moonshine/qtest/<unique>.txt`, UTF-8 no BOM).
   - **CryEngine `Script.SetTimer` `userdata` parameter:** `Script.SetTimer(ms, fn)` passes `timerId` (`userdata`) as the first argument to `fn` — never write `function f(n) n = n or 1` on a direct `SetTimer` callback or `string.format("%d", n)` will raise on `userdata`. Always wrap callbacks in a zero-arg `xpcall` helper (`qtTimer`).
   - **Simulated WASD + mouse steering via leashed MNM NavMesh scout:** Spawn an invisible non-perceptible `NPC` scout (`materials/special/nodraw`, `SetViewDistRatio(0)`, `GetActions = {}`) leashed ahead of Henry to drop real MNM NavMesh breadcrumbs while piloting Henry 100% via Win32 `SendInput` (`W`, `LShift`, `MOUSEEVENTF_MOVE`; self-calibrate yaw & pitch `counts/rad` at setup since KCD2 vertical mouse sensitivity can be `0.5×` horizontal). Always pass the real NavMesh `goal` directly to `M.NpcOrder(scout, { pos = goal })` (never slice arbitrary `sp + 220 m` straight-line midpoints inside walled cities, which land off-navmesh in private courtyards/ravines with `ev=move_failed`), never leave `scoutPaused = true` when `#crumbs <= 1` (or cap `reseedCount`), wait `~900 ms` after `System.SpawnEntity` before the scout's first `NpcOrder` (`mrkev` init), and distinguish indoor/steep stairs (`> 34%` grade) from 8%–15% sloped Kuttenberg streets so Henry keeps sprinting outdoors and prunes passed single crumbs at any `effDist`.
   - **Dynamic left/right Skald choice menu, WinRT `<= 1920 px @ 96 DPI` rescaling, `OcrResult.TextAngle` un-rotation, & Gold-Banner single-polarity fallback:** KCD2 dynamically flips `<FaderDialog>` choice menus between the **left half** (left-aligned, when Henry is on the right) and the **right half** (right-aligned, when Henry is on the left) — lock `GroupMenuOptions` to the dominant screen half with horizontal-adjacency gating so gold brocade/embroidery on an NPC's tunic on the opposite half never fuses onto a menu row. WinRT `OcrEngine` has **two** silent coordinate traps: (1) it downscales bitmaps wider than `~3000 px` and reports `BoundingRect` in the downscaled space (`3763 px -> 3000 px`, `1.254×` Y-offset), and (2) when diagonal props/poles in the scene trigger auto-deskew (`OcrResult.TextAngle != null`, e.g. `+2.8°`), it reports `Word.BoundingRect` in the **rotated** frame around `(PixelWidth/2, PixelHeight/2)` (`600 px * sin(2.8°) * 1.96 = 70 px` vertical shift on 4K, pushing Row 2 into Row 1's gold banner!). Always downscale OCR crops to `<= 1920 px @ 96 DPI`, un-rotate word centers by `+TextAngle` (`uX = cx + dx*cos - dy*sin`, `uY = cy + dx*sin + dy*cos`), rescale `X, Y, W, H` back by `1 / ocrScale`, score `%` of gold-parchment pixels (`R >= 180, G >= 160, 65 <= B <= 190, R - B >= 38, G - B >= 24 >= 28%`) across merged rows, and if full-region OCR misses dark-charcoal-on-gold text next to white-on-dark rows (`bestGoldIdx < 0`), scan for a contiguous `>= 160 px` gold parchment band and run single-polarity OCR on that tight strip.
   - **Standing, bench-seated & ground-crouched beggar `Bip01 Head` local space, `SayAside` / `DialogTwin_Dude` vs `DialogTwin_<soul>`, & `ApseMap` Fast Travel:** `ent:GetBonePos("Bip01 Head")` returns **entity-local** coordinates (`z ≈ 0.35–0.55` ground-crouched beggars `useLaying@profession/beggar/beggar`, `0.95` bench-seated, `1.55` standing), NOT world Z (`p.z + 0.90..1.45` overshoots ground-crouched beggars and seated NPCs onto the stone wall behind them — clamp `hb.z - 0.10` down to `0.38`, not `0.82`, and include `0.55` in retry `zOffsets`). Clear nearby bystanders (including Mutt `tvez_vorech`) inside the `0.72 m` raycast cone before pressing `E`, tap `E` before encoding 4K HUD screenshots, and exclude Henry's own `"DialogTwin_Dude"` / `"DialogTwin_" .. me:GetName()` when checking nearby `DialogTwin_*` entities (and `not Moonshine.SelfTalking()`). On `ApseMap`, `UIAction.IsVisible("ApseMap", 0, "map")` stays `true` on HUD instance `0` after close — track `Moonshine.apMapUi.open` instead, wait `2.3 s` for `OnUpdatingChanged` before scrolling `mwheel_down`, and pan via simulated left-mouse click-and-drag (never `A`/`D`, which switches `Apse` menu tabs).
   - **Guarded `NpcStop`, `<ForcedDialog>` voice baking, inbox hook hygiene, & fast-fail hang watchdogs:** `Moonshine.NpcStop(npc)` calls `Moonshine.NpcOrder(npc, { hold = false })` (sending a `mrkev` Priority 255 `switch:teleportRequest`!) — **only** call `NpcStop` when `Moonshine.npcOrders[key] ~= nil`, wait `~550 ms` before `Tap E` / `RequestDialog`, and **never** call `NpcStop` once `Moonshine.InDialog() == true` or call `RequestDialog` when `canTalk == false` (which forces a menu-less `<FaderDialog>` camera lock). Restrict `has_routine_day_spot = true` (`npcdb.cpp`) to churchyard `praying` shrines so light rain (`rain = 0.10`) moving outdoor sweepers under shelter never disables quest offers. Always include `<ForcedDialog>` alongside `<FaderDialog>` and `<Dialog>` in `scripts/bake_voice_pak.py` (and re-verify `dialog/<level>/<chain_root_quest_name>/` `.ogg` paths whenever quests are linked into a chain). Before launching automated runs, purge stale `hook_*.txt` / `turn_*.txt` files across all three `moonshine/` inbox directories and enforce `wh_ui_ShowHud 1` + `cl_fov >= 45` (`wh_ui_ShowHud 0` hides all Skald letterbox bars and choice menus). Enforce fast-fail watchdogs instead of waiting on long timeouts: `3 s` BugSplat kill, `9 s` `Not Responding` window kill, `~13.5 s` (`max(13.5, expectedRefSec + 5.0)`) silent/menu-less dialog abort (skipping `closeDeadline` on early abort), `2 s` wrong-menu exit, `10 s` dark-screen (`luma < 24`) / `16 s` spatial-stall walk recovery, and an `8 s` CryEngine main-thread Lua heartbeat (`14 s` `Escape` unpause, `28 s` frozen main-loop kill).
   - **`AnimDoor` state, FMOD focus-steal audio pauses, DWM SDR video, & uphill `routine_day` elevation:** KCD2 `AnimDoor` entities expose `e.nDirection` (`0` = closed, `±1` = open) and `e.bLocked` rather than `e:IsOpen()`. Because KCD2 uses FMOD Studio (`s_AudioSystemImplementationName = CryAudioImplFmod`), CryAudio's `s_NoFocusVolume = 1` does **not** prevent focus-loss muting: never spawn periodic `powershell.exe -WindowStyle Hidden` scheduled tasks (`MoonshineFocus`) after load (brief `conhost.exe` creation pauses FMOD for `~200 ms`) and never call `ShowWindow(hWnd, SW_RESTORE)` unless `IsIconic(hWnd)` is `true`. On HDR10 displays, ShadowPlay captures raw 10-bit PQ (`SMPTE ST 2084`) swapchains that look gray/washed-out if transcoded without tone-mapping; capture `10 fps` `1280×720` frames directly from DWM's tone-mapped SDR desktop (`CopyFromScreen`) + uninterrupted WASAPI loopback audio (`bt709`, `tv` range). Prune `#crumbs >= 1` (including passed single crumbs) + lead walking NPCs along their velocity vector so Henry never spins backward or walks into backs, and query `System.GetTerrainElevation` before `Moonshine.Ground` so uphill streets never raycast downward into underground Kuttenberg mine shafts (`z ≈ 11 m`).
3. **Parallel Google Cloud (GCE) Ephemeral Spot Fleet (`tools/quest_test/run_fleet.py`)**:
   ```sh
   python3 tools/quest_test/run_fleet.py --dry-run --workers 6 --suite default
   python3 tools/quest_test/run_fleet.py --workers 6 --spot --suite default
   python3 tools/quest_test/run_fleet.py --workers 8 --spot --suite all-canonical
   python3 tools/quest_test/run_fleet.py --cleanup-orphans
   ```
   - **Golden image & persistent template (`charming-opus-506200-t3`, family `kcd2-base`):** Built from stopped persistent template `cloud-tpl` (`Windows Server 2022` + `NVIDIA L4/T4 vWS` GRID driver + `1920×1080` console Autologon via `MoonshineSet1080p` + `Language.OCR~~~en-US~0.0.1.0` + `VB-CABLE` 48 kHz render sink + `MoonshineDeadManSwitch` guest shutdown timer + GOG DRM-free KCD2 `1.5.58` & 4 DLCs + baked `English-part0..1.pak` + `baseline_quest.whs`).
   - **Cold GCE disk hydration & `O(1)` GCS mod-delta fan-out:** Fresh GCE disks lazily hydrate blocks from Cloud Storage during the first `Loading level kutnohorsko`, so `run_quest_test.sh` allows `240 s` before `$autoLoaded` (`75 s` fast-fail once in-world). `run_fleet.py` stages any modified local `.pak` once (`gzip`) to `gs://moonshine-kcd2-charming-opus-506200-t3/qtest-sync/` so all `N` workers pull at 10 Gbps inside Google Cloud, schedules Longest-Processing-Time-first (LPT), falls back across 13 US `nvidia-l4-vws` and 14 `nvidia-tesla-t4-vws` zones on stockout, and deletes all ephemeral `cloud-qtest-*` VMs/disks in `finally:`.

---

## 17. Custom Rigged `.cdf`/`.skin`/`.caf` Ambient Creatures & 1st-Person `male.chr` Hand Poses

Proven live on `wl1` and `wl2` (`mod/assets/pak/Scripts/mods/moonshine_butterflies.lua`, `tools/build_butterfly_anims.py`, `tools/butterfly_textures.py`, `scripts/build_mouthpak.py`):

1. **Headless `bcry` (`io_KCD2_Blender_Toolkit`) + `rc.exe` `.chr`/`.skin` Export Rules:**
   - **Never pass `fix_weights=True` in headless `-b` Blender mode:** `io_KCD2_Blender_Toolkit/utils.py` passes a legacy Blender 3.x viewport override dict (`None` in `-b` mode) to `bpy.ops.object.vertex_group_normalize_all`, raising `TypeError` which `export.py` catches and misreports as `"[Error] BCry: 'Please fix weightless vertices first.'"`. Always normalize vertex weights explicitly in Python (`vertex_group_normalize_all(group_select_mode='ALL', lock_active=False)`) and pass **`fix_weights=False`** to `bpy.ops.bcry.export_to_game`.
   - **Orientation, separated dual-surface wings & per-species vein/fuzz PBR wing shaders:** Orient creature rigs with **`+Y` forward**, `+X` right, `+Z` up, and tarsal/foot tips grounded on `Z = 0` so `SetDirectionVector` and `Ground()` sit flush on surfaces. Model forewings (`z = +6.24 mm`, weighted to `wing_upper`→`wing_upper2`) and hindwings (`z = +5.88 mm`, weighted to `wing_lower`→`wing_lower2`) as physically separate cambered sheets (`0.36 mm` vertical offset) with orthographic millimetre planar UVs (`2048×2048` 2×2 atlas, separate FW/HW strips in `Q(0,1)` dorsal and `Q(1,1)` ventral, `>= 20–40 px` gutter bleed, smooth reflection across costal tuck seams to avoid row-clamp stripes, and multi-scale pull-push RGB dilation seeded strictly from 2px-eroded interior wing pixels (`alpha >= 220`) across **100% of `alpha < 96` and `alpha == 0` pixels** so `Mip 4..8` at `3..15 m` never blend studio-gray `[128,128,128]` or white edge fringes into wing texels), compiled with `rc.exe /preset=AlbedoWithGenericAlpha` + per-species `moonshine_<slug>_ddna.tif` (`/preset=NormalsWithSmoothness`, setting powdery wing `_ddna.a` `Smoothness = 0` so `glossfromnormals=1` never creates sky-cubemap Fresnel sheen). Extract true 1D tubular chitin veins via multi-scale 2D Hessian principal curvature × symmetric flank prominence ($\max(0, \min(L_+, L_-) - L_0)$ on bright cells and $\max(0, L_0 - \max(L_+, L_-))$ on dark/sulphur cells — mathematically zero on pigment step edges so spots/stripes never get double-ring moat artifacts) with polar radial continuation across sensor-clipped black patches, combine with filled scale-pad marking cushions and float32 silky basal hair fibers + powdery Lepidoptera scale nap (`STRENGTH = 18.0` with corrugated inter-venular cell fluting + gentle macro arch). Split `.skin` and `.mtl` into **two submaterials** (**critical Blender trap:** assign `poly.material_index = 1` *after* `bpy.ops.object.join()` and `materials.append(...)` using UV `u > 0.5 and v > 0.5`, because `p.data.materials.clear()` resets all polygon `material_index` values back to `0`!): `SubMtl1` (dorsal wings + body + legs, `Illum`) with `Diffuse="0.28..0.42"` (`"0.52,0.50,0.48"` on nocturnal `garden_tiger`) and **`Specular="0,0,0"`, `Shininess="0"`** (**critical CryEngine `ShadeLib.cfi` trap:** `f90 = saturate(50.0 * Specular.g)`, so even `Specular="0.010,0.010,0.010"` produces `50%` pure-white grazing sky-cubemap Fresnel reflection across horizontal/flapping wings at `2..10 m`!), and **`SubMtl2` (ventral underwings, also matte `Shader="Illum"`, `Specular="0,0,0"`, `Shininess="0"` — NEVER `Shader="Vegetation"` `%LEAVES%SPECULAR_MAP`, NEVER spawn `textures/particles/butterfly_diff.tif` 2D particle swarms, and override `Textures/particles/butterfly_diff.dds` with a transparent `16×16` BC3 DDS so vanilla KCD2's `WH_Particels.other.butterfly` doesn't emit glowing `RGB [255,255,255]` `20 cm` white 2D sprite butterflies across meadows in sun or rain!)** with `Diffuse="0.32..0.46"` (`"0.56"` on `garden_tiger`), shadow-only `IndirectColor="0.56..0.60"`, living-pigment black-toe & chroma restoration (`restore_living_pigment`), and outward horizon vertex normals `(±0.84, +0.46, -0.26)` (`dot(vn, -Z) > 0` so `rc.exe` `QTangent` never flips them back to `(0,0,-1)`). Note that UV mipmap gutters + alpha-test cutout margins reduce visible span (`~0.90 × quadWidth`), so compensate `spanMm` against `male.chr` proportions (`RightHandIndex1..tip ≈ 92.6 mm`).
   - **Runtime `.cdf` + `.caf` playback & shared 5-entity ambient wildlife cap (`Moonshine.ambientMaxEntities`):** Spawn `class = "BasicEntity"` with `object_Model = "...cdf"` (`bPhysicalize = false`), **re-assert `ent:SetScale(scale)` on tick whenever `math.abs(ent:GetScale() - scale) > 0.02`** (CryEngine both ignores `scale = {...}` in `SpawnEntity` and resets `BasicEntity` scale back to `1.0` a frame later when async `.cdf` streaming finishes!), register all custom `.caf` paths (`<Animation name="*" path="Animations/..." />` in `.chrparams`) inside the single `Animations/Animations.img` override (`scripts/build_mouthpak.py` → `Data/moonshine_mouth.pak`), and play clips via `ent:StartAnimation(0, clip, 0, blend, speed, true)`. Register every ambient wildlife entity (butterflies, moths, and future frogs / grass snakes) via **`Moonshine.RegisterAmbientEntity(rec, pp, now)`** (`Moonshine.ambientMaxEntities = 5`, `Moonshine.ambientFadeOutSec = 0.45`): whenever active creatures exceed `5` (or a much closer environmental light/flower needs a slot), `EnforceAmbientEntityLimit` fades out the **furthest** non-protected creature via `ent:CloneMaterial(0)` + `ent:SetMaterialFloat(0, sub, "opacity", alpha)` / `"alpha"` + scale tuck before `BflyRemoveEntity` (`SetOpacity` is `nil` on `BasicEntity` in KCD2!). Always purge all `mn_bfly_*` / `ambientPool` entities in `OnLoad` (`CleanupAllButterflies`) to prevent `.whs` white-box placeholders.
2. **Merged-Mesh Wildflowers (`terrain.pak`), Exact Rotated 3D Bloom Heads (`.cgfm` + `SMergedMeshInstanceCompressed`) & Placed Garden Entities:**
   - KCD2's colorful flowers — **both** pickable Alchemy herbs (`cirsium`, `calendula_officinalis`, `symphytum_officinale`, `matricaria_chamomilla`, `hypericum_perforatum`, `salvia_officinalis`, `papaver_rhoeas`) **and** non-pickable colorful wildflowers, clovers, field crops, heathland, and garden blossoms (`centaurea_cyanus` cornflower, `cichorium_intybus` chicory, `ranunculus` buttercup, `trifolium_pratense`/`white` clover, `wild_flowers_violet`/`white`, `lychnis` campion, `myosotis` forget-me-not, `calluna_vulgaris` purple heather, `rapeseed`/`mustard`, `papaver_white_field`/`somniferum`, `bistorta`, `filipendula_ulmaria`, `ruta_graveolens`, plus `level.pak`/runtime `rosa_a`/`rosa_a_white` rosebushes & `flowerGarden_*_POI` beds; excluding foliage-only/seedhead meshes like `articum_lappa_*` burdock leaves, `urtica_dioica*` nettles, `dispacus_fullonum` dried teasel, `vincetoxicum`, `cucumber_veg_*`, `horseradish_veg`, `purslane`, `cnicus_benedictus`, `mentha`) — do **not** center their blossoms at local `(0, 0, z_max)`: single-stem flowers lean `5–25 cm` off `(0, 0)` while clump `.cgfm`s spread multiple blossoms `35–70 cm` from `(0, 0)`.
   - Extract exact local 3D petal-head coordinates `(bx, by, bz)` from `.cgfm` (`ChunkType_DataStream = 0x1016`, `streamType = 15` `SVF_P3S_C4B_T2S` 16-byte `half3 xyz + half pad + uint8[4] rgba + half2 uv` and `streamType = 5` `uint16` indices) by barycentrically sampling triangles against `plants_grass_merged_diff.dds` / `rosa_diff.dds` (`py = (1 - v) * (H - 1)` in bottom-up image space; require `B >= G * 0.96` on pink/violet petals so `R > G > B` tan grass chaff is rejected).
   - Decode `terrain/merged_meshes_sectors/sector_X_Y_Z_0.dat` 12-byte `SMergedMeshInstanceCompressed` (`0xCAFEBAB6`) records as `<HHHBbbbbB` = `(px_u16, py_u16, pz_u16, scale_u8, qx_s8, qy_s8, qz_s8, qw_s8, pad_u8)` where **`scale = scale_u8 / 64.0`** (proven via `WHGame.dll` `0x180CFACC1` `[0x185665294] == 0` → `.rdata` `0x18409A464 = 0.015625f` and live orthogonal stereo calibration — `sb / 128.0` halves plant height and buries butterflies halfway down stems!, requiring `scale >= 0.52` so full `wild_flowers_*` bouquets are kept while tiny specks are skipped) and `q = normalize(qx, qy, qz, qw)` (`Cry_Quat.h` `Quat_tpl::operator*(Vec3)`), rotating **`(+lx * scale, +ly * scale, lz * 0.885 * scale)`** (accounting for merged-mesh ~11.5% terrain root sink; without `0.885 * lz` butterflies float 6–8 cm above the petals!), computing per-instance spine wind compliance `bendK = min(0.095, 0.076 * ((L_spine * scale) / 0.60)^1.35)` for **every** `.cgfm` with `L_spine > 0.05` (`0x3005` `PVRNUpdateSpines` bends `cichorium_intybus` and `wild_flowers_violet` even when `StatInstGroup.fBending == 0`, while zero-spine `trifolium_*`/`calluna_*`/`rosa_*` stay at `bendK = 0`), and excluding inconspicuous forest-floor florets (`lamiaceae`, `veronica_a`, `pulmonaria`, `ajuga`), cereal fields, and tall grass/reed thickets (`occ_total >= 10`) (`tools/build_butterfly_flowers.py --remote wl2 --game-dir C:\KCD2`). **Critical KCD2 wind & clock rules (`WHGame.dll` `0x39a919c`, `ModificatorVT.cfi` `DecodeBending`):** `System.GetWind()` queries global ToD wind at `(0,0,0)` while KCD2 sets `BreezeGeneration="0"` in `CryPhysics` (`PE_PARTICLE`/`PE_ROPE`/`PE_SOFT` all read `(0,0,0)` — do NOT spawn physics wind-probe entities!), and shaders run on **`System.GetCurrTime()` (`_time` ≈ `510,717 s`)** rather than `System.GetCurrAsyncTime()` (`M.Now()`). Drive `M.BflyBloomSwayOffset` from `M.BflyShaderTime()` using `wScale = 1 / (1 + 0.22 * wmag)` static lean saturation, exact `DecodeBending` frequency `fWaveFreq = 0.40 / (stemH + 1.0) + 0.20` (`sin((_time * fWaveFreq + pos.xy * 0.125) * pi)`, ~`0.34 Hz` — never `2 * pi`), and tight `±3.8 mm` petal-crown oscillation so butterflies gently ride the wind without skating off the petals.
   - **1st-Person Unarmed Hand/Finger Pose & Nocturnal Torch/Lantern Tracking:**
     - `male.chr` arm/hand/finger bones (`RightArm`, `RightForeArm`, `RightHand`, `RightHandIndex1..3`) have their along-bone axis pointing along **local `-X`** (toward child joint = `-X`).
     - Playing a partial-body `.caf` containing only `RightShoulder`..`RightHand*` rotation tracks on **`player:StartAnimation(0, "mn_bfly_hand_loop", 8, 0.35, 1.0, true)`** (layer 8) cleanly raises Henry's real clothed/armored right forearm, curled fingers, and extended index finger into the 1st-person camera view without equipping a weapon or triggering guard hostility.
     - Live KCD2 verification proved `player:GetBonePos("RightHandIndex3")` returns **world-space** coordinates on `player` (`z ≈ pp.z + 1.43 m`, ~9 cm below eye camera `pp.z + 1.52 m`). Always align `player:SetAngles({ x = 0, y = 0, z = atan2(-fwd.x, fwd.y) })` when starting the layer-8 pose (since `RightShoulder` rotates with Henry's torso yaw, which can lag freelook camera yaw while standing still) and lift steep downward flower-gaze (`fwd.z < -0.34`) via `player.actor:PlayerSetViewAngles({ x = -0.22, y = 0, z = yaw })`.
     - **Finger-only diffuse contact shadow & world shadow-cast suppression:** Clear `ENTITY_FLAG_CASTSHADOW` (`ent:SetFlags(ENTITY_FLAG_CASTSHADOW, 2)`) **AND** call 2-arg **`ent:RenderShadow(false, 0)`** (both at `SpawnEntity` and on post-stream ticks) plus set **`MTL_FLAG_NOSHADOW` (`0x20` = `+32`, e.g. `MtlFlags="524464"`)** on all creature `.mtl` submaterials (**CRITICAL `WHGame.dll` `0x37cc5dc` trap:** 1-arg `ent:RenderShadow(false)` leaves `iSlot = -1`, which takes the `orq $0x40000008` branch and **forces `ERF_CASTSHADOWMAPS | ERF_HAS_CASTSHADOWMAPS` ON**, causing giant point-light moth shadows on walls around torches and lanterns! Only 2-arg `ent:RenderShadow(false, 0)` executes `andq $-9` to clear `ERF_CASTSHADOWMAPS`). Note that `Options.bAmbient = true` (`clrDiffuse = {0,0,0}`) only attenuates indirect GI (~20% of outdoor sunlit skin radiance) and mostly darkens the shaded *underside* of the finger. Instead, exclusively while landing/perched on Henry's finger (`M.BflyUpdateFingerShadow`), spawn a localized subtractive deferred point `Light` (`mn_bfly_fshadow_<seq>`, `Options.bAmbient = false`, `Color.clrDiffuse = {0.65, 0.89, 1.00}` preserving warm skin subsurface red scatter, `Color.fDiffuseMultiplier = -0.0044 * strength * sunFactor` scaled to CryEngine's `1/r^2` HDR irradiance at 5 mm, `Radius ≈ 0.048 * sqrt(scale)`, `fAttenuationBulbSize = 0.86 * Radius`) placed `4 mm` back along `-faxis` and **`+5.3 mm` above `fpos`** (between the upward-facing dorsal finger skin `z ≈ fpos.z - 2 mm` where `N·L > 0` and the butterfly's cambered upper wings `z ≈ fpos.z + 6..12 mm` where `N·L <= 0`), re-spawning when `fDiffuseMultiplier` ramps during touchdown/liftoff and removing it immediately in `BflyEndHandMode` / `CleanupAllButterflies`.
     - **KCD2 Environmental Light Sources, Handheld Torches/Lanterns & 3D Obstacle Avoidance (proven live on `wl1`):**
       - **Handheld items:** Drawn player/NPC torches are `class = "Torch"` (`torch_weapon*`) with `bIsBurning == true`, `not e:IsHidden()`, `e.item:GetEntityHoldingInHand()` = holder (`Dude` or NPC), and exact 3D flame world position at **`e:GetSlotWorldPos(e.nParticleSlot)`** (`nParticleSlot == 1`, `~1.89 m` above feet; skip `PlayerHeadLight`, `PlayerAuxTorchLight`, and duplicate `NPCAuxTorchLight`). Custom/NPC handheld lanterns (`MoonshineLantern`, `Lamp`) expose `e.bLit == true` + `GetSlotWorldPos(e.nParticleSlot or e.nLightSlot)`.
       - **All environmental light sources (`Light`, `SwitchableLight`, `AnimLight`, `RuntimePrefabAutoPhase`):** KCD2 wall-mounted torches use `Standard.Light_Torch_Projector*` (`Radius = 8`, **non-unique entity name shared by dozens of wall torches across the map — always refresh live light handles via `System.GetEntity(anchor.ent.id)` first, never `System.GetEntityByName` first!**) paired with `RuntimePrefabAutoPhase` `torch_runtime_prefab[staticlights/torchWall*]` (night-only) plus `Light_glow*[staticlights/torchWall*_24h*]` (24h gatehouses); wall/porch/table/standing sconces use `lampWall*`, `lampHanging*`, `lampTable*`, `lampStanding*`, `lampTavern*`, pine-splint `fatwood_*`, `candle*`/`chandelier*`, `Standard.Light_Fire_*`/`light_forge*`/`light_hot*`, `entranceLight*`, and `window_ambient*`. Check live emission via `e:IsSlotLight(s)` (`slots == []` when Time-of-Day turns a daytime `beauty_dayLight` off at night!), excluding `negativ_light_*` / `*underground*` darkness volumes and tiny `Radius < 0.85` `table_dice*` board helpers.
       - **Rain & daylight moth suppression (`GetRainIntensity() <= 0.005`, `M.BflyIsDark()`):** In KCD2, visible light/moderate rainstorms report `GetRainIntensity()` around `0.02..0.28` (`1.0` only in torrential storms); check `M.BflyWeatherClear()` (`<= 0.005`) in **both** `UpdateButterflies` and `BflyFastTick` (`40 ms`). Likewise, in KCD2 summer Bohemia `17:30..20:30` and `05:30..06:48` still have bright daylight sun (`System.GetSunColor()` `0.07..4.27`, vs `<= 0.007` and `Calendar.IsNightTimeOfDay() == true` during `20:51..05:03` true night darkness): gate **all** moth species (`garden_tiger`, `six_spot_burnet`, `hummingbird_hawkmoth`, `nocturnal = true`) strictly on `M.BflyIsDark()` (never `or (#reachableLights > 0)`, which would spawn moths around daytime hearths/24h torches!) and fade out any active moths in `BflyFastTick` as soon as `not M.BflyIsDark()`.
       - **Outside-in eave/cage anchor probe, roof-hit trap & porch/arcade standing:** In KCD2, a lantern's `Light` entity origin `ep` sits **inside** a `0.09–0.68 m` static `.cgf` collision proxy (`ent_static`, NOT skipped by `L.ent.id`!) and often hangs under a `1.5–4.6 m` roof eave (`M.Indoors(ep) == true`), where `M.Ground(ep.x, ep.y, ...)` hits the **roof above `ep`** (`gz > ep.z` — never lift `fz` unless `gz <= ep.z + 0.05`!), AND when Henry walks within `2–4 m` of a wall sconce or covered Kuttenberg arcade, `M.Indoors(pp)` ALSO flips `true` under the roof eave! Gate outdoor creature cleanup on `M.BflyPlayerNearOpenAir(pp, me)` (`not M.BflyPointIndoors(pp)` or unobstructed chest-height ray to open sky within `4.6 m`, also verifying `cls == "lamp"` has `IsSlotLight(s) == true` so unlit belt `lamp_tool*` items are ignored), and probe **outside-in** from open sky (`not M.BflyPointIndoors(probe)` at `r = 1.8..4.6 m`) toward `ep`: if `dHitToEp <= 0.70 m` (lantern cage / exterior sconce, vs `>= 0.78..3.98 m` for indoor room lights behind `>= 0.75 m` house walls), place the orbit anchor `~0.46 m` back toward `probe` outside the cage/wall so `BflyCanReachTarget` and per-tick `M.BflySafeStepMove` tangential wall-sliding never snag on the lantern housing or clip through walls/fences/roofs.

---

## 18. Reusable Quest Audit & Resolution Primitives (`emit.cpp`, `npcdb.cpp`)

Standardized quest mechanics added during the 86-quest narrative, bio, and mechanics audit:

1. **Custom Food Buff & Nourishment Clamp (`WatchPieBuff`, `item__moonshine_names_food.xml` + `buff__moonshine_names.xml`)**:
   - Declare edible `<Food>` items (`moonshine_matilda_pie` `e4a7c219-8b3d-5f61-9c42-7d1e3a9b5c08`) linked via `buff_id` to a custom `<buff>` (`moonshine_names_matilda_pie` `c791e342-5a8b-5d14-9e27-4b6f8a1c3d09`).
   - In Lua (`WatchPieBuff`), clamp `player.soul:GetState("exhaust")` / `"nutrition"` into `[95, 100]` (`SetState("nutrition", math.min(100, math.max(95, cur)))`) while `HasBuff(pieBuffId)` holds so eating rich food fills Henry without triggering the `Overeating` debuff (`> 100`).
2. **Space-Separated Multi-Item `PayReward` (`reward_class` + `reward_count`)**:
   - `reward_class` and `reward_count` support space-separated lists of item GUIDs and counts (`PayReward` splits both on whitespace, defaulting trailing counts to `1`) so a quest turn-in can award mixed bundles (e.g. pie + potions or multiple material stacks) alongside groschen.
3. **Giver Outfit & Weapon Stripping (`dress_giver`, `strip_weapons_giver`, `strip_weapons_target`)**:
   - `WatchDress` supports `dress_giver` (parallel to `dress_target`) and `strip_weapons_giver` / `strip_weapons_target` (`StripNpcWeapons`), removing melee/ranged weapons from clerical, scholarly, or beggar cast members whose vanilla preset carries arms inconsistent with their role.
4. **Vanilla-Named NPC Free-Roam Prompts (`AddConversationAction` Guard Order)**:
   - Vanilla-named NPCs (such as Emmeram `kkut_jimram`) have `namedSouls[soul] == nil`. Any free-roam interaction action on a vanilla-named quest NPC (such as the 30-day daily meat handout `@ui_mn_claim_butcher_meat` on `5b3ad4bccce6`) **must** be registered *before* the `if namedSouls[name] == nil then return end` early return in `AddConversationAction`.
5. **Third-Party Resolution (`q_<id>_alt.xml`), Reverse Hush-Bribes, & Failed-Check Fallbacks (`unresolved`)**:
   - **Third-party resolution (`alt_soul` + `alt_*` lines):** Emits `q_<id>_alt.xml` (`QuestAltPaid`) and unlocks `told_alt` -> `told_alt_reply` (`how = "alt"`) at the giver (e.g. paying gravedigger Joerg to bury a pauper's kin in *The Landlord of the Dead*).
   - **Failed-check honest turn-in (`unresolved` / `unresolved_reply` / `log_completed_unresolved`):** Emits `report_unresolved` on `giver.xml` whenever `QuestChecked` recorded a failed holder skill check (`checked = true, handed = false`) and no resolution succeeded, preventing soft-locks when Henry refuses to lie. Include `"unresolved"` in `untrue_how()` (`app/src/quest.cpp`) when downstream scenes distinguish resolved from unresolved outcomes.
   - **Epistemic clue gating Across Multi-Scene Chains (`app/src/scripted.cpp`):** When a dialogue item carries a `clue_quest`, require `cf.done` outside `live_clue` so Henry never cites uncompleted upstream clues.
6. **Base-Game-Style Succinct `<UiPrompt>` Separation (`ui_<StringName>`, `apply_ui_prompts_to_xml`)**:
   - Shipped KCD2 `<UiPrompt>` menu choices average **`~24` chars** (`2–6` words summarizing intent) while Henry's `<Response>` speaks the full sentence (`~51.5` chars).
   - **Never overwrite Henry's `<Response><Text StringName="<K>">` localization row with short prompt copy** — doing so truncates his bottom spoken subtitle and breaks `_audio_cache_meta.json` text verification against baked `.ogg` clips.
   - Instead, store quest menu summaries as `ui:<rel_key>` in `npc_quest_lines` (exported via `refined.py`, `tools/quest_audit/generate_quest_ui_prompts.py`) and pre-generated QA / shared prompts in `npc_ui_prompt(string_key, prompt_text)` (`tools/quest_audit/generate_qa_ui_prompts.py`). `read_ui_prompts` (`mod/src/npcdb.cpp`) and `apply_ui_prompts_to_xml` (`mod/src/emit.cpp`) rewrite `<UiPrompt>` to `StringName="ui_<K>"` in `Localization/text__moonshine_names.xml` while leaving `<Response>` `StringName`s and all baked audio untouched.

