#include <algorithm>
#include <functional>

#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class WorldService final : public IWorldService {
public:
    WorldService(const IDataRepository& data, const IStoryService& story, std::function<bool()> frozen)
        : data_(data), story_(story), frozen_(std::move(frozen)) {}

    const MapData& currentMap(const Player& player) const override {
        return data_.map(player.location().mapId);
    }

    OptionalRef<const BuildingData> currentBuilding(const Player& player) const override {
        if (!player.location().inBuilding()) return std::nullopt;
        return data_.findBuilding(player.location().buildingId);
    }

    const TileData& tileAt(const Player& player, Position position) const override {
        return tileOf(player, currentMap(player), position);
    }

    MoveCheck check(const Player& player, Direction direction) const override {
        if (isFrozen()) return {MoveOutcome::Blocked, {}, {}};
        if (const auto building = currentBuilding(player); building && !building->get().hasInterior())
            return {MoveOutcome::Blocked, {}, {}};
        const MapData& map = currentMap(player);
        const Position target = player.location().position.step(direction);
        if (!map.inBounds(target)) return {MoveOutcome::Blocked, {}, {}};
        if (const auto building = map.buildingCovering(target); building && building->get().door != target)
            return {MoveOutcome::Blocked, {}, {}};
        if (map.trainerAt(target) || map.talkerAt(target)) return {MoveOutcome::Blocked, {}, {}};
        if (const auto pickup = map.pickupAt(target); pickup && !player.hasFlag(pickupFlag(map.id, pickup->get().id)))
            return {MoveOutcome::Blocked, {}, {}};
        if (const auto event = map.eventAt(target); event && event->get().trigger == EventTrigger::Interact)
            return {MoveOutcome::Blocked, {}, {}};
        const TileData& tile = tileOf(player, map, target);
        std::string used;
        switch (tile.kind) {
            case TileKind::Blocked:
            case TileKind::Breakable:
                return {MoveOutcome::Blocked, {}, {}};
            case TileKind::Water:
            case TileKind::Air:
                if (!tile.requiresMove.empty() && !partyKnows(player, tile.requiresMove))
                    return {MoveOutcome::NeedsMove, tile.requiresMove, {}};
                used = tile.requiresMove;
                break;
            case TileKind::Walkable:
                break;
        }
        if (const auto exit = map.exitAt(target)) {
            if (!story_.satisfied(player, exit->get().conditions)) return {MoveOutcome::Blocked, {}, {}};
            return {MoveOutcome::Warped, {}, used};
        }
        return {MoveOutcome::Moved, {}, used};
    }

    MoveCheck move(Player& player, Direction direction) const override {
        if (isFrozen()) return {MoveOutcome::Blocked, {}, {}};
        player.setFacing(direction);
        const MoveCheck result = check(player, direction);
        if (!result.allowed()) return result;
        const MapData& map = currentMap(player);
        const Position target = player.location().position.step(direction);
        Location location = player.location();
        if (const auto exit = map.exitAt(target)) {
            location.mapId = exit->get().toMap;
            location.position = exit->get().to;
        } else {
            location.position = target;
        }
        player.setLocation(std::move(location));
        return result;
    }

    void markVisited(Player& player, std::string_view mapId) const override { player.markVisited(std::string(mapId)); }

    void turn(Player& player, Direction direction) const override { player.setFacing(direction); }

    bool locationExists(const Player& player) const override {
        return data_.findMap(player.location().mapId).has_value();
    }

    void moveToStart(Player& player) const override {
        Location start;
        start.mapId = data_.worldConfig().startMap;
        start.position = data_.worldConfig().startPosition;
        player.setLocation(std::move(start));
    }

    std::vector<std::string> flyDestinations(const Player& player) const override {
        std::vector<std::string> out;
        for (const FlyPoint& point : data_.worldConfig().flyPoints)
            if (player.hasVisited(point.mapId)) out.push_back(point.mapId);
        return out;
    }

    bool canFly(const Player& player) const override {
        if (isFrozen() || player.location().inBuilding()) return false;
        return partyKnows(player, "fly");
    }

    void flyTo(Player& player, std::string_view mapId) const override {
        ensureThawed();
        if (!canFly(player)) throw WorldError("the player cannot fly from here");
        const auto point = data_.worldConfig().findFlyPoint(mapId);
        if (!point || !player.hasVisited(point->get().mapId))
            throw WorldError("the player has not visited a place to fly to called '" + std::string(mapId) + "'");
        Location location;
        location.mapId = point->get().mapId;
        location.position = point->get().position;
        player.setLocation(std::move(location));
    }

    bool canDestroy(const Player& player, Direction direction) const override {
        return destroyable(player, direction).has_value();
    }

    void destroy(Player& player, Direction direction) const override {
        ensureThawed();
        const MapData& map = currentMap(player);
        const auto tile = destroyable(player, direction);
        if (!tile) throw WorldError("nothing the party can destroy in that direction");
        player.changeTile(TileChange{map.id, player.location().position.step(direction), tile->get().becomes});
    }

    bool canEnter(const Player& player) const override {
        if (isFrozen()) return false;
        if (player.location().inBuilding()) return false;
        const auto placement = currentMap(player).buildingWithDoorAt(player.location().position);
        return placement && story_.satisfied(player, placement->get().conditions);
    }

    void enter(Player& player) const override {
        ensureThawed();
        if (player.location().inBuilding())
            throw WorldError("already inside building '" + player.location().buildingId + "'");
        const auto placement = currentMap(player).buildingWithDoorAt(player.location().position);
        if (!placement) throw WorldError("there is no building door at the player's position");
        if (!story_.satisfied(player, placement->get().conditions)) throw WorldError("the door is closed");
        const BuildingData& building = data_.building(placement->get().buildingId);
        Location location = player.location();
        location.buildingId = building.id;
        if (building.hasInterior()) {
            location.returnMapId = location.mapId;
            location.returnPosition = location.position;
            location.mapId = building.interiorMap;
            location.position = building.interiorEntry;
        }
        player.setLocation(std::move(location));
    }

    bool canLeave(const Player& player) const override {
        if (isFrozen()) return false;
        const auto building = currentBuilding(player);
        if (!building) return false;
        return !building->get().hasInterior() || player.location().position == building->get().interiorEntry;
    }

    void leave(Player& player) const override {
        ensureThawed();
        if (!canLeave(player)) {
            if (!player.location().inBuilding()) throw WorldError("the player is not inside a building");
            throw WorldError("the player must stand on the entrance of the building to leave");
        }
        Location location = player.location();
        if (data_.building(location.buildingId).hasInterior()) {
            location.mapId = location.returnMapId;
            location.position = location.returnPosition;
        }
        location.buildingId.clear();
        location.returnMapId.clear();
        location.returnPosition = {};
        player.setLocation(std::move(location));
    }

