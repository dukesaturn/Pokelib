#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <filesystem>
#include <fstream>

#include "MemoryResourceProvider.hpp"
#include "Components.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

std::unique_ptr<IDataRepository> load(const core::IResourceProvider& res) {
    return createDataRepository(*core::createJsonService(), res);
}

std::string replaceOnce(std::string text, const std::string& from, const std::string& to) {
    const auto pos = text.find(from);
    REQUIRE(pos != std::string::npos);
    text.replace(pos, from.size(), to);
    return text;
}

std::unique_ptr<IGameContext> seeded(std::uint64_t seed) {
    GameOptions options;
    options.randomSeed = seed;
    return createGameContext(options);
}

Player playerAt(IGameContext& game, const std::string& map, Position position) {
    Player player = game.trainerFactory().createPlayer("player", "Red");
    player.setLocation(Location{map, position, {}, {}, {}});
    return player;
}

Player enterBuilding(IGameContext& game, Position door) {
    Player player = playerAt(game, "marlow", door);
    game.world().enter(player);
    return player;
}

}

TEST_CASE("story flags are declared and checked", "[story]") {
    auto game = seeded(1);
    IStoryService& story = game->story();
    Player player = game->trainerFactory().createPlayer("player", "Red");

    CHECK_FALSE(story.has(player, "has_starter"));
    story.set(player, "has_starter");
    CHECK(story.has(player, "has_starter"));
    story.clear(player, "has_starter");
    CHECK_FALSE(story.has(player, "has_starter"));
    CHECK_THROWS_AS(story.set(player, "made_up"), WorldError);
    CHECK_THROWS_AS(story.clear(player, "made_up"), WorldError);
    CHECK(story.defeatedFlag("youngster_joey") == "defeated:youngster_joey");
    CHECK_NOTHROW(story.set(player, story.defeatedFlag("youngster_joey")));
    CHECK_THROWS_AS(story.set(player, story.defeatedFlag("nobody")), WorldError);
}

TEST_CASE("requirements can be negated", "[story]") {
    auto game = seeded(1);
    IStoryService& story = game->story();
    Player player = game->trainerFactory().createPlayer("player", "Red");

    CHECK(story.satisfied(player, {}));
    CHECK_FALSE(story.satisfied(player, {"has_starter"}));
    CHECK(story.satisfied(player, {"!has_starter"}));
    story.set(player, "has_starter");
    CHECK(story.satisfied(player, {"has_starter"}));
    CHECK_FALSE(story.satisfied(player, {"!has_starter"}));
    CHECK_FALSE(story.satisfied(player, {"has_starter", "met_rival"}));
    story.set(player, "met_rival");
    CHECK(story.satisfied(player, {"has_starter", "met_rival"}));
    CHECK(story.satisfied(player, {"has_starter", "!beat_flint"}));
}

TEST_CASE("an exit can wait for a flag", "[story]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const auto dir = std::filesystem::temp_directory_path() / "pokelib_exit_flag_test";
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir / "maps");
    std::ofstream(dir / "maps" / "dawnbrook.json")
        << replaceOnce(mem.files["maps/dawnbrook.json"], "\"toMap\": \"route_1\"",
                       "\"requires\": [\"has_starter\"], \"toMap\": \"route_1\"");
    GameOptions options;
    options.dataOverrideDirectory = dir;
    auto game = createGameContext(options);

    Player player = playerAt(*game, "dawnbrook", {30, 12});
    CHECK(game->world().move(player, Direction::Right).outcome == MoveOutcome::Blocked);
    CHECK(player.location().position == Position{30, 12});
    game->story().set(player, "has_starter");
    CHECK(game->world().move(player, Direction::Right).outcome == MoveOutcome::Warped);
    CHECK(player.location().mapId == "route_1");
    std::filesystem::remove_all(dir);
}

