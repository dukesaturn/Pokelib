#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <map>

#include "MemoryResourceProvider.hpp"
#include "Components.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

std::unique_ptr<IGameContext> seeded(std::uint64_t seed) {
    GameOptions options;
    options.randomSeed = seed;
    return createGameContext(options);
}

std::map<std::string, int> speciesIn(const std::vector<EncounterEntry>& entries) {
    std::map<std::string, int> result;
    for (const auto& entry : entries) result[entry.speciesId] = entry.weight;
    return result;
}

}

TEST_CASE("the table depends on the map, the ground and the hour", "[encounter]") {
    auto game = seeded(1);
    IEncounterService& encounters = game->encounters();

    const auto night = speciesIn(encounters.table("route_1", "grass", 3));
    CHECK(night == std::map<std::string, int>{{"rattata", 40}, {"zubat", 30}, {"oddish", 25}});

    const auto day = speciesIn(encounters.table("route_1", "grass", 12));
    CHECK(day.contains("pidgey"));
    CHECK(day.contains("caterpie"));
    CHECK(day.contains("spearow"));
    CHECK_FALSE(day.contains("zubat"));
    CHECK_FALSE(day.contains("oddish"));

    const auto water = speciesIn(encounters.table("route_1", "water", 3));
    CHECK(water.at("magikarp") == 100);
    CHECK(water.size() > 1);
    CHECK(encounters.table("route_1", "fishing", 12).empty());
    CHECK(encounters.table("nowhere", "grass", 12).empty());
    CHECK_THROWS(encounters.table("route_1", "grass", 24));
}

TEST_CASE("a roll gives a wild Pokemon from the table", "[encounter]") {
    auto game = seeded(2);
    IEncounterService& encounters = game->encounters();

    std::map<std::string, int> seen;
    for (int i = 0; i < 2000; ++i) {
        auto wild = encounters.roll("route_1", "grass", 3);
        REQUIRE(wild);
        ++seen[wild->species().id];
        CHECK(wild->level() >= 2);
        CHECK(wild->level() <= 6);
    }
    CHECK(seen.size() == 3);
    CHECK(seen.contains("rattata"));
    CHECK(seen.contains("zubat"));
    CHECK(seen.contains("oddish"));
    CHECK(seen["rattata"] > 700);
    CHECK(seen["rattata"] < 1000);
    CHECK(seen["oddish"] < seen["zubat"]);

    CHECK_FALSE(encounters.roll("route_1", "fishing", 3));
}

TEST_CASE("levels stay inside the range of the entry", "[encounter]") {
    auto game = seeded(3);
    for (int i = 0; i < 300; ++i) {
        auto wild = game->encounters().roll("route_1", "water", 12);
        REQUIRE(wild);
        const auto& entries = wild->species().encounters;
        const auto entry = std::find_if(entries.begin(), entries.end(), [](const SpeciesEncounter& e) {
            return e.mapId == "route_1" && e.kind == "water";
        });
        REQUIRE(entry != entries.end());
        CHECK(wild->level() >= entry->minLevel);
        CHECK(wild->level() <= entry->maxLevel);
    }
}

TEST_CASE("the same seed gives the same encounters", "[encounter]") {
    auto first = seeded(9);
    auto second = seeded(9);
    for (int i = 0; i < 50; ++i) {
        auto a = first->encounters().roll("marlow", "grass", 23);
        auto b = second->encounters().roll("marlow", "grass", 23);
        REQUIRE(a);
        REQUIRE(b);
        CHECK(a->species().id == b->species().id);
        CHECK(a->level() == b->level());
    }
}

TEST_CASE("stepping on tall grass sometimes starts an encounter", "[encounter]") {
    auto game = seeded(4);
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.setLocation(Location{"dawnbrook", {4, 16}, {}, {}, {}});
    REQUIRE(game->world().tileAt(player, {4, 16}).id == "grass");

    int found = 0;
    for (int i = 0; i < 1000; ++i)
        if (auto wild = game->encounters().onStep(player, 12)) {
            ++found;
            CHECK(wild->species().id != "zubat");
        }
    CHECK(found > 90);
    CHECK(found < 220);
}

TEST_CASE("only tiles with an encounter kind start encounters", "[encounter]") {
    auto game = seeded(5);
    Player player = game->trainerFactory().createPlayer("player", "Red");
    REQUIRE(game->world().tileAt(player, player.location().position).id == "ground");
    for (int i = 0; i < 300; ++i) CHECK_FALSE(game->encounters().onStep(player, 12));

    player.setLocation(Location{"dawnbrook", {22, 16}, {}, {}, {}});
    REQUIRE(game->world().tileAt(player, {22, 16}).encounter == "water");
    int found = 0;
    for (int i = 0; i < 1000; ++i)
        if (auto wild = game->encounters().onStep(player, 12)) {
            ++found;
            CHECK(wild->species().id == "magikarp");
        }
    CHECK(found > 40);
    CHECK(found < 140);

    player.setLocation(Location{"dawnbrook", {26, 9}, {}, {}, {}});
    game->world().enter(player);
    for (int i = 0; i < 300; ++i) CHECK_FALSE(game->encounters().onStep(player, 12));
}

TEST_CASE("a destroyed tile no longer starts encounters", "[encounter]") {
    auto game = seeded(6);
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.changeTile(TileChange{"dawnbrook", {14, 15}, "ground"});
    player.setLocation(Location{"dawnbrook", {14, 15}, {}, {}, {}});
    for (int i = 0; i < 200; ++i) CHECK_FALSE(game->encounters().onStep(player, 12));
}

TEST_CASE("encounter chances are validated", "[encounter]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    auto load = [&] { return createDataRepository(*core::createJsonService(), mem); };
    const std::string original = mem.files["config/world.json"];

    SECTION("a chance of zero") {
        auto text = original;
        const auto pos = text.find("\"encounterChance\": 15");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 21, "\"encounterChance\": 0");
        mem.files["config/world.json"] = text;
        CHECK_THROWS_WITH(load(), ContainsSubstring("encounterChance must be between 1 and 100 in tile 'grass'"));
    }
    SECTION("a chance without an encounter kind") {
        auto text = original;
        const auto pos = text.find("\"id\": \"ground\"");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 14, "\"encounterChance\": 5, \"id\": \"ground\"");
        mem.files["config/world.json"] = text;
        CHECK_THROWS_WITH(load(), ContainsSubstring("encounterChance needs an encounter kind in tile 'ground'"));
    }
}

TEST_CASE("a rolled Pokemon can be fought", "[encounter]") {
    auto game = seeded(7);
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.receivePokemon(game->pokemonFactory().create("charmander", 30));
    auto wild = game->encounters().roll("route_1", "grass", 12);
    REQUIRE(wild);
    CHECK_NOTHROW(BattleSetup::againstWild(player, std::move(*wild)));
}
