#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/core/CoreServices.hpp"

namespace pokelib::editor {

struct TileInfo {
    std::string id;
    char symbol = '.';
    std::string kind;
};

struct BuildingInfo {
    std::string id;
    std::string kind;
    int width = 1;
    int height = 1;
    int doorX = 0;
    int doorY = 0;
    std::vector<std::string> facade;
};

struct WorldCatalog {
    std::vector<TileInfo> tiles;
    std::vector<BuildingInfo> buildings;
    std::vector<std::string> trainerIds;
    std::vector<std::string> itemIds;
    std::vector<std::string> mapIds;

    std::optional<TileInfo> tileBySymbol(char symbol) const;
    std::optional<BuildingInfo> building(std::string_view id) const;
    char firstWalkableSymbol() const;
};

enum class PlacementKind { Building, Exit, Trainer, Event, Talker, Pickup };

std::string_view placementKey(PlacementKind kind);

struct Placement {
    PlacementKind kind = PlacementKind::Building;
    core::JsonValue::Object fields;

    int x() const;
    int y() const;
    void setPosition(int x, int y);
    std::string label() const;
    std::string buildingId() const;
};

Placement makeBuilding(std::string_view buildingId, int x, int y);
Placement makeTrainer(std::string_view trainerId, int x, int y);
Placement makeExit(std::string_view toMap, int x, int y);
Placement makeEvent(std::string_view eventId, int x, int y);
Placement makeTalker(std::string_view id, std::string_view textKey, int x, int y);
Placement makePickup(std::string_view id, std::string_view itemId, int x, int y);

class MapDocument {
public:
    static MapDocument create(std::string id, int width, int height, char fill);
    static MapDocument fromJson(const core::JsonValue& json);

    core::JsonValue toJson() const;

    const std::string& id() const noexcept { return id_; }
    const std::string& nameKey() const noexcept { return nameKey_; }
    void setNameKey(std::string nameKey) { nameKey_ = std::move(nameKey); }

    int width() const noexcept { return width_; }
    int height() const noexcept { return height_; }
    const std::vector<std::string>& rows() const noexcept { return rows_; }
    bool inBounds(int x, int y) const noexcept { return x >= 0 && y >= 0 && x < width_ && y < height_; }
    char tileAt(int x, int y) const;
    void setTile(int x, int y, char symbol);

    std::size_t resize(const WorldCatalog& catalog, int width, int height, char fill);

    const std::vector<Placement>& placements() const noexcept { return placements_; }
    bool canPlace(const WorldCatalog& catalog, const Placement& placement, std::optional<std::size_t> ignore = std::nullopt) const;
    std::optional<std::size_t> place(const WorldCatalog& catalog, Placement placement);
    bool move(const WorldCatalog& catalog, std::size_t index, int x, int y);
    void remove(std::size_t index);
    void setFields(std::size_t index, core::JsonValue::Object fields);

    std::optional<std::size_t> placementAt(const WorldCatalog& catalog, int x, int y) const;

private:
    struct Footprint {
        int x0 = 0;
        int y0 = 0;
        int x1 = 0;
        int y1 = 0;
    };

    std::optional<Footprint> footprintOf(const WorldCatalog& catalog, const Placement& placement) const;

    std::string id_;
    std::string nameKey_;
    int width_ = 0;
    int height_ = 0;
    std::vector<std::string> rows_;
    std::vector<Placement> placements_;
    core::JsonValue::Object original_;
};

}
