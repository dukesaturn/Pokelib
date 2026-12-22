#pragma once

#include <compare>
#include <optional>
#include <string>
#include <string_view>

namespace pokelib {

class Status {
public:
    Status() : id_("none") {}
    explicit Status(std::string id) : id_(std::move(id)) {}

    const std::string& id() const noexcept { return id_; }
    bool isNone() const noexcept { return id_ == "none"; }

    bool operator==(const Status&) const = default;
    auto operator<=>(const Status&) const = default;

    static const Status None;
    static const Status Burn;
    static const Status Freeze;
    static const Status Paralysis;
    static const Status Poison;
    static const Status BadPoison;
    static const Status Sleep;

private:
    std::string id_;
};

std::string statusId(const Status& status);
std::optional<Status> statusFromId(std::string_view id) noexcept;

}
