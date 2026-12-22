#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

namespace {
void print(const pokelib::ItemUseResult& result) {
    for (const auto& message : result.messages) std::cout << "  " << message << '\n';
}
}

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld(GameOptions{.randomSeed = 1}));
    IItemService& items = game->itemService();

    Bag bag(game->data());
    bag.add("potion", 3);
    bag.add("antidote", 1);
    bag.add("thunder_stone", 1);
    bag.add("rare_candy", 2);
    bag.add("poke_ball", 10);

    std::cout << "Bag:\n";
    for (const auto& entry : bag.entries())
        std::cout << "  " << game->localization().text("item." + entry.itemId) << " x" << entry.quantity << '\n';

    Pokemon pikachu = game->pokemonFactory().create("pikachu", 20);
    pikachu.takeDamage(25);
    pikachu.setStatus(Status::Poison);
    std::cout << "\nPikachu " << pikachu.hp() << '/' << pikachu.maxHp() << '\n';

    std::cout << "Using a Potion:\n";
    print(items.useFromBag(bag, "potion", pikachu));

    std::cout << "Using an Antidote:\n";
    print(items.useFromBag(bag, "antidote", pikachu));

    std::cout << "Using an Antidote again (none left):\n";
    print(items.useFromBag(bag, "antidote", pikachu));

    std::cout << "Using a Rare Candy:\n";
    print(items.useFromBag(bag, "rare_candy", pikachu));

    std::cout << "Using a Thunder Stone:\n";
    ItemUseResult stone = items.useFromBag(bag, "thunder_stone", pikachu);
    print(stone);
    std::cout << "Now a " << pikachu.species().id << " at level " << pikachu.level() << '\n';

    std::cout << "\nPotions left: " << bag.count("potion") << '\n';
    return 0;
}
