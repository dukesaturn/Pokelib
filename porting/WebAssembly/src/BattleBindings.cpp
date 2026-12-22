#include "Bindings.hpp"

namespace pokejs {
namespace {

val pending(val result, const char* who) {
    if (!isMissing(result) && result["then"].typeOf().as<std::string>() == "function") result = result.await();
    if (isMissing(result)) throw std::runtime_error(std::string("the ") + who + " gave no answer");
    return result;
}

class ScopedBattle {
public:
    ScopedBattle(const Game& game, const Battle& battle)
        : handle_(std::make_shared<BattleHandle>(game, battle)) {}
    ~ScopedBattle() { handle_->expire(); }
    ScopedBattle(const ScopedBattle&) = delete;
    ScopedBattle& operator=(const ScopedBattle&) = delete;
    val object() const { return val(handle_); }

private:
    std::shared_ptr<BattleHandle> handle_;
};

class JsController final : public IBattleController {
public:
    JsController(Game game, val target) : game_(std::move(game)), target_(std::move(target)) {}
    BattleAction chooseAction(const Battle& battle) override {
        const ScopedBattle view(game_, battle);
        return battleActionFrom(pending(target_.call<val>("chooseAction", view.object()), "controller"));
    }
    std::size_t chooseSwitch(const Battle& battle) override {
        const ScopedBattle view(game_, battle);
        return pending(target_.call<val>("chooseSwitch", view.object()), "controller").as<unsigned>();
    }

private:
    Game game_;
    val target_;
};

class JsObserver final : public IBattleObserver {
public:
    explicit JsObserver(val target) : target_(std::move(target)) {}
    void onEvent(const BattleEvent& event) override {
        if (!isMissing(target_)) target_.call<void>("onEvent", toJs(event));
    }

private:
    val target_;
};

class JsAi final : public IBattleAI {
public:
    JsAi(std::weak_ptr<IGameContext> game, val target) : game_(std::move(game)), target_(std::move(target)) {}
    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot) override {
        const ScopedBattle view(game_.lock(), battle);
        const val result = target_.call<val>("chooseAction", view.object(), static_cast<unsigned>(side),
                                             static_cast<unsigned>(slot));
        if (isMissing(result)) throw std::runtime_error("the battle AI gave no answer");
        return battleActionFrom(result);
    }
    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        const ScopedBattle view(game_.lock(), battle);
        const val result = target_.call<val>("chooseSwitch", view.object(), static_cast<unsigned>(side));
        if (isMissing(result)) throw std::runtime_error("the battle AI gave no answer");
        return result.as<unsigned>();
    }

private:
    std::weak_ptr<IGameContext> game_;
    val target_;
};

template <auto Method>
val read(const BattleHandle& self) {
    return toJs(std::invoke(Method, self.get()));
}

