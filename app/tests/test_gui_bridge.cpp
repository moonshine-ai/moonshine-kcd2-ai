// What the window can ask for and what it is told (gui/bridge.h), with no window.
//
// The page draws whatever state it is given, so the behaviour a player sees is decided
// here: which sentence is on the home screen, what Play starts, where a key goes when it
// is saved, what an update runs. Each of those is driven through call() as the page
// drives it, against a machine that is a record of what was asked of it.

#include "doctest.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "bridge.h"
#include "json.hpp"

using namespace moonshine::gui;
using json = nlohmann::json;
namespace fs = std::filesystem;

namespace {

fs::path fresh_install(const char* name) {
    const fs::path dir = fs::temp_directory_path() / "moonshine-gui-bridge-tests" / name;
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir);
    return dir;
}

void put(const fs::path& file, const std::string& text = "x") {
    fs::create_directories(file.parent_path());
    std::ofstream out(file, std::ios::binary);
    out << text;
}

std::string get(const fs::path& file) {
    std::ifstream in(file, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

bool has_arg(const Command& command, const std::string& arg) {
    return std::find(command.args.begin(), command.args.end(), arg) != command.args.end();
}

std::string arg_after(const Command& command, const std::string& flag) {
    for (std::size_t i = 0; i + 1 < command.args.size(); ++i) {
        if (command.args[i] == flag) return command.args[i + 1];
    }
    return {};
}

std::string env_of(const Command& command, const std::string& name, const std::string& otherwise = "(unset)") {
    for (const auto& [key, value] : command.env) {
        if (key == name) return value;
    }
    return otherwise;
}

// What a header carried, back as it was written.
std::string from_base64(const std::string& text) {
    static const std::string letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    unsigned held = 0;
    int bits = 0;
    for (const char c : text) {
        const std::size_t at = letters.find(c);
        if (at == std::string::npos) continue;
        held = (held << 6) | static_cast<unsigned>(at);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out += static_cast<char>((held >> bits) & 0xFF);
        }
    }
    return out;
}

bool eventually(const std::function<bool()>& reached) {
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(10);
    while (std::chrono::steady_clock::now() < deadline) {
        if (reached()) return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    return reached();
}

json where_report(bool game = true, bool model = true) {
    json items = json::array();
    items.push_back({{"name", "game root"}, {"state", game ? "ok" : "missing"}, {"text", game ? "C:/Games/KCD2" : "not found"}});
    items.push_back({{"name", "model"}, {"state", model ? "ok" : "missing"}, {"text", "models/llm/model.gguf"}});
    items.push_back({{"name", "voices"}, {"state", "ok"}, {"text", "37 voices"}});
    items.push_back({{"name", "phrases"}, {"state", "optional"}, {"text", "none"}});
    return {{"ready", game && model}, {"game_root", game ? "C:/Games/KCD2" : ""}, {"items", items}};
}

// An installation with nothing real in it, and a record of what the app did to it.
struct Machine {
    Paths paths;
    std::mutex lock;
    // What the engine answers when asked what it finds, and when asked to test an API.
    json where = where_report();
    std::string api_answer = R"({"ok":true,"model":"m","reply":"ready","seconds":0.4,"reasons":false})";
    std::string collect_output = "written: C:\\Users\\henry\\Desktop\\Moonshine-logs-1.zip\nSend that file along.\n";
    // A bug report: what the collector put in the zip it was asked to write somewhere
    // other than the desktop, what the service answers, and what it was sent.
    std::string report_zip = "PK the logs";
    Upload upload_answer = [] {
        Upload taken;
        taken.ok = true;
        taken.status = 200;
        taken.body = "{\"ref\":\"AB12CD34\",\"emailed\":true}\n";
        return taken;
    }();
    std::atomic<bool> hold_upload{false};
    struct Sent {
        std::string url;
        std::string file;
        std::string bytes;
        json form;
    };
    std::vector<Sent> sent;
    std::string note;
    // What the upload was told the progress callback said, as the state showed it.
    json during_upload;
    std::function<json()> state_now;
    // What the download server publishes, and whether it can be reached.
    std::string published;
    bool online = true;
    FetchResult fetch_result;
    // A download that goes on until this is cleared, or until it is told to stop.
    std::atomic<bool> hold_fetch{false};
    fs::path uninstaller;

    std::vector<Command> ran;
    std::vector<Command> engines;
    // The game: whether it is running, and how many times Steam was asked for it.
    std::atomic<bool> game_up{false};
    std::atomic<int> games_asked{0};
    std::vector<Command> launched;
    std::vector<std::string> opened;
    std::vector<std::pair<Manifest, fs::path>> fetched;
    std::vector<std::string> order;
    int quits = 0;
    MemorySecrets* secrets = nullptr;

    // The engine: runs until told /quit.
    class Engine : public Child {
    public:
        explicit Engine(Machine& machine) : machine_(machine) {}
        std::optional<int> wait_for(std::chrono::milliseconds) override {
            if (quit_) return 0;
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            return std::nullopt;
        }
        bool say(std::string_view line) override {
            if (line == "/quit") {
                quit_ = true;
                std::lock_guard<std::mutex> held(machine_.lock);
                machine_.order.push_back("engine stopped");
            }
            return true;
        }
        void hang_up() override {}
        void kill() override { quit_ = true; }
        std::string take_output() override { return {}; }

    private:
        Machine& machine_;
        std::atomic<bool> quit_{false};
    };

    explicit Machine(const char* name) : paths(Paths::at(fresh_install(name))) {
        fs::create_directories(desktop());
        put(paths.engine, "not really a program");
        put(paths.home / "VERSION.txt", "0.9.100");
    }

    Controller::Parts parts() {
        Controller::Parts parts;
        parts.paths = paths;
        parts.hooks.spawn = [this](const Command& command, std::string*) -> std::unique_ptr<Child> {
            std::lock_guard<std::mutex> held(lock);
            engines.push_back(command);
            put(paths.status, R"({"phase":"ready","voice":true,"ear":true,"game_log":true})");
            return std::make_unique<Engine>(*this);
        };
        // Steam, asked for the game, starts it; a test quits it by saying it is not up.
        parts.hooks.game_running = [this] { return game_up.load(); };
        parts.hooks.start_game = [this] {
            games_asked += 1;
            game_up = true;
        };
        parts.hooks.stop_strays = [] { return true; };
        // Twenty times as fast as the real one, so that the look for the game every two
        // seconds is one every tenth of a second here.
        parts.hooks.seconds = [] {
            return 20 * std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
        };
        parts.hooks.wall = [] { return static_cast<std::time_t>(1794000000); };
        parts.hooks.wait = [](double) {};
        auto kept = std::make_unique<MemorySecrets>();
        secrets = kept.get();
        parts.secrets = std::move(kept);
        parts.run = [this](const Command& command, std::chrono::milliseconds, const std::function<bool()>&) {
            std::lock_guard<std::mutex> held(lock);
            ran.push_back(command);
            Ran result;
            result.started = true;
            result.finished = true;
            result.code = 0;
            if (has_arg(command, "--where")) {
                result.output = "log: somewhere\n" + where.dump(2) + "\n";
            } else if (has_arg(command, "--api-test")) {
                result.output = api_answer;
            } else if (const std::string out = env_of(command, "MOONSHINE_LOGS_OUT", ""); !out.empty() && !report_zip.empty()) {
                // The collector, asked for a report's zip: in the folder it was given,
                // with the player's note in it, and saying where the desktop is.
                note = get(env_of(command, "MOONSHINE_REPORT_NOTE"));
                const fs::path zip = fs::path(out) / "Moonshine-logs-1.zip";
                put(zip, report_zip);
                result.output = "written: " + zip.string() + "\ndesktop: " + desktop().string() + "\n";
            } else {
                result.output = collect_output;
            }
            return result;
        };
        parts.upload = [this](const std::string& url, const fs::path& file,
                              const std::vector<std::pair<std::string, std::string>>& headers,
                              const std::function<void(std::uint64_t, std::uint64_t)>& progress,
                              const std::function<bool()>& cancelled) {
            while (hold_upload) {
                if (cancelled && cancelled()) {
                    Upload stopped;
                    stopped.cancelled = true;
                    return stopped;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            Sent one;
            one.url = url;
            one.file = file.filename().string();
            one.bytes = get(file);
            for (const auto& [name, value] : headers) {
                if (name == "X-Moonshine-Report") one.form = json::parse(from_base64(value), nullptr, false);
            }
            if (progress) progress(one.bytes.size() / 2, one.bytes.size());
            const json seen = state_now ? state_now() : json();
            std::lock_guard<std::mutex> held(lock);
            during_upload = seen;
            sent.push_back(one);
            return upload_answer;
        };
        parts.launch = [this](const Command& command, std::string*) {
            std::lock_guard<std::mutex> held(lock);
            launched.push_back(command);
            order.push_back("launched " + command.exe.filename().string());
            return true;
        };
        parts.open = [this](const std::string& what) {
            std::lock_guard<std::mutex> held(lock);
            opened.push_back(what);
            return true;
        };
        parts.fetch_text = [this](const std::string&, std::string* trouble) -> std::optional<std::string> {
            if (!online) {
                *trouble = "could not reach the server";
                return std::nullopt;
            }
            return published;
        };
        parts.fetch_files = [this](const Manifest& manifest, const FetchOptions& options) {
            while (hold_fetch) {
                if (options.cancelled && options.cancelled()) {
                    FetchResult stopped;
                    stopped.cancelled = true;
                    return stopped;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            std::lock_guard<std::mutex> held(lock);
            fetched.emplace_back(manifest, options.dest);
            order.push_back("fetched");
            if (options.progress) {
                Progress progress;
                progress.phase = "downloading";
                progress.file = manifest.files.empty() ? "" : manifest.files[0].path;
                progress.done = 50;
                progress.total = 100;
                options.progress(progress);
            }
            return fetch_result;
        };
        parts.uninstaller = [this] { return uninstaller; };
        parts.temp = paths.home / "temp";
        parts.quit = [this] {
            std::lock_guard<std::mutex> held(lock);
            quits += 1;
            order.push_back("quit");
        };
        parts.release_instance = [this] {
            std::lock_guard<std::mutex> held(lock);
            order.push_back("released");
        };
        return parts;
    }

    fs::path desktop() const { return paths.home / "desktop"; }

    int engine_count() {
        std::lock_guard<std::mutex> held(lock);
        return static_cast<int>(engines.size());
    }
    Command last_engine() {
        std::lock_guard<std::mutex> held(lock);
        return engines.back();
    }
    Command last_run() {
        std::lock_guard<std::mutex> held(lock);
        return ran.back();
    }

    void install_manifest(const std::string& version = "0.9.100") {
        const json manifest = {{"version", version},
                               {"latest", "https://download.example/latest/manifest.json"},
                               {"files",
                                {{{"path", "models/llm/model.gguf"},
                                  {"bytes", 10},
                                  {"sha256", std::string(64, 'a')},
                                  {"url", "https://download.example/model.gguf"}}}}};
        put(paths.home / "manifest.json", manifest.dump());
    }
    void publish(const std::string& version, bool with_setup = true) {
        json manifest = {{"version", version}, {"files", json::array()}};
        if (with_setup) {
            manifest["setup"] = {{"url", "https://download.example/Moonshine-" + version + "-setup.exe"},
                                 {"bytes", 1000},
                                 {"sha256", std::string(64, 'b')}};
        }
        published = manifest.dump();
    }
};

bool checked(Controller& controller) {
    return eventually([&] { return controller.state()["check"]["state"] != "checking"; });
}

bool task_over(Controller& controller) {
    return eventually([&] {
        const json task = controller.state()["task"];
        return !task["running"].get<bool>() && !task["kind"].get<std::string>().empty();
    });
}

EngineState engine(const char* state, const char* phase = "") {
    EngineState e;
    e.state = state;
    e.phase = phase;
    return e;
}

CheckState check_done(const json& report) {
    CheckState check;
    check.state = "done";
    check.ready = report["ready"].get<bool>();
    check.game_root = report["game_root"].get<std::string>();
    check.items = report["items"];
    return check;
}

}  // namespace

// --- the home screen's words -----------------------------------------------------------------------

TEST_CASE("home: nothing running, in the order the things that can be wrong are said") {
    const Settings settings;
    const TaskState no_task;

    CheckState checking;
    HomeView view = home_view(checking, engine("idle"), no_task, settings);
    CHECK(view.tone == "busy");
    CHECK(view.title == "Checking the installation");
    CHECK(view.button.empty());

    CheckState broken;
    broken.state = "failed";
    broken.error = "The Moonshine app itself (moonshine_app.exe) is missing.";
    view = home_view(broken, engine("idle"), no_task, settings);
    CHECK(view.tone == "problem");
    CHECK(view.title == "Moonshine is not fully installed");
    CHECK(view.detail == broken.error);
    CHECK(view.fix == "reinstall");
    CHECK(view.button.empty());

    view = home_view(check_done(where_report(false, false)), engine("idle"), no_task, settings);
    CHECK(view.title == "Kingdom Come: Deliverance 2 was not found");
    CHECK(view.fix == "folder");
    CHECK(view.fix_label == "Choose game folder");

    view = home_view(check_done(where_report(true, false)), engine("idle"), no_task, settings);
    CHECK(view.title == "Some of Moonshine's files are missing");
    CHECK(view.detail == "Missing: model.");
    CHECK(view.fix == "repair");
    CHECK(view.fix_label == "Repair files");

    Settings api;
    api.api = true;
    view = home_view(check_done(where_report(true, false)), engine("idle"), no_task, api);
    CHECK(view.title == "The custom model API is not set up");
    CHECK(view.fix == "settings");

    view = home_view(check_done(where_report()), engine("idle"), no_task, settings);
    CHECK(view.tone == "idle");
    CHECK(view.title == "Ready to play");
    CHECK(view.button == "Play");
    CHECK(view.action == "play");
    CHECK(view.fix.empty());

    Settings own_start;
    own_start.launch_game = false;
    view = home_view(check_done(where_report()), engine("idle"), no_task, own_start);
    CHECK(view.detail == "Start the game yourself; Moonshine joins it.");
}

TEST_CASE("home: the engine coming up, listening, talking and going") {
    const Settings settings;
    const TaskState no_task;
    const CheckState check = check_done(where_report());

    HomeView view = home_view(check, engine("starting"), no_task, settings);
    CHECK(view.tone == "busy");
    CHECK(view.title == "Starting");
    CHECK(view.button == "Stop");

    view = home_view(check, engine("running", "loading-model"), no_task, settings);
    CHECK(view.detail == "Loading the language model");
    Settings api;
    api.api = true;
    CHECK(home_view(check, engine("running", "loading-model"), no_task, api).detail == "Reaching the model API");
    CHECK(home_view(check, engine("running", "warming"), no_task, settings).detail == "Getting the voices ready");

    EngineState ready = engine("running", "ready");
    view = home_view(check, ready, no_task, settings);
    CHECK(view.tone == "live");
    CHECK(view.title == "Waiting for the game");
    ready.game_log = true;
    view = home_view(check, ready, no_task, settings);
    CHECK(view.title == "Listening");
    CHECK(view.button == "Stop");
    CHECK(view.action == "stop");

    EngineState talking = engine("running", "talking");
    talking.talking_to = "Innkeeper Betty";
    CHECK(home_view(check, talking, no_task, settings).title == "Talking with Innkeeper Betty");
    talking.talking_to.clear();
    CHECK(home_view(check, talking, no_task, settings).title == "In conversation");

    view = home_view(check, engine("stopping", "ready"), no_task, settings);
    CHECK(view.title == "Stopping");
    CHECK(view.button.empty());
}

TEST_CASE("home: a game that is not running is offered, with Stop still to hand") {
    const TaskState no_task;
    const CheckState check = check_done(where_report());
    Settings settings;
    EngineState ready = engine("running", "ready");
    // The engine still has the log of the game that was quit; that is not the game.
    ready.game_log = true;

    ready.game = "up";
    HomeView view = home_view(check, ready, no_task, settings);
    CHECK(view.title == "Listening");
    CHECK(view.button == "Stop");

    ready.game = "down";
    view = home_view(check, ready, no_task, settings);
    CHECK(view.tone == "live");
    CHECK(view.title == "Waiting for the game");
    CHECK(view.detail == "Kingdom Come: Deliverance 2 is not running. Press Play to start it; Moonshine is ready and joins in.");
    CHECK(view.button == "Play");
    CHECK(view.action == "startGame");
    CHECK(view.fix_label == "Stop");
    CHECK(view.fix == "stop");
    // Something the model said went wrong before the game was quit does not take Stop away.
    ready.error = "The model API refused the key.";
    view = home_view(check, ready, no_task, settings);
    CHECK(view.button == "Play");
    CHECK(view.fix == "stop");
    ready.error.clear();

    // A player who starts the game themselves is not offered Steam.
    settings.launch_game = false;
    view = home_view(check, ready, no_task, settings);
    CHECK(view.title == "Waiting for the game");
    CHECK(view.detail == "Kingdom Come: Deliverance 2 is not running. Start it yourself; Moonshine is ready and joins in.");
    CHECK(view.button == "Stop");
    CHECK(view.action == "stop");
    CHECK(view.fix.empty());
    settings.launch_game = true;

    // Asked for and on its way: no second Play to press.
    ready.game = "starting";
    view = home_view(check, ready, no_task, settings);
    CHECK(view.tone == "busy");
    CHECK(view.title == "Starting the game");
    CHECK(view.button == "Stop");
    CHECK(view.action == "stop");

    // While the engine is still coming up, that is what is said, whatever the game is doing.
    EngineState loading = engine("running", "loading-model");
    loading.game = "down";
    CHECK(home_view(check, loading, no_task, settings).title == "Starting");
    // And a conversation is a conversation.
    EngineState talking = engine("running", "talking");
    talking.game = "down";
    CHECK(home_view(check, talking, no_task, settings).title == "In conversation");
}

TEST_CASE("home: what went wrong while running is a sentence and a way out") {
    const Settings settings;
    const TaskState no_task;
    const CheckState check = check_done(where_report());

    EngineState restarting = engine("restarting");
    restarting.message = "Moonshine stopped unexpectedly and is starting again.";
    HomeView view = home_view(check, restarting, no_task, settings);
    CHECK(view.tone == "problem");
    CHECK(view.detail == "Moonshine stopped unexpectedly and is starting again. Anything that was cut off will need saying again.");
    CHECK(view.fix == "logs");
    CHECK(view.button == "Stop");

    EngineState failed = engine("failed");
    failed.message = "Moonshine keeps stopping as soon as it starts.";
    view = home_view(check, failed, no_task, settings);
    CHECK(view.title == "Moonshine could not start");
    CHECK(view.detail == failed.message);
    CHECK(view.button == "Try again");
    CHECK(view.action == "play");
    CHECK(view.fix == "logs");

    // The API stopped answering: the engine is up, and says so in its status.
    EngineState deaf = engine("running", "ready");
    deaf.game_log = true;
    deaf.remote_model = true;
    deaf.error = "The API did not accept the key. Check it in Settings.";
    view = home_view(check, deaf, no_task, settings);
    CHECK(view.tone == "problem");
    CHECK(view.title == "Listening");
    CHECK(view.detail == deaf.error);
    CHECK(view.fix == "settings");
    deaf.remote_model = false;
    CHECK(home_view(check, deaf, no_task, settings).fix == "logs");
}

TEST_CASE("home: a download in hand is what is said, whatever else is true") {
    TaskState task;
    task.kind = "repair";
    task.running = true;
    task.title = "Repairing files";
    task.detail = "Downloading: 812 of 2,381 MB";
    const HomeView view = home_view(check_done(where_report(true, false)), engine("idle"), task, Settings{});
    CHECK(view.tone == "busy");
    CHECK(view.title == "Repairing files");
    CHECK(view.detail == "Downloading: 812 of 2,381 MB");
    CHECK(view.button == "Cancel");
    CHECK(view.action == "cancelTask");
    // Collecting logs is not that: it is said on the logs screen, and Play stays Play.
    task.kind = "collect";
    CHECK(home_view(check_done(where_report()), engine("idle"), task, Settings{}).button == "Play");
}

// --- the check, and Play ---------------------------------------------------------------------------

TEST_CASE("bridge: opening checks the installation, and Play starts what was checked") {
    Machine machine("play");
    put(machine.paths.config, "root = D:\\Games\\KCD2\r\n");
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));

    json state = controller.state();
    CHECK(state["version"] == "0.9.100");
    CHECK(state["check"]["ready"] == true);
    CHECK(state["check"]["game_root"] == "C:/Games/KCD2");
    CHECK(state["check"]["items"].size() == 4);
    CHECK(state["home"]["title"] == "Ready to play");
    CHECK(state["settings"]["root"] == "D:\\Games\\KCD2");
    CHECK(state["engine"]["state"] == "idle");
    // Nothing is started by opening the window this way (--no-play, which every test
    // here that presses things itself opens it with; the test of opening it is below).
    CHECK(machine.engine_count() == 0);
    // What was asked is what would be started: the same game folder.
    CHECK(has_arg(machine.ran[0], "--where"));
    CHECK(arg_after(machine.ran[0], "--root") == "D:\\Games\\KCD2");

    CHECK(controller.call("play", json::object())["ok"] == true);
    REQUIRE(eventually([&] { return controller.state()["engine"]["phase"] == "ready"; }));
    CHECK(machine.engine_count() == 1);
    CHECK(has_arg(machine.last_engine(), "--game"));
    CHECK(arg_after(machine.last_engine(), "--root") == "D:\\Games\\KCD2");
    // The game Steam was asked for is up, and that is who is being listened to.
    REQUIRE(eventually([&] { return controller.state()["home"]["title"] == "Listening"; }));
    state = controller.state();
    CHECK(state["home"]["button"] == "Stop");
    CHECK(state["engine"]["voice"] == true);
    CHECK(state["engine"]["game"] == "up");
    CHECK(machine.games_asked == 1);
    CHECK(controller.engine_active());

    // The player quits the game and leaves Moonshine open: Play is there again, and it
    // starts the game beside the engine that is already running, not another engine.
    machine.game_up = false;
    REQUIRE(eventually([&] { return controller.state()["home"]["button"] == "Play"; }));
    state = controller.state();
    CHECK(state["home"]["title"] == "Waiting for the game");
    CHECK(state["home"]["action"] == "startGame");
    CHECK(state["home"]["fix_label"] == "Stop");
    CHECK(state["home"]["fix"] == "stop");
    CHECK(controller.call("startGame", json::object())["ok"] == true);
    CHECK(machine.games_asked == 2);
    REQUIRE(eventually([&] { return controller.state()["home"]["title"] == "Listening"; }));
    CHECK(machine.engine_count() == 1);

    controller.call("stop", json::object());
    REQUIRE(eventually([&] { return controller.state()["engine"]["state"] == "idle"; }));
    CHECK(controller.state()["home"]["title"] == "Ready to play");
    CHECK_FALSE(controller.engine_active());
}

TEST_CASE("bridge: Play does not start an engine over an installation that is not whole") {
    Machine machine("not-ready");
    machine.where = where_report(true, false);
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));
    controller.call("play", json::object());
    REQUIRE(checked(controller));
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    CHECK(machine.engine_count() == 0);
    CHECK(controller.state()["home"]["fix"] == "repair");
}

TEST_CASE("bridge: no engine in the folder is said as that") {
    Machine machine("no-engine");
    fs::remove(machine.paths.engine);
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));
    const json state = controller.state();
    CHECK(state["check"]["state"] == "failed");
    CHECK(state["home"]["title"] == "Moonshine is not fully installed");
    CHECK(state["home"]["fix"] == "reinstall");
    // It was not asked anything: there is nothing to ask.
    CHECK(machine.ran.empty());
}

