#include <algorithm>

#include "Components.hpp"
#include "pokelib/interfaces/IExplorationService.hpp"

namespace pokelib {
namespace impl {
namespace {

class ExplorationService final : public IExplorationService {
public:
    ExplorationService(const IDataRepository& data, const IWorldService& world, IEventService& events,
                       const IInteractionService& interactions, const ITrainerEncounterService& trainers,
                       const IEncounterService& encounters, const IClockService& clock, const ICenterService& center,
                       IRandom& random)
        : data_(data), world_(world), events_(events), interactions_(interactions), trainers_(trainers),
          encounters_(encounters), clock_(clock), center_(center), random_(random) {}

    StepResult step(GameState& state, Direction direction) const override {
        Player& player = state.player();
        const Location before = player.location();
        StepResult result;
        if (direction == Direction::Down && player.location().inBuilding() && world_.canLeave(player)) {
            world_.leave(player);
            result.outcome = StepOutcome::LeftBuilding;
            announce(player, before);
            return result;
        }
        const MoveCheck moved = world_.move(player, direction);
        if (!moved.allowed()) {
            result.outcome = moved.outcome == MoveOutcome::NeedsMove ? StepOutcome::NeedsMove : StepOutcome::Blocked;
            result.requiredMove = moved.requiredMove;
            return result;
        }
        if (world_.canEnter(player) && hasInterior(player)) {
            world_.enter(player);
            result.outcome = StepOutcome::EnteredBuilding;
            announce(player, before);
            return result;
        }
        result.outcome = StepOutcome::Moved;
        announce(player, before);
        if (!moved.usedMove.empty()) events_.run(player, "field_move_used", moved.usedMove);
        events_.run(player, "step_taken", player.location().mapId);
        if (const auto eventId = events_.onStep(player)) result.event = run(player, *eventId);
        if (const auto trainerId = trainers_.spotter(player); trainerId && trainers_.canChallenge(player, *trainerId)) {
            result.trainerId = *trainerId;
            return result;
        }
        const std::string kind = world_.tileAt(player, player.location().position).encounter;
        if (auto first = encounters_.onStep(state)) result.wild = group(player, kind, std::move(*first), state);
        for (const Pokemon& foe : result.wild)
            if (foe.shiny()) events_.run(player, "shiny_found", foe.species().id);
        return result;
    }

    ConfirmResult confirm(GameState& state) const override {
        Player& player = state.player();
        const Location before = player.location();
        ConfirmResult result;
        if (world_.canEnter(player)) {
            world_.enter(player);
            result.outcome = ConfirmOutcome::EnteredBuilding;
            announce(player, before);
            return result;
        }
        if (world_.canLeave(player)) {
            world_.leave(player);
            result.outcome = ConfirmOutcome::LeftBuilding;
            announce(player, before);
            return result;
        }
        const InteractionResult found = interactions_.interact(player);
        switch (found.kind) {
        case InteractionKind::Talk:
            result.outcome = ConfirmOutcome::Talk;
            result.textKey = found.textKey;
            events_.run(player, "talk", found.textKey);
            break;
        case InteractionKind::Pickup:
            result.outcome = ConfirmOutcome::Pickup;
            result.itemId = found.itemId;
            result.quantity = found.quantity;
            break;
        case InteractionKind::PickupToPc:
            result.outcome = ConfirmOutcome::PickupToPc;
            result.itemId = found.itemId;
            result.quantity = found.quantity;
            break;
        case InteractionKind::PickupBagFull:
            result.outcome = ConfirmOutcome::PickupBagFull;
            result.itemId = found.itemId;
            result.quantity = found.quantity;
            break;
        case InteractionKind::Event:
            result.outcome = ConfirmOutcome::Event;
            result.event = run(player, found.eventId);
            result.textKey = result.event->textKey;
            break;
        case InteractionKind::Nothing:
            break;
        }
        return result;
    }

