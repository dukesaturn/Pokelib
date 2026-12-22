#include "pokelib/model/Gender.hpp"

#include "pokelib/model/SpeciesData.hpp"

namespace pokelib {

std::string_view genderId(Gender gender) noexcept {
    switch (gender) {
    case Gender::Male: return "male";
    case Gender::Female: return "female";
    case Gender::Genderless: return "genderless";
    }
    return "genderless";
}

std::optional<Gender> genderFromId(std::string_view id) noexcept {
    if (id == "male") return Gender::Male;
    if (id == "female") return Gender::Female;
    if (id == "genderless") return Gender::Genderless;
    return std::nullopt;
}

Gender genderFromRoll(const SpeciesData& species, int roll) {
    if (!species.malePercent) return Gender::Genderless;
    return roll < static_cast<int>(*species.malePercent * 10.0) ? Gender::Male : Gender::Female;
}

bool speciesAllowsGender(const SpeciesData& species, Gender gender) {
    if (!species.malePercent) return gender == Gender::Genderless;
    if (gender == Gender::Genderless) return false;
    if (gender == Gender::Male) return *species.malePercent > 0.0;
    return *species.malePercent < 100.0;
}

}
