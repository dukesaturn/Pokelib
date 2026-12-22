#include "engine/Shapes.hpp"

#include <cstdint>

namespace game::engine {

void drawShadow(Vector3 at, float radius) {
    DrawCylinder(at, radius, radius, 0.004F, 20, Fade(BLACK, 0.16F));
    DrawCylinder({at.x, at.y + 0.004F, at.z}, radius * 0.66F, radius * 0.66F, 0.004F, 20, Fade(BLACK, 0.16F));
}

float scatter(int x, int y, int salt) {
    std::uint32_t value = static_cast<std::uint32_t>(x) * 73856093U ^ static_cast<std::uint32_t>(y) * 19349663U ^
                          static_cast<std::uint32_t>(salt) * 83492791U;
    value ^= value >> 13U;
    value *= 0x5bd1e995U;
    value ^= value >> 15U;
    return static_cast<float>(value % 10000U) / 10000.0F;
}

}
