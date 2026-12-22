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

struct Walk {
    std::unique_ptr<IGameContext> game;
    GameState state;

    explicit Walk(std::unique_ptr<IGameContext> context)
        : game(std::move(context)), state(game->newGame("player", "Red")) {}

    Walk() : Walk(createGameContext()) {}

    void stand(const std::string& map, Position at, Direction facing = Direction::Down) {
        state.player().setLocation(Location{map, at, {}, {}, {}});
        state.player().setFacing(facing);
    }

    StepResult step(Direction direction) { return game->exploration().step(state, direction); }
};

std::unique_ptr<IGameContext> contextWith(const std::string& name, const std::map<std::string, std::string>& files) {
    const auto dir = std::filesystem::temp_directory_path() / ("pokelib_explore_" + name);
    std::filesystem::remove_all(dir);
    for (const auto& [path, content] : files) {
        std::filesystem::create_directories((dir / path).parent_path());
        std::ofstream(dir / path) << content;
    }
    GameOptions options;
    options.dataOverrideDirectory = dir;
    options.randomSeed = 11;
    return createGameContext(options);
}

}

TEST_CASE("a step into a wall is blocked", "[exploration]") {
    Walk w;
    w.stand("route_1", {1, 1});
    const StepResult result = w.step(Direction::Up);
    CHECK(result.outcome == StepOutcome::Blocked);
    CHECK_FALSE(result.moved());
    CHECK(w.state.player().facing() == Direction::Up);
    CHECK(w.state.player().location().position == Position{1, 1});
}

TEST_CASE("a step moves the player", "[exploration]") {
    Walk w;
    w.stand("route_1", {10, 7});
    const StepResult result = w.step(Direction::Right);
    CHECK(result.outcome == StepOutcome::Moved);
    CHECK(result.moved());
    CHECK_FALSE(result.event);
    CHECK_FALSE(result.trainerId);
    CHECK_FALSE(result.wildEncounter());
    CHECK(w.state.player().location().position == Position{11, 7});
}

TEST_CASE("walking through a door enters and leaves the building", "[exploration]") {
    Walk w;
    const MapData& map = w.game->data().map("dawnbrook");
    const BuildingPlacement& house = map.buildings[0];
    w.stand("dawnbrook", {house.door.x, house.door.y + 1});

    const StepResult in = w.step(Direction::Up);
    CHECK(in.outcome == StepOutcome::EnteredBuilding);
    CHECK(w.state.player().location().inBuilding());
    CHECK(w.state.player().facing() == Direction::Up);

    const StepResult out = w.step(Direction::Down);
    CHECK(out.outcome == StepOutcome::LeftBuilding);
    CHECK_FALSE(w.state.player().location().inBuilding());
    CHECK(w.state.player().location().mapId == "dawnbrook");
    CHECK(w.state.player().facing() == Direction::Down);
}

TEST_CASE("confirm enters and leaves too", "[exploration]") {
    Walk w;
    const BuildingPlacement& house = w.game->data().map("dawnbrook").buildings[0];
    w.stand("dawnbrook", house.door, Direction::Up);
    CHECK(w.game->exploration().view(w.state.player()).canEnter);
    CHECK(w.game->exploration().confirm(w.state).outcome == ConfirmOutcome::EnteredBuilding);
    CHECK(w.game->exploration().view(w.state.player()).canLeave);
    CHECK(w.game->exploration().confirm(w.state).outcome == ConfirmOutcome::LeftBuilding);
}

TEST_CASE("a spotting trainer is reported instead of a wild encounter", "[exploration]") {
    Walk w;
    w.stand("route_1", {20, 10});
    const StepResult result = w.step(Direction::Up);
    REQUIRE(result.trainerId);
    CHECK(*result.trainerId == "youngster_joey");
    CHECK_FALSE(result.wildEncounter());
}

