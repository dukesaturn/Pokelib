#include <iostream>
#include <queue>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

namespace {

class ConsoleObserver final : public pokelib::IBattleObserver {
public:
    explicit ConsoleObserver(const pokelib::ILocalizationService& localization) : localization_(localization) {}

    void onEvent(const pokelib::BattleEvent& event) override {
        std::cout << "  " << pokelib::describeBattleEvent(event, localization_) << '\n';
    }

private:
    const pokelib::ILocalizationService& localization_;
};

class ScriptedController final : public pokelib::IBattleController {
public:
    explicit ScriptedController(std::queue<std::size_t> moves) : moves_(std::move(moves)) {}

    pokelib::BattleAction chooseAction(const pokelib::Battle& battle) override {
        if (moves_.empty()) return pokelib::BattleAction::run();
        const std::size_t slot = moves_.front();
        moves_.pop();
        return battle.pendingSwitchSlot() ? pokelib::BattleAction::run() : pokelib::BattleAction::fight(slot);
    }

    std::size_t chooseSwitch(const pokelib::Battle& battle) override {
        const auto& party = battle.trainer(0).party();
        for (std::size_t i = 0; i < party.size(); ++i)
            if (!party[i].isFainted() && !battle.isActive(0, i)) return i;
        return 0;
    }

private:
    std::queue<std::size_t> moves_;
};

class HistoryController final : public pokelib::IBattleController {
public:
    pokelib::BattleAction chooseAction(const pokelib::Battle& battle) override {
        const pokelib::Pokemon& mine = battle.active(0);
        std::cout << "  [ally is " << mine.species().id << " (really " << mine.snapshot().speciesId << "), "
                  << mine.moves().size() << " moves, history:";
        for (const pokelib::HistoryEntry& entry : battle.history().entries())
            if (entry.kind == pokelib::HistoryKind::MoveUsed) std::cout << " t" << entry.turn << ":" << entry.moveId;
        std::cout << "]\n";
        return ++turns_ == 1 ? pokelib::BattleAction::fight(0) : pokelib::BattleAction::run();
    }

    std::size_t chooseSwitch(const pokelib::Battle& battle) override { return *battle.trainer(0).firstAbleIndex(); }

private:
    int turns_ = 0;
};

pokelib::Pokemon make(pokelib::IGameContext& game, std::string_view species, int level,
                      std::vector<std::string> moves) {
    pokelib::PokemonSpec spec;
    spec.speciesId = species;
    spec.level = level;
    spec.moves = std::move(moves);
    return game.pokemonFactory().create(spec);
}

}

int main() {
    using namespace pokelib;

    GameOptions options;
    options.randomSeed = 5;
    auto game = createGameContext(withExampleWorld(options));
    ConsoleObserver observer(game->localization());

    std::cout << "== Skull Bash charges, Seismic Toss deals the user's level, Protect blocks ==\n";
    Player red = game->trainerFactory().createPlayer("red", "Red");
    red.receivePokemon(make(*game, "venusaur", 50, {"skull_bash", "seismic_toss", "protect"}));
    ScriptedController first(std::queue<std::size_t>({0, 0, 1, 2}));
    game->battleEngine().run(BattleSetup::againstWild(red, make(*game, "snorlax", 50, {"wrap"})), first, observer);

    std::cout << "\n== U-turn: the user leaves and the controller picks the next Pokémon ==\n";
    Player blue = game->trainerFactory().createPlayer("blue", "Blue");
    blue.receivePokemon(make(*game, "butterfree", 40, {"u_turn"}));
    blue.receivePokemon(make(*game, "pikachu", 30, {"tackle"}));
    ScriptedController second(std::queue<std::size_t>({0, 0}));
    game->battleEngine().run(BattleSetup::againstWild(blue, make(*game, "snorlax", 60, {"growl"})), second, observer);

    std::cout << "\n== Transform, with the battle history read by the controller ==\n";
    Player green = game->trainerFactory().createPlayer("green", "Green");
    green.receivePokemon(make(*game, "ditto", 30, {"transform"}));
    HistoryController watcher;
    game->battleEngine().run(
        BattleSetup::againstWild(green, make(*game, "venusaur", 50, {"vine_whip", "growl"})), watcher, observer);
    std::cout << "\n== Terrain, held items and a battle form ==\n";
    Player gold = game->trainerFactory().createPlayer("gold", "Gold");
    gold.receivePokemon(make(*game, "charizard", 50, {"scratch"}));
    gold.partyMember(0).setHeldItem("charizardite");
    HistoryController third;
    game->battleEngine().run(
        BattleSetup::againstWild(gold, make(*game, "snorlax", 40, {"growl"})).withTerrain("grassy"), third, observer);
    std::cout << "after the battle the holder is " << gold.party()[0].species().id << " again\n";
    std::cout << "after the battle ditto is " << green.party()[0].species().id << " again\n";
    return 0;
}