private:
    bool isFrozen() const { return frozen_ && frozen_(); }

    void ensureThawed() const {
        if (isFrozen()) throw WorldError("the world is frozen by a descriptive event");
    }

    const TileData& tileOf(const Player& player, const MapData& map, Position position) const {
        if (!map.inBounds(position)) throw WorldError("position outside map '" + map.id + "'");
        std::string tileId = map.tileIdAt(position);
        for (const auto& change : player.tileChanges())
            if (change.mapId == map.id && change.position == position) tileId = change.tileId;
        return data_.worldConfig().findTile(tileId)->get();
    }

    OptionalRef<const TileData> destroyable(const Player& player, Direction direction) const {
        if (isFrozen()) return std::nullopt;
        if (const auto building = currentBuilding(player); building && !building->get().hasInterior())
            return std::nullopt;
        const MapData& map = currentMap(player);
        const Position target = player.location().position.step(direction);
        if (!map.inBounds(target)) return std::nullopt;
        const TileData& tile = tileOf(player, map, target);
        if (tile.kind != TileKind::Breakable || !partyKnows(player, tile.breakWith)) return std::nullopt;
        return std::cref(tile);
    }

    static bool partyKnows(const Player& player, const std::string& moveId) {
        return std::ranges::any_of(player.party(), [&](const Pokemon& pokemon) {
            return !pokemon.isFainted() && pokemon.knowsMove(moveId);
        });
    }

    const IDataRepository& data_;
    const IStoryService& story_;
    std::function<bool()> frozen_;
};

}
}

std::unique_ptr<IWorldService> createWorldService(const IDataRepository& data, const IStoryService& story,
                                                  std::function<bool()> frozen) {
    return std::make_unique<impl::WorldService>(data, story, std::move(frozen));
}

}
