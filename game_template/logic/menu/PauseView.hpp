#pragma once

#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace game::logic {

struct PauseEntry {
    std::string label;
    std::string detail;
    std::string typeId;
    float health = -1.0F;
    bool marked = false;
};

struct DexView {
    bool known = false;
    std::string number;
    std::string name;
    std::vector<std::pair<std::string, std::string>> types;
    std::string description;
    std::vector<std::pair<std::string, std::string>> measures;
    std::string seen;
    std::string caught;
};

struct PauseView {
    std::string title;
    std::vector<PauseEntry> entries;
    int cursor = 0;
    std::vector<std::pair<std::string, std::string>> facts;
    std::string portrait;
    std::string message;
    std::string help;
    std::optional<DexView> dex;
};

}
