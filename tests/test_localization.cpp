#include <catch2/catch_test_macros.hpp>

#include "MemoryResourceProvider.hpp"
#include "Components.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;

namespace {
std::unique_ptr<ILocalizationService> make(const MemoryResourceProvider& mem,
                                           std::string defaultLanguage = "en") {
    return createLocalizationService(*core::createJsonService(), mem, std::move(defaultLanguage));
}

MemoryResourceProvider twoLanguages() {
    MemoryResourceProvider mem;
    mem.files["locales/en.json"] =
        R"({"name":"English","texts":{"battle":{"hit":"{pokemon} used {move}!","only_en":"only"},"plain":"hello"}})";
    mem.files["locales/es.json"] =
        R"({"name":"Spanish","texts":{"battle":{"hit":"[es] {pokemon} used {move}!"},"plain":"[es] hello"}})";
    return mem;
}
}

TEST_CASE("languages and names are discovered", "[localization]") {
    auto loc = make(twoLanguages());
    CHECK(loc->languages() == std::vector<std::string>{"en", "es"});
    CHECK(loc->languageName("es") == "Spanish");
    CHECK(loc->language() == "en");
    CHECK_THROWS_AS(loc->languageName("xx"), DataError);
    CHECK_THROWS_AS(loc->setLanguage("xx"), DataError);
}

TEST_CASE("text lookup, parameters and fallbacks", "[localization]") {
    auto loc = make(twoLanguages());
    CHECK(loc->text("plain") == "hello");
    CHECK(loc->text("battle.hit", {{"pokemon", "Pikachu"}, {"move", "Bite"}}) == "Pikachu used Bite!");
    CHECK(loc->text("battle.hit", {{"pokemon", "Pikachu"}}) == "Pikachu used {move}!");

    loc->setLanguage("es");
    CHECK(loc->language() == "es");
    CHECK(loc->text("plain") == "[es] hello");
    CHECK(loc->text("battle.hit", {{"pokemon", "Pikachu"}, {"move", "Bite"}}) == "[es] Pikachu used Bite!");
    CHECK(loc->text("battle.only_en") == "only");
    CHECK(loc->text("no.such.key") == "no.such.key");
    CHECK(loc->has("battle.only_en"));
    CHECK_FALSE(loc->has("no.such.key"));
}

TEST_CASE("invalid locale files are rejected", "[localization]") {
    SECTION("missing default language") {
        MemoryResourceProvider mem;
        mem.files["locales/es.json"] = R"({"texts":{}})";
        CHECK_THROWS_AS(make(mem), DataError);
    }
    SECTION("malformed json") {
        MemoryResourceProvider mem;
        mem.files["locales/en.json"] = "{ nope";
        CHECK_THROWS_AS(make(mem), DataError);
    }
    SECTION("non string leaf") {
        MemoryResourceProvider mem;
        mem.files["locales/en.json"] = R"({"texts":{"a":5}})";
        CHECK_THROWS_AS(make(mem), DataError);
    }
}

