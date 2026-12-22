#pragma once

#include <cstdint>
#include <functional>

#include "pokelib/interfaces/IEvolutionService.hpp"
#include "pokelib/interfaces/IObedienceService.hpp"
#include "pokelib/interfaces/IPokedexService.hpp"
#include "pokelib/interfaces/IFriendshipService.hpp"
#include "pokelib/interfaces/IGiftService.hpp"
#include <memory>
#include <string>

#include "pokelib/core/IJsonService.hpp"
#include "pokelib/core/IResourceProvider.hpp"
#include "pokelib/interfaces/IBattleAIRegistry.hpp"
#include "battle/BattleStepper.hpp"
#include "pokelib/interfaces/IBattleEngine.hpp"
#include "pokelib/interfaces/IBattleSession.hpp"
#include "pokelib/interfaces/IEventService.hpp"
#include "pokelib/interfaces/IExplorationService.hpp"
#include "pokelib/interfaces/IInteractionService.hpp"
#include "pokelib/interfaces/ICenterService.hpp"
#include "pokelib/interfaces/IBreedingService.hpp"
#include "pokelib/interfaces/ISaveSlotService.hpp"
#include "pokelib/interfaces/IPokemonTradeService.hpp"
#include "pokelib/interfaces/IClockService.hpp"
#include "pokelib/interfaces/IDefeatService.hpp"
#include "pokelib/interfaces/IDescriptiveEventService.hpp"
#include "pokelib/interfaces/IShopService.hpp"
#include "pokelib/interfaces/IStoryService.hpp"
#include "pokelib/interfaces/ITrainerEncounterService.hpp"
#include "pokelib/interfaces/IEncounterService.hpp"
#include "pokelib/interfaces/IDataRepository.hpp"
#include "pokelib/interfaces/IItemService.hpp"
#include "pokelib/interfaces/ILocalizationService.hpp"
#include "pokelib/interfaces/IPokemonFactory.hpp"
#include "pokelib/interfaces/IQuestService.hpp"
#include "pokelib/interfaces/IRandom.hpp"
#include "pokelib/interfaces/ISaveService.hpp"
#include "pokelib/interfaces/ITimeOfDayService.hpp"
#include "pokelib/interfaces/ITrainerFactory.hpp"
#include "pokelib/interfaces/IWorldService.hpp"

