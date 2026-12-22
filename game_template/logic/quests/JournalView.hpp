#pragma once

#include <string>
#include <vector>

namespace game::logic {

struct JournalObjective {
    std::string text;
    bool done = false;
};

struct JournalQuest {
    std::string name;
    std::string status;
    bool completed = false;
    std::vector<JournalObjective> objectives;
};

struct JournalView {
    std::string title;
    std::string empty;
    std::vector<JournalQuest> quests;
};

}
