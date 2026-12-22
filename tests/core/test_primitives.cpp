#include <catch2/catch_test_macros.hpp>

#include <string>

#include "pokelib/core/BoundedValue.hpp"
#include "pokelib/core/Registry.hpp"
#include "pokelib/core/TurnOrder.hpp"

using namespace pokelib::core;

namespace {

struct Animal {
    virtual ~Animal() = default;
    virtual std::string name() const = 0;
};

struct Dog final : Animal {
    explicit Dog(int legs) : legs(legs) {}
    std::string name() const override { return "dog" + std::to_string(legs); }
    int legs;
};

}

TEST_CASE("registry creates products by id", "[primitives]") {
    Registry<Animal, int> registry;
    CHECK_FALSE(registry.has("dog"));
    registry.add("dog", [](int legs) { return std::make_unique<Dog>(legs); });
    CHECK(registry.has("dog"));
    CHECK(registry.create("dog", 4)->name() == "dog4");
    CHECK(registry.ids() == std::vector<std::string>{"dog"});
    CHECK_THROWS_AS(registry.create("cat", 4), std::out_of_range);

    registry.add("dog", [](int) { return std::make_unique<Dog>(3); });
    CHECK(registry.create("dog", 4)->name() == "dog3");
    CHECK(registry.ids().size() == 1);
}

TEST_CASE("turn order sorts by keys descending", "[primitives]") {
    TurnOrder<std::string> order;
    order.add("slow", {0, 10});
    order.add("quick", {1, 0});
    order.add("fast", {0, 50});
    CHECK(order.size() == 3);
    const auto result = order.resolve([](int, int) { return 0; });
    CHECK(result == std::vector<std::string>{"quick", "fast", "slow"});
    CHECK(order.size() == 0);
}

TEST_CASE("turn order breaks ties with the random source", "[primitives]") {
    auto run = [](int firstDraw, int secondDraw) {
        TurnOrder<std::string> order;
        order.add("a", {5});
        order.add("b", {5});
        int calls = 0;
        return order.resolve([&](int, int) { return calls++ == 0 ? firstDraw : secondDraw; });
    };
    CHECK(run(10, 1) == std::vector<std::string>{"a", "b"});
    CHECK(run(1, 10) == std::vector<std::string>{"b", "a"});
}

TEST_CASE("bounded changes clamp and report", "[primitives]") {
    int value = 4;
    auto change = applyBounded(value, 1, -6, 6);
    CHECK(change.changed());
    CHECK(value == 5);
    change = applyBounded(value, 5, -6, 6);
    CHECK(value == 6);
    CHECK(change.before == 5);
    CHECK(change.after == 6);
    change = applyBounded(value, 2, -6, 6);
    CHECK_FALSE(change.changed());
    change = applyBounded(value, -20, -6, 6);
    CHECK(value == -6);
}
