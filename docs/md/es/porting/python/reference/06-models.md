# 6. Modelos

[← Referencia](00-index.md)

Los modelos son los objetos que te dan los servicios. No se sustituyen: los crea la biblioteca. Para añadir información tuya usa los flags, `GameState.set_setting` o un mapa tuyo que guardes aparte.

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [Pokemon](#pokemon) | Un Pokémon vivo |
| [Trainer, Player, Npc](#trainer-player-npc) | Entrenadores y jugador |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | Mochila, PC, guardería y Pokédex |
| [GameState](#gamestate) | La partida que se guarda |
| [Datos de juego](#datos-de-juego) | Son de solo lectura y llegan de `data` |
| [Mundo](#mundo) | Posición, direcciones y la vista del mapa |
| [Combate](#combate) | El lado 0 eres tú, el lado 1 es el rival |
| [Errores](#errores) | Índices fuera de los límites y cantidades negativas lanzan las excepciones estándar |

## Pokemon

Un Pokémon vivo. Se crea con `pokemon_factory`.

| Grupo | Métodos |
|---|---|
| identidad | `species`, `base_species`, `nature`, `nickname`, `set_nickname`, `gender`, `ability_id`, `shiny`, `owner_id`, `original_trainer_id`, `original_trainer_name`, `original_trainer_number` |
| crecimiento | `level`, `max_level`, `experience`, `experience_for_next_level`, `gain_experience` |
| estadísticas | `stats`, `stat`, `ivs`, `evs`, `ev`, `total_evs`, `add_ev` |
| salud | `hp`, `max_hp`, `is_fainted`, `take_damage`, `heal`, `revive`, `restore_fully` |
| estado | `status`, `can_have_status`, `set_status`, `clear_status` |
| movimientos | `moves`, `knows_move`, `can_learn_by_machine`, `has_free_move_slot`, `learn_move`, `replace_move`, `can_forget_move`, `use_pp`, `restore_pp`, `raise_max_pp`, `relearnable_moves` |
| movimientos en espera | `pending_moves`, `learn_pending_move`, `discard_pending_move` |
| objeto y amistad | `held_item_id`, `set_held_item`, `friendship`, `change_friendship` |
| huevos | `is_egg`, `egg_steps`, `step_egg` |
| evolución | `level_evolution`, `item_evolution`, `friendship_evolution`, `trade_evolution`, `evolve_to` |
| combate | `transform_into`, `override_move`, `assume_form`, `revert_transform`, `is_transformed`, `is_battle_form` |
| copia | `snapshot` |

**Qué puedes hacer:** pantalla de resumen, barra de experiencia, "quiere aprender un movimiento", recordador de movimientos.

```python
pokemon = player.party_member(0)
pokemon.set_nickname("Llama")
if pokemon.pending_moves:
    pokemon.learn_pending_move(pokemon.pending_moves[0], 0)
```

Los métodos del modelo no ejecutan eventos. Para evolucionar o cambiar la amistad usa los servicios.

## Trainer, Player, Npc

`Trainer` es la base.

| De todos | Métodos |
|---|---|
| identidad | `id`, `gender` |
| dinero y mochila | `money`, `add_money`, `spend_money`, `bag` |
| equipo | `party`, `party_member`, `party_full`, `add_to_party`, `remove_from_party`, `swap_party`, `first_able_index`, `able_count`, `has_able_pokemon`, `heal_all` |

| Solo `Player` | Métodos |
|---|---|
| nombre, ID de entrenador y colecciones | `name`, `trainer_number`, `set_trainer_number`, `pokedex`, `pc`, `day_care` |
| recibir | `receive_pokemon`, `deposit_to_pc`, `withdraw_from_pc` |
| medallas y flags | `add_badge`, `has_badge`, `badges`, `flags`, `has_flag`, `set_flag`, `clear_flag` |
| posición | `location`, `facing`, `front`, `last_center` |
| obediencia y PC | `obedience_level`, `pc_items` (objetos guardados en el PC) |
| mundo | `visited_maps`, `has_visited`, `mark_visited`, `repel_steps`, `tile_changes`, `change_tile` |

| Solo `Npc` | Métodos |
|---|---|
| datos | `name_key`, `trainer_class`, `reward`, `ai_id`, `active_per_side`, `dialogue_key` |

```python
player.swap_party(0, 1)
for badge in player.badges:
    print(badge)
```

`set_flag` del modelo no comprueba el nombre. `story.set` sí.

## Bag, PcStorage, DayCare, Pokedex

| Modelo | Métodos |
|---|---|
| `Bag` | `add`, `can_add`, `remove`, `count`, `has`, `empty`, `pocket(categoría)`, `entries` |
| `PcStorage` | `box_count`, `box_size`, `count`, `count_in_box`, `is_full`, `at`, `deposit`, `deposit_at`, `withdraw` |
| `DayCare` | `pokemon`, `full`, `empty`, `has_egg`, `egg`, `steps` |
| `Pokedex` | `status`, `mark_seen`, `mark_caught`, `seen_count`, `caught_count`, `total_species`, `entries` |

```python
for entry in player.bag.pocket(pokelib.ItemCategory.BALL):
    print(f"{entry.item_id} x{entry.quantity}")
print(f"{player.pokedex.caught_count}/{player.pokedex.total_species}")
```

## GameState

La partida entera: es lo que se guarda. Es un contenedor que mantiene juntos al jugador, el tiempo jugado, la hora del mundo y tus ajustes, así que guardar es una sola línea. Se crea con `new_game`. Para la explicación completa mira [Cómo razona la biblioteca](../guide/00-concepts.md#gamestate-la-partida-entera).

| Método | Hace |
|---|---|
| `player` | el jugador |
| `play_time_seconds`, `add_play_time` | tiempo jugado |
| `game_seconds` (assignable) | reloj de juego |
| `setting`, `set_setting`, `clear_setting`, `settings` | datos tuyos, texto por texto |

```python
state.set_setting("difficulty", "hard")
difficulty = state.setting("difficulty", "normal")
```

## Datos de juego

Son de solo lectura y llegan de `data`.

| Tipo | Contiene |
|---|---|
| `SpeciesData` | tipos, estadísticas base, habilidades, movimientos por nivel (`learnset`), movimientos por MT/MO (`machine_moves`), evoluciones, formas, encuentros, huevos |
| `MoveData` | tipo, categoría, potencia, precisión, PP, prioridad, objetivo, efectos |
| `AbilityData` | efectos |
| `ItemData` | categoría, precio, efectos, objeto equipado, caña, repelente |
| `Nature` | estadística que sube y que baja |
| `GrowthRate` | experiencia por nivel |
| `TypeChart` | tipos y eficacia |
| `TrainerData` | equipo, mochila, premio, IA, diálogos, `obedience_level` (para quien da medallas) |
| `ShopData`, `QuestData` | mercancía; condiciones, objetivos y premios |
| `GameConfig`, `BattleConfig`, `WorldConfig`, `NewGameConfig` | las reglas numéricas |

Los efectos son clases distintas, una por tipo. Con `isinstance` descubres qué hace un movimiento:

```python
for effect in game.data.move("ember").effects:
    if isinstance(effect, pokelib.InflictStatusEffect):
        print(pokelib.status_id(effect.status), f"{effect.chance_percent}%")
```

## Mundo

| Tipo | Contiene |
|---|---|
| `MapData` | casillas, edificios, salidas, entrenadores, eventos, personas, objetos |
| `TileData` | género (`Walkable`, `Blocked`, `Water`, `Air`, `Breakable`), movimiento requerido, encuentros |
| `BuildingData` | puerta, interior, tienda, servicios, fachada |
| `Location` | mapa, posición, edificio, punto de retorno |
| `WorldView` | todo lo necesario para dibujar la escena |
| `TileChange` | una casilla cambiada por Corte o Rompe Rocas |

```python
view = game.exploration.view(player)

for y in range(view.height):
    for x in range(view.width):
        print(view.tiles[y * view.width + x], end=" ")
```

## Combate

| Tipo | Contiene |
|---|---|
| `Battle` | el estado, de solo lectura: `turn`, `trainer(lado)`, `active(lado, puesto)`, `stage`, `weather`, `terrain`, `is_trapped`, `log`, `history` |
| `BattleAction` | `fight`, `switch_to`, `use_item`, `throw_ball`, `run`, con `.from(puesto)` y `.at(lado, puesto)` |
| `BattleSetup` | contra quién y en qué condiciones |
| `BattleEvent` | clave y parámetros: `key`, `has`, `number`, `text` |
| `BattleHistory` | movimientos usados, entradas, KO |
| `BattleMenu`, `BattlePrompt`, `BattleStep` | lo que da una sesión |

El lado 0 eres tú, el lado 1 es el rival.

## Errores

| Tipo | Cuándo |
|---|---|
| `DataError` | JSON incorrecto, id desconocido |
| `SaveError` | guardado ilegible o que no se puede escribir |
| `WorldError` | acción no posible en el mundo |

Índices fuera de los límites y cantidades negativas lanzan las excepciones estándar.
