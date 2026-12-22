#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <filesystem>
#include <fstream>

#include "MemoryResourceProvider.hpp"
#include "Components.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"
#include <chrono>
#include <thread>

#include "pokelib/events/StandardEvents.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

std::unique_ptr<IGameContext> contextWith(const std::string& name,
                                          const std::map<std::string, std::string>& files) {
    const auto dir = std::filesystem::temp_directory_path() / ("pokelib_rules_" + name);
    std::filesystem::remove_all(dir);
    for (const auto& [path, content] : files) {
        std::filesystem::create_directories((dir / path).parent_path());
        std::ofstream(dir / path) << content;
    }
    GameOptions options;
    options.dataOverrideDirectory = dir;
    options.randomSeed = 5;
    return createGameContext(options);
}

std::unique_ptr<IDataRepository> load(const MemoryResourceProvider& res) {
    return createDataRepository(*core::createJsonService(), res);
}

class TaggedEvent final : public IGameEvent {
public:
    TaggedEvent(std::string id, int& runs, std::string& subject) : id_(std::move(id)), runs_(runs), subject_(subject) {}
    std::string id() const override { return id_; }
    void run(EventContext& context) override {
        ++runs_;
        subject_ = context.subject;
    }

private:
    std::string id_;
    int& runs_;
    std::string& subject_;
};

class RichStart final : public IGameEvent {
public:
    std::string id() const override { return NewGameEvent::kId; }
    void run(EventContext& context) override { context.player.addMoney(777); }
};

class FreeDefeat final : public IGameEvent {
public:
    std::string id() const override { return DefeatEvent::kId; }
    void run(EventContext& context) override { context.player.addMoney(5); }
};

}

TEST_CASE("the standard events are registered by the game context", "[rules]") {
    auto game = createGameContext();
    for (const char* id : {
        HealPartyEvent::kId,
        NewGameEvent::kId,
        DefeatEvent::kId,
        VictoryEvent::kId,
        HallOfFameEvent::kId,
        WildVictoryEvent::kId,
        CaughtEvent::kId,
        FledEvent::kId,
        LevelUpEvent::kId,
        StepTakenEvent::kId,
        PokemonFaintedEvent::kId,
        EvolutionEvent::kId,
        MapEnterEvent::kId,
        MapExitEvent::kId,
        BuildingEnterEvent::kId,
        BuildingExitEvent::kId,
        TalkEvent::kId,
        ItemFoundEvent::kId,
        ShinyFoundEvent::kId,
        ShopBoughtEvent::kId,
        ShopSoldEvent::kId,
        QuestStartedEvent::kId,
        QuestCompletedEvent::kId,
        TradeCompletedEvent::kId,
        TimeOfDayChangedEvent::kId,
        MoveLearnRequestedEvent::kId,
        GameLoadedEvent::kId,
        GameSavedEvent::kId,
        StoryFlagSetEvent::kId,
        FieldMoveUsedEvent::kId,
        FlyToEvent::kId,
        PcDepositEvent::kId,
        PcWithdrawEvent::kId,
        PcOpenedEvent::kId,
        PokemonReceivedEvent::kId,
        StarterChosenEvent::kId,
        ItemUsedEvent::kId,
        EggHatchedEvent::kId,
        CenterHealedEvent::kId,
        BadgeEarnedEvent::kId,
        TrainerChallengedEvent::kId,
        LevelCapReachedEvent::kId,
        FriendshipChangedEvent::kId,
        GameWonEvent::kId})
        CHECK(game->events().has(id));
    CHECK(game->events().textKey("heal_party") == "event.heal_party");
    CHECK(game->localization().has("event.heal_party"));
    CHECK(game->localization().has("event.hall_of_fame"));
    CHECK(game->events().missing().empty());
}

TEST_CASE("the heal event restores the party", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.receivePokemon(game->pokemonFactory().create("pikachu", 5));
    player.partyMember(0).takeDamage(3);
    REQUIRE(player.party()[0].hp() < player.party()[0].maxHp());
    game->events().run(player, "heal_party");
    CHECK(player.party()[0].hp() == player.party()[0].maxHp());
    CHECK(game->events().hasRun(player, "heal_party"));
}

TEST_CASE("the hall of fame event makes the player the champion", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    game->events().run(state.player(), "hall_of_fame");
    CHECK(state.player().hasBadge("champion"));
    CHECK(state.player().hasFlag("hall_of_fame"));
    CHECK(state.player().money() == 20000);
}

TEST_CASE("a standard event is replaced with the game context", "[rules]") {
    auto game = createGameContext();
    int runs = 0;
    std::string subject;
    CHECK_THROWS_AS(game->events().add(std::make_unique<TaggedEvent>("heal_party", runs, subject)), WorldError);
    game->events().replace(std::make_unique<TaggedEvent>("heal_party", runs, subject));
    GameState state = game->newGame("player", "Red");
    game->events().run(state.player(), "heal_party");
    CHECK(runs == 1);
    game->events().run(state.player(), "heal_party", "someone");
    CHECK(runs == 2);
    CHECK(subject == "someone");
    CHECK_THROWS_AS(game->events().replace(nullptr), WorldError);
}

