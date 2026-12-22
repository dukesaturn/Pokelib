#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <chrono>
#include <thread>

#include "Components.hpp"
#include "pokelib/Services.hpp"

using namespace pokelib;
using namespace std::chrono_literals;

namespace {

struct Run {
    std::vector<BattleStep> steps;
    std::vector<BattlePrompt> prompts;
    BattleFinished finished;
    bool done = false;
};

template <typename Respond>
Run play(IBattleSession& session, Respond respond) {
    Run run;
    const auto deadline = std::chrono::steady_clock::now() + 20s;
    while (!run.done && std::chrono::steady_clock::now() < deadline) {
        auto update = session.poll();
        if (!update) {
            std::this_thread::sleep_for(1ms);
            continue;
        }
        if (const auto* step = std::get_if<BattleStep>(&*update)) {
            run.steps.push_back(*step);
        } else if (const auto* prompt = std::get_if<BattlePrompt>(&*update)) {
            run.prompts.push_back(*prompt);
            session.answer(respond(*prompt));
        } else {
            run.finished = std::get<BattleFinished>(*update);
            run.done = true;
        }
    }
    return run;
}

struct Fixture {
    std::unique_ptr<IGameContext> game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();

    explicit Fixture(const std::string& species = "charizard", int level = 50) {
        player.receivePokemon(game->pokemonFactory().create(species, level));
    }
};

}

TEST_CASE("a wild session streams steps and prompts until it finishes", "[session]") {
    Fixture f;
    f.player.bag().add("potion", 2);
    std::vector<Pokemon> wild;
    wild.push_back(f.game->pokemonFactory().create("rattata", 3));
    auto session = f.game->battleSessions().wild(f.player, std::move(wild));

    const Run run = play(*session, [](const BattlePrompt&) { return BattleAction::fight(0); });
    REQUIRE(run.done);
    CHECK(run.finished.error.empty());
    CHECK(run.finished.outcome == BattleOutcome::Won);
    CHECK_FALSE(run.steps.empty());
    CHECK_FALSE(run.steps.front().message.empty());
    REQUIRE_FALSE(run.prompts.empty());

    const BattlePrompt& first = run.prompts.front();
    CHECK(first.menu.canRun);
    CHECK(first.menu.canSwitch);
    CHECK_FALSE(first.menu.forcedSwitch);
    CHECK(first.menu.moves.size() == f.player.party()[0].moves().size());
    CHECK(first.menu.bench.empty());
    CHECK(first.fighters.size() == 2);
    CHECK(first.fighters[0].side == 0);
    CHECK(first.fighters[1].side == 1);
    CHECK(first.fighters[1].species == "rattata");

    const bool changed = std::ranges::any_of(run.steps, [](const BattleStep& step) { return step.change.has_value(); });
    CHECK(changed);
    const bool attacked = std::ranges::any_of(run.steps, [](const BattleStep& step) {
        return step.change && step.change->kind == BattleChange::Kind::Attack && !step.change->typeId.empty();
    });
    CHECK(attacked);
    const bool fainted = std::ranges::any_of(run.steps, [](const BattleStep& step) {
        return step.change && step.change->kind == BattleChange::Kind::Faint && step.change->fighter.side == 1;
    });
    CHECK(fainted);
}

TEST_CASE("a trainer session cannot be run from", "[session]") {
    Fixture f;
    f.player.setLocation(Location{"route_1", {20, 9}, {}, {}, {}});
    auto session = f.game->battleSessions().trainer(f.player, "youngster_joey");
    const Run run = play(*session, [](const BattlePrompt&) { return BattleAction::fight(0); });
    REQUIRE(run.done);
    INFO(run.finished.error);
    CHECK(run.finished.outcome == BattleOutcome::Won);
    REQUIRE_FALSE(run.prompts.empty());
    CHECK_FALSE(run.prompts.front().menu.canRun);
    CHECK(f.game->trainerEncounters().defeated(f.player, "youngster_joey"));
}

