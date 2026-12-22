#include <algorithm>
#include <numeric>

#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class BreedingService final : public IBreedingService {
public:
    BreedingService(const IDataRepository& data, IRandom& random, const IPokemonFactory& factory,
                    IEventService& events)
        : data_(data), random_(random), factory_(factory), events_(events) {}

    bool compatible(const Pokemon& first, const Pokemon& second) const override {
        if (first.isEgg() || second.isEgg()) return false;
        const Gender a = first.gender();
        const Gender b = second.gender();
        const bool opposite = (a == Gender::Male && b == Gender::Female) || (a == Gender::Female && b == Gender::Male);
        if (!opposite) return false;
        const auto& groups = first.species().eggGroups;
        return std::any_of(groups.begin(), groups.end(), [&](const std::string& group) {
            const auto& other = second.species().eggGroups;
            return std::find(other.begin(), other.end(), group) != other.end();
        });
    }

    int eggChancePercent(const Pokemon& first, const Pokemon& second) const override {
        if (!compatible(first, second)) return 0;
        const GameConfig& config = data_.gameConfig();
        return first.species().id == second.species().id ? config.eggSameSpeciesPercent
                                                          : config.eggDifferentSpeciesPercent;
    }

    Pokemon makeEgg(const Player& player, const Pokemon& first, const Pokemon& second) const override {
        if (!compatible(first, second)) throw WorldError("these two Pokémon cannot breed");
        const Pokemon& mother = first.gender() == Gender::Female ? first : second;
        const SpeciesData& species = baseForm(mother.species());
        const GameConfig& config = data_.gameConfig();

        PokemonSpec spec;
        spec.speciesId = species.id;
        spec.level = 1;
        spec.ownerId = player.id();
        spec.originalTrainerId = player.id();
        spec.originalTrainerName = player.name();
        spec.originalTrainerNumber = player.trainerNumber();
        spec.eggSteps = species.hatchSteps > 0 ? species.hatchSteps : config.defaultHatchSteps;
        spec.shiny = false;

        StatArray<int> ivs{};
        for (auto& iv : ivs) iv = random_.nextInt(0, config.maxIv);
        std::vector<std::size_t> slots(kStatCount);
        std::iota(slots.begin(), slots.end(), 0);
        for (int i = 0; i < config.eggInheritedIvs; ++i) {
            const auto pick = static_cast<std::size_t>(random_.nextInt(0, static_cast<int>(slots.size()) - 1));
            const std::size_t stat = slots[pick];
            slots.erase(slots.begin() + static_cast<std::ptrdiff_t>(pick));
            ivs[stat] = random_.nextInt(0, 1) == 0 ? first.snapshot().ivs[stat] : second.snapshot().ivs[stat];
        }
        spec.ivs = ivs;
        return factory_.create(spec);
    }

    bool deposit(Player& player, std::size_t partyIndex) const override {
        if (partyIndex >= player.party().size()) throw std::out_of_range("party index out of range");
        DayCare& care = player.dayCare();
        const Pokemon& pokemon = player.party()[partyIndex];
        if (care.full() || pokemon.isEgg()) return false;
        if (player.party().size() == 1) return false;
        if (!pokemon.isFainted() && player.ableCount() == 1) return false;
        care.add(player.removeFromParty(partyIndex));
        care.setSteps(0);
        return true;
    }

    bool withdraw(Player& player, std::size_t slot) const override {
        DayCare& care = player.dayCare();
        if (slot >= care.pokemon().size()) throw std::out_of_range("day care slot out of range");
        if (player.partyFull()) return false;
        player.addToParty(care.take(slot));
        return true;
    }

    void step(Player& player, int steps) const override {
        DayCare& care = player.dayCare();
        if (steps <= 0 || care.hasEgg() || !care.full()) return;
        const auto& inside = care.pokemon();
        const int chance = eggChancePercent(inside[0], inside[1]);
        if (chance <= 0) return;
        const int check = data_.gameConfig().eggCheckSteps;
        int total = care.steps() + steps;
        while (total >= check && !care.hasEgg()) {
            total -= check;
            if (random_.chance(chance)) care.setEgg(makeEgg(player, inside[0], inside[1]));
        }
        care.setSteps(care.hasEgg() ? 0 : total);
    }

    bool hasEgg(const Player& player) const override { return player.dayCare().hasEgg(); }

    bool collectEgg(Player& player) const override {
        if (!player.dayCare().hasEgg() || player.partyFull()) return false;
        player.addToParty(player.dayCare().takeEgg());
        return true;
    }

    std::vector<std::size_t> stepEggs(Player& player, int steps) const override {
        std::vector<std::size_t> hatched;
        for (std::size_t i = 0; i < player.party().size(); ++i) {
            if (!player.party()[i].isEgg()) continue;
            if (player.partyMember(i).stepEgg(steps)) {
                hatched.push_back(i);
                events_.run(player, "egg_hatched", player.party()[i].species().id, i);
            }
        }
        return hatched;
    }

private:
    const SpeciesData& baseForm(const SpeciesData& species) const {
        const SpeciesData* current = &species;
        for (bool found = true; found;) {
            found = false;
            for (const SpeciesData& candidate : data_.allSpecies()) {
                const bool evolvesInto = std::any_of(candidate.evolutions.begin(), candidate.evolutions.end(),
                                                     [&](const Evolution& e) { return e.targetSpeciesId == current->id; });
                if (evolvesInto) {
                    current = &candidate;
                    found = true;
                    break;
                }
            }
        }
        return *current;
    }

    const IDataRepository& data_;
    IRandom& random_;
    const IPokemonFactory& factory_;
    IEventService& events_;
};

}

}

std::unique_ptr<IBreedingService> createBreedingService(const IDataRepository& data, IRandom& random,
                                                        const IPokemonFactory& factory, IEventService& events) {
    return std::make_unique<impl::BreedingService>(data, random, factory, events);
}

}
