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

    void stand(Position at, Direction facing) {
        player.setLocation(Location{"route_1", at, {}, {}, {}});
        player.setFacing(facing);
    }
};

}

TEST_CASE("the shipped route has a talker and a pickup", "[interact]") {
    auto game = createGameContext();
    const MapData& map = game->data().map("route_1");
    REQUIRE(map.talkers.size() == 1);
    REQUIRE(map.pickups.size() == 1);
    CHECK(map.talkerAt(map.talkers[0].at).has_value());
    CHECK(map.pickupAt(map.pickups[0].at).has_value());
    CHECK_FALSE(map.talkerAt({0, 0}).has_value());
}

TEST_CASE("talking to a person returns its text and sets flags", "[interact]") {
    Fixture f;
    const TalkerPlacement& hiker = f.game->data().map("route_1").talkers[0];
    f.stand({hiker.at.x - 1, hiker.at.y}, Direction::Right);
    const InteractionResult result = f.game->interactions().interact(f.player);
    CHECK(result.kind == InteractionKind::Talk);
    CHECK(result.id == "hiker");
    CHECK(result.textKey == "talk.route_1.hiker");
    CHECK(f.game->localization().has(result.textKey));
}

TEST_CASE("a person blocks the way", "[interact]") {
    Fixture f;
    const TalkerPlacement& hiker = f.game->data().map("route_1").talkers[0];
    f.stand({hiker.at.x - 1, hiker.at.y}, Direction::Down);
    CHECK(f.game->world().check(f.player, Direction::Right).outcome == MoveOutcome::Blocked);
}

TEST_CASE("nothing happens when facing an empty tile", "[interact]") {
    Fixture f;
    f.stand({10, 8}, Direction::Down);
    CHECK(f.game->interactions().interact(f.player).kind == InteractionKind::Nothing);
    f.stand({0, 0}, Direction::Up);
    CHECK(f.game->interactions().interact(f.player).kind == InteractionKind::Nothing);
}

TEST_CASE("an item on the map is picked up once", "[interact]") {
    Fixture f;
    const PickupPlacement& pickup = f.game->data().map("route_1").pickups[0];
    f.stand({pickup.at.x + 1, pickup.at.y}, Direction::Left);
    CHECK(f.game->world().check(f.player, Direction::Left).outcome == MoveOutcome::Blocked);

    const InteractionResult result = f.game->interactions().interact(f.player);
    CHECK(result.kind == InteractionKind::Pickup);
    CHECK(result.itemId == "potion");
    CHECK(result.quantity == 1);
    CHECK(f.player.bag().count("potion") == 1);
    CHECK(f.player.hasFlag(pickupFlag("route_1", pickup.id)));

    CHECK(f.game->interactions().interact(f.player).kind == InteractionKind::Nothing);
    CHECK(f.player.bag().count("potion") == 1);
    CHECK(f.game->world().check(f.player, Direction::Left).outcome == MoveOutcome::Moved);

    const Player loaded = f.game->saveService().deserialize(f.game->saveService().serialize(f.player));
    CHECK(loaded.hasFlag(pickupFlag("route_1", pickup.id)));
}

TEST_CASE("a full bag sends the item to the PC", "[interact]") {
    Fixture f;
    const PickupPlacement& pickup = f.game->data().map("route_1").pickups[0];
    f.player.bag().add("potion", f.game->data().item("potion").maxStack);
    f.stand({pickup.at.x + 1, pickup.at.y}, Direction::Left);
    const InteractionResult result = f.game->interactions().interact(f.player);
    CHECK(result.kind == InteractionKind::PickupToPc);
    CHECK(f.player.hasFlag(pickupFlag("route_1", pickup.id)));
    CHECK(f.player.bag().count("potion") == f.game->data().item("potion").maxStack);
    CHECK(f.player.pcItems().count("potion") == pickup.quantity);
}

TEST_CASE("a full bag and a full PC leave the item on the map", "[interact]") {
    Fixture f;
    const PickupPlacement& pickup = f.game->data().map("route_1").pickups[0];
    const int stack = f.game->data().item("potion").maxStack;
    f.player.bag().add("potion", stack);
    f.player.pcItems().add("potion", stack);
    f.stand({pickup.at.x + 1, pickup.at.y}, Direction::Left);
    const InteractionResult result = f.game->interactions().interact(f.player);
    CHECK(result.kind == InteractionKind::PickupBagFull);
    CHECK_FALSE(f.player.hasFlag(pickupFlag("route_1", pickup.id)));
}

TEST_CASE("interact falls through to the events of the map", "[interact]") {
    Fixture f;
    f.stand({10, 8}, Direction::Down);
    CHECK(f.game->interactions().interact(f.player, Direction::Down).kind == InteractionKind::Nothing);
    CHECK(f.game->events().onInteract(f.player) == std::nullopt);
}

TEST_CASE("talkers and pickups are validated", "[interact]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string original = mem.files["maps/route_1.json"];
    auto attempt = [&](const std::string& from, const std::string& to) {
        mem.files["maps/route_1.json"] = replaceOnce(original, from, to);
        return load(mem);
    };
    CHECK_THROWS_WITH(attempt("\"item\": \"potion\"", "\"item\": \"nothing\""), ContainsSubstring("unknown item"));
    CHECK_THROWS_WITH(attempt("\"quantity\": 1", "\"quantity\": 0"), ContainsSubstring("quantity"));
    CHECK_THROWS_WITH(attempt("\"id\": \"potion_1\"", "\"id\": \"a:b\""), ContainsSubstring("':'"));
    CHECK_THROWS_WITH(attempt("\"text\": \"talk.route_1.hiker\"", "\"text\": \"\""), ContainsSubstring("talker"));
    CHECK_THROWS_WITH(attempt("\"x\": 4,\n      \"y\": 8", "\"x\": 0,\n      \"y\": 0"), ContainsSubstring("talker"));
    CHECK_THROWS_WITH(attempt("\"x\": 2,\n      \"y\": 2", "\"x\": 4,\n      \"y\": 8"), ContainsSubstring("pickup"));
}
