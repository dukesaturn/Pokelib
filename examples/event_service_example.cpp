#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

namespace {

using namespace pokelib;

class ChooseStarter final : public IGameEvent {
public:
    std::string id() const override { return "choose_starter"; }

    void run(EventContext& context) override {
        std::cout << "  \"Take this Pokémon, " << context.player.name() << "!\"\n";
        context.player.receivePokemon(context.game.pokemonFactory().create("charmander", 5));
        context.game.story().set(context.player, "has_starter");
    }
};

class MeetRival final : public IGameEvent {
public:
    std::string id() const override { return "meet_rival"; }

    void run(EventContext& context) override {
        Npc rival = context.game.trainerFactory().createNpc("rival_blue");
        auto pilot = createAiController(context.game.battleAis().create("greedy"));
        std::cout << "  The rival challenges you!\n";
        const BattleOutcome outcome = context.game.battleEngine().run(
            BattleSetup::againstTrainer(context.player, rival), *pilot);
        std::cout << "  " << (outcome == BattleOutcome::Won ? "You won." : "You lost.") << '\n';
        context.game.story().set(context.player, "met_rival");
    }
};

}

int main() {
    GameOptions options;
    options.randomSeed = 8;
    auto game = createGameContext(withExampleWorld(options));
    IEventService& events = game->events();

    events.add(std::make_unique<ChooseStarter>());
    events.add(std::make_unique<MeetRival>());
    std::cout << "events not written yet that the maps use: " << events.missing().size() << '\n';

    Player player = game->trainerFactory().createPlayer("player", "Red");
    std::cout << "has run choose_starter: " << (events.hasRun(player, "choose_starter") ? "yes" : "no") << '\n';

    std::cout << "running choose_starter\n";
    events.run(player, "choose_starter");
    std::cout << "party: " << player.party().size() << ", has run: " << (events.hasRun(player, "choose_starter") ? "yes" : "no")
              << ", flag event:choose_starter: " << (player.hasFlag("event:choose_starter") ? "set" : "unset") << '\n';

    std::cout << "running meet_rival\n";
    events.run(player, "meet_rival");
    std::cout << "story satisfied for [event:meet_rival]: "
              << (game->story().satisfied(player, {"event:meet_rival"}) ? "yes" : "no") << '\n';

    try {
        events.run(player, "fly_to_the_moon");
    } catch (const WorldError& e) {
        std::cout << "expected error: " << e.what() << '\n';
    }
    return 0;
}
