#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

namespace {

using namespace pokelib;

class GameIntro final : public IDescriptiveEvent {
public:
    std::string id() const override { return "game_intro"; }

    void prepare(DescriptiveContext& context) override {
        std::cout << "  prepare: the world is frozen, the next scene is queued\n";
        context.events.then("first_gift");
    }

    void run(DescriptiveContext& context) override {
        std::cout << "  run: the professor welcomes " << context.player.name() << " (animations, videos, choices...)\n";
    }

    void finish(DescriptiveContext&) override { std::cout << "  finish: the intro is over\n"; }
};

class FirstGift final : public IDescriptiveEvent {
public:
    std::string id() const override { return "first_gift"; }

    void run(DescriptiveContext& context) override {
        std::cout << "  run: the professor hands over a Pokémon\n";
        context.player.receivePokemon(context.game.pokemonFactory().create("charmander", 5));
    }
};

}

int main() {
    auto game = createGameContext(withExampleWorld());
    IDescriptiveEventService& events = game->descriptiveEvents();
    events.add(std::make_unique<GameIntro>());
    events.add(std::make_unique<FirstGift>());

    Player player = game->trainerFactory().createPlayer("player", "Red");

    std::cout << "start game_intro\n";
    events.start(player, "game_intro");
    std::cout << "frozen: " << (events.frozen() ? "yes" : "no") << ", can walk: "
              << (game->world().move(player, Direction::Left).allowed() ? "yes" : "no") << '\n';

    std::cout << "the game decides when to run it\n";
    events.execute(player);
    std::cout << "something queued: " << (events.hasNext() ? "yes" : "no") << ", frozen: "
              << (events.frozen() ? "yes" : "no") << '\n';

    std::cout << "start the next one\n";
    events.startNext(player);
    events.execute(player);
    std::cout << "frozen: " << (events.frozen() ? "yes" : "no") << ", party: " << player.party().size()
              << ", ran intro: " << (events.hasRun(player, "game_intro") ? "yes" : "no") << '\n';
    return 0;
}
