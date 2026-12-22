#include <chrono>
#include <iostream>
#include <thread>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;
    using namespace std::chrono_literals;

    auto game = createGameContext(withExampleWorld(GameOptions{std::nullopt, "en", 3}));
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.receivePokemon(game->pokemonFactory().create("charizard", 40));
    player.bag().add("potion", 3);

    std::vector<Pokemon> wild;
    wild.push_back(game->pokemonFactory().create("rattata", 4));
    auto session = game->battleSessions().wild(player, std::move(wild));

    bool finished = false;
    while (!finished) {
        const auto update = session->poll();
        if (!update) {
            std::this_thread::sleep_for(1ms);
            continue;
        }
        if (const auto* step = std::get_if<BattleStep>(&*update)) {
            std::cout << step->message << '\n';
        } else if (const auto* prompt = std::get_if<BattlePrompt>(&*update)) {
            const BattleMenu& menu = prompt->menu;
            std::cout << "[menu] " << menu.moves.size() << " moves, " << menu.items.size() << " item kinds, "
                      << menu.bench.size() << " on the bench, run " << (menu.canRun ? "allowed" : "not allowed") << '\n';
            for (const BattleFighter& fighter : prompt->fighters)
                std::cout << "  " << fighter.name << " " << fighter.hp << "/" << fighter.maxHp << '\n';
            session->answer(BattleAction::fight(0));
        } else {
            std::cout << "outcome: " << static_cast<int>(std::get<BattleFinished>(*update).outcome) << '\n';
            finished = true;
        }
    }
    return 0;
}
