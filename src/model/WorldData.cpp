#include "pokelib/model/WorldData.hpp"

#include <algorithm>
#include <stdexcept>

namespace pokelib {

std::string_view tileKindId(TileKind kind) {
    switch (kind) {
        case TileKind::Walkable: return "walkable";
        case TileKind::Blocked: return "blocked";
        case TileKind::Water: return "water";
        case TileKind::Air: return "air";
        case TileKind::Breakable: return "breakable";
    }
    return "walkable";
}

std::optional<TileKind> tileKindFromId(std::string_view id) {
    for (TileKind kind : {TileKind::Walkable, TileKind::Blocked, TileKind::Water, TileKind::Air, TileKind::Breakable})
        if (tileKindId(kind) == id) return kind;
    return std::nullopt;
}

std::string_view directionId(Direction direction) {
    switch (direction) {
        case Direction::Up: return "up";
        case Direction::Down: return "down";
        case Direction::Left: return "left";
        case Direction::Right: return "right";
    }
    return "down";
}

std::optional<Direction> directionFromId(std::string_view id) {
    for (Direction direction : {Direction::Up, Direction::Down, Direction::Left, Direction::Right})
        if (directionId(direction) == id) return direction;
    return std::nullopt;
}

std::string pickupFlag(std::string_view mapId, std::string_view pickupId) {
    return "picked:" + std::string(mapId) + ":" + std::string(pickupId);
}

std::string_view defeatReturnId(DefeatReturn target) {
    switch (target) {
        case DefeatReturn::LastCenter: return "lastCenter";
        case DefeatReturn::Start: return "start";
        case DefeatReturn::Building: return "building";
    }
    return "lastCenter";
}

std::optional<DefeatReturn> defeatReturnFromId(std::string_view id) {
    for (DefeatReturn target : {DefeatReturn::LastCenter, DefeatReturn::Start, DefeatReturn::Building})
        if (defeatReturnId(target) == id) return target;
    return std::nullopt;
}

std::string_view eventTriggerId(EventTrigger trigger) {
    return trigger == EventTrigger::Step ? "step" : "interact";
}

std::optional<EventTrigger> eventTriggerFromId(std::string_view id) {
    for (EventTrigger trigger : {EventTrigger::Step, EventTrigger::Interact})
        if (eventTriggerId(trigger) == id) return trigger;
    return std::nullopt;
}

std::string_view buildingServiceId(BuildingService service) {
    return service == BuildingService::Heal ? "heal" : "pc";
}

std::optional<BuildingService> buildingServiceFromId(std::string_view id) {
    for (BuildingService service : {BuildingService::Heal, BuildingService::Pc})
        if (buildingServiceId(service) == id) return service;
    return std::nullopt;
}

Position Position::step(Direction direction) const noexcept {
    switch (direction) {
        case Direction::Up: return {x, y - 1};
        case Direction::Down: return {x, y + 1};
        case Direction::Left: return {x - 1, y};
        case Direction::Right: return {x + 1, y};
    }
    return *this;
}

bool BuildingPlacement::covers(Position position) const noexcept {
    return position.x >= origin.x && position.x < origin.x + width && position.y >= origin.y &&
           position.y < origin.y + height;
}

bool MapData::inBounds(Position position) const noexcept {
    return position.x >= 0 && position.y >= 0 && position.x < width && position.y < height;
}

const std::string& MapData::tileIdAt(Position position) const {
    if (!inBounds(position)) throw std::out_of_range("position outside map '" + id + "'");
    return tiles[static_cast<std::size_t>(position.y) * static_cast<std::size_t>(width) +
                 static_cast<std::size_t>(position.x)];
}

OptionalRef<const BuildingPlacement> MapData::buildingCovering(Position position) const {
    for (const auto& placement : buildings)
        if (placement.covers(position)) return std::cref(placement);
    return std::nullopt;
}

OptionalRef<const BuildingPlacement> MapData::buildingWithDoorAt(Position position) const {
    for (const auto& placement : buildings)
        if (placement.door == position) return std::cref(placement);
    return std::nullopt;
}

OptionalRef<const MapExit> MapData::exitAt(Position position) const {
    for (const auto& exit : exits)
        if (exit.at == position) return std::cref(exit);
    return std::nullopt;
}

OptionalRef<const TrainerPlacement> MapData::trainerAt(Position position) const {
    for (const auto& placement : trainers)
        if (placement.at == position) return std::cref(placement);
    return std::nullopt;
}

OptionalRef<const TrainerPlacement> MapData::findTrainer(std::string_view trainerId) const {
    for (const auto& placement : trainers)
        if (placement.trainerId == trainerId) return std::cref(placement);
    return std::nullopt;
}

OptionalRef<const EventPlacement> MapData::eventAt(Position position) const {
    for (const auto& placement : events)
        if (placement.at == position) return std::cref(placement);
    return std::nullopt;
}

OptionalRef<const TalkerPlacement> MapData::talkerAt(Position position) const {
    for (const auto& placement : talkers)
        if (placement.at == position) return std::cref(placement);
    return std::nullopt;
}

OptionalRef<const PickupPlacement> MapData::pickupAt(Position position) const {
    for (const auto& placement : pickups)
        if (placement.at == position) return std::cref(placement);
    return std::nullopt;
}

OptionalRef<const FlyPoint> WorldConfig::findFlyPoint(std::string_view mapId) const {
    auto it = std::ranges::find(flyPoints, mapId, &FlyPoint::mapId);
    if (it == flyPoints.end()) return std::nullopt;
    return std::cref(*it);
}

OptionalRef<const TileData> WorldConfig::findTile(std::string_view id) const {
    auto it = std::ranges::find(tiles, id, &TileData::id);
    if (it == tiles.end()) return std::nullopt;
    return std::cref(*it);
}

OptionalRef<const TimePeriod> WorldConfig::findPeriod(std::string_view id) const {
    auto it = std::ranges::find(timeOfDay, id, &TimePeriod::id);
    if (it == timeOfDay.end()) return std::nullopt;
    return std::cref(*it);
}

}
