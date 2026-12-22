#include "Bindings.hpp"

namespace pokepy {
namespace {

class BattleView {
public:
    BattleView(const Battle& battle, py::object owner) : battle_(std::cref(battle)), owner_(std::move(owner)) {}
    const Battle& get() const {
        if (!battle_) throw std::runtime_error("the battle is only available during the callback that received it");
        return battle_->get();
    }
    const py::object& owner() const { return owner_; }
    void expire() { battle_.reset(); }

private:
    std::optional<std::reference_wrapper<const Battle>> battle_;
    py::object owner_;
};

class ScopedBattle {
public:
    ScopedBattle(const Battle& battle, const py::object& owner)
        : view_(std::make_shared<BattleView>(battle, owner)) {}
    ~ScopedBattle() { view_->expire(); }
    ScopedBattle(const ScopedBattle&) = delete;
    ScopedBattle& operator=(const ScopedBattle&) = delete;
    py::object object() const { return py::cast(view_); }

private:
    std::shared_ptr<BattleView> view_;
};

class PyController final : public IBattleController {
public:
    PyController(py::object target, py::object owner) : target_(std::move(target)), owner_(std::move(owner)) {}
    BattleAction chooseAction(const Battle& battle) override {
        py::gil_scoped_acquire gil;
        ScopedBattle view(battle, owner_);
        return target_.attr("choose_action")(view.object()).cast<BattleAction>();
    }
    std::size_t chooseSwitch(const Battle& battle) override {
        py::gil_scoped_acquire gil;
        ScopedBattle view(battle, owner_);
        return target_.attr("choose_switch")(view.object()).cast<std::size_t>();
    }

private:
    py::object target_;
    py::object owner_;
};

class PyObserver final : public IBattleObserver {
public:
    explicit PyObserver(py::object target) : target_(std::move(target)) {}
    void onEvent(const BattleEvent& event) override {
        py::gil_scoped_acquire gil;
        if (!target_.is_none()) target_.attr("on_event")(py::cast(event, py::return_value_policy::copy));
    }

private:
    py::object target_;
};

class PyAi final : public IBattleAI {
public:
    explicit PyAi(py::object target) : target_(std::move(target)) {}
    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot) override {
        py::gil_scoped_acquire gil;
        ScopedBattle view(battle, target_.get());
        return target_.get().attr("choose_action")(view.object(), side, slot).cast<BattleAction>();
    }
    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        py::gil_scoped_acquire gil;
        ScopedBattle view(battle, target_.get());
        return target_.get().attr("choose_switch")(view.object(), side).cast<std::size_t>();
    }

private:
    GilGuarded target_;
};

struct NativeAi {
    std::shared_ptr<IBattleAI> ai;
};

void bindEvents(py::module_& m) {
    py::class_<BattleEvent>(m, "BattleEvent")
        .def(py::init<std::string>())
        .def_property_readonly("key", &BattleEvent::key)
        .def_property_readonly("params", &BattleEvent::params)
        .def("with_param", [](BattleEvent& self, std::string name, int value) { self.with(std::move(name), value); }, py::arg("name"), py::arg("value"))
        .def("with_param", [](BattleEvent& self, std::string name, const std::string& value) {
            self.with(std::move(name), std::string_view(value));
        }, py::arg("name"), py::arg("value"))
        .def("has", [](const BattleEvent& self, const std::string& name) { return self.has(name); }, py::arg("name"))
        .def("number", [](const BattleEvent& self, const std::string& name) { return self.number(name); }, py::arg("name"))
        .def("text", [](const BattleEvent& self, const std::string& name) { return self.text(name); }, py::arg("name"))
        .def("__repr__", [](const BattleEvent& self) { return "BattleEvent(" + self.key() + ")"; });

}

