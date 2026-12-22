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

Pokemon make(IGameContext& game, std::string_view species, int level, std::vector<std::string> moves = {}) {
    PokemonSpec spec;
    spec.speciesId = species;
    spec.level = level;
    if (!moves.empty()) spec.moves = std::move(moves);
    return game.pokemonFactory().create(spec);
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

TEST_CASE("a vitamin adds effort values up to its limit", "[collection]") {
    auto game = createGameContext();
    Pokemon p = make(*game, "rattata", 20);
    Bag bag(game->data());
    bag.add("protein", 20);
    int uses = 0;
    while (game->itemService().useFromBag(bag, "protein", p).used) ++uses;
    CHECK(uses == 10);
    CHECK(p.ev(Stat::Attack) == 100);
    CHECK(bag.count("protein") == 10);
    const auto refused = game->itemService().useFromBag(bag, "protein", p);
    CHECK_FALSE(refused.used);
    CHECK(bag.count("protein") == 10);
}

TEST_CASE("a vitamin stops at the total effort value limit", "[collection]") {
    auto game = createGameContext();
    Pokemon p = make(*game, "rattata", 20);
    p.addEv(Stat::Speed, 252);
    p.addEv(Stat::Defense, 252);
    p.addEv(Stat::Hp, 6);
    Bag bag(game->data());
    bag.add("protein", 1);
    CHECK_FALSE(game->itemService().useFromBag(bag, "protein", p).used);
    CHECK(p.totalEvs() == 510);
}

TEST_CASE("pp up raises the maximum pp of one move up to three times", "[collection]") {
    auto game = createGameContext();
    Pokemon p = make(*game, "rattata", 20, {"tackle", "growl"});
    const int base = p.moves()[0].maxPp;
    Bag bag(game->data());
    bag.add("pp_up", 5);
    ItemUseContext context;
    CHECK_FALSE(game->itemService().useFromBag(bag, "pp_up", p).used);
    context.moveSlot = 0;
    for (int i = 1; i <= 3; ++i) {
        const auto result = game->itemService().useFromBag(bag, "pp_up", p, context);
        REQUIRE(result.used);
        CHECK(p.moves()[0].maxPp == base + base * 20 / 100 * i);
    }
    CHECK(p.moves()[0].pp == p.moves()[0].maxPp);
    CHECK_FALSE(game->itemService().useFromBag(bag, "pp_up", p, context).used);
    CHECK(bag.count("pp_up") == 2);
    CHECK(p.moves()[1].maxPp == game->data().move("growl").pp);
}

TEST_CASE("pp ups and shiny survive a save", "[collection]") {
    auto game = createGameContext();
    PokemonSpec spec;
    spec.speciesId = "rattata";
    spec.level = 20;
    spec.moves = std::vector<std::string>{"tackle"};
    spec.shiny = true;
    Pokemon p = game->pokemonFactory().create(spec);
    p.raiseMaxPp(0, 3, 20);
    Player player = game->trainerFactory().createPlayer("red", "Red");
    player.receivePokemon(std::move(p));
    const Player loaded = game->saveService().deserialize(game->saveService().serialize(player));
    CHECK(loaded.party()[0].shiny());
    CHECK(loaded.party()[0].moves()[0].ppUps == 1);
    CHECK(loaded.party()[0].moves()[0].maxPp == player.party()[0].moves()[0].maxPp);
}

TEST_CASE("shiny odds come from the configuration", "[collection]") {
    auto game = createGameContext();
    for (int i = 0; i < 50; ++i) CHECK_FALSE(make(*game, "pikachu", 5).shiny());

    const auto dir = std::filesystem::temp_directory_path() / "pokelib_shiny_override";
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir / "config");
    auto mem = MemoryResourceProvider::fromEmbedded();
    std::ofstream(dir / "config" / "game.json")
        << replaceOnce(mem.files["config/game.json"], "\"maxLevel\": 100", "\"maxLevel\": 100,\n  \"shinyOdds\": 2");
    GameOptions options;
    options.dataOverrideDirectory = dir;
    options.randomSeed = 3;
    auto odd = createGameContext(options);
    int shiny = 0;
    for (int i = 0; i < 200; ++i) shiny += make(*odd, "pikachu", 5).shiny() ? 1 : 0;
    CHECK(shiny > 40);
    CHECK(shiny < 160);

    PokemonSpec never;
    never.speciesId = "pikachu";
    never.level = 5;
    never.shiny = false;
    for (int i = 0; i < 20; ++i) CHECK_FALSE(odd->pokemonFactory().create(never).shiny());
    std::filesystem::remove_all(dir);
}

