#include <catch2/catch_test_macros.hpp>

#include "Components.hpp"

using namespace pokelib;

TEST_CASE("same seed produces the same sequence", "[random]") {
    auto a = createSeededRandom(123);
    auto b = createSeededRandom(123);
    for (int i = 0; i < 100; ++i) CHECK(a->nextInt(0, 1000) == b->nextInt(0, 1000));
}

TEST_CASE("nextInt stays within bounds", "[random]") {
    auto r = createSeededRandom(1);
    for (int i = 0; i < 1000; ++i) {
        const int v = r->nextInt(5, 8);
        CHECK(v >= 5);
        CHECK(v <= 8);
    }
    CHECK(r->nextInt(3, 3) == 3);
    CHECK_THROWS_AS(r->nextInt(2, 1), std::invalid_argument);
}

TEST_CASE("chance handles the extremes and is roughly calibrated", "[random]") {
    auto r = createSeededRandom(2);
    for (int i = 0; i < 100; ++i) {
        CHECK_FALSE(r->chance(0));
        CHECK_FALSE(r->chance(-5));
        CHECK(r->chance(100));
        CHECK(r->chance(150));
    }
    int hits = 0;
    for (int i = 0; i < 10000; ++i) hits += r->chance(25) ? 1 : 0;
    CHECK(hits > 2200);
    CHECK(hits < 2800);
}

TEST_CASE("nextDouble stays in the unit interval", "[random]") {
    auto r = createRandom();
    for (int i = 0; i < 1000; ++i) {
        const double v = r->nextDouble();
        CHECK(v >= 0.0);
        CHECK(v < 1.0);
    }
}
