#pragma once

#include "pokelib/interfaces/IStatusEffect.hpp"

namespace pokelib {

class BadPoisonStatusEffect final : public IStatusEffect {
public:
    static constexpr const char* kId = "badPoison";

    std::string id() const override { return kId; }
    int initialCounter(IRandom& random, const BattleConfig& config) const override;
    int residualDamage(int& counter, int maxHp, const BattleConfig& config) const override;
    bool curedBy(const Status& cure) const override;
};

}
