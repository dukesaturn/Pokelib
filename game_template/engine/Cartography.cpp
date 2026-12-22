#include "engine/Cartography.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <deque>
#include <vector>

namespace game::engine {
namespace {

enum class Ground { Sea, Plain, Meadow, Beach, Forest, Mountain, Snow, Ice, Rock };

constexpr Color kInk{74, 52, 34, 255};
constexpr Color kPaper{240, 228, 196, 255};
constexpr Color kRed{176, 46, 36, 255};
constexpr int kMargin = 9;
constexpr int kShore = 4;

float noise(int x, int y, int salt) {
    auto n = static_cast<unsigned>(x) * 374761393U + static_cast<unsigned>(y) * 668265263U +
             static_cast<unsigned>(salt) * 2246822519U;
    n = (n ^ (n >> 13U)) * 1274126177U;
    return static_cast<float>((n ^ (n >> 16U)) & 0xFFFFU) / 65535.0F;
}

float smooth(float x, float y, int salt) {
    const int left = static_cast<int>(std::floor(x));
    const int top = static_cast<int>(std::floor(y));
    float u = x - static_cast<float>(left);
    float v = y - static_cast<float>(top);
    u = u * u * (3.0F - 2.0F * u);
    v = v * v * (3.0F - 2.0F * v);
    const float upper = std::lerp(noise(left, top, salt), noise(left + 1, top, salt), u);
    const float lower = std::lerp(noise(left, top + 1, salt), noise(left + 1, top + 1, salt), u);
    return std::lerp(upper, lower, v);
}

struct Field {
    int width = 0;
    int height = 0;
    std::vector<float> values;

    float at(int x, int y) const {
        x = std::clamp(x, 0, width - 1);
        y = std::clamp(y, 0, height - 1);
        return values[static_cast<std::size_t>(y * width + x)];
    }

    float sample(float x, float y) const {
        const float fx = x - 0.5F;
        const float fy = y - 0.5F;
        const int left = static_cast<int>(std::floor(fx));
        const int top = static_cast<int>(std::floor(fy));
        const float u = fx - static_cast<float>(left);
        const float v = fy - static_cast<float>(top);
        return std::lerp(std::lerp(at(left, top), at(left + 1, top), u),
                         std::lerp(at(left, top + 1), at(left + 1, top + 1), u), v);
    }

