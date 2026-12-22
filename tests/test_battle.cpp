#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <set>

#include "battle/BattleAccess.hpp"
#include "battle/Damage.hpp"
#include "Components.hpp"
#include "pokelib/Services.hpp"

using namespace pokelib;

namespace {

std::unique_ptr<IBattleStepper> stepper(IGameContext& game) {
    return createBattleStepper(game.data(), game.random(), game.itemService(), game.battleAis());
}

GameOptions seeded(std::uint64_t seed = 1) {
    GameOptions options;
    options.randomSeed = seed;
    return options;
}

Pokemon make(IGameContext& game, std::string_view species, int level, std::vector<std::string> moves = {}) {
    PokemonSpec spec;
    spec.speciesId = species;
    spec.level = level;
    spec.natureId = "hardy";
    spec.ivs = StatArray<int>{15, 15, 15, 15, 15, 15};
    if (!moves.empty()) spec.moves = std::move(moves);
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

std::vector<BattleEvent> playToEnd(IGameContext& game, Battle& battle, int maxTurns = 300) {
    std::vector<BattleEvent> all = battle.log();
    for (int turn = 0; turn < maxTurns && !battle.finished(); ++turn) {
        std::vector<BattleEvent> events;
        if (battle.state() == BattleState::AwaitingSwitch) {
            events = stepper(game)->submit(
                battle, BattleAction::switchTo(*battle.trainer(0).firstAbleIndex()));
        } else {
            const auto& moves = battle.active(0).moves();
            std::size_t slot = 0;
            for (std::size_t i = 0; i < moves.size(); ++i)
                if (moves[i].pp > 0) { slot = i; break; }
            events = stepper(game)->submit(battle, BattleAction::fight(slot));
        }
        all.insert(all.end(), events.begin(), events.end());
    }
    return all;
}

}

TEST_CASE("stage multipliers", "[battle]") {
    CHECK(stagedValue(100, 0) == 100);
    CHECK(stagedValue(100, 2) == 200);
    CHECK(stagedValue(100, 6) == 400);
    CHECK(stagedValue(100, -2) == 50);
    CHECK(stagedValue(100, -6) == 25);
    CHECK(accuracyPercent(100, 0, 0, 6) == 100);
    CHECK(accuracyPercent(100, -1, 0, 6) == 75);
    CHECK(accuracyPercent(100, 0, 1, 6) == 75);
    CHECK(accuracyPercent(100, 1, 0, 6) == 133);
    CHECK(accuracyPercent(100, 9, 0, 6) == 300);
}

TEST_CASE("damage follows the formula", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "charmander", 10, {"ember", "scratch"}));
    Npc rival = game->trainerFactory().createNpc("rival_blue");
    Battle battle = stepper(*game)->start(BattleSetup::againstTrainer(player, rival));

    const Pokemon& attacker = battle.active(0);
    const Pokemon& defender = battle.active(1);
    const IDataRepository& data = game->data();
    const MoveData& ember = data.move("ember");
    const BattleConfig& config = data.battleConfig();

    const long long base =
        ((2LL * attacker.level() / 5 + 2) * ember.power * attacker.stat(Stat::SpAttack) /
         defender.stat(Stat::SpDefense)) / 50 + 2;
    const double stab = std::floor(static_cast<double>(base) * config.stabMultiplier);
    const double effectiveness = typeMultiplier(data, ember, defender);
    const int expected = static_cast<int>(std::floor(stab * effectiveness));

    CHECK(computeDamage(data, battle, 0, ember, {false, 100}) == expected);
    CHECK(computeDamage(data, battle, 0, ember, {false, 85}) < expected);
    CHECK(computeDamage(data, battle, 0, ember, {true, 100}) > expected);
}

TEST_CASE("type effectiveness scales damage", "[battle]") {
    auto game = createGameContext(seeded());
    const MoveData& ember = game->data().move("ember");

    Player first = makePlayer(*game, make(*game, "charmander", 30, {"ember"}));
    Battle vsGrass = stepper(*game)->start(
        BattleSetup::againstWild(first, make(*game, "bulbasaur", 30)));
    Player second = makePlayer(*game, make(*game, "charmander", 30, {"ember"}));
    Battle vsWater = stepper(*game)->start(
        BattleSetup::againstWild(second, make(*game, "squirtle", 30)));

    CHECK(typeMultiplier(game->data(), ember, vsGrass.active(1)) == 2.0);
    CHECK(typeMultiplier(game->data(), ember, vsWater.active(1)) == 0.5);
    CHECK(computeDamage(game->data(), vsGrass, 0, ember, {false, 100}) >
          computeDamage(game->data(), vsWater, 0, ember, {false, 100}) * 3);
}

TEST_CASE("a wild battle can be won", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 30, {"thunderbolt"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 3)));
    CHECK(battle.kind() == BattleKind::Wild);
    CHECK(battle.state() == BattleState::AwaitingAction);
    CHECK(countKey(battle.log(), "start_wild") == 1);
    CHECK(player.pokedex().status("rattata") == DexStatus::Seen);

    const int level = battle.active(0).level();
    const auto events = playToEnd(*game, battle);
    CHECK(battle.finished());
    CHECK(battle.outcome() == BattleOutcome::Won);
    CHECK(countKey(events, "fainted") == 1);
    CHECK(countKey(events, "exp_gained") == 1);
    CHECK(countKey(events, "battle_won") == 1);
    CHECK(countKey(events, "money_gained") == 0);
    CHECK(player.party()[0].experience() > 0);
    CHECK(player.party()[0].evs()[index(Stat::Speed)] == 1);
    CHECK(player.party()[0].evs()[index(Stat::Attack)] == 0);
    CHECK(player.party()[0].level() >= level);
    CHECK_THROWS_AS(stepper(*game)->submit(battle, BattleAction::fight(0)), std::logic_error);
}

TEST_CASE("a trainer battle pays the prize and sends out the next pokemon", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 30, {"thunderbolt"}));
    Npc joey = game->trainerFactory().createNpc("youngster_joey");
    Battle battle = stepper(*game)->start(BattleSetup::againstTrainer(player, joey));
    CHECK(battle.kind() == BattleKind::Trainer);
    CHECK(countKey(battle.log(), "start_trainer") == 1);

    const auto events = playToEnd(*game, battle);
    CHECK(battle.outcome() == BattleOutcome::Won);
    CHECK(player.money() == 120);
    CHECK(countKey(events, "fainted") == 2);
    const auto foeSendOuts = std::count_if(events.begin(), events.end(), [](const BattleEvent& e) {
        return e.key() == "send_out" && e.number("side") == 1;
    });
    CHECK(foeSendOuts == 2);
    CHECK(player.pokedex().status("pidgey") == DexStatus::Seen);
}

