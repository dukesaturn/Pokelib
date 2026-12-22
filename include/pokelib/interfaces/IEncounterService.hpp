#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/model/GameState.hpp"
#include "pokelib/model/Pokemon.hpp"
#include "pokelib/model/WorldError.hpp"
#include "pokelib/model/Trainer.hpp"

namespace pokelib {

struct EncounterEntry {
    std::string speciesId;
    int minLevel = 1;
    int maxLevel = 1;
    int weight = 1;
};

class IEncounterService {
public:
    virtual ~IEncounterService() = default;

    virtual std::vector<EncounterEntry> table(std::string_view mapId, std::string_view kind, int hour) const = 0;

    virtual std::optional<Pokemon> roll(std::string_view mapId, std::string_view kind, int hour) const = 0;

    virtual std::optional<Pokemon> onStep(Player& player, int hour) const = 0;
    virtual std::optional<Pokemon> onStep(GameState& state) const = 0;

    virtual bool canFish(const Player& player, std::string_view rodItemId) const = 0;
    virtual std::optional<Pokemon> fish(Player& player, std::string_view rodItemId, int hour) const = 0;
    virtual std::optional<Pokemon> fish(GameState& state, std::string_view rodItemId) const = 0;

    virtual bool useRepel(Player& player, std::string_view itemId) const = 0;
};

}
