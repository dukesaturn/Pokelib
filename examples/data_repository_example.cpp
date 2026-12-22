#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main(int argc, char** argv) {
    using namespace pokelib;

    GameOptions options;
    if (argc > 1) options.dataOverrideDirectory = argv[1];

    try {
        auto game = createGameContext(withExampleWorld(options));
        IDataRepository& data = game->data();

        const TypeChart& types = data.types();
        std::cout << types.size() << " types. fire -> grass x"
                  << types.effectiveness("fire", "grass") << ", normal -> ghost x"
                  << types.effectiveness("normal", "ghost") << '\n';

        const Nature& adamant = data.nature("adamant");
        std::cout << "adamant: +" << statId(*adamant.increase) << " -" << statId(*adamant.decrease)
                  << ", attack x" << adamant.modifierPercent(Stat::Attack, data.gameConfig())
                  << "%\n";

        const GrowthRate& growth = data.growthRate("medium_slow");
        std::cout << "medium_slow: level 50 at " << growth.expForLevel(50)
                  << " exp; with 100000 exp -> level " << growth.levelForExp(100000) << '\n';

        const SpeciesData& pikachu = data.species("pikachu");
        std::cout << "pikachu: dex " << pikachu.dexNumber << ", base speed "
                  << pikachu.baseStats[index(Stat::Speed)] << ", types "
                  << types.id(pikachu.types[0]) << ", learnset size " << pikachu.learnset.size()
                  << '\n';

        const MoveData& ember = data.move("ember");
        std::cout << "ember: power " << ember.power << ", pp " << ember.pp << ", "
                  << ember.effects.size() << " effect(s), type " << types.id(ember.type) << '\n';

        std::cout << data.allSpecies().size() << " species, " << data.allMoves().size()
                  << " moves, party max " << data.gameConfig().maxPartySize << '\n';
    } catch (const DataError& e) {
        std::cerr << "Invalid data: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
