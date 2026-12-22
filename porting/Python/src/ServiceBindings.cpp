#include <chrono>

#include "Bindings.hpp"
#include "pokelib/events/StandardEvents.hpp"

namespace pokepy {
namespace {

struct PyEventContext {
    py::object game;
    py::object player;
    std::string subject;
    std::optional<std::size_t> index;
    int amount = 0;
};

struct PyDescriptiveContext {
    py::object game;
    py::object player;
    py::object events;
};

using EventFactory = std::unique_ptr<IGameEvent> (*)();

const std::vector<std::pair<std::string, EventFactory>>& standardEventFactories() {
    static const std::vector<std::pair<std::string, EventFactory>> factories = {
    {HealPartyEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<HealPartyEvent>(); }},
    {NewGameEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<NewGameEvent>(); }},
    {DefeatEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<DefeatEvent>(); }},
    {VictoryEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<VictoryEvent>(); }},
    {HallOfFameEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<HallOfFameEvent>(); }},
    {WildVictoryEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<WildVictoryEvent>(); }},
    {CaughtEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<CaughtEvent>(); }},
    {FledEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<FledEvent>(); }},
    {LevelUpEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<LevelUpEvent>(); }},
    {StepTakenEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<StepTakenEvent>(); }},
    {PokemonFaintedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<PokemonFaintedEvent>(); }},
    {EvolutionEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<EvolutionEvent>(); }},
    {MapEnterEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<MapEnterEvent>(); }},
    {MapExitEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<MapExitEvent>(); }},
    {BuildingEnterEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<BuildingEnterEvent>(); }},
    {BuildingExitEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<BuildingExitEvent>(); }},
    {TalkEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<TalkEvent>(); }},
    {StatusAppliedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<StatusAppliedEvent>(); }},
    {StatusCuredEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<StatusCuredEvent>(); }},
    {ItemFoundEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<ItemFoundEvent>(); }},
    {ShinyFoundEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<ShinyFoundEvent>(); }},
    {ShopBoughtEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<ShopBoughtEvent>(); }},
    {ShopSoldEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<ShopSoldEvent>(); }},
    {QuestStartedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<QuestStartedEvent>(); }},
    {QuestCompletedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<QuestCompletedEvent>(); }},
    {TradeCompletedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<TradeCompletedEvent>(); }},
    {TimeOfDayChangedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<TimeOfDayChangedEvent>(); }},
    {MoveLearnRequestedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<MoveLearnRequestedEvent>(); }},
    {GameLoadedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<GameLoadedEvent>(); }},
    {GameSavedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<GameSavedEvent>(); }},
    {StoryFlagSetEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<StoryFlagSetEvent>(); }},
    {FieldMoveUsedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<FieldMoveUsedEvent>(); }},
    {FlyToEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<FlyToEvent>(); }},
    {PcDepositEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<PcDepositEvent>(); }},
    {PcWithdrawEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<PcWithdrawEvent>(); }},
    {PcOpenedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<PcOpenedEvent>(); }},
    {PokemonReceivedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<PokemonReceivedEvent>(); }},
    {StarterChosenEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<StarterChosenEvent>(); }},
    {ItemUsedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<ItemUsedEvent>(); }},
    {EggHatchedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<EggHatchedEvent>(); }},
    {CenterHealedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<CenterHealedEvent>(); }},
    {BadgeEarnedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<BadgeEarnedEvent>(); }},
    {TrainerChallengedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<TrainerChallengedEvent>(); }},
    {LevelCapReachedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<LevelCapReachedEvent>(); }},
    {FriendshipChangedEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<FriendshipChangedEvent>(); }},
    {GameWonEvent::kId, []() -> std::unique_ptr<IGameEvent> { return std::make_unique<GameWonEvent>(); }},
    };
    return factories;
}

class StandardEvent {
public:
    explicit StandardEvent(const std::string& id) {
        for (const auto& [name, make] : standardEventFactories()) {
            if (name == id) {
                event_ = make();
                return;
            }
        }
        throw WorldError("unknown standard event: " + id);
    }

    std::string id() const { return event_->id(); }

    void run(const PyEventContext& context) {
        auto& game = context.game.cast<IGameContext&>();
        auto& player = context.player.cast<Player&>();
        EventContext native{game, player, context.subject, context.index.value_or(kNoPartyIndex), context.amount};
        event_->run(native);
    }

private:
    std::unique_ptr<IGameEvent> event_;
};

py::object refTo(Player& player) { return py::cast(player, py::return_value_policy::reference); }
py::object refTo(IGameContext& game) { return py::cast(game, py::return_value_policy::reference); }

class PyGameEvent final : public IGameEvent {
public:
    explicit PyGameEvent(py::object target)
        : id_(target.attr("id")().cast<std::string>()), target_(std::move(target)) {}
    std::string id() const override { return id_; }
    void run(EventContext& context) override {
        py::gil_scoped_acquire gil;
        std::optional<std::size_t> index;
        if (context.index != kNoPartyIndex) index = context.index;
        target_.get().attr("run")(PyEventContext{refTo(context.game), refTo(context.player), context.subject, index,
                                                 context.amount});
    }

private:
    std::string id_;
    GilGuarded target_;
};

