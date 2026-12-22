#pragma once

#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/model/OptionalRef.hpp"

namespace pokelib {

enum class TileKind { Walkable, Blocked, Water, Air, Breakable };

std::string_view tileKindId(TileKind kind);
std::optional<TileKind> tileKindFromId(std::string_view id);

enum class Direction { Up, Down, Left, Right };

std::string_view directionId(Direction direction);
std::optional<Direction> directionFromId(std::string_view id);

enum class EventTrigger { Step, Interact };

std::string_view eventTriggerId(EventTrigger trigger);
std::optional<EventTrigger> eventTriggerFromId(std::string_view id);

enum class BuildingService { Heal, Pc };

std::string_view buildingServiceId(BuildingService service);
std::optional<BuildingService> buildingServiceFromId(std::string_view id);

struct Position {
    int x = 0;
    int y = 0;

    bool operator==(const Position&) const = default;
    Position step(Direction direction) const noexcept;
};

struct TileData {
    std::string id;
    char symbol = '.';
    TileKind kind = TileKind::Walkable;
    std::string requiresMove;
    std::string breakWith;
    std::string becomes;
    std::string encounter;
    int encounterChance = 0;
};

struct TimePeriod {
    std::string id;
    int from = 0;
    int to = 0;

    bool contains(int hour) const noexcept { return from < to ? hour >= from && hour < to : hour >= from || hour < to; }
};

struct BuildingData {
    std::string id;
    std::string nameKey;
    std::string kind;
    int width = 1;
    int height = 1;
    Position door;
    std::string interiorMap;
    Position interiorEntry;
    std::string shopId;
    std::vector<BuildingService> services;
    std::vector<std::string> facade;

    bool hasInterior() const noexcept { return !interiorMap.empty(); }
    bool hasService(BuildingService service) const noexcept {
        for (BuildingService s : services)
            if (s == service) return true;
        return false;
    }
};

struct BuildingPlacement {
    std::string buildingId;
    Position origin;
    int width = 1;
    int height = 1;
    Position door;
    std::vector<std::string> conditions;

    bool covers(Position position) const noexcept;
};

struct TrainerPlacement {
    std::string trainerId;
    Position at;
    Direction facing = Direction::Down;
    int sight = 1;
    std::vector<std::string> conditions;
    std::vector<std::string> setsFlags;
    std::string badge;
};

struct TalkerPlacement {
    std::string id;
    std::string textKey;
    Position at;
    std::vector<std::string> conditions;
    std::vector<std::string> setsFlags;
};

struct PickupPlacement {
    std::string id;
    std::string itemId;
    int quantity = 1;
    Position at;
    std::vector<std::string> conditions;
};

struct EventPlacement {
    std::string eventId;
    Position at;
    EventTrigger trigger = EventTrigger::Step;
    std::vector<std::string> conditions;
    bool once = true;
};

struct MapExit {
    Position at;
    std::string toMap;
    Position to;
    std::vector<std::string> conditions;
};

struct MapData {
    std::string id;
    std::string nameKey;
    int width = 0;
    int height = 0;
    std::vector<std::string> tiles;
    std::vector<BuildingPlacement> buildings;
    std::vector<MapExit> exits;
    std::vector<TrainerPlacement> trainers;
    std::vector<EventPlacement> events;
    std::vector<TalkerPlacement> talkers;
    std::vector<PickupPlacement> pickups;

    bool inBounds(Position position) const noexcept;
    const std::string& tileIdAt(Position position) const;
    OptionalRef<const BuildingPlacement> buildingCovering(Position position) const;
    OptionalRef<const BuildingPlacement> buildingWithDoorAt(Position position) const;
    OptionalRef<const MapExit> exitAt(Position position) const;
    OptionalRef<const TrainerPlacement> trainerAt(Position position) const;
    OptionalRef<const TrainerPlacement> findTrainer(std::string_view trainerId) const;
    OptionalRef<const EventPlacement> eventAt(Position position) const;
    OptionalRef<const TalkerPlacement> talkerAt(Position position) const;
    OptionalRef<const PickupPlacement> pickupAt(Position position) const;
};

std::string pickupFlag(std::string_view mapId, std::string_view pickupId);

enum class DefeatReturn { LastCenter, Start, Building };

std::string_view defeatReturnId(DefeatReturn target);
std::optional<DefeatReturn> defeatReturnFromId(std::string_view id);

struct DefeatRule {
    int moneyLossPercent = 50;
    int moneyLossMax = 5000;
    DefeatReturn returnTo = DefeatReturn::LastCenter;
    std::string buildingId;
};

struct ClockConfig {
    int startHour = 8;
    int gameSecondsPerSecond = 60;
};

struct FlyPoint {
    std::string mapId;
    Position position;
};

struct EncounterGroupOption {
    int size = 1;
    int weight = 1;
};

struct WorldConfig {
    std::string startMap;
    Position startPosition;
    std::vector<std::string> buildingKinds;
    std::vector<TileData> tiles;
    std::vector<TimePeriod> timeOfDay;
    std::vector<std::string> flags;
    int sellPercent = 50;
    DefeatRule defeat;
    ClockConfig clock;
    std::vector<FlyPoint> flyPoints;
    std::map<std::string, std::vector<EncounterGroupOption>> encounterGroups;

    OptionalRef<const TileData> findTile(std::string_view id) const;
    OptionalRef<const TimePeriod> findPeriod(std::string_view id) const;
    OptionalRef<const FlyPoint> findFlyPoint(std::string_view mapId) const;
};

struct Location {
    std::string mapId;
    Position position;
    std::string buildingId;
    std::string returnMapId;
    Position returnPosition;

    bool inBuilding() const noexcept { return !buildingId.empty(); }
    bool operator==(const Location&) const = default;
};

struct TileChange {
    std::string mapId;
    Position position;
    std::string tileId;

    bool operator==(const TileChange&) const = default;
};

}
