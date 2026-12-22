#pragma once

#include "pokelib/model/Battle.hpp"

namespace pokelib {

class BattleAccess {
public:
    static Battle create(Player& player, Trainer& opponent, std::unique_ptr<Trainer> wildHolder) {
        return Battle(player, opponent, std::move(wildHolder));
    }

    static BattleKind& kind(Battle& b) { return b.kind_; }
    static BattleState& state(Battle& b) { return b.state_; }
    static BattleOutcome& outcome(Battle& b) { return b.outcome_; }
    static int& turn(Battle& b) { return b.turn_; }
    static int& escapeAttempts(Battle& b) { return b.escapeAttempts_; }
    static int& prizeMoney(Battle& b) { return b.prizeMoney_; }
    static Player& player(Battle& b) { return b.player_.get(); }
    static int& activePerSide(Battle& b) { return b.activePerSide_; }
    static int newUid(Battle& b) { return b.nextUid_++; }
    static std::string& weather(Battle& b) { return b.weather_; }
    static int& weatherTurns(Battle& b) { return b.weatherTurns_; }
    static std::string& terrain(Battle& b) { return b.terrain_; }
    static int& terrainTurns(Battle& b) { return b.terrainTurns_; }
    static std::size_t& actingSlot(Battle& b) { return b.actingSlot_; }
    static std::array<BattleSideState, 2>& sides(Battle& b) { return b.sides_; }
    static std::vector<BattleEvent>& log(Battle& b) { return b.log_; }
    static BattleHistory& history(Battle& b) { return b.history_; }

    static int slotUid(const Battle& b, BattlePosition position) {
        return b.sides_[position.side].slots.at(position.slot).uid;
    }

    static ActiveSlot& slot(Battle& b, BattlePosition position) {
        return b.sides_[position.side].slots.at(position.slot);
    }

    static Pokemon& active(Battle& b, BattlePosition position) {
        BattleSideState& s = b.sides_[position.side];
        return s.trainer.get().partyMember(s.slots.at(position.slot).partyIndex);
    }

    static Pokemon& active(Battle& b, std::size_t side) { return active(b, BattlePosition{side, 0}); }
};

}
