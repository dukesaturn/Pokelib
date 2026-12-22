#pragma once

#include <memory>
#include <optional>
#include <string>
#include <string_view>

#include "pokelib/interfaces/IDescriptiveEvent.hpp"
#include "pokelib/model/WorldError.hpp"

namespace pokelib {

enum class DescriptivePhase { Idle, Prepared };

class IDescriptiveEventService {
public:
    virtual ~IDescriptiveEventService() = default;

    virtual void add(std::unique_ptr<IDescriptiveEvent> event) = 0;
    virtual bool has(std::string_view eventId) const = 0;

    virtual void start(Player& player, std::string_view eventId) = 0;
    virtual void execute(Player& player) = 0;
    virtual void cancel() = 0;

    virtual void then(std::string_view eventId) = 0;
    virtual bool hasNext() const = 0;
    virtual void startNext(Player& player) = 0;

    virtual DescriptivePhase phase() const = 0;
    virtual std::optional<std::string> active() const = 0;
    virtual bool frozen() const = 0;

    virtual bool hasRun(const Player& player, std::string_view eventId) const = 0;
};

}
