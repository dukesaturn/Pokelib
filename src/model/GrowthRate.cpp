#include "pokelib/model/GrowthRate.hpp"

#include <algorithm>
#include <stdexcept>

namespace pokelib {

GrowthRate::GrowthRate(std::string id, std::vector<int> expByLevel)
    : id_(std::move(id)), exp_(std::move(expByLevel)) {
    if (exp_.empty()) throw std::invalid_argument("growth rate '" + id_ + "' has no levels");
}

int GrowthRate::expForLevel(int level) const {
    if (level < 1 || level > maxLevel()) throw std::out_of_range("level out of range");
    return exp_[static_cast<std::size_t>(level - 1)];
}

int GrowthRate::levelForExp(int totalExp) const noexcept {

    auto it = std::upper_bound(exp_.begin(), exp_.end(), totalExp);
    return std::max(1, static_cast<int>(it - exp_.begin()));
}

}
