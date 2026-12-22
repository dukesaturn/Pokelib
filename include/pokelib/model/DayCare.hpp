#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "pokelib/model/Pokemon.hpp"

namespace pokelib {

class DayCare {
public:
    explicit DayCare(std::size_t capacity = 2) : capacity_(capacity) {}

    std::size_t capacity() const noexcept { return capacity_; }
    const std::vector<Pokemon>& pokemon() const noexcept { return pokemon_; }
    bool full() const noexcept { return pokemon_.size() >= capacity_; }
    bool empty() const noexcept { return pokemon_.empty(); }

    void add(Pokemon&& pokemon) { pokemon_.push_back(std::move(pokemon)); }
    Pokemon take(std::size_t slot) {
        Pokemon out = std::move(pokemon_.at(slot));
        pokemon_.erase(pokemon_.begin() + static_cast<std::ptrdiff_t>(slot));
        steps_ = 0;
        return out;
    }

    int steps() const noexcept { return steps_; }
    void setSteps(int steps) noexcept { steps_ = steps < 0 ? 0 : steps; }

    bool hasEgg() const noexcept { return egg_.has_value(); }
    const std::optional<Pokemon>& egg() const noexcept { return egg_; }
    void setEgg(Pokemon&& egg) { egg_.emplace(std::move(egg)); }
    Pokemon takeEgg() {
        Pokemon out = std::move(*egg_);
        egg_.reset();
        return out;
    }

private:
    std::size_t capacity_;
    std::vector<Pokemon> pokemon_;
    int steps_ = 0;
    std::optional<Pokemon> egg_;
};

}
