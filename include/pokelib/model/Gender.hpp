#pragma once

#include <optional>
#include <string_view>

namespace pokelib {

struct SpeciesData;

enum class Gender { Male, Female, Genderless };

std::string_view genderId(Gender gender) noexcept;
std::optional<Gender> genderFromId(std::string_view id) noexcept;

Gender genderFromRoll(const SpeciesData& species, int roll);
bool speciesAllowsGender(const SpeciesData& species, Gender gender);

}
