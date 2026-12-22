#include "pokelib/model/Stats.hpp"

namespace pokelib {

namespace {
constexpr std::array<std::string_view, kStatCount> kIds{"hp",        "attack",    "defense",
                                                         "spAttack", "spDefense", "speed"};

constexpr std::array<std::string_view, kStageStatCount> kStageIds{
    "attack", "defense", "spAttack", "spDefense", "speed", "accuracy", "evasion"};
}

std::string_view statId(Stat s) noexcept { return kIds[index(s)]; }

std::optional<Stat> statFromId(std::string_view id) noexcept {
    for (std::size_t i = 0; i < kStatCount; ++i)
        if (kIds[i] == id) return static_cast<Stat>(i);
    return std::nullopt;
}

std::string_view stageStatId(StageStat s) noexcept { return kStageIds[static_cast<std::size_t>(s)]; }

std::optional<StageStat> stageStatFromId(std::string_view id) noexcept {
    for (std::size_t i = 0; i < kStageStatCount; ++i)
        if (kStageIds[i] == id) return static_cast<StageStat>(i);
    return std::nullopt;
}

}
