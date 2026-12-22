#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include "MemoryResourceProvider.hpp"
#include "Components.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

GameOptions seeded() {
    GameOptions options;
    options.randomSeed = 1;
    return options;
}

Pokemon wild(IGameContext& game, std::string_view species = "rattata", int level = 5) {
    return game.pokemonFactory().create(std::string(species), level);
}

void expectTrainerError(const std::string& file, const std::string& fragment) {
    auto mem = MemoryResourceProvider::fromEmbedded();
    mem.files["trainers/bad.json"] = file;
    CHECK_THROWS_WITH(createDataRepository(*core::createJsonService(), mem),
                      ContainsSubstring(fragment));
}

constexpr std::string_view kValidTrainer = R"({
  "id": "bad", "nameKey": "trainer.name.bad", "class": "youngster", "ai": "random", "reward": 10,
  "party": [ { "species": "rattata", "level": 5 } ] })";

std::string withField(const std::string& from, const std::string& to) {
    std::string text(kValidTrainer);
    text.replace(text.find(from), from.size(), to);
    return text;
}

}

TEST_CASE("pokemon and bag record their owner", "[trainer]") {
    auto game = createGameContext(seeded());

    PokemonSpec spec;
    spec.speciesId = "pikachu";
    spec.level = 5;
    spec.ownerId = "player";
    Pokemon pikachu = game->pokemonFactory().create(spec);
    CHECK(pikachu.ownerId() == "player");
    CHECK(pikachu.originalTrainerId() == "player");

    pikachu.setOwner("rival_blue");
    CHECK(pikachu.ownerId() == "rival_blue");
    CHECK(pikachu.originalTrainerId() == "player");

    Pokemon restored = game->pokemonFactory().restore(pikachu.snapshot());
    CHECK(restored.ownerId() == "rival_blue");
    CHECK(restored.originalTrainerId() == "player");

    Bag bag(game->data(), "player");
    CHECK(bag.ownerId() == "player");
    CHECK(Bag(game->data()).ownerId().empty());
}

TEST_CASE("party operations", "[trainer]") {
    auto game = createGameContext(seeded());
    Player player = game->trainerFactory().createPlayer("player", "Red");
    CHECK(player.id() == "player");
    CHECK(player.name() == "Red");
    CHECK(player.bag().ownerId() == "player");
    CHECK(player.pokedex().ownerId() == "player");
    CHECK(player.pc().ownerId() == "player");

    for (int i = 0; i < 6; ++i) CHECK(player.addToParty(wild(*game)));
    CHECK(player.partyFull());
    CHECK_FALSE(player.addToParty(wild(*game)));
    CHECK(player.party()[0].ownerId() == "player");

    player.partyMember(0).takeDamage(1000);
    CHECK(player.ableCount() == 5);
    CHECK(player.firstAbleIndex() == 1);
    player.swapParty(0, 3);
    CHECK(player.firstAbleIndex() == 0);
    CHECK(player.party()[3].isFainted());
    CHECK_THROWS_AS(player.swapParty(0, 9), std::out_of_range);

    player.partyMember(1).takeDamage(3);
    player.healAll();
    CHECK(player.ableCount() == 6);
    CHECK(player.party()[1].hp() == player.party()[1].maxHp());

    Pokemon removed = player.removeFromParty(2);
    CHECK(removed.species().id == "rattata");
    CHECK(player.party().size() == 5);
    CHECK_THROWS_AS(player.removeFromParty(5), std::out_of_range);
}

TEST_CASE("money cannot go negative", "[trainer]") {
    auto game = createGameContext(seeded());
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.addMoney(500);
    CHECK(player.spendMoney(200));
    CHECK(player.money() == 300);
    CHECK_FALSE(player.spendMoney(301));
    CHECK(player.money() == 300);
    CHECK_THROWS_AS(player.addMoney(-1), std::invalid_argument);
}

TEST_CASE("pc storage never loses a pokemon", "[trainer]") {
    auto game = createGameContext(seeded());
    PcStorage pc(game->data(), "player");
    const GameConfig& config = game->data().gameConfig();
    CHECK(pc.boxCount() == static_cast<std::size_t>(config.pcBoxCount));
    CHECK(pc.boxSize() == static_cast<std::size_t>(config.pcBoxSize));

    auto first = pc.deposit(wild(*game));
    REQUIRE(first);
    CHECK(first->box == 0);
    CHECK(first->slot == 0);
    CHECK(pc.at(0, 0)->get().ownerId() == "player");
    CHECK(pc.count() == 1);

    auto second = pc.deposit(wild(*game), 2);
    REQUIRE(second);
    CHECK(second->box == 2);
    CHECK(pc.countInBox(2) == 1);

    auto taken = pc.withdraw(0, 0);
    REQUIRE(taken);
    CHECK_FALSE(pc.at(0, 0));
    CHECK_FALSE(pc.withdraw(0, 0));
    CHECK(pc.count() == 1);
    CHECK_THROWS_AS(pc.withdraw(99, 0), std::out_of_range);
    CHECK_THROWS_AS(pc.deposit(wild(*game), 99), std::out_of_range);
}

