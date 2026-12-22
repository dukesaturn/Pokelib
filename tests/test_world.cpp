#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include "MemoryResourceProvider.hpp"
#include "Components.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

std::unique_ptr<IDataRepository> load(const core::IResourceProvider& res) {
    return createDataRepository(*core::createJsonService(), res);
}

bool walk(IGameContext& game, Player& player, Direction direction, int steps) {
    bool all = true;
    for (int i = 0; i < steps; ++i) all = game.world().move(player, direction).allowed() && all;
    return all;
}

std::string replaceOnce(std::string text, const std::string& from, const std::string& to) {
    const auto pos = text.find(from);
    REQUIRE(pos != std::string::npos);
    text.replace(pos, from.size(), to);
    return text;
}

}

TEST_CASE("the shipped world data loads", "[world]") {
    auto game = createGameContext();
    const auto& data = game->data();
    CHECK(data.worldConfig().startMap == "dawnbrook");
    CHECK(data.worldConfig().startPosition == Position{16, 12});
    CHECK(data.worldConfig().tiles.size() == 9);
    CHECK(data.allMaps().size() == 21);
    CHECK(data.allBuildings().size() == 16);
    CHECK(data.building("professor_lab").kind == "laboratory");

    const MapData& map = data.map("dawnbrook");
    CHECK(map.width == 32);
    CHECK(map.height == 24);
    CHECK(map.tiles.size() == 32 * 24);
    CHECK(map.tileIdAt({0, 0}) == "tree");
    CHECK(map.tileIdAt({14, 15}) == "bush");
    CHECK(map.buildings.size() == 3);
    CHECK(map.buildingWithDoorAt({26, 9}));
    CHECK(map.buildingCovering({22, 3}));
    CHECK_FALSE(map.buildingCovering({16, 12}));
    CHECK(map.exitAt({31, 12}));
    CHECK_THROWS_AS(map.tileIdAt({99, 0}), std::out_of_range);
    CHECK(!data.findMap("nowhere"));
    CHECK_THROWS_AS(data.building("nowhere"), DataError);
}

TEST_CASE("tile kinds have ids", "[world]") {
    for (TileKind kind : {TileKind::Walkable, TileKind::Blocked, TileKind::Water, TileKind::Air, TileKind::Breakable})
        CHECK(tileKindFromId(tileKindId(kind)) == kind);
    CHECK_FALSE(tileKindFromId("lava"));
}

TEST_CASE("a new player starts at the start position", "[world]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    CHECK(player.location().mapId == "dawnbrook");
    CHECK(player.location().position == Position{16, 12});
    CHECK_FALSE(player.location().inBuilding());
    CHECK(game->world().currentMap(player).id == "dawnbrook");
    CHECK_FALSE(game->world().currentBuilding(player));
    CHECK(game->world().tileAt(player, {16, 12}).id == "ground");
}

TEST_CASE("the player walks on the grid", "[world]") {
    auto game = createGameContext();
    IWorldService& world = game->world();
    Player player = game->trainerFactory().createPlayer("player", "Red");

    CHECK(world.move(player, Direction::Right).outcome == MoveOutcome::Moved);
    CHECK(player.location().position == Position{17, 12});
    CHECK(world.move(player, Direction::Left).outcome == MoveOutcome::Moved);
    CHECK(world.check(player, Direction::Up).outcome == MoveOutcome::Moved);
    CHECK(player.location().position == Position{16, 12});
}

TEST_CASE("blocked tiles and the map edge stop the player", "[world]") {
    auto game = createGameContext();
    IWorldService& world = game->world();
    Player player = game->trainerFactory().createPlayer("player", "Red");

    player.setLocation(Location{"dawnbrook", {1, 1}, {}});
    CHECK(world.move(player, Direction::Up).outcome == MoveOutcome::Blocked);
    player.setLocation(Location{"dawnbrook", {2, 12}, {}});
    CHECK(world.move(player, Direction::Left).outcome == MoveOutcome::Moved);
    player.setLocation(Location{"dawnbrook", {0, 0}, {}});
    CHECK(world.move(player, Direction::Left).outcome == MoveOutcome::Blocked);
    CHECK(player.location().position == Position{0, 0});
}

