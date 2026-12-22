#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <algorithm>

#include "MemoryResourceProvider.hpp"
#include "Components.hpp"
#include "battle/BattleAccess.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

std::unique_ptr<IBattleStepper> stepper(IGameContext& game) {
    return createBattleStepper(game.data(), game.random(), game.itemService(), game.battleAis());
}

GameOptions seeded(std::uint64_t seed) {
    GameOptions options;
    options.randomSeed = seed;
    return options;
}

Pokemon make(IGameContext& game, std::string_view species, int level, std::vector<std::string> moves,
             std::optional<std::string> ability = std::nullopt) {
    PokemonSpec spec;
    spec.speciesId = species;
    spec.level = level;
    spec.natureId = "hardy";
    spec.ivs = StatArray<int>{15, 15, 15, 15, 15, 15};
    spec.moves = std::move(moves);
    spec.abilityId = std::move(ability);
    return game.pokemonFactory().create(spec);
}

Player makePlayer(IGameContext& game, Pokemon first) {
    Player player = game.trainerFactory().createPlayer("player", "Red");
    player.receivePokemon(std::move(first));
    return player;
}

std::size_t countKey(const std::vector<BattleEvent>& events, const std::string& key) {
    return static_cast<std::size_t>(std::count_if(events.begin(), events.end(),
                                                  [&](const BattleEvent& e) { return e.key() == key; }));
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

TEST_CASE("fixed damage ignores stats and level formulas", "[mechanics]") {
    struct Case { const char* move; int expected; };
    for (const Case& c : {Case{"seismic_toss", 30}, Case{"dragon_rage", 40}, Case{"sonic_boom", 20}}) {
        INFO(c.move);
        auto game = createGameContext(seeded(1));
        Player player = makePlayer(*game, make(*game, "charmander", 30, {c.move}));
        Battle battle = stepper(*game)->start(
            BattleSetup::againstWild(player, make(*game, "venusaur", 50, {"growl"})));
        const int before = battle.active(1).hp();
        const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
        if (countKey(events, "missed") == 0) {
            CHECK(before - battle.active(1).hp() == c.expected);
            CHECK(countKey(events, "critical") == 0);
        }
    }
}

TEST_CASE("fixed damage still respects immunities", "[mechanics]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "charmander", 30, {"seismic_toss"}));
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, make(*game, "gastly", 20, {"growl"})));
    const int before = battle.active(1).hp();
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(battle.active(1).hp() == before);
    CHECK(countKey(events, "no_effect") == 1);
}

TEST_CASE("a one hit KO needs a level at least equal to the target", "[mechanics]") {
    int knockouts = 0;
    int misses = 0;
    for (std::uint64_t seed = 1; seed <= 60; ++seed) {
        auto game = createGameContext(seeded(seed));
        Player player = makePlayer(*game, make(*game, "charmander", 40, {"fissure"}));
        Battle battle = stepper(*game)->start(
            BattleSetup::againstWild(player, make(*game, "rattata", 30, {"growl"})));
        const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
        if (countKey(events, "one_hit_ko") == 1) {
            ++knockouts;
            CHECK(battle.finished());
            CHECK(battle.outcome() == BattleOutcome::Won);
        } else {
            ++misses;
            CHECK(countKey(events, "missed") == 1);
        }
    }
    CHECK(knockouts > 0);
    CHECK(misses > 0);

    for (std::uint64_t seed = 1; seed <= 30; ++seed) {
        auto game = createGameContext(seeded(seed));
        Player player = makePlayer(*game, make(*game, "charmander", 20, {"fissure"}));
        Battle battle = stepper(*game)->start(
            BattleSetup::againstWild(player, make(*game, "rattata", 30, {"growl"})));
        const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
        CHECK(countKey(events, "one_hit_ko") == 0);
        CHECK(countKey(events, "missed") == 1);
    }
}

TEST_CASE("protect blocks the attack of the turn", "[mechanics]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "charmander", 30, {"protect", "growl"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 30, {"tackle"})));
    const int before = battle.active(0).hp();
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "protect_up") == 1);
    CHECK(countKey(events, "protected") == 1);
    CHECK(battle.active(0).hp() == before);
    const auto next = stepper(*game)->submit(battle, BattleAction::fight(1));
    CHECK(countKey(next, "protected") == 0);
}