TEST_CASE("losing ends the battle and keeps the money", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 2, {"tackle"}));
    player.receivePokemon(make(*game, "pikachu", 2, {"tackle"}));
    player.addMoney(50);
    Npc rival = game->trainerFactory().createNpc("rival_blue");
    Battle battle = stepper(*game)->start(BattleSetup::againstTrainer(player, rival));

    bool sawForcedSwitch = false;
    for (int i = 0; i < 100 && !battle.finished(); ++i) {
        if (battle.state() == BattleState::AwaitingSwitch) {
            sawForcedSwitch = true;
            CHECK_THROWS_AS(stepper(*game)->submit(battle, BattleAction::fight(0)), std::invalid_argument);
            CHECK_THROWS_AS(stepper(*game)->submit(battle, BattleAction::switchTo(0)), std::invalid_argument);
            stepper(*game)->submit(battle, BattleAction::switchTo(*player.firstAbleIndex()));
            CHECK(battle.state() == BattleState::AwaitingAction);
        } else {
            stepper(*game)->submit(battle, BattleAction::fight(0));
        }
    }
    CHECK(sawForcedSwitch);
    CHECK(battle.outcome() == BattleOutcome::Lost);
    CHECK(player.money() == 50);
    CHECK_FALSE(player.hasAblePokemon());
}

TEST_CASE("switching and invalid actions", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 20, {"growl"}));
    player.receivePokemon(make(*game, "bulbasaur", 20));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 2)));

    CHECK_THROWS_AS(stepper(*game)->submit(battle, BattleAction::fight(9)), std::invalid_argument);
    CHECK_THROWS_AS(stepper(*game)->submit(battle, BattleAction::switchTo(0)), std::invalid_argument);
    CHECK_THROWS_AS(stepper(*game)->submit(battle, BattleAction::switchTo(5)), std::invalid_argument);
    CHECK_THROWS_AS(stepper(*game)->submit(battle, BattleAction::useItem("potion", 0)), std::invalid_argument);
    CHECK_THROWS_AS(stepper(*game)->submit(battle, BattleAction::throwBall("poke_ball")), std::invalid_argument);

    const auto events = stepper(*game)->submit(battle, BattleAction::switchTo(1));
    CHECK(battle.activeIndex(0) == 1);
    CHECK(events.front().key() == "switch_out");
    CHECK(countKey(events, "send_out") == 1);
}

TEST_CASE("running from a wild battle", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 40, {"growl"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 3)));
    const auto events = stepper(*game)->submit(battle, BattleAction::run());
    CHECK(countKey(events, "ran_away") == 1);
    CHECK(battle.outcome() == BattleOutcome::Escaped);
    CHECK(battle.finished());

    Npc joey = game->trainerFactory().createNpc("youngster_joey");
    Battle trainerBattle = stepper(*game)->start(BattleSetup::againstTrainer(player, joey));
    CHECK_THROWS_AS(stepper(*game)->submit(trainerBattle, BattleAction::run()), std::invalid_argument);
    player.bag().add("poke_ball", 1);
    CHECK_THROWS_AS(stepper(*game)->submit(trainerBattle, BattleAction::throwBall("poke_ball")),
                    std::invalid_argument);
}

TEST_CASE("a master ball always catches", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 20, {"growl"}));
    player.bag().add("master_ball", 1);
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "charmander", 40)));

    const auto events = stepper(*game)->submit(battle, BattleAction::throwBall("master_ball"));
    CHECK(battle.outcome() == BattleOutcome::Caught);
    CHECK(countKey(events, "caught") == 1);
    CHECK(player.bag().count("master_ball") == 0);
    REQUIRE(player.party().size() == 2);
    CHECK(player.party()[1].species().id == "charmander");
    CHECK(player.party()[1].ownerId() == "player");
    CHECK(player.party()[1].originalTrainerId() == "player");
    CHECK(player.pokedex().status("charmander") == DexStatus::Caught);
}

TEST_CASE("a failed catch lets the wild pokemon act", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 50, {"growl"}));
    player.bag().add("poke_ball", 50);
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "pidgeotto", 50)));
    int thrown = 0;
    while (!battle.finished() && thrown < 50) {
        const auto events = stepper(*game)->submit(battle, BattleAction::throwBall("poke_ball"));
        ++thrown;
        CHECK(countKey(events, "ball_thrown") == 1);
        if (!battle.finished()) {
            CHECK(countKey(events, "broke_free") == 1);
            CHECK(countKey(events, "move_used") == 1);
        }
    }
    CHECK(player.bag().count("poke_ball") == 50 - thrown);
}

TEST_CASE("items can be used in battle", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 30, {"growl"}));
    player.bag().add("potion", 2);
    player.partyMember(0).takeDamage(30);
    const int hurt = player.party()[0].hp();
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 2)));

    const auto events = stepper(*game)->submit(battle, BattleAction::useItem("potion", 0));
    CHECK(countKey(events, "item_used") == 1);
    CHECK(countKey(events, "hp_restored") >= 1);
    CHECK(player.bag().count("potion") == 1);
    CHECK(player.party()[0].hp() > hurt);
    CHECK(events.front().key() == "item_used");
}

TEST_CASE("a pokemon without pp struggles", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "snorlax", 50, {"tackle"}));
    Pokemon wild = make(*game, "magikarp", 50, {"splash"});
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, std::move(wild)));
    Pokemon& user = player.partyMember(0);
    while (user.moves()[0].pp > 0) user.usePp(0);
    const int hpBefore = user.hp();

    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "no_moves_left") == 1);
    const auto used = std::find_if(events.begin(), events.end(), [](const BattleEvent& e) {
        return e.key() == "move_used" && e.number("side") == 0;
    });
    REQUIRE(used != events.end());
    CHECK(used->text("move") == "struggle");
    CHECK(countKey(events, "recoil") == 1);
    CHECK(user.hp() == hpBefore - user.maxHp() / 4);
    CHECK(user.moves()[0].pp == 0);
}

