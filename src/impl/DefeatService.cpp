#include <algorithm>

#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class DefeatService final : public IDefeatService {
public:
    explicit DefeatService(IEventService& events) : events_(events) {}

    DefeatResult handleDefeat(Player& player) const override {
        const int before = player.money();
        events_.run(player, "defeat");
        DefeatResult result;
        result.moneyLost = std::max(0, before - player.money());
        result.destination = player.location();
        result.atLastCenter = player.lastCenter() && *player.lastCenter() == result.destination;
        return result;
    }

    std::optional<DefeatResult> resolve(Player& player, BattleOutcome outcome) const override {
        if (outcome != BattleOutcome::Lost) return std::nullopt;
        return handleDefeat(player);
    }

private:
    IEventService& events_;
};

}
}

std::unique_ptr<IDefeatService> createDefeatService(IEventService& events) {
    return std::make_unique<impl::DefeatService>(events);
}

}
