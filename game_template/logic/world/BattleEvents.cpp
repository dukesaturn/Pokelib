#include "logic/world/BattleEvents.hpp"

#include <memory>
#include <string>
#include <utility>

#include "pokelib/events/CaughtEvent.hpp"
#include "pokelib/events/FledEvent.hpp"
#include "pokelib/events/VictoryEvent.hpp"
#include "pokelib/events/WildVictoryEvent.hpp"

namespace game::logic {
namespace {

class TrainerBeaten final : public pokelib::IGameEvent {
public:
    std::string id() const override { return pokelib::VictoryEvent::kId; }

    void run(pokelib::EventContext& context) override {
        auto& game = context.game;
        auto& player = context.player;
        const auto placement = game.world().currentMap(player).findTrainer(context.subject);
        if (!placement) return;
        game.story().set(player, game.story().defeatedFlag(context.subject));
        for (const auto& flag : placement->get().setsFlags) game.story().set(player, flag);
        const std::string& badge = placement->get().badge;
        if (badge.empty() || player.hasBadge(badge)) return;
        player.addBadge(badge);
        game.events().run(player, "badge_earned",
                          pokelib::EventPayload{badge, pokelib::kNoPartyIndex,
                                                game.data().trainer(context.subject).obedienceLevel});
    }
};

class Quiet final : public pokelib::IGameEvent {
public:
    explicit Quiet(std::string id) : id_(std::move(id)) {}
    std::string id() const override { return id_; }
    void run(pokelib::EventContext&) override {}

private:
    std::string id_;
};

}

void replaceBattleEvents(pokelib::IGameContext& context) {
    auto& events = context.events();
    events.replace(std::make_unique<TrainerBeaten>());
    events.replace(std::make_unique<Quiet>(pokelib::WildVictoryEvent::kId));
    events.replace(std::make_unique<Quiet>(pokelib::CaughtEvent::kId));
    events.replace(std::make_unique<Quiet>(pokelib::FledEvent::kId));
}

}
