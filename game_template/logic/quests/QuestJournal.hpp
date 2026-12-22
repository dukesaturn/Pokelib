#pragma once

#include <string>

#include "logic/quests/JournalView.hpp"
#include "pokelib/Services.hpp"

namespace game::logic {

class QuestJournal {
public:
    explicit QuestJournal(pokelib::IGameContext& context) : context_(context) {}

    std::string advance(pokelib::Player& player) const;
    void open(const pokelib::Player& player);
    void close() noexcept { open_ = false; }

    bool isOpen() const noexcept { return open_; }
    const JournalView& view() const noexcept { return view_; }

private:
    JournalQuest describe(const pokelib::Player& player, const std::string& questId, bool completed) const;

    pokelib::IGameContext& context_;
    JournalView view_;
    bool open_ = false;
};

}
