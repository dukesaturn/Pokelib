#pragma once

#include "pokelib/interfaces/IStatusEffect.hpp"

namespace pokelib {

class PoisonStatusEffect final : public IStatusEffect {
public:
    static constexpr const char* kId = "poison";

    std::string id() const override { return kId; }
    int residualDamage(int& counter, int maxHp, const BattleConfig& config) const override;
};

}