TEST_CASE("using protect again in a row can fail but another move resets it", "[mechanics]") {
    int failed = 0;
    int worked = 0;
    for (std::uint64_t seed = 1; seed <= 60; ++seed) {
        auto game = createGameContext(seeded(seed));
        Player player = makePlayer(*game, make(*game, "charmander", 30, {"protect", "growl"}));
        Battle battle = stepper(*game)->start(
            BattleSetup::againstWild(player, make(*game, "rattata", 5, {"growl"})));
        stepper(*game)->submit(battle, BattleAction::fight(0));
        const auto second = stepper(*game)->submit(battle, BattleAction::fight(0));
        if (countKey(second, "protect_failed") == 1) ++failed;
        if (countKey(second, "protect_up") == 1) ++worked;
        stepper(*game)->submit(battle, BattleAction::fight(1));
        const auto again = stepper(*game)->submit(battle, BattleAction::fight(0));
        CHECK(countKey(again, "protect_up") == 1);
    }
    CHECK(failed > 0);
    CHECK(worked > 0);
}

TEST_CASE("confusion makes the target hurt itself for a few turns", "[mechanics]") {
    int hurt = 0;
    int ended = 0;
    for (std::uint64_t seed = 1; seed <= 40; ++seed) {
        auto game = createGameContext(seeded(seed));
        Player player = makePlayer(*game, make(*game, "charmander", 30, {"confuse_ray", "growl"}));
        Battle battle = stepper(*game)->start(
            BattleSetup::againstWild(player, make(*game, "venusaur", 50, {"growl"})));
        auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
        REQUIRE(countKey(events, "confusion_inflicted") == 1);
        std::size_t confused = 0;
        for (int turn = 0; turn < 8; ++turn) {
            const int hp = battle.active(1).hp();
            events = stepper(*game)->submit(battle, BattleAction::fight(1));
            confused += countKey(events, "confused");
            const auto self = countKey(events, "hurt_itself");
            if (self > 0) {
                ++hurt;
                CHECK(battle.active(1).hp() < hp);
            }
            ended += static_cast<int>(countKey(events, "confusion_ended"));
        }
        CHECK(confused >= 1);
    }
    CHECK(hurt > 0);
    CHECK(ended == 40);
}

TEST_CASE("confusing a confused target fails", "[mechanics]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "charmander", 30, {"confuse_ray"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "venusaur", 50, {"growl"})));
    stepper(*game)->submit(battle, BattleAction::fight(0));
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "confusion_inflicted") == 0);
    CHECK(countKey(events, "status_failed") == 1);
}

TEST_CASE("intimidate lowers the foe attack when the pokemon enters", "[mechanics]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "gyarados", 30, {"tackle"}, "intimidate"));
    player.receivePokemon(make(*game, "gyarados", 30, {"tackle"}, "intimidate"));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 5, {"growl"})));
    CHECK(countKey(battle.log(), "ability_activated") == 1);
    CHECK(battle.stage(1, StageStat::Attack) == -1);

    const auto events = stepper(*game)->submit(battle, BattleAction::switchTo(1));
    CHECK(countKey(events, "ability_activated") == 1);
    CHECK(battle.stage(1, StageStat::Attack) == -2);
}

TEST_CASE("a foe with intimidate lowers the player attack at the start", "[mechanics]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "charmander", 30, {"scratch"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "gyarados", 30, {"tackle"}, "intimidate")));
    CHECK(battle.stage(0, StageStat::Attack) == -1);
    CHECK(countKey(battle.log(), "stat_fell") == 1);
}

TEST_CASE("the new battle data is validated", "[mechanics]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string toss = mem.files["moves/seismic_toss.json"];
    mem.files["moves/seismic_toss.json"] = replaceOnce(toss, "\"level\": true", "\"level\": false");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("fixedDamage"));
    mem.files["moves/seismic_toss.json"] = toss;

    const std::string intimidate = mem.files["abilities/intimidate.json"];
    mem.files["abilities/intimidate.json"] = replaceOnce(intimidate, "\"stages\": -1", "\"stages\": 0");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("entryStatStage"));
    mem.files["abilities/intimidate.json"] = replaceOnce(intimidate, "\"stat\": \"attack\"", "\"stat\": \"luck\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown stat"));
    mem.files["abilities/intimidate.json"] = intimidate;

    const std::string battleConfig = mem.files["config/battle.json"];
    mem.files["config/battle.json"] = replaceOnce(battleConfig, "\"confusionMinTurns\": 2", "\"confusionMinTurns\": 9");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("confusion turns"));
    mem.files["config/battle.json"] = replaceOnce(battleConfig, "\"confusionSelfHitPercent\": 33", "\"confusionSelfHitPercent\": 120");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("confusionSelfHitPercent"));
}

