#include <deque>
#include <functional>
#include <map>

#include "Components.hpp"
#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {
namespace impl {
namespace {

class DescriptiveEventService final : public IDescriptiveEventService {
public:
    explicit DescriptiveEventService(std::function<IGameContext&()> context) : context_(std::move(context)) {}

    void add(std::unique_ptr<IDescriptiveEvent> event) override {
        if (!event) throw WorldError("cannot add a null descriptive event");
        std::string id = event->id();
        if (id.empty()) throw WorldError("a descriptive event needs an id");
        if (events_.contains(id)) throw WorldError("descriptive event '" + id + "' is already added");
        events_.emplace(std::move(id), std::move(event));
    }

    bool has(std::string_view eventId) const override { return events_.contains(eventId); }

    void start(Player& player, std::string_view eventId) override {
        if (active_) throw WorldError("descriptive event '" + *active_ + "' is still active");
        const auto it = events_.find(eventId);
        if (it == events_.end()) throw WorldError("unknown descriptive event '" + std::string(eventId) + "'");
        active_ = it->first;
        try {
            DescriptiveContext context{context_(), player, *this};
            it->second->prepare(context);
        } catch (...) {
            active_.reset();
            throw;
        }
    }

    void execute(Player& player) override {
        if (!active_) throw WorldError("no descriptive event is prepared");
        IDescriptiveEvent& event = *events_.find(*active_)->second;
        DescriptiveContext context{context_(), player, *this};
        event.run(context);
        event.finish(context);
        player.setFlag(flagOf(*active_));
        active_.reset();
    }

    void cancel() override {
        active_.reset();
        next_.clear();
    }

    void then(std::string_view eventId) override {
        if (!events_.contains(eventId))
            throw WorldError("unknown descriptive event '" + std::string(eventId) + "'");
        next_.emplace_back(eventId);
    }

    bool hasNext() const override { return !next_.empty(); }

    void startNext(Player& player) override {
        if (next_.empty()) throw WorldError("no descriptive event is queued");
        if (active_) throw WorldError("descriptive event '" + *active_ + "' is still active");
        const std::string id = next_.front();
        next_.pop_front();
        start(player, id);
    }

    DescriptivePhase phase() const override {
        return active_ ? DescriptivePhase::Prepared : DescriptivePhase::Idle;
    }

    std::optional<std::string> active() const override { return active_; }

    bool frozen() const override { return active_.has_value() || !next_.empty(); }

    bool hasRun(const Player& player, std::string_view eventId) const override {
        return player.hasFlag(flagOf(eventId));
    }

private:
    static std::string flagOf(std::string_view eventId) { return "descriptive:" + std::string(eventId); }

    std::function<IGameContext&()> context_;
    std::map<std::string, std::unique_ptr<IDescriptiveEvent>, std::less<>> events_;
    std::optional<std::string> active_;
    std::deque<std::string> next_;
};

}
}

std::unique_ptr<IDescriptiveEventService> createDescriptiveEventService(std::function<IGameContext&()> context) {
    return std::make_unique<impl::DescriptiveEventService>(std::move(context));
}

}
