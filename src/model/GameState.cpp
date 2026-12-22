#include "pokelib/model/GameState.hpp"

#include <stdexcept>

namespace pokelib {

GameState::GameState(Player player, long long gameSeconds) : player_(std::move(player)) {
    setGameSeconds(gameSeconds);
}

void GameState::addPlayTime(long long seconds) {
    if (seconds < 0) throw std::invalid_argument("play time cannot go backwards");
    playTimeSeconds_ += seconds;
}

void GameState::setGameSeconds(long long seconds) {
    if (seconds < 0) throw std::invalid_argument("game time cannot be negative");
    gameSeconds_ = seconds;
}

std::optional<std::string> GameState::setting(std::string_view key) const {
    const auto it = settings_.find(key);
    if (it == settings_.end()) return std::nullopt;
    return it->second;
}

std::string GameState::setting(std::string_view key, std::string fallback) const {
    const auto it = settings_.find(key);
    return it == settings_.end() ? std::move(fallback) : it->second;
}

void GameState::setSetting(std::string key, std::string value) {
    if (key.empty()) throw std::invalid_argument("a setting needs a key");
    settings_[std::move(key)] = std::move(value);
}

void GameState::clearSetting(std::string_view key) {
    if (const auto it = settings_.find(key); it != settings_.end()) settings_.erase(it);
}

}
