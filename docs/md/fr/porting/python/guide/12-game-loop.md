# 12. La boucle de jeu

[Italiano](../../../../it/porting/python/guide/12-game-loop.md) · [English](../../../../en/porting/python/guide/12-game-loop.md) · [Index](../00-index.md)

Tu as vu les pièces. Maintenant on les assemble. Un jeu Pokémon fait toujours la même chose :

```mermaid
flowchart TD
    input["Commande du joueur"] --> tipo{"Flèche ou action ?"}
    tipo -- flèche --> step["exploration.step"]
    tipo -- action --> confirm["exploration.confirm"]
    step --> lotta{"Dresseur ou sauvages ?"}
    lotta -- oui --> sessione["session de combat"]
    lotta -- non --> disegna["exploration.view et dessine"]
    confirm --> disegna
    sessione --> disegna
```

## En bref

| Je veux... | J'utilise |
|---|---|
| une flèche | `exploration.step(state, direction)` |
| la touche action | `exploration.confirm(state)` |
| quoi dessiner | `exploration.view(player)` |
| commencer | `new_game("player", "Rouge")` |

- **Événements qui partent :** ceux du monde, du combat et des lieux ; `new_game` au début
- **Tu peux changer :** chaque règle avec les [événements](02-events.md)
- **Tous les détails :** [`exploration`](../reference/04-world.md)

## Deux appels pour l'exploration

Avec `exploration` tu n'as pas à combiner à la main déplacement, portes, événements, dresseurs et sauvages.

**Flèche appuyée :**

```python
step = game.exploration.step(state, pokelib.Direction.UP)

if step.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    ...    # "il faut " + pas.requiredMove

if step.event:
    game.localization.text(step.event.text_key)    # événement déjà exécuté

if step.trainer_id:
    combat = game.battle_sessions.trainer(state.player, step.trainer_id)
elif step.wild_encounter:
    combat = game.battle_sessions.wild(state.player, step.wild)
```

(La session doit être conservée tant que le combat dure : dans l'exemple, garde-la dans une variable de ton jeu.)

`step` entre dans les bâtiments quand tu arrives sur la porte, sort quand tu redescends de l'entrée, exécute les événements, contrôle si on t'a vu et tire les rencontres. Pour les dresseurs il ne lance pas le combat : il te le dit, c'est tout.

**Touche action :**

```python
action = game.exploration.confirm(state)

if action.outcome == pokelib.ConfirmOutcome.TALK:
    game.localization.text(action.text_key)
elif action.outcome == pokelib.ConfirmOutcome.PICKUP:
    ...    # action.itemId, action.quantity
elif action.outcome == pokelib.ConfirmOutcome.PICKUP_TO_PC:
    ...    # sac plein : il est parti dans le PC
elif action.outcome == pokelib.ConfirmOutcome.PICKUP_BAG_FULL:
    ...    # ne rentre nulle part : reste au sol
elif action.outcome == pokelib.ConfirmOutcome.EVENT:
    game.localization.text(action.text_key)
else:
    ...    # porte, ou rien
```

## Un appel pour dessiner

```python
vue = game.exploration.view(state.player)
vue.tiles  # id des tuiles, ligne par ligne : tiles[y * width + x]
vue.buildings  # position, taille, porte, façade
vue.trainers  # qui et où il regarde (aussi talkers et pickups)
vue.player  # où tu es
vue.can_enter  # et canLeave, canHeal : pour les indications à l'écran
```

Dans un intérieur `vue.interior` est vrai et `vue.room_kind` dit quelle pièce c'est. La vue est une photographie : redemande-la après chaque changement.

## La nouvelle partie

`game.new_game("player", nom)` exécute l'événement `new_game`, qui lit `config/newgame.json` :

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

```python
import pokelib

KEYS = {
    "w": pokelib.Direction.UP,
    "s": pokelib.Direction.DOWN,
    "a": pokelib.Direction.LEFT,
    "d": pokelib.Direction.RIGHT,
}

game = pokelib.create_game_context()
state = game.new_game("player", "Rouge")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))
pilote = game.battle_ais.create_controller("greedy")

while (key := input("> ")) != "q":
    step = game.exploration.step(state, KEYS.get(key, pokelib.Direction.RIGHT))
    outcome = None

    if step.trainer_id:
        outcome = game.trainer_encounters.challenge(state.player, step.trainer_id, pilote)
    elif step.wild_encounter:
        setup = game.exploration.wild_battle(state.player, step.wild)
        outcome = game.battle_engine.run(setup, pilote)
        game.exploration.finish_wild(state.player, outcome, step.wild)

    if outcome is not None:
        game.defeat.resolve(state.player, outcome)

    game.clock.advance(state, 1)
    view = game.exploration.view(state.player)

    print(view.map_id, view.player.at.x, view.player.at.y)

game.save_service.save(state, "save.json")
```

Remplace le clavier par ton entrée, `pilote` par tes menus et l'affichage par tes graphismes : la structure reste celle-ci.

## Changer les règles standard

Comment commence une partie, ce qui se passe quand tu gagnes ou perds : ce sont des [événements](02-events.md). Remplace-les **avant** d'appeler `new_game`.

```python
class DepartAvecEvoli(pokelib.GameEvent):
    def id(self):
        return "new_game"

    def run(self, context):
        context.player.add_money(1000)
        context.player.receive_pokemon(context.game.pokemon_factory.create("eevee", 5))


game.events.replace(DepartAvecEvoli())
partie = game.new_game("player", "Rouge")
```

## Le jeu d'exemple

`game_template/` est un jeu 3D complet sur raylib : `game_template/logic/` utilise Pokélib et prépare ce qu'il faut montrer, `game_template/engine/` ne fait que dessiner. C'est un bon modèle à copier.

Exemples : `exploration_example`, `standard_rules_example`, `battle_session_example`.

Suite : [13. L'éditeur de données](13-data-editor.md)