TEST_CASE("bridge: an engine that answers with something that is not a report") {
    Machine machine("garbled");
    machine.where = "moonshine_app: the procedure entry point could not be located";
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));
    CHECK(controller.state()["check"]["state"] == "failed");
}

TEST_CASE("bridge: opening the window presses Play, unless the player or the opening says not to") {
    {
        // As installed, with nothing chosen: the desktop shortcut starts Moonshine and the game.
        Machine machine("autostart");
        Controller controller(machine.parts());
        controller.start();
        REQUIRE(eventually([&] { return machine.engine_count() == 1; }));
        CHECK(machine.games_asked == 1);
        controller.shutdown();
        // Closing the window stops the engine by asking it to.
        CHECK(std::find(machine.order.begin(), machine.order.end(), "engine stopped") != machine.order.end());
    }
    {
        // Turned off in Settings: the window opens and waits for Play.
        Machine machine("autostart-off");
        put(machine.paths.config, "autostart = off\n");
        Controller controller(machine.parts());
        controller.start();
        REQUIRE(checked(controller));
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        CHECK(machine.engine_count() == 0);
        CHECK(controller.state()["home"]["title"] == "Ready to play");
        CHECK(controller.state()["settings"]["autostart"] == false);
    }
    {
        // --no-play, which is how the installer opens it after an install or an update:
        // the window is there to be looked at, and the game is not started unasked.
        Machine machine("autostart-not-now");
        Controller controller(machine.parts());
        controller.start(Controller::Start::wait);
        REQUIRE(checked(controller));
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        CHECK(machine.engine_count() == 0);
        CHECK(machine.games_asked == 0);
        CHECK(controller.state()["home"]["title"] == "Ready to play");
        CHECK(controller.state()["settings"]["autostart"] == true);
    }
    {
        // --play, whatever the setting says.
        Machine machine("autostart-told");
        put(machine.paths.config, "autostart = off\n");
        Controller controller(machine.parts());
        controller.start(Controller::Start::play);
        REQUIRE(eventually([&] { return machine.engine_count() == 1; }));
        controller.shutdown();
    }
    {
        // An installation that is not whole is not played, however it was opened.
        Machine machine("autostart-not-whole");
        machine.where = where_report(true, false);
        Controller controller(machine.parts());
        controller.start();
        REQUIRE(checked(controller));
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        CHECK(machine.engine_count() == 0);
    }
}

