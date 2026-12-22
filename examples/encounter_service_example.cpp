#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

namespace {

class RunAwayController final : public pokelib::IBattleController {
public:
    pokelib::BattleAction chooseAction(const pokelib::Battle&) override { return pokelib::BattleAction::run(); }

    std::size_t chooseSwitch(const pokelib::Battle& battle) override { return *battle.trainer(0).firstAbleIndex(); }
};

class ConsoleObserver final : public pokelib::IBattleObserver {
public:
    explicit ConsoleObserver(const pokelib::ILocalizationService& localization) : localization_(localization) {}

    void onEvent(const pokelib::BattleEvent& event) override {
        std::cout << "    " << pokelib::describeBattleEvent(event, localization_) << '\n';
    }

private:
    const pokelib::ILocalizationService& localization_;
};

}

int main() {
    using namespace pokelib;

    GameOptions options;
    options.randomSeed = 21;
    auto game = createGameContext(withExampleWorld(options));
    ILocalizationService& text = game->localization();

    std::cout << "Route 1, grass, at 23:00:\n";
    for (const auto& entry : game->encounters().table("route_1", "grass", 23))
        std::cout << "  " << text.text("species." + entry.speciesId) << " L" << entry.minLevel << "-" << entry.maxLevel
                  << " weight " << entry.weight << '\n';

    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.receivePokemon(game->pokemonFactory().create("charmander", 12));
    player.setLocation(Location{"route_1", {10, 3}, {}, {}, {}});

    ConsoleObserver observer(text);
    RunAwayController runAway;
    const int hour = 23;
    for (int step = 1; step <= 300; ++step) {
        game->world().move(player, step % 2 == 0 ? Direction::Left : Direction::Right);
        if (auto wild = game->encounters().onStep(player, hour)) {
            std::cout << "\nstep " << step << ": a wild " << text.text("species." + wild->species().id) << " L"
                      << wild->level() << " appears!\n";
            game->battleEngine().run(BattleSetup::againstWild(player, std::move(*wild)), runAway, observer);
            break;
        }
    }
    return 0;
}
