#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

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

}

namespace {
struct Fixture {
    std::unique_ptr<IGameContext> game = [] {
        GameOptions options;
        options.randomSeed = 3;
        return createGameContext(options);
    }();
    IItemService& items = game->itemService();

    const ItemData& item(const std::string& id) { return game->data().item(id); }

    Pokemon make(const std::string& species, int level) {
        PokemonSpec spec;
        spec.speciesId = species;
        spec.level = level;
        spec.natureId = "hardy";
        return game->pokemonFactory().create(spec);
    }
};
}

TEST_CASE("healing items restore hp only when useful", "[items]") {
    Fixture f;
    Pokemon p = f.make("pikachu", 20);
    const int max = p.maxHp();

    CHECK_FALSE(f.items.canUse(f.item("potion"), p));
    ItemUseResult none = f.items.use(f.item("potion"), p);
    CHECK_FALSE(none.used);
    REQUIRE(none.messages.size() == 1);
    CHECK_THAT(none.messages[0], ContainsSubstring("any effect"));

    p.takeDamage(max - 5);
    ItemUseResult r = f.items.use(f.item("potion"), p);
    CHECK(r.used);
    CHECK(p.hp() == 25);
    CHECK_THAT(r.messages[0], ContainsSubstring("Pikachu recovered 20 HP"));

    f.items.use(f.item("max_potion"), p);
    CHECK(p.hp() == max);

    p.takeDamage(max);
    CHECK_FALSE(f.items.canUse(f.item("potion"), p));
    CHECK_FALSE(f.items.canUse(f.item("full_restore"), p));
}

TEST_CASE("nickname is used in messages", "[items]") {
    Fixture f;
    Pokemon p = f.make("pikachu", 20);
    p.setNickname("Sparky");
    p.takeDamage(30);
    ItemUseResult r = f.items.use(f.item("hyper_potion"), p);
    CHECK_THAT(r.messages[0], ContainsSubstring("Sparky"));
}

TEST_CASE("status cures", "[items]") {
    Fixture f;
    Pokemon p = f.make("rattata", 10);

    CHECK_FALSE(f.items.canUse(f.item("full_heal"), p));
    p.setStatus(Status::Burn);
    CHECK_FALSE(f.items.canUse(f.item("antidote"), p));
    CHECK(f.items.canUse(f.item("burn_heal"), p));
    CHECK(f.items.use(f.item("burn_heal"), p).used);
    CHECK(p.status() == Status::None);

    p.setStatus(Status::BadPoison);
    CHECK(f.items.canUse(f.item("antidote"), p));
    f.items.use(f.item("antidote"), p);
    CHECK(p.status() == Status::None);

    p.setStatus(Status::Sleep, 2);
    CHECK(f.items.use(f.item("full_heal"), p).used);
    CHECK(p.status() == Status::None);

    p.takeDamage(10);
    p.setStatus(Status::Paralysis);
    ItemUseResult r = f.items.use(f.item("full_restore"), p);
    CHECK(r.used);
    CHECK(r.messages.size() == 2);
    CHECK(p.hp() == p.maxHp());
    CHECK(p.status() == Status::None);
}

TEST_CASE("revive items only work on fainted pokemon", "[items]") {
    Fixture f;
    Pokemon p = f.make("pikachu", 30);
    CHECK_FALSE(f.items.canUse(f.item("revive"), p));

    p.takeDamage(10000);
    CHECK(f.items.use(f.item("revive"), p).used);
    CHECK(p.hp() == p.maxHp() / 2);

    p.takeDamage(10000);
    f.items.use(f.item("max_revive"), p);
    CHECK(p.hp() == p.maxHp());
}

