#include <catch2/catch_test_macros.hpp>

#include "pokelib/version.hpp"

TEST_CASE("the library exposes a version", "[smoke]") {
    REQUIRE_FALSE(pokelib::version().empty());
    CHECK(pokelib::version() == "0.1.0");
}
