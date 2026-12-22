#pragma once

#include <cstddef>
#include <string>
#include <variant>
#include <vector>

#include "pokelib/model/Stats.hpp"
#include "pokelib/model/Status.hpp"

namespace pokelib {

enum class MoveCategory { Physical, Special, Status };

enum class EffectTarget { Self, Target };

enum class MoveTarget { Selected, Self, AllOpponents, AllOthers };

struct InflictStatusEffect {
    Status status;
    int chancePercent;
    EffectTarget target;
};

struct StatStageEffect {
    StageStat stat;
    int stages;
    int chancePercent;
    EffectTarget target;
};

struct DrainEffect {
    int percentOfDamage;
};

struct RecoilEffect {
    int percentOfDamage;
};

struct RecoilMaxHpEffect {
    int percentOfMaxHp;
};

struct SetWeatherEffect {
    std::string weatherId;
};

struct HealEffect {
    int percentOfMaxHp;
};

struct MultiHitEffect {
    int minHits;
    int maxHits;
};

struct CriticalStageEffect {
    int stage;
};

struct FlinchEffect {
    int chancePercent;
};

struct FixedDamageEffect {
    int amount;
    bool equalsLevel;
};

struct OneHitKoEffect {};

struct ProtectEffect {};

struct InflictConfusionEffect {
    int chancePercent;
    EffectTarget target;
};

struct ChargeEffect {
    std::string skipWeather;
};

struct TrapEffect {
    int minTurns;
    int maxTurns;
};

struct InfatuateEffect {
    int chancePercent;
};

struct SwitchOutEffect {};

struct TransformEffect {};

struct CopyMoveEffect {
    int pp;
};

struct SetTerrainEffect {
    std::string terrainId;
};

struct CallMoveEffect {
    bool fromTarget;
};

struct ScreenEffect {
    MoveCategory category;
    int turns;
    double multiplier;
};

using MoveEffect = std::variant<InflictStatusEffect, StatStageEffect, DrainEffect, RecoilEffect,
                                HealEffect, MultiHitEffect, CriticalStageEffect, FlinchEffect, RecoilMaxHpEffect,
                                SetWeatherEffect, FixedDamageEffect, OneHitKoEffect, ProtectEffect,
                                InflictConfusionEffect, ChargeEffect, TrapEffect, InfatuateEffect, SwitchOutEffect, ScreenEffect, TransformEffect, CopyMoveEffect, CallMoveEffect, SetTerrainEffect>;

struct MoveData {
    std::string id;
    std::size_t type;
    MoveCategory category;
    int power;
    int accuracy;
    int pp;
    int priority;
    bool typeless = false;
    bool hm = false;
    MoveTarget target = MoveTarget::Selected;
    std::vector<MoveEffect> effects;

    bool neverMisses() const noexcept { return accuracy == 0; }
};

}
