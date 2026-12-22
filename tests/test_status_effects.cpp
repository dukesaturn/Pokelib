#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <algorithm>
#include <filesystem>
#include <fstream>

#include "MemoryResourceProvider.hpp"
#include "battle/Damage.hpp"
#include "Components.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"
#include "pokelib/status/StandardStatuses.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

std::string replaceOnce(std::string text, const std::string& from, const std::string& to) {
    const auto pos = text.find(from);
    REQUIRE(pos != std::string::npos);
    text.replace(pos, from.size(), to);
    return text;
}

std::unique_ptr<IGameContext> contextWithCustomStatus(const std::string& name) {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string battle = replaceOnce(mem.files["config/battle.json"], "\"stabMultiplier\"",
                                           "\"customStatuses\": [\"drowsy\"], \"stabMultiplier\"");
    const auto dir = std::filesystem::temp_directory_path() / ("pokelib_status_" + name);
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir / "config");
    std::ofstream(dir / "config/battle.json") << battle;
    GameOptions options;
    options.randomSeed = 3;
    options.dataOverrideDirectory = dir;
    return createGameContext(options);
}

class DrowsyStatus final : public IStatusEffect {
public:
    std::string id() const override { return "drowsy"; }
    StatusPhase phase() const override { return StatusPhase::BeforeFlinch; }
    StatusTurn beforeAction(int&, IRandom&, const BattleConfig&) const override { return {false, false, "dozing"}; }
    int residualDamage(int&, int, const BattleConfig&) const override { return 5; }
    int modifySpeed(int speed) const override { return speed * 3; }
};

class HarmlessBurn final : public IStatusEffect {
public:
    std::string id() const override { return "burn"; }
};

std::unique_ptr<IBattleStepper> stepper(IGameContext& game) {
    return createBattleStepper(game.data(), game.random(), game.itemService(), game.battleAis());
}

Pokemon make(IGameContext& game, std::string_view species, int level, std::vector<std::string> moves) {
    PokemonSpec spec;
    spec.speciesId = species;
    spec.level = level;
    spec.natureId = "hardy";
    spec.ivs = StatArray<int>{15, 15, 15, 15, 15, 15};
    spec.moves = std::move(moves);
    return game.pokemonFactory().create(spec);
}

std::size_t countKey(const std::vector<BattleEvent>& events, const std::string& key) {
    return static_cast<std::size_t>(std::count_if(events.begin(), events.end(),
                                                  [&](const BattleEvent& e) { return e.key() == key; }));
}

class Patient final : public IBattleController {
public:
    explicit Patient(int turns) : turns_(turns) {}
    BattleAction chooseAction(const Battle&) override { return turns_-- > 0 ? BattleAction::fight(0) : BattleAction::run(); }
    std::size_t chooseSwitch(const Battle&) override { return 0; }

private:
    int turns_;
};

}

TEST_CASE("the six standard statuses are registered", "[status]") {
    auto game = createGameContext();
    for (const char* id : {"burn", "freeze", "paralysis", "poison", "badPoison", "sleep"})
        CHECK(game->statusEffects().has(id));
    CHECK_FALSE(game->statusEffects().has("drowsy"));
    CHECK(game->statusEffects().missing().empty());
    CHECK(game->statusEffects().effect(Status::None).residualDamage(*std::make_unique<int>(0), 100,
                                                                      game->data().battleConfig()) == 0);
}

TEST_CASE("a status effect needs a declared id and a unique registration", "[status]") {
    auto game = createGameContext();
    CHECK_THROWS_AS(game->statusEffects().add(std::make_unique<DrowsyStatus>()), std::invalid_argument);
    CHECK_THROWS_AS(game->statusEffects().add(std::make_unique<BurnStatusEffect>()), std::invalid_argument);
    CHECK_THROWS_AS(game->statusEffects().add(nullptr), std::invalid_argument);
    CHECK_NOTHROW(game->statusEffects().replace(std::make_unique<BurnStatusEffect>()));
}

TEST_CASE("custom statuses are declared in battle.json and implemented in code", "[status]") {
    auto game = contextWithCustomStatus("declared");
    REQUIRE(game->data().battleConfig().findStatus("drowsy"));
    CHECK(game->statusEffects().missing() == std::vector<std::string>{"drowsy"});
    game->statusEffects().add(std::make_unique<DrowsyStatus>());
    CHECK(game->statusEffects().missing().empty());
    CHECK_THROWS_AS(game->statusEffects().add(std::make_unique<DrowsyStatus>()), std::invalid_argument);
    std::filesystem::remove_all(std::filesystem::temp_directory_path() / "pokelib_status_declared");
}

