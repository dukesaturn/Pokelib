#pragma once

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <pybind11/functional.h>
#include <pybind11/operators.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/stl/filesystem.h>

#include "pokelib/Services.hpp"
#include "pokelib/version.hpp"

namespace pokepy {

namespace py = pybind11;
using namespace pokelib;

class PokemonRef {
public:
    static PokemonRef owned(Pokemon pokemon, py::object owner) {
        auto held = std::make_shared<Pokemon>(std::move(pokemon));
        return PokemonRef([held]() -> Pokemon& { return *held; }, std::move(owner));
    }
    static PokemonRef partySlot(Trainer& trainer, std::size_t index, py::object owner) {
        PokemonRef ref([&trainer, index]() -> Pokemon& {
            if (index >= trainer.party().size()) throw py::index_error("party slot is empty");
            return trainer.partyMember(index);
        }, std::move(owner));
        ref.get();
        return ref;
    }
    Pokemon& get() const { return resolve_(); }
    const py::object& owner() const { return owner_; }

private:
    PokemonRef(std::function<Pokemon&()> resolve, py::object owner)
        : resolve_(std::move(resolve)), owner_(std::move(owner)) {}
    std::function<Pokemon&()> resolve_;
    py::object owner_;
};

class GilGuarded {
public:
    explicit GilGuarded(py::object object) : object_(std::move(object)) {}
    GilGuarded(const GilGuarded&) = delete;
    GilGuarded& operator=(const GilGuarded&) = delete;
    ~GilGuarded() {
        py::gil_scoped_acquire gil;
        py::object dropped = std::move(object_);
    }
    const py::object& get() const { return object_; }

private:
    py::object object_;
};

struct BattleSetupSpec {
    py::object player;
    py::object npc;
    std::vector<PokemonRef> wild;
    std::optional<int> activePerSide;
    std::string weather;
    std::string terrain;

    BattleSetup build() const {
        BattleSetup setup = makeBase();
        if (activePerSide) setup = std::move(setup).withActivePerSide(*activePerSide);
        if (!weather.empty()) setup = std::move(setup).withWeather(weather);
        if (!terrain.empty()) setup = std::move(setup).withTerrain(terrain);
        return setup;
    }

private:
    BattleSetup makeBase() const {
        Player& trainee = player.cast<Player&>();
        if (!npc.is_none()) return BattleSetup::againstTrainer(trainee, npc.cast<Npc&>());
        std::vector<Pokemon> list;
        for (const PokemonRef& ref : wild) list.push_back(ref.get());
        return BattleSetup::againstWild(trainee, std::move(list));
    }
};

inline py::object wrap(std::optional<Pokemon> pokemon, py::object owner) {
    if (!pokemon) return py::none();
    return py::cast(PokemonRef::owned(std::move(*pokemon), std::move(owner)));
}

inline std::vector<PokemonRef> wrapAll(const std::vector<Pokemon>& list, const py::object& owner) {
    std::vector<PokemonRef> out;
    out.reserve(list.size());
    for (const Pokemon& pokemon : list) out.push_back(PokemonRef::owned(pokemon, owner));
    return out;
}

template <typename T>
py::object optionalRef(const OptionalRef<const T>& ref, py::handle parent) {
    if (!ref) return py::none();
    return py::cast(ref->get(), py::return_value_policy::reference_internal, parent);
}

void bindStatus(py::module_& m);
void bindData(py::module_& m);
void bindModel(py::module_& m);
void bindBattle(py::module_& m);
void bindServices(py::module_& m);
void bindFlow(py::module_& m);
const Battle& battleOf(const py::object& battle);

BattleOutcome runWithController(const py::object& controller, const py::object& observer, const py::object& owner,
                                const std::function<BattleOutcome(IBattleController&, IBattleObserver&)>& run);
BattleAiFactory makeAiFactory(py::function factory);
py::object nativeAi(std::unique_ptr<IBattleAI> ai);
py::object nativeController(std::unique_ptr<IBattleAI> ai);

class NativeController {
public:
    explicit NativeController(std::shared_ptr<IBattleController> owned) : owned_(std::move(owned)) {}
    explicit NativeController(IBattleController& borrowed) : borrowed_(std::ref(borrowed)) {}
    IBattleController& get() const {
        if (owned_) return *owned_;
        if (!borrowed_) throw std::runtime_error("the controller is only available during the fight that received it");
        return borrowed_->get();
    }
    void expire() { borrowed_.reset(); }

private:
    std::shared_ptr<IBattleController> owned_;
    std::optional<std::reference_wrapper<IBattleController>> borrowed_;
};

class NativeObserver {
public:
    explicit NativeObserver(IBattleObserver& borrowed) : borrowed_(std::ref(borrowed)) {}
    IBattleObserver& get() const {
        if (!borrowed_) throw std::runtime_error("the observer is only available during the fight that received it");
        return borrowed_->get();
    }
    void expire() { borrowed_.reset(); }

private:
    std::optional<std::reference_wrapper<IBattleObserver>> borrowed_;
};

}
