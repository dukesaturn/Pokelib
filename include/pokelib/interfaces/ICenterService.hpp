#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/model/Trainer.hpp"
#include "pokelib/model/WorldError.hpp"

namespace pokelib {

enum class ItemDestination { Bag, Pc, None };

struct PcSlotView {
    std::size_t slot = 0;
    std::string speciesId;
    std::string nickname;
    int level = 0;
};

class ICenterService {
public:
    virtual ~ICenterService() = default;

    virtual bool canHeal(const Player& player) const = 0;
    virtual void heal(Player& player) const = 0;

    virtual bool canUsePc(const Player& player) const = 0;
    virtual void openPc(Player& player) const = 0;
    virtual bool deposit(Player& player, std::size_t partyIndex) const = 0;
    virtual bool withdraw(Player& player, std::size_t box, std::size_t slot) const = 0;

    virtual void restore(Player& player) const = 0;
    virtual bool store(Player& player, std::size_t partyIndex) const = 0;
    virtual bool fetch(Player& player, std::size_t box, std::size_t slot) const = 0;
    virtual std::size_t currentBox(const Player& player) const = 0;
    virtual void selectBox(Player& player, std::size_t box) const = 0;
    virtual std::vector<PcSlotView> boxContents(const Player& player, std::size_t box) const = 0;
    virtual void openStorage(Player& player) const = 0;
    virtual ItemDestination receiveItem(Player& player, std::string_view itemId, int quantity) const = 0;
};

}
