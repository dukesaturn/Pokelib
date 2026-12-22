#include "Components.hpp"
#include "pokelib/events/StandardEvents.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

namespace pokelib {
namespace impl {
namespace {

std::unique_ptr<core::IResourceProvider> buildResources(const GameOptions& options) {
    std::vector<std::unique_ptr<core::IResourceProvider>> layers;
    if (options.dataOverrideDirectory)
        layers.push_back(core::createDirectoryResourceProvider(*options.dataOverrideDirectory));
    layers.push_back(core::createEmbeddedResourceProvider());
    return core::createLayeredResourceProvider(std::move(layers));
}

class GameContext final : public IGameContext {
public:
    explicit GameContext(const GameOptions& options)
        : json_(core::createJsonService()),
          resources_(buildResources(options)),
          data_(createDataRepository(*json_, *resources_)),
          localization_(createLocalizationService(*json_, *resources_, "en")),
          random_(options.randomSeed ? createSeededRandom(*options.randomSeed) : createRandom()),
          pokemonFactory_(createPokemonFactory(*data_, *random_)),
          itemService_(createItemService(*data_, *localization_, [this]() -> IEventService& { return *events_; })),
          trainerFactory_(createTrainerFactory(*data_, *pokemonFactory_)),
          battleAis_(createBattleAIRegistry(*data_, *random_)),
          battleEngine_(createBattleEngine(*data_, *random_, *itemService_, *battleAis_,
                                             [this](Player& player, const BattleEvent& event) {
                                                 const std::string& key = event.key();
                                                 if (!event.has("species")) return;
                                                 if (key == "level_up")
                                                     announceLevelUp(*events_, player, event.text("species"),
                                                                     event.number("level"),
                                                                     data_->gameConfig().maxLevel,
                                                                     static_cast<std::size_t>(event.number("index")));
                                                 else if (key == "wants_to_learn")
                                                     events_->run(player, "move_learn_requested",
                                                                  event.text("species"));
                                                 else if (key == "status_inflicted" && event.number("side") == 0)
                                                     events_->run(player, "status_applied", event.text("status"),
                                                                  static_cast<std::size_t>(event.number("index")));
                                                 else if (key == "status_cured" && event.number("side") == 0)
                                                     events_->run(player, "status_cured", event.text("status"),
                                                                  static_cast<std::size_t>(event.number("index")));
                                                 else if (key == "fainted" && event.number("side") == 0)
                                                     events_->run(player, "pokemon_fainted", event.text("species"),
                                                                  static_cast<std::size_t>(event.number("index")));
                                             })),
          timeOfDay_(createTimeOfDayService(*data_)),
          story_(createStoryService(*data_, [this]() -> IEventService& { return *events_; })),
          world_(createWorldService(*data_, *story_, [this] { return descriptive_ && descriptive_->frozen(); })),
          clock_(createClockService(*data_, *timeOfDay_, [this]() -> IEventService& { return *events_; })),
          encounters_(createEncounterService(*data_, *timeOfDay_, *clock_, *world_, *random_, *pokemonFactory_)),
          events_(createEventService(*data_, *story_, *world_, [this]() -> IGameContext& { return *this; })),
          descriptive_(createDescriptiveEventService([this]() -> IGameContext& { return *this; })),
          interactions_(createInteractionService(*world_, *story_, *events_)),
          quests_(createQuestService(*data_, *story_, *events_)),
          shops_(createShopService(*data_, *world_, *events_)),
          center_(createCenterService(*world_, *events_)),
          defeat_(createDefeatService(*events_)),
          trade_(createPokemonTradeService(*events_)),
          breeding_(createBreedingService(*data_, *random_, *pokemonFactory_, *events_)),
          evolutions_(createEvolutionService(*events_)),
          gifts_(createGiftService(*events_)),
          friendship_(createFriendshipService(*events_)),
          pokedex_(createPokedexService()),
          obedience_(createObedienceService(*data_)),
          trainerEncounters_(createTrainerEncounterService(*world_, *story_, *trainerFactory_, *battleEngine_, *events_)),
          exploration_(createExplorationService(*data_, *world_, *events_, *interactions_, *trainerEncounters_,
                                                *encounters_, *clock_, *center_, *random_)),
          battleSessions_(createBattleSessionService(*data_, *localization_, *itemService_, *battleEngine_,
                                                     *trainerEncounters_, *trainerFactory_, *events_)),
          saveService_(createSaveService(*json_, *data_, *pokemonFactory_, *trainerFactory_, *events_)) {
        registerStandardEvents(*events_);
        localization_->setLanguage(options.language);
    }

