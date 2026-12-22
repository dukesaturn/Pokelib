#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <filesystem>
#include <fstream>

#include "MemoryResourceProvider.hpp"
#include "Components.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

std::string replaceOnce(std::string text, const std::string& from, const std::string& to) {
    const auto pos = text.find(from);
    REQUIRE(pos != std::string::npos);
    text.replace(pos, from.size(), to);
    return text;
}

std::unique_ptr<IDataRepository> load(const core::IResourceProvider& res) {
    return createDataRepository(*core::createJsonService(), res);
}

Position findGrass(const MapData& map, const IDataRepository& data) {
    for (int y = 0; y < map.height; ++y)
        for (int x = 0; x < map.width; ++x)
            if (data.worldConfig().findTile(map.tileIdAt({x, y}))->get().encounter == "grass") return {x, y};
    return {0, 0};
}

Position findShore(const MapData& map, const IDataRepository& data, Direction& facing) {
    for (int y = 0; y < map.height; ++y)
        for (int x = 0; x < map.width; ++x) {
            if (data.worldConfig().findTile(map.tileIdAt({x, y}))->get().kind != TileKind::Water) continue;
            for (Direction d : {Direction::Up, Direction::Down, Direction::Left, Direction::Right}) {
                const Position stand = Position{x, y}.step(d == Direction::Up ? Direction::Down
                                                          : d == Direction::Down ? Direction::Up
                                                          : d == Direction::Left ? Direction::Right
                                                                                 : Direction::Left);
                if (map.inBounds(stand) &&
                    data.worldConfig().findTile(map.tileIdAt(stand))->get().kind == TileKind::Walkable) {
                    facing = d;
                    return stand;
                }
            }
        }
    return {0, 0};
}

struct Fixture {
    std::unique_ptr<IGameContext> game = [] {
        GameOptions options;
        options.randomSeed = 11;
        return createGameContext(options);
    }();
    Player player = game->trainerFactory().createPlayer("player", "Red");

    Fixture() {
        player.receivePokemon(game->pokemonFactory().create("charmander", 30));
        const MapData& map = game->data().map("route_1");
        player.setLocation(Location{"route_1", findGrass(map, game->data()), {}, {}, {}});
    }

    int wildCount(int steps) {
        int found = 0;
        for (int i = 0; i < steps; ++i)
            if (game->encounters().onStep(player, 12)) ++found;
        return found;
    }
};

}

TEST_CASE("a repel stops weak wild Pokemon for a number of steps", "[modifiers]") {
    Fixture f;
    CHECK(f.wildCount(300) > 0);
    f.player.bag().add("repel");
    CHECK(f.game->encounters().useRepel(f.player, "repel"));
    CHECK(f.player.repelSteps() == 100);
    CHECK(f.player.bag().count("repel") == 0);
    CHECK(f.wildCount(100) == 0);
    CHECK(f.player.repelSteps() == 0);
    CHECK(f.wildCount(300) > 0);
}

TEST_CASE("a repel does not stop a Pokemon stronger than the lead", "[modifiers]") {
    Fixture f;
    f.player.partyMember(0).gainExperience(0);
    Player weak = f.game->trainerFactory().createPlayer("weak", "Weak");
    weak.receivePokemon(f.game->pokemonFactory().create("charmander", 1));
    weak.setLocation(f.player.location());
    weak.setRepelSteps(100000);
    int found = 0;
    for (int i = 0; i < 400; ++i)
        if (f.game->encounters().onStep(weak, 12)) ++found;
    CHECK(found > 0);
}

TEST_CASE("using a repel needs the item", "[modifiers]") {
    Fixture f;
    CHECK_FALSE(f.game->encounters().useRepel(f.player, "repel"));
    CHECK_THROWS_AS(f.game->encounters().useRepel(f.player, "potion"), WorldError);
    CHECK(f.player.repelSteps() == 0);
}

TEST_CASE("repel steps are saved", "[modifiers]") {
    Fixture f;
    f.player.setRepelSteps(42);
    const Player loaded = f.game->saveService().deserialize(f.game->saveService().serialize(f.player));
    CHECK(loaded.repelSteps() == 42);
}

