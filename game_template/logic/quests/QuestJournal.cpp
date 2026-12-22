#include "logic/quests/QuestJournal.hpp"

namespace game::logic {

std::string QuestJournal::advance(pokelib::Player& player) const {
    const auto& texts = context_.localization();
    const auto progress = context_.quests().advance(player);
    const auto named = [&](const std::string& id) { return texts.text(context_.data().quest(id).nameKey); };
    if (!progress.completed.empty()) return texts.text("ui.quest_completed", {{"quest", named(progress.completed.back().id)}});
    if (!progress.started.empty()) return texts.text("ui.quest_started", {{"quest", named(progress.started.back())}});
    return {};
}

JournalQuest QuestJournal::describe(const pokelib::Player& player, const std::string& questId, bool completed) const {
    const auto& texts = context_.localization();
    JournalQuest quest{texts.text(context_.data().quest(questId).nameKey),
                       texts.text(completed ? "ui.quest_done" : "ui.quest_active"), completed, {}};
    for (const auto& objective : context_.quests().objectives(player, questId))
        quest.objectives.push_back({texts.text(objective.textKey), completed || objective.done});
    return quest;
}

void QuestJournal::open(const pokelib::Player& player) {
    const auto& texts = context_.localization();
    view_ = {texts.text("ui.journal"), texts.text("ui.no_entries"), {}};
    for (const auto& id : context_.quests().active(player)) view_.quests.push_back(describe(player, id, false));
    for (const auto& id : context_.quests().completed(player)) view_.quests.push_back(describe(player, id, true));
    open_ = true;
}

}