class PyDescriptiveEvent final : public IDescriptiveEvent {
public:
    explicit PyDescriptiveEvent(py::object target)
        : id_(target.attr("id")().cast<std::string>()), target_(std::move(target)) {}
    std::string id() const override { return id_; }
    void prepare(DescriptiveContext& context) override { call("prepare", context); }
    void run(DescriptiveContext& context) override { call("run", context); }
    void finish(DescriptiveContext& context) override { call("finish", context); }

private:
    void call(const char* method, DescriptiveContext& context) {
        py::gil_scoped_acquire gil;
        target_.get().attr(method)(PyDescriptiveContext{
            refTo(context.game), refTo(context.player),
            py::cast(context.events, py::return_value_policy::reference)});
    }
    std::string id_;
    GilGuarded target_;
};

void bindValues(py::module_& m) {
    py::class_<ItemUseContext>(m, "ItemUseContext")
        .def(py::init([](std::optional<std::size_t> slot, std::optional<std::size_t> replace) {
                 return ItemUseContext{slot, replace};
             }),
             py::arg("move_slot") = py::none(), py::arg("replace_move_slot") = py::none())
        .def_readwrite("move_slot", &ItemUseContext::moveSlot)
        .def_readwrite("replace_move_slot", &ItemUseContext::replaceMoveSlot);
    py::class_<ItemUseResult>(m, "ItemUseResult")
        .def_readonly("used", &ItemUseResult::used)
        .def_readonly("messages", &ItemUseResult::messages)
        .def_readonly("level_up", &ItemUseResult::levelUp)
        .def_readonly("evolved_into", &ItemUseResult::evolvedInto);

    py::class_<SaveSummary>(m, "SaveSummary")
        .def_readonly("version", &SaveSummary::version)
        .def_readonly("player_name", &SaveSummary::playerName)
        .def_readonly("money", &SaveSummary::money)
        .def_readonly("badges", &SaveSummary::badges)
        .def_readonly("party_size", &SaveSummary::partySize)
        .def_readonly("pokedex_caught", &SaveSummary::pokedexCaught)
        .def_readonly("play_time_seconds", &SaveSummary::playTimeSeconds)
        .def_readonly("map_id", &SaveSummary::mapId);
    py::class_<SaveSlotInfo>(m, "SaveSlotInfo")
        .def_readonly("slot", &SaveSlotInfo::slot)
        .def_readonly("file", &SaveSlotInfo::file)
        .def_readonly("valid", &SaveSlotInfo::valid)
        .def_readonly("error", &SaveSlotInfo::error)
        .def_readonly("summary", &SaveSlotInfo::summary)
        .def_property_readonly("modified", [](const SaveSlotInfo& self) {
            const auto time = std::chrono::file_clock::to_sys(self.modified);
            return std::chrono::duration<double>(time.time_since_epoch()).count();
        });

    py::enum_<MoveOutcome>(m, "MoveOutcome")
        .value("MOVED", MoveOutcome::Moved)
        .value("WARPED", MoveOutcome::Warped)
        .value("BLOCKED", MoveOutcome::Blocked)
        .value("NEEDS_MOVE", MoveOutcome::NeedsMove);
    py::class_<MoveCheck>(m, "MoveCheck")
        .def_readonly("outcome", &MoveCheck::outcome)
        .def_readonly("required_move", &MoveCheck::requiredMove)
        .def_readonly("used_move", &MoveCheck::usedMove)
        .def_property_readonly("allowed", &MoveCheck::allowed);

    py::class_<EncounterEntry>(m, "EncounterEntry")
        .def_readonly("species_id", &EncounterEntry::speciesId)
        .def_readonly("min_level", &EncounterEntry::minLevel)
        .def_readonly("max_level", &EncounterEntry::maxLevel)
        .def_readonly("weight", &EncounterEntry::weight);

    py::enum_<TradeResult>(m, "TradeResult")
        .value("OK", TradeResult::Ok)
        .value("NOT_HERE", TradeResult::NotHere)
        .value("NOT_IN_STOCK", TradeResult::NotInStock)
        .value("NOT_ENOUGH_MONEY", TradeResult::NotEnoughMoney)
        .value("BAG_FULL", TradeResult::BagFull)
        .value("NOT_SELLABLE", TradeResult::NotSellable)
        .value("NOT_IN_BAG", TradeResult::NotInBag)
        .value("INVALID_QUANTITY", TradeResult::InvalidQuantity);

    py::enum_<InteractionKind>(m, "InteractionKind")
        .value("NOTHING", InteractionKind::Nothing)
        .value("TALK", InteractionKind::Talk)
        .value("PICKUP", InteractionKind::Pickup)
        .value("PICKUP_BAG_FULL", InteractionKind::PickupBagFull)
        .value("EVENT", InteractionKind::Event);
    py::class_<InteractionResult>(m, "InteractionResult")
        .def_readonly("kind", &InteractionResult::kind)
        .def_readonly("id", &InteractionResult::id)
        .def_readonly("text_key", &InteractionResult::textKey)
        .def_readonly("item_id", &InteractionResult::itemId)
        .def_readonly("quantity", &InteractionResult::quantity)
        .def_readonly("event_id", &InteractionResult::eventId);

    py::enum_<QuestStatus>(m, "QuestStatus")
        .value("UNAVAILABLE", QuestStatus::Unavailable)
        .value("AVAILABLE", QuestStatus::Available)
        .value("ACTIVE", QuestStatus::Active)
        .value("COMPLETABLE", QuestStatus::Completable)
        .value("COMPLETED", QuestStatus::Completed);
    py::class_<ObjectiveState>(m, "ObjectiveState")
        .def_readonly("id", &ObjectiveState::id)
        .def_readonly("text_key", &ObjectiveState::textKey)
        .def_readonly("done", &ObjectiveState::done);
    py::class_<QuestReward>(m, "QuestReward")
        .def_readonly("money", &QuestReward::money)
        .def_readonly("items", &QuestReward::items)
        .def_readonly("not_given", &QuestReward::notGiven);
    py::class_<CompletedQuest>(m, "CompletedQuest")
        .def_readonly("id", &CompletedQuest::id)
        .def_readonly("reward", &CompletedQuest::reward);
    py::class_<QuestProgress>(m, "QuestProgress")
        .def_readonly("started", &QuestProgress::started)
        .def_readonly("completed", &QuestProgress::completed)
        .def_property_readonly("empty", &QuestProgress::empty);

    py::class_<DefeatResult>(m, "DefeatResult")
        .def_readonly("money_lost", &DefeatResult::moneyLost)
        .def_readonly("destination", &DefeatResult::destination)
        .def_readonly("at_last_center", &DefeatResult::atLastCenter);
    py::class_<PokemonTradeResult>(m, "PokemonTradeResult")
        .def_readonly("first_evolved_into", &PokemonTradeResult::firstEvolvedInto)
        .def_readonly("second_evolved_into", &PokemonTradeResult::secondEvolvedInto);
    py::enum_<DescriptivePhase>(m, "DescriptivePhase")
        .value("IDLE", DescriptivePhase::Idle)
        .value("PREPARED", DescriptivePhase::Prepared);

    py::class_<PyEventContext>(m, "EventContext")
        .def_readonly("game", &PyEventContext::game)
        .def_readonly("player", &PyEventContext::player)
        .def_readonly("subject", &PyEventContext::subject)
        .def_readonly("index", &PyEventContext::index)
        .def_readonly("amount", &PyEventContext::amount);
    py::class_<EventNotice>(m, "EventNotice")
        .def_readonly("id", &EventNotice::id)
        .def_readonly("subject", &EventNotice::subject)
        .def_property_readonly("index", [](const EventNotice& self) -> std::optional<std::size_t> {
            if (self.index == kNoPartyIndex) return std::nullopt;
            return self.index;
        })
        .def_readonly("amount", &EventNotice::amount);
    py::class_<PyDescriptiveContext>(m, "DescriptiveContext")
        .def_readonly("game", &PyDescriptiveContext::game)
        .def_readonly("player", &PyDescriptiveContext::player)
        .def_readonly("events", &PyDescriptiveContext::events);

    py::class_<BattleSetupSpec>(m, "BattleSetup")
        .def_static("against_trainer", [](py::object player, py::object npc, std::optional<int> active,
                                          std::string weather, std::string terrain) {
            player.cast<Player&>();
            npc.cast<Npc&>();
            return BattleSetupSpec{std::move(player), std::move(npc), {}, active, std::move(weather), std::move(terrain)};
        }, py::arg("player"), py::arg("npc"), py::kw_only(), py::arg("active_per_side") = py::none(),
           py::arg("weather") = "", py::arg("terrain") = "")
        .def_static("against_wild", [](py::object player, const py::object& wild, std::optional<int> active,
                                       std::string weather, std::string terrain) {
            player.cast<Player&>();
            std::vector<PokemonRef> list;
            if (py::isinstance<PokemonRef>(wild)) list.push_back(wild.cast<PokemonRef>());
            else list = wild.cast<std::vector<PokemonRef>>();
            return BattleSetupSpec{std::move(player), py::none(), std::move(list), active, std::move(weather),
                                   std::move(terrain)};
        }, py::arg("player"), py::arg("wild"), py::kw_only(), py::arg("active_per_side") = py::none(),
           py::arg("weather") = "", py::arg("terrain") = "");
}

