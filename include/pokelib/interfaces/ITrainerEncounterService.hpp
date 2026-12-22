#pragma once

#include <optional>
#include <string>
#include <string_view>

#include "pokelib/interfaces/IBattleEngine.hpp"
#include "pokelib/model/Trainer.hpp"
#include "pokelib/model/WorldData.hpp"

namespace pokelib {

class ITrainerEncounterService {
public:
    virtual ~ITrainerEncounterService() = default;

    virtual bool isActive(const Player& player, const TrainerPlacement& placement) const = 0;
    virtual bool defeated(const Player& player, std::string_view trainerId) const = 0;

    virtual std::optional<std::string> spotter(const Player& player) const = 0;

    virtual bool canChallenge(const Player& player, std::string_view trainerId) const = 0;
    virtual BattleOutcome challenge(Player& player, std::string_view trainerId, IBattleController& controller,
                                    IBattleObserver& observer) const = 0;
    virtual BattleOutcome challenge(Player& player, std::string_view trainerId, IBattleController& controller) const = 0;
};

}
