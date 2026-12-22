#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class InteractionService final : public IInteractionService {
public:
    InteractionService(const IWorldService& world, const IStoryService& story, IEventService& events)
        : world_(world), story_(story), events_(events) {}

    InteractionResult interact(Player& player, Direction direction) const override {
        if (const auto building = world_.currentBuilding(player); building && !building->get().hasInterior())
            return {};
        const MapData& map = world_.currentMap(player);
        const Position target = player.location().position.step(direction);
        if (!map.inBounds(target)) return {};

        if (const auto talker = map.talkerAt(target); talker && story_.satisfied(player, talker->get().conditions)) {
            for (const auto& flag : talker->get().setsFlags) player.setFlag(flag);
            InteractionResult result;
            result.kind = InteractionKind::Talk;
            result.id = talker->get().id;
            result.textKey = talker->get().textKey;
            return result;
        }

        if (const auto pickup = map.pickupAt(target);
            pickup && !player.hasFlag(pickupFlag(map.id, pickup->get().id)) &&
            story_.satisfied(player, pickup->get().conditions)) {
            const PickupPlacement& placement = pickup->get();
            InteractionResult result;
            result.id = placement.id;
            result.itemId = placement.itemId;
            result.quantity = placement.quantity;
            if (!player.bag().canAdd(placement.itemId, placement.quantity) &&
                !player.pcItems().canAdd(placement.itemId, placement.quantity)) {
                result.kind = InteractionKind::PickupBagFull;
                return result;
            }
            const int inPc = player.pcItems().count(placement.itemId);
            player.setFlag(pickupFlag(map.id, placement.id));
            events_.run(player, "item_found", EventPayload{placement.itemId, kNoPartyIndex, placement.quantity});
            result.kind = player.pcItems().count(placement.itemId) > inPc ? InteractionKind::PickupToPc
                                                                          : InteractionKind::Pickup;
            return result;
        }

        if (const auto eventId = events_.onInteract(player, direction)) {
            InteractionResult result;
            result.kind = InteractionKind::Event;
            result.eventId = *eventId;
            return result;
        }
        return {};
    }

private:
    const IWorldService& world_;
    const IStoryService& story_;
    IEventService& events_;
};

}
}

std::unique_ptr<IInteractionService> createInteractionService(const IWorldService& world, const IStoryService& story,
                                                              IEventService& events) {
    return std::make_unique<impl::InteractionService>(world, story, events);
}

}
