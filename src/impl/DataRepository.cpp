#include <algorithm>
#include <array>
#include <map>
#include <set>

#include "pokelib/status/StandardStatuses.hpp"
#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

constexpr std::string_view kTypesFile = "config/types.json";
constexpr std::string_view kNaturesFile = "config/natures.json";
constexpr std::string_view kGrowthFile = "config/growth_rates.json";
constexpr std::string_view kGameFile = "config/game.json";
constexpr std::string_view kBattleFile = "config/battle.json";
constexpr std::string_view kWorldFile = "config/world.json";
constexpr std::string_view kNewGameFile = "config/newgame.json";

class DataRepository final : public IDataRepository {
public:
    DataRepository(const core::IJsonService& json, const core::IResourceProvider& res)
        : json_(json), res_(res), types_(loadTypes()) {
        loadNatures();
        loadGrowthRates();
        loadGameConfig();
        loadBattleConfig();
        statuses_ = createStatusRegistry(battle_);
        registerStandardStatuses(*statuses_);
        loadMoves();
        checkStruggleMove();
        loadAbilities();
        loadItems();
        loadSpecies();
        loadTrainers();
        loadWorldConfig();
        loadShops();
        loadQuests();
        loadBuildings();
        loadMaps();
        loadNewGameConfig();
        checkDefeatBuilding();
        checkEncounters();
        checkEvolutionPeriods();
        checkBattleForms();
    }

    void checkBattleForms() const {
        for (const auto& d : species_) {
            if (!d.formOf.empty()) {
                const auto base = findSpecies(d.formOf);
                if (!base) throw DataError("species '" + d.id + "' is a form of unknown species '" + d.formOf + "'");
                if (base->get().dexNumber != d.dexNumber)
                    throw DataError("species '" + d.id + "' must share the dex number of '" + d.formOf + "'");
            }
            for (const auto& form : d.battleForms) {
                if (!findSpecies(form.speciesId))
                    throw DataError("species '" + d.id + "' has a battle form of unknown species '" + form.speciesId + "'");
                if (form.trigger == FormTrigger::Weather && !battle_.findWeather(form.weatherId))
                    throw DataError("species '" + d.id + "' has a form for unknown weather '" + form.weatherId + "'");
                if (form.trigger == FormTrigger::HeldItem && !findItem(form.itemId))
                    throw DataError("species '" + d.id + "' has a form for unknown item '" + form.itemId + "'");
            }
        }
    }

    void checkEvolutionPeriods() const {
        for (const auto& d : species_)
            for (const auto& ev : d.evolutions)
                if (!ev.periodId.empty() && !world_.findPeriod(ev.periodId))
                    throw DataError("species '" + d.id + "' evolves at unknown time of day '" + ev.periodId + "'");
    }

    const TypeChart& types() const override { return types_; }

    const std::vector<Nature>& natures() const override { return natures_; }
    OptionalRef<const Nature> findNature(std::string_view id) const override {
        auto it = std::find_if(natures_.begin(), natures_.end(),
                               [&](const Nature& n) { return n.id == id; });
        if (it == natures_.end()) return std::nullopt;
        return std::cref(*it);
    }
    const Nature& nature(std::string_view id) const override {
        if (auto n = findNature(id)) return n->get();
        throw DataError("unknown nature: " + std::string(id));
    }

    const std::vector<GrowthRate>& growthRates() const override { return growth_; }
    OptionalRef<const GrowthRate> findGrowthRate(std::string_view id) const override {
        auto it = std::find_if(growth_.begin(), growth_.end(),
                               [&](const GrowthRate& g) { return g.id() == id; });
        if (it == growth_.end()) return std::nullopt;
        return std::cref(*it);
    }
    const GrowthRate& growthRate(std::string_view id) const override {
        if (auto g = findGrowthRate(id)) return g->get();
        throw DataError("unknown growth rate: " + std::string(id));
    }

    const std::vector<MoveData>& allMoves() const override { return moves_; }
    OptionalRef<const MoveData> findMove(std::string_view id) const override {
        auto it = moveIndex_.find(id);
        if (it == moveIndex_.end()) return std::nullopt;
        return std::cref(moves_[it->second]);
    }
    const MoveData& move(std::string_view id) const override {
        if (auto m = findMove(id)) return m->get();
        throw DataError("unknown move: " + std::string(id));
    }

    const std::vector<AbilityData>& allAbilities() const override { return abilities_; }
    OptionalRef<const AbilityData> findAbility(std::string_view id) const override {
        auto it = abilityIndex_.find(id);
        if (it == abilityIndex_.end()) return std::nullopt;
        return std::cref(abilities_[it->second]);
    }
    const AbilityData& ability(std::string_view id) const override {
        if (auto a = findAbility(id)) return a->get();
        throw DataError("unknown ability: " + std::string(id));
    }

    const std::vector<ItemData>& allItems() const override { return items_; }
    OptionalRef<const ItemData> findItem(std::string_view id) const override {
        auto it = itemIndex_.find(id);
        if (it == itemIndex_.end()) return std::nullopt;
        return std::cref(items_[it->second]);
    }
    const ItemData& item(std::string_view id) const override {
        if (auto i = findItem(id)) return i->get();
        throw DataError("unknown item: " + std::string(id));
    }

    const std::vector<SpeciesData>& allSpecies() const override { return species_; }
    OptionalRef<const SpeciesData> findSpecies(std::string_view id) const override {
        auto it = speciesIndex_.find(id);
        if (it == speciesIndex_.end()) return std::nullopt;
        return std::cref(species_[it->second]);
    }
    OptionalRef<const SpeciesData> findSpeciesByDex(int dexNumber) const override {
        auto it = std::find_if(species_.begin(), species_.end(),
                               [&](const SpeciesData& d) { return d.dexNumber == dexNumber; });
        if (it == species_.end()) return std::nullopt;
        return std::cref(*it);
    }
    const SpeciesData& species(std::string_view id) const override {
        if (auto d = findSpecies(id)) return d->get();
        throw DataError("unknown species: " + std::string(id));
    }

    const std::vector<TrainerData>& allTrainers() const override { return trainers_; }
    OptionalRef<const TrainerData> findTrainer(std::string_view id) const override {
        auto it = trainerIndex_.find(id);
        if (it == trainerIndex_.end()) return std::nullopt;
        return std::cref(trainers_[it->second]);
    }
    const TrainerData& trainer(std::string_view id) const override {
        if (auto t = findTrainer(id)) return t->get();
        throw DataError("unknown trainer: " + std::string(id));
    }

    const std::vector<BuildingData>& allBuildings() const override { return buildings_; }
    OptionalRef<const BuildingData> findBuilding(std::string_view id) const override {
        auto it = buildingIndex_.find(id);
        if (it == buildingIndex_.end()) return std::nullopt;
        return std::cref(buildings_[it->second]);
    }
    const BuildingData& building(std::string_view id) const override {
        if (auto b = findBuilding(id)) return b->get();
        throw DataError("unknown building: " + std::string(id));
    }

    const std::vector<MapData>& allMaps() const override { return maps_; }
    OptionalRef<const MapData> findMap(std::string_view id) const override {
        auto it = mapIndex_.find(id);
        if (it == mapIndex_.end()) return std::nullopt;
        return std::cref(maps_[it->second]);
    }
    const MapData& map(std::string_view id) const override {
        if (auto m = findMap(id)) return m->get();
        throw DataError("unknown map: " + std::string(id));
    }

    const std::vector<QuestData>& allQuests() const override { return quests_; }
    OptionalRef<const QuestData> findQuest(std::string_view id) const override {
        auto it = questIndex_.find(id);
        if (it == questIndex_.end()) return std::nullopt;
        return std::cref(quests_[it->second]);
    }
    const QuestData& quest(std::string_view id) const override {
        if (auto q = findQuest(id)) return q->get();
        throw DataError("unknown quest: " + std::string(id));
    }

    const std::vector<ShopData>& allShops() const override { return shops_; }
    OptionalRef<const ShopData> findShop(std::string_view id) const override {
        auto it = shopIndex_.find(id);
        if (it == shopIndex_.end()) return std::nullopt;
        return std::cref(shops_[it->second]);
    }
    const ShopData& shop(std::string_view id) const override {
        if (auto s = findShop(id)) return s->get();
        throw DataError("unknown shop: " + std::string(id));
    }

    const NewGameConfig& newGameConfig() const override { return newGame_; }

    bool isKnownFlag(std::string_view flag) const override {
        if (std::ranges::find(world_.flags, flag) != world_.flags.end()) return true;
        constexpr std::string_view defeated = "defeated:";
        constexpr std::string_view event = "event:";
        constexpr std::string_view descriptive = "descriptive:";
        constexpr std::string_view picked = "picked:";
        constexpr std::string_view quest = "quest:";
        if (flag.starts_with(quest)) return flag.size() > quest.size();
        if (flag.starts_with(picked)) return flag.size() > picked.size();
        if (flag.starts_with(event)) return flag.size() > event.size();
        if (flag.starts_with(descriptive)) return flag.size() > descriptive.size();
        return flag.starts_with(defeated) && trainerIndex_.contains(flag.substr(defeated.size()));
    }

    const WorldConfig& worldConfig() const override { return world_; }

    const GameConfig& gameConfig() const override { return game_; }
    const BattleConfig& battleConfig() const override { return battle_; }
    IStatusRegistry& statusEffects() const override { return *statuses_; }

private:

    template <typename F>
    void withFile(std::string_view file, F&& fn) const {
        auto text = res_.read(file);
        if (!text) throw DataError("missing data file: " + std::string(file));
        try {
            fn(*json_.parse(*text));
        } catch (const core::JsonError& e) {
            throw DataError(std::string(file) + ": " + e.what());
        } catch (const DataError& e) {
            throw DataError(std::string(file) + ": " + e.what());
        }
    }

    std::vector<std::string> jsonFilesIn(std::string_view directory) const {
        std::vector<std::string> files;
        for (auto& f : res_.list(directory))
            if (f.ends_with(".json")) files.push_back(std::move(f));
        return files;
    }

    std::size_t typeIndex(const core::IJsonNode& node) const {
        const std::string id = node.asString();
        auto idx = types_.indexOf(id);
        if (!idx) throw DataError("unknown type '" + id + "' at " + node.path());
        return *idx;
    }

    static EffectTarget parseTarget(const core::IJsonNode& effect) {
        const std::string t = effect.getStringOr("target", "target");
        if (t == "self") return EffectTarget::Self;
        if (t == "target") return EffectTarget::Target;
        throw DataError("unknown effect target '" + t + "' at " + effect.path());
    }

    static int percent(const core::IJsonNode& node, std::string_view key, int fallback) {
        const int v = static_cast<int>(node.getIntOr(key, fallback));
        if (v < 0 || v > 100) throw DataError(std::string(key) + " must be between 0 and 100 at " + node.path());
        return v;
    }

