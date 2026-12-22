#include <catch2/catch_test_macros.hpp>

#include "Components.hpp"
#include "MemoryResourceProvider.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;

namespace {
struct Fixture {
    std::unique_ptr<IGameContext> game = [] {
        GameOptions options;
        options.randomSeed = 99;
        return createGameContext(options);
    }();
    IPokemonFactory& factory = game->pokemonFactory();

    Pokemon make(const std::string& species, int level, const std::string& nature = "hardy") {
        PokemonSpec spec;
        spec.speciesId = species;
        spec.level = level;
        spec.natureId = nature;
        spec.ivs = StatArray<int>{31, 31, 31, 31, 31, 31};
        return factory.create(spec);
    }
};
}

TEST_CASE("stats follow the standard formula", "[pokemon]") {
    Fixture f;
    Pokemon p = f.make("bulbasaur", 50);
    CHECK(p.maxHp() == 120);
    CHECK(p.hp() == 120);
    CHECK(p.stat(Stat::Attack) == 69);
    CHECK(p.stat(Stat::Speed) == 65);

    Pokemon adamant = f.make("bulbasaur", 50, "adamant");
    CHECK(adamant.stat(Stat::Attack) == 75);
    CHECK(adamant.stat(Stat::SpAttack) == 85 * 90 / 100);
    CHECK(adamant.stat(Stat::SpAttack) < p.stat(Stat::SpAttack));
}

TEST_CASE("factory defaults", "[pokemon]") {
    Fixture f;
    Pokemon p = f.factory.create("bulbasaur", 5);
    CHECK(p.species().id == "bulbasaur");
    CHECK(p.level() == 5);
    CHECK(p.experience() == f.game->data().growthRate("medium_slow").expForLevel(5));
    CHECK(p.moves().size() == 2);
    CHECK(p.moves()[0].moveId == "tackle");
    CHECK(p.moves()[0].pp == 35);
    CHECK(p.friendship() == 70);
    for (int iv : p.ivs()) {
        CHECK(iv >= 0);
        CHECK(iv <= 31);
    }

    Pokemon strong = f.factory.create("bulbasaur", 50);
    CHECK(strong.moves().size() == 4);
    CHECK(strong.moves()[2].moveId == "razor_leaf");
    CHECK(strong.moves()[3].moveId == "double_edge");
    CHECK_FALSE(strong.knowsMove("tackle"));
}

TEST_CASE("factory is deterministic with the same seed", "[pokemon]") {
    auto a = createGameContext(GameOptions{.randomSeed = 5});
    auto b = createGameContext(GameOptions{.randomSeed = 5});
    Pokemon pa = a->pokemonFactory().create("pikachu", 20);
    Pokemon pb = b->pokemonFactory().create("pikachu", 20);
    CHECK(pa.nature().id == pb.nature().id);
    CHECK(pa.ivs() == pb.ivs());
}

TEST_CASE("factory validates its input", "[pokemon]") {
    Fixture f;
    CHECK_THROWS_AS(f.factory.create("missingno", 5), DataError);
    CHECK_THROWS_AS(f.factory.create("pikachu", 0), std::invalid_argument);
    CHECK_THROWS_AS(f.factory.create("pikachu", 101), std::invalid_argument);

    PokemonSpec bad;
    bad.speciesId = "pikachu";
    bad.level = 5;
    bad.natureId = "nope";
    CHECK_THROWS_AS(f.factory.create(bad), DataError);

    bad.natureId = "hardy";
    bad.moves = std::vector<std::string>{"tackle", "growl", "bite", "ember", "scratch"};
    CHECK_THROWS_AS(f.factory.create(bad), std::invalid_argument);

    bad.moves = std::vector<std::string>{"nope"};
    CHECK_THROWS_AS(f.factory.create(bad), DataError);
}

