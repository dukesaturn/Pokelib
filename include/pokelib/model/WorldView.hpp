#pragma once

#include <string>
#include <vector>

#include "pokelib/model/WorldData.hpp"

namespace pokelib {

struct ViewActor {
    std::string id;
    Position at;
    Direction facing = Direction::Down;
};

struct ViewBuilding {
    std::string id;
    std::string kind;
    std::string nameKey;
    Position origin;
    int width = 1;
    int height = 1;
    Position door;
    std::vector<std::string> facade;
};

struct WorldView {
    std::string mapId;
    std::string nameKey;
    int width = 0;
    int height = 0;
    std::vector<std::string> tiles;
    bool interior = false;
    std::string roomKind;
    Position exit;
    std::vector<ViewBuilding> buildings;
    std::vector<ViewActor> trainers;
    std::vector<ViewActor> talkers;
    std::vector<ViewActor> pickups;
    ViewActor player;
    bool canEnter = false;
    bool canLeave = false;
    bool canHeal = false;
};

}
