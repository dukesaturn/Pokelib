#pragma once

namespace pokelib {

class IRandom {
public:
    virtual ~IRandom() = default;

    virtual int nextInt(int minInclusive, int maxInclusive) = 0;
    virtual bool chance(int percent) = 0;
    virtual double nextDouble() = 0;
};

}
