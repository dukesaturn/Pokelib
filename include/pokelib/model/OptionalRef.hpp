#pragma once

#include <functional>
#include <optional>

namespace pokelib {

template <typename T>
using OptionalRef = std::optional<std::reference_wrapper<T>>;

}
