#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class CenterService final : public ICenterService {
public:
    CenterService(const IWorldService& world, IEventService& events) : world_(world), events_(events) {}

    bool canHeal(const Player& player) const override { return has(player, BuildingService::Heal); }

    void heal(Player& player) const override {
        if (!canHeal(player)) throw WorldError("there is no healing service here");
        events_.run(player, "center_healed", player.location().mapId);
    }

    bool canUsePc(const Player& player) const override { return has(player, BuildingService::Pc); }

    void openPc(Player& player) const override {
        if (!canUsePc(player)) throw WorldError("there is no PC here");
        events_.run(player, "pc_opened", player.location().mapId);
    }

    bool deposit(Player& player, std::size_t partyIndex) const override {
        if (!canUsePc(player)) throw WorldError("there is no PC here");
        if (partyIndex >= player.party().size()) throw std::out_of_range("there is no Pokemon at that position");
        const std::size_t before = player.party().size();
        events_.run(player, "pc_deposit", player.party()[partyIndex].species().id, partyIndex);
        return player.party().size() < before;
    }

    bool withdraw(Player& player, std::size_t box, std::size_t slot) const override {
        if (!canUsePc(player)) throw WorldError("there is no PC here");
        const auto stored = player.pc().at(box, slot);
        if (!stored) return false;
        const std::size_t before = player.party().size();
        events_.run(player, "pc_withdraw",
                    EventPayload{stored->get().species().id, box, static_cast<int>(slot)});
        return player.party().size() > before;
    }

    void restore(Player& player) const override {
        player.healAll();
        player.setLastCenter(player.location());
    }

    bool store(Player& player, std::size_t partyIndex) const override { return player.depositToPc(partyIndex); }

    bool fetch(Player& player, std::size_t box, std::size_t slot) const override {
        return player.withdrawFromPc(box, slot);
    }

    std::size_t currentBox(const Player& player) const override { return player.pc().currentBox(); }

    void selectBox(Player& player, std::size_t box) const override { player.pc().setCurrentBox(box); }

    std::vector<PcSlotView> boxContents(const Player& player, std::size_t box) const override {
        std::vector<PcSlotView> out;
        for (std::size_t slot = 0; slot < player.pc().boxSize(); ++slot)
            if (const auto pokemon = player.pc().at(box, slot))
                out.push_back({slot, pokemon->get().species().id, pokemon->get().nickname(), pokemon->get().level()});
        return out;
    }

    void openStorage(Player& player) const override {
        const PcStorage& pc = player.pc();
        for (std::size_t step = 0; step < pc.boxCount(); ++step) {
            const std::size_t box = (pc.currentBox() + step) % pc.boxCount();
            if (pc.countInBox(box) < pc.boxSize()) {
                player.pc().setCurrentBox(box);
                return;
            }
        }
    }

    ItemDestination receiveItem(Player& player, std::string_view itemId, int quantity) const override {
        if (player.bag().canAdd(itemId, quantity)) {
            player.bag().add(itemId, quantity);
            return ItemDestination::Bag;
        }
        if (player.pcItems().canAdd(itemId, quantity)) {
            player.pcItems().add(itemId, quantity);
            return ItemDestination::Pc;
        }
        return ItemDestination::None;
    }

private:
    bool has(const Player& player, BuildingService service) const {
        const auto building = world_.currentBuilding(player);
        return building && building->get().hasService(service);
    }

    const IWorldService& world_;
    IEventService& events_;
};

}
}

std::unique_ptr<ICenterService> createCenterService(const IWorldService& world, IEventService& events) {
    return std::make_unique<impl::CenterService>(world, events);
}

}