    MoveEffect parseEffect(const core::IJsonNode& e) {
        const std::string type = e.getString("type");
        if (type == "inflictStatus") {
            const std::string id = e.getString("status");
            auto status = battle_.findStatus(id);
            if (!status || *status == Status::None)
                throw DataError("unknown status '" + id + "' at " + e.path());
            return InflictStatusEffect{*status, percent(e, "chance", 100), parseTarget(e)};
        }
        if (type == "statStage") {
            const std::string id = e.getString("stat");
            auto stat = stageStatFromId(id);
            if (!stat) throw DataError("unknown stat '" + id + "' at " + e.path());
            return StatStageEffect{*stat, static_cast<int>(e.getInt("stages")),
                                   percent(e, "chance", 100), parseTarget(e)};
        }
        if (type == "drain") return DrainEffect{percent(e, "percent", 50)};
        if (type == "recoil") return RecoilEffect{percent(e, "percent", 25)};
        if (type == "heal") return HealEffect{percent(e, "percent", 50)};
        if (type == "multiHit") {
            MultiHitEffect m{static_cast<int>(e.getInt("min")), static_cast<int>(e.getInt("max"))};
            if (m.minHits < 1 || m.maxHits < m.minHits)
                throw DataError("invalid multiHit range at " + e.path());
            return m;
        }
        if (type == "criticalStage") return CriticalStageEffect{static_cast<int>(e.getInt("stage"))};
        if (type == "flinch") return FlinchEffect{percent(e, "chance", 100)};
        if (type == "recoilMaxHp") return RecoilMaxHpEffect{percent(e, "percent", 25)};
        if (type == "setWeather") return SetWeatherEffect{e.getString("weather")};
        if (type == "fixedDamage") {
            FixedDamageEffect f{static_cast<int>(e.getIntOr("amount", 0)), e.getBoolOr("level", false)};
            if (!f.equalsLevel && f.amount < 1)
                throw DataError("fixedDamage needs a positive amount or level at " + e.path());
            return f;
        }
        if (type == "ohko") return OneHitKoEffect{};
        if (type == "charge") return ChargeEffect{e.contains("skipWeather") ? e.getString("skipWeather") : std::string()};
        if (type == "trap") {
            TrapEffect t{static_cast<int>(e.getIntOr("minTurns", 2)), static_cast<int>(e.getIntOr("maxTurns", 5))};
            if (t.minTurns < 1 || t.maxTurns < t.minTurns)
                throw DataError("trap turns must satisfy 1 <= minTurns <= maxTurns at " + e.path());
            return t;
        }
        if (type == "infatuate") return InfatuateEffect{percent(e, "chance", 100)};
        if (type == "switchOut") return SwitchOutEffect{};
        if (type == "transform") return TransformEffect{};
        if (type == "copyMove") {
            const int pp = static_cast<int>(e.getIntOr("pp", 5));
            if (pp < 1) throw DataError("copyMove pp must be at least 1 at " + e.path());
            return CopyMoveEffect{pp};
        }
        if (type == "setTerrain") return SetTerrainEffect{e.getString("terrain")};
        if (type == "callMove") {
            const std::string source = e.contains("source") ? e.getString("source") : std::string("target");
            if (source != "target" && source != "anyone")
                throw DataError("callMove source must be target or anyone at " + e.path());
            return CallMoveEffect{source == "target"};
        }
        if (type == "screen") {
            const std::string category = e.getString("category");
            if (category != "physical" && category != "special")
                throw DataError("screen category must be physical or special at " + e.path());
            ScreenEffect s{category == "physical" ? MoveCategory::Physical : MoveCategory::Special,
                           static_cast<int>(e.getIntOr("turns", 5)), e.contains("multiplier") ? e.getDouble("multiplier") : 0.5};
            if (s.turns < 1) throw DataError("screen turns must be positive at " + e.path());
            if (s.multiplier <= 0 || s.multiplier >= 1) throw DataError("screen multiplier must be between 0 and 1 (excluded) at " + e.path());
            return s;
        }
        if (type == "protect") return ProtectEffect{};
        if (type == "inflictConfusion") return InflictConfusionEffect{percent(e, "chance", 100), parseTarget(e)};
        throw DataError("unknown effect type '" + type + "' at " + e.path());
    }

    void loadMoves() {
        for (const auto& file : jsonFilesIn("moves")) {
            withFile(file, [&](const core::IJsonNode& r) {
                MoveData m;
                m.id = r.getString("id");
                if (moveIndex_.contains(m.id)) throw DataError("duplicate move '" + m.id + "'");
                m.type = typeIndex(*r.at("type"));
                const std::string category = r.getString("category");
                if (category == "physical") m.category = MoveCategory::Physical;
                else if (category == "special") m.category = MoveCategory::Special;
                else if (category == "status") m.category = MoveCategory::Status;
                else throw DataError("unknown move category '" + category + "'");
                m.power = static_cast<int>(r.getInt("power"));
                m.accuracy = static_cast<int>(r.getInt("accuracy"));
                m.pp = static_cast<int>(r.getInt("pp"));
                m.priority = static_cast<int>(r.getIntOr("priority", 0));
                m.typeless = r.getBoolOr("typeless", false);
                m.hm = r.getBoolOr("hm", false);
                if (r.contains("target")) {
                    const std::string target = r.getString("target");
                    if (target == "selected") m.target = MoveTarget::Selected;
                    else if (target == "self") m.target = MoveTarget::Self;
                    else if (target == "allOpponents") m.target = MoveTarget::AllOpponents;
                    else if (target == "allOthers") m.target = MoveTarget::AllOthers;
                    else throw DataError("unknown move target '" + target + "'");
                }
                if (m.power < 0) throw DataError("power must not be negative");
                if (m.accuracy < 0 || m.accuracy > 100)
                    throw DataError("accuracy must be between 0 and 100");
                if (m.pp < 1) throw DataError("pp must be at least 1");
                if (r.contains("effects"))
                    for (const auto& e : r.at("effects")->elements())
                        m.effects.push_back(parseEffect(*e));
                for (const MoveEffect& effect : m.effects)
                    if (std::holds_alternative<SetWeatherEffect>(effect)) {
                        const std::string& weatherId = std::get<SetWeatherEffect>(effect).weatherId;
                        if (!battle_.findWeather(weatherId)) throw DataError("unknown weather '" + weatherId + "'");
                    } else if (std::holds_alternative<SetTerrainEffect>(effect)) {
                        const std::string& terrainId = std::get<SetTerrainEffect>(effect).terrainId;
                        if (!battle_.findTerrain(terrainId)) throw DataError("unknown terrain '" + terrainId + "' in move '" + m.id + "'");
                    } else if (std::holds_alternative<ChargeEffect>(effect)) {
                        const std::string& weatherId = std::get<ChargeEffect>(effect).skipWeather;
                        if (!weatherId.empty() && !battle_.findWeather(weatherId))
                            throw DataError("unknown weather '" + weatherId + "' in move '" + m.id + "'");
                    }
                moveIndex_.emplace(m.id, moves_.size());
                moves_.push_back(std::move(m));
            });
        }
    }

    ItemEffect parseItemEffect(const core::IJsonNode& e) const {
        const std::string type = e.getString("type");
        if (type == "healHp") {
            HealHpEffect h{static_cast<int>(e.getIntOr("amount", 0)), e.getBoolOr("full", false)};
            if (!h.full && h.amount < 1) throw DataError("healHp needs a positive amount or full at " + e.path());
            return h;
        }
        if (type == "cureStatus") {
            if (!e.contains("status")) return CureStatusEffect{std::nullopt};
            const std::string id = e.getString("status");
            auto status = battle_.findStatus(id);
            if (!status || *status == Status::None)
                throw DataError("unknown status '" + id + "' at " + e.path());
            return CureStatusEffect{*status};
        }
        if (type == "revive") {
            const int p = static_cast<int>(e.getInt("percent"));
            if (p < 1 || p > 100) throw DataError("revive percent must be between 1 and 100 at " + e.path());
            return ReviveEffect{p};
        }
        if (type == "restorePp") {
            const int amount = static_cast<int>(e.getInt("amount"));
            if (amount < 1) throw DataError("restorePp amount must be positive at " + e.path());
            return RestorePpEffect{amount, e.getBoolOr("allMoves", false)};
        }
        if (type == "addEv") {
            const std::string id = e.getString("stat");
            const auto stat = statFromId(id);
            if (!stat) throw DataError("unknown stat '" + id + "' at " + e.path());
            const int amount = static_cast<int>(e.getInt("amount"));
            const int limit = static_cast<int>(e.getIntOr("limit", game_.maxEvPerStat));
            if (amount < 1) throw DataError("addEv amount must be positive at " + e.path());
            if (limit < 1 || limit > game_.maxEvPerStat)
                throw DataError("addEv limit must be between 1 and maxEvPerStat at " + e.path());
            return AddEvEffect{*stat, amount, limit};
        }
        if (type == "raisePp") {
            const int maxUps = static_cast<int>(e.getIntOr("maxUps", 3));
            const int percent = static_cast<int>(e.getIntOr("percent", 20));
            if (maxUps < 1) throw DataError("raisePp maxUps must be positive at " + e.path());
            if (percent < 1 || percent > 100) throw DataError("raisePp percent must be between 1 and 100 at " + e.path());
            return RaisePpEffect{maxUps, percent};
        }
        if (type == "gainLevels") {
            const int levels = static_cast<int>(e.getInt("levels"));
            if (levels < 1) throw DataError("gainLevels needs at least 1 level at " + e.path());
            return GainLevelsEffect{levels};
        }
        if (type == "catch") {
            const double m = e.getDouble("multiplier");
            if (m <= 0) throw DataError("catch multiplier must be positive at " + e.path());
            return CatchEffect{m, e.getBoolOr("guaranteed", false)};
        }
        if (type == "teachMove") {
            std::string id = e.getString("move");
            if (!findMove(id)) throw DataError("teachMove references unknown move '" + id + "'");
            return TeachMoveEffect{std::move(id)};
        }
        if (type == "evolve") return EvolveEffect{};
        throw DataError("unknown item effect type '" + type + "' at " + e.path());
    }

    HeldItemData parseHeld(const core::IJsonNode& node, const ItemData& item) const {
        HeldItemData held;
        if (node.contains("trigger")) {
            const std::string trigger = node.getString("trigger");
            if (trigger == "hpBelow") {
                held.trigger = HeldTrigger::HpBelow;
                held.hpBelowPercent = static_cast<int>(node.getInt("percent"));
                if (held.hpBelowPercent < 1 || held.hpBelowPercent > 100)
                    throw DataError("held percent must be between 1 and 100 at " + node.path());
            } else if (trigger == "status") {
                held.trigger = HeldTrigger::Status;
            } else if (trigger == "endOfTurn") {
                held.trigger = HeldTrigger::EndOfTurn;
                held.healPercentMaxHp = static_cast<int>(node.getInt("healPercent"));
                if (held.healPercentMaxHp < 1 || held.healPercentMaxHp > 100)
                    throw DataError("held healPercent must be between 1 and 100 at " + node.path());
            } else {
                throw DataError("unknown held trigger '" + trigger + "' at " + node.path());
            }
            held.consume = node.getBoolOr("consume", false);
        }
        if (node.contains("stageBoost")) {
            const auto boost = node.at("stageBoost");
            const std::string id = boost->getString("stat");
            const auto stat = stageStatFromId(id);
            if (!stat) throw DataError("unknown stat '" + id + "' at " + node.path());
            held.stageBoostStat = stat;
            held.stageBoostStages = static_cast<int>(boost->getInt("stages"));
            if (held.stageBoostStages == 0) throw DataError("held stageBoost stages must not be zero at " + node.path());
            if (held.trigger != HeldTrigger::HpBelow)
                throw DataError("held stageBoost needs the hpBelow trigger at " + node.path());
        }
        if ((held.trigger == HeldTrigger::HpBelow || held.trigger == HeldTrigger::Status) && item.effects.empty() &&
            !held.stageBoostStat)
            throw DataError("a held trigger needs item effects at " + node.path());
        if (node.contains("categoryBoost")) {
            const auto boost = node.at("categoryBoost");
            held.boostCategory = boost->getString("category");
            if (held.boostCategory != "physical" && held.boostCategory != "special")
                throw DataError("held categoryBoost category must be physical or special at " + node.path());
            held.categoryMultiplier = boost->getDouble("multiplier");
            if (held.categoryMultiplier <= 0)
                throw DataError("held categoryBoost multiplier must be positive at " + node.path());
        }
        if (node.contains("damageMultiplier")) {
            held.damageMultiplier = node.getDouble("damageMultiplier");
            if (held.damageMultiplier <= 0) throw DataError("held damageMultiplier must be positive at " + node.path());
        }
        held.recoilPercent = static_cast<int>(node.getIntOr("recoilPercent", 0));
        held.contactDamagePercent = static_cast<int>(node.getIntOr("contactDamagePercent", 0));
        if (held.recoilPercent < 0 || held.recoilPercent > 100 || held.contactDamagePercent < 0 ||
            held.contactDamagePercent > 100)
            throw DataError("held recoilPercent and contactDamagePercent must be between 0 and 100 at " + node.path());
        held.surviveAtFull = node.getBoolOr("surviveAtFull", false);
        if (node.contains("boost")) {
            const auto boost = node.at("boost");
            held.boostType = typeIndex(*boost->at("type"));
            held.boostMultiplier = boost->getDouble("multiplier");
            if (held.boostMultiplier <= 0) throw DataError("held boost multiplier must be positive at " + node.path());
        }
        if (node.contains("shareExperience")) {
            held.shareExperiencePercent = static_cast<int>(node.getInt("shareExperience"));
            if (held.shareExperiencePercent < 1 || held.shareExperiencePercent > 100)
                throw DataError("held shareExperience must be between 1 and 100 at " + node.path());
        }
        if (!held.trigger && !held.boostType && held.shareExperiencePercent == 0 && held.boostCategory.empty() &&
            held.damageMultiplier == 1.0 && held.recoilPercent == 0 && held.contactDamagePercent == 0 &&
            !held.surviveAtFull)
            throw DataError("held needs a trigger, a boost, shareExperience or a battle modifier at " + node.path());
        return held;
    }

