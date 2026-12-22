#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class ObedienceService final : public IObedienceService {
public:
    explicit ObedienceService(const IDataRepository& data) : data_(data) {}

    int level(const Player& player) const override { return player.obedienceLevel(); }

    void raise(Player& player, int level) const override {
        const int capped = std::min(level, data_.gameConfig().maxLevel);
        if (capped > player.obedienceLevel()) player.setObedienceLevel(capped);
    }

    bool obeys(const Player& player, const Pokemon& pokemon) const override {
        if (pokemon.originalTrainerId() == player.id()) return true;
        return pokemon.level() <= player.obedienceLevel();
    }

private:
    const IDataRepository& data_;
};

}
}

std::unique_ptr<IObedienceService> createObedienceService(const IDataRepository& data) {
    return std::make_unique<impl::ObedienceService>(data);
}

}
