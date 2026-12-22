#include <functional>
#include <stdexcept>

#include "Components.hpp"
#include "battle/BattleAccess.hpp"
#include "battle/BattleStepper.hpp"

namespace pokelib {
namespace impl {
namespace {

constexpr int kMaxConsecutiveInvalidActions = 8;

class AiController final : public IBattleController {
public:
    explicit AiController(std::unique_ptr<IBattleAI> ai) : ai_(std::move(ai)) {}

    BattleAction chooseAction(const Battle& battle) override {
        return ai_->chooseAction(battle, 0, battle.actingSlot());
    }
    std::size_t chooseSwitch(const Battle& battle) override { return ai_->chooseSwitch(battle, 0); }

private:
    std::unique_ptr<IBattleAI> ai_;
};

class BattleRunner final : public IBattleEngine {
public:
    BattleRunner(std::unique_ptr<IBattleStepper> stepper, BattleEventHook hook)
        : stepper_(std::move(stepper)), hook_(std::move(hook)) {}

    BattleOutcome run(BattleSetup setup, IBattleController& controller,
                      IBattleObserver& observer) const override {
        Player& player = setup.player();
        Battle battle = stepper_->start(std::move(setup));
        for (const BattleEvent& event : battle.log()) observer.onEvent(event);

        int invalidActions = 0;
        while (!battle.finished()) {
            std::vector<BattleAction> actions;
            if (battle.state() == BattleState::AwaitingSwitch) {
                BattleAccess::actingSlot(battle) = *battle.pendingSwitchSlot();
                actions.push_back(BattleAction::switchTo(controller.chooseSwitch(battle)));
            } else {
                for (std::size_t slot = 0; slot < battle.activeCount(0); ++slot) {
                    BattleAccess::actingSlot(battle) = slot;
                    BattleAction action = controller.chooseAction(battle);
                    action.slot = slot;
                    actions.push_back(std::move(action));
                }
            }
            std::vector<BattleEvent> events;
            try {
                events = stepper_->submitAll(battle, actions);
            } catch (const std::invalid_argument&) {
                if (++invalidActions >= kMaxConsecutiveInvalidActions)
                    throw std::runtime_error("the battle controller keeps returning invalid actions");
                continue;
            }
            invalidActions = 0;
            for (const BattleEvent& event : events) observer.onEvent(event);
            for (const BattleEvent& event : events)
                if (hook_) hook_(player, event);
        }
        return battle.outcome();
    }

private:
    std::unique_ptr<IBattleStepper> stepper_;
    BattleEventHook hook_;
};

}
}

std::unique_ptr<IBattleController> createAiController(std::unique_ptr<IBattleAI> ai) {
    return std::make_unique<impl::AiController>(std::move(ai));
}

std::unique_ptr<IBattleEngine> createBattleEngine(const IDataRepository& data, IRandom& random,
                                                  const IItemService& items,
                                                  const IBattleAIRegistry& ais, BattleEventHook hook) {
    return std::make_unique<impl::BattleRunner>(createBattleStepper(data, random, items, ais), std::move(hook));
}

}