// --- settings ----------------------------------------------------------------------------------------

TEST_CASE("bridge: saved settings are in moonshine.cfg, and the key is not") {
    Machine machine("save");
    put(machine.paths.config, "# by hand\nargs = --threads 6\n");
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));

    const json answer = controller.call("saveSettings", {{"mic", false},
                                                         {"api", true},
                                                         {"api_url", " https://api.example.com/v1 "},
                                                         {"api_model", "some-model"},
                                                         {"api_extra", "{\"reasoning_effort\":\"low\"}"},
                                                         {"key", "sk-secret-0123456789"}});
    CHECK(answer["ok"] == true);
    CHECK(answer["restarted"] == false);

    const std::string text = get(machine.paths.config);
    CHECK(text.find("# by hand") == 0);
    CHECK(text.find("args = --threads 6") != std::string::npos);
    CHECK(text.find("mic = off") != std::string::npos);
    CHECK(text.find("model = api") != std::string::npos);
    CHECK(text.find("api_url = https://api.example.com/v1") != std::string::npos);
    // The key is in the system's store and nowhere in the file.
    CHECK(text.find("sk-secret") == std::string::npos);
    CHECK(machine.secrets->get() == "sk-secret-0123456789");

    const json state = controller.state();
    CHECK(state["has_key"] == true);
    CHECK(state["settings"]["api"] == true);
    // As typed, less the spaces a paste brings with it.
    CHECK(state["settings"]["api_url"] == "https://api.example.com/v1");
    CHECK(state["settings"]["args"] == "--threads 6");
    // Nor is it anywhere in what the page is told.
    CHECK(state.dump().find("sk-secret") == std::string::npos);

    // The check that follows is of the new settings, with the key in its environment.
    REQUIRE(checked(controller));
    CHECK(arg_after(machine.last_run(), "--api-url") == "https://api.example.com/v1");
    CHECK(env_of(machine.last_run(), "MOONSHINE_API_KEY") == "sk-secret-0123456789");
    CHECK(command_line(machine.last_run()).find("sk-secret") == std::string::npos);
}