    void loadItems() {
        for (const auto& file : jsonFilesIn("items")) {
            withFile(file, [&](const core::IJsonNode& r) {
                ItemData item;
                item.id = r.getString("id");
                if (itemIndex_.contains(item.id)) throw DataError("duplicate item '" + item.id + "'");
                const std::string category = r.getString("category");
                auto parsed = itemCategoryFromId(category);
                if (!parsed) throw DataError("unknown item category '" + category + "'");
                item.category = *parsed;
                item.price = static_cast<int>(r.getInt("price"));
                if (item.price < 0) throw DataError("price must not be negative");
                item.maxStack = static_cast<int>(r.getIntOr("maxStack", game_.maxItemStack));
                if (item.maxStack < 1 || item.maxStack > game_.maxItemStack)
                    throw DataError("maxStack must be between 1 and " + std::to_string(game_.maxItemStack));
                if (r.contains("effects"))
                    for (const auto& e : r.at("effects")->elements())
                        item.effects.push_back(parseItemEffect(*e));
                for (const ItemEffect& effect : item.effects)
                    if (std::holds_alternative<TeachMoveEffect>(effect)) {
                        const std::string& moveId = std::get<TeachMoveEffect>(effect).moveId;
                        const bool hmMove = findMove(moveId)->get().hm;
                        if (item.category == ItemCategory::HiddenMachine && !hmMove)
                            throw DataError("hidden machine '" + item.id + "' must teach an HM move");
                        if (item.category == ItemCategory::Machine && hmMove)
                            throw DataError("machine '" + item.id + "' cannot teach the HM move '" + moveId + "'");
                    }
                if (r.contains("held")) item.held = parseHeld(*r.at("held"), item);
                if (r.contains("rod")) {
                    const auto rod = r.at("rod");
                    RodData data;
                    data.encounterKind = rod->getString("encounter");
                    data.biteChance = static_cast<int>(rod->getIntOr("biteChance", 100));
                    if (data.encounterKind.empty()) throw DataError("a rod needs an encounter kind at " + rod->path());
                    if (data.biteChance < 1 || data.biteChance > 100)
                        throw DataError("rod biteChance must be between 1 and 100 at " + rod->path());
                    item.rod = std::move(data);
                }
                if (r.contains("repel")) {
                    const auto repel = r.at("repel");
                    RepelData data;
                    data.steps = static_cast<int>(repel->getInt("steps"));
                    if (data.steps < 1) throw DataError("repel steps must be at least 1 at " + repel->path());
                    item.repel = data;
                }
                itemIndex_.emplace(item.id, items_.size());
                items_.push_back(std::move(item));
            });
        }
    }

    AbilityEffect parseAbilityEffect(const core::IJsonNode& e) const {
        const std::string type = e.getString("type");
        if (type == "typeImmunity") return TypeImmunityAbility{typeIndex(*e.at("moveType"))};
        if (type == "lowHpBoost") {
            LowHpBoostAbility a{typeIndex(*e.at("moveType")), static_cast<int>(e.getInt("hpBelowPercent")),
                                e.getDouble("multiplier")};
            if (a.hpBelowPercent < 1 || a.hpBelowPercent > 100)
                throw DataError("hpBelowPercent must be between 1 and 100 at " + e.path());
            if (a.multiplier <= 0) throw DataError("multiplier must be positive at " + e.path());
            return a;
        }
        if (type == "contactStatus") {
            const std::string id = e.getString("status");
            const auto status = battle_.findStatus(id);
            if (!status || *status == Status::None) throw DataError("unknown status '" + id + "' at " + e.path());
            return ContactStatusAbility{*status, percent(e, "chance", 100)};
        }
        if (type == "statusImmunity") {
            StatusImmunityAbility a;
            for (const auto& s : e.at("statuses")->elements()) {
                const auto status = battle_.findStatus(s->asString());
                if (!status || *status == Status::None)
                    throw DataError("unknown status '" + s->asString() + "' at " + e.path());
                a.statuses.push_back(*status);
            }
            if (a.statuses.empty()) throw DataError("statusImmunity needs statuses at " + e.path());
            return a;
        }
        if (type == "entryStatStage") {
            const std::string id = e.getString("stat");
            const auto stat = stageStatFromId(id);
            if (!stat) throw DataError("unknown stat '" + id + "' at " + e.path());
            const int stages = static_cast<int>(e.getInt("stages"));
            if (stages == 0) throw DataError("entryStatStage needs a non-zero stages at " + e.path());
            return EntryStatStageAbility{*stat, stages};
        }
        if (type == "reflectStatus") return ReflectStatusAbility{};
        if (type == "encounterRate") {
            const int rate = static_cast<int>(e.getInt("percent"));
            if (rate < 0 || rate > 1000) throw DataError("encounterRate percent must be between 0 and 1000 at " + e.path());
            return EncounterRateAbility{rate};
        }
        throw DataError("unknown ability effect type '" + type + "' at " + e.path());
    }

    void loadAbilities() {
        for (const auto& file : jsonFilesIn("abilities")) {
            withFile(file, [&](const core::IJsonNode& r) {
                AbilityData a;
                a.id = r.getString("id");
                if (abilityIndex_.contains(a.id)) throw DataError("duplicate ability '" + a.id + "'");
                if (r.contains("effects"))
                    for (const auto& e : r.at("effects")->elements()) a.effects.push_back(parseAbilityEffect(*e));
                abilityIndex_.emplace(a.id, abilities_.size());
                abilities_.push_back(std::move(a));
            });
        }
    }

    SpeciesEncounter parseEncounter(const core::IJsonNode& node) const {
        SpeciesEncounter e;
        e.mapId = node.getString("map");
        e.kind = node.getString("kind");
        if (e.mapId.empty() || e.kind.empty()) throw DataError("encounter map and kind must not be empty");
        e.minLevel = static_cast<int>(node.getInt("minLevel"));
        e.maxLevel = static_cast<int>(node.getInt("maxLevel"));
        e.weight = static_cast<int>(node.getInt("weight"));
        const int maxLevel = game_.maxLevel;
        if (e.minLevel < 1 || e.maxLevel < e.minLevel || e.maxLevel > maxLevel)
            throw DataError("encounter levels must satisfy 1 <= minLevel <= maxLevel <= " + std::to_string(maxLevel) +
                            " at " + node.path());
        if (e.weight < 1) throw DataError("encounter weight must be at least 1 at " + node.path());
        if (node.contains("timeOfDay") && !node.at("timeOfDay")->isNull()) {
            const auto times = node.at("timeOfDay");
            if (times->isArray()) {
                for (const auto& t : times->elements()) e.periods.push_back(t->asString());
                if (e.periods.empty())
                    throw DataError("an empty timeOfDay list at " + times->path() + " (use null for always)");
            } else {
                e.periods.push_back(times->asString());
            }
        }
        return e;
    }

    bool machineTeaches(const std::string& moveId) const {
        return std::any_of(items_.begin(), items_.end(), [&](const ItemData& item) {
            if (item.category != ItemCategory::Machine && item.category != ItemCategory::HiddenMachine) return false;
            return std::any_of(item.effects.begin(), item.effects.end(), [&](const ItemEffect& effect) {
                const auto* teach = std::get_if<TeachMoveEffect>(&effect);
                return teach && teach->moveId == moveId;
            });
        });
    }

    void loadSpecies() {
        for (const auto& file : jsonFilesIn("species")) {
            withFile(file, [&](const core::IJsonNode& r) {
                SpeciesData d;
                d.id = r.getString("id");
                if (speciesIndex_.contains(d.id)) throw DataError("duplicate species '" + d.id + "'");
                d.dexNumber = static_cast<int>(r.getInt("dex"));
                for (const auto& a : r.at("abilities")->elements()) d.abilities.push_back(a->asString());
                if (r.contains("hiddenAbilities"))
                    for (const auto& a : r.at("hiddenAbilities")->elements()) d.hiddenAbilities.push_back(a->asString());
                if (d.abilities.empty()) throw DataError("a species needs at least one ability");
                auto checkAbilities = [&](const std::vector<std::string>& list) {
                    for (const auto& id : list)
                        if (!findAbility(id)) throw DataError("unknown ability '" + id + "' in species '" + d.id + "'");
                };
                checkAbilities(d.abilities);
                checkAbilities(d.hiddenAbilities);
                if (r.getBoolOr("genderless", false)) {
                    d.malePercent = std::nullopt;
                } else if (r.contains("malePercent")) {
                    d.malePercent = r.getDouble("malePercent");
                    if (*d.malePercent < 0.0 || *d.malePercent > 100.0)
                        throw DataError("malePercent must be between 0 and 100");
                }
                d.formOf = r.getStringOr("formOf", "");
                if (d.formOf.empty() && findSpeciesByDex(d.dexNumber))
                    throw DataError("duplicate dex number " + std::to_string(d.dexNumber));

                for (const auto& t : r.at("types")->elements()) d.types.push_back(typeIndex(*t));
                if (d.types.empty() || d.types.size() > 2)
                    throw DataError("a species needs one or two types");

                const auto bs = r.at("baseStats");
                for (std::size_t i = 0; i < kStatCount; ++i)
                    d.baseStats[i] = static_cast<int>(bs->getInt(statId(static_cast<Stat>(i))));
                d.evYield.fill(0);
                if (r.contains("evYield"))
                    for (const auto& [name, v] : r.at("evYield")->members()) {
                        auto stat = statFromId(name);
                        if (!stat) throw DataError("unknown stat '" + name + "' in evYield");
                        d.evYield[index(*stat)] = static_cast<int>(v->asInt());
                    }

                d.growthRateId = r.getString("growthRate");
                if (!findGrowthRate(d.growthRateId))
                    throw DataError("unknown growth rate '" + d.growthRateId + "'");
                d.baseExperience = static_cast<int>(r.getInt("baseExperience"));
                d.catchRate = static_cast<int>(r.getInt("catchRate"));
                if (d.catchRate < 1 || d.catchRate > 255)
                    throw DataError("catchRate must be between 1 and 255");

                for (const auto& l : r.at("learnset")->elements()) {
                    LearnsetEntry entry{static_cast<int>(l->getInt("level")), l->getString("move")};
                    if (!findMove(entry.moveId))
                        throw DataError("learnset references unknown move '" + entry.moveId + "'");
                    if (entry.level < 1 || entry.level > findGrowthRate(d.growthRateId)->get().maxLevel())
                        throw DataError("learnset level out of range");
                    d.learnset.push_back(std::move(entry));
                }
                std::stable_sort(d.learnset.begin(), d.learnset.end(),
                                 [](const LearnsetEntry& a, const LearnsetEntry& b) { return a.level < b.level; });

                if (r.contains("machines"))
                    for (const auto& node : r.at("machines")->elements()) {
                        const std::string moveId = node->asString();
                        if (!findMove(moveId)) throw DataError("machines references unknown move '" + moveId + "' at " + node->path());
                        if (!machineTeaches(moveId))
                            throw DataError("machines lists '" + moveId + "' but no TM or HM teaches it at " + node->path());
                        if (std::find(d.machineMoves.begin(), d.machineMoves.end(), moveId) != d.machineMoves.end())
                            throw DataError("duplicate machine move '" + moveId + "' at " + node->path());
                        d.machineMoves.push_back(moveId);
                    }

                if (r.contains("heightDm")) d.heightDm = static_cast<int>(r.getInt("heightDm"));
                if (r.contains("weightHg")) d.weightHg = static_cast<int>(r.getInt("weightHg"));
                if (d.heightDm < 0 || d.weightHg < 0) throw DataError("height and weight cannot be negative at " + r.path());
                if (r.contains("eggGroups"))
                    for (const auto& node : r.at("eggGroups")->elements()) {
                        const std::string group = node->asString();
                        if (group.empty() || std::find(d.eggGroups.begin(), d.eggGroups.end(), group) != d.eggGroups.end())
                            throw DataError("empty or duplicate egg group at " + node->path());
                        d.eggGroups.push_back(group);
                    }
                if (r.contains("hatchSteps")) {
                    d.hatchSteps = static_cast<int>(r.getInt("hatchSteps"));
                    if (d.hatchSteps < 1) throw DataError("hatchSteps must be positive at " + r.at("hatchSteps")->path());
                }

                if (r.contains("evolutions"))
                    for (const auto& e : r.at("evolutions")->elements()) {
                        Evolution ev;
                        ev.targetSpeciesId = e->getString("to");
                        if (e->contains("item")) {
                            ev.trigger = EvolutionTrigger::Item;
                            ev.itemId = e->getString("item");
                        } else if (e->contains("friendship")) {
                            ev.trigger = EvolutionTrigger::Friendship;
                            ev.friendship = static_cast<int>(e->getInt("friendship"));
                            if (ev.friendship < 1 || ev.friendship > 255)
                                throw DataError("friendship must be between 1 and 255 at " + e->path());
                            if (e->contains("period")) ev.periodId = e->getString("period");
                        } else if (e->contains("trade")) {
                            if (!e->getBool("trade")) throw DataError("trade must be true at " + e->path());
                            ev.trigger = EvolutionTrigger::Trade;
                            if (e->contains("heldItem")) ev.heldItemId = e->getString("heldItem");
                        } else {
                            ev.trigger = EvolutionTrigger::Level;
                            ev.level = static_cast<int>(e->getInt("level"));
                        }
                        d.evolutions.push_back(std::move(ev));
                    }

                if (r.contains("battleForms"))
                    for (const auto& e : r.at("battleForms")->elements()) {
                        BattleForm form;
                        form.speciesId = e->getString("species");
                        const std::string trigger = e->getString("trigger");
                        if (trigger == "weather") {
                            form.trigger = FormTrigger::Weather;
                            form.weatherId = e->getString("weather");
                        } else if (trigger == "heldItem") {
                            form.trigger = FormTrigger::HeldItem;
                            form.itemId = e->getString("item");
                        } else if (trigger == "hpBelow") {
                            form.trigger = FormTrigger::HpBelow;
                            form.hpBelowPercent = static_cast<int>(e->getInt("percent"));
                            if (form.hpBelowPercent < 1 || form.hpBelowPercent > 100)
                                throw DataError("form percent must be between 1 and 100 at " + e->path());
                        } else {
                            throw DataError("unknown form trigger '" + trigger + "' at " + e->path());
                        }
                        d.battleForms.push_back(std::move(form));
                    }

                if (r.contains("encounters"))
                    for (const auto& node : r.at("encounters")->elements()) d.encounters.push_back(parseEncounter(*node));

                speciesIndex_.emplace(d.id, species_.size());
                species_.push_back(std::move(d));
            });
        }
        std::sort(species_.begin(), species_.end(),
                  [](const SpeciesData& a, const SpeciesData& b) {
                      if (a.dexNumber != b.dexNumber) return a.dexNumber < b.dexNumber;
                      if (a.formOf.empty() != b.formOf.empty()) return a.formOf.empty();
                      return a.id < b.id;
                  });
        speciesIndex_.clear();
        for (std::size_t i = 0; i < species_.size(); ++i) speciesIndex_.emplace(species_[i].id, i);

        for (const auto& d : species_)
            for (const auto& ev : d.evolutions)
                if (!findSpecies(ev.targetSpeciesId))
                    throw DataError("species '" + d.id + "' evolves into unknown species '" +
                                    ev.targetSpeciesId + "'");
                else if (ev.trigger == EvolutionTrigger::Item && !findItem(ev.itemId))
                    throw DataError("species '" + d.id + "' evolves with unknown item '" + ev.itemId + "'");
                else if (ev.trigger == EvolutionTrigger::Trade && !ev.heldItemId.empty() && !findItem(ev.heldItemId))
                    throw DataError("species '" + d.id + "' evolves by trade with unknown item '" + ev.heldItemId + "'");
    }

