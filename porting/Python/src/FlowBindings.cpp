#include "Bindings.hpp"

namespace pokepy {
namespace {

struct StatusCounter {
    int value = 0;
};

class PyStatusEffect final : public IStatusEffect {
public:
    explicit PyStatusEffect(py::object target)
        : id_(target.attr("id")().cast<std::string>()), target_(std::move(target)) {}

    std::string id() const override { return id_; }

    int initialCounter(IRandom& random, const BattleConfig& config) const override {
        py::gil_scoped_acquire gil;
        return target_.get().attr("initial_counter")(view(random), view(config)).cast<int>();
    }

    StatusPhase phase() const override {
        py::gil_scoped_acquire gil;
        return target_.get().attr("phase")().cast<StatusPhase>();
    }

    StatusTurn beforeAction(int& counter, IRandom& random, const BattleConfig& config) const override {
        py::gil_scoped_acquire gil;
        StatusCounter holder{counter};
        py::object result = target_.get().attr("before_action")(py::cast(holder, py::return_value_policy::reference),
                                                                view(random), view(config));
        counter = holder.value;
        return result.cast<StatusTurn>();
    }

    int residualDamage(int& counter, int maxHp, const BattleConfig& config) const override {
        py::gil_scoped_acquire gil;
        StatusCounter holder{counter};
        py::object result = target_.get().attr("residual_damage")(
            py::cast(holder, py::return_value_policy::reference), maxHp, view(config));
        counter = holder.value;
        return result.cast<int>();
    }

    int modifySpeed(int speed) const override {
        py::gil_scoped_acquire gil;
        return target_.get().attr("modify_speed")(speed).cast<int>();
    }

    double physicalAttackMultiplier(const BattleConfig& config) const override {
        py::gil_scoped_acquire gil;
        return target_.get().attr("physical_attack_multiplier")(view(config)).cast<double>();
    }

    double catchBonus(const BattleConfig& config) const override {
        py::gil_scoped_acquire gil;
        return target_.get().attr("catch_bonus")(view(config)).cast<double>();
    }

    bool curedBy(const Status& cure) const override {
        py::gil_scoped_acquire gil;
        return target_.get().attr("cured_by")(cure).cast<bool>();
    }

private:
    template <typename T>
    static py::object view(const T& value) {
        return py::cast(value, py::return_value_policy::reference);
    }

