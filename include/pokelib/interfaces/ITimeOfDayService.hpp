#pragma once

#include <string>
#include <vector>

#include "pokelib/model/WorldData.hpp"

namespace pokelib {

class ITimeOfDayService {
public:
    virtual ~ITimeOfDayService() = default;

    virtual const std::vector<TimePeriod>& periods() const = 0;
    virtual const TimePeriod& periodAt(int hour) const = 0;
    virtual bool matches(const std::vector<std::string>& periodIds, int hour) const = 0;
};

}
