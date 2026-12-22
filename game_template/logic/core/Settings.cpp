#include "logic/core/Settings.hpp"

#include <fstream>
#include <stdexcept>

#include <nlohmann/json.hpp>

namespace game::logic {

Settings loadSettings(const std::filesystem::path& file) {
    std::ifstream stream(file);
    if (!stream) throw std::runtime_error("cannot open " + file.string());
    const auto root = nlohmann::json::parse(stream);
    const auto& world = root.at("worldCamera");
    const auto& arena = root.at("arenaCamera");

    Settings settings;
    settings.language = root.at("language").get<std::string>();
    settings.messageSeconds = root.at("messageSeconds").get<float>();
    settings.stepSeconds = root.at("stepSeconds").get<float>();
    settings.playerName = root.at("playerName").get<std::string>();
    settings.worldCamera = {world.at("height").get<float>(), world.at("distance").get<float>(),
                            world.at("fov").get<float>()};
    settings.arenaCamera = {arena.at("x").get<float>(), arena.at("y").get<float>(), arena.at("z").get<float>(),
                            arena.at("fov").get<float>(), arena.at("sway").get<float>()};
    return settings;
}

}
