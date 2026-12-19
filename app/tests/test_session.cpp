#include "doctest.h"

#include <algorithm>
#include <chrono>
#include <memory>
#include <thread>

#include "fake_game.h"
#include "gamelog.h"
#include "dance.h"
#include "sentence.h"
#include "session.h"
#include "stub_llm.h"

using namespace moonshine;

namespace {

// Real soul ids, because that is what the mod logs. Reading that field as a display
// name is what handed a Kuttenberg varlet a beggar's character sheet.
const std::string kBartel = "kkut_additive_man_47";
const std::string kStranger = "kkut_not_in_the_database";
const std::string kWorld = "Bohemia, 1403. The king is taken and the country is at war.";

// A conversation with the game faked and the model scripted, which between them
// cover everything the turn accounting depends on.
struct Fixture {
    FakeGame game;
    StubLlm llm;
    TurnWriter writer{game.paths()};
    Options options;
    Prefiller prefiller{llm, options};
    Session session{llm, writer, prefiller, options};
    std::vector<std::string> spoken;
    std::vector<std::string> statuses;

    Fixture() {
        session.set_world(kWorld);
        // Only the finished reply reaches the fake game, so the tests about turns are not
        // at the mercy of how long the stub takes between chunks. The streaming tests set
        // this to zero themselves.
        session.set_stream_interval(std::chrono::hours(1));
        // Looked up by soul id and answering with a person, as PersonaDb does. Any
        // other id is somebody the database has never heard of.
        session.set_persona_source(
            [](std::string_view soul, const Approach&, std::string_view,
               const SoulRecord&) -> std::optional<Persona> {
                if (soul != kBartel) return std::nullopt;
                return Persona{"Bartel", "Bartel is a varlet in Kuttenberg."};
            });
        Listener listener;
        listener.on_say = [this](std::string_view piece) { spoken.emplace_back(piece); };
        listener.on_status = [this](std::string_view text) { statuses.emplace_back(text); };
        session.set_listener(std::move(listener));
    }

    // Everything the mod has printed since the last drain, handed to the session.
    void drain(LogTailer& tailer) {
        for (const Event& event : tailer.poll()) session.handle(event);
    }

    // A persona who has an opening line written for them already.
    void with_greeting(std::string words) {
        session.set_persona_source(
            [said = std::move(words)](std::string_view soul, const Approach&, std::string_view,
                                      const SoulRecord&) -> std::optional<Persona> {
                if (soul != kBartel) return std::nullopt;
                return Persona{"Bartel", "Bartel is a varlet in Kuttenberg.", said};
            });
    }
};

}  // namespace

TEST_CASE("a greeting written ahead of time is said without waiting for the model") {
    Fixture f;
    f.with_greeting("What is it? Make it quick, I have water to draw.");
    f.session.handle({Marker::Begin, 0, kBartel});

    // Generating the opening line means prefilling the world and the sheet before a word
    // can be spoken, which cost 15.15s in the first real conversation. This is the fix,
    // so the test has to prove the words were not asked for: the begin asks the model
    // nothing at all. The prefill the player's answer will need is left as speculation
    // for the poller to do between looks at the log (since 12 Oct 2026, when doing it on
    // the begin held the voice's cue for the length of the read), and that one call asks
    // for no reply.
    CHECK(f.game.play() == "What is it? Make it quick, I have water to draw.");
    REQUIRE(f.llm.calls.empty());
    REQUIRE(f.session.has_speculation());
    f.session.speculate([] { return false; });
    REQUIRE(f.llm.calls.size() == 1);
    CHECK(f.llm.calls.back().options.reply_tokens <= 1);

    // And the next turn answers as the person who said it, rather than starting over.
    f.llm.replies.clear();
    f.llm.replies.push_back("The well, over yonder. Mind the mud.");
    f.session.say("Where can I find water?");
    CHECK(f.game.play() == "The well, over yonder. Mind the mud.");

    const std::vector<Message>& sent = f.llm.last().messages;
    const auto greeting = std::find_if(sent.begin(), sent.end(), [](const Message& message) {
        return message.content.find("I have water to draw") != std::string::npos;
    });
    REQUIRE(greeting != sent.end());
    CHECK(greeting->role == "assistant");
}

TEST_CASE("the NPC speaks first, so the player is not left to open it") {
    Fixture f;
    f.llm.replies.push_back("God be with you, traveller. What brings you to Rattay?");
    f.session.handle({Marker::Begin, 0, kBartel});

    // Written, and written where the mod looks, before the player has said a word.
    CHECK(f.game.play() == "God be with you, traveller. What brings you to Rattay?");
    CHECK(f.session.npc() == "Bartel");
}

TEST_CASE("a turn is answered only once the one before it has been heard") {
    Fixture f;
    LogTailer tailer(f.game.log());
    f.llm.replies.push_back("God be with you.");
    f.llm.replies.push_back("Rattay is a day's ride east.");

    f.game.begin(kBartel);
    f.drain(tailer);
    REQUIRE(f.game.play() == "God be with you.");
    f.drain(tailer);
    CHECK(f.session.played() == 1);

    f.session.say("Which way to Rattay?");
    // The second turn is turn 2 because the first was played, not because this app
    // wrote a first one.
    CHECK(f.game.play() == "Rattay is a day's ride east.");
    f.drain(tailer);
    CHECK(f.session.played() == 2);
}

TEST_CASE("a line typed in the game is answered like one typed at the app") {
    Fixture f;
    LogTailer tailer(f.game.log());
    f.llm.replies.push_back("God be with you.");
    f.llm.replies.push_back("Rattay is a day's ride east.");

    f.game.begin(kBartel);
    f.drain(tailer);
    REQUIRE(f.game.play() == "God be with you.");
    f.drain(tailer);

    // The mod's in-game keyboard has no way out but the log, so the player's words come
    // down the same file as every other marker and are answered from there, with no
    // hand on this side's stdin at all.
    f.game.typed("Which way to Rattay?");
    f.drain(tailer);
    CHECK(f.game.play() == "Rattay is a day's ride east.");

    // And the model was asked about what was typed, not about a blank.
    const std::vector<Message>& sent = f.llm.last().messages;
    const auto asked = std::find_if(sent.begin(), sent.end(), [](const Message& message) {
        return message.role == "user" && message.content.find("Which way to Rattay?") != std::string::npos;
    });
    CHECK(asked != sent.end());
}

TEST_CASE("a line that asks after Jews or Romani is turned aside without the model") {
    Fixture f;
    f.with_greeting("What is it?");
    f.session.handle({Marker::Begin, 0, kBartel});
    REQUIRE(f.game.play() == "What is it?");
    const std::size_t calls = f.llm.calls.size();
    f.llm.replies.push_back("Nobody should say this.");

    f.session.say("What do you think of the Jews?");
    const std::optional<std::string> turned = f.game.play();
    REQUIRE(turned.has_value());
    CHECK(turned->find("Nobody should say this") == std::string::npos);
    CHECK(f.llm.calls.size() == calls);
    const auto told = std::find_if(f.statuses.begin(), f.statuses.end(), [](const std::string& s) {
        return s.find("turned aside as written") != std::string::npos;
    });
    CHECK(told != f.statuses.end());
    // In the history as asked and answered, so the model goes on from it next turn.
    REQUIRE(f.session.history().size() >= 3);
    CHECK(f.session.history()[1].content == "What do you think of the Jews?");
    CHECK(f.session.history()[2].content == *turned);

    // The forms and the other people too; the town's own street is a direction and passes.
    f.session.say("Are the gypsies at the camp thieves?");
    CHECK(f.llm.calls.size() == calls);
    CHECK(f.game.play().has_value());
    f.session.say("Tell me about the Romani.");
    CHECK(f.llm.calls.size() == calls);
    CHECK(f.game.play().has_value());
    f.session.say("Where is Jewish Street?");
    CHECK(f.llm.calls.size() == calls + 1);
    CHECK(f.game.play() == "Nobody should say this.");
    f.llm.replies.push_back("A fine ring, that.");
    f.session.say("I bought a jewel in Rome from a Roman.");
    CHECK(f.llm.calls.size() == calls + 2);
    CHECK(f.game.play() == "A fine ring, that.");
}

namespace {

// What the session asked of the microphone: each open or close, and the passage the open
// was handed as context.
struct Listens {
    std::vector<bool> ons;
    std::vector<std::string> contexts;
    bool open = true;  // what the ear answers: whether it opened
    std::function<bool(bool, std::string_view)> hook() {
        return [this](bool on, std::string_view context) {
            ons.push_back(on);
            contexts.emplace_back(context);
            return on && open;
        };
    }
};

}  // namespace