void bindBattleView() {
    handleClass<BattleHandle>("Battle")
        .property("kind", &read<&Battle::kind>)
        .property("state", &read<&Battle::state>)
        .property("outcome", &read<&Battle::outcome>)
        .property("finished", &read<&Battle::finished>)
        .property("turn", &read<&Battle::turn>)
        .property("actingSlot", &read<&Battle::actingSlot>)
        .property("weather", &read<&Battle::weather>)
        .property("weatherTurnsLeft", &read<&Battle::weatherTurnsLeft>)
        .property("terrain", &read<&Battle::terrain>)
        .property("terrainTurnsLeft", &read<&Battle::terrainTurnsLeft>)
        .property("pendingSwitchSlot", &read<&Battle::pendingSwitchSlot>)
        .property("activePerSide", &read<&Battle::activePerSide>)
        .property("log", &read<&Battle::log>)
        .property("history", +[](const BattleHandle& s) { return toJs(s.get().history().entries()); })
        .function("party", +[](const BattleHandle& s, unsigned side) {
            return pokemonList(s.game(), s.get().trainer(side).party());
        })
        .function("lastMoveBy", +[](const BattleHandle& s, int uid) {
            return toJs(s.get().history().lastMoveBy(uid));
        })
        .function("lastMove", +[](const BattleHandle& s) { return toJs(s.get().history().lastMove()); })
        .function("movesUsedBy", +[](const BattleHandle& s, int uid) {
            return static_cast<unsigned>(s.get().history().movesUsedBy(uid));
        })
        .function("firstAbleIndex", +[](const BattleHandle& s, unsigned side) {
            return toJs(s.get().trainer(side).firstAbleIndex());
        })
        .function("activeCount", +[](const BattleHandle& s, unsigned side) {
            return static_cast<unsigned>(s.get().activeCount(side));
        })
        .function("activeIndex", +[](const BattleHandle& s, unsigned side, val slot) {
            return static_cast<unsigned>(s.get().activeIndex(side, intFrom(slot, 0)));
        })
        .function("active", +[](const BattleHandle& s, unsigned side, val slot) {
            return ownedPokemon(s.game(), s.get().active(side, intFrom(slot, 0)));
        })
        .function("isActive", +[](const BattleHandle& s, unsigned side, unsigned index) {
            return s.get().isActive(side, index);
        })
        .function("stage", +[](const BattleHandle& s, unsigned side, val stat, val slot) {
            return s.get().stage(side, intFrom(slot, 0), stageStatFrom(stat));
        })
        .function("screenTurnsLeft", +[](const BattleHandle& s, unsigned side, bool physical) {
            return s.get().screenTurnsLeft(side, physical);
        })
        .function("screenMultiplier", +[](const BattleHandle& s, unsigned side, bool physical) {
            return s.get().screenMultiplier(side, physical);
        })
        .function("isTrapped", +[](const BattleHandle& s, unsigned side, unsigned slot) {
            return s.get().isTrapped(side, slot);
        })
        .function("uidAt", +[](const BattleHandle& s, unsigned side, unsigned slot) {
            return s.get().uidAt(side, slot);
        });
}

void bindAi() {
    handleClass<NativeAi>("NativeBattleAI")
        .function("chooseAction", +[](NativeAi& self, const BattleHandle& battle, unsigned side, unsigned slot) {
            return toJs(self.ai->chooseAction(battle.get(), side, slot));
        })
        .function("chooseSwitch", +[](NativeAi& self, const BattleHandle& battle, unsigned side) {
            return static_cast<unsigned>(self.ai->chooseSwitch(battle.get(), side));
        });

    handleClass<NativeController>("NativeBattleController")
        .function("chooseAction", +[](NativeController& self, const BattleHandle& battle) {
            return toJs(self.controller->chooseAction(battle.get()));
        })
        .function("chooseSwitch", +[](NativeController& self, const BattleHandle& battle) {
            return static_cast<unsigned>(self.controller->chooseSwitch(battle.get()));
        });

    using Registry = Service<IBattleAIRegistry>;
    handleClass<Registry>("BattleAIRegistry")
        .function("add", +[](Registry& s, std::string id, val factory) {
            s.get().add(std::move(id), [game = std::weak_ptr<IGameContext>(s.game), factory](
                                           const IDataRepository&, IRandom&) -> std::unique_ptr<IBattleAI> {
                const val ai = factory();
                if (isMissing(ai)) throw std::runtime_error("the battle AI factory gave no AI");
                return std::make_unique<JsAi>(game, ai);
            });
        })
        .function("has", +[](const Registry& s, std::string id) { return s.get().has(id); })
        .function("ids", +[](const Registry& s) { return toJs(s.get().ids()); })
        .function("create", +[](const Registry& s, std::string id) {
            return std::make_shared<NativeAi>(NativeAi{s.game, s.get().create(id)});
        })
        .function("createController", +[](const Registry& s, std::string id) {
            return std::make_shared<NativeController>(
                NativeController{s.game, createAiController(s.get().create(id))});
        });
}

}

val runWithController(const Game& game, const val& controller, const val& observer,
                      const std::function<BattleOutcome(IBattleController&, IBattleObserver&)>& run) {
    JsObserver sink(observer);
    if (controller.instanceof(val::module_property("NativeBattleController"))) {
        const auto native = controller.as<std::shared_ptr<NativeController>>();
        return toJs(run(*native->controller, sink));
    }
    JsController adapter(game, controller);
    return toJs(run(adapter, sink));
}

}

EMSCRIPTEN_BINDINGS(pokelib_battle) {
    pokejs::bindBattleView();
    pokejs::bindAi();
    emscripten::function("describeBattleEvent", +[](pokejs::val event, const pokejs::GameHandle& game) {
        return pokelib::describeBattleEvent(pokejs::battleEventFrom(event), game.game->localization());
    });
}
