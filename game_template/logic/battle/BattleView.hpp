#pragma once

#include <optional>
#include <string>
#include <vector>

namespace game::logic {

struct FighterView {
    int side = 0;
    int slot = 0;
    std::string species;
    std::string name;
    int level = 1;
    int hp = 0;
    int maxHp = 1;
    std::string status;
    bool fainted = false;
    float faintedFor = 0.0F;
    bool airborne = false;
    float experience = -1.0F;
    float experienceGoal = -1.0F;
    float onField = 0.0F;
    bool aquatic = false;
};

struct MenuEntry {
    std::string label;
    std::string detail;
    std::string typeId;
    bool enabled = true;
};

struct MenuView {
    std::string title;
    std::vector<MenuEntry> entries;
    int cursor = 0;
};

struct PulseView {
    int side = 0;
    int slot = 0;
    std::string typeId;
    float age = 0.0F;
};

inline constexpr float kIntroSeconds = 3.0F;
inline constexpr float kBallThrowSeconds = 0.4F;

struct BattleView {
    float introAge = 0.0F;
    std::string introText;
    bool wild = false;
    std::vector<FighterView> fighters;
    std::string message;
    std::string levelLabel;
    std::string hpLabel;
    std::string expLabel;
    std::optional<MenuView> menu;
    std::optional<PulseView> attack;
    std::optional<PulseView> hit;
    std::optional<PulseView> acting;
    std::optional<PulseView> target;

    bool fromBall(int side) const noexcept { return side == 0 || !wild; }
};

}
