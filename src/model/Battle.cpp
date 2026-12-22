#include "pokelib/model/Battle.hpp"

namespace pokelib {

Battle::Battle(Player& player, Trainer& opponent, std::unique_ptr<Trainer> wildHolder)
    : player_(player),
      wildHolder_(std::move(wildHolder)),
      sides_{BattleSideState(player), BattleSideState(opponent)} {}

Battle::Battle(Battle&&) noexcept = default;
Battle& Battle::operator=(Battle&&) noexcept = default;
Battle::~Battle() = default;

}
