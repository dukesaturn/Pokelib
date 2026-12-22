#pragma once

#include <string>

#include "pokelib/model/Battle.hpp"

namespace pokelib {

inline BattleEvent pokemonEvent(std::string key, std::size_t side, const Pokemon& pokemon) {
    BattleEvent event(std::move(key));
    event.with("side", static_cast<int>(side))
        .with("species", pokemon.species().id)
        .with("nickname", pokemon.nickname());
    return event;
}

inline BattleEvent subjectEvent(std::string key, const Battle& battle, BattlePosition position) {
    BattleEvent event = pokemonEvent(std::move(key), position.side, battle.active(position.side, position.slot));
    event.with("slot", static_cast<int>(position.slot))
        .with("index", static_cast<int>(battle.activeIndex(position.side, position.slot)));
    return event;
}

inline void addHp(BattleEvent& event, const Pokemon& pokemon) {
    event.with("hp", pokemon.hp()).with("maxHp", pokemon.maxHp());
}

}
