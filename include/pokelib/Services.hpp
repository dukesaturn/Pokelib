#pragma once

#include <memory>

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

std::unique_ptr<IGameContext> createGameContext(const GameOptions& options = {});

}