    PokemonSpec parsePokemonSpec(const core::IJsonNode& node) const {
        PokemonSpec spec;
        spec.speciesId = node.getString("species");
        const auto species = findSpecies(spec.speciesId);
        if (!species) throw DataError("unknown species '" + spec.speciesId + "' at " + node.path());
        spec.level = static_cast<int>(node.getInt("level"));
        if (spec.level < 1 || spec.level > game_.maxLevel)
            throw DataError("level out of range at " + node.path());
        if (node.contains("nature")) {
            spec.natureId = node.getString("nature");
            if (!findNature(*spec.natureId))
                throw DataError("unknown nature '" + *spec.natureId + "' at " + node.path());
        }
        if (node.contains("ivs")) {
            StatArray<int> ivs{};
            for (std::size_t i = 0; i < kStatCount; ++i) {
                ivs[i] = static_cast<int>(node.at("ivs")->getInt(statId(static_cast<Stat>(i))));
                if (ivs[i] < 0 || ivs[i] > game_.maxIv)
                    throw DataError("IV out of range at " + node.path());
            }
            spec.ivs = ivs;
        }
        if (node.contains("nickname")) spec.nickname = node.getString("nickname");
        if (node.contains("moves")) {
            std::vector<std::string> moves;
            for (const auto& m : node.at("moves")->elements()) {
                moves.push_back(m->asString());
                if (!findMove(moves.back()))
                    throw DataError("unknown move '" + moves.back() + "' at " + node.path());
            }
            if (static_cast<int>(moves.size()) > game_.maxMoves)
                throw DataError("too many moves at " + node.path());
            spec.moves = std::move(moves);
        }
        if (node.contains("gender")) {
            const std::string id = node.getString("gender");
            spec.gender = genderFromId(id);
            if (!spec.gender) throw DataError("unknown gender '" + id + "' at " + node.path());
            if (!speciesAllowsGender(species->get(), *spec.gender))
                throw DataError("the species '" + spec.speciesId + "' cannot be " + id + " at " + node.path());
        }
        if (node.contains("ability")) {
            spec.abilityId = node.getString("ability");
            const auto& s = species->get();
            const auto has = [&](const std::vector<std::string>& list) {
                return std::find(list.begin(), list.end(), *spec.abilityId) != list.end();
            };
            if (!has(s.abilities) && !has(s.hiddenAbilities))
                throw DataError("the species '" + spec.speciesId + "' cannot have the ability '" + *spec.abilityId +
                                "' at " + node.path());
        }
        if (node.contains("heldItem")) {
            spec.heldItemId = node.getString("heldItem");
            if (!findItem(*spec.heldItemId))
                throw DataError("unknown held item '" + *spec.heldItemId + "' at " + node.path());
        }
        return spec;
    }

    void loadWorldConfig() {
        withFile(kWorldFile, [&](const core::IJsonNode& r) {
            world_.buildingKinds.clear();
            for (const auto& k : r.at("buildingKinds")->elements()) {
                std::string kind = k->asString();
                if (kind.empty()) throw DataError("building kind must not be empty");
                if (std::ranges::find(world_.buildingKinds, kind) != world_.buildingKinds.end())
                    throw DataError("duplicate building kind '" + kind + "'");
                world_.buildingKinds.push_back(std::move(kind));
            }
            if (world_.buildingKinds.empty()) throw DataError("no building kinds defined");

            world_.tiles.clear();
            for (const auto& node : r.at("tiles")->elements()) {
                TileData tile;
                tile.id = node->getString("id");
                if (tile.id.empty()) throw DataError("tile id must not be empty");
                if (world_.findTile(tile.id)) throw DataError("duplicate tile '" + tile.id + "'");
                const std::string symbol = node->getString("symbol");
                if (symbol.size() != 1 || symbol[0] == ' ')
                    throw DataError("tile '" + tile.id + "' needs a one character symbol");
                tile.symbol = symbol[0];
                for (const auto& other : world_.tiles)
                    if (other.symbol == tile.symbol)
                        throw DataError("tiles '" + other.id + "' and '" + tile.id + "' share the symbol '" + symbol + "'");
                const std::string kindId = node->getString("kind");
                const auto kind = tileKindFromId(kindId);
                if (!kind) throw DataError("unknown tile kind '" + kindId + "' in tile '" + tile.id + "'");
                tile.kind = *kind;
                tile.encounter = node->getStringOr("encounter", "");
                if (!tile.encounter.empty()) {
                    tile.encounterChance = static_cast<int>(node->getIntOr("encounterChance", 10));
                    if (tile.encounterChance < 1 || tile.encounterChance > 100)
                        throw DataError("encounterChance must be between 1 and 100 in tile '" + tile.id + "'");
                } else if (node->contains("encounterChance")) {
                    throw DataError("encounterChance needs an encounter kind in tile '" + tile.id + "'");
                }
                if (node->contains("requiresMove")) {
                    if (tile.kind != TileKind::Water && tile.kind != TileKind::Air)
                        throw DataError("requiresMove only applies to water and air tiles ('" + tile.id + "')");
                    tile.requiresMove = node->getString("requiresMove");
                    if (!findMove(tile.requiresMove))
                        throw DataError("unknown move '" + tile.requiresMove + "' in tile '" + tile.id + "'");
                }
                if (tile.kind == TileKind::Breakable) {
                    tile.breakWith = node->getString("breakWith");
                    tile.becomes = node->getString("becomes");
                    if (!findMove(tile.breakWith))
                        throw DataError("unknown move '" + tile.breakWith + "' in tile '" + tile.id + "'");
                } else if (node->contains("breakWith") || node->contains("becomes")) {
                    throw DataError("breakWith and becomes only apply to breakable tiles ('" + tile.id + "')");
                }
                world_.tiles.push_back(std::move(tile));
            }
            if (world_.tiles.empty()) throw DataError("no tiles defined");
            for (const auto& tile : world_.tiles) {
                if (tile.kind != TileKind::Breakable) continue;
                const auto result = world_.findTile(tile.becomes);
                if (!result || result->get().kind != TileKind::Walkable)
                    throw DataError("tile '" + tile.id + "' must become a walkable tile, not '" + tile.becomes + "'");
            }

            world_.encounterGroups.clear();
            if (r.contains("encounterGroups"))
                for (const auto& [kind, options] : r.at("encounterGroups")->members()) {
                    const bool used = std::ranges::any_of(
                        world_.tiles, [&](const TileData& tile) { return tile.encounter == kind; });
                    if (!used) throw DataError("encounterGroups names '" + kind + "', which no tile uses");
                    std::vector<EncounterGroupOption> parsed;
                    for (const auto& node : options->elements()) {
                        EncounterGroupOption option;
                        option.size = static_cast<int>(node->getInt("size"));
                        option.weight = static_cast<int>(node->getInt("weight"));
                        if (option.size < 1 || option.size > game_.maxPartySize)
                            throw DataError("an encounter group size must be between 1 and " +
                                            std::to_string(game_.maxPartySize) + " at " + node->path());
                        if (option.weight < 1) throw DataError("an encounter group weight must be at least 1 at " + node->path());
                        parsed.push_back(option);
                    }
                    if (parsed.empty()) throw DataError("encounterGroups '" + kind + "' has no options");
                    world_.encounterGroups.emplace(kind, std::move(parsed));
                }

            world_.timeOfDay.clear();
            std::array<bool, 24> covered{};
            for (const auto& node : r.at("timeOfDay")->elements()) {
                TimePeriod period;
                period.id = node->getString("id");
                if (period.id.empty()) throw DataError("time of day period id must not be empty");
                if (world_.findPeriod(period.id)) throw DataError("duplicate time of day period '" + period.id + "'");
                period.from = static_cast<int>(node->getInt("from"));
                period.to = static_cast<int>(node->getInt("to"));
                if (period.from < 0 || period.from > 23 || period.to < 0 || period.to > 24 || period.from == period.to)
                    throw DataError("invalid hours in time of day period '" + period.id + "' (from 0 to 23, to 0 to 24)");
                for (int hour = 0; hour < 24; ++hour) {
                    if (!period.contains(hour)) continue;
                    if (covered[static_cast<std::size_t>(hour)])
                        throw DataError("hour " + std::to_string(hour) + " belongs to two time of day periods");
                    covered[static_cast<std::size_t>(hour)] = true;
                }
                world_.timeOfDay.push_back(std::move(period));
            }
            for (int hour = 0; hour < 24; ++hour)
                if (!covered[static_cast<std::size_t>(hour)])
                    throw DataError("hour " + std::to_string(hour) + " belongs to no time of day period");

            world_.sellPercent = static_cast<int>(r.getInt("sellPercent"));
            if (world_.sellPercent < 0 || world_.sellPercent > 100)
                throw DataError("sellPercent must be between 0 and 100");
            world_.flags.clear();
            for (const auto& f : r.at("flags")->elements()) {
                std::string flag = f->asString();
                if (flag.empty() || flag[0] == '!' || flag.find(':') != std::string::npos)
                    throw DataError("invalid flag name '" + flag + "'");
                if (std::ranges::find(world_.flags, flag) != world_.flags.end())
                    throw DataError("duplicate flag '" + flag + "'");
                world_.flags.push_back(std::move(flag));
            }

            world_.defeat = DefeatRule{};
            if (r.contains("defeat")) {
                const auto d = r.at("defeat");
                world_.defeat.moneyLossPercent = static_cast<int>(d->getInt("moneyLossPercent"));
                world_.defeat.moneyLossMax = static_cast<int>(d->getInt("moneyLossMax"));
                if (world_.defeat.moneyLossPercent < 0 || world_.defeat.moneyLossPercent > 100)
                    throw DataError("defeat moneyLossPercent must be between 0 and 100");
                if (world_.defeat.moneyLossMax < 0) throw DataError("defeat moneyLossMax must not be negative");
                const std::string target = d->getString("returnTo");
                const auto parsed = defeatReturnFromId(target);
                if (!parsed) throw DataError("unknown defeat returnTo '" + target + "' at " + d->at("returnTo")->path());
                world_.defeat.returnTo = *parsed;
                if (d->contains("building")) world_.defeat.buildingId = d->getString("building");
                if (*parsed == DefeatReturn::Building && world_.defeat.buildingId.empty())
                    throw DataError("defeat returnTo 'building' needs a building at " + d->path());
            }
            world_.clock = ClockConfig{};
            if (r.contains("clock")) {
                const auto c = r.at("clock");
                world_.clock.startHour = static_cast<int>(c->getInt("startHour"));
                world_.clock.gameSecondsPerSecond = static_cast<int>(c->getInt("gameSecondsPerSecond"));
                if (world_.clock.startHour < 0 || world_.clock.startHour > 23)
                    throw DataError("clock startHour must be between 0 and 23");
                if (world_.clock.gameSecondsPerSecond < 1 || world_.clock.gameSecondsPerSecond > 86400)
                    throw DataError("clock gameSecondsPerSecond must be between 1 and 86400");
            }

            world_.flyPoints.clear();
            if (r.contains("flyPoints"))
                for (const auto& node : r.at("flyPoints")->elements()) {
                    FlyPoint point;
                    point.mapId = node->getString("map");
                    point.position = {static_cast<int>(node->getInt("x")), static_cast<int>(node->getInt("y"))};
                    if (world_.findFlyPoint(point.mapId))
                        throw DataError("duplicate fly point for map '" + point.mapId + "' at " + node->path());
                    world_.flyPoints.push_back(std::move(point));
                }

            world_.startMap = r.getString("startMap");
            world_.startPosition = {static_cast<int>(r.getInt("startX")), static_cast<int>(r.getInt("startY"))};
        });
    }