TEST_CASE("an ability of the lead changes the wild encounter rate", "[modifiers]") {
    auto rateOf = [](const std::string& ability) {
        auto mem = MemoryResourceProvider::fromEmbedded();
        const auto dir = std::filesystem::temp_directory_path() / ("pokelib_rate_" + ability);
        std::filesystem::remove_all(dir);
        std::filesystem::create_directories(dir / "species");
        std::ofstream(dir / "species" / "charmander.json")
            << replaceOnce(mem.files["species/charmander.json"], "\"blaze\"", "\"" + ability + "\"");
        GameOptions options;
        options.randomSeed = 5;
        options.dataOverrideDirectory = dir;
        auto game = createGameContext(options);
        Player player = game->trainerFactory().createPlayer("player", "Red");
        player.receivePokemon(game->pokemonFactory().create("charmander", 10));
        CHECK(player.party()[0].abilityId() == ability);
        const MapData& map = game->data().map("route_1");
        player.setLocation(Location{"route_1", findGrass(map, game->data()), {}, {}, {}});
        int found = 0;
        for (int i = 0; i < 4000; ++i)
            if (game->encounters().onStep(player, 12)) ++found;
        std::filesystem::remove_all(dir);
        return found;
    };
    const int stench = rateOf("stench");
    const int illuminate = rateOf("illuminate");
    CHECK(stench > 0);
    CHECK(illuminate > stench * 2);
}

TEST_CASE("a rod catches fish when facing water", "[modifiers]") {
    Fixture f;
    Direction facing = Direction::Down;
    const Position stand = findShore(f.game->data().map("route_1"), f.game->data(), facing);
    f.player.setLocation(Location{"route_1", stand, {}, {}, {}});
    f.player.setFacing(facing);

    CHECK_FALSE(f.game->encounters().canFish(f.player, "old_rod"));
    CHECK_THROWS_AS(f.game->encounters().fish(f.player, "old_rod", 12), WorldError);
    f.player.bag().add("old_rod");
    REQUIRE(f.game->encounters().canFish(f.player, "old_rod"));

    int caught = 0;
    int bites = 0;
    for (int i = 0; i < 300; ++i)
        if (auto fish = f.game->encounters().fish(f.player, "old_rod", 12)) {
            ++bites;
            if (fish->species().id == "magikarp") ++caught;
        }
    CHECK(bites > 0);
    CHECK(bites < 300);
    CHECK(caught == bites);

    f.player.setFacing(facing == Direction::Up ? Direction::Down : Direction::Up);
    f.player.setLocation(Location{"route_1", findGrass(f.game->data().map("route_1"), f.game->data()), {}, {}, {}});
    CHECK_FALSE(f.game->encounters().canFish(f.player, "old_rod"));
    CHECK_FALSE(f.game->encounters().canFish(f.player, "potion"));
}

TEST_CASE("fishing reads the hour from the game state", "[modifiers]") {
    Fixture f;
    Direction facing = Direction::Down;
    const Position stand = findShore(f.game->data().map("route_1"), f.game->data(), facing);
    GameState state = f.game->newGame("player", "Red");
    state.player().bag().add("old_rod");
    state.player().setLocation(Location{"route_1", stand, {}, {}, {}});
    state.player().setFacing(facing);
    int bites = 0;
    for (int i = 0; i < 200; ++i)
        if (f.game->encounters().fish(state, "old_rod")) ++bites;
    CHECK(bites > 0);
}

TEST_CASE("rod repel and rate data are validated", "[modifiers]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string rod = mem.files["items/old_rod.json"];
    mem.files["items/old_rod.json"] = replaceOnce(rod, "\"biteChance\": 60", "\"biteChance\": 0");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("biteChance"));
    mem.files["items/old_rod.json"] = replaceOnce(rod, "\"encounter\": \"fishing_old\"", "\"encounter\": \"\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("encounter kind"));
    mem.files["items/old_rod.json"] = rod;

    const std::string repel = mem.files["items/repel.json"];
    mem.files["items/repel.json"] = replaceOnce(repel, "\"steps\": 100", "\"steps\": 0");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("repel steps"));
    mem.files["items/repel.json"] = repel;

    const std::string stench = mem.files["abilities/stench.json"];
    mem.files["abilities/stench.json"] = replaceOnce(stench, "\"percent\": 50", "\"percent\": 5000");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("encounterRate"));
    mem.files["abilities/stench.json"] = stench;

    mem.files["items/old_rod.json"] = replaceOnce(rod, "\"fishing_old\"", "\"fishing_deep\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("fishing_old"));
}
