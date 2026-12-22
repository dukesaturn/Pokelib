# 6. Modèles

[← Référence](00-index.md)

Les modèles sont les objets que les services te donnent. Ils ne se remplacent pas : c'est la bibliothèque qui les crée. Pour ajouter des informations à toi, utilise les drapeaux, `GameState.set_setting` ou une carte à toi que tu gardes à part.

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [Pokemon](#pokemon) | Un Pokémon vivant |
| [Trainer, Player, Npc](#trainer-player-npc) | Dresseurs et joueur |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | Sac, PC, pension et Pokédex |
| [GameState](#gamestate) | La partie qui se sauvegarde |
| [Données de jeu](#données-de-jeu) | Elles sont en lecture seule et viennent de `data` |
| [Monde](#monde) | Position, directions et la vue de la carte |
| [Combat](#combat) | Le côté 0, c'est toi, le côté 1 est l'adversaire |
| [Erreurs](#erreurs) | Index hors limites et quantités négatives lèvent les exceptions standard |

## Pokemon

Un Pokémon vivant. Il se crée avec `pokemon_factory`.

| Groupe | Méthodes |
|---|---|
| identité | `species`, `base_species`, `nature`, `nickname`, `set_nickname`, `gender`, `ability_id`, `shiny`, `owner_id`, `original_trainer_id`, `original_trainer_name`, `original_trainer_number` |
| croissance | `level`, `max_level`, `experience`, `experience_for_next_level`, `gain_experience` |
| statistiques | `stats`, `stat`, `ivs`, `evs`, `ev`, `total_evs`, `add_ev` |
| santé | `hp`, `max_hp`, `is_fainted`, `take_damage`, `heal`, `revive`, `restore_fully` |
| statut | `status`, `can_have_status`, `set_status`, `clear_status` |
| capacités | `moves`, `knows_move`, `can_learn_by_machine`, `has_free_move_slot`, `learn_move`, `replace_move`, `can_forget_move`, `use_pp`, `restore_pp`, `raise_max_pp`, `relearnable_moves` |
| capacités en attente | `pending_moves`, `learn_pending_move`, `discard_pending_move` |
| objet et amitié | `held_item_id`, `set_held_item`, `friendship`, `change_friendship` |
| œufs | `is_egg`, `egg_steps`, `step_egg` |
| évolution | `level_evolution`, `item_evolution`, `friendship_evolution`, `trade_evolution`, `evolve_to` |
| combat | `transform_into`, `override_move`, `assume_form`, `revert_transform`, `is_transformed`, `is_battle_form` |
| copie | `snapshot` |

**Ce que tu peux en faire :** écran récapitulatif, barre d'expérience, « veut apprendre une capacité », rappel de capacités.

```python
pokemon = player.party_member(0)
pokemon.set_nickname("Flamme")
if pokemon.pending_moves:
    pokemon.learn_pending_move(pokemon.pending_moves[0], 0)
```

Les méthodes du modèle n'exécutent pas d'événements. Pour faire évoluer ou changer l'amitié, utilise les services.

## Trainer, Player, Npc

`Trainer` est la base.

| De tous | Méthodes |
|---|---|
| identité | `id`, `gender` |
| argent et sac | `money`, `add_money`, `spend_money`, `bag` |
| équipe | `party`, `party_member`, `party_full`, `add_to_party`, `remove_from_party`, `swap_party`, `first_able_index`, `able_count`, `has_able_pokemon`, `heal_all` |

| Seulement `Player` | Méthodes |
|---|---|
| nom, ID dresseur et collections | `name`, `trainer_number`, `set_trainer_number`, `pokedex`, `pc`, `day_care` |
| recevoir | `receive_pokemon`, `deposit_to_pc`, `withdraw_from_pc` |
| badges et drapeaux | `add_badge`, `has_badge`, `badges`, `flags`, `has_flag`, `set_flag`, `clear_flag` |
| position | `location`, `facing`, `front`, `last_center` |
| obéissance et PC | `obedience_level`, `pc_items` (objets mis dans le PC) |
| monde | `visited_maps`, `has_visited`, `mark_visited`, `repel_steps`, `tile_changes`, `change_tile` |

| Seulement `Npc` | Méthodes |
|---|---|
| données | `name_key`, `trainer_class`, `reward`, `ai_id`, `active_per_side`, `dialogue_key` |

```python
player.swap_party(0, 1)
for badge in player.badges:
    print(badge)
```

`set_flag` du modèle ne contrôle pas le nom. `story.set` si.

## Bag, PcStorage, DayCare, Pokedex

| Modèle | Méthodes |
|---|---|
| `Bag` | `add`, `can_add`, `remove`, `count`, `has`, `empty`, `pocket(categorie)`, `entries` |
| `PcStorage` | `box_count`, `box_size`, `count`, `count_in_box`, `is_full`, `at`, `deposit`, `deposit_at`, `withdraw` |
| `DayCare` | `pokemon`, `full`, `empty`, `has_egg`, `egg`, `steps` |
| `Pokedex` | `status`, `mark_seen`, `mark_caught`, `seen_count`, `caught_count`, `total_species`, `entries` |

```python
for entry in player.bag.pocket(pokelib.ItemCategory.BALL):
    print(f"{entry.item_id} x{entry.quantity}")
print(f"{player.pokedex.caught_count}/{player.pokedex.total_species}")
```

## GameState

La partie entière : c'est ce qui se sauvegarde. C'est un conteneur qui tient ensemble le joueur, le temps joué, l'heure du monde et tes réglages, si bien que sauvegarder tient en une ligne. Il se crée avec `new_game`. Pour l'explication complète, vois [Comment raisonne la bibliothèque](../guide/00-concepts.md#gamestate--la-partie-entière).

| Méthode | Fait |
|---|---|
| `player` | le joueur |
| `play_time_seconds`, `add_play_time` | temps joué |
| `game_seconds` (assignable) | horloge de jeu |
| `setting`, `set_setting`, `clear_setting`, `settings` | données à toi, texte par texte |

```python
state.set_setting("difficulty", "hard")
difficulty = state.setting("difficulty", "normal")
```

## Données de jeu

Elles sont en lecture seule et viennent de `data`.

| Type | Contient |
|---|---|
| `SpeciesData` | types, statistiques de base, talents, capacités par niveau (`learnset`), capacités par CT/CS (`machine_moves`), évolutions, formes, rencontres, œufs |
| `MoveData` | type, catégorie, puissance, précision, PP, priorité, cible, effets |
| `AbilityData` | effets |
| `ItemData` | catégorie, prix, effets, objet tenu, canne, repousse |
| `Nature` | statistique qui monte et qui baisse |
| `GrowthRate` | expérience par niveau |
| `TypeChart` | types et efficacité |
| `TrainerData` | équipe, sac, récompense, IA, dialogues, `obedience_level` (pour qui donne des badges) |
| `ShopData`, `QuestData` | marchandises ; conditions, objectifs et récompenses |
| `GameConfig`, `BattleConfig`, `WorldConfig`, `NewGameConfig` | les règles numériques |

Les effets sont des classes différentes, une par type. Avec `isinstance` tu découvres ce que fait une capacité :

```python
for effect in game.data.move("ember").effects:
    if isinstance(effect, pokelib.InflictStatusEffect):
        print(pokelib.status_id(effect.status), f"{effect.chance_percent}%")
```

## Monde

| Type | Contient |
|---|---|
| `MapData` | cases, bâtiments, sorties, dresseurs, événements, personnages, objets |
| `TileData` | genre (`Walkable`, `Blocked`, `Water`, `Air`, `Breakable`), capacité requise, rencontres |
| `BuildingData` | porte, intérieur, boutique, services, façade |
| `Location` | carte, position, bâtiment, point de retour |
| `WorldView` | tout ce qu'il faut pour dessiner la scène |
| `TileChange` | une case changée par Coupe ou Éclate-Roc |

```python
view = game.exploration.view(player)

for y in range(view.height):
    for x in range(view.width):
        print(view.tiles[y * view.width + x], end=" ")
```

## Combat

| Type | Contient |
|---|---|
| `Battle` | l'état, en lecture seule : `turn`, `trainer(cote)`, `active(cote, place)`, `stage`, `weather`, `terrain`, `is_trapped`, `log`, `history` |
| `BattleAction` | `fight`, `switch_to`, `use_item`, `throw_ball`, `run`, avec `.from(place)` et `.at(cote, place)` |
| `BattleSetup` | contre qui et avec quelles conditions |
| `BattleEvent` | clé et paramètres : `key`, `has`, `number`, `text` |
| `BattleHistory` | capacités utilisées, entrées, K.O. |
| `BattleMenu`, `BattlePrompt`, `BattleStep` | ce que donne une session |

Le côté 0, c'est toi, le côté 1 est l'adversaire.

## Erreurs

| Type | Quand |
|---|---|
| `DataError` | JSON faux, id inconnu |
| `SaveError` | sauvegarde illisible ou non inscriptible |
| `WorldError` | action impossible dans le monde |

Index hors limites et quantités négatives lèvent les exceptions standard.
