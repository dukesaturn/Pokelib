#pragma once

#include <cstddef>
#include <string>
#include <variant>
#include <vector>

#include "pokelib/model/Stats.hpp"
#include "pokelib/model/Status.hpp"

namespace pokelib {

struct TypeImmunityAbility {
    std::size_t moveType;
};

struct LowHpBoostAbility {
    std::size_t moveType;
    int hpBelowPercent;
    double multiplier;
};

struct ContactStatusAbility {
    Status status;
    int chancePercent;
};

struct StatusImmunityAbility {
    std::vector<Status> statuses;
};

struct EntryStatStageAbility {
    StageStat stat;
    int stages;
};

struct ReflectStatusAbility {};

struct EncounterRateAbility {
    int percent;
};

using AbilityEffect = std::variant<TypeImmunityAbility, LowHpBoostAbility, ContactStatusAbility,
                                   StatusImmunityAbility, EncounterRateAbility, EntryStatStageAbility, ReflectStatusAbility>;

struct AbilityData {
    std::string id;
    std::vector<AbilityEffect> effects;
};

}