TEST_CASE("a shop sells and buys only inside its building", "[shop]") {
    auto game = seeded(2);
    IShopService& shops = game->shops();
    Player outside = playerAt(*game, "marlow", {21, 21});
    outside.addMoney(1000);

    CHECK_FALSE(shops.shopHere(outside));
    CHECK(shops.buy(outside, "potion", 1) == TradeResult::NotHere);
    CHECK(shops.canSell(outside, "potion", 1) == TradeResult::NotHere);

    Player player = enterBuilding(*game, {21, 20});
    player.addMoney(1000);
    REQUIRE(shops.shopHere(player));
    CHECK(shops.shopHere(player)->get().id == "marlow_mart");
    CHECK(shops.shopHere(player)->get().stock.size() == 8);
}

TEST_CASE("buying checks stock, money and bag room", "[shop]") {
    auto game = seeded(2);
    IShopService& shops = game->shops();
    Player player = enterBuilding(*game, {21, 20});
    player.addMoney(1000);

    CHECK(shops.buy(player, "potion", 0) == TradeResult::InvalidQuantity);
    CHECK(shops.buy(player, "hm_cut", 1) == TradeResult::NotInStock);
    CHECK(shops.buy(player, "revive", 100) == TradeResult::NotEnoughMoney);
    CHECK(player.money() == 1000);

    CHECK(shops.buy(player, "potion", 3) == TradeResult::Ok);
    CHECK(player.money() == 1000 - 3 * game->data().item("potion").price);
    CHECK(player.bag().count("potion") == 3);

    CHECK(shops.buy(player, "ether", 1) == TradeResult::NotEnoughMoney);
    player.addMoney(100000);
    CHECK(shops.buy(player, "ether", 1) == TradeResult::Ok);
    CHECK(player.money() == 101000 - 3 * game->data().item("potion").price - 1500);

    CHECK(shops.buy(player, "poke_ball", 99) == TradeResult::Ok);
    CHECK(shops.buy(player, "poke_ball", 1) == TradeResult::BagFull);
    CHECK(player.bag().count("poke_ball") == 99);
}

TEST_CASE("selling pays a share of the price", "[shop]") {
    auto game = seeded(2);
    IShopService& shops = game->shops();
    Player player = enterBuilding(*game, {21, 20});
    player.bag().add("potion", 5);
    player.bag().add("hm_cut", 1);
    player.bag().add("bicycle", 1);

    const int price = game->data().item("potion").price;
    CHECK(shops.sellPrice("potion") == price / 2);
    CHECK(shops.sell(player, "potion", 0) == TradeResult::InvalidQuantity);
    CHECK(shops.sell(player, "potion", 6) == TradeResult::NotInBag);
    CHECK(shops.sell(player, "revive", 1) == TradeResult::NotInBag);
    CHECK(shops.sell(player, "hm_cut", 1) == TradeResult::NotSellable);
    CHECK(shops.sell(player, "bicycle", 1) == TradeResult::NotSellable);
    CHECK(player.bag().count("hm_cut") == 1);

    CHECK(shops.sell(player, "potion", 2) == TradeResult::Ok);
    CHECK(player.bag().count("potion") == 3);
    CHECK(player.money() == 2 * (price / 2));
}

TEST_CASE("the Pokemon Center heals and gives access to the PC", "[center]") {
    auto game = seeded(3);
    ICenterService& center = game->center();

    Player outside = playerAt(*game, "marlow", {9, 21});
    CHECK_FALSE(center.canHeal(outside));
    CHECK_THROWS_AS(center.heal(outside), WorldError);
    CHECK_FALSE(center.canUsePc(outside));
    CHECK_THROWS_AS(center.deposit(outside, 0), WorldError);
    CHECK_THROWS_AS(center.withdraw(outside, 0, 0), WorldError);

    Player player = enterBuilding(*game, {9, 20});
    CHECK(center.canHeal(player));
    CHECK(center.canUsePc(player));

    player.receivePokemon(game->pokemonFactory().create("pidgey", 10));
    player.receivePokemon(game->pokemonFactory().create("rattata", 10));
    player.partyMember(0).takeDamage(5);
    player.partyMember(1).takeDamage(1000);
    player.partyMember(0).setStatus(Status::Burn);
    center.heal(player);
    for (const auto& pokemon : player.party()) {
        CHECK(pokemon.hp() == pokemon.maxHp());
        CHECK(pokemon.status() == Status::None);
    }

    CHECK(center.deposit(player, 1));
    CHECK(player.party().size() == 1);
    CHECK(player.pc().count() == 1);
    CHECK(center.withdraw(player, 0, 0));
    CHECK(player.party().size() == 2);
    CHECK_FALSE(center.withdraw(player, 0, 0));
}

