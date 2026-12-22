#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    auto first = createGameContext(withExampleWorld(GameOptions{.randomSeed = 42}));
    auto second = createGameContext(withExampleWorld(GameOptions{.randomSeed = 42}));

    std::cout << "same seed, same sequence:";
    for (int i = 0; i < 5; ++i) {
        const int a = first->random().nextInt(1, 100);
        const int b = second->random().nextInt(1, 100);
        std::cout << ' ' << a << (a == b ? "" : "!=");
    }
    std::cout << '\n';

    auto game = createGameContext(withExampleWorld());
    IRandom& random = game->random();
    int hits = 0;
    for (int i = 0; i < 1000; ++i)
        if (random.chance(30)) ++hits;
    std::cout << "chance(30) hit " << hits << " times out of 1000\n";
    std::cout << "nextDouble: " << random.nextDouble() << '\n';
    return 0;
}
