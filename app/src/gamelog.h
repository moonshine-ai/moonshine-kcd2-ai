// Listening to the game, which can only talk by printing.
//
// The mod's Lua has no way to write a file and no socket, so everything coming
// out of a conversation arrives as lines in kcd.log. This follows that file and
// turns the markers the mod prints into events. Going the other way is turnfile.h.
//
// Two details are load-bearing and were learned the hard way. "Played" is not
// "spoke": a turn the mod asked for is not a turn the player heard, and answering
// requests rather than playbacks once spent a whole conversation's worth of lines
// in two minutes with three in four never said. And the game rewrites its log from
// the beginning on every launch, so a file that has grown shorter than the read
// position is a new run and not a truncation to recover from.

#ifndef MOONSHINE_GAMELOG_H
#define MOONSHINE_GAMELOG_H

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "approach.h"
#include "memory.h"

namespace moonshine {

enum class Marker {
    None,
    Begin,   // a conversation opened
    Played,  // a turn was said to the player
    Left,    // the conversation ended
    // The player typed a line in the game and pressed Enter. The mod's typing keyboard
    // is made of actionmaps and has no way to hand text over except by printing it, so
    // it arrives here like everything else, and is answered exactly as a line typed at
    // the app's own stdin would be.
    Said,
    // The game relaunched. Not something the mod prints -- the log getting shorter
    // is what says it -- but delivered in the same stream and in order, so that
    // resetting the turn count cannot be done to the wrong side of the new run's
    // first conversation.
    Restarted,
    // The header of a soul's record from the save, which the mod dumps before every begin
    // line so that the app has it by the time the conversation opens. Followed by one
    // Memory event per remembered entry and one with `end` set.
    State,
    Memory,
    // A `BRIDGE known` line of the same dump: who the player knows of (memory.h,
    // SoulRecord::known), in `known`. Between the header and the entries.
    Known,
    // The mod's store was reset or loaded, so any record held from before belongs to a
    // world that is gone. A save loaded, a new game, a return to the main menu.
    WorldChanged,
    // The player chose a row of the reply menu. The words follow at once as a Said line,
    // which is what gets answered; this one carries the row's intent, so the director
    // knows what the words meant without asking.
    Picked,
    // The player is looking at a soul from close enough for the game to show their name and
    // the talk prompt, and has not pressed it. The same fields as Begin, read at that
    // moment, and the same record dumped ahead of it as before a begin -- as it would be
    // dumped if the player pressed now -- so the app can have the opening line ready
    // before they do (Session::look). Most looks come to nothing; the mod sends one per
    // soul per look, not one per frame.
    Look,
    // The game is shutting down: the engine's own "CSystem::Quit invoked" line, the last
    // thing it prints. Not the mod's, but the one sign the app has that the run is over
    // while the file is still there to read. A canned app stops on it (main.cpp): one
    // started for a pass used to outlive the pass and answer the player's next game with
    // "This is canned turn ..." (notes.md, 5 Oct 2026).
    Quit,
    // The mod ran (or could not parse, or raised from) hook_N.txt: "BRIDGE hook N ran -- words".
    // `turn` carries N, `said` the words after it ("ran -- ...", "raised ...", "did not parse:
    // ..."). The app's console writes hooks (Session::hook) and counts from this.
    Hook,
    // A line the mod's console code wants shown to whoever typed: "BRIDGE console ..." --
    // the chain armed, a teleport that held or did not. `said` is the words after the marker.
    Console,
    // A command typed at the game's own console (~): "BRIDGE console line /quests bees".
    // `said` is the command as the app's keyboard would have it, slash and all; the app runs
    // it and sends the answer back as a hook that writes it into the game's log, which the
    // console shows (main.cpp, Console::game_lua).
    ConsoleLine,
    // KCD2's active g_language and g_languageAudio CVars logged by the mod on startup:
    // "BRIDGE lang text=<g_language> audio=<g_languageAudio>". `intent` carries text, `said` carries audio.
    Lang,
    // Which quests are off, as the save has them: "BRIDGE switches off=<id>,<id> all=0" (empty
    // after off= when none is). Said when a save loads (or a new game starts), when one is
    // thrown at the console and before each command typed there. `said` is the list after
    // `off=`; `all_quests` is the all= flag. What /quests marks on and off.
    Switches,
    // A line is on the screen and should be spoken. `intent` is who: henry, male,
    // female, or npc (whoever the conversation is open with). `said` is the words.
    Voice,
    // A synthesized world sound effect played directly through the companion app's audio
    // device (immune to game FMOD wall/door occlusion): `BRIDGE sfx <name> [duration_sec]`.
    // `intent` is the effect name (e.g. "cellar_footsteps"); `said` is the optional duration.
    Sfx,
    // The menu's "(Say something else)" slot went live. `said` is how: "voice" when the
    // player pressed the talk button on a menu with the row (and holds it while
    // speaking), "typed" when they picked the row and have the mod's keyboard. For voice
    // the app listens on its microphone between this and the stop, sending the
    // transcript so far back as hooks (Moonshine.SayHeard) with a flag for the line being
    // finished, on which the mod sends it once the button is up; for typed it does
    // nothing at all, since the mod takes only keys. SayStop's `said` is the mod's reason:
    // "sent" when the line went on as a Said line, else "back", "moved ...", "conversation
    // over".
    SayStart,
    SayStop,
    // The player tapped the skip button (B on the pad, space on the keyboard) on a line of
    // the other party's: "BRIDGE skipped turn=N", N the turn that was on the screen. The
    // mod has taken the mouth off and let the menu go by the time this is read; the app
    // hushes the voice, and a reply still being written for that turn ends where it was
    // (Session::answer, Listener::skipped).
    Skipped,
    // The same tap in a Talk of the game's own that the app is voicing (the mod's
    // voicedTalk): "BRIDGE skipped line". The game's skip is of one Response, and a row
    // of such a Talk is Henry's line and then theirs, so only the line being heard goes
    // (Speaker::hush_line); the rest of the row still plays. No turn: there is no session.
    SkippedLine,
    // A voiced Talk of the game's own closed: the mod says so the moment the dialogue is
    // down, and whatever the voice still had of it is hushed (bugs.txt 22 Nov 2026).
    TalkOver,
    // Live named-NPC settlement scan printed right before `BRIDGE begin ... mode=guard_find`:
    // `BRIDGE guard_present reset loc=<id>` (`intent = "reset"`, `soul = <id>`) followed by
    // zero or more `BRIDGE guard_present add <soul@x,y,z;...>` (`intent = "add"`, `said = ...`).
    GuardPresent,
    // Live 35m sphere scan of named NPCs near the speaker right before `BRIDGE begin`:
    // `BRIDGE nearby reset npc=<id>` (`intent = "reset"`, `soul = <id>`) followed by
    // zero or more `BRIDGE nearby add npc=<id> <soul@x,y,z;...>` (`intent = "add"`).
    Nearby,
    // Tier 2 push-to-talk autopilot voice trigger (`BRIDGE autopilot voice start ...` /
    // `BRIDGE autopilot voice stop`). `said` is "start" or "stop"; on start, `intent` holds
    // `level=` and `autopilot_x`/`autopilot_y` hold `at=x,y` when present.
    AutopilotVoice,
};

struct Event {
    Marker marker = Marker::None;
    int turn = 0;
    // Which soul the player is talking to: an id like "kkut_additive_man_47", not a
    // name. It is what the game calls the soul internally, and the only identity Lua
    // can obtain -- there is no soul:GetName() -- so it is also what every table in
    // npcs.sqlite is keyed on. Reading it as a name is how a varlet in Kuttenberg
    // came to be handed a beggar's character sheet.
    //
    // Empty on a save made before the mod logged it, which has to fall back to a
    // stranger rather than refuse to talk.
    std::string soul;

