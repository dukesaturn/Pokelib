#pragma once

#include <string>
#include <vector>

namespace game::logic {

struct SoundCue {
    std::string id;
    std::string species;
};

using SoundCues = std::vector<SoundCue>;

}
