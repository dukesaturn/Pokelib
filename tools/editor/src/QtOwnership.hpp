#pragma once

#include <utility>

namespace pokelib::editor {

template <typename T, typename... Args>
T& adopt(Args&&... args) {
    return *new T(std::forward<Args>(args)...);
}

}
