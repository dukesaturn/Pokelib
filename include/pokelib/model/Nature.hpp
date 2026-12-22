#pragma once

#include <optional>
#include <string>

#include "pokelib/model/GameConfig.hpp"
#include "pokelib/model/Stats.hpp"

namespace pokelib {

struct Nature {
    std::string id;
    std::optional<Stat> increase;
    std::optional<Stat> decrease;

    bool isNeutral() const noexcept { return !increase && !decrease; }

    int modifierPercent(Stat stat, const GameConfig& cfg) const noexcept {
        if (increase == stat) return cfg.natureIncreasePercent;
        if (decrease == stat) return cfg.natureDecreasePercent;
        return 100;
    }
};

}
