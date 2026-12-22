#pragma once

#include <cstddef>
#include <string>

namespace game::logic {

inline constexpr float kEvolutionMorph = 1.6F;
inline constexpr float kEvolutionReveal = 5.0F;
inline constexpr float kEvolutionSettled = 5.8F;

struct Evolved {
    std::string from;
    std::string to;
    std::string name;
    std::size_t index = 0;
    bool cancellable = false;
};

struct EvolutionView {
    std::string from;
    std::string to;
    std::string message;
    std::string help;
    float age = 0.0F;
    std::string name;
    std::size_t index = 0;
    bool cancellable = false;
    bool stopped = false;
};

}