TEST_CASE("every shipped locale covers all game data", "[localization]") {
    auto game = createGameContext();
    auto& loc = game->localization();
    auto& data = game->data();

    for (const auto& language : loc.languages()) {
        loc.setLanguage(language);
        INFO("language " << language);
        auto cover = [&](std::string_view prefix, std::string_view id) {
            INFO(prefix << id);
            CHECK(loc.has(std::string(prefix) + std::string(id)));
        };
        for (std::string_view id : {"physical", "special"}) cover("move_category.", id);
        for (std::string_view id : {"foe", "ally"}) cover("battle.team.", id);
        for (const auto& id : data.types().ids()) cover("type.", id);
        for (const auto& n : data.natures()) cover("nature.", n.id);
        for (const auto& s : data.allSpecies()) cover("species.", s.id);
        for (const auto& i : data.allItems()) cover("item.", i.id);
        for (const auto& m : data.allMoves()) cover("move.", m.id);
        for (std::string_view id : {"medicine", "ball", "machine", "hiddenMachine", "evolution", "battle", "berry", "key", "misc"})
            cover("category.", id);
        for (std::string_view id : {"hp_restored", "status_cured", "revived", "pp_restored", "pp_restored_all",
                               "level_up", "move_learned", "wants_to_learn", "evolved", "ev_gained", "pp_raised", "no_effect", "not_in_bag"})
            cover("message.item.", id);
        for (const auto& t : data.allTrainers()) {
            cover("trainer_class.", t.trainerClass);
            INFO(t.nameKey);
            CHECK(loc.has(t.nameKey));
            for (const auto& [line, key] : t.dialogue) {
                INFO(key);
                CHECK(loc.has(key));
            }
        }
        for (std::string_view id : {"ability_activated", "ability_blocked", "transformed", "move_copied", "screen_ended", "screen_up", "charging", "immobilized_by_love", "in_love", "infatuated", "trap_damage", "trap_ended", "trapped", "confused", "confusion_ended", "confusion_inflicted", "hurt_itself", "one_hit_ko", "protect_failed", "protect_up", "protected", "ability_immune", "asleep", "ball_shakes", "ball_thrown", "battle_lost", "battle_won", "broke_free", "cannot_escape", "caught", "critical", "damage", "drained", "exp_gained", "fainted", "flinched", "frozen_solid", "full_paralysis", "held_item_heal", "held_item_used", "hit_count", "hp_restored", "item_used", "level_up", "missed", "money_gained", "move_learned", "move_used", "no_effect", "no_moves_left", "not_very_effective", "ran_away", "recoil", "residual_damage", "revived", "send_out", "sent_to_pc", "start_trainer", "start_wild", "stat_cant_go_higher", "stat_cant_go_lower", "stat_fell", "stat_fell_sharply", "stat_rose", "stat_rose_sharply", "status_cured", "status_failed", "status_inflicted", "super_effective", "switch_out", "thawed", "wants_to_learn", "form_changed", "held_item_survived", "held_item_recoil", "held_item_contact", "terrain_started", "terrain_ended", "terrain_heal", "terrain_blocked", "weather_damage", "weather_ended", "weather_started", "woke_up"})
            cover("battle.", id);
        for (std::string_view id : {"foe", "ally"}) cover("battle.subject.", id);
        for (const auto& w : data.battleConfig().weathers) cover("weather.", w.id);
        for (const auto& t : data.battleConfig().terrains) cover("terrain.", t.id);
        for (const auto& a : data.allAbilities()) {
            cover("ability.", a.id);
            cover("ability_description.", a.id);
        }
        for (const auto& m : data.allMaps()) {
            INFO(m.nameKey);
            CHECK(loc.has(m.nameKey));
        }
        for (const auto& m : data.allMaps())
            for (const auto& talker : m.talkers) {
                INFO(talker.textKey);
                CHECK(loc.has(talker.textKey));
            }
        for (const auto& quest : data.allQuests()) {
            INFO(quest.id);
            CHECK(loc.has(quest.nameKey));
            CHECK(loc.has(quest.descriptionKey));
            for (const auto& objective : quest.objectives) CHECK(loc.has(objective.textKey));
        }
        for (const auto& b : data.allBuildings()) {
            INFO(b.nameKey);
            CHECK(loc.has(b.nameKey));
        }
        for (const auto& shop : data.allShops()) {
            INFO(shop.nameKey);
            CHECK(loc.has(shop.nameKey));
        }
        for (const auto& kind : data.worldConfig().buildingKinds) cover("building_kind.", kind);
        for (const auto& tile : data.worldConfig().tiles) cover("tile.", tile.id);
        for (const auto& period : data.worldConfig().timeOfDay) cover("time_of_day.", period.id);
        for (std::string_view id : {"male", "female", "genderless"}) cover("gender.", id);
        for (std::size_t i = 0; i < kStatCount; ++i) cover("stat.", std::string(statId(static_cast<Stat>(i))));
        for (std::size_t i = 0; i < kStageStatCount; ++i)
            cover("stat.", std::string(stageStatId(static_cast<StageStat>(i))));
        for (std::string_view id : {"burn", "freeze", "paralysis", "poison", "badPoison", "sleep"})
            cover("status.", id);
    }
}