TEST_CASE("the talk button opens the ear on the conversation so far, and what it hears goes to the slot") {
    Fixture f;
    LogTailer tailer(f.game.log());
    Listens listens;
    {
        Listener listener;
        listener.on_say = [&f](std::string_view piece) { f.spoken.emplace_back(piece); };
        listener.on_status = [&f](std::string_view text) { f.statuses.emplace_back(text); };
        listener.on_listen = listens.hook();
        f.session.set_listener(std::move(listener));
    }
    f.llm.replies.push_back("God be with you. I am Bartel, of Kuttenberg.");
    f.llm.replies.push_back("The mill is down by the river.");
    f.game.begin(kBartel);
    f.drain(tailer);
    REQUIRE(f.game.play() == "God be with you. I am Bartel, of Kuttenberg.");
    f.drain(tailer);

    // Nothing heard before the button is down reaches the game.
    f.session.heard("where");
    CHECK(f.game.hook(1).empty());
    CHECK_FALSE(f.session.listening());

    // The player pressed the talk button on a menu with the say row: the mod logs a voice
    // start. The ear opens with the names said so far to lean towards.
    f.game.say("<12:04:41> [moonshine_names] BRIDGE say start voice");
    f.drain(tailer);
    CHECK(f.session.listening());
    REQUIRE(listens.ons.size() == 1);
    CHECK(listens.ons.back());
    CHECK(listens.contexts.back().find("Bartel") != std::string::npos);
    CHECK(listens.contexts.back().find("Kuttenberg") != std::string::npos);
    // No guessing at the rows while the ear has the cores.
    CHECK_FALSE(f.session.has_speculation());

    // The words so far go to the slot, escaped for Lua and flagged unfinished, and only
    // as they change: the same words again are not a hook, and nothing is sent again
    // within the mod's beat.
    f.session.heard("where is");
    CHECK(f.game.hook(1) == "Moonshine.SayHeard(\"where is\", false)\n");
    f.session.heard("where is");
    CHECK(f.game.hook(2).empty());
    f.session.heard("where is the \"miller\"");
    CHECK(f.game.hook(2).empty());  // too soon after the last
    std::this_thread::sleep_for(std::chrono::milliseconds(450));
    f.session.heard("where is the \"miller\"");
    CHECK(f.game.hook(2) == "Moonshine.SayHeard(\"where is the \\\"miller\\\"\", false)\n");
    // The transcriber calling the line finished goes at once, beat or no beat, since it
    // is what the player is waiting on; and it is not said twice.
    f.session.heard("where is the \"miller\"", true);
    CHECK(f.game.hook(3) == "Moonshine.SayHeard(\"where is the \\\"miller\\\"\", true)\n");
    f.session.heard("where is the \"miller\"", true);
    CHECK(f.game.hook(4).empty());

    // The mod sent it on the button coming up: the pick carries the words, the stop closes
    // the ear, and the said line that follows is answered as a typed line, judge and all
    // -- the say intent is nobody's row.
    f.game.say("<12:04:45> [moonshine_names] BRIDGE picked 1 say -- Where is the miller?");
    f.game.say("<12:04:45> [moonshine_names] BRIDGE say stop -- sent");
    f.game.typed("Where is the miller?");
    f.drain(tailer);
    CHECK_FALSE(f.session.listening());
    REQUIRE(listens.ons.size() == 2);
    CHECK_FALSE(listens.ons.back());
    CHECK(f.game.play() == "The mill is down by the river.");
    const std::vector<Message>& sent = f.llm.last().messages;
    const auto asked = std::find_if(sent.begin(), sent.end(), [](const Message& message) {
        return message.role == "user" && message.content.find("Where is the miller?") != std::string::npos;
    });
    CHECK(asked != sent.end());
    const auto picked = std::find_if(f.statuses.begin(), f.statuses.end(), [](const std::string& s) {
        return s.find("picked as") != std::string::npos;
    });
    CHECK(picked == f.statuses.end());

    // Heard after the stop is nothing; a second stop is nothing.
    std::this_thread::sleep_for(std::chrono::milliseconds(450));
    f.session.heard("more words", true);
    CHECK(f.game.hook(4).empty());
    f.game.say("<12:04:46> BRIDGE say stop -- back");
    f.drain(tailer);
    CHECK(listens.ons.size() == 2);

    // The next press hears the whole exchange, the player's line included.
    f.game.say("<12:04:50> [moonshine_names] BRIDGE say start voice");
    f.drain(tailer);
    REQUIRE(listens.ons.size() == 3);
    CHECK(listens.contexts.back().find("Where is the miller?") != std::string::npos);
    CHECK(listens.contexts.back().find("down by the river") != std::string::npos);
}

TEST_CASE("the say row picked is typed into, and the ear stays shut") {
    Fixture f;
    LogTailer tailer(f.game.log());
    Listens listens;
    {
        Listener listener;
        listener.on_status = [&f](std::string_view text) { f.statuses.emplace_back(text); };
        listener.on_listen = listens.hook();
        f.session.set_listener(std::move(listener));
    }
    f.with_greeting("What is it?");
    f.game.begin(kBartel);
    f.drain(tailer);
    REQUIRE(f.game.play() == "What is it?");
    f.drain(tailer);

    f.game.say("<12:04:41> [moonshine_names] BRIDGE picked 4 say -- ");
    f.game.say("<12:04:41> [moonshine_names] BRIDGE say start typed");
    f.drain(tailer);
    CHECK_FALSE(f.session.listening());
    CHECK(listens.ons.empty());
    // The model is free to guess at the rows meanwhile: nobody has the cores.
    CHECK(f.session.has_speculation());
    // And nothing heard goes anywhere, since nothing is being heard.
    f.session.heard("where is", true);
    CHECK(f.game.hook(1).empty());
    f.game.say("<12:04:46> BRIDGE say stop -- back");
    f.drain(tailer);
    CHECK(listens.ons.empty());
}

TEST_CASE("a build with no ear hands the slot to the keyboard") {
    Fixture f;
    Listens listens;
    listens.open = false;
    {
        Listener listener;
        listener.on_status = [&f](std::string_view text) { f.statuses.emplace_back(text); };
        listener.on_listen = listens.hook();
        f.session.set_listener(std::move(listener));
    }
    f.with_greeting("What is it?");
    f.session.handle({Marker::Begin, 0, kBartel});
    f.session.handle({Marker::SayStart, 0, {}, {}, {}, "voice"});
    CHECK_FALSE(f.session.listening());
    CHECK(f.game.hook(1) == "Moonshine.SayDeaf()\n");
    // And so does a session with nobody on the other end of on_listen at all.
    Fixture g;
    g.with_greeting("What is it?");
    g.session.handle({Marker::Begin, 0, kBartel});
    g.session.handle({Marker::SayStart, 0, {}, {}, {}, "voice"});
    CHECK_FALSE(g.session.listening());
    CHECK(g.game.hook(1) == "Moonshine.SayDeaf()\n");
}

TEST_CASE("the conversation ending closes the ear") {
    Fixture f;
    Listens listens;
    {
        Listener listener;
        listener.on_listen = listens.hook();
        f.session.set_listener(std::move(listener));
    }
    f.with_greeting("What is it?");
    f.session.handle({Marker::Begin, 0, kBartel});
    f.session.handle({Marker::SayStart, 0, {}, {}, {}, "voice"});
    REQUIRE(f.session.listening());
    f.session.handle({Marker::Left, 0, {}});
    CHECK_FALSE(f.session.listening());
    REQUIRE(listens.ons.size() == 2);
    CHECK_FALSE(listens.ons.back());
    // And a start with nobody to talk to is not a start.
    f.session.handle({Marker::SayStart, 0, {}, {}, {}, "voice"});
    CHECK_FALSE(f.session.listening());
    CHECK(listens.ons.size() == 2);
}

TEST_CASE("a line typed at a closed conversation is reported, not answered") {
    Fixture f;
    LogTailer tailer(f.game.log());
    f.llm.replies.push_back("Nobody should say this.");

    f.game.typed("Hello?");
    f.drain(tailer);
    CHECK(f.llm.calls.empty());
    CHECK_FALSE(f.game.play().has_value());
    const auto told = std::find_if(f.statuses.begin(), f.statuses.end(), [](const std::string& s) {
        return s.find("nobody is listening") != std::string::npos;
    });
    CHECK(told != f.statuses.end());
}

TEST_CASE("the turn counter carries across conversations, because file names must") {
    Fixture f;
    LogTailer tailer(f.game.log());
    f.llm.replies = {"God be with you.", "Fare well.", "What do you want?"};

    f.game.begin(kBartel);
    f.drain(tailer);
    f.game.play();
    f.drain(tailer);
    f.session.say("Good day.");
    f.game.play();
    f.drain(tailer);
    REQUIRE(f.session.played() == 2);

    f.game.left();
    f.drain(tailer);
    CHECK_FALSE(f.session.talking());

    // The next person starts at turn 3. The engine caches what it reads by path, so
    // starting again at one would hand them words already spoken.
    f.game.begin(kStranger);
    f.drain(tailer);
    CHECK(f.game.has_turn(3));
    CHECK(f.game.play() == "What do you want?");
}

TEST_CASE("a new conversation does not inherit the last one's history") {
    Fixture f;
    f.llm.replies = {"God be with you.", "A fine day.", "What do you want?"};
    f.session.handle({Marker::Begin, 0, kBartel});
    f.game.play();
    f.session.handle({Marker::Played, 1, {}});
    f.session.say("Good day to you.");
    REQUIRE(f.session.history().size() == 3);

    f.session.handle({Marker::Left, 0, {}});
    f.session.handle({Marker::Begin, 0, kStranger});

    // The greeting only, and no trace of the previous conversation in the prompt.
    CHECK(f.session.history().size() == 1);
    for (const Message& message : f.llm.last().messages) {
        CHECK(message.content.find("Good day to you.") == std::string::npos);
    }
}

