cmake_minimum_required(VERSION 3.20)
project(kcd2modgen CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SQLite and miniz are vendored so a checkout builds with nothing installed. SQLite is the
# one amalgamation at the repository root, shared with the app (app/CMakeLists.txt): the
# two read the same npcs.sqlite, so one copy between them is one version of the format.
add_library(sqlite3 STATIC ../third_party/sqlite3/sqlite3.c)
target_include_directories(sqlite3 PUBLIC ../third_party/sqlite3)
target_compile_definitions(sqlite3 PRIVATE
    SQLITE_OMIT_LOAD_EXTENSION
    SQLITE_THREADSAFE=0
    SQLITE_DQS=0
    SQLITE_DEFAULT_MEMSTATUS=0
)
if(NOT MSVC)
    target_compile_options(sqlite3 PRIVATE -w)
endif()

add_library(miniz STATIC vendor/miniz/miniz.c)
target_include_directories(miniz PUBLIC vendor/miniz)
if(NOT MSVC)
    target_compile_options(miniz PRIVATE -w)
endif()

add_library(kcd2modgen_lib STATIC
    src/npcdb.cpp
    src/emit_common.cpp
    src/emit_storm.cpp
    src/emit_quest_ids.cpp
    src/emit_quest_graph.cpp
    src/emit_locate_qa.cpp
    src/emit_dialogues_quest.cpp
    src/emit_dialogues_giver.cpp
    src/emit_dialogues_main.cpp
    src/emit_items.cpp
    src/emit_lua_state.cpp
    src/emit_lua.cpp
    src/emit_lua_core.cpp
    src/emit_lua_npc_orders.cpp
    src/emit_lua_mutt.cpp
    src/emit_lua_duel.cpp
    src/emit_lua_conversation.cpp
    src/emit_lua_watchers.cpp
    src/emit_lua_quests.cpp
    src/pak.cpp
)
target_include_directories(kcd2modgen_lib PUBLIC src)
target_link_libraries(kcd2modgen_lib PUBLIC sqlite3 miniz)

add_executable(kcd2modgen src/main.cpp)
target_link_libraries(kcd2modgen PRIVATE kcd2modgen_lib)

add_executable(kcd2modgen_tests
    tests/test_main.cpp
    tests/test_emit_common.cpp
    tests/test_emit_storm.cpp
    tests/test_emit_quests.cpp
    tests/test_emit_dialogues.cpp
    tests/test_emit_items.cpp
    tests/test_emit_lua.cpp
)
target_include_directories(kcd2modgen_tests PRIVATE ../app/vendor/doctest)
target_link_libraries(kcd2modgen_tests PRIVATE kcd2modgen_lib)

# The other half of a conversation -- the part that writes the files the Lua cannot --
# is the app (app/), because it needs the model anyway and because two implementations
# of the same turn protocol would drift. `moonshine_app --game --canned` is the
# placeholder-turn version of it. scripts/build_mod.sh is what runs this generator.
