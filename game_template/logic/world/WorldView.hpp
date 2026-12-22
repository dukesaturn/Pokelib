#pragma once

#include <string>
#include <vector>

#include "pokelib/model/WorldData.hpp"

namespace game::logic {

struct ActorView {
    std::string id;
    int x = 0;
    int y = 0;
    pokelib::Direction facing = pokelib::Direction::Down;
};

struct BuildingView {
    std::string id;
    std::string kind;
    int x = 0;
    int y = 0;
    int width = 1;
    int height = 1;
    int doorX = 0;
    int doorY = 0;
};

struct WayView {
    float x = 0.0F;
    float y = 0.0F;
    int towardX = 0;
    int towardY = 0;
    std::string name;
};

enum class FlightPhase { None, Takeoff, Landing };

struct FlightView {
    FlightPhase phase = FlightPhase::None;
    float progress = 0.0F;
    std::string species;
};

struct WorldView {
    FlightView flight;
    int originX = 0;
    int originY = 0;
    std::vector<WorldView> neighbors;
    std::vector<WayView> ways;
    std::string mapId;
    std::string mapName;
    int width = 0;
    int height = 0;
    bool interior = false;
    std::string roomKind;
    int exitX = 0;
    int exitY = 0;
    std::vector<std::string> tiles;
    std::vector<BuildingView> buildings;
    std::vector<ActorView> trainers;
    std::vector<ActorView> talkers;
    std::vector<ActorView> pickups;
    ActorView player;
    std::string message;
    std::string hint;
    std::string money;
};

}