void bindCreation(py::module_& m) {
    py::class_<IRandom>(m, "Random")
        .def("next_int", &IRandom::nextInt, py::arg("min_inclusive"), py::arg("max_inclusive"))
        .def("chance", &IRandom::chance, py::arg("percent"))
        .def("next_double", &IRandom::nextDouble);

    py::class_<ILocalizationService>(m, "LocalizationService")
        .def_property("language", &ILocalizationService::language,
                      [](ILocalizationService& self, const std::string& language) { self.setLanguage(language); })
        .def_property_readonly("default_language", &ILocalizationService::defaultLanguage)
        .def("languages", &ILocalizationService::languages)
        .def("language_name", [](const ILocalizationService& self, const std::string& language) {
            return self.languageName(language);
        }, py::arg("language"))
        .def("has", [](const ILocalizationService& self, const std::string& key) { return self.has(key); }, py::arg("key"))
        .def("text", [](const ILocalizationService& self, const std::string& key, const py::kwargs& kwargs) {
            TextParams params;
            for (const auto& [name, value] : kwargs)
                params.emplace_back(py::str(name).cast<std::string>(), py::str(value).cast<std::string>());
            return self.text(key, params);
        });

    m.def("describe_battle_event", &describeBattleEvent);

    py::class_<IPokemonFactory>(m, "PokemonFactory")
        .def("create", [](const py::object& self, const PokemonSpec& spec) {
            return PokemonRef::owned(self.cast<const IPokemonFactory&>().create(spec), self);
        }, py::arg("spec"))
        .def("create", [](const py::object& self, std::string species, int level) {
            return PokemonRef::owned(self.cast<const IPokemonFactory&>().create(std::move(species), level), self);
        }, py::arg("species"), py::arg("level"))
        .def("restore", [](const py::object& self, const PokemonState& state) {
            return PokemonRef::owned(self.cast<const IPokemonFactory&>().restore(state), self);
        }, py::arg("state"));

    py::class_<IItemService>(m, "ItemService")
        .def("can_use", [](const IItemService& self, const ItemData& item, const PokemonRef& target,
                           const std::optional<ItemUseContext>& context) {
                 return self.canUse(item, target.get(), context.value_or(ItemUseContext{}));
             },
             py::arg("item"), py::arg("target"), py::arg("context") = py::none())
        .def("use", [](const IItemService& self, const ItemData& item, PokemonRef& target,
                       const std::optional<ItemUseContext>& context) {
                 return self.use(item, target.get(), context.value_or(ItemUseContext{}));
             },
             py::arg("item"), py::arg("target"), py::arg("context") = py::none())
        .def("use_from_bag", [](const IItemService& self, Bag& bag, const std::string& item, PokemonRef& target,
                                const std::optional<ItemUseContext>& context) {
            return self.useFromBag(bag, item, target.get(), context.value_or(ItemUseContext{}));
        }, py::arg("bag"), py::arg("item_id"), py::arg("target"), py::arg("context") = py::none())
        .def("use_on_party", [](const IItemService& self, Player& player, const std::string& item, std::size_t index,
                                const std::optional<ItemUseContext>& context) {
            return self.useOnParty(player, item, index, context.value_or(ItemUseContext{}));
        }, py::arg("player"), py::arg("item_id"), py::arg("party_index"), py::arg("context") = py::none());

    py::class_<ITrainerFactory>(m, "TrainerFactory")
        .def("create_player", [](const ITrainerFactory& self, std::string id, std::string name) {
            return self.createPlayer(std::move(id), std::move(name));
        }, py::arg("id"), py::arg("name"), py::keep_alive<0, 1>())
        .def("create_npc", [](const ITrainerFactory& self, const std::string& id) { return self.createNpc(id); }, py::arg("id"),
             py::keep_alive<0, 1>());
}