TEST_CASE("bridge: a key is left alone unless the page says otherwise, and an empty one removes it") {
    Machine machine("key");
    Controller controller(machine.parts());
    machine.secrets->set("sk-kept-0123456789", nullptr);
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));

    CHECK(controller.call("saveSettings", {{"mic", false}})["ok"] == true);
    CHECK(machine.secrets->get() == "sk-kept-0123456789");
    CHECK(controller.call("saveSettings", {{"key", ""}})["ok"] == true);
    CHECK(machine.secrets->get().empty());
    CHECK(controller.state()["has_key"] == false);
}

TEST_CASE("bridge: settings that cannot work are refused with a sentence, and nothing is written") {
    Machine machine("refuse");
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));

    json answer = controller.call("saveSettings", {{"api", true}, {"api_url", ""}, {"api_model", "m"}});
    CHECK(answer["ok"] == false);
    CHECK(answer["error"] == "Enter the API's address.");
    answer = controller.call("saveSettings", {{"api", true}, {"api_url", "api.example.com/v1"}, {"api_model", "m"}});
    CHECK(answer["error"] == "The API's address should start with https://");
    answer = controller.call("saveSettings", {{"api", true}, {"api_url", "https://api.example.com/v1"}, {"api_model", ""}});
    CHECK(answer["error"] == "Enter the name of the model to ask for.");
    answer = controller.call("saveSettings", {{"api", true},
                                              {"api_url", "https://api.example.com/v1"},
                                              {"api_model", "m"},
                                              {"api_extra", "reasoning_effort=low"},
                                              {"key", "sk-not-kept-0123456789"}});
    CHECK(answer["ok"] == false);
    CHECK(answer["error"].get<std::string>().find("JSON object") != std::string::npos);

    CHECK_FALSE(fs::exists(machine.paths.config));
    CHECK(machine.secrets->get().empty());
    CHECK(controller.state()["settings"]["api"] == false);
    // An http address is allowed: a server on the player's own machine or network.
    CHECK(controller.call("saveSettings", {{"api", true}, {"api_url", "http://localhost:11434/v1"}, {"api_model", "m"}})["ok"] == true);
}

TEST_CASE("bridge: a change to the settings while playing starts the engine again with them") {
    Machine machine("restart");
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));
    controller.call("play", json::object());
    REQUIRE(eventually([&] { return controller.state()["engine"]["phase"] == "ready"; }));
    CHECK_FALSE(has_arg(machine.last_engine(), "--no-mic"));

    const json answer = controller.call("saveSettings", {{"mic", false}});
    CHECK(answer["restarted"] == true);
    REQUIRE(eventually([&] { return machine.engine_count() == 2 && controller.state()["engine"]["phase"] == "ready"; }));
    CHECK(has_arg(machine.last_engine(), "--no-mic"));

    // What the engine is not started with does not restart it.
    CHECK(controller.call("saveSettings", {{"autostart", true}})["restarted"] == false);
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    CHECK(machine.engine_count() == 2);
    // And saving the same again changes nothing.
    CHECK(controller.call("saveSettings", {{"mic", false}})["restarted"] == false);
    CHECK(machine.engine_count() == 2);
}

TEST_CASE("bridge: an API chosen by hand with no address never becomes the local model") {
    Machine machine("half-api");
    put(machine.paths.config, "model = api\n");
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));
    json state = controller.state();
    // The engine would have said ready: with no address it sees no API at all.
    CHECK(state["check"]["ready"] == false);
    CHECK(state["home"]["title"] == "The custom model API is not set up");
    CHECK(state["home"]["fix"] == "settings");
    controller.call("play", json::object());
    REQUIRE(checked(controller));
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    CHECK(machine.engine_count() == 0);
}

TEST_CASE("bridge: the folder picker's answer is saved and checked") {
    Machine machine("root");
    machine.where = where_report(false);
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));
    CHECK(controller.state()["home"]["fix"] == "folder");
    machine.where = where_report();
    CHECK(controller.set_root("E:\\SteamLibrary\\steamapps\\common\\KingdomComeDeliverance2")["ok"] == true);
    REQUIRE(eventually([&] { return controller.state()["home"]["title"] == "Ready to play"; }));
    CHECK(arg_after(machine.last_run(), "--root") == "E:\\SteamLibrary\\steamapps\\common\\KingdomComeDeliverance2");
    CHECK(get(machine.paths.config).find("root = E:\\SteamLibrary") != std::string::npos);
}

// --- testing an API ----------------------------------------------------------------------------------

TEST_CASE("bridge: Test connection asks the API in the form, with the key typed or the key kept") {
    Machine machine("test-api");
    Controller controller(machine.parts());
    machine.secrets->set("sk-kept-0123456789", nullptr);
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));

    // Nothing saved: the form's own values are what is tested.
    json answer = controller.call("testApi", {{"api_url", "https://api.example.com/v1"},
                                              {"api_model", "some-model"},
                                              {"api_extra", "{\"reasoning_effort\":\"low\"}"},
                                              {"key", "sk-typed-0123456789"}});
    CHECK(answer["ok"] == true);
    CHECK(answer["seconds"] == 0.4);
    Command asked = machine.last_run();
    CHECK(has_arg(asked, "--api-test"));
    CHECK(has_arg(asked, "--json"));
    CHECK(arg_after(asked, "--api-url") == "https://api.example.com/v1");
    CHECK(arg_after(asked, "--api-model") == "some-model");
    CHECK(env_of(asked, "MOONSHINE_API_KEY") == "sk-typed-0123456789");
    CHECK(env_of(asked, "MOONSHINE_API_EXTRA") == "{\"reasoning_effort\":\"low\"}");
    CHECK(command_line(asked).find("sk-typed") == std::string::npos);
    // Testing saves nothing.
    CHECK(machine.secrets->get() == "sk-kept-0123456789");
    CHECK_FALSE(fs::exists(machine.paths.config));

    answer = controller.call("testApi", {{"api_url", "https://api.example.com/v1"}, {"api_model", "some-model"}});
    CHECK(env_of(machine.last_run(), "MOONSHINE_API_KEY") == "sk-kept-0123456789");

    // What the engine says went wrong is passed on as it said it.
    machine.api_answer = R"({"ok":false,"error":"The API did not accept the key. Check it in Settings.","status":401,"kind":"key"})";
    answer = controller.call("testApi", {{"api_url", "https://api.example.com/v1"}, {"api_model", "some-model"}});
    CHECK(answer["ok"] == false);
    CHECK(answer["error"] == "The API did not accept the key. Check it in Settings.");

    machine.api_answer = "Segmentation fault";
    answer = controller.call("testApi", {{"api_url", "https://api.example.com/v1"}, {"api_model", "some-model"}});
    CHECK(answer["ok"] == false);
    CHECK(answer["error"].get<std::string>().find("gave no answer") != std::string::npos);

    const std::size_t before = machine.ran.size();
    answer = controller.call("testApi", {{"api_url", ""}, {"api_model", "some-model"}});
    CHECK(answer["error"] == "Enter the API's address.");
    CHECK(machine.ran.size() == before);
    CHECK(Controller::slow("testApi"));
    CHECK_FALSE(Controller::slow("getState"));
}

