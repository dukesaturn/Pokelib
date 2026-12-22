#include <random>
#include <stdexcept>

#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class Mt19937Random final : public IRandom {
public:
    explicit Mt19937Random(std::uint64_t seed) : engine_(seed) {}

    int nextInt(int minInclusive, int maxInclusive) override {
        if (minInclusive > maxInclusive) throw std::invalid_argument("nextInt: min > max");
        return std::uniform_int_distribution<int>(minInclusive, maxInclusive)(engine_);
    }

    bool chance(int percent) override {
        if (percent <= 0) return false;
        if (percent >= 100) return true;
        return nextInt(1, 100) <= percent;
    }

    double nextDouble() override { return std::uniform_real_distribution<double>(0.0, 1.0)(engine_); }

private:
    std::mt19937_64 engine_;
};

}
}

std::unique_ptr<IRandom> createRandom() {
    std::random_device device;
    const std::uint64_t seed = (static_cast<std::uint64_t>(device()) << 32) | device();
    return std::make_unique<impl::Mt19937Random>(seed);
}

std::unique_ptr<IRandom> createSeededRandom(std::uint64_t seed) {
    return std::make_unique<impl::Mt19937Random>(seed);
}

}
