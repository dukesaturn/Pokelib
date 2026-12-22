#pragma once

#include <algorithm>

namespace pokelib::core {

struct BoundedChange {
    int before;
    int after;

    bool changed() const noexcept { return before != after; }
};

inline BoundedChange applyBounded(int& value, int delta, int minValue, int maxValue) {
    const int before = value;
    value = std::clamp(value + delta, minValue, maxValue);
    return {before, value};
}

}
