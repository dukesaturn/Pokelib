#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "pokelib/core/BoundedValue.hpp"
#include "pokelib/core/Registry.hpp"
#include "pokelib/core/TurnOrder.hpp"

namespace {

struct Greeter {
    virtual ~Greeter() = default;
    virtual std::string greet() const = 0;
};

struct English final : Greeter {
    std::string greet() const override { return "hello"; }
};

struct Italian final : Greeter {
    std::string greet() const override { return "ciao"; }
};

}

int main() {
    using namespace pokelib::core;

    Registry<Greeter> registry;
    registry.add("en", [] { return std::make_unique<English>(); });
    registry.add("it", [] { return std::make_unique<Italian>(); });
    for (const auto& id : registry.ids()) std::cout << id << ": " << registry.create(id)->greet() << '\n';

    TurnOrder<std::string> order;
    order.add("tackle (speed 40)", {0, 40});
    order.add("quick attack (speed 10)", {1, 10});
    order.add("scratch (speed 40)", {0, 40});
    int seed = 7;
    for (const auto& entry : order.resolve([&](int low, int high) { return low + (seed++ * 31) % (high - low + 1); }))
        std::cout << entry << '\n';

    int stage = 5;
    for (int delta : {1, 1, -13}) {
        const BoundedChange change = applyBounded(stage, delta, -6, 6);
        std::cout << "stage " << change.before << " -> " << change.after
                  << (change.changed() ? "" : " (unchanged)") << '\n';
    }
    return 0;
}