// --- the logs ----------------------------------------------------------------------------------------

TEST_CASE("bridge: the log view is given the end of the log, then what is added to it") {
    Machine machine("logs");
    Controller controller(machine.parts());
    std::string log;
    for (int i = 0; i < 4000; ++i) log += "line " + std::to_string(i) + " of the engine's log, which goes on\n";
    put(machine.paths.engine_log, log);

    json piece = controller.call("readLog", {{"which", "app"}, {"from", -1}});
    CHECK(piece["reset"] == true);
    std::string text = piece["text"];
    // The end of it, from the start of a line.
    CHECK(text.size() < log.size());
    CHECK(text.rfind("line ", 0) == 0);
    CHECK(text.substr(text.size() - 30) == log.substr(log.size() - 30));
    CHECK(piece["next"] == static_cast<std::int64_t>(log.size()));

    // Nothing new is nothing.
    piece = controller.call("readLog", {{"which", "app"}, {"from", piece["next"]}});
    CHECK(piece["text"] == "");
    CHECK(piece["reset"] == false);

    {
        std::ofstream out(machine.paths.engine_log, std::ios::binary | std::ios::app);
        out << "Betty: Aye, two groschen.\n";
    }
    piece = controller.call("readLog", {{"which", "app"}, {"from", piece["next"]}});
    CHECK(piece["text"] == "Betty: Aye, two groschen.\n");

    // The engine starts its log again each run: shorter than what was read is a new file.
    put(machine.paths.engine_log, "a new run\n");
    piece = controller.call("readLog", {{"which", "app"}, {"from", piece["next"]}});
    CHECK(piece["reset"] == true);
    CHECK(piece["text"] == "a new run\n");

    // The launcher's log is the other one, and one that is not there yet is empty.
    piece = controller.call("readLog", {{"which", "launcher"}, {"from", -1}});
    CHECK(piece["text"] == "");
    CHECK(piece["next"] == 0);
}

TEST_CASE("bridge: a read that ends half way through a character leaves it for the next") {
    Machine machine("logs-utf8");
    Controller controller(machine.parts());
    // "Kralovstvi" with its accents, cut after the first byte of the first one.
    put(machine.paths.engine_log, "Kr\xC3");
    json piece = controller.call("readLog", {{"which", "app"}, {"from", -1}});
    CHECK(piece["text"] == "Kr");
    CHECK(piece["next"] == 2);
    put(machine.paths.engine_log, "Kr\xC3\xA1lovstv\xC3\xAD\n");
    piece = controller.call("readLog", {{"which", "app"}, {"from", 2}});
    CHECK(piece["text"] == "\xC3\xA1lovstv\xC3\xAD\n");
}

TEST_CASE("bridge: collecting logs runs the collector without its pause and says where the zip is") {
    Machine machine("collect");
    put(machine.paths.home / "Collect-Logs.ps1", "# the script");
    Controller controller(machine.parts());
    controller.call("collectLogs", json::object());
    REQUIRE(task_over(controller));
    const json task = controller.state()["task"];
    CHECK(task["kind"] == "collect");
    CHECK(task["error"] == "");
    CHECK(task["path"] == "C:\\Users\\henry\\Desktop\\Moonshine-logs-1.zip");
    CHECK(task["result"].get<std::string>().find("Moonshine-logs-1.zip") != std::string::npos);
    const Command asked = machine.last_run();
    CHECK(asked.exe.filename() == "powershell.exe");
    CHECK(has_arg(asked, "-File"));
    CHECK(env_of(asked, "MOONSHINE_NO_PAUSE") == "1");
    // It is not the home screen's business.
    CHECK(controller.state()["home"]["button"] != "Cancel");

    controller.call("dismissTask", json::object());
    CHECK(controller.state()["task"]["kind"] == "");
}

TEST_CASE("bridge: a collector that wrote nothing is an error with its last words") {
    Machine machine("collect-fails");
    put(machine.paths.home / "Collect-Logs.ps1", "# the script");
    machine.collect_output = "Compress-Archive : Access to the path is denied.\n";
    Controller controller(machine.parts());
    controller.call("collectLogs", json::object());
    REQUIRE(task_over(controller));
    CHECK(controller.state()["task"]["error"].get<std::string>().find("Access to the path is denied") != std::string::npos);
}

// --- a bug report ------------------------------------------------------------------------------------

TEST_CASE("bridge: a bug report is the collected logs, sent with what was written, and gone from this PC") {
    Machine machine("report");
    put(machine.paths.home / "Collect-Logs.ps1", "# the script");
    Controller controller(machine.parts());
    machine.state_now = [&] { return controller.state(); };

    const json answer = controller.call("sendReport", {{"name", "  Jind\xC5\x99ich ze Skalice "},
                                                       {"email", "henry@skalitz.example"},
                                                       {"description", "The innkeeper answered in Latin.\nTwice."}});
    CHECK(answer["ok"] == true);
    REQUIRE(task_over(controller));
    const json task = controller.state()["task"];
    CHECK(task["kind"] == "report");
    CHECK(task["error"] == "");
    CHECK(task["result"] == "Sent, thank you. Reference AB12CD34.");
    // Nothing is left for the player to do anything with.
    CHECK(task["path"] == "");

    // The collector was asked for its zip in a folder of the app's, not on the desktop.
    const Command asked = machine.last_run();
    CHECK(asked.exe.filename() == "powershell.exe");
    CHECK(env_of(asked, "MOONSHINE_NO_PAUSE") == "1");
    const fs::path folder = env_of(asked, "MOONSHINE_LOGS_OUT");
    CHECK(folder == machine.paths.home / "temp" / "moonshine-report");
    // And given what the player wrote, to put in the zip.
    CHECK(machine.note.find("version: 0.9.100") != std::string::npos);
    CHECK(machine.note.find("name: Jind\xC5\x99ich ze Skalice\r\n") != std::string::npos);
    CHECK(machine.note.find("email: henry@skalitz.example") != std::string::npos);
    CHECK(machine.note.find("The innkeeper answered in Latin.\nTwice.") != std::string::npos);

    REQUIRE(machine.sent.size() == 1);
    const Machine::Sent& sent = machine.sent[0];
    CHECK(sent.url == "https://reports.moonshine.ai/kcd2/report");
    CHECK(sent.file == "Moonshine-logs-1.zip");
    CHECK(sent.bytes == machine.report_zip);
    CHECK(sent.form == json{{"name", "Jind\xC5\x99ich ze Skalice"},
                            {"email", "henry@skalitz.example"},
                            {"description", "The innkeeper answered in Latin.\nTwice."},
                            {"version", "0.9.100"}});
    // While it was going, the state said so and how far.
    CHECK(machine.during_upload["task"]["title"] == "Sending the report");
    CHECK(machine.during_upload["task"]["running"] == true);
    CHECK(machine.during_upload["task"]["done"] == machine.report_zip.size() / 2);
    CHECK(machine.during_upload["task"]["total"] == machine.report_zip.size());
    // Not the home screen's business, as collecting is not.
    CHECK(machine.during_upload["home"]["button"] != "Cancel");

    // Once it has arrived it is not kept here, and never was on the desktop.
    CHECK_FALSE(fs::exists(folder));
    CHECK(fs::is_empty(machine.desktop()));
}

