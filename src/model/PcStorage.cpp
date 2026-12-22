#include "pokelib/model/PcStorage.hpp"

#include <stdexcept>

#include "pokelib/interfaces/IDataRepository.hpp"

namespace pokelib {

PcStorage::PcStorage(const IDataRepository& data, TrainerId ownerId)
    : ownerId_(std::move(ownerId)),
      boxSize_(static_cast<std::size_t>(data.gameConfig().pcBoxSize)),
      boxes_(static_cast<std::size_t>(data.gameConfig().pcBoxCount),
             std::vector<std::optional<Pokemon>>(boxSize_)) {}

std::size_t PcStorage::countInBox(std::size_t box) const {
    std::size_t count = 0;
    for (const auto& slot : boxes_.at(box))
        if (slot) ++count;
    return count;
}

std::optional<PcLocation> PcStorage::depositInto(std::size_t box, Pokemon& pokemon) {
    auto& slots = boxes_[box];
    for (std::size_t i = 0; i < slots.size(); ++i) {
        if (slots[i]) continue;
        pokemon.setOwner(ownerId_);
        slots[i] = std::move(pokemon);
        ++count_;
        return PcLocation{box, i};
    }
    return std::nullopt;
}

std::optional<PcLocation> PcStorage::deposit(Pokemon&& pokemon) {
    for (std::size_t box = 0; box < boxes_.size(); ++box)
        if (auto location = depositInto(box, pokemon)) return location;
    return std::nullopt;
}

std::optional<PcLocation> PcStorage::deposit(Pokemon&& pokemon, std::size_t box) {
    if (box >= boxes_.size()) throw std::out_of_range("box out of range");
    return depositInto(box, pokemon);
}

bool PcStorage::depositAt(Pokemon&& pokemon, std::size_t box, std::size_t slot) {
    auto& cell = boxes_.at(box).at(slot);
    if (cell) return false;
    pokemon.setOwner(ownerId_);
    cell = std::move(pokemon);
    ++count_;
    return true;
}

std::optional<Pokemon> PcStorage::withdraw(std::size_t box, std::size_t slot) {
    auto& cell = boxes_.at(box).at(slot);
    if (!cell) return std::nullopt;
    std::optional<Pokemon> out = std::move(cell);
    cell.reset();
    --count_;
    return out;
}

OptionalRef<const Pokemon> PcStorage::at(std::size_t box, std::size_t slot) const {
    const auto& cell = boxes_.at(box).at(slot);
    if (!cell) return std::nullopt;
    return std::cref(*cell);
}

void PcStorage::setCurrentBox(std::size_t box) {
    if (box >= boxes_.size()) throw std::out_of_range("there is no such PC box");
    currentBox_ = box;
}

}
