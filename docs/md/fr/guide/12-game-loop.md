# 12. La boucle de jeu

[Italiano](../../it/guide/12-game-loop.md) · [English](../../en/guide/12-game-loop.md) · [Index](../00-index.md)

Tu as vu les pièces. Maintenant on les assemble. Un jeu Pokémon fait toujours la même chose :

```mermaid
flowchart TD
    input["Commande du joueur"] --> tipo{"Flèche ou action ?"}
    tipo -- flèche --> step["exploration().step"]
    tipo -- action --> confirm["exploration().confirm"]
    step --> lotta{"Dresseur ou sauvages ?"}
    lotta -- oui --> sessione["session de combat"]
    lotta -- non --> disegna["exploration().view et dessine"]
    confirm --> disegna
    sessione --> disegna
```

## En bref

| Je veux... | J'utilise |
|---|---|
| une flèche | `exploration().step(state, direction)` |
| la touche action | `exploration().confirm(state)` |
| quoi dessiner | `exploration().view(player)` |
| commencer | `newGame("player", "Rouge")` |

- **Événements qui partent :** ceux du monde, du combat et des lieux ; `new_game` au début
- **Tu peux changer :** chaque règle avec les [événements](02-events.md)
- **Tous les détails :** [`exploration()`](../reference/04-world.md)

## Deux appels pour l'exploration

Avec `exploration()` tu n'as pas à combiner à la main mouvement, portes, événements, dresseurs et sauvages.

**Flèche appuyée :**

```cpp
const pokelib::StepResult pas = game->exploration().step(state, pokelib::Direction::Up);
if (pas.outcome == pokelib::StepOutcome::NeedsMove) {
    /* "il faut " + pas.requiredMove */
}
if (pas.event)
    game->localization().text(pas.event->textKey);   // événement déjà exécuté
if (pas.trainerId) {
    auto combat = game->battleSessions().trainer(state.player(), *pas.trainerId);
} else if (pas.wildEncounter()) {
    auto combat = game->battleSessions().wild(state.player(), pas.wild);
}
```

(La session doit être conservée tant que le combat dure : dans l'exemple, garde-la dans une variable de ton jeu.)

`step` entre dans les maisons quand tu arrives sur la porte, sort quand tu descends depuis l'entrée, exécute les événements, contrôle si on t'a vu et tire les rencontres. Pour les dresseurs il ne lance pas le combat : il te le dit, c'est tout.

**Touche action :**

```cpp
const pokelib::ConfirmResult action = game->exploration().confirm(state);

switch (action.outcome) {
    case pokelib::ConfirmOutcome::Talk:
        game->localization().text(action.textKey);
        break;
    case pokelib::ConfirmOutcome::Pickup:
        break;   // action.itemId, action.quantity
    case pokelib::ConfirmOutcome::PickupToPc:
        break;   // sac plein : il est allé dans le PC
    // ne rentre nulle part : il reste par terre
    case pokelib::ConfirmOutcome::PickupBagFull:
        break;
    case pokelib::ConfirmOutcome::Event:
        game->localization().text(action.textKey);
        break;
    default:
        break;   // porte, ou rien
}
```

## Un appel pour dessiner

```cpp
const pokelib::WorldView vue = game->exploration().view(state.player());
vue.tiles;       // id des tuiles, ligne par ligne : tiles[y * width + x]
vue.buildings;   // position, taille, porte, façade
vue.trainers;    // qui et où il regarde (aussi talkers et pickups)
vue.player;      // où tu es
vue.canEnter;    // et canLeave, canHeal : pour les suggestions à l'écran
```

Dans un intérieur `vue.interior` est vrai et `vue.roomKind` dit quelle pièce c'est. La vue est une photographie : redemande-la après chaque changement.

## La nouvelle partie

`game->newGame("player", nom)` exécute l'événement `new_game`, qui lit `config/newgame.json` :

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

Tout est facultatif. Sans `map`, on part de la position initiale du monde.

## Un jeu entier, en petit

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Rouge");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));
    auto pilote = createAiController(game->battleAis().create("greedy"));

    for (char touche; std::cin >> touche && touche != 'q';) {
        const Direction dir = touche == 'w'   ? Direction::Up
                              : touche == 's' ? Direction::Down
                              : touche == 'a' ? Direction::Left
                                              : Direction::Right;
        StepResult pas = game->exploration().step(state, dir);
        std::optional<BattleOutcome> issue;
        if (pas.trainerId) {
            issue =
                game->trainerEncounters().challenge(state.player(), *pas.trainerId, *pilote);
        } else if (pas.wildEncounter()) {
            issue = game->battleEngine().run(
                game->exploration().wildBattle(state.player(), pas.wild), *pilote);
            game->exploration().finishWild(state.player(), *issue, pas.wild);
        }
        if (issue)
            game->defeat().resolve(state.player(), *issue);

        game->clock().advance(state, 1);
        const WorldView vue = game->exploration().view(state.player());
        std::cout << vue.mapId << ' ' << vue.player.at.x << ',' << vue.player.at.y
                  << '\n';
    }
    game->saveService().save(state, "sauvegarde.json");
}
```

Remplace le clavier par ton input, `pilote` par tes menus et l'affichage par tes graphismes : la structure reste celle-ci.

## Changer les règles standard

Comment commence une partie, ce qui se passe quand tu gagnes ou perds : ce sont des [événements](02-events.md). Remplace-les **avant** d'appeler `newGame`.

```cpp
#include "pokelib/events/StandardEvents.hpp"

class DepartAvecEvoli final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::NewGameEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.addMoney(1000);
        c.player.receivePokemon(c.game.pokemonFactory().create("eevee", 5));
    }
};

game->events().replace(std::make_unique<DepartAvecEvoli>());
pokelib::GameState partie = game->newGame("player", "Rouge");
```

## Le jeu d'exemple

`game_template/` est un jeu 3D complet sur raylib : `game_template/logic/` utilise Pokélib et prépare ce qu'il faut montrer, `game_template/engine/` ne fait que dessiner. C'est un bon modèle à copier.

Exemples : `exploration_example`, `standard_rules_example`, `battle_session_example`.

Suite : [13. L'éditeur de données](13-data-editor.md)