TEST_CASE("struggle ignores type and stab", "[battle]") {
    auto game = createGameContext(seeded());
    const MoveData& struggle = game->data().move("struggle");
    Player player = makePlayer(*game, make(*game, "snorlax", 50, {"tackle"}));
    Pokemon ghost = make(*game, "gastly", 50, {"lick"});
    CHECK(typeMultiplier(game->data(), struggle, ghost) == 1.0);
    CHECK(typeMultiplier(game->data(), game->data().move("tackle"), ghost) == 0.0);
}

TEST_CASE("quick attack goes first", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "bulbasaur", 5, {"quick_attack"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "pidgeotto", 5, {"tackle"})));
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    auto first = std::find_if(events.begin(), events.end(), [](const BattleEvent& e) { return e.key() == "move_used"; });
    REQUIRE(first != events.end());
    CHECK(first->number("side") == 0);
    CHECK(first->text("move") == "quick_attack");
}

TEST_CASE("sleep skips turns then wakes up", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 20, {"growl"}));
    Pokemon wild = make(*game, "rattata", 20, {"tackle"});
    wild.setStatus(Status::Sleep, 2);
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, std::move(wild)));

    CHECK(countKey(stepper(*game)->submit(battle, BattleAction::fight(0)), "asleep") == 1);
    CHECK(countKey(stepper(*game)->submit(battle, BattleAction::fight(0)), "asleep") == 1);
    const auto third = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(third, "woke_up") == 1);
    CHECK(battle.active(1).status() == Status::None);
}

TEST_CASE("burn and bad poison deal residual damage", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 20, {"growl"}));
    Pokemon burned = make(*game, "pidgeotto", 40, {"growl"});
    const int burnDamage = std::max(1, burned.maxHp() / game->data().battleConfig().burnDamageDenominator);
    burned.setStatus(Status::Burn);
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, std::move(burned)));
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    auto it = std::find_if(events.begin(), events.end(), [](const BattleEvent& e) {
        return e.key() == "residual_damage" && e.number("side") == 1;
    });
    REQUIRE(it != events.end());
    CHECK(it->number("amount") == burnDamage);
    CHECK(it->text("status") == "burn");

    Player second = makePlayer(*game, make(*game, "pikachu", 20, {"growl"}));
    Pokemon poisoned = make(*game, "pidgeotto", 40, {"growl"});
    const int maxHp = poisoned.maxHp();
    poisoned.setStatus(Status::BadPoison, 1);
    Battle poisonBattle = stepper(*game)->start(BattleSetup::againstWild(second, std::move(poisoned)));
    auto amountOf = [&](const std::vector<BattleEvent>& e) {
        for (const auto& event : e)
            if (event.key() == "residual_damage" && event.number("side") == 1) return event.number("amount");
        return -1;
    };
    const int denominator = game->data().battleConfig().badPoisonDamageDenominator;
    CHECK(amountOf(stepper(*game)->submit(poisonBattle, BattleAction::fight(0))) == std::max(1, maxHp / denominator));
    CHECK(amountOf(stepper(*game)->submit(poisonBattle, BattleAction::fight(0))) == std::max(1, maxHp * 2 / denominator));
}

TEST_CASE("move effects through handlers", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "venusaur", 50, {"swords_dance", "absorb", "recover"}));
    Pokemon wild = make(*game, "rattata", 50, {"tackle"});
    wild.setStatus(Status::Sleep, 30);
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, std::move(wild)));

    auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "stat_rose_sharply") == 1);
    CHECK(battle.stage(0, StageStat::Attack) == 2);
    stepper(*game)->submit(battle, BattleAction::fight(0));
    stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(battle.stage(0, StageStat::Attack) == 6);
    events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "stat_cant_go_higher") == 1);

    player.partyMember(0).takeDamage(40);
    const int before = player.party()[0].hp();
    events = stepper(*game)->submit(battle, BattleAction::fight(1));
    CHECK(countKey(events, "drained") == 1);
    CHECK(player.party()[0].hp() > before);

    player.partyMember(0).takeDamage(30);
    const int hurt = player.party()[0].hp();
    events = stepper(*game)->submit(battle, BattleAction::fight(2));
    CHECK(countKey(events, "hp_restored") == 1);
    CHECK(player.party()[0].hp() > hurt);
}

TEST_CASE("status moves inflict status", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 50, {"thunder_wave"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "pidgeotto", 5, {"tackle"})));
    bool paralyzed = false;
    for (int i = 0; i < 10 && !paralyzed; ++i) {
        stepper(*game)->submit(battle, BattleAction::fight(0));
        paralyzed = battle.active(1).status() == Status::Paralysis;
    }
    CHECK(paralyzed);
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "status_failed") == 1);
}

TEST_CASE("an immune target takes no damage", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 20, {"tackle"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "pidgey", 20, {"growl"})));
    CHECK(computeDamage(game->data(), battle, 0, game->data().move("thunderbolt"), {false, 100}) > 0);
    CHECK(game->data().types().effectiveness("electric", "ground") == 0.0f);
}

TEST_CASE("battles are deterministic for a seed", "[battle]") {
    auto run = [](std::uint64_t seed) {
        auto game = createGameContext(seeded(seed));
        Player player = makePlayer(*game, make(*game, "charmander", 18, {"ember", "scratch"}));
        Npc rival = game->trainerFactory().createNpc("rival_blue");
        Battle battle = stepper(*game)->start(BattleSetup::againstTrainer(player, rival));
        playToEnd(*game, battle);
        std::vector<std::string> keys;
        for (const auto& e : battle.log()) keys.push_back(e.key());
        return keys;
    };
    CHECK(run(5) == run(5));
}

TEST_CASE("battle ai registry", "[battle]") {
    auto game = createGameContext(seeded());
    auto& ais = game->battleAis();
    CHECK(ais.has("random"));
    CHECK(ais.has("greedy"));
    CHECK_FALSE(ais.has("nope"));
    CHECK_THROWS_AS(ais.create("nope"), DataError);
    for (const auto& trainer : game->data().allTrainers()) CHECK(ais.has(trainer.aiId));

    struct FirstMoveAi final : IBattleAI {
        BattleAction chooseAction(const Battle&, std::size_t, std::size_t) override { return BattleAction::fight(0); }
        std::size_t chooseSwitch(const Battle&, std::size_t) override { return 0; }
    };
    ais.add("first", [](const IDataRepository&, IRandom&) { return std::make_unique<FirstMoveAi>(); });
    CHECK(ais.has("first"));
    CHECK(ais.create("first") != nullptr);
}

