#include "pokelib/events/DefeatEvent.hpp"

#include <algorithm>

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {
namespace {

Location startLocation(const IDataRepository& data) {
    Location location;
    location.mapId = data.worldConfig().startMap;
    location.position = data.worldConfig().startPosition;
    return location;
}

Location insideBuilding(const IDataRepository& data, const std::string& buildingId) {
    const BuildingData& building = data.building(buildingId);
    for (const MapData& map : data.allMaps())
        for (const BuildingPlacement& placement : map.buildings) {
            if (placement.buildingId != buildingId) continue;
            Location location;
            location.buildingId = buildingId;
            if (building.hasInterior()) {
                location.mapId = building.interiorMap;
                location.position = building.interiorEntry;
                location.returnMapId = map.id;
                location.returnPosition = placement.door;
            } else {
                location.mapId = map.id;
                location.position = placement.door;
            }
            return location;
        }
    return startLocation(data);
}

Location destination(const IDataRepository& data, const Player& player, const DefeatRule& rule) {
    if (rule.returnTo == DefeatReturn::LastCenter && player.lastCenter()) return *player.lastCenter();
    if (rule.returnTo == DefeatReturn::Building) return insideBuilding(data, rule.buildingId);
    return startLocation(data);
}

}

void DefeatEvent::run(EventContext& context) {
    const IDataRepository& data = context.game.data();
    const DefeatRule& rule = data.worldConfig().defeat;
    Player& player = context.player;
    const long long proportional = static_cast<long long>(player.money()) * rule.moneyLossPercent / 100;
    player.spendMoney(static_cast<int>(std::min<long long>(proportional, rule.moneyLossMax)));
    player.healAll();
    player.setLocation(destination(data, player, rule));
}

}
