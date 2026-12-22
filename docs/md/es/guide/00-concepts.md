# 0. Cómo razona la biblioteca

[Italiano](../../it/guide/00-concepts.md) · [English](../../en/guide/00-concepts.md) · [Français](../../fr/guide/00-concepts.md) · [Índice](../00-index.md) · [Primeros pasos](01-first-steps.md)

Este capítulo no te enseña una función: te explica **cómo está hecha la biblioteca**, cuáles son sus piezas y cómo hablan entre sí. Si lo lees una vez, todos los demás capítulos se vuelven obvios. Si te lo saltas y luego te preguntas «¿pero este dato dónde vive?» o «¿pero quién ejecuta esta regla?», la respuesta está aquí.

Es largo a propósito. Cada sección se puede leer por separado.

## El mapa en una página

Pokélib está hecha de **cinco familias de cosas**. Todo lo demás es un caso particular de una de ellas.

| Familia | Ejemplos | Para qué sirve | Quién la crea |
|---|---|---|---|
| **Contexto** | `IGameContext` | el único punto de entrada: de él obtienes todo lo demás | tú, con `createGameContext()` |
| **Datos** | `IDataRepository`, los archivos JSON | describen el *mundo posible*: qué especies, movimientos y mapas existen | la biblioteca, leyendo `data/` |
| **Modelos** | `Pokemon`, `Player`, `Bag`, `PcStorage`, `Pokedex`, `GameState` | describen el *mundo real de la partida*: este Pokémon, esta mochila | los servicios (a veces tú) |
| **Servicios** | `IShopService`, `ICenterService`, `IBattleEngine`... | **saben hacer las cosas**: comprueban si se puede y tienen las acciones puras | el contexto |
| **Eventos** | `IGameEvent` y las 46 clases estándar | **deciden qué ocurre** cuando pasa algo, llamando a los servicios | la biblioteca (y tú, si los sustituyes) |

```mermaid
flowchart TD
    tu["Tu juego"] -->|"llama"| ctx["IGameContext"]
    ctx --> srv["Servicios<br/>(comprobaciones + acciones)"]
    srv -->|"lee"| dati["Datos JSON<br/>(solo lectura)"]
    srv -->|"modifica"| mod["Modelos<br/>(Player, Pokemon, GameState...)"]
    srv -->|"lanza"| ev["Eventos<br/>(la regla)"]
    ev -->|"llama a las acciones de los"| srv
    ev -.->|"avisa"| oss["Observadores<br/>(tu juego)"]
```

La frase que hay que recordar es esta:

> **Los servicios exponen la lógica. Los eventos la ejecutan, cuando llega el momento.**

El resto del capítulo la desarrolla.

## 1. Datos y partida son dos mundos distintos

Esta es la distinción más importante y la más olvidada.

- Los **datos** son todo lo que está escrito en los archivos JSON: «existe la especie Charmander, tiene estas estadísticas base, aprende Ascuas en el nivel 7». Son iguales para todos los jugadores, no cambian mientras se juega, se leen con `game->data()` y **no se guardan** (ya están en los archivos del juego).
- La **partida** es todo lo que pertenece a *este* jugador: «tiene un Charmander de nivel 12 que se llama Llama, tiene 3 pociones, ha derrotado a Flint». Cambia a cada paso, se crea con `newGame`, y **se guarda**.

```cpp
// dato: siempre igual
const pokelib::SpeciesData& especie = game->data().species("charmander");
// partida: es TU Charmander
pokelib::Pokemon llama = game->pokemonFactory().create("charmander", 12);
```

Consecuencias prácticas:

- Añadir una especie = escribir un JSON. No hace falta recompilar ni tocar el guardado.
- Un guardado no contiene las estadísticas de Charmander: contiene solo «un Charmander de nivel 12 con estos IV». Por eso, si **quitas** una especie de los datos después de publicar el juego, los guardados antiguos que la contienen se rechazan (mira [Guardar y cargar](08-saving.md)).
- Todos los modelos de partida conservan una referencia a los datos. Por eso el contexto debe **vivir más** que cualquier `Pokemon`, `Player` o `GameState` que haya producido. En la práctica: crea el contexto al inicio del programa y destrúyelo al final.

## 2. `IGameContext`: la puerta de entrada

```cpp
#include "pokelib/Services.hpp"

auto game = pokelib::createGameContext();
```

`createGameContext()` hace tres cosas, todas de golpe:

