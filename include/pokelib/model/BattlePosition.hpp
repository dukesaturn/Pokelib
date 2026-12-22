#pragma once

#include <cstddef>

namespace pokelib {

struct BattlePosition {
    std::size_t side = 0;
    std::size_t slot = 0;

    bool operator==(const BattlePosition&) const = default;
};

}