TEST_CASE("a pokemon can relearn the moves it skipped", "[collection]") {
    auto game = createGameContext();
    Pokemon p = make(*game, "charmander", 20, {"scratch"});
    const auto moves = p.relearnableMoves();
    REQUIRE_FALSE(moves.empty());
    for (const auto& move : moves) {
        CHECK_FALSE(p.knowsMove(move));
        CHECK(game->data().move(move).id == move);
    }
    CHECK(std::find(moves.begin(), moves.end(), "scratch") == moves.end());
    Pokemon fresh = make(*game, "charmander", 1);
    const auto early = fresh.relearnableMoves();
    CHECK(early.size() + fresh.moves().size() <= moves.size() + 1 + p.moves().size());
    CHECK(p.learnMove(moves.front()));
    CHECK(p.relearnableMoves().size() == moves.size() - 1);
}

TEST_CASE("the new item effects and shiny odds are validated", "[collection]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string protein = mem.files["items/protein.json"];
    mem.files["items/protein.json"] = replaceOnce(protein, "\"attack\"", "\"luck\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown stat"));
    mem.files["items/protein.json"] = replaceOnce(protein, "\"limit\": 100", "\"limit\": 900");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("addEv limit"));
    mem.files["items/protein.json"] = replaceOnce(protein, "\"amount\": 10", "\"amount\": 0");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("addEv amount"));
    mem.files["items/protein.json"] = protein;

    const std::string ppUp = mem.files["items/pp_up.json"];
    mem.files["items/pp_up.json"] = replaceOnce(ppUp, "\"type\": \"raisePp\"", "\"type\": \"raisePp\",\n      \"percent\": 0");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("raisePp percent"));
    mem.files["items/pp_up.json"] = replaceOnce(ppUp, "\"type\": \"raisePp\"", "\"type\": \"raisePp\",\n      \"maxUps\": 0");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("raisePp maxUps"));
    mem.files["items/pp_up.json"] = ppUp;

    mem.files["config/game.json"] = replaceOnce(mem.files["config/game.json"], "\"maxLevel\": 100", "\"maxLevel\": 100,\n  \"shinyOdds\": -1");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("shinyOdds"));
}

TEST_CASE("species carry height and weight for the pokedex", "[collection]") {
    auto game = createGameContext();
    CHECK(game->data().species("snorlax").heightDm == 21);
    CHECK(game->data().species("snorlax").weightHg == 4600);
    for (const auto& species : game->data().allSpecies()) {
        INFO(species.id);
        CHECK(species.heightDm > 0);
        CHECK(species.weightHg > 0);
    }

    auto mem = MemoryResourceProvider::fromEmbedded();
    mem.files["species/snorlax.json"] = replaceOnce(mem.files["species/snorlax.json"], "\"heightDm\": 21", "\"heightDm\": -1");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("height and weight"));
}

TEST_CASE("a regional form is just another species", "[collection]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    std::string form = mem.files["species/vulpix.json"];
    form = replaceOnce(form, "\"id\": \"vulpix\"", "\"id\": \"vulpix_snow\"");
    form = replaceOnce(form, "\"dex\": 37", "\"dex\": 937");
    form = replaceOnce(form, "\"fire\"", "\"ice\"");
    mem.files["species/vulpix_snow.json"] = form;
    auto data = load(mem);
    CHECK(data->species("vulpix_snow").dexNumber == 937);
    CHECK(data->species("vulpix").types != data->species("vulpix_snow").types);
}

TEST_CASE("pending moves survive a save", "[collection]") {
    auto game = createGameContext();
    Pokemon p = make(*game, "charmander", 6, {"scratch", "growl", "tackle", "leer"});
    p.gainExperience(game->data().growthRate(p.species().growthRateId).expForLevel(7) - p.experience());
    Player player = game->trainerFactory().createPlayer("red", "Red");
    player.receivePokemon(std::move(p));
    const auto pending = player.party()[0].pendingMoves();
    REQUIRE_FALSE(pending.empty());
    const Player loaded = game->saveService().deserialize(game->saveService().serialize(player));
    CHECK(loaded.party()[0].pendingMoves() == pending);
}

TEST_CASE("a save with an unknown pending move is rejected", "[collection]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("red", "Red");
    player.receivePokemon(make(*game, "charmander", 6));
    std::string text = game->saveService().serialize(player);
    const auto pos = text.find("\"pendingMoves\": []");
    REQUIRE(pos != std::string::npos);
    text.replace(pos, 18, "\"pendingMoves\": [\"nope\"]");
    CHECK_THROWS_AS(game->saveService().deserialize(text), SaveError);
}
