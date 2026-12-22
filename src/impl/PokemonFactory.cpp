#include <algorithm>

#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class PokemonFactory final : public IPokemonFactory {
public:
    PokemonFactory(const IDataRepository& data, IRandom& random) : data_(data), random_(random) {}

    Pokemon create(const PokemonSpec& spec) const override {
        const SpeciesData& species = data_.species(spec.speciesId);
        const GameConfig& config = data_.gameConfig();

        PokemonState state;
        state.speciesId = species.id;
        state.level = spec.level;
        state.nickname = spec.nickname.value_or("");
        state.heldItemId = spec.heldItemId.value_or("");
        state.friendship = config.baseFriendship;
        state.ownerId = spec.ownerId;
        state.originalTrainerId =
            spec.originalTrainerId.empty() ? spec.ownerId : spec.originalTrainerId;
        state.originalTrainerName = spec.originalTrainerName;
        state.originalTrainerNumber = spec.originalTrainerNumber;

        if (spec.natureId) {
            state.natureId = *spec.natureId;
        } else {
            const auto& natures = data_.natures();
            state.natureId =
                natures[static_cast<std::size_t>(random_.nextInt(0, static_cast<int>(natures.size()) - 1))].id;
        }

        if (spec.ivs) {
            state.ivs = *spec.ivs;
        } else {
            for (auto& iv : state.ivs) iv = random_.nextInt(0, config.maxIv);
        }

        const std::vector<std::string> moveIds =
            spec.moves ? *spec.moves : defaultMoves(species, spec.level, config.maxMoves);
        for (const auto& id : moveIds) {
            const int pp = data_.move(id).pp;
            state.moves.push_back({id, pp, pp});
        }

        if (spec.gender) {
            state.gender = spec.gender;
        } else if (!species.malePercent) {
            state.gender = Gender::Genderless;
        } else if (*species.malePercent <= 0.0) {
            state.gender = Gender::Female;
        } else if (*species.malePercent >= 100.0) {
            state.gender = Gender::Male;
        } else {
            state.gender = genderFromRoll(species, random_.nextInt(0, 999));
        }

        if (spec.abilityId) {
            state.abilityId = *spec.abilityId;
        } else if (species.abilities.size() == 1) {
            state.abilityId = species.abilities.front();
        } else {
            state.abilityId =
                species.abilities[static_cast<std::size_t>(random_.nextInt(0, static_cast<int>(species.abilities.size()) - 1))];
        }

        state.eggSteps = spec.eggSteps;
        if (spec.shiny) state.shiny = *spec.shiny;
        else if (config.shinyOdds > 0) state.shiny = random_.nextInt(1, config.shinyOdds) == 1;

        return Pokemon(data_, std::move(state));
    }

    Pokemon restore(const PokemonState& state) const override { return Pokemon(data_, state); }

private:
    static std::vector<std::string> defaultMoves(const SpeciesData& species, int level,
                                                 int maxMoves) {
        std::vector<std::string> ids;
        for (const auto& entry : species.learnset) {
            if (entry.level > level) continue;
            if (std::find(ids.begin(), ids.end(), entry.moveId) == ids.end())
                ids.push_back(entry.moveId);
        }
        if (static_cast<int>(ids.size()) > maxMoves)
            ids.erase(ids.begin(), ids.end() - maxMoves);
        return ids;
    }

    const IDataRepository& data_;
    IRandom& random_;
};

}
}

std::unique_ptr<IPokemonFactory> createPokemonFactory(const IDataRepository& data,
                                                      IRandom& random) {
    return std::make_unique<impl::PokemonFactory>(data, random);
}

}
