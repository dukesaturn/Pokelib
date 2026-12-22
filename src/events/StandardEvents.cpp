#include "pokelib/events/StandardEvents.hpp"

#include <memory>


namespace pokelib {

void registerStandardEvents(IEventService& events) {
    events.add(std::make_unique<HealPartyEvent>());
    events.add(std::make_unique<NewGameEvent>());
    events.add(std::make_unique<DefeatEvent>());
    events.add(std::make_unique<VictoryEvent>());
    events.add(std::make_unique<HallOfFameEvent>());
    events.add(std::make_unique<WildVictoryEvent>());
    events.add(std::make_unique<CaughtEvent>());
    events.add(std::make_unique<FledEvent>());
    events.add(std::make_unique<LevelUpEvent>());
    events.add(std::make_unique<StepTakenEvent>());
    events.add(std::make_unique<PokemonFaintedEvent>());
    events.add(std::make_unique<EvolutionEvent>());
    events.add(std::make_unique<MapEnterEvent>());
    events.add(std::make_unique<MapExitEvent>());
    events.add(std::make_unique<BuildingEnterEvent>());
    events.add(std::make_unique<BuildingExitEvent>());
    events.add(std::make_unique<TalkEvent>());
    events.add(std::make_unique<StatusAppliedEvent>());
    events.add(std::make_unique<StatusCuredEvent>());
    events.add(std::make_unique<ItemFoundEvent>());
    events.add(std::make_unique<ShinyFoundEvent>());
    events.add(std::make_unique<ShopBoughtEvent>());
    events.add(std::make_unique<ShopSoldEvent>());
    events.add(std::make_unique<QuestStartedEvent>());
    events.add(std::make_unique<QuestCompletedEvent>());
    events.add(std::make_unique<TradeCompletedEvent>());
    events.add(std::make_unique<TimeOfDayChangedEvent>());
    events.add(std::make_unique<MoveLearnRequestedEvent>());
    events.add(std::make_unique<GameLoadedEvent>());
    events.add(std::make_unique<GameSavedEvent>());
    events.add(std::make_unique<StoryFlagSetEvent>());
    events.add(std::make_unique<FieldMoveUsedEvent>());
    events.add(std::make_unique<FlyToEvent>());
    events.add(std::make_unique<PcDepositEvent>());
    events.add(std::make_unique<PcWithdrawEvent>());
    events.add(std::make_unique<PcOpenedEvent>());
    events.add(std::make_unique<PokemonReceivedEvent>());
    events.add(std::make_unique<StarterChosenEvent>());
    events.add(std::make_unique<ItemUsedEvent>());
    events.add(std::make_unique<EggHatchedEvent>());
    events.add(std::make_unique<CenterHealedEvent>());
    events.add(std::make_unique<BadgeEarnedEvent>());
    events.add(std::make_unique<TrainerChallengedEvent>());
    events.add(std::make_unique<LevelCapReachedEvent>());
    events.add(std::make_unique<FriendshipChangedEvent>());
    events.add(std::make_unique<GameWonEvent>());
}

}