TEST_CASE("a charge move takes a turn to charge and hits on the next one", "[mechanics][charge]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "venusaur", 50, {"skull_bash", "growl"}));
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, make(*game, "snorlax", 50, {"growl"})));
    const int pp = battle.active(0).moves()[0].pp;
    const int before = battle.active(1).hp();
    auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "charging") == 1);
    CHECK(battle.active(1).hp() == before);
    CHECK(battle.active(0).moves()[0].pp == pp - 1);
    events = stepper(*game)->submit(battle, BattleAction::fight(1));
    CHECK(countKey(events, "charging") == 0);
    CHECK(countKey(events, "move_used") >= 1);
    CHECK(battle.active(0).moves()[0].pp == pp - 1);
    CHECK(battle.active(1).hp() < before);
}

TEST_CASE("a charge move skips the charge in its weather", "[mechanics][charge]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "venusaur", 50, {"solar_beam"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "snorlax", 50, {"growl"})).withWeather("sun"));
    const int before = battle.active(1).hp();
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "charging") == 0);
    CHECK(battle.active(1).hp() < before);

    auto other = createGameContext(seeded(1));
    Player p2 = makePlayer(*other, make(*other, "venusaur", 50, {"solar_beam"}));
    Battle b2 = stepper(*other)->start(BattleSetup::againstWild(p2, make(*other, "snorlax", 50, {"growl"})));
    CHECK(countKey(stepper(*other)->submit(b2, BattleAction::fight(0)), "charging") == 1);
}

TEST_CASE("a trapped pokemon cannot switch or run and takes damage", "[mechanics][trap]") {
    auto game = createGameContext(seeded(2));
    Player player = makePlayer(*game, make(*game, "charmander", 30, {"tackle"}));
    player.receivePokemon(make(*game, "pikachu", 30, {"tackle"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "snorlax", 60, {"wrap"})));
    bool trapped = false;
    for (int i = 0; i < 20 && !trapped && !battle.finished(); ++i) {
        stepper(*game)->submit(battle, BattleAction::fight(0));
        trapped = !battle.finished() && battle.isTrapped(0, 0);
    }
    REQUIRE(trapped);
    CHECK_THROWS_AS(stepper(*game)->submit(battle, BattleAction::switchTo(1)), std::invalid_argument);
    const auto events = stepper(*game)->submit(battle, BattleAction::run());
    CHECK(countKey(events, "cannot_escape") == 1);
}

TEST_CASE("the trap ends after a few turns", "[mechanics][trap]") {
    auto game = createGameContext(seeded(2));
    Player player = makePlayer(*game, make(*game, "snorlax", 60, {"splash"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 10, {"wrap"})));
    std::size_t damage = 0;
    std::size_t ended = 0;
    for (int i = 0; i < 12 && !battle.finished(); ++i) {
        const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
        damage += countKey(events, "trap_damage");
        ended += countKey(events, "trap_ended");
    }
    CHECK(damage > 0);
    CHECK(ended > 0);
}

TEST_CASE("infatuation can stop a move and needs opposite genders", "[mechanics][love]") {
    int stopped = 0;
    for (std::uint64_t seed = 1; seed <= 20; ++seed) {
        auto game = createGameContext(seeded(seed));
        PokemonSpec a;
        a.speciesId = "pikachu";
        a.level = 30;
        a.gender = Gender::Female;
        a.moves = std::vector<std::string>{"attract"};
        PokemonSpec b;
        b.speciesId = "pikachu";
        b.level = 30;
        b.gender = Gender::Male;
        b.moves = std::vector<std::string>{"growl"};
        Player player = makePlayer(*game, game->pokemonFactory().create(a));
        Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, game->pokemonFactory().create(b)));
        auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
        CHECK(countKey(events, "infatuated") == 1);
        for (int i = 0; i < 6; ++i) {
            events = stepper(*game)->submit(battle, BattleAction::fight(0));
            stopped += static_cast<int>(countKey(events, "immobilized_by_love"));
        }
    }
    CHECK(stopped > 0);

    auto game = createGameContext(seeded(1));
    PokemonSpec same;
    same.speciesId = "pikachu";
    same.level = 30;
    same.gender = Gender::Male;
    same.moves = std::vector<std::string>{"attract"};
    Player player = makePlayer(*game, game->pokemonFactory().create(same));
    PokemonSpec foe = same;
    foe.moves = std::vector<std::string>{"growl"};
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, game->pokemonFactory().create(foe)));
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "infatuated") == 0);
    CHECK(countKey(events, "status_failed") == 1);
}

