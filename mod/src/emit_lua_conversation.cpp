#include "emit_internal.hpp"
#include "stall_hails.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace kcd2 {
namespace detail {

void append_lua_conversation(std::string& s, const std::string& g, const std::string& modid) {
    s += "function " + g + ".Screen()\n";
    s += "\tlocal wide, high, from = 1920, 1080, \"nothing, so a guess\"\n";
    s += "\tlocal ok, view = pcall(function() return System.GetViewport() end)\n";
    s += "\tif ok and type(view) == \"table\" and type(view.width) == \"number\" and\n";
    s += "\t\t\tview.width > 0 then\n";
    s += "\t\twide, high, from = view.width, view.height, \"GetViewport\"\n";
    s += "\tend\n";
    s += "\tlocal cw, ch = " + g + ".CVar(\"r_Width\"), " + g + ".CVar(\"r_Height\")\n";
    s += "\tif cw ~= nil and ch ~= nil and cw >= wide and ch >= high then\n";
    s += "\t\twide, high, from = cw, ch, \"r_Width and r_Height\"\n";
    s += "\tend\n";
    s += "\tif not " + g + ".viewTold then\n";
    s += "\t\t" + g + ".viewTold = true\n";
    s += "\t\tlocal vw = ok and type(view) == \"table\" and view.width or nil\n";
    s += "\t\tlocal vh = ok and type(view) == \"table\" and view.height or nil\n";
    s += "\t\t" + g + ".Log(\"BRIDGE screen \" .. wide .. \"x\" .. high .. \" from \" .. from ..\n";
    s += "\t\t\t\", viewport said \" .. tostring(vw) .. \"x\" ..\n";
    s += "\t\t\ttostring(vh) .. \", cvars said \" .. tostring(cw) .. \"x\" ..\n";
    s += "\t\t\ttostring(ch))\n";
    s += "\tend\n";
    s += "\treturn wide, high\n";
    s += "end\n";
    s += "\n";
    // Where a line goes, in the pixels DrawText wants, worked out once per line rather
    // than once per frame.
    //
    // Centring is an estimate and cannot be anything else. Of the 139 calls on System
    // not one measures a string, so the width of this one is guessed from how many
    // characters it has, and a guess that is out moves the line off centre and does
    // nothing worse.
    s += "function " + g + ".Where(text)\n";
    s += "\tlocal wide, high = " + g + ".Screen()\n";
    s += "\tlocal across = wide * " + g + ".drawX\n";
    s += "\tlocal down = high * " + g + ".drawY\n";
    // Half the characters' width back from the middle. The half again is because a
    // character is taller than it is wide in every face here.
    s += "\tacross = across - (#text * " + g + ".drawPixels * " + g + ".drawSize * 0.5) / 2\n";
    s += "\tif across < 0 then across = 0 end\n";
    s += "\treturn across, down\n";
    s += "end\n";
    s += "\n";
    // One line of the conversation, put where it was asked to go.
    //
    // (x, y, text, size, r, g, b, alpha), which is the reference's list with the font
    // taken out of it, and every part of that was measured rather than read. Seven call
    // shapes were tried once each: the engine took every numeric one without a word and
    // warned about both that carried a font name, on all 16295 paints of the session that
    // tried it, so there is no font here to choose. Then two arrangements of a colour were
    // drawn in red, one with a second size between the size and the red and one without,
    // and the one without is the one that came out red.
    //
    // The three-argument form is kept as the answer if even this is refused, and which
    // shape worked is remembered rather than rediscovered every frame.
    s += "function " + g + ".Stroke(text)\n";
    s += "\tif " + g + ".drawShape ~= 2 then\n";
    s += "\t\tlocal full = pcall(function()\n";
    s += "\t\t\tSystem.DrawText(" + g + ".shownX, " + g + ".shownY, text, " + g +
         ".drawSize, 1, 1, 1, 1)\n";
    s += "\t\tend)\n";
    s += "\t\tif full then\n";
    s += "\t\t\tif " + g + ".drawShape == 0 then\n";
    s += "\t\t\t\t" + g + ".drawShape = 1\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE DrawText takes a position, words, a size and\" ..\n";
    s += "\t\t\t\t\t\" a colour\")\n";
    s += "\t\t\tend\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal short, err = pcall(function()\n";
    s += "\t\tSystem.DrawText(" + g + ".shownX, " + g + ".shownY, text)\n";
    s += "\tend)\n";
    s += "\tif short then\n";
    s += "\t\tif " + g + ".drawShape ~= 2 then\n";
    s += "\t\t\t" + g + ".drawShape = 2\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE DrawText takes three arguments, not ten\")\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // Said once, then never again: this runs every frame, and a call that raises on
    // one frame will raise on all of them. The words carry on through the widget the
    // game shows its own notices in, which is plainer to look at but has been carrying
    // them all along.
    //
    // For the rest of the run of the game, not just this conversation. Trying again on
    // the next one would only find the same missing call, and would find drawTold
    // already true and so no longer arrange a way round it.
    s += "\tif not " + g + ".drawTold then\n";
    s += "\t\t" + g + ".drawTold = true\n";
    s += "\t\t" + g + ".mode = \"info\"\n";
    s += "\t\t" + g + ".Log(\"DrawText raised \" .. tostring(err) ..\n";
    s += "\t\t\t\", the words go through info text for the rest of this run\")\n";
    s += "\t\t" + g + ".Show(text, " + g + ".Reading(text))\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Drawn text lasts one frame, so a line stays up only as long as something keeps
    // asking for it. This is that asking: a timer that re-arms itself for as long as a
    // conversation is open, and lets go of the words when one ends.
    //
    // Nothing here decides when a line has been up long enough. It holds the last thing
    // said until the next thing is said, which is what the pump is already timing, and
    // means a player who looks away comes back to words still there rather than an
    // empty screen.
    s += "function " + g + ".Paint()\n";
    // Info text needs no pump because the widget keeps what it is given; the other two
    // roads both expire, one after a frame and one when the dialogue writes its own line
    // over ours.
    s += "\tif not " + g + ".active or " + g + ".mode == \"info\" then\n";
    s += "\t\t" + g + ".shown = \"\"\n";
    s += "\t\t" + g + ".painting = false\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // The put-back of the first caption road, kept for a probe that sets captionEvery:
    // the game's widget was emptied by the dialogue as each response began, and whatever
    // passed between its clear and our next write was a blink. Our own element holds its
    // words, so by default (captionEvery 0) nothing is put back and this branch is idle.
    s += "\tif " + g + ".mode == \"caption\" then\n";
    // What is put back is both rows: see Display.
    s += "\t\tlocal text, above = " + g + ".Display()\n";
    s += "\t\tif " + g + ".captionEvery > 0 and text ~= \"\" and\n";
    s += "\t\t\t\t" + g + ".paints % " + g + ".captionEvery == 0 then\n";
    // Straight past the dedupe, since the whole point of putting it back is saying again
    // what the widget was already told.
    s += "\t\t\t" + g + ".wrote = nil\n";
    s += "\t\t\t" + g + ".Write(text, above)\n";
    s += "\t\tend\n";
    s += "\telseif " + g + ".shown ~= \"\" then\n";
    s += "\t\t" + g + ".Stroke(" + g + ".shown)\n";
    s += "\tend\n";
    // How often the line actually goes back up, measured once a conversation and said
    // in the log. It is the number the whole approach rests on: asking for 10ms is not
    // the same as getting it, no shipped script asks Script.SetTimer for anything
    // faster than a second, and text that goes up less often than the game draws is
    // text that flickers. Counted against the pump's own ticks rather than a clock,
    // since the pump is the one timer here already known to keep time.
    s += "\t" + g + ".paints = " + g + ".paints + 1\n";
    s += "\tif not " + g + ".rateTold then\n";
    s += "\t\tlocal spent = " + g + ".ticks - " + g + ".paintFrom\n";
    s += "\t\tif spent >= 5 then\n";
    s += "\t\t\t" + g + ".rateTold = true\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE drew \" .. " + g + ".paints .. \" times in \" ..\n";
    s += "\t\t\t\tstring.format(\"%.1f\", spent * 0.4) .. \"s, about \" ..\n";
    s += "\t\t\t\tmath.floor(" + g + ".paints / (spent * 0.4)) .. \" a second\")\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal armed = pcall(function() Script.SetTimer(" + g + ".repaintMillis, " + g +
         ".Paint) end)\n";
    s += "\tif not armed then\n";
    s += "\t\t" + g + ".painting = false\n";
    s += "\t\t" + g + ".Log(\"Script.SetTimer refused, nothing will be drawn\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Words in front of a player, by whichever of the two roads is being taken.
    //
    // Both take the text itself rather than a name for one, which is the whole reason a
    // conversation is no longer finite: nothing is looked up, nothing is defined, and
    // nothing is kept from one line to the next.
    //
    // Info text is a queue that owns what it is given -- clearing it is what makes each
    // line replace the one before rather than stack under it, and seconds is how long it
    // stays. Drawing owns nothing and expires on its own, so there the seconds are
    // ignored and the line is simply handed to the painter, which is started here the
    // first time anything is said.
    // The game's own caption, out of the way for as long as a conversation lasts.
    //
    // The dialogue has a line to say on every beat and we have nothing for it to say: the
    // words the player reads are drawn separately, so anything the caption carries is a
    // second one underneath. Three tries at making that line invisible in the string all
    // showed something -- dots, then a box for a glyph the font lacks, then the id itself,
    // which is what the engine puts up when a stringId resolves to nothing.
    //
    // So the widget goes instead of the words in it. hud.gfx declares the caption as a
    // movie clip named Subtitles at bc.subtitles, and UIAction can hide a clip by name,
    // which is two calls a conversation rather than a fight with a string the dialogue
    // rewrites twice a beat.
    //
    // Both instance ids are tried because nothing here says which one a live element
    // answers to, -1 meaning every instance. Neither raises on a name the UI does not
    // know, so there is no reading back which of them worked: the log says what was
    // asked for and the screen says whether it landed.
    s += "function " + g + ".Caption(show)\n";
    s += "\tif UIAction == nil or UIAction.SetVisible == nil then\n";
    s += "\t\tif not " + g + ".captionTold then\n";
    s += "\t\t\t" + g + ".captionTold = true\n";
    s += "\t\t\t" + g + ".Log(\"UIAction.SetVisible is not there, the dialogue's caption\" ..\n";
    s += "\t\t\t\t\" stays on screen\")\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal ids = " + g + ".hudIds\n";
    s += "\tfor i = 1, #ids do\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tUIAction.SetVisible(\"hud\", ids[i], \"" + std::string(kCaptionClip) +
         "\", show)\n";
    s += "\t\tend)\n";
    // And empty as well as hidden, because a clip that is shown again should not bring
    // back the line it was hiding. ClearSubtitles is declared by the same element and
    // takes nothing.
    s += "\t\tif not show then\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tUIAction.CallFunction(\"hud\", ids[i], \"ClearSubtitles\")\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif not " + g + ".captionTold then\n";
    s += "\t\t" + g + ".captionTold = true\n";
    // Which way round, because this says "hide" whatever it was asked for otherwise, and a
    // log line that reports the opposite of what happened costs an hour the next time
    // something is wrong here.
    s += "\t\t" + g + ".Log(\"BRIDGE asked UIAction to \" ..\n";
    s += "\t\t\t(show and \"show \" or \"hide \") .. \"" + std::string(kCaptionClip) +
         "\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Our line in a caption of our own: the element the mod ships (kCaptionElement), a copy
    // of the game's caption widget that the dialogue system never writes to.
    //
    // The first road put the line in the game's widget through SetSubtitles, which bought
    // everything the drawn words had to be talked into -- the Scaleform face no font
    // definition can reach, wrapping, the plate, the place on the screen -- at the cost of
    // ownership: the dialogue empties that field at every beat and the widget takes itself
    // down a second after it is set, so the line was put back every frame and still blinked
    // now and then. Our element holds what it is given, so it is written once a line.
    //
    // What makes it the game's caption to look at (measured against it, wl1 10 Nov 2026,
    // pixel for pixel): the same field, font, size and shadow in the movie; the speaker in
    // the game's colours on a row of its own; and the game's own y -- the widget is still
    // there, hidden (Caption false), and is asked to lay out the same words, SetSubtitles
    // then GetPos on its clip, which it answers at once, and our 'sub' is put where it
    // would have gone. ClearSubtitles after, so nothing is waiting in it to be shown.
    //
    // The player's subtitle settings are honoured as the game honours them: subtitles off
    // shows nothing at all; the speaker's name only when they have it on; the plate only
    // with the background on. Read only -- setting wh_ui_SubtitlesEnabled permanently
    // ate a player's setting once (README), so nothing here writes a cvar.
    //
    // It is HTML, and it means it: a bare > was measured to vanish, taking the character
    // after it, so both rows are escaped here and nowhere else. above is the speaker row
    // over the text; empty leaves that row undrawn and the text on the first row. Text
    // empty hides the element.
    s += "function " + g + ".Html(text)\n";
    s += "\ttext = string.gsub(text, \"&\", \"&amp;\")\n";
    s += "\ttext = string.gsub(text, \"<\", \"&lt;\")\n";
    s += "\ttext = string.gsub(text, \">\", \"&gt;\")\n";
    s += "\treturn text\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Write(text, above)\n";
    s += "\tabove = above or \"\"\n";
    // Only when the words change, now that nothing else is writing them. The first road put
    // the line back on every frame to fight the dialogue for the field; asking a widget to
    // say what it is already saying, 49 times a second, is at best wasted and at worst a
    // fade that keeps starting over.
    s += "\tlocal key = above .. \"\\n\" .. text\n";
    s += "\tif key == " + g + ".wrote then return end\n";
    s += "\t" + g + ".wrote = key\n";
    s += "\tif UIAction == nil or UIAction.SetVariable == nil or UIAction.ShowElement == nil then\n";
    s += "\t\tif not " + g + ".wroteTold then\n";
    s += "\t\t\t" + g + ".wroteTold = true\n";
    s += "\t\t\t" + g + ".Log(\"UIAction.SetVariable is not there, nothing is captioned\")\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal E = \"" + std::string(kCaptionElement) + "\"\n";
    // Nothing to say, or a player who has asked for no subtitles: the element goes down.
    // Both are told apart in the log once, since a caption that never appears is the
    // first thing a tester reports.
    s += "\tif text == \"\" or not " + g + ".SubtitlesOn() then\n";
    s += "\t\tif text ~= \"\" and not " + g + ".captionOffTold then\n";
    s += "\t\t\t" + g + ".captionOffTold = true\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE subtitles are off (wh_ui_SubtitlesEnabled), the\" ..\n";
    s += "\t\t\t\t\" caption shows nothing\")\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() UIAction.HideElement(E, 0) end)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // The speaker's row only for a player who has speaker names on, as the game shows
    // its own; Henry's own line in the game's colour for the player.
    s += "\tif not " + g + ".Setting(\"wh_ui_EnableSubtitleSpeakerName\", true) then above = \"\" end\n";
    s += "\tlocal isPlayer = above ~= \"\" and above == " + g + ".playerName\n";
    s += "\tlocal html, over = " + g + ".Html(text), " + g + ".Html(above)\n";
    // Where the game would put it: its own widget, hidden, lays the same words out and
    // its clip is read back. GetPos answers at once (the layout is synchronous: measured
    // 10 Nov 2026), and ClearSubtitles leaves nothing in the field for a Caption(true)
    // on the way out to show. Failing a reading, the game's own rule for a caption outside
    // a dialogue, -120 less the text's height, from our fields' own measure.
    s += "\tlocal y = nil\n";
    s += "\tpcall(function()\n";
    s += "\t\tUIAction.CallFunction(\"hud\", 0, \"SetSubtitles\", html, over, isPlayer)\n";
    s += "\t\tlocal p = UIAction.GetPos(\"hud\", 0, \"Subtitles\")\n";
    s += "\t\tif type(p) == \"table\" and type(p.y) == \"number\" then y = p.y end\n";
    s += "\t\tUIAction.CallFunction(\"hud\", 0, \"ClearSubtitles\")\n";
    s += "\tend)\n";
    // The words, then the rows: the text one line pitch below the name's measured height
    // when there is a name (the name wraps as the game's speaker row does), else first.
    s += "\tpcall(function()\n";
    s += "\t\tUIAction.SetVariable(E, 0, \"name\", over)\n";
    s += "\t\tUIAction.SetVariable(E, 0, \"html\", html)\n";
    s += "\t\tUIAction.SetVariable(E, 0, \"nameColor\", isPlayer and " +
         std::string(kCaptionPlayerColor) + " or " + std::string(kCaptionNameColor) + ")\n";
    s += "\t\tlocal rowY = 0\n";
    s += "\t\tif over ~= \"\" then\n";
    s += "\t\t\trowY = (tonumber(UIAction.GetVariable(E, 0, \"nameHeight\")) or 33) + " +
         std::string(kCaptionRowGap) + "\n";
    s += "\t\tend\n";
    s += "\t\tUIAction.SetVariable(E, 0, \"textY\", rowY)\n";
    s += "\t\tif y == nil then\n";
    s += "\t\t\ty = -120 - rowY - (tonumber(UIAction.GetVariable(E, 0, \"textHeight\")) or 33)\n";
    s += "\t\t\tif not " + g + ".captionPosTold then\n";
    s += "\t\t\t\t" + g + ".captionPosTold = true\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE the game's caption position could not be read,\" ..\n";
    s += "\t\t\t\t\t\" ours goes by its text height\")\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tUIAction.SetVariable(E, 0, \"subY\", y)\n";
    s += "\t\tUIAction.SetVariable(E, 0, \"plateVisible\", " + g + ".Setting(\"wh_ui_EnableSubtitleBg\", false))\n";
    s += "\t\tUIAction.ShowElement(E, 0)\n";
    s += "\tend)\n";
    s += "\tif not " + g + ".wroteTold then\n";
    s += "\t\t" + g + ".wroteTold = true\n";
    s += "\t\t" + g + ".Log(\"BRIDGE caption in \" .. E .. \" at y=\" .. string.format(\"%.1f\", y or 0))\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The player's subtitle settings, read and never written. A cvar the engine does not
    // answer for reads as the default given, so an odd build shows the caption rather than
    // hiding it.
    s += "function " + g + ".Setting(name, default)\n";
    s += "\tlocal ok, v = pcall(System.GetCVar, name)\n";
    s += "\tv = ok and tonumber(v) or nil\n";
    s += "\tif v == nil then return default end\n";
    s += "\treturn v ~= 0\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SubtitlesOn()\n";
    s += "\treturn " + g + ".Setting(\"wh_ui_SubtitlesEnabled\", true)\n";
    s += "end\n";
    s += "\n";
    // The game's own widget told the player's settings as a conversation opens. The first
    // road forced its background and speaker row on, for the plate and the gold row our
    // words rode in; now the widget is only our measure of where a line would go (Write),
    // and a measure taken with the speaker row forced on for a player who has it off is a
    // line high. So the settings go back to the player's, which is also what undoes a
    // session of the old build in the same run.
    s += "function " + g + ".Plate()\n";
    s += "\tif UIAction == nil or UIAction.CallFunction == nil then return end\n";
    s += "\tlocal ids = " + g + ".hudIds\n";
    s += "\tlocal bg = " + g + ".Setting(\"wh_ui_EnableSubtitleBg\", false)\n";
    s += "\tlocal names = " + g + ".Setting(\"wh_ui_EnableSubtitleSpeakerName\", true)\n";
    s += "\tfor i = 1, #ids do\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tUIAction.CallFunction(\"hud\", ids[i], \"SetSubtitleBgEnable\", bg)\n";
    s += "\t\tend)\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tUIAction.CallFunction(\"hud\", ids[i], \"SetSubtitleSpeakerNameEnable\",\n";
    s += "\t\t\t\tnames)\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Show(text, seconds)\n";
    s += "\tif " + g + ".mode == \"info\" then\n";
    s += "\t\tlocal ok, err = pcall(function()\n";
    s += "\t\t\tGame.SendInfoText(" + g + ".HudWords(text), true, nil, seconds)\n";
    s += "\t\tend)\n";
    s += "\t\tif not ok then " + g + ".Log(\"  SendInfoText raised \" .. tostring(err)) end\n";
    s += "\t\treturn ok\n";
    s += "\tend\n";
    // The caption road stops here: the words are handed to our element, which holds them
    // until the next line, and nothing is drawn, since a line that is captioned does not
    // want a second copy of itself over the top in another face.
    s += "\tif " + g + ".mode == \"caption\" then\n";
    s += "\t\t" + g + ".LineShow(text, " + g + ".above)\n";
    // No frame timer unless a probe has asked for the line to be put back (captionEvery):
    // one write holds until the next line, so there is nothing for a pump to do between.
    s += "\t\tif " + g + ".captionEvery > 0 and not " + g + ".painting then\n";
    s += "\t\t\t" + g + ".painting = true\n";
    s += "\t\t\t" + g + ".Paint()\n";
    s += "\t\tend\n";
    s += "\t\treturn true\n";
    s += "\tend\n";
    s += "\t" + g + ".Font()\n";
    s += "\t" + g + ".shown = text\n";
    s += "\t" + g + ".shownX, " + g + ".shownY = " + g + ".Where(text)\n";
    s += "\tif not " + g + ".painting then\n";
    s += "\t\t" + g + ".painting = true\n";
    s += "\t\t" + g + ".Paint()\n";
    s += "\tend\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    // A reply arrives as it is written now: every hundred milliseconds or so the app sends
    // the text so far as a turn of its own, flagged @more, and the last turn is the whole
    // reply unflagged. A flagged turn replaces the line on screen with the longer one and
    // holds nothing, since nothing has been taken away; while one is expected the line is
    // looked for again on a fast timer of its own, because the pump's 400ms would show the
    // words in lumps. Only the unflagged turn holds the line for reading and hands the turn
    // to the player.
    // bare is for a line of the mod's own (AppDown): shown without the other party's name
    // in front, since they did not say it.
    // A line has been put on the screen. The app speaks it: henry for him, npc for
    // whoever the conversation is open with, male or female where the graph knows.
    // The actors' own clones stay unused until their rights are cleared.
    // From a dialogue of the game's own (the voiced rows), the frame cap a conversation
    // gets at Begin is taken here instead, for the engine's sake (VoicedFrames).
    // Outside a session (the game's own Talk on a holder, a receiver, a helper) the
    // third argument is the speaker's entity name, which is where the mouth goes; the
    // lines of one row arrive together (Henry's, then theirs) and the app speaks them in
    // turn, so they queue, each armed as the one before it stops (notes.md 13 Oct 2026).
    // The soul rides on the marker (`soul=<name>` before the words; gamelog.cpp strips it
    // and the line's key is of the words alone) so the app can borrow the mouth from *that*
    // actor's clips: before (23 Oct 2026) it took the face of whatever session was last
    // open, and Father Ernest read Christine's letter with the housekeeper's clips on his
    // head, which moved nothing a player could see.
    //
    // A reply the app spoke in pieces as it was written (@lip, LipPiece) is not armed
    // again whole: its pieces' mouths are armed and queued already, and arming the whole
    // would stop the piece being spoken and drop the rest. The marker is still written,
    // since the app matches it to the pieces it spoke (main.cpp).
    // Baked native .ogg voice manifest (Localization/moonshine_baked_voice.txt, one
    // StringName per line): when a Skald line has a baked .ogg in Localization/English.pak,
    // KCD2 plays it natively so Voice() suppresses BRIDGE voice to prevent double audio in Tier 2.
    s += g + ".bakedVoice = {}\n";
    s += g + ".bakedVoiceDur = {}\n";
    s += g + ".bakedVoiceEnv = {}\n";
    s += g + ".bakedVoiceLoaded = false\n";
    s += "function " + g + ".IsBakedVoice(key)\n";
    s += "\tif key == nil or key == \"\" then return false end\n";
    s += "\tif not " + g + ".bakedVoiceLoaded then\n";
    s += "\t\t" + g + ".bakedVoiceLoaded = true\n";
    s += "\t\tlocal loaded = 0\n";
    s += "\t\tif rawget(_G, \"MoonshineBakedVoice\") == nil and Script ~= nil and Script.LoadScript ~= nil then\n";
    s += "\t\t\tpcall(function() Script.LoadScript(\"Scripts/mods/moonshine_baked_voice.lua\") end)\n";
    s += "\t\tend\n";
    s += "\t\tlocal tbl = rawget(_G, \"MoonshineBakedVoice\")\n";
    s += "\t\tif type(tbl) == \"table\" then\n";
    s += "\t\t\tfor k, v in pairs(tbl) do\n";
    s += "\t\t\t\t" + g + ".bakedVoice[k] = true\n";
    s += "\t\t\t\tif type(v) == \"table\" then\n";
    s += "\t\t\t\t\tif tonumber(v[1]) ~= nil then " + g + ".bakedVoiceDur[k] = tonumber(v[1]) end\n";
    s += "\t\t\t\t\tif type(v[2]) == \"string\" and v[2] ~= \"\" then " + g + ".bakedVoiceEnv[k] = v[2] end\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tloaded = loaded + 1\n";
    s += "\t\t\tend\n";
    s += "\t\telseif System ~= nil and System.LoadTextFile ~= nil then\n";
    s += "\t\t\tlocal ok, txt = pcall(function() return System.LoadTextFile(\"Localization/moonshine_baked_voice.txt\") end)\n";
    s += "\t\t\tif ok and type(txt) == \"string\" and txt ~= \"\" then\n";
    s += "\t\t\t\tfor line in string.gmatch(txt, \"[^\\r\\n]+\") do\n";
    s += "\t\t\t\t\tlocal k, dur, env = string.match(line, \"^([^%s]+)%s+([%d%.]+)%s*(.*)\")\n";
    s += "\t\t\t\t\tif k ~= nil then\n";
    s += "\t\t\t\t\t\t" + g + ".bakedVoice[k] = true\n";
    s += "\t\t\t\t\t\t" + g + ".bakedVoiceDur[k] = tonumber(dur)\n";
    s += "\t\t\t\t\t\tif env ~= nil and env ~= \"\" then " + g + ".bakedVoiceEnv[k] = env end\n";
    s += "\t\t\t\t\t\tloaded = loaded + 1\n";
    s += "\t\t\t\t\telseif line ~= \"\" then\n";
    s += "\t\t\t\t\t\t" + g + ".bakedVoice[line] = true\n";
    s += "\t\t\t\t\t\tloaded = loaded + 1\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"BRIDGE baked voice manifest loaded \" .. tostring(loaded) .. \" lines\")\n";
    s += "\tend\n";
    s += "\treturn " + g + ".bakedVoice[key] == true\n";
    s += "end\n";
    s += "\n";
    s += g + ".bakedLipMale = {\n";
    s += "\t{ clip = \"tmck_holk_henry_co_mas_proti_e_on6x\", sec = 1.70 },\n";
    s += "\t{ clip = \"tmck_rozh_henry_ale_ptal_se_co_lysu\", sec = 1.40 },\n";
    s += "\t{ clip = \"tmck_dial_henry_tak_co_jak_se__ullp\", sec = 1.30 },\n";
    s += "\t{ clip = \"tmck_zada_henry_cus_nemas_pro__xvh8\", sec = 1.20 },\n";
    s += "}\n";
    s += g + ".bakedLipFemale = {\n";
    s += "\t{ clip = \"aals_obje_lazebnice_ale_bez_ni_xm1g\", sec = 1.50 },\n";
    s += "\t{ clip = \"aals_zaca_hospodska_vsak_si_mi_pxrs\", sec = 1.50 },\n";
    s += "\t{ clip = \"aals_svep_svepomoc__tys_nam_no_9lhk\", sec = 1.40 },\n";
    s += "\t{ clip = \"aals_s_ho_hospodska_ale_ale_al_rxwp\", sec = 1.30 },\n";
    s += "}\n";
    s += g + ".bakedLipShut = \"tmck_dial_henry__jqhp\"\n";
    s += g + ".bakedLipGen = 0\n";
    s += g + ".bakedLipEnt = nil\n";
    s += g + ".bakedLipUntil = nil\n";
    s += "function " + g + ".BakedLipStop(why)\n";
    s += "\t" + g + ".bakedLipGen = " + g + ".bakedLipGen + 1\n";
    s += "\t" + g + ".bakedLipUntil = nil\n";
    s += "\tlocal ent = " + g + ".bakedLipEnt\n";
    s += "\t" + g + ".bakedLipEnt = nil\n";
    s += "\tif ent ~= nil then\n";
    s += "\t\tpcall(function() ent:StartAnimation(0, " + g + ".bakedLipShut, " + g + ".lipLayer, " + g + ".lipRestBlend, 1, false) end)\n";
    s += "\t\tlocal gen = " + g + ".bakedLipGen\n";
    s += "\t\tpcall(function() Script.SetTimer(" + g + ".lipLetGoMillis, function()\n";
    s += "\t\t\tif gen ~= " + g + ".bakedLipGen or " + g + ".bakedLipEnt ~= nil then return end\n";
    s += "\t\t\tpcall(function() ent:StopAnimation(0, " + g + ".lipLayer) end)\n";
    s += "\t\tend) end)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += g + ".bakedVisemes = {\n";
    s += "\tSIL = { \"tmck_dial_henry__jqhp\", \"tmck_fals_henry__kmfd\" },\n";
    s += "\tPBM = { \"vpai_dial_malir_tak_hele_vloup_dzpy\", \"jpres_mila_majitelka_akorat_mis_izkv\" },\n";
    s += "\tFV  = { \"jbea_over_strazny_z_kdyby_neby_1abd\", \"jelm_hyne_zajaty_hy_kde_ses_tu_fkg8\" },\n";
    s += "\tTH  = { \"bbor_zaty_opat_zaty_je_potreba_jae3\", \"tmck_dial_henry_mnich_rikal_ze_kx9k\" },\n";
    s += "\tTD  = { \"m29_jan__laszlo_fa_pockej_jin_rxqj\", \"jcom_ques_quest_tip_slysel_sem_zlbj\" },\n";
    s += "\tSH  = { \"cduk_dami_kovarovic_radsi_bych_1s7t\", \"icha_tria_gerhart_nebo_jsou_ty_zmxr\" },\n";
    s += "\tKG  = { \"bcas_poly_dlc3_jesek_meli_jsme_h3ci\", \"jstra_hejt_hejtman_f_vyhrali_js_fjak\" },\n";
    s += "\tR   = { \"dcol_bals_jan_balsa_dobre_jind_v0dz\", \"tmck_anim_henry_hahaha_6mav\" },\n";
    s += "\tW   = { \"jhig1_hrac_erik_smrt_ti_kraci_v_v72j\", \"mgla_s_fr_hejtman_f_jasny_hlwl\" },\n";
    s += "\tIY  = { \"ldal_hrac_ptacek_vykaslat_se_n_9pes\", \"m31_bark_npc_dokon_a_tak_pekn_ecwq\" },\n";
    s += "\tEH  = { \"dcol_hynk_hynkova_s_hej_kam_si_d4ls\", \"tmck_vask_henry_chci_si_zkusit_tc8d\" },\n";
    s += "\tAA  = { \"jhig1_hrac_erik_ja_chci_neco_ji_ehqk\", \"jric_lore_brabant_byli_jsme_na_a8zv\" },\n";
    s += "\tOH  = { \"tmck_reak_henry_kdo_tu_mohl_by_woc9\", \"m29_bark_npc_dokon_uch_sakra__wqkr\" },\n";
    s += "\tUW  = { \"jhig1_erik_erik_zasa_ty_zizka_i_tcpu\", \"dcol_jind_jan_balsa_jak_myslis_qtjs\" },\n";
    s += "\tAX  = { \"dbro_tria_velitel_d_byl_pekne__czp7\", \"tmck_tobi_henry_jdem_se_rvat_iwxh\" },\n";
    s += "}\n";
    s += g + ".lipProbe = false\n";
    s += g + ".lipProbeJaw = { \"FA_POSE_C_jawDrop\", \"FA_POSE_C_lipPart\", \"FA_POSE_C_mouthStretch\" }\n";
    s += g + ".lipProbeRound = { \"FA_POSE_C_O\", \"FA_POSE_C_U\", \"FA_POSE_C_funnel\" }\n";
    s += g + ".lipProbeWide = { \"FA_POSE_L_lipStretcher\", \"FA_POSE_R_lipStretcher\", \"FA_POSE_L_cornerPull\", \"FA_POSE_R_cornerPull\" }\n";
    s += "function " + g + ".LipProbeMeasure(ent)\n";
    s += "\tif ent == nil or ent.GetBonePos == nil then return -1, -1, -1 end\n";
    s += "\tlocal ok, jv, rv, wv = pcall(function()\n";
    s += "\t\tlocal root = ent:GetBonePos(\"root\") or (ent.GetWorldPos ~= nil and ent:GetWorldPos() or nil)\n";
    s += "\t\tif root == nil then return -1, -1, -1 end\n";
    s += "\t\tlocal function sumPoses(list)\n";
    s += "\t\t\tlocal s, n = 0, 0\n";
    s += "\t\t\tfor i = 1, #list do\n";
    s += "\t\t\t\tlocal bp = ent:GetBonePos(list[i])\n";
    s += "\t\t\t\tif bp ~= nil then\n";
    s += "\t\t\t\t\tlocal dx, dy, dz = bp.x - root.x, bp.y - root.y, bp.z - root.z\n";
    s += "\t\t\t\t\ts = s + math.sqrt(dx * dx + dy * dy + dz * dz)\n";
    s += "\t\t\t\t\tn = n + 1\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\t\treturn n > 0 and s or -1\n";
    s += "\t\tend\n";
    s += "\t\treturn sumPoses(" + g + ".lipProbeJaw), sumPoses(" + g + ".lipProbeRound), sumPoses(" + g + ".lipProbeWide)\n";
    s += "\tend)\n";
    s += "\tif ok and type(jv) == \"number\" then return jv, rv, wv end\n";
    s += "\treturn -1, -1, -1\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".BakedLipStart(who, durSec, env, key, world)\n";
    s += "\t" + g + ".BakedLipStop(\"next baked line\")\n";
    s += "\tif durSec == nil or durSec <= 0.2 then return end\n";
    s += "\tlocal ent, isTwin = " + g + ".LipEntity(who)\n";
    s += "\tif ent == nil or ent.StartAnimation == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE baked_lip no entity who=\" .. tostring(who) .. \" key=\" .. tostring(key) .. \" soul=\" .. tostring(" + g + ".voicedSoul))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".bakedLipEnt = ent\n";
    s += "\tlocal gen = " + g + ".bakedLipGen\n";
    s += "\tlocal pool = (who == \"female\") and " + g + ".bakedLipFemale or " + g + ".bakedLipMale\n";
    s += "\t-- Parse pre-baked viseme timeline ('V:0.00:SIL,0.20:PBM,...') or clip plan ('R:0.20,clip:1.40,...')\n";
    s += "\tlocal visemes = nil\n";
    s += "\tlocal plan = nil\n";
    s += "\tif env ~= nil and string.sub(env, 1, 2) == \"V:\" then\n";
    s += "\t\tvisemes = {}\n";
    s += "\t\tfor item in string.gmatch(string.sub(env, 3), \"[^,]+\") do\n";
    s += "\t\t\tlocal ts, sh = string.match(item, \"^([%d%.]+):([A-Z]+)$\")\n";
    s += "\t\t\tlocal tv = tonumber(ts)\n";
    s += "\t\t\tif tv ~= nil and sh ~= nil then visemes[#visemes + 1] = { at = tv, shape = sh } end\n";
    s += "\t\tend\n";
    s += "\t\tif #visemes == 0 then visemes = nil end\n";
    s += "\telseif env ~= nil and string.find(env, \":\", 1, true) ~= nil then\n";
    s += "\t\tplan = {}\n";
    s += "\t\tlocal acc = 0\n";
    s += "\t\tfor item in string.gmatch(env, \"[^,]+\") do\n";
    s += "\t\t\tlocal cl, ds = string.match(item, \"^([^:]+):([%d%.]+)$\")\n";
    s += "\t\t\tlocal d = tonumber(ds)\n";
    s += "\t\t\tif cl ~= nil and d ~= nil and d > 0 then\n";
    s += "\t\t\t\tplan[#plan + 1] = { t0 = acc, t1 = acc + d, clip = cl }\n";
    s += "\t\t\t\tacc = acc + d\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif #plan == 0 then plan = nil end\n";
    s += "\tend\n";
    s += "\tlocal t0 = " + g + ".Now()\n";
    s += "\t" + g + ".bakedLipUntil = t0 + durSec\n";
    s += "\tlocal idx = 1\n";
    s += "\tlocal state = \"none\"\n";
    s += "\tlocal lastClip = " + g + ".bakedLipShut\n";
    s += "\tlocal clipEndAt = 0\n";
    s += "\tlocal planIdx = 0\n";
    s += "\tlocal visIdx = 1\n";
    s += "\tlocal curShape = nil\n";
    s += "\tlocal clipFailLogged = false\n";
    s += "\tlocal holdAt = nil\n";
    s += "\tlocal holdLeft = 0\n";
    s += "\tlocal probeKey = tostring(key or \"unknown\")\n";
    s += "\tlocal probeBuf = {}\n";
    s += "\tlocal function entNameOf(e)\n";
    s += "\t\tlocal okN, nm = pcall(function() return EntityUtils.GetName(e) end)\n";
    s += "\t\treturn (okN and nm ~= nil) and tostring(nm) or tostring(who)\n";
    s += "\tend\n";
    s += "\tlocal function flushProbe()\n";
    s += "\t\tif #probeBuf == 0 then return end\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE lipprobe key=%s who=%s ent=%s twin=%s dur=%.2f samples=%s\",\n";
    s += "\t\t\tprobeKey, tostring(who), entNameOf(ent), tostring(isTwin), durSec, table.concat(probeBuf, \",\")))\n";
    s += "\t\tprobeBuf = {}\n";
    s += "\tend\n";
    s += "\tlocal function alive()\n";
    s += "\t\tif gen ~= " + g + ".bakedLipGen or " + g + ".active then return false end\n";
    s += "\t\tif world == true then return not " + g + ".InDialog() end\n";
    s += "\t\treturn " + g + ".talkCaption == true\n";
    s += "\tend\n";
    s += "\tlocal function sample()\n";
    s += "\t\tif not alive() then\n";
    s += "\t\t\tflushProbe()\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tlocal elapsed = " + g + ".Now() - t0\n";
    s += "\t\tif elapsed >= durSec then\n";
    s += "\t\t\tflushProbe()\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tlocal jv, rv, wv = " + g + ".LipProbeMeasure(ent)\n";
    s += "\t\tprobeBuf[#probeBuf + 1] = string.format(\"%.2f:%.3f/%.3f/%.3f\", elapsed, jv, rv, wv)\n";
    s += "\t\tif #probeBuf >= 24 then flushProbe() end\n";
    s += "\t\tpcall(function() Script.SetTimer(33, sample) end)\n";
    s += "\tend\n";
    s += "\tif " + g + ".lipProbe or world ~= true then\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE baked_lip start key=%s who=%s ent=%s twin=%s dur=%.2f vis=%d\",\n";
    s += "\t\t\tprobeKey, tostring(who), entNameOf(ent), tostring(isTwin), durSec, visemes ~= nil and #visemes or 0))\n";
    s += "\tend\n";
    s += "\tif " + g + ".lipProbe then pcall(function() Script.SetTimer(33, sample) end) end\n";
    s += "\tif world ~= true and who ~= \"henry\" and durSec >= 1.5 then\n";
    s += "\t\tpcall(function() Script.SetTimer(1200, function()\n";
    s += "\t\t\tif not alive() or curShape == \"SIL\" or curShape == nil then return end\n";
    s += "\t\t\tlocal jv, rv, wv = " + g + ".LipProbeMeasure(ent)\n";
    s += "\t\t\tif jv == 0 and rv == 0 and wv == 0 then\n";
    s += "\t\t\t\t" + g + ".Log(string.format(\"BRIDGE baked_lip zero_motion key=%s shape=%s ent=%s twin=%s dur=%.2f\",\n";
    s += "\t\t\t\t\tprobeKey, tostring(curShape), entNameOf(ent), tostring(isTwin), durSec))\n";
    s += "\t\t\tend\n";
    s += "\t\tend) end)\n";
    s += "\tend\n";
    s += "\tlocal function tick()\n";
    s += "\t\tif not alive() then\n";
    s += "\t\t\tflushProbe()\n";
    s += "\t\t\tif world == true and gen == " + g + ".bakedLipGen and " + g + ".InDialog() then\n";
    s += "\t\t\t\t" + g + ".BakedLipStop(\"dialog started\")\n";
    s += "\t\t\tend\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\t-- Re-check LipEntity in case DialogTwin_<name> spawned a frame after Voice() fired\n";
    s += "\t\tlocal curEnt, curTwin = " + g + ".LipEntity(who)\n";
    s += "\t\tif curEnt ~= nil and curEnt ~= ent and curEnt.StartAnimation ~= nil then\n";
    s += "\t\t\tflushProbe()\n";
    s += "\t\t\tlocal twinJustSpawned = (not isTwin) and curTwin\n";
    s += "\t\t\tent = curEnt; isTwin = curTwin; " + g + ".bakedLipEnt = ent; state = \"none\"; lastClip = nil; planIdx = 0; curShape = nil\n";
    s += "\t\t\tif twinJustSpawned then\n";
    s += "\t\t\t\tt0 = " + g + ".Now()\n";
    s += "\t\t\t\tvisIdx = 1\n";
    s += "\t\t\t\t" + g + ".bakedLipUntil = t0 + durSec\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tlocal now = " + g + ".Now()\n";
    s += "\t\tlocal elapsed = now - t0\n";
    s += "\t\tif elapsed >= durSec then\n";
    s += "\t\t\tflushProbe()\n";
    s += "\t\t\t" + g + ".BakedLipStop(\"baked line ended\")\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tif visemes ~= nil then\n";
    s += "\t\t\tlocal tLead = elapsed + 0.06\n";
    s += "\t\t\tlocal pick, gap = nil, 0.10\n";
    s += "\t\t\twhile visIdx <= #visemes do\n";
    s += "\t\t\t\tlocal g_i = (visIdx > 1) and (visemes[visIdx].at - visemes[visIdx - 1].at) or 0.12\n";
    s += "\t\t\t\tlocal b = math.max(0.08, math.min(0.16, g_i * 0.75))\n";
    s += "\t\t\t\tif visemes[visIdx].at - b * 0.5 > tLead then break end\n";
    s += "\t\t\t\tpick, gap = visemes[visIdx], b\n";
    s += "\t\t\t\tvisIdx = visIdx + 1\n";
    s += "\t\t\tend\n";
    s += "\t\t\tif pick ~= nil and (pick.shape ~= curShape or pick.shape ~= \"SIL\") then\n";
    s += "\t\t\t\tlocal okV, tookV, clip = false, false, nil\n";
    s += "\t\t\t\t-- Prefer dedicated held-pose viseme clips from moonshine_mouth.pak (mn_vis_*_1..3)\n";
    s += "\t\t\t\t-- so every shape holds full FACS mouth weights and repeats rotate cleanly.\n";
    s += "\t\t\t\tlocal bank = " + g + ".MouthBank()\n";
    s += "\t\t\t\tlocal pose = bank ~= nil and (bank[pick.shape] or bank.AX) or nil\n";
    s += "\t\t\t\tif pose ~= nil and " + g + ".MouthOwn(ent, pose) then\n";
    s += "\t\t\t\t\tpose.turn = (pose.turn or 0) % #pose.clips + 1\n";
    s += "\t\t\t\t\tclip = pose.clips[pose.turn]\n";
    s += "\t\t\t\t\tif clip == lastClip and #pose.clips > 1 then\n";
    s += "\t\t\t\t\t\tpose.turn = pose.turn % #pose.clips + 1\n";
    s += "\t\t\t\t\t\tclip = pose.clips[pose.turn]\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\t\tokV, tookV = pcall(function() return ent:StartAnimation(0, clip, " + g + ".lipLayer, gap, 1.0, false) end)\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tif not (okV and tookV == true) then\n";
    s += "\t\t\t\t\tlocal pair = " + g + ".bakedVisemes[pick.shape] or " + g + ".bakedVisemes.AX\n";
    s += "\t\t\t\t\tif pair ~= nil then\n";
    s += "\t\t\t\t\t\tclip = (pair[1] ~= lastClip) and pair[1] or pair[2]\n";
    s += "\t\t\t\t\t\tif clip ~= nil and clip ~= lastClip then\n";
    s += "\t\t\t\t\t\t\tokV, tookV = pcall(function() return ent:StartAnimation(0, clip, " + g + ".lipLayer, gap, 0.70, false) end)\n";
    s += "\t\t\t\t\t\t\tif not (okV and tookV == true) and pair[2] ~= nil and pair[2] ~= clip and pair[2] ~= lastClip then\n";
    s += "\t\t\t\t\t\t\t\tclip = pair[2]\n";
    s += "\t\t\t\t\t\t\t\tokV, tookV = pcall(function() return ent:StartAnimation(0, clip, " + g + ".lipLayer, gap, 0.70, false) end)\n";
    s += "\t\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tif okV and tookV == true then\n";
    s += "\t\t\t\t\tcurShape = pick.shape\n";
    s += "\t\t\t\t\tlastClip = clip\n";
    s += "\t\t\t\telseif clip ~= nil and not clipFailLogged then\n";
    s += "\t\t\t\t\tclipFailLogged = true\n";
    s += "\t\t\t\t\t" + g + ".Log(string.format(\"BRIDGE baked_lip clip_fail key=%s t=%.2f ent=%s twin=%s clip=%s took=false\",\n";
    s += "\t\t\t\t\t\tprobeKey, elapsed, entNameOf(ent), tostring(isTwin), tostring(clip)))\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\t\tpcall(function() Script.SetTimer(45, tick) end)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tif plan ~= nil then\n";
    s += "\t\t\tlocal segI = #plan\n";
    s += "\t\t\tfor i = 1, #plan do\n";
    s += "\t\t\t\tif elapsed < plan[i].t1 then segI = i; break end\n";
    s += "\t\t\tend\n";
    s += "\t\t\tif segI ~= planIdx then\n";
    s += "\t\t\t\tplanIdx = segI\n";
    s += "\t\t\t\tlocal cl = plan[segI].clip\n";
    s += "\t\t\t\tif cl == \"R\" then\n";
    s += "\t\t\t\t\tif lastClip ~= " + g + ".bakedLipShut then\n";
    s += "\t\t\t\t\t\tlocal okS, tookS = pcall(function() return ent:StartAnimation(0, " + g + ".bakedLipShut, " + g + ".lipLayer, " + g + ".lipRestBlend, 1, false) end)\n";
    s += "\t\t\t\t\t\tif " + g + ".lipProbe then\n";
    s += "\t\t\t\t\t\t\t" + g + ".Log(string.format(\"BRIDGE lipprobe_clip key=%s t=%.2f ent=%s twin=%s clip=%s took=%s\",\n";
    s += "\t\t\t\t\t\t\t\tprobeKey, elapsed, entNameOf(ent), tostring(isTwin), " + g + ".bakedLipShut, tostring(okS and tookS == true)))\n";
    s += "\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\t\tlastClip = " + g + ".bakedLipShut\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\telse\n";
    s += "\t\t\t\t\tlocal okA, took = pcall(function() return ent:StartAnimation(0, cl, " + g + ".lipLayer, " + g + ".lipBlend, 1.0, false) end)\n";
    s += "\t\t\t\t\tif " + g + ".lipProbe then\n";
    s += "\t\t\t\t\t\t" + g + ".Log(string.format(\"BRIDGE lipprobe_clip key=%s t=%.2f ent=%s twin=%s clip=%s took=%s\",\n";
    s += "\t\t\t\t\t\t\tprobeKey, elapsed, entNameOf(ent), tostring(isTwin), cl, tostring(okA and took == true)))\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\t\tlastClip = cl\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\t\tpcall(function() Script.SetTimer(50, tick) end)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tlocal speaking = true\n";
    s += "\t\tif env ~= nil and #env > 0 then\n";
    s += "\t\t\tlocal bi = math.floor(elapsed / 0.25) + 1\n";
    s += "\t\t\tif bi <= #env then\n";
    s += "\t\t\t\tlocal cur = string.sub(env, bi, bi)\n";
    s += "\t\t\t\tlocal nxt = (bi < #env) and string.sub(env, bi + 1, bi + 1) or cur\n";
    s += "\t\t\t\tspeaking = (cur == \"1\") or (nxt == \"1\")\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif speaking then\n";
    s += "\t\t\tif state ~= \"talk\" or now >= clipEndAt then\n";
    s += "\t\t\t\tlocal entry = pool[idx]\n";
    s += "\t\t\t\tidx = (idx % #pool) + 1\n";
    s += "\t\t\t\tif entry.clip == lastClip then\n";
    s += "\t\t\t\t\tentry = pool[idx]\n";
    s += "\t\t\t\t\tidx = (idx % #pool) + 1\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tlocal okA, took = pcall(function() return ent:StartAnimation(0, entry.clip, " + g + ".lipLayer, " + g + ".lipBlend, 1.0, false) end)\n";
    s += "\t\t\t\tif " + g + ".lipProbe then\n";
    s += "\t\t\t\t\t" + g + ".Log(string.format(\"BRIDGE lipprobe_clip key=%s t=%.2f ent=%s twin=%s clip=%s took=%s\",\n";
    s += "\t\t\t\t\t\tprobeKey, elapsed, entNameOf(ent), tostring(isTwin), entry.clip, tostring(okA and took == true)))\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tlastClip = entry.clip\n";
    s += "\t\t\t\tstate = \"talk\"\n";
    s += "\t\t\t\tclipEndAt = now + math.max(0.5, entry.sec - 0.10)\n";
    s += "\t\t\tend\n";
    s += "\t\telse\n";
    s += "\t\t\tif state ~= \"shut\" then\n";
    s += "\t\t\t\tlocal okS, tookS = pcall(function() return ent:StartAnimation(0, " + g + ".bakedLipShut, " + g + ".lipLayer, " + g + ".lipRestBlend, 1, false) end)\n";
    s += "\t\t\t\tif " + g + ".lipProbe then\n";
    s += "\t\t\t\t\t" + g + ".Log(string.format(\"BRIDGE lipprobe_clip key=%s t=%.2f ent=%s twin=%s clip=%s took=%s\",\n";
    s += "\t\t\t\t\t\tprobeKey, elapsed, entNameOf(ent), tostring(isTwin), " + g + ".bakedLipShut, tostring(okS and tookS == true)))\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\tlastClip = " + g + ".bakedLipShut\n";
    s += "\t\t\t\tstate = \"shut\"\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Script.SetTimer(150, tick) end)\n";
    s += "\tend\n";
    s += "\ttick()\n";
    s += "end\n";
    s += "\n";
    s += g + ".bakedLineQueue = {}\n";
    s += g + ".bakedLineGen = 0\n";
    s += g + ".bakedLineAt = -10\n";
    s += g + ".bakedShowing = false\n";
    s += g + ".bakedWatchGen = 0\n";
    s += g + ".bakedTalkIn = false\n";
    s += "function " + g + ".BakedCaptionWatch()\n";
    s += "\t" + g + ".bakedWatchGen = " + g + ".bakedWatchGen + 1\n";
    s += "\tlocal gen = " + g + ".bakedWatchGen\n";
    s += "\tlocal startedAt = " + g + ".Now()\n";
    s += "\tlocal function tick()\n";
    s += "\t\tif gen ~= " + g + ".bakedWatchGen or " + g + ".active or not " + g + ".talkCaption then return end\n";
    s += "\t\tif " + g + ".InDialog() then\n";
    s += "\t\t\t" + g + ".bakedTalkIn = true\n";
    s += "\t\t\tif " + g + ".bakedShowing then pcall(" + g + ".Caption, false) end\n";
    s += "\t\telseif " + g + ".bakedTalkIn or (" + g + ".Now() - startedAt) > 2.5 then\n";
    s += "\t\t\t" + g + ".bakedLineQueue = {}\n";
    s += "\t\t\t" + g + ".bakedShowing = false\n";
    s += "\t\t\t" + g + ".bakedLineGen = " + g + ".bakedLineGen + 1\n";
    s += "\t\t\t" + g + ".bakedTalkIn = false\n";
    s += "\t\t\tpcall(" + g + ".BakedLipStop, \"baked talk over\")\n";
    s += "\t\t\tpcall(" + g + ".TalkCaptionDown, \"baked talk over\")\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Script.SetTimer(250, tick) end)\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(250, tick) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".BakedCaptionNext(gen, immediate)\n";
    s += "\tif gen ~= " + g + ".bakedLineGen then return end\n";
    s += "\tif " + g + ".active or not " + g + ".talkCaption then\n";
    s += "\t\t" + g + ".bakedShowing = false\n";
    s += "\t\tpcall(" + g + ".BakedLipStop, \"baked queue stopped\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal nxt = " + g + ".bakedLineQueue[1]\n";
    s += "\tif nxt ~= nil and not immediate and nxt.afterGap ~= nil and nxt.afterGap > 0 then\n";
    s += "\t\tlocal waitMs = math.floor(nxt.afterGap * 1000)\n";
    s += "\t\tnxt.afterGap = nil\n";
    s += "\t\tpcall(function() Script.SetTimer(waitMs, function() " + g + ".BakedCaptionNext(gen) end) end)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tnxt = table.remove(" + g + ".bakedLineQueue, 1)\n";
    s += "\tif nxt == nil then\n";
    s += "\t\tlocal rem = (" + g + ".bakedLipUntil ~= nil) and (" + g + ".bakedLipUntil - " + g + ".Now()) or 0\n";
    s += "\t\tif rem > 0.1 and " + g + ".bakedLipEnt ~= nil then\n";
    s += "\t\t\tpcall(function() Script.SetTimer(math.floor(rem * 1000) + 50, function() " + g + ".BakedCaptionNext(gen) end) end)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".bakedShowing = false\n";
    s += "\t\tpcall(" + g + ".BakedLipStop, \"baked queue empty\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".bakedShowing = true\n";
    s += "\tif nxt.soul ~= nil and nxt.soul ~= \"\" then " + g + ".voicedSoul = nxt.soul end\n";
    s += "\tlocal exactDur = (nxt.key ~= nil) and " + g + ".bakedVoiceDur[nxt.key] or nil\n";
    s += "\tlocal env = (nxt.key ~= nil) and " + g + ".bakedVoiceEnv[nxt.key] or nil\n";
    s += "\tlocal rate = " + g + ".speakRate or 14\n";
    s += "\tlocal durSec = (exactDur ~= nil and exactDur > 0.3) and exactDur or math.max(1.8, #nxt.text / rate + 0.5)\n";
    s += "\tlocal hasText = type(nxt.text) == \"string\" and string.match(nxt.text, \"%S\") ~= nil\n";
    s += "\tif hasText then\n";
    s += "\t\tpcall(" + g + ".Caption, false)\n";
    s += "\t\tpcall(" + g + ".TalkLine, nxt.who, nxt.text)\n";
    s += "\t\tif exactDur ~= nil and exactDur > 0.3 and " + g + ".pages ~= nil and #" + g + ".pages > 1 and " + g + ".pageDur ~= nil and #" + g + ".pageDur == #" + g + ".pages then\n";
    s += "\t\t\tlocal tot = 0\n";
    s += "\t\t\tfor i = 1, #" + g + ".pageDur do tot = tot + (" + g + ".pageDur[i] or 0) end\n";
    s += "\t\t\tif tot > 0 then\n";
    s += "\t\t\t\tlocal scale = exactDur / tot\n";
    s += "\t\t\t\tfor i = 1, #" + g + ".pageDur do " + g + ".pageDur[i] = math.max(0.8, (" + g + ".pageDur[i] or 0) * scale) end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".BakedLipStart, nxt.who, durSec + 0.25, env, nxt.key)\n";
    s += "\tlocal durMs = math.floor(durSec * 1000)\n";
    s += "\tpcall(function() Script.SetTimer(durMs, function() " + g + ".BakedCaptionNext(gen) end) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".BakedWorldLip(who, soul, key, text)\n";
    s += "\tif " + g + ".active or " + g + ".InDialog() then return end\n";
    s += "\tif soul == nil or soul == \"\" or who == \"henry\" then return end\n";
    s += "\tlocal exactDur = (key ~= nil) and " + g + ".bakedVoiceDur[key] or nil\n";
    s += "\tlocal env = (key ~= nil) and " + g + ".bakedVoiceEnv[key] or nil\n";
    s += "\tlocal rate = " + g + ".speakRate or 14\n";
    s += "\tlocal durSec = (exactDur ~= nil and exactDur > 0.3) and exactDur or math.max(1.8, #(text or \"\") / rate + 0.5)\n";
    s += "\t" + g + ".voicedSoul = soul\n";
    s += "\tlocal function go()\n";
    s += "\t\tif " + g + ".active or " + g + ".InDialog() then return end\n";
    s += "\t\t" + g + ".voicedSoul = soul\n";
    s += "\t\tpcall(" + g + ".BakedLipStart, who, durSec + 0.15, env, key, true)\n";
    s += "\tend\n";
    s += "\tif Script ~= nil and Script.SetTimer ~= nil then\n";
    s += "\t\tpcall(function() Script.SetTimer(150, go) end)\n";
    s += "\telse\n";
    s += "\t\tgo()\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".BakedCaptionQueue(who, text, soul, key)\n";
    s += "\tif " + g + ".convMode == \"tier1_voice\" then\n";
    s += "\t\t" + g + ".SetConvMode(\"tier1_menu\", \"tier1 pick\")\n";
    s += "\tend\n";
    s += "\tif " + g + ".active then return end\n";
    s += "\tif not " + g + ".InDialog() and (key == nil or string.find(key, \"_self_\", 1, true) ~= nil or string.find(key, \"_hail\", 1, true) ~= nil or string.find(key, \"_street\", 1, true) ~= nil or string.find(key, \"_stall_\", 1, true) ~= nil or string.find(key, \"_alms_thanks\", 1, true) ~= nil) then\n";
    s += "\t\tif key ~= nil and (string.find(key, \"_hail\", 1, true) ~= nil or string.find(key, \"_stall_\", 1, true) ~= nil or string.find(key, \"_street\", 1, true) ~= nil or string.find(key, \"_alms_thanks\", 1, true) ~= nil) then\n";
    s += "\t\t\tpcall(" + g + ".BakedWorldLip, who, soul, key, text)\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif soul ~= nil and soul ~= \"\" then " + g + ".voicedSoul = soul end\n";
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\t-- Same-ExitScript Henry+NPC pairs arrive within the same frame (<80ms); any later Voice() is a\n";
    s += "\t-- new sequence (e.g. Skillcheck result or fast-skipped line) and must preempt immediately.\n";
    s += "\tif now - (" + g + ".bakedLineAt or -10) > 0.08 then\n";
    s += "\t\t" + g + ".bakedLineQueue = {}\n";
    s += "\t\t" + g + ".bakedShowing = false\n";
    s += "\t\t" + g + ".bakedLineGen = " + g + ".bakedLineGen + 1\n";
    s += "\t\t" + g + ".bakedTalkIn = false\n";
    s += "\tend\n";
    s += "\t" + g + ".bakedLineAt = now\n";
    s += "\tif string.match(text, \"%S\") ~= nil then\n";
    s += "\t\tpcall(" + g + ".TalkCaption, true)\n";
    s += "\tend\n";
    s += "\tlocal afterGap = " + g + ".bakedShowing and 0.35 or nil\n";
    s += "\t" + g + ".bakedLineQueue[#" + g + ".bakedLineQueue + 1] = { who = who, text = text, soul = soul, key = key, afterGap = afterGap }\n";
    s += "\tif not " + g + ".bakedShowing then\n";
    s += "\t\tpcall(" + g + ".BakedCaptionWatch)\n";
    s += "\t\t" + g + ".BakedCaptionNext(" + g + ".bakedLineGen)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Dynamic live Tier 2 speech (LLM turns and live Henry lines — never baked).
    s += "function " + g + ".VoiceLive(who, text, pieced)\n";
    s += "\tif text == nil or text == \"\" or text == \"...\" then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE voice \" .. who .. \" \" .. text)\n";
    s += "\tif " + g + ".active then\n";
    s += "\t\tif not pieced then\n";
    s += "\t\t\t" + g + ".lipQueue = {}\n";
    s += "\t\t\tpcall(" + g + ".LipArm, who, text)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Scripted Skald/quest/hail/bubble/aside speech: requires its localization key as arg 1
    // so baked .ogg lines ALWAYS suppress companion-app TTS and route to BakedCaptionQueue.
    s += g + ".vseqVar = \"" + lua_escape(modid + "_vseq") + "\"\n";
    s += "function " + g + ".VoiceSeq(slot)\n";
    s += "\tif Variables ~= nil and Variables.SetGlobal ~= nil then\n";
    s += "\t\tpcall(function() Variables.SetGlobal(" + g + ".vseqVar, slot or 0) end)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Resolves a localization key from the active Localization/<Lang>_xml.pak mounted at
    // Localization/text__moonshine_names.xml. Loaded lazily once per run when g_language is
    // non-English so MoonshineCaption subtitles match KCD2's active language for all 16 languages.
    s += "function " + g + ".LocalizeKey(key, fallback)\n";
    s += "\tif key == nil or key == \"\" then return fallback end\n";
    s += "\tif " + g + ".locLoaded == nil then\n";
    s += "\t\t" + g + ".locLoaded = true\n";
    s += "\t\t" + g + ".locTable = {}\n";
    s += "\t\tlocal lang = \"\"\n";
    s += "\t\tif System ~= nil and System.GetCVar ~= nil then\n";
    s += "\t\t\tpcall(function() lang = string.lower(tostring(System.GetCVar(\"g_language\") or \"\")) end)\n";
    s += "\t\tend\n";
    s += "\t\tif lang ~= \"\" and lang ~= \"english\" and System ~= nil and System.LoadTextFile ~= nil then\n";
    s += "\t\t\tlocal ok, xml = pcall(function() return System.LoadTextFile(\"Localization/text__moonshine_names.xml\") end)\n";
    s += "\t\t\tif ok and type(xml) == \"string\" and #xml > 0 then\n";
    s += "\t\t\t\tlocal n = 0\n";
    s += "\t\t\t\tfor k, v in xml:gmatch(\"<Row><Cell>([^<]+)</Cell><Cell>[^<]*</Cell><Cell>([^<]*)</Cell></Row>\") do\n";
    s += "\t\t\t\t\tif v ~= \"\" then\n";
    s += "\t\t\t\t\t\tv = v:gsub(\"&apos;\", \"'\"):gsub(\"&quot;\", '\"'):gsub(\"&lt;\", \"<\"):gsub(\"&gt;\", \">\"):gsub(\"&amp;\", \"&\")\n";
    s += "\t\t\t\t\t\t" + g + ".locTable[k] = v\n";
    s += "\t\t\t\t\t\tn = n + 1\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE loc loaded \" .. tostring(n) .. \" strings for g_language=\" .. lang)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal hit = " + g + ".locTable and " + g + ".locTable[key]\n";
    s += "\tif hit ~= nil and hit ~= \"\" then return hit end\n";
    s += "\treturn fallback\n";
    s += "end\n\n";

    s += "function " + g + ".VoiceScripted(key, who, text, soul)\n";
    s += "\tif key ~= nil and key ~= \"\" then\n";
    s += "\t\ttext = " + g + ".LocalizeKey(key, text)\n";
    s += "\tend\n";
    s += "\tif (text == nil or text == \"\") and key ~= nil and key ~= \"\" and " + g + ".IsBakedVoice(key) then\n";
    s += "\t\ttext = \" \"\n";
    s += "\tend\n";
    s += "\tif text == nil or text == \"\" or text == \"...\" then return end\n";
    s += "\tif (key ~= nil and " + g + ".IsBakedVoice(key)) or (not " + g + ".active and not " + g + ".appAlive) then\n";
    s += "\t\tpcall(" + g + ".BakedCaptionQueue, who, text, soul, key)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif not " + g + ".active and soul ~= nil and soul ~= \"\" then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE voice \" .. who .. \" soul=\" .. soul .. \" \" .. text)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"BRIDGE voice \" .. who .. \" \" .. text)\n";
    s += "\tend\n";
    s += "\tif " + g + ".active then\n";
    s += "\t\t" + g + ".lipQueue = {}\n";
    s += "\t\tpcall(" + g + ".LipArm, who, text)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".VoicedFrames)\n";
    // A Talk whose end was said and another begun within the frames' four seconds: the
    // new one's end is its own to say.
    s += "\tif " + g + ".talkOverSaid then " + g + ".talkOverSaid = false; " + g + ".talkIn = false end\n";
    s += "\t" + g + ".voicedTalk = true\n";
    s += "\tif soul ~= nil and soul ~= \"\" then " + g + ".voicedSoul = soul end\n";
    // The Talk's caption is ours, in pages, while the app is voicing (TalkCaption).
    s += "\tpcall(" + g + ".TalkCaption)\n";
    // One row's lines come in the same frame; a call a second or more after the last is
    // the next row picked, so whatever the last row still had armed or queued is over.
    s += "\tlocal now = " + g + ".Now()\n";
    s += "\tif now - (" + g + ".voiceAt or -10) > 1.0 and " + g + ".lipKey ~= nil then\n";
    s += "\t\t" + g + ".LipStop(\"next row\")\n";
    s += "\t\t" + g + ".lipKey = nil\n";
    s += "\t\t" + g + ".lipQueue = {}\n";
    s += "\tend\n";
    s += "\t" + g + ".voiceAt = now\n";
    s += "\t" + g + ".LipQueue(who, text)\n";
    s += "end\n";
    s += "\n";
    // Legacy shim retained for harness tests that call Moonshine.Voice(...) directly.
    s += "function " + g + ".Voice(who, text, soul, pieced, key)\n";
    s += "\tif key ~= nil or (not " + g + ".active and not pieced) then\n";
    s += "\t\t" + g + ".VoiceScripted(key, who, text, soul)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".VoiceLive(who, text, pieced)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += g + ".voicedSoul = nil\n";
    s += g + ".voicedTalk = false\n";
    s += g + ".talkIn = false\n";
    s += g + ".talkOverSaid = false\n";
    s += g + ".lipQueue = {}\n";
    s += g + ".lipPieced = false\n";
    // The reply being written was skipped (Skip): the app ends it at what was on the
    // screen, and the turn that finishes it is not a line to speak or to hold the menu for.
    s += g + ".cutShort = false\n";
    // Lips move in a session, or in a voiced Talk of the game's own.
    s += "function " + g + ".LipLive()\n";
    s += "\treturn " + g + ".active or " + g + ".voicedTalk\n";
    s += "end\n";
    s += "\n";
    // A line the app will speak after the one being spoken: armed now when nothing is,
    // else queued, to be armed as the one before it stops (LipNext). The lines of a voiced
    // Talk queue this way, and so do the pieces of a reply spoken as it is written.
    s += "function " + g + ".LipQueue(who, text)\n";
    s += "\tif " + g + ".lipKey == nil then\n";
    s += "\t\tpcall(" + g + ".LipArm, who, text)\n";
    s += "\telse\n";
    s += "\t\tlocal q = " + g + ".lipQueue\n";
    s += "\t\tq[#q + 1] = { who = who, text = text }\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The next queued line, once the one before it has stopped.
    s += "function " + g + ".LipNext()\n";
    s += "\tlocal q = " + g + ".lipQueue\n";
    s += "\tif #q == 0 then return end\n";
    s += "\tlocal nxt = table.remove(q, 1)\n";
    s += "\tpcall(" + g + ".LipArm, nxt.who, nxt.text)\n";
    s += "end\n";
    s += "\n";
    // One piece of the reply being written, which the app's voice is speaking now or will
    // speak after the pieces before it (@lip on the turn that completed it; the app's
    // Session::answer sends each sentence as the model finishes it, and speaks it). The
    // mouth for it is queued behind the piece being spoken, keyed by the piece's own words
    // as the app keys its cues; the menu waits for the last of them (MenuHold), and the
    // caption turns to the page a piece is on as its sound starts (LipApply). Before this
    // the voice waited for the whole reply and spoke it as one line, which on the Windows
    // laptop was fifteen seconds of silence after a line of Henry's (2 Nov 2026).
    s += "function " + g + ".LipPiece(who, text)\n";
    s += "\tif not " + g + ".active or text == nil or text == \"\" then return end\n";
    s += "\t" + g + ".lipPieced = true\n";
    s += "\t" + g + ".LipQueue(who, text)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Say(turn, words, bare)\n";
    s += "\t" + g + ".turn = turn\n";
    s += "\t" + g + ".bare = (bare == true)\n";
    // Directives first, and off the front, so that what reaches the screen is only ever
    // words. A turn that was all directives has still been played: the turn counter has
    // moved on and the pump can look for the next.
    s += "\t" + g + ".more = false\n";
    s += "\t" + g + ".beat = false\n";
    s += "\t" + g + ".optTurn = false\n";
    s += "\twords = " + g + ".Directives(words)\n";
    s += "\tlocal wasStreaming = " + g + ".streaming\n";
    s += "\t" + g + ".streaming = " + g + ".more\n";
    s += "\tif words == \"\" then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE played turn=\" .. turn .. \" -- (directives only)\")\n";
    // A turn of menu options is not the other party finishing: it is answered by the
    // menu, which is already asked for, and not by opening anything.
    s += "\t\tif " + g + ".more then " + g + ".StreamArm()\n";
    s += "\t\telseif " + g + ".optTurn then " + g + ".MenuMaybeDraw()\n";
    s += "\t\telse " + g + ".Heard() end\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // What is new since the last update of the same line, for the log, so a streamed reply
    // reads down the log as it appeared. A turn that does not extend the last is a new line
    // and is logged whole.
    // Into the store once, when the reply is whole: the flagged updates are the same words
    // growing, and the unflagged turn is the one that was said.
    s += "\tif not " + g + ".more then pcall(" + g + ".StateReply, words) end\n";
    s += "\tlocal piece = words\n";
    s += "\tif wasStreaming and " + g + ".words ~= nil and\n";
    s += "\t\t\tstring.sub(words, 1, #" + g + ".words) == " + g + ".words then\n";
    s += "\t\tpiece = string.sub(words, #" + g + ".words + 1)\n";
    s += "\tend\n";
    s += "\t" + g + ".words = words\n";
    s += "\tlocal seconds = " + g + ".Reading(words)\n";
    // In the game's caption the speaker goes where the game puts its own -- the gold
    // row over the words -- and the words stand alone, as every shipped line reads
    // (notes.md 7 Oct 2026: the name in the text row, in the text's colour, was the
    // typing prototype's layout and read as a hack). The drawn and info roads have no
    // such row, so there the name stays in front of the words. Nothing after either
    // way: the leave hint used to ride here and now shows only as the conversation opens.
    s += "\tif " + g + ".mode == \"caption\" then\n";
    s += "\t\t" + g + ".above = " + g + ".Speaker()\n";
    s += "\t\tif not " + g + ".Show(words, seconds) then return end\n";
    s += "\telse\n";
    s += "\t\t" + g + ".above = \"\"\n";
    s += "\t\tif not " + g + ".Show(" + g + ".Named(words), seconds) then return end\n";
    s += "\tend\n";
    // The mouth moves from the first update and is not restarted on each, which would
    // say so in the log twenty times a line; the finished line sets it for its reading.
    // Not once the app's cues have moved a mouth this run (lipsync): the game's own clips
    // play on the voice then, and the jaw stack over them would be two mouths.
    s += "\tif not " + g + ".lipsync and (not " + g + ".more or " + g + ".speakUntil == 0) then " + g + ".Speak(seconds) end\n";
    // Ticks rather than seconds, since the pump is the only clock here and it runs
    // four times a second. No hold at all while more is coming: the next update takes
    // nothing off the screen, so there is nothing to protect from it.
    s += "\tif " + g + ".more then\n";
    s += "\t\t" + g + ".hold = 0\n";
    s += "\telse\n";
    s += "\t\t" + g + ".hold = " + g + ".ticks + math.ceil(seconds / 0.4)\n";
    s += "\tend\n";
    // The marker the writer answers. It says a line reached the screen, which is now
    // the same moment it was decided rather than something to be waited for: the
    // words no longer travel through the dialogue, so there is no request left to go
    // unheard.
    s += "\t" + g + ".playedAt = " + g + ".ticks\n";
    s += "\t" + g + ".Log(\"BRIDGE played turn=\" .. turn .. \" -- \" .. piece ..\n";
    s += "\t\t(" + g + ".more and \" ...\" or (" + g + ".beat and \" (beat)\" or \"\")))\n";
    // The first line's lateness, in the engine's clock, beside the time the pump has
    // been turning for: equal when the ticks ran on time, far apart when they stalled.
    s += "\tif turn == " + g + ".turnAtOpen + 1 then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE first line \" .. string.format(\"%.1f\", " + g + ".Now() - (" + g +
         ".beganAt or 0)) .. \"s after begin, \" .. (" + g + ".ticks - " + g + ".openedAt) .. \" ticks in\")\n";
    s += "\tend\n";
    // The finished line, once. A streamed update is the same words growing, and
    // speaking each of them would queue a reading per piece. A bare line is the
    // mod's own notice, not anyone talking.
    // A reply spoken in pieces as it was written (@lip) has its mouths queued already,
    // and the marker goes out for the app to match against them (Voice).
    // So has one the player skipped while it was being written (cutShort): the app hushed
    // the voice and ends the reply with this turn, and the menu is not to wait on it.
    s += "\tif not " + g + ".more and not " + g + ".bare then\n";
    s += "\t\t" + g + ".VoiceLive(\"npc\", words, " + g + ".lipPieced or " + g + ".cutShort)\n";
    s += "\t\t" + g + ".lipPieced = false\n";
    s += "\t\t" + g + ".cutShort = false\n";
    s += "\tend\n";
    // A beat is not the end of their turn: the next line of theirs follows through the
    // pump once this one has had its reading, and Henry's turn comes after that one.
    s += "\tif " + g + ".more then " + g + ".StreamArm()\n";
    s += "\telseif not " + g + ".beat then " + g + ".Heard() end\n";
    s += "end\n";
    s += "\n";
    // The fast look for the next update of a line being written. Its own timer rather
    // than a faster pump, because everything the pump counts -- holds, the stuck-graph
    // watchdog, a quest's patience -- is in ticks of 400ms and would all have to change.
    // Armed once, re-armed after each look while more is expected, and gone the moment
    // the line finishes or the conversation ends.
    s += "function " + g + ".StreamArm()\n";
    s += "\tif " + g + ".streamArmed then return end\n";
    s += "\t" + g + ".streamArmed = true\n";
    s += "\tpcall(function() Script.SetTimer(" + g + ".streamMillis, " + g + ".StreamTick) end)\n";
    s += "end\n";
    s += "\n";
    // As many updates as have landed since the last look, so a line that grew several
    // times while the game was busy catches up in one go instead of trailing an update
    // behind for the rest of the reply. Bounded, since a runaway writer is not something
    // to keep up with.
    s += "function " + g + ".StreamTick()\n";
    s += "\t" + g + ".streamArmed = false\n";
    s += "\tif not " + g + ".active or not " + g + ".streaming then return end\n";
    s += "\tfor i = 1, 20 do\n";
    s += "\t\tif not " + g + ".streaming then break end\n";
    s += "\t\tlocal words = " + g + ".Fetch(" + g + ".turn + 1, true)\n";
    s += "\t\tif words == nil then break end\n";
    s += "\t\tlocal ok, err = pcall(" + g + ".Say, " + g + ".turn + 1, words)\n";
    s += "\t\tif not ok then " + g + ".Log(\"stream raised \" .. tostring(err)) end\n";
    s += "\tend\n";
    s += "\tif " + g + ".streaming then " + g + ".StreamArm() end\n";
    s += "end\n";
    s += "\n";
    // The other party has finished speaking, so it is Henry's turn: whatever was owed has
    // been paid, an Esc from the last turn no longer applies, and the keyboard can open at
    // once rather than at the next tick.
    s += "function " + g + ".Heard()\n";
    s += "\t" + g + ".heard = true\n";
    s += "\t" + g + ".awaiting = false\n";
    s += "\t" + g + ".typingDismissed = false\n";
    // A turn flagged @end is the last: the app has the errand taken up, and the game's own
    // quests close on the accepting line, so no menu and no keyboard -- the conversation
    // closes once the line has been read and the accept beat has played.
    s += "\tif " + g + ".ending then " + g + ".EndWhenRead() return end\n";
    // The menu is how Henry answers now; the keyboard is still there on F9 for a
    // machine with no options coming, and comes back as the (Say) row later.
    s += "\tif " + g + ".menuOn then " + g + ".Choose() else " + g + ".TypingCheck() end\n";
    s += "end\n";
    s += "\n";
    // Whether the menu's code should wait: the line is voiced and the mouth's cues for the
    // other party's line are still being looked for (LipArm), which is until the stop cue
    // says the audio has ended. The camera cut to Henry two seconds into a six-second
    // line was the first thing seen once the mouth moved (12 Oct 2026). Asked from
    // Choose(), after the round's bookkeeping, so the rows that land during the hold are
    // kept for it rather than cleared by a Choose() that came after them.
    // A reply spoken in pieces (LipPiece) holds while a piece is being looked for or
    // spoken, or any is still queued: the reply's last words are read out after its last
    // turn has landed.
    s += "function " + g + ".MenuHold()\n";
    s += "\tif not " + g + ".voiced or " + g + ".lipWho ~= \"npc\" then return false end\n";
    s += "\tif " + g + ".lipKey == nil and #" + g + ".lipQueue == 0 then return false end\n";
    s += "\tif not " + g + ".menuHeld then\n";
    s += "\t\t" + g + ".menuHeld = true\n";
    s += "\t\t" + g + ".menuHeldAt = " + g + ".ticks\n";
    s += "\t\t" + g + ".Log(\"BRIDGE menu held for the voice\")\n";
    s += "\tend\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    // The hold let go: by the stop cue (LipApply), by a tap of the skip button (Skip), or
    // by the grace below. A conversation
    // that ends under it is cleared by Leave, and a close the app asked for (ending) is
    // EndWhenRead's to pace, not the menu's.
    s += "function " + g + ".MenuRelease(why)\n";
    s += "\tif not " + g + ".menuHeld then return end\n";
    s += "\t" + g + ".menuHeld = false\n";
    s += "\t" + g + ".Log(\"BRIDGE menu released -- \" .. why .. \" after \" ..\n";
    s += "\t\tstring.format(\"%.1f\", (" + g + ".ticks - " + g + ".menuHeldAt) * 0.4) .. \"s\")\n";
    s += "\tif not " + g + ".active or " + g + ".ending or not " + g + ".choosing then return end\n";
    s += "\t" + g + ".ChooseGo()\n";
    s += "end\n";
    s += "\n";
    // Every tick: no cue at all for the line by the end of its reading means the app is
    // not writing them (no facials beside its voices), and the menu comes as it did; a
    // cue came, so the mouth is going, and the stop is waited for up to the reading plus
    // the grace, as EndWhenRead waits for the closing line.
    s += "function " + g + ".MenuHeldExpire()\n";
    s += "\tif not " + g + ".menuHeld then return end\n";
    s += "\tlocal cued = " + g + ".lipSeq > 1\n";
    s += "\tlocal limit = " + g + ".hold\n";
    s += "\tif cued then limit = limit + " + g + ".spokenGraceTicks end\n";
    s += "\tif " + g + ".ticks >= limit then\n";
    s += "\t\t" + g + ".MenuRelease(cued and \"grace ran out\" or \"no cue by the reading\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Leaves when the last line has had its reading time and no quest beat is still owed
    // to the graph: Leave() drops a queued beat, and the accept is the one beat that must
    // not be dropped. Polled on the pump's own period.
    //
    // And, when the app said it is speaking the words (@voiced), until it says they have
    // been heard (Spoken, a hook): the reading time is a guess from the words, and the voice
    // runs past it on a long line, which is the camera cutting the other party off
    // mid-sentence (noted 11 Oct 2026). Bounded, for an app that said so and then did not.
    s += "function " + g + ".EndWhenRead()\n";
    s += "\tif not " + g + ".active or not " + g + ".ending then return end\n";
    s += "\tlocal needHold = (not " + g + ".voiced or not " + g + ".spoken) and (" + g + ".ticks < " + g + ".hold)\n";
    s += "\tlocal voiceWait = " + g + ".voiced and not " + g + ".spoken and\n";
    s += "\t\t" + g + ".ticks < " + g + ".hold + " + g + ".spokenGraceTicks\n";
    s += "\tif needHold or voiceWait or " + g + ".questCode ~= 0 or #" + g + ".questQueue > 0 then\n";
    s += "\t\tpcall(function() Script.SetTimer(400, " + g + ".EndWhenRead) end)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif " + g + ".voiced then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE end waited for the voice: \" .. (" + g + ".spoken and \"spoken\" or \"grace ran out\") ..\n";
    s += "\t\t\t\" \" .. string.format(\"%.1f\", (" + g + ".ticks - " + g + ".hold) * 0.4) .. \"s past the reading\")\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE picked 0 end -- (the app closed the conversation)\")\n";
    s += "\t" + g + ".Leave(\"ended by the app\")\n";
    s += "\t" + g + ".OnClosed()\n";
    s += "end\n";
    s += "\n";
    // The loop that carries a conversation. Nothing here decides what is said or
    // when: a turn appears when whoever is writing them decides it should, which is
    // what leaves room for a transcript of real speech and an answer to it.
    // The step is kept apart from the loop that re-arms it. Anything raised in here
    // used to travel out through the pcall that called the pump and take the next
    // timer with it, which stopped the conversation dead and said nothing about why
    // -- indistinguishable from a conversation that had simply ended.
    s += "function " + g + ".QaRecord(soulId)\n";
    s += "\t" + g + ".state = " + g + ".state or { souls = {} }\n";
    s += "\t" + g + ".state.souls = " + g + ".state.souls or {}\n";
    s += "\tlocal rec = " + g + ".state.souls[soulId]\n";
    s += "\tif rec == nil then\n";
    s += "\t\trec = { met = 0, rev = 0, memory = {}, stats = {} }\n";
    s += "\t\t" + g + ".state.souls[soulId] = rec\n";
    s += "\tend\n";
    s += "\treturn rec\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaCharisma()\n";
    s += "\tlocal cha = 0\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal p = " + g + ".Player()\n";
    s += "\t\tif p ~= nil and p.soul ~= nil and p.soul.GetDerivedStat then\n";
    s += "\t\t\tlocal rch = tonumber(p.soul:GetDerivedStat(\"rch\"))\n";
    s += "\t\t\tif rch ~= nil then cha = math.floor(rch * 30 + 0.5) end\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\treturn cha\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaFactionRep(npc)\n";
    s += "\tlocal rep = 0\n";
    s += "\tpcall(function()\n";
    s += "\t\tif npc == nil or npc.soul == nil or not npc.soul.GetFactionID then return end\n";
    s += "\t\tlocal fid = npc.soul:GetFactionID()\n";
    s += "\t\tif fid ~= nil and RPG ~= nil and RPG.GetFactionById then\n";
    s += "\t\t\tlocal fac = RPG.GetFactionById(fid)\n";
    s += "\t\t\tif fac ~= nil and fac.GetReputation then rep = tonumber(fac:GetReputation()) or 0 end\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\treturn rep\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaHelpedKin(kinCsv)\n";
    s += "\tif type(kinCsv) ~= \"string\" or kinCsv == \"\" then return false end\n";
    s += "\tfor ks in string.gmatch(kinCsv, \"[^,]+\") do\n";
    s += "\t\tlocal k = ks:match(\"^%s*(.-)%s*$\")\n";
    s += "\t\tif k ~= \"\" then\n";
    s += "\t\t\tlocal krec = " + g + ".state and " + g + ".state.souls and " + g + ".state.souls[k]\n";
    s += "\t\t\tif krec ~= nil and krec.qaTrust == true then return true end\n";
    s += "\t\t\tfor _, qid in ipairs(" + g + ".questsBySoul[k] or {}) do\n";
    s += "\t\t\t\tlocal f = " + g + ".flags and " + g + ".flags[qid]\n";
    s += "\t\t\t\tif f ~= nil and f.done then return true end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\treturn false\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaFavorReady(soulId)\n";
    s += "\tlocal d = " + g + ".qaData[soulId]\n";
    s += "\tif d == nil or d.favor == nil then return false end\n";
    s += "\tlocal rec = " + g + ".state and " + g + ".state.souls and " + g + ".state.souls[soulId]\n";
    s += "\tif rec == nil or rec.qaFavor ~= \"active\" then return false end\n";
    s += "\tif rec.qaReady == true then return true end\n";
    s += "\tlocal f = d.favor\n";
    s += "\tif (f.kind == \"treat\" or f.kind == \"supply\" or f.kind == \"forage\" or f.kind == \"diagnose\") and f.item ~= \"\" then\n";
    s += "\t\tlocal p = " + g + ".Player()\n";
    s += "\t\tif p ~= nil and " + g + ".Count(p, f.item) >= (f.count or 1) then return true end\n";
    s += "\tend\n";
    s += "\treturn false\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaComputeState(soulId, npc)\n";
    s += "\tlocal d = " + g + ".qaData[soulId]\n";
    s += "\tif d == nil then return 5 end\n";
    s += "\tlocal f = d.favor\n";
    s += "\tif f ~= nil and f.flat then return 0 end\n";
    s += "\tlocal rec = " + g + ".state and " + g + ".state.souls and " + g + ".state.souls[soulId]\n";
    s += "\tif rec ~= nil and rec.qaTrust == true then return 5 end\n";
    s += "\tif f ~= nil and (f.minCha or 0) > 0 and " + g + ".QaCharisma() < f.minCha then return 1 end\n";
    s += "\tif rec ~= nil and rec.qaFavor == \"active\" then\n";
    s += "\t\treturn " + g + ".QaFavorReady(soulId) and 4 or 3\n";
    s += "\tend\n";
    s += "\tlocal facRep = " + g + ".QaFactionRep(npc)\n";
    s += "\tif f ~= nil and (facRep >= " + g + ".qaRepThreshold or " + g + ".QaHelpedKin(f.kin)) then\n";
    s += "\t\treturn 6\n";
    s += "\tend\n";
    s += "\tif f ~= nil and f.kind == \"deliver\" and npc ~= nil and facRep < " + g + ".qaDeliverRepMin then\n";
    s += "\t\treturn 7\n";
    s += "\tend\n";
    s += "\treturn (f ~= nil) and 2 or 5\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaSyncSlots(soulId)\n";
    s += "\tlocal d = " + g + ".qaData[soulId]\n";
    s += "\tfor slot = 1, 4 do\n";
    s += "\t\tlocal show = 0\n";
    s += "\t\tlocal pr = d ~= nil and d.pairs ~= nil and d.pairs[slot] or nil\n";
    s += "\t\tif pr ~= nil then\n";
    s += "\t\t\tif pr.qid ~= nil and pr.qid ~= \"\" then\n";
    s += "\t\t\t\tshow = (" + g + ".QuestOfferable(pr.qid) == true) and 1 or 0\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\tshow = 1\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Variables.SetGlobal(" + g + ".qaSlotVars[slot], show) end)\n";
    s += "\tend\n";
    s += "\tlocal showTip = 0\n";
    s += "\tlocal tp = d ~= nil and d.tip or nil\n";
    s += "\tif tp ~= nil then\n";
    s += "\t\tif tp.qid ~= nil and tp.qid ~= \"\" then\n";
    s += "\t\t\tshowTip = (" + g + ".QuestOfferable(tp.qid) == true) and 1 or 0\n";
    s += "\t\telse\n";
    s += "\t\t\tshowTip = 1\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaTipVar, showTip) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaParsePos(posStr)\n";
    s += "\tif type(posStr) ~= \"string\" or posStr == \"\" then return nil end\n";
    s += "\tlocal x, y, z = posStr:match(\"^%s*([%-%d%.]+)%s*,%s*([%-%d%.]+)%s*,%s*([%-%d%.]+)%s*$\")\n";
    s += "\tif x == nil then return nil end\n";
    s += "\treturn { tonumber(x), tonumber(y), tonumber(z) }\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaCarryClass(f)\n";
    s += "\tif f ~= nil and type(f.item) == \"string\" and f.item ~= \"\" then return f.item end\n";
    s += "\treturn " + g + ".qaParcelClass\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaPinInfo(soulId)\n";
    s += "\tlocal id = " + g + ".qaNpcs and " + g + ".qaNpcs[soulId] or nil\n";
    s += "\tif id == nil then return nil, nil end\n";
    s += "\treturn string.format(\"6d6f6f6e-7368-7163-8000-%012x\", id), \"qa_pin_\" .. tostring(id)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaClearPin(soulId)\n";
    s += "\tlocal d = " + g + ".qaData and " + g + ".qaData[soulId] or nil\n";
    s += "\tlocal f = d ~= nil and d.favor or nil\n";
    s += "\tlocal _, needle = " + g + ".QaPinInfo(soulId)\n";
    s += "\tif f ~= nil and f.pos ~= nil and f.pos ~= \"\" and needle ~= nil then\n";
    s += "\t\tlocal pt = " + g + ".QaParsePos(f.pos)\n";
    s += "\t\tif pt ~= nil then pcall(" + g + ".ClearHiddenMarker, pt, needle) end\n";
    s += "\tend\n";
    s += "\tlocal rec = " + g + ".state and " + g + ".state.souls and " + g + ".state.souls[soulId]\n";
    s += "\tif type(rec) == \"table\" then rec.qaPinPlaced = nil end\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaDrainPulse()\n";
    s += "\tif " + g + ".qaPulseQueue == nil or #" + g + ".qaPulseQueue == 0 then\n";
    s += "\t\t" + g + ".qaPulseBusy = false\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".qaPulseBusy = true\n";
    s += "\tlocal job = table.remove(" + g + ".qaPulseQueue, 1)\n";
    s += "\tlocal selCls = string.format(\"6d6f6f6e-7368-7162-8000-%012x\", job.id)\n";
    s += "\t" + g + ".CreateLocateToken(selCls)\n";
    s += "\tScript.SetTimer(150, function()\n";
    s += "\t\t" + g + ".DeleteLocateToken(selCls)\n";
    s += "\t\t" + g + ".CreateLocateToken(job.actCls)\n";
    s += "\t\tScript.SetTimer(150, function()\n";
    s += "\t\t\t" + g + ".DeleteLocateToken(job.actCls)\n";
    s += "\t\t\tScript.SetTimer(50, function() " + g + ".QaDrainPulse() end)\n";
    s += "\t\tend)\n";
    s += "\tend)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaQuestPulse(soulId, act)\n";
    s += "\tlocal id = " + g + ".qaNpcs and " + g + ".qaNpcs[soulId] or nil\n";
    s += "\tlocal actCls = " + g + ".qaActClass and " + g + ".qaActClass[act] or nil\n";
    s += "\tif id == nil or actCls == nil then return end\n";
    s += "\t" + g + ".qaPulseQueue = " + g + ".qaPulseQueue or {}\n";
    s += "\ttable.insert(" + g + ".qaPulseQueue, { id = id, act = act, actCls = actCls, soulId = soulId })\n";
    s += "\tif not " + g + ".qaPulseBusy then " + g + ".QaDrainPulse() end\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaJournalClear()\n";
    s += "\t" + g + ".CreateLocateToken(" + g + ".qaFavorClearClass)\n";
    s += "\tScript.SetTimer(350, function() " + g + ".DeleteLocateToken(" + g + ".qaFavorClearClass) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaFindTargetGiver(targetSoul)\n";
    s += "\tlocal souls = " + g + ".state and " + g + ".state.souls or nil\n";
    s += "\tif type(souls) ~= \"table\" then return nil, 0 end\n";
    s += "\tlocal map = { deliver = 1, message = 2, settle_tab = 3, collect = 4, check_in = 5 }\n";
    s += "\tfor giverId, rec in pairs(souls) do\n";
    s += "\t\tif type(rec) == \"table\" and rec.qaFavor == \"active\" and rec.qaReady ~= true then\n";
    s += "\t\t\tlocal d = " + g + ".qaData and " + g + ".qaData[giverId] or nil\n";
    s += "\t\t\tlocal f = d ~= nil and d.favor or nil\n";
    s += "\t\t\tif f ~= nil and f.target == targetSoul and map[f.kind] ~= nil then\n";
    s += "\t\t\t\tlocal msgIdx = (f.kind == \"message\" and f.hasMsg and " + g + ".qaNpcs and " + g + ".qaNpcs[giverId]) or 0\n";
    s += "\t\t\t\treturn giverId, map[f.kind], msgIdx\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\treturn nil, 0, 0\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaTargetHandover(targetSoul)\n";
    s += "\tlocal giverId, code = " + g + ".QaFindTargetGiver(targetSoul)\n";
    s += "\tif giverId == nil then return end\n";
    s += "\tlocal d = " + g + ".qaData[giverId]\n";
    s += "\tlocal f = d ~= nil and d.favor or nil\n";
    s += "\tlocal p = " + g + ".Player()\n";
    s += "\tif f ~= nil and f.kind == \"deliver\" and p ~= nil and p.inventory ~= nil then\n";
    s += "\t\tlocal carry = " + g + ".QaCarryClass(f)\n";
    s += "\t\tpcall(function() p.inventory:DeleteItemOfClass(carry, 1) end)\n";
    s += "\t\tpcall(function() if Game ~= nil and Game.ShowItemsTransfer then Game.ShowItemsTransfer(carry, -1) end end)\n";
    s += "\telseif f ~= nil and f.kind == \"settle_tab\" and (f.groschen or 0) > 0 then\n";
    s += "\t\tlocal dec = math.floor(f.groschen * 10)\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal tNpc = System.GetEntityByName(targetSoul)\n";
    s += "\t\t\tif tNpc ~= nil and Shops ~= nil and Shops.DoMoneyTransaction then Shops.DoMoneyTransaction(tNpc.id, dec, 0)\n";
    s += "\t\t\telseif p ~= nil and p.inventory ~= nil and ItemUtils and ItemUtils.itemIDs then p.inventory:DeleteItemOfClass(ItemUtils.itemIDs.money, dec) end\n";
    s += "\t\t\tif Game ~= nil and Game.ShowItemsTransfer and ItemUtils and ItemUtils.itemIDs then Game.ShowItemsTransfer(ItemUtils.itemIDs.money, -dec) end\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tlocal rec = " + g + ".QaRecord(giverId)\n";
    s += "\trec.qaReady = true\n";
    s += "\trec.qaReadyPulsed = true\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaTargetVar, 0) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaMsgVar, 0) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaTipVar, 0) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaDrunkVar, 0) end)\n";
    s += "\tpcall(" + g + ".QaQuestPulse, giverId, \"ready\")\n";
    s += "\t" + g + ".Log(\"BRIDGE qa target handover giver=\" .. tostring(giverId) .. \" target=\" .. tostring(targetSoul) .. \" code=\" .. tostring(code))\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaAlmsThanksDone(soulId)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaStateVar, 5) end)\n";
    s += "\tpcall(" + g + ".QaSyncSlots, soulId)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaBeggarUnlock(soulId)\n";
    s += "\tlocal rec = " + g + ".QaRecord(soulId)\n";
    s += "\tif rec.qaFavor == \"active\" then\n";
    s += "\t\tpcall(" + g + ".QaClearPin, soulId)\n";
    s += "\t\tpcall(" + g + ".QaQuestPulse, soulId, \"done\")\n";
    s += "\tend\n";
    s += "\t" + g + ".QaFavorDone(soulId)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaBeggarGiveCoin(soulId, groschen)\n";
    s += "\tlocal dec = math.floor((tonumber(groschen) or 1) * 10)\n";
    s += "\tpcall(function()\n";
    s += "\t\tlocal p = " + g + ".Player()\n";
    s += "\t\tlocal npc = System.GetEntityByName(soulId)\n";
    s += "\t\tif npc ~= nil and Shops ~= nil and Shops.DoMoneyTransaction then\n";
    s += "\t\t\tShops.DoMoneyTransaction(npc.id, dec, 0)\n";
    s += "\t\telseif p ~= nil and p.inventory ~= nil and ItemUtils and ItemUtils.itemIDs then\n";
    s += "\t\t\tp.inventory:DeleteItemOfClass(ItemUtils.itemIDs.money, dec)\n";
    s += "\t\tend\n";
    s += "\t\tif Game ~= nil and Game.ShowItemsTransfer and ItemUtils and ItemUtils.itemIDs then\n";
    s += "\t\t\tGame.ShowItemsTransfer(ItemUtils.itemIDs.money, -dec)\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\t" + g + ".QaBeggarUnlock(soulId)\n";
    s += "\t" + g + ".Log(\"BRIDGE qa beggar coin given npc=\" .. tostring(soulId) .. \" gr=\" .. tostring(groschen))\n";
    s += "end\n";
    s += "\n";
    s += g + ".almsFoodFilter = \"food.fruit.*|food.meat.*|food.vegetable.*|food.mushroom.*|food.pastry.*|food.dairy.*\"\n";
    s += g + ".almsDrinkFilter = \"food.drink.*\"\n";
    s += g + ".npcDrunkBuff = \"21be065a-31f3-44bb-85c3-96ce42445fd0\"\n";
    s += g + ".drinkAlcohol = {\n";
    s += "\t[\"01d468fe-0fe8-4bb3-9bcc-e8abcbb9e9a4\"] = 15, [\"0b2fcda5-11d1-46c4-9336-67f433136fbf\"] = 3,\n";
    s += "\t[\"0cfe3456-8eee-4cf5-bbaf-b632e3879be7\"] = 6,  [\"125ce7ce-2289-4419-a8cc-a4675bfb83c1\"] = 11,\n";
    s += "\t[\"18920886-b5cf-45a6-86f9-eb92268f48bc\"] = 5,  [\"2529e246-6f1b-4529-8d6b-64245207bae8\"] = 30,\n";
    s += "\t[\"38df365c-a4bb-462b-80cc-eb92f16930fa\"] = 10, [\"390c0dc8-23fd-42a0-91f2-a4d42f96a387\"] = 15,\n";
    s += "\t[\"448d0ea2-c3b4-42ed-aadb-95bddecd206a\"] = 6,  [\"52afd6fa-9377-457c-83a2-b5b39321a4dc\"] = 5,\n";
    s += "\t[\"573f381a-884a-4afd-b7f9-5d13342decbf\"] = 50, [\"5afcf991-f1ce-48f6-8188-71710835e538\"] = 6,\n";
    s += "\t[\"5f4b1982-77c8-4d6a-a3b1-e3aa5ee499cc\"] = 8,  [\"60fa1492-0a52-48b5-8134-787453cdbcd3\"] = 6,\n";
    s += "\t[\"671df15c-3341-440a-ad0e-e3f3eed603cc\"] = 70, [\"78c516d4-f64c-4d26-b59a-7a6a793632f4\"] = 10,\n";
    s += "\t[\"7c5126cd-b010-4484-8465-22a3d69fa0df\"] = 11, [\"856c0dc8-23fd-23a0-91f2-a4d42f96a946\"] = 10,\n";
    s += "\t[\"856c0dc8-23fd-43a0-91f2-a4d42f96a946\"] = 10, [\"856c0dc8-23fd-57a0-91f2-a4d42f96a946\"] = 10,\n";
    s += "\t[\"856c0dc8-23fd-85a0-91f2-a4d42f96a841\"] = 10, [\"856c0dc8-23fd-85a0-91f2-a4d42f96a946\"] = 10,\n";
    s += "\t[\"856c0dc8-23fd-95a0-91f2-a4d42f96a946\"] = 10, [\"86e325c8-9104-4e55-9c2c-8797f29ffc58\"] = 5,\n";
    s += "\t[\"8eee3594-8fe9-4eb0-8971-07bfe8643898\"] = 11, [\"8f9a404d-3c13-4abb-91f7-7d111fe93782\"] = 12,\n";
    s += "\t[\"93595b3f-64b1-411b-bd7d-79518aff3e35\"] = 5,  [\"99f1aec0-1f14-4006-ac1d-5614b28c5ba4\"] = 100,\n";
    s += "\t[\"a0ab454f-2935-4744-8115-53aafe17d66b\"] = 11, [\"a19f631a-cde3-49fa-97c8-8dc7ef8eab03\"] = 4,\n";
    s += "\t[\"a9ae4ee2-b096-423f-8ac7-c375acc17bec\"] = 90, [\"aa3286d9-2f20-43e9-a492-ade194ef62f4\"] = 11,\n";
    s += "\t[\"bc8759ad-fc9b-4577-88a4-2008dbda647f\"] = 11, [\"c4e0a19f-43d8-4b8a-aa83-25f919e69a8b\"] = 11,\n";
    s += "\t[\"c64b7286-07b8-4bdf-afd0-359171d35249\"] = 20, [\"c93e2332-2902-4d88-bdb1-cde721a77d9b\"] = 4,\n";
    s += "\t[\"ca5a0aa3-e373-48ec-96e4-1c3b9907bac3\"] = 11, [\"d896e858-2a93-48bc-8c55-81eee57f82a6\"] = 20,\n";
    s += "\t[\"da94ed8b-5b3b-4e2f-8c85-34ea3d0090ea\"] = 6,  [\"dea2883f-6bd9-4f6e-bae8-80322d428652\"] = 12,\n";
    s += "\t[\"e1cfd45b-f055-41ad-9393-2609cfd0d3b8\"] = 15, [\"ebec6979-8181-491e-b28a-8252f9d782f5\"] = 11,\n";
    s += "\t[\"f31650f8-cf73-4c97-85dc-2860c212b339\"] = 2,  [\"f6713b92-f35e-4b86-bd7a-02eeac968295\"] = 10,\n";
    s += "\t[\"f831eca7-ee22-4d69-b08e-ce701e09eb9e\"] = 5,\n";
    s += "}\n";
    s += "\n";
    s += "function " + g + ".QaBeggarDrink(soulId, alcAdded)\n";
    s += "\tlocal alc = tonumber(alcAdded) or 0\n";
    s += "\tlocal getDrunk = false\n";
    s += "\tif alc > 0 then\n";
    s += "\t\tlocal rec = " + g + ".QaRecord(soulId)\n";
    s += "\t\trec.beggarAlc = (tonumber(rec.beggarAlc) or 0) + alc\n";
    s += "\t\tgetDrunk = (alc >= 15) or (rec.beggarAlc >= 12) or (math.random() < (alc / 18.0))\n";
    s += "\t\tif getDrunk then rec.beggarDrunkUntil = " + g + ".Now() + 200 end\n";
    s += "\tend\n";
    s += "\tlocal tries = 0\n";
    s += "\tlocal function doDrink()\n";
    s += "\t\ttries = tries + 1\n";
    s += "\t\tif " + g + ".InDialog() and tries < 60 then\n";
    s += "\t\t\tScript.SetTimer(250, doDrink)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tlocal tgt = System.GetEntityByName(soulId)\n";
    s += "\t\tif tgt == nil then return end\n";
    s += "\t\tif " + g + ".NpcPlayUnstance ~= nil then\n";
    s += "\t\t\tpcall(" + g + ".NpcPlayUnstance, tgt, \"camper_wineDrinking\", { hold = 6 })\n";
    s += "\t\tend\n";
    s += "\t\tif alc > 0 and tgt.soul ~= nil then\n";
    s += "\t\t\tlocal rec = " + g + ".QaRecord(soulId)\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tif tgt.soul.SetState ~= nil then tgt.soul:SetState(\"alc\", math.min(1.0, (rec.beggarAlc or alc) / 25.0)) end\n";
    s += "\t\t\tend)\n";
    s += "\t\t\tif getDrunk then\n";
    s += "\t\t\t\trec.beggarDrunkUntil = " + g + ".Now() + 200\n";
    s += "\t\t\t\tpcall(function()\n";
    s += "\t\t\t\t\tif tgt.soul.AddBuff ~= nil then tgt.soul:AddBuff(" + g + ".npcDrunkBuff) end\n";
    s += "\t\t\t\tend)\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE qa beggar drunk npc=\" .. tostring(soulId) .. \" alc=\" .. tostring(rec.beggarAlc))\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"BRIDGE qa beggar drank npc=\" .. tostring(soulId) .. \" alc=\" .. tostring(alc))\n";
    s += "\tend\n";
    s += "\tScript.SetTimer(200, doDrink)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaIsDrunk(soulId, npc)\n";
    s += "\tlocal rec = " + g + ".state and " + g + ".state.souls and " + g + ".state.souls[soulId]\n";
    s += "\tif type(rec) == \"table\" and type(rec.beggarDrunkUntil) == \"number\" and " + g + ".Now() < rec.beggarDrunkUntil then\n";
    s += "\t\treturn 1\n";
    s += "\tend\n";
    s += "\tlocal drunk = 0\n";
    s += "\tif npc ~= nil and npc.soul ~= nil and npc.soul.GetState ~= nil then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal a = tonumber(npc.soul:GetState(\"alc\")) or 0\n";
    s += "\t\t\tlocal d = tonumber(npc.soul:GetState(\"dru\")) or 0\n";
    s += "\t\t\tif a > 0.25 or d > 0.2 then drunk = 1 end\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\treturn drunk\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaBeggarTransfer(soulId, category)\n";
    s += "\tlocal filter = \"\"\n";
    s += "\tif category == \"food\" then filter = " + g + ".almsFoodFilter\n";
    s += "\telseif category == \"drink\" then filter = " + g + ".almsDrinkFilter\n";
    s += "\telseif category == \"clothes\" then filter = " + g + ".almsFilter\n";
    s += "\tend\n";
    s += "\tlocal tries = 0\n";
    s += "\tlocal function openPicker()\n";
    s += "\t\ttries = tries + 1\n";
    s += "\t\tif " + g + ".InDialog() and tries < 30 then\n";
    s += "\t\t\tScript.SetTimer(120, openPicker)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tlocal p = " + g + ".Player()\n";
    s += "\t\tlocal npc = System.GetEntityByName(soulId)\n";
    s += "\t\tif p == nil or p.actor == nil or npc == nil then return end\n";
    s += "\t\tlocal pp = p:GetWorldPos()\n";
    s += "\t\tlocal tname = \"mn_qa_alms_\" .. tostring(soulId)\n";
    s += "\t\tlocal old = System.GetEntityByName(tname)\n";
    s += "\t\tif old ~= nil then pcall(function() System.RemoveEntity(old.id) end) end\n";
    s += "\t\tlocal ok, trig = pcall(System.SpawnEntity, {\n";
    s += "\t\t\tclass = \"InteractionTrigger\", name = tname,\n";
    s += "\t\t\tposition = { x = pp.x, y = pp.y, z = pp.z - 5.0 },\n";
    s += "\t\t\torientation = { x = 0, y = 1, z = 0 },\n";
    s += "\t\t\tproperties = { bQuestSystemTrigger = false, Click = { bIsActive = false }, Hold = { bIsActive = false } },\n";
    s += "\t\t})\n";
    s += "\t\tif not ok or trig == nil then return end\n";
    s += "\t\ttrig.usedItems = {}\n";
    s += "\t\ttrig.OnInventoryItemUsed = function(self, itemWuid)\n";
    s += "\t\t\ttable.insert(self.usedItems, itemWuid)\n";
    s += "\t\tend\n";
    s += "\t\ttrig.OnInventoryClosed = function(self)\n";
    s += "\t\t\tlocal given = 0\n";
    s += "\t\t\tlocal drinkAlc = 0\n";
    s += "\t\t\tlocal pl = " + g + ".Player()\n";
    s += "\t\t\tlocal tgt = System.GetEntityByName(soulId)\n";
    s += "\t\t\tif pl ~= nil and pl.inventory ~= nil and tgt ~= nil and tgt.inventory ~= nil then\n";
    s += "\t\t\t\tfor _, wuid in ipairs(self.usedItems or {}) do\n";
    s += "\t\t\t\t\tpcall(function()\n";
    s += "\t\t\t\t\t\tlocal it = ItemManager ~= nil and ItemManager.GetItem and ItemManager.GetItem(wuid) or nil\n";
    s += "\t\t\t\t\t\tlocal cls = it ~= nil and it.class or nil\n";
    s += "\t\t\t\t\t\tlocal moved = (cls ~= nil) and " + g + ".MoveOne(pl, tgt, cls) or 0\n";
    s += "\t\t\t\t\t\tif moved > 0 then\n";
    s += "\t\t\t\t\t\t\tgiven = given + 1\n";
    s += "\t\t\t\t\t\t\tif Game ~= nil and Game.ShowItemsTransfer then Game.ShowItemsTransfer(cls, -1) end\n";
    s += "\t\t\t\t\t\t\tif category == \"clothes\" and tgt.actor ~= nil and tgt.actor.EquipInventoryItem ~= nil then\n";
    s += "\t\t\t\t\t\t\t\tlocal rows = " + g + ".Rows(tgt, cls)\n";
    s += "\t\t\t\t\t\t\t\tif rows ~= nil and rows[1] ~= nil and rows[1].id ~= nil then\n";
    s += "\t\t\t\t\t\t\t\t\tpcall(function() tgt.actor:EquipInventoryItem(rows[1].id) end)\n";
    s += "\t\t\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\t\t\telseif category == \"drink\" then\n";
    s += "\t\t\t\t\t\t\t\tpcall(function() tgt.inventory:DeleteItemOfClass(cls, 1) end)\n";
    s += "\t\t\t\t\t\t\t\tlocal a = " + g + ".drinkAlcohol and " + g + ".drinkAlcohol[string.lower(tostring(cls))] or 0\n";
    s += "\t\t\t\t\t\t\t\tdrinkAlc = drinkAlc + a\n";
    s += "\t\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\t\tend\n";
    s += "\t\t\t\t\tend)\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\t\tpcall(function() System.RemoveEntity(self.id) end)\n";
    s += "\t\t\tif given > 0 then\n";
    s += "\t\t\t\t" + g + ".QaBeggarUnlock(soulId)\n";
    s += "\t\t\t\tif category == \"drink\" then\n";
    s += "\t\t\t\t\t" + g + ".QaBeggarDrink(soulId, drinkAlc)\n";
    s += "\t\t\t\t\t" + g + ".Log(\"BRIDGE qa beggar alms given npc=\" .. tostring(soulId) .. \" cat=drink items=\" .. tostring(given))\n";
    s += "\t\t\t\t\treturn\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE qa beggar alms given npc=\" .. tostring(soulId) .. \" cat=\" .. tostring(category) .. \" items=\" .. tostring(given))\n";
    s += "\t\t\t\tlocal qaIdx = " + g + ".qaNpcs and " + g + ".qaNpcs[soulId] or 0\n";
    s += "\t\t\t\tif qaIdx > 0 and tgt ~= nil and tgt.actor ~= nil and tgt.actor.RequestDialog ~= nil then\n";
    s += "\t\t\t\t\t" + g + ".npc = tgt; " + g + ".user = pl; " + g + ".qaActive = true\n";
    s += "\t\t\t\t\tpcall(function() Variables.SetGlobal(" + g + ".qaNpcVar, qaIdx) end)\n";
    s += "\t\t\t\t\tpcall(function() Variables.SetGlobal(" + g + ".qaStateVar, 8) end)\n";
    s += "\t\t\t\t\tpcall(function() Variables.SetGlobal(" + g + ".qaDrunkVar, " + g + ".QaIsDrunk(soulId, tgt)) end)\n";
    s += "\t\t\t\t\tpcall(" + g + ".QaSyncSlots, soulId)\n";
    s += "\t\t\t\t\t" + g + ".Talking(true)\n";
    s += "\t\t\t\t\tpcall(function() Script.SetTimer(180, function()\n";
    s += "\t\t\t\t\t\tpcall(function() tgt.actor:RequestDialog(pl.id, \"\", false, true, false) end)\n";
    s += "\t\t\t\t\t\tpcall(" + g + ".QaWatch)\n";
    s += "\t\t\t\t\tend) end)\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tlocal opened = pcall(function() p.actor:OpenItemSelectionFilter(trig.id, filter) end)\n";
    s += "\t\tif not opened then pcall(function() p.actor:OpenItemMultiselectionFilter(trig.id, filter) end) end\n";
    s += "\tend\n";
    s += "\tScript.SetTimer(150, openPicker)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaFavorDone(soulId)\n";
    s += "\tlocal rec = " + g + ".QaRecord(soulId)\n";
    s += "\trec.qaTrust = true\n";
    s += "\trec.qaFavor = \"done\"\n";
    s += "\trec.qaReady = nil\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaStateVar, 5) end)\n";
    s += "\t" + g + ".QaSyncSlots(soulId)\n";
    s += "\t" + g + ".Log(\"BRIDGE qa favor done npc=\" .. tostring(soulId))\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaFavorBypass(soulId)\n";
    s += "\tlocal rec = " + g + ".QaRecord(soulId)\n";
    s += "\trec.qaTrust = true\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaStateVar, 5) end)\n";
    s += "\t" + g + ".QaSyncSlots(soulId)\n";
    s += "\t" + g + ".Log(\"BRIDGE qa favor bypass npc=\" .. tostring(soulId))\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaWriteLetterDone(soulId, style)\n";
    s += "\tpcall(function() Game.SendInfoText(\"@ui_mn_qa_writing\", true, nil, 3.0) end)\n";
    s += "\t" + g + ".Log(\"BRIDGE qa write_letter done npc=\" .. tostring(soulId) .. \" style=\" .. tostring(style))\n";
    s += "\t" + g + ".QaFavorDone(soulId)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaFavorAccept(soulId)\n";
    s += "\tlocal d = " + g + ".qaData[soulId]\n";
    s += "\tif d == nil or d.favor == nil then return end\n";
    s += "\tlocal f = d.favor\n";
    s += "\tlocal rec = " + g + ".QaRecord(soulId)\n";
    s += "\tif f.kind == \"loan\" and (f.groschen or 0) > 0 then\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal p = " + g + ".Player()\n";
    s += "\t\t\tlocal npc = System.GetEntityByName(soulId)\n";
    s += "\t\t\tlocal dec = math.floor(f.groschen * 10)\n";
    s += "\t\t\tif npc ~= nil and Shops ~= nil and Shops.DoMoneyTransaction then\n";
    s += "\t\t\t\tShops.DoMoneyTransaction(npc.id, dec, 0)\n";
    s += "\t\t\telseif p ~= nil and p.inventory ~= nil and ItemUtils and ItemUtils.itemIDs then\n";
    s += "\t\t\t\tp.inventory:DeleteItemOfClass(ItemUtils.itemIDs.money, dec)\n";
    s += "\t\t\tend\n";
    s += "\t\t\tif Game ~= nil and Game.ShowItemsTransfer and ItemUtils and ItemUtils.itemIDs then\n";
    s += "\t\t\t\tGame.ShowItemsTransfer(ItemUtils.itemIDs.money, -dec)\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\t\t" + g + ".QaFavorDone(soulId)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif f.kind == \"write_letter\" then\n";
    s += "\t\tpcall(function() Game.SendInfoText(\"@ui_mn_qa_writing\", true, nil, 3.0) end)\n";
    s += "\t\t" + g + ".QaFavorDone(soulId)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\trec.qaFavor = \"active\"\n";
    s += "\trec.qaReady = false\n";
    s += "\trec.qaReadyPulsed = false\n";
    s += "\trec.qaPinPlaced = false\n";
    s += "\trec.qaAcceptedAt = " + g + ".WorldTime()\n";
    s += "\tlocal nextState = " + g + ".QaFavorReady(soulId) and 4 or 3\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaStateVar, nextState) end)\n";
    s += "\tif f.kind == \"deliver\" or f.kind == \"drop_off\" then\n";
    s += "\t\tlocal carry = " + g + ".QaCarryClass(f)\n";
    s += "\t\tpcall(function()\n";
    s += "\t\t\tlocal p = " + g + ".Player()\n";
    s += "\t\t\tif p ~= nil and p.inventory ~= nil then\n";
    s += "\t\t\t\tp.inventory:CreateItem(carry, 100, 1)\n";
    s += "\t\t\t\tif Game ~= nil and Game.ShowItemsTransfer then Game.ShowItemsTransfer(carry, 1) end\n";
    s += "\t\t\tend\n";
    s += "\t\tend)\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".QaQuestPulse, soulId, \"open\")\n";
    s += "\tif nextState == 4 then\n";
    s += "\t\trec.qaReadyPulsed = true\n";
    s += "\t\tpcall(" + g + ".QaQuestPulse, soulId, \"ready\")\n";
    s += "\tend\n";
    s += "\tif (f.kind == \"pray\" or f.kind == \"drop_off\") and f.pos ~= nil and f.pos ~= \"\" then\n";
    s += "\t\tlocal pt = " + g + ".QaParsePos(f.pos)\n";
    s += "\t\tif pt ~= nil then\n";
    s += "\t\t\t" + g + ".qaShrineActive = " + g + ".qaShrineActive or {}\n";
    s += "\t\t\t" + g + ".qaShrineActive[soulId] = pt\n";
    s += "\t\t\tpcall(" + g + ".QaSpawnShrineTrigger, soulId, pt, f.kind)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".WatchArm, \"locate\")\n";
    s += "\t" + g + ".Log(\"BRIDGE qa favor accept npc=\" .. tostring(soulId) .. \" kind=\" .. tostring(f.kind))\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaSpawnShrineTrigger(soulId, pt, kind)\n";
    s += "\tlocal isDrop = (kind == \"drop_off\")\n";
    s += "\tlocal tname = (isDrop and \"mn_qa_drop_\" or \"mn_qa_pray_\") .. tostring(soulId)\n";
    s += "\tif System.GetEntityByName(tname) ~= nil then return end\n";
    s += "\tlocal hint = isDrop and \"@ui_mn_qa_dropoff\" or \"@ui_mn_qa_pray\"\n";
    s += "\tlocal msg = isDrop and \"@ui_mn_qa_dropped\" or \"@ui_mn_qa_praying\"\n";
    s += "\tpcall(" + g + ".SpawnClueTrigger, tname, pt, hint, 3.2, function()\n";
    s += "\t\tlocal rec = " + g + ".QaRecord(soulId)\n";
    s += "\t\trec.qaReady = true\n";
    s += "\t\trec.qaReadyPulsed = true\n";
    s += "\t\tif isDrop then\n";
    s += "\t\t\tlocal d = " + g + ".qaData and " + g + ".qaData[soulId] or nil\n";
    s += "\t\t\tlocal carry = " + g + ".QaCarryClass(d ~= nil and d.favor or nil)\n";
    s += "\t\t\tpcall(function()\n";
    s += "\t\t\t\tlocal p = " + g + ".Player()\n";
    s += "\t\t\t\tif p ~= nil and p.inventory ~= nil then p.inventory:DeleteItemOfClass(carry, 1) end\n";
    s += "\t\t\t\tif Game ~= nil and Game.ShowItemsTransfer then Game.ShowItemsTransfer(carry, -1) end\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\t\tif " + g + ".qaShrineActive then " + g + ".qaShrineActive[soulId] = nil end\n";
    s += "\t\tpcall(" + g + ".QaClearPin, soulId)\n";
    s += "\t\tpcall(function() Game.SendInfoText(msg, true, nil, 3.5) end)\n";
    s += "\t\tpcall(" + g + ".QaQuestPulse, soulId, \"ready\")\n";
    s += "\t\t" + g + ".Log(\"BRIDGE qa shrine prayed npc=\" .. tostring(soulId))\n";
    s += "\tend)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaFavorComplete(soulId)\n";
    s += "\tlocal d = " + g + ".qaData[soulId]\n";
    s += "\tif d ~= nil and d.favor ~= nil then\n";
    s += "\t\tlocal f = d.favor\n";
    s += "\t\tif (f.kind == \"treat\" or f.kind == \"supply\" or f.kind == \"forage\" or f.kind == \"diagnose\") and f.item ~= \"\" then\n";
    s += "\t\t\tlocal p = " + g + ".Player()\n";
    s += "\t\t\tlocal npc = System.GetEntityByName(soulId)\n";
    s += "\t\t\tlocal need = f.count or 1\n";
    s += "\t\t\tlocal moved = 0\n";
    s += "\t\t\tif p ~= nil and npc ~= nil and " + g + ".MoveOne ~= nil then\n";
    s += "\t\t\t\tfor _ = 1, need do\n";
    s += "\t\t\t\t\tlocal m = " + g + ".MoveOne(p, npc, f.item) or 0\n";
    s += "\t\t\t\t\tif m < 1 then break end\n";
    s += "\t\t\t\t\tmoved = moved + m\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\t\tif moved < need and p ~= nil and p.inventory ~= nil then\n";
    s += "\t\t\t\tpcall(function() p.inventory:DeleteItemOfClass(f.item, need - moved) end)\n";
    s += "\t\t\tend\n";
    s += "\t\t\tpcall(function() if Game ~= nil and Game.ShowItemsTransfer then Game.ShowItemsTransfer(f.item, -need) end end)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE qa item handed npc=\" .. tostring(soulId) .. \" item=\" .. tostring(f.item) .. \" need=\" .. tostring(need) .. \" moved=\" .. tostring(moved) .. \" remain=\" .. tostring(p ~= nil and " + g + ".Count(p, f.item) or -1))\n";
    s += "\t\t\tif f.kind == \"supply\" or f.kind == \"forage\" then\n";
    s += "\t\t\t\tlocal unit = " + g + ".qaItemPrice[f.item] or 0\n";
    s += "\t\t\t\tif unit > 0 then\n";
    s += "\t\t\t\t\tlocal pay = math.max(1, math.floor(unit * need + 0.5))\n";
    s += "\t\t\t\t\tpcall(" + g + ".PayMoney, pay, \"qa fetch reimbursed \" .. tostring(soulId))\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".QaClearPin, soulId)\n";
    s += "\tpcall(" + g + ".QaQuestPulse, soulId, \"done\")\n";
    s += "\t" + g + ".QaFavorDone(soulId)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaPairAsked(soulId, slot)\n";
    s += "\tlocal d = " + g + ".qaData[soulId]\n";
    s += "\tlocal pr = d ~= nil and d.pairs ~= nil and d.pairs[slot] or nil\n";
    s += "\tif pr == nil then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE qa pair asked npc=\" .. tostring(soulId) .. \" slot=\" .. tostring(slot) .. \" cat=\" .. tostring(pr.cat))\n";
    s += "\tif pr.msoul ~= nil and pr.msoul ~= \"\" then\n";
    s += "\t\tpcall(" + g + ".Locate, pr.msoul, nil)\n";
    s += "\telseif pr.mpos ~= nil and pr.mpos ~= \"\" then\n";
    s += "\t\tlocal pt = " + g + ".QaParsePos(pr.mpos)\n";
    s += "\t\tif pt ~= nil then pcall(" + g + ".LocatePoint, pt[1], pt[2], pt[3], pr.mlabel) end\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaTipAsked(soulId)\n";
    s += "\tlocal d = " + g + ".qaData[soulId]\n";
    s += "\tlocal tp = d ~= nil and d.tip or nil\n";
    s += "\tif tp == nil then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE qa tip asked npc=\" .. tostring(soulId) .. \" tipster=\" .. tostring(tp.isTipster) .. \" kind=\" .. tostring(tp.kind) .. \" ref=\" .. tostring(tp.refSoul))\n";
    s += "\tif tp.isTipster then\n";
    s += "\t\tif tp.msoul ~= nil and tp.msoul ~= \"\" then\n";
    s += "\t\t\tpcall(" + g + ".Locate, tp.msoul, nil)\n";
    s += "\t\telseif tp.mpos ~= nil and tp.mpos ~= \"\" then\n";
    s += "\t\t\tlocal pt = " + g + ".QaParsePos(tp.mpos)\n";
    s += "\t\t\tif pt ~= nil then pcall(" + g + ".LocatePoint, pt[1], pt[2], pt[3], tp.mlabel) end\n";
    s += "\t\tend\n";
    s += "\telseif tp.refSoul ~= nil and tp.refSoul ~= \"\" then\n";
    s += "\t\tlocal tref = " + g + ".Soul(tp.refSoul)\n";
    s += "\t\ttref.qaTrust = true\n";
    s += "\t\t" + g + ".Log(\"BRIDGE qa tip referral unlocked \" .. tostring(tp.refSoul))\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaTipDirections(soulId)\n";
    s += "\tlocal d = " + g + ".qaData[soulId]\n";
    s += "\tlocal tp = d ~= nil and d.tip or nil\n";
    s += "\tif tp == nil or tp.refSoul == nil or tp.refSoul == \"\" then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE qa tip directions npc=\" .. tostring(soulId) .. \" to=\" .. tostring(tp.refSoul))\n";
    s += "\tpcall(" + g + ".Locate, tp.refSoul, nil)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaWatchDeadlines()\n";
    s += "\tlocal souls = " + g + ".state and " + g + ".state.souls or nil\n";
    s += "\tif type(souls) ~= \"table\" then return end\n";
    s += "\tlocal now = " + g + ".WorldTime()\n";
    s += "\tif type(now) ~= \"number\" then return end\n";
    s += "\tlocal limit = (" + g + ".qaDeadlineHours or 72) * 3600\n";
    s += "\tfor sid, rec in pairs(souls) do\n";
    s += "\t\tif type(rec) == \"table\" and rec.qaFavor == \"active\" and type(rec.qaAcceptedAt) == \"number\" and (now - rec.qaAcceptedAt) >= limit then\n";
    s += "\t\t\trec.qaFavor = \"expired\"\n";
    s += "\t\t\trec.qaReady = nil\n";
    s += "\t\t\trec.qaReadyPulsed = nil\n";
    s += "\t\t\trec.qaAcceptedAt = nil\n";
    s += "\t\t\tif " + g + ".qaShrineActive then " + g + ".qaShrineActive[sid] = nil end\n";
    s += "\t\t\tpcall(" + g + ".QaClearPin, sid)\n";
    s += "\t\t\tpcall(" + g + ".QaQuestPulse, sid, \"fail\")\n";
    s += "\t\t\tlocal ent = System.GetEntityByName(sid)\n";
    s += "\t\t\tif ent ~= nil and ent.soul ~= nil then\n";
    s += "\t\t\t\tpcall(function() ent.soul:ModifyPlayerReputation(\"quest_decrease_3_small\", 1) end)\n";
    s += "\t\t\t\tpcall(function()\n";
    s += "\t\t\t\t\tlocal fid = ent.soul:GetFactionID()\n";
    s += "\t\t\t\t\tlocal fac = fid ~= nil and RPG ~= nil and RPG.GetFactionById and RPG.GetFactionById(fid) or nil\n";
    s += "\t\t\t\t\tif fac ~= nil and fac.AddReputation then fac:AddReputation(-10) end\n";
    s += "\t\t\t\tend)\n";
    s += "\t\t\tend\n";
    s += "\t\t\tlocal d = " + g + ".qaData and " + g + ".qaData[sid] or nil\n";
    s += "\t\t\tif d ~= nil and d.favor ~= nil and type(d.favor.kin) == \"string\" and d.favor.kin ~= \"\" then\n";
    s += "\t\t\t\tfor ks in string.gmatch(d.favor.kin, \"[^,]+\") do\n";
    s += "\t\t\t\t\tlocal k = ks:match(\"^%s*(.-)%s*$\")\n";
    s += "\t\t\t\t\tlocal ke = k ~= \"\" and System.GetEntityByName(k) or nil\n";
    s += "\t\t\t\t\tif ke ~= nil and ke.soul ~= nil then\n";
    s += "\t\t\t\t\t\tpcall(function() ke.soul:ModifyPlayerReputation(\"quest_decrease_2_minor\", 1) end)\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\t\tpcall(function() Game.SendInfoText(\"@ui_mn_qa_favor_expired\", true, nil, 4.0) end)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE qa favor expired npc=\" .. tostring(sid))\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaEnd()\n";
    s += "\tif not " + g + ".qaActive then return end\n";
    s += "\t" + g + ".SetConvMode(\"none\", \"qa end\")\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaNpcVar, 0) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaMetVar, 0) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaStateVar, 0) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaTargetVar, 0) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaMsgVar, 0) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaTipVar, 0) end)\n";
    s += "\tpcall(function() Variables.SetGlobal(" + g + ".qaDrunkVar, 0) end)\n";
    s += "\tfor slot = 1, 4 do pcall(function() Variables.SetGlobal(" + g + ".qaSlotVars[slot], 0) end) end\n";
    s += "\t" + g + ".Talking(false)\n";
    s += "\tpcall(" + g + ".BakedLipStop, \"qa end\")\n";
    s += "\t" + g + ".npc = nil\n";
    s += "\t" + g + ".user = nil\n";
    s += "\t" + g + ".qaReturnIdx = 0\n";
    s += "\t" + g + ".qaReturnSoul = nil\n";
    s += "\t" + g + ".qaReturnDrunk = 0\n";
    s += "\t" + g + ".qaScene = \"\"\n";
    s += "\tpcall(" + g + ".FramesDrop)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".QaWatch()\n";
    s += "\tlocal sawDialog = false\n";
    s += "\tlocal hintShown = false\n";
    s += "\tlocal wasSpeaking = false\n";
    s += "\tlocal lastHintAt = 0\n";
    s += "\tlocal startedAt = " + g + ".Now()\n";
    s += "\tlocal function tick()\n";
    s += "\t\tif not " + g + ".qaActive then return end\n";
    s += "\t\tif " + g + ".InDialog() then\n";
    s += "\t\t\tsawDialog = true\n";
    s += "\t\t\tlocal speaking = " + g + ".talkCaption == true or " + g + ".bakedLipKey ~= nil\n";
    s += "\t\t\tif speaking then wasSpeaking = true end\n";
    s += "\t\t\tif " + g + ".appAlive and not " + g + ".saying then\n";
    s += "\t\t\t\tlocal now = " + g + ".Now()\n";
    s += "\t\t\t\tlocal finishedLine = wasSpeaking and not speaking\n";
    s += "\t\t\t\tif finishedLine then wasSpeaking = false end\n";
    s += "\t\t\t\tif not hintShown or finishedLine or (now - lastHintAt) >= 1.5 or (" + g + ".sayHintControl ~= nil and " + g + ".SayHintControl() ~= " + g + ".sayHintControl) then\n";
    s += "\t\t\t\t\t" + g + ".SayHint(true)\n";
    s += "\t\t\t\t\thintShown = true\n";
    s += "\t\t\t\t\tlastHintAt = now\n";
    s += "\t\t\t\tend\n";
    s += "\t\t\tend\n";
    s += "\t\telseif sawDialog or (" + g + ".Now() - startedAt) > 3.0 then\n";
    s += "\t\t\t" + g + ".QaEnd()\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Script.SetTimer(250, tick) end)\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(250, tick) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Step()\n";
    // Standing next to the other party is what says the conversation is still
    // wanted. Walking off is the way out of something that offers no menu to leave
    // from, and without this the pump would go on saying things to someone who had
    // gone.
    s += "\tif not " + g + ".Near() then\n";
    s += "\t\t" + g + ".Leave(\"walked off\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".Hook)\n";
    s += "\n";
    // Asked for once and then held, which is the whole change. Re-asking per line
    // replayed the greeting over every turn, and left the pacing to a behaviour tree
    // that honoured some requests half a minute late and some not at all -- a turn
    // "going unheard" was the commonest thing in the log and each one cost a slot.
    // Now the session is opened once and the words arrive inside it.
    //
    // The global goes up first, because the loop reads it at the end of its first
    // beat and a session that opens with it clear would close again at once.
    s += "\tif not " + g + ".opened then\n";
    s += "\t\t" + g + ".opened = true\n";
    s += "\t\t" + g + ".openedAt = " + g + ".ticks\n";
    s += "\t\t" + g + ".retaken = false\n";
    s += "\t\t" + g + ".turnAtOpen = " + g + ".turn\n";
    s += "\t\t" + g + ".appChecked = false\n";
    s += "\t\t" + g + ".appDown = false\n";
    s += "\t\tlocal soulId = " + g + ".SoulName(" + g + ".npc)\n";
    s += "\t\tlocal qaIdx = soulId ~= nil and " + g + ".qaNpcs[soulId] or nil\n";
    s += "\t\tif qaIdx ~= nil then\n";
    s += "\t\t\t" + g + ".Disk(" + g + ".diskRead, true)\n";
    s += "\t\t\tlocal alive = " + g + ".AppAlive()\n";
    s += "\t\t\t" + g + ".Disk(" + g + ".diskRest, true)\n";
    s += "\t\t\tif not alive then\n";
    s += "\t\t\t\tlocal met = 0\n";
    s += "\t\t\t\tpcall(function()\n";
    s += "\t\t\t\t\tlocal rec = " + g + ".state and " + g + ".state.souls and " + g + ".state.souls[soulId]\n";
    s += "\t\t\t\t\tif rec ~= nil and (rec.met or 0) > 1 then met = 1 end\n";
    s += "\t\t\t\tend)\n";
                s += "\t\t\t\t" + g + ".active = false\n";
                s += "\t\t\t\t" + g + ".opened = false\n";
                s += "\t\t\t\t" + g + ".qaActive = true\n";
                s += "\t\t\t\tlocal qaState = " + g + ".QaComputeState(soulId, " + g + ".npc)\n";
                s += "\t\t\t\tlocal _, qaTarget, qaMsg = " + g + ".QaFindTargetGiver(soulId)\n";
                s += "\t\t\t\tpcall(function() Variables.SetGlobal(" + g + ".qaNpcVar, qaIdx) end)\n";
                s += "\t\t\t\tpcall(function() Variables.SetGlobal(" + g + ".qaMetVar, met) end)\n";
                s += "\t\t\t\tpcall(function() Variables.SetGlobal(" + g + ".qaStateVar, qaState) end)\n";
                s += "\t\t\t\tpcall(function() Variables.SetGlobal(" + g + ".qaTargetVar, qaTarget or 0) end)\n";
                s += "\t\t\t\tlocal qaDrunk = " + g + ".QaIsDrunk(soulId, " + g + ".npc)\n";
                s += "\t\t\t\tif " + g + ".NpcStop ~= nil and " + g + ".npcOrders ~= nil and " + g + ".npcOrders[soulId] ~= nil then pcall(" + g + ".NpcStop, " + g + ".npc) end\n";
                s += "\t\t\t\tpcall(function() Variables.SetGlobal(" + g + ".qaMsgVar, qaMsg or 0) end)\n";
                s += "\t\t\t\tpcall(function() Variables.SetGlobal(" + g + ".qaDrunkVar, qaDrunk) end)\n";
                s += "\t\t\t\tpcall(" + g + ".QaSyncSlots, soulId)\n";
                s += "\t\t\t\t" + g + ".Talking(true)\n";
                s += "\t\t\t\t" + g + ".Attempt(" + g + ".npc, " + g + ".user)\n";
                s += "\t\t\t\tpcall(" + g + ".QaWatch)\n";
                s += "\t\t\t\t" + g + ".Log(\"BRIDGE qa start npc=\" .. tostring(soulId) .. \" idx=\" .. tostring(qaIdx) .. \" met=\" .. tostring(met) .. \" state=\" .. tostring(qaState) .. \" drunk=\" .. tostring(qaDrunk))\n";
                s += "\t\t\t\treturn\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tpcall(function() Variables.SetGlobal(" + g + ".qaNpcVar, 0) end)\n";
    s += "\t\t" + g + ".Talking(true)\n";
    s += "\t\t" + g + ".Attempt(" + g + ".npc, " + g + ".user)\n";
    s += "\tend\n";
    s += "\n";
    // The disk, opened for reading once the dialogue is up (Begin says why not sooner),
    // or after three ticks regardless, which is when the camera is pushed for a dialogue
    // that has not come up by itself. Nothing below can read a turn or the heartbeat
    // before this, so the step ends here until it has happened.
    s += "\tif not " + g + ".diskOn then\n";
    s += "\t\tif not " + g + ".InDialog() and " + g + ".ticks - " + g + ".openedAt < 3 then return end\n";
    s += "\t\t" + g + ".diskOn = true\n";
    s += "\t\t" + g + ".Disk(" + g + ".diskRead)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE dialogue up \" .. string.format(\"%.1f\", " + g + ".Now() - (" + g +
         ".beganAt or 0)) .. \"s after begin, \" .. (" + g + ".ticks - " + g + ".openedAt) ..\n";
    s += "\t\t\t\" ticks in, in dialog \" .. tostring(" + g + ".InDialog()))\n";
    s += "\tend\n";
    s += "\n";
    // Whether anybody is going to answer. The app's heartbeat is looked for once, a
    // couple of ticks in so the caption road is up to carry the answer; and if it was
    // there and no first line comes all the same, the backstop says the app did not answer
    // in time. Either way the mod's own line is said in the other party's place and closes
    // the conversation when read (@end), so the player is never held by somebody silent.
    s += "\tif " + g + ".appDown then return end\n";
    s += "\tif not " + g + ".appChecked and " + g + ".ticks - " + g + ".openedAt >= 2 then\n";
    s += "\t\t" + g + ".appChecked = true\n";
    s += "\t\tif not " + g + ".AppAlive() then\n";
    s += "\t\t\t" + g + ".AppDown(\"no heartbeat beside the turn files\")\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif " + g + ".turn == " + g + ".turnAtOpen and not " + g + ".streaming and\n";
    s += "\t\t\t" + g + ".ticks - " + g + ".openedAt > " + g + ".appTicks then\n";
    s += "\t\t" + g + ".AppDown(\"no first line in \" .. (" + g + ".appTicks * 0.4) .. \"s\", " + g + ".appBusyLine)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\n";
    s += "\tif " + g + ".opened and not " + g + ".InDialog() and\n";
    s += "\t\t\t" + g + ".ticks - " + g + ".openedAt >= 3 then\n";
    s += "\t\t" + g + ".PushCamera()\n";
    s += "\tend\n";
    s += "\n";
    // In a dialogue, but not ours (emit.hpp kNoBeatTicks; bugs.txt 22 Nov 2026): the
    // session was asked for while the game's own Talk was still playing its last line out,
    // and the engine kept that one up and never began ours -- no twin, no beat, the app's
    // lines captioned over it and the menu never drawn. The old talk is cut (InterruptDialogs,
    // which takes IsInDialog down in the same call) and ours asked for again, once; the
    // clocks start over from here.
    s += "\tif " + g + ".opened and " + g + ".InDialog() and " + g + ".beats == 0 and not " + g + ".retaken and " + g + ".convMode ~= \"tier1_voice\" and\n";
    s += "\t\t\t" + g + ".ticks - " + g + ".openedAt >= " + std::to_string(kNoBeatTicks) + " then\n";
    s += "\t\t" + g + ".retaken = true\n";
    s += "\t\t" + g + ".Log(\"BRIDGE opened but no beat in \" .. ((" + g + ".ticks - " + g + ".openedAt) * 0.4) ..\n";
    s += "\t\t\t\"s: the dialogue up is not ours (the game's talk still playing out); cut, and ours asked for again\")\n";
    s += "\t\tpcall(function() player.human:InterruptDialogs() end)\n";
    s += "\t\tlocal npc, user = " + g + ".npc, " + g + ".user\n";
    s += "\t\tif npc ~= nil and user ~= nil then\n";
    s += "\t\t\t" + g + ".Call(\"RequestDialog again\", function()\n";
    s += "\t\t\t\treturn npc.actor:RequestDialog(user.id, " + g + ".metarole, false, true, false)\n";
    s += "\t\t\tend)\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".openedAt = " + g + ".ticks\n";
    s += "\t\t" + g + ".pushed = false\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\n";
    // A session that opens and never beats is the one failure that traps the player:
    // the graph rests somewhere it will not leave, and because a focused dialogue takes
    // movement away, walking off -- the only exit the player has -- cannot happen
    // either. It was measured: a nested decision with no Autoselect waited two and a
    // half minutes for a choice out of a menu with no entries.
    //
    // A beat is a few seconds, so nothing at all after this long is not slowness. The
    // way out has to come from here, since every other exit waits on a beat.
    //
    // Not while a line is on screen or the menu is held for its voice, and counted from the
    // last line played: Father Adam's lead (bugs.txt 20 Nov 2026) said its two lines before
    // the first beat -- the greeting and a 423-character offer, forty seconds of voice --
    // and was cut at fifteen as stuck, the player dropped to the autosave's black screen
    // with no menu. A line being read or spoken is the graph moving, not resting.
    s += "\tif " + g + ".beats == 0 and " + g + ".InDialog() and not " + g + ".menuHeld and " + g + ".convMode ~= \"tier1_voice\" and\n";
    s += "\t\t\t" + g + ".ticks >= " + g + ".hold and\n";
    s += "\t\t\t" + g + ".ticks - math.max(" + g + ".openedAt, " + g + ".playedAt) > " + g + ".stuckTicks then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE open but never beat, the graph is stuck\")\n";
    s += "\t\t" + g + ".Leave(\"graph never beat\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\n";
    // Nothing replaces a line until it has had its time on screen. This is the whole
    // of the pacing now: the writer holds the next turn back until it sees this one
    // reach the screen, and this holds the screen until the words have been read.
    s += "\t" + g + ".QuestExpire()\n";
    // Henry's line, held for his voice: let go when the app has not said in time.
    s += "\t" + g + ".HenryExpire()\n";
    // The menu, held for the other party's voice: the same.
    s += "\t" + g + ".MenuHeldExpire()\n";
    // A long line's next page, when the voice should have reached it.
    s += "\tpcall(" + g + ".PageTick)\n";
    // Every tick and not only when a line lands, so a keyboard that was refused -- no
    // player entity yet, a map still loading -- is offered again rather than never.
    s += "\t" + g + ".TypingCheck()\n";
    // Looked for before the hold is checked rather than after, so that a turn of menu
    // options -- which is not a line and takes nothing off the screen -- is taken the
    // tick it lands and not when the player has finished reading. A spoken line that
    // arrives early waits where it is: a turn file is written once, so reading it again
    // next tick costs a file read and nothing else.
    s += "\tlocal words = " + g + ".Fetch(" + g + ".turn + 1)\n";
    s += "\tif words == nil then return end\n";
    s += "\tif " + g + ".ticks < " + g + ".hold and not string.match(words, \"^@opt%s\") then return end\n";
    s += "\t" + g + ".Say(" + g + ".turn + 1, words)\n";
    // The rows that follow a line are a turn file each, and the app writes them in the
    // same breath as the line (0.2s from the begin line to the fourth row, measured with
    // the fake game); taken one a tick, a written greeting's four rows took four ticks to
    // land, and the menu drew "..." for the rows still to come -- a second or two on every
    // first word with a soul (noted 5 Oct 2026). Rows are not lines and take nothing off
    // the screen, so as many as have already landed are taken in this tick. Bounded, and
    // only rows: a line behind them waits for its tick and its hold as before.
    s += "\tfor i = 1, " + g + ".menuRows do\n";
    s += "\t\tlocal rows = " + g + ".Fetch(" + g + ".turn + 1, true)\n";
    s += "\t\tif rows == nil or not string.match(rows, \"^@opt%s\") then break end\n";
    s += "\t\t" + g + ".Say(" + g + ".turn + 1, rows)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Held on the table rather than built at each arming. A timer set on a closure
    // made on the spot keeps the only reference to it inside the engine's timer, and
    // a pump armed that way was measured to run for a second or so and then stop
    // without a word -- which reads exactly like a conversation that ended by
    // itself. A field of a global table cannot be collected out from under us.
    s += "function " + g + ".Tick()\n";
    s += "\tpcall(" + g + ".Pump)\n";
    s += "\tpcall(" + g + ".WatchArm, \"pump\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Pump()\n";
    s += "\tif not " + g + ".active then return end\n";
    s += "\t" + g + ".ticks = " + g + ".ticks + 1\n";
    // Says the loop is alive while it has nothing else to report, so a stop can be
    // told apart from a wait.
    // And every tick for the first few after a conversation opens, with the engine's
    // clock, since kcd.log has no times of its own and the opening is where a first
    // line's wait is. These are what showed the ticks running on time (+0.4, +0.8, +1.2 s)
    // and the first line taken at the third while the app spoke it 6 s later: the wait
    // was the app's, reading the soul's sheet into the model before it looked at the log
    // again (Session::greet), not a timer firing late (12 Oct 2026).
    s += "\tif " + g + ".ticks % 10 == 0 or (" + g + ".opened and " + g + ".ticks - " + g +
         ".openedAt <= 5) then\n";
    s += "\t\t" + g + ".Log(\"pump tick \" .. " + g + ".ticks .. \" turn=\" .. " + g +
         ".turn ..\n";
    s += "\t\t\t\" +\" .. string.format(\"%.1f\", " + g + ".Now() - (" + g +
         ".beganAt or 0)) .. \"s\" ..\n";
    // Whether a dialogue is running at all, which nothing else here can answer. The
    // beat count says the loop is turning and this says the session is up, and a run
    // where they disagree is worth being able to see.
    s += "\t\t\t\" indialog=\" .. tostring(" + g + ".InDialog()) ..\n";
    s += "\t\t\t\" gap=\" .. string.format(\"%.1f\", " + g + ".gap) ..\n";
    s += "\t\t\t\" face=\" .. " + g + ".face)\n";
    s += "\tend\n";
    s += "\tlocal ok, err = pcall(" + g + ".Step)\n";
    s += "\tif not ok then " + g + ".Log(\"pump raised \" .. tostring(err)) end\n";
    s += "\tpcall(" + g + ".SayHintRefresh)\n";
    // Re-armed even when the step raised. A single bad turn should cost that turn
    // and not the conversation. While waiting on a streaming reply (not choosing), poll
    // Step() at 100ms sub-ticks so @lip cues arrive ~4x faster without changing M.ticks cadence.
    s += "\tif " + g + ".active then\n";
    s += "\t\tif not " + g + ".choosing then\n";
    s += "\t\t\tlocal gen = " + g + ".ticks\n";
    s += "\t\t\tfor _, ms in ipairs({ 100, 200, 300 }) do\n";
    s += "\t\t\t\tpcall(function() Script.SetTimer(ms, function()\n";
    s += "\t\t\t\t\tif " + g + ".active and not " + g + ".choosing and " + g + ".ticks == gen then\n";
    s += "\t\t\t\t\t\tpcall(" + g + ".Step)\n";
    s += "\t\t\t\t\tend\n";
    s += "\t\t\t\tend) end)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tlocal armed = pcall(function() Script.SetTimer(400, " + g + ".Tick) end)\n";
    s += "\t\tif not armed then " + g + ".Log(\"Script.SetTimer refused, pump stops here\") end\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Named in the beat's ExitScript, so it runs each time round the loop. It decides
    // nothing about what is said -- the words are on their own clock now -- and exists
    // to say the loop is still turning and to notice a player who has gone while it
    // was turning.
    //
    // It is also the only thing that will report a beat that finishes instantly. A
    // wordless response is supposed to take its ReferenceLength; if that turns out to
    // be ignored, the beat count in the log climbs at the frame rate and says so.
    s += "function " + g + ".Beat()\n";
    s += "\t" + g + ".beats = " + g + ".beats + 1\n";
    // A session outliving its conversation has nothing to hold it open for. Clearing
    // the global again is cheap and covers the case where the pump stopped without
    // getting to it.
    s += "\tif not " + g + ".active then\n";
    s += "\t\t" + g + ".Talking(false)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif not " + g + ".Near() then\n";
    s += "\t\t" + g + ".Leave(\"walked off\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // The one thing that could go badly wrong here is a beat that takes no time, and it
    // has happened: a wordless response ignores ReferenceLength, so before StartDelay
    // was put on it the loop came round every 0.06s and this counter reached 1032 in a
    // 69-second conversation. Nothing on screen said so. A graph spinning at the frame
    // rate is also how an earlier design hung the process hard enough to need killing.
    // At a beat every few seconds the limit below is hours of talking, and at the frame
    // rate it is a couple of minutes.
    s += "\tif " + g + ".beats > " + g + ".beatLimit then\n";
    s += "\t\t" + g + ".Leave(\"beats ran away, \" .. " + g + ".beats .. \" of them\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // Every one of them, not every fifth. A beat lasts seconds, so this is not noise,
    // and a run where the first three went unlogged is indistinguishable from a
    // session that never opened -- which cost a whole test run to work out.
    s += "\t" + g + ".Log(\"BRIDGE beat \" .. " + g + ".beats .. \" turn=\" .. " + g +
         ".turn)\n";
    // This boundary is the one the menu sequence is entered on when the code is up and
    // no quest beat is in the way: the last Beat() until the player picks. Whether or not
    // the menu is still waited for: a draw the watchdog below made before the engine had
    // the menu up (MenuMissed) was thrown away with the step into this sequence, and this
    // boundary is the one to draw over.
    s += "\tif " + g + ".choosing and " + g + ".face == " + g + ".chooseCode and " + g +
         ".questCode == 0 then\n";
    s += "\t\tif not " + g + ".menuWait then " + g + ".Log(\"BRIDGE menu boundary after the early draw, drawn again\") end\n";
    s += "\t\t" + g + ".menuDrawn = 0\n";
    s += "\t\t" + g + ".MenuEntered()\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".ExpireSpeak()\n";
    s += "end\n";
    s += "\n";
    // The far branch of the same decision, so this is the session actually closing
    // rather than us asking it to. Worth its own line in the log: the gap between
    // asking and this is how long the graph took to notice, and a conversation that
    // ends any other way -- crash, interrupt, the loop stopping on its own -- is one
    // where this never appears.
    s += "function " + g + ".OnClosed()\n";
    s += "\t" + g + ".opened = false\n";
    s += "\t" + g + ".pushed = false\n";
    s += "\t" + g + ".Log(\"BRIDGE session closed after \" .. " + g + ".beats .. \" beats\")\n";
    s += "end\n";
    s += "\n";
    // Everything that ends a conversation comes through here, so there is one place
    // that both stops the pump and lets the session go.
    s += "function " + g + ".Leave(why)\n";
    s += "\tif not " + g + ".active then return end\n";
    s += "\t" + g + ".SetConvMode(\"none\", why)\n";
    s += "\tpcall(" + g + ".StateEnd)\n";
    // A line still being written is not going to be finished for anybody.
    s += "\t" + g + ".streaming = false\n";
    // And a close the app asked for is spent, whichever way the conversation ended.
    s += "\t" + g + ".ending = false\n";
    s += "\t" + g + ".voiced = false\n";
    s += "\t" + g + ".spoken = false\n";
    s += "\t" + g + ".henryUntil = 0\n";
    // Nor is a menu going to be drawn, or a pick answered. A say slot still live is told
    // to the app (say stop), which stops listening.
    s += "\tif " + g + ".saying then " + g + ".SayStop(\"conversation over\") end\n";
    s += "\t" + g + ".SayReset()\n";
    s += "\t" + g + ".menuSpoken = false\n";
    s += "\t" + g + ".choosing = false\n";
    s += "\t" + g + ".menuWait = false\n";
    s += "\t" + g + ".menuUp = false\n";
    s += "\t" + g + ".menuToken = " + g + ".menuToken + 1\n";
    // The hint under the menu goes with the menu; and the engine's list of actions goes
    // with the dialogue, so the next conversation hands it over again.
    s += "\t" + g + ".SayHint(false)\n";
    s += "\t" + g + ".sayHintPushed = false\n";
    s += "\t" + g + ".sayHintControl = nil\n";
    // Before the caption is emptied below, so the typed line goes with it, and before
    // anything else so that a keyboard is never left owning w and space after the camera
    // has given movement back.
    s += "\t" + g + ".TypingClose()\n";
    s += "\t" + g + ".Talking(false)\n";
    s += "\t" + g + ".Face(\"idle\")\n";
    // The borrowed mouth too, or the face stays on the clip's last frame after the talk.
    s += "\tpcall(" + g + ".LipStop, \"conversation over\")\n";
    s += "\t" + g + ".lipKey = nil\n";
    s += "\t" + g + ".lipQueue = {}\n";
    s += "\t" + g + ".lipPieced = false\n";
    s += "\t" + g + ".cutShort = false\n";
    s += "\t" + g + ".menuHeld = false\n";
    s += "\t" + g + ".qaReturnIdx = 0\n";
    s += "\t" + g + ".qaReturnSoul = nil\n";
    s += "\t" + g + ".qaReturnDrunk = 0\n";
    // A beat still waiting to play is not going to now, and a code left up would gate
    // every face of the next conversation.
    s += "\tif " + g + ".questCode ~= 0 or #" + g + ".questQueue > 0 then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE quest left with code=\" .. " + g + ".questCode ..\n";
    s += "\t\t\t\" queued=\" .. #" + g + ".questQueue)\n";
    s += "\tend\n";
    s += "\t" + g + ".questQueue = {}\n";
    s += "\t" + g + ".SetQuestCode(0)\n";
    // Given back here for the same reason the caption is: this is the only way out, so the
    // setting is never raised for longer than a conversation, and the next level load is
    // never the one that pays for it.
    s += "\t" + g + ".Disk(" + g + ".diskRest)\n";
    s += "\t" + g + ".diskOn = false\n";
    s += "\tpcall(" + g + ".FramesRest)\n";
    // Given back on the way out, and this is the only way out, so the game's captions are
    // never hidden for longer than a conversation. A run that ends without passing through
    // here leaves them hidden until the next launch rebuilds the UI, which is a great deal
    // better than the reverse bargain.
    //
    // On the caption road our own element is emptied first, which takes it down (Write),
    // so the last line of the conversation does not stay up over whatever the game next
    // has to say.
    s += "\tif " + g + ".mode == \"caption\" then\n";
    s += "\t\t" + g + ".shown = \"\"\n";
    s += "\t\t" + g + ".above = \"\"\n";
    s += "\t\t" + g + ".Write(\"\")\n";
    s += "\tend\n";
    s += "\t" + g + ".Caption(true)\n";
    s += "\t" + g + ".Log(\"BRIDGE left, \" .. why .. \", \" ..\n";
    s += "\t\tstring.format(\"%.1f\", " + g + ".gap) .. \"m away\")\n";
    // The loop only reads the global at the end of a beat, so a player who has
    // already turned away would stand in the camera until this one finishes. This is
    // the watchdog for that, and for a beat that never finishes at all.
    s += "\tpcall(function() Script.SetTimer(" + g + ".cutDelay, " + g + ".Cut) end)\n";
    s += "end\n";
    s += "\n";
    // Everything the engine passes to Lua while a conversation is open, said out loud in
    // the log, since it is the only measurement of what input survives a dialogue that
    // owns the HUD.
    //
    // Returns true for an action that was ours and is not to reach the shipped handler:
    // the keys of the typing maps, which exist only in this mod's XML and mean nothing
    // to the game.
    s += g + ".skipLineAt = -1\n";
    s += g + ".skipLineDebounce = " + health_text(kSkipLineDebounceSeconds) + "\n";
    s += "function " + g + ".OnPlayerAction(action, activation, value)\n";
    // First and unconditionally, since the maps are ours by name whether or not a
    // conversation is up, and a stray F9 between conversations should do nothing at all
    // rather than reach the game as an action it has never heard of.
    s += "\tif string.sub(tostring(action), 1, 6) == \"mtype_\" then\n";
    s += "\t\treturn " + g + ".Typed(action, activation)\n";
    s += "\tend\n";
    s += "\tif action == \"minspect\" then\n";
    s += "\t\tif activation == \"press\" and not " + g + ".active and not " + g + ".InDialog() and " + g + ".spotArmed ~= nil then\n";
    s += "\t\t\tpcall(" + g + ".SpotKey)\n";
    s += "\t\t\treturn true\n";
    s += "\t\tend\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    // The talk button, from the same toggle map: ours by name too.
    s += "\tif action == \"mtalk\" then\n";
    s += "\t\treturn " + g + ".SayTalk(activation)\n";
    s += "\tend\n";
    // The ray-picker debug tool: LB + A toggles, A logs while active.
    s += "\tif action == \"mray_lb\" or action == \"mray_a\" then\n";
    s += "\t\treturn " + g + ".RayAction(action, activation)\n";
    s += "\tend\n";
    // Stick-throwing & Mutt fetch mode (entered only via Mutt's Play fetch prompt): LMB/RT draws & throws, RMB/LT cancels, E/A takes, X/B exits.
    s += "\tif action == \"mstick_throw\" or action == \"mstick_cancel\" or action == \"mstick_exit\" or action == \"mstick_take\" then\n";
    s += "\t\treturn " + g + ".StickAction(action, activation)\n";
    s += "\tend\n";
    s += "\tif action == \"mdance_stop\" or action == \"mdance_stop_tap\" then\n";
    s += "\t\tif " + g + ".activeDance ~= nil and (activation == \"hold\" or (action == \"mdance_stop_tap\" and activation == \"press\")) then\n";
    s += "\t\t\t" + g + ".StopActiveDance(\"player_input\")\n";
    s += "\t\t\treturn true\n";
    s += "\t\tend\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\tif action == \"mbfly_lower\" and " + g + ".BflyAction ~= nil then\n";
    s += "\t\treturn " + g + ".BflyAction(action, activation)\n";
    s += "\tend\n";
    s += "\tif string.sub(tostring(action), 1, 4) == \"map_\" and " + g + ".AutopilotOnAction ~= nil then\n";
    s += "\t\treturn " + g + ".AutopilotOnAction(action, activation, value)\n";
    s += "\tend\n";
    // The skip button in a dialogue of the game's own that the app is voicing (a holder's
    // Talk, Father Ernest's reading of the letter: voicedTalk). The game ends its row on
    // the press and shows the next, whose voice marker then queued behind the line still
    // being spoken, so a player tapping through four rows heard all four in a row after
    // the last tap (bugs.txt 5 and 8 Nov 2026; the 5 Nov fix was in the app, for a skip
    // it had been told of, and here nothing told it). A marker of its own, "skipped line",
    // since the game's skip is of one Response: a row of a voiced Talk is Henry's line and
    // then theirs (voiced_sequences), and a tap through Henry's shows theirs, which is
    // still to be heard. Until 18 Nov 2026 this wrote the session's marker, and the app
    // hushed the whole queue and the mod dropped the whole mouth queue with it, so a
    // player who tapped through Henry's opening line heard nothing of Paul's answer and
    // saw his lips still (bugs.txt 18 Nov 2026, Paul and Elsbeth; the same with Father
    // Adam and Brother Thomas in the same log). Now the mouth armed stops and the next
    // queued is armed in its place (LipNext), and the app drops the one line it is
    // speaking (Speaker::hush_line). On the press, as the game takes it.
    //
    // Once a press (skipLineAt; bugs.txt 19 Nov 2026, Brother Thomas silent after a skip):
    // one tap of the key arrives as both of the button actions above, dialog_cancel and
    // dialog_skip, in the same frame, and each was taken for a skip of its own -- the
    // first dropped Henry's line, the second dropped Thomas's answer the moment it was
    // armed (the app's log of 18 Nov: two "skipped a line" at the same millisecond, then a
    // 10.8 s line dropped 0.2 s after it started). A second action within skipLineDebounce
    // seconds of the first is the same tap, and says nothing.
    s += "\tif not " + g + ".active then\n";
    s += "\t\tif (" + g + ".voicedTalk or " + g + ".bakedShowing) and " + g + ".buttonActions[action] == true and activation == \"press\" then\n";
    s += "\t\t\tlocal now = " + g + ".Now()\n";
    s += "\t\t\tif " + g + ".skipLineAt >= 0 and now - " + g + ".skipLineAt < " + g + ".skipLineDebounce then return false end\n";
    s += "\t\t\t" + g + ".skipLineAt = now\n";
    // The Talk's line in our caption with a page still to come (TalkLine): the tap turns
    // it and is kept from the game, whose skip would end the row under it. The same road
    // the session's tap takes (LineSkip, bugs.txt 19 Nov 2026).
    s += "\t\t\tif " + g + ".talkCaption and " + g + ".LineSkip() then return true end\n";
    s += "\t\t\tif " + g + ".bakedShowing then\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE skipped baked line\")\n";
    s += "\t\t\t\t" + g + ".LineCut()\n";
    s += "\t\t\t\tpcall(" + g + ".BakedLipStop, \"skipped\")\n";
    s += "\t\t\t\t" + g + ".bakedLineGen = " + g + ".bakedLineGen + 1\n";
    s += "\t\t\t\t" + g + ".BakedCaptionNext(" + g + ".bakedLineGen, true)\n";
    s += "\t\t\t\treturn false\n";
    s += "\t\t\tend\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE skipped line\")\n";
    s += "\t\t\t" + g + ".LineCut()\n";
    s += "\t\t\tpcall(" + g + ".LipStop, \"skipped\")\n";
    s += "\t\t\t" + g + ".lipKey = nil\n";
    s += "\t\t\t" + g + ".LipNext()\n";
    s += "\t\tend\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"action \" .. tostring(action) .. \" \" .. tostring(activation))\n";
    // The pad's A (or the mouse button) with the keyboard open from the menu: the line
    // goes, as Enter sends it. The typing map binds it under the engine's own name, since
    // the engine's map is silenced while ours is up; outside say-mode it is nobody's.
    // With the voice slot open the engine's own A is also the row under the highlight,
    // which resolves the decision a moment after this: the words heard go first, and the
    // pick that follows finds the round over (Picked, menuSpoken).
    s += "\tif action == \"dialog_confirm\" then\n";
    s += "\t\tif " + g + ".saying and activation == \"press\" then pcall(" + g + ".SaySend) end\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    // On the way down rather than the way up, so the button answers while it is still
    // held. A hold repeats, and release follows every press, but Leave only does its
    // work once.
    s += "\tif " + g + ".buttonActions[action] ~= true then return false end\n";
    // The engine's own hold is ignored; a press starts a clock of our own and a release
    // stops it. One press of B arrives twice over, under both names, so everything here
    // has to survive being run again for the same button: the second press finds the
    // clock already started, and the second release finds the tap already spent.
    s += "\tif activation == \"press\" then\n";
    s += "\t\t" + g + ".down = true\n";
    s += "\t\t" + g + ".pending = " + g + ".pending + 1\n";
    s += "\t\tpcall(function() Script.SetTimer(" + g + ".holdMillis, " + g + ".Held) end)\n";
    s += "\telseif activation == \"release\" and " + g + ".down then\n";
    s += "\t\t" + g + ".down = false\n";
    // A tap in say-mode is the line's: cleared, or with nothing in it the menu brought
    // back. Nothing to skip then anyway, with no line of the other party's playing.
    s += "\t\tif " + g + ".saying then pcall(" + g + ".SayBack) else " + g + ".Skip() end\n";
    s += "\tend\n";
    // Watched, not taken: the game's own dialogue still wants its skip.
    s += "\treturn false\n";
    s += "end\n";
    s += "\n";
    // Fires for a press that has not been let go of yet.
    s += "function " + g + ".Held()\n";
    // Counted down first and unconditionally, so a timer arriving while nothing is going
    // on cannot leave the count standing high enough to swallow a real hold later.
    s += "\tif " + g + ".pending > 0 then " + g + ".pending = " + g + ".pending - 1 end\n";
    // Not the last timer outstanding, so a later press armed one after this and this one
    // has no business ending anything -- see pending above.
    s += "\tif " + g + ".pending > 0 then return end\n";
    s += "\tif not " + g + ".active then return end\n";
    s += "\tif not " + g + ".down then return end\n";
    s += "\t" + g + ".down = false\n";
    s += "\t" + g + ".Leave(\"asked to go\")\n";
    s += "end\n";
    s += "\n";
    // A tap of the skip button (B, or space) on the other party's line. The marker is the
    // app's cue to hush its voice, and -- for a reply still being written (streaming) -- to
    // stop the model and end the reply at what the screen had, which lands as the turn
    // that finishes the line (Say, cutShort): no mouth for it, no wait on it, the menu.
    //
    // A line in pages (bugs.txt 19 Nov 2026): the tap turns to the next page first, and
    // only on the last is the line cut short (LineSkip); a line cut short settles on its
    // last page (LineCut), so the caption stops turning under the menu.
    s += "function " + g + ".Skip()\n";
    s += "\tif " + g + ".LineSkip() then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE skipped turn=\" .. " + g + ".turn)\n";
    s += "\t" + g + ".hold = 0\n";
    s += "\t" + g + ".Speak(0)\n";
    s += "\tif " + g + ".streaming then " + g + ".cutShort = true end\n";
    s += "\t" + g + ".LineCut()\n";
    // The borrowed mouth comes off and the menu it was holding comes up, as the game's
    // own skip ends a line: the player has heard enough of it. The pieces of a reply still
    // to be spoken go with it: the player has heard enough of all of it.
    s += "\tif " + g + ".lipEnt ~= nil or " + g + ".menuHeld or #" + g + ".lipQueue > 0 then\n";
    s += "\t\tpcall(" + g + ".LipStop, \"skipped\")\n";
    s += "\t\t" + g + ".lipKey = nil\n";
    s += "\t\t" + g + ".lipQueue = {}\n";
    s += "\t\tpcall(" + g + ".MenuRelease, \"skipped\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // ---- Typing a reply -------------------------------------------------------------
    //
    // Once, at start-up. LoadFromXML is additive -- it creates each <actionmap> it finds
    // and leaves defaultProfile.xml alone -- and was measured to succeed before any level
    // is loaded. Both maps start off; a conversation turns the toggle on and typing turns
    // the keys on.
    s += "function " + g + ".LoadTyping()\n";
    s += "\tif " + g + ".typingLoaded then return end\n";
    s += "\tif ActionMapManager == nil or ActionMapManager.LoadFromXML == nil or\n";
    s += "\t\t\tActionMapManager.EnableActionMap == nil then\n";
    s += "\t\t" + g + ".Log(\"ActionMapManager is not bound, replies cannot be typed\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal ok, err = pcall(function() ActionMapManager.LoadFromXML(" + g + ".typingXml) end)\n";
    s += "\tif not ok then\n";
    s += "\t\t" + g + ".Log(\"LoadFromXML \" .. " + g + ".typingXml .. \" raised \" .. tostring(err))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".typingLoaded = true\n";
    s += "\t" + g + ".TypingMap(" + g + ".typingToggleMap, false)\n";
    s += "\t" + g + ".TypingMap(" + g + ".typingKeysMap, false)\n";
    s += "\t" + g + ".TypingMap(" + g + ".rayMap, false)\n";
    s += "\t" + g + ".TypingMap(" + g + ".stickAimMap, false)\n";
    s += "\t" + g + ".Log(\"typing actionmaps loaded from \" .. " + g + ".typingXml)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".TypingMap(name, on)\n";
    s += "\tlocal ok, err = pcall(function() ActionMapManager.EnableActionMap(name, on) end)\n";
    s += "\tif not ok then\n";
    s += "\t\t" + g + ".Log(\"  EnableActionMap \" .. name .. \" raised \" .. tostring(err))\n";
    s += "\tend\n";
    s += "\treturn ok\n";
    s += "end\n";
    s += "\n";
    // As a conversation opens. A map made before a level has no listener entity, so
    // both are pointed at the player here, where one certainly exists -- the Warhorse
    // bind for that takes an entity id. Then F9 is armed for the conversation.
    s += "function " + g + ".TypingOpen(user)\n";
    s += "\t" + g + ".typing = false\n";
    s += "\t" + g + ".typed = \"\"\n";
    s += "\t" + g + ".words = nil\n";
    s += "\t" + g + ".said = nil\n";
    s += "\t" + g + ".cursorOn = true\n";
    s += "\t" + g + ".more = false\n";
    s += "\t" + g + ".beat = false\n";
    s += "\t" + g + ".streaming = false\n";
    s += "\t" + g + ".ending = false\n";
    s += "\t" + g + ".shift = false\n";
    s += "\t" + g + ".awaiting = false\n";
    s += "\t" + g + ".heard = false\n";
    s += "\t" + g + ".typingDismissed = false\n";
    s += "\t" + g + ".SayReset()\n";
    s += "\tif not " + g + ".typingLoaded then return end\n";
    s += "\tlocal who = user\n";
    s += "\tif who == nil or who.id == nil then who = " + g + ".Player() end\n";
    s += "\tif " + g + ".EnsureActionHook ~= nil then pcall(" + g + ".EnsureActionHook, who) end\n";
    s += "\tif who ~= nil and who.id ~= nil and ActionMapManager.SetActionListener ~= nil then\n";
    s += "\t\tfor _, name in ipairs({ " + g + ".typingToggleMap, " + g + ".typingKeysMap }) do\n";
    s += "\t\t\tlocal ok, err = pcall(function() ActionMapManager.SetActionListener(name, who.id) end)\n";
    s += "\t\t\tif not ok then\n";
    s += "\t\t\t\t" + g + ".Log(\"  SetActionListener \" .. name .. \" raised \" .. tostring(err))\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".TypingMap(" + g + ".typingToggleMap, true)\n";
    s += "end\n";
    s += "\n";
    // The keyboard's map down whenever this is called; the toggle map only once the
    // conversation is over (Leave clears `active` before calling). Choose() calls this
    // too, as each menu comes up, and the toggle map is where the talk button lives: with
    // it taken down there, no press on a menu ever reached SayTalk (30 Oct 2026). F9 in
    // the same map is ignored on a menu by Typed(), so it loses nothing by staying up.
    s += "function " + g + ".TypingClose()\n";
    s += "\t" + g + ".SetTyping(false)\n";
    s += "\t" + g + ".awaiting = false\n";
    s += "\tif " + g + ".typingLoaded and not " + g + ".active and " + g + ".spotArmed == nil then\n";
    s += "\t\t" + g + ".TypingMap(" + g + ".typingToggleMap, false)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The exclusive map up or down, and the caption told either way, since the typed
    // line is part of what it shows. Nothing else announces it: a hint used to go down
    // the notice widget the first time the keyboard opened, and landed as a line of
    // debug text in the middle of the screen at the one moment a player is being asked
    // to look at a face. The prompt and its blinking cursor are the announcement.
    s += "function " + g + ".SetTyping(on)\n";
    s += "\tif " + g + ".typing == on then return end\n";
    s += "\t" + g + ".typing = on\n";
    s += "\t" + g + ".typed = \"\"\n";
    s += "\t" + g + ".shift = false\n";
    s += "\tif on then\n";
    s += "\t\t" + g + ".rayLbDown = false\n";
    s += "\t\tif " + g + ".EnsureActionHook ~= nil then pcall(" + g + ".EnsureActionHook, " + g + ".user or " + g + ".Player()) end\n";
    s += "\tend\n";
    s += "\tif " + g + ".typingLoaded then " + g + ".TypingMap(" + g + ".typingKeysMap, on) end\n";
    s += "\t" + g + ".Log(\"BRIDGE typing \" .. (on and \"on\" or \"off\"))\n";
    // Shown, not blank, whenever the field opens or a key lands, so the cursor is there
    // to be seen the moment there is something to see it against.
    s += "\t" + g + ".cursorOn = true\n";
    s += "\tif on then " + g + ".BlinkArm() end\n";
    s += "\t" + g + ".Refresh()\n";
    s += "end\n";
    s += "\n";
    // The cursor's own timer, on for as long as typing is. Armed once and re-armed after
    // each toggle; a tick that finds typing over does nothing and arms nothing, which is
    // how it stops.
    s += "function " + g + ".BlinkArm()\n";
    s += "\tif " + g + ".blinkArmed then return end\n";
    s += "\t" + g + ".blinkArmed = true\n";
    s += "\tpcall(function() Script.SetTimer(" + g + ".blinkMillis, " + g + ".Blink) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Blink()\n";
    s += "\t" + g + ".blinkArmed = false\n";
    s += "\tif not (" + g + ".typing or " + g + ".SayVoice()) or not " + g + ".active then return end\n";
    s += "\t" + g + ".cursorOn = not " + g + ".cursorOn\n";
    s += "\t" + g + ".Refresh()\n";
    s += "\t" + g + ".BlinkArm()\n";
    s += "end\n";
    s += "\n";
    // The speaker's name in front of their words, as the nameplate reads it. Bare words
    // for a soul this mod did not name, which should not happen, since the option that
    // starts a conversation is only offered to the ones it did.
    s += "function " + g + ".Named(words)\n";
    s += "\tif " + g + ".bare or " + g + ".npcName == \"\" then return words end\n";
    s += "\treturn " + g + ".npcName .. \": \" .. words\n";
    s += "end\n";
    s += "\n";
    // The same name for the caption's speaker row, and nothing when the words are nobody's
    // (a line of the mod's own), which leaves the row undrawn.
    s += "function " + g + ".Speaker()\n";
    s += "\tif " + g + ".bare or " + g + ".npcName == \"\" then return \"\" end\n";
    s += "\treturn " + g + ".npcName\n";
    s += "end\n";
    s += "\n";
    // Whether it is Henry's turn, and the keyboard if so. Called from Say and from every
    // tick of the pump, so the conditions live here and nowhere else: a conversation is
    // up, the other party has said something, no reply is owed, and the player has not
    // asked for quiet.
    //
    // Off by default (typingAuto). The "Henry: _" prompt that opened itself after every
    // line was the early prototype's way of taking a typed reply, and it kept surfacing in
    // focused conversations where the menu is the way to answer (notes.md, 5 Oct 2026).
    // Free-form speech is to come in by another road, so the pump no longer opens the
    // keyboard on its own; F9 (Typed, mtype_toggle) still opens it by hand, and that road
    // is unchanged. The flag is left so a harness or a probe can turn the old behaviour on.
    s += "function " + g + ".TypingCheck()\n";
    s += "\tif not " + g + ".typingAuto then return end\n";
    s += "\tif not " + g + ".active or not " + g + ".typingLoaded then return end\n";
    s += "\tif " + g + ".typing or " + g + ".awaiting or " + g + ".typingDismissed then return end\n";
    s += "\tif not " + g + ".heard then return end\n";
    // Never over a menu. Choose() puts the keyboard down as it asks for the rows, but a
    // line that lands while the menu is asked for or up -- the app's canned turn after a
    // greeting, a reply that outran its rows -- comes through Heard(), which clears the
    // dismissal and finds Choose() already choosing; the next tick then opened the
    // exclusive map under the drawn rows and took the arrows and Enter before the
    // dialogue saw them (measured 5 Oct 2026: two of three roads of the first sweep lost
    // their holder row to "Henry: _").
    s += "\tif " + g + ".menuOn and " + g + ".choosing then return end\n";
    s += "\t" + g + ".SetTyping(true)\n";
    s += "end\n";
    s += "\n";
    // What the caption shows, as two rows: the text and the row over it. Not typing, that
    // is the line and whatever Said left above it. Typing, the entry takes the text row --
    // the player's name, the reply so far, and a cursor that is an underscore or its
    // width in blank by the blink timer -- and the other party's line moves up into the
    // row over it, so the player answers with the question still in view.
    // A long line in pages (notes.md 14 Oct 2026, Benesh's speech on Henry's return): the
    // caption shows roughly four lines, and a reply longer than that ran off the plate. A
    // line over pageChars is cut into pages at its sentence ends (or, failing one in reach,
    // at a word), and the pages are turned on the pump as the voice should be reaching them:
    // each page's share of a speaking time of speakRate characters a second, counted from
    // the moment the words went up, and again from the voice's first cue (PageAnchor: the
    // audio begins a second or two after the words, once the app has made it); the audio's
    // end turns to the last page whatever the clock says (PageLast). The voice itself is
    // untouched, it is one piece of audio; only the words under it move. A line being
    // streamed shows its last page, the newest words, until it is whole. Pages belong to
    // the line they were cut from: a line put up another way (Henry's own, the leave hint)
    // shows as it is.
    s += g + ".pageChars = " + std::to_string(kCaptionPageChars) + "\n";
    s += g + ".speakRate = " + std::to_string(kCaptionSpeakRate) + "\n";
    s += g + ".pages = {}\n";
    s += g + ".pagesOf = nil\n";
    s += g + ".page = 1\n";
    s += g + ".pageAt = 0\n";
    s += g + ".pageDur = {}\n";
    s += "function " + g + ".Pages(text)\n";
    s += "\tlocal pages = {}\n";
    s += "\tlocal rest = text\n";
    s += "\tlocal limit = " + g + ".pageChars\n";
    s += "\twhile #rest > limit do\n";
    s += "\t\tlocal cut = nil\n";
    s += "\t\tlocal i = 1\n";
    s += "\t\twhile true do\n";
    s += "\t\t\tlocal a, b = string.find(rest, \"[%.!%?;:]['\\\"]?%s+\", i)\n";
    s += "\t\t\tif a == nil or a > limit then break end\n";
    s += "\t\t\tcut = b\n";
    s += "\t\t\ti = b + 1\n";
    s += "\t\tend\n";
    s += "\t\tif cut == nil or cut < limit / 3 then\n";
    s += "\t\t\tlocal j = limit\n";
    s += "\t\t\twhile j > limit / 2 and string.sub(rest, j, j) ~= \" \" do j = j - 1 end\n";
    s += "\t\t\tcut = (j > limit / 2) and j or limit\n";
    s += "\t\tend\n";
    s += "\t\tlocal head = string.gsub(string.sub(rest, 1, cut), \"%s+$\", \"\")\n";
    s += "\t\tif head ~= \"\" then pages[#pages + 1] = head end\n";
    s += "\t\trest = string.gsub(string.sub(rest, cut + 1), \"^%s+\", \"\")\n";
    s += "\tend\n";
    s += "\trest = string.gsub(rest, \"%s+$\", \"\")\n";
    s += "\tif rest ~= \"\" or #pages == 0 then pages[#pages + 1] = rest end\n";
    s += "\treturn pages\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".PageSet(text, tail)\n";
    s += "\t" + g + ".pages = " + g + ".Pages(text)\n";
    s += "\t" + g + ".pagesOf = text\n";
    s += "\t" + g + ".page = tail and #" + g + ".pages or 1\n";
    s += "\t" + g + ".pageAt = " + g + ".Now()\n";
    s += "\t" + g + ".pageDur = {}\n";
    s += "\tlocal secs = #text / " + g + ".speakRate\n";
    s += "\tfor i, p in ipairs(" + g + ".pages) do " + g + ".pageDur[i] = secs * #p / math.max(#text, 1) end\n";
    s += "\tif #" + g + ".pages > 1 and not tail then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE caption in \" .. #" + g + ".pages .. \" pages (\" .. #text .. \" chars)\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Page()\n";
    s += "\tif " + g + ".pagesOf ~= " + g + ".shown then return " + g + ".shown end\n";
    s += "\treturn " + g + ".pages[" + g + ".page] or " + g + ".shown\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".PageTick()\n";
    s += "\tif " + g + ".pagesOf ~= " + g + ".shown or " + g + ".page >= #" + g + ".pages then return end\n";
    s += "\tif " + g + ".Now() - " + g + ".pageAt < (" + g + ".pageDur[" + g + ".page] or 0) then return end\n";
    s += "\t" + g + ".page = " + g + ".page + 1\n";
    s += "\t" + g + ".pageAt = " + g + ".Now()\n";
    s += "\t" + g + ".Log(\"BRIDGE caption page \" .. " + g + ".page .. \" of \" .. #" + g + ".pages)\n";
    s += "\t" + g + ".Refresh()\n";
    s += "end\n";
    s += "\n";
    // `piece`, for a reply spoken in pieces as it was written (LipPiece): the sound
    // starting is that piece's, so the caption turns to the page its first words are on,
    // and counts on from there. A line still being written shows its newest words as
    // before, whichever piece is being spoken.
    s += "function " + g + ".PageAnchor(piece)\n";
    s += "\tif " + g + ".pagesOf ~= " + g + ".shown or #" + g + ".pages < 2 or " + g + ".more then return end\n";
    s += "\tlocal at = 1\n";
    s += "\tif type(piece) == \"string\" and piece ~= \"\" then\n";
    s += "\t\tlocal head = string.sub((string.gsub(piece, \"^%s+\", \"\")), 1, 24)\n";
    s += "\t\tfor i, p in ipairs(" + g + ".pages) do\n";
    s += "\t\t\tif string.find(p, head, 1, true) ~= nil then at = i break end\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\t" + g + ".page = at\n";
    s += "\t" + g + ".pageAt = " + g + ".Now()\n";
    s += "\t" + g + ".Refresh()\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".PageLast()\n";
    s += "\tif " + g + ".pagesOf ~= " + g + ".shown or " + g + ".page >= #" + g + ".pages then return end\n";
    s += "\t" + g + ".page = #" + g + ".pages\n";
    s += "\t" + g + ".Log(\"BRIDGE caption last page with the audio's end\")\n";
    s += "\t" + g + ".Refresh()\n";
    s += "end\n";
    s += "\n";
    // ---- A line on the screen: the one road (bugs.txt 19 Nov 2026) ---------------------
    //
    // Every line either party says on screen goes through these, whichever conversation it
    // is in: the app's own (Say for theirs, Said for Henry's) or a voiced Talk of the game's
    // (a holder's menu, Brother Thomas's counsel, Father Ernest's reading: Voice, LipArm).
    // Before this the Talk's lines showed in the game's own caption, whole -- Thomas's
    // answer on marriage filled the screen -- and only the session's were paged, and the
    // skip did two different things in the two. Now:
    //
    // LineShow puts a line up in our caption, in pages (PageSet), under its speaker.
    // LineSkip is what a tap of the skip means while a line is up: a page still to come is
    // turned, and the line goes on under it (the voice is one piece of audio and is not
    // cut; the player is reading ahead of it); on the last page the tap is the line's end,
    // and the caller cuts it short as before. A line still being written (streaming) shows
    // its newest words and is not paged by hand. LineCut settles a line cut short on its
    // last page, so the caption does not go on turning under the menu that follows -- the
    // 19 Nov report: "skipping drops the user back into the interactive menu, but the
    // caption text continues updating".
    //
    // In a voiced Talk the caption is ours once the app has moved a mouth this run
    // (lipsync: its cues are arriving, so its voice is what the lines are timed to); a run
    // without the app keeps the game's own captions, since nothing of ours would know when
    // one line ends and the next begins. The game's widget is hidden for the Talk
    // (Caption false, as a session does) and given back when it ends (VoicedFrames). The
    // line shown is the one whose mouth is armed (LipArm): Henry's first, then theirs,
    // as the lines queue, so the words follow the voice. Its pages turn on a clock of
    // their own (LineTimer), since the session's pump is not running.
    s += g + ".talkCaption = false\n";
    s += g + ".lineGen = 0\n";
    s += "function " + g + ".LineShow(text, speaker)\n";
    s += "\tif " + g + ".mode ~= \"caption\" then return false end\n";
    s += "\t" + g + ".above = speaker or \"\"\n";
    s += "\t" + g + ".shown = text\n";
    s += "\t" + g + ".PageSet(text, " + g + ".active and " + g + ".more)\n";
    s += "\t" + g + ".Write(" + g + ".Display())\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".LineSkip()\n";
    s += "\tif " + g + ".pagesOf ~= " + g + ".shown or #" + g + ".pages < 2 then return false end\n";
    s += "\tif " + g + ".active and " + g + ".streaming then return false end\n";
    s += "\tif " + g + ".page >= #" + g + ".pages then return false end\n";
    s += "\t" + g + ".page = " + g + ".page + 1\n";
    s += "\t" + g + ".pageAt = " + g + ".Now()\n";
    s += "\t" + g + ".Log(\"BRIDGE skipped to caption page \" .. " + g + ".page .. \" of \" .. #" + g + ".pages)\n";
    s += "\t" + g + ".Refresh()\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".LineCut()\n";
    s += "\tif " + g + ".pagesOf ~= " + g + ".shown or " + g + ".page >= #" + g + ".pages then return end\n";
    s += "\t" + g + ".page = #" + g + ".pages\n";
    s += "\t" + g + ".pageAt = " + g + ".Now()\n";
    s += "\t" + g + ".Refresh()\n";
    s += "end\n";
    s += "\n";
    // The voiced Talk's side. TalkCaption takes the caption over for the Talk (once,
    // at its first line); TalkLine shows the line whose mouth was just armed; LineTimer
    // turns its pages; TalkCaptionDown gives the game's caption back.
    s += "function " + g + ".TalkCaption(allowNoLip)\n";
    s += "\tif " + g + ".active or " + g + ".talkCaption then return end\n";
    s += "\tif (not allowNoLip and not " + g + ".lipsync) or " + g + ".mode ~= \"caption\" then return end\n";
    s += "\t" + g + ".talkCaption = true\n";
    s += "\t" + g + ".wrote = nil\n";
    s += "\t" + g + ".shown = \"\"\n";
    s += "\t" + g + ".above = \"\"\n";
    s += "\t" + g + ".Caption(false)\n";
    s += "\t" + g + ".Plate()\n";
    s += "\t" + g + ".Log(\"BRIDGE talk caption ours: the voiced Talk's lines in pages\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".TalkLine(who, text)\n";
    s += "\tif not " + g + ".talkCaption then return end\n";
    s += "\tlocal speaker = \"\"\n";
    s += "\tif who == \"henry\" then speaker = " + g + ".playerName\n";
    s += "\telseif " + g + ".voicedSoul ~= nil then speaker = " + g + ".soulNames[" + g + ".voicedSoul] or \"\" end\n";
    s += "\tif not " + g + ".LineShow(text, speaker) then return end\n";
    s += "\tif #" + g + ".pages > 1 then " + g + ".LineTimer() end\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".LineTimer()\n";
    s += "\t" + g + ".lineGen = " + g + ".lineGen + 1\n";
    s += "\tlocal gen = " + g + ".lineGen\n";
    s += "\tlocal function tick()\n";
    s += "\t\tif gen ~= " + g + ".lineGen or " + g + ".active or not " + g + ".talkCaption then return end\n";
    s += "\t\tpcall(" + g + ".PageTick)\n";
    s += "\t\tif " + g + ".pagesOf ~= " + g + ".shown or " + g + ".page >= #" + g + ".pages then return end\n";
    s += "\t\tpcall(function() Script.SetTimer(" + std::to_string(kTalkPageTickMs) + ", tick) end)\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(" + std::to_string(kTalkPageTickMs) + ", tick) end)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".TalkCaptionDown(why)\n";
    s += "\tif not " + g + ".talkCaption then return end\n";
    s += "\t" + g + ".talkCaption = false\n";
    s += "\t" + g + ".lineGen = " + g + ".lineGen + 1\n";
    s += "\t" + g + ".shown = \"\"\n";
    s += "\t" + g + ".above = \"\"\n";
    s += "\t" + g + ".Write(\"\")\n";
    s += "\t" + g + ".Caption(true)\n";
    s += "\t" + g + ".Log(\"BRIDGE talk caption given back -- \" .. tostring(why))\n";
    s += "end\n";
    s += "\n";
    // The voice slot shows the same way, the words heard where the typed ones would be.
    s += "function " + g + ".Display()\n";
    s += "\tif not " + g + ".typing and not " + g + ".SayVoice() then return " + g + ".Page(), " + g + ".above end\n";
    s += "\tlocal over = \"\"\n";
    s += "\tif " + g + ".words ~= nil then over = " + g + ".Named(" + g + ".words) end\n";
    s += "\treturn " + g + ".playerName .. \": \" .. " + g + ".typed ..\n";
    s += "\t\t(" + g + ".cursorOn and \"_\" or " + g + ".cursorOff), over\n";
    s += "end\n";
    s += "\n";
    // The caption brought up to date with the buffer. Only the caption road shows the
    // reply as it is typed; the others get the line when Enter is pressed.
    s += "function " + g + ".Refresh()\n";
    s += "\tif " + g + ".mode ~= \"caption\" then return end\n";
    s += "\t" + g + ".Write(" + g + ".Display())\n";
    s += "end\n";
    s += "\n";
    // Enter, or a row picked. The line goes out on the log for the app, which has no other
    // way of hearing it, and the caption keeps it up as the player's own until the first
    // of the reply replaces it: in the game's caption as the game shows Henry's own lines,
    // his name on the speaker row and the words below; on the drawn and info roads as
    // "Henry: line" over the other party's place held by an ellipsis, since those have
    // one row. The hold on the previous line is released, because a player who has
    // answered it has read it.
    s += "function " + g + ".Said(line)\n";
    s += "\t" + g + ".Log(\"BRIDGE said \" .. line)\n";
    s += "\t" + g + ".VoiceLive(\"henry\", line)\n";
    s += "\tpcall(" + g + ".StateSaid, line)\n";
    s += "\t" + g + ".awaiting = true\n";
    s += "\t" + g + ".said = line\n";
    s += "\t" + g + ".SetTyping(false)\n";
    // Written, Henry's line gives way to the reply the moment it lands. Spoken, it is held
    // -- the reply waits where it is, and the camera is his -- until the app says the
    // voice is done with it (Spoken), or the reading and a grace have passed (HenryExpire).
    // A speak stretch still running is ended first, since its expiry would write the rest
    // face over his code before the graph had read it.
    s += "\tif " + g + ".voiced and line ~= \"...\" then\n";
    s += "\t\t" + g + ".speakUntil = 0\n";
    s += "\t\t" + g + ".henryUntil = " + g + ".ticks + math.ceil(" + g + ".Reading(line) / 0.4) + " + g + ".spokenGraceTicks\n";
    s += "\t\t" + g + ".hold = " + g + ".henryUntil\n";
    s += "\t\t" + g + ".SetFaceCode(" + g + ".henryCode)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".hold = 0\n";
    s += "\tend\n";
    s += "\tif " + g + ".mode == \"caption\" then\n";
    s += "\t\t" + g + ".LineShow(line, " + g + ".playerName)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".above = " + g + ".playerName .. \": \" .. line\n";
    s += "\t\t" + g + ".shown = " + g + ".Named(\"...\")\n";
    s += "\t\t" + g + ".Show(" + g + ".shown, 3)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // One key of the typing maps. Always true: these actions are ours by name and the
    // game has no handler for them.
    s += "function " + g + ".Typed(action, activation)\n";
    s += "\tif action == \"minspect\" then\n";
    s += "\t\tif activation == \"press\" and not " + g + ".active and " + g + ".spotArmed ~= nil then\n";
    s += "\t\t\tpcall(" + g + ".SpotKey)\n";
    s += "\t\t\treturn true\n";
    s += "\t\tend\n";
    s += "\t\treturn false\n";
    s += "\tend\n";
    s += "\tif action == \"mtype_toggle\" then\n";
    // The runner's answer to a rebaseline step (see AutoAck) comes down this key.
    s += "\t\tif activation == \"press\" and " + g + ".auto ~= nil and " + g + ".auto.awaitAck then\n";
    s += "\t\t\tpcall(" + g + ".AutoAck, \"F9\")\n";
    s += "\t\t\treturn true\n";
    s += "\t\tend\n";
    // Out of a conversation the toggle is the leave key, live only while Henry stands at a
    // leave's or a return's place with the thing on him (SpotArm).
    s += "\t\tif activation == \"press\" and not " + g + ".active and " + g + ".spotArmed ~= nil then\n";
    s += "\t\t\tpcall(" + g + ".SpotKey)\n";
    s += "\t\t\treturn true\n";
    s += "\t\tend\n";
    s += "\t\tif activation ~= \"press\" or not " + g + ".active then return true end\n";
    // From the menu's say row, F9 is the way back to the menu, not a dismissal that
    // would leave the conversation with neither.
    s += "\t\tif " + g + ".saying then " + g + ".SayLeave(\"toggle\") return true end\n";
    // Not while a menu is up: the keyboard's map would take the arrows and Enter from
    // it, and a line typed then has no row to be picked through. The say row is the
    // road for that.
    s += "\t\tif " + g + ".choosing then return true end\n";
    s += "\t\tif " + g + ".typing then\n";
    s += "\t\t\t" + g + ".typingDismissed = true\n";
    s += "\t\t\t" + g + ".SetTyping(false)\n";
    s += "\t\telse\n";
    // By hand, so it also serves as the way back in when a reply never came.
    s += "\t\t\t" + g + ".typingDismissed = false\n";
    s += "\t\t\t" + g + ".awaiting = false\n";
    s += "\t\t\t" + g + ".SetTyping(true)\n";
    s += "\t\tend\n";
    s += "\t\treturn true\n";
    s += "\tend\n";
    s += "\tlocal key = string.sub(action, 7)\n";
    s += "\tif key == \"lshift\" or key == \"rshift\" then\n";
    s += "\t\t" + g + ".shift = (activation == \"press\")\n";
    s += "\t\treturn true\n";
    s += "\tend\n";
    s += "\tif activation ~= \"press\" and not (key == \"backspace\" and activation == \"hold\") then\n";
    s += "\t\treturn true\n";
    s += "\tend\n";
    // A key arriving after the map went down, which the engine can do for a release.
    s += "\tif not " + g + ".typing then return true end\n";
    // Enter sends. From the menu's say row (say-mode) an empty line is nothing rather
    // than nothing said.
    s += "\tif key == \"enter\" then\n";
    s += "\t\tif " + g + ".saying then " + g + ".SaySend()\n";
    s += "\t\telseif " + g + ".typed ~= \"\" then " + g + ".Said(" + g + ".typed) end\n";
    s += "\t\treturn true\n";
    s += "\tend\n";
    // The way out while the keyboard has every key: the same exit as holding the button,
    // through the one function that ends a conversation. F9 is what puts the keyboard
    // away without leaving. In say-mode escape is the pad's B: the line cleared, or with
    // nothing in it the menu back.
    s += "\tif key == \"escape\" then\n";
    s += "\t\tif " + g + ".saying then " + g + ".SayBack() else " + g + ".Leave(\"escape\") end\n";
    s += "\t\treturn true\n";
    s += "\tend\n";
    s += "\tif key == \"backspace\" then\n";
    s += "\t\t" + g + ".typed = string.sub(" + g + ".typed, 1, -2)\n";
    s += "\telse\n";
    s += "\t\tlocal ch = " + g + ".TypedChar(key)\n";
    s += "\t\tif ch ~= nil then " + g + ".typed = " + g + ".typed .. ch end\n";
    s += "\tend\n";
    s += "\t" + g + ".cursorOn = true\n";
    s += "\t" + g + ".Refresh()\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    // The character a key name stands for under the shift state, or nil for a key that is
    // not one (a US layout, by hand; see typedPlain and typedShifted).
    s += "function " + g + ".TypedChar(key)\n";
    s += "\tif " + g + ".shift and " + g + ".typedShifted[key] then return " + g + ".typedShifted[key] end\n";
    s += "\tif " + g + ".typedPlain[key] then return " + g + ".typedPlain[key] end\n";
    s += "\tif #key == 1 then return " + g + ".shift and string.upper(key) or key end\n";
    s += "\treturn nil\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Cut()\n";
    // A conversation started since this was armed is not the one it was armed for.
    s += "\tif " + g + ".active then return end\n";
    // Stood down by the graph reporting its own close, which is the ordinary way out and
    // the one that leaves nothing to force. IsInDialog can still be true behind it,
    // through the fade.
    s += "\tif not " + g + ".opened then return end\n";
    s += "\tif not " + g + ".InDialog() and (key == nil or string.find(key, \"_self_\", 1, true) ~= nil or string.find(key, \"_hail\", 1, true) ~= nil or string.find(key, \"_street\", 1, true) ~= nil or string.find(key, \"_stall_\", 1, true) ~= nil or string.find(key, \"_alms_thanks\", 1, true) ~= nil) then return end\n";
    // Tried in turn, because human carries both and only the plural is known to take no
    // arguments -- the singular raises when called bare, which is all this ever did. A
    // call that returns without ending the session is not a call that worked, so the
    // session itself is the test rather than the absence of an error.
    s += "\tlocal tries = { \"InterruptDialogs\", \"InterruptDialog\" }\n";
    s += "\tfor i = 1, #tries do\n";
    s += "\t\tlocal name = tries[i]\n";
    s += "\t\tlocal ok, err = pcall(function() player.human[name](player.human) end)\n";
    s += "\t\tif not ok then\n";
    s += "\t\t\t" + g + ".Log(\"  \" .. name .. \" raised \" .. tostring(err))\n";
    s += "\t\telseif " + g + ".InDialog() then\n";
    s += "\t\t\t" + g + ".Log(\"  \" .. name .. \" returned but the session is still up\")\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".Log(\"  \" .. name .. \" cut a session that outlived the conversation\")\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Talking(on)\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tVariables.SetGlobal(" + g + ".talkVar, on and 1 or 0)\n";
    s += "\tend)\n";
    s += "\tif not ok then " + g + ".Log(\"  SetGlobal raised \" .. tostring(err)) end\n";
    s += "end\n";
    s += "\n";
    // The graph only reads the face global when Autoselecting the next beat, so a
    // call here is a request for the following loop, not an instant clip. Speak is
    // the exception that also arms a tick deadline; Face() is the held expression.
    s += "function " + g + ".SetFaceCode(code)\n";
    s += "\t" + g + ".face = code\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tVariables.SetGlobal(" + g + ".faceVar, code)\n";
    s += "\tend)\n";
    s += "\tif not ok then " + g + ".Log(\"  SetGlobal face raised \" .. tostring(err)) end\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".Face(name)\n";
    s += "\tlocal code = " + g + ".faces[name]\n";
    s += "\tif code == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE face unknown \" .. tostring(name))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif name ~= \"speak\" then\n";
    s += "\t\t" + g + ".restFace = code\n";
    s += "\t\t" + g + ".speakUntil = 0\n";
    s += "\tend\n";
    s += "\t" + g + ".SetFaceCode(code)\n";
    s += "\t" + g + ".Log(\"BRIDGE face \" .. name)\n";
    s += "end\n";
    s += "\n";
    // Rough duration: the mouth sequence is 2.5s, so this lasts until the next beat
    // after the deadline rather than cutting mid-clip. Say() uses the same seconds
    // it holds the caption for. Speak(0) puts back the last Face() that was not
    // speak, which is idle unless something else was asked for.
    s += "function " + g + ".Speak(seconds)\n";
    s += "\tseconds = tonumber(seconds)\n";
    s += "\tif seconds == nil or seconds <= 0 then\n";
    s += "\t\tif " + g + ".speakUntil > 0 or " + g + ".face == " + g + ".faces.speak then\n";
    s += "\t\t\t" + g + ".speakUntil = 0\n";
    s += "\t\t\t" + g + ".SetFaceCode(" + g + ".restFace)\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE speak ended\")\n";
    s += "\t\telse\n";
    s += "\t\t\t" + g + ".speakUntil = 0\n";
    s += "\t\tend\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".SetFaceCode(" + g + ".faces.speak)\n";
    s += "\t" + g + ".speakUntil = " + g + ".ticks + math.max(1, math.ceil(seconds / 0.4))\n";
    s += "\t" + g + ".Log(\"BRIDGE speak \" .. tostring(seconds) .. \"s\")\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".ExpireSpeak()\n";
    s += "\tif " + g + ".speakUntil > 0 and " + g + ".ticks >= " + g + ".speakUntil then\n";
    s += "\t\t" + g + ".Speak(0)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The mouth that goes with the voice (app/src/lipsync.h). Every line the game ships has
    // a baked facial clip in every human's animation set, named by its stem; the app picks
    // one of about the spoken line's length in the speaker's actor's face and the mod
    // plays it here with ent:StartAnimation on a layer the dialogue does not use, at the
    // speed that fits (lipsync_probe.lua, 12 Oct 2026: a 10.5 s line's clip opened the
    // mouth through the words on layer 13; 12, the engine's own lipsync layer, took the
    // clip and moved nothing; speeds of 0.5 to 1.6 took; a clip left to end holds its last
    // frame until the layer is stopped, so every line ends in StopAnimation; and a clip
    // re-issued on its layer while still running is refused, which is why the app never
    // plans the same clip twice running).
    //
    // The key is h = h * 31 + byte over "<who> <words>", the words with whitespace runs made
    // one space and the ends trimmed, mod 524287 (2^19 - 1) -- a multiply-add rather than a
    // proper hash because this Lua has no bit operations, and that small a modulus because
    // the game's Lua keeps its numbers in 32-bit floats: mod 2^32 the two sides disagreed on
    // the first greeting (12 Oct 2026, lipsync_pass.lua, 1465712640 here against 842313093
    // in the app, which is the exact sum rounded to 24 bits of mantissa at every step).
    // Below 2^19 the step's product stays under 2^24 and is exact. The app's lip_key
    // (app/src/lipsync.cpp) is the same sum.
    s += "function " + g + ".LipKey(who, text)\n";
    s += "\tlocal flat = (string.gsub(tostring(text), \"%s+\", \" \"))\n";
    s += "\tflat = (string.gsub(flat, \"^ \", \"\"))\n";
    s += "\tflat = (string.gsub(flat, \" $\", \"\"))\n";
    s += "\tlocal s = tostring(who) .. \" \" .. flat\n";
    s += "\tlocal h = 0\n";
    s += "\tfor i = 1, #s do h = (h * 31 + string.byte(s, i)) % 524287 end\n";
    s += "\treturn h\n";
    s += "end\n";
    s += "\n";
    // Whose mouth: Henry's for his line, the other party's for anything else -- and not
    // the entity itself but its dialogue twin. For a conversation the game spawns an NPC
    // named DialogTwin_<name> on each party's spot (DialogTwin_Dude for Henry) and draws
    // that; the entity proper stands frozen underneath, its layers' times not moving, a
    // clip started on it going nowhere (lipsync_pass.lua, 12 Oct 2026: layer 13 "running"
    // at time 0.00 for four seconds, every joint still, while the twin's head moved). The
    // entity is the fallback, for a dialogue that has no twin.
    s += "function " + g + ".LipEntity(who)\n";
    s += "\tlocal base = " + g + ".npc\n";
    s += "\tif who == \"henry\" then base = " + g + ".Player()\n";
    s += "\telseif not " + g + ".active and " + g + ".voicedSoul ~= nil then\n";
    s += "\t\tbase = nil\n";
    s += "\t\t-- Prefer an active runtime NPC double over the hidden original soul so DialogTwin_<double> animates lips!\n";
    s += "\t\tfor _, rec in pairs(" + g + ".npcDoubles or {}) do\n";
    s += "\t\t\tif rec ~= nil and rec.origName == " + g + ".voicedSoul and rec.name ~= nil then\n";
    s += "\t\t\t\tlocal de = nil\n";
    s += "\t\t\t\tpcall(function() de = System.GetEntityByName(rec.name) end)\n";
    s += "\t\t\t\tif de ~= nil then base = de; break end\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif base == nil then pcall(function() base = System.GetEntityByName(" + g + ".voicedSoul) end) end\n";
    s += "\tend\n";
    s += "\tif base == nil then return nil, false end\n";
    s += "\tlocal name = nil\n";
    s += "\tpcall(function() name = EntityUtils.GetName(base) end)\n";
    s += "\tif name ~= nil then\n";
    s += "\t\tlocal twin = nil\n";
    s += "\t\tpcall(function() twin = System.GetEntityByName(\"DialogTwin_\" .. name) end)\n";
    s += "\t\tif twin ~= nil and twin.StartAnimation ~= nil then return twin, true end\n";
    s += "\tend\n";
    s += "\treturn base, false\n";
    s += "end\n";
    s += "\n";
    // A voiced line is on screen: look for its cues until the next line or the stop.
    s += "function " + g + ".LipArm(who, text)\n";
    s += "\tif System.LoadTextFile == nil then return end\n";
    // Outside a session the arming is said in the log, since nothing else of the mouth is
    // until a cue is found: a Talk whose lips never moved (14 Oct 2026) left no trace.
    s += "\tif not " + g + ".LipLive() then\n";
    s += "\t\tif not " + g + ".active then " + g + ".Log(\"BRIDGE lip not armed for \" .. tostring(who) .. \": no session and no voiced talk\") end\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".LipStop(\"next line\")\n";
    s += "\t" + g + ".lipKey = " + g + ".LipKey(who, text)\n";
    s += "\t" + g + ".lipText = text\n";
    s += "\t" + g + ".lipSeq = 1\n";
    s += "\t" + g + ".lipExpectedUntil = 0\n";
    s += "\t" + g + ".lipWho = who\n";
    s += "\t" + g + ".lipGen = " + g + ".lipGen + 1\n";
    s += "\tlocal gen = " + g + ".lipGen\n";
    s += "\tif not " + g + ".active then\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE lip armed %s key=%.0f in the voiced talk\", tostring(who), " + g + ".lipKey))\n";
    // The Talk's caption follows the mouth: the line armed is the line shown (TalkLine).
    s += "\t\tpcall(" + g + ".TalkLine, who, text)\n";
    s += "\tend\n";
    s += "\tlocal polls = 0\n";
    s += "\tlocal lastSeq = " + g + ".lipSeq\n";
    s += "\tlocal function tick()\n";
    s += "\t\tif gen ~= " + g + ".lipGen then return end\n";
    s += "\t\tif not " + g + ".LipLive() then " + g + ".Log(\"BRIDGE lip \" .. tostring(who) .. \" let go: no session and no voiced talk\") return end\n";
    s += "\t\tif " + g + ".lipSeq ~= lastSeq then lastSeq = " + g + ".lipSeq; polls = 0 end\n";
    s += "\t\tpolls = polls + 1\n";
    s += "\t\tlocal stillSpeaking = (" + g + ".lipExpectedUntil or 0) > 0 and " + g + ".Now() < (" + g + ".lipExpectedUntil + 10)\n";
    s += "\t\tif polls > " + g + ".lipPollMax and not stillSpeaking then\n";
    s += "\t\t\t" + g + ".Log(string.format(\"BRIDGE lip %s gave up: no cue lip_%.0f_%d.txt in %d polls\", tostring(who), " + g + ".lipKey or -1, " + g + ".lipSeq, polls - 1))\n";
    s += "\t\t\t" + g + ".lipKey = nil; " + g + ".LipNext() return\n";
    s += "\t\tend\n";
    s += "\t\tlocal ok, err = pcall(" + g + ".LipPoll)\n";
    s += "\t\tif not ok then " + g + ".Log(\"BRIDGE lip poll raised \" .. tostring(err)) return end\n";
    s += "\t\tif " + g + ".lipKey == nil then return end\n";
    s += "\t\tpcall(function() Script.SetTimer(" + g + ".lipPollMillis, tick) end)\n";
    s += "\tend\n";
    s += "\tpcall(" + g + ".LipPoll)\n";
    s += "\tpcall(function() Script.SetTimer(" + g + ".lipPollMillis, tick) end)\n";
    s += "end\n";
    s += "\n";
    // One look for the next cue file of the current line. Found, it is applied and the
    // sequence moves on; a stop ends the looking.
    s += "function " + g + ".LipPoll()\n";
    s += "\tlocal key = " + g + ".lipKey\n";
    s += "\tif key == nil then return end\n";
    s += "\tlocal name = string.format(\"lip_%.0f_%d.txt\", key, " + g + ".lipSeq)\n";
    s += "\tlocal patterns = " + g + ".inboxes\n";
    s += "\tif " + g + ".inbox ~= nil then patterns = { " + g + ".inbox } end\n";
    s += "\tfor i = 1, #patterns do\n";
    s += "\t\tlocal path = (string.gsub(patterns[i], \"turn_#%.txt\", name))\n";
    s += "\t\tlocal ok, got = pcall(function() return System.LoadTextFile(path) end)\n";
    s += "\t\tif ok and type(got) == \"string\" and got ~= \"\" then\n";
    s += "\t\t\tlocal seq = " + g + ".lipSeq\n";
    s += "\t\t\t" + g + ".lipSeq = seq + 1\n";
    s += "\t\t\t" + g + ".LipApply(got, seq)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // No cue of this line's; but the first cue of the line queued behind it is in, so this
    // one is over: the app speaks the queue in order, and its stop cue can be gone before
    // it is seen (the app took a finished line's files away as the next line's first cue
    // went, a few milliseconds after the stop, inside the poll; bugs.txt 20 Nov 2026, the
    // mouth and caption a line behind the voice through the debate with Benesh, and the
    // menu a minute late). The line is let go as the stop would let it go, and the next
    // armed, which finds its cue on the first poll.
    s += "\tlocal q = " + g + ".lipQueue\n";
    s += "\tif #q == 0 then return end\n";
    s += "\tlocal nextKey = " + g + ".LipKey(q[1].who, q[1].text)\n";
    s += "\tif nextKey == key then return end\n";
    s += "\tlocal first = string.format(\"lip_%.0f_1.txt\", nextKey)\n";
    s += "\tfor i = 1, #patterns do\n";
    s += "\t\tlocal path = (string.gsub(patterns[i], \"turn_#%.txt\", first))\n";
    s += "\t\tlocal ok, got = pcall(function() return System.LoadTextFile(path) end)\n";
    s += "\t\tif ok and type(got) == \"string\" and got ~= \"\" then\n";
    s += "\t\t\t" + g + ".Log(string.format(\"BRIDGE lip %s over: the next line's first cue is in (no %s seen)\", tostring(" + g + ".lipWho), name))\n";
    s += "\t\t\t" + g + ".LipStop(\"next line begun\")\n";
    s += "\t\t\t" + g + ".lipKey = nil\n";
    s += "\t\t\t" + g + ".LipNext()\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The cue: "lip <who> <key>" then "play <clip> <speed> <seconds>" lines, each clip
    // following the last after its seconds, and "rest <seconds>" where the speech pauses
    // (the layer stopped, so the lips close); under a "from <seconds>" line the same is a
    // revision, replacing the plan from that second of the line on; or "mouth <seconds>
    // <viseme>" lines, shapes to show at their second of the audio; or "stop". `seq` is
    // which cue of the line this is: the first comes as the sound starts, and is the
    // line's clock.
    s += "function " + g + ".LipApply(body, seq)\n";
    s += "\tlocal plan = {}\n";
    s += "\tlocal mouth = {}\n";
    s += "\tlocal stop = false\n";
    s += "\tlocal from = 0\n";
    s += "\tfor line in string.gmatch(body, \"[^\\r\\n]+\") do\n";
    s += "\t\tlocal clip, speed, seconds = string.match(line, \"^play%s+(%S+)%s+(%S+)%s+(%S+)\")\n";
    s += "\t\tlocal rest = string.match(line, \"^rest%s+(%S+)\")\n";
    s += "\t\tlocal start = string.match(line, \"^from%s+(%S+)\")\n";
    s += "\t\tlocal at, shape = string.match(line, \"^mouth%s+(%S+)%s+(%S+)\")\n";
    s += "\t\tlocal shut = string.match(line, \"^shut%s+(%S+)\")\n";
    s += "\t\tif clip ~= nil then\n";
    s += "\t\t\tplan[#plan + 1] = { clip = clip, speed = tonumber(speed) or 1, seconds = tonumber(seconds) or 0 }\n";
    s += "\t\telseif shut ~= nil then\n";
    s += "\t\t\t" + g + ".lipShut = shut\n";
    s += "\t\telseif rest ~= nil then\n";
    s += "\t\t\tplan[#plan + 1] = { rest = true, seconds = tonumber(rest) or 0 }\n";
    s += "\t\telseif start ~= nil then\n";
    s += "\t\t\tfrom = tonumber(start) or 0\n";
    s += "\t\telseif at ~= nil then\n";
    s += "\t\t\tmouth[#mouth + 1] = { at = tonumber(at) or 0, shape = shape }\n";
    s += "\t\telseif string.match(line, \"^stop\") then\n";
    s += "\t\t\tstop = true\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tif seq == 1 then " + g + ".lipT0 = " + g + ".Now() end\n";
    // The audio has begun: a paged caption counts its pages from here -- or, for a piece
    // of a reply spoken as it was written, turns to the page the piece is on.
    // (The other party is "npc" in a session and the speaker's gender in a voiced Talk:
    // anyone but Henry.)
    s += "\tif seq == 1 and " + g + ".lipWho ~= \"henry\" then pcall(" + g + ".PageAnchor, " + g + ".lipText) end\n";
    s += "\tif stop then\n";
    s += "\t\t" + g + ".LipStop(\"audio ended\")\n";
    s += "\t\t" + g + ".lipKey = nil\n";
    // The other party's line heard out: the menu that waited on it may come, and a paged
    // caption shows its last page. Not between the pieces of a reply: the next piece is
    // armed in its turn, and the menu waits for the last.
    s += "\t\tif " + g + ".lipWho ~= \"henry\" and #" + g + ".lipQueue == 0 then\n";
    s += "\t\t\tpcall(" + g + ".MenuRelease, \"audio ended\")\n";
    s += "\t\t\tpcall(" + g + ".PageLast)\n";
    s += "\t\t\tif " + g + ".ending and not " + g + ".streaming then\n";
    s += "\t\t\t\t" + g + ".spoken = true\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".LipNext()\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif #plan == 0 and #mouth == 0 then return end\n";
    s += "\tlocal ent, twin = " + g + ".LipEntity(" + g + ".lipWho)\n";
    s += "\tif ent == nil or ent.StartAnimation == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE lip no entity for \" .. tostring(" + g + ".lipWho))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // The first cue of the run retires the OpenMouth/Hmm stack: the app has a mouth now.
    s += "\tif not " + g + ".lipsync then\n";
    s += "\t\t" + g + ".lipsync = true\n";
    s += "\t\t" + g + ".Speak(0)\n";
    s += "\tend\n";
    s += "\tif " + g + ".lipOnEnt ~= ent then " + g + ".lipOn = nil end\n";
    s += "\t" + g + ".lipOnEnt = ent\n";
    s += "\t" + g + ".lipEnt = ent\n";
    s += "\tif #mouth > 0 then\n";
    s += "\t\t" + g + ".LipMouth(mouth, ent, twin)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // Shapes already showing: the plan is the clips' guess at the mouth, and the shapes know.
    s += "\tif #" + g + ".lipMouth > 0 then return end\n";
    s += "\tlocal gen = " + g + ".lipGen\n";
    s += "\tlocal layer = " + g + ".lipLayer\n";
    s += "\tlocal total, clips, rests = 0, 0, 0\n";
    s += "\tfor i = 1, #plan do\n";
    s += "\t\ttotal = total + plan[i].seconds\n";
    s += "\t\tif plan[i].rest then rests = rests + 1 else clips = clips + 1 end\n";
    s += "\tend\n";
    s += "\tlocal planEnd = (" + g + ".lipT0 or " + g + ".Now()) + from + total\n";
    s += "\tif planEnd > (" + g + ".lipExpectedUntil or 0) then " + g + ".lipExpectedUntil = planEnd end\n";
    // Each entry in its turn: a clip started on the layer at its speed (blended from
    // whatever the layer held; one already there plays on), a rest the mouth shut -- the
    // face's shut clip blended in, or the layer stopped where the app named none -- the
    // next after its seconds less `past`, the part of it already over when a revision is
    // joined partway.
    s += "\tlocal function play(i, past)\n";
    s += "\t\tif gen ~= " + g + ".lipGen or plan ~= " + g + ".lipPlan or i > #plan then return end\n";
    s += "\t\tlocal p = plan[i]\n";
    s += "\t\t" + g + ".lipClip = i\n";
    s += "\t\tif p.rest then\n";
    s += "\t\t\t" + g + ".LipRest(ent)\n";
    s += "\t\telseif p.clip ~= " + g + ".lipOn then\n";
    s += "\t\t\tlocal ok, took = pcall(function() return ent:StartAnimation(0, p.clip, layer, " + g + ".lipBlend, p.speed, false) end)\n";
    s += "\t\t\tif not ok or took ~= true then\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE lip clip \" .. i .. \" refused: \" .. p.clip .. \" -> \" .. tostring(took))\n";
    s += "\t\t\telse\n";
    s += "\t\t\t\t" + g + ".lipOn = p.clip\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\t\tif i < #plan then\n";
    s += "\t\t\tlocal left = p.seconds - (past or 0)\n";
    s += "\t\t\tpcall(function() Script.SetTimer(math.max(50, math.floor(left * 1000)), function() play(i + 1) end) end)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    // Taking the plan up at its second against the line's clock: whatever the layer held
    // -- the last line's shut clip, or the clip the plan before it was playing -- is
    // blended from, not stopped under (the stop was the snap). A plan whose second has
    // passed (the opening one, or a revision that came late) skips the entries already
    // over and joins the current one partway.
    s += "\tlocal function begin()\n";
    s += "\t\tif gen ~= " + g + ".lipGen or " + g + ".lipPending ~= plan then return end\n";
    s += "\t\t" + g + ".lipPending = nil\n";
    s += "\t\t" + g + ".lipPlan = plan\n";
    s += "\t\tlocal past = (" + g + ".Now() - (" + g + ".lipT0 or " + g + ".Now())) - from\n";
    s += "\t\tif past < 0 then past = 0 end\n";
    s += "\t\tlocal i = 1\n";
    s += "\t\twhile i < #plan and past >= plan[i].seconds do\n";
    s += "\t\t\tpast = past - plan[i].seconds\n";
    s += "\t\t\ti = i + 1\n";
    s += "\t\tend\n";
    s += "\t\tplay(i, past)\n";
    s += "\tend\n";
    // A revision for a second still to come waits for it, the plan before it playing on
    // until then; a newer revision in the meantime takes its place.
    s += "\t" + g + ".lipPending = plan\n";
    s += "\tlocal wait = from - (" + g + ".Now() - (" + g + ".lipT0 or " + g + ".Now()))\n";
    s += "\tif wait > 0.05 then\n";
    s += "\t\tpcall(function() Script.SetTimer(math.floor(wait * 1000), begin) end)\n";
    s += "\telse\n";
    s += "\t\tbegin()\n";
    s += "\tend\n";
    s += "\tlocal first = plan[1].rest and string.format(\"rest %.2fs\", plan[1].seconds) or string.format(\"%s x%.2f\", plan[1].clip, plan[1].speed)\n";
    s += "\tlocal start = from > 0 and string.format(\" from %.2fs\", from) or \"\"\n";
    s += "\tlocal shut = rests > 0 and string.format(\", %d rest%s\", rests, rests == 1 and \"\" or \"s\") or \"\"\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE lip %s%s %d clip%s%s over %.1fs on the %s: %s\", tostring(" + g + ".lipWho), start, clips,\n";
    s += "\t\tclips == 1 and \"\" or \"s\", shut, total, twin and \"twin\" or \"entity\", first))\n";
    s += "end\n";
    s += "\n";
    // The bank of shapes: MoonshineMouth.shapes[<viseme>] = { clips = { <the mod's own
    // clips of the shape alone, copies> }, clip = <a shipped facial clip>, at = <0..1 of
    // its length where its actor's mouth is in the shape> }, found over the shipped lines
    // (scripts/facial_corpus.py bank). Loaded once, from the data pak, as the alms table is.
    s += g + ".mouthLoaded = false\n";
    s += g + ".mouthMissing = false\n";
    s += "function " + g + ".MouthBank()\n";
    s += "\tif not " + g + ".mouthLoaded then\n";
    s += "\t\t" + g + ".mouthLoaded = true\n";
    s += "\t\tif rawget(_G, \"MoonshineMouth\") == nil then\n";
    s += "\t\t\tpcall(function() Script.LoadScript(\"Scripts/mods/moonshine_mouth.lua\") end)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\tlocal t = rawget(_G, \"MoonshineMouth\")\n";
    s += "\tif type(t) ~= \"table\" or type(t.shapes) ~= \"table\" then return nil end\n";
    s += "\treturn t.shapes\n";
    s += "end\n";
    s += "\n";
    // Shapes for the line, from a mouth cue: queued by their second, and the ticker started
    // at the first. The plan's clips, if any were playing, give way here.
    s += "function " + g + ".LipMouth(mouth, ent, twin)\n";
    s += "\tlocal bank = " + g + ".MouthBank()\n";
    s += "\tif bank == nil then\n";
    s += "\t\tif not " + g + ".mouthMissing then " + g + ".Log(\"BRIDGE lip no bank of shapes (moonshine_mouth.lua)\") end\n";
    s += "\t\t" + g + ".mouthMissing = true\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal first = #" + g + ".lipMouth == 0\n";
    s += "\tfor i = 1, #mouth do " + g + ".lipMouth[#" + g + ".lipMouth + 1] = mouth[i] end\n";
    s += "\tif #mouth > 0 then\n";
    s += "\t\tlocal mEnd = (" + g + ".lipT0 or " + g + ".Now()) + (mouth[#mouth].at or 0)\n";
    s += "\t\tif mEnd > (" + g + ".lipExpectedUntil or 0) then " + g + ".lipExpectedUntil = mEnd end\n";
    s += "\tend\n";
    s += "\tif not first then return end\n";
    s += "\t" + g + ".lipPending = nil\n";
    s += "\tif " + g + ".lipPlan ~= nil then\n";
    s += "\t\t" + g + ".lipPlan = nil\n";
    s += "\t\t" + g + ".lipClip = 0\n";
    s += "\t\tpcall(function() ent:StopAnimation(0, " + g + ".lipLayer) end)\n";
    s += "\t\t" + g + ".lipOn = nil\n";
    s += "\tend\n";
    s += "\tif " + g + ".lipT0 == nil then " + g + ".lipT0 = " + g + ".Now() end\n";
    s += "\t" + g + ".Log(string.format(\"BRIDGE lip %s shapes from %.2fs on the %s, first %s at %.2fs\", tostring(" + g + ".lipWho),\n";
    s += "\t\tmouth[1].at, twin and \"twin\" or \"entity\", tostring(mouth[1].shape), " + g + ".Now() - " + g + ".lipT0))\n";
    s += "\t" + g + ".LipMouthTick(" + g + ".lipGen)\n";
    s += "end\n";
    s += "\n";
    // Every few frames while a line's shapes are up: whatever shape's second has come is
    // shown, the newest when several have (the timer runs about every 65 ms, and a stop
    // consonant may be shorter), and nothing when none has. Ends with the line (LipStop
    // moves lipGen on) or when the cues stopped being looked for.
    s += "function " + g + ".LipMouthTick(gen)\n";
    s += "\tif gen ~= " + g + ".lipGen or not " + g + ".LipLive() or " + g + ".lipKey == nil then return end\n";
    s += "\tlocal t = " + g + ".Now() - (" + g + ".lipT0 or " + g + ".Now()) + " + g + ".lipMouthLead\n";
    s += "\tlocal q = " + g + ".lipMouth\n";
    s += "\tlocal pick, blend = nil, nil\n";
    s += "\tlocal skipped = -1\n";
    // A shape is blended in over the time since the one before it (within bounds), and
    // the blend starts half its length early, so the mouth is moving between the shapes
    // for the whole of the speech and arrives at each about as its sound starts; a fixed
    // short blend made every shape a snap (13 Oct 2026, in play).
    s += "\twhile " + g + ".lipMouthAt <= #q do\n";
    s += "\t\tlocal i = " + g + ".lipMouthAt\n";
    s += "\t\tlocal b = " + g + ".LipBlend(q, i)\n";
    s += "\t\tif q[i].at - b * 0.5 > t then break end\n";
    s += "\t\tpick, blend = q[i], b\n";
    s += "\t\t" + g + ".lipMouthAt = i + 1\n";
    s += "\t\tskipped = skipped + 1\n";
    s += "\tend\n";
    s += "\tif skipped > 0 then " + g + ".lipLate = " + g + ".lipLate + skipped end\n";
    s += "\tif pick ~= nil and pick.shape ~= " + g + ".lipShape then\n";
    s += "\t\t" + g + ".LipShape(pick.shape, blend)\n";
    s += "\telseif " + g + ".lipHoldLeft > 0 and " + g + ".lipEnt ~= nil then\n";
    // A borrowed clip's frame, asked for on the ticks after its start: SetAnimationTime
    // and SetAnimationSpeed act on the layer's oldest clip, so they only reach the new one
    // once the old has blended out, a tick or two on (lipsync_probe3.lua, 13 Oct 2026).
    s += "\t\t" + g + ".lipHoldLeft = " + g + ".lipHoldLeft - 1\n";
    s += "\t\tlocal ent, at = " + g + ".lipEnt, " + g + ".lipHoldAt\n";
    s += "\t\tpcall(function() ent:SetAnimationTime(0, " + g + ".lipLayer, at) end)\n";
    s += "\t\tpcall(function() ent:SetAnimationSpeed(0, " + g + ".lipLayer, " + g + ".lipMouthSpeed) end)\n";
    s += "\tend\n";
    s += "\tpcall(function() Script.SetTimer(" + g + ".lipMouthMillis, function() " + g + ".LipMouthTick(gen) end) end)\n";
    s += "end\n";
    s += "\n";
    // How long the i-th shape of the line blends in: the gap since the shape before it,
    // no shorter than lipMouthBlend (a stop consonant still closes the lips) and no longer
    // than lipMouthBlendMax (the first word after a pause does not ooze in).
    s += "function " + g + ".LipBlend(q, i)\n";
    s += "\tlocal gap = " + g + ".lipMouthBlend\n";
    s += "\tif i > 1 then gap = q[i].at - q[i - 1].at end\n";
    s += "\tif gap < " + g + ".lipMouthBlend then return " + g + ".lipMouthBlend end\n";
    s += "\tif gap > " + g + ".lipMouthBlendMax then return " + g + ".lipMouthBlendMax end\n";
    s += "\treturn gap\n";
    s += "end\n";
    s += "\n";
    // Whether the game loaded the mod's own shape clips (Animations/humans/facials/moonshine,
    // taken in by male.chrparams' wildcard), found out once from the first shape asked for:
    // a clip the animation set knows has a length.
    s += g + ".mouthOwn = nil\n";
    s += "function " + g + ".MouthOwn(ent, pose)\n";
    s += "\tif " + g + ".mouthOwn == nil and pose.clips ~= nil and pose.clips[1] ~= nil then\n";
    s += "\t\tlocal len = 0\n";
    s += "\t\tpcall(function() len = ent:GetAnimationLength(0, pose.clips[1]) or 0 end)\n";
    s += "\t\t" + g + ".mouthOwn = len > 0\n";
    s += "\t\t" + g + ".Log(string.format(\"BRIDGE lip own shape clips %s (%s %.2fs)\", len > 0 and \"loaded\" or \"not loaded, borrowing frames\", pose.clips[1], len))\n";
    s += "\tend\n";
    s += "\treturn " + g + ".mouthOwn == true and pose.clips ~= nil\n";
    s += "end\n";
    s += "\n";
    // One shape on the speaker's face. With the mod's own clips: the shape's clip (a few
    // frames of the mouth held in it) started on the mouth's layer at full speed, blended in
    // over `blend` (LipBlend: the gap since the last shape) so one flows into the next, and
    // left at its last frame; the
    // engine refuses a clip re-issued on a layer it is still on, so each shape has copies
    // taken in turn. Without them: a frame of a shipped facial clip, started at full speed
    // (a slow clip blends in slowly) and then held by LipMouthTick setting its time and
    // speed on the ticks after. A shape the bank lacks shows as AX, the neutral open mouth.
    s += "function " + g + ".LipShape(shape, blend)\n";
    s += "\tblend = blend or " + g + ".lipMouthBlend\n";
    s += "\tlocal ent = " + g + ".lipEnt\n";
    s += "\tlocal bank = " + g + ".MouthBank()\n";
    s += "\tif ent == nil or bank == nil then return end\n";
    s += "\tlocal pose = bank[shape] or bank.AX\n";
    s += "\tif pose == nil then return end\n";
    s += "\t" + g + ".lipShape = shape\n";
    s += "\tlocal layer = " + g + ".lipLayer\n";
    s += "\tlocal clip, own = pose.clip, " + g + ".MouthOwn(ent, pose)\n";
    s += "\tif own then\n";
    s += "\t\tpose.turn = (pose.turn or 0) % #pose.clips + 1\n";
    s += "\t\tclip = pose.clips[pose.turn]\n";
    s += "\tend\n";
    s += "\tif clip == nil then return end\n";
    s += "\tlocal ok, took = pcall(function() return ent:StartAnimation(0, clip, layer, blend, pose.speed or 1, false) end)\n";
    s += "\tif not ok or took ~= true then\n";
    s += "\t\t" + g + ".lipRefused = " + g + ".lipRefused + 1\n";
    s += "\t\tif " + g + ".lipRefused <= 3 then " + g + ".Log(\"BRIDGE lip shape \" .. shape .. \" refused: \" .. clip .. \" -> \" .. tostring(took)) end\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".lipHoldLeft = 0\n";
    s += "\tif not own and pose.at ~= nil and ent.SetAnimationTime ~= nil then\n";
    s += "\t\t" + g + ".lipHoldAt = pose.at\n";
    s += "\t\t" + g + ".lipHoldLeft = 3\n";
    s += "\tend\n";
    s += "\t" + g + ".lipShapes = " + g + ".lipShapes + 1\n";
    s += "end\n";
    s += "\n";
    // The mouth shut: the face's shut clip blended in over lipRestBlend, so the lips close
    // as the voice pauses rather than the face snapping back; the layer stopped outright
    // where the app named no shut clip. Nothing when the shut clip is already on.
    s += "function " + g + ".LipRest(ent)\n";
    s += "\tlocal shut = " + g + ".lipShut\n";
    s += "\tif shut == nil then\n";
    s += "\t\tpcall(function() ent:StopAnimation(0, " + g + ".lipLayer) end)\n";
    s += "\t\t" + g + ".lipOn = nil\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif " + g + ".lipOn == shut then return end\n";
    s += "\tlocal ok, took = pcall(function() return ent:StartAnimation(0, shut, " + g + ".lipLayer, " + g + ".lipRestBlend, 1, false) end)\n";
    s += "\tif ok and took == true then\n";
    s += "\t\t" + g + ".lipOn = shut\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"BRIDGE lip shut clip refused: \" .. tostring(shut) .. \" -> \" .. tostring(took) .. \", the layer stopped instead\")\n";
    s += "\t\tpcall(function() ent:StopAnimation(0, " + g + ".lipLayer) end)\n";
    s += "\t\t" + g + ".lipOn = nil\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The mouth let go: the lips blended shut, and the layer stopped lipLetGoMillis on if
    // no line has taken it up by then (a next line's LipArm moves lipGen, and its clips
    // blend from the shut mouth), so the face is the engine's again without the snap. No
    // queued clip or shape starts. From the stop cue, the next line, and the end of a
    // conversation.
    s += "function " + g + ".LipStop(why)\n";
    s += "\t" + g + ".lipGen = " + g + ".lipGen + 1\n";
    s += "\tlocal ent = " + g + ".lipEnt\n";
    s += "\t" + g + ".lipEnt = nil\n";
    s += "\t" + g + ".lipClip = 0\n";
    s += "\t" + g + ".lipPlan = nil\n";
    s += "\t" + g + ".lipPending = nil\n";
    s += "\tlocal shapes, late, refused = " + g + ".lipShapes, " + g + ".lipLate, " + g + ".lipRefused\n";
    s += "\t" + g + ".lipMouth = {}\n";
    s += "\t" + g + ".lipMouthAt = 1\n";
    s += "\t" + g + ".lipT0 = nil\n";
    s += "\t" + g + ".lipShape = nil\n";
    s += "\t" + g + ".lipHoldLeft = 0\n";
    s += "\t" + g + ".lipShapes = 0\n";
    s += "\t" + g + ".lipRefused = 0\n";
    s += "\t" + g + ".lipLate = 0\n";
    s += "\tif ent ~= nil then\n";
    s += "\t\tif " + g + ".lipShut ~= nil and " + g + ".lipOn ~= nil then\n";
    s += "\t\t\t" + g + ".LipRest(ent)\n";
    s += "\t\t\tlocal gen = " + g + ".lipGen\n";
    s += "\t\t\tpcall(function() Script.SetTimer(" + g + ".lipLetGoMillis, function()\n";
    s += "\t\t\t\tif gen ~= " + g + ".lipGen or " + g + ".lipEnt ~= nil then return end\n";
    s += "\t\t\t\tpcall(function() ent:StopAnimation(0, " + g + ".lipLayer) end)\n";
    s += "\t\t\t\tif " + g + ".lipOnEnt == ent then " + g + ".lipOn = nil end\n";
    s += "\t\t\t\t" + g + ".Log(\"BRIDGE lip layer let go\")\n";
    s += "\t\t\tend) end)\n";
    s += "\t\telse\n";
    s += "\t\t\tpcall(function() ent:StopAnimation(0, " + g + ".lipLayer) end)\n";
    s += "\t\t\t" + g + ".lipOn = nil\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".lipShut = nil\n";
    s += "\t\tlocal said = \"BRIDGE lip stopped -- \" .. tostring(why)\n";
    s += "\t\tif shapes > 0 or late > 0 or refused > 0 then\n";
    s += "\t\t\tsaid = said .. string.format(\" after %d shapes, %d skipped, %d refused\", shapes, late, refused)\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(said)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The app's word that the voice is done with a line, run as a hook: 'henry' for his
    // line, 'npc' for the closing one. Each lets go of what was waiting on it -- the reply
    // held behind Henry's line, with the camera back on the other party; the close that
    // EndWhenRead is polling for -- and nothing else, so a word arriving late, after the
    // hold it was for has run out or the conversation has moved on, does nothing.
    s += "function " + g + ".Spoken(who)\n";
    s += "\tif not " + g + ".active then return end\n";
    s += "\tif who == \"henry\" then\n";
    s += "\t\t" + g + ".HenryDone(\"spoken\")\n";
    s += "\telseif who == \"npc\" then\n";
    s += "\t\t" + g + ".spokenAt = " + g + ".Now()\n";
    s += "\t\tif " + g + ".ending then " + g + ".spoken = true end\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"BRIDGE spoken by nobody known: \" .. tostring(who))\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The end of Henry's hold (Said): the reply may land now, and the camera goes back to
    // whatever face was last asked for. The hold is cut to this tick rather than cleared,
    // since zero is also what a reply that is all directives leaves it at.
    s += "function " + g + ".HenryDone(why)\n";
    s += "\tif " + g + ".henryUntil == 0 then return end\n";
    s += "\tlocal early = (" + g + ".henryUntil - " + g + ".spokenGraceTicks - " + g + ".ticks) * 0.4\n";
    s += "\t" + g + ".henryUntil = 0\n";
    s += "\tif " + g + ".hold > " + g + ".ticks then " + g + ".hold = " + g + ".ticks end\n";
    s += "\tif " + g + ".face == " + g + ".henryCode then " + g + ".SetFaceCode(" + g + ".restFace) end\n";
    s += "\t" + g + ".Log(\"BRIDGE henry heard: \" .. why .. \" \" .. string.format(\"%.1f\", -early) .. \"s past the reading\")\n";
    s += "end\n";
    s += "\n";
    // Every tick: an app that said it would speak and then did not is not waited on past
    // the reading and the grace.
    s += "function " + g + ".HenryExpire()\n";
    s += "\tif " + g + ".henryUntil > 0 and " + g + ".ticks >= " + g + ".henryUntil then\n";
    s += "\t\t" + g + ".HenryDone(\"grace ran out\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // Asks for the menu on the next boundary. A speak stretch still running is ended
    // first, since its expiry would otherwise write the rest face over this code before
    // the graph had read it. The graph reads the code at the end of the current beat,
    // so the menu is up within one beat of the call, and the Beat() of that boundary is
    // the last one until the player picks.
    s += "function " + g + ".Choose()\n";
    s += "\tif not " + g + ".active then return end\n";
    s += "\tif " + g + ".qaVoiceStanding then\n";
    s += "\t\t" + g + ".choosing = false\n";
    s += "\t\tif " + g + ".qaActive and " + g + ".appAlive and not " + g + ".saying then " + g + ".SayHint(true) end\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // The round after a spoken line: the engine's decision from the last round is still
    // presented (MenuSpoken), so there is no code to set and no boundary to wait for. The
    // round's bookkeeping, and the rows drawn over the standing list as they land
    // (Option -> MenuMaybeDraw, since menuUp holds). Not held for the voice: the camera is
    // already the menu's, so there is no cut to spare the line.
    s += "\tif " + g + ".choosing and " + g + ".menuSpoken then\n";
    s += "\t\t" + g + ".menuSpoken = false\n";
    s += "\t\t" + g + ".options = {}\n";
    s += "\t\t" + g + ".menuWait = false\n";
    s += "\t\t" + g + ".menuUp = true\n";
    s += "\t\t" + g + ".menuDrawn = 0\n";
    s += "\t\t" + g + ".menuLeaveRow = " + g + ".menuRows\n";
    s += "\t\t" + g + ".menuSayRow = " + g + ".menuRows - 1\n";
    s += "\t\t" + g + ".menuBackRow = 0\n";
    s += "\t\t" + g + ".optionsTotal = nil\n";
    s += "\t\t" + g + ".menuClosed = false\n";
    s += "\t\t" + g + ".menuSayLabel = nil\n";
    s += "\t\t" + g + ".menuToken = " + g + ".menuToken + 1\n";
    s += "\t\t" + g + ".menuMissed = false\n";
    s += "\t\t" + g + ".SayReset()\n";
    s += "\t\t" + g + ".Log(\"BRIDGE choose over the standing menu\")\n";
    // And the grace the entered menu has (MenuEntered): rows that never come whole are
    // drawn as they are, so the list is not left as the spoken line for good.
    s += "\t\tlocal token = " + g + ".menuToken\n";
    s += "\t\tpcall(function() Script.SetTimer(" + g + ".menuGraceMillis, function()\n";
    s += "\t\t\tif token ~= " + g + ".menuToken or not " + g + ".choosing then return end\n";
    s += "\t\t\tif " + g + ".menuDrawn == 0 then " + g + ".MenuDraw() end\n";
    s += "\t\tend) end)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif " + g + ".choosing then return end\n";
    s += "\t" + g + ".speakUntil = 0\n";
    s += "\t" + g + ".choosing = true\n";
    s += "\t" + g + ".options = {}\n";
    s += "\t" + g + ".menuWait = true\n";
    s += "\t" + g + ".menuUp = false\n";
    s += "\t" + g + ".menuDrawn = 0\n";
    s += "\t" + g + ".menuLeaveRow = " + g + ".menuRows\n";
    s += "\t" + g + ".menuSayRow = " + g + ".menuRows - 1\n";
    s += "\t" + g + ".menuBackRow = 0\n";
    s += "\t" + g + ".optionsTotal = nil\n";
    s += "\t" + g + ".menuClosed = false\n";
    s += "\t" + g + ".menuSayLabel = nil\n";
    s += "\t" + g + ".menuToken = " + g + ".menuToken + 1\n";
    s += "\t" + g + ".menuMissed = false\n";
    // A new round starts with nothing in the say row.
    s += "\t" + g + ".SayReset()\n";
    // The keyboard's exclusive map would take the arrows and Enter before the dialogue
    // saw them, and the caption's cursor would sit under a menu. Down, and not offered
    // again by the pump while the menu is the way to answer.
    s += "\t" + g + ".TypingClose()\n";
    s += "\t" + g + ".typingDismissed = true\n";
    // The code is not set until the rows are in, or a grace has passed: set at once, the
    // engine drew its dots a third of a second later and ours a second after that, and the
    // player read four "..." rows before the words came (noted 4 Oct 2026). The rows follow
    // the reply by a pump tick or two, so the wait is usually shorter than the engine's own.
    //
    // And not at all while the other party's voice is still going (MenuHold): the round
    // is set up -- the keyboard down, the rows collected as they land -- and the code
    // follows when the stop cue or the grace lets go (MenuRelease -> ChooseGo).
    s += "\tif " + g + ".MenuHold() then return end\n";
    s += "\t" + g + ".ChooseGo()\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".ChooseGo()\n";
    s += "\t" + g + ".chooseWaited = 0\n";
    s += "\t" + g + ".ChooseEnter(" + g + ".menuToken)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".ChooseEnter(token)\n";
    s += "\tif token ~= " + g + ".menuToken or not " + g + ".choosing or not " + g + ".active then return end\n";
    s += "\tif " + g + ".OptionsComplete() or " + g + ".chooseWaited >= " + g + ".menuEnterGraceMillis then\n";
    s += "\t\t" + g + ".SetFaceCode(" + g + ".chooseCode)\n";
    s += "\t\t" + g + ".Log(\"BRIDGE choose\" .. (" + g + ".OptionsComplete() and \"\" or \" (rows still short)\"))\n";
    s += "\t\tpcall(function() Script.SetTimer(" + g + ".menuMissedMillis, function() " + g + ".MenuMissed(token) end) end)\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".chooseWaited = " + g + ".chooseWaited + 100\n";
    s += "\tpcall(function() Script.SetTimer(100, function() " + g + ".ChooseEnter(token) end) end)\n";
    s += "end\n";
    s += "\n";
    // The boundary the code was set for has not come in a beat's length and more: the
    // graph is already in the menu, having read the code between a beat's exit script and
    // its decision (notes.md 25 Oct 2026: Christine's offer of the second errand had the
    // engine's dots up and no words, the Beat() before it having seen Henry's code and the
    // same pump tick then cutting his hold, letting the menu go and setting the code, all
    // before the decision looked). The engine's list is up, so it is drawn over now; a
    // boundary that does come after all draws again (Beat).
    s += "function " + g + ".MenuMissed(token)\n";
    s += "\tif token ~= " + g + ".menuToken or not " + g + ".choosing or not " + g + ".menuWait or not " + g +
         ".active then return end\n";
    s += "\tif " + g + ".face ~= " + g + ".chooseCode or " + g + ".questCode ~= 0 then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE menu boundary missed, drawn over the engine's list\")\n";
    s += "\t" + g + ".MenuEntered()\n";
    s += "\t" + g + ".menuMissed = true\n";
    s += "end\n";
    s += "\n";
    // The rows as they arrive from the app, 1-based, with the intent each was written to
    // carry. Kept across the draw so a pick can say what it said; cleared when the menu
    // is next asked for, since the next round's rows come after the next reply.
    s += "function " + g + ".Option(row, intent, text)\n";
    s += "\tif row == nil or row < 1 or row > " + g + ".menuOptionRows then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE opt row out of range: \" .. tostring(row))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    // Frozen once drawn: the highlight may be on it.
    s += "\tif " + g + ".menuDrawn > 0 and " + g + ".options[row] ~= nil then return end\n";
    s += "\t" + g + ".options[row] = { text = text, intent = intent }\n";
    s += "\t" + g + ".Log(\"BRIDGE opt \" .. row .. \" \" .. intent .. \" -- \" .. text)\n";
    s += "end\n";
    s += "\n";
    // Whole when the app has said how many rows there are and they are all in (a count of
    // none is whole at once), or, from an app that does not say, when every row is.
    s += "function " + g + ".OptionsComplete()\n";
    s += "\tlocal total = " + g + ".optionsTotal or " + g + ".menuOptionRows\n";
    s += "\tfor row = 1, total do\n";
    s += "\t\tif " + g + ".options[row] == nil then return false end\n";
    s += "\tend\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    // Called from Beat() at the boundary the menu sequence is entered on. The engine
    // draws its placeholder rows about a third of a second after that (its two responses
    // are a quarter second apart), and a draw of ours before it is thrown away, so ours
    // waits a full second and then goes on when the rows are all in or a grace has
    // passed -- once, since every draw replays the widget's fade-in.
    // A mark for the menu, stretched for a frame rate under 60 (menuCoverFrames). The frame
    // time is the engine's own figure for the last frame; one it cannot give, or a wild one
    // (a load's stall), is read as 60 fps and the mark stands as measured.
    s += "function " + g + ".MenuMillis(base)\n";
    s += "\tlocal sixty = 1000 / 60\n";
    s += "\tlocal frame = sixty\n";
    s += "\tpcall(function() frame = System.GetFrameTime() * 1000 end)\n";
    s += "\tif type(frame) ~= \"number\" or frame <= 0 or frame > 200 then frame = sixty end\n";
    s += "\treturn math.floor(base + math.max(0, frame - sixty) * " + g + ".menuCoverFrames)\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".MenuEntered()\n";
    s += "\t" + g + ".menuWait = false\n";
    s += "\t" + g + ".menuMissed = false\n";
    s += "\tlocal token = " + g + ".menuToken\n";
    s += "\tlocal delay = " + g + ".MenuMillis(" + g + ".OptionsComplete() and " + g + ".menuCoverMillis or " + g + ".menuDelayMillis)\n";
    s += "\tpcall(function() Script.SetTimer(delay, function()\n";
    s += "\t\tif token ~= " + g + ".menuToken or not " + g + ".choosing then return end\n";
    s += "\t\t" + g + ".menuUp = true\n";
    s += "\t\t" + g + ".MenuMaybeDraw()\n";
    s += "\t\tif " + g + ".menuDrawn == 0 then\n";
    s += "\t\t\tpcall(function() Script.SetTimer(" + g + ".menuGraceMillis, function()\n";
    s += "\t\t\t\tif token ~= " + g + ".menuToken or not " + g + ".choosing then return end\n";
    s += "\t\t\t\tif " + g + ".menuDrawn == 0 then " + g + ".MenuDraw() end\n";
    s += "\t\t\tend) end)\n";
    s += "\t\tend\n";
    s += "\tend) end)\n";
    s += "end\n";
    s += "\n";
    // Draws when there is a menu to draw over and something new to put on it: all the
    // rows before the first draw, or a row that came after it (one more fade, which is
    // better than a row that never shows).
    s += "function " + g + ".MenuMaybeDraw()\n";
    s += "\tif not " + g + ".choosing or not " + g + ".menuUp then return end\n";
    s += "\tlocal have = 0\n";
    s += "\tfor row = 1, " + g + ".menuOptionRows do\n";
    s += "\t\tif " + g + ".options[row] ~= nil then have = have + 1 end\n";
    s += "\tend\n";
    s += "\tif " + g + ".menuDrawn == 0 then\n";
    s += "\t\tif " + g + ".OptionsComplete() then " + g + ".MenuDraw() end\n";
    s += "\telseif have > " + g + ".menuDrawn then\n";
    s += "\t\t" + g + ".MenuDraw()\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The HUD's list: five values a row -- text, used, skill check name and difficulty,
    // value -- then SetDialogSequences with false for the left, where the design puts
    // it. A row with no words yet keeps the engine's dots and is dimmed, since picking
    // it says nothing; the last row is the way out.
    // A list shorter than the graph's rows is drawn short (noted 4 Oct 2026: a round of
    // three showed a dimmed "..." fourth, and a round of none four of them): the rows
    // after the last with words are left off and the way out drawn straight after it, so
    // the widget's entries stay the graph's responses by index -- entry n is still row n's
    // exit script -- and a pick on the way out, wherever it sits, is `menuLeaveRow`. A row
    // with no words before the last that has them keeps its dots, which is rare: the app
    // numbers its rows in order.
    //
    // After the last row with words come two of the mod's own: the say row, "(Say
    // something else)", and the way out. Unless the app closed the list (@rows <n> closed,
    // a dictated letter's part): then its rows are the whole menu, and the say row and
    // the way out are not drawn -- their rows are 0, which no pick is -- so the choice
    // has to be one of the ways written for the part (notes.md 20 Oct 2026). A closed
    // list with no rows at all is drawn open, since a menu with nothing on it needs its
    // way out.
    //
    // `sayText` is what the say row reads instead of its usual words: "(Listening...)"
    // while the talk button has the slot (SayVoiceOpen), and the words again when it lets
    // go. Each is a draw, with the widget's fade; the words heard themselves go to the
    // caption, not here, since a draw a transcript would be a flicker a transcript.
    s += "function " + g + ".MenuDraw(sayText)\n";
    s += "\tif not " + g + ".choosing then return end\n";
    s += "\tlocal values = {}\n";
    s += "\tlocal have = 0\n";
    s += "\tlocal empty = {}\n";
    s += "\tlocal last = 0\n";
    s += "\tfor row = 1, " + g + ".menuOptionRows do\n";
    s += "\t\tif " + g + ".options[row] ~= nil then last = row end\n";
    s += "\tend\n";
    s += "\tlocal closed = " + g + ".menuClosed and last > 0\n";
    s += "\tlocal hasBack = not closed and (" + g + ".qaReturnIdx or 0) > 0\n";
    s += "\tlocal extra = closed and 0 or (hasBack and 3 or 2)\n";
    s += "\t" + g + ".menuSayRow = closed and 0 or last + 1\n";
    s += "\t" + g + ".menuBackRow = hasBack and (last + 2) or 0\n";
    s += "\t" + g + ".menuLeaveRow = closed and 0 or (hasBack and last + 3 or last + 2)\n";
    s += "\tfor row = 1, last + extra do\n";
    s += "\t\tlocal text = " + g + ".menuLeave\n";
    s += "\t\tif row <= last then\n";
    s += "\t\t\tlocal opt = " + g + ".options[row]\n";
    s += "\t\t\tif opt ~= nil then text = opt.text; have = have + 1 else text = \"\"; empty[#empty + 1] = row end\n";
    s += "\t\telseif row == last + 1 then\n";
    s += "\t\t\ttext = sayText or " + g + ".menuSayLabel or " + g + ".menuSay\n";
    s += "\t\telseif hasBack and row == last + 2 then\n";
    s += "\t\t\ttext = " + g + ".menuBack\n";
    s += "\t\tend\n";
    s += "\t\tvalues[#values + 1] = text\n";
    s += "\t\tvalues[#values + 1] = false\n";
    s += "\t\tvalues[#values + 1] = \"\"\n";
    s += "\t\tvalues[#values + 1] = 0\n";
    s += "\t\tvalues[#values + 1] = 0\n";
    s += "\tend\n";
    s += "\t" + g + ".menuDrawn = math.max(have, 1)\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tfor _, id in ipairs(" + g + ".hudIds) do\n";
    s += "\t\t\tUIAction.SetArray(\"hud\", id, \"SequenceList\", values)\n";
    s += "\t\t\tUIAction.CallFunction(\"hud\", id, \"SetDialogSequences\", false)\n";
    s += "\t\t\tfor _, row in ipairs(empty) do\n";
    s += "\t\t\t\tUIAction.CallFunction(\"hud\", id, \"SetEnableSequenceChanged\", row - 1, false)\n";
    s += "\t\t\tend\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\tif ok then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE menu drawn rows=\" .. have .. \" empty=\" .. #empty .. \" say=\" .. " + g +
         ".menuSayRow .. \" leave=\" .. " + g + ".menuLeaveRow .. (closed and \" closed\" or \"\"))\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"BRIDGE menu draw raised \" .. tostring(err))\n";
    s += "\tend\n";
    // The hint goes with the say row in its usual words: not on a closed list, which has
    // no say row, and not while the microphone has it, when the row itself says what is
    // happening. Told on every draw, since a draw is where either changes.
    s += "\t" + g + ".SayHint(" + g + ".menuSayRow > 0 and sayText == nil)\n";
    s += "end\n";
    s += "\n";
    // The hint that the talk button can be held, under the menu (kSayHintText): an action
    // hint, the kind the game shows for a quick chat -- the word and the button, bottom
    // right, ringed for a hold -- drawn by the HUD's own action-hint widget
    // (SetActionHints, with the ActionHints array a hint a row: id, type, class, control,
    // text, modifier, priority). Hidden the same way with an empty array, which takes
    // down every hint not in it. The control is the button's id in the HUD's table
    // (ControlsEnum): a key by its scan code (V), the pad's right trigger, the other pad's
    // R2, by the device the player last touched (wh_ui_InputDevice, read each time, so a
    // pad picked up mid-talk is drawn at the next menu); the key's cap reads the key's
    // name for the layout, the engine's own lookup. The modifier is the HUD's "none" as a
    // string, since the number does not survive the float on the way in. Measured on
    // wl1, 10 Nov 2026 (runs 18-22).
    //
    // Once a conversation, first: the same hint handed to the engine's interactor the
    // way the game's own Lua hands its quick-chat hint (player:AddLuaActions). Not for
    // the drawing -- the engine draws it dimmed, and takes nothing back from Lua (a
    // second list is ignored, action by action) -- but because while its list is empty
    // the engine keeps telling the HUD so, and anything drawn there from here is gone in
    // the frame; with one action of ours on its list it falls quiet until the dialogue
    // ends, and the HUD is ours to draw on. Ours is drawn over its dimmed one at once and
    // once more a moment later, for the frame its own telling lands in.
    s += "function " + g + ".SayHint(on)\n";
    s += "\tif UIAction == nil or UIAction.SetArray == nil or UIAction.CallFunction == nil then return end\n";
    s += "\tif not on and not " + g + ".sayHintPushed then return end\n";
    s += "\tlocal again = false\n";
    s += "\tif on and not " + g + ".sayHintPushed then\n";
    s += "\t\tlocal me = " + g + ".Player()\n";
    s += "\t\tif me == nil or me.player == nil or me.player.AddLuaActions == nil then return end\n";
    s += "\t\tlocal ok, err = pcall(function() me.player:AddLuaActions({ { hint = \"@" +
         lua_escape(say_hint_key(modid)) + "\", action = \"mtalk\",\n";
    s += "\t\t\tactionMap = " + g + ".typingToggleMap, enabled = true, hintType = " + std::to_string(kHintHold) +
         ", hintClass = " + std::to_string(kHintClassBasic) + ", uiVisible = true, func = function() end } }) end)\n";
    s += "\t\tif not ok then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE say hint raised \" .. tostring(err))\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".sayHintPushed = true\n";
    s += "\t\tagain = true\n";
    s += "\tend\n";
    s += "\tlocal hints = {}\n";
    s += "\tlocal control = nil\n";
    s += "\tif on then\n";
    s += "\t\tcontrol = " + g + ".SayHintControl()\n";
    s += "\t\tif " + g + ".sayHintControl ~= nil and control ~= " + g + ".sayHintControl then again = true end\n";
    s += "\t\thints = { \"" + std::string(kSayHintId) + "\", " + std::to_string(kHudHintHold) + ", " +
         std::to_string(kHudHintClassBasic) + ", control, \"" + lua_escape(kSayHintText) +
         "\", \"" + std::string(kHudNoControl) + "\", 1 }\n";
    s += "\tend\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tfor _, id in ipairs(" + g + ".hudIds) do\n";
    s += "\t\t\tUIAction.SetArray(\"hud\", id, \"ActionHints\", hints)\n";
    s += "\t\t\tUIAction.CallFunction(\"hud\", id, \"SetActionHints\", \"\", \"\", \"\", 0, 0, 0, 0, 0, 0)\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\tif not ok then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE say hint raised \" .. tostring(err))\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".sayHintControl = on and control or nil\n";
    s += "\tif again then\n";
    s += "\t\tpcall(function() Script.SetTimer(" + std::to_string(kSayHintAgainMillis) + ", function()\n";
    s += "\t\t\tif " + g + ".active and " + g + ".sayHintOn then " + g + ".SayHint(true) end\n";
    s += "\t\tend) end)\n";
    s += "\tend\n";
    s += "\t" + g + ".sayHintOn = on == true\n";
    s += "\tif on and not " + g + ".sayHintTold then\n";
    s += "\t\t" + g + ".sayHintTold = true\n";
    s += "\t\t" + g + ".Log(\"BRIDGE say hint shown under the menu\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The button the hint shows, by the device the player last touched: the HUD's id for
    // the V key (its scan code), the pad's right trigger, the other pad's R2.
    s += "function " + g + ".SayHintControl()\n";
    s += "\tlocal ok, v = pcall(System.GetCVar, \"wh_ui_InputDevice\")\n";
    s += "\tlocal device = ok and tonumber(v) or 1\n";
    s += "\tif device == 2 then return " + std::to_string(kHudControlPadTriggerR) + " end\n";
    s += "\tif device >= 4 then return " + std::to_string(kHudControlPadR2) + " end\n";
    s += "\treturn " + std::to_string(kHudControlKeyV) + "\n";
    s += "end\n";
    s += "\n";
    s += g + ".lookHintOn = false\n";
    s += "function " + g + ".LookHint(on, label)\n";
    s += "\tif UIAction == nil or UIAction.SetArray == nil or UIAction.CallFunction == nil then return end\n";
    s += "\tif not on and not " + g + ".lookHintOn then return end\n";
    s += "\tlocal hints = {}\n";
    s += "\tif on then\n";
    s += "\t\tlocal ok, v = pcall(System.GetCVar, \"wh_ui_InputDevice\")\n";
    s += "\t\tlocal device = ok and tonumber(v) or 1\n";
    s += "\t\tlocal ctrl = device == 2 and " + std::to_string(kHudControlPadShoulderL) +
         " or (device >= 4 and " + std::to_string(kHudControlPadL1) + " or " + std::to_string(kHudControlKeyLAlt) + ")\n";
    s += "\t\thints = { \"moonshine_look\", 0, " + std::to_string(kHudHintClassBasic) +
         ", ctrl, label or \"Look at\", \"" + std::string(kHudNoControl) + "\", 1 }\n";
    s += "\tend\n";
    s += "\tpcall(function()\n";
    s += "\t\tfor _, id in ipairs(" + g + ".hudIds) do\n";
    s += "\t\t\tUIAction.SetArray(\"hud\", id, \"ActionHints\", hints)\n";
    s += "\t\t\tUIAction.CallFunction(\"hud\", id, \"SetActionHints\", \"\", \"\", \"\", 0, 0, 0, 0, 0, 0)\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\t" + g + ".lookHintOn = (on == true)\n";
    s += "end\n";
    s += "\n";
    // Redraw the hint if the player switches between keyboard and controller while the menu
    // is standing (C_UIActionHintManager's wh_ui_InputDevice callback redraws the engine's
    // dimmed copy on a switch, so redrawing here keeps the bright glyph in step with the
    // last-touched device).
    s += "function " + g + ".SayHintRefresh()\n";
    s += "\tif not " + g + ".active or not " + g + ".sayHintOn then return end\n";
    s += "\tlocal control = " + g + ".SayHintControl()\n";
    s += "\tif control ~= " + g + ".sayHintControl then\n";
    s += "\t\t" + g + ".SayHint(true)\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The exit script of the menu row the player confirmed, 1-based. The last row is the
    // way out and the graph is already ending the session when this runs; every other
    // row sends the graph back to the top, where it reads the face code again, so the
    // rest face goes back before that happens. A row with words is a line Henry said:
    // it goes down the log twice, as the pick with its intent for the app that knows
    // menus and as a said line for the one that does not, and into the caption and the
    // store exactly as a typed line does.
    //
    // The say row resolves like any other -- the menu goes, the rest face comes back --
    // and opens the keyboard in its place (SayOpen; Say-mode below). Its pick is logged
    // with the intent `say` and no words, so the app knows to take the said line that
    // follows as Henry's own rather than a row's.
    //
    // With the voice slot open the engine's list was live under it, so a pick can land
    // while the microphone has the line. The say row with words heard is those words sent
    // (A as Enter, for a pick that got here before OnAction's confirm did); any other row
    // is that row, and the slot closes unsent. And a pick on the list left standing after
    // a spoken line (MenuSpoken) is nothing to answer: the round is over, the graph goes
    // round, and the menu is asked for again by the next rows as ever.
    s += "function " + g + ".Picked(row)\n";
    s += "\tlocal opt = " + g + ".options[row]\n";
    // The way out is the last row of the graph, or wherever the short list drew it.
    s += "\tlocal leaving = row == " + g + ".menuRows or (opt == nil and row == " + g + ".menuLeaveRow)\n";
    s += "\tlocal backing = not leaving and opt == nil and " + g + ".menuBackRow > 0 and row == " + g + ".menuBackRow\n";
    s += "\tlocal saying = not leaving and not backing and opt == nil and row == " + g + ".menuSayRow\n";
    s += "\tlocal heard = nil\n";
    s += "\tif " + g + ".SayVoice() then\n";
    s += "\t\tif saying and " + g + ".typed ~= \"\" then heard = " + g + ".typed end\n";
    s += "\t\t" + g + ".SayStop(heard and \"sent\" or \"picked\")\n";
    s += "\tend\n";
    s += "\t" + g + ".choosing = false\n";
    s += "\t" + g + ".menuUp = false\n";
    s += "\t" + g + ".menuWait = false\n";
    s += "\t" + g + ".menuToken = " + g + ".menuToken + 1\n";
    // The menu is going, and the hint under it with it.
    s += "\t" + g + ".SayHint(false)\n";
    s += "\tif leaving then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE picked \" .. row .. \" leave -- \" .. " + g + ".menuLeave)\n";
    s += "\t\t" + g + ".Leave(\"ended\")\n";
    s += "\t\t" + g + ".OnClosed()\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif backing then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE picked \" .. row .. \" back -- \" .. " + g + ".menuBack)\n";
    s += "\t\t" + g + ".QaReturnFromFreeform()\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif " + g + ".face == " + g + ".chooseCode then " + g + ".SetFaceCode(" + g + ".restFace) end\n";
    s += "\tif " + g + ".menuSpoken then\n";
    s += "\t\t" + g + ".menuSpoken = false\n";
    s += "\t\t" + g + ".Log(\"BRIDGE picked \" .. row .. \" wait -- (the list after a spoken line)\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif saying then\n";
    s += "\t\tif heard ~= nil then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE picked \" .. row .. \" say -- \" .. heard)\n";
    s += "\t\t\t" + g + ".Said(heard)\n";
    s += "\t\t\treturn\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".Log(\"BRIDGE picked \" .. row .. \" say -- \")\n";
    s += "\t\t" + g + ".SayOpen()\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tif opt == nil then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE picked \" .. tostring(row) .. \" none -- \")\n";
    s += "\t\t" + g + ".Said(\"...\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".Log(\"BRIDGE picked \" .. row .. \" \" .. opt.intent .. \" -- \" .. opt.text)\n";
    s += "\t" + g + ".Said(opt.text)\n";
    s += "end\n";
    s += "\n";
    // ---- Say-mode: a line of Henry's own, from the menu -------------------------------
    //
    // "(Say something else)" sits above the way out on every list, and there are two ways
    // into the slot it names.
    //
    // Typed: the row confirmed. The decision resolves as any row's does, and in the
    // menu's place the mod's keyboard opens (the same one F9 opens, with its exclusive map
    // and its "Henry: _" caption); the app is told (BRIDGE say start typed) and does
    // nothing, since the keys are the whole of the input. Enter, the pad's A or the mouse
    // button sends the line (SaySend); escape or B clears it, and with nothing in it
    // brings the menu back with the rows it had (SayBack -> ChooseAgain). F9 is the same
    // way back.
    //
    // Voice: the talk button (RT, or V) pressed on the menu. The engine's list stays
    // where it is -- only the engine resolves a decision, and only from its own map (see
    // below) -- with its say row reading "(Listening...)", and the caption takes the
    // slot: the app is told (BRIDGE say start voice), opens its microphone and sends the
    // transcript back as hooks (SayHeard(words, done)) that replace the line as they
    // come. `done` is the app's transcriber hearing the pause that ends a line: with the
    // button up by then the line goes at once (SaySend); held, the player is still
    // talking, and the line goes on the release -- or, with the pause not yet heard,
    // when it is, or after a grace (SayReleased). Keys are nothing to this slot. B or
    // F9 closes it with the menu as it was (SayVoiceCancel); A sends what has been heard.
    //
    // A voice line leaves the decision presented. The round is over all the same: the
    // list is redrawn as the line that went (MenuSpoken), the reply plays on the caption
    // through the pump as any line does, and the next round's rows are drawn over the
    // same decision when they land (Choose). The camera stays the menu's through the
    // reply, since nothing but a pick moves the graph; a pick on the standing list is a
    // pick on nothing (Picked, menuSpoken) and only lets the graph go round.
    //
    // Why not the row itself as the slot, the words replacing "(Say something else)"
    // under the menu as they are typed: that was built and measured first (14 Oct 2026).
    // The menu can be presented again after a pick with the choose code left up, and the
    // row redrawn per key, but only the engine resolves a decision, and it does so only
    // from its own `dialog` map -- a `dialog_confirm` fired from a map of the mod's own
    // reaches OnAction and resolves nothing. The keys for typing need an exclusive map
    // (under the dialog map, E confirms, W and S move the cursor, space skips and
    // backspace opens the pause menu), and an exclusive map silences the dialog map's
    // Enter and A with the rest. So there was no way to send. The menu-less keyboard is
    // the design the engine allows for typing; the voice slot needs no keys, so it can
    // live under the standing menu.
    s += "function " + g + ".SayReset()\n";
    s += "\t" + g + ".saying = false\n";
    s += "\t" + g + ".sayMode = nil\n";
    s += "\t" + g + ".talkDown = false\n";
    s += "\t" + g + ".sayDone = false\n";
    s += "\t" + g + ".sayToken = " + g + ".sayToken + 1\n";
    s += "end\n";
    s += "\n";
    s += "function " + g + ".SayVoice()\n";
    s += "\treturn " + g + ".saying and " + g + ".sayMode == \"voice\"\n";
    s += "end\n";
    s += "\n";
    // The say row picked: the keyboard, in say-mode. The pick has already resolved the
    // menu and put the rest face back; the camera is the conversation's.
    s += "function " + g + ".SayOpen()\n";
    s += "\tif not " + g + ".active then return end\n";
    s += "\t" + g + ".SayReset()\n";
    s += "\t" + g + ".saying = true\n";
    s += "\t" + g + ".sayMode = \"typed\"\n";
    s += "\t" + g + ".typingDismissed = false\n";
    s += "\t" + g + ".Log(\"BRIDGE say start typed\")\n";
    s += "\t" + g + ".SetTyping(true)\n";
    s += "end\n";
    s += "\n";
    // The talk button, both edges, from the toggle map: live the length of a conversation,
    // and the slot's only when a menu with the say row is presented. Pressed again while a
    // heard line is waiting on its pause, the player has more to say: the release grace is
    // cancelled and the line waits for the next release. In the typed slot, and anywhere
    // else, the button is nothing.
    s += "function " + g + ".SayTalk(activation)\n";
    s += "\tif not " + g + ".active and not (" + g + ".qaActive and " + g + ".appAlive) then return true end\n";
    s += "\tif activation == \"press\" then\n";
    s += "\t\tif " + g + ".SayVoice() then\n";
    s += "\t\t\t" + g + ".talkDown = true\n";
    s += "\t\t\t" + g + ".sayToken = " + g + ".sayToken + 1\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE talk pressed again\")\n";
    s += "\t\t\treturn true\n";
    s += "\t\tend\n";
    s += "\t\tif " + g + ".saying then return true end\n";
    s += "\t\tif " + g + ".qaActive and " + g + ".appAlive then\n";
    s += "\t\t\tif not " + g + ".active then " + g + ".QaStartVoice() end\n";
    s += "\t\t\t" + g + ".SayVoiceOpen()\n";
    s += "\t\t\treturn true\n";
    s += "\t\tend\n";
    s += "\t\tif not " + g + ".choosing or not " + g + ".menuUp or " + g + ".menuSayRow <= 0 then\n";
    s += "\t\t\t" + g + ".Log(\"BRIDGE talk pressed with no say row to take it\")\n";
    s += "\t\t\treturn true\n";
    s += "\t\tend\n";
    s += "\t\t" + g + ".SayVoiceOpen()\n";
    s += "\telseif activation == \"release\" then\n";
    s += "\t\tif not " + g + ".SayVoice() or not " + g + ".talkDown then return true end\n";
    s += "\t\t" + g + ".talkDown = false\n";
    s += "\t\t" + g + ".Log(\"BRIDGE talk released\" .. (" + g + ".sayDone and \" on a finished line\" or \"\"))\n";
    s += "\t\tif " + g + ".sayDone then\n";
    s += "\t\t\t" + g + ".SaySend()\n";
    s += "\t\telse\n";
    s += "\t\t\tlocal token = " + g + ".sayToken\n";
    s += "\t\t\tpcall(function() Script.SetTimer(" + g + ".sayReleaseMillis, function() " + g + ".SayReleased(token) end) end)\n";
    s += "\t\tend\n";
    s += "\tend\n";
    s += "\treturn true\n";
    s += "end\n";
    s += "\n";
    // The voice slot opened under the standing menu: the say row says so, the caption
    // takes the line, and the app is told to listen.
    s += "function " + g + ".SayVoiceOpen()\n";
    s += "\t" + g + ".SayReset()\n";
    s += "\t" + g + ".saying = true\n";
    s += "\t" + g + ".sayMode = \"voice\"\n";
    s += "\t" + g + ".talkDown = true\n";
    s += "\t" + g + ".typed = \"\"\n";
    s += "\t" + g + ".cursorOn = true\n";
    s += "\t" + g + ".typingDismissed = false\n";
    s += "\t" + g + ".Log(\"BRIDGE say start voice\")\n";
    s += "\tif " + g + ".qaVoiceStanding then\n";
    s += "\t\t" + g + ".SayHint(false)\n";
    s += "\telse\n";
    s += "\t\t" + g + ".MenuDraw(" + g + ".menuSayListening)\n";
    s += "\tend\n";
    s += "\t" + g + ".BlinkArm()\n";
    s += "\t" + g + ".Refresh()\n";
    s += "end\n";
    s += "\n";
    // The grace after a release ran out: the words heard go as they are, since a pause
    // the app has not called in this long is not coming; nothing heard, and the slot
    // closes as B would close it.
    s += "function " + g + ".SayReleased(token)\n";
    s += "\tif token ~= " + g + ".sayToken or not " + g + ".SayVoice() or " + g + ".talkDown then return end\n";
    s += "\tif " + g + ".typed ~= \"\" then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE say release grace ran out, sent as heard\")\n";
    s += "\t\t" + g + ".SaySend()\n";
    s += "\telse\n";
    s += "\t\t" + g + ".SayVoiceCancel(\"nothing heard\")\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The voice slot closed unsent: the caption back to the line, the say row back to its
    // words, the app told. The menu never went anywhere.
    s += "function " + g + ".SayVoiceCancel(why)\n";
    s += "\tif not " + g + ".SayVoice() then return end\n";
    s += "\t" + g + ".SayStop(why)\n";
    s += "\t" + g + ".typed = \"\"\n";
    s += "\t" + g + ".Refresh()\n";
    s += "\tif " + g + ".qaVoiceStanding then\n";
    s += "\t\tif " + g + ".qaActive and " + g + ".appAlive then " + g + ".SayHint(true) end\n";
    s += "\telseif " + g + ".choosing and " + g + ".menuUp then\n";
    s += "\t\t" + g + ".MenuDraw()\n";
    s += "\tend\n";
    s += "end\n";
    s += "\n";
    // The app has no ear to open (a build without one, no microphone): the voice slot
    // cannot be filled, so it closes, and the say row is there to pick for the keyboard.
    s += "function " + g + ".SayDeaf()\n";
    s += "\tif not " + g + ".active then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE say deaf -- the app cannot listen; the say row types\")\n";
    s += "\t" + g + ".SayVoiceCancel(\"deaf\")\n";
    s += "end\n";
    s += "\n";
    // Say-mode over, and the app told to stop listening. The keyboard is the caller's to
    // close or keep: Said closes it, SayLeave closes it, a conversation ending wipes it.
    s += "function " + g + ".SayStop(why)\n";
    s += "\tif not " + g + ".saying then return end\n";
    s += "\t" + g + ".SayReset()\n";
    s += "\t" + g + ".Log(\"BRIDGE say stop -- \" .. why)\n";
    s += "end\n";
    s += "\n";
    // The line goes as a typed one does: Enter, A or the mouse button in the typed slot;
    // the pause, the release, A or the grace in the voice one, where the pick the app
    // knows the typed slot by is logged alongside, since no row was picked to open it.
    // Nothing in the line, nothing happens -- an empty line is not a thing to say.
    s += "function " + g + ".SaySend()\n";
    s += "\tif not " + g + ".saying then return end\n";
    s += "\tlocal line = " + g + ".typed\n";
    s += "\tif line == \"\" then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE say enter on an empty line\")\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\tlocal voice = " + g + ".SayVoice()\n";
    s += "\t" + g + ".SayStop(\"sent\")\n";
    s += "\tif voice then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE picked \" .. " + g + ".menuSayRow .. \" say -- \" .. line)\n";
    s += "\t\tif not " + g + ".qaVoiceStanding and " + g + ".choosing and " + g + ".menuUp then " + g + ".MenuSpoken(line) end\n";
    s += "\tend\n";
    s += "\t" + g + ".Said(line)\n";
    s += "end\n";
    s += "\n";
    // The engine's decision left presented by a spoken line. The round's rows are dropped
    // and the list redrawn as the line that went, dimmed, with the way out under it, so
    // the player reads what was heard and can still leave while the reply comes; the
    // next rows draw over it (Choose).
    s += "function " + g + ".MenuSpoken(line)\n";
    s += "\t" + g + ".menuSpoken = true\n";
    s += "\t" + g + ".options = {}\n";
    s += "\t" + g + ".menuDrawn = 0\n";
    s += "\t" + g + ".optionsTotal = nil\n";
    s += "\t" + g + ".menuClosed = false\n";
    s += "\t" + g + ".menuSayLabel = nil\n";
    s += "\t" + g + ".menuToken = " + g + ".menuToken + 1\n";
    s += "\t" + g + ".menuSayRow = 0\n";
    s += "\t" + g + ".menuLeaveRow = 2\n";
    s += "\tlocal values = { " + g + ".playerName .. \": \" .. line, false, \"\", 0, 0, " + g + ".menuLeave, false, \"\", 0, 0 }\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tfor _, id in ipairs(" + g + ".hudIds) do\n";
    s += "\t\t\tUIAction.SetArray(\"hud\", id, \"SequenceList\", values)\n";
    s += "\t\t\tUIAction.CallFunction(\"hud\", id, \"SetDialogSequences\", false)\n";
    s += "\t\t\tUIAction.CallFunction(\"hud\", id, \"SetEnableSequenceChanged\", 0, false)\n";
    s += "\t\tend\n";
    s += "\tend)\n";
    s += "\tif ok then\n";
    s += "\t\t" + g + ".Log(\"BRIDGE menu drawn as the spoken line, leave=2\")\n";
    s += "\telse\n";
    s += "\t\t" + g + ".Log(\"BRIDGE menu draw raised \" .. tostring(err))\n";
    s += "\tend\n";
    // No say row on this list, so no hint under it.
    s += "\t" + g + ".SayHint(false)\n";
    s += "end\n";
    s += "\n";
    // Escape or B. Typed: the line cleared, or with nothing to clear the menu brought
    // back. Voice: the slot closed, the menu as it was.
    s += "function " + g + ".SayBack()\n";
    s += "\tif not " + g + ".saying then return end\n";
    s += "\tif " + g + ".SayVoice() then " + g + ".SayVoiceCancel(\"back\") return end\n";
    s += "\tif " + g + ".typed ~= \"\" then\n";
    s += "\t\t" + g + ".typed = \"\"\n";
    s += "\t\t" + g + ".cursorOn = true\n";
    s += "\t\t" + g + ".Log(\"BRIDGE say cleared\")\n";
    s += "\t\t" + g + ".Refresh()\n";
    s += "\t\treturn\n";
    s += "\tend\n";
    s += "\t" + g + ".SayLeave(\"back\")\n";
    s += "end\n";
    s += "\n";
    // Out of say-mode and back to the menu: the keyboard down, and the choose code up
    // again with the rows the round already has (ChooseAgain). The voice slot has the
    // menu still, so for it this is the cancel.
    s += "function " + g + ".SayLeave(why)\n";
    s += "\tif not " + g + ".saying then return end\n";
    s += "\tif " + g + ".SayVoice() then " + g + ".SayVoiceCancel(why) return end\n";
    s += "\t" + g + ".SayStop(why)\n";
    s += "\t" + g + ".SetTyping(false)\n";
    s += "\t" + g + ".typingDismissed = true\n";
    s += "\t" + g + ".ChooseAgain()\n";
    s += "end\n";
    s += "\n";
    // The app's running transcript of what the microphone hears while the voice slot is
    // open (a hook, Moonshine.SayHeard("...", done)). It replaces the line, since each
    // transcript is the whole utterance so far, and the caption follows. `done` is the
    // transcriber's word that the line is finished: with the talk button up the line goes
    // now; held, it waits for the release, and more words after the pause are the same
    // line growing. Nothing to the typed slot, whose line is the keys'.
    s += "function " + g + ".SayHeard(text, done)\n";
    s += "\tif not " + g + ".SayVoice() or not " + g + ".active then return end\n";
    s += "\tif type(text) ~= \"string\" then return end\n";
    s += "\t" + g + ".typed = text\n";
    s += "\t" + g + ".sayDone = (done == true) and text ~= \"\"\n";
    s += "\t" + g + ".cursorOn = true\n";
    s += "\t" + g + ".Log(\"BRIDGE say heard \" .. text .. (" + g + ".sayDone and \" (done)\" or \"\"))\n";
    s += "\t" + g + ".Refresh()\n";
    s += "\tif " + g + ".sayDone and not " + g + ".talkDown then " + g + ".SaySend() end\n";
    s += "end\n";
    s += "\n";
    // The menu asked for again with the rows the round already has: the say row picked
    // and then given up. Choose() would start a round and wait for rows that are not
    // coming again, so this is the smaller version of it -- the code up, the draw to
    // follow at the boundary the engine enters the menu on (MenuEntered), as before.
    s += "function " + g + ".ChooseAgain()\n";
    s += "\tif not " + g + ".active or " + g + ".choosing then return end\n";
    s += "\t" + g + ".speakUntil = 0\n";
    s += "\t" + g + ".choosing = true\n";
    s += "\t" + g + ".menuWait = true\n";
    s += "\t" + g + ".menuUp = false\n";
    s += "\t" + g + ".menuDrawn = 0\n";
    s += "\t" + g + ".menuToken = " + g + ".menuToken + 1\n";
    s += "\t" + g + ".SetFaceCode(" + g + ".chooseCode)\n";
    s += "\t" + g + ".Log(\"BRIDGE choose again\")\n";
    s += "end\n";
    s += "\n";
    // The quest side of a conversation. The app decides everything -- whether the
    // player agreed, whether the holder was talked round, whether the giver has been
    // paid -- and says so with "@quest <id> <command>" ahead of a turn's words. This
    // end only carries it out: inventories move here, because the graph has no way to
    // reach them that a mod's own project can name; the journal moves in the graph,
    // because a quest state is the one thing Lua cannot set.
    s += "function " + g + ".SetQuestCode(code)\n";
    s += "\t" + g + ".questCode = code\n";
    s += "\tlocal ok, err = pcall(function()\n";
    s += "\t\tVariables.SetGlobal(" + g + ".questVar, code)\n";
    s += "\tend)\n";
    s += "\tif not ok then " + g + ".Log(\"  SetGlobal quest raised \" .. tostring(err)) end\n";
    s += "end\n";
    s += "\n";
    // One code up at a time. The graph reads the global when it next Autoselects, which
    // is the end of the current beat, so a second code set before then would overwrite
    // the first unplayed; hence the queue.
    s += "function " + g + ".QuestArm()\n";
    s += "\tif " + g + ".questCode ~= 0 or #" + g + ".questQueue == 0 then return end\n";
    s += "\tlocal code = table.remove(" + g + ".questQueue, 1)\n";
    s += "\t" + g + ".questArmedAt = " + g + ".ticks\n";
    s += "\t" + g + ".SetQuestCode(code)\n";
    s += "\t" + g + ".Log(\"BRIDGE quest armed code=\" .. code)\n";
    s += "end\n";
    s += "\n";
    // Named in a quest sequence's ExitScript, so it runs once that beat has played and
    // its trigger has fired. Hands the code back, arms the next if any, and then does
    // what every beat does.
    s += "function " + g + ".QuestBeat(code)\n";
    s += "\t" + g + ".Log(\"BRIDGE quest beat code=\" .. tostring(code) .. \" played\")\n";
    s += "\tif " + g + ".questCode == code then " + g + ".SetQuestCode(0) end\n";
    s += "\t" + g + ".QuestArm()\n";
    s += "\t" + g + ".Beat()\n";
    s += "end\n";
    s += "\n";
    // The pump's side of the same bargain: a code that has been up for longer than a
    // few beats is one the graph is not going to play -- the session closed under it,
    // or the exit script never ran -- and holding it would hold every face too.
    s += "function " + g + ".QuestExpire()\n";
    s += "\tif " + g + ".questCode == 0 then return end\n";
    s += "\tif " + g + ".ticks - " + g + ".questArmedAt < " + g + ".questPatience then return end\n";
    s += "\t" + g + ".Log(\"BRIDGE quest code=\" .. " + g + ".questCode .. \" never played, dropped\")\n";
    s += "\t" + g + ".SetQuestCode(0)\n";
    s += "\t" + g + ".QuestArm()\n";
    s += "end\n";
    s += "\n";
    // Whoever is in the conversation: the other party as the mod knows them, and the
    // player entity, which is the user handed to OnConversation or the global.
}

}  // namespace detail
}  // namespace kcd2
