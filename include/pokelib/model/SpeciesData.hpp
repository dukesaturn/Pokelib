#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "pokelib/model/Stats.hpp"

namespace pokelib {

struct LearnsetEntry {
    int level;
    std::string moveId;
};

enum class EvolutionTrigger { Level, Item, Friendship, Trade };

struct Evolution {
    std::string targetSpeciesId;
    EvolutionTrigger trigger;
    int level = 0;
    std::string itemId;
    int friendship = 0;
    std::string periodId;
    std::string heldItemId;
};

enum class FormTrigger { Weather, HeldItem, HpBelow };

struct BattleForm {
    std::string speciesId;
    FormTrigger trigger = FormTrigger::Weather;
    std::string weatherId;
    std::string itemId;
    int hpBelowPercent = 0;
};

struct SpeciesEncounter {
    std::string mapId;
    std::string kind;
    int minLevel = 1;
    int maxLevel = 1;
    int weight = 1;
    std::vector<std::string> periods;
};

struct SpeciesData {
    std::string id;
    int dexNumber;
    std::vector<std::size_t> types;
    StatArray<int> baseStats;
    std::optional<double> malePercent = 50.0;
    std::vector<std::string> abilities;
    std::vector<std::string> hiddenAbilities;
    int heightDm = 0;
    int weightHg = 0;
    std::vector<std::string> eggGroups;
    int hatchSteps = 0;
    std::string growthRateId;
    int baseExperience;
    int catchRate;
    StatArray<int> evYield;
    std::vector<LearnsetEntry> learnset;
    std::vector<std::string> machineMoves;
    std::vector<Evolution> evolutions;
    std::vector<BattleForm> battleForms;
    std::string formOf;
    std::vector<SpeciesEncounter> encounters;
};

}
