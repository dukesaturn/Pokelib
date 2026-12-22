#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <filesystem>
#include <fstream>

#include "pokelib/Services.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

Player buildPlayer(IGameContext& game) {
    Player player = game.trainerFactory().createPlayer("player", "Red");
    player.addMoney(2500);
    player.addBadge("boulder");
    player.bag().add("potion", 3);
    player.bag().add("poke_ball", 10);

    PokemonSpec spec;
    spec.speciesId = "pikachu";
    spec.level = 12;
    spec.nickname = "Sparky";
    Pokemon pikachu = game.pokemonFactory().create(spec);
    pikachu.takeDamage(5);
    pikachu.setStatus(Status::Burn);
    pikachu.setHeldItem("potion");
    player.receivePokemon(std::move(pikachu));
    player.receivePokemon(game.pokemonFactory().create("charmander", 7));
    for (int i = 0; i < 6; ++i) player.receivePokemon(game.pokemonFactory().create("rattata", 3 + i));
    player.pokedex().markSeen("pidgey");
    return player;
}

std::string replaceOnce(std::string text, const std::string& from, const std::string& to) {
    const auto pos = text.find(from);
    REQUIRE(pos != std::string::npos);
    text.replace(pos, from.size(), to);
    return text;
}

}

TEST_CASE("a player survives a save and load round trip", "[save]") {
    GameOptions options;
    options.randomSeed = 5;
    auto game = createGameContext(options);
    ISaveService& saves = game->saveService();
    Player original = buildPlayer(*game);

    Player loaded = saves.deserialize(saves.serialize(original));

    CHECK(loaded.id() == "player");
    CHECK(loaded.name() == "Red");
    CHECK(loaded.money() == 2500);
    CHECK(loaded.hasBadge("boulder"));
    CHECK(loaded.bag().count("potion") == 3);
    CHECK(loaded.bag().count("poke_ball") == 10);
    CHECK(loaded.pokedex().status("pidgey") == DexStatus::Seen);
    CHECK(loaded.pokedex().status("pikachu") == DexStatus::Caught);
    CHECK(loaded.pokedex().status("bulbasaur") == DexStatus::Unseen);

    REQUIRE(loaded.party().size() == original.party().size());
    CHECK(loaded.pc().count() == original.pc().count());
    const Pokemon& pikachu = loaded.party()[0];
    CHECK(pikachu.nickname() == "Sparky");
    CHECK(pikachu.level() == 12);
    CHECK(pikachu.hp() == original.party()[0].hp());
    CHECK(pikachu.status() == Status::Burn);
    CHECK(pikachu.heldItemId() == "potion");
    CHECK(pikachu.ownerId() == "player");

    for (std::size_t i = 0; i < original.party().size(); ++i) {
        const auto a = original.party()[i].snapshot();
        const auto b = loaded.party()[i].snapshot();
        CHECK(a.speciesId == b.speciesId);
        CHECK(a.ivs == b.ivs);
        CHECK(a.evs == b.evs);
        CHECK(a.experience == b.experience);
        CHECK(a.moves.size() == b.moves.size());
    }
}

TEST_CASE("saving twice gives the same document", "[save]") {
    auto game = createGameContext();
    Player player = buildPlayer(*game);
    ISaveService& saves = game->saveService();
    const std::string first = saves.serialize(player);
    Player loaded = saves.deserialize(first);
    CHECK(saves.serialize(loaded) == first);
}

TEST_CASE("PC slots keep their position", "[save]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    REQUIRE(player.pc().deposit(game->pokemonFactory().create("pidgey", 4), 2));
    REQUIRE(player.pc().deposit(game->pokemonFactory().create("rattata", 4), 2));
    REQUIRE(player.pc().withdraw(2, 0));

    Player loaded = game->saveService().deserialize(game->saveService().serialize(player));
    CHECK_FALSE(loaded.pc().at(2, 0).has_value());
    REQUIRE(loaded.pc().at(2, 1).has_value());
    CHECK(loaded.pc().at(2, 1)->get().species().id == "rattata");
}