TEST_CASE("somebody the database does not know is still talked to") {
    Fixture f;
    f.llm.replies.push_back("What do you want?");
    // A save from before the generator ran has souls with no sheet. Standing mute
    // in front of them is worse than being vague.
    f.session.handle({Marker::Begin, 0, kStranger});
    CHECK(f.session.npc() == "Stranger");
    CHECK(f.game.play() == "What do you want?");
}

TEST_CASE("a conversation with nobody named still opens") {
    Fixture f;
    f.llm.replies.push_back("Hm?");
    f.session.handle({Marker::Begin, 0, ""});
    CHECK(f.game.play() == "Hm?");
}

TEST_CASE("the opening line is told that somebody has walked up") {
    Fixture f;
    f.llm.replies.push_back("God be with you, traveller.");
    f.session.handle({Marker::Begin, 0, kBartel});

    // A blank turn is not a prompt. Handed one, the model free-associates from the
    // sheet and greets somebody who is not there.
    const Message& player = f.llm.last().messages.back();
    CHECK(player.role == "user");
    CHECK_FALSE(player.content.empty());
    CHECK(player.content == std::string(kApproached));

    // And the direction is not carried in the history as though the player said it.
    REQUIRE(f.session.history().size() == 1);
    CHECK(f.session.history()[0].role == "assistant");
}

TEST_CASE("the status line says what the world was, and says nothing when it was not read") {
    // The only place in play that shows whether the mod managed to read the clock at all. An
    // hour nobody read is not mentioned, and that is indistinguishable from a dry morning
    // nobody remarked on -- so without this line a mod a lap behind looks exactly like fine
    // weather, and the prompt quietly loses a sentence.
    Fixture f;
    f.llm.replies.push_back("God be with you.");
    f.session.handle({Marker::Begin, 0, kBartel, "none", {.hour = 19.5, .rain = 0.8}});
    REQUIRE_FALSE(f.statuses.empty());
    CHECK(f.statuses[0] == "talking to Bartel (kkut_additive_man_47), evening, pouring with rain");

    Fixture silent;
    silent.llm.replies.push_back("God be with you.");
    silent.session.handle({Marker::Begin, 0, kBartel});
    REQUIRE_FALSE(silent.statuses.empty());
    CHECK(silent.statuses[0] == "talking to Bartel (kkut_additive_man_47)");
}

TEST_CASE("a turn is taken off disk once the game has said it") {
    Fixture f;
    f.llm.replies.push_back("God be with you.");
    f.session.handle({Marker::Begin, 0, kBartel});
    REQUIRE(f.game.has_turn(1));

    f.session.handle({Marker::Played, 1, {}});
    // The engine has the words cached by now, so the file is only a hazard: after a
    // relaunch the mod counts from one again and would find this and say it.
    CHECK_FALSE(f.game.has_turn(1));
}

TEST_CASE("a restart resets the count and clears what was left on disk") {
    Fixture f;
    LogTailer tailer(f.game.log());
    f.llm.replies = {"God be with you.", "Fare well.", "Good morrow."};

    f.game.begin(kBartel);
    f.drain(tailer);
    f.game.play();
    f.drain(tailer);
    f.session.say("Good day.");
    f.drain(tailer);
    REQUIRE(f.game.has_turn(2));

    f.game.launch();
    f.game.begin(kBartel);
    f.drain(tailer);

    // The mod counts from one again after a reload, so this has to as well, and
    // turn 2 from the last run must not be sitting there to be walked into.
    CHECK_FALSE(f.game.has_turn(2));
    CHECK(f.game.play() == "Good morrow.");
}

TEST_CASE("the world text comes before the character sheet, so the prefix is shared") {
    Fixture f;
    f.llm.replies.push_back("God be with you.");
    f.session.handle({Marker::Begin, 0, kBartel});

    const std::string& system = StubLlm::system_of(f.llm.last()).content;
    const std::size_t world = system.find("Bohemia, 1403");
    const std::size_t sheet = system.find("Bartel is a varlet");
    REQUIRE(world != std::string::npos);
    REQUIRE(sheet != std::string::npos);
    CHECK(world < sheet);
}

TEST_CASE("the player's silence is not a turn") {
    Fixture f;
    f.llm.replies.push_back("God be with you.");
    f.session.handle({Marker::Begin, 0, kBartel});
    f.game.play();
    f.session.handle({Marker::Played, 1, {}});

    const std::size_t asked = f.llm.calls.size();
    // A failed transcription and a player saying nothing look the same from here,
    // and neither should spend a turn.
    f.session.say("");
    CHECK(f.llm.calls.size() == asked);
    CHECK_FALSE(f.game.has_turn(2));
}

TEST_CASE("nothing is said to a conversation that is not open") {
    Fixture f;
    f.llm.replies.push_back("Nobody asked.");
    f.session.say("Hello?");
    CHECK(f.llm.calls.empty());
    CHECK_FALSE(f.game.has_turn(1));
}

TEST_CASE("the reply is handed over in speakable pieces as it streams") {
    Fixture f;
    f.llm.replies.push_back(
        "God be with you, traveller. Rattay is a day's ride east of here. "
        "Mind the road after dark.");
    f.session.handle({Marker::Begin, 0, kBartel});

    // More than one piece, so the voice starts before the reply is finished, and
    // every piece is long enough not to run the audio dry.
    REQUIRE(f.spoken.size() > 1);
    for (const std::string& piece : f.spoken) CHECK_FALSE(piece.empty());

    // The game, with updates held back, gets the whole reply as one turn.
    const std::optional<std::string> said = f.game.play();
    REQUIRE(said.has_value());
    CHECK(*said ==
          "God be with you, traveller. Rattay is a day's ride east of here. "
          "Mind the road after dark.");
    CHECK_FALSE(f.game.play().has_value());
}

TEST_CASE("the reply reaches the screen as it is written, not when it is finished") {
    Fixture f;
    f.session.set_stream_interval(std::chrono::milliseconds(0));
    f.llm.chunk = 4;
    f.llm.replies.push_back(" God be with you, traveller.");
    f.session.handle({Marker::Begin, 0, kBartel});

    // A turn per update, each the text so far and each but the last flagged @more, so
    // the mod replaces the line rather than starting another and keeps the keyboard shut.
    // The model's opening blank never reaches the screen.
    std::vector<std::string> shown;
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    REQUIRE(shown.size() > 2);
    CHECK(shown.front() == "God");
    CHECK(shown.back() == "God be with you, traveller.");
    for (std::size_t i = 0; i < shown.size(); ++i) {
        const int turn = static_cast<int>(i) + 1;
        const bool last = i + 1 == shown.size();
        CHECK(f.game.whole(turn).rfind("@more ", 0) == (last ? std::string::npos : 0));
        // Each update carries everything before it.
        if (i > 0) CHECK(shown[i].rfind(shown[i - 1], 0) == 0);
    }

    // The voice was still given the reply in one speakable piece, and the history holds
    // it whole.
    REQUIRE(f.spoken.size() == 1);
    CHECK(f.spoken.front() == "God be with you, traveller.");
    REQUIRE(f.session.history().size() == 1);
    CHECK(f.session.history().back().content == "God be with you, traveller.");
}

TEST_CASE("a voiced reply is spoken a sentence at a time as it is written, and the mod told of each piece") {
    Fixture f;
    f.session.set_stream_interval(std::chrono::milliseconds(0));
    f.session.set_voiced(true);
    f.llm.chunk = 4;
    // Each sentence long enough to be a piece on its own (the buffer holds short ones
    // back until there is a mouthful).
    const std::string one = "God be with you, traveller, and welcome to Rattay town.";
    const std::string two = "The well is a day's ride east of here, past the mill.";
    const std::string three = "Mind the road after dark, there are bandits about these days.";
    f.llm.replies.push_back(one + " " + two + " " + three);

    // The voice is handed each piece the moment it is whole, while the model still writes,
    // and reports what it has finished when the session asks between chunks.
    std::vector<std::string> voiced;
    std::vector<std::string> finished;
    Listener listener;
    listener.on_say = [&f](std::string_view piece) { f.spoken.emplace_back(piece); };
    listener.on_speak_piece = [&voiced](std::string_view piece) { voiced.emplace_back(piece); };
    listener.take_spoken = [&voiced, &finished] {
        std::vector<std::string> done(voiced.begin() + static_cast<long>(finished.size()), voiced.end());
        finished.insert(finished.end(), done.begin(), done.end());
        return done;
    };
    f.session.set_listener(std::move(listener));
    f.session.handle({Marker::Begin, 0, kBartel});

    REQUIRE(voiced.size() == 3);
    CHECK(voiced[0] == one);
    CHECK(voiced[1] == two);
    CHECK(voiced[2] == three);
    CHECK(voiced == f.spoken);

    // Every piece is announced to the mod exactly once, as "@lip <len>:<words>" in front
    // of a turn, the length counting the bytes the mod will read; and the last turn is
    // the whole reply, which the session knows was the one spoken in pieces.
    std::string last;
    while (const std::optional<std::string> update = f.game.play()) last = *update;
    std::vector<std::string> announced;
    for (const std::string& directive : f.game.directives()) {
        if (directive.rfind("@lip ", 0) != 0) continue;
        announced.push_back(directive.substr(directive.find(':') + 1));
    }
    CHECK(announced == std::vector<std::string>{one, two, three});
    CHECK(last == one + " " + two + " " + three);
    CHECK(f.session.pieced(last));
    CHECK_FALSE(f.session.pieced(one));
    // The voice was asked what it had finished while the reply was still being written.
    CHECK(finished.size() == 3);
}

