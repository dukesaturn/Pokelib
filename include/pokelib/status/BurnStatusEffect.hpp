#pragma once

#include "pokelib/interfaces/IStatusEffect.hpp"

namespace pokelib {

class BurnStatusEffect final : public IStatusEffect {
public:
    static constexpr const char* kId = "burn";

    std::string id() const override { return kId; }
    double physicalAttackMultiplier(const BattleConfig& config) const override { return config.burnAttackMultiplier; }
    int residualDamage(int& counter, int maxHp, const BattleConfig& config) const override;
};

}
