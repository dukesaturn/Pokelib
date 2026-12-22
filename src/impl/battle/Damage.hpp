#pragma once

#include <optional>
#include <vector>

#include "pokelib/interfaces/IDataRepository.hpp"
#include "pokelib/model/Battle.hpp"

namespace pokelib {

struct DamageOptions {
    bool critical = false;
    int rollPercent = 100;
    bool spread = false;
};

inline bool isDamaging(const MoveData& move) {
    if (move.category == MoveCategory::Status) return false;
    if (move.power > 0) return true;
    for (const MoveEffect& effect : move.effects)
        if (std::holds_alternative<FixedDamageEffect>(effect) || std::holds_alternative<OneHitKoEffect>(effect))
            return true;
    return false;
}

int stagedValue(int value, int stage);
int accuracyPercent(int baseAccuracy, int accuracyStage, int evasionStage, int stageLimit);
double typeMultiplier(const IDataRepository& data, const MoveData& move, const Pokemon& defender);
int effectiveSpeed(const IDataRepository& data, const Battle& battle, BattlePosition position);
bool isGrounded(const IDataRepository& data, const Pokemon& pokemon);
std::vector<BattlePosition> moveTargets(const Battle& battle, BattlePosition user, const MoveData& move,
                                        std::optional<BattlePosition> chosen);
std::vector<std::size_t> benchIndexes(const Battle& battle, std::size_t side);
int computeDamage(const IDataRepository& data, const Battle& battle, BattlePosition attacker,
                  BattlePosition defender, const MoveData& move, DamageOptions options);
int computeDamage(const IDataRepository& data, const Battle& battle, std::size_t attackerSide,
                  const MoveData& move, DamageOptions options);

}
