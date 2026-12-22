#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class PokedexService final : public IPokedexService {
public:
    void registerSeen(Player& player, std::string_view speciesId) const override {
        player.pokedex().markSeen(std::string(speciesId));
    }
    void registerCaught(Player& player, std::string_view speciesId) const override {
        player.pokedex().markCaught(std::string(speciesId));
    }
    int seenCount(const Player& player) const override { return player.pokedex().seenCount(); }
    int caughtCount(const Player& player) const override { return player.pokedex().caughtCount(); }
};

}
}

std::unique_ptr<IPokedexService> createPokedexService() { return std::make_unique<impl::PokedexService>(); }

}