1. encuentra los datos (los incrustados en la biblioteca, o una carpeta de override tuya: mira [Tus contenidos](09-your-content.md));
2. los **lee y los valida todos**: si un archivo está mal (un movimiento que no existe, un nivel negativo) la creación falla enseguida con un `DataError` que dice el archivo y el campo. Un juego en ejecución nunca se encuentra con datos válidos a medias;
3. construye todos los servicios y registra los 46 eventos estándar.

Puedes pasar opciones:

```cpp
pokelib::GameOptions opciones;
opciones.language = "es";      // idioma de los textos
opciones.randomSeed = 12345;   // azar repetible (útil en los tests)
// tus JSON, que ganan sobre los de serie
opciones.dataOverrideDirectory = "mi_juego/data";
auto game = pokelib::createGameContext(opciones);
```

`IGameContext` es solo una **lista de accesores**: `data()`, `localization()`, `random()`, `pokemonFactory()`, `itemService()`, `trainerFactory()`, `battleEngine()`, `battleSessions()`, `clock()`, `world()`, `exploration()`, `events()`, `shops()`, `center()`, `quests()`, `saveService()`, `pokedex()`, `obedience()`, `friendship()`, `evolutions()`, `gifts()` y así sucesivamente. No contiene reglas: las reglas están en los servicios y en los eventos.

¿Por qué es una interfaz abstracta y no una clase? Porque así puedes escribir tus tests con un contexto falso, y porque la biblioteca puede cambiar la implementación sin que tu código se entere. Por el mismo motivo **no puedes sustituir un servicio dentro de la biblioteca**: `createGameContext` los crea por sí mismo. Lo que sí puedes sustituir son los **eventos**, que son el lugar adecuado para cambiar las reglas (mira [Eventos](02-events.md)).

## 3. Los servicios: dos niveles

Cada servicio (`IShopService`, `ICenterService`, `IFriendshipService`...) es una clase abstracta con métodos en **dos niveles**:

| Nivel | Qué hace | Ejemplo | ¿Lanza un evento? |
|---|---|---|---|
| **Comprobaciones** | responde «¿se puede?» sin cambiar nada | `shops().canBuy(...)`, `center().canHeal(...)`, `center().canUsePc(...)` | no |
| **Acciones puras** | cambia los modelos, sin comprobar ni avisar | `shops().settlePurchase(...)`, `center().restore(...)`, `center().fetch(...)` | no |
| **Punto de entrada** | comprueba y después **lanza el evento** | `shops().buy(...)`, `center().heal(...)`, `center().withdraw(...)` | **sí** |

El punto de entrada es el que suele llamar tu juego. Siempre hace lo mismo en tres pasos:

```mermaid
flowchart LR
    a["buy(player, 'potion', 3)"] --> b{"canBuy?"}
    b -- no --> c["devuelve un resultado que dice por qué no<br/>no pasa nada"]
    b -- sí --> d["lanza el evento<br/>shop_bought"]
    d --> e["el evento llama a<br/>shops().settlePurchase"]
    e --> f["dinero y mochila cambian"]
```

¿Por qué toda esta estructura en lugar de una sola función que lo haga todo? Por tres razones:

1. **Cambiar una regla sin reescribir las comprobaciones.** ¿Quieres que comprar dé un descuento del 10 %? Sustituyes el evento `shop_bought`: las comprobaciones («¿tienes bastante dinero?») siguen siendo las de la biblioteca.
2. **Reutilizar las acciones.** Tu evento puede llamar a `settlePurchase` para hacer el trabajo estándar y luego añadir algo más (un sonido, una estadística).
3. **Observar.** Como todo lo importante pasa por un evento, tu juego puede enterarse de todo con un único punto de escucha (sección 6).

