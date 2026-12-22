#pragma once

#include <stdexcept>
#include <string_view>
#include <vector>

#include "pokelib/model/AbilityData.hpp"
#include "pokelib/model/BattleConfig.hpp"
#include "pokelib/model/NewGameConfig.hpp"
#include "pokelib/interfaces/IStatusEffect.hpp"
#include "pokelib/model/GameConfig.hpp"
#include "pokelib/model/GrowthRate.hpp"
#include "pokelib/model/ItemData.hpp"
#include "pokelib/model/MoveData.hpp"
#include "pokelib/model/OptionalRef.hpp"
#include "pokelib/model/Nature.hpp"
#include "pokelib/model/QuestData.hpp"
#include "pokelib/model/ShopData.hpp"
#include "pokelib/model/SpeciesData.hpp"
#include "pokelib/model/TrainerData.hpp"
#include "pokelib/model/TypeChart.hpp"
#include "pokelib/model/WorldData.hpp"

namespace pokelib {

class DataError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class IDataRepository {
public:
    virtual ~IDataRepository() = default;

    virtual const TypeChart& types() const = 0;

    virtual const std::vector<Nature>& natures() const = 0;
    virtual OptionalRef<const Nature> findNature(std::string_view id) const = 0;

    virtual const Nature& nature(std::string_view id) const = 0;

    virtual const std::vector<GrowthRate>& growthRates() const = 0;
    virtual OptionalRef<const GrowthRate> findGrowthRate(std::string_view id) const = 0;

    virtual const GrowthRate& growthRate(std::string_view id) const = 0;

    virtual const std::vector<MoveData>& allMoves() const = 0;
    virtual OptionalRef<const MoveData> findMove(std::string_view id) const = 0;
    virtual const MoveData& move(std::string_view id) const = 0;

    virtual const std::vector<AbilityData>& allAbilities() const = 0;
    virtual OptionalRef<const AbilityData> findAbility(std::string_view id) const = 0;
    virtual const AbilityData& ability(std::string_view id) const = 0;

    virtual const std::vector<ItemData>& allItems() const = 0;
    virtual OptionalRef<const ItemData> findItem(std::string_view id) const = 0;
    virtual const ItemData& item(std::string_view id) const = 0;

    virtual const std::vector<SpeciesData>& allSpecies() const = 0;
    virtual OptionalRef<const SpeciesData> findSpecies(std::string_view id) const = 0;
    virtual OptionalRef<const SpeciesData> findSpeciesByDex(int dexNumber) const = 0;
    virtual const SpeciesData& species(std::string_view id) const = 0;

    virtual const std::vector<TrainerData>& allTrainers() const = 0;
    virtual OptionalRef<const TrainerData> findTrainer(std::string_view id) const = 0;
    virtual const TrainerData& trainer(std::string_view id) const = 0;

    virtual const std::vector<BuildingData>& allBuildings() const = 0;
    virtual OptionalRef<const BuildingData> findBuilding(std::string_view id) const = 0;
    virtual const BuildingData& building(std::string_view id) const = 0;

    virtual const std::vector<MapData>& allMaps() const = 0;
    virtual OptionalRef<const MapData> findMap(std::string_view id) const = 0;
    virtual const MapData& map(std::string_view id) const = 0;

    virtual const std::vector<QuestData>& allQuests() const = 0;
    virtual OptionalRef<const QuestData> findQuest(std::string_view id) const = 0;
    virtual const QuestData& quest(std::string_view id) const = 0;

    virtual const std::vector<ShopData>& allShops() const = 0;
    virtual OptionalRef<const ShopData> findShop(std::string_view id) const = 0;
    virtual const ShopData& shop(std::string_view id) const = 0;

    virtual const NewGameConfig& newGameConfig() const = 0;

    virtual bool isKnownFlag(std::string_view flag) const = 0;

    virtual const WorldConfig& worldConfig() const = 0;

    virtual const GameConfig& gameConfig() const = 0;
    virtual const BattleConfig& battleConfig() const = 0;
    virtual IStatusRegistry& statusEffects() const = 0;
};

}