TEST_CASE("water and chasms need a field move", "[world]") {
    auto game = createGameContext();
    IWorldService& world = game->world();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.setLocation(Location{"dawnbrook", {22, 15}, {}});

    MoveCheck check = world.check(player, Direction::Down);
    CHECK(check.outcome == MoveOutcome::NeedsMove);
    CHECK(check.requiredMove == "surf");
    CHECK(world.move(player, Direction::Down).outcome == MoveOutcome::NeedsMove);
    CHECK(player.location().position == Position{22, 15});

    Pokemon swimmer = game->pokemonFactory().create("squirtle", 10);
    REQUIRE(swimmer.learnMove("surf"));
    player.receivePokemon(std::move(swimmer));
    CHECK(world.move(player, Direction::Down).outcome == MoveOutcome::Moved);

    player.setLocation(Location{"route_1", {30, 10}, {}});
    CHECK(world.check(player, Direction::Down).requiredMove == "fly");
}

TEST_CASE("a fainted Pokemon does not provide a field move", "[world]") {
    auto game = createGameContext();
    IWorldService& world = game->world();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    Pokemon swimmer = game->pokemonFactory().create("squirtle", 10);
    REQUIRE(swimmer.learnMove("surf"));
    swimmer.takeDamage(swimmer.maxHp());
    player.receivePokemon(std::move(swimmer));
    player.setLocation(Location{"dawnbrook", {22, 15}, {}});
    CHECK(world.check(player, Direction::Down).outcome == MoveOutcome::NeedsMove);
}

TEST_CASE("breakable tiles are destroyed with the right move", "[world]") {
    auto game = createGameContext();
    IWorldService& world = game->world();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.setLocation(Location{"dawnbrook", {14, 14}, {}});

    CHECK(world.check(player, Direction::Down).outcome == MoveOutcome::Blocked);
    CHECK_FALSE(world.canDestroy(player, Direction::Down));
    CHECK_THROWS_AS(world.destroy(player, Direction::Down), WorldError);

    Pokemon cutter = game->pokemonFactory().create("charmander", 10);
    REQUIRE(cutter.learnMove("cut"));
    player.receivePokemon(std::move(cutter));
    CHECK_FALSE(world.canDestroy(player, Direction::Up));
    REQUIRE(world.canDestroy(player, Direction::Down));
    world.destroy(player, Direction::Down);

    CHECK(world.tileAt(player, {14, 15}).id == "ground");
    CHECK(game->data().map("dawnbrook").tileIdAt({14, 15}) == "bush");
    CHECK(world.move(player, Direction::Down).outcome == MoveOutcome::Moved);
    CHECK(player.tileChanges().size() == 1);
}

TEST_CASE("exits warp the player to another map", "[world]") {
    auto game = createGameContext();
    IWorldService& world = game->world();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.setLocation(Location{"dawnbrook", {30, 12}, {}});

    CHECK(world.move(player, Direction::Right).outcome == MoveOutcome::Warped);
    CHECK(player.location().mapId == "route_1");
    CHECK(player.location().position == Position{1, 8});
    CHECK(world.move(player, Direction::Left).outcome == MoveOutcome::Warped);
    CHECK(player.location().mapId == "dawnbrook");
    CHECK(player.location().position == Position{30, 12});
}

TEST_CASE("the player enters and leaves buildings through their door", "[world]") {
    auto game = createGameContext();
    IWorldService& world = game->world();
    Player player = game->trainerFactory().createPlayer("player", "Red");

    CHECK_FALSE(world.canEnter(player));
    CHECK_THROWS_AS(world.enter(player), WorldError);
    CHECK_FALSE(world.canLeave(player));
    CHECK_THROWS_AS(world.leave(player), WorldError);

    CHECK(world.check(player, Direction::Up).outcome == MoveOutcome::Moved);
    CHECK(walk(*game, player, Direction::Right, 4));
    player.setLocation(Location{"dawnbrook", {26, 10}, {}});
    CHECK(world.move(player, Direction::Up).outcome == MoveOutcome::Moved);
    CHECK(player.location().position == Position{26, 9});
    REQUIRE(world.canEnter(player));
    world.enter(player);
    REQUIRE(world.currentBuilding(player));
    CHECK(world.currentBuilding(player)->get().id == "professor_lab");
    CHECK(world.currentBuilding(player)->get().kind == "laboratory");
    CHECK_FALSE(world.canEnter(player));
    CHECK_THROWS_AS(world.enter(player), WorldError);

    world.leave(player);
    CHECK_FALSE(player.location().inBuilding());
    CHECK(player.location().mapId == "dawnbrook");
    CHECK(player.location().position == Position{26, 9});
    CHECK(world.move(player, Direction::Down).outcome == MoveOutcome::Moved);
}