TEST_CASE("the new game and defeat events can be rewritten", "[rules]") {
    auto game = createGameContext();
    game->events().replace(std::make_unique<RichStart>());
    GameState state = game->newGame("player", "Red");
    CHECK(state.player().money() == 777);
    CHECK(state.player().party().empty());

    game->events().replace(std::make_unique<FreeDefeat>());
    const auto result = game->defeat().resolve(state.player(), BattleOutcome::Lost);
    REQUIRE(result);
    CHECK(result->moneyLost == 0);
    CHECK(state.player().money() == 782);
    CHECK_FALSE(game->defeat().resolve(state.player(), BattleOutcome::Won));
}

TEST_CASE("winning a trainer battle runs the victory event with the trainer", "[rules]") {
    auto game = createGameContext();
    int runs = 0;
    std::string subject;
    game->events().replace(std::make_unique<TaggedEvent>("victory", runs, subject));
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.receivePokemon(game->pokemonFactory().create("charizard", 60));
    player.setLocation(Location{"route_1", {20, 9}, {}, {}, {}});
    class First final : public IBattleController {
    public:
        BattleAction chooseAction(const Battle&) override { return BattleAction::fight(0); }
        std::size_t chooseSwitch(const Battle&) override { return 0; }
    } controller;
    CHECK(game->trainerEncounters().challenge(player, "youngster_joey", controller) == BattleOutcome::Won);
    CHECK(runs == 1);
    CHECK(subject == "youngster_joey");
}