void bindBattleServices(py::module_& m) {
    py::class_<IBattleAIRegistry>(m, "BattleAIRegistry")
        .def("add", [](IBattleAIRegistry& self, std::string id, py::function factory) {
            self.add(std::move(id), makeAiFactory(std::move(factory)));
        }, py::arg("id"), py::arg("factory"))
        .def("has", [](const IBattleAIRegistry& self, const std::string& id) { return self.has(id); }, py::arg("id"))
        .def("ids", &IBattleAIRegistry::ids)
        .def("create", [](const IBattleAIRegistry& self, const std::string& id) { return nativeAi(self.create(id)); }, py::arg("id"),
             py::keep_alive<0, 1>())
        .def("create_controller", [](const IBattleAIRegistry& self, const std::string& id) {
            return nativeController(self.create(id));
        }, py::arg("id"), py::keep_alive<0, 1>());

    py::class_<IBattleEngine>(m, "BattleEngine")
        .def("run", [](const py::object& self, const BattleSetupSpec& setup, const py::object& controller,
                       const py::object& observer) {
            const IBattleEngine& engine = self.cast<const IBattleEngine&>();
            BattleSetup built = setup.build();
            return runWithController(controller, observer, self,
                                     [&](IBattleController& pilot, IBattleObserver& sink) {
                                         return engine.run(std::move(built), pilot, sink);
                                     });
        }, py::arg("setup"), py::arg("controller"), py::arg("observer") = py::none());

    py::class_<ITrainerEncounterService>(m, "TrainerEncounterService")
        .def("is_active", &ITrainerEncounterService::isActive, py::arg("player"), py::arg("placement"))
        .def("defeated", [](const ITrainerEncounterService& self, const Player& player, const std::string& id) {
            return self.defeated(player, id);
        }, py::arg("player"), py::arg("id"))
        .def("spotter", &ITrainerEncounterService::spotter, py::arg("player"))
        .def("can_challenge", [](const ITrainerEncounterService& self, const Player& player, const std::string& id) {
            return self.canChallenge(player, id);
        }, py::arg("player"), py::arg("id"))
        .def("challenge", [](const py::object& self, Player& player, const std::string& id,
                             const py::object& controller, const py::object& observer) {
            const ITrainerEncounterService& service = self.cast<const ITrainerEncounterService&>();
            return runWithController(controller, observer, self,
                                     [&](IBattleController& pilot, IBattleObserver& sink) {
                                         return service.challenge(player, id, pilot, sink);
                                     });
        }, py::arg("player"), py::arg("trainer_id"), py::arg("controller"), py::arg("observer") = py::none());
}