TEST_CASE("a shop is not a Pokemon Center", "[center]") {
    auto game = seeded(3);
    Player player = enterBuilding(*game, {21, 20});
    CHECK_FALSE(game->center().canHeal(player));
    CHECK_FALSE(game->center().canUsePc(player));
}

TEST_CASE("a trainer on the road spots the player in its line of sight", "[trainer]") {
    auto game = seeded(4);
    ITrainerEncounterService& trainers = game->trainerEncounters();

    Player player = playerAt(*game, "route_1", {20, 8});
    REQUIRE(trainers.spotter(player));
    CHECK(*trainers.spotter(player) == "youngster_joey");
    player.setLocation(Location{"route_1", {20, 9}, {}, {}, {}});
    CHECK(trainers.spotter(player) == "youngster_joey");
    player.setLocation(Location{"route_1", {20, 10}, {}, {}, {}});
    CHECK_FALSE(trainers.spotter(player));
    player.setLocation(Location{"route_1", {19, 8}, {}, {}, {}});
    CHECK_FALSE(trainers.spotter(player));
    player.setLocation(Location{"route_1", {30, 8}, {}, {}, {}});
    CHECK(trainers.spotter(player) == "bug_catcher_rick");
    player.setLocation(Location{"route_1", {30, 12}, {}, {}, {}});
    CHECK_FALSE(trainers.spotter(player));
}

TEST_CASE("trainers block the way and do not see through walls", "[trainer]") {
    auto game = seeded(4);
    Player player = playerAt(*game, "route_1", {20, 7});
    CHECK(game->world().move(player, Direction::Up).outcome == MoveOutcome::Blocked);
    CHECK(player.location().position == Position{20, 7});

    Player inside = enterBuilding(*game, {33, 20});
    CHECK_FALSE(game->trainerEncounters().spotter(inside));
    inside.setLocation(Location{"marlow_gym_inside", {8, 9}, "marlow_gym", "marlow", {33, 20}});
    CHECK(game->trainerEncounters().spotter(inside) == "leader_flint");
    inside.setLocation(Location{"marlow_gym_inside", {7, 9}, "marlow_gym", "marlow", {33, 20}});
    CHECK_FALSE(game->trainerEncounters().spotter(inside));
}

TEST_CASE("winning a challenge records the defeat and the rewards", "[trainer]") {
    auto game = seeded(5);
    ITrainerEncounterService& trainers = game->trainerEncounters();
    Player player = playerAt(*game, "route_1", {20, 8});
    player.receivePokemon(game->pokemonFactory().create("charizard", 60));
    auto pilot = createAiController(game->battleAis().create("greedy"));

    CHECK(trainers.canChallenge(player, "youngster_joey"));
    CHECK(trainers.canChallenge(player, "bug_catcher_rick"));
    CHECK_FALSE(trainers.canChallenge(player, "hiker_dave"));
    CHECK_THROWS_AS(trainers.challenge(player, "hiker_dave", *pilot), WorldError);

    const int before = player.money();
    CHECK(trainers.challenge(player, "youngster_joey", *pilot) == BattleOutcome::Won);
    CHECK(player.money() == before + game->data().trainer("youngster_joey").reward);
    CHECK(trainers.defeated(player, "youngster_joey"));
    CHECK(player.hasFlag("defeated:youngster_joey"));
    CHECK_FALSE(trainers.canChallenge(player, "youngster_joey"));
    CHECK_FALSE(trainers.spotter(player));
    CHECK_THROWS_AS(trainers.challenge(player, "youngster_joey", *pilot), WorldError);
}

