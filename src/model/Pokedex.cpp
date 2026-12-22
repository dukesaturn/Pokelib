#include "pokelib/model/Pokedex.hpp"

#include <algorithm>

#include "pokelib/interfaces/IDataRepository.hpp"

namespace pokelib {

Pokedex::Pokedex(const IDataRepository& data, TrainerId ownerId)
    : data_(data), ownerId_(std::move(ownerId)) {}

namespace {

const std::string& entryId(const SpeciesData& species) { return species.formOf.empty() ? species.id : species.formOf; }

}

DexStatus Pokedex::status(std::string_view speciesId) const {
    const SpeciesData& species = data_.get().species(speciesId);
    auto it = status_.find(entryId(species));
    return it == status_.end() ? DexStatus::Unseen : it->second;
}

bool Pokedex::markSeen(std::string_view speciesId) {
    const SpeciesData& species = data_.get().species(speciesId);
    if (status_.contains(entryId(species))) return false;
    status_.emplace(entryId(species), DexStatus::Seen);
    return true;
}

bool Pokedex::markCaught(std::string_view speciesId) {
    const SpeciesData& species = data_.get().species(speciesId);
    DexStatus& current = status_.try_emplace(entryId(species), DexStatus::Unseen).first->second;
    if (current == DexStatus::Caught) return false;
    current = DexStatus::Caught;
    return true;
}

int Pokedex::seenCount() const { return static_cast<int>(status_.size()); }

int Pokedex::caughtCount() const {
    int count = 0;
    for (const auto& [id, status] : status_)
        if (status == DexStatus::Caught) ++count;
    return count;
}

int Pokedex::totalSpecies() const {
    const auto& all = data_.get().allSpecies();
    return static_cast<int>(std::count_if(all.begin(), all.end(), [](const SpeciesData& s) { return s.formOf.empty(); }));
}

std::vector<DexEntry> Pokedex::entries() const {
    std::vector<DexEntry> out;
    for (const auto& species : data_.get().allSpecies())
        if (species.formOf.empty()) out.push_back({species.dexNumber, species.id, status(species.id)});
    return out;
}

}
