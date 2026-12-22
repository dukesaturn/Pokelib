#pragma once

#include <array>
#include <filesystem>
#include <functional>
#include <initializer_list>
#include <map>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#include <emscripten/val.h>

#include "pokelib/Services.hpp"

namespace pokejs {

using emscripten::val;
using namespace pokelib;

val toJs(const Position& v);
val toJs(const Location& v);
val toJs(const TileChange& v);
val toJs(const InflictStatusEffect& v);
val toJs(const StatStageEffect& v);
val toJs(const DrainEffect& v);
val toJs(const RecoilEffect& v);
val toJs(const RecoilMaxHpEffect& v);
val toJs(const SetWeatherEffect& v);
val toJs(const HealEffect& v);
val toJs(const MultiHitEffect& v);
val toJs(const CriticalStageEffect& v);
val toJs(const FlinchEffect& v);
val toJs(const FixedDamageEffect& v);
val toJs(const OneHitKoEffect& v);
val toJs(const ProtectEffect& v);
val toJs(const InflictConfusionEffect& v);
val toJs(const ChargeEffect& v);
val toJs(const TrapEffect& v);
val toJs(const InfatuateEffect& v);
val toJs(const SwitchOutEffect& v);
val toJs(const TransformEffect& v);
val toJs(const CopyMoveEffect& v);
val toJs(const SetTerrainEffect& v);
val toJs(const CallMoveEffect& v);
val toJs(const ScreenEffect& v);
val toJs(const TypeImmunityAbility& v);
val toJs(const LowHpBoostAbility& v);
val toJs(const ContactStatusAbility& v);
val toJs(const StatusImmunityAbility& v);
val toJs(const EntryStatStageAbility& v);
val toJs(const ReflectStatusAbility& v);
val toJs(const EncounterRateAbility& v);
val toJs(const HealHpEffect& v);
val toJs(const CureStatusEffect& v);
val toJs(const ReviveEffect& v);
val toJs(const RestorePpEffect& v);
val toJs(const GainLevelsEffect& v);
val toJs(const CatchEffect& v);
val toJs(const TeachMoveEffect& v);
val toJs(const EvolveEffect& v);
val toJs(const AddEvEffect& v);
val toJs(const RaisePpEffect& v);
val toJs(const Nature& v);
val toJs(const MoveData& v);
val toJs(const AbilityData& v);
val toJs(const HeldItemData& v);
val toJs(const RodData& v);
val toJs(const RepelData& v);
val toJs(const ItemData& v);
val toJs(const LearnsetEntry& v);
val toJs(const Evolution& v);
val toJs(const BattleForm& v);
val toJs(const SpeciesEncounter& v);
val toJs(const SpeciesData& v);
val toJs(const PokemonSpec& v);
val toJs(const BagEntry& v);
val toJs(const TrainerData& v);
val toJs(const ShopEntry& v);
val toJs(const ShopData& v);
val toJs(const TileData& v);
val toJs(const TimePeriod& v);
val toJs(const BuildingData& v);
val toJs(const BuildingPlacement& v);
val toJs(const TrainerPlacement& v);
val toJs(const TalkerPlacement& v);
val toJs(const PickupPlacement& v);
val toJs(const EventPlacement& v);
val toJs(const MapExit& v);
val toJs(const QuestObjective& v);
val toJs(const QuestItemReward& v);
val toJs(const QuestRewards& v);
val toJs(const QuestData& v);
val toJs(const DefeatRule& v);
val toJs(const ClockConfig& v);
val toJs(const FlyPoint& v);
val toJs(const WorldConfig& v);
val toJs(const GameConfig& v);
val toJs(const WeatherData& v);
val toJs(const TerrainData& v);
val toJs(const BattleConfig& v);
val toJs(const MoveSlot& v);
val toJs(const TransformState& v);
val toJs(const PokemonState& v);
val toJs(const LevelUpResult& v);
val toJs(const DexEntry& v);
val toJs(const PcLocation& v);
val toJs(const BattlePosition& v);
val toJs(const BattleAction& v);
val toJs(const BattleEvent& v);
val toJs(const HistoryEntry& v);
val toJs(const ItemUseResult& v);
val toJs(const SaveSummary& v);
val toJs(const SaveSlotInfo& v);
val toJs(const MoveCheck& v);
val toJs(const EncounterEntry& v);
val toJs(const InteractionResult& v);
val toJs(const ObjectiveState& v);
val toJs(const QuestReward& v);
val toJs(const DefeatResult& v);
val toJs(const PokemonTradeResult& v);

std::string enumName(Stat v);
std::string enumName(StageStat v);
std::string enumName(Status v);
std::string enumName(Gender v);
std::string enumName(ItemCategory v);
std::string enumName(TileKind v);
std::string enumName(Direction v);
std::string enumName(EventTrigger v);
std::string enumName(BuildingService v);
std::string enumName(DefeatReturn v);
std::string enumName(MoveCategory v);
std::string enumName(EffectTarget v);
std::string enumName(MoveTarget v);
std::string enumName(EvolutionTrigger v);
std::string enumName(FormTrigger v);
std::string enumName(HeldTrigger v);
std::string enumName(DexStatus v);
std::string enumName(ReceiveDestination v);
std::string enumName(BattleActionType v);
std::string enumName(BattleKind v);
std::string enumName(BattleState v);
std::string enumName(BattleOutcome v);
std::string enumName(HistoryKind v);
std::string enumName(MoveOutcome v);
std::string enumName(TradeResult v);
std::string enumName(InteractionKind v);
std::string enumName(QuestStatus v);
std::string enumName(DescriptivePhase v);

template <typename T>
struct IsOptional : std::false_type {};
template <typename T>
struct IsOptional<std::optional<T>> : std::true_type {};

template <typename T>
struct IsVariant : std::false_type {};
template <typename... T>
struct IsVariant<std::variant<T...>> : std::true_type {};

template <typename T>
struct IsWrapper : std::false_type {};
template <typename T>
struct IsWrapper<std::reference_wrapper<T>> : std::true_type {};

template <typename T>
std::string keyName(const T& key) {
    if constexpr (std::is_enum_v<T>) return enumName(key);
    else if constexpr (std::is_integral_v<T>) return std::to_string(key);
    else return std::string(key);
}

template <typename T>
val toJs(const T& value) {
    if constexpr (std::is_same_v<T, bool>) {
        return val(value);
    } else if constexpr (std::is_arithmetic_v<T>) {
        return val(static_cast<double>(value));
    } else if constexpr (std::is_enum_v<T>) {
        return val(enumName(value));
    } else if constexpr (std::is_convertible_v<const T&, std::string_view>) {
        return val(std::string(std::string_view(value)));
    } else if constexpr (std::is_same_v<T, std::filesystem::path>) {
        return val(value.string());
    } else if constexpr (IsOptional<T>::value) {
        return value ? toJs(*value) : val::null();
    } else if constexpr (IsWrapper<T>::value) {
        return toJs(value.get());
    } else if constexpr (IsVariant<T>::value) {
        return std::visit([](const auto& held) { return toJs(held); }, value);
    } else if constexpr (requires { typename T::mapped_type; }) {
        val out = val::object();
        for (const auto& [key, item] : value) out.set(keyName(key), toJs(item));
        return out;
    } else {
        static_assert(std::ranges::range<T>, "no JavaScript conversion for this type");
        val out = val::array();
        for (const auto& item : value) out.call<void>("push", toJs(item));
        return out;
    }
}

template <typename T, std::size_t N>
val toJs(const std::array<T, N>& value) {
    val out = val::object();
    if constexpr (N == kStatCount) {
        for (std::size_t i = 0; i < N; ++i) out.set(enumName(static_cast<Stat>(i)), toJs(value[i]));
        return out;
    } else {
        val list = val::array();
        for (const auto& item : value) list.call<void>("push", toJs(item));
        return list;
    }
}

template <typename T>
val optionalValue(const OptionalRef<const T>& ref) {
    return ref ? toJs(ref->get()) : val::null();
}

inline bool isMissing(const val& value) { return value.isUndefined() || value.isNull(); }

void requireKnownFields(const val& object, std::initializer_list<std::string_view> fields);

Stat statFrom(const val& value);
StageStat stageStatFrom(const val& value);
Status statusFrom(const val& value);
Gender genderFrom(const val& value);
Direction directionFrom(const val& value);

Position positionFrom(const val& value);
Location locationFrom(const val& value);
TileChange tileChangeFrom(const val& value);
MoveSlot moveSlotFrom(const val& value);
PokemonSpec pokemonSpecFrom(const val& value);
PokemonState pokemonStateFrom(const val& value);
ItemUseContext itemUseContextFrom(const val& value);
BattleAction battleActionFrom(const val& value);
BattleEvent battleEventFrom(const val& value);
TextParams textParamsFrom(const val& value);

int intFrom(const val& value, int fallback);
std::string stringFrom(const val& value);
std::vector<std::string> stringsFrom(const val& value);

}
