#pragma once

#include <cstddef>

#include "pokelib/model/Trainer.hpp"

namespace pokelib {

class IFriendshipService {
public:
    virtual ~IFriendshipService() = default;

    virtual int change(Player& player, std::size_t partyIndex, int delta) const = 0;
};

}
