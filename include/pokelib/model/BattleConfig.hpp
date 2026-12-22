#pragma once

#include <cstddef>
#include <optional>
#include <string_view>
#include <map>
#include <string>
#include <vector>

#include "pokelib/model/OptionalRef.hpp"
#include "pokelib/model/Status.hpp"

namespace pokelib {

struct WeatherData {
    std::string id;
    int turns = 5;
    std::map<std::size_t, double> damageMultipliers;
    int residualDenominator = 0;
    std::vector<std::size_t> immuneTypes;
};

struct TerrainData {
    std::string id;
    int turns = 5;
    std::map<std::size_t, double> damageMultipliers;
    int healDenominator = 0;
    std::vector<Status> blockedStatuses;
};

struct BattleConfig {
    double stabMultiplier = 1.5;
    double criticalMultiplier = 1.5;

    std::vector<int> criticalStageDenominators{24, 8, 2, 1};
    int randomDamageMinPercent = 85;
    int randomDamageMaxPercent = 100;
    double burnAttackMultiplier = 0.5;
    int statStageLimit = 6;
    int paralysisFullParalysisPercent = 25;
    int thawPercent = 20;
    int sleepMinTurns = 1;
    int sleepMaxTurns = 3;
    int burnDamageDenominator = 16;
    int poisonDamageDenominator = 8;
    int badPoisonDamageDenominator = 16;
    double catchSleepFreezeBonus = 2.0;
    double catchOtherStatusBonus = 1.5;
    int experienceDivisor = 7;
    int trainerExperiencePercent = 150;
    int catchShakes = 4;
    int catchGuaranteedAbove = 255;
    double catchShakeNumerator = 1048560.0;
    double catchShakeDenominator = 16711680.0;
    int catchRollRange = 65535;
    int escapeSpeedFactor = 128;
    int escapeAttemptBonus = 30;
    int escapeRollRange = 255;
    std::string struggleMove = "struggle";
    double aiSwitchThreatMultiplier = 2.0;
    int aiSwitchChancePercent = 50;
    int aiHealBelowPercent = 33;
    int activePerSide = 1;
    double spreadDamageMultiplier = 0.75;
    int trapDamageDenominator = 8;
    int infatuationImmobilizePercent = 50;
    int confusionMinTurns = 2;
    int confusionMaxTurns = 5;
    int confusionSelfHitPercent = 33;
    int confusionSelfHitPower = 40;
    std::vector<std::string> customStatuses;
    std::map<Status, std::vector<std::size_t>> statusImmuneTypes;
    std::vector<WeatherData> weathers;
    std::vector<TerrainData> terrains;
    std::string groundedExceptType = "flying";

    std::optional<Status> findStatus(std::string_view id) const {
        if (const auto standard = statusFromId(id)) return standard;
        for (const std::string& custom : customStatuses)
            if (custom == id) return Status(custom);
        return std::nullopt;
    }

    OptionalRef<const WeatherData> findWeather(const std::string& id) const {
        for (const WeatherData& weather : weathers)
            if (weather.id == id) return std::cref(weather);
        return std::nullopt;
    }

    OptionalRef<const TerrainData> findTerrain(const std::string& id) const {
        for (const TerrainData& terrain : terrains)
            if (terrain.id == id) return std::cref(terrain);
        return std::nullopt;
    }
};

}
