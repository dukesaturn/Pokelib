#pragma once

#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "pokelib/model/Bag.hpp"
#include "pokelib/model/PcStorage.hpp"
#include "pokelib/model/DayCare.hpp"
#include "pokelib/model/Pokedex.hpp"
#include "pokelib/model/Pokemon.hpp"
#include "pokelib/model/TrainerData.hpp"
#include "pokelib/model/TrainerId.hpp"
#include "pokelib/model/WorldData.hpp"

namespace pokelib {

class IDataRepository;

class Trainer {
public:
    Trainer(const IDataRepository& data, TrainerId id);
    virtual ~Trainer() = default;

    const TrainerId& id() const noexcept { return id_; }
    Gender gender() const noexcept { return gender_; }
    void setGender(Gender gender);

    Bag& bag() noexcept { return bag_; }
    const Bag& bag() const noexcept { return bag_; }

    int money() const noexcept { return money_; }
    void addMoney(int amount);
    bool spendMoney(int amount);

    const std::vector<Pokemon>& party() const noexcept { return party_; }
    Pokemon& partyMember(std::size_t index);
    bool partyFull() const noexcept;
    bool addToParty(Pokemon&& pokemon);
    Pokemon removeFromParty(std::size_t index);
    void swapParty(std::size_t first, std::size_t second);
    std::optional<std::size_t> firstAbleIndex() const;
    int ableCount() const;
    bool hasAblePokemon() const { return ableCount() > 0; }
    void healAll();

protected:
    const IDataRepository& data() const noexcept { return data_; }

private:
    std::reference_wrapper<const IDataRepository> data_;
    TrainerId id_;
    Gender gender_ = Gender::Male;
    Bag bag_;
    int money_ = 0;
    std::vector<Pokemon> party_;
};

enum class ReceiveDestination { Party, Pc, None };

class Player : public Trainer {
public:
    Player(const IDataRepository& data, TrainerId id, std::string name);

    const std::string& name() const noexcept { return name_; }

    static constexpr std::size_t kTrainerNumberLength = 16;
    const std::string& trainerNumber() const noexcept { return trainerNumber_; }
    bool setTrainerNumber(std::string number);

    Pokedex& pokedex() noexcept { return pokedex_; }
    const Pokedex& pokedex() const noexcept { return pokedex_; }
    DayCare& dayCare() noexcept { return dayCare_; }
    const DayCare& dayCare() const noexcept { return dayCare_; }
    PcStorage& pc() noexcept { return pc_; }
    const PcStorage& pc() const noexcept { return pc_; }
    Bag& pcItems() noexcept { return pcItems_; }
    const Bag& pcItems() const noexcept { return pcItems_; }

    int obedienceLevel() const noexcept { return obedienceLevel_; }
    void setObedienceLevel(int level) noexcept { obedienceLevel_ = level; }

    ReceiveDestination receivePokemon(Pokemon&& pokemon);
    bool depositToPc(std::size_t partyIndex);
    bool withdrawFromPc(std::size_t box, std::size_t slot);

    void addBadge(std::string badgeId);
    bool hasBadge(const std::string& badgeId) const;
    const std::set<std::string>& badges() const noexcept { return badges_; }

    const Location& location() const noexcept { return location_; }
    void setLocation(Location location) { location_ = std::move(location); }

    Direction facing() const noexcept { return facing_; }
    void setFacing(Direction direction) noexcept { facing_ = direction; }
    Position front() const noexcept { return location_.position.step(facing_); }

    const std::set<std::string>& visitedMaps() const noexcept { return visitedMaps_; }
    bool hasVisited(const std::string& mapId) const { return visitedMaps_.contains(mapId); }
    void markVisited(std::string mapId) { visitedMaps_.insert(std::move(mapId)); }

    int repelSteps() const noexcept { return repelSteps_; }
    void setRepelSteps(int steps) noexcept { repelSteps_ = steps < 0 ? 0 : steps; }

    const std::optional<Location>& lastCenter() const noexcept { return lastCenter_; }
    void setLastCenter(Location location) { lastCenter_ = std::move(location); }

    const std::set<std::string>& flags() const noexcept { return flags_; }
    bool hasFlag(const std::string& flag) const { return flags_.contains(flag); }
    void setFlag(std::string flag) { flags_.insert(std::move(flag)); }
    void clearFlag(const std::string& flag) { flags_.erase(flag); }

    const std::vector<TileChange>& tileChanges() const noexcept { return tileChanges_; }
    void changeTile(TileChange change);

private:
    std::string name_;
    std::string trainerNumber_;
    Pokedex pokedex_;
    PcStorage pc_;
    Bag pcItems_;
    int obedienceLevel_;
    DayCare dayCare_;
    std::set<std::string> badges_;
    Location location_;
    Direction facing_ = Direction::Down;
    std::optional<Location> lastCenter_;
    int repelSteps_ = 0;
    std::set<std::string> visitedMaps_;
    std::vector<TileChange> tileChanges_;
    std::set<std::string> flags_;
};

class Npc : public Trainer {
public:
    Npc(const IDataRepository& data, const TrainerData& trainerData);

    const std::string& nameKey() const noexcept { return nameKey_; }
    const std::string& trainerClass() const noexcept { return trainerClass_; }
    int reward() const noexcept { return reward_; }
    const std::string& aiId() const noexcept { return aiId_; }
    std::optional<int> activePerSide() const noexcept { return activePerSide_; }
    std::optional<std::string> dialogueKey(const std::string& line) const;

private:
    std::string nameKey_;
    std::string trainerClass_;
    int reward_;
    std::string aiId_;
    std::optional<int> activePerSide_;
    std::map<std::string, std::string> dialogue_;
};

}
