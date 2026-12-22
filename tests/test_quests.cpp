#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include "MemoryResourceProvider.hpp"
#include "Components.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

std::string replaceOnce(std::string text, const std::string& from, const std::string& to) {
    const auto pos = text.find(from);
    REQUIRE(pos != std::string::npos);
    text.replace(pos, from.size(), to);
    return text;
}

std::unique_ptr<IDataRepository> load(const core::IResourceProvider& res) {
    return createDataRepository(*core::createJsonService(), res);
}

struct Fixture {
    std::unique_ptr<IGameContext> game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    IQuestService& quests = game->quests();
};

}

TEST_CASE("the shipped quest is data", "[quest]") {
    Fixture f;
    REQUIRE(f.game->data().allQuests().size() == 1);
    const QuestData& quest = f.game->data().quest("first_steps");
    CHECK(quest.objectives.size() == 3);
    CHECK(quest.objectives[0].textKey == "quest.objective.first_steps.get_starter");
    CHECK(quest.descriptionKey == "quest.description.first_steps");
    CHECK(quest.rewards.money == 500);
    CHECK_THROWS_AS(f.game->data().quest("nope"), DataError);
    CHECK_FALSE(f.game->data().findQuest("nope").has_value());
}

TEST_CASE("a quest goes from available to completed", "[quest]") {
    Fixture f;
    CHECK(f.quests.status(f.player, "first_steps") == QuestStatus::Available);
    CHECK(f.quests.available(f.player) == std::vector<std::string>{"first_steps"});
    CHECK_THROWS_AS(f.quests.complete(f.player, "first_steps"), WorldError);

    f.quests.start(f.player, "first_steps");
    CHECK(f.quests.status(f.player, "first_steps") == QuestStatus::Active);
    CHECK(f.quests.active(f.player) == std::vector<std::string>{"first_steps"});
    CHECK(f.quests.available(f.player).empty());
    CHECK_THROWS_AS(f.quests.start(f.player, "first_steps"), WorldError);
    CHECK_THROWS_AS(f.quests.complete(f.player, "first_steps"), WorldError);

    f.game->story().set(f.player, "has_starter");
    auto objectives = f.quests.objectives(f.player, "first_steps");
    REQUIRE(objectives.size() == 3);
    CHECK(objectives[0].done);
    CHECK_FALSE(objectives[1].done);
    CHECK(f.quests.status(f.player, "first_steps") == QuestStatus::Active);

    f.game->story().set(f.player, "met_rival");
    f.game->story().set(f.player, "beat_flint");
    CHECK(f.quests.status(f.player, "first_steps") == QuestStatus::Completable);
    CHECK(f.quests.active(f.player) == std::vector<std::string>{"first_steps"});

    const QuestReward reward = f.quests.complete(f.player, "first_steps");
    CHECK(reward.money == 500);
    REQUIRE(reward.items.size() == 1);
    CHECK(reward.items[0].itemId == "potion");
    CHECK(reward.notGiven.empty());
    CHECK(f.player.money() == 500);
    CHECK(f.player.bag().count("potion") == 3);
    CHECK(f.quests.status(f.player, "first_steps") == QuestStatus::Completed);
    CHECK(f.quests.completed(f.player) == std::vector<std::string>{"first_steps"});
    CHECK_THROWS_AS(f.quests.complete(f.player, "first_steps"), WorldError);
    CHECK_THROWS_AS(f.quests.start(f.player, "first_steps"), WorldError);
}

TEST_CASE("a reward that does not fit in the bag is reported", "[quest]") {
    Fixture f;
    f.quests.start(f.player, "first_steps");
    for (const char* flag : {"has_starter", "met_rival", "beat_flint"}) f.game->story().set(f.player, flag);
    f.player.bag().add("potion", f.game->data().item("potion").maxStack);
    const QuestReward reward = f.quests.complete(f.player, "first_steps");
    CHECK(reward.items.empty());
    REQUIRE(reward.notGiven.size() == 1);
    CHECK(reward.notGiven[0].quantity == 3);
    CHECK(f.quests.status(f.player, "first_steps") == QuestStatus::Completed);
}

TEST_CASE("quest progress is saved with the flags", "[quest]") {
    Fixture f;
    f.quests.start(f.player, "first_steps");
    f.game->story().set(f.player, "has_starter");
    const Player loaded = f.game->saveService().deserialize(f.game->saveService().serialize(f.player));
    CHECK(f.quests.status(loaded, "first_steps") == QuestStatus::Active);
    CHECK(f.quests.objectives(loaded, "first_steps")[0].done);
}

TEST_CASE("a quest can need a flag to become available", "[quest]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    mem.files["quests/first_steps.json"] =
        replaceOnce(mem.files["quests/first_steps.json"], "\"objectives\"", "\"requires\": [\"has_starter\"], \"objectives\"");
    auto repo = load(mem);
    CHECK(repo->quest("first_steps").conditions == std::vector<std::string>{"has_starter"});
}

TEST_CASE("quest data is validated", "[quest]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string original = mem.files["quests/first_steps.json"];
    auto attempt = [&](const std::string& from, const std::string& to) {
        mem.files["quests/first_steps.json"] = replaceOnce(original, from, to);
        return load(mem);
    };
    CHECK_THROWS_WITH(attempt("\"id\": \"first_steps\"", "\"id\": \"a:b\""), ContainsSubstring("':'"));
    CHECK_THROWS_WITH(attempt("\"get_starter\"", "\"meet_rival\""), ContainsSubstring("duplicate objective"));
    CHECK_THROWS_WITH(attempt("\"has_starter\"", "\"no_such_flag\""), ContainsSubstring("unknown flag"));
    CHECK_THROWS_WITH(attempt("\"item\": \"potion\"", "\"item\": \"nothing\""), ContainsSubstring("unknown item"));
    CHECK_THROWS_WITH(attempt("\"money\": 500", "\"money\": -1"), ContainsSubstring("money"));
    CHECK_THROWS_WITH(attempt("\"quantity\": 3", "\"quantity\": 0"), ContainsSubstring("quantity"));
    mem.files["quests/first_steps.json"] = R"({"id":"empty","nameKey":"quest.name.empty","objectives":[]})";
    CHECK_THROWS_WITH(load(mem), ContainsSubstring("no objectives"));
}

TEST_CASE("advance starts and completes quests on its own", "[quest]") {
    Fixture f;
    const QuestProgress first = f.quests.advance(f.player);
    CHECK(first.started == std::vector<std::string>{"first_steps"});
    CHECK(first.completed.empty());
    CHECK_FALSE(first.empty());
    CHECK(f.quests.status(f.player, "first_steps") == QuestStatus::Active);
    CHECK(f.quests.advance(f.player).empty());

    for (const char* flag : {"has_starter", "met_rival", "beat_flint"}) f.game->story().set(f.player, flag);
    const QuestProgress last = f.quests.advance(f.player);
    CHECK(last.started.empty());
    REQUIRE(last.completed.size() == 1);
    CHECK(last.completed[0].id == "first_steps");
    CHECK(last.completed[0].reward.money == 500);
    CHECK(f.player.money() == 500);
    CHECK(f.quests.advance(f.player).empty());
}
