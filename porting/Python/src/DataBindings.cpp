#include "Bindings.hpp"

namespace pokepy {
namespace {

template <typename T>
T fromKwargs(const py::kwargs& kwargs) {
    T value{};
    py::object proxy = py::cast(value, py::return_value_policy::reference);
    for (const auto& [name, field] : kwargs) {
        if (!py::hasattr(proxy, name)) throw py::type_error("unknown field: " + py::str(name).cast<std::string>());
        py::setattr(proxy, name, field);
    }
    return value;
}

void bindEnums(py::module_& m) {
    py::enum_<Stat>(m, "Stat")
        .value("HP", Stat::Hp)
        .value("ATTACK", Stat::Attack)
        .value("DEFENSE", Stat::Defense)
        .value("SP_ATTACK", Stat::SpAttack)
        .value("SP_DEFENSE", Stat::SpDefense)
        .value("SPEED", Stat::Speed);

    py::enum_<StageStat>(m, "StageStat")
        .value("ATTACK", StageStat::Attack)
        .value("DEFENSE", StageStat::Defense)
        .value("SP_ATTACK", StageStat::SpAttack)
        .value("SP_DEFENSE", StageStat::SpDefense)
        .value("SPEED", StageStat::Speed)
        .value("ACCURACY", StageStat::Accuracy)
        .value("EVASION", StageStat::Evasion);

    py::class_<Status> status(m, "Status");
    status.def(py::init<>())
        .def(py::init<std::string>(), py::arg("id"))
        .def_property_readonly("id", &Status::id)
        .def_property_readonly("is_none", &Status::isNone)
        .def(py::self == py::self)
        .def(py::self != py::self)
        .def(py::self < py::self)
        .def("__hash__", [](const Status& self) { return std::hash<std::string>{}(self.id()); })
        .def("__str__", [](const Status& self) { return self.id(); })
        .def("__repr__", [](const Status& self) { return "Status(" + self.id() + ")"; });
    status.attr("NONE") = Status::None;
    status.attr("BURN") = Status::Burn;
    status.attr("FREEZE") = Status::Freeze;
    status.attr("PARALYSIS") = Status::Paralysis;
    status.attr("POISON") = Status::Poison;
    status.attr("BAD_POISON") = Status::BadPoison;
    status.attr("SLEEP") = Status::Sleep;

    py::enum_<Gender>(m, "Gender")
        .value("MALE", Gender::Male)
        .value("FEMALE", Gender::Female)
        .value("GENDERLESS", Gender::Genderless);

    py::enum_<MoveCategory>(m, "MoveCategory")
        .value("PHYSICAL", MoveCategory::Physical)
        .value("SPECIAL", MoveCategory::Special)
        .value("STATUS", MoveCategory::Status);

    py::enum_<EffectTarget>(m, "EffectTarget")
        .value("SELF", EffectTarget::Self)
        .value("TARGET", EffectTarget::Target);

    py::enum_<MoveTarget>(m, "MoveTarget")
        .value("SELECTED", MoveTarget::Selected)
        .value("SELF", MoveTarget::Self)
        .value("ALL_OPPONENTS", MoveTarget::AllOpponents)
        .value("ALL_OTHERS", MoveTarget::AllOthers);

    py::enum_<EvolutionTrigger>(m, "EvolutionTrigger")
        .value("LEVEL", EvolutionTrigger::Level)
        .value("ITEM", EvolutionTrigger::Item)
        .value("FRIENDSHIP", EvolutionTrigger::Friendship)
        .value("TRADE", EvolutionTrigger::Trade);

    py::enum_<FormTrigger>(m, "FormTrigger")
        .value("WEATHER", FormTrigger::Weather)
        .value("HELD_ITEM", FormTrigger::HeldItem)
        .value("HP_BELOW", FormTrigger::HpBelow);

    py::enum_<ItemCategory>(m, "ItemCategory")
        .value("MEDICINE", ItemCategory::Medicine)
        .value("BALL", ItemCategory::Ball)
        .value("MACHINE", ItemCategory::Machine)
        .value("HIDDEN_MACHINE", ItemCategory::HiddenMachine)
        .value("EVOLUTION", ItemCategory::Evolution)
        .value("BATTLE", ItemCategory::Battle)
        .value("BERRY", ItemCategory::Berry)
        .value("KEY", ItemCategory::Key)
        .value("MISC", ItemCategory::Misc);

    py::enum_<HeldTrigger>(m, "HeldTrigger")
        .value("HP_BELOW", HeldTrigger::HpBelow)
        .value("STATUS", HeldTrigger::Status)
        .value("END_OF_TURN", HeldTrigger::EndOfTurn);

    py::enum_<TileKind>(m, "TileKind")
        .value("WALKABLE", TileKind::Walkable)
        .value("BLOCKED", TileKind::Blocked)
        .value("WATER", TileKind::Water)
        .value("AIR", TileKind::Air)
        .value("BREAKABLE", TileKind::Breakable);

    py::enum_<Direction>(m, "Direction")
        .value("UP", Direction::Up)
        .value("DOWN", Direction::Down)
        .value("LEFT", Direction::Left)
        .value("RIGHT", Direction::Right);

    py::enum_<EventTrigger>(m, "EventTrigger")
        .value("STEP", EventTrigger::Step)
        .value("INTERACT", EventTrigger::Interact);

    py::enum_<BuildingService>(m, "BuildingService")
        .value("HEAL", BuildingService::Heal)
        .value("PC", BuildingService::Pc);

    py::enum_<DefeatReturn>(m, "DefeatReturn")
        .value("LAST_CENTER", DefeatReturn::LastCenter)
        .value("START", DefeatReturn::Start)
        .value("BUILDING", DefeatReturn::Building);
}

void bindStructs(py::module_& m) {
    py::class_<Position>(m, "Position")
        .def(py::init([](const py::kwargs& kwargs) { return fromKwargs<Position>(kwargs); }))
        .def_readwrite("x", &Position::x)
        .def_readwrite("y", &Position::y)
        .def(py::self == py::self)
        .def("step", &Position::step, py::arg("direction"));

    py::class_<Location>(m, "Location")
        .def(py::init([](const py::kwargs& kwargs) { return fromKwargs<Location>(kwargs); }))
        .def_readwrite("map_id", &Location::mapId)
        .def_readwrite("position", &Location::position)
        .def_readwrite("building_id", &Location::buildingId)
        .def_readwrite("return_map_id", &Location::returnMapId)
        .def_readwrite("return_position", &Location::returnPosition)
        .def(py::self == py::self)
        .def_property_readonly("in_building", &Location::inBuilding);

    py::class_<TileChange>(m, "TileChange")
        .def(py::init([](const py::kwargs& kwargs) { return fromKwargs<TileChange>(kwargs); }))
        .def_readwrite("map_id", &TileChange::mapId)
        .def_readwrite("position", &TileChange::position)
        .def_readwrite("tile_id", &TileChange::tileId)
        .def(py::self == py::self);

    py::class_<InflictStatusEffect>(m, "InflictStatusEffect")
        .def_readonly("status", &InflictStatusEffect::status)
        .def_readonly("chance_percent", &InflictStatusEffect::chancePercent)
        .def_readonly("target", &InflictStatusEffect::target);

    py::class_<StatStageEffect>(m, "StatStageEffect")
        .def_readonly("stat", &StatStageEffect::stat)
        .def_readonly("stages", &StatStageEffect::stages)
        .def_readonly("chance_percent", &StatStageEffect::chancePercent)
        .def_readonly("target", &StatStageEffect::target);

    py::class_<DrainEffect>(m, "DrainEffect")
        .def_readonly("percent_of_damage", &DrainEffect::percentOfDamage);

    py::class_<RecoilEffect>(m, "RecoilEffect")
        .def_readonly("percent_of_damage", &RecoilEffect::percentOfDamage);

    py::class_<RecoilMaxHpEffect>(m, "RecoilMaxHpEffect")
        .def_readonly("percent_of_max_hp", &RecoilMaxHpEffect::percentOfMaxHp);

    py::class_<SetWeatherEffect>(m, "SetWeatherEffect")
        .def_readonly("weather_id", &SetWeatherEffect::weatherId);

    py::class_<HealEffect>(m, "HealEffect")
        .def_readonly("percent_of_max_hp", &HealEffect::percentOfMaxHp);

    py::class_<MultiHitEffect>(m, "MultiHitEffect")
        .def_readonly("min_hits", &MultiHitEffect::minHits)
        .def_readonly("max_hits", &MultiHitEffect::maxHits);

    py::class_<CriticalStageEffect>(m, "CriticalStageEffect")
        .def_readonly("stage", &CriticalStageEffect::stage);

    py::class_<FlinchEffect>(m, "FlinchEffect")
        .def_readonly("chance_percent", &FlinchEffect::chancePercent);

    py::class_<FixedDamageEffect>(m, "FixedDamageEffect")
        .def_readonly("amount", &FixedDamageEffect::amount)
        .def_readonly("equals_level", &FixedDamageEffect::equalsLevel);

    py::class_<OneHitKoEffect>(m, "OneHitKoEffect");

    py::class_<ProtectEffect>(m, "ProtectEffect");

    py::class_<InflictConfusionEffect>(m, "InflictConfusionEffect")
        .def_readonly("chance_percent", &InflictConfusionEffect::chancePercent)
        .def_readonly("target", &InflictConfusionEffect::target);

    py::class_<ChargeEffect>(m, "ChargeEffect")
        .def_readonly("skip_weather", &ChargeEffect::skipWeather);

    py::class_<TrapEffect>(m, "TrapEffect")
        .def_readonly("min_turns", &TrapEffect::minTurns)
        .def_readonly("max_turns", &TrapEffect::maxTurns);

    py::class_<InfatuateEffect>(m, "InfatuateEffect")
        .def_readonly("chance_percent", &InfatuateEffect::chancePercent);

    py::class_<SwitchOutEffect>(m, "SwitchOutEffect");

    py::class_<TransformEffect>(m, "TransformEffect");

    py::class_<CopyMoveEffect>(m, "CopyMoveEffect")
        .def_readonly("pp", &CopyMoveEffect::pp);

    py::class_<SetTerrainEffect>(m, "SetTerrainEffect")
        .def_readonly("terrain_id", &SetTerrainEffect::terrainId);

    py::class_<CallMoveEffect>(m, "CallMoveEffect")
        .def_readonly("from_target", &CallMoveEffect::fromTarget);

    py::class_<ScreenEffect>(m, "ScreenEffect")
        .def_readonly("category", &ScreenEffect::category)
        .def_readonly("turns", &ScreenEffect::turns)
        .def_readonly("multiplier", &ScreenEffect::multiplier);

    py::class_<TypeImmunityAbility>(m, "TypeImmunityAbility")
        .def_readonly("move_type", &TypeImmunityAbility::moveType);

    py::class_<LowHpBoostAbility>(m, "LowHpBoostAbility")
        .def_readonly("move_type", &LowHpBoostAbility::moveType)
        .def_readonly("hp_below_percent", &LowHpBoostAbility::hpBelowPercent)
        .def_readonly("multiplier", &LowHpBoostAbility::multiplier);

    py::class_<ContactStatusAbility>(m, "ContactStatusAbility")
        .def_readonly("status", &ContactStatusAbility::status)
        .def_readonly("chance_percent", &ContactStatusAbility::chancePercent);

    py::class_<StatusImmunityAbility>(m, "StatusImmunityAbility")
        .def_readonly("statuses", &StatusImmunityAbility::statuses);

    py::class_<EntryStatStageAbility>(m, "EntryStatStageAbility")
        .def_readonly("stat", &EntryStatStageAbility::stat)
        .def_readonly("stages", &EntryStatStageAbility::stages);

    py::class_<ReflectStatusAbility>(m, "ReflectStatusAbility");

    py::class_<EncounterRateAbility>(m, "EncounterRateAbility")
        .def_readonly("percent", &EncounterRateAbility::percent);

    py::class_<HealHpEffect>(m, "HealHpEffect")
        .def_readonly("amount", &HealHpEffect::amount)
        .def_readonly("full", &HealHpEffect::full);

    py::class_<CureStatusEffect>(m, "CureStatusEffect")
        .def_readonly("status", &CureStatusEffect::status);

    py::class_<ReviveEffect>(m, "ReviveEffect")
        .def_readonly("percent_of_max_hp", &ReviveEffect::percentOfMaxHp);

    py::class_<RestorePpEffect>(m, "RestorePpEffect")
        .def_readonly("amount", &RestorePpEffect::amount)
        .def_readonly("all_moves", &RestorePpEffect::allMoves);

    py::class_<GainLevelsEffect>(m, "GainLevelsEffect")
        .def_readonly("levels", &GainLevelsEffect::levels);

    py::class_<CatchEffect>(m, "CatchEffect")
        .def_readonly("multiplier", &CatchEffect::multiplier)
        .def_readonly("guaranteed", &CatchEffect::guaranteed);

    py::class_<TeachMoveEffect>(m, "TeachMoveEffect")
        .def_readonly("move_id", &TeachMoveEffect::moveId);

    py::class_<EvolveEffect>(m, "EvolveEffect");

    py::class_<AddEvEffect>(m, "AddEvEffect")
        .def_readonly("stat", &AddEvEffect::stat)
        .def_readonly("amount", &AddEvEffect::amount)
        .def_readonly("limit", &AddEvEffect::limit);

    py::class_<RaisePpEffect>(m, "RaisePpEffect")
        .def_readonly("max_ups", &RaisePpEffect::maxUps)
        .def_readonly("percent_per_up", &RaisePpEffect::percentPerUp);

    py::class_<MoveData>(m, "MoveData")
        .def_readonly("id", &MoveData::id)
        .def_readonly("type", &MoveData::type)
        .def_readonly("category", &MoveData::category)
        .def_readonly("power", &MoveData::power)
        .def_readonly("accuracy", &MoveData::accuracy)
        .def_readonly("pp", &MoveData::pp)
        .def_readonly("priority", &MoveData::priority)
        .def_readonly("typeless", &MoveData::typeless)
        .def_readonly("hm", &MoveData::hm)
        .def_readonly("target", &MoveData::target)
        .def_readonly("effects", &MoveData::effects)
        .def_property_readonly("never_misses", &MoveData::neverMisses);

    py::class_<AbilityData>(m, "AbilityData")
        .def_readonly("id", &AbilityData::id)
        .def_readonly("effects", &AbilityData::effects);

    py::class_<HeldItemData>(m, "HeldItemData")
        .def_readonly("trigger", &HeldItemData::trigger)
        .def_readonly("hp_below_percent", &HeldItemData::hpBelowPercent)
        .def_readonly("consume", &HeldItemData::consume)
        .def_readonly("heal_percent_max_hp", &HeldItemData::healPercentMaxHp)
        .def_readonly("boost_type", &HeldItemData::boostType)
        .def_readonly("boost_multiplier", &HeldItemData::boostMultiplier)
        .def_readonly("share_experience_percent", &HeldItemData::shareExperiencePercent)
        .def_readonly("boost_category", &HeldItemData::boostCategory)
        .def_readonly("category_multiplier", &HeldItemData::categoryMultiplier)
        .def_readonly("damage_multiplier", &HeldItemData::damageMultiplier)
        .def_readonly("recoil_percent", &HeldItemData::recoilPercent)
        .def_readonly("contact_damage_percent", &HeldItemData::contactDamagePercent)
        .def_readonly("survive_at_full", &HeldItemData::surviveAtFull)
        .def_readonly("stage_boost_stat", &HeldItemData::stageBoostStat)
        .def_readonly("stage_boost_stages", &HeldItemData::stageBoostStages);

    py::class_<RodData>(m, "RodData")
        .def_readonly("encounter_kind", &RodData::encounterKind)
        .def_readonly("bite_chance", &RodData::biteChance);

    py::class_<RepelData>(m, "RepelData")
        .def_readonly("steps", &RepelData::steps);

    py::class_<ItemData>(m, "ItemData")
        .def_readonly("id", &ItemData::id)
        .def_readonly("category", &ItemData::category)
        .def_readonly("price", &ItemData::price)
        .def_readonly("max_stack", &ItemData::maxStack)
        .def_readonly("effects", &ItemData::effects)
        .def_readonly("held", &ItemData::held)
        .def_readonly("rod", &ItemData::rod)
        .def_readonly("repel", &ItemData::repel);

    py::class_<LearnsetEntry>(m, "LearnsetEntry")
        .def_readonly("level", &LearnsetEntry::level)
        .def_readonly("move_id", &LearnsetEntry::moveId);

    py::class_<Evolution>(m, "Evolution")
        .def_readonly("target_species_id", &Evolution::targetSpeciesId)
        .def_readonly("trigger", &Evolution::trigger)
        .def_readonly("level", &Evolution::level)
        .def_readonly("item_id", &Evolution::itemId)
        .def_readonly("friendship", &Evolution::friendship)
        .def_readonly("period_id", &Evolution::periodId)
        .def_readonly("held_item_id", &Evolution::heldItemId);

    py::class_<BattleForm>(m, "BattleForm")
        .def_readonly("species_id", &BattleForm::speciesId)
        .def_readonly("trigger", &BattleForm::trigger)
        .def_readonly("weather_id", &BattleForm::weatherId)
        .def_readonly("item_id", &BattleForm::itemId)
        .def_readonly("hp_below_percent", &BattleForm::hpBelowPercent);

    py::class_<SpeciesEncounter>(m, "SpeciesEncounter")
        .def_readonly("map_id", &SpeciesEncounter::mapId)
        .def_readonly("kind", &SpeciesEncounter::kind)
        .def_readonly("min_level", &SpeciesEncounter::minLevel)
        .def_readonly("max_level", &SpeciesEncounter::maxLevel)
        .def_readonly("weight", &SpeciesEncounter::weight)
        .def_readonly("periods", &SpeciesEncounter::periods);

    py::class_<SpeciesData>(m, "SpeciesData")
        .def_readonly("id", &SpeciesData::id)
        .def_readonly("dex_number", &SpeciesData::dexNumber)
        .def_readonly("types", &SpeciesData::types)
        .def_readonly("base_stats", &SpeciesData::baseStats)
        .def_readonly("male_percent", &SpeciesData::malePercent)
        .def_readonly("abilities", &SpeciesData::abilities)
        .def_readonly("hidden_abilities", &SpeciesData::hiddenAbilities)
        .def_readonly("height_dm", &SpeciesData::heightDm)
        .def_readonly("weight_hg", &SpeciesData::weightHg)
        .def_readonly("egg_groups", &SpeciesData::eggGroups)
        .def_readonly("hatch_steps", &SpeciesData::hatchSteps)
        .def_readonly("growth_rate_id", &SpeciesData::growthRateId)
        .def_readonly("base_experience", &SpeciesData::baseExperience)
        .def_readonly("catch_rate", &SpeciesData::catchRate)
        .def_readonly("ev_yield", &SpeciesData::evYield)
        .def_readonly("learnset", &SpeciesData::learnset)
        .def_readonly("evolutions", &SpeciesData::evolutions)
        .def_readonly("battle_forms", &SpeciesData::battleForms)
        .def_readonly("form_of", &SpeciesData::formOf)
        .def_readonly("encounters", &SpeciesData::encounters)
        .def_readonly("machine_moves", &SpeciesData::machineMoves);

    py::class_<PokemonSpec>(m, "PokemonSpec")
        .def(py::init([](const py::kwargs& kwargs) { return fromKwargs<PokemonSpec>(kwargs); }))
        .def_readwrite("species_id", &PokemonSpec::speciesId)
        .def_readwrite("level", &PokemonSpec::level)
        .def_readwrite("nature_id", &PokemonSpec::natureId)
        .def_readwrite("ivs", &PokemonSpec::ivs)
        .def_readwrite("nickname", &PokemonSpec::nickname)
        .def_readwrite("moves", &PokemonSpec::moves)
        .def_readwrite("held_item_id", &PokemonSpec::heldItemId)
        .def_readwrite("gender", &PokemonSpec::gender)
        .def_readwrite("ability_id", &PokemonSpec::abilityId)
        .def_readwrite("shiny", &PokemonSpec::shiny)
        .def_readwrite("egg_steps", &PokemonSpec::eggSteps)
        .def_readwrite("owner_id", &PokemonSpec::ownerId)
        .def_readwrite("original_trainer_id", &PokemonSpec::originalTrainerId)
        .def_readwrite("original_trainer_name", &PokemonSpec::originalTrainerName)
        .def_readwrite("original_trainer_number", &PokemonSpec::originalTrainerNumber);

    py::class_<BagEntry>(m, "BagEntry")
        .def(py::init([](const py::kwargs& kwargs) { return fromKwargs<BagEntry>(kwargs); }))
        .def_readwrite("item_id", &BagEntry::itemId)
        .def_readwrite("quantity", &BagEntry::quantity);

    py::class_<TrainerData>(m, "TrainerData")
        .def_readonly("id", &TrainerData::id)
        .def_readonly("name_key", &TrainerData::nameKey)
        .def_readonly("trainer_class", &TrainerData::trainerClass)
        .def_readonly("gender", &TrainerData::gender)
        .def_readonly("party", &TrainerData::party)
        .def_readonly("bag", &TrainerData::bag)
        .def_readonly("reward", &TrainerData::reward)
        .def_readonly("active_per_side", &TrainerData::activePerSide)
        .def_readonly("ai_id", &TrainerData::aiId)
        .def_readonly("dialogue", &TrainerData::dialogue)
        .def_readonly("obedience_level", &TrainerData::obedienceLevel);

    py::class_<ShopEntry>(m, "ShopEntry")
        .def_readonly("item_id", &ShopEntry::itemId)
        .def_readonly("price", &ShopEntry::price);

    py::class_<ShopData>(m, "ShopData")
        .def_readonly("id", &ShopData::id)
        .def_readonly("name_key", &ShopData::nameKey)
        .def_readonly("stock", &ShopData::stock);

    py::class_<TileData>(m, "TileData")
        .def_readonly("id", &TileData::id)
        .def_readonly("symbol", &TileData::symbol)
        .def_readonly("kind", &TileData::kind)
        .def_readonly("requires_move", &TileData::requiresMove)
        .def_readonly("break_with", &TileData::breakWith)
        .def_readonly("becomes", &TileData::becomes)
        .def_readonly("encounter", &TileData::encounter)
        .def_readonly("encounter_chance", &TileData::encounterChance);

    py::class_<TimePeriod>(m, "TimePeriod")
        .def_readonly("id", &TimePeriod::id)
        .def_readonly("start_hour", &TimePeriod::from)
        .def_readonly("end_hour", &TimePeriod::to)
        .def("contains", &TimePeriod::contains, py::arg("hour"));

    py::class_<BuildingData>(m, "BuildingData")
        .def_readonly("id", &BuildingData::id)
        .def_readonly("name_key", &BuildingData::nameKey)
        .def_readonly("kind", &BuildingData::kind)
        .def_readonly("width", &BuildingData::width)
        .def_readonly("height", &BuildingData::height)
        .def_readonly("door", &BuildingData::door)
        .def_readonly("interior_map", &BuildingData::interiorMap)
        .def_readonly("interior_entry", &BuildingData::interiorEntry)
        .def_readonly("shop_id", &BuildingData::shopId)
        .def_readonly("services", &BuildingData::services)
        .def_readonly("facade", &BuildingData::facade)
        .def_property_readonly("has_interior", &BuildingData::hasInterior)
        .def("has_service", &BuildingData::hasService, py::arg("service"));

    py::class_<BuildingPlacement>(m, "BuildingPlacement")
        .def_readonly("building_id", &BuildingPlacement::buildingId)
        .def_readonly("origin", &BuildingPlacement::origin)
        .def_readonly("width", &BuildingPlacement::width)
        .def_readonly("height", &BuildingPlacement::height)
        .def_readonly("door", &BuildingPlacement::door)
        .def_readonly("conditions", &BuildingPlacement::conditions)
        .def("covers", &BuildingPlacement::covers, py::arg("position"));

    py::class_<TrainerPlacement>(m, "TrainerPlacement")
        .def_readonly("trainer_id", &TrainerPlacement::trainerId)
        .def_readonly("at", &TrainerPlacement::at)
        .def_readonly("facing", &TrainerPlacement::facing)
        .def_readonly("sight", &TrainerPlacement::sight)
        .def_readonly("conditions", &TrainerPlacement::conditions)
        .def_readonly("sets_flags", &TrainerPlacement::setsFlags)
        .def_readonly("badge", &TrainerPlacement::badge);

    py::class_<TalkerPlacement>(m, "TalkerPlacement")
        .def_readonly("id", &TalkerPlacement::id)
        .def_readonly("text_key", &TalkerPlacement::textKey)
        .def_readonly("at", &TalkerPlacement::at)
        .def_readonly("conditions", &TalkerPlacement::conditions)
        .def_readonly("sets_flags", &TalkerPlacement::setsFlags);

    py::class_<PickupPlacement>(m, "PickupPlacement")
        .def_readonly("id", &PickupPlacement::id)
        .def_readonly("item_id", &PickupPlacement::itemId)
        .def_readonly("quantity", &PickupPlacement::quantity)
        .def_readonly("at", &PickupPlacement::at)
        .def_readonly("conditions", &PickupPlacement::conditions);

    py::class_<EventPlacement>(m, "EventPlacement")
        .def_readonly("event_id", &EventPlacement::eventId)
        .def_readonly("at", &EventPlacement::at)
        .def_readonly("trigger", &EventPlacement::trigger)
        .def_readonly("conditions", &EventPlacement::conditions)
        .def_readonly("once", &EventPlacement::once);

    py::class_<MapExit>(m, "MapExit")
        .def_readonly("at", &MapExit::at)
        .def_readonly("to_map", &MapExit::toMap)
        .def_readonly("to", &MapExit::to)
        .def_readonly("conditions", &MapExit::conditions);

    py::class_<MapData>(m, "MapData")
        .def_readonly("id", &MapData::id)
        .def_readonly("name_key", &MapData::nameKey)
        .def_readonly("width", &MapData::width)
        .def_readonly("height", &MapData::height)
        .def_readonly("tiles", &MapData::tiles)
        .def_readonly("buildings", &MapData::buildings)
        .def_readonly("exits", &MapData::exits)
        .def_readonly("trainers", &MapData::trainers)
        .def_readonly("events", &MapData::events)
        .def_readonly("talkers", &MapData::talkers)
        .def_readonly("pickups", &MapData::pickups)
        .def("in_bounds", &MapData::inBounds, py::arg("position"))
        .def("tile_id_at", &MapData::tileIdAt, py::arg("position"))
        .def("building_covering", [](const py::object& self, Position key) {
            return optionalRef(self.cast<const MapData&>().buildingCovering(key), self);
        }, py::arg("key"))
        .def("building_with_door_at", [](const py::object& self, Position key) {
            return optionalRef(self.cast<const MapData&>().buildingWithDoorAt(key), self);
        }, py::arg("key"))
        .def("exit_at", [](const py::object& self, Position key) {
            return optionalRef(self.cast<const MapData&>().exitAt(key), self);
        }, py::arg("key"))
        .def("trainer_at", [](const py::object& self, Position key) {
            return optionalRef(self.cast<const MapData&>().trainerAt(key), self);
        }, py::arg("key"))
        .def("find_trainer", [](const py::object& self, const std::string& key) {
            return optionalRef(self.cast<const MapData&>().findTrainer(key), self);
        }, py::arg("key"))
        .def("event_at", [](const py::object& self, Position key) {
            return optionalRef(self.cast<const MapData&>().eventAt(key), self);
        }, py::arg("key"))
        .def("talker_at", [](const py::object& self, Position key) {
            return optionalRef(self.cast<const MapData&>().talkerAt(key), self);
        }, py::arg("key"))
        .def("pickup_at", [](const py::object& self, Position key) {
            return optionalRef(self.cast<const MapData&>().pickupAt(key), self);
        }, py::arg("key"));

    py::class_<QuestObjective>(m, "QuestObjective")
        .def_readonly("id", &QuestObjective::id)
        .def_readonly("text_key", &QuestObjective::textKey)
        .def_readonly("conditions", &QuestObjective::conditions);

    py::class_<QuestItemReward>(m, "QuestItemReward")
        .def(py::init([](const py::kwargs& kwargs) { return fromKwargs<QuestItemReward>(kwargs); }))
        .def_readwrite("item_id", &QuestItemReward::itemId)
        .def_readwrite("quantity", &QuestItemReward::quantity);

    py::class_<QuestRewards>(m, "QuestRewards")
        .def_readonly("money", &QuestRewards::money)
        .def_readonly("items", &QuestRewards::items)
        .def_readonly("flags", &QuestRewards::flags);

    py::class_<QuestData>(m, "QuestData")
        .def_readonly("id", &QuestData::id)
        .def_readonly("name_key", &QuestData::nameKey)
        .def_readonly("description_key", &QuestData::descriptionKey)
        .def_readonly("conditions", &QuestData::conditions)
        .def_readonly("objectives", &QuestData::objectives)
        .def_readonly("rewards", &QuestData::rewards);

    py::class_<DefeatRule>(m, "DefeatRule")
        .def_readonly("money_loss_percent", &DefeatRule::moneyLossPercent)
        .def_readonly("money_loss_max", &DefeatRule::moneyLossMax)
        .def_readonly("return_to", &DefeatRule::returnTo)
        .def_readonly("building_id", &DefeatRule::buildingId);

    py::class_<ClockConfig>(m, "ClockConfig")
        .def_readonly("start_hour", &ClockConfig::startHour)
        .def_readonly("game_seconds_per_second", &ClockConfig::gameSecondsPerSecond);

    py::class_<FlyPoint>(m, "FlyPoint")
        .def_readonly("map_id", &FlyPoint::mapId)
        .def_readonly("position", &FlyPoint::position);

    py::class_<EncounterGroupOption>(m, "EncounterGroupOption")
        .def_readonly("size", &EncounterGroupOption::size)
        .def_readonly("weight", &EncounterGroupOption::weight);

    py::class_<WorldConfig>(m, "WorldConfig")
        .def_readonly("start_map", &WorldConfig::startMap)
        .def_readonly("start_position", &WorldConfig::startPosition)
        .def_readonly("building_kinds", &WorldConfig::buildingKinds)
        .def_readonly("tiles", &WorldConfig::tiles)
        .def_readonly("time_of_day", &WorldConfig::timeOfDay)
        .def_readonly("flags", &WorldConfig::flags)
        .def_readonly("sell_percent", &WorldConfig::sellPercent)
        .def_readonly("defeat", &WorldConfig::defeat)
        .def_readonly("clock", &WorldConfig::clock)
        .def_readonly("fly_points", &WorldConfig::flyPoints)
        .def_readonly("encounter_groups", &WorldConfig::encounterGroups)
        .def("find_tile", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const WorldConfig&>().findTile(id), self);
        }, py::arg("id"))
        .def("find_period", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const WorldConfig&>().findPeriod(id), self);
        }, py::arg("id"))
        .def("find_fly_point", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const WorldConfig&>().findFlyPoint(id), self);
        }, py::arg("id"));

    py::class_<FriendshipTier>(m, "FriendshipTier")
        .def_readonly("below", &FriendshipTier::below)
        .def_readonly("gain", &FriendshipTier::gain);

    py::class_<GameConfig>(m, "GameConfig")
        .def_readonly("max_party_size", &GameConfig::maxPartySize)
        .def_readonly("max_moves", &GameConfig::maxMoves)
        .def_readonly("max_item_stack", &GameConfig::maxItemStack)
        .def_readonly("pc_box_count", &GameConfig::pcBoxCount)
        .def_readonly("pc_box_size", &GameConfig::pcBoxSize)
        .def_readonly("max_iv", &GameConfig::maxIv)
        .def_readonly("max_ev_per_stat", &GameConfig::maxEvPerStat)
        .def_readonly("max_ev_total", &GameConfig::maxEvTotal)
        .def_readonly("nature_increase_percent", &GameConfig::natureIncreasePercent)
        .def_readonly("nature_decrease_percent", &GameConfig::natureDecreasePercent)
        .def_readonly("base_friendship", &GameConfig::baseFriendship)
        .def_readonly("max_level", &GameConfig::maxLevel)
        .def_readonly("shiny_odds", &GameConfig::shinyOdds)
        .def_readonly("default_hatch_steps", &GameConfig::defaultHatchSteps)
        .def_readonly("egg_check_steps", &GameConfig::eggCheckSteps)
        .def_readonly("egg_same_species_percent", &GameConfig::eggSameSpeciesPercent)
        .def_readonly("egg_different_species_percent", &GameConfig::eggDifferentSpeciesPercent)
        .def_readonly("egg_inherited_ivs", &GameConfig::eggInheritedIvs)
        .def_readonly("friendship_on_level_up", &GameConfig::friendshipOnLevelUp)
        .def_readonly("friendship_on_level_up_otherwise", &GameConfig::friendshipOnLevelUpOtherwise)
        .def_readonly("friendship_on_faint", &GameConfig::friendshipOnFaint)
        .def_readonly("friendship_on_hatch", &GameConfig::friendshipOnHatch)
        .def_readonly("hall_of_fame_money", &GameConfig::hallOfFameMoney)
        .def_readonly("hall_of_fame_badge", &GameConfig::hallOfFameBadge)
        .def_readonly("day_care_capacity", &GameConfig::dayCareCapacity)
        .def_readonly("base_obedience_level", &GameConfig::baseObedienceLevel)
        .def_readonly("stat_base_multiplier", &GameConfig::statBaseMultiplier)
        .def_readonly("stat_ev_divisor", &GameConfig::statEvDivisor)
        .def_readonly("stat_level_divisor", &GameConfig::statLevelDivisor)
        .def_readonly("hp_level_bonus", &GameConfig::hpLevelBonus)
        .def_readonly("stat_flat_bonus", &GameConfig::statFlatBonus);

    py::class_<NewGameConfig>(m, "NewGameConfig")
        .def_readonly("party", &NewGameConfig::party)
        .def_readonly("bag", &NewGameConfig::bag)
        .def_readonly("money", &NewGameConfig::money)
        .def_readonly("flags", &NewGameConfig::flags)
        .def_readonly("start", &NewGameConfig::start)
        .def_readonly("facing", &NewGameConfig::facing);

    py::class_<Nature>(m, "Nature")
        .def_readonly("id", &Nature::id)
        .def_readonly("increase", &Nature::increase)
        .def_readonly("decrease", &Nature::decrease)
        .def_property_readonly("is_neutral", &Nature::isNeutral)
        .def("modifier_percent", &Nature::modifierPercent, py::arg("stat"), py::arg("cfg"));

    py::class_<WeatherData>(m, "WeatherData")
        .def_readonly("id", &WeatherData::id)
        .def_readonly("turns", &WeatherData::turns)
        .def_readonly("damage_multipliers", &WeatherData::damageMultipliers)
        .def_readonly("residual_denominator", &WeatherData::residualDenominator)
        .def_readonly("immune_types", &WeatherData::immuneTypes);

    py::class_<TerrainData>(m, "TerrainData")
        .def_readonly("id", &TerrainData::id)
        .def_readonly("turns", &TerrainData::turns)
        .def_readonly("damage_multipliers", &TerrainData::damageMultipliers)
        .def_readonly("heal_denominator", &TerrainData::healDenominator)
        .def_readonly("blocked_statuses", &TerrainData::blockedStatuses);

    py::class_<BattleConfig>(m, "BattleConfig")
        .def_readonly("stab_multiplier", &BattleConfig::stabMultiplier)
        .def_readonly("critical_multiplier", &BattleConfig::criticalMultiplier)
        .def_readonly("critical_stage_denominators", &BattleConfig::criticalStageDenominators)
        .def_readonly("random_damage_min_percent", &BattleConfig::randomDamageMinPercent)
        .def_readonly("random_damage_max_percent", &BattleConfig::randomDamageMaxPercent)
        .def_readonly("burn_attack_multiplier", &BattleConfig::burnAttackMultiplier)
        .def_readonly("stat_stage_limit", &BattleConfig::statStageLimit)
        .def_readonly("paralysis_full_paralysis_percent", &BattleConfig::paralysisFullParalysisPercent)
        .def_readonly("thaw_percent", &BattleConfig::thawPercent)
        .def_readonly("sleep_min_turns", &BattleConfig::sleepMinTurns)
        .def_readonly("sleep_max_turns", &BattleConfig::sleepMaxTurns)
        .def_readonly("burn_damage_denominator", &BattleConfig::burnDamageDenominator)
        .def_readonly("poison_damage_denominator", &BattleConfig::poisonDamageDenominator)
        .def_readonly("bad_poison_damage_denominator", &BattleConfig::badPoisonDamageDenominator)
        .def_readonly("catch_sleep_freeze_bonus", &BattleConfig::catchSleepFreezeBonus)
        .def_readonly("catch_other_status_bonus", &BattleConfig::catchOtherStatusBonus)
        .def_readonly("struggle_move", &BattleConfig::struggleMove)
        .def_readonly("ai_switch_threat_multiplier", &BattleConfig::aiSwitchThreatMultiplier)
        .def_readonly("ai_switch_chance_percent", &BattleConfig::aiSwitchChancePercent)
        .def_readonly("ai_heal_below_percent", &BattleConfig::aiHealBelowPercent)
        .def_readonly("active_per_side", &BattleConfig::activePerSide)
        .def_readonly("spread_damage_multiplier", &BattleConfig::spreadDamageMultiplier)
        .def_readonly("trap_damage_denominator", &BattleConfig::trapDamageDenominator)
        .def_readonly("infatuation_immobilize_percent", &BattleConfig::infatuationImmobilizePercent)
        .def_readonly("confusion_min_turns", &BattleConfig::confusionMinTurns)
        .def_readonly("confusion_max_turns", &BattleConfig::confusionMaxTurns)
        .def_readonly("confusion_self_hit_percent", &BattleConfig::confusionSelfHitPercent)
        .def_readonly("confusion_self_hit_power", &BattleConfig::confusionSelfHitPower)
        .def_readonly("status_immune_types", &BattleConfig::statusImmuneTypes)
        .def_readonly("weathers", &BattleConfig::weathers)
        .def_readonly("terrains", &BattleConfig::terrains)
        .def_readonly("grounded_except_type", &BattleConfig::groundedExceptType)
        .def_readonly("experience_divisor", &BattleConfig::experienceDivisor)
        .def_readonly("trainer_experience_percent", &BattleConfig::trainerExperiencePercent)
        .def_readonly("catch_shakes", &BattleConfig::catchShakes)
        .def_readonly("catch_guaranteed_above", &BattleConfig::catchGuaranteedAbove)
        .def_readonly("catch_shake_numerator", &BattleConfig::catchShakeNumerator)
        .def_readonly("catch_shake_denominator", &BattleConfig::catchShakeDenominator)
        .def_readonly("catch_roll_range", &BattleConfig::catchRollRange)
        .def_readonly("escape_speed_factor", &BattleConfig::escapeSpeedFactor)
        .def_readonly("escape_attempt_bonus", &BattleConfig::escapeAttemptBonus)
        .def_readonly("escape_roll_range", &BattleConfig::escapeRollRange)
        .def_readonly("custom_statuses", &BattleConfig::customStatuses)
        .def("find_status", [](const BattleConfig& self, const std::string& id) { return self.findStatus(id); }, py::arg("id"))
        .def("find_weather", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const BattleConfig&>().findWeather(id), self);
        }, py::arg("id"))
        .def("find_terrain", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const BattleConfig&>().findTerrain(id), self);
        }, py::arg("id"));
}

}