TEST_CASE("save and load through a file", "[save]") {
    auto game = createGameContext();
    Player player = buildPlayer(*game);
    const auto file = std::filesystem::temp_directory_path() / "pokelib_test_save.json";
    game->saveService().save(player, file);
    Player loaded = game->saveService().load(file);
    CHECK(loaded.name() == "Red");
    CHECK_FALSE(std::filesystem::exists(file.string() + ".tmp"));
    std::filesystem::remove(file);

    CHECK_THROWS_AS(game->saveService().load(file), SaveError);
    CHECK_THROWS_AS(game->saveService().save(player, file.parent_path() / "no_such_dir" / "s.json"), SaveError);
}

TEST_CASE("the player gender is saved", "[save]") {
    GameOptions options;
    options.randomSeed = 5;
    auto game = createGameContext(options);
    Player player = buildPlayer(*game);
    player.setGender(Gender::Female);
    const std::string text = game->saveService().serialize(player);
    CHECK(game->saveService().deserialize(text).gender() == Gender::Female);
    std::string without = text;
    const auto pos = without.find("\"gender\": \"female\"", without.find("\"player\": {"));
    REQUIRE(pos != std::string::npos);
    without.replace(pos, 18, "\"mood\": \"fine\"");
    CHECK(game->saveService().deserialize(without).gender() == Gender::Male);
    CHECK_THROWS_AS(player.setGender(Gender::Genderless), std::invalid_argument);
}

TEST_CASE("version 1 saves are still read", "[save]") {
    GameOptions options;
    options.randomSeed = 5;
    auto game = createGameContext(options);
    Player player = buildPlayer(*game);
    ISaveService& saves = game->saveService();
    const std::string v2 = saves.serialize(player);
    REQUIRE(v2.find("\"version\": 5") != std::string::npos);
    REQUIRE(v2.find("\"gender\"") != std::string::npos);
    REQUIRE(v2.find("\"ability\"") != std::string::npos);

    const std::string v1 = replaceOnce(v2, "\"version\": 5", "\"version\": 1");
    const Player first = saves.deserialize(v1);
    const Player second = saves.deserialize(v1);
    REQUIRE(first.party().size() == player.party().size());
    for (std::size_t i = 0; i < first.party().size(); ++i) {
        const Pokemon& pokemon = first.party()[i];
        CHECK(pokemon.abilityId() == pokemon.species().abilities.front());
        CHECK(pokemon.gender() == second.party()[i].gender());
        CHECK(speciesAllowsGender(pokemon.species(), pokemon.gender()));
    }

    const Player round = saves.deserialize(v2);
    for (std::size_t i = 0; i < round.party().size(); ++i) {
        CHECK(round.party()[i].gender() == player.party()[i].gender());
        CHECK(round.party()[i].abilityId() == player.party()[i].abilityId());
    }
}

