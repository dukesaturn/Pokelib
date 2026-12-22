#include <algorithm>
#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/status/StandardStatuses.hpp"

namespace {

class HeavyBurn final : public pokelib::IStatusEffect {
public:
    std::string id() const override { return pokelib::BurnStatusEffect::kId; }
    double physicalAttackMultiplier(const pokelib::BattleConfig&) const override { return 0.25; }
    int residualDamage(int&, int maxHp, const pokelib::BattleConfig&) const override {
        return std::max(1, maxHp / 4);
    }
};

class ThreeTurns final : public pokelib::IBattleController {
public:
    pokelib::BattleAction chooseAction(const pokelib::Battle&) override {
        return turns_-- > 0 ? pokelib::BattleAction::fight(0) : pokelib::BattleAction::run();
    }
    std::size_t chooseSwitch(const pokelib::Battle&) override { return 0; }

private:
    int turns_ = 3;
};

int burnedHpAfterThreeTurns(pokelib::IGameContext& game) {
    pokelib::Player player = game.trainerFactory().createPlayer("player", "Red");
    pokelib::PokemonSpec spec;
    spec.speciesId = "snorlax";
    spec.level = 50;
    spec.moves = {"growl"};
    pokelib::Pokemon burned = game.pokemonFactory().create(spec);
    burned.setStatus(pokelib::Status::Burn);
    player.receivePokemon(std::move(burned));
    pokelib::Pokemon wild = game.pokemonFactory().create("rattata", 3);
    ThreeTurns controller;
    game.battleEngine().run(pokelib::BattleSetup::againstWild(player, std::move(wild)), controller);
    return player.party()[0].hp();
}

}

int main() {
    pokelib::GameOptions options;
    options.randomSeed = 4;
    auto game = pokelib::createGameContext(withExampleWorld(options));

    std::cout << "standard statuses without a behaviour: " << game->statusEffects().missing().size() << '\n';
    std::cout << "hp after burning with the standard rule: " << burnedHpAfterThreeTurns(*game) << '\n';

    int applied = 0;
    game->events().addObserver([&](const pokelib::EventNotice& notice, const pokelib::Player&) {
        if (notice.id == "status_applied") ++applied;
    });
    game->statusEffects().replace(std::make_unique<HeavyBurn>());
    std::cout << "hp after burning with my rule: " << burnedHpAfterThreeTurns(*game) << '\n';
    std::cout << "status_applied events seen: " << applied << '\n';
    return 0;
}
