#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <thread>

#include "pokelib/Services.hpp"

using namespace pokelib;

namespace {

std::filesystem::path freshDirectory(const char* name) {
    const auto dir = std::filesystem::temp_directory_path() / name;
    std::filesystem::remove_all(dir);
    return dir;
}

GameState makeState(IGameContext& game, const std::string& name, int money) {
    GameState state = game.newGame("id", name);
    state.player().receivePokemon(game.pokemonFactory().create("pikachu", 10));
    state.player().addMoney(money);
    state.addPlayTime(125);
    return state;
}

}

TEST_CASE("slots save and load a whole game", "[slots]") {
    auto game = createGameContext();
    const auto dir = freshDirectory("pokelib_slots_a");
    auto slots = game->saveSlots(dir);
    CHECK_FALSE(slots->exists("one"));
    CHECK(slots->list().empty());

    slots->save("one", makeState(*game, "Red", 700));
    CHECK(slots->exists("one"));
    const GameState loaded = slots->load("one");
    CHECK(loaded.player().name() == "Red");
    CHECK(loaded.playTimeSeconds() == 125);
    CHECK(loaded.player().money() >= 700);
    std::filesystem::remove_all(dir);
}

TEST_CASE("the list describes every slot without loading it", "[slots]") {
    auto game = createGameContext();
    const auto dir = freshDirectory("pokelib_slots_b");
    auto slots = game->saveSlots(dir);
    slots->save("first", makeState(*game, "Red", 100));
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    slots->save("second", makeState(*game, "Blue", 200));

    const auto list = slots->list();
    REQUIRE(list.size() == 2);
    CHECK(list[0].slot == "second");
    CHECK(list[1].slot == "first");
    CHECK(list[0].valid);
    CHECK(list[0].summary.playerName == "Blue");
    CHECK(list[0].summary.partySize == 1);
    CHECK(list[0].summary.playTimeSeconds == 125);
    CHECK(list[0].summary.version == kSaveFormatVersion);
    CHECK(list[0].summary.pokedexCaught >= 1);
    CHECK_FALSE(list[0].summary.mapId.empty());
    std::filesystem::remove_all(dir);
}

TEST_CASE("a broken file is listed as invalid and other files are ignored", "[slots]") {
    auto game = createGameContext();
    const auto dir = freshDirectory("pokelib_slots_c");
    auto slots = game->saveSlots(dir);
    slots->save("good", makeState(*game, "Red", 0));
    std::ofstream(dir / "broken.json") << "{ not json";
    std::ofstream(dir / "notes.txt") << "hello";
    std::ofstream(dir / "bad name.json") << "{}";

    const auto list = slots->list();
    REQUIRE(list.size() == 2);
    int invalid = 0;
    for (const auto& info : list)
        if (!info.valid) {
            ++invalid;
            CHECK(info.slot == "broken");
            CHECK_FALSE(info.error.empty());
        }
    CHECK(invalid == 1);
    CHECK_THROWS_AS(slots->load("broken"), SaveError);
    std::filesystem::remove_all(dir);
}

TEST_CASE("slot names are checked and removing works", "[slots]") {
    auto game = createGameContext();
    const auto dir = freshDirectory("pokelib_slots_d");
    auto slots = game->saveSlots(dir);
    for (const char* bad : {"", "../escape", "a/b", "with space", "dot.json"})
        CHECK_THROWS_AS(slots->path(bad), SaveError);
    CHECK_THROWS_AS(slots->save("../escape", makeState(*game, "Red", 0)), SaveError);
    CHECK_THROWS_AS(slots->load("missing"), SaveError);

    slots->save("slot_1", makeState(*game, "Red", 0));
    CHECK(slots->remove("slot_1"));
    CHECK_FALSE(slots->exists("slot_1"));
    CHECK_FALSE(slots->remove("slot_1"));
    CHECK(slots->directory() == dir);
    std::filesystem::remove_all(dir);
}

TEST_CASE("a slot can be overwritten", "[slots]") {
    auto game = createGameContext();
    const auto dir = freshDirectory("pokelib_slots_e");
    auto slots = game->saveSlots(dir);
    slots->save("one", makeState(*game, "Red", 0));
    slots->save("one", makeState(*game, "Green", 0));
    CHECK(slots->list().size() == 1);
    CHECK(slots->load("one").player().name() == "Green");
    std::filesystem::remove_all(dir);
}
