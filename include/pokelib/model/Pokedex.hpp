#pragma once

#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/model/TrainerId.hpp"

namespace pokelib {

class IDataRepository;

enum class DexStatus { Unseen, Seen, Caught };

struct DexEntry {
    int dexNumber;
    std::string speciesId;
    DexStatus status;
};

class Pokedex {
public:
    explicit Pokedex(const IDataRepository& data, TrainerId ownerId = {});

    const TrainerId& ownerId() const noexcept { return ownerId_; }

    DexStatus status(std::string_view speciesId) const;
    bool markSeen(std::string_view speciesId);
    bool markCaught(std::string_view speciesId);

    int seenCount() const;
    int caughtCount() const;
    int totalSpecies() const;

    std::vector<DexEntry> entries() const;

private:
    std::reference_wrapper<const IDataRepository> data_;
    TrainerId ownerId_;
    std::map<std::string, DexStatus, std::less<>> status_;
};

}