    Field blurred(int radius) const {
        Field result{width, height, std::vector<float>(values.size())};
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x) {
                float sum = 0.0F;
                for (int dy = -radius; dy <= radius; ++dy)
                    for (int dx = -radius; dx <= radius; ++dx) sum += at(x + dx, y + dy);
                const auto side = static_cast<float>(2 * radius + 1);
                result.values[static_cast<std::size_t>(y * width + x)] = sum / (side * side);
            }
        return result;
    }
};

Ground groundOf(const std::string& tile, bool frozen, bool stony) {
    if (tile == "water" || tile == "buoy") return Ground::Sea;
    if (tile == "sand" || tile == "palm") return Ground::Beach;
    if (tile == "tree" || tile == "pine" || tile == "bush") return Ground::Forest;
    if (tile == "cliff" || tile == "cave_mouth" || tile == "crystal") return Ground::Mountain;
    if (tile == "ice") return Ground::Ice;
    if (frozen) return Ground::Snow;
    if (tile == "grass" || tile == "flowers") return Ground::Meadow;
    return stony ? Ground::Rock : Ground::Plain;
}

Color tone(Ground ground) {
    switch (ground) {
    case Ground::Plain: return {196, 196, 128, 255};
    case Ground::Meadow: return {158, 182, 104, 255};
    case Ground::Beach: return {232, 210, 150, 255};
    case Ground::Forest: return {126, 156, 94, 255};
    case Ground::Mountain: return {170, 126, 86, 255};
    case Ground::Snow: return {236, 238, 238, 255};
    case Ground::Ice: return {188, 218, 226, 255};
    case Ground::Rock: return {190, 164, 120, 255};
    case Ground::Sea: break;
    }
    return {140, 184, 190, 255};
}

float elevation(Ground ground) {
    switch (ground) {
    case Ground::Mountain: return 1.0F;
    case Ground::Snow: return 0.5F;
    case Ground::Rock: return 0.55F;
    case Ground::Forest: return 0.35F;
    case Ground::Plain:
    case Ground::Meadow: return 0.2F;
    case Ground::Beach: return 0.08F;
    case Ground::Ice:
    case Ground::Sea: break;
    }
    return 0.0F;
}

Color scaled(Color color, float amount) {
    const auto channel = [amount](unsigned char value) {
        return static_cast<unsigned char>(std::clamp(static_cast<float>(value) * amount, 0.0F, 255.0F));
    };
    return {channel(color.r), channel(color.g), channel(color.b), 255};
}

void inked(const Typeface& face, const std::string& text, float x, float y, float size, Color color) {
    for (const auto& [dx, dy] : std::array<std::array<float, 2>, 8>{
             {{-1.5F, 0}, {1.5F, 0}, {0, -1.5F}, {0, 1.5F}, {-1, -1}, {1, -1}, {-1, 1}, {1, 1}}})
        face.write(text, x + dx, y + dy, size, {228, 210, 160, 220});
    face.write(text, x, y, size, color);
}

void compass(Vector2 centre, float radius, const Typeface& bold) {
    DrawCircleLinesV(centre, radius * 0.72F, Fade(kInk, 0.8F));
    DrawCircleLinesV(centre, radius * 0.62F, Fade(kInk, 0.5F));
    for (int i = 0; i < 8; ++i) {
        const float angle = static_cast<float>(i) * PI / 4.0F;
        const float length = i % 2 == 0 ? radius : radius * 0.55F;
        const Vector2 tip{centre.x + std::sin(angle) * length, centre.y - std::cos(angle) * length};
        const Vector2 right{centre.x + std::sin(angle + PI / 2) * radius * 0.16F,
                            centre.y - std::cos(angle + PI / 2) * radius * 0.16F};
        const Vector2 left{centre.x + std::sin(angle - PI / 2) * radius * 0.16F,
                           centre.y - std::cos(angle - PI / 2) * radius * 0.16F};
        DrawTriangle(tip, left, centre, i == 0 ? kRed : kInk);
        DrawTriangle(tip, centre, right, kPaper);
        DrawLineEx(tip, right, 1.0F, kInk);
    }
    inked(bold, "N", centre.x - bold.width("N", 22) / 2.0F, centre.y - radius - 24.0F, 22, kInk);
}

void peak(Vector2 at, float size, bool snowy) {
    const Vector2 top{at.x, at.y - size};
    const Vector2 left{at.x - size, at.y + size * 0.5F};
    const Vector2 right{at.x + size, at.y + size * 0.5F};
    const Vector2 foot{at.x + size * 0.18F, at.y + size * 0.5F};
    DrawTriangle(top, left, foot, Color{196, 156, 112, 255});
    DrawTriangle(top, foot, right, Color{122, 86, 60, 255});
    if (snowy)
        DrawTriangle(top, {at.x - size * 0.4F, at.y - size * 0.4F}, {at.x + size * 0.4F, at.y - size * 0.4F}, WHITE);
    DrawLineEx(left, top, 1.2F, kInk);
    DrawLineEx(top, right, 1.2F, kInk);
}

void wood(Vector2 at, float size, bool pine) {
    DrawLineEx({at.x, at.y}, {at.x, at.y + size * 0.8F}, 1.5F, kInk);
    const Color leaf = pine ? Color{62, 106, 86, 255} : Color{80, 122, 62, 255};
    if (pine) {
        DrawTriangle({at.x, at.y - size}, {at.x - size * 0.7F, at.y + size * 0.3F},
                     {at.x + size * 0.7F, at.y + size * 0.3F}, leaf);
        return;
    }
    DrawCircleV(at, size * 0.62F, leaf);
    DrawCircleLinesV(at, size * 0.62F, Fade(kInk, 0.7F));
}

void house(Vector2 at, float size, Color roof) {
    DrawRectangleRec({at.x - size * 0.6F, at.y, size * 1.2F, size * 0.8F}, kPaper);
    DrawRectangleLinesEx({at.x - size * 0.6F, at.y, size * 1.2F, size * 0.8F}, 1.0F, kInk);
    DrawTriangle({at.x, at.y - size * 0.7F}, {at.x - size * 0.85F, at.y}, {at.x + size * 0.85F, at.y}, roof);
    DrawLineEx({at.x - size * 0.85F, at.y}, {at.x, at.y - size * 0.7F}, 1.0F, kInk);
    DrawLineEx({at.x, at.y - size * 0.7F}, {at.x + size * 0.85F, at.y}, 1.0F, kInk);
}

void dashed(Vector2 from, Vector2 to, Color color) {
    const float length = std::hypot(to.x - from.x, to.y - from.y);
    if (length < 1.0F) return;
    const Vector2 step{(to.x - from.x) / length, (to.y - from.y) / length};
    for (float at = 0.0F; at < length; at += 11.0F) {
        const float end = std::min(at + 6.0F, length);
        DrawLineEx({from.x + step.x * at, from.y + step.y * at}, {from.x + step.x * end, from.y + step.y * end}, 2.6F,
                   color);
    }
}

}

