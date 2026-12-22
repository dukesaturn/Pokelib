#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class TrainerFactory final : public ITrainerFactory {
public:
    TrainerFactory(const IDataRepository& data, const IPokemonFactory& pokemonFactory)
        : data_(data), pokemonFactory_(pokemonFactory) {}

    Player createPlayer(TrainerId id, std::string name) const override {
        return Player(data_, std::move(id), std::move(name));
    }

    Npc createNpc(std::string_view trainerId) const override {
        const TrainerData& trainerData = data_.trainer(trainerId);
        Npc npc(data_, trainerData);
        for (PokemonSpec spec : trainerData.party) {
            spec.ownerId = trainerData.id;
            npc.addToParty(pokemonFactory_.create(spec));
        }
        for (const auto& entry : trainerData.bag) npc.bag().add(entry.itemId, entry.quantity);
        return npc;
    }

private:
    const IDataRepository& data_;
    const IPokemonFactory& pokemonFactory_;
};

}
}

std::unique_ptr<ITrainerFactory> createTrainerFactory(const IDataRepository& data,
                                                      const IPokemonFactory& pokemonFactory) {
    return std::make_unique<impl::TrainerFactory>(data, pokemonFactory);
}

}