TEST_CASE("the gym leader gives a badge and opens the town hall", "[trainer]") {
    auto game = seeded(6);
    Player player = enterBuilding(*game, {33, 20});
    player.receivePokemon(game->pokemonFactory().create("blastoise", 100));
    player.receivePokemon(game->pokemonFactory().create("charizard", 100));
    auto pilot = createAiController(game->battleAis().create("greedy"));

    REQUIRE(game->trainerEncounters().canChallenge(player, "leader_flint"));
    REQUIRE(game->trainerEncounters().challenge(player, "leader_flint", *pilot) == BattleOutcome::Won);
    CHECK(player.hasBadge("boulder"));
    CHECK(player.hasFlag("beat_flint"));

    game->world().leave(player);
    player.setLocation(Location{"marlow", {28, 10}, {}, {}, {}});
    CHECK(game->world().canEnter(player));
}

TEST_CASE("a lost challenge records nothing", "[trainer]") {
    auto game = seeded(6);
    Player player = enterBuilding(*game, {33, 20});
    player.receivePokemon(game->pokemonFactory().create("magikarp", 3));
    auto pilot = createAiController(game->battleAis().create("greedy"));

    CHECK(game->trainerEncounters().challenge(player, "leader_flint", *pilot) == BattleOutcome::Lost);
    CHECK_FALSE(player.hasBadge("boulder"));
    CHECK_FALSE(player.hasFlag("beat_flint"));
    CHECK_FALSE(game->trainerEncounters().defeated(player, "leader_flint"));
}

TEST_CASE("flags and defeats survive a save and load", "[story][save]") {
    auto game = seeded(7);
    Player player = game->trainerFactory().createPlayer("player", "Red");
    game->story().set(player, "has_starter");
    game->story().set(player, game->story().defeatedFlag("rival_blue"));

    Player loaded = game->saveService().deserialize(game->saveService().serialize(player));
    CHECK(loaded.flags() == player.flags());
    CHECK(game->trainerEncounters().defeated(loaded, "rival_blue"));
}

TEST_CASE("a version 3 save loads without flags", "[story][save]") {
    auto game = seeded(7);
    Player player = game->trainerFactory().createPlayer("player", "Red");
    game->story().set(player, "has_starter");
    std::string text = game->saveService().serialize(player);
    text = replaceOnce(text, "\"version\": 5", "\"version\": 3");

    Player loaded = game->saveService().deserialize(text);
    CHECK(loaded.flags().empty());
}

TEST_CASE("a save with an unknown flag is rejected", "[story][save]") {
    auto game = seeded(7);
    Player player = game->trainerFactory().createPlayer("player", "Red");
    game->story().set(player, "has_starter");
    const std::string text = game->saveService().serialize(player);
    CHECK_THROWS_WITH(game->saveService().deserialize(replaceOnce(text, "\"has_starter\"", "\"made_up\"")),
                      ContainsSubstring("unknown flag 'made_up'"));
}