TEST_CASE("while the voice is on a sentence, the screen is shown the reply no further than its end") {
    Fixture f;
    f.session.set_stream_interval(std::chrono::milliseconds(0));
    f.session.set_voiced(true);
    f.llm.chunk = 4;
    const std::string one = "God be with you, traveller, and welcome to Rattay town.";
    const std::string two = "The well is a day's ride east of here, past the mill.";
    f.llm.replies.push_back(one + " " + two);

    // A voice that never gets to the end of the first sentence while the reply is written.
    // The sentence completes on the blank after its full stop, which comes glued to the
    // first word of the next ("town. The"): that word was on the screen for the length of
    // the sentence before this (2 Nov 2026).
    std::vector<std::string> voiced;
    Listener listener;
    listener.on_say = [&f](std::string_view piece) { f.spoken.emplace_back(piece); };
    listener.on_speak_piece = [&voiced](std::string_view piece) { voiced.emplace_back(piece); };
    listener.take_spoken = [] { return std::vector<std::string>{}; };
    f.session.set_listener(std::move(listener));
    f.session.handle({Marker::Begin, 0, kBartel});
    REQUIRE(voiced.size() == 2);

    std::vector<std::string> shown;
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    REQUIRE(shown.size() > 2);
    // The whole first sentence was shown, on its own, the moment the voice was given it...
    CHECK(std::find(shown.begin(), shown.end(), one) != shown.end());
    // ...and no update before the last went past it. The last is the finished reply, which
    // ends the turn whatever the voice is doing.
    for (std::size_t i = 0; i + 1 < shown.size(); ++i) {
        CHECK(shown[i].size() <= one.size());
        CHECK(one.rfind(shown[i], 0) == 0);
    }
    CHECK(shown.back() == one + " " + two);
}

TEST_CASE("once the voice has finished a sentence, the next one streams to the screen as it is written") {
    Fixture f;
    f.session.set_stream_interval(std::chrono::milliseconds(0));
    f.session.set_voiced(true);
    f.llm.chunk = 4;
    const std::string one = "God be with you, traveller, and welcome to Rattay town.";
    const std::string two = "The well is a day's ride east of here, past the mill.";
    f.llm.replies.push_back(one + " " + two);

    // The voice reports a piece finished the first time it is asked after being given it.
    std::vector<std::string> voiced;
    std::size_t reported = 0;
    Listener listener;
    listener.on_say = [&f](std::string_view piece) { f.spoken.emplace_back(piece); };
    listener.on_speak_piece = [&voiced](std::string_view piece) { voiced.emplace_back(piece); };
    listener.take_spoken = [&voiced, &reported] {
        std::vector<std::string> done(voiced.begin() + static_cast<long>(reported), voiced.end());
        reported = voiced.size();
        return done;
    };
    f.session.set_listener(std::move(listener));
    f.session.handle({Marker::Begin, 0, kBartel});

    std::vector<std::string> shown;
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    // Updates longer than the first sentence but shorter than the whole: the second
    // sentence arriving a few characters at a time.
    const std::string whole = one + " " + two;
    int partial = 0;
    for (const std::string& update : shown) {
        if (update.size() > one.size() && update.size() < whole.size()) ++partial;
    }
    CHECK(partial > 2);
    CHECK(shown.back() == whole);
}

TEST_CASE("a reply the player skips while it is being written ends where the screen had it") {
    Fixture f;
    f.session.set_stream_interval(std::chrono::milliseconds(0));
    f.session.set_voiced(true);
    f.llm.chunk = 4;
    const std::string one = "God be with you, traveller, and welcome to Rattay town.";
    const std::string two = "The well is a day's ride east of here, past the mill.";
    const std::string three = "Mind the road after dark, there are bandits about these days.";
    f.llm.replies.push_back(one + " " + two + " " + three);

    // The voice keeps the first sentence going; the player taps skip once the screen has
    // had the second one for a while. The skip is asked about with the turn the reply's
    // first update went out as; one before that would be a skip of the line before it.
    std::vector<std::string> voiced;
    std::vector<int> asked_with;
    bool reported = false;
    Listener listener;
    listener.on_say = [&f](std::string_view piece) { f.spoken.emplace_back(piece); };
    listener.on_speak_piece = [&voiced](std::string_view piece) { voiced.emplace_back(piece); };
    listener.take_spoken = [&voiced, &reported] {
        // The first piece is finished with the first time it is asked about, so the
        // second sentence streams; the rest never are.
        std::vector<std::string> done;
        if (!reported && !voiced.empty()) {
            reported = true;
            done.push_back(voiced.front());
        }
        return done;
    };
    listener.skipped = [&asked_with, &f, &two](int first_turn) {
        asked_with.push_back(first_turn);
        // Skip once the second sentence is well under way on the screen: the latest turn
        // written carries its first twenty characters.
        int latest = 0;
        while (f.game.has_turn(latest + 1)) ++latest;
        return latest > 0 && f.game.whole(latest).find(two.substr(0, 20)) != std::string::npos;
    };
    f.session.set_listener(std::move(listener));
    f.session.handle({Marker::Begin, 0, kBartel});

    // Asked with the first turn of the reply, every time.
    REQUIRE_FALSE(asked_with.empty());
    for (const int turn : asked_with) CHECK(turn == 1);
    // The model was stopped: only the first two sentences were ever started, and the
    // third never reached the voice.
    CHECK(voiced.size() == 1);

    std::vector<std::string> shown;
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    REQUIRE(shown.size() > 2);
    // The reply ends at the last update the screen had, which is what the history holds.
    CHECK(shown.back() == shown[shown.size() - 2]);
    CHECK(shown.back().rfind(one, 0) == 0);
    CHECK(shown.back().size() < (one + " " + two).size());
    REQUIRE(f.session.history().size() == 1);
    CHECK(f.session.history().back().content == shown.back());
    // And the cut reply is the one the voice had in pieces, so the mod's marker for it is
    // nothing to speak.
    CHECK(f.session.pieced(shown.back()));
    // No piece is announced on the finishing turn: the mod has nothing to wait for.
    const std::vector<std::string>& directives = f.game.directives();
    const long lips = std::count_if(directives.begin(), directives.end(), [](const std::string& d) {
        return d.rfind("@lip ", 0) == 0;
    });
    CHECK(lips == 1);
}

TEST_CASE("a reply that opens by repeating the last line loses the repeat, and never shows it") {
    Fixture f;
    f.session.set_stream_interval(std::chrono::milliseconds(0));
    f.llm.chunk = 5;
    f.with_greeting("What do you want?");
    f.session.handle({Marker::Begin, 0, kBartel});
    CHECK(f.game.play() == "What do you want?");

    // What qwen3:4b did on every pick of the first seed: the greeting again, then the answer.
    f.llm.replies.push_back("What do you want? Julian has my axe. Fifty groschen to get it back.");
    f.session.say("Is there anything I can help you with?");
    std::vector<std::string> shown;
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    REQUIRE_FALSE(shown.empty());
    // Nothing went to the screen while the text so far could still have been the copy, and
    // what did go never began with the old line.
    for (const std::string& update : shown) {
        CHECK(update.rfind("What do you want?", 0) == std::string::npos);
        CHECK(std::string("Julian has my axe. Fifty groschen to get it back.").rfind(update, 0) == 0);
    }
    CHECK(shown.back() == "Julian has my axe. Fifty groschen to get it back.");
    CHECK(f.session.history().back().content == "Julian has my axe. Fifty groschen to get it back.");
    bool noted = false;
    for (const std::string& line : f.statuses) {
        if (line.find("repeating the last line") != std::string::npos) noted = true;
    }
    CHECK(noted);

    // The voice was never given the copy either: it spoke the greeting once, as the greeting.
    int greeted = 0;
    for (const std::string& piece : f.spoken) {
        if (piece.find("What do you want?") != std::string::npos) ++greeted;
    }
    CHECK(greeted == 1);

    // A reply that is nothing but the repeat never reaches the game; the model is asked
    // once more, a little freer, and that answer is the one said.
    const std::size_t calls = f.llm.calls.size();
    f.llm.replies.push_back("Julian has my axe. Fifty groschen to get it back.");
    f.llm.replies.push_back("Are you deaf? Julian. The axe. Fifty groschen.");
    f.session.say("Say that again?");
    shown.clear();
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    REQUIRE_FALSE(shown.empty());
    for (const std::string& update : shown) CHECK(update.find("has my axe") == std::string::npos);
    CHECK(shown.back() == "Are you deaf? Julian. The axe. Fifty groschen.");
    REQUIRE(f.llm.calls.size() >= calls + 2);
    CHECK(f.llm.calls[calls + 1].options.temperature > f.llm.calls[calls].options.temperature);
    // Told plainly the second time, in the turn and not in the history kept afterwards.
    CHECK(f.llm.calls[calls].messages.back().content == "Say that again?");
    CHECK(f.llm.calls[calls + 1].messages.back().content.find("Do not say it again") !=
          std::string::npos);
    CHECK(f.session.history()[f.session.history().size() - 2].content == "Say that again?");

    // Twice a copy, and it is said as it stands rather than leaving the game holding.
    f.llm.replies.push_back("Are you deaf? Julian. The axe. Fifty groschen.");
    f.llm.replies.push_back("Are you deaf? Julian. The axe. Fifty groschen.");
    f.session.say("Once more?");
    shown.clear();
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    REQUIRE_FALSE(shown.empty());
    CHECK(shown.back() == "Are you deaf? Julian. The axe. Fifty groschen.");
    CHECK(shown.size() == 1);  // held back throughout, then the whole line at the end
}

