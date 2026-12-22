#pragma once

#include <raylib.h>

namespace game::engine {

void drawShadow(Vector3 at, float radius);
float scatter(int x, int y, int salt);

}
