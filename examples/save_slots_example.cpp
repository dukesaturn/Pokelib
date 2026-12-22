#include <filesystem>
#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld());
    const auto dir = std::filesystem::temp_directory_path() / "pokelib_slots_example";
    std::filesystem::remove_all(dir);
    auto slots = game->saveSlots(dir);

    for (const auto& [slot, name] : {std::pair{"slot_1", "Red"}, std::pair{"slot_2", "Blue"}}) {
        GameState state = game->newGame("player", name);
        state.player().receivePokemon(game->pokemonFactory().create("charmander", 12));
        state.addPlayTime(3600);
        slots->save(slot, state);
    }

    for (const SaveSlotInfo& info : slots->list()) {
        if (!info.valid) {
            std::cout << info.slot << ": broken (" << info.error << ")\n";
            continue;
        }
        std::cout << info.slot << ": " << info.summary.playerName << ", " << info.summary.partySize << " Pokémon, "
                  << info.summary.playTimeSeconds / 3600 << " h, on " << info.summary.mapId << "\n";
    }

    GameState loaded = slots->load("slot_2");
    std::cout << "loaded " << loaded.player().name() << "\n";
    slots->remove("slot_1");
    std::cout << "slots left: " << slots->list().size() << "\n";
    std::filesystem::remove_all(dir);
    return 0;
}
