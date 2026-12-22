#pragma once

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/model/Nature.hpp"
#include "pokelib/model/SpeciesData.hpp"
#include "pokelib/model/Gender.hpp"
#include "pokelib/model/Stats.hpp"
#include "pokelib/model/Status.hpp"
#include "pokelib/model/TrainerId.hpp"

namespace pokelib {

class IDataRepository;

struct MoveSlot {
    std::string moveId;
    int pp;
    int maxPp;
    int ppUps = 0;
};

struct TransformState {
    std::reference_wrapper<const SpeciesData> species;
    StatArray<int> stats{};
    std::string abilityId;
    std::vector<MoveSlot> moves;
    bool battleForm = false;
};

struct PokemonState {
    std::string speciesId;
    std::string nickname;
    int level = 1;
    std::optional<int> experience;
    std::string natureId;
    StatArray<int> ivs{};
    StatArray<int> evs{};
    std::optional<int> hp;
    Status status = Status::None;
    int statusCounter = 0;
    std::vector<MoveSlot> moves;
    std::string heldItemId;
    std::optional<Gender> gender;
    std::string abilityId;
    int friendship = 0;
    TrainerId ownerId;
    TrainerId originalTrainerId;
    std::string originalTrainerName;
    std::string originalTrainerNumber;
    bool shiny = false;
    int eggSteps = 0;
    std::vector<std::string> pendingMoves;
};

struct LevelUpResult {
    int levelsGained = 0;
    int newLevel = 0;
    std::vector<std::string> learnedMoves;
    std::vector<std::string> pendingMoves;
};

class Pokemon {
public:
    Pokemon(const IDataRepository& data, PokemonState state);

    const SpeciesData& species() const noexcept { return transform_ ? transform_->species.get() : species_.get(); }
    const Nature& nature() const noexcept { return nature_; }
    const std::string& nickname() const noexcept { return state_.nickname; }
    Gender gender() const noexcept { return *state_.gender; }
    const std::string& abilityId() const noexcept { return transform_ ? transform_->abilityId : state_.abilityId; }
    void setNickname(std::string nickname) { state_.nickname = std::move(nickname); }

    const TrainerId& ownerId() const noexcept { return state_.ownerId; }
    const TrainerId& originalTrainerId() const noexcept { return state_.originalTrainerId; }
    const std::string& originalTrainerName() const noexcept { return state_.originalTrainerName; }
    const std::string& originalTrainerNumber() const noexcept { return state_.originalTrainerNumber; }
    void setOwner(TrainerId id);
    void setOriginalTrainer(std::string name, std::string number);

    int level() const noexcept { return state_.level; }
    int maxLevel() const noexcept;
    int experience() const noexcept { return experience_; }
    int experienceForNextLevel() const;

    const StatArray<int>& ivs() const noexcept { return state_.ivs; }
    const StatArray<int>& evs() const noexcept { return state_.evs; }
    const StatArray<int>& stats() const noexcept { return transform_ ? transform_->stats : stats_; }
    int stat(Stat s) const noexcept { return stats()[index(s)]; }
    int maxHp() const noexcept { return stats_[index(Stat::Hp)]; }

    int hp() const noexcept { return hp_; }
    bool isFainted() const noexcept { return hp_ == 0; }
    int takeDamage(int amount);
    int heal(int amount);
    void revive(int hp);
    void restoreFully();

    Status status() const noexcept { return state_.status; }
    int statusCounter() const noexcept { return state_.statusCounter; }
    bool canHaveStatus(Status status) const;
    bool setStatus(Status status, int counter = 0);
    void setStatusCounter(int counter) noexcept { state_.statusCounter = counter; }
    void clearStatus() noexcept;

    const std::vector<MoveSlot>& moves() const noexcept {
        return transform_ && !transform_->battleForm ? transform_->moves : state_.moves;
    }
    const SpeciesData& baseSpecies() const noexcept { return species_.get(); }
    bool isBattleForm() const noexcept { return transform_ && transform_->battleForm; }
    void assumeForm(const SpeciesData& form);
    bool isTransformed() const noexcept { return transform_.has_value(); }
    const std::optional<TransformState>& transformState() const noexcept { return transform_; }
    void transformInto(const Pokemon& target, int movePp);
    void overrideMove(std::size_t slot, std::string_view moveId, int pp);
    void revertTransform() noexcept { transform_.reset(); }
    bool knowsMove(std::string_view moveId) const;
    bool canLearnByMachine(std::string_view moveId) const;
    bool hasFreeMoveSlot() const;
    bool learnMove(std::string_view moveId);
    void replaceMove(std::size_t slot, std::string_view moveId);
    bool canForgetMove(std::size_t slot) const;
    bool usePp(std::size_t slot);
    int restorePp(std::size_t slot, int amount);

    const std::vector<std::string>& pendingMoves() const noexcept { return pendingMoves_; }
    void learnPendingMove(std::string_view moveId, std::size_t replaceSlot);
    void discardPendingMove(std::string_view moveId);

    LevelUpResult gainExperience(int amount);
    int addEv(Stat stat, int amount);
    int ev(Stat stat) const noexcept { return state_.evs[index(stat)]; }
    int totalEvs() const noexcept;
    bool raiseMaxPp(std::size_t slot, int maxUps, int percentPerUp);
    std::vector<std::string> relearnableMoves() const;

    const std::string& heldItemId() const noexcept { return state_.heldItemId; }
    void setHeldItem(std::string itemId) { state_.heldItemId = std::move(itemId); }
    int friendship() const noexcept { return state_.friendship; }
    bool shiny() const noexcept { return state_.shiny; }
    bool isEgg() const noexcept { return state_.eggSteps > 0; }
    int eggSteps() const noexcept { return state_.eggSteps; }
    bool stepEgg(int steps);
    void changeFriendship(int delta);

    std::optional<std::string> levelEvolution() const;
    std::optional<std::string> itemEvolution(std::string_view itemId) const;
    std::optional<std::string> friendshipEvolution(std::string_view periodId) const;
    std::optional<std::string> tradeEvolution() const;
    void evolveTo(std::string_view speciesId);

    PokemonState snapshot() const;

private:
    void recalculateStats();
    void learnLevelMoves(int level, LevelUpResult& result);
    MoveSlot makeSlot(std::string_view moveId) const;

    std::reference_wrapper<const IDataRepository> data_;
    std::reference_wrapper<const SpeciesData> species_;
    std::reference_wrapper<const Nature> nature_;
    PokemonState state_;
    StatArray<int> stats_{};
    int experience_ = 0;
    int hp_ = 0;
    std::vector<std::string> pendingMoves_;
    std::optional<TransformState> transform_;
    std::vector<MoveSlot>& activeMoves() noexcept {
        return transform_ && !transform_->battleForm ? transform_->moves : state_.moves;
    }
    StatArray<int> statsFor(const SpeciesData& species) const;
    TransformState ownForm() const;
};

}
