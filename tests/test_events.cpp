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

constexpr const char* kEvents = R"("events": [
    { "event": "starter", "x": 17, "y": 12, "trigger": "step" },
    { "event": "sign", "x": 16, "y": 10, "trigger": "interact", "once": false, "requires": ["has_starter"] }
  ],
  "exits": [)";

class GiveStarter final : public IGameEvent {
public:
    std::string id() const override { return "starter"; }

    void run(EventContext& context) override {
        context.player.receivePokemon(context.game.pokemonFactory().create("charmander", 5));
        context.game.story().set(context.player, "has_starter");
    }
};

class ReadSign final : public IGameEvent {
public:
    explicit ReadSign(int& reads) : reads_(reads) {}

    std::string id() const override { return "sign"; }
    void run(EventContext&) override { ++reads_; }

private:
    int& reads_;
};

struct World {
    std::filesystem::path dir = std::filesystem::temp_directory_path() / "pokelib_events_test";
    std::unique_ptr<IGameContext> game;

    World() {
        auto mem = MemoryResourceProvider::fromEmbedded();
        std::filesystem::remove_all(dir);
        std::filesystem::create_directories(dir / "maps");
        std::ofstream(dir / "maps" / "dawnbrook.json")
            << replaceOnce(mem.files["maps/dawnbrook.json"], "\"exits\": [", kEvents);
        GameOptions options;
        options.dataOverrideDirectory = dir;
        options.randomSeed = 1;
        game = createGameContext(options);
    }

    ~World() { std::filesystem::remove_all(dir); }
};

}

TEST_CASE("the library ships no events", "[event]") {
    auto game = createGameContext();
    for (const auto& map : game->data().allMaps())
        if (map.id != "league_inside") CHECK(map.events.empty());
    CHECK(game->events().missing().empty());
    CHECK_FALSE(game->events().has("starter"));
}

TEST_CASE("events are written by the game and added by id", "[event]") {
    World world;
    IEventService& events = world.game->events();

    CHECK(events.missing() == std::vector<std::string>{"sign", "starter"});
    events.add(std::make_unique<GiveStarter>());
    CHECK(events.has("starter"));
    CHECK(events.missing() == std::vector<std::string>{"sign"});
    int reads = 0;
    events.add(std::make_unique<ReadSign>(reads));
    CHECK(events.missing().empty());

    CHECK_THROWS_AS(events.add(std::make_unique<GiveStarter>()), WorldError);
    CHECK_THROWS_AS(events.add(nullptr), WorldError);
}

TEST_CASE("a step event runs once when the player reaches its tile", "[event]") {
    World world;
    IGameContext& game = *world.game;
    game.events().add(std::make_unique<GiveStarter>());
    Player player = game.trainerFactory().createPlayer("player", "Red");

    CHECK_FALSE(game.events().onStep(player));
    REQUIRE(game.world().move(player, Direction::Right).allowed());
    REQUIRE(game.events().onStep(player));
    CHECK(*game.events().onStep(player) == "starter");

    CHECK_FALSE(game.events().hasRun(player, "starter"));
    game.events().run(player, "starter");
    CHECK(game.events().hasRun(player, "starter"));
    CHECK(player.party().size() == 1);
    CHECK(player.party()[0].species().id == "charmander");
    CHECK(player.hasFlag("has_starter"));
    CHECK(player.hasFlag("event:starter"));
    CHECK_FALSE(game.events().onStep(player));
}

TEST_CASE("an interact event blocks its tile and waits for its requirements", "[event]") {
    World world;
    IGameContext& game = *world.game;
    int reads = 0;
    game.events().add(std::make_unique<GiveStarter>());
    game.events().add(std::make_unique<ReadSign>(reads));
    Player player = game.trainerFactory().createPlayer("player", "Red");
    REQUIRE(game.world().move(player, Direction::Up).allowed());
    REQUIRE(player.location().position == Position{16, 11});

    CHECK(game.world().check(player, Direction::Up).outcome == MoveOutcome::Blocked);
    CHECK_FALSE(game.events().onInteract(player, Direction::Up));
    game.story().set(player, "has_starter");
    REQUIRE(game.events().onInteract(player, Direction::Up));
    CHECK(*game.events().onInteract(player, Direction::Up) == "sign");
    CHECK_FALSE(game.events().onInteract(player, Direction::Down));
    CHECK_FALSE(game.events().onInteract(player, Direction::Left));

    game.events().run(player, "sign");
    game.events().run(player, "sign");
    CHECK(reads == 2);
    CHECK(game.events().onInteract(player, Direction::Up) == "sign");
    CHECK(game.world().move(player, Direction::Up).outcome == MoveOutcome::Blocked);
}

