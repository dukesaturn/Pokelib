#pragma once

#include <optional>
#include <string>
#include <vector>

#include "pokelib/interfaces/IInteractionService.hpp"
#include "pokelib/model/Battle.hpp"
#include "pokelib/model/GameState.hpp"
#include "pokelib/model/Pokemon.hpp"
#include "pokelib/model/WorldView.hpp"

namespace pokelib {

enum class StepOutcome { Blocked, NeedsMove, Moved, EnteredBuilding, LeftBuilding };

struct TriggeredEvent {
    std::string id;
    std::string textKey;
};

struct StepResult {
    StepOutcome outcome = StepOutcome::Blocked;
    std::string requiredMove;
    std::optional<TriggeredEvent> event;
    std::optional<std::string> trainerId;
    std::vector<Pokemon> wild;

    bool moved() const noexcept { return outcome != StepOutcome::Blocked && outcome != StepOutcome::NeedsMove; }
    bool wildEncounter() const noexcept { return !wild.empty(); }
};

enum class ConfirmOutcome { Nothing, EnteredBuilding, LeftBuilding, Talk, Pickup, PickupToPc, PickupBagFull, Event };

struct ConfirmResult {
    ConfirmOutcome outcome = ConfirmOutcome::Nothing;
    std::string textKey;
    std::string itemId;
    int quantity = 0;
    std::optional<TriggeredEvent> event;
};

class IExplorationService {
public:
    virtual ~IExplorationService() = default;

    virtual StepResult step(GameState& state, Direction direction) const = 0;
    virtual ConfirmResult confirm(GameState& state) const = 0;

    virtual WorldView view(const Player& player) const = 0;
    virtual BattleSetup wildBattle(Player& player, std::vector<Pokemon> wild) const = 0;
    virtual void flyTo(Player& player, std::string_view mapId) const = 0;
    virtual void finishWild(Player& player, BattleOutcome outcome, const std::vector<Pokemon>& foes) const = 0;
};

}
