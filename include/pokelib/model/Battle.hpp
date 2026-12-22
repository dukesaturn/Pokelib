#pragma once

#include <array>
#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "pokelib/interfaces/IBattleAI.hpp"
#include "pokelib/model/BattleEvent.hpp"
#include "pokelib/model/BattleHistory.hpp"
#include "pokelib/model/BattlePosition.hpp"
#include "pokelib/model/Pokemon.hpp"
#include "pokelib/model/Trainer.hpp"

namespace pokelib {

enum class BattleKind { Wild, Trainer };
enum class BattleState { AwaitingAction, AwaitingSwitch, Finished };
enum class BattleOutcome { None, Won, Lost, Caught, Escaped };

class BattleSetup {
public:
    static BattleSetup againstTrainer(Player& player, Npc& npc) { return BattleSetup(player, npc); }
    static BattleSetup againstWild(Player& player, Pokemon wild) {
        std::vector<Pokemon> list;
        list.push_back(std::move(wild));
        return BattleSetup(player, std::move(list));
    }

    static BattleSetup againstWild(Player& player, std::vector<Pokemon> wild) {
        return BattleSetup(player, std::move(wild));
    }

    BattleSetup withActivePerSide(int count) && {
        activePerSide_ = count;
        return std::move(*this);
    }
    BattleSetup withTerrain(std::string terrainId) && {
        terrain_ = std::move(terrainId);
        return std::move(*this);
    }
    BattleSetup withWeather(std::string weatherId) && {
        weather_ = std::move(weatherId);
        return std::move(*this);
    }

    Player& player() const { return player_; }
    bool isWild() const noexcept { return !npc_.has_value(); }
    Npc& npc() const { return npc_->get(); }
    std::vector<Pokemon> takeWild() { return std::move(wild_); }
    std::optional<int> activePerSide() const noexcept { return activePerSide_; }
    const std::string& weather() const noexcept { return weather_; }
    const std::string& terrain() const noexcept { return terrain_; }

private:
    BattleSetup(Player& player, Npc& npc) : player_(player), npc_(std::ref(npc)) {}
    BattleSetup(Player& player, std::vector<Pokemon> wild) : player_(player), wild_(std::move(wild)) {}

    std::reference_wrapper<Player> player_;
    std::optional<std::reference_wrapper<Npc>> npc_;
    std::vector<Pokemon> wild_;
    std::optional<int> activePerSide_;
    std::string weather_;
    std::string terrain_;
};

struct ActiveSlot {
    std::size_t partyIndex = 0;
    std::array<int, kStageStatCount> stages{};
    int uid = 0;
    bool flinched = false;
    int confusionTurns = 0;
    std::string charging;
    int trappedTurns = 0;
    int infatuatedWithUid = 0;
    bool mustSwitch = false;
    int lastMoveSlot = -1;
    bool shielded = false;
    int protectStreak = 0;
    bool faintHandled = false;
    std::set<std::size_t> faced;
};

struct BattleSideState {
    explicit BattleSideState(Trainer& owner) : trainer(owner) {}

    std::reference_wrapper<Trainer> trainer;
    std::vector<ActiveSlot> slots;
    std::unique_ptr<IBattleAI> ai;
    std::string nameKey;
    std::array<int, 2> screenTurns{0, 0};
    std::array<double, 2> screenMultiplier{1.0, 1.0};
};

class BattleAccess;

class Battle {
public:
    Battle(Battle&&) noexcept;
    Battle& operator=(Battle&&) noexcept;
    ~Battle();

    BattleKind kind() const noexcept { return kind_; }
    BattleState state() const noexcept { return state_; }
    BattleOutcome outcome() const noexcept { return outcome_; }
    bool finished() const noexcept { return state_ == BattleState::Finished; }
    int turn() const noexcept { return turn_; }

    const Player& player() const { return player_.get(); }
    const Trainer& trainer(std::size_t side) const { return sides_.at(side).trainer.get(); }
    std::size_t activeCount(std::size_t side) const { return sides_.at(side).slots.size(); }
    std::size_t activeIndex(std::size_t side, std::size_t slot = 0) const {
        return sides_.at(side).slots.at(slot).partyIndex;
    }
    const Pokemon& active(std::size_t side, std::size_t slot = 0) const {
        const BattleSideState& s = sides_.at(side);
        return s.trainer.get().party()[s.slots.at(slot).partyIndex];
    }
    bool isActive(std::size_t side, std::size_t partyIndex) const {
        for (const ActiveSlot& slot : sides_.at(side).slots)
            if (slot.partyIndex == partyIndex) return true;
        return false;
    }
    int stage(std::size_t side, StageStat stat) const { return stage(side, 0, stat); }
    int stage(std::size_t side, std::size_t slot, StageStat stat) const {
        return sides_.at(side).slots.at(slot).stages[static_cast<std::size_t>(stat)];
    }
    int screenTurnsLeft(std::size_t side, bool physical) const { return sides_.at(side).screenTurns[physical ? 0 : 1]; }
    double screenMultiplier(std::size_t side, bool physical) const { return sides_.at(side).screenMultiplier[physical ? 0 : 1]; }
    bool isTrapped(std::size_t side, std::size_t slot) const { return sides_.at(side).slots.at(slot).trappedTurns > 0; }
    std::size_t actingSlot() const noexcept { return actingSlot_; }
    const std::string& weather() const noexcept { return weather_; }
    int weatherTurnsLeft() const noexcept { return weatherTurns_; }
    const std::string& terrain() const noexcept { return terrain_; }
    int terrainTurnsLeft() const noexcept { return terrainTurns_; }
    std::optional<std::size_t> pendingSwitchSlot() const {
        const BattleSideState& s = sides_[0];
        for (std::size_t slot = 0; slot < s.slots.size(); ++slot)
            if (s.trainer.get().party()[s.slots[slot].partyIndex].isFainted() || s.slots[slot].mustSwitch) return slot;
        return std::nullopt;
    }
    int activePerSide() const noexcept { return activePerSide_; }

    const std::vector<BattleEvent>& log() const noexcept { return log_; }
    const BattleHistory& history() const noexcept { return history_; }
    int uidAt(std::size_t side, std::size_t slot) const { return sides_.at(side).slots.at(slot).uid; }

private:
    friend class BattleAccess;
    Battle(Player& player, Trainer& opponent, std::unique_ptr<Trainer> wildHolder);

    BattleKind kind_ = BattleKind::Wild;
    BattleState state_ = BattleState::AwaitingAction;
    BattleOutcome outcome_ = BattleOutcome::None;
    int turn_ = 1;
    int escapeAttempts_ = 0;
    int prizeMoney_ = 0;
    int activePerSide_ = 1;
    int nextUid_ = 1;
    std::string weather_;
    int weatherTurns_ = 0;
    std::string terrain_;
    int terrainTurns_ = 0;
    std::size_t actingSlot_ = 0;
    std::reference_wrapper<Player> player_;
    std::unique_ptr<Trainer> wildHolder_;
    std::array<BattleSideState, 2> sides_;
    std::vector<BattleEvent> log_;
    BattleHistory history_;
};

}
