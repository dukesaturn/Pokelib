#pragma once

#include <raylib.h>

namespace game::engine {

inline constexpr float kIntroCover = 1.15F;

void drawIntroCover(float age);
void drawIntroReveal(float age);

}
