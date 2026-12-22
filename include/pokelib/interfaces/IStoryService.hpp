#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "pokelib/model/Trainer.hpp"
#include "pokelib/model/WorldError.hpp"

namespace pokelib {

class IStoryService {
public:
    virtual ~IStoryService() = default;

    virtual bool has(const Player& player, std::string_view flag) const = 0;
    virtual void set(Player& player, std::string_view flag) const = 0;
    virtual void clear(Player& player, std::string_view flag) const = 0;

    virtual bool satisfied(const Player& player, const std::vector<std::string>& requirements) const = 0;

    virtual std::string defeatedFlag(std::string_view trainerId) const = 0;
};

}
