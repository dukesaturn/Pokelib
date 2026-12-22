# 7. Eventos

[← Referencia](00-index.md)

Hay tres familias, distintas entre sí.

| Familia | Qué es | La escribes para |
|---|---|---|
| `GameEvent` | una regla que se activa en un momento | cambiar lo que ocurre |
| `BattleEvent` | un mensaje del combate | mostrar el combate |
| `DescriptiveEvent` | una escena con el mundo detenido | contar |

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [GameEvent](#gameevent) | La regla de una acción (la puedes sustituir) |
| [Eventos de combate](#eventos-de-combate) | Los recibe `BattleObserver` |
| [Escenas](#escenas) | Mira [DescriptiveEventService](05-story-places.md#descriptiveeventservice-descriptive_events) |

## GameEvent

Tiene dos métodos: `id` y `run(context)`. `EventContext` lleva `game`, `player`, `subject`, `index` (posición en el equipo, o `None`) y `amount` (una cantidad).

Después de cada ejecución el jugador recibe el flag `event:<id>`.

### Eventos estándar

Están **todos ya registrados** cuando creas el contexto. Se cambian con `replace`; `add` sirve solo para tus ids.

Sustituir un evento significa sustituir su regla. Si reescribes `shop_bought` y no quitas el dinero, la compra no cuesta nada y no entrega nada.

La clase de cada evento tiene el nombre del id (`shop_bought` es `ShopBoughtEvent`) y `pokelib.StandardEvent(id)` construye la regla estándar.

#### Partida y combate

| Id | Cuándo | `subject` | Qué hace de base |
|---|---|---|---|
| `new_game` | `new_game` | | equipo, mochila, dinero, flags y posición de `newgame.json` |
| `defeat` | `defeat.resolve` | | quita dinero, cura, mueve |
| `victory` | entrenador derrotado | id del entrenador | evoluciones, flags, medalla |
| `wild_victory`, `caught`, `fled` | fin de combate salvaje | especie | evoluciones |
| `trainer_challenged` | inicio del desafío | id del entrenador | nada |
| `level_up` | subida de nivel (`index`) | especie | amistad |
| `level_cap_reached` | nivel máximo (`index`) | especie | nada |
| `move_learn_requested` | movimiento en espera en combate | especie | nada |
| `pokemon_fainted` | un Pokémon tuyo queda KO (`index`) | especie | amistad -1 |
| `evolution` | después de una evolución | nueva especie | marca en la Pokédex |
| `status_applied` | un Pokémon tuyo recibe un estado en combate (`index`) | id del estado | nada |
| `status_cured` | un Pokémon tuyo se cura de un estado en combate (`index`) | id del estado | nada |
| `badge_earned` | medalla nueva (`amount` = nivel) | id de la medalla | **sube la obediencia** |

`wild_victory`, `caught` y `fled` se lanzan con `battle_sessions.wild` o con `exploration.finish_wild`.

#### Mundo

| Id | Cuándo | `subject` | Qué hace de base |
|---|---|---|---|
| `step_taken` | cada paso | id del mapa | guardería y huevos |
| `map_enter` | cambio de mapa | id del mapa | marca el mapa como visitado |
| `map_exit` | cambio de mapa | id del mapa | nada |
| `building_enter`, `building_exit` | edificio | id del edificio | gira al jugador hacia arriba o hacia abajo |
| `talk` | diálogo | clave del texto | nada |
| `item_found` | objeto recogido (`amount`) | id del objeto | **mochila**, o PC si está llena |
| `shiny_found` | salvaje variocolor | especie | nada |
| `field_move_used` | movimiento para desplazarse | id del movimiento | nada |
| `fly_to` | Vuelo | id del mapa | mueve al jugador al destino y lo gira hacia abajo |
| `time_of_day_changed` | cambio de franja | id de la franja | nada |

#### Lugares, colecciones e historia

| Id | Cuándo | `subject` | Qué hace de base |
|---|---|---|---|
| `shop_bought` | `shops.buy` (`amount`) | id del objeto | **paga y entrega** |
| `shop_sold` | `shops.sell` (`amount`) | id del objeto | **quita y cobra** |
| `center_healed` | `center.heal` | id del mapa | **cura** y recuerda el Centro |
| `pc_opened` | `center.open_pc` | id del mapa | **abre la caja** con sitio |
| `pc_deposit` | `center.deposit` (`index`) | especie | **deposita** |
| `pc_withdraw` | `center.withdraw` (`index` caja, `amount` casilla) | especie | **retira** |
| `quest_started` | `quests.start` | id de la misión | **inicia** la misión |
| `quest_completed` | `quests.complete` | id de la misión | **premios** y cierre |
| `pokemon_received` | `gifts.give` | especie | Pokédex |
| `starter_chosen` | `gifts.choose_starter` | especie | flag `has_starter` |
| `trade_completed` | intercambio, una vez por jugador | especie recibida | Pokédex |
| `egg_hatched` | huevo eclosionado (`index`) | especie | Pokédex, amistad 120 |
| `item_used` | `use_on_party` | id del objeto | nada |
| `friendship_changed` | amistad (`index`) | especie | nada |
| `story_flag_set` | flag nuevo | el flag | nada |
| `game_won` | Liga ganada | `champion` | nada |
| `game_saved` | `save_game` | id del mapa | nada |
| `game_loaded` | carga | | si el mapa no existe, te devuelve al inicio |
| `heal_party` | desde un mapa | | cura al equipo |
| `hall_of_fame` | desde un mapa | | medalla `champion`, 20000, `game_won` |

Los eventos «nada» existen para que los rellenes tú (textos, sonidos, escenas) y se pueden [observar](../guide/02-events.md#observar-los-eventos-desde-el-juego) sin sustituirlos.

### Ejemplo

Sustituir desde cero:

```python
class SoftDefeat(pokelib.GameEvent):
    def id(self):
        return "defeat"

    def run(self, context):
        context.player.heal_all()
```

```python
game.events.replace(SoftDefeat())
```

Mantener la regla de base y añadir otra:

```python
class VictoryWithPrize(pokelib.GameEvent):
    def __init__(self):
        self.standard = pokelib.StandardEvent("victory")

    def id(self):
        return "victory"

    def run(self, context):
        self.standard.run(context)
        context.player.bag.add("potion", 1)
```

```python
game.events.replace(VictoryWithPrize())
```

Para añadir algo a un evento que no hace nada basta sustituirlo:

```python
class MapMusic(pokelib.GameEvent):
    def __init__(self):
        self.standard = pokelib.StandardEvent("map_enter")

    def id(self):
        return "map_enter"

    def run(self, context):
        self.standard.run(context)
        print("música de", context.subject)
```

```python
game.events.replace(MapMusic())
```

Hay **un solo evento por id**. Si necesitas dos reacciones, ponlas en la misma clase.

### Eventos de mapa

Son eventos con un id tuyo, escrito en el mapa: se activan al paso o con la tecla de acción. El texto es la clave `event.<id>`. `events.missing()` enumera los olvidados. Mira la [guía](../guide/11-places-and-people.md#escribir-un-evento).

### Qué puedes hacer

Objetivos, música por mapa, estadísticas, guardado automático, reglas económicas tuyas.

## Eventos de combate

Los recibe `BattleObserver`. `describe_battle_event(evento, localization)` los transforma en frases.

| Momento | Claves |
|---|---|
| inicio y fin | `start_wild`, `start_trainer`, `battle_won`, `battle_lost`, `ran_away`, `cannot_escape`, `money_gained` |
| campo | `send_out`, `switch_out`, `fainted`, `form_changed`, `transformed`, `move_copied` |
| movimientos | `move_used`, `missed`, `no_effect`, `no_moves_left`, `charging`, `hit_count`, `one_hit_ko` |
| daño | `damage`, `critical`, `super_effective`, `not_very_effective`, `drained`, `recoil`, `hurt_itself`, `residual_damage` |
| estados | `status_inflicted`, `status_failed`, `status_cured`, `asleep`, `woke_up`, `frozen_solid`, `thawed`, `full_paralysis`, `flinched` |
| estados volátiles | `confusion_inflicted`, `confused`, `confusion_ended`, `infatuated`, `in_love`, `immobilized_by_love`, `trapped`, `trap_damage`, `trap_ended` |
| estadísticas | `stat_rose`, `stat_rose_sharply`, `stat_fell`, `stat_fell_sharply`, `stat_cant_go_higher`, `stat_cant_go_lower` |
| protecciones | `protect_up`, `protected`, `protect_failed`, `screen_up`, `screen_ended` |
| clima y campo | `weather_started`, `weather_ended`, `weather_damage`, `terrain_started`, `terrain_ended`, `terrain_heal`, `terrain_blocked` |
| habilidades y objetos | `ability_activated`, `ability_immune`, `ability_blocked`, `held_item_used`, `held_item_heal`, `held_item_survived`, `held_item_recoil`, `held_item_contact` |
| mochila y captura | `item_used`, `foe_item_used`, `hp_restored`, `revived`, `ball_thrown`, `ball_shakes`, `broke_free`, `caught`, `sent_to_pc` |
| crecimiento | `exp_gained`, `level_up`, `move_learned`, `wants_to_learn` |

Los parámetros más comunes son `side`, `slot`, `index`, `species`, `nickname`, `hp`, `max_hp`, `move` y `amount`. Comprueba con `has` antes de leerlos.

**Sustituir:** las frases se cambian en `locales/`, en la entrada `battle.<clave>`. Las claves son fijas.

## Escenas

Mira [DescriptiveEventService](05-story-places.md#descriptiveeventservice-descriptive_events). Se añaden pero no se sustituyen. No hay escenas ya listas.