TEST_CASE("damage, healing and fainting", "[pokemon]") {
    Fixture f;
    Pokemon p = f.make("pikachu", 20);
    const int max = p.maxHp();
    CHECK(p.takeDamage(10) == 10);
    CHECK(p.hp() == max - 10);
    CHECK(p.heal(1000) == 10);
    CHECK(p.hp() == max);
    CHECK(p.takeDamage(-5) == 0);

    CHECK(p.setStatus(Status::Burn));
    CHECK(p.takeDamage(max * 2) == max);
    CHECK(p.isFainted());
    CHECK(p.status() == Status::None);
    CHECK(p.heal(10) == 0);

    p.revive(max / 2);
    CHECK_FALSE(p.isFainted());
    CHECK(p.hp() == max / 2);
    p.restoreFully();
    CHECK(p.hp() == max);
}

TEST_CASE("status conditions and type immunities", "[pokemon]") {
    Fixture f;
    Pokemon rattata = f.make("rattata", 10);
    CHECK(rattata.setStatus(Status::Sleep, 3));
    CHECK(rattata.statusCounter() == 3);
    CHECK_FALSE(rattata.setStatus(Status::Burn));
    rattata.clearStatus();
    CHECK(rattata.setStatus(Status::Burn));

    CHECK_FALSE(f.make("charmander", 10).setStatus(Status::Burn));
    CHECK_FALSE(f.make("pikachu", 10).setStatus(Status::Paralysis));
    CHECK_FALSE(f.make("bulbasaur", 10).setStatus(Status::Poison));
    CHECK(f.make("bulbasaur", 10).setStatus(Status::Burn));
    CHECK_FALSE(f.make("rattata", 10).setStatus(Status::None));
}

TEST_CASE("moves learn replace and use pp", "[pokemon]") {
    Fixture f;
    Pokemon p = f.factory.create("charmander", 5);
    CHECK(p.moves().size() == 2);
    CHECK(p.learnMove("ember"));
    CHECK_FALSE(p.learnMove("ember"));
    CHECK(p.learnMove("bite"));
    CHECK_FALSE(p.hasFreeMoveSlot());
    CHECK_FALSE(p.learnMove("harden"));

    p.replaceMove(0, "harden");
    CHECK(p.moves()[0].moveId == "harden");
    CHECK_THROWS_AS(p.replaceMove(1, "harden"), std::invalid_argument);
    CHECK_THROWS_AS(p.replaceMove(9, "tackle"), std::out_of_range);
    CHECK_THROWS_AS(p.learnMove("nope"), DataError);

    const int max = p.moves()[1].maxPp;
    CHECK(p.usePp(1));
    CHECK(p.moves()[1].pp == max - 1);
    CHECK(p.restorePp(1, 10) == 1);
    for (int i = 0; i < max; ++i) CHECK(p.usePp(1));
    CHECK_FALSE(p.usePp(1));
}

TEST_CASE("experience level up and move learning", "[pokemon]") {
    Fixture f;
    Pokemon p = f.make("bulbasaur", 6);
    const int hpBefore = p.maxHp();
    CHECK(p.knowsMove("tackle"));
    CHECK_FALSE(p.knowsMove("vine_whip"));

    LevelUpResult none = p.gainExperience(0);
    CHECK(none.levelsGained == 0);

    LevelUpResult r = p.gainExperience(p.experienceForNextLevel());
    CHECK(r.levelsGained == 1);
    CHECK(r.newLevel == 7);
    CHECK(r.learnedMoves == std::vector<std::string>{"vine_whip"});
    CHECK(p.knowsMove("vine_whip"));
    CHECK(p.maxHp() > hpBefore);
    CHECK(p.hp() == p.maxHp());

    r = p.gainExperience(p.experienceForNextLevel());
    CHECK(r.learnedMoves.empty());
    r = p.gainExperience(p.experienceForNextLevel());
    CHECK(p.level() == 9);
    CHECK(r.learnedMoves == std::vector<std::string>{"poison_powder"});
    CHECK(p.moves().size() == 4);

    while (p.level() < 13) p.gainExperience(p.experienceForNextLevel());
    CHECK(p.pendingMoves() == std::vector<std::string>{"sleep_powder"});
    CHECK_FALSE(p.knowsMove("sleep_powder"));
    p.learnPendingMove("sleep_powder", 1);
    CHECK(p.moves()[1].moveId == "sleep_powder");
    CHECK(p.pendingMoves().empty());
    CHECK_THROWS_AS(p.learnPendingMove("sleep_powder", 1), std::invalid_argument);
}

