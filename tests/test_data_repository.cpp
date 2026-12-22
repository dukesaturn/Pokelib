#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include "MemoryResourceProvider.hpp"
#include "Components.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {
std::unique_ptr<IDataRepository> load(const core::IResourceProvider& res) {
    return createDataRepository(*core::createJsonService(), res);
}
}

TEST_CASE("loads the embedded data", "[data]") {
    auto repo = load(*core::createEmbeddedResourceProvider());

    SECTION("types") {
        const auto& t = repo->types();
        CHECK(t.size() == 18);
        CHECK(t.effectiveness("fire", "grass") == 2.0f);
        CHECK(t.effectiveness("water", "fire") == 2.0f);
        CHECK(t.effectiveness("fire", "water") == 0.5f);
        CHECK(t.effectiveness("normal", "ghost") == 0.0f);
        CHECK(t.effectiveness("ground", "flying") == 0.0f);
        CHECK(t.effectiveness("dragon", "fairy") == 0.0f);
        CHECK(t.effectiveness("normal", "normal") == 1.0f);
        CHECK(t.effectiveness(*t.indexOf("electric"), *t.indexOf("water")) == 2.0f);
        CHECK_THROWS_AS(t.effectiveness("fire", "nope"), std::out_of_range);
    }

    SECTION("natures") {
        CHECK(repo->natures().size() == 25);
        const auto& adamant = repo->nature("adamant");
        CHECK(adamant.increase == Stat::Attack);
        CHECK(adamant.decrease == Stat::SpAttack);
        CHECK(adamant.modifierPercent(Stat::Attack, repo->gameConfig()) == 110);
        CHECK(adamant.modifierPercent(Stat::SpAttack, repo->gameConfig()) == 90);
        CHECK(adamant.modifierPercent(Stat::Speed, repo->gameConfig()) == 100);
        CHECK(repo->nature("hardy").isNeutral());
        CHECK(repo->nature("timid").increase == Stat::Speed);
        CHECK(repo->nature("modest").increase == Stat::SpAttack);
        CHECK(repo->nature("calm").decrease == Stat::Attack);
        CHECK_FALSE(repo->findNature("nope"));
        CHECK_THROWS_AS(repo->nature("nope"), DataError);
    }

    SECTION("growth curves") {
        CHECK(repo->growthRates().size() == 6);
        auto exp100 = [&](std::string_view id) { return repo->growthRate(id).expForLevel(100); };
        CHECK(exp100("fast") == 800000);
        CHECK(exp100("medium_fast") == 1000000);
        CHECK(exp100("medium_slow") == 1059860);
        CHECK(exp100("slow") == 1250000);
        CHECK(exp100("erratic") == 600000);
        CHECK(exp100("fluctuating") == 1640000);

        const auto& mf = repo->growthRate("medium_fast");
        CHECK(mf.maxLevel() == 100);
        CHECK(mf.expForLevel(1) == 0);
        CHECK(mf.expForLevel(10) == 1000);
        CHECK(mf.levelForExp(0) == 1);
        CHECK(mf.levelForExp(999) == 9);
        CHECK(mf.levelForExp(1000) == 10);
        CHECK(mf.levelForExp(99'999'999) == 100);
        CHECK_THROWS_AS(mf.expForLevel(0), std::out_of_range);
        CHECK_THROWS_AS(mf.expForLevel(101), std::out_of_range);
        CHECK_THROWS_AS(repo->growthRate("nope"), DataError);
    }

    SECTION("moves") {
        CHECK(repo->allMoves().size() == 235);
        const MoveData& ember = repo->move("ember");
        CHECK(ember.category == MoveCategory::Special);
        CHECK(ember.power == 40);
        CHECK(ember.type == *repo->types().indexOf("fire"));
        REQUIRE(ember.effects.size() == 1);
        const auto& burn = std::get<InflictStatusEffect>(ember.effects[0]);
        CHECK(burn.status == Status::Burn);
        CHECK(burn.chancePercent == 10);
        CHECK(burn.target == EffectTarget::Target);

        CHECK(repo->move("quick_attack").priority == 1);
        CHECK(repo->move("recover").neverMisses());
        const auto& swords = std::get<StatStageEffect>(repo->move("swords_dance").effects[0]);
        CHECK(swords.stat == StageStat::Attack);
        CHECK(swords.stages == 2);
        CHECK(swords.target == EffectTarget::Self);
        CHECK(std::holds_alternative<DrainEffect>(repo->move("absorb").effects[0]));
        CHECK(std::holds_alternative<RecoilEffect>(repo->move("double_edge").effects[0]));
        CHECK(std::holds_alternative<FlinchEffect>(repo->move("bite").effects[0]));
        const MoveData& struggle = repo->move(repo->battleConfig().struggleMove);
        CHECK(struggle.typeless);
        CHECK(struggle.neverMisses());
        CHECK(std::get<RecoilMaxHpEffect>(struggle.effects[0]).percentOfMaxHp == 25);
        CHECK_FALSE(repo->findMove("nope"));
        CHECK_THROWS_AS(repo->move("nope"), DataError);
    }

    SECTION("items") {
        CHECK(repo->allItems().size() == 64);
        const ItemData& potion = repo->item("potion");
        CHECK(potion.category == ItemCategory::Medicine);
        CHECK(potion.price == 200);
        CHECK(potion.maxStack == repo->gameConfig().maxItemStack);
        CHECK(std::get<HealHpEffect>(potion.effects[0]).amount == 20);
        CHECK(std::get<HealHpEffect>(repo->item("max_potion").effects[0]).full);
        CHECK(repo->item("full_restore").effects.size() == 2);
        CHECK_FALSE(std::get<CureStatusEffect>(repo->item("full_heal").effects[0]).status.has_value());
        CHECK(std::get<CureStatusEffect>(repo->item("antidote").effects[0]).status == Status::Poison);
        CHECK(std::get<ReviveEffect>(repo->item("revive").effects[0]).percentOfMaxHp == 50);
        CHECK(std::get<RestorePpEffect>(repo->item("elixir").effects[0]).allMoves);
        CHECK(std::get<CatchEffect>(repo->item("great_ball").effects[0]).multiplier == 1.5);
        CHECK(std::get<CatchEffect>(repo->item("master_ball").effects[0]).guaranteed);
        CHECK(std::get<TeachMoveEffect>(repo->item("tm_thunderbolt").effects[0]).moveId == "thunderbolt");
        CHECK(repo->item("bicycle").maxStack == 1);
        CHECK(repo->item("bicycle").effects.empty());
        CHECK_FALSE(repo->findItem("nope"));
        CHECK_THROWS_AS(repo->item("nope"), DataError);
    }

    SECTION("species") {
        CHECK(repo->allSpecies().size() == 157);
        CHECK(repo->allSpecies().front().id == "bulbasaur");
        CHECK(repo->allSpecies().back().formOf == "castform");

        const SpeciesData& zard = repo->species("charizard");
        CHECK(zard.dexNumber == 6);
        CHECK(zard.types.size() == 2);
        CHECK(zard.baseStats[index(Stat::SpAttack)] == 109);
        CHECK(zard.evYield[index(Stat::SpAttack)] == 3);
        CHECK(repo->findSpeciesByDex(25)->get().id == "pikachu");
        CHECK_FALSE(repo->findSpeciesByDex(999));
        CHECK_THROWS_AS(repo->species("nope"), DataError);

        const SpeciesData& pikachu = repo->species("pikachu");
        REQUIRE(pikachu.evolutions.size() == 1);
        CHECK(pikachu.evolutions[0].trigger == EvolutionTrigger::Item);
        CHECK(pikachu.evolutions[0].itemId == "thunder_stone");
        CHECK(repo->species("bulbasaur").evolutions[0].level == 16);

        for (const auto& s : repo->allSpecies()) {
            CHECK(std::is_sorted(s.learnset.begin(), s.learnset.end(),
                                 [](const auto& a, const auto& b) { return a.level < b.level; }));
            for (const auto& l : s.learnset) CHECK(repo->findMove(l.moveId).has_value());
        }
    }

    SECTION("status immunities") {
        const auto& im = repo->battleConfig().statusImmuneTypes;
        CHECK(im.at(Status::Burn) == std::vector<std::size_t>{*repo->types().indexOf("fire")});
        CHECK(im.at(Status::Poison).size() == 2);
    }

    SECTION("configs") {
        CHECK(repo->gameConfig().maxPartySize == 6);
        CHECK(repo->gameConfig().maxMoves == 4);
        CHECK(repo->gameConfig().maxEvTotal == 510);
        CHECK(repo->battleConfig().stabMultiplier == 1.5);
        CHECK(repo->battleConfig().criticalStageDenominators.size() == 4);
    }
}