void bindWorld(py::module_& m) {
    const auto ref = py::return_value_policy::reference_internal;

    py::class_<IWorldService>(m, "WorldService")
        .def("current_map", &IWorldService::currentMap, py::arg("player"), ref)
        .def("current_building", [](const py::object& self, const Player& player) {
            return optionalRef(self.cast<const IWorldService&>().currentBuilding(player), self);
        }, py::arg("player"))
        .def("tile_at", &IWorldService::tileAt, py::arg("player"), py::arg("position"), ref)
        .def("check", [](const IWorldService& self, const Player& player, std::optional<Direction> direction) {
            return self.check(player, direction.value_or(player.facing()));
        }, py::arg("player"), py::arg("direction") = py::none())
        .def("move", &IWorldService::move, py::arg("player"), py::arg("direction"))
        .def("can_destroy", [](const IWorldService& self, const Player& player, std::optional<Direction> direction) {
            return self.canDestroy(player, direction.value_or(player.facing()));
        }, py::arg("player"), py::arg("direction") = py::none())
        .def("destroy", [](const IWorldService& self, Player& player, std::optional<Direction> direction) {
            self.destroy(player, direction.value_or(player.facing()));
        }, py::arg("player"), py::arg("direction") = py::none())
        .def("fly_destinations", &IWorldService::flyDestinations, py::arg("player"))
        .def("can_fly", &IWorldService::canFly, py::arg("player"))
        .def("fly_to", [](const IWorldService& self, Player& player, const std::string& map) {
            self.flyTo(player, map);
        }, py::arg("player"), py::arg("map"))
        .def("location_exists", &IWorldService::locationExists, py::arg("player"))
        .def("move_to_start", &IWorldService::moveToStart, py::arg("player"))
        .def("can_enter", &IWorldService::canEnter, py::arg("player"))
        .def("enter", &IWorldService::enter, py::arg("player"))
        .def("can_leave", &IWorldService::canLeave, py::arg("player"))
        .def("leave", &IWorldService::leave, py::arg("player"));

    py::class_<ITimeOfDayService>(m, "TimeOfDayService")
        .def("periods", &ITimeOfDayService::periods, ref)
        .def("period_at", &ITimeOfDayService::periodAt, py::arg("hour"), ref)
        .def("matches", &ITimeOfDayService::matches, py::arg("period_ids"), py::arg("hour"));

    py::class_<IClockService>(m, "ClockService")
        .def("day", &IClockService::day, py::arg("state"))
        .def("hour", &IClockService::hour, py::arg("state"))
        .def("minute", &IClockService::minute, py::arg("state"))
        .def("period", &IClockService::period, py::arg("state"), ref)
        .def("advance", &IClockService::advance, py::arg("state"), py::arg("real_seconds"))
        .def("skip_minutes", &IClockService::skipMinutes, py::arg("state"), py::arg("game_minutes"))
        .def("set_time", &IClockService::setTime, py::arg("state"), py::arg("hour"), py::arg("minute") = 0);

    py::class_<IEncounterService>(m, "EncounterService")
        .def("table", [](const IEncounterService& self, const std::string& map, const std::string& kind, int hour) {
            return self.table(map, kind, hour);
        }, py::arg("map"), py::arg("kind"), py::arg("hour"))
        .def("roll", [](const py::object& self, const std::string& map, const std::string& kind, int hour) {
            return wrap(self.cast<const IEncounterService&>().roll(map, kind, hour), self);
        }, py::arg("map"), py::arg("kind"), py::arg("hour"))
        .def("on_step", [](const py::object& self, Player& player, int hour) {
            return wrap(self.cast<const IEncounterService&>().onStep(player, hour), self);
        }, py::arg("player"), py::arg("hour"))
        .def("on_step", [](const py::object& self, GameState& state) {
            return wrap(self.cast<const IEncounterService&>().onStep(state), self);
        }, py::arg("state"))
        .def("can_fish", [](const IEncounterService& self, const Player& player, const std::string& rod) {
            return self.canFish(player, rod);
        }, py::arg("player"), py::arg("rod"))
        .def("fish", [](const py::object& self, Player& player, const std::string& rod, int hour) {
            return wrap(self.cast<const IEncounterService&>().fish(player, rod, hour), self);
        }, py::arg("player"), py::arg("rod"), py::arg("hour"))
        .def("fish", [](const py::object& self, GameState& state, const std::string& rod) {
            return wrap(self.cast<const IEncounterService&>().fish(state, rod), self);
        }, py::arg("state"), py::arg("rod"))
        .def("use_repel", [](const IEncounterService& self, Player& player, const std::string& item) {
            return self.useRepel(player, item);
        }, py::arg("player"), py::arg("item"));
}