TEST_CASE("multiple levels at once and the level cap", "[pokemon]") {
    Fixture f;
    Pokemon p = f.make("pikachu", 5);
    LevelUpResult r = p.gainExperience(1'000'000'000);
    CHECK(r.newLevel == 100);
    CHECK(r.levelsGained == 95);
    CHECK(p.experienceForNextLevel() == 0);
    CHECK(p.experience() == f.game->data().growthRate("medium_fast").expForLevel(100));
    CHECK(p.gainExperience(500).levelsGained == 0);
}

TEST_CASE("fainted pokemon stay fainted when leveling", "[pokemon]") {
    Fixture f;
    Pokemon p = f.make("pikachu", 5);
    p.takeDamage(1000);
    p.gainExperience(p.experienceForNextLevel());
    CHECK(p.level() == 6);
    CHECK(p.isFainted());
}

TEST_CASE("effort values are capped", "[pokemon]") {
    Fixture f;
    Pokemon p = f.make("pikachu", 50);
    const int before = p.stat(Stat::Speed);
    CHECK(p.addEv(Stat::Speed, 100) == 100);
    CHECK(p.addEv(Stat::Speed, 200) == 152);
    CHECK(p.evs()[index(Stat::Speed)] == 252);
    CHECK(p.addEv(Stat::Speed, 1) == 0);
    CHECK(p.stat(Stat::Speed) > before);
    CHECK(p.addEv(Stat::Attack, 252) == 252);
    CHECK(p.addEv(Stat::Defense, 252) == 6);
}

TEST_CASE("evolution by level and by item", "[pokemon]") {
    Fixture f;
    Pokemon ivy = f.make("bulbasaur", 15);
    CHECK_FALSE(ivy.levelEvolution().has_value());
    ivy.gainExperience(ivy.experienceForNextLevel());
    REQUIRE(ivy.levelEvolution().has_value());
    CHECK(*ivy.levelEvolution() == "ivysaur");

    const int oldMax = ivy.maxHp();
    ivy.takeDamage(10);
    ivy.evolveTo("ivysaur");
    CHECK(ivy.species().id == "ivysaur");
    CHECK(ivy.maxHp() > oldMax);
    CHECK(ivy.hp() == ivy.maxHp() - 10);
    CHECK_THROWS_AS(ivy.evolveTo("charizard"), std::invalid_argument);

    Pokemon pika = f.make("pikachu", 10);
    CHECK_FALSE(pika.levelEvolution().has_value());
    CHECK(pika.itemEvolution("thunder_stone") == std::optional<std::string>("raichu"));
    CHECK_FALSE(pika.itemEvolution("fire_stone").has_value());
}

TEST_CASE("snapshot and restore round trip", "[pokemon]") {
    Fixture f;
    Pokemon p = f.make("charmander", 15);
    p.setNickname("Blaze");
    p.takeDamage(5);
    p.setStatus(Status::Poison);
    p.usePp(0);
    p.setHeldItem("oran_berry");
    p.gainExperience(p.experienceForNextLevel() * 20);
    if (auto evo = p.levelEvolution()) p.evolveTo(*evo);

    Pokemon q = f.factory.restore(p.snapshot());
    CHECK(q.species().id == p.species().id);
    CHECK(q.nickname() == "Blaze");
    CHECK(q.level() == p.level());
    CHECK(q.experience() == p.experience());
    CHECK(q.hp() == p.hp());
    CHECK(q.status() == Status::Poison);
    CHECK(q.stats() == p.stats());
    CHECK(q.moves()[0].pp == p.moves()[0].pp);
    CHECK(q.heldItemId() == "oran_berry");

    PokemonState bad = p.snapshot();
    bad.experience = 0;
    CHECK_THROWS_AS(f.factory.restore(bad), std::invalid_argument);
    bad = p.snapshot();
    bad.hp = 9999;
    CHECK_THROWS_AS(f.factory.restore(bad), std::invalid_argument);
}

TEST_CASE("gender follows the species rule", "[pokemon][gender]") {
    auto game = createGameContext([] { GameOptions o; o.randomSeed = 7; return o; }());
    auto count = [&](const std::string& species, int total) {
        int males = 0;
        for (int i = 0; i < total; ++i) {
            PokemonSpec spec;
            spec.speciesId = species;
            spec.level = 5;
            males += game->pokemonFactory().create(spec).gender() == Gender::Male ? 1 : 0;
        }
        return males;
    };
    const int pikachuMales = count("pikachu", 300);
    CHECK(pikachuMales > 90);
    CHECK(pikachuMales < 210);
    const int snorlaxMales = count("snorlax", 300);
    CHECK(snorlaxMales > 230);
    CHECK(snorlaxMales < 300);
}

TEST_CASE("a spec can force the gender but only a valid one", "[pokemon][gender]") {
    auto game = createGameContext();
    PokemonSpec spec;
    spec.speciesId = "pikachu";
    spec.level = 5;
    spec.gender = Gender::Female;
    CHECK(game->pokemonFactory().create(spec).gender() == Gender::Female);
    spec.gender = Gender::Genderless;
    CHECK_THROWS_AS(game->pokemonFactory().create(spec), std::invalid_argument);
}

TEST_CASE("species can be genderless male only or female only", "[pokemon][gender]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    auto edit = [&](const std::string& species, const std::string& from, const std::string& to) {
        auto text = mem.files["species/" + species + ".json"];
        const auto pos = text.find(from);
        REQUIRE(pos != std::string::npos);
        text.replace(pos, from.size(), to);
        mem.files["species/" + species + ".json"] = text;
    };
    edit("pikachu", "\"malePercent\": 50", "\"genderless\": true");
    edit("eevee", "\"malePercent\": 87.5", "\"malePercent\": 0");
    edit("snorlax", "\"malePercent\": 87.5", "\"malePercent\": 100");
    auto data = createDataRepository(*core::createJsonService(), mem);
    auto random = createSeededRandom(3);
    auto factory = createPokemonFactory(*data, *random);
    for (int i = 0; i < 20; ++i) {
        CHECK(factory->create({"pikachu", 5}).gender() == Gender::Genderless);
        CHECK(factory->create({"eevee", 5}).gender() == Gender::Female);
        CHECK(factory->create({"snorlax", 5}).gender() == Gender::Male);
    }
    PokemonSpec bad{"eevee", 5};
    bad.gender = Gender::Male;
    CHECK_THROWS_AS(factory->create(bad), std::invalid_argument);
}

TEST_CASE("abilities come from the species list", "[pokemon][ability]") {
    Fixture f;
    CHECK(f.make("gastly", 5).abilityId() == "levitate");
    for (int i = 0; i < 40; ++i) {
        const std::string ability = f.make("rattata", 5).abilityId();
        CHECK((ability == "run_away" || ability == "limber"));
    }
    PokemonSpec spec;
    spec.speciesId = "snorlax";
    spec.level = 5;
    spec.abilityId = "sturdy";
    CHECK(f.factory.create(spec).abilityId() == "sturdy");
    spec.abilityId = "levitate";
    CHECK_THROWS_AS(f.factory.create(spec), std::invalid_argument);

    PokemonState state = f.make("pikachu", 5).snapshot();
    state.abilityId = "levitate";
    CHECK_THROWS_AS(f.factory.restore(state), std::invalid_argument);
}