TEST_CASE("pp restoring items", "[items]") {
    Fixture f;
    Pokemon p = f.make("charmander", 10);
    p.usePp(0);
    p.usePp(0);
    p.usePp(1);
    const int max0 = p.moves()[0].maxPp;

    CHECK_FALSE(f.items.canUse(f.item("ether"), p));
    ItemUseContext second;
    second.moveSlot = 1;
    CHECK(f.items.canUse(f.item("ether"), p, second));
    ItemUseContext outOfRange;
    outOfRange.moveSlot = 9;
    CHECK_FALSE(f.items.canUse(f.item("ether"), p, outOfRange));

    ItemUseContext first;
    first.moveSlot = 0;
    ItemUseResult r = f.items.use(f.item("ether"), p, first);
    CHECK(r.used);
    CHECK(p.moves()[0].pp == max0);
    CHECK_THAT(r.messages[0], ContainsSubstring("Scratch recovered 2 PP"));

    p.usePp(0);
    p.usePp(2);
    CHECK(f.items.use(f.item("elixir"), p).used);
    for (const auto& slot : p.moves()) CHECK(slot.pp == slot.maxPp);
    CHECK_FALSE(f.items.canUse(f.item("elixir"), p));
}

TEST_CASE("rare candy raises the level and teaches moves", "[items]") {
    Fixture f;
    Pokemon p = f.make("bulbasaur", 6);
    ItemUseResult r = f.items.use(f.item("rare_candy"), p);
    CHECK(r.used);
    CHECK(p.level() == 7);
    REQUIRE(r.levelUp.has_value());
    CHECK(r.levelUp->learnedMoves == std::vector<std::string>{"vine_whip"});
    CHECK(r.messages.size() == 2);

    Pokemon top = f.make("bulbasaur", 100);
    CHECK_FALSE(f.items.canUse(f.item("rare_candy"), top));

    Pokemon fainted = f.make("bulbasaur", 10);
    fainted.takeDamage(1000);
    CHECK_FALSE(f.items.canUse(f.item("rare_candy"), fainted));
}

TEST_CASE("evolution stones", "[items]") {
    Fixture f;
    Pokemon pikachu = f.make("pikachu", 20);
    CHECK_FALSE(f.items.canUse(f.item("fire_stone"), pikachu));
    CHECK(f.items.canUse(f.item("thunder_stone"), pikachu));

    ItemUseResult r = f.items.use(f.item("thunder_stone"), pikachu);
    CHECK(r.used);
    CHECK(r.evolvedInto == std::optional<std::string>("raichu"));
    CHECK(pikachu.species().id == "raichu");
    CHECK_THAT(r.messages[0], ContainsSubstring("evolved into Raichu"));

    CHECK_FALSE(f.items.canUse(f.item("thunder_stone"), f.make("bulbasaur", 20)));
}

TEST_CASE("technical machines", "[items]") {
    Fixture f;
    Pokemon p = f.make("pikachu", 4);
    CHECK(p.moves().size() == 2);
    CHECK(f.items.use(f.item("tm_thunderbolt"), p).used);
    CHECK(p.knowsMove("thunderbolt"));
    CHECK_FALSE(f.items.canUse(f.item("tm_thunderbolt"), p));

    Pokemon full = f.make("bulbasaur", 20);
    REQUIRE(full.moves().size() == 4);
    CHECK_FALSE(f.items.canUse(f.item("tm_thunderbolt"), full));
    CHECK_FALSE(full.canLearnByMachine("thunderbolt"));
    CHECK(full.canLearnByMachine("solar_beam"));
    CHECK_FALSE(full.knowsMove("solar_beam"));
    CHECK_FALSE(f.items.canUse(f.item("tm_solar_beam"), full));
    ItemUseContext replace;
    replace.replaceMoveSlot = 0;
    CHECK(f.items.use(f.item("tm_solar_beam"), full, replace).used);
    CHECK(full.moves()[0].moveId == "solar_beam");
}