TEST_CASE("full pc rejects deposits and keeps the pokemon", "[trainer]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    mem.files["config/game.json"] = R"({
      "maxPartySize": 2, "maxMoves": 4, "maxItemStack": 99, "pcBoxCount": 1, "pcBoxSize": 2,
      "maxIv": 31, "maxEvPerStat": 252, "maxEvTotal": 510,
      "natureIncreasePercent": 110, "natureDecreasePercent": 90, "baseFriendship": 70 })";
    std::erase_if(mem.files, [](const auto& entry) { return entry.first.starts_with("trainers/"); });
    for (auto& [file, text] : mem.files) {
        if (!file.starts_with("maps/")) continue;
        const auto begin = text.find(",\n  \"trainers\"");
        if (begin == std::string::npos) continue;
        const auto end = text.find("\n  ]", begin) + 4;
        text.erase(begin, end - begin);
    }
    auto data = createDataRepository(*core::createJsonService(), mem);
    auto random = createSeededRandom(1);
    auto factory = createPokemonFactory(*data, *random);
    auto trainers = createTrainerFactory(*data, *factory);

    Player player = trainers->createPlayer("player", "Red");
    CHECK(player.receivePokemon(factory->create("rattata", 5)) == ReceiveDestination::Party);
    CHECK(player.receivePokemon(factory->create("pidgey", 5)) == ReceiveDestination::Party);
    CHECK(player.receivePokemon(factory->create("pikachu", 5)) == ReceiveDestination::Pc);
    CHECK(player.receivePokemon(factory->create("pikachu", 5)) == ReceiveDestination::Pc);
    CHECK(player.pc().isFull());

    Pokemon extra = factory->create("charmander", 5);
    CHECK(player.receivePokemon(std::move(extra)) == ReceiveDestination::None);
    CHECK(extra.species().id == "charmander");
    CHECK(player.pokedex().status("charmander") == DexStatus::Unseen);
    CHECK_FALSE(player.depositToPc(0));
}

TEST_CASE("player cannot deposit the last able pokemon", "[trainer]") {
    auto game = createGameContext(seeded());
    Player player = game->trainerFactory().createPlayer("player", "Red");

    player.receivePokemon(wild(*game, "pikachu"));
    CHECK_FALSE(player.depositToPc(0));

    player.receivePokemon(wild(*game, "rattata"));
    player.partyMember(1).takeDamage(1000);
    CHECK_FALSE(player.depositToPc(0));
    CHECK(player.depositToPc(1));
    CHECK(player.party().size() == 1);
    CHECK(player.pc().count() == 1);
    CHECK_THROWS_AS(player.depositToPc(5), std::out_of_range);

    CHECK(player.withdrawFromPc(0, 0));
    CHECK(player.party().size() == 2);
    CHECK_FALSE(player.withdrawFromPc(0, 0));
}

TEST_CASE("pokedex tracks seen and caught", "[trainer]") {
    auto game = createGameContext(seeded());
    Pokedex dex(game->data(), "player");
    CHECK(dex.totalSpecies() == 153);
    CHECK(dex.status("pikachu") == DexStatus::Unseen);

    CHECK(dex.markSeen("pikachu"));
    CHECK_FALSE(dex.markSeen("pikachu"));
    CHECK(dex.status("pikachu") == DexStatus::Seen);
    CHECK(dex.seenCount() == 1);
    CHECK(dex.caughtCount() == 0);

    CHECK(dex.markCaught("pikachu"));
    CHECK(dex.markCaught("rattata"));
    CHECK_FALSE(dex.markCaught("rattata"));
    CHECK_FALSE(dex.markSeen("pikachu"));
    CHECK(dex.status("pikachu") == DexStatus::Caught);
    CHECK(dex.seenCount() == 2);
    CHECK(dex.caughtCount() == 2);

    CHECK_THROWS_AS(dex.status("missingno"), DataError);
    const auto entries = dex.entries();
    CHECK(entries.size() == 153);
    CHECK(entries.front().dexNumber < entries.back().dexNumber);
}

TEST_CASE("catching registers in the pokedex", "[trainer]") {
    auto game = createGameContext(seeded());
    Player player = game->trainerFactory().createPlayer("player", "Red");
    CHECK(player.receivePokemon(wild(*game, "pidgey")) == ReceiveDestination::Party);
    CHECK(player.pokedex().status("pidgey") == DexStatus::Caught);
    CHECK(player.party()[0].originalTrainerId() == "player");
}

TEST_CASE("badges", "[trainer]") {
    auto game = createGameContext(seeded());
    Player player = game->trainerFactory().createPlayer("player", "Red");
    CHECK_FALSE(player.hasBadge("boulder"));
    player.addBadge("boulder");
    player.addBadge("boulder");
    CHECK(player.hasBadge("boulder"));
    CHECK(player.badges().size() == 1);
}

