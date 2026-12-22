#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include "pokelib/model/Stats.hpp"
#include "pokelib/model/Status.hpp"

namespace pokelib {

enum class ItemCategory { Medicine, Ball, Machine, HiddenMachine, Evolution, Battle, Berry, Key, Misc };

struct HealHpEffect {
    int amount;
    bool full;
};

struct CureStatusEffect {
    std::optional<Status> status;
};

struct ReviveEffect {
    int percentOfMaxHp;
};

struct RestorePpEffect {
    int amount;
    bool allMoves;
};

struct GainLevelsEffect {
    int levels;
};

struct CatchEffect {
    double multiplier;
    bool guaranteed;
};

struct TeachMoveEffect {
    std::string moveId;
};

struct EvolveEffect {};

struct AddEvEffect {
    Stat stat;
    int amount;
    int limit;
};

struct RaisePpEffect {
    int maxUps;
    int percentPerUp;
};

using ItemEffect = std::variant<HealHpEffect, CureStatusEffect, ReviveEffect, RestorePpEffect,
                                GainLevelsEffect, CatchEffect, TeachMoveEffect, EvolveEffect, AddEvEffect, RaisePpEffect>;

enum class HeldTrigger { HpBelow, Status, EndOfTurn };

struct HeldItemData {
    std::optional<HeldTrigger> trigger;
    int hpBelowPercent = 0;
    bool consume = false;
    int healPercentMaxHp = 0;
    std::optional<std::size_t> boostType;
    double boostMultiplier = 1.0;
    int shareExperiencePercent = 0;
    std::string boostCategory;
    double categoryMultiplier = 1.0;
    double damageMultiplier = 1.0;
    int recoilPercent = 0;
    int contactDamagePercent = 0;
    bool surviveAtFull = false;
    std::optional<StageStat> stageBoostStat;
    int stageBoostStages = 0;
};

struct RodData {
    std::string encounterKind;
    int biteChance = 100;
};

struct RepelData {
    int steps = 0;
};

struct ItemData {
    std::string id;
    ItemCategory category;
    int price;
    int maxStack;
    std::vector<ItemEffect> effects;
    std::optional<HeldItemData> held;
    std::optional<RodData> rod;
    std::optional<RepelData> repel;
};

std::string_view itemCategoryId(ItemCategory category) noexcept;
std::optional<ItemCategory> itemCategoryFromId(std::string_view id) noexcept;

}
