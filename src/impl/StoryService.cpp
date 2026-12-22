#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class StoryService final : public IStoryService {
public:
    StoryService(const IDataRepository& data, std::function<IEventService&()> events)
        : data_(data), events_(std::move(events)) {}

    bool has(const Player& player, std::string_view flag) const override {
        return player.hasFlag(std::string(flag));
    }

    void set(Player& player, std::string_view flag) const override {
        require(flag);
        const bool fresh = !player.hasFlag(std::string(flag));
        player.setFlag(std::string(flag));
        if (fresh && events_) events_().run(player, "story_flag_set", std::string(flag));
    }

    void clear(Player& player, std::string_view flag) const override {
        require(flag);
        player.clearFlag(std::string(flag));
    }

    bool satisfied(const Player& player, const std::vector<std::string>& requirements) const override {
        for (const auto& requirement : requirements) {
            const bool negated = requirement.starts_with('!');
            const std::string flag = negated ? requirement.substr(1) : requirement;
            if (player.hasFlag(flag) == negated) return false;
        }
        return true;
    }

    std::string defeatedFlag(std::string_view trainerId) const override {
        return "defeated:" + std::string(trainerId);
    }

private:
    void require(std::string_view flag) const {
        if (!data_.isKnownFlag(flag)) throw WorldError("unknown flag '" + std::string(flag) + "'");
    }

    const IDataRepository& data_;
    std::function<IEventService&()> events_;
};

}
}

std::unique_ptr<IStoryService> createStoryService(const IDataRepository& data, std::function<IEventService&()> events) {
    return std::make_unique<impl::StoryService>(data, std::move(events));
}

}
