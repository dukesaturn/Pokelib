#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/events/StandardEvents.hpp"

namespace {

class GenerousDefeat final : public pokelib::IGameEvent {
public:
    std::string id() const override { return pokelib::DefeatEvent::kId; }
    void run(pokelib::EventContext& context) override {
        context.player.healAll();
        context.player.addMoney(100);
    }
};

class MyStart final : public pokelib::IGameEvent {
public:
    std::string id() const override { return pokelib::NewGameEvent::kId; }
    void run(pokelib::EventContext& context) override {
        context.player.addMoney(1234);
        context.player.receivePokemon(context.game.pokemonFactory().create("eevee", 5));
    }
};

class Congratulations final : public pokelib::IGameEvent {
public:
    std::string id() const override { return pokelib::EvolutionEvent::kId; }
    void run(pokelib::EventContext& context) override {
        std::cout << "evolution: it became " << context.subject << "\n";
    }
};

class Welcome final : public pokelib::IGameEvent {
public:
    std::string id() const override { return pokelib::MapEnterEvent::kId; }
    void run(pokelib::EventContext& context) override {
        std::cout << "map_enter: welcome to '" << context.subject << "'\n";
        context.player.markVisited(context.subject);
    }
};

}

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld());
    for (const char* id : {HealPartyEvent::kId, NewGameEvent::kId, DefeatEvent::kId, VictoryEvent::kId,
                           HallOfFameEvent::kId})
        std::cout << "standard event '" << id << "': " << (game->events().has(id) ? "registered" : "missing") << '\n';

    GameState state = game->newGame("player", "Red");
    std::cout << "standard new game: " << state.player().party().size() << " Pokemon, " << state.player().money()
              << " coins (set in config/newgame.json)\n";

    state.player().receivePokemon(game->pokemonFactory().create("pikachu", 5));
    state.player().partyMember(0).takeDamage(4);
    game->events().run(state.player(), HealPartyEvent::kId);
    std::cout << "after heal_party, HP " << state.player().party()[0].hp() << "/" << state.player().party()[0].maxHp()
              << '\n';

    game->events().replace(std::make_unique<MyStart>());
    GameState mine = game->newGame("player", "Blue");
    std::cout << "own new_game event: " << mine.player().money() << " coins, " << mine.player().party().size()
              << " Pokemon\n";

    game->events().replace(std::make_unique<GenerousDefeat>());
    const auto defeat = game->defeat().resolve(state.player(), BattleOutcome::Lost);
    std::cout << "own defeat event: lost " << (defeat ? defeat->moneyLost : -1) << " coins, money now "
              << state.player().money() << '\n';

    game->events().replace(std::make_unique<Welcome>());
    const auto& house = game->data().map("dawnbrook").buildings[0];
    state.player().setLocation(pokelib::Location{"dawnbrook", {house.door.x, house.door.y + 1}, {}, {}, {}});
    game->exploration().step(state, Direction::Up);

    int notices = 0;
    const int handle = game->events().addObserver(
        [&](const pokelib::EventNotice& notice, const pokelib::Player&) {
            ++notices;
            std::cout << "observed '" << notice.id << "' about '" << notice.subject << "'\n";
        });
    game->events().replace(std::make_unique<Congratulations>());
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 20));
    game->evolutions().evolve(state.player(), state.player().party().size() - 1);
    game->events().removeObserver(handle);

    auto& player = state.player();
    std::cout << "obedience level: " << game->obedience().level(player) << '\n';
    game->events().run(player, "badge_earned", pokelib::EventPayload{"boulder", pokelib::kNoPartyIndex, 20});
    std::cout << "after a badge: " << game->obedience().level(player) << '\n';
    const auto where = game->center().receiveItem(player, "potion", 3);
    std::cout << "found item went to the " << (where == pokelib::ItemDestination::Bag ? "bag" : "PC") << '\n';
    std::cout << "caught species: " << game->pokedex().caughtCount(player) << ", events observed: " << notices << '\n';
    return 0;
}