TEST_CASE("a new game comes from the configuration", "[rules]") {
    auto plain = createGameContext();
    GameState empty = plain->newGame("player", "Red");
    CHECK(empty.player().party().empty());
    CHECK(empty.player().money() == 0);

    auto game = contextWith("newgame", {{"config/newgame.json", R"({
      "party": [ { "species": "pikachu", "level": 7 } ],
      "bag": { "potion": 3 },
      "money": 250,
      "flags": [ "has_starter" ],
      "map": "marlow", "x": 5, "y": 6,
      "facing": "right"
    })"}});
    GameState state = game->newGame("player", "Red");
    const Player& player = state.player();
    REQUIRE(player.party().size() == 1);
    CHECK(player.party()[0].species().id == "pikachu");
    CHECK(player.party()[0].level() == 7);
    CHECK(player.bag().count("potion") == 3);
    CHECK(player.money() == 250);
    CHECK(player.hasFlag("has_starter"));
    CHECK(player.location().mapId == "marlow");
    CHECK(player.location().position == Position{5, 6});
    CHECK(player.facing() == Direction::Right);
}

TEST_CASE("the new game configuration is validated", "[rules]") {
    const auto mem = MemoryResourceProvider::fromEmbedded();
    const auto fail = [&](const std::string& file, const std::string& expected) {
        auto bad = mem;
        bad.files["config/newgame.json"] = file;
        CHECK_THROWS_WITH(load(bad), ContainsSubstring(expected));
    };
    fail(R"({"party":[{"species":"nope","level":5}]})", "unknown species 'nope'");
    fail(R"({"bag":{"nope":1}})", "unknown item 'nope'");
    fail(R"({"bag":{"potion":0}})", "invalid quantity");
    fail(R"({"money":-1})", "must not be negative");
    fail(R"({"flags":["nope"]})", "unknown flag 'nope'");
    fail(R"({"map":"nope","x":0,"y":0})", "unknown start map");
    fail(R"({"map":"marlow","x":999,"y":0})", "out of bounds");
    fail(R"({"facing":"sideways"})", "unknown facing");
    std::string big = R"({"party":[)";
    for (int i = 0; i < 7; ++i) big += std::string(i ? "," : "") + R"({"species":"pikachu","level":5})";
    fail(big + "]}", "larger than 6");
}

namespace {

struct Recorder {
    int runs = 0;
    std::string subject;
};

void record(IGameContext& game, const char* id, Recorder& recorder) {
    game.events().replace(std::make_unique<TaggedEvent>(id, recorder.runs, recorder.subject));
}

}

TEST_CASE("the battle outcome events carry the foe species", "[rules]") {
    auto game = createGameContext();
    Recorder won, caught, fled;
    record(*game, "wild_victory", won);
    record(*game, "caught", caught);
    record(*game, "fled", fled);
    GameState state = game->newGame("player", "Red");
    std::vector<Pokemon> foes;
    foes.push_back(game->pokemonFactory().create("rattata", 3));

    game->exploration().finishWild(state.player(), BattleOutcome::Won, foes);
    game->exploration().finishWild(state.player(), BattleOutcome::Caught, foes);
    game->exploration().finishWild(state.player(), BattleOutcome::Escaped, foes);
    game->exploration().finishWild(state.player(), BattleOutcome::Lost, foes);
    CHECK(won.runs == 1);
    CHECK(caught.runs == 1);
    CHECK(fled.runs == 1);
    CHECK(won.subject == "rattata");
    CHECK(caught.subject == "rattata");
}

TEST_CASE("a wild session runs the outcome event on its own", "[rules]") {
    auto game = createGameContext();
    Recorder won;
    record(*game, "wild_victory", won);
    GameState state = game->newGame("player", "Red");
    state.player().receivePokemon(game->pokemonFactory().create("charizard", 50));
    std::vector<Pokemon> foes;
    foes.push_back(game->pokemonFactory().create("rattata", 3));
    auto session = game->battleSessions().wild(state.player(), std::move(foes));
    bool done = false;
    for (int i = 0; i < 20000 && !done; ++i) {
        if (const auto update = session->poll()) {
            if (std::holds_alternative<BattlePrompt>(*update)) session->answer(BattleAction::fight(0));
            if (std::holds_alternative<BattleFinished>(*update)) done = true;
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }
    REQUIRE(done);
    CHECK(won.runs == 1);
    CHECK(won.subject == "rattata");
}

TEST_CASE("a level gained in battle runs the level up event", "[rules]") {
    auto game = createGameContext();
    Recorder up;
    record(*game, "level_up", up);
    GameState state = game->newGame("player", "Red");
    PokemonSpec spec;
    spec.speciesId = "charizard";
    spec.level = 50;
    state.player().receivePokemon(game->pokemonFactory().create(spec));
    Pokemon& lead = state.player().partyMember(0);
    const int missing = lead.experienceForNextLevel();
    REQUIRE(missing > 0);
    lead.gainExperience(missing - 1);
    class First final : public IBattleController {
    public:
        BattleAction chooseAction(const Battle&) override { return BattleAction::fight(0); }
        std::size_t chooseSwitch(const Battle&) override { return 0; }
    } controller;
    std::vector<Pokemon> foes;
    foes.push_back(game->pokemonFactory().create("rattata", 20));
    game->battleEngine().run(game->exploration().wildBattle(state.player(), std::move(foes)), controller);
    CHECK(up.runs >= 1);
    CHECK(up.subject == "charizard");
}

TEST_CASE("walking runs step_taken and entering a building runs map_enter", "[rules]") {
    auto game = createGameContext();
    Recorder steps, maps, exits;
    record(*game, "map_exit", exits);
    record(*game, "step_taken", steps);
    record(*game, "map_enter", maps);
    GameState state = game->newGame("player", "Red");
    const BuildingPlacement& house = game->data().map("dawnbrook").buildings[0];
    state.player().setLocation(Location{"dawnbrook", {house.door.x, house.door.y + 1}, {}, {}, {}});

    const StepResult in = game->exploration().step(state, Direction::Up);
    REQUIRE(in.outcome == StepOutcome::EnteredBuilding);
    CHECK(maps.runs == 1);
    CHECK(maps.subject == state.player().location().mapId);
    CHECK(exits.runs == 1);
    CHECK(exits.subject == "dawnbrook");
    CHECK(steps.runs == 0);

    const StepResult out = game->exploration().step(state, Direction::Down);
    REQUIRE(out.outcome == StepOutcome::LeftBuilding);
    CHECK(maps.runs == 2);
    CHECK(maps.subject == "dawnbrook");

    state.player().setLocation(Location{"dawnbrook", {16, 12}, {}, {}, {}});
    const StepResult walk = game->exploration().step(state, Direction::Left);
    REQUIRE(walk.moved());
    CHECK(steps.runs == 1);
    CHECK(steps.subject == "dawnbrook");
    CHECK(maps.runs == 2);
}

TEST_CASE("the hall of fame awards the champion badge once and announces it", "[rules]") {
    auto game = createGameContext();
    Recorder badge;
    record(*game, "badge_earned", badge);
    GameState state = game->newGame("player", "Red");
    game->events().run(state.player(), "hall_of_fame");
    game->events().run(state.player(), "hall_of_fame");
    CHECK(badge.runs == 1);
    CHECK(badge.subject == "champion");
}

TEST_CASE("completing a quest runs the quest event", "[rules]") {
    auto game = createGameContext();
    Recorder done;
    record(*game, "quest_completed", done);
    GameState state = game->newGame("player", "Red");
    game->quests().advance(state.player());
    for (const char* flag : {"has_starter", "met_rival", "beat_flint"}) game->story().set(state.player(), flag);
    game->quests().advance(state.player());
    CHECK(done.runs == 1);
    CHECK(done.subject == "first_steps");
}

TEST_CASE("entering and leaving a building runs the building events", "[rules]") {
    auto game = createGameContext();
    Recorder in, out;
    record(*game, "building_enter", in);
    record(*game, "building_exit", out);
    GameState state = game->newGame("player", "Red");
    const BuildingPlacement& house = game->data().map("dawnbrook").buildings[0];
    state.player().setLocation(Location{"dawnbrook", {house.door.x, house.door.y + 1}, {}, {}, {}});
    game->exploration().step(state, Direction::Up);
    CHECK(in.runs == 1);
    CHECK(in.subject == house.buildingId);
    game->exploration().step(state, Direction::Down);
    CHECK(out.runs == 1);
    CHECK(out.subject == house.buildingId);
}

TEST_CASE("talking and picking up run their events", "[rules]") {
    auto game = createGameContext();
    Recorder talk, found;
    record(*game, "talk", talk);
    record(*game, "item_found", found);
    GameState state = game->newGame("player", "Red");
    state.player().setLocation(Location{"route_1", {4, 9}, {}, {}, {}});
    state.player().setFacing(Direction::Up);
    CHECK(game->exploration().confirm(state).outcome == ConfirmOutcome::Talk);
    CHECK(talk.runs == 1);
    CHECK(talk.subject == "talk.route_1.hiker");
    state.player().setLocation(Location{"route_1", {2, 3}, {}, {}, {}});
    CHECK(game->exploration().confirm(state).outcome == ConfirmOutcome::Pickup);
    CHECK(found.runs == 1);
    CHECK(found.subject == "potion");
}

TEST_CASE("shopping moves money and items through the shop events", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.addMoney(1000);
    CHECK(game->shops().buy(player, "potion", 1) == TradeResult::NotHere);
    CHECK(player.money() == 1000);
    player.setLocation(Location{"marlow", {21, 20}, {}, {}, {}});
    game->world().enter(player);
    const int price = game->data().item("potion").price;
    REQUIRE(game->shops().buy(player, "potion", 2) == TradeResult::Ok);
    CHECK(player.bag().count("potion") == 2);
    CHECK(player.money() == 1000 - 2 * price);
    REQUIRE(game->shops().sell(player, "potion", 1) == TradeResult::Ok);
    CHECK(player.bag().count("potion") == 1);
    CHECK(player.money() == 1000 - 2 * price + game->shops().sellPrice("potion"));

    Recorder bought;
    record(*game, "shop_bought", bought);
    REQUIRE(game->shops().buy(player, "potion", 1) == TradeResult::Ok);
    CHECK(bought.runs == 1);
    CHECK(bought.subject == "potion");
    CHECK(player.bag().count("potion") == 1);
}

TEST_CASE("starting a quest and trading run their events", "[rules]") {
    auto game = createGameContext();
    Recorder started, traded;
    record(*game, "quest_started", started);
    record(*game, "trade_completed", traded);
    GameState state = game->newGame("player", "Red");
    game->quests().advance(state.player());
    CHECK(started.runs == 1);
    CHECK(started.subject == "first_steps");

    GameState other = game->newGame("other", "Blue");
    state.player().receivePokemon(game->pokemonFactory().create("pikachu", 5));
    other.player().receivePokemon(game->pokemonFactory().create("rattata", 5));
    game->pokemonTrade().trade(state.player(), 0, other.player(), 0);
    CHECK(traded.runs == 2);
    CHECK(traded.subject == "pikachu");
}

TEST_CASE("changing the period of the day runs its event", "[rules]") {
    auto game = createGameContext();
    Recorder changed;
    record(*game, "time_of_day_changed", changed);
    GameState state = game->newGame("player", "Red");
    game->clock().setTime(state, 12, 0);
    const int after = changed.runs;
    game->clock().skipMinutes(state, 1);
    CHECK(changed.runs == after);
    game->clock().setTime(state, 23, 0);
    game->clock().setTime(state, 5, 0);
    CHECK(changed.runs > after);
    CHECK_FALSE(changed.subject.empty());
}

TEST_CASE("a fainted Pokemon of yours runs its event", "[rules]") {
    auto game = createGameContext();
    Recorder fainted;
    record(*game, "pokemon_fainted", fainted);
    GameState state = game->newGame("player", "Red");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 3));
    class First final : public IBattleController {
    public:
        BattleAction chooseAction(const Battle&) override { return BattleAction::fight(0); }
        std::size_t chooseSwitch(const Battle&) override { return 0; }
    } controller;
    std::vector<Pokemon> foes;
    foes.push_back(game->pokemonFactory().create("charizard", 60));
    game->battleEngine().run(game->exploration().wildBattle(state.player(), std::move(foes)), controller);
    CHECK(fainted.runs >= 1);
    CHECK(fainted.subject == "charmander");
}

