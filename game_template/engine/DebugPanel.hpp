#pragma once

#include <string>
#include <vector>

#include <raylib.h>

#include "engine/Theme.hpp"
#include "logic/core/Command.hpp"
#include "logic/debug/DebugView.hpp"

namespace game::engine {

class DebugPanel {
public:
    void draw(const logic::DebugView& view, const Typeface& bold, const Typeface& plain);
    logic::DebugAction input(const logic::DebugView& view);

private:
    struct Zone {
        Rectangle area;
        logic::DebugAction action;
    };

    std::vector<Zone> zones_;
    int listScroll_ = 0;
    int formScroll_ = 0;
    int pickerScroll_ = 0;
    int lastItem_ = -1;
    int lastTab_ = 0;
    std::string lastForm_;
};

}