TEST_CASE("custom statuses are validated", "[status]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string original = mem.files["config/battle.json"];
    auto attempt = [&](const std::string& list) {
        mem.files["config/battle.json"] =
            replaceOnce(original, "\"stabMultiplier\"", "\"customStatuses\": " + list + ", \"stabMultiplier\"");
        return createDataRepository(*core::createJsonService(), mem);
    };
    CHECK_NOTHROW(attempt("[\"drowsy\"]"));
    CHECK_THROWS_WITH(attempt("[\"burn\"]"), ContainsSubstring("customStatuses"));
    CHECK_THROWS_WITH(attempt("[\"a\", \"a\"]"), ContainsSubstring("customStatuses"));
    CHECK_THROWS_WITH(attempt("[\"\"]"), ContainsSubstring("customStatuses"));
}

TEST_CASE("a custom status acts inside the battle", "[status]") {
    auto game = contextWithCustomStatus("battle");
    game->statusEffects().add(std::make_unique<DrowsyStatus>());
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.receivePokemon(make(*game, "pikachu", 20, {"growl"}));
    Pokemon wild = make(*game, "rattata", 20, {"tackle"});
    REQUIRE(wild.setStatus(Status("drowsy")));
    Battle battle = stepper(*game)->start(BattleSetup::againstWild(player, std::move(wild)));
    const int before = battle.active(1).hp();

    const auto turn = stepper(*game)->submit(battle, BattleAction::fight(0));
    CHECK(countKey(turn, "dozing") == 1);
    CHECK(countKey(turn, "residual_damage") == 1);
    CHECK(battle.active(1).hp() == before - 5);
    CHECK(battle.active(1).status() == Status("drowsy"));
    std::filesystem::remove_all(std::filesystem::temp_directory_path() / "pokelib_status_battle");
}

TEST_CASE("a custom status survives a save", "[status]") {
    auto game = contextWithCustomStatus("save");
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.receivePokemon(make(*game, "pikachu", 20, {"growl"}));
    REQUIRE(player.partyMember(0).setStatus(Status("drowsy"), 2));
    const Player loaded = game->saveService().deserialize(game->saveService().serialize(player));
    CHECK(loaded.party()[0].status() == Status("drowsy"));
    CHECK(loaded.party()[0].statusCounter() == 2);
    std::filesystem::remove_all(std::filesystem::temp_directory_path() / "pokelib_status_save");
}

TEST_CASE("replacing a standard status changes its rule", "[status]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.receivePokemon(make(*game, "pikachu", 30, {"scratch"}));
    Pokemon foe = make(*game, "rattata", 30, {"tackle"});
    Battle plain = stepper(*game)->start(BattleSetup::againstWild(player, foe));
    const int normal = computeDamage(game->data(), plain, 0, game->data().move("scratch"), {false, 100});

    Player burnedPlayer = game->trainerFactory().createPlayer("player", "Red");
    Pokemon burned = make(*game, "pikachu", 30, {"scratch"});
    REQUIRE(burned.setStatus(Status::Burn));
    burnedPlayer.receivePokemon(std::move(burned));
    Battle hurt = stepper(*game)->start(BattleSetup::againstWild(burnedPlayer, foe));
    CHECK(computeDamage(game->data(), hurt, 0, game->data().move("scratch"), {false, 100}) < normal);

    game->statusEffects().replace(std::make_unique<HarmlessBurn>());
    CHECK(computeDamage(game->data(), hurt, 0, game->data().move("scratch"), {false, 100}) == normal);
}

TEST_CASE("the game is told when a status starts and ends", "[status]") {
    GameOptions options;
    options.randomSeed = 11;
    auto game = createGameContext(options);
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.receivePokemon(make(*game, "bulbasaur", 8, {"growl"}));
    player.partyMember(player.party().size() - 1).setHeldItem("lum_berry");
    std::vector<EventNotice> seen;
    game->events().addObserver([&](const EventNotice& notice, const Player&) {
        if (notice.id == "status_applied" || notice.id == "status_cured") seen.push_back(notice);
    });
    Patient controller(6);
    Pokemon wild = make(*game, "rattata", 8, {"thunder_wave"});
    while (player.party().size() > 1) player.removeFromParty(0);
    game->battleEngine().run(BattleSetup::againstWild(player, std::move(wild)), controller);

    REQUIRE_FALSE(seen.empty());
    CHECK(seen.front().id == "status_applied");
    CHECK(seen.front().subject == "paralysis");
    CHECK(seen.front().index == 0);
    CHECK(std::any_of(seen.begin(), seen.end(), [](const EventNotice& n) { return n.id == "status_cured"; }));
}

TEST_CASE("the status events are registered and empty", "[status]") {
    auto game = createGameContext();
    CHECK(game->events().has("status_applied"));
    CHECK(game->events().has("status_cured"));
}
