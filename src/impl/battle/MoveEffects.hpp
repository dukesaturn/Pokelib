#pragma once

#include <functional>
#include <vector>

#include "pokelib/interfaces/IDataRepository.hpp"
#include "pokelib/interfaces/IRandom.hpp"
#include "pokelib/model/Battle.hpp"

namespace pokelib {

struct HitPlan {
    int minHits = 1;
    int maxHits = 1;
    int criticalStage = 0;
    int fixedDamage = 0;
    bool fixedEqualsLevel = false;
    bool oneHitKo = false;
};

struct EffectContext {
    const IDataRepository& data;
    IRandom& random;
    Battle& battle;
    BattlePosition user;
    BattlePosition target;
    const MoveData& move;
    int damageDealt;
    bool damagingMove;
    bool targetMovesLater;
    std::vector<BattleEvent>& events;
    const std::function<void(const MoveData&)>& callMove;
};

class IMoveEffectHandler {
public:
    virtual ~IMoveEffectHandler() = default;

    virtual void plan(const MoveEffect&, HitPlan&) const {}
    virtual void apply(const MoveEffect&, EffectContext&) const {}
};

const IMoveEffectHandler& moveEffectHandler(const MoveEffect& effect);

void changeStatStage(const IDataRepository& data, Battle& battle, std::vector<BattleEvent>& events,
                     BattlePosition side, StageStat stat, int delta);

}
