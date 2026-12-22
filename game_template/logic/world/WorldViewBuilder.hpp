#pragma once

#include <string>

#include "logic/world/WorldView.hpp"
#include "pokelib/Services.hpp"

namespace game::logic {

WorldView buildWorldView(pokelib::IGameContext& context, const pokelib::WorldView& world,
                         const pokelib::Player& player, std::string message);

}
