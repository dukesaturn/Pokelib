#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

constexpr long long kSecondsPerDay = 86400;

class ClockService final : public IClockService {
public:
    ClockService(const IDataRepository& data, const ITimeOfDayService& time, std::function<IEventService&()> events)
        : data_(data), time_(time), events_(std::move(events)) {}

    int day(const GameState& state) const override { return static_cast<int>(state.gameSeconds() / kSecondsPerDay); }

    int hour(const GameState& state) const override {
        return static_cast<int>(state.gameSeconds() % kSecondsPerDay / 3600);
    }

    int minute(const GameState& state) const override {
        return static_cast<int>(state.gameSeconds() % 3600 / 60);
    }

    const TimePeriod& period(const GameState& state) const override { return time_.periodAt(hour(state)); }

    void advance(GameState& state, int realSeconds) const override {
        if (realSeconds < 0) throw std::invalid_argument("cannot advance by a negative time");
        const std::string before = period(state).id;
        state.addPlayTime(realSeconds);
        state.setGameSeconds(state.gameSeconds() +
                             static_cast<long long>(realSeconds) * data_.worldConfig().clock.gameSecondsPerSecond);
        announce(state, before);
    }

    void skipMinutes(GameState& state, int gameMinutes) const override {
        if (gameMinutes < 0) throw std::invalid_argument("cannot skip a negative time");
        const std::string before = period(state).id;
        state.setGameSeconds(state.gameSeconds() + static_cast<long long>(gameMinutes) * 60);
        announce(state, before);
    }

    void setTime(GameState& state, int hourOfDay, int minuteOfHour) const override {
        if (hourOfDay < 0 || hourOfDay > 23) throw std::out_of_range("hour must be between 0 and 23");
        if (minuteOfHour < 0 || minuteOfHour > 59) throw std::out_of_range("minute must be between 0 and 59");
        const long long startOfDay = state.gameSeconds() / kSecondsPerDay * kSecondsPerDay;
        const std::string before = period(state).id;
        state.setGameSeconds(startOfDay + hourOfDay * 3600LL + minuteOfHour * 60LL);
        announce(state, before);
    }

private:
    void announce(GameState& state, const std::string& before) const {
        const std::string& now = period(state).id;
        if (now != before && events_) events_().run(state.player(), "time_of_day_changed", now);
    }

    const IDataRepository& data_;
    const ITimeOfDayService& time_;
    std::function<IEventService&()> events_;
};

}
}

std::unique_ptr<IClockService> createClockService(const IDataRepository& data, const ITimeOfDayService& time,
                                                std::function<IEventService&()> events) {
    return std::make_unique<impl::ClockService>(data, time, std::move(events));
}

}
