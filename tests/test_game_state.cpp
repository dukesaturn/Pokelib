#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <algorithm>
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

const std::string kDefeatBlock = R"("defeat": {
    "moneyLossPercent": 50,
    "moneyLossMax": 5000,
    "returnTo": "lastCenter"
  })";

std::unique_ptr<IGameContext> contextWithDefeat(const std::string& block, const std::string& name) {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const auto dir = std::filesystem::temp_directory_path() / ("pokelib_state_" + name);
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir / "config");
    std::ofstream(dir / "config" / "world.json") << replaceOnce(mem.files["config/world.json"], kDefeatBlock, block);
    GameOptions options;
    options.dataOverrideDirectory = dir;
    options.randomSeed = 3;
    return createGameContext(options);
}

void healAtMarlow(IGameContext& game, Player& player) {
    player.setLocation(Location{"marlow", {9, 20}, {}, {}, {}});
    game.world().enter(player);
    game.center().heal(player);
}

Player richPlayer(IGameContext& game, int money) {
    Player player = game.trainerFactory().createPlayer("player", "Red");
    player.receivePokemon(game.pokemonFactory().create("pidgey", 10));
    player.addMoney(money);
    return player;
}

}

TEST_CASE("move records the facing even when blocked", "[state]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    CHECK(player.facing() == Direction::Down);
    player.setLocation(Location{"dawnbrook", {0, 0}, {}, {}, {}});
    for (Direction direction : {Direction::Up, Direction::Left}) {
        const auto result = game->world().move(player, direction);
        CHECK_FALSE(result.allowed());
        CHECK(player.facing() == direction);
        CHECK(player.location().position == Position{0, 0});
        CHECK(player.front() == Position{0, 0}.step(direction));
    }
}

TEST_CASE("facing is used when no direction is given", "[state]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.setFacing(Direction::Left);
    CHECK(game->world().check(player).outcome == game->world().check(player, Direction::Left).outcome);
    CHECK(game->world().canDestroy(player) == game->world().canDestroy(player, Direction::Left));
    CHECK(game->events().onInteract(player) == game->events().onInteract(player, Direction::Left));
}

TEST_CASE("healing remembers the last center and the save keeps it", "[state]") {
    auto game = createGameContext();
    Player player = richPlayer(*game, 0);
    CHECK_FALSE(player.lastCenter().has_value());
    healAtMarlow(*game, player);
    REQUIRE(player.lastCenter().has_value());
    CHECK(player.lastCenter()->buildingId == "marlow_center");
    CHECK(*player.lastCenter() == player.location());

    player.setFacing(Direction::Right);
    const Player loaded = game->saveService().deserialize(game->saveService().serialize(player));
    CHECK(loaded.facing() == Direction::Right);
    REQUIRE(loaded.lastCenter().has_value());
    CHECK(*loaded.lastCenter() == *player.lastCenter());
}

TEST_CASE("a save with a last center that cannot heal is rejected", "[state]") {
    auto game = createGameContext();
    Player player = richPlayer(*game, 0);
    healAtMarlow(*game, player);
    std::string text = game->saveService().serialize(player);
    const auto pos = text.find("\"lastCenter\"");
    REQUIRE(pos != std::string::npos);
    const auto building = text.find("marlow_center", pos);
    REQUIRE(building != std::string::npos);
    text.replace(building, std::string("marlow_center").size(), "marlow_museum");
    CHECK_THROWS_AS(game->saveService().deserialize(text), SaveError);
}

TEST_CASE("defeat takes a share of the money and returns to the last center", "[defeat]") {
    auto game = createGameContext();
    Player player = richPlayer(*game, 1000);
    healAtMarlow(*game, player);
    const Location center = player.location();
    player.setLocation(Location{"dawnbrook", {16, 12}, {}, {}, {}});
    player.partyMember(0).takeDamage(5);

    const DefeatResult result = game->defeat().handleDefeat(player);
    CHECK(result.moneyLost == 500);
    CHECK(player.money() == 500);
    CHECK(result.atLastCenter);
    CHECK(player.location() == center);
    CHECK(player.partyMember(0).hp() == player.partyMember(0).maxHp());
}

