#include <catch2/catch_test_macros.hpp>

#include "pokelib/Services.hpp"

using namespace pokelib;

TEST_CASE("bag add count and remove", "[bag]") {
    auto game = createGameContext();
    Bag bag(game->data());
    CHECK(bag.empty());
    CHECK(bag.count("potion") == 0);
    CHECK_FALSE(bag.has("potion"));

    CHECK(bag.add("potion", 3) == 3);
    CHECK(bag.add("potion") == 1);
    CHECK(bag.count("potion") == 4);
    CHECK(bag.has("potion"));
    CHECK_FALSE(bag.empty());

    CHECK(bag.remove("potion", 2));
    CHECK(bag.count("potion") == 2);
    CHECK_FALSE(bag.remove("potion", 5));
    CHECK(bag.count("potion") == 2);
    CHECK(bag.remove("potion", 2));
    CHECK(bag.empty());
    CHECK_FALSE(bag.remove("potion"));
}

TEST_CASE("bag respects stack limits", "[bag]") {
    auto game = createGameContext();
    Bag bag(game->data());
    const int limit = game->data().gameConfig().maxItemStack;

    CHECK(bag.add("potion", limit + 50) == limit);
    CHECK(bag.count("potion") == limit);
    CHECK(bag.add("potion", 1) == 0);

    CHECK(bag.add("bicycle", 5) == 1);
    CHECK(bag.count("bicycle") == 1);
    CHECK(bag.add("bicycle") == 0);
}

TEST_CASE("bag validates its input", "[bag]") {
    auto game = createGameContext();
    Bag bag(game->data());
    CHECK_THROWS_AS(bag.add("nope"), DataError);
    CHECK_THROWS_AS(bag.add("potion", 0), std::invalid_argument);
    CHECK_THROWS_AS(bag.add("potion", -2), std::invalid_argument);
    CHECK_THROWS_AS(bag.remove("potion", 0), std::invalid_argument);
    CHECK(bag.empty());
}

TEST_CASE("bag pockets group items by category", "[bag]") {
    auto game = createGameContext();
    Bag bag(game->data());
    bag.add("super_potion", 2);
    bag.add("potion", 5);
    bag.add("poke_ball", 10);
    bag.add("thunder_stone");

    auto medicine = bag.pocket(ItemCategory::Medicine);
    REQUIRE(medicine.size() == 2);
    CHECK(medicine[0].itemId == "potion");
    CHECK(medicine[0].quantity == 5);
    CHECK(medicine[1].itemId == "super_potion");

    CHECK(bag.pocket(ItemCategory::Ball).size() == 1);
    CHECK(bag.pocket(ItemCategory::Evolution).size() == 1);
    CHECK(bag.pocket(ItemCategory::Key).empty());
    CHECK(bag.entries().size() == 4);
}