    void loadShops() {
        for (const auto& file : jsonFilesIn("shops")) {
            withFile(file, [&](const core::IJsonNode& r) {
                ShopData shop;
                shop.id = r.getString("id");
                if (shop.id.empty()) throw DataError("shop id must not be empty");
                if (shopIndex_.contains(shop.id)) throw DataError("duplicate shop '" + shop.id + "'");
                shop.nameKey = r.getString("nameKey");
                if (shop.nameKey.empty()) throw DataError("shop nameKey must not be empty");
                for (const auto& node : r.at("stock")->elements()) {
                    ShopEntry entry;
                    entry.itemId = node->getString("item");
                    const auto item = findItem(entry.itemId);
                    if (!item) throw DataError("unknown item '" + entry.itemId + "' in shop '" + shop.id + "'");
                    if (item->get().category == ItemCategory::HiddenMachine)
                        throw DataError("hidden machine '" + entry.itemId + "' cannot be sold in shop '" + shop.id + "'");
                    entry.price = static_cast<int>(node->getIntOr("price", item->get().price));
                    if (entry.price < 1)
                        throw DataError("item '" + entry.itemId + "' in shop '" + shop.id + "' needs a price of at least 1");
                    for (const auto& other : shop.stock)
                        if (other.itemId == entry.itemId)
                            throw DataError("item '" + entry.itemId + "' is listed twice in shop '" + shop.id + "'");
                    shop.stock.push_back(std::move(entry));
                }
                if (shop.stock.empty()) throw DataError("shop '" + shop.id + "' has no stock");
                shopIndex_.emplace(shop.id, shops_.size());
                shops_.push_back(std::move(shop));
            });
        }
    }

    void loadNewGameConfig() {
        withFile(kNewGameFile, [&](const core::IJsonNode& r) {
            newGame_ = NewGameConfig{};
            if (r.contains("party"))
                for (const auto& p : r.at("party")->elements()) newGame_.party.push_back(parsePokemonSpec(*p));
            if (static_cast<int>(newGame_.party.size()) > game_.maxPartySize)
                throw DataError("the starting party is larger than " + std::to_string(game_.maxPartySize));
            if (r.contains("bag"))
                for (const auto& [itemId, quantity] : r.at("bag")->members()) {
                    const auto item = findItem(itemId);
                    if (!item) throw DataError("unknown item '" + itemId + "' in the starting bag");
                    const int amount = static_cast<int>(quantity->asInt());
                    if (amount < 1 || amount > item->get().maxStack)
                        throw DataError("invalid quantity for item '" + itemId + "' in the starting bag");
                    newGame_.bag.push_back({itemId, amount});
                }
            newGame_.money = static_cast<int>(r.getIntOr("money", 0));
            if (newGame_.money < 0) throw DataError("the starting money must not be negative");
            if (r.contains("flags"))
                for (const auto& f : r.at("flags")->elements()) {
                    if (!isKnownFlag(f->asString()))
                        throw DataError("unknown flag '" + f->asString() + "' at " + f->path());
                    newGame_.flags.push_back(f->asString());
                }
            if (r.contains("map")) {
                Location location;
                location.mapId = r.getString("map");
                const auto map = findMap(location.mapId);
                if (!map) throw DataError("unknown start map '" + location.mapId + "'");
                location.position = readPosition(r, "x", "y");
                if (!map->get().inBounds(location.position)) throw DataError("the start position is out of bounds");
                newGame_.start = std::move(location);
            }
            if (r.contains("facing")) {
                const std::string id = r.getString("facing");
                const auto facing = directionFromId(id);
                if (!facing) throw DataError("unknown facing '" + id + "'");
                newGame_.facing = *facing;
            }
        });
    }

    void loadQuests() {
        for (const auto& file : jsonFilesIn("quests")) {
            withFile(file, [&](const core::IJsonNode& r) {
                QuestData quest;
                quest.id = r.getString("id");
                if (quest.id.empty() || quest.id.find(':') != std::string::npos)
                    throw DataError("a quest id must not be empty or contain ':'");
                if (questIndex_.contains(quest.id)) throw DataError("duplicate quest '" + quest.id + "'");
                quest.nameKey = r.getString("nameKey");
                quest.descriptionKey = "quest.description." + quest.id;
                if (quest.nameKey.empty()) throw DataError("quest '" + quest.id + "' needs a nameKey");
                quest.conditions = readConditions(r, "requires");
                for (const auto& node : r.at("objectives")->elements()) {
                    QuestObjective objective;
                    objective.id = node->getString("id");
                    if (objective.id.empty()) throw DataError("a quest objective needs an id at " + node->path());
                    for (const auto& other : quest.objectives)
                        if (other.id == objective.id)
                            throw DataError("duplicate objective '" + objective.id + "' in quest '" + quest.id + "'");
                    objective.textKey = "quest.objective." + quest.id + "." + objective.id;
                    objective.conditions = readConditions(*node, "requires");
                    if (objective.conditions.empty())
                        throw DataError("objective '" + objective.id + "' needs at least one requirement at " + node->path());
                    quest.objectives.push_back(std::move(objective));
                }
                if (quest.objectives.empty()) throw DataError("quest '" + quest.id + "' has no objectives");
                if (r.contains("rewards")) {
                    const auto rewards = r.at("rewards");
                    quest.rewards.money = static_cast<int>(rewards->getIntOr("money", 0));
                    if (quest.rewards.money < 0) throw DataError("quest money must not be negative at " + rewards->path());
                    if (rewards->contains("items"))
                        for (const auto& node : rewards->at("items")->elements()) {
                            QuestItemReward item;
                            item.itemId = node->getString("item");
                            item.quantity = static_cast<int>(node->getIntOr("quantity", 1));
                            if (!findItem(item.itemId))
                                throw DataError("quest '" + quest.id + "' rewards an unknown item '" + item.itemId + "'");
                            if (item.quantity < 1) throw DataError("quest item quantity must be at least 1 at " + node->path());
                            quest.rewards.items.push_back(std::move(item));
                        }
                    if (rewards->contains("flags"))
                        for (const auto& f : rewards->at("flags")->elements()) {
                            if (!isKnownFlag(f->asString()))
                                throw DataError("unknown flag '" + f->asString() + "' at " + f->path());
                            quest.rewards.flags.push_back(f->asString());
                        }
                }
                questIndex_.emplace(quest.id, quests_.size());
                quests_.push_back(std::move(quest));
            });
        }
    }

    std::vector<std::string> readConditions(const core::IJsonNode& node, std::string_view key) const {
        std::vector<std::string> conditions;
        if (!node.contains(key)) return conditions;
        for (const auto& c : node.at(key)->elements()) {
            std::string text = c->asString();
            const std::string flag = text.starts_with('!') ? text.substr(1) : text;
            if (!isKnownFlag(flag)) throw DataError("unknown flag '" + flag + "' at " + c->path());
            conditions.push_back(std::move(text));
        }
        return conditions;
    }

    void loadBuildings() {
        for (const auto& file : jsonFilesIn("buildings")) {
            withFile(file, [&](const core::IJsonNode& r) {
                BuildingData b;
                b.id = r.getString("id");
                if (b.id.empty()) throw DataError("building id must not be empty");
                if (buildingIndex_.contains(b.id)) throw DataError("duplicate building '" + b.id + "'");
                b.nameKey = r.getString("nameKey");
                if (b.nameKey.empty()) throw DataError("building nameKey must not be empty");
                b.kind = r.getString("kind");
                if (std::ranges::find(world_.buildingKinds, b.kind) == world_.buildingKinds.end())
                    throw DataError("unknown building kind '" + b.kind + "' in building '" + b.id + "'");
                b.width = static_cast<int>(r.getInt("width"));
                b.height = static_cast<int>(r.getInt("height"));
                if (b.width < 1 || b.height < 1) throw DataError("building size must be at least 1x1");
                const auto door = r.at("door");
                b.door = {static_cast<int>(door->getInt("x")), static_cast<int>(door->getInt("y"))};
                if (b.door.x < 0 || b.door.y < 0 || b.door.x >= b.width || b.door.y >= b.height)
                    throw DataError("the door of building '" + b.id + "' is outside its footprint");
                if (r.contains("shop")) {
                    b.shopId = r.getString("shop");
                    if (!findShop(b.shopId))
                        throw DataError("unknown shop '" + b.shopId + "' in building '" + b.id + "'");
                }
                if (r.contains("services"))
                    for (const auto& s : r.at("services")->elements()) {
                        const auto service = buildingServiceFromId(s->asString());
                        if (!service)
                            throw DataError("unknown service '" + s->asString() + "' in building '" + b.id + "'");
                        if (b.hasService(*service))
                            throw DataError("duplicate service '" + s->asString() + "' in building '" + b.id + "'");
                        b.services.push_back(*service);
                    }
                if (r.contains("facade")) {
                    for (const auto& row : r.at("facade")->elements()) b.facade.push_back(row->asString());
                    if (b.facade.size() != static_cast<std::size_t>(b.height))
                        throw DataError("the facade of building '" + b.id + "' must have " + std::to_string(b.height) + " rows");
                    for (const std::string& row : b.facade) {
                        if (row.size() != static_cast<std::size_t>(b.width))
                            throw DataError("every facade row of building '" + b.id + "' must have " + std::to_string(b.width) + " symbols");
                        for (char symbol : row)
                            if (std::ranges::find(world_.tiles, symbol, &TileData::symbol) == world_.tiles.end())
                                throw DataError(std::string("unknown tile symbol '") + symbol + "' in the facade of building '" + b.id + "'");
                    }
                }
                if (r.contains("interior")) {
                    const auto interior = r.at("interior");
                    b.interiorMap = interior->getString("map");
                    if (b.interiorMap.empty()) throw DataError("interior map of building '" + b.id + "' must not be empty");
                    b.interiorEntry = {static_cast<int>(interior->getInt("x")), static_cast<int>(interior->getInt("y"))};
                }
                buildingIndex_.emplace(b.id, buildings_.size());
                buildings_.push_back(std::move(b));
            });
        }
    }

