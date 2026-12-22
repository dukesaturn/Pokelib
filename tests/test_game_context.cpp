#include <catch2/catch_test_macros.hpp>

#include <fstream>

#include "pokelib/Services.hpp"

using namespace pokelib;

TEST_CASE("default context is ready to use", "[context]") {
    auto game = createGameContext();
    CHECK(game->data().allSpecies().size() == 157);
    CHECK(game->localization().language() == "en");
    CHECK(game->pokemonFactory().create("pikachu", 5).species().id == "pikachu");
}

TEST_CASE("options select language and seed", "[context]") {
    GameOptions options;
    options.language = "it";
    auto game = createGameContext(options);
    CHECK(game->localization().language() == "it");
    CHECK(game->localization().text("move.bite") != "Bite");

    options.language = "xx";
    CHECK_THROWS_AS(createGameContext(options), DataError);
}

TEST_CASE("override directory replaces embedded files", "[context]") {
    auto dir = std::filesystem::temp_directory_path() / "pokelib_ctx_override";
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir / "config");
    std::ofstream(dir / "config" / "game.json") << R"({
      "maxPartySize": 6, "maxMoves": 4, "maxItemStack": 9, "pcBoxCount": 1, "pcBoxSize": 5,
      "maxIv": 31, "maxEvPerStat": 252, "maxEvTotal": 510,
      "natureIncreasePercent": 110, "natureDecreasePercent": 90, "baseFriendship": 0 })";

    GameOptions options;
    options.dataOverrideDirectory = dir;
    auto game = createGameContext(options);
    CHECK(game->data().gameConfig().maxPartySize == 6);
    CHECK(game->data().gameConfig().baseFriendship == 0);
    CHECK(game->data().allSpecies().size() == 157);
    std::filesystem::remove_all(dir);
}

TEST_CASE("the maximum level comes from game.json and defaults to 100", "[context]") {
    CHECK(createGameContext()->data().gameConfig().maxLevel == 100);

    auto dir = std::filesystem::temp_directory_path() / "pokelib_ctx_maxlevel";
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir / "config");
    std::ofstream(dir / "config" / "game.json") << R"({
      "maxPartySize": 6, "maxMoves": 4, "maxItemStack": 99, "pcBoxCount": 8, "pcBoxSize": 30,
      "maxIv": 31, "maxEvPerStat": 252, "maxEvTotal": 510,
      "natureIncreasePercent": 110, "natureDecreasePercent": 90, "baseFriendship": 70, "maxLevel": 70 })";
    GameOptions options;
    options.dataOverrideDirectory = dir;
    auto game = createGameContext(options);
    CHECK(game->data().gameConfig().maxLevel == 70);
    CHECK_THROWS(game->pokemonFactory().create("pikachu", 71));
    auto pikachu = game->pokemonFactory().create("pikachu", 69);
    CHECK(pikachu.maxLevel() == 70);
    pikachu.gainExperience(100000000);
    CHECK(pikachu.level() == 70);
    CHECK(pikachu.experienceForNextLevel() == 0);
    std::filesystem::remove_all(dir);
}
