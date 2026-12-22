#pragma once

#include "pokelib/interfaces/IStatusEffect.hpp"
#include "pokelib/status/BadPoisonStatusEffect.hpp"
#include "pokelib/status/BurnStatusEffect.hpp"
#include "pokelib/status/FreezeStatusEffect.hpp"
#include "pokelib/status/ParalysisStatusEffect.hpp"
#include "pokelib/status/PoisonStatusEffect.hpp"
#include "pokelib/status/SleepStatusEffect.hpp"

namespace pokelib {

void registerStandardStatuses(IStatusRegistry& registry);

}