TEST_CASE("bridge: who a report was from is remembered for the next one, and not in a zip made by hand") {
    Machine machine("report-remembered");
    put(machine.paths.home / "Collect-Logs.ps1", "# the script");
    put(machine.paths.config, "# by hand\nmic = off\n");
    {
        Controller controller(machine.parts());
        CHECK(controller.state()["report"]["name"] == "");
        CHECK(controller.state()["report"]["description_limit"] == 4000);
        controller.call("sendReport", {{"name", "Henry"}, {"email", "henry@skalitz.example"}, {"description", "x"}});
        // At once: it is what was typed, whether or not the report arrives.
        CHECK(controller.state()["report"]["name"] == "Henry");
        CHECK(controller.state()["report"]["email"] == "henry@skalitz.example");
        REQUIRE(task_over(controller));
        // It is not a setting the engine is started with: nothing was started again.
        CHECK(machine.engine_count() == 0);
    }
    const std::string text = get(machine.paths.config);
    CHECK(text.find("# by hand") == 0);
    CHECK(text.find("mic = off") != std::string::npos);
    CHECK(text.find("report_name = Henry") != std::string::npos);
    CHECK(text.find("report_email = henry@skalitz.example") != std::string::npos);
    // What was written is never kept: it is about one evening.
    CHECK(text.find("description") == std::string::npos);

    // The next window opens the form with them, and a report sent with the boxes emptied
    // forgets them.
    Controller again(machine.parts());
    CHECK(again.state()["report"]["name"] == "Henry");
    CHECK(again.state()["report"]["email"] == "henry@skalitz.example");
    again.call("sendReport", {{"name", ""}, {"email", ""}, {"description", ""}});
    REQUIRE(task_over(again));
    CHECK(again.state()["report"]["name"] == "");
    CHECK(get(machine.paths.config).find("report_") == std::string::npos);
    // Nothing written is still a report: the logs are what is wanted.
    REQUIRE(machine.sent.size() == 2);
    CHECK(machine.sent[1].form["description"] == "");
    CHECK(again.state()["task"]["result"] == "Sent, thank you. Reference AB12CD34.");
}

TEST_CASE("bridge: a report that cannot be sent leaves the zip on the desktop and says so") {
    Machine machine("report-offline");
    put(machine.paths.home / "Collect-Logs.ps1", "# the script");
    machine.upload_answer = Upload{};
    machine.upload_answer.trouble = "could not reach the server";
    Controller controller(machine.parts());
    controller.call("sendReport", {{"description", "Nothing happens when I hold the key."}});
    REQUIRE(task_over(controller));
    const json task = controller.state()["task"];
    CHECK(task["kind"] == "report");
    CHECK(task["result"] == "");
    CHECK(task["error"] ==
          "The report could not be sent (could not reach the server). The logs are saved on your desktop as "
          "Moonshine-logs-1.zip. Try again later, or send that file.");
    // Where Collect logs would have put it, whole, and what "Show" opens.
    const fs::path kept = machine.desktop() / "Moonshine-logs-1.zip";
    CHECK(get(kept) == machine.report_zip);
    CHECK(fs::path(task["path"].get<std::string>()) == kept);
    // Nothing of it is left where it was collected.
    CHECK_FALSE(fs::exists(machine.paths.home / "temp" / "moonshine-report"));
    controller.call("open", {{"what", "task"}});
    REQUIRE_FALSE(machine.opened.empty());
}

TEST_CASE("bridge: a report the service refuses is refused in the service's words") {
    Machine machine("report-refused");
    put(machine.paths.home / "Collect-Logs.ps1", "# the script");
    machine.upload_answer = Upload{};
    machine.upload_answer.status = 503;
    machine.upload_answer.trouble = "HTTP 503";
    machine.upload_answer.body =
        R"({"error":"day-full","message":"Too many reports have come in today. Please send it again tomorrow."})";
    Controller controller(machine.parts());
    controller.call("sendReport", json::object());
    REQUIRE(task_over(controller));
    CHECK(controller.state()["task"]["error"] ==
          "The report was not taken. Too many reports have come in today. Please send it again tomorrow. "
          "The logs are saved on your desktop as Moonshine-logs-1.zip.");
    CHECK(fs::exists(machine.desktop() / "Moonshine-logs-1.zip"));

    // A server that answers with something that is not the service's is said as that.
    controller.call("dismissTask", json::object());
    machine.upload_answer.status = 502;
    machine.upload_answer.trouble = "HTTP 502";
    machine.upload_answer.body = "<html>Bad gateway</html>";
    controller.call("sendReport", json::object());
    REQUIRE(task_over(controller));
    CHECK(controller.state()["task"]["error"].get<std::string>().find("The report could not be sent (HTTP 502).") == 0);
}

TEST_CASE("bridge: logs too big to send are not sent, and are on the desktop") {
    Machine machine("report-big");
    put(machine.paths.home / "Collect-Logs.ps1", "# the script");
    machine.report_zip = std::string(25 * 1024 * 1024 + 1, 'z');
    Controller controller(machine.parts());
    controller.call("sendReport", json::object());
    REQUIRE(task_over(controller));
    CHECK(machine.sent.empty());
    CHECK(controller.state()["task"]["error"] ==
          "The logs are too big to send as a report: 25 MB, and the most is 25. The logs are saved on your desktop as "
          "Moonshine-logs-1.zip. Send that file instead.");
    CHECK(fs::file_size(machine.desktop() / "Moonshine-logs-1.zip") == machine.report_zip.size());
}

TEST_CASE("bridge: what is written in a report is held to what the service keeps") {
    Machine machine("report-long");
    put(machine.paths.home / "Collect-Logs.ps1", "# the script");
    Controller controller(machine.parts());
    // 5000 characters of two bytes each, and a name with a line break in it.
    std::string essay;
    for (int i = 0; i < 5000; ++i) essay += "\xC5\x99";
    controller.call("sendReport", {{"name", "Henry\nof Skalitz"}, {"email", 7}, {"description", essay}});
    REQUIRE(task_over(controller));
    REQUIRE(machine.sent.size() == 1);
    const json form = machine.sent[0].form;
    REQUIRE(form.is_object());
    CHECK(form["name"] == "Henry of Skalitz");
    CHECK(form["email"] == "");
    // Cut between characters, not through one.
    CHECK(form["description"].get<std::string>().size() == 8000);
    CHECK(form["description"].get<std::string>() == essay.substr(0, 8000));
}

TEST_CASE("bridge: a report stopped while it is going is not sent, and nothing is left") {
    Machine machine("report-cancel");
    put(machine.paths.home / "Collect-Logs.ps1", "# the script");
    Controller controller(machine.parts());
    machine.hold_upload = true;
    controller.call("sendReport", {{"description", "x"}});
    REQUIRE(eventually([&] { return controller.state()["task"]["title"] == "Sending the report"; }));
    // One long job at a time: a second is refused with a sentence.
    const json second = controller.call("sendReport", {{"description", "y"}});
    CHECK(second["ok"] == false);
    CHECK(second["error"].get<std::string>().find("in the middle of something else") != std::string::npos);
    controller.call("cancelTask", json::object());
    REQUIRE(task_over(controller));
    CHECK(controller.state()["task"]["result"] == "Stopped. Nothing was sent.");
    CHECK(controller.state()["task"]["error"] == "");
    CHECK(machine.sent.empty());
    CHECK_FALSE(fs::exists(machine.paths.home / "temp" / "moonshine-report"));
    CHECK(fs::is_empty(machine.desktop()));
}

TEST_CASE("bridge: a report with no collector, or one that wrote nothing, is an error and sends nothing") {
    Machine machine("report-nothing");
    Controller controller(machine.parts());
    controller.call("sendReport", json::object());
    REQUIRE(task_over(controller));
    CHECK(controller.state()["task"]["error"].get<std::string>().find("Collect-Logs.ps1") != std::string::npos);

    controller.call("dismissTask", json::object());
    put(machine.paths.home / "Collect-Logs.ps1", "# the script");
    machine.report_zip.clear();
    machine.collect_output = "Compress-Archive : Access to the path is denied.\n";
    controller.call("sendReport", json::object());
    REQUIRE(task_over(controller));
    CHECK(controller.state()["task"]["error"].get<std::string>().find("Access to the path is denied") != std::string::npos);
    CHECK(machine.sent.empty());
}

// --- updating, repairing, removing -------------------------------------------------------------------

TEST_CASE("bridge: a newer version published is offered, and the same or an older one is not") {
    Machine machine("update-check");
    machine.install_manifest();
    machine.publish("0.9.101");
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(eventually([&] { return controller.state()["update"]["state"] == "available"; }));
    CHECK(controller.state()["update"]["latest"] == "0.9.101");

    machine.publish("0.9.100");
    controller.call("checkUpdate", json::object());
    REQUIRE(eventually([&] { return controller.state()["update"]["state"] == "current"; }));
    machine.publish("0.9.99");
    controller.call("checkUpdate", json::object());
    REQUIRE(eventually([&] { return controller.state()["update"]["state"] == "current" &&
                                    controller.state()["update"]["latest"] == "0.9.99"; }));

    machine.online = false;
    controller.call("checkUpdate", json::object());
    REQUIRE(eventually([&] { return controller.state()["update"]["state"] == "failed"; }));
    CHECK(controller.state()["update"]["error"] == "Could not look for updates: could not reach the server");
}

TEST_CASE("bridge: an installation from before there was a manifest says so") {
    Machine machine("no-manifest");
    Controller controller(machine.parts());
    controller.call("checkUpdate", json::object());
    REQUIRE(eventually([&] { return controller.state()["update"]["state"] == "failed"; }));
    CHECK(controller.state()["update"]["error"].get<std::string>().find("has no manifest") != std::string::npos);
}