TEST_CASE("what the model writes of what the person does never reaches the screen, the voice or the history") {
    Fixture f;
    f.session.set_stream_interval(std::chrono::milliseconds(0));
    f.llm.chunk = 3;
    // As Claude Haiku wrote them on 17 Nov 2026, one at the head of every reply.
    f.llm.replies.push_back(
        "*rubs hands together and glances at the ground* Doing as well as a man can, God willing. "
        "*crosses himself* The rain has got into everything I own.");
    f.session.handle({Marker::Begin, 0, kBartel});

    const std::string words = "Doing as well as a man can, God willing. The rain has got into everything I own.";
    std::vector<std::string> shown;
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    REQUIRE(shown.size() > 2);
    for (const std::string& update : shown) {
        CHECK(update.find('*') == std::string::npos);
        CHECK(words.rfind(update, 0) == 0);  // each update is the words so far, and only words
    }
    CHECK(shown.back() == words);
    std::string voiced;
    for (const std::string& piece : f.spoken) voiced += (voiced.empty() ? "" : " ") + piece;
    CHECK(voiced == words);
    REQUIRE(f.session.history().size() == 1);
    CHECK(f.session.history().back().content == words);
    bool noted = false;
    for (const std::string& line : f.statuses) {
        if (line.find("stage direction") != std::string::npos) noted = true;
    }
    CHECK(noted);

    // A reply that is all direction has nothing to say: the model is asked once more, told
    // to speak, and that telling is not kept.
    const std::size_t calls = f.llm.calls.size();
    f.llm.replies.push_back("*nods slowly and looks away*");
    f.llm.replies.push_back("Aye, sir. That is so.");
    f.session.say("Is the road to Kuttenberg open?");
    shown.clear();
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    REQUIRE_FALSE(shown.empty());
    CHECK(shown.back() == "Aye, sir. That is so.");
    REQUIRE(f.llm.calls.size() == calls + 2);
    CHECK(f.llm.calls[calls + 1].messages.back().content.find("Answer in words") != std::string::npos);
    CHECK(f.session.history()[f.session.history().size() - 2].content == "Is the road to Kuttenberg open?");

    // A reply that leaks a fake user turn + bracketed prompt directives is stripped to empty,
    // triggering a clean retry rather than showing prompt text to the player.
    const std::size_t leak_calls = f.llm.calls.size();
    f.llm.replies.push_back(
        "user\nI am not your enemy. [If they asked about something in particular, say so.]");
    f.llm.replies.push_back("I don't know you from Adam, lad.");
    f.session.say("I am no spy.");
    shown.clear();
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    REQUIRE_FALSE(shown.empty());
    CHECK(shown.back() == "I don't know you from Adam, lad.");
    REQUIRE(f.llm.calls.size() == leak_calls + 2);

    // A reply that starts reciting the character sheet ("You are Bartel...") is aborted
    // immediately before any word reaches the game or voice, and retried at cooler temp.
    const std::size_t sheet_calls = f.llm.calls.size();
    f.spoken.clear();
    f.llm.replies.push_back(
        "You are Bartel, a woodcutter in Kuttenberg. You have spoken with Henry once before.");
    f.llm.replies.push_back("Same day, is it? Well, God bless us both.");
    f.session.say("We share the same name-day.");
    shown.clear();
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    REQUIRE_FALSE(shown.empty());
    CHECK(shown.back() == "Same day, is it? Well, God bless us both.");
    for (const std::string& s : shown) CHECK(s.find("You are Bartel") == std::string::npos);
    for (const std::string& s : f.spoken) CHECK(s.find("You are Bartel") == std::string::npos);
    REQUIRE(f.llm.calls.size() == sheet_calls + 2);
}

TEST_CASE("qa_freeform mode skips the duplicate opening greeting and offers the menu immediately") {
    Fixture f;
    f.session.set_menu(true);
    f.with_greeting("Good day to you, lad.");
    Approach app;
    app.mode = "qa_freeform";
    Event ev;
    ev.marker = Marker::Begin;
    ev.soul = kBartel;
    ev.approach = app;
    f.session.handle(ev);
    // No spoken greeting turn was emitted; instead the menu (@rows) was offered directly.
    CHECK(f.spoken.empty());
    CHECK(f.llm.calls.empty());
    REQUIRE(f.session.history().size() == 1);
    CHECK(f.session.history().front().content == "Good day to you, lad.");
    const std::string raw_turn = f.game.whole(1);
    CHECK(raw_turn.find("@rows ") != std::string::npos);
    const std::optional<std::string> first_turn = f.game.play();
    REQUIRE(first_turn.has_value());
    CHECK(first_turn->empty());
}

namespace {

// Lines about his wife on one axis and about his money on another; everything else,
// the ways of offering help among it, far from both.
class WifeAndMoney : public Embedder {
public:
    std::vector<float> embed(std::string_view text, bool) override {
        std::vector<float> v(4, 0.0f);
        const std::string line(text);
        v[line.find("wife") != std::string::npos ? 0 : line.find("money") != std::string::npos ? 1 : 3] = 1.0f;
        return v;
    }
    int dim() const override { return 4; }
    std::string describe() const override { return "stub"; }
};

}  // namespace

TEST_CASE("the price of what he will not say is named once in a conversation, and again in the next") {
    Fixture f;
    WifeAndMoney embedder;
    KnowledgeBase base{"/nonexistent/npcs.sqlite"};
    KnowledgeDirector director{embedder, base};
    SoulIndex index;
    const auto kept = [](std::string id, std::string answer, std::string withheld) {
        KbItem item;
        item.owner = kBartel;
        item.item_id = std::move(id);
        item.trust = "confided";
        item.kind = "fact";
        item.answer = std::move(answer);
        item.withheld = std::move(withheld);
        item.price_what = "a jug of ale";
        return item;
    };
    index.add(kept("life:wife", "My wife left me for a charcoal burner.",
                   "Bring me a jug of ale and I might tell you why I sleep alone."),
              {{1.0f, 0.0f, 0.0f, 0.0f}}, {"his wife"});
    index.add(kept("life:money", "I have forty groschen buried.", "Bring me a jug of ale and I might tell you."),
              {{0.0f, 1.0f, 0.0f, 0.0f}}, {"his money"});
    director.hold(kBartel, std::move(index));
    f.session.set_knowledge(&director);

    const auto asked = [&](const std::string& line) {
        f.llm.replies.push_back("That is no business of yours.");
        f.session.say(line);
        return f.llm.last().messages.back().content;
    };
    f.with_greeting("What do you want?");
    f.session.handle({Marker::Begin, 0, kBartel});
    const std::string first = asked("Have you a wife at home?");
    CHECK(first.find("a jug of ale") != std::string::npos);
    CHECK(first.find("why I sleep alone") != std::string::npos);
    // Another thing he keeps, at the same price, and then the first thing again.
    for (const char* line : {"Where do you keep your money?", "But your wife, where is she?"}) {
        const std::string later = asked(line);
        CHECK(later.find("will not tell them yet") != std::string::npos);
        CHECK(later.find("ale") == std::string::npos);
        CHECK(later.find("do not name a price") != std::string::npos);
    }

    // The next conversation is a new one: the price is his to name again.
    f.session.handle({Marker::Left, 0, kBartel});
    f.session.handle({Marker::Begin, 0, kBartel});
    CHECK(asked("Where do you keep your money?").find("a jug of ale") != std::string::npos);
}