TEST_CASE("a switch out move makes the user leave the field", "[mechanics][pivot]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "butterfree", 40, {"u_turn"}));
    player.receivePokemon(make(*game, "pikachu", 30, {"tackle"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "snorlax", 60, {"growl"})));
    auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    REQUIRE(battle.state() == BattleState::AwaitingSwitch);
    CHECK(battle.pendingSwitchSlot().has_value());
    CHECK_THROWS_AS(stepper(*game)->submit(battle, BattleAction::fight(0)), std::invalid_argument);
    events = stepper(*game)->submit(battle, BattleAction::switchTo(1));
    CHECK(countKey(events, "switch_out") == 1);
    CHECK(battle.active(0).species().id == "pikachu");
    CHECK(battle.state() == BattleState::AwaitingAction);
}

TEST_CASE("a switch out move does nothing when there is nobody to switch to", "[mechanics][pivot]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "butterfree", 40, {"u_turn"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "snorlax", 60, {"growl"})));
    stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(battle.state() == BattleState::AwaitingAction);
}

TEST_CASE("a held exp share gives experience to a pokemon that did not fight", "[mechanics][share]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "snorlax", 60, {"body_slam"}));
    player.receivePokemon(make(*game, "pikachu", 5, {"tackle"}));
    player.partyMember(1).setHeldItem("exp_share");
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 3, {"growl"})));
    const int before = player.party()[1].experience();
    const int evs = player.party()[1].totalEvs();
    for (int i = 0; i < 10 && !battle.finished(); ++i) stepper(*game)->submit(battle, BattleAction::fight(0));
    REQUIRE(battle.finished());
    CHECK(player.party()[1].experience() > before);
    CHECK(player.party()[1].totalEvs() == evs);
}

TEST_CASE("without the item a pokemon that did not fight gets nothing", "[mechanics][share]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "snorlax", 60, {"body_slam"}));
    player.receivePokemon(make(*game, "pikachu", 5, {"tackle"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 3, {"growl"})));
    const int before = player.party()[1].experience();
    for (int i = 0; i < 10 && !battle.finished(); ++i) stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(player.party()[1].experience() == before);
}

TEST_CASE("the second batch of battle data is validated", "[mechanics]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string wrap = mem.files["moves/wrap.json"];
    mem.files["moves/wrap.json"] = replaceOnce(wrap, "\"type\": \"trap\"", "\"type\": \"trap\",\n      \"minTurns\": 9,\n      \"maxTurns\": 3");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("trap turns"));
    mem.files["moves/wrap.json"] = wrap;
    const std::string beam = mem.files["moves/solar_beam.json"];
    mem.files["moves/solar_beam.json"] = replaceOnce(beam, "\"skipWeather\": \"sun\"", "\"skipWeather\": \"fog\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown weather"));
    mem.files["moves/solar_beam.json"] = beam;
    const std::string share = mem.files["items/exp_share.json"];
    mem.files["items/exp_share.json"] = replaceOnce(share, "\"shareExperience\": 50", "\"shareExperience\": 0");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("shareExperience"));
    mem.files["items/exp_share.json"] = share;
    const std::string cfg = mem.files["config/battle.json"];
    mem.files["config/battle.json"] = replaceOnce(cfg, "\"trapDamageDenominator\": 8", "\"trapDamageDenominator\": 0");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("trapDamageDenominator"));
    mem.files["config/battle.json"] = replaceOnce(cfg, "\"infatuationImmobilizePercent\": 50", "\"infatuationImmobilizePercent\": 101");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("infatuationImmobilizePercent"));
}

TEST_CASE("a screen halves the damage of one category for a few turns", "[mechanics][screen]") {
    auto measure = [](bool screen) {
        auto game = createGameContext(seeded(4));
        Player player = makePlayer(*game, make(*game, "alakazam", 90, {"reflect", "growl"}));
        Battle battle = stepper(*game)->start(
            BattleSetup::againstWild(player, make(*game, "snorlax", 30, {"body_slam"})));
        std::vector<BattleEvent> events;
        events = stepper(*game)->submit(battle, BattleAction::fight(screen ? 0 : 1));
        CHECK(countKey(events, "screen_up") == (screen ? 1u : 0u));
        const int before = battle.active(0).hp();
        for (int i = 0; i < 2; ++i) stepper(*game)->submit(battle, BattleAction::fight(1));
        return before - battle.active(0).hp();
    };
    const int withScreen = measure(true);
    const int without = measure(false);
    CHECK(withScreen > 0);
    CHECK(withScreen < without);
}

