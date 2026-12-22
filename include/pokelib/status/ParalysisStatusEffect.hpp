#pragma once

#include "pokelib/interfaces/IStatusEffect.hpp"

namespace pokelib {

class ParalysisStatusEffect final : public IStatusEffect {
public:
    static constexpr const char* kId = "paralysis";

    std::string id() const override { return kId; }
    StatusTurn beforeAction(int& counter, IRandom& random, const BattleConfig& config) const override;
    int modifySpeed(int speed) const override { return speed / 2; }
};

}