TEST_CASE("a step event runs and is reported", "[exploration]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    auto game = contextWith(
        "event", {{"maps/dawnbrook.json",
                   replaceOnce(mem.files["maps/dawnbrook.json"], "\"exits\": [",
                               R"("events": [ { "event": "heal_party", "x": 17, "y": 12, "trigger": "step" } ],
  "exits": [)")}});
    Walk w(std::move(game));
    w.stand("dawnbrook", {16, 12});
    const StepResult result = w.step(Direction::Right);
    REQUIRE(result.event);
    CHECK(result.event->id == "heal_party");
    CHECK(result.event->textKey == "event.heal_party");
    CHECK(w.game->events().hasRun(w.state.player(), "heal_party"));
}

TEST_CASE("confirm talks and picks up", "[exploration]") {
    Walk w;
    const MapData& map = w.game->data().map("route_1");
    const TalkerPlacement& hiker = map.talkers[0];
    w.stand("route_1", {hiker.at.x, hiker.at.y + 1}, Direction::Up);
    const ConfirmResult talk = w.game->exploration().confirm(w.state);
    CHECK(talk.outcome == ConfirmOutcome::Talk);
    CHECK(talk.textKey == hiker.textKey);

    const PickupPlacement& pickup = map.pickups[0];
    w.stand("route_1", {pickup.at.x, pickup.at.y + 1}, Direction::Up);
    const ConfirmResult taken = w.game->exploration().confirm(w.state);
    CHECK(taken.outcome == ConfirmOutcome::Pickup);
    CHECK(taken.itemId == pickup.itemId);
    CHECK(w.state.player().bag().count(pickup.itemId) == pickup.quantity);
    CHECK(w.game->exploration().confirm(w.state).outcome == ConfirmOutcome::Nothing);
}

TEST_CASE("the world view lists what is on the map", "[exploration]") {
    Walk w;
    w.stand("route_1", {10, 7}, Direction::Left);
    const WorldView view = w.game->exploration().view(w.state.player());
    const MapData& map = w.game->data().map("route_1");
    CHECK(view.mapId == "route_1");
    CHECK(view.nameKey == map.nameKey);
    CHECK(view.tiles.size() == static_cast<std::size_t>(map.width * map.height));
    CHECK(view.trainers.size() == map.trainers.size());
    CHECK(view.talkers.size() == map.talkers.size());
    REQUIRE(view.pickups.size() == map.pickups.size());
    CHECK(view.player.at == Position{10, 7});
    CHECK(view.player.facing == Direction::Left);
    CHECK_FALSE(view.interior);
    CHECK_FALSE(view.canEnter);
    CHECK_FALSE(view.canHeal);

    w.stand("route_1", {map.pickups[0].at.x, map.pickups[0].at.y + 1}, Direction::Up);
    w.game->exploration().confirm(w.state);
    CHECK(w.game->exploration().view(w.state.player()).pickups.empty());

    const BuildingPlacement& house = w.game->data().map("dawnbrook").buildings[0];
    w.stand("dawnbrook", house.door, Direction::Up);
    const WorldView town = w.game->exploration().view(w.state.player());
    CHECK(town.canEnter);
    CHECK(town.buildings.size() == w.game->data().map("dawnbrook").buildings.size());
    CHECK(town.buildings[0].id == house.buildingId);
}

TEST_CASE("a wild encounter is a group of one by default", "[exploration]") {
    Walk w;
    w.stand("route_1", {10, 7});
    w.step(Direction::Up);
    int seen = 0;
    for (int i = 0; i < 600 && seen == 0; ++i) {
        const StepResult result = w.step(i % 2 == 0 ? Direction::Up : Direction::Down);
        if (!result.wildEncounter()) continue;
        ++seen;
        CHECK(result.wild.size() == 1);
        BattleSetup setup = w.game->exploration().wildBattle(w.state.player(), result.wild);
        CHECK(setup.activePerSide() == std::optional<int>(1));
    }
    CHECK(seen == 1);
}

TEST_CASE("encounter groups are data", "[exploration]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    auto game = contextWith("groups", {{"config/world.json",
                                        replaceOnce(mem.files["config/world.json"], "\"sellPercent\": 50,",
                                                    "\"sellPercent\": 50,\n  \"encounterGroups\": { \"grass\": "
                                                    "[ { \"size\": 3, \"weight\": 1 } ] },")}});
    Walk w(std::move(game));
    w.stand("route_1", {10, 7});
    w.step(Direction::Up);
    int seen = 0;
    for (int i = 0; i < 600 && seen == 0; ++i) {
        const StepResult result = w.step(i % 2 == 0 ? Direction::Up : Direction::Down);
        if (!result.wildEncounter()) continue;
        ++seen;
        CHECK(result.wild.size() == 3);
        BattleSetup setup = w.game->exploration().wildBattle(w.state.player(), result.wild);
        CHECK(setup.activePerSide() == std::optional<int>(3));
    }
    CHECK(seen == 1);
}

TEST_CASE("encounter groups are validated", "[exploration]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const auto fail = [&](const std::string& groups, const std::string& expected) {
        auto bad = mem;
        bad.files["config/world.json"] =
            replaceOnce(mem.files["config/world.json"], "\"sellPercent\": 50,",
                        "\"sellPercent\": 50,\n  \"encounterGroups\": " + groups + ",");
        CHECK_THROWS_WITH(createDataRepository(*core::createJsonService(), bad), ContainsSubstring(expected));
    };
    fail(R"({"lava":[{"size":1,"weight":1}]})", "no tile uses");
    fail(R"({"grass":[]})", "has no options");
    fail(R"({"grass":[{"size":0,"weight":1}]})", "size must be between");
    fail(R"({"grass":[{"size":7,"weight":1}]})", "size must be between");
    fail(R"({"grass":[{"size":1,"weight":0}]})", "weight must be at least 1");
}
