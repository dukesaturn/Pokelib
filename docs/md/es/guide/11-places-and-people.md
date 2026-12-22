# 11. Personas, lugares e historia

[Italiano](../../it/guide/11-places-and-people.md) · [English](../../en/guide/11-places-and-people.md) · [Français](../../fr/guide/11-places-and-people.md) · [Índice](../00-index.md)

Aquí el mapa cobra vida. Todo se engancha a mapas y edificios; tu juego muestra los menús.

## En breve

| Quiero... | Uso |
|---|---|
| comprar | `shops().buy(player, "potion", 3)` |
| curar | `center().heal(player)` |
| saber quién te ve | `trainerEncounters().spotter(player)` |
| anotar un hecho | `story().set(player, "has_starter")` |
| gestionar las misiones | `quests().advance(player)` |
| hablar y recoger | `interactions().interact(player)` |

- **Eventos que se lanzan:** `shop_bought`, `center_healed`, `pc_deposit`, `trainer_challenged`, `victory`, `badge_earned`, `quest_started`, `quest_completed`, `story_flag_set`
- **Puedes cambiar:** las reglas con los [eventos](02-events.md); mercancía, entrenadores y misiones en los datos
- **Todos los detalles:** [historia y lugares](../reference/05-story-places.md)

## Tiendas

Un edificio indica su tienda (`"shop": "marlow_mart"`), y la tienda dice qué vende:

```json
{
  "id": "marlow_mart",
  "nameKey": "shop.name.marlow_mart",
  "stock": [
    { "item": "potion" },
    { "item": "ether", "price": 1500 }
  ]
}
```

```cpp
auto& shops = game->shops();
if (auto tienda = shops.shopHere(player)) {
    for (const auto& entrada : tienda->get().stock) {
        /* entrada.itemId, entrada.price */
    }
    const pokelib::TradeResult resultado = shops.buy(player, "potion", 3);
    shops.sell(player, "potion", 1);
}
```

`buy` y `sell` responden `Ok` o el motivo del no: `NotHere`, `NotInStock`, `NotEnoughMoney`, `BagFull`, `NotSellable`, `NotInBag`, `InvalidQuantity`. `canBuy`, `canSell` y `sellPrice` sirven para el menú. Se vende a `sellPercent` del precio (50 %).

## Centro Pokémon y PC

Un edificio ofrece servicios: `"services": ["heal", "pc"]`.

```cpp
auto& center = game->center();
if (center.canHeal(player))
    center.heal(player);
if (center.canUsePc(player)) {
    center.deposit(player, 1);       // del equipo al PC
    center.withdraw(player, 0, 0);   // caja, casilla
}
```

Quien se cura aquí recordará este Centro en caso de derrota.

### Abrir el PC y hojear las cajas

Para el menú del PC no hace falta tocar el modelo: el servicio ya tiene las operaciones.

```cpp
center.openPc(player);   // evento pc_opened: elige la caja con sitio
const std::size_t box = center.currentBox(player);   // qué caja está abierta
for (const pokelib::PcSlotView& casilla : center.boxContents(player, box))
    std::cout << casilla.slot << ": " << casilla.nickname << " (" << casilla.speciesId
              << ") Lv." << casilla.level << '\n';
center.selectBox(player, 2);       // cambia de caja (std::out_of_range si no existe)
center.withdraw(player, box, 0);   // retira la casilla 0
```

`openPc` elige la caja actual si tiene sitio, y si no la primera que lo tenga después de ella (dando la vuelta, volviendo al inicio). Si quieres otro criterio, sustituye el evento `pc_opened`.

### Los objetos en el PC

Cuando recoges un objeto y la mochila está llena no se pierde: va al **depósito de objetos del PC** (`player.pcItems()`, un `Bag` que se guarda con la partida).

```cpp
switch (center.receiveItem(player, "potion", 3)) {
    case pokelib::ItemDestination::Bag:
        break;   // en la mochila
    case pokelib::ItemDestination::Pc:
        break;   // mochila llena: en el PC
    case pokelib::ItemDestination::None:
        break;   // no cabe en ningún sitio
}

if (player.pcItems().count("potion") > 0) {
    /* muéstralo en el menú del PC */
}
```

Para devolver un objeto a la mochila usa los métodos de `Bag` (`pcItems().remove`, `bag().add`).

## Flags de historia

Un flag es un «ha ocurrido sí/no» guardado con la partida. Primero se declaran en `flags` de `world.json`, después:

```cpp
game->story().set(player, "has_starter");
game->story().has(player, "has_starter");
game->story().clear(player, "has_starter");
```

Su fuerza está en los datos: `requires` cierra puertas, salidas, entrenadores, eventos y misiones hasta que se cumplen las condiciones. `!` significa «todavía no».

```json
{
  "building": "marlow_hall",
  "x": 22,
  "y": 3,
  "requires": ["beat_flint"]
}
{
  "x": 0,
  "y": 15,
  "toMap": "route_1",
  "toX": 46,
  "toY": 8,
  "requires": ["has_starter", "!met_rival"]
}
```

La biblioteca crea algunos por sí sola, utilizables en cualquier `requires`: `defeated:<entrenador>`, `event:<evento>`, `descriptive:<escena>`.

## Personas y objetos en el suelo

En un archivo de mapa:

```json
"talkers": [
  {
    "id": "hiker",
    "text": "talk.route_1.hiker",
    "x": 4,
    "y": 8,
    "setsFlags": []
  }
],
"pickups": [
  {
    "id": "potion_1",
    "item": "potion",
    "quantity": 1,
    "x": 2,
    "y": 2
  }
]
```

Cuando el jugador pulsa «acción»:

```cpp
const auto encontrado = game->interactions().interact(player);

switch (encontrado.kind) {
    case pokelib::InteractionKind::Talk:
        game->localization().text(encontrado.textKey);
        break;
    case pokelib::InteractionKind::Pickup:
        break;   // ya está en la mochila
    case pokelib::InteractionKind::PickupToPc:
        break;   // mochila llena: ha ido al PC
    case pokelib::InteractionKind::PickupBagFull:
        break;   // mochila llena, se queda ahí
    case pokelib::InteractionKind::Event:
        game->events().run(player, encontrado.eventId);
        break;
    case pokelib::InteractionKind::Nothing:
        break;
}
```

## Entrenadores en el mapa

```json
"trainers": [
  {
    "trainer": "leader_flint",
    "x": 8,
    "y": 3,
    "facing": "down",
    "sight": 6,
    "setsFlags": ["beat_flint"],
    "badge": "boulder"
  }
]
```

El entrenador mira delante de sí hasta `sight` casillas; los muros y otros obstáculos tapan la vista.

```cpp
auto& desafios = game->trainerEncounters();
if (auto id = desafios.spotter(player)) {   // alguien te ha visto
    const auto resultado = desafios.challenge(player, *id, controller, observer);
    game->defeat().resolve(player, resultado);
}
```

