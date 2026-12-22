#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include "Components.hpp"
#include "MemoryResourceProvider.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

Pokemon make(IGameContext& game, std::string_view species, int level, Gender gender) {
    PokemonSpec spec;
    spec.speciesId = species;
    spec.level = level;
    spec.gender = gender;
    return game.pokemonFactory().create(spec);
}

Player makePlayer(IGameContext& game) {
    Player player = game.trainerFactory().createPlayer("red", "Red");
    player.receivePokemon(make(game, "pikachu", 20, Gender::Male));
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

TEST_CASE("compatibility needs opposite genders and a shared egg group", "[breeding]") {
    auto game = createGameContext();
    auto& breeding = game->breeding();
    const Pokemon male = make(*game, "pikachu", 20, Gender::Male);
    const Pokemon female = make(*game, "pikachu", 20, Gender::Female);
    const Pokemon vulpix = make(*game, "vulpix", 20, Gender::Female);
    const Pokemon oddish = make(*game, "oddish", 20, Gender::Female);
    CHECK(breeding.compatible(male, female));
    CHECK(breeding.compatible(male, vulpix));
    CHECK_FALSE(breeding.compatible(male, oddish));
    CHECK_FALSE(breeding.compatible(male, make(*game, "pikachu", 20, Gender::Male)));
    CHECK(breeding.eggChancePercent(male, female) == 70);
    CHECK(breeding.eggChancePercent(male, vulpix) == 50);
    CHECK(breeding.eggChancePercent(male, oddish) == 0);
    CHECK_THROWS_AS(breeding.makeEgg(makePlayer(*game), male, oddish), WorldError);
}

TEST_CASE("an egg is the lowest form of the mother and cannot fight", "[breeding]") {
    auto game = createGameContext();
    Player player = makePlayer(*game);
    const Pokemon mother = make(*game, "raichu", 40, Gender::Female);
    const Pokemon father = make(*game, "vulpix", 20, Gender::Male);
    Pokemon egg = game->breeding().makeEgg(player, mother, father);
    CHECK(egg.species().id == "pikachu");
    CHECK(egg.isEgg());
    CHECK(egg.level() == 1);
    CHECK(egg.eggSteps() == game->data().gameConfig().defaultHatchSteps);
    CHECK(egg.isFainted());
    egg.revive(10);
    CHECK(egg.isFainted());
    egg.restoreFully();
    CHECK(egg.isFainted());
    CHECK(egg.ownerId() == "red");

    player.receivePokemon(std::move(egg));
    CHECK(player.ableCount() == 1);
    player.healAll();
    CHECK(player.party()[1].isEgg());
    CHECK(player.party()[1].isFainted());
}

TEST_CASE("an egg inherits some effort of the parents", "[breeding]") {
    auto game = createGameContext();
    Player player = makePlayer(*game);
    PokemonSpec a;
    a.speciesId = "pikachu";
    a.level = 20;
    a.gender = Gender::Male;
    a.ivs = StatArray<int>{31, 31, 31, 31, 31, 31};
    PokemonSpec b = a;
    b.gender = Gender::Female;
    const Pokemon father = game->pokemonFactory().create(a);
    const Pokemon mother = game->pokemonFactory().create(b);
    for (int i = 0; i < 10; ++i) {
        const Pokemon egg = game->breeding().makeEgg(player, mother, father);
        int perfect = 0;
        for (int iv : egg.snapshot().ivs) perfect += iv == 31 ? 1 : 0;
        CHECK(perfect >= game->data().gameConfig().eggInheritedIvs);
    }
}

TEST_CASE("the day care takes two pokemon and produces an egg over time", "[breeding]") {
    auto game = createGameContext();
    Player player = makePlayer(*game);
    player.receivePokemon(make(*game, "pikachu", 20, Gender::Female));
    player.receivePokemon(make(*game, "vulpix", 20, Gender::Male));
    auto& breeding = game->breeding();

    CHECK_THROWS_AS(breeding.deposit(player, 9), std::out_of_range);
    REQUIRE(breeding.deposit(player, 1));
    breeding.step(player, 100000);
    CHECK_FALSE(breeding.hasEgg(player));
    REQUIRE(breeding.deposit(player, 1));
    CHECK(player.party().size() == 1);
    CHECK_FALSE(breeding.deposit(player, 0));

    for (int i = 0; i < 200 && !breeding.hasEgg(player); ++i) breeding.step(player, 256);
    REQUIRE(breeding.hasEgg(player));
    const int steps = player.dayCare().steps();
    breeding.step(player, 5000);
    CHECK(player.dayCare().steps() == steps);

    REQUIRE(breeding.collectEgg(player));
    CHECK_FALSE(breeding.hasEgg(player));
    CHECK(player.party().size() == 2);
    CHECK(player.party()[1].isEgg());
    CHECK_FALSE(breeding.collectEgg(player));

    REQUIRE(breeding.withdraw(player, 0));
    CHECK(player.dayCare().pokemon().size() == 1);
    CHECK_THROWS_AS(breeding.withdraw(player, 5), std::out_of_range);
}

TEST_CASE("steps hatch the eggs in the party", "[breeding]") {
    auto game = createGameContext();
    Player player = makePlayer(*game);
    const Pokemon mother = make(*game, "pikachu", 20, Gender::Female);
    player.receivePokemon(game->breeding().makeEgg(player, mother, player.party()[0]));
    const int needed = player.party()[1].eggSteps();
    CHECK(game->breeding().stepEggs(player, needed - 1).empty());
    CHECK(player.party()[1].isEgg());
    const auto hatched = game->breeding().stepEggs(player, 1);
    REQUIRE(hatched.size() == 1);
    CHECK(hatched.front() == 1);
    CHECK_FALSE(player.party()[1].isEgg());
    CHECK_FALSE(player.party()[1].isFainted());
    CHECK(player.pokedex().status("pikachu") == DexStatus::Caught);
    CHECK(game->breeding().stepEggs(player, 1000).empty());
}

TEST_CASE("the day care and the eggs are saved", "[breeding]") {
    auto game = createGameContext();
    Player player = makePlayer(*game);
    player.receivePokemon(make(*game, "pikachu", 20, Gender::Female));
    player.receivePokemon(game->breeding().makeEgg(player, player.party()[1], player.party()[0]));
    player.receivePokemon(make(*game, "vulpix", 20, Gender::Male));
    REQUIRE(game->breeding().deposit(player, 1));
    REQUIRE(game->breeding().deposit(player, 2));
    player.dayCare().setSteps(77);
    player.dayCare().setEgg(game->breeding().makeEgg(player, player.dayCare().pokemon()[0], player.dayCare().pokemon()[1]));

    const Player loaded = game->saveService().deserialize(game->saveService().serialize(player));
    CHECK(loaded.dayCare().pokemon().size() == 2);
    CHECK(loaded.dayCare().steps() == 77);
    REQUIRE(loaded.dayCare().hasEgg());
    CHECK(loaded.dayCare().egg()->isEgg());
    CHECK(loaded.party().size() == 2);
    CHECK(loaded.party()[1].isEgg());
}

TEST_CASE("the breeding data is validated", "[breeding]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string pikachu = mem.files["species/pikachu.json"];
    mem.files["species/pikachu.json"] = replaceOnce(pikachu, "\"field\",\n    \"fairy\"", "\"field\",\n    \"field\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("duplicate egg group"));
    mem.files["species/pikachu.json"] = replaceOnce(pikachu, "\"eggGroups\"", "\"hatchSteps\": 0,\n  \"eggGroups\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("hatchSteps"));
    mem.files["species/pikachu.json"] = pikachu;

    const std::string config = mem.files["config/game.json"];
    mem.files["config/game.json"] = replaceOnce(config, "\"maxLevel\": 100", "\"maxLevel\": 100,\n  \"eggInheritedIvs\": 9");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("eggInheritedIvs"));
    mem.files["config/game.json"] = replaceOnce(config, "\"maxLevel\": 100", "\"maxLevel\": 100,\n  \"eggSameSpeciesPercent\": 101");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("eggSameSpeciesPercent"));
}
