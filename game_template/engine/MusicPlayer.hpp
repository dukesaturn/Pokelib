#pragma once

#include <filesystem>
#include <map>
#include <string>

#include <raylib.h>

namespace game::engine {

class MusicPlayer {
public:
    MusicPlayer(const std::filesystem::path& root, bool enabled);
    MusicPlayer(const MusicPlayer&) = delete;
    MusicPlayer& operator=(const MusicPlayer&) = delete;
    ~MusicPlayer();

    void play(const std::string& id, int level);

private:
    std::map<std::string, Music> tracks_;
    std::string current_;
    float volume_ = 0.0F;
};

}