TEST_CASE("shop, service, flag and trainer data are validated", "[world]") {
    auto mem = MemoryResourceProvider::fromEmbedded();

    SECTION("a building with an unknown shop") {
        mem.files["buildings/marlow_mart.json"] =
            replaceOnce(mem.files["buildings/marlow_mart.json"], "\"shop\": \"marlow_mart\"", "\"shop\": \"ghost_shop\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown shop 'ghost_shop'"));
    }
    SECTION("a hidden machine in a shop") {
        mem.files["shops/marlow_mart.json"] =
            replaceOnce(mem.files["shops/marlow_mart.json"], "\"item\": \"potion\"", "\"item\": \"hm_cut\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("hidden machine 'hm_cut' cannot be sold"));
    }
    SECTION("an item without a price") {
        mem.files["shops/marlow_mart.json"] =
            replaceOnce(mem.files["shops/marlow_mart.json"], "\"price\": 1500", "\"price\": 0");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("needs a price of at least 1"));
    }
    SECTION("an unknown item in a shop") {
        mem.files["shops/marlow_mart.json"] =
            replaceOnce(mem.files["shops/marlow_mart.json"], "\"item\": \"potion\"", "\"item\": \"zzz\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown item 'zzz' in shop"));
    }
    SECTION("an empty shop") {
        mem.files["shops/marlow_mart.json"] = R"({ "id": "marlow_mart", "nameKey": "shop.name.marlow_mart", "stock": [] })";
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("has no stock"));
    }
    SECTION("an unknown building service") {
        mem.files["buildings/marlow_center.json"] =
            replaceOnce(mem.files["buildings/marlow_center.json"], "\"heal\"", "\"teleport\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown service 'teleport'"));
    }
    SECTION("a duplicate building service") {
        mem.files["buildings/marlow_center.json"] =
            replaceOnce(mem.files["buildings/marlow_center.json"], "\"pc\"", "\"heal\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("duplicate service 'heal'"));
    }
    SECTION("a requirement with an unknown flag") {
        mem.files["maps/marlow.json"] =
            replaceOnce(mem.files["maps/marlow.json"], "\"beat_flint\"", "\"ghost_flag\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown flag 'ghost_flag'"));
    }
    SECTION("a negated requirement with an unknown flag") {
        mem.files["maps/marlow.json"] =
            replaceOnce(mem.files["maps/marlow.json"], "\"beat_flint\"", "\"!ghost_flag\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown flag 'ghost_flag'"));
    }
    SECTION("a duplicate flag") {
        mem.files["config/world.json"] =
            replaceOnce(mem.files["config/world.json"], "\"met_rival\"", "\"has_starter\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("duplicate flag 'has_starter'"));
    }
    SECTION("a flag name with a colon") {
        mem.files["config/world.json"] =
            replaceOnce(mem.files["config/world.json"], "\"met_rival\"", "\"defeated:x\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("invalid flag name"));
    }
    SECTION("a sell percent above 100") {
        mem.files["config/world.json"] =
            replaceOnce(mem.files["config/world.json"], "\"sellPercent\": 50", "\"sellPercent\": 101");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("sellPercent must be between 0 and 100"));
    }
    SECTION("an unknown trainer on a map") {
        mem.files["maps/route_1.json"] =
            replaceOnce(mem.files["maps/route_1.json"], "\"youngster_joey\"", "\"nobody\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown trainer 'nobody'"));
    }
    SECTION("an unknown direction") {
        mem.files["maps/route_1.json"] =
            replaceOnce(mem.files["maps/route_1.json"], "\"facing\": \"down\"", "\"facing\": \"sideways\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown direction 'sideways'"));
    }
    SECTION("no sight") {
        mem.files["maps/route_1.json"] =
            replaceOnce(mem.files["maps/route_1.json"], "\"sight\": 3", "\"sight\": 0");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("sight must be at least 1"));
    }
    SECTION("a trainer outside the map") {
        mem.files["maps/route_1.json"] =
            replaceOnce(mem.files["maps/route_1.json"], "\"x\": 20", "\"x\": 99");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("cannot stand at"));
    }
    SECTION("a trainer on a tree") {
        mem.files["maps/route_1.json"] =
            replaceOnce(mem.files["maps/route_1.json"], "\"y\": 6", "\"y\": 0");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("stands on a tile that cannot be walked"));
    }
    SECTION("a trainer placed twice") {
        mem.files["maps/route_1.json"] =
            replaceOnce(mem.files["maps/route_1.json"], "\"bug_catcher_rick\"", "\"youngster_joey\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("placed twice"));
    }
}

