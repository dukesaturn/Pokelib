#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "logic/world/EvolutionView.hpp"
#include "logic/core/Command.hpp"
#include "logic/core/SoundCue.hpp"
#include "logic/menu/PauseView.hpp"
#include "pokelib/Services.hpp"

namespace game::logic {

enum class PauseAction { None, Save, Map, Fly, Evolve };

class PauseMenu {
public:
    PauseMenu(pokelib::IGameContext& context, pokelib::GameState& state, SoundCues& cues);

    bool isOpen() const noexcept { return open_; }
    const PauseView& view() const noexcept { return view_; }
    void open();
    const Evolved& evolved() const noexcept { return evolved_; }
    void close() noexcept { open_ = false; }
    std::string memberSpecies() const { return state_.player().party()[member_].species().id; }
    PauseAction update(Command command);
    void say(std::string message);

private:
    Evolved evolved_;
    enum class Screen { Root, Party, Bag, ItemTarget, Dex, Card, Options, Member };

    void show(Screen screen, int cursor);
    void build();
    PauseAction confirm();
    void back();
    void side(int step);
    void buildParty();
    void buildBag();
    void buildDex();
    void describeEntry();
    void buildCard();
    void buildOptions();
    void buildMember();
    void describe(const pokelib::Pokemon& pokemon);
    std::vector<pokelib::ItemCategory> pockets() const;
    int level(const std::string& key) const;
    std::string text(const std::string& key, const pokelib::TextParams& params = {}) const;

    pokelib::IGameContext& context_;
    pokelib::GameState& state_;
    SoundCues& cues_;
    PauseView view_;
    Screen screen_ = Screen::Root;
    bool open_ = false;
    int rootCursor_ = 0;
    int bagCursor_ = 0;
    std::size_t pocket_ = 0;
    std::string item_;
    std::optional<std::size_t> moving_;
    std::size_t member_ = 0;
};

}
