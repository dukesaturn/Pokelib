#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <set>

#include "Components.hpp"
#include "pokelib/Services.hpp"

using namespace pokelib;

namespace {

const char* kLeaders[] = {"leader_flint", "leader_vera",  "leader_marina", "leader_volt",
                          "leader_ember", "leader_venom", "leader_flora",  "leader_gale"};

}

TEST_CASE("the world has eight gyms with a leader and a badge each", "[league]") {
    auto game = createGameContext();
    std::set<std::string> badges;
    int gyms = 0;
    for (const MapData& map : game->data().allMaps())
        for (const TrainerPlacement& placed : map.trainers) {
            const TrainerData& trainer = game->data().trainer(placed.trainerId);
            if (trainer.trainerClass != "gym_leader") continue;
            ++gyms;
            CHECK_FALSE(placed.badge.empty());
            badges.insert(placed.badge);
            CHECK(game->localization().has("badge." + placed.badge));
        }
    CHECK(gyms == 8);
    CHECK(badges.size() == 8);
    for (const char* leader : kLeaders) CHECK(game->data().findTrainer(leader));
}

TEST_CASE("the Pokemon League needs every gym and holds four members and a champion", "[league]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();

    const MapData& town = game->data().map("verdant");
    const auto league = std::ranges::find(town.buildings, "pokemon_league", &BuildingPlacement::buildingId);
    REQUIRE(league != town.buildings.end());
    CHECK(league->conditions.size() == 8);
    player.setLocation(Location{"verdant", league->door, {}, {}, {}});
    player.setFacing(Direction::Up);
    CHECK_FALSE(game->world().canEnter(player));
    for (const char* leader : kLeaders) game->story().set(player, std::string("beat_") + (leader + 7));
    CHECK(game->world().canEnter(player));
    game->world().enter(player);
    CHECK(player.location().mapId == "league_inside");

    const MapData& hall = game->data().map("league_inside");
    CHECK(hall.trainers.size() == 5);
    CHECK(game->data().trainer("elite_nyx").trainerClass == "elite_four");
    CHECK(game->data().trainer("champion_aurelio").trainerClass == "champion");
    CHECK(game->data().trainer("champion_aurelio").party.size() == 6);
}

TEST_CASE("each League chamber opens only after its trainer is beaten", "[league]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    const std::pair<const char*, int> steps[] = {{"beat_nyx", 20}, {"beat_brann", 16}, {"beat_selene", 12},
                                                 {"beat_ignis", 8}, {"league_champion", 4}};
    for (const auto& [flag, wall] : steps) {
        player.setLocation(Location{"league_inside", {8, wall + 1}, {}, {}, {}});
        CHECK(game->world().check(player, Direction::Up).outcome == MoveOutcome::Blocked);
        game->story().set(player, flag);
        CHECK(game->world().check(player, Direction::Up).outcome == MoveOutcome::Warped);
        game->world().move(player, Direction::Up);
        CHECK(player.location().position == Position{8, wall - 1});
    }
}

TEST_CASE("the Hall of Fame makes the player the champion", "[league]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.setLocation(Location{"league_inside", {8, 3}, {}, {}, {}});
    CHECK_FALSE(game->events().onStep(player));
    game->story().set(player, "league_champion");
    player.setLocation(Location{"league_inside", {8, 3}, {}, {}, {}});
    const MoveCheck move = game->world().move(player, Direction::Up);
    CHECK(move.allowed());
    const auto event = game->events().onStep(player);
    REQUIRE(event);
    CHECK(*event == "hall_of_fame");
    const int before = player.money();
    game->events().run(player, *event);
    CHECK(player.hasBadge("champion"));
    CHECK(player.hasFlag("hall_of_fame"));
    CHECK(player.money() == before + 20000);
}

TEST_CASE("every League trainer can be built", "[league]") {
    auto game = createGameContext();
    for (const char* id : {"elite_nyx", "elite_brann", "elite_selene", "elite_ignis", "champion_aurelio"}) {
        const Npc npc = game->trainerFactory().createNpc(id);
        CHECK_FALSE(npc.party().empty());
        CHECK(game->localization().has("trainer.name." + std::string(id)));
    }
}
