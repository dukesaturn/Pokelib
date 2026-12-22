# 6. Models

[Italiano](../../../../it/porting/python/reference/06-models.md) · [← Reference](00-index.md)

Models are the objects the services give you. They are not replaced: the library creates them. To add information of your own use flags, `GameState.set_setting` or a map of yours that you keep separately.

**On this page**

| Entry | What it is for |
|---|---|
| [Pokemon](#pokemon) | A living Pokémon |
| [Trainer, Player, Npc](#trainer-player-npc) | Trainers and the player |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | Bag, PC, day care and Pokédex |
| [GameState](#gamestate) | The saved game |
| [Game data](#game-data) | They are read-only and come from `data` |
| [World](#world) | Position, directions and the map view |
| [Battle](#battle) | Side 0 is you, side 1 is the opponent |
| [Errors](#errors) | Out-of-range indices and negative quantities throw the standard exceptions |

## Pokemon

A live Pokémon. It is created with `pokemon_factory`.

| Group | Methods |
|---|---|
| identity | `species`, `base_species`, `nature`, `nickname`, `set_nickname`, `gender`, `ability_id`, `shiny`, `owner_id`, `original_trainer_id`, `original_trainer_name`, `original_trainer_number` |
| growth | `level`, `max_level`, `experience`, `experience_for_next_level`, `gain_experience` |
| stats | `stats`, `stat`, `ivs`, `evs`, `ev`, `total_evs`, `add_ev` |
| health | `hp`, `max_hp`, `is_fainted`, `take_damage`, `heal`, `revive`, `restore_fully` |
| status | `status`, `can_have_status`, `set_status`, `clear_status` |
| moves | `moves`, `knows_move`, `can_learn_by_machine`, `has_free_move_slot`, `learn_move`, `replace_move`, `can_forget_move`, `use_pp`, `restore_pp`, `raise_max_pp`, `relearnable_moves` |
| pending moves | `pending_moves`, `learn_pending_move`, `discard_pending_move` |
| item and friendship | `held_item_id`, `set_held_item`, `friendship`, `change_friendship` |
| eggs | `is_egg`, `egg_steps`, `step_egg` |
| evolution | `level_evolution`, `item_evolution`, `friendship_evolution`, `trade_evolution`, `evolve_to` |
| battle | `transform_into`, `override_move`, `assume_form`, `revert_transform`, `is_transformed`, `is_battle_form` |
| copy | `snapshot` |

**What you can do with it:** a summary screen, an experience bar, "wants to learn a move", a move reminder.

```python
pokemon = player.party_member(0)
pokemon.set_nickname("Flame")
if pokemon.pending_moves:
    pokemon.learn_pending_move(pokemon.pending_moves[0], 0)
```

The model methods do not run events. To evolve or change friendship use the services.

## Trainer, Player, Npc

`Trainer` is the base.

| Common to all | Methods |
|---|---|
| identity | `id`, `gender` |
| money and bag | `money`, `add_money`, `spend_money`, `bag` |
| party | `party`, `party_member`, `party_full`, `add_to_party`, `remove_from_party`, `swap_party`, `first_able_index`, `able_count`, `has_able_pokemon`, `heal_all` |

| `Player` only | Methods |
|---|---|
| name, trainer ID and collections | `name`, `trainer_number`, `set_trainer_number`, `pokedex`, `pc`, `day_care` |
| receiving | `receive_pokemon`, `deposit_to_pc`, `withdraw_from_pc` |
| badges and flags | `add_badge`, `has_badge`, `badges`, `flags`, `has_flag`, `set_flag`, `clear_flag` |
| position | `location`, `facing`, `front`, `last_center` |
| obedience and PC | `obedience_level`, `pc_items` (items put in the PC) |
| world | `visited_maps`, `has_visited`, `mark_visited`, `repel_steps`, `tile_changes`, `change_tile` |

| `Npc` only | Methods |
|---|---|
| data | `name_key`, `trainer_class`, `reward`, `ai_id`, `active_per_side`, `dialogue_key` |

```python
player.swap_party(0, 1)
for badge in player.badges:
    print(badge)
```

The model's `set_flag` does not check the name. `story.set` does.

## Bag, PcStorage, DayCare, Pokedex

| Model | Methods |
|---|---|
| `Bag` | `add`, `can_add`, `remove`, `count`, `has`, `empty`, `pocket(category)`, `entries` |
| `PcStorage` | `box_count`, `box_size`, `count`, `count_in_box`, `is_full`, `at`, `deposit`, `deposit_at`, `withdraw` |
| `DayCare` | `pokemon`, `full`, `empty`, `has_egg`, `egg`, `steps` |
| `Pokedex` | `status`, `mark_seen`, `mark_caught`, `seen_count`, `caught_count`, `total_species`, `entries` |

```python
for entry in player.bag.pocket(pokelib.ItemCategory.BALL):
    print(f"{entry.item_id} x{entry.quantity}")
print(f"{player.pokedex.caught_count}/{player.pokedex.total_species}")
```

## GameState

The whole game: it is what gets saved. It is a container that holds together the player, the play time, the world time and your settings, so that saving is a single line. It is created with `new_game`. For the full explanation see [How the library thinks](../guide/00-concepts.md#gamestate-the-whole-game).

| Method | Does |
|---|---|
| `player` | the player |
| `play_time_seconds`, `add_play_time` | play time |
| `game_seconds` (assignable) | game clock |
| `setting`, `set_setting`, `clear_setting`, `settings` | data of your own, text by text |

```python
state.set_setting("difficulty", "hard")
difficulty = state.setting("difficulty", "normal")
```

## Game data

They are read-only and come from `data`.

| Type | Contains |
|---|---|
| `SpeciesData` | types, base stats, abilities, moves by level (`learnset`), moves from TMs/HMs (`machine_moves`), evolutions, forms, encounters, eggs |
| `MoveData` | type, category, power, accuracy, PP, priority, target, effects |
| `AbilityData` | effects |
| `ItemData` | category, price, effects, held item, rod, repel |
| `Nature` | stat that goes up and stat that goes down |
| `GrowthRate` | experience per level |
| `TypeChart` | types and effectiveness |
| `TrainerData` | party, bag, reward, AI, dialogues, `obedience_level` (for whoever gives badges) |
| `ShopData`, `QuestData` | wares; conditions, objectives and rewards |
| `GameConfig`, `BattleConfig`, `WorldConfig`, `NewGameConfig` | the numeric rules |

Effects are different classes, one per kind. With `isinstance` you find out what a move does:

```python
for effect in game.data.move("ember").effects:
    if isinstance(effect, pokelib.InflictStatusEffect):
        print(pokelib.status_id(effect.status), f"{effect.chance_percent}%")
```

## World

| Type | Contains |
|---|---|
| `MapData` | squares, buildings, exits, trainers, events, people, items |
| `TileData` | kind (`Walkable`, `Blocked`, `Water`, `Air`, `Breakable`), required move, encounters |
| `BuildingData` | door, interior, shop, services, facade |
| `Location` | map, position, building, return point |
| `WorldView` | everything needed to draw the scene |
| `TileChange` | a square changed by Cut or Rock Smash |

```python
view = game.exploration.view(player)

for y in range(view.height):
    for x in range(view.width):
        print(view.tiles[y * view.width + x], end=" ")
```

## Battle

| Type | Contains |
|---|---|
| `Battle` | the state, read-only: `turn`, `trainer(side)`, `active(side, slot)`, `stage`, `weather`, `terrain`, `is_trapped`, `log`, `history` |
| `BattleAction` | `fight`, `switch_to`, `use_item`, `throw_ball`, `run`, with `.from(slot)` and `.at(side, slot)` |
| `BattleSetup` | against whom and under which conditions |
| `BattleEvent` | key and parameters: `key`, `has`, `number`, `text` |
| `BattleHistory` | moves used, entries, KOs |
| `BattleMenu`, `BattlePrompt`, `BattleStep` | what a session gives |

Side 0 is you, side 1 is the opponent.

## Errors

| Type | When |
|---|---|
| `DataError` | wrong JSON, unknown id |
| `SaveError` | a save that cannot be read or written |
| `WorldError` | action not possible in the world |

Out-of-range indices and negative quantities throw the standard exceptions.
