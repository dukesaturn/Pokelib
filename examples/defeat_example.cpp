#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld());
    IDefeatService& defeat = game->defeat();
    const DefeatRule& rule = game->data().worldConfig().defeat;
    std::cout << "rule: lose " << rule.moneyLossPercent << "% of the money (at most " << rule.moneyLossMax
              << "), return to " << defeatReturnId(rule.returnTo) << '\n';

    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.receivePokemon(game->pokemonFactory().create("pidgey", 10));
    player.addMoney(2000);

    player.setLocation(Location{"marlow", {9, 20}, {}, {}, {}});
    game->world().enter(player);
    game->center().heal(player);
    std::cout << "last center: " << player.lastCenter()->buildingId << '\n';

    player.setLocation(Location{"route_1", {10, 3}, {}, {}, {}});
    player.partyMember(0).takeDamage(player.partyMember(0).hp());
    std::cout << "the party fainted at " << player.location().mapId << ", money " << player.money() << '\n';

    const auto result = defeat.resolve(player, BattleOutcome::Lost);
    std::cout << "money lost: " << result->moneyLost << ", money now " << player.money() << '\n';
    std::cout << "back in " << player.location().mapId << " inside '" << player.location().buildingId
              << "', at the last center: " << (result->atLastCenter ? "yes" : "no") << '\n';
    std::cout << "party healed: " << player.partyMember(0).hp() << "/" << player.partyMember(0).maxHp() << '\n';
    std::cout << "won battle resolved: " << (defeat.resolve(player, BattleOutcome::Won) ? "yes" : "no") << '\n';
    return 0;
}
