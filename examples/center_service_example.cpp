#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld());
    ICenterService& center = game->center();

    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.receivePokemon(game->pokemonFactory().create("pidgey", 10));
    player.receivePokemon(game->pokemonFactory().create("rattata", 10));
    player.partyMember(0).takeDamage(8);
    player.partyMember(0).setStatus(Status::Poison);
    player.setLocation(Location{"marlow", {9, 20}, {}, {}, {}});

    std::cout << "outside, can heal: " << (center.canHeal(player) ? "yes" : "no") << '\n';
    game->world().enter(player);
    std::cout << "inside, can heal: " << (center.canHeal(player) ? "yes" : "no")
              << ", can use the PC: " << (center.canUsePc(player) ? "yes" : "no") << '\n';

    std::cout << "before: " << player.party()[0].hp() << "/" << player.party()[0].maxHp() << '\n';
    center.heal(player);
    std::cout << "after: " << player.party()[0].hp() << "/" << player.party()[0].maxHp() << '\n';

    std::cout << "deposit the second Pokemon: " << (center.deposit(player, 1) ? "ok" : "refused") << ", party "
              << player.party().size() << ", in the PC " << player.pc().count() << '\n';
    std::cout << "withdraw it: " << (center.withdraw(player, 0, 0) ? "ok" : "refused") << ", party "
              << player.party().size() << '\n';
    return 0;
}
