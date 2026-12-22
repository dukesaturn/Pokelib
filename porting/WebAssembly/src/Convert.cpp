#include "Convert.hpp"

#include <algorithm>
#include <chrono>

namespace pokejs {
namespace {

class Record {
public:
    Record& add(const char* name, const auto& value) {
        out_.set(name, toJs(value));
        return *this;
    }
    Record& kind(const char* name) { return add("kind", std::string(name)); }
    operator val() const { return out_; }

private:
    val out_ = val::object();
};

template <std::size_t N>
std::string pick(const std::array<const char*, N>& names, auto value) {
    return names.at(static_cast<std::size_t>(value));
}

template <typename T>
T required(const std::optional<T>& found, const val& value, const char* what) {
    if (!found) throw std::invalid_argument(std::string("unknown ") + what + ": " + value.as<std::string>());
    return *found;
}

std::size_t indexFrom(const val& value, std::size_t fallback) {
    if (isMissing(value)) return fallback;
    const double number = value.as<double>();
    if (number < 0) throw std::out_of_range("an index cannot be negative");
    return static_cast<std::size_t>(number);
}

std::optional<std::size_t> optionalIndex(const val& value) {
    if (isMissing(value)) return std::nullopt;
    return indexFrom(value, 0);
}

StatArray<int> statsFrom(const val& value) {
    StatArray<int> out{};
    if (isMissing(value)) return out;
    requireKnownFields(value, {"hp", "attack", "defense", "spAttack", "spDefense", "speed"});
    for (std::size_t i = 0; i < kStatCount; ++i)
        out[i] = intFrom(value[enumName(static_cast<Stat>(i))], 0);
    return out;
}

std::vector<MoveSlot> moveSlotsFrom(const val& value) {
    std::vector<MoveSlot> out;
    if (isMissing(value)) return out;
    const auto length = value["length"].as<unsigned>();
    for (unsigned i = 0; i < length; ++i) out.push_back(moveSlotFrom(value[i]));
    return out;
}

}

std::string enumName(Stat v) { return std::string(statId(v)); }
std::string enumName(StageStat v) { return std::string(stageStatId(v)); }
std::string enumName(Status v) { return std::string(statusId(v)); }
std::string enumName(Gender v) { return std::string(genderId(v)); }
std::string enumName(ItemCategory v) { return std::string(itemCategoryId(v)); }
std::string enumName(TileKind v) { return std::string(tileKindId(v)); }
std::string enumName(Direction v) { return std::string(directionId(v)); }
std::string enumName(EventTrigger v) { return std::string(eventTriggerId(v)); }
std::string enumName(BuildingService v) { return std::string(buildingServiceId(v)); }
std::string enumName(DefeatReturn v) { return std::string(defeatReturnId(v)); }

std::string enumName(MoveCategory v) { return pick<3>({"physical", "special", "status"}, v); }
std::string enumName(EffectTarget v) { return pick<2>({"self", "target"}, v); }
std::string enumName(MoveTarget v) { return pick<4>({"selected", "self", "allOpponents", "allOthers"}, v); }
std::string enumName(EvolutionTrigger v) { return pick<4>({"level", "item", "friendship", "trade"}, v); }
std::string enumName(FormTrigger v) { return pick<3>({"weather", "heldItem", "hpBelow"}, v); }
std::string enumName(HeldTrigger v) { return pick<3>({"hpBelow", "status", "endOfTurn"}, v); }
std::string enumName(DexStatus v) { return pick<3>({"unseen", "seen", "caught"}, v); }
std::string enumName(ReceiveDestination v) { return pick<3>({"party", "pc", "none"}, v); }
std::string enumName(BattleActionType v) { return pick<5>({"fight", "switch", "useItem", "throwBall", "run"}, v); }
std::string enumName(BattleKind v) { return pick<2>({"wild", "trainer"}, v); }
std::string enumName(BattleState v) { return pick<3>({"awaitingAction", "awaitingSwitch", "finished"}, v); }
std::string enumName(BattleOutcome v) { return pick<5>({"none", "won", "lost", "caught", "escaped"}, v); }
std::string enumName(HistoryKind v) { return pick<3>({"moveUsed", "switchedIn", "fainted"}, v); }
std::string enumName(MoveOutcome v) { return pick<4>({"moved", "warped", "blocked", "needsMove"}, v); }
std::string enumName(TradeResult v) {
    return pick<8>({"ok", "notHere", "notInStock", "notEnoughMoney", "bagFull", "notSellable", "notInBag",
                    "invalidQuantity"}, v);
}
std::string enumName(InteractionKind v) { return pick<5>({"nothing", "talk", "pickup", "pickupBagFull", "event"}, v); }
std::string enumName(QuestStatus v) {
    return pick<5>({"unavailable", "available", "active", "completable", "completed"}, v);
}
std::string enumName(DescriptivePhase v) { return pick<2>({"idle", "prepared"}, v); }

val toJs(const Position& v) { return Record().add("x", v.x).add("y", v.y); }
val toJs(const Location& v) {
    return Record().add("mapId", v.mapId).add("position", v.position).add("buildingId", v.buildingId)
        .add("returnMapId", v.returnMapId).add("returnPosition", v.returnPosition).add("inBuilding", v.inBuilding());
}
val toJs(const TileChange& v) {
    return Record().add("mapId", v.mapId).add("position", v.position).add("tileId", v.tileId);
}

val toJs(const InflictStatusEffect& v) {
    return Record().kind("inflictStatus").add("status", v.status).add("chancePercent", v.chancePercent)
        .add("target", v.target);
}
val toJs(const StatStageEffect& v) {
    return Record().kind("statStage").add("stat", v.stat).add("stages", v.stages)
        .add("chancePercent", v.chancePercent).add("target", v.target);
}
val toJs(const DrainEffect& v) { return Record().kind("drain").add("percentOfDamage", v.percentOfDamage); }
val toJs(const RecoilEffect& v) { return Record().kind("recoil").add("percentOfDamage", v.percentOfDamage); }
val toJs(const RecoilMaxHpEffect& v) { return Record().kind("recoilMaxHp").add("percentOfMaxHp", v.percentOfMaxHp); }
val toJs(const SetWeatherEffect& v) { return Record().kind("setWeather").add("weatherId", v.weatherId); }
val toJs(const HealEffect& v) { return Record().kind("heal").add("percentOfMaxHp", v.percentOfMaxHp); }
val toJs(const MultiHitEffect& v) {
    return Record().kind("multiHit").add("minHits", v.minHits).add("maxHits", v.maxHits);
}
val toJs(const CriticalStageEffect& v) { return Record().kind("criticalStage").add("stage", v.stage); }
val toJs(const FlinchEffect& v) { return Record().kind("flinch").add("chancePercent", v.chancePercent); }
val toJs(const FixedDamageEffect& v) {
    return Record().kind("fixedDamage").add("amount", v.amount).add("equalsLevel", v.equalsLevel);
}
val toJs(const OneHitKoEffect&) { return Record().kind("oneHitKo"); }
val toJs(const ProtectEffect&) { return Record().kind("protect"); }
val toJs(const InflictConfusionEffect& v) {
    return Record().kind("inflictConfusion").add("chancePercent", v.chancePercent).add("target", v.target);
}
val toJs(const ChargeEffect& v) { return Record().kind("charge").add("skipWeather", v.skipWeather); }
val toJs(const TrapEffect& v) { return Record().kind("trap").add("minTurns", v.minTurns).add("maxTurns", v.maxTurns); }
val toJs(const InfatuateEffect& v) { return Record().kind("infatuate").add("chancePercent", v.chancePercent); }
val toJs(const SwitchOutEffect&) { return Record().kind("switchOut"); }
val toJs(const TransformEffect&) { return Record().kind("transform"); }
val toJs(const CopyMoveEffect& v) { return Record().kind("copyMove").add("pp", v.pp); }
val toJs(const SetTerrainEffect& v) { return Record().kind("setTerrain").add("terrainId", v.terrainId); }
val toJs(const CallMoveEffect& v) { return Record().kind("callMove").add("fromTarget", v.fromTarget); }
val toJs(const ScreenEffect& v) {
    return Record().kind("screen").add("category", v.category).add("turns", v.turns).add("multiplier", v.multiplier);
}

val toJs(const TypeImmunityAbility& v) { return Record().kind("typeImmunity").add("moveType", v.moveType); }
val toJs(const LowHpBoostAbility& v) {
    return Record().kind("lowHpBoost").add("moveType", v.moveType).add("hpBelowPercent", v.hpBelowPercent)
        .add("multiplier", v.multiplier);
}
val toJs(const ContactStatusAbility& v) {
    return Record().kind("contactStatus").add("status", v.status).add("chancePercent", v.chancePercent);
}
val toJs(const StatusImmunityAbility& v) { return Record().kind("statusImmunity").add("statuses", v.statuses); }
val toJs(const EntryStatStageAbility& v) {
    return Record().kind("entryStatStage").add("stat", v.stat).add("stages", v.stages);
}
val toJs(const ReflectStatusAbility&) { return Record().kind("reflectStatus"); }
val toJs(const EncounterRateAbility& v) { return Record().kind("encounterRate").add("percent", v.percent); }

val toJs(const HealHpEffect& v) { return Record().kind("healHp").add("amount", v.amount).add("full", v.full); }
val toJs(const CureStatusEffect& v) { return Record().kind("cureStatus").add("status", v.status); }
val toJs(const ReviveEffect& v) { return Record().kind("revive").add("percentOfMaxHp", v.percentOfMaxHp); }
val toJs(const RestorePpEffect& v) {
    return Record().kind("restorePp").add("amount", v.amount).add("allMoves", v.allMoves);
}
val toJs(const GainLevelsEffect& v) { return Record().kind("gainLevels").add("levels", v.levels); }
val toJs(const CatchEffect& v) {
    return Record().kind("catch").add("multiplier", v.multiplier).add("guaranteed", v.guaranteed);
}
val toJs(const TeachMoveEffect& v) { return Record().kind("teachMove").add("moveId", v.moveId); }
val toJs(const EvolveEffect&) { return Record().kind("evolve"); }
val toJs(const AddEvEffect& v) {
    return Record().kind("addEv").add("stat", v.stat).add("amount", v.amount).add("limit", v.limit);
}
val toJs(const RaisePpEffect& v) {
    return Record().kind("raisePp").add("maxUps", v.maxUps).add("percentPerUp", v.percentPerUp);
}

val toJs(const Nature& v) {
    return Record().add("id", v.id).add("increase", v.increase).add("decrease", v.decrease)
        .add("isNeutral", v.isNeutral());
}
val toJs(const MoveData& v) {
    return Record().add("id", v.id).add("type", v.type).add("category", v.category).add("power", v.power)
        .add("accuracy", v.accuracy).add("pp", v.pp).add("priority", v.priority).add("typeless", v.typeless)
        .add("hm", v.hm).add("target", v.target).add("effects", v.effects).add("neverMisses", v.neverMisses());
}
val toJs(const AbilityData& v) { return Record().add("id", v.id).add("effects", v.effects); }
val toJs(const HeldItemData& v) {
    return Record().add("trigger", v.trigger).add("hpBelowPercent", v.hpBelowPercent).add("consume", v.consume)
        .add("healPercentMaxHp", v.healPercentMaxHp).add("boostType", v.boostType)
        .add("boostMultiplier", v.boostMultiplier).add("shareExperiencePercent", v.shareExperiencePercent)
        .add("boostCategory", v.boostCategory).add("categoryMultiplier", v.categoryMultiplier)
        .add("damageMultiplier", v.damageMultiplier).add("recoilPercent", v.recoilPercent)
        .add("contactDamagePercent", v.contactDamagePercent).add("surviveAtFull", v.surviveAtFull)
        .add("stageBoostStat", v.stageBoostStat).add("stageBoostStages", v.stageBoostStages);
}
val toJs(const RodData& v) { return Record().add("encounterKind", v.encounterKind).add("biteChance", v.biteChance); }
val toJs(const RepelData& v) { return Record().add("steps", v.steps); }
val toJs(const ItemData& v) {
    return Record().add("id", v.id).add("category", v.category).add("price", v.price).add("maxStack", v.maxStack)
        .add("effects", v.effects).add("held", v.held).add("rod", v.rod).add("repel", v.repel);
}
val toJs(const LearnsetEntry& v) { return Record().add("level", v.level).add("moveId", v.moveId); }
val toJs(const Evolution& v) {
    return Record().add("targetSpeciesId", v.targetSpeciesId).add("trigger", v.trigger).add("level", v.level)
        .add("itemId", v.itemId).add("friendship", v.friendship).add("periodId", v.periodId)
        .add("heldItemId", v.heldItemId);
}
val toJs(const BattleForm& v) {
    return Record().add("speciesId", v.speciesId).add("trigger", v.trigger).add("weatherId", v.weatherId)
        .add("itemId", v.itemId).add("hpBelowPercent", v.hpBelowPercent);
}
val toJs(const SpeciesEncounter& v) {
    return Record().add("mapId", v.mapId).add("kind", v.kind).add("minLevel", v.minLevel)
        .add("maxLevel", v.maxLevel).add("weight", v.weight).add("periods", v.periods);
}
val toJs(const SpeciesData& v) {
    return Record().add("id", v.id).add("dexNumber", v.dexNumber).add("types", v.types)
        .add("baseStats", v.baseStats).add("malePercent", v.malePercent).add("abilities", v.abilities)
        .add("hiddenAbilities", v.hiddenAbilities).add("heightDm", v.heightDm).add("weightHg", v.weightHg)
        .add("eggGroups", v.eggGroups).add("hatchSteps", v.hatchSteps).add("growthRateId", v.growthRateId)
        .add("baseExperience", v.baseExperience).add("catchRate", v.catchRate).add("evYield", v.evYield)
        .add("learnset", v.learnset).add("evolutions", v.evolutions).add("battleForms", v.battleForms)
        .add("formOf", v.formOf).add("encounters", v.encounters);
}
val toJs(const PokemonSpec& v) {
    return Record().add("speciesId", v.speciesId).add("level", v.level).add("natureId", v.natureId)
        .add("ivs", v.ivs).add("nickname", v.nickname).add("moves", v.moves).add("heldItemId", v.heldItemId)
        .add("gender", v.gender).add("abilityId", v.abilityId).add("shiny", v.shiny).add("eggSteps", v.eggSteps)
        .add("ownerId", v.ownerId).add("originalTrainerId", v.originalTrainerId);
}
val toJs(const BagEntry& v) { return Record().add("itemId", v.itemId).add("quantity", v.quantity); }
val toJs(const TrainerData& v) {
    return Record().add("id", v.id).add("nameKey", v.nameKey).add("trainerClass", v.trainerClass)
        .add("gender", v.gender).add("party", v.party).add("bag", v.bag).add("reward", v.reward)
        .add("activePerSide", v.activePerSide).add("aiId", v.aiId).add("dialogue", v.dialogue);
}
val toJs(const ShopEntry& v) { return Record().add("itemId", v.itemId).add("price", v.price); }
val toJs(const ShopData& v) { return Record().add("id", v.id).add("nameKey", v.nameKey).add("stock", v.stock); }
val toJs(const TileData& v) {
    return Record().add("id", v.id).add("symbol", std::string(1, v.symbol)).add("kind", v.kind)
        .add("requiresMove", v.requiresMove).add("breakWith", v.breakWith).add("becomes", v.becomes)
        .add("encounter", v.encounter).add("encounterChance", v.encounterChance);
}
val toJs(const TimePeriod& v) { return Record().add("id", v.id).add("startHour", v.from).add("endHour", v.to); }
val toJs(const BuildingData& v) {
    return Record().add("id", v.id).add("nameKey", v.nameKey).add("kind", v.kind).add("width", v.width)
        .add("height", v.height).add("door", v.door).add("interiorMap", v.interiorMap)
        .add("interiorEntry", v.interiorEntry).add("shopId", v.shopId).add("services", v.services)
        .add("hasInterior", v.hasInterior());
}
val toJs(const BuildingPlacement& v) {
    return Record().add("buildingId", v.buildingId).add("origin", v.origin).add("width", v.width)
        .add("height", v.height).add("door", v.door).add("conditions", v.conditions);
}
val toJs(const TrainerPlacement& v) {
    return Record().add("trainerId", v.trainerId).add("at", v.at).add("facing", v.facing).add("sight", v.sight)
        .add("conditions", v.conditions).add("setsFlags", v.setsFlags).add("badge", v.badge);
}
val toJs(const TalkerPlacement& v) {
    return Record().add("id", v.id).add("textKey", v.textKey).add("at", v.at).add("conditions", v.conditions)
        .add("setsFlags", v.setsFlags);
}
val toJs(const PickupPlacement& v) {
    return Record().add("id", v.id).add("itemId", v.itemId).add("quantity", v.quantity).add("at", v.at)
        .add("conditions", v.conditions);
}
val toJs(const EventPlacement& v) {
    return Record().add("eventId", v.eventId).add("at", v.at).add("trigger", v.trigger)
        .add("conditions", v.conditions).add("once", v.once);
}
val toJs(const MapExit& v) {
    return Record().add("at", v.at).add("toMap", v.toMap).add("to", v.to).add("conditions", v.conditions);
}
val toJs(const QuestObjective& v) {
    return Record().add("id", v.id).add("textKey", v.textKey).add("conditions", v.conditions);
}
val toJs(const QuestItemReward& v) { return Record().add("itemId", v.itemId).add("quantity", v.quantity); }
val toJs(const QuestRewards& v) { return Record().add("money", v.money).add("items", v.items).add("flags", v.flags); }
val toJs(const QuestData& v) {
    return Record().add("id", v.id).add("nameKey", v.nameKey).add("descriptionKey", v.descriptionKey)
        .add("conditions", v.conditions).add("objectives", v.objectives).add("rewards", v.rewards);
}
val toJs(const DefeatRule& v) {
    return Record().add("moneyLossPercent", v.moneyLossPercent).add("moneyLossMax", v.moneyLossMax)
        .add("returnTo", v.returnTo).add("buildingId", v.buildingId);
}
val toJs(const ClockConfig& v) {
    return Record().add("startHour", v.startHour).add("gameSecondsPerSecond", v.gameSecondsPerSecond);
}
val toJs(const FlyPoint& v) { return Record().add("mapId", v.mapId).add("position", v.position); }
val toJs(const WorldConfig& v) {
    return Record().add("startMap", v.startMap).add("startPosition", v.startPosition)
        .add("buildingKinds", v.buildingKinds).add("tiles", v.tiles).add("timeOfDay", v.timeOfDay)
        .add("flags", v.flags).add("sellPercent", v.sellPercent).add("defeat", v.defeat).add("clock", v.clock)
        .add("flyPoints", v.flyPoints);
}
val toJs(const GameConfig& v) {
    return Record().add("maxPartySize", v.maxPartySize).add("maxMoves", v.maxMoves)
        .add("maxItemStack", v.maxItemStack).add("pcBoxCount", v.pcBoxCount).add("pcBoxSize", v.pcBoxSize)
        .add("maxIv", v.maxIv).add("maxEvPerStat", v.maxEvPerStat).add("maxEvTotal", v.maxEvTotal)
        .add("natureIncreasePercent", v.natureIncreasePercent)
        .add("natureDecreasePercent", v.natureDecreasePercent).add("baseFriendship", v.baseFriendship)
        .add("maxLevel", v.maxLevel).add("shinyOdds", v.shinyOdds).add("defaultHatchSteps", v.defaultHatchSteps)
        .add("eggCheckSteps", v.eggCheckSteps).add("eggSameSpeciesPercent", v.eggSameSpeciesPercent)
        .add("eggDifferentSpeciesPercent", v.eggDifferentSpeciesPercent).add("eggInheritedIvs", v.eggInheritedIvs);
}
val toJs(const WeatherData& v) {
    return Record().add("id", v.id).add("turns", v.turns).add("damageMultipliers", v.damageMultipliers)
        .add("residualDenominator", v.residualDenominator).add("immuneTypes", v.immuneTypes);
}
val toJs(const TerrainData& v) {
    return Record().add("id", v.id).add("turns", v.turns).add("damageMultipliers", v.damageMultipliers)
        .add("healDenominator", v.healDenominator).add("blockedStatuses", v.blockedStatuses);
}
val toJs(const BattleConfig& v) {
    return Record().add("stabMultiplier", v.stabMultiplier).add("criticalMultiplier", v.criticalMultiplier)
        .add("criticalStageDenominators", v.criticalStageDenominators)
        .add("randomDamageMinPercent", v.randomDamageMinPercent)
        .add("randomDamageMaxPercent", v.randomDamageMaxPercent)
        .add("burnAttackMultiplier", v.burnAttackMultiplier).add("statStageLimit", v.statStageLimit)
        .add("paralysisFullParalysisPercent", v.paralysisFullParalysisPercent).add("thawPercent", v.thawPercent)
        .add("sleepMinTurns", v.sleepMinTurns).add("sleepMaxTurns", v.sleepMaxTurns)
        .add("burnDamageDenominator", v.burnDamageDenominator)
        .add("poisonDamageDenominator", v.poisonDamageDenominator)
        .add("badPoisonDamageDenominator", v.badPoisonDamageDenominator)
        .add("catchSleepFreezeBonus", v.catchSleepFreezeBonus)
        .add("catchOtherStatusBonus", v.catchOtherStatusBonus).add("struggleMove", v.struggleMove)
        .add("aiSwitchThreatMultiplier", v.aiSwitchThreatMultiplier)
        .add("aiSwitchChancePercent", v.aiSwitchChancePercent).add("aiHealBelowPercent", v.aiHealBelowPercent)
        .add("activePerSide", v.activePerSide).add("spreadDamageMultiplier", v.spreadDamageMultiplier)
        .add("trapDamageDenominator", v.trapDamageDenominator)
        .add("infatuationImmobilizePercent", v.infatuationImmobilizePercent)
        .add("confusionMinTurns", v.confusionMinTurns).add("confusionMaxTurns", v.confusionMaxTurns)
        .add("confusionSelfHitPercent", v.confusionSelfHitPercent)
        .add("confusionSelfHitPower", v.confusionSelfHitPower).add("statusImmuneTypes", v.statusImmuneTypes)
        .add("weathers", v.weathers).add("terrains", v.terrains)
        .add("groundedExceptType", v.groundedExceptType);
}

val toJs(const MoveSlot& v) {
    return Record().add("moveId", v.moveId).add("pp", v.pp).add("maxPp", v.maxPp).add("ppUps", v.ppUps);
}
val toJs(const TransformState& v) {
    return Record().add("speciesId", v.species.get().id).add("stats", v.stats).add("abilityId", v.abilityId)
        .add("moves", v.moves).add("battleForm", v.battleForm);
}
val toJs(const PokemonState& v) {
    return Record().add("speciesId", v.speciesId).add("nickname", v.nickname).add("level", v.level)
        .add("experience", v.experience).add("natureId", v.natureId).add("ivs", v.ivs).add("evs", v.evs)
        .add("hp", v.hp).add("status", v.status).add("statusCounter", v.statusCounter).add("moves", v.moves)
        .add("heldItemId", v.heldItemId).add("gender", v.gender).add("abilityId", v.abilityId)
        .add("friendship", v.friendship).add("ownerId", v.ownerId)
        .add("originalTrainerId", v.originalTrainerId).add("shiny", v.shiny).add("eggSteps", v.eggSteps)
        .add("pendingMoves", v.pendingMoves);
}
val toJs(const LevelUpResult& v) {
    return Record().add("levelsGained", v.levelsGained).add("newLevel", v.newLevel)
        .add("learnedMoves", v.learnedMoves).add("pendingMoves", v.pendingMoves);
}
val toJs(const DexEntry& v) {
    return Record().add("dexNumber", v.dexNumber).add("speciesId", v.speciesId).add("status", v.status);
}
val toJs(const PcLocation& v) { return Record().add("box", v.box).add("slot", v.slot); }
val toJs(const BattlePosition& v) { return Record().add("side", v.side).add("slot", v.slot); }
val toJs(const BattleAction& v) {
    return Record().add("type", v.type).add("index", v.index).add("itemId", v.itemId).add("slot", v.slot)
        .add("target", v.target);
}
val toJs(const BattleEvent& v) { return Record().add("key", v.key()).add("params", v.params()); }
val toJs(const HistoryEntry& v) {
    return Record().add("turn", v.turn).add("kind", v.kind).add("uid", v.uid).add("side", v.side)
        .add("slot", v.slot).add("moveId", v.moveId).add("targetUid", v.targetUid);
}
val toJs(const ItemUseResult& v) {
    return Record().add("used", v.used).add("messages", v.messages).add("levelUp", v.levelUp)
        .add("evolvedInto", v.evolvedInto);
}
val toJs(const SaveSummary& v) {
    return Record().add("version", v.version).add("playerName", v.playerName).add("money", v.money)
        .add("badges", v.badges).add("partySize", v.partySize).add("pokedexCaught", v.pokedexCaught)
        .add("playTimeSeconds", v.playTimeSeconds).add("mapId", v.mapId);
}
val toJs(const SaveSlotInfo& v) {
    const auto time = std::chrono::file_clock::to_sys(v.modified);
    const double seconds = std::chrono::duration<double>(time.time_since_epoch()).count();
    return Record().add("slot", v.slot).add("file", v.file).add("valid", v.valid).add("error", v.error)
        .add("summary", v.summary).add("modified", seconds);
}
val toJs(const MoveCheck& v) {
    return Record().add("outcome", v.outcome).add("requiredMove", v.requiredMove).add("allowed", v.allowed());
}
val toJs(const EncounterEntry& v) {
    return Record().add("speciesId", v.speciesId).add("minLevel", v.minLevel).add("maxLevel", v.maxLevel)
        .add("weight", v.weight);
}
val toJs(const InteractionResult& v) {
    return Record().add("kind", v.kind).add("id", v.id).add("textKey", v.textKey).add("itemId", v.itemId)
        .add("quantity", v.quantity).add("eventId", v.eventId);
}
val toJs(const ObjectiveState& v) { return Record().add("id", v.id).add("textKey", v.textKey).add("done", v.done); }
val toJs(const QuestReward& v) {
    return Record().add("money", v.money).add("items", v.items).add("notGiven", v.notGiven);
}
val toJs(const DefeatResult& v) {
    return Record().add("moneyLost", v.moneyLost).add("destination", v.destination)
        .add("atLastCenter", v.atLastCenter);
}
val toJs(const PokemonTradeResult& v) {
    return Record().add("firstEvolvedInto", v.firstEvolvedInto).add("secondEvolvedInto", v.secondEvolvedInto);
}

void requireKnownFields(const val& object, std::initializer_list<std::string_view> fields) {
    const val keys = val::global("Object").call<val>("keys", object);
    for (const std::string& key : stringsFrom(keys))
        if (std::ranges::find(fields, std::string_view(key)) == fields.end())
            throw std::invalid_argument("unknown field: " + key);
}

Stat statFrom(const val& value) { return required(statFromId(value.as<std::string>()), value, "stat"); }
StageStat stageStatFrom(const val& value) {
    return required(stageStatFromId(value.as<std::string>()), value, "stage stat");
}
Status statusFrom(const val& value) { return required(statusFromId(value.as<std::string>()), value, "status"); }
Gender genderFrom(const val& value) { return required(genderFromId(value.as<std::string>()), value, "gender"); }
Direction directionFrom(const val& value) {
    return required(directionFromId(value.as<std::string>()), value, "direction");
}

int intFrom(const val& value, int fallback) { return isMissing(value) ? fallback : value.as<int>(); }

std::string stringFrom(const val& value) { return isMissing(value) ? std::string() : value.as<std::string>(); }

std::vector<std::string> stringsFrom(const val& value) {
    std::vector<std::string> out;
    if (isMissing(value)) return out;
    const auto length = value["length"].as<unsigned>();
    for (unsigned i = 0; i < length; ++i) out.push_back(value[i].as<std::string>());
    return out;
}

Position positionFrom(const val& value) {
    Position out{};
    if (isMissing(value)) return out;
    requireKnownFields(value, {"x", "y"});
    out.x = intFrom(value["x"], 0);
    out.y = intFrom(value["y"], 0);
    return out;
}

Location locationFrom(const val& value) {
    requireKnownFields(value, {"mapId", "position", "buildingId", "returnMapId", "returnPosition", "inBuilding"});
    Location out{};
    out.mapId = stringFrom(value["mapId"]);
    out.position = positionFrom(value["position"]);
    out.buildingId = stringFrom(value["buildingId"]);
    out.returnMapId = stringFrom(value["returnMapId"]);
    out.returnPosition = positionFrom(value["returnPosition"]);
    return out;
}

TileChange tileChangeFrom(const val& value) {
    requireKnownFields(value, {"mapId", "position", "tileId"});
    TileChange out{};
    out.mapId = stringFrom(value["mapId"]);
    out.position = positionFrom(value["position"]);
    out.tileId = stringFrom(value["tileId"]);
    return out;
}

MoveSlot moveSlotFrom(const val& value) {
    requireKnownFields(value, {"moveId", "pp", "maxPp", "ppUps"});
    return MoveSlot{stringFrom(value["moveId"]), intFrom(value["pp"], 0), intFrom(value["maxPp"], 0),
                    intFrom(value["ppUps"], 0)};
}

PokemonSpec pokemonSpecFrom(const val& value) {
    requireKnownFields(value, {"speciesId", "level", "natureId", "ivs", "nickname", "moves", "heldItemId", "gender",
                               "abilityId", "shiny", "eggSteps", "ownerId", "originalTrainerId"});
    PokemonSpec out{};
    out.speciesId = stringFrom(value["speciesId"]);
    out.level = intFrom(value["level"], out.level);
    if (!isMissing(value["natureId"])) out.natureId = stringFrom(value["natureId"]);
    if (!isMissing(value["ivs"])) out.ivs = statsFrom(value["ivs"]);
    if (!isMissing(value["nickname"])) out.nickname = stringFrom(value["nickname"]);
    if (!isMissing(value["moves"])) out.moves = stringsFrom(value["moves"]);
    if (!isMissing(value["heldItemId"])) out.heldItemId = stringFrom(value["heldItemId"]);
    if (!isMissing(value["gender"])) out.gender = genderFrom(value["gender"]);
    if (!isMissing(value["abilityId"])) out.abilityId = stringFrom(value["abilityId"]);
    if (!isMissing(value["shiny"])) out.shiny = value["shiny"].as<bool>();
    if (!isMissing(value["eggSteps"])) out.eggSteps = intFrom(value["eggSteps"], 0);
    if (!isMissing(value["ownerId"])) out.ownerId = stringFrom(value["ownerId"]);
    if (!isMissing(value["originalTrainerId"])) out.originalTrainerId = stringFrom(value["originalTrainerId"]);
    return out;
}

PokemonState pokemonStateFrom(const val& value) {
    requireKnownFields(value, {"speciesId", "nickname", "level", "experience", "natureId", "ivs", "evs", "hp", "status",
                               "statusCounter", "moves", "heldItemId", "gender", "abilityId", "friendship", "ownerId",
                               "originalTrainerId", "shiny", "eggSteps", "pendingMoves"});
    PokemonState out;
    out.speciesId = stringFrom(value["speciesId"]);
    out.nickname = stringFrom(value["nickname"]);
    out.level = intFrom(value["level"], out.level);
    if (!isMissing(value["experience"])) out.experience = value["experience"].as<int>();
    out.natureId = stringFrom(value["natureId"]);
    out.ivs = statsFrom(value["ivs"]);
    out.evs = statsFrom(value["evs"]);
    if (!isMissing(value["hp"])) out.hp = value["hp"].as<int>();
    if (!isMissing(value["status"])) out.status = statusFrom(value["status"]);
    out.statusCounter = intFrom(value["statusCounter"], 0);
    out.moves = moveSlotsFrom(value["moves"]);
    out.heldItemId = stringFrom(value["heldItemId"]);
    if (!isMissing(value["gender"])) out.gender = genderFrom(value["gender"]);
    out.abilityId = stringFrom(value["abilityId"]);
    out.friendship = intFrom(value["friendship"], 0);
    out.ownerId = stringFrom(value["ownerId"]);
    out.originalTrainerId = stringFrom(value["originalTrainerId"]);
    out.shiny = !isMissing(value["shiny"]) && value["shiny"].as<bool>();
    out.eggSteps = intFrom(value["eggSteps"], 0);
    out.pendingMoves = stringsFrom(value["pendingMoves"]);
    return out;
}

ItemUseContext itemUseContextFrom(const val& value) {
    if (isMissing(value)) return {};
    requireKnownFields(value, {"moveSlot", "replaceMoveSlot"});
    return ItemUseContext{optionalIndex(value["moveSlot"]), optionalIndex(value["replaceMoveSlot"])};
}

BattleAction battleActionFrom(const val& value) {
    requireKnownFields(value, {"type", "index", "itemId", "slot", "target"});
    BattleAction out;
    const std::string type = stringFrom(value["type"]);
    constexpr std::array kTypes{BattleActionType::Fight, BattleActionType::Switch, BattleActionType::UseItem,
                                BattleActionType::ThrowBall, BattleActionType::Run};
    const auto found = std::ranges::find_if(kTypes, [&](BattleActionType t) { return enumName(t) == type; });
    if (found == kTypes.end()) throw std::invalid_argument("unknown battle action: " + type);
    out.type = *found;
    out.index = indexFrom(value["index"], 0);
    out.itemId = stringFrom(value["itemId"]);
    out.slot = indexFrom(value["slot"], 0);
    const val target = value["target"];
    if (!isMissing(target))
        out.target = BattlePosition{indexFrom(target["side"], 0), indexFrom(target["slot"], 0)};
    return out;
}

BattleEvent battleEventFrom(const val& value) {
    BattleEvent out(stringFrom(value["key"]));
    const val params = value["params"];
    if (isMissing(params)) return out;
    const val keys = val::global("Object").call<val>("keys", params);
    for (const std::string& name : stringsFrom(keys)) {
        const val item = params[name];
        if (item.isNumber()) out.with(name, item.as<int>());
        else out.with(name, std::string_view(item.as<std::string>()));
    }
    return out;
}

TextParams textParamsFrom(const val& value) {
    TextParams out;
    if (isMissing(value)) return out;
    const val keys = val::global("Object").call<val>("keys", value);
    for (const std::string& name : stringsFrom(keys))
        out.emplace_back(name, val::global("String")(value[name]).as<std::string>());
    return out;
}

}