TEST_CASE("a screen fails when it is already up and fades after its turns", "[mechanics][screen]") {
    auto game = createGameContext(seeded(4));
    Player player = makePlayer(*game, make(*game, "alakazam", 50, {"reflect", "growl"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "snorlax", 50, {"growl"})));
    stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(battle.screenTurnsLeft(0, true) == 4);
    CHECK(battle.screenTurnsLeft(0, false) == 0);
    CHECK(battle.screenTurnsLeft(1, true) == 0);
    const auto again = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(again, "status_failed") == 1);
    std::size_t ended = 0;
    for (int i = 0; i < 5; ++i) ended += countKey(stepper(*game)->submit(battle, BattleAction::fight(1)), "screen_ended");
    CHECK(ended == 1);
    CHECK(battle.screenTurnsLeft(0, true) == 0);
}

TEST_CASE("synchronize passes the status back to the foe that caused it", "[mechanics][sync]") {
    auto game = createGameContext(seeded(1));
    PokemonSpec abra;
    abra.speciesId = "abra";
    abra.level = 30;
    abra.moves = std::vector<std::string>{"growl"};
    abra.abilityId = "synchronize";
    Player thrower = makePlayer(*game, make(*game, "charmander", 30, {"thunder_wave"}));
    Battle fight = stepper(*game)->start(BattleSetup::againstWild(thrower, game->pokemonFactory().create(abra)));
    bool done = false;
    for (int i = 0; i < 10 && !done; ++i) {
        stepper(*game)->submit(fight, BattleAction::fight(0));
        done = fight.active(1).status() == Status::Paralysis;
    }
    REQUIRE(done);
    CHECK(fight.active(0).status() == Status::Paralysis);
}

TEST_CASE("without synchronize the status stays on the target", "[mechanics][sync]") {
    auto game = createGameContext(seeded(1));
    Player thrower = makePlayer(*game, make(*game, "charmander", 30, {"thunder_wave"}));
    Battle fight = stepper(*game)->start(
        BattleSetup::againstWild(thrower, make(*game, "abra", 30, {"growl"})));
    bool done = false;
    for (int i = 0; i < 10 && !done; ++i) {
        stepper(*game)->submit(fight, BattleAction::fight(0));
        done = fight.active(1).status() == Status::Paralysis;
    }
    REQUIRE(done);
    CHECK(fight.active(0).status() == Status::None);
}

TEST_CASE("the screen and synchronize data are validated", "[mechanics]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string reflect = mem.files["moves/reflect.json"];
    mem.files["moves/reflect.json"] = replaceOnce(reflect, "\"physical\"", "\"status\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("screen category"));
    mem.files["moves/reflect.json"] = replaceOnce(reflect, "\"category\": \"physical\"", "\"category\": \"physical\",\n      \"multiplier\": 1.5");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("screen multiplier"));
    mem.files["moves/reflect.json"] = replaceOnce(reflect, "\"category\": \"physical\"", "\"category\": \"physical\",\n      \"turns\": 0");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("screen turns"));
}

TEST_CASE("the battle history records moves switches and faints", "[history]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "charmander", 30, {"scratch", "growl"}));
    player.receivePokemon(make(*game, "pikachu", 30, {"tackle"}));
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, make(*game, "rattata", 3, {"tackle"})));
    CHECK(battle.history().entries().size() == 2);
    CHECK(battle.history().entries().front().kind == HistoryKind::SwitchedIn);
    CHECK_FALSE(battle.history().lastMove().has_value());

    const int uid = battle.uidAt(0, 0);
    stepper(*game)->submit(battle, BattleAction::fight(1));
    const auto last = battle.history().lastMoveBy(uid);
    REQUIRE(last.has_value());
    CHECK(last->moveId == "growl");
    CHECK(last->turn == 1);
    CHECK(last->side == 0);
    CHECK(battle.history().movesUsedBy(uid) == 1);
    CHECK(battle.history().lastMoveBy(battle.uidAt(1, 0)).has_value());

    stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(battle.history().lastMoveBy(uid)->moveId == "scratch");
    CHECK(battle.history().movesUsedBy(uid) == 2);
    const auto all = battle.history().entries();
    CHECK(std::any_of(all.begin(), all.end(), [](const HistoryEntry& e) { return e.kind == HistoryKind::Fainted; }));
}