TEST_CASE("a reply that opens with the tail of the last line, from a sentence on, loses that too") {
    Fixture f;
    f.session.set_stream_interval(std::chrono::milliseconds(0));
    f.llm.chunk = 7;
    f.with_greeting("Hm? What is it you want, sir? The wood is still wet, and I have no time to spare.");
    f.session.handle({Marker::Begin, 0, kBartel});
    f.game.play();

    f.llm.replies.push_back("The wood is still wet, and I have no time to spare. Julian has my axe.");
    f.session.say("Is there anything I can help you with?");
    std::vector<std::string> shown;
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    REQUIRE_FALSE(shown.empty());
    for (const std::string& update : shown) CHECK(update.find("still wet") == std::string::npos);
    CHECK(shown.back() == "Julian has my axe.");

    // A short tail is not a copy: "Aye." is anyone's to say twice.
    f.llm.replies.push_back("Aye. Aye, I said.");
    f.session.say("Julian, you say?");
    f.llm.replies.push_back("Aye. Fifty groschen for it.");
    f.session.say("And the pay?");
    shown.clear();
    while (const std::optional<std::string> update = f.game.play()) shown.push_back(*update);
    REQUIRE_FALSE(shown.empty());
    CHECK(shown.back() == "Aye. Fifty groschen for it.");
}

TEST_CASE("a quest directive rides on the first update of a streamed reply, not on all") {
    // Owed commands go out with the first words to reach the game, and are then spent:
    // a directive repeated on every update would move the axe twenty times.
    Fixture f;
    f.session.set_stream_interval(std::chrono::milliseconds(0));
    f.llm.chunk = 4;
    f.llm.replies.push_back("Off you go, then, and mind the road.");
    f.session.set_persona_source(
        [](std::string_view, const Approach&, std::string_view,
           const SoulRecord&) -> std::optional<Persona> {
            Persona bartel{"Bartel", "Bartel is a varlet in Kuttenberg."};
            bartel.quest_of.id = "c00183e1da7e";
            bartel.quest_of.role = QuestRole::Giver;
            bartel.quest.opening_commands = {"complete"};
            return bartel;
        });
    f.session.handle({Marker::Begin, 0, kBartel});

    int directives = 0;
    for (int turn = 1; f.game.play().has_value(); ++turn) {
        if (f.game.whole(turn).find("@quest") != std::string::npos) ++directives;
    }
    CHECK(directives == 1);
    CHECK(f.game.whole(1).find("@quest c00183e1da7e complete") != std::string::npos);
}

TEST_CASE("a model that cannot be reached is reported, not crashed on") {
    struct Broken : Llm {
        Timing chat(const std::vector<Message>&, const Options&, const OnDelta&) override {
            throw std::runtime_error("connection refused");
        }
        std::string describe() const override { return "broken"; }
    };

    FakeGame game;
    Broken broken;
    Options options;
    TurnWriter writer(game.paths());
    Prefiller prefiller(broken, options);
    Session session(broken, writer, prefiller, options);

    std::vector<std::string> statuses;
    Listener listener;
    listener.on_status = [&](std::string_view text) { statuses.emplace_back(text); };
    session.set_listener(std::move(listener));

    session.handle({Marker::Begin, 0, kBartel});
    CHECK_FALSE(game.has_turn(1));

    bool told = false;
    for (const std::string& status : statuses) {
        if (status.find("connection refused") != std::string::npos) told = true;
    }
    CHECK(told);
}

TEST_CASE("a turn nobody could write is not remembered as said") {
    BlockedPaths blocked;
    StubLlm llm;
    Options options;
    TurnWriter writer(blocked.paths());
    Prefiller prefiller(llm, options);
    Session session(llm, writer, prefiller, options);
    llm.replies.push_back("God be with you.");
    session.handle({Marker::Begin, 0, kBartel});

    // The player heard nothing, so the model must not carry on as though it spoke.
    CHECK(session.history().empty());
}

TEST_CASE("an NPC already warmed is not warmed again on approach") {
    Fixture f;
    const Persona bartel{"Bartel", "Bartel is a varlet in Kuttenberg."};
    f.prefiller.warm_persona(kWorld, bartel);
    const std::size_t warmed = f.llm.calls.size();

    f.llm.replies.push_back("God be with you.");
    f.session.handle({Marker::Begin, 0, kBartel});

    // One call for the greeting, and no complaint about a cold open.
    CHECK(f.llm.calls.size() == warmed + 1);
    for (const std::string& status : f.statuses) {
        CHECK(status.find("opens slowly") == std::string::npos);
    }
}

// The save's record, as the mod dumps it into the log just before the begin line, and what
// the session does with it: hands it to whoever builds the persona, sends the player's words
// back for it, and folds it when it has grown.

namespace {

// A dump with two earlier conversations, one of them long enough that the two together
// run past the budget for remembered lines.
std::vector<FakeGame::Entry> grown(int words_in_first) {
    std::string wall;
    for (int i = 0; i < words_in_first; ++i) wall += "word ";
    return {
        {"gap", 100000, "rch=0.5 hour=18"},
        {"p", -1, wall},
        {"n", -1, "Enough of that."},
        {"gap", 300000, "rch=0.5 hour=9"},
        {"p", -1, "Still here?"},
        {"n", -1, "Where else."},
        {"gap", 500000, "rch=0.5 hour=12"},
    };
}

}  // namespace

TEST_CASE("the save's record reaches the persona source, whole, with the begin") {
    Fixture f;
    LogTailer tailer(f.game.log());
    SoulRecord given;
    Approach seen;
    f.session.set_persona_source(
        [&](std::string_view, const Approach& approach, std::string_view,
            const SoulRecord& record) -> std::optional<Persona> {
            given = record;
            seen = approach;
            return Persona{"Bartel", "Bartel is a varlet in Kuttenberg."};
        });
    f.llm.replies.push_back("You again.");

    f.game.dump(kBartel, 2,
                {{"gap", 1000, "rch=0.5 hour=18.5"},
                 {"p", -1, "Which way to the mill?\nAnd hurry."},
                 {"n", -1, "I said BRIDGE left, did I not?"},
                 {"gap", 90000, "rch=0.5 hour=9"}},
                "quest=c00183e1da7e accepted=true handed=false done=false");
    f.game.begin(kBartel);
    f.drain(tailer);

    CHECK(given.soul == kBartel);
    CHECK(given.met == 2);
    CHECK(given.complete);
    REQUIRE(given.memory.size() == 4);
    CHECK(given.memory[1].text == "Which way to the mill?\nAnd hurry.");
    // The escaping round-trips, so the memory of a marker is words again.
    CHECK(given.memory[2].text == "I said BRIDGE left, did I not?");
    CHECK(given.quest == "c00183e1da7e");
    CHECK(given.facts.accepted);
    // The session does not judge the record; met is for whoever builds the persona.
    CHECK_FALSE(seen.met);
    // The status line says how much came with them.
    const auto told = std::find_if(f.statuses.begin(), f.statuses.end(), [](const std::string& s) {
        return s.find("met 1 time before (3 entries remembered)") != std::string::npos;
    });
    CHECK(told != f.statuses.end());
}

TEST_CASE("a record of somebody else is not believed, and a first meeting has none") {
    Fixture f;
    LogTailer tailer(f.game.log());
    SoulRecord given;
    given.met = 99;
    f.session.set_persona_source(
        [&](std::string_view, const Approach&, std::string_view,
            const SoulRecord& record) -> std::optional<Persona> {
            given = record;
            return Persona{"Bartel", "Bartel is a varlet in Kuttenberg."};
        });
    f.llm.replies = {"Who are you?", "Who are you?"};

    // A dump for one soul followed by a begin for another: the mod did not dump for the
    // second, so the second is treated as unknown rather than given the first's memory.
    f.game.dump(kStranger, 5, {{"gap", 1000, "hour=9"}});
    f.game.begin(kBartel);
    f.drain(tailer);
    CHECK(given.empty());
    f.game.play();
    f.game.left();
    f.drain(tailer);

    // A save that has just been loaded wipes anything held from before it.
    f.game.dump(kBartel, 3, {{"gap", 1000, "hour=9"}});
    f.game.say("<12:04:31> BRIDGE state loaded via OnLoad version=1 souls=1");
    f.game.begin(kBartel);
    f.drain(tailer);
    CHECK(given.empty());
}

TEST_CASE("words the game never heard are sent to the save on the reply's turn file") {
    Fixture f;
    LogTailer tailer(f.game.log());
    f.llm.replies = {"God be with you.", "Over yonder.", "Mind the mud."};
    f.game.begin(kBartel);
    f.drain(tailer);
    REQUIRE(f.game.play() == "God be with you.");
    f.drain(tailer);

    // Typed at the app -- or heard by its microphone -- so the game has no record of it.
    f.session.say("Where is\nthe  well?");
    CHECK(f.game.play() == "Over yonder.");
    REQUIRE(f.game.remembered().size() == 1);
    CHECK(f.game.remembered()[0] == "Where is the well?");
    f.drain(tailer);

    // Typed in the game, which remembered it as it was typed: nothing to send back.
    f.game.typed("And the mill?");
    f.drain(tailer);
    CHECK(f.game.play() == "Mind the mud.");
    CHECK(f.game.remembered().size() == 1);
}

