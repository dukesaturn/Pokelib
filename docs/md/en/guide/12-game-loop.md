# 12. The game loop

[Italiano](../../it/guide/12-game-loop.md) · [Index](../00-index.md)

You have seen the pieces. Now we put them together. A Pokémon game always does the same thing:

```mermaid
flowchart TD
    input["Player input"] --> tipo{"Arrow or action?"}
    tipo -- arrow --> step["exploration().step"]
    tipo -- action --> confirm["exploration().confirm"]
    step --> lotta{"Trainer or wild Pokémon?"}
    lotta -- yes --> sessione["battle session"]
    lotta -- no --> disegna["exploration().view and draw"]
    confirm --> disegna
    sessione --> disegna
```

## In short

| I want... | I use |
|---|---|
| an arrow key | `exploration().step(state, direction)` |
| the action key | `exploration().confirm(state)` |
| what to draw | `exploration().view(player)` |
| to start | `newGame("player", "Red")` |

- **Events that fire:** those of world, battle and places; `new_game` at the start
- **You can change:** every rule with the [events](02-events.md)
- **All the details:** [`exploration()`](../reference/04-world.md)

## Two calls for exploration

With `exploration()` you do not have to combine movement, doors, events, trainers and wild Pokémon by hand.

**Arrow pressed:**

```cpp
const pokelib::StepResult step = game->exploration().step(state, pokelib::Direction::Up);
if (step.outcome == pokelib::StepOutcome::NeedsMove) {
    /* "needs " + step.requiredMove */
}
if (step.event)
    game->localization().text(step.event->textKey);   // event already run
if (step.trainerId) {
    auto battle = game->battleSessions().trainer(state.player(), *step.trainerId);
} else if (step.wildEncounter()) {
    auto battle = game->battleSessions().wild(state.player(), step.wild);
}
```

(The session must be kept for as long as the battle lasts: in the example, keep it in a variable of your game.)

`step` enters houses when you reach the door, leaves when you go down from the entrance, runs the events, checks whether someone has seen you and rolls the encounters. For trainers it does not start the battle: it just tells you.

**Action key:**

```cpp
const pokelib::ConfirmResult action = game->exploration().confirm(state);

switch (action.outcome) {
    case pokelib::ConfirmOutcome::Talk:
        game->localization().text(action.textKey);
        break;
    case pokelib::ConfirmOutcome::Pickup:
        break;   // action.itemId, action.quantity
    case pokelib::ConfirmOutcome::PickupToPc:
        break;   // bag full: it ended up in the PC
    // it fits nowhere: it stays on the ground
    case pokelib::ConfirmOutcome::PickupBagFull:
        break;
    case pokelib::ConfirmOutcome::Event:
        game->localization().text(action.textKey);
        break;
    default:
        break;   // door, or nothing
}
```

## One call to draw

```cpp
const pokelib::WorldView view = game->exploration().view(state.player());
view.tiles;       // tile ids, row by row: tiles[y * width + x]
view.buildings;   // position, size, door, facade
view.trainers;    // who and where they look (also talkers and pickups)
view.player;      // where you are
view.canEnter;    // and canLeave, canHeal: for the on-screen hints
```

Inside an interior `view.interior` is true and `view.roomKind` says which room it is. The view is a snapshot: ask for it again after every change.

## The new game

`game->newGame("player", name)` runs the `new_game` event, which reads `config/newgame.json`:

```json
{
  "party": [
    { "species": "charmander", "level": 5 }
  ],
  "bag": { "potion": 5, "poke_ball": 10 },
  "money": 3000,
  "flags": ["has_starter"],
  "map": "dawnbrook",
  "x": 16,
  "y": 12,
  "facing": "down"
}
```

Everything is optional. Without `map` you start from the world's initial position.

## A whole game, in miniature

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));
    auto pilot = createAiController(game->battleAis().create("greedy"));

    for (char key; std::cin >> key && key != 'q';) {
        const Direction dir = key == 'w'   ? Direction::Up
                              : key == 's' ? Direction::Down
                              : key == 'a' ? Direction::Left
                                           : Direction::Right;
        StepResult step = game->exploration().step(state, dir);
        std::optional<BattleOutcome> outcome;
        if (step.trainerId) {
            outcome =
                game->trainerEncounters().challenge(state.player(), *step.trainerId, *pilot);
        } else if (step.wildEncounter()) {
            outcome = game->battleEngine().run(
                game->exploration().wildBattle(state.player(), step.wild), *pilot);
            game->exploration().finishWild(state.player(), *outcome, step.wild);
        }
        if (outcome)
            game->defeat().resolve(state.player(), *outcome);

        game->clock().advance(state, 1);
        const WorldView view = game->exploration().view(state.player());
        std::cout << view.mapId << ' ' << view.player.at.x << ',' << view.player.at.y << '\n';
    }
    game->saveService().save(state, "save.json");
}
```

Replace the keyboard with your own input, `pilot` with your menus and the printing with your graphics: the structure stays this one.

## Changing the standard rules

How a game starts, what happens when you win or lose: they are [events](02-events.md). Replace them **before** calling `newGame`.

```cpp
#include "pokelib/events/StandardEvents.hpp"

class StartWithEevee final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::NewGameEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.addMoney(1000);
        c.player.receivePokemon(c.game.pokemonFactory().create("eevee", 5));
    }
};

game->events().replace(std::make_unique<StartWithEevee>());
pokelib::GameState fresh = game->newGame("player", "Red");
```

## The sample game

`game_template/` is a complete 3D game on raylib: `game_template/logic/` uses Pokélib and prepares what is to be shown, `game_template/engine/` only draws. It is a good model to copy.

Examples: `exploration_example`, `standard_rules_example`, `battle_session_example`.

Next: [13. The data editor](13-data-editor.md)