TEST_CASE("greedy ai prefers the strongest move", "[battle]") {
    auto game = createGameContext(seeded());
    Pokemon foeMon = make(*game, "bulbasaur", 20, {"water_gun", "ember", "growl"});
    Npc npc = game->trainerFactory().createNpc("rival_blue");
    Player player = makePlayer(*game, make(*game, "bulbasaur", 20, {"tackle"}));
    Battle battle = stepper(*game)->start(BattleSetup::againstTrainer(player, npc));

    auto ai = game->battleAis().create("greedy");
    const BattleAction action = ai->chooseAction(battle, 1, 0);
    const MoveData& chosen = game->data().move(battle.active(1).moves()[action.index].moveId);
    CHECK(isDamaging(chosen));

    Player attacker = makePlayer(*game, make(*game, "charmander", 20, {"growl", "water_gun", "ember"}));
    Battle wildBattle = stepper(*game)->start(
        BattleSetup::againstWild(attacker, std::move(foeMon)));
    CHECK(ai->chooseAction(wildBattle, 0, 0).index == 2);
}

TEST_CASE("smart ai switches away from a bad matchup", "[battle]") {
    auto game = createGameContext(seeded());
    CHECK(game->battleAis().has("smart"));
    Player player = makePlayer(*game, make(*game, "geodude", 20, {"rock_throw"}));
    Npc rival = game->trainerFactory().createNpc("rival_blue");
    Battle battle = stepper(*game)->start(BattleSetup::againstTrainer(player, rival));
    auto ai = game->battleAis().create("smart");
    REQUIRE(battle.active(1).species().id == "pidgeotto");

    int switches = 0;
    for (int i = 0; i < 40; ++i) {
        const BattleAction action = ai->chooseAction(battle, 1, 0);
        if (action.type == BattleActionType::Switch) {
            CHECK(action.index == 1);
            ++switches;
        } else {
            CHECK(action.type == BattleActionType::Fight);
        }
    }
    CHECK(switches > 0);
    CHECK(switches < 40);
    CHECK(ai->chooseSwitch(battle, 1) == 1);
}

TEST_CASE("smart ai stays in when it is not threatened", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "charmander", 20, {"ember"}));
    Npc rival = game->trainerFactory().createNpc("rival_blue");
    Battle battle = stepper(*game)->start(BattleSetup::againstTrainer(player, rival));
    auto ai = game->battleAis().create("smart");
    for (int i = 0; i < 40; ++i) CHECK(ai->chooseAction(battle, 1, 0).type == BattleActionType::Fight);
}

TEST_CASE("smart ai heals with the npc bag when hurt", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "charmander", 20, {"growl"}));
    Npc rival = game->trainerFactory().createNpc("rival_blue");
    Battle battle = stepper(*game)->start(BattleSetup::againstTrainer(player, rival));
    auto smart = game->battleAis().create("smart");
    auto greedy = game->battleAis().create("greedy");

    CHECK(smart->chooseAction(battle, 1, 0).type != BattleActionType::UseItem);

    Pokemon& foe = rival.partyMember(0);
    foe.takeDamage(foe.maxHp() - 3);
    const BattleAction action = smart->chooseAction(battle, 1, 0);
    REQUIRE(action.type == BattleActionType::UseItem);
    CHECK(action.index == 0);
    CHECK(rival.bag().has(action.itemId));
    CHECK(greedy->chooseAction(battle, 1, 0).type == BattleActionType::Fight);

    const int potionsBefore = rival.bag().count("potion") + rival.bag().count("super_potion");
    const int hpBefore = foe.hp();
    int used = 0;
    for (int i = 0; i < 3 && used == 0; ++i) {
        const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
        used = static_cast<int>(countKey(events, "foe_item_used"));
        if (used > 0) {
            CHECK(countKey(events, "hp_restored") >= 1);
            const auto it = std::find_if(events.begin(), events.end(),
                                         [](const BattleEvent& e) { return e.key() == "foe_item_used"; });
            CHECK(it->text("trainer") == "trainer.name.rival_blue");
        }
    }
    CHECK(used == 1);
    CHECK(foe.hp() > hpBefore);
    CHECK(rival.bag().count("potion") + rival.bag().count("super_potion") == potionsBefore - 1);
}

namespace {

class BadItemAi final : public IBattleAI {
public:
    BattleAction chooseAction(const Battle&, std::size_t, std::size_t) override {
        return BattleAction::useItem("poke_ball", 0);
    }
    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        return battle.activeIndex(side);
    }
};

}

TEST_CASE("an npc cannot use items it does not have", "[battle]") {
    auto game = createGameContext(seeded());
    game->battleAis().add("bad_item", [](const IDataRepository&, IRandom&) { return std::make_unique<BadItemAi>(); });
    Player player = makePlayer(*game, make(*game, "charmander", 20, {"growl"}));
    Npc rival = game->trainerFactory().createNpc("rival_blue");
    Battle battle = stepper(*game)->start(BattleSetup::againstTrainer(player, rival));
    BattleAccess::sides(battle)[1].ai = game->battleAis().create("bad_item");
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "foe_item_used") == 0);
    CHECK(countKey(events, "move_used") == 2);
}

TEST_CASE("a trainer battle with the smart ai finishes", "[battle]") {
    auto game = createGameContext(seeded(5));
    Player player = makePlayer(*game, make(*game, "geodude", 25, {"rock_throw", "tackle"}));
    player.receivePokemon(make(*game, "charmander", 25, {"ember"}));
    Npc rival = game->trainerFactory().createNpc("rival_blue");
    REQUIRE(game->data().trainer("rival_blue").aiId == "smart");
    auto controller = createAiController(game->battleAis().create("greedy"));
    CHECK_NOTHROW(game->battleEngine().run(BattleSetup::againstTrainer(player, rival), *controller));
}

TEST_CASE("battle events are described in every language", "[battle]") {
    auto game = createGameContext(seeded());
    auto& loc = game->localization();
    BattleEvent event("move_used");
    event.with("side", 1).with("species", "rattata").with("nickname", "").with("move", "tackle");
    CHECK(describeBattleEvent(event, loc) == "Foe Rattata used Tackle!");
    event.with("side", 0).with("nickname", "Ratty");
    CHECK(describeBattleEvent(event, loc) == "Ratty used Tackle!");
    loc.setLanguage("it");
    CHECK(describeBattleEvent(event, loc) == "Ratty ha usato " + loc.text("move.tackle") + "!");

    CHECK_THROWS_AS(event.number("missing"), std::out_of_range);
    CHECK(event.has("move"));
}