TEST_CASE("bridge: updating downloads the installer, stops the engine, and hands over to it") {
    Machine machine("update");
    machine.install_manifest();
    machine.publish("0.9.101");
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));
    REQUIRE(eventually([&] { return controller.state()["update"]["state"] == "available"; }));
    controller.call("play", json::object());
    REQUIRE(eventually([&] { return controller.state()["engine"]["phase"] == "ready"; }));

    controller.call("applyUpdate", json::object());
    REQUIRE(eventually([&] { return machine.quits == 1; }));

    // The installer came through the same fetch as everything else: one file, with the
    // size and hash the published manifest gives, into a folder of its own.
    REQUIRE(machine.fetched.size() == 1);
    const Manifest& one = machine.fetched[0].first;
    REQUIRE(one.files.size() == 1);
    CHECK(one.files[0].path == "Moonshine-0.9.101-setup.exe");
    CHECK(one.files[0].url == "https://download.example/Moonshine-0.9.101-setup.exe");
    CHECK(one.files[0].bytes == 1000);
    CHECK(one.files[0].sha256 == std::string(64, 'b'));
    CHECK(machine.fetched[0].second == machine.paths.home / "temp" / "moonshine-update");

    // Into this folder, without its questions, and to open Moonshine again after.
    REQUIRE(machine.launched.size() == 1);
    const Command installer = machine.launched[0];
    CHECK(installer.exe == machine.paths.home / "temp" / "moonshine-update" / "Moonshine-0.9.101-setup.exe");
    CHECK(has_arg(installer, "/SILENT"));
    // Its questions are skipped; what goes wrong is still said.
    CHECK_FALSE(has_arg(installer, "/SUPPRESSMSGBOXES"));
    CHECK(has_arg(installer, "/RELAUNCH=1"));
    CHECK(has_arg(installer, "/DIR=" + machine.paths.home.string()));

    // In that order: nothing is replaced under a running engine, and the installer does
    // not find this app still claiming to be open.
    CHECK(machine.order == std::vector<std::string>{"fetched", "engine stopped", "released",
                                                    "launched Moonshine-0.9.101-setup.exe", "quit"});
}

TEST_CASE("bridge: an update that did not download changes nothing") {
    Machine machine("update-fails");
    machine.install_manifest();
    machine.publish("0.9.101");
    machine.fetch_result.bad = {"Moonshine-0.9.101-setup.exe"};
    machine.fetch_result.trouble = "could not reach the server";
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(eventually([&] { return controller.state()["update"]["state"] == "available"; }));
    controller.call("applyUpdate", json::object());
    REQUIRE(task_over(controller));
    CHECK(controller.state()["task"]["error"].get<std::string>().find("did not download") != std::string::npos);
    CHECK(machine.launched.empty());
    CHECK(machine.quits == 0);
}

TEST_CASE("bridge: a published version with no installer, or one this would not run, is not run") {
    Machine machine("update-odd");
    machine.install_manifest();
    Controller controller(machine.parts());
    for (const char* url : {"", "https://download.example/setup.msi", "https://download.example/a%20b.exe",
                            "https://download.example/setup.exe?next=../../evil"}) {
        json manifest = {{"version", "0.9.101"}, {"files", json::array()}};
        if (*url) manifest["setup"] = {{"url", url}, {"bytes", 10}, {"sha256", std::string(64, 'b')}};
        machine.published = manifest.dump();
        controller.call("dismissTask", json::object());
        controller.call("applyUpdate", {{"reinstall", true}});
        REQUIRE(task_over(controller));
        CHECK_MESSAGE(controller.state()["task"]["error"].get<std::string>().find("does not come with an installer") !=
                          std::string::npos,
                      url);
    }
    CHECK(machine.launched.empty());
    CHECK(machine.fetched.empty());
}

TEST_CASE("bridge: the installer an update ran is gone the next time the window opens; a part download is kept") {
    Machine machine("update-leftover");
    const fs::path folder = machine.paths.home / "temp" / "moonshine-update";
    fs::create_directories(folder);
    std::ofstream(folder / "Moonshine-0.9.100-setup.exe") << "the last update";
    std::ofstream(folder / "Moonshine-0.9.101-setup.exe.part") << "half of the next";
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    CHECK_FALSE(fs::exists(folder / "Moonshine-0.9.100-setup.exe"));
    CHECK(fs::exists(folder / "Moonshine-0.9.101-setup.exe.part"));
}

TEST_CASE("bridge: updating to the version already here is a repair") {
    Machine machine("update-same");
    machine.install_manifest();
    machine.publish("0.9.100");
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(eventually([&] { return controller.state()["update"]["state"] == "current"; }));
    controller.call("applyUpdate", json::object());
    REQUIRE(task_over(controller));
    CHECK(controller.state()["task"]["kind"] == "repair");
    REQUIRE(machine.fetched.size() == 1);
    CHECK(machine.fetched[0].first.files[0].path == "models/llm/model.gguf");
    CHECK(machine.launched.empty());
}

TEST_CASE("bridge: repair fetches the installed manifest's files over a stopped engine, and checks again") {
    Machine machine("repair");
    machine.install_manifest();
    machine.where = where_report(true, false);
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));
    CHECK(controller.state()["home"]["fix"] == "repair");

    machine.fetch_result.fetched = 1;
    machine.where = where_report();
    controller.call("repair", json::object());
    REQUIRE(task_over(controller));
    json state = controller.state();
    CHECK(state["task"]["kind"] == "repair");
    CHECK(state["task"]["error"] == "");
    CHECK(state["task"]["result"] == "1 file was downloaded again. Everything is now in place.");
    REQUIRE(machine.fetched.size() == 1);
    CHECK(machine.fetched[0].second == machine.paths.home);
    CHECK(machine.fetched[0].first.version == "0.9.100");
    // And the installation is looked at again, so the home screen says what is now true.
    REQUIRE(eventually([&] { return controller.state()["home"]["title"] == "Ready to play"; }));

    // Nothing wrong is said as that.
    machine.fetch_result.fetched = 0;
    controller.call("dismissTask", json::object());
    controller.call("repair", json::object());
    REQUIRE(task_over(controller));
    CHECK(controller.state()["task"]["result"] == "Every file is in place and correct.");
}

TEST_CASE("bridge: repair that could not finish says so and keeps what it has") {
    Machine machine("repair-fails");
    machine.install_manifest();
    machine.fetch_result.bad = {"models/llm/model.gguf"};
    machine.fetch_result.trouble = "models/llm/model.gguf: the transfer stalled, after 5 attempts";
    Controller controller(machine.parts());
    controller.call("repair", json::object());
    REQUIRE(task_over(controller));
    const std::string error = controller.state()["task"]["error"];
    CHECK(error.find("the transfer stalled") != std::string::npos);
    CHECK(error.find("what was downloaded is kept") != std::string::npos);
}

TEST_CASE("bridge: repair puts the mod back in the game only where the installer had put one") {
    Machine machine("repair-mod");
    machine.install_manifest();
    const fs::path game = machine.paths.home / "game";
    json report = where_report();
    report["game_root"] = game.string();
    machine.where = report;
    put(machine.paths.home / "mod" / "moonshine_names" / "mod.manifest", "<mod version 2/>");
    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));

    // Subscribed on the Workshop: no folder in the game's mods, and none is made.
    controller.call("repair", json::object());
    REQUIRE(task_over(controller));
    CHECK_FALSE(fs::exists(game / "mods" / "moonshine_names"));

    put(game / "mods" / "moonshine_names" / "mod.manifest", "<mod version 1/>");
    controller.call("dismissTask", json::object());
    controller.call("repair", json::object());
    REQUIRE(task_over(controller));
    CHECK(get(game / "mods" / "moonshine_names" / "mod.manifest") == "<mod version 2/>");
}

TEST_CASE("bridge: one long job at a time") {
    Machine machine("one-task");
    machine.install_manifest();
    put(machine.paths.home / "Collect-Logs.ps1", "# the script");
    Controller controller(machine.parts());
    machine.hold_fetch = true;
    controller.call("repair", json::object());
    REQUIRE(eventually([&] { return controller.state()["task"]["running"] == true; }));
    // While it runs it is what the home screen is about.
    CHECK(controller.state()["home"]["title"] == "Repairing files");
    CHECK(controller.state()["home"]["action"] == "cancelTask");
    controller.call("collectLogs", json::object());
    controller.call("dismissTask", json::object());
    CHECK(controller.state()["task"]["kind"] == "repair");
    CHECK(controller.state()["task"]["running"] == true);
    machine.hold_fetch = false;
    REQUIRE(task_over(controller));
    // The second was not started over the first, nor after it.
    CHECK(controller.state()["task"]["kind"] == "repair");
    for (const Command& command : machine.ran) CHECK(command.exe.filename() != "powershell.exe");
}

