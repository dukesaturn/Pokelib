#include "Components.hpp"

namespace pokelib {

void runWildOutcomeEvent(IEventService& events, Player& player, BattleOutcome outcome, const std::vector<Pokemon>& foes) {
    const std::string subject = foes.empty() ? std::string() : foes.front().species().id;
    switch (outcome) {
    case BattleOutcome::Won: events.run(player, "wild_victory", subject); break;
    case BattleOutcome::Caught: events.run(player, "caught", subject); break;
    case BattleOutcome::Escaped: events.run(player, "fled", subject); break;
    default: break;
    }
}

void announceLevelUp(IEventService& events, Player& player, const std::string& species, int level, int maxLevel,
                     std::size_t index) {
    events.run(player, "level_up", species, index);
    if (level >= maxLevel) events.run(player, "level_cap_reached", species, index);
}

}