TEST_CASE("every emitted event has text in every language", "[battle]") {
    auto game = createGameContext(seeded());
    std::set<std::string> keys;
    for (std::uint64_t seed = 1; seed <= 6; ++seed) {
        auto g = createGameContext(seeded(seed));
        Player player = makePlayer(*g, make(*g, "charmander", 16, {"ember", "scratch", "growl"}));
        player.receivePokemon(make(*g, "pikachu", 5, {"thunder_shock"}));
        player.bag().add("potion", 3);
        Npc rival = g->trainerFactory().createNpc("rival_blue");
        Battle battle = stepper(*g)->start(BattleSetup::againstTrainer(player, rival));
        for (const auto& e : playToEnd(*g, battle)) keys.insert(e.key());
    }
    auto& loc = game->localization();
    for (const auto& language : loc.languages()) {
        loc.setLanguage(language);
        for (const auto& key : keys) {
            INFO(language << " battle." << key);
            CHECK(loc.has("battle." + key));
        }
    }
    CHECK(keys.contains("damage"));
    CHECK(keys.contains("move_used"));
}

namespace {

class CollectingObserver final : public IBattleObserver {
public:
    void onEvent(const BattleEvent& event) override { events.push_back(event); }
    std::vector<BattleEvent> events;
};

class FirstMoveController final : public IBattleController {
public:
    BattleAction chooseAction(const Battle& battle) override {
        ++actions;
        const auto& moves = battle.active(0).moves();
        for (std::size_t i = 0; i < moves.size(); ++i)
            if (moves[i].pp > 0) return BattleAction::fight(i);
        return BattleAction::fight(0);
    }
    std::size_t chooseSwitch(const Battle& battle) override {
        ++switches;
        return *battle.trainer(0).firstAbleIndex();
    }
    int actions = 0;
    int switches = 0;
};

class BrokenController final : public IBattleController {
public:
    BattleAction chooseAction(const Battle&) override { return BattleAction::fight(99); }
    std::size_t chooseSwitch(const Battle&) override { return 0; }
};

class FlakyController final : public IBattleController {
public:
    BattleAction chooseAction(const Battle& battle) override {
        if (calls++ == 0) return BattleAction::fight(99);
        return inner.chooseAction(battle);
    }
    std::size_t chooseSwitch(const Battle& battle) override { return inner.chooseSwitch(battle); }
    int calls = 0;
    FirstMoveController inner;
};

}

TEST_CASE("run plays a whole battle by itself", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 30, {"thunderbolt"}));
    Npc joey = game->trainerFactory().createNpc("youngster_joey");
    FirstMoveController controller;
    CollectingObserver observer;

    const BattleOutcome outcome = game->battleEngine().run(BattleSetup::againstTrainer(player, joey), controller, observer);
    CHECK(outcome == BattleOutcome::Won);
    CHECK(controller.actions > 0);
    CHECK(player.money() == 120);
    CHECK(countKey(observer.events, "start_trainer") == 1);
    CHECK(countKey(observer.events, "battle_won") == 1);
    CHECK(observer.events.back().key() == "battle_won");
}

TEST_CASE("run asks the controller for forced switches", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 2, {"tackle"}));
    player.receivePokemon(make(*game, "pikachu", 2, {"tackle"}));
    Npc rival = game->trainerFactory().createNpc("rival_blue");
    FirstMoveController controller;

    const BattleOutcome outcome = game->battleEngine().run(BattleSetup::againstTrainer(player, rival), controller);
    CHECK(outcome == BattleOutcome::Lost);
    CHECK(controller.switches == 1);
}

TEST_CASE("run works with an ai controller", "[battle]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "charmander", 25, {"ember", "scratch"}));
    Pokemon wild = make(*game, "pidgey", 5);
    auto controller = createAiController(game->battleAis().create("greedy"));
    CHECK(game->battleEngine().run(BattleSetup::againstWild(player, std::move(wild)), *controller) == BattleOutcome::Won);
}

TEST_CASE("run retries invalid actions then gives up", "[battle]") {
    auto game = createGameContext(seeded());
    {
        Player player = makePlayer(*game, make(*game, "pikachu", 30, {"thunderbolt"}));
        FlakyController controller;
        CHECK(game->battleEngine().run(BattleSetup::againstWild(player, make(*game, "rattata", 3)), controller) ==
              BattleOutcome::Won);
        CHECK(controller.calls > 1);
    }
    Player other = makePlayer(*game, make(*game, "pikachu", 30, {"thunderbolt"}));
    BrokenController broken;
    CHECK_THROWS_AS(game->battleEngine().run(BattleSetup::againstWild(other, make(*game, "rattata", 3)), broken),
                    std::runtime_error);
}

namespace {

std::vector<Pokemon> wildPair(IGameContext& game, std::vector<std::string> moves = {"growl"}, int level = 30) {
    std::vector<Pokemon> wild;
    wild.push_back(make(game, "rattata", level, moves));
    wild.push_back(make(game, "rattata", level, moves));
    return wild;
}

Player doublesPlayer(IGameContext& game, std::vector<std::string> first, std::vector<std::string> second,
                     bool third = false) {
    Player player = makePlayer(game, make(game, "geodude", 30, std::move(first)));
    player.receivePokemon(make(game, "bulbasaur", 30, std::move(second)));
    if (third) player.receivePokemon(make(game, "pikachu", 30, {"thunder_shock"}));
    return player;
}

std::vector<BattleEvent> eventsWith(const std::vector<BattleEvent>& events, const std::string& key, int side) {
    std::vector<BattleEvent> found;
    for (const auto& e : events)
        if (e.key() == key && e.has("side") && e.number("side") == side) found.push_back(e);
    return found;
}

}