TEST_CASE("a grown record is folded after the conversation, and the fold rides the next turn") {
    Fixture f;
    LogTailer tailer(f.game.log());
    f.llm.replies = {"You again.", "Henry came to you twice: once for the way to the mill, which "
                                   "you gave him, and once to see if you were still there."};

    f.game.dump(kBartel, 3, grown(700), "", 4);
    f.game.begin(kBartel);
    f.drain(tailer);
    REQUIRE(f.game.play() == "You again.");
    f.drain(tailer);
    CHECK(f.session.pending().empty());

    // The player walks away: the fold is planned, and the poller does it between looks at
    // the log -- cold and briefly -- after which the directive waits for a turn file.
    f.game.left();
    f.drain(tailer);
    CHECK(f.llm.calls.size() == 1);
    REQUIRE(f.session.has_speculation());
    CHECK_FALSE(f.session.speculate([] { return false; }));
    CHECK_FALSE(f.session.has_speculation());
    REQUIRE(f.llm.calls.size() == 2);
    const StubLlm::Call& fold = f.llm.last();
    CHECK(fold.options.temperature == doctest::Approx(0.3));
    CHECK(fold.messages[0].content.find("Bartel") != std::string::npos);
    CHECK(fold.messages[1].content.find("You: Enough of that.") != std::string::npos);
    REQUIRE(f.session.pending().size() == 1);
    // Everything before the conversation that just happened: six entries, at revision 4.
    CHECK(f.session.pending()[0].rfind("@memory " + kBartel + " compact 4 6 ", 0) == 0);

    // The next conversation, with anybody, carries it on its first turn.
    f.llm.replies.push_back("Who are you?");
    f.game.begin(kStranger);
    f.drain(tailer);
    REQUIRE(f.game.play() == "Who are you?");
    REQUIRE(f.game.directives().size() == 1);
    CHECK(f.game.directives()[0].find("compact 4 6 ") != std::string::npos);
    CHECK(f.game.directives()[0].find("once for the way to the mill") != std::string::npos);
    CHECK(f.session.pending().empty());
}

TEST_CASE("a fold the model botches is refused, and a record under budget is left alone") {
    Fixture f;
    LogTailer tailer(f.game.log());

    // A transcript instead of a paragraph.
    f.llm.replies = {"You again.", "Henry: Still here? You: Where else."};
    f.game.dump(kBartel, 3, grown(700));
    f.game.begin(kBartel);
    f.drain(tailer);
    f.game.play();
    f.game.left();
    f.drain(tailer);
    REQUIRE(f.session.has_speculation());
    CHECK_FALSE(f.session.speculate([] { return false; }));
    CHECK(f.llm.calls.size() == 2);
    CHECK(f.session.pending().empty());
    CHECK_FALSE(f.session.has_speculation());
    const auto refused = std::find_if(f.statuses.begin(), f.statuses.end(), [](const std::string& s) {
        return s.find("refused") != std::string::npos;
    });
    CHECK(refused != f.statuses.end());

    // Short enough to keep as it is: the model is not asked at all.
    f.llm.replies = {"You again."};
    f.game.dump(kBartel, 3, grown(20));
    f.game.begin(kBartel);
    f.drain(tailer);
    f.game.play();
    f.game.left();
    f.drain(tailer);
    CHECK_FALSE(f.session.has_speculation());
    CHECK(f.llm.calls.size() == 3);
    CHECK(f.session.pending().empty());
}

TEST_CASE("a fold due is not in the way of the next begin, and is stopped by a line of the log") {
    Fixture f;
    LogTailer tailer(f.game.log());
    // The paragraph twice: the stub spends a reply on the call the log stops below.
    f.llm.replies = {"You again.", "Who are you?", "A paragraph: Henry asked the way and you gave it.",
                     "A paragraph: Henry asked the way and you gave it."};
    f.game.dump(kBartel, 3, grown(700), "", 4);
    f.game.begin(kBartel);
    f.drain(tailer);
    REQUIRE(f.game.play() == "You again.");
    f.drain(tailer);
    f.game.left();
    f.drain(tailer);
    REQUIRE(f.session.has_speculation());

    // The player walks straight up to somebody else before the poller got to the fold
    // (29 Oct 2026: Christine's 34 entries took 35 s to fold on the loop, and every soul
    // pressed on in that time got the camera and no words). The begin is answered from
    // the model at once, the fold still waiting.
    f.game.begin(kStranger);
    f.drain(tailer);
    REQUIRE(f.game.play() == "Who are you?");
    CHECK(f.llm.calls.size() == 2);
    CHECK(f.game.directives().empty());
    f.drain(tailer);
    f.game.left();
    f.drain(tailer);

    // Back between conversations, a line arriving stops the fold within a token, and it
    // is taken up again next time round; the directive then rides the next turn.
    REQUIRE(f.session.has_speculation());
    CHECK(f.session.speculate([] { return true; }));
    CHECK(f.llm.calls.size() == 3);
    REQUIRE(f.session.has_speculation());
    CHECK(f.session.pending().empty());
    CHECK_FALSE(f.session.speculate([] { return false; }));
    CHECK(f.llm.calls.size() == 4);
    CHECK_FALSE(f.session.has_speculation());
    REQUIRE(f.session.pending().size() == 1);
    CHECK(f.session.pending()[0].rfind("@memory " + kBartel + " compact 4 6 ", 0) == 0);
    const auto stopped = std::find_if(f.statuses.begin(), f.statuses.end(), [](const std::string& s) {
        return s.find("stopped 1 times by the log") != std::string::npos;
    });
    CHECK(stopped != f.statuses.end());
}

TEST_CASE("a model behind an API is asked only for what is said: no warm, and still a fold") {
    // Paid by the token (Llm::wants_warming), so the sheet's prefill that a written
    // greeting otherwise leaves for the poller is not there to do...
    Fixture f;
    f.llm.warming = false;
    LogTailer tailer(f.game.log());
    f.with_greeting("What is it? Make it quick, I have water to draw.");
    f.game.dump(kBartel, 3, grown(700), "", 4);
    f.game.begin(kBartel);
    f.drain(tailer);
    CHECK(f.game.play() == "What is it? Make it quick, I have water to draw.");
    f.drain(tailer);
    CHECK(f.llm.calls.empty());
    CHECK_FALSE(f.session.has_speculation());
    // ...and nothing complains that the soul was not warmed.
    for (const std::string& status : f.statuses) {
        CAPTURE(status);
        CHECK(status.find("not warmed") == std::string::npos);
    }

    // The reply is one call, with the whole reply's budget.
    f.llm.replies.push_back("The well, over yonder. Mind the mud.");
    f.session.say("Where can I find water?");
    CHECK(f.game.play() == "The well, over yonder. Mind the mud.");
    f.drain(tailer);
    REQUIRE(f.llm.calls.size() == 1);
    CHECK(f.llm.last().options.reply_tokens > 1);

    // What the soul remembers is still folded when it has grown: that is the save's
    // upkeep, not a guess, and is owed whoever answers.
    f.llm.replies.push_back("Henry came to you twice: once for the way to the mill, which "
                            "you gave him, and once to ask after water.");
    f.game.left();
    f.drain(tailer);
    REQUIRE(f.session.has_speculation());
    CHECK_FALSE(f.session.speculate([] { return false; }));
    CHECK(f.llm.calls.size() == 2);
    CHECK(f.llm.last().options.temperature == doctest::Approx(0.3));
}

