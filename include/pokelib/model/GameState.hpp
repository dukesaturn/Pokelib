#pragma once

#include <map>
#include <optional>
#include <string>
#include <string_view>

#include "pokelib/model/Trainer.hpp"

namespace pokelib {

class GameState {
public:
    explicit GameState(Player player, long long gameSeconds = 0);

    Player& player() noexcept { return player_; }
    const Player& player() const noexcept { return player_; }

    long long playTimeSeconds() const noexcept { return playTimeSeconds_; }
    void addPlayTime(long long seconds);

    long long gameSeconds() const noexcept { return gameSeconds_; }
    void setGameSeconds(long long seconds);

    const std::map<std::string, std::string, std::less<>>& settings() const noexcept { return settings_; }
    std::optional<std::string> setting(std::string_view key) const;
    std::string setting(std::string_view key, std::string fallback) const;
    void setSetting(std::string key, std::string value);
    void clearSetting(std::string_view key);

private:
    Player player_;
    long long playTimeSeconds_ = 0;
    long long gameSeconds_ = 0;
    std::map<std::string, std::string, std::less<>> settings_;
};

}