TEST_CASE("the number of active pokemon comes from the setup the trainer or the config", "[battle][doubles]") {
    auto game = createGameContext(seeded());
    Player player = doublesPlayer(*game, {"tackle"}, {"tackle"});
    Battle singles = stepper(*game)->start(BattleSetup::againstWild(player, wildPair(*game)));
    CHECK(singles.activeCount(0) == 1);
    CHECK(singles.activeCount(1) == 1);

    Battle doubles = stepper(*game)->start(
        BattleSetup::againstWild(player, wildPair(*game)).withActivePerSide(2));
    CHECK(doubles.activePerSide() == 2);
    CHECK(doubles.activeCount(0) == 2);
    CHECK(doubles.activeCount(1) == 2);
    CHECK(doubles.activeIndex(0, 1) == 1);
    CHECK(countKey(doubles.log(), "send_out") == 4);

    Player alone = makePlayer(*game, make(*game, "pikachu", 20, {"thunder_shock"}));
    Battle uneven = stepper(*game)->start(
        BattleSetup::againstWild(alone, wildPair(*game)).withActivePerSide(2));
    CHECK(uneven.activeCount(0) == 1);
    CHECK(uneven.activeCount(1) == 2);

    CHECK_THROWS_AS(stepper(*game)->start(BattleSetup::againstWild(player, wildPair(*game)).withActivePerSide(0)),
                    std::invalid_argument);
}

TEST_CASE("every active pokemon acts in a double battle", "[battle][doubles]") {
    auto game = createGameContext(seeded());
    Player player = doublesPlayer(*game, {"tackle"}, {"vine_whip"});
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, wildPair(*game)).withActivePerSide(2));
    const auto events = stepper(*game)->submitAll(
        battle, {BattleAction::fight(0).from(0).at(1, 0), BattleAction::fight(0).from(1).at(1, 1)});
    const auto mine = eventsWith(events, "move_used", 0);
    REQUIRE(mine.size() == 2);
    std::set<int> slots;
    for (const auto& e : mine) slots.insert(e.number("slot"));
    CHECK(slots == std::set<int>{0, 1});
    const auto hit = eventsWith(events, "damage", 1);
    std::set<int> hitSlots;
    for (const auto& e : hit) hitSlots.insert(e.number("slot"));
    CHECK(hitSlots == std::set<int>{0, 1});
}

TEST_CASE("a chosen target receives the move", "[battle][doubles]") {
    auto game = createGameContext(seeded());
    Player player = doublesPlayer(*game, {"tackle"}, {"growl"});
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, wildPair(*game)).withActivePerSide(2));
    const auto events = stepper(*game)->submitAll(
        battle, {BattleAction::fight(0).from(0).at(1, 1), BattleAction::fight(0).from(1)});
    const auto hit = eventsWith(events, "damage", 1);
    REQUIRE(hit.size() == 1);
    CHECK(hit[0].number("slot") == 1);
}

TEST_CASE("spread moves hit every target with reduced damage", "[battle][doubles]") {
    auto game = createGameContext(seeded());
    Player player = doublesPlayer(*game, {"earthquake"}, {"growl"});
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, wildPair(*game)).withActivePerSide(2));
    const MoveData& earthquake = game->data().move("earthquake");
    CHECK(earthquake.target == MoveTarget::AllOthers);
    const BattlePosition user{0, 0};
    const int full = computeDamage(game->data(), battle, user, {1, 0}, earthquake, {false, 100, false});
    const int spread = computeDamage(game->data(), battle, user, {1, 0}, earthquake, {false, 100, true});
    CHECK(spread < full);
    CHECK(spread == static_cast<int>(std::floor(full * game->data().battleConfig().spreadDamageMultiplier)) );

    const auto events = stepper(*game)->submitAll(battle, {BattleAction::fight(0).from(0), BattleAction::fight(0).from(1)});
    CHECK(eventsWith(events, "damage", 1).size() == 2);
    const auto ally = eventsWith(events, "damage", 0);
    REQUIRE(ally.size() == 1);
    CHECK(ally[0].number("slot") == 1);
}

TEST_CASE("actions are validated per active pokemon", "[battle][doubles]") {
    auto game = createGameContext(seeded());
    Player player = doublesPlayer(*game, {"tackle"}, {"tackle"}, true);
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, wildPair(*game)).withActivePerSide(2));
    auto submit = [&](std::vector<BattleAction> actions) { return stepper(*game)->submitAll(battle, actions); };
    CHECK_THROWS_AS(submit({BattleAction::fight(0)}), std::invalid_argument);
    CHECK_THROWS_AS(submit({BattleAction::fight(0).from(0), BattleAction::fight(0).from(0)}), std::invalid_argument);
    CHECK_THROWS_AS(submit({BattleAction::fight(0).from(0).at(0, 0), BattleAction::fight(0).from(1)}),
                    std::invalid_argument);
    CHECK_THROWS_AS(submit({BattleAction::fight(0).from(0).at(1, 5), BattleAction::fight(0).from(1)}),
                    std::invalid_argument);
    CHECK_THROWS_AS(submit({BattleAction::switchTo(1).from(0), BattleAction::fight(0).from(1)}),
                    std::invalid_argument);
    CHECK_THROWS_AS(submit({BattleAction::switchTo(2).from(0), BattleAction::switchTo(2).from(1)}),
                    std::invalid_argument);
    CHECK_NOTHROW(submit({BattleAction::switchTo(2).from(0), BattleAction::fight(0).from(1)}));
    CHECK(battle.activeIndex(0, 0) == 2);
}

TEST_CASE("a fainted slot is replaced from the bench or dropped", "[battle][doubles]") {
    auto game = createGameContext(seeded());
    {
        Player player = doublesPlayer(*game, {"tackle"}, {"tackle"}, true);
        Battle battle = stepper(*game)->start(
            BattleSetup::againstWild(player, wildPair(*game)).withActivePerSide(2));
        player.partyMember(1).takeDamage(player.party()[1].hp());
        stepper(*game)->submitAll(battle, {BattleAction::fight(0).from(0), BattleAction::fight(0).from(1)});
        CHECK(battle.state() == BattleState::AwaitingSwitch);
        REQUIRE(battle.pendingSwitchSlot());
        CHECK(*battle.pendingSwitchSlot() == 1);
        CHECK_THROWS_AS(stepper(*game)->submit(battle, BattleAction::switchTo(0)), std::invalid_argument);
        stepper(*game)->submit(battle, BattleAction::switchTo(2));
        CHECK(battle.state() == BattleState::AwaitingAction);
        CHECK(battle.activeIndex(0, 1) == 2);
        CHECK(battle.activeCount(0) == 2);
    }
    {
        Player player = doublesPlayer(*game, {"tackle"}, {"tackle"});
        Battle battle = stepper(*game)->start(
            BattleSetup::againstWild(player, wildPair(*game)).withActivePerSide(2));
        player.partyMember(1).takeDamage(player.party()[1].hp());
        const auto events = stepper(*game)->submitAll(
            battle, {BattleAction::fight(0).from(0), BattleAction::fight(0).from(1)});
        CHECK(countKey(events, "fainted") >= 1);
        CHECK(battle.state() == BattleState::AwaitingAction);
        CHECK(battle.activeCount(0) == 1);
        CHECK_NOTHROW(stepper(*game)->submit(battle, BattleAction::fight(0)));
    }
}

