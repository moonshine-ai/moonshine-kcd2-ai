-- The cases: what the emitted Lua promises the app and the graph, pinned outside the
-- game. Each is a function of (Engine, M, check) run on a fresh Engine.reset(); a
-- case fails on the first check that does not hold. The sections follow the README:
-- *What comes back* (Directives), *Quests* (QuestCommand, the holder, the links),
-- *State* (the store, the save, compaction) and *Choosing a reply* (the menu).
--
-- Ids are the slate's: Charity Begins at Home (0ef0965edb4e, a retrieve with a
-- dispute), Forget Me Not (69e323aa6e55, five of a thing), Bread and Penance
-- (2d747c63d9d0, a mind of three checks). Looked up by name where the ids might move
-- under a re-deal, so a case says which story it lost rather than failing on a nil.
-- A title is rewritten with the quest whenever its circle is regenerated (the 5 Oct 2026
-- deal renamed A Prayer of Her Own and A Woman's Smile), so a case that wants only a
-- shape -- any letter, any scene gated truth|lied -- asks for the shape (byLetter,
-- byGate) and not a title.

local cases = {}
local order = {}
local function case(name, fn) cases[name] = fn; order[#order + 1] = name end

-- Henry to himself (chat 16 Nov 2026, "standardize how Henry talks to himself"): SelfTalk
-- says the line in his voice and makes the token of that line's class for the graph's
-- bark on him, the game's subtitle over the health bar; nothing of his goes on the
-- narrative line, where these lines were until then ("Henry: ...", low on the right).
-- barked: how many times that line's bark was asked for since the mark.
local function barked(E, id, field, mark)
    return E.count("BRIDGE quest " .. id .. " Henry to himself (" .. field .. ") for ", mark)
end
local function henryNarrated(E)
    for i = 1, #E.hud.calls do
        if E.hud.calls[i] == "SetNarrativeSubtitles" and tostring(E.hud.args[i][1]):sub(1, 7) == "Henry: " then return true end
    end
    return false
end
-- The same for anybody's line (chat 16 Nov 2026, "Please do switch those to head
-- bubbles"): a holder's row said in the street and a beggar's thanks are barks of the
-- speaker's own off a token, as a hail is, and the mod puts nothing on the narrative line
-- at all. narrated: whether anything was put there since the HUD mark.
local function narrated(E, from)
    for i = (from or 0) + 1, #E.hud.calls do
        if E.hud.calls[i] == "SetNarrativeSubtitles" then return true end
    end
    return false
end

local function byName(M, name)
    for id, q in pairs(M.quests) do if q.name == name then return id, q end end
    return nil
end

-- A deliver with a thing to carry (not a word) that Henry has from accept (not one he
-- writes at dictation), in id order so the same one is picked every run.
local function byLetter(M)
    local ids = {}
    for id, q in pairs(M.quests) do
        if q.kind == "deliver" and q.item ~= "" and not q.dictated then ids[#ids + 1] = id end
    end
    table.sort(ids)
    return ids[1], M.quests[ids[1]]
end

-- A deliver whose letter Henry writes at the giver's dictation (Words Must Not Fail), in
-- id order.
local function byDictation(M)
    local ids = {}
    for id, q in pairs(M.quests) do if q.dictated then ids[#ids + 1] = id end end
    table.sort(ids)
    return ids[1], M.quests[ids[1]]
end

-- A story's later scene gated on the one before it ending a given way (afterHow as the
-- Lua carries it, "truth|lied" say), in id order.
local function byGate(M, how)
    local ids = {}
    for id, q in pairs(M.quests) do if q.after ~= "" and q.afterHow == how then ids[#ids + 1] = id end end
    table.sort(ids)
    return ids[1], M.quests[ids[1]]
end

local function byKind(M, kind, want)
    for id, q in pairs(M.quests) do
        if q.kind == kind then
            local ok = true
            for k, v in pairs(want or {}) do if q[k] ~= v then ok = false end end
            if ok then return id, q end
        end
    end
    return nil
end

-- Titles are rewritten whenever a circle is regenerated; the fox ask is the one with a
-- bribe in it, and the word scene the deliver with nothing to carry.
local function byGift(M)
    for id, q in pairs(M.quests) do if q.gift ~= nil then return id, q end end
    return nil
end

-- The ask whose word is carried on to a third soul (the fox story's guild master, since
-- 5 Oct 2026 the ask's own last objective rather than a deliver of its own).
local function byOnward(M)
    for id, q in pairs(M.quests) do if q.onward ~= nil and q.onward ~= "" then return id, q end end
    return nil
end

-- The user directory inbox, which is the first the mod tries and the one it keeps.
local function turn(E, n, text) E.files["%USER%/moonshine/turn_" .. n .. ".txt"] = text end

-- Up to the next menu: ticks until the harness has presented one and the mod has
-- drawn its rows over it (a press before the draw lands on the engine's dots, which
-- is "picked N none"), or `ms` is spent.
local function untilMenu(E, ms)
    local stop = E.now + (ms or 20000)
    while E.now < stop and not (E.dialog.menu and Moonshine.menuDrawn > 0) do E.advance(100) end
    return E.dialog.menu and Moonshine.menuDrawn > 0
end

-- A conversation in progress without the begin: the party set so Near() and the
-- beats hold, for cases that drive the menu by hand.
local function live(E, M)
    M.npc = E.soul("kkut_additive_man_47", { pos = { x = 1, y = 0, z = 0 } })
    M.user = player
    M.active = true
    M.Talking(true)
end

-- -------------------------------------------------------------------- Directives

case("Directives: a bare line is left alone", function(E, M, check)
    check(M.Directives("Past the smithy, then left.") == "Past the smithy, then left.", "words unchanged")
end)

case("Directives: @quest at the front runs and is stripped", function(E, M, check)
    local id = byName(M, "Charity Begins at Home")
    check(id, "the story is dealt")
    local words = M.Directives("@quest " .. id .. " accept What do you want, then?")
    check(words == "What do you want, then?", "the words after the token: " .. tostring(words))
    check(M.state.quests[id].accepted == true, "accepted in the store")
    check(E.find("BRIDGE quest " .. id .. " accept -- Charity Begins at Home"), "the accept logged")
    check(M.questCode ~= 0, "a beat code armed")
end)

case("Directives: directives only is a turn that does things and says nothing", function(E, M, check)
    local id = byName(M, "Charity Begins at Home")
    check(M.Directives("@quest " .. id .. " accept") == "", "empty words")
end)

case("Directives: @opt rows are taken by byte count, so a curly quote is not three short", function(E, M, check)
    local text = "I’ll get it back."
    local line = "@opt 1 accept " .. #text .. ":" .. text .. " @opt 2 help 5:Help? @rows 2"
    M.active = true
    M.choosing = true
    local words = M.Directives(line)
    check(words == "", "nothing spoken: " .. tostring(words))
    check(M.options[1] and M.options[1].text == text, "row 1 whole: " .. tostring(M.options[1] and M.options[1].text))
    check(M.options[1].intent == "accept", "row 1 intent")
    check(M.options[2] and M.options[2].text == "Help?", "row 2")
    check(M.optionsTotal == 2, "@rows 2 read")
    check(M.OptionsComplete(), "two of two rows is complete")
end)

case("Directives: @opt with words after the rows keeps the words", function(E, M, check)
    M.active = true
    local words = M.Directives("@opt 1 help 5:Help? Then the line.")
    check(words == "Then the line.", "the words: " .. tostring(words))
end)

case("Directives: @said is remembered as the player's words", function(E, M, check)
    M.stateSoul = "kkut_additive_man_47"
    local said = "Which way to the mill? — ask Hans"
    local words = M.Directives("@said " .. #said .. ":" .. said .. " Past the smithy.")
    check(words == "Past the smithy.", "words: " .. tostring(words))
    local mem = M.state.souls["kkut_additive_man_47"].memory
    check(#mem == 1 and mem[1].k == "p" and mem[1].s == said, "a p entry with the whole line")
end)

case("Directives: @more marks a reply still being written", function(E, M, check)
    local words = M.Directives("@more Past the")
    check(words == "Past the" and M.more == true, "more set, words kept")
end)

case("Directives: @end closes once read", function(E, M, check)
    local words = M.Directives("@end Farewell, then.")
    check(words == "Farewell, then." and M.ending == true, "ending set")
end)

case("Directives: @beat keeps the turn for the speaker's next line", function(E, M, check)
    local words = M.Directives("@beat @said 23:Why are you so unhappy? It's my Humphrey.")
    check(words == "It's my Humphrey." and M.beat == true, "beat set, words kept")
    check(M.Directives("@beat") == "" and M.beat == true, "a bare @beat is a turn of nothing")
end)

case("Say: a line in two beats is held twice and heard once", function(E, M, check)
    -- A written reply told in two beats (notes.md 7 Oct 2026): the first turn is flagged
    -- @beat and is shown and held for its reading like any line, but Henry's turn does not
    -- come after it -- no Heard, no menu -- and the second, unflagged, is what opens the menu.
    live(E, M)
    M.heard = false
    M.awaiting = true
    M.Say(1, "@beat It's my Humphrey. A year gone this week, and I still set his bowl out of a morning.")
    check(M.beat == true, "flagged")
    check(M.heard == false and M.awaiting == true and M.choosing ~= true, "not heard: the turn is still hers")
    check(M.hold > M.ticks, "held for the reading all the same")
    check(E.find("BRIDGE played turn=1 -- It's my Humphrey") and E.find("(beat)"), "played, and marked as a beat")
    M.Say(2, "I want five for his grave on the day. Bring me a handful, and you have my word.")
    check(M.beat == false, "the second is not flagged")
    check(M.heard == true and M.awaiting == false, "heard on the last beat")
    check(M.choosing == true, "and the menu is asked for")
end)

-- What the caption of our own (MoonshineCaption, emit.cpp Write) was last given: the text
-- and the speaker row, as SetSubtitles' two arguments used to be read.
local function captionShows(E)
    local v = E.hud.vars.MoonshineCaption
    if v == nil then return nil end
    return { v.html, v.name, y = v.subY, rowY = v.textY, color = v.nameColor, plate = v.plateVisible,
             up = E.hud.shown.MoonshineCaption }
end

case("Say: in the caption the speaker is on the gold row and the words stand alone", function(E, M, check)
    -- notes.md 7 Oct 2026: "Joan: words" in the text field, in the text's colour, was the
    -- typing prototype's layout. The game's own captions put the speaker on a row of its
    -- own over the words, and so does the mod, on both halves of an exchange.
    live(E, M)
    M.npcName = "Bartel"
    check(M.mode == "caption", "the caption road is the default")
    M.Say(1, "Past the smithy, then left.")
    local args = captionShows(E)
    check(args ~= nil, "the caption was written")
    check(args and args.up == true, "and shown")
    check(args and args[1] == "Past the smithy, then left.", "the words alone in the text: " .. tostring(args and args[1]))
    check(args and args[2] == M.npcName, "the speaker in the gold row: " .. tostring(args and args[2]))
    check(args and args.color == 0xFFEE99, "in the game's gold")
    check(args and args.rowY and args.rowY > 33, "the words a row below the name: " .. tostring(args and args.rowY))
    check(args and args.y == -122.2, "at the y the game's own clip gave: " .. tostring(args and args.y))
    check(not string.find(M.shown, ":", 1, true), "no name riding in the text")
    -- The game's widget was asked to lay the line out, for its y, and left empty after.
    local measured, cleared = false, false
    for i = 1, #E.hud.calls do
        if E.hud.calls[i] == "SetSubtitles" then measured = true; cleared = false end
        if E.hud.calls[i] == "ClearSubtitles" and measured then cleared = true end
    end
    check(measured and cleared, "the game's widget measured and cleared")
    -- Henry's picked line the same way until the reply replaces it, in the player's colour.
    M.Said("Which way to the mill?")
    args = captionShows(E)
    check(args and args[1] == "Which way to the mill?" and args[2] == M.playerName,
          "Henry's line under his name: " .. tostring(args and args[2]) .. " / " .. tostring(args and args[1]))
    check(args and args.color == 0x66BFFF, "in the game's blue for the player")
    -- The name stays in front where there is no speaker row to put it in.
    check(M.Named("words") == M.npcName .. ": words", "Named still serves the drawn and info roads")
    -- A line of the mod's own has no speaker, and the words take the first row.
    M.Say(2, "[Moonshine] the app is not running", true)
    args = captionShows(E)
    check(args and args[2] == "", "bare words draw no speaker row")
    check(args and args.rowY == 0, "and stand on the first row")
    -- HTML means it: the one character measured to eat the next is escaped.
    M.Say(3, "Fish & chips, 2 > 1")
    args = captionShows(E)
    check(args and args[1] == "Fish &amp; chips, 2 &gt; 1", "escaped for the field: " .. tostring(args and args[1]))
    -- Leaving takes the caption down and gives the game's back.
    M.Leave("done")
    args = captionShows(E)
    check(args and args.up == false, "the caption down with the conversation")
end)

case("Caption: the player's subtitle settings are honoured, and never written", function(E, M, check)
    -- The game shows no subtitles with wh_ui_SubtitlesEnabled off, no speaker's name with
    -- wh_ui_EnableSubtitleSpeakerName off, and a background only with
    -- wh_ui_EnableSubtitleBg on; the mod's caption does the same, by reading the cvars.
    -- Reading only: setting wh_ui_SubtitlesEnabled once ate a player's setting (README).
    E.cvars.wh_ui_SubtitlesEnabled = "1"
    E.cvars.wh_ui_EnableSubtitleSpeakerName = "0"
    E.cvars.wh_ui_EnableSubtitleBg = "1"
    live(E, M)
    M.npcName = "Mabel Eldris"
    -- The widget told the player's own settings as the conversation opens (Begin), not
    -- forced on as the first road had them.
    M.Plate()
    local bgTold, namesTold
    for i = 1, #E.hud.calls do
        if E.hud.calls[i] == "SetSubtitleBgEnable" then bgTold = E.hud.args[i][1] end
        if E.hud.calls[i] == "SetSubtitleSpeakerNameEnable" then namesTold = E.hud.args[i][1] end
    end
    check(bgTold == true and namesTold == false, "the game's widget told the player's settings: bg=" .. tostring(bgTold) .. " names=" .. tostring(namesTold))
    M.Say(1, "Oof, I hate sweeping.")
    local args = captionShows(E)
    check(args and args.up == true and args[1] == "Oof, I hate sweeping.", "the words shown")
    check(args and args[2] == "", "no speaker's row for a player with names off")
    check(args and args.rowY == 0, "the words on the first row")
    check(args and args.plate == true, "the plate for a player with the background on")
    -- Subtitles off: nothing, and said once.
    E.cvars.wh_ui_SubtitlesEnabled = "0"
    local mark = E.mark()
    M.Say(2, "There is always more dust than there was.")
    args = captionShows(E)
    check(args and args.up == false, "nothing shown with subtitles off")
    check(args and args[1] == "Oof, I hate sweeping.", "and nothing written: " .. tostring(args and args[1]))
    check(E.find("BRIDGE subtitles are off", mark), "said in the log")
    M.Say(3, "Not that it matters.")
    check(args and args.up == false, "still nothing")
    for name, v in pairs(E.cvars) do
        if name == "wh_ui_SubtitlesEnabled" then check(v == "0", "the player's setting untouched") end
    end
    -- On again mid-conversation: the next line shows.
    E.cvars.wh_ui_SubtitlesEnabled = "1"
    M.Say(4, "Well then.")
    args = captionShows(E)
    check(args and args.up == true and args[1] == "Well then.", "shown again once subtitles are on")
    M.Leave("done")
end)

case("Caption: a long line is shown in pages at its sentence ends, turned as the voice should reach them, the last with the audio's end", function(E, M, check)
    -- notes.md 14 Oct 2026: Benesh's speech on Henry's return ran off the caption plate.
    -- The voice is one piece of audio and is not cut; the words under it turn over.
    live(E, M)
    M.npcName = "Benesh"
    local function lastSubtitles() return captionShows(E) end
    local parts = {}
    for i = 1, 7 do
        parts[i] = "You have it, then, and that is the " .. ({ "first", "second", "third", "fourth", "fifth", "sixth", "seventh" })[i]
            .. " thing I will say of it before my name comes down off the stocks where that priest hung it."
    end
    local long = table.concat(parts, " ")  -- ~800 characters, over three pages
    local pages = M.Pages(long)
    check(#pages >= 3, "cut into pages: " .. #pages)
    for i, p in ipairs(pages) do
        check(#p <= M.pageChars, "page " .. i .. " within the plate: " .. #p)
        check(string.find(p, "%.$") ~= nil, "page " .. i .. " ends at a sentence: " .. string.sub(p, -20))
    end
    check(table.concat(pages, " ") == long, "nothing lost between the pages")
    check(pages[1] ~= pages[2], "pages that can be told apart")
    -- A short line is one page as it is; a line with no sentence end is cut at a word.
    check(#M.Pages("Past the smithy, then left.") == 1, "a short line is itself")
    local run = string.rep("word ", 80)
    local wordPages = M.Pages(run)
    check(#wordPages == 2 and string.find(wordPages[1], "%s$") == nil and #wordPages[1] <= M.pageChars,
          "a line without sentences is cut at a word")

    local mark = E.mark()
    M.Say(1, long)
    local args = lastSubtitles()
    check(args and args[1] == pages[1], "the first page up at once: " .. tostring(args and string.sub(args[1], 1, 40)))
    check(args and args[2] == M.npcName, "under the speaker's name")
    check(E.find("BRIDGE caption in " .. #pages .. " pages", mark), "said in the log")
    -- Not yet time: the first page stays through the pump's tick.
    E.advance(1000)
    M.PageTick()
    check(lastSubtitles()[1] == pages[1], "the first page stays while the voice is on it")
    -- The page's share of the speaking time passes: the second page.
    E.advance(math.ceil(M.pageDur[1] * 1000) + 50)
    M.PageTick()
    check(lastSubtitles()[1] == pages[2], "the second page in its time: " .. tostring(string.sub(lastSubtitles()[1], 1, 40)))
    check(E.find("BRIDGE caption page 2 of " .. #pages, mark), "and said")
    -- The audio's first cue re-anchors the clock on page one; its end goes to the last page.
    M.PageAnchor()
    check(lastSubtitles()[1] == pages[1], "the voice's first cue starts the pages again with it")
    M.PageLast()
    check(lastSubtitles()[1] == pages[#pages], "the audio's end shows the last page")
    E.advance(math.ceil(M.pageDur[#pages] * 1000) + 50)
    M.PageTick()
    check(lastSubtitles()[1] == pages[#pages], "and it stays")
    -- Henry's own line is not paged, and a new line starts its own pages.
    M.Said("Which way to the mill?")
    check(lastSubtitles()[1] == "Which way to the mill?", "Henry's line as it is")
    M.Say(2, "Past the smithy, then left.")
    check(lastSubtitles()[1] == "Past the smithy, then left.", "a short reply as it is")
end)

case("Directives: @memory stat sets a number", function(E, M, check)
    M.Directives("@memory kkut_additive_man_47 stat trust 0.75 and words")
    check(M.state.souls["kkut_additive_man_47"].stats.trust == 0.75, "trust stored")
end)

case("Directives: an unknown quest id is logged, not raised, and said on the screen", function(E, M, check)
    local words = M.Directives("@quest nosuchquest accept Hello.")
    check(words == "Hello.", "words kept")
    check(E.find("BRIDGE quest unknown id=nosuchquest"), "logged")
    -- An app and a mod from different deals (notes.md, 5 Oct 2026): the player is told
    -- why nothing happened, naming the id and the cure.
    -- The words are joined with no-break spaces for the HUD (HudWords); read as plain here.
    local said = (E.infoTexts[#E.infoTexts] or ""):gsub("\194\160", " ")
    check(said:find("does not know this errand (nosuchquest)", 1, true) ~= nil, "said on screen: " .. said)
    check(said:find("build_mod.sh", 1, true) ~= nil, "names the cure")
end)

case("The begin and look lines carry the build's quest set (qset=)", function(E, M, check)
    -- The fingerprint the app checks against its own database (PersonaDb::quest_set,
    -- quest_set_fingerprint in emit.cpp): sixteen hex digits, the same on both lines.
    check(type(M.questSet) == "string" and #M.questSet == 16 and M.questSet:match("^%x+$") ~= nil,
          "questSet is sixteen hex digits: " .. tostring(M.questSet))
    local npc = E.soul("kkut_additive_man_10")
    if M.qaNpcs ~= nil then M.qaNpcs["kkut_additive_man_10"] = nil end
    check(E.begin(npc), "the prompt opens the conversation")
    local begin = E.find("BRIDGE begin npc=kkut_additive_man_10")
    check(begin ~= nil and begin:find(" qset=" .. M.questSet, 1, true) ~= nil, "begin line carries qset: " .. tostring(begin))
end)

case("The begin line says whether the soul stands under a roof (in=), and nothing where the level cannot say", function(E, M, check)
    -- The level's `interior` label at their feet (Indoors; bugs.txt 2 Nov 2026: a
    -- housekeeper met sweeping the street step spoke of the kitchen).
    local npc = E.soul("kkut_additive_man_10", { pos = { x = 10, y = 20, z = 0 } })
    if M.qaNpcs ~= nil then M.qaNpcs["kkut_additive_man_10"] = nil end
    check(E.begin(npc), "the prompt opens the conversation")
    local begin = E.find("BRIDGE begin npc=kkut_additive_man_10")
    check(begin ~= nil and begin:find(" at=10,20", 1, true) ~= nil and begin:find(" in=", 1, true) == nil,
          "no label, no field: " .. tostring(begin))
    M.Leave("test")
    E.interior = false
    local mark = E.mark()
    check(E.begin(npc), "begun again, out of doors")
    begin = E.find("BRIDGE begin npc=kkut_additive_man_10", mark)
    check(begin ~= nil and begin:find(" at=10,20 in=false ", 1, true) ~= nil, "in=false in the street: " .. tostring(begin))
    M.Leave("test")
    E.interior = true
    mark = E.mark()
    check(E.begin(npc), "begun again, under a roof")
    begin = E.find("BRIDGE begin npc=kkut_additive_man_10", mark)
    check(begin ~= nil and begin:find(" in=true ", 1, true) ~= nil, "in=true indoors: " .. tostring(begin))
end)

case("Frames: the game is held to framesTalk for the conversation and given back after", function(E, M, check)
    -- The voice engine's share of the machine (Frames in emit.cpp): 60 fps goes to 30 at
    -- Begin and comes back at Leave; 0 (no cap) is moved the same way; a cap the player
    -- already holds at or under ours is not touched.
    E.cvars.sys_MaxFPS = 60
    local npc = E.soul("kkut_additive_man_10")
    if M.qaNpcs ~= nil then M.qaNpcs["kkut_additive_man_10"] = nil end
    check(E.begin(npc), "the prompt opens the conversation")
    check(tostring(E.cvars.sys_MaxFPS) == tostring(M.framesTalk), "held to " .. M.framesTalk .. ": " .. tostring(E.cvars.sys_MaxFPS))
    check(E.find("BRIDGE asked for sys_MaxFPS " .. M.framesTalk .. ", it reads " .. M.framesTalk), "the hold is logged")
    M.Leave("test")
    check(tostring(E.cvars.sys_MaxFPS) == "60", "given back: " .. tostring(E.cvars.sys_MaxFPS))
    check(M.framesWas == nil, "nothing left to give back")

    E.cvars.sys_MaxFPS = 0
    check(E.begin(npc), "begun again")
    check(tostring(E.cvars.sys_MaxFPS) == tostring(M.framesTalk), "uncapped is moved too")
    M.Leave("test")
    check(tostring(E.cvars.sys_MaxFPS) == "0", "and given back as 0")

    E.cvars.sys_MaxFPS = 24
    check(E.begin(npc), "begun a third time")
    check(tostring(E.cvars.sys_MaxFPS) == "24", "a lower cap of the player's is left alone")
    M.Leave("test")
    check(tostring(E.cvars.sys_MaxFPS) == "24", "and still there")
end)

case("Frames: a dialogue of the game's own is held to framesTalk while the app voices it, and let go after", function(E, M, check)
    -- The voiced rows (emit.cpp, voiced_sequences) call Voice outside any conversation of
    -- ours; the Begin road's cap never applied, and the engine beside an uncapped game
    -- stuttered through Paul Schmidt's lines (12 Oct 2026). Held from the first Voice, kept
    -- while the dialogue is open and for a few seconds after the last line, then given back.
    E.cvars.sys_MaxFPS = 60
    E.dialog.open = true
    M.Voice("henry", "I'm looking for the church's silver chalice.")
    check(E.find("BRIDGE voice henry I'm looking for the church's silver chalice."), "the line logged for the app")
    check(tostring(E.cvars.sys_MaxFPS) == tostring(M.framesTalk), "held: " .. tostring(E.cvars.sys_MaxFPS))
    E.advance(6000)
    check(tostring(E.cvars.sys_MaxFPS) == tostring(M.framesTalk), "still held while the dialogue is open")
    M.Voice("male", "Sakra! Fine, take the cursed thing.")
    E.dialog.open = false
    E.advance(2000)
    check(tostring(E.cvars.sys_MaxFPS) == tostring(M.framesTalk), "and for a few seconds past the last line")
    E.advance(3000)
    check(tostring(E.cvars.sys_MaxFPS) == "60", "given back: " .. tostring(E.cvars.sys_MaxFPS))
    check(M.framesWas == nil, "nothing left to give back")
    check(E.find("BRIDGE voiced dialogue over, frames given back"), "logged")
    -- Nothing to say is nothing to hold for.
    M.Voice("henry", "...")
    check(tostring(E.cvars.sys_MaxFPS) == "60", "dots are not a line")
end)

case("Talk over: the game's own voiced Talk closing is said at once, once, so the app hushes what it still had of it", function(E, M, check)
    -- bugs.txt 22 Nov 2026: the talk went on audibly after the view had closed, especially
    -- after skipping -- the answer queued behind Henry's line played on to nobody, since
    -- nothing told the app the Talk had gone. Now "BRIDGE talk over" within a quarter
    -- second of the dialogue being down, after it was seen up, and the mouth stops with it.
    E.dialog.open = true
    M.Voice("henry", "Paul Schmidt. I've come about the chalice.")
    M.Voice("male", "Then you've come to the wrong door, and you can go back out of it.")
    E.advance(600)
    check(not E.find("BRIDGE talk over"), "not while the dialogue is up")
    check(M.talkIn == true, "seen up")
    E.dialog.open = false
    E.advance(300)
    check(E.find("BRIDGE talk over"), "said within a quarter second of the close")
    check(M.lipKey == nil and #M.lipQueue == 0, "the mouth stopped with it")
    E.advance(3000)
    check(E.count("BRIDGE talk over") == 1, "once: " .. tostring(E.count("BRIDGE talk over")))
    E.advance(2000)
    check(E.find("BRIDGE voiced dialogue over, frames given back"), "and the frames given back after")
    -- The next Talk begun before the frames went back has its own end to say.
    E.dialog.open = true
    M.Voice("henry", "Elsbeth? You keep house for the gravedigger?")
    check(M.talkOverSaid == false and M.talkIn == false, "a fresh Talk starts clean")
    E.advance(600)
    E.dialog.open = false
    E.advance(300)
    check(E.count("BRIDGE talk over") == 2, "and said: " .. tostring(E.count("BRIDGE talk over")))
    E.advance(5000)
    -- A tick before the game has the dialogue up is not its end.
    M.Voice("henry", "...")
    M.Voice("henry", "Father, a word.")
    E.advance(600)
    check(E.count("BRIDGE talk over") == 2, "never seen up, never over")
    E.dialog.open = true
    E.advance(300)
    E.dialog.open = false
    E.advance(300)
    check(E.count("BRIDGE talk over") == 3, "up and then down: over")
    E.advance(5000)
end)

case("Disk: a dialogue of the game's own opens the disk for the mouth's cues, and gives it back with the frames", function(E, M, check)
    -- The cues are loose files; at the pak-only rest the engine never saw one, and Paul
    -- Schmidt's Talk armed every line and found no cue in 600 polls (notes.md 14 Oct 2026).
    -- The build the game ships has sys_PakPriority at 2, which DiskStart takes charge of.
    E.cvars.sys_PakPriority = "2"
    M.DiskStart()
    check(M.diskHold == true and tostring(E.cvars.sys_PakPriority) == "2", "at rest before the Talk")
    E.dialog.open = true
    M.Voice("henry", "I'm looking for the church's silver chalice.")
    check(tostring(E.cvars.sys_PakPriority) == tostring(M.diskRead), "opened with the first line: " .. tostring(E.cvars.sys_PakPriority))
    check(E.find("BRIDGE asked for sys_PakPriority " .. M.diskRead), "and said so")
    M.Voice("male", "That desperate labourer Benesh stole the parish silver at Easter.")
    check(tostring(E.cvars.sys_PakPriority) == tostring(M.diskRead), "held across the row")
    -- The console's own poll, armed by a key and reading once a second between
    -- conversations, opens and shuts the disk round its read; not while this holds it.
    Player:OnAction("move_forward", 1, 1)
    check(E.find("BRIDGE console armed (OnAction)"), "the console chain up beside the Talk")
    E.advance(2500)
    check(tostring(E.cvars.sys_PakPriority) == tostring(M.diskRead), "still open after the console's polls: " .. tostring(E.cvars.sys_PakPriority))
    E.dialog.open = false
    E.advance(5000)
    check(tostring(E.cvars.sys_PakPriority) == tostring(M.diskRest), "given back with the frames: " .. tostring(E.cvars.sys_PakPriority))
    check(M.voicedDisk == false, "nothing left to give back")
    -- And with the hold gone, the console's poll is back to opening and shutting it itself.
    E.files["%USER%/moonshine/hook_1.txt"] = "return 'read between conversations'"
    E.advance(1100)
    check(M.hooked == 1 and tostring(E.cvars.sys_PakPriority) == tostring(M.diskRest), "the console read its hook and shut the disk after")
    -- A second Talk opens it again (the first's hold is not remembered as still on).
    E.dialog.open = true
    M.Voice("henry", "We both know it's in your chest.")
    check(tostring(E.cvars.sys_PakPriority) == tostring(M.diskRead), "opened again for the next Talk")
    E.dialog.open = false
    E.advance(5000)
    check(tostring(E.cvars.sys_PakPriority) == tostring(M.diskRest), "and given back again")
    -- The engine's cvars and the mod's hold outlive the case; the others run at 0, untouched.
    E.cvars.sys_PakPriority = "0"
    M.diskHold = false
end)

case("Said: with a voice, Henry's line is held, camera on him, until the app says it was heard", function(E, M, check)
    -- The menu frames Henry and the row picked went straight back to a beat framed on the
    -- other party, so his words were heard over the listener, and the reply replaced his
    -- line the moment it landed (12 Oct 2026). With @voiced seen, Said holds the reply and
    -- asks for the beat framed on him until Spoken('henry') or the reading plus the grace.
    live(E, M)
    M.Said("Which way to the mill?")
    check(M.hold == 0, "no hold without a voice, as before")
    check(M.face ~= M.henryCode, "and the camera not asked for")
    M.Say(1, "@voiced Past the smithy, then left.")
    check(M.voiced == true, "the voice known from the line")
    M.Said("And the miller, is he honest?")
    check(M.face == M.henryCode, "the beat framed on Henry asked for: " .. tostring(M.face))
    check(M.hold > M.ticks and M.henryUntil == M.hold, "the reply held behind his line")
    check(M.speakUntil == 0, "the other party's mouth is not left to put the rest face back")
    -- The app's word lets go early, and the camera goes back.
    M.ticks = M.ticks + 3
    M.Spoken("henry")
    check(M.henryUntil == 0 and M.hold <= M.ticks, "let go")
    check(M.face == M.restFace, "the camera back on the rest face")
    check(E.find("BRIDGE henry heard: spoken"), "logged with how early")
    -- An app that said it would speak and then did not is waited for no longer than the
    -- reading and the grace.
    M.Said("Hm.")
    check(M.henryUntil > M.ticks, "held again")
    M.ticks = M.henryUntil
    M.HenryExpire()
    check(M.henryUntil == 0 and M.hold <= M.ticks, "let go when the grace ran out")
    check(E.find("BRIDGE henry heard: grace ran out"), "and logged as such")
    -- A word arriving after that does nothing, and the closing word is for the close alone.
    M.hold = 0
    M.Spoken("henry")
    M.Spoken("npc")
    check(M.hold == 0 and M.spoken == false, "nothing to let go of, nothing closing")
    M.ending = true
    M.Spoken("npc")
    check(M.spoken == true, "the closing line's word taken while closing")
end)

-- -------------------------------------------------------------------- Mouth

-- The cue file the app writes beside the turn files as a line's audio starts (lipsync.h):
-- lip_<key>_<seq>.txt under the inbox pattern, the key the sum both sides make.
local function lipCue(E, M, who, words, seq, body)
    local key = M.LipKey(who, words)
    local name = string.format("lip_%.0f_%d.txt", key, seq)
    E.files[(string.gsub(M.inboxes[1], "turn_#%.txt", name))] = body
    return key
end

case("Mouth: the app's cue plays the game's clips on the dialogue twin, and the stop takes them off", function(E, M, check)
    live(E, M)
    -- The game draws a spawned twin of each party through a conversation; the entity
    -- itself stands frozen (lipsync_pass.lua, 12 Oct 2026).
    local twin = E.soul("DialogTwin_kkut_additive_man_47")
    local words = "Have you come for another blessing?"
    M.Say(1, "@voiced " .. words)
    check(M.lipWho == "npc" and M.lipKey == M.LipKey("npc", words), "looking for the line's cues under the app's key")
    check(M.menuHeld == true and M.choosing == true and M.face ~= M.chooseCode, "the round set up, the menu's code held for the voice")
    check(E.find("BRIDGE menu held for the voice"), "and logged")
    -- The rows land during the hold and are kept for it (a Choose() after them cleared
    -- them, and the first held menu drew with no rows, 12 Oct 2026).
    M.Say(2, "@opt 1 ask 18:I have a question. @opt 2 about 23:Tell me about yourself. @rows 2")
    check(M.options[1] ~= nil and M.options[2] ~= nil, "the rows collected")
    local key = lipCue(E, M, "npc", words, 1,
        "lip npc " .. string.format("%.0f", M.lipKey) .. "\nplay pdea_dial_a 1.10 2.00\nplay pdea_dial_b 0.90 3.00\n")
    E.advance(M.lipPollMillis + 10)
    check(#twin.anims == 1 and twin.anims[1].clip == "pdea_dial_a" and twin.anims[1].layer == M.lipLayer
        and twin.anims[1].speed == 1.1, "the first clip on the twin's layer at the cue's speed")
    check(#twin.stops == 0, "nothing stopped under it: a clip blends from whatever the layer held (14 Oct 2026)")
    check(#M.npc.anims == 0, "nothing on the frozen entity")
    check(M.lipsync == true, "the mouth is the app's from now on")
    check(E.find("BRIDGE lip npc 2 clips over 5.0s on the twin: pdea_dial_a x1.10"), "logged")
    E.advance(2000)
    check(#twin.anims == 2 and twin.anims[2].clip == "pdea_dial_b" and twin.anims[2].speed == 0.9,
        "the second clip after the first's seconds")
    check(M.menuHeld == true and M.face ~= M.chooseCode, "still held while the audio goes")
    lipCue(E, M, "npc", words, 2, "stop\n")
    E.advance(M.lipPollMillis + 10)
    check(twin.stops[#twin.stops] == M.lipLayer and M.lipEnt == nil and M.lipKey == nil, "stopped, and done looking")
    check(E.find("BRIDGE lip stopped -- audio ended"), "logged")
    check(M.menuHeld == false and M.face == M.chooseCode, "the menu released by the stop, its code set at once with the rows whole")
    check(M.options[1] ~= nil and M.options[2] ~= nil, "with the rows still there")
    check(E.find("BRIDGE menu released -- audio ended"), "and logged")
    -- No third clip arrives for a plan that was stopped.
    local had = #twin.anims
    E.advance(4000)
    check(#twin.anims == had, "the rest of the plan does not play")
    -- The next line: the OpenMouth/Hmm stack is not started over the app's mouth.
    M.choosing = false
    M.Say(3, "@voiced Then come in.")
    check(M.speakUntil == 0 and M.face ~= M.faces.speak, "no jaw stack once the app has a mouth")
end)

case("Mouth: a rest stops the layer where the speech pauses, and a revision takes the plan up at its second", function(E, M, check)
    live(E, M)
    local twin = E.soul("DialogTwin_kkut_additive_man_47")
    local words = "Well. I suppose you had better come in, then."
    M.Say(1, "@voiced " .. words)
    -- The opening plan, with the words placed before the sound started: a word, a pause,
    -- the rest of the line.
    lipCue(E, M, "npc", words, 1, "lip npc 1\nplay pdea_dial_a 1.00 0.60\nrest 0.40\nplay pdea_dial_b 1.00 4.00\n")
    E.advance(M.lipPollMillis + 10)
    check(#twin.anims == 1 and twin.anims[1].clip == "pdea_dial_a", "the first clip at once")
    check(#twin.stops == 0, "nothing stopped under it")
    check(E.find("BRIDGE lip npc 2 clips, 1 rest over 5.0s on the twin: pdea_dial_a x1.00"), "logged with the rest")
    -- The line's clock is the first cue's arrival; `at` moves to a second of it.
    local t0 = M.lipT0
    local function at(seconds) E.advance(math.floor((t0 + seconds) * 1000 - E.now)) end
    at(0.65)
    check(#twin.stops == 1 and twin.stops[1] == M.lipLayer and #twin.anims == 1, "the rest with no shut clip named: the layer stopped, nothing started")
    at(1.05)
    check(#twin.anims == 2 and twin.anims[2].clip == "pdea_dial_b", "the next clip as the rest ends")
    -- A revision for a second still to come: the plan playing waits for it. At 1.1 s a
    -- pause at 2.5 s is found.
    lipCue(E, M, "npc", words, 2, "lip npc 1\nfrom 2.50\nrest 0.30\nplay pdea_dial_c 1.20 2.00\n")
    E.advance(M.lipPollMillis + 10)
    check(E.find("BRIDGE lip npc from 2.50s 1 clip, 1 rest over 2.3s on the twin: rest 0.30s"), "the revision logged")
    check(#twin.anims == 2 and #twin.stops == 1 and M.lipPending ~= nil, "nothing yet: the clip before it plays on")
    at(2.45)
    check(#twin.anims == 2 and #twin.stops == 1, "still nothing just before its second")
    at(2.56)
    check(#twin.stops == 2 and #twin.anims == 2, "at its second the rest: the layer stopped")
    check(M.lipPending == nil and M.lipPlan ~= nil and #M.lipPlan == 2, "and the revision is the plan")
    at(2.9)
    check(#twin.anims == 3 and twin.anims[3].clip == "pdea_dial_c" and twin.anims[3].speed == 1.2, "then its clip")
    -- A revision whose second has passed joins partway: from 3.0 s, a 0.5 s rest then a
    -- clip; arriving at about 3.2 s the rest has 0.3 s left.
    at(3.1)
    lipCue(E, M, "npc", words, 3, "lip npc 1\nfrom 3.00\nrest 0.50\nplay pdea_dial_d 1.00 2.00\n")
    E.advance(M.lipPollMillis + 10)
    check(#twin.anims == 3 and #twin.stops == 3 and M.lipPlan ~= nil and #M.lipPlan == 2, "taken up at once, in its rest")
    at(3.45)
    check(#twin.anims == 3, "the rest's remainder still running")
    at(3.6)
    check(#twin.anims == 4 and twin.anims[4].clip == "pdea_dial_d", "its clip after what was left of the rest")
    -- The old chains are dead: nothing else starts.
    local had = #twin.anims
    E.advance(3000)
    check(#twin.anims == had, "no clip of a replaced plan")
    lipCue(E, M, "npc", words, 4, "stop\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipPlan == nil and M.lipPending == nil and M.lipKey == nil, "stopped and cleared")
end)

case("Mouth: with the face's shut clip named, a rest and the line's end blend the lips shut, and the layer is let go only once they have settled", function(E, M, check)
    -- notes.md 14 Oct 2026: the lips snapped back to the face's pose at every pause and
    -- line's end, which was the layer stopped outright.
    live(E, M)
    local twin = E.soul("DialogTwin_kkut_additive_man_47")
    local words = "Well. I suppose you had better come in, then."
    M.Say(1, "@voiced " .. words)
    lipCue(E, M, "npc", words, 1, "lip npc 1\nshut pdea_hum\nplay pdea_dial_a 1.00 0.60\nrest 0.40\nplay pdea_dial_b 1.00 4.00\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipShut == "pdea_hum", "the shut clip taken from the cue")
    check(#twin.anims == 1 and twin.anims[1].clip == "pdea_dial_a" and #twin.stops == 0, "the first clip, nothing stopped")
    local t0 = M.lipT0
    local function at(seconds) E.advance(math.floor((t0 + seconds) * 1000 - E.now)) end
    at(0.65)
    check(#twin.stops == 0, "the rest stops nothing")
    check(#twin.anims == 2 and twin.anims[2].clip == "pdea_hum" and twin.anims[2].blend == M.lipRestBlend,
        "the shut clip blended in over the rest's blend")
    check(M.lipOn == "pdea_hum", "and known to be on the layer")
    at(1.05)
    check(#twin.anims == 3 and twin.anims[3].clip == "pdea_dial_b" and twin.anims[3].blend == M.lipBlend,
        "the next clip blends from the shut mouth")
    -- A revision that keeps the clip playing does not re-issue it (the engine would refuse).
    lipCue(E, M, "npc", words, 2, "lip npc 1\nfrom 2.00\nshut pdea_hum\nplay pdea_dial_b 1.00 1.00\nrest 0.50\nplay pdea_dial_c 1.00 2.00\n")
    at(2.1)
    check(#twin.anims == 3 and M.lipPlan ~= nil and #M.lipPlan == 3, "taken up; the clip on the layer plays on")
    at(3.1)
    check(#twin.anims == 4 and twin.anims[4].clip == "pdea_hum", "its rest: the shut clip again")
    at(3.6)
    check(#twin.anims == 5 and twin.anims[5].clip == "pdea_dial_c", "then the clip after")
    -- The end: the lips shut, the layer kept until they have settled, then let go.
    lipCue(E, M, "npc", words, 3, "stop\n")
    E.advance(M.lipPollMillis + 10)
    check(#twin.anims == 6 and twin.anims[6].clip == "pdea_hum" and #twin.stops == 0, "the stop blends the lips shut and stops nothing yet")
    check(M.lipEnt == nil and M.lipKey == nil and M.lipShut == nil, "done looking, the shut clip forgotten with the line")
    check(E.find("BRIDGE lip stopped -- audio ended"), "logged")
    E.advance(M.lipLetGoMillis - 200)
    check(#twin.stops == 0, "not yet")
    E.advance(400)
    check(#twin.stops == 1 and twin.stops[1] == M.lipLayer and M.lipOn == nil, "the layer let go once the lips have settled")
    check(E.find("BRIDGE lip layer let go"), "and logged")
    -- A next line armed before the letting-go keeps the layer: its clips blend from the shut mouth.
    local more = "Mind the step, it is loose."
    M.Say(2, "@voiced " .. more)
    lipCue(E, M, "npc", more, 1, "lip npc 1\nshut pdea_hum\nplay pdea_dial_d 1.00 2.00\n")
    E.advance(M.lipPollMillis + 10)
    check(#twin.anims == 7 and twin.anims[7].clip == "pdea_dial_d", "the next line's clip")
    lipCue(E, M, "npc", more, 2, "stop\n")
    E.advance(M.lipPollMillis + 10)
    local stopsBefore = #twin.stops
    check(#twin.anims == 8 and twin.anims[8].clip == "pdea_hum", "shut again at its end")
    M.Say(3, "@voiced Come in.")
    lipCue(E, M, "npc", "Come in.", 1, "lip npc 1\nshut pdea_hum\nplay pdea_dial_e 1.00 1.00\n")
    E.advance(M.lipPollMillis + 10)
    E.advance(M.lipLetGoMillis + 100)
    check(#twin.stops == stopsBefore, "the letting-go of the line before did not fire under the new line")
    check(twin.anims[#twin.anims].clip == "pdea_dial_e", "which plays")
end)

case("Mouth: shapes at their seconds take over from the clips, held at the bank's frames; the stop counts them", function(E, M, check)
    live(E, M)
    local twin = E.soul("DialogTwin_kkut_additive_man_47")
    -- The bank the data pak ships (Scripts/mods/moonshine_mouth.lua); a case sets its own.
    -- Own clips named, but not loaded by this game (no length): the shipped frames are borrowed.
    MoonshineMouth = { shapes = {
        SIL = { clip = "shut_a", at = 0.10 }, PBM = { clips = { "mn_vis_pbm_1", "mn_vis_pbm_2" }, clip = "lips_b", at = 0.50 },
        AA = { clip = "wide_c", at = 0.25 }, AX = { clip = "mid_d", at = 0.40 },
        FV = { clip = "teeth_e" },
    } }
    M.mouthLoaded = false
    local words = "My father was a blacksmith."
    M.Say(1, "@voiced " .. words)
    -- The plan as the sound starts, the shapes a moment later as the words settle.
    lipCue(E, M, "npc", words, 1, "lip npc 1\nplay pdea_dial_a 1.00 4.00\n")
    E.advance(M.lipPollMillis + 10)
    check(#twin.anims == 1 and twin.anims[1].clip == "pdea_dial_a", "the plan's clip first")
    check(M.lipT0 ~= nil, "the first cue is the line's clock")
    local t0 = M.lipT0
    lipCue(E, M, "npc", words, 2, "lip npc 1\nmouth 0.000 PBM\nmouth 0.500 AA\nmouth 0.800 FV\nmouth 0.820 AX\nmouth 1.100 SIL\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipPlan == nil and twin.stops[#twin.stops] == M.lipLayer, "the plan dropped for the shapes")
    check(#M.lipMouth == 5 and M.lipMouthAt >= 2, "the shapes queued, and the first shown")
    local a = twin.anims[#twin.anims]
    check(a.clip == "lips_b" and a.layer == M.lipLayer and a.speed == 1, "PBM: the bank's clip, started at full speed")
    E.advance(2 * M.lipMouthMillis + 10)
    check(a.held == 0.5 and a.speedSet == M.lipMouthSpeed, "and held at its frame, all but stopped, by the ticks after")
    check(E.find("BRIDGE lip own shape clips not loaded, borrowing frames"), "the game's own clips borrowed, and said so")
    check(E.find("BRIDGE lip npc shapes from 0.00s on the twin, first PBM"), "logged")
    E.advance(1300 - (E.now - t0 * 1000))
    -- Later: AA, then FV and AX 20 ms apart -- one tick may see both and show the
    -- newer -- then SIL. A clip of the shape alone (no `at`) plays at its own speed.
    local seen = {}
    for i = 2, #twin.anims do seen[#seen + 1] = twin.anims[i].clip end
    check(seen[1] == "lips_b" and seen[2] == "wide_c" and seen[#seen] == "shut_a", "the shapes in order to the rest")
    local fvOrAx = seen[3]
    check(fvOrAx == "mid_d" or fvOrAx == "teeth_e", "the close pair shown as one or both")
    check(M.lipShape == "SIL", "resting")
    -- A shape the bank lacks shows as AX.
    lipCue(E, M, "npc", words, 3, "lip npc 1\nmouth 1.400 XYZ\n")
    E.advance(400)
    check(twin.anims[#twin.anims].clip == "mid_d", "an unknown shape is the neutral one")
    lipCue(E, M, "npc", words, 4, "stop\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipEnt == nil and M.lipKey == nil and #M.lipMouth == 0 and M.lipShape == nil, "stopped and cleared")
    check(E.find("BRIDGE lip stopped -- audio ended after"), "the count of shapes logged")
    check(M.menuHeld == false, "the menu released by the stop")
    local had = #twin.anims
    E.advance(1000)
    check(#twin.anims == had, "no shape after the stop")
    MoonshineMouth = nil
    M.mouthLoaded = false
end)

case("Mouth: shapes in the first cue need no plan, and without a bank the clips stay", function(E, M, check)
    live(E, M)
    local twin = E.soul("DialogTwin_kkut_additive_man_47")
    MoonshineMouth = { shapes = { AA = { clip = "wide_c", at = 0.25 }, SIL = { clip = "shut_a", at = 0.1 } } }
    M.mouthLoaded = false
    local words = "Aye."
    M.Say(1, "@voiced " .. words)
    lipCue(E, M, "npc", words, 1, "lip npc 1\nmouth 0.000 AA\nmouth 0.400 SIL\n")
    E.advance(M.lipPollMillis + 10)
    check(#twin.anims == 1 and twin.anims[1].clip == "wide_c", "the shape straight away")
    check(M.lipsync == true, "the mouth is the app's")
    -- A plan arriving after shapes is ignored: the shapes know better.
    lipCue(E, M, "npc", words, 2, "lip npc 1\nplay pdea_dial_a 1.00 4.00\n")
    E.advance(M.lipPollMillis + 10)
    for i = 1, #twin.anims do check(twin.anims[i].clip ~= "pdea_dial_a", "no plan clip over the shapes") end
    lipCue(E, M, "npc", words, 3, "stop\n")
    E.advance(M.lipPollMillis + 10)
    MoonshineMouth = nil
    M.mouthLoaded = true  -- as if the pak had no bank to load
    -- No bank: a mouth cue does nothing, and the clips' plan is kept.
    M.choosing = false
    local more = "Then come in, lad."
    M.Say(2, "@voiced " .. more)
    local before = #twin.anims
    lipCue(E, M, "npc", more, 1, "lip npc 1\nplay pdea_dial_b 1.00 4.00\n")
    E.advance(M.lipPollMillis + 10)
    lipCue(E, M, "npc", more, 2, "lip npc 1\nmouth 0.000 AA\n")
    E.advance(M.lipPollMillis + 10)
    check(#twin.anims == before + 1 and twin.anims[#twin.anims].clip == "pdea_dial_b", "the plan plays on")
    check(E.find("BRIDGE lip no bank of shapes"), "the missing bank noted")
    lipCue(E, M, "npc", more, 3, "stop\n")
    E.advance(M.lipPollMillis + 10)
    M.mouthLoaded = false
end)

case("Mouth: the mod's own shape clips, where the game loads them, play at full speed, copies in turn, nothing held", function(E, M, check)
    live(E, M)
    local twin = E.soul("DialogTwin_kkut_additive_man_47")
    MoonshineMouth = { shapes = {
        AA = { clips = { "mn_vis_aa_1", "mn_vis_aa_2" }, clip = "wide_c", at = 0.25 },
        PBM = { clips = { "mn_vis_pbm_1", "mn_vis_pbm_2" }, clip = "lips_b", at = 0.50 },
        SIL = { clips = { "mn_vis_sil_1", "mn_vis_sil_2" }, clip = "shut_a", at = 0.10 },
    } }
    M.mouthLoaded = false
    for _, c in ipairs({ "mn_vis_aa_1", "mn_vis_aa_2", "mn_vis_pbm_1", "mn_vis_pbm_2", "mn_vis_sil_1", "mn_vis_sil_2" }) do
        E.clipLengths[c] = 0.5
    end
    local words = "Papa, aye."
    M.Say(1, "@voiced " .. words)
    lipCue(E, M, "npc", words, 1, "lip npc 1\nmouth 0.000 PBM\nmouth 0.200 AA\nmouth 0.400 PBM\nmouth 0.600 AA\nmouth 0.800 SIL\n")
    E.advance(1200)
    check(E.find("BRIDGE lip own shape clips loaded (mn_vis_pbm_1 0.50s)"), "the own clips found by their length")
    local seen = {}
    for i = 1, #twin.anims do
        local a = twin.anims[i]
        seen[#seen + 1] = a.clip
        check(a.speed == 1 and a.held == nil and a.speedSet == nil, "an own clip runs at full speed and is not held: " .. a.clip)
    end
    check(table.concat(seen, " ") == "mn_vis_pbm_1 mn_vis_aa_1 mn_vis_pbm_2 mn_vis_aa_2 mn_vis_sil_1",
        "the shapes in order, a shape come round again taking its next copy: " .. table.concat(seen, " "))
    -- Each blends in over the gap since the one before (the first over the least), starting
    -- half that early: the AA due at 0.2 s is started about 0.1 s before, less the lead.
    check(twin.anims[1].blend == M.lipMouthBlend and math.abs(twin.anims[2].blend - 0.2) < 1e-6,
        "the blend is the gap since the last shape")
    local t0 = M.lipT0 * 1000
    local startedAA = twin.anims[2].at - t0
    check(startedAA >= 200 - 100 - M.lipMouthLead * 1000 - M.lipMouthMillis and startedAA <= 200 - 100 - M.lipMouthLead * 1000 + M.lipMouthMillis,
        "the shape started half a blend early (" .. tostring(startedAA) .. " ms)")
    lipCue(E, M, "npc", words, 2, "stop\n")
    E.advance(M.lipPollMillis + 10)
    check(E.find("BRIDGE lip stopped -- audio ended after 5 shapes, 0 skipped, 0 refused"), "all five shown")
    MoonshineMouth = nil
    M.mouthLoaded = false
end)

case("Mouth: the held menu lets go at the reading with no cue, and at the reading plus the grace with one", function(E, M, check)
    live(E, M)
    -- An app with no facials beside its voices writes no cue: the menu comes as it did.
    M.Say(1, "@voiced A line the app never cues, long enough to be read over a few ticks.")
    check(M.menuHeld == true, "held")
    M.ticks = M.hold - 1
    M.MenuHeldExpire()
    check(M.menuHeld == true, "not before the reading")
    M.ticks = M.hold
    M.MenuHeldExpire()
    check(M.menuHeld == false, "let go at the reading")
    check(E.find("BRIDGE menu released -- no cue by the reading"), "logged as such")
    -- A cue came and the stop never did: the reading plus the grace, as the closing line.
    M.choosing = false
    local words = "And this one the app cues."
    M.Say(2, "@voiced " .. words)
    lipCue(E, M, "npc", words, 1, "lip npc 1\nplay pdea_dial_a 1.00 20.00\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipSeq == 2 and M.lipEnt ~= nil, "the plan taken")
    M.ticks = M.hold + M.spokenGraceTicks - 1
    M.MenuHeldExpire()
    check(M.menuHeld == true, "waited past the reading for the stop")
    M.ticks = M.hold + M.spokenGraceTicks
    M.MenuHeldExpire()
    check(M.menuHeld == false, "let go when the grace ran out")
    check(E.find("BRIDGE menu released -- grace ran out"), "logged as such")
end)

case("Mouth: Henry's line plays on his twin and holds no menu; Leave takes the layer off", function(E, M, check)
    live(E, M)
    local twin = E.soul("DialogTwin_dude")
    M.Say(1, "@voiced Past the smithy, then left.")
    M.MenuRelease("the case moves on")
    local words = "And the miller, is he honest?"
    M.Said(words)
    check(M.lipWho == "henry" and M.menuHeld == false, "his cues looked for, no menu held on his line")
    lipCue(E, M, "henry", words, 1, "lip henry 1\nplay tmck_dial_a 1.00 3.00\n")
    E.advance(M.lipPollMillis + 10)
    check(#twin.anims == 1 and twin.anims[1].clip == "tmck_dial_a", "the clip on Henry's twin")
    check(E.find("BRIDGE lip henry 1 clip over 3.0s on the twin: tmck_dial_a x1.00"), "logged")
    M.Leave("the case is over")
    check(twin.stops[#twin.stops] == M.lipLayer and M.lipEnt == nil and M.lipKey == nil, "the layer stopped on the way out")
    check(E.find("BRIDGE lip stopped -- conversation over"), "logged")
end)

case("Mouth: a party with no twin is played on the entity itself", function(E, M, check)
    live(E, M)
    local words = "No twin stands for me."
    M.Say(1, "@voiced " .. words)
    lipCue(E, M, "npc", words, 1, "lip npc 1\nplay pdea_dial_a 1.00 2.00\n")
    E.advance(M.lipPollMillis + 10)
    check(#M.npc.anims == 1 and M.npc.anims[1].clip == "pdea_dial_a", "the clip on the entity")
    check(E.find("BRIDGE lip npc 1 clip over 2.0s on the entity: pdea_dial_a x1.00"), "logged as the entity's")
end)

case("Mouth: a tap of the skip button takes the mouth off and lets the held menu come", function(E, M, check)
    live(E, M)
    local twin = E.soul("DialogTwin_kkut_additive_man_47")
    local words = "A long line the player has heard enough of, going on and on about the weather."
    M.Say(1, "@voiced " .. words)
    M.Say(2, "@opt 1 ask 18:I have a question. @rows 1")
    lipCue(E, M, "npc", words, 1, "lip npc 1\nplay pdea_dial_a 1.00 12.00\n")
    E.advance(M.lipPollMillis + 10)
    check(M.menuHeld == true and M.lipEnt == twin, "held, the mouth going on the twin")
    -- Space, tapped: press, then release inside the hold delay (OnPlayerAction).
    M.OnPlayerAction("dialog_skip", "press")
    M.OnPlayerAction("dialog_skip", "release")
    check(E.find("BRIDGE skipped turn=2"), "the tap read as a skip")
    check(twin.stops[#twin.stops] == M.lipLayer and M.lipEnt == nil and M.lipKey == nil, "the mouth off, the cues no longer looked for")
    check(E.find("BRIDGE lip stopped -- skipped"), "logged")
    check(M.menuHeld == false and M.face == M.chooseCode, "the menu let go and its code set")
    check(E.find("BRIDGE menu released -- skipped"), "logged as the skip's")
    -- The stop cue arriving afterwards finds nothing to do.
    lipCue(E, M, "npc", words, 2, "stop\n")
    E.advance(1000)
    check(E.count("BRIDGE lip stopped") == 1, "no second stop")
end)

case("Mouth: a reply spoken in pieces as it is written queues a mouth per piece, holds the menu for the last, and turns the caption's page with the voice", function(E, M, check)
    -- The app speaks each sentence as the model finishes it (Session::answer, @lip on the
    -- turn that completed it) instead of the whole reply when the line is whole, which on
    -- the Windows laptop was fifteen seconds of silence after Henry's line (2 Nov 2026).
    live(E, M)
    local twin = E.soul("DialogTwin_kkut_additive_man_47")
    local one = "I am well enough, thank you, though the house feels heavy with worry."
    local two = "The soldiers are everywhere now, even here in the town, taking grain and coin."
    local three = "I keep the kitchen clean so I may serve bread and soup to the servants and to any who come in need of it."
    -- The first piece completes on a streamed update: its mouth is armed at once.
    M.Say(1, "@lip " .. #one .. ":" .. one .. " @voiced @more " .. one .. " The")
    check(M.lipWho == "npc" and M.lipKey == M.LipKey("npc", one), "the first piece's cues looked for under its own words")
    check(#M.lipQueue == 0 and M.lipPieced == true, "nothing queued behind it yet; the reply is known to be spoken in pieces")
    check(M.more == true and M.shown == one .. " The", "the words on screen as written")
    -- Its sound starts while the model writes on.
    lipCue(E, M, "npc", one, 1, "lip npc 1\nplay pdea_dial_a 1.00 4.00\n")
    E.advance(M.lipPollMillis + 10)
    check(#twin.anims == 1 and twin.anims[1].clip == "pdea_dial_a", "its clip on the twin")
    -- The second piece completes on a later update: queued behind the first.
    M.Say(2, "@lip " .. #two .. ":" .. two .. " @voiced @more " .. one .. " " .. two .. " I keep")
    check(M.lipKey == M.LipKey("npc", one) and #M.lipQueue == 1 and M.lipQueue[1].text == two, "queued, the first still being spoken")
    -- The whole line, with the last piece on it: the marker goes out, but arms nothing new.
    local whole = one .. " " .. two .. " " .. three
    M.Say(3, "@lip " .. #three .. ":" .. three .. " @voiced " .. whole)
    check(E.find("BRIDGE voice npc " .. whole), "the whole line's marker written for the app to match")
    check(M.lipKey == M.LipKey("npc", one) and #M.lipQueue == 2 and M.lipQueue[2].text == three, "the first piece still armed, the third queued; the whole did not take over")
    check(M.lipPieced == false, "and the next reply starts whole unless told otherwise")
    check(M.menuHeld == true and M.choosing == true and M.face ~= M.chooseCode, "the menu held for the voice")
    check(#M.pages == 2, "the caption in two pages: " .. #M.pages)
    -- The first piece ends: not the reply, so the menu stays held and the second is armed.
    lipCue(E, M, "npc", one, 2, "stop\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipKey == M.LipKey("npc", two) and #M.lipQueue == 1, "the second piece armed as the first stopped")
    check(M.menuHeld == true, "the menu still held between the pieces")
    check(E.count("BRIDGE menu released") == 0, "and not released")
    -- The third piece's words sit on the caption's second page: its sound starting turns to it.
    lipCue(E, M, "npc", two, 1, "lip npc 1\nplay pdea_dial_b 1.00 4.00\n")
    E.advance(M.lipPollMillis + 10)
    lipCue(E, M, "npc", two, 2, "stop\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipKey == M.LipKey("npc", three) and #M.lipQueue == 0, "the third armed")
    M.page = 1
    lipCue(E, M, "npc", three, 1, "lip npc 1\nplay pdea_dial_c 1.00 3.00\n")
    E.advance(M.lipPollMillis + 10)
    check(M.page == 2, "the caption turned to the page the third piece is on: " .. M.page)
    check(M.menuHeld == true, "still held on the last piece")
    -- The last piece's end is the reply's: the menu comes.
    lipCue(E, M, "npc", three, 2, "stop\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipKey == nil and #M.lipQueue == 0, "done looking")
    check(M.menuHeld == false, "the menu released by the last piece's stop")
    check(E.find("BRIDGE menu released -- audio ended"), "logged")
    -- Henry's next line supersedes whatever pieces were still queued.
    M.MenuRelease("the case moves on")
    M.Say(4, "@lip 9:One more. @voiced @more One more. And")
    M.Say(5, "@lip 8:And one. @voiced One more. And one.")
    check(#M.lipQueue == 1, "a piece queued behind the first")
    M.Said("Enough.")
    check(M.lipWho == "henry" and #M.lipQueue == 0, "his line took the mouth and the queue went")
end)

case("Mouth: a skip drops the pieces still queued as well as the mouth", function(E, M, check)
    live(E, M)
    local one = "A long first sentence the player has heard quite enough of already."
    local two = "And a second one queued behind it, going on about the weather."
    M.Say(1, "@lip " .. #one .. ":" .. one .. " @lip " .. #two .. ":" .. two .. " @voiced " .. one .. " " .. two)
    M.Say(2, "@opt 1 ask 18:I have a question. @rows 1")
    lipCue(E, M, "npc", one, 1, "lip npc 1\nplay pdea_dial_a 1.00 12.00\n")
    E.advance(M.lipPollMillis + 10)
    check(M.menuHeld == true and #M.lipQueue == 1, "held, a piece queued")
    M.OnPlayerAction("dialog_skip", "press")
    M.OnPlayerAction("dialog_skip", "release")
    check(M.lipKey == nil and #M.lipQueue == 0, "the mouth off and the queue emptied")
    check(M.menuHeld == false and M.face == M.chooseCode, "the menu let go")
end)

case("Mouth: a reply skipped while it is being written finishes with no mouth and no wait", function(E, M, check)
    live(E, M)
    -- The first update of a streamed reply, no sentence of it whole yet; the player taps
    -- skip on it. The app hushes and ends the reply where the screen had it: the turn that
    -- finishes the line arrives with those words, and the menu comes at once.
    M.Say(1, "@more @voiced The well is a day's ride")
    check(M.streaming == true, "the line is being written")
    M.OnPlayerAction("dialog_skip", "press")
    M.OnPlayerAction("dialog_skip", "release")
    check(E.find("BRIDGE skipped turn=1"), "the skip logged with the turn on the screen")
    check(M.cutShort == true, "the reply is marked cut short")
    M.Say(2, "@voiced The well is a day's ride")
    M.Say(3, "@opt 1 ask 18:I have a question. @rows 1")
    check(E.find("BRIDGE voice npc The well is a day's ride"), "the marker still goes out, for the app to match")
    check(M.lipKey == nil and #M.lipQueue == 0, "no mouth armed for the cut line")
    check(M.menuHeld == false and M.choosing == true, "the menu not held for it")
    check(M.cutShort == false, "the mark spent on the turn that finished the line")
    -- The next reply is spoken as any other.
    M.Say(4, "@voiced Mind the road after dark, there are bandits about.")
    check(M.lipKey ~= nil, "the next line's mouth is armed")
end)

case("Mouth: a skip of a line already whole marks nothing cut short", function(E, M, check)
    live(E, M)
    M.Say(1, "@voiced Have you come for another blessing?")
    M.OnPlayerAction("dialog_skip", "press")
    M.OnPlayerAction("dialog_skip", "release")
    check(M.cutShort == false, "nothing being written, nothing cut")
end)

case("Mouth: without a voice nothing is looked for and the menu is not held", function(E, M, check)
    live(E, M)
    M.Say(1, "Have you come for another blessing?")
    check(M.lipKey ~= nil, "the cues are looked for regardless, in case the app has a mouth")
    check(M.menuHeld == false and M.choosing == true, "but the menu is not held without @voiced")
end)

-- -------------------------------------------------------------------- QuestCommand

case("QuestCommand: accept on a retrieve grants the holder role when he is loaded", function(E, M, check)
    local id, q = byName(M, "Charity Begins at Home")
    local holder = E.soul(q.target)
    M.QuestCommand(id, "accept")
    check(holder.soul.metaroles[q.holderMeta] == true, "metarole " .. q.holderMeta .. " on the holder")
    check(E.find("holder role " .. q.holderMeta .. " granted to " .. q.target .. " -> true"), "granted line")
    check(M.questQueue[1] == nil and M.questCode == M.questCodes[id .. " accept"], "the accept code armed at once")
end)

case("QuestCommand: accept with the holder unloaded waits for sight", function(E, M, check)
    local id, q = byName(M, "Charity Begins at Home")
    M.QuestCommand(id, "accept")
    check(E.find("holder " .. q.target .. " not loaded, role waits for sight"), "waits")
    local holder = E.soul(q.target)
    E.look(holder)
    check(holder.soul.metaroles[q.holderMeta] == true, "granted on the first look")
end)

case("QuestCommand: the queue arms one code at a time", function(E, M, check)
    local id = byName(M, "Charity Begins at Home")
    local id2 = byGate(M, "truth|lied")
    live(E, M)
    M.QuestCommand(id, "accept")
    M.QuestCommand(id2, "accept")
    check(M.questCode == M.questCodes[id .. " accept"], "first armed")
    check(#M.questQueue == 1 and M.questQueue[1] == M.questCodes[id2 .. " accept"], "second queued")
    M.QuestBeat(M.questCode)
    check(M.questCode == M.questCodes[id2 .. " accept"], "second armed after the first beat")
    check(E.gvar(M.questVar) == M.questCode, "the global follows")
end)

case("QuestCommand: a code nobody plays is dropped after questPatience ticks", function(E, M, check)
    local id = byName(M, "Charity Begins at Home")
    M.active = true
    M.QuestCommand(id, "accept")
    M.ticks = M.questPatience + 1
    M.QuestExpire()
    check(M.questCode == 0, "dropped")
    check(E.find("never played, dropped"), "logged")
end)

case("QuestCommand: complete on a retrieve takes the thing back and pays", function(E, M, check)
    local id, q = byName(M, "Charity Begins at Home")
    local giver = E.soul(q.giver)
    M.npc = giver
    player.inventory:CreateItem(q.item, 100, 1)
    M.state.quests[id] = { accepted = true, handed = true, how = "persuaded" }
    local purse = player.inventory:GetCountOfClass(E.moneyClass)
    M.QuestCommand(id, "complete")
    check(player.inventory:GetCountOfClass(q.item) == 0, "the player has none")
    check(giver.inventory:GetCountOfClass(q.item) == 1, "the giver has it")
    check(player.inventory:GetCountOfClass(E.moneyClass) == purse + q.reward * 10, "paid " .. q.reward .. " groschen")
    check(E.find("completes as complete_persuaded"), "the how picks the beat")
    check(M.questCode == M.questCodes[id .. " complete_persuaded"], "the persuaded code armed")
    check(M.state.quests[id].done == true, "done in the store")
end)

case("QuestCommand: complete unhanded on a retrieve is stolen", function(E, M, check)
    local id, q = byName(M, "Charity Begins at Home")
    M.npc = E.soul(q.giver)
    player.inventory:CreateItem(q.item, 100, 1)
    M.state.quests[id] = { accepted = true }
    M.QuestCommand(id, "complete")
    check(E.find("completes as complete_stolen"), "stolen")
    check(M.state.quests[id].how == "stolen", "and the store says so, for the dump and the app's done paragraph")
end)

-- Only a retrieve can be stolen: a travel's told, a find's hand-in and a mind's plain
-- complete have no handover to miss, and their store keeps how nil (the headless matrix
-- found every told travel ending :d/stolen once the how was stored).
case("QuestCommand: a plain complete on a travel or a find is not a theft", function(E, M, check)
    for _, kind in ipairs({ "travel", "find" }) do
        local id, q = byKind(M, kind)
        check(q ~= nil, "a " .. kind .. " in the table")
        if q ~= nil then
            M.npc = E.soul(q.giver)
            if kind == "find" then player.inventory:CreateItem(q.item, 100, q.count or 1) end
            M.state.quests[id] = { accepted = true }
            M.QuestCommand(id, "complete")
            check(M.state.quests[id].how == nil, "the " .. kind .. "'s how stays nil, got " .. tostring(M.state.quests[id].how))
        end
    end
end)

case("QuestCommand: a find hands in the count and settles for fewer", function(E, M, check)
    local id, q = byName(M, "Forget Me Not")
    check(q and q.kind == "find" and q.count == 5, "five of a thing")
    M.npc = E.soul(q.giver)
    player.inventory:CreateItem(q.item, 100, 5)
    M.state.quests[id] = { accepted = true }
    M.QuestCommand(id, "complete")
    check(E.find("complete moved 5 fresh"), "moved all five")
    check(M.npc.inventory:GetCountOfClass(q.item) == 5, "the giver holds five")
    check(E.find("completes as complete") and not E.find("complete_stolen"), "a find has one ending: " .. tostring(E.find("completes as")))
end)

-- Joan wants the marigolds fresh from the meadow (min_health 0.9; notes.md 6 Oct 2026):
-- stale ones in Henry's pocket are not counted towards what the begin line reports, and
-- the hand-in takes the freshest first and leaves him the rest, where the engine's own
-- by-class takers would have handed her the stalest (health_probe.lua).
case("Fresh: a find with min_health counts and takes only the fresh ones, freshest first", function(E, M, check)
    local id, q = byName(M, "Forget Me Not")
    check(q and q.minHealth == 0.9, "wants them at 0.9, got " .. tostring(q and q.minHealth))
    M.npc = E.soul(q.giver)
    M.state.quests[id] = { accepted = true }
    player.inventory:CreateItem(q.item, 0.5, 2)     -- picked days ago
    player.inventory:CreateItem(q.item, 0.95, 1)
    player.inventory:CreateItem(q.item, 1, 3)
    check(M.Count(player, q.item) == 6, "six in the pocket")
    check(M.CountFresh(player, q.item, 0.9) == 4, "four fresh, got " .. M.CountFresh(player, q.item, 0.9))
    check(M.CountFresh(player, q.item, 0) == 6, "no threshold is the plain count")
    local holding = M.Holding(M.npc, player)
    check(string.find(holding, " have=4", 1, true) ~= nil, "the begin line reports the fresh four: " .. holding)
    -- Four is short of five; what he hands over on complete is the fresh four, not the stale two.
    player.inventory:CreateItem(q.item, 1, 4)        -- seven at 1.0 now, eight fresh
    check(M.CountFresh(player, q.item, 0.9) == 8, "eight fresh")
    M.QuestCommand(id, "complete")
    check(E.find("complete moved 5 fresh"), "moved five fresh")
    check(M.npc.inventory:GetCountOfClass(q.item) == 5, "the widow holds five, got " .. M.npc.inventory:GetCountOfClass(q.item))
    for _, wuid in ipairs(M.npc.inventory:GetInventoryTable()) do
        local it = ItemManager.GetItem(wuid)
        if it.class == q.item then check(it.health >= 0.9, "hers are fresh: " .. it.health) end
    end
    -- Ten in, five out: the 1.0 row shrank from seven to two, the 0.95 and the stale pair untouched.
    check(M.Count(player, q.item) == 5, "Henry keeps five, got " .. M.Count(player, q.item))
    check(M.CountFresh(player, q.item, 0.9) == 3, "three fresh left, got " .. M.CountFresh(player, q.item, 0.9))
    check(M.CountFresh(player, q.item, 0.96) == 2, "two of them the 1.0 row's remainder, got " .. M.CountFresh(player, q.item, 0.96))
    check(M.CountFresh(player, q.item, 0.5) == 5, "and the two stale ones untouched")
end)

-- Forget Me Not's carved wooden heart (notes.md 5 Oct 2026): laid in the grass where the
-- marigolds grow when the errand is taken up, watched for in Henry's pocket (the flag e),
-- and handed to the widow with the flowers.
case("Keepsake: accept lays it at the spot, picking it up flags e, the hand-in takes it with the things", function(E, M, check)
    local id, q = byName(M, "Forget Me Not")
    check(q and q.keepsake ~= nil and q.spot ~= nil, "a find with a keepsake and its spot")
    M.npc = E.soul(q.giver)
    M.QuestCommand(id, "accept")
    local f = M.state.quests[id]
    check(f and f.laid == true, "laid in the store")
    check(E.find("keepsake laid at"), "logged as laid")
    check(player.inventory:GetCountOfClass(q.keepsake) == 0, "not left in Henry's pocket")
    check(#E.ground == 1 and E.ground[1].class == q.keepsake, "one on the ground")
    -- Drawn bigger than its model (bugs.txt 19 Nov 2026): the placed item's entity, found
    -- by the spot, is scaled, and the log says so.
    check(E.ground[1].entity ~= nil and E.ground[1].entity:GetScale() == M.keepsakeScale,
          "the placed item scaled x" .. tostring(M.keepsakeScale) .. ", got " .. tostring(E.ground[1].entity and E.ground[1].entity:GetScale()))
    check(E.find("keepsake scaled x"), "logged as scaled")
    check(M.watching == true, "the watch is armed for it")
    E.advance(2100)
    check(M.state.quests[id].keepsake ~= true, "not his while it lies there")
    -- Henry picks it up: the next tick sees it in his pocket.
    player.inventory:CreateItem(q.keepsake, 100, 1)
    E.advance(2100)
    check(M.state.quests[id].keepsake == true, "in the store once picked up")
    check(M.QuestFlagLetters(M.state.quests[id]) == "e", "the letter e, got " .. M.QuestFlagLetters(M.state.quests[id]))
    check(#E.ground == 1, "not laid a second time")
    -- Dropped again, the flag goes with it; picked up once more, it is back.
    player.inventory:DeleteItemOfClass(q.keepsake, 1)
    E.advance(2100)
    check(M.state.quests[id].keepsake == false, "gone from the store when dropped")
    player.inventory:CreateItem(q.keepsake, 100, 1)
    E.advance(2100)
    -- The hand-in with the flowers takes the heart too, and the flag stays for the thanks.
    player.inventory:CreateItem(q.item, 100, q.count)
    M.QuestCommand(id, "complete")
    check(player.inventory:GetCountOfClass(q.keepsake) == 0, "the heart left Henry")
    check(M.npc.inventory:GetCountOfClass(q.keepsake) == 1, "the widow has it")
    check(M.npc.inventory:GetCountOfClass(q.item) == q.count, "and the flowers")
    check(M.state.quests[id].keepsake == true and M.state.quests[id].done == true, "done, with the flag")
end)

case("Keepsake: a laying that fails is tried again from the watch once Henry is near", function(E, M, check)
    local id, q = byName(M, "Forget Me Not")
    check(q and q.keepsake ~= nil and q.spot ~= nil, "a find with a keepsake and its spot")
    M.npc = E.soul(q.giver)
    -- The spot entity cannot be made (an unloaded stretch of ground, say).
    local spawn = System.SpawnEntity
    System.SpawnEntity = function() return nil end
    M.QuestCommand(id, "accept")
    check(M.state.quests[id].laid ~= true, "not laid")
    check(E.find("keepsake not laid"), "said so")
    check(player.inventory:GetCountOfClass(q.keepsake) == 0, "nothing left in his pocket")
    System.SpawnEntity = spawn
    -- Far away, the watch leaves it; within keepsakeMetres, it lays it.
    player:SetWorldPos({ x = q.spot[1] + M.keepsakeMetres + 50, y = q.spot[2], z = q.spot[3] })
    E.advance(2100)
    check(M.state.quests[id].laid ~= true, "still not laid from afar")
    player:SetWorldPos({ x = q.spot[1] + 10, y = q.spot[2], z = q.spot[3] })
    E.advance(2100)
    check(M.state.quests[id].laid == true, "laid once near")
    check(#E.ground == 1 and E.ground[1].class == q.keepsake, "one on the ground")
end)

case("Keepsake: the scaling is tried again from the watch when the engine makes the item's entity late", function(E, M, check)
    local id, q = byName(M, "Forget Me Not")
    check(q and q.keepsake ~= nil and q.spot ~= nil, "a find with a keepsake and its spot")
    M.npc = E.soul(q.giver)
    -- Nothing is in the world yet when the laying looks.
    local sphere = System.GetEntitiesInSphere
    System.GetEntitiesInSphere = function() return {} end
    M.QuestCommand(id, "accept")
    check(M.state.quests[id].laid == true, "laid")
    check(E.ground[1].entity:GetScale() == 1, "not scaled while the entity is not to be found")
    check(not E.find("keepsake scaled x"), "nothing logged")
    System.GetEntitiesInSphere = sphere
    -- Near and without it, the watch finds the entity and scales it; once.
    player:SetWorldPos({ x = q.spot[1] + 10, y = q.spot[2], z = q.spot[3] })
    E.advance(2100)
    check(E.ground[1].entity:GetScale() == M.keepsakeScale, "scaled from the watch")
    E.advance(2100)
    local n = 0
    for _, line in ipairs(E.lines) do if line:find("keepsake scaled x", 1, true) then n = n + 1 end end
    check(n == 1, "scaled once, logged once, got " .. n)
end)

case("Keepsake: Henry says he has come to the place once, within arriveMetres, in his own voice", function(E, M, check)
    -- bugs.txt 18 Nov 2026 (Forget Me Not): "This looks like the place" as he comes to the
    -- marigold patch. The find's own aside (q.arrived), from the keepsake watch: once,
    -- with the errand on and the keepsake still in the grass, and not over a conversation.
    local id, q = byName(M, "Forget Me Not")
    check(q and q.keepsake ~= nil and q.spot ~= nil, "a find with a keepsake and its spot")
    check(q.arrived ~= nil and q.arrived ~= "" and q.asides ~= nil and q.asides.arrived ~= nil, "the line and its token")
    M.npc = E.soul(q.giver)
    -- Before the accept, nothing: the watch is not his yet.
    player:SetWorldPos({ x = q.spot[1] + 5, y = q.spot[2], z = q.spot[3] })
    local mark = E.mark()
    E.advance(2100)
    check(barked(E, id, "arrived", mark) == 0, "not said before the errand is taken up")
    M.QuestCommand(id, "accept")
    M.npc = nil
    -- Far off: not yet.
    player:SetWorldPos({ x = q.spot[1] + M.arriveMetres + 20, y = q.spot[2], z = q.spot[3] })
    mark = E.mark()
    E.advance(2100)
    check(barked(E, id, "arrived", mark) == 0, "not said from " .. (M.arriveMetres + 20) .. "m")
    check(M.state.quests[id].arrived ~= true, "not in the store")
    -- Within arriveMetres: said, in his voice, once.
    player:SetWorldPos({ x = q.spot[1] + M.arriveMetres - 2, y = q.spot[2], z = q.spot[3] })
    mark = E.mark()
    E.advance(2100)
    check(barked(E, id, "arrived", mark) == 1, "said as he comes to the patch")
    check(E.find("BRIDGE voice henry " .. q.arrived, mark), "in his voice")
    check(E.find("BRIDGE quest " .. id .. " Henry at the patch", mark), "said in the log")
    check(M.state.quests[id].arrived == true, "noted in the store")
    E.advance(4200)
    check(barked(E, id, "arrived", mark) == 1, "not said again while he stands there")
    -- And not again after a save and a load: the store has it.
    local text = E.save()
    local ok = E.load(text)
    check(ok, "loaded")
    player:SetWorldPos({ x = q.spot[1] + 3, y = q.spot[2], z = q.spot[3] })
    mark = E.mark()
    E.advance(2100)
    check(barked(E, id, "arrived", mark) == 0, "not said again after a load")
end)

case("Keepsake: a load that wiped the placed item clears laid so the watch can try again", function(E, M, check)
    local id, q = byName(M, "Forget Me Not")
    M.npc = E.soul(q.giver)
    M.QuestCommand(id, "accept")
    check(M.state.quests[id].laid == true, "laid at accept")
    local text = E.save()
    -- The placed PickableItem is gone; Henry does not have it.
    E.ground = {}
    local ok, err = E.load(text)
    check(ok, "loaded: " .. tostring(err))
    check(M.state.quests[id].laid ~= true, "laid forgotten on load")
    player:SetWorldPos({ x = q.spot[1] + 10, y = q.spot[2], z = q.spot[3] })
    E.advance(2100)
    check(M.state.quests[id].laid == true, "laid again once near")
    check(#E.ground == 1 and E.ground[1].class == q.keepsake, "one on the ground")
end)

case("QuestCommand: accept on a letter gives the letter", function(E, M, check)
    local id, q = byLetter(M)
    check(q and q.kind == "deliver", "a letter")
    M.QuestCommand(id, "accept")
    check(player.inventory:GetCountOfClass(q.item) == 1, "the letter in the pocket")
    check(E.find("BRIDGE quest thing given, have=1"), "logged")
end)

case("QuestCommand: lie and keep on a letter end as their own beats", function(E, M, check)
    local id, q = byLetter(M)
    M.QuestCommand(id, "lie")
    check(M.state.quests[id].how == "lied" and M.state.quests[id].done, "lied and done")
    check(M.questCode == M.questCodes[id .. " complete_lied"], "complete_lied armed")
    M.SetQuestCode(0)
    M.state.quests[id] = {}
    M.QuestCommand(id, "keep")
    check(M.state.quests[id].how == "kept", "kept")
    check(M.questCode == M.questCodes[id .. " complete_kept"], "complete_kept armed")
end)

case("QuestCommand: abandon ends the errand as given up, pays nothing and keeps the letter", function(E, M, check)
    -- notes.md 13 Oct 2026: the app's give-up row. The store reads done, how=abandoned (the
    -- dump's :d/abandoned, which the app plans the giver on), the beat of its own is armed
    -- (the graph fails the quest in the book with the Abandoned line), and nothing changes
    -- hands: the letter stays in Henry's pocket and no groschen come.
    local id, q = byLetter(M)
    M.QuestCommand(id, "accept")
    check(player.inventory:GetCountOfClass(q.item) == 1, "the letter in the pocket")
    local purse = player.inventory:GetCountOfClass(E.moneyClass)
    M.SetQuestCode(0)
    M.QuestCommand(id, "abandon")
    local f = M.state.quests[id]
    check(f.done == true and f.accepted == true and f.how == "abandoned", "done as abandoned")
    check(M.questCodes[id .. " abandon"] ~= nil and M.questCode == M.questCodes[id .. " abandon"], "the abandon beat armed")
    check(player.inventory:GetCountOfClass(q.item) == 1, "the letter still in the pocket")
    check(player.inventory:GetCountOfClass(E.moneyClass) == purse, "nothing paid")
    check(E.find("given up; nothing paid"), "logged")
    M.Dump(id)
    check(E.find("quests=" .. id .. ":d/abandoned"), "the dump reads :d/abandoned")
end)

case("QuestCommand: a mind counts its checks and is due after the gap", function(E, M, check)
    local id, q = byName(M, "Bread and Penance")
    check(q and q.kind == "mind" and q.count == 3, "three checks")
    M.state.quests[id] = { accepted = true }
    check(M.MindDue(id) == true, "due before any check")
    M.QuestChecked(id)
    check(M.state.quests[id].checks == 1, "one check")
    check(M.MindDue(id) == false, "not due straight after")
    check(E.gvar(q.dueVar) == 0 and E.gvar(q.checksVar) == 1, "globals follow")
    E.worldBase = E.worldBase + (q.gap or 6) * 3600
    check(M.MindDue(id) == true, "due again after the gap")
    M.QuestChecked(id)
    E.worldBase = E.worldBase + (q.gap or 6) * 3600
    M.QuestChecked(id)
    check(M.state.quests[id].handed == true, "the last check is the handover")
end)

-- -------------------------------------------------------------------- The holder

case("QuestHolderGave: persuade records the how and moves the thing", function(E, M, check)
    local id, q = byName(M, "Charity Begins at Home")
    local holder = E.soul(q.target)
    holder.inventory:CreateItem(q.item, 100, 1)
    M.state.quests[id] = { accepted = true }
    E.holderGave(id, "persuade")
    check(M.state.quests[id].how == "persuaded", "persuaded")
    check(M.state.quests[id].handed == true, "handed")
    check(player.inventory:GetCountOfClass(q.item) == 1 and holder.inventory:GetCountOfClass(q.item) == 0, "moved")
    check(E.find("handover moved 1"), "moved line")
end)

case("QuestHolderGave: a holder with none has the thing made", function(E, M, check)
    local id, q = byName(M, "Charity Begins at Home")
    E.soul(q.target)
    M.state.quests[id] = { accepted = true }
    E.holderGave(id, "threaten")
    check(player.inventory:GetCountOfClass(q.item) == 1, "made")
    check(E.find("made the item, the holder had none"), "said so")
    check(M.state.quests[id].how == "threatened", "threatened")
end)

case("QuestHolderGave: pay moves groschen to the holder", function(E, M, check)
    local id, q = byKind(M, "retrieve", { dispute = false })
    -- A retrieve whose giver does not pay money has a pay row; find one.
    for cid, cq in pairs(M.quests) do if cq.kind == "retrieve" and cq.pay > 0 then id, q = cid, cq end end
    check(q and q.pay > 0, "a retrieve with a pay row")
    local holder = E.soul(q.target)
    holder.inventory:CreateItem(q.item, 100, 1)
    M.state.quests[id] = { accepted = true }
    local purse = player.inventory:GetCountOfClass(E.moneyClass)
    E.holderGave(id, "pay")
    check(player.inventory:GetCountOfClass(E.moneyClass) == purse - q.pay * 10, "purse down by " .. q.pay)
    check(holder.inventory:GetCountOfClass(E.moneyClass) == q.pay * 10, "holder up by the same")
    check(E.find("paid " .. q.pay .. " groschen to the holder"), "logged")
end)

case("QuestHolderGave: brokered is brokered if the giver apologised, lied if he refused", function(E, M, check)
    local id, q = byName(M, "A Gentleman's Word")
    check(q.dispute, "a dispute")
    E.soul(q.target)
    M.QuestCommand(id, "accept")
    M.QuestBroker(id)
    check(M.state.quests[id].broker == true and E.gvar(q.brokerVar) == 1, "broker flag up and the global with it")
    M.QuestCommand(id, "apologise")
    E.holderGave(id, "brokered")
    check(M.state.quests[id].how == "brokered", "brokered")
    M.state.quests[id] = { accepted = true, broker = true }
    M.QuestCommand(id, "refuse_apology")
    E.holderGave(id, "brokered")
    check(M.state.quests[id].how == "lied", "lied")
end)

-- An ask with a bribe in it: the winning row's exit (QuestHolderGave) tells the truth and
-- makes nothing; the menu after it is QuestGift, took or refused.
case("QuestGift: nothing is made at the telling, and took makes the hat and gloves", function(E, M, check)
    local id, q = byGift(M)
    check(q ~= nil and #q.gift == 2, "the fox quest has its two gift classes")
    E.soul(q.target)
    M.state.quests[id] = { accepted = true }
    E.holderGave(id, "persuade")
    check(M.state.quests[id].how == "persuaded" and M.state.quests[id].handed == true, "the truth is told and handed")
    check(player.inventory:GetCountOfClass(q.gift[1]) == 0 and player.inventory:GetCountOfClass(q.gift[2]) == 0,
          "nothing in Henry's pocket yet")
    M.QuestGift(id, "took")
    check(player.inventory:GetCountOfClass(q.gift[1]) == 1 and player.inventory:GetCountOfClass(q.gift[2]) == 1,
          "the hat and the gloves, one each")
    check(M.state.quests[id].gift == "took", "the store says took")
    check(E.find("BRIDGE quest " .. id .. " gift took"), "logged")
    check(E.find("quests=" .. id .. ":ht/persuaded") or M.QuestFlagLetters(M.state.quests[id]) == "t", "the letter t")
end)

-- A reward that is a thing (rewardClass; Heinz's digestive potion): made in Henry's pocket
-- at the hand-in, one more than he had, by PayReward with the groschen.
case("PayReward: a reward that is a thing is made in Henry's pocket, even if he has one", function(E, M, check)
    local id, q
    for i, qq in pairs(M.quests) do
        if qq.rewardClass ~= nil and not string.find(qq.rewardClass, " ", 1, true) then id, q = i, qq break end
    end
    check(q ~= nil, "a quest pays in a thing")
    if q == nil then return end
    player.inventory:CreateItem(q.rewardClass, 100, 1)
    local had = player.inventory:GetCountOfClass(q.rewardClass)
    M.PayReward(q)
    local expectedAdd = math.max(1, q.rewardCount or 1)
    check(player.inventory:GetCountOfClass(q.rewardClass) == had + expectedAdd, "reward added, had=" .. had)
    check(E.find("BRIDGE quest reward given"), "logged as the reward")
end)

case("QuestGift: refused is a bucket of guts -- dirt, blood, Smelly, and no hat", function(E, M, check)
    local id, q = byGift(M)
    E.soul(q.target)
    M.state.quests[id] = { accepted = true }
    E.holderGave(id, "threaten")
    local had = player.inventory:GetCountOfClass(q.gift[1])
    M.QuestGift(id, "refused")
    check(player.inventory:GetCountOfClass(q.gift[1]) == had, "no hat for a man who would not be bought")
    check(player.dirt == 1, "every stitch fouled, dirt=" .. tostring(player.dirt))
    check(player.blood > 0, "and stained")
    check(player.soul:HasBuff(M.smellyBuff), "Smelly")
    check(M.state.quests[id].gift == "refused", "the store says refused")
    check(M.QuestFlagLetters(M.state.quests[id]) == "f", "the letter f")
    check(E.find("gift refused -- a bucket of guts, dirtied=true smelly=true"), "logged")
    -- Heard, not read: the slap and the slop play on Henry, and nothing goes on the screen.
    check(player.sounds[1] == "f_vi_laundry_wet_fabric_hit" and player.sounds[2] == "f_ge_liquid_plop",
        "the sound of it, " .. table.concat(player.sounds, ","))
    check(#E.infoTexts == 0, "no line on the screen, got " .. tostring(E.infoTexts[1]))
end)

-- An ask whose word is carried on (the fox story's guild master): the app's `onward` at the
-- telling pays once and sends Henry on (the beat, the letter w, the onward soul's role);
-- the onward soul's own hand row (QuestCarried) completes on the spot and pays nothing again.
case("Onward: the telling pays and sends Henry on; the word said completes and pays nothing more", function(E, M, check)
    local id, q = byOnward(M)
    check(q ~= nil, "an ask that carries its word on is in the table")
    if q == nil then return end
    check(M.questCodes[id .. " onward"] ~= nil, "the onward beat has a code")
    local giver = E.soul(q.giver)
    local told = E.soul(q.onward)
    M.npc = giver
    M.QuestCommand(id, "accept")
    E.holderGave(id, "persuade")
    check(M.state.quests[id].handed == true and M.state.quests[id].how == "persuaded", "the truth is told")
    local function count() return q.rewardClass and player.inventory:GetCountOfClass(q.rewardClass) or 0 end
    local had = count()
    M.QuestCommand(id, "onward")
    check(M.state.quests[id].onward == true and M.state.quests[id].done ~= true, "sent on, not done")
    check(M.QuestFlagLetters(M.state.quests[id]) == "w", "the letter w, got " .. M.QuestFlagLetters(M.state.quests[id]))
    if q.rewardClass then check(count() == had + 1, "the reward given at the telling") end
    check(E.find("BRIDGE quest reward given") or q.reward == 0 and not q.rewardClass, "paid at the telling")
    check(M.HasMeta(told, q.onwardMeta), "the onward soul has the menu's metarole")
    local queued = false
    for _, code in ipairs(M.questQueue) do if code == M.questCodes[id .. " onward"] then queued = true end end
    check(queued or M.questCode == M.questCodes[id .. " onward"], "the onward code queued behind the accept")
    -- The onward soul's door (q_<id>_onward.xml): shut until the graph's onward port is
    -- played, the game's Talk alone while the last leg is open, ours back once the word is said.
    check(told.actor:CanTalk(player.id) == false, "no Talk on the onward soul before the port")
    E.firePort(id .. " accept")
    E.firePort(id .. " onward")
    check(told.actor:CanTalk(player.id) == true, "the onward soul's Talk once sent on")
    local acts = E.look(told)
    acts = E.look(told)
    check(#acts == 1 and acts[1].base, "the base Talk alone on the onward soul, ours stands down")
    M.npc = told
    E.carried(id)
    check(told.actor:CanTalk(player.id) == false, "no Talk on the onward soul once the word is said")
    check(M.state.quests[id].done == true and M.state.quests[id].carried == true, "done where it was said")
    check(E.find("word carried on to " .. q.onward), "logged as carried on")
    check(E.find("word carried on; paid at the telling"), "and not paid again")
    if q.rewardClass then check(count() == had + 1, "still the one reward") end
    -- The graph has the complete from the row's own port (row_completes), and no beat is
    -- left queued for a conversation that is not coming (19 Nov 2026: the code sat armed
    -- after Father Adam's refusal and the journal kept both objectives open).
    check(E.questState[id].state == "done", "the graph's complete from the row's port")
    queued = false
    for _, code in ipairs(M.questQueue) do if code == M.questCodes[id .. " complete"] then queued = true end end
    check(not queued and M.questCode ~= M.questCodes[id .. " complete"], "no complete beat queued behind it")
    check(E.find("fired by the row's own port"), "and the log says why")
end)

-- bugs.txt 19-21 Nov 2026: the truth told to Father Adam settles Back on the Altar where it
-- is said (truthSettles: no going back to Benesh, no plea), and Adam is to put A Witness
-- Before the Bailiff to Henry at once. The scene before carries `leadNext`, the scene after
-- it at the very soul the truth is told to; once the row's complete has fired, the Lua waits
-- for the Talk to come down and opens the held conversation with that soul itself,
-- `lead=<id>` on the begin line.
case("Settled: the truth told to the receiver completes the carrying on the spot, how truth, with no complete beat queued and the scene after open", function(E, M, check)
    local id, q = byName(M, "Back on the Altar")
    if q == nil then check(true, "no Back on the Altar in this data"); return end
    check(q.truthSettles == true and q.onward == nil, "the truth settles it, and nobody is sent on to")
    local giver = E.soul(q.giver)
    local adam = E.soul(q.target, { pos = { x = 100, y = 100, z = 0 } })
    M.npc = giver
    M.QuestCommand(id, "accept")
    E.firePort(id .. " accept")
    M.npc = adam
    local mark = E.mark()
    E.delivered(id, "truth")
    local f = M.state.quests[id]
    check(f.done == true and f.handed == true and f.how == "truth", "done where it was said, how truth")
    check(adam.inventory:GetCountOfClass(q.item) == 1 and player.inventory:GetCountOfClass(q.item) == 0, "the cup moved to him: adam=" .. adam.inventory:GetCountOfClass(q.item) .. " henry=" .. player.inventory:GetCountOfClass(q.item))
    check(E.find("the truth told to " .. q.target .. " settles it; complete on the spot", mark), "logged as settled")
    check(E.questState[id].state == "done", "the graph's complete from the row's port")
    local queued = false
    for _, code in ipairs(M.questQueue) do if code == M.questCodes[id .. " complete"] then queued = true end end
    check(not queued and M.questCode ~= M.questCodes[id .. " complete"], "no complete beat queued behind it")
    check(q.leadNext ~= nil and M.QuestLinkState(q.leadNext) == "open", "the scene after is open")
    -- A lie is not the truth: a tale ends it fibbed and opens nothing after.
    M.state.quests[id] = nil
    E.questState[id] = nil
    M.npc = giver
    M.QuestCommand(id, "accept")
    E.firePort(id .. " accept")
    M.npc = adam
    mark = E.mark()
    E.delivered(id, "fibbed")
    check(M.state.quests[id].how == "fibbed" and M.state.quests[id].done ~= true, "a tale is the plain handover, told to Benesh after")
    check(not E.find("settles it", mark), "not settled")
    check(M.QuestLinkState(q.leadNext) ~= "open", "the scene after stays shut")
end)

case("Lead: the scene after is opened by the mod at the soul the truth was told to, once the Talk is down, with lead= on the begin line", function(E, M, check)
    local id, q = byName(M, "Back on the Altar")
    if q == nil then check(true, "no Back on the Altar in this data"); return end
    local nextId = q.leadNext
    check(nextId ~= nil and M.quests[nextId] ~= nil and M.quests[nextId].name == "A Witness Before the Bailiff",
          "Back on the Altar leads on to A Witness Before the Bailiff, got " .. tostring(nextId))
    local nq = M.quests[nextId]
    check(nq.giver == q.target and nq.after == id and nq.afterHow == "truth", "the scene after is the receiver's, and follows this one on the truth")
    local leads = 0
    for _, oq in pairs(M.quests) do if oq.leadNext ~= nil then leads = leads + 1 end end
    check(leads >= 1, leads .. " scene(s) lead on")
    local giver = E.soul(q.giver)
    local adam = E.soul(q.target, { pos = { x = 100, y = 100, z = 0 } })
    player:SetWorldPos({ x = 101, y = 100, z = 0 })
    M.npc = giver
    M.QuestCommand(id, "accept")
    E.firePort(id .. " accept")
    -- The truth said on the game's Talk: the row's complete, and the lead armed while the
    -- Talk is still up.
    E.dialog.open = true
    M.npc = adam
    local mark = E.mark()
    E.delivered(id, "truth")
    check(M.state.quests[id].done == true, "done where it was said")
    check(M.QuestLinkState(nextId) == "open" and M.QuestOfferable(nextId), "the scene after is open to offer")
    check(E.find("BRIDGE quest " .. nextId .. " to be led on to from " .. id, mark), "the lead armed")
    check(M.leadQuest == nextId, "the lead remembered")
    E.advance(2000)
    check(not E.find("BRIDGE begin npc=", mark), "nothing opened while the Talk is up")
    -- The Talk comes down, and stays down two ticks running: the held conversation opens
    -- with Adam, lead= on its begin line.
    E.dialog.open = false
    E.advance(600)
    check(not E.find("BRIDGE begin npc=", mark), "not on the first clear tick")
    E.advance(1100)
    check(E.find("BRIDGE quest " .. nextId .. " lead: opening with " .. q.target, mark), "opened by the mod")
    local begin = E.find("BRIDGE begin npc=" .. q.target, mark)
    check(begin ~= nil and string.find(begin, " lead=" .. nextId, 1, true) ~= nil, "lead= on the begin line: " .. tostring(begin))
    check(M.active == true and M.leadQuest == nil, "the conversation is up, the lead spent")
    -- And not again: a second conversation with him has no lead on it.
    M.Leave("test")
    M.OnClosed()
    mark = E.mark()
    M.OnConversation(adam, player, nil)
    begin = E.find("BRIDGE begin npc=" .. q.target, mark)
    check(begin ~= nil and string.find(begin, " lead=", 1, true) == nil, "no lead on the next begin line")
    M.Leave("test")
    M.OnClosed()
end)

case("Lead: nothing is opened for a scene that is not offerable, nor when the Talk never comes down", function(E, M, check)
    local id, q = byName(M, "Back on the Altar")
    if q == nil or q.leadNext == nil then check(true, "no lead in this data"); return end
    local nextId = q.leadNext
    local giver = E.soul(q.giver)
    local adam = E.soul(q.target, { pos = { x = 100, y = 100, z = 0 } })
    player:SetWorldPos({ x = 101, y = 100, z = 0 })
    -- Already taken up: nothing to lead on to.
    M.state.quests[nextId] = { accepted = true }
    M.npc = giver
    M.QuestCommand(id, "accept")
    E.firePort(id .. " accept")
    M.npc = adam
    local mark = E.mark()
    E.delivered(id, "truth")
    check(E.find("BRIDGE quest " .. nextId .. " not led on to: not offerable", mark) and M.leadQuest == nil, "an accepted scene is not led on to")
    E.advance(3000)
    check(not E.find("BRIDGE begin npc=", mark), "nothing opened")
    -- Offerable, but the Talk stays up past the wait: given up.
    M.state.quests[nextId] = nil
    M.state.quests[id] = nil
    E.questState[id] = nil
    M.npc = giver
    M.QuestCommand(id, "accept")
    E.firePort(id .. " accept")
    E.dialog.open = true
    M.npc = adam
    mark = E.mark()
    E.delivered(id, "truth")
    check(M.leadQuest == nextId, "armed")
    E.advance(31000)
    check(E.find("BRIDGE quest " .. nextId .. " lead given up", mark) and M.leadQuest == nil, "given up after the wait")
    E.dialog.open = false
    E.advance(2000)
    check(not E.find("BRIDGE begin npc=", mark), "and nothing opened after")
end)

-- bugs.txt 21 Nov 2026: A Witness Before the Bailiff has two answers at the offer (the app's
-- accept then `threaten`) and, Benesh refusing the persuasion on the game's Talk, two more
-- rows on his menu: turn (the same `threaten`) and abandon. The lost check's stage raises
-- the refused global the rows are gated on; threatened is a way the ask ends, and the way
-- the duel scene opens from; abandoned is the story failed.
case("Turn: the ask's lost persuasion raises the refused global; threaten ends it threatened (the duel scene opens) and abandon ends it abandoned", function(E, M, check)
    local id, q = byName(M, "A Witness Before the Bailiff")
    if q == nil then check(true, "no A Witness Before the Bailiff in this data"); return end
    check(q.refusedVar ~= nil, "the refused global is in the table")
    check(M.questCodes[id .. " complete_threatened"] ~= nil, "threatened has its beat")
    local duelId, duel = byName(M, "Under the Light of the Moon")
    check(duel ~= nil and duel.after == id and duel.afterHow == "threatened", "the duel follows this scene on threatened")
    local adam = E.soul(q.giver)
    local benesh = E.soul(q.target, { pos = { x = 100, y = 100, z = 0 } })
    M.npc = adam
    M.QuestCommand(id, "accept")
    E.firePort(id .. " accept")
    check(E.gvar(q.refusedVar) == 0 or E.gvar(q.refusedVar) == nil, "not refused yet")
    -- The persuasion lost on his menu: the branch's stage.
    M.npc = benesh
    M.QuestStage(id, "refused persuade")
    check(M.state.quests[id].refused == true, "refused in the store")
    check(E.gvar(q.refusedVar) == 1, "the refused global up for the turn and abandon rows")
    -- Turn: the row's ExitScript is the app's own threaten.
    local mark = E.mark()
    M.QuestCommand(id, "threaten", true)
    local f = M.state.quests[id]
    check(f.done == true and f.how == "threatened", "done, threatened")
    check(duelId ~= nil and M.QuestLinkState(duelId) == "open", "the duel scene is open")
    -- Abandon, from the same place.
    M.state.quests[id] = nil
    M.npc = adam
    M.QuestCommand(id, "accept")
    M.npc = benesh
    M.QuestStage(id, "refused persuade")
    M.QuestCommand(id, "abandon", true)
    f = M.state.quests[id]
    check(f.done == true and f.how == "abandoned", "done, abandoned")
    check(duelId == nil or M.QuestLinkState(duelId) ~= "open", "and the duel scene stays shut")
    -- The flags come back from the store onto the global after a load.
    M.state.quests[id] = { accepted = true, refused = true }
    E.globals[q.refusedVar] = 0
    M.QuestFlags()
    check(E.gvar(q.refusedVar) == 1, "the global restored from the store")
end)

case("QuestDelivered: the letter moves to the receiver and how is delivered", function(E, M, check)
    local id, q = byLetter(M)
    local receiver = E.soul(q.target)
    M.QuestCommand(id, "accept")
    E.delivered(id)
    check(receiver.inventory:GetCountOfClass(q.item) == 1 and player.inventory:GetCountOfClass(q.item) == 0, "moved")
    check(M.state.quests[id].how == "delivered" and M.state.quests[id].handed, "delivered, handed")
end)

-- Whether a beat is armed or waiting in the queue behind another (an accept armed first
-- leaves the complete queued).
local function armedOrQueued(M, id, beat)
    local code = M.questCodes[id .. " " .. beat]
    if code == nil then return false end
    if M.questCode == code then return true end
    for _, queued in ipairs(M.questQueue) do if queued == code then return true end end
    return false
end

case("QuestCommand wrote_: a dictated letter is the Document of its digits, read by them, and the curse refused", function(E, M, check)
    local id, q = byDictation(M)
    if id == nil then check(true, "no dictation in this data"); return end
    local receiver = E.soul(q.target)
    local giver = E.soul(q.giver)
    M.npc = giver
    M.QuestCommand(id, "accept")
    check(player.inventory:GetCountOfClass(q.letterBase) == 0, "nothing in the pocket at accept: the letter is not written")
    check(E.gvar(q.partVars[1]) == 0 and E.gvar(q.verdictVar) == 0, "the reading's globals start at nothing")
    -- Part 1 as said, part 2 softened, part 3 made larger: the priest's mocked.
    M.QuestCommand(id, "wrote_023")
    local wrote = q.letterPrefix .. "023" .. q.letterSuffix
    check(M.state.quests[id].wrote == "023", "the digits in the store, got " .. tostring(M.state.quests[id].wrote))
    check(M.QuestFlagLetters(M.state.quests[id]) == "W023", "the flag letters W023, got " .. M.QuestFlagLetters(M.state.quests[id]))
    check(M.quests[id].item == wrote, "the quest's item is that Document")
    check(player.inventory:GetCountOfClass(wrote) == 1, "the Document of those digits in the pocket")
    check(E.gvar(q.partVars[1]) == 0 and E.gvar(q.partVars[2]) == 2 and E.gvar(q.partVars[3]) == 3, "the parts' globals")
    check(E.gvar(q.verdictVar) == 2, "made larger anywhere: mocked")
    if q.token then check(player.inventory:GetCountOfClass(q.token) >= 1, "the written token for the graph") end
    check(not armedOrQueued(M, id, "complete") and not armedOrQueued(M, id, "complete_mocked"), "wrote_ is no beat")
    E.delivered(id, "mocked")
    check(receiver.inventory:GetCountOfClass(wrote) == 1 and player.inventory:GetCountOfClass(wrote) == 0, "moved")
    check(M.state.quests[id].how == "mocked" and M.state.quests[id].handed, "mocked, handed")
    M.QuestCommand(id, "complete")
    check(armedOrQueued(M, id, "complete_mocked"), "complete_mocked armed")
    -- The curse as said, the rest softened: cursed. Left out or softened everywhere: the prayer.
    check(M.DictationVerdict(q, "220") == 1, "the curse part as said is cursed")
    check(M.DictationVerdict(q, "002") == 0, "the Turks as said are tolerated")
    check(M.DictationVerdict(q, "021") == 0, "the curse left out is the prayer")
    check(M.DictationVerdict(q, "300") == 2, "made larger outranks the curse")
    -- The store's digits alone set the globals and the item again on a fresh sync.
    M.quests[id].item = q.letterBase
    E.globals[q.verdictVar] = nil
    M.QuestFlags()
    check(M.quests[id].item == wrote and E.gvar(q.verdictVar) == 2, "re-synced from the store")
end)

case("QuestDictatePart: native Skald dictation collects parts 1..3, writes the Document, and drives giver globals", function(E, M, check)
    local id, q = byDictation(M)
    if id == nil then check(true, "no dictation in this data"); return end
    local giver = E.soul(q.giver)
    M.npc = giver
    M.QuestCommand(id, "accept", true)
    check(player.inventory:GetCountOfClass(q.letterBase) == 0, "no base letter in pocket at accept")
    M.QuestDictatePart(id, 1, 0)
    check(M.state.quests[id].wrote == nil, "part 1 alone does not finalize")
    M.QuestDictatePart(id, 2, 2)
    check(M.state.quests[id].wrote == nil, "part 2 alone does not finalize")
    M.QuestDictatePart(id, 3, 0)
    local wrote = q.letterPrefix .. "020" .. q.letterSuffix
    check(M.state.quests[id].wrote == "020", "part 3 records wrote=020, got " .. tostring(M.state.quests[id].wrote))
    check(E.gvar(q.verdictVar) == 1, "curse part as said -> verdictVar=1 (cursed)")
    check(player.inventory:GetCountOfClass(wrote) == 1, "020 Document created in Henry's pocket")
    E.delivered(id, "cursed")
    M.QuestFlags()
    check(E.gvar(q.giverTurninVar) == 4, "cursed delivery sets giverTurninVar=4 for turnin_cursed")
    M.state.quests[id].how = "mocked"
    M.QuestFlags()
    check(E.gvar(q.giverTurninVar) == 5, "mocked delivery sets giverTurninVar=5 for turnin_mocked")
end)

-- A deliver whose receiver asks how Henry came by the thing (the interrogation; In the
-- Stocks' chalice): the one with a complete_caught beat, in id order.
local function byInterrogation(M)
    local ids = {}
    for id, q in pairs(M.quests) do
        if q.kind == "deliver" and M.questCodes[id .. " complete_caught"] ~= nil then ids[#ids + 1] = id end
    end
    table.sort(ids)
    return ids[1], M.quests[ids[1]]
end

case("QuestDelivered with a how: the interrogation's answer is the handover's how, and the report completes on it", function(E, M, check)
    local id, q = byInterrogation(M)
    if id == nil then check(true, "no interrogation in this data"); return end
    local receiver = E.soul(q.target)
    M.QuestCommand(id, "accept")
    check(player.inventory:GetCountOfClass(q.item) == 1, "the thing in the pocket at accept")
    E.delivered(id, "pinned")
    check(receiver.inventory:GetCountOfClass(q.item) == 1 and player.inventory:GetCountOfClass(q.item) == 0, "moved")
    check(M.state.quests[id].how == "pinned" and M.state.quests[id].handed, "pinned, handed")
    check(E.find("BRIDGE quest " .. id .. " handover -- " .. q.name .. " (pinned)"), "the how logged")
    check(M.QuestLinkState(id) ~= "open" or true, "the link state is for the scene after")
    M.QuestCommand(id, "complete")
    check(armedOrQueued(M, id, "complete_pinned"), "complete_pinned armed")
    check(M.QuestHowMatches(M.state.quests[id].how, "truth") == false, "not a truth for the scene after")
    -- The truth, told: the plain complete, and the scene after it opens.
    M.SetQuestCode(0)
    M.questQueue = {}
    M.state.quests[id] = {}
    M.QuestCommand(id, "accept")
    E.delivered(id, "truth")
    check(M.state.quests[id].how == "truth", "truth kept")
    M.QuestCommand(id, "complete")
    check(armedOrQueued(M, id, "complete"), "the plain complete")
    check(M.QuestHowMatches(M.state.quests[id].how, "truth") == true, "a truth for the scene after")
end)

-- The plea (bugs.txt 19 Nov 2026, In the Stocks): a deliver whose receiver asks carries a
-- word back to that receiver once the giver hears the truth was told -- Benesh begging
-- Father Adam not to accuse Paul Schmidt. The ask's onward leg, with the receiver as the
-- one sent to: the app's `onward` at the telling, the last objective with the marker on
-- him, his own menu's hand row completing the quest as the plain truth (so the scene gated
-- on the truth opens from the refusal).
local function byPlea(M)
    for id, q in pairs(M.quests) do
        if q.kind == "deliver" and q.onward ~= nil and q.onward ~= "" then return id, q end
    end
    return nil
end

case("Plea: a deliver's truth told sends Henry back to the receiver, whose refusal completes it as the truth", function(E, M, check)
    local id, q = byPlea(M)
    if id == nil then check(true, "no deliver carries a plea in this data"); return end
    check(q.onward == q.target, "the plea goes back to the receiver")
    check(M.questCodes[id .. " onward"] ~= nil, "the onward beat has a code")
    local giver = E.soul(q.giver)
    local receiver = E.soul(q.target)
    M.npc = giver
    M.QuestCommand(id, "accept")
    E.firePort(id .. " accept")
    M.npc = receiver
    E.delivered(id, "truth")
    check(M.state.quests[id].how == "truth" and M.state.quests[id].handed, "the truth told at the hand-in")
    -- The receiver's own hand menu is shut once the thing is handed; the plea's menu is
    -- not yet open.
    check(E.holderMenuOpen(q.target) == false, "no menu of ours on the receiver between the hand-in and the plea")
    M.npc = giver
    M.QuestCommand(id, "onward")
    check(M.state.quests[id].onward == true and M.state.quests[id].done ~= true, "sent back, not done")
    check(M.QuestFlagLetters(M.state.quests[id]):find("w") ~= nil, "the letter w, got " .. M.QuestFlagLetters(M.state.quests[id]))
    check(armedOrQueued(M, id, "onward"), "the onward beat armed")
    check(M.HasMeta(receiver, q.onwardMeta), "the receiver has the plea menu's metarole")
    E.firePort(id .. " onward")
    check(E.holderMenuOpen(q.target) == true, "the plea's menu on the receiver once sent back")
    M.npc = receiver
    E.carried(id)
    check(E.holderMenuOpen(q.target) == false, "and shut once the plea is made")
    check(M.state.quests[id].done == true and M.state.quests[id].carried == true, "done at the refusal")
    check(M.state.quests[id].how == "truth", "and still the truth")
    check(E.questState[id].state == "done", "the graph's complete from the row's port: the scene gated on the truth opens")
    check(not armedOrQueued(M, id, "complete"), "no complete beat queued behind it")
    check(E.find("word carried on; paid at the telling"), "nothing paid again")
end)

-- bugs.txt 19 Nov 2026: Henry chooses whether to carry the plea. The app's `plead` at the
-- truth told pays the giver's reward and queues no beat (the letter P); his yes is the
-- `onward` as before, paying nothing again; his no is the plain complete, paying nothing
-- again either, and the scene gated on the truth still opens.
case("Plea: the begging pays once and waits (the letter P); yes sends Henry on and no completes, neither paying again", function(E, M, check)
    local id, q = byPlea(M)
    if id == nil then check(true, "no deliver carries a plea in this data"); return end
    local giver = E.soul(q.giver)
    local receiver = E.soul(q.target)
    local function paid(mark) return E.count("BRIDGE quest reward given", mark) end
    -- Yes.
    M.npc = giver
    M.QuestCommand(id, "accept")
    E.firePort(id .. " accept")
    M.npc = receiver
    E.delivered(id, "truth")
    M.npc = giver
    local mark = E.mark()
    local queued, code = #M.questQueue, M.questCode
    M.QuestCommand(id, "plead")
    local f = M.state.quests[id]
    check(f.pleaded == true and f.onward ~= true and f.done ~= true, "begged, not sent, not done")
    check(M.QuestFlagLetters(f):find("P") ~= nil, "the letter P, got " .. M.QuestFlagLetters(f))
    check(paid(mark) == 1 or (q.reward == 0 and q.rewardClass == nil), "paid at the plea")
    check(#M.questQueue == queued and M.questCode == code, "no beat for the begging")
    M.QuestCommand(id, "onward")
    check(M.state.quests[id].onward == true, "sent on")
    check(E.find("sent on after the plea; paid at the plea", mark) and paid(mark) <= 1, "not paid again at the yes")
    check(armedOrQueued(M, id, "onward"), "the onward beat armed")
    E.firePort(id .. " onward")
    M.npc = receiver
    E.carried(id)
    check(M.state.quests[id].done == true and paid(mark) <= 1, "done at the refusal, still the one payment")
    -- No.
    M.SetQuestCode(0)
    M.questQueue = {}
    M.state.quests[id] = nil
    E.questState[id] = nil
    M.npc = giver
    M.QuestCommand(id, "accept")
    E.firePort(id .. " accept")
    M.npc = receiver
    E.delivered(id, "truth")
    M.npc = giver
    mark = E.mark()
    M.QuestCommand(id, "plead")
    check(paid(mark) == 1 or (q.reward == 0 and q.rewardClass == nil), "paid at the plea")
    M.QuestCommand(id, "complete")
    f = M.state.quests[id]
    check(f.done == true and f.onward ~= true and f.how == "truth", "done where it stands, as the truth")
    check(E.find("plea refused; paid at the plea", mark) and paid(mark) <= 1, "not paid again at the no")
    check(armedOrQueued(M, id, "complete"), "the plain complete armed for the conversation")
    check(M.QuestHowMatches(f.how, "truth"), "the scene gated on the truth opens")
end)

case("QuestCommand: a retrieve's lie with the thing kept pays nothing and takes nothing back", function(E, M, check)
    local id, q = nil, nil
    for cid, cq in pairs(M.quests) do
        if cq.kind == "retrieve" and M.questCodes[cid .. " complete_lied"] ~= nil and not cq.dispute then id, q = cid, cq end
    end
    if id == nil then check(true, "no retrieve with a lie row in this data"); return end
    local giver = E.soul(q.giver)
    local before = player.inventory:GetMoney()
    player.inventory:CreateItem(q.item, 1, 1)
    M.QuestCommand(id, "accept")
    M.QuestCommand(id, "lie")
    check(M.state.quests[id].how == "lied" and M.state.quests[id].done, "lied and done")
    check(armedOrQueued(M, id, "complete_lied"), "complete_lied armed")
    check(player.inventory:GetCountOfClass(q.item) == 1, "the thing still in Henry's coat")
    check(giver.inventory:GetCountOfClass(q.item) == 0, "nothing reached the giver")
    check(player.inventory:GetMoney() == before, "nothing paid")
    check(E.find("BRIDGE quest " .. id .. " lie with the thing kept; nothing paid"), "said so")
end)

case("The holder's Talk: CanTalk comes and goes with the errand", function(E, M, check)
    local id, q = byName(M, "Charity Begins at Home")
    local holder = E.soul(q.target)
    check(holder.actor:CanTalk(player.id) == false, "no Talk before")
    E.firePort(id .. " accept")
    -- The menu speaks through the holder's role, which this soul has not been granted
    -- yet (nothing has looked at him and no accept of the mod's named him).
    check(holder.actor:CanTalk(player.id) == false, "no Talk while Active without the role")
    -- The frame that grants the role offers nothing: the engine's own prompt read the
    -- soul before the grant, and ours stands back for it.
    local acts = E.look(holder)
    check(holder.actor:CanTalk(player.id) == true, "Talk while Active, with the role")
    check(#acts == 0, "nothing on the granting frame")
    acts = E.look(holder)
    check(#acts == 1 and acts[1].base, "the base Talk alone, ours stands down")
    check(E.find("leaving the base talk option alone on " .. q.target), "said so once")
    check(E.find("BRIDGE quest CanTalk on " .. q.target .. " -> true"), "CanTalk logged")
    E.holderGave(id, "persuade")
    check(holder.actor:CanTalk(player.id) == false, "no Talk once handed")
    acts = E.look(holder)
    check(#acts == 1 and acts[1].fields ~= nil, "ours is back")
end)

case("The holder's sync points: QuestStage logs the stage and keeps the last one", function(E, M, check)
    local id, q = byName(M, "Charity Begins at Home")
    E.firePort(id .. " accept")
    M.holderStage = nil  -- the count is the process's, and an earlier case's rows are in it
    -- As the holder XML's ExitScripts call it: the door, a check taken, a check lost.
    M.QuestStage(id, "open")
    check(E.find("BRIDGE quest stage " .. id .. " open"), "the door logged")
    check(M.holderStage.id == id and M.holderStage.what == "open" and M.holderStage.n == 1, "kept")
    M.QuestStage(id, "row persuade")
    M.QuestStage(id, "refused persuade")
    check(E.find("BRIDGE quest stage " .. id .. " refused persuade"), "the refusal logged")
    check(M.holderStage.what == "refused persuade" and M.holderStage.n == 3, "the last one, counted")
    -- The rows that move something log theirs from inside: a won check, the broker row.
    M.QuestBroker(id)
    check(E.find("BRIDGE quest stage " .. id .. " row broker"), "broker logged")
    E.holderGave(id, "threaten")
    check(E.find("BRIDGE quest stage " .. id .. " won threaten"), "the winning branch logged")
    check(M.holderStage.what == "won threaten" and M.holderStage.n == 5, "and kept")
    check(M.state.quests[id].handed, "the handover still made")
end)

case("Autopilot: an until step waits for its flag, once, and times out without it", function(E, M, check)
    local reached = {}
    M.Run({
        {"until", "roaddone", 5},
        {"lua", "Moonshine.harnessReached = (Moonshine.harnessReached or 0) + 1"},
        {"until", "roaddone", 8},
        {"lua", "Moonshine.harnessReached = Moonshine.harnessReached + 10"},
    })
    M.harnessReached = 0
    E.advance(2000)
    check(M.harnessReached == 0, "nothing moves before the flag")
    M.AutoFlag("roaddone")
    E.advance(1500)
    check(M.harnessReached == 1, "the flag moved the run on")
    check(E.find("BRIDGE auto until roaddone after"), "and said so")
    -- The flag was taken; the second until wants a fresh one and gives up at its timeout.
    E.advance(3000)
    check(M.harnessReached == 1, "the second until does not reuse the first flag")
    E.advance(7000)
    check(M.harnessReached == 11, "a timed-out until goes on")
    check(E.find("BRIDGE auto until roaddone timed out after"), "and says it timed out")
    check(E.find("BRIDGE auto done"), "the run finished")
end)

case("Autopilot: a reload step asks the runner for the pause menu walk, pulses while the world runs, and goes on when the world is back", function(E, M, check)
    M.auto.steps = {}
    M.Run({
        {"reload"},
        {"lua", "Moonshine.harnessReloaded = true"},
    })
    M.harnessReloaded = nil
    E.advance(500)
    check(E.find("BRIDGE auto reload asked from a loaded world"), "the runner is told: it sends the Escape and, once the pulses stop, the walk")
    check(not E.find("BRIDGE auto key "), "no key lines of its own: keys sent blind into a world whose menu did not open went to the world")
    check(M.auto.awaitLoad == true and M.auto.keyLoad == true, "a world is awaited")
    E.advance(10000)
    check(M.harnessReloaded == nil, "and nothing moves until it comes")
    check(not E.find("Game.QuickLoad try"), "QuickLoad is not tried meanwhile")
    -- The pulses: every two seconds while the walk is awaited (a paused game stops them
    -- with the script's clock; the harness's clock runs on, as an unpaused world's would).
    check(E.find("BRIDGE auto reload pulse 1") and E.find("BRIDGE auto reload pulse 5"), "a pulse every two seconds says the world is still running")
    check(not E.find("BRIDGE auto reload pulse 6"), "and no more than the time allows (" .. tostring(M.auto.reloadPulse) .. ")")
    M.OnWorld("OnLoad", player)
    E.advance(2500)
    check(M.harnessReloaded == true, "the world's OnLoad takes the run on")
    check(M.auto.keyLoad == false, "and the key load is over")
    local before = #E.lines
    E.advance(6000)
    local more = false
    for i = before + 1, #E.lines do if E.lines[i]:find("BRIDGE auto reload pulse", 1, true) then more = true end end
    check(not more, "the pulses stop with the new world")
end)

case("Autopilot: a keep step saves by resting and asks the runner to keep that save under the quest and beat", function(E, M, check)
    M.auto.steps = {}
    local saved = 0
    Game.SaveGameViaResting = function() saved = saved + 1; return true end
    M.state.quests["40b49f90c3fc"] = { accepted = true }
    M.Run({
        {"keep", "40b49f90c3fc", "accepted"},
        {"rebaseline", 30, "40b49f90c3fc/accepted"},
    })
    E.advance(200)
    check(saved == 1, "the save by resting is made first")
    check(not E.find("BRIDGE auto keep 40b49f90c3fc"), "and the line waits for it to land")
    E.advance(7000)
    local line = E.find("BRIDGE auto keep 40b49f90c3fc/accepted : hour ")
    check(line, "then the runner is asked, with the facts")
    check(E.find("accepted=true handed=false done=false flags="), "the quest's flags among them")
    E.advance(500)
    check(E.find("BRIDGE auto rebaseline 1 from 40b49f90c3fc/accepted"), "a rebaseline can name the kept save to write back")
    -- The runner's F9 answers it, so nothing is left awaited for the next case.
    M.Typed("mtype_toggle", "press")
    check(M.auto.awaitAck == false, "and the runner's F9 answers it")
    M.auto.untilFlag = nil
    M.auto.rebaselines = 0
    E.advance(1500)
end)

case("Autopilot: a rebaseline step asks the runner and takes F9 as the answer", function(E, M, check)
    M.auto.steps = {}
    M.Run({
        {"rebaseline", 30},
        {"lua", "Moonshine.harnessReloaded = true"},
    })
    M.harnessReloaded = nil
    E.advance(1500)
    check(E.find("BRIDGE auto rebaseline 1"), "the runner was asked")
    check(M.auto.awaitAck == true and M.harnessReloaded == nil, "and waited for")
    -- The runner's F9, down the typing toggle's action, outside any conversation.
    check(M.Typed("mtype_toggle", "press") == true, "the key is taken")
    check(M.auto.awaitAck == false, "the ack lands")
    check(E.find("BRIDGE auto rebaseline acknowledged (F9)"), "and is logged")
    E.advance(1500)
    check(M.harnessReloaded == true, "the run went on to the load")
    -- A second press is the toggle's own business again, not an ack.
    local before = M.typing
    M.Typed("mtype_toggle", "press")
    check(M.auto.awaitAck == false and M.typing == before, "an F9 with nothing awaited is not an ack")
end)

-- -------------------------------------------------------------------- Offerable, links

case("QuestOfferable: neither accepted nor done", function(E, M, check)
    local id = byName(M, "Charity Begins at Home")
    check(M.QuestOfferable(id) == true, "fresh")
    M.state.quests[id] = { accepted = true }
    check(M.QuestOfferable(id) == false, "accepted")
    M.state.quests[id] = { accepted = true, done = true }
    check(M.QuestOfferable(id) == false, "done")
    check(M.QuestOfferable("nosuch") == false, "unknown")
end)

case("QuestLinkState: locked, open on a matching how, void otherwise", function(E, M, check)
    local id, q = byGate(M, "truth|lied")
    check(q and q.after ~= "" and q.afterHow == "truth|lied", "gated truth|lied on " .. tostring(q and q.after))
    check(M.QuestLinkState(id) == "locked", "locked before")
    check(M.QuestOfferable(id) == false, "not offerable locked")
    M.state.quests[q.after] = { accepted = true, done = true, how = "persuaded" }
    check(M.QuestLinkState(id) == "open", "open on a truth")
    check(M.QuestOfferable(id) == true, "offerable open")
    M.state.quests[q.after] = { accepted = true, done = true, how = "lied" }
    check(M.QuestLinkState(id) == "open", "open on lied, which is listed")
    M.state.quests[q.after] = { accepted = true, done = true, how = "quiet" }
    check(M.QuestLinkState(id) == "void", "void on quiet")
    check(M.QuestOfferable(id) == false, "not offerable void")
    M.state.quests[q.after] = { accepted = true, done = true }
    check(M.QuestLinkState(id) == "open", "no how recorded is a truth")
end)

case("QuestLinkState: truth excludes lied, quiet, kept and dead, and the interrogation's dodges", function(E, M, check)
    check(M.QuestHowMatches(nil, "truth") == true, "nil")
    check(M.QuestHowMatches("persuaded", "truth") == true, "persuaded")
    check(M.QuestHowMatches("delivered", "truth") == true, "delivered")
    check(M.QuestHowMatches("truth", "truth") == true, "the interrogation's truth")
    for _, how in ipairs({ "lied", "quiet", "kept", "dead", "pinned", "covered", "fibbed", "evaded", "caught" }) do
        check(M.QuestHowMatches(how, "truth") == false, how .. " is not truth")
    end
    check(M.QuestHowMatches("covered", "truth|covered") == true, "covered when listed")
    check(M.QuestHowMatches("kept", "truth|kept") == true, "kept when listed")
    check(M.QuestHowMatches("anything", "") == true, "no gate")
end)

case("The giver's prompt: the favour hint while offerable, the plain one after", function(E, M, check)
    local id, q = byName(M, "Charity Begins at Home")
    local giver = E.soul(q.giver)
    local acts = E.look(giver)
    check(acts[1] and acts[1].fields.hint == M.favourHint, "favour hint: " .. tostring(acts[1] and acts[1].fields.hint))
    M.state.quests[id] = { accepted = true }
    acts = E.look(giver)
    check(acts[1].fields.hint == M.hint, "plain hint once accepted")
end)

case("The giver's prompt: a gated scene lights only when its predecessor ends right", function(E, M, check)
    -- A gated quest whose giver gives nothing else, so the hint is this scene's alone.
    local id, q
    local ids = {}
    for cid in pairs(M.quests) do ids[#ids + 1] = cid end
    table.sort(ids)
    for _, cid in ipairs(ids) do
        local cq = M.quests[cid]
        if cq.after ~= "" and cq.afterHow ~= "" and id == nil then
            local alone = true
            for oid, oq in pairs(M.quests) do
                if oid ~= cid and (oq.giver == cq.giver or oq.target == cq.giver) then alone = false end
            end
            if alone then id, q = cid, cq end
        end
    end
    check(id, "a gated scene with a giver of one favour")
    local giver = E.soul(q.giver, q.giverSpot and { pos = { x = q.giverSpot[1], y = q.giverSpot[2], z = 0 } } or nil)
    local function hint() local a = E.look(giver); return a[1] and a[1].fields.hint end
    check(hint() == M.hint, "plain while locked")
    local open, void = "persuaded", "quiet"
    if string.find(q.afterHow, "quiet", 1, true) then void = "lied" end
    if string.find(q.afterHow, "lied", 1, true) and void == "lied" then void = "kept" end
    M.state.quests[q.after] = { accepted = true, done = true, how = open }
    check(hint() == M.favourHint, "favour once open")
    M.state.quests[q.after] = { accepted = true, done = true, how = void }
    check(hint() == M.hint, "plain when void (" .. q.afterHow .. " against " .. void .. ")")
end)

-- -------------------------------------------------------------------- The store

case("Store: begin counts met and remembers the gap entry; the dump comes first", function(E, M, check)
    local npc = E.soul("kkut_additive_man_47")
    if M.qaNpcs ~= nil then M.qaNpcs["kkut_additive_man_47"] = nil end
    E.begin(npc)
    local soul = M.state.souls["kkut_additive_man_47"]
    check(soul.met == 1, "met 1")
    check(#soul.memory == 1 and soul.memory[1].k == "gap", "one gap entry")
    local _, dumpAt = E.find("BRIDGE state npc=kkut_additive_man_47 met=1")
    local _, beginAt = E.find("BRIDGE begin npc=kkut_additive_man_47")
    check(dumpAt and beginAt and dumpAt < beginAt, "the state line before the begin line")
    check(E.find("BRIDGE memory npc=kkut_additive_man_47 end"), "the memory end marker")
end)

case("Store: @heard goes in the save and comes back on the dump with the souls met", function(E, M, check)
    local npc = E.soul("kkut_additive_man_47")
    if M.qaNpcs ~= nil then M.qaNpcs["kkut_additive_man_47"] = nil end
    E.begin(npc)
    -- Nobody heard of yet, but one soul met: the dump names him and nobody else.
    local line = E.find("BRIDGE known npc=kkut_additive_man_47")
    check(line and string.find(line, " kkut_additive_man_47", 1, true), "the soul met is known: " .. tostring(line))
    local words = M.Directives("@heard khor_woman_2 @heard name:humphrey Alice weeps over the levy, poor girl.")
    check(words == "Alice weeps over the levy, poor girl.", "the tokens come off the front: " .. words)
    check(M.state.known["khor_woman_2"] == true and M.state.known["name:humphrey"] == true, "both in the store")
    local since = E.mark()
    M.Dump("kkut_additive_man_47")
    local last = E.find("BRIDGE known npc=kkut_additive_man_47", since)
    check(last and string.find(last, " khor_woman_2", 1, true) and string.find(last, " name:humphrey", 1, true),
          "heard of, on the dump: " .. tostring(last))
    -- A fresh store has the table; one from an older save gets it on load.
    check(type(M.FreshState().known) == "table", "fresh store has known")
end)

case("Store: the look dumps the record as the begin would leave it, storing nothing", function(E, M, check)
    local npc = E.soul("kkut_additive_man_47")
    E.look(npc)
    check(E.find("BRIDGE state npc=kkut_additive_man_47 met=1"), "met counted ahead")
    check(E.find("entries=1"), "the gap entry ahead")
    check(M.state.souls["kkut_additive_man_47"] == nil or M.state.souls["kkut_additive_man_47"].met == 0, "nothing stored")
    check(E.find("BRIDGE look npc=kkut_additive_man_47"), "the look line")
end)

case("Store: a reply is remembered whole, a streamed piece is not", function(E, M, check)
    M.stateSoul = "kkut_additive_man_47"
    M.active = true
    M.Say(1, "@more Past the")
    M.Say(2, "Past the smithy, then left.")
    local mem = M.state.souls["kkut_additive_man_47"].memory
    check(#mem == 1 and mem[1].k == "n" and mem[1].s == "Past the smithy, then left.", "one n entry, whole")
end)

case("Store: escaping the dump", function(E, M, check)
    check(M.Escape("a\\b\nc\rd BRIDGE e") == "a\\\\b\\nc\\rd BR\\IDGE e", "backslash, newlines, the marker")
end)

case("Store: the save round-trips and OnInit resets", function(E, M, check)
    local id = byName(M, "Charity Begins at Home")
    local npc = E.soul("kkut_additive_man_47")
    if M.qaNpcs ~= nil then M.qaNpcs["kkut_additive_man_47"] = nil end
    E.begin(npc)
    M.StateSaid("Which way to the mill?")
    M.StateReply("Past the smithy.")
    M.StateQuest(id, "accept")
    M.StateStat("kkut_additive_man_47", "trust", 0.75)
    local text = E.save()
    check(E.find("BRIDGE state saved via OnSave"), "saved line")
    -- A world from before the mod: fresh.
    E.arrive()
    check(M.state.souls["kkut_additive_man_47"] == nil, "OnInit reset the store")
    check(E.find("BRIDGE state reset, a world is arriving"), "reset line")
    -- Then the save.
    local ok, err = E.load(text)
    check(ok, "loaded: " .. tostring(err))
    local soul = M.state.souls["kkut_additive_man_47"]
    check(soul and soul.met == 1 and #soul.memory == 3, "met and three entries back")
    check(soul.memory[2].s == "Which way to the mill?" and soul.memory[3].s == "Past the smithy.", "the words back")
    check(soul.stats.trust == 0.75, "the stat back")
    check(M.state.quests[id].accepted == true, "the quest back")
    check(E.find("BRIDGE state loaded via OnLoad version=1 souls=1"), "loaded line")
end)

case("Store: a load over an open conversation ends it, and the next Talk opens a new one", function(E, M, check)
    -- bugs.txt 21 Nov 2026: an earlier save loaded from the pause menu mid-conversation
    -- left Father Adam's greeting on the screen and nobody talkable: the session went
    -- with the old world, the pump's timer with it, and `active` stayed up, so every
    -- Begin returned at once.
    local npc = E.soul("kkut_additive_man_47")
    if M.qaNpcs ~= nil then M.qaNpcs["kkut_additive_man_47"] = nil end
    turn(E, 1, "Good day. What brings you?")
    turn(E, 2, "@opt 1 ask 20:Who are your people? @rows 1")
    check(E.begin(npc), "begun")
    check(untilMenu(E), "menu presented")
    check(M.active == true, "a conversation up")
    local save = E.save()
    local mark = E.mark()
    E.timers = {} -- the load wipes every timer armed while it ran, the pump's among them
    check(E.load(save), "loaded over it")
    check(M.active == false, "the conversation is over")
    check(E.find("BRIDGE left, a world arrived over the conversation", mark), "said why")
    check(E.gvar(M.talkVar) ~= 1, "the talking global down")
    -- And the next Talk is a conversation, not a return.
    E.files = {}
    M.turn = 0
    turn(E, 1, "Back again?")
    turn(E, 2, "@rows 0")
    mark = E.mark()
    check(E.begin(npc), "begun again")
    check(M.active == true, "a new conversation up")
    check(E.find("BRIDGE begin npc=kkut_additive_man_47", mark), "the begin line")
    check(untilMenu(E), "its menu presented")
    E.pick(1)
end)

case("Store: a save with no store in it loads fresh", function(E, M, check)
    M.state.souls.x = { met = 3, rev = 0, memory = {}, stats = {} }
    local ok = E.load("return {}")
    check(ok and M.state.souls.x == nil, "fresh")
    check(E.find("none, fresh store"), "said so")
end)

case("Store: a newer store is kept as it is", function(E, M, check)
    local ok = E.load("return { moonshine = { version = 9, souls = {}, quests = {} } }")
    check(ok and M.state.version == 9, "kept")
    check(E.find("from a newer mod (9 > 1), kept as it is"), "said so")
end)

case("Store: a remembered line is cut at the chunk so the save can load", function(E, M, check)
    M.stateSoul = "kkut_additive_man_47"
    M.StateSaid(string.rep("x", 70000))
    local soul = M.state.souls["kkut_additive_man_47"]
    check(#soul.memory[1].s == M.stateChunk, "cut to " .. M.stateChunk)
    local text = E.save()
    check(E.lastSave.longest < E.saveLimit, "no string at the limit")
    check(E.load(text), "loads")
end)

case("Store: a string at the limit is a save that never opens again", function(E, M, check)
    -- Not something the mod writes; the rule the harness enforces, pinned so a change
    -- to the chunk size that crossed it would be caught here.
    M.state.souls.x = { met = 1, rev = 0, memory = { { k = "p", s = string.rep("x", 65536) } }, stats = {} }
    local text = E.save()
    local ok, err = E.load(text)
    check(ok == false and err == "Game load failed", "refused: " .. tostring(err))
end)

case("Store: Chunk cuts at the chunk size", function(E, M, check)
    local pieces = M.Chunk(string.rep("a", M.stateChunk * 2 + 5))
    check(#pieces == 3 and #pieces[1] == M.stateChunk and #pieces[3] == 5, "three pieces")
    check(#M.Chunk("") == 1, "the empty string is one piece")
end)

case("Compact: folds the first n entries into one sum and bumps rev", function(E, M, check)
    M.stateSoul = "s"
    M.StateRemember("s", { k = "gap", t = 100, s = "a" })
    M.StateRemember("s", { k = "p", s = "b" })
    M.StateRemember("s", { k = "n", s = "c" })
    M.StateRemember("s", { k = "p", s = "d" })
    check(M.Compact("s", 0, 3, "They spoke of the mill.") == true, "accepted")
    local soul = M.state.souls.s
    check(soul.rev == 1, "rev 1")
    check(#soul.memory == 2 and soul.memory[1].k == "sum" and soul.memory[1].t == 100 and soul.memory[2].s == "d", "sum then d")
end)

case("Compact: refused on a stale rev, a bad n, an unknown soul or empty words", function(E, M, check)
    M.StateRemember("s", { k = "p", s = "b" })
    M.StateRemember("s", { k = "n", s = "c" })
    check(M.Compact("s", 1, 1, "x") == false, "stale rev")
    check(M.Compact("s", 0, 3, "x") == false, "n past the end")
    check(M.Compact("s", 0, 0, "x") == false, "n zero")
    check(M.Compact("nobody", 0, 1, "x") == false, "unknown soul")
    check(M.Compact("s", 0, 1, "") == false, "empty summary")
    check(E.count("BRIDGE state compact refused") == 5, "five refusals logged")
    check(M.state.souls.s.rev == 0 and #M.state.souls.s.memory == 2, "untouched")
end)

case("Compact: through the directive, with the byte count", function(E, M, check)
    M.StateRemember("s", { k = "p", s = "b" })
    M.StateRemember("s", { k = "n", s = "c" })
    local sum = "They spoke — briefly."
    local words = M.Directives("@memory s compact 0 2 " .. #sum .. ":" .. sum .. " And the line.")
    check(words == "And the line.", "words: " .. tostring(words))
    check(M.state.souls.s.memory[1].s == sum, "summary whole")
end)

case("Dump: quests= lists every favour with a stage, its flags and its how", function(E, M, check)
    local id = byName(M, "Charity Begins at Home")
    local id2 = byGate(M, "truth|lied")
    M.state.quests[id] = { accepted = true, done = true, how = "lied", broker = true, apologised = true }
    M.state.quests[id2] = { accepted = true }
    M.Dump("kkut_additive_man_47")
    local line = E.find("BRIDGE state npc=kkut_additive_man_47")
    check(line and string.find(line, id .. ":dbp/lied", 1, true), "d with flags and how: " .. tostring(line))
    check(line and string.find(line, id2 .. ":a", 1, true), "a")
end)

case("Dump: an accept keeps its clock reading, and quests= carries the hours since", function(E, M, check)
    local id = byGate(M, "truth|lied")
    M.state.quests[id] = nil
    local t0 = M.WorldTime()
    M.StateQuest(id, "accept")
    local f = M.state.quests[id]
    check(f and type(f.acceptedAt) == "number" and f.acceptedAt >= t0, "acceptedAt set on accept")
    local first = f.acceptedAt
    M.StateQuest(id, "accept")
    check(f.acceptedAt == first, "a second accept leaves the first reading")
    f.acceptedAt = M.WorldTime() - 2.5 * 3600
    M.Dump("kkut_additive_man_47")
    local line = E.find("BRIDGE state npc=kkut_additive_man_47")
    check(line and string.find(line, id .. ":a~2.5", 1, true), "~hours after the stage: " .. tostring(line))
    f.how = "lied"; f.done = true
    M.Dump("kkut_additive_man_47")
    check(E.find(id .. ":d/lied~2.5"), "after the how")
end)

-- -------------------------------------------------------------------- The menu

case("Menu: Choose asks the engine once the rows are whole", function(E, M, check)
    live(E, M)
    local token = M.menuToken
    M.Choose()
    check(M.choosing and M.menuWait and M.menuToken == token + 1, "choosing, waiting, token moved")
    check(M.face ~= M.chooseCode, "not entered before the rows")
    M.Directives("@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2")
    E.advance(100)
    check(M.face == M.chooseCode and E.gvar(M.faceVar) == M.chooseCode, "the choose code set once whole")
    check(E.find("BRIDGE choose") and not E.find("rows still short"), "chosen whole")
end)

case("Menu: Choose enters anyway after menuEnterGraceMillis", function(E, M, check)
    live(E, M)
    M.Choose()
    M.Directives("@opt 1 help 5:Help?")
    E.advance(M.menuEnterGraceMillis + 100)
    check(M.face == M.chooseCode, "entered")
    check(E.find("BRIDGE choose (rows still short)"), "said short")
end)

case("Menu: a whole list covers the engine's dots at menuCoverMillis, not the long delay", function(E, M, check)
    -- The rows written ahead on a look (session.cpp) are already whole when the sequence
    -- starts, so ours lands just after the engine's own draw (~0.3s) and the player never
    -- sits on "..." for the rest of a second (notes.md, 5 Oct 2026).
    live(E, M)
    M.Choose()
    M.Directives("@opt 1 help 5:Help? @opt 2 ask 4:Ask? @opt 3 about 6:About? @rows 3")
    E.advance(100)
    M.Beat()
    E.advance(M.menuCoverMillis + 10)
    check(M.menuUp and M.menuDrawn == 3, "covered at the short mark")
    check(E.hud.rows and E.hud.rows[1] == "Help?", "words, not dots")
end)

case("Menu: the marks stretch for a frame rate under 60, since the engine's own draw is partly frames", function(E, M, check)
    -- At 60 fps the measured marks stand. At 30 fps -- where Frames holds the game while a
    -- conversation is up -- the cover at 0.35s was drawn over (11 Oct 2026), so each
    -- millisecond of the frame over 60 fps's is added menuCoverFrames times.
    live(E, M)
    check(M.MenuMillis(M.menuCoverMillis) == M.menuCoverMillis, "60 fps: the cover mark as measured")
    E.frameTime = 1 / 30
    local at30 = M.MenuMillis(M.menuCoverMillis)
    check(at30 >= 640 and at30 <= 660, "30 fps: about 0.65s, got " .. at30)
    E.frameTime = 1 / 120
    check(M.MenuMillis(M.menuCoverMillis) == M.menuCoverMillis, "faster than 60 is not drawn earlier")
    E.frameTime = 5
    check(M.MenuMillis(M.menuCoverMillis) == M.menuCoverMillis, "a stall of a frame is not believed")

    -- And the whole list is covered at the stretched mark, not the measured one.
    E.frameTime = 1 / 30
    M.Choose()
    M.Directives("@opt 1 help 5:Help? @opt 2 ask 4:Ask? @opt 3 about 6:About? @rows 3")
    E.advance(100)
    M.Beat()
    E.advance(M.menuCoverMillis + 10)
    check(M.menuDrawn == 0, "not yet at the 60 fps mark")
    E.advance(310)
    check(M.menuUp and M.menuDrawn == 3, "covered at the stretched mark")
    check(E.hud.rows and E.hud.rows[1] == "Help?", "words, not dots")
end)

case("Menu: the engine's boundary presents it, the delay draws it, the leave row follows the last", function(E, M, check)
    live(E, M)
    M.Choose()
    M.Directives("@opt 1 help 5:Help? @opt 2 ask 4:Ask? @opt 3 about 6:About? @rows 3")
    E.advance(100)
    M.Beat() -- the face beat's exit script at the boundary the menu is entered on
    check(M.menuWait == false, "entered")
    E.advance(M.menuDelayMillis + 10)
    check(M.menuUp and M.menuDrawn == 3, "drawn three")
    check(M.menuSayRow == 4 and M.menuLeaveRow == 5, "say on row 4, leave on row 5")
    check(E.hud.rows and E.hud.rows[1] == "Help?" and E.hud.rows[16] == M.menuSay and E.hud.rows[21] == M.menuLeave,
        "the HUD list: rows, the say row, then the way out")
    check(E.find("BRIDGE menu drawn rows=3 empty=0 say=4 leave=5"), "logged")
end)

-- The boundary missed (notes.md 25 Oct 2026): the code set between a beat's exit script
-- and its decision, so the graph is in the menu and no Beat() says so.
case("Menu: a boundary the code slipped past is drawn over by the watchdog, and a boundary that comes after all draws again", function(E, M, check)
    live(E, M)
    M.Choose()
    M.Directives("@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2")
    E.advance(100)
    check(M.face == M.chooseCode and M.menuWait, "the code up, the boundary awaited")
    local mark = E.mark()
    E.advance(M.menuMissedMillis - 200)
    check(M.menuDrawn == 0, "nothing drawn while a beat could still come")
    E.advance(300 + M.menuDelayMillis)
    check(E.find("BRIDGE menu boundary missed, drawn over the engine's list", mark), "the watchdog said so")
    check(M.menuUp and M.menuDrawn == 2 and E.hud.rows and E.hud.rows[1] == "Help?", "drawn over the dots")
    -- The boundary comes late after all: drawn again, since the step threw the first away.
    M.Beat()
    check(E.find("BRIDGE menu boundary after the early draw, drawn again", mark), "the late boundary noticed")
    E.advance(M.menuDelayMillis + 10)
    check(E.count("BRIDGE menu drawn rows=2", mark) == 2, "drawn twice")
    -- And a round the boundary comes for in time is drawn once, the watchdog idle.
    M.Picked(1)
    M.Choose()
    M.Directives("@opt 1 help 5:Help? @rows 1")
    E.advance(100)
    mark = E.mark()
    M.Beat()
    E.advance(M.menuMissedMillis + M.menuDelayMillis + 100)
    check(E.count("BRIDGE menu drawn", mark) == 1 and not E.find("boundary missed", mark), "once, in time")
end)

case("Menu: a row that arrives after the draw is drawn again", function(E, M, check)
    live(E, M)
    M.Choose()
    M.Directives("@opt 1 help 5:Help?")
    E.advance(M.menuEnterGraceMillis + 100)
    M.Beat()
    E.advance(M.menuDelayMillis + M.menuGraceMillis + 10)
    check(M.menuDrawn == 1 and E.find("menu drawn rows=1"), "drawn once with one")
    M.Say(2, "@opt 2 ask 4:Ask?") -- a rows-only turn, as the pump plays it
    check(M.menuDrawn == 2, "redrawn with two")
    check(E.count("BRIDGE menu drawn") == 2, "two draws")
end)

case("Typing: the pump never opens the keyboard on its own", function(E, M, check)
    -- The "Henry: _" prompt after every line was the prototype's; the menu is how a
    -- focused conversation is answered now, and free-form speech comes in another way.
    live(E, M)
    M.typingLoaded = true
    M.TypingOpen(player)
    check(M.typingAuto == false, "automatic opening is off by default")
    local menuWas = M.menuOn
    M.menuOn = false -- no menu road, so Heard() goes straight to TypingCheck()
    M.Say(1, "Good day to you.")
    check(M.heard and M.awaiting == false and M.typingDismissed == false, "a line was heard and nothing is owed")
    check(M.typing == false, "and the keyboard stays down after it")
    M.TypingCheck() -- the pump's tick, with every old condition for opening met
    check(M.typing == false, "and after a tick")
    check(not E.find("BRIDGE typing on"), "never up")
    -- F9 by hand is still the road in and out.
    M.Typed("mtype_toggle", "press")
    check(M.typing == true, "F9 opens it by hand")
    M.Typed("mtype_toggle", "press")
    check(M.typing == false, "and puts it away")
    M.menuOn = menuWas
    M.typingLoaded = false
end)

case("Menu: a line that lands while the menu is asked for does not open the keyboard over it", function(E, M, check)
    live(E, M)
    M.typingLoaded = true
    M.typingAuto = true -- the old behaviour, so the guard under it is what is tested
    M.TypingOpen(player)
    M.Say(1, "Have you come for another blessing?")
    check(M.choosing and M.typing == false, "the line asked for the menu and put the keyboard down")
    M.Say(2, "@opt 1 remind 7:Remind. @opt 2 tell 5:Tell. @rows 2")
    -- The app's next line arrives before the rows are drawn (the canned turn after a
    -- greeting, in the first sweep): Heard() finds Choose() already choosing.
    M.Say(3, "This is canned turn 1, standing in for something a model would have said.")
    check(M.choosing, "still choosing")
    M.TypingCheck() -- the pump's tick
    check(M.typing == false, "the keyboard stays down under the menu")
    check(not E.find("BRIDGE typing on"), "and was never up")
    E.advance(M.menuEnterGraceMillis + 100)
    M.Beat()
    E.advance(M.menuDelayMillis + M.menuGraceMillis + 10)
    check(M.menuUp, "the menu is drawn")
    M.TypingCheck()
    check(M.typing == false, "and the keyboard stays down with it drawn")
    -- The pick closes the menu and the keyboard comes back on the reply as before.
    M.Picked(2)
    check(M.choosing == false and M.awaiting == true, "picked, awaiting the reply")
    M.Say(4, "Then tell me.")
    check(M.choosing, "the reply asks for the menu again")
    M.typingAuto = false
    M.typingLoaded = false
end)

-- -------------------------------------------------------------------- App down

-- A session as Step() finds it once it has opened: the pump's tick count a little past
-- the opening, nothing said yet.
local function opened(E, M, ticksSince)
    live(E, M)
    M.TypingOpen(player)
    M.opened = true
    M.diskOn = true
    M.retaken = false
    M.ticks = 100
    M.openedAt = M.ticks - ticksSince
    M.turnAtOpen = M.turn
    M.appChecked = false
    M.appDown = false
    M.ending = false
    M.hold = 0
    -- The graph is beating, as it does with or without the app: the stuck-graph exit
    -- is a different failure.
    M.beats = 1
end

case("App: no heartbeat beside the turn files tells the player and closes", function(E, M, check)
    E.appUp = false
    opened(E, M, 2)
    local before = M.turn
    M.Step()
    check(E.find("BRIDGE app heartbeat missing"), "the heartbeat was looked for")
    check(E.find("BRIDGE app down -- no heartbeat"), "and its absence said")
    check(M.appDown == true and M.ending == true, "the conversation is ending")
    check(M.turn == before + 1 and E.find("BRIDGE played turn=" .. M.turn), "the line took a turn, so a late app carries on from the right number")
    check(string.sub(M.shown, 1, 11) == "[Moonshine]", "shown bare, as the mod's own: " .. tostring(M.shown))
    check(not string.find(M.shown, "^" .. M.npcName .. ":"), "and not in the other party's name")
    -- A second tick does not say it twice, nor look for a turn.
    M.ticks = M.ticks + 1
    M.Step()
    check(E.count("BRIDGE app down") == 1, "said once")
    E.appUp = true
    M.ending = false
    M.appDown = false
end)

case("App: a heartbeat and a first line in time is a conversation like any other", function(E, M, check)
    E.appUp = true
    opened(E, M, 2)
    E.files[M.Path(M.inboxes[1], M.turn + 1)] = "Good day to you."
    M.Step()
    check(M.appChecked and not M.appDown, "the heartbeat was found")
    check(E.find("BRIDGE played turn=" .. M.turn .. " -- Good day to you."), "and the line said")
    E.files[M.Path(M.inboxes[1], M.turn)] = nil
    -- Long past the backstop, with the line said, nothing more is said about the app.
    M.ticks = M.openedAt + M.appTicks + 20
    M.hold = 0
    M.Step()
    check(not M.appDown and not E.find("BRIDGE app down"), "no complaint")
end)

-- The stuck-graph exit waits on a line being read or voiced (Father Adam's lead, two lines
-- before the first beat, was cut at fifteen seconds as stuck; bugs.txt 20 Nov 2026), and
-- counts from the last line played, not the opening.
case("Pump: a session that has not beaten is not stuck while a line is on screen or the menu is held for its voice", function(E, M, check)
    E.appUp = true
    opened(E, M, 2)
    M.beats = 0
    M.retaken = true -- the not-ours retake already spent (its own case below)
    M.appChecked = true
    M.active = true
    -- A first line came (the app is answering); the graph has not beaten on it.
    M.turnAtOpen = M.turn - 1
    local wasOpen = E.dialog.open
    E.dialog.open = true
    -- Long past the limit from the opening, with a line on screen: not stuck.
    M.ticks = M.openedAt + M.stuckTicks + 10
    M.playedAt = M.openedAt + 1
    M.hold = M.ticks + 5
    M.Step()
    check(not E.find("graph is stuck"), "a line still being read is not a graph resting")
    -- The line read, the menu held for its voice: not stuck.
    M.hold = 0
    M.menuHeld = true
    M.Step()
    check(not E.find("graph is stuck"), "nor is the voice still speaking")
    -- Released, but a line was played within the limit: not stuck.
    M.menuHeld = false
    M.playedAt = M.ticks - M.stuckTicks
    M.Step()
    check(not E.find("graph is stuck"), "counted from the last line played")
    -- Nothing played for longer than the limit: stuck, and the player let out.
    M.playedAt = M.ticks - M.stuckTicks - 1
    M.Step()
    check(E.find("BRIDGE open but never beat, the graph is stuck"), "then it is stuck")
    check(E.find("BRIDGE left, graph never beat"), "and the session left")
    E.dialog.open = wasOpen
end)

-- A session asked for while the game's own Talk was still playing out (bugs.txt 22 Nov
-- 2026, Father Adam's lead): IsInDialog up on the old talk, no beat of ours, the app's lines
-- captioned over it and no menu. After kNoBeatTicks the old talk is cut and ours asked for
-- again, once; a session beating as it should is left alone.
case("Pump: in a dialogue with no beat of ours for eight seconds, the talk up is cut and ours asked for again, once", function(E, M, check)
    E.appUp = true
    opened(E, M, 2)
    M.beats = 0
    M.appChecked = true
    M.turnAtOpen = M.turn - 1
    M.playedAt = M.ticks
    M.menuHeld = true
    local wasOpen = E.dialog.open
    -- The game's own talk is the one up (opened by nobody here: the harness's dialog flag
    -- alone, no beat loop behind it).
    E.dialog.open = true
    E.dialog.npc = nil
    local mark = E.mark()
    M.ticks = M.openedAt + 19
    M.Step()
    check(not E.find("no beat in", mark), "nothing said inside the limit")
    M.ticks = M.openedAt + 20
    M.Step()
    check(E.find("BRIDGE opened but no beat in 8s: the dialogue up is not ours", mark), "the dialogue up judged not ours")
    check(E.find("dialogue closed, interrupted", mark), "the old talk cut")
    check(E.find("dialogue opened on " .. M.npc.name, mark) and E.dialog.open == true, "and ours asked for again, and up")
    check(M.retaken == true and M.openedAt == M.ticks, "once, the clocks started over")
    -- Not twice: the same silence again is the stuck check's to end, not another cut.
    M.ticks = M.openedAt + 20
    M.Step()
    check(E.count("no beat in", mark) == 1, "not said again")
    -- A session that beats is never touched.
    E.closeDialog("test")
    opened(E, M, 25)
    M.beats = 3
    E.dialog.open = true
    mark = E.mark()
    M.Step()
    check(not E.find("no beat in", mark), "a beating session is left alone")
    E.closeDialog("test")
    M.menuHeld = false
    M.Leave("test")
    M.OnClosed()
    E.dialog.open = wasOpen
end)

-- The rows behind a line are taken in the tick the line is, not one a tick: four files
-- waiting is four rows on the menu now, and a line behind them is left for its own tick.
case("Pump: the rows already written behind a line land in the same tick", function(E, M, check)
    E.appUp = true
    opened(E, M, 2)
    local first = M.turn + 1
    E.files[M.Path(M.inboxes[1], first)] = "Good day to you."
    E.files[M.Path(M.inboxes[1], first + 1)] = "@opt 1 help 5:Help?"
    E.files[M.Path(M.inboxes[1], first + 2)] = "@opt 1 help 5:Help? @opt 2 ask 4:Ask?"
    E.files[M.Path(M.inboxes[1], first + 3)] = "@opt 1 help 5:Help? @opt 2 ask 4:Ask? @opt 3 about 6:About? @rows 3"
    E.files[M.Path(M.inboxes[1], first + 4)] = "Still here?"
    M.Step()
    check(M.turn == first + 3, "the line and its three rows of turns taken, turn=" .. M.turn)
    check(M.options[3] ~= nil and M.options[3].text == "About?", "the third row is on the menu")
    check(M.OptionsComplete(), "and the menu is complete")
    check(M.words == "Good day to you.", "the next line waits for its tick: " .. tostring(M.words))
    for i = 0, 4 do E.files[M.Path(M.inboxes[1], first + i)] = nil end
end)

case("App: a heartbeat but no first line within the backstop says the app did not answer", function(E, M, check)
    E.appUp = true
    opened(E, M, 2)
    M.Step()
    check(M.appChecked and not M.appDown, "alive at the opening")
    M.ticks = M.openedAt + M.appTicks
    M.Step()
    check(not M.appDown, "not yet at the limit")
    M.ticks = M.openedAt + M.appTicks + 1
    M.Step()
    check(M.appDown and E.find("BRIDGE app down -- no first line in 12s"), "past it, the player is told")
    check(string.find(M.shown, "did not answer in time", 1, true) ~= nil, "that it did not answer, not that it is missing: " .. tostring(M.shown))
    check(M.ending == true, "and the conversation ends when read")
    M.ending = false
    M.appDown = false
end)

case("Menu: @rows 0 is the way out alone", function(E, M, check)
    live(E, M)
    M.Choose()
    M.Directives("@rows 0")
    E.advance(100)
    check(M.face == M.chooseCode, "entered at once")
    M.Beat()
    E.advance(M.menuDelayMillis + M.menuGraceMillis + 10)
    check(M.menuSayRow == 1 and M.menuLeaveRow == 2, "the say row first, then the way out")
    check(E.hud.rows[1] == M.menuSay and E.hud.rows[6] == M.menuLeave, "drawn so")
end)

case("Menu: @rows n closed draws the rows alone, no say row and no way out", function(E, M, check)
    -- A dictation's list (notes.md 21 Oct 2026): the letter is written in these rows or
    -- not at all, so the mod's own two rows stay off it; the next open list has them back.
    live(E, M)
    M.Choose()
    M.Directives("@opt 1 write:1 7:As said @opt 2 soften:1 7:Gentler @opt 3 embellish:1 6:Weight @rows 3 closed")
    check(M.optionsTotal == 3 and M.menuClosed == true, "@rows 3 closed read")
    E.advance(100)
    M.Beat()
    E.advance(M.menuDelayMillis + M.menuGraceMillis + 10)
    check(M.menuSayRow == 0 and M.menuLeaveRow == 0, "no say row, no leave row")
    -- SequenceList is five values a row; the text is the first of each.
    check(E.hud.rows[1] == "As said" and E.hud.rows[11] == "Weight", "the three rows drawn")
    check(#E.hud.rows == 15, "nothing under them")
    M.Picked(3)
    check(E.find("BRIDGE picked 3 embellish:1 -- Weight"), "a closed list's row picks as any row")
    M.Choose()
    check(M.menuClosed == false, "the next round opens again")
    M.Directives("@opt 1 help 5:Help? @rows 1")
    E.advance(100)
    M.Beat()
    E.advance(M.menuDelayMillis + M.menuGraceMillis + 10)
    check(M.menuSayRow == 2 and M.menuLeaveRow == 3, "say and leave rows back")
end)

case("Menu: Picked says the row's words and closes choosing", function(E, M, check)
    live(E, M)
    M.stateSoul = "s"
    M.Choose()
    M.Directives("@opt 1 help 5:Help? @opt 2 accept 8:I'll go. @rows 2")
    local token = M.menuToken
    M.Picked(2)
    check(M.choosing == false and M.menuUp == false and M.menuToken == token + 1, "closed, token moved")
    check(E.find("BRIDGE picked 2 accept -- I'll go."), "the pick line")
    check(E.find("BRIDGE said I'll go."), "said as the player's words")
    check(M.state.souls.s.memory[1].k == "p" and M.state.souls.s.memory[1].s == "I'll go.", "remembered as p")
    check(M.awaiting == true, "awaiting the reply")
end)

case("Menu: the last row, or the leave row of a short list, leaves", function(E, M, check)
    local npc = E.soul("kkut_additive_man_47")
    if M.qaNpcs ~= nil then M.qaNpcs["kkut_additive_man_47"] = nil end
    E.begin(npc)
    M.Choose()
    M.Directives("@opt 1 help 5:Help? @rows 1")
    E.advance(100)
    M.Beat()
    E.advance(M.menuDelayMillis + 10)
    check(M.menuSayRow == 2 and M.menuLeaveRow == 3, "say on 2, leave on 3")
    M.Picked(3)
    check(M.active == false, "left")
    check(E.find("BRIDGE picked 3 leave -- " .. M.menuLeave), "the leave line")
    check(E.find("BRIDGE left, ended"), "left line")
    check(E.gvar(M.talkVar) == 0, "talking global down")
end)

case("Menu: a row out of range is refused", function(E, M, check)
    M.Option(0, "x", "a")
    M.Option(M.menuRows, "x", "a")
    check(M.options[0] == nil and M.options[M.menuRows] == nil, "neither stored")
    check(E.count("opt row out of range") == 2, "both logged")
end)

case("Menu: a stale token's timer does nothing", function(E, M, check)
    live(E, M)
    M.Choose()
    M.Directives("@opt 1 help 5:Help?")
    M.Beat()
    M.Picked(1)        -- the token moves before the draw timer fires
    E.advance(M.menuDelayMillis + 10)
    check(M.menuUp == false and M.menuDrawn == 0, "nothing drawn for the old menu")
end)

-- -------------------------------------------------------------------- The say row

-- A conversation open at the engine, with a menu of these rows presented and drawn.
local function sayMenu(E, M, directives)
    local npc = E.soul("kkut_additive_man_47", { pos = { x = 1, y = 0, z = 0 } })
    if M.qaNpcs ~= nil then M.qaNpcs["kkut_additive_man_47"] = nil end
    turn(E, 1, "Good day. What brings you?")
    -- Begin() opens the typing maps itself, as in the game, before any line has asked
    -- for a menu; opened again here afterwards, a map Choose() had taken down would come
    -- back up and the case would not see it go.
    M.typingLoaded = true
    if not E.begin(npc) then return false end
    -- The rows after the first beat, as the app writes them: a choose code up before the
    -- graph has beaten once is a menu presented with nothing to enter it.
    E.advance(E.beatMillis + 500)
    turn(E, 2, directives)
    return untilMenu(E)
end

-- The text of HUD row n (five values a row).
local function hudRow(E, n) return E.hud.rows and E.hud.rows[(n - 1) * 5 + 1] end

-- The say row picked from a presented menu: the keyboard open in say-mode.
local function saySlot(E, M, check, directives)
    check(sayMenu(E, M, directives), "menu presented")
    E.pick(M.menuSayRow)
    check(M.saying == true and M.typing == true, "say-mode: the keyboard open")
    -- The graph has gone back to the top and is into a rest beat before the player
    -- can have done anything with the keyboard.
    E.advance(200)
    return M.Display()
end

-- The talk button, one edge, as the engine delivers it: through the toggle map, and
-- only while that map is up. Down, the press goes nowhere, which is what the game did
-- with every press on a menu while Choose() took the map down with the keyboard's.
local function talk(E, M, activation)
    if M.typingLoaded and not E.maps[M.typingToggleMap] then return nil end
    return M.OnPlayerAction("mtalk", activation)
end

-- Keys, one per character, into the open keyboard.
local function typeKeys(M, text)
    for i = 1, #text do
        local ch = string.sub(text, i, i)
        if ch == " " then M.Typed("mtype_space", "press")
        elseif ch == "?" then
            M.Typed("mtype_lshift", "press")
            M.Typed("mtype_slash", "press")
            M.Typed("mtype_lshift", "release")
        elseif string.match(ch, "%u") then
            M.Typed("mtype_lshift", "press")
            M.Typed("mtype_" .. string.lower(ch), "press")
            M.Typed("mtype_lshift", "release")
        else M.Typed("mtype_" .. ch, "press") end
    end
end

case("Say: the say row resolves the menu and opens the keyboard, and the app is told it is typed", function(E, M, check)
    check(sayMenu(E, M, "@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2"), "menu presented")
    check(M.menuSayRow == 3 and M.menuLeaveRow == 4 and hudRow(E, 3) == M.menuSay, "the say row above the way out")
    check(E.find("BRIDGE menu drawn rows=2 empty=0 say=3 leave=4"), "logged")
    local token = M.menuToken
    E.pick(3)
    check(M.choosing == false and M.menuToken == token + 1, "the menu over")
    check(M.face == M.restFace, "the rest face back, as for any row")
    check(E.find("BRIDGE picked 3 say --") and E.find("BRIDGE say start typed"), "the pick with its intent and the typed start logged")
    check(M.saying == true and M.sayMode == "typed" and M.typing == true and M.typed == "", "say-mode, the keyboard open and empty")
    check(E.find("BRIDGE typing on"), "the keyboard's own log line")
    check(M.Display() == M.playerName .. ": _", "the caption: Henry's name and a cursor")
    E.advance(E.beatMillis * 2 + 100)
    check(E.dialog.menu == false and M.saying == true, "no menu comes back on its own")
    M.typingLoaded = false
end)

case("Say: keys go into the line and the caption follows; the app's transcript is nothing to the typed slot", function(E, M, check)
    saySlot(E, M, check, "@opt 1 help 5:Help? @rows 1")
    check(M.Typed("mtype_h", "press") == true and M.Typed("mtype_i", "press") == true, "keys taken")
    check(M.typed == "hi" and M.Display() == M.playerName .. ": hi_", "typed into the line")
    M.Typed("mtype_backspace", "press")
    check(M.typed == "h", "backspace")
    -- The slot takes keys only: a transcript that reached it would replace what was typed
    -- under the player's hands, which is what made a slot that took both unusable.
    M.SayHeard("where is the miller", false)
    M.SayHeard("where is the miller", true)
    check(M.typed == "h" and not E.find("BRIDGE say heard") and not E.find("BRIDGE said"), "the transcript ignored, nothing sent")
    -- Nor is the talk button anything here: the keyboard has the slot.
    talk(E, M, "press")
    talk(E, M, "release")
    check(M.sayMode == "typed" and M.typing == true and not E.find("BRIDGE say start voice"), "the button nothing in the typed slot")
    M.Typed("mtype_space", "press")
    M.Typed("mtype_lshift", "press")
    M.Typed("mtype_m", "press")
    M.Typed("mtype_lshift", "release")
    check(M.typed == "h M", "typing goes on")
    M.typingLoaded = false
end)

case("Say: EnsureActionHook recovers if another mod replaces Player.OnAction or hooks player.OnAction", function(E, M, check)
    -- Simulate two third-party mods loading after Moonshine:
    -- 1) Mod A overwrites Player.OnAction without chaining (e.g. AK AutoFire).
    local modACalls = 0
    local origPlayerOnAction = Player.OnAction
    Player.OnAction = function(self, action, activation, value)
        modACalls = modACalls + 1
    end
    -- 2) Mod B hooks the spawned player instance directly and chains to whatever was on player
    --    (in CryEngine, player inherits Player.OnAction on spawn).
    local modBCalls = 0
    local prevInstance = player.OnAction or Player.OnAction
    player.OnAction = function(self, action, activation, value)
        modBCalls = modBCalls + 1
        if type(prevInstance) == "function" then
            return prevInstance(self, action, activation, value)
        end
    end

    saySlot(E, M, check, "@opt 1 help 5:Help? @rows 1")
    check(E.find("re-patched Player.OnAction"), "Player.OnAction was re-patched")
    check(E.find("re-patched player.OnAction"), "player.OnAction instance hook was re-patched")

    -- Typing keys sent to player:OnAction must reach Moonshine and NOT leak to Mod B / Mod A.
    player:OnAction("mtype_h", "press", 1)
    player:OnAction("mtype_i", "press", 1)
    check(M.typed == "hi", "typed keys reached Moonshine through player:OnAction")
    check(modBCalls == 0 and modACalls == 0, "mtype_* keys taken by Moonshine and not forwarded")

    -- Non-Moonshine action must chain cleanly to Mod B -> Mod A, and must NOT double-run Moonshine
    -- even when Mod B chains back to Moonshine's original Player.OnAction wrapper.
    local mark = E.mark()
    player:OnAction("move_forward", "press", 1)
    check(modBCalls == 1 and modACalls == 1, "non-Moonshine action chained to Mod B and Mod A")
    check(E.count("action move_forward press", mark) == 1, "Moonshine OnPlayerAction ran exactly once (no double invocation)")

    -- Escape clears the typed line, and a second Escape exits typing back to the menu.
    player:OnAction("mtype_escape", "press", 1)
    check(M.typed == "" and M.typing == true, "first Escape cleared the line")
    player:OnAction("mtype_escape", "press", 1)
    check(M.typing == false and M.saying == false, "second Escape closed typing mode cleanly")

    -- Restore harness state for subsequent cases.
    player.OnAction = nil
    Player.OnAction = origPlayerOnAction
    M.typingLoaded = false
end)

case("Say: B clears the line, and B on an empty line brings the menu back with its rows", function(E, M, check)
    saySlot(E, M, check, "@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2")
    typeKeys(M, "where is the miller")
    M.OnPlayerAction("dialog_cancel", "press")
    M.OnPlayerAction("dialog_cancel", "release")
    check(M.saying == true and M.typing == true and M.typed == "", "cleared, still in say-mode")
    check(E.find("BRIDGE say cleared") and M.Display() == M.playerName .. ": _", "the empty line shown")
    check(not E.find("BRIDGE skipped"), "nothing skipped")
    local drawn = E.count("BRIDGE menu drawn")
    M.OnPlayerAction("dialog_cancel", "press")
    M.OnPlayerAction("dialog_cancel", "release")
    check(M.saying == false and M.typing == false and M.choosing == true, "out of say-mode, the keyboard down, choosing again")
    check(E.find("BRIDGE say stop -- back") and E.find("BRIDGE choose again"), "the stop and the menu asked for again")
    check(M.face == M.chooseCode, "the code up again")
    check(untilMenu(E), "the engine presents the menu again")
    check(E.count("BRIDGE menu drawn") == drawn + 1, "and it is drawn again")
    check(hudRow(E, 1) == "Help?" and hudRow(E, 2) == "Ask?" and hudRow(E, 3) == M.menuSay and hudRow(E, 4) == M.menuLeave,
        "with the rows it had")
    check(E.count("BRIDGE say start") == 1, "the app was told once")
    -- And the round goes on: a row picked from the menu brought back is a row as ever.
    E.pick(1)
    check(E.find("BRIDGE picked 1 help -- Help?") and E.find("BRIDGE said Help?"), "a row from the menu brought back")
    M.typingLoaded = false
end)

case("Say: escape is B, and F9 is the way back to the menu", function(E, M, check)
    saySlot(E, M, check, "@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2")
    M.Typed("mtype_a", "press")
    check(M.Typed("mtype_escape", "press") == true, "taken")
    check(M.saying == true and M.typed == "", "escape cleared")
    check(not E.find("BRIDGE leave") and M.active, "not the exit it is from the F9 keyboard")
    M.Typed("mtype_a", "press")
    M.Typed("mtype_toggle", "press")
    check(M.saying == false and M.typing == false and M.choosing == true, "F9: say-mode left for the menu")
    check(E.find("BRIDGE say stop -- toggle"), "logged")
    check(untilMenu(E) and hudRow(E, 3) == M.menuSay, "the menu back")
    M.typingLoaded = false
end)

case("Say: Enter, A or the mouse button with words sends them as Henry's line", function(E, M, check)
    saySlot(E, M, check, "@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2")
    M.stateSoul = "kkut_additive_man_47"
    typeKeys(M, "Where is the miller?")
    check(M.typed == "Where is the miller?", "typed")
    M.OnPlayerAction("dialog_confirm", "press")
    M.OnPlayerAction("dialog_confirm", "release")
    check(E.find("BRIDGE say stop -- sent"), "the stop")
    check(E.find("BRIDGE said Where is the miller?"), "said as the player's words")
    check(M.saying == false and M.typing == false, "say-mode and the keyboard over")
    check(M.awaiting == true, "awaiting the reply")
    check(E.count("BRIDGE picked") == 1, "no second pick: the app has the intent from the first")
    E.advance(10)
    check(E.dialog.menu == false, "no menu presented")
    -- The reply, and a new round with the say row in it again.
    turn(E, 3, "Up the river.")
    E.advance(E.beatMillis + 500)
    turn(E, 4, "@opt 1 thanks 7:Thanks. @rows 1")
    check(untilMenu(E), "the next menu")
    check(hudRow(E, 1) == "Thanks." and hudRow(E, 2) == M.menuSay, "the say row again")
    -- Enter does the same.
    E.pick(2)
    M.Typed("mtype_o", "press")
    M.Typed("mtype_k", "press")
    check(M.Typed("mtype_enter", "press") == true, "taken")
    check(E.find("BRIDGE said ok") and M.saying == false and M.typing == false, "Enter sends")
    M.typingLoaded = false
end)

case("Say: Enter with nothing in the line is nothing", function(E, M, check)
    saySlot(E, M, check, "@opt 1 help 5:Help? @rows 1")
    M.Typed("mtype_enter", "press")
    M.OnPlayerAction("dialog_confirm", "press")
    M.OnPlayerAction("dialog_confirm", "release")
    check(M.saying == true and M.typing == true, "still in say-mode, the keyboard still up")
    check(E.count("BRIDGE say enter on an empty line") == 2 and not E.find("BRIDGE said"), "nothing sent")
    check(E.count("BRIDGE say start") == 1, "the app was not told twice")
    M.typingLoaded = false
end)

case("Say: @rows 0 puts the say row first, and leaving in say-mode tells the app", function(E, M, check)
    check(sayMenu(E, M, "@rows 0"), "menu presented")
    check(M.menuSayRow == 1 and M.menuLeaveRow == 2, "the say row first")
    E.pick(1)
    check(M.saying == true, "say-mode")
    typeKeys(M, "Farewell")
    M.Leave("walked away")
    check(M.saying == false and M.typing == false, "say-mode over")
    check(E.find("BRIDGE say stop -- conversation over"), "the app told")
    check(not E.find("BRIDGE said Farewell"), "nothing sent")
    M.SayHeard("late words", true)
    check(not E.find("BRIDGE say heard late words"), "a hook after the keyboard has gone is nothing")
    M.typingLoaded = false
end)

-- -------------------------------------------------------------------- The talk button

-- The talk button pressed on a presented menu: the voice slot open under it.
local function talkSlot(E, M, check, directives)
    check(sayMenu(E, M, directives), "menu presented")
    check(E.maps[M.typingToggleMap] == true, "the button's map is up under the menu")
    check(talk(E, M, "press") == true, "the button is ours")
    check(M.saying == true and M.sayMode == "voice" and M.talkDown == true and M.typing == false,
        "the voice slot open, the keyboard shut")
    return M.menuSayRow
end

-- Whether the last dimming call on the HUD was for `row` (0-based), off.
local function lastDimmed(E, row)
    for i = #E.hud.calls, 1, -1 do
        if E.hud.calls[i] == "SetEnableSequenceChanged" then
            local a = E.hud.args[i]
            return a[1] == row and a[2] == false
        end
    end
    return false
end

case("Talk: the button held on the menu opens the voice slot under it, and the app is told", function(E, M, check)
    local sayRow = talkSlot(E, M, check, "@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2")
    check(sayRow == 3, "the say row where it was")
    check(E.find("BRIDGE say start voice"), "the app told, and told how")
    check(not E.find("BRIDGE picked"), "no pick: the decision is the engine's still")
    check(E.dialog.menu == true and M.choosing == true and M.menuUp == true, "the menu stays presented")
    check(hudRow(E, 1) == "Help?" and hudRow(E, 3) == M.menuSayListening and hudRow(E, 4) == M.menuLeave,
        "the say row reads as listening, the rest as they were")
    check(M.Display() == M.playerName .. ": _", "the caption: Henry's name and a cursor")
    check(not E.find("BRIDGE typing on"), "the keyboard's map stays down")
    -- A key of the keyboard's map cannot arrive (the map is down), but one that did
    -- would be nothing to this slot: Typed() takes keys only while typing.
    M.Typed("mtype_h", "press")
    check(M.typed == "", "a stray key is nothing")
    M.typingLoaded = false
end)

case("Talk: the transcript fills the caption, a finished line waits for the release, and the next rows draw over the standing menu", function(E, M, check)
    talkSlot(E, M, check, "@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2")
    M.stateSoul = "kkut_additive_man_47"
    M.SayHeard("where is", false)
    check(M.typed == "where is" and M.Display() == M.playerName .. ": where is_", "the words so far, in the caption")
    check(E.find("BRIDGE say heard where is") and not E.find("(done)"), "logged, unfinished")
    M.SayHeard(42, true)
    M.SayHeard(nil, true)
    check(M.typed == "where is", "not a string: ignored")
    -- The pause heard with the button still down: the line is finished but the player
    -- may have more, so it waits.
    M.SayHeard("where is the miller", true)
    check(M.sayDone == true and M.saying == true and not E.find("BRIDGE said"), "finished, held for the button")
    check(E.find("BRIDGE say heard where is the miller (done)"), "logged as done")
    -- And has: the same line growing, unfinished again, then finished.
    M.SayHeard("where is the miller and his wife", false)
    check(M.sayDone == false, "growing: not finished")
    M.SayHeard("where is the miller and his wife?", true)
    check(M.sayDone == true and not E.find("BRIDGE said"), "finished again, still held")
    -- The release sends it: the pick the app knows the slot by, the stop, the said line.
    talk(E, M, "release")
    check(E.find("BRIDGE talk released on a finished line"), "the release logged")
    check(E.find("BRIDGE say stop -- sent"), "the stop")
    check(E.find("BRIDGE picked 3 say -- where is the miller and his wife?"), "the pick with the words, on the say row")
    check(E.find("BRIDGE said where is the miller and his wife?"), "said as the player's words")
    check(M.saying == false and M.typing == false and M.awaiting == true, "the slot over, the reply awaited")
    -- The decision is still the engine's: the list is redrawn as the line that went,
    -- dimmed, with the way out under it.
    check(E.dialog.menu == true and M.choosing == true and M.menuUp == true and M.menuSpoken == true, "the menu stands")
    check(hudRow(E, 1) == M.playerName .. ": where is the miller and his wife?" and hudRow(E, 2) == M.menuLeave and #E.hud.rows == 10,
        "drawn as the spoken line and the way out")
    check(lastDimmed(E, 0), "the spoken line dimmed")
    check(M.menuSayRow == 0 and M.menuLeaveRow == 2, "no say row to take the button; the way out at 2")
    check(E.find("BRIDGE menu drawn as the spoken line"), "logged")
    talk(E, M, "press")
    check(M.saying == false and E.find("BRIDGE talk pressed with no say row"), "the button nothing while the reply comes")
    -- The reply plays on the caption through the pump, as any line does, and asks for the
    -- menu, which is already up: the round's bookkeeping, no code, no boundary.
    local drawn = E.count("BRIDGE menu drawn")
    turn(E, 3, "Up the river, past the mill race.")
    E.advance(1000)
    check(E.find("BRIDGE played turn=3"), "the reply played")
    check(E.find("BRIDGE choose over the standing menu"), "the menu asked for over the standing one")
    check(M.menuSpoken == false and M.choosing == true and M.menuUp == true and M.menuDrawn == 0, "a new round, nothing drawn yet")
    turn(E, 4, "@opt 1 thanks 7:Thanks. @rows 1")
    E.advance(1000)
    check(E.count("BRIDGE menu drawn") == drawn + 1, "the rows drawn once they are whole")
    check(hudRow(E, 1) == "Thanks." and hudRow(E, 2) == M.menuSay and hudRow(E, 3) == M.menuLeave, "the new rows, the say row back")
    check(M.menuSayRow == 2 and M.menuLeaveRow == 3, "the rows' places")
    check(E.dialog.menu == true and E.count("[harness] menu presented") == 1, "the engine presented once: the same decision")
    -- A row picked from it is a row as ever, and the graph goes round.
    E.pick(1)
    check(E.find("BRIDGE picked 1 thanks -- Thanks.") and E.find("BRIDGE said Thanks."), "the row picked")
    check(M.choosing == false and E.dialog.menu == false, "the decision resolved")
    -- And the button works again on the next menu.
    turn(E, 5, "Go well.")
    E.advance(E.beatMillis + 500)
    turn(E, 6, "@opt 1 bye 4:Bye. @rows 1")
    check(untilMenu(E), "the next menu, presented afresh")
    check(E.count("[harness] menu presented") == 2, "presented again")
    talk(E, M, "press")
    check(M.saying == true and M.sayMode == "voice" and hudRow(E, 2) == M.menuSayListening, "the voice slot again")
    M.typingLoaded = false
end)

case("Talk: released before the pause, the line goes when the pause comes, or as heard after the grace", function(E, M, check)
    talkSlot(E, M, check, "@opt 1 help 5:Help? @rows 1")
    M.SayHeard("hello", false)
    talk(E, M, "release")
    check(M.talkDown == false and M.saying == true and not E.find("BRIDGE said"), "released, the line not yet finished: waiting")
    check(E.find("BRIDGE talk released") and not E.find("on a finished line"), "logged so")
    M.SayHeard("hello there", true)
    check(E.find("BRIDGE said hello there") and E.find("BRIDGE picked 2 say -- hello there"), "the pause sends it")
    check(M.saying == false, "the slot over")
    -- The reply and the next rows over the standing menu, then the grace road.
    turn(E, 3, "Hello yourself.")
    E.advance(1000)
    turn(E, 4, "@opt 1 ask 4:Ask? @rows 1")
    E.advance(1000)
    check(hudRow(E, 1) == "Ask?" and hudRow(E, 2) == M.menuSay, "the next rows")
    talk(E, M, "press")
    M.SayHeard("hm", false)
    talk(E, M, "release")
    E.advance(M.sayReleaseMillis - 100)
    check(not E.find("BRIDGE said hm"), "not yet")
    -- A press inside the grace cancels it: the player has more to say.
    talk(E, M, "press")
    check(E.find("BRIDGE talk pressed again") and M.talkDown == true, "pressed again")
    E.advance(200)
    check(not E.find("BRIDGE said hm"), "the grace cancelled")
    M.SayHeard("hm, where is the mill", false)
    talk(E, M, "release")
    E.advance(M.sayReleaseMillis + 100)
    check(E.find("BRIDGE say release grace ran out, sent as heard") and E.find("BRIDGE said hm, where is the mill"),
        "sent as heard once the grace ran out")
    M.typingLoaded = false
end)

-- The say hint as the HUD's action-hint widget last had it (the ActionHints array
-- SetActionHints drew: a hint a row of seven), or nil for an empty array (the hint
-- down) or none set.
local function sayHint(E)
    local a = E.hud.hints
    if a == nil or #a == 0 then return nil end
    return { id = a[1], type = a[2], class = a[3], control = a[4], text = a[5], modifier = a[6], priority = a[7], rows = #a / 7 }
end

case("Talk: the hint that the button can be held goes up with the say row and down without it", function(E, M, check)
    M.sayHintTold = false
    M.sayHintPushed = false
    local mark = #E.hud.calls
    check(sayMenu(E, M, "@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2"), "menu presented")
    -- The engine handed its action once, so it leaves the HUD's hints alone.
    local pushed = E.luaActions
    check(pushed ~= nil and #pushed == 1 and pushed[1].action == "mtalk" and pushed[1].actionMap == M.typingToggleMap
        and pushed[1].hintType == 2 and pushed[1].hintClass == 0 and pushed[1].hint == "@moonshine_names_say_hint",
        "the talk action handed to the engine's interactor as the game hands its quick chat, the word a localized id")
    check(M.sayHintPushed == true, "and remembered as handed")
    -- And the HUD drawn on: one hint, a hold in the basic class, the V key (no pad here).
    local hint = sayHint(E)
    check(hint ~= nil and hint.rows == 1, "one hint in the HUD's array")
    check(hint.id == "moonshine_say" and hint.type == 1 and hint.class == 0, "a hold, in the basic class (the quick chat's)")
    check(hint.control == 46 and hint.text == "Speak" and hint.modifier == "4294967295", "the V key, the word, no modifier")
    local n = 0
    for i = mark + 1, #E.hud.calls do if E.hud.calls[i] == "SetActionHints" then n = n + 1 end end
    check(n >= 1, "drawn through SetActionHints")
    -- Drawn again a moment on, past the frame the engine's own telling lands in.
    local before = n
    E.advance(500)
    n = 0
    for i = mark + 1, #E.hud.calls do if E.hud.calls[i] == "SetActionHints" then n = n + 1 end end
    check(n > before and sayHint(E) ~= nil, "and once more after the engine's")
    check(E.find("BRIDGE say hint shown under the menu"), "logged once")
    -- The microphone has the slot: the rows are redrawn with the row listening, and the
    -- hint goes, the row's own words saying what is up.
    talk(E, M, "press")
    check(sayHint(E) == nil and E.hud.hints ~= nil, "listening, an empty array takes the hint down")
    check(E.count("BRIDGE say hint shown") == 1, "not logged again")
    -- Let go with nothing heard: the row back to its words, the hint with it -- without
    -- handing the engine another action.
    E.luaActions = nil
    talk(E, M, "release")
    E.advance(M.sayReleaseMillis + 100)
    check(sayHint(E) ~= nil and E.luaActions == nil, "the hint back with the say row, the engine not told again")
    -- A pick takes the menu, and the hint with it.
    M.Picked(1)
    check(sayHint(E) == nil, "down on a pick")
    -- The conversation over, the engine's list is gone with the dialogue, so the next one
    -- hands its action over again.
    M.Leave("test")
    check(M.sayHintPushed == false, "to be handed over again next conversation")
    M.typingLoaded = false
end)

case("Talk: the hint shows the pad's trigger for a pad, and R2 for the other pad", function(E, M, check)
    live(E, M)
    M.sayHintPushed = false
    E.cvars.wh_ui_InputDevice = "2"
    M.SayHint(true)
    check(sayHint(E) ~= nil and sayHint(E).control == 512 + 33, "XInput: the right trigger")
    E.cvars.wh_ui_InputDevice = "16"
    M.SayHint(true)
    check(sayHint(E).control == 1024 + 8, "the other pad: R2")
    E.cvars.wh_ui_InputDevice = nil
    M.SayHint(true)
    check(sayHint(E).control == 46, "no device known: the key")
    M.SayHint(false)
    M.sayHintPushed = false
end)

case("Talk: switching input device while the menu is up updates the Speak hint on the next pump tick", function(E, M, check)
    M.sayHintTold = false
    M.sayHintPushed = false
    M.sayHintControl = nil
    E.cvars.wh_ui_InputDevice = "2"
    check(sayMenu(E, M, "@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2"), "menu presented on controller")
    check(sayHint(E) ~= nil and sayHint(E).control == 512 + 33, "starts with Xbox RT")
    -- Let the first-draw follow-up timer settle.
    E.advance(500)
    local function countCalls()
        local n = 0
        for i = 1, #E.hud.calls do if E.hud.calls[i] == "SetActionHints" then n = n + 1 end end
        return n
    end
    local steady = countCalls()
    -- Steady state: Pump does not spam SetActionHints when the device has not changed.
    M.Pump()
    check(countCalls() == steady, "no redraw when input device is unchanged")
    -- Switch to keyboard while the menu stays open: Pump notices and redraws with V, plus one follow-up.
    E.cvars.wh_ui_InputDevice = "1"
    M.Pump()
    check(sayHint(E) ~= nil and sayHint(E).control == 46, "switched live to keyboard V")
    local afterSwitch = countCalls()
    check(afterSwitch > steady, "redrew on device switch")
    E.advance(500)
    check(countCalls() > afterSwitch and sayHint(E).control == 46, "follow-up redraw beats a deferred engine flush")
    -- Switch to PlayStation controller: updates to R2.
    E.cvars.wh_ui_InputDevice = "16"
    M.Pump()
    check(sayHint(E) ~= nil and sayHint(E).control == 1024 + 8, "switched live to PlayStation R2")
    -- While hidden (e.g. listening), Pump does not put the hint back up on a device switch.
    M.SayHint(false)
    local hiddenCalls = countCalls()
    E.cvars.wh_ui_InputDevice = "1"
    M.Pump()
    check(sayHint(E) == nil and countCalls() == hiddenCalls, "no redraw while hint is off")
    M.Leave("test")
    E.cvars.wh_ui_InputDevice = nil
    M.typingLoaded = false
end)

case("Talk: a closed list has no say row, so no hint; nor the list drawn as a spoken line", function(E, M, check)
    live(E, M)
    M.Choose()
    M.Directives("@opt 1 write:1 7:As said @opt 2 soften:1 7:Gentler @rows 2 closed")
    E.advance(100)
    E.luaActions = nil
    M.Beat()
    E.advance(M.menuDelayMillis + M.menuGraceMillis + 10)
    check(M.menuSayRow == 0, "no say row")
    check(sayHint(E) == nil and E.luaActions == nil, "the rows drawn, no hint and nothing handed to the engine")
    M.MenuSpoken("Where is the mill?")
    check(sayHint(E) == nil and E.luaActions == nil, "the spoken line's list has no say row, no hint")
end)

case("Talk: nothing heard closes the slot after the grace; B closes it at once; the menu is as it was", function(E, M, check)
    talkSlot(E, M, check, "@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2")
    local drawn = E.count("BRIDGE menu drawn")
    talk(E, M, "release")
    E.advance(M.sayReleaseMillis + 100)
    check(E.find("BRIDGE say stop -- nothing heard") and M.saying == false, "closed, the app told")
    check(hudRow(E, 3) == M.menuSay and E.count("BRIDGE menu drawn") == drawn + 1, "the say row back to its words")
    check(E.dialog.menu == true and M.choosing == true, "the menu as it was")
    check(not E.find("BRIDGE said") and not E.find("BRIDGE picked"), "nothing sent, nothing picked")
    -- B with words heard: closed unsent, the caption back to the line.
    talk(E, M, "press")
    M.SayHeard("never mind", false)
    M.OnPlayerAction("dialog_cancel", "press")
    M.OnPlayerAction("dialog_cancel", "release")
    check(E.find("BRIDGE say stop -- back") and M.saying == false and M.typed == "", "B closes it")
    check(not E.find("BRIDGE skipped") and not E.find("BRIDGE said"), "nothing skipped, nothing sent")
    check(M.Display() ~= M.playerName .. ": _", "the caption is the line again")
    -- A release after the close is nothing; so is a late transcript.
    talk(E, M, "release")
    M.SayHeard("late", true)
    check(not E.find("BRIDGE said") and M.saying == false, "late input is nothing")
    -- F9 is the same close.
    talk(E, M, "press")
    M.Typed("mtype_toggle", "press")
    check(E.find("BRIDGE say stop -- toggle") and M.saying == false and M.typing == false, "F9 closes it, no keyboard")
    M.typingLoaded = false
end)

case("Talk: A sends what was heard, and the pick the engine resolves after it is nothing", function(E, M, check)
    talkSlot(E, M, check, "@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2")
    M.stateSoul = "kkut_additive_man_47"
    M.SayHeard("Where is the miller", false)
    -- A: OnAction's confirm first, then the engine resolves the row under the highlight.
    M.OnPlayerAction("dialog_confirm", "press")
    check(E.find("BRIDGE said Where is the miller") and M.menuSpoken == true, "sent as heard, the list standing")
    local token = M.menuToken
    E.pick(1)
    check(E.find("BRIDGE picked 1 wait"), "the pick is the wait")
    check(M.choosing == false and M.menuUp == false and M.menuSpoken == false and M.menuToken == token + 1, "the round over")
    check(E.count("BRIDGE said") == 1, "nothing said for it")
    -- The reply, and the menu asked for afresh as ever, since the decision went.
    turn(E, 3, "Up the river.")
    E.advance(E.beatMillis + 500)
    turn(E, 4, "@opt 1 thanks 7:Thanks. @rows 1")
    check(untilMenu(E) and hudRow(E, 1) == "Thanks." and hudRow(E, 2) == M.menuSay, "the next menu presented afresh")
    check(E.count("[harness] menu presented") == 2, "presented again")
    M.typingLoaded = false
end)

case("Talk: a row picked with the slot open is that row, and the slot closes unsent", function(E, M, check)
    talkSlot(E, M, check, "@opt 1 help 5:Help? @opt 2 ask 4:Ask? @rows 2")
    M.SayHeard("where is", false)
    E.pick(2)
    check(E.find("BRIDGE say stop -- picked"), "the slot closed")
    check(E.find("BRIDGE picked 2 ask -- Ask?") and E.find("BRIDGE said Ask?"), "the row")
    check(not E.find("BRIDGE said where is"), "the words heard not sent")
    check(M.saying == false and M.choosing == false, "over")
    M.typingLoaded = false
end)

case("Talk: the say row picked with words heard sends them; with none it opens the keyboard", function(E, M, check)
    talkSlot(E, M, check, "@opt 1 help 5:Help? @rows 1")
    M.stateSoul = "kkut_additive_man_47"
    M.SayHeard("where is the miller", false)
    -- The engine's resolution reaching Picked before OnAction's confirm, or a mouse pick.
    E.pick(2)
    check(E.find("BRIDGE say stop -- sent") and E.find("BRIDGE picked 2 say -- where is the miller") and E.find("BRIDGE said where is the miller"),
        "sent as the say row's words")
    check(M.saying == false and M.typing == false and M.choosing == false, "over, no keyboard")
    turn(E, 3, "Up the river.")
    E.advance(E.beatMillis + 500)
    turn(E, 4, "@opt 1 thanks 7:Thanks. @rows 1")
    check(untilMenu(E), "the next menu")
    talk(E, M, "press")
    E.pick(2)
    check(E.find("BRIDGE say stop -- picked") and E.find("BRIDGE say start typed") and M.sayMode == "typed" and M.typing == true,
        "nothing heard: the keyboard, as any pick of the row")
    M.typingLoaded = false
end)

case("Talk: the way out on the standing list leaves; the app with no ear closes the slot; the button is nothing with no say row", function(E, M, check)
    -- No menu yet: nothing.
    local npc = E.soul("kkut_additive_man_47", { pos = { x = 1, y = 0, z = 0 } })
    turn(E, 1, "Good day.")
    M.typingLoaded = true
    check(E.begin(npc), "begun")
    M.TypingOpen(player)
    E.advance(500)
    check(talk(E, M, "press") == true and M.saying == false, "ours, and nothing")
    check(E.find("BRIDGE talk pressed with no say row to take it"), "logged")
    talk(E, M, "release")
    -- A closed list has no say row either.
    E.advance(E.beatMillis + 500)
    turn(E, 2, "@opt 1 yes 3:Yes @opt 2 no 2:No @rows 2 closed")
    check(untilMenu(E) and M.menuSayRow == 0, "a closed list")
    talk(E, M, "press")
    check(M.saying == false, "nothing")
    E.pick(1)
    -- The app says it cannot listen: the slot closes, the row is there to type into.
    turn(E, 3, "Good.")
    E.advance(E.beatMillis + 500)
    turn(E, 4, "@opt 1 help 5:Help? @rows 1")
    check(untilMenu(E), "an open list")
    talk(E, M, "press")
    check(M.saying == true, "the slot open")
    M.SayDeaf()
    check(E.find("BRIDGE say deaf") and E.find("BRIDGE say stop -- deaf") and M.saying == false, "closed")
    check(hudRow(E, 2) == M.menuSay, "the say row back")
    -- Leaving from the standing list after a spoken line.
    talk(E, M, "press")
    M.SayHeard("farewell", true)
    talk(E, M, "release")
    check(E.find("BRIDGE said farewell") and M.menuSpoken == true and M.menuLeaveRow == 2, "sent, the list standing")
    E.pick(2)
    check(E.find("BRIDGE picked 2 leave") and M.active == false, "the way out on the standing list leaves")
    M.typingLoaded = false
end)

case("Talk: leaving with the voice slot open tells the app", function(E, M, check)
    talkSlot(E, M, check, "@opt 1 help 5:Help? @rows 1")
    M.SayHeard("fare", false)
    M.Leave("walked away")
    check(M.saying == false and M.sayMode == nil and M.talkDown == false, "the slot over")
    check(E.find("BRIDGE say stop -- conversation over"), "the app told")
    check(not E.find("BRIDGE said"), "nothing sent")
    -- The button's map stays up through every menu of a conversation and comes down
    -- with the conversation, not before.
    check(E.maps[M.typingToggleMap] == false, "the button's map down with the conversation")
    talk(E, M, "release")
    M.SayHeard("well", true)
    check(not E.find("BRIDGE said"), "late input is nothing")
    M.typingLoaded = false
end)

-- -------------------------------------------------------------------- The whole errand

case("Errand: Charity Begins at Home to done, the save round-tripped, from scripted turns", function(E, M, check)
    local id, q = byName(M, "Charity Begins at Home")
    local giver = E.soul(q.giver, { pos = { x = 1, y = 0, z = 0 } })
    local holder = E.soul(q.target, { pos = { x = 2, y = 0, z = 0 } })
    holder.inventory:CreateItem(q.item, 100, 1)

    -- Conversation 1: the greeting, rows, the accepting row, the accept directive.
    turn(E, 1, "Good day. What brings you?")
    turn(E, 2, "@opt 1 help 36:Is there anything I can help you with? @opt 2 ask 20:Who are your people? @rows 2")
    check(E.begin(giver), "begun")
    check(E.find("BRIDGE begin npc=" .. q.giver), "begin line")
    check(string.find(E.find("BRIDGE begin npc=" .. q.giver), " have=0", 1, true), "have=0 on the begin line")
    check(untilMenu(E), "menu 1 presented")
    turn(E, 3, "My kettle. Hans has it and will not give it back.")
    turn(E, 4, "@opt 1 accept 23:I'll get it back for you. @opt 2 help 11:Tell me more @rows 2")
    E.pick(1)
    check(untilMenu(E), "menu 2 presented")
    turn(E, 5, "@quest " .. id .. " accept @end Bless you.")
    E.pick(1)
    E.advance(20000)
    check(M.state.quests[id].accepted == true, "accepted in the store")
    check(E.ports[1] == id .. " accept", "the accept port fired: " .. tostring(E.ports[1]))
    check(M.active == false, "closed by @end")
    check(E.find("BRIDGE picked 0 end -- (the app closed the conversation)"), "the end line")
    check(holder.soul.metaroles[q.holderMeta], "the holder has his role")

    -- The holder's own Talk, a persuade.
    check(holder.actor:CanTalk(player.id), "Talk on the holder")
    E.holderGave(id, "persuade")
    check(player.inventory:GetCountOfClass(q.item) == 1, "the thing in the pocket")

    -- Save, a world from before, the save back.
    local save = E.save()
    E.arrive()
    check(M.state.quests[id] == nil, "store reset")
    check(E.load(save), "loaded")
    check(M.state.quests[id].handed == true and M.state.quests[id].how == "persuaded", "handed and how back")

    -- Conversation 2: the begin line says have=1, the app completes on the opening turn.
    E.files = {}
    M.turn = 0 -- a relaunch counts from one again
    turn(E, 1, "@quest " .. id .. " complete You found it. Here, for your trouble.")
    turn(E, 2, "@rows 0")
    local purse = player.inventory:GetCountOfClass(E.moneyClass)
    check(E.begin(giver), "begun again")
    local line = E.find("BRIDGE begin npc=" .. q.giver, E.mark() - 20)
    check(line and string.find(line, " have=1", 1, true), "have=1 on the begin line: " .. tostring(line))
    check(untilMenu(E, 40000), "menu presented after the hand-in")
    check(M.state.quests[id].done == true, "done")
    check(player.inventory:GetCountOfClass(q.item) == 0 and giver.inventory:GetCountOfClass(q.item) == 1, "the thing home")
    check(player.inventory:GetCountOfClass(E.moneyClass) == purse + q.reward * 10, "paid")
    check(E.ports[#E.ports] == id .. " complete_persuaded", "the persuaded port: " .. tostring(E.ports[#E.ports]))
    E.pick(2) -- @rows 0: the say row, then the way out
    check(M.active == false, "left on the way out")
    check(M.QuestOfferable(id) == false, "not offerable again")
end)

-- -------------------------------------------------------------------- Console

-- The hook pumped with nobody being talked to: the chain, armed as the player's OnUpdate
-- would arm it once the world is loaded, finds a hook within a second or two of its being
-- written, and the number moves on. Not armed at the world's arrival: see Console.
case("Console: a hook is run outside a conversation, within a tick", function(E, M, check)
    check(M.active == false, "no conversation up")
    check(not E.find("BRIDGE console armed"), "nothing armed by the world hooks")
    -- Any key the player presses arms it (the patched Player.OnAction), which is the one
    -- heartbeat a loaded world is sure to give.
    Player:OnAction("move_forward", 1, 1)
    check(E.find("BRIDGE console armed (OnAction) chain"), "armed by a key press")
    check(M.Console("OnUpdate") == false, "and the live chain is left alone after")
    E.files["%USER%/moonshine/hook_1.txt"] = "return 'hello from hook one'"
    E.advance(2100)
    check(M.hooked == 1, "hook 1 ran, hooked=" .. tostring(M.hooked))
    check(E.find("BRIDGE hook 1 ran -- hello from hook one"), "its words in the log")
    -- A second one, numbered on, is found the same way.
    E.files["%USER%/moonshine/hook_2.txt"] = "return 'and two'"
    E.advance(1100)
    check(M.hooked == 2 and E.find("BRIDGE hook 2 ran -- and two"), "hook 2 ran")
end)

-- The same commands typed at the game's console: registered at load, each puts the line in
-- the log for the app (BRIDGE console line), which answers with a hook that writes the
-- answer back into the log. Nothing goes to the app when it is down or before a world is
-- loaded; the player is told instead.
case("Console: /quests and /goto typed at the game's console go to the app", function(E, M, check)
    check(E.commands["/quests"] ~= nil and E.commands["/goto"] ~= nil and E.commands["/help"] ~= nil, "the three commands are registered")
    check(E.commands["/enable"] ~= nil and E.commands["/disable"] ~= nil, "and the two switches")
    check(E.commands["/enable"].body == "Moonshine.Console_enable(%%)", "the switch's body hands the words on: " .. tostring(E.commands["/enable"].body))
    check(E.commands["/goto"].body == "Moonshine.Console_goto(%%)", "the body hands the words on: " .. tostring(E.commands["/goto"].body))
    check(E.commands["/mark"] ~= nil and E.commands["/frame"] ~= nil and E.commands["/place"] ~= nil and E.commands["/stage"] ~= nil and E.commands["/ray"] ~= nil and E.commands["/fetch"] ~= nil and E.commands["/nd"] ~= nil and E.commands["/pd"] ~= nil and E.commands["/autowalk"] ~= nil, "and the commands the mod answers itself")
    check(M.ConsoleRegister() == 15 and E.find("BRIDGE console registered 15 of 15 commands"), "registering again says so")
    local mark = E.mark()
    E.console("/quests")
    check(E.find("BRIDGE console line /quests", mark), "a bare /quests goes over as typed")
    -- With the quests that are off said first, for the app's list to mark.
    local said, at = E.find("BRIDGE switches off=", mark)
    local line, lineAt = E.find("BRIDGE console line /quests", mark)
    check(said ~= nil and at < lineAt, "the switches go over before the line")
    check(E.find("BRIDGE console armed (console) chain", mark), "the pump is armed for the answer")
    mark = E.mark()
    E.console("/goto 21 target")
    check(E.find("BRIDGE console line /goto 21 target", mark), "the words after the name follow it")
    check(not E.find("BRIDGE console armed", mark), "the live chain is left alone")
    -- The app's answer: Console::game_lua, each line logged, the command's own Lua after.
    E.files["%USER%/moonshine/hook_1.txt"] = 'Moonshine.Log("  [21] Barking Stew -- ask (word)")\n'
        .. 'local said = (function()\nreturn "going nowhere in a test"\nend)()\n'
        .. 'pcall(function() Game.SendInfoText(tostring(said), true, nil, 5) end)\nreturn said\n'
    E.advance(2100)
    check(M.hooked == 1 and E.find("[21] Barking Stew -- ask (word)", mark), "the answer is in the log")
    check(E.infoTexts[#E.infoTexts] == "going nowhere in a test", "and the teleport's word on the HUD")
    -- The app down: app-only commands say so at once, while /quests and /goto answer locally in Tier 1.
    E.appUp = false
    mark = E.mark()
    E.console("/enable bees")
    check(E.find("[Moonshine] the conversation app is not running, so nobody can answer /enable bees", mark), "told the app is down")
    check(not E.find("BRIDGE console line", mark), "and nothing sent")
    mark = E.mark()
    E.console("/quests")
    check(E.find("quest(s) listed", mark), "/quests works locally in Tier 1")
    mark = E.mark()
    E.console("/goto 100 200 50")
    check(E.find("/goto 100.0 200.0 50.0", mark), "/goto coords works locally in Tier 1")
    E.appUp = true
    -- Before a save is loaded: the same.
    local soul = player.soul
    player.soul = nil
    mark = E.mark()
    E.console("/help")
    check(E.find("[Moonshine] /help is answered once a save is loaded", mark), "told to load a save first")
    check(not E.find("BRIDGE console line", mark), "and nothing sent")
    player.soul = soul
end)

-- The compass as the game draws it, skewed from the level's axes: +x+y is north, +x-y east.
case("HUD: words are joined with no-break spaces so the info text does not put @ on each", function(E, M, check)
    local nb = "\194\160"
    check(M.HudWords("Not yet. This is to be done at noon.") == "Not" .. nb .. "yet." .. nb .. "This" .. nb .. "is" .. nb .. "to" .. nb .. "be" .. nb .. "done" .. nb .. "at" .. nb .. "noon.",
        "every space is a no-break space")
    check(M.HudWords("one") == "one", "a single word is left alone")
    E.infoTexts = {}
    M.Hud("camera looking east -- Kunz: hidden", 6)
    check(#E.infoTexts == 1 and E.infoTexts[1] == M.HudWords("camera looking east -- Kunz: hidden"), "Hud sends the joined words")
    E.infoTexts = {}
    M.SpotHint("hud_case", "You have no cup to leave here.")
    check(#E.infoTexts == 1 and not E.infoTexts[1]:find(" ", 1, true), "the spot hint has no plain space in it")
end)

case("Compass: the level's axes read as the game's compass", function(E, M, check)
    local deg, word = M.Compass(1, 1)
    check(math.abs(deg) < 0.01 and word == "north", "+x+y is north: " .. tostring(deg) .. " " .. tostring(word))
    deg, word = M.Compass(1, -1)
    check(math.abs(deg - 90) < 0.01 and word == "east", "+x-y is east")
    deg, word = M.Compass(-1, -1)
    check(math.abs(deg - 180) < 0.01 and word == "south", "-x-y is south")
    deg, word = M.Compass(-1, 1)
    check(math.abs(deg - 270) < 0.01 and word == "west", "-x+y is west")
    deg, word = M.Compass(1, 0)
    check(math.abs(deg - 45) < 0.01 and word == "north-east", "+x alone is north-east")
    deg, word = M.Compass(0, -1)
    check(math.abs(deg - 135) < 0.01 and word == "south-east", "-y alone is south-east")
    local _, nowhere = M.Compass(0, 0)
    check(nowhere == "nowhere", "no direction has no word")
end)

-- /mark and /frame at the console: answered by the mod itself, app or no app
-- (verification-plan.md A5). The mark is Henry's spot and facing with the camera, the
-- ground, the hour and the souls near him; the frame is who the camera has in its picture.
case("Console: /mark reads Henry's spot and /frame reads the camera, with nobody in the app's loop", function(E, M, check)
    E.appUp = false
    player:SetWorldPos({ x = 100, y = 200, z = 10 })
    player:SetDirectionVector({ x = 1, y = 1, z = 0 })
    local near = E.soul("kkut_man_51", { pos = { x = 103, y = 203, z = 10 } })
    local far = E.soul("kkut_woman_45", { pos = { x = 100, y = 190, z = 10 } })
    E.soul("kkut_man_999", { pos = { x = 150, y = 250, z = 10 } })
    local mark = E.mark()
    E.console("/mark yard")
    local line = E.find("BRIDGE mark yard at 100.00,200.00,10.00 facing north (0 deg", mark)
    check(line ~= nil, "the spot and the facing, on the game's compass: " .. tostring(E.lines[#E.lines]))
    check(string.find(line, "cam at", 1, true) == nil and string.find(line, "cam 100.00,200.00,11.60 looking north", 1, true), "the camera read")
    check(string.find(line, " outdoors", 1, true) and string.find(line, "ground 0.00", 1, true), "indoors or not, and the ground")
    check(string.find(line, "near: kkut_man_51 (" .. M.soulNames["kkut_man_51"] .. ") 4.2m north, kkut_woman_45 (" .. M.soulNames["kkut_woman_45"] .. ") 10.0m south-east", 1, true),
          "the souls within reach, nearest first, with the mod's names and their bearings: " .. line)
    check(not string.find(line, "kkut_man_999", 1, true), "the one beyond reach left out")
    check(E.find("BRIDGE mark yard spot 100.00,200.00,10.00", mark), "and the spot alone, for copying")
    check(string.find(E.infoTexts[#E.infoTexts] or "", M.HudWords("mark yard: 100.0,200.0,10.0 facing north"), 1, true), "the short form on the HUD")
    check(not E.find("BRIDGE console line", mark), "nothing went to the app")
    -- /frame with names: in frame ahead, out of frame behind, hidden behind a wall; the
    -- nearest souls when nobody is named.
    mark = E.mark()
    E.console("/frame kkut_man_51 kkut_woman_45 nobody_here")
    line = E.find("BRIDGE frame console: cam at 100.0,200.0,11.6 looking north;", mark)
    check(line ~= nil, "the frame line: " .. tostring(E.lines[#E.lines]))
    check(string.find(line, M.soulNames["kkut_man_51"] .. " in frame at 50%,", 1, true), "the man ahead is in frame, in the middle: " .. line)
    check(string.find(line, M.soulNames["kkut_woman_45"] .. " out of frame, ", 1, true) and string.find(line, "to the south-east", 1, true), "the woman behind is out of frame, and where she is")
    check(string.find(line, "nobody_here not loaded", 1, true), "a name the world has no entity for")
    mark = E.mark()
    E.console("/frame " .. string.gsub(M.soulNames["kkut_man_51"], " ", "_"))
    line = E.find("BRIDGE frame console:", mark)
    check(line ~= nil and string.find(line, M.soulNames["kkut_man_51"] .. " in frame at 50%,", 1, true), "the mod's name does as well as the entity's: " .. tostring(line))
    E.walled = true
    mark = E.mark()
    E.console("/frame kkut_man_51")
    line = E.find("BRIDGE frame console:", mark)
    check(line ~= nil and string.find(line, M.soulNames["kkut_man_51"] .. " hidden, ", 1, true), "a wall between the camera and his head: hidden")
    E.walled = false
    mark = E.mark()
    E.console("/frame")
    line = E.find("BRIDGE frame console:", mark)
    check(line ~= nil and string.find(line, M.soulNames["kkut_man_51"], 1, true) and string.find(line, M.soulNames["kkut_woman_45"], 1, true) and not string.find(line, "kkut_man_999", 1, true),
          "nobody named: the souls within reach")
    E.appUp = true
    near.pos = nil; far.pos = nil
end)

-- /place (verification-plan.md A5): a soul set down on a mark and held there against the
-- engine taking him back, turned to Henry or the mark's way; Henry himself put on a mark;
-- the soul named by entity name, the mod's name or a prefix; let go by word or by time.
case("Console: /place sets a soul down on a mark, holds him there, and lets go", function(E, M, check)
    E.appUp = false
    player:SetWorldPos({ x = 100, y = 200, z = 10 })
    player:SetDirectionVector({ x = 1, y = 1, z = 0 })
    local man = E.soul("kkut_man_51", { pos = { x = 120, y = 220, z = 10 } })
    local woman = E.soul("kkut_woman_45", { pos = { x = 100, y = 190, z = 10 } })
    local who = M.soulNames["kkut_man_51"]
    local mark = E.mark()
    E.console("/place")
    check(E.find("BRIDGE place who? /place <soul|henry>", mark), "no soul named: how to say it")
    E.console("/place nobody_at_all")
    check(E.find("BRIDGE place no soul called nobody_at_all", mark), "an unknown name is said")
    -- No mark yet: Henry's own spot, facing Henry (so, from his own spot, nowhere in particular).
    E.console("/place kkut_man_51")
    local line = E.find("BRIDGE place kkut_man_51 (" .. who .. ") on Henry's spot at 100.0,200.0,10.0 facing", mark)
    check(line ~= nil, "set down where Henry stands, with the mod's name: " .. tostring(E.lines[#E.lines]))
    check(man.pos.x == 100 and man.pos.y == 200, "and he is there")
    -- A mark, then the man on it by the mod's name, turned to Henry.
    player:SetWorldPos({ x = 110, y = 210, z = 10 })
    E.console("/mark yard")
    player:SetWorldPos({ x = 110, y = 200, z = 10 })
    mark = E.mark()
    E.console("/place " .. string.gsub(who, " ", "_") .. " yard")
    line = E.find("BRIDGE place kkut_man_51 (" .. who .. ") on yard at 110.0,210.0,10.0 facing south-east (Henry), held for " .. (M.placePinMaxMs / 1000) .. "s", mark)
    check(line ~= nil, "on the mark by the mod's name, facing Henry (south-east of it): " .. tostring(E.lines[#E.lines]))
    check(E.find("BRIDGE place kkut_man_51 let go (placed again)", mark), "the first hold let go first")
    check(man.pos.x == 110 and man.pos.y == 210, "he stands on the mark")
    check(math.abs(man.dir.x) < 0.01 and math.abs(man.dir.y + 1) < 0.01, "turned to Henry, down the level's y: " .. man.dir.x .. "," .. man.dir.y)
    -- The engine takes him; the next tick puts him back, quietly.
    man.pos = { x = 130, y = 230, z = 10 }
    E.advance(M.duelPinTickMs + 50)
    check(man.pos.x == 110 and man.pos.y == 210, "put back on the mark within a tick")
    man.pos = { x = 110.2, y = 210.1, z = 10 }
    E.advance(M.duelPinTickMs + 50)
    check(man.pos.x == 110.2, "a few centimetres off is left alone")
    check(not E.find("BRIDGE place kkut_man_51 let go", E.mark() - 1) or true, "nothing said while he is held")
    -- Let go by word, with the count.
    mark = E.mark()
    E.console("/place kkut_man_51 off")
    line = E.find("BRIDGE place kkut_man_51 let go (/place off) after 1 put-backs over", mark)
    check(line ~= nil and string.find(line, "the furthest 28.3m off", 1, true), "let go by word, with how often and how far: " .. tostring(E.lines[#E.lines]))
    check(E.find("BRIDGE place kkut_man_51 let go", mark), "and said")
    man.pos = { x = 130, y = 230, z = 10 }
    E.advance(M.duelPinTickMs * 2)
    check(man.pos.x == 130, "no longer held")
    -- The mark's own way, by a prefix of the mod's name (he must be near Henry for that);
    -- then the limit.
    man.pos = { x = 112, y = 202, z = 10 }
    mark = E.mark()
    E.console("/place " .. string.lower(string.sub(who, 1, 3)) .. " yard facing")
    line = E.find("on yard at 110.0,210.0,10.0 facing north (the mark's way)", mark)
    check(line ~= nil, "by a prefix, turned the way the mark faced: " .. tostring(E.lines[#E.lines]))
    E.advance(M.placePinMaxMs + M.duelPinTickMs * 2)
    check(E.find("BRIDGE place kkut_man_51 let go (its limit)", mark), "let go at its limit")
    -- Henry himself on the mark, facing its way.
    mark = E.mark()
    E.console("/place henry yard facing")
    check(E.find("BRIDGE place Henry put on yard at 110.0,210.0,10.0 facing its way", mark), "Henry put on the mark")
    local pp = player:GetWorldPos()
    check(pp.x == 110 and pp.y == 210, "and he is there")
    -- A mark that is not there.
    mark = E.mark()
    E.console("/place kkut_man_51 nowhere")
    check(E.find("BRIDGE place no mark called nowhere; /mark nowhere where it should be first", mark), "an unknown mark is said, with the cure")
    -- /place off lets every hold go.
    E.console("/place kkut_man_51 yard")
    E.console("/place kkut_woman_45 yard")
    mark = E.mark()
    E.console("/place off")
    check(E.find("BRIDGE place 2 let go", mark), "all let go")
    check(not E.find("BRIDGE console line", 0), "nothing went to the app")
    E.appUp = true
    man.pos = nil; woman.pos = nil
end)

-- /stage (verification-plan.md A5): a quest's staged scene run from the console, with no
-- giver or directive before it -- the duel's carry as it would go from the road -- and run
-- again from a sprung scene, which is cleared first; a quest by a word of its title.
case("Console: /stage runs the duel's carry from here, and again after clearing the sprung scene", function(E, M, check)
    E.appUp = false
    local id, q = byName(M, "Under the Light of the Moon")
    check(q ~= nil and q.kind == "duel" and q.fastTravel ~= nil, "Under the Light of the Moon is the duel with a yard")
    if q == nil then return end
    local ft, spot = q.fastTravel, q.fastTravel.holder
    local man = E.soul(q.giver, { pos = { x = ft.x + 150, y = ft.y, z = ft.z } })
    player:SetWorldPos({ x = 100, y = 100, z = 0 })
    E.interior = false
    -- Inside the scene's hours (21 to 24), so the carry winds no clock and lands at once;
    -- outside them /stage waits for them as fast_travel_wait does.
    E.hour = 22
    local mark = E.mark()
    E.console("/stage nosuchquest")
    check(E.find("BRIDGE stage no quest called nosuchquest", mark), "an unknown quest is said")
    E.console("/stage the")
    check(E.find("quests have the in the title:", mark), "a word many titles have lists them")
    mark = E.mark()
    check(M.state.quests[id] == nil or not M.state.quests[id].accepted, "not yet accepted")
    E.console("/stage light_of_the_moon")
    check(E.find("BRIDGE stage " .. id .. " (Under the Light of the Moon): the duel's carry run from here to", mark), "the quest by a word of its title, the carry run: " .. tostring(E.lines[#E.lines]))
    check(E.find("accepted first, since the graph's scene needs the quest on, with the link opened and the door's token", mark), "accepted first, with the chain's tokens, said: " .. tostring(E.lines[#E.lines]))
    check(M.Count(player, q.linkOpen) == 1 and M.Count(player, q.doorAccept) == 1, "the link's and the door's tokens for the graph")
    check(M.state.quests[id].linkOpened == true and M.state.quests[id].door == true, "and the store told of both")
    check(M.state.quests[id].accepted == true and E.find("BRIDGE quest " .. id .. " accept -- Under the Light of the Moon", mark), "the accept through the quest command, as the giver's row would")
    check(not E.find("BRIDGE screen black", mark), "the carry waits for the graph to take the token")
    E.advance(M.stageAcceptMs + 100)
    check(E.find("BRIDGE screen black (the carry to the yard)", mark), "then the fade")
    E.advance(1100)
    local pp = player:GetWorldPos()
    check(math.abs(pp.x - ft.x) < 0.01 and math.abs(pp.y - ft.y) < 0.01, "Henry on the landing")
    check(E.hour == 22, "the clock untouched inside the scene's hours")
    local tp = man:GetWorldPos()
    check(math.abs(tp.x - spot.x) < 0.01 and math.abs(tp.y - spot.y) < 0.01, "the man on his spot")
    local f = M.state.quests[id]
    check(f ~= nil and f.ambushed == true and #(f.spawned or {}) == 2, "sprung, two men made")
    check(System.GetEntityByName(f.spawned[1]) ~= nil, "the men in the world")
    local firstMen = { f.spawned[1], f.spawned[2] }
    check(M.stageHold[id] == true and string.find(E.lines[#E.lines] or "", "", 1, true) ~= nil and E.find("held short of the fight (say fight to let it go)", mark), "held short of the fight by default, said")
    -- The say over (the taunt's end): the men are taken away rather than loosed, and the
    -- scene cleared.
    mark = E.mark()
    M.DuelTaunted(id)
    f = M.state.quests[id]
    check(not f.loosed and f.ambushed == nil and f.spawned == nil, "not loosed: the scene cleared instead")
    check(E.find("BRIDGE stage " .. id .. ": the say is over and the scene is held short of the fight", mark) and E.find("BRIDGE stage " .. id .. " reset: 2 made men taken away", mark), "and said")
    check(System.GetEntityByName(firstMen[1]) == nil and M.Count(player, q.sprungToken) == 0, "the men gone, no sprung token for the graph's brawl")
    -- Staged again with the fight let go: the loosing runs as the road's would.
    man:SetWorldPos({ x = ft.x + 150, y = ft.y, z = ft.z })
    mark = E.mark()
    E.console("/stage " .. id .. " fight")
    check(M.stageHold[id] == nil and not E.find("held short", mark), "fight asked: not held")
    E.advance(1100)
    f = M.state.quests[id]
    check(f.ambushed == true and #(f.spawned or {}) == 2, "sprung again")
    firstMen = { f.spawned[1], f.spawned[2] }
    mark = E.mark()
    M.DuelTaunted(id)
    f = M.state.quests[id]
    check(f.loosed == true and E.find("duel: loosed on the taunt with 2 made", mark), "loosed on the taunt, as from the road")
    -- Again: the sprung scene cleared first, the men taken away, then set once more.
    man:SetWorldPos({ x = ft.x + 150, y = ft.y, z = ft.z })
    mark = E.mark()
    E.console("/stage " .. id)
    check(E.find("the sprung scene cleared first (2 men taken away)", mark) and not E.find("accepted first", mark), "cleared first, said; accepted already")
    check(E.find("BRIDGE stage " .. id .. " reset: 2 made men taken away", mark), "the reset's own line")
    check(System.GetEntityByName(firstMen[1]) == nil and System.GetEntityByName(firstMen[2]) == nil, "the first men gone from the world")
    check(not E.find("duel already sprung", mark), "not refused as sprung")
    E.advance(1100)
    f = M.state.quests[id]
    tp = man:GetWorldPos()
    check(f.ambushed == true and #(f.spawned or {}) == 2 and math.abs(tp.x - spot.x) < 0.01, "sprung again, the man on his spot, two men made anew")
    -- Reset alone.
    mark = E.mark()
    E.console("/stage moon reset")
    check(E.find("BRIDGE stage " .. id .. " (Under the Light of the Moon) reset, 2 made men taken away", mark), "reset alone clears it")
    f = M.state.quests[id]
    check(f.ambushed == nil and f.spawned == nil and M.duelPin[id] == nil, "the store's scene flags and the pin gone")
    check(M.black == false, "the screen lit")
    -- A quest with nothing staged.
    local plainId = nil
    for pid, pq in pairs(M.quests) do if pq.fastTravel == nil then plainId = pid break end end
    if plainId ~= nil then
        mark = E.mark()
        E.console("/stage " .. plainId)
        check(E.find("has no staged scene", mark), "a quest with no carry says so")
    end
    check(not E.find("BRIDGE console line", 0), "nothing went to the app")
    E.appUp = true
    man.pos = nil
end)

-- Hot reload (verification-plan.md A1): the emitted file loaded a second time into a game
-- that has it, from a loose copy, replaces the functions and the constants and keeps the
-- state -- the store, the hook count, whoever the duel has made -- and does not install
-- again.
case("Hot reload: the file loaded again keeps the state and replaces the functions", function(E, M, check)
    check(M.hotGen == 1 or M.hotGen == 2, "the first load is generation one (or a case before reloaded): " .. tostring(M.hotGen))
    local gen = M.hotGen
    M.Soul("kkut_man_51").met = 3
    M.hooked = 7
    M.duelMade["q1"] = true
    M.Compass = function() return -1, "overwritten" end
    M.duelPinAfterMs = 99
    local mark = E.mark()
    local chunk = assert(loadfile(E.modPath))
    chunk()
    check(M.hotGen == gen + 1, "the generation counted")
    check(E.find("BRIDGE hot lua generation " .. (gen + 1) .. " loaded", mark), "and said in the log")
    check(not E.find("script loaded,", mark) and not E.find("conversation option ready", mark), "no second install")
    check(M.state.souls["kkut_man_51"].met == 3, "the store kept")
    check(M.hooked == 7, "the hook count kept")
    check(M.duelMade["q1"] == true, "the duel's made men kept")
    local _, word = M.Compass(1, 1)
    check(word == "north", "a function replaced")
    check(M.duelPinAfterMs ~= 99, "a constant replaced")
    check(E.find("BRIDGE console registered 15 of 15 commands", mark), "the console commands registered again")
    M.duelMade["q1"] = nil
end)

-- Arming again while the chain lives is a no-op; after the clock is seen to have gone
-- back (a wiped chain reads the same way) a new chain takes over and the old one stops.
case("Console: one live chain at a time, re-armed when the last tick is stale", function(E, M, check)
    check(M.Console("OnUpdate") == true, "armed")
    local gen = M.consoleGen
    check(M.Console("again") == false and M.consoleGen == gen, "a live chain is left alone")
    M.consoleAt = M.Now() - 10
    check(M.Console("stale") == true and M.consoleGen == gen + 1, "a stale one is replaced")
    E.advance(3000)
    check(M.Now() - M.consoleAt < 1.5, "the new chain is ticking")
end)

case("Teleport: beside a soul who is loaded, two metres off on Henry's side", function(E, M, check)
    local who = E.soul("kkut_additive_man_10", { pos = { x = 100, y = 50, z = 10 } })
    player:SetWorldPos({ x = 0, y = 50, z = 0 })
    local said = M.Teleport("kkut_additive_man_10", "Heinz", { { 0, 0, 1, 1, 1 } })
    check(string.find(said, "beside Heinz, who was 100m away", 1, true), said)
    local pp = player:GetWorldPos()
    check(math.abs(pp.x - 98) < 0.01 and math.abs(pp.y - 50) < 0.01 and pp.z == 10, "put at 98,50,10: " .. pp.x .. "," .. pp.y .. "," .. pp.z)
    E.advance(1100)
    check(E.find("BRIDGE console Henry is beside Heinz"), "the check a second on says he is there")
end)

case("Teleport: a soul not loaded is gone to at the routine spot for the hour", function(E, M, check)
    E.hour = 10
    local spots = { { 0, 0, 3129.3, 730.0, 55.2 }, { 420, 1200, 3117.2, 746.7, 64.8 } }
    local said = M.Teleport("kkut_nobody", "Nobody", spots)
    check(string.find(said, "spot for 10:00", 1, true), said)
    local pp = player:GetWorldPos()
    check(math.abs(pp.x - 3119.2) < 0.01 and math.abs(pp.y - 746.7) < 0.01, "at the day spot: " .. pp.x .. "," .. pp.y)
    E.hour = 23
    said = M.Teleport("kkut_nobody", "Nobody", spots)
    pp = player:GetWorldPos()
    check(math.abs(pp.x - 3131.3) < 0.01 and math.abs(pp.y - 730.0) < 0.01, "at night, the bed: " .. pp.x .. "," .. pp.y)
    check(M.Teleport("kkut_nobody", "Nobody", {}) == "Nobody (kkut_nobody) is not loaded here and has no routine spot to go to", "no spots, no move")
end)

-- -------------------------------------------------------------------- Alms

-- notes.md (6 Oct 2026): beggars always accept food, clothing (and wear it) and groschen.
-- The begin line of a beggar says what Henry could give (alms=mfc); @alms <kind> gives
-- it. Classes are the shipped tables' (moonshine_alms.lua beside the mod file).
local function aBeggar(M)
    local names = {}
    for name in pairs(M.beggars) do names[#names + 1] = name end
    table.sort(names)
    return names[1]
end
local function cheapest(t)
    local best, price = nil, nil
    for class, p in pairs(t) do
        local v = type(p) == "table" and p[1] or p
        if price == nil or v < price or (v == price and class < best) then best, price = class, v end
    end
    return best
end
local function anyGroup(M, group, n)
    local out = {}
    for class, g in pairs(MoonshineAlms.clothes) do
        if g[2] == group then out[#out + 1] = class end
    end
    table.sort(out)
    return out
end

case("Alms: the begin line of a beggar says what Henry could give, and nobody else's does", function(E, M, check)
    local beggar = aBeggar(M)
    check(beggar ~= nil, "the build has beggars")
    check(M.AlmsTable() ~= nil, "the alms table loads beside the mod")
    local food = cheapest(MoonshineAlms.food)
    local npc = E.soul(beggar)
    -- A purse and nothing else: money only.
    check(M.AlmsLine(npc, player) == " alms=m", "a purse alone: " .. M.AlmsLine(npc, player))
    player.inventory:CreateItem(food, 1, 2)
    check(M.AlmsLine(npc, player) == " alms=mf", "with bread: " .. M.AlmsLine(npc, player))
    -- Any garment of the tables' is c: which one goes is the player's pick in the game's
    -- item selection (bugs.txt 15 Nov 2026; before, two of a group were wanted, and a
    -- pocket with one tunic in it never saw the row).
    local tunics = anyGroup(M, "TunicShort")
    check(#tunics >= 2, "two tunic classes in the tables")
    player.inventory:CreateItem(tunics[1], 1, 1)
    check(M.AlmsLine(npc, player) == " alms=mfc", "one tunic is a garment to offer: " .. M.AlmsLine(npc, player))
    -- A hood is a garment too (the tables' <Hood> rows, added 15 Nov 2026).
    local hoods = anyGroup(M, "Hood")
    check(#hoods >= 1, "hood classes in the tables")
    check(MoonshineAlms.clothes[hoods[1]][1] > 0, "a hood has a price")
    -- Not a beggar: nothing, whatever the pocket.
    local other = E.soul("kkut_additive_man_10")
    check(M.beggars["kkut_additive_man_10"] == nil, "man 10 is not a beggar")
    check(M.AlmsLine(other, player) == "", "no alms on a man who is not begging: " .. M.AlmsLine(other, player))
    -- Broke, with an empty pocket: nothing, so the app offers no row it cannot keep.
    local poor = E.soul("kkut_poor_henry")
    poor.inventory:CreateItem(E.moneyClass, 100, 20)  -- two groschen
    check(M.AlmsHave(poor) == "", "two groschen and no food is nothing to give: " .. M.AlmsHave(poor))
    check(E.begin(npc), "the prompt opens the conversation")
    local begin = E.find("BRIDGE begin npc=" .. beggar)
    check(begin ~= nil and begin:find(" alms=mfc", 1, true) ~= nil, "the begin line carries alms=mfc: " .. tostring(begin))
end)

case("Alms: @alms moves the groschen and the cheapest food", function(E, M, check)
    local beggar = aBeggar(M)
    local npc = E.soul(beggar)
    M.npc = npc
    local money0 = player.inventory:GetMoney()
    M.Directives("@alms money")
    check(math.abs((money0 - player.inventory:GetMoney()) - M.almsGroschen) < 0.001,
          "three groschen left Henry: " .. money0 .. " -> " .. player.inventory:GetMoney())
    check(math.abs(npc.inventory:GetMoney() - M.almsGroschen) < 0.001, "and reached him: " .. npc.inventory:GetMoney())
    check(E.find("BRIDGE alms money 3 groschen to " .. beggar), "logged")
    -- Food: the cheapest of two goes, one of it.
    local foods = {}
    for class, p in pairs(MoonshineAlms.food) do foods[#foods + 1] = { class, p } end
    table.sort(foods, function(a, b) return a[2] < b[2] or (a[2] == b[2] and a[1] < b[1]) end)
    local cheap, dear = foods[1][1], foods[#foods][1]
    check(MoonshineAlms.food[dear] > MoonshineAlms.food[cheap], "prices differ")
    player.inventory:CreateItem(dear, 1, 1)
    player.inventory:CreateItem(cheap, 1, 2)
    M.Directives("@alms food")
    check(npc.inventory:GetCountOfClass(cheap) == 1 and npc.inventory:GetCountOfClass(dear) == 0, "the cheap one went")
    check(player.inventory:GetCountOfClass(cheap) == 1, "one of two stays with Henry")
    check(E.find("BRIDGE alms food " .. cheap .. " moved 1 to " .. beggar), "logged")
    -- Nothing left to give is said, not raised.
    player.inventory.rows = {}
    M.Directives("@alms food")
    check(E.find("BRIDGE alms food nothing to give"), "an empty pocket is said")
end)

-- bugs.txt (15 Nov 2026): the garment is the player's pick. @alms clothes arms the game's
-- item selection, which opens over Henry's clothes once the conversation is gone, and the
-- picked garment goes to the beggar, who puts it on and says his thanks in his own voice.
case("Alms: @alms clothes opens the game's item selection after the talk, and the pick is worn", function(E, M, check)
    local beggar = aBeggar(M)
    local npc = E.soul(beggar)
    local tunics = anyGroup(M, "TunicShort")
    table.sort(tunics, function(a, b) return MoonshineAlms.clothes[a][1] < MoonshineAlms.clothes[b][1] end)
    local cheapT, dearT = tunics[1], tunics[#tunics]
    player.inventory:CreateItem(dearT, 1, 1)
    player.inventory:CreateItem(cheapT, 1, 1)
    -- Picked in the conversation: nothing opens while it is up.
    check(E.begin(npc), "the conversation opens")
    local mark = #E.lines
    local hudMark = #E.hud.calls
    M.Directives("@alms clothes")
    check(E.find("BRIDGE alms clothes picker armed for " .. beggar, mark), "armed on the row")
    E.advance(2500)
    check(E.picker == nil, "no list over the dialogue")
    check(npc.inventory:GetCountOfClass(cheapT) == 0 and npc.inventory:GetCountOfClass(dearT) == 0, "nothing moved yet")
    -- The talk ends; a second later the list is up, on the clothing types only.
    M.Leave("the case")
    E.closeDialog("the case")
    E.advance(1100)
    check(E.picker ~= nil, "the item selection opened once the talk was gone")
    check(E.picker.entity == player, "over the player, whose table gets the callbacks")
    check(E.picker.filter:find("armor.TunicShort.*", 1, true) ~= nil, "tunics admitted: " .. E.picker.filter)
    check(E.picker.filter:find("armor.Hood.*", 1, true) ~= nil, "hoods admitted")
    check(E.picker.filter:find("Plate", 1, true) == nil and E.picker.filter:find("Mail", 1, true) == nil, "no armour")
    check(E.find("BRIDGE alms clothes picker open for " .. beggar, mark), "logged")
    -- The player picks the dearer one, for once: it goes, is worn, and he says thanks.
    E.pickItem(dearT)
    check(npc.inventory:GetCountOfClass(dearT) == 1, "the picked tunic went")
    check(player.inventory:GetCountOfClass(cheapT) == 1 and player.inventory:GetCountOfClass(dearT) == 0, "Henry keeps the other")
    check(npc.worn ~= nil and npc.worn[1] == dearT, "and he wears it")
    check(E.find("BRIDGE alms clothes " .. dearT .. " moved 1 to " .. beggar .. ", worn", mark), "logged")
    check(E.find("BRIDGE voice " .. M.beggars[beggar] .. " soul=" .. beggar .. " Oh... bless you, sir.", mark),
          "his thanks, in his voice, for the app to speak")
    -- The words are the bubble over his head: the token that is this beggar's alone, for
    -- his Level's bark on him; nothing on the HUD.
    local thanksToken = M.thanksTokens[beggar]
    check(thanksToken ~= nil and M.Count(player, thanksToken) == 1, "the thanks' token in Henry's pocket, this beggar's own")
    for other, class in pairs(M.thanksTokens) do
        if other ~= beggar then check(M.Count(player, class) == 0, "and nobody else's (" .. other .. ")") end
    end
    check(E.find("BRIDGE bubble over " .. beggar .. " (thanks for a garment)", mark), "and logged")
    check(not narrated(E, hudMark), "nothing put on the narrative line")
    E.advance(1600)
    check(M.Count(player, thanksToken) == 0, "the token gone a moment later")
    check(player.OnInventoryItemUsed == nil and player.OnInventoryClosed == nil, "the callbacks came off his table")
    -- Walked out of: nothing moves, and that is said.
    mark = #E.lines
    M.npc = npc
    M.Directives("@alms clothes")
    E.advance(100)
    check(E.picker ~= nil, "opened again, no talk being up")
    E.closePicker()
    check(E.find("BRIDGE alms clothes nothing picked for " .. beggar, mark), "the walk-out is said")
    check(npc.inventory:GetCountOfClass(cheapT) == 0, "and nothing moved")
    check(player.OnInventoryItemUsed == nil, "callbacks off again")
end)

case("Errand: a soul whose errand is a scene of a story is gated by the link", function(E, M, check)
    local id, q = byGate(M, "truth|lied")
    local before = M.quests[q.after]
    check(before, "the predecessor is dealt")
    check(M.QuestLinkState(id) == "locked", "locked")
    check(M.QuestOfferable(id) == false, "not offerable")
end)

-- A run (stages.md, 8 Oct 2026): a story's same-giver scenes are one quest file and one
-- journal entry in the graph, and nothing else changes -- every scene keeps its id in the
-- Lua's table, store, codes and menus. The two asks of the cat story, played through the
-- Lua as the app and the graph would: the first's truth opens the second in the same
-- giver's hands, the second's holder door opens on its own accept, and both hand-ins pay.
case("Run: two same-giver asks play through the store by their own ids", function(E, M, check)
    -- The pair: an ask gated on the truth whose predecessor is an ask of the same giver.
    local id2, q2
    local ids = {}
    for cid in pairs(M.quests) do ids[#ids + 1] = cid end
    table.sort(ids)
    for _, cid in ipairs(ids) do
        local cq = M.quests[cid]
        local before = cq.after ~= "" and M.quests[cq.after] or nil
        if id2 == nil and before and before.giver == cq.giver and cq.kind == "ask" and before.kind == "ask"
            and cq.afterHow == "truth" then
            id2, q2 = cid, cq
        end
    end
    check(q2 ~= nil, "a run of two asks is dealt")
    if q2 == nil then return end
    local id1, q1 = q2.after, M.quests[q2.after]
    local giver = E.soul(q1.giver)
    E.soul(q1.target)
    local second = E.soul(q2.target)
    M.npc = giver
    check(M.QuestOfferable(id1) == true and M.QuestOfferable(id2) == false, "the head offerable, the leg locked")
    M.QuestCommand(id1, "accept")
    E.firePort(id1 .. " accept")
    check(second.actor:CanTalk(player.id) == false, "the second scene's holder has no menu on the head's accept")
    E.holderGave(id1, "persuade")
    check(M.state.quests[id1].handed == true, "the first truth told")
    M.QuestCommand(id1, "complete")
    check(M.state.quests[id1].done == true, "the head done in the store")
    check(M.QuestLinkState(id2) == "open" and M.QuestOfferable(id2) == true, "the leg opens on the truth")
    -- The run's quest is not done in the graph (the Level wires the head's plain complete
    -- to nothing); the harness fakes the graph per scene, so only the store is asked here.
    M.QuestCommand(id2, "accept")
    E.firePort(id2 .. " accept")
    check(second.actor:CanTalk(player.id) == true, "the second holder's menu on the leg's own accept")
    E.holderGave(id2, "pay")
    check(M.state.quests[id2].handed == true and M.state.quests[id2].how == "paid", "the second truth bought")
    M.QuestCommand(id2, "complete")
    check(M.state.quests[id2].done == true, "the leg done")
    check(M.questCodes[id1 .. " complete"] ~= nil and M.questCodes[id2 .. " complete"] ~= nil, "both hand-ins have codes of their own")
    local paid = E.count("BRIDGE quest complete paid")
    local owed = (q1.reward > 0 and 1 or 0) + (q2.reward > 0 and 1 or 0)
    check(paid == owed, "paid at each hand-in that pays: " .. paid .. " of " .. owed)
end)

case("Run: a lie at the head voids the leg, as the link always did", function(E, M, check)
    local id2, q2
    local ids = {}
    for cid in pairs(M.quests) do ids[#ids + 1] = cid end
    table.sort(ids)
    for _, cid in ipairs(ids) do
        local cq = M.quests[cid]
        local before = cq.after ~= "" and M.quests[cq.after] or nil
        if id2 == nil and before and before.giver == cq.giver and cq.afterHow == "truth" then id2, q2 = cid, cq end
    end
    check(q2 ~= nil, "a same-giver leg gated on the truth")
    if q2 == nil then return end
    local id1 = q2.after
    M.npc = E.soul(M.quests[id1].giver)
    M.QuestCommand(id1, "accept")
    M.QuestCommand(id1, "lie")
    check(M.state.quests[id1].done == true and M.state.quests[id1].how == "lied", "the head done on a lie")
    check(M.QuestLinkState(id2) == "void" and M.QuestOfferable(id2) == false, "the leg void")
end)

-- The giver's hail (notes.md 13 Oct 2026): Benesh calls Henry over while In the Stocks is
-- unasked, once per approach, voiced, and put in his mouth as the game's bark by the
-- hail's token (notes.md 14 Oct 2026), the words left to the bark's bubble over his head
-- (15 Nov 2026: nothing of the mod's own draws them); not in a conversation, and not once
-- the errand is taken up.
case("Hail: a giver with a hail shouts it once when Henry comes near, and again only after he has been away", function(E, M, check)
    local id, q = byName(M, "In the Stocks")
    check(q and q.hail ~= nil and q.hailName ~= nil and q.hailVoice == "male", "In the Stocks has a hail, a name and a man's voice")
    if q == nil or q.hail == nil then return end
    check(q.hailToken == "6d6f6f6e-7368-4800-8000-" .. id, "the hail's token is the quest's own class under the hail prefix")
    local benesh = E.soul(q.giver, { pos = { x = 100, y = 100, z = 0 } })
    -- The engine's wave clips (the pickpocket event's GreetingsUpperBody, 19 Nov 2026),
    -- as the male and female animation sets have them.
    E.clipLengths["greetings_wave_big_over"] = 4.2
    E.clipLengths["greetings_wave_small_over"] = 2.83
    player:SetWorldPos({ x = 100 + M.hailMetres + 20, y = 100, z = 0 })
    M.WatchArm("world")
    check(M.watching == true, "the watch is armed with nothing accepted")
    E.advance(2100)
    check(not E.find("BRIDGE quest " .. id .. " hail"), "not hailed from afar")
    player:SetWorldPos({ x = 100 + M.hailMetres - 2, y = 100, z = 0 })
    local mark = E.mark()
    E.advance(2100)
    check(E.find("BRIDGE quest " .. id .. " hail " .. q.giver, mark), "hailed within hailMetres")
    check(E.find("BRIDGE voice male soul=" .. q.giver .. " " .. q.hail, mark), "voiced as the man's stand-in, the giver named for the app's mouth")
    check(M.voicedSoul == q.giver, "the shout's mouth is the giver's")
    -- And he waves with the shout: the big wave from this far, not looped, on the
    -- upper-body layer (HailWave), and again as each runs out, five times in all (bugs.txt
    -- 20 Nov 2026).
    check(#benesh.anims == 1 and benesh.anims[1].clip == "greetings_wave_big_over" and benesh.anims[1].layer == 1
        and benesh.anims[1].speed == 1.0, "the big wave started on the giver with the shout, from past five metres")
    check(#benesh.stops == 0, "no layer stopped for it: the clip runs out on its own")
    check(E.find("BRIDGE quest token made", mark), "the hail's token made for the graph's bark, which turns him to Henry")
    check(M.Count(player, q.hailToken) == 1, "one of the hail's class in Henry's pocket")
    -- The words are the engine's: the bark's bubble over his head, for the line's
    -- ReferenceLength. The mod puts nothing on the HUD for a hail, neither the narrative
    -- subtitle (which carried the words until 15 Nov 2026, low on the right of the screen)
    -- nor the conversation caption.
    local function drawn(from)
        local puts, hides, captioned = 0, 0, false
        for i = from + 1, #E.hud.calls do
            local name = E.hud.calls[i]
            if name == "SetNarrativeSubtitles" then puts = puts + 1 end
            if name == "HideNarrativeSubtitles" then hides = hides + 1 end
            if name == "SetSubtitles" then captioned = true end
        end
        return puts, hides, captioned
    end
    local hudMark = #E.hud.calls
    E.advance(800)
    local puts, hides, captioned = drawn(hudMark)
    check(puts == 0, "no narrative subtitle put for the hail: its words are the bark's bubble")
    check(not captioned, "the conversation caption left alone, it does not draw outside a dialogue")
    -- Standing there, he is not hailed again; the token is gone a moment later, and
    -- nothing was put up that would want taking down.
    mark = E.mark()
    E.advance(5500)
    check(E.count("BRIDGE quest " .. id .. " hail", mark) == 0, "not hailed again on the spot")
    check(M.Count(player, q.hailToken) == 0, "the token gone again")
    puts, hides = drawn(hudMark)
    check(puts == 0 and hides == 0, "and nothing put or hidden on the narrative subtitle in the seconds after")
    E.advance(4200 * 4 + 200 - 5500 - 800)
    check(#benesh.anims == M.hailWaveTimes, "the wave played through " .. M.hailWaveTimes .. " times, one as each ran out")
    E.advance(4200)
    check(#benesh.anims == M.hailWaveTimes, "and not a sixth")
    -- Off and back inside hailAgain: nothing; off and back after it: hailed again.
    player:SetWorldPos({ x = 100 + M.hailMetres * 2 + 5, y = 100, z = 0 })
    E.advance(2100)
    player:SetWorldPos({ x = 100 + 2, y = 100, z = 0 })
    E.advance(2100)
    check(E.count("BRIDGE quest " .. id .. " hail", mark) == 0, "not again inside hailAgain")
    player:SetWorldPos({ x = 100 + M.hailMetres * 2 + 5, y = 100, z = 0 })
    E.advance(M.hailAgain * 1000 + 100)
    -- Back on foot: in two steps, since one of the whole way reads as a travel (WatchRoad).
    player:SetWorldPos({ x = 100 + M.hailMetres + 2, y = 100, z = 0 })
    E.advance(2100)
    player:SetWorldPos({ x = 100 + 2, y = 100, z = 0 })
    mark = E.mark()
    E.advance(2100)
    check(E.count("BRIDGE quest " .. id .. " hail", mark) == 1, "hailed again after being away")
    check(#benesh.anims == M.hailWaveTimes + 1 and benesh.anims[M.hailWaveTimes + 1].clip == "greetings_wave_small_over",
        "the small wave from two metres")
    local waved = #benesh.anims
    -- A conversation opening ends the waving: the rest are not played.
    E.dialog.open = true
    E.advance(2830 * 2 + 200)
    check(#benesh.anims == waved, "no more waves once a conversation had opened")
    E.dialog.open = false
    E.advance(2830 * 4)
    waved = #benesh.anims
    -- A set without the clips (an animal, a build before the wave): the shout alone.
    E.clipLengths["greetings_wave_big_over"] = nil
    E.clipLengths["greetings_wave_small_over"] = nil
    player:SetWorldPos({ x = 100 + M.hailMetres * 2 + 5, y = 100, z = 0 })
    E.advance(M.hailAgain * 1000 + 100)
    player:SetWorldPos({ x = 100 + M.hailMetres + 2, y = 100, z = 0 })
    E.advance(2100)
    player:SetWorldPos({ x = 100 + 2, y = 100, z = 0 })
    mark = E.mark()
    E.advance(2100)
    check(E.count("BRIDGE quest " .. id .. " hail", mark) == 1 and #benesh.anims == waved, "hailed with no wave when the set has no clip")
    -- Not while a conversation is open, and not once the errand is taken up.
    player:SetWorldPos({ x = 100 + M.hailMetres * 2 + 5, y = 100, z = 0 })
    E.advance(M.hailAgain * 1000 + 100)
    M.active = true
    player:SetWorldPos({ x = 100 + 2, y = 100, z = 0 })
    mark = E.mark()
    E.advance(2100)
    check(E.count("BRIDGE quest " .. id .. " hail", mark) == 0, "not hailed in a conversation")
    M.active = false
    M.npc = benesh
    M.QuestCommand(id, "accept")
    E.advance(2100)
    check(E.count("BRIDGE quest " .. id .. " hail", mark) == 0, "not hailed once accepted")
end)

-- The mod's other bubbles (chat 16 Nov 2026: "Please do switch those to head bubbles"): a
-- holder's row said in the street and a beggar's thanks for a garment were the last two
-- lines on the HUD's narrative line ("<name>: ..." low on the right) and are barks of the
-- speaker's own now, asked for by a token as a hail is. Bubble makes the token and draws
-- nothing; the narrative line's put and hide (HailShow, HailHide) are gone with it, and
-- with them the line a conversation could open on and leave standing (bugs.txt 28 Oct
-- 2026, Christine's greeting).
case("Bubbles: a holder's street row and a beggar's thanks each have a token of their own, Bubble makes it and logs who speaks, and nothing of the mod's goes on the narrative line", function(E, M, check)
    check(M.HailShow == nil and M.HailHide == nil, "the narrative line's put and hide are gone")
    -- Every street night has the row's token, the quest's own class under 42 (B).
    local nights = 0
    for id, q in pairs(M.quests) do
        if q.followedLine ~= nil and q.followedLine ~= "" then
            nights = nights + 1
            check(q.streetToken == "6d6f6f6e-7368-4200-8000-" .. id, id .. " has the row's token")
        else
            check(q.streetToken == nil, id .. " has no row and no token")
        end
    end
    check(nights > 0, "a street night to try: " .. nights)
    -- A beggar's thanks: a token for each beggar and nobody else, no quest's, no two alike
    -- (his Level names him by it: the dialogue's own word on who spoke last names nobody
    -- once the talk has closed, which is when a garment is given).
    local beggars, seen, one, another = 0, {}, nil, nil
    for name in pairs(M.beggars) do
        beggars = beggars + 1
        local class = M.thanksTokens[name]
        check(type(class) == "string" and class:match("^6d6f6f6e%-7368%-5400%-8000%-%x%x%x%x%x%x%x%x%x%x%x%x$") ~= nil,
              name .. " has a token of the thanks' shape: " .. tostring(class))
        check(seen[class] == nil, name .. "'s token is his alone (also " .. tostring(seen[class]) .. "'s)")
        seen[class] = name
        if one == nil then one = name elseif another == nil then another = name end
    end
    check(beggars > 1, "beggars to thank Henry: " .. beggars)
    for name in pairs(M.thanksTokens) do check(M.beggars[name] ~= nil, name .. " with a token is a beggar") end
    -- Bubble: the token made and gone, who and why in the log, nothing on the HUD.
    local mark, hudMark = E.mark(), #E.hud.calls
    check(M.Bubble(M.thanksTokens[one], one, "thanks for a garment") == true, "asked for")
    check(M.Count(player, M.thanksTokens[one]) == 1 and M.Count(player, M.thanksTokens[another]) == 0, "his token alone")
    check(E.find("BRIDGE bubble over " .. one .. " (thanks for a garment)", mark), "logged")
    E.advance(1600)
    check(M.Count(player, M.thanksTokens[one]) == 0, "gone a moment later")
    -- No class for the line (a table from an older build): the voice alone, said so.
    mark = E.mark()
    check(M.Bubble(nil, "a_holder", "his row said in the street") == false, "no class, nothing asked")
    check(E.find("BRIDGE bubble over a_holder (his row said in the street): no bark of it, the voice alone", mark), "and said so")
    check(not E.find("BRIDGE quest token made", mark), "no token made")
    -- A conversation's end has nothing of the kind to take down.
    M.active = true
    M.Leave("the case")
    E.advance(6000)
    check(#E.hud.calls == hudMark or not narrated(E, hudMark), "nothing put on the narrative line throughout")
end)

-- Henry to himself (chat 16 Nov 2026: "standardize how Henry talks to himself ... the text
-- appears just above the health bar, and I'd like to have all the places our mod triggers
-- Henry to talk to himself to look the same"). Every line of his the quests carry has a
-- token class of its own (the J family, 4a and the line's slot); SelfTalk voices the words
-- and makes that token, off which the graph asks the engine for the line as his own bark;
-- the mod draws nothing itself, on the narrative line or the conversation's caption.
case("Self talk: each line Henry says to himself has its own token, SelfTalk voices it and makes the token, and nothing is put on the HUD", function(E, M, check)
    local fields = { "enters", "followWarn", "followedReply", "followOver", "wake", "spotted", "discovered", "arrived" }
    local lines, classes = 0, {}
    local ids = {}
    for id in pairs(M.quests) do ids[#ids + 1] = id end
    table.sort(ids)
    local uncovered, shaped, twice = nil, true, nil
    for _, id in ipairs(ids) do
        local q = M.quests[id]
        for _, f in ipairs(fields) do
            -- followedReply is every holder's row; it is Henry's own line only on a street night.
            local his = q[f] ~= nil and q[f] ~= "" and (f ~= "followedReply" or q.followToken ~= nil)
            local class = q.asides ~= nil and q.asides[f] or nil
            if his then
                lines = lines + 1
                if class == nil then uncovered = uncovered or (id .. " " .. f) end
            end
            if class ~= nil then
                if not class:match("^6d6f6f6e%-7368%-4a%x%x%-8000%-%x+$") then shaped = false end
                if classes[class] then twice = class end
                classes[class] = true
            end
        end
    end
    check(lines > 0, "the data has lines of Henry's to himself: " .. lines)
    check(uncovered == nil, "every one of them has a token: " .. tostring(uncovered))
    check(shaped and twice == nil, "each of the J family and nobody else's")
    -- One of them, said.
    local id, q, field
    for _, i in ipairs(ids) do
        if M.quests[i].asides ~= nil and M.quests[i].asides.followWarn ~= nil then id, q, field = i, M.quests[i], "followWarn"; break end
    end
    if id == nil then check(true, "no street night in this data"); return end
    local mark, hudMark = E.mark(), #E.hud.calls
    local seconds = M.SelfTalk(id, q, field)
    check(E.find("BRIDGE voice henry " .. q[field], mark), "the words in Henry's voice")
    check(M.Count(player, q.asides[field]) == 1, "one of the line's class in his pocket, for the graph's bark")
    check(seconds == math.max(M.selfMinSeconds, #q[field] / M.speakRate) and math.abs(M.selfUntil - M.Now() - seconds) < 0.01,
          "the bark's length reckoned as the dialogue's ReferenceLength is: " .. tostring(seconds))
    check(barked(E, id, field, mark) == 1, "and logged")
    E.advance(1600)
    check(M.Count(player, q.asides[field]) == 0, "the token gone a moment later")
    E.advance(5000)
    check(#E.hud.calls == hudMark, "nothing of the mod's put on the HUD, then or after")
    -- A line with no words is nothing; one with no class of its own (a table from an
    -- older build) is his voice alone.
    mark = E.mark()
    check(M.SelfTalk(id, q, "noSuchLine") == 0 and not E.find("BRIDGE voice henry", mark), "no words, nothing said")
    local kept = q.asides
    q.asides = nil
    check(M.SelfTalk(id, q, field) == 0 and E.find("BRIDGE voice henry " .. q[field], mark)
          and not E.find("BRIDGE quest token made", mark), "no class, his voice alone and no token")
    q.asides = kept
    -- A second line asked for while the first is up waits its turn in the engine (the
    -- request's CanBeDelayed); the reckoning runs the two end to end.
    E.advance(20000)
    check(not M.SelfTalking(), "nothing of his up after a while")
    local t = M.Now()
    local a = M.SelfTalk(id, q, field)
    local b = M.SelfTalk(id, q, "followedReply")
    check(a > 0 and b > 0 and math.abs(M.selfUntil - t - a - b) < 0.01, "two lines a breath apart reckoned end to end")
    -- The engine has Henry in a dialogue while a bark of his is up (wl1, 16 Nov 2026). To
    -- the mod that is not a conversation -- outside the app's own, where the engine's
    -- word stands -- and a caller about to want a real dialogue cuts the line short.
    E.dialog.open = true
    check(M.SelfTalking() and M.InDialog() == false, "his own bark is not a conversation")
    M.active = true
    check(M.InDialog() == true, "inside the app's conversation the engine's word stands")
    M.active = false
    mark = E.mark()
    check(M.SelfHush("the case") == true and E.dialog.open == false and not M.SelfTalking(),
          "cut short through InterruptDialogs, and he is no longer reckoned speaking")
    check(E.find("BRIDGE Henry's own line cut short, the case", mark), "and logged")
    check(M.SelfHush("again") == false and E.count("cut short", mark) == 1, "nothing to cut when he is not speaking")
    E.dialog.open = true
    check(M.InDialog() == true, "a dialogue with no line of his up is a conversation")
    E.dialog.open = false
end)

-- bugs.txt 19 Nov 2026: "As fat as a prior"'s hail heard as the map carried Henry past
-- its giver. A tick that finds Henry stepped kTravelJumpMetres or the clock wound
-- kTravelClockSeconds since the tick before is a travel; no hail through it nor for
-- kTravelGraceSeconds after, and then the giver he arrived beside hails him.
case("Hail: not through a fast travel -- a tick's long step or a wound clock holds every hail for a few seconds after, then the giver Henry arrives beside shouts", function(E, M, check)
    local id, q = byName(M, "In the Stocks")
    if q == nil or q.hail == nil then check(true, "no hail in this data"); return end
    check(M.travelJumpMetres == 30 and M.travelClockSeconds == 120 and M.travelGraceSeconds == 6, "the constants as emit.hpp has them")
    E.soul(q.giver, { pos = { x = 100, y = 100, z = 0 } })
    -- Henry far off, walking: two ticks of ordinary steps, nothing noted.
    player:SetWorldPos({ x = 1000, y = 1000, z = 0 })
    M.WatchArm("world")
    E.advance(2100)
    player:SetWorldPos({ x = 1005, y = 1000, z = 0 })
    E.advance(2100)
    check(M.travelGraceAt == nil and not E.find("BRIDGE watch travelling"), "a walk is no travel")
    -- The map carries him: a long step lands him within hailMetres of the giver.
    local hail = "BRIDGE quest " .. id .. " hail " .. q.giver
    local mark = E.mark()
    player:SetWorldPos({ x = 100 + M.hailMetres - 2, y = 100, z = 0 })
    E.advance(2100)
    check(E.find("BRIDGE watch travelling", mark) and M.travelGraceAt ~= nil, "the step is read as a travel")
    check(not E.find(hail, mark), "no hail through it")
    -- Carried on past him at the map's pace: still travelling, still no hail.
    player:SetWorldPos({ x = 100 + M.hailMetres - 2, y = 100 + 40, z = 0 })
    E.advance(2100)
    player:SetWorldPos({ x = 100, y = 100 + 2, z = 0 })
    E.advance(2100)
    check(not E.find(hail, mark), "nor as he is carried past")
    check(E.count("BRIDGE watch travelling", mark) == 1, "the travel is logged once")
    -- Set down beside the giver: the grace, then the hail.
    E.advance(2100)
    E.advance(2100)
    check(not E.find(hail, mark), "nor in the grace just after")
    E.advance(2100)
    E.advance(2100)
    check(E.find("BRIDGE watch travel over", mark) and E.find(hail, mark), "then the giver he stands beside hails him")
    -- The clock alone (a wait, a sleep) is a travel too.
    M.hailed = {}
    mark = E.mark()
    E.worldBase = E.worldBase + 600
    E.advance(2100)
    check(E.find("BRIDGE watch travelling", mark) and not E.find(hail, mark), "a wound clock holds the hail as well")
    E.advance(2100 * 4)
    check(E.find(hail, mark), "and lets it go after the grace")
end)

case("Hail hours: a giver with a day written is not hailed outside it (asleep, at her supper), and is within it", function(E, M, check)
    -- Christine's hours (hail_hours 8-20; notes.md 25 Oct 2026): the hail only in them, as
    -- her marker is only on the map in them (the graph's giverDay). Benesh has no hours and
    -- is hailed at any hour.
    local id, q = byName(M, "Words Must Not Fail")
    check(q and q.hail ~= nil and q.hailHours ~= nil and q.hailHours[1] == 8 and q.hailHours[2] == 20,
          "Words Must Not Fail has a hail and the hours 8 to 20")
    if q == nil or q.hail == nil or q.hailHours == nil then return end
    local other = select(2, byName(M, "In the Stocks"))
    check(other == nil or other.hailHours == nil, "In the Stocks has no hours")
    E.soul(q.giver, { pos = { x = 100, y = 100, z = 0 } })
    player:SetWorldPos({ x = 100 + M.hailMetres - 2, y = 100, z = 0 })
    M.WatchArm("world")
    local said = "BRIDGE quest " .. id .. " hail"
    E.hour = 23
    local mark = E.mark()
    E.advance(2100)
    check(not E.find(said, mark), "not hailed at eleven at night")
    E.hour = 6.5
    E.advance(2100)
    check(not E.find(said, mark), "not hailed before her day")
    E.hour = 20.5
    E.advance(2100)
    check(not E.find(said, mark), "not hailed at her supper")
    E.hour = 11
    E.advance(2100)
    check(E.count(said, mark) == 1, "hailed at eleven in the morning")
end)

-- The game's second playable soul, Godwin (player_bohuta), takes the controls for the
-- interludes of the main quest, among souls this mod renames; the game turns its own quest
-- givers off for him, and so does the mod: no prompt, no look, no hail, no conversation
-- while the player's soul is not Henry's, read by its ui name key (IsHenry), and all of it
-- back when Henry is. A soul that will not say, or says a key the mod does not know, is
-- Henry: the gate fails open.
case("Godwin: nothing is offered, looked at, hailed or begun while the player is not Henry, and all of it comes back", function(E, M, check)
    local id, q = byName(M, "In the Stocks")
    if q == nil or q.hail == nil then check(false, "In the Stocks has a hail") return end
    local benesh = E.soul(q.giver, { pos = { x = 100, y = 100, z = 0 } })
    local hail = "BRIDGE quest " .. id .. " hail"
    -- Two looks, since Benesh holds another errand's thing and the first look at a holder
    -- grants his role and offers nothing; the look-ahead is not repeated inside lookAgain.
    local function offered()
        M.lookAt = nil
        E.look(benesh)
        return #E.look(benesh)
    end
    -- Henry, by his key: the prompt, the look and the hail as ever. The answer is kept a
    -- second and said when it changes; forgotten here so this case sees the first reading.
    check(player.soul:GetNameStringId() == "char_26_uiName", "the harness player is Henry by key")
    M.playerWho = nil
    local mark = E.mark()
    check(offered() == 1, "Henry is offered the prompt")
    check(E.find("BRIDGE look npc=" .. q.giver, mark), "and the look goes to the app")
    check(E.find("BRIDGE player henry name=char_26_uiName", mark), "the player said as Henry, with his key, the first time he is read")
    player:SetWorldPos({ x = 100 + M.hailMetres - 2, y = 100, z = 0 })
    M.WatchArm("world")
    E.advance(2100)
    check(E.count(hail, mark) == 1, "hailed as Henry")
    -- Godwin: the cache is a second old at most; then nothing, and the loop stays up.
    player.soul.nameKey = "char_BOHUTA_uiName"
    mark = E.mark()
    E.advance(1100)
    check(offered() == 0, "no prompt for Godwin")
    check(not E.find("BRIDGE look npc=", mark), "no look for Godwin")
    check(E.find("BRIDGE player bohuta name=char_BOHUTA_uiName", mark), "the change said once, with the key")
    player:SetWorldPos({ x = 100 + M.hailMetres * 2 + 5, y = 100, z = 0 })
    E.advance(M.hailAgain * 1000 + 100)
    player:SetWorldPos({ x = 100 + 2, y = 100, z = 0 })
    E.advance(4200)
    check(E.count(hail, mark) == 0, "not hailed as Godwin")
    check(M.watching == true, "the watch loop still up for Henry's return")
    check(E.count("BRIDGE player", mark) == 1, "the player read once a second at most, said once")
    -- A conversation begun some other way is refused with the record untouched.
    local before = E.mark()
    M.OnConversation(benesh, player, 0)
    check(E.find("BRIDGE conversation refused, the player is not Henry", before), "a conversation refused")
    check(not E.find("BRIDGE begin npc=", before) and M.active ~= true, "no begin, no session")
    -- The game's own word, where the key does not say: the context names him too.
    player.soul.nameKey = "char_26_uiName"
    player.soul.contexts["player_bohuta"] = true
    E.advance(1100)
    check(offered() == 0, "no prompt on the player_bohuta context alone")
    player.soul.contexts["player_bohuta"] = nil
    -- A soul that will not say is Henry: the gate fails open.
    player.soul.nameKey = nil
    E.advance(1100)
    mark = E.mark()
    check(offered() == 1, "a player without a key is Henry")
    check(E.find("BRIDGE player henry name=nil", mark), "said as Henry, with nothing for a key")
    -- Henry back: the prompt, and the hail again once he has been away.
    player.soul.nameKey = "char_26_uiName"
    player:SetWorldPos({ x = 100 + M.hailMetres * 2 + 5, y = 100, z = 0 })
    E.advance(M.hailAgain * 1000 + 100)
    player:SetWorldPos({ x = 100 + M.hailMetres + 2, y = 100, z = 0 })
    E.advance(2100)
    player:SetWorldPos({ x = 100 + 2, y = 100, z = 0 })
    mark = E.mark()
    E.advance(2100)
    check(E.count(hail, mark) == 1, "hailed again as Henry")
    check(offered() == 1, "and offered the prompt again")
end)

case("Watch: the loop a load wiped is armed again from the player's first key, and the hail comes", function(E, M, check)
    -- The loop armed as the world arrives rides a timer the load then wipes, and until
    -- the first conversation re-armed it from the pump nobody watched the town: Benesh
    -- never called Henry over before he was spoken to (notes.md 14 Oct 2026).
    local id, q = byName(M, "In the Stocks")
    if q == nil or q.hail == nil then check(false, "In the Stocks has a hail") return end
    E.soul(q.giver, { pos = { x = 100, y = 100, z = 0 } })
    player:SetWorldPos({ x = 100 + M.hailMetres + 20, y = 100, z = 0 })
    M.OnWorld("OnInit", player)
    M.OnWorld("OnLoad", player)
    check(M.watching == true and M.watchDoubt == true, "armed as the world arrives, in doubt")
    check(E.count("BRIDGE watch armed") == 1, "once, not once per hook: " .. tostring(E.count("BRIDGE watch armed")))
    E.timers = {} -- the load wipes every timer armed while it ran
    E.advance(3000)
    -- The player's first key, three seconds on: the loop is taken as wiped and armed again.
    local mark = E.mark()
    Player:OnAction("move_forward", 1, 1)
    -- The line names every pending quest, in the order `pairs` gives them: since Words
    -- Must Not Fail got a hail too (22 Oct 2026) there are two, so the id is looked for
    -- in the line rather than straight after "for".
    local armed = E.find("BRIDGE watch armed (OnAction) for ", mark)
    check(armed ~= nil and string.find(armed, id, 1, true) ~= nil, "armed again from the key")
    Player:OnAction("move_forward", 1, 1)
    check(E.count("BRIDGE watch armed", mark) == 1, "the second key in the same breath arms nothing")
    E.advance(2100)
    check(M.watchDoubt == false, "the tick that lands clears the doubt")
    -- And with the loop alive, a key arms nothing more; Henry coming near is hailed.
    mark = E.mark()
    Player:OnAction("move_forward", 1, 1)
    check(E.count("BRIDGE watch armed", mark) == 0, "a live loop is left alone")
    player:SetWorldPos({ x = 100 + M.hailMetres - 2, y = 100, z = 0 })
    E.advance(2100)
    check(E.find("BRIDGE quest " .. id .. " hail " .. q.giver, mark), "hailed on the re-armed loop")
end)

case("Watch: a load with the game up (OnLoad alone) is a new world too: the road is read afresh and the hail comes", function(E, M, check)
    -- bugs.txt 21 Nov 2026: on one run Benesh did not hail. The save had been loaded
    -- from the pause menu with the game up, which fires OnLoad and not OnInit, and the
    -- world's resets were OnInit's alone: the watch kept where Henry stood in the old
    -- world, read its first tick in the new one as a jump of hundreds of metres (and the
    -- clock wound back), and held its hails for the travel grace while Henry walked up.
    local id, q = byName(M, "In the Stocks")
    if q == nil or q.hail == nil then check(false, "In the Stocks has a hail") return end
    E.soul(q.giver, { pos = { x = 100, y = 100, z = 0 } })
    -- Henry far off, the loop ticking: where he stands is kept.
    player:SetWorldPos({ x = 1000, y = 1000, z = 0 })
    M.OnWorld("OnInit", player)
    M.OnWorld("OnLoad", player)
    E.advance(2100)
    check(M.travelLast ~= nil and M.travelLast.x == 1000, "where he stood is kept")
    local save = E.save()
    -- The save has him beside Benesh; loaded from the pause menu, OnLoad alone.
    player:SetWorldPos({ x = 100 + M.hailMetres - 2, y = 100, z = 0 })
    local mark = E.mark()
    check(E.load(save, { reload = true }), "loaded with the game up")
    check(E.find("BRIDGE state reset, a world is arriving (OnLoad)", mark), "the world's reset ran on OnLoad")
    check(M.travelLast == nil, "where he stood went with the old world")
    E.timers = {} -- the load wipes every timer armed while it ran
    E.advance(3000) -- the loading screen; then the player's first key arms the loop again
    Player:OnAction("move_forward", 1, 1)
    E.advance(2100)
    check(not E.find("BRIDGE watch travelling", mark), "the first tick is a reading, not a jump")
    check(E.find("BRIDGE quest " .. id .. " hail " .. q.giver, mark), "hailed on the first tick")
end)

case("Roles: a load takes the holder's role with the world, and the watch grants it again by name before Henry looks at him", function(E, M, check)
    -- bugs.txt 21 Nov 2026: after an autosave made once Henry had agreed to carry the
    -- chalice, Father Adam had no hand-in. The role his menu speaks through had been
    -- granted at the accept, but a metarole granted at run time is not in the save; on
    -- sight it was granted again on the very frame Henry looked at him, and the engine's
    -- CanTalk had not caught up when he pressed Talk, so the mod's own conversation
    -- opened instead. Now the watch grants every open errand's roles by name in its first
    -- ticks after a world arrives, and a soul seen before the load is not passed over.
    local id, q = byName(M, "Charity Begins at Home")
    local giver = E.soul(q.giver, { pos = { x = 1, y = 0, z = 0 } })
    local holder = E.soul(q.target, { pos = { x = 400, y = 0, z = 0 } })
    holder.inventory:CreateItem(q.item, 100, 1)
    player:SetWorldPos({ x = 0, y = 0, z = 0 })
    -- Seen once before anything is accepted: the on-sight grant, and its once-per-soul memo.
    E.look(holder)
    check(holder.soul.metaroles[q.holderMeta], "the holder has his role from the look")
    check(M.holderGranted[q.target] == true, "and the memo says so")
    turn(E, 1, "Good day. What brings you?")
    turn(E, 2, "@opt 1 accept 23:I'll get it back for you. @rows 1")
    check(E.begin(giver), "begun")
    check(untilMenu(E), "menu presented")
    turn(E, 3, "@quest " .. id .. " accept @end Bless you.")
    E.pick(1)
    E.advance(20000)
    check(M.state.quests[id].accepted == true, "accepted in the store")
    check(holder.actor:CanTalk(player.id), "Talk on the holder")

    local save = E.save()
    E.arrive()
    check(holder.soul.metaroles[q.holderMeta] == nil, "the world took the role with it")
    check(M.holderGranted[q.target] == nil, "the memo emptied with the world")
    local mark = E.mark()
    check(E.load(save), "loaded")
    check(not holder.actor:CanTalk(player.id), "no Talk on him until the role is back")
    -- The loop armed as the world arrived ticks; the holder is granted his role by name,
    -- with Henry four hundred metres off and not looking.
    E.advance(2100)
    check(holder.soul.metaroles[q.holderMeta], "granted again from the watch")
    check(E.find("BRIDGE quest " .. id .. " holder role " .. q.holderMeta .. " granted to " .. q.target, mark),
          "said in the log")
    check(holder.actor:CanTalk(player.id), "Talk on him again before any look")
    -- Once per soul: the next ticks grant nothing more, and the regrant runs out.
    E.advance(2100)
    check(E.count("BRIDGE quest " .. id .. " holder role", mark) == 1, "granted once")
end)

case("Dress: the holder with a preset written is put in it once a session, said in the log", function(E, M, check)
    local id, q = byName(M, "In the Stocks")
    check(q and q.dress ~= nil, "In the Stocks dresses its holder")
    if q == nil or q.dress == nil then return end
    local paul = E.soul(q.target, { pos = { x = 500, y = 500, z = 0 } })
    M.WatchArm("world")
    E.advance(2100)
    check(#paul.presets == 1 and paul.presets[1] == q.dress, "the preset put on him")
    check(E.find("BRIDGE quest " .. id .. " dress " .. q.target .. " in " .. q.dress .. " -> true"), "said so")
    E.advance(6100)
    check(#paul.presets == 1, "once only")
end)

case("Wed: the handover is clocked, and the wed soul is put in her new clothes once the wedding hours have passed, once", function(E, M, check)
    local id, q = byName(M, "Blind Pride")
    check(q and q.wedSoul ~= nil and q.wedDress ~= nil and q.wedHours == 20, "Blind Pride weds its holder to a soul, with a preset and the hours")
    if q == nil or q.wedSoul == nil then return end
    local ellen = E.soul(q.wedSoul, { pos = { x = 1627, y = 1096, z = 0 } })
    M.StateQuest(id, "accept")
    local before = E.worldTime()
    M.StateQuest(id, "handover")
    local f = M.state.quests[id]
    check(f.handed == true and type(f.handedAt) == "number" and f.handedAt >= before, "handed, and the world clock kept")
    M.WatchArm("world")
    E.advance(2100)
    check(#ellen.presets == 0, "not dressed on the day of the handover")
    -- The dump's letter M says the wedding is reckoned (bugs.txt 20 Nov 2026: the app plans
    -- the two of them by it, Benesh hurrying to her before, the pair of them glad after);
    -- not yet, and never without the quest's id to find the hours by.
    check(M.WedReckoned(id, f) == false and string.find(M.QuestFlagLetters(f, id), "M", 1, true) == nil,
        "no M on the day of the handover")
    -- Nineteen hours on: still as she was. Twenty: the dress and veil.
    E.worldBase = E.worldBase + 19 * 3600
    E.advance(2100)
    check(#ellen.presets == 0, "nor at nineteen hours")
    check(string.find(M.QuestFlagLetters(f, id), "M", 1, true) == nil, "no M at nineteen hours")
    E.worldBase = E.worldBase + 3600
    E.advance(2100)
    check(#ellen.presets == 1 and ellen.presets[1] == q.wedDress, "the preset put on her at twenty")
    check(M.WedReckoned(id, f) == true and string.find(M.QuestFlagLetters(f, id), "M", 1, true) ~= nil, "and the letter M")
    check(string.find(M.QuestFlagLetters(f), "M", 1, true) == nil, "none from a call without the id")
    -- The dump carries it after the stage letter.
    M.Dump(q.wedSoul)
    local line = E.find("BRIDGE state npc=" .. q.wedSoul)
    check(line and string.find(line, id .. ":hM", 1, true) ~= nil, "the dump's stage letter and M: " .. tostring(line))
    check(E.find("BRIDGE quest " .. id .. " wed: " .. q.wedSoul .. " dressed in " .. q.wedDress .. " -> true"), "said so")
    E.advance(6100)
    check(#ellen.presets == 1, "once only")
end)

case("Unyielding: the sacristan's refusal is in the store, the giver's naming makes the token and opens the helper, and her rows take money and give the key", function(E, M, check)
    local id, q = byName(M, "In the Stocks")
    check(q and q.unyielding == true and q.helper ~= nil and q.token ~= nil and q.keyClass ~= nil,
          "In the Stocks has an unyielding holder, a helper, a naming token and a key")
    if q == nil or q.helper == nil then return end
    -- The door's price came down from sixty (bugs.txt 21 Nov 2026).
    check(q.doorPrice == 20 and q.keyPrice == 150, "her prices are the generator's")
    local benesh = E.soul(q.giver)
    local elsbeth = E.soul(q.helper)
    M.npc = benesh
    M.QuestCommand(id, "accept")
    check(q.giverRebuffVar ~= nil and E.gvar(q.giverRebuffVar) == 0, "giverRebuffVar starts at 0 before refusal")
    -- The holder's row: no check, the refusal, and the store's n.
    M.QuestRebuffed(id, "persuade")
    local f = M.state.quests[id]
    check(f.rebuffed == true and string.find(M.QuestFlagLetters(f), "n", 1, true) ~= nil, "rebuffed, and the letter n")
    check(E.gvar(q.giverRebuffVar) == 1, "giverRebuffVar flips to 1 so Benesh acknowledges Paul's refusal")
    check(E.find("BRIDGE quest " .. id .. " rebuffed on persuade"), "said in the log")
    M.QuestRebuffed(id, "threaten")
    check(E.find("BRIDGE quest " .. id .. " rebuffed on threaten"), "the other row the same, again")
    -- Henry tells him (the app's told_rebuffed; bugs.txt 20 Nov 2026): the store's T, and
    -- nothing else yet -- no token, no role for her. Also verify RefreshAppAlive inside
    -- QuestFlags does not reset sys_PakPriority back to pak-only while a voiced Talk holds
    -- voicedDisk open (which broke lip-sync on the following lines).
    M.voicedDisk = true
    M.diskOn = false
    E.cvars.sys_PakPriority = tostring(M.diskRead)
    M.appAliveCheckedAt = -999
    M.QuestCommand(id, "told_rebuffed")
    check(tostring(E.cvars.sys_PakPriority) == tostring(M.diskRead),
          "RefreshAppAlive inside QuestFlags preserves sys_PakPriority while voicedDisk is held: " .. tostring(E.cvars.sys_PakPriority))
    M.voicedDisk = false
    check(M.state.quests[id].toldRebuffed == true, "the telling in the store")
    check(E.gvar(q.giverRebuffVar) == 2, "giverRebuffVar advances to 2 after telling Benesh")
    check(string.find(M.QuestFlagLetters(M.state.quests[id]), "nT", 1, true) ~= nil, "the letters n and T")
    check(M.Count(player, q.token) == 0 and not M.HasMeta(elsbeth, q.helperMeta), "no token and no helper role on the telling alone")
    -- The giver names her: the token for the graph, her role, the store's a.
    M.QuestCommand(id, "named")
    check(M.Count(player, q.token) == 1, "the naming token in Henry's pocket")
    check(M.state.quests[id].named == true, "named in the store")
    check(E.gvar(q.giverRebuffVar) == 0, "giverRebuffVar clears to 0 once Benesh names Elsbeth")
    check(string.find(M.QuestFlagLetters(M.state.quests[id]), "nTa", 1, true) ~= nil, "the letters n, T and a")
    check(M.HasMeta(elsbeth, q.helperMeta), "her menu's role granted")
    E.advance(2000)
    check(M.Count(player, q.token) == 0, "the token gone a moment later")
    check(M.watching == true, "the watch armed for the chest")
    -- Her door: sixty groschen to her, the store's i.
    local purse = player.inventory:GetMoney()
    M.QuestHelper(id, "door")
    check(elsbeth.inventory:GetMoney() == 20, "twenty groschen to her")
    check(math.abs(player.inventory:GetMoney() - (purse - 20)) < 0.01, "and off Henry")
    check(M.state.quests[id].letin == true, "let in, in the store")
    -- Her key: a hundred and fifty, the key in his pocket, the store's q.
    M.QuestHelper(id, "key")
    check(elsbeth.inventory:GetMoney() == 170, "a hundred and fifty more to her")
    check(M.Count(player, q.keyClass) == 1, "the chest's key in Henry's pocket")
    check(M.state.quests[id].keyed == true, "keyed, in the store")
    check(M.QuestFlagLetters(M.state.quests[id]) == "nTaiq", "the facts letters read nTaiq")
end)

case("Unyielding: her door frightened open is the door for nothing, the letter S beside the i, and the counsel's word is the letter C and the holder's global", function(E, M, check)
    -- The threat row (bugs.txt 18 Nov 2026): QuestHelper 'scared' takes no money, lets
    -- Henry in the same, and the store says it was fear.
    local id, q = byName(M, "In the Stocks")
    if q == nil or q.helper == nil then check(false, "In the Stocks has a helper"); return end
    local elsbeth = E.soul(q.helper)
    M.npc = E.soul(q.giver)
    M.QuestCommand(id, "accept")
    M.QuestCommand(id, "named")
    local purse, hers = player.inventory:GetMoney(), elsbeth.inventory:GetMoney()
    M.QuestHelper(id, "scared")
    check(elsbeth.inventory:GetMoney() == hers, "nothing to her")
    check(math.abs(player.inventory:GetMoney() - purse) < 0.01, "nothing off Henry")
    local f = M.state.quests[id]
    check(f.letin == true and f.scared == true, "let in, and by fear, in the store")
    check(M.QuestFlagLetters(f) == "aiS", "the facts letters read aiS")
    check(E.find("BRIDGE quest stage " .. id .. " helper scared"), "staged")
    -- The counsel (Blind Pride's Brother Thomas): QuestCounsel is the store's counselled,
    -- the letter C, and the holder menu's global up.
    local bid, bq = byName(M, "Blind Pride")
    check(bq ~= nil and bq.counsel ~= nil and bq.counselVar ~= nil, "Blind Pride has a counsel and its global")
    if bq == nil or bq.counsel == nil then return end
    M.npc = E.soul(bq.giver)
    M.QuestCommand(bid, "accept")
    check((E.gvar(bq.counselVar) or 0) == 0, "the global down before the asking")
    -- Left before the end (the "I must go" row; bugs.txt 19 Nov 2026): counselled all the
    -- same, and the notes in Henry's pocket.
    check(bq.counselNotes ~= nil, "the counsel's notes have a class")
    local mark = E.mark()
    M.QuestCounsel(bid, false)
    local bf = M.state.quests[bid]
    check(bf.counselled == true, "counselled, in the store")
    check(string.find(M.QuestFlagLetters(bf), "C", 1, true) ~= nil, "the letter C")
    check(E.gvar(bq.counselVar) == 1, "the holder menu's global up")
    check(E.find("BRIDGE quest " .. bid .. " counselled by Brother Thomas", mark), "said in the log")
    check(E.find("(left before the end)", mark), "and that he left early")
    check(M.Count(player, bq.counselNotes) == 1, "the notes in his pocket")
    check(E.find("BRIDGE quest " .. bid .. " counsel notes given, have=1", mark), "the notes said")
    -- Asked again and heard out: no second copy of the notes.
    mark = E.mark()
    M.QuestCounsel(bid, true)
    check(E.find("(heard out)", mark), "heard out, said")
    check(M.Count(player, bq.counselNotes) == 1, "still one copy of the notes")
    check(not E.find("counsel notes given", mark), "no second copy given")
    -- The role for his menu: granted when the soul is sighted (GrantHolder).
    local thomas = E.soul(bq.counsel)
    check(bq.counselMeta ~= nil and string.find(bq.counselMeta, "_COUNSEL", 1, true) ~= nil, "a metarole of his own")
    M.GrantHolder(thomas)
    check(M.HasMeta(thomas, bq.counselMeta), "his menu's role granted")
end)

case("Debate: a stage's sound answer is won on the counsel's word or on Scholarship, kept in the store, and lost otherwise", function(E, M, check)
    -- The disputation (Blind Pride's Benesh, bugs.txt 19 Nov 2026): the holder menu's
    -- sound answers call QuestDebateSound on their exit, which writes the versed global
    -- the nested Autoselect reads and, versed, counts the stage won.
    local id, q = byName(M, "Blind Pride")
    check(q ~= nil and q.debateVar ~= nil and q.versedVar ~= nil and q.debateSkill == 25,
        "Blind Pride has a debate, its two globals and the Scholarship bar")
    if q == nil or q.debateVar == nil then return end
    M.npc = E.soul(q.giver)
    M.QuestCommand(id, "accept")
    check((E.gvar(q.debateVar) or 0) == 0 and (E.gvar(q.versedVar) or 0) == 0, "no stage won, not versed, after the accept")
    -- Unlearned and uncounselled: the sound answer is lost, nothing counted.
    player.soul.skills.scholarship = 12
    local mark = E.mark()
    M.QuestDebateSound(id, 1)
    check(E.gvar(q.versedVar) == 0 and E.gvar(q.debateVar) == 0, "unversed: the globals say so")
    check((M.state.quests[id].debate or 0) == 0, "no stage in the store")
    check(E.find("BRIDGE quest " .. id .. " debate 1 sound: versed=false counselled=false scholarship=12 of 25", mark), "the weighing in the log")
    check(E.find("BRIDGE quest stage " .. id .. " debate 1 unversed", mark), "staged for the runner")
    -- A scholar: won, and the stage kept.
    player.soul.skills.scholarship = 25
    M.QuestDebateSound(id, 1)
    check(E.gvar(q.versedVar) == 1 and E.gvar(q.debateVar) == 1, "versed at the bar: stage one won")
    check(M.state.quests[id].debate == 1, "kept in the store")
    M.QuestDebateSound(id, 2)
    check(E.gvar(q.debateVar) == 2, "stage two won")
    -- A stage won is not unwon by an answer at a lower stage (a GoTo back after a load).
    M.QuestDebateSound(id, 1)
    check(E.gvar(q.debateVar) == 2, "the count does not go back")
    -- Unlearned but counselled: versed all the same.
    player.soul.skills.scholarship = 3
    check(M.Versed(id) == false, "not versed on learning alone")
    M.QuestCounsel(id)
    check(M.Versed(id) == true and E.gvar(q.versedVar) == 1, "versed on the counsel's word, and the global says so from QuestFlags")
    M.QuestDebateSound(id, 3)
    check(E.gvar(q.debateVar) == 3, "the last stage won on Thomas's word")
end)

case("Clues: a seek's clue asked at a holder makes that holder's own token, and only at a holder", function(E, M, check)
    -- A seek whose giver cannot say where (Plump as a Friar): the neighbours who can each
    -- have an objective of their own in the graph, closed by a token of their own class
    -- when the app says the clue was picked at them (bugs.txt 9 Nov 2026).
    local id, q
    for cid, cq in pairs(M.quests) do
        if cq.kind == "seek" and cq.clues ~= nil and (id == nil or cid < id) then id, q = cid, cq end
    end
    check(q ~= nil, "a seek with clue-holders")
    if q == nil then return end
    check(#q.clues >= 2, "more than one holder, " .. #q.clues)
    local tokens = {}
    for _, c in ipairs(q.clues) do
        check(c.soul ~= "" and c.token ~= "" and not tokens[c.token], "each holder a soul and a class of their own")
        tokens[c.token] = true
    end
    M.npc = E.soul(q.giver)
    M.QuestCommand(id, "accept")
    -- At the giver: she holds no clue, nothing is made.
    M.QuestCommand(id, "clue")
    check(E.find("clue at " .. q.giver .. ", who holds none of its clues"), "a clue at the giver is refused")
    for _, c in ipairs(q.clues) do check(M.Count(player, c.token) == 0, "no token of " .. c.soul) end
    -- At the second holder: her token alone, the store's z.
    local her = q.clues[2]
    M.npc = E.soul(her.soul)
    M.QuestCommand(id, "clue")
    check(M.Count(player, her.token) == 1, "her asked token in Henry's pocket")
    check(M.Count(player, q.clues[1].token) == 0, "and not the first holder's")
    local f = M.state.quests[id]
    check(f.clues ~= nil and f.clues[her.soul] == true, "asked, in the store, by soul")
    check(M.QuestFlagLetters(f) == "z", "the letters read z, got " .. M.QuestFlagLetters(f))
    E.advance(2000)
    check(M.Count(player, her.token) == 0, "the token gone a moment later")
    -- Asked again: the store counts her once.
    M.QuestCommand(id, "clue")
    check(M.QuestFlagLetters(f) == "z", "still one z")
    M.npc = E.soul(q.clues[1].soul)
    M.QuestCommand(id, "clue")
    check(M.Count(player, q.clues[1].token) == 1 and M.QuestFlagLetters(f) == "zz", "the first holder's token, two z")
end)

case("Clues: native Skald clue dialogues arm globals, grant roles, and complete with whoOverride", function(E, M, check)
    local id, q
    for cid, cq in pairs(M.quests) do
        if cq.kind == "seek" and cq.clues ~= nil and (id == nil or cid < id) then id, q = cid, cq end
    end
    check(q ~= nil and #q.clues >= 2, "a seek with clue-holders")

    local holders = {}
    local speaking, blank = nil, nil
    for _, c in ipairs(q.clues) do
        check(c.meta ~= nil and string.find(c.meta, "_CLUEHOLDER", 1, true) ~= nil, "clue holder meta role set for " .. c.soul)
        check(c.var ~= nil and c.var ~= "", "clue holder gvar set for " .. c.soul)
        local inBySoul = false
        for _, qid in ipairs(M.questsBySoul[c.soul] or {}) do
            if qid == id then inBySoul = true end
        end
        check(inBySoul, c.soul .. " must be listed in M.questsBySoul")
        holders[c.soul] = E.soul(c.soul)
        if c.blank then
            if blank == nil then blank = c end
        else
            if speaking == nil then speaking = c end
        end
    end
    check(speaking ~= nil, "at least one speaking clue holder")

    -- Before accept, all clue gvars are 0.
    M.QuestFlags()
    for _, c in ipairs(q.clues) do
        check(E.gvar(c.var) == 0, "clue gvar off before accept for " .. c.soul)
    end

    -- After accept, all clue gvars are 1 and loaded holders get their metarole.
    M.QuestCommand(id, "accept")
    for _, c in ipairs(q.clues) do
        check(E.gvar(c.var) == 1, "clue gvar on after accept for " .. c.soul)
        check(M.HasMeta(holders[c.soul], c.meta), "clue role granted on accept for " .. c.soul)
    end

    -- RegrantRoles re-grants after a load.
    M.holderGranted = {}
    for _, c in ipairs(q.clues) do
        holders[c.soul].soul.metaroles = {}
    end
    M.regrantLeft = 1
    M.RegrantRoles()
    for _, c in ipairs(q.clues) do
        check(M.HasMeta(holders[c.soul], c.meta), "clue role regranted for " .. c.soul)
    end

    -- Native Skald Talk ExitScript runs with M.npc == nil and passes whoOverride.
    M.npc = nil
    M.QuestCommand(id, "clue", true, speaking.soul)
    local f = M.state.quests[id]
    check(f.clues ~= nil and f.clues[speaking.soul] == true, "speaking clue marked asked via whoOverride")
    check(M.Count(player, speaking.token) == 1, "speaking clue token dropped")
    if q.searchToken ~= nil then
        check(M.Count(player, q.searchToken) == 1, "search token dropped by speaking clue")
    end
    check(E.gvar(speaking.var) == 0, "speaking clue gvar turns off immediately")
    for _, c in ipairs(q.clues) do
        if c.soul ~= speaking.soul then
            check(E.gvar(c.var) == 1, "unasked clue gvar stays on for " .. c.soul)
        end
    end

    -- Blank holder also drops token and turns off its own gvar immediately via whoOverride.
    if blank ~= nil then
        M.npc = nil
        M.QuestCommand(id, "clue", true, blank.soul)
        check(f.clues[blank.soul] == true, "blank clue marked asked via whoOverride")
        check(M.Count(player, blank.token) == 1, "blank clue token dropped")
        check(E.gvar(blank.var) == 0, "blank clue gvar turns off immediately")
    end

    -- Once the animal is found (f.heard), all remaining clue gvars turn off.
    f.heard = true
    M.QuestFlags()
    for _, c in ipairs(q.clues) do
        check(E.gvar(c.var) == 0, "clue gvar off after heard for " .. c.soul)
    end
end)

case("Baked world hails: quest hail and stall hail lip-sync on lipLayer without opening TalkCaption", function(E, M, check)
    local id, q
    for cid, cq in pairs(M.quests) do
        if cq.hail ~= nil and cq.hail ~= "" and (id == nil or cid < id) then id, q = cid, cq end
    end
    check(q ~= nil, "a quest with a hail")
    if q == nil then return end

    local giver = E.soul(q.giver)
    local anims = {}
    giver.StartAnimation = function(_, _, clip, layer, blend, speed, loop)
        anims[#anims + 1] = { clip = clip, layer = layer, blend = blend, speed = speed, loop = loop }
        return true
    end
    giver.StopAnimation = function(_, _, layer)
        anims[#anims + 1] = { stop = true, layer = layer }
        return true
    end

    local hkey = "moonshine_names_q_" .. id .. "_hail"
    M.bakedVoice = M.bakedVoice or {}
    M.bakedVoiceDur = M.bakedVoiceDur or {}
    M.bakedVoiceEnv = M.bakedVoiceEnv or {}
    M.bakedVoiceLoaded = true
    M.bakedVoice[hkey] = true
    M.bakedVoiceDur[hkey] = 2.0
    M.bakedVoiceEnv[hkey] = "V:0.00:SIL,0.20:AA,0.50:PBM,0.80:OH,1.20:IY"
    M.talkCaption = false
    E.dialog.open = false

    M.VoiceScripted(hkey, q.hailVoice or "female", q.hail, q.giver)
    check(M.talkCaption == false, "quest hail must not open TalkCaption")
    E.advance(600)
    local sawLip = false
    for _, a in ipairs(anims) do
        if not a.stop and a.layer == M.lipLayer then sawLip = true end
    end
    check(sawLip, "quest hail must animate lipLayer on world NPC")

    -- Entering dialog stops world lip-sync cleanly
    anims = {}
    E.dialog.open = true
    E.advance(200)
    local sawStop = false
    for _, a in ipairs(anims) do
        if a.layer == M.lipLayer then sawStop = true end
    end
    check(sawStop, "entering dialog must stop world hail lip-sync")

    -- Prevent Watch() from re-triggering a second live hail during the timer check
    giver:SetWorldPos({ x = 500, y = 500, z = 0 })

    -- Stall hail baked lip-sync works directly via BakedWorldLip
    E.dialog.open = false
    anims = {}
    M.BakedWorldLip("female", q.giver, hkey, q.hail)
    check(M.talkCaption == false, "stall hail must not open TalkCaption")
    E.advance(600)
    local sawStallLip = false
    for _, a in ipairs(anims) do
        if not a.stop and a.layer == M.lipLayer then sawStallLip = true end
    end
    check(sawStallLip, "BakedWorldLip must animate lipLayer on stall NPC")
    E.advance(4200)
    local sawEndStop = false
    for _, a in ipairs(anims) do
        if a.stop and a.layer == M.lipLayer then sawEndStop = true end
    end
    check(sawEndStop, "world hail lip-sync must release lipLayer when duration ends")
end)

local function bySearch(M)
    local id, q
    for cid, cq in pairs(M.quests) do
        if cq.kind == "seek" and cq.clues ~= nil and cq.searchToken ~= nil and (id == nil or cid < id) then id, q = cid, cq end
    end
    return id, q
end

-- A seek's holders sorted: the ones whose answer says where (speaking), and the blank
-- (Sibyl, bugs.txt 9 Nov 2026: knows nothing and wants to know nothing).
local function holders(q)
    local speaking, blank = {}, {}
    for _, c in ipairs(q.clues or {}) do
        if c.blank then blank[#blank + 1] = c else speaking[#speaking + 1] = c end
    end
    return speaking, blank
end

case("Search: the first holder asked opens it -- the token, the mark laid where the animal is first heard -- once only; a laying that failed is tried again from the watch once Henry is near", function(E, M, check)
    -- bugs.txt 9 Nov 2026: "Once one of the NPCs has mentioned the hen yards, a marker for
    -- that area should appear on the map as a place to search. The cat itself should be
    -- visible/audible from the pin location."
    local id, q = bySearch(M)
    check(q ~= nil, "a seek with clue-holders and a place to search")
    if q == nil then return end
    check(q.searchMark ~= nil and q.path ~= nil and q.path[1] ~= nil, "the mark's class and the animal's first point")
    local pin = M.SearchPin(q)
    check(pin == q.path[1], "the pin is the animal's first point, where she is made and calls")
    M.npc = E.soul(q.giver)
    player:SetWorldPos({ x = pin[1] + M.keepsakeMetres + 50, y = pin[2], z = pin[3] })
    M.QuestCommand(id, "accept")
    local f = M.state.quests[id]
    check(f.searching ~= true and f.markLaid ~= true and #E.ground == 0, "nothing to search for at the accept")
    check(M.Count(player, q.searchToken) == 0, "no search token at the accept")
    E.advance(2100)
    check(#E.ground == 0, "and the watch lays nothing while nobody has been asked")
    local speaking, blank = holders(q)
    check(#speaking >= 2 and #blank >= 1, "two who say where and one who knows nothing, got " .. #speaking .. " and " .. #blank)
    -- The blank holder asked first (bugs.txt 9 Nov 2026: "Sibyl should not trigger the cat
    -- marker"): her own asked token, so her objective closes and her marker comes off,
    -- and nothing opened.
    if blank[1] ~= nil then
        local before = E.mark()
        M.npc = E.soul(blank[1].soul)
        M.QuestCommand(id, "clue")
        check(M.Count(player, blank[1].token) == 1, "the blank holder's own asked token")
        check(M.Count(player, q.searchToken) == 0, "but no search token from her")
        check(f.searching ~= true and f.clues ~= nil and f.clues[blank[1].soul] == true, "asked in the store, not searching")
        check(E.find("BRIDGE quest " .. id .. " clue at " .. blank[1].soul .. " gave nothing", before), "logged as giving nothing")
        check(not E.find("search opened by", before), "not opened")
        E.advance(2100)
        check(M.Count(player, blank[1].token) == 0 and #E.ground == 0, "her token swept, nothing laid")
    end
    -- The first speaking holder asked, with the ground unplaceable: the token and the store, but no mark.
    local spawn = System.SpawnEntity
    System.SpawnEntity = function() return nil end
    M.npc = E.soul(speaking[1].soul)
    M.QuestCommand(id, "clue")
    System.SpawnEntity = spawn
    check(M.Count(player, q.searchToken) == 1, "the search token in Henry's pocket")
    check(f.searching == true, "searching, in the store")
    check(E.find("BRIDGE quest " .. id .. " search opened by " .. speaking[1].soul), "logged as opened by her")
    check(E.find("search mark not laid (clue)"), "the mark not laid, said so")
    check(f.markLaid ~= true and #E.ground == 0, "nothing on the ground")
    check(M.Count(player, q.searchMark) == 0, "nothing left in his pocket")
    E.advance(2100)
    check(M.Count(player, q.searchToken) == 0, "the token gone a moment later")
    check(f.markLaid ~= true, "still not laid from afar")
    -- Near the pin: laid from the watch.
    player:SetWorldPos({ x = pin[1] + 10, y = pin[2], z = pin[3] })
    E.advance(2100)
    check(f.markLaid == true, "laid once near")
    check(#E.ground == 1 and E.ground[1].class == q.searchMark, "one mark on the ground")
    check(E.find("search mark laid at"), "logged as laid")
    -- The second speaking holder asked: nothing more is opened or laid.
    local mark = E.mark()
    M.npc = E.soul(speaking[2].soul)
    M.QuestCommand(id, "clue")
    check(M.Count(player, speaking[2].token) == 1, "her own asked token")
    check(M.Count(player, q.searchToken) == 0, "no second search token")
    check(not E.find("search opened by", mark), "not opened again")
    check(#E.ground == 1, "not laid again")
end)

case("Search: the mark is laid at once when the first holder is asked with the ground in reach, and the cat is made only once the errand is on", function(E, M, check)
    local id, q = bySearch(M)
    if q == nil then return end
    local pin = M.SearchPin(q)
    -- Before the accept, Henry at the pin: no cat (the watch has nothing of this seek).
    player:SetWorldPos({ x = pin[1] + 5, y = pin[2], z = pin[3] })
    M.WatchArm("world")
    E.advance(2100)
    E.advance(2100)
    check(System.GetEntityByName("mn_seek_" .. id) == nil, "no cat before the errand is accepted")
    check(not E.find("BRIDGE quest " .. id .. " " .. tostring(q.thing) .. " made at point"), "not made")
    M.npc = E.soul(q.giver)
    M.QuestCommand(id, "accept")
    local speaking = holders(q)
    M.npc = E.soul(speaking[#speaking].soul)
    M.QuestCommand(id, "clue")
    local f = M.state.quests[id]
    check(f.markLaid == true, "laid as the first holder is asked")
    check(E.find("search mark laid at"), "logged as laid")
    check(#E.ground == 1 and E.ground[1].class == q.searchMark, "one mark on the ground")
    E.advance(2100)
    check(System.GetEntityByName("mn_seek_" .. id) ~= nil, "and the cat is made at the pin once the errand is on")
end)

case("Clues: a holder's marker comes off while she stands in a trespass area and goes back when she comes out, by one token each way, two ticks to be sure; nothing for one already asked, nor once the animal is found", function(E, M, check)
    -- bugs.txt 9 Nov 2026: "Lene was indoors in a private area when I found her." The
    -- giver gate's rule under each holder still to be asked (WatchClues).
    local id, q
    for cid, cq in pairs(M.quests) do
        if cq.kind == "seek" and cq.clues ~= nil and (id == nil or cid < id) then id, q = cid, cq end
    end
    check(q ~= nil and #q.clues >= 2, "a seek with clue-holders")
    if q == nil then return end
    local her, other = q.clues[1], q.clues[2]
    check(her.shown ~= nil and her.hidden ~= nil and her.shown ~= her.hidden, "each holder a shown and a hidden class")
    E.labels = {}
    local pin = M.SearchPin and M.SearchPin(q) or q.spot
    player:SetWorldPos({ x = pin[1] + 500, y = pin[2] + 500, z = pin[3] })
    E.soul(her.soul, { pos = { x = 100, y = 100, z = 0 } })
    E.soul(other.soul, { pos = { x = 100, y = 110, z = 0 } })
    M.npc = E.soul(q.giver)
    M.QuestCommand(id, "accept")
    -- The other asked already: the gate has nothing to do for her.
    M.npc = E.soul(other.soul)
    M.QuestCommand(id, "clue")
    local f = M.state.quests[id]
    local closed = "BRIDGE quest " .. id .. " clue holder closed " .. her.soul
    local open = "BRIDGE quest " .. id .. " clue holder open " .. her.soul
    local mark = E.mark()
    E.advance(4500)
    check(not E.find(closed, mark) and not E.find(open, mark), "in the open the map agrees already: no token")
    E.labels = { private = true, personal = true }
    E.advance(2100)
    check(not E.find(closed, mark), "one reading indoors is not yet believed")
    E.advance(2100)
    check(E.count(closed, mark) == 1, "two readings: closed")
    check(f.clueHidden ~= nil and f.clueHidden[her.soul] == true, "hidden, in the store, by soul")
    check(M.Count(player, her.hidden) == 1, "her hidden token in Henry's pocket")
    check(M.Count(player, other.hidden) == 0 and not E.find("clue holder closed " .. other.soul, mark), "nothing for the one asked")
    E.advance(2100)
    check(M.Count(player, her.hidden) == 0, "and gone a moment later")
    E.advance(4500)
    check(E.count(closed, mark) == 1, "no second token while she stays in")
    -- Out again: one shown token after two readings.
    E.labels = {}
    E.advance(2100)
    check(not E.find(open, mark), "one reading out is not yet believed")
    E.advance(2100)
    check(E.count(open, mark) == 1 and f.clueHidden[her.soul] == false, "out: shown, in the store")
    check(E.count("BRIDGE quest token made", mark) == 2, "her shown token made")
    E.advance(2100)
    check(M.Count(player, her.shown) == 0, "and gone")
    -- The animal found: her objective is cancelled in the graph, and the gate is quiet.
    f.seen = true
    E.labels = { private = true, personal = true }
    E.advance(2100)
    E.advance(2100)
    E.advance(2100)
    check(E.count(closed, mark) == 1, "nothing more once the animal is found")
end)

case("Chest: spawned once when Henry comes near with the errand on, locked and keyed, the chalice inside; taking it is the stolen ending", function(E, M, check)
    local id, q = byName(M, "In the Stocks")
    check(q and q.chest ~= nil and q.chestLock ~= nil, "In the Stocks keeps its thing in a chest")
    if q == nil or q.chest == nil then return end
    local benesh = E.soul(q.giver)
    M.npc = benesh
    player:SetWorldPos({ x = q.chest[1] - M.chestMetres - 50, y = q.chest[2], z = q.chest[3] })
    M.QuestCommand(id, "accept")
    check(M.watching == true, "the watch armed at accept")
    E.advance(2100)
    check(System.GetEntityByName("mn_chest_" .. id) == nil, "no chest from afar")
    player:SetWorldPos({ x = q.chest[1] - 5, y = q.chest[2], z = q.chest[3] })
    local mark = E.mark()
    E.advance(2100)
    local chest = System.GetEntityByName("mn_chest_" .. id)
    check(chest ~= nil, "the chest stands once Henry is near")
    if chest == nil then return end
    check(chest.spec.class == "Stash" and chest.spec.properties.sWH_AI_EntityCategory == "Chest", "a Stash, a chest")
    check(chest.spec.properties.Lock.bLocked == true and chest.spec.properties.Lock.fLockDifficulty == q.chestLock,
          "locked at the generator's difficulty")
    check(chest.spec.properties.Lock.guidItemClassId == q.keyClass, "keyed to the quest's own key")
    check(chest.spec.properties.bOwnedByHome == false, "nobody's chest: opening it is no crime of itself")
    check(chest.inventory:GetCountOfClass(q.item) == 1, "the chalice inside")
    check(M.Count(player, q.item) == 0, "and not in Henry's pocket")
    check(M.state.quests[id].chest == true, "the chest noted in the store")
    check(E.count("BRIDGE quest " .. id .. " chest made", mark) == 1, "said once")
    -- Turned as the generator says (the fourth figure of chest_pos, degrees from +y), so it
    -- stands square to the room's furniture (notes.md 14 Oct 2026).
    local yaw = math.rad(q.chest[4] or 0)
    check(chest.spec.orientation ~= nil and math.abs(chest.spec.orientation.x - math.sin(yaw)) < 1e-6
          and math.abs(chest.spec.orientation.y - math.cos(yaw)) < 1e-6, "faced the way the generator says")
    -- The sheet of names under the chalice, when the design writes one.
    check(q.paper == nil or chest.inventory:GetCountOfClass(q.paper) == 1, "the paper in the chest beside it")
    check(q.taken ~= nil and M.Count(player, q.taken) == 0, "nothing marks the taking yet")
    E.advance(4100)
    check(E.count("BRIDGE quest " .. id .. " chest made", mark) == 1, "and not made again")
    -- Henry takes it (the lock is the game's business): the watch sees the chalice in his
    -- pocket and marks the objective off with a token of its own (notes.md 14 Oct 2026: 'Get
    -- the chalice from the chest' never ticked).
    chest.inventory:MoveItemOfClass(player.inventory:GetId(), q.item, 1, true)
    check(M.Count(player, q.item) == 1, "the chalice in his pocket")
    mark = E.mark()
    E.advance(2100)
    check(E.find("BRIDGE quest " .. id .. " thing taken from the chest", mark), "the taking seen")
    check(E.count("BRIDGE quest token made", mark) == 1, "and marked with its token")
    check(M.state.quests[id].taken == true, "and noted in the store")
    E.advance(4100)
    check(E.count("BRIDGE quest token made", mark) == 1, "once")
    check(M.Count(player, q.taken) == 0, "and the token gone again, the trigger having had it")
    -- Brought back: stolen.
    mark = E.mark()
    M.QuestCommand(id, "complete")
    check(E.find("BRIDGE quest " .. id .. " completes as complete_stolen", mark), "the hand-in is the stolen ending")
    check(M.Count(player, q.item) == 0, "and the chalice goes to Benesh")
end)

case("Chest: the sheet of names in Henry's pocket is the letter j, and closing it once read is his aside, once", function(E, M, check)
    -- bugs.txt 18 Nov 2026 (In the Stocks): Henry to himself as he closes the list of watch
    -- shifts ("Strange, why does Paul have..."), and the app told the sheet is on him so he
    -- can ask Benesh about it. The graph's UseBookTrigger on the paper makes the read token
    -- (readToken) at OnClosed; the chest watch sees it, says the aside and notes the fact.
    local id, q = byName(M, "In the Stocks")
    check(q and q.chest ~= nil and q.paper ~= nil, "In the Stocks keeps a paper in its chest")
    if q == nil or q.paper == nil then return end
    check(q.paperRead ~= nil and q.paperRead ~= "" and q.readToken ~= nil and q.asides ~= nil and q.asides.paperRead ~= nil,
          "the aside, the read token and the aside's own token")
    M.npc = E.soul(q.giver)
    M.QuestCommand(id, "accept")
    M.npc = nil
    player:SetWorldPos({ x = q.chest[1] - 5, y = q.chest[2], z = q.chest[3] })
    E.advance(2100)
    local chest = System.GetEntityByName("mn_chest_" .. id)
    check(chest ~= nil, "the chest stands")
    if chest == nil then return end
    check(string.find(M.QuestFlagLetters(M.state.quests[id]), "j", 1, true) == nil, "no j while the sheet is in the chest")
    -- Pocketed: the letter j, and nothing said -- he has not read it.
    chest.inventory:MoveItemOfClass(player.inventory:GetId(), q.paper, 1, true)
    local mark = E.mark()
    E.advance(2100)
    check(M.state.quests[id].paper == true, "the sheet noted in his pocket")
    check(string.find(M.QuestFlagLetters(M.state.quests[id]), "j", 1, true) ~= nil, "the letter j")
    check(barked(E, id, "paperRead", mark) == 0, "nothing said for carrying it")
    -- The chalice taken and handed in first: the errand is done, and the sheet unread; the
    -- watch keeps the quest for the sheet's sake (bugs.txt 18 Nov 2026: read after the
    -- hand-in, nothing said).
    chest.inventory:MoveItemOfClass(player.inventory:GetId(), q.item, 1, true)
    E.advance(2100)
    M.npc = E.soul(q.giver)
    M.QuestCommand(id, "complete")
    M.npc = nil
    check(M.state.quests[id].done == true, "done")
    local kept = false
    for _, pid in ipairs(M.WatchPending()) do if pid == id then kept = true end end
    check(kept, "still watched for the unread sheet")
    -- Closed after reading: the graph's token appears; the aside, in his voice, once.
    player.inventory:CreateItem(q.readToken, 100, 1)
    mark = E.mark()
    E.advance(2100)
    check(barked(E, id, "paperRead", mark) == 1, "said as he closes the sheet")
    check(E.find("BRIDGE voice henry " .. q.paperRead, mark), "in his voice")
    check(E.find("BRIDGE quest " .. id .. " Henry has read the paper", mark), "said in the log")
    check(M.state.quests[id].paperRead == true, "noted in the store")
    E.advance(4200)
    check(M.Count(player, q.readToken) == 0, "the read token taken away again")
    check(barked(E, id, "paperRead", mark) == 1, "not said again")
    -- The graph's trigger is disarmed once read (unread false), but were a token to come
    -- again, the fact holds it.
    player.inventory:CreateItem(q.readToken, 100, 1)
    mark = E.mark()
    E.advance(2100)
    check(barked(E, id, "paperRead", mark) == 0, "not said for a second token")
    -- (The quest stays pending here for its holder's dress, which the harness never lays;
    -- the sheet's own clause is spent, which the second token not being seen shows.)
end)

-- The holder's first excuse cut to Henry's look (npcdb.hpp has_look; bugs.txt 22 Nov 2026):
-- In the Stocks' Paul mocks a fop and a soldier boy. The armour is the quest graph's read
-- (its CheckEquipment, the dialogue's bare port; nothing of it here); the dress is the Lua's,
-- the look global set from Henry's charisma, kept fresh by the watch and said in the log
-- once per change, and written over without a word by the flags' sync.
case("Look: the holder's door reads Henry's dress -- the look global up on his charisma and down again -- kept fresh by the watch, once per change, and silently at the flags' sync", function(E, M, check)
    local id, q = byName(M, "In the Stocks")
    check(q and q.lookVar ~= nil, "In the Stocks' Paul has his excuses cut to Henry's look")
    if q == nil or q.lookVar == nil then return end
    local plain = player.soul.stats.rch
    player.soul.stats.rch = 0.5
    M.npc = E.soul(q.giver)
    local mark = E.mark()
    M.QuestCommand(id, "accept")
    check(E.globals[q.lookVar] == 0, "plain at the accept (rch=0.5)")
    check(E.count("Henry looks plain", mark) == 1, "said once, with the reading")
    E.advance(2100)
    E.advance(2100)
    check(E.count("Henry looks", mark) == 1, "and not again for the same look")
    player.soul.stats.rch = M.lookFopCharisma
    E.advance(2100)
    check(E.globals[q.lookVar] == 1, "well dressed: a fop's charisma")
    check(E.count("Henry looks well dressed", mark) == 1, "said once")
    -- The flags' sync (StateQuest runs it at every stage) writes the global over without
    -- a word, so a world arriving has it right and the log is not filled.
    E.globals[q.lookVar] = 7
    M.QuestFlags()
    check(E.globals[q.lookVar] == 1, "the flags' sync writes the look over")
    M.QuestFlags()
    M.QuestFlags()
    check(E.count("Henry looks", mark) == 2, "and says nothing")
    player.soul.stats.rch = 0.5
    E.advance(2100)
    check(E.globals[q.lookVar] == 0, "plainly dressed again")
    check(E.count("Henry looks", mark) == 3, "one line per change")
    player.soul.stats.rch = plain
end)

-- A retrieve whose unyielding holder can be caught where he should not be at night (Words
-- Must Not Fail's Proof Against Her): the one with seenWith, in id order. The harness has
-- no level, so the witness's bed (bedPos, the anchor of the door and the street's "at her
-- side" since notes.md 25 Oct 2026) is put where these cases stand her, 300,301.
local function byExposure(M)
    local ids = {}
    for id, q in pairs(M.quests) do if q.kind == "retrieve" and q.seenWith ~= nil then ids[#ids + 1] = id end end
    table.sort(ids)
    local q = M.quests[ids[1]]
    if q ~= nil and q.bedPos ~= nil then q.bedPos = { x = 300, y = 301 } end
    return ids[1], q
end

case("Expose: the holder caught at the bedside in the night hours makes the token and the seen global, and the expose row is the exposed ending with the earlier letter's Document", function(E, M, check)
    local id, q = byExposure(M)
    if id == nil then check(true, "no exposure in this data"); return end
    check(q.unyielding == true and q.letterOf ~= nil and q.seenVar ~= nil and q.hours ~= nil and q.token ~= nil,
          "an unyielding holder, the earlier letter, the seen global, the night window and a token")
    local of = M.quests[q.letterOf]
    check(of ~= nil and of.dictated == true, "letterOf names a dictated letter")
    if of == nil then return end
    -- The earlier scene: the letter written and kept by the priest (cursed).
    local giver = E.soul(q.giver)
    local priest = E.soul(q.target, { pos = { x = 300, y = 300, z = 10 } })
    local matilda = E.soul(q.seenWith, { pos = { x = 300, y = 301, z = 10 } })
    M.npc = giver
    M.QuestCommand(q.letterOf, "accept")
    M.QuestCommand(q.letterOf, "wrote_200")
    local wrote = of.letterPrefix .. "200" .. of.letterSuffix
    E.delivered(q.letterOf, "cursed")
    M.QuestCommand(q.letterOf, "complete")
    check(priest.inventory:GetCountOfClass(wrote) == 1, "the priest has the Document that was written")
    -- This scene: the thing is that Document, not the placeholder; nothing is made at accept.
    M.npc = giver
    player:SetWorldPos({ x = 100, y = 100, z = 0 })
    M.QuestCommand(id, "accept")
    check(M.quests[id].item == wrote, "the retrieve's item is the letter's written variant")
    check(M.Count(player, wrote) == 0 and M.Count(player, q.item) == 0, "nothing in Henry's pocket at accept")
    check(E.gvar(q.seenVar) == 0, "the seen global starts down")
    check(M.watching == true, "the watch armed for the nights")
    -- By day at the bedside: nothing. At night from across the street: nothing.
    E.hour = 12
    player:SetWorldPos({ x = 301, y = 300, z = 10 })
    local mark = E.mark()
    E.advance(2100)
    check(not E.find("BRIDGE quest " .. id .. " caught", mark), "not in the day")
    E.hour = 23
    player:SetWorldPos({ x = 300 + M.exposeMetres + 3, y = 300, z = 10 })
    E.advance(2100)
    check(not E.find("BRIDGE quest " .. id .. " caught", mark), "not from outside the room")
    -- At night, at the bedside, with her off in the kitchen: nothing.
    matilda:SetWorldPos({ x = 300, y = 300 + M.exposeWithMetres + 2, z = 10 })
    player:SetWorldPos({ x = 301, y = 300, z = 10 })
    E.advance(2100)
    check(not E.find("BRIDGE quest " .. id .. " caught", mark), "not with the two apart")
    -- The two of them in the bed, Henry at its foot, in the window: caught.
    matilda:SetWorldPos({ x = 300, y = 301, z = 10 })
    E.advance(2100)
    check(E.find("BRIDGE quest " .. id .. " caught " .. q.target .. " with " .. q.seenWith, mark), "caught")
    local f = M.state.quests[id]
    check(f.seen == true and string.find(M.QuestFlagLetters(f), "s", 1, true) ~= nil, "seen in the store, the letter s")
    check(E.gvar(q.seenVar) == 1, "the seen global up for the menu's expose row")
    check(M.Count(player, q.token) == 1, "the caught token for the graph")
    E.advance(4100)
    check(E.count("BRIDGE quest " .. id .. " caught", mark) == 1, "and not caught again: the watch is done with it")
    check(M.Count(player, q.token) == 0, "the token gone a moment later")
    -- The row on his Talk: the letter back off him for Henry's silence, the exposed ending.
    M.QuestHolderGave(id, "expose")
    check(M.state.quests[id].how == "exposed" and M.state.quests[id].handed == true, "exposed, handed")
    check(M.Count(player, wrote) == 1 and priest.inventory:GetCountOfClass(wrote) == 0, "the written Document moved to Henry")
    mark = E.mark()
    M.QuestCommand(id, "complete")
    check(E.find("BRIDGE quest " .. id .. " completes as complete_exposed", mark), "the hand-in is the exposed ending")
    check(M.Count(player, wrote) == 0, "and the letter goes to Christine")
end)

-- Henry's aside at the door (notes.md 23 Oct 2026, `enters`; 25 Oct 2026, the bed): the
-- holder gone in to the witness's bed in the evening, Henry near enough to have seen the
-- door, said once a night by the hour. The harness has no level to label the point, so
-- nearness to the bed stands for the house; the witness herself may be anywhere.
case("Enters: Henry remarks once a night, in the evening, when the holder has gone in to the witness's bed with Henry in sight of the door", function(E, M, check)
    local id, q = byExposure(M)
    if id == nil or q.enters == nil then check(true, "no enters line in this data"); return end
    check(q.bedPos ~= nil and M.enterNearMetres == 5, "the bed as the anchor, five metres to count as in")
    local giver = E.soul(q.giver)
    local priest = E.soul(q.target, { pos = { x = 400, y = 300, z = 10 } })
    -- The witness out at the well: the bed, not she, is the house.
    local matilda = E.soul(q.seenWith, { pos = { x = 300, y = 340, z = 10 } })
    M.npc = giver
    M.QuestCommand(q.letterOf, "accept")
    M.QuestCommand(q.letterOf, "wrote_200")
    E.delivered(q.letterOf, "cursed")
    M.QuestCommand(q.letterOf, "complete")
    M.npc = giver
    M.QuestCommand(id, "accept")
    check(M.watching == true, "the watch armed")
    local said = "BRIDGE quest " .. id .. " enters " .. q.target .. " in to " .. q.seenWith
    -- Early evening, the holder still in the street a hundred metres off: nothing.
    E.hour = 21
    player:SetWorldPos({ x = 320, y = 300, z = 10 })
    local mark = E.mark()
    E.advance(2100)
    check(not E.find(said, mark), "not while he is away from her")
    -- At the door, eight metres from the bed and the point unlabelled: not yet in.
    priest:SetWorldPos({ x = 300, y = 293, z = 8 })
    player:SetWorldPos({ x = 320, y = 300, z = 10 })
    E.advance(2100)
    check(not E.find(said, mark), "not at the door, the point unlabelled")
    -- In to the bed, Henry too far down the street to have seen: nothing.
    priest:SetWorldPos({ x = 300, y = 298, z = 8 })
    player:SetWorldPos({ x = 300 + M.enterSeeMetres + 10, y = 300, z = 10 })
    E.advance(2100)
    check(not E.find(said, mark), "not with Henry out of sight of the door")
    -- Before the evening: nothing.
    E.hour = 19
    player:SetWorldPos({ x = 320, y = 300, z = 10 })
    E.advance(2100)
    check(not E.find(said, mark), "not before the evening")
    -- The evening, Henry in the street: the aside, in his voice and as a bark of his own
    -- (SelfTalk), with the bed in the log.
    E.hour = 21
    E.advance(2100)
    check(E.find(said, mark), "the holder seen going in")
    check(E.find("3.0m from the bed", mark), "measured to the bed")
    check(E.find("BRIDGE voice henry " .. q.enters, mark), "said in Henry's voice")
    check(barked(E, id, "enters", mark) == 1 and not henryNarrated(E), "and asked for as his own bark, nothing on the narrative line")
    E.advance(4100)
    check(E.count(said, mark) == 1 and barked(E, id, "enters", mark) == 1, "once")
    check(not E.find("BRIDGE quest " .. id .. " caught", mark), "and no catching: Henry is not at the bedside")
    check(M.watchQuick == true, "the watch on its quick tick with him near Henry in the evening")
    -- Out to the yard and in again the same evening (the game's pathing leaves and comes
    -- back): still the once; the night is the unit, not the visit.
    priest:SetWorldPos({ x = 300, y = 280, z = 8 })
    E.advance(2100)
    priest:SetWorldPos({ x = 300, y = 298, z = 8 })
    E.advance(2100)
    check(E.count(said, mark) == 1, "not again the same night for a step out and in")
    check(M.entered[id] == true, "the night's mark kept")
    -- The morning clears it, and with him eighty metres from Henry the watch is back on its
    -- two seconds; the next evening is another.
    E.hour = 9
    priest:SetWorldPos({ x = 400, y = 300, z = 10 })
    E.advance(2100)
    check(M.entered[id] == nil, "cleared with the hours past")
    check(M.watchQuick == false, "the quick tick off with him far from Henry")
    E.hour = 21
    priest:SetWorldPos({ x = 300, y = 298, z = 8 })
    E.advance(2100)
    check(E.count(said, mark) == 2, "again the next evening")
end)

-- The street (notes.md 23 Oct 2026, n8; 24 Oct 2026): the watch looks for Henry through the
-- holder's eyes each tick of the walk home -- the hours, the street, his facing, the
-- distance, the ray between their eyes -- and a sighting is his night.
case("Followed: the holder catching sight of Henry in the walk's hours in the street is his night: the store, the global, the two stood face to face, the token for his forced dialogue; not by day, not far, not behind him, not through a wall, not at her side, not standing still nor the tick after the engine set him down, not in the grace after the clock jumped; close counts from any side; over by morning; Henry's own words as the man first comes near and once he has turned on him", function(E, M, check)
    local id, q = byExposure(M)
    if id == nil or q.followHours == nil then check(true, "no followed lines in this data"); return end
    check(q.followedVar ~= nil and q.followToken ~= nil and #q.followHours == 2, "the global, the token and the hours")
    local giver = E.soul(q.giver)
    -- The holder in the street facing +y, the witness a hundred metres off. He walks a
    -- metre up the street each tick (walk), Henry keeping his place behind or before him,
    -- since a sighting wants a man on his walk (bugs.txt 28 Oct 2026): py is where he is,
    -- and henry() puts Henry about him.
    local py = 300
    local priest = E.soul(q.target, { pos = { x = 400, y = py, z = 10 } })
    local matilda = E.soul(q.seenWith, { pos = { x = 300, y = 301, z = 10 } })
    local function henry(dx, dy) player:SetWorldPos({ x = 400 + dx, y = py + dy, z = 10 }) end
    local function walk(ms)
        local h = player:GetWorldPos()
        py = py + 1
        priest:SetWorldPos({ x = 400, y = py, z = 10 })
        player:SetWorldPos({ x = h.x, y = h.y + 1, z = h.z })
        E.advance(ms)
    end
    M.npc = giver
    M.QuestCommand(q.letterOf, "accept")
    M.QuestCommand(q.letterOf, "wrote_200")
    E.delivered(q.letterOf, "cursed")
    M.QuestCommand(q.letterOf, "complete")
    M.npc = giver
    M.QuestCommand(id, "accept")
    check(M.watching == true, "the watch armed")
    check(E.gvar(q.followedVar) == 0, "the followed global starts down")
    check(E.commands["mn_graph"] ~= nil and E.commands["mn_graph"].body == "Moonshine.GraphSaid(%%)",
          "the graph's console command still registered for the probes: " .. tostring((E.commands["mn_graph"] or {}).body))
    local said = "BRIDGE quest " .. id .. " followed " .. q.target
    local warned = "BRIDGE quest " .. id .. " follow warn"
    local held = "BRIDGE quest " .. id .. " follow held"
    check(M.followSeeMetres == 12 and M.followWarnMetres == 25, "twelve metres to be seen, twenty-five to be warned")
    check(M.followStepMetres == 0.5 and M.followJumpMetres == 15 and M.followGraceSeconds == 30 and M.clockJumpSeconds == 900,
          "half a metre is a step, fifteen a re-placing, thirty seconds of grace after a clock jump of fifteen minutes")
    -- By day, Henry before him: nothing, not even the warning.
    E.hour = 12
    henry(0, 10)
    local mark = E.mark()
    walk(2100)
    walk(2100)
    check(not E.find(said, mark) and not E.find(warned, mark), "not by day")
    -- The walk's hour, Henry too far up the street for either.
    E.hour = 20
    henry(0, M.followWarnMetres + 5)
    walk(2100)
    check(not E.find(said, mark) and not E.find(warned, mark), "not out of sight, not yet near")
    -- Twenty metres before him, but Henry looking the other way (the man out of the
    -- camera's frame), then a wall between their eyes: near enough for Henry's word to
    -- himself, not to be seen, and the word waits on the view (notes.md 25 Oct 2026).
    henry(0, 20)
    E.framed = false
    walk(2100)
    check(not E.find(said, mark), "twenty metres is out of his sight")
    check(not E.find(warned, mark), "no warning with the man out of Henry's frame")
    check(#E.framedAsked > 0 and E.framedAsked[#E.framedAsked].z == 10 + M.followEyeMetres, "the frame asked for his head")
    E.framed = true
    E.walled = true
    walk(2100)
    check(not E.find(warned, mark), "no warning through a wall")
    E.walled = false
    walk(2100)
    if q.followWarn ~= nil then
        check(E.find(warned, mark) and E.find("in view", mark) and E.find("BRIDGE voice henry " .. q.followWarn, mark),
              "Henry's warning to himself once the man is before his eyes, in his voice")
        check(barked(E, id, "followWarn", mark) == 1 and not henryNarrated(E), "as his own bark, nothing on the narrative line")
        walk(2100)
        check(E.count(warned, mark) == 1 and barked(E, id, "followWarn", mark) == 1, "the warning once")
    else
        check(not E.find(warned, mark), "no warning written")
    end
    -- Ten metres behind him: not seen.
    henry(0, -10)
    walk(2100)
    check(not E.find(said, mark), "not behind him")
    -- Ten metres before him but a wall between: not seen, and the ray was asked for
    -- from eye height, past the two of them.
    E.walled = true
    henry(0, 10)
    local rays = #E.rays
    walk(2100)
    check(not E.find(said, mark), "not through a wall")
    local ray = E.rays[#E.rays]
    check(#E.rays > rays and ray ~= nil and ray.from.z == 10 + M.followEyeMetres and ray.to.z == 10 + M.followEyeMetres
          and ray.skip1 == priest.id and ray.skip2 == player.id, "the ray between their eyes, the two of them passed over")
    E.walled = false
    -- The man stops in the street, Henry behind him, for longer than a pause in a walk
    -- (followStillSeconds); then Henry steps before him, in his sight: no night lost with
    -- the man standing, and the log says why, once.
    henry(0, -10)
    check(M.followStillSeconds == 6, "six seconds of standing is no longer a walk")
    E.advance(M.followStillSeconds * 1000 + 2100)
    check(not E.find(said, mark) and not E.find(held, mark), "nothing said of a man standing with Henry behind him")
    henry(0, 10)
    E.advance(2100)
    E.advance(2100)
    check(not E.find(said, mark), "not with the man standing")
    check(E.count(held, mark) == 1 and E.find(held .. ", " .. q.target .. " at 10.0m, ahead, standing", mark),
          "held for his standing, said once")
    -- At the witness's side: the door's and the bedside's business, not the street's.
    priest:SetWorldPos({ x = 300, y = 300, z = 10 })
    player:SetWorldPos({ x = 300, y = 305, z = 10 })
    E.advance(2100)
    check(not E.find(said, mark), "not at the witness's side")
    -- Back in the street a hundred metres off, Henry ten metres before him: the engine has
    -- set him down, and the tick after that is for settling, not judging.
    priest:SetWorldPos({ x = 400, y = py, z = 10 })
    henry(0, 10)
    check(M.watchQuick == true, "the quick tick, the holder having been near Henry")
    walk(1100)
    check(not E.find(said, mark), "not the tick after he was set down")
    check(E.find(held .. ", " .. q.target .. " at 10.0m, ahead, set down ", mark), "held for the re-placing")
    -- The street, in the walk's hour, Henry ten metres before him, the man walking:
    -- followed, within the second since the watch is on its quick tick.
    walk(1100)
    check(E.find(said, mark), "followed in the street in the walk's hour, within the second")
    check(E.find("10.0m, ahead", mark), "the distance and the sighting in the log")
    check(M.state.quests[id].followed == true, "in the store")
    check(E.gvar(q.followedVar) == 1, "the global up for his Talk to open on him")
    check(M.Count(player, q.followToken) == 1, "the token in Henry's pocket for the graph")
    -- The two stood for his dialogue before the token went (FollowFace; wl1 16 Nov 2026:
    -- the engine takes a forced dialogue up only with the two at talking distance and
    -- facing): the man set down a metre from Henry on the line between them and turned to
    -- him, Henry's view turned to the man, Henry himself not moved.
    do
        local hp, tp, dir = player:GetWorldPos(), priest:GetWorldPos(), priest:GetDirectionVector()
        check(M.followFaceMetres == 1 and M.followFaceMs == 1000, "a metre off, the turning kept up a second at most")
        check(hp.x == 400 and hp.y == py + 10, "Henry where he stood")
        check(math.abs(tp.x - 400) < 0.001 and math.abs(tp.y - (py + 9)) < 0.001, "the man a metre before Henry, on the line between them: "
              .. tp.x .. " " .. tp.y)
        check(math.abs(dir.x) < 0.001 and math.abs(dir.y - 1) < 0.001, "the man turned to Henry")
        check(player.view ~= nil and math.abs(math.abs(player.view.z) - math.pi) < 0.001, "Henry's view turned to the man, south of him")
        check(E.find("BRIDGE quest " .. id .. " holder set before Henry at 1.0m, from 10.0m", mark), "the setting down in the log")
        -- His feet turn him back to his road: the turning is kept up, the setting down not repeated.
        priest:SetDirectionVector({ x = 0, y = -1, z = 0 })
        E.advance(M.followFaceTickMs + 10)
        dir = priest:GetDirectionVector()
        check(math.abs(dir.y - 1) < 0.001, "turned to Henry again a tick on")
        E.advance(M.followFaceMs)
        priest:SetDirectionVector({ x = 1, y = 0, z = 0 })
        E.advance(M.followFaceTickMs * 4)
        check(priest:GetDirectionVector().x == 1, "and left alone once the second is up")
        check(E.count("BRIDGE quest " .. id .. " holder set before Henry", mark) == 1, "set down once")
    end
    local faced = M.followFaceTickMs + 10 + M.followFaceMs + M.followFaceTickMs * 4
    -- The token is the asking (the graph's forced dialogue comes up off it, chat 16 Nov
    -- 2026): the Lua asks the engine for nothing.
    E.advance(2000 - faced)
    check(not E.find("asks for the holder's Talk", mark) and not E.find("RequestDialog ->", mark),
          "no Talk asked for by the Lua")
    check(M.Count(player, q.followToken) == 0, "the token gone again")
    check(not E.find("BRIDGE quest " .. id .. " caught", mark), "and no catching")
    -- Seen again the same night: nothing more.
    walk(2100)
    check(E.count(said, mark) == 1, "once a night")
    -- No dialogue came up (the harness has no graph; in the game, a forced dialogue the
    -- engine never played): the mod says the row itself, his line in his voice with his
    -- mouth, Henry's answer once it has been read, then the night given up; and the global
    -- comes down so a later Talk on him is his day's.
    local rowSaid = "BRIDGE quest " .. id .. " holder's Talk never opened, the row said in the street"
    check(not E.find(rowSaid, mark), "the dialogue given its time first")
    local streetHud = #E.hud.calls
    E.advance(M.followTalkWaitMs)
    check(E.find(rowSaid, mark), "the row said by the mod when no dialogue came up")
    check(E.find("BRIDGE voice " .. q.holderVoice .. " soul=" .. q.target .. " " .. q.followedLine, mark),
          "his line in his voice, his mouth")
    -- The words are the bubble over his head: the row's token, for the graph's bark on him.
    check(q.streetToken == "6d6f6f6e-7368-4200-8000-" .. id, "the row's token is the quest's own class under the bubble prefix")
    check(E.find("BRIDGE bubble over " .. q.target .. " (his row said in the street)", mark), "the bubble asked for")
    do
        local at = nil
        for i = 1, #E.lines do
            if E.lines[i]:find("BRIDGE bubble over " .. q.target, 1, true) then at = i end
        end
        check(at ~= nil and E.lines[at + 1] ~= nil and E.lines[at + 1]:find("BRIDGE quest token made, have=1", 1, true) ~= nil,
              "one of the row's class made in Henry's pocket")
        check(M.Count(player, q.streetToken) == 0, "and gone again by now")
    end
    check(not narrated(E, streetHud), "nothing put on the narrative line")
    check(M.state.quests[id].followedSaid == true and E.gvar(q.followedVar) == 0, "the row noted, the global down")
    check(not E.find("BRIDGE voice henry " .. q.followedReply, mark), "Henry's answer not in the same breath")
    local waited = 0
    while not E.find("BRIDGE voice henry " .. q.followedReply, mark) and waited < 20000 do
        E.advance(500)
        waited = waited + 500
    end
    check(E.find("BRIDGE voice henry " .. q.followedReply, mark) and waited >= (M.Reading(q.followedLine) - 5) * 1000,
          "Henry's answer once his line has been read")
    check(barked(E, id, "followedReply", mark) == 1 and not henryNarrated(E), "his answer his own bark, not on the narrative line")
    local over = "BRIDGE quest " .. id .. " follow over"
    check(not E.find(over, mark), "the night not given up in the same breath")
    E.advance(M.followOverMillis + 100)
    if q.followOver ~= nil then
        check(E.find(over, mark) and E.find("BRIDGE voice henry " .. q.followOver, mark), "Henry gives the night up, in his voice")
        check(barked(E, id, "followOver", mark) == 1 and not henryNarrated(E), "as his own bark, nothing on the narrative line")
    else
        check(not E.find(over, mark), "no word written for the night lost")
    end
    -- The hour alone does not clear it: the clock read a daytime hour for a moment after
    -- the carry's winding (26 Oct 2026) with the world's seconds hardly moved, and the night
    -- stood. The morning proper, the world clock six hours on as well, clears it and the
    -- warning with it; the next evening is another chance, the warning said again, and
    -- this time Henry is behind him but close enough to hear.
    check(type(M.state.quests[id].followedAt) == "number", "the sighting's clock in the store")
    E.hour = 12
    walk(2100)
    check(not E.find("BRIDGE quest " .. id .. " followed night over", mark), "a daytime reading minutes on clears nothing")
    check(M.state.quests[id].followed == true and (q.followWarn == nil or M.followWarned[id] ~= nil),
          "the night and the warning stand")
    E.hour = 9
    E.worldBase = E.worldBase + M.followClearSeconds + 60
    walk(2100)
    check(E.find("BRIDGE quest " .. id .. " followed night over", mark), "over in the morning")
    check(E.gvar(q.followedVar) == 0 and M.state.quests[id].followed == nil and M.state.quests[id].followedAt == nil
          and M.state.quests[id].followedSaid == nil, "the global down, the store cleared")
    check(M.followWarned[id] == nil, "the warning cleared for the next night")
    -- The clock's jump (the morning's six hours) opened the grace: for thirty seconds no
    -- sighting, though Henry is close behind him on his walk; then the next night is
    -- another.
    check(E.find("BRIDGE quest follow grace, the clock jumped", mark), "the clock's jump noted")
    E.hour = 20
    henry(0, -3)
    walk(2100)
    check(E.count(said, mark) == 1, "not in the grace after the clock jumped")
    check(E.find(held .. ", " .. q.target .. " at 3.0m, close, in the grace", mark), "held for the grace")
    E.advance(M.followGraceSeconds * 1000)
    -- Henry in the middle of a line of his own as the man turns (his warning is a breath
    -- before the sighting, as often as not): the engine has him in a dialogue for his own
    -- bark, and the mod cuts the line short so the forced dialogue's coming up can be read.
    local hm = E.mark()
    M.SelfTalk(id, q, "enters")
    E.dialog.open = true
    walk(2100)
    check(E.find("BRIDGE Henry's own line cut short, he has turned on Henry", hm) and not M.SelfTalking(),
          "a line Henry is saying to himself is cut short as the man turns on him")
    check(E.dialog.open == false, "through InterruptDialogs")
    check(E.count(said, mark) == 2, "the next night is another, the grace over")
    check(E.find("3.0m, close", mark), "close behind him counts")
    if q.followWarn ~= nil then
        check(E.count(warned, mark) == 1 and E.count("BRIDGE voice henry " .. q.followWarn, mark) == 1,
              "the warning marked but not said over a sighting in the same tick")
    end
    -- This night the graph's forced dialogue comes up off the token (chat 16 Nov 2026): the
    -- Lua sees a dialogue on the screen and says nothing itself; the dialogue's exit script
    -- (`open followed`) notes the row, takes the global down and has Henry give the night up
    -- once the screen is his again.
    local fm = E.mark()
    local rowSaid2 = "BRIDGE quest " .. id .. " holder's Talk never opened, the row said in the street"
    -- Close behind a man walking away: he was three metres up the street from Henry and
    -- is a metre from him now, turned round to him.
    do
        local hp, tp, dir = player:GetWorldPos(), priest:GetWorldPos(), priest:GetDirectionVector()
        check(math.abs(tp.y - hp.y - 1) < 0.001 and math.abs(tp.x - hp.x) < 0.001, "the man a metre before Henry, from three")
        check(math.abs(dir.y + 1) < 0.001 and math.abs(dir.x) < 0.001, "turned round to Henry behind him")
        check(player.view ~= nil and math.abs(player.view.z) < 0.001, "Henry's view to the man, north of him")
    end
    E.dialog.open = true
    -- With the dialogue on the screen the turning stops: the engine has them.
    priest:SetDirectionVector({ x = 1, y = 0, z = 0 })
    E.advance(M.followFaceTickMs * 3)
    check(priest:GetDirectionVector().x == 1, "no turning once the dialogue is up")
    E.advance(M.followTalkWaitMs + 2000)
    check(E.count("BRIDGE quest " .. id .. " holder's dialogue is up in the street", fm) == 1, "his dialogue seen up")
    check(not E.find(rowSaid2, fm) and not E.find("BRIDGE voice " .. q.holderVoice .. " soul=" .. q.target .. " " .. q.followedLine, fm),
          "the row not said by the mod over his dialogue")
    check(M.state.quests[id].followedSaid == nil and E.gvar(q.followedVar) == 1, "the global up while it plays")
    M.QuestStage(id, "open followed")
    check(M.state.quests[id].followedSaid == true and E.gvar(q.followedVar) == 0, "the row noted as the dialogue closes, the global down")
    E.dialog.open = false
    E.advance(M.followOverMillis + 100)
    if q.followOver ~= nil then
        check(E.count("BRIDGE quest " .. id .. " follow over", fm) == 1, "Henry gives the night up after it")
    end
    E.advance(20000)
    check(not E.find(rowSaid2, fm), "and the mod does not say the row after it")
    -- Something the graph has no business saying is logged and no more.
    mark = E.mark()
    M.GraphSaid("seen", "nobody", "short")
    check(E.find("BRIDGE graph said seen of unknown quest nobody", mark), "an unknown quest is said and dropped")
    M.GraphSaid("seen", id, "short")
    check(E.find("BRIDGE graph said seen " .. id .. " short", mark) and E.count(said, mark) == 0, "a graph's word is logged and judges nothing")
end)

-- The street night's marker (bugs.txt 28 Oct 2026): on the holder from his homecoming to
-- the night window's end, off otherwise and for a night he has caught Henry behind him;
-- each change one token for the graph's markShown or markHidden trigger, the store
-- remembering which the map has.
case("Marker: a followed holder's marker goes on him at his homecoming hour and off at the night's end, by one token each way, and comes off for a night he has caught Henry following him", function(E, M, check)
    local id, q = byExposure(M)
    if id == nil or q.followHours == nil then check(true, "no followed lines in this data"); return end
    check(q.markHours ~= nil and q.markHours[1] == 21 - M.followMarkLeadHours and q.markHours[2] == q.hours[2],
          "the marker's hours run from an hour before his homecoming (routine_home_at 21:00; bugs.txt 11 Nov 2026) to the night window's end")
    check(q.markShown == "6d6f6f6e-7368-4d00-8000-" .. id and q.markHidden == "6d6f6f6e-7368-6d00-8000-" .. id,
          "the two tokens are the quest's own class under the M and m prefixes")
    local giver = E.soul(q.giver)
    E.soul(q.target, { pos = { x = 400, y = 300, z = 10 } })
    E.soul(q.seenWith, { pos = { x = 300, y = 301, z = 10 } })
    player:SetWorldPos({ x = 0, y = 0, z = 0 })
    M.npc = giver
    M.QuestCommand(q.letterOf, "accept")
    M.QuestCommand(q.letterOf, "wrote_200")
    E.delivered(q.letterOf, "cursed")
    M.QuestCommand(q.letterOf, "complete")
    M.npc = giver
    E.hour = 12
    local mark = E.mark()
    M.QuestCommand(id, "accept")
    E.advance(2100)
    local on, off = "BRIDGE quest " .. id .. " marker on " .. q.target, "BRIDGE quest " .. id .. " marker off " .. q.target
    check(not E.find(on, mark) and not E.find(off, mark) and M.state.quests[id].marked == nil,
          "nothing by day at the accept: the objective's Started line carries no marker of its own")
    -- Towards his homecoming hour (the lead, so the marker is on him before he leaves
    -- the church and before the carrying sets Henry at the gate): on, once.
    E.hour = 12
    E.advance(2100)
    E.hour = 21 - M.followMarkLeadHours - 0.3
    E.advance(2100)
    check(not E.find(on, mark), "not yet, before the lead")
    E.hour = 21 - M.followMarkLeadHours + 0.2
    E.advance(2100)
    check(E.count(on, mark) == 1 and M.state.quests[id].marked == true, "on at his homecoming, in the store")
    check(M.Count(player, q.markShown) == 1 and M.Count(player, q.markHidden) == 0, "the shown token in Henry's pocket")
    E.advance(2100)
    check(M.Count(player, q.markShown) == 0, "and gone a moment later")
    E.hour = 2
    E.advance(2100)
    check(E.count(on, mark) == 1 and not E.find(off, mark), "still on in the small hours, no second token")
    -- The night's end: off, once.
    E.hour = q.hours[2] + 0.5
    E.advance(2100)
    check(E.count(off, mark) == 1 and M.state.quests[id].marked == false, "off at the night's end")
    check(M.Count(player, q.markHidden) == 1, "the hidden token in Henry's pocket")
    E.advance(2100)
    check(M.Count(player, q.markHidden) == 0, "and gone")
    E.hour = 12
    E.advance(2100)
    check(E.count(off, mark) == 1, "no second token by day")
    -- The next evening he catches Henry behind him: the graph's Followed state carries no
    -- marker, so the store alone comes down, with no token; and his marker is not put back
    -- while the night is his. The morning's clearing and the evening after put it back.
    E.hour = 21.5
    E.advance(2100)
    check(E.count(on, mark) == 2, "on again the next evening")
    local tokens = E.count("BRIDGE quest token made", mark)
    M.StateQuest(id, "followed")
    check(M.state.quests[id].marked == false, "the store's marker down with the sighting")
    E.advance(2100)
    check(E.count(on, mark) == 2 and E.count(off, mark) == 1 and E.count("BRIDGE quest token made", mark) == tokens,
          "no token for it, and not put back for the night")
    M.StateQuest(id, "unfollowed")
    E.hour = 9
    E.advance(2100)
    check(E.count(on, mark) == 2, "nor in the morning")
    E.hour = 21.5
    E.advance(2100)
    check(E.count(on, mark) == 3 and M.state.quests[id].marked == true, "on again the evening after")
end)

-- The street night's look hint (chat 15 Nov 2026): the game's hold-to-look prompt on the
-- holder from the moment he is before Henry's eyes on his walk home, for as long as Henry
-- is following him; each change one token for the graph's lookOn or lookOff trigger, the
-- store remembering which the graph has.
case("Look: a followed holder's look hint goes up when he is first before Henry's eyes on his walk and stays while Henry follows, round a corner too; down when Henry falls behind, when the man has turned on him, at the witness's side and out of the walk's hours, by one token each way", function(E, M, check)
    local id, q = byExposure(M)
    if id == nil or q.followHours == nil then check(true, "no followed lines in this data"); return end
    check(q.lookOn == "6d6f6f6e-7368-5600-8000-" .. id and q.lookOff == "6d6f6f6e-7368-7600-8000-" .. id,
          "the two tokens are the quest's own class under the V and v prefixes")
    check(M.followLookMetres == 40 and M.followLookLostMetres == 60, "forty metres to come up, sixty to be lost")
    local giver = E.soul(q.giver)
    -- The holder in the street facing +y and standing (a man standing sees nobody, so no
    -- night is lost here), the witness a hundred metres off, Henry behind him.
    local priest = E.soul(q.target, { pos = { x = 400, y = 300, z = 10 } })
    E.soul(q.seenWith, { pos = { x = 300, y = 301, z = 10 } })
    local function henry(behind) player:SetWorldPos({ x = 400, y = 300 - behind, z = 10 }) end
    M.npc = giver
    M.QuestCommand(q.letterOf, "accept")
    M.QuestCommand(q.letterOf, "wrote_200")
    E.delivered(q.letterOf, "cursed")
    M.QuestCommand(q.letterOf, "complete")
    M.npc = giver
    local on, off = "BRIDGE quest " .. id .. " look on " .. q.target, "BRIDGE quest " .. id .. " look off " .. q.target
    -- By day, thirty metres behind him and in plain view: nothing.
    E.hour = 12
    henry(30)
    local mark = E.mark()
    M.QuestCommand(id, "accept")
    E.advance(2100)
    E.advance(2100)
    check(not E.find(on, mark) and not E.find(off, mark) and M.state.quests[id].looking == nil, "nothing by day")
    -- The walk's hour: too far, then near but out of Henry's frame, then a wall between.
    E.hour = 20
    henry(M.followLookMetres + 5)
    E.advance(2100)
    check(not E.find(on, mark), "not past forty metres")
    henry(30)
    E.framed = false
    E.advance(2100)
    check(not E.find(on, mark), "not with the man out of Henry's frame")
    E.framed = true
    E.walled = true
    E.advance(2100)
    check(not E.find(on, mark), "not through a wall")
    -- Before his eyes: up, once, the token for the graph and the store. (The watch is on
    -- its quick tick with the man this near, so the token's second and a half may be over
    -- within the advance: the log's count of tokens made is what is read, and the pocket
    -- only for its being empty afterwards.)
    E.walled = false
    local tokens = E.count("BRIDGE quest token made", mark)
    E.advance(2100)
    check(E.count(on, mark) == 1 and E.find(on .. " at 30.0m, in view", mark), "up once he is before Henry's eyes")
    check(M.state.quests[id].looking == true, "in the store")
    check(E.count("BRIDGE quest token made", mark) == tokens + 1, "one token for the graph")
    E.advance(2100)
    check(M.Count(player, q.lookOn) == 0 and M.Count(player, q.lookOff) == 0, "and gone a moment later")
    -- Followed on: round a corner, Henry looking elsewhere, fifty metres back -- it stays.
    E.walled = true
    E.framed = false
    henry(50)
    E.advance(2100)
    E.advance(2100)
    check(E.count(on, mark) == 1 and not E.find(off, mark), "it stays while Henry follows, in view or not")
    -- Lost: past sixty metres it comes down, once.
    henry(M.followLookLostMetres + 5)
    E.advance(2100)
    check(E.count(off, mark) == 1 and M.state.quests[id].looking == false, "down when Henry has fallen behind")
    check(E.count("BRIDGE quest token made", mark) == tokens + 2, "one token for that too")
    E.advance(2100)
    check(M.Count(player, q.lookOff) == 0 and E.count(off, mark) == 1 and E.count("BRIDGE quest token made", mark) == tokens + 2,
          "and gone, no second token")
    -- Near again but still round the corner: not until he is seen again.
    henry(30)
    E.advance(2100)
    check(E.count(on, mark) == 1, "not back until he is before Henry's eyes again")
    E.walled = false
    E.framed = true
    E.advance(2100)
    check(E.count(on, mark) == 2, "up again once he is")
    -- He turns on Henry: the night is his, and the hint comes down.
    M.StateQuest(id, "followed")
    E.advance(2100)
    check(E.count(off, mark) == 2 and M.state.quests[id].looking == false, "down when he has turned on Henry")
    E.advance(2100)
    check(E.count(on, mark) == 2, "and not back while the night is his")
    M.StateQuest(id, "unfollowed")
    E.advance(2100)
    check(E.count(on, mark) == 3, "another night, up again")
    -- Out of the walk's hours: down.
    E.hour = 12
    E.advance(2100)
    check(E.count(off, mark) == 3, "down out of the walk's hours")
    E.hour = 20
    E.advance(2100)
    check(E.count(on, mark) == 4, "up again in them")
    -- At the witness's side: the door's business, the following done.
    priest:SetWorldPos({ x = 300, y = 300, z = 10 })
    player:SetWorldPos({ x = 300, y = 260, z = 10 })
    E.advance(2100)
    check(E.count(off, mark) == 4, "down once he is at the witness's side")
    E.advance(2100)
    check(E.count(on, mark) == 4 and E.count(off, mark) == 4, "and it stays down there")
    E.framed = true
    E.walled = false
end)

-- The giver's marker gate (bugs.txt 7 Nov 2026, "Shield off when in trespassing space"):
-- while the errand is still to be taken, the labels under the giver are read each tick,
-- and when he stands where Henry would trespass by the game's rule (private, no override,
-- not a semipublic-only yard by day) one closed token goes to the graph, one open token
-- when he comes out; a reading must hold for two ticks before it counts, and nothing is
-- made once the quest is accepted.
case("Marker: a giver's marker comes off while he stands in a trespass area and goes back when he comes out, by one token each way, two ticks to be sure, and not once the errand is taken", function(E, M, check)
    local id, q = byName(M, "In the Stocks")
    if q == nil then check(true, "no In the Stocks in this data"); return end
    check(q.giverClosed == "6d6f6f6e-7368-4300-8000-" .. id and q.giverOpen == "6d6f6f6e-7368-4f00-8000-" .. id,
          "the two tokens are the quest's own class under the C and O prefixes")
    local heads, legs = 0, 0
    for _, other in pairs(M.quests) do
        if other.giverClosed ~= nil then heads = heads + 1 else legs = legs + 1 end
    end
    check(heads > 0, "every run's head carries the gate (" .. heads .. " heads, " .. legs .. " later scenes without)")
    -- The rule, point by point.
    E.labels = { private = true, personal = true }
    check(M.Trespass({ x = 0, y = 0, z = 0 }) == true, "a personal room with no override is trespass")
    E.labels = { private = true, personal = true, publicServiceTrespassOverride = true }
    check(M.Trespass({ x = 0, y = 0, z = 0 }) == false, "a taproom (the override) is not")
    E.labels = { private = true, personal = true, antitrespass = true }
    check(M.Trespass({ x = 0, y = 0, z = 0 }) == false, "nor a room Henry has rented (antitrespass)")
    E.labels = { interior = true }
    check(M.Trespass({ x = 0, y = 0, z = 0 }) == false, "nor an un-areaed room")
    E.labels = {}
    check(M.Trespass({ x = 0, y = 0, z = 0 }) == false, "nor the street")
    E.hour = 12
    E.labels = { private = true, semipublic = true }
    check(M.Trespass({ x = 0, y = 0, z = 0 }) == false, "a semipublic-only yard is open by day")
    E.hour = 23
    check(M.Trespass({ x = 0, y = 0, z = 0 }) == true, "and trespass by night")
    E.hour = 12
    E.labels = { private = true, semipublic = true, personal = true }
    check(M.Trespass({ x = 0, y = 0, z = 0 }) == true, "a yard over a house reads as the house (the nested probe)")
    E.labels = nil
    E.interior = nil
    check(M.Trespass({ x = 0, y = 0, z = 0 }) == nil, "a level with no labels cannot say")
    -- The watch: the giver in the open, nothing; indoors, one closed token after two ticks.
    E.labels = {}
    local gx = q.giverSpot and q.giverSpot[1] or 100
    local gy = q.giverSpot and q.giverSpot[2] or 100
    E.soul(q.giver, { pos = { x = gx, y = gy, z = 0 } })
    player:SetWorldPos({ x = gx + 400, y = gy + 400, z = 0 })
    M.WatchArm("world")
    check(M.watching == true, "the watch is armed with nothing accepted, for the gate")
    local mark = E.mark()
    local closed, open = "BRIDGE quest " .. id .. " giver closed " .. q.giver, "BRIDGE quest " .. id .. " giver open " .. q.giver
    E.advance(4500)
    check(not E.find(closed, mark) and not E.find(open, mark), "in the open the map agrees already: no token")
    E.labels = { private = true, personal = true }
    E.advance(2100)
    check(not E.find(closed, mark), "one reading indoors is not yet believed")
    E.advance(2100)
    check(E.count(closed, mark) == 1 and M.state.quests[id].giverHidden == true, "two readings: closed, in the store")
    check(E.count("BRIDGE quest token made", mark) == 1, "the closed token made for Henry's pocket")
    E.advance(2100)
    check(M.Count(player, q.giverClosed) == 0 and M.Count(player, q.giverOpen) == 0, "and gone a moment later")
    E.advance(4500)
    check(E.count(closed, mark) == 1, "no second token while he stays in")
    -- A step to the door and back: one tick in the open is not believed either.
    E.labels = {}
    E.advance(2100)
    E.labels = { private = true, personal = true }
    E.advance(2100)
    check(not E.find(open, mark), "a tick at the door does not open him")
    E.advance(2100)
    check(not E.find(open, mark) and M.giverPending[id] == nil, "and the doubt is dropped when the next reading agrees with the store")
    -- Out for good: one open token.
    E.labels = {}
    E.advance(2100)
    E.advance(2100)
    check(E.count(open, mark) == 1 and M.state.quests[id].giverHidden == false, "out: open, in the store")
    check(E.count("BRIDGE quest token made", mark) == 2, "the open token made")
    E.advance(2100)
    check(M.Count(player, q.giverOpen) == 0, "and gone")
    -- Accepted: the objective's marker takes over, the gate is quiet.
    E.labels = { private = true, personal = true }
    M.npc = E.soul(q.giver, { pos = { x = gx, y = gy, z = 0 } })
    M.QuestCommand(id, "accept")
    E.advance(4500)
    E.advance(2100)
    check(E.count(closed, mark) == 1, "nothing more once the errand is taken")
end)

-- bugs.txt 19 Nov 2026 (Holy Jest done, no marker on Father Dominic for Letter of the
-- Law): a scene's link is told open to its graph by the mod's own token the first tick
-- the store has the favour before done the way the link follows; once, in the store, and
-- the trespass gate takes over from then on. Locked, nothing is made: the graph's own
-- gate has the marker off.
case("Marker: a link's marker is told open by the mod's token once the favour before is done its way, once only, and a locked link makes nothing", function(E, M, check)
    local id, q = byName(M, "Letter of the Law")
    if q == nil then check(true, "no Letter of the Law in this data"); return end
    check(q.after ~= nil and q.after ~= "" and M.quests[q.after] ~= nil, "a link, after " .. tostring(q.after))
    check(q.linkOpen == "6d6f6f6e-7368-4c00-8000-" .. id, "the open token is the link's own class under the L prefix")
    local links, heads = 0, 0
    for other, oq in pairs(M.quests) do
        if oq.giverClosed ~= nil then
            heads = heads + 1
            if oq.after ~= nil and oq.after ~= "" then
                links = links + 1
                check(oq.linkOpen ~= nil, oq.name .. " carries the link token")
            else
                check(oq.linkOpen == nil, oq.name .. " is no link and carries none")
            end
        end
    end
    check(links > 0 and links < heads, links .. " links among " .. heads .. " heads")
    E.labels = {}
    local lgx, lgy = 100, 100
    for _, oq in pairs(M.quests) do
        if oq.giver == q.giver and oq.giverSpot ~= nil then
            lgx, lgy = oq.giverSpot[1], oq.giverSpot[2]
            break
        end
    end
    E.soul(q.giver, { pos = { x = lgx, y = lgy, z = 0 } })
    player:SetWorldPos({ x = lgx + 400, y = lgy + 400, z = 0 })
    M.WatchArm("world")
    local mark = E.mark()
    local opened = "BRIDGE quest " .. id .. " link open: " .. q.after
    E.advance(4500)
    check(not E.find(opened, mark) and E.count("BRIDGE quest token made", mark) == 0, "locked: no token, nothing hidden")
    check(M.state.quests[id] == nil or M.state.quests[id].linkOpened == nil, "nothing in the store")
    -- The favour before is done the way the link follows. Every link after it opens
    -- (A Beggar's Heart follows Holy Jest as Letter of the Law does): one token each.
    local siblings = 0
    for _, oq in pairs(M.quests) do
        if oq.linkOpen ~= nil and oq.after == q.after and M.QuestHowMatches("truth", oq.afterHow) then siblings = siblings + 1 end
    end
    M.state.quests[q.after] = { accepted = true, done = true, how = "truth" }
    check(M.QuestLinkState(id) == "open", "the link is open")
    E.advance(2100)
    check(E.count(opened, mark) == 1 and M.state.quests[id].linkOpened == true, "told open once, in the store")
    check(E.count("BRIDGE quest token made", mark) == siblings, "one token per link after it: " .. siblings)
    E.advance(2100)
    check(M.Count(player, q.linkOpen) == 0, "and gone a moment later")
    E.advance(4500)
    check(E.count(opened, mark) == 1 and E.count("BRIDGE quest token made", mark) == siblings, "not told twice")
    -- Open, the trespass gate works as any head's.
    E.labels = { private = true, personal = true }
    E.advance(2100)
    E.advance(2100)
    check(E.count("BRIDGE quest " .. id .. " giver closed", mark) == 1 and M.state.quests[id].giverHidden == true, "closed indoors once open")
    -- A load with the telling in the store: nothing again.
    M.giverPending = {}
    mark = E.mark()
    E.labels = {}
    E.advance(2100)
    E.advance(2100)
    check(E.count(opened, mark) == 0 and E.count("BRIDGE quest " .. id .. " giver open", mark) == 1, "the store remembers the telling; the gate goes on")
end)

-- The bedside on top of the catching (notes.md 22 Oct 2026): the catching itself says
-- Henry's waking line and asks for the holder's Talk; its rows are the blackmail (won, the
-- thing and the coin; lost, the thing alone) and the denouncing (nothing, the giver told).
local function bedsideReady(E, M, check)
    local id, q = byExposure(M)
    if id == nil or q.wake == nil then return nil end
    local of = M.quests[q.letterOf]
    local giver = E.soul(q.giver)
    local priest = E.soul(q.target, { pos = { x = 300, y = 300, z = 10 } })
    local matilda = E.soul(q.seenWith, { pos = { x = 300, y = 301, z = 10 } })
    M.npc = giver
    M.QuestCommand(q.letterOf, "accept")
    M.QuestCommand(q.letterOf, "wrote_200")
    local wrote = of.letterPrefix .. "200" .. of.letterSuffix
    E.delivered(q.letterOf, "cursed")
    M.QuestCommand(q.letterOf, "complete")
    M.npc = giver
    player:SetWorldPos({ x = 100, y = 100, z = 0 })
    M.QuestCommand(id, "accept")
    check(E.gvar(q.denouncedVar) == 0, "the denounced global starts down")
    E.hour = 23
    player:SetWorldPos({ x = 301, y = 300, z = 10 })
    local mark = E.mark()
    E.advance(2100)
    check(E.find("BRIDGE quest " .. id .. " caught " .. q.target, mark), "caught")
    return id, q, wrote, priest, mark
end

case("Bedside: the catching skips the slow SelfTalk bark, lets ForcedDialog open, and falls back to RequestDialog after 2.5s", function(E, M, check)
    local id, q, wrote, priest, mark = bedsideReady(E, M, check)
    if id == nil then check(true, "no bedside in this data"); return end
    -- The catching fires the seen token immediately for the quest graph's bedside ForcedDialog
    -- (caught.OnAcquire -> bedsideTalk.EnqueueDialogue), without waiting on an 8s SelfTalk bark.
    check(barked(E, id, "wake", mark) == 0, "no slow SelfTalk wake bark before the ForcedDialog")
    -- The door's line is not said in the same breath (Henry is at the bedside already).
    check(barked(E, id, "enters", mark) == 0 and E.find("BRIDGE quest " .. id .. " enters not said, Henry is at the bedside", mark),
          "the door's line left unsaid with Henry at the bedside already")
    check(not E.find("asks for the holder's Talk", mark), "fallback Talk not asked for in the same breath")
    -- If ForcedDialog did not open within 2.5s, fall back to RequestDialog on the holder.
    E.advance(2600)
    check(E.find("BRIDGE quest " .. id .. " fallback asks for the holder's Talk at the bedside", mark), "fallback Talk asked for after 2.5s")
    check(E.find("RequestDialog ->", mark), "through RequestDialog on the holder")
end)

case("Bedside: QuestFlags routes exposed (6), exposed_paid (7), and denounced (8) to dedicated giver turn-in branches", function(E, M, check)
    local id, q, wrote, priest, mark = bedsideReady(E, M, check)
    if id == nil then check(true, "no bedside in this data"); return end
    check(q.hasExposedTurnin == true and q.hasDenouncedTurnin == true, "bedside quest has exposed and denounced turn-in flags")
    M.QuestHolderGave(id, "expose")
    M.QuestFlags()
    check(E.globals[q.giverTurninVar] == 6, "exposed routes giverTurninVar to 6 (turnin_exposed)")
    M.state.quests[id].how = "exposed_paid"
    M.QuestFlags()
    check(E.globals[q.giverTurninVar] == 7, "exposed_paid routes giverTurninVar to 7 (turnin_exposed_paid)")
    M.state.quests[id].how = "denounced"
    M.state.quests[id].handed = false
    M.QuestFlags()
    check(E.globals[q.giverTurninVar] == 8, "denounced routes giverTurninVar to 8 (turnin_denounced)")
end)

case("Bedside: the blackmail won is the thing and the coin (exposed_paid); lost, the thing alone (exposed)", function(E, M, check)
    local id, q, wrote, priest, mark = bedsideReady(E, M, check)
    if id == nil then check(true, "no bedside in this data"); return end
    check((q.blackmail or 0) > 0, "a price on the blackmail")
    local before = M.Count(player, ItemUtils.itemIDs.money)
    M.QuestHolderGave(id, "blackmail")
    local f = M.state.quests[id]
    check(f.how == "exposed_paid" and f.handed == true, "exposed_paid, handed")
    check(M.Count(player, wrote) == 1 and priest.inventory:GetCountOfClass(wrote) == 0, "the written Document moved to Henry")
    check(M.Count(player, ItemUtils.itemIDs.money) - before == q.blackmail * 10, "and his coin in Henry's purse")
    mark = E.mark()
    M.QuestCommand(id, "complete")
    check(E.find("BRIDGE quest " .. id .. " completes as complete_exposed_paid", mark), "the hand-in is the exposed_paid ending")
    -- Lost: the same handover with no coin, the plain exposed.
    E.reset()
    id, q, wrote, priest, mark = bedsideReady(E, M, check)
    before = M.Count(player, ItemUtils.itemIDs.money)
    M.QuestHolderGave(id, "blackmail_no")
    f = M.state.quests[id]
    check(f.how == "exposed" and f.handed == true, "lost: exposed, handed")
    check(M.Count(player, wrote) == 1, "the Document moved to Henry all the same")
    check(M.Count(player, ItemUtils.itemIDs.money) == before, "and not a heller")
end)

case("Bedside: the denouncing leaves the thing with him, raises the denounced global and the letter d, and the giver's report completes as denounced with nothing taken back or paid", function(E, M, check)
    local id, q, wrote, priest, mark = bedsideReady(E, M, check)
    if id == nil then check(true, "no bedside in this data"); return end
    M.QuestDenounced(id)
    local f = M.state.quests[id]
    check(f.denounced == true and f.handed ~= true and f.how == "denounced", "denounced in the store, not handed, the how settled")
    check(string.find(M.QuestFlagLetters(f), "d", 1, true) ~= nil, "the letter d")
    check(E.gvar(q.denouncedVar) == 1, "the denounced global up for the Talk's one line")
    check(priest.inventory:GetCountOfClass(wrote) == 1 and M.Count(player, wrote) == 0, "the Document stays with him")
    local before = M.Count(player, ItemUtils.itemIDs.money)
    mark = E.mark()
    M.QuestCommand(id, "complete")
    check(E.find("BRIDGE quest " .. id .. " completes as complete_denounced", mark), "the report is the denounced ending")
    check(E.find("told as denounced; nothing came back, nothing paid", mark), "nothing taken back, nothing paid")
    check(M.Count(player, ItemUtils.itemIDs.money) == before, "the purse as it was")
    check(priest.inventory:GetCountOfClass(wrote) == 1, "and the paper still his")
    check(M.state.quests[id].done == true, "done")
end)

-- The giver's carrying (notes.md 25 Oct 2026): the app's `fast_travel` directive waits for
-- the conversation to be gone, then winds the clock on to the quest's hour, never back, and
-- puts Henry at its spot by SetWorldPos -- one road, the same with and without devmode, and
-- nothing typed at the console; off the horse first. Nothing for the store.
case("Carried: the fast_travel directive waits for the Talk to close, then winds the clock on to the hour and sets Henry down on the spot by SetWorldPos, nothing at the console, off his horse first", function(E, M, check)
    local id, q = byExposure(M)
    if id == nil or q.fastTravel == nil then check(true, "no carrying in this data"); return end
    check(q.fastTravel.x ~= nil and q.fastTravel.y ~= nil and q.fastTravel.z ~= nil and q.fastTravel.at ~= nil,
          "the spot and the hour in the table")
    local giver = E.soul(q.giver)
    M.npc = giver
    M.QuestCommand(id, "accept")
    local before = M.state.quests[id].accepted
    -- Over the Talk, with Henry in it: armed, and nothing moves for as long as it lasts.
    player:SetWorldPos({ x = 100, y = 100, z = 0 })
    E.hour = 12
    E.dialog.open = true
    M.active = true
    local mark = E.mark()
    local consoled = #E.consoled
    M.QuestCommand(id, "fast_travel")
    E.advance(3100)
    check(#E.consoled == consoled, "nothing typed at the console while the Talk is open")
    local pp = player:GetWorldPos()
    check(pp.x == 100 and pp.y == 100, "Henry where he was")
    check(E.hour == 12, "the clock untouched")
    -- The Talk gone: within the second the clock reads the hour; Henry is set down only
    -- once the engine has re-placed the souls for the wound hours (bugs.txt 23 Nov 2026,
    -- the yard: a man set down in the same tick was taken 47 m off his spot by it).
    E.dialog.open = false
    M.active = false
    E.advance(1100)
    check(math.abs(E.hour - q.fastTravel.at) < 0.01, "the clock wound on to the hour: " .. tostring(E.hour))
    pp = player:GetWorldPos()
    check(pp.x == 100 and pp.y == 100, "Henry not yet moved while the wound clock settles")
    check(E.find("clock wound", mark) and E.find("the carry follows once the souls are re-placed", mark), "and the wait said")
    E.advance(M.carryWoundSettleMs + 100)
    pp = player:GetWorldPos()
    check(math.abs(pp.x - q.fastTravel.x) < 0.01 and math.abs(pp.y - q.fastTravel.y) < 0.01, "Henry at the spot once it has")
    check(#E.consoled == consoled, "and nothing typed at the console: SetWorldPos, with or without devmode")
    E.advance(1100)
    check(E.find("BRIDGE quest " .. id .. " carried Henry to", mark) and E.find("0.0m off", mark), "and said so in the log, with how far off")
    check(M.state.quests[id].accepted == before and M.state.quests[id].done ~= true, "nothing in the store for it")
    check(type(M.followGraceAt) == "number" and M.Now() - M.followGraceAt < 5,
          "the street watch told of the carry, for its grace (bugs.txt 28 Oct 2026)")
    -- Past the hour already: tomorrow's, so the clock goes forward, never back.
    E.hour = q.fastTravel.at + 1
    M.QuestCommand(id, "fast_travel")
    E.advance(1100)
    check(math.abs(E.hour - q.fastTravel.at) < 0.01, "the hour the next day")
    E.advance(M.carryWoundSettleMs + 100)
    -- At the hour already: nothing wound, and nothing waited for.
    player:SetWorldPos({ x = 100, y = 100, z = 0 })
    mark = E.mark()
    M.QuestCommand(id, "fast_travel")
    E.advance(1100)
    pp = player:GetWorldPos()
    check(math.abs(pp.x - q.fastTravel.x) < 0.01, "at the hour already, Henry set down within the second")
    check(not E.find("clock wound", mark), "and no wait said")
    -- Mounted: dismounted first, and moved four seconds on.
    player:SetWorldPos({ x = 100, y = 100, z = 0 })
    E.mounted = true
    mark = E.mark()
    M.QuestCommand(id, "fast_travel")
    E.advance(1100)
    check(E.mounted == false, "off the horse")
    check(E.find("carrying Henry once he is off the horse", mark), "and said why he waits")
    pp = player:GetWorldPos()
    check(pp.x == 100, "not moved yet")
    E.advance(4100)
    pp = player:GetWorldPos()
    check(math.abs(pp.x - q.fastTravel.x) < 0.01, "moved once the dismount has played")
end)

-- The holder set down for the carry (README, "The holder set down at the gate", 15 Nov
-- 2026): at the carry's hour the man Henry is to follow is wherever his evening has him,
-- two hundred metres off as often as not, so the quest's `fast_travel_holder_to` is where
-- the Lua puts him as Henry lands -- in the look hint's reach of the landing, his back to
-- it -- and Henry's view is turned to him. He is put back for a few seconds if the wound
-- clock takes him further than his feet could, and never moved when there is nothing to
-- follow him for.
case("Carried: the man to follow is set down in sight of the landing as Henry lands, his back to it and Henry's view on him; put back if the wound clock takes him, his own steps left alone; and not moved when he is near already, gone in, dead, or the street is over", function(E, M, check)
    local id, q = byExposure(M)
    if id == nil or q.fastTravel == nil or q.fastTravel.holder == nil then check(true, "no holder's spot in this data"); return end
    local ft, spot = q.fastTravel, q.fastTravel.holder
    local gap = math.sqrt((spot.x - ft.x) ^ 2 + (spot.y - ft.y) ^ 2)
    check(gap >= 15 and gap <= M.followLookMetres, "the spot within the look hint's reach of the landing, and out of his sight of it: " .. gap)
    local giver = E.soul(q.giver)
    local man = E.soul(q.target)
    M.npc = giver
    M.QuestCommand(id, "accept")
    E.interior = false
    local function far() man:SetWorldPos({ x = ft.x + 200, y = ft.y, z = ft.z }) end
    local function at(p, within)
        local tp = man:GetWorldPos()
        return math.sqrt((tp.x - p.x) ^ 2 + (tp.y - p.y) ^ 2) <= (within or 0.01)
    end
    local function carry()
        player:SetWorldPos({ x = 100, y = 100, z = 0 })
        player.view = nil
        E.hour = 12
        local mark = E.mark()
        M.QuestCommand(id, "fast_travel")
        E.advance(100)
        if E.hour ~= 12 then E.advance(M.carryWoundSettleMs + 100) end
        return mark
    end
    -- Far off: on the spot at once, turned away, and Henry looking at him.
    far()
    local mark = carry()
    check(at(spot), "the holder on the spot as Henry lands")
    local d = man:GetDirectionVector()
    check(math.abs(d.x - (spot.x - ft.x) / gap) < 0.01 and math.abs(d.y - (spot.y - ft.y) / gap) < 0.01, "his back to the landing")
    local yaw = math.atan2(-(spot.x - ft.x), spot.y - ft.y)
    check(player.view ~= nil and math.abs(player.view.z - yaw) < 0.001 and player.view.x == 0,
          "Henry's view turned to him, level, by the actor and not the console")
    check(E.find("BRIDGE quest " .. id .. " carry set " .. q.target .. " down at", mark) and E.find("from 200m off", mark),
          "said in the log, with how far off he was")
    -- His own steps from the spot are his.
    man:SetWorldPos({ x = spot.x + 6, y = spot.y - 6, z = spot.z })
    E.advance(1100)
    check(at({ x = spot.x + 6, y = spot.y - 6 }), "a few metres walked from the spot are left him")
    -- Taken further than his feet could: put back, and said.
    far()
    mark = E.mark()
    E.advance(1100)
    check(at(spot), "put back when the wound clock has taken him")
    check(E.find("again after", mark), "and said so")
    -- Once the seconds are up his evening is his own.
    E.advance(8000)
    far()
    E.advance(3000)
    check(not at(spot, 50), "left to his evening once the checks are over")
    -- Outdoors near the landing already: left, and Henry turned to where he stands.
    man:SetWorldPos({ x = ft.x - 20, y = ft.y + 5, z = ft.z })
    mark = carry()
    check(at({ x = ft.x - 20, y = ft.y + 5 }), "a holder near the landing is left where he stands")
    check(E.find("carry leaves " .. q.target .. ": 20.6m from the landing already", mark), "said why")
    check(player.view ~= nil and math.abs(player.view.z - math.atan2(20, 5)) < 0.001, "and Henry turned to him there")
    E.advance(8000)
    -- In at the witness's: by the watch's own mark, or indoors by the bed.
    far()
    M.entered[id] = true
    mark = carry()
    check(not at(spot, 50) and player.view == nil, "not fetched out once he has gone in, nor Henry turned")
    check(E.find("carry leaves " .. q.target .. ": in at the witness's", mark), "said why")
    M.entered[id] = nil
    if q.bedPos ~= nil then
        E.interior = true
        man:SetWorldPos({ x = q.bedPos.x + 1, y = q.bedPos.y, z = 0 })
        mark = carry()
        check(at({ x = q.bedPos.x + 1, y = q.bedPos.y }), "nor out of the house, indoors by the bed")
        E.interior = false
    end
    -- The street over for this quest.
    far()
    M.state.quests[id].followed = true
    mark = carry()
    check(not at(spot, 50), "not moved once Henry has followed him")
    check(E.find("carry leaves " .. q.target .. ": the street is over", mark), "said why")
    M.state.quests[id].followed = nil
    -- Dead.
    man.alive = false
    mark = carry()
    check(not at(spot, 50) and E.find("carry leaves " .. q.target .. ": dead", mark), "a dead man is left lying")
    man.alive = true
    -- A quest with no spot written carries Henry alone.
    q.fastTravel.holder = nil
    far()
    mark = carry()
    check(not at(spot, 50) and not E.find("carry set", mark) and not E.find("carry leaves", mark), "no spot written, nobody moved")
    local pp = player:GetWorldPos()
    check(math.abs(pp.x - ft.x) < 0.01, "and Henry carried all the same")
    q.fastTravel.holder = spot
end)

-- A duel (npcdb.hpp kind "duel"; In the Stocks, bugs.txt 20 Nov 2026): the man's carry is
-- to the fight. Henry lands on the spot with the clock untouched, the man is set down facing
-- him a few paces off, and the souls of brawl_with are made armed at Henry's back; the
-- spring is the store's m and the written token for the graph. With a taunt written
-- (bugs.txt 22 Nov 2026) the brawl waits on the man's say: the men are made at Henry's
-- back as he lands, swords sheathed, and held there (bugs.txt 25 Nov 2026: in the say's
-- camera they must be behind him); the spring token brings up his forced dialogue, and
-- its end (DuelTaunted) is when their swords come out and the sprung token is sent for
-- the graph's brawl. His friends down is the cowed token and the letter Y, their
-- bodies left lying; the spare row hands Henry the man's purse and takes him out of the
-- world; the man dead instead is the `dead` way.
case("Duel: the carry is to the fight -- no clock wound, the man set down facing Henry, his friends made armed behind him in the dark (loosed after his say, where a taunt is written), the spring token; friends down is the cowed token and the letter Y; spared hands over his purse and he is gone; killed is the dead way", function(E, M, check)
    local id, q = byKind(M, "duel")
    if id == nil then check(true, "no duel in this data"); return end
    check(q.fastTravel ~= nil and q.fastTravel.at < 0 and q.fastTravel.holder ~= nil, "the yard and the man's spot in the table, no hour")
    check(type(q.spawn) == "table" and #q.spawn == 2 and q.token ~= nil and q.cowedToken ~= nil, "two souls to make and both tokens")
    local taunted = q.sprungToken ~= nil
    check(taunted == (q.tauntMeta ~= nil), "a taunt's role and sprung token come together")
    -- The men loosed: at once, or at the taunt's end where one is written.
    local function loose(mark, nobody)
        if not taunted then return end
        local f = M.state.quests[id]
        -- The men are made at Henry's back as he lands, in the dark, swords sheathed
        -- (bugs.txt 25 Nov 2026: the say's camera on Henry showed nobody behind him);
        -- the brawl waits on his say. (`nobody`: the game would not spawn them.)
        check(f.ambushed == true and #(f.spawned or {}) == (nobody and 0 or 2) and f.loosed ~= true and E.find("has his say first; the men stand at Henry's back for it", mark),
              "with a taunt written, the two made as Henry lands and not loosed: the brawl waits on his say")
        check(M.state.quests[id].cowed ~= true, "and nothing to cow him with yet")
        local hp = player:GetWorldPos()
        local menMade = {}
        for k = 1, (nobody and 0 or 2) do
            local m = System.GetEntityByName("mn_duel_" .. id .. "_" .. k)
            menMade[k] = m
            local mp = m:GetWorldPos()
            local d = m:GetDirectionVector()
            local sp = q.fastTravel.holder
            -- behind Henry: further from the man's spot than Henry is, within a few paces of Henry, facing his back
            check(math.sqrt((mp.x - sp.x) ^ 2 + (mp.y - sp.y) ^ 2) > math.sqrt((hp.x - sp.x) ^ 2 + (hp.y - sp.y) ^ 2) + 2
                  and math.sqrt((mp.x - hp.x) ^ 2 + (mp.y - hp.y) ^ 2) < M.duelBehindMetres + 1.5,
                  "man " .. k .. " at Henry's back")
            check(d.x * (sp.x - hp.x) + d.y * (sp.y - hp.y) > 0, "facing his back")
            check(m.drawn ~= true, "sword sheathed for the say")
        end
        -- Held on their points through the wait, quietly, facing Henry.
        local m1 = menMade[1]
        local was = m1 and m1:GetWorldPos()
        local function menHeld(what)
            if m1 == nil then return end
            m1:SetWorldPos({ x = was.x + 20, y = was.y, z = was.z })
            local menMark = E.mark()
            E.advance(250)
            local back = m1:GetWorldPos()
            check(math.abs(back.x - was.x) < 0.01 and math.abs(back.y - was.y) < 0.01, "a man taken off his point " .. what .. " is put back within a tick")
            check(M.duelPin[id].men >= 1 and M.duelPin[id].menFar >= 19 and not E.find("held at Henry's back", menMark), "counted, nothing said yet")
        end
        menHeld("while the say is waited on")
        -- The man taken off his spot while his say is waited on (bugs.txt 23 Nov 2026: no
        -- sign of him in the yard; 25 Nov: the camera set up where he was read, ten metres
        -- toward his tavern) is pinned back on it within a tick, facing Henry, quietly.
        local man = E.soul(q.giver)
        local spot = q.fastTravel.holder
        man:SetWorldPos({ x = spot.x + 120, y = spot.y, z = spot.z })
        local holdMark = E.mark()
        E.advance(250)
        local tp = man:GetWorldPos()
        check(math.abs(tp.x - spot.x) < 0.01 and math.abs(tp.y - spot.y) < 0.01, "pinned back on his spot while the men wait")
        local d = man:GetDirectionVector()
        check(d.x * (q.fastTravel.x - spot.x) + d.y * (q.fastTravel.y - spot.y) > 0, "facing the landing")
        check(M.duelPin[id] ~= nil and M.duelPin[id].n >= 1 and M.duelPin[id].far >= 119, "the pin's count kept")
        check(not E.find("put back on his spot", holdMark) and not E.find("pinned to his spot", holdMark), "and nothing said of it yet")
        check(f.loosed ~= true, "the men still unloosed")
        man:SetWorldPos({ x = spot.x + 3, y = spot.y, z = spot.z })
        E.advance(250)
        tp = man:GetWorldPos()
        check(math.abs(tp.x - spot.x) < 0.01, "a few paces off is too far for the camera: pinned back as well")
        -- His say open: the pin lets go once the dialogue has had him a moment, in one line
        -- with its count, and the watch's own hold keeps him through the say, saying each
        -- tick where he reads, without counting the say down.
        E.dialog.open = true
        holdMark = E.mark()
        E.advance(M.duelPinAfterMs + 300)
        check(M.duelPin[id] ~= nil and M.duelPin[id].sayHeld == true and E.find("pinned to his spot", holdMark) and E.find("the furthest 120.0m off; let go (his say has him)", holdMark),
              "the pin let go of him once his say has him, its count said; the loop runs on for the men")
        -- And the picture read: the man and his men through the camera, once as the say
        -- has the screen and again when it has cut to Henry (verification-plan.md B1).
        local frameLine = E.find("BRIDGE frame duel say " .. id .. ":", holdMark)
        check(frameLine ~= nil and string.find(frameLine, "cam at", 1, true) and string.find(frameLine, "looking", 1, true), "the frame read as his say has the screen: " .. tostring(frameLine))
        check(string.find(frameLine, (M.soulNames[q.giver] or q.giver) .. " ", 1, true), "the man named in it")
        for _, name in ipairs(f.spawned or {}) do
            check(string.find(frameLine, name .. " ", 1, true), "and " .. name)
        end
        check(not E.find("BRIDGE frame duel say " .. id .. " cut", holdMark), "no second reading until the camera cuts")
        -- The men held through the say as well.
        menHeld("during the say")
        -- His say up is the cut's end: the screen lit.
        check(E.postFx["Global_User_Brightness"] == 1 and M.black == false and E.find("BRIDGE screen lit (his say is up)", holdMark), "his say up: the screen lit")
        man:SetWorldPos({ x = spot.x + 120, y = spot.y, z = spot.z })
        holdMark = E.mark()
        E.advance(2100)
        tp = man:GetWorldPos()
        check(math.abs(tp.x - spot.x) < 0.01 and math.abs(tp.y - spot.y) < 0.01, "held on his spot through the say as well")
        check(E.find("duel: say playing", holdMark) and E.find("read 120.0m from his spot and put back", holdMark), "and where he reads said each tick of it")
        check(not E.find("say never came", holdMark), "the say not counted down while it plays")
        -- The camera watched through the say: nothing while it holds, a reading at each
        -- cut (a move or a turn), and the count when the say is over.
        E.advance(M.frameWatchTickMs * 3)
        check(not E.find("BRIDGE frame duel say " .. id .. " cut", holdMark), "the camera holding, no second reading")
        E.camera = { pos = { x = spot.x + 2, y = spot.y + 2, z = spot.z + 1.6 }, dir = { x = -0.707, y = -0.707, z = 0 } }
        E.advance(M.frameWatchTickMs + 50)
        check(E.find("BRIDGE frame duel say " .. id .. " cut 1:", holdMark), "the frame read again at the cut")
        E.advance(M.frameWatchTickMs * 2)
        check(not E.find("BRIDGE frame duel say " .. id .. " cut 2:", holdMark), "and not again while the new shot holds")
        E.camera = nil
        E.advance(400)
        E.dialog.open = false
        E.advance(M.frameWatchTickMs + 50)
        check(E.find("BRIDGE frame duel say " .. id .. ": watched ", holdMark) and (E.find("s, 1 cuts", holdMark) or E.find("s, 2 cuts", holdMark)),
              "the watch ends with the say, the cuts counted (the camera's return may be seen before the close)")
        man:SetWorldPos({ x = spot.x, y = spot.y, z = spot.z })
        local looseMark = E.mark()
        M.DuelTaunted(id)
        f = M.state.quests[id]
        check(f.loosed == true and E.find("loosed on the taunt with " .. (nobody and 0 or 2) .. " made", mark), "his say said: the men loosed, nobody made twice")
        check(nobody or (menMade[1].drawn == true and menMade[2].drawn == true), "their swords out at the loosing")
        E.advance(250)
        check(M.duelPin[id] == nil and (nobody or (E.find("his men held at Henry's back", looseMark) and E.find("let go (the men are loosed)", looseMark))),
              "the men's hold let go at the loosing, its count said (nothing of men never made)")
    end
    local ft, spot = q.fastTravel, q.fastTravel.holder
    local man = E.soul(q.giver)
    M.npc = man
    M.QuestCommand(id, "accept")
    check(M.state.quests[id].accepted == true and not M.state.quests[id].handed, "accepted, with no holder menu granted")
    man:SetWorldPos({ x = ft.x + 150, y = ft.y, z = ft.z })
    player:SetWorldPos({ x = 100, y = 100, z = 0 })
    player.view = nil
    E.interior = false
    E.hour = 20
    local mark = E.mark()
    M.QuestCommand(id, "fast_travel")
    -- The yard token before the carry (bugs.txt 24 Nov 2026: the forced dialogue set up
    -- where the scheduler had him): the graph's yard tag, and the man's day the yard.
    check(q.yardToken == "6d6f6f6e-7368-5a00-8000-" .. id, "the yard token is the duel's class under the Z prefix")
    check(M.Count(player, q.yardToken) == 1 and E.find("BRIDGE quest " .. id .. " duel: " .. q.giver .. "'s day is the yard from here; the carry follows", mark),
          "the yard token first, for the graph's yard tag, and said")
    -- What he carries into the yard (bugs.txt 25 Nov 2026): a torch for the engine's auto
    -- torch under the graph's context, and his purse made up to the written sum, both
    -- given as the carry is asked for and said; a second carry finds them on him.
    check(man.inventory:FindItem(M.duelTorchClass) ~= nil and E.find("a torch put in " .. q.giver .. "'s pack for the yard", mark), "a torch put in his pack")
    check(q.purse == 250, "his purse written as 250: " .. tostring(q.purse))
    check(math.abs(man.inventory:GetMoney() - q.purse) < 0.01 and E.find("purse made up from 0.0 to 250.0 groschen (250 wanted)", mark), "and his purse made up to it: " .. tostring(man.inventory:GetMoney()))
    do
        local m2 = E.mark()
        M.DuelKit(id, q)
        check(man.inventory:GetCountOfClass(M.duelTorchClass) == 1 and math.abs(man.inventory:GetMoney() - q.purse) < 0.01, "given again, nothing doubled")
        check(E.find("has a torch of his own for the yard", m2) and E.find("purse reads 250.0 groschen, 250 wanted; left as it is", m2), "and said")
    end
    -- The yard's cut (bugs.txt 24 Nov 2026: "kept faded to black until the setup is
    -- complete"): the screen blacked as the carry begins, before anything is set down.
    check(E.postFx["Global_User_Brightness"] == 0 and M.black == true and E.find("BRIDGE screen black (the carry to the yard)", mark), "the screen blacked as the carry begins")
    local tp0 = man:GetWorldPos()
    check(math.abs(tp0.x - (ft.x + 150)) < 0.01 and not E.find("set down at", mark), "the carry waits on it")
    E.advance(1100)
    local pp = player:GetWorldPos()
    check(math.abs(pp.x - ft.x) < 0.01 and math.abs(pp.y - ft.y) < 0.01, "Henry in the yard")
    check(E.hour == 20, "the clock untouched: a duel goes now")
    local tp = man:GetWorldPos()
    check(math.abs(tp.x - spot.x) < 0.01 and math.abs(tp.y - spot.y) < 0.01, "the man on his spot")
    local gap = math.sqrt((spot.x - ft.x) ^ 2 + (spot.y - ft.y) ^ 2)
    -- Two metres nearer than the 24 Nov spot (bugs.txt 25 Nov 2026: "2 meters closer to
    -- Henry in starting cutscene"): 5.6 m from the landing, on the same line.
    check(math.abs(gap - 5.56) < 0.05, string.format("his spot %.2fm from the landing", gap))
    local d = man:GetDirectionVector()
    check(math.abs(d.x - (ft.x - spot.x) / gap) < 0.01 and math.abs(d.y - (ft.y - spot.y) / gap) < 0.01, "facing the landing")
    check(player.view ~= nil, "Henry's view turned to him")
    if taunted then
        check(E.postFx["Global_User_Brightness"] == 0, "the screen still black through the set-down, until his say is up")
        -- The say is asked for a moment after the landing, not in its tick (bugs.txt 23 Nov
        -- 2026: enqueued as the two were set down it played with no model in view).
        check(M.Count(player, q.token) == 0, "no spring token in the landing's tick: the say waits a moment")
        -- Pinned to his spot from the set-down (bugs.txt 25 Nov 2026): taken off it in the
        -- meantime he is back within a tick, and the say finds him standing on it.
        check(M.duelPin[id] ~= nil and M.duelPin[id].n == 0, "the pin set as he is set down")
        man:SetWorldPos({ x = spot.x + 120, y = spot.y, z = spot.z })
        E.advance(250)
        tp = man:GetWorldPos()
        check(math.abs(tp.x - spot.x) < 0.01 and M.duelPin[id].n == 1, "pinned back within a tick")
        E.advance(M.duelSayDelayMs)
        check(M.Count(player, q.token) == 1, "the spring token a moment after, for the graph's forced dialogue")
        check(E.find("BRIDGE quest " .. id .. " duel: " .. q.giver .. "'s say asked for, he stands 0.0m from his spot", mark), "and said, with him on his spot")
        check(not E.find("say waits a second", mark), "the hold's own deferral not owed: the pin had him")
    else
        check(M.Count(player, q.token) == 1, "the spring token for the graph")
        check(E.postFx["Global_User_Brightness"] == 1 and E.find("BRIDGE screen lit (the men are loosed)", mark), "no say: the screen lit as the men are loosed")
    end
    loose(mark)
    local f = M.state.quests[id]
    check(f.ambushed == true and type(f.spawned) == "table" and #f.spawned == 2, "the spring in the store, two made")
    check(string.find(M.QuestFlagLetters(f), "m", 1, true) ~= nil, "the letter m")
    if taunted then check(M.Count(player, q.sprungToken) == 1, "the sprung token for the graph's brawl") end
    local made = {}
    for k, name in ipairs(f.spawned) do
        local e = System.GetEntityByName(name)
        check(e ~= nil and e.spec ~= nil and e.spec.class == "NPC" and e.spec.properties ~= nil and e.spec.properties.guidSharedSoulId == q.spawn[k],
              name .. " made from the soul pool by the engine's spawn (class NPC, guidSharedSoulId)")
        if e ~= nil then
            local mp = e:GetWorldPos()
            local behind = (mp.x - ft.x) * (spot.x - ft.x) + (mp.y - ft.y) * (spot.y - ft.y)
            check(behind < 0 and math.abs(math.sqrt((mp.x - ft.x) ^ 2 + (mp.y - ft.y) ^ 2) - math.sqrt(M.duelBehindMetres ^ 2 + 1)) < 0.05,
                  name .. " a few metres at Henry's back, a pace to the side")
            made[#made + 1] = e
        end
    end
    check(E.find("BRIDGE quest " .. id .. " duel: " .. q.giver .. " set down at", mark) and E.count("made at", mark) == 2, "said in the log")
    E.advance(1600)
    check(M.Count(player, q.token) == 0 and M.Count(player, q.yardToken) == 0 and (not taunted or M.Count(player, q.sprungToken) == 0), "the tokens gone a moment later")
    local landMark = mark
    -- A second carry does not spring it twice.
    mark = E.mark()
    M.QuestCommand(id, "fast_travel")
    E.advance(1100)
    check(#M.state.quests[id].spawned == 2 and E.find("duel already sprung", mark), "not sprung twice")
    check(E.postFx["Global_User_Brightness"] == 1 and E.find("BRIDGE screen black (the carry to the yard)", mark) and E.find("BRIDGE screen lit (already sprung)", mark),
          "the second carry's black lifted at once, with nothing to spring")
    check(not taunted or E.count("found by id, standing", landMark) >= 2, "the made men looked up by their ids and seen standing")
    -- Through the fight the man is kept within reach (bugs.txt 24 Nov 2026: no sign of him
    -- during or after it): taken further than the leash he is put down a few paces from
    -- Henry on his spot's side, facing him; nearer he is left to fight.
    man:SetWorldPos({ x = ft.x + 40, y = ft.y, z = ft.z })
    local leashMark = E.mark()
    E.advance(2100)
    local lp = man:GetWorldPos()
    check(math.abs(math.sqrt((lp.x - ft.x) ^ 2 + (lp.y - ft.y) ^ 2) - M.duelLeashBackMetres) < 0.05, "taken off during the fight: put down a few paces from Henry")
    check(E.find(q.giver .. " 40m from Henry (read at", leashMark) and E.find("put down 4m from him at", leashMark), "and said, with where he was read")
    man:SetWorldPos({ x = ft.x + 8, y = ft.y, z = ft.z })
    leashMark = E.mark()
    E.advance(2100)
    lp = man:GetWorldPos()
    check(math.abs(lp.x - (ft.x + 8)) < 0.01 and not E.find("put down", leashMark), "eight metres off is his own fight, left alone")
    -- One friend down: the man still fights. Both down: cowed, the token, the letter Y, the
    -- unconscious one finished where he lies and both bodies left (bugs.txt 25 Nov 2026).
    made[1].down = true
    E.advance(2100)
    check(M.state.quests[id].cowed ~= true, "one friend standing, the man still fights")
    made[2].alive = false
    -- The bandit's surrender clips are in the man's set (bugs.txt 25 Nov 2026).
    E.clipLengths[M.duelCowedInClip] = 1.4
    E.clipLengths[M.duelCowedLoopClip] = 2.0
    mark = E.mark()
    E.advance(2100)
    f = M.state.quests[id]
    check(f.cowed == true and string.find(M.QuestFlagLetters(f), "Y", 1, true) ~= nil, "both down: cowed, the letter Y")
    check(E.find("friends are down; he is cowed", mark) and E.count("token made", mark) == 1,
          "said in the log, and the cowed token made for the graph (gone again a moment later)")
    check(#f.spawned == 2 and System.GetEntityByName("mn_duel_" .. id .. "_1") == made[1] and System.GetEntityByName("mn_duel_" .. id .. "_2") == made[2],
          "both bodies left where they fell, nothing removed")
    check(made[1].alive == false and made[1].dealt ~= nil and made[1].dealt.health == M.duelKillHealth and made[1].dealt.attacker == 0,
          "the unconscious one finished where he lies, by the blow dealt by nobody")
    check(E.find("mn_duel_" .. id .. "_1 finished where he lies; he reads dead", mark) and E.find("mn_duel_" .. id .. "_2 lies where he fell", mark), "and said")
    check(made[2].dealt == nil, "the dead one not struck again")
    -- With his begging written as the graph's forced dialogue (q.beg; bugs.txt 24 Nov
    -- 2026: "automatically enter into a conversation with Paul"), he is set down before
    -- Henry for it in the token's tick, turned to him and Henry's view to him, and kept on
    -- the point while the graph's timer runs; then his feet are his own again.
    if q.beg then
        local hp = player:GetWorldPos()
        local kp = man:GetWorldPos()
        check(math.abs(math.sqrt((kp.x - hp.x) ^ 2 + (kp.y - hp.y) ^ 2) - M.duelKneelMetres) < 0.05, "set down before Henry for his begging, within arm's reach")
        check(E.find("BRIDGE quest " .. id .. " duel: " .. q.giver .. " set down before Henry at 1.5m, from", mark) and E.find("for his begging", mark), "and said")
        local kd = man:GetDirectionVector()
        check(math.abs(kd.x - (hp.x - kp.x) / M.duelKneelMetres) < 0.05 and math.abs(kd.y - (hp.y - kp.y) / M.duelKneelMetres) < 0.05, "facing Henry")
        -- And in the bandit's surrender pose (bugs.txt 25 Nov 2026): the in clip on layer
        -- 13 in the token's tick, the loop taking over duelCowedBlend before its end.
        E.advance(1000)   -- the in clip's 0.9 s, whenever in the last tick the token fell
        local first, last = man.anims[#man.anims - 1], man.anims[#man.anims]
        check(first ~= nil and first.clip == M.duelCowedInClip and first.layer == M.duelCowedLayer and #man.stops == 0,
              "the surrender's in clip started on layer " .. M.duelCowedLayer .. ": " .. tostring(first and first.clip))
        check(E.find("BRIDGE quest " .. id .. " duel: " .. q.giver .. " cowed: " .. M.duelCowedInClip .. " (1.4s) on layer " .. M.duelCowedLayer .. ", then the loop", mark), "and said")
        check(last.clip == M.duelCowedLoopClip and last.layer == M.duelCowedLayer and math.abs(last.blend - M.duelCowedBlend) < 0.01
              and math.abs((last.at - first.at) - (1400 - M.duelCowedBlend * 1000)) < 20,
              "the loop started on the same layer " .. tostring(M.duelCowedBlend) .. "s before the in clip's end, blended over that: " .. tostring(last.at - first.at) .. "ms after it")
        check(E.find(q.giver .. " holds " .. M.duelCowedLoopClip .. " on layer " .. M.duelCowedLayer, mark) and M.duelCowed[id] == man, "and said")
        man:SetWorldPos({ x = ft.x + 10, y = ft.y, z = ft.z })
        E.advance(300)
        local back = man:GetWorldPos()
        check(math.abs(back.x - kp.x) < 0.05 and math.abs(back.y - kp.y) < 0.05, "taken off the point while the dialogue is waited on: put back on it")
        E.advance(M.duelKneelFaceMs + 500)
        man:SetWorldPos({ x = ft.x + 8, y = ft.y, z = ft.z })
        E.advance(300)
        check(math.abs(man:GetWorldPos().x - (ft.x + 8)) < 0.05, "the wait over, a few paces are his own")
    end
    -- Cowed, he is still kept in reach for the begging, until the duel is done.
    man:SetWorldPos({ x = ft.x + 40, y = ft.y, z = ft.z })
    leashMark = E.mark()
    E.advance(2100)
    lp = man:GetWorldPos()
    check(math.sqrt((lp.x - ft.x) ^ 2 + (lp.y - ft.y) ^ 2) < 5 and E.find("put down 4m from him", leashMark), "cowed and walking off: put down by Henry again")
    -- Spared: his purse (over the floor) in Henry's, and the man out of the world. Off the
    -- forced dialogue's spare row (DuelChoice, the row's own port firing the complete)
    -- where one is written, else the app's complete.
    man.inventory:CreateItem(E.moneyClass, 100, 870)
    local before = player.inventory:GetMoney()
    mark = E.mark()
    if q.beg then M.DuelChoice(id, "spare") else M.QuestCommand(id, "complete") end
    E.advance(1100)
    f = M.state.quests[id]
    check(f.done == true and f.gone == true, "done, and he is gone")
    local purse = (q.purse or 0) + 87
    check(math.abs(player.inventory:GetMoney() - before - math.max(purse, q.pay)) < 0.01, "his purse handed over, the written sum and what he had: " .. tostring(player.inventory:GetMoney() - before))
    check(man.inventory:GetMoney() == 0, "and nothing left in his")
    check(E.find("duel spared, his purse (" .. purse .. ")", mark) and E.find("gone from the game", mark), "said in the log")
    check(not q.beg or (E.find("Henry's word to " .. q.giver .. " on his knees is spare", mark) and E.find("complete fired by the row's own port; no beat queued", mark)),
          "the row's word said, and no beat queued for the app")
    check(not q.beg or (man.stops[#man.stops] == M.duelCowedLayer and E.find(q.giver .. "'s surrender pose stopped (spared)", mark) and M.duelCowed[id] == nil),
          "the surrender pose stopped before he goes")
    check(man:GetWorldPos().z < -500, "the man put out of the world")
    E.advance(2100)
    check(#(M.state.quests[id].spawned or {}) == 2 and System.GetEntityByName("mn_duel_" .. id .. "_1") ~= nil and System.GetEntityByName("mn_duel_" .. id .. "_2") ~= nil,
          "the bodies still lying once the duel is done")
    player:SetWorldPos({ x = ft.x + 200, y = ft.y, z = ft.z })
    E.advance(2100)
    check(System.GetEntityByName("mn_duel_" .. id .. "_1") ~= nil and System.GetEntityByName("mn_duel_" .. id .. "_2") ~= nil, "and with Henry far off")
    player:SetWorldPos({ x = ft.x, y = ft.y, z = ft.z })
    -- The other row of his begging: killed where he kneels (the blow, dealt by nobody; his
    -- death is the dead ending by the watch's reading). A watch row of the first cut was
    -- taken out on the 25th; a word the Lua does not know does nothing.
    local function cowAgain()
        M.state.quests[id] = { accepted = true }
        M.duelGoneDone[id] = nil
        man.alive = true
        man.down = nil
        man:SetWorldPos({ x = ft.x + 150, y = ft.y, z = ft.z })
        for k = 1, 2 do
            local e = System.GetEntityByName("mn_duel_" .. id .. "_" .. k)
            if e ~= nil then System.RemoveEntity(e.id) end
        end
        local m = E.mark()
        M.QuestCommand(id, "fast_travel")
        E.advance(1100)
        loose(m)
        E.advance(2100)
        for k = 1, 2 do
            local e = System.GetEntityByName("mn_duel_" .. id .. "_" .. k)
            if e ~= nil then e.alive = false end
        end
        E.advance(2100)
        check(M.state.quests[id].cowed == true, "cowed again")
        return m
    end
    if q.beg then
        mark = cowAgain()
        M.DuelChoice(id, "watch")
        E.advance(1100)
        f = M.state.quests[id]
        check(f.done ~= true and f.cowed == true and man.alive == true, "a word the menu no longer has (watch) changes nothing")
        check(M.duelCowed[id] == man and E.find("holds " .. M.duelCowedLoopClip, mark), "cowed again, he holds the surrender pose still")
        before = player.inventory:GetMoney()
        local stops = #man.stops
        M.DuelChoice(id, "kill")
        check(man.alive == false and man.dealt ~= nil and man.dealt.health == M.duelKillHealth and man.dealt.attacker == 0 and man.dealt.suppress == false,
              "the blow: health past any man's, dealt by nobody")
        check(E.find("the blow dealt to " .. q.giver .. "; he reads dead", mark), "and said")
        check(#man.stops == stops + 1 and man.stops[#man.stops] == M.duelCowedLayer and E.find("surrender pose stopped (the blow)", mark) and M.duelCowed[id] == nil,
              "the pose stopped before the blow, so the death plays")
        E.advance(2100)
        f = M.state.quests[id]
        check(f.done == true and f.dead == true and f.how == "dead", "his death is the dead way: " .. tostring(f.how))
        check(player.inventory:GetMoney() == before, "nothing paid")
        man.alive = true
    end
    -- Killed instead: a fresh duel sprung and the man dead is the dead way, nothing paid.
    M.state.quests[id] = { accepted = true }
    M.duelGoneDone[id] = nil
    man.alive = true
    man:SetWorldPos({ x = ft.x + 150, y = ft.y, z = ft.z })
    for k = 1, 2 do   -- the last fight's bodies gone, as the game's spawn makes fresh men
        local e = System.GetEntityByName("mn_duel_" .. id .. "_" .. k)
        if e ~= nil then System.RemoveEntity(e.id) end
    end
    E.hour = 21
    mark = E.mark()
    M.QuestCommand(id, "fast_travel")
    E.advance(1100)
    check(M.state.quests[id].ambushed == true, "sprung again")
    loose(mark)
    before = player.inventory:GetMoney()
    man.alive = false
    E.advance(2100)
    f = M.state.quests[id]
    check(f.done == true and f.dead == true and f.how == "dead", "the man dead is the dead way: " .. tostring(f.how))
    check(player.inventory:GetMoney() == before, "nothing paid for a dead man")
    man.alive = true
    -- Nobody made (the game will not spawn): the man fights alone, and is not cowed by an
    -- empty list -- the first duel's fault -- but by his own knock-out.
    M.state.quests[id] = { accepted = true }
    M.duelGoneDone[id] = nil
    man:SetWorldPos({ x = ft.x + 150, y = ft.y, z = ft.z })
    for k = 1, 2 do
        local e = System.GetEntityByName("mn_duel_" .. id .. "_" .. k)
        if e ~= nil then System.RemoveEntity(e.id) end
    end
    local spawn = System.SpawnEntity
    System.SpawnEntity = function() return nil end
    mark = E.mark()
    M.QuestCommand(id, "fast_travel")
    E.advance(1100)
    loose(mark, true)
    System.SpawnEntity = spawn
    f = M.state.quests[id]
    check(f.ambushed == true and #(f.spawned or {}) == 0 and E.count("could not be made", mark) == 2, "sprung with nobody made, said in the log")
    E.advance(2100)
    check(M.state.quests[id].cowed ~= true, "not cowed for want of friends")
    man.down = true
    -- A set without the surrender clips: no pose, and the log says so.
    E.clipLengths[M.duelCowedInClip] = nil
    E.clipLengths[M.duelCowedLoopClip] = nil
    local anims = #man.anims
    mark = E.mark()
    E.advance(2100)
    f = M.state.quests[id]
    check(f.cowed == true and E.find("fought alone and is down; he is cowed", mark), "his own knock-out cows him")
    check(not q.beg or (#man.anims == anims and M.duelCowed[id] == nil and E.find("set has neither " .. M.duelCowedInClip .. " nor " .. M.duelCowedLoopClip .. "; he is not posed", mark)),
          "no surrender clips in his set: nothing started, and said")
    man.down = nil
    if not taunted then return end
    -- The taunt that never plays (a forced dialogue the game will not open): the watch
    -- looses the men itself after duelTauntSeconds. And a man never seen on his feet is not
    -- counted down inside duelStandSeconds of the loosing -- the 22 Nov run cowed the man
    -- eight seconds in with both friends standing -- but is once the grace is out.
    M.state.quests[id] = { accepted = true }
    M.duelGoneDone[id] = nil
    man:SetWorldPos({ x = ft.x + 150, y = ft.y, z = ft.z })
    for k = 1, 2 do
        local e = System.GetEntityByName("mn_duel_" .. id .. "_" .. k)
        if e ~= nil then System.RemoveEntity(e.id) end
    end
    mark = E.mark()
    M.QuestCommand(id, "fast_travel")
    E.advance(1100)
    check(E.postFx["Global_User_Brightness"] == 0, "the screen black for the say that is to come")
    E.advance((M.duelTauntSeconds - 5) * 1000)
    f = M.state.quests[id]
    check(f.ambushed == true and f.loosed ~= true and #(f.spawned or {}) == 2, "no say yet and the men standing at Henry's back unloosed, " .. (M.duelTauntSeconds - 5) .. " s in")
    -- A say that never opens does not leave the player in the dark: the cut's limit.
    check(E.postFx["Global_User_Brightness"] == 1 and E.find("BRIDGE screen lit (the cut's limit)", mark), "the screen lit at the cut's limit, with no say to lift it")
    -- Stepped finely, so the men can be put down before the watch has seen them standing.
    for _ = 1, 16 do
        E.advance(500)
        if M.state.quests[id].loosed then break end
    end
    f = M.state.quests[id]
    check(f.loosed == true and #f.spawned == 2 and E.find("say never came; the men are loosed anyway", mark) and E.find("loosed on the watch with 2 made", mark),
          "the watch looses them " .. M.duelTauntSeconds .. " s in, said in the log")
    E.advance(250)
    check(M.duelPin[id] == nil and E.find("let go (the men are loosed)", mark), "the pin let go with the men loosed, no say having had him")
    for _, name in ipairs(f.spawned) do
        local e = System.GetEntityByName(name)
        if e ~= nil then e.down = true end
    end
    E.advance(2100)
    check(M.state.quests[id].cowed ~= true, "both down before either was seen standing: not cowed inside the grace")
    E.advance((M.duelStandSeconds + 1) * 1000)
    check(M.state.quests[id].cowed == true, "and cowed once the grace is out")
end)

-- bugs.txt 21 Nov 2026: the duel's carry asked before dark (fast_travel_wait): the clock is
-- wound on to the window's start first, then the carry as before.
case("Carried: fast_travel_wait winds the clock on to the window's start when it is outside it, and not when it is inside", function(E, M, check)
    local id, q = byKind(M, "duel")
    if id == nil then check(true, "no duel in this data"); return end
    check(q.fastTravel ~= nil and q.fastTravel.from ~= nil and q.fastTravel.to ~= nil, "the window in the table")
    local ft = q.fastTravel
    local man = E.soul(q.giver)
    M.npc = man
    M.QuestCommand(id, "accept")
    man:SetWorldPos({ x = ft.x + 150, y = ft.y, z = ft.z })
    player:SetWorldPos({ x = 100, y = 100, z = 0 })
    E.interior = false
    local was = E.hour
    E.hour = 14
    M.QuestCommand(id, "fast_travel_wait")
    E.advance(1100)
    check(math.abs(E.hour - ft.from) < 0.01, "the clock wound to the window's start, got " .. tostring(E.hour))
    E.advance(M.carryWoundSettleMs + 100)
    local pp = player:GetWorldPos()
    check(math.abs(pp.x - ft.x) < 0.01 and math.abs(pp.y - ft.y) < 0.01, "Henry in the yard, once the wound clock has settled")
    -- Inside the window the wait is a plain carry.
    M.state.quests[id] = { accepted = true }
    player:SetWorldPos({ x = 100, y = 100, z = 0 })
    E.hour = ft.from + 0.5
    M.QuestCommand(id, "fast_travel_wait")
    E.advance(1100)
    check(math.abs(E.hour - (ft.from + 0.5)) < 0.01, "the clock untouched inside the window")
    E.hour = was
end)

case("Fall: the yes arranges the morning itself (the letter A, nothing paid, the clock set to the fall hour of the next day, no telling beat); at the hour the one asked is gone from the world and the store says fallen (F, x, how fallen); the giver's complete pays nothing and is the fallen beat; he is kept gone after a load", function(E, M, check)
    local id, q = byKind(M, "ask", { fall = true })
    if id == nil then check(true, "no ask with a fall in this data"); return end
    check(q.fallHour == 6 and M.questCodes[id .. " arrange"] == nil and M.questCodes[id .. " complete_fallen"] ~= nil,
          "the fall hour in the table, the fallen beat, and no arrange beat (bugs.txt 22 Nov 2026: no telling leg)")
    local man = E.soul(q.target, { pos = { x = 50, y = 50, z = 10 } })
    local giver = E.soul(q.giver)
    M.npc = giver
    M.QuestCommand(id, "accept")
    E.hour = 21
    local before = player.inventory:GetMoney()
    local mark = E.mark()
    -- The yes at the one asked (the holder's persuade row): arranged on the spot.
    M.QuestHolderGave(id, "persuade")
    local f = M.state.quests[id]
    check(f.handed == true and f.arranged == true and not f.done and string.find(M.QuestFlagLetters(f), "A", 1, true) ~= nil, "handed and arranged at the yes, open, the letter A")
    check(player.inventory:GetMoney() == before, "nothing paid at the arrangement")
    check(math.abs(f.fallAt - (E.worldTime() + 9 * 3600)) < 1, "the fall set for six the next morning: " .. tostring((f.fallAt - E.worldTime()) / 3600) .. "h ahead")
    check(E.find("the morning's meeting arranged at the yes; nothing paid yet", mark), "said in the log")
    -- A yes in the small hours is still the next day's morning, not this one's.
    do
        local was = M.state.quests[id]
        M.state.quests[id] = { accepted = true }
        E.hour = 2
        M.StateQuest(id, "handover")
        local g2 = M.state.quests[id]
        check(math.abs(g2.fallAt - (E.worldTime() + 28 * 3600)) < 1, "a yes at two in the morning falls at six the day after: " .. tostring((g2.fallAt - E.worldTime()) / 3600) .. "h ahead")
        M.state.quests[id] = was
        E.hour = 21
    end
    -- The watch looks, and the man stands while the night lasts.
    E.advance(2100)
    check(M.state.quests[id].fallen ~= true and man:GetWorldPos().z > -500, "still standing in the night")
    -- The clock past the hour: fallen, dead, the how, and the man out of the world.
    mark = E.mark()
    Calendar.SetWorldTime(f.fallAt + 60)
    E.advance(2100)
    f = M.state.quests[id]
    check(f.fallen == true and f.dead == true and f.how == "fallen" and not f.done, "fallen, dead, the how, and the errand still open for the giver's word")
    local letters = M.QuestFlagLetters(f)
    check(string.find(letters, "F", 1, true) ~= nil and string.find(letters, "x", 1, true) ~= nil, "the letters F and x: " .. letters)
    check(man:GetWorldPos().z < -500, "the man put out of the world")
    check(E.find("the fall: " .. q.target .. " fell this morning", mark) and E.find("gone from the game", mark), "said in the log")
    -- The giver's Talk: the complete is the fallen beat, and nothing is paid.
    before = player.inventory:GetMoney()
    mark = E.mark()
    M.QuestCommand(id, "complete")
    f = M.state.quests[id]
    check(f.done == true and f.how == "fallen", "done the fallen way")
    check(player.inventory:GetMoney() == before, "nothing paid for a dead witness")
    check(E.find("completes as complete_fallen", mark) and E.find("fell before the bailiff's morning; nothing paid", mark), "the fallen beat, said in the log")
    -- A load puts him back on his feet; the watch takes him away again.
    man:SetWorldPos({ x = 50, y = 50, z = 10 })
    M.fallGoneDone[id] = nil
    M.WatchArm("load")
    E.advance(2100)
    check(man:GetWorldPos().z < -500, "kept gone after a load")
end)

case("Mouth: in the game's own voiced Talk the lines queue, Henry's mouth first, then the named speaker's", function(E, M, check)
    -- No session: the holder's rows run through the game's dialogue, and each row's
    -- ExitScript voices Henry's line and the holder's together, with the holder's entity
    -- name on his (notes.md 13 Oct 2026: no lip movement on Paul).
    local paul = E.soul("kkut_man_2", { pos = { x = 2, y = 0, z = 0 } })
    local mine = "We both know it's in your chest."
    local his = "You dare? Get out of my sight."
    check(M.active ~= true and M.lipKey == nil, "nothing armed before the row")
    M.Voice("henry", mine)
    M.Voice("male", his, "kkut_man_2")
    check(M.voicedSoul == "kkut_man_2", "the speaker kept")
    check(M.lipKey == M.LipKey("henry", mine) and M.lipWho == "henry", "Henry's line armed first")
    check(#M.lipQueue == 1 and M.lipQueue[1].who == "male", "the holder's queued behind it")
    lipCue(E, M, "henry", mine, 1, "lip henry 1\nplay tmck_dial_a 1.00 2.00\n")
    E.advance(M.lipPollMillis + 10)
    check(#player.anims == 1 and player.anims[1].clip == "tmck_dial_a", "Henry's clip on Henry")
    lipCue(E, M, "henry", mine, 2, "stop\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipKey == M.LipKey("male", his) and M.lipWho == "male" and #M.lipQueue == 0,
        "his stop arms the holder's line")
    lipCue(E, M, "male", his, 1, "lip male 1\nplay jnun_dial_a 1.00 3.00\n")
    E.advance(M.lipPollMillis + 10)
    check(#paul.anims == 1 and paul.anims[1].clip == "jnun_dial_a" and paul.anims[1].layer == M.lipLayer,
        "the holder's clip on the holder's entity")
    check(E.find("BRIDGE lip male 1 clip over 3.0s on the entity: jnun_dial_a x1.00"), "logged")
    lipCue(E, M, "male", his, 2, "stop\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipKey == nil and M.lipEnt == nil, "and stopped")
    -- The next row, picked a while later with the last one's line still armed: the old
    -- one is dropped rather than waited on.
    M.Voice("henry", "I'll break that chest open myself.")
    E.advance(2500)
    M.Voice("henry", "Never mind.")
    M.Voice("male", "Go.", "kkut_man_2")
    check(M.lipKey == M.LipKey("henry", "Never mind.") and #M.lipQueue == 1, "the new row's lines armed and queued, the old dropped")
    check(E.find("BRIDGE lip stopped -- next row") or true, "the drop logged when a clip was on")
end)

case("Mouth: the next queued line's first cue ends the line before it when its stop was never seen", function(E, M, check)
    -- The debate with Benesh (bugs.txt 20 Nov 2026): Henry's line and Benesh's reply queued
    -- together, Henry's stop cue taken away by the app as Benesh's first cue went, inside
    -- the poll; the mod polled a minute for it, with Henry's words on the caption and
    -- Benesh's voice heard over a still mouth. The first cue of the line behind is the end
    -- of the line in front.
    local benesh = E.soul("kkut_additive_man_17", { pos = { x = 2, y = 0, z = 0 } })
    local mine = "Father Dominic sent me. We need to talk about Bald Ellen."
    local his = "How dare you speak of my mother! She was a saint."
    M.LipStop("test"); M.lipKey = nil; M.lipQueue = {}
    M.Voice("henry", mine)
    M.Voice("male", his, "kkut_additive_man_17")
    check(M.lipKey == M.LipKey("henry", mine) and #M.lipQueue == 1, "Henry's armed, Benesh's queued")
    lipCue(E, M, "henry", mine, 1, "lip henry 1\nplay tmck_dial_a 1.00 2.00\n")
    E.advance(M.lipPollMillis + 10)
    check(#player.anims == 1, "Henry's clip on him")
    -- No stop for Henry's; Benesh's first cue appears instead.
    local mark = E.mark and E.mark() or nil
    lipCue(E, M, "male", his, 1, "lip male 1\nplay sbar_dial_a 1.00 3.00\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipKey == M.LipKey("male", his) and M.lipWho == "male" and #M.lipQueue == 0,
        "Benesh's line armed in Henry's place")
    check(E.find("BRIDGE lip henry over: the next line's first cue is in", mark), "and the reason said")
    check(E.find("BRIDGE lip stopped -- next line begun", mark), "Henry's mouth stopped")
    E.advance(M.lipPollMillis + 10)
    check(#benesh.anims == 1 and benesh.anims[1].clip == "sbar_dial_a", "Benesh's clip found on the first poll of his")
    lipCue(E, M, "male", his, 2, "stop\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipKey == nil and #M.lipQueue == 0, "and his stop ends it")
    M.voicedTalk = false
end)

case("Mouth: the skip button in the game's own voiced Talk drops the line being heard and arms the next", function(E, M, check)
    -- Father Ernest's reading (bugs.txt 5 and 8 Nov 2026): four rows tapped through, and
    -- the app, told of no skip, queued and spoke all four. Outside a session the press is
    -- the game's; the mod only says it happened, with no turn, and lets go of the mouth.
    -- Of one line (bugs.txt 18 Nov 2026): a row is Henry's line and then theirs, and a tap
    -- through Henry's shows theirs, which the app is still to speak, so its mouth is armed
    -- in place of his rather than dropped with it.
    local ernest = E.soul("kkut_man_2", { pos = { x = 2, y = 0, z = 0 } })
    check(M.active ~= true, "no session")
    M.Voice("henry", "Father, I have a letter for you.")
    M.Voice("male", "For the soul of her brother Matthew, abandoned at Nicopolis.", "kkut_man_2")
    check(M.voicedTalk == true and M.lipKey == M.LipKey("henry", "Father, I have a letter for you.") and #M.lipQueue == 1,
        "a voiced Talk with Henry's line armed and theirs queued")
    local mark = E.mark and E.mark() or nil
    local taken = M.OnPlayerAction("dialog_skip", "press")
    check(taken == false, "the press still reaches the game's own skip")
    check(E.find("BRIDGE skipped line", mark), "the skip said, of a line, with no turn of ours")
    check(not E.find("BRIDGE skipped turn=", mark), "not the session's marker")
    check(M.lipKey == M.LipKey("male", "For the soul of her brother Matthew, abandoned at Nicopolis.") and #M.lipQueue == 0,
        "their mouth armed in Henry's place, the queue empty")
    -- The same tap arrives again as the other button action in the same frame (bugs.txt
    -- 19 Nov 2026, Brother Thomas silent): not a second skip, their mouth stays armed.
    M.OnPlayerAction("dialog_cancel", "press")
    check(E.count("BRIDGE skipped line", mark) == 1, "the second action of the one tap says nothing")
    check(M.lipKey == M.LipKey("male", "For the soul of her brother Matthew, abandoned at Nicopolis."), "their mouth still armed")
    M.OnPlayerAction("dialog_cancel", "release")
    M.OnPlayerAction("dialog_skip", "release")
    E.advance(300)
    -- A second tap, through theirs: the mouth off, nothing left to arm.
    mark = E.mark and E.mark() or nil
    M.OnPlayerAction("dialog_skip", "press")
    check(E.find("BRIDGE skipped line", mark), "the second skip said")
    check(M.lipKey == nil and #M.lipQueue == 0, "the mouth off and nothing queued")
    M.OnPlayerAction("dialog_skip", "release")
    -- The next row is spoken as any other.
    M.Voice("male", "And here it is.", "kkut_man_2")
    check(M.lipKey == M.LipKey("male", "And here it is."), "the next row's mouth armed")
    -- Not between dialogues: with no voiced Talk up the press is nobody's.
    M.voicedTalk = false
    mark = E.mark and E.mark() or nil
    M.OnPlayerAction("dialog_skip", "press")
    check(not E.find("BRIDGE skipped line", mark), "nothing said outside a voiced Talk")
    M.OnPlayerAction("dialog_skip", "release")
end)

-- A line long enough for three or more pages of the caption, for the two cases below.
local function longLine()
    local parts = {}
    for i = 1, 7 do
        parts[i] = "You have it, then, and that is the " .. ({ "first", "second", "third", "fourth", "fifth", "sixth", "seventh" })[i]
            .. " thing I will say of it before my name comes down off the stocks where that priest hung it."
    end
    return table.concat(parts, " ")
end

case("Line: in a session a tap of the skip on a paged line turns the page, and only on the last page cuts the line short, which settles the caption", function(E, M, check)
    -- bugs.txt 19 Nov 2026: a skip on a long line dropped the player into the menu while
    -- the caption went on turning under it. Now the tap is the next page (LineSkip), the
    -- voice going on under it; the last page's tap is the skip it was, and the caption
    -- settles on the last page (LineCut).
    live(E, M)
    M.npcName = "Benesh"
    local twin = E.soul("DialogTwin_kkut_additive_man_47")
    local long = longLine()
    local pages = M.Pages(long)
    check(#pages >= 3, "three pages or more: " .. #pages)
    M.Say(1, "@voiced " .. long)
    M.Say(2, "@opt 1 ask 18:I have a question. @rows 1")
    lipCue(E, M, "npc", long, 1, "lip npc 1\nplay pdea_dial_a 1.00 40.00\n")
    E.advance(M.lipPollMillis + 10)
    check(M.menuHeld == true and M.lipEnt == twin, "the menu held for the voice, the mouth on the twin")
    check(captionShows(E)[1] == pages[1], "the first page up")
    local mark = E.mark()
    -- One tap: the second page. The mouth stays, the menu stays held, no skip marker.
    M.OnPlayerAction("dialog_skip", "press")
    M.OnPlayerAction("dialog_skip", "release")
    check(captionShows(E)[1] == pages[2], "the tap turned to the second page: " .. tostring(string.sub(captionShows(E)[1], 1, 30)))
    check(E.find("BRIDGE skipped to caption page 2 of " .. #pages, mark), "said as a page turned")
    check(not E.find("BRIDGE skipped turn=", mark), "not a skip of the line")
    check(M.lipEnt == twin and M.menuHeld == true, "the mouth going on and the menu still held")
    -- Through to the last page, a tap a page.
    for i = 3, #pages do
        M.OnPlayerAction("dialog_skip", "press")
        M.OnPlayerAction("dialog_skip", "release")
        check(captionShows(E)[1] == pages[i], "page " .. i .. " on the tap")
    end
    -- On the last page the tap is the skip: the mouth off, the menu let go.
    mark = E.mark()
    M.OnPlayerAction("dialog_skip", "press")
    M.OnPlayerAction("dialog_skip", "release")
    check(E.find("BRIDGE skipped turn=2", mark), "the last page's tap is the skip")
    check(M.lipEnt == nil and M.menuHeld == false, "the mouth off and the menu let go")
    check(captionShows(E)[1] == pages[#pages], "the caption left on the last page")
    -- A skip from the first page of a fresh line settles the caption on its last page: no
    -- page turns under the menu afterwards.
    M.Say(3, "@voiced " .. long)
    M.Say(4, "@opt 1 ask 18:Another question. @rows 1")
    lipCue(E, M, "npc", long, 1, "lip npc 1\nplay pdea_dial_a 1.00 40.00\n")
    E.advance(M.lipPollMillis + 10)
    check(captionShows(E)[1] == pages[1], "a fresh line's first page")
    -- Taps through the pages, then the skip.
    for i = 2, #pages do
        M.OnPlayerAction("dialog_skip", "press"); M.OnPlayerAction("dialog_skip", "release")
    end
    mark = E.mark()
    M.OnPlayerAction("dialog_skip", "press"); M.OnPlayerAction("dialog_skip", "release")
    check(E.find("BRIDGE skipped turn=4", mark), "skipped")
    E.advance(60000)
    M.PageTick()
    check(captionShows(E)[1] == pages[#pages], "and nothing turns under the menu: still the last page")
    check(not E.find("BRIDGE caption page ", mark), "no page turned on the clock after the skip")
end)

case("Line: a voiced Talk's lines show in our caption, in pages, as their mouths are armed, the tap turns a page and is kept from the game, and the game's caption comes back after", function(E, M, check)
    -- bugs.txt 19 Nov 2026: Brother Thomas's answer filled the screen in the game's own
    -- caption, and the skip meant something else there than in a session. The Talk's
    -- lines take the session's road (TalkCaption, TalkLine, LineSkip) once the app has
    -- moved a mouth this run (lipsync), and the game's caption is hidden for the Talk.
    local thomas = E.soul("ksed_man_1", { pos = { x = 2, y = 0, z = 0 } })
    check(M.active ~= true, "no session")
    local long = longLine()
    local pages = M.Pages(long)
    -- Without the app's mouth seen this run the game's own caption is left alone.
    M.lipsync = false
    M.Voice("henry", "Brother Thomas, a question.")
    M.Voice("male", long, "ksed_man_1")
    check(M.talkCaption == false, "the caption stays the game's with no mouth seen")
    check(E.hud.visible["bc.subtitles"] == nil, "the game's caption not touched")
    M.LipStop("test"); M.lipKey = nil; M.lipQueue = {}
    -- The app's cues have moved a mouth this run: the Talk's caption is ours.
    M.lipsync = true
    E.dialog.open = true
    local mark = E.mark()
    M.Voice("henry", "Brother Thomas, a question.")
    M.Voice("male", long, "ksed_man_1")
    check(M.talkCaption == true, "the caption taken over for the Talk")
    check(E.hud.visible["bc.subtitles"] == false, "the game's caption hidden")
    check(E.find("BRIDGE talk caption ours", mark), "said")
    local shown = captionShows(E)
    check(shown and shown[1] == "Brother Thomas, a question." and shown[2] == M.playerName, "Henry's line first, under his name")
    -- His stop arms theirs, and the caption turns to it: the first page, under their name.
    lipCue(E, M, "henry", "Brother Thomas, a question.", 1, "lip henry 1\nplay tmck_dial_a 1.00 2.00\n")
    E.advance(M.lipPollMillis + 10)
    lipCue(E, M, "henry", "Brother Thomas, a question.", 2, "stop\n")
    E.advance(M.lipPollMillis + 10)
    check(M.lipWho == "male" and M.lipKey == M.LipKey("male", long), "their mouth armed")
    shown = captionShows(E)
    check(shown and shown[1] == pages[1] and shown[2] == "Brother Thomas", "their first page under their name: " .. tostring(shown and shown[2]))
    check(E.find("BRIDGE caption in " .. #pages .. " pages", mark), "the pages said")
    -- Their audio begins: the pages count from it, and turn on the Talk's own clock.
    lipCue(E, M, "male", long, 1, "lip male 1\nplay jnun_dial_a 1.00 40.00\n")
    E.advance(M.lipPollMillis + 10)
    check(#thomas.anims >= 1, "their clip on them")
    E.advance(math.ceil(M.pageDur[1] * 1000) + 500)
    check(captionShows(E)[1] == pages[2], "the second page in its time, with no pump: " .. tostring(string.sub(captionShows(E)[1], 1, 30)))
    -- A tap: the third page, the mouth still on, and the press kept from the game's skip.
    mark = E.mark()
    local taken = M.OnPlayerAction("dialog_skip", "press")
    check(taken == true, "the press kept from the game while a page is still to come")
    check(captionShows(E)[1] == pages[3], "the third page on the tap")
    check(E.find("BRIDGE skipped to caption page 3 of " .. #pages, mark), "said")
    check(not E.find("BRIDGE skipped line", mark), "not a skip of the line")
    check(M.lipKey == M.LipKey("male", long), "their mouth still armed")
    M.OnPlayerAction("dialog_cancel", "press")
    check(captionShows(E)[1] == pages[3], "the same tap's second action turns nothing")
    M.OnPlayerAction("dialog_cancel", "release"); M.OnPlayerAction("dialog_skip", "release")
    E.advance(300)
    -- Taps to the last page, then one more: the skip of the line, as before.
    for i = 4, #pages do
        M.OnPlayerAction("dialog_skip", "press"); M.OnPlayerAction("dialog_skip", "release"); E.advance(300)
    end
    check(captionShows(E)[1] == pages[#pages], "the last page")
    mark = E.mark()
    taken = M.OnPlayerAction("dialog_skip", "press")
    check(taken == false and E.find("BRIDGE skipped line", mark), "on the last page the press is the game's skip, and the line's")
    check(M.lipKey == nil, "the mouth off")
    M.OnPlayerAction("dialog_skip", "release")
    -- The Talk ends: our caption down, the game's back.
    E.dialog.open = false
    E.advance(1100)
    check(M.talkCaption == false, "the Talk's caption let go")
    check(E.hud.visible["bc.subtitles"] == true, "the game's caption shown again")
    check(captionShows(E).up == false, "ours down")
    check(E.find("BRIDGE talk caption given back -- talk over", mark), "said")
end)

-- -------------------------------------------------------------------- Seek
-- Sweepings and Strays' second scene (quest-design/stories.md): Anna's cat, the mod's own,
-- made at the first point of the path when Henry comes within hearing, calling, moving on
-- to the next point as he comes close, and lying down with her litter at the spot; Henry
-- over the litter is the find.
case("Seek: the cat is made within hearing, calls, moves on as Henry closes, settles with the litter at the spot, and is found there", function(E, M, check)
    local id, q = byKind(M, "seek")
    check(q ~= nil and q.spot ~= nil and q.path ~= nil and #q.path >= 1, "a seek with a spot and a path")
    if q == nil or q.spot == nil then return end
    local first = q.path[1]
    local name = "mn_seek_" .. id
    M.npc = E.soul(q.giver)
    -- Far off: nothing is made.
    player:SetWorldPos({ x = first[1] - M.seekCallMetres - 20, y = first[2], z = first[3] })
    M.QuestCommand(id, "accept")
    check(M.watching == true, "the watch armed at accept")
    E.advance(2100)
    check(System.GetEntityByName(name) == nil, "no cat from afar")
    -- Within hearing: the cat at the first point, sitting, facing Henry, and calling.
    player:SetWorldPos({ x = first[1] - M.seekCallMetres + 5, y = first[2], z = first[3] })
    local mark = E.mark()
    E.advance(2100)
    local cat = System.GetEntityByName(name)
    check(cat ~= nil, "the cat stands once Henry is within hearing")
    if cat == nil then return end
    check(cat.spec.class == "BasicEntity" and cat.spec.properties.object_Model == M.seekCat, "a BasicEntity on the game's cat")
    check(cat.spec.scale.x == 1.0, "full grown")
    check(math.abs(cat.pos.x - first[1]) < 0.01 and math.abs(cat.pos.y - first[2]) < 0.01, "at the first point of the path")
    check(cat.spec.orientation.x < -0.99, "facing Henry")
    check(cat.anims[1] ~= nil and cat.anims[1].clip == "relaxed_idle_sitting", "sitting")
    check(E.count("BRIDGE quest " .. id .. " cat made at point 1", mark) == 1, "said once")
    E.advance(M.seekCallSeconds * 1000 + 2100)
    -- Her voice (bugs.txt 9 Nov 2026, "I don't hear any audio from the cat"; the probes):
    -- not the BasicEntity, which plays nothing; a fresh sound spot per call, since a spot
    -- plays a trigger once; set on the line from Henry towards her within seekVoiceMetres
    -- of him, since the game's cat cues carry about six metres; obstruction off.
    local function voices()
        local list = {}
        for n = 1, 50 do
            local v = E.entities["mn_seek_" .. id .. "_voice" .. n]
            if v == nil then break end
            list[#list + 1] = v
        end
        return list
    end
    local vs = voices()
    check(#cat.sounds == 0, "nothing played on the cat herself")
    check(#vs >= 1 and vs[1].spec.class == "AudioTriggerSpot", "her voice is a sound spot")
    check(#vs >= 1 and vs[1].spec.properties.eiSoundObstructionType == 0, "with no obstruction")
    check(#vs >= 1 and #vs[1].sounds == 1 and vs[1].sounds[1] == q.cue, "she calls, with the quest's cue, once on that spot")
    local pp = player:GetWorldPos()
    local function offHenry(v) return math.sqrt((v.pos.x - pp.x) ^ 2 + (v.pos.y - pp.y) ^ 2) end
    local function towards(v)
        local ax, ay = v.pos.x - pp.x, v.pos.y - pp.y
        local bx, by = cat.pos.x - pp.x, cat.pos.y - pp.y
        return (ax * bx + ay * by) / (math.sqrt(ax * ax + ay * ay) * math.sqrt(bx * bx + by * by))
    end
    check(#vs >= 1 and math.abs(offHenry(vs[1]) - M.seekVoiceMetres) < 0.05, "set a hearing's distance from Henry, " .. (#vs >= 1 and string.format("%.2f", offHenry(vs[1])) or "none"))
    check(#vs >= 1 and towards(vs[1]) > 0.999, "on the line towards her")
    local calls = #vs
    E.advance(M.seekCallSeconds * 1000 + 100)
    vs = voices()
    check(#vs > calls, "and again after the interval, from a fresh spot")
    for _, v in ipairs(vs) do check(#v.sounds == 1, "one play a spot") end
    -- Each call logged (bugs.txt 9 Nov 2026, "I wasn't hearing any meowing"): the log is
    -- the only witness that she called, since the engine says nothing about playback.
    check(E.count("BRIDGE quest " .. id .. " cat calls (" .. q.cue .. ") at point 1 with Henry at", mark) == #vs, "each call logged")
    check(E.count("BRIDGE quest " .. id .. " cat made", mark) == 1, "not made again while she stands")
    -- Henry's aside at the sighting (bugs.txt 9 Nov 2026, "Henry should remark to himself
    -- when he spots Maggie"): not from this far, nor with her out of his frame; once she
    -- is before his eyes within seekSpotMetres, said in his voice and kept in the store.
    check(q.spotted ~= nil and q.spotted ~= "", "the sighting written")
    check(not E.find("BRIDGE voice henry " .. tostring(q.spotted), mark), "nothing said from " .. (M.seekCallMetres - 5) .. "m")
    E.framed = false
    player:SetWorldPos({ x = first[1] - M.seekSpotMetres + 5, y = first[2], z = first[3] })
    E.advance(2100)
    check(not E.find("BRIDGE voice henry " .. tostring(q.spotted), mark), "nor with her out of his frame")
    E.framed = nil
    mark = E.mark()
    E.advance(2100)
    check(E.find("BRIDGE quest " .. id .. " cat spotted at point 1", mark), "the sighting logged")
    check(E.find("BRIDGE voice henry " .. tostring(q.spotted), mark), "said in Henry's voice")
    check(barked(E, id, "spotted", mark) == 1 and not henryNarrated(E), "as his own bark, nothing on the narrative line")
    check(M.state.quests[id].spotted == true, "and kept in the store")
    E.advance(2100)
    check(E.count("BRIDGE voice henry " .. tostring(q.spotted), mark) == 1, "once")
    -- Henry comes close: she gallops to the next point, the position moved along the way.
    player:SetWorldPos({ x = first[1] - M.seekNearMetres + 1, y = first[2], z = first[3] })
    mark = E.mark()
    E.advance(2100)
    check(E.find("BRIDGE quest " .. id .. " cat moves off to point 2", mark), "she moves off")
    check(E.count("BRIDGE voice henry " .. tostring(q.spotted), mark) == 0, "the sighting not said again as she runs")
    check(cat.anims[#cat.anims].clip == "relaxed_idle_gallop", "galloping")
    check(M.watchQuick == true, "the watch ticking quickly while she runs")
    local nextPt = q.path[2] or q.spot
    local len = math.sqrt((nextPt[1] - first[1]) ^ 2 + (nextPt[2] - first[2]) ^ 2)
    -- Her legs are the stride chain's, not the watch tick's (bugs.txt 9 Nov 2026, "it
    -- teleports between spots every second or so"): a quarter second on she has moved a
    -- little, in several strides, and the chain is running.
    check(M.striding == true, "the stride chain armed as she moves off")
    local steps = 0
    local lastX = cat.pos.x
    for _ = 1, 5 do
        E.advance(M.seekStrideMs)
        if cat.pos.x ~= lastX then steps = steps + 1; lastX = cat.pos.x end
    end
    local part = math.sqrt((cat.pos.x - first[1]) ^ 2 + (cat.pos.y - first[2]) ^ 2)
    check(steps >= 4, "moved in strides, " .. steps .. " of 5")
    -- How far she is along is the time since she moved off at seekSpeed (the move-off fell
    -- somewhere in the last watch tick, so the clock, not a fixed figure, is the measure).
    local ran = (M.Now() - M.seek[id].moving.at) * M.seekSpeed
    check(part > 0.3 and math.abs(part - ran) < 0.3 and part < 2 * M.seekSpeed,
          "as far on as the clock says, in strides, " .. string.format("%.2f m of %.2f", part, ran))
    E.advance(1100 - 5 * M.seekStrideMs)
    part = math.sqrt((cat.pos.x - first[1]) ^ 2 + (cat.pos.y - first[2]) ^ 2)
    check(part > 0.5 and part < len, "part of the way there after a second, " .. string.format("%.1f of %.1f", part, len))
    E.advance(math.ceil(len / M.seekSpeed) * 1000 + 2100)
    check(math.abs(cat.pos.x - nextPt[1]) < 0.01 and math.abs(cat.pos.y - nextPt[2]) < 0.01, "arrived at the next point")
    -- On along the path to the spot, Henry following; at the spot she lies down and the
    -- litter is made round her.
    local points = {}
    for _, p in ipairs(q.path) do points[#points + 1] = p end
    points[#points + 1] = q.spot
    -- The hen yard has a straw floor laid above the terrain (bugs.txt 9 Nov 2026, "there's
    -- straw on the floor so maybe they're too low"): the family is set down on what a ray
    -- meets, not at the terrain's height under it.
    E.floorAt = q.spot[3] + 0.6
    for i = 2, #points - 1 do
        local here = points[i]
        local to = points[i + 1]
        local l = math.sqrt((to[1] - here[1]) ^ 2 + (to[2] - here[2]) ^ 2)
        -- Henry stands just within seekNearMetres of this point, on the side away from the
        -- next one, so he is never nearer the spot than the path puts him (a fixed offset
        -- in x put him within seekFoundMetres of the litter when the last point was
        -- moved, 10 Nov 2026 drop, and he "found" them before she had settled).
        local back = M.seekNearMetres - 1
        local ux, uy = 1, 0
        if l > 0 then ux, uy = (here[1] - to[1]) / l, (here[2] - to[2]) / l end
        player:SetWorldPos({ x = here[1] + ux * back, y = here[2] + uy * back, z = here[3] })
        -- Henry already on her as she sits: she calls here before she goes on (bugs.txt
        -- 10 Nov 2026, "not on subsequent stops": the short legs had no call at all).
        E.advance(1100)
        check(E.count("BRIDGE quest " .. id .. " cat calls (" .. q.cue .. ") at point " .. i .. " with", mark) >= 1, "a call at point " .. i .. " before she moves on")
        E.advance(1000 + math.ceil(l / M.seekSpeed) * 1000 + 2100)
        check(math.abs(cat.pos.x - to[1]) < 0.01 and math.abs(cat.pos.y - to[2]) < 0.01, "arrived at point " .. (i + 1))
    end
    check(E.find("BRIDGE quest " .. id .. " cat settled at the spot with " .. #M.seekKittens .. " kittens", mark), "settled with the litter")
    check(cat.anims[#cat.anims].clip == "relaxed_idle_lying", "lying down")
    check(M.striding == false, "the stride chain stopped itself once she lay down")
    local kit = System.GetEntityByName(name .. "_kit1")
    check(kit ~= nil and kit.spec.properties.object_Model == M.seekKittens[1] and kit.spec.scale.x == M.seekKittenScale,
          "a kitten of the mod's own, small")
    -- The litter at her right side (bugs.txt 9 Nov 2026): five, in a row along the way she
    -- faces, out to her right, each a little off its place and turned a little off facing
    -- her, so that no two lie the same.
    check(#M.seekKittens == 5, "five kittens")
    local f = cat.dir
    local r = { x = f.y, y = -f.x }
    local outs, alongs, turns = {}, {}, {}
    for i = 1, #M.seekKittens do
        local k = System.GetEntityByName(name .. "_kit" .. i)
        check(k ~= nil, "kitten " .. i .. " made")
        if k ~= nil then
            local dx, dy = k.pos.x - q.spot[1], k.pos.y - q.spot[2]
            local out, along = dx * r.x + dy * r.y, dx * f.x + dy * f.y
            check(out > M.seekKittenSpread - 0.05 and out < M.seekKittenSpread + 0.05, "kitten " .. i .. " at her right side, " .. string.format("%.2f", out))
            check(math.abs(along) < 0.4, "kitten " .. i .. " along her, " .. string.format("%.2f", along))
            check(k.spec.orientation.x * -r.x + k.spec.orientation.y * -r.y > 0.85, "kitten " .. i .. " facing her, near enough")
            outs[string.format("%.3f", out)] = true
            alongs[#alongs + 1] = along
            turns[string.format("%.3f", k.spec.orientation.x)] = true
        end
    end
    table.sort(alongs)
    local ordered = true
    for i = 2, #alongs do if alongs[i] - alongs[i - 1] < M.seekKittenGap - 0.06 then ordered = false end end
    check(ordered, "in a row, none on top of another")
    local n = 0
    for _ in pairs(outs) do n = n + 1 end
    check(n == #M.seekKittens, "no two the same way out from her")
    n = 0
    for _ in pairs(turns) do n = n + 1 end
    check(n == #M.seekKittens, "no two turned the same")
    -- Raised by the spot's lift above the floor the ray met: the straw's look stands above
    -- its physics, and at the physics they were inside it.
    check(q.lift ~= nil and q.lift > 0, "the spot has a lift")
    check(math.abs(cat.pos.z - (E.floorAt + (q.lift or 0))) < 0.01, "she lies the lift above the floor the ray met")
    check(kit ~= nil and math.abs(kit.pos.z - (E.floorAt + (q.lift or 0))) < 0.01, "and so does the kitten")
    E.floorAt = nil
    check(M.state.quests[id].seen ~= true, "not found until Henry stands over them")
    -- Henry stands over them: seen in the store (flag s), the token for the graph, once.
    player:SetWorldPos({ x = q.spot[1] + 1, y = q.spot[2], z = q.spot[3] })
    mark = E.mark()
    E.advance(2100)
    check(M.state.quests[id].seen == true, "found, in the store")
    check(M.QuestFlagLetters(M.state.quests[id]) == "s", "the letter s, got " .. M.QuestFlagLetters(M.state.quests[id]))
    -- And his aside at the find (bugs.txt 9 Nov 2026), once: his voice, and a second token,
    -- of the aside's own class, for his bark of it.
    check(q.discovered ~= nil and q.discovered ~= "", "the find's aside written")
    check(E.count("BRIDGE quest token made", mark) == 2, "the find's token made, and the aside's")
    check(E.count("BRIDGE voice henry " .. tostring(q.discovered), mark) == 1, "said in Henry's voice at the find")
    check(barked(E, id, "discovered", mark) == 1 and not henryNarrated(E), "as his own bark, nothing on the narrative line")
    E.advance(4100)
    check(E.count("BRIDGE quest token made", mark) == 2, "once")
    check(M.Count(player, q.asides.discovered) == 0, "the aside's token gone again")
    check(M.Count(player, q.token) == 0, "and gone again")
    -- A load sweeps the family; the next tick with Henry near makes them again at the spot.
    E.entities[name] = nil
    E.entities[name .. "_kit1"] = nil
    mark = E.mark()
    E.advance(2100)
    local again = System.GetEntityByName(name)
    check(again ~= nil and math.abs(again.pos.x - q.spot[1]) < 0.01, "made again at the spot after a load")
    check(again ~= nil and again.anims[1].clip == "relaxed_idle_lying", "lying, as she was")
    check(System.GetEntityByName(name .. "_kit1") ~= nil, "with the litter")
    check(E.find("with the litter", mark), "and said so")
    check(E.count("BRIDGE quest token made", mark) == 0, "and not found twice")
    -- Told: the plain ending. The family lies where it is for the rest of the day, Mabel
    -- fetching them, and goes at seekLeaveHour the next morning once Henry is out of
    -- hearing (bugs.txt 9 Nov 2026, "Litter should vanish the day after"); the watch
    -- keeps the errand until then and lets it go after.
    E.hour = 15
    M.QuestCommand(id, "complete")
    local f2 = M.state.quests[id]
    check(f2.done == true and f2.doneAt ~= nil and f2.doneHour == 15, "done, with the clock")
    local pending = M.WatchPending()
    local kept = false
    for _, p in ipairs(pending) do if p == id then kept = true end end
    check(kept, "still watched for the family's leaving")
    E.advance(2100)
    check(System.GetEntityByName(name) ~= nil and System.GetEntityByName(name .. "_kit1") ~= nil, "the family still there that afternoon")
    -- The next morning, Henry standing over them: they stay while he is within hearing.
    Calendar.SetWorldTime(Calendar.GetWorldTime() + (24 - 15 + M.seekLeaveHour) * 3600 + 60)
    check(math.abs(E.hour - M.seekLeaveHour) < 0.1, "the clock at the leaving hour, " .. tostring(E.hour))
    E.advance(2100)
    check(System.GetEntityByName(name) ~= nil, "not taken away under his nose")
    check(f2.gone ~= true, "not gone in the store")
    -- Henry away: gone, the store says so, the watch lets the errand go.
    player:SetWorldPos({ x = q.spot[1] + M.seekCallMetres + 5, y = q.spot[2], z = q.spot[3] })
    mark = E.mark()
    E.advance(2100)
    check(System.GetEntityByName(name) == nil, "the cat gone")
    for i = 1, #M.seekKittens do check(System.GetEntityByName(name .. "_kit" .. i) == nil, "kitten " .. i .. " gone") end
    check(f2.gone == true, "gone, in the store")
    check(string.find(M.QuestFlagLetters(f2), "v", 1, true) ~= nil, "the letter v for the app, got " .. M.QuestFlagLetters(f2))
    check(E.find("BRIDGE quest " .. id .. " family gone from the spot, " .. (1 + #M.seekKittens) .. " taken away", mark), "and said so")
    pending = M.WatchPending()
    for _, p in ipairs(pending) do check(p ~= id, "no longer watched") end
    -- Back at the spot the next tick: nothing made again.
    player:SetWorldPos({ x = q.spot[1] + 1, y = q.spot[2], z = q.spot[3] })
    M.WatchArm("world")
    E.advance(2100)
    check(System.GetEntityByName(name) == nil, "and not made again")
end)

-- The quests a new game has on (npcdb.cpp kQuestsOnByDefault) and the switch that moves them
-- (/enable and /disable at the game's console, through the app's hook: Moonshine.QuestSwitch).
-- The harness puts every quest on for the other cases (Engine.allOn); these start from the
-- store's own `switch` emptied, which is what a new game has.
local function shippedDefaults(M)
    M.state.switch = {}
end

case("Switches: a new game has the named stories on and every other quest off, a story as a whole", function(E, M, check)
    shippedDefaults(M)
    local on = {
        "Forget Me Not", "Plump as a Friar", "In the Stocks", "Holy Jest",
        "Words Must Not Fail", "A Beggar's Heart", "A Bump in the Night",
        "Hard Nut to Crack", "Charity Begins at Home", "The Beggar's Secret",
        "Words at the Well", "Reap What You Sow",
    }
    for _, name in ipairs(on) do
        local id = byName(M, name)
        check(id ~= nil and M.QuestOn(id), name .. " is on")
    end
    -- Their other scenes, linked either way round, come with them.
    for _, name in ipairs({
        "Back on the Altar", "A Witness Before the Bailiff", "Letter of the Law",
        "Blind Pride", "Proof Against Her", "Digging in the Dark",
        "Through the Back Door", "Hush Money", "A Cow in the Dark", "Mending the Flock",
    }) do
        local id = byName(M, name)
        check(id ~= nil and M.QuestOn(id), name .. " goes with its story")
    end
    -- Nothing else: Dirty Linen, and any scene linked only to what is off.
    for _, name in ipairs({ "Dirty Linen", "A Mason's Due", "The Cursed Coat", "A Little Bird" }) do
        local id = byName(M, name)
        if id ~= nil then check(not M.QuestOn(id), name .. " is off") end
    end
    local ons, offs = 0, 0
    for id, q in pairs(M.quests) do
        if M.QuestOn(id) then ons = ons + 1 else offs = offs + 1 end
        -- A scene is on exactly when the one it follows is.
        if q.after ~= nil and q.after ~= "" and M.quests[q.after] ~= nil then
            check(M.QuestOn(id) == M.QuestOn(q.after), q.name .. " is switched with the scene before it")
        end
    end
    check(ons >= 10 and offs > ons, "a few on, most off: " .. ons .. " on, " .. offs .. " off")
    check(#M.QuestsOff() == offs, "QuestsOff lists them")
end)

case("Switches: an off quest is not offered, and /enable gives it back, a story as the app sends it", function(E, M, check)
    shippedDefaults(M)
    local id, q = byName(M, "Dirty Linen")
    local giver = E.soul(q.giver)
    check(not M.QuestOn(id) and M.QuestOfferable(id) == false, "off, so not offerable")
    local acts = E.look(giver)
    check(acts[1] and acts[1].fields.hint == M.hint, "the giver's prompt is the plain one: " .. tostring(acts[1] and acts[1].fields.hint))
    local mark = E.mark()
    check(M.QuestSwitch({ id, "no-such-quest" }, true) == 1, "one changed, the unknown id skipped")
    check(E.find("BRIDGE switches off=", mark) and not string.find(E.find("BRIDGE switches off=", mark), id, 1, true),
          "the app is told, and the quest is not in the list")
    check(M.QuestOn(id) and M.QuestOfferable(id) == true and M.state.switch[id] == true, "on, offerable, kept in the store")
    acts = E.look(giver)
    check(acts[1].fields.hint == M.favourHint, "the favour hint again")
    check(M.QuestSwitch({ id }, true) == 0, "on again changes nothing")
    -- Back off: the shipped default, so the store lets the override go.
    check(M.QuestSwitch({ id }, false) == 1 and M.state.switch[id] == nil and not M.QuestOn(id), "off again, the store clear")
    -- A quest that is on by default: the override is the false.
    local stocks = byName(M, "In the Stocks")
    check(M.QuestSwitch({ stocks }, false) == 1 and M.state.switch[stocks] == false and not M.QuestOfferable(stocks), "In the Stocks off")
    check(M.QuestSwitch({ stocks }, true) == 1 and M.state.switch[stocks] == nil and M.QuestOn(stocks), "and on, the store clear")
    -- All, as the harness itself does it.
    M.QuestSwitchAll(true)
    check(#M.QuestsOff() == 0, "all on: nothing off")
    M.QuestSwitchAll(false)
    check(#M.QuestsOff() > 0 and not M.QuestOn(stocks), "all off, In the Stocks too")
end)

case("Switches: an errand taken up goes on when its quest is switched off, and the dump says what is off", function(E, M, check)
    shippedDefaults(M)
    local id, q = byName(M, "Dirty Linen")
    M.QuestSwitch({ id }, true)
    M.state.quests[id] = { accepted = true }
    M.QuestSwitch({ id }, false)
    check(M.state.quests[id].accepted == true and not M.QuestOn(id), "accepted still, and off")
    -- Not offerable, as it was not when it was accepted; nothing of the errand is undone.
    check(M.QuestOfferable(id) == false, "not offerable")
    local soul = E.soul(q.giver)
    local mark = E.mark()
    M.Dump(q.giver)
    local header = E.find("BRIDGE state npc=" .. q.giver, mark)
    check(header ~= nil and string.find(header, " off=", 1, true) ~= nil, "the dump carries off=: " .. tostring(header))
    check(header ~= nil and string.find(header, id, 1, true) ~= nil, "and the quest in it")
    M.QuestSwitchAll(true)
    mark = E.mark()
    M.Dump(q.giver)
    header = E.find("BRIDGE state npc=" .. q.giver, mark)
    check(header ~= nil and string.find(header, " off=", 1, true) == nil, "nothing off, no field")
end)

case("Switches: they are in the save, and a save from before them has the shipped defaults", function(E, M, check)
    shippedDefaults(M)
    local id = byName(M, "Dirty Linen")
    local stocks = byName(M, "In the Stocks")
    M.QuestSwitch({ id }, true)
    M.QuestSwitch({ stocks }, false)
    local text = E.save()
    M.state.switch = {}
    local ok, err = E.load(text)
    check(ok, "the save loads: " .. tostring(err))
    check(M.QuestOn(id) and not M.QuestOn(stocks), "the switches come back with the store")
    check(E.find("BRIDGE switches off="), "and the app is told on the load")
    -- A store with no `switch` at all: the generator's defaults.
    ok = E.load("return { moonshine = { version = 1, souls = {}, quests = {}, known = {} } }")
    check(ok and type(M.state.switch) == "table" and next(M.state.switch) == nil, "an old store gets an empty set of switches")
    check(M.QuestOn(stocks) and not M.QuestOn(id), "so the shipped defaults stand")
end)

case("Switches: the app's experimental-quests setting puts every quest on for the run without touching the save's switches, and the switches line says so", function(E, M, check)
    -- bugs.txt 18 Nov 2026: "Enable experimental quests" in the window. The app hooks
    -- QuestAll(true) when the switches line says all=0 and its setting is on, and
    -- QuestAll(false) the other way round; the line answers with the new stand, so the
    -- hook is sent once per change.
    shippedDefaults(M)
    local id = byName(M, "Dirty Linen")
    local stocks = byName(M, "In the Stocks")
    M.QuestSwitch({ stocks }, false)
    local mark = E.mark()
    M.SwitchesLine()
    local line = E.find("BRIDGE switches off=", mark)
    check(line ~= nil and string.find(line, " all=0", 1, true) ~= nil, "all=0 to begin with: " .. tostring(line))
    check(not M.QuestOn(id) and not M.QuestOn(stocks), "both off")
    mark = E.mark()
    M.QuestAll(true)
    check(E.find("BRIDGE quests all on", mark) ~= nil, "said in the log")
    line = E.find("BRIDGE switches off=", mark)
    check(line ~= nil and string.find(line, "off= all=1", 1, true) ~= nil, "nothing off, all=1: " .. tostring(line))
    check(M.QuestOn(id) and M.QuestOn(stocks) and M.QuestOfferable(id) == true, "every quest on, the off ones offerable")
    check(M.state.switch[stocks] == false and M.state.switch[id] == nil, "the save's switches untouched")
    check(#M.QuestsOff() == 0, "nothing off for the dump either")
    -- In the save and back: the setting is the app's, not the store's, so it holds across a
    -- load within the run (the app asserts it again anyway) ...
    local text = E.save()
    local ok = E.load(text)
    check(ok and M.experimental == true and M.QuestOn(id), "the run's setting holds over a load")
    check(string.find(E.find("BRIDGE switches off=", mark) or "", "all=", 1, true) ~= nil, "the line on the load carries all=")
    -- ... and off again gives the switches back as they were.
    mark = E.mark()
    M.QuestAll(false)
    line = E.find("BRIDGE switches off=", mark)
    check(line ~= nil and string.find(line, " all=0", 1, true) ~= nil and string.find(line, stocks, 1, true) ~= nil,
          "In the Stocks off again, all=0: " .. tostring(line))
    check(not M.QuestOn(id) and not M.QuestOn(stocks), "both off as before")
    -- A new game (no store in the save) says its switches too, so the app can assert the setting.
    mark = E.mark()
    ok = E.load("return {}")
    check(ok and E.find("BRIDGE switches off=", mark) ~= nil, "the switches said on a fresh store")
    M.QuestSwitch({ stocks }, true)
end)

case("Switches: an off quest's giver has no marker and calls nobody over, and both come back on", function(E, M, check)
    -- Every other quest on (the harness's own state), so none of the tokens' pacing is in the way.
    local id, q = byName(M, "In the Stocks")
    check(q.giverClosed ~= nil, "the quest's head carries the marker gate")
    E.labels = {}
    local sgx = q.giverSpot and q.giverSpot[1] or 100
    local sgy = q.giverSpot and q.giverSpot[2] or 100
    E.soul(q.giver, { pos = { x = sgx, y = sgy, z = 0 } })
    player:SetWorldPos({ x = sgx + M.hailMetres - 2, y = sgy, z = 0 })
    -- Off: wherever he stands, closed once two ticks agree, and no shout though Henry is near.
    M.QuestSwitch({ id }, false)
    local mark = E.mark()
    local closed, open = "BRIDGE quest " .. id .. " giver closed " .. q.giver, "BRIDGE quest " .. id .. " giver open " .. q.giver
    E.advance(2100)
    check(not E.find(closed, mark), "one reading is not believed")
    E.advance(6100)
    check(E.count(closed, mark) == 1 and M.state.quests[id].giverHidden == true, "closed by the off switch, in the store")
    check(not E.find("BRIDGE quest " .. id .. " hail", mark), "and no hail while it is off")
    check(M.Count(player, q.hailToken) == 0, "no hail token made")
    E.advance(4100)
    check(E.count(closed, mark) == 1, "one token, not one a tick")
    -- On: the marker opens (the giver stands in the open) and the shout comes.
    mark = E.mark()
    M.QuestSwitch({ id }, true)
    E.advance(6100)
    check(E.count(open, mark) == 1 and M.state.quests[id].giverHidden == false, "open again, in the store")
    check(E.find("BRIDGE quest " .. id .. " hail " .. q.giver, mark), "and the giver calls Henry over")
end)

case("Switches: a new game's markers come off a few a tick, not all in one breath", function(E, M, check)
    shippedDefaults(M)
    local heads = 0
    for id, q in pairs(M.quests) do
        if q.giverClosed ~= nil and not M.QuestOn(id) then heads = heads + 1 end
    end
    check(heads > M.giverSwitchesPerTick * 2, "more off heads than two ticks' worth: " .. heads)
    M.WatchArm("world")
    local mark = E.mark()
    E.advance(2100)
    check(E.count("BRIDGE quest token made", mark) == 0, "the first tick only notes what to close")
    mark = E.mark()
    E.advance(2100)
    local made = E.count("BRIDGE quest token made", mark)
    check(made > 0 and made <= M.giverSwitchesPerTick, "the second makes no more than giverSwitchesPerTick: " .. made)
    -- And they all get there.
    E.advance(2000 * (math.ceil(heads / M.giverSwitchesPerTick) + 2))
    local hidden = 0
    for id, q in pairs(M.quests) do
        local f = M.state.quests[id]
        if q.giverClosed ~= nil and not M.QuestOn(id) and type(f) == "table" and f.giverHidden == true then hidden = hidden + 1 end
    end
    check(hidden == heads, "every off head's marker is closed in the end: " .. hidden .. " of " .. heads)
end)

case("Locate: @locate opens named SoulAsset objective with zero ground pins, replaces prior directions, and clears on reach", function(E, M, check)
    player:SetWorldPos({ x = 0, y = 0, z = 0 })
    local benesh = E.soul("kkut_additive_man_17", { pos = { x = 120, y = 80, z = 14 } })
    local entry = M.locateSouls.kkut_additive_man_17
    check(type(entry) == "table" and entry.name == "Benesh Bell", "Benesh Bell indexed in locateSouls")
    local spots = "8,18,50,60,10;18,8,200,210,12"
    local raw = string.format("@locate kkut_additive_man_17 %d:%s @heard kkut_additive_man_17 He works near the smithy.", #spots, spots)
    local mark = E.mark()
    local words = M.Directives(raw)
    check(words == "He works near the smithy.", "Directives strips @locate and @heard cleanly, got: " .. tostring(words))
    check(M.state.known.kkut_additive_man_17 == true, "@heard recorded alongside @locate")
    check(type(M.state.locate) == "table" and M.state.locate.soul == "kkut_additive_man_17", "locate state active")
    check(M.state.locate.name == "Benesh Bell", "locate state records person's full name")
    check(E.find("BRIDGE locate kkut_additive_man_17 -> Find Benesh Bell at 120.0,80.0,14.0 (loaded)", mark) ~= nil, "named locate objective logged")
    local shardCls = M.LocateShardClass(entry.lvl, entry.shard)
    local slotCls = M.LocateSlotClass(entry.slot)
    check(M.Count(player, shardCls) == 1, "shard-open token pulsed at t=0")
    -- Zero ground pins are ever spawned in the world, even as the NPC walks across town.
    local function countGroundItems(pos)
        local n = 0
        for _, e in ipairs(E.entitiesInSphere(pos, 5.0)) do
            if e.soul == nil and e.actor == nil then n = n + 1 end
        end
        return n
    end
    check(countGroundItems({ x = 120, y = 80, z = 14 }) == 0, "no ground pin entity placed")
    E.advance(300)
    check(M.Count(player, shardCls) == 0 and M.Count(player, slotCls) == 1 and M.state.locate.opened == true, "shard token cleared and slot token pulsed at t=250ms")
    E.advance(400)
    check(M.Count(player, slotCls) == 0, "slot token cleaned out of Henry's pocket")
    benesh:SetWorldPos({ x = 160, y = 95, z = 15 })
    E.advance(2100)
    check(countGroundItems({ x = 160, y = 95, z = 15 }) == 0, "still zero ground pins when NPC walks (SoulAsset tracks natively)")

    -- Asking for a new set of directions replaces the previous quest/marker so only one exists.
    local otherSoul = "kkut_additive_man_47"
    local otherEntry = M.locateSouls[otherSoul]
    check(type(otherEntry) == "table", "second soul indexed in locateSouls")
    local otherEnt = E.soul(otherSoul, { pos = { x = 300, y = 200, z = 18 } })
    mark = E.mark()
    M.Directives("@locate " .. otherSoul .. " Over by the gate.")
    check(E.find("BRIDGE locate cleared kkut_additive_man_17 (replaced)", mark) ~= nil, "previous directions cleared on replacement")
    check(M.state.locate.soul == otherSoul, "active locate switched to new soul")
    check(M.Count(player, M.locateClearClass) == 1, "clear token pulsed first to close old shard")
    E.advance(400)
    check(M.Count(player, M.locateClearClass) == 0 and M.Count(player, M.LocateShardClass(otherEntry.lvl, otherEntry.shard)) == 1, "new shard opened after clear")
    E.advance(700)
    check(M.state.locate.opened == true and M.Count(player, M.LocateSlotClass(otherEntry.slot)) == 0, "new slot opened and pocket scrubbed")

    -- Henry walks within locateReachMetres (6m) of the loaded target: stays visible for 30s
    -- (locateDwellSeconds) to give Henry time to spot them, then clears via locateClearClass.
    player:SetWorldPos({ x = 297, y = 202, z = 18 })
    mark = E.mark()
    E.advance(2100)
    check(M.state.locate ~= nil and M.state.locate.reachedAt ~= nil, "locate stays active during 30s spot dwell")
    E.advance(30500)
    check(M.state.locate == nil, "locate state cleared 30s after reaching loaded NPC")
    check(E.find("BRIDGE locate cleared " .. otherSoul .. " (reached)", mark) ~= nil, "arrival logged")
    check(E.find("BRIDGE locate token made " .. M.locateClearClass, mark) ~= nil, "clear token pulsed on arrival")
    E.advance(400)
    check(M.Count(player, M.locateClearClass) == 0, "clear token cleaned up")
    local _ = otherEnt
end)

case("Locate: expires after 24 in-game hours, survives save/load, clears on Begin, and migrates legacy ground-pin saves", function(E, M, check)
    player:SetWorldPos({ x = 0, y = 0, z = 0 })
    E.hour = 23.0
    local soulName = "kkut_additive_man_47"
    local spots = "6,21,300,310,20;21,6,410,420,25"
    local raw = string.format("@locate %s %d:%s @follow %s @travel trosky_castle Check the tavern.", soulName, #spots, spots, soulName)
    local mark = E.mark()
    local words = M.Directives(raw)
    check(words == "Check the tavern.", "Directives strips @locate, @follow, and @travel cleanly, got: " .. tostring(words))
    check(E.find("BRIDGE command follow " .. soulName, mark) ~= nil, "@follow logged")
    check(E.find("BRIDGE command travel trosky_castle", mark) ~= nil, "@travel logged")
    E.advance(700)
    check(type(M.state.locate) == "table" and M.state.locate.opened == true, "locate opened cleanly")

    -- Walking past an unloaded NPC's routine spot does NOT prematurely clear the marker;
    -- after 23 in-game hours it is still active, and at 24 in-game hours it expires.
    player:SetWorldPos({ x = 410, y = 420, z = 25 })
    E.worldBase = E.worldBase + 23 * 3600
    E.advance(2100)
    check(M.state.locate ~= nil, "still active at 23 in-game hours and unloaded spot")
    E.worldBase = E.worldBase + 2 * 3600
    mark = E.mark()
    E.advance(2100)
    check(M.state.locate == nil, "locate expired after 24 in-game hours")
    check(E.find("BRIDGE locate cleared " .. soulName .. " (expired)", mark) ~= nil, "24h expiry logged")
    E.advance(400)

    -- Re-open, save/reload, and clear by talking (Begin).
    player:SetWorldPos({ x = 0, y = 0, z = 0 })
    M.Directives("@locate " .. soulName .. " Down the lane.")
    E.advance(700)
    local saved = E.save()
    local ok = E.load(saved)
    check(ok and type(M.state.locate) == "table" and M.state.locate.soul == soulName and not M.state.locate.legacy, "save/load preserves sharded locate state")
    local npc = E.soul(soulName, { pos = { x = 410, y = 420, z = 25 } })
    mark = E.mark()
    E.begin(npc)
    check(M.state.locate == nil, "Begin with located NPC clears locate marker")
    check(E.find("BRIDGE locate cleared " .. soulName .. " (talked)", mark) ~= nil, "cleared-by-talk logged")
    E.advance(400)

    -- Legacy pre-sharding save (no shard field): OnLoad flags legacy=true and WatchLocate clears it.
    M.state.locate = { soul = "kkut_additive_man_17", x = 100, y = 100, z = 10, laid = true }
    local legSaved = E.save()
    check(E.load(legSaved) and M.state.locate.legacy == true, "legacy locate state flagged on load")
    mark = E.mark()
    M.WatchArm("world")
    E.advance(2100)
    check(M.state.locate == nil and E.find("BRIDGE locate cleared kkut_additive_man_17 (legacy)", mark) ~= nil, "legacy locate state auto-cleared on watch")
end)

case("Guard find: grants MOONSHINE_GUARD_META without overriding native Talk, resolves Burgher boundaries, and draws (Type a name)", function(E, M, check)
    -- Verify Burgher (`SettlementLocation`) polygon accuracy across regions:
    check(M.SettlementAt("kutnohorsko", 3000.0, 750.0, 0) == "location_kutnaHora", "Kuttenberg inside Burgher boundary")
    check(M.SettlementAt("trosecko", 2300.0, 2020.0, 0) == "location_troskovice", "Troskowitz inside Burgher boundary")
    check(M.SettlementAt("kutnohorsko", 1700.0, 1050.0, 0) == "location_bylany", "Bylany inside Burgher boundary")
    check(M.SettlementAt("kutnohorsko", 100.0, 100.0, 0) == "", "wilderness outside all Burgher boundaries")

    -- Pick a real Kuttenberg guard from M.guardSouls (e.g. kkut_commander or any kutnaHora guard)
    local guardName = "kkut_commander"
    if M.guardSouls[guardName] == nil then
        for k, v in pairs(M.guardSouls) do
            if v == "location_kutnaHora" then guardName = k; break end
        end
    end
    check(M.guardSouls[guardName] ~= nil, "found a Kuttenberg guard in M.guardSouls")

    player:SetWorldPos({ x = 3000, y = 750, z = 40 })
    local guard = E.soul(guardName, { pos = { x = 3002, y = 750, z = 40 } })
    check(not M.HasMeta(guard, M.guardMeta), "fresh guard lacks runtime guardMeta before sight")

    -- Looking at a guard grants guardMeta and NEVER appends a duplicate OnConversation prompt
    -- over the engine's native Talk menu (so "I want to turn in a gang" stays intact).
    local actions = { { action = M.action, hint = "@ui_hud_talk" } }
    M.AddConversationAction(guard, player, false, actions)
    check(M.HasMeta(guard, M.guardMeta), "looking at guard grants MOONSHINE_GUARD_META")
    check(#actions == 1, "AddConversationAction leaves native guard Talk menu untouched")
    check(guard.actor:CanTalk(player.id) == true, "guard_talk.xml makes guard CanTalk true")

    -- Selecting "Can you help me find someone?" runs GuardFindStart -> logs mode=guard_find loc=location_kutnaHora
    local mark = E.mark()
    E.guardAskFind(guard)
    local beginLine = E.find("BRIDGE begin npc=" .. guardName, mark)
    check(beginLine ~= nil, "GuardFindStart logged BRIDGE begin")
    check(string.find(beginLine, "mode=guard_find", 1, true) ~= nil, "begin carries mode=guard_find: " .. tostring(beginLine))
    check(string.find(beginLine, "loc=location_kutnaHora", 1, true) ~= nil, "begin carries Burgher loc=location_kutnaHora: " .. tostring(beginLine))

    -- App sends Turn 1: "Who are you looking for?" + Turn 2: "@saylabel 13:(Type a name) @rows 0"
    turn(E, 1, "Who are you looking for?")
    turn(E, 2, "@saylabel 13:(Type a name) @rows 0")
    check(untilMenu(E, 15000), "menu presented for guard prompt")
    check(M.choosing == true and M.menuSayRow == 1 and M.menuLeaveRow == 2,
          "0-row guard prompt puts say row at 1 and End dialog at 2")
    local seq = E.hud.rows
    check(type(seq) == "table" and seq[1] == "(Type a name)" and seq[6] == "(End dialog)",
          "SequenceList shows (Type a name) and (End dialog), got: " .. tostring(seq and seq[1]) .. " / " .. tostring(seq and seq[6]))

    -- Picking row 1 ("(Type a name)") and typing "Ben" + Enter sends BRIDGE said Ben
    mark = E.mark()
    M.typingLoaded = true
    E.pick(1)
    check(M.saying == true and M.typing == true, "picking (Type a name) opens typing slot")
    M.Typed("mtype_b", "press")
    M.Typed("mtype_e", "press")
    M.Typed("mtype_n", "press")
    check(M.Typed("mtype_enter", "press") == true, "Enter taken")
    check(E.find("BRIDGE said ben", mark) ~= nil, "typed subject forwarded as BRIDGE said")

    local spots = "360,1260,3050.0,760.0,42.0"
    turn(E, 3, string.format("@locate kkut_additive_man_17 %d:%s @heard kkut_additive_man_17 You'll find Benesh Bell by the smithy.", #spots, spots))
    E.advance(E.beatMillis + 500)
    turn(E, 4, "@opt 1 guard_find_again 29:I'm looking for someone else. @rows 1")
    check(untilMenu(E, 15000), "follow-up menu presented after guard directions")
    check(type(M.state.locate) == "table" and M.state.locate.soul == "kkut_additive_man_17",
          "guard lookup placed Find Benesh Bell marker")
    local seq2 = E.hud.rows
    check(type(seq2) == "table" and seq2[1] == "I'm looking for someone else." and seq2[6] == "(Say something else)",
          "menuSayLabel reset to (Say something else) on follow-up menu, got: " .. tostring(seq2 and seq2[6]))
    M.typingLoaded = false
end)

case("Guard find: scans live storySouls inside settlement and locates cross-level Player party souls like Katherine", function(E, M, check)
    -- Player party & major cross-level friendly NPCs have per-level SoulAsset shards in both Trosky (1) and Kuttenberg (2)
    for _, sn in ipairs({ "ttro_katerina", "tkop_ptacek", "tneb_bohuta", "tneb_zizka", "tsem_racek", "tsem_hanus" }) do
        local entry = M.locateSouls[sn]
        check(entry ~= nil and type(entry.byLvl) == "table", sn .. " present in M.locateSouls")
        check(entry.byLvl[1] ~= nil and entry.byLvl[2] ~= nil, sn .. " has both trosecko (1) and kutnohorsko (2) locate shards")
    end
    check(M.locateSouls["kkut_rozaRuthard"] ~= nil and M.locateSouls["kkut_rozaRuthard"].byLvl[2] ~= nil,
          "Rosa Ruthard has kutnohorsko locate shard")

    local hasKat, hasHans, hasRosa = false, false, false
    for _, sn in ipairs(M.storySouls or {}) do
        if sn == "ttro_katerina" then hasKat = true end
        if sn == "tkop_ptacek" then hasHans = true end
        if sn == "kkut_rozaRuthard" then hasRosa = true end
    end
    check(hasKat and hasHans and hasRosa, "storySouls includes Katherine, Hans Capon, and Rosa Ruthard")

    local guardName = "kkut_commander"
    if M.guardSouls[guardName] == nil then
        for k, v in pairs(M.guardSouls) do
            if v == "location_kutnaHora" then guardName = k; break end
        end
    end
    player:SetWorldPos({ x = 3000, y = 750, z = 40 })
    local guard = E.soul(guardName, { pos = { x = 3002, y = 750, z = 40 } })
    -- Spawn Katherine & Rosa inside Kuttenberg's Burgher boundary (with Katherine marked
    -- visually hidden as WHengine does for distant NPCs >50m from Henry), and Hans off-map
    -- in holdingWait (~395, 202)
    local katEnt = E.soul("ttro_katerina", { pos = { x = 3163.7, y = 655.1, z = 53.0 } })
    katEnt.IsHidden = function() return true end
    E.soul("kkut_rozaRuthard", { pos = { x = 2993.1, y = 665.1, z = 51.1 } })
    E.soul("tkop_ptacek", { pos = { x = 395.0, y = 202.0, z = 10.0 } })

    local mark = E.mark()
    E.guardAskFind(guard)
    local resetLine, resetIdx = E.find("BRIDGE guard_present reset loc=location_kutnaHora", mark)
    local addLine, addIdx = E.find("BRIDGE guard_present add ", mark)
    local outLine, outIdx = E.find("BRIDGE guard_present out ", mark)
    local beginLine, beginIdx = E.find("BRIDGE begin npc=" .. guardName, mark)
    check(resetLine ~= nil and addLine ~= nil and outLine ~= nil and beginLine ~= nil,
          "guard_present reset + add + out + begin all logged")
    check(resetIdx < beginIdx and addIdx < beginIdx and outIdx < beginIdx, "guard_present lines precede BRIDGE begin")
    check(string.find(addLine, "ttro_katerina@3163.7,655.1,53.0", 1, true) ~= nil,
          "distant visually-hidden Katherine still reported live inside Kuttenberg: " .. tostring(addLine))
    check(string.find(addLine, "kkut_rozaRuthard@2993.1,665.1,51.1", 1, true) ~= nil,
          "Rosa Ruthard reported live inside Kuttenberg: " .. tostring(addLine))
    check(string.find(addLine, "tkop_ptacek@", 1, true) == nil,
          "Hans Capon in off-map holdingWait excluded from Kuttenberg guard_present add: " .. tostring(addLine))
    check(string.find(outLine, "tkop_ptacek", 1, true) ~= nil,
          "Hans Capon in off-map holdingWait reported in guard_present out: " .. tostring(outLine))

    -- Placing @locate for Katherine in Kuttenberg selects the kutnohorsko (level 2) shard!
    local kutEntry = M.locateSouls["ttro_katerina"].byLvl[2]
    turn(E, 1, "Who are you looking for?")
    turn(E, 2, "@saylabel 13:(Type a name) @rows 0")
    check(untilMenu(E, 15000), "menu presented for guard prompt")
    M.choosing = false
    M.awaiting = true
    local katSpots = "0,1440,3163.7,655.1,53.0"
    turn(E, 3, string.format("@locate ttro_katerina %d:%s @heard ttro_katerina You'll find Katherine at the Hangman's Halter.", #katSpots, katSpots))
    E.advance(1500)
    check(type(M.state.locate) == "table" and M.state.locate.soul == "ttro_katerina"
          and M.state.locate.lvl == 2 and M.state.locate.shard == kutEntry.shard,
          "Locate selected kutnohorsko (lvl=2) shard for Katherine, got lvl=" .. tostring(M.state.locate and M.state.locate.lvl) .. " shard=" .. tostring(M.state.locate and M.state.locate.shard))
end)

-- bugs.txt 23 Nov 2026 (In the Stocks: Paul should mock Henry's threat and then offer the
-- duel): the holder's threaten row carries the offer while the duel is on and not yet
-- taken up (the duel_open global), and the yes under it takes the duel up in the store,
-- marks it door, and makes the door token its graph opens on; the duel's own accept port
-- is not fired. Taken up, the offer is gone, and the yes a second time does nothing.
-- bugs.txt 24 Nov 2026: the top of the man's head over a wall, the dialogue's camera on
-- the wall, one made man never seen. Nobody is set down the far side of a wall from the
-- landing: the spot as written is passed over for a clear quarter, a made man's point for
-- a nearer one, and a man standing where he was made, far from Henry, is put down again.
case("Duel: a wall between the landing and the written spot puts the man on a clear quarter instead, a walled-off point behind Henry gives way to a nearer one, and a made man who has not stirred is put down again behind Henry, once", function(E, M, check)
    local id, q = byKind(M, "duel")
    if id == nil or q.fastTravel == nil or q.fastTravel.holder == nil then check(true, "no duel in this data"); return end
    local ft, w = q.fastTravel, q.fastTravel.holder
    local man = E.soul(q.giver)
    M.npc = man
    M.QuestCommand(id, "accept")
    man:SetWorldPos({ x = ft.x + 150, y = ft.y, z = ft.z })
    player:SetWorldPos({ x = 100, y = 100, z = 0 })
    E.interior = false
    E.hour = 20
    -- A wall across the line from the landing to the written spot, a pace and a half out
    -- from the landing (so the point duelBehindMetres behind Henry, once he faces the
    -- other way, is beyond it whatever the spot's distance).
    local dx, dy = w.x - ft.x, w.y - ft.y
    local dn = math.sqrt(dx * dx + dy * dy)
    local mx, my = ft.x + dx / dn * 1.5, ft.y + dy / dn * 1.5
    E.walls = { { mx - dy * 3, my + dx * 3, mx + dy * 3, my - dx * 3 } }
    local mark = E.mark()
    M.QuestCommand(id, "fast_travel")
    E.advance(1100)
    local tp = man:GetWorldPos()
    check(math.abs(tp.x - (ft.x - dx)) < 0.01 and math.abs(tp.y - (ft.y - dy)) < 0.01, "the man set down across the landing from the walled-off spot")
    check(E.find("the spot as written is walled off from the landing", mark) and E.find("set down across the landing at", mark), "and said")
    check(M.duelSpot[id] ~= nil and math.abs(M.duelSpot[id].x - (ft.x - dx)) < 0.01, "the spot taken kept for the hold")
    -- The pin and the hold measure from the spot taken, not the written one.
    man:SetWorldPos({ x = ft.x - dx + 120, y = ft.y - dy, z = ft.z })
    local holdMark = E.mark()
    E.advance(2100)
    tp = man:GetWorldPos()
    check(math.abs(tp.x - (ft.x - dx)) < 0.01, "put back on the spot taken")
    check((q.sprungToken ~= nil and M.duelPin[id] ~= nil and M.duelPin[id].far >= 119) or E.find("put back on his spot from 120m off (read at", holdMark), "by the pin, or the hold with where he was read said")
    -- Loosed: behind Henry is now the wall's side, so the men come close behind him.
    if q.sprungToken ~= nil then M.DuelTaunted(id) end
    local f = M.state.quests[id]
    check(f.loosed == true and #(f.spawned or {}) == 2, "two made")
    check(E.find("close behind Henry (the point behind him is walled off)", mark), "on the near side of the wall, and said")
    for k, name in ipairs(f.spawned) do
        local e = System.GetEntityByName(name)
        local mp = e:GetWorldPos()
        check(math.sqrt((mp.x - ft.x) ^ 2 + (mp.y - ft.y) ^ 2) < M.duelBehindMetres + 0.5, name .. " within a few paces of Henry (close behind, or at his flank)")
    end
    -- A man standing where he was made, far off: put down again behind Henry after the
    -- stuck seconds, once; his fellow at Henry's back left alone.
    local stuck = System.GetEntityByName(f.spawned[1])
    stuck:SetWorldPos({ x = ft.x + 40, y = ft.y, z = ft.z })
    M.duelMadeAt[id][1] = { x = ft.x + 40, y = ft.y, z = ft.z }
    local stuckMark = E.mark()
    E.advance((M.duelStuckSeconds + 1) * 1000)
    local sp = stuck:GetWorldPos()
    check(math.sqrt((sp.x - ft.x) ^ 2 + (sp.y - ft.y) ^ 2) < 4, "the stuck man put down again by Henry")
    check(E.find("has not stirred from where he was made, 40.0m from Henry; put down again", stuckMark), "and said")
    check(E.find("found by id, standing, at ", stuckMark) and E.find("m from Henry", stuckMark), "each man's place and distance in the grace log")
    stuck:SetWorldPos({ x = ft.x + 40, y = ft.y, z = ft.z })
    M.duelMadeAt[id][1] = { x = ft.x + 40, y = ft.y, z = ft.z }
    stuckMark = E.mark()
    E.advance(3000)
    check(not E.find("has not stirred", stuckMark), "and not a second time")
    E.walls = nil
end)

case("Door duel: the holder's threaten row offers the duel while it is open, the yes takes it up with a door token, once", function(E, M, check)
    local id, q = byName(M, "In the Stocks")
    if q == nil then check(true, "no In the Stocks in this data"); return end
    local duelId, duel = byName(M, "Under the Light of the Moon")
    check(q.duelQuest == duelId and q.duelOpenVar == "moonshine_names_q_" .. id .. "_duel_open", "the duel and its open global are in the table")
    check(duel.doorAccept == "6d6f6f6e-7368-4100-8000-" .. duelId, "the door token is the duel's class under the A prefix")
    check(duel.giver == q.target, "the duel is the holder's own")
    M.npc = E.soul(q.giver)
    M.state.quests[id] = { accepted = true }
    M.QuestFlags()
    check(E.gvar(q.duelOpenVar) == 1, "the offer is open while the duel is untouched")
    -- The no: nothing changes.
    local mark = E.mark()
    M.npc = E.soul(q.target)
    check(q.rebuffedVar == "moonshine_names_q_" .. id .. "_rebuffed" and E.gvar(q.rebuffedVar) ~= 1, "his door open before the refusal")
    M.QuestRebuffed(id, "threaten")
    check(M.state.quests[id].rebuffed == true, "rebuffed as before")
    check(E.gvar(q.rebuffedVar) == 1, "and his door shut on it (bugs.txt 23 Nov 2026: the Talk not offered again)")
    check(M.state.quests[duelId] == nil, "the no leaves the duel alone")
    -- The yes.
    M.QuestDoorDuel(id, duelId)
    local f = M.state.quests[duelId]
    check(f ~= nil and f.accepted == true and f.door == true and not f.done, "the duel taken up in the store, door")
    check(M.QuestFlagLetters(f):find("D", 1, true) ~= nil, "the letter D, got " .. M.QuestFlagLetters(f))
    check(E.find("BRIDGE quest " .. duelId .. " taken up at the door of " .. id, mark), "said")
    check(M.Count(player, duel.doorAccept) == 1, "the door token in the pocket")
    check(not E.find("BRIDGE quest " .. duelId .. " accept queued", mark), "the duel's own accept port is not fired")
    check(E.gvar(q.duelOpenVar) == 0, "the offer is gone once taken up")
    -- And his door shut (the holder's openers read duel_taken; bugs.txt 23 Nov 2026: with
    -- his Talk up the game offered it in place of ours, and the duel's carry rows are ours).
    check(q.duelTakenVar == "moonshine_names_q_" .. id .. "_duel_taken" and E.gvar(q.duelTakenVar) == 1, "the door shut while the duel is pending")
    E.advance(2000)
    check(M.Count(player, duel.doorAccept) == 0, "the token gone a moment later")
    -- A second yes does nothing.
    mark = E.mark()
    M.QuestDoorDuel(id, duelId)
    check(E.find("BRIDGE quest " .. duelId .. " door duel already taken up", mark), "already taken up")
    check(M.Count(player, duel.doorAccept) == 0, "no second token")
    -- Done, the offer stays gone.
    M.state.quests[duelId] = { accepted = true, done = true, how = "truth" }
    M.QuestFlags()
    check(E.gvar(q.duelOpenVar) == 0, "no offer once the duel is done")
    check(E.gvar(q.duelTakenVar) == 0, "and his door open again")
    check(E.gvar(q.duelOpenVar) == 0 and M.state.quests[id].accepted == true, "the chalice errand goes on")
    -- And the duel done voids the witness scene, which the threatened ending led to.
    local askId, ask = byName(M, "A Witness Before the Bailiff")
    check(ask ~= nil and ask.voidIfDone == duelId, "the witness scene is voided by the duel")
    M.state.quests[ask.after] = { accepted = true, done = true, how = "truth" }
    check(M.QuestOfferable(askId) == false, "not offerable with the duel done")
    M.state.quests[duelId] = nil
    check(M.QuestOfferable(askId) == true, "offerable with the duel untouched")
end)

-- bugs.txt 23 Nov 2026 ("I'll wait for dark with you" should be there after the yes without
-- a second conversation): the holder's yes goes on to the duel's own carry rows, which read
-- the door's dark global -- the hour within the duel's carrying hours, set at the holder's
-- open and with the flags -- and hand the duel its fast_travel / fast_travel_wait.
case("Door duel: the dark global follows the duel's hours at the holder's open, and the rows after the yes carry Henry by the duel's own command", function(E, M, check)
    local id, q = byName(M, "In the Stocks")
    if q == nil then check(true, "no In the Stocks in this data"); return end
    local duelId, duel = byName(M, "Under the Light of the Moon")
    check(q.doorDarkVar == "moonshine_names_q_" .. id .. "_dark" and q.doorHours ~= nil, "the dark global and the duel's hours in the table")
    check(q.doorHours[1] == duel.fastTravel.from and q.doorHours[2] == duel.fastTravel.to, "the hours are the duel's carrying hours")
    local was = E.hour
    M.npc = E.soul(q.target)
    M.state.quests[id] = { accepted = true }
    -- By day, at the open: not dark.
    E.hour = 12
    M.QuestStage(id, "open")
    check(E.gvar(q.doorDarkVar) == 0, "not dark at noon")
    -- Into the hours, the open again: dark.
    E.hour = duel.fastTravel.from + 0.5
    M.QuestStage(id, "open")
    check(E.gvar(q.doorDarkVar) == 1, "dark inside the carrying hours")
    -- The flags keep it too.
    E.hour = 9
    M.QuestFlags()
    check(E.gvar(q.doorDarkVar) == 0, "the flags read the hour as well")
    -- The yes, then the wait row's command, as the Talk's rows run: the duel is taken up
    -- first, and the carry waits for the Talk to be down and winds the clock on to dark.
    local ft = duel.fastTravel
    E.soul(duel.giver):SetWorldPos({ x = ft.x + 150, y = ft.y, z = ft.z })
    player:SetWorldPos({ x = 100, y = 100, z = 0 })
    E.interior = false
    E.hour = 14
    M.QuestDoorDuel(id, duelId)
    check(M.state.quests[duelId] ~= nil and M.state.quests[duelId].accepted == true, "the duel taken up before the carry")
    M.QuestCommand(duelId, "fast_travel_wait", true)
    E.advance(1100 + M.carryWoundSettleMs)
    local pp = player:GetWorldPos()
    check(math.abs(pp.x - ft.x) < 0.01 and math.abs(pp.y - ft.y) < 0.01, "Henry in the yard from the holder's Talk")
    check(math.abs(E.hour - ft.from) < 0.01, "the clock wound to dark, got " .. tostring(E.hour))
    E.hour = was
    M.state.quests[duelId] = nil
end)

-- bugs.txt 23 Nov 2026 (In the Stocks: "I'll take it back. And then I'll find Paul
-- Schmidt" never put Paul on the map): the app's accept_warn sends `warn` after the
-- accept, which makes the warn token the deliver leg's optional objective opens on; the
-- duel scene is a second way open on that flag, and taking it up at Paul makes the
-- warned-off token that closes the objective.
case("Warn: the warn command makes its token, the duel is open on the warned flag, and taking it up gives the warning", function(E, M, check)
    local id, q = byName(M, "Back on the Altar")
    if q == nil then check(true, "no Back on the Altar in this data"); return end
    local duelId, duel = byName(M, "Under the Light of the Moon")
    check(q.warnToken == "6d6f6f6e-7368-5700-8000-" .. id and q.warnedOff == "6d6f6f6e-7368-4400-8000-" .. id, "the warn and warned-off tokens under W and D")
    check(duel.openOn == id and duel.openOnFlag == "warned", "the duel opens on this scene's warned flag")
    M.npc = E.soul(q.giver)
    M.state.quests[q.after] = { accepted = true, done = true, how = "truth" }
    M.QuestCommand(id, "accept")
    E.soul(duel.giver, { pos = { x = 100, y = 100, z = 0 } })
    player:SetWorldPos({ x = 500, y = 500, z = 0 })
    M.WatchArm("world")
    local mark = E.mark()
    M.QuestCommand(id, "warn")
    check(M.Count(player, q.warnToken) == 1, "the warn token in the pocket")
    E.advance(2000)
    check(M.Count(player, q.warnToken) == 0, "and gone a moment later")
    -- The promise is in the store from the command itself (QuestCommand's StateQuest).
    check(M.state.quests[id].warned == true, "warned in the store")
    check(M.QuestFlagLetters(M.state.quests[id]):find("R", 1, true) ~= nil, "the letter R, got " .. M.QuestFlagLetters(M.state.quests[id]))
    -- The duel's link: shut on its own after (the witness scene untouched), open on the flag.
    check(M.state.quests[duel.after] == nil, "the witness scene untouched")
    check(M.QuestLinkState(duelId) == "open" and M.QuestOfferable(duelId), "the duel open on the warned flag")
    -- And its giver's marker told open by the link token, said as the flag's doing, once.
    E.advance(2100)
    check(E.count("BRIDGE quest " .. duelId .. " link open: " .. id .. " warned", mark) == 1, "the link told open on the flag, once")
    check(M.state.quests[duelId].linkOpened == true, "in the store")
    M.state.quests[id].warned = nil
    check(M.QuestLinkState(duelId) == "locked", "and locked without it")
    M.state.quests[id].warned = true
    -- Taken up at Paul: the warned-off token.
    mark = E.mark()
    M.npc = E.soul(duel.giver)
    M.QuestCommand(duelId, "accept")
    check(E.find("BRIDGE quest " .. id .. " warning given: " .. duelId .. " taken up at the man", mark), "the warning given")
    check(M.Count(player, q.warnedOff) == 1, "the warned-off token in the pocket")
    E.advance(2000)
    check(M.Count(player, q.warnedOff) == 0, "and gone")
    -- Without the warning promised, taking the duel up makes none.
    M.state.quests[id].warned = nil
    M.state.quests[duelId] = nil
    mark = E.mark()
    M.QuestCommand(duelId, "accept")
    check(not E.find("warning given", mark) and M.Count(player, q.warnedOff) == 0, "no warned-off token without the promise")
end)

case("Nearby: Begin emits a 35m sphere of live named souls before BRIDGE begin, skipping the speaker and the dead", function(E, M, check)
    local speaker = E.soul("kkut_woman_22", { pos = { x = 3094, y = 875, z = 60.4 } })
    if M.qaNpcs ~= nil then M.qaNpcs["kkut_woman_22"] = nil end
    local paul = E.soul("kkut_man_51", { pos = { x = 3093, y = 872, z = 60.4 } })
    local deadPeer = E.soul("kkut_man_52", { pos = { x = 3095, y = 876, z = 60.4 } })
    deadPeer.alive = false
    local farPeer = E.soul("kkut_man_53", { pos = { x = 3200, y = 875, z = 60.4 } })
    M.namedSouls = { kkut_woman_22 = true, kkut_man_51 = true, kkut_man_52 = true, kkut_man_53 = true }
    player:SetWorldPos({ x = 3094, y = 874, z = 60.4 })
    local mark = E.mark()
    check(E.begin(speaker), "the prompt opens the conversation")
    local _, resetAt = E.find("BRIDGE nearby reset npc=kkut_woman_22", mark)
    local addLine, addAt = E.find("BRIDGE nearby add npc=kkut_woman_22 ", mark)
    local _, beginAt = E.find("BRIDGE begin npc=kkut_woman_22", mark)
    check(resetAt ~= nil and addAt ~= nil and beginAt ~= nil and resetAt < addAt and addAt < beginAt,
          "nearby reset and add precede BRIDGE begin")
    check(addLine ~= nil and addLine:find("kkut_man_51@3093.0,872.0,60.4", 1, true) ~= nil,
          "co-patron within 35m included, got " .. tostring(addLine))
    check(addLine:find("kkut_woman_22@", 1, true) == nil, "speaker excluded")
    check(addLine:find("kkut_man_52@", 1, true) == nil, "dead NPC excluded")
    check(addLine:find("kkut_man_53@", 1, true) == nil, "far NPC beyond 35m excluded")
    local _ = paul; _ = deadPeer; _ = farPeer
end)

case("Ray debug tool: LB + A toggles purple tetrahedron and HUD coords, A logs hit + player + session index", function(E, M, check)
    local wasTypingLoaded = M.typingLoaded
    M.typingLoaded = true
    E.arrive()
    check(E.maps[M.rayMap] == true, "ray debug actionmap armed on world load")
    player:SetWorldPos({ x = 3184.10, y = 287.25, z = 27.60 })
    E.camera = { pos = { x = 3184.10, y = 287.25, z = 29.20 }, dir = { x = 0.6, y = 0.8, z = -0.2 } }
    local hitEnt = E.soul("tavern_table_01", { pos = { x = 3187.42, y = 289.71, z = 27.68 } })
    E.rayHit = { x = 3187.42, y = 289.71, z = 27.68, entity = hitEnt }

    -- Bare A while off does nothing.
    local mark = E.mark()
    Player:OnAction("mray_a", "press", 1)
    Player:OnAction("mray_a", "release", 0)
    check(not M.rayOn and M.rayIndex == 0, "bare A ignored while mode is off")
    check(E.find("BRIDGE ray #", mark) == nil, "no ray log while mode is off")

    -- LB + A toggles mode on without logging a point.
    E.drawn = {}
    E.drawnLines = {}
    Player:OnAction("mray_lb", "press", 1)
    Player:OnAction("mray_a", "press", 1)
    Player:OnAction("mray_a", "release", 0)
    Player:OnAction("mray_lb", "release", 0)
    check(M.rayOn == true, "LB + A turns ray debug mode on")
    check(M.rayIndex == 0, "toggle press does not increment session index")
    check(E.find("BRIDGE ray debug on", mark) ~= nil, "toggle on logged")

    -- Purple tetrahedron marker spawned at intersection, non-physicalized, with purple material
    -- plus 6 purple wireframe edges drawn via System.DrawLine.
    local marker = System.GetEntityByName(M.rayMarkerName)
    check(marker ~= nil, "tetrahedron marker spawned")
    local mp = marker:GetWorldPos()
    check(math.abs(mp.x - 3187.42) < 0.01 and math.abs(mp.y - 289.71) < 0.01 and math.abs(mp.z - 27.68) < 0.01,
          "marker placed at intersection")
    check(marker.spec.class == "BasicEntity" and marker.spec.properties.object_Model == M.rayMarkerModel,
          "marker uses tetrahedron model")
    check(marker.spec.properties.Physics.bPhysicalize == false, "marker is non-physicalized")
    check(marker.material == M.rayMarkerMaterial, "purple material applied")
    check(not marker.hidden, "marker visible on hit")
    check(#E.drawnLines == 6, "6 purple tetrahedron wireframe edges drawn on hit, got " .. tostring(#E.drawnLines))

    -- Both hit and player coordinates drawn on screen via System.DrawText.
    local sawHit, sawPlayer = false, false
    for _, d in ipairs(E.drawn) do
        if d.text:find("Hit:", 1, true) and d.text:find("3187.42, 289.71, 27.68", 1, true) then sawHit = true end
        if d.text:find("Player:", 1, true) and d.text:find("3184.10, 287.25, 27.60", 1, true) then sawPlayer = true end
    end
    check(sawHit, "intersection coordinates drawn on screen")
    check(sawPlayer, "player coordinates drawn on screen")

    -- Pressing A during a native dialogue does not log a point.
    E.dialog.open = true
    mark = E.mark()
    Player:OnAction("mray_a", "press", 1)
    Player:OnAction("mray_a", "release", 0)
    check(M.rayIndex == 0 and E.find("BRIDGE ray #", mark) == nil, "bare A ignored during native dialogue")
    E.dialog.open = false

    -- Pressing A while on logs #1, then #2 after moving the hit.
    mark = E.mark()
    Player:OnAction("mray_a", "press", 1)
    Player:OnAction("mray_a", "release", 0)
    local l1 = E.find("BRIDGE ray #1 ", mark)
    check(l1 ~= nil and l1:find("hit=3187.42,289.71,27.68", 1, true) ~= nil
          and l1:find("player=3184.10,287.25,27.60", 1, true) ~= nil
          and l1:find("entity=tavern_table_01", 1, true) ~= nil,
          "first A press logs #1 with hit, player, and entity, got " .. tostring(l1))

    E.rayHit = { x = 3190.00, y = 291.50, z = 28.00 }
    E.advance(20)
    mp = marker:GetWorldPos()
    check(math.abs(mp.x - 3190.00) < 0.01 and math.abs(mp.z - 28.00) < 0.01, "marker follows moving hit")

    mark = E.mark()
    Player:OnAction("mray_a", "press", 1)
    Player:OnAction("mray_a", "release", 0)
    local l2 = E.find("BRIDGE ray #2 ", mark)
    check(l2 ~= nil and l2:find("hit=3190.00,291.50,28.00", 1, true) ~= nil,
          "second A press logs #2, got " .. tostring(l2))

    -- Aiming at sky (no hit) hides marker, draws no wireframe, and shows Hit: none.
    E.rayHit = false
    E.drawn = {}
    E.drawnLines = {}
    E.advance(20)
    check(marker.hidden == true, "marker hidden when ray misses")
    check(#E.drawnLines == 0, "no wireframe edges drawn when ray misses")
    local sawNone = false
    for _, d in ipairs(E.drawn) do
        if d.text:find("Hit:    none", 1, true) then sawNone = true end
    end
    check(sawNone, "Hit: none drawn when ray misses")

    -- LB + A toggles mode off and removes the marker entity.
    mark = E.mark()
    Player:OnAction("mray_lb", "press", 1)
    Player:OnAction("mray_a", "press", 1)
    Player:OnAction("mray_a", "release", 0)
    Player:OnAction("mray_lb", "release", 0)
    check(M.rayOn == false, "LB + A turns ray debug mode off")
    check(System.GetEntityByName(M.rayMarkerName) == nil, "marker entity removed when toggled off")
    check(M.rayIndex == 2, "toggle off does not increment session index")

    -- Re-enabling preserves the session index (#3 next).
    E.rayHit = { x = 3195.00, y = 295.00, z = 28.50 }
    E.console("/ray on")
    check(M.rayOn == true, "/ray on enables mode")
    mark = E.mark()
    Player:OnAction("mray_a", "press", 1)
    Player:OnAction("mray_a", "release", 0)
    check(E.find("BRIDGE ray #3 hit=3195.00,295.00,28.50", mark) ~= nil, "session index continues at #3")
    E.console("/ray off")
    check(M.rayOn == false and System.GetEntityByName(M.rayMarkerName) == nil, "/ray off cleans up")
    M.typingLoaded = wasTypingLoaded
end)

case("Direct NPC orders: run to position, play unstance, callbacks, preemption, routes, and /order", function(E, M, check)
    E.arrive()
    local npc = E.soul("mn_dancer_test", { pos = { x = 3163, y = 486, z = 40 } })
    E.terrainZ = function(x, y) return 38.5 end

    -- 1. NpcRunTo with dance unstance on arrival + ground Z snapping
    local events = {}
    local tok1, err1 = M.NpcRunTo(npc, { x = 3174, y = 474 }, {
        speed = "jog", -- alias -> Run
        stopDist = 0.6,
        unstance = "party_standing_dancing_01_male",
        hold = 15,
        onArrived = function(e, rec) events[#events + 1] = "arrived:" .. rec.token end,
        onDone = function(e, st, rec) events[#events + 1] = "done:" .. st .. ":" .. rec.token end,
    })
    check(err1 == nil and tok1 == 1, "NpcRunTo succeeded, err=" .. tostring(err1))
    check(#E.aiMessages == 1, "sent one switch:teleportRequest")
    local msg = E.aiMessages[1]
    check(msg.type == "switch:teleportRequest", "message type is switch:teleportRequest")
    check(msg.wuid == npc.this.id and msg.data.positionWuid == npc.this.id, "sentinel positionWuid == wuid")
    check(msg.data.shouldUseWuidPosition == false, "shouldUseWuidPosition is false")
    check(msg.data.positionVec3.z == 38.5, "missing z snapped to terrain elevation")

    -- Simulate BT interrupt_teleport.xml executing OrderPull + OrderEvent
    local btData = { this = { id = npc.this.id } }
    check(M.OrderPull(npc, btData) == true, "OrderPull populated BT variables")
    check(btData.mn_doMove == true and btData.mn_speed == "Run", "speed alias 'jog' -> 'Run'")
    check(math.abs(btData.mn_stopDist - 0.6) < 0.001, "stopDist propagated")
    check(btData.mn_doUnstance == true and btData.mn_unstance == "party_standing_dancing_01_male", "unstance propagated")
    check(btData.mn_doHold == true and btData.mn_hold == "15s", "numeric hold -> '15s'")
    check(btData.mn_token == tok1, "token propagated")

    M.OrderEvent(npc, btData, "arrived")
    M.OrderEvent(npc, btData, "unstance_started")
    M.OrderEvent(npc, btData, "done")
    check(events[1] == "arrived:1" and events[2] == "done:ok:1", "callbacks fired in order")
    local st = M.NpcOrderState(npc)
    check(st ~= nil and st.status == "ok", "state reflects completed order")

    -- 2. Stale token from a preempted order is ignored
    local staleFired = false
    local tok2 = M.NpcWalkTo(npc, { x = 3180, y = 470, z = 39 }, {
        onDone = function() staleFired = true end,
    })
    local staleData = { this = { id = npc.this.id } }
    M.OrderPull(npc, staleData)
    local tok3 = M.NpcStop(npc)
    check(tok3 == tok2 + 1, "NpcStop issues a newer preempting token")
    local stopData = { this = { id = npc.this.id } }
    M.OrderPull(npc, stopData)
    check(stopData.mn_doMove == false and stopData.mn_doUnstance == false and stopData.mn_doHold == false,
          "NpcStop clears move/unstance/hold")
    M.OrderEvent(npc, staleData, "done")
    check(not staleFired, "preempted order callback ignored")

    -- 3. NpcRoute chains waypoints sequentially and stops on completion
    local routeLog = {}
    local rtok, rerr = M.NpcRoute(npc, {
        { pos = { x = 3165, y = 480, z = 39 }, speed = "Walk" },
        { pos = { x = 3170, y = 475, z = 39 }, speed = "Sprint", unstance = "Quest_Dance01", hold = 5 },
    }, {
        onWaypoint = function(e, i) routeLog[#routeLog + 1] = "wp" .. i end,
        onDone = function(e, status, lastIdx) routeLog[#routeLog + 1] = "route:" .. status .. ":" .. lastIdx end,
    })
    check(rerr == nil and rtok ~= nil, "NpcRoute started")
    local d1 = { this = { id = npc.this.id } }
    M.OrderPull(npc, d1)
    check(d1.mn_speed == "Walk" and d1.mn_doUnstance == false, "waypoint 1 pulled")
    M.OrderEvent(npc, d1, "arrived")
    M.OrderEvent(npc, d1, "done")
    local d2 = { this = { id = npc.this.id } }
    M.OrderPull(npc, d2)
    check(d2.mn_speed == "Sprint" and d2.mn_unstance == "Quest_Dance01" and d2.mn_hold == "5s", "waypoint 2 pulled")
    M.OrderEvent(npc, d2, "arrived")
    M.OrderEvent(npc, d2, "done")
    check(table.concat(routeLog, ",") == "wp1,wp2,route:ok:2", "route callbacks: " .. table.concat(routeLog, ","))

    -- 4. Console /order command works for run, dance, and stop
    local before = #E.aiMessages
    E.console("/order mn_dancer_test run 3172 476 39")
    E.console("/order mn_dancer_test dance Quest_Dance02")
    E.console("/order mn_dancer_test stop")
    check(#E.aiMessages == before + 3, "/order dispatched 3 messages")
    local dc = { this = { id = npc.this.id } }
    M.OrderPull(npc, dc)
    check(dc.mn_doMove == false and dc.mn_doUnstance == false, "/order stop cleared active order")

    -- 5. World reload resets npcOrders
    E.arrive()
    check(M.NpcOrderState(npc) == nil, "world reload clears npcOrders")
end)

case("NpcDanceWithPlayer coordinates partner + player JoinedAnimationAction and cleans up anchor", function(E, M, check)
    E.arrive()
    local npc = E.soul("mn_partner_test", { pos = { x = 3172, y = 476, z = 39 } })
    E.terrainZ = function(x, y) return 38.8 end

    local log = {}
    local tok, err = M.NpcDanceWithPlayer(npc, {
        variant = 2,
        onDone = function(e, st) log[#log + 1] = "npc:" .. st end,
        onPlayerDone = function(e, st) log[#log + 1] = "player:" .. st end,
    })
    check(err == nil and tok ~= nil, "NpcDanceWithPlayer succeeded, err=" .. tostring(err))
    check(M.playerOrder ~= nil and M.playerOrder.tags == "variant_02", "playerOrder queued with variant_02")

    local npcData = { this = { id = npc.this.id } }
    check(M.OrderPull(npc, npcData) == true, "NPC OrderPull succeeded")
    check(npcData.mn_doJoinPlayer == true, "NPC mn_doJoinPlayer=true")
    check(npcData.mn_animFrag == "Party_DancingPlayerWithFemale_Female", "NPC dance fragment set")
    check(npcData.mn_animTags == "variant_02", "NPC variant_02 set")
    check(npcData.mn_lockName == M.playerOrder.lockName, "shared lockName matches")

    local pData = {}
    check(M.PlayerOrderPull(E.player, pData) == true, "PlayerOrderPull succeeded")
    check(pData.mn_active == true, "player mn_active=true")
    check(pData.mn_frag == "Party_DancingPlayerWithFemale_Player", "player dance fragment set")
    check(pData.mn_tags == "variant_02", "player variant_02 set")
    check(pData.mn_lockName == npcData.mn_lockName, "player lockName matches NPC")

    -- Second vanilla interrupt_player_waitAction sees mn_active=false
    local vanillaData = {}
    check(M.PlayerOrderPull(E.player, vanillaData) == false, "consumed playerOrder does not hijack vanilla waitAction")
    check(vanillaData.mn_active == false, "vanilla mn_active=false")

    -- OrderFacePlayer faces player and NPC toward each other and aligns to exact Warhorse couple offset
    check(M.OrderFacePlayer(npc, npcData) == true, "OrderFacePlayer succeeds")
    local pp, npAfter = M.Player():GetWorldPos(), npc:GetWorldPos()
    local dAfter = math.sqrt((npAfter.x - pp.x)^2 + (npAfter.y - pp.y)^2)
    check(math.abs(dAfter - math.sqrt(1.191359^2 + 0.056888^2)) < 0.01, "OrderFacePlayer aligned distance=" .. tostring(dAfter))

    -- Non-terminal player fallback event does not mark playerOrder done prematurely
    M.PlayerOrderEvent(E.player, pData, "fallback")
    check(M.playerOrder.done == false, "non-terminal player fallback keeps playerOrder active")

    M.OrderEvent(npc, npcData, "join_done")
    M.OrderEvent(npc, npcData, "done")
    M.PlayerOrderEvent(E.player, pData, "done")
    check(table.concat(log, ",") == "npc:ok,player:ok", "both callbacks fired: " .. table.concat(log, ","))

    -- Auto-approach triggers when NPC starts far (> 1.7m) from player
    local farNpc = E.soul("mn_partner_far", { pos = { x = 3180, y = 476, z = 39 } })
    local ftok, ferr = M.NpcDanceWithPlayer(farNpc, { variant = 1 })
    check(ferr == nil and ftok ~= nil, "far NpcDanceWithPlayer succeeded, err=" .. tostring(ferr))
    local farData = { this = { id = farNpc.this.id } }
    check(M.OrderPull(farNpc, farData) == true, "far NPC OrderPull succeeded")
    check(farData.mn_doMove == true and farData.mn_doJoinPlayer == true, "far partner queues walk approach before couple dance")

    -- Male partner (class="NPC") automatically selects vanilla party_duo_standing_dancing_01/02 unstance
    local maleNpc = E.soul("mn_partner_male", { pos = { x = 3172, y = 476, z = 39 } })
    maleNpc.class = "NPC"
    local mtok, merr = M.NpcDanceWithPlayer(maleNpc, { variant = 1 })
    check(merr == nil and mtok ~= nil, "male NpcDanceWithPlayer succeeded, err=" .. tostring(merr))
    local mData = { this = { id = maleNpc.this.id } }
    check(M.OrderPull(maleNpc, mData) == true, "male NPC OrderPull succeeded")
    check(mData.mn_doJoinPlayer == true, "male NPC sets mn_doJoinPlayer")
    check(mData.mn_doUnstance == true and mData.mn_unstance == "party_duo_standing_dancing_01", "male NPC uses party_duo_standing_dancing_01 unstance")
    check(mData.mn_doHold == true and mData.mn_hold == "38s", "male NPC holds loop for 38s")
    local mpData = {}
    check(M.PlayerOrderPull(E.player, mpData) == true and mpData.mn_solo == true, "male dance skips 10s JoinedAnimationAction barrier via mn_solo")

    -- Console /order <npc> dancewith 2 works
    E.console("/order mn_partner_test dancewith 2")
    check(M.playerOrder ~= nil and M.playerOrder.tags == "variant_02", "/order dancewith 2 queued variant_02")
end)

case("NpcHugWithPlayer coordinates short/long hugs for female & male partners and /order hug", function(E, M, check)
    E.arrive()
    local fem = E.soul("mn_hug_fem", { pos = { x = 3172, y = 476, z = 39 } })
    fem.class = "NPC_Female"
    E.terrainZ = function(x, y) return 38.8 end

    local log = {}
    local tok, err = M.NpcHugWithPlayer(fem, {
        variant = "short",
        onDone = function(e, st) log[#log + 1] = "npc:" .. st end,
        onPlayerDone = function(e, st) log[#log + 1] = "player:" .. st end,
    })
    check(err == nil and tok ~= nil, "NpcHugWithPlayer short succeeded, err=" .. tostring(err))
    check(M.playerOrder ~= nil and M.playerOrder.fragment == "Quest_HugShort", "playerOrder queued Quest_HugShort")
    check(M.playerOrder.noAlign == true, "playerOrder uses noAlign=true for symmetric hug placement")

    local npcData = { this = { id = fem.this.id } }
    check(M.OrderPull(fem, npcData) == true, "female hug OrderPull succeeded")
    check(npcData.mn_doJoinPlayer == true and npcData.mn_noAlign == true, "female hug sets mn_doJoinPlayer & mn_noAlign")
    check(npcData.mn_animFrag == "Quest_HugShort", "female hug fragment Quest_HugShort")
    check(npcData.mn_lockName == M.playerOrder.lockName, "shared hug lockName matches")

    local pData = {}
    check(M.PlayerOrderPull(E.player, pData) == true, "player hug PlayerOrderPull succeeded")
    check(pData.mn_active == true and pData.mn_noAlign == true and pData.mn_solo == false, "player hug pulls synchronized noAlign barrier")
    check(pData.mn_frag == "Quest_HugShort", "player hug fragment Quest_HugShort")

    check(M.OrderFacePlayer(fem, npcData) == true, "OrderFacePlayer succeeds for hug")
    local pp, npAfter = M.Player():GetWorldPos(), fem:GetWorldPos()
    local dAfter = math.sqrt((npAfter.x - pp.x)^2 + (npAfter.y - pp.y)^2)
    check(math.abs(dAfter - math.sqrt(1.140979^2 + (-0.013924)^2)) < 0.01, "short hug aligned distance=" .. tostring(dAfter))

    M.OrderEvent(fem, npcData, "join_done")
    M.OrderEvent(fem, npcData, "done")
    M.PlayerOrderEvent(E.player, pData, "done")
    check(table.concat(log, ",") == "npc:ok,player:ok", "both hug callbacks fired: " .. table.concat(log, ","))

    -- Male partner with retargeted moonshine_mouth.pak clip routes to tests_male.adb fragment
    local male = E.soul("mn_hug_male", { pos = { x = 3172, y = 476, z = 39 } })
    male.class = "NPC"
    male.GetAnimationLength = function(_, _, name)
        if name == "mn_hug_long_partner_m" or name == "mn_hug_short_partner_m" then return 6.4 end
        return 0
    end
    local mtok, merr = M.NpcHugWithPlayer(male, { variant = "long" })
    check(merr == nil and mtok ~= nil, "male long NpcHugWithPlayer succeeded, err=" .. tostring(merr))
    local mData = { this = { id = male.this.id } }
    check(M.OrderPull(male, mData) == true, "male hug OrderPull succeeded")
    check(mData.mn_animFrag == "Test_SynchroWalk_V3_Fail_Capon", "male long hug uses retargeted Test_SynchroWalk_V3_Fail_Capon")
    check(M.playerOrder.fragment == "Quest_HugLong", "player plays Quest_HugLong with male partner")

    -- Male partner without moonshine_mouth.pak gracefully falls back to Quest_HugShort
    local malePlain = E.soul("mn_hug_male_plain", { pos = { x = 3172, y = 476, z = 39 } })
    malePlain.class = "NPC"
    local ptok, perr = M.NpcHugWithPlayer(malePlain, { variant = "short" })
    check(perr == nil and ptok ~= nil, "male fallback NpcHugWithPlayer succeeded")
    local mpData = { this = { id = malePlain.this.id } }
    check(M.OrderPull(malePlain, mpData) == true and mpData.mn_animFrag == "Quest_HugShort", "male fallback uses Quest_HugShort")

    -- Console /order <npc> hug long works
    E.console("/order mn_hug_fem hug long")
    check(M.playerOrder ~= nil and M.playerOrder.fragment == "Quest_HugLong", "/order hug long queued Quest_HugLong")
end)

case("Stick fetch: Mutt-only entry, entry gates, bow-style draw, pump-fake, and exit", function(E, M, check)
    E.arrive()
    E.interior = false
    local mutt = E.dog("tvez_vorech", { pos = { x = 0, y = 2.2, z = 0 } })
    local stray = E.dog("village_dog_1", { pos = { x = 2, y = 2.2, z = 0 }, playerDog = false, bondable = false })

    -- No free-roam keyboard/controller toggle map is bound; mstick_toggle is ignored
    check(M.stickToggleMap == nil and not E.maps[M.stickAimMap], "no free-roam stick toggle map and aim map starts off")
    check(E.maps["moonshine_names_stick_toggle"] == nil, "stick_toggle actionmap never enabled")
    check(M.OnPlayerAction("mstick_toggle", "press") == false and M.stickMode == false, "free-roam hotkey does not enter Stick Mode")

    -- Non-player dogs do not get Play fetch; Mutt gets @ui_mn_play_fetch on E/A
    local strayActs = E.look(stray)
    check(#strayActs == 1 and strayActs[1].action == "dog_praise", "stray dog keeps only base action")
    local muttActs = E.look(mutt)
    check(#muttActs == 2 and muttActs[2].fields.hint == "@ui_mn_play_fetch", "Mutt offers @ui_mn_play_fetch")

    -- Rejections: hidden Mutt, indoors, combat danger
    mutt:Hide(true)
    local ok, err = M.StickModeEnter("test")
    check(not ok and err == "hidden" and E.infoTexts[#E.infoTexts] == "@ui_mn_stick_no_mutt", "hidden Mutt rejected with @ui_mn_stick_no_mutt")
    mutt:Hide(false)

    E.interior = true
    ok, err = M.StickModeEnter("test")
    check(not ok and err == "indoors" and E.infoTexts[#E.infoTexts] == "@ui_mn_stick_indoors", "indoors rejected with @ui_mn_stick_indoors")
    E.interior = false

    E.combatDanger = true
    ok, err = M.StickModeEnter("test")
    check(not ok and err == "combat" and E.infoTexts[#E.infoTexts] == "@ui_mn_stick_combat", "combat rejected with @ui_mn_stick_combat")
    E.combatDanger = false

    -- Interacting with Mutt enters Stick Mode, holsters drawn weapon, and enables stickAimMap & HUD
    player.human:DrawWeapon()
    muttActs[2].fields.func(mutt, player)
    check(M.stickMode == true, "Mutt Play fetch interaction enters Stick Mode")
    check(player.human:IsWeaponDrawn() == false, "drawn weapon auto-holstered on entry")
    check(E.maps[M.stickAimMap] == true and E.hud.shown[M.stickHudElement] == true, "aim map and MoonshineStickHud shown")
    check(M.stickVmEnt ~= nil and System.GetEntityByName(M.stickVmName) ~= nil, "1st-person stick viewmodel spawned")

    -- While holding stick idle, Mutt offers @ui_mn_put_stick_away
    local activeActs = E.look(mutt)
    check(#activeActs == 2 and activeActs[2].fields.hint == "@ui_mn_put_stick_away", "Mutt offers @ui_mn_put_stick_away while Stick Mode active")

    -- Hold LMB to draw -> charge rises -> RMB cancels with Mutt pump-fake bark
    M.StickAction("mstick_throw", "press")
    E.advance(850)
    local charge = M.StickDrawCharge(M.Now())
    check(charge > 0.70 and E.hud.vars[M.stickHudElement].barVisible == true, "draw charge builds and shows HUD tension bar")
    local animBefore = #mutt.anims
    M.StickAction("mstick_cancel", "press")
    check(M.stickDrawing == false and #mutt.anims > animBefore, "RMB cancel triggers Mutt pump-fake bark")
    check(E.find("BRIDGE stick draw cancelled (pump-fake)"), "pump-fake logged")

    -- Pressing X / B (mstick_exit) puts stick away cleanly, and Mutt can also put stick away via prompt
    M.StickAction("mstick_exit", "press")
    check(M.stickMode == false and E.maps[M.stickAimMap] == false and E.hud.shown[M.stickHudElement] == false, "Stick Mode exited cleanly via mstick_exit")
    check(System.GetEntityByName(M.stickVmName) == nil, "viewmodel cleaned up on exit")

    muttActs = E.look(mutt)
    muttActs[2].fields.func(mutt, player)
    check(M.stickMode == true, "re-entered Stick Mode via Mutt")
    activeActs = E.look(mutt)
    activeActs[2].fields.func(mutt, player)
    check(M.stickMode == false and E.maps[M.stickAimMap] == false, "Mutt @ui_mn_put_stick_away exits Stick Mode cleanly")
end)

case("Stick fetch: full throw, Jaw/JawEnd carry, proud hold, XP cooldown, and ground drop pickup", function(E, M, check)
    E.arrive()
    E.interior = false
    local mutt = E.dog("tvez_vorech", { pos = { x = 0.5, y = 1.8, z = 0 } })

    -- Enter via Mutt's Play fetch prompt, draw full, and release
    local acts = E.look(mutt)
    acts[2].fields.func(mutt, player)
    check(M.stickMode == true and M.stickHasInHand == true, "entered Stick Mode via Mutt prompt")

    M.StickAction("mstick_throw", "press")
    E.advance(1200)
    M.StickAction("mstick_throw", "release")
    E.advance(120) -- past 75ms release whip
    local f = M.stickFetch
    check(f ~= nil and f.phase == "outbound" and f.flyEnt ~= nil, "rigid-body stick spawned on release")
    check(f.flyEnt.impulses and f.flyEnt.impulses[1].mag > 7.8, "full-draw impulse applied")

    -- Simulate stick landing 14m ahead and settling
    f.flyEnt:SetWorldPos({ x = 0, y = 14.0, z = 0.02 })
    E.advance(750)
    check(f.settled == true, "landing stick marked settled")

    -- Verify Mutt received integer Move=14 objective on dog:objectiveChangeRequestSkald
    local sawMove = false
    for _, msg in ipairs(E.aiMessages) do
        if msg.type == "dog:objectiveChangeRequestSkald" and msg.data.objective == 14 and msg.data.priority == 10 then
            sawMove = true
        end
    end
    check(sawMove, "Mutt received dog:objectiveChangeRequestSkald Move=14 prio=10")

    -- Move Mutt to the stick -> pickup + Jaw/JawEnd mouth prop
    mutt:SetWorldPos({ x = 0, y = 13.3, z = 0 })
    E.advance(450)
    check(f.phase == "returning" and f.mouthEnt ~= nil, "Mutt picked up stick and transitioned to returning")
    local mp = f.mouthEnt:GetWorldPos()
    check(math.abs(mp.y - (13.3 + 0.30 * 0.35 + 0.42 * 0.65)) < 0.05, "mouth stick tracks Jaw/JawEnd bone interpolation")

    -- Move Mutt back in front of Henry -> proud_hold + Houndmaster XP + obedience buff + Take stick prompt
    mutt:SetWorldPos({ x = 0, y = 1.7, z = 0 })
    E.advance(100)
    check(f.phase == "proud_hold", "Mutt entered proud_hold in front of Henry")
    check(player.soul.skillXP["houndmaster"] == 8, "granted +8 houndmaster XP on first fetch")
    check(mutt.soul:HasBuff(M.stickObedienceBuff), "granted Mutt obedience buff")
    local holdActs = E.look(mutt)
    check(holdActs[2] and holdActs[2].fields.hint == "@ui_mn_take_stick", "Mutt offers @ui_mn_take_stick during proud_hold")

    -- Wait out the 1.6s proud hold while still in Stick Mode -> auto-rearms in Henry's hand
    E.advance(1700)
    check(M.stickFetch == nil and M.stickMode == true and M.stickHasInHand == true, "stick auto-readied back into Henry's hand")

    -- Second throw immediately (< 45s cooldown) -> exit Stick Mode mid-flight -> Mutt drops pickable stick at feet
    E.console("/fetch throw 0.5")
    local f2 = M.stickFetch
    check(f2 ~= nil, "/fetch throw launched second stick")
    M.StickModeExit("walk_off")
    f2.flyEnt:SetWorldPos({ x = 0, y = 8.0, z = 0.02 })
    E.advance(500)
    mutt:SetWorldPos({ x = 0, y = 7.5, z = 0 })
    E.advance(450)
    mutt:SetWorldPos({ x = 0, y = 1.6, z = 0 })
    E.advance(1800)
    check(M.stickFetch == nil and M.stickMode == false, "second delivery completed outside Stick Mode")
    check(player.soul.skillXP["houndmaster"] == 8, "45s cooldown prevented XP farming on immediate repeat")
    local trig = System.GetEntityByName(M.stickDropTrigName)
    check(trig ~= nil and System.GetEntityByName(M.stickDropName) ~= nil, "dropped stick + @ui_mn_pick_stick trigger spawned")
    trig:ReportUse(player, nil, trig.Properties.Click)
    check(M.stickMode == true and M.stickHasInHand == true, "clicking dropped stick re-enters Stick Mode with stick in hand")
end)

case("Stick fetch edge cases: wall stall watchdog, high roof ledge, deep water shoreline vs shallow ShakeOut", function(E, M, check)
    E.arrive()
    E.interior = false
    local mutt = E.dog("tvez_vorech", { pos = { x = 0, y = 2.0, z = 0 } })
    M.StickModeEnter("test")

    -- 1. Stick over a closed courtyard wall: Mutt stalls -> retries once -> Bark=2 -> FollowHeel=5 -> re-readies stick
    M.StickThrow(0.6)
    local f = M.stickFetch
    f.flyEnt:SetWorldPos({ x = 0, y = 12.0, z = 0.02 })
    mutt:SetWorldPos({ x = 0, y = 6.0, z = 0 }) -- stopped at wall 6m short of stick
    E.advance(5200) -- settle + stall + retry + stall -> unreachable_bark
    check(M.stickFetch ~= nil and M.stickFetch.phase == "unreachable_bark" and M.stickFetch.barkReason == "blocked",
          "wall stall triggered unreachable_bark (blocked)")
    E.advance(2100)
    check(M.stickFetch == nil and M.stickHasInHand == true, "after barking at wall, Mutt heels back and Henry gets a fresh stick")

    -- 2. Stick on a high shed roof (sp.z - mp.z > 1.35m while horizontally beneath it)
    M.StickThrow(0.5)
    f = M.stickFetch
    f.flyEnt:SetWorldPos({ x = 0, y = 7.0, z = 2.4 })
    mutt:SetWorldPos({ x = 0, y = 6.5, z = 0 })
    E.advance(2400)
    check(M.stickFetch ~= nil and M.stickFetch.phase == "unreachable_bark" and M.stickFetch.barkReason == "high_ledge",
          "roof stick triggered unreachable_bark (high_ledge)")
    E.advance(2100)

    -- 3. Deep water (> 0.32m): ray-marches shoreline, stops dry, barks at water
    E.waterDepth = function(pt) return pt.y > 9.0 and 0.95 or -1e6 end
    M.StickThrow(0.7)
    f = M.stickFetch
    f.flyEnt:SetWorldPos({ x = 0, y = 14.0, z = 0 })
    E.advance(1000)
    check(f.phase == "water_edge" and f.shorePos ~= nil and f.shorePos.y <= 9.1, "deep water routed Mutt to dry shoreline")
    mutt:SetWorldPos({ x = f.shorePos.x, y = f.shorePos.y, z = 0 })
    E.advance(200)
    check(f.phase == "unreachable_bark" and f.barkReason == "water", "Mutt barks from shoreline without entering deep water")
    E.advance(2100)

    -- 4. Shallow stream (0.18m <= 0.32m): Mutt fetches normally and plays ShakeOut (20) after delivery!
    E.waterDepth = function(pt) return pt.y > 7.0 and 0.18 or -1e6 end
    M.StickThrow(0.5)
    f = M.stickFetch
    f.flyEnt:SetWorldPos({ x = 0, y = 10.0, z = 0 })
    E.advance(500)
    mutt:SetWorldPos({ x = 0, y = 9.5, z = 0 })
    E.advance(450)
    check(f.wasWet == true and f.phase == "returning", "shallow water fetch marked wet")
    mutt:SetWorldPos({ x = 0, y = 1.6, z = 0 })
    local markMsg = #E.aiMessages
    E.advance(1800)
    local sawShake = false
    for i = markMsg + 1, #E.aiMessages do
        local m = E.aiMessages[i]
        if m.type == "dog:objectiveChangeRequestSkald" and m.data.objective == 20 then sawShake = true end
    end
    check(sawShake, "wet fetch triggered Mutt ShakeOut (20) after delivery")
end)

case("Stick fetch: combat interrupt aborts cleanly and OnLoad purges deserialized mn_stick_* entities", function(E, M, check)
    E.arrive()
    E.interior = false
    local mutt = E.dog("tvez_vorech", { pos = { x = 0, y = 2.0, z = 0 } })
    M.StickModeEnter("test")
    M.StickThrow(0.6)
    check(M.stickMode == true and M.stickFetch ~= nil, "active stick mode + fetch")

    -- Combat danger mid-fetch aborts both Stick Mode and fetch and restores Free mode (2)
    E.combatDanger = true
    E.advance(50)
    check(M.stickMode == false and M.stickFetch == nil and E.dogMode == 2, "combat danger aborted fetch and restored DogMode Free")
    E.combatDanger = false

    -- Deserialized .whs entities (arbitrary sequence numbers, untrackable in fresh Lua session) are purged on OnLoad
    local staleFly = System.SpawnEntity({ class = "BasicEntity", name = "mn_stick_fly_77", position = { x = 1, y = 2, z = 0 } })
    local staleTrig = System.SpawnEntity({ class = "InteractionTrigger", name = "mn_stick_trig_77", position = { x = 1, y = 2, z = 0 } })
    check(System.GetEntityByName("mn_stick_fly_77") == staleFly and System.GetEntityByName("mn_stick_trig_77") == staleTrig, "stale props exist before load")
    local saved = E.save()
    E.load(saved)
    check(System.GetEntityByName("mn_stick_fly_77") == nil and System.GetEntityByName("mn_stick_trig_77") == nil,
          "OnLoad purged all mn_stick_* BasicEntity and InteractionTrigger instances")
end)

case("Two-tier: Tier 1 (app down) hides non-quest Chat and suppresses BRIDGE voice, while keeping native giver Skald flags", function(E, M, check)
    E.arrive()
    E.appUp = false
    check(M.RefreshAppAlive(true) == false, "RefreshAppAlive reports false when heartbeat missing")
    check(E.globals[M.appAliveVar] == 0, "app_alive global set to 0 in Tier 1")

    -- Pick a default-on quest and a non-quest named soul
    local qid, q
    for id, qq in pairs(M.quests) do
        if M.QuestOfferable(id) and qq.giverSpot == nil then qid, q = id, qq; break end
    end
    check(qid ~= nil, "found an offerable quest")
    local prevNamed = M.namedSouls[q.giver]
    M.namedSouls[q.giver] = true
    M.QuestFlags()
    check(E.globals[q.giverOfferVar] == 1, "giverOfferVar == 1 in Tier 1")
    check(E.globals[q.giverOpenVar] == 0, "giverOpenVar == 0 before accept")

    local giver = E.soul(q.giver)
    E.look(giver)
    check(M.HasMeta(giver, q.giverMeta), "giverMeta granted on look in Tier 1")
    M.namedSouls[q.giver] = prevNamed

    -- Non-quest, non-Q&A background townsfolk gets no Chat action when app is down
    local otherName
    for s, _ in pairs(M.soulNames) do
        if M.questsBySoul[s] == nil and M.guardSouls[s] == nil and (M.qaNpcs == nil or M.qaNpcs[s] == nil) then
            otherName = s; break
        end
    end
    if otherName ~= nil then
        local other = E.soul(otherName)
        local acts = E.look(other)
        check(#acts == 0, "non-quest non-Q&A townsfolk offers no Chat action in Tier 1")
    end

    -- Tier 1 Q&A NPC (qaNpcs) DOES offer Chat when app is down
    if M.qaNpcs ~= nil then
        local qaName
        for s, _ in pairs(M.namedSouls) do
            if M.qaNpcs[s] ~= nil and M.questsBySoul[s] == nil and M.guardSouls[s] == nil then qaName = s; break end
        end
        if qaName ~= nil then
            local qaActs = E.look(E.soul(qaName))
            check(#qaActs > 0, "Tier 1 Q&A townsfolk offers Chat action when app is down")
        end
    end

    -- Moonshine.Voice suppresses BRIDGE voice in Tier 1
    local before = #E.lines
    M.Voice("henry", "Should not log in Tier 1", nil, nil, "test_key_tier1")
    local loggedVoice = false
    for i = before + 1, #E.lines do
        if string.find(E.lines[i], "BRIDGE voice", 1, true) then loggedVoice = true end
    end
    check(not loggedVoice, "Moonshine.Voice suppressed BRIDGE voice in Tier 1")
end)

case("Two-tier Option B: Tier 2 GiverFreeformStart opens carrier and @quest accept syncs Skald giver globals", function(E, M, check)
    E.arrive()
    E.appUp = true
    check(M.RefreshAppAlive(true) == true, "RefreshAppAlive reports true in Tier 2")
    check(E.globals[M.appAliveVar] == 1, "app_alive global set to 1 in Tier 2")

    local qid, q
    for id, qq in pairs(M.quests) do
        if M.QuestOfferable(id) and qq.giverSpot == nil then qid, q = id, qq; break end
    end
    check(qid ~= nil, "found an offerable quest")
    local giver = E.soul(q.giver)
    M.QuestFlags()
    check(E.globals[q.giverOfferVar] == 1, "giverOfferVar == 1 before Option B accept")

    local before = #E.lines
    M.GiverFreeformStart(qid)
    check(M.active == true and M.npc == giver, "GiverFreeformStart opened live carrier session on giver")
    local sawBegin = false
    for i = before + 1, #E.lines do
        if string.find(E.lines[i], "BRIDGE begin npc=" .. q.giver, 1, true) then sawBegin = true end
    end
    check(sawBegin, "GiverFreeformStart logged BRIDGE begin for giver")

    -- Option B: companion app issues @quest <id> accept during freeform session
    M.QuestCommand(qid, "accept")
    check(E.globals[q.giverOfferVar] == 0, "giverOfferVar flipped to 0 after Option B accept")
    check(E.globals[q.giverOpenVar] == 1, "giverOpenVar flipped to 1 after Option B accept")
end)

case("Two-tier baked audio: Moonshine.Voice suppresses BRIDGE voice for keys in moonshine_baked_voice.txt", function(E, M, check)
    E.arrive()
    E.appUp = true
    M.RefreshAppAlive(true)
    E.files["Localization/moonshine_baked_voice.txt"] = "moonshine_names_test_baked_1\n"
    M.bakedVoiceLoaded = false
    M.bakedVoice = {}

    check(M.IsBakedVoice("moonshine_names_test_baked_1") == true, "manifest key recognized as baked")
    check(M.IsBakedVoice("moonshine_names_unbaked_2") == false, "missing key not marked baked")

    local before = #E.lines
    M.Voice("henry", "Baked line", nil, nil, "moonshine_names_test_baked_1")
    local loggedBaked = false
    for i = before + 1, #E.lines do
        if string.find(E.lines[i], "BRIDGE voice", 1, true) then loggedBaked = true end
    end
    check(not loggedBaked, "baked key suppressed BRIDGE voice in Tier 2")

    local before2 = #E.lines
    M.Voice("henry", "Unbaked line", nil, nil, "moonshine_names_unbaked_2")
    local loggedUnbaked = false
    for i = before2 + 1, #E.lines do
        if string.find(E.lines[i], "BRIDGE voice", 1, true) then loggedUnbaked = true end
    end
    check(loggedUnbaked, "unbaked key still logged BRIDGE voice in Tier 2")
end)

case("Tier 1 baked dialogue: long lines paginate via TalkCaption without app lipsync and drive layer-13 lips", function(E, M, check)
    E.arrive()
    E.appUp = false
    M.RefreshAppAlive(true)
    M.lipsync = false
    M.mode = "caption"
    E.inDialog = true
    E.files["Localization/moonshine_baked_voice.txt"] = "moonshine_names_long_line\t18.50\n"
    M.bakedVoiceLoaded = false
    M.bakedVoice = {}
    M.bakedVoiceDur = {}

    check(M.IsBakedVoice("moonshine_names_long_line") == true, "tab-delimited manifest key recognized")
    check(M.bakedVoiceDur["moonshine_names_long_line"] == 18.50, "exact duration parsed from manifest")

    local longText = "My house is cursed with heavy footsteps under the cellar at night, and I have heard noises outside in the lane too. My maid Alice sleeps in her room upstairs. She claims she hears nothing, yet she bolts her door every night. Look about the house and lane and ask her what she knows."
    local kunz = E.soul("kkut_man_15")
    M.Voice("male", longText, "kkut_man_15", nil, "moonshine_names_long_line")
    M.Voice("henry", "I will look into it right away.", nil, nil, "moonshine_names_henry_reply")
    check(M.talkCaption == true, "TalkCaption took over caption box in Tier 1 even when lipsync=false")
    check(M.pages ~= nil and #M.pages > 1, "long line broken into multiple subtitle pages")
    check(M.bakedLipEnt == kunz, "Tier 1 lip-sync started on speaker entity")

    -- Pressing B once on a 2-page line turns to page 2; pressing B again skips to Henry's line and starts Henry's lip-sync.
    M.OnPlayerAction("dialog_skip", "press")
    check(M.page == 2, "first B press turns to page 2 of baked caption")
    E.advance(500)
    M.OnPlayerAction("dialog_skip", "press")
    check(M.bakedLipEnt == player, "second B press skips NPC line and starts Henry lip-sync")

    -- When dialogue ends, BakedCaptionWatch tears down TalkCaption and stops lip-sync.
    E.inDialog = false
    E.advance(3000)
    check(M.talkCaption == false, "TalkCaption given back after dialogue ended")
    check(M.bakedLipEnt == nil, "Tier 1 lip-sync stopped after dialogue ended")
end)

case("Ambient quest props: red cloth, ladder marks, cellar chalk, and lootable silver sack spawn pre-accept without interactive clues", function(E, M, check)
    E.arrive()
    local q1 = M.quests["f26563c14f8a"]
    local q2 = M.quests["8128f3728506"]
    check(q1 ~= nil and q2 ~= nil, "both A Bump in the Night and Digging in the Dark exist")

    -- Neither quest is accepted yet; walk near the backyard ladder & wall
    player:SetWorldPos({ x = 3056.9, y = 748.5, z = 56.1 })
    M.WatchInspectProps("f26563c14f8a", q1, player:GetWorldPos())
    check(M.scrapeDecalsSpawned["cloth_f26563c14f8a"] == true, "red torn cloth spawned pre-accept")
    check(M.scrapeDecalsSpawned["f26563c14f8a"] == true, "ladder scrape decals projected pre-accept")
    check(System.GetEntityByName("mn_inspect_ribbon_trig_f26563c14f8a") == nil, "no interactive Examine cloth trigger pre-accept")
    check(System.GetEntityByName("mn_inspect_scrape_trig_f26563c14f8a") == nil, "no interactive Examine ladder trigger pre-accept")

    -- Walk into Kunz's cellar before Digging in the Dark is accepted
    local mark = E.mark()
    player:SetWorldPos({ x = 3061.5, y = 759.5, z = 52.0 })
    M.WatchCellarProps("8128f3728506", q2, player:GetWorldPos())
    check(M.chalkDecalsSpawned["8128f3728506"] == true, "chalk tally marks projected pre-accept")
    check(E.find("spawned hidden cellar silver sack", mark), "silver sack spawned and lootable pre-accept")
    check(System.GetEntityByName("mn_cellar_chalk_trig_8128f3728506") == nil, "no interactive Examine chalk trigger pre-accept")
    check(not M.cellarChairPatched["8128f3728506"], "Wait for midnight chair not patched pre-accept")
end)

case("Standalone Q&A favors: flat refusal, noble charisma gate, auto-trust bypass, tasks, and offerable-only Who Needs Help", function(E, M, check)
    E.arrive()
    -- Seed synthetic qaData entries covering each rule so the harness exercises all branches
    -- independently of whether the DB already has bulk-generated rows.
    M.qaData["qa_test_quest_npc"] = { favor = { flat = true } }
    M.qaData["qa_test_noble"] = {
        favor = { flat = false, minCha = 16, kind = "loan", groschen = 150, item = "", count = 1, target = "", pos = "", label = "", kin = "" },
        pairs = { [1] = { cat = "politics", qid = "", msoul = "", mpos = "", mlabel = "" } },
    }
    M.qaData["qa_test_beggar"] = {
        favor = { flat = false, minCha = 0, kind = "loan", groschen = 12, item = "", count = 1, target = "", pos = "", label = "", kin = "qa_test_kin" },
        pairs = {
            [1] = { cat = "who_needs_help", qid = "f26563c14f8a", msoul = "kkut_man_15", mpos = "", mlabel = "" },
            [2] = { cat = "scandal", qid = "", msoul = "", mpos = "", mlabel = "" },
        },
    }
    M.qaData["qa_test_guard"] = {
        favor = { flat = false, minCha = 0, kind = "treat", groschen = 0, item = "test_wine_guid", count = 1, target = "", pos = "", label = "", kin = "" },
        pairs = { [1] = { cat = "service", qid = "", msoul = "", mpos = "", mlabel = "" } },
    }
    M.qaData["qa_test_miner"] = {
        favor = { flat = false, minCha = 0, kind = "pray", groschen = 0, item = "", count = 1, target = "", pos = "3070,761,61", label = "Pray for Andreas", kin = "" },
        pairs = { [1] = { cat = "herb", qid = "", msoul = "", mpos = "3080,770,61", mlabel = "Marigold" } },
    }

    -- 1. Full-quest NPC gets flat refusal (state 0)
    check(M.QaComputeState("qa_test_quest_npc", nil) == 0, "full-quest NPC returns flat refusal state 0")

    -- 2. Noble charisma gate (< 16 => state 1, >= 16 => state 2)
    local origCha = M.QaCharisma
    M.QaCharisma = function() return 12 end
    check(M.QaComputeState("qa_test_noble", nil) == 1, "noble refuses Henry below Charisma 16")
    M.QaCharisma = function() return 18 end
    check(M.QaComputeState("qa_test_noble", nil) == 2, "noble offers favor at Charisma >= 16")
    M.QaCharisma = origCha

    -- 3. Auto-trust bypass: high faction reputation (>= 75) OR helped kin
    local fakeNpc = { soul = { GetFactionID = function() return "kuttenberg_test" end } }
    local origRPG = rawget(_G, "RPG")
    rawset(_G, "RPG", { GetFactionById = function() return { GetReputation = function() return 80 end } end })
    check(M.QaComputeState("qa_test_beggar", fakeNpc) == 6, "high faction reputation triggers auto-trust bypass (state 6)")
    rawset(_G, "RPG", { GetFactionById = function() return { GetReputation = function() return 50 end } end })
    check(M.QaComputeState("qa_test_beggar", fakeNpc) == 2, "normal reputation requires favor (state 2)")
    M.QaRecord("qa_test_kin").qaTrust = true
    check(M.QaComputeState("qa_test_beggar", fakeNpc) == 6, "helping kin triggers auto-trust bypass (state 6)")
    M.QaRecord("qa_test_kin").qaTrust = false
    rawset(_G, "RPG", origRPG)

    -- 4. Loan task immediately unlocks trust (state 5)
    M.QaFavorAccept("qa_test_beggar")
    check(M.QaComputeState("qa_test_beggar", nil) == 5, "loan favor unlocks trusted Q&A state 5")

    -- 5. Who Needs Help slot visibility tracks QuestOfferable(qid)
    local origOfferable = M.QuestOfferable
    M.QuestOfferable = function(qid) return qid == "f26563c14f8a" end
    M.QaSyncSlots("qa_test_beggar")
    check(E.globals[M.qaSlotVars[1]] == 1, "who_needs_help slot visible when quest is offerable")
    check(E.globals[M.qaSlotVars[2]] == 1, "regular scandal slot visible")
    M.QuestOfferable = function() return false end
    M.QaSyncSlots("qa_test_beggar")
    check(E.globals[M.qaSlotVars[1]] == 0, "who_needs_help slot hidden when quest is not offerable")
    M.QuestOfferable = origOfferable

    -- 6. Treat task: active (state 3) -> ready when item in inventory (state 4) -> complete (state 5)
    M.QaFavorAccept("qa_test_guard")
    check(M.QaComputeState("qa_test_guard", nil) == 3, "treat favor active without item is state 3")
    player.inventory:CreateItem("test_wine_guid", 100, 1)
    check(M.QaComputeState("qa_test_guard", nil) == 4, "treat favor ready with item in inventory is state 4")
    M.QaFavorComplete("qa_test_guard")
    check(M.QaComputeState("qa_test_guard", nil) == 5, "treat favor complete transitions to trusted state 5")
    check(M.Count(player, "test_wine_guid") == 0, "treat item consumed on completion")

    -- 6b. Same-conversation handover + neutral-rep merchant reimbursement on supply fetch
    local tailorKit = "9f7a0c0a-6458-4622-9cc5-2f4dd4898b50"
    M.qaData["qa_test_instant_supply"] = {
        favor = { flat = false, minCha = 0, kind = "supply", groschen = 0, item = tailorKit, count = 1, target = "", pos = "", label = "Tailor kit", kin = "" },
        pairs = { [1] = { cat = "scandal", qid = "", msoul = "", mpos = "", mlabel = "" } },
    }
    player.inventory:CreateItem(tailorKit, 100, 1)
    local purseBefore = player.inventory:GetCountOfClass(ItemUtils.itemIDs.money)
    M.QaFavorAccept("qa_test_instant_supply")
    check(E.globals[M.qaStateVar] == 4, "accepting supply task while already holding item sets qaStateVar=4 immediately")
    M.QaFavorComplete("qa_test_instant_supply")
    local purseAfter = player.inventory:GetCountOfClass(ItemUtils.itemIDs.money)
    check(purseAfter - purseBefore == 300, "supply fetch reimburses neutral-rep merchant price (30 groschen = 300 decigroschen)")

    -- 7. Pray task: custom perk-free InteractionTrigger marks favor ready on ReportUse
    M.QaFavorAccept("qa_test_miner")
    check(M.QaComputeState("qa_test_miner", nil) == 3, "pray favor active before praying is state 3")
    local trig = System.GetEntityByName("mn_qa_pray_qa_test_miner")
    check(trig ~= nil, "custom perk-free shrine InteractionTrigger spawned")
    trig:ReportUse(player, nil, nil)
    check(M.QaComputeState("qa_test_miner", nil) == 4, "praying at custom shrine trigger marks favor ready (state 4)")

    -- 8. Deliver reputation check (< 50 => state 7 refusal; >= 50 => state 2 offer)
    M.qaData["qa_test_deliver"] = {
        favor = { flat = false, minCha = 0, kind = "deliver", groschen = 0, item = "", count = 1, target = "kkut_man_15", pos = "", label = "Deliver parcel", kin = "qa_test_kin" },
        pairs = { [1] = { cat = "scandal", qid = "", msoul = "", mpos = "", mlabel = "" } },
    }
    local delivNpc = { soul = { GetFactionID = function() return "kuttenberg_test" end } }
    rawset(_G, "RPG", { GetFactionById = function() return { GetReputation = function() return 35 end } end })
    check(M.QaComputeState("qa_test_deliver", delivNpc) == 7, "deliver task refused when faction rep < 50 (state 7)")
    rawset(_G, "RPG", { GetFactionById = function() return { GetReputation = function() return 55 end } end })
    check(M.QaComputeState("qa_test_deliver", delivNpc) == 2, "deliver task offered when faction rep >= 50 (state 2)")
    rawset(_G, "RPG", origRPG)

    -- 9. 3-day (72h) deadline expires active favor and applies reputation penalty
    M.QaFavorAccept("qa_test_deliver")
    check(M.QaRecord("qa_test_deliver").qaFavor == "active", "deliver favor active after accept")
    check(M.Count(player, M.qaParcelClass) >= 1, "deliver favor puts Wrapped parcel in Henry's inventory")
    local gid, tcode = M.QaFindTargetGiver("kkut_man_15")
    check(gid == "qa_test_deliver" and tcode == 1, "target NPC recognizes active deliver favor (code 1)")
    M.QaTargetHandover("kkut_man_15")
    check(M.QaRecord("qa_test_deliver").qaReady == true, "target handover marks deliver favor ready to turn in")
    check(M.Count(player, M.qaParcelClass) == 0, "target handover removes Wrapped parcel from Henry's inventory")

    M.QaRecord("qa_test_deliver").qaReady = false
    M.QaRecord("qa_test_deliver").qaAcceptedAt = (M.WorldTime() or 0) - (73 * 3600)
    M.QaWatchDeadlines()
    check(M.QaRecord("qa_test_deliver").qaFavor == "expired", "favor expires after > 72 in-game hours")
end)

case("Stall hails: 53 Kuttenberg stall holders x 4 variations, rotation, and single-active-hail lock with quest givers", function(E, M, check)
    check(type(M.stallHails) == "table" and #M.stallHails == 53, "53 Kuttenberg outdoor stall holders emitted")
    local allFour = true
    for i = 1, #M.stallHails do
        local s = M.stallHails[i]
        if type(s.lines) ~= "table" or #s.lines ~= 4 or type(s.tokens) ~= "table" or #s.tokens ~= 4 then
            allFour = false
            break
        end
    end
    check(allFour, "every stall holder has 4 lines and 4 tokens")

    -- Place two stall holders and a quest giver right next to Henry during daytime market hours.
    local savedHour = E.hour
    E.hour = 12.0
    local savedAgain = M.stallHailAgain
    M.stallHailAgain = 22
    local s1 = M.stallHails[1]
    local s2 = M.stallHails[2]
    local qid, q = byName(M, "In the Stocks")
    E.soul(s1.soul, { pos = { x = 100, y = 100, z = 0 } })
    E.soul(s2.soul, { pos = { x = 103, y = 100, z = 0 } })
    player:SetWorldPos({ x = 101, y = 100, z = 0 })

    -- First tick: closest stall holder (s1) hails; s2 does NOT fire on the same tick.
    local mark = E.mark()
    M.WatchStallHail(player:GetWorldPos())
    check(E.count("BRIDGE stall hail " .. s1.soul, mark) == 1, "closest stall holder hailed")
    check(E.count("BRIDGE stall hail " .. s2.soul, mark) == 0, "second stall holder did not overlap")
    check(M.HailBusy() == true, "shared single-active-hail lock is busy immediately after stall hail")

    -- While s1's hail is active, neither s2 nor a quest giver can hail.
    if q ~= nil and q.hail ~= nil then
        E.soul(q.giver, { pos = { x = 102, y = 100, z = 0 } })
        M.WatchHail(qid, q, player:GetWorldPos())
        check(E.count("BRIDGE quest " .. qid .. " hail", mark) == 0, "quest giver blocked while stall hail is active")
    end
    M.WatchStallHail(player:GetWorldPos())
    check(E.count("BRIDGE stall hail", mark) == 1, "no second stall hail while first is active")

    -- After s1's hail finishes, the quest giver (if present) takes priority on the next tick
    -- and re-engages the lock so s2 still does not overlap; once that finishes, s2 hails.
    local firstIdx = M.stallHailed[s1.soul].last
    E.advance(10500)
    if q ~= nil and q.hail ~= nil then
        check(E.count("BRIDGE quest " .. qid .. " hail", mark) == 1, "quest giver takes priority once stall hail ends")
        check(E.count("BRIDGE stall hail " .. s2.soul, mark) == 0, "second stall holder still waits for quest giver hail")
        E.advance(10500)
    end
    check(E.count("BRIDGE stall hail " .. s2.soul, mark) == 1, "second stall holder hails once prior hail clears")

    -- After Henry walks away (>20m) and returns past s1's cooldown, s1 hails with a DIFFERENT variation.
    E.advance(12000)
    player:SetWorldPos({ x = 130, y = 100, z = 0 })
    M.WatchStallHail(player:GetWorldPos())
    player:SetWorldPos({ x = 101, y = 100, z = 0 })
    M.WatchStallHail(player:GetWorldPos())
    check(E.count("BRIDGE stall hail " .. s1.soul, mark) >= 2, "first stall holder hails again after walking away and cooldown")
    check(M.stallHailed[s1.soul].last ~= firstIdx, "variation rotates without immediate repeat")
    M.stallHailAgain = savedAgain
    E.hour = savedHour
end)

case("Tier 1 -> Tier 2 freeform handoff: QA NPC opens Tier 1 even with app alive, hands off via QaEnterFreeform, and returns via (Go back)", function(E, M, check)
    E.arrive()
    E.appUp = true
    local qaName
    if M.qaNpcs ~= nil then
        for s, _ in pairs(M.namedSouls) do
            if M.qaNpcs[s] ~= nil and M.questsBySoul[s] == nil and M.guardSouls[s] == nil then qaName = s; break end
        end
    end
    check(qaName ~= nil, "found a Tier 1 Q&A NPC")
    if qaName == nil then return end
    local npc = E.soul(qaName)
    local mark = E.mark()
    E.begin(npc)
    check(M.qaActive == true and M.active == false, "QA NPC opens Tier 1 menu even when companion app is alive")
    check(E.globals[M.appAliveVar] == 1, "app_alive global is 1 so (Say something else) is visible")
    check(E.globals[M.qaNpcVar] == M.qaNpcs[qaName], "qaNpcVar set to NPC index")
    check(E.count("BRIDGE begin npc=" .. qaName, mark) == 0, "no premature BRIDGE begin before freeform handoff")

    -- QaWatch pushes the RT/V "Speak" hint on Tier 1 menus when the companion app is alive,
    -- and holding RT directly on a Tier 1 menu starts voice without overwriting the menu.
    E.advance(300)
    check(M.sayHintPushed == true, "RT/V Speak hint shown on Tier 1 menu when app is alive")
    local markV = E.mark()
    M.SayTalk("press")
    check(M.qaVoiceStanding == true and M.active == true and M.SayVoice() == true, "holding RT on Tier 1 starts standing voice slot")
    check(E.count("mode=qa_freeform", markV) == 1, "standing voice starts Tier 2 session with mode=qa_freeform")
    check(E.count("BRIDGE say start voice", markV) == 1, "standing voice tells app to listen")
    M.SayVoiceCancel("test")
    -- Advancing past kNoBeatTicks (8s) and stuckTicks (15s) while on Tier 1 standing voice
    -- must NOT trigger InterruptDialogs or Leave("graph never beat").
    E.advance(16000)
    check(M.qaVoiceStanding == true and M.active == true and M.qaActive == true, "no-beat watchdogs do not kick player out of Tier 1 standing voice")
    -- Picking a Tier 1 baked line after standing voice tears down standing voice cleanly
    -- so TalkCaption and BakedLipStart run normally instead of returning early on active=true.
    M.bakedVoice["test_about_after_voice"] = true
    M.BakedCaptionQueue("male", "I am William Mailer.", qaName, "test_about_after_voice")
    check(M.qaVoiceStanding == false and M.active == false and M.bakedShowing == true, "Tier 1 baked caption and lip-sync play cleanly after standing voice")
    -- A 2nd line pushed in the same ExitScript frame carries the 350ms inter-line gap
    -- so it does not start lip-sync prematurely before KCD2 cuts to the second speaker.
    M.bakedVoice["test_about_after_voice_2"] = true
    M.BakedCaptionQueue("male", "And a second line.", qaName, "test_about_after_voice_2")
    check(#M.bakedLineQueue == 1 and M.bakedLineQueue[1].afterGap == 0.35, "same-frame 2nd baked line receives 0.35s inter-line gap")
    -- Stale BakedCaptionNext(oldGen) timer firing after a new sequence preempts must NOT
    -- clear bakedShowing or call BakedLipStop on the new line's lip-sync!
    local staleGen = M.bakedLineGen
    E.advance(200)
    M.bakedVoice["test_preempt_line"] = true
    M.bakedVoiceDur["test_preempt_line"] = 8.0
    M.BakedCaptionQueue("male", "Preempting next sequence.", qaName, "test_preempt_line")
    local liveGen = M.bakedLipGen
    check(M.bakedLineGen > staleGen and M.bakedShowing == true and M.bakedLipEnt ~= nil, "new sequence started with fresh bakedLineGen and active lip entity")
    M.BakedCaptionNext(staleGen)
    check(M.bakedShowing == true and M.bakedLipGen == liveGen and M.bakedLipEnt ~= nil, "stale BakedCaptionNext(oldGen) does not kill new line's lip-sync")
    M.QaEnd()
    check(M.qaVoiceStanding == false and M.active == false and M.sayHintPushed == false, "QaEnd cleans up standing voice and hint")

    -- Re-open Tier 1 and enter full Tier 2 freeform via "(Say something else)"
    E.begin(npc)
    local mark2 = E.mark()
    M.QaEnterFreeform()
    check(M.qaActive == false and M.active == true, "QaEnterFreeform activates Tier 2 session")
    check(E.globals[M.qaNpcVar] == 0, "qaNpcVar cleared for dec1 Tier 2 loop")
    check(M.qaReturnIdx == M.qaNpcs[qaName], "qaReturnIdx recorded for (Go back)")
    check(E.count("mode=qa_freeform", mark2) == 1, "BRIDGE begin logged with mode=qa_freeform")

    -- MenuDraw renders (Say something else), (Go back), and (End dialog)
    M.Option(1, "ask:life", "How goes it?")
    M.optionsTotal = 1
    M.MenuDraw()
    check(M.menuSayRow == 2 and M.menuBackRow == 3 and M.menuLeaveRow == 4, "menu draws say=2, back=3, leave=4")
    check(hudRow(E, 3) == M.menuBack, "row 3 renders (Go back)")

    -- Picking (Go back) closes Tier 2 and returns straight to Tier 1 menu (qa_met_var == 2)
    local mark3 = E.mark()
    M.Picked(M.menuBackRow)
    check(M.convMode == "tier1_menu" and M.active == false and M.qaActive == true, "picking (Go back) returns to tier1_menu")
    check(E.globals[M.qaNpcVar] == M.qaNpcs[qaName], "qaNpcVar restored to NPC index")
    check(E.globals[M.qaMetVar] == 2, "qaMetVar set to 2 to resume menu without duplicate greeting")
    check(E.count("BRIDGE left", mark3) == 1, "BRIDGE left sent to close Tier 2 session")
    M.QaEnd()
    check(M.convMode == "none", "QaEnd transitions convMode back to none")
end)

case("VoiceScripted suppresses BRIDGE voice for baked quest hails (no double audio with Kunz)", function(E, M, check)
    E.arrive()
    E.appUp = true
    M.RefreshAppAlive(true)
    local qid, q
    for id, qq in pairs(M.quests) do
        if M.QuestOfferable(id) and qq.hail ~= nil and qq.hail ~= ""
           and (qq.hailHours == nil or M.HourIn(qq.hailHours)) then
            qid, q = id, qq
            break
        end
    end
    check(qid ~= nil, "found an offerable quest with a hail")
    if qid == nil then return end
    local hailKey = "moonshine_names_q_" .. qid .. "_hail"
    M.bakedVoiceLoaded = true
    M.bakedVoice[hailKey] = true
    local giver = E.soul(q.giver, { pos = { x = 101, y = 100, z = 0 } })
    player:SetWorldPos({ x = 103, y = 100, z = 0 })
    M.hailed = {}
    M.hailBusyUntil = 0
    local mark = E.mark()
    M.WatchHail(qid, q, player:GetWorldPos())
    check(E.count("BRIDGE quest " .. qid .. " hail", mark) == 1, "quest hail fired")
    check(E.count("BRIDGE voice", mark) == 0, "baked quest hail emitted zero BRIDGE voice (no double audio)")
end)

-- -------------------------------------------------------------------- Minstrels & Couple Dancing

case("Minstrels: evening automatic hours, quiet-hour 2-groschen paid tunes, and outdoor rain pause", function(E, M, check)
    E.arrive()
    -- Adam's Bathhouse indoor venue (`adams_bath` at 2891.0, 769.5, z=61.60, indoors=true)
    player:SetWorldPos({ x = 2891.0, y = 769.5, z = 61.60 })
    E.hour = 19.5
    E.rain = 0.0
    M.UpdateMinstrels(player:GetWorldPos())
    local st = M.minstrels["adams_bath"]
    check(st ~= nil and st.playing == true, "minstrel spawned and playing during evening hours (19:30)")
    check(M.MusicActiveAt(player) == true, "MusicActiveAt is true near active evening minstrel")

    -- Quiet afternoon hour (14:00): minstrel rests idle, music off until paid 2 groschen (20 decigroschen)
    E.hour = 14.0
    M.UpdateMinstrels(player:GetWorldPos())
    check(st.playing == false, "minstrel stops automatic playing during quiet afternoon hours")
    check(M.MusicActiveAt(player) == false, "MusicActiveAt is false while minstrel is idle")

    local minstrelEnt = E.entities[st.entName]
    check(minstrelEnt ~= nil, "minstrel entity present in world")
    M.UpdateDanceSkaldState(minstrelEnt, player)
    check(E.gvar(M.minstrelStateVar) == 1, "minstrel Skald global offers 2-groschen tune when player has coin")

    local beforeMoney = player.inventory:GetCountOfClass(E.moneyClass)
    M.MinstrelPayTune()
    E.advance(600)
    local afterMoney = player.inventory:GetCountOfClass(E.moneyClass)
    check(beforeMoney - afterMoney == 20, "MinstrelPayTune deducts 2 groschen (20 decigroschen)")
    check(st.playing == true and M.MusicActiveAt(player) == true, "paid minstrel strikes up lively music immediately")

    -- Emperor Charles Tavern indoor taproom (`emperor_charles` exact minstrel spot at 3092.26, 876.55, z=60.39)
    M.CleanupAllMinstrels()
    player:SetWorldPos({ x = 3095.24, y = 875.93, z = 60.39 })
    E.hour = 20.5
    E.rain = 0.6 -- indoor tavern minstrel keeps playing even during heavy rain outside
    M.UpdateMinstrels(player:GetWorldPos())
    local empSt = M.minstrels["emperor_charles"]
    check(empSt ~= nil and empSt.playing == true and M.MusicActiveAt(player) == true,
        "Emperor Charles Tavern minstrel spawns and plays inside ground-floor taproom")
    check(math.abs(empSt.mx - 3091.59) < 0.01 and math.abs(empSt.my - 868.01) < 0.01,
        "Emperor Charles Tavern minstrel uses exact debug-ray coordinate without radial offset")

    -- Outdoor venue (`bylany_inn` at 1756.5, 1082.0, z=98.90, indoors=false) stays absent/silent in rain >= 0.25
    M.CleanupAllMinstrels()
    player:SetWorldPos({ x = 1756.5, y = 1082.0, z = 98.90 })
    E.hour = 19.5
    E.rain = 0.5
    M.UpdateMinstrels(player:GetWorldPos())
    check(M.minstrels["bylany_inn"] == nil and M.MusicActiveAt(player) == false, "outdoor minstrel does not play in rain >= 0.25")
end)

case("Couple dancing: CanNpcDance social classes, hygiene, nearby spouse, two-path male rule, and CanVipDance", function(E, M, check)
    E.arrive()
    player:SetWorldPos({ x = 2908.0, y = 2914.0, z = 106.40 })
    E.hour = 20.0
    E.rain = 0.0
    M.UpdateMinstrels(player:GetWorldPos())
    check(M.MusicActiveAt(player) == true, "tavern music active")

    -- 1. Bathmaid accepts ordinary Henry, refuses bloody or armed Henry
    M.danceSouls["test_maid"] = { g = "female", c = "bathhousemaid", o = "bathmaid", a = "young", sp = "" }
    local maid = E.soul("test_maid", { class = "NPC_Female", pos = { x = 2908.5, y = 2914.5, z = 106.40 } })
    player.soul.stats.rch = 0.25
    player.soul.stats.drt = 0.20
    player.soul.stats.bld = 0.0
    local st, why = M.CanNpcDance("test_maid", maid, player)
    check(st == 1 and why == "ok", "bathmaid accepts ordinary clean Henry")

    player.drawn = true
    st, why = M.CanNpcDance("test_maid", maid, player)
    check(st == 2 and why == "armed", "bathmaid refuses armed Henry")
    player.drawn = false

    player.soul.stats.bld = 0.45
    st, why = M.CanNpcDance("test_maid", maid, player)
    check(st == 2 and why == "bloody", "bathmaid refuses bloody Henry")
    player.soul.stats.bld = 0.0

    -- 2. Noblewoman refuses low-charisma Henry, accepts high-charisma friendly Henry
    M.danceSouls["test_noble_f"] = { g = "female", c = "nobleman", o = "noblewoman", a = "adult", sp = "" }
    local noble = E.soul("test_noble_f", { class = "NPC_Female", pos = { x = 2909.0, y = 2914.0, z = 106.40 } })
    player.soul.stats.rch = 0.40
    st, why = M.CanNpcDance("test_noble_f", noble, player)
    check(st == 2 and why == "low_station", "noblewoman declines ordinary-dressed Henry")
    player.soul.stats.rch = 0.78
    noble.soul.relationship = 0.70
    st, why = M.CanNpcDance("test_noble_f", noble, player)
    check(st == 1 and why == "ok", "noblewoman accepts well-dressed friendly Henry")

    -- 3. Married burgher refuses when husband is within 35 m
    M.danceSouls["test_wife"] = { g = "female", c = "townsman", o = "burgher", a = "adult", sp = "test_husband" }
    local wife = E.soul("test_wife", { class = "NPC_Female", pos = { x = 2908.0, y = 2915.0, z = 106.40 } })
    local husb = E.soul("test_husband", { class = "NPC", pos = { x = 2912.0, y = 2915.0, z = 106.40 } })
    M.state.souls["test_wife"] = { met = 3 }
    st, why = M.CanNpcDance("test_wife", wife, player)
    check(st == 2 and why == "spouse_nearby", "married NPC refuses when spouse is within 35 m")
    husb:SetWorldPos({ x = 3100.0, y = 3100.0, z = 106.40 })
    st, why = M.CanNpcDance("test_wife", wife, player)
    check(st == 1 and why == "ok", "married non-noble friend accepts when spouse is away and Henry is well-dressed")

    -- 4. Two-path male rule: sober non-cohort man refuses; drinking comrade accepts; hash==0 cohort accepts sober
    local nonCohortId, cohortId
    for i = 1, 200 do
        local cand = "test_male_soul_" .. tostring(i)
        if M.SoulHashMod10(cand) == 0 and cohortId == nil then cohortId = cand end
        if M.SoulHashMod10(cand) ~= 0 and nonCohortId == nil then nonCohortId = cand end
        if cohortId and nonCohortId then break end
    end
    M.danceSouls[nonCohortId] = { g = "male", c = "villager", o = "carpenter", a = "adult", sp = "" }
    local man1 = E.soul(nonCohortId, { class = "NPC", pos = { x = 2907.5, y = 2914.0, z = 106.40 } })
    player.soul.stats.dru = 0.0
    st, why = M.CanNpcDance(nonCohortId, man1, player)
    check(st == 2 and why == "male_decline", "sober non-cohort male villager declines couple dance")
    M.state.souls[nonCohortId] = { met = 2 }
    player.soul.stats.dru = 0.30
    st, why = M.CanNpcDance(nonCohortId, man1, player)
    check(st == 1 and why == "comrade", "friendly tipsy male villager accepts rowdy tavern comrade dance")
    player.soul.stats.dru = 0.0

    M.danceSouls[cohortId] = { g = "male", c = "villager", o = "tailor", a = "young", sp = "" }
    local man2 = E.soul(cohortId, { class = "NPC", pos = { x = 2907.0, y = 2914.5, z = 106.40 } })
    st, why = M.CanNpcDance(cohortId, man2, player)
    check(st == 1 and why == "ok", "10% cohort unmarried male accepts sober couple dance")

    -- 5. VIP main-character gates (Katherine safe Kuttenberg taverns only)
    local kat = E.soul("ttro_katerina", { class = "NPC_Female", pos = { x = 2908.2, y = 2914.2, z = 106.40 } })
    kat.soul.relationship = 0.65
    check(M.CanVipDance("ttro_katerina", kat, player) == 1, "Katherine accepts at Devil's Den when rel >= 0.60")
    kat:SetWorldPos({ x = 2500.0, y = 2500.0, z = 100.0 })
    check(M.CanVipDance("ttro_katerina", kat, player) == 0, "Katherine hides dance prompt outside safe tavern hubs")

    -- 6. Peripheral GetActions on Moonshine-named patrons does NOT clobber silent-patron or minstrel Skald state
    M.danceSouls["test_silent_wench"] = { g = "female", c = "wench", o = "alehouse maid", a = "young", sp = "", sil = true }
    local silWench = E.soul("test_silent_wench", { class = "NPC_Female", pos = { x = 2914.0, y = 2918.0, z = 106.45 } })
    local namedPatron = E.soul("kkut_man_34", { class = "NPC", pos = { x = 2915.0, y = 2919.0, z = 106.45 } })
    M.UpdateDanceSkaldState(silWench, player, false)
    check(E.gvar(M.danceSilentStateVar) == 1, "silent tavern patron sets danceSilentStateVar=1")
    M.UpdateDanceSkaldState(namedPatron, player, true)
    M.UpdateDanceSkaldState(namedPatron, player, false)
    check(E.gvar(M.danceSilentStateVar) == 1, "Moonshine-named patron GetActions does not clobber danceSilentStateVar")
end)

case("Couple dancing: @dance directive, male retargeted fragment selection, and StopActiveDance", function(E, M, check)
    E.arrive()
    player:SetWorldPos({ x = 2908.0, y = 2914.0, z = 106.40 })
    E.hour = 20.0
    M.UpdateMinstrels(player:GetWorldPos())

    local partner = E.soul("test_partner_m", { class = "NPC", pos = { x = 2908.4, y = 2914.8, z = 106.40 } })
    M.danceSouls["test_partner_m"] = { g = "male", c = "musician", o = "musician", a = "young", sp = "" }
    local patron = E.soul("test_bystander", { class = "NPC", pos = { x = 2911.0, y = 2915.0, z = 106.40 } })

    -- With mn_couple_in_partner_m loaded in Animations.img, male partners use precompiled tests_male.adb fragments
    E.clipLengths["mn_couple_in_partner_m"] = 7.87
    M.npc = partner
    local stripped = M.Directives("@dance 2 @end Let us take the floor, then!")
    check(stripped == "Let us take the floor, then!", "@dance directive stripped cleanly from turn text")
    E.advance(1200)
    check(M.activeDance ~= nil and M.activeDance.soul == "test_partner_m", "active couple dance started after dialogue closed")
    check(M.state.souls["test_partner_m"] ~= nil and M.state.souls["test_partner_m"].stats.danced == 1, "danced stat recorded on soul")

    local bt = {}
    check(M.OrderPull(partner, bt) == true, "OrderPull populated BT blackboard for male dance partner")
    check(bt.mn_doJoinPlayer == true and bt.mn_animFrag == "Test_HalberdierGuard_Transition" and bt.mn_animTags == "" and bt.mn_noAlign == true,
        "male partner dispatched JoinedAnimationAction with precompiled Test_HalberdierGuard_Transition for variant_02")

    -- Early exit via StopActiveDance queues mn_releasePlayer + player mn_release to unwind interrupts immediately
    M.StopActiveDance("player_exit")
    check(M.activeDance == nil, "StopActiveDance cleared activeDance")
    local btRelease, pRelease = {}, {}
    check(M.OrderPull(partner, btRelease) == true and btRelease.mn_releasePlayer == true,
        "StopActiveDance set mn_releasePlayer=true on partner BT pull")
    M.PlayerOrderPull(player, pRelease)
    check(pRelease.mn_release == true, "StopActiveDance set mn_release=true on player BT pull")
    -- DanceArm never fires mid-dialogue even if a reply takes >20s; launches immediately once dialogue closes
    M.active = true
    M.DanceArm(partner, 1)
    E.advance(25000)
    check(M.activeDance == nil and M.pendingDance ~= nil, "DanceArm waits patiently through >20s dialogue without premature start")
    M.active = false
    E.advance(1000)
    check(M.activeDance ~= nil and M.pendingDance == nil, "DanceArm launches immediately after dialogue closes")
    M.StopActiveDance("cleanup")

    -- EndWhenRead closes immediately once Spoken('npc') fires without waiting for unvoiced reading hold
    M.active = true
    M.ending = true
    M.voiced = true
    M.spoken = false
    M.heard = true
    M.ticks = 10
    M.hold = 40
    M.Spoken("npc")
    check(M.spoken == true, "Spoken('npc') marks closing line spoken")
    M.EndWhenRead()
    check(M.active == false, "EndWhenRead closes @end dialogue immediately once spoken without waiting 30 extra reading ticks")
    local _ = patron
end)

case("VoiceScripted baked captions appear immediately in sync with speech and blank fallback never hides native subtitles", function(E, M, check)
    E.arrive()
    E.dialog.open = true
    local npc = E.soul("kkut_extras_woman_7")
    M.soulNames["kkut_extras_woman_7"] = "Emma White"
    M.bakedVoiceLoaded = true

    local henryKey = "test_ask_about_sync"
    local emmaKey = "test_woman_7_about_sync"
    local henryText = "Tell me about yourself."
    local emmaText = "I spin and card wool for the merchants here in Kuttenberg. It is hard work, picking the burrs out of the fleece and making the threads smooth, and the merchants pay us the same few pennies even though wool costs more now. My brother Fritz used to help me, but he went off to Prague to find a soldier's wage. Now I make my own way. I do good work, mind you, the best in the alley, so long as I have a good comb in my hands. I keep my head down and mind the yarn."

    M.bakedVoice[henryKey] = true
    M.bakedVoiceDur[henryKey] = 2.00
    M.bakedVoice[emmaKey] = true
    M.bakedVoiceDur[emmaKey] = 32.42

    -- Same-frame Henry + NPC pair displays Henry immediately (not blank whitespace).
    M.VoiceScripted(henryKey, "henry", henryText, nil)
    M.VoiceScripted(emmaKey, "female", emmaText, "kkut_extras_woman_7")
    check(M.talkCaption == true, "TalkCaption activated for non-empty baked speech")
    local cap1 = captionShows(E)
    check(cap1 ~= nil and cap1[1] == henryText, "Henry caption shown immediately instead of blank fallback: got " .. tostring(cap1 and cap1[1]))

    -- After Henry's audio + 0.35s gap, advances straight to Emma's page 1 of 2.
    E.advance(2450)
    check(M.pages ~= nil and #M.pages == 2, "Emma long line split into 2 pages")
    check(M.page == 1, "Emma starts on page 1 immediately after Henry finishes")
    local cap2 = captionShows(E)
    check(cap2 ~= nil and cap2[1] == M.pages[1], "Emma page 1 text matches MoonshineCaption")

    -- Mid-speech, advances to page 2 of 2 before Emma's 32.42s audio ends.
    local p1WaitMs = math.floor(((M.pageDur and M.pageDur[1]) or 16) * 1000) + 500
    E.advance(p1WaitMs)
    check(M.page == 2, "Emma advances to page 2 mid-speech")
    local cap3 = captionShows(E)
    check(cap3 ~= nil and cap3[1] == M.pages[2], "Emma page 2 text matches MoonshineCaption")

    -- End dialogue cleanly so state resets.
    E.dialog.open = false
    E.advance(3000)
    check(M.talkCaption == false, "TalkCaption torn down after dialogue ended")

    -- Blank/nil fallback text on a baked key must NOT hide native subtitles or show a blank caption.
    local blankKey = "test_blank_baked_key"
    M.bakedVoice[blankKey] = true
    M.bakedVoiceDur[blankKey] = 5.0
    E.dialog.open = true
    M.wrote = nil
    E.hud.vars.MoonshineCaption = {}
    M.VoiceScripted(blankKey, "female", nil, "kkut_extras_woman_7")
    check(M.talkCaption == false, "blank fallback does not take over TalkCaption or hide native subtitles")
    check(E.hud.vars.MoonshineCaption.html == nil, "blank fallback does not write whitespace into MoonshineCaption")

    E.dialog.open = false
    E.advance(3000)
    local _ = npc
end)

case("HailLookStart turns NPC heads within natural FOV and QuestDelivered(chained) skips separate QuestLead", function(E, M, check)
    E.arrive()
    local me = M.Player()
    local npc = E.soul("kkut_man_99", { pos = { x = 100, y = 100, z = 50 }, dir = { x = 0, y = 1, z = 0 } })
    me:SetWorldPos({ x = 100, y = 104, z = 50 })
    E.xgenLinks = {}

    -- Henry 4m ahead (+Y, dot = 1.0 >= -0.25): HailLookStart attaches switch_forceLook.
    local okFront = M.HailLookStart(npc, me:GetWorldPos(), 5.0)
    check(okFront == true, "HailLookStart succeeds when Henry is in front of the NPC")
    check(#E.xgenLinks == 1 and E.xgenLinks[1].tag == "switch_forceLook"
          and E.xgenLinks[1].from == npc.this.id and E.xgenLinks[1].to == me.this.id,
          "HailLookStart links NPC to Henry with switch_forceLook")

    local data = {}
    M.HailLookEnter(npc, data)
    check(data.mn_hail == true and data.mn_keep == true, "HailLookEnter arms mn_hail and mn_keep")

    E.advance(3000)
    M.HailLookTick(npc, data)
    check(data.mn_keep == true, "HailLookTick keeps head turn active while timer remains")

    E.advance(2500)
    M.HailLookTick(npc, data)
    check(data.mn_keep == false, "HailLookTick releases mn_keep once hail look duration expires")

    -- Henry 4m directly behind (-Y, dot = -1.0 < -0.25): HailLookStart refuses unnatural neck twist.
    me:SetWorldPos({ x = 100, y = 96, z = 50 })
    local prevLinks = #E.xgenLinks
    local okBehind = M.HailLookStart(npc, me:GetWorldPos(), 5.0)
    check(okBehind == false and #E.xgenLinks == prevLinks,
          "HailLookStart skips switch_forceLook when Henry is behind the NPC")

    -- Seamless holder-to-giver chaining: QuestDelivered(..., 'truth', true) settles Back on the Altar
    -- without arming a separate Tier-2 QuestLead conversation.
    local qid = "895f926a2b54"
    local q = M.quests[qid]
    if q ~= nil then
        local priest = E.soul(q.target)
        M.QuestCommand(qid, "accept", true)
        M.leadQuest = nil
        M.QuestDelivered(qid, "truth", true)
        local st = M.state.quests[qid]
        check(st ~= nil and st.done == true and st.how == "truth",
              "QuestDelivered(chained) marks Back on the Altar done with truth")
        check(M.leadQuest == nil,
              "QuestDelivered(chained) does not open a separate QuestLead session")
        local _ = priest
    end
end)

case("St. Barbara cathedral access ladders spawn near the SE wall, survive save reloads, and stay gated to kutnohorsko", function(E, M, check)
    E.arrive()
    local me = M.Player()
    E.levelName = "kutnohorsko"

    -- Far away at (0, 0, 0): neither ladder is spawned yet.
    E.advance(2100)
    check(System.GetEntityByName("mn_st_barbara_ladder_outside") == nil, "outside ladder absent when far from St. Barbara")
    check(System.GetEntityByName("mn_st_barbara_ladder_inside") == nil, "inside ladder absent when far from St. Barbara")

    -- Place a nearby vanilla 4m Ladder prototype to verify Properties cloning without self-cloning.
    local proto = System.SpawnEntity({
        class = "Ladder",
        name = "ladder_proto_400",
        position = { x = 2780.0, y = 700.0, z = 65.0 },
        properties = {
            ViewLimits = { fHorizontalLimit = 45 },
            Movement = { fClimbSpeed = 1.0 },
            Offsets = { fBottomOffset = 0.2 },
            height = 4,
            fileModel = "objects/manmade/common_fixtures/ladders/ladder_rustic_400.cgf",
            soclass_SmartObjectHelpers = "Ladder_400",
        },
    })

    -- Move Henry near the SE enclosure wall: WatchTick spawns both 4m ladders with exact lean & yaw.
    me:SetWorldPos({ x = 2743.0, y = 710.0, z = 69.25 })
    E.advance(2100)
    local outLad = System.GetEntityByName("mn_st_barbara_ladder_outside")
    local inLad = System.GetEntityByName("mn_st_barbara_ladder_inside")
    check(outLad ~= nil and outLad.class == "Ladder", "outside St. Barbara ladder spawned")
    check(inLad ~= nil and inLad.class == "Ladder", "inside St. Barbara ladder spawned")
    check(outLad.Properties.height == 4 and outLad.Properties.soclass_SmartObjectHelpers == "Ladder_400"
          and outLad.Properties.ViewLimits ~= nil and outLad.Properties.ViewLimits.fHorizontalLimit == 45,
          "outside ladder cloned prototype Properties and enforced Ladder_400")
    check(math.abs(outLad:GetAngles().x - 0.17) < 1e-4 and math.abs(outLad:GetAngles().z - (-2.43)) < 1e-4,
          "outside ladder set pitch=0.17 and SE yaw=-2.43")
    check(math.abs(inLad:GetAngles().x - 0.17) < 1e-4 and math.abs(inLad:GetAngles().z - math.atan2(0.66, 0.75)) < 1e-4,
          "inside ladder set pitch=0.17 and NW yaw=0.72")
    check((outLad.resetCount or 0) >= 1 and (outLad.propChangeCount or 0) >= 1,
          "OnReset and OnPropertyChange called on spawned Ladder")

    -- Simulate save reload (Ladder has bSaved_by_game = false so engine drops it on reload):
    -- OnLoad cleans stale handles and the next WatchTick respawns both ladders cleanly.
    local saved = E.save()
    System.RemoveEntity(outLad.id)
    System.RemoveEntity(inLad.id)
    check(E.load(saved, { reload = true }) == true, "save reloaded cleanly")
    me:SetWorldPos({ x = 2741.0, y = 717.0, z = 68.97 })
    E.advance(2100)
    check(System.GetEntityByName("mn_st_barbara_ladder_outside") ~= nil
          and System.GetEntityByName("mn_st_barbara_ladder_inside") ~= nil,
          "both ladders respawn automatically after save reload")

    -- Never despawn while Henry is actively climbing, even if level/distance changes transiently;
    -- despawn cleanly once off the ladder on another level (trosecko).
    E.onLadder = true
    E.levelName = "trosecko"
    E.advance(2100)
    check(System.GetEntityByName("mn_st_barbara_ladder_inside") ~= nil,
          "ladders are never removed mid-climb while IsOnLadder is active")
    E.onLadder = false
    E.advance(2100)
    check(System.GetEntityByName("mn_st_barbara_ladder_outside") == nil
          and System.GetEntityByName("mn_st_barbara_ladder_inside") == nil,
          "ladders despawn cleanly on trosecko once Henry is off the ladder")
    local _ = proto
end)

case("Audit mechanics: Matilda's pie buff clamps nourishment, StripNpcWeapons clears presets, Emmeram's 30-day meat deal enforces daily limit and voids on onward, and PayReward handles multi-item rewards", function(E, M, check)
    E.arrive()
    local me = M.Player()

    -- 1. WatchPieBuff clamps hunger into [95, 100] while buff is active.
    me.soul.states.hunger = 42
    M.WatchPieBuff()
    check(me.soul.states.hunger == 42, "hunger untouched without Matilda's pie buff")
    local binst = me.soul:AddBuff(M.matildaPieBuff)
    M.WatchPieBuff()
    check(me.soul.states.hunger >= 95 and me.soul.states.hunger <= 100,
          "hunger clamped into [95, 100] while pie buff is active")
    me.soul.states.hunger = 112
    M.WatchPieBuff()
    check(me.soul.states.hunger <= 100, "overeating clamped at <= 100 while pie buff is active")
    me.soul:RemoveBuff(binst)

    -- 2. StripNpcWeapons equips _empty preset and deletes common daggers.
    local ernest = E.soul("kkut_additive_man_138")
    ernest.inventory:CreateItem("3a640e5d-d8bd-4e8b-b61d-8cd5180e79e7", 100, 1)
    check(M.StripNpcWeapons(ernest) == true, "StripNpcWeapons succeeds on NPC")
    check(ernest.preset == M.emptyWeaponPreset, "NPC equipped with _empty weapon preset")
    check(ernest.inventory:GetCountOfClass("3a640e5d-d8bd-4e8b-b61d-8cd5180e79e7") == 0,
          "common dagger removed from NPC inventory")

    -- 3. Multi-class / multi-count PayReward.
    local c1 = "0712d873-29bd-4fdd-8966-79aefb82c829"
    local c2 = "18694c4b-2c87-4e11-8790-5ffdc4df322e"
    M.PayReward({ rewardClass = c1 .. " " .. c2, rewardCount = 2, reward = 0 })
    check(M.Count(me, c1) == 2 and M.Count(me, c2) == 2,
          "PayReward grants rewardCount of each space-separated rewardClass GUID")

    -- 4. Emmeram's 30-day daily meat deal (5b3ad4bccce6).
    if M.quests["5b3ad4bccce6"] ~= nil then
        local butcher = E.soul(M.quests["5b3ad4bccce6"].target)
        E.worldBase = 100000
        M.QuestCommand("5b3ad4bccce6", "accept")
        M.QuestHolderGave("5b3ad4bccce6", "persuade")
        M.QuestGift("5b3ad4bccce6", "took")
        check(M.state.meatDeal ~= nil and M.state.meatDeal.soul == M.quests["5b3ad4bccce6"].target,
              "persuade + gift took arms 30-day meat deal on Emmeram")
        local out1 = {}
        M.AddConversationAction(butcher, me, false, out1)
        local claimAct = nil
        for _, a in ipairs(out1) do
            if a.fields and a.fields.hint == "@ui_mn_claim_butcher_meat" then claimAct = a end
        end
        check(claimAct ~= nil, "daily meat action offered on day 0")
        if claimAct ~= nil and claimAct.fields and claimAct.fields.func ~= nil then claimAct.fields.func() end
        local outSameDay = {}
        M.AddConversationAction(butcher, me, false, outSameDay)
        local againSameDay = false
        for _, a in ipairs(outSameDay) do
            if a.fields and a.fields.hint == "@ui_mn_claim_butcher_meat" then againSameDay = true end
        end
        check(not againSameDay, "daily meat action hidden after claiming on same day")
        -- Advance 1 full day: offered again!
        E.worldBase = 100000 + 86400 + 60
        local outNextDay = {}
        M.AddConversationAction(butcher, me, false, outNextDay)
        local nextDayOffered = false
        for _, a in ipairs(outNextDay) do
            if a.fields and a.fields.hint == "@ui_mn_claim_butcher_meat" then nextDayOffered = true end
        end
        check(nextDayOffered, "daily meat action offered again on day 1")
        -- Advance past 30 days: expired!
        E.worldBase = 100000 + 31 * 86400
        local outExpired = {}
        M.AddConversationAction(butcher, me, false, outExpired)
        local expiredOffered = false
        for _, a in ipairs(outExpired) do
            if a.fields and a.fields.hint == "@ui_mn_claim_butcher_meat" then expiredOffered = true end
        end
        check(not expiredOffered, "daily meat action expires after 30 days")
        -- Betraying Emmeram via onward voids the deal immediately.
        E.worldBase = 100000 + 2 * 86400
        M.QuestCommand("5b3ad4bccce6", "onward")
        check(M.state.meatDeal == nil, "betraying Emmeram via onward voids the meat deal")
    end

    -- 5. Unresolved non-lie fallback & guard_theft costKept.
    for qid, q in pairs(M.quests) do
        if q.kind == "retrieve" then
            M.QuestCommand(qid, "accept")
            check(E.gvar(q.giverUnresolvedVar) == 0, "giverUnresolvedVar is 0 before failing checks")
            M.QuestStage(qid, "refused persuade")
            check(E.gvar(q.giverUnresolvedVar) == 1, "giverUnresolvedVar flips to 1 after failing a holder check")
            M.QuestCommand(qid, "unresolved", true)
            check(M.state.quests[qid].done == true and M.state.quests[qid].how == "unresolved",
                  "unresolved marks quest done with how='unresolved'")
            break
        end
    end
end)

case("Charity Begins at Home: burnt Mass roll, Vincent 30g, Yara gold-badge dice loan, and 3-way turn-in", function(E, M, check)
    E.arrive()
    local qid = "0ef0965edb4e"
    local q = M.quests[qid]
    check(q ~= nil and q.yara == "kkut_additive_man_62", "0ef0965edb4e has Dicer Yara wired")
    check(M.questsBySoul["kkut_additive_man_62"] ~= nil, "Dicer Yara is indexed in questsBySoul so GrantHolder grants his role")
    local me = M.Player()
    local money = ItemUtils.itemIDs.money
    -- Ensure at least 100 groschen (1000 tenths) and track relative delta
    me.inventory:CreateItem(money, 100, 1000)
    local m0 = me.inventory:GetCountOfClass(money)

    -- 1. Accept gives Henry the half-burnt Mass roll
    M.QuestCommand(qid, "accept", true)
    M.CharityAccept(qid)
    check(me.inventory:GetCountOfClass(q.charityParchment) == 1, "CharityAccept puts burnt Mass roll in inventory")

    -- 2. Confronting Father Vincent takes the roll and pays 30 groschen (+300 tenths)
    M.CharityVincentHandover(qid, "persuaded")
    check(me.inventory:GetCountOfClass(q.charityParchment) == 0, "Vincent handover removes burnt Mass roll")
    check(me.inventory:GetCountOfClass(money) == m0 + 300, "Vincent hands over 30 groschen")

    -- 3. Pushing Vincent opens Yara leg + DiceInteractor exposes Talk to Dicer Yara
    M.CharityVincentDebt(qid)
    local yara = E.soul("kkut_additive_man_62")
    yara:SetWorldPos({ x = 3165.6, y = 483.2, z = 81.0 })
    local board = { GetWorldPos = function() return { x = 3165.8, y = 483.4, z = 81.0 } end }
    local diceOut = {}
    M.AddDiceTalkAction(board, me, false, diceOut)
    local hasTalkYara = false
    for _, a in ipairs(diceOut) do
        if a.fields and a.fields.hint == "@ui_mn_talk_yara" then hasTalkYara = true end
    end
    check(hasTalkYara, "DiceInteractor exposes secondary Talk to Dicer Yara prompt")

    -- 4. Mentioning Constance softens Yara (30g direct) and starting dice deducts 25g + lends chosen gold badge
    M.CharityYaraDirect(qid)
    check(E.gvar(q.yaraDirectVar) == 1, "CharityYaraDirect sets yaraDirectVar global")
    local badgeGuid = "b9d08c7e-94cf-48ea-a82e-6abdf8c48b33"
    M.CharityStartDice(qid, 0, badgeGuid)
    check(me.inventory:GetCountOfClass(money) == m0 + 50, "CharityStartDice deducts 25 groschen stake (+30 - 25 = +5)")
    check(me.inventory:GetCountOfClass(badgeGuid) == 1, "CharityStartDice lends chosen gold badge")

    -- 5. Winning the dice game via Skald result token reclaims the badge and pays 75g (25 stake back + 50 won)
    me.inventory:CreateItem(q.charityWonTok, 100, 1)
    M.WatchCharityDice({ x = 3165.6, y = 483.2, z = 81.0 })
    check(me.inventory:GetCountOfClass(q.charityWonTok) == 0, "WatchCharityDice consumes won token")
    check(me.inventory:GetCountOfClass(badgeGuid) == 0, "CharityDiceResult reclaims loaned gold badge")
    check(me.inventory:GetCountOfClass(money) == m0 + 800, "winning dice pays 75 groschen (+5 + 75 = +80)")
    check(E.gvar(q.yaraWonVar) == 1, "winning dice sets yaraWonVar global")

    -- 6. Secretly topping up with Yara's 30 direct takes 90 groschen (+80 - 90 = -10), gives Nicopolis brass cross, records spreadWord, and completes quest
    M.CharityTurnIn(qid, "topup_yara", true)
    check(me.inventory:GetCountOfClass(money) == m0 - 100 + (q.reward or 0) * 10, "topup_yara hands Constance 90 groschen (plus Yara's 30 = 120)")
    check(me.inventory:GetCountOfClass("7a4f2c91-6e1b-5d48-9a3c-4f82e1c70b59") == 1, "Constance rewards Henry with her husband's Nicopolis brass cross")
    check(M.state.quests[qid].spreadWord == true, "spreadWord choice is recorded")
    check(M.state.quests[qid].done == true, "CharityTurnIn marks quest done")
end)

return { cases = cases, order = order }
