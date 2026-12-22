#include <algorithm>
#include <functional>
#include <map>
#include <set>

#include "Components.hpp"
#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {
namespace impl {
namespace {

class EventService final : public IEventService {
public:
    EventService(const IDataRepository& data, const IStoryService& story, const IWorldService& world,
                 std::function<IGameContext&()> context)
        : data_(data), story_(story), world_(world), context_(std::move(context)) {}

    void add(std::unique_ptr<IGameEvent> event) override {
        if (!event) throw WorldError("cannot add a null event");
        std::string id = event->id();
        if (id.empty()) throw WorldError("an event needs an id");
        if (events_.contains(id)) throw WorldError("event '" + id + "' is already added");
        events_.emplace(std::move(id), std::move(event));
    }

    void replace(std::unique_ptr<IGameEvent> event) override {
        if (!event) throw WorldError("cannot add a null event");
        std::string id = event->id();
        if (id.empty()) throw WorldError("an event needs an id");
        events_.insert_or_assign(std::move(id), std::move(event));
    }

    bool has(std::string_view eventId) const override { return events_.contains(eventId); }

    std::vector<std::string> missing() const override {
        std::set<std::string> ids;
        for (const auto& map : data_.allMaps())
            for (const auto& placement : map.events)
                if (!has(placement.eventId)) ids.insert(placement.eventId);
        return {ids.begin(), ids.end()};
    }

    std::optional<std::string> onStep(const Player& player) const override {
        if (const auto building = world_.currentBuilding(player); building && !building->get().hasInterior())
            return std::nullopt;
        const auto placement = world_.currentMap(player).eventAt(player.location().position);
        if (!placement || placement->get().trigger != EventTrigger::Step || !active(player, placement->get()))
            return std::nullopt;
        return placement->get().eventId;
    }

    std::optional<std::string> onInteract(const Player& player, Direction direction) const override {
        if (const auto building = world_.currentBuilding(player); building && !building->get().hasInterior())
            return std::nullopt;
        const auto placement = world_.currentMap(player).eventAt(player.location().position.step(direction));
        if (!placement || placement->get().trigger != EventTrigger::Interact || !active(player, placement->get()))
            return std::nullopt;
        return placement->get().eventId;
    }

    void run(Player& player, std::string_view eventId, EventPayload payload) override {
        const auto it = events_.find(eventId);
        if (it == events_.end()) throw WorldError("unknown event '" + std::string(eventId) + "'");
        const EventNotice notice{std::string(eventId), payload.subject, payload.index, payload.amount};
        EventContext context{context_(), player, std::move(payload.subject), payload.index, payload.amount};
        it->second->run(context);
        player.setFlag(flagOf(eventId));
        const auto observers = observers_;
        for (const auto& [handle, observer] : observers) observer(notice, player);
    }

    int addObserver(EventObserver observer) override {
        if (!observer) throw WorldError("cannot add a null observer");
        const int handle = nextObserver_++;
        observers_.emplace_back(handle, std::move(observer));
        return handle;
    }

    void removeObserver(int handle) override {
        std::erase_if(observers_, [&](const auto& entry) { return entry.first == handle; });
    }

    bool hasRun(const Player& player, std::string_view eventId) const override {
        return player.hasFlag(flagOf(eventId));
    }

private:
    std::vector<std::pair<int, EventObserver>> observers_;
    int nextObserver_ = 1;

    static std::string flagOf(std::string_view eventId) { return "event:" + std::string(eventId); }

    bool active(const Player& player, const EventPlacement& placement) const {
        if (placement.once && hasRun(player, placement.eventId)) return false;
        return story_.satisfied(player, placement.conditions);
    }

    const IDataRepository& data_;
    const IStoryService& story_;
    const IWorldService& world_;
    std::function<IGameContext&()> context_;
    std::map<std::string, std::unique_ptr<IGameEvent>, std::less<>> events_;
};

}
}

std::unique_ptr<IEventService> createEventService(const IDataRepository& data, const IStoryService& story,
                                                  const IWorldService& world,
                                                  std::function<IGameContext&()> context) {
    return std::make_unique<impl::EventService>(data, story, world, std::move(context));
}

}
