#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class EvolutionService final : public IEvolutionService {
public:
    explicit EvolutionService(IEventService& events) : events_(events) {}

    std::optional<std::string> pending(const Player& player, std::size_t partyIndex) const override {
        if (partyIndex >= player.party().size()) return std::nullopt;
        return player.party()[partyIndex].levelEvolution();
    }

    std::optional<std::string> evolve(Player& player, std::size_t partyIndex) const override {
        const auto target = pending(player, partyIndex);
        if (!target) return std::nullopt;
        evolveTo(player, partyIndex, *target);
        return target;
    }

    void evolveTo(Player& player, std::size_t partyIndex, std::string_view speciesId) const override {
        if (partyIndex >= player.party().size()) throw WorldError("there is no Pokemon at that position");
        player.partyMember(partyIndex).evolveTo(speciesId);
        events_.run(player, "evolution", std::string(speciesId), partyIndex);
    }

private:
    IEventService& events_;
};

}
}

std::unique_ptr<IEvolutionService> createEvolutionService(IEventService& events) {
    return std::make_unique<impl::EvolutionService>(events);
}

}
