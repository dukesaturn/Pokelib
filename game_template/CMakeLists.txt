cmake_minimum_required(VERSION 3.25)
project(pokemon_demo VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(MSVC)
    set(POKELIB_WARNINGS /W4)
    add_compile_options(/utf-8)
else()
    set(POKELIB_WARNINGS -Wall -Wextra -Wpedantic)
endif()

set(POKELIB_BUILD_TESTS OFF)
set(POKELIB_BUILD_EXAMPLES OFF)
set(POKELIB_BUILD_TOOLS OFF)
set(POKELIB_INSTALL OFF)
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/.." pokelib EXCLUDE_FROM_ALL)

find_package(nlohmann_json REQUIRED)
find_package(Threads REQUIRED)
find_package(raylib 6.0 QUIET)
if(NOT raylib_FOUND)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/6.0.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP ON
        SYSTEM)
    FetchContent_MakeAvailable(raylib)
endif()

add_library(game_logic STATIC
    logic/app/Game.cpp
    logic/battle/BattleScreen.cpp
    logic/core/Settings.cpp
    logic/debug/DebugEditor.cpp
    logic/quests/QuestJournal.cpp
    logic/menu/PauseMenu.cpp
    logic/map/WorldMap.cpp
    logic/world/BattleEvents.cpp
    logic/world/Layout.cpp
    logic/world/Overworld.cpp
    logic/world/WorldViewBuilder.cpp
)
target_include_directories(game_logic PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(game_logic PUBLIC pokelib::pokelib Threads::Threads nlohmann_json::nlohmann_json)
target_compile_options(game_logic PRIVATE ${POKELIB_WARNINGS})

add_library(game_engine STATIC
    engine/ArenaRenderer.cpp
    engine/Assets.cpp
    engine/Atmosphere.cpp
    engine/DebugPanel.cpp
    engine/RoomDecor.cpp
    engine/Canvas.cpp
    engine/Cartography.cpp
    engine/EvolutionScene.cpp
    engine/Characters.cpp
    engine/Effects.cpp
    engine/Facades.cpp
    engine/InteriorRenderer.cpp
    engine/Shapes.cpp
    engine/Sprites.cpp
    engine/Terrain.cpp
    engine/MusicPlayer.cpp
    engine/BattleIntro.cpp
    engine/SoundPlayer.cpp
    engine/Theme.cpp
    engine/Hud.cpp
    engine/Renderer.cpp
    engine/RiggedModel.cpp
    engine/WorldRenderer.cpp
)
target_link_libraries(game_engine PUBLIC game_logic raylib nlohmann_json::nlohmann_json)
target_compile_options(game_engine PRIVATE ${POKELIB_WARNINGS})

add_executable(pokemon_demo game.cpp)
target_link_libraries(pokemon_demo PRIVATE game_logic game_engine)
target_compile_options(pokemon_demo PRIVATE ${POKELIB_WARNINGS})
target_compile_definitions(pokemon_demo PRIVATE
    GAME_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data"
    GAME_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets")