    Position readPosition(const core::IJsonNode& node, std::string_view xKey, std::string_view yKey) const {
        return {static_cast<int>(node.getInt(xKey)), static_cast<int>(node.getInt(yKey))};
    }

    void loadMaps() {
        for (const auto& file : jsonFilesIn("maps")) {
            withFile(file, [&](const core::IJsonNode& r) {
                MapData m;
                m.id = r.getString("id");
                if (m.id.empty()) throw DataError("map id must not be empty");
                if (mapIndex_.contains(m.id)) throw DataError("duplicate map '" + m.id + "'");
                m.nameKey = r.getString("nameKey");
                if (m.nameKey.empty()) throw DataError("map nameKey must not be empty");
                m.width = static_cast<int>(r.getInt("width"));
                m.height = static_cast<int>(r.getInt("height"));
                if (m.width < 1 || m.height < 1) throw DataError("map size must be at least 1x1");

                const auto rows = r.at("rows")->elements();
                if (static_cast<int>(rows.size()) != m.height)
                    throw DataError("map '" + m.id + "' has " + std::to_string(rows.size()) + " rows, expected " +
                                    std::to_string(m.height));
                for (std::size_t y = 0; y < rows.size(); ++y) {
                    const std::string row = rows[y]->asString();
                    if (static_cast<int>(row.size()) != m.width)
                        throw DataError("row " + std::to_string(y) + " of map '" + m.id + "' has " +
                                        std::to_string(row.size()) + " tiles, expected " + std::to_string(m.width));
                    for (std::size_t x = 0; x < row.size(); ++x) {
                        const auto tile = std::ranges::find(world_.tiles, row[x], &TileData::symbol);
                        if (tile == world_.tiles.end())
                            throw DataError(std::string("unknown tile symbol '") + row[x] + "' at (" +
                                            std::to_string(x) + ", " + std::to_string(y) + ") of map '" + m.id + "'");
                        m.tiles.push_back(tile->id);
                    }
                }

                if (r.contains("buildings"))
                    for (const auto& node : r.at("buildings")->elements()) {
                        const std::string buildingId = node->getString("building");
                        const auto building = findBuilding(buildingId);
                        if (!building)
                            throw DataError("unknown building '" + buildingId + "' in map '" + m.id + "'");
                        BuildingPlacement placement;
                        placement.buildingId = buildingId;
                        placement.origin = readPosition(*node, "x", "y");
                        placement.width = building->get().width;
                        placement.height = building->get().height;
                        placement.conditions = readConditions(*node, "requires");
                        placement.door = {placement.origin.x + building->get().door.x,
                                          placement.origin.y + building->get().door.y};
                        const Position last{placement.origin.x + placement.width - 1,
                                            placement.origin.y + placement.height - 1};
                        if (!m.inBounds(placement.origin) || !m.inBounds(last))
                            throw DataError("building '" + buildingId + "' does not fit in map '" + m.id + "'");
                        for (const auto& other : m.buildings)
                            for (int y = placement.origin.y; y <= last.y; ++y)
                                for (int x = placement.origin.x; x <= last.x; ++x)
                                    if (other.covers({x, y}))
                                        throw DataError("building '" + buildingId + "' overlaps '" +
                                                        other.buildingId + "' in map '" + m.id + "'");
                        m.buildings.push_back(std::move(placement));
                    }

                if (r.contains("exits"))
                    for (const auto& node : r.at("exits")->elements()) {
                        MapExit exit;
                        exit.at = readPosition(*node, "x", "y");
                        exit.toMap = node->getString("toMap");
                        exit.to = readPosition(*node, "toX", "toY");
                        exit.conditions = readConditions(*node, "requires");
                        if (!m.inBounds(exit.at))
                            throw DataError("exit outside map '" + m.id + "' at " + node->path());
                        if (m.exitAt(exit.at)) throw DataError("two exits on the same tile in map '" + m.id + "'");
                        if (m.buildingCovering(exit.at))
                            throw DataError("an exit of map '" + m.id + "' is inside a building at " + node->path());
                        m.exits.push_back(std::move(exit));
                    }

                if (r.contains("trainers"))
                    for (const auto& node : r.at("trainers")->elements()) {
                        TrainerPlacement t;
                        t.trainerId = node->getString("trainer");
                        if (!findTrainer(t.trainerId))
                            throw DataError("unknown trainer '" + t.trainerId + "' on map '" + m.id + "'");
                        if (m.findTrainer(t.trainerId))
                            throw DataError("trainer '" + t.trainerId + "' is placed twice on map '" + m.id + "'");
                        t.at = readPosition(*node, "x", "y");
                        if (!m.inBounds(t.at) || m.buildingCovering(t.at) || m.exitAt(t.at) || m.trainerAt(t.at) ||
                            m.eventAt(t.at))
                            throw DataError("trainer '" + t.trainerId + "' cannot stand at " + node->path());
                        const std::string facing = node->getString("facing");
                        const auto direction = directionFromId(facing);
                        if (!direction) throw DataError("unknown direction '" + facing + "' at " + node->path());
                        t.facing = *direction;
                        t.sight = static_cast<int>(node->getInt("sight"));
                        if (t.sight < 1) throw DataError("sight must be at least 1 at " + node->path());
                        t.conditions = readConditions(*node, "requires");
                        if (node->contains("setsFlags"))
                            for (const auto& f : node->at("setsFlags")->elements()) {
                                if (!isKnownFlag(f->asString()))
                                    throw DataError("unknown flag '" + f->asString() + "' at " + f->path());
                                t.setsFlags.push_back(f->asString());
                            }
                        t.badge = node->getStringOr("badge", "");
                        m.trainers.push_back(std::move(t));
                    }

                if (r.contains("events"))
                    for (const auto& node : r.at("events")->elements()) {
                        EventPlacement e;
                        e.eventId = node->getString("event");
                        if (e.eventId.empty()) throw DataError("event id must not be empty at " + node->path());
                        e.at = readPosition(*node, "x", "y");
                        if (!m.inBounds(e.at) || m.buildingCovering(e.at) || m.exitAt(e.at) || m.trainerAt(e.at) ||
                            m.eventAt(e.at) || m.talkerAt(e.at) || m.pickupAt(e.at))
                            throw DataError("event '" + e.eventId + "' cannot be placed at " + node->path());
                        const std::string trigger = node->getString("trigger");
                        const auto parsed = eventTriggerFromId(trigger);
                        if (!parsed) throw DataError("unknown event trigger '" + trigger + "' at " + node->path());
                        e.trigger = *parsed;
                        e.once = node->getBoolOr("once", true);
                        e.conditions = readConditions(*node, "requires");
                        m.events.push_back(std::move(e));
                    }

                const auto free = [&](Position at) {
                    return m.inBounds(at) && !m.buildingCovering(at) && !m.exitAt(at) && !m.trainerAt(at) &&
                           !m.eventAt(at) && !m.talkerAt(at) && !m.pickupAt(at);
                };
                if (r.contains("talkers"))
                    for (const auto& node : r.at("talkers")->elements()) {
                        TalkerPlacement t;
                        t.id = node->getString("id");
                        t.textKey = node->getString("text");
                        if (t.id.empty() || t.textKey.empty())
                            throw DataError("a talker needs an id and a text at " + node->path());
                        for (const auto& other : m.talkers)
                            if (other.id == t.id) throw DataError("duplicate talker '" + t.id + "' at " + node->path());
                        t.at = readPosition(*node, "x", "y");
                        if (!free(t.at)) throw DataError("talker '" + t.id + "' cannot be placed at " + node->path());
                        t.conditions = readConditions(*node, "requires");
                        if (node->contains("setsFlags"))
                            for (const auto& f : node->at("setsFlags")->elements()) {
                                if (!isKnownFlag(f->asString()))
                                    throw DataError("unknown flag '" + f->asString() + "' at " + f->path());
                                t.setsFlags.push_back(f->asString());
                            }
                        m.talkers.push_back(std::move(t));
                    }
                if (r.contains("pickups"))
                    for (const auto& node : r.at("pickups")->elements()) {
                        PickupPlacement p;
                        p.id = node->getString("id");
                        p.itemId = node->getString("item");
                        if (p.id.empty()) throw DataError("a pickup needs an id at " + node->path());
                        if (p.id.find(':') != std::string::npos)
                            throw DataError("a pickup id must not contain ':' at " + node->path());
                        for (const auto& other : m.pickups)
                            if (other.id == p.id) throw DataError("duplicate pickup '" + p.id + "' at " + node->path());
                        if (!findItem(p.itemId))
                            throw DataError("pickup '" + p.id + "' has an unknown item '" + p.itemId + "' at " + node->path());
                        p.quantity = static_cast<int>(node->getIntOr("quantity", 1));
                        if (p.quantity < 1) throw DataError("pickup quantity must be at least 1 at " + node->path());
                        p.at = readPosition(*node, "x", "y");
                        if (!free(p.at)) throw DataError("pickup '" + p.id + "' cannot be placed at " + node->path());
                        p.conditions = readConditions(*node, "requires");
                        m.pickups.push_back(std::move(p));
                    }

                mapIndex_.emplace(m.id, maps_.size());
                maps_.push_back(std::move(m));
            });
        }
        for (const auto& map : maps_) {
            for (const auto& trainer : map.trainers)
                if (!isWalkable(map, trainer.at))
                    throw DataError("trainer '" + trainer.trainerId + "' stands on a tile that cannot be walked on map '" +
                                    map.id + "'");
            for (const auto& event : map.events)
                if (!isWalkable(map, event.at))
                    throw DataError("event '" + event.eventId + "' is on a tile that cannot be walked on map '" +
                                    map.id + "'");
            for (const auto& talker : map.talkers)
                if (!isWalkable(map, talker.at))
                    throw DataError("talker '" + talker.id + "' is on a tile that cannot be walked on map '" + map.id + "'");
            for (const auto& pickup : map.pickups)
                if (!isWalkable(map, pickup.at))
                    throw DataError("pickup '" + pickup.id + "' is on a tile that cannot be walked on map '" + map.id + "'");
            for (const auto& exit : map.exits) {
                if (!isWalkable(map, exit.at))
                    throw DataError("an exit of map '" + map.id + "' is not on a walkable tile");
                const auto target = findMap(exit.toMap);
                if (!target) throw DataError("map '" + map.id + "' has an exit to unknown map '" + exit.toMap + "'");
                if (!isWalkable(target->get(), exit.to))
                    throw DataError("an exit of map '" + map.id + "' leads to a tile of '" + exit.toMap +
                                    "' that cannot be walked");
            }
        }
        for (const auto& building : buildings_) {
            if (!building.hasInterior()) continue;
            const auto interior = findMap(building.interiorMap);
            if (!interior)
                throw DataError("building '" + building.id + "' has an unknown interior map '" + building.interiorMap + "'");
            if (!interior->get().buildings.empty())
                throw DataError("interior map '" + building.interiorMap + "' of building '" + building.id +
                                "' must not contain buildings");
            if (!isWalkable(interior->get(), building.interiorEntry))
                throw DataError("the entrance of the interior of building '" + building.id + "' cannot be walked");
        }
        const auto start = findMap(world_.startMap);
        if (!start)
            throw DataError("startMap '" + world_.startMap + "' in " + std::string(kWorldFile) + " is not a known map");
        if (!isWalkable(start->get(), world_.startPosition))
            throw DataError("the start position in " + std::string(kWorldFile) + " cannot be walked");
        for (const auto& point : world_.flyPoints) {
            const auto map = findMap(point.mapId);
            if (!map) throw DataError("fly point on unknown map '" + point.mapId + "' in " + std::string(kWorldFile));
            if (!isWalkable(map->get(), point.position))
                throw DataError("the fly point of map '" + point.mapId + "' cannot be walked");
        }
    }