TEST_CASE("transform copies species stats ability and moves but keeps the hp", "[transform]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "ditto", 30, {"transform"}));
    Pokemon& ditto = player.partyMember(0);
    const int maxHp = ditto.maxHp();
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "venusaur", 50, {"vine_whip", "growl"})));
    const Pokemon& foe = battle.active(1);

    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "transformed") == 1);
    CHECK(ditto.isTransformed());
    CHECK(ditto.species().id == "venusaur");
    CHECK(ditto.stat(Stat::Attack) == foe.stat(Stat::Attack));
    CHECK(ditto.maxHp() == maxHp);
    CHECK(ditto.abilityId() == foe.abilityId());
    REQUIRE(ditto.moves().size() == 2);
    CHECK(ditto.moves()[0].moveId == "vine_whip");
    CHECK(ditto.moves()[0].pp <= 5);
    CHECK(ditto.snapshot().speciesId == "ditto");
    CHECK(ditto.snapshot().moves.front().moveId == "transform");
}

TEST_CASE("a transformed pokemon fights with the copied moves", "[transform]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "ditto", 40, {"transform"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "venusaur", 50, {"vine_whip", "growl"})));
    stepper(*game)->submit(battle, BattleAction::fight(0));
    const int before = battle.active(1).hp();
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "move_used") >= 1);
    CHECK(battle.active(1).hp() < before);
}

TEST_CASE("transform fails when the user is already transformed", "[transform]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "ditto", 30, {"transform"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "venusaur", 50, {"transform", "growl"})));
    stepper(*game)->submit(battle, BattleAction::fight(0));
    REQUIRE(player.party()[0].isTransformed());
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "status_failed") >= 1);
}

TEST_CASE("the transformation ends when the battle ends or the pokemon leaves", "[transform]") {
    {
        auto game = createGameContext(seeded(1));
        Player player = makePlayer(*game, make(*game, "ditto", 60, {"transform", "growl"}));
        player.receivePokemon(make(*game, "pikachu", 10, {"tackle"}));
        Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, make(*game, "rattata", 5, {"growl"})));
        stepper(*game)->submit(battle, BattleAction::fight(0));
        REQUIRE(player.party()[0].isTransformed());
        stepper(*game)->submit(battle, BattleAction::switchTo(1));
        CHECK_FALSE(player.party()[0].isTransformed());
        CHECK(player.party()[0].species().id == "ditto");
    }
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "ditto", 60, {"transform"}));
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, make(*game, "rattata", 5, {"growl"})));
    stepper(*game)->submit(battle, BattleAction::fight(0));
    REQUIRE(player.party()[0].isTransformed());
    stepper(*game)->submit(battle, BattleAction::run());
    REQUIRE(battle.finished());
    CHECK_FALSE(player.party()[0].isTransformed());
}

TEST_CASE("mimic copies the last move of the target into its own slot", "[copy]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "alakazam", 60, {"mimic", "growl"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "venusaur", 50, {"vine_whip"})));
    stepper(*game)->submit(battle, BattleAction::fight(1));
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "move_copied") == 1);
    CHECK(player.party()[0].moves()[0].moveId == "vine_whip");
    CHECK(player.party()[0].moves()[0].pp == 5);
    CHECK(player.party()[0].moves()[1].moveId == "growl");
    CHECK(player.party()[0].snapshot().moves[0].moveId == "mimic");
    stepper(*game)->submit(battle, BattleAction::run());
    CHECK_FALSE(player.party()[0].isTransformed());
    CHECK(player.party()[0].moves()[0].moveId == "mimic");
}

TEST_CASE("mimic fails when nothing was used or the move is known", "[copy]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "alakazam", 60, {"mimic", "growl"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "venusaur", 50, {"growl"})));
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "status_failed") >= 1);
    CHECK(player.party()[0].moves()[0].moveId == "mimic");
    const auto known = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(known, "status_failed") >= 1);
    CHECK_FALSE(player.party()[0].isTransformed());
}

TEST_CASE("the copy and transform data are validated", "[transform]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string mimic = mem.files["moves/mimic.json"];
    mem.files["moves/mimic.json"] = replaceOnce(mimic, "\"pp\": 5", "\"pp\": 0");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("copyMove pp"));
}

TEST_CASE("a pokemon cannot transform into itself or with no pp", "[transform]") {
    auto game = createGameContext(seeded(1));
    Pokemon a = make(*game, "ditto", 5, {"transform"});
    Pokemon b = make(*game, "pikachu", 5, {"tackle"});
    CHECK_THROWS_AS(a.transformInto(a, 5), std::invalid_argument);
    CHECK_THROWS_AS(a.transformInto(b, 0), std::invalid_argument);
    CHECK_THROWS_AS(a.overrideMove(7, "tackle", 5), std::out_of_range);
    a.transformInto(b, 5);
    CHECK(a.isTransformed());
    a.revertTransform();
    CHECK(a.species().id == "ditto");
}