TEST_CASE("a building with an interior is a map to walk in", "[world]") {
    auto game = createGameContext();
    IWorldService& world = game->world();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.setLocation(Location{"dawnbrook", {26, 9}, {}});
    world.enter(player);

    CHECK(player.location().mapId == "professor_lab_inside");
    CHECK(player.location().position == Position{8, 10});
    CHECK(player.location().buildingId == "professor_lab");
    CHECK(world.currentMap(player).width == 16);
    CHECK(world.currentBuilding(player)->get().id == "professor_lab");
    CHECK(world.tileAt(player, {8, 10}).id == "floor");

    CHECK(world.canLeave(player));
    CHECK(world.move(player, Direction::Up).outcome == MoveOutcome::Moved);
    CHECK_FALSE(world.canLeave(player));
    CHECK_THROWS_AS(world.leave(player), WorldError);
    CHECK_FALSE(world.canEnter(player));
    CHECK(world.move(player, Direction::Left).outcome == MoveOutcome::Moved);
    player.setLocation(Location{"professor_lab_inside", {1, 1}, "professor_lab", "dawnbrook", {26, 9}});
    CHECK(world.move(player, Direction::Up).outcome == MoveOutcome::Blocked);
    CHECK(world.move(player, Direction::Left).outcome == MoveOutcome::Blocked);

    player.setLocation(Location{"professor_lab_inside", {8, 10}, "professor_lab", "dawnbrook", {26, 9}});
    world.leave(player);
    CHECK(player.location() == Location{"dawnbrook", {26, 9}, {}, {}, {}});
}

TEST_CASE("a building without an interior keeps the player at its door", "[world]") {
    auto game = createGameContext();
    IWorldService& world = game->world();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.setLocation(Location{"marlow", {28, 10}, {}});
    CHECK_FALSE(world.canEnter(player));
    CHECK_THROWS_AS(world.enter(player), WorldError);
    game->story().set(player, "beat_flint");
    REQUIRE(world.canEnter(player));
    world.enter(player);
    CHECK(player.location().mapId == "marlow");
    CHECK(player.location().buildingId == "marlow_hall");
    CHECK(world.move(player, Direction::Down).outcome == MoveOutcome::Blocked);
    CHECK_FALSE(world.canDestroy(player, Direction::Down));
    world.leave(player);
    CHECK(player.location() == Location{"marlow", {28, 10}, {}, {}, {}});
}

TEST_CASE("a building walls off its footprint except the door", "[world]") {
    auto game = createGameContext();
    IWorldService& world = game->world();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.setLocation(Location{"dawnbrook", {25, 10}, {}});
    CHECK(world.move(player, Direction::Up).outcome == MoveOutcome::Blocked);
    CHECK(world.move(player, Direction::Right).outcome == MoveOutcome::Moved);
}