    void checkDefeatBuilding() const {
        if (world_.defeat.returnTo != DefeatReturn::Building) return;
        const std::string& id = world_.defeat.buildingId;
        if (!findBuilding(id))
            throw DataError("defeat building '" + id + "' in " + std::string(kWorldFile) + " is not a known building");
        const bool placed = std::ranges::any_of(maps_, [&](const MapData& map) {
            return std::ranges::any_of(map.buildings, [&](const BuildingPlacement& p) { return p.buildingId == id; });
        });
        if (!placed)
            throw DataError("defeat building '" + id + "' in " + std::string(kWorldFile) + " is not placed on any map");
    }

    void checkEncounters() const {
        for (const auto& species : species_)
            for (const auto& encounter : species.encounters) {
                const std::string where = "species '" + species.id + "' encounter on map '" + encounter.mapId + "'";
                const auto map = findMap(encounter.mapId);
                if (!map) throw DataError(where + ": unknown map");
                const bool rodKind = std::ranges::any_of(items_, [&](const ItemData& item) {
                    return item.rod && item.rod->encounterKind == encounter.kind;
                });
                bool hasKind = false;
                for (const auto& tileId : map->get().tiles) {
                    const TileData& tile = world_.findTile(tileId)->get();
                    if (rodKind ? tile.kind == TileKind::Water : tile.encounter == encounter.kind) {
                        hasKind = true;
                        break;
                    }
                }
                if (!hasKind)
                    throw DataError(where + ": the map has no " +
                                    (rodKind ? "water tiles to fish in" : "'" + encounter.kind + "' tiles"));
                for (const auto& periodId : encounter.periods)
                    if (!world_.findPeriod(periodId)) throw DataError(where + ": unknown time of day '" + periodId + "'");
            }
    }

    bool isWalkable(const MapData& map, Position position) const {
        if (!map.inBounds(position) || map.buildingCovering(position)) return false;
        return world_.findTile(map.tileIdAt(position))->get().kind == TileKind::Walkable;
    }

    void loadTrainers() {
        for (const auto& file : jsonFilesIn("trainers")) {
            withFile(file, [&](const core::IJsonNode& r) {
                TrainerData t;
                t.id = r.getString("id");
                if (t.id.empty()) throw DataError("trainer id must not be empty");
                if (trainerIndex_.contains(t.id)) throw DataError("duplicate trainer '" + t.id + "'");
                t.nameKey = r.getString("nameKey");
                t.trainerClass = r.getString("class");
                if (r.contains("gender")) {
                    const std::string id = r.getString("gender");
                    const auto gender = genderFromId(id);
                    if (!gender || *gender == Gender::Genderless)
                        throw DataError("unknown trainer gender '" + id + "' (use male or female)");
                    t.gender = *gender;
                }
                t.aiId = r.getString("ai");
                if (t.nameKey.empty() || t.trainerClass.empty() || t.aiId.empty())
                    throw DataError("nameKey, class and ai must not be empty");
                t.reward = static_cast<int>(r.getInt("reward"));
                if (r.contains("obedienceLevel")) {
                    t.obedienceLevel = static_cast<int>(r.getInt("obedienceLevel"));
                    if (t.obedienceLevel < 1 || t.obedienceLevel > game_.maxLevel)
                        throw DataError("obedienceLevel must be between 1 and " + std::to_string(game_.maxLevel) +
                                        " at " + r.at("obedienceLevel")->path());
                }
                if (r.contains("activePerSide")) {
                    const int count = static_cast<int>(r.getInt("activePerSide"));
                    if (count < 1 || count > game_.maxPartySize)
                        throw DataError("activePerSide must be between 1 and " + std::to_string(game_.maxPartySize));
                    t.activePerSide = count;
                }
                if (t.reward < 0) throw DataError("reward must not be negative");

                for (const auto& p : r.at("party")->elements()) t.party.push_back(parsePokemonSpec(*p));
                if (t.party.empty() || static_cast<int>(t.party.size()) > game_.maxPartySize)
                    throw DataError("party size must be between 1 and " + std::to_string(game_.maxPartySize));

                if (r.contains("bag"))
                    for (const auto& [itemId, quantity] : r.at("bag")->members()) {
                        const auto item = findItem(itemId);
                        if (!item) throw DataError("unknown item '" + itemId + "' in bag");
                        const int amount = static_cast<int>(quantity->asInt());
                        if (amount < 1 || amount > item->get().maxStack)
                            throw DataError("invalid quantity for item '" + itemId + "'");
                        t.bag.push_back({itemId, amount});
                    }

                if (r.contains("dialogue"))
                    for (const auto& [line, key] : r.at("dialogue")->members()) {
                        const std::string text = key->asString();
                        if (text.empty()) throw DataError("empty dialogue key for '" + line + "'");
                        t.dialogue.emplace(line, text);
                    }

                trainerIndex_.emplace(t.id, trainers_.size());
                trainers_.push_back(std::move(t));
            });
        }
    }

    TypeChart loadTypes() const {
        std::optional<TypeChart> chart;
        withFile(kTypesFile, [&](const core::IJsonNode& root) {
            std::vector<std::string> ids;
            for (const auto& t : root.at("types")->elements()) ids.push_back(t->getString("id"));
            if (ids.empty()) throw DataError("no types defined");
            if (std::set<std::string>(ids.begin(), ids.end()).size() != ids.size())
                throw DataError("duplicate type id");
            chart.emplace(std::move(ids));

            for (const auto& [atk, row] : root.at("effectiveness")->members()) {
                auto a = chart->indexOf(atk);
                if (!a) throw DataError("effectiveness: unknown attacking type '" + atk + "'");
                for (const auto& [def, value] : row->members()) {
                    auto d = chart->indexOf(def);
                    if (!d) throw DataError("effectiveness: unknown defending type '" + def + "'");
                    double m = value->asDouble();
                    if (m < 0) throw DataError("effectiveness " + atk + "->" + def + " is negative");
                    chart->setEffectiveness(*a, *d, static_cast<float>(m));
                }
            }
        });
        return std::move(*chart);
    }

    static Stat parseStat(const core::IJsonNode& node) {
        std::string id = node.asString();
        auto s = statFromId(id);
        if (!s) throw DataError("unknown stat '" + id + "' at " + node.path());
        return *s;
    }

    void loadNatures() {
        withFile(kNaturesFile, [&](const core::IJsonNode& root) {
            for (const auto& n : root.at("natures")->elements()) {
                Nature nat;
                nat.id = n->getString("id");
                if (findNature(nat.id)) throw DataError("duplicate nature '" + nat.id + "'");
                const bool inc = n->contains("increase"), dec = n->contains("decrease");
                if (inc != dec)
                    throw DataError("nature '" + nat.id + "' needs both increase and decrease");
                if (inc) {
                    nat.increase = parseStat(*n->at("increase"));
                    nat.decrease = parseStat(*n->at("decrease"));
                    if (nat.increase == nat.decrease)
                        throw DataError("nature '" + nat.id + "' increases and decreases the same stat");
                }
                natures_.push_back(std::move(nat));
            }
            if (natures_.empty()) throw DataError("no natures defined");
        });
    }

    void loadGrowthRates() {
        withFile(kGrowthFile, [&](const core::IJsonNode& root) {
            for (const auto& g : root.at("growthRates")->elements()) {
                std::string id = g->getString("id");
                if (findGrowthRate(id)) throw DataError("duplicate growth rate '" + id + "'");
                std::vector<int> exp;
                for (const auto& v : g->at("exp")->elements())
                    exp.push_back(static_cast<int>(v->asInt()));
                if (exp.empty() || exp.front() != 0)
                    throw DataError("growth rate '" + id + "': exp must start with 0");
                if (!std::is_sorted(exp.begin(), exp.end(), std::less_equal<>()) ||
                    std::adjacent_find(exp.begin(), exp.end()) != exp.end())
                    throw DataError("growth rate '" + id + "': exp must be strictly increasing");
                if (!growth_.empty() && growth_.front().maxLevel() != static_cast<int>(exp.size()))
                    throw DataError("growth rate '" + id + "': different number of levels");
                growth_.emplace_back(std::move(id), std::move(exp));
            }
            if (growth_.empty()) throw DataError("no growth rates defined");
        });
    }

    void loadGameConfig() {
        withFile(kGameFile, [&](const core::IJsonNode& r) {
            auto geti = [&](std::string_view k) { return static_cast<int>(r.getInt(k)); };
            game_.maxPartySize = geti("maxPartySize");
            game_.maxMoves = geti("maxMoves");
            game_.maxItemStack = geti("maxItemStack");
            game_.pcBoxCount = geti("pcBoxCount");
            game_.pcBoxSize = geti("pcBoxSize");
            game_.maxIv = geti("maxIv");
            game_.maxEvPerStat = geti("maxEvPerStat");
            game_.maxEvTotal = geti("maxEvTotal");
            game_.natureIncreasePercent = geti("natureIncreasePercent");
            game_.natureDecreasePercent = geti("natureDecreasePercent");
            game_.baseFriendship = geti("baseFriendship");
            if (r.contains("maxLevel")) game_.maxLevel = geti("maxLevel");
            if (r.contains("shinyOdds")) game_.shinyOdds = geti("shinyOdds");
            const auto optionalInt = [&](const char* key, int& target, int low, int high) {
                if (!r.contains(key)) return;
                target = geti(key);
                if (target < low || target > high)
                    throw DataError(std::string(key) + " must be between " + std::to_string(low) + " and " +
                                    std::to_string(high) + " in " + std::string(kGameFile));
            };
            optionalInt("defaultHatchSteps", game_.defaultHatchSteps, 1, 1000000);
            optionalInt("eggCheckSteps", game_.eggCheckSteps, 1, 1000000);
            optionalInt("eggSameSpeciesPercent", game_.eggSameSpeciesPercent, 0, 100);
            optionalInt("eggDifferentSpeciesPercent", game_.eggDifferentSpeciesPercent, 0, 100);
            optionalInt("eggInheritedIvs", game_.eggInheritedIvs, 0, static_cast<int>(kStatCount));
            if (game_.shinyOdds < 0) throw DataError("shinyOdds cannot be negative in " + std::string(kGameFile));
            optionalInt("friendshipOnLevelUpOtherwise", game_.friendshipOnLevelUpOtherwise, -255, 255);
            optionalInt("friendshipOnFaint", game_.friendshipOnFaint, -255, 255);
            optionalInt("friendshipOnHatch", game_.friendshipOnHatch, 0, 255);
            optionalInt("hallOfFameMoney", game_.hallOfFameMoney, 0, 100000000);
            optionalInt("dayCareCapacity", game_.dayCareCapacity, 1, 100);
            optionalInt("baseObedienceLevel", game_.baseObedienceLevel, 1, 1000);
            optionalInt("statBaseMultiplier", game_.statBaseMultiplier, 1, 100);
            optionalInt("statEvDivisor", game_.statEvDivisor, 1, 1000);
            optionalInt("statLevelDivisor", game_.statLevelDivisor, 1, 10000);
            optionalInt("hpLevelBonus", game_.hpLevelBonus, 0, 1000);
            optionalInt("statFlatBonus", game_.statFlatBonus, 0, 1000);
            if (r.contains("hallOfFameBadge")) {
                game_.hallOfFameBadge = r.getString("hallOfFameBadge");
                if (game_.hallOfFameBadge.empty())
                    throw DataError("hallOfFameBadge cannot be empty in " + std::string(kGameFile));
            }
            if (r.contains("friendshipOnLevelUp")) {
                game_.friendshipOnLevelUp.clear();
                int previous = 0;
                for (const auto& tier : r.at("friendshipOnLevelUp")->elements()) {
                    FriendshipTier entry{static_cast<int>(tier->getInt("below")), static_cast<int>(tier->getInt("gain"))};
                    if (entry.below <= previous || entry.below > 256)
                        throw DataError("friendshipOnLevelUp tiers must have increasing 'below' values up to 256 at " +
                                        tier->path());
                    if (entry.gain < -255 || entry.gain > 255)
                        throw DataError("friendshipOnLevelUp gain must be between -255 and 255 at " + tier->path());
                    previous = entry.below;
                    game_.friendshipOnLevelUp.push_back(entry);
                }
            }
            const int tableLevels = growth_.front().maxLevel();
            if (game_.maxLevel < 1 || game_.maxLevel > tableLevels)
                throw DataError("maxLevel must be between 1 and " + std::to_string(tableLevels) +
                                " (the levels of the growth rate tables) in " + std::string(kGameFile));
            for (int v : {game_.maxPartySize, game_.maxMoves, game_.maxItemStack, game_.pcBoxCount,
                          game_.pcBoxSize, game_.maxIv, game_.maxEvPerStat, game_.maxEvTotal})
                if (v <= 0) throw DataError("limits must be positive");
        });
    }

