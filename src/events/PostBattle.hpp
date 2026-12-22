#pragma once

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

inline void evolvePending(IGameContext& game, Player& player) {
    for (std::size_t index = 0; index < player.party().size(); ++index) game.evolutions().evolve(player, index);
}

}
