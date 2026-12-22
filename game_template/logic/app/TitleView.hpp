#pragma once

#include <string>
#include <vector>

namespace game::logic {

struct TitleView {
    std::string title;
    std::string prompt;
    std::string controls;
    std::vector<std::string> entries;
    int cursor = 0;
};

}
