# 5. Historia y lugares

[← Referencia](00-index.md)

Capítulo de la guía: [Personas, lugares e historia](../guide/11-places-and-people.md).

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [StoryService: `story`](#storyservice-story) | Los flags de la historia |
| [QuestService: `quests`](#questservice-quests) | Misiones y premios |
| [EventService: `events`](#eventservice-events) | Registra, sustituye y ejecuta eventos |
| [DescriptiveEventService: `descriptive_events`](#descriptiveeventservice-descriptive_events) | Escenas que detienen el mundo |
| [ShopService: `shops`](#shopservice-shops) | Comprar y vender |
| [CenterService: `center`](#centerservice-center) | Centro Pokémon y PC |
| [DefeatService: `defeat`](#defeatservice-defeat) | Qué ocurre si pierdes |
| [TrainerEncounterService: `trainer_encounters`](#trainerencounterservice-trainer_encounters) | Los entrenadores en el mapa |

## StoryService: `story`

### Métodos

| Método | Hace |
|---|---|
| `has`, `set`, `clear` | un flag |
| `satisfied(player, requisitos)` | todos verdaderos; `!flag` significa "todavía no" |
| `defeated_flag(idEntrenador)` | el nombre del flag de victoria |

`set` y `clear` solo aceptan flags declarados en `config/world.json`. Un flag nuevo ejecuta `story_flag_set`.

### Ejemplo

```python
if not game.story.satisfied(player, {"!hall_of_fame"}):
    "Eres el campeón\n"
```

### Qué puedes hacer

Caminos bloqueados, puertas cerradas, diálogos que cambian.

### Sustituir

No.

### Usado por la biblioteca en

Mundo, interacciones, eventos, misiones, entrenadores.

## QuestService: `quests`

### Métodos

| Método | Hace |
|---|---|
| `status(player, id)` | `Unavailable`, `Available`, `Active`, `Completable`, `Completed` |
| `objectives(player, id)` | los objetivos y si están hechos |
| `start`, `complete` | a mano: comprueban, y después lanzan el evento |
| `mark_started`, `grant_rewards` | acciones puras, usadas por los eventos `quest_started` y `quest_completed`: marcan la misión y entregan los premios (dinero, objetos, flags) |
| `available`, `active`, `completed` | listas |
| `advance(player)` | inicia y completa todo lo posible |

Ejecuta `quest_started` y `quest_completed`. Un premio que no cabe en la mochila acaba en `not_given`.

### Ejemplo

```python
progress = game.quests.advance(player)

for quest_id in game.quests.active(player):
    for objective in game.quests.objectives(player, quest_id):
        mark = "[x] " if objective.done else "[ ] "

        print(mark + game.localization.text(objective.text_key))
```

### Qué puedes hacer

Diario de misiones, notificaciones. Sin `advance` puedes hacer que las acepte a mano un NPC.

### Sustituir

Las misiones están en `quests/*.json`. `complete` comprueba que se pueda, y después los premios los entrega el evento `quest_completed`: sustitúyelo para premios distintos. Si lo sustituyes y quieres conservar los premios estándar, llama a `quests.grant_rewards(player, id)`: entrega los premios y establece el flag `quest:<id>:completed`.

### Usado por la biblioteca en

Ninguno. Basta un envoltorio.

## EventService: `events`

### Métodos

| Método | Hace |
|---|---|
| `add(evento)` | registra; error si el id ya existe |
| `replace(evento)` | registra o sustituye |
| `has`, `missing()` | `missing` enumera los eventos usados por los mapas y no registrados |
| `run(player, id, sujeto, índice)` o `run(player, id, EventPayload)` | ejecuta; error si el id no existe |
| `on_step`, `on_interact` | qué evento de mapa se activa |
| `has_run`, `text_key` | si ya ha ocurrido, y la clave del texto |
| `add_observer(función)`, `remove_observer(entrada)` | escucha **todos** los eventos, también los vacíos. La función recibe un `EventNotice` (`id`, `subject`, `index`, `amount`) y el jugador, **después** de que el evento haya hecho su parte. Corre en el hilo que ha lanzado el evento |

### Sustituir

**Sustituir un evento:** `replace`. Mira [eventos](07-events.md).

```python
for id in game.events.missing():
    print(f"Falta el evento {id}")
```

### Usado por la biblioteca en

Casi todos los servicios. El servicio no se sustituye, los eventos individuales sí.

## DescriptiveEventService: `descriptive_events`

Escenas que detienen el mundo, en dos tiempos.

### Métodos

| Método | Hace |
|---|---|
| `add(escena)` | registra; no se puede sustituir |
| `start(player, id)` | llama a `prepare` |
| `execute(player)` | llama a `run` y después a `finish` |
| `then(id)`, `has_next`, `start_next` | cadena de escenas |
| `cancel()` | lo anula todo |
| `active`, `phase`, `frozen`, `has_run` | estado |

### Ejemplo

```python
class Intro(pokelib.DescriptiveEvent):
    def id(self):
        return "intro"

    def run(self, context):
        context.player.add_money(100)
```

```python
game.descriptive_events.add(Intro())
game.descriptive_events.start(player, "intro")
game.descriptive_events.execute(player)
```

Entre `start` y `execute` el mundo está detenido: muestras la escena con calma.

### Usado por la biblioteca en

`world`, para bloquear el movimiento.

## ShopService: `shops`

### Métodos

| Método | Hace |
|---|---|
| `shop_here(player)` | la tienda del edificio en el que estás |
| `sell_price(objeto)` | precio de venta |
| `can_buy`, `buy`, `can_sell`, `sell` | devuelven un `TradeResult` |
| `settle_purchase`, `settle_sale` | acciones puras: mueven dinero y objetos, sin comprobaciones ni eventos |

`buy` y `sell` comprueban, y después el intercambio de dinero y objetos lo hacen los eventos `shop_bought` y `shop_sold`, que llaman a `settle_purchase` y `settle_sale`. Así un evento tuyo puede hacer «el trabajo estándar y después otra cosa» llamando precisamente a esas.

### Ejemplo

```python
shop = game.shops.shop_here(player)

if shop:
    for entry in shop.stock:
        print(entry.item_id, entry.price)

if game.shops.buy(player, "potion", 3) == pokelib.TradeResult.NOT_ENOUGH_MONEY:
    print("Not enough money")
```

### Sustituir

Mercancía y precios en `shops/*.json`, porcentaje de venta en `config/world.json`. El intercambio se cambia sustituyendo `shop_bought` y `shop_sold`. Para prohibir una acción usa el [envoltorio](00-index.md#el-envoltorio).

Por ejemplo, mitad de precio mientras haya un flag guardado:

```python
class Discount(pokelib.GameEvent):
    def id(self):
        return "shop_bought"

    def run(self, context):
        shop = context.game.shops.shop_here(context.player)

        if not shop:
            return

        for entry in shop.stock:
            if entry.item_id == context.subject:
                price = entry.price * context.amount

                if context.player.has_flag("sale"):
                    price //= 2

                context.player.spend_money(price)
                context.player.bag.add(context.subject, context.amount)
```

```python
game.events.replace(Discount())
player.set_flag("sale")
```

### Usado por la biblioteca en

Ninguno. Basta un envoltorio.

## CenterService: `center`

Tiene **tres niveles** de métodos, como cada servicio ([explicación](../guide/00-concepts.md#3-los-servicios-dos-niveles)).

### Métodos

| Nivel | Métodos | Hacen |
|---|---|---|
| comprobaciones | `can_heal`, `can_use_pc` | dicen si estás en un edificio con ese servicio |
| puntos de entrada | `heal`, `open_pc`, `deposit`, `withdraw` | comprueban y **lanzan el evento** |
| acciones puras | `restore`, `store`, `fetch`, `open_storage`, `select_box` | actúan, sin comprobaciones ni eventos |
| lecturas | `current_box`, `box_contents` | ningún cambio |
| objetos | `receive_item` | mete un objeto en la mochila o en el PC |

| Punto de entrada | Evento | Acción que ejecuta |
|---|---|---|
| `heal` | `center_healed` | `restore`: cura al equipo y recuerda el Centro |
| `open_pc` | `pc_opened` | `open_storage`: elige la caja con sitio (la actual, luego la siguiente) |
| `deposit(player, índiceEquipo)` | `pc_deposit` | `store`: mueve el Pokémon a una caja |
| `withdraw(player, caja, casilla)` | `pc_withdraw` | `fetch`: mueve el Pokémon de la caja al equipo |

`receive_item(player, objeto, cantidad)` devuelve un `ItemDestination`: `Bag` (en la mochila), `Pc` (en el depósito `player.pc_items`, porque la mochila estaba llena) o `None` (no cabía en ningún sitio). Es lo que hace el evento `item_found`.

Para dibujar el PC: `box_contents(player, caja)` da un `list[PcSlotView]` con `slot`, `species_id`, `nickname` y `level` de cada casilla ocupada; `current_box` dice qué caja está abierta y `select_box` la cambia (`IndexError` si no existe).

### Ejemplo

```python
if game.center.can_heal(player):
    game.center.heal(player)
if game.center.can_use_pc(player):
    game.center.open_pc(player)
    box = game.center.current_box(player)
    for slot in game.center.box_contents(player, box):
        print(f"{slot.slot}: {slot.nickname} Lv.{slot.level}")
    game.center.withdraw(player, box, 0)
```

### Sustituir

`heal`, `deposit` y `withdraw` comprueban el sitio, y después actúa el evento. Sustituye `center_healed` para una cura de pago, `pc_deposit` o `pc_withdraw` para reglas sobre el PC, `pc_opened` para elegir otra caja al abrir, `item_found` para otro destino de los objetos. En `pc_withdraw`, `index` es la caja y `amount` la casilla. Qué edificios curan se decide en `buildings/*.json`.

### Usado por la biblioteca en

Exploración (`view().can_heal`) y el evento `item_found`.

## DefeatService: `defeat`

`resolve(player, resultado)` actúa solo si has perdido. `handle_defeat(player)` actúa siempre. Ambos ejecutan el evento `defeat` y dicen cuánto has perdido y dónde estás.

### Ejemplo

```python
defeat = game.defeat.resolve(player, pokelib.BattleOutcome.LOST)
if defeat:
    print(defeat.money_lost)
```

### Sustituir

Porcentaje, máximo y destino en `config/world.json`. Para otras reglas sustituye el evento `defeat`.

### Usado por la biblioteca en

Ninguno. Basta un envoltorio.

## TrainerEncounterService: `trainer_encounters`

### Métodos

| Método | Hace |
|---|---|
| `spotter(player)` | quién te ve |
| `is_active`, `defeated`, `can_challenge` | estado |
| `challenge(player, id, controller, observer)` | combate, con `trainer_challenged` y `victory` |

### Ejemplo

```python
automatic = game.battle_ais.create_controller("greedy")
id = game.trainer_encounters.spotter(player)
if id:
    game.trainer_encounters.challenge(player, id, automatic)
```

### Sustituir

Posición, vista, medalla y flags están en el mapa. Para cambiar qué ocurre después de la victoria sustituye `victory`.

### Usado por la biblioteca en

Exploración y sesiones de combate.
