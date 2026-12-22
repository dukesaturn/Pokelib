#pragma once

#include <map>
#include <string>
#include <string_view>
#include <variant>

namespace pokelib {

class ILocalizationService;

class BattleEvent {
public:
    using Value = std::variant<int, std::string>;
    using Params = std::map<std::string, Value, std::less<>>;

    explicit BattleEvent(std::string key) : key_(std::move(key)) {}

    const std::string& key() const noexcept { return key_; }
    const Params& params() const noexcept { return params_; }

    BattleEvent& with(std::string name, int value);
    BattleEvent& with(std::string name, std::string_view value);

    bool has(std::string_view name) const;
    int number(std::string_view name) const;
    const std::string& text(std::string_view name) const;

private:
    std::string key_;
    Params params_;
};

std::string describeBattleEvent(const BattleEvent& event, const ILocalizationService& localization);

}
