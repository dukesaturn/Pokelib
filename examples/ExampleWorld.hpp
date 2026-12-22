#pragma once

#include "pokelib/Services.hpp"

inline pokelib::GameOptions withExampleWorld(pokelib::GameOptions options = {}) {
    options.dataOverrideDirectory = POKELIB_EXAMPLE_WORLD;
    return options;
}
