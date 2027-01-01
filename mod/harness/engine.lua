-- The engine, as far as the emitted Lua can tell. A stub of every global the mod
-- touches (mods/kcd2/README.md is the record of what each one really does), a fake
-- clock that Script.SetTimer runs on, a saved game the player's OnSave/OnLoad carry
-- the store through under the 65,536-byte rule, a dialogue loop that Autoselects the
-- sequence whose gvar matches as talk.xml does, and a kcd.log writer. Nothing here
-- pretends to be the engine's own behaviour -- whether the graph takes a token,
-- whether the menu draws -- that stays the Windows laptop's. What it gives is a place the real
-- emitted Lua can run, on the Mac, in milliseconds.
--
--   local Engine = dofile("mod/harness/engine.lua")
--   Engine.boot("path/to/moonshine_names.lua", { log = "kcd.log", root = DIR, user = DIR })
--   local npc = Engine.soul("kkut_additive_man_47")
--   Engine.begin(npc)            -- the player pressed the mod's prompt
--   Engine.advance(400)          -- the pump ticks, the beats play, timers fire
--
-- Lua 5.1 (LuaJIT): the engine's dialect. No 5.2+ forms here or in the mod.

local Engine = {}

-- ---------------------------------------------------------------------------
-- The clock. Milliseconds since boot; nothing moves unless advance() is called.
Engine.now = 0
Engine.timers = {}
Engine.timerSeq = 0
-- World seconds (Calendar.GetWorldTime) run at worldRate per real second from
-- worldBase; the default puts the first conversation in a drizzly late afternoon,
-- as scripts/fake_game.py does.
Engine.worldBase = 1000000
Engine.worldRate = 1
Engine.hour = 16.7823
Engine.rain = 0.24

function Engine.seconds() return Engine.now / 1000 end
function Engine.worldTime() return Engine.worldBase + Engine.seconds() * Engine.worldRate end

local function stamp()
    local s = math.floor(Engine.seconds())
    return string.format("<%02d:%02d:%02d>", 12 + math.floor(s / 3600) % 12, math.floor(s / 60) % 60, s % 60)
end

-- Advance the clock by ms, firing every timer that comes due in order. A timer
-- that arms another inside the window is honoured within the same call.
function Engine.advance(ms)
    local stop = Engine.now + ms
    while true do
        local next_, at = nil, nil
        for i, t in ipairs(Engine.timers) do
            if t.at <= stop and (at == nil or t.at < at or (t.at == at and t.seq < Engine.timers[next_].seq)) then
                next_, at = i, t.at
            end
        end
        if next_ == nil then break end
        local t = table.remove(Engine.timers, next_)
        Engine.now = math.max(Engine.now, t.at)
        local ok, err = pcall(t.fn)
        if not ok then Engine.log("[harness] timer raised " .. tostring(err)) end
    end
    Engine.now = stop
end

