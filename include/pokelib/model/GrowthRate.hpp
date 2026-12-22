#pragma once

#include <string>
#include <vector>

namespace pokelib {

class GrowthRate {
public:

    GrowthRate(std::string id, std::vector<int> expByLevel);

    const std::string& id() const noexcept { return id_; }
    int maxLevel() const noexcept { return static_cast<int>(exp_.size()); }

    int expForLevel(int level) const;

    int levelForExp(int totalExp) const noexcept;

private:
    std::string id_;
    std::vector<int> exp_;
};

}
