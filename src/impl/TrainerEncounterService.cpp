#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class TrainerEncounterService final : public ITrainerEncounterService {
public:
    TrainerEncounterService(const IWorldService& world, const IStoryService& story,
                            const ITrainerFactory& trainerFactory, const IBattleEngine& engine, IEventService& events)
        : world_(world), story_(story), trainerFactory_(trainerFactory), engine_(engine), events_(events) {}

    bool isActive(const Player& player, const TrainerPlacement& placement) const override {
        return !defeated(player, placement.trainerId) && story_.satisfied(player, placement.conditions);
    }

    bool defeated(const Player& player, std::string_view trainerId) const override {
        return story_.has(player, story_.defeatedFlag(trainerId));
    }

    std::optional<std::string> spotter(const Player& player) const override {
        const auto building = world_.currentBuilding(player);
        if (building && !building->get().hasInterior()) return std::nullopt;
        const MapData& map = world_.currentMap(player);
        for (const auto& placement : map.trainers) {
            if (!isActive(player, placement)) continue;
            Position position = placement.at;
            for (int i = 0; i < placement.sight; ++i) {
                position = position.step(placement.facing);
                if (!map.inBounds(position) || blocksSight(player, map, position)) break;
                if (position == player.location().position) return placement.trainerId;
            }
        }
        return std::nullopt;
    }

    bool canChallenge(const Player& player, std::string_view trainerId) const override {
        const auto building = world_.currentBuilding(player);
        if (building && !building->get().hasInterior()) return false;
        const auto placement = world_.currentMap(player).findTrainer(trainerId);
        return placement && isActive(player, placement->get());
    }

    BattleOutcome challenge(Player& player, std::string_view trainerId, IBattleController& controller,
                            IBattleObserver& observer) const override {
        if (!canChallenge(player, trainerId))
            throw WorldError("trainer '" + std::string(trainerId) + "' cannot be challenged here");
        Npc npc = trainerFactory_.createNpc(trainerId);
        events_.run(player, "trainer_challenged", std::string(trainerId));
        const BattleOutcome outcome = engine_.run(BattleSetup::againstTrainer(player, npc), controller, observer);
        if (outcome == BattleOutcome::Won) events_.run(player, "victory", std::string(trainerId));
        return outcome;
    }

    BattleOutcome challenge(Player& player, std::string_view trainerId, IBattleController& controller) const override {
        class Silent final : public IBattleObserver {
        public:
            void onEvent(const BattleEvent&) override {}
        } silent;
        return challenge(player, trainerId, controller, silent);
    }

private:
    bool blocksSight(const Player& player, const MapData& map, Position position) const {
        if (map.buildingCovering(position) || map.trainerAt(position)) return true;
        const TileKind kind = world_.tileAt(player, position).kind;
        return kind == TileKind::Blocked || kind == TileKind::Breakable;
    }

    const IWorldService& world_;
    const IStoryService& story_;
    const ITrainerFactory& trainerFactory_;
    const IBattleEngine& engine_;
    IEventService& events_;
};

}
}

std::unique_ptr<ITrainerEncounterService> createTrainerEncounterService(const IWorldService& world,
                                                                        const IStoryService& story,
                                                                        const ITrainerFactory& trainerFactory,
                                                                        const IBattleEngine& engine,
                                                                        IEventService& events) {
    return std::make_unique<impl::TrainerEncounterService>(world, story, trainerFactory, engine, events);
}

}
