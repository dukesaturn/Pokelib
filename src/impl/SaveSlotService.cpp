#include <algorithm>
#include <cctype>
#include <system_error>

#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class SaveSlotService final : public ISaveSlotService {
public:
    SaveSlotService(const ISaveService& saves, std::filesystem::path directory)
        : saves_(saves), directory_(std::move(directory)) {}

    const std::filesystem::path& directory() const noexcept override { return directory_; }

    std::filesystem::path path(std::string_view slot) const override {
        const bool valid = !slot.empty() && slot.size() <= 32 &&
                           std::all_of(slot.begin(), slot.end(), [](char c) {
                               return std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '-';
                           });
        if (!valid) throw SaveError("invalid save slot name '" + std::string(slot) + "'");
        return directory_ / (std::string(slot) + ".json");
    }

    bool exists(std::string_view slot) const override { return std::filesystem::is_regular_file(path(slot)); }

    std::vector<SaveSlotInfo> list() const override {
        std::vector<SaveSlotInfo> out;
        std::error_code error;
        if (!std::filesystem::is_directory(directory_, error)) return out;
        for (const auto& entry : std::filesystem::directory_iterator(directory_, error)) {
            if (!entry.is_regular_file() || entry.path().extension() != ".json") continue;
            const std::string name = entry.path().stem().string();
            try {
                path(name);
            } catch (const SaveError&) {
                continue;
            }
            SaveSlotInfo info;
            info.slot = name;
            info.file = entry.path();
            info.modified = entry.last_write_time();
            try {
                info.summary = saves_.get().describe(entry.path());
                info.valid = true;
            } catch (const SaveError& e) {
                info.error = e.what();
            }
            out.push_back(std::move(info));
        }
        std::sort(out.begin(), out.end(), [](const SaveSlotInfo& a, const SaveSlotInfo& b) {
            return a.modified != b.modified ? a.modified > b.modified : a.slot < b.slot;
        });
        return out;
    }

    void save(std::string_view slot, const GameState& state) const override {
        const std::filesystem::path file = path(slot);
        std::error_code error;
        std::filesystem::create_directories(directory_, error);
        if (error) throw SaveError("cannot create the save directory: " + error.message());
        saves_.get().save(state, file);
    }

    GameState load(std::string_view slot) const override {
        const std::filesystem::path file = path(slot);
        if (!std::filesystem::is_regular_file(file)) throw SaveError("no such save slot '" + std::string(slot) + "'");
        return saves_.get().loadState(file);
    }

    bool remove(std::string_view slot) const override {
        std::error_code error;
        return std::filesystem::remove(path(slot), error) && !error;
    }

private:
    std::reference_wrapper<const ISaveService> saves_;
    std::filesystem::path directory_;
};

}

}

std::unique_ptr<ISaveSlotService> createSaveSlotService(const ISaveService& saves, std::filesystem::path directory) {
    return std::make_unique<impl::SaveSlotService>(saves, std::move(directory));
}

}
