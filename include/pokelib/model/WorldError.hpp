#pragma once

#include <stdexcept>

namespace pokelib {

class WorldError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

}