TEST_CASE("invalid saves are rejected with a clear error", "[save]") {
    GameOptions options;
    options.randomSeed = 5;
    auto game = createGameContext(options);
    Player player = buildPlayer(*game);
    ISaveService& saves = game->saveService();
    const std::string good = saves.serialize(player);

    SECTION("not JSON") {
        CHECK_THROWS_AS(saves.deserialize("{ nope"), SaveError);
    }
    SECTION("future version") {
        CHECK_THROWS_WITH(saves.deserialize(replaceOnce(good, "\"version\": 5", "\"version\": 6")),
                          ContainsSubstring("unsupported save version 6"));
    }
    SECTION("missing section") {
        CHECK_THROWS_WITH(saves.deserialize(replaceOnce(good, "\"bag\"", "\"sack\"")),
                          ContainsSubstring("bag"));
    }
    SECTION("unknown species") {
        CHECK_THROWS_AS(saves.deserialize(replaceOnce(good, "\"species\": \"pikachu\"", "\"species\": \"missingno\"")),
                        SaveError);
    }
    SECTION("unknown item") {
        CHECK_THROWS_AS(saves.deserialize(replaceOnce(good, "\"item\": \"potion\"", "\"item\": \"unobtainium\"")),
                        SaveError);
    }
    SECTION("inconsistent hp") {
        const auto statusPos = good.find("\"status\": \"burn\"");
        REQUIRE(statusPos != std::string::npos);
        const auto hpPos = good.rfind("\"hp\": ", statusPos);
        REQUIRE(hpPos != std::string::npos);
        const auto end = good.find(',', hpPos);
        std::string broken = good;
        broken.replace(hpPos, end - hpPos, "\"hp\": 9999");
        CHECK_THROWS_AS(saves.deserialize(broken), SaveError);
    }
    SECTION("level out of range") {
        CHECK_THROWS_AS(saves.deserialize(replaceOnce(good, "\"level\": 12", "\"level\": 150")), SaveError);
    }
    SECTION("negative money") {
        CHECK_THROWS_WITH(saves.deserialize(replaceOnce(good, "\"money\": 2500", "\"money\": -1")),
                          ContainsSubstring("negative money"));
    }
    SECTION("unknown pokedex status") {
        CHECK_THROWS_WITH(saves.deserialize(replaceOnce(good, "\"status\": \"seen\"", "\"status\": \"owned\"")),
                          ContainsSubstring("unknown pokedex status"));
    }
}

TEST_CASE("stored items and the obedience level survive a save", "[save]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    Player fresh = game->saveService().deserialize(game->saveService().serialize(player));
    CHECK(fresh.obedienceLevel() == game->data().gameConfig().baseObedienceLevel);
    CHECK(fresh.pcItems().entries().empty());

    player.pcItems().add("potion", 7);
    player.setObedienceLevel(40);
    Player loaded = game->saveService().deserialize(game->saveService().serialize(player));
    CHECK(loaded.pcItems().count("potion") == 7);
    CHECK(loaded.obedienceLevel() == 40);
}

TEST_CASE("the trainer number is 16 random digits and survives saving", "[save][trainer]") {
    auto game = createGameContext();
    Player first = game->trainerFactory().createPlayer("player", "Red");
    Player second = game->trainerFactory().createPlayer("player", "Red");
    CHECK(first.trainerNumber().size() == Player::kTrainerNumberLength);
    CHECK(first.trainerNumber().find_first_not_of("0123456789") == std::string::npos);
    CHECK(first.trainerNumber() != second.trainerNumber());

    const Player loaded = game->saveService().deserialize(game->saveService().serialize(first));
    CHECK(loaded.trainerNumber() == first.trainerNumber());

    const std::string broken = replaceOnce(game->saveService().serialize(first), first.trainerNumber(), "123");
    CHECK_THROWS_AS(game->saveService().deserialize(broken), SaveError);
}

TEST_CASE("a Pokemon remembers the name and trainer number of its first trainer", "[save][trainer]") {
    auto game = createGameContext();
    Player red = game->trainerFactory().createPlayer("red", "Red");
    Player blue = game->trainerFactory().createPlayer("blue", "Blue");
    red.receivePokemon(game->pokemonFactory().create("pikachu", 5));

    const Pokemon& pikachu = red.party()[0];
    CHECK(pikachu.originalTrainerId() == "red");
    CHECK(pikachu.originalTrainerName() == "Red");
    CHECK(pikachu.originalTrainerNumber() == red.trainerNumber());

    blue.receivePokemon(red.removeFromParty(0));
    const Pokemon& traded = blue.party()[0];
    CHECK(traded.ownerId() == "blue");
    CHECK(traded.originalTrainerName() == "Red");
    CHECK(traded.originalTrainerNumber() == red.trainerNumber());

    const Player loaded = game->saveService().deserialize(game->saveService().serialize(blue));
    CHECK(loaded.party()[0].originalTrainerName() == "Red");
    CHECK(loaded.party()[0].originalTrainerNumber() == red.trainerNumber());

    const Npc rival = game->trainerFactory().createNpc("rival_blue");
    CHECK(rival.party()[0].originalTrainerNumber().empty());
}
