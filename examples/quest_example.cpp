#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

namespace {

const char* name(pokelib::QuestStatus status) {
    switch (status) {
        case pokelib::QuestStatus::Unavailable: return "unavailable";
        case pokelib::QuestStatus::Available: return "available";
        case pokelib::QuestStatus::Active: return "active";
        case pokelib::QuestStatus::Completable: return "ready to hand in";
        case pokelib::QuestStatus::Completed: return "completed";
    }
    return "";
}

void show(pokelib::IGameContext& game, const pokelib::Player& player, const std::string& id) {
    auto& text = game.localization();
    std::cout << text.text(game.data().quest(id).nameKey) << " [" << name(game.quests().status(player, id)) << "]\n";
    for (const auto& objective : game.quests().objectives(player, id))
        std::cout << "  [" << (objective.done ? 'x' : ' ') << "] " << text.text(objective.textKey) << '\n';
}

}

int main() {
    auto game = pokelib::createGameContext(withExampleWorld());
    pokelib::Player player = game->trainerFactory().createPlayer("player", "Red");
    const std::string id = "first_steps";

    show(*game, player, id);
    game->quests().start(player, id);
    for (const char* flag : {"has_starter", "met_rival", "beat_flint"}) {
        game->story().set(player, flag);
        show(*game, player, id);
    }
    const auto reward = game->quests().complete(player, id);
    std::cout << "reward: " << reward.money << " coins, " << reward.items.size() << " item kinds; money now "
              << player.money() << '\n';
    show(*game, player, id);

    pokelib::Player other = game->trainerFactory().createPlayer("player", "Blue");
    const auto first = game->quests().advance(other);
    std::cout << "advance started " << first.started.size() << " quest(s)\n";
    for (const char* flag : {"has_starter", "met_rival", "beat_flint"}) game->story().set(other, flag);
    const auto last = game->quests().advance(other);
    std::cout << "advance completed " << last.completed.size() << " quest(s), money " << other.money() << '\n';
    return 0;
}