TEST_CASE("loading a game runs the loaded event", "[rules]") {
    auto game = createGameContext();
    Recorder loaded;
    record(*game, "game_loaded", loaded);
    GameState state = game->newGame("player", "Red");
    const std::string text = game->saveService().serialize(state);
    GameState back = game->saveService().deserializeState(text);
    CHECK(loaded.runs == 1);
    CHECK(back.player().name() == "Red");
}

TEST_CASE("evolving through the service runs the evolution event", "[rules]") {
    auto game = createGameContext();
    Recorder evolved;
    record(*game, "evolution", evolved);
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.receivePokemon(game->pokemonFactory().create("charmander", 5));
    CHECK_FALSE(game->evolutions().pending(player, 0));
    CHECK_FALSE(game->evolutions().evolve(player, 0));
    CHECK(evolved.runs == 0);
    player.receivePokemon(game->pokemonFactory().create("charmander", 20));
    REQUIRE(game->evolutions().pending(player, 1));
    const auto into = game->evolutions().evolve(player, 1);
    REQUIRE(into);
    CHECK(player.party()[1].species().id == *into);
    CHECK(evolved.runs == 1);
    CHECK(evolved.subject == *into);
    CHECK_THROWS_AS(game->evolutions().evolveTo(player, 9, "charizard"), WorldError);
}

TEST_CASE("a trade that evolves a Pokemon runs the evolution event", "[rules]") {
    auto game = createGameContext();
    Recorder evolved;
    record(*game, "evolution", evolved);
    GameState first = game->newGame("first", "A");
    GameState second = game->newGame("second", "B");
    first.player().receivePokemon(game->pokemonFactory().create("kadabra", 20));
    second.player().receivePokemon(game->pokemonFactory().create("pikachu", 10));
    game->pokemonTrade().trade(first.player(), 0, second.player(), 0);
    CHECK(evolved.runs == 1);
    CHECK(evolved.subject == "alakazam");
}