TEST_CASE("fly takes the player to a visited place", "[fly]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    CHECK(player.hasVisited("dawnbrook"));
    CHECK(game->world().flyDestinations(player) == std::vector<std::string>{"dawnbrook"});
    CHECK_FALSE(game->world().canFly(player));
    CHECK_THROWS_AS(game->world().flyTo(player, "dawnbrook"), WorldError);

    Pokemon flyer = game->pokemonFactory().create("pidgey", 3);
    REQUIRE(flyer.learnMove("fly"));
    player.receivePokemon(std::move(flyer));
    CHECK(game->world().canFly(player));
    CHECK_THROWS_AS(game->world().flyTo(player, "marlow"), WorldError);
    CHECK_THROWS_AS(game->world().flyTo(player, "nowhere"), WorldError);

    const MapExit* toMarlow = nullptr;
    for (const MapExit& exit : game->data().map("route_1").exits)
        if (exit.toMap == "marlow") toMarlow = &exit;
    REQUIRE(toMarlow != nullptr);
    bool warped = false;
    for (Direction d : {Direction::Up, Direction::Down, Direction::Left, Direction::Right}) {
        const Direction back = d == Direction::Up ? Direction::Down : d == Direction::Down ? Direction::Up
                              : d == Direction::Left ? Direction::Right : Direction::Left;
        player.setLocation(Location{"route_1", toMarlow->at.step(back), {}, {}, {}});
        if (game->world().check(player, d).outcome == MoveOutcome::Warped) {
            REQUIRE(game->world().move(player, d).outcome == MoveOutcome::Warped);
            warped = true;
            break;
        }
    }
    REQUIRE(warped);
    CHECK_FALSE(player.hasVisited("marlow"));
    game->events().run(player, "map_enter", player.location().mapId);
    CHECK(player.hasVisited("marlow"));
    CHECK(game->world().flyDestinations(player) == std::vector<std::string>{"dawnbrook", "marlow"});

    game->world().flyTo(player, "dawnbrook");
    CHECK(player.location().mapId == "dawnbrook");
    CHECK(player.location().position == game->data().worldConfig().findFlyPoint("dawnbrook")->get().position);
    CHECK_FALSE(player.location().inBuilding());

    const Player loaded = game->saveService().deserialize(game->saveService().serialize(player));
    CHECK(loaded.hasVisited("marlow"));
}

TEST_CASE("fly is refused indoors and while the world is frozen", "[fly]") {
    auto game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    Pokemon flyer = game->pokemonFactory().create("pidgey", 3);
    REQUIRE(flyer.learnMove("fly"));
    player.receivePokemon(std::move(flyer));
    player.markVisited("marlow");

    player.setLocation(Location{"dawnbrook", game->data().map("dawnbrook").buildings.front().door, {}, {}, {}});
    REQUIRE(game->world().canEnter(player));
    game->world().enter(player);
    CHECK_FALSE(game->world().canFly(player));
    game->world().leave(player);
    CHECK(game->world().canFly(player));

    struct Pause final : IDescriptiveEvent {
        std::string id() const override { return "pause"; }
        void run(DescriptiveContext&) override {}
    };
    game->descriptiveEvents().add(std::make_unique<Pause>());
    game->descriptiveEvents().start(player, "pause");
    CHECK_FALSE(game->world().canFly(player));
    CHECK_THROWS_AS(game->world().flyTo(player, "marlow"), WorldError);
}

TEST_CASE("fly points are validated", "[fly]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string original = mem.files["config/world.json"];
    auto attempt = [&](const std::string& from, const std::string& to) {
        mem.files["config/world.json"] = replaceOnce(original, from, to);
        return load(mem);
    };
    CHECK_THROWS_WITH(attempt("\"map\": \"marlow\"", "\"map\": \"nowhere\""), ContainsSubstring("fly point"));
    CHECK_THROWS_WITH(attempt("\"map\": \"marlow\"", "\"map\": \"dawnbrook\""), ContainsSubstring("duplicate fly point"));
    CHECK_THROWS_WITH(attempt("\"x\": 20,\n      \"y\": 12", "\"x\": 0,\n      \"y\": 0"), ContainsSubstring("fly point"));
}