TEST_CASE("npcs are built from data", "[trainer]") {
    auto game = createGameContext(seeded());
    Npc rival = game->trainerFactory().createNpc("rival_blue");
    CHECK(rival.id() == "rival_blue");
    CHECK(rival.nameKey() == "trainer.name.rival_blue");
    CHECK(rival.trainerClass() == "rival");
    CHECK(rival.gender() == Gender::Male);
    CHECK(game->trainerFactory().createNpc("lass_miriam").gender() == Gender::Female);
    CHECK(rival.aiId() == "smart");
    CHECK(rival.reward() == 800);
    REQUIRE(rival.party().size() == 2);
    CHECK(rival.party()[0].species().id == "pidgeotto");
    CHECK(rival.party()[0].nickname() == "Wing");
    CHECK(rival.party()[0].nature().id == "jolly");
    CHECK(rival.party()[0].ownerId() == "rival_blue");
    CHECK(rival.party()[1].heldItemId() == "potion");
    REQUIRE(rival.party()[0].moves().size() == 3);
    CHECK(rival.party()[0].moves()[0].moveId == "gust");
    CHECK(rival.party()[0].abilityId() == "keen_eye");
    CHECK(rival.party()[0].gender() == Gender::Male);
    CHECK(rival.party()[1].moves()[1].moveId == "bubble_beam");
    CHECK(rival.bag().count("potion") == 2);
    CHECK(rival.bag().ownerId() == "rival_blue");
    CHECK(rival.dialogueKey("intro") == "trainer.dialogue.rival_blue.intro");
    CHECK_FALSE(rival.dialogueKey("nothing"));

    CHECK_THROWS_AS(game->trainerFactory().createNpc("nobody"), DataError);
    CHECK(game->data().allTrainers().size() == 19);
    CHECK_FALSE(game->data().findTrainer("nobody"));
}

TEST_CASE("invalid trainer files are rejected", "[trainer]") {
    SECTION("valid file loads") {
        auto mem = MemoryResourceProvider::fromEmbedded();
        mem.files["trainers/bad.json"] = kValidTrainer;
        CHECK(createDataRepository(*core::createJsonService(), mem)->findTrainer("bad"));
    }
    SECTION("duplicate id") {
        expectTrainerError(withField(R"("id": "bad")", R"("id": "rival_blue")"), "duplicate trainer");
    }
    SECTION("unknown species") {
        expectTrainerError(withField("rattata", "missingno"), "unknown species");
    }
    SECTION("level out of range") {
        expectTrainerError(withField(R"("level": 5)", R"("level": 101)"), "level out of range");
    }
    SECTION("unknown move") {
        expectTrainerError(withField(R"("level": 5 })", R"("level": 5, "moves": ["nope"] })"), "unknown move");
    }
    SECTION("unknown nature") {
        expectTrainerError(withField(R"("level": 5 })", R"("level": 5, "nature": "nope" })"), "unknown nature");
    }
    SECTION("unknown held item") {
        expectTrainerError(withField(R"("level": 5 })", R"("level": 5, "heldItem": "nope" })"), "unknown held item");
    }
    SECTION("empty party") {
        expectTrainerError(withField(R"([ { "species": "rattata", "level": 5 } ])", "[]"), "party size");
    }
    SECTION("party too large") {
        const std::string one = R"({ "species": "rattata", "level": 5 })";
        expectTrainerError(withField(one, one + "," + one + "," + one + "," + one + "," + one + "," + one + "," + one),
                           "party size");
    }
    SECTION("negative reward") {
        expectTrainerError(withField(R"("reward": 10)", R"("reward": -1)"), "reward");
        expectTrainerError(withField(R"("reward": 10,)", R"("reward": 10, "obedienceLevel": 0,)"), "obedienceLevel");
        expectTrainerError(withField(R"("reward": 10,)", R"("reward": 10, "obedienceLevel": 101,)"), "obedienceLevel");
    }
    SECTION("empty ai") {
        expectTrainerError(withField(R"("ai": "random")", R"("ai": "")"), "must not be empty");
    }
    SECTION("unknown bag item") {
        expectTrainerError(withField(R"("reward": 10,)", R"("reward": 10, "bag": {"nope": 1},)"), "unknown item");
    }
    SECTION("bag quantity out of range") {
        expectTrainerError(withField(R"("reward": 10,)", R"("reward": 10, "bag": {"potion": 0},)"), "invalid quantity");
    }
    SECTION("missing field") {
        expectTrainerError(withField(R"("class": "youngster", )", ""), "class");
    }
}

TEST_CASE("every shipped trainer can be built", "[trainer]") {
    auto game = createGameContext();
    for (const auto& data : game->data().allTrainers()) {
        INFO(data.id);
        Npc npc = game->trainerFactory().createNpc(data.id);
        CHECK(npc.party().size() == data.party.size());
        CHECK(npc.hasAblePokemon());
    }
}