TEST_CASE("mirror move uses the last move of the target", "[callmove]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "pidgeot", 60, {"mirror_move"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "snorlax", 30, {"tackle"})));
    const auto none = stepper(*game)->submit(battle, BattleAction::fight(0));
    const bool failedFirst = countKey(none, "status_failed") >= 1;
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(failedFirst);
    CHECK(countKey(events, "move_used") >= 2);
    CHECK(countKey(events, "damage") >= 1);
}

TEST_CASE("copycat uses the last move of anyone and never another copying move", "[callmove]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "pidgeot", 60, {"copycat", "mirror_move"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "snorlax", 30, {"tackle"})));
    stepper(*game)->submit(battle, BattleAction::fight(1));
    const int before = battle.active(1).hp();
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "status_failed") == 0);
    CHECK(battle.active(1).hp() <= before);
    CHECK(battle.history().lastMoveBy(battle.uidAt(0, 0))->moveId == "copycat");
}

TEST_CASE("the callMove source is validated", "[callmove]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    mem.files["moves/copycat.json"] = replaceOnce(mem.files["moves/copycat.json"], "\"anyone\"", "\"nobody\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("callMove source"));
}

TEST_CASE("a terrain boosts moves and heals grounded pokemon", "[terrain]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "bulbasaur", 30, {"growl"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "snorlax", 30, {"growl"})).withTerrain("grassy"));
    CHECK(battle.terrain() == "grassy");
    player.partyMember(0).takeDamage(20);
    const int before = player.partyMember(0).hp();
    stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(player.partyMember(0).hp() > before);
}

TEST_CASE("a terrain move sets it and it expires", "[terrain]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "bulbasaur", 30, {"grassy_terrain"}));
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, make(*game, "snorlax", 30, {"growl"})));
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "terrain_started") == 1);
    CHECK(battle.terrain() == "grassy");
    CHECK(battle.terrainTurnsLeft() == 4);
    const auto again = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(again, "status_failed") >= 1);
}

TEST_CASE("a terrain blocks statuses for grounded pokemon only", "[terrain]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "charmander", 30, {"growl"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "gastly", 30, {"hypnosis"})).withTerrain("electric"));
    for (int i = 0; i < 6 && !battle.finished(); ++i) stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(player.partyMember(0).status() != Status::Sleep);
}

TEST_CASE("terrain data is validated", "[terrain]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    mem.files["config/battle.json"] = replaceOnce(mem.files["config/battle.json"], "\"grass\": 1.3", "\"nothing\": 1.3");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("terrain"));
    auto bad = MemoryResourceProvider::fromEmbedded();
    bad.files["moves/grassy_terrain.json"] = replaceOnce(bad.files["moves/grassy_terrain.json"], "\"grassy\"", "\"lava\"");
    CHECK_THROWS_WITH(load(bad), ContainsSubstring("unknown terrain"));
}

TEST_CASE("a focus sash leaves one hp from full health once", "[helditems]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "rattata", 5, {"growl"}));
    player.partyMember(0).setHeldItem("focus_sash");
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "snorlax", 80, {"tackle"})));
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "held_item_survived") == 1);
    CHECK(player.partyMember(0).hp() >= 1);
    CHECK(player.partyMember(0).heldItemId().empty());
}

TEST_CASE("life orb boosts damage and hurts the holder", "[helditems]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "charmander", 30, {"scratch"}));
    player.partyMember(0).setHeldItem("life_orb");
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "snorlax", 60, {"growl"})));
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "held_item_recoil") == 1);
}

TEST_CASE("a rocky helmet hurts a physical attacker", "[helditems]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "charmander", 30, {"scratch"}));
    Pokemon foe = make(*game, "snorlax", 60, {"growl"});
    foe.setHeldItem("rocky_helmet");
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, std::move(foe)));
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "held_item_contact") == 1);
}

TEST_CASE("a choice band raises physical damage only", "[helditems]") {
    auto damageDealt = [](const std::string& item) {
        auto game = createGameContext(seeded(7));
        Player player = makePlayer(*game, make(*game, "charmander", 30, {"scratch"}));
        if (!item.empty()) player.partyMember(0).setHeldItem(item);
        Battle battle = stepper(*game)->start(
            BattleSetup::againstWild(player, make(*game, "snorlax", 60, {"growl"})));
        const int before = battle.active(1).hp();
        stepper(*game)->submit(battle, BattleAction::fight(0));
        return before - battle.active(1).hp();
    };
    CHECK(damageDealt("choice_band") > damageDealt(""));
    CHECK(damageDealt("choice_specs") == damageDealt(""));
}

