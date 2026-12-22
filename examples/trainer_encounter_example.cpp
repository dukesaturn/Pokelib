#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    GameOptions options;
    options.randomSeed = 5;
    auto game = createGameContext(withExampleWorld(options));
    ITrainerEncounterService& trainers = game->trainerEncounters();
    ILocalizationService& text = game->localization();

    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.receivePokemon(game->pokemonFactory().create("charizard", 60));
    player.setLocation(Location{"route_1", {20, 12}, {}, {}, {}});
    auto pilot = createAiController(game->battleAis().create("greedy"));

    std::cout << "walking up the road...\n";
    while (!trainers.spotter(player)) game->world().move(player, Direction::Up);
    const std::string trainerId = *trainers.spotter(player);
    std::cout << "spotted at " << player.location().position.x << "," << player.location().position.y << " by "
              << text.text(game->data().trainer(trainerId).nameKey) << "!\n";

    const BattleOutcome outcome = trainers.challenge(player, trainerId, *pilot);
    std::cout << (outcome == BattleOutcome::Won ? "won" : "lost") << ", money " << player.money() << '\n';
    std::cout << "defeated: " << (trainers.defeated(player, trainerId) ? "yes" : "no") << ", spotted again: "
              << (trainers.spotter(player) ? "yes" : "no") << '\n';
    return 0;
}
