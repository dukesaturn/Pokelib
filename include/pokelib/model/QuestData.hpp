#pragma once

#include <string>
#include <vector>

namespace pokelib {

struct QuestObjective {
    std::string id;
    std::string textKey;
    std::vector<std::string> conditions;
};

struct QuestItemReward {
    std::string itemId;
    int quantity = 1;
};

struct QuestRewards {
    int money = 0;
    std::vector<QuestItemReward> items;
    std::vector<std::string> flags;
};

struct QuestData {
    std::string id;
    std::string nameKey;
    std::string descriptionKey;
    std::vector<std::string> conditions;
    std::vector<QuestObjective> objectives;
    QuestRewards rewards;
};

}