TEST_CASE("an item used on a party member runs the item events", "[rules]") {
    auto game = createGameContext();
    Recorder used, up;
    record(*game, "item_used", used);
    record(*game, "level_up", up);
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.receivePokemon(game->pokemonFactory().create("charmander", 5));
    player.bag().add("rare_candy", 1);
    const ItemUseResult result = game->itemService().useOnParty(player, "rare_candy", 0);
    REQUIRE(result.used);
    CHECK(used.runs == 1);
    CHECK(used.subject == "rare_candy");
    CHECK(up.runs == 1);
    CHECK(up.subject == "charmander");
    CHECK_THROWS_AS(game->itemService().useOnParty(player, "rare_candy", 5), std::out_of_range);
}

TEST_CASE("gifts and starters run their events", "[rules]") {
    auto game = createGameContext();
    Recorder received, starter;
    record(*game, "pokemon_received", received);
    record(*game, "starter_chosen", starter);
    GameState state = game->newGame("player", "Red");
    game->gifts().give(state.player(), game->pokemonFactory().create("eevee", 5));
    CHECK(received.runs == 1);
    CHECK(starter.runs == 0);
    game->gifts().chooseStarter(state.player(), game->pokemonFactory().create("charmander", 5));
    CHECK(received.runs == 2);
    CHECK(starter.runs == 1);
    CHECK(starter.subject == "charmander");
}

TEST_CASE("a new story flag runs its event once", "[rules]") {
    auto game = createGameContext();
    Recorder flagged;
    record(*game, "story_flag_set", flagged);
    GameState state = game->newGame("player", "Red");
    const int before = flagged.runs;
    game->story().set(state.player(), "met_rival");
    CHECK(flagged.runs == before + 1);
    CHECK(flagged.subject == "met_rival");
    game->story().set(state.player(), "met_rival");
    CHECK(flagged.runs == before + 1);
}

TEST_CASE("the PC and egg events hold the storage and hatching logic", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.receivePokemon(game->pokemonFactory().create("pidgey", 10));
    player.receivePokemon(game->pokemonFactory().create("rattata", 10));
    player.setLocation(Location{"marlow", {9, 20}, {}, {}, {}});
    game->world().enter(player);
    REQUIRE(game->center().deposit(player, 1));
    CHECK(player.party().size() == 1);
    REQUIRE(game->center().withdraw(player, 0, 0));
    CHECK(player.party().size() == 2);
    CHECK_FALSE(game->center().withdraw(player, 0, 5));

    Recorder deposit;
    record(*game, "pc_deposit", deposit);
    CHECK_FALSE(game->center().deposit(player, 1));
    CHECK(deposit.runs == 1);
    CHECK(deposit.subject == "rattata");
    CHECK(player.party().size() == 2);

    PokemonSpec motherSpec;
    motherSpec.speciesId = "pikachu";
    motherSpec.level = 20;
    motherSpec.gender = Gender::Female;
    PokemonSpec fatherSpec = motherSpec;
    fatherSpec.gender = Gender::Male;
    player.receivePokemon(game->breeding().makeEgg(player, game->pokemonFactory().create(motherSpec),
                                                  game->pokemonFactory().create(fatherSpec)));
    const std::size_t eggIndex = player.party().size() - 1;
    game->breeding().stepEggs(player, player.party()[eggIndex].eggSteps());
    CHECK_FALSE(player.party()[eggIndex].isEgg());
    CHECK(player.party()[eggIndex].friendship() == 120);
}

TEST_CASE("a field move and flying run their events", "[rules]") {
    auto game = createGameContext();
    Recorder field, entered;
    record(*game, "field_move_used", field);
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    Pokemon swimmer = game->pokemonFactory().create("squirtle", 10);
    REQUIRE(swimmer.learnMove("surf"));
    player.receivePokemon(std::move(swimmer));
    Pokemon flyer = game->pokemonFactory().create("pidgey", 5);
    REQUIRE(flyer.learnMove("fly"));
    player.receivePokemon(std::move(flyer));
    player.setLocation(Location{"dawnbrook", {22, 15}, {}, {}, {}});
    REQUIRE(game->exploration().step(state, Direction::Down).moved());
    CHECK(field.runs == 1);
    CHECK(field.subject == "surf");

    player.markVisited("marlow");
    player.setLocation(Location{"dawnbrook", {16, 12}, {}, {}, {}});
    game->exploration().flyTo(player, "marlow");
    CHECK(player.location().mapId == "marlow");
    CHECK(player.facing() == Direction::Down);
    CHECK_THROWS_AS(game->exploration().flyTo(player, "nowhere"), WorldError);
}

TEST_CASE("saving through the service runs the saved event", "[rules]") {
    auto game = createGameContext();
    Recorder saved;
    record(*game, "game_saved", saved);
    GameState state = game->newGame("player", "Red");
    const auto file = std::filesystem::temp_directory_path() / "pokelib_saved_event.json";
    game->saveService().saveGame(state, file);
    CHECK(saved.runs == 1);
    CHECK(std::filesystem::exists(file));
    std::filesystem::remove(file);
}

TEST_CASE("the standard step event hatches eggs and runs the day care", "[rules]") {
    auto game = createGameContext();
    Recorder hatched;
    record(*game, "egg_hatched", hatched);
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    PokemonSpec motherSpec;
    motherSpec.speciesId = "pikachu";
    motherSpec.level = 20;
    motherSpec.gender = Gender::Female;
    PokemonSpec fatherSpec = motherSpec;
    fatherSpec.gender = Gender::Male;
    player.receivePokemon(game->breeding().makeEgg(player, game->pokemonFactory().create(motherSpec),
                                                  game->pokemonFactory().create(fatherSpec)));
    const int needed = player.party().back().eggSteps();
    for (int i = 0; i < needed; ++i) game->events().run(player, "step_taken", "route_1");
    CHECK(hatched.runs == 1);
    CHECK_FALSE(player.party().back().isEgg());
}

