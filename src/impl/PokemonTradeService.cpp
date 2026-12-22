#include <algorithm>

#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class PokemonTradeService final : public IPokemonTradeService {
public:
    explicit PokemonTradeService(IEventService& events) : events_(events) {}

    bool canTrade(const Player& first, std::size_t firstIndex, const Player& second,
                  std::size_t secondIndex) const override {
        if (&first == &second) return false;
        if (firstIndex >= first.party().size() || secondIndex >= second.party().size()) return false;
        return remainsAble(first, firstIndex, second.party()[secondIndex]) &&
               remainsAble(second, secondIndex, first.party()[firstIndex]);
    }

    PokemonTradeResult trade(Player& first, std::size_t firstIndex, Player& second, std::size_t secondIndex) const override {
        if (!canTrade(first, firstIndex, second, secondIndex))
            throw WorldError("this trade is not possible");
        Pokemon fromFirst = first.removeFromParty(firstIndex);
        Pokemon fromSecond = second.removeFromParty(secondIndex);
        PokemonTradeResult result;
        result.firstEvolvedInto = settle(fromSecond);
        result.secondEvolvedInto = settle(fromFirst);
        const std::string toFirst = fromSecond.species().id;
        const std::string toSecond = fromFirst.species().id;
        first.receivePokemon(std::move(fromSecond));
        second.receivePokemon(std::move(fromFirst));
        events_.run(first, "trade_completed", toFirst);
        events_.run(second, "trade_completed", toSecond);
        if (result.firstEvolvedInto) events_.run(first, "evolution", *result.firstEvolvedInto);
        if (result.secondEvolvedInto) events_.run(second, "evolution", *result.secondEvolvedInto);
        return result;
    }

private:
    IEventService& events_;

    static bool remainsAble(const Player& player, std::size_t leaving, const Pokemon& incoming) {
        if (!incoming.isFainted()) return true;
        const auto& party = player.party();
        for (std::size_t i = 0; i < party.size(); ++i)
            if (i != leaving && !party[i].isFainted()) return true;
        return false;
    }

    static std::optional<std::string> settle(Pokemon& pokemon) {
        const auto target = pokemon.tradeEvolution();
        if (!target) return std::nullopt;
        const bool consumesItem = !pokemon.heldItemId().empty() &&
                                  std::any_of(pokemon.species().evolutions.begin(), pokemon.species().evolutions.end(),
                                              [&](const Evolution& e) {
                                                  return e.targetSpeciesId == *target && e.heldItemId == pokemon.heldItemId();
                                              });
        pokemon.evolveTo(*target);
        if (consumesItem) pokemon.setHeldItem({});
        return target;
    }
};

}

}

std::unique_ptr<IPokemonTradeService> createPokemonTradeService(IEventService& events) {
    return std::make_unique<impl::PokemonTradeService>(events);
}

}
