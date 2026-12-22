#pragma once

#include <array>
#include <optional>
#include <string_view>

namespace pokelib {

enum class Stat { Hp, Attack, Defense, SpAttack, SpDefense, Speed };

inline constexpr std::size_t kStatCount = 6;

template <typename T>
using StatArray = std::array<T, kStatCount>;

constexpr std::size_t index(Stat s) noexcept { return static_cast<std::size_t>(s); }

std::string_view statId(Stat s) noexcept;
std::optional<Stat> statFromId(std::string_view id) noexcept;

enum class StageStat { Attack, Defense, SpAttack, SpDefense, Speed, Accuracy, Evasion };

inline constexpr std::size_t kStageStatCount = 7;

std::string_view stageStatId(StageStat s) noexcept;
std::optional<StageStat> stageStatFromId(std::string_view id) noexcept;

}