    // The Mannequin animation the soul was last seen playing before being talked to --
    // "LumberJackSawVAR", "Bartender_TakeAndTapStein". Read while the player was only
    // looking at them, because by the time a conversation opens the saw has been put
    // down. Resolved to words through anim_activity in npcs.sqlite.
    //
    // "none" when the mod watched and saw nothing worth keeping, empty from a mod too old
    // to report it at all. Both end up with no clause, so the app need not tell them
    // apart, but the log does.
    std::string doing;

    // The state the mod read at the moment the player walked up, unjudged: how well dressed
    // the player is, whether they are bloody, hurt, drunk or armed, and whether this soul is
    // asleep or already talking to somebody. Which of those is worth saying something about,
    // and how it reads in the prompt, is decided in approach.cpp -- deliberately not in the
    // emitted Lua, where the same bands used to live in a second copy.
    Approach approach;

    // The player's words, on a Said marker only: everything after the marker, trimmed. On a
    // Picked marker, the row's words, with the row's intent alongside.
    std::string said;
    std::string intent;

    // On a State marker, the header of the record: who, how often, the quest's facts. The
    // entries follow as Memory markers, one each in `memory`, ending with one whose `end`
    // is set. On a WorldChanged marker, `said` carries the mod's own words for what happened.
    SoulRecord state;
    MemoryLine memory;
    KnownLine known;

