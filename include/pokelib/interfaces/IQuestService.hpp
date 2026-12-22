#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "pokelib/model/QuestData.hpp"
#include "pokelib/model/Trainer.hpp"
#include "pokelib/model/WorldError.hpp"

namespace pokelib {

enum class QuestStatus { Unavailable, Available, Active, Completable, Completed };

struct ObjectiveState {
    std::string id;
    std::string textKey;
    bool done = false;
};

struct QuestReward {
    int money = 0;
    std::vector<QuestItemReward> items;
    std::vector<QuestItemReward> notGiven;
};

struct CompletedQuest {
    std::string id;
    QuestReward reward;
};

struct QuestProgress {
    std::vector<std::string> started;
    std::vector<CompletedQuest> completed;

    bool empty() const noexcept { return started.empty() && completed.empty(); }
};

class IQuestService {
public:
    virtual ~IQuestService() = default;

    virtual QuestStatus status(const Player& player, std::string_view questId) const = 0;
    virtual std::vector<ObjectiveState> objectives(const Player& player, std::string_view questId) const = 0;

    virtual void start(Player& player, std::string_view questId) const = 0;
    virtual QuestReward complete(Player& player, std::string_view questId) const = 0;
    virtual void markStarted(Player& player, std::string_view questId) const = 0;
    virtual void grantRewards(Player& player, std::string_view questId) const = 0;

    virtual std::vector<std::string> available(const Player& player) const = 0;
    virtual std::vector<std::string> active(const Player& player) const = 0;
    virtual std::vector<std::string> completed(const Player& player) const = 0;

    virtual QuestProgress advance(Player& player) const = 0;
};

}
