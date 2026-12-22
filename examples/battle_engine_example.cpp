#include <iostream>
#include <queue>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

namespace {

class ConsoleObserver final : public pokelib::IBattleObserver {
public:
    explicit ConsoleObserver(const pokelib::ILocalizationService& localization) : localization_(localization) {}

    void onEvent(const pokelib::BattleEvent& event) override {
        std::cout << "  " << pokelib::describeBattleEvent(event, localization_) << '\n';
    }

private:
    const pokelib::ILocalizationService& localization_;
};

class ScriptedController final : public pokelib::IBattleController {
public:
    explicit ScriptedController(std::queue<pokelib::BattleAction> script) : script_(std::move(script)) {}

    pokelib::BattleAction chooseAction(const pokelib::Battle&) override {
        if (script_.empty()) return pokelib::BattleAction::fight(1);
        pokelib::BattleAction action = std::move(script_.front());
        script_.pop();
        return action;
    }

    std::size_t chooseSwitch(const pokelib::Battle& battle) override {
        return *battle.trainer(0).firstAbleIndex();
    }

private:
    std::queue<pokelib::BattleAction> script_;
};

class CarefulController final : public pokelib::IBattleController {
public:
    pokelib::BattleAction chooseAction(const pokelib::Battle& battle) override {
        const pokelib::Pokemon& active = battle.active(0);
        if (active.hp() * 3 < active.maxHp() && battle.player().bag().has("potion"))
            return pokelib::BattleAction::useItem("potion", battle.activeIndex(0));
        return pokelib::BattleAction::fight(1);
    }

    std::size_t chooseSwitch(const pokelib::Battle& battle) override {
        return *battle.trainer(0).firstAbleIndex();
    }
};

}

int main() {
    using namespace pokelib;

    GameOptions options;
    options.randomSeed = 11;
    auto game = createGameContext(withExampleWorld(options));
    ConsoleObserver observer(game->localization());

    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.receivePokemon(game->pokemonFactory().create("charmander", 22));
    player.receivePokemon(game->pokemonFactory().create("pikachu", 20));
    player.bag().add("potion", 3);
    player.bag().add("poke_ball", 5);

    std::cout << "== Wild battle ==\n";
    std::queue<BattleAction> script;
    script.push(BattleAction::fight(1));
    script.push(BattleAction::throwBall("poke_ball"));
    script.push(BattleAction::throwBall("poke_ball"));
    script.push(BattleAction::throwBall("poke_ball"));
    ScriptedController scripted(std::move(script));
    game->battleEngine().run(
        BattleSetup::againstWild(player, game->pokemonFactory().create("pidgey", 8)), scripted, observer);

    std::cout << "\n== Trainer battle ==\n";
    player.healAll();
    Npc rival = game->trainerFactory().createNpc("rival_blue");
    CarefulController careful;
    const BattleOutcome outcome =
        game->battleEngine().run(BattleSetup::againstTrainer(player, rival), careful, observer);
    std::cout << (outcome == BattleOutcome::Won ? "Victory" : "Defeat") << ", money " << player.money() << '\n';

    std::cout << "\n== Automatic battle with the greedy AI ==\n";
    player.healAll();
    auto autopilot = createAiController(game->battleAis().create("greedy"));
    Npc joey = game->trainerFactory().createNpc("youngster_joey");
    game->battleEngine().run(BattleSetup::againstTrainer(player, joey), *autopilot, observer);

    std::cout << "\n== The smart AI of rival_blue switches and uses items ==\n";
    Player geodude = game->trainerFactory().createPlayer("geodude_owner", "Brock");
    geodude.receivePokemon(game->pokemonFactory().create("geodude", 24));
    Npc foe = game->trainerFactory().createNpc("rival_blue");
    auto greedy = createAiController(game->battleAis().create("greedy"));
    game->battleEngine().run(BattleSetup::againstTrainer(geodude, foe), *greedy, observer);

    std::cout << "\n== Double battle: two active Pokémon per side ==\n";
    Player pair = game->trainerFactory().createPlayer("pair", "Ethan");
    pair.receivePokemon(game->pokemonFactory().create("geodude", 26));
    pair.receivePokemon(game->pokemonFactory().create("bulbasaur", 26));
    Npc rivalAgain = game->trainerFactory().createNpc("rival_blue");
    auto pairPilot = createAiController(game->battleAis().create("greedy"));
    game->battleEngine().run(BattleSetup::againstTrainer(pair, rivalAgain).withActivePerSide(2), *pairPilot,
                             observer);

    std::cout << "\n== Weather: Rain Dance, then a sandstorm from the setup ==\n";
    PokemonSpec dancer;
    dancer.speciesId = "squirtle";
    dancer.level = 20;
    dancer.moves = std::vector<std::string>{"rain_dance", "water_gun"};
    Player weatherPlayer = game->trainerFactory().createPlayer("weather", "Misty");
    weatherPlayer.receivePokemon(game->pokemonFactory().create(dancer));
    std::queue<BattleAction> rainScript;
    rainScript.push(BattleAction::fight(0));
    ScriptedController rainy{std::move(rainScript)};
    game->battleEngine().run(
        BattleSetup::againstWild(weatherPlayer, game->pokemonFactory().create("rattata", 6)), rainy, observer);
    weatherPlayer.healAll();
    ScriptedController sandy{std::queue<BattleAction>{}};
    game->battleEngine().run(
        BattleSetup::againstWild(weatherPlayer, game->pokemonFactory().create("pidgey", 6)).withWeather("sandstorm"),
        sandy, observer);

    std::cout << "\n== Held items: a berry and Leftovers ==\n";
    PokemonSpec holder;
    holder.speciesId = "snorlax";
    holder.level = 30;
    holder.moves = std::vector<std::string>{"growl", "tackle"};
    holder.heldItemId = "leftovers";
    Player holderPlayer = game->trainerFactory().createPlayer("holder", "Silver");
    holderPlayer.receivePokemon(game->pokemonFactory().create(holder));
    holder.heldItemId = "oran_berry";
    holderPlayer.receivePokemon(game->pokemonFactory().create(holder));
    holderPlayer.partyMember(0).takeDamage(60);
    holderPlayer.partyMember(1).takeDamage(holderPlayer.party()[1].maxHp() - 20);
    ScriptedController tackler{std::queue<BattleAction>{}};
    game->battleEngine().run(
        BattleSetup::againstWild(holderPlayer, game->pokemonFactory().create("geodude", 40)), tackler, observer);

    std::cout << "\n== Out of PP: Struggle ==\n";
    Player exhausted = game->trainerFactory().createPlayer("exhausted", "Gold");
    exhausted.receivePokemon(game->pokemonFactory().create("snorlax", 30));
    Pokemon& tired = exhausted.partyMember(0);
    for (std::size_t slot = 0; slot < tired.moves().size(); ++slot)
        while (tired.moves()[slot].pp > 0) tired.usePp(slot);
    ScriptedController struggler{std::queue<BattleAction>{}};
    game->battleEngine().run(
        BattleSetup::againstWild(exhausted, game->pokemonFactory().create("rattata", 3)), struggler, observer);
    return 0;
}