    WorldView view(const Player& player) const override {
        const MapData& map = world_.currentMap(player);
        WorldView view;
        view.mapId = map.id;
        view.nameKey = map.nameKey;
        view.width = map.width;
        view.height = map.height;
        view.tiles.reserve(static_cast<std::size_t>(map.width) * static_cast<std::size_t>(map.height));
        for (int y = 0; y < map.height; ++y)
            for (int x = 0; x < map.width; ++x) view.tiles.push_back(world_.tileAt(player, {x, y}).id);
        if (const auto inside = world_.currentBuilding(player); inside && inside->get().hasInterior()) {
            view.interior = true;
            view.roomKind = inside->get().kind;
            view.exit = inside->get().interiorEntry;
        }
        for (const BuildingPlacement& placed : map.buildings) {
            const BuildingData& building = data_.building(placed.buildingId);
            view.buildings.push_back({placed.buildingId, building.kind, building.nameKey, placed.origin, placed.width,
                                      placed.height, placed.door, building.facade});
        }
        for (const TrainerPlacement& placed : map.trainers)
            view.trainers.push_back({placed.trainerId, placed.at, placed.facing});
        for (const TalkerPlacement& talker : map.talkers) view.talkers.push_back({talker.id, talker.at, Direction::Down});
        for (const PickupPlacement& pickup : map.pickups)
            if (!player.hasFlag(pickupFlag(map.id, pickup.id))) view.pickups.push_back({pickup.id, pickup.at, Direction::Down});
        view.player = {"player", player.location().position, player.facing()};
        view.canEnter = world_.canEnter(player);
        view.canLeave = world_.canLeave(player);
        view.canHeal = center_.canHeal(player);
        return view;
    }

    void flyTo(Player& player, std::string_view mapId) const override {
        const Location before = player.location();
        events_.run(player, "fly_to", std::string(mapId));
        announce(player, before);
    }

    void finishWild(Player& player, BattleOutcome outcome, const std::vector<Pokemon>& foes) const override {
        runWildOutcomeEvent(events_, player, outcome, foes);
    }

    BattleSetup wildBattle(Player& player, std::vector<Pokemon> wild) const override {
        const int count = static_cast<int>(wild.size());
        return BattleSetup::againstWild(player, std::move(wild)).withActivePerSide(std::max(1, count));
    }

private:
    void announce(Player& player, const Location& before) const {
        const Location now = player.location();
        if (before.buildingId != now.buildingId) {
            if (!before.buildingId.empty()) events_.run(player, "building_exit", before.buildingId);
            if (!now.buildingId.empty()) events_.run(player, "building_enter", now.buildingId);
        }
        if (now.mapId == before.mapId) return;
        events_.run(player, "map_exit", before.mapId);
        events_.run(player, "map_enter", now.mapId);
    }

    TriggeredEvent run(Player& player, const std::string& eventId) const {
        events_.run(player, eventId);
        return {eventId, events_.textKey(eventId)};
    }

    bool hasInterior(const Player& player) const {
        const auto door = world_.currentMap(player).buildingWithDoorAt(player.location().position);
        return door && data_.building(door->get().buildingId).hasInterior();
    }

    std::vector<Pokemon> group(const Player& player, const std::string& kind, Pokemon first,
                               const GameState& state) const {
        std::vector<Pokemon> wild;
        wild.push_back(std::move(first));
        const auto options = data_.worldConfig().encounterGroups.find(kind);
        if (options == data_.worldConfig().encounterGroups.end()) return wild;
        int total = 0;
        for (const EncounterGroupOption& option : options->second) total += option.weight;
        int pick = random_.nextInt(1, total);
        int size = 1;
        for (const EncounterGroupOption& option : options->second) {
            if (pick <= option.weight) {
                size = option.size;
                break;
            }
            pick -= option.weight;
        }
        while (static_cast<int>(wild.size()) < size)
            if (auto more = encounters_.roll(player.location().mapId, kind, clock_.hour(state)))
                wild.push_back(std::move(*more));
            else
                break;
        return wild;
    }

    const IDataRepository& data_;
    const IWorldService& world_;
    IEventService& events_;
    const IInteractionService& interactions_;
    const ITrainerEncounterService& trainers_;
    const IEncounterService& encounters_;
    const IClockService& clock_;
    const ICenterService& center_;
    IRandom& random_;
};

}
}

std::unique_ptr<IExplorationService> createExplorationService(
    const IDataRepository& data, const IWorldService& world, IEventService& events,
    const IInteractionService& interactions, const ITrainerEncounterService& trainers,
    const IEncounterService& encounters, const IClockService& clock, const ICenterService& center, IRandom& random) {
    return std::make_unique<impl::ExplorationService>(data, world, events, interactions, trainers, encounters, clock,
                                                      center, random);
}

}
