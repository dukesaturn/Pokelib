#include "pokelib/model/BattleEvent.hpp"

#include <array>
#include <stdexcept>
#include <utility>

#include "pokelib/interfaces/ILocalizationService.hpp"

namespace pokelib {

BattleEvent& BattleEvent::with(std::string name, int value) {
    params_.insert_or_assign(std::move(name), value);
    return *this;
}

BattleEvent& BattleEvent::with(std::string name, std::string_view value) {
    params_.insert_or_assign(std::move(name), std::string(value));
    return *this;
}

bool BattleEvent::has(std::string_view name) const { return params_.find(name) != params_.end(); }

int BattleEvent::number(std::string_view name) const {
    auto it = params_.find(name);
    if (it == params_.end()) throw std::out_of_range("missing event parameter: " + std::string(name));
    return std::get<int>(it->second);
}

const std::string& BattleEvent::text(std::string_view name) const {
    auto it = params_.find(name);
    if (it == params_.end()) throw std::out_of_range("missing event parameter: " + std::string(name));
    return std::get<std::string>(it->second);
}

namespace {

constexpr std::array<std::pair<std::string_view, std::string_view>, 8> kTranslated{{
    {"category", "move_category."},
    {"move", "move."},
    {"status", "status."},
    {"stat", "stat."},
    {"item", "item."},
    {"newSpecies", "species."},
    {"weather", "weather."},
    {"ability", "ability."},
}};

std::string translateText(const ILocalizationService& loc, const std::string& name,
                          const std::string& value) {
    for (const auto& [param, prefix] : kTranslated)
        if (name == param) return loc.text(std::string(prefix) + value);
    if (name == "trainer") return loc.text(value);
    return value;
}

}

std::string describeBattleEvent(const BattleEvent& event, const ILocalizationService& loc) {
    TextParams params;
    for (const auto& [name, value] : event.params()) {
        if (std::holds_alternative<int>(value))
            params.emplace_back(name, std::to_string(std::get<int>(value)));
        else
            params.emplace_back(name, translateText(loc, name, std::get<std::string>(value)));
    }
    if (event.has("species")) {
        const std::string& nickname = event.has("nickname") ? event.text("nickname") : std::string();
        const std::string name =
            nickname.empty() ? loc.text("species." + event.text("species")) : nickname;
        std::string subject = name;
        if (event.has("side"))
            subject = loc.text(event.number("side") == 1 ? "battle.subject.foe" : "battle.subject.ally",
                               {{"name", name}});
        params.emplace_back("pokemon", subject);
    }
    if (event.has("side") && !event.has("species"))
        params.emplace_back("team", loc.text(event.number("side") == 1 ? "battle.team.foe" : "battle.team.ally"));
    return loc.text("battle." + event.key(), params);
}

}