TEST_CASE("the PC, challenge, friendship and level cap events run", "[rules]") {
    auto game = createGameContext();
    Recorder opened, challenged, friendly, capped, won;
    record(*game, "pc_opened", opened);
    record(*game, "trainer_challenged", challenged);
    record(*game, "friendship_changed", friendly);
    record(*game, "level_cap_reached", capped);
    record(*game, "game_won", won);
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    CHECK_THROWS_AS(game->center().openPc(player), WorldError);
    player.setLocation(Location{"marlow", {9, 20}, {}, {}, {}});
    game->world().enter(player);
    game->center().openPc(player);
    CHECK(opened.runs == 1);

    player.receivePokemon(game->pokemonFactory().create("pikachu", 5));
    game->friendship().change(player, 0, 10);
    CHECK(friendly.runs == 1);
    CHECK(friendly.subject == "pikachu");
    CHECK_THROWS_AS(game->friendship().change(player, 7, 1), WorldError);

    const int maxLevel = game->data().gameConfig().maxLevel;
    player.receivePokemon(game->pokemonFactory().create("charmander", maxLevel - 1));
    player.bag().add("rare_candy", 1);
    game->itemService().useOnParty(player, "rare_candy", 1);
    CHECK(capped.runs == 1);
    CHECK(capped.subject == "charmander");

    game->events().run(player, "hall_of_fame");
    CHECK(won.runs == 1);

    GameState other = game->newGame("other", "Blue");
    other.player().receivePokemon(game->pokemonFactory().create("charizard", 60));
    other.player().setLocation(Location{"route_1", {20, 9}, {}, {}, {}});
    class First final : public IBattleController {
    public:
        BattleAction chooseAction(const Battle&) override { return BattleAction::fight(0); }
        std::size_t chooseSwitch(const Battle&) override { return 0; }
    } controller;
    game->trainerEncounters().challenge(other.player(), "youngster_joey", controller);
    CHECK(challenged.runs == 1);
    CHECK(challenged.subject == "youngster_joey");
}

TEST_CASE("a level gained raises friendship and a faint lowers it", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.receivePokemon(game->pokemonFactory().create("charmander", 5));
    const int base = player.party()[0].friendship();
    game->events().run(player, "level_up", "charmander", 0);
    CHECK(player.party()[0].friendship() == base + 5);
    game->events().run(player, "pokemon_fainted", "charmander", 0);
    CHECK(player.party()[0].friendship() == base + 4);
    game->events().run(player, "level_up", "charmander");
    CHECK(player.party()[0].friendship() == base + 4);
}

TEST_CASE("the evolution event registers the new species in the Pokedex", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.receivePokemon(game->pokemonFactory().create("charmander", 20));
    CHECK(player.pokedex().status("charmeleon") != DexStatus::Caught);
    game->evolutions().evolve(player, 0);
    CHECK(player.pokedex().status("charmeleon") == DexStatus::Caught);
}

TEST_CASE("after a won battle the standard events evolve what is ready", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.receivePokemon(game->pokemonFactory().create("charmander", 20));
    REQUIRE(game->evolutions().pending(player, 0));
    game->exploration().finishWild(player, BattleOutcome::Won, {});
    CHECK(player.party()[0].species().id == "charmeleon");
    player.receivePokemon(game->pokemonFactory().create("squirtle", 20));
    game->exploration().finishWild(player, BattleOutcome::Escaped, {});
    CHECK(player.party()[1].species().id == "wartortle");
}

TEST_CASE("the world events turn the player and fix a lost location", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    game->events().run(player, "building_enter", "marlow_center");
    CHECK(player.facing() == Direction::Up);
    game->events().run(player, "building_exit", "marlow_center");
    CHECK(player.facing() == Direction::Down);
    CHECK_THROWS_AS(game->events().run(player, "fly_to", "marlow"), WorldError);

    player.setLocation(Location{"deleted_map", {1, 1}, {}, {}, {}});
    game->events().run(player, "game_loaded");
    CHECK(player.location().mapId == game->data().worldConfig().startMap);
    player.setLocation(Location{"marlow", {5, 5}, {}, {}, {}});
    game->events().run(player, "game_loaded");
    CHECK(player.location().mapId == "marlow");
}

TEST_CASE("the reward events give what the standard game gives", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    game->events().run(player, "starter_chosen", "charmander");
    CHECK(player.hasFlag("has_starter"));
    game->events().run(player, "pokemon_received", "eevee");
    CHECK(player.pokedex().status("eevee") == DexStatus::Caught);
    game->events().run(player, "trade_completed", "abra");
    CHECK(player.pokedex().status("abra") == DexStatus::Caught);

    player.receivePokemon(game->pokemonFactory().create("pidgey", 5));
    player.partyMember(0).takeDamage(3);
    player.setLocation(Location{"marlow", {9, 20}, {}, {}, {}});
    game->world().enter(player);
    game->center().heal(player);
    CHECK(player.party()[0].hp() == player.party()[0].maxHp());
    REQUIRE(player.lastCenter());
}

