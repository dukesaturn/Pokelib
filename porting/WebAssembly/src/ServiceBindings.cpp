#include "Bindings.hpp"

namespace pokejs {
namespace {

namespace em = emscripten;

using Data = Service<IDataRepository>;
using MapRef = Service<const MapData>;

std::shared_ptr<PlayerHandle> newPlayer(const Game& game, Player player) {
    return std::make_shared<PlayerHandle>(game, std::make_shared<Player>(std::move(player)));
}

std::shared_ptr<Ref<GameState>> newState(const Game& game, GameState state) {
    return std::make_shared<Ref<GameState>>(Ref<GameState>{game, std::make_shared<GameState>(std::move(state))});
}

std::shared_ptr<MapRef> mapRef(const Game& game, const MapData& map) {
    return std::make_shared<MapRef>(MapRef{game, std::cref(map)});
}

template <typename T, auto Method>
std::shared_ptr<Service<T>> service(const GameHandle& self) {
    return std::make_shared<Service<T>>(Service<T>{self.game, std::ref(std::invoke(Method, *self.game))});
}

template <typename T>
auto serviceClass(const char* name) {
    return handleClass<Service<T>>(name);
}

Direction directionOr(const val& value, const PlayerHandle& player) {
    return isMissing(value) ? player.get().facing() : directionFrom(value);
}

std::vector<Pokemon> wildList(const val& wild) {
    std::vector<Pokemon> out;
    if (!val::global("Array").call<bool>("isArray", wild)) {
        out.push_back(wild.as<std::shared_ptr<PokemonHandle>>()->get());
        return out;
    }
    const auto length = wild["length"].as<unsigned>();
    for (unsigned i = 0; i < length; ++i) out.push_back(wild[i].as<std::shared_ptr<PokemonHandle>>()->get());
    return out;
}

BattleSetup setupFrom(const val& value) {
    requireKnownFields(value, {"player", "npc", "wild", "activePerSide", "weather", "terrain"});
    const auto player = value["player"].as<std::shared_ptr<PlayerHandle>>();
    const val npc = value["npc"];
    if (isMissing(npc) == isMissing(value["wild"]))
        throw std::invalid_argument("a battle setup needs exactly one of npc and wild");
    BattleSetup setup = isMissing(npc)
        ? BattleSetup::againstWild(player->get(), wildList(value["wild"]))
        : BattleSetup::againstTrainer(player->get(), npc.as<std::shared_ptr<NpcHandle>>()->get());
    if (!isMissing(value["activePerSide"]))
        setup = std::move(setup).withActivePerSide(value["activePerSide"].as<int>());
    if (const std::string weather = stringFrom(value["weather"]); !weather.empty())
        setup = std::move(setup).withWeather(weather);
    if (const std::string terrain = stringFrom(value["terrain"]); !terrain.empty())
        setup = std::move(setup).withTerrain(terrain);
    return setup;
}

class JsGameEvent final : public IGameEvent {
public:
    JsGameEvent(std::string id, val notify) : id_(std::move(id)), notify_(std::move(notify)) {}
    std::string id() const override { return id_; }
    void run(EventContext&) override { notify_(std::string("run")); }

private:
    std::string id_;
    val notify_;
};

class JsDescriptiveEvent final : public IDescriptiveEvent {
public:
    JsDescriptiveEvent(std::string id, val notify) : id_(std::move(id)), notify_(std::move(notify)) {}
    std::string id() const override { return id_; }
    void prepare(DescriptiveContext&) override { notify_(std::string("prepare")); }
    void run(DescriptiveContext&) override { notify_(std::string("run")); }
    void finish(DescriptiveContext&) override { notify_(std::string("finish")); }

private:
    std::string id_;
    val notify_;
};

struct SlotsHandle {
    Game game;
    std::shared_ptr<ISaveSlotService> slots;
};

void bindData() {
    handleClass<TypeChart>("TypeChart")
        .property("size", +[](const TypeChart& s) { return static_cast<unsigned>(s.size()); })
        .property("ids", +[](const TypeChart& s) { return toJs(s.ids()); })
        .function("id", +[](const TypeChart& s, unsigned i) { return std::string(s.id(i)); })
        .function("indexOf", +[](const TypeChart& s, std::string id) { return toJs(s.indexOf(id)); })
        .function("effectiveness", +[](const TypeChart& s, std::string attacker, std::string defender) {
            return s.effectiveness(std::string_view(attacker), std::string_view(defender));
        });

    handleClass<GrowthRate>("GrowthRate")
        .property("id", +[](const GrowthRate& s) { return std::string(s.id()); })
        .property("maxLevel", &GrowthRate::maxLevel)
        .function("expForLevel", &GrowthRate::expForLevel)
        .function("levelForExp", +[](const GrowthRate& s, int exp) { return s.levelForExp(exp); });

    auto map = handleClass<MapRef>("Map");
    map.property("id", +[](const MapRef& s) { return toJs(s.get().id); })
        .property("nameKey", +[](const MapRef& s) { return toJs(s.get().nameKey); })
        .property("width", +[](const MapRef& s) { return toJs(s.get().width); })
        .property("height", +[](const MapRef& s) { return toJs(s.get().height); })
        .property("tiles", +[](const MapRef& s) { return toJs(s.get().tiles); })
        .property("buildings", +[](const MapRef& s) { return toJs(s.get().buildings); })
        .property("exits", +[](const MapRef& s) { return toJs(s.get().exits); })
        .property("trainers", +[](const MapRef& s) { return toJs(s.get().trainers); })
        .property("events", +[](const MapRef& s) { return toJs(s.get().events); })
        .property("talkers", +[](const MapRef& s) { return toJs(s.get().talkers); })
        .property("pickups", +[](const MapRef& s) { return toJs(s.get().pickups); })
        .function("inBounds", +[](const MapRef& s, val at) { return s.get().inBounds(positionFrom(at)); })
        .function("tileIdAt", +[](const MapRef& s, val at) { return std::string(s.get().tileIdAt(positionFrom(at))); })
        .function("findTrainer", +[](const MapRef& s, std::string id) { return optionalValue(s.get().findTrainer(id)); });
    map.function("buildingCovering", +[](const MapRef& s, val at) { return optionalValue(s.get().buildingCovering(positionFrom(at))); });
    map.function("buildingWithDoorAt", +[](const MapRef& s, val at) { return optionalValue(s.get().buildingWithDoorAt(positionFrom(at))); });
    map.function("exitAt", +[](const MapRef& s, val at) { return optionalValue(s.get().exitAt(positionFrom(at))); });
    map.function("trainerAt", +[](const MapRef& s, val at) { return optionalValue(s.get().trainerAt(positionFrom(at))); });
    map.function("eventAt", +[](const MapRef& s, val at) { return optionalValue(s.get().eventAt(positionFrom(at))); });
    map.function("talkerAt", +[](const MapRef& s, val at) { return optionalValue(s.get().talkerAt(positionFrom(at))); });
    map.function("pickupAt", +[](const MapRef& s, val at) { return optionalValue(s.get().pickupAt(positionFrom(at))); });

    serviceClass<IDataRepository>("DataRepository")
        .function("types", +[](const Data& s) { return std::make_shared<TypeChart>(s.get().types()); })
        .function("growthRate", +[](const Data& s, std::string id) {
            return std::make_shared<GrowthRate>(s.get().growthRate(id));
        })
        .function("findGrowthRate", +[](const Data& s, std::string id) -> std::shared_ptr<GrowthRate> {
            const auto found = s.get().findGrowthRate(id);
            if (!found) return nullptr;
            return std::make_shared<GrowthRate>(found->get());
        })
        .function("growthRates", +[](const Data& s) {
            val out = val::array();
            for (const auto& entry : s.get().growthRates()) {
                if constexpr (requires { entry.second; })
                    out.call<void>("push", val(std::make_shared<GrowthRate>(entry.second)));
                else
                    out.call<void>("push", val(std::make_shared<GrowthRate>(entry)));
            }
            return out;
        })
        .function("map", +[](const Data& s, std::string id) { return mapRef(s.game, s.get().map(id)); })
        .function("findMap", +[](const Data& s, std::string id) -> std::shared_ptr<MapRef> {
            const auto found = s.get().findMap(id);
            if (!found) return nullptr;
            return mapRef(s.game, found->get());
        })
        .function("allMaps", +[](const Data& s) {
            val out = val::array();
            for (const auto& entry : s.get().allMaps()) {
                if constexpr (requires { entry.second; }) out.call<void>("push", val(mapRef(s.game, entry.second)));
                else out.call<void>("push", val(mapRef(s.game, entry)));
            }
            return out;
        })
        .function("natures", +[](const Data& s) { return toJs(s.get().natures()); })
        .function("findNature", +[](const Data& s, std::string id) { return optionalValue(s.get().findNature(id)); })
        .function("nature", +[](const Data& s, std::string id) { return toJs(s.get().nature(id)); })
        .function("allMoves", +[](const Data& s) { return toJs(s.get().allMoves()); })
        .function("findMove", +[](const Data& s, std::string id) { return optionalValue(s.get().findMove(id)); })
        .function("move", +[](const Data& s, std::string id) { return toJs(s.get().move(id)); })
        .function("allAbilities", +[](const Data& s) { return toJs(s.get().allAbilities()); })
        .function("findAbility", +[](const Data& s, std::string id) { return optionalValue(s.get().findAbility(id)); })
        .function("ability", +[](const Data& s, std::string id) { return toJs(s.get().ability(id)); })
        .function("allItems", +[](const Data& s) { return toJs(s.get().allItems()); })
        .function("findItem", +[](const Data& s, std::string id) { return optionalValue(s.get().findItem(id)); })
        .function("item", +[](const Data& s, std::string id) { return toJs(s.get().item(id)); })
        .function("allSpecies", +[](const Data& s) { return toJs(s.get().allSpecies()); })
        .function("findSpecies", +[](const Data& s, std::string id) { return optionalValue(s.get().findSpecies(id)); })
        .function("species", +[](const Data& s, std::string id) { return toJs(s.get().species(id)); })
        .function("allTrainers", +[](const Data& s) { return toJs(s.get().allTrainers()); })
        .function("findTrainer", +[](const Data& s, std::string id) { return optionalValue(s.get().findTrainer(id)); })
        .function("trainer", +[](const Data& s, std::string id) { return toJs(s.get().trainer(id)); })
        .function("allBuildings", +[](const Data& s) { return toJs(s.get().allBuildings()); })
        .function("findBuilding", +[](const Data& s, std::string id) { return optionalValue(s.get().findBuilding(id)); })
        .function("building", +[](const Data& s, std::string id) { return toJs(s.get().building(id)); })
        .function("allQuests", +[](const Data& s) { return toJs(s.get().allQuests()); })
        .function("findQuest", +[](const Data& s, std::string id) { return optionalValue(s.get().findQuest(id)); })
        .function("quest", +[](const Data& s, std::string id) { return toJs(s.get().quest(id)); })
        .function("allShops", +[](const Data& s) { return toJs(s.get().allShops()); })
        .function("findShop", +[](const Data& s, std::string id) { return optionalValue(s.get().findShop(id)); })
        .function("shop", +[](const Data& s, std::string id) { return toJs(s.get().shop(id)); })
        .function("findSpeciesByDex", +[](const Data& s, int number) {
            return optionalValue(s.get().findSpeciesByDex(number));
        })
        .function("isKnownFlag", +[](const Data& s, std::string flag) { return s.get().isKnownFlag(flag); })
        .function("worldConfig", +[](const Data& s) { return toJs(s.get().worldConfig()); })
        .function("gameConfig", +[](const Data& s) { return toJs(s.get().gameConfig()); })
        .function("battleConfig", +[](const Data& s) { return toJs(s.get().battleConfig()); });
}

void bindCreation() {
    using Random = Service<IRandom>;
    serviceClass<IRandom>("Random")
        .function("nextInt", +[](const Random& s, int min, int max) { return s.get().nextInt(min, max); })
        .function("chance", +[](const Random& s, int percent) { return s.get().chance(percent); })
        .function("nextDouble", +[](const Random& s) { return s.get().nextDouble(); });

    using Text = Service<ILocalizationService>;
    serviceClass<ILocalizationService>("LocalizationService")
        .property("language", +[](const Text& s) { return std::string(s.get().language()); },
                  +[](Text& s, std::string language) { s.get().setLanguage(language); })
        .property("defaultLanguage", +[](const Text& s) { return std::string(s.get().defaultLanguage()); })
        .function("languages", +[](const Text& s) { return toJs(s.get().languages()); })
        .function("languageName", +[](const Text& s, std::string language) { return s.get().languageName(language); })
        .function("has", +[](const Text& s, std::string key) { return s.get().has(key); })
        .function("text", +[](const Text& s, std::string key, val params) {
            return s.get().text(key, textParamsFrom(params));
        });

    using Factory = Service<IPokemonFactory>;
    serviceClass<IPokemonFactory>("PokemonFactory")
        .function("create", +[](const Factory& s, val speciesOrSpec, val level) {
            if (speciesOrSpec.isString())
                return ownedPokemon(s.game, s.get().create(speciesOrSpec.as<std::string>(), level.as<int>()));
            return ownedPokemon(s.game, s.get().create(pokemonSpecFrom(speciesOrSpec)));
        })
        .function("restore", +[](const Factory& s, val state) {
            return ownedPokemon(s.game, s.get().restore(pokemonStateFrom(state)));
        });

    using Items = Service<IItemService>;
    serviceClass<IItemService>("ItemService")
        .function("canUse", +[](const Items& s, std::string item, const PokemonHandle& target, val context) {
            return s.get().canUse(s.game->data().item(item), target.get(), itemUseContextFrom(context));
        })
        .function("use", +[](const Items& s, std::string item, PokemonHandle& target, val context) {
            return toJs(s.get().use(s.game->data().item(item), target.get(), itemUseContextFrom(context)));
        })
        .function("useFromBag", +[](const Items& s, Ref<Bag>& bag, std::string item, PokemonHandle& target,
                                    val context) {
            return toJs(s.get().useFromBag(bag.get(), item, target.get(), itemUseContextFrom(context)));
        });

    using Trainers = Service<ITrainerFactory>;
    serviceClass<ITrainerFactory>("TrainerFactory")
        .function("createPlayer", +[](const Trainers& s, std::string id, std::string name) {
            return newPlayer(s.game, s.get().createPlayer(std::move(id), std::move(name)));
        })
        .function("createNpc", +[](const Trainers& s, std::string id) {
            return std::make_shared<NpcHandle>(s.game, std::make_shared<Npc>(s.get().createNpc(id)));
        });
}

void bindBattleServices() {
    using Engine = Service<IBattleEngine>;
    serviceClass<IBattleEngine>("BattleEngine")
        .function("run", +[](const Engine& s, val setup, val controller, val observer) {
            const Game game = s.game;
            return runWithController(game, controller, observer, [&](IBattleController& pilot, IBattleObserver& sink) {
                return game->battleEngine().run(setupFrom(setup), pilot, sink);
            });
        }, em::async());

    using Encounters = Service<ITrainerEncounterService>;
    serviceClass<ITrainerEncounterService>("TrainerEncounterService")
        .function("isActive", +[](const Encounters& s, const PlayerHandle& player, std::string trainerId) {
            const auto placement = s.game->world().currentMap(player.get()).findTrainer(trainerId);
            return placement && s.get().isActive(player.get(), placement->get());
        })
        .function("defeated", +[](const Encounters& s, const PlayerHandle& player, std::string id) {
            return s.get().defeated(player.get(), id);
        })
        .function("spotter", +[](const Encounters& s, const PlayerHandle& player) {
            return toJs(s.get().spotter(player.get()));
        })
        .function("canChallenge", +[](const Encounters& s, const PlayerHandle& player, std::string id) {
            return s.get().canChallenge(player.get(), id);
        })
        .function("challenge", +[](const Encounters& s, PlayerHandle& player, std::string id, val controller,
                                   val observer) {
            const Game game = s.game;
            const std::shared_ptr<Player> challenger = player.player;
            return runWithController(game, controller, observer, [&](IBattleController& pilot, IBattleObserver& sink) {
                return game->trainerEncounters().challenge(*challenger, id, pilot, sink);
            });
        }, em::async());
}

void bindWorld() {
    using World = Service<IWorldService>;
    serviceClass<IWorldService>("WorldService")
        .function("currentMap", +[](const World& s, const PlayerHandle& p) {
            return mapRef(s.game, s.get().currentMap(p.get()));
        })
        .function("currentBuilding", +[](const World& s, const PlayerHandle& p) {
            return optionalValue(s.get().currentBuilding(p.get()));
        })
        .function("tileAt", +[](const World& s, const PlayerHandle& p, val at) {
            return toJs(s.get().tileAt(p.get(), positionFrom(at)));
        })
        .function("check", +[](const World& s, const PlayerHandle& p, val direction) {
            return toJs(s.get().check(p.get(), directionOr(direction, p)));
        })
        .function("move", +[](const World& s, PlayerHandle& p, val direction) {
            return toJs(s.get().move(p.get(), directionFrom(direction)));
        })
        .function("canDestroy", +[](const World& s, const PlayerHandle& p, val direction) {
            return s.get().canDestroy(p.get(), directionOr(direction, p));
        })
        .function("destroy", +[](const World& s, PlayerHandle& p, val direction) {
            s.get().destroy(p.get(), directionOr(direction, p));
        })
        .function("flyDestinations", +[](const World& s, const PlayerHandle& p) {
            return toJs(s.get().flyDestinations(p.get()));
        })
        .function("canFly", +[](const World& s, const PlayerHandle& p) { return s.get().canFly(p.get()); })
        .function("flyTo", +[](const World& s, PlayerHandle& p, std::string map) { s.get().flyTo(p.get(), map); })
        .function("canEnter", +[](const World& s, const PlayerHandle& p) { return s.get().canEnter(p.get()); })
        .function("enter", +[](const World& s, PlayerHandle& p) { s.get().enter(p.get()); })
        .function("canLeave", +[](const World& s, const PlayerHandle& p) { return s.get().canLeave(p.get()); })
        .function("leave", +[](const World& s, PlayerHandle& p) { s.get().leave(p.get()); });

    using Times = Service<ITimeOfDayService>;
    serviceClass<ITimeOfDayService>("TimeOfDayService")
        .function("periods", +[](const Times& s) { return toJs(s.get().periods()); })
        .function("periodAt", +[](const Times& s, int hour) { return toJs(s.get().periodAt(hour)); })
        .function("matches", +[](const Times& s, val ids, int hour) {
            return s.get().matches(stringsFrom(ids), hour);
        });

    using Clock = Service<IClockService>;
    using State = Ref<GameState>;
    serviceClass<IClockService>("ClockService")
        .function("day", +[](const Clock& s, const State& g) { return s.get().day(g.get()); })
        .function("hour", +[](const Clock& s, const State& g) { return s.get().hour(g.get()); })
        .function("minute", +[](const Clock& s, const State& g) { return s.get().minute(g.get()); })
        .function("period", +[](const Clock& s, const State& g) { return toJs(s.get().period(g.get())); })
        .function("advance", +[](const Clock& s, State& g, int seconds) { s.get().advance(g.get(), seconds); })
        .function("skipMinutes", +[](const Clock& s, State& g, int minutes) { s.get().skipMinutes(g.get(), minutes); })
        .function("setTime", +[](const Clock& s, State& g, int hour, val minute) {
            s.get().setTime(g.get(), hour, intFrom(minute, 0));
        });

    using Encounters = Service<IEncounterService>;
    serviceClass<IEncounterService>("EncounterService")
        .function("table", +[](const Encounters& s, std::string map, std::string kind, int hour) {
            return toJs(s.get().table(map, kind, hour));
        })
        .function("roll", +[](const Encounters& s, std::string map, std::string kind, int hour) {
            return maybePokemon(s.game, s.get().roll(map, kind, hour));
        })
        .function("onStep", +[](const Encounters& s, State& g) { return maybePokemon(s.game, s.get().onStep(g.get())); })
        .function("onStepAt", +[](const Encounters& s, PlayerHandle& p, int hour) {
            return maybePokemon(s.game, s.get().onStep(p.get(), hour));
        })
        .function("canFish", +[](const Encounters& s, const PlayerHandle& p, std::string rod) {
            return s.get().canFish(p.get(), rod);
        })
        .function("fish", +[](const Encounters& s, State& g, std::string rod) {
            return maybePokemon(s.game, s.get().fish(g.get(), rod));
        })
        .function("fishAt", +[](const Encounters& s, PlayerHandle& p, std::string rod, int hour) {
            return maybePokemon(s.game, s.get().fish(p.get(), rod, hour));
        })
        .function("useRepel", +[](const Encounters& s, PlayerHandle& p, std::string item) {
            return s.get().useRepel(p.get(), item);
        });
}

void bindStory() {
    using Story = Service<IStoryService>;
    serviceClass<IStoryService>("StoryService")
        .function("has", +[](const Story& s, const PlayerHandle& p, std::string flag) {
            return s.get().has(p.get(), flag);
        })
        .function("set", +[](const Story& s, PlayerHandle& p, std::string flag) { s.get().set(p.get(), flag); })
        .function("clear", +[](const Story& s, PlayerHandle& p, std::string flag) { s.get().clear(p.get(), flag); })
        .function("satisfied", +[](const Story& s, const PlayerHandle& p, val requirements) {
            return s.get().satisfied(p.get(), stringsFrom(requirements));
        })
        .function("defeatedFlag", +[](const Story& s, std::string id) { return s.get().defeatedFlag(id); });

    using Events = Service<IEventService>;
    serviceClass<IEventService>("EventService")
        .function("add", +[](Events& s, std::string id, val notify) {
            s.get().add(std::make_unique<JsGameEvent>(std::move(id), notify));
        })
        .function("has", +[](const Events& s, std::string id) { return s.get().has(id); })
        .function("missing", +[](const Events& s) { return toJs(s.get().missing()); })
        .function("onStep", +[](const Events& s, const PlayerHandle& p) { return toJs(s.get().onStep(p.get())); })
        .function("onInteract", +[](const Events& s, const PlayerHandle& p, val direction) {
            return toJs(s.get().onInteract(p.get(), directionOr(direction, p)));
        })
        .function("run", +[](Events& s, PlayerHandle& p, std::string id) { s.get().run(p.get(), id); })
        .function("hasRun", +[](const Events& s, const PlayerHandle& p, std::string id) {
            return s.get().hasRun(p.get(), id);
        });

    using Scenes = Service<IDescriptiveEventService>;
    serviceClass<IDescriptiveEventService>("DescriptiveEventService")
        .function("add", +[](Scenes& s, std::string id, val notify) {
            s.get().add(std::make_unique<JsDescriptiveEvent>(std::move(id), notify));
        })
        .function("has", +[](const Scenes& s, std::string id) { return s.get().has(id); })
        .function("start", +[](Scenes& s, PlayerHandle& p, std::string id) { s.get().start(p.get(), id); })
        .function("execute", +[](Scenes& s, PlayerHandle& p) { s.get().execute(p.get()); })
        .function("cancel", +[](Scenes& s) { s.get().cancel(); })
        .function("then", +[](Scenes& s, std::string id) { s.get().then(id); })
        .function("hasNext", +[](const Scenes& s) { return s.get().hasNext(); })
        .function("startNext", +[](Scenes& s, PlayerHandle& p) { s.get().startNext(p.get()); })
        .property("phase", +[](const Scenes& s) { return toJs(s.get().phase()); })
        .property("active", +[](const Scenes& s) { return toJs(s.get().active()); })
        .property("frozen", +[](const Scenes& s) { return s.get().frozen(); })
        .function("hasRun", +[](const Scenes& s, const PlayerHandle& p, std::string id) {
            return s.get().hasRun(p.get(), id);
        });

    using Interactions = Service<IInteractionService>;
    serviceClass<IInteractionService>("InteractionService")
        .function("interact", +[](const Interactions& s, PlayerHandle& p, val direction) {
            return toJs(s.get().interact(p.get(), directionOr(direction, p)));
        });

    using Quests = Service<IQuestService>;
    serviceClass<IQuestService>("QuestService")
        .function("status", +[](const Quests& s, const PlayerHandle& p, std::string id) {
            return toJs(s.get().status(p.get(), id));
        })
        .function("objectives", +[](const Quests& s, const PlayerHandle& p, std::string id) {
            return toJs(s.get().objectives(p.get(), id));
        })
        .function("start", +[](const Quests& s, PlayerHandle& p, std::string id) { s.get().start(p.get(), id); })
        .function("complete", +[](const Quests& s, PlayerHandle& p, std::string id) {
            return toJs(s.get().complete(p.get(), id));
        })
        .function("available", +[](const Quests& s, const PlayerHandle& p) { return toJs(s.get().available(p.get())); })
        .function("active", +[](const Quests& s, const PlayerHandle& p) { return toJs(s.get().active(p.get())); })
        .function("completed", +[](const Quests& s, const PlayerHandle& p) { return toJs(s.get().completed(p.get())); });
}

void bindEconomy() {
    using Shops = Service<IShopService>;
    serviceClass<IShopService>("ShopService")
        .function("shopHere", +[](const Shops& s, const PlayerHandle& p) {
            return optionalValue(s.get().shopHere(p.get()));
        })
        .function("sellPrice", +[](const Shops& s, std::string item) { return s.get().sellPrice(item); })
        .function("canBuy", +[](const Shops& s, const PlayerHandle& p, std::string item, int quantity) {
            return toJs(s.get().canBuy(p.get(), item, quantity));
        })
        .function("buy", +[](const Shops& s, PlayerHandle& p, std::string item, int quantity) {
            return toJs(s.get().buy(p.get(), item, quantity));
        })
        .function("canSell", +[](const Shops& s, const PlayerHandle& p, std::string item, int quantity) {
            return toJs(s.get().canSell(p.get(), item, quantity));
        })
        .function("sell", +[](const Shops& s, PlayerHandle& p, std::string item, int quantity) {
            return toJs(s.get().sell(p.get(), item, quantity));
        });

    using Center = Service<ICenterService>;
    serviceClass<ICenterService>("CenterService")
        .function("canHeal", +[](const Center& s, const PlayerHandle& p) { return s.get().canHeal(p.get()); })
        .function("heal", +[](const Center& s, PlayerHandle& p) { s.get().heal(p.get()); })
        .function("canUsePc", +[](const Center& s, const PlayerHandle& p) { return s.get().canUsePc(p.get()); })
        .function("deposit", +[](const Center& s, PlayerHandle& p, unsigned i) { return s.get().deposit(p.get(), i); })
        .function("withdraw", +[](const Center& s, PlayerHandle& p, unsigned box, unsigned slot) {
            return s.get().withdraw(p.get(), box, slot);
        });

    using Defeat = Service<IDefeatService>;
    serviceClass<IDefeatService>("DefeatService")
        .function("handleDefeat", +[](const Defeat& s, PlayerHandle& p) { return toJs(s.get().handleDefeat(p.get())); })
        .function("resolve", +[](const Defeat& s, PlayerHandle& p, std::string outcome) {
            constexpr std::array kOutcomes{BattleOutcome::None, BattleOutcome::Won, BattleOutcome::Lost,
                                           BattleOutcome::Caught, BattleOutcome::Escaped};
            for (const BattleOutcome candidate : kOutcomes)
                if (enumName(candidate) == outcome) return toJs(s.get().resolve(p.get(), candidate));
            throw std::invalid_argument("unknown battle outcome: " + outcome);
        });

    using Trades = Service<IPokemonTradeService>;
    serviceClass<IPokemonTradeService>("PokemonTradeService")
        .function("canTrade", +[](const Trades& s, const PlayerHandle& a, unsigned i, const PlayerHandle& b,
                                  unsigned j) { return s.get().canTrade(a.get(), i, b.get(), j); })
        .function("trade", +[](const Trades& s, PlayerHandle& a, unsigned i, PlayerHandle& b, unsigned j) {
            return toJs(s.get().trade(a.get(), i, b.get(), j));
        });

    using Breeding = Service<IBreedingService>;
    serviceClass<IBreedingService>("BreedingService")
        .function("compatible", +[](const Breeding& s, const PokemonHandle& a, const PokemonHandle& b) {
            return s.get().compatible(a.get(), b.get());
        })
        .function("eggChancePercent", +[](const Breeding& s, const PokemonHandle& a, const PokemonHandle& b) {
            return s.get().eggChancePercent(a.get(), b.get());
        })
        .function("makeEgg", +[](const Breeding& s, const PlayerHandle& p, const PokemonHandle& a,
                                 const PokemonHandle& b) {
            return ownedPokemon(s.game, s.get().makeEgg(p.get(), a.get(), b.get()));
        })
        .function("deposit", +[](const Breeding& s, PlayerHandle& p, unsigned i) { return s.get().deposit(p.get(), i); })
        .function("withdraw", +[](const Breeding& s, PlayerHandle& p, unsigned i) { return s.get().withdraw(p.get(), i); })
        .function("step", +[](const Breeding& s, PlayerHandle& p, int steps) { s.get().step(p.get(), steps); })
        .function("hasEgg", +[](const Breeding& s, const PlayerHandle& p) { return s.get().hasEgg(p.get()); })
        .function("collectEgg", +[](const Breeding& s, PlayerHandle& p) { return s.get().collectEgg(p.get()); })
        .function("stepEggs", +[](const Breeding& s, PlayerHandle& p, int steps) {
            return toJs(s.get().stepEggs(p.get(), steps));
        });
}

void bindSaving() {
    using Saves = Service<ISaveService>;
    using State = Ref<GameState>;
    serviceClass<ISaveService>("SaveService")
        .function("serialize", +[](const Saves& s, val subject) {
            if (subject.instanceof(val::module_property("GameState")))
                return s.get().serialize(subject.as<std::shared_ptr<State>>()->get());
            return s.get().serialize(subject.as<std::shared_ptr<PlayerHandle>>()->get());
        })
        .function("deserialize", +[](const Saves& s, std::string text) {
            return newPlayer(s.game, s.get().deserialize(text));
        })
        .function("deserializeState", +[](const Saves& s, std::string text) {
            return newState(s.game, s.get().deserializeState(text));
        })
        .function("save", +[](const Saves& s, val subject, std::string file) {
            if (subject.instanceof(val::module_property("GameState")))
                s.get().save(subject.as<std::shared_ptr<State>>()->get(), file);
            else
                s.get().save(subject.as<std::shared_ptr<PlayerHandle>>()->get(), file);
        })
        .function("load", +[](const Saves& s, std::string file) { return newPlayer(s.game, s.get().load(file)); })
        .function("loadState", +[](const Saves& s, std::string file) {
            return newState(s.game, s.get().loadState(file));
        })
        .function("describe", +[](const Saves& s, std::string file) { return toJs(s.get().describe(file)); });

    handleClass<SlotsHandle>("SaveSlotService")
        .property("directory", +[](const SlotsHandle& s) { return s.slots->directory().string(); })
        .function("path", +[](const SlotsHandle& s, std::string slot) { return s.slots->path(slot).string(); })
        .function("exists", +[](const SlotsHandle& s, std::string slot) { return s.slots->exists(slot); })
        .function("list", +[](const SlotsHandle& s) { return toJs(s.slots->list()); })
        .function("save", +[](const SlotsHandle& s, std::string slot, const State& state) {
            s.slots->save(slot, state.get());
        })
        .function("load", +[](const SlotsHandle& s, std::string slot) {
            return newState(s.game, s.slots->load(slot));
        })
        .function("remove", +[](const SlotsHandle& s, std::string slot) { return s.slots->remove(slot); });
}

void bindContext() {
    auto game = handleClass<GameHandle>("GameContext");
    game.property("data", &service<IDataRepository, &IGameContext::data>);
    game.property("localization", &service<ILocalizationService, &IGameContext::localization>);
    game.property("random", &service<IRandom, &IGameContext::random>);
    game.property("pokemonFactory", &service<IPokemonFactory, &IGameContext::pokemonFactory>);
    game.property("itemService", &service<IItemService, &IGameContext::itemService>);
    game.property("trainerFactory", &service<ITrainerFactory, &IGameContext::trainerFactory>);
    game.property("battleAis", &service<IBattleAIRegistry, &IGameContext::battleAis>);
    game.property("battleEngine", &service<IBattleEngine, &IGameContext::battleEngine>);
    game.property("timeOfDay", &service<ITimeOfDayService, &IGameContext::timeOfDay>);
    game.property("clock", &service<IClockService, &IGameContext::clock>);
    game.property("defeat", &service<IDefeatService, &IGameContext::defeat>);
    game.property("pokemonTrade", &service<IPokemonTradeService, &IGameContext::pokemonTrade>);
    game.property("breeding", &service<IBreedingService, &IGameContext::breeding>);
    game.property("world", &service<IWorldService, &IGameContext::world>);
    game.property("encounters", &service<IEncounterService, &IGameContext::encounters>);
    game.property("story", &service<IStoryService, &IGameContext::story>);
    game.property("events", &service<IEventService, &IGameContext::events>);
    game.property("descriptiveEvents", &service<IDescriptiveEventService, &IGameContext::descriptiveEvents>);
    game.property("interactions", &service<IInteractionService, &IGameContext::interactions>);
    game.property("quests", &service<IQuestService, &IGameContext::quests>);
    game.property("shops", &service<IShopService, &IGameContext::shops>);
    game.property("center", &service<ICenterService, &IGameContext::center>);
    game.property("trainerEncounters", &service<ITrainerEncounterService, &IGameContext::trainerEncounters>);
    game.property("saveService", &service<ISaveService, &IGameContext::saveService>);
    game.function("newGame", +[](const GameHandle& s, std::string id, std::string name) {
            return newState(s.game, s.game->newGame(std::move(id), std::move(name)));
        })
        .function("createState", +[](const GameHandle& s, const PlayerHandle& player, val seconds) {
            const long long start = isMissing(seconds) ? 0 : static_cast<long long>(seconds.as<double>());
            return newState(s.game, GameState(player.get(), start));
        })
        .function("createBag", +[](const GameHandle& s, val owner) {
            return std::make_shared<Ref<Bag>>(Ref<Bag>{s.game, std::make_shared<Bag>(s.game->data(), stringFrom(owner))});
        })
        .function("createPokedex", +[](const GameHandle& s, val owner) {
            return std::make_shared<Ref<Pokedex>>(
                Ref<Pokedex>{s.game, std::make_shared<Pokedex>(s.game->data(), stringFrom(owner))});
        })
        .function("createPcStorage", +[](const GameHandle& s, val owner) {
            return std::make_shared<Ref<PcStorage>>(
                Ref<PcStorage>{s.game, std::make_shared<PcStorage>(s.game->data(), stringFrom(owner))});
        })
        .function("saveSlots", +[](const GameHandle& s, std::string directory) {
            return std::make_shared<SlotsHandle>(SlotsHandle{s.game, s.game->saveSlots(directory)});
        });

    em::function("createNativeContext", +[](val directory, std::string language, val seed) {
        GameOptions options;
        if (!isMissing(directory)) options.dataOverrideDirectory = directory.as<std::string>();
        options.language = std::move(language);
        if (!isMissing(seed)) options.randomSeed = static_cast<std::uint64_t>(seed.as<double>());
        return std::make_shared<GameHandle>(GameHandle{createGameContext(options)});
    });
}

void bindHelpers() {
    em::function("version", +[] { return std::string(version()); });
    em::constant("SAVE_FORMAT_VERSION", kSaveFormatVersion);
    em::function("pickupFlag", +[](std::string map, std::string pickup) { return std::string(pickupFlag(map, pickup)); });
    em::function("stepPosition", +[](val position, val direction) {
        return toJs(positionFrom(position).step(directionFrom(direction)));
    });
    em::function("genderFromRoll", +[](const GameHandle& game, std::string species, int roll) {
        return toJs(genderFromRoll(game.game->data().species(species), roll));
    });
    em::function("speciesAllowsGender", +[](const GameHandle& game, std::string species, val gender) {
        return speciesAllowsGender(game.game->data().species(species), genderFrom(gender));
    });
}

}

EMSCRIPTEN_BINDINGS(pokelib_services) {
    bindData();
    bindCreation();
    bindBattleServices();
    bindWorld();
    bindStory();
    bindEconomy();
    bindSaving();
    bindContext();
    bindHelpers();
}

}
