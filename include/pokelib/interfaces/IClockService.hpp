#pragma once

#include "pokelib/model/GameState.hpp"
#include "pokelib/model/WorldData.hpp"

namespace pokelib {

class IClockService {
public:
    virtual ~IClockService() = default;

    virtual int day(const GameState& state) const = 0;
    virtual int hour(const GameState& state) const = 0;
    virtual int minute(const GameState& state) const = 0;
    virtual const TimePeriod& period(const GameState& state) const = 0;

    virtual void advance(GameState& state, int realSeconds) const = 0;
    virtual void skipMinutes(GameState& state, int gameMinutes) const = 0;
    virtual void setTime(GameState& state, int hour, int minute = 0) const = 0;
};

}
