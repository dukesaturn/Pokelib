#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    GameOptions options;
    options.language = "en";
    auto game = createGameContext(withExampleWorld(options));
    ILocalizationService& loc = game->localization();

    std::cout << "available languages:";
    for (const auto& id : loc.languages()) std::cout << ' ' << id << " (" << loc.languageName(id) << ")";
    std::cout << '\n';

    for (const auto& id : loc.languages()) {
        loc.setLanguage(id);
        std::cout << '[' << id << "] " << loc.text("species.pikachu") << " knows "
                  << loc.text("move.thunderbolt") << ", type " << loc.text("type.electric")
                  << ", nature " << loc.text("nature.adamant") << '\n';
    }

    std::cout << "missing key falls back to the key itself: " << loc.text("no.such.key") << '\n';
    return 0;
}
