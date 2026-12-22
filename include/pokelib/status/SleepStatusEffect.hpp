#pragma once

#include "pokelib/interfaces/IStatusEffect.hpp"

namespace pokelib {

class SleepStatusEffect final : public IStatusEffect {
public:
    static constexpr const char* kId = "sleep";

    std::string id() const override { return kId; }
    int initialCounter(IRandom& random, const BattleConfig& config) const override;
    StatusPhase phase() const override { return StatusPhase::BeforeFlinch; }
    StatusTurn beforeAction(int& counter, IRandom& random, const BattleConfig& config) const override;
    double catchBonus(const BattleConfig& config) const override { return config.catchSleepFreezeBonus; }
};

}
