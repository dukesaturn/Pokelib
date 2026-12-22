#include <map>
#include <stdexcept>

#include "Components.hpp"

namespace pokelib {

namespace {

class InertStatusEffect final : public IStatusEffect {
public:
    std::string id() const override { return "none"; }
};

class StatusRegistry final : public IStatusRegistry {
public:
    explicit StatusRegistry(const BattleConfig& config) : config_(config) {}

    void add(std::unique_ptr<IStatusEffect> effect) override {
        const std::string id = checked(effect);
        if (effects_.contains(id)) throw std::invalid_argument("status effect '" + id + "' is already registered");
        effects_.emplace(id, std::move(effect));
    }

    void replace(std::unique_ptr<IStatusEffect> effect) override {
        const std::string id = checked(effect);
        effects_[id] = std::move(effect);
    }

    bool has(std::string_view id) const override { return effects_.find(id) != effects_.end(); }

    const IStatusEffect& effect(const Status& status) const override {
        const auto it = effects_.find(std::string_view(status.id()));
        return it == effects_.end() ? static_cast<const IStatusEffect&>(inert_) : *it->second;
    }

    std::vector<std::string> missing() const override {
        std::vector<std::string> result;
        for (const char* standard : {"burn", "freeze", "paralysis", "poison", "badPoison", "sleep"})
            if (!has(standard)) result.emplace_back(standard);
        for (const std::string& custom : config_.customStatuses)
            if (!has(custom)) result.push_back(custom);
        return result;
    }

private:
    std::string checked(const std::unique_ptr<IStatusEffect>& effect) const {
        if (!effect) throw std::invalid_argument("a status effect is needed");
        const std::string id = effect->id();
        const auto status = config_.findStatus(id);
        if (!status || status->isNone())
            throw std::invalid_argument("status '" + id + "' is not declared: add it to customStatuses in battle.json");
        return id;
    }

    const BattleConfig& config_;
    InertStatusEffect inert_;
    std::map<std::string, std::unique_ptr<IStatusEffect>, std::less<>> effects_;
};

}

std::unique_ptr<IStatusRegistry> createStatusRegistry(const BattleConfig& config) {
    return std::make_unique<StatusRegistry>(config);
}

}
