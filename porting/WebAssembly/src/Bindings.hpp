#pragma once

#include <memory>
#include <utility>

#include <emscripten/bind.h>

#include "Convert.hpp"
#include "pokelib/version.hpp"

namespace pokejs {

using Game = std::shared_ptr<IGameContext>;

struct GameHandle {
    Game game;
};

template <typename T>
struct Ref {
    Game game;
    std::shared_ptr<T> ptr;
    T& get() const { return *ptr; }
};

template <typename T>
struct Service {
    Game game;
    std::reference_wrapper<T> service;
    T& get() const { return service.get(); }
};

class PokemonHandle {
public:
    PokemonHandle(Game game, std::function<Pokemon&()> resolve)
        : game_(std::move(game)), resolve_(std::move(resolve)) {}
    Pokemon& get() const { return resolve_(); }
    const Game& game() const { return game_; }

private:
    Game game_;
    std::function<Pokemon&()> resolve_;
};

struct TrainerHandle {
    Game game;
    std::shared_ptr<Trainer> trainer;
};

struct PlayerHandle : TrainerHandle {
    PlayerHandle(Game owner, std::shared_ptr<Player> value) : TrainerHandle{std::move(owner), value}, player(value) {}
    std::shared_ptr<Player> player;
    Player& get() const { return *player; }
};

struct NpcHandle : TrainerHandle {
    NpcHandle(Game owner, std::shared_ptr<Npc> value) : TrainerHandle{std::move(owner), value}, npc(value) {}
    std::shared_ptr<Npc> npc;
    Npc& get() const { return *npc; }
};

struct NativeAi {
    Game game;
    std::shared_ptr<IBattleAI> ai;
};

struct NativeController {
    Game game;
    std::shared_ptr<IBattleController> controller;
};

class BattleHandle {
public:
    BattleHandle(Game game, const Battle& battle) : game_(std::move(game)), battle_(std::cref(battle)) {}
    const Battle& get() const {
        if (!battle_) throw std::runtime_error("the battle is only available during the callback that received it");
        return battle_->get();
    }
    const Game& game() const { return game_; }
    void expire() { battle_.reset(); }

private:
    Game game_;
    std::optional<std::reference_wrapper<const Battle>> battle_;
};

std::shared_ptr<PokemonHandle> ownedPokemon(Game game, Pokemon pokemon);
std::shared_ptr<PokemonHandle> maybePokemon(const Game& game, std::optional<Pokemon> pokemon);
std::shared_ptr<PokemonHandle> partySlot(Game game, std::shared_ptr<Trainer> trainer, std::size_t index);
val pokemonList(const Game& game, const std::vector<Pokemon>& list);

val runWithController(const Game& game, const val& controller, const val& observer,
                      const std::function<BattleOutcome(IBattleController&, IBattleObserver&)>& run);

template <typename T>
emscripten::class_<T> handleClass(const char* name) {
    emscripten::class_<T> out(name);
    out.template smart_ptr<std::shared_ptr<T>>(name);
    return out;
}

}
