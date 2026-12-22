# 2. Eventos: las reglas del juego

[Italiano](../../../../it/porting/python/guide/02-events.md) · [English](../../../../en/porting/python/guide/02-events.md) · [Français](../../../../fr/porting/python/guide/02-events.md) · [Índice](../00-index.md) · [Referencia de los eventos](../reference/07-events.md)

Un evento es una pequeña clase que dice **qué ocurre en un momento dado**: cuando ganas, cuando compras, cuando entras en un mapa. La biblioteca registra 46 ya listos. Puedes sustituirlos, ampliarlos o acompañarlos con los tuyos.

Es la forma principal de hacer tuyo el juego sin tocar la biblioteca.

## Cómo funciona

```mermaid
flowchart LR
    tu["Tu juego: shops.buy"] --> servizio["El servicio comprueba que se pueda"]
    servizio --> evento["Evento shop_bought"]
    evento --> effetto["Dinero y objetos se mueven"]
```

El servicio comprueba. El evento actúa. Si cambias el evento, cambias la regla.

## Tu primer evento

Tres pasos: escribe la clase, regístrala al arrancar, deja que se lance.

```python
import pokelib


class DerrotaSuave(pokelib.GameEvent):
    def id(self):
        return "defeat"

    def run(self, context):
        context.player.heal_all()
```

```python
game.events.replace(DerrotaSuave())
```

A partir de ahora perder no cuesta dinero y no te mueve.

| Método | Cuándo usarlo |
|---|---|
| `replace` | para un id que ya existe (todos los estándar) |
| `add` | para un id nuevo, tuyo. Error si ya existe |
| `run(player, id, sujeto)` | para lanzarlo a mano. Error si el id no existe |

Registra tus eventos **justo después de `create_game_context`**, antes de `new_game` y de cargar una partida.

## Qué te llega en `run`

| Campo | Qué es |
|---|---|
| `c.game` | todos los servicios |
| `c.player` | el jugador |
| `c.subject` | de qué se habla: especie, objeto, mapa, entrenador |
| `c.index` | el puesto en el equipo, cuando hace falta |
| `c.amount` | una cantidad, por ejemplo cuántos has comprado |

## Añadir sin perder la regla base

`replace` tira la regla de serie. Para conservarla, llámala desde tu evento:

```python
class MusicaDeMapa(pokelib.GameEvent):
    def __init__(self):
        self.base = pokelib.StandardEvent("map_enter")

    def id(self):
        return "map_enter"

    def run(self, context):
        self.base.run(context)
        print("música de", context.subject)
```

```python
game.events.replace(MusicaDeMapa())
```

Cada id tiene **un solo evento**. Si quieres dos reacciones, ponlas en la misma clase.

## Darle a tu evento lo que necesita

Tu evento es un objeto tuyo: pásale en su `__init__` tu sistema de audio, los menús, lo que quieras.

```python
class Sonidos:
    def suena(self, name):
        print("sonido", name)


class FanfarriaMedalla(pokelib.GameEvent):
    def __init__(self, sonidos):
        self.sonidos = sonidos
        self.base = pokelib.StandardEvent("badge_earned")

    def id(self):
        return "badge_earned"

    def run(self, context):
        self.base.run(context)
        self.sonidos.suena("medalla_" + context.subject)
```

```python
sonidos = Sonidos()
game.events.replace(FanfarriaMedalla(sonidos))
```

`sonidos` debe vivir tanto como `game`.

## Qué momentos existen

Cada id está disponible también como regla estándar: `pokelib.StandardEvent("shop_bought")` la construye y su `run(context)` hace lo que hace la biblioteca. Vale para todos.

### Los que contienen una regla

Si los sustituyes, **esa cosa la tienes que hacer tú**.

| Id | Se lanza cuando | Regla de serie |
|---|---|---|
| `new_game` | `new_game` | dotación de `newgame.json` |
| `defeat` | `defeat.resolve` | quita dinero, cura, te devuelve atrás |
| `victory` | derrotas a un entrenador | evoluciones, flags, medalla |
| `wild_victory`, `caught`, `fled` | termina un combate salvaje | evoluciones |
| `level_up` | sube un nivel | más amistad |
| `pokemon_fainted` | uno de los tuyos queda KO | amistad -1 |
| `evolution` | una evolución | Pokédex |
| `step_taken` | un paso | guardería y huevos |
| `egg_hatched` | eclosiona un huevo | Pokédex, amistad 120 |
| `shop_bought`, `shop_sold` | `shops.buy`, `sell` | dinero y objetos se mueven |
| `center_healed` | `center.heal` | cura y recuerda el Centro |
| `pc_deposit`, `pc_withdraw` | `center.deposit`, `withdraw` | mueve el Pokémon |
| `quest_started`, `quest_completed` | `quests` | inicia, premia y cierra |
| `pokemon_received`, `trade_completed` | regalos e intercambios | Pokédex |
| `starter_chosen` | `gifts.choose_starter` | flag `has_starter` |
| `map_enter` | llegas a un mapa | mapa visitado, útil para Vuelo |
| `building_enter`, `building_exit`, `fly_to` | edificios y Vuelo | gira al jugador; `fly_to` lo mueve también al destino |
| `game_loaded` | cargas una partida | si el mapa ya no existe, vuelves al inicio |
| `item_found` | recoges un objeto del suelo | lo mete en la mochila o, si está llena, en el PC |
| `badge_earned` | medalla nueva | sube la obediencia (el nivel viene del líder de gimnasio) |
| `pc_opened` | `center.open_pc` | abre el PC en la caja que tiene sitio |
| `heal_party`, `hall_of_fame` | los pones en un mapa | cura; premios de la Liga |

