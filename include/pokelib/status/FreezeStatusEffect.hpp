#pragma once

#include "pokelib/interfaces/IStatusEffect.hpp"

namespace pokelib {

class FreezeStatusEffect final : public IStatusEffect {
public:
    static constexpr const char* kId = "freeze";

    std::string id() const override { return kId; }
    StatusPhase phase() const override { return StatusPhase::BeforeFlinch; }
    StatusTurn beforeAction(int& counter, IRandom& random, const BattleConfig& config) const override;
    double catchBonus(const BattleConfig& config) const override { return config.catchSleepFreezeBonus; }
};

}