void bindActions(py::module_& m) {
    py::enum_<BattleActionType>(m, "BattleActionType")
        .value("FIGHT", BattleActionType::Fight)
        .value("SWITCH", BattleActionType::Switch)
        .value("USE_ITEM", BattleActionType::UseItem)
        .value("THROW_BALL", BattleActionType::ThrowBall)
        .value("RUN", BattleActionType::Run);
    py::enum_<BattleKind>(m, "BattleKind").value("WILD", BattleKind::Wild).value("TRAINER", BattleKind::Trainer);
    py::enum_<BattleState>(m, "BattleState")
        .value("AWAITING_ACTION", BattleState::AwaitingAction)
        .value("AWAITING_SWITCH", BattleState::AwaitingSwitch)
        .value("FINISHED", BattleState::Finished);
    py::enum_<BattleOutcome>(m, "BattleOutcome")
        .value("NONE", BattleOutcome::None)
        .value("WON", BattleOutcome::Won)
        .value("LOST", BattleOutcome::Lost)
        .value("CAUGHT", BattleOutcome::Caught)
        .value("ESCAPED", BattleOutcome::Escaped);

    py::class_<BattlePosition>(m, "BattlePosition")
        .def(py::init<std::size_t, std::size_t>(), py::arg("side") = 0, py::arg("slot") = 0)
        .def_readwrite("side", &BattlePosition::side)
        .def_readwrite("slot", &BattlePosition::slot)
        .def(py::self == py::self);

    py::class_<BattleAction>(m, "BattleAction")
        .def_readwrite("type", &BattleAction::type)
        .def_readwrite("index", &BattleAction::index)
        .def_readwrite("item_id", &BattleAction::itemId)
        .def_readwrite("slot", &BattleAction::slot)
        .def_readwrite("target", &BattleAction::target)
        .def_static("fight", &BattleAction::fight, py::arg("move_slot"))
        .def_static("switch_to", &BattleAction::switchTo, py::arg("party_index"))
        .def_static("use_item", &BattleAction::useItem, py::arg("item_id"), py::arg("party_index"))
        .def_static("throw_ball", &BattleAction::throwBall, py::arg("item_id"))
        .def_static("run", &BattleAction::run)
        .def("from_slot", [](BattleAction self, std::size_t slot) { return std::move(self).from(slot); }, py::arg("slot"))
        .def("at", [](BattleAction self, std::size_t side, std::size_t slot) { return std::move(self).at(side, slot); }, py::arg("side"), py::arg("slot"));
}