TEST_CASE("a stat berry raises a stage when the hp gets low", "[helditems]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "charmander", 30, {"growl"}));
    player.partyMember(0).setHeldItem("liechi_berry");
    player.partyMember(0).takeDamage(player.partyMember(0).hp() - 3);
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 3, {"harden"})));
    stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(battle.stage(0, StageStat::Attack) == 1);
    CHECK(player.partyMember(0).heldItemId().empty());
}

TEST_CASE("held item modifiers are validated", "[helditems]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    mem.files["items/choice_band.json"] = replaceOnce(mem.files["items/choice_band.json"], "\"physical\"", "\"status\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("categoryBoost"));
    auto bad = MemoryResourceProvider::fromEmbedded();
    bad.files["items/liechi_berry.json"] = replaceOnce(bad.files["items/liechi_berry.json"], "\"attack\"", "\"luck\"");
    CHECK_THROWS_WITH(load(bad), ContainsSubstring("unknown stat"));
}

TEST_CASE("a held item triggers a battle form and the form ends with the battle", "[forms]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "charizard", 50, {"scratch"}));
    player.partyMember(0).setHeldItem("charizardite");
    const int maxHp = player.partyMember(0).maxHp();
    const int attack = player.partyMember(0).stat(Stat::Attack);
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, make(*game, "rattata", 3, {"growl"})));
    const Pokemon& mine = battle.active(0);
    CHECK(mine.species().id == "charizard_mega");
    CHECK(mine.isBattleForm());
    CHECK(mine.stat(Stat::Attack) > attack);
    CHECK(mine.maxHp() == maxHp);
    CHECK(mine.snapshot().speciesId == "charizard");
    CHECK(countKey(battle.log(), "form_changed") == 1);
    stepper(*game)->submit(battle, BattleAction::run());
    CHECK(player.partyMember(0).species().id == "charizard");
    CHECK_FALSE(player.partyMember(0).isTransformed());
}

TEST_CASE("a weather form follows the weather", "[forms]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "castform", 30, {"growl"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 3, {"growl"})).withWeather("sun"));
    CHECK(battle.active(0).species().id == "castform_sunny");
    CHECK(battle.active(0).species().types != player.partyMember(0).baseSpecies().types);
}

TEST_CASE("a form spent pp are kept on the real pokemon", "[forms]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "charizard", 50, {"scratch"}));
    player.partyMember(0).setHeldItem("charizardite");
    const int before = player.partyMember(0).moves()[0].pp;
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, make(*game, "snorlax", 60, {"growl"})));
    stepper(*game)->submit(battle, BattleAction::fight(0));
    stepper(*game)->submit(battle, BattleAction::run());
    CHECK(player.partyMember(0).moves()[0].pp == before - 1);
}

TEST_CASE("an hp form is entered when the hp is low and kept", "[forms]") {
    auto game = createGameContext(seeded(1));
    Player player = makePlayer(*game, make(*game, "gyarados", 40, {"growl"}));
    player.partyMember(0).takeDamage(player.partyMember(0).hp() - 5);
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, make(*game, "rattata", 3, {"growl"})));
    CHECK(battle.active(0).species().id == "gyarados_enraged");
}

TEST_CASE("forms do not count in the pokedex and are validated", "[forms]") {
    auto game = createGameContext(seeded(1));
    Pokedex dex(game->data(), "player");
    CHECK(dex.markSeen("charizard_mega"));
    CHECK(dex.status("charizard") == DexStatus::Seen);
    CHECK(dex.seenCount() == 1);
    auto mem = MemoryResourceProvider::fromEmbedded();
    mem.files["species/castform.json"] = replaceOnce(mem.files["species/castform.json"], "\"castform_sunny\"", "\"nowhere\"");
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown species"));
    auto bad = MemoryResourceProvider::fromEmbedded();
    bad.files["species/charizard.json"] = replaceOnce(bad.files["species/charizard.json"], "\"charizardite\"", "\"nothing\"");
    CHECK_THROWS_WITH(load(bad), ContainsSubstring("unknown item"));
}

TEST_CASE("every move of the data can be used in a battle", "[battle]") {
    auto game = createGameContext(seeded(21));
    for (const MoveData& move : game->data().allMoves()) {
        Player player = game->trainerFactory().createPlayer("player", "Red");
        player.receivePokemon(make(*game, "snorlax", 50, {move.id}));
        Pokemon wild = make(*game, "snorlax", 50, {"tackle"});
        Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, std::move(wild)));
        INFO(move.id);
        for (int turn = 0; turn < 3 && !battle.finished(); ++turn)
            CHECK_NOTHROW(stepper(*game)->submit(battle, BattleAction::fight(0)));
    }
}
