#pragma once

#include <cstddef>
#include <optional>
#include <string>

#include "pokelib/model/BattlePosition.hpp"

namespace pokelib {

enum class BattleActionType { Fight, Switch, UseItem, ThrowBall, Run };

struct BattleAction {
    BattleActionType type = BattleActionType::Fight;
    std::size_t index = 0;
    std::string itemId;
    std::size_t slot = 0;
    std::optional<BattlePosition> target;

    static BattleAction fight(std::size_t moveSlot) {
        return {BattleActionType::Fight, moveSlot, {}, 0, std::nullopt};
    }
    static BattleAction switchTo(std::size_t partyIndex) {
        return {BattleActionType::Switch, partyIndex, {}, 0, std::nullopt};
    }
    static BattleAction useItem(std::string itemId, std::size_t partyIndex) {
        return {BattleActionType::UseItem, partyIndex, std::move(itemId), 0, std::nullopt};
    }
    static BattleAction throwBall(std::string itemId) {
        return {BattleActionType::ThrowBall, 0, std::move(itemId), 0, std::nullopt};
    }
    static BattleAction run() { return {BattleActionType::Run, 0, {}, 0, std::nullopt}; }

    BattleAction from(std::size_t activeSlot) && {
        slot = activeSlot;
        return std::move(*this);
    }
    BattleAction at(std::size_t targetSide, std::size_t targetSlot) && {
        target = BattlePosition{targetSide, targetSlot};
        return std::move(*this);
    }
};

}
