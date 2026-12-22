#pragma once

#include <filesystem>
#include <stdexcept>
#include <string>
#include <string_view>

#include "pokelib/model/GameState.hpp"
#include "pokelib/model/Trainer.hpp"

namespace pokelib {

inline constexpr int kSaveFormatVersion = 5;

class SaveError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

struct SaveSummary {
    int version = 0;
    std::string playerName;
    int money = 0;
    int badges = 0;
    int partySize = 0;
    int pokedexCaught = 0;
    long long playTimeSeconds = 0;
    std::string mapId;
};

class ISaveService {
public:
    virtual ~ISaveService() = default;

    virtual std::string serialize(const Player& player) const = 0;
    virtual Player deserialize(std::string_view text) const = 0;

    virtual void save(const Player& player, const std::filesystem::path& file) const = 0;
    virtual Player load(const std::filesystem::path& file) const = 0;

    virtual std::string serialize(const GameState& state) const = 0;
    virtual GameState deserializeState(std::string_view text) const = 0;

    virtual void save(const GameState& state, const std::filesystem::path& file) const = 0;
    virtual void saveGame(GameState& state, const std::filesystem::path& file) const = 0;
    virtual GameState loadState(const std::filesystem::path& file) const = 0;

    virtual SaveSummary describe(const std::filesystem::path& file) const = 0;
};

}
