#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

std::string startedFlag(std::string_view id) { return "quest:" + std::string(id) + ":started"; }
std::string completedFlag(std::string_view id) { return "quest:" + std::string(id) + ":completed"; }

class QuestService final : public IQuestService {
public:
    QuestService(const IDataRepository& data, const IStoryService& story, IEventService& events)
        : data_(data), story_(story), events_(events) {}

    QuestStatus status(const Player& player, std::string_view questId) const override {
        const QuestData& quest = data_.quest(questId);
        if (player.hasFlag(completedFlag(questId))) return QuestStatus::Completed;
        if (!player.hasFlag(startedFlag(questId)))
            return story_.satisfied(player, quest.conditions) ? QuestStatus::Available : QuestStatus::Unavailable;
        return allDone(player, quest) ? QuestStatus::Completable : QuestStatus::Active;
    }

    std::vector<ObjectiveState> objectives(const Player& player, std::string_view questId) const override {
        std::vector<ObjectiveState> out;
        for (const QuestObjective& objective : data_.quest(questId).objectives)
            out.push_back({objective.id, objective.textKey, story_.satisfied(player, objective.conditions)});
        return out;
    }

    void start(Player& player, std::string_view questId) const override {
        if (status(player, questId) != QuestStatus::Available)
            throw WorldError("quest '" + std::string(questId) + "' cannot be started");
        events_.run(player, "quest_started", std::string(questId));
    }

    void markStarted(Player& player, std::string_view questId) const override { player.setFlag(startedFlag(questId)); }

    void grantRewards(Player& player, std::string_view questId) const override {
        const QuestRewards& rewards = data_.quest(questId).rewards;
        if (rewards.money > 0) player.addMoney(rewards.money);
        for (const QuestItemReward& item : rewards.items)
            if (player.bag().canAdd(item.itemId, item.quantity)) player.bag().add(item.itemId, item.quantity);
        for (const auto& flag : rewards.flags) player.setFlag(flag);
        player.setFlag(completedFlag(questId));
    }

    QuestReward complete(Player& player, std::string_view questId) const override {
        if (status(player, questId) != QuestStatus::Completable)
            throw WorldError("quest '" + std::string(questId) + "' cannot be completed");
        const QuestRewards& rewards = data_.quest(questId).rewards;
        const int moneyBefore = player.money();
        std::vector<int> before;
        for (const QuestItemReward& item : rewards.items) before.push_back(player.bag().count(item.itemId));
        events_.run(player, "quest_completed", std::string(questId));
        QuestReward result;
        result.money = player.money() - moneyBefore;
        for (std::size_t i = 0; i < rewards.items.size(); ++i) {
            const QuestItemReward& item = rewards.items[i];
            if (player.bag().count(item.itemId) >= before[i] + item.quantity)
                result.items.push_back(item);
            else
                result.notGiven.push_back(item);
        }
        return result;
    }

    std::vector<std::string> available(const Player& player) const override { return with(player, QuestStatus::Available); }

    std::vector<std::string> active(const Player& player) const override {
        auto out = with(player, QuestStatus::Active);
        for (auto& id : with(player, QuestStatus::Completable)) out.push_back(std::move(id));
        return out;
    }

    std::vector<std::string> completed(const Player& player) const override { return with(player, QuestStatus::Completed); }

    QuestProgress advance(Player& player) const override {
        QuestProgress progress;
        for (auto& id : available(player)) {
            start(player, id);
            progress.started.push_back(std::move(id));
        }
        for (auto& id : with(player, QuestStatus::Completable)) {
            QuestReward reward = complete(player, id);
            progress.completed.push_back({std::move(id), std::move(reward)});
        }
        return progress;
    }

private:
    bool allDone(const Player& player, const QuestData& quest) const {
        for (const QuestObjective& objective : quest.objectives)
            if (!story_.satisfied(player, objective.conditions)) return false;
        return true;
    }

    std::vector<std::string> with(const Player& player, QuestStatus wanted) const {
        std::vector<std::string> out;
        for (const QuestData& quest : data_.allQuests())
            if (status(player, quest.id) == wanted) out.push_back(quest.id);
        return out;
    }

    const IDataRepository& data_;
    const IStoryService& story_;
    IEventService& events_;
};

}
}

std::unique_ptr<IQuestService> createQuestService(const IDataRepository& data, const IStoryService& story,
                                                 IEventService& events) {
    return std::make_unique<impl::QuestService>(data, story, events);
}

}
