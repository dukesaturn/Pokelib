#pragma once

#include <string>
#include <vector>

namespace game::logic {

struct MapBuildingView {
    int x = 0;
    int y = 0;
    int width = 1;
    int height = 1;
    std::string kind;
};

struct MapAreaView {
    std::string mapId;
    std::string name;
    float x = 0.0F;
    float y = 0.0F;
    int width = 0;
    int height = 0;
    std::vector<std::string> tiles;
    std::vector<MapBuildingView> buildings;
    bool visited = false;
    bool destination = false;
};

struct MapRoadView {
    float fromX = 0.0F;
    float fromY = 0.0F;
    float toX = 0.0F;
    float toY = 0.0F;
    bool upright = false;
};

struct MapView {
    std::vector<MapRoadView> roads;
    std::string title;
    std::string help;
    std::string note;
    std::vector<MapAreaView> areas;
    int cursor = 0;
    float playerX = 0.0F;
    float playerY = 0.0F;
    bool flying = false;
};

}
