#include <catch2/catch_test_macros.hpp>

#include <algorithm>

#include "pokelib/Services.hpp"

using namespace pokelib;

namespace {

GameOptions seeded(std::uint64_t seed) {
    GameOptions options;
    options.randomSeed = seed;
    return options;
}

}

TEST_CASE("the base data holds the first 151 Pokemon and every move", "[base]") {
    auto game = createGameContext();
    for (int dex = 1; dex <= 151; ++dex) {
        const auto species = game->data().findSpeciesByDex(dex);
        REQUIRE(species);
        INFO(species->get().id);
        const Pokemon pokemon = game->pokemonFactory().create(species->get().id, 50);
        CHECK_FALSE(pokemon.moves().empty());
        CHECK(pokemon.maxHp() > 0);
    }
    for (const char* move : {"tackle", "splash", "counter", "bide", "substitute", "leech_seed", "rest", "metronome", "mega_punch", "struggle"})
        CHECK(game->data().findMove(move));
    CHECK(game->data().allMoves().size() >= 165);
}

TEST_CASE("the base data holds no game content", "[base]") {
    auto game = createGameContext();
    CHECK(game->data().allQuests().empty());
    CHECK(game->data().allTrainers().empty());
    CHECK(game->data().allShops().empty());
    CHECK(game->data().allBuildings().empty());
    REQUIRE(game->data().allMaps().size() == 1);
    CHECK(game->data().allMaps().front().id == "start");
    for (const auto& species : game->data().allSpecies()) CHECK(species.encounters.empty());
}

TEST_CASE("a new game on the base data starts empty", "[base]") {
    auto game = createGameContext(seeded(1));
    GameState state = game->newGame("player", "Red");
    CHECK(state.player().party().empty());
    CHECK(state.player().money() == 0);
    CHECK(state.player().location().mapId == "start");
}

TEST_CASE("the base texts cover the data in both languages", "[base]") {
    auto game = createGameContext();
    for (const char* language : {"en", "it"}) {
        game->localization().setLanguage(language);
        INFO(language);
        const auto& texts = game->localization();
        for (const auto& s : game->data().allSpecies()) {
            CHECK(texts.has("species." + s.id));
            CHECK(texts.has("species_description." + s.id));
            for (const auto& group : s.eggGroups) CHECK(texts.has("egg_group." + group));
        }
        for (const auto& m : game->data().allMoves()) CHECK(texts.has("move." + m.id));
        for (const auto& i : game->data().allItems()) CHECK(texts.has("item." + i.id));
        for (const auto& a : game->data().allAbilities()) {
            CHECK(texts.has("ability." + a.id));
            CHECK(texts.has("ability_description." + a.id));
        }
        for (const MapData& map : game->data().allMaps()) CHECK(texts.has(map.nameKey));
        for (const BuildingData& building : game->data().allBuildings()) CHECK(texts.has(building.nameKey));
        for (const ShopData& shop : game->data().allShops()) CHECK(texts.has(shop.nameKey));
    }
}

TEST_CASE("every move of the base data can be used in a battle", "[base]") {
    auto game = createGameContext(seeded(21));
    for (const MoveData& move : game->data().allMoves()) {
        Player player = game->trainerFactory().createPlayer("player", "Red");
        PokemonSpec mine;
        mine.speciesId = "snorlax";
        mine.level = 50;
        mine.moves = {move.id};
        player.receivePokemon(game->pokemonFactory().create(mine));
        Pokemon wild = game->pokemonFactory().create("snorlax", 50);
        auto controller = createAiController(game->battleAis().create("random"));
        INFO(move.id);
        CHECK_NOTHROW(game->battleEngine().run(BattleSetup::againstWild(player, std::move(wild)), *controller));
    }
}