TEST_CASE("validation rejects invalid data", "[data]") {
    auto mem = MemoryResourceProvider::fromEmbedded();

    SECTION("missing file") {
        mem.files.erase("config/game.json");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("missing data file: config/game.json"));
    }
    SECTION("malformed JSON names the file") {
        mem.files["config/battle.json"] = "{ broken";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("config/battle.json"));
    }
    SECTION("unknown struggle move") {
        auto text = mem.files["config/battle.json"];
        const auto pos = text.find("\"struggle\"");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 10, "\"nowhere\"");
        mem.files["config/battle.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("struggleMove 'nowhere'"));
    }
    SECTION("invalid ai switch chance") {
        auto text = mem.files["config/battle.json"];
        const auto pos = text.find("\"aiSwitchChancePercent\": 50");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 27, "\"aiSwitchChancePercent\": 150");
        mem.files["config/battle.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("aiSwitchChancePercent"));
    }
    SECTION("invalid ai heal threshold") {
        auto text = mem.files["config/battle.json"];
        const auto pos = text.find("\"aiHealBelowPercent\": 33");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 24, "\"aiHealBelowPercent\": 133");
        mem.files["config/battle.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("aiHealBelowPercent"));
    }
    SECTION("invalid active pokemon count") {
        auto text = mem.files["config/battle.json"];
        const auto pos = text.find("\"activePerSide\": 1");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 18, "\"activePerSide\": 0");
        mem.files["config/battle.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("activePerSide"));
    }
    SECTION("invalid spread multiplier") {
        auto text = mem.files["config/battle.json"];
        const auto pos = text.find("\"spreadDamageMultiplier\": 0.75");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 30, "\"spreadDamageMultiplier\": 1.5");
        mem.files["config/battle.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("spreadDamageMultiplier"));
    }
    SECTION("unknown move target") {
        auto text = mem.files["moves/earthquake.json"];
        const auto pos = text.find("allOthers");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 9, "everyone");
        mem.files["moves/earthquake.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown move target 'everyone'"));
    }
    SECTION("unknown weather in a move") {
        auto text = mem.files["moves/rain_dance.json"];
        const auto pos = text.find("\"rain\"");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 6, "\"fog\"");
        mem.files["moves/rain_dance.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown weather 'fog'"));
    }
    SECTION("weather without duration") {
        auto text = mem.files["config/battle.json"];
        const auto pos = text.find("\"turns\": 5");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 10, "\"turns\": 0");
        mem.files["config/battle.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("at least 1 turn"));
    }
    SECTION("unknown held trigger") {
        auto text = mem.files["items/oran_berry.json"];
        const auto pos = text.find("hpBelow");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 7, "someday");
        mem.files["items/oran_berry.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown held trigger 'someday'"));
    }
    SECTION("held trigger without effects") {
        mem.files["items/leftovers.json"] =
            R"({"id":"leftovers","category":"battle","price":1,"held":{"trigger":"status"}})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("needs item effects"));
    }
    SECTION("held item that does nothing") {
        mem.files["items/leftovers.json"] = R"({"id":"leftovers","category":"battle","price":1,"held":{}})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("a trigger, a boost, shareExperience or a battle modifier"));
    }
    SECTION("hidden machine teaching a normal move") {
        mem.files["items/hm_cut.json"] =
            R"({"id":"hm_cut","category":"hiddenMachine","price":0,"effects":[{"type":"teachMove","move":"tackle"}]})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("must teach an HM move"));
    }
    SECTION("technical machine teaching an HM move") {
        mem.files["items/tm_toxic.json"] =
            R"({"id":"tm_toxic","category":"machine","price":1,"effects":[{"type":"teachMove","move":"cut"}]})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("cannot teach the HM move 'cut'"));
    }
    SECTION("species with an unknown ability") {
        auto text = mem.files["species/pikachu.json"];
        const auto pos = text.find("\"static\"");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 8, "\"telepathy\"");
        mem.files["species/pikachu.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown ability 'telepathy'"));
    }
    SECTION("trainer with an ability its species cannot have") {
        auto text = mem.files["trainers/rival_blue.json"];
        const auto pos = text.find("\"keen_eye\"");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 10, "\"levitate\"");
        mem.files["trainers/rival_blue.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("cannot have the ability 'levitate'"));
    }
    SECTION("trainer with an impossible gender") {
        auto text = mem.files["trainers/rival_blue.json"];
        const auto pos = text.find("\"male\"", text.find("\"party\""));
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 6, "\"genderless\"");
        mem.files["trainers/rival_blue.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("cannot be genderless"));
    }
    SECTION("ability effect with an unknown type") {
        mem.files["abilities/levitate.json"] = R"({"id":"levitate","effects":[{"type":"flying"}]})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown ability effect type 'flying'"));
    }
    SECTION("genderless trainer") {
        auto text = mem.files["trainers/rival_blue.json"];
        const auto pos = text.find("\"gender\": \"male\"");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 16, "\"gender\": \"genderless\"");
        mem.files["trainers/rival_blue.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("use male or female"));
    }
    SECTION("unknown trainer gender") {
        auto text = mem.files["trainers/rival_blue.json"];
        const auto pos = text.find("\"gender\": \"male\"");
        REQUIRE(pos != std::string::npos);
        text.replace(pos, 16, "\"gender\": \"robot\"");
        mem.files["trainers/rival_blue.json"] = text;
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown trainer gender 'robot'"));
    }
    SECTION("missing required key") {
        mem.files["config/game.json"] = "{}";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("missing key 'maxPartySize'"));
    }
    SECTION("unknown type in the effectiveness table") {
        mem.files["config/types.json"] =
            R"({"types":[{"id":"a"}],"effectiveness":{"a":{"zzz":2}}})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown defending type 'zzz'"));
    }
    SECTION("duplicate types") {
        mem.files["config/types.json"] =
            R"({"types":[{"id":"a"},{"id":"a"}],"effectiveness":{}})";
        CHECK_THROWS_AS(load(mem), DataError);
    }
    SECTION("nature with unknown stat") {
        mem.files["config/natures.json"] =
            R"({"natures":[{"id":"x","increase":"foo","decrease":"attack"}]})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown stat 'foo'"));
    }
    SECTION("nature with only increase") {
        mem.files["config/natures.json"] = R"({"natures":[{"id":"x","increase":"attack"}]})";
        CHECK_THROWS_AS(load(mem), DataError);
    }
    SECTION("non-increasing curve") {
        mem.files["config/growth_rates.json"] =
            R"({"growthRates":[{"id":"x","exp":[0,10,5]}]})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("strictly increasing"));
    }
    SECTION("curve not starting at 0") {
        mem.files["config/growth_rates.json"] = R"({"growthRates":[{"id":"x","exp":[1,10]}]})";
        CHECK_THROWS_AS(load(mem), DataError);
    }
    SECTION("move with an unknown type") {
        mem.files["moves/tackle.json"] =
            R"({"id":"tackle","type":"zzz","category":"physical","power":40,"accuracy":100,"pp":35})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown type 'zzz'"));
    }
    SECTION("move with an unknown effect") {
        mem.files["moves/tackle.json"] =
            R"({"id":"tackle","type":"normal","category":"physical","power":40,"accuracy":100,"pp":35,"effects":[{"type":"explode"}]})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown effect type 'explode'"));
    }
    SECTION("move with invalid accuracy") {
        mem.files["moves/tackle.json"] =
            R"({"id":"tackle","type":"normal","category":"physical","power":40,"accuracy":150,"pp":35})";
        CHECK_THROWS_AS(load(mem), DataError);
    }
    SECTION("duplicate move ids") {
        mem.files["moves/tackle_copy.json"] = *mem.read("moves/tackle.json");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("duplicate move 'tackle'"));
    }
    SECTION("species learning an unknown move") {
        mem.files["species/pikachu.json"] = std::string(*mem.read("species/pikachu.json"))
            .replace(mem.read("species/pikachu.json")->find("thunder_shock"), 13, "zzz_move");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown move 'zzz_move'"));
    }
    SECTION("species evolving into an unknown species") {
        mem.files["species/pikachu.json"] = std::string(*mem.read("species/pikachu.json"))
            .replace(mem.read("species/pikachu.json")->find("raichu"), 6, "nobody");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown species 'nobody'"));
    }
    SECTION("duplicate dex numbers") {
        mem.files["species/copy.json"] = std::string(*mem.read("species/pikachu.json"))
            .replace(mem.read("species/pikachu.json")->find("\"pikachu\""), 9, "\"copycat\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("duplicate dex number 25"));
    }
    SECTION("item with an unknown category") {
        mem.files["items/potion.json"] = R"({"id":"potion","category":"weapon","price":1})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown item category 'weapon'"));
    }
    SECTION("item with an unknown effect") {
        mem.files["items/potion.json"] =
            R"({"id":"potion","category":"medicine","price":1,"effects":[{"type":"teleport"}]})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown item effect type 'teleport'"));
    }
    SECTION("item teaching an unknown move") {
        mem.files["items/tm_thunderbolt.json"] =
            R"({"id":"tm_thunderbolt","category":"machine","price":1,"effects":[{"type":"teachMove","move":"zzz"}]})";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown move 'zzz'"));
    }
    SECTION("item with a stack larger than the game limit") {
        mem.files["items/potion.json"] =
            R"({"id":"potion","category":"medicine","price":1,"maxStack":500})";
        CHECK_THROWS_AS(load(mem), DataError);
    }
    SECTION("duplicate item ids") {
        mem.files["items/potion_copy.json"] = *mem.read("items/potion.json");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("duplicate item 'potion'"));
    }
    SECTION("evolution with an unknown item") {
        mem.files.erase("items/thunder_stone.json");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown item 'thunder_stone'"));
    }
    SECTION("curves with different level counts") {
        mem.files["config/growth_rates.json"] =
            R"({"growthRates":[{"id":"a","exp":[0,1,2]},{"id":"b","exp":[0,1]}]})";
        CHECK_THROWS_AS(load(mem), DataError);
    }
}