Si en cambio llamas directamente a las acciones puras, o a los métodos de los modelos (`player.depositToPc(...)`, `pokemon.evolveTo(...)`), **el evento no se lanza**. Es útil cuando quieres hacer algo «a escondidas», y es la causa más común de «¿por qué no se lanza mi evento?»: la lista está [aquí](02-events.md#por-qué-no-se-lanza-mi-evento).

### Las familias de servicios

| Servicio | Accesor | Se ocupa de |
|---|---|---|
| datos | `data()` | leer especies, movimientos, objetos, mapas, entrenadores |
| textos | `localization()` | traducir las claves al idioma elegido |
| azar | `random()` | la única fuente de números aleatorios (repetible con un seed) |
| fábricas | `pokemonFactory()`, `trainerFactory()` | crear Pokémon, jugadores, rivales |
| objetos | `itemService()` | usar objetos con los Pokémon |
| combate | `battleEngine()`, `battleSessions()`, `battleAis()`, `statusEffects()` | hacer combatir, por bloques o por fotogramas; qué hacen los estados alterados |
| mundo | `world()`, `exploration()`, `encounters()`, `interactions()` | moverse, puertas, encuentros, hablar, recoger |
| tiempo | `clock()`, `timeOfDay()` | hora del mundo y franjas horarias |
| lugares y personas | `shops()`, `center()`, `quests()`, `trainerEncounters()` | tiendas, Centros y PC, misiones, desafíos |
| criaturas | `evolutions()`, `friendship()`, `breeding()`, `pokemonTrade()`, `gifts()`, `pokedex()`, `obedience()` | evoluciones, amistad, huevos, intercambios, regalos, Pokédex, obediencia |
| historia | `story()`, `events()`, `descriptiveEvents()` | flags, eventos, escenas |
| derrota y guardado | `defeat()`, `saveService()`, `saveSlots(...)` | qué pasa si pierdes, escritura en archivo |

## 4. Los modelos: los objetos de la partida

Los modelos son **objetos con datos y algo de comportamiento**, no tienen reglas de juego complejas. `Pokemon` sabe calcular sus estadísticas y aprender un movimiento, pero no sabe *cuándo* evolucionar: eso lo decide `evolutions()`.

```mermaid
flowchart TD
    gs["GameState<br/>la partida entera"] --> pl["Player<br/>el jugador"]
    gs --> tempo["tiempo jugado<br/>hora del mundo"]
    gs --> imp["ajustes tuyos"]
    pl --> party["equipo: Pokemon (máx. 6)"]
    pl --> bag["Bag: mochila"]
    pl --> pc["PcStorage: las cajas"]
    pl --> pci["pcItems: objetos en el PC"]
    pl --> dex["Pokedex"]
    pl --> dc["DayCare: guardería"]
    pl --> misc["dinero, medallas, flags,<br/>posición, obediencia..."]
```

### `Player` y `Trainer`

`Trainer` es la base: un id, dinero, una mochila, un equipo. `Player` añade lo que solo necesita el protagonista: nombre, PC, Pokédex, guardería, medallas, flags de historia, posición en el mapa, mapas visitados, último Centro Pokémon, repelentes, tiles modificados (los arbustos cortados), nivel de obediencia y objetos en el PC. Los rivales (`Npc`) son un `Trainer` más los datos de su JSON.

El jugador tiene también un **id** (`player.id()`), que es la cadena pasada a `newGame`. Sirve para reconocer quién es el entrenador original de un Pokémon (`pokemon.originalTrainerId()`), algo que importa para los intercambios y la obediencia.

### La mochila, el PC y los objetos en el PC

Hay **dos** lugares donde están los objetos:

| Dónde | Qué es | Límite | Cómo llegas |
|---|---|---|---|
| `player.bag()` | la mochila que usas cada día | un máximo por pila (`maxStack`), según los datos | `bag().add`, `bag().canAdd` |
| `player.pcItems()` | el depósito de objetos del PC | mismo límite por pila | `center().receiveItem` cuando la mochila está llena |

Cuando recoges un objeto del suelo, el evento `item_found` llama a `center().receiveItem`, que te dice dónde ha acabado (`ItemDestination::Bag`, `Pc` o `None`): primero en la mochila, y solo si no cabe, en el PC. Si no cabe en ningún sitio, el objeto **se queda en el mapa**.

Los **Pokémon**, en cambio, van al equipo (máximo `maxPartySize`) y después a las cajas del PC. `center().boxContents(player, box)` te da una vista lista para dibujar; `center().currentBox`, `selectBox` y `openStorage` gestionan qué caja está abierta. Abrir el PC (`pc_opened`) elige la caja con hueco libre.

### `GameState`: la partida entera

`GameState` es **lo que se guarda y se carga**. Es un contenedor que reúne todo lo que define «esta partida, ahora»:

| Contiene | Cómo lo usas | Notas |
|---|---|---|
| el **jugador** | `state.player()` | equipo, mochila, PC, dinero, medallas, flags, posición, Pokédex... |
| el **tiempo jugado** | `state.playTimeSeconds()` | segundos reales; de aumentarlo se encarga `clock().advance` |
| la **hora del mundo** | `state.gameSeconds()` | segundos de juego desde el inicio; de aquí se sacan día, hora, minuto y franja horaria |
| tus **ajustes** | `state.setSetting`, `state.setting`, `state.clearSetting` | un pequeño diccionario texto → texto, guardado junto con lo demás |

¿Por qué existe, si ya está `Player`? Porque el jugador **no basta** para describir una partida: el tiempo jugado y la hora del mundo no pertenecen al personaje sino al mundo, y los ajustes (velocidad del texto, dificultad, idioma) no pertenecen ni a uno ni a otro. Tenerlo todo en un solo objeto significa que **guardar es una línea** y que no puedes olvidarte de una pieza.

Cómo se crea:

```cpp
pokelib::GameState state = game->newGame("player", "Rojo");
```

`newGame` crea un `Player`, ejecuta el evento `new_game` (que le da equipo, mochila, dinero y posición inicial a partir de `config/newgame.json`) y lo envuelve en un `GameState`. No lo construyas a mano a menos que estés escribiendo un test.

Quién lo usa y quién no:

| Si llamas a... | Necesitas... |
|---|---|
| `exploration().step`, `confirm` | `GameState&` (porque a veces avanza el reloj y los pasos cuentan) |
| `clock().advance`, `skipMinutes`, `setTime`, `day`, `hour`, `period` | `GameState&` |
| `saveService().saveGame`, `loadState`, `serialize`, `deserializeState` | `GameState` |
| `shops()`, `center()`, `quests()`, `battleEngine()`, `evolutions()`... | solo `Player&`: lo obtienes con `state.player()` |

La regla práctica: **si una función necesita el tiempo del mundo o guardar, quiere `GameState`; si no, quiere `Player`.**

El reloj funciona así: tú llamas a `clock().advance(state, segundosReales)` en cada fotograma o en cada paso. Esto aumenta el tiempo jugado y hace correr la hora del mundo (tan rápido como diga `gameSecondsPerSecond` en `world.json`). Cuando cambia la franja horaria (amanecer, día, tarde, noche) se lanza el evento `time_of_day_changed`.

```cpp
game->clock().advance(state, 1);   // ha pasado un segundo
std::cout << game->clock().hour(state) << ':' << game->clock().minute(state) << '\n';
std::cout << game->clock().period(state).id << '\n';   // "dawn", "day", "evening", "night"
state.setSetting("velocidad_texto", "alta");           // dato tuyo, se guarda solo
```

Los ajustes son **solo texto**: si necesitas un número, conviértelo tú. La clave no puede estar vacía.

### Un modelo no ejecuta eventos

Repitámoslo porque es fuente de confusión: los métodos de los modelos (`addMoney`, `receivePokemon`, `evolveTo`, `setFlag`...) hacen **solo** lo que dice su nombre. Ningún evento, ninguna comprobación de reglas. Para tener también las reglas, pasa por los servicios. Ejemplo:

| Si lo haces directamente | Ocurre | Si pasas por el servicio | Ocurre además |
|---|---|---|---|
| `player.receivePokemon(p)` | el Pokémon está en el equipo | `gifts().give(player, pokemon)` | evento `pokemon_received`, Pokédex |
| `pokemon.evolveTo("charmeleon")` | cambia de especie | `evolutions().evolve(player, i)` | evento `evolution`, Pokédex |
| `player.setFlag("x")` | el flag está | `story().set(player, "x")` | evento `story_flag_set` |

## 5. Los eventos: donde viven las reglas

Un **evento** es una clase con un id y un método `run`. Por ejemplo la derrota, la victoria, comprar, curarse, entrar en un mapa.

```cpp
class IGameEvent {
public:
    virtual std::string id() const = 0;
    virtual void run(EventContext& context) = 0;
};
```

`EventContext` te da todo lo que hace falta: `game` (el contexto, para llamar a los servicios), `player`, y tres datos sobre *qué* ha ocurrido:

| Campo | Qué contiene | Ejemplo |
|---|---|---|
| `subject` | el protagonista del evento, como texto | el id del objeto comprado, del mapa, de la especie |
| `index` | una posición, normalmente en el equipo (`kNoPartyIndex` si no hace falta) | qué Pokémon ha subido de nivel |
| `amount` | un número | cuántos objetos, el nivel de obediencia, la casilla del PC |

La biblioteca registra **46 eventos estándar**, todos clases C++ en `include/pokelib/events/` (las carpetas `src/events/` contienen los cuerpos). Se dividen en dos grupos:

- **con una regla estándar** (31): hacen lo que haría un juego Pokémon. `shop_bought` paga y entrega; `defeat` quita dinero, cura y te devuelve al Centro; `item_found` mete el objeto en la mochila o, si está llena, en el PC; `badge_earned` sube el nivel de obediencia; `pc_opened` abre la caja que tiene sitio.
- **vacíos** (15): existen para que los rellenes tú. `talk`, `shiny_found`, `map_exit`, `game_saved`... no hay una «regla estándar» de Pokémon para estos, así que de serie **no hacen nada**, pero están registrados y son observables.

Un evento estándar **no toca los modelos directamente: llama a las acciones del servicio**. Por ejemplo `ShopBoughtEvent` es una línea: `shops().settlePurchase(...)`. Esto es lo que permite escribir un evento tuyo que *añada* algo manteniendo la regla base, o que *sustituya* todo.

Mira el capítulo [2. Eventos](02-events.md) para ver ejemplos completos de sustitución.

### Los estados alterados son servicios, no eventos

Veneno, quemadura, sueño y los demás tienen un comportamiento que **debe responder a preguntas** durante el turno: «¿puede moverse?», «¿cuánta velocidad tiene?», «¿cuántos PS pierde al final del turno?». Un evento no devuelve nada, así que aquí la regla está en una clase `IStatusEffect` registrada por id, que se obtiene con `game->statusEffects()`. Las seis estándar (`BurnStatusEffect`, `FreezeStatusEffect`, `ParalysisStatusEffect`, `PoisonStatusEffect`, `BadPoisonStatusEffect`, `SleepStatusEffect`) están en `include/pokelib/status/` y puedes sustituirlas con `replace`, o añadir otras nuevas. Los números (fracciones de daño, probabilidades, duraciones) se quedan en el JSON. Los eventos `status_applied` y `status_cured` sirven solo para **observar**. El capítulo [Combates](06-battles.md#los-estados-alterados) explica cómo escribir el tuyo.

## 6. Observar: cómo se entera tu juego de todo

Tu juego necesita reaccionar: cambiar la música si entras en una cueva, mostrar un mensaje cuando consigues una medalla, lanzar un sonido cuando un Pokémon sube de nivel. No tienes que sustituir los eventos para hacerlo: **te suscribes**.

```cpp
const int suscripcion = game->events().addObserver(
    [&](const pokelib::EventNotice& aviso, const pokelib::Player& jugador) {
        if (aviso.id == "map_enter")
            cambiarMusica(aviso.subject);
        if (aviso.id == "badge_earned")
            mostrarMedalla(aviso.subject);
        if (aviso.id == "level_up")
            sonido("nivel");
    });

game->events().removeObserver(suscripcion);
```

`EventNotice` tiene `id`, `subject`, `index` y `amount`: los mismos datos del evento. Tu función se llama **después** de que el evento haya ejecutado su lógica, así que los modelos ya están actualizados.

Tres cosas que debes saber:

1. Vale para **todos** los eventos, también los 15 vacíos. Por eso existen: no hacen nada, pero te avisan.
2. Un observador **no cambia** el resultado: solo mira. Si quieres cambiar lo que ocurre, sustituye el evento.
3. La función se ejecuta **en el hilo que ha lanzado el evento**. Si usas `battleSessions()`, el combate corre en un hilo propio y los eventos del combate (`level_up`, `pokemon_fainted`, `victory`...) llegan desde ahí. En un juego por fotogramas, por tanto, **no dibujes dentro del observador**: pon el mensaje en una cola y vacíala en el bucle principal.

## 7. Cómo un paso se convierte en un juego

Juntemos las piezas con un ejemplo concreto: el jugador pulsa la flecha arriba y llega a una tile de hierba alta.

```mermaid
sequenceDiagram
    participant G as Tu juego
    participant E as exploration()
    participant W as world()
    participant V as events()
    participant B as breeding()
    G->>E: step(state, Up)
    E->>W: move(player, Up)
    W-->>E: el jugador se ha movido
    E->>V: run "step_taken"
    V->>B: guardería y huevos avanzan
    E->>E: comprueba los entrenadores que te ven
    E->>E: tira los encuentros salvajes
    E-->>G: StepResult { wild: [...] }
    G->>G: inicia el combate
```

Quién hace qué:

- **`exploration().step`** es un *coordinador*: no tiene reglas propias, pone en fila movimiento, eventos, entrenadores y encuentros.
- **`world().move`** es un servicio: sabe si la tile es transitable (y dice `NeedsMove` si hace falta Surf), pero no avisa a nadie.
- **`step_taken`** es un evento: contiene la regla «cada paso hace avanzar guardería y huevos» y la ejecuta llamando a `breeding()`.
- **Tu juego** decide qué hacer con el resultado: dibujar, iniciar el combate, mostrar un mensaje.

El mismo esquema vale para todo lo que ocurre. Cuando busques dónde está una regla, pregúntate: *¿es una comprobación (servicio), una acción (servicio) o una decisión sobre cuándo hacerla (evento)?*

## 8. Los combates: por bloques o por fotogramas

Un combate se puede guiar de dos maneras:

| Modo | Cómo | Cuándo |
|---|---|---|
| **por bloques** | `battleEngine().run(batalla, controller)`: vuelve cuando el combate ha terminado | juegos de texto, tests, herramientas de línea de comandos |
| **por fotogramas** | `battleSessions().trainer(...)` o `.wild(...)`: el combate corre en un hilo interno y tú lo escuchas | juegos con gráficos que no pueden bloquearse |

En ambos casos, la elección de movimientos la hace un `IBattleController`: puede ser una IA (`createAiController`), una clase tuya que lee los menús, un controller falso en los tests. Al final del combate, el resultado (`BattleOutcome`) pasa por `defeat().resolve` si has perdido, y los eventos `victory`, `wild_victory`, `caught`, `fled` asignan premios, evoluciones y medallas. Detalles en el capítulo [6. Combates](06-battles.md).

## 9. Los datos por debajo

Para ser completos, esto es lo que ocurre con los archivos JSON:

1. en cada build, CMake lee todos los `data/**/*.json` y los **incrusta en el ejecutable**: no hace falta distribuir carpetas;
2. `data/` es la **base**: especies, movimientos, habilidades, objetos, tipos, reglas y textos. No contiene contenidos de juego (mapas, tiendas, misiones, entrenadores, iniciales) salvo un mapa vacío `start` que la carga requiere; esos los añades tú en la carpeta de override. Un mundo completo que sirve de ejemplo está en `tests/data/`;
3. en tiempo de ejecución, si has indicado una carpeta de override, la biblioteca mira primero allí y luego entre los datos incrustados. Puedes, por tanto, **sustituir un solo archivo** (una especie, un mapa) y heredar todo lo demás;
4. `IDataRepository` lee, **valida** y transforma los JSON en objetos tipados.

La validación es estricta a propósito. Cada referencia debe existir (una especie que cita un movimiento, un mapa que cita un entrenador, una tienda que vende un objeto), cada número debe estar dentro de los límites. Un error te dice siempre **el archivo y el campo**. Un ejemplo de la guía de contenidos: una especie puede tener `"machines": ["thunderbolt"]` solo si existe una MT o MO que enseñe `thunderbolt`.

Los textos no están en los JSON de los contenidos: cada nombre o diálogo es una **clave** (`species.name.charmander`) que se traduce con `localization()` según el idioma. Así, un idioma nuevo es un archivo más, no un cambio en el código.

## 10. Errores y reglas de oro

| Situación | Qué ocurre |
|---|---|
| un archivo de datos está mal | `DataError` al crear el contexto, con archivo y campo |
| un guardado está mal o manipulado | `SaveError`, y **no se carga nada a medias** |
| pasas un argumento imposible a un modelo (`level` -1, índice fuera del equipo) | `std::invalid_argument` o `std::out_of_range` |
| un servicio no puede hacer la acción (dinero insuficiente, equipo lleno) | el método devuelve un resultado (`TradeResult`, `false`...) que dice por qué, **sin excepción**: es una situación normal de juego |

Las reglas de oro:

1. **Pasa por los servicios**, no por los modelos, cuando quieras que valgan las reglas.
2. **Cambia las reglas con los eventos**, no intentando sustituir los servicios.
3. **Tu contexto vive más que todo lo que ha creado.**
4. **Un solo hilo toca la partida a la vez.** La biblioteca no está pensada para que la llamen varios hilos a la vez; la única excepción es el combate de `battleSessions()`, que corre en un hilo propio pero te dice cuándo puedes leer los resultados.
5. **Ningún texto en el código**: cada rótulo pasa por `localization()`.
6. **Sabes dónde buscar**: «qué ocurre cuando X» → capítulo [Eventos](02-events.md); «cómo es Y» → [referencia](../reference/00-index.md); «cómo creo contenidos» → [Tus contenidos](09-your-content.md).

Siguiente: [1. Primeros pasos](01-first-steps.md)
