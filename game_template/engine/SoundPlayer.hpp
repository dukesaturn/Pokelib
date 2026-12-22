#pragma once

#include <deque>
#include <filesystem>
#include <map>
#include <optional>
#include <string>

#include <raylib.h>

#include "logic/core/SoundCue.hpp"

namespace game::engine {

class SoundPlayer {
public:
    SoundPlayer(const std::filesystem::path& root, bool enabled);
    SoundPlayer(const SoundPlayer&) = delete;
    SoundPlayer& operator=(const SoundPlayer&) = delete;
    ~SoundPlayer();

    void queue(const logic::SoundCues& cues);
    void update(float seconds, int level);

private:
    struct Pending {
        std::string id;
        std::string species;
    };

    void play(const Pending& pending, float volume);
    std::optional<Sound> cry(const std::string& species);

    std::filesystem::path root_;
    std::map<std::string, Sound> sounds_;
    std::map<std::string, Sound> cries_;
    std::deque<Pending> pending_;
    float wait_ = 0.0F;
    float volume_ = 1.0F;
    bool enabled_ = false;
};

}
