#include "engine/SoundPlayer.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <numbers>
#include <stdexcept>
#include <vector>

#include <nlohmann/json.hpp>

namespace game::engine {
namespace {

constexpr int kRate = 32000;
constexpr float kCryGap = 0.55F;
constexpr std::array<std::pair<float, float>, 4> kVoices{{{1.0F, 1.0F}, {1.26F, 0.6F}, {1.5F, 0.5F}, {0.5F, 0.45F}}};

Sound synthesizeCry(const std::string& species) {
    std::uint32_t seed = 2166136261U;
    for (const char letter : species) seed = (seed ^ static_cast<unsigned char>(letter)) * 16777619U;
    const auto pick = [&seed](float low, float high) {
        seed = seed * 1664525U + 1013904223U;
        return low + (high - low) * static_cast<float>(seed >> 8) / static_cast<float>(1U << 24);
    };
    const float base = pick(180.0F, 760.0F);
    const float wobble = pick(9.0F, 38.0F);
    const float depth = pick(0.02F, 0.22F);
    const float ratio = pick(1.45F, 2.6F);
    const float grit = pick(0.0F, 0.6F);
    std::vector<short> samples;
    const int syllables = pick(0.0F, 1.0F) > 0.45F ? 2 : 1;
    for (int part = 0; part < syllables; ++part) {
        const float length = pick(0.14F, 0.34F);
        const float from = base * pick(0.8F, 1.35F);
        const float to = base * pick(0.55F, 1.5F);
        const int count = static_cast<int>(length * kRate);
        float phase = 0.0F;
        for (int i = 0; i < count; ++i) {
            const float along = static_cast<float>(i) / static_cast<float>(count);
            const float time = static_cast<float>(i) / kRate;
            const float shake = 1.0F + depth * std::sin(2.0F * std::numbers::pi_v<float> * wobble * time);
            phase += (from + (to - from) * along) * shake / kRate;
            float voices = 0.0F;
            for (const auto& [pitch, gain] : kVoices) {
                const float angle = 2.0F * std::numbers::pi_v<float> * phase * pitch;
                const float soft = std::sin(angle + 1.6F * std::sin(angle * ratio));
                const float hard = soft > 0.0F ? 0.6F : -0.6F;
                voices += (soft + (hard - soft) * grit) * gain;
            }
            const float envelope = std::min(1.0F, along * 14.0F) * std::min(1.0F, (1.0F - along) * 4.0F);
            samples.push_back(static_cast<short>(voices * 0.5F * envelope * 15000.0F));
        }
        samples.insert(samples.end(), kRate / 30, 0);
    }
    const Wave wave{static_cast<unsigned int>(samples.size()), kRate, 16, 1, samples.data()};
    return LoadSoundFromWave(wave);
}

}

SoundPlayer::SoundPlayer(const std::filesystem::path& root, bool enabled) : root_(root) {
    if (!enabled || !IsAudioDeviceReady()) return;
    std::ifstream stream(root / "bindings" / "sounds.json");
    if (!stream) throw std::runtime_error("cannot open sounds.json");
    const auto document = nlohmann::json::parse(stream);
    volume_ = document.at("volume").get<float>();
    for (const auto& [id, file] : document.at("sounds").items()) {
        const Sound sound = LoadSound((root / file.get<std::string>()).string().c_str());
        if (IsSoundValid(sound)) sounds_.emplace(id, sound);
    }
    enabled_ = true;
}

SoundPlayer::~SoundPlayer() {
    for (const auto& [id, sound] : sounds_) UnloadSound(sound);
    for (const auto& [id, sound] : cries_) UnloadSound(sound);
}

std::optional<Sound> SoundPlayer::cry(const std::string& species) {
    if (const auto found = cries_.find(species); found != cries_.end()) return found->second;
    Sound sound{};
    for (const auto* extension : {".ogg", ".wav", ".mp3"}) {
        const auto file = root_ / "cries" / (species + extension);
        if (std::filesystem::exists(file)) sound = LoadSound(file.string().c_str());
        if (IsSoundValid(sound)) break;
    }
    if (!IsSoundValid(sound)) sound = synthesizeCry(species);
    if (!IsSoundValid(sound)) return std::nullopt;
    cries_.emplace(species, sound);
    return sound;
}

void SoundPlayer::queue(const logic::SoundCues& cues) {
    if (!enabled_) return;
    for (const auto& cue : cues) pending_.push_back({cue.id, cue.species});
}

void SoundPlayer::play(const Pending& pending, float volume) {
    std::optional<Sound> sound;
    float pitch = 1.0F;
    if (!pending.species.empty()) {
        sound = cry(pending.species);
        if (pending.id == "faint") pitch = 0.7F;
    } else if (const auto found = sounds_.find(pending.id); found != sounds_.end()) {
        sound = found->second;
    }
    if (!sound) return;
    SetSoundVolume(*sound, volume);
    SetSoundPitch(*sound, pitch);
    PlaySound(*sound);
}

void SoundPlayer::update(float seconds, int level) {
    if (!enabled_) return;
    const float volume = volume_ * static_cast<float>(level) / 10.0F;
    wait_ = std::max(0.0F, wait_ - seconds);
    std::deque<Pending> later;
    for (const auto& pending : pending_) {
        if (!pending.species.empty()) {
            if (wait_ > 0.0F) {
                later.push_back(pending);
                continue;
            }
            wait_ = kCryGap;
        }
        play(pending, volume);
    }
    pending_ = std::move(later);
}

}