TEST_CASE("bridge: a download that is cancelled stops, and says what it kept") {
    Machine machine("cancel");
    machine.install_manifest();
    Controller controller(machine.parts());
    machine.hold_fetch = true;
    controller.call("repair", json::object());
    REQUIRE(eventually([&] { return controller.state()["task"]["running"] == true; }));
    controller.call("cancelTask", json::object());
    REQUIRE(task_over(controller));
    const json task = controller.state()["task"];
    CHECK(task["error"] == "");
    CHECK(task["result"] == "Stopped. What was downloaded is kept, and Repair carries on from there.");
    // And the next one is not stopped before it starts by the last one's cancel.
    machine.hold_fetch = false;
    controller.call("dismissTask", json::object());
    controller.call("repair", json::object());
    REQUIRE(task_over(controller));
    CHECK(controller.state()["task"]["result"] == "Every file is in place and correct.");
}

TEST_CASE("bridge: uninstalling removes the key, and the mod only when asked, then runs the uninstaller") {
    Machine machine("uninstall");
    const fs::path game = machine.paths.home / "game";
    json report = where_report();
    report["game_root"] = game.string();
    machine.where = report;
    put(game / "mods" / "moonshine_names" / "mod.manifest", "<mod/>");
    put(game / "mods" / "someone_elses_mod" / "mod.manifest", "<mod/>");
    machine.uninstaller = machine.paths.home / "unins000.exe";
    {
        Controller controller(machine.parts());
        machine.secrets->set("sk-kept-0123456789", nullptr);
        controller.start(Controller::Start::wait);
        REQUIRE(checked(controller));
        controller.call("play", json::object());
        REQUIRE(eventually([&] { return controller.state()["engine"]["phase"] == "ready"; }));

        CHECK(controller.call("uninstall", {{"remove_mod", false}})["ok"] == true);
        REQUIRE(eventually([&] { return machine.quits == 1; }));
        CHECK(machine.secrets->get().empty());
        // Not asked for: the mod stays where it is.
        CHECK(fs::exists(game / "mods" / "moonshine_names" / "mod.manifest"));
        REQUIRE(machine.launched.size() == 1);
        CHECK(machine.launched[0].exe == machine.uninstaller);
        // Confirmed in the window; the uninstaller is not to ask again. Its log goes
        // where it will still be when the installation is not.
        const std::string log = "/LOG=" + (machine.paths.home / "temp" / "moonshine-uninstall.log").string();
        CHECK(machine.launched[0].args == std::vector<std::string>{"/SILENT", log});
        CHECK(machine.order == std::vector<std::string>{"engine stopped", "released", "launched unins000.exe", "quit"});
    }
    {
        Controller controller(machine.parts());
        controller.start(Controller::Start::wait);
        REQUIRE(checked(controller));
        CHECK(controller.call("uninstall", {{"remove_mod", true}})["ok"] == true);
        REQUIRE(eventually([&] { return machine.quits == 2; }));
        CHECK_FALSE(fs::exists(game / "mods" / "moonshine_names"));
        // Only ours.
        CHECK(fs::exists(game / "mods" / "someone_elses_mod" / "mod.manifest"));
    }
}

TEST_CASE("bridge: a copy the installer did not put there has nothing to uninstall it with") {
    Machine machine("no-uninstaller");
    Controller controller(machine.parts());
    const json answer = controller.call("uninstall", {{"remove_mod", true}});
    CHECK(answer["ok"] == false);
    CHECK(answer["error"].get<std::string>().find("was not put here by its installer") != std::string::npos);
    CHECK(machine.launched.empty());
    CHECK(machine.quits == 0);
}

TEST_CASE("bridge: the folders and files a button opens") {
    Machine machine("open");
    put(machine.paths.home / "README.txt", "read me");
    put(machine.paths.home / "LICENSES" / "README.txt", "licences");
    Controller controller(machine.parts());
    CHECK(controller.call("open", {{"what", "logs"}})["ok"] == true);
    CHECK(controller.call("open", {{"what", "readme"}})["ok"] == true);
    CHECK(controller.call("open", {{"what", "licences"}})["ok"] == true);
    CHECK(machine.opened == std::vector<std::string>{machine.paths.logs.string(),
                                                     (machine.paths.home / "README.txt").string(),
                                                     (machine.paths.home / "LICENSES" / "README.txt").string()});
    CHECK(controller.call("open", {{"what", "nothing"}})["ok"] == false);
    CHECK(controller.call("no such call", json::object())["ok"] == false);
}

TEST_CASE("bridge: Henry's voice is discovered from models/phonon, saved, passed to the engine, and previewed") {
    Machine machine("henry-voice");
    const fs::path phonon = machine.paths.home / "models" / "phonon";
    put(phonon / "voices" / "spencer.safetensors", "w");
    put(phonon / "voices" / "bryony.safetensors", "w");
    put(phonon / "voices" / "heidi_custom.safetensors", "w");
    put(phonon / "voices" / "readme.txt", "not a voice");
    put(phonon / "voices.json",
        R"({"voices":[)"
        R"({"id":"spencer","name":"Spencer","locale":"en-gb","gender":"male","age":"Middle-age","description":"Default voice."},)"
        R"({"id":"bryony","name":"Bryony","locale":"en-gb","gender":"female","age":"Middle-age","description":"Full, rich mid-range tones."},)"
        R"({"id":"missing_voice","name":"Missing","locale":"en-gb","gender":"female","age":"Adult","description":"Not on disk."})"
        R"(]})");

    const json voices = available_voices(machine.paths.home);
    REQUIRE(voices.size() == 3);
    // Sorted by display name; only .safetensors files on disk are listed; unknown files get formatted names.
    CHECK(voices[0]["id"] == "bryony");
    CHECK(voices[0]["name"] == "Bryony");
    CHECK(voices[0]["locale"] == "en-gb");
    CHECK(voices[0]["gender"] == "female");
    CHECK(voices[0]["age"] == "Middle-age");
    CHECK(voices[0]["description"] == "Full, rich mid-range tones.");
    CHECK(voices[1]["id"] == "heidi_custom");
    CHECK(voices[1]["name"] == "Heidi Custom");
    CHECK(voices[1]["locale"] == "custom");
    CHECK(voices[2]["id"] == "spencer");

    Controller controller(machine.parts());
    controller.start(Controller::Start::wait);
    REQUIRE(checked(controller));

    json state = controller.state();
    CHECK(state["default_henry_voice"] == "spencer");
    CHECK(state["settings"]["henry_voice"] == "");
    CHECK(state["voices"].size() == 3);

    // Invalid voice names are refused and nothing is written.
    CHECK(controller.call("saveSettings", {{"henry_voice", "../evil"}})["ok"] == false);
    CHECK(controller.call("previewVoice", {{"voice", "../evil"}})["ok"] == false);

    // Preview speaks through moonshine_app --speak --actor, defaulting to spencer when empty.
    CHECK(Controller::slow("previewVoice"));
    CHECK(controller.call("previewVoice", {{"voice", ""}})["ok"] == true);
    CHECK(has_arg(machine.last_run(), "--speak"));
    CHECK(has_arg(machine.last_run(), "--no-phrase-cache"));
    CHECK(arg_after(machine.last_run(), "--actor") == "spencer");

    CHECK(controller.call("previewVoice", {{"voice", "bryony"}})["ok"] == true);
    CHECK(arg_after(machine.last_run(), "--actor") == "bryony");

    // Start playing, then change Henry's voice: saved to moonshine.cfg and engine restarted with --henry-voice.
    controller.call("play", json::object());
    REQUIRE(eventually([&] { return controller.state()["engine"]["phase"] == "ready"; }));
    CHECK_FALSE(has_arg(machine.last_engine(), "--henry-voice"));

    const json saved = controller.call("saveSettings", {{"henry_voice", "bryony"}});
    CHECK(saved["ok"] == true);
    CHECK(saved["restarted"] == true);
    CHECK(get(machine.paths.config).find("henry_voice = bryony") != std::string::npos);
    REQUIRE(eventually([&] { return machine.engine_count() == 2 && controller.state()["engine"]["phase"] == "ready"; }));
    CHECK(arg_after(machine.last_engine(), "--henry-voice") == "bryony");

    // Back to default removes henry_voice from moonshine.cfg and drops --henry-voice.
    CHECK(controller.call("saveSettings", {{"henry_voice", ""}})["restarted"] == true);
    CHECK(get(machine.paths.config).find("henry_voice") == std::string::npos);
    REQUIRE(eventually([&] { return machine.engine_count() == 3 && controller.state()["engine"]["phase"] == "ready"; }));
    CHECK_FALSE(has_arg(machine.last_engine(), "--henry-voice"));
}
