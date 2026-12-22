#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class FriendshipService final : public IFriendshipService {
public:
    explicit FriendshipService(IEventService& events) : events_(events) {}

    int change(Player& player, std::size_t partyIndex, int delta) const override {
        if (partyIndex >= player.party().size()) throw WorldError("there is no Pokemon at that position");
        Pokemon& pokemon = player.partyMember(partyIndex);
        const int before = pokemon.friendship();
        pokemon.changeFriendship(delta);
        if (pokemon.friendship() != before) events_.run(player, "friendship_changed", pokemon.species().id, partyIndex);
        return pokemon.friendship();
    }

private:
    IEventService& events_;
};

}
}

std::unique_ptr<IFriendshipService> createFriendshipService(IEventService& events) {
    return std::make_unique<impl::FriendshipService>(events);
}

}