TEST_CASE("running an event that was not added fails", "[event]") {
    World world;
    Player player = world.game->trainerFactory().createPlayer("player", "Red");
    CHECK_THROWS_AS(world.game->events().run(player, "starter"), WorldError);
    CHECK_FALSE(player.hasFlag("event:starter"));
}

TEST_CASE("events can gate the story and survive a save", "[event]") {
    World world;
    IGameContext& game = *world.game;
    game.events().add(std::make_unique<GiveStarter>());
    Player player = game.trainerFactory().createPlayer("player", "Red");
    CHECK_FALSE(game.story().satisfied(player, {"event:starter"}));
    game.events().run(player, "starter");
    CHECK(game.story().satisfied(player, {"event:starter"}));

    Player loaded = game.saveService().deserialize(game.saveService().serialize(player));
    CHECK(game.events().hasRun(loaded, "starter"));
    CHECK(game.data().isKnownFlag("event:anything"));
    CHECK_FALSE(game.data().isKnownFlag("event:"));
}

TEST_CASE("event placements are validated", "[event]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    auto load = [&] { return createDataRepository(*core::createJsonService(), mem); };
    auto withEvent = [&](const std::string& map, const std::string& event) {
        mem.files["maps/" + map + ".json"] = replaceOnce(mem.files["maps/" + map + ".json"], "\"exits\": [",
                                                       "\"events\": [ " + event + " ],\n  \"exits\": [");
    };

    SECTION("a valid placement") {
        withEvent("dawnbrook", R"({ "event": "x", "x": 17, "y": 12, "trigger": "step" })");
        auto data = load();
        REQUIRE(data->map("dawnbrook").events.size() == 1);
        CHECK(data->map("dawnbrook").events[0].once);
        CHECK(data->map("dawnbrook").events[0].trigger == EventTrigger::Step);
    }
    SECTION("an unknown trigger") {
        withEvent("dawnbrook", R"({ "event": "x", "x": 17, "y": 12, "trigger": "shout" })");
        CHECK_THROWS_WITH(load(), ContainsSubstring("unknown event trigger 'shout'"));
    }
    SECTION("outside the map") {
        withEvent("dawnbrook", R"({ "event": "x", "x": 99, "y": 12, "trigger": "step" })");
        CHECK_THROWS_WITH(load(), ContainsSubstring("event 'x' cannot be placed"));
    }
    SECTION("inside a building") {
        withEvent("dawnbrook", R"({ "event": "x", "x": 4, "y": 4, "trigger": "step" })");
        CHECK_THROWS_WITH(load(), ContainsSubstring("event 'x' cannot be placed"));
    }
    SECTION("on a trainer") {
        withEvent("route_1", R"({ "event": "x", "x": 20, "y": 6, "trigger": "step" })");
        CHECK_THROWS_WITH(load(), ContainsSubstring("event 'x' cannot be placed"));
    }
    SECTION("on a tree") {
        withEvent("dawnbrook", R"({ "event": "x", "x": 0, "y": 0, "trigger": "step" })");
        CHECK_THROWS_WITH(load(), ContainsSubstring("event 'x' is on a tile that cannot be walked"));
    }
    SECTION("two events on one tile") {
        withEvent("dawnbrook", R"({ "event": "x", "x": 17, "y": 12, "trigger": "step" },
                                  { "event": "y", "x": 17, "y": 12, "trigger": "step" })");
        CHECK_THROWS_WITH(load(), ContainsSubstring("event 'y' cannot be placed"));
    }
    SECTION("an empty id") {
        withEvent("dawnbrook", R"({ "event": "", "x": 17, "y": 12, "trigger": "step" })");
        CHECK_THROWS_WITH(load(), ContainsSubstring("event id must not be empty"));
    }
    SECTION("a requirement with an unknown flag") {
        withEvent("dawnbrook", R"({ "event": "x", "x": 17, "y": 12, "trigger": "step", "requires": ["ghost"] })");
        CHECK_THROWS_WITH(load(), ContainsSubstring("unknown flag 'ghost'"));
    }
}