void bindStory(py::module_& m) {
    py::class_<IStoryService>(m, "StoryService")
        .def("has", [](const IStoryService& self, const Player& player, const std::string& flag) {
            return self.has(player, flag);
        }, py::arg("player"), py::arg("flag"))
        .def("set", [](const IStoryService& self, Player& player, const std::string& flag) { self.set(player, flag); }, py::arg("player"), py::arg("flag"))
        .def("clear", [](const IStoryService& self, Player& player, const std::string& flag) {
            self.clear(player, flag);
        }, py::arg("player"), py::arg("flag"))
        .def("satisfied", &IStoryService::satisfied, py::arg("player"), py::arg("requirements"))
        .def("defeated_flag", [](const IStoryService& self, const std::string& id) { return self.defeatedFlag(id); }, py::arg("id"));

    py::class_<StandardEvent>(m, "StandardEvent")
        .def(py::init<const std::string&>(), py::arg("id"))
        .def("id", &StandardEvent::id)
        .def("run", &StandardEvent::run, py::arg("context"));

    py::class_<IEventService>(m, "EventService")
        .def("add", [](IEventService& self, py::object event) {
            self.add(std::make_unique<PyGameEvent>(std::move(event)));
        }, py::arg("event"))
        .def("replace", [](IEventService& self, py::object event) {
            self.replace(std::make_unique<PyGameEvent>(std::move(event)));
        }, py::arg("event"))
        .def("add_observer", [](IEventService& self, py::function callback) {
            auto held = std::make_shared<GilGuarded>(std::move(callback));
            return self.addObserver([held](const EventNotice& notice, const Player& player) {
                py::gil_scoped_acquire gil;
                held->get()(py::cast(notice), py::cast(player, py::return_value_policy::reference));
            });
        }, py::arg("callback"))
        .def("remove_observer", &IEventService::removeObserver, py::arg("handle"))
        .def("has", [](const IEventService& self, const std::string& id) { return self.has(id); }, py::arg("id"))
        .def("missing", &IEventService::missing)
        .def("on_step", &IEventService::onStep, py::arg("player"))
        .def("on_interact", [](const IEventService& self, const Player& player, std::optional<Direction> direction) {
            return self.onInteract(player, direction.value_or(player.facing()));
        }, py::arg("player"), py::arg("direction") = py::none())
        .def("run", [](IEventService& self, Player& player, const std::string& id, std::string subject,
                       std::optional<std::size_t> index, int amount) {
            self.run(player, id, EventPayload{std::move(subject), index.value_or(kNoPartyIndex), amount});
        }, py::arg("player"), py::arg("event_id"), py::arg("subject") = "", py::arg("index") = py::none(),
           py::arg("amount") = 0)
        .def("text_key", [](const IEventService& self, const std::string& id) { return self.textKey(id); }, py::arg("id"))
        .def("has_run", [](const IEventService& self, const Player& player, const std::string& id) {
            return self.hasRun(player, id);
        }, py::arg("player"), py::arg("id"));

    py::class_<IDescriptiveEventService>(m, "DescriptiveEventService")
        .def("add", [](IDescriptiveEventService& self, py::object event) {
            self.add(std::make_unique<PyDescriptiveEvent>(std::move(event)));
        }, py::arg("event"))
        .def("has", [](const IDescriptiveEventService& self, const std::string& id) { return self.has(id); }, py::arg("id"))
        .def("start", [](IDescriptiveEventService& self, Player& player, const std::string& id) {
            self.start(player, id);
        }, py::arg("player"), py::arg("id"))
        .def("execute", &IDescriptiveEventService::execute, py::arg("player"))
        .def("cancel", &IDescriptiveEventService::cancel)
        .def("then", [](IDescriptiveEventService& self, const std::string& id) { self.then(id); }, py::arg("id"))
        .def("has_next", &IDescriptiveEventService::hasNext)
        .def("start_next", &IDescriptiveEventService::startNext, py::arg("player"))
        .def_property_readonly("phase", &IDescriptiveEventService::phase)
        .def_property_readonly("active", &IDescriptiveEventService::active)
        .def_property_readonly("frozen", &IDescriptiveEventService::frozen)
        .def("has_run", [](const IDescriptiveEventService& self, const Player& player, const std::string& id) {
            return self.hasRun(player, id);
        }, py::arg("player"), py::arg("id"));

    py::class_<IInteractionService>(m, "InteractionService")
        .def("interact", [](const IInteractionService& self, Player& player, std::optional<Direction> direction) {
            return self.interact(player, direction.value_or(player.facing()));
        }, py::arg("player"), py::arg("direction") = py::none());

    py::class_<IQuestService>(m, "QuestService")
        .def("status", [](const IQuestService& self, const Player& player, const std::string& id) {
            return self.status(player, id);
        }, py::arg("player"), py::arg("id"))
        .def("objectives", [](const IQuestService& self, const Player& player, const std::string& id) {
            return self.objectives(player, id);
        }, py::arg("player"), py::arg("id"))
        .def("start", [](const IQuestService& self, Player& player, const std::string& id) { self.start(player, id); }, py::arg("player"), py::arg("id"))
        .def("complete", [](const IQuestService& self, Player& player, const std::string& id) {
            return self.complete(player, id);
        }, py::arg("player"), py::arg("id"))
        .def("mark_started", [](const IQuestService& self, Player& player, const std::string& id) {
            self.markStarted(player, id);
        }, py::arg("player"), py::arg("id"))
        .def("grant_rewards", [](const IQuestService& self, Player& player, const std::string& id) {
            self.grantRewards(player, id);
        }, py::arg("player"), py::arg("id"))
        .def("advance", &IQuestService::advance, py::arg("player"))
        .def("available", &IQuestService::available, py::arg("player"))
        .def("active", &IQuestService::active, py::arg("player"))
        .def("completed", &IQuestService::completed, py::arg("player"));
}