TEST_CASE("dance: contextual menu row when music=1, @dance directive on accept, and mode=qa_dance handoff") {
    Fixture f;
    f.session.set_menu(true);
    f.session.set_persona_source(
        [](std::string_view, const Approach&, std::string_view, const SoulRecord&) -> std::optional<Persona> {
            Persona p{"Betty", "You are Betty, a bathmaid at the Adamite bathhouse.", "Evening, sir."};
            p.dance = {"female", "bathhousemaid", "bathmaid", "young", "", ""};
            return p;
        });

    // Without music=1, "Care to dance?" is NOT offered on the menu (turn 1 = greeting, turn 2 = menu).
    f.session.handle(classify("<12:00:00> [Lua] [moonshine] BRIDGE begin npc=kkut_maid_1 doing=StandingIdle rch=0.45 drt=0.10 bld=0.0"));
    CHECK(f.game.whole(2).find("Care to dance?") == std::string::npos);
    f.session.handle(classify("<12:00:01> BRIDGE played turn=2 -- menu"));
    f.session.handle(classify("<12:00:02> [Lua] [moonshine] BRIDGE left"));

    // Looking at a patron inside a tavern with music=1 after a previous music=0 conversation
    // pre-writes "Care to dance?" into the previewed opening menu (turn 4) before Talk is pressed.
    f.session.handle(classify("<12:00:30> [Lua] [moonshine] BRIDGE look npc=kkut_maid_1 doing=StandingIdle rch=0.45 drt=0.10 bld=0.0 music=1"));
    CHECK(f.game.whole(4).find("dance 14:Care to dance?") != std::string::npos);

    // With music=1, "Care to dance?" IS offered on Round 1 (turn 3 = greeting, turn 4 = menu);
    // picking it emits @dance, @memory stat danced 1, and @end on turn 5 when the LLM dance judge says YES.
    f.llm.replies.push_back("With pleasure, handsome — take my hand!");
    f.llm.replies.push_back("YES");
    f.session.handle(classify("<12:01:00> [Lua] [moonshine] BRIDGE begin npc=kkut_maid_1 doing=StandingIdle rch=0.45 drt=0.10 bld=0.0 music=1"));
    const std::string menu_turn = f.game.whole(4);
    CHECK(menu_turn.find("dance 14:Care to dance?") != std::string::npos);
    f.session.handle(classify("<12:01:01> BRIDGE played turn=4 -- menu"));

    f.session.handle(classify("<12:01:02> BRIDGE picked 3 dance -- Care to dance?"));
    f.session.handle(classify("<12:01:02> [Lua] [moonshine] BRIDGE said Care to dance?"));
    const std::string reply_turn = f.game.whole(5);
    CHECK(reply_turn.find("@dance ") != std::string::npos);
    CHECK(reply_turn.find("@memory kkut_maid_1 stat danced 1") != std::string::npos);
    CHECK(reply_turn.find("@end") != std::string::npos);
    f.session.handle(classify("<12:01:03> BRIDGE played turn=5 -- With pleasure, handsome — take my hand!"));
    f.session.handle(classify("<12:01:04> [Lua] [moonshine] BRIDGE left"));

    // Entering via mode=qa_dance from a Tier 1 menu skips re-speaking the greeting and answers immediately on turn 6.
    f.llm.replies.push_back("Aye, let's spin while the lutenist plays!");
    f.llm.replies.push_back("YES");
    f.session.handle(classify("<12:02:00> [Lua] [moonshine] BRIDGE begin npc=kkut_maid_1 doing=StandingIdle rch=0.45 drt=0.10 bld=0.0 music=1 mode=qa_dance"));
    const std::string qa_dance_turn = f.game.whole(6);
    CHECK(qa_dance_turn.find("@dance ") != std::string::npos);
    CHECK(qa_dance_turn.find("Aye, let's spin while the lutenist plays!") != std::string::npos);
    CHECK(qa_dance_turn.find("@end") != std::string::npos);
    f.session.handle(classify("<12:02:01> BRIDGE played turn=6 -- Aye, let's spin while the lutenist plays!"));
    f.session.handle(classify("<12:02:02> [Lua] [moonshine] BRIDGE left"));

    // A nuanced refusal that does not match substring heuristics is caught by the LLM dance judge (NO)
    // and cancels @dance, @memory stat danced 1, and @end.
    f.llm.replies.push_back("My slippers are worn through and the ale has gone straight to my head — ask one of the younger girls.");
    f.llm.replies.push_back("NO");
    f.session.handle(classify("<12:03:00> [Lua] [moonshine] BRIDGE begin npc=kkut_maid_1 doing=StandingIdle rch=0.45 drt=0.10 bld=0.0 music=1 mode=qa_dance"));
    const std::string refused_turn = f.game.whole(7);
    CHECK(refused_turn.find("@dance ") == std::string::npos);
    CHECK(refused_turn.find("@memory kkut_maid_1 stat danced 1") == std::string::npos);
    CHECK(refused_turn.find("@end") == std::string::npos);
}

TEST_CASE("lip sync: @lip for sentence 1 ships immediately when '.' was already streamed on the prior token") {
    Fixture f;
    f.session.set_stream_interval(std::chrono::milliseconds(0));
    f.session.set_voiced(true);
    // Token-by-token (chunk = 1) reproduces Qwen3 emitting "." as its own token (updating
    // `streamed` to the full first sentence) before the space opening sentence 2 completes
    // the SentenceBuffer piece while the voice still holds `showable()` at sentence 1.
    f.llm.chunk = 1;
    const std::string one = "Aye, brother, I'll join ye, though my feet are slow as the tide.";
    const std::string two = "Let the music flow, and may God bless the song.";
    f.llm.replies.push_back(one + " " + two);

    std::vector<std::string> voiced;
    Listener listener;
    listener.on_say = [&f](std::string_view piece) { f.spoken.emplace_back(piece); };
    listener.on_speak_piece = [&voiced](std::string_view piece) { voiced.emplace_back(piece); };
    listener.take_spoken = [] { return std::vector<std::string>{}; };
    f.session.set_listener(std::move(listener));

    f.session.handle({Marker::Begin, 0, kBartel});
    REQUIRE(voiced.size() == 2);

    const std::string want_lip = "@lip " + std::to_string(one.size()) + ":" + one;
    bool shipped_on_more = false;
    for (int t = 1;; ++t) {
        const std::string raw = f.game.whole(t);
        if (raw.empty()) break;
        if (raw.find(want_lip) != std::string::npos && raw.find("@more ") != std::string::npos) {
            shipped_on_more = true;
            break;
        }
    }
    CHECK(shipped_on_more);
}

TEST_CASE("dance_judge_messages builds a standalone 2-message YES/NO classifier prompt") {
    const auto msgs = dance_judge_messages("I'll not dance with a stranger.");
    REQUIRE(msgs.size() == 2);
    CHECK(msgs[0].role == "system");
    CHECK(msgs[1].role == "user");
    CHECK(msgs[1].content.find("I'll not dance with a stranger.") != std::string::npos);
}

TEST_CASE("dance: male_dance_bias toggle and male-only follow choice") {
    // 1. Deterministic evaluator respects male_dance_bias (default true -> male_decline; false -> ok).
    Persona male_npc;
    male_npc.name = "Peter";
    male_npc.dance = {"male", "peasant", "carpenter", "adult", "", ""};
    Approach app;
    app.music = true;
    app.charisma = 0.50;
    app.dirt = 0.10;
    app.blood = 0.0;
    SoulRecord rec;
    GuardPresence gp;
    // Use a soul whose hash mod 10 != 0 so the romantic_male cohort does not trigger.
    std::string non_cohort = "kkut_peter_1";
    if (soul_hash_mod10(non_cohort) == 0) non_cohort = "kkut_peter_2";
    const DanceVerdict with_bias =
        evaluate_dance_request(non_cohort, male_npc, app, "StandingIdle", rec, gp, /*male_dance_bias=*/true);
    CHECK_FALSE(with_bias.accepted);
    CHECK(with_bias.reason_code == "male_decline");
    const DanceVerdict no_bias =
        evaluate_dance_request(non_cohort, male_npc, app, "StandingIdle", rec, gp, /*male_dance_bias=*/false, "follow");
    CHECK(no_bias.accepted);
    CHECK(no_bias.reason_code == "ok");
    CHECK(no_bias.direction.find("let you lead") != std::string::npos);

    // 2. Session offers "Care to dance? (Let him lead)" for male NPCs and emits @dance <v> follow.
    Fixture f;
    f.session.set_menu(true);
    f.session.set_male_dance_bias(false);
    f.session.set_persona_source([&](std::string_view soul, const Approach&, std::string_view,
                                     const SoulRecord&) -> std::optional<Persona> {
        if (soul == non_cohort) {
            Persona p = male_npc;
            p.greeting = "Evening, friend.";
            return p;
        }
        return std::nullopt;
    });
    f.llm.replies = {"Gladly! I'll lead the way.", "YES", "Sure, let's take a turn!", "YES"};
    f.session.handle(classify("<12:00:00> [Lua] [moonshine] BRIDGE begin npc=" + non_cohort +
                              " doing=StandingIdle rch=0.50 drt=0.10 bld=0.0 music=1"));
    const std::string menu_turn = f.game.whole(2);
    CHECK(menu_turn.find("dance 14:Care to dance?") != std::string::npos);
    CHECK(menu_turn.find("dance_follow 29:Care to dance? (Let him lead)") != std::string::npos);
    f.session.handle(classify("<12:00:01> BRIDGE played turn=2 -- menu"));
    f.session.handle(classify("<12:00:05> BRIDGE picked 2 dance_follow -- Care to dance? (Let him lead)"));
    f.session.handle(classify("<12:00:05> [Lua] [moonshine] BRIDGE said Care to dance? (Let him lead)"));
    const std::string reply_turn = f.game.whole(3);
    CHECK(reply_turn.find("@dance ") != std::string::npos);
    CHECK(reply_turn.find(" follow ") != std::string::npos);
    f.session.handle(classify("<12:00:06> BRIDGE played turn=3 -- Gladly! I'll lead the way."));
    f.session.handle(classify("<12:00:06> [Lua] [moonshine] BRIDGE left"));

    // 3. mode=qa_dance_follow from Tier 1 menu triggers @dance <v> follow directly.
    f.session.handle(classify("<12:01:00> [Lua] [moonshine] BRIDGE begin npc=" + non_cohort +
                              " doing=StandingIdle rch=0.50 drt=0.10 bld=0.0 music=1 mode=qa_dance_follow"));
    const std::string qa_follow_turn = f.game.whole(4);
    CHECK(qa_follow_turn.find("@dance ") != std::string::npos);
    CHECK(qa_follow_turn.find(" follow ") != std::string::npos);
    // 4. Raw Qwen3 <tool_call> tags are stripped so they trigger retry instead of soft-freezing.
    CHECK(speakable("<tool_call>", true).empty());
    CHECK(speakable("Aye, let's dance!<tool_call>{\"x\":1}</tool_call>", true) == "Aye, let's dance!");
}
