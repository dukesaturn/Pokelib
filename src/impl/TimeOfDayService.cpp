#include <algorithm>
#include <stdexcept>

#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class TimeOfDayService final : public ITimeOfDayService {
public:
    explicit TimeOfDayService(const IDataRepository& data) : data_(data) {}

    const std::vector<TimePeriod>& periods() const override { return data_.worldConfig().timeOfDay; }

    const TimePeriod& periodAt(int hour) const override {
        if (hour < 0 || hour > 23) throw std::out_of_range("hour must be between 0 and 23");
        const auto& all = periods();
        return *std::ranges::find_if(all, [&](const TimePeriod& period) { return period.contains(hour); });
    }

    bool matches(const std::vector<std::string>& periodIds, int hour) const override {
        if (periodIds.empty()) return true;
        return std::ranges::find(periodIds, periodAt(hour).id) != periodIds.end();
    }

private:
    const IDataRepository& data_;
};

}
}

std::unique_ptr<ITimeOfDayService> createTimeOfDayService(const IDataRepository& data) {
    return std::make_unique<impl::TimeOfDayService>(data);
}

}
