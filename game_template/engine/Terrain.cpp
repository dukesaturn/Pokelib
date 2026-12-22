#include "engine/Terrain.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <string>

#include <rlgl.h>

#include "engine/Shapes.hpp"

namespace game::engine {
namespace {

Vector3 cell(int x, int y) { return {static_cast<float>(x), 0.0F, static_cast<float>(y)}; }

bool cleared(const std::optional<Clearing>& clearing, int x, int y) {
    const auto column = static_cast<float>(x);
    const auto row = static_cast<float>(y);
    return clearing && column > clearing->left && column < clearing->right && row > clearing->back &&
           row < clearing->front;
}

bool overlaps(const std::optional<Clearing>& clearing, const logic::BuildingView& building) {
    return clearing && static_cast<float>(building.x + building.width) > clearing->left &&
           static_cast<float>(building.x) < clearing->right &&
           static_cast<float>(building.y + building.height) > clearing->back &&
           static_cast<float>(building.y) < clearing->front;
}

void grass(const Assets& assets, int x, int y, float time, Color tint, float growth) {
    rlPushMatrix();
    rlTranslatef(static_cast<float>(x), 0.0F, static_cast<float>(y));
    rlRotatef(std::sin(time * 1.8F + static_cast<float>(x) * 0.7F + static_cast<float>(y)) * 5.0F, 0.0F, 0.0F, 1.0F);
    assets.draw("props", "grass", {0.0F, 0.0F, 0.0F}, std::floor(scatter(x, y, 6) * 4.0F) * 90.0F,
                {1.0F, growth, 1.0F}, tint);
    rlPopMatrix();
}

bool solid(const std::string& id) { return id == "tree" || id == "palm" || id == "pine" || id == "crystal"; }

bool wet(const std::string& id) { return id == "water" || id == "sea" || id == "buoy"; }

const std::string& tileAt(const logic::WorldView& view, int x, int y) {
    return view.tiles[static_cast<std::size_t>(y * view.width + x)];
}

bool way(const logic::WorldView& view, int x, int y) {
    const auto& edge = tileAt(view, std::clamp(x, 0, view.width - 1), std::clamp(y, 0, view.height - 1));
    const bool beside = (x >= 0 && x < view.width) || (y >= 0 && y < view.height);
    return beside && (edge == "ground" || edge == "sand" || edge == "cave_mouth");
}

void plant(const Assets& assets, const std::string& kind, int x, int y) {
    const float size = 0.85F + scatter(x, y, 7) * 0.35F;
    const float yaw = scatter(x, y, 8) * (kind == "cactus" ? 70.0F : 360.0F) - (kind == "cactus" ? 35.0F : 0.0F);
    const float height = kind == "cactus" || kind == "palm" || kind == "crystal" ? size : size * 0.72F;
    assets.draw("props", kind, cell(x, y), yaw, {size, height, size});
    drawShadow(cell(x, y), 0.45F);
}

float rise(const Theme& theme, int x, int y) {
    return (theme.dark ? 0.55F : 0.75F) + scatter(x, y, 11) * 0.45F;
}

bool inside(const logic::WorldView& map, float x, float y) {
    const auto column = x - static_cast<float>(map.originX);
    const auto row = y - static_cast<float>(map.originY);
    return column > -0.5F && row > -0.5F && column < static_cast<float>(map.width) - 0.5F &&
           row < static_cast<float>(map.height) - 0.5F;
}

bool joined(const Assets& assets, const Theme& theme, const logic::WorldView& neighbor) {
    return !theme.dark && !assets.theme(neighbor.mapId).dark;
}

bool taken(const logic::WorldView& view, const Assets& assets, const Theme& theme, float x, float y) {
    return std::ranges::any_of(view.neighbors, [&](const logic::WorldView& neighbor) {
        return joined(assets, theme, neighbor) && inside(neighbor, x, y);
    });
}

void openSea(const Assets& assets, int x, int y, float time) {
    assets.flow(time, {0.0F, 0.0F, 0.0F, 0.0F}, {0.0F, 0.0F, 0.0F, 0.0F});
    assets.draw("tiles", "sea", cell(x, y));
    assets.still();
}

void surroundings(const logic::WorldView& view, const Assets& assets, const Theme& theme,
                  const std::optional<Clearing>& clearing, Vector3 focus, float time) {
    for (int y = -14; y < view.height + 8; ++y)
        for (int x = -14; x < view.width + 14; ++x) {
            if (x >= 0 && y >= 0 && x < view.width && y < view.height) continue;
            if (taken(view, assets, theme, static_cast<float>(x), static_cast<float>(y))) continue;
            if (std::abs(static_cast<float>(x) - focus.x) > 22.0F ||
                std::abs(static_cast<float>(y) - focus.z) > 24.0F)
                continue;
            if (theme.surround == "sea") {
                openSea(assets, x, y, time);
                continue;
            }
            if (cleared(clearing, x, y)) continue;
            const float roll = scatter(x, y, 25);
            const bool near = x >= -7 && y >= -5 && x < view.width + 7 && y < view.height + 5;
            if (theme.surround == "desert") {
                if (!near) continue;
                if (roll < 0.05F) assets.draw("tiles", "rock", cell(x, y), roll * 7000.0F);
                else if (roll < 0.09F) assets.draw("tiles", "bush", cell(x, y), roll * 7000.0F);
                continue;
            }
            if (way(view, x, y)) continue;
            if (theme.surround == "forest") {
                if (roll < 0.85F) plant(assets, theme.tree, x, y);
                continue;
            }
            const std::string& wall = theme.tile("cliff");
            if (theme.surround == "cave" || roll < 0.3F)
                assets.draw("tiles", wall, cell(x, y), roll * 700.0F, {1.0F, rise(theme, x, y), 1.0F});
            else if (roll < 0.5F) plant(assets, "pine", x, y);
        }
}

void scenery(const logic::WorldView& view, const Assets& assets, const Theme& theme) {
    if (theme.backdrop != "mesa") return;
    const auto width = static_cast<float>(view.width);
    const auto height = static_cast<float>(view.height);
    const auto mesa = [&](Vector3 at, float yaw, Vector3 scale) {
        if (!taken(view, assets, theme, at.x, at.z)) assets.draw("props", "mesa", at, yaw, scale);
    };
    for (int i = -1; i < view.width / 6 + 2; ++i) {
        const float size = 0.8F + scatter(i, 0, 21) * 0.9F;
        mesa({static_cast<float>(i) * 7.0F, -0.3F, -7.0F - scatter(i, 1, 22) * 5.0F},
                    scatter(i, 2, 23) * 360.0F, {size, size * 0.8F, size});
        mesa({static_cast<float>(i) * 7.0F + 3.0F, -0.3F, height + 7.0F}, 0.0F,
                    {size, size * 0.3F, size});
    }
    for (int i = 0; i < view.height / 7 + 1; ++i)
        for (const float x : {-9.0F, width + 8.0F})
            mesa({x, -0.3F, static_cast<float>(i) * 8.0F}, scatter(i, 3, 24) * 360.0F,
                        {1.1F, 0.7F, 1.1F});
}

bool meadow(const logic::WorldView& view, int x, int y) {
    const auto grassAt = [&](int column) {
        return column >= 0 && column < view.width &&
               view.tiles[static_cast<std::size_t>(y * view.width + column)] == "grass";
    };
    return grassAt(x - 1) || grassAt(x + 1);
}

void water(const logic::WorldView& view, const Assets& assets, const std::string& look, int x, int y, float time) {
    const auto land = [&](int column, int row) {
        if (column < 0 || row < 0 || column >= view.width || row >= view.height)
            return look == "sea" ? 0.0F : 1.0F;
        return wet(tileAt(view, column, row)) ? 0.0F : 1.0F;
    };
    assets.flow(time, {land(x - 1, y), land(x + 1, y), land(x, y - 1), land(x, y + 1)},
                {land(x - 1, y - 1), land(x + 1, y - 1), land(x - 1, y + 1), land(x + 1, y + 1)});
    assets.draw("tiles", look, cell(x, y));
    assets.still();
}

struct Edge {
    bool joined = false;
    Vector4 color{};
    float snow = 0.0F;
    std::string tree;
};

using Edges = std::array<Edge, 4>;

float coverOf(const Theme& theme, float weather) { return theme.frozen ? 1.0F : theme.snow ? weather : 0.0F; }

Edge edgeTo(const Assets& assets, const Theme& theme, float weather) {
    const Color color = assets.colorOf("tiles", theme.tile(theme.fringe));
    return {true,
            {static_cast<float>(color.r) / 255.0F, static_cast<float>(color.g) / 255.0F,
             static_cast<float>(color.b) / 255.0F, 1.0F},
            coverOf(theme, weather),
            theme.tree};
}

std::size_t sideOf(const logic::WorldView& view, const logic::WorldView& neighbor) {
    if (neighbor.originX + neighbor.width <= 0) return 0;
    if (neighbor.originX >= view.width) return 1;
    return neighbor.originY + neighbor.height <= 0 ? 2 : 3;
}

void blend(const Assets& assets, const logic::WorldView& map, Vector2 origin, const Edges& edges) {
    const Vector4 box{origin.x - 0.5F, origin.y - 0.5F, origin.x + static_cast<float>(map.width) - 0.5F,
                      origin.y + static_cast<float>(map.height) - 0.5F};
    assets.fringe(box, {edges[0].color, edges[1].color, edges[2].color, edges[3].color},
                  {edges[0].snow, edges[1].snow, edges[2].snow, edges[3].snow});
}

std::string treeAt(const logic::WorldView& view, const Theme& theme, const Edges& edges, int x, int y) {
    const std::array<int, 4> away{x, view.width - 1 - x, y, view.height - 1 - y};
    for (std::size_t side = 0; side < edges.size(); ++side) {
        if (!edges[side].joined || away[side] > 3) continue;
        if (scatter(x, y, 13) < 0.55F * (1.0F - static_cast<float>(away[side]) / 4.0F)) return edges[side].tree;
    }
    return theme.tree;
}

void buoy(const logic::WorldView& view, const Assets& assets, int x, int y, float time) {
    const auto at = [x, y](float dx, float dy) {
        return Vector3{static_cast<float>(x) + dx, -0.03F, static_cast<float>(y) + dy};
    };
    const Color rope{246, 242, 234, 255};
    if (x + 1 < view.width && tileAt(view, x + 1, y) == "buoy") DrawCylinderEx(at(0, 0), at(1, 0), 0.035F, 0.035F, 6, rope);
    if (y + 1 < view.height && tileAt(view, x, y + 1) == "buoy") DrawCylinderEx(at(0, 0), at(0, 1), 0.035F, 0.035F, 6, rope);
    const float bob = std::sin(time * 2.2F + static_cast<float>(x + y) * 0.9F) * 0.04F;
    if ((x + y) % 2 == 0)
        assets.draw("props", "buoy", {static_cast<float>(x), bob - 0.05F, static_cast<float>(y)});
    else
        DrawSphere({static_cast<float>(x), bob - 0.05F, static_cast<float>(y)}, 0.11F, Color{232, 67, 44, 255});
}

template <typename Skip>
void land(const logic::WorldView& view, const Assets& assets, const Facades& facades, Vector3 focus, float time,
          const std::optional<Clearing>& clearing, const Edges& edges, const Skip& skip) {
    const Theme& theme = assets.theme(view.mapId);
    for (int y = 0; y < view.height; ++y)
        for (int x = 0; x < view.width; ++x) {
            if (std::abs(static_cast<float>(x) - focus.x) > 22.0F ||
                std::abs(static_cast<float>(y) - focus.z) > 24.0F)
                continue;
            if (skip(x, y)) continue;
            std::string id = tileAt(view, x, y);
            const bool open = cleared(clearing, x, y);
            if (open && (solid(id) || id == "rock" || id == "bush" || id == "water" || id == "chasm" || id == "cliff" || id == "buoy"))
                id = "ground";
            const std::string bare = id == "palm" ? "sand" : solid(id) && id != "tree" ? "ground" : id;
            const std::string floor = theme.tile(id == "flowers" ? std::string("ground") : bare);
            const float turn = id == "rock" || id == "bush" || id == "cliff"
                                   ? std::floor(scatter(x, y, 2) * 4.0F) * 90.0F
                                   : 0.0F;
            if (id == "buoy") {
                water(view, assets, theme.tile("water"), x, y, time);
                buoy(view, assets, x, y, time);
            } else if (id == "water") {
                water(view, assets, floor, x, y, time);
            } else {
                assets.painted(id != "ice");
                assets.draw("tiles", floor, cell(x, y), turn, {1.0F, id == "cliff" ? rise(theme, x, y) : 1.0F, 1.0F});
                if ((id == "rock" || id == "bush") && meadow(view, x, y))
                    assets.draw("tiles", "grass", {static_cast<float>(x), 0.002F, static_cast<float>(y)});
                assets.painted(false);
            }
            if (id == "grass") grass(assets, x, y, time, WHITE, open ? 0.4F : 1.0F);
            if (id == "flowers") assets.draw("props", "flowers", cell(x, y), scatter(x, y, 9) * 360.0F);
            if (id == "tree") plant(assets, treeAt(view, theme, edges, x, y), x, y);
            if (id == "palm" || id == "pine" || id == "crystal") plant(assets, id, x, y);
            if (id == "cave_mouth") assets.draw("props", "arch", cell(x, y));
            if (floor == "ground" && scatter(x, y, 4) < 0.14F)
                assets.draw("tiles", "pebbles", cell(x, y), scatter(x, y, 5) * 360.0F);
        }

    for (const auto& building : view.buildings)
        if (!overlaps(clearing, building) && !skip(building.x, building.y)) facades.draw(building);
}

void neighbors(const logic::WorldView& view, const Assets& assets, const Facades& facades, Vector3 focus, float time,
               const std::optional<Clearing>& clearing) {
    const Theme& theme = assets.theme(view.mapId);
    const float snow = assets.snowAmount();
    for (std::size_t i = 0; i < view.neighbors.size(); ++i) {
        const logic::WorldView& neighbor = view.neighbors[i];
        if (!joined(assets, theme, neighbor)) continue;
        const auto x = static_cast<float>(neighbor.originX);
        const auto y = static_cast<float>(neighbor.originY);
        const auto skip = [&](int column, int row) {
            const float atX = x + static_cast<float>(column);
            const float atY = y + static_cast<float>(row);
            if (inside(view, atX, atY)) return true;
            for (std::size_t other = 0; other < i; ++other)
                if (inside(view.neighbors[other], atX, atY)) return true;
            return false;
        };
        std::optional<Clearing> moved = clearing;
        if (moved) moved = Clearing{moved->left - x, moved->back - y, moved->right - x, moved->front - y};
        const Theme& other = assets.theme(neighbor.mapId);
        assets.snow(other.frozen ? 1.0F : theme.frozen || !other.snow ? 0.0F : snow);
        Edges edges{};
        const std::size_t side = sideOf(view, neighbor);
        edges[side ^ 1U] = edgeTo(assets, theme, snow);
        if (clearing) edges = {};
        blend(assets, neighbor, {x, y}, edges);
        rlPushMatrix();
        rlTranslatef(x, 0.0F, y);
        land(neighbor, assets, facades, {focus.x - x, focus.y, focus.z - y}, time, moved, edges, skip);
        rlPopMatrix();
    }
    assets.snow(snow);
}

}

void drawOutdoors(const logic::WorldView& view, const Assets& assets, const Facades& facades, Vector3 focus,
                  float time, const std::optional<Clearing>& clearing) {
    const Theme& theme = assets.theme(view.mapId);
    const float weather = theme.frozen ? 0.0F : assets.snowAmount();
    Edges edges{};
    for (const auto& neighbor : view.neighbors)
        if (!clearing && joined(assets, theme, neighbor))
            edges[sideOf(view, neighbor)] = edgeTo(assets, assets.theme(neighbor.mapId), weather);
    scenery(view, assets, theme);
    blend(assets, view, {0.0F, 0.0F}, edges);
    surroundings(view, assets, theme, clearing, focus, time);
    land(view, assets, facades, focus, time, clearing, edges, [](int, int) { return false; });
    neighbors(view, assets, facades, focus, time, clearing);
    assets.painted(true);
    assets.draw("tiles", theme.base, {focus.x, -0.31F, focus.z}, 0.0F, {240.0F, 1.0F, 240.0F});
    assets.painted(false);
    blend(assets, view, {0.0F, 0.0F}, {});
}

}