TEST_CASE("the events without a standard rule do nothing but can be observed", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    const auto flagsBefore = player.flags();
    std::vector<EventNotice> seen;
    const int handle = game->events().addObserver(
        [&](const EventNotice& notice, const Player&) { seen.push_back(notice); });
    for (const char* id : {"map_exit", "talk", "shiny_found", "time_of_day_changed", "move_learn_requested",
                           "game_saved", "story_flag_set", "field_move_used", "item_used", "trainer_challenged",
                           "level_cap_reached", "friendship_changed", "game_won"})
        game->events().run(player, id, "something");
    CHECK(seen.size() == 13);
    CHECK(seen.front().id == "map_exit");
    CHECK(seen.front().subject == "something");
    game->events().removeObserver(handle);
    game->events().run(player, "talk", "again");
    CHECK(seen.size() == 13);
    CHECK_THROWS_AS(game->events().addObserver(nullptr), WorldError);
    for (const std::string& flag : player.flags())
        CHECK((flagsBefore.contains(flag) || flag.starts_with("event:")));
}

TEST_CASE("observers see the events the services run", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    std::vector<std::string> ids;
    game->events().addObserver([&](const EventNotice& notice, const Player&) { ids.push_back(notice.id); });
    const BuildingPlacement& house = game->data().map("dawnbrook").buildings[0];
    state.player().setLocation(Location{"dawnbrook", {house.door.x, house.door.y + 1}, {}, {}, {}});
    game->exploration().step(state, Direction::Up);
    const std::vector<std::string> expected{"map_exit", "map_enter", "building_enter"};
    for (const std::string& id : expected) CHECK(std::count(ids.begin(), ids.end(), id) == 1);
}

TEST_CASE("the PC events fetch boxes and keep the items", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    player.receivePokemon(game->pokemonFactory().create("pidgey", 10));
    player.receivePokemon(game->pokemonFactory().create("rattata", 10));
    player.setLocation(Location{"marlow", {9, 20}, {}, {}, {}});
    game->world().enter(player);
    REQUIRE(game->center().deposit(player, 1));
    const auto box = game->center().boxContents(player, 0);
    REQUIRE(box.size() == 1);
    CHECK(box[0].speciesId == "rattata");
    CHECK(box[0].level == 10);

    const PcStorage& pc = player.pc();
    for (std::size_t i = 0; i < pc.boxSize(); ++i) {
        if (pc.countInBox(0) >= pc.boxSize()) break;
        player.receivePokemon(game->pokemonFactory().create("rattata", 5));
        while (player.party().size() > 1) player.depositToPc(player.party().size() - 1);
    }
    REQUIRE(pc.countInBox(0) == pc.boxSize());
    game->center().selectBox(player, 0);
    game->center().openPc(player);
    CHECK(game->center().currentBox(player) == 1);
    CHECK_THROWS_AS(game->center().selectBox(player, 999), std::out_of_range);
}

TEST_CASE("an item found goes to the bag and then to the PC", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    CHECK(game->center().receiveItem(player, "potion", 2) == ItemDestination::Bag);
    player.bag().add("potion", game->data().item("potion").maxStack - 2);
    CHECK(game->center().receiveItem(player, "potion", 1) == ItemDestination::Pc);
    CHECK(player.pcItems().count("potion") == 1);
    player.pcItems().add("potion", game->data().item("potion").maxStack - 1);
    CHECK(game->center().receiveItem(player, "potion", 1) == ItemDestination::None);
}

TEST_CASE("a badge raises the obedience level taken from the gym leader", "[rules]") {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();
    CHECK(game->obedience().level(player) == game->data().gameConfig().baseObedienceLevel);
    Pokemon traded = game->pokemonFactory().create("pidgey", 30);
    CHECK(game->obedience().obeys(player, traded) == (traded.originalTrainerId() == player.id()));
    player.setLocation(Location{"marlow_gym_inside", {8, 4}, {}, {}, {}});
    class First final : public IBattleController {
    public:
        BattleAction chooseAction(const Battle&) override { return BattleAction::fight(0); }
        std::size_t chooseSwitch(const Battle&) override { return 0; }
    } controller;
    player.receivePokemon(game->pokemonFactory().create("charizard", 70));
    const TrainerPlacement& leader = game->data().map("marlow_gym_inside").trainers[0];
    player.setLocation(Location{"marlow_gym_inside", {leader.at.x, leader.at.y + 3}, {}, {}, {}});
    CHECK(game->data().trainer(leader.trainerId).obedienceLevel == 20);
    game->events().run(player, "victory", leader.trainerId);
    CHECK(player.hasBadge("boulder"));
    CHECK(game->obedience().level(player) == 20);
    game->obedience().raise(player, 5);
    CHECK(game->obedience().level(player) == 20);
    game->obedience().raise(player, 9999);
    CHECK(game->obedience().level(player) == game->data().gameConfig().maxLevel);
}

namespace {

std::filesystem::path writeOverride(const std::string& name, const std::string& file, const std::string& text) {
    const auto dir = std::filesystem::temp_directory_path() / ("pokelib_rules_" + name);
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories((dir / file).parent_path());
    std::ofstream(dir / file) << text;
    return dir;
}

std::string replaceFirst(std::string text, const std::string& from, const std::string& to) {
    const auto pos = text.find(from);
    REQUIRE(pos != std::string::npos);
    text.replace(pos, from.size(), to);
    return text;
}

}