void bindEconomy(py::module_& m) {
    py::class_<IShopService>(m, "ShopService")
        .def("shop_here", [](const py::object& self, const Player& player) {
            return optionalRef(self.cast<const IShopService&>().shopHere(player), self);
        }, py::arg("player"))
        .def("sell_price", [](const IShopService& self, const std::string& item) { return self.sellPrice(item); }, py::arg("item"))
        .def("can_buy", [](const IShopService& self, const Player& player, const std::string& item, int quantity) {
            return self.canBuy(player, item, quantity);
        }, py::arg("player"), py::arg("item"), py::arg("quantity"))
        .def("buy", [](const IShopService& self, Player& player, const std::string& item, int quantity) {
            return self.buy(player, item, quantity);
        }, py::arg("player"), py::arg("item"), py::arg("quantity"))
        .def("can_sell", [](const IShopService& self, const Player& player, const std::string& item, int quantity) {
            return self.canSell(player, item, quantity);
        }, py::arg("player"), py::arg("item"), py::arg("quantity"))
        .def("sell", [](const IShopService& self, Player& player, const std::string& item, int quantity) {
            return self.sell(player, item, quantity);
        }, py::arg("player"), py::arg("item"), py::arg("quantity"))
        .def("settle_purchase", [](const IShopService& self, Player& player, const std::string& item, int quantity) {
            self.settlePurchase(player, item, quantity);
        }, py::arg("player"), py::arg("item"), py::arg("quantity"))
        .def("settle_sale", [](const IShopService& self, Player& player, const std::string& item, int quantity) {
            self.settleSale(player, item, quantity);
        }, py::arg("player"), py::arg("item"), py::arg("quantity"));

    py::enum_<ItemDestination>(m, "ItemDestination")
        .value("BAG", ItemDestination::Bag)
        .value("PC", ItemDestination::Pc)
        .value("NONE", ItemDestination::None);
    py::class_<PcSlotView>(m, "PcSlotView")
        .def_readonly("slot", &PcSlotView::slot)
        .def_readonly("species_id", &PcSlotView::speciesId)
        .def_readonly("nickname", &PcSlotView::nickname)
        .def_readonly("level", &PcSlotView::level);

    py::class_<ICenterService>(m, "CenterService")
        .def("can_heal", &ICenterService::canHeal, py::arg("player"))
        .def("heal", &ICenterService::heal, py::arg("player"))
        .def("can_use_pc", &ICenterService::canUsePc, py::arg("player"))
        .def("open_pc", &ICenterService::openPc, py::arg("player"))
        .def("deposit", &ICenterService::deposit, py::arg("player"), py::arg("party_index"))
        .def("withdraw", &ICenterService::withdraw, py::arg("player"), py::arg("box"), py::arg("slot"))
        .def("restore", &ICenterService::restore, py::arg("player"))
        .def("store", &ICenterService::store, py::arg("player"), py::arg("party_index"))
        .def("fetch", &ICenterService::fetch, py::arg("player"), py::arg("box"), py::arg("slot"))
        .def("current_box", &ICenterService::currentBox, py::arg("player"))
        .def("select_box", &ICenterService::selectBox, py::arg("player"), py::arg("box"))
        .def("box_contents", &ICenterService::boxContents, py::arg("player"), py::arg("box"))
        .def("open_storage", &ICenterService::openStorage, py::arg("player"))
        .def("receive_item", [](const ICenterService& self, Player& player, const std::string& item, int quantity) {
            return self.receiveItem(player, item, quantity);
        }, py::arg("player"), py::arg("item_id"), py::arg("quantity") = 1);

    py::class_<IDefeatService>(m, "DefeatService")
        .def("handle_defeat", &IDefeatService::handleDefeat, py::arg("player"))
        .def("resolve", &IDefeatService::resolve, py::arg("player"), py::arg("outcome"));

    py::class_<IPokemonTradeService>(m, "PokemonTradeService")
        .def("can_trade", &IPokemonTradeService::canTrade, py::arg("first"), py::arg("first_index"), py::arg("second"), py::arg("second_index"))
        .def("trade", &IPokemonTradeService::trade, py::arg("first"), py::arg("first_index"), py::arg("second"), py::arg("second_index"));

    py::class_<IBreedingService>(m, "BreedingService")
        .def("compatible", [](const IBreedingService& self, const PokemonRef& a, const PokemonRef& b) {
            return self.compatible(a.get(), b.get());
        }, py::arg("a"), py::arg("b"))
        .def("egg_chance_percent", [](const IBreedingService& self, const PokemonRef& a, const PokemonRef& b) {
            return self.eggChancePercent(a.get(), b.get());
        }, py::arg("a"), py::arg("b"))
        .def("make_egg", [](const py::object& self, const Player& player, const PokemonRef& a, const PokemonRef& b) {
            return PokemonRef::owned(self.cast<const IBreedingService&>().makeEgg(player, a.get(), b.get()), self);
        }, py::arg("player"), py::arg("a"), py::arg("b"))
        .def("deposit", &IBreedingService::deposit, py::arg("player"), py::arg("party_index"))
        .def("withdraw", &IBreedingService::withdraw, py::arg("player"), py::arg("slot"))
        .def("step", &IBreedingService::step, py::arg("player"), py::arg("steps"))
        .def("has_egg", &IBreedingService::hasEgg, py::arg("player"))
        .def("collect_egg", &IBreedingService::collectEgg, py::arg("player"))
        .def("step_eggs", &IBreedingService::stepEggs, py::arg("player"), py::arg("steps"));
}