namespace pokelib {

std::unique_ptr<IDataRepository> createDataRepository(const core::IJsonService& json,
                                                      const core::IResourceProvider& resources);

std::unique_ptr<ILocalizationService> createLocalizationService(
    const core::IJsonService& json, const core::IResourceProvider& resources,
    std::string defaultLanguage = "en");

std::unique_ptr<IRandom> createRandom();

std::unique_ptr<IRandom> createSeededRandom(std::uint64_t seed);

std::unique_ptr<IPokemonFactory> createPokemonFactory(const IDataRepository& data, IRandom& random);

std::unique_ptr<ITrainerFactory> createTrainerFactory(const IDataRepository& data,
                                                      const IPokemonFactory& pokemonFactory);

std::unique_ptr<ITimeOfDayService> createTimeOfDayService(const IDataRepository& data);

std::unique_ptr<IClockService> createClockService(const IDataRepository& data, const ITimeOfDayService& time,
                                                std::function<IEventService&()> events);

std::unique_ptr<IDefeatService> createDefeatService(IEventService& events);

std::unique_ptr<IEncounterService> createEncounterService(const IDataRepository& data,
                                                          const ITimeOfDayService& time,
                                                          const IClockService& clock,
                                                          const IWorldService& world, IRandom& random,
                                                          const IPokemonFactory& pokemonFactory);

std::unique_ptr<IStoryService> createStoryService(const IDataRepository& data, std::function<IEventService&()> events);

std::unique_ptr<IWorldService> createWorldService(const IDataRepository& data, const IStoryService& story,
                                                  std::function<bool()> frozen = {});

std::unique_ptr<IDescriptiveEventService> createDescriptiveEventService(std::function<IGameContext&()> context);

std::unique_ptr<IEventService> createEventService(const IDataRepository& data, const IStoryService& story,
                                                  const IWorldService& world,
                                                  std::function<IGameContext&()> context);

std::unique_ptr<IInteractionService> createInteractionService(const IWorldService& world,
                                                              const IStoryService& story,
                                                              IEventService& events);

std::unique_ptr<IExplorationService> createExplorationService(
    const IDataRepository& data, const IWorldService& world, IEventService& events,
    const IInteractionService& interactions, const ITrainerEncounterService& trainers,
    const IEncounterService& encounters, const IClockService& clock, const ICenterService& center, IRandom& random);

void runWildOutcomeEvent(IEventService& events, Player& player, BattleOutcome outcome, const std::vector<Pokemon>& foes);

void announceLevelUp(IEventService& events, Player& player, const std::string& species, int level, int maxLevel,
                     std::size_t index);

std::unique_ptr<IFriendshipService> createFriendshipService(IEventService& events);

std::unique_ptr<IPokedexService> createPokedexService();

std::unique_ptr<IStatusRegistry> createStatusRegistry(const BattleConfig& config);

std::unique_ptr<IObedienceService> createObedienceService(const IDataRepository& data);

std::unique_ptr<IEvolutionService> createEvolutionService(IEventService& events);

std::unique_ptr<IGiftService> createGiftService(IEventService& events);

std::unique_ptr<IQuestService> createQuestService(const IDataRepository& data, const IStoryService& story,
                                                 IEventService& events);

std::unique_ptr<IShopService> createShopService(const IDataRepository& data, const IWorldService& world,
                                               IEventService& events);

std::unique_ptr<ICenterService> createCenterService(const IWorldService& world, IEventService& events);

std::unique_ptr<IPokemonTradeService> createPokemonTradeService(IEventService& events);

std::unique_ptr<IBreedingService> createBreedingService(const IDataRepository& data, IRandom& random,
                                                        const IPokemonFactory& factory, IEventService& events);

std::unique_ptr<ITrainerEncounterService> createTrainerEncounterService(const IWorldService& world,
                                                                        const IStoryService& story,
                                                                        const ITrainerFactory& trainerFactory,
                                                                        const IBattleEngine& engine,
                                                                        IEventService& events);

std::unique_ptr<ISaveSlotService> createSaveSlotService(const ISaveService& saves, std::filesystem::path directory);

std::unique_ptr<ISaveService> createSaveService(const core::IJsonService& json,
                                                const IDataRepository& data,
                                                const IPokemonFactory& pokemonFactory,
                                                const ITrainerFactory& trainerFactory,
                                                IEventService& events);

std::unique_ptr<IBattleAIRegistry> createBattleAIRegistry(const IDataRepository& data, IRandom& random);

std::unique_ptr<IBattleStepper> createBattleStepper(const IDataRepository& data, IRandom& random,
                                                    const IItemService& items,
                                                    const IBattleAIRegistry& ais);

using BattleEventHook = std::function<void(Player&, const BattleEvent&)>;

std::unique_ptr<IBattleEngine> createBattleEngine(const IDataRepository& data, IRandom& random,
                                                  const IItemService& items,
                                                  const IBattleAIRegistry& ais, BattleEventHook hook);

std::unique_ptr<IBattleSessionService> createBattleSessionService(const IDataRepository& data,
                                                                  const ILocalizationService& texts,
                                                                  const IItemService& items,
                                                                  const IBattleEngine& engine,
                                                                  const ITrainerEncounterService& trainers,
                                                                  const ITrainerFactory& factory,
                                                                  IEventService& events);

std::unique_ptr<IItemService> createItemService(const IDataRepository& data,
                                                const ILocalizationService& localization,
                                                std::function<IEventService&()> events);

}