TEST_CASE("world data is validated", "[world]") {
    auto mem = MemoryResourceProvider::fromEmbedded();

    SECTION("an exit to an unknown map") {
        mem.files["maps/route_1.json"] = replaceOnce(mem.files["maps/route_1.json"], "\"marlow\"", "\"atlantis\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("exit to unknown map 'atlantis'"));
    }
    SECTION("an exit to a tile that cannot be walked") {
        mem.files["maps/route_1.json"] = replaceOnce(mem.files["maps/route_1.json"], "\"toX\": 30", "\"toX\": 0");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("cannot be walked"));
    }
    SECTION("an exit outside the map") {
        mem.files["maps/route_1.json"] = replaceOnce(mem.files["maps/route_1.json"], "\"x\": 47", "\"x\": 99");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("exit outside map 'route_1'"));
    }
    SECTION("a row of the wrong length") {
        mem.files["maps/marlow.json"] = replaceOnce(mem.files["maps/marlow.json"], "\"T..", "\"T.....");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("tiles, expected 40"));
    }
    SECTION("a wrong number of rows") {
        mem.files["maps/marlow.json"] = replaceOnce(mem.files["maps/marlow.json"], "\"height\": 30", "\"height\": 31");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("has 30 rows, expected 31"));
    }
    SECTION("an unknown tile symbol") {
        mem.files["maps/marlow.json"] = replaceOnce(mem.files["maps/marlow.json"], "\"T..", "\"T?.");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown tile symbol '?'"));
    }
    SECTION("a map listing an unknown building") {
        mem.files["maps/marlow.json"] = replaceOnce(mem.files["maps/marlow.json"], "marlow_hall", "ghost_house");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown building 'ghost_house'"));
    }
    SECTION("a building that does not fit") {
        mem.files["maps/marlow.json"] = replaceOnce(mem.files["maps/marlow.json"], "\"x\": 22", "\"x\": 36");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("does not fit in map 'marlow'"));
    }
    SECTION("two overlapping buildings") {
        mem.files["maps/marlow.json"] = replaceOnce(mem.files["maps/marlow.json"], "\"x\": 22", "\"x\": 10");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("overlaps 'marlow_museum'"));
    }
    SECTION("a door outside the footprint") {
        mem.files["buildings/marlow_hall.json"] = replaceOnce(mem.files["buildings/marlow_hall.json"], "\"x\": 6", "\"x\": 99");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("outside its footprint"));
    }
    SECTION("a building with an unknown kind") {
        mem.files["buildings/marlow_hall.json"] = replaceOnce(mem.files["buildings/marlow_hall.json"], "\"hall\"", "\"castle\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown building kind 'castle'"));
    }
    SECTION("an unknown start map") {
        mem.files["config/world.json"] = replaceOnce(mem.files["config/world.json"], "\"dawnbrook\"", "\"atlantis\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("startMap 'atlantis'"));
    }
    SECTION("a start position on a tree") {
        mem.files["config/world.json"] = replaceOnce(mem.files["config/world.json"], "\"startX\": 16", "\"startX\": 0");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("start position"));
    }
    SECTION("a building with an unknown interior map") {
        mem.files["buildings/professor_lab.json"] =
            replaceOnce(mem.files["buildings/professor_lab.json"], "professor_lab_inside", "nowhere_inside");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown interior map 'nowhere_inside'"));
    }
    SECTION("an interior entrance on a wall") {
        mem.files["buildings/professor_lab.json"] =
            replaceOnce(mem.files["buildings/professor_lab.json"], "\"x\": 8", "\"x\": 0");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("entrance of the interior of building 'professor_lab' cannot be walked"));
    }
    SECTION("an interior map that contains buildings") {
        mem.files["maps/professor_lab_inside.json"] = replaceOnce(
            mem.files["maps/professor_lab_inside.json"], "\"rows\"",
            "\"buildings\": [ { \"building\": \"player_house\", \"x\": 3, \"y\": 1 } ], \"rows\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("must not contain buildings"));
    }
    SECTION("a duplicate map") {
        mem.files["maps/copy.json"] = mem.files["maps/route_1.json"];
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("duplicate map 'route_1'"));
    }
    SECTION("an unknown tile kind") {
        mem.files["config/world.json"] = replaceOnce(mem.files["config/world.json"], "\"kind\": \"air\"", "\"kind\": \"lava\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown tile kind 'lava'"));
    }
    SECTION("two tiles sharing a symbol") {
        mem.files["config/world.json"] = replaceOnce(mem.files["config/world.json"], "\"symbol\": \",\"", "\"symbol\": \".\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("share the symbol"));
    }
    SECTION("a tile requiring an unknown move") {
        mem.files["config/world.json"] = replaceOnce(mem.files["config/world.json"], "\"requiresMove\": \"surf\"", "\"requiresMove\": \"splash_zzz\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown move 'splash_zzz'"));
    }
    SECTION("a breakable tile that becomes something blocked") {
        mem.files["config/world.json"] = replaceOnce(mem.files["config/world.json"], "\"becomes\": \"ground\"", "\"becomes\": \"tree\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("must become a walkable tile"));
    }
}