void bindSaving(py::module_& m) {
    py::class_<ISaveService>(m, "SaveService")
        .def("serialize", [](const ISaveService& self, const Player& player) { return self.serialize(player); }, py::arg("player"))
        .def("serialize", [](const ISaveService& self, const GameState& state) { return self.serialize(state); }, py::arg("state"))
        .def("deserialize", [](const ISaveService& self, const std::string& text) { return self.deserialize(text); }, py::arg("text"),
             py::keep_alive<0, 1>())
        .def("deserialize_state", [](const ISaveService& self, const std::string& text) {
            return self.deserializeState(text);
        }, py::arg("text"), py::keep_alive<0, 1>())
        .def("save", [](const ISaveService& self, const Player& player, const std::filesystem::path& file) {
            self.save(player, file);
        }, py::arg("player"), py::arg("file"))
        .def("save", [](const ISaveService& self, const GameState& state, const std::filesystem::path& file) {
            self.save(state, file);
        }, py::arg("state"), py::arg("file"))
        .def("save_game", &ISaveService::saveGame, py::arg("state"), py::arg("file"))
        .def("load", &ISaveService::load, py::arg("file"), py::keep_alive<0, 1>())
        .def("load_state", &ISaveService::loadState, py::arg("file"), py::keep_alive<0, 1>())
        .def("describe", &ISaveService::describe, py::arg("file"));

    py::class_<ISaveSlotService>(m, "SaveSlotService")
        .def_property_readonly("directory", [](const ISaveSlotService& self) { return self.directory(); })
        .def("path", [](const ISaveSlotService& self, const std::string& slot) { return self.path(slot); }, py::arg("slot"))
        .def("exists", [](const ISaveSlotService& self, const std::string& slot) { return self.exists(slot); }, py::arg("slot"))
        .def("list", &ISaveSlotService::list)
        .def("save", [](const ISaveSlotService& self, const std::string& slot, const GameState& state) {
            self.save(slot, state);
        }, py::arg("slot"), py::arg("state"))
        .def("load", [](const ISaveSlotService& self, const std::string& slot) { return self.load(slot); }, py::arg("slot"),
             py::keep_alive<0, 1>())
        .def("remove", [](const ISaveSlotService& self, const std::string& slot) { return self.remove(slot); }, py::arg("slot"));
}

void bindContext(py::module_& m) {
    py::class_<IGameContext> game(m, "GameContext");

    const auto service = [&game](const char* name, auto method) {
        game.def_property_readonly(name, py::cpp_function(method, py::return_value_policy::reference_internal));
    };
    service("data", &IGameContext::data);
    service("localization", &IGameContext::localization);
    service("random", &IGameContext::random);
    service("pokemon_factory", &IGameContext::pokemonFactory);
    service("item_service", &IGameContext::itemService);
    service("trainer_factory", &IGameContext::trainerFactory);
    service("battle_ais", &IGameContext::battleAis);
    service("battle_engine", &IGameContext::battleEngine);
    service("time_of_day", &IGameContext::timeOfDay);
    service("clock", &IGameContext::clock);
    service("defeat", &IGameContext::defeat);
    service("pokemon_trade", &IGameContext::pokemonTrade);
    service("breeding", &IGameContext::breeding);
    service("world", &IGameContext::world);
    service("encounters", &IGameContext::encounters);
    service("story", &IGameContext::story);
    service("events", &IGameContext::events);
    service("descriptive_events", &IGameContext::descriptiveEvents);
    service("interactions", &IGameContext::interactions);
    service("quests", &IGameContext::quests);
    service("shops", &IGameContext::shops);
    service("center", &IGameContext::center);
    service("trainer_encounters", &IGameContext::trainerEncounters);
    service("save_service", &IGameContext::saveService);
    service("battle_sessions", &IGameContext::battleSessions);
    service("evolutions", &IGameContext::evolutions);
    service("gifts", &IGameContext::gifts);
    service("friendship", &IGameContext::friendship);
    service("pokedex", &IGameContext::pokedex);
    service("obedience", &IGameContext::obedience);
    service("status_effects", &IGameContext::statusEffects);
    service("exploration", &IGameContext::exploration);

    game.def("new_game", &IGameContext::newGame, py::arg("id"), py::arg("name"), py::keep_alive<0, 1>())
        .def("save_slots", &IGameContext::saveSlots, py::arg("directory"), py::keep_alive<0, 1>());

    m.def("create_game_context", [](std::optional<std::filesystem::path> directory, std::string language,
                                    std::optional<std::uint64_t> seed) {
        return createGameContext(GameOptions{std::move(directory), std::move(language), seed});
    }, py::kw_only(), py::arg("data_override_directory") = py::none(), py::arg("language") = "en",
       py::arg("random_seed") = py::none());
}

}

void bindServices(py::module_& m) {
    bindValues(m);
    bindCreation(m);
    bindBattleServices(m);
    bindWorld(m);
    bindStory(m);
    bindEconomy(m);
    bindSaving(m);
    bindFlow(m);
    bindContext(m);
}

}