    IDataRepository& data() override { return *data_; }
    ILocalizationService& localization() override { return *localization_; }
    IRandom& random() override { return *random_; }
    IPokemonFactory& pokemonFactory() override { return *pokemonFactory_; }
    IItemService& itemService() override { return *itemService_; }
    ITrainerFactory& trainerFactory() override { return *trainerFactory_; }
    IBattleAIRegistry& battleAis() override { return *battleAis_; }
    IBattleEngine& battleEngine() override { return *battleEngine_; }
    IBattleSessionService& battleSessions() override { return *battleSessions_; }
    ITimeOfDayService& timeOfDay() override { return *timeOfDay_; }
    IClockService& clock() override { return *clock_; }
    IDefeatService& defeat() override { return *defeat_; }

    GameState newGame(TrainerId id, std::string name) override {
        Player player = trainerFactory_->createPlayer(std::move(id), std::move(name));
        events_->run(player, NewGameEvent::kId);
        return GameState(std::move(player), data_->worldConfig().clock.startHour * 3600LL);
    }
    IWorldService& world() override { return *world_; }
    IEncounterService& encounters() override { return *encounters_; }
    IStoryService& story() override { return *story_; }
    IEventService& events() override { return *events_; }
    IExplorationService& exploration() override { return *exploration_; }
    IQuestService& quests() override { return *quests_; }
    IInteractionService& interactions() override { return *interactions_; }
    IDescriptiveEventService& descriptiveEvents() override { return *descriptive_; }
    IShopService& shops() override { return *shops_; }
    ICenterService& center() override { return *center_; }
    IPokemonTradeService& pokemonTrade() override { return *trade_; }
    IBreedingService& breeding() override { return *breeding_; }
    IEvolutionService& evolutions() override { return *evolutions_; }
    IGiftService& gifts() override { return *gifts_; }
    IFriendshipService& friendship() override { return *friendship_; }
    IPokedexService& pokedex() override { return *pokedex_; }
    IObedienceService& obedience() override { return *obedience_; }
    IStatusRegistry& statusEffects() override { return data_->statusEffects(); }
    ITrainerEncounterService& trainerEncounters() override { return *trainerEncounters_; }
    ISaveService& saveService() override { return *saveService_; }
    std::unique_ptr<ISaveSlotService> saveSlots(std::filesystem::path directory) override {
        return createSaveSlotService(*saveService_, std::move(directory));
    }

private:
    std::unique_ptr<core::IJsonService> json_;
    std::unique_ptr<core::IResourceProvider> resources_;
    std::unique_ptr<IDataRepository> data_;
    std::unique_ptr<ILocalizationService> localization_;
    std::unique_ptr<IRandom> random_;
    std::unique_ptr<IPokemonFactory> pokemonFactory_;
    std::unique_ptr<IItemService> itemService_;
    std::unique_ptr<ITrainerFactory> trainerFactory_;
    std::unique_ptr<IBattleAIRegistry> battleAis_;
    std::unique_ptr<IBattleEngine> battleEngine_;
    std::unique_ptr<ITimeOfDayService> timeOfDay_;
    std::unique_ptr<IStoryService> story_;
    std::unique_ptr<IWorldService> world_;
    std::unique_ptr<IClockService> clock_;
    std::unique_ptr<IEncounterService> encounters_;
    std::unique_ptr<IEventService> events_;
    std::unique_ptr<IDescriptiveEventService> descriptive_;
    std::unique_ptr<IInteractionService> interactions_;
    std::unique_ptr<IQuestService> quests_;
    std::unique_ptr<IShopService> shops_;
    std::unique_ptr<ICenterService> center_;
    std::unique_ptr<IDefeatService> defeat_;
    std::unique_ptr<IPokemonTradeService> trade_;
    std::unique_ptr<IBreedingService> breeding_;
    std::unique_ptr<IEvolutionService> evolutions_;
    std::unique_ptr<IGiftService> gifts_;
    std::unique_ptr<IFriendshipService> friendship_;
    std::unique_ptr<IPokedexService> pokedex_;
    std::unique_ptr<IObedienceService> obedience_;
    std::unique_ptr<ITrainerEncounterService> trainerEncounters_;
    std::unique_ptr<IExplorationService> exploration_;
    std::unique_ptr<IBattleSessionService> battleSessions_;
    std::unique_ptr<ISaveService> saveService_;
};

}
}

std::unique_ptr<IGameContext> createGameContext(const GameOptions& options) {
    return std::make_unique<impl::GameContext>(options);
}

}
