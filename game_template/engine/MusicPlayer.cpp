#include "engine/MusicPlayer.hpp"

#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <vector>

#include <nlohmann/json.hpp>

namespace game::engine {

MusicPlayer::MusicPlayer(const std::filesystem::path& root, bool enabled) {
    if (!enabled) return;
    std::ifstream stream(root / "bindings" / "music.json");
    if (!stream) throw std::runtime_error("cannot open music.json");
    const auto document = nlohmann::json::parse(stream);
    volume_ = document.at("volume").get<float>();
    InitAudioDevice();
    if (!IsAudioDeviceReady()) return;
    for (const auto& [id, file] : document.at("tracks").items()) {
        const auto path = root / file.get<std::string>();
        Music music = LoadMusicStream(path.string().c_str());
        if (!IsMusicValid(music)) continue;
        const auto once = document.value("once", std::vector<std::string>{});
        music.looping = std::ranges::find(once, std::string(id)) == once.end();
        tracks_.emplace(id, music);
    }
}

MusicPlayer::~MusicPlayer() {
    for (const auto& [id, music] : tracks_) UnloadMusicStream(music);
    if (IsAudioDeviceReady()) CloseAudioDevice();
}

void MusicPlayer::play(const std::string& id, int level) {
    const auto next = tracks_.find(id);
    if (next == tracks_.end()) return;
    if (current_ != id) {
        if (const auto last = tracks_.find(current_); last != tracks_.end()) StopMusicStream(last->second);
        PlayMusicStream(next->second);
        current_ = id;
    }
    SetMusicVolume(next->second, volume_ * static_cast<float>(level) / 7.0F);
    UpdateMusicStream(next->second);
}

}