    std::string id_;
    GilGuarded target_;
};

class SessionHandle {
public:
    explicit SessionHandle(std::unique_ptr<IBattleSession> session) : session_(std::move(session)) {}
    SessionHandle(const SessionHandle&) = delete;
    SessionHandle& operator=(const SessionHandle&) = delete;
    ~SessionHandle() {
        py::gil_scoped_release release;
        session_.reset();
    }
    IBattleSession& get() const { return *session_; }

private:
    std::unique_ptr<IBattleSession> session_;
};


void bindExploration(py::module_& m) {
    py::enum_<StepOutcome>(m, "StepOutcome")
        .value("BLOCKED", StepOutcome::Blocked)
        .value("NEEDS_MOVE", StepOutcome::NeedsMove)
        .value("MOVED", StepOutcome::Moved)
        .value("ENTERED_BUILDING", StepOutcome::EnteredBuilding)
        .value("LEFT_BUILDING", StepOutcome::LeftBuilding);

    py::enum_<ConfirmOutcome>(m, "ConfirmOutcome")
        .value("NOTHING", ConfirmOutcome::Nothing)
        .value("ENTERED_BUILDING", ConfirmOutcome::EnteredBuilding)
        .value("LEFT_BUILDING", ConfirmOutcome::LeftBuilding)
        .value("TALK", ConfirmOutcome::Talk)
        .value("PICKUP", ConfirmOutcome::Pickup)
        .value("PICKUP_TO_PC", ConfirmOutcome::PickupToPc)
        .value("PICKUP_BAG_FULL", ConfirmOutcome::PickupBagFull)
        .value("EVENT", ConfirmOutcome::Event);

    py::class_<TriggeredEvent>(m, "TriggeredEvent")
        .def_readonly("id", &TriggeredEvent::id)
        .def_readonly("text_key", &TriggeredEvent::textKey);

    py::class_<StepResult>(m, "StepResult")
        .def_readonly("outcome", &StepResult::outcome)
        .def_readonly("required_move", &StepResult::requiredMove)
        .def_readonly("event", &StepResult::event)
        .def_readonly("trainer_id", &StepResult::trainerId)
        .def_property_readonly("wild", [](const py::object& self) {
            return wrapAll(self.cast<const StepResult&>().wild, self);
        })
        .def_property_readonly("moved", &StepResult::moved)
        .def_property_readonly("wild_encounter", &StepResult::wildEncounter);

    py::class_<ConfirmResult>(m, "ConfirmResult")
        .def_readonly("outcome", &ConfirmResult::outcome)
        .def_readonly("text_key", &ConfirmResult::textKey)
        .def_readonly("item_id", &ConfirmResult::itemId)
        .def_readonly("quantity", &ConfirmResult::quantity)
        .def_readonly("event", &ConfirmResult::event);

    py::class_<ViewActor>(m, "ViewActor")
        .def_readonly("id", &ViewActor::id)
        .def_readonly("at", &ViewActor::at)
        .def_readonly("facing", &ViewActor::facing);

    py::class_<ViewBuilding>(m, "ViewBuilding")
        .def_readonly("id", &ViewBuilding::id)
        .def_readonly("kind", &ViewBuilding::kind)
        .def_readonly("name_key", &ViewBuilding::nameKey)
        .def_readonly("origin", &ViewBuilding::origin)
        .def_readonly("width", &ViewBuilding::width)
        .def_readonly("height", &ViewBuilding::height)
        .def_readonly("door", &ViewBuilding::door)
        .def_readonly("facade", &ViewBuilding::facade);

    py::class_<WorldView>(m, "WorldView")
        .def_readonly("map_id", &WorldView::mapId)
        .def_readonly("name_key", &WorldView::nameKey)
        .def_readonly("width", &WorldView::width)
        .def_readonly("height", &WorldView::height)
        .def_readonly("tiles", &WorldView::tiles)
        .def_readonly("interior", &WorldView::interior)
        .def_readonly("room_kind", &WorldView::roomKind)
        .def_readonly("exit", &WorldView::exit)
        .def_readonly("buildings", &WorldView::buildings)
        .def_readonly("trainers", &WorldView::trainers)
        .def_readonly("talkers", &WorldView::talkers)
        .def_readonly("pickups", &WorldView::pickups)
        .def_readonly("player", &WorldView::player)
        .def_readonly("can_enter", &WorldView::canEnter)
        .def_readonly("can_leave", &WorldView::canLeave)
        .def_readonly("can_heal", &WorldView::canHeal);

    py::class_<IExplorationService>(m, "ExplorationService")
        .def("step", &IExplorationService::step, py::arg("state"), py::arg("direction"))
        .def("confirm", &IExplorationService::confirm, py::arg("state"))
        .def("view", &IExplorationService::view, py::arg("player"))
        .def("wild_battle", [](const IExplorationService&, py::object player, const py::object& wild) {
            std::vector<PokemonRef> list;
            if (py::isinstance<PokemonRef>(wild)) list.push_back(wild.cast<PokemonRef>());
            else list = wild.cast<std::vector<PokemonRef>>();
            player.cast<Player&>();
            const int count = static_cast<int>(list.size());
            return BattleSetupSpec{std::move(player), py::none(), std::move(list), std::max(1, count), "", ""};
        }, py::arg("player"), py::arg("wild"))
        .def("fly_to", [](const IExplorationService& self, Player& player, const std::string& map) {
            self.flyTo(player, map);
        }, py::arg("player"), py::arg("map"))
        .def("finish_wild", [](const IExplorationService& self, Player& player, BattleOutcome outcome,
                               const std::vector<PokemonRef>& foes) {
            std::vector<Pokemon> list;
            for (const PokemonRef& ref : foes) list.push_back(ref.get());
            self.finishWild(player, outcome, list);
        }, py::arg("player"), py::arg("outcome"), py::arg("foes"));
}

void bindSessions(py::module_& m) {
    py::class_<BattleFighter>(m, "BattleFighter")
        .def_readonly("side", &BattleFighter::side)
        .def_readonly("slot", &BattleFighter::slot)
        .def_readonly("species", &BattleFighter::species)
        .def_readonly("name", &BattleFighter::name)
        .def_readonly("level", &BattleFighter::level)
        .def_readonly("hp", &BattleFighter::hp)
        .def_readonly("max_hp", &BattleFighter::maxHp)
        .def_readonly("status", &BattleFighter::status)
        .def_readonly("fainted", &BattleFighter::fainted);

    py::enum_<BattleChange::Kind>(m, "BattleChangeKind")
        .value("ENTER", BattleChange::Kind::Enter)
        .value("LEAVE", BattleChange::Kind::Leave)
        .value("HEALTH", BattleChange::Kind::Health)
        .value("FAINT", BattleChange::Kind::Faint)
        .value("ATTACK", BattleChange::Kind::Attack);

    py::class_<BattleChange>(m, "BattleChange")
        .def_readonly("kind", &BattleChange::kind)
        .def_readonly("fighter", &BattleChange::fighter)
        .def_readonly("type_id", &BattleChange::typeId);

    py::class_<BattleStep>(m, "BattleStep")
        .def_readonly("message", &BattleStep::message)
        .def_readonly("change", &BattleStep::change);

    py::class_<BattleMoveOption>(m, "BattleMoveOption")
        .def_readonly("index", &BattleMoveOption::index)
        .def_readonly("name", &BattleMoveOption::name)
        .def_readonly("type_id", &BattleMoveOption::typeId)
        .def_readonly("type_name", &BattleMoveOption::typeName)
        .def_readonly("pp", &BattleMoveOption::pp)
        .def_readonly("max_pp", &BattleMoveOption::maxPp)
        .def_readonly("needs_target", &BattleMoveOption::needsTarget);

    py::class_<BattleMemberOption>(m, "BattleMemberOption")
        .def_readonly("index", &BattleMemberOption::index)
        .def_readonly("label", &BattleMemberOption::label)
        .def_readonly("detail", &BattleMemberOption::detail);

    py::class_<BattleItemOption>(m, "BattleItemOption")
        .def_readonly("id", &BattleItemOption::id)
        .def_readonly("name", &BattleItemOption::name)
        .def_readonly("count", &BattleItemOption::count)
        .def_readonly("ball", &BattleItemOption::ball)
        .def_readonly("targets", &BattleItemOption::targets);

    py::class_<BattleMenu>(m, "BattleMenu")
        .def_readonly("forced_switch", &BattleMenu::forcedSwitch)
        .def_readonly("slot", &BattleMenu::slot)
        .def_readonly("moves", &BattleMenu::moves)
        .def_readonly("bench", &BattleMenu::bench)
        .def_readonly("items", &BattleMenu::items)
        .def_readonly("can_run", &BattleMenu::canRun)
        .def_readonly("can_switch", &BattleMenu::canSwitch);

    py::class_<BattlePrompt>(m, "BattlePrompt")
        .def_readonly("menu", &BattlePrompt::menu)
        .def_readonly("fighters", &BattlePrompt::fighters);

    py::class_<BattleFinished>(m, "BattleFinished")
        .def_readonly("outcome", &BattleFinished::outcome)
        .def_readonly("error", &BattleFinished::error);

    py::class_<SessionHandle, std::shared_ptr<SessionHandle>>(m, "BattleSession")
        .def("poll", [](const SessionHandle& self) { return self.get().poll(); })
        .def("answer", [](const SessionHandle& self, BattleAction action) { self.get().answer(std::move(action)); }, py::arg("action"));

    py::class_<IBattleSessionService>(m, "BattleSessionService")
        .def("start", [](const IBattleSessionService& self, py::object player, const std::vector<PokemonRef>& foes,
                         py::function fight) {
            Player& trainee = player.cast<Player&>();
            std::vector<Pokemon> list;
            for (const PokemonRef& ref : foes) list.push_back(ref.get());
            auto held = std::make_shared<GilGuarded>(std::move(fight));
            BattleFight run = [held](IBattleController& controller, IBattleObserver& observer) {
                py::gil_scoped_acquire gil;
                const auto pilot = std::make_shared<NativeController>(controller);
                const auto sink = std::make_shared<NativeObserver>(observer);
                try {
                    const BattleOutcome outcome = held->get()(pilot, sink).cast<BattleOutcome>();
                    pilot->expire();
                    sink->expire();
                    return outcome;
                } catch (...) {
                    pilot->expire();
                    sink->expire();
                    throw;
                }
            };
            return std::make_shared<SessionHandle>(self.start(trainee, list, std::move(run)));
        }, py::arg("player"), py::arg("foes"), py::arg("fight"), py::keep_alive<0, 1>(), py::keep_alive<0, 2>())
        .def("wild", [](const IBattleSessionService& self, Player& player, const py::object& wild) {
            std::vector<PokemonRef> list;
            if (py::isinstance<PokemonRef>(wild)) list.push_back(wild.cast<PokemonRef>());
            else list = wild.cast<std::vector<PokemonRef>>();
            std::vector<Pokemon> foes;
            for (const PokemonRef& ref : list) foes.push_back(ref.get());
            return std::make_shared<SessionHandle>(self.wild(player, std::move(foes)));
        }, py::arg("player"), py::arg("wild"), py::keep_alive<0, 1>(), py::keep_alive<0, 2>())
        .def("trainer", [](const IBattleSessionService& self, Player& player, const std::string& id) {
            return std::make_shared<SessionHandle>(self.trainer(player, id));
        }, py::arg("player"), py::arg("trainer_id"), py::keep_alive<0, 1>(), py::keep_alive<0, 2>())
        .def("menu", [](const IBattleSessionService& self, const py::object& battle, std::size_t slot,
                        bool forcedSwitch) {
            return self.menu(battleOf(battle), slot, forcedSwitch);
        }, py::arg("battle"), py::arg("slot") = 0, py::arg("forced_switch") = false);
}

void bindSmallServices(py::module_& m) {
    py::class_<IEvolutionService>(m, "EvolutionService")
        .def("pending", &IEvolutionService::pending, py::arg("player"), py::arg("party_index"))
        .def("evolve", &IEvolutionService::evolve, py::arg("player"), py::arg("party_index"))
        .def("evolve_to", [](const IEvolutionService& self, Player& player, std::size_t index,
                             const std::string& species) { self.evolveTo(player, index, species); }, py::arg("player"), py::arg("index"), py::arg("species"));

    py::class_<IGiftService>(m, "GiftService")
        .def("give", [](const IGiftService& self, Player& player, const PokemonRef& pokemon) {
            return self.give(player, Pokemon(pokemon.get()));
        }, py::arg("player"), py::arg("pokemon"))
        .def("choose_starter", [](const IGiftService& self, Player& player, const PokemonRef& pokemon) {
            return self.chooseStarter(player, Pokemon(pokemon.get()));
        }, py::arg("player"), py::arg("pokemon"));

    py::class_<IFriendshipService>(m, "FriendshipService")
        .def("change", &IFriendshipService::change, py::arg("player"), py::arg("party_index"), py::arg("delta"));

    py::class_<IPokedexService>(m, "PokedexService")
        .def("register_seen", [](const IPokedexService& self, Player& player, const std::string& species) {
            self.registerSeen(player, species);
        }, py::arg("player"), py::arg("species"))
        .def("register_caught", [](const IPokedexService& self, Player& player, const std::string& species) {
            self.registerCaught(player, species);
        }, py::arg("player"), py::arg("species"))
        .def("seen_count", &IPokedexService::seenCount, py::arg("player"))
        .def("caught_count", &IPokedexService::caughtCount, py::arg("player"));

    py::class_<IObedienceService>(m, "ObedienceService")
        .def("level", &IObedienceService::level, py::arg("player"))
        .def("raise_level", &IObedienceService::raise, py::arg("player"), py::arg("level"))
        .def("obeys", [](const IObedienceService& self, const Player& player, const PokemonRef& pokemon) {
            return self.obeys(player, pokemon.get());
        }, py::arg("player"), py::arg("pokemon"));
}

}

void bindStatus(py::module_& m) {
    py::enum_<StatusPhase>(m, "StatusPhase")
        .value("BEFORE_FLINCH", StatusPhase::BeforeFlinch)
        .value("AFTER_FLINCH", StatusPhase::AfterFlinch);

    py::class_<StatusTurn>(m, "StatusTurn")
        .def(py::init([](bool acts, bool cure, std::string event) {
                 return StatusTurn{acts, cure, std::move(event)};
             }),
             py::arg("acts") = true, py::arg("cure") = false, py::arg("event") = "")
        .def_readwrite("acts", &StatusTurn::acts)
        .def_readwrite("cure", &StatusTurn::cure)
        .def_readwrite("event", &StatusTurn::event);

    py::class_<StatusCounter>(m, "StatusCounter")
        .def(py::init<int>(), py::arg("value") = 0)
        .def_readwrite("value", &StatusCounter::value);

    py::class_<IStatusRegistry>(m, "StatusRegistry")
        .def("add", [](IStatusRegistry& self, py::object effect) {
            self.add(std::make_unique<PyStatusEffect>(std::move(effect)));
        }, py::arg("effect"))
        .def("replace", [](IStatusRegistry& self, py::object effect) {
            self.replace(std::make_unique<PyStatusEffect>(std::move(effect)));
        }, py::arg("effect"))
        .def("has", [](const IStatusRegistry& self, const std::string& id) { return self.has(id); }, py::arg("id"))
        .def("missing", &IStatusRegistry::missing);
}

void bindFlow(py::module_& m) {
    bindExploration(m);
    bindSessions(m);
    bindSmallServices(m);
}

}
