#pragma once

#include <optional>
#include <string>

#include "logic/core/Command.hpp"
#include "logic/core/SoundCue.hpp"
#include "logic/map/MapView.hpp"
#include "pokelib/Services.hpp"

namespace game::logic {

class WorldMap {
public:
    WorldMap(pokelib::IGameContext& context, SoundCues& cues);

    bool isOpen() const noexcept { return open_; }
    const MapView& view() const noexcept { return view_; }
    void open(const pokelib::Player& player, bool flying);
    std::optional<std::string> update(Command command);

private:
    void lay(const pokelib::Player& player);
    void move(int stepX, int stepY);
    void describe();

    pokelib::IGameContext& context_;
    SoundCues& cues_;
    MapView view_;
    std::string here_;
    bool open_ = false;
};

}
