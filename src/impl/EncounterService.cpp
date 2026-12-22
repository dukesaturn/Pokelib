#include <algorithm>

#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class EncounterService final : public IEncounterService {
public:
    EncounterService(const IDataRepository& data, const ITimeOfDayService& time, const IClockService& clock,
                     const IWorldService& world, IRandom& random, const IPokemonFactory& pokemonFactory)
        : data_(data), time_(time), clock_(clock), world_(world), random_(random), pokemonFactory_(pokemonFactory) {}

    std::vector<EncounterEntry> table(std::string_view mapId, std::string_view kind, int hour) const override {
        std::vector<EncounterEntry> entries;
        for (const auto& species : data_.allSpecies())
            for (const auto& encounter : species.encounters)
                if (encounter.mapId == mapId && encounter.kind == kind && time_.matches(encounter.periods, hour))
                    entries.push_back({species.id, encounter.minLevel, encounter.maxLevel, encounter.weight});
        return entries;
    }

    std::optional<Pokemon> roll(std::string_view mapId, std::string_view kind, int hour) const override {
        const std::vector<EncounterEntry> entries = table(mapId, kind, hour);
        if (entries.empty()) return std::nullopt;
        int total = 0;
        for (const auto& entry : entries) total += entry.weight;
        int pick = random_.nextInt(1, total);
        for (const auto& entry : entries) {
            pick -= entry.weight;
            if (pick <= 0)
                return pokemonFactory_.create(entry.speciesId, random_.nextInt(entry.minLevel, entry.maxLevel));
        }
        return std::nullopt;
    }

    std::optional<Pokemon> onStep(Player& player, int hour) const override {
        const bool repelled = player.repelSteps() > 0;
        if (repelled) player.setRepelSteps(player.repelSteps() - 1);
        const Location& location = player.location();
        const TileData& tile = world_.tileAt(player, location.position);
        if (tile.encounter.empty()) return std::nullopt;
        const int chance = std::clamp(tile.encounterChance * rateModifier(player) / 100, 0, 100);
        if (!random_.chance(chance)) return std::nullopt;
        std::optional<Pokemon> wild = roll(location.mapId, tile.encounter, hour);
        if (wild && repelled && wild->level() < leadLevel(player)) return std::nullopt;
        return wild;
    }

    std::optional<Pokemon> onStep(GameState& state) const override {
        return onStep(state.player(), clock_.hour(state));
    }

    bool canFish(const Player& player, std::string_view rodItemId) const override {
        const auto item = data_.findItem(rodItemId);
        if (!item || !item->get().rod || !player.bag().has(rodItemId)) return false;
        if (const auto building = world_.currentBuilding(player); building && !building->get().hasInterior())
            return false;
        const MapData& map = world_.currentMap(player);
        const Position front = player.front();
        if (!map.inBounds(front)) return false;
        return world_.tileAt(player, front).kind == TileKind::Water;
    }

    std::optional<Pokemon> fish(Player& player, std::string_view rodItemId, int hour) const override {
        if (!canFish(player, rodItemId)) throw WorldError("the player cannot fish here with that item");
        const RodData& rod = *data_.item(rodItemId).rod;
        if (!random_.chance(rod.biteChance)) return std::nullopt;
        return roll(player.location().mapId, rod.encounterKind, hour);
    }

    std::optional<Pokemon> fish(GameState& state, std::string_view rodItemId) const override {
        return fish(state.player(), rodItemId, clock_.hour(state));
    }

    bool useRepel(Player& player, std::string_view itemId) const override {
        const ItemData& item = data_.item(itemId);
        if (!item.repel) throw WorldError("item '" + std::string(itemId) + "' is not a repel");
        if (!player.bag().remove(itemId)) return false;
        player.setRepelSteps(item.repel->steps);
        return true;
    }

private:
    static int leadLevel(const Player& player) {
        const auto lead = player.firstAbleIndex();
        return lead ? player.party()[*lead].level() : 0;
    }

    int rateModifier(const Player& player) const {
        const auto lead = player.firstAbleIndex();
        if (!lead) return 100;
        const AbilityData& ability = data_.ability(player.party()[*lead].abilityId());
        int percent = 100;
        for (const AbilityEffect& effect : ability.effects)
            if (const auto* rate = std::get_if<EncounterRateAbility>(&effect)) percent = percent * rate->percent / 100;
        return percent;
    }

    const IDataRepository& data_;
    const ITimeOfDayService& time_;
    const IClockService& clock_;
    const IWorldService& world_;
    IRandom& random_;
    const IPokemonFactory& pokemonFactory_;
};

}
}

std::unique_ptr<IEncounterService> createEncounterService(const IDataRepository& data, const ITimeOfDayService& time,
                                                          const IClockService& clock, const IWorldService& world,
                                                          IRandom& random, const IPokemonFactory& pokemonFactory) {
    return std::make_unique<impl::EncounterService>(data, time, clock, world, random, pokemonFactory);
}

}