TEST_CASE("the numbers of the standard rules come from game.json", "[rules]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    std::string text = mem.files["config/game.json"];
    text = replaceFirst(text, "\"friendshipOnFaint\": -1", "\"friendshipOnFaint\": -9");
    text = replaceFirst(text, "\"friendshipOnLevelUpOtherwise\": 3", "\"friendshipOnLevelUpOtherwise\": 7");
    text = replaceFirst(text, "\"hallOfFameMoney\": 20000", "\"hallOfFameMoney\": 123");
    text = replaceFirst(text, "\"hallOfFameBadge\": \"champion\"", "\"hallOfFameBadge\": \"crown\"");
    text = replaceFirst(text, "\"baseObedienceLevel\": 10", "\"baseObedienceLevel\": 33");
    text = replaceFirst(text, "\"dayCareCapacity\": 2", "\"dayCareCapacity\": 3");
    GameOptions options;
    options.dataOverrideDirectory = writeOverride("game", "config/game.json", text);
    auto game = createGameContext(options);
    GameState state = game->newGame("player", "Red");
    Player& player = state.player();

    CHECK(game->obedience().level(player) == 33);
    CHECK(player.dayCare().capacity() == 3);

    player.receivePokemon(game->pokemonFactory().create("pidgey", 10));
    player.receivePokemon(game->pokemonFactory().create("rattata", 10));
    const int before = player.party()[1].friendship();
    game->events().run(player, "pokemon_fainted", "pidgey", 1);
    CHECK(player.party()[1].friendship() == std::max(0, before - 9));

    player.partyMember(1).changeFriendship(-255);
    game->events().run(player, "level_up", "pidgey", 1);
    CHECK(player.party()[1].friendship() == 5);
    player.partyMember(1).changeFriendship(195);
    game->events().run(player, "level_up", "pidgey", 1);
    CHECK(player.party()[1].friendship() == 207);

    const int money = player.money();
    game->events().run(player, "hall_of_fame");
    CHECK(player.hasBadge("crown"));
    CHECK_FALSE(player.hasBadge("champion"));
    CHECK(player.money() == money + 123);
    std::filesystem::remove_all(*options.dataOverrideDirectory);
}

TEST_CASE("the formulas come from the config", "[rules]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    GameOptions seeded;
    seeded.randomSeed = 7;
    auto base = createGameContext(seeded);
    const int normal = base->pokemonFactory().create("pidgey", 50).maxHp();
    std::string text = mem.files["config/game.json"];
    text = replaceFirst(text, "\"hpLevelBonus\": 10", "\"hpLevelBonus\": 40");
    GameOptions options = seeded;
    options.dataOverrideDirectory = writeOverride("hp", "config/game.json", text);
    auto changed = createGameContext(options);
    CHECK(changed->pokemonFactory().create("pidgey", 50).maxHp() == normal + 30);
    std::filesystem::remove_all(*options.dataOverrideDirectory);
}

TEST_CASE("the rule numbers are validated", "[rules]") {
    auto mem = MemoryResourceProvider::fromEmbedded();
    const std::string game = mem.files["config/game.json"];
    const std::string battle = mem.files["config/battle.json"];
    auto tryGame = [&](const std::string& from, const std::string& to) {
        mem.files["config/battle.json"] = battle;
        mem.files["config/game.json"] = replaceFirst(game, from, to);
        return createDataRepository(*core::createJsonService(), mem);
    };
    auto tryBattle = [&](const std::string& from, const std::string& to) {
        mem.files["config/game.json"] = game;
        mem.files["config/battle.json"] = replaceFirst(battle, from, to);
        return createDataRepository(*core::createJsonService(), mem);
    };
    CHECK_THROWS_WITH(tryGame("\"dayCareCapacity\": 2", "\"dayCareCapacity\": 0"), Catch::Matchers::ContainsSubstring("dayCareCapacity"));
    CHECK_THROWS_WITH(tryGame("\"hallOfFameBadge\": \"champion\"", "\"hallOfFameBadge\": \"\""), Catch::Matchers::ContainsSubstring("hallOfFameBadge"));
    CHECK_THROWS_WITH(tryGame("\"below\": 200", "\"below\": 50"), Catch::Matchers::ContainsSubstring("friendshipOnLevelUp"));
    CHECK_THROWS_WITH(tryGame("\"statLevelDivisor\": 100", "\"statLevelDivisor\": 0"), Catch::Matchers::ContainsSubstring("statLevelDivisor"));
    CHECK_THROWS_WITH(tryBattle("\"experienceDivisor\": 7", "\"experienceDivisor\": 0"), Catch::Matchers::ContainsSubstring("experienceDivisor"));
    CHECK_THROWS_WITH(tryBattle("\"catchShakes\": 4", "\"catchShakes\": 0"), Catch::Matchers::ContainsSubstring("catchShakes"));
    CHECK_THROWS_WITH(tryBattle("\"catchShakeNumerator\": 1048560", "\"catchShakeNumerator\": 0"), Catch::Matchers::ContainsSubstring("catchShake"));
    CHECK_THROWS_WITH(tryBattle("\"escapeRollRange\": 255", "\"escapeRollRange\": 0"), Catch::Matchers::ContainsSubstring("escapeRollRange"));
}