TEST_CASE("defeat caps the money lost and falls back to the start", "[defeat]") {
    auto game = createGameContext();
    Player player = richPlayer(*game, 100000);
    player.setLocation(Location{"marlow", {9, 20}, {}, {}, {}});
    const DefeatResult result = game->defeat().handleDefeat(player);
    CHECK(result.moneyLost == 5000);
    CHECK_FALSE(result.atLastCenter);
    CHECK(player.location().mapId == game->data().worldConfig().startMap);
    CHECK(player.location().position == game->data().worldConfig().startPosition);
}

TEST_CASE("defeat is only resolved for a lost battle", "[defeat]") {
    auto game = createGameContext();
    Player player = richPlayer(*game, 100);
    for (BattleOutcome outcome : {BattleOutcome::Won, BattleOutcome::Caught, BattleOutcome::Escaped, BattleOutcome::None}) {
        CHECK_FALSE(game->defeat().resolve(player, outcome).has_value());
        CHECK(player.money() == 100);
    }
    REQUIRE(game->defeat().resolve(player, BattleOutcome::Lost).has_value());
    CHECK(player.money() == 50);
}

TEST_CASE("the return place of a defeat is set in the data", "[defeat]") {
    SECTION("start") {
        auto game = contextWithDefeat(replaceOnce(kDefeatBlock, "lastCenter", "start"), "start");
        Player player = richPlayer(*game, 10);
        healAtMarlow(*game, player);
        const DefeatResult result = game->defeat().handleDefeat(player);
        CHECK_FALSE(result.atLastCenter);
        CHECK(player.location().mapId == game->data().worldConfig().startMap);
    }
    SECTION("a building") {
        auto game = contextWithDefeat(replaceOnce(kDefeatBlock, "\"returnTo\": \"lastCenter\"",
                                                  "\"returnTo\": \"building\", \"building\": \"marlow_hall\""),
                                      "building");
        Player player = richPlayer(*game, 10);
        game->defeat().handleDefeat(player);
        CHECK(player.location().buildingId == "marlow_hall");
        CHECK(game->world().currentBuilding(player).has_value());
        CHECK(game->world().canLeave(player));
        game->world().leave(player);
        CHECK(player.location().buildingId.empty());
    }
    SECTION("the loss can be turned off") {
        auto game = contextWithDefeat(replaceOnce(kDefeatBlock, "\"moneyLossPercent\": 50", "\"moneyLossPercent\": 0"),
                                      "nolosses");
        Player player = richPlayer(*game, 400);
        game->defeat().handleDefeat(player);
        CHECK(player.money() == 400);
    }
}

TEST_CASE("the defeat rule is validated", "[defeat]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string original = mem.files["config/world.json"];
    auto attempt = [&](const std::string& from, const std::string& to) {
        mem.files["config/world.json"] = replaceOnce(original, from, to);
        return load(mem);
    };
    CHECK_THROWS_WITH(attempt("\"moneyLossPercent\": 50", "\"moneyLossPercent\": 101"), ContainsSubstring("moneyLossPercent"));
    CHECK_THROWS_WITH(attempt("\"moneyLossMax\": 5000", "\"moneyLossMax\": -1"), ContainsSubstring("moneyLossMax"));
    CHECK_THROWS_WITH(attempt("\"returnTo\": \"lastCenter\"", "\"returnTo\": \"moon\""), ContainsSubstring("returnTo"));
    CHECK_THROWS_WITH(attempt("\"returnTo\": \"lastCenter\"", "\"returnTo\": \"building\""), ContainsSubstring("needs a building"));
    CHECK_THROWS_WITH(attempt("\"returnTo\": \"lastCenter\"", "\"returnTo\": \"building\", \"building\": \"nowhere\""),
                      ContainsSubstring("not a known building"));
}

TEST_CASE("a new game starts at the configured hour", "[clock]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    CHECK(game->clock().hour(state) == 8);
    CHECK(game->clock().minute(state) == 0);
    CHECK(game->clock().day(state) == 0);
    CHECK(state.playTimeSeconds() == 0);
    CHECK(game->clock().period(state).id == game->timeOfDay().periodAt(8).id);
}

