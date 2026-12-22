#pragma once

#include <optional>
#include <vector>

#include "pokelib/model/OptionalRef.hpp"
#include "pokelib/model/Pokemon.hpp"
#include "pokelib/model/TrainerId.hpp"

namespace pokelib {

class IDataRepository;

struct PcLocation {
    std::size_t box;
    std::size_t slot;
};

class PcStorage {
public:
    explicit PcStorage(const IDataRepository& data, TrainerId ownerId = {});

    const TrainerId& ownerId() const noexcept { return ownerId_; }

    std::size_t boxCount() const noexcept { return boxes_.size(); }
    std::size_t boxSize() const noexcept { return boxSize_; }
    std::size_t count() const noexcept { return count_; }
    std::size_t countInBox(std::size_t box) const;
    bool isFull() const noexcept { return count_ == boxCount() * boxSize_; }

    std::optional<PcLocation> deposit(Pokemon&& pokemon);
    std::optional<PcLocation> deposit(Pokemon&& pokemon, std::size_t box);
    bool depositAt(Pokemon&& pokemon, std::size_t box, std::size_t slot);
    std::optional<Pokemon> withdraw(std::size_t box, std::size_t slot);
    OptionalRef<const Pokemon> at(std::size_t box, std::size_t slot) const;

    std::size_t currentBox() const noexcept { return currentBox_; }
    void setCurrentBox(std::size_t box);

private:
    std::optional<PcLocation> depositInto(std::size_t box, Pokemon& pokemon);

    TrainerId ownerId_;
    std::size_t boxSize_;
    std::size_t count_ = 0;
    std::size_t currentBox_ = 0;
    std::vector<std::vector<std::optional<Pokemon>>> boxes_;
};

}