TEST_CASE("the battle is won when every foe has fainted", "[battle][doubles]") {
    auto game = createGameContext(seeded());
    Player player = doublesPlayer(*game, {"tackle"}, {"tackle"});
    auto wild = wildPair(*game);
    wild[0].takeDamage(wild[0].hp());
    wild[1].takeDamage(wild[1].hp() - 1);
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, std::move(wild)).withActivePerSide(2));
    REQUIRE(battle.activeCount(1) == 1);
    const auto events = stepper(*game)->submitAll(
        battle, {BattleAction::fight(0).from(0).at(1, 0), BattleAction::fight(0).from(1)});
    CHECK(battle.outcome() == BattleOutcome::Won);
    CHECK(countKey(events, "battle_won") == 1);
}

TEST_CASE("catching one of two wild pokemon keeps the battle going", "[battle][doubles]") {
    auto game = createGameContext(seeded());
    Player player = doublesPlayer(*game, {"tackle"}, {"tackle"});
    player.bag().add("master_ball", 2);
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, wildPair(*game)).withActivePerSide(2));
    const std::size_t before = player.party().size() + 0;
    stepper(*game)->submitAll(
        battle, {BattleAction::throwBall("master_ball").from(0).at(1, 1), BattleAction::fight(0).from(1)});
    CHECK_FALSE(battle.finished());
    CHECK(battle.activeCount(1) == 1);
    CHECK(battle.trainer(1).party().size() == 1);
    CHECK(player.party().size() + player.pc().count() > before);
    stepper(*game)->submitAll(
        battle, {BattleAction::throwBall("master_ball").from(0), BattleAction::fight(0).from(1)});
    CHECK(battle.outcome() == BattleOutcome::Caught);
}

namespace {

class SlotRecorder final : public IBattleController {
public:
    BattleAction chooseAction(const Battle& battle) override {
        slots.push_back(battle.actingSlot());
        return BattleAction::fight(0);
    }
    std::size_t chooseSwitch(const Battle& battle) override { return *battle.trainer(0).firstAbleIndex(); }
    std::vector<std::size_t> slots;
};

}

TEST_CASE("run asks the controller once per active pokemon", "[battle][doubles]") {
    auto game = createGameContext(seeded(3));
    Player player = doublesPlayer(*game, {"tackle"}, {"vine_whip"});
    Npc rival = game->trainerFactory().createNpc("rival_blue");
    SlotRecorder controller;
    const BattleOutcome outcome = game->battleEngine().run(
        BattleSetup::againstTrainer(player, rival).withActivePerSide(2), controller);
    CHECK(outcome != BattleOutcome::None);
    REQUIRE(controller.slots.size() >= 2);
    CHECK(controller.slots[0] == 0);
    CHECK(controller.slots[1] == 1);
}

TEST_CASE("battle ais pick targets in double battles", "[battle][doubles]") {
    auto game = createGameContext(seeded());
    Player player = doublesPlayer(*game, {"tackle"}, {"vine_whip"});
    Npc rival = game->trainerFactory().createNpc("rival_blue");
    Battle battle = stepper(*game)->start(BattleSetup::againstTrainer(player, rival).withActivePerSide(2));
    REQUIRE(battle.activeCount(1) == 2);
    for (const char* id : {"greedy", "smart", "random"}) {
        auto ai = game->battleAis().create(id);
        for (std::size_t slot = 0; slot < 2; ++slot) {
            const BattleAction action = ai->chooseAction(battle, 1, slot);
            if (action.type == BattleActionType::Fight && action.target) CHECK(action.target->side == 0);
        }
    }
    auto greedy = game->battleAis().create("greedy");
    const BattleAction action = greedy->chooseAction(battle, 1, 0);
    REQUIRE(action.type == BattleActionType::Fight);
    REQUIRE(action.target.has_value());
    CHECK(action.target->side == 0);
}

TEST_CASE("a weather move changes the weather for a few turns", "[battle][weather]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "squirtle", 30, {"rain_dance"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 30, {"growl"})));
    CHECK(battle.weather().empty());
    auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "weather_started") == 1);
    CHECK(battle.weather() == "rain");
    CHECK(battle.weatherTurnsLeft() == 4);

    events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "weather_started") == 0);
    CHECK(countKey(events, "status_failed") == 1);

    for (int i = 0; i < 2; ++i) stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(battle.weather() == "rain");
    events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "weather_ended") == 1);
    CHECK(battle.weather().empty());
}

TEST_CASE("weather scales the damage of some types", "[battle][weather]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "squirtle", 30, {"water_gun", "ember"}));
    const MoveData& water = game->data().move("water_gun");
    const MoveData& fire = game->data().move("ember");
    auto damage = [&](const std::string& weather, const MoveData& move) {
        Battle battle = stepper(*game)->start(BattleSetup::againstWild(
            player, make(*game, "rattata", 30, {"growl"})).withWeather(weather));
        return computeDamage(game->data(), battle, 0, move, {false, 100});
    };
    const int clear = damage("", water);
    CHECK(damage("rain", water) > clear);
    CHECK(damage("sun", water) < clear);
    CHECK(damage("rain", fire) < damage("sun", fire));
    CHECK_THROWS_AS(stepper(*game)->start(BattleSetup::againstWild(player, make(*game, "rattata", 5, {"growl"}))
                                              .withWeather("fog")),
                    std::invalid_argument);
}

TEST_CASE("sandstorm hurts only the pokemon that are not immune", "[battle][weather]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "geodude", 30, {"growl"}));
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(
        player, make(*game, "rattata", 30, {"growl"})).withWeather("sandstorm"));
    CHECK(countKey(battle.log(), "weather_started") == 1);
    const int geodudeHp = player.party()[0].hp();
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(eventsWith(events, "weather_damage", 1).size() == 1);
    CHECK(eventsWith(events, "weather_damage", 0).empty());
    CHECK(player.party()[0].hp() == geodudeHp);
    for (int i = 0; i < 8; ++i) stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(battle.weather() == "sandstorm");
    CHECK(battle.weatherTurnsLeft() == 0);
    CHECK(describeBattleEvent(BattleEvent("weather_started").with("weather", "rain"), game->localization()) ==
          "Weather started: rain.");
}