TEST_CASE("the clock advances with real time and can be skipped or set", "[clock]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    game->clock().advance(state, 60);
    CHECK(state.playTimeSeconds() == 60);
    CHECK(game->clock().hour(state) == 9);

    game->clock().skipMinutes(state, 15 * 60);
    CHECK(game->clock().day(state) == 1);
    CHECK(game->clock().hour(state) == 0);
    CHECK(state.playTimeSeconds() == 60);

    game->clock().setTime(state, 22, 30);
    CHECK(game->clock().day(state) == 1);
    CHECK(game->clock().hour(state) == 22);
    CHECK(game->clock().minute(state) == 30);
    CHECK(game->clock().period(state).id == "night");

    CHECK_THROWS(game->clock().setTime(state, 24));
    CHECK_THROWS(game->clock().setTime(state, 1, 60));
    CHECK_THROWS(game->clock().advance(state, -1));
    CHECK_THROWS(game->clock().skipMinutes(state, -1));
}

TEST_CASE("encounters can read the hour from the game state", "[clock]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    state.player().setLocation(Location{"route_1", {10, 3}, {}, {}, {}});
    for (int hour : {12, 23}) {
        game->clock().setTime(state, hour);
        const auto table = game->encounters().table("route_1", "grass", hour);
        REQUIRE_FALSE(table.empty());
        int found = 0;
        for (int i = 0; i < 600; ++i)
            if (auto wild = game->encounters().onStep(state)) {
                ++found;
                const auto entry = std::ranges::find(table, wild->species().id, &EncounterEntry::speciesId);
                CHECK(entry != table.end());
            }
        CHECK(found > 0);
    }
}

TEST_CASE("the game state round trips through the save", "[state]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    state.player().receivePokemon(game->pokemonFactory().create("pidgey", 6));
    game->clock().advance(state, 125);
    state.setSetting("language", "it");
    state.setSetting("textSpeed", "fast");

    const GameState loaded = game->saveService().deserializeState(game->saveService().serialize(state));
    CHECK(loaded.playTimeSeconds() == 125);
    CHECK(loaded.gameSeconds() == state.gameSeconds());
    CHECK(loaded.setting("language") == "it");
    CHECK(loaded.setting("missing", "none") == "none");
    CHECK(loaded.settings().size() == 2);
    CHECK(loaded.player().party().size() == 1);

    const auto file = std::filesystem::temp_directory_path() / "pokelib_state_roundtrip.json";
    game->saveService().save(state, file);
    CHECK(game->saveService().loadState(file).setting("textSpeed") == "fast");
    CHECK(game->saveService().load(file).name() == "Red");
    std::filesystem::remove(file);
}

TEST_CASE("a player only save loads as a state with defaults", "[state]") {
    auto game = createGameContext();
    Player player = richPlayer(*game, 10);
    const GameState state = game->saveService().deserializeState(game->saveService().serialize(player));
    CHECK(state.playTimeSeconds() == 0);
    CHECK(game->clock().hour(state) == 8);
    CHECK(state.settings().empty());
    CHECK(state.player().money() == 10);
}

TEST_CASE("an older save loads without the new fields", "[state]") {
    auto game = createGameContext();
    Player player = richPlayer(*game, 10);
    player.setFacing(Direction::Up);
    std::string text = replaceOnce(game->saveService().serialize(player), "\"version\": 5", "\"version\": 4");
    const GameState state = game->saveService().deserializeState(text);
    CHECK(state.player().facing() == Direction::Down);
    CHECK_FALSE(state.player().lastCenter().has_value());
    CHECK(state.playTimeSeconds() == 0);
}

TEST_CASE("invalid game sections are rejected", "[state]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    const std::string good = game->saveService().serialize(state);
    CHECK_THROWS_AS(game->saveService().deserializeState(replaceOnce(good, "\"playTime\": 0", "\"playTime\": -5")), SaveError);
    CHECK_THROWS_AS(game->saveService().deserializeState(replaceOnce(good, "\"facing\": \"down\"", "\"facing\": \"north\"")), SaveError);
    CHECK_THROWS(state.setSetting("", "x"));
}

TEST_CASE("the clock configuration is validated", "[clock]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string original = mem.files["config/world.json"];
    auto attempt = [&](const std::string& from, const std::string& to) {
        mem.files["config/world.json"] = replaceOnce(original, from, to);
        return load(mem);
    };
    CHECK_THROWS_WITH(attempt("\"startHour\": 8", "\"startHour\": 24"), ContainsSubstring("startHour"));
    CHECK_THROWS_WITH(attempt("\"gameSecondsPerSecond\": 60", "\"gameSecondsPerSecond\": 0"),
                      ContainsSubstring("gameSecondsPerSecond"));
}