TEST_CASE("running away ends a wild session", "[session]") {
    Fixture f("rattata", 2);
    std::vector<Pokemon> wild;
    wild.push_back(f.game->pokemonFactory().create("pidgey", 50));
    auto session = f.game->battleSessions().wild(f.player, std::move(wild));
    const Run run = play(*session, [](const BattlePrompt&) { return BattleAction::run(); });
    REQUIRE(run.done);
    CHECK((run.finished.outcome == BattleOutcome::Escaped || run.finished.outcome == BattleOutcome::Lost));
}

TEST_CASE("items and the bench are offered to the player", "[session]") {
    Fixture f;
    f.player.receivePokemon(f.game->pokemonFactory().create("pikachu", 10));
    f.player.bag().add("potion", 2);
    f.player.partyMember(0).takeDamage(100);
    std::vector<Pokemon> wild;
    wild.push_back(f.game->pokemonFactory().create("rattata", 2));
    auto session = f.game->battleSessions().wild(f.player, std::move(wild));

    bool once = true;
    const Run run = play(*session, [&](const BattlePrompt&) {
        if (once) {
            once = false;
            return BattleAction::useItem("potion", 0);
        }
        return BattleAction::fight(0);
    });
    REQUIRE(run.done);
    REQUIRE(run.prompts.size() >= 2);
    const BattleMenu& menu = run.prompts[0].menu;
    REQUIRE(menu.items.size() == 1);
    CHECK(menu.items[0].id == "potion");
    CHECK(menu.items[0].count == 2);
    CHECK_FALSE(menu.items[0].ball);
    CHECK_FALSE(menu.items[0].targets.empty());
    REQUIRE(menu.bench.size() == 1);
    CHECK(menu.bench[0].index == 1);
    REQUIRE(run.prompts[1].menu.items.size() == 1);
    CHECK(run.prompts[1].menu.items[0].count == 1);
}

TEST_CASE("a standalone menu lists the legal choices", "[session]") {
    Fixture f;
    f.player.receivePokemon(f.game->pokemonFactory().create("pikachu", 10));
    f.player.bag().add("potion", 1);
    f.player.partyMember(0).takeDamage(5);
    auto stepper = createBattleStepper(f.game->data(), f.game->random(), f.game->itemService(), f.game->battleAis());
    std::vector<Pokemon> wild;
    wild.push_back(f.game->pokemonFactory().create("rattata", 2));
    const Battle battle = stepper->start(BattleSetup::againstWild(f.player, std::move(wild)));

    const BattleMenu menu = f.game->battleSessions().menu(battle, 0, false);
    CHECK(menu.canRun);
    CHECK(menu.moves.size() == f.player.party()[0].moves().size());
    CHECK(menu.bench.size() == 1);
    REQUIRE(menu.items.size() == 1);
    CHECK_FALSE(menu.items[0].targets.empty());

    const BattleMenu forced = f.game->battleSessions().menu(battle, 0, true);
    CHECK(forced.forcedSwitch);
    CHECK(forced.moves.empty());
    CHECK(forced.items.empty());
    CHECK(forced.bench.size() == 1);
}

TEST_CASE("dropping a session mid battle stops it cleanly", "[session]") {
    Fixture f;
    std::vector<Pokemon> wild;
    wild.push_back(f.game->pokemonFactory().create("rattata", 3));
    auto session = f.game->battleSessions().wild(f.player, std::move(wild));
    const auto deadline = std::chrono::steady_clock::now() + 10s;
    bool prompted = false;
    while (!prompted && std::chrono::steady_clock::now() < deadline) {
        const auto update = session->poll();
        if (update && std::holds_alternative<BattlePrompt>(*update)) prompted = true;
        else std::this_thread::sleep_for(1ms);
    }
    CHECK(prompted);
    session.reset();
    SUCCEED();
}
