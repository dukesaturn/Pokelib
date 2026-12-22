#include <catch2/catch_test_macros.hpp>

#include <stdexcept>
#include <string>
#include <vector>

#include "pokelib/Services.hpp"

using namespace pokelib;

namespace {

class Recorder final : public IDescriptiveEvent {
public:
    Recorder(std::string id, std::vector<std::string>& log, std::string next = {})
        : id_(std::move(id)), log_(log), next_(std::move(next)) {}

    std::string id() const override { return id_; }

    void prepare(DescriptiveContext& context) override {
        log_.push_back("prepare " + id_);
        if (!next_.empty()) context.events.then(next_);
    }

    void run(DescriptiveContext& context) override {
        log_.push_back("run " + id_);
        CHECK(context.game.descriptiveEvents().frozen());
    }

    void finish(DescriptiveContext&) override { log_.push_back("finish " + id_); }

private:
    std::string id_;
    std::vector<std::string>& log_;
    std::string next_;
};

class Failing final : public IDescriptiveEvent {
public:
    Failing(bool inPrepare, int& attempts) : inPrepare_(inPrepare), attempts_(attempts) {}
    std::string id() const override { return inPrepare_ ? "bad_prepare" : "bad_run"; }
    void prepare(DescriptiveContext&) override {
        if (inPrepare_) throw std::runtime_error("prepare failed");
    }
    void run(DescriptiveContext&) override {
        if (++attempts_ == 1) throw std::runtime_error("run failed");
    }

private:
    bool inPrepare_;
    int& attempts_;
};

struct Fixture {
    std::unique_ptr<IGameContext> game = createGameContext();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    IDescriptiveEventService& events = game->descriptiveEvents();
    std::vector<std::string> log;
};

}

TEST_CASE("a descriptive event is prepared when started and runs only when asked", "[descriptive]") {
    Fixture f;
    f.events.add(std::make_unique<Recorder>("intro", f.log));
    CHECK(f.events.has("intro"));
    CHECK(f.events.phase() == DescriptivePhase::Idle);
    CHECK_FALSE(f.events.frozen());

    f.events.start(f.player, "intro");
    CHECK(f.log == std::vector<std::string>{"prepare intro"});
    CHECK(f.events.phase() == DescriptivePhase::Prepared);
    CHECK(f.events.active() == "intro");
    CHECK(f.events.frozen());
    CHECK_FALSE(f.events.hasRun(f.player, "intro"));

    f.events.execute(f.player);
    CHECK(f.log == std::vector<std::string>{"prepare intro", "run intro", "finish intro"});
    CHECK(f.events.phase() == DescriptivePhase::Idle);
    CHECK_FALSE(f.events.active().has_value());
    CHECK_FALSE(f.events.frozen());
    CHECK(f.events.hasRun(f.player, "intro"));
    CHECK(f.player.hasFlag("descriptive:intro"));
}

TEST_CASE("the world is frozen while a descriptive event is active", "[descriptive]") {
    Fixture f;
    f.events.add(std::make_unique<Recorder>("intro", f.log));
    f.player.setLocation(Location{"marlow", {9, 20}, {}, {}, {}});
    REQUIRE(f.game->world().canEnter(f.player));
    const Position before = f.player.location().position;

    f.events.start(f.player, "intro");
    for (Direction direction : {Direction::Up, Direction::Down, Direction::Left, Direction::Right}) {
        CHECK(f.game->world().move(f.player, direction).outcome == MoveOutcome::Blocked);
        CHECK(f.game->world().check(f.player, direction).outcome == MoveOutcome::Blocked);
    }
    CHECK(f.player.location().position == before);
    CHECK_FALSE(f.game->world().canEnter(f.player));
    CHECK_THROWS_AS(f.game->world().enter(f.player), WorldError);
    CHECK_THROWS_AS(f.game->world().destroy(f.player, Direction::Down), WorldError);
    CHECK_THROWS_AS(f.game->world().leave(f.player), WorldError);

    f.events.execute(f.player);
    CHECK(f.game->world().canEnter(f.player));
    CHECK_NOTHROW(f.game->world().enter(f.player));
}

