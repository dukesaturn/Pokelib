#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>

#include "pokelib/interfaces/IBattleAIRegistry.hpp"
#include "pokelib/interfaces/ICenterService.hpp"
#include "pokelib/interfaces/IClockService.hpp"
#include "pokelib/interfaces/IDefeatService.hpp"
#include "pokelib/interfaces/IBreedingService.hpp"
#include "pokelib/interfaces/ISaveSlotService.hpp"
#include "pokelib/interfaces/IPokemonTradeService.hpp"
#include "pokelib/interfaces/IDescriptiveEventService.hpp"
#include "pokelib/interfaces/IBattleEngine.hpp"
#include "pokelib/interfaces/IBattleSession.hpp"
#include "pokelib/interfaces/IDataRepository.hpp"
#include "pokelib/interfaces/IEncounterService.hpp"
#include "pokelib/interfaces/IEventService.hpp"
#include "pokelib/interfaces/IEvolutionService.hpp"
#include "pokelib/interfaces/IExplorationService.hpp"
#include "pokelib/interfaces/IFriendshipService.hpp"
#include "pokelib/interfaces/IGiftService.hpp"
#include "pokelib/interfaces/IObedienceService.hpp"
#include "pokelib/interfaces/IPokedexService.hpp"
#include "pokelib/interfaces/IInteractionService.hpp"
#include "pokelib/interfaces/IItemService.hpp"
#include "pokelib/interfaces/ILocalizationService.hpp"
#include "pokelib/interfaces/IPokemonFactory.hpp"
#include "pokelib/interfaces/IQuestService.hpp"
#include "pokelib/interfaces/IRandom.hpp"
#include "pokelib/interfaces/ISaveService.hpp"
#include "pokelib/interfaces/IShopService.hpp"
#include "pokelib/interfaces/IStoryService.hpp"
#include "pokelib/interfaces/ITimeOfDayService.hpp"
#include "pokelib/interfaces/ITrainerEncounterService.hpp"
#include "pokelib/interfaces/ITrainerFactory.hpp"
#include "pokelib/interfaces/IWorldService.hpp"

namespace pokelib {

struct GameOptions {
    std::optional<std::filesystem::path> dataOverrideDirectory;
    std::string language = "en";
    std::optional<std::uint64_t> randomSeed;
};

class IGameContext {
public:
    virtual ~IGameContext() = default;

    virtual IDataRepository& data() = 0;
    virtual ILocalizationService& localization() = 0;
    virtual IRandom& random() = 0;
    virtual IPokemonFactory& pokemonFactory() = 0;
    virtual IItemService& itemService() = 0;
    virtual ITrainerFactory& trainerFactory() = 0;
    virtual IBattleAIRegistry& battleAis() = 0;
    virtual IBattleEngine& battleEngine() = 0;
    virtual IBattleSessionService& battleSessions() = 0;
    virtual ITimeOfDayService& timeOfDay() = 0;
    virtual IClockService& clock() = 0;
    virtual IDefeatService& defeat() = 0;
    virtual IPokemonTradeService& pokemonTrade() = 0;
    virtual IBreedingService& breeding() = 0;
    virtual IEvolutionService& evolutions() = 0;
    virtual IGiftService& gifts() = 0;
    virtual IFriendshipService& friendship() = 0;
    virtual IPokedexService& pokedex() = 0;
    virtual IObedienceService& obedience() = 0;
    virtual IStatusRegistry& statusEffects() = 0;
    virtual GameState newGame(TrainerId id, std::string name) = 0;
    virtual IWorldService& world() = 0;
    virtual IEncounterService& encounters() = 0;
    virtual IStoryService& story() = 0;
    virtual IEventService& events() = 0;
    virtual IDescriptiveEventService& descriptiveEvents() = 0;
    virtual IInteractionService& interactions() = 0;
    virtual IExplorationService& exploration() = 0;
    virtual IQuestService& quests() = 0;
    virtual IShopService& shops() = 0;
    virtual ICenterService& center() = 0;
    virtual ITrainerEncounterService& trainerEncounters() = 0;
    virtual ISaveService& saveService() = 0;
    virtual std::unique_ptr<ISaveSlotService> saveSlots(std::filesystem::path directory) = 0;
};

}