TEST_CASE("a berry is eaten when its trigger is reached", "[battle][held]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "snorlax", 30, {"growl"}));
    player.partyMember(0).setHeldItem("oran_berry");
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 5, {"growl"})));

    auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "held_item_used") == 0);
    CHECK(player.party()[0].heldItemId() == "oran_berry");

    Pokemon& holder = player.partyMember(0);
    holder.takeDamage(holder.maxHp() - holder.maxHp() / 4);
    const int hpBefore = holder.hp();
    events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "held_item_used") == 1);
    CHECK(holder.hp() > hpBefore);
    CHECK(holder.heldItemId().empty());
    CHECK(countKey(stepper(*game)->submit(battle, BattleAction::fight(0)), "held_item_used") == 0);
}

TEST_CASE("a status berry only cures the status it was made for", "[battle][held]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "snorlax", 30, {"growl"}));
    player.partyMember(0).setHeldItem("cheri_berry");
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 5, {"growl"})));
    player.partyMember(0).setStatus(Status::Burn);
    auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "held_item_used") == 0);
    CHECK(player.party()[0].heldItemId() == "cheri_berry");

    player.partyMember(0).clearStatus();
    player.partyMember(0).setStatus(Status::Paralysis);
    events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "held_item_used") == 1);
    CHECK(countKey(events, "status_cured") == 1);
    CHECK(player.party()[0].status() == Status::None);
    CHECK(player.party()[0].heldItemId().empty());
}

TEST_CASE("held items work for the opponent too", "[battle][held]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "snorlax", 30, {"growl"}));
    Pokemon wild = make(*game, "snorlax", 30, {"growl"});
    wild.setHeldItem("lum_berry");
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, std::move(wild)));
    BattleAccess::active(battle, 1).setStatus(Status::Burn);
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    const auto used = eventsWith(events, "held_item_used", 1);
    REQUIRE(used.size() == 1);
    CHECK(battle.active(1).heldItemId().empty());
}

TEST_CASE("leftovers heal a little at the end of every turn", "[battle][held]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "snorlax", 30, {"growl"}));
    player.partyMember(0).setHeldItem("leftovers");
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 5, {"growl"})));
    CHECK(countKey(stepper(*game)->submit(battle, BattleAction::fight(0)), "held_item_heal") == 0);
    Pokemon& holder = player.partyMember(0);
    holder.takeDamage(50);
    const int before = holder.hp();
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "held_item_heal") == 1);
    CHECK(holder.hp() == std::min(holder.maxHp(), before + std::max(1, holder.maxHp() * 6 / 100)));
    CHECK(holder.heldItemId() == "leftovers");
}

TEST_CASE("a type booster raises the damage of its type only", "[battle][held]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "charmander", 30, {"ember", "scratch"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 30, {"growl"})));
    const MoveData& ember = game->data().move("ember");
    const MoveData& scratch = game->data().move("scratch");
    const int plainEmber = computeDamage(game->data(), battle, 0, ember, {false, 100});
    const int plainScratch = computeDamage(game->data(), battle, 0, scratch, {false, 100});
    player.partyMember(0).setHeldItem("charcoal");
    CHECK(computeDamage(game->data(), battle, 0, ember, {false, 100}) > plainEmber);
    CHECK(computeDamage(game->data(), battle, 0, scratch, {false, 100}) == plainScratch);
    player.partyMember(0).setHeldItem("mystic_water");
    CHECK(computeDamage(game->data(), battle, 0, ember, {false, 100}) == plainEmber);
}

TEST_CASE("an ability can make a pokemon immune to a type", "[battle][ability]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "geodude", 30, {"earthquake"}));
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "gastly", 30, {"growl"})));
    REQUIRE(battle.active(1).abilityId() == "levitate");
    const int hp = battle.active(1).hp();
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "ability_immune") == 1);
    CHECK(eventsWith(events, "damage", 1).empty());
    CHECK(battle.active(1).hp() == hp);
}

TEST_CASE("a low hp ability boosts the damage of its type", "[battle][ability]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "charmander", 30, {"ember", "scratch"}));
    REQUIRE(player.party()[0].abilityId() == "blaze");
    Battle battle = stepper(*game)->start(
        BattleSetup::againstWild(player, make(*game, "rattata", 30, {"growl"})));
    const MoveData& ember = game->data().move("ember");
    const MoveData& scratch = game->data().move("scratch");
    const int fullEmber = computeDamage(game->data(), battle, 0, ember, {false, 100});
    const int fullScratch = computeDamage(game->data(), battle, 0, scratch, {false, 100});
    player.partyMember(0).takeDamage(player.party()[0].hp() - 1);
    CHECK(computeDamage(game->data(), battle, 0, ember, {false, 100}) > fullEmber);
    CHECK(computeDamage(game->data(), battle, 0, scratch, {false, 100}) == fullScratch);
}

TEST_CASE("a contact ability can inflict a status on the attacker", "[battle][ability]") {
    auto game = createGameContext(seeded(4));
    Player player = makePlayer(*game, make(*game, "snorlax", 40, {"tackle"}));
    Pokemon wild = make(*game, "pikachu", 60, {"growl"});
    REQUIRE(wild.abilityId() == "static");
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, std::move(wild)));
    bool paralyzed = false;
    for (int i = 0; i < 80 && !paralyzed && !battle.finished(); ++i) {
        const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
        paralyzed = countKey(events, "ability_activated") > 0;
        BattleAccess::active(battle, 1).heal(1000);
    }
    CHECK(paralyzed);
    CHECK(player.party()[0].status() == Status::Paralysis);
}

TEST_CASE("a status immunity ability blocks the status", "[battle][ability]") {
    auto game = createGameContext(seeded());
    Player player = makePlayer(*game, make(*game, "pikachu", 30, {"thunder_wave"}));
    Pokemon wild = make(*game, "rattata", 30, {"growl"});
    wild = game->pokemonFactory().restore([&] {
        PokemonState state = wild.snapshot();
        state.abilityId = "limber";
        return state;
    }());
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, std::move(wild)));
    const auto events = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(events, "ability_blocked") == 1);
    CHECK(battle.active(1).status() == Status::None);
}

