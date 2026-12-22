#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class GiftService final : public IGiftService {
public:
    explicit GiftService(IEventService& events) : events_(events) {}

    ReceiveDestination give(Player& player, Pokemon pokemon) const override {
        const std::string species = pokemon.species().id;
        const ReceiveDestination destination = player.receivePokemon(std::move(pokemon));
        events_.run(player, "pokemon_received", species);
        return destination;
    }

    ReceiveDestination chooseStarter(Player& player, Pokemon pokemon) const override {
        const std::string species = pokemon.species().id;
        const ReceiveDestination destination = give(player, std::move(pokemon));
        events_.run(player, "starter_chosen", species);
        return destination;
    }

private:
    IEventService& events_;
};

}
}

std::unique_ptr<IGiftService> createGiftService(IEventService& events) {
    return std::make_unique<impl::GiftService>(events);
}

}