Si ganas, `challenge` registra la victoria, establece los flags y entrega la medalla: el gimnasio está hecho. La medalla lanza `badge_earned`, que sube también el **nivel de obediencia** del jugador: el valor es `"obedienceLevel"` en el JSON del líder de gimnasio (por ejemplo 20 para Flint). Para desafiar a alguien hablando con él, usa `canChallenge(player, id)`. En los juegos por fotogramas usa [`battleSessions().trainer`](06-battles.md#combates-en-un-juego-por-fotogramas).

### Gimnasios y Liga Pokémon

El mundo de prueba de `tests/data/` (no `data/`, que no tiene contenidos de juego) tiene un circuito completo, todo en JSON que puedes copiar y cambiar:

| Dónde | Qué |
|---|---|
| Marlow | Flint (roca, `boulder`) y Vera (psíquico, `mind`) |
| Ciudad del Puerto | Marina (agua, `cascade`) y Volt (eléctrico, `spark`) |
| Cinderburgo | Brasa (fuego, `flame`) y Veneno (veneno, `toxin`) |
| Verdalia | Flora (planta, `leaf`) y Ráfaga (volador, `feather`), y la **Liga Pokémon** |

Un gimnasio es un edificio con un mapa interno y su líder colocado con `setsFlags` (`beat_<nombre>`) y `badge`, como Flint más arriba. Los nombres de las medallas son textos bajo `badge.<id>`.

La Liga es un edificio que requiere los ocho flags `beat_*` (`requires` en su colocación en `verdant`). Dentro, `league_inside` es una sala alta hecha de cinco cámaras: cuatro miembros del Alto Mando (`elite_nyx`, `elite_brann`, `elite_selene`, `elite_ignis`) y el campeón `champion_aurelio`. Cada cámara está cerrada por `exits` que requieren el flag del entrenador que hay dentro, así que no se puede evitar ningún combate:

```json
"exits": [
  {
    "x": 8,
    "y": 20,
    "toMap": "league_inside",
    "toX": 8,
    "toY": 19,
    "requires": ["beat_nyx"]
  }
]
```

Derrotar al campeón establece `league_champion` y abre la última sala, donde un evento al paso ejecuta `hall_of_fame` (la medalla `champion`, 20000 monedas, el flag `hall_of_fame`). Sustituye ese evento para hacer tu propia ceremonia.

## Eventos

Un evento es «algo que ocurre». Se pone en el mapa:

```json
"events": [
  {
    "event": "choose_starter",
    "x": 5,
    "y": 6,
    "trigger": "step",
    "requires": ["!has_starter"]
  },
  {
    "event": "notice_board",
    "x": 9,
    "y": 2,
    "trigger": "interact",
    "once": false
  }
]
```

`step` se activa al pisarlo, `interact` pulsando acción delante. `once` (normalmente verdadero) hace que ocurra una sola vez.

### Escribir un evento

Un evento es una pequeña clase: un id y un `run`.

```cpp
class ElegirInicial final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return "choose_starter";
    }

    void run(pokelib::EventContext& c) override {
        c.player.receivePokemon(c.game.pokemonFactory().create("charmander", 5));
        c.game.story().set(c.player, "has_starter");
    }
};

game->events().add(std::make_unique<ElegirInicial>());   // una vez, al arrancar
```

Dentro de `run` tienes todo el juego (`c.game`) y el jugador (`c.player`). Cómo se escriben, sustituyen y combinan los eventos se explica en el [capítulo 2](02-events.md).

```cpp
auto& eventos = game->events();
if (auto id = eventos.onStep(player))
    eventos.run(player, *id);
if (auto id = eventos.onInteract(player))
    eventos.run(player, *id);
for (const std::string& id : eventos.missing()) {
    /* el mapa lo usa pero no lo has escrito */
}
```

La frase que hay que mostrar es la clave `event.<id>`, que obtienes con `eventos.textKey(id)`.

### Los eventos ya listos

Además de los tuyos están los 46 estándar, para victorias, compras, curas, pasos y más: la lista está en el [capítulo 2](02-events.md#qué-momentos-existen).

## Misiones

```json
{
  "id": "first_steps",
  "nameKey": "quest.name.first_steps",
  "objectives": [
    {
      "id": "get_starter",
      "requires": ["has_starter"]
    },
    {
      "id": "beat_flint",
      "requires": ["beat_flint"]
    }
  ],
  "rewards": {
    "money": 500,
    "items": [
      { "item": "potion", "quantity": 3 }
    ]
  }
}
```

Los hitos son flags: no tienes que actualizar nada a mano. Un `requires` en la misión decide cuándo está disponible.

```cpp
auto& quests = game->quests();
quests.start(player, "first_steps");
for (const auto& t : quests.objectives(player, "first_steps")) {
    /* t.textKey, t.done */
}
if (quests.status(player, "first_steps") == pokelib::QuestStatus::Completable)
    quests.complete(player, "first_steps");   // entrega los premios
```

`available`, `active` y `completed` rellenan el diario. `advance(player)` inicia y completa por sí sola todo lo que puede, y te dice qué ha pasado.

## Escenas que detienen el mundo

Para la introducción, el Salón de la Fama, una secuencia: un `IDescriptiveEvent`. Mientras está activo el jugador no se mueve, y **decides tú cuándo ejecutar el código** (después de un fundido, por ejemplo).

```cpp
class Introduccion final : public pokelib::IDescriptiveEvent {
public:
    std::string id() const override {
        return "intro";
    }

    // la continuación
    void prepare(pokelib::DescriptiveContext& c) override {
        c.events.then("primer_regalo");
    }

    void run(pokelib::DescriptiveContext&) override { /* tu escena */ }
};

auto& escenas = game->descriptiveEvents();
escenas.add(std::make_unique<Introduccion>());
escenas.start(player, "intro");   // prepare(): mundo detenido
escenas.execute(player);          // run() y finish()
if (escenas.hasNext())
    escenas.startNext(player);
```

El evento en cola (`primer_regalo`) hay que añadirlo también con `add`. `frozen()` te dice si bloquear los controles, `hasRun` si la escena ya ha tenido lugar, `cancel()` lo anula todo.

Ejemplos: `shop_service_example`, `center_service_example`, `story_service_example`, `interaction_example`, `trainer_encounter_example`, `event_service_example`, `quest_example`, `descriptive_event_example`.

Siguiente: [12. El bucle de juego](12-game-loop.md)