### Los listos para rellenar

De serie no hacen nada. Son los lugares para textos, sonidos, escenas y objetivos, y se pueden [observar](#observar-los-eventos-desde-el-juego).

| Id | Se lanza cuando |
|---|---|
| `map_exit` | dejas un mapa |
| `talk` | hablas con alguien |
| `status_applied`, `status_cured` | un Pokémon tuyo recibe o pierde un estado en combate (`subject` es el id del estado) |
| `shiny_found` | aparece un variocolor |
| `trainer_challenged` | empieza un desafío |
| `game_won` | Liga ganada |
| `level_cap_reached`, `move_learn_requested` | nivel máximo, movimiento en espera |
| `friendship_changed`, `item_used` | amistad, objeto usado |
| `field_move_used` | Surf y similares |
| `time_of_day_changed` | cambia la franja horaria |
| `story_flag_set`, `game_saved` | flag nuevo, guardado |

## Observar los eventos desde el juego

También los eventos vacíos se pueden observar: el juego se suscribe y recibe una notificación **después** de cada evento, sea cual sea, con id, `subject`, `index` y `amount`.

```python
def on_notice(notice, player):
    if notice.id == "badge_earned":
        show_badge(notice.subject)

    if notice.id == "map_enter":
        change_music(notice.subject)


handle = game.events.add_observer(on_notice)
```

`remove_observer(handle)` la quita. La función se ejecuta en el hilo que ha lanzado el evento: con `battle_sessions` los del combate salen del hilo del combate, así que encola los mensajes en lugar de dibujar allí.

## Por qué no se lanza mi evento

Los eventos se lanzan desde los **servicios**. Si llamas a los modelos o a los niveles bajos, te los saltas.

| Si llamas a | No se lanza | Llama en cambio a |
|---|---|---|
| `pokemon.evolve_to` | `evolution` | `evolutions.evolve` |
| `pokemon.change_friendship` | `friendship_changed` | `friendship.change` |
| `player.receive_pokemon` | `pokemon_received` | `gifts.give` |
| `player.deposit_to_pc` | `pc_deposit` | `center.deposit` |
| `player.set_flag` | `story_flag_set` | `story.set` |
| `world.move` | `step_taken`, `map_enter` | `exploration.step` |
| `item_service.use_from_bag` | `item_used` | `item_service.use_on_party` |
| `battle_engine.run` contra salvajes | `wild_victory`, `caught`, `fled` | añade `exploration.finish_wild` |
| `save_service.save` | `game_saved` | `save_service.save_game` |

Con `battle_sessions` el combate corre en otro hilo, y con él los eventos que se lanzan durante el combate.

## Eventos en el mapa

Son eventos con un id tuyo, escrito en el archivo del mapa: un cartel, un encuentro de historia, el inicial. Mira [Personas, lugares e historia](11-places-and-people.md#eventos).

## Los otros dos «eventos»

| Nombre | Qué es | Dónde |
|---|---|---|
| `BattleEvent` | un mensaje del combate («ha usado Ascuas») que hay que mostrar | [Combates](06-battles.md#mostrar-los-eventos) |
| `DescriptiveEvent` | una escena con el mundo detenido (introducción, ceremonia) | [Escenas](11-places-and-people.md#escenas-que-detienen-el-mundo) |

## Cambiar el resto

Los eventos cubren las reglas. Para todo lo demás:

| Quiero cambiar | Cómo |
|---|---|
| números, especies, mapas, textos | los [datos JSON](09-your-content.md) |
| las elecciones en combate | tu `BattleController` |
| la IA rival | `battle_ais.add`, [aquí](06-battles.md#el-rival-la-ia) |
| cuándo está permitida una acción | una clase tuya que guarde el servicio, compruebe antes y después lo llame |

Los servicios no se pueden sustituir dentro de la biblioteca: `create_game_context` los crea por sí mismo.

Siguiente: [3. Pokémon](03-pokemon.md)
