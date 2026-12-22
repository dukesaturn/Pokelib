#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <filesystem>
#include <fstream>

#include "Components.hpp"
#include "MemoryResourceProvider.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

Pokemon make(IGameContext& game, std::string_view species, int level) {
    PokemonSpec spec;
    spec.speciesId = species;
    spec.level = level;
    return game.pokemonFactory().create(spec);
}

Player makePlayer(IGameContext& game, std::string id, Pokemon first) {
    Player player = game.trainerFactory().createPlayer(std::move(id), "Trainer");
    player.receivePokemon(std::move(first));
    return player;
}

std::string replaceOnce(std::string text, const std::string& from, const std::string& to) {
    const auto pos = text.find(from);
    REQUIRE(pos != std::string::npos);
    text.replace(pos, from.size(), to);
    return text;
}

std::unique_ptr<IDataRepository> load(const core::IResourceProvider& res) {
    return createDataRepository(*core::createJsonService(), res);
}

}

TEST_CASE("a friendly pokemon evolves with enough friendship", "[evolution]") {
    auto game = createGameContext();
    Pokemon golbat = make(*game, "golbat", 30);
    CHECK_FALSE(golbat.friendshipEvolution("day").has_value());
    golbat.changeFriendship(255);
    REQUIRE(golbat.friendshipEvolution("day").has_value());
    CHECK(*golbat.friendshipEvolution("night") == "crobat");
    CHECK_FALSE(golbat.levelEvolution().has_value());
    golbat.evolveTo("crobat");
    CHECK(golbat.species().id == "crobat");
}

TEST_CASE("a friendship evolution can wait for a time of day", "[evolution]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    mem.files["species/golbat.json"] = replaceOnce(mem.files["species/golbat.json"], "\"friendship\": 220",
                                                   "\"friendship\": 220,\n      \"period\": \"night\"");
    const auto dir = std::filesystem::temp_directory_path() / "pokelib_period_override";
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir / "species");
    std::ofstream(dir / "species" / "golbat.json") << mem.files["species/golbat.json"];
    GameOptions options;
    options.dataOverrideDirectory = dir;
    auto game = createGameContext(options);
    Pokemon golbat = make(*game, "golbat", 30);
    golbat.changeFriendship(255);
    CHECK(golbat.friendshipEvolution("night").has_value());
    CHECK_FALSE(golbat.friendshipEvolution("day").has_value());
    CHECK(game->data().species("golbat").evolutions.front().periodId == "night");
    std::filesystem::remove_all(dir);
}

TEST_CASE("trading swaps the pokemon and evolves the ones that need a trade", "[evolution]") {
    auto game = createGameContext();
    Player first = makePlayer(*game, "first", make(*game, "kadabra", 20));
    Player second = makePlayer(*game, "second", make(*game, "pikachu", 10));
    REQUIRE(game->pokemonTrade().canTrade(first, 0, second, 0));
    const PokemonTradeResult result = game->pokemonTrade().trade(first, 0, second, 0);
    CHECK_FALSE(result.firstEvolvedInto.has_value());
    REQUIRE(result.secondEvolvedInto.has_value());
    CHECK(*result.secondEvolvedInto == "alakazam");
    CHECK(first.party()[0].species().id == "pikachu");
    CHECK(second.party()[0].species().id == "alakazam");
    CHECK(first.pokedex().status("pikachu") == DexStatus::Caught);
    CHECK(second.pokedex().status("alakazam") == DexStatus::Caught);
    CHECK(second.party()[0].ownerId() == "second");
    CHECK(second.party()[0].originalTrainerId() == "first");
}

TEST_CASE("a trade is refused for a bad index or the same player", "[evolution]") {
    auto game = createGameContext();
    Player first = makePlayer(*game, "first", make(*game, "kadabra", 20));
    Player second = makePlayer(*game, "second", make(*game, "pikachu", 10));
    CHECK_FALSE(game->pokemonTrade().canTrade(first, 3, second, 0));
    CHECK_FALSE(game->pokemonTrade().canTrade(first, 0, first, 0));
    CHECK_THROWS_AS(game->pokemonTrade().trade(first, 0, first, 0), WorldError);
    second.partyMember(0).takeDamage(9999);
    first.partyMember(0).takeDamage(9999);
    CHECK_FALSE(game->pokemonTrade().canTrade(first, 0, second, 0));
    CHECK(first.party()[0].species().id == "kadabra");
}

TEST_CASE("a trade evolution can need a held item that is consumed", "[evolution]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    mem.files["species/kadabra.json"] = replaceOnce(mem.files["species/kadabra.json"], "\"trade\": true",
                                                    "\"trade\": true,\n      \"heldItem\": \"leftovers\"");
    const auto dir = std::filesystem::temp_directory_path() / "pokelib_trade_override";
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir / "species");
    std::ofstream(dir / "species" / "kadabra.json") << mem.files["species/kadabra.json"];
    GameOptions options;
    options.dataOverrideDirectory = dir;
    auto game = createGameContext(options);
    Player first = makePlayer(*game, "first", make(*game, "kadabra", 20));
    Player second = makePlayer(*game, "second", make(*game, "pikachu", 10));
    CHECK_FALSE(game->pokemonTrade().trade(first, 0, second, 0).secondEvolvedInto.has_value());

    Player third = makePlayer(*game, "third", make(*game, "kadabra", 20));
    third.partyMember(0).setHeldItem("leftovers");
    Player fourth = makePlayer(*game, "fourth", make(*game, "pikachu", 10));
    const auto result = game->pokemonTrade().trade(third, 0, fourth, 0);
    REQUIRE(result.secondEvolvedInto.has_value());
    CHECK(fourth.party()[0].heldItemId().empty());
    std::filesystem::remove_all(dir);
}

TEST_CASE("the evolution triggers are validated", "[evolution]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string golbat = mem.files["species/golbat.json"];
    mem.files["species/golbat.json"] = replaceOnce(golbat, "\"friendship\": 220", "\"friendship\": 300");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("friendship must be between"));
    mem.files["species/golbat.json"] = replaceOnce(golbat, "\"friendship\": 220", "\"friendship\": 220,\n      \"period\": \"dusk\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown time of day"));
    mem.files["species/golbat.json"] = golbat;

    const std::string kadabra = mem.files["species/kadabra.json"];
    mem.files["species/kadabra.json"] = replaceOnce(kadabra, "\"trade\": true", "\"trade\": false");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("trade must be true"));
    mem.files["species/kadabra.json"] = replaceOnce(kadabra, "\"trade\": true", "\"trade\": true,\n      \"heldItem\": \"nothing\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown item"));
}
