#include "engine/InteriorRenderer.hpp"

#include <algorithm>
#include <string>
#include <vector>

#include <raylib.h>

#include "engine/RoomDecor.hpp"
#include "engine/Shapes.hpp"

namespace game::engine {
namespace {

struct Block {
    int x = 0;
    int y = 0;
    int width = 1;
    int depth = 1;
};

bool isWall(const logic::WorldView& view, int x, int y) {
    return view.tiles[static_cast<std::size_t>(y * view.width + x)] == "wall";
}

bool isBorder(const logic::WorldView& view, int x, int y) {
    return x == 0 || y == 0 || x == view.width - 1 || y == view.height - 1;
}

std::vector<Block> blocksOf(const logic::WorldView& view) {
    std::vector<bool> used(view.tiles.size(), false);
    const auto open = [&](int x, int y) {
        return !isBorder(view, x, y) && isWall(view, x, y) && !used[static_cast<std::size_t>(y * view.width + x)];
    };
    std::vector<Block> blocks;
    for (int y = 1; y < view.height - 1; ++y)
        for (int x = 1; x < view.width - 1; ++x) {
            if (!open(x, y)) continue;
            Block block{x, y, 1, 1};
            while (block.width < 2 && open(x + block.width, y)) ++block.width;
            const auto rowOpen = [&](int row) {
                for (int i = 0; i < block.width; ++i)
                    if (!open(x + i, row)) return false;
                return true;
            };
            while (block.depth < 3 && rowOpen(y + block.depth)) ++block.depth;
            for (int row = 0; row < block.depth; ++row)
                for (int column = 0; column < block.width; ++column)
                    used[static_cast<std::size_t>((y + row) * view.width + x + column)] = true;
            blocks.push_back(block);
        }
    return blocks;
}

}

std::vector<std::string> furnitureFor(const std::string& kind) {
    if (kind == "house") return {"bed", "shelf", "table"};
    if (kind == "laboratory") return {"machine", "shelf", "table"};
    if (kind == "center") return {"counter", "machine", "counter"};
    if (kind == "shop") return {"shelf", "counter", "shelf"};
    if (kind == "museum") return {"case"};
    if (kind == "gym") return {"plant"};
    return {"table"};
}

void drawInterior(const logic::WorldView& view, const Assets& assets, float time, float night) {
    const bool decorated = drawRoom(view, time);
    for (int y = 0; y < view.height; ++y)
        for (int x = 0; x < view.width; ++x) {
            const Vector3 at{static_cast<float>(x), 0.0F, static_cast<float>(y)};
            const Color tint = (x + y) % 2 == 0 ? WHITE : Color{232, 226, 222, 255};
            if (isBorder(view, x, y))
                assets.draw("tiles", y == view.height - 1 ? "wall_low" : "wall", at);
            else if (!decorated)
                assets.draw("tiles", "floor", at, 0.0F, {1.0F, 1.0F, 1.0F}, tint);
        }

    const float centre = static_cast<float>(view.width - 1) / 2.0F;
    assets.draw("props", "mat", {static_cast<float>(view.exitX), 0.03F, static_cast<float>(view.exitY) + 0.2F});
    if (decorated) return;
    assets.draw("props", "rug", {centre, 0.0F, static_cast<float>(view.height) * 0.55F}, 0.0F,
                {static_cast<float>(view.width) * 0.35F, 1.0F, static_cast<float>(view.height) * 0.3F});
    assets.draw("props", "mat", {static_cast<float>(view.exitX), 0.02F, static_cast<float>(view.exitY) + 0.2F});
    for (int x = 2; x < view.width - 2; x += 3)
        assets.draw("props", "window", {static_cast<float>(x) + 0.5F, 0.0F, 0.53F}, 0.0F, {1.0F, 1.0F, 1.0F},
                    ColorLerp(WHITE, {44, 52, 110, 255}, night));

    const auto pieces = furnitureFor(view.roomKind);
    const auto blocks = blocksOf(view);
    for (std::size_t i = 0; i < blocks.size(); ++i) {
        const Block& block = blocks[i];
        const float width = static_cast<float>(block.width);
        const float depth = static_cast<float>(block.depth);
        const Vector3 at{static_cast<float>(block.x) + (width - 1) / 2, 0.0F,
                         static_cast<float>(block.y) + (depth - 1) / 2};
        drawShadow(at, std::min(width, depth) * 0.6F);
        assets.draw("props", pieces[i % pieces.size()], at, 0.0F, {width, 1.0F, depth});
    }
}

}