    void checkStruggleMove() const {
        if (!findMove(battle_.struggleMove))
            throw DataError("struggleMove '" + battle_.struggleMove + "' in " + std::string(kBattleFile) +
                            " is not a known move");
    }

    void loadBattleConfig() {
        withFile(kBattleFile, [&](const core::IJsonNode& r) {
            auto geti = [&](std::string_view k) { return static_cast<int>(r.getInt(k)); };
            battle_.customStatuses.clear();
            if (r.contains("customStatuses"))
                for (const auto& node : r.at("customStatuses")->elements()) {
                    const std::string id = node->asString();
                    if (id.empty() || statusFromId(id) || std::find(battle_.customStatuses.begin(),
                                                                       battle_.customStatuses.end(), id) !=
                                                               battle_.customStatuses.end())
                        throw DataError("customStatuses needs unique ids that are not standard statuses at " +
                                        node->path());
                    battle_.customStatuses.push_back(id);
                }
            battle_.stabMultiplier = r.getDouble("stabMultiplier");
            battle_.criticalMultiplier = r.getDouble("criticalMultiplier");
            battle_.criticalStageDenominators.clear();
            for (const auto& d : r.at("criticalStageDenominators")->elements()) {
                int v = static_cast<int>(d->asInt());
                if (v < 1) throw DataError("criticalStageDenominators must be >= 1");
                battle_.criticalStageDenominators.push_back(v);
            }
            if (battle_.criticalStageDenominators.empty())
                throw DataError("criticalStageDenominators is empty");
            battle_.randomDamageMinPercent = geti("randomDamageMinPercent");
            battle_.randomDamageMaxPercent = geti("randomDamageMaxPercent");
            if (battle_.randomDamageMinPercent > battle_.randomDamageMaxPercent)
                throw DataError("randomDamageMinPercent > randomDamageMaxPercent");
            battle_.burnAttackMultiplier = r.getDouble("burnAttackMultiplier");
            battle_.statStageLimit = geti("statStageLimit");
            battle_.paralysisFullParalysisPercent = geti("paralysisFullParalysisPercent");
            battle_.thawPercent = geti("thawPercent");
            battle_.sleepMinTurns = geti("sleepMinTurns");
            battle_.sleepMaxTurns = geti("sleepMaxTurns");
            if (battle_.sleepMinTurns > battle_.sleepMaxTurns)
                throw DataError("sleepMinTurns > sleepMaxTurns");
            battle_.burnDamageDenominator = geti("burnDamageDenominator");
            battle_.poisonDamageDenominator = geti("poisonDamageDenominator");
            battle_.badPoisonDamageDenominator = geti("badPoisonDamageDenominator");
            if (battle_.burnDamageDenominator < 1 || battle_.poisonDamageDenominator < 1 ||
                battle_.badPoisonDamageDenominator < 1)
                throw DataError("damage denominators must be >= 1");
            battle_.catchSleepFreezeBonus = r.getDouble("catchSleepFreezeBonus");
            battle_.catchOtherStatusBonus = r.getDouble("catchOtherStatusBonus");
            battle_.struggleMove = r.getString("struggleMove");
            battle_.aiSwitchThreatMultiplier = r.getDouble("aiSwitchThreatMultiplier");
            battle_.aiSwitchChancePercent = geti("aiSwitchChancePercent");
            battle_.activePerSide = geti("activePerSide");
            if (battle_.activePerSide < 1) throw DataError("activePerSide must be at least 1");
            battle_.trapDamageDenominator = static_cast<int>(r.getIntOr("trapDamageDenominator", 8));
            battle_.infatuationImmobilizePercent = static_cast<int>(r.getIntOr("infatuationImmobilizePercent", 50));
            if (battle_.trapDamageDenominator < 1) throw DataError("trapDamageDenominator must be at least 1");
            if (battle_.infatuationImmobilizePercent < 0 || battle_.infatuationImmobilizePercent > 100)
                throw DataError("infatuationImmobilizePercent must be between 0 and 100");
            battle_.confusionMinTurns = static_cast<int>(r.getIntOr("confusionMinTurns", 2));
            battle_.confusionMaxTurns = static_cast<int>(r.getIntOr("confusionMaxTurns", 5));
            battle_.confusionSelfHitPercent = static_cast<int>(r.getIntOr("confusionSelfHitPercent", 33));
            battle_.confusionSelfHitPower = static_cast<int>(r.getIntOr("confusionSelfHitPower", 40));
            if (battle_.confusionMinTurns < 1 || battle_.confusionMaxTurns < battle_.confusionMinTurns)
                throw DataError("confusion turns must satisfy 1 <= confusionMinTurns <= confusionMaxTurns");
            if (battle_.confusionSelfHitPercent < 0 || battle_.confusionSelfHitPercent > 100)
                throw DataError("confusionSelfHitPercent must be between 0 and 100");
            if (battle_.confusionSelfHitPower < 1) throw DataError("confusionSelfHitPower must be at least 1");
            const auto ranged = [&](const char* key, int& target, int low, int high) {
                target = static_cast<int>(r.getIntOr(key, target));
                if (target < low || target > high)
                    throw DataError(std::string(key) + " must be between " + std::to_string(low) + " and " +
                                    std::to_string(high) + " in " + std::string(kBattleFile));
            };
            ranged("experienceDivisor", battle_.experienceDivisor, 1, 1000000);
            ranged("trainerExperiencePercent", battle_.trainerExperiencePercent, 1, 10000);
            ranged("catchShakes", battle_.catchShakes, 1, 10);
            ranged("catchGuaranteedAbove", battle_.catchGuaranteedAbove, 1, 1000000);
            ranged("catchRollRange", battle_.catchRollRange, 1, 1000000);
            ranged("escapeSpeedFactor", battle_.escapeSpeedFactor, 1, 10000);
            ranged("escapeAttemptBonus", battle_.escapeAttemptBonus, 0, 10000);
            ranged("escapeRollRange", battle_.escapeRollRange, 1, 1000000);
            battle_.catchShakeNumerator = r.getDoubleOr("catchShakeNumerator", battle_.catchShakeNumerator);
            battle_.catchShakeDenominator = r.getDoubleOr("catchShakeDenominator", battle_.catchShakeDenominator);
            if (battle_.catchShakeNumerator <= 0 || battle_.catchShakeDenominator <= 0)
                throw DataError("catchShakeNumerator and catchShakeDenominator must be positive in " +
                                std::string(kBattleFile));
            battle_.spreadDamageMultiplier = r.getDouble("spreadDamageMultiplier");
            if (battle_.spreadDamageMultiplier <= 0 || battle_.spreadDamageMultiplier > 1)
                throw DataError("spreadDamageMultiplier must be between 0 (excluded) and 1");
            battle_.aiHealBelowPercent = geti("aiHealBelowPercent");
            if (battle_.aiHealBelowPercent < 0 || battle_.aiHealBelowPercent > 100)
                throw DataError("aiHealBelowPercent must be between 0 and 100");
            if (battle_.aiSwitchThreatMultiplier <= 0)
                throw DataError("aiSwitchThreatMultiplier must be positive");
            if (battle_.aiSwitchChancePercent < 0 || battle_.aiSwitchChancePercent > 100)
                throw DataError("aiSwitchChancePercent must be between 0 and 100");
            battle_.weathers.clear();
            for (const auto& [weatherId, node] : r.at("weathers")->members()) {
                WeatherData weather;
                weather.id = weatherId;
                weather.turns = static_cast<int>(node->getInt("turns"));
                if (weather.turns < 1) throw DataError("weather '" + weatherId + "' needs at least 1 turn");
                if (node->contains("damageMultipliers"))
                    for (const auto& [typeId, multiplier] : node->at("damageMultipliers")->members()) {
                        const auto index = types_.indexOf(typeId);
                        if (!index) throw DataError("unknown type '" + typeId + "' in weather '" + weatherId + "'");
                        weather.damageMultipliers[*index] = multiplier->asDouble();
                        if (weather.damageMultipliers[*index] <= 0)
                            throw DataError("weather multipliers must be positive in '" + weatherId + "'");
                    }
                weather.residualDenominator = static_cast<int>(node->getIntOr("residualDenominator", 0));
                if (weather.residualDenominator < 0)
                    throw DataError("residualDenominator must not be negative in weather '" + weatherId + "'");
                if (node->contains("immuneTypes"))
                    for (const auto& t : node->at("immuneTypes")->elements())
                        weather.immuneTypes.push_back(typeIndex(*t));
                battle_.weathers.push_back(std::move(weather));
            }
            battle_.terrains.clear();
            if (r.contains("terrains"))
                for (const auto& [terrainId, node] : r.at("terrains")->members()) {
                    TerrainData terrain;
                    terrain.id = terrainId;
                    terrain.turns = static_cast<int>(node->getIntOr("turns", 5));
                    if (terrain.turns < 1) throw DataError("terrain '" + terrainId + "' needs at least 1 turn");
                    if (node->contains("damageMultipliers"))
                        for (const auto& [typeId, multiplier] : node->at("damageMultipliers")->members()) {
                            const auto index = types_.indexOf(typeId);
                            if (!index) throw DataError("unknown type '" + typeId + "' in terrain '" + terrainId + "'");
                            terrain.damageMultipliers[*index] = multiplier->asDouble();
                            if (terrain.damageMultipliers[*index] <= 0)
                                throw DataError("terrain multipliers must be positive in '" + terrainId + "'");
                        }
                    terrain.healDenominator = static_cast<int>(node->getIntOr("healDenominator", 0));
                    if (terrain.healDenominator < 0)
                        throw DataError("healDenominator must not be negative in terrain '" + terrainId + "'");
                    if (node->contains("blockedStatuses"))
                        for (const auto& s : node->at("blockedStatuses")->elements()) {
                            const auto status = battle_.findStatus(s->asString());
                            if (!status || *status == Status::None)
                                throw DataError("unknown status '" + s->asString() + "' in terrain '" + terrainId + "'");
                            terrain.blockedStatuses.push_back(*status);
                        }
                    battle_.terrains.push_back(std::move(terrain));
                }
            battle_.groundedExceptType = r.contains("groundedExceptType") ? r.getString("groundedExceptType") : std::string("flying");
            if (!types_.indexOf(battle_.groundedExceptType))
                throw DataError("unknown type '" + battle_.groundedExceptType + "' in groundedExceptType");
            battle_.statusImmuneTypes.clear();
            for (const auto& [name, typeIds] : r.at("statusImmunities")->members()) {
                auto status = battle_.findStatus(name);
                if (!status || *status == Status::None)
                    throw DataError("unknown status '" + name + "' in statusImmunities");
                for (const auto& t : typeIds->elements())
                    battle_.statusImmuneTypes[*status].push_back(typeIndex(*t));
            }
        });
    }

    const core::IJsonService& json_;
    const core::IResourceProvider& res_;
    TypeChart types_;
    std::vector<Nature> natures_;
    std::vector<GrowthRate> growth_;
    GameConfig game_;
    BattleConfig battle_;
    std::unique_ptr<IStatusRegistry> statuses_;
    std::vector<AbilityData> abilities_;
    std::map<std::string, std::size_t, std::less<>> abilityIndex_;
    std::vector<MoveData> moves_;
    std::map<std::string, std::size_t, std::less<>> moveIndex_;
    std::vector<ItemData> items_;
    std::map<std::string, std::size_t, std::less<>> itemIndex_;
    std::vector<SpeciesData> species_;
    std::map<std::string, std::size_t, std::less<>> speciesIndex_;
    WorldConfig world_;
    std::vector<BuildingData> buildings_;
    std::map<std::string, std::size_t, std::less<>> buildingIndex_;
    std::vector<ShopData> shops_;
    std::vector<QuestData> quests_;
    std::map<std::string, std::size_t, std::less<>> questIndex_;
    NewGameConfig newGame_;
    std::map<std::string, std::size_t, std::less<>> shopIndex_;
    std::vector<MapData> maps_;
    std::map<std::string, std::size_t, std::less<>> mapIndex_;
    std::vector<TrainerData> trainers_;
    std::map<std::string, std::size_t, std::less<>> trainerIndex_;
};

}
}

std::unique_ptr<IDataRepository> createDataRepository(const core::IJsonService& json,
                                                      const core::IResourceProvider& resources) {
    return std::make_unique<impl::DataRepository>(json, resources);
}

}
