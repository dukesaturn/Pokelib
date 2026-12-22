#pragma once

#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/interfaces/ISaveService.hpp"

namespace pokelib {

struct SaveSlotInfo {
    std::string slot;
    std::filesystem::path file;
    bool valid = false;
    std::string error;
    SaveSummary summary;
    std::filesystem::file_time_type modified;
};

class ISaveSlotService {
public:
    virtual ~ISaveSlotService() = default;

    virtual const std::filesystem::path& directory() const noexcept = 0;
    virtual std::filesystem::path path(std::string_view slot) const = 0;
    virtual bool exists(std::string_view slot) const = 0;
    virtual std::vector<SaveSlotInfo> list() const = 0;

    virtual void save(std::string_view slot, const GameState& state) const = 0;
    virtual GameState load(std::string_view slot) const = 0;
    virtual bool remove(std::string_view slot) const = 0;
};

}
