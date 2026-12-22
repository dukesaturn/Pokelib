#include "Categories.hpp"

#include <algorithm>

namespace pokelib::editor {

using namespace schema;

namespace {

constexpr double kMaxLevelField = 9999;

const std::vector<std::string> kStats = {"hp", "attack", "defense", "spAttack", "spDefense", "speed"};
const std::vector<std::string> kBattleStats = {"hp", "attack", "defense", "spAttack", "spDefense", "speed", "accuracy", "evasion"};

NodePtr statBlock(double min, double max) {
    std::vector<Field> fields;
    for (const auto& stat : kStats) fields.push_back(schema::field(stat, stat, integer(min, max)));
    return object(std::move(fields));
}

NodePtr statChoice() { return choice(kStats); }

Category entities(std::string id, std::string title, std::string group, std::string noun, std::string directory,
                  NodePtr schema, std::vector<TextBinding> bindings, std::string nameKey = {}) {
    Category c;
    c.id = std::move(id);
    c.title = std::move(title);
    c.group = std::move(group);
    c.noun = std::move(noun);
    c.kind = PageKind::Entities;
    c.directory = std::move(directory);
    c.schema = std::move(schema);
    c.bindings = std::move(bindings);
    c.nameKeyTemplate = std::move(nameKey);
    return c;
}

Category settings(std::string id, std::string title, std::string file, NodePtr schema) {
    Category c;
    c.id = std::move(id);
    c.title = std::move(title);
    c.group = "Rules and settings";
    c.kind = PageKind::Settings;
    c.file = std::move(file);
    c.schema = std::move(schema);
    return c;
}

NodePtr speciesSchema() {
    return object({
        readOnlyField("id", "Id", text()),
        field("dex", "Pokédex number", integer(1, 9999)),
        optionalField("genderless", "Genderless", boolean()),
        optionalField("malePercent", "Male %", number(0, 100)),
        field("types", "Types", list(ref("types"), ListLayout::Rows, 1)),
        optionalField("abilities", "Abilities", list(ref("abilities"), ListLayout::Rows)),
        optionalField("hiddenAbilities", "Hidden abilities", list(ref("abilities"), ListLayout::Rows)),
        optionalField("heightDm", "Height (decimetres)", integer(0, 100000)),
        optionalField("weightHg", "Weight (hectograms)", integer(0, 1000000)),
        optionalField("formOf", "Is a battle form of", ref("species")),
        optionalField("battleForms", "Battle forms",
                      list(object({field("species", "Form species", ref("species")),
                                   field("trigger", "Trigger", choice({"weather", "heldItem", "hpBelow"})),
                                   optionalField("weather", "Weather", ref("weathers")),
                                   optionalField("item", "Held item", ref("items")),
                                   optionalField("percent", "HP below %", integer(1, 100))}),
                           ListLayout::Cards)),
        optionalField("eggGroups", "Egg groups (none = cannot breed)", list(text(), ListLayout::Rows)),
        optionalField("hatchSteps", "Steps to hatch (default from game)", integer(1, 1000000)),
        field("baseStats", "Base stats", statBlock(1, 255)),
        field("growthRate", "Growth rate", ref("growthRates")),
        field("baseExperience", "Base experience", integer(1, 1000)),
        field("catchRate", "Catch rate", integer(1, 255)),
        optionalField("evYield", "EV yield", map("stats", integer(1, 3))),
        optionalField("machines", "Learnable by TM/HM", list(ref("moves"), ListLayout::Rows)),
        field("learnset", "Learnset", list(object({field("level", "Level", integer(1, kMaxLevelField)), field("move", "Move", ref("moves"))}))),
        optionalField("evolutions", "Evolutions",
                      list(object({field("to", "Evolves into", ref("species")), optionalField("level", "At level", integer(2, kMaxLevelField)),
                                   optionalField("item", "With item", ref("items")),
                                   optionalField("friendship", "At friendship", integer(1, 255)),
                                   optionalField("period", "Only during (friendship)", ref("periods")),
                                   optionalField("trade", "When traded", boolean()),
                                   optionalField("heldItem", "Holding (trade)", ref("items"))}))),
        optionalField("encounters", "Where it lives",
                      list(object({field("map", "Map", ref("maps")), field("kind", "Terrain", ref("encounterKinds")),
                                   field("minLevel", "Min level", integer(1, kMaxLevelField)), field("maxLevel", "Max level", integer(1, kMaxLevelField)),
                                   field("weight", "Weight", integer(1, 1000)),
                                   optionalField("timeOfDay", "Time of day (none = always)", multi("periods", true))}),
                           ListLayout::Cards)),
    });
}

NodePtr moveSchema() {
    auto effectTarget = optionalField("target", "Target", choice({"self", "target"}));
    return object({
        readOnlyField("id", "Id", text()),
        field("type", "Type", ref("types")),
        field("category", "Category", choice({"physical", "special", "status"})),
        field("power", "Power", integer(0, 250)),
        field("accuracy", "Accuracy (0 = never misses)", integer(0, 100)),
        field("pp", "PP", integer(1, 64)),
        field("priority", "Priority", integer(-7, 7)),
        optionalField("target", "Move target", choice({"selected", "self", "allOpponents", "allOthers"})),
        optionalField("typeless", "Typeless", boolean()),
        optionalField("hm", "Hidden machine", boolean()),
        field("effects", "Effects",
              list(variant({
                       {"inflictStatus", object({field("status", "Status", ref("statuses")), optionalField("chance", "Chance %", integer(1, 100))})},
                       {"statStage", object({field("stat", "Stat", choice(kBattleStats)), field("stages", "Stages", integer(-6, 6)), effectTarget,
                                             optionalField("chance", "Chance %", integer(1, 100))})},
                       {"drain", object({field("percent", "Percent of damage", integer(1, 100))})},
                       {"recoil", object({field("percent", "Percent of damage", integer(1, 100))})},
                       {"heal", object({field("percent", "Percent of max HP", integer(1, 100))})},
                       {"multiHit", object({field("min", "Min hits", integer(1, 10)), field("max", "Max hits", integer(1, 10))})},
                       {"criticalStage", object({field("stage", "Stage", integer(1, 4))})},
                       {"flinch", object({field("chance", "Chance %", integer(1, 100))})},
                       {"recoilMaxHp", object({field("percent", "Percent of max HP", integer(1, 100))})},
                       {"setWeather", object({field("weather", "Weather", ref("weathers"))})},
                       {"fixedDamage", object({optionalField("amount", "Fixed damage", integer(1, 9999)), optionalField("level", "Equal to the user's level", boolean())})},
                       {"ohko", object({})},
                       {"setTerrain", object({field("terrain", "Terrain", ref("terrains"))})},
                       {"charge", object({optionalField("skipWeather", "Skips charging in weather", ref("weathers"))})},
                       {"trap", object({optionalField("minTurns", "Min turns", integer(1, 20)), optionalField("maxTurns", "Max turns", integer(1, 20))})},
                       {"infatuate", object({optionalField("chance", "Chance %", integer(1, 100))})},
                       {"switchOut", object({})},
                       {"transform", object({})},
                       {"copyMove", object({optionalField("pp", "PP of the copied move", integer(1, 40))})},
                       {"callMove", object({optionalField("source", "Source", choice({"target", "anyone"}))})},
                       {"screen", object({field("category", "Category", choice({"physical", "special"})), optionalField("turns", "Turns", integer(1, 20)), optionalField("multiplier", "Damage multiplier", number(0.05, 0.95))})},
                       {"protect", object({})},
                       {"inflictConfusion", object({optionalField("chance", "Chance %", integer(1, 100)), optionalField("target", "Target", choice({"self", "target"}))})},
                   }),
                   ListLayout::Cards)),
    });
}

NodePtr itemSchema() {
    return object({
        readOnlyField("id", "Id", text()),
        field("category", "Category",
              choice({"medicine", "ball", "hiddenMachine", "machine", "evolution", "battle", "berry", "key", "misc"})),
        field("price", "Price", integer(0, 999999)),
        optionalField("maxStack", "Max stack", integer(1, 999)),
        optionalField("effects", "Effects when used",
                      list(variant({
                               {"healHp", object({optionalField("amount", "Amount", integer(1, 999)), optionalField("full", "Full heal", boolean())})},
                               {"cureStatus", object({optionalField("status", "Status (none = all)", ref("statuses"))})},
                               {"revive", object({field("percent", "Percent of max HP", integer(1, 100))})},
                               {"restorePp", object({optionalField("amount", "Amount", integer(1, 99)), optionalField("allMoves", "All moves", boolean())})},
                               {"gainLevels", object({field("levels", "Levels", integer(1, kMaxLevelField))})},
                               {"catch", object({optionalField("multiplier", "Multiplier", number(0, 255)), optionalField("guaranteed", "Guaranteed", boolean())})},
                               {"evolve", object({})},
                               {"addEv", object({field("stat", "Stat", choice(kStats)), field("amount", "EVs", integer(1, 255)), optionalField("limit", "Stops at (EVs)", integer(1, 255))})},
                               {"raisePp", object({optionalField("maxUps", "Max uses per move", integer(1, 10)), optionalField("percent", "Percent of base PP", integer(1, 100))})},
                               {"teachMove", object({field("move", "Move", ref("moves"))})},
                           }),
                           ListLayout::Cards)),
        optionalField("rod", "Fishing rod", object({field("encounter", "Encounter kind (species `kind`)", text()),
                                                    optionalField("biteChance", "Bite chance %", integer(1, 100))})),
        optionalField("repel", "Repel", object({field("steps", "Steps", integer(1, 9999))})),
        optionalField("held", "When held in battle",
                      object({optionalField("trigger", "Trigger", choice({"hpBelow", "status", "endOfTurn"})),
                              optionalField("percent", "HP below %", integer(1, 100)),
                              optionalField("healPercent", "Heal % of max HP", integer(1, 100)),
                              optionalField("consume", "Consumed", boolean()),
                              optionalField("shareExperience", "Shares experience % (non-participants)", integer(1, 100)),
                              optionalField("categoryBoost", "Category boost", object({field("category", "Category", choice({"physical", "special"})), field("multiplier", "Multiplier", number(0.1, 10))})),
                              optionalField("damageMultiplier", "Damage multiplier (all moves)", number(0.1, 10)),
                              optionalField("recoilPercent", "Holder loses % of max HP after attacking", integer(0, 100)),
                              optionalField("contactDamagePercent", "Attacker loses % of max HP on contact", integer(0, 100)),
                              optionalField("surviveAtFull", "Survives a knockout at full HP (consumed)", boolean()),
                              optionalField("stageBoost", "Stat stage on trigger", object({field("stat", "Stat", choice(kBattleStats)), field("stages", "Stages", integer(-6, 6))})),
                              optionalField("boost", "Type boost", object({field("type", "Type", ref("types")), field("multiplier", "Multiplier", number(0.1, 10))}))})),
    });
}

NodePtr abilitySchema() {
    return object({
        readOnlyField("id", "Id", text()),
        field("effects", "Effects",
              list(variant({
                       {"lowHpBoost", object({field("moveType", "Boosted type", ref("types")), field("hpBelowPercent", "HP below %", integer(1, 100)),
                                              field("multiplier", "Multiplier", number(0.1, 10))})},
                       {"contactStatus", object({field("status", "Status", ref("statuses")), optionalField("chance", "Chance %", integer(1, 100))})},
                       {"typeImmunity", object({field("moveType", "Immune to type", ref("types"))})},
                       {"statusImmunity", object({field("statuses", "Immune to", multi("statuses"))})},
                       {"reflectStatus", object({})},
                       {"entryStatStage", object({field("stat", "Foe stat", choice(kBattleStats)), field("stages", "Stages", integer(-6, 6))})},
                       {"encounterRate", object({field("percent", "Wild encounter rate %", integer(0, 1000))})},
                   }),
                   ListLayout::Cards)),
    });
}

NodePtr pokemonSpec() {
    return object({
        field("species", "Species", ref("species")),
        field("level", "Level", integer(1, kMaxLevelField)),
        optionalField("nickname", "Nickname", text()),
        optionalField("nature", "Nature", ref("natures")),
        optionalField("gender", "Gender", choice({"male", "female", "genderless"})),
        optionalField("ability", "Ability", ref("abilities")),
        optionalField("heldItem", "Held item", ref("items")),
        optionalField("moves", "Moves", list(ref("moves"), ListLayout::Rows)),
        optionalField("ivs", "IVs", statBlock(0, 31)),
    });
}

NodePtr newGameSchema() {
    return object({
        optionalField("party", "Starting party", list(pokemonSpec(), ListLayout::Cards)),
        optionalField("bag", "Starting bag", map("items", integer(1, 99))),
        optionalField("money", "Starting money", integer(0, 999999)),
        optionalField("flags", "Flags set at the start", multi("flags")),
        optionalField("map", "Start map (default: the world start)", ref("maps")),
        optionalField("x", "Start x", integer(0, 511)),
        optionalField("y", "Start y", integer(0, 511)),
        optionalField("facing", "Facing", choice({"up", "down", "left", "right"})),
    });
}

NodePtr trainerSchema() {
    auto member = pokemonSpec();
    return object({
        readOnlyField("id", "Id", text()),
        hiddenField("nameKey", text()),
        field("class", "Class", ref("trainerClasses", true)),
        field("gender", "Gender", choice({"male", "female"})),
        field("ai", "Battle AI", choice({"random", "greedy", "smart"})),
        field("reward", "Reward money", integer(0, 999999)),
        optionalField("obedienceLevel", "Obedience level (badge giver)", integer(1, 100)),
        field("party", "Party", list(std::move(member), ListLayout::Cards, 1)),
        optionalField("bag", "Bag", map("items", integer(1, 99))),
        hiddenField("dialogue", object({optionalField("intro", "intro", text()), optionalField("defeat", "defeat", text()),
                                        optionalField("victory", "victory", text())})),
    });
}

NodePtr buildingSchema() {
    return object({
        readOnlyField("id", "Id", text()),
        hiddenField("nameKey", text()),
        field("kind", "Kind", ref("buildingKinds")),
        hiddenField("width", integer(2, 64)),
        hiddenField("height", integer(2, 64)),
        hiddenField("facade", list(text(), ListLayout::Rows)),
        hiddenField("door", object({field("x", "x", integer(0, 63)), field("y", "y", integer(0, 63))})),
        optionalField("shop", "Shop inside", ref("shops")),
        optionalField("services", "Services", multiOf({"heal", "pc"})),
        optionalField("interior", "Interior map", object({field("map", "Map", ref("maps")), field("x", "Entry x", integer(0, 511)), field("y", "Entry y", integer(0, 511))})),
    });
}

NodePtr questSchema() {
    return object({
        readOnlyField("id", "Id", text()),
        hiddenField("nameKey", text()),
        optionalField("requires", "Available when (flags, prefix ! to negate)", multi("flags")),
        field("objectives", "Objectives (done when the flags are set)",
              list(object({field("id", "Id", text()), field("requires", "Done when", multi("flags"))}))),
        optionalField("rewards", "Rewards",
                      object({optionalField("money", "Money", integer(0, 999999)),
                              optionalField("items", "Items", list(object({field("item", "Item", ref("items")), optionalField("quantity", "Quantity", integer(1, 999))}))),
                              optionalField("flags", "Flags set", multi("flags"))})),
    });
}

NodePtr shopSchema() {
    return object({
        readOnlyField("id", "Id", text()),
        hiddenField("nameKey", text()),
        field("stock", "Stock", list(object({field("item", "Item", ref("items")), optionalField("price", "Price (default: item price)", integer(1, 999999))}))),
    });
}

NodePtr mapSchema() {
    return object({
        readOnlyField("id", "Id", text()),
        hiddenField("nameKey", text()),
    });
}

NodePtr gameSchema() {
    return object({
        field("maxPartySize", "Party size", integer(1, 12)),
        field("maxMoves", "Moves per Pokémon", integer(1, 8)),
        field("maxItemStack", "Max stack of an item", integer(1, 999)),
        field("pcBoxCount", "PC boxes", integer(1, 100)),
        field("pcBoxSize", "Pokémon per PC box", integer(1, 100)),
        field("maxIv", "Max IV", integer(1, 255)),
        field("maxEvPerStat", "Max EV per stat", integer(1, 255)),
        field("maxEvTotal", "Max EV total", integer(1, 9999)),
        field("natureIncreasePercent", "Nature increase %", integer(0, 200)),
        field("natureDecreasePercent", "Nature decrease % (90 = -10%)", integer(0, 200)),
        field("baseFriendship", "Starting friendship", integer(0, 255)),
        optionalField("defaultHatchSteps", "Default steps to hatch an egg", integer(1, 1000000)),
        optionalField("eggCheckSteps", "Day care: steps between egg checks", integer(1, 1000000)),
        optionalField("eggSameSpeciesPercent", "Day care: egg chance, same species %", integer(0, 100)),
        optionalField("eggDifferentSpeciesPercent", "Day care: egg chance, other species %", integer(0, 100)),
        optionalField("eggInheritedIvs", "Egg: IVs inherited from the parents", integer(0, 6)),
        optionalField("friendshipOnLevelUp", "Friendship gained on level up (first tier whose limit is above)",
                      list(object({field("below", "Friendship below", integer(1, 256)), field("gain", "Gain", integer(-255, 255))}))),
        optionalField("friendshipOnLevelUpOtherwise", "Friendship gained on level up otherwise", integer(-255, 255)),
        optionalField("friendshipOnFaint", "Friendship change when fainting", integer(-255, 255)),
        optionalField("friendshipOnHatch", "Friendship of a hatched Pokémon (at least)", integer(0, 255)),
        optionalField("hallOfFameMoney", "Hall of Fame: money", integer(0, 100000000)),
        optionalField("hallOfFameBadge", "Hall of Fame: badge id", text()),
        optionalField("dayCareCapacity", "Day care: Pokémon it holds", integer(1, 100)),
        optionalField("baseObedienceLevel", "Obedience level at the start", integer(1, 1000)),
        optionalField("statBaseMultiplier", "Stats: base stat multiplier", integer(1, 100)),
        optionalField("statEvDivisor", "Stats: EV divisor", integer(1, 1000)),
        optionalField("statLevelDivisor", "Stats: level divisor", integer(1, 10000)),
        optionalField("hpLevelBonus", "Stats: HP bonus added to the level", integer(0, 1000)),
        optionalField("statFlatBonus", "Stats: flat bonus (not HP)", integer(0, 1000)),
        optionalField("shinyOdds", "Shiny odds, 1 in N (0 = never)", integer(0, 1000000)),
        field("maxLevel", "Max Pokémon level", integer(1, kMaxLevelField)),
    });
}

NodePtr battleSchema() {
    return object({
        field("stabMultiplier", "STAB multiplier", number(1, 5)),
        field("criticalMultiplier", "Critical multiplier", number(1, 5)),
        field("criticalStageDenominators", "Critical chance 1 in ... per stage", list(integer(1, 100), ListLayout::Inline)),
        field("randomDamageMinPercent", "Random damage min %", integer(1, 100)),
        field("randomDamageMaxPercent", "Random damage max %", integer(1, 100)),
        field("burnAttackMultiplier", "Burn attack multiplier", number(0, 1)),
        field("statStageLimit", "Stat stage limit", integer(1, 12)),
        field("paralysisFullParalysisPercent", "Full paralysis %", integer(0, 100)),
        field("thawPercent", "Thaw chance %", integer(0, 100)),
        field("sleepMinTurns", "Sleep min turns", integer(1, 20)),
        field("sleepMaxTurns", "Sleep max turns", integer(1, 20)),
        field("burnDamageDenominator", "Burn damage 1/N", integer(1, 100)),
        field("poisonDamageDenominator", "Poison damage 1/N", integer(1, 100)),
        field("badPoisonDamageDenominator", "Bad poison damage 1/N", integer(1, 100)),
        field("catchSleepFreezeBonus", "Catch bonus: sleep or freeze", number(1, 10)),
        field("catchOtherStatusBonus", "Catch bonus: other status", number(1, 10)),
        field("struggleMove", "Move used with no PP", ref("moves")),
        field("aiSwitchThreatMultiplier", "AI switch threat multiplier", number(0, 10)),
        field("aiSwitchChancePercent", "AI switch chance %", integer(0, 100)),
        field("aiHealBelowPercent", "AI heals below HP %", integer(0, 100)),
        field("activePerSide", "Active Pokémon per side", integer(1, 3)),
        field("spreadDamageMultiplier", "Spread damage multiplier", number(0, 1)),
        optionalField("trapDamageDenominator", "Trap: damage is 1/N of max HP", integer(1, 100)),
        optionalField("infatuationImmobilizePercent", "Infatuation: chance to be immobilized %", integer(0, 100)),
        optionalField("confusionMinTurns", "Confusion min turns", integer(1, 20)),
        optionalField("confusionMaxTurns", "Confusion max turns", integer(1, 20)),
        optionalField("confusionSelfHitPercent", "Confused: chance to hurt itself %", integer(0, 100)),
        optionalField("confusionSelfHitPower", "Confused: self-hit power", integer(1, 250)),
        optionalField("customStatuses", "Statuses added by code (ids; behaviour registered with statusEffects().add)", list(text(), ListLayout::Rows)),
        optionalField("experienceDivisor", "Experience: divisor", integer(1, 1000000)),
        optionalField("trainerExperiencePercent", "Experience: % against trainers", integer(1, 10000)),
        optionalField("catchShakes", "Catch: shakes needed", integer(1, 10)),
        optionalField("catchGuaranteedAbove", "Catch: always caught above this value", integer(1, 1000000)),
        optionalField("catchShakeNumerator", "Catch: shake numerator", number(1, 100000000)),
        optionalField("catchShakeDenominator", "Catch: shake denominator", number(1, 100000000)),
        optionalField("catchRollRange", "Catch: roll range", integer(1, 1000000)),
        optionalField("escapeSpeedFactor", "Escape: speed factor", integer(1, 10000)),
        optionalField("escapeAttemptBonus", "Escape: bonus per attempt", integer(0, 10000)),
        optionalField("escapeRollRange", "Escape: roll range", integer(1, 1000000)),
        field("weathers", "Weathers",
              map({}, object({field("turns", "Turns (0 = permanent)", integer(0, 99)),
                              optionalField("residualDenominator", "Damage 1/N per turn", integer(1, 100)),
                              optionalField("damageMultipliers", "Damage multipliers", map("types", number(0, 10))),
                              optionalField("immuneTypes", "Immune types", multi("types"))}))),
        optionalField("terrains", "Terrains",
                      map({}, object({optionalField("turns", "Turns", integer(1, 99)),
                                      optionalField("healDenominator", "Heal 1/N per turn", integer(1, 100)),
                                      optionalField("damageMultipliers", "Damage multipliers", map("types", number(0, 10))),
                                      optionalField("blockedStatuses", "Blocked statuses", multi("statuses"))}))),
        optionalField("groundedExceptType", "Type that is not grounded", ref("types")),
        field("statusImmunities", "Types immune to a status", map("statuses", list(ref("types"), ListLayout::Rows))),
    });
}

NodePtr worldSchema() {
    return object({
        field("startMap", "Start map", ref("maps")),
        field("startX", "Start x", integer(0, 511)),
        field("startY", "Start y", integer(0, 511)),
        field("sellPercent", "Sell price % of buy price", integer(0, 100)),
        optionalField("defeat", "When the player loses",
                      object({field("moneyLossPercent", "Money lost %", integer(0, 100)),
                              field("moneyLossMax", "Money lost at most", integer(0, 999999)),
                              field("returnTo", "Return to", choice({"lastCenter", "start", "building"})),
                              optionalField("building", "Building (when returning to a building)", ref("buildings"))})),
        optionalField("flyPoints", "Where Fly lands (visited maps)",
                      list(object({field("map", "Map", ref("maps")), field("x", "x", integer(0, 511)), field("y", "y", integer(0, 511))}))),
        optionalField("encounterGroups", "Wild group sizes per terrain (weighted; default: one)",
                      map("encounterKinds", list(object({field("size", "Pokémon in the group", integer(1, 6)),
                                                         field("weight", "Weight", integer(1, 999))})))),
        optionalField("clock", "Game clock",
                      object({field("startHour", "Hour of a new game", integer(0, 23)),
                              field("gameSecondsPerSecond", "Game seconds per real second", integer(1, 86400))})),
        field("buildingKinds", "Building kinds", list(text(), ListLayout::Rows)),
        field("flags", "Story flags", list(text(), ListLayout::Rows)),
        field("timeOfDay", "Periods of the day",
              list(object({field("id", "Id", text()), field("from", "From hour", integer(0, 23)), field("to", "To hour", integer(1, 24))}))),
        field("tiles", "Tile types",
              list(object({field("id", "Id", text()), field("symbol", "Symbol", text(true)),
                           field("kind", "Kind", choice({"walkable", "blocked", "water", "air", "breakable"})),
                           optionalField("encounter", "Encounter terrain", text()), optionalField("encounterChance", "Encounter %", integer(1, 100)),
                           optionalField("requiresMove", "Needs field move", ref("moves")), optionalField("breakWith", "Broken with", ref("moves")),
                           optionalField("becomes", "Becomes", ref("tileIds"))}),
                   ListLayout::Cards)),
    });
}

NodePtr naturesSchema() {
    return object({field("natures", "Natures",
                         list(object({field("id", "Id", text()), optionalField("increase", "Raises", statChoice()),
                                      optionalField("decrease", "Lowers", statChoice())})))});
}

NodePtr growthSchema() {
    return object({field("growthRates", "Growth rates",
                         list(object({field("id", "Id", text()), field("exp", "Experience needed per level (level 1 first)", list(integer(0, 99999999), ListLayout::Inline))}),
                              ListLayout::Cards))});
}

std::vector<Category> build() {
    std::vector<Category> all;
    all.push_back(entities("species", "Pokémon", "Pokémon", "Pokémon", "species", speciesSchema(),
                           {{"Name", "species.{id}", ""}, {"Description", "species_description.{id}", ""}}));
    all.push_back(entities("moves", "Moves", "Pokémon", "move", "moves", moveSchema(), {{"Name", "move.{id}", ""}}));
    all.push_back(entities("abilities", "Abilities", "Pokémon", "ability", "abilities", abilitySchema(),
                           {{"Name", "ability.{id}", ""}, {"Description", "ability_description.{id}", ""}}));
    all.push_back(entities("items", "Items", "Pokémon", "item", "items", itemSchema(), {{"Name", "item.{id}", ""}}));
    all.push_back(entities("trainers", "Trainers", "People", "trainer", "trainers", trainerSchema(),
                           {{"Name", "trainer.name.{id}", ""},
                            {"Dialogue: before the battle", "trainer.dialogue.{id}.intro", "dialogue/intro"},
                            {"Dialogue: when defeated", "trainer.dialogue.{id}.defeat", "dialogue/defeat"},
                            {"Dialogue: when victorious", "trainer.dialogue.{id}.victory", "dialogue/victory"}},
                           "trainer.name.{id}"));
    all.push_back(entities("quests", "Quests", "World", "quest", "quests", questSchema(),
                           {{"Name", "{nameKey}", ""}, {"Description", "quest.description.{id}", ""}}, "quest.name.{id}"));
    all.push_back(entities("shops", "Shops", "World", "shop", "shops", shopSchema(), {{"Name", "{nameKey}", ""}}, "shop.name.{id}"));
    {
        Category buildings = entities("buildings", "Buildings", "World", "building", "buildings", buildingSchema(),
                                      {{"Name", "{nameKey}", ""}}, "building.name.{id}");
        buildings.hasInterior = true;
        all.push_back(std::move(buildings));
    }
    {
        Category maps = entities("maps", "Maps", "World", "map", "maps", mapSchema(), {{"Name", "{nameKey}", ""}}, "map.name.{id}");
        maps.kind = PageKind::Maps;
        all.push_back(std::move(maps));
    }
    all.push_back(settings("world", "World", "config/world.json", worldSchema()));
    all.push_back(settings("newgame", "New game", "config/newgame.json", newGameSchema()));
    all.push_back(settings("game", "Game limits", "config/game.json", gameSchema()));
    all.push_back(settings("battle", "Battle rules", "config/battle.json", battleSchema()));
    all.push_back(settings("natures", "Natures", "config/natures.json", naturesSchema()));
    all.push_back(settings("growth", "Growth rates", "config/growth_rates.json", growthSchema()));
    {
        Category types;
        types.id = "types";
        types.title = "Types";
        types.group = "Rules and settings";
        types.kind = PageKind::Types;
        types.file = "config/types.json";
        all.push_back(std::move(types));
    }
    {
        Category texts;
        texts.id = "texts";
        texts.title = "Texts and languages";
        texts.group = "Texts";
        texts.kind = PageKind::Texts;
        all.push_back(std::move(texts));
    }
    {
        Category raw;
        raw.id = "raw";
        raw.title = "Raw JSON files";
        raw.group = "Advanced";
        raw.kind = PageKind::Raw;
        all.push_back(std::move(raw));
    }
    return all;
}

}

const std::vector<Category>& categories() {
    static const std::vector<Category> all = build();
    return all;
}

const Category* findCategory(std::string_view id) {
    for (const auto& c : categories())
        if (c.id == id) return &c;
    return nullptr;
}

std::string expandPath(const std::string& pattern, const std::string& id, const std::string& nameKey) {
    std::string result = pattern;
    auto replace = [&](const std::string& token, const std::string& value) {
        for (std::size_t pos = result.find(token); pos != std::string::npos; pos = result.find(token, pos + value.size()))
            result.replace(pos, token.size(), value);
    };
    replace("{id}", id);
    replace("{nameKey}", nameKey);
    return result;
}

}
