#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/interfaces/IRandom.hpp"
#include "pokelib/model/BattleConfig.hpp"
#include "pokelib/model/Status.hpp"

namespace pokelib {

enum class StatusPhase { BeforeFlinch, AfterFlinch };

struct StatusTurn {
    bool acts = true;
    bool cure = false;
    std::string event;
};

class IStatusEffect {
public:
    virtual ~IStatusEffect() = default;

    virtual std::string id() const = 0;

    virtual int initialCounter(IRandom&, const BattleConfig&) const { return 0; }
    virtual StatusPhase phase() const { return StatusPhase::AfterFlinch; }
    virtual StatusTurn beforeAction(int&, IRandom&, const BattleConfig&) const { return {}; }
    virtual int residualDamage(int&, int, const BattleConfig&) const { return 0; }
    virtual int modifySpeed(int speed) const { return speed; }
    virtual double physicalAttackMultiplier(const BattleConfig&) const { return 1.0; }
    virtual double catchBonus(const BattleConfig& config) const { return config.catchOtherStatusBonus; }
    virtual bool curedBy(const Status& cure) const { return cure.id() == id(); }
};

class IStatusRegistry {
public:
    virtual ~IStatusRegistry() = default;

    virtual void add(std::unique_ptr<IStatusEffect> effect) = 0;
    virtual void replace(std::unique_ptr<IStatusEffect> effect) = 0;
    virtual bool has(std::string_view id) const = 0;
    virtual const IStatusEffect& effect(const Status& status) const = 0;
    virtual std::vector<std::string> missing() const = 0;
};

}
