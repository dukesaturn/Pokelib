#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace pokelib {

class TypeChart {
public:
    explicit TypeChart(std::vector<std::string> ids);

    std::size_t size() const noexcept { return ids_.size(); }
    const std::vector<std::string>& ids() const noexcept { return ids_; }
    const std::string& id(std::size_t typeIndex) const { return ids_.at(typeIndex); }
    std::optional<std::size_t> indexOf(std::string_view id) const;

    void setEffectiveness(std::size_t attacker, std::size_t defender, float multiplier);

    float effectiveness(std::size_t attacker, std::size_t defender) const;

    float effectiveness(std::string_view attacker, std::string_view defender) const;

private:
    std::size_t require(std::string_view id) const;

    std::vector<std::string> ids_;
    std::unordered_map<std::string, std::size_t> index_;
    std::vector<float> matrix_;
};

}