TEST_CASE("the location and destroyed tiles survive a save and load", "[world][save]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    Pokemon cutter = game->pokemonFactory().create("charmander", 10);
    REQUIRE(cutter.learnMove("cut"));
    player.receivePokemon(std::move(cutter));
    player.setLocation(Location{"dawnbrook", {14, 14}, {}});
    game->world().destroy(player, Direction::Down);
    player.setLocation(Location{"dawnbrook", {26, 9}, {}});
    game->world().enter(player);
    game->world().move(player, Direction::Up);

    Player loaded = game->saveService().deserialize(game->saveService().serialize(player));
    CHECK(loaded.location() == player.location());
    CHECK(loaded.location().buildingId == "professor_lab");
    CHECK(loaded.location().mapId == "professor_lab_inside");
    CHECK(loaded.tileChanges() == player.tileChanges());
    CHECK(loaded.tileChanges().size() == 1);
}

TEST_CASE("a save with a bad location is rejected", "[world][save]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    const std::string text = game->saveService().serialize(player);

    CHECK_THROWS_WITH(game->saveService().deserialize(replaceOnce(text, "\"map\": \"dawnbrook\"", "\"map\": \"atlantis\"")),
                      ContainsSubstring("unknown map 'atlantis'"));
    CHECK_THROWS_WITH(game->saveService().deserialize(replaceOnce(text, "\"x\": 16", "\"x\": 600")),
                      ContainsSubstring("position outside map"));
    CHECK_THROWS_WITH(game->saveService().deserialize(replaceOnce(text, "\"building\": \"\"", "\"building\": \"marlow_museum\"")),
                      ContainsSubstring("interior on another map"));
}

TEST_CASE("a save inside a building must match the building", "[world][save]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.setLocation(Location{"dawnbrook", {26, 9}, {}});
    game->world().enter(player);
    const std::string text = game->saveService().serialize(player);

    CHECK_NOTHROW(game->saveService().deserialize(text));
    CHECK_THROWS_WITH(game->saveService().deserialize(replaceOnce(text, "\"returnX\": 26", "\"returnX\": 25")),
                      ContainsSubstring("has no door"));
    CHECK_THROWS_WITH(game->saveService().deserialize(replaceOnce(text, "\"returnMap\": \"dawnbrook\"", "\"returnMap\": \"atlantis\"")),
                      ContainsSubstring("unknown return map"));
}

TEST_CASE("a save with an invalid tile change is rejected", "[world][save]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.changeTile(TileChange{"dawnbrook", {0, 0}, "ground"});
    CHECK_THROWS_WITH(game->saveService().deserialize(game->saveService().serialize(player)),
                      ContainsSubstring("invalid tile change"));
}

TEST_CASE("a version 2 save loads at the start position", "[world][save]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    std::string text = game->saveService().serialize(player);
    text = replaceOnce(text, "\"version\": 5", "\"version\": 2");
    text = replaceOnce(text, "\"map\": \"dawnbrook\"", "\"map\": \"atlantis\"");

    Player loaded = game->saveService().deserialize(text);
    CHECK(loaded.location().mapId == "dawnbrook");
    CHECK(loaded.location().position == Position{16, 12});
    CHECK_FALSE(loaded.location().inBuilding());
    CHECK(loaded.tileChanges().empty());
}

TEST_CASE("a building facade is checked against its footprint and tiles", "[world]") {
    auto game = createGameContext();
    const auto center = game->data().findBuilding("marlow_center");
    REQUIRE(center);
    CHECK(center->get().facade.size() == 7);
    auto mem = MemoryResourceProvider::fromEmbedded();
    SECTION("a missing row") {
        mem.files["buildings/marlow_center.json"] =
            replaceOnce(mem.files["buildings/marlow_center.json"], "\"WWWWWWWWWW\",\n    \"WWWWWWWWWW\",", "\"WWWWWWWWWW\",");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("facade of building 'marlow_center' must have 7 rows"));
    }
    SECTION("an unknown tile") {
        mem.files["buildings/marlow_center.json"] =
            replaceOnce(mem.files["buildings/marlow_center.json"], "\"WWWWW_WWWW\"", "\"WWWWW?WWWW\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown tile symbol '?'"));
    }
}