void bindData(py::module_& m) {
    bindEnums(m);
    bindStructs(m);

    m.def("stat_id", [](pokelib::Stat value) { return std::string(statId(value)); }, py::arg("value"));
    m.def("stat_from_id", [](const std::string& id) { return statFromId(id); }, py::arg("id"));
    m.def("stage_stat_id", [](pokelib::StageStat value) { return std::string(stageStatId(value)); }, py::arg("value"));
    m.def("stage_stat_from_id", [](const std::string& id) { return stageStatFromId(id); }, py::arg("id"));
    m.def("status_id", [](const pokelib::Status& value) { return statusId(value); }, py::arg("value"));
    m.def("status_from_id", [](const std::string& id) { return statusFromId(id); }, py::arg("id"));
    m.def("gender_id", [](pokelib::Gender value) { return std::string(genderId(value)); }, py::arg("value"));
    m.def("gender_from_id", [](const std::string& id) { return genderFromId(id); }, py::arg("id"));
    m.def("gender_from_roll", &genderFromRoll);
    m.def("species_allows_gender", &speciesAllowsGender);
    m.def("item_category_id", [](pokelib::ItemCategory value) { return std::string(itemCategoryId(value)); }, py::arg("value"));
    m.def("item_category_from_id", [](const std::string& id) { return itemCategoryFromId(id); }, py::arg("id"));
    m.def("tile_kind_id", [](pokelib::TileKind value) { return std::string(tileKindId(value)); }, py::arg("value"));
    m.def("tile_kind_from_id", [](const std::string& id) { return tileKindFromId(id); }, py::arg("id"));
    m.def("direction_id", [](pokelib::Direction value) { return std::string(directionId(value)); }, py::arg("value"));
    m.def("direction_from_id", [](const std::string& id) { return directionFromId(id); }, py::arg("id"));
    m.def("event_trigger_id", [](pokelib::EventTrigger value) { return std::string(eventTriggerId(value)); }, py::arg("value"));
    m.def("event_trigger_from_id", [](const std::string& id) { return eventTriggerFromId(id); }, py::arg("id"));
    m.def("building_service_id", [](pokelib::BuildingService value) { return std::string(buildingServiceId(value)); }, py::arg("value"));
    m.def("building_service_from_id", [](const std::string& id) { return buildingServiceFromId(id); }, py::arg("id"));
    m.def("defeat_return_id", [](pokelib::DefeatReturn value) { return std::string(defeatReturnId(value)); }, py::arg("value"));
    m.def("defeat_return_from_id", [](const std::string& id) { return defeatReturnFromId(id); }, py::arg("id"));
    m.def("pickup_flag", [](const std::string& map, const std::string& pickup) { return pickupFlag(map, pickup); }, py::arg("map"), py::arg("pickup"));

    py::class_<TypeChart>(m, "TypeChart")
        .def(py::init<std::vector<std::string>>(), py::arg("ids"))
        .def("__len__", &TypeChart::size)
        .def_property_readonly("ids", &TypeChart::ids)
        .def("id", &TypeChart::id, py::arg("type_index"))
        .def("index_of", [](const TypeChart& self, const std::string& id) { return self.indexOf(id); }, py::arg("id"))
        .def("set_effectiveness", &TypeChart::setEffectiveness, py::arg("attacker"), py::arg("defender"), py::arg("multiplier"))
        .def("effectiveness", [](const TypeChart& self, std::size_t a, std::size_t d) { return self.effectiveness(a, d); }, py::arg("a"), py::arg("d"))
        .def("effectiveness", [](const TypeChart& self, const std::string& a, const std::string& d) {
            return self.effectiveness(a, d);
        }, py::arg("a"), py::arg("d"));

    py::class_<GrowthRate>(m, "GrowthRate")
        .def(py::init<std::string, std::vector<int>>(), py::arg("id"), py::arg("exp_by_level"))
        .def_property_readonly("id", &GrowthRate::id)
        .def_property_readonly("max_level", &GrowthRate::maxLevel)
        .def("exp_for_level", &GrowthRate::expForLevel, py::arg("level"))
        .def("level_for_exp", &GrowthRate::levelForExp, py::arg("total_exp"));

    const auto ref = py::return_value_policy::reference_internal;
    py::class_<IDataRepository>(m, "DataRepository")
        .def("types", &IDataRepository::types, ref)
        .def("natures", &IDataRepository::natures, ref)
        .def("find_nature", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const IDataRepository&>().findNature(id), self);
        }, py::arg("id"))
        .def("nature", [](const IDataRepository& self, const std::string& id) -> const Nature& { return self.nature(id); }, ref, py::arg("id"))
        .def("growth_rates", &IDataRepository::growthRates, ref)
        .def("find_growth_rate", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const IDataRepository&>().findGrowthRate(id), self);
        }, py::arg("id"))
        .def("growth_rate", [](const IDataRepository& self, const std::string& id) -> const GrowthRate& { return self.growthRate(id); }, ref, py::arg("id"))
        .def("all_moves", &IDataRepository::allMoves, ref)
        .def("find_move", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const IDataRepository&>().findMove(id), self);
        }, py::arg("id"))
        .def("move", [](const IDataRepository& self, const std::string& id) -> const MoveData& { return self.move(id); }, ref, py::arg("id"))
        .def("all_abilities", &IDataRepository::allAbilities, ref)
        .def("find_ability", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const IDataRepository&>().findAbility(id), self);
        }, py::arg("id"))
        .def("ability", [](const IDataRepository& self, const std::string& id) -> const AbilityData& { return self.ability(id); }, ref, py::arg("id"))
        .def("all_items", &IDataRepository::allItems, ref)
        .def("find_item", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const IDataRepository&>().findItem(id), self);
        }, py::arg("id"))
        .def("item", [](const IDataRepository& self, const std::string& id) -> const ItemData& { return self.item(id); }, ref, py::arg("id"))
        .def("all_species", &IDataRepository::allSpecies, ref)
        .def("find_species", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const IDataRepository&>().findSpecies(id), self);
        }, py::arg("id"))
        .def("species", [](const IDataRepository& self, const std::string& id) -> const SpeciesData& { return self.species(id); }, ref, py::arg("id"))
        .def("all_trainers", &IDataRepository::allTrainers, ref)
        .def("find_trainer", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const IDataRepository&>().findTrainer(id), self);
        }, py::arg("id"))
        .def("trainer", [](const IDataRepository& self, const std::string& id) -> const TrainerData& { return self.trainer(id); }, ref, py::arg("id"))
        .def("all_buildings", &IDataRepository::allBuildings, ref)
        .def("find_building", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const IDataRepository&>().findBuilding(id), self);
        }, py::arg("id"))
        .def("building", [](const IDataRepository& self, const std::string& id) -> const BuildingData& { return self.building(id); }, ref, py::arg("id"))
        .def("all_maps", &IDataRepository::allMaps, ref)
        .def("find_map", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const IDataRepository&>().findMap(id), self);
        }, py::arg("id"))
        .def("map", [](const IDataRepository& self, const std::string& id) -> const MapData& { return self.map(id); }, ref, py::arg("id"))
        .def("all_quests", &IDataRepository::allQuests, ref)
        .def("find_quest", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const IDataRepository&>().findQuest(id), self);
        }, py::arg("id"))
        .def("quest", [](const IDataRepository& self, const std::string& id) -> const QuestData& { return self.quest(id); }, ref, py::arg("id"))
        .def("all_shops", &IDataRepository::allShops, ref)
        .def("find_shop", [](const py::object& self, const std::string& id) {
            return optionalRef(self.cast<const IDataRepository&>().findShop(id), self);
        }, py::arg("id"))
        .def("shop", [](const IDataRepository& self, const std::string& id) -> const ShopData& { return self.shop(id); }, ref, py::arg("id"))
        .def("find_species_by_dex", [](const py::object& self, int number) {
            return optionalRef(self.cast<const IDataRepository&>().findSpeciesByDex(number), self);
        }, py::arg("number"))
        .def("is_known_flag", [](const IDataRepository& self, const std::string& flag) { return self.isKnownFlag(flag); }, py::arg("flag"))
        .def("new_game_config", &IDataRepository::newGameConfig, ref)
        .def("status_effects", &IDataRepository::statusEffects, ref)
        .def("world_config", &IDataRepository::worldConfig, ref)
        .def("game_config", &IDataRepository::gameConfig, ref)
        .def("battle_config", &IDataRepository::battleConfig, ref);
}

}
