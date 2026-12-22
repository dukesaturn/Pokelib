#pragma once

#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/model/OptionalRef.hpp"
#include "pokelib/model/Trainer.hpp"
#include "pokelib/model/WorldData.hpp"
#include "pokelib/model/WorldError.hpp"

namespace pokelib {

enum class MoveOutcome { Moved, Warped, Blocked, NeedsMove };

struct MoveCheck {
    MoveOutcome outcome = MoveOutcome::Blocked;
    std::string requiredMove;
    std::string usedMove;

    bool allowed() const noexcept { return outcome == MoveOutcome::Moved || outcome == MoveOutcome::Warped; }
};

class IWorldService {
public:
    virtual ~IWorldService() = default;

    virtual const MapData& currentMap(const Player& player) const = 0;
    virtual OptionalRef<const BuildingData> currentBuilding(const Player& player) const = 0;
    virtual const TileData& tileAt(const Player& player, Position position) const = 0;

    virtual MoveCheck check(const Player& player, Direction direction) const = 0;
    virtual MoveCheck move(Player& player, Direction direction) const = 0;

    virtual bool canDestroy(const Player& player, Direction direction) const = 0;
    virtual void destroy(Player& player, Direction direction) const = 0;

    MoveCheck check(const Player& player) const { return check(player, player.facing()); }
    bool canDestroy(const Player& player) const { return canDestroy(player, player.facing()); }
    void destroy(Player& player) const { destroy(player, player.facing()); }

    virtual std::vector<std::string> flyDestinations(const Player& player) const = 0;
    virtual bool canFly(const Player& player) const = 0;
    virtual void flyTo(Player& player, std::string_view mapId) const = 0;
    virtual void markVisited(Player& player, std::string_view mapId) const = 0;
    virtual void turn(Player& player, Direction direction) const = 0;
    virtual bool locationExists(const Player& player) const = 0;
    virtual void moveToStart(Player& player) const = 0;

    virtual bool canEnter(const Player& player) const = 0;
    virtual void enter(Player& player) const = 0;

    virtual bool canLeave(const Player& player) const = 0;
    virtual void leave(Player& player) const = 0;
};

}
