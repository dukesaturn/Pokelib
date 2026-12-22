#pragma once

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/interfaces/IGameEvent.hpp"
#include "pokelib/model/WorldData.hpp"

namespace pokelib {

struct EventNotice {
    std::string id;
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

using EventObserver = std::function<void(const EventNotice&, const Player&)>;

class IEventService {
public:
    virtual ~IEventService() = default;

    virtual void add(std::unique_ptr<IGameEvent> event) = 0;
    virtual void replace(std::unique_ptr<IGameEvent> event) = 0;
    virtual bool has(std::string_view eventId) const = 0;
    virtual std::vector<std::string> missing() const = 0;

    virtual std::optional<std::string> onStep(const Player& player) const = 0;
    virtual std::optional<std::string> onInteract(const Player& player, Direction direction) const = 0;

    std::optional<std::string> onInteract(const Player& player) const { return onInteract(player, player.facing()); }

    virtual void run(Player& player, std::string_view eventId, EventPayload payload) = 0;
    void run(Player& player, std::string_view eventId) { run(player, eventId, EventPayload{}); }
    void run(Player& player, std::string_view eventId, std::string subject) {
        run(player, eventId, EventPayload{std::move(subject), kNoPartyIndex, 0});
    }
    void run(Player& player, std::string_view eventId, std::string subject, std::size_t index) {
        run(player, eventId, EventPayload{std::move(subject), index, 0});
    }
    std::string textKey(std::string_view eventId) const { return "event." + std::string(eventId); }
    virtual int addObserver(EventObserver observer) = 0;
    virtual void removeObserver(int handle) = 0;
    virtual bool hasRun(const Player& player, std::string_view eventId) const = 0;
};

}