TEST_CASE("species list the machines they can learn", "[items]") {
    Fixture f;
    const auto& machines = f.game->data().species("pikachu").machineMoves;
    CHECK(std::find(machines.begin(), machines.end(), "thunderbolt") != machines.end());
    CHECK(std::find(machines.begin(), machines.end(), "solar_beam") == machines.end());
}

TEST_CASE("machine lists are validated", "[items]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string original = mem.files["species/pikachu.json"];
    auto attempt = [&](const std::string& to) {
        mem.files["species/pikachu.json"] = replaceOnce(original, "\"machines\": [", to);
        return load(mem);
    };
    CHECK_THROWS_WITH(attempt("\"machines\": [\"nothing\","), ContainsSubstring("unknown move"));
    CHECK_THROWS_WITH(attempt("\"machines\": [\"tackle\","), ContainsSubstring("no TM or HM"));
    CHECK_THROWS_WITH(attempt("\"machines\": [\"thunderbolt\","), ContainsSubstring("duplicate machine"));
}

TEST_CASE("hidden machines are never consumed and their moves cannot be forgotten", "[items]") {
    Fixture f;
    CHECK(f.item("hm_cut").category == ItemCategory::HiddenMachine);
    CHECK(f.item("tm_toxic").category == ItemCategory::Machine);
    CHECK(f.game->data().move("cut").hm);
    CHECK_FALSE(f.game->data().move("toxic").hm);

    Bag bag(f.game->data());
    bag.add("hm_cut", 1);
    bag.add("tm_toxic", 1);
    Pokemon p = f.make("bulbasaur", 20);
    REQUIRE(p.moves().size() == 4);
    ItemUseContext replace;
    replace.replaceMoveSlot = 0;
    CHECK(f.items.useFromBag(bag, "hm_cut", p, replace).used);
    CHECK(p.knowsMove("cut"));
    CHECK(bag.count("hm_cut") == 1);
    CHECK_FALSE(p.canForgetMove(0));

    CHECK_FALSE(f.items.canUse(f.item("tm_toxic"), p, replace));
    CHECK_THROWS_AS(p.replaceMove(0, "toxic"), std::invalid_argument);
    replace.replaceMoveSlot = 1;
    CHECK(f.items.useFromBag(bag, "tm_toxic", p, replace).used);
    CHECK(bag.count("tm_toxic") == 0);
    CHECK(p.moves()[0].moveId == "cut");
}

TEST_CASE("balls and key items cannot be used on a pokemon", "[items]") {
    Fixture f;
    Pokemon p = f.make("pikachu", 10);
    p.takeDamage(5);
    CHECK_FALSE(f.items.canUse(f.item("poke_ball"), p));
    CHECK_FALSE(f.items.use(f.item("poke_ball"), p).used);
    CHECK_FALSE(f.items.canUse(f.item("bicycle"), p));
}

TEST_CASE("using from the bag consumes only on success", "[items]") {
    Fixture f;
    Bag bag(f.game->data());
    bag.add("potion", 2);
    Pokemon p = f.make("pikachu", 20);

    ItemUseResult wasted = f.items.useFromBag(bag, "potion", p);
    CHECK_FALSE(wasted.used);
    CHECK(bag.count("potion") == 2);

    p.takeDamage(10);
    CHECK(f.items.useFromBag(bag, "potion", p).used);
    CHECK(bag.count("potion") == 1);

    ItemUseResult missing = f.items.useFromBag(bag, "revive", p);
    CHECK_FALSE(missing.used);
    CHECK_THAT(missing.messages[0], ContainsSubstring("none left"));

    CHECK_THROWS_AS(f.items.useFromBag(bag, "nope", p), DataError);
}

TEST_CASE("messages follow the selected language", "[items]") {
    Fixture f;
    f.game->localization().setLanguage("it");
    Pokemon p = f.make("pikachu", 20);
    p.takeDamage(30);
    ItemUseResult r = f.items.use(f.item("potion"), p);
    CHECK_THAT(r.messages[0], ContainsSubstring("PS"));
}
