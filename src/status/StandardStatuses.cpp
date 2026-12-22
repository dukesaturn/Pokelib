#include "pokelib/status/StandardStatuses.hpp"

namespace pokelib {

void registerStandardStatuses(IStatusRegistry& registry) {
    registry.add(std::make_unique<BurnStatusEffect>());
    registry.add(std::make_unique<FreezeStatusEffect>());
    registry.add(std::make_unique<ParalysisStatusEffect>());
    registry.add(std::make_unique<PoisonStatusEffect>());
    registry.add(std::make_unique<BadPoisonStatusEffect>());
    registry.add(std::make_unique<SleepStatusEffect>());
}

}