void bindBattleView(py::module_& m) {
    py::enum_<HistoryKind>(m, "HistoryKind")
        .value("MOVE_USED", HistoryKind::MoveUsed)
        .value("SWITCHED_IN", HistoryKind::SwitchedIn)
        .value("FAINTED", HistoryKind::Fainted);

    py::class_<HistoryEntry>(m, "HistoryEntry")
        .def_readonly("turn", &HistoryEntry::turn)
        .def_readonly("kind", &HistoryEntry::kind)
        .def_readonly("uid", &HistoryEntry::uid)
        .def_readonly("side", &HistoryEntry::side)
        .def_readonly("slot", &HistoryEntry::slot)
        .def_readonly("move_id", &HistoryEntry::moveId)
        .def_readonly("target_uid", &HistoryEntry::targetUid);

    py::class_<BattleHistory>(m, "BattleHistory")
        .def("entries", &BattleHistory::entries)
        .def("last_move_by", &BattleHistory::lastMoveBy, py::arg("uid"))
        .def("last_move", &BattleHistory::lastMove)
        .def("moves_used_by", &BattleHistory::movesUsedBy, py::arg("uid"));

    py::class_<BattleView, std::shared_ptr<BattleView>> battle(m, "Battle");

    const auto read = [&battle](const char* name, auto method) {
        battle.def_property_readonly(name, [method](const BattleView& self) {
            return std::invoke(method, self.get());
        });
    };
    read("kind", &Battle::kind);
    read("state", &Battle::state);
    read("outcome", &Battle::outcome);
    read("finished", &Battle::finished);
    read("turn", &Battle::turn);
    read("acting_slot", &Battle::actingSlot);
    read("weather", &Battle::weather);
    read("weather_turns_left", &Battle::weatherTurnsLeft);
    read("terrain", &Battle::terrain);
    read("terrain_turns_left", &Battle::terrainTurnsLeft);
    read("pending_switch_slot", &Battle::pendingSwitchSlot);
    read("active_per_side", &Battle::activePerSide);
    read("log", &Battle::log);
    read("history", &Battle::history);

    battle
        .def_property_readonly("player", [](const BattleView& self) {
            return py::cast(self.get().player(), py::return_value_policy::reference);
        })
        .def("party", [](const BattleView& self, std::size_t side) {
            return wrapAll(self.get().trainer(side).party(), self.owner());
        }, py::arg("side"))
        .def("first_able_index", [](const BattleView& self, std::size_t side) {
            return self.get().trainer(side).firstAbleIndex();
        }, py::arg("side"))
        .def("active_count", [](const BattleView& self, std::size_t side) { return self.get().activeCount(side); }, py::arg("side"))
        .def("active_index", [](const BattleView& self, std::size_t side, std::size_t slot) {
            return self.get().activeIndex(side, slot);
        }, py::arg("side"), py::arg("slot") = 0)
        .def("active", [](const BattleView& self, std::size_t side, std::size_t slot) {
            return PokemonRef::owned(self.get().active(side, slot), self.owner());
        }, py::arg("side"), py::arg("slot") = 0)
        .def("is_active", [](const BattleView& self, std::size_t side, std::size_t index) {
            return self.get().isActive(side, index);
        }, py::arg("side"), py::arg("index"))
        .def("stage", [](const BattleView& self, std::size_t side, StageStat stat, std::size_t slot) {
            return self.get().stage(side, slot, stat);
        }, py::arg("side"), py::arg("stat"), py::arg("slot") = 0)
        .def("screen_turns_left", [](const BattleView& self, std::size_t side, bool physical) {
            return self.get().screenTurnsLeft(side, physical);
        }, py::arg("side"), py::arg("physical"))
        .def("screen_multiplier", [](const BattleView& self, std::size_t side, bool physical) {
            return self.get().screenMultiplier(side, physical);
        }, py::arg("side"), py::arg("physical"))
        .def("is_trapped", [](const BattleView& self, std::size_t side, std::size_t slot) {
            return self.get().isTrapped(side, slot);
        }, py::arg("side"), py::arg("slot"))
        .def("uid_at", [](const BattleView& self, std::size_t side, std::size_t slot) {
            return self.get().uidAt(side, slot);
        }, py::arg("side"), py::arg("slot"));

    py::class_<NativeAi>(m, "NativeBattleAI")
        .def("choose_action", [](NativeAi& self, const BattleView& battle, std::size_t side, std::size_t slot) {
            return self.ai->chooseAction(battle.get(), side, slot);
        }, py::arg("battle"), py::arg("side"), py::arg("slot"))
        .def("choose_switch", [](NativeAi& self, const BattleView& battle, std::size_t side) {
            return self.ai->chooseSwitch(battle.get(), side);
        }, py::arg("battle"), py::arg("side"));

    py::class_<NativeController, std::shared_ptr<NativeController>>(m, "NativeBattleController")
        .def("choose_action", [](NativeController& self, const BattleView& battle) {
            return self.get().chooseAction(battle.get());
        }, py::arg("battle"))
        .def("choose_switch", [](NativeController& self, const BattleView& battle) {
            return self.get().chooseSwitch(battle.get());
        }, py::arg("battle"));

    py::class_<NativeObserver, std::shared_ptr<NativeObserver>>(m, "NativeBattleObserver")
        .def("on_event", [](NativeObserver& self, const BattleEvent& event) { self.get().onEvent(event); }, py::arg("event"));
}

}

const Battle& battleOf(const py::object& battle) { return battle.cast<const BattleView&>().get(); }

BattleOutcome runWithController(const py::object& controller, const py::object& observer, const py::object& owner,
                                const std::function<BattleOutcome(IBattleController&, IBattleObserver&)>& run) {
    PyObserver pyObserver(observer);
    const std::shared_ptr<NativeObserver> nativeObserver =
        py::isinstance<NativeObserver>(observer) ? observer.cast<std::shared_ptr<NativeObserver>>() : nullptr;
    IBattleObserver& sink = nativeObserver ? nativeObserver->get() : static_cast<IBattleObserver&>(pyObserver);
    if (py::isinstance<NativeController>(controller)) {
        const std::shared_ptr<NativeController> native = controller.cast<std::shared_ptr<NativeController>>();
        py::gil_scoped_release release;
        return run(native->get(), sink);
    }
    PyController adapter(controller, owner);
    py::gil_scoped_release release;
    return run(adapter, sink);
}

BattleAiFactory makeAiFactory(py::function factory) {
    auto held = std::make_shared<GilGuarded>(std::move(factory));
    return [held](const IDataRepository&, IRandom&) -> std::unique_ptr<IBattleAI> {
        py::gil_scoped_acquire gil;
        return std::make_unique<PyAi>(held->get()());
    };
}

py::object nativeAi(std::unique_ptr<IBattleAI> ai) {
    return py::cast(NativeAi{std::move(ai)});
}

py::object nativeController(std::unique_ptr<IBattleAI> ai) {
    return py::cast(std::make_shared<NativeController>(createAiController(std::move(ai))));
}

void bindBattle(py::module_& m) {
    bindEvents(m);
    bindActions(m);
    bindBattleView(m);
}

}
