#include "pokelib/model/Status.hpp"

#include <array>

namespace pokelib {

const Status Status::None{"none"};
const Status Status::Burn{"burn"};
const Status Status::Freeze{"freeze"};
const Status Status::Paralysis{"paralysis"};
const Status Status::Poison{"poison"};
const Status Status::BadPoison{"badPoison"};
const Status Status::Sleep{"sleep"};

std::string statusId(const Status& status) { return status.id(); }

std::optional<Status> statusFromId(std::string_view id) noexcept {
    for (const Status* standard : {&Status::None, &Status::Burn, &Status::Freeze, &Status::Paralysis,
                                   &Status::Poison, &Status::BadPoison, &Status::Sleep})
        if (standard->id() == id) return *standard;
    return std::nullopt;
}

}
