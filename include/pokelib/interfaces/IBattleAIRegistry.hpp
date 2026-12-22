#pragma once

#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/interfaces/IBattleAI.hpp"

namespace pokelib {

class IDataRepository;
class IRandom;

using BattleAiFactory =
    std::function<std::unique_ptr<IBattleAI>(const IDataRepository&, IRandom&)>;

class IBattleAIRegistry {
public:
    virtual ~IBattleAIRegistry() = default;

    virtual void add(std::string id, BattleAiFactory factory) = 0;
    virtual bool has(std::string_view id) const = 0;
    virtual std::vector<std::string> ids() const = 0;
    virtual std::unique_ptr<IBattleAI> create(std::string_view id) const = 0;
};

}
