#pragma once

#include <string>

#include <raylib.h>

namespace game::engine {

void drawProjectile(const std::string& typeId, Color color, Vector3 from, Vector3 to, float age);
void drawImpact(const std::string& typeId, Color color, Vector3 at, float age);
void drawBall(Vector3 at, float spin);
void drawBurst(Vector3 at, float progress);

}