Cartography::~Cartography() {
    if (sheet_.id != 0) UnloadTexture(sheet_);
}

void Cartography::print(const logic::MapView& view, int width, int height) {
    float left = view.areas.front().x;
    float top = view.areas.front().y;
    float right = left;
    float bottom = top;
    for (const auto& area : view.areas) {
        left = std::min(left, area.x);
        top = std::min(top, area.y);
        right = std::max(right, area.x + static_cast<float>(area.width));
        bottom = std::max(bottom, area.y + static_cast<float>(area.height));
    }
    scale_ = std::min(static_cast<float>(width) / (right - left + 2.0F * kMargin),
                      static_cast<float>(height) / (bottom - top + 2.0F * kMargin));
    origin_ = {(left + right) / 2.0F - static_cast<float>(width) / scale_ / 2.0F,
               (top + bottom) / 2.0F - static_cast<float>(height) / scale_ / 2.0F};

    const int x0 = static_cast<int>(std::floor(origin_.x)) - 1;
    const int y0 = static_cast<int>(std::floor(origin_.y)) - 1;
    const int columns = static_cast<int>(static_cast<float>(width) / scale_) + 4;
    const int rows = static_cast<int>(static_cast<float>(height) / scale_) + 4;
    const auto cells = static_cast<std::size_t>(columns * rows);
    std::vector<Ground> ground(cells, Ground::Sea);
    std::vector<int> reach(cells, -1);
    std::vector<bool> fixed(cells, false);
    std::vector<bool> known(cells, true);
    const auto index = [&](int x, int y) { return static_cast<std::size_t>(y * columns + x); };

    std::deque<std::pair<int, int>> front;
    for (const auto& area : view.areas) {
        if (area.width == 0) continue;
        const auto count = [&](const std::string& tile) { return std::ranges::count(area.tiles, tile); };
        const bool frozen = count("pine") + count("ice") > static_cast<long>(area.tiles.size()) / 20;
        const bool stony = count("cliff") > static_cast<long>(area.tiles.size()) / 8;
        const bool offshore = count("water") + count("buoy") > static_cast<long>(area.tiles.size()) / 2;
        for (int y = 0; y < area.height; ++y)
            for (int x = 0; x < area.width; ++x) {
                const int cx = static_cast<int>(area.x) + x - x0;
                const int cy = static_cast<int>(area.y) + y - y0;
                if (cx < 0 || cy < 0 || cx >= columns || cy >= rows) continue;
                const std::size_t cell = index(cx, cy);
                ground[cell] = groundOf(area.tiles[static_cast<std::size_t>(y * area.width + x)], frozen, stony);
                fixed[cell] = true;
                known[cell] = area.visited;
                if (ground[cell] != Ground::Sea && !offshore) {
                    reach[cell] = 0;
                    front.emplace_back(cx, cy);
                }
            }
    }
    while (!front.empty()) {
        const auto [x, y] = front.front();
        front.pop_front();
        const std::size_t cell = index(x, y);
        const int limit = kShore + static_cast<int>(smooth(static_cast<float>(x) / 6.0F, static_cast<float>(y) / 6.0F, 9) * 7.0F) - 2;
        if (reach[cell] >= limit) continue;
        for (const auto& [dx, dy] : std::array<std::array<int, 2>, 4>{{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}}) {
            const int nx = x + dx;
            const int ny = y + dy;
            if (nx < 0 || ny < 0 || nx >= columns || ny >= rows) continue;
            const std::size_t next = index(nx, ny);
            if (fixed[next] || reach[next] >= 0) continue;
            reach[next] = reach[cell] + 1;
            ground[next] = ground[cell] == Ground::Ice ? Ground::Snow : ground[cell];
            front.emplace_back(nx, ny);
        }
    }

    Field land{columns, rows, std::vector<float>(cells)};
    Field relief = land;
    Field seen = land;
    for (std::size_t i = 0; i < cells; ++i) {
        land.values[i] = ground[i] == Ground::Sea ? 0.0F : 1.0F;
        relief.values[i] = elevation(ground[i]);
        seen.values[i] = known[i] ? 1.0F : 0.0F;
    }
    const Field coast = land.blurred(1);
    const Field hills = relief.blurred(2);
    const Field depth = land.blurred(5);
    const Field fog = seen.blurred(2);

    std::vector<Color> pixels(static_cast<std::size_t>(width * height));
    for (int py = 0; py < height; ++py)
        for (int px = 0; px < width; ++px) {
            const float wx = origin_.x + static_cast<float>(px) / scale_ - static_cast<float>(x0);
            const float wy = origin_.y + static_cast<float>(py) / scale_ - static_cast<float>(y0);
            const float tx = wx + (smooth(wx / 2.3F, wy / 2.3F, 1) - 0.5F) * 1.9F + (smooth(wx / 0.8F, wy / 0.8F, 2) - 0.5F) * 0.7F;
            const float ty = wy + (smooth(wx / 2.3F, wy / 2.3F, 3) - 0.5F) * 1.9F + (smooth(wx / 0.8F, wy / 0.8F, 4) - 0.5F) * 0.7F;
            const float shore = coast.sample(tx, ty) - 0.47F;
            Color color;
            if (shore > 0.0F) {
                std::array<float, 3> sum{};
                float weight = 0.0F;
                for (int dy = -1; dy <= 1; ++dy)
                    for (int dx = -1; dx <= 1; ++dx) {
                        const int cx = std::clamp(static_cast<int>(tx + static_cast<float>(dx) * 0.8F), 0, columns - 1);
                        const int cy = std::clamp(static_cast<int>(ty + static_cast<float>(dy) * 0.8F), 0, rows - 1);
                        const Ground here = ground[index(cx, cy)];
                        if (here == Ground::Sea) continue;
                        const Color shade = tone(here);
                        sum[0] += shade.r;
                        sum[1] += shade.g;
                        sum[2] += shade.b;
                        weight += 1.0F;
                    }
                color = weight > 0.0F ? Color{static_cast<unsigned char>(sum[0] / weight),
                                              static_cast<unsigned char>(sum[1] / weight),
                                              static_cast<unsigned char>(sum[2] / weight), 255}
                                      : tone(Ground::Beach);
                const float slope = hills.sample(tx - 0.9F, ty - 0.9F) - hills.sample(tx + 0.9F, ty + 0.9F);
                color = scaled(color, std::clamp(1.0F - slope * 0.75F, 0.72F, 1.22F));
                if (shore < 0.07F) color = scaled(color, 0.82F);
            } else {
                const float near = depth.sample(tx, ty);
                color = ColorLerp({98, 146, 166, 255}, {166, 204, 200, 255}, std::clamp(near * 2.6F, 0.0F, 1.0F));
                for (const float line : {0.3F, 0.17F, 0.07F})
                    if (std::abs(near - line) < 0.008F) color = scaled(color, 0.9F);
            }
            if (std::abs(shore) < 0.028F) color = ColorLerp(color, kInk, 0.75F);

            const float hidden = 1.0F - std::clamp(fog.sample(tx, ty), 0.0F, 1.0F);
            if (hidden > 0.0F) {
                const float grey = (color.r * 0.3F + color.g * 0.59F + color.b * 0.11F) / 255.0F;
                color = ColorLerp(color, scaled(kPaper, 0.45F + grey * 0.6F), hidden * 0.82F);
            }
            const float grain = 0.93F + 0.1F * smooth(static_cast<float>(px) / 38.0F, static_cast<float>(py) / 38.0F, 5) +
                                0.05F * noise(px, py, 6);
            const float ex = static_cast<float>(std::min(px, width - px)) / 70.0F;
            const float ey = static_cast<float>(std::min(py, height - py)) / 70.0F;
            const float edge = std::clamp(std::min(ex, ey), 0.0F, 1.0F);
            color = ColorLerp(color, {176, 140, 92, 255}, (1.0F - edge) * 0.45F);
            color = ColorTint(scaled(color, grain), {255, 248, 232, 255});
            pixels[static_cast<std::size_t>(py * width + px)] = color;
        }

    const Image image{pixels.data(), width, height, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    if (sheet_.id != 0) UnloadTexture(sheet_);
    sheet_ = LoadTextureFromImage(image);
}

void Cartography::draw(const logic::MapView& view, const Typeface& bold, const Typeface& plain, float time) {
    const auto width = static_cast<float>(GetScreenWidth());
    const auto height = static_cast<float>(GetScreenHeight());
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{58, 40, 28, 255});
    const Rectangle board{22.0F, 20.0F, width - 44.0F, height - 62.0F};
    DrawRectangleRec({board.x - 10, board.y - 10, board.width + 20, board.height + 20}, kPaper);
    if (view.areas.empty()) return;

    std::string signature = std::to_string(GetScreenWidth()) + "x" + std::to_string(GetScreenHeight());
    for (const auto& area : view.areas) signature += area.mapId + (area.visited ? "+" : "-");
    if (signature != printed_) {
        printed_ = signature;
        print(view, static_cast<int>(board.width), static_cast<int>(board.height));
    }
    DrawTextureV(sheet_, {board.x, board.y}, WHITE);
    const auto at = [&](float x, float y) {
        return Vector2{board.x + (x - origin_.x) * scale_, board.y + (y - origin_.y) * scale_};
    };

    for (float x = board.x + board.width / 8.0F; x < board.x + board.width - 1.0F; x += board.width / 8.0F)
        DrawLineEx({x, board.y}, {x, board.y + board.height}, 1.0F, Fade(kInk, 0.14F));
    for (float y = board.y + board.height / 5.0F; y < board.y + board.height - 1.0F; y += board.height / 5.0F)
        DrawLineEx({board.x, y}, {board.x + board.width, y}, 1.0F, Fade(kInk, 0.14F));

    for (const auto& area : view.areas) {
        for (int y = 2; y < area.height; y += 4)
            for (int x = 2; x < area.width; x += 4) {
                const std::string& tile = area.tiles[static_cast<std::size_t>(y * area.width + x)];
                const Vector2 spot = at(area.x + static_cast<float>(x) + noise(x, y, 11) - 0.5F,
                                        area.y + static_cast<float>(y) + noise(x, y, 12) - 0.5F);
                if (tile == "cliff") peak(spot, scale_ * 1.7F, noise(x, y, 13) > 0.6F);
                else if (tile == "tree" || tile == "pine" || tile == "palm")
                    wood(spot, scale_ * 1.15F, tile == "pine");
            }
    }
    for (const auto& road : view.roads) {
        const Vector2 from = at(road.fromX, road.fromY);
        const Vector2 to = at(road.toX, road.toY);
        const Vector2 corner = road.upright ? Vector2{from.x, to.y} : Vector2{to.x, from.y};
        dashed(from, corner, Fade(kRed, 0.8F));
        dashed(corner, to, Fade(kRed, 0.8F));
    }
    for (const auto& area : view.areas) {
        for (const auto& building : area.buildings) {
            const Color roof = building.kind == "center" ? Color{204, 56, 40, 255}
                               : building.kind == "shop" ? Color{46, 92, 170, 255}
                               : building.kind == "gym"  ? Color{214, 148, 30, 255}
                                                         : Color{132, 84, 62, 255};
            house(at(area.x + static_cast<float>(building.x) + static_cast<float>(building.width) / 2.0F,
                     area.y + static_cast<float>(building.y) + static_cast<float>(building.height) / 2.0F),
                  scale_ * 1.7F, roof);
        }
    }

    const float pulse = 0.5F + 0.5F * std::sin(time * 5.0F);
    for (std::size_t i = 0; i < view.areas.size(); ++i) {
        const auto& area = view.areas[i];
        const bool selected = static_cast<int>(i) == view.cursor;
        const Vector2 middle = at(area.x + static_cast<float>(area.width) / 2.0F,
                                  area.y + static_cast<float>(area.height) / 2.0F);
        if (area.width == 0) {
            DrawCircleSector({middle.x, middle.y + 4.0F}, 9.0F, 180.0F, 360.0F, 16, kInk);
            DrawCircleSector({middle.x, middle.y + 4.0F}, 4.5F, 180.0F, 360.0F, 16, Color{30, 18, 14, 255});
        }
        if (area.destination) {
            DrawCircleV(middle, 7.0F, kPaper);
            DrawRing(middle, 4.5F, 7.0F, 0.0F, 360.0F, 24, kInk);
            DrawCircleV(middle, 2.5F, view.flying ? kRed : kInk);
        }
        const float size = selected ? 25.0F : 19.0F;
        const float tag = bold.width(area.name, size);
        const float x = std::clamp(middle.x - tag / 2.0F, board.x + 8.0F, board.x + board.width - tag - 8.0F);
        const float y = std::max(board.y + 6.0F, middle.y + (area.width == 0 ? -34.0F : 12.0F));
        if (selected) {
            const float radius = 20.0F + pulse * 4.0F;
            for (int piece = 0; piece < 10; ++piece) {
                const float angle = static_cast<float>(piece) * 36.0F + time * 40.0F;
                DrawRing(middle, radius, radius + 4.0F, angle, angle + 22.0F, 8, kRed);
            }
            DrawRectangleRounded({x - 12.0F, y - 4.0F, tag + 24.0F, size + 8.0F}, 0.3F, 6, kPaper);
            DrawRectangleRoundedLines({x - 12.0F, y - 4.0F, tag + 24.0F, size + 8.0F}, 0.3F, 6, kRed);
            bold.write(area.name, x, y, size, kRed);
        } else {
            inked(bold, area.name, x, y, size, area.visited ? kInk : Color{112, 92, 70, 255});
        }
    }

    const Vector2 player = at(view.playerX + 0.5F, view.playerY + 0.5F);
    const Vector2 pin{player.x, player.y - 16.0F - pulse * 4.0F};
    DrawEllipse(static_cast<int>(player.x), static_cast<int>(player.y), 6.0F, 3.0F, Fade(BLACK, 0.35F));
    DrawTriangle({pin.x - 8.0F, pin.y + 3.0F}, {player.x, player.y}, {pin.x + 8.0F, pin.y + 3.0F}, kRed);
    DrawCircleV(pin, 10.0F, kRed);
    DrawCircleLinesV(pin, 10.0F, kInk);
    DrawCircleV(pin, 4.0F, kPaper);

    compass({board.x + 92.0F, board.y + board.height - 80.0F}, 46.0F, bold);

    const float ribbon = bold.width(view.title, 30) + 48.0F;
    DrawRectangleRec({board.x + 18, board.y + 16, ribbon, 46}, kPaper);
    DrawRectangleLinesEx({board.x + 18, board.y + 16, ribbon, 46}, 2.0F, kInk);
    DrawRectangleLinesEx({board.x + 23, board.y + 21, ribbon - 10, 36}, 1.0F, kInk);
    bold.write(view.title, board.x + 42, board.y + 23, 30, kInk);

    const float noted = bold.width(view.note, 23) + 36.0F;
    const Rectangle note{board.x + board.width - noted - 16.0F, board.y + board.height - 52.0F, noted, 36.0F};
    DrawRectangleRec(note, kPaper);
    DrawRectangleLinesEx(note, 2.0F, kInk);
    bold.write(view.note, note.x + 18, note.y + 6, 23, kInk);

    DrawRectangleLinesEx(board, 2.0F, kInk);
    DrawRectangleLinesEx({board.x - 7, board.y - 7, board.width + 14, board.height + 14}, 3.0F, kInk);
    plain.write(view.help, 24, height - 26, 20, kPaper);
}

}