TEST_CASE("an event prepares what comes next and the caller starts it", "[descriptive]") {
    Fixture f;
    f.events.add(std::make_unique<Recorder>("intro", f.log, "ceremony"));
    f.events.add(std::make_unique<Recorder>("ceremony", f.log));

    f.events.start(f.player, "intro");
    CHECK(f.events.hasNext());
    f.events.execute(f.player);
    CHECK(f.events.hasNext());
    CHECK(f.events.frozen());
    CHECK(f.log.back() == "finish intro");

    f.events.startNext(f.player);
    CHECK(f.events.active() == "ceremony");
    CHECK_FALSE(f.events.hasNext());
    f.events.execute(f.player);
    CHECK_FALSE(f.events.frozen());
    CHECK(f.log == std::vector<std::string>{"prepare intro", "run intro", "finish intro", "prepare ceremony",
                                            "run ceremony", "finish ceremony"});
    CHECK(f.events.hasRun(f.player, "ceremony"));
}

TEST_CASE("cancel drops the active event and the queue without running", "[descriptive]") {
    Fixture f;
    f.events.add(std::make_unique<Recorder>("intro", f.log, "ceremony"));
    f.events.add(std::make_unique<Recorder>("ceremony", f.log));
    f.events.start(f.player, "intro");
    f.events.cancel();
    CHECK_FALSE(f.events.frozen());
    CHECK_FALSE(f.events.hasNext());
    CHECK_FALSE(f.events.active().has_value());
    CHECK(f.log == std::vector<std::string>{"prepare intro"});
    CHECK_FALSE(f.events.hasRun(f.player, "intro"));
}

TEST_CASE("descriptive events reject wrong calls", "[descriptive]") {
    Fixture f;
    f.events.add(std::make_unique<Recorder>("intro", f.log));
    CHECK_THROWS_AS(f.events.add(std::make_unique<Recorder>("intro", f.log)), WorldError);
    CHECK_THROWS_AS(f.events.add(nullptr), WorldError);
    CHECK_THROWS_AS(f.events.add(std::make_unique<Recorder>("", f.log)), WorldError);
    CHECK_THROWS_AS(f.events.start(f.player, "missing"), WorldError);
    CHECK_THROWS_AS(f.events.execute(f.player), WorldError);
    CHECK_THROWS_AS(f.events.then("missing"), WorldError);
    CHECK_THROWS_AS(f.events.startNext(f.player), WorldError);
    f.events.start(f.player, "intro");
    CHECK_THROWS_AS(f.events.start(f.player, "intro"), WorldError);
    f.events.then("intro");
    CHECK_THROWS_AS(f.events.startNext(f.player), WorldError);
}

TEST_CASE("a failing prepare leaves nothing active and a failing run can be retried", "[descriptive]") {
    Fixture f;
    int prepareAttempts = 0;
    int runAttempts = 0;
    f.events.add(std::make_unique<Failing>(true, prepareAttempts));
    f.events.add(std::make_unique<Failing>(false, runAttempts));

    CHECK_THROWS_AS(f.events.start(f.player, "bad_prepare"), std::runtime_error);
    CHECK_FALSE(f.events.active().has_value());
    CHECK_FALSE(f.events.frozen());

    f.events.start(f.player, "bad_run");
    CHECK_THROWS_AS(f.events.execute(f.player), std::runtime_error);
    CHECK(f.events.active() == "bad_run");
    CHECK(f.events.frozen());
    CHECK_FALSE(f.events.hasRun(f.player, "bad_run"));
    CHECK_NOTHROW(f.events.execute(f.player));
    CHECK(f.events.hasRun(f.player, "bad_run"));
    CHECK_FALSE(f.events.frozen());
}

TEST_CASE("the descriptive flag is saved and usable as a requirement", "[descriptive]") {
    Fixture f;
    f.events.add(std::make_unique<Recorder>("intro", f.log));
    CHECK_FALSE(f.game->story().satisfied(f.player, {"descriptive:intro"}));
    f.events.start(f.player, "intro");
    f.events.execute(f.player);
    CHECK(f.game->story().satisfied(f.player, {"descriptive:intro"}));
    CHECK(f.game->story().satisfied(f.player, {"!descriptive:other"}));
    const Player loaded = f.game->saveService().deserialize(f.game->saveService().serialize(f.player));
    CHECK(loaded.hasFlag("descriptive:intro"));
}