    // On a Switches marker: whether the mod has every quest on regardless of the switches
    // (all=1, the app's "Enable experimental quests" setting asserted) or not (all=0);
    // unset from a mod too old to say, which cannot be asked for it.
    std::optional<bool> all_quests;

    // On an AutopilotVoice start marker: player world XY coordinates when provided (`at=x,y`).
    double autopilot_x = -1.0;
    double autopilot_y = -1.0;
};

// One log line. Anything that is not one of the mod's markers is not ours.
Event classify(std::string_view line);

// The highest turn the game reports having played in the log as it stands, up to `limit`
// bytes read from the end. For an app that opens after the game has been talking: the
// tailer starts at the end of the file, so this is the only way to learn where the mod's
// count has got to (Session::resume). 0 for no log, or none played.
int last_played_turn(const std::filesystem::path& log, std::uintmax_t limit = 64 * 1024 * 1024);

// Both counts the mod keeps across a run, read the same way: the highest turn played and
// the highest hook run (or tried). last_played_turn is this one's `played`.
struct RunCounts {
    int played = 0;
    int hooked = 0;
};
RunCounts run_counts(const std::filesystem::path& log, std::uintmax_t limit = 64 * 1024 * 1024);

class LogTailer {
public:
    // Opens at the end of the file, because a log from an earlier run would replay
    // turns that have already been spent.
    explicit LogTailer(std::filesystem::path log);

    bool ok() const { return static_cast<bool>(in_); }
    const std::filesystem::path& path() const { return path_; }

    // Whatever has been printed since the last call, oldest first. Never blocks.
    std::vector<Event> poll();
    // Whether the next poll() would have anything: a look at the file without taking the
    // events, for work that should stop the moment the game says something (the replies
    // guessed ahead, session.h). Cheap when nothing has been written.
    bool pending();
    // What pending() has read and poll() has not yet handed out, oldest first: for work
    // held in the model that must answer one particular event now (the player skipping
    // the line being written, main.cpp) and leave the rest to the loop.
    const std::vector<Event>& buffered() const { return buffered_; }

    std::uintmax_t position();

private:
    // Everything printed since the last read, classified; poll() and pending() share it.
    std::vector<Event> read();
    void reopen();
    // The game writes its log from the beginning on every start, so a file shorter
    // than the position being read from is a new run, not a truncation to recover
    // from. Checked before reading, or the new run's opening lines are read from a
    // stale offset and lost.
    bool rewound();

    std::filesystem::path path_;
    std::ifstream in_;
    // Events pending() has read and poll() has not yet handed out.
    std::vector<Event> buffered_;
    // The unterminated last line as of the previous read, where it starts, and when it was
    // first seen like that: the engine ends a line only when it begins the next, so one
    // that has sat unchanged this long is taken as whole (read()).
    static constexpr std::chrono::milliseconds kTailSettle{300};
    std::string tail_;
    std::uintmax_t tail_at_ = 0;
    std::chrono::steady_clock::time_point tail_since_{};
};

}  // namespace moonshine

#endif  // MOONSHINE_GAMELOG_H
