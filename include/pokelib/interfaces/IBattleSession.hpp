#pragma once

#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include "pokelib/interfaces/IBattleController.hpp"
#include "pokelib/model/Battle.hpp"
#include "pokelib/model/BattleAction.hpp"
#include "pokelib/model/Pokemon.hpp"

namespace pokelib {

struct BattleFighter {
    int side = 0;
    int slot = 0;
    std::string species;
    std::string name;
    int level = 1;
    int hp = 0;
    int maxHp = 1;
    std::string status;
    bool fainted = false;
};

struct BattleChange {
    enum class Kind { Enter, Leave, Health, Faint, Attack };
    Kind kind = Kind::Health;
    BattleFighter fighter;
    std::string typeId;
};

struct BattleStep {
    std::string message;
    std::optional<BattleChange> change;
};

struct BattleMoveOption {
    std::size_t index = 0;
    std::string name;
    std::string typeId;
    std::string typeName;
    int pp = 0;
    int maxPp = 0;
    bool needsTarget = false;
};

struct BattleMemberOption {
    std::size_t index = 0;
    std::string label;
    std::string detail;
};

struct BattleItemOption {
    std::string id;
    std::string name;
    int count = 0;
    bool ball = false;
    std::vector<BattleMemberOption> targets;
};

struct BattleMenu {
    bool forcedSwitch = false;
    int slot = 0;
    std::vector<BattleMoveOption> moves;
    std::vector<BattleMemberOption> bench;
    std::vector<BattleItemOption> items;
    bool canRun = false;
    bool canSwitch = true;
};

struct BattlePrompt {
    BattleMenu menu;
    std::vector<BattleFighter> fighters;
};

struct BattleFinished {
    BattleOutcome outcome = BattleOutcome::None;
    std::string error;
};

using BattleUpdate = std::variant<BattleStep, BattlePrompt, BattleFinished>;

using BattleFight = std::function<BattleOutcome(IBattleController&, IBattleObserver&)>;

class IBattleSession {
public:
    virtual ~IBattleSession() = default;

    virtual std::optional<BattleUpdate> poll() = 0;
    virtual void answer(BattleAction action) = 0;
};

class IBattleSessionService {
public:
    virtual ~IBattleSessionService() = default;

    virtual std::unique_ptr<IBattleSession> start(const Player& player, const std::vector<Pokemon>& foes,
                                                  BattleFight fight) const = 0;
    virtual std::unique_ptr<IBattleSession> wild(Player& player, std::vector<Pokemon> wild) const = 0;
    virtual std::unique_ptr<IBattleSession> trainer(Player& player, std::string trainerId) const = 0;

    virtual BattleMenu menu(const Battle& battle, std::size_t slot, bool forcedSwitch) const = 0;
};

}