function Engine.setTimer(ms, fn)
    Engine.timerSeq = Engine.timerSeq + 1
    Engine.timers[#Engine.timers + 1] = { at = Engine.now + ms, fn = fn, seq = Engine.timerSeq }
end

-- ---------------------------------------------------------------------------
-- The log. Every System.LogAlways line goes to the file (what the app follows) and
-- is kept in memory for the cases to search.
Engine.logPath = nil
Engine.logFile = nil
Engine.lines = {}
Engine.echo = false

function Engine.log(text)
    local line = stamp() .. " " .. text
    Engine.lines[#Engine.lines + 1] = line
    if Engine.logFile then Engine.logFile:write(line, "\n"); Engine.logFile:flush() end
    if Engine.echo then io.stderr:write(line, "\n") end
end

-- The lines since a mark, or all of them; `find` is the first containing a plain
-- substring, `count` how many do.
function Engine.mark() return #Engine.lines end
function Engine.find(needle, since)
    for i = (since or 0) + 1, #Engine.lines do
        if string.find(Engine.lines[i], needle, 1, true) then return Engine.lines[i], i end
    end
    return nil
end
function Engine.count(needle, since)
    local n = 0
    for i = (since or 0) + 1, #Engine.lines do
        if string.find(Engine.lines[i], needle, 1, true) then n = n + 1 end
    end
    return n
end

-- ---------------------------------------------------------------------------
-- Globals the dialogue graph reads (gvar) and the mod writes.
Engine.globals = {}
function Engine.gvar(name) return Engine.globals[name] or 0 end

-- ---------------------------------------------------------------------------
-- Files. System.LoadTextFile resolves "%USER%/..." against `user` and anything else
-- against `root`, the two trees the app writes its turn files into. With neither
-- set, `Engine.files[path]` is read instead, for cases that need no disk.
Engine.root = nil
Engine.user = nil
Engine.files = {}
-- The app's heartbeat, alive_<bucket>.txt beside the turn files: readable unless a case
-- says otherwise, since nearly every case is a conversation the app is answering.
Engine.appUp = true
-- What System.AddCCommand registered, by name; kept across resets, since the mod registers
-- once at load. Engine.console plays a line typed at the game's console: the engine's
-- substitution of %% with the words after the name, each quoted and comma-separated.
Engine.commands = {}
function Engine.console(line)
    local words = {}
    for w in string.gmatch(line, "%S+") do words[#words + 1] = w end
    local cmd = Engine.commands[words[1]]
    if cmd == nil then
        Engine.log("[Warning] Unknown command: " .. tostring(words[1]))
        return false
    end
    local quoted = {}
    for i = 2, #words do quoted[#quoted + 1] = string.format("%q", words[i]) end
    local body = string.gsub(cmd.body, "%%%%", function() return table.concat(quoted, ",") end)
    local chunk = assert(loadstring(body, "console"))
    return chunk()
end

local function readFile(path)
    local f = io.open(path, "rb")
    if f == nil then return nil end
    local got = f:read("*a")
    f:close()
    return got
end

function Engine.loadTextFile(path)
    if Engine.files[path] ~= nil then return Engine.files[path] end
    if string.find(path, "alive_%d+%.txt$") then
        if Engine.appUp then return "alive" end
        return nil
    end
    if Engine.root == nil and Engine.user == nil then return nil end
    local real
    if string.sub(path, 1, 7) == "%USER%/" then
        if Engine.user == nil then return nil end
        real = Engine.user .. "/" .. string.sub(path, 8)
    else
        if Engine.root == nil then return nil end
        real = Engine.root .. "/" .. path
    end
    return readFile(real)
end

-- ---------------------------------------------------------------------------
-- Entities. A soul is a table with the handful of components the mod reaches for:
-- soul (stats, metaroles, perks), actor (alive, talkable), inventory (counts by
-- class), human (dialog state), and a position.
Engine.entities = {}
Engine.entitySeq = 100
Engine.clipLengths = {}
Engine.inventories = {}
Engine.ground = {}

local Inventory = {}
Inventory.__index = Inventory

-- Items are rows, the way the game keeps them (health_probe.lua, 6 Oct 2026): one row per
-- class and health, with an amount, and a wuid each. The harness's wuid is the row itself
-- ({ class, inv, health, amount }), which is also what PlaceItem below takes out by.
-- GetCountOfClass sums the rows; CreateItem stacks onto a row of the same class and health
-- (health on 0..1, anything above clamped to 1, as the engine does); the by-class takers
-- (DeleteItemOfClass, MoveItemOfClass) go for the worst row first, as measured.
function Inventory.new(owner)
    Engine.entitySeq = Engine.entitySeq + 1
    local inv = setmetatable({ id = Engine.entitySeq, owner = owner, rows = {} }, Inventory)
    Engine.inventories[inv.id] = inv
    return inv
end
function Inventory:GetId() return self.id end
function Inventory:GetCountOfClass(class)
    local n = 0
    for _, r in ipairs(self.rows) do if r.class == class then n = n + r.amount end end
    return n
end
function Inventory:CreateItem(class, health, amount)
    -- The engine refuses a class it does not know and a class marked IsQuestItem; the
    -- harness knows every class, since what it checks is the mod's bookkeeping.
    if type(class) ~= "string" or class == "" then error("CreateItem: bad class") end
    health = math.max(0, math.min(1, tonumber(health) or 1))
    for _, r in ipairs(self.rows) do
        if r.class == class and r.health == health then r.amount = r.amount + (amount or 1); return true end
    end
    self.rows[#self.rows + 1] = { class = class, inv = self.id, health = health, amount = amount or 1 }
    return true
end
-- Rows of a class, worst first: the order the engine's by-class takers draw from.
function Inventory:worstFirst(class)
    local out = {}
    for _, r in ipairs(self.rows) do if r.class == class then out[#out + 1] = r end end
    table.sort(out, function(a, b) return a.health < b.health end)
    return out
end
function Inventory:dropEmpty()
    for i = #self.rows, 1, -1 do if self.rows[i].amount <= 0 then table.remove(self.rows, i) end end
end
function Inventory:DeleteItemOfClass(class, n)
    local left = n or 1
    for _, r in ipairs(self:worstFirst(class)) do
        local take = math.min(r.amount, left)
        r.amount = r.amount - take
        left = left - take
        if left <= 0 then break end
    end
    self:dropEmpty()
    return (n or 1) - left
end
function Inventory:MoveItemOfClass(toId, class, n, _)
    local to = Engine.inventories[toId]
    if to == nil then error("MoveItemOfClass: no inventory " .. tostring(toId)) end
    local left = n or 1
    for _, r in ipairs(self:worstFirst(class)) do
        local take = math.min(r.amount, left)
        r.amount = r.amount - take
        if take > 0 then to:CreateItem(class, r.health, take) end
        left = left - take
        if left <= 0 then break end
    end
    self:dropEmpty()
    return (n or 1) - left
end
function Inventory:AddItem() error("AddItem raises from mod Lua") end
function Inventory:DeleteItem() return nil end   -- measured: answers nil and removes nothing
-- A wuid for one item of the class, when there is one.
function Inventory:FindItem(class)
    for _, r in ipairs(self.rows) do if r.class == class and r.amount > 0 then return r end end
    return nil
end
-- The game's GetMoney reads in groschen with a decimal (6380.7 for 63807 pieces).
function Inventory:GetMoney()
    return self:GetCountOfClass(Engine.moneyClass) / 10
end
function Inventory:GetInventoryTable()
    local out = {}
    for _, r in ipairs(self.rows) do out[#out + 1] = r end
    return out
end
-- ItemManager.GetItem's table for a wuid, and RemoveItem's whole-row removal.
function Engine.itemOf(wuid)
    if type(wuid) ~= "table" or wuid.inv == nil then return nil end
    local inv = Engine.inventories[wuid.inv]
    if inv == nil then return nil end
    for _, r in ipairs(inv.rows) do
        if r == wuid then return { health = r.health, amount = r.amount, id = r, class = r.class, entity = 0 } end
    end
    return nil
end
function Engine.removeItem(wuid)
    if type(wuid) ~= "table" or wuid.inv == nil then return nil end
    local inv = Engine.inventories[wuid.inv]
    if inv == nil then return nil end
    for i, r in ipairs(inv.rows) do if r == wuid then table.remove(inv.rows, i); break end end
    return nil
end

local function soulComponent(e)
    local soul = {
        metaroles = {}, perks = {}, stats = { rch = 0.5, bld = 0, drt = 0.02, dru = 0, bad = 0, sml = 0 },
        states = { health = 100 }, contexts = {},
    }
    function soul:GetMetaRoles() local out = {}; for k in pairs(self.metaroles) do out[#out + 1] = k end; table.sort(out); return out end
    function soul:AddMetaRoleByName(name) self.metaroles[name] = true; return true end
    function soul:GetDerivedStat(name) return self.stats[name] end
    function soul:GetState(name) return self.states[name] end
    function soul:SetState(name, val) self.states[name] = val end
    function soul:HasScriptContext(name) return self.contexts[name] == true end
    function soul:HasPerk(id) return self.perks[id] == true end
    function soul:GetId() return e.id end
    -- The soul's ui name key (char_26_uiName on Henry, char_BOHUTA_uiName on Godwin, a
    -- mod's own key on a renamed soul); nil until a case or makePlayer says.
    function soul:GetNameStringId() return self.nameKey end
    -- Stats by the game's names (speech, str...), 1 unless a case or the host says.
    soul.statLevels = {}
    function soul:GetStatLevel(name) return self.statLevels[name] or 1 end
    -- Skills by the game's names (scholarship, speech...), 1 unless a case says.
    soul.skills = {}
    soul.skillXP = {}
    function soul:GetSkillLevel(name) return self.skills[name] or 1 end
    function soul:AddSkillXP(name, xp) self.skillXP[name] = (self.skillXP[name] or 0) + (xp or 0); return true end
    function soul:IsInCombatDanger() return Engine.combatDanger == true end
    function soul:IsInCombatMode() return Engine.combatMode == true end
    function soul:IsInTenseCircumstance() return Engine.tense == true end
    function soul:IsPotentialStealth() return Engine.stealth == true or Engine.crouching == true end
    function soul:IsInAir() return Engine.inAir == true end
    function soul:GetSocialClass() return { Id = 1, Name = "townsman" } end
    -- The game's DealDamage(stamina, health, attackerId, suppressHitreaction): any health
    -- dealt kills, as a case wants (the duel's blow); what was dealt is kept on the entity.
    function soul:DealDamage(stamina, health, attackerId, suppress)
        e.dealt = { stamina = stamina, health = health, attacker = attackerId, suppress = suppress }
        if (health or stamina or 1) > 0 then e.alive = false end
    end
    function soul:GetRelationship()
        if self.relationship ~= nil then return self.relationship end
        return 0.5
    end
    -- Buffs by guid, as the game keeps them: AddBuff returns an instance the caller may
    -- hand back to RemoveBuff; RemoveAllBuffsByGuid clears every instance of one.
    soul.buffs = {}
    function soul:AddBuff(guid) self.buffs[#self.buffs + 1] = guid; return #self.buffs end
    function soul:RemoveBuff(inst) self.buffs[inst] = false end
    function soul:RemoveAllBuffsByGuid(guid) for i, g in ipairs(self.buffs) do if g == guid then self.buffs[i] = false end end end
    function soul:HasBuff(guid) for _, g in ipairs(self.buffs) do if g == guid then return true end end; return false end
    return soul
end

local function actorComponent(e)
    local actor = {}
    function actor:IsDead() return not e.alive end
    function actor:IsUnconscious() return e.down == true end
    -- The sword put in a made man's hands (the duel's weapon preset), remembered.
    function actor:EquipWeaponPreset(preset) e.preset = preset end
    function actor:CanInteractWith() return true end
    function actor:GetCurrentAnimationState() return e.anim end
    -- The player's view turned (SpawnPoint.lua's way; the mod's FaceFrom): the angles kept
    -- for a case to read, e.view.z the yaw about z, zero north and positive to the west.
    function actor:PlayerSetViewAngles(a) e.view = { x = a.x, y = a.y, z = a.z } end
    -- The game's bind puts an inventory row on the body; here it is remembered, so a
    -- case can ask what a beggar wears (host "worn").
    function actor:EquipInventoryItem(wuid)
        if type(wuid) ~= "table" or wuid.class == nil then error("EquipInventoryItem: bad wuid") end
        e.worn = e.worn or {}
        e.worn[#e.worn + 1] = wuid.class
        return nil
    end
    -- The game's own Talk: true while some quest's holder menu is enterable on this
    -- soul (Active and not handed, and our talking global down), as the engine
    -- decides it from the holder XML's entry condition.
    function actor:CanTalk() return Engine.holderMenuOpen(e.name) end
    function actor:RequestDialog(userId, role, a, b, c) return Engine.requestDialog(e) end
    function actor:CanFollow(id) return Engine.canFollow == true end
    function actor:StartFollow(id)
        if id == 0 or id == nil then e.followingId = nil; return true end
        e.followingId = id
        return true
    end
    function actor:IsFollowing(id)
        if id ~= nil then return e.followingId == id end
        return e.followingId ~= nil
    end
    -- Dirt and blood on everything worn, <-1..1> deltas as the game's AddDirt/AddBlood take.
    e.dirt, e.blood = 0, 0
    function actor:AddDirt(d) e.dirt = math.max(0, math.min(1, e.dirt + d)) end
    function actor:AddBlood(d) e.blood = math.max(0, math.min(1, e.blood + d)) end
    -- A clothing preset put on the soul (the game's bind takes the preset guid); remembered
    -- by guid, in order, for a case to read (emit.cpp, WatchDress).
    e.presets = {}
    function actor:EquipClothingPreset(guid)
        if type(guid) ~= "string" or guid == "" then error("EquipClothingPreset: bad guid") end
        e.presets[#e.presets + 1] = guid
        return true
    end
    -- The game's item selection (TriggerBase.lua's "use an item here"): opens a list of the
    -- player's rows the filter admits, and the entity whose id was given gets
    -- OnInventoryItemUsed(wuid) on a pick and OnInventoryClosed() as the list goes (after
    -- the pick, or on Esc with none). Here the list is remembered on Engine.picker, and a
    -- case picks with Engine.pickItem(class) or walks out with Engine.closePicker().
    function actor:OpenItemSelectionFilter(id, filter)
        if type(filter) ~= "string" or filter == "" then error("OpenItemSelectionFilter: bad filter") end
        local to
        for _, other in pairs(Engine.entities) do if other.id == id then to = other end end
        if to == nil then error("OpenItemSelectionFilter: no entity " .. tostring(id)) end
        Engine.picker = { entity = to, filter = filter, over = e }
        return true
    end
    return actor
end

function Engine.soul(name, opts)
    opts = opts or {}
    local e = Engine.entities[name]
    if e ~= nil then return e end
    Engine.entitySeq = Engine.entitySeq + 1
    e = { name = name, id = Engine.entitySeq, class = opts.class, alive = true, down = false, anim = opts.anim or "",
          pos = opts.pos or { x = 0, y = 0, z = 0 } }
    e.this = { id = "wuid:" .. tostring(name) .. ":" .. tostring(e.id) }
    e.soul = soulComponent(e)
    e.actor = actorComponent(e)
    e.inventory = Inventory.new(e)
    -- An NPC's human: the weapon drawn or put away (the duel's made men), remembered.
    e.human = {}
    function e.human:DrawWeapon() e.drawn = true end
    function e.human:HolsterWeapon() e.drawn = false end
    function e.human:IsWeaponDrawn() return e.drawn == true end
    function e:GetName() return self.name end
    -- A Stash's inventory id (behaviors.md §6.3): the same inventory every entity here has.
    function e:GetInventoryToOpen() return self.inventory:GetId() end
    function e:GetWorldPos() return { x = self.pos.x, y = self.pos.y, z = self.pos.z } end
    function e:SetWorldPos(p) self.pos = { x = p.x, y = p.y, z = p.z } end
    -- The way the entity faces, a unit vector (+y until a case turns it: e.dir).
    e.dir = opts.dir or { x = 0, y = 1, z = 0 }
    function e:GetDirectionVector() return { x = self.dir.x, y = self.dir.y, z = self.dir.z } end
    function e:SetDirectionVector(d) self.dir = { x = d.x, y = d.y, z = d.z or 0 } end
    -- Turned about z (the mod's FollowFace): zero is north (+y), positive to the west.
    function e:SetAngles(a)
        self.angles = { x = a.x or 0, y = a.y or 0, z = a.z or 0 }
        local cp = math.cos(a.x or 0)
        self.dir = { x = -math.sin(a.z or 0) * cp, y = math.cos(a.z or 0) * cp, z = math.sin(a.x or 0) }
    end
    function e:GetAngles() return self.angles or { x = 0, y = 0, z = 0 } end
    function e:Hide(h) self.hidden = (h == 1 or h == true) end
    function e:IsHidden() return self.hidden == true end
    function e:SetMaterial(mat) self.material = mat end
    e.scale = 1
    function e:SetScale(s) self.scale = s end
    function e:GetScale() return self.scale end
    function e:SetViewDistRatio(r) self.viewDistRatio = r end
    function e:HideAttachmentMaster(slot, hide) self.masterHidden = { slot = slot, hide = hide } end
    function e:HideAllAttachments(slot, hide, hideShadow) self.attachmentsHidden = { slot = slot, hide = hide, hideShadow = hideShadow } end
    e.drawSlotCalls = {}
    function e:DrawSlot(slot, on) self.drawSlotCalls[#self.drawSlotCalls + 1] = { slot = slot, on = on } end
    function e:GetBonePos(bone)
        local b = self.bones and self.bones[bone]
        if b == nil then return nil end
        return { x = self.pos.x + b.x, y = self.pos.y + b.y, z = self.pos.z + b.z }
    end
    function e:AwakePhysics(a) self.awake = a end
    function e:AddImpulse(part, pos, dir, mag, mode)
        self.impulses = self.impulses or {}
        self.impulses[#self.impulses + 1] = { part = part, pos = pos, dir = dir, mag = mag, mode = mode }
    end
    -- Sounds played on the entity, by ATL trigger name in the order they were asked for
    -- (Sound.GetAudioTriggerID hands the name back as the id, below).
    e.sounds = {}
    function e:GetDefaultAuxAudioProxyID() return 1 end
    function e:ExecuteAudioTrigger(id, _) self.sounds[#self.sounds + 1] = id end
    function e:SetTimer(id, ms) Engine.setTimer(ms, function() if Player.OnTimer then Player.OnTimer(self, id, ms) end end) end
    -- Clips the animation set knows and their lengths (Engine.clipLengths); the mod's
    -- own shape clips load only where a case says they do.
    function e:GetAnimationLength(slot, clip) return Engine.clipLengths[clip] or 0 end
    -- Clips started and layers stopped, in order, for the mouth cases (emit.cpp, LipApply).
    e.anims = {}
    e.stops = {}
    function e:StartAnimation(slot, clip, layer, blend, speed, loop)
        self.anims[#self.anims + 1] = { clip = clip, layer = layer, blend = blend, speed = speed, at = Engine.now }
        return true
    end
    function e:StopAnimation(slot, layer) self.stops[#self.stops + 1] = layer end
    -- The frame a borrowed shape is held at and the speed it is slowed to (emit.cpp,
    -- LipMouthTick), kept on the clip last started.
    function e:SetAnimationTime(slot, layer, at)
        local last = self.anims[#self.anims]
        if last ~= nil and last.layer == layer then last.held = at end
    end
    function e:SetAnimationSpeed(slot, layer, speed)
        local last = self.anims[#self.anims]
        if last ~= nil and last.layer == layer then last.speedSet = speed end
    end
    Engine.entities[name] = e
    return e
end

-- A thing in the world with nobody in it (a placed item): a position, a class, a scale,
-- and no soul or actor -- what the mod tells it from a soul by.
function Engine.item(name, pos)
    Engine.entitySeq = Engine.entitySeq + 1
    local e = { name = name, id = Engine.entitySeq, class = "PickableItem", scale = 1,
                pos = { x = pos.x, y = pos.y, z = pos.z }, angles = { x = 0, y = 0, z = 0 },
                physType = nil, physParams = {}, awake = 1, interactiveCollisionCalls = 0 }
    function e:GetName() return self.name end
    function e:GetWorldPos() return { x = self.pos.x, y = self.pos.y, z = self.pos.z } end
    function e:SetWorldPos(p) self.pos = { x = p.x, y = p.y, z = p.z } end
    function e:GetAngles() return { x = self.angles.x, y = self.angles.y, z = self.angles.z } end
    function e:SetAngles(a) self.angles = { x = a.x, y = a.y, z = a.z } end
    function e:SetScale(s) self.scale = s end
    function e:GetScale() return self.scale end
    function e:Physicalize(slot, ptype, params) self.physType = ptype; self.physParams.physicalize = params end
    function e:SetPhysicParams(kind, params) self.physParams[kind] = params end
    function e:AwakePhysics(a) self.awake = a end
    function e:SetInteractiveCollisionType() self.interactiveCollisionCalls = self.interactiveCollisionCalls + 1 end
    Engine.entities[name] = e
    return e
end

-- Everything within r of a point, the engine's System.GetEntitiesInSphere.
function Engine.entitiesInSphere(pos, r)
    local out = {}
    for _, e in pairs(Engine.entities) do
        local p = e.pos
        if p ~= nil then
            local d = math.sqrt((p.x - pos.x) ^ 2 + (p.y - pos.y) ^ 2 + (p.z - pos.z) ^ 2)
            if d <= r then out[#out + 1] = e end
        end
    end
    return out
end

function Engine.dog(name, opts)
    opts = opts or {}
    local d = Engine.soul(name or "tvez_vorech", { class = "Dog", pos = opts.pos or { x = 0, y = 2.0, z = 0 } })
    d.canBondNow = (opts.canBondNow ~= false)
    d.bondCalls = 0
    d.dog = {
        IsBondable = function(_, who) return opts.bondable ~= false and who == player end,
        CanBondNow = function(_) return d.canBondNow == true end,
        Bond = function(_, targetId)
            d.bondCalls = d.bondCalls + 1
            d.lastBondTarget = targetId
            if d.bondConsumes ~= false then d.canBondNow = false end
        end,
    }
    d.bones = opts.bones or {
        Jaw = { x = 0, y = 0.30, z = 0.42 },
        JawEnd = { x = 0, y = 0.42, z = 0.41 },
    }
    if opts.playerDog ~= false then
        Engine.links = Engine.links or {}
        Engine.links[d.this.id] = { isPlayerDog = { "link_player_dog" } }
    end
    return d
end

-- ---------------------------------------------------------------------------
-- The player. One entity with a human component the dialogue state lives on.
function Engine.makePlayer()
    local p = Engine.soul("dude", { pos = { x = 0, y = 0, z = 0 } })
    p.soul.nameKey = "char_26_uiName" -- Henry's, as the skald_character table has it
    p.human = {}
    function p.human:IsInDialog() return Engine.dialog.open end
    function p.human:DrawWeapon() p.drawn = true end
    function p.human:HolsterWeapon() p.drawn = false end
    function p.human:IsWeaponDrawn() return p.drawn == true end
    function p.human:IsCrouching() return Engine.crouching == true end
    function p.human:InterruptDialogs() Engine.closeDialog("interrupted") end
    function p.human:Dismount() Engine.mounted = false end
    function p.human:IsMounted() return Engine.mounted == true end
    function p.human:IsSitting() return Engine.sitting == true end
    function p.human:IsLaying() return Engine.laying == true end
    function p.human:IsOnLadder() return Engine.onLadder == true end
    -- The interactor's action hints (SinglePlayer:OnChatUsableMessage hands the game's
    -- own this way): the last list handed over stands, as a case can read in
    -- Engine.luaActions.
    p.player = {}
    function p.player:AddLuaActions(actions) Engine.luaActions = actions end
    -- The thing put down on the ground at a spot entity (a leave's, a return's, a find's
    -- keepsake): out of the pocket and onto Engine.ground by class, where a case can find it.
    function p.human:PlaceItem(wuid, spotId, _)
        if type(wuid) ~= "table" then error("PlaceItem: no such item") end
        Engine.inventories[wuid.inv]:DeleteItemOfClass(wuid.class, 1)
        Engine.ground[#Engine.ground + 1] = { class = wuid.class, spot = spotId }
        -- And the item's own entity in the world at the spot (what GetEntitiesInSphere
        -- finds there besides the spot), with the engine's scale on it.
        local at = nil
        for _, e in pairs(Engine.entities) do if e.id == spotId then at = e end end
        if at ~= nil then
            local item = Engine.item("placed_" .. wuid.class .. "_" .. #Engine.ground, at.pos)
            item.itemClass = wuid.class
            Engine.ground[#Engine.ground].entity = item
        end
    end
    p.inventory:CreateItem(Engine.moneyClass, 100, 63807) -- 6380.7 groschen, the Windows laptop's purse
    return p
end

Engine.moneyClass = "5ba5b5c1-money-0000-0000-000000000000"

-- ---------------------------------------------------------------------------
-- The dialogue loop, as talk.xml autoselects it. While the talking global is up a
-- beat boundary picks: the quest beat whose code is armed (fires its port, exit
-- script QuestBeat), else the menu when the face code is the choose code (presented
-- and waited on until pick()), else a face beat (exit script Beat()). With the
-- global down nothing is enterable and the session ends.
Engine.dialog = { open = false, npc = nil, menu = false, beats = 0 }
Engine.beatMillis = 6000
Engine.questBeatMillis = 2500
Engine.ports = {}
-- Skald's view of each quest, from the ports the beats fire: none/active/done, and
-- handed from the holder menu's handover port.
Engine.questState = {}

function Engine.requestDialog(npc)
    if Engine.dialog.open then return false end
    if Engine.gvar(Moonshine.talkVar) ~= 1 then
        -- Our loop is not enterable; the game's own Talk would open the holder menu
        -- if it had one, which the harness drives through holderGave() instead.
        return false
    end
    Engine.dialog.open = true
    Engine.dialog.npc = npc
    Engine.dialog.menu = false
    Engine.dialog.beats = 0
    Engine.log("[harness] dialogue opened on " .. npc.name)
    Engine.setTimer(300, Engine.boundary)
    return true
end

function Engine.closeDialog(why)
    if not Engine.dialog.open then return end
    Engine.dialog.open = false
    Engine.dialog.menu = false
    Engine.log("[harness] dialogue closed, " .. tostring(why) .. ", after " .. Engine.dialog.beats .. " beats")
end

-- The item selection (actorComponent, OpenItemSelectionFilter): the player picks a row of
-- the class, which must be in the pocket the list was opened over, and the list closes;
-- or walks out, and only the closing is reported.
Engine.picker = nil
function Engine.pickItem(class)
    local pk = Engine.picker
    if pk == nil then error("pickItem: no item selection is open") end
    local row
    for _, r in ipairs(pk.over.inventory.rows) do if r.class == class then row = r end end
    if row == nil then error("pickItem: no " .. tostring(class) .. " in the pocket") end
    Engine.picker = nil
    if pk.entity.OnInventoryItemUsed ~= nil then pk.entity:OnInventoryItemUsed(row) end
    if pk.entity.OnInventoryClosed ~= nil then pk.entity:OnInventoryClosed() end
end
function Engine.closePicker()
    local pk = Engine.picker
    if pk == nil then error("closePicker: no item selection is open") end
    Engine.picker = nil
    if pk.entity.OnInventoryClosed ~= nil then pk.entity:OnInventoryClosed() end
end

local function codeName(code)
    for key, c in pairs(Moonshine.questCodes) do
        if c == code then return key end
    end
    return nil
end

function Engine.boundary()
    if not Engine.dialog.open or Engine.dialog.menu then return end
    if Engine.gvar(Moonshine.talkVar) ~= 1 then
        Engine.closeDialog("talking global down")
        return
    end
    local code = Engine.gvar(Moonshine.questVar)
    if code ~= 0 then
        local name = codeName(code)
        if name == nil then
            -- No sequence matches: the graph stalls on a code it does not know, as it
            -- would in the game. Try again next beat; the Lua's patience drops it.
            Engine.log("[harness] no sequence for quest code " .. tostring(code))
            Engine.setTimer(Engine.beatMillis, Engine.boundary)
            return
        end
        Engine.dialog.beats = Engine.dialog.beats + 1
        Engine.setTimer(Engine.questBeatMillis, function()
            Engine.firePort(name)
            Moonshine.QuestBeat(code)
            Engine.setTimer(0, Engine.boundary)
        end)
        return
    end
    if Engine.gvar(Moonshine.faceVar) == Moonshine.chooseCode then
        Engine.dialog.menu = true
        Engine.log("[harness] menu presented")
        return
    end
    Engine.dialog.beats = Engine.dialog.beats + 1
    Engine.setTimer(Engine.beatMillis, function()
        Moonshine.Beat()
        Engine.setTimer(0, Engine.boundary)
    end)
end

-- The player confirms a row of the presented menu.
function Engine.pick(row)
    if not Engine.dialog.open or not Engine.dialog.menu then
        error("pick(" .. tostring(row) .. ") with no menu presented")
    end
    Engine.dialog.menu = false
    Moonshine.Picked(row)
    if row == Moonshine.menuRows then
        Engine.closeDialog("EndDialogue row")
    else
        Engine.setTimer(0, Engine.boundary)
    end
end

-- A quest port, as the quest XML takes it: "<id> accept" sets the quest Active,
-- "<id> complete*" sets it Done. Recorded in order for the cases.
function Engine.firePort(name)
    Engine.ports[#Engine.ports + 1] = name
    local id, command = string.match(name, "^(%S+)%s+(%S+)$")
    local qs = Engine.questState[id] or { state = "none", handed = false }
    if command == "accept" then qs.state = "active"
    -- The giver told and paid, Henry sent on: the graph's onwardState goes Active and
    -- the onward soul's one-sequence Talk (q_<id>_onward.xml) opens off it.
    elseif command == "onward" then qs.onward = "active"
    elseif string.sub(command, 1, 8) == "complete" then qs.state = "done" end
    Engine.questState[id] = qs
    Engine.log("[harness] port " .. name)
end

-- The holder's menu is enterable while Port('active') AND !Port('handed') and the
-- talking global is down (README, *Two enterable dialogues on one request*).
-- And the menu speaks through a role only the holder carries (the dialogue is under
-- the quest's metarole), so without it on the soul there is no dialogue to enter: a
-- role granted at run time is not in the save (Engine.arrive wipes them, as a load does).
function Engine.holderMenuOpen(soulName)
    if Engine.gvar(Moonshine.talkVar) == 1 then return false end
    local e = Engine.entities[soulName]
    local function carries(meta)
        return e == nil or e.soul == nil or meta == nil or e.soul.metaroles[meta] == true
    end
    for id, q in pairs(Moonshine.quests) do
        local qs = Engine.questState[id]
        if q.target == soulName and carries(q.holderMeta) then
            if qs ~= nil and qs.state == "active" and not qs.handed then return true end
        end
        -- The onward soul's door: Port('active') off onwardState, !Port('handed') off its
        -- own handover, which is not the holder's.
        if q.onward == soulName and q.onward ~= "" and carries(q.onwardMeta) then
            if qs ~= nil and qs.state == "active" and qs.onward == "active" and not qs.onwardHanded then return true end
        end
    end
    if Moonshine.guardSouls ~= nil and Moonshine.guardSouls[soulName] ~= nil and carries(Moonshine.guardMeta) then
        return true
    end
    return false
end

-- Picking "Can you help me find someone?" in guard_talk.xml: the player is already inside
-- the guard's native FaderDialog, ask_find's ExitScript runs Moonshine.GuardFindStart(),
-- and EndType="GoTo" GoToDecision="loop" enters the held beat loop.
function Engine.guardAskFind(npc)
    Engine.dialog.open = true
    Engine.dialog.npc = npc
    Engine.dialog.menu = false
    Engine.dialog.beats = 0
    Moonshine.GuardFindStart()
    Engine.setTimer(300, Engine.boundary)
end

-- The holder gave in on a row of the game's own menu: the handover port and the
-- row's exit script, which is the same Lua handover the app used to command.
function Engine.holderGave(id, how)
    local qs = Engine.questState[id] or { state = "none", handed = false }
    qs.handed = true
    Engine.questState[id] = qs
    Engine.ports[#Engine.ports + 1] = id .. " handover"
    Moonshine.QuestHolderGave(id, how)
end

-- The receiver's one-sequence Talk for a letter; `how` is an interrogation's answer row
-- (truth, pinned, covered, evaded, caught), nil for the plain hand row.
function Engine.delivered(id, how)
    local qs = Engine.questState[id] or { state = "none", handed = false }
    qs.handed = true
    Engine.questState[id] = qs
    Engine.ports[#Engine.ports + 1] = id .. " handover"
    -- A word deliver's hand row is the graph's plain complete (emit.cpp row_completes).
    local q = Moonshine.quests[id]
    if q ~= nil and q.item == "" then Engine.firePort(id .. " complete") end
    -- A thing's truth row where the truth settles it (emit.cpp settles_on_truth; bugs.txt
    -- 21 Nov 2026): the row's own port is the graph's plain complete too.
    if q ~= nil and q.truthSettles == true and how == "truth" then Engine.firePort(id .. " complete") end
    Moonshine.QuestDelivered(id, how)
end

-- The one-sequence Talk on the soul an ask's word is carried on to (q_<id>_onward.xml's
-- hand row): its own handover port, and the row's exit script.
function Engine.carried(id)
    local qs = Engine.questState[id] or { state = "none", handed = false }
    qs.onwardHanded = true
    Engine.questState[id] = qs
    Engine.ports[#Engine.ports + 1] = id .. " onward handover"
    -- The row's port is the graph's plain complete (emit.cpp row_completes, 19 Nov 2026):
    -- the objectives close on it, not on a beat the app's conversation would have to play.
    Engine.firePort(id .. " complete")
    Moonshine.QuestCarried(id)
end

-- ---------------------------------------------------------------------------
-- The saved game. OnSave fills a table; serialise() is the engine's writer with its
-- one rule: a string of 65,536 bytes or more writes fine and never loads again.
Engine.saveLimit = 65536

local function serialise(v, out, seen)
    local t = type(v)
    if t == "string" then out[#out + 1] = string.format("%q", v)
    elseif t == "number" then out[#out + 1] = string.format("%.17g", v)
    elseif t == "boolean" then out[#out + 1] = tostring(v)
    elseif t == "nil" then out[#out + 1] = "nil"
    elseif t == "table" then
        if seen[v] then error("cycle in save") end
        seen[v] = true
        out[#out + 1] = "{"
        local keys = {}
        for k in pairs(v) do keys[#keys + 1] = k end
        table.sort(keys, function(a, b)
            if type(a) == type(b) then return a < b end
            return type(a) == "number"
        end)
        for _, k in ipairs(keys) do
            out[#out + 1] = "["
            serialise(k, out, seen)
            out[#out + 1] = "]="
            serialise(v[k], out, seen)
            out[#out + 1] = ","
        end
        out[#out + 1] = "}"
        seen[v] = nil
    else
        error("cannot save a " .. t)
    end
end

local function longest(v, seen)
    seen = seen or {}
    local t = type(v)
    if t == "string" then return #v end
    if t ~= "table" or seen[v] then return 0 end
    seen[v] = true
    local n = 0
    for k, x in pairs(v) do n = math.max(n, longest(k, seen), longest(x, seen)) end
    return n
end

-- Save: the player's hooks run as the engine runs them (OnSaveAI then OnSave), the
-- table is written to `path` if given, and the text returned.
function Engine.save(path)
    local save = {}
    if Player.OnSaveAI then Player.OnSaveAI(player, save) end
    if Player.OnSave then Player.OnSave(player, save) end
    -- The quest graph's own state rides in the engine's save, as it does in the game;
    -- under a key of the harness's, beside whatever the mod wrote.
    save.__harnessQuestState = Engine.questState
    local out = {}
    serialise(save, out, {})
    local text = "return " .. table.concat(out)
    if path then
        local f = assert(io.open(path, "wb"))
        f:write(text)
        f:close()
    end
    Engine.lastSave = { text = text, longest = longest(save) }
    return text
end

-- Load: a world arrives (OnInit resets the store), then OnLoad with the saved table,
-- unless a string in it is at or over the limit, in which case the engine's "Game
-- load failed" is what happens and nothing is called.
-- `opts.reload`: a load made with the game already up (the pause menu), which the game
-- does not re-init the player for -- OnLoad fires alone, no OnInit (kcd.log, 21 Nov 2026:
-- "a world is arriving" once a run, "loaded via OnLoad" at every load).
function Engine.load(textOrPath, opts)
    local text = textOrPath
    if string.sub(text, 1, 7) ~= "return " then
        text = readFile(textOrPath)
        if text == nil then return false, "no save at " .. tostring(textOrPath) end
    end
    local chunk, err = loadstring(text, "save")
    if chunk == nil then return false, err end
    local saved = chunk()
    if longest(saved) >= Engine.saveLimit then
        Engine.log("[harness] Game load failed: a string of " .. longest(saved) .. " bytes")
        return false, "Game load failed"
    end
    if opts ~= nil and opts.reload then Engine.worldGone() else Engine.arrive() end
    Engine.questState = saved.__harnessQuestState or {}
    saved.__harnessQuestState = nil
    if Player.OnLoadAI then Player.OnLoadAI(player, saved) end
    if Player.OnLoad then Player.OnLoad(player, saved) end
    return true
end

-- What any load does to the world before the hooks: the dialogue goes, the globals
-- are the save's, and the souls come back as the save knew them, without the metaroles
-- granted at run time (measured live, 21 Nov 2026: the holder's role was granted again
-- on sight after a load); the mod's RegrantRoles is what gives them back.
function Engine.worldGone()
    Engine.closeDialog("world changed")
    Engine.globals = {}
    for _, e in pairs(Engine.entities) do
        if e.soul ~= nil and e.soul.metaroles ~= nil then e.soul.metaroles = {} end
    end
end

-- A world arriving with no save of ours in it: OnInit, OnSpawn, and the rules'
-- start-of-level, which is what a save from before the mod looks like.
function Engine.arrive()
    Engine.worldGone()
    if Player.OnInit then Player.OnInit(player) end
    if Player.OnSpawn then Player.OnSpawn(player) end
    if SinglePlayer and SinglePlayer.Server and SinglePlayer.Server.OnStartLevel then
        SinglePlayer.Server.OnStartLevel(SinglePlayer.Server)
    end
    Engine.allOn()
end

-- The shipped mod has most quests off in a new game (a quest's `off`, Moonshine.QuestOn),
-- and nearly every case plays one: the store's switches put them all on, as /enable all
-- would, unless a case asks for the shipped defaults (Engine.shipped, or the host's
-- --shipped). Written straight into the store rather than through QuestSwitch, which logs
-- and wakes the watch, so nothing a case reads is moved by it.
function Engine.allOn()
    if Engine.shipped or Moonshine == nil or Moonshine.quests == nil or Moonshine.state == nil then return end
    local set = Moonshine.state.switch
    if type(set) ~= "table" then set = {}; Moonshine.state.switch = set end
    for id, q in pairs(Moonshine.quests) do
        if q.off then set[id] = true end
    end
end

-- ---------------------------------------------------------------------------
-- The player looks at a soul (GetActions runs every frame) and presses the mod's
-- prompt. look() returns the actions offered; begin() presses ours.
function Engine.look(npc)
    local class = _G[npc.class or "NPC"]
    return class.GetActions(npc, player, false)
end

function Engine.begin(npc)
    local actions = Engine.look(npc)
    for _, a in ipairs(actions) do
        if a.fields and a.fields.func then
            a.fields.func(npc, player, 0)
            return true
        end
    end
    return false, "no mod prompt on " .. npc.name .. " (" .. #actions .. " actions)"
end

-- ---------------------------------------------------------------------------
-- The globals.
function Engine.installGlobals()
    System = {
        LogAlways = function(text) Engine.log(text) end,
        Log = function(text) Engine.log(text) end,
        LoadTextFile = function(path) return Engine.loadTextFile(path) end,
        GetCurrAsyncTime = function() return Engine.seconds() end,
        GetCurrTime = function() return Engine.seconds() end,
        GetLevelName = function() return Engine.levelName end,
        GetEntityByName = function(name) return Engine.entities[name] end,
        GetEntitiesByClass = function(cls)
            local out = {}
            for _, e in pairs(Engine.entities) do
                if e.class == cls then out[#out + 1] = e end
            end
            return out
        end,
        GetEntitiesInSphere = function(pos, r) return Engine.entitiesInSphere(pos, r) end,
        GetCVar = function(name) return Engine.cvars[name] end,
        SetCVar = function(name, value) Engine.cvars[name] = value end,
        -- The last frame's length in seconds; 60 fps unless a case says otherwise.
        GetFrameTime = function() return Engine.frameTime or (1 / 60) end,
        -- The console: a `goto X Y Z` moves the player, as devmode's does (Engine.consoled
        -- keeps every line typed).
        ExecuteCommand = function(line)
            Engine.consoled[#Engine.consoled + 1] = tostring(line)
            local x, y, z = string.match(tostring(line), "^goto%s+([-%d.]+)%s+([-%d.]+)%s+([-%d.]+)")
            if x ~= nil and player ~= nil then player:SetWorldPos({ x = tonumber(x), y = tonumber(y), z = tonumber(z) }) end
        end,
        -- A ray between two points meets nothing (true) unless a case has put a wall up
        -- (Engine.walled), as the game's bind answers for its physics.
        RayTraceCheck = function(from, to, skip1, skip2)
            Engine.rays[#Engine.rays + 1] = { from = from, to = to, skip1 = skip1, skip2 = skip2 }
            return Engine.walled ~= true
        end,
        -- A point is in the camera's frame unless a case has Henry looking away
        -- (Engine.framed false), as the game's bind answers for its frustum.
        IsPointVisible = function(p)
            Engine.framedAsked[#Engine.framedAsked + 1] = p
            return Engine.framed ~= false
        end,
        -- The console's own commands: the body is Lua with %% for the words typed after
        -- the name, each quoted. Engine.console(name, words...) plays a typed line.
        AddCCommand = function(name, body, help) Engine.commands[name] = { body = body, help = help } end,
        GetViewport = function() return 0, 0, 3840, 1600 end,
        DrawText = function(x, y, text, size, r, g, b, a)
            Engine.drawn = Engine.drawn or {}
            Engine.drawn[#Engine.drawn + 1] = { x = x, y = y, text = text, size = size, r = r, g = g, b = b, a = a }
        end,
        DrawLine = function(p1, p2, r, g, b, a)
            Engine.drawnLines = Engine.drawnLines or {}
            Engine.drawnLines[#Engine.drawnLines + 1] = { p1 = p1, p2 = p2, r = r, g = g, b = b, a = a }
        end,
        GetTerrainElevation = function(x, y)
            if type(x) == "table" then x, y = x.x, x.y end
            if type(Engine.terrainZ) == "function" then return Engine.terrainZ(x, y) end
            return Engine.terrainZ or 0
        end,
        -- The camera, for the frame check and /mark: at Henry's eyes looking where he
        -- faces unless a case has set Engine.camera = { pos = , dir = }.
        GetViewCameraPos = function()
            if Engine.camera and Engine.camera.pos then return Engine.camera.pos end
            if player then local p = player:GetWorldPos(); return { x = p.x, y = p.y, z = p.z + 1.6 } end
            return { x = 0, y = 0, z = 0 }
        end,
        GetViewCameraDir = function()
            if Engine.camera and Engine.camera.dir then return Engine.camera.dir end
            if player then return player:GetDirectionVector() end
            return { x = 0, y = 1, z = 0 }
        end,
        GetViewCameraFov = function() return 0.9 end,
        -- A point on the screen, on the engine's 800x600 virtual canvas whatever the
        -- render size (the game's ProjectToScreen; measured on wl1 25 Nov 2026). Here a flat
        -- projection on the camera's axes, so a point ahead is near the middle and one behind
        -- is off the canvas (negative depth puts it out).
        ProjectToScreen = function(p)
            local cam, dir = System.GetViewCameraPos(), System.GetViewCameraDir()
            local dx, dy = p.x - cam.x, p.y - cam.y
            local n = math.sqrt(dir.x * dir.x + dir.y * dir.y)
            if n < 1e-6 then return { x = 400, y = 300, z = 1 } end
            local fx, fy = dir.x / n, dir.y / n
            local ahead = dx * fx + dy * fy
            local right = dx * fy - dy * fx
            if ahead <= 0.01 then return { x = -8, y = -6, z = ahead } end
            return { x = 400 + 400 * right / ahead, y = 300 - 300 * (p.z - cam.z) / ahead, z = ahead }
        end,
        IsPointIndoors = function() return Engine.indoors == true end,
        -- The post-process parameters (Global_User_Brightness is the yard's cut): what was
        -- last set, by name, since the game's GetPostProcessFxParam reads nil for them.
        SetPostProcessFxParam = function(name, value)
            Engine.postFx = Engine.postFx or {}
            Engine.postFx[name] = value
        end,
        GetPostProcessFxParam = function() return nil end,
        -- The spec is kept on the entity (e.spec) so a case can read what a chest was
        -- spawned with: its class, position, lock and key.
        SpawnEntity = function(spec)
            local e = Engine.soul(spec.name or ("spawn" .. Engine.entitySeq), { class = spec.class, pos = spec.position })
            e.spec = spec
            e.Properties = spec.properties or {}
            e.interactionTrigger = { SetPressed = function() end, SetHeld = function() end }
            e.matFloats = {}
            e.entityFlags = 16777474 -- includes bit 2 (ENTITY_FLAG_CASTSHADOW) by default as CryEngine BasicEntity does
            e.castsShadow = true
            function e:SetAvailable(v) self.available = v end
            function e:OnReset() self.resetCount = (self.resetCount or 0) + 1 end
            function e:OnPropertyChange() self.propChangeCount = (self.propChangeCount or 0) + 1 end
            -- Faithfully model KCD2 WHGame.dll `0x37cc5dc` (`CScriptBind_Entity::RenderShadow`):
            -- 1-arg `ent:RenderShadow(false)` leaves `iSlot = -1`, which takes the `orq $0x40000008`
            -- branch and turns shadow casting ON! Only 2-arg `ent:RenderShadow(false, 0)` (`iSlot == 0`)
            -- clears `ERF_CASTSHADOWMAPS` (`andq $-9`).
            function e:RenderShadow(on, iSlot)
                local slot = (iSlot ~= nil) and tonumber(iSlot) or -1
                if slot == -1 or slot == 1 then
                    self.castsShadow = true
                elseif slot == 0 then
                    self.castsShadow = false
                else
                    self.castsShadow = (on == true or on == 1)
                end
            end
            function e:GetFlags() return self.entityFlags end
            function e:SetFlags(mask, mode)
                local m = tonumber(mask) or 0
                if mode == 2 then
                    -- Clear bits in mask (used for ENTITY_FLAG_CASTSHADOW = 2)
                    if m == 2 and (self.entityFlags % 4) >= 2 then
                        self.entityFlags = self.entityFlags - 2
                    end
                    if m == 2 then self.castsShadow = false end
                elseif mode == 1 then
                    self.entityFlags = m
                else
                    if m == 2 and (self.entityFlags % 4) < 2 then
                        self.entityFlags = self.entityFlags + 2
                    end
                end
            end
            function e:CloneMaterial(slot) self.matCloned = slot or 0 end
            function e:SetMaterialFloat(slot, sub, param, val)
                self.matFloats[tostring(slot) .. ":" .. tostring(sub) .. ":" .. tostring(param)] = val
            end
            function e:GetMaterialFloat(slot, sub, param)
                local v = self.matFloats[tostring(slot) .. ":" .. tostring(sub) .. ":" .. tostring(param)]
                return v ~= nil and v or 1.0
            end
            function e:GetScale() return self.scale or 1.0 end
            return e
        end,
        -- An entity by its id (the game's System.GetEntity), as XGenAIModule.SpawnEntity
        -- hands ids back.
        GetEntity = function(id)
            for _, e in pairs(Engine.entities) do
                if e.id == id then return e end
            end
            return nil
        end,
        -- An entity removed by id is gone from the world (GetEntityByName finds it no more).
        RemoveEntity = function(id)
            for name, e in pairs(Engine.entities) do
                if e.id == id then Engine.entities[name] = nil end
            end
        end,
        Quit = function() Engine.quit = true end,
    }
    -- The physics bind's ray: the world's entity-type flags as the engine's globals, and a
    -- downward ray meets the floor a case has laid (Engine.floorAt, a height) and nothing
    -- otherwise; hits fill the table given and the count comes back, as the bind does it.
    ENTITY_FLAG_CASTSHADOW = 2
    ent_static, ent_terrain, ent_rigid, ent_sleeping_rigid, ent_living, ent_independent = 1, 2, 4, 8, 16, 32
    ent_all = 63
    PE_STATIC = 1
    PHYSICPARAM_SIMULATION = 3
    PHYSICPARAM_VELOCITY = 5
    Physics = {
        RayWorldIntersection = function(from, dir, maxHits, types, skip1, skip2, hits)
            Engine.rays[#Engine.rays + 1] = { from = from, dir = dir, types = types, skip1 = skip1, skip2 = skip2 }
            if Engine.rayHit ~= nil then
                if Engine.rayHit == false then return 0 end
                if hits ~= nil then
                    hits[1] = { pos = { x = Engine.rayHit.x, y = Engine.rayHit.y, z = Engine.rayHit.z },
                                entity = Engine.rayHit.entity }
                end
                return 1
            end
            -- Any non-vertical ray meets walls a case has stood (Engine.walls: { x1, y1, x2, y2, zMax=, zMin= }),
            -- returning the nearest hit along [0, 1] and its outward horizontal surface normal.
            if dir.x ~= 0 or dir.y ~= 0 then
                local bestT, bestHit = 2.0, nil
                for _, w in ipairs(Engine.walls or {}) do
                    local rx, ry = dir.x, dir.y
                    local sx, sy = w[3] - w[1], w[4] - w[2]
                    local den = rx * sy - ry * sx
                    if math.abs(den) > 1e-9 then
                        local qx, qy = w[1] - from.x, w[2] - from.y
                        local t = (qx * sy - qy * sx) / den
                        local u = (qx * ry - qy * rx) / den
                        if t >= 0 and t <= 1 and u >= 0 and u <= 1 and t < bestT then
                            local hz = from.z + dir.z * t
                            local zOk = (w.zMax == nil or hz <= w.zMax) and (w.zMin == nil or hz >= w.zMin)
                            if zOk then
                                local sl = math.sqrt(sx * sx + sy * sy)
                                local nx, ny = -sy / math.max(sl, 1e-6), sx / math.max(sl, 1e-6)
                                if nx * rx + ny * ry > 0 then nx, ny = -nx, -ny end
                                bestT = t
                                bestHit = {
                                    pos = { x = from.x + rx * t, y = from.y + ry * t, z = hz },
                                    normal = { x = nx, y = ny, z = 0 },
                                    dist = math.sqrt(rx * rx + ry * ry + dir.z * dir.z) * t,
                                }
                            end
                        end
                    end
                end
                if bestHit ~= nil then
                    if hits ~= nil then hits[1] = bestHit end
                    return 1
                end
                if math.abs(dir.z) < 0.5 then return 0 end
            end
            if Engine.floorAt == nil or dir.z >= 0 then return 0 end
            if Engine.floorAt > from.z or Engine.floorAt < from.z + dir.z then return 0 end
            if hits ~= nil then hits[1] = { pos = { x = from.x, y = from.y, z = Engine.floorAt }, dist = from.z - Engine.floorAt } end
            return 1
        end,
    }
    Engine.cvars = { sys_PakPriority = "0" }
    Engine.luaActions = nil
    Script = {
        SetTimer = function(ms, fn) Engine.setTimer(ms, fn) end,
        -- The game loads a pak path; here a file of that name beside the mod file, which
        -- is where the unzipped Data pak keeps them (Scripts/mods/moonshine_alms.lua).
        LoadScript = function(path)
            local file = string.match(tostring(path), "[^/\\]+$")
            if Engine.modDir == nil or file == nil then error("LoadScript: no mod dir for " .. tostring(path)) end
            local chunk, err = loadfile(Engine.modDir .. "/" .. file)
            if chunk == nil then error("LoadScript: " .. tostring(err)) end
            chunk()
            return true
        end,
    }
    Variables = {
        SetGlobal = function(name, value) Engine.globals[name] = value end,
        GetGlobal = function(name) return Engine.globals[name] end,
    }
    Calendar = {
        GetWorldTime = function() return Engine.worldTime() end,
        GetWorldHourOfDay = function() return Engine.hour end,
        IsNightTimeOfDay = function() return Engine.hour >= 22 or Engine.hour < 5 end,
        -- The clock put forward (what player.lua does for a wait): the world seconds move
        -- by the difference, and the hour with them.
        SetWorldTime = function(t)
            local ahead = t - Engine.worldTime()
            Engine.worldBase = Engine.worldBase + ahead
            Engine.hour = (Engine.hour + ahead / 3600) % 24
        end,
    }
    EnvironmentModule = { GetRainIntensity = function() return Engine.rain end }
    EntityUtils = { GetName = function(e) return e.name end }
    Game = {
        ShowItemsTransfer = function() end,
        SendInfoText = function(text) Engine.infoTexts[#Engine.infoTexts + 1] = text end,
        QuickSave = function() end,
        QuickLoad = function() end,
        SaveGameViaResting = function() end,
        IsLoadingEngineSaveGame = function() return false end,
    }
    -- calls is the names in order; args the arguments of each, by the same index, so a case
    -- can read what the HUD was asked. vars is what each element's variables were set to
    -- (vars.MoonshineCaption.html is the caption's text, .name its speaker row), shown
    -- whether each element is up. The game's caption clip answers GetPos with a y of the
    -- kind the game gives a one-line caption in a dialogue (wl1, 10 Nov 2026).
    Engine.hud = { rows = nil, calls = {}, args = {}, vars = {}, shown = {}, visible = {} }
    UIAction = {
        -- The HUD's action hints as last set (SetActionHints draws what the array holds
        -- and hides the rest), kept in hud.hints for a case to read.
        SetArray = function(_, _, name, values)
            if name == "SequenceList" then Engine.hud.rows = values end
            if name == "ActionHints" then Engine.hud.hints = values end
        end,
        CallFunction = function(element, _, name, ...)
            Engine.hud.calls[#Engine.hud.calls + 1] = name
            Engine.hud.args[#Engine.hud.calls] = { ... }
            local cr = Engine.hud.callResults
            if cr ~= nil then
                local key = tostring(element) .. ":" .. tostring(name)
                if cr[key] ~= nil then return cr[key] end
            end
        end,
        IsVisible = function(element, _, mc)
            if mc ~= nil and Engine.hud.visible[mc] ~= nil then return Engine.hud.visible[mc] == true end
            return Engine.hud.visible[element] == true
        end,
        -- A clip of the game's HUD shown or hidden by name (the caption's Subtitles clip,
        -- emit.cpp Caption), kept in hud.visible for a case to read.
        SetVisible = function(_, _, clip, show) Engine.hud.visible[clip] = show end,
        SetVariable = function(element, _, name, value)
            Engine.hud.vars[element] = Engine.hud.vars[element] or {}
            Engine.hud.vars[element][name] = value
        end,
        GetVariable = function(element, _, name)
            -- A field's measured height: one 28 px line is 33, each wrapped line 36 more;
            -- the stub counts a line per 60 characters of what was set.
            if name == "nameHeight" or name == "textHeight" then
                local v = Engine.hud.vars[element] and Engine.hud.vars[element][name == "nameHeight" and "name" or "html"] or ""
                return 33 + 36 * math.floor(#v / 60)
            end
            return Engine.hud.vars[element] and Engine.hud.vars[element][name]
        end,
        ShowElement = function(element) Engine.hud.shown[element] = true end,
        HideElement = function(element) Engine.hud.shown[element] = false end,
        GetArray = function(element, instance, name)
            local a = Engine.hud.arrays
            if a and a[element] and a[element][name] then return a[element][name] end
            return {}
        end,
        RegisterElementListener = function(tbl, element, instance, event, fn)
            Engine.hud.listeners = Engine.hud.listeners or {}
            Engine.hud.listeners[#Engine.hud.listeners + 1] = { tbl = tbl, element = element, instance = instance, event = event, fn = fn }
            return true
        end,
        GetPos = function(_, _, clip) if clip == "Subtitles" then return { x = -480, y = -122.2, z = 0 } end end,
    }
    Shops = {
        DoMoneyTransaction = function(soulId, deci, _)
            -- Towards the soul: the player's purse to theirs.
            local to
            for _, e in pairs(Engine.entities) do if e.id == soulId then to = e end end
            if to == nil then error("DoMoneyTransaction: no soul " .. tostring(soulId)) end
            player.inventory:MoveItemOfClass(to.inventory:GetId(), Engine.moneyClass, deci)
        end,
    }
    ItemUtils = { itemIDs = { money = Engine.moneyClass } }
    ItemManager = {
        CreateItem = function() error("[Error] Lua error") end,
        GetItem = Engine.itemOf,
        RemoveItem = Engine.removeItem,
    }
    -- Which of the mod's maps are up, by name: the engine delivers a key only through a
    -- map that is enabled, and a case that feeds a key of a map that is down has found
    -- the bug where the talk button sat in a map Choose() had turned off (30 Oct 2026).
    Engine.maps = {}
    ActionMapManager = {
        LoadFromXML = function() return true end,
        EnableActionMap = function(name, on) Engine.maps[name] = (on == true) end,
        SetActionListener = function() return true end,
    }
    -- The level's area labels at a point (`interior`), as the mod's Indoors asks them: a
    -- case sets Engine.interior to true or false to label every point so, and nil (reset's
    -- default) is a level that cannot say, which the mod reports as unlabelled.
    -- Engine.labels, when a case sets it, is the set of labels true at every point (the
    -- trespass labels the mod's Trespass reads: private, personal, antitrespass...), and
    -- any label not in it is false.
    XGenAIModule = {
        IsPointInAreaWithLabel = function(p, label)
            if type(Engine.labels) == "function" then return Engine.labels(p, label) == true end
            if Engine.labels ~= nil then return Engine.labels[label] == true end
            if type(Engine.interior) == "function" then return label == "interior" and Engine.interior(p) == true end
            if Engine.interior == nil then error("no area labels") end
            return label == "interior" and Engine.interior == true
        end,
        -- The game's soul spawner (the shipped XGenAIModule.SpawnEntity{Name, ClassName,
        -- SharedSoulGuid, Pos}): a soul of that name at the position, its id back; the spec
        -- is kept on it (e.spec) for a case to read the guid. Engine.spawnFails, a set of
        -- guids, is a soul the game will not make (nil back).
        SpawnEntity = function(spec)
            if Engine.spawnFails ~= nil and Engine.spawnFails[spec.SharedSoulGuid] then return nil end
            local pos = spec.Pos or {}
            local e = Engine.soul(spec.Name or ("spawn" .. Engine.entitySeq),
                                  { pos = { x = pos[1] or pos.x or 0, y = pos[2] or pos.y or 0, z = pos[3] or pos.z or 0 } })
            e.spec = spec
            return e.id
        end,
        GetMyWUID = function(ent)
            return ent and ent.this and ent.this.id or nil
        end,
        GetWuidDebugString = function(wuid)
            return tostring(wuid)
        end,
        AddLink = function(from, to, tag)
            Engine.xgenLinks = Engine.xgenLinks or {}
            Engine.xgenLinks[#Engine.xgenLinks + 1] = { from = from, to = to, tag = tag }
            return true
        end,
        MakeTableFromType = function(typeName)
            if typeName == "switch:teleportRequest" then
                return { positionVec3 = { x = 0, y = 0, z = 0 }, positionWuid = nil, shouldUseWuidPosition = false }
            end
            return {}
        end,
        SendMessageToEntityData = function(wuid, msgType, data)
            Engine.aiMessages[#Engine.aiMessages + 1] = { wuid = wuid, type = msgType, data = data }
            return true
        end,
        FindLinks = function(wuid, linkName)
            return (Engine.links and Engine.links[wuid] and Engine.links[wuid][linkName]) or {}
        end,
        SetPlayerDogMode = function(mode)
            Engine.dogMode = mode
        end,
    }
    AI = {
        IsPointInWaterRegion = function(pt)
            if type(Engine.waterDepth) == "function" then return Engine.waterDepth(pt) end
            return Engine.waterDepth or -1e6
        end,
    }
    Sound = { GetAudioTriggerID = function(name) return name end }
    Particle = { SpawnEffect = function() end }
    HUD = {}
    GameUtils = {}
    DialogUtils = {}
    DialogModule = {}
    Database = {}
    GameToken = {}
    inr_talk = "inr_talk"
    g_localActor = nil

    -- The interactor builder the shipped GetActions use.
    local setters = { hint = true, action = true, uiOrder = true, interaction = true, func = true, enabled = true }
    Action = function()
        local a = { fields = {} }
        local mt = { __index = function(_, k)
            if not setters[k] then return nil end
            return function(self, v) self.fields[k] = v; return self end
        end }
        return setmetatable(a, mt)
    end
    AddInteractorAction = function(output, _, action) output[#output + 1] = action end

    -- The entity classes the mod patches. The base GetActions offers the game's own
    -- Talk when the soul can talk, as the engine does for any enterable dialogue.
    local function baseActions(npc, user, firstFast)
        local out = {}
        if npc.actor:CanTalk(user.id) then out[#out + 1] = { action = "talk", base = true } end
        return out
    end
    NPC = { GetActions = baseActions }
    NPC_Female = { GetActions = baseActions }
    NPC_NAI = { GetActions = baseActions }
    Dog = {
        GetActions = function(dog, user, firstFast)
            local out = { { action = "dog_praise", base = true } }
            if dog.actor and dog.actor:CanTalk(user.id) then out[#out + 1] = { action = "use", base = true } end
            return out
        end,
    }

    Player = {
        OnAction = function(self, action, activation, value) end,
        OnSave = function(self, save) end,
        OnLoad = function(self, saved) end,
        OnSaveAI = function(self, save) end,
        OnLoadAI = function(self, saved) end,
        OnInit = function(self) end,
        OnSpawn = function(self) end,
        OnReset = function(self) end,
        OnTimer = function(self, id, ms) end,
        Client = { OnUpdate = function(self, dt) end },
    }
    SinglePlayer = { Server = { OnStartLevel = function(self) end } }
    player = Engine.makePlayer()
end

-- ---------------------------------------------------------------------------
-- Boot: globals, then the emitted Lua, then a world arriving, then enough clock
-- for InstallWhenReady to settle. Returns the Moonshine table.
function Engine.boot(modPath, opts)
    opts = opts or {}
    Engine.root = opts.root
    Engine.user = opts.user
    Engine.echo = opts.echo == true
    Engine.shipped = opts.shipped == true
    if opts.log then
        Engine.logPath = opts.log
        Engine.logFile = assert(io.open(opts.log, opts.append and "ab" or "wb"))
    end
    Engine.installGlobals()
    Engine.modDir = string.match(modPath, "^(.*)[/\\][^/\\]*$") or "."
    -- Kept for the hot-reload case, which loads the file a second time.
    Engine.modPath = modPath
    local chunk, err = loadfile(modPath)
    if chunk == nil then error("the mod did not parse: " .. tostring(err)) end
    chunk()
    Engine.arrive()
    Engine.advance(100)
    return Moonshine
end

-- A fresh engine state for another case: the clock, log memory, entities, dialogue
-- and store, with the mod's own runtime tables put back to their loaded values.
function Engine.reset()
    Engine.now = 0
    Engine.frameTime = nil
    Engine.timers = {}
    Engine.lines = {}
    Engine.globals = {}
    Engine.entities = {}
    Engine.inventories = {}
    Engine.picker = nil
    Engine.ground = {}
    Engine.ports = {}
    Engine.questState = {}
    Engine.dialog = { open = false, npc = nil, menu = false, beats = 0 }
    Engine.hud = { rows = nil, calls = {}, args = {}, vars = {}, shown = {}, visible = {} }
    Engine.cvars = { sys_PakPriority = "0" }
    Engine.luaActions = nil
    Engine.maps = {}
    Engine.files = {}
    Engine.infoTexts = {}
    Engine.drawn = {}
    Engine.drawnLines = {}
    Engine.rays = {}
    Engine.walls = nil
    Engine.rayHit = nil
    Engine.camera = nil
    Engine.postFx = {}
    Engine.floorAt = nil
    Engine.terrainZ = nil
    Engine.walls = nil
    Engine.walled = false
    Engine.framed = true
    Engine.framedAsked = {}
    Engine.consoled = {}
    Engine.mounted = false
    Engine.combatDanger = false
    Engine.combatMode = false
    Engine.tense = false
    Engine.stealth = false
    Engine.inAir = false
    Engine.sitting = false
    Engine.laying = false
    Engine.onLadder = false
    Engine.canFollow = true
    Engine.crouching = false
    Engine.waterDepth = nil
    Engine.dogMode = nil
    Engine.links = {}
    Engine.interior = nil
    Engine.labels = nil
    Engine.levelName = nil
    Engine.aiMessages = {}
    player = Engine.makePlayer()
    if Moonshine and Moonshine.StickResetWorld then
        Moonshine.StickResetWorld("harness reset")
        Moonshine.stickListener = nil
        Moonshine.stickLastXpAt = 0
        Moonshine.stickLastSayAt = 0
    end
    if Moonshine and Moonshine.AutopilotCleanup then
        Moonshine.apTier2Enabled = nil
        Moonshine.apSprintHeld = false
        Moonshine.apWalkToggle = false
        Moonshine.apRecentNpcs = {}
        Moonshine.apMapCache = { checkpoint = nil, questMarkers = {}, poiMarkers = {} }
        Moonshine.apStageDigest = nil
        Moonshine.apLastUpdatedQuestId = nil
        Moonshine.apHintExpiresAt = -1
        Moonshine.apBannerText = nil
        Moonshine.apBannerExpiresAt = -1
        Moonshine.AutopilotCleanup()
    end
    Moonshine.active = false
    Moonshine.npc = nil
    Moonshine.user = nil
    Moonshine.turn = 0
    Moonshine.hooked = 0
    Moonshine.consoleGen = 0
    Moonshine.consoleAt = -1
    Moonshine.words = nil
    Moonshine.inbox = nil
    Moonshine.missing = {}
    Moonshine.logged = {}
    Moonshine.holderGranted = {}
    Moonshine.questQueue = {}
    Moonshine.questCode = 0
    Moonshine.options = {}
    Moonshine.choosing = false
    Moonshine.menuWait = false
    Moonshine.menuUp = false
    Moonshine.menuDrawn = 0
    Moonshine.optionsTotal = nil
    Moonshine.ending = false
    Moonshine.more = false
    Moonshine.streaming = false
    Moonshine.streamArmed = false
    Moonshine.hold = 0
    Moonshine.ticks = 0
    -- The voice and the mouth, which Leave() clears in the game and a case may not reach.
    Moonshine.voiced = false
    Moonshine.spoken = false
    Moonshine.henryUntil = 0
    -- A line Henry was saying to himself in the case before (SelfTalk): the clock starts over.
    Moonshine.selfUntil = 0
    Moonshine.hailBusyUntil = 0
    Moonshine.hailSpeaker = nil
    Moonshine.stallHailed = {}
    Moonshine.lipKey = nil
    Moonshine.lipSeq = 1
    Moonshine.lipWho = nil
    Moonshine.lipGen = Moonshine.lipGen + 1
    Moonshine.lipEnt = nil
    Moonshine.lipPlan = nil
    Moonshine.lipsync = false
    Moonshine.lipMouth = {}
    Moonshine.lipQueue = {}
    Moonshine.lipMouthAt = 1
    Moonshine.lipT0 = nil
    Moonshine.lipShape = nil
    Moonshine.lipHoldLeft = 0
    Moonshine.lipShapes = 0
    Moonshine.lipRefused = 0
    Moonshine.lipLate = 0
    Moonshine.mouthOwn = nil
    Engine.clipLengths = {}
    Moonshine.menuHeld = false
    Moonshine.watching = false
    Moonshine.watchTicked = nil
    Moonshine.watchDoubt = false
    Moonshine.hailed = {}
    Moonshine.giverPending = {}
    Moonshine.giverSwitches = 0
    Moonshine.entered = {}
    Moonshine.lookAt = nil
    Moonshine.lookWhen = 0
    Moonshine.stateSoul = nil
    Moonshine.state = Moonshine.FreshState()
    Moonshine.flagsSynced = false
    -- The console's marks and holds (/mark, /place), kept across a hot reload in the game
    -- and so not in the store.
    Moonshine.marks = {}
    Moonshine.lastMark = nil
    Moonshine.placePins = {}
    Moonshine.stageHold = {}
    Moonshine.rayOn = false
    Moonshine.rayIndex = 0
    Moonshine.rayLbDown = false
    Moonshine.rayMarker = nil
    Moonshine.rayMarkerHidden = false
    Moonshine.rayListener = nil
    Moonshine.rayHit = nil
    Moonshine.rayGen = (Moonshine.rayGen or 0) + 1
    Moonshine.rayLastMsg = ""
    Moonshine.rayLastAt = 0
    Moonshine.rayDrawLineOk = true
    -- A session's memo of who has been dressed: each case is its own session (a case that
    -- lets the watch run long with a holder loaded would otherwise dress him for the next).
    Moonshine.dressed = {}
    -- A carry's grace to the street watch and the yard's cut, which a case that ran a
    -- carry (/stage, fast_travel) leaves standing against the next case's clock.
    Moonshine.followGraceAt = nil
    if Moonshine.CleanupAllMinstrels then Moonshine.CleanupAllMinstrels("harness reset") end
    if Moonshine.CleanupAllButterflies then
        Moonshine.CleanupAllButterflies("harness reset")
        Moonshine.bflyTickRunning = false
        Moonshine.bflyForcedLevel = nil
        Moonshine.bflyForceClear = nil
        Moonshine.bflySeq = 0
        Moonshine.bflyLastPlayerPos = nil
        Moonshine.bflyLastPlayerAt = 0
        Moonshine.bflyPlayerSpeed = 0
    end
    if Moonshine.CleanupAllWildlife then
        Moonshine.CleanupAllWildlife("harness reset")
        Moonshine.wlifeTickRunning = false
        Moonshine.wlifeSeq = 0
    end
    if Moonshine.CleanupWorldLadders then Moonshine.CleanupWorldLadders(true) end
    for _, v in ipairs(Moonshine.danceVenues or {}) do v.paidUntil = nil end
    Moonshine.activeDance = nil
    Moonshine.danceGranted = {}
    Moonshine.danceGvarCache = {}
    if Moonshine.black then Moonshine.Black(false, "harness reset") end
    Engine.arrive()
end

return Engine
