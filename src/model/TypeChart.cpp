#include "pokelib/model/TypeChart.hpp"

#include <stdexcept>

namespace pokelib {

TypeChart::TypeChart(std::vector<std::string> ids) : ids_(std::move(ids)) {
    for (std::size_t i = 0; i < ids_.size(); ++i)
        if (!index_.emplace(ids_[i], i).second)
            throw std::invalid_argument("duplicate type id: " + ids_[i]);
    matrix_.assign(ids_.size() * ids_.size(), 1.0f);
}

std::optional<std::size_t> TypeChart::indexOf(std::string_view id) const {
    auto it = index_.find(std::string(id));
    if (it == index_.end()) return std::nullopt;
    return it->second;
}

void TypeChart::setEffectiveness(std::size_t attacker, std::size_t defender, float multiplier) {
    if (attacker >= size() || defender >= size()) throw std::out_of_range("type index");
    matrix_[attacker * size() + defender] = multiplier;
}

float TypeChart::effectiveness(std::size_t attacker, std::size_t defender) const {
    if (attacker >= size() || defender >= size()) throw std::out_of_range("type index");
    return matrix_[attacker * size() + defender];
}

float TypeChart::effectiveness(std::string_view attacker, std::string_view defender) const {
    return effectiveness(require(attacker), require(defender));
}

std::size_t TypeChart::require(std::string_view id) const {
    auto idx = indexOf(id);
    if (!idx) throw std::out_of_range("unknown type id: " + std::string(id));
    return *idx;
}

}