TEST_CASE("overriding through another provider changes behavior", "[data]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    mem.files["config/game.json"] = R"({
      "maxPartySize": 6, "maxMoves": 4, "maxItemStack": 9, "pcBoxCount": 1, "pcBoxSize": 5,
      "maxIv": 15, "maxEvPerStat": 100, "maxEvTotal": 200,
      "natureIncreasePercent": 120, "natureDecreasePercent": 80, "baseFriendship": 0 })";
    auto repo = load(mem);
    CHECK(repo->gameConfig().maxPartySize == 6);
    CHECK(repo->nature("adamant").modifierPercent(Stat::Attack, repo->gameConfig()) == 120);
}

TEST_CASE("maxLevel is validated", "[data]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const auto original = mem.files["config/game.json"];
    auto withLevel = [&](const std::string& value) {
        auto copy = original;
        const auto pos = copy.find("\"maxLevel\": 100");
        REQUIRE(pos != std::string::npos);
        copy.replace(pos, 15, "\"maxLevel\": " + value);
        return copy;
    };
    mem.files["config/game.json"] = withLevel("101");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("maxLevel"));
    mem.files["config/game.json"] = withLevel("0");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("maxLevel"));
    mem.files["config/game.json"] = withLevel("3");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("level"));
}

TEST_CASE("a trainer can set how many pokemon it fields", "[data]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    auto text = mem.files["trainers/youngster_joey.json"];
    const auto pos = text.find("\"reward\"");
    REQUIRE(pos != std::string::npos);
    auto withCount = [&](const std::string& value) {
        auto copy = text;
        copy.insert(pos, "\"activePerSide\": " + value + ", ");
        return copy;
    };
    mem.files["trainers/youngster_joey.json"] = withCount("2");
    auto repo = load(mem);
    CHECK(repo->trainer("youngster_joey").activePerSide == 2);

    mem.files["trainers/youngster_joey.json"] = withCount("0");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("activePerSide"));
}

TEST_CASE("the data holds the first 151 Pokemon and each can be created", "[data]") {
    auto game = createGameContext();
    for (int dex = 1; dex <= 151; ++dex) {
        const auto species = game->data().findSpeciesByDex(dex);
        REQUIRE(species);
        INFO(species->get().id);
        const Pokemon pokemon = game->pokemonFactory().create(species->get().id, 50);
        CHECK_FALSE(pokemon.moves().empty());
        CHECK(pokemon.maxHp() > 0);
    }
}
